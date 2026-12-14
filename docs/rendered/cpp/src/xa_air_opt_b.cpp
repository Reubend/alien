// [Alien pure view (cpp) | 202 fns, 0 structs | 0 effectful]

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

[[nodiscard]] AlVal xa_air_opt_dce_live_blks(auto rev_rpo, auto blocks);
[[nodiscard]] AlVal xa_air_opt_l_fmm_lin_m(auto op, auto blocks, auto blkidx, auto valtbl, int64_t fuel, auto memo);
[[nodiscard]] AlVal xa_air_opt_l_fmm_lin_memo(auto n, auto blocks, auto blkidx, auto valtbl, int64_t fuel, auto memo);
[[nodiscard]] AlVal xa_air_opt_l_fmm_lin_name(auto n, auto blocks, auto blkidx, auto valtbl, int64_t fuel, auto memo);
[[nodiscard]] AlVal xa_air_opt_l_fmm_lin_bin(auto o, auto a, auto blocks, auto blkidx, auto valtbl, int64_t fuel, auto memo);
[[nodiscard]] AlVal xa_air_opt_l_fmm_lin_ok(auto l);
[[nodiscard]] AlVal xa_air_opt_l_fmm_lin_arith(auto o, auto p, auto q);
[[nodiscard]] AlVal xa_air_opt_l_fmm_lin_sum(auto p, auto q, int64_t s);
[[nodiscard]] AlVal xa_air_opt_l_fmm_lin_param(auto n, auto blocks, auto blkidx, auto valtbl, int64_t fuel, auto memo);
[[nodiscard]] AlVal xa_air_opt_l_fmm_lin_in(auto blocks, int64_t b, int64_t nb, auto tb, auto n, auto blkidx, auto valtbl, int64_t fuel, auto st);
[[nodiscard]] AlVal xa_air_opt_l_fmm_lin_join(auto ops, auto blocks, auto blkidx, auto valtbl, int64_t fuel, auto st);
[[nodiscard]] int64_t xa_air_opt_l_fmm_param_pos(auto ps, auto n, int64_t i);
[[nodiscard]] AlVal xa_air_opt_l_fmm_edge_args(auto ops, auto name, int64_t k, auto acc);
[[nodiscard]] AlVal xa_air_opt_l_fmm_all_in(auto blocks, int64_t b, int64_t nb, auto name, int64_t k, auto acc);
[[nodiscard]] AlVal xa_air_opt_l_fmm_steps(auto ops, auto r, int64_t k0, auto blocks, auto blkidx, auto valtbl, auto acc);
[[nodiscard]] AlVal xa_air_opt_l_fmm_var_names(auto ops, auto acc);
[[nodiscard]] AlVal xa_air_opt_licm_small_hot_loop(auto bids, auto bm, auto blocks, int64_t nb, int64_t ni, int64_t tot);
[[nodiscard]] bool xa_air_opt_licm_vars_has_p(auto vs, auto dn, auto msub);
[[nodiscard]] int64_t xa_air_opt_licm_vars_cnt(auto vs, auto dn, auto msub, int64_t cnt, int64_t lim);
[[nodiscard]] AlVal xa_air_opt_licm_trim_opt_loop(auto us, auto groups, auto msub, auto opt, auto bids, auto bm, auto blocks);
[[nodiscard]] bool xa_air_opt_sf_has_shl_is(std::vector<AlVal> insts, int64_t i, int64_t n);
[[nodiscard]] AlVal xa_air_opt_sf_sar3_is(std::vector<AlVal> insts, int64_t i, auto acc);
[[nodiscard]] bool xa_air_opt_sf_def_shl_k_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto o, int64_t k);
[[nodiscard]] AlVal xa_air_opt_sf_param_pos(auto ps, auto q, int64_t j);
[[nodiscard]] AlVal xa_air_opt_sf_vfix60_eds_ok(auto eds, auto q, auto blocks, auto valtbl);
[[nodiscard]] AlVal xa_air_opt_sf_bp_eds_ok(auto eds, auto pn, auto blocks, int64_t nb, auto valtbl, auto inst_tgts, auto inc_m, int64_t mode);
[[nodiscard]] AlVal xa_air_opt_sf_lcost_blks(auto rpo, std::vector<AlVal> blocks, auto dm, int64_t acc);
[[nodiscard]] AlVal xa_air_opt_sf_lcost_is(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t acc);
[[nodiscard]] AlVal xa_air_opt_gvn_branch_lb1(auto term, auto av, auto tests, auto lb1);

/// Checks if any fact on a value is provably disjoint from a queried kind to fold h.is to false.
[[nodiscard]] AlVal xa_air_opt_h_facts_disjoint_p(auto flist, auto kind) {
  if (al_is_null(flist)) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_h_fact_disjoint_p(al_head(flist), kind))) {
    return true;
  } else {
    return xa_air_opt_h_facts_disjoint_p(al_tail(flist), kind);
  }
}

/// Checks whether a fact list proves tag 7 (nil), allowing h.null? to fold to true.
[[nodiscard]] AlVal xa_air_opt_h_facts_is_nil_p(auto flist) {
  return (xa_air_opt_h_facts_known_tag(flist) == int64_t{7});
}

/// Checks whether a fact list proves a concrete non-7 tag or internal non-nil fact, allowing h.null? to fold to false.
[[nodiscard]] AlVal xa_air_opt_h_facts_non_nil_p(auto flist) {
  return al_or(
    xa_air_opt_list_has_eq_p(flist, "non-nil"),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto tg = xa_air_opt_h_facts_known_tag(flist);
        return ((tg >= int64_t{0}) && (!(tg == int64_t{7})));
      }();
    }
  );
}

/// Records the branch-condition descriptors the AIR-H fact pass reads from `cond-m`, keyed by each result's SSA name:
/// `h.eq` as `('eq a b)` (its true edge shares the operands' facts), and the raw low-tag chain of the `case` type
/// dispatch, `(l.val.bits x)` as `('bits x-op)` and `(l.and bits 7)` as `('lowtag x-op)`, so a test of that tag folds.
[[nodiscard]] AlVal xa_air_opt_h_note_cond_src(auto cond_m, auto opstr, auto d0, auto args) {
  if (!(al_is_str(d0) && al_is_pair(args))) {
    return cond_m;
  } else {
    const auto n = al_len(opstr);
    if ((n == int64_t{4}) &&
      al_equal(opstr, "h.eq") &&
      al_is_pair(al_tail(args)) &&
      (al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) ||
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")))) {
      return al_put(cond_m, d0, al_list(al_sym("eq"), al_nth(int64_t{0}, args), al_nth(int64_t{1}, args)));
    } else if ((n == int64_t{10}) && al_equal(opstr, "l.val.bits") && al_is_null(al_tail(args))) {
      return al_put(cond_m, d0, al_list(al_sym("bits"), al_head(args)));
    } else if ((n == int64_t{5}) && al_equal(opstr, "l.and")) {
      const auto vk = xa_air_opt_l_kgf_var_imm(args);
      const auto src = al_if((al_is_pair(vk) && al_equal(al_tail(vk), int64_t{7})), [&]() { return al_get(cond_m, al_head(vk)); }, [&]() { return nullptr; });
      if (al_is_pair(src) && al_eq(al_head(src), al_sym("bits"))) {
        return al_put(cond_m, d0, al_list(al_sym("lowtag"), al_nth(int64_t{1}, src)));
      } else {
        return cond_m;
      }
    } else {
      return cond_m;
    }
  }
}

/// `(x-op . k)` for an `l.eq` / `l.ne` comparing the low tag recorded for `x-op` with the constant `k`, else nil.
[[nodiscard]] AlVal xa_air_opt_h_lowtag_test(auto cond_m, auto args) {
  const auto vk = xa_air_opt_l_kgf_var_imm(args);
  const auto src = al_if(al_is_pair(vk), [&]() { return al_get(cond_m, al_head(vk)); }, [&]() { return nullptr; });
  if (al_is_pair(src) && al_eq(al_head(src), al_sym("lowtag"))) {
    return al_cons(al_nth(int64_t{1}, src), al_tail(vk));
  } else {
    return nullptr;
  }
}

/// Classifies the tests the AIR-H fact pass can decide, only when their operand spines support the specialized
/// paths: `h.check`, `h.is`, `h.null?`, and a raw low-tag `l.eq` / `l.ne` (xa-air-opt-h-lowtag-test).
[[nodiscard]] AlVal xa_air_opt_h_facts_inst_class(auto opstr, auto dsts, auto args, auto cond_m) {
  if (!(al_is_pair(dsts) && al_is_pair(args))) {
    return nullptr;
  } else if (al_equal(opstr, "h.check") && al_is_pair(al_tail(args))) {
    return al_sym("check");
  } else if (al_equal(opstr, "h.is") && al_is_pair(al_tail(args))) {
    return al_sym("is");
  } else if (al_equal(opstr, "h.null?")) {
    return al_sym("null");
  } else if ((al_equal(opstr, "l.eq") || al_equal(opstr, "l.ne")) &&
    al_is_pair(xa_air_opt_h_lowtag_test(cond_m, args))) {
    return al_sym("lowtag");
  } else {
    return nullptr;
  }
}

/// `(x-op . kind)` of a classified test: the tested operand with the queried kind (`h.is`), nil (`h.null?`), or for a
/// raw low-tag test the pair `(k . eq-p)` of the constant compared against and whether the test is an `l.eq`.
[[nodiscard]] AlVal xa_air_opt_h_facts_test_spec(auto class_, auto opstr, auto args, auto cond_m) {
  if (al_eq(class_, al_sym("is"))) {
    return al_cons(al_nth(int64_t{1}, args), xa_air_v_op_arg1(al_nth(int64_t{0}, args)));
  } else if (al_eq(class_, al_sym("lowtag"))) {
    const auto lt = xa_air_opt_h_lowtag_test(cond_m, args);
    return al_cons(al_head(lt), al_cons(al_tail(lt), al_equal(opstr, "l.eq")));
  } else {
    return al_cons(al_nth(int64_t{0}, args), nullptr);
  }
}

/// Returns a predicate's proven boolean result, or 'unknown when the facts cannot fold it. A raw low-tag test folds
/// either way once the facts name the operand's tag (xa-air-opt-h-facts-known-tag), as a decided `h.is` does.
[[nodiscard]] AlVal xa_air_opt_h_facts_test_truth(auto class_, auto xf, auto kind) {
  if (al_eq(class_, al_sym("is"))) {
    if (al_truthy(xa_air_opt_h_facts_satisfy_p(xf, kind))) {
      return true;
    } else if (al_truthy(xa_air_opt_h_facts_disjoint_p(xf, kind))) {
      return nullptr;
    } else {
      return al_sym("unknown");
    }
  } else if (al_eq(class_, al_sym("lowtag"))) {
    const auto tg = xa_air_opt_h_facts_known_tag(xf);
    if (tg < int64_t{0}) {
      return al_sym("unknown");
    } else if (al_truthy(al_tail(kind))) {
      return al_equal(tg, al_head(kind));
    } else {
      return (!(al_equal(tg, al_head(kind))));
    }
  } else if (al_truthy(xa_air_opt_h_facts_is_nil_p(xf))) {
    return true;
  } else if (al_truthy(xa_air_opt_h_facts_non_nil_p(xf))) {
    return nullptr;
  } else {
    return al_sym("unknown");
  }
}

/// Records the variable tested by an unfolded `h.is` or `h.null?` so its outgoing edges can learn different facts; an
/// unfolded raw low-tag test records nothing.
[[nodiscard]] AlVal xa_air_opt_h_facts_test_source(auto class_, auto cond_m, auto d0, auto x_op, auto kind) {
  if (!(al_eq(xa_air_v_op_tag(x_op), al_sym("var")))) {
    return cond_m;
  } else if (al_eq(class_, al_sym("is"))) {
    return al_put(cond_m, d0, al_list(al_sym("is"), kind, xa_air_v_op_arg1(x_op)));
  } else if (al_eq(class_, al_sym("null"))) {
    return al_put(cond_m, d0, al_list(al_sym("null"), xa_air_v_op_arg1(x_op)));
  } else {
    return cond_m;
  }
}

/// Single-pass reverse-RPO use-count DCE (max 2 passes if loop-carried; reuses updated uses-m)
[[nodiscard]] AlVal xa_air_opt_dce_rpo_loop_u(auto blocks, auto rev_rpo, auto uses_m, auto rem_iters, auto any_changed) {
  if (rem_iters <= int64_t{0}) {
    return al_cons(blocks, any_changed);
  } else {
    const auto nb = al_len(blocks);
    const auto res = xa_air_opt_dce_rev_rpo_blks(rev_rpo, blocks, uses_m, AlMap{}, nullptr);
    const auto blks_m = al_nth(int64_t{0}, res);
    const auto uses1 = al_nth(int64_t{1}, res);
    const auto chg = al_nth(int64_t{2}, res);
    if (al_is_null(chg)) {
      return al_cons(blocks, any_changed);
    } else {
      const auto nblocks = xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, blks_m, nullptr);
      if ((nb <= int64_t{1}) || (rem_iters <= int64_t{1})) {
        return al_cons(nblocks, true);
      } else {
        return xa_air_opt_dce_rpo_loop_u(
          nblocks,
          rev_rpo,
          uses1,
          al_fx_sub(rem_iters, int64_t{1}),
          true
        );
      }
    }
  }
}

/// Counts initial uses and runs the bounded reverse-RPO DCE fixpoint loop.
[[nodiscard]] AlVal xa_air_opt_dce_rpo_loop(auto blocks, auto rev_rpo, auto rem_iters, auto any_changed) {
  if (rem_iters <= int64_t{0}) {
    return al_cons(blocks, any_changed);
  } else {
    const auto uses_m = xa_air_opt_count_uses_blks(blocks, int64_t{0}, al_len(blocks), AlMap{});
    return xa_air_opt_dce_rpo_loop_u(blocks, rev_rpo, uses_m, rem_iters, any_changed);
  }
}

/// Runs single-pass reverse-RPO effect-safe DCE, using `!map` `xa-air-opt-dce-live-blks` only when all blocks are
/// reachable with neither handler blocks nor `h.case` instructions (preserving exact use-count semantics on exceptional CFGs).
[[nodiscard]] AlVal xa_air_opt_dce_with_rpo(auto blocks, auto blkidx, auto rpo_opt) {
  const auto nb = al_len(blocks);
  if (nb <= int64_t{0}) {
    return al_cons(blocks, nullptr);
  } else {
    const auto rpo = [&]() -> AlVal {
      if (nb == int64_t{1}) {
        return al_list(int64_t{0});
      } else if (!al_is_null(rpo_opt)) {
        return rpo_opt;
      } else {
        return al_head(xa_air_opt_blks_rpo(blocks, blkidx));
      }
    }();
    const auto rev_rpo = al_if((nb == int64_t{1}), [&]() { return rpo; }, [&]() { return al_reverse(rpo); });
    if ((xa_list_len(rpo) == nb) &&
      (!(al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb)))) &&
      (!(al_truthy(xa_air_opt_rpo_has_hcase_p(rpo, blocks))))) {
      return xa_air_opt_dce_live_blks(rev_rpo, blocks);
    } else {
      const auto dr = xa_air_opt_dce_rpo_loop(blocks, rev_rpo, int64_t{1}, nullptr);
      if (al_is_null(al_tail(dr))) {
        return al_cons(blocks, nullptr);
      } else {
        return al_cons(al_head(dr), true);
      }
    }
  }
}

/// Mark operands of a retained instruction or terminator in the reverse-SSA sweep. The set is local to this sweep.
// local
// !unique: live: !map, -> !map
[[nodiscard]] AlMap xa_air_opt_dce_live_ops(auto wl, AlMap live) {
  if (al_is_null(wl)) {
    return live;
  } else {
    const auto op = al_head(wl);
    const auto rem = al_tail(wl);
    if (!al_is_pair(op)) {
      return xa_air_opt_dce_live_ops(rem, live);
    } else {
      const auto tag = al_head(op);
      if (al_eq(tag, al_sym("var"))) {
        return xa_air_opt_dce_live_ops(rem, al_put(live, al_head(al_tail(op)), int64_t{1}));
      } else if (al_eq(tag, al_sym("blk-ref"))) {
        const auto args = al_nth(int64_t{2}, op);
        return xa_air_opt_dce_live_ops(
          al_if(al_is_null(rem), [&]() { return args; }, [&]() { return xa_rev_prepend(args, rem); }),
          live
        );
      } else if (al_eq(tag, al_sym("sw-arm"))) {
        const auto bref = al_nth(int64_t{2}, op);
        if (al_is_pair(bref) && al_eq(al_head(bref), al_sym("blk-ref"))) {
          const auto args = al_nth(int64_t{2}, bref);
          return xa_air_opt_dce_live_ops(
            al_if(al_is_null(rem), [&]() { return args; }, [&]() { return xa_rev_prepend(args, rem); }),
            live
          );
        } else {
          return xa_air_opt_dce_live_ops(rem, live);
        }
      } else {
        return xa_air_opt_dce_live_ops(rem, live);
      }
    }
  }
}

/// Sweep one block backwards, retaining a unique mark set across both instructions and block boundaries.
/// In reverse RPO of reachable SSA, all uses of a result have already been seen at its def, including edge arguments.
// local
// !unique: live: !map
[[nodiscard]] AlVal xa_air_opt_dce_live_sweep(auto blocks, auto todo, AlMap live, auto edits, auto b, auto insts, auto i, auto acc, auto changed, auto dst_tail) {
  if (i >= int64_t{0}) {
    const auto ins = al_vec_ref(insts, i);
    const auto first = al_eq(dst_tail, al_sym("start"));
    const auto dsts = al_if(al_truthy(first), [&]() { return xa_air_inst_dsts(ins); }, [&]() { return dst_tail; });
    const auto unused = (al_is_pair(dsts) && (!(al_has(live, al_head(al_head(dsts))))));
    if (al_truthy(unused) && al_is_pair(al_tail(dsts))) {
      return xa_air_opt_dce_live_sweep(
        blocks,
        todo,
        live,
        edits,
        b,
        insts,
        i,
        acc,
        changed,
        al_tail(dsts)
      );
    } else if (al_truthy(unused) && al_truthy(xa_air_opt_dce_dead_effects_p(ins, first))) {
      return xa_air_opt_dce_live_sweep(
        blocks,
        todo,
        live,
        edits,
        b,
        insts,
        al_fx_sub(i, int64_t{1}),
        [&]() -> AlVal {
          if (al_truthy(changed)) {
            return acc;
          } else {
            return xa_air_opt_dce_copy_suffix(
              insts,
              al_fx_add(i, int64_t{1}),
              al_fx_sub(al_len(insts), int64_t{1}),
              nullptr
            );
          }
        }(),
        true,
        al_sym("start")
      );
    } else {
      return xa_air_opt_dce_live_sweep(
        blocks,
        todo,
        xa_air_opt_dce_live_ops(xa_air_inst_args(ins), live),
        edits,
        b,
        insts,
        al_fx_sub(i, int64_t{1}),
        al_if(al_truthy(changed), [&]() { return al_cons(ins, acc); }, [&]() { return nullptr; }),
        changed,
        al_sym("start")
      );
    }
  } else {
    const auto next_edits = [&]() -> AlVal {
      if (al_truthy(changed)) {
        const auto blk = al_vec_ref(blocks, b);
        return al_put(edits, b, xa_air_mk_blk(
          xa_air_blk_id(blk),
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          xa_air_list_to_vec(acc),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        ));
      } else {
        return edits;
      }
    }();
    if (al_is_null(todo)) {
      if (al_len(next_edits) == int64_t{0}) {
        return al_cons(blocks, nullptr);
      } else {
        return al_cons(xa_air_opt_h_merge_blks(blocks, int64_t{0}, al_len(blocks), next_edits, nullptr), true);
      }
    } else {
      const auto next_b = al_head(todo);
      const auto blk = al_vec_ref(blocks, next_b);
      const auto next_insts = xa_air_blk_insts(blk);
      const auto term = xa_air_blk_term(blk);
      return xa_air_opt_dce_live_sweep(
        blocks,
        al_tail(todo),
        al_if(al_is_null(term), [&]() { return live; }, [&]() { return xa_air_opt_dce_live_ops(xa_air_term_args(term), live); }),
        next_edits,
        next_b,
        next_insts,
        al_fx_sub(al_len(next_insts), int64_t{1}),
        nullptr,
        nullptr,
        al_sym("start")
      );
    }
  }
}

/// Start the reverse SSA sweep with no open block and a private mark set.
// local
[[nodiscard]] AlVal xa_air_opt_dce_live_blks(auto rev_rpo, auto blocks) {
  return xa_air_opt_dce_live_sweep(
    blocks,
    rev_rpo,
    {},
    AlMap{},
    int64_t{-1},
    nullptr,
    int64_t{-1},
    nullptr,
    nullptr,
    al_sym("start")
  );
}

/// DCE after unreachable pruning. Keep use-count semantics on exceptional CFGs, or if no full RPO is available.
[[nodiscard]] AlVal xa_air_opt_dce_after_prune(auto pr, auto exceptional) {
  const auto blocks = al_nth(int64_t{0}, pr);
  const auto nb = al_len(blocks);
  const auto rpo = al_nth(int64_t{3}, pr);
  if ((!al_truthy(exceptional)) && (nb == int64_t{1})) {
    return xa_air_opt_dce_live_blks(al_list(int64_t{0}), blocks);
  } else if ((!al_truthy(exceptional)) && al_is_pair(rpo) && (xa_list_len(rpo) == nb)) {
    return xa_air_opt_dce_live_blks(al_reverse(rpo), blocks);
  } else {
    return xa_air_opt_dce_with_rpo(blocks, al_nth(int64_t{1}, pr), rpo);
  }
}

/// Runs reverse-RPO effect-safe DCE without a cached RPO, returning `(blocks . changed-p)`.
[[nodiscard]] AlVal xa_air_opt_dce_core(auto blocks, auto blkidx) {
  return xa_air_opt_dce_with_rpo(blocks, blkidx, nullptr);
}

/// Standalone reverse-RPO effect-safe DCE pass on an AIR function, rebuilding metadata if modified.
[[nodiscard]] AlVal xa_air_opt_dce_fn(auto fn) {
  const auto dr = xa_air_opt_dce_core(xa_air_fn_blocks(fn), xa_air_fn_blkidx(fn));
  if (al_is_null(al_tail(dr))) {
    return fn;
  } else {
    return xa_air_opt_rebuild_fn(fn, al_head(dr));
  }
}

/// Canonical ordered strict predicate of an `l.fcmp` operand list, "olt" or "ogt" (aliases included), else nil.
[[nodiscard]] AlVal xa_air_opt_l_fmm_pred(auto args) {
  const auto p = al_if((al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))), [&]() { return al_str(xa_air_v_op_arg1(al_head(args))); }, [&]() { return ""; });
  if (al_equal(p, "olt") || al_equal(p, "lt") || al_equal(p, "<")) {
    return "olt";
  } else if (al_equal(p, "ogt") || al_equal(p, "gt") || al_equal(p, ">")) {
    return "ogt";
  } else {
    return nullptr;
  }
}

/// The `l.fcmp` instruction of `insts` that defines `c` (scanning back from index `i`), or nil.
[[nodiscard]] AlVal xa_air_opt_l_fmm_def(auto insts, int64_t i, auto c) {
  if (i < int64_t{0}) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    if (al_is_pair(ds) && al_equal(al_str(al_head(al_head(ds))), al_str(c))) {
      if (al_equal(al_str(xa_air_inst_op(ins)), "l.fcmp")) {
        return ins;
      } else {
        return nullptr;
      }
    } else {
      return xa_air_opt_l_fmm_def(insts, al_fx_sub(i, int64_t{1}), c);
    }
  }
}

/// Index of the only position where operand lists `xs` and `ys` (equal length) differ, else -1.
[[nodiscard]] int64_t xa_air_opt_l_fmm_diff(auto xs, auto ys, int64_t i, int64_t k) {
  if (al_is_null(xs) && al_is_null(ys)) {
    return k;
  } else if (al_is_null(xs) || al_is_null(ys)) {
    return int64_t{-1};
  } else if (al_equal(al_head(xs), al_head(ys))) {
    return xa_air_opt_l_fmm_diff(al_tail(xs), al_tail(ys), al_fx_add(i, int64_t{1}), k);
  } else if (k >= int64_t{0}) {
    return int64_t{-1};
  } else {
    return xa_air_opt_l_fmm_diff(al_tail(xs), al_tail(ys), al_fx_add(i, int64_t{1}), i);
  }
}

/// `(op p q)` computing what a `br` on `l.fcmp pred x y` passes (`tv` when true, `fv` when false), or nil.
[[nodiscard]] AlVal xa_air_opt_l_fmm_sel(auto pred, auto x, auto y, auto tv, auto fv) {
  if (al_equal(tv, x) && al_equal(fv, y)) {
    return al_list((al_equal(pred, "olt") ? "l.fmin" : "l.fmax"), x, y);
  } else if (al_equal(tv, y) && al_equal(fv, x)) {
    return al_list((al_equal(pred, "olt") ? "l.fmax" : "l.fmin"), y, x);
  } else {
    return nullptr;
  }
}

/// Copy of operand list `xs` with position `k` replaced by `op`.
[[nodiscard]] AlVal xa_air_opt_l_fmm_put(auto xs, int64_t k, auto op, int64_t i, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_l_fmm_put(
      al_tail(xs),
      k,
      op,
      al_fx_add(i, int64_t{1}),
      al_cons(al_if((i == k), [&]() { return op; }, [&]() { return al_head(xs); }), acc)
    );
  }
}

/// `(args k1 k2)` locating the one differing operand of two operand lists: top-level position k1 (k2 = -1), or
/// position k2 inside the `blk-ref` both lists hold at k1 (same target). Nil unless exactly one operand differs.
[[nodiscard]] AlVal xa_air_opt_l_fmm_path(auto xs, auto ys) {
  const auto k1 = xa_air_opt_l_fmm_diff(xs, ys, int64_t{0}, int64_t{-1});
  if (k1 < int64_t{0}) {
    return nullptr;
  } else {
    const auto a = al_nth(k1, xs);
    const auto b = al_nth(k1, ys);
    if (al_eq(xa_air_v_op_tag(a), al_sym("blk-ref")) &&
      al_eq(xa_air_v_op_tag(b), al_sym("blk-ref")) &&
      al_equal(xa_air_v_op_arg1(a), xa_air_v_op_arg1(b))) {
      const auto k2 = xa_air_opt_l_fmm_diff(xa_air_v_op_arg2(a), xa_air_v_op_arg2(b), int64_t{0}, int64_t{-1});
      if (k2 < int64_t{0}) {
        return nullptr;
      } else {
        return al_list(xs, k1, k2);
      }
    } else {
      return al_list(xs, k1, int64_t{-1});
    }
  }
}

/// The operand at path `p` (xa-air-opt-l-fmm-path) of operand list `xs`.
[[nodiscard]] AlVal xa_air_opt_l_fmm_at(auto xs, auto p) {
  if (al_nth(int64_t{2}, p) < int64_t{0}) {
    return al_nth(al_nth(int64_t{1}, p), xs);
  } else {
    return al_nth(al_nth(int64_t{2}, p), xa_air_v_op_arg2(al_nth(al_nth(int64_t{1}, p), xs)));
  }
}

/// Operand list `xs` with the operand at path `p` replaced by `op`.
[[nodiscard]] AlVal xa_air_opt_l_fmm_set(auto xs, auto p, auto op) {
  const auto k1 = al_nth(int64_t{1}, p);
  const auto k2 = al_nth(int64_t{2}, p);
  if (k2 < int64_t{0}) {
    return xa_air_opt_l_fmm_put(xs, k1, op, int64_t{0}, nullptr);
  } else {
    const auto r = al_nth(k1, xs);
    return xa_air_opt_l_fmm_put(
      xs,
      k1,
      al_list(
        al_sym("blk-ref"),
        xa_air_v_op_arg1(r),
        xa_air_opt_l_fmm_put(xa_air_v_op_arg2(r), k2, op, int64_t{0}, nullptr)
      ),
      int64_t{0},
      nullptr
    );
  }
}

/// The empty, parameterless and attribute-free block the argument-free target `r` names, or nil.
[[nodiscard]] AlVal xa_air_opt_l_fmm_arm(auto r, auto blocks, auto blkidx) {
  const auto bi = al_if(al_is_null(xa_air_v_op_arg2(r)), [&]() { return al_get(blkidx, xa_air_v_op_arg1(r)); }, [&]() { return nullptr; });
  if (al_is_null(bi)) {
    return nullptr;
  } else {
    const auto b = al_vec_ref(blocks, bi);
    if (al_is_null(xa_air_blk_params(b)) &&
      (al_len(xa_air_blk_insts(b)) == int64_t{0}) &&
      al_is_null(xa_air_blk_attrs(b)) &&
      (!al_is_null(xa_air_blk_term(b)))) {
      return b;
    } else {
      return nullptr;
    }
  }
}

/// `(term-op attrs src t-args f-args path)` of the select a `br` with targets `r1` / `r2` performs (see the section
/// comment), or nil: one block J reached with different arguments, or two empty arms with matching terminators.
[[nodiscard]] AlVal xa_air_opt_l_fmm_shape(auto r1, auto r2, auto term, auto blocks, auto blkidx) {
  if (al_equal(xa_air_v_op_arg1(r1), xa_air_v_op_arg1(r2))) {
    const auto p = xa_air_opt_l_fmm_path(al_list(r1), al_list(r2));
    if (al_is_null(p)) {
      return nullptr;
    } else {
      return al_list("jump", nullptr, xa_air_term_src(term), al_list(r1), al_list(r2), p);
    }
  } else {
    const auto b1 = xa_air_opt_l_fmm_arm(r1, blocks, blkidx);
    const auto b2 = al_if(al_is_null(b1), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_fmm_arm(r2, blocks, blkidx); });
    const auto t1 = al_if(al_is_null(b2), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(b1); });
    const auto t2 = al_if(al_is_null(b2), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(b2); });
    const auto op = al_if(al_is_null(b2), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(t1)); });
    if ((!al_is_null(b2)) &&
      al_equal(op, al_str(xa_air_term_op(t2))) &&
      (al_equal(op, "ret") ||
        al_equal(op, "jump") ||
        al_equal(op, "tailcall") ||
        al_equal(op, "tailcall.u")) &&
      al_equal(xa_air_term_attrs(t1), xa_air_term_attrs(t2))) {
      const auto p = xa_air_opt_l_fmm_path(xa_air_term_args(t1), xa_air_term_args(t2));
      if (al_is_null(p)) {
        return nullptr;
      } else {
        return al_list(
          op,
          xa_air_term_attrs(t1),
          xa_air_term_src(t1),
          xa_air_term_args(t1),
          xa_air_term_args(t2),
          p
        );
      }
    } else {
      return nullptr;
    }
  }
}

/// Name of the block parameter receiving the selected value at path `p` of operand list `xs` (the parameter of the
/// `blk-ref` target at the inner position), or nil when the value leaves through a `ret` / `tailcall` operand.
[[nodiscard]] AlVal xa_air_opt_l_fmm_dest(auto xs, auto p, auto blocks, auto blkidx) {
  if (al_nth(int64_t{2}, p) < int64_t{0}) {
    return nullptr;
  } else {
    const auto bi = al_get(blkidx, xa_air_v_op_arg1(al_nth(al_nth(int64_t{1}, p), xs)));
    if (al_is_null(bi)) {
      return nullptr;
    } else {
      return xa_air_v_param_name(al_nth(al_nth(int64_t{2}, p), xa_air_blk_params(al_vec_ref(blocks, bi))));
    }
  }
}

/// Pushes onto `acc` the names of the parameters of `tparams` that edge arguments `as` pass `(var n)` to.
[[nodiscard]] AlVal xa_air_opt_l_fmm_flow_args(auto as, auto tparams, auto n, auto acc) {
  if ((!al_is_pair(as)) || (!al_is_pair(tparams))) {
    return acc;
  } else {
    return xa_air_opt_l_fmm_flow_args(
      al_tail(as),
      al_tail(tparams),
      n,
      [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_head(as)), n)) {
          return al_cons(xa_air_v_param_name(al_head(tparams)), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Pushes onto `acc` the parameters that the `blk-ref` operands among `ops` pass `(var n)` to.
[[nodiscard]] AlVal xa_air_opt_l_fmm_flow_refs(auto ops, auto n, auto blocks, auto blkidx, auto acc) {
  if (!al_is_pair(ops)) {
    return acc;
  } else {
    const auto o = al_head(ops);
    const auto bi = al_if(al_eq(xa_air_v_op_tag(o), al_sym("blk-ref")), [&]() { return al_get(blkidx, xa_air_v_op_arg1(o)); }, [&]() { return nullptr; });
    return xa_air_opt_l_fmm_flow_refs(
      al_tail(ops),
      n,
      blocks,
      blkidx,
      [&]() -> AlVal {
        if (al_is_null(bi)) {
          return acc;
        } else {
          return xa_air_opt_l_fmm_flow_args(
            xa_air_v_op_arg2(o),
            xa_air_blk_params(al_vec_ref(blocks, bi)),
            n,
            acc
          );
        }
      }()
    );
  }
}

/// Pushes onto `acc` every block parameter some terminator of blocks b..nb-1 passes `(var n)` to.
[[nodiscard]] AlVal xa_air_opt_l_fmm_flows(auto blocks, int64_t b, int64_t nb, auto n, auto blkidx, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blocks, b));
    return xa_air_opt_l_fmm_flows(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      n,
      blkidx,
      al_if(al_is_null(tm), [&]() { return acc; }, [&]() { return xa_air_opt_l_fmm_flow_refs(xa_air_term_args(tm), n, blocks, blkidx, acc); })
    );
  }
}

/// True when a name of worklist `wl` reaches, through block-parameter edges, operand name `xn` or `yn`: the select is
/// a loop-carried reduction. A walk past `fuel` names counts as one (keeping the branch is always correct).
[[nodiscard]] AlVal xa_air_opt_l_fmm_carried_p(auto wl, auto seen, auto blocks, auto blkidx, auto xn, auto yn, int64_t fuel) {
  if (al_is_null(wl)) {
    return nullptr;
  } else if (al_has(seen, al_head(wl))) {
    return xa_air_opt_l_fmm_carried_p(al_tail(wl), seen, blocks, blkidx, xn, yn, fuel);
  } else if (al_equal(al_head(wl), xn) || al_equal(al_head(wl), yn) || (fuel <= int64_t{0})) {
    return true;
  } else {
    return xa_air_opt_l_fmm_carried_p(
      xa_air_opt_l_fmm_flows(
        blocks,
        int64_t{0},
        al_len(blocks),
        al_head(wl),
        blkidx,
        al_tail(wl)
      ),
      al_put(seen, al_head(wl), true),
      blocks,
      blkidx,
      xn,
      yn,
      al_fx_sub(fuel, int64_t{1})
    );
  }
}

/// Set of the names worklist `wl` reaches through block-parameter edges (at most `fuel` names): where the selected
/// value travels once its `br` becomes a select.
[[nodiscard]] AlVal xa_air_opt_l_fmm_reach(auto wl, auto seen, auto blocks, auto blkidx, int64_t fuel) {
  if (al_is_null(wl) || (fuel <= int64_t{0})) {
    return seen;
  } else if (al_has(seen, al_head(wl))) {
    return xa_air_opt_l_fmm_reach(al_tail(wl), seen, blocks, blkidx, fuel);
  } else {
    return xa_air_opt_l_fmm_reach(
      xa_air_opt_l_fmm_flows(
        blocks,
        int64_t{0},
        al_len(blocks),
        al_head(wl),
        blkidx,
        al_tail(wl)
      ),
      al_put(seen, al_head(wl), true),
      blocks,
      blkidx,
      al_fx_sub(fuel, int64_t{1})
    );
  }
}

/// The instruction defining SSA name `n` according to `valtbl` (checked against `blocks`), or nil for a block
/// parameter, an unknown name or a stale entry.
[[nodiscard]] AlVal xa_air_opt_l_fmm_def_inst(auto n, auto blocks, auto valtbl) {
  const auto ve = al_get(valtbl, n);
  const auto bi = al_if(al_is_pair(ve), [&]() { return al_nth(int64_t{3}, ve); }, [&]() { return nullptr; });
  const auto ii = al_if(al_is_pair(ve), [&]() { return al_nth(int64_t{4}, ve); }, [&]() { return nullptr; });
  const auto insts = [&]() -> AlVal {
    if (al_is_int(bi) &&
      al_is_int(ii) &&
      (bi >= int64_t{0}) &&
      (bi < al_len(blocks)) &&
      (ii >= int64_t{0})) {
      return xa_air_blk_insts(al_vec_ref(blocks, bi));
    } else {
      return nullptr;
    }
  }();
  const auto ins = al_if(((!al_is_null(insts)) && (ii < al_len(insts))), [&]() { return al_vec_ref(insts, ii); }, [&]() { return nullptr; });
  const auto ds = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_dsts(ins); });
  if (al_is_pair(ds) && al_equal(al_str(al_head(al_head(ds))), al_str(n))) {
    return ins;
  } else {
    return nullptr;
  }
}

/// Base name `n` with `h.refine` / `l.copy` renamings peeled (at most `k` steps), so one vector has one name.
[[nodiscard]] AlVal xa_air_opt_l_fmm_base(auto n, auto blocks, auto valtbl, int64_t k) {
  const auto ins = al_if((k > int64_t{0}), [&]() { return xa_air_opt_l_fmm_def_inst(n, blocks, valtbl); }, [&]() { return nullptr; });
  const auto op = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ins)); });
  const auto a = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
  if ((al_equal(op, "h.refine") || al_equal(op, "l.copy")) &&
    al_is_pair(a) &&
    al_eq(xa_air_v_op_tag(al_head(a)), al_sym("var"))) {
    return xa_air_opt_l_fmm_base(
      xa_air_v_op_arg1(al_head(a)),
      blocks,
      valtbl,
      al_fx_sub(k, int64_t{1})
    );
  } else {
    return n;
  }
}

/// Integer of immediate operand `op` when its magnitude is below 2^28, or nil: with every affine coefficient and
/// constant also kept below 2^28 (xa-air-opt-l-fmm-lin-ok), no product of two of them reaches the 61-bit fixnum range.
[[nodiscard]] AlVal xa_air_opt_l_fmm_imm(auto op) {
  const auto v = al_if((al_is_pair(op) && al_eq(xa_air_v_op_tag(op), al_sym("imm-i"))), [&]() { return xa_air_v_op_arg1(op); }, [&]() { return nullptr; });
  if (al_is_int(v) && (v < int64_t{268435456}) && (v > int64_t{-268435456})) {
    return v;
  } else {
    return nullptr;
  }
}

/// Affine form `(root k c)` of integer operand `op`: its word is `k * U(root) + c`, U(root) the integer of a fixnum val
/// root (word `8 * U`) or the word of an i64 root, through `l.val.bits`, `l.fix.word`, `h.refine`, `l.add` / `l.sub`,
/// constant `l.mul` / `l.shl`, exact `l.sar`, and join parameters (xa-air-opt-l-fmm-lin-param). `(nil 0 c)` is a
/// constant, nil unknown (past `fuel` levels or terms beyond 2^28). One query memoizes every name it reaches
/// (xa-air-opt-l-fmm-lin-m), so a shared operand DAG costs time linear in its size.
[[nodiscard]] AlVal xa_air_opt_l_fmm_lin(auto op, auto blocks, auto blkidx, auto valtbl, int64_t fuel) {
  return al_head(xa_air_opt_l_fmm_lin_m(op, blocks, blkidx, valtbl, fuel, AlMap{}));
}

/// xa-air-opt-l-fmm-lin as `(form . memo)`, where `memo` maps each SSA name already analyzed to its form ('none for
/// unknown).
[[nodiscard]] AlVal xa_air_opt_l_fmm_lin_m(auto op, auto blocks, auto blkidx, auto valtbl, int64_t fuel, auto memo) {
  const auto c = xa_air_opt_l_fmm_imm(op);
  if (!al_is_null(c)) {
    return al_cons(al_list(nullptr, int64_t{0}, c), memo);
  } else if ((fuel <= int64_t{0}) ||
    (!al_is_pair(op)) ||
    (!(al_eq(xa_air_v_op_tag(op), al_sym("var"))))) {
    return al_cons(nullptr, memo);
  } else {
    return xa_air_opt_l_fmm_lin_memo(xa_air_v_op_arg1(op), blocks, blkidx, valtbl, fuel, memo);
  }
}

/// `(form . memo)` of SSA name `n`: its memo entry, or xa-air-opt-l-fmm-lin-name's result recorded under `n`. The name
/// is marked 'none while it is being analyzed, so a cycle through join parameters reads it as unknown.
[[nodiscard]] AlVal xa_air_opt_l_fmm_lin_memo(auto n, auto blocks, auto blkidx, auto valtbl, int64_t fuel, auto memo) {
  const auto hit = al_get(memo, n);
  if (!al_is_null(hit)) {
    return al_cons(al_if(al_eq(hit, al_sym("none")), [&]() { return nullptr; }, [&]() { return hit; }), memo);
  } else {
    const auto r = xa_air_opt_l_fmm_lin_name(
      n,
      blocks,
      blkidx,
      valtbl,
      al_fx_sub(fuel, int64_t{1}),
      al_put(memo, n, al_sym("none"))
    );
    return al_cons(al_head(r), al_put(al_tail(r), n, al_if(al_is_null(al_head(r)), [&]() { return al_sym("none"); }, [&]() { return al_head(r); })));
  }
}

/// `(form . memo)` of SSA name `n` from its defining instruction, or as a block parameter (xa-air-opt-l-fmm-lin-param).
[[nodiscard]] AlVal xa_air_opt_l_fmm_lin_name(auto n, auto blocks, auto blkidx, auto valtbl, int64_t fuel, auto memo) {
  const auto ins = xa_air_opt_l_fmm_def_inst(n, blocks, valtbl);
  const auto o = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ins)); });
  const auto a = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
  if (al_is_null(ins)) {
    return xa_air_opt_l_fmm_lin_param(n, blocks, blkidx, valtbl, fuel, memo);
  } else if (al_equal(o, "l.val.bits") ||
    al_equal(o, "l.fix.word") ||
    al_equal(o, "h.refine") ||
    al_equal(o, "l.copy")) {
    return xa_air_opt_l_fmm_lin_m(al_head(a), blocks, blkidx, valtbl, fuel, memo);
  } else if (al_equal(o, "h.const")) {
    const auto k = xa_air_opt_l_fmm_imm(al_head(a));
    return al_cons(al_if(al_is_null(k), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_fmm_lin_ok(al_list(nullptr, int64_t{0}, al_fx_mul(int64_t{8}, k))); }), memo);
  } else if (al_equal(o, "l.add") ||
    al_equal(o, "l.sub") ||
    al_equal(o, "l.mul") ||
    al_equal(o, "l.shl") ||
    al_equal(o, "l.sar")) {
    return xa_air_opt_l_fmm_lin_bin(o, a, blocks, blkidx, valtbl, fuel, memo);
  } else {
    return al_cons(nullptr, memo);
  }
}

/// `(form . memo)` of binary AIR-L integer op `o` on operand list `a` (xa-air-opt-l-fmm-lin-arith of both forms).
[[nodiscard]] AlVal xa_air_opt_l_fmm_lin_bin(auto o, auto a, auto blocks, auto blkidx, auto valtbl, int64_t fuel, auto memo) {
  const auto p = xa_air_opt_l_fmm_lin_m(al_head(a), blocks, blkidx, valtbl, fuel, memo);
  const auto q = xa_air_opt_l_fmm_lin_m(al_nth(int64_t{1}, a), blocks, blkidx, valtbl, fuel, al_tail(p));
  return al_cons(xa_air_opt_l_fmm_lin_ok(xa_air_opt_l_fmm_lin_arith(o, al_head(p), al_head(q))), al_tail(q));
}

/// Affine form `l` when its coefficient and constant stay below 2^28 (so a product of two terms stays below 2^56),
/// else nil.
[[nodiscard]] AlVal xa_air_opt_l_fmm_lin_ok(auto l) {
  if (al_is_pair(l) &&
    (al_nth(int64_t{1}, l) < int64_t{268435456}) &&
    (al_nth(int64_t{1}, l) > int64_t{-268435456}) &&
    (al_nth(int64_t{2}, l) < int64_t{268435456}) &&
    (al_nth(int64_t{2}, l) > int64_t{-268435456})) {
    return l;
  } else {
    return nullptr;
  }
}

/// Affine form of AIR-L integer op `o` (l.add, l.sub, l.mul, l.shl, l.sar) of affine operands `p` and `q`, or nil:
/// products and shifts need a constant factor (shifts by at most 28), and a right shift only applies when it divides
/// both terms exactly.
[[nodiscard]] AlVal xa_air_opt_l_fmm_lin_arith(auto o, auto p, auto q) {
  if (al_is_null(p) || al_is_null(q)) {
    return nullptr;
  } else if (al_equal(o, "l.add")) {
    return xa_air_opt_l_fmm_lin_sum(p, q, int64_t{1});
  } else if (al_equal(o, "l.sub")) {
    return xa_air_opt_l_fmm_lin_sum(p, q, int64_t{-1});
  } else if (al_equal(o, "l.mul") && al_is_null(al_head(q))) {
    return al_list(
      al_head(p),
      al_fx_mul(al_nth(int64_t{1}, p), al_nth(int64_t{2}, q)),
      al_fx_mul(al_nth(int64_t{2}, p), al_nth(int64_t{2}, q))
    );
  } else if (al_equal(o, "l.mul") && al_is_null(al_head(p))) {
    return al_list(
      al_head(q),
      al_fx_mul(al_nth(int64_t{1}, q), al_nth(int64_t{2}, p)),
      al_fx_mul(al_nth(int64_t{2}, q), al_nth(int64_t{2}, p))
    );
  } else if ((!al_is_null(al_head(q))) ||
    (al_nth(int64_t{2}, q) < int64_t{0}) ||
    (al_nth(int64_t{2}, q) > int64_t{28})) {
    return nullptr;
  } else if (al_equal(o, "l.shl")) {
    return al_list(
      al_head(p),
      al_fx_mul(al_nth(int64_t{1}, p), al_shl(int64_t{1}, al_nth(int64_t{2}, q))),
      al_fx_mul(al_nth(int64_t{2}, p), al_shl(int64_t{1}, al_nth(int64_t{2}, q)))
    );
  } else if (al_equal(o, "l.sar") &&
    (al_mod(al_nth(int64_t{1}, p), al_shl(int64_t{1}, al_nth(int64_t{2}, q))) == int64_t{0}) &&
    (al_mod(al_nth(int64_t{2}, p), al_shl(int64_t{1}, al_nth(int64_t{2}, q))) == int64_t{0})) {
    return al_list(
      al_head(p),
      al_fx_div(al_nth(int64_t{1}, p), al_shl(int64_t{1}, al_nth(int64_t{2}, q))),
      al_fx_div(al_nth(int64_t{2}, p), al_shl(int64_t{1}, al_nth(int64_t{2}, q)))
    );
  } else {
    return nullptr;
  }
}

/// Affine `p + s * q` (s = 1 or -1) when the operands share their root or one is a constant, else nil.
[[nodiscard]] AlVal xa_air_opt_l_fmm_lin_sum(auto p, auto q, int64_t s) {
  if (al_is_null(al_head(q))) {
    return al_list(
      al_head(p),
      al_nth(int64_t{1}, p),
      al_fx_add(al_nth(int64_t{2}, p), al_fx_mul(s, al_nth(int64_t{2}, q)))
    );
  } else if (al_is_null(al_head(p))) {
    return al_list(
      al_head(q),
      al_fx_mul(s, al_nth(int64_t{1}, q)),
      al_fx_add(al_nth(int64_t{2}, p), al_fx_mul(s, al_nth(int64_t{2}, q)))
    );
  } else if (al_equal(al_head(p), al_head(q))) {
    const auto k = al_fx_add(al_nth(int64_t{1}, p), al_fx_mul(s, al_nth(int64_t{1}, q)));
    return al_list(
      al_if((k == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_head(p); }),
      k,
      al_fx_add(al_nth(int64_t{2}, p), al_fx_mul(s, al_nth(int64_t{2}, q)))
    );
  } else {
    return nullptr;
  }
}

/// `(form . memo)` of block parameter `n`: itself as a root (`k` 8 for a val, 1 for an i64) in a loop header, an entry
/// block or when its incoming values disagree, else the common form of the values its non-cold predecessors pass.
[[nodiscard]] AlVal xa_air_opt_l_fmm_lin_param(auto n, auto blocks, auto blkidx, auto valtbl, int64_t fuel, auto memo) {
  const auto ve = al_get(valtbl, n);
  const auto bi = al_if(al_is_pair(ve), [&]() { return al_nth(int64_t{3}, ve); }, [&]() { return nullptr; });
  const auto root = al_list(
    n,
    ((al_is_pair(ve) && al_truthy(xa_air_v_type_is_p(al_nth(int64_t{1}, ve), "val"))) ? int64_t{8} : int64_t{1}),
    int64_t{0}
  );
  const auto tb = al_if((al_is_int(bi) && (bi >= int64_t{0}) && (bi < al_len(blocks))), [&]() { return al_vec_ref(blocks, bi); }, [&]() { return nullptr; });
  if (al_is_null(tb) || al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(tb), "loop-header"))) {
    return al_cons(root, memo);
  } else {
    const auto u = xa_air_opt_l_fmm_lin_in(
      blocks,
      int64_t{0},
      al_len(blocks),
      tb,
      n,
      blkidx,
      valtbl,
      fuel,
      al_cons(al_sym("none"), memo)
    );
    return al_cons(al_if((al_eq(al_head(u), al_sym("none")) || al_eq(al_head(u), al_sym("mixed"))), [&]() { return root; }, [&]() { return al_head(u); }), al_tail(u));
  }
}

/// Unifies the affine forms of the values the terminators of the non-cold blocks b..nb-1 pass to parameter `n` of
/// block `tb`, from state `st` = `(acc . memo)`: `acc` is `'none` before any value, then their common form, or `'mixed`
/// once one differs.
[[nodiscard]] AlVal xa_air_opt_l_fmm_lin_in(auto blocks, int64_t b, int64_t nb, auto tb, auto n, auto blkidx, auto valtbl, int64_t fuel, auto st) {
  if ((b >= nb) || al_eq(al_head(st), al_sym("mixed"))) {
    return st;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto ops = [&]() -> AlVal {
      if (al_is_null(tm) || al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))) {
        return nullptr;
      } else {
        return xa_air_opt_l_fmm_edge_args(
          xa_air_term_args(tm),
          xa_air_blk_name(tb),
          xa_air_opt_l_fmm_param_pos(xa_air_blk_params(tb), n, int64_t{0}),
          nullptr
        );
      }
    }();
    return xa_air_opt_l_fmm_lin_in(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      tb,
      n,
      blkidx,
      valtbl,
      fuel,
      xa_air_opt_l_fmm_lin_join(ops, blocks, blkidx, valtbl, fuel, st)
    );
  }
}

/// Folds the affine forms of operands `ops` into unification state `st` (see xa-air-opt-l-fmm-lin-in).
[[nodiscard]] AlVal xa_air_opt_l_fmm_lin_join(auto ops, auto blocks, auto blkidx, auto valtbl, int64_t fuel, auto st) {
  if ((!al_is_pair(ops)) || al_eq(al_head(st), al_sym("mixed"))) {
    return st;
  } else {
    const auto r = xa_air_opt_l_fmm_lin_m(al_head(ops), blocks, blkidx, valtbl, fuel, al_tail(st));
    const auto l = al_head(r);
    const auto acc = al_head(st);
    return xa_air_opt_l_fmm_lin_join(
      al_tail(ops),
      blocks,
      blkidx,
      valtbl,
      fuel,
      al_cons([&]() -> AlVal {
        if (al_is_null(l)) {
          return al_sym("mixed");
        } else if (al_eq(acc, al_sym("none"))) {
          return l;
        } else if (al_equal(acc, l)) {
          return acc;
        } else {
          return al_sym("mixed");
        }
      }(), al_tail(r))
    );
  }
}

/// Index of the parameter named `n` in block parameter list `ps` (from `i`), or -1.
[[nodiscard]] int64_t xa_air_opt_l_fmm_param_pos(auto ps, auto n, int64_t i) {
  if (!al_is_pair(ps)) {
    return int64_t{-1};
  } else if (al_equal(xa_air_v_param_name(al_head(ps)), n)) {
    return i;
  } else {
    return xa_air_opt_l_fmm_param_pos(al_tail(ps), n, al_fx_add(i, int64_t{1}));
  }
}

/// Pushes onto `acc` the operand at position `k` of every `blk-ref` to block `name` among terminator operands `ops`.
[[nodiscard]] AlVal xa_air_opt_l_fmm_edge_args(auto ops, auto name, int64_t k, auto acc) {
  if ((!al_is_pair(ops)) || (k < int64_t{0})) {
    return acc;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("blk-ref")) &&
    al_equal(xa_air_v_op_arg1(al_head(ops)), name) &&
    (k < xa_list_len(xa_air_v_op_arg2(al_head(ops))))) {
    return xa_air_opt_l_fmm_edge_args(
      al_tail(ops),
      name,
      k,
      al_cons(al_nth(k, xa_air_v_op_arg2(al_head(ops))), acc)
    );
  } else {
    return xa_air_opt_l_fmm_edge_args(al_tail(ops), name, k, acc);
  }
}

/// Per-iteration step of induction root `r` in U(r) units: the common `c / k0` of the incoming values of `r` affine in
/// `r` itself (`(r k0 c)`, a latch's update), or nil when there is none, they differ or the step is 0.
[[nodiscard]] AlVal xa_air_opt_l_fmm_iv_step(auto r, int64_t k0, auto blocks, auto blkidx, auto valtbl) {
  const auto ve = al_get(valtbl, r);
  const auto bi = al_if(al_is_pair(ve), [&]() { return al_nth(int64_t{3}, ve); }, [&]() { return nullptr; });
  const auto tb = al_if((al_is_int(bi) && (bi >= int64_t{0}) && (bi < al_len(blocks))), [&]() { return al_vec_ref(blocks, bi); }, [&]() { return nullptr; });
  const auto pos = al_if(al_is_null(tb), [&]() { return int64_t{-1}; }, [&]() { return xa_air_opt_l_fmm_param_pos(xa_air_blk_params(tb), r, int64_t{0}); });
  const auto ins = [&]() -> AlVal {
    if (pos < int64_t{0}) {
      return nullptr;
    } else {
      return xa_air_opt_l_fmm_all_in(
        blocks,
        int64_t{0},
        al_len(blocks),
        xa_air_blk_name(tb),
        pos,
        nullptr
      );
    }
  }();
  const auto st = xa_air_opt_l_fmm_steps(ins, r, k0, blocks, blkidx, valtbl, al_sym("none"));
  if (al_eq(st, al_sym("none")) || al_eq(st, al_sym("mixed")) || (st == int64_t{0})) {
    return nullptr;
  } else {
    return st;
  }
}

/// Every operand the terminators of blocks b..nb-1 pass at position `k` to block `name`.
[[nodiscard]] AlVal xa_air_opt_l_fmm_all_in(auto blocks, int64_t b, int64_t nb, auto name, int64_t k, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blocks, b));
    return xa_air_opt_l_fmm_all_in(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      name,
      k,
      al_if(al_is_null(tm), [&]() { return acc; }, [&]() { return xa_air_opt_l_fmm_edge_args(xa_air_term_args(tm), name, k, acc); })
    );
  }
}

/// Folds the steps of the incoming values `ops` of root `r` (xa-air-opt-l-fmm-iv-step) into `acc`.
[[nodiscard]] AlVal xa_air_opt_l_fmm_steps(auto ops, auto r, int64_t k0, auto blocks, auto blkidx, auto valtbl, auto acc) {
  if ((!al_is_pair(ops)) || al_eq(acc, al_sym("mixed"))) {
    return acc;
  } else {
    const auto l = xa_air_opt_l_fmm_lin(al_head(ops), blocks, blkidx, valtbl, int64_t{24});
    return xa_air_opt_l_fmm_steps(
      al_tail(ops),
      r,
      k0,
      blocks,
      blkidx,
      valtbl,
      [&]() -> AlVal {
        if (al_is_null(l) || (!(al_equal(al_head(l), r)))) {
          return acc;
        } else if ((!(al_nth(int64_t{1}, l) == k0)) || (!(al_mod(al_nth(int64_t{2}, l), k0) == int64_t{0}))) {
          return al_sym("mixed");
        } else if (al_eq(acc, al_sym("none")) || (acc == al_fx_div(al_nth(int64_t{2}, l), k0))) {
          return al_fx_div(al_nth(int64_t{2}, l), k0);
        } else {
          return al_sym("mixed");
        }
      }()
    );
  }
}

/// Affine byte offset `(root k c)` of memory instruction `ins` (`disp` for l.load / l.store, `idx * scale + disp` for
/// l.loadx / l.storex), or nil.
[[nodiscard]] AlVal xa_air_opt_l_fmm_addr(auto ins, auto blocks, auto blkidx, auto valtbl) {
  const auto o = al_str(xa_air_inst_op(ins));
  const auto a = xa_air_inst_args(ins);
  if ((al_equal(o, "l.load") || al_equal(o, "l.store")) &&
    (!(al_is_null(xa_air_opt_l_fmm_imm(al_nth(int64_t{2}, a)))))) {
    return al_list(nullptr, int64_t{0}, xa_air_opt_l_fmm_imm(al_nth(int64_t{2}, a)));
  } else if (al_equal(o, "l.loadx") || al_equal(o, "l.storex")) {
    const auto l = xa_air_opt_l_fmm_lin(al_nth(int64_t{2}, a), blocks, blkidx, valtbl, int64_t{24});
    const auto s = xa_air_opt_l_fmm_imm(al_nth(int64_t{3}, a));
    const auto d = xa_air_opt_l_fmm_imm(al_nth(int64_t{4}, a));
    if (al_is_null(l) || al_is_null(s) || al_is_null(d)) {
      return nullptr;
    } else {
      return xa_air_opt_l_fmm_lin_ok(
        al_list(
          al_head(l),
          al_fx_mul(al_nth(int64_t{1}, l), s),
          al_fx_add(al_fx_mul(al_nth(int64_t{2}, l), s), d)
        )
      );
    }
  } else {
    return nullptr;
  }
}

/// Pushes onto `acc` `(base addr)` (canonical base, xa-air-opt-l-fmm-addr) for every `l.store` / `l.storex` of `insts`
/// from index `i` whose stored value (its last operand) is a name of set `vals`.
[[nodiscard]] AlVal xa_air_opt_l_fmm_blk_stores(std::vector<AlVal> insts, int64_t i, auto blocks, auto blkidx, auto vals, auto valtbl, auto acc) {
  if (i >= al_len(insts)) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto a = xa_air_inst_args(ins);
    const auto v = [&]() -> AlVal {
      if ((al_equal(op, "l.store") || al_equal(op, "l.storex")) &&
        al_is_pair(a) &&
        al_is_pair(al_tail(a))) {
        return al_head(al_reverse(a));
      } else {
        return nullptr;
      }
    }();
    return xa_air_opt_l_fmm_blk_stores(
      insts,
      al_fx_add(i, int64_t{1}),
      blocks,
      blkidx,
      vals,
      valtbl,
      [&]() -> AlVal {
        if ((!al_is_null(v)) &&
          al_eq(xa_air_v_op_tag(v), al_sym("var")) &&
          al_has(vals, xa_air_v_op_arg1(v)) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a)), al_sym("var"))) {
          return al_cons(al_list(
            xa_air_opt_l_fmm_base(
              xa_air_v_op_arg1(al_nth(int64_t{1}, a)),
              blocks,
              valtbl,
              int64_t{8}
            ),
            xa_air_opt_l_fmm_addr(ins, blocks, blkidx, valtbl)
          ), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// xa-air-opt-l-fmm-blk-stores over blocks b..nb-1.
[[nodiscard]] AlVal xa_air_opt_l_fmm_mem_scan(auto blocks, int64_t b, int64_t nb, auto blkidx, auto vals, auto valtbl, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    return xa_air_opt_l_fmm_mem_scan(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      vals,
      valtbl,
      xa_air_opt_l_fmm_blk_stores(
        xa_air_blk_insts(al_vec_ref(blocks, b)),
        int64_t{0},
        blocks,
        blkidx,
        vals,
        valtbl,
        acc
      )
    );
  }
}

/// `(base addr)` of every `l.load` / `l.loadx` that names of worklist `wl` are, or are computed from through
/// instruction operands (at most `fuel` names, block parameters ending a path), pushed onto `acc`.
[[nodiscard]] AlVal xa_air_opt_l_fmm_loads(auto wl, auto seen, auto blocks, auto blkidx, auto valtbl, int64_t fuel, auto acc) {
  if (al_is_null(wl) || (fuel <= int64_t{0})) {
    return acc;
  } else if (al_is_null(al_head(wl)) || al_has(seen, al_head(wl))) {
    return xa_air_opt_l_fmm_loads(al_tail(wl), seen, blocks, blkidx, valtbl, fuel, acc);
  } else {
    const auto ins = xa_air_opt_l_fmm_def_inst(al_head(wl), blocks, valtbl);
    const auto op = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ins)); });
    const auto a = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
    const auto ld = ((al_equal(op, "l.load") || al_equal(op, "l.loadx")) &&
      al_is_pair(al_tail(a)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a)), al_sym("var")));
    return xa_air_opt_l_fmm_loads(
      xa_air_opt_l_fmm_var_names(a, al_tail(wl)),
      al_put(seen, al_head(wl), true),
      blocks,
      blkidx,
      valtbl,
      al_fx_sub(fuel, int64_t{1}),
      [&]() -> AlVal {
        if (al_truthy(ld)) {
          return al_cons(al_list(
            xa_air_opt_l_fmm_base(
              xa_air_v_op_arg1(al_nth(int64_t{1}, a)),
              blocks,
              valtbl,
              int64_t{8}
            ),
            xa_air_opt_l_fmm_addr(ins, blocks, blkidx, valtbl)
          ), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Pushes onto `acc` the names of the `(var n)` operands of operand list `ops`.
[[nodiscard]] AlVal xa_air_opt_l_fmm_var_names(auto ops, auto acc) {
  if (!al_is_pair(ops)) {
    return acc;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("var"))) {
    return xa_air_opt_l_fmm_var_names(al_tail(ops), al_cons(xa_air_v_op_arg1(al_head(ops)), acc));
  } else {
    return xa_air_opt_l_fmm_var_names(al_tail(ops), acc);
  }
}

/// True when load `ld` reads, a whole positive number of iterations later, the element store `st` writes (both
/// `(base addr)`): one base and root, one nonzero coefficient `k`, and `(c_st - c_ld) / (k * step)` an integer >= 1.
[[nodiscard]] AlVal xa_air_opt_l_fmm_lag_p(auto st, auto ld, auto blocks, auto blkidx, auto valtbl) {
  const auto sa = al_nth(int64_t{1}, st);
  const auto la = al_nth(int64_t{1}, ld);
  const auto r = al_if(al_is_pair(sa), [&]() { return al_head(sa); }, [&]() { return nullptr; });
  const auto k = al_if(al_is_pair(sa), [&]() { return al_nth(int64_t{1}, sa); }, [&]() { return int64_t{0}; });
  const auto ve = al_if(al_is_null(r), [&]() { return nullptr; }, [&]() { return al_get(valtbl, r); });
  const auto dlt = [&]() -> AlVal {
    if ((!al_is_null(r)) &&
      al_equal(al_head(st), al_head(ld)) &&
      al_is_pair(la) &&
      al_equal(al_head(la), r) &&
      (al_nth(int64_t{1}, la) == k) &&
      (!(k == int64_t{0}))) {
      return xa_air_opt_l_fmm_iv_step(
        r,
        ((al_is_pair(ve) && al_truthy(xa_air_v_type_is_p(al_nth(int64_t{1}, ve), "val"))) ? int64_t{8} : int64_t{1}),
        blocks,
        blkidx,
        valtbl
      );
    } else {
      return nullptr;
    }
  }();
  const auto u = al_if(al_is_null(dlt), [&]() { return int64_t{0}; }, [&]() { return al_fx_mul(k, dlt); });
  const auto d = al_if(al_is_null(dlt), [&]() { return int64_t{0}; }, [&]() { return al_fx_sub(al_nth(int64_t{2}, sa), al_nth(int64_t{2}, la)); });
  return ((!(u == int64_t{0})) && (al_mod(d, u) == int64_t{0}) && (al_fx_div(d, u) >= int64_t{1}));
}

/// True when some store of `sts` and load of `lds` satisfy xa-air-opt-l-fmm-lag-p.
[[nodiscard]] AlVal xa_air_opt_l_fmm_any_lag_p(auto sts, auto lds, auto all_lds, auto blocks, auto blkidx, auto valtbl) {
  if (!al_is_pair(sts)) {
    return nullptr;
  } else if (!al_is_pair(lds)) {
    return xa_air_opt_l_fmm_any_lag_p(al_tail(sts), all_lds, all_lds, blocks, blkidx, valtbl);
  } else if (al_truthy(xa_air_opt_l_fmm_lag_p(al_head(sts), al_head(lds), blocks, blkidx, valtbl))) {
    return true;
  } else {
    return xa_air_opt_l_fmm_any_lag_p(sts, al_tail(lds), all_lds, blocks, blkidx, valtbl);
  }
}

/// True when the select is carried through memory: a value it reaches (xa-air-opt-l-fmm-reach from `dst`) is stored to
/// an element that a load feeding operand `x` or `y` reads on a later iteration of the store's induction variable
/// (xa-air-opt-l-fmm-lag-p: a projected Gauss-Seidel sweep reads v[i-1] after writing v[i] = max(...) on the iteration
/// before). A select would put its latency on that recurrence every iteration, while a predicted branch whose taken arm
/// is a fresh load breaks the chain; an in-place v[i] = min(v[i], d) or a store to other elements keeps its select.
[[nodiscard]] AlVal xa_air_opt_l_fmm_mem_carried_p(auto blocks, auto blkidx, auto valtbl, auto dst, auto x, auto y) {
  const auto vals = xa_air_opt_l_fmm_reach(al_list(dst), AlMap{}, blocks, blkidx, int64_t{64});
  const auto sts = xa_air_opt_l_fmm_mem_scan(
    blocks,
    int64_t{0},
    al_len(blocks),
    blkidx,
    vals,
    valtbl,
    nullptr
  );
  const auto lds = [&]() -> AlVal {
    if (al_is_pair(sts)) {
      return xa_air_opt_l_fmm_loads(
        xa_air_opt_l_fmm_var_names(al_list(x, y), nullptr),
        AlMap{},
        blocks,
        blkidx,
        valtbl,
        int64_t{96},
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  return xa_air_opt_l_fmm_any_lag_p(sts, lds, lds, blocks, blkidx, valtbl);
}

/// `(sel shape fcmp-inst)` when block `blk` ends in a fusable min/max `br` (see the section comment), else nil.
[[nodiscard]] AlVal xa_air_opt_l_fmm_match(auto blk, auto blocks, auto blkidx, auto valtbl) {
  const auto term = xa_air_blk_term(blk);
  const auto targs = al_if(((!al_is_null(term)) && al_equal(al_str(xa_air_term_op(term)), "br")), [&]() { return xa_air_term_args(term); }, [&]() { return nullptr; });
  const auto shp = [&]() -> AlVal {
    if (al_is_pair(targs) &&
      (xa_list_len(targs) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, targs)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, targs)), al_sym("blk-ref")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, targs)), al_sym("blk-ref"))) {
      return xa_air_opt_l_fmm_shape(
        al_nth(int64_t{1}, targs),
        al_nth(int64_t{2}, targs),
        term,
        blocks,
        blkidx
      );
    } else {
      return nullptr;
    }
  }();
  const auto insts = xa_air_blk_insts(blk);
  const auto ci = [&]() -> AlVal {
    if (al_is_null(shp)) {
      return nullptr;
    } else {
      return xa_air_opt_l_fmm_def(
        insts,
        al_fx_sub(al_len(insts), int64_t{1}),
        xa_air_v_op_arg1(al_nth(int64_t{0}, targs))
      );
    }
  }();
  const auto cargs = al_if(al_is_null(ci), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ci); });
  const auto pred = al_if((al_is_null(ci) || (!(xa_list_len(cargs) == int64_t{3}))), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_fmm_pred(cargs); });
  const auto tv = al_if(al_is_null(pred), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_fmm_at(al_nth(int64_t{3}, shp), al_nth(int64_t{5}, shp)); });
  const auto fv = al_if(al_is_null(pred), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_fmm_at(al_nth(int64_t{4}, shp), al_nth(int64_t{5}, shp)); });
  if ((!al_is_null(pred)) &&
    al_eq(xa_air_v_op_tag(tv), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(fv), al_sym("var")) &&
    al_truthy(xa_air_v_type_is_p(xa_air_v_op_type(tv, valtbl), "f64")) &&
    al_truthy(xa_air_v_type_is_p(xa_air_v_op_type(fv, valtbl), "f64"))) {
    const auto sel = xa_air_opt_l_fmm_sel(pred, al_nth(int64_t{1}, cargs), al_nth(int64_t{2}, cargs), tv, fv);
    const auto dst = al_if(al_is_null(sel), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_fmm_dest(al_nth(int64_t{3}, shp), al_nth(int64_t{5}, shp), blocks, blkidx); });
    if (al_is_null(sel)) {
      return nullptr;
    } else if ((!al_is_null(dst)) &&
      al_truthy(xa_air_opt_l_fmm_carried_p(
        al_list(dst),
        AlMap{},
        blocks,
        blkidx,
        xa_air_v_op_arg1(al_nth(int64_t{1}, cargs)),
        xa_air_v_op_arg1(al_nth(int64_t{2}, cargs)),
        int64_t{64}
      ))) {
      return nullptr;
    } else if ((!al_is_null(dst)) &&
      al_truthy(xa_air_opt_l_fmm_mem_carried_p(
        blocks,
        blkidx,
        valtbl,
        dst,
        al_nth(int64_t{1}, cargs),
        al_nth(int64_t{2}, cargs)
      ))) {
      return nullptr;
    } else {
      return al_list(sel, shp, ci);
    }
  } else {
    return nullptr;
  }
}

/// Block `blk` rewritten for match `m` (xa-air-opt-l-fmm-match): the select appended as `(= (nm f64) (op p q))` and
/// the `br` replaced by the arms' common terminator taking `nm` at the differing operand.
[[nodiscard]] AlVal xa_air_opt_l_fmm_rewrite(auto blk, auto m, auto nm) {
  const auto sel = al_nth(int64_t{0}, m);
  const auto shp = al_nth(int64_t{1}, m);
  const auto insts = xa_air_blk_insts(blk);
  const auto si = xa_air_mk_inst(
    al_list(al_list(nm, "f64")),
    al_nth(int64_t{0}, sel),
    al_list(al_nth(int64_t{1}, sel), al_nth(int64_t{2}, sel)),
    nullptr,
    xa_air_inst_src(al_nth(int64_t{2}, m)),
    nullptr
  );
  return xa_air_mk_blk(
    xa_air_blk_id(blk),
    xa_air_blk_name(blk),
    xa_air_blk_params(blk),
    xa_air_opt_licm_vec_append(insts, int64_t{0}, al_len(insts), al_list(si), nullptr),
    xa_air_mk_term(
      al_nth(int64_t{0}, shp),
      xa_air_opt_l_fmm_set(
        al_nth(int64_t{3}, shp),
        al_nth(int64_t{5}, shp),
        al_list(al_sym("var"), nm)
      ),
      al_nth(int64_t{2}, shp),
      al_nth(int64_t{1}, shp)
    ),
    xa_air_blk_attrs(blk)
  );
}

/// First `(name . n)` with name `fmm_<n>` (n counting up) unused by the value table and the block index.
[[nodiscard]] AlVal xa_air_opt_l_fmm_fresh(int64_t n, auto valtbl, auto blkidx) {
  const auto nm = al_cat("fmm_", al_str(n));
  if ((!(al_is_null(al_get(valtbl, nm)))) || (!(al_is_null(al_get(blkidx, nm))))) {
    return xa_air_opt_l_fmm_fresh(al_fx_add(n, int64_t{1}), valtbl, blkidx);
  } else {
    return al_cons(nm, n);
  }
}

/// Rewrites every fusable block from index `b` on: `(blocks-in-order . changed)`.
[[nodiscard]] AlVal xa_air_opt_l_fmm_scan(auto blocks, int64_t b, int64_t nb, auto valtbl, auto blkidx, int64_t n, auto acc, auto changed) {
  if (b >= nb) {
    return al_cons(al_reverse(acc), changed);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto m = xa_air_opt_l_fmm_match(blk, blocks, blkidx, valtbl);
    if (al_is_null(m)) {
      return xa_air_opt_l_fmm_scan(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        valtbl,
        blkidx,
        n,
        al_cons(blk, acc),
        changed
      );
    } else {
      const auto nr = xa_air_opt_l_fmm_fresh(n, valtbl, blkidx);
      return xa_air_opt_l_fmm_scan(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        valtbl,
        blkidx,
        al_fx_add(al_tail(nr), int64_t{1}),
        al_cons(xa_air_opt_l_fmm_rewrite(blk, m, al_head(nr)), acc),
        true
      );
    }
  }
}

/// Fuses every branchy f64 min/max `br` of `fn` into l.fmin / l.fmax. It runs on the cleaned CFG (after
/// xa-air-opt-l-fn-core: threaded joins, no dead arm code); a rewrite only drops edges (a duplicate one, or the edges to
/// two arms the block replicates), so block ids stay valid. Arms left without a predecessor are pruned, and DCE drops
/// each `l.fcmp` the `br` was its only use of.
[[nodiscard]] AlVal xa_air_opt_l_fminmax_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  if (al_len(blocks) <= int64_t{1}) {
    return fn;
  } else {
    const auto r = xa_air_opt_l_fmm_scan(
      blocks,
      int64_t{0},
      al_len(blocks),
      xa_air_fn_valtbl(fn),
      xa_air_fn_blkidx(fn),
      int64_t{0},
      nullptr,
      nullptr
    );
    if (al_is_null(al_tail(r))) {
      return fn;
    } else {
      return xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn_bi(fn, xa_air_list_to_vec(al_head(r)), xa_air_fn_blkidx(fn))));
    }
  }
}

/// Counts incoming edges into `!map` `pm` for every `blk-ref` operand in `args`, including the target each `sw-arm` wraps.
// !unique: pm: !map, -> !map
[[nodiscard]] AlMap xa_air_opt_l_dp_count_ops(auto args, auto blkidx, AlMap pm) {
  if (!al_is_pair(args)) {
    return pm;
  } else {
    const auto o = al_head(args);
    const auto tag = xa_air_v_op_tag(o);
    const auto bref = al_if(al_eq(tag, al_sym("sw-arm")), [&]() { return xa_air_v_op_arg2(o); }, [&]() { return o; });
    const auto tname = al_if((al_is_pair(bref) && al_eq(xa_air_v_op_tag(bref), al_sym("blk-ref"))), [&]() { return xa_air_v_op_arg1(bref); }, [&]() { return nullptr; });
    const auto tid = al_if(al_is_null(tname), [&]() { return nullptr; }, [&]() { return al_get(blkidx, tname); });
    return xa_air_opt_l_dp_count_ops(
      al_tail(args),
      blkidx,
      [&]() -> AlVal {
        if (al_is_null(tid)) {
          return pm;
        } else {
          const auto c = al_get(pm, tid);
          return al_put(pm, tid, al_fx_add(al_if(al_is_null(c), [&]() { return int64_t{0}; }, [&]() { return c; }), int64_t{1}));
        }
      }()
    );
  }
}

/// Scans instructions i..n-1 of a block to count abnormal edges (`h.case`/`h.catch.enter`) into `!map` `pm`.
// !unique: pm: !map, -> !map
[[nodiscard]] AlMap xa_air_opt_l_dp_count_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto blkidx, AlMap pm) {
  if (i >= n) {
    return pm;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    return xa_air_opt_l_dp_count_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      blkidx,
      [&]() -> AlVal {
        if ((al_len(op) > int64_t{1}) &&
          (al_at_c<0>(op) == int64_t{104}) &&
          (al_equal(op, "h.case") || al_equal(op, "h.catch.enter"))) {
          return xa_air_opt_l_dp_count_ops(xa_air_inst_args(ins), blkidx, pm);
        } else {
          return pm;
        }
      }()
    );
  }
}

/// Terminator-only incoming edge counter when caller already knows no handler/`h.case` inst targets exist.
// !unique: pm: !map, -> !map
[[nodiscard]] AlMap xa_air_opt_l_dp_pred_counts_noh(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, AlMap pm) {
  if (b >= nb) {
    return pm;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    const AlMap pm1 = al_if((b == int64_t{0}), [&]() { return al_put(pm, int64_t{0}, int64_t{2}); }, [&]() { return pm; }); // !unique
    return xa_air_opt_l_dp_pred_counts_noh(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      al_if(al_is_null(tm), [&]() { return pm1; }, [&]() { return xa_air_opt_l_dp_count_ops(xa_air_term_args(tm), blkidx, pm1); })
    );
  }
}

/// Counts all incoming CFG edges for blocks b..nb-1 into `!map` `pm`; entry (0) and handler blocks are pinned to >= 2.
// !unique: pm: !map, -> !map
[[nodiscard]] AlMap xa_air_opt_l_dp_pred_counts(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, AlMap pm) {
  if (b >= nb) {
    return pm;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const AlMap pm1 = xa_air_opt_l_dp_count_insts(
      insts,
      int64_t{0},
      al_len(insts),
      blkidx,
      al_if(((b == int64_t{0}) || al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler"))), [&]() { return al_put(pm, b, int64_t{2}); }, [&]() { return pm; })
    ); // !unique
    return xa_air_opt_l_dp_pred_counts(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      al_if(al_is_null(tm), [&]() { return pm1; }, [&]() { return xa_air_opt_l_dp_count_ops(xa_air_term_args(tm), blkidx, pm1); })
    );
  }
}

/// True when SSA var `vx` is defined strictly after `vy` in RPO/instruction order (so `vy` dominates `vx`).
[[nodiscard]] AlVal xa_air_opt_l_dp_after_p(auto vx, auto vy, auto valtbl, auto rpo_pos) {
  const auto ex = xa_air_v_val_entry(vx, valtbl);
  const auto ey = xa_air_v_val_entry(vy, valtbl);
  if (al_is_null(ex) || al_is_null(ey)) {
    return nullptr;
  } else {
    const auto rx = xa_air_opt_rn_get(rpo_pos, al_nth(int64_t{3}, ex));
    const auto ry = xa_air_opt_rn_get(rpo_pos, al_nth(int64_t{3}, ey));
    return ((!al_is_null(rx)) &&
      (!al_is_null(ry)) &&
      ((rx > ry) || ((rx == ry) && (al_nth(int64_t{4}, ex) > al_nth(int64_t{4}, ey)))));
  }
}

/// True when SSA var `v` has plain `i64` type and no special refinement facts.
[[nodiscard]] AlVal xa_air_opt_l_dp_plain_i64_p(auto v, auto valtbl) {
  const auto e = xa_air_v_val_entry(v, valtbl);
  return al_and(
    (!al_is_null(e)),
    [&]() -> AlVal {
      return al_and(
        xa_air_v_type_is_p(al_nth(int64_t{1}, e), "i64"),
        [&]() -> AlVal {
          return al_is_null(al_nth(int64_t{2}, e));
        }
      );
    }
  );
}

/// Chooses `(from-var . rep-opnd)` for an `a == b` branch predicate on plain `i64` operands, else nil.
[[nodiscard]] AlVal xa_air_opt_l_dp_eq_pair(auto a, auto b, auto valtbl, auto rpo_pos) {
  const auto ta = xa_air_v_op_tag(a);
  const auto tb = xa_air_v_op_tag(b);
  if (al_eq(ta, al_sym("var")) &&
    al_eq(tb, al_sym("imm-i")) &&
    al_truthy([&]() -> AlVal {
      const auto k = xa_air_v_op_arg1(b);
      return al_and(
        al_is_int(k),
        [&]() -> AlVal {
          return al_and((!al_is_f64(k)), [&]() -> AlVal { return xa_air_l_fixnum_fits(k); });
        }
      );
    }()) &&
    al_truthy(xa_air_opt_l_dp_plain_i64_p(xa_air_v_op_arg1(a), valtbl))) {
    return al_cons(xa_air_v_op_arg1(a), b);
  } else if (al_eq(tb, al_sym("var")) &&
    al_eq(ta, al_sym("imm-i")) &&
    al_truthy([&]() -> AlVal {
      const auto k = xa_air_v_op_arg1(a);
      return al_and(
        al_is_int(k),
        [&]() -> AlVal {
          return al_and((!al_is_f64(k)), [&]() -> AlVal { return xa_air_l_fixnum_fits(k); });
        }
      );
    }()) &&
    al_truthy(xa_air_opt_l_dp_plain_i64_p(xa_air_v_op_arg1(b), valtbl))) {
    return al_cons(xa_air_v_op_arg1(b), a);
  } else if (al_eq(ta, al_sym("var")) &&
    al_eq(tb, al_sym("var")) &&
    al_truthy([&]() -> AlVal {
      const auto va = xa_air_v_op_arg1(a);
      const auto vb = xa_air_v_op_arg1(b);
      return al_and(
        (!(al_equal(va, vb))),
        [&]() -> AlVal {
          return al_and(
            xa_air_opt_l_dp_plain_i64_p(va, valtbl),
            [&]() -> AlVal {
              return xa_air_opt_l_dp_plain_i64_p(vb, valtbl);
            }
          );
        }
      );
    }())) {
    const auto va = xa_air_v_op_arg1(a);
    const auto vb = xa_air_v_op_arg1(b);
    if (al_truthy(xa_air_opt_l_dp_after_p(va, vb, valtbl, rpo_pos))) {
      return al_cons(va, b);
    } else if (al_truthy(xa_air_opt_l_dp_after_p(vb, va, valtbl, rpo_pos))) {
      return al_cons(vb, a);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when instruction `(op attrs)` is an AIR-L/SIMD non-call op that cannot trigger GC (plain ALU, load, store, etc.).
[[nodiscard]] AlVal xa_air_opt_l_dp_noncall_nogc_p(auto op, auto attrs) {
  return al_or(
    al_equal(op, "h.refine"),
    [&]() -> AlVal {
      return al_and(
        (!al_truthy(xa_air_opt_gvn_special_attrs_p(attrs))),
        [&]() -> AlVal {
          return al_and(
            (al_len(op) >= int64_t{3}),
            [&]() -> AlVal {
              return al_and(
                ((al_at_c<0>(op) == int64_t{108}) || (al_at_c<0>(op) == int64_t{118})),
                [&]() -> AlVal {
                  return al_and(
                    (al_at_c<1>(op) == int64_t{46}),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto info = xa_air_op_info(op);
                        return ((!al_is_null(info)) &&
                          al_equal(al_nth(int64_t{0}, info), "l") &&
                          ((al_nth(int64_t{4}, info) & int64_t{156}) == int64_t{0}) &&
                          ((al_nth(int64_t{5}, info) & int64_t{193}) == int64_t{0}) &&
                          (!(al_equal(op, "l.gc.check"))) &&
                          (!(al_equal(op, "l.store.wb"))) &&
                          (!(al_equal(op, "l.sys"))));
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

/// True when `call.rt` has explicit `("nogc" t)`, zero GC/alloc/io effects, and no safepoint attribute.
[[nodiscard]] AlVal xa_air_opt_l_dp_nogc_call_p(auto op, auto attrs) {
  return al_and(
    al_equal(op, "call.rt"),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(attrs),
        [&]() -> AlVal {
          return al_and(
            [&]() -> AlVal {
              const auto ng = xa_air_v_get_attr(attrs, "nogc");
              return ((!al_is_null(ng)) && (!al_is_null(al_tail(ng))));
            }(),
            [&]() -> AlVal {
              return (((al_tail(xa_air_v_attr_eff_mask(attrs, int64_t{0}, nullptr)) & int64_t{28}) == int64_t{0}) &&
                (!(al_truthy(xa_air_v_has_attr_p(attrs, "safepoint")))));
            }
          );
        }
      );
    }
  );
}

/// Key for pure `l.ptr.add` (base var + offset var/imm) or nil.
[[nodiscard]] AlVal xa_air_opt_l_dp_ptr_key(auto args) {
  if (!(al_is_pair(args) && al_is_pair(al_tail(args)))) {
    return nullptr;
  } else {
    const auto a = al_head(args);
    const auto b = al_nth(int64_t{1}, args);
    if (!(al_eq(xa_air_v_op_tag(a), al_sym("var")))) {
      return nullptr;
    } else {
      const auto bn = xa_air_v_op_arg1(a);
      const auto tb = xa_air_v_op_tag(b);
      if (al_eq(tb, al_sym("var"))) {
        return al_cat("v", al_str(al_len(bn)), ":", bn, xa_air_v_op_arg1(b));
      } else if (al_eq(tb, al_sym("imm-i"))) {
        return al_cat("i", al_str(xa_air_v_op_arg1(b)), ":", bn);
      } else {
        return nullptr;
      }
    }
  }
}

/// Key for pure `l.add` of an `i64` var and a small integer immediate, else nil.
[[nodiscard]] AlVal xa_air_opt_l_dp_add_key(auto args) {
  if (!(al_is_pair(args) && al_is_pair(al_tail(args)))) {
    return nullptr;
  } else {
    const auto a = al_head(args);
    const auto b = al_nth(int64_t{1}, args);
    if (al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(b), al_sym("imm-i")) &&
      al_is_int(xa_air_v_op_arg1(b)) &&
      (!al_is_f64(xa_air_v_op_arg1(b)))) {
      return al_cat(al_str(xa_air_v_op_arg1(b)), ":", xa_air_v_op_arg1(a));
    } else if (al_eq(xa_air_v_op_tag(b), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(a), al_sym("imm-i")) &&
      al_is_int(xa_air_v_op_arg1(a)) &&
      (!al_is_f64(xa_air_v_op_arg1(a)))) {
      return al_cat(al_str(xa_air_v_op_arg1(a)), ":", xa_air_v_op_arg1(b));
    } else {
      return nullptr;
    }
  }
}

/// Applies both global CSE substitutions (`gsubst`) and local path-conditioned substitutions (`lsubst`) to `ins`.
[[nodiscard]] AlVal xa_air_opt_l_dp_subst_inst(auto ins, auto gsubst, auto lsubst) {
  const auto i1 = al_if((al_len(gsubst) == int64_t{0}), [&]() { return ins; }, [&]() { return xa_air_opt_subst_inst(ins, gsubst); });
  if (al_len(lsubst) == int64_t{0}) {
    return i1;
  } else {
    return xa_air_opt_subst_inst(i1, lsubst);
  }
}

/// Applies both `gsubst` and `lsubst` to terminator `term`.
[[nodiscard]] AlVal xa_air_opt_l_dp_subst_term(auto term, auto gsubst, auto lsubst) {
  const auto t1 = al_if((al_len(gsubst) == int64_t{0}), [&]() { return term; }, [&]() { return xa_air_opt_subst_term(term, gsubst); });
  if (al_len(lsubst) == int64_t{0}) {
    return t1;
  } else {
    return xa_air_opt_subst_term(t1, lsubst);
  }
}

/// Records `ubnd` and `add1-of-zext32` metadata for a kept `l.add` instruction on `i64`.
[[nodiscard]] AlVal xa_air_opt_l_dp_add_meta(auto d0, auto args, auto ubnd, auto zext32, auto add1) {
  const auto a = al_head(args);
  const auto b = al_nth(int64_t{1}, args);
  const auto av = al_if(al_eq(xa_air_v_op_tag(a), al_sym("var")), [&]() { return xa_air_v_op_arg1(a); }, [&]() { return nullptr; });
  const auto bv = al_if(al_eq(xa_air_v_op_tag(b), al_sym("var")), [&]() { return xa_air_v_op_arg1(b); }, [&]() { return nullptr; });
  const auto ai = al_if(al_eq(xa_air_v_op_tag(a), al_sym("imm-i")), [&]() { return xa_air_v_op_arg1(a); }, [&]() { return nullptr; });
  const auto bi = al_if(al_eq(xa_air_v_op_tag(b), al_sym("imm-i")), [&]() { return xa_air_v_op_arg1(b); }, [&]() { return nullptr; });
  const auto base_v = [&]() -> AlVal {
    if ((!al_is_null(av)) && al_is_int(bi) && (!al_is_f64(bi))) {
      return av;
    } else if ((!al_is_null(bv)) && al_is_int(ai) && (!al_is_f64(ai))) {
      return bv;
    } else {
      return nullptr;
    }
  }();
  const auto c_imm = [&]() -> AlVal {
    if ((!al_is_null(av)) && al_is_int(bi) && (!al_is_f64(bi))) {
      return bi;
    } else if ((!al_is_null(bv)) && al_is_int(ai) && (!al_is_f64(ai))) {
      return ai;
    } else {
      return nullptr;
    }
  }();
  const auto ub0 = al_if(al_is_null(base_v), [&]() { return nullptr; }, [&]() { return al_get(ubnd, base_v); });
  const auto ubnd1 = al_if(((!al_is_null(ub0)) && (c_imm >= int64_t{0}) && ((ub0 + c_imm) <= int64_t{4294967295LL})), [&]() { return al_put(ubnd, d0, (ub0 + c_imm)); }, [&]() { return ubnd; });
  const auto add1_1 = al_if(((!al_is_null(base_v)) && (c_imm == int64_t{1}) && al_has(zext32, base_v)), [&]() { return al_put(add1, d0, base_v); }, [&]() { return add1; });
  return al_cons(ubnd1, add1_1);
}

/// True when `(op args)` produces a value proven in `[0, 4294967295]` (u32-bounded).
[[nodiscard]] AlVal xa_air_opt_l_dp_u32_op_p(auto op, auto args, auto valtbl) {
  return al_or(
    al_and(
      al_equal(op, "l.zext"),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(args),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_tail(args)),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto sty = al_str(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl));
                  return (al_equal(sty, "i32") || al_equal(sty, "i16") || al_equal(sty, "i8") || al_equal(sty, "b1"));
                }();
              }
            );
          }
        );
      }
    ),
    [&]() -> AlVal {
      return al_and(
        al_equal(op, "l.and"),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(args),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_tail(args)),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto b = al_nth(int64_t{1}, args);
                    return (al_eq(xa_air_v_op_tag(b), al_sym("imm-i")) &&
                      al_is_int(xa_air_v_op_arg1(b)) &&
                      (!al_is_f64(xa_air_v_op_arg1(b))) &&
                      (xa_air_v_op_arg1(b) >= int64_t{0}) &&
                      (xa_air_v_op_arg1(b) <= int64_t{4294967295LL}));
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

/// Empty 8-slot dom-prop state `#(lsubst ubnd zext32 add1 ptr-m add-m cmp-m srng)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_empty_st() {
  return std::vector<AlVal>{
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
  };
}

/// True when no instruction in `insts[i..n)` can trigger GC or a safepoint (allows preserving `ptr-m` across `idom`).
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_blk_nogc_p(std::vector<AlVal> insts, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto attrs = xa_air_inst_attrs(ins);
    if (al_truthy(xa_air_opt_l_dp_noncall_nogc_p(op, attrs)) ||
      al_truthy(xa_air_opt_l_dp_nogc_call_p(op, attrs))) {
      return xa_air_opt_l_dp_blk_nogc_p(insts, al_fx_add(i, int64_t{1}), n);
    } else {
      return nullptr;
    }
  }
}

/// True when every block in `blocks[b..nb)` is completely GC-free (no safepoints, allocs, or GC calls).
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_fn_nogc_p(std::vector<AlVal> blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return true;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    if (al_truthy(xa_air_opt_l_dp_blk_nogc_p(insts, int64_t{0}, al_len(insts)))) {
      return xa_air_opt_l_dp_fn_nogc_p(blocks, al_fx_add(b, int64_t{1}), nb);
    } else {
      return nullptr;
    }
  }
}

/// Strips mutable CSE maps from `st`; keeps pure `ptr-m`/`add-m` across `idom`/loops in GC-free `no-tc` functions
/// and preserves immutable `s104:`/`ref:`/`vl:` facts across all dominator merges.
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_pure_st(auto st, auto nogc_notc_p) {
  const auto pm = al_at_c<4>(st);
  const auto am = al_at_c<5>(st);
  const auto pm1 = [&]() -> AlVal {
    if (al_truthy(nogc_notc_p)) {
      return pm;
    } else if (al_len(pm) == int64_t{0}) {
      return pm;
    } else {
      return xa_air_opt_dp_keep_ptr_inv2(pm);
    }
  }();
  const auto am1 = [&]() -> AlVal {
    if (al_truthy(nogc_notc_p)) {
      return am;
    } else if (al_len(am) == int64_t{0}) {
      return am;
    } else {
      return xa_air_opt_dp_keep_vl(am);
    }
  }();
  return std::vector<AlVal>{
    al_at_c<0>(st),
    al_at_c<1>(st),
    al_at_c<2>(st),
    al_at_c<3>(st),
    pm1,
    am1,
    al_at_c<6>(st),
    al_at_c<7>(st),
  };
}

/// True when `opnd` is an `i64` SSA variable or signed 64-bit integer immediate.
[[nodiscard]] AlVal xa_air_opt_l_dp_i64_op_p(auto opnd, auto valtbl) {
  const auto tg = xa_air_v_op_tag(opnd);
  if (al_eq(tg, al_sym("imm-i"))) {
    return xa_air_opt_kb_word_p(xa_air_v_op_arg1(opnd));
  } else if (al_eq(tg, al_sym("var"))) {
    return xa_air_v_type_is_p(xa_air_v_val_type(xa_air_v_op_arg1(opnd), valtbl), "i64");
  } else {
    return nullptr;
  }
}

/// Signed interval `(lo . hi)` (nil = unbounded) for an `i64` operand under `srng`, else nil.
[[nodiscard]] AlVal xa_air_opt_l_dp_op_srng(auto opnd, auto srng) {
  const auto tg = xa_air_v_op_tag(opnd);
  if (al_eq(tg, al_sym("imm-i"))) {
    const auto k = xa_air_v_op_arg1(opnd);
    if (al_truthy(xa_air_opt_kb_word_p(k))) {
      return al_cons(k, k);
    } else {
      return nullptr;
    }
  } else if (al_eq(tg, al_sym("var"))) {
    return al_get(srng, xa_air_v_op_arg1(opnd));
  } else {
    return nullptr;
  }
}

/// Intersects `[nlo, nhi]` into `srng[vn]` (ignoring contradictory intervals where `lo > hi` and skipping no-op puts).
[[nodiscard]] AlVal xa_air_opt_l_dp_srng_tighten(auto srng, auto vn, auto nlo, auto nhi) {
  if (al_is_null(nlo) && al_is_null(nhi)) {
    return srng;
  } else {
    const auto old = al_get(srng, vn);
    const auto olo = al_if(al_is_null(old), [&]() { return nullptr; }, [&]() { return al_head(old); });
    const auto ohi = al_if(al_is_null(old), [&]() { return nullptr; }, [&]() { return al_tail(old); });
    const auto lo = [&]() -> AlVal {
      if (al_is_null(olo)) {
        return nlo;
      } else if (al_is_null(nlo)) {
        return olo;
      } else if (nlo > olo) {
        return nlo;
      } else {
        return olo;
      }
    }();
    const auto hi = [&]() -> AlVal {
      if (al_is_null(ohi)) {
        return nhi;
      } else if (al_is_null(nhi)) {
        return ohi;
      } else if (nhi < ohi) {
        return nhi;
      } else {
        return ohi;
      }
    }();
    if ((!al_is_null(lo)) && (!al_is_null(hi)) && (lo > hi)) {
      return srng;
    } else if ((!al_is_null(old)) && al_equal(lo, olo) && al_equal(hi, ohi)) {
      return srng;
    } else {
      return al_put(srng, vn, al_cons(lo, hi));
    }
  }
}

/// Wrapping-safe signed interval shift by constant `delta` (`var + delta` on 64-bit signed i64).
/// Pre-checks operand bounds before adding so intermediate sums never exceed signed 64-bit range.
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_srng_shift(auto old, auto delta) {
  if (al_is_null(old) || (!al_truthy(xa_air_opt_kb_word_p(delta)))) {
    return nullptr;
  } else {
    const auto olo = al_head(old);
    const auto ohi = al_tail(old);
    if (((!al_is_null(olo)) && (!al_truthy(xa_air_opt_kb_word_p(olo)))) ||
      ((!al_is_null(ohi)) && (!al_truthy(xa_air_opt_kb_word_p(ohi)))) ||
      ((!al_is_null(olo)) && (!al_is_null(ohi)) && (olo > ohi))) {
      return nullptr;
    } else if (delta == int64_t{0}) {
      return old;
    } else if (delta < int64_t{0}) {
      if ((!al_is_null(olo)) && (olo >= (int64_t{-9223372036854775807LL-1} - delta))) {
        const auto lo = (olo + delta);
        const auto hi = al_if(al_is_null(ohi), [&]() { return (int64_t{9223372036854775807LL} + delta); }, [&]() { return (ohi + delta); });
        if (lo <= hi) {
          return al_cons(lo, hi);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else {
      if ((!al_is_null(ohi)) && (ohi <= (int64_t{9223372036854775807LL} - delta))) {
        const auto lo = al_if(al_is_null(olo), [&]() { return (int64_t{-9223372036854775807LL-1} + delta); }, [&]() { return (olo + delta); });
        const auto hi = (ohi + delta);
        if (lo <= hi) {
          return al_cons(lo, hi);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Updates `srng` for one `i64`-producing instruction (`l.add`/`l.sub`/`l.and`/`l.zext`/`l.shl`/`l.shr`/`l.ctz`/`l.clz`/`l.popcnt`).
[[nodiscard]] AlVal xa_air_opt_l_dp_srng_inst(auto d0, auto op, auto args, auto valtbl, auto srng) {
  const auto c2 = [&]() -> AlVal {
    if ((al_len(op) >= int64_t{5}) &&
      (al_at_c<0>(op) == int64_t{108}) &&
      (al_at_c<1>(op) == int64_t{46})) {
      return al_at_c<2>(op);
    } else {
      return int64_t{0};
    }
  }();
  if (!((c2 == int64_t{97}) ||
    (c2 == int64_t{115}) ||
    (c2 == int64_t{122}) ||
    (c2 == int64_t{99}) ||
    (c2 == int64_t{112}) ||
    (c2 == int64_t{110}) ||
    (c2 == int64_t{118}))) {
    return srng;
  } else if (al_equal(op, "l.val.bits")) {
    if (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
      const auto vn = xa_air_v_op_arg1(al_head(args));
      const auto fs = xa_air_v_val_facts(vn, valtbl);
      const auto rg = al_if(al_truthy(xa_air_v_has_fact_p(fs, "fix")), [&]() { return xa_air_opt_kb_param_rng(fs); }, [&]() { return nullptr; });
      if ((!al_is_null(rg)) &&
        ((al_head(rg) * int64_t{8}) >= int64_t{-9223372036854775807LL-1}) &&
        ((al_tail(rg) * int64_t{8}) <= int64_t{9223372036854775807LL})) {
        return al_put(srng, d0, al_cons((al_head(rg) * int64_t{8}), (al_tail(rg) * int64_t{8})));
      } else {
        return srng;
      }
    } else {
      return srng;
    }
  } else if (al_equal(op, "l.ctz") || al_equal(op, "l.clz") || al_equal(op, "l.popcnt")) {
    return al_put(srng, d0, al_cons(int64_t{0}, int64_t{64}));
  } else if (al_equal(op, "l.neg") && al_is_pair(args)) {
    const auto old = xa_air_opt_l_dp_op_srng(al_head(args), srng);
    if ((!al_is_null(old)) &&
      (!al_is_null(al_head(old))) &&
      (!al_is_null(al_tail(old))) &&
      (al_head(old) > int64_t{-9223372036854775807LL-1})) {
      return al_put(srng, d0, al_cons((int64_t{0} - al_tail(old)), (int64_t{0} - al_head(old))));
    } else {
      return srng;
    }
  } else if (!(al_is_pair(args) && al_is_pair(al_tail(args)))) {
    return srng;
  } else if (al_equal(op, "l.add") || al_equal(op, "l.sub")) {
    const auto a = al_head(args);
    const auto b = al_nth(int64_t{1}, args);
    const auto sub_p = al_equal(op, "l.sub");
    const auto ta = xa_air_v_op_tag(a);
    const auto tb = xa_air_v_op_tag(b);
    if (al_eq(ta, al_sym("imm-i")) &&
      al_eq(tb, al_sym("imm-i")) &&
      al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(a))) &&
      al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(b)))) {
      const auto v = xa_air_opt_kb_wrap(al_if(al_truthy(sub_p), [&]() { return (xa_air_v_op_arg1(a) - xa_air_v_op_arg1(b)); }, [&]() { return (xa_air_v_op_arg1(a) + xa_air_v_op_arg1(b)); }));
      return al_put(srng, d0, al_cons(v, v));
    } else if (al_eq(ta, al_sym("var")) &&
      al_eq(tb, al_sym("imm-i")) &&
      al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(b)))) {
      const auto k = xa_air_v_op_arg1(b);
      const auto r = [&]() -> AlVal {
        if (al_truthy(sub_p) && (k == int64_t{-9223372036854775807LL-1})) {
          return nullptr;
        } else {
          return xa_air_opt_l_dp_srng_shift(
            al_get(srng, xa_air_v_op_arg1(a)),
            al_if(al_truthy(sub_p), [&]() { return (int64_t{0} - k); }, [&]() { return k; })
          );
        }
      }();
      if (al_is_null(r)) {
        return srng;
      } else {
        return al_put(srng, d0, r);
      }
    } else if ((!al_truthy(sub_p)) &&
      al_eq(tb, al_sym("var")) &&
      al_eq(ta, al_sym("imm-i")) &&
      al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(a)))) {
      const auto r = xa_air_opt_l_dp_srng_shift(al_get(srng, xa_air_v_op_arg1(b)), xa_air_v_op_arg1(a));
      if (al_is_null(r)) {
        return srng;
      } else {
        return al_put(srng, d0, r);
      }
    } else if (al_eq(ta, al_sym("var")) && al_eq(tb, al_sym("var"))) {
      const auto r = xa_air_opt_l_dp_srng_binop(
        sub_p,
        al_get(srng, xa_air_v_op_arg1(a)),
        al_get(srng, xa_air_v_op_arg1(b))
      );
      if (al_is_null(r)) {
        return srng;
      } else {
        return al_put(srng, d0, r);
      }
    } else {
      return srng;
    }
  } else if (al_equal(op, "l.and")) {
    const auto a = al_head(args);
    const auto b = al_nth(int64_t{1}, args);
    const auto k = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(b), al_sym("imm-i")) &&
        al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(b))) &&
        (xa_air_v_op_arg1(b) >= int64_t{0})) {
        return xa_air_v_op_arg1(b);
      } else if (al_eq(xa_air_v_op_tag(a), al_sym("imm-i")) &&
        al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(a))) &&
        (xa_air_v_op_arg1(a) >= int64_t{0})) {
        return xa_air_v_op_arg1(a);
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(k)) {
      return srng;
    } else {
      return al_put(srng, d0, al_cons(int64_t{0}, k));
    }
  } else if (al_equal(op, "l.zext")) {
    const auto w = xa_air_opt_kb_width(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl));
    if (w > int64_t{0}) {
      return al_put(srng, d0, al_cons(int64_t{0}, (xa_air_opt_kb_pow2(w) - int64_t{1})));
    } else {
      return srng;
    }
  } else if (al_equal(op, "l.sext")) {
    const auto w = xa_air_opt_kb_width(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl));
    if (w > int64_t{0}) {
      const auto h = xa_air_opt_kb_pow2(al_fx_sub(w, int64_t{1}));
      return al_put(srng, d0, al_cons((int64_t{0} - h), (h - int64_t{1})));
    } else {
      return srng;
    }
  } else if (al_equal(op, "l.shl") &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
    al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(al_nth(int64_t{1}, args))))) {
    const auto k = xa_air_opt_kb_shcount(xa_air_v_op_arg1(al_nth(int64_t{1}, args)));
    const auto old = al_get(srng, xa_air_v_op_arg1(al_head(args)));
    if ((!al_is_null(old)) &&
      (!al_is_null(al_head(old))) &&
      (!al_is_null(al_tail(old))) &&
      (k <= int64_t{62})) {
      const auto p2 = xa_air_opt_kb_pow2(k);
      const auto lo = (al_head(old) * p2);
      const auto hi = (al_tail(old) * p2);
      if ((lo >= int64_t{-9223372036854775807LL-1}) && (hi <= int64_t{9223372036854775807LL})) {
        return al_put(srng, d0, al_cons(lo, hi));
      } else {
        return srng;
      }
    } else {
      return srng;
    }
  } else if (al_equal(op, "l.sar") &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
    al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(al_nth(int64_t{1}, args))))) {
    const auto k = xa_air_opt_kb_shcount(xa_air_v_op_arg1(al_nth(int64_t{1}, args)));
    const auto old = xa_air_opt_l_dp_op_srng(al_head(args), srng);
    const auto lo0 = al_if(((!al_is_null(old)) && (!al_is_null(al_head(old)))), [&]() { return al_head(old); }, [&]() { return int64_t{-9223372036854775807LL-1}; });
    const auto hi0 = al_if(((!al_is_null(old)) && (!al_is_null(al_tail(old)))), [&]() { return al_tail(old); }, [&]() { return int64_t{9223372036854775807LL}; });
    return al_put(srng, d0, al_cons(xa_air_dp_sar_exact(lo0, k), xa_air_dp_sar_exact(hi0, k)));
  } else if (al_equal(op, "l.shr") &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
    al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(al_nth(int64_t{1}, args))))) {
    const auto k = xa_air_opt_kb_shcount(xa_air_v_op_arg1(al_nth(int64_t{1}, args)));
    if (k >= int64_t{1}) {
      const auto old = xa_air_opt_l_dp_op_srng(al_head(args), srng);
      const auto nn = ((!al_is_null(old)) && (!al_is_null(al_head(old))) && (al_head(old) >= int64_t{0}));
      const auto nlo = al_if(al_truthy(nn), [&]() { return xa_air_opt_kb_shr(al_head(old), k); }, [&]() { return int64_t{0}; });
      const auto nhi = al_if((al_truthy(nn) && (!al_is_null(al_tail(old)))), [&]() { return xa_air_opt_kb_shr(al_tail(old), k); }, [&]() { return (xa_air_opt_kb_pow2(al_fx_sub(int64_t{64}, k)) - int64_t{1}); });
      return al_put(srng, d0, al_cons(nlo, nhi));
    } else {
      return srng;
    }
  } else {
    return srng;
  }
}

/// Evaluates an `i64` comparison `op` on intervals `ra`/`rb`; returns `'true`, `'false`, or nil.
[[nodiscard]] AlVal xa_air_opt_l_dp_eval_srng_cmp(auto op, auto a, auto b, auto srng) {
  const auto ra = xa_air_opt_l_dp_op_srng(a, srng);
  const auto rb = xa_air_opt_l_dp_op_srng(b, srng);
  if (al_is_null(ra) && al_is_null(rb)) {
    return nullptr;
  } else {
    const auto alo = al_if(al_is_null(ra), [&]() { return nullptr; }, [&]() { return al_head(ra); });
    const auto ahi = al_if(al_is_null(ra), [&]() { return nullptr; }, [&]() { return al_tail(ra); });
    const auto blo = al_if(al_is_null(rb), [&]() { return nullptr; }, [&]() { return al_head(rb); });
    const auto bhi = al_if(al_is_null(rb), [&]() { return nullptr; }, [&]() { return al_tail(rb); });
    const auto nn = ((!al_is_null(alo)) && (alo >= int64_t{0}) && (!al_is_null(blo)) && (blo >= int64_t{0}));
    const auto sop = [&]() -> AlVal {
      if (al_truthy(nn) && al_equal(op, "l.ult")) {
        return "l.lt";
      } else if (al_truthy(nn) && al_equal(op, "l.ule")) {
        return "l.le";
      } else if (al_truthy(nn) && al_equal(op, "l.ugt")) {
        return "l.gt";
      } else if (al_truthy(nn) && al_equal(op, "l.uge")) {
        return "l.ge";
      } else {
        return op;
      }
    }();
    if (al_equal(sop, "l.lt")) {
      if ((!al_is_null(ahi)) && (!al_is_null(blo)) && (ahi < blo)) {
        return al_sym("true");
      } else if ((!al_is_null(alo)) && (!al_is_null(bhi)) && (alo >= bhi)) {
        return al_sym("false");
      } else {
        return nullptr;
      }
    } else if (al_equal(sop, "l.le")) {
      if ((!al_is_null(ahi)) && (!al_is_null(blo)) && (ahi <= blo)) {
        return al_sym("true");
      } else if ((!al_is_null(alo)) && (!al_is_null(bhi)) && (alo > bhi)) {
        return al_sym("false");
      } else {
        return nullptr;
      }
    } else if (al_equal(sop, "l.gt")) {
      if ((!al_is_null(alo)) && (!al_is_null(bhi)) && (alo > bhi)) {
        return al_sym("true");
      } else if ((!al_is_null(ahi)) && (!al_is_null(blo)) && (ahi <= blo)) {
        return al_sym("false");
      } else {
        return nullptr;
      }
    } else if (al_equal(sop, "l.ge")) {
      if ((!al_is_null(alo)) && (!al_is_null(bhi)) && (alo >= bhi)) {
        return al_sym("true");
      } else if ((!al_is_null(ahi)) && (!al_is_null(blo)) && (ahi < blo)) {
        return al_sym("false");
      } else {
        return nullptr;
      }
    } else if (al_equal(sop, "l.eq") || al_equal(sop, "l.ne")) {
      const auto eqp = al_equal(sop, "l.eq");
      if ((!al_is_null(alo)) &&
        (!al_is_null(ahi)) &&
        (!al_is_null(blo)) &&
        (!al_is_null(bhi)) &&
        (alo == ahi) &&
        (blo == bhi) &&
        (alo == blo)) {
        if (al_truthy(eqp)) {
          return al_sym("true");
        } else {
          return al_sym("false");
        }
      } else if (((!al_is_null(ahi)) && (!al_is_null(blo)) && (ahi < blo)) ||
        ((!al_is_null(bhi)) && (!al_is_null(alo)) && (bhi < alo))) {
        if (al_truthy(eqp)) {
          return al_sym("false");
        } else {
          return al_sym("true");
        }
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Logical negation of a comparison opcode string for false-edge refinement.
[[nodiscard]] AlVal xa_air_opt_l_dp_neg_cmp(auto op) {
  if (al_equal(op, "l.lt")) {
    return "l.ge";
  } else if (al_equal(op, "l.ge")) {
    return "l.lt";
  } else if (al_equal(op, "l.le")) {
    return "l.gt";
  } else if (al_equal(op, "l.gt")) {
    return "l.le";
  } else if (al_equal(op, "l.ult")) {
    return "l.uge";
  } else if (al_equal(op, "l.uge")) {
    return "l.ult";
  } else if (al_equal(op, "l.ule")) {
    return "l.ugt";
  } else if (al_equal(op, "l.ugt")) {
    return "l.ule";
  } else if (al_equal(op, "l.eq")) {
    return "l.ne";
  } else if (al_equal(op, "l.ne")) {
    return "l.eq";
  } else {
    return "";
  }
}

/// Refines `srng` from an `i64` comparison `(op a b)` holding with polarity `pol`.
[[nodiscard]] AlVal xa_air_opt_l_dp_srng_edge(auto cinfo, auto pol, auto valtbl, auto srng) {
  const auto a = al_nth(int64_t{1}, cinfo);
  const auto b = al_nth(int64_t{2}, cinfo);
  const auto ra = xa_air_opt_l_dp_op_srng(a, srng);
  const auto rb = xa_air_opt_l_dp_op_srng(b, srng);
  if ((al_is_null(ra) && al_is_null(rb)) ||
    (!(al_truthy(xa_air_opt_l_dp_i64_op_p(a, valtbl)) &&
      al_truthy(xa_air_opt_l_dp_i64_op_p(b, valtbl))))) {
    return srng;
  } else {
    const auto op0 = al_head(cinfo);
    const auto op = al_if(al_truthy(pol), [&]() { return op0; }, [&]() { return xa_air_opt_l_dp_neg_cmp(op0); });
    const auto av = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
        al_truthy(xa_air_opt_l_dp_plain_i64_p(xa_air_v_op_arg1(a), valtbl))) {
        return xa_air_v_op_arg1(a);
      } else {
        return nullptr;
      }
    }();
    const auto bv = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(b), al_sym("var")) &&
        al_truthy(xa_air_opt_l_dp_plain_i64_p(xa_air_v_op_arg1(b), valtbl))) {
        return xa_air_v_op_arg1(b);
      } else {
        return nullptr;
      }
    }();
    const auto alo = al_if(al_is_null(ra), [&]() { return nullptr; }, [&]() { return al_head(ra); });
    const auto ahi = al_if(al_is_null(ra), [&]() { return nullptr; }, [&]() { return al_tail(ra); });
    const auto blo = al_if(al_is_null(rb), [&]() { return nullptr; }, [&]() { return al_head(rb); });
    const auto bhi = al_if(al_is_null(rb), [&]() { return nullptr; }, [&]() { return al_tail(rb); });
    if (al_equal(op, "l.lt")) {
      const auto s1 = al_if((al_truthy(av) && (!al_is_null(bhi)) && (bhi > int64_t{-9223372036854775807LL-1})), [&]() { return xa_air_opt_l_dp_srng_tighten(srng, av, nullptr, (bhi - int64_t{1})); }, [&]() { return srng; });
      if (al_truthy(bv) && (!al_is_null(alo)) && (alo < int64_t{9223372036854775807LL})) {
        return xa_air_opt_l_dp_srng_tighten(s1, bv, (alo + int64_t{1}), nullptr);
      } else {
        return s1;
      }
    } else if (al_equal(op, "l.le")) {
      const auto s1 = al_if((al_truthy(av) && (!al_is_null(bhi))), [&]() { return xa_air_opt_l_dp_srng_tighten(srng, av, nullptr, bhi); }, [&]() { return srng; });
      if (al_truthy(bv) && (!al_is_null(alo))) {
        return xa_air_opt_l_dp_srng_tighten(s1, bv, alo, nullptr);
      } else {
        return s1;
      }
    } else if (al_equal(op, "l.gt")) {
      return xa_air_opt_l_dp_srng_edge(al_list("l.lt", b, a), true, valtbl, srng);
    } else if (al_equal(op, "l.ge")) {
      return xa_air_opt_l_dp_srng_edge(al_list("l.le", b, a), true, valtbl, srng);
    } else if (al_equal(op, "l.ult")) {
      const auto s1 = [&]() -> AlVal {
        if (al_truthy(av) &&
          (!al_is_null(blo)) &&
          (blo >= int64_t{0}) &&
          (!al_is_null(bhi)) &&
          (bhi >= int64_t{1}) &&
          (bhi <= int64_t{9223372036854775807LL})) {
          return xa_air_opt_l_dp_srng_tighten(srng, av, int64_t{0}, (bhi - int64_t{1}));
        } else {
          return srng;
        }
      }();
      if (al_truthy(bv) &&
        (!al_is_null(alo)) &&
        (alo >= int64_t{0}) &&
        (!al_is_null(blo)) &&
        (blo >= int64_t{0}) &&
        (alo < int64_t{9223372036854775807LL})) {
        return xa_air_opt_l_dp_srng_tighten(s1, bv, (alo + int64_t{1}), nullptr);
      } else {
        return s1;
      }
    } else if (al_equal(op, "l.ule")) {
      const auto s1 = [&]() -> AlVal {
        if (al_truthy(av) &&
          (!al_is_null(blo)) &&
          (blo >= int64_t{0}) &&
          (!al_is_null(bhi)) &&
          (bhi >= int64_t{0}) &&
          (bhi <= int64_t{9223372036854775807LL})) {
          return xa_air_opt_l_dp_srng_tighten(srng, av, int64_t{0}, bhi);
        } else {
          return srng;
        }
      }();
      if (al_truthy(bv) &&
        (!al_is_null(alo)) &&
        (alo >= int64_t{0}) &&
        (!al_is_null(blo)) &&
        (blo >= int64_t{0})) {
        return xa_air_opt_l_dp_srng_tighten(s1, bv, alo, nullptr);
      } else {
        return s1;
      }
    } else if (al_equal(op, "l.ugt")) {
      const auto s1 = [&]() -> AlVal {
        if (al_truthy(bv) &&
          (!al_is_null(alo)) &&
          (alo >= int64_t{0}) &&
          (!al_is_null(ahi)) &&
          (ahi >= int64_t{1}) &&
          (ahi <= int64_t{9223372036854775807LL})) {
          return xa_air_opt_l_dp_srng_tighten(srng, bv, int64_t{0}, (ahi - int64_t{1}));
        } else {
          return srng;
        }
      }();
      if (al_truthy(av) &&
        (!al_is_null(alo)) &&
        (alo >= int64_t{0}) &&
        (!al_is_null(blo)) &&
        (blo >= int64_t{0}) &&
        (blo < int64_t{9223372036854775807LL})) {
        return xa_air_opt_l_dp_srng_tighten(s1, av, (blo + int64_t{1}), nullptr);
      } else {
        return s1;
      }
    } else if (al_equal(op, "l.uge")) {
      const auto s1 = [&]() -> AlVal {
        if (al_truthy(bv) &&
          (!al_is_null(alo)) &&
          (alo >= int64_t{0}) &&
          (!al_is_null(ahi)) &&
          (ahi >= int64_t{0}) &&
          (ahi <= int64_t{9223372036854775807LL})) {
          return xa_air_opt_l_dp_srng_tighten(srng, bv, int64_t{0}, ahi);
        } else {
          return srng;
        }
      }();
      if (al_truthy(av) &&
        (!al_is_null(alo)) &&
        (alo >= int64_t{0}) &&
        (!al_is_null(blo)) &&
        (blo >= int64_t{0})) {
        return xa_air_opt_l_dp_srng_tighten(s1, av, blo, nullptr);
      } else {
        return s1;
      }
    } else if (al_equal(op, "l.eq")) {
      const auto s1 = al_if((al_truthy(av) && (!al_is_null(rb))), [&]() { return xa_air_opt_l_dp_srng_tighten(srng, av, blo, bhi); }, [&]() { return srng; });
      if (al_truthy(bv) && (!al_is_null(ra))) {
        return xa_air_opt_l_dp_srng_tighten(s1, bv, alo, ahi);
      } else {
        return s1;
      }
    } else {
      return srng;
    }
  }
}

/// Key for pure `l.add`/`l.sub` of an `i64` var and an integer immediate, normalized to `delta:var`.
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_sub_key(auto args) {
  if (al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i"))) {
    const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
    if (al_truthy(xa_air_opt_kb_word_p(k)) && (k > int64_t{-9223372036854775807LL-1})) {
      return al_cat(al_str((int64_t{0} - k)), ":", xa_air_v_op_arg1(al_head(args)));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when every predecessor of `tid` in `ps` is either `from-b` or dominated by `tid` (backedge).
// local
[[nodiscard]] AlVal xa_air_opt_l_dp_all_entry_or_be_p(auto ps, auto from_b, auto tid, auto idom) {
  if (al_is_null(ps)) {
    return true;
  } else if ((al_head(ps) == from_b) || al_truthy(xa_air_v_dom_p(tid, al_head(ps), idom))) {
    return xa_air_opt_l_dp_all_entry_or_be_p(al_tail(ps), from_b, tid, idom);
  } else {
    return nullptr;
  }
}

/// True when `from-b -> tid` is the unique non-backedge entry into natural loop header `tid`.
[[nodiscard]] AlVal xa_air_opt_l_dp_loop_entry_p(auto from_b, auto tid, auto preds_m, auto idom) {
  return al_and(
    al_equal(al_get(idom, tid), from_b),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto ps = al_get(preds_m, tid);
        return al_and(
          al_is_pair(ps),
          [&]() -> AlVal {
            return al_and(
              (!(al_truthy(xa_air_v_dom_p(tid, from_b, idom)))),
              [&]() -> AlVal {
                return xa_air_opt_l_dp_all_entry_or_be_p(ps, from_b, tid, idom);
              }
            );
          }
        );
      }();
    }
  );
}

/// Walks instructions i..n-1 of one block updating local state `st = #(lsubst ubnd zext32 add1 ptr-m add-m cmp-m srng)`
/// and global CSE map `gsubst`. Returns `(new-insts st1 gsubst1 chg)`.
[[nodiscard]] AlVal xa_air_opt_l_dp_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto st, auto gsubst, auto valtbl, auto no_tc_p, auto blocks, auto shl3_bad, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }),
      st,
      gsubst,
      chg,
      shl3_bad
    );
  } else {
    const auto lsubst = al_at_c<0>(st);
    const auto ubnd = al_at_c<1>(st);
    const auto zext32 = al_at_c<2>(st);
    const auto add1 = al_at_c<3>(st);
    const auto ptr_m = al_at_c<4>(st);
    const auto add_m = al_at_c<5>(st);
    const auto cmp_m = al_at_c<6>(st);
    const auto srng = al_at_c<7>(st);
    const auto orig = al_vec_ref(insts, i);
    const auto ins = xa_air_opt_l_dp_subst_inst(orig, gsubst, lsubst);
    const auto sub_chg = al_or(chg, [&]() -> AlVal { return (!(al_eq(orig, ins))); });
    const auto dsts = xa_air_inst_dsts(ins);
    const auto one = (al_is_pair(dsts) && al_is_null(al_tail(dsts)));
    const auto d0 = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    const auto dty0 = al_if(al_truthy(one), [&]() { return xa_air_v_param_type(al_head(dsts)); }, [&]() { return ""; });
    const auto dty = al_if(al_is_str(dty0), [&]() { return dty0; }, [&]() { return al_str(dty0); });
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto args = xa_air_inst_args(ins);
    const auto attrs = xa_air_inst_attrs(ins);
    const auto facts = xa_air_inst_facts(ins);
    const auto has_ptr = (al_len(ptr_m) > int64_t{0});
    const auto has_add = (al_len(add_m) > int64_t{0});
    const auto keep_ptr = al_if((al_truthy(has_ptr) || al_truthy(has_add)), [&]() { return xa_air_opt_l_dp_noncall_nogc_p(op, attrs); }, [&]() { return true; });
    const auto keep_add = al_or(
      keep_ptr,
      [&]() -> AlVal {
        return al_and(no_tc_p, [&]() -> AlVal { return xa_air_opt_l_dp_nogc_call_p(op, attrs); });
      }
    );
    const auto ptr_m0a = al_if(((!al_truthy(has_ptr)) || al_truthy(keep_ptr)), [&]() { return ptr_m; }, [&]() { return xa_air_opt_dp_keep_ptr_inv2(ptr_m); });
    const auto ref_src = [&]() -> AlVal {
      if (al_truthy(one) &&
        al_equal(op, "h.refine") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
        return xa_air_v_op_arg1(al_head(args));
      } else if (al_truthy(one) &&
        al_equal(dty, "val") &&
        al_equal(op, "call.rt") &&
        al_is_pair(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
        al_truthy([&]() -> AlVal {
          const auto rtn = xa_air_v_callee_name(args);
          return al_or(
            xa_air_opt_dp_len_pres_rt_p(rtn),
            [&]() -> AlVal {
              return ((al_equal(rtn, "rt_fbip_vec_set") || al_equal(rtn, "rt_b_vec_set")) &&
                al_has(ptr_m0a, al_cat("s104:", xa_air_opt_dp_ref_get(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), ptr_m0a))));
            }
          );
        }())) {
        return xa_air_v_op_arg1(al_nth(int64_t{1}, args));
      } else {
        return nullptr;
      }
    }();
    const auto ptr_m0 = [&]() -> AlVal {
      if (al_is_null(ref_src)) {
        return ptr_m0a;
      } else {
        const auto p0 = al_put(ptr_m0a, al_cat("ref:", d0), xa_air_opt_dp_ref_get(ref_src, ptr_m0a));
        const auto lb = al_if(al_equal(op, "h.refine"), [&]() { return al_get(ptr_m0a, al_cat("lbv:", ref_src)); }, [&]() { return nullptr; });
        if (al_is_null(lb)) {
          return p0;
        } else {
          return al_put(p0, al_cat("lbv:", d0), lb);
        }
      }
    }();
    const auto add_m0 = al_if(((!al_truthy(has_add)) || al_truthy(keep_add)), [&]() { return add_m; }, [&]() { return xa_air_opt_dp_keep_vl(add_m); });
    const auto srng1 = al_if((al_truthy(one) && al_equal(dty, "i64")), [&]() { return xa_air_opt_l_dp_srng_inst(d0, op, args, valtbl, srng); }, [&]() { return srng; });
    const auto dp_ex = al_if((al_truthy(one) && al_equal(dty, "i64")), [&]() { return xa_air_opt_dp_track_i64(d0, op, args, valtbl, ptr_m0, srng1); }, [&]() { return nullptr; });
    const auto ptr_m1a = al_if(al_is_null(dp_ex), [&]() { return ptr_m0; }, [&]() { return al_head(dp_ex); });
    const auto ptr_m1 = al_if(al_truthy(one), [&]() { return xa_air_opt_dp_track_rel(d0, dty, op, args, valtbl, ptr_m1a); }, [&]() { return ptr_m1a; });
    const auto srng2 = al_if(al_is_null(dp_ex), [&]() { return srng1; }, [&]() { return al_tail(dp_ex); });
    const auto fsub = xa_air_opt_dp_fast_sub(one, op, dty, args, facts, attrs, valtbl, ptr_m1, add_m0);
    const auto keep_acc = [&]() -> AlVal {
      if (al_truthy(chg)) {
        return al_cons(ins, acc);
      } else if (al_truthy(sub_chg)) {
        return al_cons(ins, xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr));
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(fsub)) {
      const auto ft = al_head(fsub);
      const auto fv = al_tail(fsub);
      if (al_eq(ft, al_sym("imm"))) {
        return xa_air_opt_l_dp_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          std::vector<AlVal>{
            lsubst,
            ubnd,
            zext32,
            add1,
            ptr_m1,
            add_m0,
            cmp_m,
            al_put(srng2, d0, al_cons(fv, fv)),
          },
          al_put(gsubst, d0, al_list(al_sym("imm-i"), fv)),
          valtbl,
          no_tc_p,
          blocks,
          shl3_bad,
          al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); }),
          true
        );
      } else if (al_eq(ft, al_sym("hit"))) {
        return xa_air_opt_l_dp_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          std::vector<AlVal>{lsubst, ubnd, zext32, add1, ptr_m1, add_m0, cmp_m, srng2},
          al_put(gsubst, d0, al_list(al_sym("var"), fv)),
          valtbl,
          no_tc_p,
          blocks,
          shl3_bad,
          al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); }),
          true
        );
      } else {
        return xa_air_opt_l_dp_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          std::vector<AlVal>{
            lsubst,
            ubnd,
            zext32,
            add1,
            ptr_m1,
            al_put(add_m0, fv, d0),
            cmp_m,
            srng2,
          },
          gsubst,
          valtbl,
          no_tc_p,
          blocks,
          shl3_bad,
          keep_acc,
          sub_chg
        );
      }
    } else if (al_truthy(one) &&
      al_equal(op, "l.i64.to.ptr") &&
      al_equal(dty, "ptr") &&
      al_is_null(facts) &&
      al_is_null(attrs) &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
      const auto pk = al_cat("pfi:", xa_air_v_op_arg1(al_head(args)));
      const auto hit = al_get(ptr_m1, pk);
      if (!al_is_null(hit)) {
        return xa_air_opt_l_dp_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          std::vector<AlVal>{lsubst, ubnd, zext32, add1, ptr_m1, add_m0, cmp_m, srng},
          al_put(gsubst, d0, al_list(al_sym("var"), hit)),
          valtbl,
          no_tc_p,
          blocks,
          shl3_bad,
          al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); }),
          true
        );
      } else {
        return xa_air_opt_l_dp_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          std::vector<AlVal>{
            lsubst,
            ubnd,
            zext32,
            add1,
            al_put(ptr_m1, pk, d0),
            add_m0,
            cmp_m,
            srng,
          },
          gsubst,
          valtbl,
          no_tc_p,
          blocks,
          shl3_bad,
          keep_acc,
          sub_chg
        );
      }
    } else if (al_truthy(one) &&
      al_equal(op, "l.ptr.add") &&
      al_equal(dty, "ptr") &&
      al_is_null(facts) &&
      al_is_null(attrs)) {
      const auto pk = xa_air_opt_l_dp_ptr_key(args);
      const auto hit = al_if(al_is_null(pk), [&]() { return nullptr; }, [&]() { return al_get(ptr_m1, pk); });
      if (!al_is_null(hit)) {
        return xa_air_opt_l_dp_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          std::vector<AlVal>{lsubst, ubnd, zext32, add1, ptr_m1, add_m0, cmp_m, srng},
          al_put(gsubst, d0, al_list(al_sym("var"), hit)),
          valtbl,
          no_tc_p,
          blocks,
          shl3_bad,
          al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); }),
          true
        );
      } else {
        return xa_air_opt_l_dp_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          std::vector<AlVal>{
            lsubst,
            ubnd,
            zext32,
            add1,
            al_if(al_is_null(pk), [&]() { return ptr_m1; }, [&]() { return al_put(ptr_m1, pk, d0); }),
            add_m0,
            cmp_m,
            srng,
          },
          gsubst,
          valtbl,
          no_tc_p,
          blocks,
          shl3_bad,
          keep_acc,
          sub_chg
        );
      }
    } else if (al_truthy(one) &&
      (al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
      al_equal(dty, "i64") &&
      al_is_null(facts) &&
      al_is_null(attrs)) {
      const auto ak = al_if(al_equal(op, "l.add"), [&]() { return xa_air_opt_l_dp_add_key(args); }, [&]() { return xa_air_opt_l_dp_sub_key(args); });
      const auto hit = al_if(al_is_null(ak), [&]() { return nullptr; }, [&]() { return al_get(add_m0, ak); });
      if (!al_is_null(hit)) {
        return xa_air_opt_l_dp_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          std::vector<AlVal>{lsubst, ubnd, zext32, add1, ptr_m1, add_m0, cmp_m, srng2},
          al_put(gsubst, d0, al_list(al_sym("var"), hit)),
          valtbl,
          no_tc_p,
          blocks,
          shl3_bad,
          al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); }),
          true
        );
      } else {
        const auto am = al_if(al_equal(op, "l.add"), [&]() { return xa_air_opt_l_dp_add_meta(d0, args, ubnd, zext32, add1); }, [&]() { return al_cons(ubnd, add1); });
        return xa_air_opt_l_dp_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          std::vector<AlVal>{
            lsubst,
            al_head(am),
            zext32,
            al_tail(am),
            ptr_m1,
            al_if(al_is_null(ak), [&]() { return add_m0; }, [&]() { return al_put(add_m0, ak, d0); }),
            cmp_m,
            srng2,
          },
          gsubst,
          valtbl,
          no_tc_p,
          blocks,
          shl3_bad,
          keep_acc,
          sub_chg
        );
      }
    } else if (al_truthy(one) &&
      al_equal(dty, "i64") &&
      al_truthy(xa_air_opt_l_dp_u32_op_p(op, args, valtbl))) {
      return xa_air_opt_l_dp_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        std::vector<AlVal>{
          lsubst,
          ubnd,
          al_put(zext32, d0, true),
          add1,
          ptr_m1,
          add_m0,
          cmp_m,
          srng2,
        },
        gsubst,
        valtbl,
        no_tc_p,
        blocks,
        shl3_bad,
        keep_acc,
        sub_chg
      );
    } else if (al_truthy(one) && al_equal(dty, "b1") && al_is_pair(args) && al_is_pair(al_tail(args))) {
      const auto a0 = al_head(args);
      const auto a1 = al_nth(int64_t{1}, args);
      const auto ub_hit = al_and(
        (al_len(ubnd) > int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            (al_equal(op, "l.ugt") || al_equal(op, "l.ule")),
            [&]() -> AlVal {
              return al_and(
                al_eq(xa_air_v_op_tag(a0), al_sym("var")),
                [&]() -> AlVal {
                  return al_and(
                    al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto u = al_get(ubnd, xa_air_v_op_arg1(a0));
                        const auto m = xa_air_v_op_arg1(a1);
                        return ((!al_is_null(u)) && al_is_int(m) && (!al_is_f64(m)) && (m >= u));
                      }();
                    }
                  );
                }
              );
            }
          );
        }
      );
      const auto i64_cmp = al_and(
        (!al_truthy(ub_hit)),
        [&]() -> AlVal {
          return al_and(
            xa_air_opt_l_sr_cmp_attrs_ok_p(attrs),
            [&]() -> AlVal {
              return al_and(
                xa_air_opt_l_cmp_op_p(op),
                [&]() -> AlVal {
                  return al_and(
                    xa_air_opt_l_dp_i64_op_p(a0, valtbl),
                    [&]() -> AlVal {
                      return xa_air_opt_l_dp_i64_op_p(a1, valtbl);
                    }
                  );
                }
              );
            }
          );
        }
      );
      const auto sev0 = [&]() -> AlVal {
        if (al_truthy(i64_cmp) &&
          ((al_len(srng) > int64_t{0}) ||
            (al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) && al_eq(xa_air_v_op_tag(a1), al_sym("imm-i"))))) {
          return xa_air_opt_l_dp_eval_srng_cmp(op, a0, a1, srng);
        } else {
          return nullptr;
        }
      }();
      const auto sev = [&]() -> AlVal {
        if (!al_is_null(sev0)) {
          return sev0;
        } else if (al_truthy(i64_cmp) &&
          al_equal(op, "l.ult") &&
          al_truthy(xa_air_opt_dp_eval_rel_ult(a0, a1, ptr_m1))) {
          return al_sym("true");
        } else if (al_truthy(i64_cmp) &&
          al_equal(op, "l.ult") &&
          (al_len(srng) > int64_t{0}) &&
          al_truthy(xa_air_dp_ult_nonneg_add_p(a0, a1, srng, blocks, valtbl))) {
          return al_sym("false");
        } else {
          return nullptr;
        }
      }();
      const auto shl3_p = al_if((al_truthy(ub_hit) || (!al_is_null(sev))), [&]() { return al_cons(shl3_bad, nullptr); }, [&]() { return xa_air_opt_dp_cmp_shl3_lazy(op, a0, a1, attrs, ptr_m1, blocks, shl3_bad); });
      const auto shl3_bad1 = al_head(shl3_p);
      const auto shl3_rw = al_tail(shl3_p);
      if (al_truthy(ub_hit)) {
        const auto truth = al_equal(op, "l.ule");
        const auto nins = xa_air_opt_l_b1_fold_inst(dsts, xa_air_inst_src(ins), attrs, truth);
        return xa_air_opt_l_dp_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          std::vector<AlVal>{
            lsubst,
            ubnd,
            zext32,
            add1,
            ptr_m1,
            add_m0,
            al_put(cmp_m, d0, al_cons(al_sym("const"), truth)),
            srng,
          },
          gsubst,
          valtbl,
          no_tc_p,
          blocks,
          shl3_bad1,
          al_cons(nins, al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); })),
          true
        );
      } else if (!al_is_null(sev)) {
        const auto truth = al_eq(sev, al_sym("true"));
        const auto nins = xa_air_opt_l_b1_fold_inst(dsts, xa_air_inst_src(ins), attrs, truth);
        return xa_air_opt_l_dp_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          std::vector<AlVal>{
            lsubst,
            ubnd,
            zext32,
            add1,
            ptr_m1,
            add_m0,
            al_put(cmp_m, d0, al_cons(al_sym("const"), truth)),
            srng,
          },
          gsubst,
          valtbl,
          no_tc_p,
          blocks,
          shl3_bad1,
          al_cons(nins, al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); })),
          true
        );
      } else if (!al_is_null(shl3_rw)) {
        const auto nins = xa_air_mk_inst(
          dsts,
          al_nth(int64_t{0}, shl3_rw),
          al_list(al_nth(int64_t{1}, shl3_rw), al_nth(int64_t{2}, shl3_rw)),
          facts,
          xa_air_inst_src(ins),
          nullptr
        );
        return xa_air_opt_l_dp_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          std::vector<AlVal>{
            lsubst,
            ubnd,
            zext32,
            add1,
            ptr_m1,
            add_m0,
            al_put(cmp_m, d0, shl3_rw),
            srng,
          },
          gsubst,
          valtbl,
          no_tc_p,
          blocks,
          shl3_bad1,
          al_cons(nins, al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); })),
          true
        );
      } else if ((al_len(add1) > int64_t{0}) &&
        (al_equal(op, "l.ge") || al_equal(op, "l.lt")) &&
        al_is_null(attrs) &&
        al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
        al_has(add1, xa_air_v_op_arg1(a1))) {
        const auto yv = al_get(add1, xa_air_v_op_arg1(a1));
        const auto nop = (al_equal(op, "l.ge") ? "l.gt" : "l.le");
        const auto nins = xa_air_mk_inst(
          dsts,
          nop,
          al_list(a0, al_list(al_sym("var"), yv)),
          facts,
          xa_air_inst_src(ins),
          attrs
        );
        return xa_air_opt_l_dp_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          std::vector<AlVal>{
            lsubst,
            ubnd,
            zext32,
            add1,
            ptr_m1,
            add_m0,
            al_put(cmp_m, d0, al_list(nop, a0, al_list(al_sym("var"), yv))),
            srng,
          },
          gsubst,
          valtbl,
          no_tc_p,
          blocks,
          shl3_bad1,
          al_cons(nins, al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); })),
          true
        );
      } else if (al_truthy(i64_cmp)) {
        return xa_air_opt_l_dp_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          std::vector<AlVal>{
            lsubst,
            ubnd,
            zext32,
            add1,
            ptr_m1,
            add_m0,
            al_put(cmp_m, d0, al_list(op, a0, a1)),
            srng,
          },
          gsubst,
          valtbl,
          no_tc_p,
          blocks,
          shl3_bad1,
          keep_acc,
          sub_chg
        );
      } else {
        const auto st1 = al_if((al_eq(ptr_m1, ptr_m) && al_eq(add_m0, add_m) && al_eq(srng2, srng)), [&]() { return st; }, [&]() { return std::vector<AlVal>{lsubst, ubnd, zext32, add1, ptr_m1, add_m0, cmp_m, srng2}; });
        return xa_air_opt_l_dp_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          st1,
          gsubst,
          valtbl,
          no_tc_p,
          blocks,
          shl3_bad1,
          keep_acc,
          sub_chg
        );
      }
    } else {
      const auto st1 = al_if((al_eq(ptr_m1, ptr_m) && al_eq(add_m0, add_m) && al_eq(srng2, srng)), [&]() { return st; }, [&]() { return std::vector<AlVal>{lsubst, ubnd, zext32, add1, ptr_m1, add_m0, cmp_m, srng2}; });
      return xa_air_opt_l_dp_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        st1,
        gsubst,
        valtbl,
        no_tc_p,
        blocks,
        shl3_bad,
        keep_acc,
        sub_chg
      );
    }
  }
}

/// Substitutes `(var from) -> rep` inside one `blk-ref` operand's edge arguments.
[[nodiscard]] AlVal xa_air_opt_l_dp_subst_bref(auto bref, auto from, auto rep) {
  if (al_is_null(from) ||
    (!(al_eq(xa_air_v_op_tag(bref), al_sym("blk-ref")))) ||
    al_is_null(xa_air_v_op_arg2(bref))) {
    return bref;
  } else {
    const auto sm = al_put(AlMap{}, from, rep);
    const auto oargs = xa_air_v_op_arg2(bref);
    const auto nargs = xa_air_opt_subst_ops(oargs, sm, nullptr);
    if (al_equal(nargs, oargs)) {
      return bref;
    } else {
      return al_list(al_sym("blk-ref"), xa_air_v_op_arg1(bref), nargs);
    }
  }
}

/// Records edge-refined state for target `bref` when its target has 1 pred (binding param intervals from edge args),
/// or is a natural loop header whose sole non-backedge pred is `from-b` (seeding proven inductive IV intervals).
[[nodiscard]] AlVal xa_air_opt_l_dp_push_edge(auto from_b, auto bref, auto cfg, auto st, auto in_m) {
  const auto blocks = al_at_c<0>(cfg);
  const auto blkidx = al_at_c<1>(cfg);
  const auto pred_cnt = al_at_c<2>(cfg);
  const auto preds_m = al_at_c<3>(cfg);
  const auto idom = al_at_c<4>(cfg);
  const auto has_hnd = al_at_c<7>(cfg);
  const auto tname = xa_air_v_op_arg1(bref);
  const auto tid = al_get(blkidx, tname);
  const auto pc = al_if(al_is_null(tid), [&]() { return nullptr; }, [&]() { return al_get(pred_cnt, tid); });
  if ((!al_is_null(pc)) &&
    (pc == int64_t{1}) &&
    (!(al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "handler"))))) {
    const auto ps = xa_air_blk_params(al_vec_ref(blocks, tid));
    const auto ea = xa_air_v_op_arg2(bref);
    const auto st1 = [&]() -> AlVal {
      if (al_is_pair(ps) && al_is_pair(ea)) {
        const auto pm1 = xa_air_opt_dp_bind_rel(
          ps,
          ea,
          int64_t{0},
          nullptr,
          tname,
          blocks,
          al_at_c<4>(st),
          al_at_c<4>(st)
        );
        const auto sr1 = xa_air_opt_l_dp_bind_params(ps, ea, al_at_c<7>(st), al_at_c<7>(st));
        return al_vec_set(al_if(al_eq(pm1, al_at_c<4>(st)), [&]() { return st; }, [&]() { return al_vec_set(st, int64_t{4}, pm1); }), int64_t{7}, sr1);
      } else {
        return st;
      }
    }();
    return al_put(in_m, tid, st1);
  } else if ((!al_truthy(has_hnd)) &&
    (!al_is_null(tid)) &&
    (tid > int64_t{0}) &&
    (!(al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "handler")))) &&
    al_truthy(xa_air_opt_l_dp_loop_entry_p(from_b, tid, preds_m, idom))) {
    const auto pst = xa_air_opt_l_dp_pure_st(st, al_at_c<9>(cfg));
    const auto ps = xa_air_blk_params(al_vec_ref(blocks, tid));
    const auto ea = xa_air_v_op_arg2(bref);
    const auto bps = xa_air_opt_l_dp_back_preds(al_get(preds_m, tid), from_b, nullptr);
    const auto pm1 = [&]() -> AlVal {
      if (al_is_pair(ps) && al_is_pair(ea) && al_is_pair(bps)) {
        return xa_air_opt_dp_bind_rel(
          ps,
          ea,
          int64_t{0},
          bps,
          tname,
          blocks,
          al_at_c<4>(pst),
          al_at_c<4>(pst)
        );
      } else {
        return al_at_c<4>(pst);
      }
    }();
    const auto lsrng = xa_air_opt_l_dp_loop_srng(from_b, tid, cfg, al_at_c<7>(pst), al_at_c<6>(pst));
    return al_put(in_m, tid, al_vec_set(al_if(al_eq(pm1, al_at_c<4>(pst)), [&]() { return pst; }, [&]() { return al_vec_set(pst, int64_t{4}, pm1); }), int64_t{7}, lsrng));
  } else {
    return in_m;
  }
}

/// O(1) pre-check: true when `xa-air-opt-l-dp-push-edge` will consume refined edge state for `from-b -> bref`.
// local
[[nodiscard]] bool xa_air_opt_l_dp_edge_wants_p(auto from_b, auto bref, auto cfg) {
  const auto tid = al_get(al_at_c<1>(cfg), xa_air_v_op_arg1(bref));
  const auto pc = al_if(al_is_null(tid), [&]() { return nullptr; }, [&]() { return al_get(al_at_c<2>(cfg), tid); });
  return ((!al_is_null(tid)) &&
    (!(al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(al_vec_ref(al_at_c<0>(cfg), tid)), "handler")))) &&
    (((!al_is_null(pc)) && (pc == int64_t{1})) ||
      ((!al_truthy(al_at_c<7>(cfg))) &&
        (tid > int64_t{0}) &&
        al_equal(al_get(al_at_c<4>(cfg), tid), from_b))));
}

/// Applies branch predicate facts to `term` (folding constant branches, substituting equalities into edge args,
/// and pushing refined states to single-entry successors). Returns `(nterm in-m1 term-chg)`.
[[nodiscard]] AlVal xa_air_opt_l_dp_term(auto from_b, auto term0, auto st, auto gsubst, auto cfg, auto in_m) {
  if (al_is_null(term0)) {
    return al_list(term0, in_m, nullptr);
  } else {
    const auto lsubst = al_at_c<0>(st);
    const auto srng = al_at_c<7>(st);
    const auto valtbl = al_at_c<5>(cfg);
    const auto rpo_pos = al_at_c<6>(cfg);
    const auto term = xa_air_opt_l_dp_subst_term(term0, gsubst, lsubst);
    const auto op = al_str(xa_air_term_op(term));
    const auto args = xa_air_term_args(term);
    const auto tchg0 = (!(al_eq(term, term0)));
    if (al_equal(op, "jump") &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("blk-ref"))) {
      return al_list(term, xa_air_opt_l_dp_push_edge(from_b, al_head(args), cfg, st, in_m), tchg0);
    } else if (al_equal(op, "br") &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_is_pair(al_tail(al_tail(args))) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("blk-ref")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("blk-ref"))) {
      const auto cn = xa_air_v_op_arg1(al_head(args));
      const auto cinfo = al_get(al_at_c<6>(st), cn);
      const auto tref = al_nth(int64_t{1}, args);
      const auto fref = al_nth(int64_t{2}, args);
      const auto tn = xa_air_v_op_arg1(tref);
      const auto fn = xa_air_v_op_arg1(fref);
      if (al_is_pair(cinfo) && al_eq(al_head(cinfo), al_sym("const"))) {
        const auto picked = al_if(al_truthy(al_tail(cinfo)), [&]() { return tref; }, [&]() { return fref; });
        const auto nt = xa_air_mk_term("jump", al_list(picked), xa_air_term_src(term), xa_air_term_attrs(term));
        return al_list(nt, xa_air_opt_l_dp_push_edge(from_b, picked, cfg, st, in_m), true);
      } else if (al_equal(tn, fn)) {
        if (al_equal(xa_air_v_op_arg2(tref), xa_air_v_op_arg2(fref))) {
          const auto nt = xa_air_mk_term("jump", al_list(tref), xa_air_term_src(term), xa_air_term_attrs(term));
          return al_list(nt, xa_air_opt_l_dp_push_edge(from_b, tref, cfg, st, in_m), true);
        } else {
          return al_list(
            term,
            xa_air_opt_l_dp_push_edge(
              from_b,
              al_list(al_sym("blk-ref"), tn, nullptr),
              cfg,
              st,
              in_m
            ),
            tchg0
          );
        }
      } else if (al_is_pair(cinfo) &&
        (al_equal(al_head(cinfo), "l.eq") || al_equal(al_head(cinfo), "l.ne"))) {
        const auto eq_on_true = al_equal(al_head(cinfo), "l.eq");
        const auto ep = xa_air_opt_l_dp_eq_pair(
          al_nth(int64_t{1}, cinfo),
          al_nth(int64_t{2}, cinfo),
          valtbl,
          rpo_pos
        );
        const auto ntref = al_if((al_truthy(eq_on_true) && (!al_is_null(ep))), [&]() { return xa_air_opt_l_dp_subst_bref(tref, al_head(ep), al_tail(ep)); }, [&]() { return tref; });
        const auto nfref = al_if(((!al_truthy(eq_on_true)) && (!al_is_null(ep))), [&]() { return xa_air_opt_l_dp_subst_bref(fref, al_head(ep), al_tail(ep)); }, [&]() { return fref; });
        const auto nt = [&]() -> AlVal {
          if (al_eq(ntref, tref) && al_eq(nfref, fref)) {
            return term;
          } else {
            return xa_air_mk_term(
              "br",
              al_list(al_head(args), ntref, nfref),
              xa_air_term_src(term),
              xa_air_term_attrs(term)
            );
          }
        }();
        const auto wt = xa_air_opt_l_dp_edge_wants_p(from_b, ntref, cfg);
        const auto wf = xa_air_opt_l_dp_edge_wants_p(from_b, nfref, cfg);
        const auto pm104 = al_if(((al_truthy(wt) && al_truthy(eq_on_true)) || (al_truthy(wf) && (!al_truthy(eq_on_true)))), [&]() { return xa_air_opt_dp_sub104_edge(cinfo, al_at_c<4>(st)); }, [&]() { return al_at_c<4>(st); });
        const auto in1 = [&]() -> AlVal {
          if (!al_truthy(wt)) {
            return in_m;
          } else {
            const auto sr_t = xa_air_opt_l_dp_srng_edge_shl(cinfo, true, valtbl, al_at_c<4>(st), srng);
            const auto s0 = al_vec_set(al_vec_set(st, int64_t{6}, al_put(al_at_c<6>(st), cn, al_cons(al_sym("const"), true))), int64_t{7}, sr_t);
            const auto st_t0 = al_if((al_truthy(eq_on_true) && (!(al_eq(pm104, al_at_c<4>(st))))), [&]() { return al_vec_set(s0, int64_t{4}, pm104); }, [&]() { return s0; });
            const auto st_t = al_if((al_truthy(eq_on_true) && (!al_is_null(ep))), [&]() { return al_vec_set(st_t0, int64_t{0}, al_put(lsubst, al_head(ep), al_tail(ep))); }, [&]() { return st_t0; });
            return xa_air_opt_l_dp_push_edge(from_b, ntref, cfg, st_t, in_m);
          }
        }();
        const auto in2 = [&]() -> AlVal {
          if (!al_truthy(wf)) {
            return in1;
          } else {
            const auto sr_f = xa_air_opt_l_dp_srng_edge_shl(cinfo, nullptr, valtbl, al_at_c<4>(st), srng);
            const auto s0 = al_vec_set(al_vec_set(st, int64_t{6}, al_put(al_at_c<6>(st), cn, al_cons(al_sym("const"), nullptr))), int64_t{7}, sr_f);
            const auto st_f0 = al_if(((!al_truthy(eq_on_true)) && (!(al_eq(pm104, al_at_c<4>(st))))), [&]() { return al_vec_set(s0, int64_t{4}, pm104); }, [&]() { return s0; });
            const auto st_f = al_if(((!al_truthy(eq_on_true)) && (!al_is_null(ep))), [&]() { return al_vec_set(st_f0, int64_t{0}, al_put(lsubst, al_head(ep), al_tail(ep))); }, [&]() { return st_f0; });
            return xa_air_opt_l_dp_push_edge(from_b, nfref, cfg, st_f, in1);
          }
        }();
        return al_list(nt, in2, al_or(tchg0, [&]() -> AlVal { return (!(al_eq(nt, term))); }));
      } else if (al_is_pair(cinfo)) {
        const auto wt = xa_air_opt_l_dp_edge_wants_p(from_b, tref, cfg);
        const auto wf = xa_air_opt_l_dp_edge_wants_p(from_b, fref, cfg);
        const auto in1 = [&]() -> AlVal {
          if (!al_truthy(wt)) {
            return in_m;
          } else {
            const auto sr_t = xa_air_opt_l_dp_srng_edge_shl(cinfo, true, valtbl, al_at_c<4>(st), srng);
            const auto pm_t = xa_air_opt_dp_rel_edge(cinfo, true, al_at_c<4>(st), sr_t);
            const auto ub_t = [&]() -> AlVal {
              if ((al_equal(al_head(cinfo), "l.ult") || al_equal(al_head(cinfo), "l.ule")) &&
                al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cinfo)), al_sym("var")) &&
                al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, cinfo)), al_sym("imm-i")) &&
                al_truthy(xa_air_opt_l_dp_plain_i64_p(xa_air_v_op_arg1(al_nth(int64_t{1}, cinfo)), valtbl))) {
                const auto vn = xa_air_v_op_arg1(al_nth(int64_t{1}, cinfo));
                const auto k = xa_air_v_op_arg1(al_nth(int64_t{2}, cinfo));
                const auto u = [&]() -> AlVal {
                  if (al_equal(al_head(cinfo), "l.ult") &&
                    al_is_int(k) &&
                    (!al_is_f64(k)) &&
                    (k >= int64_t{1}) &&
                    (k <= int64_t{4294967295LL})) {
                    return (k - int64_t{1});
                  } else if (al_equal(al_head(cinfo), "l.ule") &&
                    al_is_int(k) &&
                    (!al_is_f64(k)) &&
                    (k >= int64_t{0}) &&
                    (k <= int64_t{4294967294LL})) {
                    return k;
                  } else {
                    return int64_t{-1};
                  }
                }();
                if (u >= int64_t{0}) {
                  return al_put(al_at_c<1>(st), vn, u);
                } else {
                  return al_at_c<1>(st);
                }
              } else {
                return al_at_c<1>(st);
              }
            }();
            const auto st_t = std::vector<AlVal>{
              al_at_c<0>(st),
              ub_t,
              al_at_c<2>(st),
              al_at_c<3>(st),
              pm_t,
              al_at_c<5>(st),
              al_put(al_at_c<6>(st), cn, al_cons(al_sym("const"), true)),
              sr_t,
            };
            return xa_air_opt_l_dp_push_edge(from_b, tref, cfg, st_t, in_m);
          }
        }();
        const auto in2 = [&]() -> AlVal {
          if (!al_truthy(wf)) {
            return in1;
          } else {
            const auto sr_f = xa_air_opt_l_dp_srng_edge_shl(cinfo, nullptr, valtbl, al_at_c<4>(st), srng);
            const auto pm_f = xa_air_opt_dp_rel_edge(cinfo, nullptr, al_at_c<4>(st), sr_f);
            const auto st_f = std::vector<AlVal>{
              al_at_c<0>(st),
              al_at_c<1>(st),
              al_at_c<2>(st),
              al_at_c<3>(st),
              pm_f,
              al_at_c<5>(st),
              al_put(al_at_c<6>(st), cn, al_cons(al_sym("const"), nullptr)),
              sr_f,
            };
            return xa_air_opt_l_dp_push_edge(from_b, fref, cfg, st_f, in1);
          }
        }();
        return al_list(term, in2, tchg0);
      } else {
        const auto in1 = [&]() -> AlVal {
          if (!(xa_air_opt_l_dp_edge_wants_p(from_b, tref, cfg))) {
            return in_m;
          } else {
            return xa_air_opt_l_dp_push_edge(
              from_b,
              tref,
              cfg,
              al_vec_set(st, int64_t{6}, al_put(al_at_c<6>(st), cn, al_cons(al_sym("const"), true))),
              in_m
            );
          }
        }();
        const auto in2 = [&]() -> AlVal {
          if (!(xa_air_opt_l_dp_edge_wants_p(from_b, fref, cfg))) {
            return in1;
          } else {
            return xa_air_opt_l_dp_push_edge(
              from_b,
              fref,
              cfg,
              al_vec_set(st, int64_t{6}, al_put(al_at_c<6>(st), cn, al_cons(al_sym("const"), nullptr))),
              in1
            );
          }
        }();
        return al_list(term, in2, tchg0);
      }
    } else {
      return al_list(term, in_m, tchg0);
    }
  }
}

/// RPO block walk for `xa-air-opt-l-dom-prop-fn` with dominator-tree (`idom`) pure-fact inheritance & lazy `shl3-bad`.
[[nodiscard]] AlVal xa_air_opt_l_dp_rpo(auto rpo, auto cfg, auto in_m, auto exit_m, auto pure_m, auto gsubst, auto edits, auto cfg_chg, auto shl3_bad) {
  if (al_is_null(rpo)) {
    return al_list(edits, cfg_chg);
  } else {
    const auto b = al_head(rpo);
    const auto blocks = al_at_c<0>(cfg);
    const auto idom = al_at_c<4>(cfg);
    const auto valtbl = al_at_c<5>(cfg);
    const auto no_tc_p = al_at_c<8>(cfg);
    const auto blk = al_vec_ref(blocks, b);
    const auto st00 = al_get(in_m, b);
    const auto id0 = [&]() -> AlVal {
      if (al_is_null(st00) &&
        (b > int64_t{0}) &&
        (!al_truthy(al_at_c<7>(cfg))) &&
        (!(al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler"))))) {
        return al_get(idom, b);
      } else {
        return nullptr;
      }
    }();
    const auto pst = al_if(al_is_null(id0), [&]() { return nullptr; }, [&]() { return al_get(exit_m, id0); });
    const auto st_p0 = al_if(al_is_null(pst), [&]() { return nullptr; }, [&]() { return al_get(pure_m, id0); });
    const auto st_p = al_if((al_is_null(pst) || (!al_is_null(st_p0))), [&]() { return st_p0; }, [&]() { return xa_air_opt_l_dp_pure_st(pst, al_at_c<9>(cfg)); });
    const auto pure_m1 = al_if(((!al_is_null(pst)) && al_is_null(st_p0)), [&]() { return al_put(pure_m, id0, st_p); }, [&]() { return pure_m; });
    const auto st0 = [&]() -> AlVal {
      if (!al_is_null(st00)) {
        return st00;
      } else if (!al_is_null(st_p)) {
        const auto bps = xa_air_blk_params(blk);
        const auto ps = al_if(al_is_null(bps), [&]() { return nullptr; }, [&]() { return al_get(al_at_c<3>(cfg), b); });
        const auto pc = al_if(al_is_null(ps), [&]() { return nullptr; }, [&]() { return al_get(al_at_c<2>(cfg), b); });
        const auto pm1 = [&]() -> AlVal {
          if (al_is_pair(bps) && al_is_pair(ps) && (!al_is_null(pc)) && (pc == xa_list_len(ps))) {
            return xa_air_opt_dp_join_refs(
              bps,
              int64_t{0},
              ps,
              xa_air_blk_name(blk),
              blocks,
              exit_m,
              al_at_c<4>(st_p),
              al_at_c<5>(st_p)
            );
          } else {
            return al_at_c<4>(st_p);
          }
        }();
        if (al_eq(pm1, al_at_c<4>(st_p))) {
          return st_p;
        } else {
          return al_vec_set(st_p, int64_t{4}, pm1);
        }
      } else {
        return xa_air_opt_l_dp_empty_st();
      }
    }();
    const auto insts = xa_air_blk_insts(blk);
    const auto ir = xa_air_opt_l_dp_insts(
      insts,
      int64_t{0},
      al_len(insts),
      st0,
      gsubst,
      valtbl,
      no_tc_p,
      blocks,
      shl3_bad,
      nullptr,
      nullptr
    );
    const auto st1 = al_nth(int64_t{1}, ir);
    const auto gsubst1 = al_nth(int64_t{2}, ir);
    const auto tr = xa_air_opt_l_dp_term(b, xa_air_blk_term(blk), st1, gsubst1, cfg, in_m);
    const auto bchg = al_or(al_nth(int64_t{3}, ir), [&]() -> AlVal { return al_nth(int64_t{2}, tr); });
    const auto nt = al_nth(int64_t{0}, tr);
    const auto fc = ((!al_is_null(xa_air_blk_term(blk))) &&
      (!(al_equal(al_str(xa_air_term_op(xa_air_blk_term(blk))), al_str(xa_air_term_op(nt))))));
    const auto nedits = [&]() -> AlVal {
      if (al_truthy(bchg)) {
        return al_put(edits, b, xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_nth(int64_t{0}, ir),
          nt,
          xa_air_blk_attrs(blk)
        ));
      } else {
        return edits;
      }
    }();
    return xa_air_opt_l_dp_rpo(
      al_tail(rpo),
      cfg,
      al_nth(int64_t{1}, tr),
      al_put(exit_m, b, st1),
      pure_m1,
      gsubst1,
      nedits,
      al_or(cfg_chg, [&]() -> AlVal { return fc; }),
      al_nth(int64_t{4}, ir)
    );
  }
}

/// AIR-L dominating predicated value propagation, signed/unsigned interval folding, and pure CSE with optional `rel-seed`.
[[nodiscard]] AlVal xa_air_opt_l_dom_prop_core_rel(auto fn, auto rel_seed) {
  const auto attrs = xa_air_fn_attrs(fn);
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  if ((nb == int64_t{0}) ||
    ((nb == int64_t{1}) && (al_len(xa_air_blk_insts(al_at_c<0>(blocks))) < int64_t{2})) ||
    (!(al_truthy(xa_air_v_has_attr_p(attrs, "loop-opt")) ||
      al_truthy(xa_air_v_has_attr_p(attrs, "no-tc")) ||
      al_truthy(xa_air_v_has_attr_p(attrs, "noguard"))))) {
    return fn;
  } else {
    const auto blkidx = xa_air_fn_blkidx(fn);
    const auto valtbl = xa_air_fn_valtbl(fn);
    const auto has_hnd = al_if((nb <= int64_t{1}), [&]() { return nullptr; }, [&]() { return xa_air_opt_has_handler_p(blocks, int64_t{0}, nb); });
    const auto pri = al_if((nb <= int64_t{1}), [&]() { return al_list(AlMap{}, al_list(int64_t{0}), al_put(AlMap{}, int64_t{0}, int64_t{0})); }, [&]() { return xa_air_opt_blks_pri(blocks, blkidx); });
    const auto preds_m = al_nth(int64_t{0}, pri);
    const auto rpo = al_nth(int64_t{1}, pri);
    const auto idom = al_nth(int64_t{2}, pri);
    const auto rpo_pos = xa_air_opt_build_rpo_num(rpo, int64_t{0}, AlMap{});
    const auto pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, int64_t{0}, nb, blkidx, {});
    const auto no_tc_p = xa_air_v_has_attr_p(attrs, "no-tc");
    const auto nogc_notc_p = al_and(
      no_tc_p,
      [&]() -> AlVal {
        return xa_air_opt_l_dp_fn_nogc_p(blocks, int64_t{0}, nb);
      }
    );
    const auto cfg = std::vector<AlVal>{
      blocks,
      blkidx,
      pred_cnt,
      preds_m,
      idom,
      valtbl,
      rpo_pos,
      has_hnd,
      no_tc_p,
      nogc_notc_p,
    };
    const auto in0 = al_if(al_is_null(rel_seed), [&]() { return AlMap{}; }, [&]() { return al_put(AlMap{}, int64_t{0}, al_vec_set(xa_air_opt_l_dp_empty_st(), int64_t{4}, rel_seed)); });
    const auto res = xa_air_opt_l_dp_rpo(
      rpo,
      cfg,
      in0,
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{},
      nullptr,
      al_sym("unset")
    );
    const auto edits = al_nth(int64_t{0}, res);
    if (al_len(edits) == int64_t{0}) {
      return fn;
    } else {
      const auto nfn = xa_air_opt_rebuild_fn_bi(
        fn,
        xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, edits, nullptr),
        blkidx
      );
      if (al_truthy(al_nth(int64_t{1}, res))) {
        return xa_air_opt_l_cfg_dce(nfn);
      } else {
        return nfn;
      }
    }
  }
}

/// AIR-L dominating predicated value propagation, signed/unsigned interval folding, and pure CSE (`-O2`/`no-tc`/`noguard`).
[[nodiscard]] AlVal xa_air_opt_l_dom_prop_core(auto fn) {
  return xa_air_opt_l_dom_prop_core_rel(fn, nullptr);
}

/// (Wrapped entry point: runs normalized-index domination right after `xa-air-opt-l-dom-prop-core`.)
[[nodiscard]] AlVal xa_air_opt_l_dom_prop_fn(auto fn) {
  return xa_air_opt_l_norm_idx_fn(xa_air_opt_l_dom_prop_core(fn));
}

/// True when integer operand `y` has proven 3 trailing zero bits (multiple of 8: `l.val.bits` of a proven `(fix)` val,
/// `l.shl` by >= 3, or `l.and` with a mask divisible by 8).
[[nodiscard]] AlVal xa_air_opt_tag0_i64_p(auto y, auto fx) {
  if (!al_truthy(xa_air_opt_licm_var_p(y))) {
    return nullptr;
  } else {
    const auto op = xa_air_opt_loop_def_op(y, fx);
    const auto as = xa_air_opt_loop_def_args(y, fx);
    const auto n = xa_list_len(as);
    if (al_equal(op, "l.val.bits") &&
      (n == int64_t{1}) &&
      al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, as)))) {
      return xa_air_opt_tags_has_p(
        xa_air_opt_licm_facts_of(al_nth(int64_t{1}, al_nth(int64_t{0}, as)), al_at_c<2>(fx)),
        "fix"
      );
    } else if (al_equal(op, "l.shl") && (n == int64_t{2})) {
      const auto k = xa_air_opt_loop_imm(al_nth(int64_t{1}, as));
      return (al_is_int(k) && (k >= int64_t{3}) && (k <= int64_t{60}));
    } else if (al_equal(op, "l.and") && (n == int64_t{2})) {
      const auto k1 = xa_air_opt_loop_imm(al_nth(int64_t{1}, as));
      const auto k0 = xa_air_opt_loop_imm(al_nth(int64_t{0}, as));
      return ((al_is_int(k1) && (al_mod(k1, int64_t{8}) == int64_t{0})) ||
        (al_is_int(k0) && (al_mod(k0, int64_t{8}) == int64_t{0})));
    } else {
      return nullptr;
    }
  }
}

/// Exact low 20 bits of integer `m` (fixnum or BigInt) in `[0, 1048576)` for two's-complement bit-disjointness checks.
[[nodiscard]] AlVal xa_air_opt_low20(auto m) {
  const auto r = al_mod(m, int64_t{1048576});
  if (r < int64_t{0}) {
    return (r + int64_t{1048576});
  } else {
    return r;
  }
}

/// True when integer operand `x` has proven 0 bits wherever non-negative constant `c` (< 2^20) has 1 bits
/// (`x = l.shl y s` with `c < 2^(s + (3 if y is multiple of 8))`, or `x = l.and _ m` with `(m & c) == 0`),
/// so `(l.or x c) === (l.add x c)` with zero carry or overflow.
[[nodiscard]] AlVal xa_air_opt_or_disjoint_p(auto x, auto c, auto fx) {
  if ((!al_is_int(c)) ||
    (c < int64_t{0}) ||
    (c >= int64_t{1048576}) ||
    (!al_truthy(xa_air_opt_licm_var_p(x)))) {
    return nullptr;
  } else {
    const auto op = xa_air_opt_loop_def_op(x, fx);
    const auto args = xa_air_opt_loop_def_args(x, fx);
    const auto n = xa_list_len(args);
    const auto k1 = al_if((n == int64_t{2}), [&]() { return xa_air_opt_loop_imm(al_nth(int64_t{1}, args)); }, [&]() { return nullptr; });
    const auto k0 = al_if((n == int64_t{2}), [&]() { return xa_air_opt_loop_imm(al_nth(int64_t{0}, args)); }, [&]() { return nullptr; });
    if (al_equal(op, "l.shl") && al_is_int(k1) && (k1 >= int64_t{1}) && (k1 <= int64_t{20})) {
      const auto extra = (al_truthy(xa_air_opt_tag0_i64_p(al_nth(int64_t{0}, args), fx)) ? int64_t{3} : int64_t{0});
      const auto tz = al_fx_add(k1, extra);
      return (c < al_shl(int64_t{1}, al_if((tz > int64_t{20}), [&]() { return int64_t{20}; }, [&]() { return tz; })));
    } else if (al_equal(op, "l.and") && al_is_int(k1)) {
      return ((xa_air_opt_low20(k1) & c) == int64_t{0});
    } else if (al_equal(op, "l.and") && al_is_int(k0)) {
      return ((xa_air_opt_low20(k0) & c) == int64_t{0});
    } else {
      return nullptr;
    }
  }
}

/// True when terminator `term` is a direct `tailcall` targeting a candidate in `cands` other than `caller-nm`.
[[nodiscard]] AlVal xa_air_ipa_fix_term_site_p(auto term, auto cands, auto caller_nm) {
  return al_and(
    (!al_is_null(term)),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_str(xa_air_term_op(term)), "tailcall"),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto targs = xa_air_term_args(term);
            return al_and(
              al_is_pair(targs),
              [&]() -> AlVal {
                return al_and(
                  al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("imm-sym")),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      const auto cn = al_str(xa_air_v_op_arg1(al_head(targs)));
                      return ((!(al_equal(cn, caller_nm))) && al_has(cands, cn));
                    }();
                  }
                );
              }
            );
          }();
        }
      );
    }
  );
}

/// Rewrite an eligible direct `tailcall` terminator to target its `"fix"`-specialized clone; returns `(list nterm nst chg)`.
[[nodiscard]] AlVal xa_air_ipa_fix_rw_term(auto term, auto caller_nm, auto blks, auto vt, auto inc_m, auto cands, auto st) {
  if (al_is_null(term) || (!(al_equal(al_str(xa_air_term_op(term)), "tailcall")))) {
    return al_list(term, st, nullptr);
  } else {
    const auto args = xa_air_term_args(term);
    const auto attrs = xa_air_term_attrs(term);
    const auto cn = [&]() -> AlVal {
      if (al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
        (!(al_truthy(xa_air_v_has_attr_p(attrs, "noinline")))) &&
        (!(al_truthy(xa_air_v_has_attr_p(attrs, "ret-guard")))) &&
        (!(al_truthy(xa_air_v_has_attr_p(attrs, "unique"))))) {
        return al_str(xa_air_v_op_arg1(al_head(args)));
      } else {
        return nullptr;
      }
    }();
    const auto ent = al_if((al_is_null(cn) || al_equal(cn, caller_nm)), [&]() { return nullptr; }, [&]() { return al_get(cands, cn); });
    if ((!al_is_null(ent)) &&
      (xa_list_len(al_tail(args)) == xa_list_len(xa_air_fn_params(al_head(ent)))) &&
      al_truthy(xa_air_ipa_fix_args_ok_p(al_tail(args), int64_t{0}, al_tail(ent), blks, vt, inc_m))) {
      const auto cl_m = al_nth(int64_t{0}, st);
      const auto fm = al_nth(int64_t{1}, st);
      const auto clones = al_nth(int64_t{2}, st);
      const auto cnt = al_nth(int64_t{3}, st);
      const auto existing = al_get(cl_m, cn);
      if (!al_is_null(existing)) {
        return al_list(
          xa_air_mk_term(
            "tailcall",
            al_cons(al_list(al_sym("imm-sym"), existing), al_tail(args)),
            xa_air_term_src(term),
            attrs
          ),
          st,
          true
        );
      } else if (cnt >= int64_t{64}) {
        return al_list(term, st, nullptr);
      } else {
        const auto new_nm = xa_air_ipa_fix_fresh_name(cn, int64_t{0}, fm);
        const auto cfn = xa_air_ipa_fix_make_clone(al_head(ent), al_tail(ent), new_nm);
        const auto nst = al_list(
          al_put(cl_m, cn, new_nm),
          al_put(fm, new_nm, cfn),
          al_cons(cfn, clones),
          al_fx_add(cnt, int64_t{1})
        );
        return al_list(
          xa_air_mk_term(
            "tailcall",
            al_cons(al_list(al_sym("imm-sym"), new_nm), al_tail(args)),
            xa_air_term_src(term),
            attrs
          ),
          nst,
          true
        );
      }
    } else {
      return al_list(term, st, nullptr);
    }
  }
}

/// Validate blocks `b..nb-1` of a small acyclic mutual-tailcall trampoline `B`, collecting non-self tailcall targets.
// local
[[nodiscard]] AlVal xa_air_opt_mtc_blks_ok(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto valtbl, auto blkidx, auto dk, auto cname, int64_t ni, auto tcs) {
  if (b >= nb) {
    if (al_is_pair(tcs)) {
      return al_cons(ni, tcs);
    } else {
      return nullptr;
    }
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto k = al_len(insts);
    const auto ni1 = al_fx_add(ni, k);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_term_op(tm)); });
    const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto tc_p = ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
      al_is_pair(tas) &&
      al_eq(xa_air_v_op_tag(al_head(tas)), al_sym("imm-sym")) &&
      (!(al_equal(al_str(xa_air_v_op_arg1(al_head(tas))), cname))));
    const auto tm_ok = al_and(
      (!al_is_null(tm)),
      [&]() -> AlVal {
        return al_and(
          xa_air_opt_h_inline_data_ok_p(tas, dk),
          [&]() -> AlVal {
            return al_and(
              xa_air_opt_h_inline_term_refs_valid_p(tas, blkidx),
              [&]() -> AlVal {
                return al_and(
                  al_is_null(xa_air_term_attrs(tm)),
                  [&]() -> AlVal {
                    return al_or(
                      al_equal(top, "jump"),
                      [&]() -> AlVal {
                        return al_or(
                          al_equal(top, "br"),
                          [&]() -> AlVal {
                            return al_or(
                              al_equal(top, "switch"),
                              [&]() -> AlVal {
                                return al_or(
                                  xa_air_opt_nonuser_trap_p(top, tas),
                                  [&]() -> AlVal {
                                    return al_or(
                                      tc_p,
                                      [&]() -> AlVal {
                                        return al_and(
                                          al_equal(top, "ret"),
                                          [&]() -> AlVal {
                                            return al_and(
                                              (xa_list_len(tas) == int64_t{1}),
                                              [&]() -> AlVal {
                                                return xa_air_opt_licm_var_p(al_head(tas));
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
            );
          }
        );
      }
    );
    if ((ni1 <= int64_t{16}) &&
      al_truthy(tm_ok) &&
      (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) &&
      al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_blk_params(blk), valtbl)) &&
      al_truthy(xa_air_opt_ll_params_ok_p(xa_air_blk_params(blk))) &&
      al_truthy(xa_air_opt_ll_insts_ok_p(insts, int64_t{0}, k, valtbl, dk, cname, true))) {
      return xa_air_opt_mtc_blks_ok(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        valtbl,
        blkidx,
        dk,
        cname,
        ni1,
        al_if(al_truthy(tc_p), [&]() { return al_cons(al_cons(b, al_str(xa_air_v_op_arg1(al_head(tas)))), tcs); }, [&]() { return tcs; })
      );
    } else {
      return nullptr;
    }
  }
}

/// Collect small acyclic pure mutual-tailcall trampoline candidates `B -> (fn . tc-list)` (`<= 4` blocks, `<= 16` insts).
// local
[[nodiscard]] AlVal xa_air_opt_mtc_cands(auto fns, auto dk, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    const auto attrs = xa_air_fn_attrs(fn);
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    const auto size_p = al_or(
      xa_air_v_has_attr_p(attrs, "opt-size"),
      [&]() -> AlVal {
        return xa_air_v_has_attr_p(attrs, "wasm-compact");
      }
    );
    const auto ok0 = al_and(
      (!al_truthy(size_p)),
      [&]() -> AlVal {
        return al_and(
          xa_air_opt_licm_tag_p(attrs, "loop-opt"),
          [&]() -> AlVal {
            return al_and(
              (!(al_truthy(xa_air_v_has_attr_p(attrs, "wproof-body")))),
              [&]() -> AlVal {
                return al_and(
                  (!(al_truthy(xa_air_v_has_attr_p(attrs, "entry")))),
                  [&]() -> AlVal {
                    return al_and(
                      (!(al_truthy(xa_air_v_has_attr_p(attrs, "ffi-export")))),
                      [&]() -> AlVal {
                        return al_and(
                          (!al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(fn))),
                          [&]() -> AlVal {
                            return al_and(
                              al_equal(xa_air_fn_caps(fn), int64_t{0}),
                              [&]() -> AlVal {
                                return al_and(
                                  (nb >= int64_t{2}),
                                  [&]() -> AlVal {
                                    return al_and(
                                      (nb <= int64_t{4}),
                                      [&]() -> AlVal {
                                        return al_and(
                                          (xa_list_len(xa_air_blk_params(al_at_c<0>(blocks))) == xa_list_len(xa_air_fn_params(fn))),
                                          [&]() -> AlVal {
                                            return xa_air_opt_h_inline_acyclic_p(blocks, xa_air_fn_blkidx(fn));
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
        );
      }
    );
    const auto r = [&]() -> AlVal {
      if (al_truthy(ok0)) {
        return xa_air_opt_mtc_blks_ok(
          blocks,
          int64_t{0},
          nb,
          xa_air_fn_valtbl(fn),
          xa_air_fn_blkidx(fn),
          dk,
          nm,
          int64_t{0},
          nullptr
        );
      } else {
        return nullptr;
      }
    }();
    return xa_air_opt_mtc_cands(
      al_tail(fns),
      dk,
      al_if(al_is_null(r), [&]() { return acc; }, [&]() { return al_put(acc, nm, al_cons(fn, al_tail(r))); })
    );
  }
}

/// True when every `tailcall (sym caller-nm)` in `bfn` covers `caller`'s entry param types/facts, and at least one exists.
// local
[[nodiscard]] AlVal xa_air_opt_mtc_back_ok_p(auto tcs, auto caller_nm, auto caller_params, auto bblocks, auto bvt, auto hit) {
  if (al_is_null(tcs)) {
    return hit;
  } else {
    const auto e = al_head(tcs);
    if (al_equal(al_tail(e), caller_nm)) {
      const auto tas = xa_air_term_args(xa_air_blk_term(al_vec_ref(bblocks, al_head(e))));
      if (al_truthy(xa_air_opt_ll_args_ok_p(al_tail(tas), caller_params, bvt, bblocks))) {
        return xa_air_opt_mtc_back_ok_p(al_tail(tcs), caller_nm, caller_params, bblocks, bvt, true);
      } else {
        return nullptr;
      }
    } else {
      return xa_air_opt_mtc_back_ok_p(al_tail(tcs), caller_nm, caller_params, bblocks, bvt, hit);
    }
  }
}

/// Clone trampoline `B`'s blocks `b..nb-1`, rewriting `tailcall (sym caller-nm)` into `jump (hdr-nm args...)`.
// local
[[nodiscard]] AlVal xa_air_opt_mtc_clone_blks(std::vector<AlVal> cblocks, int64_t b, int64_t nb, auto vren, auto bren, auto caller_nm, auto hdr_nm, auto caller_params, auto pfx, auto call_src, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(cblocks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto top = xa_air_opt_licm_opstr(xa_air_term_op(tm));
    const auto tas = xa_air_term_args(tm);
    const auto tsrc = [&]() -> AlVal {
      const auto s = xa_air_term_src(tm);
      if (al_is_null(s)) {
        return call_src;
      } else {
        return s;
      }
    }();
    const auto insts0 = xa_air_opt_bw_ren_insts(xa_air_blk_insts(blk), int64_t{0}, vren, bren, nullptr);
    const auto back_p = ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
      al_is_pair(tas) &&
      al_eq(xa_air_v_op_tag(al_head(tas)), al_sym("imm-sym")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_head(tas))), caller_nm));
    if (al_truthy(back_p)) {
      const auto rargs = xa_air_opt_bw_ren_ops(al_tail(tas), vren, bren, nullptr);
      const auto pa = xa_air_opt_ll_prep_args(
        rargs,
        caller_params,
        al_cat(pfx, al_cat("b", al_str(b))),
        int64_t{0},
        tsrc,
        nullptr,
        nullptr
      );
      const auto insts1 = al_if(al_is_null(al_tail(pa)), [&]() { return insts0; }, [&]() { return xa_air_opt_licm_vec_append(insts0, int64_t{0}, al_len(insts0), al_tail(pa), nullptr); });
      const auto ntm = xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), hdr_nm, al_head(pa))),
        tsrc,
        nullptr
      );
      const auto nblk = xa_air_mk_blk(
        int64_t{-1},
        al_get(bren, xa_air_blk_name(blk)),
        xa_air_opt_bw_ren_defs(xa_air_blk_params(blk), vren, nullptr),
        insts1,
        ntm,
        xa_air_blk_attrs(blk)
      );
      return xa_air_opt_mtc_clone_blks(
        cblocks,
        al_fx_add(b, int64_t{1}),
        nb,
        vren,
        bren,
        caller_nm,
        hdr_nm,
        caller_params,
        pfx,
        call_src,
        al_cons(nblk, acc)
      );
    } else {
      const auto ntm = xa_air_opt_bw_ren_term(tm, vren, bren, "", nullptr);
      const auto nblk = xa_air_mk_blk(
        int64_t{-1},
        al_get(bren, xa_air_blk_name(blk)),
        xa_air_opt_bw_ren_defs(xa_air_blk_params(blk), vren, nullptr),
        insts0,
        ntm,
        xa_air_blk_attrs(blk)
      );
      return xa_air_opt_mtc_clone_blks(
        cblocks,
        al_fx_add(b, int64_t{1}),
        nb,
        vren,
        bren,
        caller_nm,
        hdr_nm,
        caller_params,
        pfx,
        call_src,
        al_cons(nblk, acc)
      );
    }
  }
}

/// Find first block in `A` ending in `tailcall (sym B)` whose partner `B` in `cands` tail-calls back to `A`.
// local
[[nodiscard]] AlVal xa_air_opt_mtc_find_site(int64_t b, int64_t nb, auto anm, auto arets, auto aparams, std::vector<AlVal> blocks, auto vt, auto cands) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if((al_is_null(tm) || (!al_is_null(xa_air_term_attrs(tm)))), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_term_op(tm)); });
    const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    if ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
      al_is_pair(tas) &&
      al_eq(xa_air_v_op_tag(al_head(tas)), al_sym("imm-sym"))) {
      const auto bnm = al_str(xa_air_v_op_arg1(al_head(tas)));
      const auto ent = al_if(al_equal(bnm, anm), [&]() { return nullptr; }, [&]() { return al_get(cands, bnm); });
      const auto bfn = al_if(al_is_null(ent), [&]() { return nullptr; }, [&]() { return al_head(ent); });
      if ((!al_is_null(bfn)) &&
        al_equal(arets, xa_air_fn_rets(bfn)) &&
        (al_fx_add(nb, al_len(xa_air_fn_blocks(bfn))) <= int64_t{160}) &&
        al_truthy(xa_air_opt_ll_args_ok_p(al_tail(tas), xa_air_fn_params(bfn), vt, blocks)) &&
        al_truthy(xa_air_opt_mtc_back_ok_p(
          al_tail(ent),
          anm,
          aparams,
          xa_air_fn_blocks(bfn),
          xa_air_fn_valtbl(bfn),
          nullptr
        ))) {
        return al_cons(b, bfn);
      } else {
        return xa_air_opt_mtc_find_site(
          al_fx_add(b, int64_t{1}),
          nb,
          anm,
          arets,
          aparams,
          blocks,
          vt,
          cands
        );
      }
    } else {
      return xa_air_opt_mtc_find_site(
        al_fx_add(b, int64_t{1}),
        nb,
        anm,
        arets,
        aparams,
        blocks,
        vt,
        cands
      );
    }
  }
}

/// Fuse mutual-tailcall trampoline `bfn` into `fn` at block `b`, prepending a parameter-preserving entry preheader.
// local
[[nodiscard]] AlVal xa_air_opt_mtc_apply(auto fn, int64_t b, auto bfn) {
  const auto blocks0 = xa_air_fn_blocks(fn);
  const auto nb0 = al_len(blocks0);
  const auto fn_pre = xa_air_opt_rebuild_fn(
    fn,
    xa_air_list_to_vec(
      xa_air_opt_licm_entry_pre(
        xa_air_opt_licm_vec_to_list(blocks0, al_fx_sub(nb0, int64_t{1}), nullptr),
        nullptr,
        xa_air_fn_blkidx(fn),
        xa_air_fn_valtbl(fn)
      )
    )
  );
  const auto blocks = xa_air_fn_blocks(fn_pre);
  const auto nb = al_len(blocks);
  const auto b1 = al_fx_add(b, int64_t{1});
  const auto hdr_nm = xa_air_blk_name(al_at_c<1>(blocks));
  const auto pfx = xa_air_opt_ll_pick_pfx(int64_t{0}, xa_air_fn_blkidx(fn_pre), xa_air_fn_valtbl(fn_pre));
  const auto blk = al_vec_ref(blocks, b1);
  const auto insts = xa_air_blk_insts(blk);
  const auto tm = xa_air_blk_term(blk);
  const auto tsrc = xa_air_term_src(tm);
  const auto cblocks = xa_air_fn_blocks(bfn);
  const auto cnb = al_len(cblocks);
  const auto rm = xa_air_opt_ll_ren_maps(cblocks, int64_t{0}, cnb, pfx, AlMap{}, AlMap{});
  const auto vren = al_head(rm);
  const auto bren = al_tail(rm);
  const auto centry = al_get(bren, xa_air_blk_name(al_at_c<0>(cblocks)));
  const auto pa = xa_air_opt_ll_prep_args(
    al_tail(xa_air_term_args(tm)),
    xa_air_fn_params(bfn),
    pfx,
    int64_t{0},
    tsrc,
    nullptr,
    nullptr
  );
  const auto ninsts = al_if(al_is_null(al_tail(pa)), [&]() { return insts; }, [&]() { return xa_air_opt_licm_vec_append(insts, int64_t{0}, al_len(insts), al_tail(pa), nullptr); });
  const auto ntm = xa_air_mk_term(
    "jump",
    al_list(al_list(al_sym("blk-ref"), centry, al_head(pa))),
    tsrc,
    nullptr
  );
  const auto nblk = xa_air_mk_blk(
    int64_t{-1},
    xa_air_blk_name(blk),
    xa_air_blk_params(blk),
    ninsts,
    ntm,
    xa_air_blk_attrs(blk)
  );
  const auto cblks = xa_air_opt_mtc_clone_blks(
    cblocks,
    int64_t{0},
    cnb,
    vren,
    bren,
    xa_air_fn_name(fn),
    hdr_nm,
    xa_air_fn_params(fn),
    pfx,
    tsrc,
    nullptr
  );
  return xa_air_opt_ll_merge_eff(
    xa_air_opt_rebuild_fn(
      fn_pre,
      xa_air_opt_ll_splice_blks(blocks, int64_t{0}, nb, b1, nblk, cblks, nullptr)
    ),
    bfn
  );
}

/// Fuse mutual-tailcall trampolines into pure `-O2` callers across `fns`.
// local
[[nodiscard]] AlVal xa_air_opt_mtc_map_fns(auto fns, auto cands, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    const auto attrs = xa_air_fn_attrs(fn);
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    const auto size_p = al_or(
      xa_air_v_has_attr_p(attrs, "opt-size"),
      [&]() -> AlVal {
        return xa_air_v_has_attr_p(attrs, "wasm-compact");
      }
    );
    const auto hit = [&]() -> AlVal {
      if ((!al_truthy(size_p)) &&
        al_truthy(xa_air_opt_licm_tag_p(attrs, "loop-opt")) &&
        al_equal(xa_air_fn_caps(fn), int64_t{0}) &&
        (!(al_truthy(xa_air_v_has_attr_p(attrs, "wproof-body")))) &&
        (!(al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb)))) &&
        (xa_list_len(xa_air_blk_params(al_at_c<0>(blocks))) == xa_list_len(xa_air_fn_params(fn)))) {
        return xa_air_opt_mtc_find_site(
          int64_t{0},
          nb,
          xa_air_fn_name(fn),
          xa_air_fn_rets(fn),
          xa_air_fn_params(fn),
          blocks,
          xa_air_fn_valtbl(fn),
          cands
        );
      } else {
        return nullptr;
      }
    }();
    return xa_air_opt_mtc_map_fns(
      al_tail(fns),
      cands,
      al_cons(al_if(al_is_null(hit), [&]() { return fn; }, [&]() { return xa_air_opt_mtc_apply(fn, al_head(hit), al_tail(hit)); }), acc)
    );
  }
}

/// Fuse small acyclic mutual-tailcall trampolines (`outer <-> inner`) into single nested self-loops.
[[nodiscard]] AlVal xa_air_opt_h_fuse_mutual_tc_fns(auto fns, auto data_kinds) {
  const auto dk = al_put(al_put(data_kinds, al_sym("trap-ok"), true), al_sym("rt-ok"), true);
  const auto cands = xa_air_opt_mtc_cands(fns, dk, AlMap{});
  if (al_len(cands) == int64_t{0}) {
    return fns;
  } else {
    return xa_air_opt_mtc_map_fns(fns, cands, nullptr);
  }
}

/// True when string `s` contains substring `"_lf"` (marking a BCE-versioned fast loop block).
// local
[[nodiscard]] AlVal xa_air_lv_fs_has_lf_p(auto s, int64_t i, int64_t n) {
  if (al_fx_add(i, int64_t{3}) > n) {
    return nullptr;
  } else if ((al_at(s, i) == int64_t{95}) &&
    (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{108}) &&
    (al_at(s, al_fx_add(i, int64_t{2})) == int64_t{102})) {
    return true;
  } else {
    return xa_air_lv_fs_has_lf_p(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Map scalar `f64` AIR-L op name to its `(vec f64 2)` vector op name, or nil if unsupported.
// local
[[nodiscard]] AlVal xa_air_lv_fs_vop(auto op) {
  if (al_equal(op, "l.fadd")) {
    return "v.add";
  } else if (al_equal(op, "l.fsub")) {
    return "v.sub";
  } else if (al_equal(op, "l.fmul")) {
    return "v.mul";
  } else if (al_equal(op, "l.fdiv")) {
    return "v.div";
  } else if (al_equal(op, "l.fmin")) {
    return "v.min";
  } else if (al_equal(op, "l.fmax")) {
    return "v.max";
  } else if (al_equal(op, "l.fsqrt")) {
    return "v.sqrt";
  } else {
    return nullptr;
  }
}

/// Return `(idx . param-name)` if variable `vnm` is in parameter list `ps[i..]`, else nil.
// local
[[nodiscard]] AlVal xa_air_lv_fs_pidx(auto ps, auto vnm, int64_t i) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_equal(xa_air_v_param_name(al_head(ps)), vnm)) {
    return i;
  } else {
    return xa_air_lv_fs_pidx(al_tail(ps), vnm, al_fx_add(i, int64_t{1}));
  }
}

/// True when every remaining header param `ps[i..]` matches the exact var in `sargs[i..]` (loop-invariant).
// local
[[nodiscard]] AlVal xa_air_lv_fs_invs_ok_p(auto ps, auto sargs) {
  if (al_is_null(ps) && al_is_null(sargs)) {
    return true;
  } else if (al_is_null(ps) || al_is_null(sargs)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(sargs)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(sargs)), xa_air_v_param_name(al_head(ps)))) {
    return xa_air_lv_fs_invs_ok_p(al_tail(ps), al_tail(sargs));
  } else {
    return nullptr;
  }
}

/// Record variable `vnm` in `invs` (if not in `bdefs`/`hset` and typed `f64`), returning updated `(invs . inv-ord)` or nil.
// local
[[nodiscard]] AlVal xa_air_lv_fs_check_f64(auto opnd, auto bdefs, auto hset, auto vt, auto invs, auto inv_ord) {
  if (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")))) {
    return nullptr;
  } else {
    const auto nm = xa_air_v_op_arg1(opnd);
    if (!(al_is_null(al_get(bdefs, nm)))) {
      return al_cons(invs, inv_ord);
    } else if (!(al_is_null(al_get(hset, nm)))) {
      return nullptr;
    } else if (!(al_equal(al_str(xa_air_v_op_type(opnd, vt)), "f64"))) {
      return nullptr;
    } else if (!(al_is_null(al_get(invs, nm)))) {
      return al_cons(invs, inv_ord);
    } else {
      return al_cons(al_put(invs, nm, true), al_cons(nm, inv_ord));
    }
  }
}

/// Validate `body` instructions `i..n-1` as a pure unit-stride `f64` search DAG ending in `l.fcmp` (`olt`/`ogt`/`oeq`).
/// Returns `(list inv-ord cmp-dst cmp-pred cmp-a cmp-b)` or nil.
// local
[[nodiscard]] AlVal xa_air_lv_fs_scan_body(std::vector<AlVal> insts, int64_t i, int64_t n, auto iv_bits, auto bdefs, auto vt, auto hset, auto invs, auto inv_ord, int64_t nlds) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    if (al_is_null(ds) || al_is_pair(al_tail(ds))) {
      return nullptr;
    } else {
      const auto dn = xa_air_v_dst_name(al_head(ds));
      const auto dt = al_str(xa_air_v_param_type(al_head(ds)));
      if (i == al_fx_sub(n, int64_t{1})) {
        if (al_equal(op, "l.fcmp") &&
          (nlds >= int64_t{1}) &&
          (xa_list_len(as) == int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-sym"))) {
          const auto pr = al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
          const auto r1 = al_if((al_equal(pr, "olt") || al_equal(pr, "ogt") || al_equal(pr, "oeq")), [&]() { return xa_air_lv_fs_check_f64(al_nth(int64_t{1}, as), bdefs, hset, vt, invs, inv_ord); }, [&]() { return nullptr; });
          const auto r2 = [&]() -> AlVal {
            if (al_is_null(r1)) {
              return nullptr;
            } else {
              return xa_air_lv_fs_check_f64(
                al_nth(int64_t{2}, as),
                bdefs,
                hset,
                vt,
                al_head(r1),
                al_tail(r1)
              );
            }
          }();
          if (al_is_null(r2)) {
            return nullptr;
          } else {
            return al_list(al_reverse(al_tail(r2)), dn, pr, al_nth(int64_t{1}, as), al_nth(int64_t{2}, as));
          }
        } else {
          return nullptr;
        }
      } else if (al_equal(op, "l.loadx") &&
        al_equal(dt, "f64") &&
        (xa_list_len(as) == int64_t{5}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "f64") &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
        al_is_null(al_get(hset, xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
        al_is_null(al_get(bdefs, xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), iv_bits) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, as)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{3}, as)), int64_t{1}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, as)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{4}, as)), int64_t{11})) {
        return xa_air_lv_fs_scan_body(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          iv_bits,
          al_put(bdefs, dn, true),
          vt,
          hset,
          invs,
          inv_ord,
          al_fx_add(nlds, int64_t{1})
        );
      } else if (al_equal(dt, "f64") && (!al_is_null(xa_air_lv_fs_vop(op)))) {
        const auto r1 = al_if(al_is_pair(as), [&]() { return xa_air_lv_fs_check_f64(al_nth(int64_t{0}, as), bdefs, hset, vt, invs, inv_ord); }, [&]() { return nullptr; });
        const auto r2 = [&]() -> AlVal {
          if (al_is_null(r1)) {
            return nullptr;
          } else if (al_equal(op, "l.fsqrt")) {
            if (al_is_null(al_tail(as))) {
              return r1;
            } else {
              return nullptr;
            }
          } else if (al_is_pair(al_tail(as)) && al_is_null(al_tail(al_tail(as)))) {
            return xa_air_lv_fs_check_f64(
              al_nth(int64_t{1}, as),
              bdefs,
              hset,
              vt,
              al_head(r1),
              al_tail(r1)
            );
          } else {
            return nullptr;
          }
        }();
        if (al_is_null(r2)) {
          return nullptr;
        } else {
          return xa_air_lv_fs_scan_body(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            iv_bits,
            al_put(bdefs, dn, true),
            vt,
            hset,
            al_head(r2),
            al_tail(r2),
            nlds
          );
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Count all blocks `b..nb-1` whose terminator references block name `tgt` (excluding `skip-bi`); return `(cnt . last-bi)`.
// local
[[nodiscard]] AlVal xa_air_lv_fs_find_preds(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto tgt, int64_t skip_bi, int64_t cnt, int64_t last) {
  if (b >= nb) {
    return al_cons(cnt, last);
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blocks, b));
    const auto hit = al_and(
      (!(b == skip_bi)),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(tm)),
          [&]() -> AlVal {
            return xa_air_pwf_names_blk_p(xa_air_term_args(tm), tgt);
          }
        );
      }
    );
    return xa_air_lv_fs_find_preds(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      tgt,
      skip_bi,
      al_if(al_truthy(hit), [&]() { return al_fx_add(cnt, int64_t{1}); }, [&]() { return cnt; }),
      (al_truthy(hit) ? b : last)
    );
  }
}

/// Validate step block `sblk`: `add iv-bits 8; fix.word -> jump (hdr v_next invs...)`.
// local
[[nodiscard]] AlVal xa_air_lv_fs_step_ok_p(auto sblk, auto hdr_nm, auto hps, auto iv_bits) {
  const auto sis = xa_air_blk_insts(sblk);
  const auto stm = xa_air_blk_term(sblk);
  if (al_is_pair(xa_air_blk_params(sblk)) ||
    (!(al_len(sis) == int64_t{2})) ||
    al_is_null(stm) ||
    (!(al_equal(al_str(xa_air_term_op(stm)), "jump")))) {
    return nullptr;
  } else {
    const auto i0 = al_at_c<0>(sis);
    const auto i1 = al_at_c<1>(sis);
    const auto d0 = al_if(al_is_pair(xa_air_inst_dsts(i0)), [&]() { return xa_air_v_dst_name(al_head(xa_air_inst_dsts(i0))); }, [&]() { return nullptr; });
    const auto d1 = al_if(al_is_pair(xa_air_inst_dsts(i1)), [&]() { return xa_air_v_dst_name(al_head(xa_air_inst_dsts(i1))); }, [&]() { return nullptr; });
    const auto a0 = xa_air_inst_args(i0);
    const auto a1 = xa_air_inst_args(i1);
    const auto bref = al_head(xa_air_term_args(stm));
    const auto bargs = xa_air_v_op_arg2(bref);
    return al_and(
      al_equal(al_str(xa_air_inst_op(i0)), "l.add"),
      [&]() -> AlVal {
        return al_and(
          (xa_list_len(a0) == int64_t{2}),
          [&]() -> AlVal {
            return al_and(
              al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a0)), al_sym("var")),
              [&]() -> AlVal {
                return al_and(
                  al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a0)), iv_bits),
                  [&]() -> AlVal {
                    return al_and(
                      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a0)), al_sym("imm-i")),
                      [&]() -> AlVal {
                        return al_and(
                          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a0)), int64_t{8}),
                          [&]() -> AlVal {
                            return al_and(
                              al_equal(al_str(xa_air_inst_op(i1)), "l.fix.word"),
                              [&]() -> AlVal {
                                return al_and(
                                  (xa_list_len(a1) == int64_t{1}),
                                  [&]() -> AlVal {
                                    return al_and(
                                      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a1)), al_sym("var")),
                                      [&]() -> AlVal {
                                        return al_and(
                                          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a1)), d0),
                                          [&]() -> AlVal {
                                            return al_and(
                                              al_equal(xa_air_v_op_arg1(bref), hdr_nm),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  al_is_pair(bargs),
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      al_eq(xa_air_v_op_tag(al_head(bargs)), al_sym("var")),
                                                      [&]() -> AlVal {
                                                        return al_and(
                                                          al_equal(xa_air_v_op_arg1(al_head(bargs)), d1),
                                                          [&]() -> AlVal {
                                                            return xa_air_lv_fs_invs_ok_p(al_tail(hps), al_tail(bargs));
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
}

/// Match a single versioned fast loop header `hbi`; returns spec list or nil.
// local
[[nodiscard]] AlVal xa_air_lv_fs_match_hdr(std::vector<AlVal> blocks, int64_t hbi, int64_t nb, auto blkidx, auto vt) {
  const auto hblk = al_vec_ref(blocks, hbi);
  const auto hnm = xa_air_blk_name(hblk);
  const auto hps = xa_air_blk_params(hblk);
  const auto his = xa_air_blk_insts(hblk);
  const auto htm = xa_air_blk_term(hblk);
  if ((!(al_truthy(xa_air_lv_fs_has_lf_p(hnm, int64_t{0}, al_len(hnm))))) ||
    al_is_null(hps) ||
    (!(al_truthy(xa_air_v_has_fact_p(xa_air_v_param_facts(al_head(hps)), "fix")))) ||
    al_is_null(htm) ||
    (!(al_equal(al_str(xa_air_term_op(htm)), "br"))) ||
    (al_len(his) < int64_t{2}) ||
    (al_len(his) > int64_t{3})) {
    return nullptr;
  } else {
    const auto iv_nm = xa_air_v_param_name(al_head(hps));
    const auto hi0 = al_at_c<0>(his);
    const auto hi_last = al_vec_ref(his, al_fx_sub(al_len(his), int64_t{1}));
    const auto iv_bits = [&]() -> AlVal {
      if (al_equal(al_str(xa_air_inst_op(hi0)), "l.val.bits") &&
        al_is_pair(xa_air_inst_dsts(hi0)) &&
        al_is_pair(xa_air_inst_args(hi0)) &&
        al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(hi0))), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(al_head(xa_air_inst_args(hi0))), iv_nm)) {
        return xa_air_v_dst_name(al_head(xa_air_inst_dsts(hi0)));
      } else {
        return nullptr;
      }
    }();
    const auto lim_pair = [&]() -> AlVal {
      if (al_len(his) == int64_t{3}) {
        const auto hi1 = al_at_c<1>(his);
        if (al_equal(al_str(xa_air_inst_op(hi1)), "l.val.bits") &&
          al_is_pair(xa_air_inst_dsts(hi1)) &&
          al_is_pair(xa_air_inst_args(hi1)) &&
          al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(hi1))), al_sym("var"))) {
          const auto pidx = xa_air_lv_fs_pidx(hps, xa_air_v_op_arg1(al_head(xa_air_inst_args(hi1))), int64_t{0});
          if (al_is_int(pidx)) {
            return al_cons(xa_air_v_dst_name(al_head(xa_air_inst_dsts(hi1))), pidx);
          } else {
            return al_cons(xa_air_v_dst_name(al_head(xa_air_inst_dsts(hi1))), al_head(xa_air_inst_args(hi1)));
          }
        } else {
          return nullptr;
        }
      } else {
        return al_cons(nullptr, nullptr);
      }
    }();
    const auto la = xa_air_inst_args(hi_last);
    const auto c_nm = al_if(al_is_pair(xa_air_inst_dsts(hi_last)), [&]() { return xa_air_v_dst_name(al_head(xa_air_inst_dsts(hi_last))); }, [&]() { return nullptr; });
    const auto hta = xa_air_term_args(htm);
    const auto lt_ok = ((!al_is_null(iv_bits)) &&
      (!al_is_null(lim_pair)) &&
      al_equal(al_str(xa_air_inst_op(hi_last)), "l.lt") &&
      (xa_list_len(la) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, la)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, la)), iv_bits) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, la)), al_sym("var")) &&
      (al_is_null(al_head(lim_pair)) ||
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, la)), al_head(lim_pair))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, hta)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, hta)), c_nm) &&
      al_is_null(xa_air_v_op_arg2(al_nth(int64_t{1}, hta))));
    if (!al_truthy(lt_ok)) {
      return nullptr;
    } else {
      const auto bbi = al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{1}, hta)));
      const auto bblk = al_if(al_is_null(bbi), [&]() { return nullptr; }, [&]() { return al_vec_ref(blocks, bbi); });
      const auto btm = al_if(al_is_null(bblk), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(bblk); });
      const auto hset = xa_air_opt_ll_ren_ps(hps, "", AlMap{});
      if (al_is_null(bblk) ||
        al_is_pair(xa_air_blk_params(bblk)) ||
        al_is_null(btm) ||
        (!(al_equal(al_str(xa_air_term_op(btm)), "br"))) ||
        (al_len(xa_air_blk_insts(bblk)) > int64_t{24})) {
        return nullptr;
      } else {
        const auto bta = xa_air_term_args(btm);
        const auto tbi = al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{1}, bta)));
        const auto fbi = al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{2}, bta)));
        const auto t_step = al_and(
          (!al_is_null(tbi)),
          [&]() -> AlVal {
            return al_and(
              al_is_null(xa_air_v_op_arg2(al_nth(int64_t{1}, bta))),
              [&]() -> AlVal {
                return xa_air_lv_fs_step_ok_p(al_vec_ref(blocks, tbi), hnm, hps, iv_bits);
              }
            );
          }
        );
        const auto f_step = al_and(
          (!al_is_null(fbi)),
          [&]() -> AlVal {
            return al_and(
              al_is_null(xa_air_v_op_arg2(al_nth(int64_t{2}, bta))),
              [&]() -> AlVal {
                return xa_air_lv_fs_step_ok_p(al_vec_ref(blocks, fbi), hnm, hps, iv_bits);
              }
            );
          }
        );
        const auto sbi = [&]() -> AlVal {
          if (al_truthy(f_step) && (!al_truthy(t_step))) {
            return fbi;
          } else if (al_truthy(t_step) && (!al_truthy(f_step))) {
            return tbi;
          } else {
            return int64_t{-1};
          }
        }();
        const auto exit_on_true = al_and(f_step, [&]() -> AlVal { return (!al_truthy(t_step)); });
        if (sbi < int64_t{0}) {
          return nullptr;
        } else {
          const auto pr = xa_air_lv_fs_find_preds(blocks, int64_t{0}, nb, hnm, sbi, int64_t{0}, int64_t{-1});
          const auto sc = [&]() -> AlVal {
            if (al_head(pr) == int64_t{1}) {
              return xa_air_lv_fs_scan_body(
                xa_air_blk_insts(bblk),
                int64_t{0},
                al_len(xa_air_blk_insts(bblk)),
                iv_bits,
                AlMap{},
                vt,
                hset,
                AlMap{},
                nullptr,
                int64_t{0}
              );
            } else {
              return nullptr;
            }
          }();
          if ((!al_is_null(sc)) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, bta)), al_sym("var")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, bta)), al_nth(int64_t{1}, sc))) {
            const auto hit_bi = al_if(al_truthy(exit_on_true), [&]() { return tbi; }, [&]() { return fbi; });
            const auto hit_blk = al_if(al_is_null(hit_bi), [&]() { return nullptr; }, [&]() { return al_vec_ref(blocks, hit_bi); });
            const auto hit_tm = al_if(al_is_null(hit_blk), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(hit_blk); });
            const auto dir_ret = ((!al_is_null(hit_blk)) &&
              al_is_null(xa_air_blk_params(hit_blk)) &&
              (al_len(xa_air_blk_insts(hit_blk)) == int64_t{0}) &&
              (!al_is_null(hit_tm)) &&
              al_equal(al_str(xa_air_term_op(hit_tm)), "ret") &&
              al_is_null(xa_air_term_attrs(hit_tm)) &&
              (xa_list_len(xa_air_term_args(hit_tm)) == int64_t{1}) &&
              al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(hit_tm))), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(al_head(xa_air_term_args(hit_tm))), iv_nm));
            return al_list(
              hbi,
              bbi,
              al_tail(pr),
              al_nth(int64_t{1}, la),
              al_tail(lim_pair),
              exit_on_true,
              sc,
              dir_ret
            );
          } else {
            return nullptr;
          }
        }
      }
    }
  }
}

/// Emit `v.broadcast` instructions for invariant `f64` list `invs`, returning `(rev-insts . vmap)`.
// local
[[nodiscard]] AlVal xa_air_lv_fs_emit_bcasts(auto invs, auto pfx, int64_t k, auto acc, auto vm) {
  if (al_is_null(invs)) {
    return al_cons(acc, vm);
  } else {
    const auto nm = al_head(invs);
    const auto vn = al_cat(pfx, al_cat("bc", al_str(k)));
    const auto vty = al_list(al_sym("vec"), "f64", int64_t{2});
    const auto ins = xa_air_mk_inst(
      al_list(al_list(vn, vty)),
      "v.broadcast",
      al_list(al_list(al_sym("imm-type"), vty), al_list(al_sym("var"), nm)),
      nullptr,
      nullptr,
      nullptr
    );
    return xa_air_lv_fs_emit_bcasts(
      al_tail(invs),
      pfx,
      al_fx_add(k, int64_t{1}),
      al_cons(ins, acc),
      al_put(vm, nm, al_list(al_sym("var"), vn))
    );
  }
}

/// Emit vectorized `(vec f64 2)` body instructions for `binsts[i..n-1)`, returning reversed instruction list + mask var.
// local
[[nodiscard]] AlVal xa_air_lv_fs_emit_vbody(std::vector<AlVal> binsts, int64_t i, int64_t n, auto pfx, auto off_nm, auto vm, auto acc) {
  const auto ins = al_vec_ref(binsts, i);
  const auto op = al_str(xa_air_inst_op(ins));
  const auto as = xa_air_inst_args(ins);
  const auto vty = al_list(al_sym("vec"), "f64", int64_t{2});
  if (i == al_fx_sub(n, int64_t{1})) {
    const auto pr = al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
    const auto va = al_get(vm, xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
    const auto vb = al_get(vm, xa_air_v_op_arg1(al_nth(int64_t{2}, as)));
    const auto mnm = al_cat(pfx, "vm");
    const auto cmp = [&]() -> AlVal {
      if (al_equal(pr, "olt")) {
        return xa_air_mk_inst(
          al_list(al_list(mnm, vty)),
          "v.cmpgt",
          al_list(vb, va),
          nullptr,
          nullptr,
          nullptr
        );
      } else if (al_equal(pr, "ogt")) {
        return xa_air_mk_inst(
          al_list(al_list(mnm, vty)),
          "v.cmpgt",
          al_list(va, vb),
          nullptr,
          nullptr,
          nullptr
        );
      } else {
        return xa_air_mk_inst(
          al_list(al_list(mnm, vty)),
          "v.cmpeq",
          al_list(va, vb),
          nullptr,
          nullptr,
          nullptr
        );
      }
    }();
    return al_cons(al_cons(cmp, acc), mnm);
  } else {
    const auto dn = xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins)));
    const auto vn = al_cat(pfx, al_cat("v", al_str(i)));
    const auto nins = [&]() -> AlVal {
      if (al_equal(op, "l.loadx")) {
        return xa_air_mk_inst(
          al_list(al_list(vn, vty)),
          "v.load",
          al_list(
            al_list(al_sym("imm-type"), vty),
            al_nth(int64_t{1}, as),
            al_list(al_sym("var"), off_nm)
          ),
          nullptr,
          nullptr,
          nullptr
        );
      } else {
        const auto vop = xa_air_lv_fs_vop(op);
        const auto va = al_get(vm, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
        return xa_air_mk_inst(
          al_list(al_list(vn, vty)),
          vop,
          al_if(al_equal(op, "l.fsqrt"), [&]() { return al_list(va); }, [&]() { return al_list(va, al_get(vm, xa_air_v_op_arg1(al_nth(int64_t{1}, as)))); }),
          nullptr,
          nullptr,
          nullptr
        );
      }
    }();
    return xa_air_lv_fs_emit_vbody(
      binsts,
      al_fx_add(i, int64_t{1}),
      n,
      pfx,
      off_nm,
      al_put(vm, dn, al_list(al_sym("var"), vn)),
      al_cons(nins, acc)
    );
  }
}

/// Redirect `blk-ref` target `old-nm` -> `new-nm` inside terminator operand list `ops`.
// local
[[nodiscard]] AlVal xa_air_lv_fs_redir_ops(auto ops, auto old_nm, auto new_nm, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto o = al_head(ops);
    return xa_air_lv_fs_redir_ops(
      al_tail(ops),
      old_nm,
      new_nm,
      al_cons(al_if((al_eq(xa_air_v_op_tag(o), al_sym("blk-ref")) && al_equal(xa_air_v_op_arg1(o), old_nm)), [&]() { return al_list(al_sym("blk-ref"), new_nm, xa_air_v_op_arg2(o)); }, [&]() { return o; }), acc)
    );
  }
}

/// Build fresh renamed parameter definitions and corresponding `(var ...)` operand list from `hps`.
// local
[[nodiscard]] AlVal xa_air_lv_fs_clone_ps(auto hps, auto pfx, int64_t i, auto pacc, auto vacc) {
  if (al_is_null(hps)) {
    return al_cons(al_reverse(pacc), al_reverse(vacc));
  } else {
    const auto p = al_head(hps);
    const auto nm = al_cat(pfx, al_str(i));
    const auto fs = xa_air_v_param_facts(p);
    const auto pd = al_if(al_is_null(fs), [&]() { return al_list(nm, xa_air_v_param_type(p)); }, [&]() { return al_list(nm, xa_air_v_param_type(p), fs); });
    return xa_air_lv_fs_clone_ps(
      al_tail(hps),
      pfx,
      al_fx_add(i, int64_t{1}),
      al_cons(pd, pacc),
      al_cons(al_list(al_sym("var"), nm), vacc)
    );
  }
}

/// Check whether two AIR block-param lists share exact arity and parameter types.
// local
[[nodiscard]] AlVal xa_air_lv_fs_ptys_match_p(auto ps1, auto ps2) {
  if (al_is_null(ps1) && al_is_null(ps2)) {
    return true;
  } else if (al_is_null(ps1) || al_is_null(ps2)) {
    return nullptr;
  } else if (al_equal(xa_air_v_param_type(al_head(ps1)), xa_air_v_param_type(al_head(ps2)))) {
    return xa_air_lv_fs_ptys_match_p(al_tail(ps1), al_tail(ps2));
  } else {
    return nullptr;
  }
}

/// Apply 2-wide `(vec f64 2)` early-exit search vectorization to matched loop `spec` in `fn`.
// local
[[nodiscard]] AlVal xa_air_lv_fs_apply(auto fn, auto spec) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto hbi = al_nth(int64_t{0}, spec);
  const auto bbi = al_nth(int64_t{1}, spec);
  const auto pbi = al_nth(int64_t{2}, spec);
  const auto lim_op = al_nth(int64_t{3}, spec);
  const auto lim_pidx = al_nth(int64_t{4}, spec);
  const auto exit_on_true = al_nth(int64_t{5}, spec);
  const auto sc = al_nth(int64_t{6}, spec);
  const auto dir_ret = al_nth(int64_t{7}, spec);
  const auto hblk = al_vec_ref(blocks, hbi);
  const auto hnm = xa_air_blk_name(hblk);
  const auto hps = xa_air_blk_params(hblk);
  const auto binsts = xa_air_blk_insts(al_vec_ref(blocks, bbi));
  const auto pblk = al_vec_ref(blocks, pbi);
  const auto ptm = xa_air_blk_term(pblk);
  const auto tail_nm = [&]() -> AlVal {
    if (al_truthy(dir_ret) &&
      al_equal(al_str(xa_air_term_op(ptm)), "br") &&
      (xa_list_len(xa_air_term_args(ptm)) == int64_t{3})) {
      const auto ta1 = al_nth(int64_t{1}, xa_air_term_args(ptm));
      const auto ta2 = al_nth(int64_t{2}, xa_air_term_args(ptm));
      const auto alt = al_if(al_equal(xa_air_v_op_arg1(ta1), hnm), [&]() { return ta2; }, [&]() { return ta1; });
      const auto anm = al_if(al_eq(xa_air_v_op_tag(alt), al_sym("blk-ref")), [&]() { return xa_air_v_op_arg1(alt); }, [&]() { return nullptr; });
      const auto abi = al_if(al_is_null(anm), [&]() { return nullptr; }, [&]() { return al_get(xa_air_fn_blkidx(fn), anm); });
      const auto ablk = al_if(al_is_null(abi), [&]() { return nullptr; }, [&]() { return al_vec_ref(blocks, abi); });
      if ((!al_is_null(ablk)) &&
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(ablk), "loop-header")) &&
        al_equal(xa_air_v_op_arg2(ta1), xa_air_v_op_arg2(ta2)) &&
        al_truthy(xa_air_lv_fs_ptys_match_p(xa_air_blk_params(ablk), hps))) {
        return anm;
      } else {
        return hnm;
      }
    } else {
      return hnm;
    }
  }();
  const auto pfx = xa_air_opt_ll_pick_pfx(int64_t{0}, xa_air_fn_blkidx(fn), xa_air_fn_valtbl(fn));
  const auto pre_nm = al_cat(pfx, "pre");
  const auto vh_nm = al_cat(pfx, "vh");
  const auto vb_nm = al_cat(pfx, "vb");
  const auto vs_nm = al_cat(pfx, "vs");
  const auto vhit_nm = al_cat(pfx, "hit");
  const auto pp = xa_air_lv_fs_clone_ps(hps, al_cat(pfx, "pp"), int64_t{0}, nullptr, nullptr);
  const auto vp = xa_air_lv_fs_clone_ps(hps, al_cat(pfx, "vp"), int64_t{0}, nullptr, nullptr);
  const auto lim_b_nm = al_cat(pfx, "lb");
  const auto lim2_nm = al_cat(pfx, "l2");
  const auto pre_i0 = [&]() -> AlVal {
    if (al_is_int(lim_pidx)) {
      return al_list(
        xa_air_mk_inst(
          al_list(al_list(lim_b_nm, "i64")),
          "l.val.bits",
          al_list(al_nth(lim_pidx, al_tail(pp))),
          nullptr,
          nullptr,
          nullptr
        )
      );
    } else if (al_is_pair(lim_pidx)) {
      return al_list(
        xa_air_mk_inst(
          al_list(al_list(lim_b_nm, "i64")),
          "l.val.bits",
          al_list(lim_pidx),
          nullptr,
          nullptr,
          nullptr
        )
      );
    } else {
      return nullptr;
    }
  }();
  const auto lim_src = al_if((!al_is_null(lim_pidx)), [&]() { return al_list(al_sym("var"), lim_b_nm); }, [&]() { return lim_op; });
  const auto pre_i1 = al_cons(xa_air_mk_inst(
    al_list(al_list(lim2_nm, "i64")),
    "l.sub",
    al_list(lim_src, al_list(al_sym("imm-i"), int64_t{8})),
    nullptr,
    nullptr,
    nullptr
  ), pre_i0);
  const auto bc = xa_air_lv_fs_emit_bcasts(al_nth(int64_t{0}, sc), pfx, int64_t{0}, pre_i1, AlMap{});
  const auto pre_blk = xa_air_mk_blk(
    int64_t{-1},
    pre_nm,
    al_head(pp),
    xa_air_list_to_vec(al_reverse(al_head(bc))),
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), vh_nm, al_tail(pp))),
      nullptr,
      nullptr
    ),
    nullptr
  );
  const auto vi_nm = al_cat(pfx, "vi");
  const auto vc_nm = al_cat(pfx, "vc");
  const auto vh_blk = xa_air_mk_blk(
    int64_t{-1},
    vh_nm,
    al_head(vp),
    xa_air_list_to_vec(
      al_list(
        xa_air_mk_inst(
          al_list(al_list(vi_nm, "i64")),
          "l.val.bits",
          al_list(al_head(al_tail(vp))),
          nullptr,
          nullptr,
          nullptr
        ),
        xa_air_mk_inst(
          al_list(al_list(vc_nm, "b1")),
          "l.lt",
          al_list(al_list(al_sym("var"), vi_nm), al_list(al_sym("var"), lim2_nm)),
          nullptr,
          nullptr,
          nullptr
        )
      )
    ),
    xa_air_mk_term(
      "br",
      al_list(
        al_list(al_sym("var"), vc_nm),
        al_list(al_sym("blk-ref"), vb_nm, nullptr),
        al_list(al_sym("blk-ref"), tail_nm, al_tail(vp))
      ),
      nullptr,
      nullptr
    ),
    al_list("loop-header")
  );
  const auto off_nm = al_cat(pfx, "of");
  const auto msk_nm = al_cat(pfx, "mk");
  const auto hit_nm = al_cat(pfx, "ht");
  const auto vb0 = al_list(
    xa_air_mk_inst(
      al_list(al_list(off_nm, "i64")),
      "l.add",
      al_list(al_list(al_sym("var"), vi_nm), al_list(al_sym("imm-i"), int64_t{11})),
      nullptr,
      nullptr,
      nullptr
    )
  );
  const auto vbr = xa_air_lv_fs_emit_vbody(
    binsts,
    int64_t{0},
    al_len(binsts),
    pfx,
    off_nm,
    al_tail(bc),
    vb0
  );
  const auto vb_is = al_reverse(al_cons(xa_air_mk_inst(
    al_list(al_list(hit_nm, "b1")),
    "l.ne",
    al_list(
      al_list(al_sym("var"), msk_nm),
      al_list(al_sym("imm-i"), (al_truthy(exit_on_true) ? int64_t{0} : int64_t{3}))
    ),
    nullptr,
    nullptr,
    nullptr
  ), al_cons(xa_air_mk_inst(
    al_list(al_list(msk_nm, "i64")),
    "v.movemask",
    al_list(
      al_list(al_sym("imm-type"), al_list(al_sym("vec"), "f64", int64_t{2})),
      al_list(al_sym("var"), al_tail(vbr))
    ),
    nullptr,
    nullptr,
    nullptr
  ), al_head(vbr))));
  const auto hit_tgt = al_if(al_truthy(dir_ret), [&]() { return al_list(al_sym("blk-ref"), vhit_nm, nullptr); }, [&]() { return al_list(al_sym("blk-ref"), hnm, al_tail(vp)); });
  const auto vb_blk = xa_air_mk_blk(
    int64_t{-1},
    vb_nm,
    nullptr,
    xa_air_list_to_vec(vb_is),
    xa_air_mk_term(
      "br",
      al_list(
        al_list(al_sym("var"), hit_nm),
        hit_tgt,
        al_list(al_sym("blk-ref"), vs_nm, nullptr)
      ),
      nullptr,
      nullptr
    ),
    nullptr
  );
  const auto vn_nm = al_cat(pfx, "vn");
  const auto vnv_nm = al_cat(pfx, "nv");
  const auto vs_blk = xa_air_mk_blk(
    int64_t{-1},
    vs_nm,
    nullptr,
    xa_air_list_to_vec(
      al_list(
        xa_air_mk_inst(
          al_list(al_list(vn_nm, "i64")),
          "l.add",
          al_list(al_list(al_sym("var"), vi_nm), al_list(al_sym("imm-i"), int64_t{16})),
          nullptr,
          nullptr,
          nullptr
        ),
        xa_air_mk_inst(
          al_list(al_list(vnv_nm, "val")),
          "l.fix.word",
          al_list(al_list(al_sym("var"), vn_nm)),
          al_list("fix"),
          nullptr,
          al_list(al_list("tag0", true))
        )
      )
    ),
    xa_air_mk_term(
      "jump",
      al_list(
        al_list(
          al_sym("blk-ref"),
          vh_nm,
          al_cons(al_list(al_sym("var"), vnv_nm), al_tail(al_tail(vp)))
        )
      ),
      nullptr,
      nullptr
    ),
    nullptr
  );
  const auto hl0_nm = al_cat(pfx, "h0");
  const auto his0_nm = al_cat(pfx, "hc");
  const auto hd_nm = al_cat(pfx, "hd");
  const auto hr_nm = al_cat(pfx, "hr");
  const auto hrv_nm = al_cat(pfx, "hv");
  const auto vhit_blk = [&]() -> AlVal {
    if (!al_truthy(dir_ret)) {
      return nullptr;
    } else {
      return xa_air_mk_blk(
        int64_t{-1},
        vhit_nm,
        nullptr,
        xa_air_list_to_vec(
          al_list(
            xa_air_mk_inst(
              al_list(al_list(hl0_nm, "i64")),
              "l.and",
              al_list(al_list(al_sym("var"), msk_nm), al_list(al_sym("imm-i"), int64_t{1})),
              nullptr,
              nullptr,
              nullptr
            ),
            xa_air_mk_inst(
              al_list(al_list(his0_nm, "b1")),
              "l.ne",
              al_list(
                al_list(al_sym("var"), hl0_nm),
                al_list(al_sym("imm-i"), (al_truthy(exit_on_true) ? int64_t{0} : int64_t{1}))
              ),
              nullptr,
              nullptr,
              nullptr
            ),
            xa_air_mk_inst(
              al_list(al_list(hd_nm, "i64")),
              "l.select",
              al_list(
                al_list(al_sym("var"), his0_nm),
                al_list(al_sym("imm-i"), int64_t{0}),
                al_list(al_sym("imm-i"), int64_t{8})
              ),
              nullptr,
              nullptr,
              nullptr
            ),
            xa_air_mk_inst(
              al_list(al_list(hr_nm, "i64")),
              "l.add",
              al_list(al_list(al_sym("var"), vi_nm), al_list(al_sym("var"), hd_nm)),
              nullptr,
              nullptr,
              nullptr
            ),
            xa_air_mk_inst(
              al_list(al_list(hrv_nm, "val")),
              "l.fix.word",
              al_list(al_list(al_sym("var"), hr_nm)),
              al_list("fix"),
              nullptr,
              al_list(al_list("tag0", true))
            )
          )
        ),
        xa_air_mk_term("ret", al_list(al_list(al_sym("var"), hrv_nm)), nullptr, nullptr),
        nullptr
      );
    }
  }();
  const auto npblk = xa_air_mk_blk(
    int64_t{-1},
    xa_air_blk_name(pblk),
    xa_air_blk_params(pblk),
    xa_air_blk_insts(pblk),
    xa_air_mk_term(
      xa_air_term_op(ptm),
      xa_air_lv_fs_redir_ops(xa_air_term_args(ptm), hnm, pre_nm, nullptr),
      xa_air_term_src(ptm),
      xa_air_term_attrs(ptm)
    ),
    xa_air_blk_attrs(pblk)
  );
  const auto extra = al_if(al_truthy(dir_ret), [&]() { return al_list(pre_blk, vh_blk, vb_blk, vs_blk, vhit_blk); }, [&]() { return al_list(pre_blk, vh_blk, vb_blk, vs_blk); });
  const auto nfn = xa_air_opt_rebuild_fn(
    fn,
    xa_air_opt_ll_splice_blks(blocks, int64_t{0}, nb, pbi, npblk, extra, nullptr)
  );
  if (al_truthy(xa_air_opt_loop_fn_ok_p(nfn))) {
    if (al_truthy(dir_ret)) {
      return xa_air_opt_l_cfg_dce(nfn);
    } else {
      return nfn;
    }
  } else {
    return fn;
  }
}

/// Scan `blocks[i..nb)` for the first eligible `_lf` early-exit `f64` search loop and vectorize it.
// local
[[nodiscard]] AlVal xa_air_lv_fs_scan(std::vector<AlVal> blocks, int64_t i, int64_t nb, auto blkidx, auto vt) {
  if (i >= nb) {
    return nullptr;
  } else {
    const auto sp = xa_air_lv_fs_match_hdr(blocks, i, nb, blkidx, vt);
    if (!al_is_null(sp)) {
      return sp;
    } else {
      return xa_air_lv_fs_scan(blocks, al_fx_add(i, int64_t{1}), nb, blkidx, vt);
    }
  }
}

/// Public 2-wide `(vec f64 2)` early-exit search loop vectorization pass for `-O2` AIR-L functions.
[[nodiscard]] AlVal xa_air_opt_lv_f64_search_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  if (nb < int64_t{4}) {
    return fn;
  } else {
    const auto sp = xa_air_lv_fs_scan(blocks, int64_t{0}, nb, xa_air_fn_blkidx(fn), xa_air_fn_valtbl(fn));
    if (al_is_null(sp)) {
      return fn;
    } else {
      return xa_air_lv_fs_apply(fn, sp);
    }
  }
}

/// Combined SIMD vectorization phase: runs `xa-air-opt-loop-vec-phase` plus 2-wide `f64` early-exit search vectorization.
[[nodiscard]] AlVal xa_air_opt_loop_vec_phase_all(auto fn, auto done, auto cnt, auto lim) {
  const auto pv0 = xa_air_opt_loop_vec_phase(fn, done, cnt, lim);
  if (al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(al_nth(int64_t{0}, pv0)), "acr-preempt"))) {
    return pv0;
  } else {
    const auto fs = xa_air_opt_lv_f64_search_fn(al_nth(int64_t{0}, pv0));
    if (al_eq(fs, al_nth(int64_t{0}, pv0))) {
      return pv0;
    } else {
      return al_list(fs, al_nth(int64_t{1}, pv0), al_fx_add(al_nth(int64_t{2}, pv0), int64_t{1}));
    }
  }
}

/// True when every instruction in AIR-L block `insts[i..n)` is call-free, allocation/write-free, and scalar
/// (keeping call-free SIMD loops outlined preserves full XMM/v128 register availability in JIT callers with cold calls).
// local
[[nodiscard]] AlVal xa_air_l_inl_insts_ok_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto vt) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto info = xa_air_op_info(op);
    if ((!al_is_null(info)) &&
      (!al_truthy(xa_air_v_any_call_op_p(op))) &&
      (!((al_len(op) >= int64_t{2}) &&
        (al_at_c<0>(op) == int64_t{118}) &&
        (al_at_c<1>(op) == int64_t{46}))) &&
      (!(al_equal(op, "l.alloca"))) &&
      (!(al_equal(op, "l.clo.self"))) &&
      ((al_nth(int64_t{4}, info) & int64_t{158}) == int64_t{0}) &&
      ((al_nth(int64_t{5}, info) & int64_t{193}) == int64_t{0}) &&
      (!(al_truthy(xa_air_v_has_fact_p(xa_air_inst_facts(ins), "unique")))) &&
      (!(al_truthy(xa_air_opt_h_inline_dsts_unique_p(xa_air_inst_dsts(ins), vt))))) {
      return xa_air_l_inl_insts_ok_p(insts, al_fx_add(i, int64_t{1}), n, vt);
    } else {
      return nullptr;
    }
  }
}

/// Validate blocks `b..nb-1` of a post-loop single-caller pure read-only AIR-L leaf loop; return total insts or -1.
// local
[[nodiscard]] AlVal xa_air_l_inl_blks_ok(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto vt, auto blkidx, int64_t ni, int64_t nret) {
  if (b >= nb) {
    if (nret >= int64_t{1}) {
      return ni;
    } else {
      return int64_t{-1};
    }
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto k = al_len(insts);
    const auto ni1 = al_fx_add(ni, k);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto tm_ok = al_and(
      (!al_is_null(tm)),
      [&]() -> AlVal {
        return al_and(
          al_is_null(xa_air_term_attrs(tm)),
          [&]() -> AlVal {
            return al_and(
              xa_air_opt_h_inline_term_refs_valid_p(tas, blkidx),
              [&]() -> AlVal {
                return al_or(
                  al_equal(top, "jump"),
                  [&]() -> AlVal {
                    return al_or(
                      al_equal(top, "br"),
                      [&]() -> AlVal {
                        return al_or(
                          al_equal(top, "switch"),
                          [&]() -> AlVal {
                            return al_or(
                              xa_air_opt_nonuser_trap_p(top, tas),
                              [&]() -> AlVal {
                                return al_and(
                                  al_equal(top, "ret"),
                                  [&]() -> AlVal {
                                    return al_and(
                                      (xa_list_len(tas) == int64_t{1}),
                                      [&]() -> AlVal {
                                        return xa_air_opt_licm_var_p(al_head(tas));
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
    );
    if ((ni1 <= int64_t{120}) &&
      al_truthy(tm_ok) &&
      (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) &&
      al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_blk_params(blk), vt)) &&
      al_truthy(xa_air_opt_ll_params_ok_p(xa_air_blk_params(blk))) &&
      al_truthy(xa_air_l_inl_insts_ok_p(insts, int64_t{0}, k, vt))) {
      return xa_air_l_inl_blks_ok(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        vt,
        blkidx,
        ni1,
        al_if(al_equal(top, "ret"), [&]() { return al_fx_add(nret, int64_t{1}); }, [&]() { return nret; })
      );
    } else {
      return int64_t{-1};
    }
  }
}

/// Collect eligible post-loop single-caller pure read-only AIR-L leaf-loop candidates `nm -> (fn . ninsts)`.
/// Note: relies on per-instruction `xa-air-l-inl-blks-ok` (zero calls/allocs/writes) rather than stale pre-fixpoint `effects`.
// local
[[nodiscard]] AlVal xa_air_l_inl_cands(auto fns, auto cnts, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    const auto attrs = xa_air_fn_attrs(fn);
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    const auto sites = [&]() -> AlVal {
      const auto c = al_get(cnts, nm);
      if (al_is_null(c)) {
        return int64_t{0};
      } else {
        return c;
      }
    }();
    const auto ok0 = al_and(
      ((sites == int64_t{1}) || ((sites == int64_t{2}) && (nb <= int64_t{8}))),
      [&]() -> AlVal {
        return al_and(
          al_equal(xa_air_fn_caps(fn), int64_t{0}),
          [&]() -> AlVal {
            return al_and(
              xa_air_opt_licm_tag_p(attrs, "loop-opt"),
              [&]() -> AlVal {
                return ((!(al_truthy(xa_air_v_has_attr_p(attrs, "opt-size")))) &&
                  (!(al_truthy(xa_air_v_has_attr_p(attrs, "wasm-compact")))) &&
                  (!(al_truthy(xa_air_v_has_attr_p(attrs, "wproof-body")))) &&
                  (!(al_truthy(xa_air_v_has_attr_p(attrs, "entry")))) &&
                  (!(al_truthy(xa_air_v_has_attr_p(attrs, "ffi-export")))) &&
                  (!al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(fn))) &&
                  (xa_list_len(xa_air_fn_rets(fn)) == int64_t{1}) &&
                  (nb >= int64_t{2}) &&
                  (nb <= int64_t{24}) &&
                  (xa_list_len(xa_air_blk_params(al_at_c<0>(blocks))) == xa_list_len(xa_air_fn_params(fn))) &&
                  (!(al_truthy(xa_air_opt_h_inline_acyclic_p(blocks, xa_air_fn_blkidx(fn))))));
              }
            );
          }
        );
      }
    );
    const auto ni = [&]() -> AlVal {
      if (al_truthy(ok0)) {
        return xa_air_l_inl_blks_ok(
          blocks,
          int64_t{0},
          nb,
          xa_air_fn_valtbl(fn),
          xa_air_fn_blkidx(fn),
          int64_t{0},
          int64_t{0}
        );
      } else {
        return int64_t{-1};
      }
    }();
    return xa_air_l_inl_cands(
      al_tail(fns),
      cnts,
      al_if(((ni >= int64_t{0}) && ((sites == int64_t{1}) || (ni <= int64_t{40}))), [&]() { return al_put(acc, nm, al_cons(fn, ni)); }, [&]() { return acc; })
    );
  }
}

/// Inline single-caller pure read-only AIR-L leaf loops into `-O2` callers right before PWF.
[[nodiscard]] AlVal xa_air_opt_l_inline_ro_loop_fns(auto fns) {
  const auto cnts = xa_air_opt_ll_cnt_fns(fns, AlMap{});
  const auto cands = xa_air_l_inl_cands(fns, cnts, AlMap{});
  if (al_len(cands) == int64_t{0}) {
    return fns;
  } else {
    return xa_air_opt_ll_map_fns(fns, cands, nullptr);
  }
}

/// True when block params `ps` (all fact-free) match edge args `args` in exact 1-to-1 `(var p)` order; returns reversed param names or nil.
[[nodiscard]] AlVal xa_air_opt_l_fwd_id_names(auto ps, auto args, auto acc) {
  if (al_is_null(ps) && al_is_null(args)) {
    return acc;
  } else if (al_is_null(ps) || al_is_null(args)) {
    return nullptr;
  } else if (al_is_null(xa_air_v_param_facts(al_head(ps))) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(args)), xa_air_v_param_name(al_head(ps)))) {
    return xa_air_opt_l_fwd_id_names(
      al_tail(ps),
      al_tail(args),
      al_cons(xa_air_v_param_name(al_head(ps)), acc)
    );
  } else {
    return nullptr;
  }
}

/// Detects an empty non-entry/non-handler/non-loop-header block forwarding its `k >= 1` fact-free params verbatim to `T`,
/// returning `(cons (cons 'fwd-id (cons k T)) param-names)` for single-use checking, else nil.
[[nodiscard]] AlVal xa_air_opt_l_fwd_id_cand(auto blk) {
  const auto bparams = xa_air_blk_params(blk);
  const auto binsts = xa_air_blk_insts(blk);
  if ((xa_air_blk_id(blk) == int64_t{0}) ||
    al_is_null(bparams) ||
    (!(al_len(binsts) == int64_t{0}))) {
    return nullptr;
  } else {
    const auto term = xa_air_blk_term(blk);
    const auto battrs = xa_air_blk_attrs(blk);
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    if ((!al_is_null(term)) &&
      al_is_null(xa_air_term_attrs(term)) &&
      al_truthy([&]() -> AlVal {
        const auto top = xa_air_term_op(term);
        return al_equal(al_if(al_is_str(top), [&]() { return top; }, [&]() { return al_str(top); }), "jump");
      }()) &&
      al_is_pair(targs) &&
      al_is_null(al_tail(targs)) &&
      (!(al_truthy(xa_air_opt_tags_has_p(battrs, "handler")))) &&
      (!(al_truthy(xa_air_opt_tags_has_p(battrs, "loop-header"))))) {
      const auto tgt = al_head(targs);
      if (al_eq(xa_air_v_op_tag(tgt), al_sym("blk-ref")) &&
        (!(al_equal(xa_air_v_op_arg1(tgt), xa_air_blk_name(blk))))) {
        const auto pns = xa_air_opt_l_fwd_id_names(bparams, xa_air_v_op_arg2(tgt), nullptr);
        if (al_is_null(pns)) {
          return nullptr;
        } else {
          return al_cons(al_cons(al_sym("fwd-id"), al_cons(xa_list_len(pns), xa_air_v_op_arg1(tgt))), pns);
        }
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Finds a branch-join shape and its required single-use names before scanning any uses.
[[nodiscard]] AlVal xa_air_opt_l_cbr_candidate(auto blk) {
  const auto bparams = xa_air_blk_params(blk);
  const auto insts = xa_air_blk_insts(blk);
  if ((xa_air_blk_id(blk) == int64_t{0}) ||
    (!al_is_pair(bparams)) ||
    al_is_pair(al_tail(bparams)) ||
    (al_len(insts) > int64_t{2})) {
    return nullptr;
  } else {
    const auto bname = xa_air_blk_name(blk);
    const auto battrs = xa_air_blk_attrs(blk);
    const auto term = xa_air_blk_term(blk);
    if ((!al_is_null(term)) &&
      al_truthy([&]() -> AlVal {
        const auto top = xa_air_term_op(term);
        return al_equal(al_if(al_is_str(top), [&]() { return top; }, [&]() { return al_str(top); }), "br");
      }()) &&
      al_is_pair(xa_air_term_args(term)) &&
      al_is_pair(al_tail(xa_air_term_args(term))) &&
      al_is_pair(al_tail(al_tail(xa_air_term_args(term)))) &&
      (!(al_truthy(xa_air_opt_tags_has_p(battrs, "handler")))) &&
      (!(al_truthy(xa_air_opt_tags_has_p(battrs, "loop-header"))))) {
      const auto targs = xa_air_term_args(term);
      const auto c_op = al_nth(int64_t{0}, targs);
      const auto t_ref = al_nth(int64_t{1}, targs);
      const auto f_ref = al_nth(int64_t{2}, targs);
      if (al_eq(xa_air_v_op_tag(c_op), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(t_ref), al_sym("blk-ref")) &&
        al_eq(xa_air_v_op_tag(f_ref), al_sym("blk-ref")) &&
        (!(al_equal(xa_air_v_op_arg1(t_ref), bname))) &&
        (!(al_equal(xa_air_v_op_arg1(f_ref), bname)))) {
        const auto p = xa_air_v_param_name(al_head(bparams));
        const auto pty = al_str(xa_air_v_param_type(al_head(bparams)));
        const auto cname = xa_air_v_op_arg1(c_op);
        const auto ni = al_len(insts);
        if ((ni == int64_t{0}) && al_equal(pty, "b1") && al_equal(cname, p)) {
          return al_cons(al_list(al_sym("b1-direct"), t_ref, f_ref), al_list(p));
        } else if ((ni == int64_t{2}) && al_equal(pty, "val")) {
          const auto i0 = al_at_c<0>(insts);
          const auto i1 = al_at_c<1>(insts);
          const auto d0s = xa_air_inst_dsts(i0);
          const auto d1s = xa_air_inst_dsts(i1);
          if (al_equal(al_str(xa_air_inst_op(i0)), "l.val.bits") &&
            al_is_pair(d0s) &&
            al_is_null(al_tail(d0s)) &&
            al_equal(al_str(xa_air_v_param_type(al_head(d0s))), "i64") &&
            al_equal(xa_air_inst_args(i0), al_list(al_list(al_sym("var"), p))) &&
            al_is_pair(d1s) &&
            al_is_null(al_tail(d1s)) &&
            al_equal(xa_air_v_dst_name(al_head(d1s)), cname)) {
            const auto v1 = xa_air_v_dst_name(al_head(d0s));
            const auto op1 = al_str(xa_air_inst_op(i1));
            const auto eq7v = xa_air_opt_match_eq7_var(op1, xa_air_inst_args(i1));
            if (al_equal(eq7v, v1)) {
              return al_cons(al_list(
                (al_equal(op1, "l.eq") ? al_sym("val-is-nil") : al_sym("val-not-nil")),
                t_ref,
                f_ref
              ), al_list(p, v1, cname));
            } else {
              return nullptr;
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
    } else {
      return nullptr;
    }
  }
}

/// Tests only the SSA names whose single-use status matters for a threading candidate.
[[nodiscard]] AlVal xa_air_opt_l_cbr_single_uses_p(auto names, auto uses_m) {
  return al_or(
    al_is_null(names),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_get(uses_m, al_head(names)), int64_t{1}),
        [&]() -> AlVal {
          return xa_air_opt_l_cbr_single_uses_p(al_tail(names), uses_m);
        }
      );
    }
  );
}

/// True when an AIR fact list proves a static vector lookup-table kind (`vec` or packed typed vector).
// local
[[nodiscard]] AlVal xa_air_opt_licm_vec_kind_p(auto facts) {
  if (al_is_null(facts)) {
    return nullptr;
  } else if (al_is_pair(al_head(facts)) &&
    al_equal(al_head(al_head(facts)), "kind") &&
    al_is_pair(al_tail(al_head(facts))) &&
    al_equal(al_nth(int64_t{1}, al_head(facts)), "vec")) {
    return true;
  } else {
    return xa_air_opt_licm_vec_kind_p(al_tail(facts));
  }
}

/// True for a static data-section string or vector LUT constant `(h.const (data sym))` (2 insns on x86-64, 3 on AArch64);
/// never matches boxed `f64` data constants so branchless `fabs` and cold-path box-sinking patterns stay intact.
[[nodiscard]] AlVal xa_air_opt_licm_dconst_p(auto ins) {
  const auto dsts = xa_air_inst_dsts(ins);
  const auto args = xa_air_inst_args(ins);
  const auto facts = xa_air_inst_facts(ins);
  return al_and(
    al_is_pair(dsts),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_nth(int64_t{1}, al_head(dsts)), "val"),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "h.const"),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(args),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(al_tail(args)),
                    [&]() -> AlVal {
                      return al_and(
                        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-data")),
                        [&]() -> AlVal {
                          return al_or(
                            xa_air_opt_licm_str_kind_p(facts),
                            [&]() -> AlVal {
                              return al_or(
                                xa_air_opt_licm_vec_kind_p(facts),
                                [&]() -> AlVal {
                                  return xa_air_opt_licm_pvec_kind_p(facts);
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

/// True when `ins` is a static lookup-table string (`(attr slen N)` with `N >= 128`) worth hoisting past cold safepoints.
// local
[[nodiscard]] AlVal xa_air_opt_licm_lut_str_p(auto ins) {
  const auto sl = xa_air_opt_kb_attr_int(xa_air_inst_attrs(ins), "slen");
  return ((!al_is_null(sl)) && (sl >= int64_t{128}));
}

/// True when candidate `c` in a non-cold block is worth hoisting on its own under the register-pressure budget.
[[nodiscard]] AlVal xa_air_opt_licm_want_p(auto c, auto skip_p, auto cx) {
  return al_and(
    (!al_is_null(c)),
    [&]() -> AlVal {
      return al_and(
        (!al_truthy(skip_p)),
        [&]() -> AlVal {
          return al_or(
            al_and(
              (!al_truthy(al_at_c<5>(cx))),
              [&]() -> AlVal {
                return al_and(
                  (!al_truthy(al_at_c<10>(cx))),
                  [&]() -> AlVal {
                    return xa_air_opt_licm_fconst_p(c);
                  }
                );
              }
            ),
            [&]() -> AlVal {
              return al_and(
                xa_air_opt_licm_dconst_p(c),
                [&]() -> AlVal {
                  return al_or(
                    ((!al_truthy(al_at_c<5>(cx))) && (!al_truthy(al_at_c<10>(cx)))),
                    [&]() -> AlVal {
                      return xa_air_opt_licm_lut_str_p(c);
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

/// Counts non-cold blocks/insts and total blocks against LICM's small-loop pressure-measurement bound.
[[nodiscard]] AlVal xa_air_opt_licm_small_hot_p(auto bids, auto bm, auto blocks, int64_t nb, int64_t ni) {
  return xa_air_opt_licm_small_hot_loop(bids, bm, blocks, nb, ni, int64_t{0});
}

/// Tail-recursive bound check: hot_blks <= 64, hot_insts <= 700, total_blks <= 220 (covers unrolled LUT loops like base64).
// local
[[nodiscard]] AlVal xa_air_opt_licm_small_hot_loop(auto bids, auto bm, auto blocks, int64_t nb, int64_t ni, int64_t tot) {
  if ((nb > int64_t{64}) || (ni > int64_t{700}) || (tot > int64_t{220})) {
    return nullptr;
  } else if (al_is_null(bids)) {
    return true;
  } else if (al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, al_head(bids))), "cold"))) {
    return xa_air_opt_licm_small_hot_loop(
      al_tail(bids),
      bm,
      blocks,
      nb,
      ni,
      al_fx_add(tot, int64_t{1})
    );
  } else {
    return xa_air_opt_licm_small_hot_loop(
      al_tail(bids),
      bm,
      blocks,
      al_fx_add(nb, int64_t{1}),
      al_fx_add(ni, al_len(al_get(bm, al_head(bids)))),
      al_fx_add(tot, int64_t{1})
    );
  }
}

/// Records zero-cost `l.val.bits` and `l.fix.word` copy aliases of one block's staying instructions into `amap`.
// local
[[nodiscard]] AlVal xa_air_opt_licm_alias_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto hs, auto amap) {
  if (i >= n) {
    return amap;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto args = xa_air_inst_args(ins);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto ok = al_and(
      (!(al_truthy(xa_air_opt_licm_moved_p(ins, hs)))),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(dsts),
          [&]() -> AlVal {
            return al_and(
              al_is_null(al_tail(dsts)),
              [&]() -> AlVal {
                return al_and(
                  (al_equal(op, "l.val.bits") || al_equal(op, "l.fix.word")),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_pair(args),
                      [&]() -> AlVal {
                        return al_and(
                          al_is_null(al_tail(args)),
                          [&]() -> AlVal {
                            return xa_air_opt_licm_var_p(al_head(args));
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
    if (!al_truthy(ok)) {
      return xa_air_opt_licm_alias_insts(insts, al_fx_add(i, int64_t{1}), n, hs, amap);
    } else {
      const auto dn = al_nth(int64_t{0}, al_head(dsts));
      const auto sn = al_nth(int64_t{1}, al_head(args));
      return xa_air_opt_licm_alias_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        hs,
        al_if((al_equal(dn, sn) || al_has(amap, dn)), [&]() { return amap; }, [&]() { return al_put(amap, dn, al_list(al_sym("var"), sn)); })
      );
    }
  }
}

/// Builds a pressure-estimation alias map layering zero-cost `val.bits`/`fix.word` copies onto `msub`.
[[nodiscard]] AlVal xa_air_opt_licm_alias_map(auto bids, auto bm, auto blocks, auto hs, auto msub) {
  if (al_is_null(bids)) {
    return msub;
  } else {
    const auto b = al_head(bids);
    return xa_air_opt_licm_alias_map(
      al_tail(bids),
      bm,
      blocks,
      hs,
      [&]() -> AlVal {
        if (al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "cold"))) {
          return msub;
        } else {
          const auto iv = al_get(bm, b);
          return xa_air_opt_licm_alias_insts(iv, int64_t{0}, al_len(iv), hs, msub);
        }
      }()
    );
  }
}

/// True when any instruction in `insts[i..n)` reads SSA variable `dn` (resolved through `msub`).
// local
[[nodiscard]] bool xa_air_opt_licm_insts_read_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto dn, auto msub) {
  if (i >= n) {
    return false;
  } else if (xa_air_opt_licm_vars_has_p(
    xa_air_opt_licm_term_vars(xa_air_inst_args(al_vec_ref(insts, i)), nullptr),
    dn,
    msub
  )) {
    return true;
  } else {
    return xa_air_opt_licm_insts_read_p(insts, al_fx_add(i, int64_t{1}), n, dn, msub);
  }
}

/// True when any name in `vs` resolves through `msub` to `dn`.
// local
[[nodiscard]] bool xa_air_opt_licm_vars_has_p(auto vs, auto dn, auto msub) {
  if (al_is_null(vs)) {
    return false;
  } else if (al_equal(xa_air_opt_licm_resolve(al_head(vs), msub, int64_t{0}), dn)) {
    return true;
  } else {
    return xa_air_opt_licm_vars_has_p(al_tail(vs), dn, msub);
  }
}

/// Counts distinct non-cold loop blocks reading `dn` (capped at 3).
// local
[[nodiscard]] int64_t xa_air_opt_licm_use_blks(auto dn, auto bids, auto bm, auto blocks, auto msub, int64_t cnt) {
  if (al_is_null(bids) || (cnt >= int64_t{3})) {
    return cnt;
  } else {
    const auto b = al_head(bids);
    const auto blk = al_vec_ref(blocks, b);
    if (al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))) {
      return xa_air_opt_licm_use_blks(dn, al_tail(bids), bm, blocks, msub, cnt);
    } else {
      const auto iv = al_get(bm, b);
      const auto tm = xa_air_blk_term(blk);
      const auto hit = al_or(
        xa_air_opt_licm_insts_read_p(iv, int64_t{0}, al_len(iv), dn, msub),
        [&]() -> AlVal {
          return ((!al_is_null(tm)) &&
            xa_air_opt_licm_vars_has_p(
              xa_air_opt_licm_term_vars(xa_air_term_args(tm), nullptr),
              dn,
              msub
            ));
        }
      );
      return xa_air_opt_licm_use_blks(
        dn,
        al_tail(bids),
        bm,
        blocks,
        msub,
        al_if(al_truthy(hit), [&]() { return al_fx_add(cnt, int64_t{1}); }, [&]() { return cnt; })
      );
    }
  }
}

/// Promotes optional length loads that either merge >= 2 duplicate loads or are already live across >= 3 non-cold blocks.
[[nodiscard]] AlVal xa_air_opt_licm_trim_opt(auto us, auto groups, auto subst, auto opt, auto bids, auto bm, auto cx) {
  if (al_len(opt) == int64_t{0}) {
    return opt;
  } else {
    return xa_air_opt_licm_trim_opt_loop(
      us,
      groups,
      xa_air_opt_licm_merge_subst(subst, al_at_c<8>(cx)),
      opt,
      bids,
      bm,
      al_at_c<4>(cx)
    );
  }
}

/// Counts total operand references to `dn` (resolved through `msub`) in `insts[i..n)` up to cap `lim`.
// local
[[nodiscard]] int64_t xa_air_opt_licm_insts_rcnt(std::vector<AlVal> insts, int64_t i, int64_t n, auto dn, auto msub, int64_t cnt, int64_t lim) {
  if ((i >= n) || (cnt >= lim)) {
    return cnt;
  } else {
    return xa_air_opt_licm_insts_rcnt(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      dn,
      msub,
      xa_air_opt_licm_vars_cnt(
        xa_air_opt_licm_term_vars(xa_air_inst_args(al_vec_ref(insts, i)), nullptr),
        dn,
        msub,
        cnt,
        lim
      ),
      lim
    );
  }
}

/// Counts names in `vs` resolving through `msub` to `dn`, stopping at `lim`.
// local
[[nodiscard]] int64_t xa_air_opt_licm_vars_cnt(auto vs, auto dn, auto msub, int64_t cnt, int64_t lim) {
  if (al_is_null(vs) || (cnt >= lim)) {
    return cnt;
  } else if (al_equal(xa_air_opt_licm_resolve(al_head(vs), msub, int64_t{0}), dn)) {
    return xa_air_opt_licm_vars_cnt(al_tail(vs), dn, msub, al_fx_add(cnt, int64_t{1}), lim);
  } else {
    return xa_air_opt_licm_vars_cnt(al_tail(vs), dn, msub, cnt, lim);
  }
}

/// Counts total non-cold loop reads of `dn` up to cap `lim`.
// local
[[nodiscard]] int64_t xa_air_opt_licm_use_cnt(auto dn, auto bids, auto bm, auto blocks, auto msub, int64_t cnt, int64_t lim) {
  if (al_is_null(bids) || (cnt >= lim)) {
    return cnt;
  } else {
    const auto b = al_head(bids);
    const auto blk = al_vec_ref(blocks, b);
    if (al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))) {
      return xa_air_opt_licm_use_cnt(dn, al_tail(bids), bm, blocks, msub, cnt, lim);
    } else {
      const auto iv = al_get(bm, b);
      return xa_air_opt_licm_use_cnt(
        dn,
        al_tail(bids),
        bm,
        blocks,
        msub,
        xa_air_opt_licm_insts_rcnt(iv, int64_t{0}, al_len(iv), dn, msub, cnt, lim),
        lim
      );
    }
  }
}

/// Tail-recursive walk backing `xa-air-opt-licm-trim-opt`.
// local
[[nodiscard]] AlVal xa_air_opt_licm_trim_opt_loop(auto us, auto groups, auto msub, auto opt, auto bids, auto bm, auto blocks) {
  if (al_is_null(us) || (al_len(opt) == int64_t{0})) {
    return opt;
  } else {
    const auto ins = al_head(us);
    const auto dn = al_nth(int64_t{0}, al_head(xa_air_inst_dsts(ins)));
    const auto in_opt = al_has(opt, dn);
    const auto ld_p = al_and(
      in_opt,
      [&]() -> AlVal {
        return al_eq(xa_air_opt_licm_op_class(xa_air_opt_licm_opstr(xa_air_inst_op(ins))), al_sym("load"));
      }
    );
    const auto lut_p = al_and(
      in_opt,
      [&]() -> AlVal {
        return al_and(
          (!al_truthy(ld_p)),
          [&]() -> AlVal {
            return al_and(
              xa_air_opt_licm_dconst_p(ins),
              [&]() -> AlVal {
                return xa_air_opt_licm_lut_str_p(ins);
              }
            );
          }
        );
      }
    );
    const auto promo = al_or(
      al_and(
        ld_p,
        [&]() -> AlVal {
          return (al_is_pair(al_get(groups, dn)) ||
            (xa_air_opt_licm_use_blks(dn, bids, bm, blocks, msub, int64_t{0}) >= int64_t{3}));
        }
      ),
      [&]() -> AlVal {
        return al_and(
          lut_p,
          [&]() -> AlVal {
            return (xa_air_opt_licm_use_cnt(dn, bids, bm, blocks, msub, int64_t{0}, int64_t{4}) >= int64_t{4});
          }
        );
      }
    );
    return xa_air_opt_licm_trim_opt_loop(
      al_tail(us),
      groups,
      msub,
      al_if(al_truthy(promo), [&]() { return al_del(opt, dn); }, [&]() { return opt; }),
      bids,
      bm,
      blocks
    );
  }
}

/// True when `xnm` is a provably narrow `i64` (`|x| <= 2^50`) so `(x << 3) + 8*k` (|8*k| <= 2^40) never wraps `i64`.
// local
[[nodiscard]] bool xa_air_opt_l_narrow50_p(auto xnm, auto valtbl, auto blocks, int64_t depth) {
  if (depth >= int64_t{3}) {
    return false;
  } else {
    const auto ent = al_get(valtbl, xnm);
    const auto dty = al_if((al_is_pair(ent) && (!(al_is_null(al_nth(int64_t{1}, ent))))), [&]() { return al_str(al_nth(int64_t{1}, ent)); }, [&]() { return ""; });
    const auto dop = al_if((al_is_pair(ent) && (!(al_is_null(al_nth(int64_t{5}, ent))))), [&]() { return al_str(al_nth(int64_t{5}, ent)); }, [&]() { return ""; });
    if (!(al_equal(dty, "i64"))) {
      return false;
    } else if (al_equal(dop, "l.sext") || al_equal(dop, "l.zext")) {
      const auto site = xa_air_opt_licm_site(xnm, valtbl, blocks);
      const auto sargs = al_if(((!al_is_null(site)) && (!(al_is_null(al_nth(int64_t{1}, site))))), [&]() { return xa_air_inst_args(al_nth(int64_t{1}, site)); }, [&]() { return nullptr; });
      const auto src_op = [&]() -> AlVal {
        if (al_is_pair(sargs) &&
          al_eq(xa_air_v_op_tag(al_head(sargs)), al_sym("imm-type")) &&
          al_is_pair(al_tail(sargs))) {
          return al_nth(int64_t{1}, sargs);
        } else if (al_is_pair(sargs)) {
          return al_head(sargs);
        } else {
          return nullptr;
        }
      }();
      const auto sw = al_if(al_is_null(src_op), [&]() { return int64_t{0}; }, [&]() { return xa_air_opt_kb_width(xa_air_v_op_type(src_op, valtbl)); });
      return ((sw > int64_t{0}) && (sw <= int64_t{32}));
    } else if (al_equal(dop, "l.and")) {
      const auto site = xa_air_opt_licm_site(xnm, valtbl, blocks);
      const auto sargs = al_if(((!al_is_null(site)) && (!(al_is_null(al_nth(int64_t{1}, site))))), [&]() { return xa_air_inst_args(al_nth(int64_t{1}, site)); }, [&]() { return nullptr; });
      return (al_is_pair(sargs) &&
        al_is_pair(al_tail(sargs)) &&
        ((al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, sargs)), al_sym("imm-i")) &&
            (xa_air_v_op_arg1(al_nth(int64_t{0}, sargs)) >= int64_t{0}) &&
            (xa_air_v_op_arg1(al_nth(int64_t{0}, sargs)) <= int64_t{1125899906842624LL})) ||
          (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, sargs)), al_sym("imm-i")) &&
            (xa_air_v_op_arg1(al_nth(int64_t{1}, sargs)) >= int64_t{0}) &&
            (xa_air_v_op_arg1(al_nth(int64_t{1}, sargs)) <= int64_t{1125899906842624LL}))));
    } else if (al_equal(dop, "l.sar")) {
      const auto site = xa_air_opt_licm_site(xnm, valtbl, blocks);
      const auto sargs = al_if(((!al_is_null(site)) && (!(al_is_null(al_nth(int64_t{1}, site))))), [&]() { return xa_air_inst_args(al_nth(int64_t{1}, site)); }, [&]() { return nullptr; });
      return (al_is_pair(sargs) &&
        al_is_pair(al_tail(sargs)) &&
        ((al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, sargs)), al_sym("imm-i")) &&
            al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_nth(int64_t{1}, sargs)))) &&
            ((xa_air_v_op_arg1(al_nth(int64_t{1}, sargs)) & int64_t{63}) >= int64_t{13})) ||
          (al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, sargs)), al_sym("var")) &&
            xa_air_opt_l_narrow50_p(
              xa_air_v_op_arg1(al_nth(int64_t{0}, sargs)),
              valtbl,
              blocks,
              al_fx_add(depth, int64_t{1})
            ))));
    } else if (al_equal(dop, "l.shr")) {
      const auto site = xa_air_opt_licm_site(xnm, valtbl, blocks);
      const auto sargs = al_if(((!al_is_null(site)) && (!(al_is_null(al_nth(int64_t{1}, site))))), [&]() { return xa_air_inst_args(al_nth(int64_t{1}, site)); }, [&]() { return nullptr; });
      return (al_is_pair(sargs) &&
        al_is_pair(al_tail(sargs)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, sargs)), al_sym("imm-i")) &&
        al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_nth(int64_t{1}, sargs)))) &&
        ((xa_air_v_op_arg1(al_nth(int64_t{1}, sargs)) & int64_t{63}) >= int64_t{14}));
    } else {
      return false;
    }
  }
}

/// Extended `(l.sar (l.add (l.shl x 3) 8*k) 3)` -> `(l.add x k)` matcher for narrow50 `x` (sext/zext, masked, shifted).
[[nodiscard]] AlVal xa_air_opt_l_match_sar3_add_ext(auto a0, auto def_m, auto valtbl, auto blocks) {
  if (!(al_eq(xa_air_v_op_tag(a0), al_sym("var")))) {
    return nullptr;
  } else {
    const auto da = al_get(def_m, xa_air_v_op_arg1(a0));
    if (!(al_is_pair(da) &&
      al_eq(al_head(da), al_sym("add-imm")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, da)), al_sym("var")))) {
      return nullptr;
    } else {
      const auto k8 = al_nth(int64_t{2}, da);
      const auto ds = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{1}, da)));
      if (al_is_int(k8) &&
        (!al_is_f64(k8)) &&
        (al_mod(k8, int64_t{8}) == int64_t{0}) &&
        (k8 >= int64_t{-1099511627776LL}) &&
        (k8 <= int64_t{1099511627775LL}) &&
        al_is_pair(ds) &&
        al_eq(al_head(ds), al_sym("shl")) &&
        (al_nth(int64_t{2}, ds) == int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ds)), al_sym("var")) &&
        xa_air_opt_l_narrow50_p(
          xa_air_v_op_arg1(al_nth(int64_t{1}, ds)),
          valtbl,
          blocks,
          int64_t{0}
        )) {
        return al_cons(al_nth(int64_t{1}, ds), al_div(k8, int64_t{8}));
      } else {
        return nullptr;
      }
    }
  }
}

/// True when `op` is a shift-factorable modular `i64` binary op (`l.or`/`l.and`/`l.xor`/`l.add`/`l.sub`).
// local
[[nodiscard]] bool xa_air_opt_sf_op_p(auto op) {
  return (al_equal(op, "l.or") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.add") ||
    al_equal(op, "l.sub"));
}

/// Returns true when any block in `blocks[b..nb)` has an `l.shl` instruction (cross-block factoring candidate).
// local
[[nodiscard]] bool xa_air_opt_sf_has_cand_p(std::vector<AlVal> blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto iv = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_opt_sf_has_shl_is(iv, int64_t{0}, al_len(iv));
  }())) {
    return true;
  } else {
    return xa_air_opt_sf_has_cand_p(blocks, al_fx_add(b, int64_t{1}), nb);
  }
}

// local
[[nodiscard]] bool xa_air_opt_sf_has_shl_is(std::vector<AlVal> insts, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i))), "l.shl")) {
    return true;
  } else {
    return xa_air_opt_sf_has_shl_is(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// Collect SSA vars that feed a `l.sar _ 3` (directly or through pure `sf-op` chains) in reverse-RPO.
// local
[[nodiscard]] AlVal xa_air_opt_sf_sar3_uses(auto rrpo, std::vector<AlVal> blocks, auto acc) {
  if (al_is_null(rrpo)) {
    return acc;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blocks, al_head(rrpo)));
    return xa_air_opt_sf_sar3_uses(
      al_tail(rrpo),
      blocks,
      xa_air_opt_sf_sar3_is(iv, al_fx_sub(al_len(iv), int64_t{1}), acc)
    );
  }
}

/// Counts direct `(l.sar v 3)` uses and propagates transitive shift-factor demand backward over one block.
// local
[[nodiscard]] AlVal xa_air_opt_sf_sar3_is(std::vector<AlVal> insts, int64_t i, auto acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto d0 = al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    const auto acc1 = [&]() -> AlVal {
      if (al_equal(op, "l.sar") &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
        al_equal(al_nth(int64_t{1}, args), sexp(al_sym("imm-i"), int64_t{3}))) {
        const auto vn = xa_air_v_op_arg1(al_nth(int64_t{0}, args));
        const auto c = al_get(acc, vn);
        return al_put(acc, vn, al_if(al_is_int(c), [&]() { return al_fx_add(c, int64_t{1}); }, [&]() { return int64_t{1}; }));
      } else if ((!al_is_null(d0)) &&
        al_has(acc, d0) &&
        xa_air_opt_sf_op_p(op) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args))) {
        const auto a0 = al_nth(int64_t{0}, args);
        const auto a1 = al_nth(int64_t{1}, args);
        const auto m1 = al_if(al_eq(xa_air_v_op_tag(a0), al_sym("var")), [&]() { return al_put(acc, xa_air_v_op_arg1(a0), true); }, [&]() { return acc; });
        if (al_eq(xa_air_v_op_tag(a1), al_sym("var"))) {
          return al_put(m1, xa_air_v_op_arg1(a1), true);
        } else {
          return m1;
        }
      } else {
        return acc;
      }
    }();
    return xa_air_opt_sf_sar3_is(insts, al_fx_sub(i, int64_t{1}), acc1);
  }
}

/// Looks up an SSA variable's whole-function use count, returning 0 when absent.
// local
[[nodiscard]] int64_t xa_air_opt_sf_uses(auto uses_m, auto vn) {
  const auto c = al_get(uses_m, vn);
  if (al_is_null(c)) {
    return int64_t{0};
  } else {
    return c;
  }
}

/// Updates `fit61-m` (and `fit60-m` via 2nd map) for one `i64` instruction whose output provably fits signed 61 bits (or ±2^58).
// local
[[nodiscard]] AlVal xa_air_opt_sf_track_fit61(auto d0, auto op, auto args, auto valtbl, auto fit61_m, auto fit60_m, auto lt_m, auto ge0_m) {
  const auto f61 = [&]() -> AlVal {
    if (al_equal(op, "l.ctz") || al_equal(op, "l.clz") || al_equal(op, "l.popcnt")) {
      return al_put(fit61_m, d0, true);
    } else if (al_equal(op, "l.zext")) {
      const auto s = al_if((al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type"))), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
      const auto sty = al_if(al_is_null(s), [&]() { return ""; }, [&]() { return al_str(xa_air_v_op_type(s, valtbl)); });
      if (al_equal(sty, "b1") || al_equal(sty, "i8") || al_equal(sty, "i16") || al_equal(sty, "i32")) {
        return al_put(fit61_m, d0, true);
      } else {
        return fit61_m;
      }
    } else if (al_equal(op, "l.sext")) {
      const auto s = al_if((al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type"))), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
      const auto sty = al_if(al_is_null(s), [&]() { return ""; }, [&]() { return al_str(xa_air_v_op_type(s, valtbl)); });
      if (al_equal(sty, "i8") || al_equal(sty, "i16") || al_equal(sty, "i32")) {
        return al_put(fit61_m, d0, true);
      } else {
        return fit61_m;
      }
    } else if (al_equal(op, "l.sar") && al_is_pair(args) && al_is_pair(al_tail(args))) {
      const auto a0 = al_nth(int64_t{0}, args);
      const auto a1 = al_nth(int64_t{1}, args);
      if ((al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
          al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(a1))) &&
          ((xa_air_v_op_arg1(a1) & int64_t{63}) >= int64_t{3})) ||
        al_truthy(xa_air_opt_l_op_fit61_p(a0, fit61_m, valtbl))) {
        return al_put(fit61_m, d0, true);
      } else {
        return fit61_m;
      }
    } else if (al_equal(op, "l.shr") &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
      al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_nth(int64_t{1}, args)))) &&
      ((xa_air_v_op_arg1(al_nth(int64_t{1}, args)) & int64_t{63}) >= int64_t{4})) {
      return al_put(fit61_m, d0, true);
    } else if (al_equal(op, "l.and") && al_is_pair(args) && al_is_pair(al_tail(args))) {
      const auto a0 = al_nth(int64_t{0}, args);
      const auto a1 = al_nth(int64_t{1}, args);
      if ((al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
          (xa_air_v_op_arg1(a0) >= int64_t{0}) &&
          (xa_air_v_op_arg1(a0) <= int64_t{1152921504606846975LL})) ||
        (al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
          (xa_air_v_op_arg1(a1) >= int64_t{0}) &&
          (xa_air_v_op_arg1(a1) <= int64_t{1152921504606846975LL})) ||
        (al_truthy(xa_air_opt_l_op_fit61_p(a0, fit61_m, valtbl)) &&
          al_truthy(xa_air_opt_l_op_fit61_p(a1, fit61_m, valtbl)))) {
        return al_put(fit61_m, d0, true);
      } else {
        return fit61_m;
      }
    } else if ((al_equal(op, "l.or") || al_equal(op, "l.xor")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_truthy(xa_air_opt_l_op_fit61_p(al_nth(int64_t{0}, args), fit61_m, valtbl)) &&
      al_truthy(xa_air_opt_l_op_fit61_p(al_nth(int64_t{1}, args), fit61_m, valtbl))) {
      return al_put(fit61_m, d0, true);
    } else if ((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      const auto a0 = al_nth(int64_t{0}, args);
      const auto a1 = al_nth(int64_t{1}, args);
      const auto sp = al_equal(op, "l.sub");
      const auto v = al_if(al_eq(xa_air_v_op_tag(a0), al_sym("var")), [&]() { return xa_air_v_op_arg1(a0); }, [&]() { return nullptr; });
      const auto k = [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
          al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(a1)))) {
          return xa_air_v_op_arg1(a1);
        } else {
          return nullptr;
        }
      }();
      if ((!al_is_null(v)) &&
        (!al_is_null(k)) &&
        al_has(fit60_m, v) &&
        (k >= int64_t{-1048576}) &&
        (k <= int64_t{1048576})) {
        return al_put(fit61_m, d0, true);
      } else if ((!al_truthy(sp)) &&
        (!al_is_null(v)) &&
        (!al_is_null(k)) &&
        (k >= int64_t{1}) &&
        al_truthy([&]() -> AlVal {
          const auto lm = al_get(lt_m, v);
          return (al_is_int(lm) && (k <= lm));
        }())) {
        return al_put(fit61_m, d0, true);
      } else if (al_truthy(sp) &&
        (!al_is_null(v)) &&
        (!al_is_null(k)) &&
        (k >= int64_t{1}) &&
        (k <= int64_t{64}) &&
        al_has(ge0_m, v)) {
        return al_put(fit61_m, d0, true);
      } else {
        return fit61_m;
      }
    } else {
      return fit61_m;
    }
  }();
  const auto f60 = [&]() -> AlVal {
    if (al_equal(op, "l.ctz") ||
      al_equal(op, "l.clz") ||
      al_equal(op, "l.popcnt") ||
      al_equal(op, "l.sext") ||
      al_equal(op, "l.zext")) {
      if (al_has(f61, d0)) {
        return al_put(fit60_m, d0, true);
      } else {
        return fit60_m;
      }
    } else if (al_equal(op, "l.and") &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      ((al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-i")) &&
          (xa_air_v_op_arg1(al_nth(int64_t{0}, args)) >= int64_t{0}) &&
          (xa_air_v_op_arg1(al_nth(int64_t{0}, args)) <= int64_t{288230376151711743LL})) ||
        (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
          (xa_air_v_op_arg1(al_nth(int64_t{1}, args)) >= int64_t{0}) &&
          (xa_air_v_op_arg1(al_nth(int64_t{1}, args)) <= int64_t{288230376151711743LL})))) {
      return al_put(fit60_m, d0, true);
    } else if (al_equal(op, "l.sar") &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
      al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_nth(int64_t{1}, args)))) &&
      ((xa_air_v_op_arg1(al_nth(int64_t{1}, args)) & int64_t{63}) >= int64_t{6})) {
      return al_put(fit60_m, d0, true);
    } else {
      return fit60_m;
    }
  }();
  return al_cons(f61, f60);
}

/// True when `d0` (result of factoring an immediate across `l.shl _ k`) reaches a same-block cancellation (`l.sar 3`,
/// `l.eq`/`l.ne 0`, `l.loadx` for `k=2,3`, or a shifted binary combine), preventing no-op rewrites like `(x<<3)-8 -> (x-1)<<3`.
// local
[[nodiscard]] bool xa_air_opt_sf_imm_pays_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto d0, int64_t k) {
  if (i >= n) {
    return false;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto attrs = xa_air_inst_attrs(ins);
    if (!(al_truthy(xa_air_opt_l_dp_noncall_nogc_p(op, attrs)))) {
      return false;
    } else if (al_equal(op, "l.sar") &&
      (k == int64_t{3}) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, args)), d0) &&
      al_equal(al_nth(int64_t{1}, args), sexp(al_sym("imm-i"), int64_t{3}))) {
      return true;
    } else if ((al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
      (k == int64_t{3}) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      ((al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, args)), d0) &&
          al_equal(al_nth(int64_t{1}, args), sexp(al_sym("imm-i"), int64_t{0}))) ||
        (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), d0) &&
          al_equal(al_nth(int64_t{0}, args), sexp(al_sym("imm-i"), int64_t{0}))))) {
      return true;
    } else if (al_equal(op, "l.loadx") &&
      ((k == int64_t{2}) || (k == int64_t{3})) &&
      (xa_list_len(args) >= int64_t{4}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, args)), d0) &&
      al_equal(al_nth(int64_t{3}, args), sexp(al_sym("imm-i"), int64_t{1}))) {
      return true;
    } else if (xa_air_opt_sf_op_p(op) &&
      al_is_null(attrs) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      ((al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, args)), d0)) ||
        (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), d0)))) {
      const auto dsts = xa_air_inst_dsts(ins);
      if (al_is_pair(dsts) && al_is_null(al_tail(dsts))) {
        const auto a0 = al_nth(int64_t{0}, args);
        const auto a1 = al_nth(int64_t{1}, args);
        if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) && al_eq(xa_air_v_op_tag(a1), al_sym("var"))) {
          return xa_air_opt_sf_def_shl_k_p(
            insts,
            int64_t{0},
            n,
            xa_air_v_op_arg1(al_if(al_equal(xa_air_v_op_arg1(a0), d0), [&]() { return a1; }, [&]() { return a0; })),
            k
          );
        } else {
          return xa_air_opt_sf_imm_pays_p(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            xa_air_v_dst_name(al_head(dsts)),
            k
          );
        }
      } else {
        return false;
      }
    } else {
      return xa_air_opt_sf_imm_pays_p(insts, al_fx_add(i, int64_t{1}), n, d0, k);
    }
  }
}

/// True when `o` is defined in `insts[i..n)` by `(l.shl _ (i k))`: only a genuinely shifted partner makes a combine pay
/// (a combine with a tagged word would reassociate `(x<<k) - c` into a form whose tag0 result no checker can prove).
// local
[[nodiscard]] bool xa_air_opt_sf_def_shl_k_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto o, int64_t k) {
  if (i >= n) {
    return false;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    if (al_is_pair(ds) && al_is_null(al_tail(ds)) && al_equal(xa_air_v_dst_name(al_head(ds)), o)) {
      return (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.shl") &&
        al_is_pair(as) &&
        al_is_pair(al_tail(as)) &&
        al_equal(al_nth(int64_t{1}, as), al_list(al_sym("imm-i"), k)));
    } else {
      return xa_air_opt_sf_def_shl_k_p(insts, al_fx_add(i, int64_t{1}), n, o, k);
    }
  }
}

/// Matches `(= (d0 i64) (op a0 a1))` for shift factoring: returns `('bin x y k)` or `('imm-r x c2 k)` or `('imm-l c2 y k)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_sf_match_bit(auto d0, [[maybe_unused]] auto op, auto a0, auto a1, auto uses_m, auto shl_m, auto sar3_m, auto insts, int64_t i, int64_t n) {
  const auto t0 = xa_air_v_op_tag(a0);
  const auto t1 = xa_air_v_op_tag(a1);
  const auto v0 = al_if(al_eq(t0, al_sym("var")), [&]() { return xa_air_v_op_arg1(a0); }, [&]() { return nullptr; });
  const auto v1 = al_if(al_eq(t1, al_sym("var")), [&]() { return xa_air_v_op_arg1(a1); }, [&]() { return nullptr; });
  const auto s0 = al_if(al_is_null(v0), [&]() { return nullptr; }, [&]() { return al_get(shl_m, v0); });
  const auto s1 = al_if(al_is_null(v1), [&]() { return nullptr; }, [&]() { return al_get(shl_m, v1); });
  const auto ud = xa_air_opt_sf_uses(uses_m, d0);
  const auto sc = al_get(sar3_m, d0);
  const auto all_sar3 = ((ud >= int64_t{1}) && al_is_int(sc) && (sc == ud));
  if ((!al_is_null(s0)) && (!al_is_null(s1)) && (al_tail(s0) == al_tail(s1))) {
    const auto u0 = xa_air_opt_sf_uses(uses_m, v0);
    const auto u1 = xa_air_opt_sf_uses(uses_m, v1);
    if (((u0 <= int64_t{1}) && (u1 <= int64_t{1})) ||
      (((u0 <= int64_t{1}) || (u1 <= int64_t{1})) && (ud <= int64_t{1})) ||
      ((al_tail(s0) == int64_t{3}) && al_truthy(all_sar3))) {
      return al_list(al_sym("bin"), al_head(s0), al_head(s1), al_tail(s0));
    } else {
      return nullptr;
    }
  } else if ((!al_is_null(s0)) &&
    al_eq(t1, al_sym("imm-i")) &&
    (((al_tail(s0) == int64_t{3}) &&
        (al_truthy(all_sar3) || ((ud <= int64_t{1}) && al_has(sar3_m, d0)))) ||
      ((ud <= int64_t{1}) &&
        (xa_air_opt_sf_uses(uses_m, v0) <= int64_t{1}) &&
        xa_air_opt_sf_imm_pays_p(
          al_narrow<std::vector<AlVal>>(insts),
          al_fx_add(i, int64_t{1}),
          n,
          d0,
          al_tail(s0)
        )))) {
    const auto c = xa_air_v_op_arg1(a1);
    const auto k = al_tail(s0);
    if (al_truthy(xa_air_opt_kb_word_p(c)) && (al_mod(c, xa_air_opt_kb_pow2(k)) == int64_t{0})) {
      return al_list(al_sym("imm-r"), al_head(s0), xa_air_dp_sar_exact(c, k), k);
    } else {
      return nullptr;
    }
  } else if ((!al_is_null(s1)) &&
    al_eq(t0, al_sym("imm-i")) &&
    (((al_tail(s1) == int64_t{3}) &&
        (al_truthy(all_sar3) || ((ud <= int64_t{1}) && al_has(sar3_m, d0)))) ||
      ((ud <= int64_t{1}) &&
        (xa_air_opt_sf_uses(uses_m, v1) <= int64_t{1}) &&
        xa_air_opt_sf_imm_pays_p(
          al_narrow<std::vector<AlVal>>(insts),
          al_fx_add(i, int64_t{1}),
          n,
          d0,
          al_tail(s1)
        )))) {
    const auto c = xa_air_v_op_arg1(a0);
    const auto k = al_tail(s1);
    if (al_truthy(xa_air_opt_kb_word_p(c)) && (al_mod(c, xa_air_opt_kb_pow2(k)) == int64_t{0})) {
      return al_list(al_sym("imm-l"), xa_air_dp_sar_exact(c, k), al_head(s1), k);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when `l.sext`/`l.zext` extends a strictly sub-64-bit source (`i8`/`i16`/`i32`, plus `b1` for `l.zext`).
// local
[[nodiscard]] AlVal xa_air_opt_sf_narrow_ext_p(auto op, auto args, auto valtbl) {
  const auto s = [&]() -> AlVal {
    if (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type"))) {
      return al_nth(int64_t{1}, args);
    } else if (al_is_pair(args)) {
      return al_head(args);
    } else {
      return nullptr;
    }
  }();
  const auto sty = al_if(al_is_null(s), [&]() { return ""; }, [&]() { return al_str(xa_air_v_op_type(s, valtbl)); });
  if (al_equal(op, "l.sext")) {
    return (al_equal(sty, "i8") || al_equal(sty, "i16") || al_equal(sty, "i32"));
  } else if (al_equal(op, "l.zext")) {
    return (al_equal(sty, "b1") || al_equal(sty, "i8") || al_equal(sty, "i16") || al_equal(sty, "i32"));
  } else {
    return nullptr;
  }
}

/// True when `i64` word `w` (shifted by 3 for `l.fix.word`) satisfies `w >> 3 in [-2^58, 2^58 - 1]`.
// local
[[nodiscard]] AlVal xa_air_opt_sf_w60_p(auto w, auto blocks, auto valtbl) {
  const auto st = xa_air_opt_licm_site(w, valtbl, blocks);
  const auto ins = al_if(al_is_pair(st), [&]() { return al_nth(int64_t{1}, st); }, [&]() { return nullptr; });
  const auto op = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_inst_op(ins)); });
  const auto as = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
  if (al_equal(op, "l.and") &&
    al_is_pair(as) &&
    al_is_pair(al_tail(as)) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
    const auto m = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
    return al_and(
      xa_air_opt_kb_word_p(m),
      [&]() -> AlVal {
        return ((m >= int64_t{0}) && (m <= int64_t{2305843009213693951LL}));
      }
    );
  } else if (al_equal(op, "l.shl") &&
    al_is_pair(as) &&
    al_is_pair(al_tail(as)) &&
    al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{3})) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var"))) {
    const auto st3 = xa_air_opt_licm_site(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), valtbl, blocks);
    const auto i3 = al_if(al_is_pair(st3), [&]() { return al_nth(int64_t{1}, st3); }, [&]() { return nullptr; });
    const auto op3 = al_if(al_is_null(i3), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_inst_op(i3)); });
    const auto a3 = al_if(al_is_null(i3), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(i3); });
    return al_or(
      xa_air_opt_sf_narrow_ext_p(op3, a3, valtbl),
      [&]() -> AlVal {
        return al_or(
          al_equal(op3, "l.ctz"),
          [&]() -> AlVal {
            return al_or(
              al_equal(op3, "l.clz"),
              [&]() -> AlVal {
                return al_or(
                  al_equal(op3, "l.popcnt"),
                  [&]() -> AlVal {
                    return al_or(
                      al_and(
                        al_equal(op3, "l.and"),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_pair(a3),
                            [&]() -> AlVal {
                              return al_and(
                                al_is_pair(al_tail(a3)),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a3)), al_sym("imm-i")),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xa_air_opt_kb_word_p(xa_air_v_op_arg1(al_nth(int64_t{1}, a3))),
                                        [&]() -> AlVal {
                                          return ((xa_air_v_op_arg1(al_nth(int64_t{1}, a3)) >= int64_t{0}) &&
                                            (xa_air_v_op_arg1(al_nth(int64_t{1}, a3)) <= int64_t{288230376151711743LL}));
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
                        return al_and(
                          al_equal(op3, "l.sar"),
                          [&]() -> AlVal {
                            return al_and(
                              al_is_pair(a3),
                              [&]() -> AlVal {
                                return al_and(
                                  al_is_pair(al_tail(a3)),
                                  [&]() -> AlVal {
                                    return al_and(
                                      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a3)), al_sym("imm-i")),
                                      [&]() -> AlVal {
                                        return al_and(
                                          xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_nth(int64_t{1}, a3))),
                                          [&]() -> AlVal {
                                            return ((xa_air_v_op_arg1(al_nth(int64_t{1}, a3)) & int64_t{63}) >= int64_t{6});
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
        );
      }
    );
  } else {
    return nullptr;
  }
}

/// True when `val (fix)` var `q` is provably in `[-2^58, 2^58 - 1]` (via `(range)` fact or join of `l.fix.word(w60)` edges).
// local
[[nodiscard]] AlVal xa_air_opt_sf_vfix60_p(auto q, auto blocks, [[maybe_unused]] auto nb, auto valtbl, auto inst_tgts, auto inc_m) {
  const auto rg = xa_air_opt_kb_param_rng(xa_air_v_val_facts(q, valtbl));
  if (al_is_pair(rg) &&
    (al_head(rg) >= int64_t{-288230376151711744LL}) &&
    (al_tail(rg) <= int64_t{288230376151711743LL})) {
    return true;
  } else {
    const auto st = xa_air_opt_licm_site(q, valtbl, blocks);
    if (al_is_null(st)) {
      return nullptr;
    } else if (!(al_is_null(al_nth(int64_t{1}, st)))) {
      const auto ins = al_nth(int64_t{1}, st);
      const auto as = xa_air_inst_args(ins);
      return al_and(
        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.fix.word"),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(as),
            [&]() -> AlVal {
              return al_and(
                al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")),
                [&]() -> AlVal {
                  return xa_air_opt_sf_w60_p(xa_air_v_op_arg1(al_head(as)), blocks, valtbl);
                }
              );
            }
          );
        }
      );
    } else if (al_nth(int64_t{0}, st) > int64_t{0}) {
      const auto blk = al_vec_ref(blocks, al_nth(int64_t{0}, st));
      const auto bn = al_str(xa_air_blk_name(blk));
      const auto bad = al_or(
        xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"),
        [&]() -> AlVal {
          return al_has(inst_tgts, bn);
        }
      );
      const auto pos = al_if(al_truthy(bad), [&]() { return int64_t{-1}; }, [&]() { return xa_air_opt_sf_param_pos(xa_air_blk_params(blk), q, int64_t{0}); });
      const auto eds = al_if((pos >= int64_t{0}), [&]() { return xa_air_sroa_inc_pos(al_get(inc_m, bn), pos, nullptr); }, [&]() { return nullptr; });
      return al_and(
        al_is_pair(eds),
        [&]() -> AlVal {
          return xa_air_opt_sf_vfix60_eds_ok(eds, q, blocks, valtbl);
        }
      );
    } else {
      return nullptr;
    }
  }
}

/// Returns the 0-based parameter slot index of `q` in `ps`, or -1 when absent.
[[nodiscard]] AlVal xa_air_opt_sf_param_pos(auto ps, auto q, int64_t j) {
  if (al_is_null(ps)) {
    return int64_t{-1};
  } else if (al_equal(xa_air_v_param_name(al_head(ps)), q)) {
    return j;
  } else {
    return xa_air_opt_sf_param_pos(al_tail(ps), q, al_fx_add(j, int64_t{1}));
  }
}

/// Verifies every non-self incoming edge of a `val (fix)` join param satisfies the `[-2^58, 2^58-1]` bound.
// local
[[nodiscard]] AlVal xa_air_opt_sf_vfix60_eds_ok(auto eds, auto q, auto blocks, auto valtbl) {
  if (al_is_null(eds)) {
    return true;
  } else {
    const auto a = al_tail(al_head(eds));
    const auto av = al_if(al_eq(xa_air_v_op_tag(a), al_sym("var")), [&]() { return xa_air_v_op_arg1(a); }, [&]() { return nullptr; });
    if (al_is_null(av)) {
      return nullptr;
    } else if (al_equal(av, q)) {
      return xa_air_opt_sf_vfix60_eds_ok(al_tail(eds), q, blocks, valtbl);
    } else {
      const auto rg = xa_air_opt_kb_param_rng(xa_air_v_val_facts(av, valtbl));
      const auto ok = al_or(
        (al_is_pair(rg) &&
          (al_head(rg) >= int64_t{-288230376151711744LL}) &&
          (al_tail(rg) <= int64_t{288230376151711743LL})),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto st = xa_air_opt_licm_site(av, valtbl, blocks);
            const auto ins = al_if(al_is_pair(st), [&]() { return al_nth(int64_t{1}, st); }, [&]() { return nullptr; });
            const auto as = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
            return al_and(
              (!al_is_null(ins)),
              [&]() -> AlVal {
                return al_and(
                  al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.fix.word"),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_pair(as),
                      [&]() -> AlVal {
                        return al_and(
                          al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")),
                          [&]() -> AlVal {
                            return xa_air_opt_sf_w60_p(xa_air_v_op_arg1(al_head(as)), blocks, valtbl);
                          }
                        );
                      }
                    );
                  }
                );
              }
            );
          }();
        }
      );
      return al_and(
        ok,
        [&]() -> AlVal {
          return xa_air_opt_sf_vfix60_eds_ok(al_tail(eds), q, blocks, valtbl);
        }
      );
    }
  }
}

/// Check whether every incoming edge arg to `(bn, pos)` (ignoring self-id `pn`) is `fit61` (`mode=0`) or `fit60` (`mode=1`).
// local
[[nodiscard]] AlVal xa_air_opt_sf_bp_fit_p(auto eds, auto pn, std::vector<AlVal> blocks, int64_t nb, auto valtbl, auto inst_tgts, auto inc_m, int64_t mode) {
  return al_and(
    al_is_pair(eds),
    [&]() -> AlVal {
      return xa_air_opt_sf_bp_eds_ok(eds, pn, blocks, nb, valtbl, inst_tgts, inc_m, mode);
    }
  );
}

/// Verifies every non-self incoming edge of an `i64` block param satisfies `fit61` (`mode=0`) or `fit60` (`mode=1`).
// local
[[nodiscard]] AlVal xa_air_opt_sf_bp_eds_ok(auto eds, auto pn, auto blocks, int64_t nb, auto valtbl, auto inst_tgts, auto inc_m, int64_t mode) {
  if (al_is_null(eds)) {
    return true;
  } else {
    const auto a = al_tail(al_head(eds));
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("var")) && al_equal(xa_air_v_op_arg1(a), pn)) {
      return xa_air_opt_sf_bp_eds_ok(al_tail(eds), pn, blocks, nb, valtbl, inst_tgts, inc_m, mode);
    } else if (al_eq(tg, al_sym("imm-i"))) {
      const auto k = xa_air_v_op_arg1(a);
      return al_and(
        xa_air_opt_kb_word_p(k),
        [&]() -> AlVal {
          return al_and(
            ((mode == int64_t{0}) ? ((k >= int64_t{-1152921504606846976LL}) && (k <= int64_t{1152921504606846975LL})) : ((k >= int64_t{-288230376151711744LL}) && (k <= int64_t{288230376151711743LL}))),
            [&]() -> AlVal {
              return xa_air_opt_sf_bp_eds_ok(al_tail(eds), pn, blocks, nb, valtbl, inst_tgts, inc_m, mode);
            }
          );
        }
      );
    } else if (al_eq(tg, al_sym("var"))) {
      const auto st = xa_air_opt_licm_site(xa_air_v_op_arg1(a), valtbl, blocks);
      const auto ins = al_if(al_is_pair(st), [&]() { return al_nth(int64_t{1}, st); }, [&]() { return nullptr; });
      const auto op = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_inst_op(ins)); });
      const auto as = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
      const auto ok = [&]() -> AlVal {
        if (al_equal(op, "l.sar") &&
          al_is_pair(as) &&
          al_is_pair(al_tail(as)) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
          const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
          return al_and(
            xa_air_l_fixnum_fits(k),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                if (mode == int64_t{0}) {
                  return ((k & int64_t{63}) >= int64_t{3});
                } else {
                  return al_or(
                    ((k & int64_t{63}) >= int64_t{6}),
                    [&]() -> AlVal {
                      return al_and(
                        ((k & int64_t{63}) >= int64_t{3}),
                        [&]() -> AlVal {
                          return al_and(
                            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")),
                            [&]() -> AlVal {
                              return [&]() -> AlVal {
                                const auto wn = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
                                const auto st2 = xa_air_opt_licm_site(wn, valtbl, blocks);
                                const auto i2 = al_if(al_is_pair(st2), [&]() { return al_nth(int64_t{1}, st2); }, [&]() { return nullptr; });
                                const auto op2 = al_if(al_is_null(i2), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_inst_op(i2)); });
                                const auto a2 = al_if(al_is_null(i2), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(i2); });
                                return al_or(
                                  xa_air_opt_sf_w60_p(wn, blocks, valtbl),
                                  [&]() -> AlVal {
                                    return al_and(
                                      al_equal(op2, "l.val.bits"),
                                      [&]() -> AlVal {
                                        return al_and(
                                          al_is_pair(a2),
                                          [&]() -> AlVal {
                                            return al_and(
                                              al_eq(xa_air_v_op_tag(al_head(a2)), al_sym("var")),
                                              [&]() -> AlVal {
                                                return xa_air_opt_sf_vfix60_p(
                                                  xa_air_v_op_arg1(al_head(a2)),
                                                  blocks,
                                                  nb,
                                                  valtbl,
                                                  inst_tgts,
                                                  inc_m
                                                );
                                              }
                                            );
                                          }
                                        );
                                      }
                                    );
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
              }();
            }
          );
        } else if (al_truthy(xa_air_opt_sf_narrow_ext_p(op, as, valtbl))) {
          return true;
        } else if (al_equal(op, "l.and") &&
          al_is_pair(as) &&
          al_is_pair(al_tail(as)) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
          const auto m = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
          return al_and(
            xa_air_opt_kb_word_p(m),
            [&]() -> AlVal {
              return ((m >= int64_t{0}) &&
                (m <= ((mode == int64_t{0}) ? int64_t{1152921504606846975LL} : int64_t{288230376151711743LL})));
            }
          );
        } else {
          return nullptr;
        }
      }();
      return al_and(
        ok,
        [&]() -> AlVal {
          return xa_air_opt_sf_bp_eds_ok(al_tail(eds), pn, blocks, nb, valtbl, inst_tgts, inc_m, mode);
        }
      );
    } else {
      return nullptr;
    }
  }
}

/// Seed `fit61-m` and `fit60-m` for `i64` block params of block `blk`.
// local
[[nodiscard]] AlVal xa_air_opt_sf_seed_bps(auto bn, auto bps, int64_t j, auto blocks, auto nb, auto valtbl, auto inst_tgts, auto inc_m, auto f61, auto f60) {
  if (al_is_null(bps)) {
    return al_cons(f61, f60);
  } else {
    const auto p = al_head(bps);
    const auto pn = xa_air_v_param_name(p);
    const auto pty = al_str(xa_air_v_param_type(p));
    const auto eds = al_if(al_equal(pty, "i64"), [&]() { return xa_air_sroa_inc_pos(al_get(inc_m, bn), j, nullptr); }, [&]() { return nullptr; });
    const auto ok61 = al_and(
      al_equal(pty, "i64"),
      [&]() -> AlVal {
        return xa_air_opt_sf_bp_fit_p(
          eds,
          pn,
          al_narrow<std::vector<AlVal>>(blocks),
          al_narrow<int64_t>(nb),
          valtbl,
          inst_tgts,
          inc_m,
          int64_t{0}
        );
      }
    );
    const auto ok60 = al_and(
      ok61,
      [&]() -> AlVal {
        return xa_air_opt_sf_bp_fit_p(
          eds,
          pn,
          al_narrow<std::vector<AlVal>>(blocks),
          al_narrow<int64_t>(nb),
          valtbl,
          inst_tgts,
          inc_m,
          int64_t{1}
        );
      }
    );
    return xa_air_opt_sf_seed_bps(
      bn,
      al_tail(bps),
      al_fx_add(j, int64_t{1}),
      blocks,
      nb,
      valtbl,
      inst_tgts,
      inc_m,
      al_if(al_truthy(ok61), [&]() { return al_put(f61, pn, true); }, [&]() { return f61; }),
      al_if(al_truthy(ok60), [&]() { return al_put(f60, pn, true); }, [&]() { return f60; })
    );
  }
}

/// Factors `(l.shl _ k)` through `l.or`/`l.and`/`l.xor`/`l.add`/`l.sub`, cancels `(l.sar (l.shl fit61 3) 3)`, and untags `shl3` cmps.
// local
[[nodiscard]] AlVal xa_air_opt_sf_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto uses_m, auto sar3_m, auto shl_m, auto fit61_m, auto fit60_m, auto lt_m, auto ge0_m, auto cm_m, auto len_m, auto ak_m, auto subst, int64_t tid, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }),
      subst,
      tid,
      chg,
      shl_m,
      fit61_m,
      fit60_m,
      lt_m,
      ge0_m,
      cm_m,
      len_m,
      ak_m
    );
  } else {
    const auto orig = al_vec_ref(insts, i);
    const auto ins = al_if((al_len(subst) == int64_t{0}), [&]() { return orig; }, [&]() { return xa_air_opt_subst_inst(orig, subst); });
    const auto schg = al_or(chg, [&]() -> AlVal { return (!(al_eq(orig, ins))); });
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto dsts = xa_air_inst_dsts(ins);
    const auto args = xa_air_inst_args(ins);
    const auto attrs = xa_air_inst_attrs(ins);
    const auto facts = xa_air_inst_facts(ins);
    const auto one = (al_is_pair(dsts) && al_is_null(al_tail(dsts)));
    const auto d0 = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    const auto dty = al_if(al_truthy(one), [&]() { return al_str(xa_air_v_param_type(al_head(dsts))); }, [&]() { return ""; });
    const auto shl0 = shl_m;
    const auto fp = al_if((al_truthy(one) && al_equal(dty, "i64")), [&]() { return xa_air_opt_sf_track_fit61(d0, op, args, valtbl, fit61_m, fit60_m, lt_m, ge0_m); }, [&]() { return al_cons(fit61_m, fit60_m); });
    const auto fit1 = al_head(fp);
    const auto fit01 = al_tail(fp);
    const auto len1 = [&]() -> AlVal {
      if (al_truthy(one) &&
        al_equal(dty, "i64") &&
        al_equal(op, "l.load") &&
        al_truthy(xa_air_opt_licm_vec_len_args_p(args, valtbl))) {
        return al_put(len_m, d0, true);
      } else {
        return len_m;
      }
    }();
    const auto ak1 = [&]() -> AlVal {
      if (al_truthy(one) &&
        al_equal(dty, "i64") &&
        al_equal(op, "l.add") &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
        al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(al_nth(int64_t{1}, args)))) &&
        (xa_air_v_op_arg1(al_nth(int64_t{1}, args)) >= int64_t{1}) &&
        (xa_air_v_op_arg1(al_nth(int64_t{1}, args)) <= int64_t{64})) {
        return al_put(ak_m, d0, al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, args)), xa_air_v_op_arg1(al_nth(int64_t{1}, args))));
      } else {
        return ak_m;
      }
    }();
    const auto kacc = [&]() -> AlVal {
      if (al_truthy(chg)) {
        return al_cons(ins, acc);
      } else if (al_truthy(schg)) {
        return al_cons(ins, xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr));
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(one) &&
      al_equal(dty, "i64") &&
      al_is_null(attrs) &&
      al_is_null(facts) &&
      al_equal(op, "l.shl") &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
      al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl)), "i64") &&
      al_truthy([&]() -> AlVal {
        const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
        return (al_is_int(k) && (!al_is_f64(k)) && (k >= int64_t{1}) && (k <= int64_t{62}));
      }())) {
      return xa_air_opt_sf_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        uses_m,
        sar3_m,
        al_put(shl0, d0, al_cons(al_nth(int64_t{0}, args), xa_air_v_op_arg1(al_nth(int64_t{1}, args)))),
        fit1,
        fit01,
        lt_m,
        ge0_m,
        cm_m,
        len1,
        ak1,
        subst,
        tid,
        kacc,
        schg
      );
    } else if (al_truthy(one) &&
      al_equal(dty, "i64") &&
      al_is_null(attrs) &&
      al_is_null(facts) &&
      (al_len(shl0) > int64_t{0}) &&
      xa_air_opt_sf_op_p(op) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      const auto m = xa_air_opt_sf_match_bit(
        d0,
        op,
        al_nth(int64_t{0}, args),
        al_nth(int64_t{1}, args),
        uses_m,
        shl0,
        sar3_m,
        insts,
        i,
        n
      );
      if (al_is_null(m)) {
        return xa_air_opt_sf_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          uses_m,
          sar3_m,
          shl0,
          fit1,
          fit01,
          lt_m,
          ge0_m,
          cm_m,
          len1,
          ak1,
          subst,
          tid,
          kacc,
          schg
        );
      } else {
        const auto fr = xa_air_opt_fresh_var("_sf_", tid, valtbl);
        const auto tv = al_head(fr);
        const auto mk = al_head(m);
        const auto x_op = al_if(al_eq(mk, al_sym("imm-l")), [&]() { return al_list(al_sym("imm-i"), al_nth(int64_t{1}, m)); }, [&]() { return al_nth(int64_t{1}, m); });
        const auto y_op = al_if(al_eq(mk, al_sym("imm-r")), [&]() { return al_list(al_sym("imm-i"), al_nth(int64_t{2}, m)); }, [&]() { return al_nth(int64_t{2}, m); });
        const auto k = al_nth(int64_t{3}, m);
        const auto fp2 = xa_air_opt_sf_track_fit61(tv, op, al_list(x_op, y_op), valtbl, fit1, fit01, lt_m, ge0_m);
        const auto need_f61 = ((k == int64_t{3}) && (al_equal(op, "l.add") || al_equal(op, "l.sub")));
        if (al_truthy(need_f61) && (!(al_has(al_head(fp2), tv)))) {
          return xa_air_opt_sf_insts(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            valtbl,
            uses_m,
            sar3_m,
            shl0,
            fit1,
            fit01,
            lt_m,
            ge0_m,
            cm_m,
            len1,
            ak1,
            subst,
            tid,
            kacc,
            schg
          );
        } else {
          const auto src = xa_air_inst_src(ins);
          const auto i1 = xa_air_mk_inst(
            al_list(al_list(tv, "i64")),
            op,
            al_list(x_op, y_op),
            nullptr,
            src,
            nullptr
          );
          const auto i2 = xa_air_mk_inst(
            dsts,
            "l.shl",
            al_list(al_list(al_sym("var"), tv), al_list(al_sym("imm-i"), k)),
            nullptr,
            src,
            nullptr
          );
          const auto ak2 = [&]() -> AlVal {
            if (al_equal(op, "l.add") &&
              al_eq(xa_air_v_op_tag(x_op), al_sym("var")) &&
              al_eq(xa_air_v_op_tag(y_op), al_sym("imm-i")) &&
              (xa_air_v_op_arg1(y_op) >= int64_t{1}) &&
              (xa_air_v_op_arg1(y_op) <= int64_t{64})) {
              return al_put(ak1, tv, al_cons(xa_air_v_op_arg1(x_op), xa_air_v_op_arg1(y_op)));
            } else {
              return ak1;
            }
          }();
          const auto acc0 = al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); });
          return xa_air_opt_sf_insts(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            valtbl,
            uses_m,
            sar3_m,
            al_put(shl0, d0, al_cons(al_list(al_sym("var"), tv), k)),
            al_head(fp2),
            al_tail(fp2),
            lt_m,
            ge0_m,
            cm_m,
            len1,
            ak2,
            subst,
            al_tail(fr),
            al_cons(i2, al_cons(i1, acc0)),
            true
          );
        }
      }
    } else if (al_truthy(one) &&
      al_equal(dty, "i64") &&
      al_is_null(attrs) &&
      al_is_null(facts) &&
      (al_len(shl0) > int64_t{0}) &&
      al_equal(op, "l.sar") &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
      al_equal(al_nth(int64_t{1}, args), sexp(al_sym("imm-i"), int64_t{3}))) {
      const auto s0 = al_get(shl0, xa_air_v_op_arg1(al_nth(int64_t{0}, args)));
      if ((!al_is_null(s0)) &&
        (al_tail(s0) == int64_t{3}) &&
        al_truthy(xa_air_opt_l_op_fit61_p(al_head(s0), fit1, valtbl))) {
        return xa_air_opt_sf_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          uses_m,
          sar3_m,
          shl0,
          fit1,
          fit01,
          lt_m,
          ge0_m,
          cm_m,
          len1,
          ak1,
          al_put(subst, d0, al_head(s0)),
          tid,
          al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); }),
          true
        );
      } else {
        return xa_air_opt_sf_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          uses_m,
          sar3_m,
          shl0,
          fit1,
          fit01,
          lt_m,
          ge0_m,
          cm_m,
          len1,
          ak1,
          subst,
          tid,
          kacc,
          schg
        );
      }
    } else if (al_truthy(one) &&
      al_equal(dty, "b1") &&
      al_truthy(xa_air_opt_l_sr_cmp_attrs_ok_p(attrs)) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      (al_equal(op, "l.eq") ||
        al_equal(op, "l.ne") ||
        al_equal(op, "l.lt") ||
        al_equal(op, "l.le") ||
        al_equal(op, "l.gt") ||
        al_equal(op, "l.ge") ||
        al_equal(op, "l.ult"))) {
      const auto a0 = al_nth(int64_t{0}, args);
      const auto a1 = al_nth(int64_t{1}, args);
      const auto s0 = al_if(((!(al_equal(op, "l.ult"))) && al_eq(xa_air_v_op_tag(a0), al_sym("var"))), [&]() { return al_get(shl0, xa_air_v_op_arg1(a0)); }, [&]() { return nullptr; });
      const auto s1 = al_if(((!(al_equal(op, "l.ult"))) && al_eq(xa_air_v_op_tag(a1), al_sym("var"))), [&]() { return al_get(shl0, xa_air_v_op_arg1(a1)); }, [&]() { return nullptr; });
      const auto ok0 = al_and(
        (!al_is_null(s0)),
        [&]() -> AlVal {
          return al_and(
            (al_tail(s0) == int64_t{3}),
            [&]() -> AlVal {
              return xa_air_opt_l_op_fit61_p(al_head(s0), fit1, valtbl);
            }
          );
        }
      );
      const auto ok1 = al_and(
        (!al_is_null(s1)),
        [&]() -> AlVal {
          return al_and(
            (al_tail(s1) == int64_t{3}),
            [&]() -> AlVal {
              return xa_air_opt_l_op_fit61_p(al_head(s1), fit1, valtbl);
            }
          );
        }
      );
      const auto nargs = [&]() -> AlVal {
        if (al_truthy(ok0) && al_truthy(ok1)) {
          return al_list(al_head(s0), al_head(s1));
        } else if (al_truthy(ok0) &&
          al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
          al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(a1))) &&
          (al_mod(xa_air_v_op_arg1(a1), int64_t{8}) == int64_t{0})) {
          return al_list(
            al_head(s0),
            al_list(al_sym("imm-i"), xa_air_dp_sar_exact(xa_air_v_op_arg1(a1), int64_t{3}))
          );
        } else if (al_truthy(ok1) &&
          al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
          al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(a0))) &&
          (al_mod(xa_air_v_op_arg1(a0), int64_t{8}) == int64_t{0})) {
          return al_list(
            al_list(al_sym("imm-i"), xa_air_dp_sar_exact(xa_air_v_op_arg1(a0), int64_t{3})),
            al_head(s1)
          );
        } else {
          return nullptr;
        }
      }();
      const auto cm1 = al_put(cm_m, d0, al_list(
        op,
        al_if(al_is_null(nargs), [&]() { return a0; }, [&]() { return al_nth(int64_t{0}, nargs); }),
        al_if(al_is_null(nargs), [&]() { return a1; }, [&]() { return al_nth(int64_t{1}, nargs); })
      ));
      if (!al_is_null(nargs)) {
        const auto nins = xa_air_mk_inst(dsts, op, nargs, facts, xa_air_inst_src(ins), nullptr);
        return xa_air_opt_sf_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          uses_m,
          sar3_m,
          shl0,
          fit1,
          fit01,
          lt_m,
          ge0_m,
          cm1,
          len1,
          ak1,
          subst,
          tid,
          al_cons(nins, al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); })),
          true
        );
      } else {
        return xa_air_opt_sf_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          uses_m,
          sar3_m,
          shl0,
          fit1,
          fit01,
          lt_m,
          ge0_m,
          cm1,
          len1,
          ak1,
          subst,
          tid,
          kacc,
          schg
        );
      }
    } else {
      return xa_air_opt_sf_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        uses_m,
        sar3_m,
        shl0,
        fit1,
        fit01,
        lt_m,
        ge0_m,
        cm_m,
        len1,
        ak1,
        subst,
        tid,
        kacc,
        schg
      );
    }
  }
}

/// Derive `(lt-m . ge0-m)` refinements along single-pred edge `from -> tgt` of `br c T F`.
// local
[[nodiscard]] AlVal xa_air_opt_sf_edge_lt(auto ci, auto pol, auto lt_m, auto ge0_m, auto f61, auto len_m, auto ak_m) {
  if (!al_is_pair(ci)) {
    return al_cons(lt_m, ge0_m);
  } else {
    const auto op0 = al_nth(int64_t{0}, ci);
    const auto op = al_if(al_truthy(pol), [&]() { return op0; }, [&]() { return xa_air_opt_l_dp_neg_cmp(op0); });
    const auto a = al_nth(int64_t{1}, ci);
    const auto b = al_nth(int64_t{2}, ci);
    const auto av = al_if(al_eq(xa_air_v_op_tag(a), al_sym("var")), [&]() { return xa_air_v_op_arg1(a); }, [&]() { return nullptr; });
    const auto bv = al_if(al_eq(xa_air_v_op_tag(b), al_sym("var")), [&]() { return xa_air_v_op_arg1(b); }, [&]() { return nullptr; });
    if (al_equal(op, "l.lt") &&
      (!al_is_null(av)) &&
      (!al_is_null(bv)) &&
      al_has(f61, av) &&
      al_has(f61, bv)) {
      const auto lt1 = al_if((al_has(lt_m, av) && (al_get(lt_m, av) >= int64_t{1})), [&]() { return lt_m; }, [&]() { return al_put(lt_m, av, int64_t{1}); });
      const auto g1 = al_if(al_has(ge0_m, av), [&]() { return al_put(ge0_m, bv, true); }, [&]() { return ge0_m; });
      return al_cons(lt1, g1);
    } else if (al_equal(op, "l.gt") &&
      (!al_is_null(av)) &&
      (!al_is_null(bv)) &&
      al_has(f61, av) &&
      al_has(f61, bv)) {
      const auto lt1 = al_if((al_has(lt_m, bv) && (al_get(lt_m, bv) >= int64_t{1})), [&]() { return lt_m; }, [&]() { return al_put(lt_m, bv, int64_t{1}); });
      const auto g1 = al_if(al_has(ge0_m, bv), [&]() { return al_put(ge0_m, av, true); }, [&]() { return ge0_m; });
      return al_cons(lt1, g1);
    } else if (al_equal(op, "l.ult") && (!al_is_null(av)) && (!al_is_null(bv)) && al_has(len_m, bv)) {
      const auto lt1 = al_if((al_has(lt_m, av) && (al_get(lt_m, av) >= int64_t{1})), [&]() { return lt_m; }, [&]() { return al_put(lt_m, av, int64_t{1}); });
      const auto g1 = al_put(ge0_m, av, true);
      const auto ak = al_get(ak_m, av);
      if (al_is_pair(ak) && al_has(f61, al_head(ak))) {
        const auto mx = al_fx_add(al_tail(ak), int64_t{1});
        return al_cons(al_if((al_has(lt1, al_head(ak)) && (al_get(lt1, al_head(ak)) >= mx)), [&]() { return lt1; }, [&]() { return al_put(lt1, al_head(ak), mx); }), g1);
      } else {
        return al_cons(lt1, g1);
      }
    } else {
      return al_cons(lt_m, ge0_m);
    }
  }
}

/// Dominator-tree RPO walk applying cross-block shift factoring and collecting edits + deferred substitutions.
// local
[[nodiscard]] AlVal xa_air_opt_sf_rpo(auto rpo, std::vector<AlVal> blocks, auto blkidx, auto idom, auto pred_cnt, auto valtbl, auto uses_m, auto sar3_m, auto f60_seed, auto nomv, auto inst_tgts, auto inc_m, auto st_em, auto edge_m, auto subst, int64_t tid, auto edits) {
  if (al_is_null(rpo)) {
    return al_list(edits, subst);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto nb = al_len(blocks);
    const auto bn = al_str(xa_air_blk_name(blk));
    const auto hnd = al_or(
      xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"),
      [&]() -> AlVal {
        return al_has(inst_tgts, bn);
      }
    );
    const auto d = al_if(((b > int64_t{0}) && (!al_truthy(hnd))), [&]() { return al_get(idom, b); }, [&]() { return nullptr; });
    const auto inh = [&]() -> AlVal {
      if (al_truthy(hnd)) {
        return nullptr;
      } else if (al_has(edge_m, b)) {
        return al_get(edge_m, b);
      } else if (!al_is_null(d)) {
        return al_get(st_em, d);
      } else {
        return nullptr;
      }
    }();
    const auto shl_ok = al_or(nomv, [&]() -> AlVal { return al_equal(al_get(pred_cnt, b), int64_t{1}); });
    const auto shl0 = al_if((al_truthy(shl_ok) && al_is_pair(inh)), [&]() { return al_nth(int64_t{0}, inh); }, [&]() { return AlMap{}; });
    const auto f61a = al_if(al_is_pair(inh), [&]() { return al_nth(int64_t{1}, inh); }, [&]() { return f60_seed; });
    const auto f60a = al_if(al_is_pair(inh), [&]() { return al_nth(int64_t{2}, inh); }, [&]() { return f60_seed; });
    const auto lt0 = al_if(al_is_pair(inh), [&]() { return al_nth(int64_t{3}, inh); }, [&]() { return AlMap{}; });
    const auto ge0 = al_if(al_is_pair(inh), [&]() { return al_nth(int64_t{4}, inh); }, [&]() { return AlMap{}; });
    const auto len0 = al_if(al_is_pair(inh), [&]() { return al_nth(int64_t{5}, inh); }, [&]() { return AlMap{}; });
    const auto ak0 = al_if(al_is_pair(inh), [&]() { return al_nth(int64_t{6}, inh); }, [&]() { return AlMap{}; });
    const auto bf = [&]() -> AlVal {
      if ((b > int64_t{0}) && (!al_truthy(hnd)) && al_is_pair(xa_air_blk_params(blk))) {
        return xa_air_opt_sf_seed_bps(
          bn,
          xa_air_blk_params(blk),
          int64_t{0},
          blocks,
          nb,
          valtbl,
          inst_tgts,
          inc_m,
          f61a,
          f60a
        );
      } else {
        return al_cons(f61a, f60a);
      }
    }();
    const auto r = xa_air_opt_sf_insts(
      iv,
      int64_t{0},
      al_len(iv),
      valtbl,
      uses_m,
      sar3_m,
      shl0,
      al_head(bf),
      al_tail(bf),
      lt0,
      ge0,
      AlMap{},
      len0,
      ak0,
      subst,
      tid,
      nullptr,
      nullptr
    );
    const auto nsubst = al_nth(int64_t{1}, r);
    const auto tm0 = xa_air_blk_term(blk);
    const auto ntm = al_if((al_len(nsubst) == int64_t{0}), [&]() { return tm0; }, [&]() { return xa_air_opt_subst_term(tm0, nsubst); });
    const auto bchg = al_or(al_nth(int64_t{3}, r), [&]() -> AlVal { return (!(al_eq(ntm, tm0))); });
    const auto ned = [&]() -> AlVal {
      if (al_truthy(bchg)) {
        return al_put(edits, b, xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_nth(int64_t{0}, r),
          ntm,
          xa_air_blk_attrs(blk)
        ));
      } else {
        return edits;
      }
    }();
    const auto ex = al_list(
      al_nth(int64_t{4}, r),
      al_nth(int64_t{5}, r),
      al_nth(int64_t{6}, r),
      al_nth(int64_t{7}, r),
      al_nth(int64_t{8}, r),
      al_nth(int64_t{10}, r),
      al_nth(int64_t{11}, r)
    );
    const auto em1 = [&]() -> AlVal {
      if ((!al_is_null(ntm)) &&
        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(ntm)), "br") &&
        al_is_pair(xa_air_term_args(ntm)) &&
        al_is_pair(al_tail(xa_air_term_args(ntm))) &&
        al_is_pair(al_tail(al_tail(xa_air_term_args(ntm)))) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_term_args(ntm))), al_sym("var"))) {
        const auto tas = xa_air_term_args(ntm);
        const auto ci = al_get(al_nth(int64_t{9}, r), xa_air_v_op_arg1(al_nth(int64_t{0}, tas)));
        const auto tbn = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")), [&]() { return al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))); }, [&]() { return nullptr; });
        const auto fbn = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")), [&]() { return al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))); }, [&]() { return nullptr; });
        const auto tbi = al_if(al_is_null(tbn), [&]() { return nullptr; }, [&]() { return al_get(blkidx, tbn); });
        const auto fbi = al_if(al_is_null(fbn), [&]() { return nullptr; }, [&]() { return al_get(blkidx, fbn); });
        const auto pt = xa_air_opt_sf_edge_lt(
          ci,
          true,
          al_nth(int64_t{7}, r),
          al_nth(int64_t{8}, r),
          al_nth(int64_t{5}, r),
          al_nth(int64_t{10}, r),
          al_nth(int64_t{11}, r)
        );
        const auto pf = xa_air_opt_sf_edge_lt(
          ci,
          nullptr,
          al_nth(int64_t{7}, r),
          al_nth(int64_t{8}, r),
          al_nth(int64_t{5}, r),
          al_nth(int64_t{10}, r),
          al_nth(int64_t{11}, r)
        );
        const auto t_neg_ok = al_and(
          (!al_is_null(tbi)),
          [&]() -> AlVal {
            return al_and(
              (!al_is_null(fbi)),
              [&]() -> AlVal {
                return al_and(
                  al_equal(al_get(pred_cnt, tbi), int64_t{2}),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(al_get(pred_cnt, fbi), int64_t{1}),
                      [&]() -> AlVal {
                        return al_and(
                          al_is_pair(ci),
                          [&]() -> AlVal {
                            return al_and(
                              al_equal(al_nth(int64_t{0}, ci), "l.ult"),
                              [&]() -> AlVal {
                                return al_and(
                                  al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ci)), al_sym("var")),
                                  [&]() -> AlVal {
                                    return al_and(
                                      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, ci)), al_sym("var")),
                                      [&]() -> AlVal {
                                        return xa_air_ni_neg_step_p(
                                          al_vec_ref(blocks, fbi),
                                          xa_air_v_op_arg1(al_nth(int64_t{1}, ci)),
                                          xa_air_v_op_arg1(al_nth(int64_t{2}, ci)),
                                          tbn,
                                          valtbl,
                                          blocks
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
        );
        const auto e1 = [&]() -> AlVal {
          if ((!al_is_null(tbi)) && al_equal(al_get(pred_cnt, tbi), int64_t{1})) {
            return al_put(edge_m, tbi, al_list(
              al_nth(int64_t{4}, r),
              al_nth(int64_t{5}, r),
              al_nth(int64_t{6}, r),
              al_head(pt),
              al_tail(pt),
              al_nth(int64_t{10}, r),
              al_nth(int64_t{11}, r)
            ));
          } else if (al_truthy(t_neg_ok)) {
            return al_put(edge_m, tbi, al_list(
              al_nth(int64_t{4}, r),
              al_nth(int64_t{5}, r),
              al_nth(int64_t{6}, r),
              al_head(pt),
              al_nth(int64_t{8}, r),
              al_nth(int64_t{10}, r),
              al_nth(int64_t{11}, r)
            ));
          } else {
            return edge_m;
          }
        }();
        if ((!al_is_null(fbi)) && al_equal(al_get(pred_cnt, fbi), int64_t{1})) {
          return al_put(e1, fbi, al_list(
            al_nth(int64_t{4}, r),
            al_nth(int64_t{5}, r),
            al_nth(int64_t{6}, r),
            al_head(pf),
            al_tail(pf),
            al_nth(int64_t{10}, r),
            al_nth(int64_t{11}, r)
          ));
        } else {
          return e1;
        }
      } else {
        return edge_m;
      }
    }();
    return xa_air_opt_sf_rpo(
      al_tail(rpo),
      blocks,
      blkidx,
      idom,
      pred_cnt,
      valtbl,
      uses_m,
      sar3_m,
      f60_seed,
      nomv,
      inst_tgts,
      inc_m,
      al_put(st_em, b, ex),
      em1,
      nsubst,
      al_nth(int64_t{2}, r),
      ned
    );
  }
}

/// Core cross-block shift-factoring pass with explicit `f60-seed` map (proven `[-2^58, 2^58 - 1]` unboxed params).
[[nodiscard]] AlVal xa_air_opt_l_shl_factor_core_ex(auto fn, auto f60_seed) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  if ((nb == int64_t{0}) ||
    (!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    (!(xa_air_opt_sf_has_cand_p(blocks, int64_t{0}, nb)))) {
    return fn;
  } else {
    const auto valtbl = xa_air_fn_valtbl(fn);
    const auto blkidx = xa_air_fn_blkidx(fn);
    const auto nomv = xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "sv-nomv");
    const auto pri = al_if((nb <= int64_t{1}), [&]() { return al_list(AlMap{}, al_list(int64_t{0}), al_put(AlMap{}, int64_t{0}, int64_t{0})); }, [&]() { return xa_air_opt_blks_pri(blocks, blkidx); });
    const auto rpo = al_nth(int64_t{1}, pri);
    const auto idom = al_nth(int64_t{2}, pri);
    const auto pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, int64_t{0}, nb, blkidx, {});
    const auto uses_m = xa_air_opt_count_uses_blks(blocks, int64_t{0}, nb, AlMap{});
    const auto sar3_m = xa_air_opt_sf_sar3_uses(al_reverse(rpo), blocks, AlMap{});
    const auto it = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
    const auto inc_m = xa_air_sroa_inc_src(blocks, int64_t{0}, nb, AlMap{});
    const auto r = xa_air_opt_sf_rpo(
      rpo,
      blocks,
      blkidx,
      idom,
      pred_cnt,
      valtbl,
      uses_m,
      sar3_m,
      f60_seed,
      nomv,
      it,
      inc_m,
      AlMap{},
      AlMap{},
      AlMap{},
      int64_t{0},
      AlMap{}
    );
    const auto ed = al_nth(int64_t{0}, r);
    const auto sub = al_nth(int64_t{1}, r);
    if (al_len(ed) == int64_t{0}) {
      return fn;
    } else {
      const auto b0 = xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, ed, nullptr);
      const auto b1 = al_if((al_len(sub) == int64_t{0}), [&]() { return b0; }, [&]() { return xa_air_opt_apply_subst_blks(b0, int64_t{0}, nb, sub, nullptr); });
      return xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(fn, b1, blkidx));
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_l_shl_factor_core(auto fn) {
  return xa_air_opt_l_shl_factor_core_ex(fn, AlMap{});
}

/// Pre-PTW `-O2` post-cleanup (defers shift factoring/`uiv2`/`cold-sink` until post-PTW so IPA, PTW, and twin LSR see unfactored AIR).
[[nodiscard]] AlVal xa_air_opt_l_o2_post_pre(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    return xa_air_opt_l_demanded_mask_fn(xa_air_opt_l_idx_disp_fn(xa_air_opt_l_ovf_cse_fn(xa_air_opt_l_norm_idx_fn(fn))));
  }
}

/// Weighted loop-body cost (`3 * tag/shift ops + total insts` in non-cold blocks with `depth > 0`) for `uiv2` rollback guard.
// local
[[nodiscard]] AlVal xa_air_opt_sf_loop_cost(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  if (nb < int64_t{3}) {
    return int64_t{0};
  } else {
    const auto blkidx = xa_air_fn_blkidx(fn);
    const auto pri = xa_air_opt_blks_pri(blocks, blkidx);
    const auto rpo = al_nth(int64_t{1}, pri);
    const auto idom = al_nth(int64_t{2}, pri);
    const auto be_m = xa_air_cs_back_edges(rpo, blocks, blkidx, idom, AlMap{});
    const auto dm = xa_air_cs_loop_depths(al_map_keys(be_m), be_m, al_nth(int64_t{0}, pri), AlMap{});
    return xa_air_opt_sf_lcost_blks(rpo, blocks, dm, int64_t{0});
  }
}

/// Accumulates depth-weighted non-cold loop-body cost across reachable blocks for the `uiv2` rollback guard.
// local
[[nodiscard]] AlVal xa_air_opt_sf_lcost_blks(auto rpo, std::vector<AlVal> blocks, auto dm, int64_t acc) {
  if (al_is_null(rpo)) {
    return acc;
  } else {
    const auto b = al_head(rpo);
    const auto d = [&]() -> AlVal {
      const auto v = al_get(dm, b);
      if (al_is_null(v)) {
        return int64_t{0};
      } else {
        return v;
      }
    }();
    const auto blk = al_vec_ref(blocks, b);
    const auto cold = al_or(
      xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"),
      [&]() -> AlVal {
        return xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "pwf-cold");
      }
    );
    const auto mul = [&]() -> AlVal {
      if (d <= int64_t{0}) {
        return int64_t{0};
      } else if (d == int64_t{1}) {
        return int64_t{1};
      } else if (d == int64_t{2}) {
        return int64_t{10};
      } else {
        return int64_t{50};
      }
    }();
    return xa_air_opt_sf_lcost_blks(
      al_tail(rpo),
      blocks,
      dm,
      [&]() -> AlVal {
        if ((mul == int64_t{0}) || al_truthy(cold)) {
          return acc;
        } else {
          return al_fx_add(acc, al_fx_mul(mul, xa_air_opt_sf_lcost_is(
            xa_air_blk_insts(blk),
            int64_t{0},
            al_len(xa_air_blk_insts(blk)),
            int64_t{0}
          )));
        }
      }()
    );
  }
}

/// Scores instructions in one hot loop block: real shifts (`l.shl`/`l.sar`) weight 64, casts (`l.fix.word`/`l.val.bits`) weight 1, others 2.
// local
[[nodiscard]] AlVal xa_air_opt_sf_lcost_is(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(iv, i)));
    const auto w = [&]() -> AlVal {
      if (al_equal(op, "l.shl") || al_equal(op, "l.sar")) {
        return int64_t{64};
      } else if (al_equal(op, "l.fix.word") || al_equal(op, "l.val.bits")) {
        return int64_t{1};
      } else {
        return int64_t{2};
      }
    }();
    return xa_air_opt_sf_lcost_is(iv, al_fx_add(i, int64_t{1}), n, al_fx_add(acc, w));
  }
}

/// Run round-1 `shl-factor-core-ex`, `cold-sink`, then round-2 `shl-factor-core-ex` (cancels any `shl/sar` pairs brought together by sinking).
// local
[[nodiscard]] AlVal xa_air_opt_sf_clean(auto fn, auto f60_seed) {
  const auto f1 = xa_air_opt_l_shl_factor_core_ex(xa_air_opt_dce_fn(fn), f60_seed);
  const auto f2 = xa_air_opt_l_cold_sink_fn(f1);
  if (al_eq(f1, fn) && al_eq(f2, f1)) {
    return f2;
  } else {
    return xa_air_opt_l_shl_factor_core_ex(f2, f60_seed);
  }
}

/// O(nb) pre-check: true when any block has a `"val"` param at slot `p` (avoids wasted `uiv2-rounds` on empty slots).
// local
[[nodiscard]] bool xa_air_opt_sf_has_val_slot_p(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t p) {
  if (b >= nb) {
    return false;
  } else {
    const auto ps = xa_air_blk_params(al_vec_ref(blocks, b));
    if ((p < xa_list_len(ps)) && al_equal(al_str(xa_air_v_param_type(al_nth(p, ps))), "val")) {
      return true;
    } else {
      return xa_air_opt_sf_has_val_slot_p(blocks, al_fx_add(b, int64_t{1}), nb, p);
    }
  }
}

/// Try unboxing single param slots `p..np-1` greedily, keeping each slot iff it strictly reduces loop-body cost.
// local
[[nodiscard]] AlVal xa_air_opt_sf_uiv_greedy(auto fn, auto f60_m, int64_t p, int64_t np, int64_t best_c) {
  if (p >= np) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    if (!(xa_air_opt_sf_has_val_slot_p(blks, int64_t{0}, al_len(blks), p))) {
      return xa_air_opt_sf_uiv_greedy(fn, f60_m, al_fx_add(p, int64_t{1}), np, best_c);
    } else {
      const auto ur = xa_air_opt_uiv2_one_fn_ex(fn, p, f60_m);
      const auto fu = al_head(ur);
      const auto f60_1 = al_tail(ur);
      if (al_eq(fu, fn)) {
        return xa_air_opt_sf_uiv_greedy(fn, f60_m, al_fx_add(p, int64_t{1}), np, best_c);
      } else {
        const auto fc = xa_air_opt_sf_clean(fu, f60_1);
        const auto nc = xa_air_opt_sf_loop_cost(fc);
        if (nc < best_c) {
          return xa_air_opt_sf_uiv_greedy(fc, f60_1, al_fx_add(p, int64_t{1}), np, nc);
        } else {
          return xa_air_opt_sf_uiv_greedy(fn, f60_m, al_fx_add(p, int64_t{1}), np, best_c);
        }
      }
    }
  }
}

/// `-O2` post-PTW AIR-L cost-guarded `val (fix)` loop-header unboxing + 2-round cross-block shift factoring + pure cold/exit code sinking.
[[nodiscard]] AlVal xa_air_opt_l_shl_factor_fn(auto fn0) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn0))) {
    return fn0;
  } else {
    const auto f_base0 = xa_air_opt_l_shl_factor_core(fn0);
    const auto f_base1 = xa_air_opt_l_cold_sink_fn(f_base0);
    const auto f_base = al_if((al_eq(f_base0, fn0) && al_eq(f_base1, f_base0)), [&]() { return f_base1; }, [&]() { return xa_air_opt_l_shl_factor_core(f_base1); });
    const auto ur = xa_air_opt_uiv2_fn_ex(f_base);
    const auto fu = al_head(ur);
    const auto f60_all = al_tail(ur);
    if (al_eq(fu, f_base)) {
      return f_base;
    } else {
      const auto c_base = xa_air_opt_sf_loop_cost(f_base);
      const auto fc = xa_air_opt_sf_clean(fu, f60_all);
      const auto c_all = xa_air_opt_sf_loop_cost(fc);
      if (c_all < c_base) {
        return fc;
      } else {
        return xa_air_opt_sf_uiv_greedy(f_base, AlMap{}, int64_t{0}, int64_t{6}, c_base);
      }
    }
  }
}

/// Selects up to 4 invariant LUT groups with >= 2 checks each (requiring >= 3 total checks across groups).
[[nodiscard]] AlVal xa_air_opt_l_lut_pick_groups(auto ks, auto grp, auto acc, int64_t ng, int64_t tot) {
  if (al_is_null(ks) || (ng >= int64_t{4})) {
    if (tot >= int64_t{3}) {
      return al_reverse(acc);
    } else {
      return nullptr;
    }
  } else {
    const auto e = al_get(grp, al_head(ks));
    const auto n = xa_list_len(al_nth(int64_t{3}, e));
    if (n >= int64_t{2}) {
      return xa_air_opt_l_lut_pick_groups(
        al_tail(ks),
        grp,
        al_cons(e, acc),
        al_fx_add(ng, int64_t{1}),
        al_fx_add(tot, n)
      );
    } else {
      return xa_air_opt_l_lut_pick_groups(al_tail(ks), grp, acc, ng, tot);
    }
  }
}

/// Concatenates all bounds-check block IDs from selected LUT groups `gs`.
[[nodiscard]] AlVal xa_air_opt_l_lut_all_bids(auto gs, auto acc) {
  if (al_is_null(gs)) {
    return acc;
  } else {
    return xa_air_opt_l_lut_all_bids(
      al_tail(gs),
      xa_append_fast(al_nth(int64_t{3}, al_head(gs)), acc)
    );
  }
}

/// Emits combined preheader LUT guard `AND_i (umax_i <u len(v_i))`, returning `(ok-op . ms)`.
[[nodiscard]] AlVal xa_air_opt_l_lut_emit_conds(auto gs, auto am, auto ms, auto acc_ok, auto fx) {
  if (al_is_null(gs)) {
    return al_cons(acc_ok, ms);
  } else {
    const auto g = al_head(gs);
    const auto v = al_nth(int64_t{0}, g);
    const auto form = al_nth(int64_t{1}, g);
    const auto umax = al_nth(int64_t{2}, g);
    const auto vop = al_if(al_has(am, v), [&]() { return al_get(am, v); }, [&]() { return al_list(al_sym("var"), v); });
    const auto l0 = xa_air_opt_loop_emit(
      ms,
      "lut_l",
      "i64",
      "l.load",
      al_list(
        sexp(al_sym("imm-type"), "i64"),
        vop,
        al_list(al_sym("imm-i"), (al_eq(form, al_sym("str6")) ? int64_t{6} : int64_t{3}))
      ),
      fx
    );
    const auto l1 = [&]() -> AlVal {
      if (al_eq(form, al_sym("pvec3s"))) {
        return xa_air_opt_loop_emit(
          al_tail(l0),
          "lut_s",
          "i64",
          "l.shl",
          al_list(al_head(l0), sexp(al_sym("imm-i"), int64_t{3})),
          fx
        );
      } else {
        return l0;
      }
    }();
    const auto ok = xa_air_opt_loop_emit(
      al_tail(l1),
      "lut_ok",
      "b1",
      "l.ult",
      al_list(al_list(al_sym("imm-i"), umax), al_head(l1)),
      fx
    );
    if (al_is_null(acc_ok)) {
      return xa_air_opt_l_lut_emit_conds(al_tail(gs), am, al_tail(ok), al_head(ok), fx);
    } else {
      const auto z0 = xa_air_opt_loop_emit(
        al_tail(ok),
        "lut_z",
        "i64",
        "l.zext",
        al_list(sexp(al_sym("imm-type"), "i64"), acc_ok),
        fx
      );
      const auto z1 = xa_air_opt_loop_emit(
        al_tail(z0),
        "lut_z",
        "i64",
        "l.zext",
        al_list(sexp(al_sym("imm-type"), "i64"), al_head(ok)),
        fx
      );
      const auto ad = xa_air_opt_loop_emit(
        al_tail(z1),
        "lut_a",
        "i64",
        "l.and",
        al_list(al_head(z0), al_head(z1)),
        fx
      );
      const auto cb = xa_air_opt_loop_emit(
        al_tail(ad),
        "lut_c",
        "b1",
        "l.ne",
        al_list(al_head(ad), sexp(al_sym("imm-i"), int64_t{0})),
        fx
      );
      return xa_air_opt_l_lut_emit_conds(al_tail(gs), am, al_tail(cb), al_head(cb), fx);
    }
  }
}

/// Clears `lb1` across GC/arena barriers in `xa-air-opt-gvn-insts`, otherwise returns `lb1` unchanged.
[[nodiscard]] AlVal xa_air_opt_gvn_lb1_next(auto op, auto attrs, auto lb1) {
  if ((al_len(lb1) == int64_t{0}) ||
    ((!(al_equal(op, "h.arena.exit"))) && (!(al_truthy(xa_air_opt_gvn_barrier_p(op, attrs)))))) {
    return lb1;
  } else {
    return AlMap{};
  }
}

/// Branch descriptor for GVN edge propagation: delegates to `xa-air-opt-gvn-branch` with block-local `lb1` fallback.
[[nodiscard]] AlVal xa_air_opt_gvn_branch_ex(auto term, auto av, auto tests, auto lb1) {
  const auto b0 = xa_air_opt_gvn_branch(term, av, tests);
  if (!al_is_null(b0)) {
    return b0;
  } else {
    return xa_air_opt_gvn_branch_lb1(term, av, tests, lb1);
  }
}

/// Describes a branch on a block-local non-CSE'd AIR-L comparison whose key is still live in `av`.
[[nodiscard]] AlVal xa_air_opt_gvn_branch_lb1(auto term, auto av, auto tests, auto lb1) {
  if ((!al_is_null(term)) &&
    al_equal(al_str(xa_air_term_op(term)), "br") &&
    (al_len(lb1) > int64_t{0}) &&
    (al_len(al_at_c<0>(av)) > int64_t{0})) {
    const auto args = xa_air_term_args(term);
    const auto c = al_head(args);
    const auto name = al_if(al_eq(xa_air_v_op_tag(c), al_sym("var")), [&]() { return xa_air_v_op_arg1(c); }, [&]() { return nullptr; });
    const auto key = al_if(((!al_is_null(name)) && al_has(lb1, name)), [&]() { return al_get(tests, name); }, [&]() { return nullptr; });
    const auto tn = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
    const auto fn = xa_air_v_op_arg1(al_nth(int64_t{2}, args));
    if (al_is_str(key) && (!(al_equal(tn, fn))) && al_is_pair(al_get(al_at_c<0>(av), key))) {
      return al_list(key, tn, fn);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when every variable link from `op` through single-pred params / `h.check` / `h.refine` to its defining box
/// has `use-cnt == 1` and is not `rt_b_f64` (which returns an existing boxed `f64` input unchanged), ensuring no
/// sibling return slot, closure, or data structure observes the box's `eq` identity.
// local
[[nodiscard]] bool xa_air_ipa_chain_uniq_p(auto op, auto vt, auto blocks, auto inc1, auto uc, int64_t fuel) {
  if (al_is_null(uc) || (fuel <= int64_t{0}) || (!(al_eq(xa_air_v_op_tag(op), al_sym("var"))))) {
    return false;
  } else {
    const auto nm = xa_air_v_op_arg1(op);
    const auto ve = al_get(vt, nm);
    const auto dop = al_if((al_is_pair(ve) && (!(al_is_null(al_nth(int64_t{5}, ve))))), [&]() { return al_str(al_nth(int64_t{5}, ve)); }, [&]() { return ""; });
    if (!(xa_air_ipa_get_cnt(uc, nm) == int64_t{1})) {
      return false;
    } else if (al_equal(dop, "param")) {
      const auto blk = al_vec_ref(blocks, al_nth(int64_t{3}, ve));
      const auto args = al_get(inc1, xa_air_blk_name(blk));
      const auto j = al_if(al_is_null(args), [&]() { return int64_t{-1}; }, [&]() { return xa_air_opt_sf_param_pos(xa_air_blk_params(blk), nm, int64_t{0}); });
      if ((j < int64_t{0}) || (j >= xa_list_len(args))) {
        return false;
      } else {
        return xa_air_ipa_chain_uniq_p(
          al_nth(j, args),
          vt,
          blocks,
          inc1,
          uc,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if (al_equal(dop, "h.check") || al_equal(dop, "h.refine")) {
      const auto ins = xa_air_ipa_def_inst(nm, vt, blocks);
      const auto args = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
      const auto src = al_if(al_equal(dop, "h.check"), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
      if (al_is_null(src)) {
        return false;
      } else {
        return xa_air_ipa_chain_uniq_p(src, vt, blocks, inc1, uc, al_fx_sub(fuel, int64_t{1}));
      }
    } else if (al_equal(dop, "call.rt")) {
      const auto ins = xa_air_ipa_def_inst(nm, vt, blocks);
      const auto args = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
      return (!(al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
        (al_equal(al_str(xa_air_v_op_arg1(al_head(args))), "rt_b_f64") ||
          al_equal(al_str(xa_air_v_op_arg1(al_head(args))), "rt_b_f64_i64"))));
    } else {
      return true;
    }
  }
}

/// Classifies a freshly allocated `f64` box operand as `'fresh` only when its entire use chain is single-use, else `'f64`.
[[nodiscard]] AlVal xa_air_ipa_fresh_cls(auto op, auto ctx) {
  const auto uc = al_nth(int64_t{4}, ctx);
  if (al_is_null(uc) ||
    xa_air_ipa_chain_uniq_p(
      op,
      al_nth(int64_t{0}, ctx),
      al_nth(int64_t{1}, ctx),
      al_nth(int64_t{2}, ctx),
      uc,
      int64_t{16}
    )) {
    return al_sym("fresh");
  } else {
    return al_sym("f64");
  }
}

/// True when no subsequent `h.refine` in `insts[i..n)` would remain pinned after folding an earlier `h.refine` to `h.const`.
[[nodiscard]] AlVal xa_air_opt_h_refine_prefix_ok_p(auto insts, auto i, auto n, auto cval_m) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_inst_op(ins);
    const auto opstr = al_if(al_is_str(op), [&]() { return op; }, [&]() { return al_str(op); });
    if (!(al_equal(opstr, "h.refine"))) {
      return true;
    } else {
      const auto dsts = xa_air_inst_dsts(ins);
      const auto d0 = al_if(al_is_pair(dsts), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
      const auto args = xa_air_inst_args(ins);
      const auto cv = al_if((al_is_str(d0) && al_is_pair(args)), [&]() { return xa_air_opt_h_resolve_cval(al_head(args), cval_m); }, [&]() { return nullptr; });
      if (al_is_pair(cv) && al_eq(al_head(cv), al_sym("fix")) && al_is_null(xa_air_inst_attrs(ins))) {
        return xa_air_opt_h_refine_prefix_ok_p(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          al_put(cval_m, d0, cv)
        );
      } else {
        return nullptr;
      }
    }
  }
}

