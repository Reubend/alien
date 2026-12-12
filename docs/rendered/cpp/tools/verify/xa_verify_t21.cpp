// [Alien pure view (cpp) | 282 fns, 0 structs | 0 effectful]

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
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
inline AlVal al_unquote_splice(AlVal x) { return x; }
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

[[nodiscard]] bool xat21_all_eff_p(auto xs);
[[nodiscard]] AlVal xat21_effs_of(auto xs, auto acc);
[[nodiscard]] AlVal xat21_add_mnames(auto ms, auto tlc, auto acc);
[[nodiscard]] AlVal xat21_add_ctors(auto ks, auto nlc, auto acc);
[[nodiscard]] AlVal xat21_collect_nt(auto forms, auto nts);
[[nodiscard]] bool xat21_type_head_p(auto h);
[[nodiscard]] AlVal xat21_norm_list(auto xs, auto st, int64_t fuel, auto acc);
[[nodiscard]] AlVal xat21_subst_ty(auto ty, auto sm);
[[nodiscard]] AlVal xat21_zip_sm(auto ps, auto as, auto acc);
[[nodiscard]] AlVal xat21_list_bad(auto xs, auto st, auto seen, int64_t fuel);
[[nodiscard]] AlVal xat21_name_bad(std::string nlc, auto args, auto st, auto seen, int64_t fuel);
[[nodiscard]] AlVal xat21_vars_bad(auto ks, auto vm, auto sm, auto st, auto seen, int64_t fuel);
[[nodiscard]] AlVal xat21_spec_effs(auto xs, auto acc);
[[nodiscard]] AlVal xat21_spec_assocs(auto xs, auto acc);
[[nodiscard]] AlVal xat21_pat_list_env(auto ps, auto env, auto tvs, auto st);
[[nodiscard]] AlVal xat21_gen_app_loop(auto nm, auto tps, auto sm, auto acc);
[[nodiscard]] AlVal xat21_infer_tps(auto ftys, auto args, auto env, auto cx, auto sm);
[[nodiscard]] AlVal xat21_tyof(auto e, auto env, auto cx);
[[nodiscard]] AlVal xat21_tyof_call(auto e, auto env, auto cx);
[[nodiscard]] AlVal xat21_last(auto xs);
[[nodiscard]] AlVal xat21_ctor_ty(std::string clc, auto args, auto env, auto cx);
[[nodiscard]] AlVal xat21_binds_env(auto bs, auto env, auto cx, auto seq, auto acc);
[[nodiscard]] AlVal xat21_bind_all(auto ps, auto env);
[[nodiscard]] AlVal xat21_walk_binds(auto bs, auto env, auto cx, auto acc, auto seq, auto out);
[[nodiscard]] AlVal xat21_walk_params(auto ps, auto env, auto cx, auto acc, auto out);
[[nodiscard]] AlVal xat21_walk(auto e, auto env, auto cx, auto acc);
[[nodiscard]] bool xat21_special_head_p(auto h);
[[nodiscard]] AlVal xat21_walk_form(auto e, auto env, auto cx, auto acc);
[[nodiscard]] AlVal xat21_walk_pack(auto e, auto env, auto cx, auto acc);
[[nodiscard]] AlVal xat21_site_of(auto e, auto sp, auto gk, auto ty, auto cx);
[[nodiscard]] AlVal xat21_ty_bad_dyn(auto ty);
[[nodiscard]] std::string xat21_msg_d1(std::string txt, std::string ctx);
[[nodiscard]] std::string xat21_msg_d2(std::string txt, std::string ctx, std::string a);
[[nodiscard]] std::string xat21_msg_d5(std::string tn, std::string ty, std::string what);
[[nodiscard]] AlVal xat21_mod_traits(auto body, auto acc);
[[nodiscard]] AlVal xat21_mod_exports(std::string m, auto body, auto trs);
[[nodiscard]] AlVal xat21_exp_hits(std::string m, auto xs, auto trs, auto acc);
[[nodiscard]] bool xat21_str_mention_p(auto stk, std::string nm);
[[nodiscard]] AlVal xat21_take(auto xs, int64_t n, auto acc);
[[nodiscard]] AlVal xat21_drop(auto xs, int64_t n);
[[nodiscard]] AlVal xat21_rw_dyn_list(auto xs, auto st, auto table, auto acc);
[[nodiscard]] bool xat21_ground_p(auto ty, auto st);
[[nodiscard]] bool xat21_cov_loop(std::string e, auto ms);
[[nodiscard]] bool xat21_has_variant_p(auto vs, std::string ck);
[[nodiscard]] AlVal xat21_add_impls(auto irs, auto g, auto tr, auto st, auto vs);
[[nodiscard]] AlVal xat21_first_eff_def(auto ds);
[[nodiscard]] std::string xat21_gpart(std::string gk);
[[nodiscard]] AlVal xat21_gen_vars(std::string gk, auto vs, auto acc);
[[nodiscard]] AlVal xat21_am_merge_loop(auto ks, auto a, auto acc);
[[nodiscard]] AlVal xat21_gen_all_wrappers(std::string gk, auto vs, std::string u, auto ms, auto gam, auto st, auto acc);
[[nodiscard]] AlVal xat21_gen_all_dispatch(std::string gk, auto vs, std::string u, auto ms, auto gam, auto dsym, auto acc);
[[nodiscard]] AlVal xat21_gen_closure(std::string gk, auto vs, auto tls, auto gam, auto dsym, auto pk, std::string tn, auto st, auto acc);
[[nodiscard]] AlVal xat21_trait_defaults(auto its, auto acc);
[[nodiscard]] AlVal xat21_cg_methods(auto ds, std::string pfx, auto user, auto tr, auto nodes, auto tg);
[[nodiscard]] bool xat21_sig_dec_p(auto tr, std::string mlc);
[[nodiscard]] bool xat21_sig_dec_loop(auto ms, std::string mlc);
[[nodiscard]] AlVal xat21_succ_loop(auto ks, auto tg, auto acc);
[[nodiscard]] AlVal xat21_d8_member(auto ls, std::string disp, auto idx);
[[nodiscard]] std::string xat21_label_name(std::string lb);
[[nodiscard]] int64_t xat21_last_bar(std::string s, int64_t i, int64_t last);
[[nodiscard]] std::string xat21_label_trait(std::string lb);
[[nodiscard]] int64_t xat21_max_size(auto ks, auto table, std::string tn, int64_t m);
[[nodiscard]] AlVal xat21_dyn_desugar_nt(auto forms, auto pre, auto reach, auto nts);
[[nodiscard]] bool xat21_decl_quote_list_p(auto xs);
[[nodiscard]] bool xat21_all_lists_p(auto xs);
[[nodiscard]] AlVal xat21_nested_list(auto xs, auto ptys);
[[nodiscard]] AlVal xat21_rp_list(auto es, auto ren, auto rs, std::string ctx, auto acc);
[[nodiscard]] AlVal xat21_rp_cond(auto cs, auto ren, auto rs, std::string ctx, auto acc);
[[nodiscard]] AlVal xat21_rp_let(auto e, auto ren, auto rs, std::string ctx);
[[nodiscard]] AlVal xat21_rp_binds(auto bs, auto ren0, auto ren, auto rs, std::string ctx, auto seq, auto seen, auto acc);
[[nodiscard]] AlVal xat21_rp_beta(auto e, auto ren, auto rs, std::string ctx);
[[nodiscard]] AlVal xat21_rp_beta_bind(auto binds, auto body, auto ren, auto rs, std::string ctx, auto acc);
[[nodiscard]] AlVal xat21_beta_binds(auto ps, auto args, auto bs, auto ts, std::string ctx, auto pts, auto seen);
[[nodiscard]] AlVal xat21_and_tests(auto ts, auto body);
[[nodiscard]] AlVal xat21_pred_free_list(auto xs, auto bound);
[[nodiscard]] AlVal xat21_pred_free_cond(auto cs, auto bound);
[[nodiscard]] AlVal xat21_pred_free_let(auto bs, auto body, auto outer, auto bound, auto seq);
[[nodiscard]] AlVal xat21_env_bind_set(auto bound, auto nm);
[[nodiscard]] AlVal xat21_names_set(auto xs, auto acc);
[[nodiscard]] AlVal xat21_subst_cond(auto cs, auto from, auto to, auto acc);
[[nodiscard]] AlVal xat21_subst_list(auto xs, auto from, auto to, auto acc);
[[nodiscard]] AlVal xat21_subst_binds(auto bs, auto from, auto to, auto is_star, auto shad, auto acc);
[[nodiscard]] AlVal xat21_rs_with(auto rs, std::string nm, auto ty);
[[nodiscard]] AlVal xat21_rf_checked(auto nm, auto base, auto preds, auto binder, auto nullable, auto ptys, auto bound, auto rs, std::string ctx);
[[nodiscard]] AlVal xat21_unq(auto ty);
[[nodiscard]] AlVal xat21_clauses_bad(auto cs, auto ptys, std::string ctx);
[[nodiscard]] AlVal xat21_pat_bad(auto pat, auto ptys, std::string ctx);
[[nodiscard]] AlVal xat21_pat_list_bad(auto ps, auto ptys, std::string ctx);
[[nodiscard]] AlVal xat21_binds_bad(auto bs, auto ptys, std::string ctx);
[[nodiscard]] AlVal xat21_params_bad(auto ps, auto ptys, std::string ctx);
[[nodiscard]] AlVal xat21_rf_forms(auto fs, auto ptys, auto rs, auto acc);
[[nodiscard]] bool xat21_guarded_p(auto a, auto ty, auto pts);
[[nodiscard]] AlVal xat21_param_types_map(auto ps, auto acc);
[[nodiscard]] AlVal xat21_st_qbind(std::string name, std::string src);

/// Short-circuiting Result binder `(cons ok val)` local to this shard, so it depends on no tool's macro.
// macro
[[nodiscard]] AlVal xat21_let_ok(auto bnds, const std::vector<AlVal>& body) {
  if (al_is_null(bnds)) {
    if (al_list_empty(al_tail(body))) {
      return al_head(body);
    } else {
      return al_quasiquote(sexp(al_sym("progn"), al_unquote_splice(body)));
    }
  } else {
    const auto b = al_head(bnds);
    return al_quasiquote(sexp(
      al_sym("let"),
      sexp(sexp(al_sym("res#"), al_unquote(al_nth(int64_t{1}, b)))),
      sexp(
        al_sym("if"),
        sexp(al_sym("null"), sexp(al_sym("car"), al_sym("res#"))),
        al_sym("res#"),
        sexp(
          al_sym("let"),
          sexp(sexp(al_unquote(al_head(b)), sexp(al_sym("cdr"), al_sym("res#")))),
          sexp(al_sym("xat21-let-ok"), al_unquote(al_tail(bnds)), al_unquote_splice(body))
        )
      )
    ));
  }
}

/// Canonical lowercase spelling of a symbol or type, the key of every table in this shard.
[[nodiscard]] AlVal xat21_lc(auto x) {
  return al_string_downcase(al_if(al_is_sym(x), [&]() { return al_str(x); }, [&]() { return al_format_sexp(x); }));
}

/// Length of a proper list, or -1 for an improper one.
[[nodiscard]] int64_t xat21_plen_loop(auto xs, int64_t n) {
  if (al_is_null(xs)) {
    return n;
  } else if (al_is_pair(xs)) {
    return xat21_plen_loop(al_tail(xs), al_fx_add(n, int64_t{1}));
  } else {
    return int64_t{-1};
  }
}

/// Length of a proper list, or -1.
[[nodiscard]] int64_t xat21_plen(auto xs) {
  return xat21_plen_loop(xs, int64_t{0});
}

/// True for a proper list (nil included).
[[nodiscard]] bool xat21_plist_p(auto xs) {
  return (xat21_plen(xs) >= int64_t{0});
}

/// True for a non-nil symbol other than `t`.
[[nodiscard]] bool xat21_name_p(auto x) {
  return (al_is_sym(x) && (!al_is_null(x)) && (!(al_eq(x, true))));
}

/// True when `x` is the symbol spelled `name` (case-insensitively).
[[nodiscard]] bool xat21_is(auto x, std::string name) {
  return (xat21_name_p(x) && al_equal(xat21_lc(x), name));
}

/// True when a form is a proper list headed by the symbol spelled `name`.
[[nodiscard]] bool xat21_form_p(auto f, std::string name) {
  return (al_is_pair(f) && xat21_plist_p(f) && xat21_is(al_head(f), name));
}

/// True for a `def`-family head.
[[nodiscard]] bool xat21_def_head_p(auto h) {
  return (xat21_is(h, "def") ||
    xat21_is(h, "defun") ||
    xat21_is(h, "def-") ||
    xat21_is(h, "defun-local"));
}

/// True for an effect symbol `!e` / `!io` (never the unique sigil `!T` of a type: those are lists or longer names
/// the caller never passes here).
[[nodiscard]] bool xat21_eff_sym_p(auto x) {
  return (xat21_name_p(x) && al_string_eq_at(xat21_lc(x), int64_t{0}, "!"));
}

/// True for an effect clause: an effect symbol or a non-empty proper list of them.
[[nodiscard]] bool xat21_eff_clause_p(auto x) {
  if (xat21_eff_sym_p(x)) {
    return true;
  } else if (al_is_pair(x) && xat21_plist_p(x)) {
    return xat21_all_eff_p(x);
  } else {
    return false;
  }
}

/// True when every element of a proper list is an effect symbol.
[[nodiscard]] bool xat21_all_eff_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (xat21_eff_sym_p(al_head(xs))) {
    return xat21_all_eff_p(al_tail(xs));
  } else {
    return false;
  }
}

/// True when an effect clause names only `!pure`.
[[nodiscard]] bool xat21_pure_clause_p(auto x) {
  if (al_is_null(x)) {
    return true;
  } else if (xat21_eff_sym_p(x)) {
    return al_equal(xat21_lc(x), "!pure");
  } else if (al_is_pair(x)) {
    return (xat21_pure_clause_p(al_head(x)) && xat21_pure_clause_p(al_tail(x)));
  } else {
    return false;
  }
}

/// Append two proper lists.
[[nodiscard]] AlVal xat21_app(auto a, auto b) {
  if (al_is_null(a)) {
    return b;
  } else {
    return al_append(a, b);
  }
}

/// Membership of a string in a list of strings.
[[nodiscard]] bool xat21_smem_p(std::string s, auto xs) {
  if (al_is_null(xs)) {
    return false;
  } else if (al_equal(s, al_head(xs))) {
    return true;
  } else {
    return xat21_smem_p(s, al_tail(xs));
  }
}

/// Add a string to a list unless present, keeping first-seen order (the list is built reversed).
[[nodiscard]] AlVal xat21_sadd(std::string s, auto xs) {
  if (xat21_smem_p(s, xs)) {
    return xs;
  } else {
    return al_cons(s, xs);
  }
}

/// Hex digit of a nibble.
[[nodiscard]] std::string xat21_hex(int64_t v) {
  return al_sub("0123456789abcdef", v, al_fx_add(v, int64_t{1}));
}

/// Injective z-encoding loop: `[a-y0-9]` kept, every other byte (`z` included) written `z` plus two hex digits.
[[nodiscard]] std::string xat21_zenc_loop(std::string s, int64_t i, int64_t n, std::string acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto c = al_at(s, i);
    return xat21_zenc_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_cat(acc, al_if((((c >= int64_t{97}) && (c <= int64_t{121})) || ((c >= int64_t{48}) && (c <= int64_t{57}))), [&]() { return al_sub(s, i, al_fx_add(i, int64_t{1})); }, [&]() { return al_cat("z", xat21_hex(al_fx_div(c, int64_t{16})), xat21_hex(al_mod(c, int64_t{16}))); }))
    );
  }
}

/// Module-qualified z-encoding of a lowercased name or type key (`a/Point` and `b/Point` never collide).
[[nodiscard]] std::string xat21_zenc(std::string s) {
  return xat21_zenc_loop(s, int64_t{0}, al_len(s), "");
}

/// Leading clauses `(requires ...)` / `(ensures ...)` / `(decreases ...)` of a body, as a list.
[[nodiscard]] AlVal xat21_contracts(auto body, auto acc) {
  if (al_is_pair(body) &&
    al_is_pair(al_head(body)) &&
    (xat21_is(al_head(al_head(body)), "requires") ||
      xat21_is(al_head(al_head(body)), "ensures") ||
      xat21_is(al_head(al_head(body)), "decreases"))) {
    return xat21_contracts(al_tail(body), al_cons(al_head(body), acc));
  } else {
    return al_reverse(acc);
  }
}

/// Requires/ensures clauses only (a wrapper re-states them; termination stays with the impl).
[[nodiscard]] AlVal xat21_req_ens(auto cs, auto acc) {
  if (al_is_null(cs)) {
    return al_reverse(acc);
  } else if (xat21_is(al_head(al_head(cs)), "decreases")) {
    return xat21_req_ens(al_tail(cs), acc);
  } else {
    return xat21_req_ens(al_tail(cs), al_cons(al_head(cs), acc));
  }
}

/// True when a contract list carries a `decreases` clause.
[[nodiscard]] bool xat21_has_decreases_p(auto cs) {
  if (al_is_null(cs)) {
    return false;
  } else if (xat21_is(al_head(al_head(cs)), "decreases")) {
    return true;
  } else {
    return xat21_has_decreases_p(al_tail(cs));
  }
}

/// Split a `def` form `(def name params [-> R] [effects] body...)` into `(vec name params ret effects body)`.
[[nodiscard]] AlVal xat21_split_def(auto f) {
  const auto nm = al_if(al_is_pair(al_nth(int64_t{1}, f)), [&]() { return al_head(al_nth(int64_t{1}, f)); }, [&]() { return al_nth(int64_t{1}, f); });
  const auto r0 = al_tail(al_tail(al_tail(f)));
  const auto has_ret = (al_is_pair(r0) && xat21_is(al_head(r0), "->") && al_is_pair(al_tail(r0)));
  const auto ret = al_if(al_truthy(has_ret), [&]() { return al_head(al_tail(r0)); }, [&]() { return nullptr; });
  const auto r1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(r0)); }, [&]() { return r0; });
  const auto has_eff = (al_is_pair(r1) && al_is_pair(al_tail(r1)) && xat21_eff_clause_p(al_head(r1)));
  const auto eff = al_if(al_truthy(has_eff), [&]() { return al_head(r1); }, [&]() { return nullptr; });
  const auto body = al_if(al_truthy(has_eff), [&]() { return al_tail(r1); }, [&]() { return r1; });
  return std::vector<AlVal>{nm, al_nth(int64_t{2}, f), ret, eff, body};
}

/// Header type variables of a generic def `(def (name a b :where ...) ...)`: the symbols before any keyword,
/// effect variables excluded.
[[nodiscard]] AlVal xat21_hdr_tvs(auto hdr, auto acc) {
  if (!al_is_pair(hdr)) {
    return al_reverse(acc);
  } else if (xat21_name_p(al_head(hdr)) && al_string_eq_at(xat21_lc(al_head(hdr)), int64_t{0}, ":")) {
    return al_reverse(acc);
  } else if (xat21_eff_sym_p(al_head(hdr))) {
    return xat21_hdr_tvs(al_tail(hdr), acc);
  } else if (xat21_name_p(al_head(hdr))) {
    return xat21_hdr_tvs(al_tail(hdr), al_cons(xat21_lc(al_head(hdr)), acc));
  } else if (al_is_pair(al_head(hdr)) && xat21_name_p(al_head(al_head(hdr)))) {
    return xat21_hdr_tvs(al_tail(hdr), al_cons(xat21_lc(al_head(al_head(hdr))), acc));
  } else {
    return xat21_hdr_tvs(al_tail(hdr), acc);
  }
}

/// Name and type of one parameter spec: `x`, `(x T)` or `(x T pred)`; `(cons name type-or-nil)`.
[[nodiscard]] AlVal xat21_param(auto p) {
  if (xat21_name_p(p)) {
    return al_cons(p, nullptr);
  } else if (al_is_pair(p) && xat21_name_p(al_head(p)) && al_is_pair(al_tail(p))) {
    return al_cons(al_head(p), al_head(al_tail(p)));
  } else if (al_is_pair(p) && xat21_name_p(al_head(p))) {
    return al_cons(al_head(p), nullptr);
  } else {
    return al_cons(nullptr, nullptr);
  }
}

/// Symbols mentioned anywhere in a tree (quoted data included: freshness must avoid every spelling).
[[nodiscard]] AlVal xat21_syms_loop(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else if (al_is_pair(al_head(stk))) {
    return xat21_syms_loop(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      acc
    );
  } else if (xat21_name_p(al_head(stk))) {
    return xat21_syms_loop(al_tail(stk), al_put(acc, xat21_lc(al_head(stk)), true));
  } else {
    return xat21_syms_loop(al_tail(stk), acc);
  }
}

/// Set (map) of every lowercased symbol spelling in a tree.
[[nodiscard]] AlVal xat21_syms(auto tree) {
  return xat21_syms_loop(al_list(tree), AlMap{});
}

/// Fresh name `<base><k>` absent from a symbol set.
[[nodiscard]] std::string xat21_fresh(std::string base, auto used, int64_t k) {
  const auto s = al_cat(base, al_str(k));
  if (al_has(used, s)) {
    return xat21_fresh(base, used, al_fx_add(k, int64_t{1}));
  } else {
    return s;
  }
}

/// Method record of a trait signature item `(m params -> R [effects] contracts...)`:
/// `(vec name params ret effects contracts default-p)`.
[[nodiscard]] AlVal xat21_parse_sig(auto it) {
  const auto r0 = al_tail(al_tail(it));
  const auto has_ret = (al_is_pair(r0) && xat21_is(al_head(r0), "->") && al_is_pair(al_tail(r0)));
  const auto ret = al_if(al_truthy(has_ret), [&]() { return al_head(al_tail(r0)); }, [&]() { return nullptr; });
  const auto r1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(r0)); }, [&]() { return r0; });
  const auto has_eff = (al_is_pair(r1) && xat21_eff_clause_p(al_head(r1)));
  const auto eff = al_if(al_truthy(has_eff), [&]() { return al_head(r1); }, [&]() { return nullptr; });
  const auto cs = al_if(al_truthy(has_eff), [&]() { return al_tail(r1); }, [&]() { return r1; });
  return std::vector<AlVal>{
    al_head(it),
    al_nth(int64_t{1}, it),
    ret,
    eff,
    xat21_contracts(cs, nullptr),
    nullptr,
  };
}

/// Method record of a trait default method `(def m params ...)`.
[[nodiscard]] AlVal xat21_parse_default(auto it) {
  const auto sd = xat21_split_def(it);
  return std::vector<AlVal>{
    al_at_c<0>(sd),
    al_at_c<1>(sd),
    al_at_c<2>(sd),
    al_at_c<3>(sd),
    xat21_contracts(al_at_c<4>(sd), nullptr),
    true,
  };
}

/// Walk trait items, accumulating `(vec supers methods assocs)`; `in-super` consumes super specs after `:super`.
[[nodiscard]] AlVal xat21_trait_items(auto its, auto in_super, auto sups, auto ms, auto asc) {
  if (!al_is_pair(its)) {
    return std::vector<AlVal>{al_reverse(sups), al_reverse(ms), al_reverse(asc)};
  } else {
    const auto it = al_head(its);
    if (xat21_is(it, ":super")) {
      return xat21_trait_items(al_tail(its), true, sups, ms, asc);
    } else if (al_is_pair(it) && xat21_is(al_head(it), ":type") && al_is_pair(al_tail(it))) {
      return xat21_trait_items(
        al_tail(its),
        nullptr,
        sups,
        ms,
        al_cons(xat21_lc(al_head(al_tail(it))), asc)
      );
    } else if (al_is_pair(it) && xat21_def_head_p(al_head(it))) {
      return xat21_trait_items(
        al_tail(its),
        nullptr,
        sups,
        al_cons(xat21_parse_default(it), ms),
        asc
      );
    } else if (al_truthy(in_super) &&
      al_is_pair(it) &&
      xat21_name_p(al_head(it)) &&
      al_is_pair(al_tail(it)) &&
      xat21_name_p(al_head(al_tail(it)))) {
      return xat21_trait_items(al_tail(its), true, al_cons(xat21_lc(al_head(it)), sups), ms, asc);
    } else if (al_is_pair(it) &&
      xat21_name_p(al_head(it)) &&
      al_is_pair(al_tail(it)) &&
      xat21_plist_p(al_head(al_tail(it)))) {
      return xat21_trait_items(al_tail(its), nullptr, sups, al_cons(xat21_parse_sig(it), ms), asc);
    } else {
      return xat21_trait_items(al_tail(its), nullptr, sups, ms, asc);
    }
  }
}

/// Trait record `(vec name tvar-lc effect-params supers methods assocs form)` of `(trait (Name a !e ...) ...)`.
[[nodiscard]] AlVal xat21_parse_trait(auto f) {
  const auto hdr = al_nth(int64_t{1}, f);
  const auto r = xat21_trait_items(al_tail(al_tail(f)), nullptr, nullptr, nullptr, nullptr);
  return std::vector<AlVal>{
    al_head(hdr),
    xat21_lc(al_head(al_tail(hdr))),
    xat21_effs_of(al_tail(al_tail(hdr)), nullptr),
    al_at_c<0>(r),
    al_at_c<1>(r),
    al_at_c<2>(r),
    f,
  };
}

/// Lowercased effect symbols of a header tail.
[[nodiscard]] AlVal xat21_effs_of(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else if (xat21_eff_sym_p(al_head(xs))) {
    return xat21_effs_of(al_tail(xs), al_cons(xat21_lc(al_head(xs)), acc));
  } else {
    return xat21_effs_of(al_tail(xs), acc);
  }
}

/// Impl items: `(cons assoc-map method-defs)`.
[[nodiscard]] AlVal xat21_impl_items(auto its, auto am, auto ds) {
  if (!al_is_pair(its)) {
    return al_cons(am, al_reverse(ds));
  } else if (al_is_pair(al_head(its)) &&
    xat21_is(al_head(al_head(its)), ":type") &&
    (xat21_plen(al_head(its)) >= int64_t{3})) {
    return xat21_impl_items(
      al_tail(its),
      al_put(am, xat21_lc(al_nth(int64_t{1}, al_head(its))), al_nth(int64_t{2}, al_head(its))),
      ds
    );
  } else if (al_is_pair(al_head(its)) && xat21_def_head_p(al_head(al_head(its)))) {
    return xat21_impl_items(al_tail(its), am, al_cons(al_head(its), ds));
  } else {
    return xat21_impl_items(al_tail(its), am, ds);
  }
}

/// True when an impl method definition declares a non-pure effect clause.
[[nodiscard]] bool xat21_defs_impure_p(auto ds) {
  if (al_is_null(ds)) {
    return false;
  } else if (!xat21_pure_clause_p(al_at_c<3>(xat21_split_def(al_head(ds))))) {
    return true;
  } else {
    return xat21_defs_impure_p(al_tail(ds));
  }
}

/// Impl record `(vec trait-lc type type-key effect-args assoc-map defs pimpl-p form impure-p)`, or nil when the
/// form names no known trait. A parameterized impl `(impl (a :where ...) (T (Bx a)) ...)` is flagged pimpl.
[[nodiscard]] AlVal xat21_parse_impl(auto f, auto traits) {
  const auto h1 = al_nth(int64_t{1}, f);
  const auto conc = (al_is_pair(h1) && xat21_name_p(al_head(h1)) && al_has(traits, xat21_lc(al_head(h1))));
  const auto hdr = al_if(al_truthy(conc), [&]() { return h1; }, [&]() { return al_nth(int64_t{2}, f); });
  const auto its = al_if(al_truthy(conc), [&]() { return al_tail(al_tail(f)); }, [&]() { return al_tail(al_tail(al_tail(f))); });
  if (!(al_is_pair(hdr) &&
    xat21_name_p(al_head(hdr)) &&
    al_has(traits, xat21_lc(al_head(hdr))) &&
    al_is_pair(al_tail(hdr)))) {
    return nullptr;
  } else {
    const auto ia = xat21_impl_items(its, AlMap{}, nullptr);
    const auto effs = al_tail(al_tail(hdr));
    return std::vector<AlVal>{
      xat21_lc(al_head(hdr)),
      al_head(al_tail(hdr)),
      xat21_lc(al_head(al_tail(hdr))),
      effs,
      al_head(ia),
      al_tail(ia),
      (!al_truthy(conc)),
      f,
      ((!xat21_pure_clause_p(effs)) || xat21_defs_impure_p(al_tail(ia))),
    };
  }
}

/// Name and type parameters of a declaration header `Name` or `(Name a ...)`.
[[nodiscard]] AlVal xat21_decl_hdr(auto h) {
  if (al_is_pair(h)) {
    return al_cons(al_head(h), xat21_hdr_tvs(al_tail(h), nullptr));
  } else {
    return al_cons(h, nullptr);
  }
}

/// Field types of struct fields (`(f T)` or a bare `f`, typed `any`).
[[nodiscard]] AlVal xat21_field_tys(auto fs, auto acc) {
  if (!al_is_pair(fs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(fs)) && al_is_pair(al_tail(al_head(fs)))) {
    return xat21_field_tys(al_tail(fs), al_cons(al_head(al_tail(al_head(fs))), acc));
  } else if (xat21_name_p(al_head(fs))) {
    return xat21_field_tys(al_tail(fs), al_cons(al_sym("any"), acc));
  } else {
    return xat21_field_tys(al_tail(fs), acc);
  }
}

/// Variant table of a `data` declaration: ctor-lc -> field types.
[[nodiscard]] AlVal xat21_variants(auto vs, auto acc) {
  if (!al_is_pair(vs)) {
    return acc;
  } else if (xat21_name_p(al_head(vs))) {
    return xat21_variants(al_tail(vs), al_put(acc, xat21_lc(al_head(vs)), nullptr));
  } else if (al_is_pair(al_head(vs)) && xat21_name_p(al_head(al_head(vs)))) {
    return xat21_variants(
      al_tail(vs),
      al_put(acc, xat21_lc(al_head(al_head(vs))), xat21_field_tys(al_tail(al_head(vs)), nullptr))
    );
  } else {
    return xat21_variants(al_tail(vs), acc);
  }
}

/// Candidate maker names of a struct: `make-S`, plus `<q>/make-<s>` and `<q>__make-<s>` at every qualifier split,
/// covering both module flatteners (`m/S` in alien-lean, `m__S` in alien-verify). A user def of the same name wins in
/// `xat21-tyof-call`, so a candidate never overrides a declared return type.
[[nodiscard]] AlVal xat21_maker_names(std::string nlc, int64_t i, auto acc) {
  if (i >= al_len(nlc)) {
    return acc;
  } else if (al_at(nlc, i) == int64_t{47}) {
    return xat21_maker_names(
      nlc,
      al_fx_add(i, int64_t{1}),
      al_cons(al_cat(al_sub(nlc, int64_t{0}, al_fx_add(i, int64_t{1})), "make-", al_sub(nlc, al_fx_add(i, int64_t{1}), al_len(nlc))), acc)
    );
  } else if (al_string_eq_at(nlc, i, "__") &&
    (i > int64_t{0}) &&
    (al_fx_add(i, int64_t{2}) < al_len(nlc))) {
    return xat21_maker_names(
      nlc,
      al_fx_add(i, int64_t{1}),
      al_cons(al_cat(al_sub(nlc, int64_t{0}, al_fx_add(i, int64_t{2})), "make-", al_sub(nlc, al_fx_add(i, int64_t{2}), al_len(nlc))), acc)
    );
  } else {
    return xat21_maker_names(nlc, al_fx_add(i, int64_t{1}), acc);
  }
}

/// Register maker candidates.
[[nodiscard]] AlVal xat21_add_makers(auto ns, auto nlc, auto acc) {
  if (al_is_null(ns)) {
    return acc;
  } else {
    return xat21_add_makers(al_tail(ns), nlc, al_put(acc, al_head(ns), nlc));
  }
}

/// Index of the last `/` in a string, or -1.
[[nodiscard]] int64_t xat21_last_slash(std::string s, int64_t i, int64_t last) {
  if (i >= al_len(s)) {
    return last;
  } else if (al_at(s, i) == int64_t{47}) {
    return xat21_last_slash(s, al_fx_add(i, int64_t{1}), i);
  } else {
    return xat21_last_slash(s, al_fx_add(i, int64_t{1}), last);
  }
}

/// Fresh empty declaration table:
/// 0 traits, 1 impls (list), 2 structs, 3 datas, 4 aliases, 5 defs, 6 makers, 7 ctors, 8 method->trait,
/// 9 nominal aliases (Wave-T21 newtypes over a scalar, kept as their own type keys).
[[nodiscard]] AlVal xat21_empty_st() {
  return std::vector<AlVal>{
    AlMap{},
    nullptr,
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

/// Register one trait and its method names.
[[nodiscard]] AlVal xat21_add_trait(auto st, auto f) {
  const auto tr = xat21_parse_trait(f);
  const auto tlc = xat21_lc(al_at_c<0>(tr));
  return al_put(al_put(st, int64_t{0}, al_put(al_at_c<0>(st), tlc, tr)), int64_t{8}, xat21_add_mnames(al_at_c<4>(tr), tlc, al_at_c<8>(st)));
}

/// Map each method name of a trait to the trait.
[[nodiscard]] AlVal xat21_add_mnames(auto ms, auto tlc, auto acc) {
  if (al_is_null(ms)) {
    return acc;
  } else {
    return xat21_add_mnames(al_tail(ms), tlc, al_put(acc, xat21_lc(al_at_c<0>(al_head(ms))), tlc));
  }
}

/// Register one struct, data or alias declaration.
[[nodiscard]] AlVal xat21_add_type(auto st, auto f) {
  const auto hd = xat21_decl_hdr(al_nth(int64_t{1}, f));
  const auto nlc = xat21_lc(al_head(hd));
  if (xat21_is(al_head(f), "struct") || xat21_is(al_head(f), "defstruct")) {
    return al_put(al_put(st, int64_t{2}, al_put(al_at_c<2>(st), nlc, std::vector<AlVal>{
      al_head(hd),
      al_tail(hd),
      xat21_field_tys(al_tail(al_tail(f)), nullptr),
    })), int64_t{6}, xat21_add_makers(
      xat21_maker_names(nlc, int64_t{0}, al_list(al_cat("make-", nlc))),
      nlc,
      al_at_c<6>(st)
    ));
  } else if (xat21_is(al_head(f), "data")) {
    const auto vm = xat21_variants(al_tail(al_tail(f)), AlMap{});
    return al_put(al_put(st, int64_t{3}, al_put(al_at_c<3>(st), nlc, std::vector<AlVal>{al_head(hd), al_tail(hd), vm})), int64_t{7}, xat21_add_ctors(al_map_keys(vm), nlc, al_at_c<7>(st)));
  } else {
    return al_put(st, int64_t{4}, al_put(al_at_c<4>(st), nlc, std::vector<AlVal>{al_head(hd), al_tail(hd), al_nth(int64_t{2}, f)}));
  }
}

/// Map every constructor of a data type to the type.
[[nodiscard]] AlVal xat21_add_ctors(auto ks, auto nlc, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xat21_add_ctors(al_tail(ks), nlc, al_put(acc, al_head(ks), nlc));
  }
}

/// Register one top-level def: `(vec name tvars params ret)`.
[[nodiscard]] AlVal xat21_add_def(auto st, auto f) {
  const auto sd = xat21_split_def(f);
  const auto tvs = al_if(al_is_pair(al_nth(int64_t{1}, f)), [&]() { return xat21_hdr_tvs(al_tail(al_nth(int64_t{1}, f)), nullptr); }, [&]() { return nullptr; });
  if (xat21_name_p(al_at_c<0>(sd))) {
    return al_put(st, int64_t{5}, al_put(al_at_c<5>(st), xat21_lc(al_at_c<0>(sd)), std::vector<AlVal>{al_at_c<0>(sd), tvs, al_at_c<1>(sd), al_at_c<2>(sd)}));
  } else {
    return st;
  }
}

/// First pass: traits and types (impls need the trait table).
[[nodiscard]] AlVal xat21_collect_a(auto forms, auto st) {
  if (al_is_null(forms)) {
    return st;
  } else {
    const auto f = al_head(forms);
    return xat21_collect_a(
      al_tail(forms),
      [&]() -> AlVal {
        if (!(al_is_pair(f) && xat21_plist_p(f) && al_is_pair(al_tail(f)))) {
          return st;
        } else if (xat21_is(al_head(f), "trait") &&
          al_is_pair(al_nth(int64_t{1}, f)) &&
          xat21_name_p(al_head(al_nth(int64_t{1}, f)))) {
          return xat21_add_trait(st, f);
        } else if (xat21_is(al_head(f), "struct") ||
          xat21_is(al_head(f), "defstruct") ||
          xat21_is(al_head(f), "data") ||
          (xat21_is(al_head(f), "type") && (xat21_plen(f) == int64_t{3}))) {
          return xat21_add_type(st, f);
        } else if (xat21_def_head_p(al_head(f))) {
          return xat21_add_def(st, f);
        } else {
          return st;
        }
      }()
    );
  }
}

/// Second pass: impls.
[[nodiscard]] AlVal xat21_collect_b(auto forms, auto st) {
  if (al_is_null(forms)) {
    return al_put(st, int64_t{1}, al_reverse(al_at_c<1>(st)));
  } else {
    const auto f = al_head(forms);
    const auto ir = al_if(xat21_form_p(f, "impl"), [&]() { return xat21_parse_impl(f, al_at_c<0>(st)); }, [&]() { return nullptr; });
    return xat21_collect_b(
      al_tail(forms),
      al_if(al_is_null(ir), [&]() { return st; }, [&]() { return al_put(st, int64_t{1}, al_cons(ir, al_at_c<1>(st))); })
    );
  }
}

/// Declaration table of a flattened program.
[[nodiscard]] AlVal xat21_collect(auto forms) {
  return xat21_collect_nt(forms, AlMap{});
}

/// Declaration table of a flattened program whose 0-arity aliases named in `nts` are nominal newtypes: they keep
/// their own type key (never expanded to the base) and count as ground, so dispatch matches the compiler's.
[[nodiscard]] AlVal xat21_collect_nt(auto forms, auto nts) {
  return xat21_collect_b(
    forms,
    xat21_collect_a(forms, al_put(xat21_empty_st(), int64_t{9}, nts))
  );
}

/// Base of an inline-refined spelling: `(T pred)` and `(T b pred ...)` read as `T`; anything else unchanged.
[[nodiscard]] AlVal xat21_unrefine(auto ty) {
  if (!(al_is_pair(ty) &&
    xat21_plist_p(ty) &&
    xat21_name_p(al_head(ty)) &&
    al_is_pair(al_tail(ty)))) {
    return ty;
  } else if ((xat21_plen(ty) == int64_t{2}) &&
    al_is_pair(al_head(al_tail(ty))) &&
    xat21_name_p(al_head(al_head(al_tail(ty)))) &&
    (!xat21_type_head_p(al_head(al_head(al_tail(ty)))))) {
    return al_head(ty);
  } else if ((xat21_plen(ty) >= int64_t{3}) &&
    xat21_name_p(al_head(al_tail(ty))) &&
    al_is_pair(al_nth(int64_t{2}, ty))) {
    return al_head(ty);
  } else {
    return ty;
  }
}

/// Container and type-constructor heads, which never start a refinement.
[[nodiscard]] bool xat21_type_head_p(auto h) {
  const auto s = xat21_lc(h);
  return (al_equal(s, "list") ||
    al_equal(s, "vec") ||
    al_equal(s, "map") ||
    al_equal(s, "pvec") ||
    al_equal(s, "set") ||
    al_equal(s, "?") ||
    al_equal(s, "or") ||
    al_equal(s, "fn") ||
    al_equal(s, "dyn") ||
    al_equal(s, "record") ||
    al_equal(s, "tuple") ||
    al_equal(s, "values") ||
    al_equal(s, "pair") ||
    al_equal(s, "i64-vec") ||
    al_equal(s, "f64-vec") ||
    al_equal(s, "u8-vec") ||
    al_equal(s, "and"));
}

/// Normalize a type: expand 0-arity aliases (refined aliases to their base), recursively, with bounded fuel.
[[nodiscard]] AlVal xat21_norm_ty(auto ty, auto st, int64_t fuel) {
  if (fuel <= int64_t{0}) {
    return ty;
  } else if (xat21_name_p(ty)) {
    const auto a = al_map_get_or(al_at_c<4>(st), xat21_lc(ty), nullptr);
    if ((!al_is_null(a)) && al_is_null(al_at_c<1>(a)) && (!(al_has(al_at_c<9>(st), xat21_lc(ty))))) {
      return xat21_norm_ty(xat21_unrefine(al_at_c<2>(a)), st, al_fx_sub(fuel, int64_t{1}));
    } else {
      return ty;
    }
  } else if (al_is_pair(ty) &&
    xat21_plist_p(ty) &&
    xat21_name_p(al_head(ty)) &&
    al_has(al_at_c<4>(st), xat21_lc(al_head(ty))) &&
    (!(al_is_null(al_at_c<1>(al_get(al_at_c<4>(st), xat21_lc(al_head(ty)))))))) {
    const auto a = al_get(al_at_c<4>(st), xat21_lc(al_head(ty)));
    return xat21_norm_ty(
      xat21_subst_ty(
        xat21_unrefine(al_at_c<2>(a)),
        xat21_zip_sm(al_at_c<1>(a), al_tail(ty), AlMap{})
      ),
      st,
      al_fx_sub(fuel, int64_t{1})
    );
  } else if (al_is_pair(ty) && xat21_plist_p(ty) && (!(xat21_is(al_head(ty), "dyn")))) {
    return xat21_norm_list(ty, st, al_fx_sub(fuel, int64_t{1}), nullptr);
  } else {
    return ty;
  }
}

/// Normalize every element of a type list.
[[nodiscard]] AlVal xat21_norm_list(auto xs, auto st, int64_t fuel, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xat21_norm_list(
      al_tail(xs),
      st,
      fuel,
      al_cons(xat21_norm_ty(al_head(xs), st, fuel), acc)
    );
  }
}

/// Canonical key of a type after alias normalization.
[[nodiscard]] std::string xat21_ty_key(auto ty, auto st) {
  return xat21_lc(xat21_norm_ty(ty, st, int64_t{16}));
}

/// First symbol of a type that is a type variable in `tvs` (a map of lowercased names), or nil.
[[nodiscard]] AlVal xat21_ty_tvar(auto ty, auto tvs) {
  if (xat21_name_p(ty)) {
    if (al_has(tvs, xat21_lc(ty))) {
      return xat21_lc(ty);
    } else {
      return nullptr;
    }
  } else if (al_is_pair(ty)) {
    const auto a = xat21_ty_tvar(al_head(ty), tvs);
    if (al_is_null(a)) {
      return xat21_ty_tvar(al_tail(ty), tvs);
    } else {
      return a;
    }
  } else {
    return nullptr;
  }
}

/// Map of a list of lowercased names.
[[nodiscard]] AlVal xat21_set_of(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xat21_set_of(al_tail(xs), al_put(acc, al_head(xs), true));
  }
}

/// Substitute type variables (lowercased keys of `sm`) in a type.
[[nodiscard]] AlVal xat21_subst_ty(auto ty, auto sm) {
  if (xat21_name_p(ty)) {
    return al_map_get_or(sm, xat21_lc(ty), ty);
  } else if (al_is_pair(ty)) {
    return al_cons(xat21_subst_ty(al_head(ty), sm), xat21_subst_ty(al_tail(ty), sm));
  } else {
    return ty;
  }
}

/// Zip type parameters with arguments into a substitution map.
[[nodiscard]] AlVal xat21_zip_sm(auto ps, auto as, auto acc) {
  if (al_is_null(ps) || (!al_is_pair(as))) {
    return acc;
  } else {
    return xat21_zip_sm(al_tail(ps), al_tail(as), al_put(acc, al_head(ps), al_head(as)));
  }
}

/// D5 scan: the first of "dyn", "fn" or "any" a packed type mentions through its fields, elements, aliases and
/// nested declarations (bounded), or nil.
[[nodiscard]] AlVal xat21_ty_bad(auto ty, auto st, auto seen, int64_t fuel) {
  if (fuel <= int64_t{0}) {
    return "any";
  } else if (al_is_null(ty)) {
    return nullptr;
  } else if (xat21_name_p(ty)) {
    return xat21_name_bad(xat21_lc(ty), nullptr, st, seen, fuel);
  } else if (!al_is_pair(ty)) {
    return nullptr;
  } else if (xat21_is(al_head(ty), "dyn")) {
    return "dyn";
  } else if (xat21_is(al_head(ty), "fn")) {
    return "fn";
  } else if (xat21_name_p(al_head(ty)) &&
    (al_has(al_at_c<2>(st), xat21_lc(al_head(ty))) ||
      al_has(al_at_c<3>(st), xat21_lc(al_head(ty))) ||
      al_has(al_at_c<4>(st), xat21_lc(al_head(ty))))) {
    const auto a = xat21_list_bad(al_tail(ty), st, seen, fuel);
    if (al_is_null(a)) {
      return xat21_name_bad(xat21_lc(al_head(ty)), al_tail(ty), st, seen, fuel);
    } else {
      return a;
    }
  } else {
    return xat21_list_bad(ty, st, seen, fuel);
  }
}

/// D5 scan of a list of types.
[[nodiscard]] AlVal xat21_list_bad(auto xs, auto st, auto seen, int64_t fuel) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else {
    const auto a = xat21_ty_bad(al_head(xs), st, seen, al_fx_sub(fuel, int64_t{1}));
    if (al_is_null(a)) {
      return xat21_list_bad(al_tail(xs), st, seen, fuel);
    } else {
      return a;
    }
  }
}

/// D5 scan of a declared name applied to `args`: struct fields, data variant fields and alias targets.
[[nodiscard]] AlVal xat21_name_bad(std::string nlc, auto args, auto st, auto seen, int64_t fuel) {
  if (al_equal(nlc, "any")) {
    return "any";
  } else if (al_equal(nlc, "fn")) {
    return "fn";
  } else if (al_has(seen, nlc)) {
    return nullptr;
  } else if (al_has(al_at_c<2>(st), nlc)) {
    const auto s = al_get(al_at_c<2>(st), nlc);
    return xat21_list_bad(
      xat21_subst_ty(al_at_c<2>(s), xat21_zip_sm(al_at_c<1>(s), args, AlMap{})),
      st,
      al_put(seen, nlc, true),
      al_fx_sub(fuel, int64_t{1})
    );
  } else if (al_has(al_at_c<3>(st), nlc)) {
    const auto d = al_get(al_at_c<3>(st), nlc);
    return xat21_vars_bad(
      al_map_keys(al_at_c<2>(d)),
      al_at_c<2>(d),
      xat21_zip_sm(al_at_c<1>(d), args, AlMap{}),
      st,
      al_put(seen, nlc, true),
      al_fx_sub(fuel, int64_t{1})
    );
  } else if (al_has(al_at_c<4>(st), nlc)) {
    const auto a = al_get(al_at_c<4>(st), nlc);
    return xat21_ty_bad(
      xat21_subst_ty(
        xat21_unrefine(al_at_c<2>(a)),
        xat21_zip_sm(al_at_c<1>(a), args, AlMap{})
      ),
      st,
      al_put(seen, nlc, true),
      al_fx_sub(fuel, int64_t{1})
    );
  } else {
    return nullptr;
  }
}

/// D5 scan of data variants.
[[nodiscard]] AlVal xat21_vars_bad(auto ks, auto vm, auto sm, auto st, auto seen, int64_t fuel) {
  if (al_is_null(ks)) {
    return nullptr;
  } else {
    const auto a = xat21_list_bad(xat21_subst_ty(al_get(vm, al_head(ks)), sm), st, seen, fuel);
    if (al_is_null(a)) {
      return xat21_vars_bad(al_tail(ks), vm, sm, st, seen, fuel);
    } else {
      return a;
    }
  }
}

/// Supertrait closure of a trait in depth-first pre-order with first-visit de-duplication (Wave-T18 B8).
[[nodiscard]] AlVal xat21_closure(auto stk, auto st, auto acc) {
  if (al_is_null(stk)) {
    return al_reverse(acc);
  } else if (xat21_smem_p(al_head(stk), acc)) {
    return xat21_closure(al_tail(stk), st, acc);
  } else {
    const auto tr = al_map_get_or(al_at_c<0>(st), al_head(stk), nullptr);
    return xat21_closure(
      xat21_app(
        al_if(al_is_null(tr), [&]() { return nullptr; }, [&]() { return al_at_c<3>(tr); }),
        al_tail(stk)
      ),
      st,
      al_cons(al_head(stk), acc)
    );
  }
}

/// Associated-type names of a trait closure, in walk order.
[[nodiscard]] AlVal xat21_closure_assocs(auto tls, auto st, auto acc) {
  if (al_is_null(tls)) {
    return al_reverse(acc);
  } else {
    const auto tr = al_map_get_or(al_at_c<0>(st), al_head(tls), nullptr);
    return xat21_closure_assocs(
      al_tail(tls),
      st,
      al_if(al_is_null(tr), [&]() { return acc; }, [&]() { return xat21_app(al_reverse(al_at_c<5>(tr)), acc); })
    );
  }
}

/// Parse a dyn spec `T` or `(T E ... (= (A) Ty) ...)` into `(vec trait-lc effects assoc-map)`.
[[nodiscard]] AlVal xat21_spec(auto spec) {
  if (al_is_pair(spec)) {
    return std::vector<AlVal>{
      xat21_lc(al_head(spec)),
      xat21_spec_effs(al_tail(spec), nullptr),
      xat21_spec_assocs(al_tail(spec), AlMap{}),
    };
  } else {
    return std::vector<AlVal>{xat21_lc(spec), nullptr, AlMap{}};
  }
}

/// Effect arguments of a dyn spec tail, one per effect parameter and kept raw: every tail element that is not an
/// associated-type binding `(= (A) T)`, so a nested effect list such as `((!fs))` is never dropped.
[[nodiscard]] AlVal xat21_spec_effs(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(xs)) && xat21_is(al_head(al_head(xs)), "=")) {
    return xat21_spec_effs(al_tail(xs), acc);
  } else {
    return xat21_spec_effs(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Concrete effect names the variance filter understands (`!pure` included).
[[nodiscard]] bool xat21_known_effect_p(std::string s) {
  return (al_equal(s, "!pure") ||
    al_equal(s, "!io") ||
    al_equal(s, "!fs") ||
    al_equal(s, "!fs-ro") ||
    al_equal(s, "!fs-rw") ||
    al_equal(s, "!net") ||
    al_equal(s, "!exec") ||
    al_equal(s, "!actors") ||
    al_equal(s, "!jit") ||
    al_equal(s, "!try") ||
    al_equal(s, "!dyn") ||
    al_equal(s, "!ffi"));
}

/// True when an effect argument is provably `!pure`: absent, or (nested lists of) `!pure` only. An effect variable,
/// an unknown name or any other shape is not provably pure, so the variance filter then excludes nothing.
[[nodiscard]] bool xat21_provably_pure_p(auto x) {
  if (al_is_null(x)) {
    return true;
  } else if (xat21_name_p(x)) {
    return al_equal(xat21_lc(x), "!pure");
  } else if (al_is_str(x)) {
    return al_equal(x, "!pure");
  } else if (al_is_pair(x)) {
    return (xat21_provably_pure_p(al_head(x)) && xat21_provably_pure_p(al_tail(x)));
  } else {
    return false;
  }
}

/// True when an impl effect argument names a concrete non-pure effect (anywhere in a nested list).
[[nodiscard]] bool xat21_concrete_effect_p(auto x) {
  if (al_is_null(x)) {
    return false;
  } else if (xat21_name_p(x)) {
    return (xat21_known_effect_p(xat21_lc(x)) && (!(al_equal(xat21_lc(x), "!pure"))));
  } else if (al_is_pair(x)) {
    return (xat21_concrete_effect_p(al_head(x)) || xat21_concrete_effect_p(al_tail(x)));
  } else {
    return false;
  }
}

/// Associated-type bindings `(= (A) Ty)` of a dyn spec tail.
[[nodiscard]] AlVal xat21_spec_assocs(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else if (al_is_pair(al_head(xs)) &&
    xat21_is(al_head(al_head(xs)), "=") &&
    (xat21_plen(al_head(xs)) == int64_t{3})) {
    const auto a = al_nth(int64_t{1}, al_head(xs));
    return xat21_spec_assocs(
      al_tail(xs),
      al_put(acc, xat21_lc(al_if(al_is_pair(a), [&]() { return al_head(a); }, [&]() { return a; })), al_nth(int64_t{2}, al_head(xs)))
    );
  } else {
    return xat21_spec_assocs(al_tail(xs), acc);
  }
}

/// Canonical associated-type key of a binding map over a trait's closure assocs (declaration order).
[[nodiscard]] std::string xat21_akey(auto names, auto am, auto st, std::string acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xat21_akey(
      al_tail(names),
      am,
      st,
      (al_has(am, al_head(names)) ? al_str(al_cat(acc, ";", al_head(names), "=", xat21_ty_key(al_get(am, al_head(names)), st))) : al_str(acc))
    );
  }
}

/// Group key `trait|assocs` of a parsed spec.
[[nodiscard]] std::string xat21_gkey(auto sp, auto st) {
  return al_cat(al_at_c<0>(sp), "|", xat21_akey(
    xat21_closure_assocs(xat21_closure(al_list(al_at_c<0>(sp)), st, nullptr), st, nullptr),
    al_at_c<2>(sp),
    st,
    ""
  ));
}

/// Bind one name to a type (nil = unknown) in a scope map.
[[nodiscard]] AlVal xat21_env_bind(auto env, auto nm, auto ty) {
  if (xat21_name_p(nm)) {
    return al_put(env, xat21_lc(nm), al_list(ty));
  } else {
    return env;
  }
}

/// Type stored for a declared parameter or binder type: a `(vec 'tp a)` marker for a type variable in scope.
[[nodiscard]] AlVal xat21_decl_ty(auto ty, auto tvs) {
  if (al_is_null(ty)) {
    return nullptr;
  } else if (xat21_name_p(ty) && al_has(tvs, xat21_lc(ty))) {
    return std::vector<AlVal>{al_sym("tp"), xat21_lc(ty)};
  } else {
    return xat21_unrefine(ty);
  }
}

/// Scope of a parameter list.
[[nodiscard]] AlVal xat21_param_env(auto ps, auto env, auto tvs) {
  if (!al_is_pair(ps)) {
    return env;
  } else {
    const auto p = xat21_param(al_head(ps));
    return xat21_param_env(
      al_tail(ps),
      xat21_env_bind(env, al_head(p), xat21_decl_ty(al_tail(p), tvs)),
      tvs
    );
  }
}

/// Forget every variable a `match` pattern binds, typing `(: v T)` binders with `T` and skipping constructor heads.
[[nodiscard]] AlVal xat21_pat_env(auto pat, auto env, auto tvs, auto st) {
  if (al_is_pair(pat) &&
    xat21_is(al_head(pat), ":") &&
    (xat21_plen(pat) == int64_t{3}) &&
    xat21_name_p(al_nth(int64_t{1}, pat))) {
    return xat21_env_bind(
      env,
      al_nth(int64_t{1}, pat),
      xat21_decl_ty(al_nth(int64_t{2}, pat), tvs)
    );
  } else if (al_is_pair(pat) && xat21_is(al_head(pat), "quote")) {
    return env;
  } else if (al_is_pair(pat) && xat21_name_p(al_head(pat))) {
    return xat21_pat_list_env(al_tail(pat), env, tvs, st);
  } else if (al_is_pair(pat)) {
    return xat21_pat_env(al_tail(pat), xat21_pat_env(al_head(pat), env, tvs, st), tvs, st);
  } else if (xat21_name_p(pat) &&
    (!(al_equal(xat21_lc(pat), "_"))) &&
    (!(al_has(al_at_c<7>(st), xat21_lc(pat))))) {
    return xat21_env_bind(env, pat, nullptr);
  } else {
    return env;
  }
}

/// Bind variables across sub-patterns of a compound `match` pattern.
[[nodiscard]] AlVal xat21_pat_list_env(auto ps, auto env, auto tvs, auto st) {
  if (!al_is_pair(ps)) {
    return env;
  } else {
    return xat21_pat_list_env(al_tail(ps), xat21_pat_env(al_head(ps), env, tvs, st), tvs, st);
  }
}

/// Bind every name of an `mv-let` / `bind` binder list (with optional `(: v T)` or `(v T)` annotations).
[[nodiscard]] AlVal xat21_vars_env(auto vs, auto env, auto tvs) {
  if (!al_is_pair(vs)) {
    return env;
  } else if (al_is_pair(al_head(vs)) &&
    xat21_is(al_head(al_head(vs)), ":") &&
    (xat21_plen(al_head(vs)) == int64_t{3}) &&
    xat21_name_p(al_nth(int64_t{1}, al_head(vs)))) {
    return xat21_vars_env(
      al_tail(vs),
      xat21_env_bind(
        env,
        al_nth(int64_t{1}, al_head(vs)),
        xat21_decl_ty(al_nth(int64_t{2}, al_head(vs)), tvs)
      ),
      tvs
    );
  } else if (al_is_pair(al_head(vs)) &&
    xat21_name_p(al_head(al_head(vs))) &&
    al_is_pair(al_tail(al_head(vs)))) {
    return xat21_vars_env(
      al_tail(vs),
      xat21_env_bind(
        env,
        al_head(al_head(vs)),
        xat21_decl_ty(al_head(al_tail(al_head(vs))), tvs)
      ),
      tvs
    );
  } else if (xat21_name_p(al_head(vs))) {
    return xat21_vars_env(al_tail(vs), xat21_env_bind(env, al_head(vs), nullptr), tvs);
  } else {
    return xat21_vars_env(al_tail(vs), env, tvs);
  }
}

/// Element type of a `(list T)`, `(vec T)` or `(pvec T)` type, or nil.
[[nodiscard]] AlVal xat21_elem_ty(auto ty) {
  if (al_is_pair(ty) &&
    (xat21_plen(ty) == int64_t{2}) &&
    (xat21_is(al_head(ty), "list") ||
      xat21_is(al_head(ty), "vec") ||
      xat21_is(al_head(ty), "pvec"))) {
    return al_head(al_tail(ty));
  } else {
    return nullptr;
  }
}

/// Infer type parameters of a generic constructor from argument types: `(S T1 ...)`, or a `(vec 'tp a)` marker
/// naming the first parameter left unresolved.
[[nodiscard]] AlVal xat21_gen_app(auto nm, auto tps, auto ftys, auto args, auto env, auto cx) {
  const auto sm = xat21_infer_tps(ftys, args, env, cx, AlMap{});
  return xat21_gen_app_loop(nm, tps, sm, nullptr);
}

/// Build the instance type or the unresolved marker.
[[nodiscard]] AlVal xat21_gen_app_loop(auto nm, auto tps, auto sm, auto acc) {
  if (al_is_null(tps)) {
    return al_cons(nm, al_reverse(acc));
  } else if (al_has(sm, al_head(tps))) {
    return xat21_gen_app_loop(nm, al_tail(tps), sm, al_cons(al_get(sm, al_head(tps)), acc));
  } else {
    return std::vector<AlVal>{al_sym("tp-unres"), al_head(tps)};
  }
}

/// Bind a field type that is exactly a type parameter to the argument's concrete type.
[[nodiscard]] AlVal xat21_infer_tps(auto ftys, auto args, auto env, auto cx, auto sm) {
  if ((!al_is_pair(ftys)) || (!al_is_pair(args))) {
    return sm;
  } else {
    const auto at1 = xat21_tyof(al_head(args), env, cx);
    return xat21_infer_tps(
      al_tail(ftys),
      al_tail(args),
      env,
      cx,
      [&]() -> AlVal {
        if (xat21_name_p(al_head(ftys)) &&
          (!al_is_null(at1)) &&
          (!al_is_vec(at1)) &&
          (!(al_has(sm, xat21_lc(al_head(ftys)))))) {
          return al_put(sm, xat21_lc(al_head(ftys)), at1);
        } else {
          return sm;
        }
      }()
    );
  }
}

/// Static type of an expression, nil when unknown, or a `(vec 'tp a)` marker for a type variable.
[[nodiscard]] AlVal xat21_tyof(auto e, auto env, auto cx) {
  const auto st = al_at_c<0>(cx);
  if (al_truthy(integerp(e))) {
    return al_sym("i64");
  } else if (al_is_str(e)) {
    return al_sym("str");
  } else if (al_eq(e, true)) {
    return al_sym("bool");
  } else if (xat21_name_p(e)) {
    const auto b = al_map_get_or(env, xat21_lc(e), nullptr);
    if (!al_is_null(b)) {
      return al_head(b);
    } else if (al_has(al_at_c<7>(st), xat21_lc(e))) {
      return xat21_ctor_ty(xat21_lc(e), nullptr, env, cx);
    } else {
      return nullptr;
    }
  } else if (!(al_is_pair(e) && xat21_plist_p(e) && xat21_name_p(al_head(e)))) {
    return nullptr;
  } else {
    return xat21_tyof_call(e, env, cx);
  }
}

/// Static type of a call form (see `xat21-tyof`).
[[nodiscard]] AlVal xat21_tyof_call(auto e, auto env, auto cx) {
  const auto st = al_at_c<0>(cx);
  const auto h = xat21_lc(al_head(e));
  const auto lhs = al_if(xat21_special_head_p(al_head(e)), [&]() { return nullptr; }, [&]() { return al_map_get_or(env, h, nullptr); });
  if (!al_is_null(lhs)) {
    return nullptr;
  } else if (al_equal(h, "pack-dyn") && al_is_pair(al_tail(e))) {
    return al_list(al_sym("dyn"), al_head(al_tail(e)));
  } else if (al_has(al_at_c<5>(st), h)) {
    const auto d = al_get(al_at_c<5>(st), h);
    if (al_is_null(al_at_c<3>(d)) ||
      (!(al_is_null(xat21_ty_tvar(al_at_c<3>(d), xat21_set_of(al_at_c<1>(d), AlMap{})))))) {
      return nullptr;
    } else {
      return xat21_unrefine(al_at_c<3>(d));
    }
  } else if (al_has(al_at_c<6>(st), h)) {
    const auto s = al_get(al_at_c<2>(st), al_get(al_at_c<6>(st), h));
    if (al_is_null(al_at_c<1>(s))) {
      return al_at_c<0>(s);
    } else {
      return xat21_gen_app(al_at_c<0>(s), al_at_c<1>(s), al_at_c<2>(s), al_tail(e), env, cx);
    }
  } else if (al_has(al_at_c<7>(st), h)) {
    return xat21_ctor_ty(h, al_tail(e), env, cx);
  } else if (al_equal(h, "car") || al_equal(h, "first")) {
    return xat21_elem_ty(xat21_tyof(al_nth(int64_t{1}, e), env, cx));
  } else if (al_equal(h, "nth")) {
    return xat21_elem_ty(xat21_tyof(al_nth(int64_t{2}, e), env, cx));
  } else if (al_equal(h, "cdr")) {
    const auto t1 = xat21_tyof(al_nth(int64_t{1}, e), env, cx);
    if (al_is_null(xat21_elem_ty(t1))) {
      return nullptr;
    } else {
      return t1;
    }
  } else if (al_equal(h, "progn")) {
    return xat21_tyof(xat21_last(al_tail(e)), env, cx);
  } else if ((al_equal(h, "let") || al_equal(h, "let*")) && al_is_pair(al_tail(e))) {
    return xat21_tyof(
      xat21_last(al_tail(al_tail(e))),
      al_head(xat21_binds_env(al_head(al_tail(e)), env, cx, al_equal(h, "let*"), nullptr)),
      cx
    );
  } else if (al_equal(h, "if") && (xat21_plen(e) == int64_t{4})) {
    const auto a = xat21_tyof(al_nth(int64_t{2}, e), env, cx);
    const auto b = xat21_tyof(al_nth(int64_t{3}, e), env, cx);
    if ((!al_is_null(a)) &&
      (!al_is_vec(a)) &&
      (!al_is_null(b)) &&
      al_equal(xat21_ty_key(a, st), xat21_ty_key(b, st))) {
      return a;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Last element of a proper list.
[[nodiscard]] AlVal xat21_last(auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_is_null(al_tail(xs))) {
    return al_head(xs);
  } else {
    return xat21_last(al_tail(xs));
  }
}

/// Type of a data constructor application (generic data types infer their parameters).
[[nodiscard]] AlVal xat21_ctor_ty(std::string clc, auto args, auto env, auto cx) {
  const auto st = al_at_c<0>(cx);
  const auto d = al_get(al_at_c<3>(st), al_get(al_at_c<7>(st), clc));
  if (al_is_null(al_at_c<1>(d))) {
    return al_at_c<0>(d);
  } else {
    return xat21_gen_app(al_at_c<0>(d), al_at_c<1>(d), al_get(al_at_c<2>(d), clc), args, env, cx);
  }
}

/// Extend a scope with `let` bindings; `seq` threads earlier binders into later initializers (`let*`).
/// Returns `(cons env' inner-env-for-inits)` where the second is unused by callers that walk separately.
[[nodiscard]] AlVal xat21_binds_env(auto bs, auto env, auto cx, auto seq, auto acc) {
  if (!al_is_pair(bs)) {
    return al_cons(xat21_bind_all(al_reverse(acc), env), nullptr);
  } else {
    const auto b = al_head(bs);
    const auto nm = [&]() -> AlVal {
      if (al_is_pair(b) && al_is_pair(al_head(b))) {
        return al_head(al_head(b));
      } else if (al_is_pair(b)) {
        return al_head(b);
      } else {
        return b;
      }
    }();
    const auto dty = al_if((al_is_pair(b) && al_is_pair(al_head(b)) && al_is_pair(al_tail(al_head(b)))), [&]() { return al_head(al_tail(al_head(b))); }, [&]() { return nullptr; });
    const auto src_env = al_if(al_truthy(seq), [&]() { return xat21_bind_all(al_reverse(acc), env); }, [&]() { return env; });
    const auto ty = [&]() -> AlVal {
      if (al_is_null(dty)) {
        if (al_is_pair(b) && al_is_pair(al_tail(b))) {
          return xat21_tyof(al_nth(int64_t{1}, b), src_env, cx);
        } else {
          return nullptr;
        }
      } else {
        return xat21_decl_ty(dty, al_at_c<2>(cx));
      }
    }();
    return xat21_binds_env(al_tail(bs), env, cx, seq, al_cons(al_cons(nm, ty), acc));
  }
}

/// Apply `(name . type)` pairs to a scope in order.
[[nodiscard]] AlVal xat21_bind_all(auto ps, auto env) {
  if (al_is_null(ps)) {
    return env;
  } else {
    return xat21_bind_all(
      al_tail(ps),
      xat21_env_bind(env, al_head(al_head(ps)), al_tail(al_head(ps)))
    );
  }
}

/// Walk a list of expressions under one scope.
[[nodiscard]] AlVal xat21_walk_list(auto es, auto env, auto cx, auto acc, auto out) {
  if (al_is_null(es)) {
    return al_cons(al_reverse(out), acc);
  } else if (!al_is_pair(es)) {
    return al_cons(xat21_app(al_reverse(out), es), acc);
  } else {
    const auto r = xat21_walk(al_head(es), env, cx, acc);
    return xat21_walk_list(al_tail(es), env, cx, al_tail(r), al_cons(al_head(r), out));
  }
}

/// Walk `let` / `let*` / `par-let`: initializers in the outer (or threaded) scope, bodies in the extended one.
[[nodiscard]] AlVal xat21_walk_let(auto e, auto env, auto cx, auto acc) {
  const auto seq = xat21_is(al_head(e), "let*");
  const auto be = xat21_binds_env(al_head(al_tail(e)), env, cx, seq, nullptr);
  const auto ri = xat21_walk_binds(al_head(al_tail(e)), env, cx, acc, seq, nullptr);
  const auto rb = xat21_walk_list(al_tail(al_tail(e)), al_head(be), cx, al_tail(ri), nullptr);
  return al_cons(al_cons(al_head(e), al_cons(al_head(ri), al_head(rb))), al_tail(rb));
}

/// Walk binding initializers, threading the scope for `let*`.
[[nodiscard]] AlVal xat21_walk_binds(auto bs, auto env, auto cx, auto acc, auto seq, auto out) {
  if (!al_is_pair(bs)) {
    return al_cons(al_reverse(out), acc);
  } else {
    const auto b = al_head(bs);
    if (al_is_pair(b) && al_is_pair(al_tail(b))) {
      const auto r = xat21_walk(al_nth(int64_t{1}, b), env, cx, acc);
      const auto env2 = al_if(al_truthy(seq), [&]() { return al_head(xat21_binds_env(al_list(b), env, cx, nullptr, nullptr)); }, [&]() { return env; });
      return xat21_walk_binds(
        al_tail(bs),
        env2,
        cx,
        al_tail(r),
        seq,
        al_cons(al_cons(al_head(b), al_cons(al_head(r), al_tail(al_tail(b)))), out)
      );
    } else {
      return xat21_walk_binds(al_tail(bs), env, cx, acc, seq, al_cons(b, out));
    }
  }
}

/// Walk `mv-let` / `bind`: `(head (vars) init body...)`, vars unknown-typed in the body.
[[nodiscard]] AlVal xat21_walk_mv(auto e, auto env, auto cx, auto acc) {
  const auto ri = xat21_walk(al_nth(int64_t{2}, e), env, cx, acc);
  const auto env2 = xat21_vars_env(al_nth(int64_t{1}, e), env, al_at_c<2>(cx));
  const auto rb = xat21_walk_list(al_tail(al_tail(al_tail(e))), env2, cx, al_tail(ri), nullptr);
  return al_cons(al_cons(al_head(e), al_cons(al_nth(int64_t{1}, e), al_cons(al_head(ri), al_head(rb)))), al_tail(rb));
}

/// Walk `lambda`: typed or untyped parameters shadow the enclosing scope.
[[nodiscard]] AlVal xat21_walk_lambda(auto e, auto env, auto cx, auto acc) {
  const auto penv = xat21_param_env(al_head(al_tail(e)), env, al_at_c<2>(cx));
  const auto rp = xat21_walk_params(al_head(al_tail(e)), penv, cx, acc, nullptr);
  const auto rb = xat21_walk_list(al_tail(al_tail(e)), penv, cx, al_tail(rp), nullptr);
  return al_cons(al_cons(al_head(e), al_cons(al_head(rp), al_head(rb))), al_tail(rb));
}

/// Walk the predicates of `(x T pred ...)` parameter specs (code under the parameter scope: a pack site may hide in
/// a parameter refinement), keeping names and types as written.
[[nodiscard]] AlVal xat21_walk_params(auto ps, auto env, auto cx, auto acc, auto out) {
  if (!al_is_pair(ps)) {
    return al_cons(xat21_app(al_reverse(out), ps), acc);
  } else if (al_is_pair(al_head(ps)) &&
    xat21_plist_p(al_head(ps)) &&
    (xat21_plen(al_head(ps)) >= int64_t{3})) {
    const auto r = xat21_walk_list(al_tail(al_tail(al_head(ps))), env, cx, acc, nullptr);
    return xat21_walk_params(
      al_tail(ps),
      env,
      cx,
      al_tail(r),
      al_cons(al_cons(al_head(al_head(ps)), al_cons(al_head(al_tail(al_head(ps))), al_head(r))), out)
    );
  } else {
    return xat21_walk_params(al_tail(ps), env, cx, acc, al_cons(al_head(ps), out));
  }
}

/// Walk `match`-family clauses: pattern variables shadow; `(: v T)` binders carry `T`.
[[nodiscard]] AlVal xat21_walk_clauses(auto cs, auto env, auto cx, auto acc, auto out) {
  if (!al_is_pair(cs)) {
    return al_cons(al_reverse(out), acc);
  } else if (!(al_is_pair(al_head(cs)) && xat21_plist_p(al_head(cs)))) {
    return xat21_walk_clauses(al_tail(cs), env, cx, acc, al_cons(al_head(cs), out));
  } else {
    const auto rb = xat21_walk_list(
      al_tail(al_head(cs)),
      xat21_pat_env(al_head(al_head(cs)), env, al_at_c<2>(cx), al_at_c<0>(cx)),
      cx,
      acc,
      nullptr
    );
    return xat21_walk_clauses(
      al_tail(cs),
      env,
      cx,
      al_tail(rb),
      al_cons(al_cons(al_head(al_head(cs)), al_head(rb)), out)
    );
  }
}

/// Walk `case` clauses: keys are data, bodies are code.
[[nodiscard]] AlVal xat21_walk_case(auto cs, auto env, auto cx, auto acc, auto out) {
  if (!al_is_pair(cs)) {
    return al_cons(al_reverse(out), acc);
  } else if (!al_is_pair(al_head(cs))) {
    return xat21_walk_case(al_tail(cs), env, cx, acc, al_cons(al_head(cs), out));
  } else {
    const auto rb = xat21_walk_list(al_tail(al_head(cs)), env, cx, acc, nullptr);
    return xat21_walk_case(
      al_tail(cs),
      env,
      cx,
      al_tail(rb),
      al_cons(al_cons(al_head(al_head(cs)), al_head(rb)), out)
    );
  }
}

/// Add a site or factor record to the accumulator.
[[nodiscard]] AlVal xat21_acc_site(auto acc, auto s) {
  return std::vector<AlVal>{al_cons(s, al_at_c<0>(acc)), al_at_c<1>(acc)};
}

[[nodiscard]] AlVal xat21_acc_factor(auto acc, auto f) {
  return std::vector<AlVal>{al_at_c<0>(acc), al_cons(f, al_at_c<1>(acc))};
}

/// Walk one expression.
[[nodiscard]] AlVal xat21_walk(auto e, auto env, auto cx, auto acc) {
  if (!(al_is_pair(e) && xat21_plist_p(e))) {
    return al_cons(e, acc);
  } else if (!xat21_name_p(al_head(e))) {
    return xat21_walk_list(e, env, cx, acc, nullptr);
  } else if (xat21_special_head_p(al_head(e))) {
    return xat21_walk_form(e, env, cx, acc);
  } else if (al_has(env, xat21_lc(al_head(e)))) {
    return xat21_walk_list(e, env, cx, acc, nullptr);
  } else {
    return xat21_walk_form(e, env, cx, acc);
  }
}

/// Special forms the compiler keeps special even when a local binder takes their name (a parameter named `let` or
/// `pack-dyn` does not turn `(let ...)` or `(pack-dyn ...)` into a call), so the walk never lets a binder shadow them.
[[nodiscard]] bool xat21_special_head_p(auto h) {
  const auto s = xat21_lc(h);
  return (al_equal(s, "quote") ||
    al_equal(s, "pack-dyn") ||
    al_equal(s, "let") ||
    al_equal(s, "let*") ||
    al_equal(s, "par-let") ||
    al_equal(s, "mv-let") ||
    al_equal(s, "bind") ||
    al_equal(s, "lambda") ||
    al_equal(s, "match") ||
    al_equal(s, "recv-match") ||
    al_equal(s, "case") ||
    al_equal(s, "progn") ||
    al_equal(s, "if") ||
    al_equal(s, "cond") ||
    al_equal(s, "and") ||
    al_equal(s, "or"));
}

/// Walk a form headed by a symbol that is not a local binder.
[[nodiscard]] AlVal xat21_walk_form(auto e, auto env, auto cx, auto acc) {
  const auto h = xat21_lc(al_head(e));
  if (al_equal(h, "quote")) {
    return al_cons(e, acc);
  } else if (al_equal(h, "pack-dyn") && (xat21_plen(e) == int64_t{3})) {
    return xat21_walk_pack(e, env, cx, acc);
  } else if ((al_equal(h, "let") || al_equal(h, "let*") || al_equal(h, "par-let")) &&
    (xat21_plen(e) >= int64_t{2}) &&
    xat21_plist_p(al_head(al_tail(e)))) {
    return xat21_walk_let(e, env, cx, acc);
  } else if ((al_equal(h, "mv-let") || al_equal(h, "bind")) && (xat21_plen(e) >= int64_t{3})) {
    return xat21_walk_mv(e, env, cx, acc);
  } else if (al_equal(h, "lambda") && (xat21_plen(e) >= int64_t{2})) {
    return xat21_walk_lambda(e, env, cx, acc);
  } else if ((al_equal(h, "match") || al_equal(h, "recv-match")) && (xat21_plen(e) >= int64_t{2})) {
    const auto rs = xat21_walk(al_head(al_tail(e)), env, cx, acc);
    const auto rc = xat21_walk_clauses(al_tail(al_tail(e)), env, cx, al_tail(rs), nullptr);
    return al_cons(al_cons(al_head(e), al_cons(al_head(rs), al_head(rc))), al_tail(rc));
  } else if (al_equal(h, "case") && (xat21_plen(e) >= int64_t{2})) {
    const auto rs = xat21_walk(al_head(al_tail(e)), env, cx, acc);
    const auto rc = xat21_walk_case(al_tail(al_tail(e)), env, cx, al_tail(rs), nullptr);
    return al_cons(al_cons(al_head(e), al_cons(al_head(rs), al_head(rc))), al_tail(rc));
  } else if (al_has(al_at_c<8>(al_at_c<0>(cx)), h) && al_is_pair(al_tail(e))) {
    const auto r = xat21_walk_list(
      al_tail(e),
      env,
      cx,
      xat21_acc_factor(
        acc,
        std::vector<AlVal>{
          al_at_c<1>(cx),
          al_get(al_at_c<8>(al_at_c<0>(cx)), h),
          xat21_tyof(al_head(al_tail(e)), env, cx),
        }
      ),
      nullptr
    );
    return al_cons(al_cons(al_head(e), al_head(r)), al_tail(r));
  } else {
    const auto r = xat21_walk_list(al_tail(e), env, cx, acc, nullptr);
    return al_cons(al_cons(al_head(e), al_head(r)), al_tail(r));
  }
}

/// Resolve one pack site: its group, kind (`conc` or `tparam`), concrete type key or type variable, or a
/// D1/D2/D5 diagnostic, and rewrite it through the table when the group is generated.
[[nodiscard]] AlVal xat21_walk_pack(auto e, auto env, auto cx, auto acc) {
  const auto st = al_at_c<0>(cx);
  const auto rx = xat21_walk(al_nth(int64_t{2}, e), env, cx, acc);
  const auto sp = xat21_spec(al_nth(int64_t{1}, e));
  const auto gk = xat21_gkey(sp, st);
  const auto ty = xat21_tyof(al_nth(int64_t{2}, e), env, cx);
  const auto site = xat21_site_of(e, sp, gk, ty, cx);
  const auto g = al_map_get_or(al_at_c<3>(cx), gk, nullptr);
  const auto out = [&]() -> AlVal {
    if (al_is_null(g) || (!al_is_null(al_at_c<5>(site)))) {
      return al_list(al_head(e), al_nth(int64_t{1}, e), al_head(rx));
    } else if (al_eq(al_at_c<2>(site), al_sym("tparam"))) {
      return al_list(al_at_c<2>(g), al_head(rx));
    } else {
      const auto c = al_map_get_or(al_at_c<1>(g), al_at_c<3>(site), nullptr);
      if (al_is_null(c)) {
        return al_list(al_head(e), al_nth(int64_t{1}, e), al_head(rx));
      } else {
        return al_list(c, al_head(rx));
      }
    }
  }();
  return al_cons(out, xat21_acc_site(al_tail(rx), site));
}

/// Site record `(vec group trait kind value ctx error type)`.
[[nodiscard]] AlVal xat21_site_of(auto e, auto sp, auto gk, auto ty, auto cx) {
  const auto st = al_at_c<0>(cx);
  const auto txt = al_cat("(pack-dyn ", al_format_sexp(al_nth(int64_t{1}, e)), " ...)");
  const auto ctx = al_at_c<1>(cx);
  const auto nty = al_if((al_is_null(ty) || al_is_vec(ty)), [&]() { return ty; }, [&]() { return xat21_norm_ty(ty, st, int64_t{16}); });
  const auto tv = al_if((al_is_null(nty) || al_is_vec(nty)), [&]() { return nullptr; }, [&]() { return xat21_ty_tvar(nty, al_at_c<2>(cx)); });
  if (al_is_null(nty)) {
    return std::vector<AlVal>{
      gk,
      al_at_c<0>(sp),
      al_sym("err"),
      nullptr,
      ctx,
      xat21_msg_d1(txt, ctx),
      nullptr,
      txt,
    };
  } else if (al_is_vec(nty) &&
    al_eq(al_at_c<0>(nty), al_sym("tp")) &&
    al_has(al_at_c<2>(cx), al_at_c<1>(nty))) {
    return std::vector<AlVal>{
      gk,
      al_at_c<0>(sp),
      al_sym("tparam"),
      al_at_c<1>(nty),
      ctx,
      nullptr,
      nullptr,
      txt,
    };
  } else if (al_is_vec(nty)) {
    return std::vector<AlVal>{
      gk,
      al_at_c<0>(sp),
      al_sym("err"),
      nullptr,
      ctx,
      xat21_msg_d2(txt, ctx, al_at_c<1>(nty)),
      nullptr,
      txt,
    };
  } else if (!al_is_null(tv)) {
    return std::vector<AlVal>{
      gk,
      al_at_c<0>(sp),
      al_sym("err"),
      nullptr,
      ctx,
      xat21_msg_d2(txt, ctx, tv),
      nullptr,
      txt,
    };
  } else if (!al_is_null(xat21_ty_bad_dyn(nty))) {
    return std::vector<AlVal>{
      gk,
      al_at_c<0>(sp),
      al_sym("err"),
      nullptr,
      ctx,
      xat21_msg_d5(al_at_c<0>(sp), xat21_lc(nty), "dyn"),
      nullptr,
      txt,
    };
  } else {
    return std::vector<AlVal>{
      gk,
      al_at_c<0>(sp),
      al_sym("conc"),
      xat21_lc(nty),
      ctx,
      nullptr,
      nty,
      txt,
    };
  }
}

/// True when a type mentions `(dyn ...)` syntactically (packing a dyn value).
[[nodiscard]] AlVal xat21_ty_bad_dyn(auto ty) {
  if (!al_is_pair(ty)) {
    return nullptr;
  } else if (xat21_is(al_head(ty), "dyn")) {
    return true;
  } else {
    return al_or(
      xat21_ty_bad_dyn(al_head(ty)),
      [&]() -> AlVal {
        return xat21_ty_bad_dyn(al_tail(ty));
      }
    );
  }
}

/// D1: the packed operand's concrete type is not statically determined.
[[nodiscard]] std::string xat21_msg_d1(std::string txt, std::string ctx) {
  return al_cat("Unmodelled dyn pack site: cannot determine the concrete type packed at ", txt, " in ", ctx);
}

/// D2: a type parameter is left unresolved (or the instance set has no match).
[[nodiscard]] std::string xat21_msg_d2(std::string txt, std::string ctx, std::string a) {
  return al_cat("Unmodelled dyn pack site: ", txt, " in ", ctx, " leaves type parameter ", a, " unresolved within the instance budget");
}

/// D3: a reached `(dyn T)` has an empty closed set.
[[nodiscard]] std::string xat21_msg_d3(std::string tn, std::string ctx) {
  return al_cat("Unmodelled dyn value: (dyn ", tn, ") has no pack site in the verified program (needed by ", ctx, ")");
}

/// D4: a packed type's method is impure.
[[nodiscard]] std::string xat21_msg_d4(std::string tn, std::string ty, std::string m) {
  return al_cat("Unmodelled dyn value: (dyn ", tn, ") packs ", ty, ", whose method ", m, " is impure");
}

/// D5: a packed type contains a dyn, fn or any value.
[[nodiscard]] std::string xat21_msg_d5(std::string tn, std::string ty, std::string what) {
  return al_cat("Unmodelled dyn value: (dyn ", tn, ") packs ", ty, ", which contains a ", what, " value");
}

/// D6: an exported trait in a partial program.
[[nodiscard]] std::string xat21_msg_d6(std::string tn) {
  return al_cat("Unmodelled dyn value: (dyn ", tn, ") is exported and the verified input is not a whole program, so its pack sites are not closed");
}

/// D7: a precompiled unit may pack the trait.
[[nodiscard]] std::string xat21_msg_d7(std::string tn, std::string u) {
  return al_cat("Unmodelled dyn value: (dyn ", tn, ") may be packed by precompiled unit ", u);
}

/// D8: recursion through a dispatcher without a measure on every member.
[[nodiscard]] std::string xat21_msg_d8(std::string f, std::string tn) {
  return al_cat("Unmodelled dyn recursion: ", f, " reaches itself through (dyn ", tn, ") with no termination measure");
}

/// D9: case-split budget or instance cap exceeded.
[[nodiscard]] std::string xat21_msg_d9(std::string tn, std::string ctx, int64_t n) {
  return al_cat("Unmodelled dyn value: (dyn ", tn, ") in ", ctx, " exceeds the closed-world budget (", al_str(n), " cases)");
}

/// Closed-world budgets: case splits per context (D9) and packed types per trait (instance fixpoint cap).
[[nodiscard]] int64_t xat21_split_cap() {
  return int64_t{256};
}

[[nodiscard]] int64_t xat21_inst_cap() {
  return int64_t{64};
}

/// Module information of the pre-flattening program: `(vec exported-traits module-names imports meta-forms)`,
/// exported traits as qualified lowercase `m/t` names.
[[nodiscard]] AlVal xat21_mod_info(auto forms, auto ex, auto mods, auto imps, auto metas) {
  if (!al_is_pair(forms)) {
    return std::vector<AlVal>{ex, mods, imps, metas};
  } else {
    const auto f = al_head(forms);
    if (xat21_form_p(f, "module") && al_is_pair(al_tail(f)) && xat21_name_p(al_head(al_tail(f)))) {
      const auto r = xat21_mod_info(al_tail(al_tail(f)), nullptr, nullptr, imps, metas);
      return xat21_mod_info(
        al_tail(forms),
        xat21_app(
          xat21_mod_exports(
            xat21_lc(al_head(al_tail(f))),
            al_tail(al_tail(f)),
            xat21_mod_traits(al_tail(al_tail(f)), nullptr)
          ),
          ex
        ),
        al_cons(xat21_lc(al_head(al_tail(f))), mods),
        al_at_c<2>(r),
        al_at_c<3>(r)
      );
    } else if (xat21_form_p(f, "import") && al_is_pair(al_tail(f)) && xat21_name_p(al_head(al_tail(f)))) {
      return xat21_mod_info(
        al_tail(forms),
        ex,
        mods,
        al_cons(xat21_lc(al_head(al_tail(f))), imps),
        metas
      );
    } else if (xat21_form_p(f, "__xa_impl_meta") || xat21_form_p(f, "__xa_impl_meta2")) {
      return xat21_mod_info(al_tail(forms), ex, mods, imps, al_cons(f, metas));
    } else {
      return xat21_mod_info(al_tail(forms), ex, mods, imps, metas);
    }
  }
}

/// Lowercased base names of the traits a module body declares.
[[nodiscard]] AlVal xat21_mod_traits(auto body, auto acc) {
  if (!al_is_pair(body)) {
    return acc;
  } else if (xat21_form_p(al_head(body), "trait") && al_is_pair(al_nth(int64_t{1}, al_head(body)))) {
    return xat21_mod_traits(
      al_tail(body),
      al_cons(xat21_lc(al_head(al_nth(int64_t{1}, al_head(body)))), acc)
    );
  } else {
    return xat21_mod_traits(al_tail(body), acc);
  }
}

/// Qualified names of the module's traits listed in its `(export ...)` clauses.
[[nodiscard]] AlVal xat21_mod_exports(std::string m, auto body, auto trs) {
  if (!al_is_pair(body)) {
    return nullptr;
  } else if (xat21_form_p(al_head(body), "export")) {
    return xat21_app(
      xat21_exp_hits(m, al_tail(al_head(body)), trs, nullptr),
      xat21_mod_exports(m, al_tail(body), trs)
    );
  } else {
    return xat21_mod_exports(m, al_tail(body), trs);
  }
}

/// Exported names that are traits of the module.
[[nodiscard]] AlVal xat21_exp_hits(std::string m, auto xs, auto trs, auto acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else if (xat21_name_p(al_head(xs)) && xat21_smem_p(xat21_lc(al_head(xs)), trs)) {
    return xat21_exp_hits(
      m,
      al_tail(xs),
      trs,
      al_cons(al_cat(m, "/", xat21_lc(al_head(xs))), al_cons(al_cat(m, "__", xat21_lc(al_head(xs))), acc))
    );
  } else {
    return xat21_exp_hits(m, al_tail(xs), trs, acc);
  }
}

/// True when the flattened program defines `main` or `xa-cli-main` (a whole program).
[[nodiscard]] bool xat21_whole_p(auto forms) {
  if (al_is_null(forms)) {
    return false;
  } else if (al_is_pair(al_head(forms)) &&
    xat21_def_head_p(al_head(al_head(forms))) &&
    al_is_pair(al_tail(al_head(forms))) &&
    (xat21_is(al_nth(int64_t{1}, al_head(forms)), "main") ||
      xat21_is(al_nth(int64_t{1}, al_head(forms)), "xa-cli-main"))) {
    return true;
  } else {
    return xat21_whole_p(al_tail(forms));
  }
}

/// Base name of a qualified trait name (`m/t` -> `t`).
[[nodiscard]] std::string xat21_base(std::string s) {
  const auto i = xat21_last_slash(s, int64_t{0}, int64_t{-1});
  if (i < int64_t{0}) {
    return s;
  } else {
    return al_sub(s, al_fx_add(i, int64_t{1}), al_len(s));
  }
}

/// Unit label of an impl metadata record: its first symbol or string, or `unknown`.
[[nodiscard]] std::string xat21_meta_unit(auto f) {
  if (al_is_pair(al_tail(f)) && al_is_str(al_head(al_tail(f)))) {
    return al_head(al_tail(f));
  } else if (al_is_pair(al_tail(f)) && xat21_name_p(al_head(al_tail(f)))) {
    return xat21_lc(al_head(al_tail(f)));
  } else {
    return "unknown";
  }
}

/// D7 (impl records): the first metadata record mentioning the trait's name.
[[nodiscard]] AlVal xat21_meta_hit(std::string tn, auto metas) {
  if (al_is_null(metas)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto ss = xat21_syms(al_head(metas));
    return (al_has(ss, tn) ||
      al_has(ss, xat21_base(tn)) ||
      xat21_str_mention_p(al_list(al_head(metas)), xat21_base(tn)));
  }())) {
    return xat21_meta_unit(al_head(metas));
  } else {
    return xat21_meta_hit(tn, al_tail(metas));
  }
}

/// True when a string literal in a tree mentions a name (impl records may carry names as strings).
[[nodiscard]] bool xat21_str_mention_p(auto stk, std::string nm) {
  if (al_is_null(stk)) {
    return false;
  } else if (al_is_pair(al_head(stk))) {
    return xat21_str_mention_p(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      nm
    );
  } else if (al_is_str(al_head(stk)) &&
    (al_string_find(al_string_downcase(al_head(stk)), nm, int64_t{0}) >= int64_t{0})) {
    return true;
  } else {
    return xat21_str_mention_p(al_tail(stk), nm);
  }
}

/// First import of a module the input does not define (a precompiled unit), or nil.
[[nodiscard]] AlVal xat21_ext_import(auto imps, auto mods) {
  if (al_is_null(imps)) {
    return nullptr;
  } else if (xat21_smem_p(al_head(imps), mods)) {
    return xat21_ext_import(al_tail(imps), mods);
  } else {
    return al_head(imps);
  }
}

/// D6 / D7 for one trait: nil when closed, else the diagnostic.
[[nodiscard]] AlVal xat21_closed_err(std::string tn, auto mi, auto whole) {
  const auto exported = xat21_smem_p(tn, al_at_c<0>(mi));
  const auto mh = xat21_meta_hit(tn, al_at_c<3>(mi));
  if (!al_is_null(mh)) {
    return xat21_msg_d7(tn, mh);
  } else if (al_truthy(exported) && (!al_truthy(whole))) {
    return xat21_msg_d6(tn);
  } else if (al_truthy(exported) && (!(al_is_null(xat21_ext_import(al_at_c<2>(mi), al_at_c<1>(mi)))))) {
    return xat21_msg_d7(tn, xat21_ext_import(al_at_c<2>(mi), al_at_c<1>(mi)));
  } else {
    return nullptr;
  }
}

/// Occurrences `(vec group trait ctx effects assoc-map)` of every `(dyn spec)` and `(pack-dyn spec ...)` in a tree.
[[nodiscard]] AlVal xat21_occ(auto stk, std::string ctx, auto st, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else if (!(al_is_pair(al_head(stk)) && xat21_plist_p(al_head(stk)))) {
    return xat21_occ(al_tail(stk), ctx, st, acc);
  } else if (xat21_is(al_head(al_head(stk)), "quote")) {
    return xat21_occ(al_tail(stk), ctx, st, acc);
  } else if ((xat21_is(al_head(al_head(stk)), "dyn") && (xat21_plen(al_head(stk)) == int64_t{2})) ||
    (xat21_is(al_head(al_head(stk)), "pack-dyn") && (xat21_plen(al_head(stk)) == int64_t{3}))) {
    const auto sp = xat21_spec(al_nth(int64_t{1}, al_head(stk)));
    return xat21_occ(
      xat21_app(al_tail(al_tail(al_head(stk))), al_tail(stk)),
      ctx,
      st,
      al_cons(std::vector<AlVal>{
        xat21_gkey(sp, st),
        al_at_c<0>(sp),
        ctx,
        al_at_c<1>(sp),
        al_at_c<2>(sp),
      }, acc)
    );
  } else {
    return xat21_occ(xat21_app(al_head(stk), al_tail(stk)), ctx, st, acc);
  }
}

/// True when a parameter list mentions a `dyn` type (a law quantifying over dyn keeps the Wave-T18 message).
[[nodiscard]] bool xat21_params_dyn_p(auto ps) {
  return (!(al_is_null(xat21_occ(al_list(ps), "", xat21_empty_st(), nullptr))));
}

/// Walk a def-like form `(head name params tail...)`: the tail is walked under the parameter scope.
[[nodiscard]] AlVal xat21_walk_def(auto f, auto st, std::string ctx, auto tvs, auto table, auto acc) {
  const auto cx = std::vector<AlVal>{st, ctx, tvs, table};
  const auto penv = xat21_param_env(al_nth(int64_t{2}, f), AlMap{}, tvs);
  const auto rp = xat21_walk_params(al_nth(int64_t{2}, f), penv, cx, acc, nullptr);
  const auto r = xat21_walk_list(al_tail(al_tail(al_tail(f))), penv, cx, al_tail(rp), nullptr);
  return al_cons(al_cons(al_head(f), al_cons(al_nth(int64_t{1}, f), al_cons(al_head(rp), al_head(r)))), al_tail(r));
}

/// Walk the defs of an impl body (type variables of a parameterized impl header in scope).
[[nodiscard]] AlVal xat21_walk_impl_items(auto its, auto st, std::string ctx, auto tvs, auto table, auto acc, auto out) {
  if (!al_is_pair(its)) {
    return al_cons(al_reverse(out), acc);
  } else if (al_is_pair(al_head(its)) &&
    xat21_def_head_p(al_head(al_head(its))) &&
    (xat21_plen(al_head(its)) >= int64_t{3})) {
    const auto r = xat21_walk_def(al_head(its), st, ctx, tvs, table, acc);
    return xat21_walk_impl_items(
      al_tail(its),
      st,
      ctx,
      tvs,
      table,
      al_tail(r),
      al_cons(al_head(r), out)
    );
  } else if (al_is_pair(al_head(its)) &&
    xat21_name_p(al_head(al_head(its))) &&
    al_is_pair(al_tail(al_head(its))) &&
    xat21_plist_p(al_head(al_tail(al_head(its))))) {
    const auto penv = xat21_param_env(al_head(al_tail(al_head(its))), AlMap{}, tvs);
    const auto rp = xat21_walk_params(
      al_head(al_tail(al_head(its))),
      penv,
      std::vector<AlVal>{st, ctx, tvs, table},
      acc,
      nullptr
    );
    const auto r = xat21_walk_list(
      al_tail(al_tail(al_head(its))),
      penv,
      std::vector<AlVal>{st, ctx, tvs, table},
      al_tail(rp),
      nullptr
    );
    return xat21_walk_impl_items(
      al_tail(its),
      st,
      ctx,
      tvs,
      table,
      al_tail(r),
      al_cons(al_cons(al_head(al_head(its)), al_cons(al_head(rp), al_head(r))), out)
    );
  } else {
    return xat21_walk_impl_items(
      al_tail(its),
      st,
      ctx,
      tvs,
      table,
      acc,
      al_cons(al_head(its), out)
    );
  }
}

/// Walk one impl form.
[[nodiscard]] AlVal xat21_walk_impl(auto f, auto st, auto table, auto acc) {
  const auto ir = xat21_parse_impl(f, al_at_c<0>(st));
  const auto conc = ((!al_is_null(ir)) && (!al_truthy(al_at_c<6>(ir))));
  const auto nhead = (al_truthy(conc) ? int64_t{2} : int64_t{3});
  const auto tvs = al_if((al_is_null(ir) || al_truthy(conc)), [&]() { return AlMap{}; }, [&]() { return xat21_set_of(xat21_hdr_tvs(al_nth(int64_t{1}, f), nullptr), AlMap{}); });
  const auto ctx = al_if(al_is_null(ir), [&]() { return "impl"; }, [&]() { return al_cat("impl ", al_at_c<0>(ir), " for ", al_at_c<2>(ir)); });
  const auto r = xat21_walk_impl_items(xat21_drop(f, nhead), st, ctx, tvs, table, acc, nullptr);
  return al_cons(xat21_app(xat21_take(f, nhead, nullptr), al_head(r)), al_tail(r));
}

/// First `n` elements of a list.
[[nodiscard]] AlVal xat21_take(auto xs, int64_t n, auto acc) {
  if ((n <= int64_t{0}) || (!al_is_pair(xs))) {
    return al_reverse(acc);
  } else {
    return xat21_take(al_tail(xs), al_fx_sub(n, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// List without its first `n` elements.
[[nodiscard]] AlVal xat21_drop(auto xs, int64_t n) {
  if ((n <= int64_t{0}) || (!al_is_pair(xs))) {
    return xs;
  } else {
    return xat21_drop(al_tail(xs), al_fx_sub(n, int64_t{1}));
  }
}

/// Walk the default methods of a trait (its type variable in scope).
[[nodiscard]] AlVal xat21_walk_trait(auto f, auto st, auto table, auto acc) {
  const auto hdr = al_nth(int64_t{1}, f);
  const auto tvs = xat21_set_of(al_list(xat21_lc(al_head(al_tail(hdr)))), AlMap{});
  const auto r = xat21_walk_impl_items(
    al_tail(al_tail(f)),
    st,
    al_cat("trait ", xat21_lc(al_head(hdr))),
    tvs,
    table,
    acc,
    nullptr
  );
  return al_cons(al_cons(al_head(f), al_cons(hdr, al_head(r))), al_tail(r));
}

/// Walk one top-level form: `(vec new-form acc skipped-p occurrences)`. Unreached effect-only defs are kept as
/// written (Wave-T18 scrubs them later) but their pack sites still join the closed set; a law over a dyn
/// parameter is kept so the Wave-T18 message reports it.
[[nodiscard]] AlVal xat21_walk_top(auto f, auto st, auto reach, auto table, auto acc) {
  if (!(al_is_pair(f) && xat21_plist_p(f) && xat21_name_p(al_head(f)))) {
    return std::vector<AlVal>{f, acc, nullptr, nullptr};
  } else if (xat21_def_head_p(al_head(f)) && (xat21_plen(f) >= int64_t{3})) {
    const auto nm = al_if(al_is_pair(al_nth(int64_t{1}, f)), [&]() { return al_head(al_nth(int64_t{1}, f)); }, [&]() { return al_nth(int64_t{1}, f); });
    const auto lc = xat21_lc(nm);
    const auto tvs = al_if(al_is_pair(al_nth(int64_t{1}, f)), [&]() { return xat21_set_of(xat21_hdr_tvs(al_tail(al_nth(int64_t{1}, f)), nullptr), AlMap{}); }, [&]() { return AlMap{}; });
    const auto r = xat21_walk_def(f, st, al_cat("defun ", lc), tvs, table, acc);
    const auto reached = (al_is_null(reach) || al_has(reach, lc));
    if (al_truthy(reached)) {
      return std::vector<AlVal>{
        al_head(r),
        al_tail(r),
        nullptr,
        xat21_occ(al_list(f), al_cat("defun ", lc), st, nullptr),
      };
    } else {
      return std::vector<AlVal>{
        f,
        std::vector<AlVal>{al_at_c<0>(al_tail(r)), al_at_c<1>(acc)},
        true,
        nullptr,
      };
    }
  } else if (xat21_is(al_head(f), "impl")) {
    const auto r = xat21_walk_impl(f, st, table, acc);
    const auto ir = xat21_parse_impl(f, al_at_c<0>(st));
    const auto ctx = al_if(al_is_null(ir), [&]() { return "impl"; }, [&]() { return al_cat("impl ", al_at_c<0>(ir), " for ", al_at_c<2>(ir)); });
    return std::vector<AlVal>{
      al_head(r),
      al_tail(r),
      nullptr,
      xat21_occ(al_list(f), ctx, st, nullptr),
    };
  } else if (xat21_is(al_head(f), "trait") &&
    al_is_pair(al_nth(int64_t{1}, f)) &&
    al_is_pair(al_tail(al_nth(int64_t{1}, f)))) {
    const auto r = xat21_walk_trait(f, st, table, acc);
    return std::vector<AlVal>{
      al_head(r),
      al_tail(r),
      nullptr,
      xat21_occ(
        al_list(f),
        al_cat("trait ", xat21_lc(al_head(al_nth(int64_t{1}, f)))),
        st,
        nullptr
      ),
    };
  } else if ((xat21_is(al_head(f), "law") ||
      xat21_is(al_head(f), "bidi-law") ||
      xat21_is(al_head(f), "verify-theorem")) &&
    (xat21_plen(f) >= int64_t{3})) {
    if (xat21_params_dyn_p(al_nth(int64_t{2}, f))) {
      return std::vector<AlVal>{f, acc, true, nullptr};
    } else {
      const auto r = xat21_walk_def(
        f,
        st,
        al_cat("law ", xat21_lc(al_nth(int64_t{1}, f))),
        AlMap{},
        table,
        acc
      );
      return std::vector<AlVal>{
        al_head(r),
        al_tail(r),
        nullptr,
        xat21_occ(al_list(f), al_cat("law ", xat21_lc(al_nth(int64_t{1}, f))), st, nullptr),
      };
    }
  } else if (xat21_is(al_head(f), "struct") ||
    xat21_is(al_head(f), "defstruct") ||
    xat21_is(al_head(f), "data") ||
    xat21_is(al_head(f), "type")) {
    const auto ctx = al_cat("type ", xat21_lc(al_if(al_is_pair(al_nth(int64_t{1}, f)), [&]() { return al_head(al_nth(int64_t{1}, f)); }, [&]() { return al_nth(int64_t{1}, f); })));
    const auto r = xat21_walk_list(
      al_tail(f),
      AlMap{},
      std::vector<AlVal>{st, ctx, AlMap{}, table},
      acc,
      nullptr
    );
    return std::vector<AlVal>{
      al_cons(al_head(f), al_head(r)),
      al_tail(r),
      nullptr,
      xat21_occ(al_list(f), ctx, st, nullptr),
    };
  } else {
    const auto r = xat21_walk(f, AlMap{}, std::vector<AlVal>{st, "top-level", AlMap{}, table}, acc);
    return std::vector<AlVal>{
      al_head(r),
      al_tail(r),
      nullptr,
      xat21_occ(al_list(f), "top-level", st, nullptr),
    };
  }
}

/// Walk every form: `(vec new-forms acc skipped-flags occurrences)` in source order.
[[nodiscard]] AlVal xat21_walk_all(auto forms, auto st, auto reach, auto table, auto acc, auto out, auto skips, auto occs) {
  if (al_is_null(forms)) {
    return std::vector<AlVal>{al_reverse(out), acc, al_reverse(skips), occs};
  } else {
    const auto r = xat21_walk_top(al_head(forms), st, reach, table, acc);
    return xat21_walk_all(
      al_tail(forms),
      st,
      reach,
      table,
      al_at_c<1>(r),
      al_cons(al_at_c<0>(r), out),
      al_cons(al_at_c<2>(r), skips),
      xat21_app(al_reverse(al_at_c<3>(r)), occs)
    );
  }
}

/// Replace every `(dyn spec)` outside quoted data by its generated ADT name (groups absent from the table stay).
[[nodiscard]] AlVal xat21_rw_dyn(auto e, auto st, auto table) {
  if (!al_is_pair(e)) {
    return e;
  } else if (!xat21_plist_p(e)) {
    return e;
  } else if (xat21_is(al_head(e), "quote")) {
    return e;
  } else if (xat21_is(al_head(e), "dyn") && (xat21_plen(e) == int64_t{2})) {
    const auto g = al_map_get_or(table, xat21_gkey(xat21_spec(al_nth(int64_t{1}, e)), st), nullptr);
    if (al_is_null(g)) {
      return e;
    } else {
      return al_at_c<0>(g);
    }
  } else {
    return xat21_rw_dyn_list(e, st, table, nullptr);
  }
}

/// `xat21-rw-dyn` over a list.
[[nodiscard]] AlVal xat21_rw_dyn_list(auto xs, auto st, auto table, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xat21_rw_dyn_list(
      al_tail(xs),
      st,
      table,
      al_cons(xat21_rw_dyn(al_head(xs), st, table), acc)
    );
  }
}

/// Groups of reached occurrences: group key -> `(vec trait first-ctx effect-lists assoc-map)`.
[[nodiscard]] AlVal xat21_groups(auto occs, auto acc) {
  if (al_is_null(occs)) {
    return acc;
  } else {
    const auto o = al_head(occs);
    const auto g = al_map_get_or(acc, al_at_c<0>(o), nullptr);
    return xat21_groups(
      al_tail(occs),
      al_put(acc, al_at_c<0>(o), [&]() -> AlVal {
        if (al_is_null(g)) {
          return std::vector<AlVal>{al_at_c<1>(o), al_at_c<2>(o), al_list(al_at_c<3>(o)), al_at_c<4>(o)};
        } else {
          return std::vector<AlVal>{
            al_at_c<0>(g),
            al_at_c<1>(g),
            al_cons(al_at_c<3>(o), al_at_c<2>(g)),
            al_at_c<3>(g),
          };
        }
      }())
    );
  }
}

/// Concrete impls of a trait (`pimpl` false), in source order.
[[nodiscard]] AlVal xat21_impls_of(std::string tn, auto irs, auto acc) {
  if (al_is_null(irs)) {
    return al_reverse(acc);
  } else if (al_equal(al_at_c<0>(al_head(irs)), tn) && (!al_truthy(al_at_c<6>(al_head(irs))))) {
    return xat21_impls_of(tn, al_tail(irs), al_cons(al_head(irs), acc));
  } else {
    return xat21_impls_of(tn, al_tail(irs), acc);
  }
}

/// True when a trait has a parameterized impl.
[[nodiscard]] bool xat21_has_pimpl_p(std::string tn, auto irs) {
  if (al_is_null(irs)) {
    return false;
  } else if (al_equal(al_at_c<0>(al_head(irs)), tn) && al_truthy(al_at_c<6>(al_head(irs)))) {
    return true;
  } else {
    return xat21_has_pimpl_p(tn, al_tail(irs));
  }
}

/// One-way match of a parameterized impl type pattern against a concrete type: a substitution map or nil.
[[nodiscard]] AlVal xat21_pat_match(auto pat, auto ty, auto tvs, auto sm) {
  if (al_is_null(sm)) {
    return nullptr;
  } else if (xat21_name_p(pat) && al_has(tvs, xat21_lc(pat))) {
    const auto b = al_map_get_or(sm, xat21_lc(pat), nullptr);
    if (al_is_null(b)) {
      return al_put(sm, xat21_lc(pat), ty);
    } else if (al_equal(xat21_lc(b), xat21_lc(ty))) {
      return sm;
    } else {
      return nullptr;
    }
  } else if (al_is_pair(pat) && al_is_pair(ty)) {
    return xat21_pat_match(
      al_tail(pat),
      al_tail(ty),
      tvs,
      xat21_pat_match(al_head(pat), al_head(ty), tvs, sm)
    );
  } else if (al_is_null(pat) && al_is_null(ty)) {
    return sm;
  } else if (xat21_name_p(pat) && xat21_name_p(ty) && al_equal(xat21_lc(pat), xat21_lc(ty))) {
    return sm;
  } else {
    return nullptr;
  }
}

/// Impl serving trait `tn` at concrete type `ty` (key `ck`): an exact concrete impl, else a matching
/// parameterized impl (its instance), else nil.
[[nodiscard]] AlVal xat21_find_impl(std::string tn, std::string ck, auto ty, auto st, auto irs) {
  if (al_is_null(irs)) {
    return nullptr;
  } else if (!(al_equal(al_at_c<0>(al_head(irs)), tn))) {
    return xat21_find_impl(tn, ck, ty, st, al_tail(irs));
  } else if ((!al_truthy(al_at_c<6>(al_head(irs)))) &&
    al_equal(xat21_ty_key(al_at_c<1>(al_head(irs)), st), ck)) {
    return al_head(irs);
  } else if (al_truthy(al_at_c<6>(al_head(irs))) &&
    (!(al_is_null(xat21_pat_match(
      al_at_c<1>(al_head(irs)),
      ty,
      xat21_set_of(
        xat21_hdr_tvs(al_nth(int64_t{1}, al_at_c<7>(al_head(irs))), nullptr),
        AlMap{}
      ),
      al_put(AlMap{}, "", true)
    ))))) {
    return al_head(irs);
  } else {
    return xat21_find_impl(tn, ck, ty, st, al_tail(irs));
  }
}

/// Associated-type filter (O-M2): drop an impl only when one of its bindings provably differs from the group's.
[[nodiscard]] bool xat21_assoc_ok_p(auto ks, auto am, auto ir, auto st) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_truthy(al_at_c<6>(ir))) {
    return true;
  } else if (!(al_has(al_at_c<4>(ir), al_head(ks)))) {
    return xat21_assoc_ok_p(al_tail(ks), am, ir, st);
  } else if ((!(al_equal(xat21_ty_key(al_get(al_at_c<4>(ir), al_head(ks)), st), xat21_ty_key(al_get(am, al_head(ks)), st)))) &&
    xat21_ground_p(xat21_norm_ty(al_get(al_at_c<4>(ir), al_head(ks)), st, int64_t{16}), st) &&
    xat21_ground_p(xat21_norm_ty(al_get(am, al_head(ks)), st, int64_t{16}), st)) {
    return false;
  } else {
    return xat21_assoc_ok_p(al_tail(ks), am, ir, st);
  }
}

/// True when a normalized type mentions only builtin scalar names, container heads and declared struct / data names,
/// so two such types with different keys are provably different (no alias, type variable or unknown name left).
[[nodiscard]] bool xat21_ground_p(auto ty, auto st) {
  if (al_is_null(ty)) {
    return true;
  } else if (al_truthy(integerp(ty))) {
    return true;
  } else if (xat21_name_p(ty)) {
    const auto s = xat21_lc(ty);
    return (al_equal(s, "i64") ||
      al_equal(s, "int") ||
      al_equal(s, "str") ||
      al_equal(s, "bool") ||
      al_equal(s, "sym") ||
      al_equal(s, "f64") ||
      al_equal(s, "num") ||
      al_equal(s, "any") ||
      xat21_type_head_p(ty) ||
      al_has(al_at_c<2>(st), s) ||
      al_has(al_at_c<3>(st), s) ||
      al_has(al_at_c<9>(st), s));
  } else if (al_is_pair(ty)) {
    return (xat21_ground_p(al_head(ty), st) && xat21_ground_p(al_tail(ty), st));
  } else {
    return false;
  }
}

/// True when effect parameter `e` of a trait is covariant: it occurs in no method parameter or return type.
[[nodiscard]] bool xat21_covariant_p(std::string e, auto tr) {
  return xat21_cov_loop(e, al_at_c<4>(tr));
}

/// Covariance scan over method records.
[[nodiscard]] bool xat21_cov_loop(std::string e, auto ms) {
  if (al_is_null(ms)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto ss = xat21_syms(al_list(al_at_c<1>(al_head(ms)), al_at_c<2>(al_head(ms))));
    return al_has(ss, e);
  }())) {
    return false;
  } else {
    return xat21_cov_loop(e, al_tail(ms));
  }
}

/// Effect-variance filter (Wave-T18 rule B10), applied only where it is provable: an impl with a concrete non-pure
/// effect argument at a covariant parameter can never be packed into a `dyn` type whose argument there is `!pure`.
/// Every other combination (effect variables, the `!fs` lattice, nested lists) keeps the impl (a larger closed set).
[[nodiscard]] bool xat21_variance_ok_p(auto ps, auto ia, auto oa, auto tr, auto ir) {
  if (al_is_null(ps)) {
    return true;
  } else if (xat21_covariant_p(al_head(ps), tr) &&
    (!al_truthy(al_at_c<6>(ir))) &&
    xat21_provably_pure_p(al_if(al_is_pair(oa), [&]() { return al_head(oa); }, [&]() { return nullptr; })) &&
    xat21_concrete_effect_p(al_if(al_is_pair(ia), [&]() { return al_head(ia); }, [&]() { return nullptr; }))) {
    return false;
  } else {
    return xat21_variance_ok_p(
      al_tail(ps),
      al_if(al_is_pair(ia), [&]() { return al_tail(ia); }, [&]() { return nullptr; }),
      al_if(al_is_pair(oa), [&]() { return al_tail(oa); }, [&]() { return nullptr; }),
      tr,
      ir
    );
  }
}

/// True when some occurrence of the group admits the impl by variance.
[[nodiscard]] bool xat21_any_occ_ok_p(auto effls, auto tr, auto ir) {
  if (al_is_null(effls)) {
    return false;
  } else if (xat21_variance_ok_p(al_at_c<2>(tr), al_at_c<3>(ir), al_head(effls), tr, ir)) {
    return true;
  } else {
    return xat21_any_occ_ok_p(al_tail(effls), tr, ir);
  }
}

/// Add a variant `(vec type-key type impl)` unless already present.
[[nodiscard]] AlVal xat21_add_variant(auto vs, auto ck, auto ty, auto ir) {
  if (xat21_has_variant_p(vs, al_narrow<std::string>(ck))) {
    return vs;
  } else {
    return al_cons(std::vector<AlVal>{ck, ty, ir}, vs);
  }
}

/// True when a variant list holds a type key.
[[nodiscard]] bool xat21_has_variant_p(auto vs, std::string ck) {
  if (al_is_null(vs)) {
    return false;
  } else if (al_equal(al_at_c<0>(al_head(vs)), ck)) {
    return true;
  } else {
    return xat21_has_variant_p(al_tail(vs), ck);
  }
}

/// Variants of a group from the concrete and type-parameter sites of its trait:
/// `(cons t (cons variants tparam-p))` or `(cons nil err)` (site diagnostics D1/D2/D5 first).
[[nodiscard]] AlVal xat21_variants_of(auto sites, auto tn, auto g, auto st, auto vs, auto tp) {
  if (al_is_null(sites)) {
    return al_cons(true, al_cons(al_reverse(vs), tp));
  } else {
    const auto s = al_head(sites);
    const auto tr = al_get(al_at_c<0>(st), tn);
    if (!(al_equal(al_at_c<1>(s), tn))) {
      return xat21_variants_of(al_tail(sites), tn, g, st, vs, tp);
    } else if (!al_is_null(al_at_c<5>(s))) {
      return al_cons(nullptr, al_at_c<5>(s));
    } else if (al_eq(al_at_c<2>(s), al_sym("tparam"))) {
      if (xat21_has_pimpl_p(al_narrow<std::string>(tn), al_at_c<1>(st))) {
        return al_cons(nullptr, xat21_msg_d2(al_at_c<7>(s), al_at_c<4>(s), al_at_c<3>(s)));
      } else {
        return xat21_variants_of(
          al_tail(sites),
          tn,
          g,
          st,
          xat21_add_impls(
            xat21_impls_of(al_narrow<std::string>(tn), al_at_c<1>(st), nullptr),
            g,
            tr,
            st,
            vs
          ),
          true
        );
      }
    } else {
      const auto ir = xat21_find_impl(
        al_narrow<std::string>(tn),
        al_at_c<3>(s),
        al_at_c<6>(s),
        st,
        al_at_c<1>(st)
      );
      if (al_is_null(ir)) {
        return al_cons(nullptr, xat21_msg_d2(al_at_c<7>(s), al_at_c<4>(s), al_at_c<3>(s)));
      } else if (xat21_assoc_ok_p(al_map_keys(al_at_c<3>(g)), al_at_c<3>(g), ir, st) &&
        xat21_any_occ_ok_p(al_at_c<2>(g), tr, ir)) {
        return xat21_variants_of(
          al_tail(sites),
          tn,
          g,
          st,
          xat21_add_variant(vs, al_at_c<3>(s), al_at_c<6>(s), ir),
          tp
        );
      } else {
        return xat21_variants_of(al_tail(sites), tn, g, st, vs, tp);
      }
    }
  }
}

/// Add every concrete impl of the trait that passes the filters (a pack at a type parameter, O-H2).
[[nodiscard]] AlVal xat21_add_impls(auto irs, auto g, auto tr, auto st, auto vs) {
  if (al_is_null(irs)) {
    return vs;
  } else if (xat21_assoc_ok_p(al_map_keys(al_at_c<3>(g)), al_at_c<3>(g), al_head(irs), st) &&
    xat21_any_occ_ok_p(al_at_c<2>(g), tr, al_head(irs))) {
    return xat21_add_impls(
      al_tail(irs),
      g,
      tr,
      st,
      xat21_add_variant(
        vs,
        xat21_ty_key(al_at_c<1>(al_head(irs)), st),
        al_at_c<1>(al_head(irs)),
        al_head(irs)
      )
    );
  } else {
    return xat21_add_impls(al_tail(irs), g, tr, st, vs);
  }
}

/// Name of the first impure method of an impl (for D4), falling back to the trait's first method.
[[nodiscard]] std::string xat21_impure_method(auto ir, auto tr) {
  const auto d = xat21_first_eff_def(al_at_c<5>(ir));
  if (!al_is_null(d)) {
    return xat21_lc(d);
  } else if (al_is_pair(al_at_c<4>(tr))) {
    return xat21_lc(al_at_c<0>(al_head(al_at_c<4>(tr))));
  } else {
    return "?";
  }
}

/// Name of the first impl def declaring a non-pure effect clause, or nil.
[[nodiscard]] AlVal xat21_first_eff_def(auto ds) {
  if (al_is_null(ds)) {
    return nullptr;
  } else if (!xat21_pure_clause_p(al_at_c<3>(xat21_split_def(al_head(ds))))) {
    return al_at_c<0>(xat21_split_def(al_head(ds)));
  } else {
    return xat21_first_eff_def(al_tail(ds));
  }
}

/// D4 / D5 over the variants of one group: nil when every variant is pure and dyn/fn/any-free.
[[nodiscard]] AlVal xat21_variant_err(std::string tn, auto vs, auto st) {
  if (al_is_null(vs)) {
    return nullptr;
  } else if (al_truthy(al_at_c<8>(al_at_c<2>(al_head(vs))))) {
    return xat21_msg_d4(
      tn,
      al_at_c<0>(al_head(vs)),
      xat21_impure_method(al_at_c<2>(al_head(vs)), al_get(al_at_c<0>(st), tn))
    );
  } else if (!(al_is_null(xat21_ty_bad(al_at_c<1>(al_head(vs)), st, AlMap{}, int64_t{24})))) {
    return xat21_msg_d5(
      tn,
      al_at_c<0>(al_head(vs)),
      xat21_ty_bad(al_at_c<1>(al_head(vs)), st, AlMap{}, int64_t{24})
    );
  } else {
    return xat21_variant_err(tn, al_tail(vs), st);
  }
}

/// Check one group: `(cons t (cons variants tparam-p))` or `(cons nil diagnostic)`, in rule order
/// site diagnostics, D6/D7, D3, D9 (instance cap), D4, D5.
[[nodiscard]] AlVal xat21_check_group(auto g, auto sites, auto st, auto mi, auto whole) {
  const auto tn = al_at_c<0>(g);
  if (!(al_has(al_at_c<0>(st), tn))) {
    return al_cons(nullptr, xat21_msg_d3(tn, al_at_c<1>(g)));
  } else {
    return xat21_let_ok(
      (vr(xat21_variants_of(al_reverse(sites), tn, g, st, nullptr, nullptr)))(),
      [&]() -> AlVal {
        const auto vs = al_head(vr);
        const auto ce = xat21_closed_err(tn, mi, whole);
        if (!al_is_null(ce)) {
          return al_cons(nullptr, ce);
        } else if (al_is_null(vs)) {
          return al_cons(nullptr, xat21_msg_d3(tn, al_at_c<1>(g)));
        } else if (xat21_plen(vs) > xat21_inst_cap()) {
          return al_cons(nullptr, xat21_msg_d9(tn, al_at_c<1>(g), xat21_plen(vs)));
        } else if (!(al_is_null(xat21_variant_err(tn, vs, st)))) {
          return al_cons(nullptr, xat21_variant_err(tn, vs, st));
        } else {
          return al_cons(true, vr);
        }
      }()
    );
  }
}

/// Data type name of a group: `__xa_dyn_<trait>` plus `_<assoc-key>` when associated types are bound, each part
/// module-qualified and z-encoded (z-encoding never emits `_`, so the separator keeps the name injective).
[[nodiscard]] std::string xat21_dname(std::string gk) {
  return al_cat("__xa_dyn_", xat21_gpart(gk));
}

/// Encoded group part `<trait>` or `<trait>_<assoc-key>`.
[[nodiscard]] std::string xat21_gpart(std::string gk) {
  const auto i = al_string_find(gk, "|", int64_t{0});
  const auto tn = al_if((i < int64_t{0}), [&]() { return gk; }, [&]() { return al_sub(gk, int64_t{0}, i); });
  const auto ak = al_if((i < int64_t{0}), [&]() { return ""; }, [&]() { return al_sub(gk, al_fx_add(i, int64_t{1}), al_len(gk)); });
  if (al_len(ak) == int64_t{0}) {
    return xat21_zenc(tn);
  } else {
    return al_cat(xat21_zenc(tn), "_", xat21_zenc(ak));
  }
}

/// Variant constructor of one packed type in a group.
[[nodiscard]] AlSym xat21_cname(std::string gk, std::string ck) {
  return al_sym(al_cat("__xa_dync_", xat21_gpart(gk), "__", xat21_zenc(ck)));
}

/// Receiver wrapper name for one (group, packed type, trait, method).
[[nodiscard]] AlSym xat21_wname(std::string gk, std::string ck, std::string tn, std::string m) {
  return al_sym(al_cat("__xa_dynw_", xat21_gpart(gk), "__", xat21_zenc(ck), "__", xat21_zenc(tn), "__", xat21_zenc(m)));
}

/// Constructor table `type-key -> ctor` of a variant list.
[[nodiscard]] AlVal xat21_ctor_map(std::string gk, auto vs, auto acc) {
  if (al_is_null(vs)) {
    return acc;
  } else {
    return xat21_ctor_map(
      gk,
      al_tail(vs),
      al_put(acc, al_at_c<0>(al_head(vs)), xat21_cname(gk, al_at_c<0>(al_head(vs))))
    );
  }
}

/// `(data D (ctor (__xa_self C)) ...)`.
[[nodiscard]] AlVal xat21_gen_data(std::string gk, auto vs) {
  return al_cons(al_sym("data"), al_cons(al_sym(xat21_dname(gk)), xat21_gen_vars(gk, vs, nullptr)));
}

/// Variant specs of the generated data type.
[[nodiscard]] AlVal xat21_gen_vars(std::string gk, auto vs, auto acc) {
  if (al_is_null(vs)) {
    return al_reverse(acc);
  } else {
    return xat21_gen_vars(
      gk,
      al_tail(vs),
      al_cons(al_list(
        xat21_cname(gk, al_at_c<0>(al_head(vs))),
        al_list(al_sym("__xa_self"), al_at_c<1>(al_head(vs)))
      ), acc)
    );
  }
}

/// Substitute associated types in a method type: a bare `A` or `(A tv)` becomes its binding.
[[nodiscard]] AlVal xat21_assoc_subst(auto ty, auto am) {
  if (xat21_name_p(ty) && al_has(am, xat21_lc(ty))) {
    return al_get(am, xat21_lc(ty));
  } else if (al_is_pair(ty) &&
    (xat21_plen(ty) == int64_t{2}) &&
    xat21_name_p(al_head(ty)) &&
    al_has(am, xat21_lc(al_head(ty))) &&
    xat21_name_p(al_head(al_tail(ty)))) {
    return al_get(am, xat21_lc(al_head(ty)));
  } else if (al_is_pair(ty)) {
    return al_cons(xat21_assoc_subst(al_head(ty), am), xat21_assoc_subst(al_tail(ty), am));
  } else {
    return ty;
  }
}

/// Parameter list with the receiver retyped to `rty` and the rest assoc-substituted.
[[nodiscard]] AlVal xat21_sub_params(auto ps, auto rty, auto am, auto first, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto pr = xat21_param(p);
    return xat21_sub_params(
      al_tail(ps),
      rty,
      am,
      nullptr,
      al_cons([&]() -> AlVal {
        if (al_truthy(first)) {
          return al_list(al_head(pr), rty);
        } else if (al_is_pair(p)) {
          return al_cons(al_head(p), xat21_assoc_subst(al_tail(p), am));
        } else {
          return p;
        }
      }(), acc)
    );
  }
}

/// Argument names of a parameter list.
[[nodiscard]] AlVal xat21_arg_names(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    return xat21_arg_names(al_tail(ps), al_cons(al_head(xat21_param(al_head(ps))), acc));
  }
}

/// Merge two assoc maps, the first winning.
[[nodiscard]] AlVal xat21_am_merge(auto a, auto b) {
  return xat21_am_merge_loop(al_map_keys(a), a, b);
}

[[nodiscard]] AlVal xat21_am_merge_loop(auto ks, auto a, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xat21_am_merge_loop(al_tail(ks), a, al_put(acc, al_head(ks), al_get(a, al_head(ks))));
  }
}

/// Assoc bindings a packed type supplies for trait `u`, merged over the group's.
[[nodiscard]] AlVal xat21_var_am(auto v, std::string u, auto gam, auto st) {
  const auto ir = xat21_find_impl(u, al_at_c<0>(v), al_at_c<1>(v), st, al_at_c<1>(st));
  return xat21_am_merge(
    al_if(al_is_null(ir), [&]() { return AlMap{}; }, [&]() { return al_at_c<4>(ir); }),
    gam
  );
}

/// `(def name params [-> R] [contracts] body)`.
[[nodiscard]] AlVal xat21_mk_def(auto nm, auto ps, auto ret, auto cs, auto body) {
  return al_cons(al_sym("def"), al_cons(nm, al_cons(ps, xat21_app(
    al_if(al_is_null(ret), [&]() { return nullptr; }, [&]() { return al_list(al_sym("->"), ret); }),
    xat21_app(cs, al_list(body))
  ))));
}

/// Receiver wrappers of one method across a group's variants.
[[nodiscard]] AlVal xat21_gen_wrappers(std::string gk, auto vs, std::string u, auto mr, auto gam, auto st, auto acc) {
  if (al_is_null(vs)) {
    return acc;
  } else {
    const auto v = al_head(vs);
    const auto am = xat21_var_am(v, u, gam, st);
    const auto ps = xat21_sub_params(al_at_c<1>(mr), al_at_c<1>(v), am, true, nullptr);
    const auto w = xat21_mk_def(
      xat21_wname(gk, al_at_c<0>(v), u, xat21_lc(al_at_c<0>(mr))),
      ps,
      xat21_assoc_subst(al_at_c<2>(mr), am),
      xat21_req_ens(al_at_c<4>(mr), nullptr),
      al_cons(al_at_c<0>(mr), xat21_arg_names(ps, nullptr))
    );
    return xat21_gen_wrappers(gk, al_tail(vs), u, mr, gam, st, al_cons(w, acc));
  }
}

/// Match clauses of a dispatcher: one arm per variant calling its wrapper on the receiver.
[[nodiscard]] AlVal xat21_gen_arms(std::string gk, auto vs, std::string u, auto mr, auto rest, auto acc) {
  if (al_is_null(vs)) {
    return al_reverse(acc);
  } else {
    const auto v = al_head(vs);
    return xat21_gen_arms(
      gk,
      al_tail(vs),
      u,
      mr,
      rest,
      al_cons(al_list(
        al_list(xat21_cname(gk, al_at_c<0>(v)), al_sym("__xa_r")),
        al_cons(xat21_wname(gk, al_at_c<0>(v), u, xat21_lc(al_at_c<0>(mr))), al_cons(al_sym("__xa_r"), rest))
      ), acc)
    );
  }
}

/// Dispatcher def of one method: a total `match` over the closed set.
[[nodiscard]] AlVal xat21_gen_dispatch(std::string gk, auto vs, std::string u, auto mr, auto gam, auto dsym) {
  const auto ps = xat21_sub_params(al_at_c<1>(mr), dsym, gam, true, nullptr);
  const auto names = xat21_arg_names(ps, nullptr);
  return xat21_mk_def(
    al_at_c<0>(mr),
    ps,
    xat21_assoc_subst(al_at_c<2>(mr), gam),
    nullptr,
    al_cons(al_sym("match"), al_cons(al_head(names), xat21_gen_arms(gk, vs, u, mr, al_tail(names), nullptr)))
  );
}

/// `(:type A T)` items an impl of trait `u` for the data type carries.
[[nodiscard]] AlVal xat21_gen_assoc_items(auto as, auto gam, auto vs, auto u, auto st, auto acc) {
  if (al_is_null(as)) {
    return al_reverse(acc);
  } else {
    const auto b = [&]() -> AlVal {
      if (al_has(gam, al_head(as))) {
        return al_get(gam, al_head(as));
      } else if (al_is_null(vs)) {
        return nullptr;
      } else {
        return al_map_get_or(xat21_var_am(al_head(vs), al_narrow<std::string>(u), AlMap{}, st), al_head(as), nullptr);
      }
    }();
    return xat21_gen_assoc_items(
      al_tail(as),
      gam,
      vs,
      u,
      st,
      al_if(al_is_null(b), [&]() { return acc; }, [&]() { return al_cons(al_list(al_sym(":type"), al_sym(al_head(as)), b), acc); })
    );
  }
}

/// Dispatchers and wrappers for every method of one trait of the closure: `(cons impl-form wrappers)`.
[[nodiscard]] AlVal xat21_gen_trait_impl(std::string gk, auto vs, std::string u, auto gam, auto dsym, auto pk, auto st) {
  const auto tr = al_get(al_at_c<0>(st), u);
  const auto ms = al_at_c<4>(tr);
  const auto ws = xat21_gen_all_wrappers(gk, vs, u, ms, gam, st, nullptr);
  const auto ds = xat21_gen_all_dispatch(gk, vs, u, ms, gam, dsym, nullptr);
  const auto pkd = [&]() -> AlVal {
    if (al_is_null(pk)) {
      return nullptr;
    } else {
      return al_list(
        xat21_mk_def(
          pk,
          al_list(al_list(al_sym("__xa_v"), dsym)),
          dsym,
          nullptr,
          al_sym("__xa_v")
        )
      );
    }
  }();
  const auto its = xat21_app(
    xat21_gen_assoc_items(al_at_c<5>(tr), gam, vs, u, st, nullptr),
    xat21_app(ds, pkd)
  );
  return al_cons(al_cons(al_sym("impl"), al_cons(al_list(al_at_c<0>(tr), dsym), its)), ws);
}

/// Wrappers of every method.
[[nodiscard]] AlVal xat21_gen_all_wrappers(std::string gk, auto vs, std::string u, auto ms, auto gam, auto st, auto acc) {
  if (al_is_null(ms)) {
    return acc;
  } else {
    return xat21_gen_all_wrappers(
      gk,
      vs,
      u,
      al_tail(ms),
      gam,
      st,
      xat21_gen_wrappers(gk, vs, u, al_head(ms), gam, st, acc)
    );
  }
}

/// Dispatchers of every method.
[[nodiscard]] AlVal xat21_gen_all_dispatch(std::string gk, auto vs, std::string u, auto ms, auto gam, auto dsym, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else {
    return xat21_gen_all_dispatch(
      gk,
      vs,
      u,
      al_tail(ms),
      gam,
      dsym,
      al_cons(xat21_gen_dispatch(gk, vs, u, al_head(ms), gam, dsym), acc)
    );
  }
}

/// Generated forms of one group: `(vec data-form impls wrappers)`; the packer goes on the group trait's impl.
[[nodiscard]] AlVal xat21_gen_group(std::string gk, auto g, auto vs, auto pk, auto st) {
  const auto dsym = al_sym(xat21_dname(gk));
  return xat21_gen_closure(
    gk,
    vs,
    xat21_closure(al_list(al_at_c<0>(g)), st, nullptr),
    al_at_c<3>(g),
    dsym,
    pk,
    al_at_c<0>(g),
    st,
    std::vector<AlVal>{xat21_gen_data(gk, vs), nullptr, nullptr}
  );
}

/// Walk the supertrait closure generating one impl per trait.
[[nodiscard]] AlVal xat21_gen_closure(std::string gk, auto vs, auto tls, auto gam, auto dsym, auto pk, std::string tn, auto st, auto acc) {
  if (al_is_null(tls)) {
    return acc;
  } else {
    const auto r = xat21_gen_trait_impl(
      gk,
      vs,
      al_head(tls),
      gam,
      dsym,
      al_if(al_equal(al_head(tls), tn), [&]() { return pk; }, [&]() { return nullptr; }),
      st
    );
    return xat21_gen_closure(
      gk,
      vs,
      al_tail(tls),
      gam,
      dsym,
      pk,
      tn,
      st,
      std::vector<AlVal>{
        al_at_c<0>(acc),
        al_cons(al_head(r), al_at_c<1>(acc)),
        xat21_app(al_tail(r), al_at_c<2>(acc)),
      }
    );
  }
}

/// True when a trait has a type-parameter pack site.
[[nodiscard]] AlVal xat21_tparam_site_p(std::string tn, auto sites) {
  if (al_is_null(sites)) {
    return nullptr;
  } else if (al_equal(al_at_c<1>(al_head(sites)), tn) &&
    al_eq(al_at_c<2>(al_head(sites)), al_sym("tparam"))) {
    return al_head(sites);
  } else {
    return xat21_tparam_site_p(tn, al_tail(sites));
  }
}

/// Concrete impl of the trait missing from the variants (a type-parameter pack must cover every impl), or nil.
[[nodiscard]] AlVal xat21_uncovered_impl(auto irs, auto vs, auto st) {
  if (al_is_null(irs)) {
    return nullptr;
  } else if (xat21_has_variant_p(vs, xat21_ty_key(al_at_c<1>(al_head(irs)), st))) {
    return xat21_uncovered_impl(al_tail(irs), vs, st);
  } else {
    return al_head(irs);
  }
}

/// Build the rewrite table over all groups: `(cons t (vec table gens pk-map))` or the first diagnostic.
/// table: group key -> `(vec data-sym ctor-map packer size closure)`; pk-map: trait -> `(vec packer data-sym ctor-map)`.
[[nodiscard]] AlVal xat21_build_table(auto gks, auto groups, auto sites, auto st, auto mi, auto whole, auto used, auto table, auto gens, auto pkm) {
  if (al_is_null(gks)) {
    return al_cons(true, std::vector<AlVal>{table, al_reverse(gens), pkm});
  } else {
    const auto gk = al_head(gks);
    const auto g = al_get(groups, gk);
    const auto tn = al_at_c<0>(g);
    return xat21_let_ok(
      (vr(xat21_check_group(g, sites, st, mi, whole)))(),
      [&]() -> AlVal {
        const auto vs = al_head(vr);
        const auto tps = xat21_tparam_site_p(tn, sites);
        const auto unc = al_if(al_is_null(tps), [&]() { return nullptr; }, [&]() { return xat21_uncovered_impl(xat21_impls_of(tn, al_at_c<1>(st), nullptr), vs, st); });
        const auto pk = al_if(al_is_null(tps), [&]() { return nullptr; }, [&]() { return al_sym(xat21_fresh(al_cat("xadynpack-", xat21_zenc(tn), "-"), used, int64_t{0})); });
        const auto cm = xat21_ctor_map(gk, vs, AlMap{});
        const auto dsym = al_sym(xat21_dname(gk));
        if (!al_is_null(unc)) {
          return al_cons(nullptr, xat21_msg_d2(al_at_c<7>(tps), al_at_c<4>(tps), al_at_c<3>(tps)));
        } else if ((!al_is_null(tps)) && al_has(pkm, tn)) {
          return al_cons(nullptr, xat21_msg_d2(al_at_c<7>(tps), al_at_c<4>(tps), al_at_c<3>(tps)));
        } else {
          return xat21_build_table(
            al_tail(gks),
            groups,
            sites,
            st,
            mi,
            whole,
            al_if(al_is_null(pk), [&]() { return used; }, [&]() { return al_put(used, al_str(pk), true); }),
            al_put(table, gk, std::vector<AlVal>{
              dsym,
              cm,
              pk,
              xat21_plen(vs),
              xat21_closure(al_list(tn), st, nullptr),
            }),
            al_cons(xat21_gen_group(gk, g, vs, pk, st), gens),
            al_if(al_is_null(pk), [&]() { return pkm; }, [&]() { return al_put(pkm, tn, std::vector<AlVal>{pk, dsym, cm}); })
          );
        }
      }()
    );
  }
}

/// Add the packer signature to a trait form and packer defs to its concrete impls.
[[nodiscard]] AlVal xat21_wire_pk(auto f, auto st, auto pkm) {
  if (xat21_form_p(f, "trait") &&
    al_is_pair(al_nth(int64_t{1}, f)) &&
    al_has(pkm, xat21_lc(al_head(al_nth(int64_t{1}, f))))) {
    const auto p = al_get(pkm, xat21_lc(al_head(al_nth(int64_t{1}, f))));
    return xat21_app(
      f,
      al_list(
        al_list(
          al_at_c<0>(p),
          al_list(al_list(al_sym("__xa_v"), al_head(al_tail(al_nth(int64_t{1}, f))))),
          al_sym("->"),
          al_at_c<1>(p)
        )
      )
    );
  } else if (xat21_form_p(f, "impl")) {
    const auto ir = xat21_parse_impl(f, al_at_c<0>(st));
    if (al_is_null(ir) || al_truthy(al_at_c<6>(ir)) || (!(al_has(pkm, al_at_c<0>(ir))))) {
      return f;
    } else {
      const auto p = al_get(pkm, al_at_c<0>(ir));
      const auto c = al_map_get_or(al_at_c<2>(p), xat21_ty_key(al_at_c<1>(ir), st), nullptr);
      return xat21_app(
        f,
        al_list(
          xat21_mk_def(
            al_at_c<0>(p),
            al_list(al_list(al_sym("__xa_v"), al_at_c<1>(ir))),
            al_at_c<1>(p),
            nullptr,
            al_list(c, al_sym("__xa_v"))
          )
        )
      );
    }
  } else {
    return f;
  }
}

/// Rewrite pass output: dyn types replaced and packers wired, skipped forms untouched.
[[nodiscard]] AlVal xat21_finish_forms(auto fs, auto skips, auto st, auto table, auto pkm, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else {
    return xat21_finish_forms(
      al_tail(fs),
      al_tail(skips),
      st,
      table,
      pkm,
      al_cons(al_if(al_truthy(al_head(skips)), [&]() { return al_head(fs); }, [&]() { return xat21_wire_pk(xat21_rw_dyn(al_head(fs), st, table), st, pkm); }), acc)
    );
  }
}

/// Call-graph node index of a program: `(cons nodes targets)`. nodes: label -> `(vec body user-p decreases-p)`;
/// targets: symbol -> labels it may call (a trait method name reaches every impl and default of that method).
[[nodiscard]] AlVal xat21_cg_index(auto forms, auto st, auto nodes, auto tg) {
  if (al_is_null(forms)) {
    return al_cons(nodes, tg);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      xat21_def_head_p(al_head(f)) &&
      (xat21_plen(f) >= int64_t{3}) &&
      xat21_name_p(al_if(al_is_pair(al_nth(int64_t{1}, f)), [&]() { return al_head(al_nth(int64_t{1}, f)); }, [&]() { return al_nth(int64_t{1}, f); }))) {
      const auto sd = xat21_split_def(f);
      const auto lc = xat21_lc(al_at_c<0>(sd));
      const auto lb = al_cat("def:", lc);
      return xat21_cg_index(
        al_tail(forms),
        st,
        al_put(nodes, lb, std::vector<AlVal>{
          al_at_c<4>(sd),
          (!(al_string_eq_at(lc, int64_t{0}, "__xa_dyn"))),
          xat21_has_decreases_p(xat21_contracts(al_at_c<4>(sd), nullptr)),
        }),
        al_put(tg, lc, al_list(lb))
      );
    } else if (xat21_form_p(f, "impl")) {
      const auto ir = xat21_parse_impl(f, al_at_c<0>(st));
      if (al_is_null(ir)) {
        return xat21_cg_index(al_tail(forms), st, nodes, tg);
      } else {
        const auto r = xat21_cg_methods(
          al_at_c<5>(ir),
          al_cat("m:", al_at_c<0>(ir), "|", al_at_c<2>(ir), "|"),
          (!(al_string_eq_at(al_at_c<2>(ir), int64_t{0}, "__xa_dyn"))),
          al_get(al_at_c<0>(st), al_at_c<0>(ir)),
          nodes,
          tg
        );
        return xat21_cg_index(al_tail(forms), st, al_head(r), al_tail(r));
      }
    } else if (xat21_form_p(f, "trait") && al_is_pair(al_nth(int64_t{1}, f))) {
      const auto r = xat21_cg_methods(
        xat21_trait_defaults(al_tail(al_tail(f)), nullptr),
        al_cat("dm:", xat21_lc(al_head(al_nth(int64_t{1}, f))), "|"),
        true,
        al_map_get_or(al_at_c<0>(st), xat21_lc(al_head(al_nth(int64_t{1}, f))), nullptr),
        nodes,
        tg
      );
      return xat21_cg_index(al_tail(forms), st, al_head(r), al_tail(r));
    } else {
      return xat21_cg_index(al_tail(forms), st, nodes, tg);
    }
  }
}

/// Default method defs of trait items.
[[nodiscard]] AlVal xat21_trait_defaults(auto its, auto acc) {
  if (!al_is_pair(its)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(its)) && xat21_def_head_p(al_head(al_head(its)))) {
    return xat21_trait_defaults(al_tail(its), al_cons(al_head(its), acc));
  } else {
    return xat21_trait_defaults(al_tail(its), acc);
  }
}

/// Register method nodes; a method counts as measured when its def or the trait signature has `decreases`.
[[nodiscard]] AlVal xat21_cg_methods(auto ds, std::string pfx, auto user, auto tr, auto nodes, auto tg) {
  if (al_is_null(ds)) {
    return al_cons(nodes, tg);
  } else {
    const auto sd = xat21_split_def(al_head(ds));
    const auto mlc = xat21_lc(al_at_c<0>(sd));
    const auto lb = al_cat(pfx, mlc);
    const auto dec = (xat21_has_decreases_p(xat21_contracts(al_at_c<4>(sd), nullptr)) ||
      xat21_sig_dec_p(tr, mlc));
    return xat21_cg_methods(
      al_tail(ds),
      pfx,
      user,
      tr,
      al_put(nodes, lb, std::vector<AlVal>{al_at_c<4>(sd), user, dec}),
      al_put(tg, mlc, al_cons(lb, al_map_get_or(tg, mlc, nullptr)))
    );
  }
}

/// True when the trait signature of a method carries `decreases`.
[[nodiscard]] bool xat21_sig_dec_p(auto tr, std::string mlc) {
  if (al_is_null(tr)) {
    return false;
  } else {
    return xat21_sig_dec_loop(al_at_c<4>(tr), mlc);
  }
}

[[nodiscard]] bool xat21_sig_dec_loop(auto ms, std::string mlc) {
  if (al_is_null(ms)) {
    return false;
  } else if (al_equal(xat21_lc(al_at_c<0>(al_head(ms))), mlc)) {
    return xat21_has_decreases_p(al_at_c<4>(al_head(ms)));
  } else {
    return xat21_sig_dec_loop(al_tail(ms), mlc);
  }
}

/// Successor labels of a node.
[[nodiscard]] AlVal xat21_succ(std::string lb, auto idx) {
  const auto n = al_map_get_or(al_head(idx), lb, nullptr);
  if (al_is_null(n)) {
    return nullptr;
  } else {
    return xat21_succ_loop(al_map_keys(xat21_syms(al_at_c<0>(n))), al_tail(idx), nullptr);
  }
}

[[nodiscard]] AlVal xat21_succ_loop(auto ks, auto tg, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xat21_succ_loop(
      al_tail(ks),
      tg,
      xat21_app(al_map_get_or(tg, al_head(ks), nullptr), acc)
    );
  }
}

/// Reachable labels from a stack (excluding nothing; `seen` is the visited set).
[[nodiscard]] AlVal xat21_bfs(auto stk, auto idx, auto seen) {
  if (al_is_null(stk)) {
    return seen;
  } else if (al_has(seen, al_head(stk))) {
    return xat21_bfs(al_tail(stk), idx, seen);
  } else {
    return xat21_bfs(
      xat21_app(xat21_succ(al_head(stk), idx), al_tail(stk)),
      idx,
      al_put(seen, al_head(stk), true)
    );
  }
}

/// D8: for every dispatcher on a cycle, every user member of its cycle needs a `decreases` clause.
[[nodiscard]] AlVal xat21_chk_d8(auto lbs, auto idx) {
  if (al_is_null(lbs)) {
    return al_cons(true, nullptr);
  } else if (!(al_string_eq_at(al_head(lbs), int64_t{0}, "m:") &&
    (al_string_find(al_head(lbs), "|__xa_dyn", int64_t{0}) >= int64_t{0}))) {
    return xat21_chk_d8(al_tail(lbs), idx);
  } else {
    const auto fwd = xat21_bfs(xat21_succ(al_head(lbs), idx), idx, AlMap{});
    if (!(al_has(fwd, al_head(lbs)))) {
      return xat21_chk_d8(al_tail(lbs), idx);
    } else {
      const auto bad = xat21_d8_member(al_map_keys(fwd), al_head(lbs), idx);
      if (al_is_null(bad)) {
        return xat21_chk_d8(al_tail(lbs), idx);
      } else {
        return al_cons(nullptr, xat21_msg_d8(bad, xat21_label_trait(al_head(lbs))));
      }
    }
  }
}

/// First unmeasured user member of the cycle through `disp`, by display name, or nil.
[[nodiscard]] AlVal xat21_d8_member(auto ls, std::string disp, auto idx) {
  if (al_is_null(ls)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto n = al_map_get_or(al_head(idx), al_head(ls), nullptr);
    return al_and(
      (!al_is_null(n)),
      [&]() -> AlVal {
        return al_and(
          al_at_c<1>(n),
          [&]() -> AlVal {
            return ((!al_truthy(al_at_c<2>(n))) &&
              al_has(xat21_bfs(xat21_succ(al_head(ls), idx), idx, AlMap{}), disp));
          }
        );
      }
    );
  }())) {
    return xat21_label_name(al_head(ls));
  } else {
    return xat21_d8_member(al_tail(ls), disp, idx);
  }
}

/// Display name of a node label (`def:f` -> `f`, `m:t|c|m` -> `m`).
[[nodiscard]] std::string xat21_label_name(std::string lb) {
  const auto i = xat21_last_bar(lb, int64_t{0}, int64_t{-1});
  if (i >= int64_t{0}) {
    return al_sub(lb, al_fx_add(i, int64_t{1}), al_len(lb));
  } else {
    return al_sub(lb, al_fx_add(al_string_find(lb, ":", int64_t{0}), int64_t{1}), al_len(lb));
  }
}

/// Index of the last `|`.
[[nodiscard]] int64_t xat21_last_bar(std::string s, int64_t i, int64_t last) {
  if (i >= al_len(s)) {
    return last;
  } else if (al_at(s, i) == int64_t{124}) {
    return xat21_last_bar(s, al_fx_add(i, int64_t{1}), i);
  } else {
    return xat21_last_bar(s, al_fx_add(i, int64_t{1}), last);
  }
}

/// Trait of a method label `m:t|c|m`.
[[nodiscard]] std::string xat21_label_trait(std::string lb) {
  return al_sub(lb, int64_t{2}, al_string_find(lb, "|", int64_t{0}));
}

/// Closed-set size a dispatch factor may split on: its own group, or the largest group whose closure holds the
/// method's trait when the receiver type is unknown; 0 for a statically known non-dyn receiver.
[[nodiscard]] AlVal xat21_factor_size(auto f, auto table, auto st) {
  const auto raw = al_if((al_is_null(al_at_c<2>(f)) || al_is_vec(al_at_c<2>(f))), [&]() { return al_at_c<2>(f); }, [&]() { return xat21_norm_ty(al_at_c<2>(f), st, int64_t{16}); });
  const auto ty = [&]() -> AlVal {
    const auto uq = xat21_unq(raw);
    if (al_is_null(uq)) {
      return raw;
    } else {
      return uq;
    }
  }();
  if (al_is_pair(ty) && xat21_is(al_head(ty), "dyn")) {
    const auto g = al_map_get_or(table, xat21_gkey(xat21_spec(al_head(al_tail(ty))), st), nullptr);
    if (al_is_null(g)) {
      return int64_t{0};
    } else {
      return al_at_c<3>(g);
    }
  } else if (al_is_null(ty)) {
    return xat21_max_size(al_map_keys(table), table, al_at_c<1>(f), int64_t{0});
  } else {
    return int64_t{0};
  }
}

/// Largest group size whose supertrait closure contains a trait.
[[nodiscard]] int64_t xat21_max_size(auto ks, auto table, std::string tn, int64_t m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    const auto g = al_get(table, al_head(ks));
    return xat21_max_size(
      al_tail(ks),
      table,
      tn,
      al_if((xat21_smem_p(tn, al_at_c<4>(g)) && (al_at_c<3>(g) > m)), [&]() { return al_at_c<3>(g); }, [&]() { return m; })
    );
  }
}

/// D9: the product of dispatch splits within one context stays within the case-split budget.
[[nodiscard]] AlVal xat21_chk_d9(auto fs, auto table, auto st, auto prods) {
  if (al_is_null(fs)) {
    return al_cons(true, nullptr);
  } else {
    const auto f = al_head(fs);
    const auto n = xat21_factor_size(f, table, st);
    if (n <= int64_t{1}) {
      return xat21_chk_d9(al_tail(fs), table, st, prods);
    } else {
      const auto p = al_fx_mul(al_map_get_or(prods, al_at_c<0>(f), int64_t{1}), n);
      if (p > xat21_split_cap()) {
        return al_cons(nullptr, xat21_msg_d9(al_at_c<1>(f), al_at_c<0>(f), p));
      } else {
        return xat21_chk_d9(al_tail(fs), table, st, al_put(prods, al_at_c<0>(f), p));
      }
    }
  }
}

/// True when any `dyn` or `pack-dyn` form occurs outside quoted data.
[[nodiscard]] bool xat21_has_dyn_p(auto stk) {
  if (al_is_null(stk)) {
    return false;
  } else if (!al_is_pair(al_head(stk))) {
    return xat21_has_dyn_p(al_tail(stk));
  } else if (xat21_is(al_head(al_head(stk)), "quote")) {
    return xat21_has_dyn_p(al_tail(stk));
  } else if (xat21_is(al_head(al_head(stk)), "dyn") || xat21_is(al_head(al_head(stk)), "pack-dyn")) {
    return true;
  } else {
    return xat21_has_dyn_p(al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))));
  }
}

/// Generated forms flattened: data types first, then the rewritten program, then wrappers and impls.
[[nodiscard]] AlVal xat21_gen_forms(auto gens, auto datas, auto rest) {
  if (al_is_null(gens)) {
    return al_cons(al_reverse(datas), rest);
  } else {
    return xat21_gen_forms(
      al_tail(gens),
      al_cons(al_at_c<0>(al_head(gens)), datas),
      xat21_app(
        al_at_c<2>(al_head(gens)),
        xat21_app(al_reverse(al_at_c<1>(al_head(gens))), rest)
      )
    );
  }
}

/// Closed-world `dyn` elimination over a module-flattened, thread-expanded program. `pre` is the program before
/// module flattening (exports, imports and impl records for D6/D7); `reach` maps the lowercased names of reached
/// defs (nil: every def is reached). Returns `(cons t forms)` or `(cons nil diagnostic)`; a program with no reached
/// `dyn` is returned unchanged so the Wave-T18 checks keep their messages for unmodelled shapes.
[[nodiscard]] AlVal xat21_dyn_desugar(auto forms, auto pre, auto reach) {
  return xat21_dyn_desugar_nt(forms, pre, reach, AlMap{});
}

/// `xat21-dyn-desugar` with the nominal newtype aliases `nts` (lowercased names) kept as distinct packed types.
[[nodiscard]] AlVal xat21_dyn_desugar_nt(auto forms, auto pre, auto reach, auto nts) {
  if (!xat21_has_dyn_p(al_list(forms))) {
    return al_cons(true, forms);
  } else {
    const auto st = xat21_collect_nt(forms, nts);
    const auto w1 = xat21_walk_all(
      forms,
      st,
      reach,
      AlMap{},
      std::vector<AlVal>{nullptr, nullptr},
      nullptr,
      nullptr,
      nullptr
    );
    if (al_is_null(al_at_c<3>(w1))) {
      return al_cons(true, forms);
    } else {
      return xat21_let_ok(
        (tab(
          xat21_build_table(
            al_map_keys(xat21_groups(al_at_c<3>(w1), AlMap{})),
            xat21_groups(al_at_c<3>(w1), AlMap{}),
            al_at_c<0>(al_at_c<1>(w1)),
            st,
            xat21_mod_info(pre, nullptr, nullptr, nullptr, nullptr),
            xat21_whole_p(forms),
            xat21_syms(forms),
            AlMap{},
            nullptr,
            AlMap{}
          )
        ))(_d9(xat21_chk_d9(al_at_c<1>(al_at_c<1>(w1)), al_at_c<0>(tab), st, AlMap{}))),
        [&]() -> AlVal {
          const auto w2 = xat21_walk_all(
            forms,
            st,
            reach,
            al_at_c<0>(tab),
            std::vector<AlVal>{nullptr, nullptr},
            nullptr,
            nullptr,
            nullptr
          );
          const auto body = xat21_finish_forms(
            al_at_c<0>(w2),
            al_at_c<2>(w2),
            st,
            al_at_c<0>(tab),
            al_at_c<2>(tab),
            nullptr
          );
          const auto gf = xat21_gen_forms(al_at_c<1>(tab), nullptr, nullptr);
          const auto out = xat21_app(
            al_head(gf),
            xat21_app(body, xat21_rw_dyn_list(al_tail(gf), st, al_at_c<0>(tab), nullptr))
          );
          const auto idx = xat21_cg_index(out, xat21_collect_nt(out, nts), AlMap{}, AlMap{});
          return xat21_let_ok((_d8(xat21_chk_d8(al_map_keys(al_head(idx)), idx)))(), al_cons(true, out));
        }()
      );
    }
  }
}

/// `alien-verify` entry (Section 5.1): closed-world dyn elimination before the Wave-T18 pass; `nts` names the Wave-T21
/// newtypes over a scalar, which `alien-verify` models as 0-arity aliases but packs as their own nominal types.
[[nodiscard]] AlVal xan_t21_dyn_desugar(auto forms, auto pre, auto reach, auto nts) {
  return xat21_dyn_desugar_nt(forms, pre, reach, nts);
}

/// R1: an inline refinement type in a position that is not modelled.
[[nodiscard]] std::string xat21_msg_r1(auto ty, std::string ctx) {
  return al_cat("Unmodelled refinement: inline refinement type ", al_format_sexp(ty), " nested inside ", ctx, " is not supported; declare a (type ...) alias");
}

/// R2: a lambda outside `(funcall (lambda ...) args)`.
[[nodiscard]] std::string xat21_msg_r2(std::string ctx) {
  return al_cat("Unmodelled refinement predicate in ", ctx, ": a lambda is supported only as (funcall (lambda ...) args)");
}

/// R3: an impure or unmodelled operation in a predicate.
[[nodiscard]] std::string xat21_msg_r3(std::string ctx, auto op) {
  return al_cat("Unmodelled refinement predicate in ", ctx, ": ", xat21_lc(op), " is not a pure modelled operation");
}

/// Free name in an inline refinement predicate (the binder-only rule's message, widened to the inline scope).
[[nodiscard]] std::string xat21_msg_free(std::string ctx, auto n) {
  return al_cat("Refinement predicate in ", ctx, " uses the free name '", xat21_lc(n), "'; an inline refinement may mention only its binder, the parameters, result and its own let-bound names");
}

/// Reserved binder spelling.
[[nodiscard]] std::string xat21_msg_reserved(auto b) {
  return al_cat("Invalid binder ", xat21_lc(b), ": the __xa_ prefix is reserved");
}

/// Duplicate binder in a predicate `let` or `lambda`.
[[nodiscard]] std::string xat21_msg_dup(std::string what, auto nm, std::string form, std::string ctx) {
  return al_cat("Duplicate ", what, " ", xat21_lc(nm), " in ", form, " in ", ctx);
}

/// True for a user binder spelled with the reserved `__xa_` prefix.
[[nodiscard]] bool xat21_reserved_p(auto b) {
  return (xat21_name_p(b) && al_string_eq_at(xat21_lc(b), int64_t{0}, "__xa_"));
}

/// True for a binder name the compiler refuses with "Forbidden internal compiler op" (a refinement binder, a `let`,
/// `let*` or `par-let` name, a lambda, `mv-let` or `bind` binder, a pattern variable): a reserved name, or `quote`,
/// which it cannot bind, so both tools would otherwise verify a program that never builds.
[[nodiscard]] bool xat21_pred_binder_bad_p(auto b) {
  return (xat21_reserved_p(b) || (xat21_name_p(b) && al_equal(xat21_lc(b), "quote")));
}

/// Refusal text for xat21-pred-binder-bad-p.
[[nodiscard]] std::string xat21_msg_pred_binder(auto b) {
  if (xat21_reserved_p(b)) {
    return xat21_msg_reserved(b);
  } else {
    return "Invalid binder quote: the compiler cannot bind the name of the quote form";
  }
}

/// True for a two-element `(quote x)` form, which the compiler's declaration check reads as a quoted type.
[[nodiscard]] bool xat21_quote_form_p(auto x) {
  return (al_is_pair(x) &&
    xat21_is(al_head(x), "quote") &&
    al_is_pair(al_tail(x)) &&
    al_is_null(al_tail(al_tail(x))));
}

/// True when the symbol `quote` occurs in a declaration (a parameter spec or a return type) outside a two-element
/// `(quote x)` form: the compiler refuses it there, while a plain `(quote T)` parameter passes as a quoted type.
[[nodiscard]] bool xat21_decl_quote_p(auto d) {
  if (xat21_name_p(d)) {
    return xat21_is(d, "quote");
  } else if ((!al_is_pair(d)) || xat21_quote_form_p(d)) {
    return false;
  } else {
    return xat21_decl_quote_list_p(d);
  }
}

/// `xat21-decl-quote-p` over each element of a list (a dotted tail included); a tail such as the `(quote 0)` of
/// `(> quote 0)` is never read as a quoted form.
[[nodiscard]] bool xat21_decl_quote_list_p(auto xs) {
  if (al_is_pair(xs)) {
    return (xat21_decl_quote_p(al_head(xs)) || xat21_decl_quote_list_p(al_tail(xs)));
  } else {
    return xat21_decl_quote_p(xs);
  }
}

/// Refusal text for a signature that uses `quote` where the compiler's declaration check refuses it.
[[nodiscard]] std::string xat21_msg_decl_quote(std::string ctx) {
  return al_cat("Invalid quote in the signature of ", ctx, ": the compiler refuses the quote symbol in a parameter or return type");
}

/// Declared parameterized type names (lowercased) of a program, modules included.
[[nodiscard]] AlVal xat21_param_types(auto forms, auto acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else if (al_is_pair(al_head(forms)) && xat21_is(al_head(al_head(forms)), "module")) {
    return xat21_param_types(
      al_tail(forms),
      xat21_param_types(al_tail(al_tail(al_head(forms))), acc)
    );
  } else if (al_is_pair(al_head(forms)) &&
    al_is_pair(al_tail(al_head(forms))) &&
    al_is_pair(al_nth(int64_t{1}, al_head(forms))) &&
    (xat21_is(al_head(al_head(forms)), "struct") ||
      xat21_is(al_head(al_head(forms)), "defstruct") ||
      xat21_is(al_head(al_head(forms)), "data") ||
      xat21_is(al_head(al_head(forms)), "type")) &&
    xat21_name_p(al_head(al_nth(int64_t{1}, al_head(forms))))) {
    return xat21_param_types(
      al_tail(forms),
      al_put(acc, xat21_lc(al_head(al_nth(int64_t{1}, al_head(forms)))), true)
    );
  } else {
    return xat21_param_types(al_tail(forms), acc);
  }
}

/// Builtin and syntax type names a refinement binder may not take.
[[nodiscard]] bool xat21_builtin_ty_p(auto x) {
  const auto s = xat21_lc(x);
  return (xat21_type_head_p(x) ||
    al_equal(s, "i64") ||
    al_equal(s, "int") ||
    al_equal(s, "num") ||
    al_equal(s, "number") ||
    al_equal(s, "f64") ||
    al_equal(s, "str") ||
    al_equal(s, "bool") ||
    al_equal(s, "sym") ||
    al_equal(s, "any") ||
    al_equal(s, "fixnum") ||
    al_equal(s, "nil") ||
    al_equal(s, "t"));
}

/// True for the inline refinement shape `(T b p1 ... pk)`: an atomic base (never a container head or a declared
/// parameterized type), a binder symbol that is not a type name, and one or more predicate lists.
[[nodiscard]] bool xat21_refine_shape_p(auto ty, auto ptys) {
  return (al_is_pair(ty) &&
    xat21_plist_p(ty) &&
    (xat21_plen(ty) >= int64_t{3}) &&
    xat21_name_p(al_head(ty)) &&
    (!xat21_type_head_p(al_head(ty))) &&
    (!(al_has(ptys, xat21_lc(al_head(ty))))) &&
    (!(al_has(ptys, xat21_base(xat21_lc(al_head(ty)))))) &&
    (!(al_string_eq_at(xat21_lc(al_head(ty)), int64_t{0}, "!"))) &&
    xat21_name_p(al_head(al_tail(ty))) &&
    (!xat21_builtin_ty_p(al_head(al_tail(ty)))) &&
    xat21_all_lists_p(al_tail(al_tail(ty))));
}

/// True when every element is a non-empty proper list.
[[nodiscard]] bool xat21_all_lists_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(al_head(xs)) && xat21_plist_p(al_head(xs))) {
    return xat21_all_lists_p(al_tail(xs));
  } else {
    return false;
  }
}

/// First inline refinement nested anywhere inside a type (below its top), or nil.
[[nodiscard]] AlVal xat21_nested_refine(auto ty, auto ptys) {
  if (!al_is_pair(ty)) {
    return nullptr;
  } else if (!xat21_plist_p(ty)) {
    return nullptr;
  } else {
    return xat21_nested_list(al_tail(ty), ptys);
  }
}

[[nodiscard]] AlVal xat21_nested_list(auto xs, auto ptys) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (xat21_refine_shape_p(al_head(xs), ptys)) {
    return al_head(xs);
  } else {
    const auto a = xat21_nested_refine(al_head(xs), ptys);
    if (al_is_null(a)) {
      return xat21_nested_list(al_tail(xs), ptys);
    } else {
      return a;
    }
  }
}

/// Heads a refinement predicate may never use (effects, mutation, dynamic calls): R3.
[[nodiscard]] bool xat21_impure_head_p(auto h) {
  const auto s = xat21_lc(h);
  return (al_equal(s, "setq") ||
    al_equal(s, "set!") ||
    al_equal(s, "while") ||
    al_equal(s, "funcall") ||
    al_equal(s, "apply") ||
    al_equal(s, "print") ||
    al_equal(s, "println") ||
    al_equal(s, "prin1") ||
    al_equal(s, "write-file") ||
    al_equal(s, "read-file") ||
    al_equal(s, "sys-exec") ||
    al_equal(s, "spawn") ||
    al_equal(s, "send") ||
    al_equal(s, "recv") ||
    al_equal(s, "future") ||
    al_equal(s, "await") ||
    al_equal(s, "defvar") ||
    al_equal(s, "error") ||
    al_equal(s, "xa-try") ||
    al_equal(s, "vec-set!") ||
    al_equal(s, "put!") ||
    al_equal(s, "push!"));
}

/// Binding builtins outside the Section 5.5 predicate grammar: the renamer never freshens their binders, so a
/// substituted subject or a renamed `let` name could land inside one and read the wrong binding (R3).
[[nodiscard]] bool xat21_binder_head_p(auto h) {
  const auto s = xat21_lc(h);
  return (al_equal(s, "if-some") ||
    al_equal(s, "when-some") ||
    al_equal(s, "if-match") ||
    al_equal(s, "when-match") ||
    al_equal(s, "recv-match"));
}

/// Kind test of a typed lambda parameter (the compiler's parameter guard), or nil for an unsupported type (R2).
[[nodiscard]] AlVal xat21_kind_test(auto ty, auto v) {
  const auto s = al_if(xat21_name_p(ty), [&]() { return xat21_lc(ty); }, [&]() { return ""; });
  if (al_equal(s, "i64") || al_equal(s, "fixnum")) {
    return al_list(al_sym("fixnump"), v);
  } else if (al_equal(s, "int")) {
    return al_list(al_sym("integerp"), v);
  } else if (al_equal(s, "num") || al_equal(s, "number")) {
    return al_list(al_sym("numberp"), v);
  } else if (al_equal(s, "str")) {
    return al_list(al_sym("stringp"), v);
  } else if (al_equal(s, "sym")) {
    return al_list(al_sym("symbolp"), v);
  } else if (al_equal(s, "any")) {
    return true;
  } else {
    return nullptr;
  }
}

/// Rename/reduce state: `(vec used counter param-types)` (param-types: lowercased parameter -> type key, used to
/// drop a kind test the parameter guard already established); results are `(cons t (cons expr state))` or `(cons nil msg)`.
[[nodiscard]] AlVal xat21_fresh_sym(auto rs) {
  const auto s = xat21_fresh("__xa_rf", al_at_c<0>(rs), al_at_c<1>(rs));
  return al_cons(al_sym(s), std::vector<AlVal>{
    al_put(al_at_c<0>(rs), s, true),
    al_fx_add(al_at_c<1>(rs), int64_t{1}),
    al_at_c<2>(rs),
  });
}

/// Beta-reduce, rename and purity-check a predicate under renaming map `ren` (lowercased old -> new symbol).
[[nodiscard]] AlVal xat21_rp(auto e, auto ren, auto rs, std::string ctx) {
  if (xat21_name_p(e)) {
    return al_cons(true, al_cons(al_map_get_or(ren, xat21_lc(e), e), rs));
  } else if (!(al_is_pair(e) && xat21_plist_p(e))) {
    return al_cons(true, al_cons(e, rs));
  } else if (xat21_is(al_head(e), "quote")) {
    return al_cons(true, al_cons(e, rs));
  } else if (al_is_pair(al_head(e))) {
    if (xat21_form_p(al_head(e), "lambda")) {
      return al_cons(nullptr, xat21_msg_r2(ctx));
    } else {
      return xat21_rp_list(e, ren, rs, ctx, nullptr);
    }
  } else if (xat21_is(al_head(e), "lambda")) {
    return al_cons(nullptr, xat21_msg_r2(ctx));
  } else if (xat21_is(al_head(e), "funcall") &&
    al_is_pair(al_tail(e)) &&
    xat21_form_p(al_head(al_tail(e)), "lambda")) {
    return xat21_rp_beta(e, ren, rs, ctx);
  } else if (xat21_impure_head_p(al_head(e))) {
    return al_cons(nullptr, xat21_msg_r3(ctx, al_head(e)));
  } else if ((xat21_is(al_head(e), "let") || xat21_is(al_head(e), "let*")) &&
    (xat21_plen(e) >= int64_t{3}) &&
    xat21_plist_p(al_head(al_tail(e)))) {
    return xat21_rp_let(e, ren, rs, ctx);
  } else if (xat21_is(al_head(e), "par-let") ||
    xat21_is(al_head(e), "mv-let") ||
    xat21_is(al_head(e), "bind") ||
    xat21_is(al_head(e), "match") ||
    xat21_is(al_head(e), "case") ||
    xat21_binder_head_p(al_head(e))) {
    return al_cons(nullptr, xat21_msg_r3(ctx, al_head(e)));
  } else if (xat21_is(al_head(e), "cond")) {
    return xat21_rp_cond(al_tail(e), ren, rs, ctx, nullptr);
  } else {
    return xat21_let_ok(
      (r(xat21_rp_list(al_tail(e), ren, rs, ctx, nullptr)))(),
      [&]() -> AlVal {
        const auto hd = al_if((xat21_name_p(al_head(e)) && (!xat21_special_head_p(al_head(e)))), [&]() { return al_map_get_or(ren, xat21_lc(al_head(e)), al_head(e)); }, [&]() { return al_head(e); });
        return al_cons(true, al_cons(al_cons(hd, al_head(r)), al_tail(r)));
      }()
    );
  }
}

/// `xat21-rp` over a list.
[[nodiscard]] AlVal xat21_rp_list(auto es, auto ren, auto rs, std::string ctx, auto acc) {
  if (al_is_null(es)) {
    return al_cons(true, al_cons(al_reverse(acc), rs));
  } else {
    return xat21_let_ok(
      (r(xat21_rp(al_head(es), ren, rs, ctx)))(),
      xat21_rp_list(al_tail(es), ren, al_tail(r), ctx, al_cons(al_head(r), acc))
    );
  }
}

/// `cond` clauses: every clause element, its test included, is a value position (renamed like any other).
[[nodiscard]] AlVal xat21_rp_cond(auto cs, auto ren, auto rs, std::string ctx, auto acc) {
  if (al_is_null(cs)) {
    return al_cons(true, al_cons(al_cons(al_sym("cond"), al_reverse(acc)), rs));
  } else if (al_is_pair(al_head(cs)) && xat21_plist_p(al_head(cs))) {
    return xat21_let_ok(
      (r(xat21_rp_list(al_head(cs), ren, rs, ctx, nullptr)))(),
      xat21_rp_cond(al_tail(cs), ren, al_tail(r), ctx, al_cons(al_head(r), acc))
    );
  } else {
    return al_cons(nullptr, xat21_msg_r3(ctx, al_sym("cond")));
  }
}

/// Rename `let` / `let*` binders: initializers under the outer (let) or growing (let*) map, bodies under the new one.
[[nodiscard]] AlVal xat21_rp_let(auto e, auto ren, auto rs, std::string ctx) {
  return xat21_let_ok(
    (bs(
      xat21_rp_binds(
        al_head(al_tail(e)),
        ren,
        ren,
        rs,
        ctx,
        xat21_is(al_head(e), "let*"),
        AlMap{},
        nullptr
      )
    ))(),
    [&]() -> AlVal {
      const auto ren2 = al_at_c<1>(bs);
      const auto rs2 = al_at_c<2>(bs);
      return xat21_let_ok(
        (body(xat21_rp_list(al_tail(al_tail(e)), ren2, rs2, ctx, nullptr)))(),
        al_cons(true, al_cons(al_cons(al_head(e), al_cons(al_at_c<0>(bs), al_head(body))), al_tail(body)))
      );
    }()
  );
}

/// Binding list renaming: `(cons t (vec binds new-map state))`.
[[nodiscard]] AlVal xat21_rp_binds(auto bs, auto ren0, auto ren, auto rs, std::string ctx, auto seq, auto seen, auto acc) {
  if (al_is_null(bs)) {
    return al_cons(true, std::vector<AlVal>{al_reverse(acc), ren, rs});
  } else {
    const auto b = al_head(bs);
    const auto nm = [&]() -> AlVal {
      if (al_is_pair(b) && al_is_pair(al_head(b))) {
        return al_head(al_head(b));
      } else if (al_is_pair(b)) {
        return al_head(b);
      } else {
        return b;
      }
    }();
    if (!(al_is_pair(b) && xat21_name_p(nm) && al_is_pair(al_tail(b)))) {
      return al_cons(nullptr, xat21_msg_r3(ctx, al_sym("let")));
    } else if (xat21_pred_binder_bad_p(nm)) {
      return al_cons(nullptr, xat21_msg_pred_binder(nm));
    } else if ((!al_truthy(seq)) && al_has(seen, xat21_lc(nm))) {
      return al_cons(nullptr, xat21_msg_dup("binding", nm, "let", ctx));
    } else if (al_is_pair(al_head(b)) &&
      al_is_pair(al_tail(al_head(b))) &&
      xat21_refine_shape_p(al_head(al_tail(al_head(b))), AlMap{})) {
      return al_cons(nullptr, xat21_msg_r1(al_head(al_tail(al_head(b))), ctx));
    } else {
      return xat21_let_ok(
        (iv(
          xat21_rp(
            al_nth(int64_t{1}, b),
            al_if(al_truthy(seq), [&]() { return ren; }, [&]() { return ren0; }),
            rs,
            ctx
          )
        ))(),
        [&]() -> AlVal {
          const auto fr = xat21_fresh_sym(al_tail(iv));
          const auto nb = al_if(al_is_pair(al_head(b)), [&]() { return al_list(al_cons(al_head(fr), al_tail(al_head(b))), al_head(iv)); }, [&]() { return al_list(al_head(fr), al_head(iv)); });
          return xat21_rp_binds(
            al_tail(bs),
            ren0,
            al_put(ren, xat21_lc(nm), al_head(fr)),
            al_tail(fr),
            ctx,
            seq,
            al_put(seen, xat21_lc(nm), true),
            al_cons(nb, acc)
          );
        }()
      );
    }
  }
}

/// Reduce `(funcall (lambda (p ...) body...) a ...)` to `let`, typed parameters keeping their kind test (R2 for
/// arity mismatch, `&rest`, a return annotation, a refined or unsupported parameter type).
[[nodiscard]] AlVal xat21_rp_beta(auto e, auto ren, auto rs, std::string ctx) {
  const auto lam = al_head(al_tail(e));
  const auto ps = al_nth(int64_t{1}, lam);
  const auto args = al_tail(al_tail(e));
  const auto body = al_tail(al_tail(lam));
  if ((!xat21_plist_p(ps)) ||
    (!(xat21_plen(ps) == xat21_plen(args))) ||
    al_is_null(body) ||
    (al_is_pair(body) && xat21_is(al_head(body), "->"))) {
    return al_cons(nullptr, xat21_msg_r2(ctx));
  } else {
    return xat21_let_ok(
      (ra(xat21_rp_list(args, ren, rs, ctx, nullptr)))(bs(
        xat21_beta_binds(
          ps,
          al_head(ra),
          nullptr,
          nullptr,
          ctx,
          al_at_c<2>(al_tail(ra)),
          AlMap{}
        )
      )),
      xat21_rp_beta_bind(
        al_head(bs),
        xat21_and_tests(
          al_tail(bs),
          al_if(al_is_null(al_tail(body)), [&]() { return al_head(body); }, [&]() { return al_cons(al_sym("progn"), body); })
        ),
        ren,
        al_tail(ra),
        ctx,
        nullptr
      )
    );
  }
}

/// Bind the already-renamed arguments of a reduced lambda to fresh names (the arguments are never walked twice) and
/// rename, reduce and check the body under the extended map: `(cons t (cons (let ...) rs))`.
[[nodiscard]] AlVal xat21_rp_beta_bind(auto binds, auto body, auto ren, auto rs, std::string ctx, auto acc) {
  if (al_is_null(binds)) {
    return xat21_let_ok(
      (rb(xat21_rp(body, ren, rs, ctx)))(),
      al_cons(true, al_cons(al_list(al_sym("let"), al_reverse(acc), al_head(rb)), al_tail(rb)))
    );
  } else {
    const auto fr = xat21_fresh_sym(rs);
    return xat21_rp_beta_bind(
      al_tail(binds),
      body,
      al_put(ren, xat21_lc(al_head(al_head(binds))), al_head(fr)),
      al_tail(fr),
      ctx,
      al_cons(al_list(al_head(fr), al_head(al_tail(al_head(binds)))), acc)
    );
  }
}

/// Let bindings and kind tests of a reduced lambda: `(cons t (cons binds tests))`.
[[nodiscard]] AlVal xat21_beta_binds(auto ps, auto args, auto bs, auto ts, std::string ctx, auto pts, auto seen) {
  if (al_is_null(ps)) {
    return al_cons(true, al_cons(al_reverse(bs), al_reverse(ts)));
  } else {
    const auto p = al_head(ps);
    const auto nm = al_if((al_is_pair(p) && (xat21_plen(p) == int64_t{2})), [&]() { return al_head(p); }, [&]() { return p; });
    const auto ty = al_if((al_is_pair(p) && (xat21_plen(p) == int64_t{2})), [&]() { return al_head(al_tail(p)); }, [&]() { return nullptr; });
    if ((!xat21_name_p(nm)) || xat21_is(nm, "&rest")) {
      return al_cons(nullptr, xat21_msg_r2(ctx));
    } else if (xat21_pred_binder_bad_p(nm)) {
      return al_cons(nullptr, xat21_msg_pred_binder(nm));
    } else if (al_has(seen, xat21_lc(nm))) {
      return al_cons(nullptr, xat21_msg_dup("parameter", nm, "lambda", ctx));
    } else if (!al_is_pair(p)) {
      return xat21_beta_binds(
        al_tail(ps),
        al_tail(args),
        al_cons(al_list(nm, al_head(args)), bs),
        ts,
        ctx,
        pts,
        al_put(seen, xat21_lc(nm), true)
      );
    } else if (!(al_is_null(xat21_kind_test(ty, nm)))) {
      return xat21_beta_binds(
        al_tail(ps),
        al_tail(args),
        al_cons(al_list(nm, al_head(args)), bs),
        [&]() -> AlVal {
          const auto k = xat21_kind_test(ty, nm);
          if (al_eq(k, true) || xat21_guarded_p(al_head(args), ty, pts)) {
            return ts;
          } else {
            return al_cons(k, ts);
          }
        }(),
        ctx,
        pts,
        al_put(seen, xat21_lc(nm), true)
      );
    } else {
      return al_cons(nullptr, xat21_msg_r2(ctx));
    }
  }
}

/// `(and tests... body)` or `body` alone.
[[nodiscard]] AlVal xat21_and_tests(auto ts, auto body) {
  if (al_is_null(ts)) {
    return body;
  } else {
    return al_cons(al_sym("and"), xat21_app(ts, al_list(body)));
  }
}

/// Scope-aware free-name scan (Section 5.5 rule 1): the first symbol in a value position (never a call head,
/// never quoted data, never a keyword) that is neither in `bound` nor bound by an enclosing predicate `let` /
/// `let*` (whose initializers are checked outside their own binding), or nil.
[[nodiscard]] AlVal xat21_pred_free(auto e, auto bound) {
  if (xat21_name_p(e)) {
    if (al_has(bound, xat21_lc(e)) || al_string_eq_at(xat21_lc(e), int64_t{0}, ":")) {
      return nullptr;
    } else {
      return e;
    }
  } else if (!(al_is_pair(e) && xat21_plist_p(e))) {
    return nullptr;
  } else if (xat21_is(al_head(e), "quote")) {
    return nullptr;
  } else if ((xat21_is(al_head(e), "let") || xat21_is(al_head(e), "let*")) &&
    (xat21_plen(e) >= int64_t{3}) &&
    xat21_plist_p(al_head(al_tail(e)))) {
    return xat21_pred_free_let(
      al_head(al_tail(e)),
      al_tail(al_tail(e)),
      bound,
      bound,
      xat21_is(al_head(e), "let*")
    );
  } else if (xat21_is(al_head(e), "cond")) {
    return xat21_pred_free_cond(al_tail(e), bound);
  } else if (al_is_pair(al_head(e))) {
    return xat21_pred_free_list(e, bound);
  } else {
    return xat21_pred_free_list(al_tail(e), bound);
  }
}

/// Free-name scan over a list.
[[nodiscard]] AlVal xat21_pred_free_list(auto xs, auto bound) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else {
    const auto a = xat21_pred_free(al_head(xs), bound);
    if (al_is_null(a)) {
      return xat21_pred_free_list(al_tail(xs), bound);
    } else {
      return a;
    }
  }
}

/// Free-name scan over `cond` clauses: clause tests and bodies are all value positions.
[[nodiscard]] AlVal xat21_pred_free_cond(auto cs, auto bound) {
  if (!al_is_pair(cs)) {
    return nullptr;
  } else if (al_is_pair(al_head(cs)) && xat21_plist_p(al_head(cs))) {
    const auto a = xat21_pred_free_list(al_head(cs), bound);
    if (al_is_null(a)) {
      return xat21_pred_free_cond(al_tail(cs), bound);
    } else {
      return a;
    }
  } else {
    const auto a = xat21_pred_free(al_head(cs), bound);
    if (al_is_null(a)) {
      return xat21_pred_free_cond(al_tail(cs), bound);
    } else {
      return a;
    }
  }
}

/// Free-name scan of a `let` / `let*`.
[[nodiscard]] AlVal xat21_pred_free_let(auto bs, auto body, auto outer, auto bound, auto seq) {
  if (al_is_null(bs)) {
    return xat21_pred_free_list(body, bound);
  } else {
    const auto b = al_head(bs);
    const auto nm = [&]() -> AlVal {
      if (al_is_pair(b) && al_is_pair(al_head(b))) {
        return al_head(al_head(b));
      } else if (al_is_pair(b)) {
        return al_head(b);
      } else {
        return b;
      }
    }();
    const auto a = [&]() -> AlVal {
      if (al_is_pair(b) && al_is_pair(al_tail(b))) {
        return xat21_pred_free(
          al_nth(int64_t{1}, b),
          al_if(al_truthy(seq), [&]() { return bound; }, [&]() { return outer; })
        );
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(a)) {
      return a;
    } else {
      return xat21_pred_free_let(al_tail(bs), body, outer, xat21_env_bind_set(bound, nm), seq);
    }
  }
}

/// Add a name to a bound set.
[[nodiscard]] AlVal xat21_env_bind_set(auto bound, auto nm) {
  if (xat21_name_p(nm)) {
    return al_put(bound, xat21_lc(nm), true);
  } else {
    return bound;
  }
}

/// Delegation target of the binder-only alias / field checks: the first free name of a predicate list closed over
/// `binders` (a list of symbols), with predicate-local `let` names bound in their bodies.
[[nodiscard]] AlVal xat21_pred_free_bad(auto preds, auto binders) {
  return xat21_pred_free_list(preds, xat21_names_set(binders, AlMap{}));
}

[[nodiscard]] AlVal xat21_names_set(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xat21_names_set(al_tail(xs), xat21_env_bind_set(acc, al_head(xs)));
  }
}

/// Substitute a symbol in value positions of an expression, preserving special-form heads, quotes, and let/let* shadowing.
[[nodiscard]] AlVal xat21_subst_sym(auto e, auto from, auto to) {
  if (xat21_name_p(e) && al_equal(xat21_lc(e), xat21_lc(from))) {
    return to;
  } else if (!(al_is_pair(e) && xat21_plist_p(e))) {
    return e;
  } else if (xat21_is(al_head(e), "quote")) {
    return e;
  } else if ((xat21_is(al_head(e), "let") || xat21_is(al_head(e), "let*")) &&
    (xat21_plen(e) >= int64_t{3}) &&
    xat21_plist_p(al_head(al_tail(e)))) {
    const auto is_star = xat21_is(al_head(e), "let*");
    const auto br = xat21_subst_binds(al_head(al_tail(e)), from, to, is_star, nullptr, nullptr);
    const auto nbs = al_head(br);
    const auto shad = al_tail(br);
    const auto nbody = al_if(al_truthy(shad), [&]() { return al_tail(al_tail(e)); }, [&]() { return xat21_subst_list(al_tail(al_tail(e)), from, to, nullptr); });
    return al_cons(al_head(e), al_cons(nbs, nbody));
  } else if (xat21_is(al_head(e), "cond")) {
    return al_cons(al_head(e), xat21_subst_cond(al_tail(e), from, to, nullptr));
  } else if (xat21_name_p(al_head(e)) && xat21_special_head_p(al_head(e))) {
    return al_cons(al_head(e), xat21_subst_list(al_tail(e), from, to, nullptr));
  } else {
    return xat21_subst_list(e, from, to, nullptr);
  }
}

/// Value-position substitution over `cond` clauses: every clause element (test included) is a value expression.
[[nodiscard]] AlVal xat21_subst_cond(auto cs, auto from, auto to, auto acc) {
  if (al_is_null(cs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(cs)) && xat21_plist_p(al_head(cs))) {
    return xat21_subst_cond(
      al_tail(cs),
      from,
      to,
      al_cons(xat21_subst_list(al_head(cs), from, to, nullptr), acc)
    );
  } else {
    return xat21_subst_cond(
      al_tail(cs),
      from,
      to,
      al_cons(xat21_subst_sym(al_head(cs), from, to), acc)
    );
  }
}

/// Value-position substitution over a list of expressions.
[[nodiscard]] AlVal xat21_subst_list(auto xs, auto from, auto to, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xat21_subst_list(
      al_tail(xs),
      from,
      to,
      al_cons(xat21_subst_sym(al_head(xs), from, to), acc)
    );
  }
}

/// Binder symbol name of a `let` / `let*` entry (`x` or `(x T)`), or nil.
[[nodiscard]] AlVal xat21_bind_lhs_name(auto lhs) {
  if (xat21_name_p(lhs)) {
    return lhs;
  } else if (al_is_pair(lhs) && xat21_name_p(al_head(lhs))) {
    return al_head(lhs);
  } else {
    return nullptr;
  }
}

/// Value-position substitution over `let` / `let*` binding initializers, stopping when `let*` shadows `from`.
/// Returns `(cons rewritten-binds shadowed-p)`.
[[nodiscard]] AlVal xat21_subst_binds(auto bs, auto from, auto to, auto is_star, auto shad, auto acc) {
  if (al_is_null(bs)) {
    return al_cons(al_reverse(acc), shad);
  } else {
    const auto b = al_head(bs);
    const auto nb = al_if((al_is_pair(b) && al_is_pair(al_tail(b)) && (!(al_truthy(is_star) && al_truthy(shad)))), [&]() { return al_cons(al_head(b), al_cons(xat21_subst_sym(al_nth(int64_t{1}, b), from, to), al_tail(al_tail(b)))); }, [&]() { return b; });
    const auto bn = al_if(al_is_pair(b), [&]() { return xat21_bind_lhs_name(al_head(b)); }, [&]() { return nullptr; });
    const auto nshad = al_or(
      shad,
      [&]() -> AlVal {
        return ((!al_is_null(bn)) && al_equal(xat21_lc(bn), xat21_lc(from)));
      }
    );
    return xat21_subst_binds(al_tail(bs), from, to, is_star, nshad, al_cons(nb, acc));
  }
}

/// Rename, reduce and substitute an inline refinement's predicates into one conjunction: `(cons t (cons q rs))`.
[[nodiscard]] AlVal xat21_rf_conj(auto preds, auto binder, auto subj, auto base, auto rs, std::string ctx) {
  return xat21_let_ok(
    (r(xat21_rp_list(preds, AlMap{}, xat21_rs_with(rs, xat21_lc(binder), base), ctx, nullptr)))(),
    [&]() -> AlVal {
      const auto ps = xat21_subst_list(al_head(r), binder, subj, nullptr);
      return al_cons(true, al_cons(al_if(al_is_null(al_tail(ps)), [&]() { return al_head(ps); }, [&]() { return al_cons(al_sym("and"), ps); }), std::vector<AlVal>{al_at_c<0>(al_tail(r)), al_at_c<1>(al_tail(r)), al_at_c<2>(rs)}));
    }()
  );
}

/// State with one name's static type (lowercased) set in the parameter-type map, or removed when the type is not a
/// plain name, so a stale outer type never vouches for a kind test.
[[nodiscard]] AlVal xat21_rs_with(auto rs, std::string nm, auto ty) {
  const auto m = al_if(al_is_null(al_at_c<2>(rs)), [&]() { return AlMap{}; }, [&]() { return al_at_c<2>(rs); });
  return std::vector<AlVal>{
    al_at_c<0>(rs),
    al_at_c<1>(rs),
    al_if(xat21_name_p(ty), [&]() { return al_put(m, nm, xat21_lc(ty)); }, [&]() { return al_del(m, nm); }),
  };
}

/// Rewrite one parameter spec: inline / nullable inline refinements to the binder form, binder-form predicates
/// renamed and reduced (a refused binder-form name rejected); R1 for a refinement nested below a container.
/// `(cons t (cons spec rs))`.
[[nodiscard]] AlVal xat21_rf_param(auto p, auto ptys, auto bound, auto rs, std::string ctx) {
  const auto nm = al_head(xat21_param(p));
  if (xat21_reserved_p(nm)) {
    return al_cons(nullptr, xat21_msg_reserved(nm));
  } else if (!(al_is_pair(p) && al_is_pair(al_tail(p)))) {
    return al_cons(true, al_cons(p, rs));
  } else if (al_is_null(al_tail(al_tail(p))) && xat21_refine_shape_p(al_head(al_tail(p)), ptys)) {
    return xat21_rf_checked(
      nm,
      al_head(al_head(al_tail(p))),
      al_tail(al_tail(al_head(al_tail(p)))),
      al_head(al_tail(al_head(al_tail(p)))),
      nullptr,
      ptys,
      bound,
      rs,
      ctx
    );
  } else if (al_is_null(al_tail(al_tail(p))) &&
    al_is_pair(al_head(al_tail(p))) &&
    xat21_is(al_head(al_head(al_tail(p))), "?") &&
    (xat21_plen(al_head(al_tail(p))) == int64_t{2}) &&
    xat21_refine_shape_p(al_nth(int64_t{1}, al_head(al_tail(p))), ptys)) {
    const auto ty = al_nth(int64_t{1}, al_head(al_tail(p)));
    return xat21_rf_checked(
      nm,
      al_list(al_sym("?"), al_head(ty)),
      al_tail(al_tail(ty)),
      al_head(al_tail(ty)),
      true,
      ptys,
      bound,
      rs,
      ctx
    );
  } else if (!(al_is_null(xat21_nested_refine(al_head(al_tail(p)), ptys)))) {
    return al_cons(nullptr, xat21_msg_r1(xat21_nested_refine(al_head(al_tail(p)), ptys), ctx));
  } else if (al_is_pair(al_tail(al_tail(p))) && xat21_pred_binder_bad_p(nm)) {
    return al_cons(nullptr, xat21_msg_pred_binder(nm));
  } else if (al_is_pair(al_tail(al_tail(p)))) {
    return xat21_let_ok(
      (r(xat21_rp_list(al_tail(al_tail(p)), AlMap{}, rs, ctx, nullptr)))(),
      al_cons(true, al_cons(al_cons(al_head(p), al_cons(al_head(al_tail(p)), al_head(r))), al_tail(r)))
    );
  } else {
    return al_cons(true, al_cons(p, rs));
  }
}

/// Build `(x T q)` (or the nullable form), checking reserved binders and predicate scope.
[[nodiscard]] AlVal xat21_rf_checked(auto nm, auto base, auto preds, auto binder, auto nullable, [[maybe_unused]] auto ptys, auto bound, auto rs, std::string ctx) {
  if (xat21_pred_binder_bad_p(binder)) {
    return al_cons(nullptr, xat21_msg_pred_binder(binder));
  } else {
    return xat21_let_ok(
      (c(
        xat21_rf_conj(
          preds,
          binder,
          nm,
          al_if(al_is_pair(base), [&]() { return nullptr; }, [&]() { return base; }),
          rs,
          ctx
        )
      ))(),
      [&]() -> AlVal {
        const auto free = xat21_pred_free(al_head(c), bound);
        if (!al_is_null(free)) {
          return al_cons(nullptr, xat21_msg_free(ctx, free));
        } else {
          return al_cons(true, al_cons(al_list(
            nm,
            base,
            al_if(al_truthy(nullable), [&]() { return al_list(al_sym("or"), al_list(al_sym("null"), nm), al_head(c)); }, [&]() { return al_head(c); })
          ), al_tail(c)));
        }
      }()
    );
  }
}

/// Rewrite a parameter list.
[[nodiscard]] AlVal xat21_rf_params(auto ps, auto ptys, auto bound, auto rs, std::string ctx, auto acc) {
  if (!al_is_pair(ps)) {
    return al_cons(true, al_cons(xat21_app(al_reverse(acc), ps), rs));
  } else {
    return xat21_let_ok(
      (r(xat21_rf_param(al_head(ps), ptys, bound, rs, ctx)))(),
      xat21_rf_params(al_tail(ps), ptys, bound, al_tail(r), ctx, al_cons(al_head(r), acc))
    );
  }
}

/// Rewrite a return type: `(T r p ...)` to `(T q)` with `r := result`; `(T pred)` predicates renamed; R1 nested.
[[nodiscard]] AlVal xat21_rf_ret(auto rt, auto ptys, auto bound, auto rs, std::string ctx) {
  if (xat21_refine_shape_p(rt, ptys)) {
    if (xat21_pred_binder_bad_p(al_head(al_tail(rt)))) {
      return al_cons(nullptr, xat21_msg_pred_binder(al_head(al_tail(rt))));
    } else {
      return xat21_let_ok(
        (c(
          xat21_rf_conj(
            al_tail(al_tail(rt)),
            al_head(al_tail(rt)),
            al_sym("result"),
            al_head(rt),
            rs,
            ctx
          )
        ))(),
        [&]() -> AlVal {
          const auto free = xat21_pred_free(al_head(c), al_put(bound, "result", true));
          if (!al_is_null(free)) {
            return al_cons(nullptr, xat21_msg_free(ctx, free));
          } else {
            return al_cons(true, al_cons(al_list(al_head(rt), al_head(c)), al_tail(c)));
          }
        }()
      );
    }
  } else if (al_is_pair(rt) &&
    (xat21_plen(rt) == int64_t{2}) &&
    xat21_name_p(al_head(rt)) &&
    (!xat21_type_head_p(al_head(rt))) &&
    (!(al_has(ptys, xat21_lc(al_head(rt))))) &&
    al_is_pair(al_head(al_tail(rt))) &&
    xat21_name_p(al_head(al_head(al_tail(rt)))) &&
    (!xat21_type_head_p(al_head(al_head(al_tail(rt)))))) {
    return xat21_let_ok(
      (r(xat21_rp(al_head(al_tail(rt)), AlMap{}, rs, ctx)))(),
      al_cons(true, al_cons(al_list(al_head(rt), al_head(r)), al_tail(r)))
    );
  } else if (!(al_is_null(xat21_nested_refine(rt, ptys)))) {
    return al_cons(nullptr, xat21_msg_r1(xat21_nested_refine(rt, ptys), ctx));
  } else if (xat21_refine_shape_p(xat21_unq(rt), ptys)) {
    return al_cons(nullptr, xat21_msg_r1(rt, ctx));
  } else {
    return al_cons(true, al_cons(rt, rs));
  }
}

/// Inner type of a nullable `(? T)`, else nil.
[[nodiscard]] AlVal xat21_unq(auto ty) {
  if (al_is_pair(ty) && xat21_is(al_head(ty), "?") && (xat21_plen(ty) == int64_t{2})) {
    return al_head(al_tail(ty));
  } else {
    return nullptr;
  }
}

/// Body scan: reserved binders, refined `let` / `lambda` / `match` annotations (R1).
[[nodiscard]] AlVal xat21_rf_scan(auto stk, auto ptys, std::string ctx) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (!(al_is_pair(al_head(stk)) && xat21_plist_p(al_head(stk)))) {
    return xat21_rf_scan(al_tail(stk), ptys, ctx);
  } else if (xat21_is(al_head(al_head(stk)), "quote")) {
    return xat21_rf_scan(al_tail(stk), ptys, ctx);
  } else {
    const auto e = al_head(stk);
    const auto bad = [&]() -> AlVal {
      if ((xat21_is(al_head(e), "let") ||
          xat21_is(al_head(e), "let*") ||
          xat21_is(al_head(e), "par-let")) &&
        al_is_pair(al_tail(e)) &&
        xat21_plist_p(al_head(al_tail(e)))) {
        return xat21_binds_bad(al_head(al_tail(e)), ptys, ctx);
      } else if (xat21_is(al_head(e), "lambda") &&
        al_is_pair(al_tail(e)) &&
        xat21_plist_p(al_head(al_tail(e)))) {
        return xat21_params_bad(al_head(al_tail(e)), ptys, ctx);
      } else if ((xat21_is(al_head(e), "mv-let") || xat21_is(al_head(e), "bind")) &&
        al_is_pair(al_tail(e)) &&
        xat21_plist_p(al_head(al_tail(e)))) {
        return xat21_params_bad(al_head(al_tail(e)), ptys, ctx);
      } else if ((xat21_is(al_head(e), "match") || xat21_is(al_head(e), "recv-match")) &&
        (xat21_plen(e) >= int64_t{2})) {
        return xat21_clauses_bad(al_tail(al_tail(e)), ptys, ctx);
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(bad)) {
      return bad;
    } else {
      return xat21_rf_scan(xat21_app(e, al_tail(stk)), ptys, ctx);
    }
  }
}

/// Reserved or refined binders in `match` / `recv-match` clause patterns.
[[nodiscard]] AlVal xat21_clauses_bad(auto cs, auto ptys, std::string ctx) {
  if (!al_is_pair(cs)) {
    return nullptr;
  } else if (al_is_pair(al_head(cs)) && xat21_plist_p(al_head(cs))) {
    const auto b = xat21_pat_bad(al_head(al_head(cs)), ptys, ctx);
    if (!al_is_null(b)) {
      return b;
    } else {
      return xat21_clauses_bad(al_tail(cs), ptys, ctx);
    }
  } else {
    return xat21_clauses_bad(al_tail(cs), ptys, ctx);
  }
}

/// Refused (reserved or `quote`) or refined binders in one `match` pattern.
[[nodiscard]] AlVal xat21_pat_bad(auto pat, auto ptys, std::string ctx) {
  if (al_is_pair(pat) &&
    xat21_is(al_head(pat), ":") &&
    (xat21_plen(pat) == int64_t{3}) &&
    xat21_name_p(al_nth(int64_t{1}, pat))) {
    const auto ty = al_nth(int64_t{2}, pat);
    if (xat21_pred_binder_bad_p(al_nth(int64_t{1}, pat))) {
      return xat21_msg_pred_binder(al_nth(int64_t{1}, pat));
    } else if (xat21_refine_shape_p(ty, ptys) || (!(al_is_null(xat21_nested_refine(ty, ptys))))) {
      return xat21_msg_r1(ty, ctx);
    } else {
      return nullptr;
    }
  } else if (al_is_pair(pat) && xat21_is(al_head(pat), "quote")) {
    return nullptr;
  } else if (al_is_pair(pat) && xat21_name_p(al_head(pat))) {
    return xat21_pat_list_bad(al_tail(pat), ptys, ctx);
  } else if (al_is_pair(pat)) {
    const auto a = xat21_pat_bad(al_head(pat), ptys, ctx);
    if (!al_is_null(a)) {
      return a;
    } else {
      return xat21_pat_bad(al_tail(pat), ptys, ctx);
    }
  } else if (xat21_pred_binder_bad_p(pat)) {
    return xat21_msg_pred_binder(pat);
  } else {
    return nullptr;
  }
}

/// Scan sub-patterns of a compound `match` pattern.
[[nodiscard]] AlVal xat21_pat_list_bad(auto ps, auto ptys, std::string ctx) {
  if (!al_is_pair(ps)) {
    return nullptr;
  } else {
    const auto a = xat21_pat_bad(al_head(ps), ptys, ctx);
    if (!al_is_null(a)) {
      return a;
    } else {
      return xat21_pat_list_bad(al_tail(ps), ptys, ctx);
    }
  }
}

/// Refused (reserved or `quote`) or refined `let` / `let*` / `par-let` binders: the compiler refuses such a name
/// plain or typed.
[[nodiscard]] AlVal xat21_binds_bad(auto bs, auto ptys, std::string ctx) {
  if (!al_is_pair(bs)) {
    return nullptr;
  } else {
    const auto b = al_head(bs);
    const auto nm = [&]() -> AlVal {
      if (al_is_pair(b) && al_is_pair(al_head(b))) {
        return al_head(al_head(b));
      } else if (al_is_pair(b)) {
        return al_head(b);
      } else {
        return b;
      }
    }();
    const auto ty = al_if((al_is_pair(b) && al_is_pair(al_head(b)) && al_is_pair(al_tail(al_head(b)))), [&]() { return al_head(al_tail(al_head(b))); }, [&]() { return nullptr; });
    if (xat21_pred_binder_bad_p(nm)) {
      return xat21_msg_pred_binder(nm);
    } else if ((!al_is_null(ty)) &&
      (xat21_refine_shape_p(ty, ptys) || (!(al_is_null(xat21_nested_refine(ty, ptys)))))) {
      return xat21_msg_r1(ty, ctx);
    } else {
      return xat21_binds_bad(al_tail(bs), ptys, ctx);
    }
  }
}

/// Refused or refined lambda / `mv-let` / `bind` binders; a two-element `(quote T)` binder passes, as the compiler
/// reads it as a quoted type.
[[nodiscard]] AlVal xat21_params_bad(auto ps, auto ptys, std::string ctx) {
  if (!al_is_pair(ps)) {
    return nullptr;
  } else {
    const auto p = xat21_param(al_head(ps));
    if (xat21_pred_binder_bad_p(al_head(p)) && (!xat21_quote_form_p(al_head(ps)))) {
      return xat21_msg_pred_binder(al_head(p));
    } else if ((!al_is_null(al_tail(p))) &&
      (xat21_refine_shape_p(al_tail(p), ptys) ||
        (!(al_is_null(xat21_nested_refine(al_tail(p), ptys)))))) {
      return xat21_msg_r1(al_tail(p), ctx);
    } else {
      return xat21_params_bad(al_tail(ps), ptys, ctx);
    }
  }
}

/// Names of a parameter list as a bound set.
[[nodiscard]] AlVal xat21_param_set(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return acc;
  } else {
    return xat21_param_set(al_tail(ps), xat21_env_bind_set(acc, al_head(xat21_param(al_head(ps)))));
  }
}

/// Rewrite a def-like form `(head name params [-> R] tail...)` (also trait signatures `(m params -> R ...)`, where
/// `off` is 1 instead of 2): parameters, return type, the compiler's `quote` declaration check and a body scan.
[[nodiscard]] AlVal xat21_rf_def(auto f, int64_t off, auto ptys, auto rs0) {
  const auto nm = al_nth(al_fx_sub(off, int64_t{1}), f);
  const auto ctx = xat21_lc(al_if(al_is_pair(nm), [&]() { return al_head(nm); }, [&]() { return nm; }));
  const auto ps = al_nth(off, f);
  const auto rest = xat21_drop(f, al_fx_add(off, int64_t{1}));
  const auto rt = al_if((al_is_pair(rest) && xat21_is(al_head(rest), "->") && al_is_pair(al_tail(rest))), [&]() { return al_head(al_tail(rest)); }, [&]() { return nullptr; });
  const auto rs = std::vector<AlVal>{
    al_at_c<0>(rs0),
    al_at_c<1>(rs0),
    al_if(xat21_plist_p(ps), [&]() { return xat21_param_types_map(ps, AlMap{}); }, [&]() { return nullptr; }),
  };
  const auto bound = xat21_param_set(ps, AlMap{});
  if (!xat21_plist_p(ps)) {
    return al_cons(true, al_cons(f, rs));
  } else {
    return xat21_let_ok(
      (pr(xat21_rf_params(ps, ptys, bound, rs, ctx, nullptr)))(rr(
        [&]() -> AlVal {
          if (al_is_pair(rest) && xat21_is(al_head(rest), "->") && al_is_pair(al_tail(rest))) {
            return xat21_rf_ret(
              al_head(al_tail(rest)),
              ptys,
              bound,
              xat21_rs_with(al_tail(pr), "result", xat21_unrefine(rt)),
              ctx
            );
          } else {
            return al_cons(true, al_cons(nullptr, al_tail(pr)));
          }
        }()
      )),
      [&]() -> AlVal {
        const auto bad = al_if((xat21_decl_quote_list_p(ps) || xat21_decl_quote_p(rt)), [&]() { return xat21_msg_decl_quote(ctx); }, [&]() { return xat21_rf_scan(al_list(rest), ptys, ctx); });
        const auto rest2 = al_if((al_is_pair(rest) && xat21_is(al_head(rest), "->") && al_is_pair(al_tail(rest))), [&]() { return al_cons(al_sym("->"), al_cons(al_head(rr), al_tail(al_tail(rest)))); }, [&]() { return rest; });
        if (!al_is_null(bad)) {
          return al_cons(nullptr, bad);
        } else {
          return al_cons(true, al_cons(xat21_app(xat21_take(f, off, nullptr), al_cons(al_head(pr), rest2)), al_tail(rr)));
        }
      }()
    );
  }
}

/// Rename the predicates of a refinement-shaped type in a declaration (aliases, fields), keeping its binder.
[[nodiscard]] AlVal xat21_rf_decl_ty(auto ty, auto ptys, auto rs, std::string ctx) {
  if (!(xat21_refine_shape_p(ty, ptys))) {
    return al_cons(true, al_cons(ty, rs));
  } else if (xat21_pred_binder_bad_p(al_head(al_tail(ty)))) {
    return al_cons(nullptr, xat21_msg_pred_binder(al_head(al_tail(ty))));
  } else {
    return xat21_let_ok(
      (r(xat21_rp_list(al_tail(al_tail(ty)), AlMap{}, rs, ctx, nullptr)))(),
      al_cons(true, al_cons(al_cons(al_head(ty), al_cons(al_head(al_tail(ty)), al_head(r))), al_tail(r)))
    );
  }
}

/// Rename field refinements of a struct field list or a data variant's fields.
[[nodiscard]] AlVal xat21_rf_fields(auto fs, auto ptys, auto rs, std::string ctx, auto acc) {
  if (!al_is_pair(fs)) {
    return al_cons(true, al_cons(xat21_app(al_reverse(acc), fs), rs));
  } else if (al_is_pair(al_head(fs)) && (xat21_plen(al_head(fs)) == int64_t{2})) {
    return xat21_let_ok(
      (r(xat21_rf_decl_ty(al_head(al_tail(al_head(fs))), ptys, rs, ctx)))(),
      xat21_rf_fields(
        al_tail(fs),
        ptys,
        al_tail(r),
        ctx,
        al_cons(al_list(al_head(al_head(fs)), al_head(r)), acc)
      )
    );
  } else {
    return xat21_rf_fields(al_tail(fs), ptys, rs, ctx, al_cons(al_head(fs), acc));
  }
}

/// Rename field refinements of every data variant.
[[nodiscard]] AlVal xat21_rf_variants(auto vs, auto ptys, auto rs, std::string ctx, auto acc) {
  if (!al_is_pair(vs)) {
    return al_cons(true, al_cons(xat21_app(al_reverse(acc), vs), rs));
  } else if (al_is_pair(al_head(vs)) && xat21_name_p(al_head(al_head(vs)))) {
    return xat21_let_ok(
      (r(xat21_rf_fields(al_tail(al_head(vs)), ptys, rs, ctx, nullptr)))(),
      xat21_rf_variants(
        al_tail(vs),
        ptys,
        al_tail(r),
        ctx,
        al_cons(al_cons(al_head(al_head(vs)), al_head(r)), acc)
      )
    );
  } else {
    return xat21_rf_variants(al_tail(vs), ptys, rs, ctx, al_cons(al_head(vs), acc));
  }
}

/// Rewrite trait or impl items: defs, and (traits) method signatures.
[[nodiscard]] AlVal xat21_rf_items(auto its, auto ptys, auto rs, auto sig_ok, auto acc) {
  if (!al_is_pair(its)) {
    return al_cons(true, al_cons(xat21_app(al_reverse(acc), its), rs));
  } else if (al_is_pair(al_head(its)) &&
    xat21_def_head_p(al_head(al_head(its))) &&
    (xat21_plen(al_head(its)) >= int64_t{3})) {
    return xat21_let_ok(
      (r(xat21_rf_def(al_head(its), int64_t{2}, ptys, rs)))(),
      xat21_rf_items(al_tail(its), ptys, al_tail(r), sig_ok, al_cons(al_head(r), acc))
    );
  } else if (al_truthy(sig_ok) &&
    al_is_pair(al_head(its)) &&
    xat21_name_p(al_head(al_head(its))) &&
    al_is_pair(al_tail(al_head(its))) &&
    xat21_plist_p(al_head(al_tail(al_head(its)))) &&
    (!(al_string_eq_at(xat21_lc(al_head(al_head(its))), int64_t{0}, ":")))) {
    return xat21_let_ok(
      (r(xat21_rf_def(al_head(its), int64_t{1}, ptys, rs)))(),
      xat21_rf_items(al_tail(its), ptys, al_tail(r), sig_ok, al_cons(al_head(r), acc))
    );
  } else {
    return xat21_rf_items(al_tail(its), ptys, rs, sig_ok, al_cons(al_head(its), acc));
  }
}

/// Rewrite one top-level or module form.
[[nodiscard]] AlVal xat21_rf_form(auto f, auto ptys, auto rs) {
  if (!(al_is_pair(f) && xat21_plist_p(f) && xat21_name_p(al_head(f)) && al_is_pair(al_tail(f)))) {
    return al_cons(true, al_cons(f, rs));
  } else if (xat21_is(al_head(f), "module")) {
    return xat21_let_ok(
      (r(xat21_rf_forms(al_tail(al_tail(f)), ptys, rs, nullptr)))(),
      al_cons(true, al_cons(al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_head(r))), al_tail(r)))
    );
  } else if (xat21_def_head_p(al_head(f)) && (xat21_plen(f) >= int64_t{3})) {
    return xat21_rf_def(f, int64_t{2}, ptys, rs);
  } else if (xat21_is(al_head(f), "trait")) {
    return xat21_let_ok(
      (r(xat21_rf_items(al_tail(al_tail(f)), ptys, rs, true, nullptr)))(),
      al_cons(true, al_cons(al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_head(r))), al_tail(r)))
    );
  } else if (xat21_is(al_head(f), "impl")) {
    return xat21_let_ok(
      (r(xat21_rf_items(al_tail(f), ptys, rs, nullptr, nullptr)))(),
      al_cons(true, al_cons(al_cons(al_head(f), al_head(r)), al_tail(r)))
    );
  } else if (xat21_is(al_head(f), "type") && (xat21_plen(f) == int64_t{3})) {
    return xat21_let_ok(
      (r(
        xat21_rf_decl_ty(
          al_nth(int64_t{2}, f),
          ptys,
          rs,
          al_cat("type ", xat21_lc(al_if(al_is_pair(al_nth(int64_t{1}, f)), [&]() { return al_head(al_nth(int64_t{1}, f)); }, [&]() { return al_nth(int64_t{1}, f); })))
        )
      ))(),
      al_cons(true, al_cons(al_list(al_head(f), al_nth(int64_t{1}, f), al_head(r)), al_tail(r)))
    );
  } else if (xat21_is(al_head(f), "struct") || xat21_is(al_head(f), "defstruct")) {
    return xat21_let_ok(
      (r(xat21_rf_fields(al_tail(al_tail(f)), ptys, rs, "struct", nullptr)))(),
      al_cons(true, al_cons(al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_head(r))), al_tail(r)))
    );
  } else if (xat21_is(al_head(f), "data")) {
    return xat21_let_ok(
      (r(xat21_rf_variants(al_tail(al_tail(f)), ptys, rs, "data", nullptr)))(),
      al_cons(true, al_cons(al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_head(r))), al_tail(r)))
    );
  } else {
    const auto bad = xat21_rf_scan(al_list(f), ptys, "top-level");
    if (al_is_null(bad)) {
      return al_cons(true, al_cons(f, rs));
    } else {
      return al_cons(nullptr, bad);
    }
  }
}

/// Rewrite a form list.
[[nodiscard]] AlVal xat21_rf_forms(auto fs, auto ptys, auto rs, auto acc) {
  if (!al_is_pair(fs)) {
    return al_cons(true, al_cons(al_reverse(acc), rs));
  } else {
    return xat21_let_ok(
      (r(xat21_rf_form(al_head(fs), ptys, rs)))(),
      xat21_rf_forms(al_tail(fs), ptys, al_tail(r), al_cons(al_head(r), acc))
    );
  }
}

/// Refinement front end over a raw program (modules included): `(cons t forms)` or `(cons nil diagnostic)`.
[[nodiscard]] AlVal xat21_refine_desugar(auto forms) {
  return xat21_let_ok(
    (r(
      xat21_rf_forms(
        forms,
        xat21_param_types(forms, AlMap{}),
        std::vector<AlVal>{xat21_syms(forms), int64_t{0}, nullptr},
        nullptr
      )
    ))(),
    al_cons(true, al_head(r))
  );
}

/// `alien-verify` entry for Sections 5.4 and 5.5.
[[nodiscard]] AlVal xan_t21_refine_desugar(auto forms) {
  return xat21_refine_desugar(forms);
}

/// `alien-verify` delegation target of the binder-only free-name checks (Section 5.5 rule 1).
[[nodiscard]] AlVal xan_t21_pred_free(auto preds, auto binder) {
  return xat21_pred_free_bad(preds, al_list(binder));
}

/// True when a lambda argument is a parameter whose own declared type is exactly the lambda parameter's type, so
/// the parameter guard already established the kind test.
[[nodiscard]] bool xat21_guarded_p(auto a, auto ty, auto pts) {
  return (xat21_name_p(a) &&
    (!al_is_null(pts)) &&
    al_has(pts, xat21_lc(a)) &&
    xat21_name_p(ty) &&
    al_equal(al_get(pts, xat21_lc(a)), xat21_lc(ty)));
}

/// Parameter type map of a parameter list, for `xat21-guarded-p` (a return predicate adds `result` separately).
[[nodiscard]] AlVal xat21_param_types_map(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return acc;
  } else {
    const auto p = xat21_param(al_head(ps));
    return xat21_param_types_map(
      al_tail(ps),
      al_if((xat21_name_p(al_head(p)) && xat21_name_p(al_tail(p))), [&]() { return al_put(acc, xat21_lc(al_head(p)), xat21_lc(al_tail(p))); }, [&]() { return acc; })
    );
  }
}

/// Closed-world dyn and refinement programs that must verify: `(vec name source)`.
[[nodiscard]] AlVal xat21_st_good() {
  return al_list(
    std::vector<AlVal>{
      "t21_d4_variance_ok",
      "(trait (Source s !e) (read-key ((x s) (k str)) -> i64 !e)) (struct Mem (v i64)) (struct Disk (v i64)) (impl (Source Mem) (def read-key ((x Mem) (k str)) -> i64 1)) (impl (Source Disk !fs) (def read-key ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0))) (def run ((d (dyn Source))) -> i64 (ensures (>= result 1)) (read-key d \"k\")) (def io-shell ((d Disk)) -> i64 !fs (progn (read-key (pack-dyn (Source !fs) d) \"k\") 0)) (def main () -> i64 (run (pack-dyn Source (make-Mem 1))))",
    },
    std::vector<AlVal>{
      "t21_eff_refined_ret",
      "(trait (Source s !e) (read-key ((x s)) -> i64 !e)) (struct Mem (v i64)) (impl (Source Mem) (def read-key ((x Mem)) -> i64 2)) (def run ((d (dyn Source))) -> (i64 (>= result 1)) (read-key d)) (def main () -> i64 (run (pack-dyn Source (make-Mem 1))))",
    },
    std::vector<AlVal>{
      "t21_pos_assoc",
      "(trait (Seq c) (:type Elem) (first ((x c)) -> (Elem c))) (struct Nums (n i64)) (struct Ones (n i64)) (impl (Seq Nums) (:type Elem i64) (def first ((x Nums)) -> i64 5)) (impl (Seq Ones) (:type Elem i64) (def first ((x Ones)) -> i64 1)) (def head2 ((d (dyn (Seq (= (Elem) i64))))) -> (i64 (>= result 1)) (first d)) (def main () -> i64 (+ (head2 (pack-dyn (Seq (= (Elem) i64)) (make-Nums 4))) (head2 (pack-dyn (Seq (= (Elem) i64)) (make-Ones 4)))))",
    },
    std::vector<AlVal>{
      "t21_dyn_closed_ok",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 0)))))",
    },
    std::vector<AlVal>{
      "t21_pos_dead_pack",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
    },
    std::vector<AlVal>{
      "t21_pos_default",
      "(trait (Greet s) (who ((x s)) -> i64) (def hello ((x s)) -> i64 (if (> (who x) 1) 12 11))) (struct P (n i64)) (struct Q (n i64)) (impl (Greet P) (def who ((x P)) -> i64 1)) (impl (Greet Q) (def who ((x Q)) -> i64 2) (def hello ((x Q)) -> i64 30)) (def hi ((g (dyn Greet))) -> (i64 (>= result 11)) (hello g)) (def main () -> i64 (hi (pack-dyn Greet (make-Q 1)))) (def dead () -> i64 (hi (pack-dyn Greet (make-P 1))))",
    },
    std::vector<AlVal>{
      "t21_pos_generic_pack",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def (wrap a :where (Get a)) ((x a)) -> (dyn Get) (pack-dyn Get x)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (wrap (make-One 3))))",
    },
    std::vector<AlVal>{
      "t21_pos_module",
      "(module a (export Get get-val Pt make-Pt) (trait (Get s) (get-val ((x s)) -> i64)) (struct Pt (v i64)) (impl (Get Pt) (def get-val ((x Pt)) -> i64 1))) (module b (export Pt make-Pt) (import a :as aa) (struct Pt (v i64)) (impl (aa/Get Pt) (def get-val ((x Pt)) -> i64 2))) (import a) (import b :as bb) (def run ((d (dyn a/Get))) -> (i64 (>= result 1)) (a/get-val d)) (def main () -> i64 (+ (run (pack-dyn a/Get (a/make-Pt 1))) (run (pack-dyn a/Get (bb/make-Pt 1)))))",
    },
    std::vector<AlVal>{
      "t21_pos_offset",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 (if (> (One-v x) 0) 1 0))) (impl (Get Two) (def get-val ((x Two)) -> i64 (if (> (Two-v x) 0) 1 0))) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (get-val d)) (def main () -> (list i64) (list (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 0)))))",
    },
    std::vector<AlVal>{
      "t21_pos_super",
      "(trait (Named s) (nm ((x s)) -> i64)) (trait (Shape s) :super (Named s) (area ((x s)) -> i64)) (struct Sq (w i64)) (struct Ci (r i64)) (impl (Named Sq) (def nm ((x Sq)) -> i64 1)) (impl (Named Ci) (def nm ((x Ci)) -> i64 2)) (impl (Shape Sq) (def area ((x Sq)) -> i64 4)) (impl (Shape Ci) (def area ((x Ci)) -> i64 3)) (def show ((d (dyn Shape))) -> (i64 (>= result 4)) (+ (nm d) (area d))) (def main () -> i64 (+ (show (pack-dyn Shape (make-Sq 4))) (show (pack-dyn Shape (make-Ci 1)))))",
    },
    std::vector<AlVal>{
      "t21_rf_pos_beta_let_arg",
      "(def f ((x i64 (funcall (lambda (q) (> q 0)) (let ((y x)) (+ y 1))))) -> (i64 (>= result 0)) x)",
    },
    std::vector<AlVal>{
      "t21_rf_pos_capture",
      "(type Small (i64 x (let ((y 5)) (< x y)))) (def f ((y Small)) -> (i64 (< result 5)) y)",
    },
    std::vector<AlVal>{
      "t21_rf_pos_inline",
      "(def half ((x (i64 p (and (> p 0) (< p 1000))))) -> (i64 r (>= r 0)) (/ x 2))",
    },
    std::vector<AlVal>{
      "t21_rf_pos_lambda",
      "(def g ((x i64 (funcall (lambda (q) (> q 0)) x))) -> (i64 (> result 0)) x)",
    },
    std::vector<AlVal>{
      "t21_rf_pos_lambda_typed",
      "(def g ((x i64 (funcall (lambda ((q i64)) (> q 0)) x))) -> (i64 (> result 0)) x)",
    },
    std::vector<AlVal>{
      "t21_rf_pos_let_alias",
      "(type Pos (i64 x (let ((y (- x 1))) (>= y 0)))) (def f ((a Pos)) -> (i64 (> result 0)) a)",
    },
    std::vector<AlVal>{
      "t21_rf_pos_mod_param_type",
      "(module m (export MyPair make-MyPair MyPair-a) (struct (MyPair a b) (a a) (b b))) (import m) (struct Foo (v i64)) (def f ((p (m/MyPair Foo (list i64)))) -> (i64 (>= result 0)) 1)",
    },
    std::vector<AlVal>{
      "t21_rf_pos_params",
      "(def sub2 ((a (i64 q (and (> q 0) (< q 1000)))) (b (i64 p (and (< p a) (> p 0))))) -> (i64 r (> r 0)) (- a b))",
    },
    std::vector<AlVal>{
      "t21_pos_cross_dyn",
      "(trait (Get a) (get-val ((x a)) -> i64 (ensures (>= result 1)))) (trait (Use a) (use-it ((x a) (g (dyn Get))) -> i64 (ensures (>= result 1)))) (struct One (v i64)) (struct U1 (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Use U1) (def use-it ((x U1) (g (dyn Get))) -> i64 (get-val g))) (def run ((u (dyn Use)) (g (dyn Get))) -> (i64 (>= result 1)) (use-it u g)) (def main () -> i64 (run (pack-dyn Use (make-U1 0)) (pack-dyn Get (make-One 1))))",
    },
    std::vector<AlVal>{
      "t21_pos_match_ctor_pack",
      "(trait (Get a) (get-val ((x a)) -> i64)) (data Opt (Non) (Som (v i64))) (impl (Get Opt) (def get-val ((x Opt)) -> i64 (match x ((Som v) 1) (Non 0)))) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (get-val d)) (def f ((o Opt)) -> i64 (match o ((Som v) (run (pack-dyn Get (Som 1)))) (Non 0))) (def main () -> i64 (f (Som 1)))",
    },
    std::vector<AlVal>{
      "t21_rf_pos_callhead_let",
      "(def f ((x (i64 let (let ((y let)) (> y 0))))) -> (i64 (> result 0)) x)",
    },
    std::vector<AlVal>{
      "t21_rf_pos_callhead_if",
      "(def f ((x (i64 if (if (> if 0) t nil)))) -> (i64 (> result 0)) x)",
    },
    std::vector<AlVal>{
      "t21_rf_pos_quote_param",
      "(def f ((quote i64)) -> (i64 (> result 0)) (requires (> quote 0)) quote)",
    },
    std::vector<AlVal>{
      "t21_rf_pos_quote_param_inline",
      "(def f ((quote (i64 v (> v 0)))) -> (i64 (> result 0)) quote)",
    }
  );
}

/// Kernel negatives `(vec name source spec witness)`: the false contract must be refuted at theorem `spec`; a
/// non-nil `witness` is a Lean proposition (the claim's negation on a concrete packed value) proved by `decide`.
[[nodiscard]] AlVal xat21_st_refuted() {
  return al_list(
    std::vector<AlVal>{
      "t21_neg_alias_pred_pack",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (type Sneaky (i64 x (> (run (pack-dyn Get (make-Two 0))) x))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)",
    },
    std::vector<AlVal>{
      "t21_neg_assoc_palias",
      "(type (Id a) a) (trait (Seq c) (:type Elem) (first ((x c)) -> (Elem c))) (struct One (v i64)) (struct Two (v i64)) (impl (Seq One) (:type Elem i64) (def first ((x One)) -> i64 1)) (impl (Seq Two) (:type Elem (Id i64)) (def first ((x Two)) -> (Id i64) 2)) (def run ((d (dyn (Seq (= (Elem) i64))))) -> (i64 (= result 1)) (first d)) (def main () -> i64 (+ (run (pack-dyn (Seq (= (Elem) i64)) (make-One 0))) (run (pack-dyn (Seq (= (Elem) i64)) (make-Two 0)))))",
      "run_spec",
      nullptr,
    },
    std::vector<AlVal>{
      "t21_neg_dyn_const",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 0)))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)",
    },
    std::vector<AlVal>{
      "t21_neg_eff_refined_ret",
      "(trait (Source s !e) (read-key ((x s)) -> i64 !e)) (struct Mem (v i64)) (impl (Source Mem) (def read-key ((x Mem)) -> i64 2)) (def run ((d (dyn Source))) -> (i64 (>= result 3)) (read-key d)) (def main () -> i64 (run (pack-dyn Source (make-Mem 1))))",
      "run_spec",
      "¬ (run_typed (XaDynSource.__xa_dync_source__mem (Mem.mk 1)) ≥ 3)",
    },
    std::vector<AlVal>{
      "t21_neg_dyn_dead_pack",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def dead () -> i64 (run (pack-dyn Get (make-Two 0)))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)",
    },
    std::vector<AlVal>{
      "t21_neg_default",
      "(trait (Greet s) (who ((x s)) -> i64) (def hello ((x s)) -> i64 (if (> (who x) 1) 12 11))) (struct P (n i64)) (struct Q (n i64)) (impl (Greet P) (def who ((x P)) -> i64 1)) (impl (Greet Q) (def who ((x Q)) -> i64 2) (def hello ((x Q)) -> i64 30)) (def hi ((g (dyn Greet))) -> (i64 (<= result 20)) (hello g)) (def main () -> i64 (hi (pack-dyn Greet (make-Q 1)))) (def dead () -> i64 (hi (pack-dyn Greet (make-P 1))))",
      "hi_spec",
      "¬ (hi_typed (XaDynGreet.__xa_dync_greet__q (Q.mk 1)) ≤ 20)",
    },
    std::vector<AlVal>{
      "t21_neg_dyn_default_method_pack",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (trait (Mk a) (mk ((x a)) -> i64) (def mk2 ((x a)) -> i64 (get-val (pack-dyn Get (make-Two 0))))) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (impl (Mk One) (def mk ((x One)) -> i64 0)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)",
    },
    std::vector<AlVal>{
      "t21_neg_dyn_generic_pack",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def (wrap a :where (Get a)) ((x a)) -> (dyn Get) (pack-dyn Get x)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (wrap (make-One 3))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)",
    },
    std::vector<AlVal>{
      "t21_neg_dyn_impl_body_pack",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (trait (Mk a) (mk ((x a)) -> i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (impl (Mk One) (def mk ((x One)) -> i64 (get-val (pack-dyn Get (make-Two 0))))) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)",
    },
    std::vector<AlVal>{
      "t21_neg_module",
      "(module a (export Get get-val Pt make-Pt) (trait (Get s) (get-val ((x s)) -> i64)) (struct Pt (v i64)) (impl (Get Pt) (def get-val ((x Pt)) -> i64 1))) (module b (export Pt make-Pt) (import a :as aa) (struct Pt (v i64)) (impl (aa/Get Pt) (def get-val ((x Pt)) -> i64 2))) (import a) (import b :as bb) (def run ((d (dyn a/Get))) -> (i64 (= result 1)) (a/get-val d)) (def main () -> i64 (+ (run (pack-dyn a/Get (a/make-Pt 1))) (run (pack-dyn a/Get (bb/make-Pt 1)))))",
      "run_spec",
      nullptr,
    },
    std::vector<AlVal>{
      "t21_neg_dyn_offset",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 (if (> (One-v x) 0) 1 0))) (impl (Get Two) (def get-val ((x Two)) -> i64 (if (> (Two-v x) 0) 1 -1))) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (get-val d)) (def main () -> (list i64) (list (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 0)))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) ≥ 0)",
    },
    std::vector<AlVal>{
      "t21_neg_shadow_lambda",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def hide ((x One)) -> i64 !io (funcall (lambda ((x Two)) -> i64 (run (pack-dyn Get x))) (make-Two 0))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)",
    },
    std::vector<AlVal>{
      "t21_neg_dyn_shadow_let",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def hide ((x One)) -> i64 (let ((x (make-Two 0))) (run (pack-dyn Get x)))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)",
    },
    std::vector<AlVal>{
      "t21_neg_shadow_letstar",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def hide ((y i64)) -> i64 (let* ((x (make-One 1)) (x (make-Two 1))) (run (pack-dyn Get x)))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)",
    },
    std::vector<AlVal>{
      "t21_neg_super",
      "(trait (Named s) (nm ((x s)) -> i64)) (trait (Shape s) :super (Named s) (area ((x s)) -> i64)) (struct Sq (w i64)) (struct Ci (r i64)) (impl (Named Sq) (def nm ((x Sq)) -> i64 1)) (impl (Named Ci) (def nm ((x Ci)) -> i64 2)) (impl (Shape Sq) (def area ((x Sq)) -> i64 4)) (impl (Shape Ci) (def area ((x Ci)) -> i64 3)) (def show ((d (dyn Shape))) -> (i64 (= result 6)) (+ (nm d) (area d))) (def main () -> i64 (+ (show (pack-dyn Shape (make-Sq 4))) (show (pack-dyn Shape (make-Ci 1)))))",
      "show_v_spec",
      "¬ (show_v_typed (XaDynShape.__xa_dync_shape__sq (Sq.mk 4)) = 6)",
    },
    std::vector<AlVal>{
      "t21_neg_dyn_two_values",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d1 (dyn Get)) (d2 (dyn Get))) -> (i64 (= result 0)) (- (get-val d1) (get-val d2))) (def main () -> i64 (run (pack-dyn Get (make-One 3)) (pack-dyn Get (make-Two 0))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__one (One.mk 0)) (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 0)",
    },
    std::vector<AlVal>{
      "t21_neg_refine_capture",
      "(type Small (i64 x (let ((y 5)) (< x y)))) (def f ((y Small)) -> (i64 (> result 100)) y)",
      "f_spec",
      "¬ (f_typed 0 (by decide) > 100)",
    },
    std::vector<AlVal>{
      "t21_rf_neg_inline",
      "(def half ((x (i64 p (and (> p 0) (< p 1000))))) -> (i64 r (>= r 10)) (/ x 2))",
      "half_spec",
      "¬ (half_typed 1 (by decide) ≥ 10)",
    },
    std::vector<AlVal>{
      "t21_rf_neg_lambda",
      "(def g ((x i64 (funcall (lambda (q) (> q 0)) x))) -> (i64 (> result 1)) x)",
      "g_spec",
      "¬ (g_typed 1 (by decide) > 1)",
    },
    std::vector<AlVal>{
      "t21_rf_neg_lambda_typed",
      "(def g ((x i64 (funcall (lambda ((q i64)) (> q 0)) x))) -> (i64 (> result 1)) x)",
      "g_spec",
      "¬ (g_typed 1 (by decide) > 1)",
    },
    std::vector<AlVal>{
      "t21_rf_neg_let_alias",
      "(type Pos (i64 x (let ((y (- x 1))) (>= y 0)))) (def f ((a Pos)) -> (i64 (> result 1)) a)",
      "f_spec",
      "¬ (f_typed 1 (by decide) > 1)",
    },
    std::vector<AlVal>{
      "t21_neg_default_self_dyn",
      "(trait (Get a) (get-val ((x a)) -> i64) (def as-dyn ((x a)) -> (dyn Get) (pack-dyn Get x))) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (as-dyn (make-One 1))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)",
    },
    std::vector<AlVal>{
      "t21_neg_bind_typed_shadow",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def f ((a One)) -> i64 (bind ((a Two) (n i64)) (values (make-Two 0) 0) (run (pack-dyn Get a)))) (def main () -> i64 (+ (run (pack-dyn Get (make-One 1))) (f (make-One 1))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)",
    }
  );
}

/// Fail-closed programs `(vec name source expected-substring)` (D1 to D9, R1 to R3, reserved binders, free names).
[[nodiscard]] AlVal xat21_st_bad() {
  return al_list(
    std::vector<AlVal>{
      "t21_d1_match_shadow",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (data Opt (Non) (Som (v Two))) (def hide ((o Opt) (x One)) -> i64 (match o ((Som x) (run (pack-dyn Get x))) (_ 0))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
      "cannot determine the concrete type",
    },
    std::vector<AlVal>{
      "t21_d1_untyped",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def mk (x) (pack-dyn Get x)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
      "Unmodelled dyn pack site: cannot determine the concrete type packed at (pack-dyn get ...) in defun mk",
    },
    std::vector<AlVal>{
      "t21_d2_generic_struct",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (struct (Bx a) (v a)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (impl (a :where (Get a)) (Get (Bx a)) (def get-val ((x (Bx a))) -> i64 (get-val (Bx-v x)))) (def (mk a :where (Get a)) ((x a)) -> (dyn Get) (pack-dyn Get (make-Bx x))) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
      "leaves type parameter a unresolved within the instance budget",
    },
    std::vector<AlVal>{
      "t21_d2_pimpl_tparam",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (struct (Bx a) (v a)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (impl (a :where (Get a)) (Get (Bx a)) (def get-val ((x (Bx a))) -> i64 (get-val (Bx-v x)))) (def (wrap a :where (Get a)) ((x a)) -> (dyn Get) (pack-dyn Get x)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (wrap (make-One 3))))",
      "leaves type parameter a unresolved within the instance budget",
    },
    std::vector<AlVal>{
      "t21_d3_nopack",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d))",
      "Unmodelled dyn value: (dyn get) has no pack site in the verified program (needed by defun run)",
    },
    std::vector<AlVal>{
      "t21_d4_impure",
      "(trait (Source s !e) (read-key ((x s) (k str)) -> i64 !e)) (struct Mem (v i64)) (struct Disk (v i64)) (impl (Source Mem) (def read-key ((x Mem) (k str)) -> i64 1)) (impl (Source Disk !fs) (def read-key ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0))) (def run ((d (dyn (Source !fs)))) -> i64 !fs (read-key d \"k\")) (def pure-run ((d (dyn (Source !fs)))) -> (i64 (>= result 0)) 0) (def main () -> i64 !fs (+ (run (pack-dyn (Source !fs) (make-Disk 1))) (run (pack-dyn (Source !fs) (make-Mem 1)))))",
      "Unmodelled dyn value: (dyn source) packs disk, whose method read-key is impure",
    },
    std::vector<AlVal>{
      "t21_d4_nested_effect_list",
      "(trait (Tag s) (tag ((x s)) -> i64)) (trait (Source s !e) :super (Tag s) (read-key ((x s) (k str)) -> i64 !e)) (struct Mem (v i64)) (struct Disk (v i64)) (impl (Tag Mem) (def tag ((x Mem)) -> i64 1)) (impl (Tag Disk) (def tag ((x Disk)) -> i64 2)) (impl (Source Mem) (def read-key ((x Mem) (k str)) -> i64 1)) (impl (Source Disk !fs) (def read-key ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 2))) (def run ((d (dyn (Source ((!fs)))))) -> (i64 (= result 1)) (tag d)) (def main () -> i64 !io (+ (run (pack-dyn (Source ((!fs))) (make-Mem 1))) (run (pack-dyn (Source ((!fs))) (make-Disk 1)))))",
      "Unmodelled dyn value: (dyn source) packs disk, whose method read-key is impure",
    },
    std::vector<AlVal>{
      "t21_d5_any_field",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (struct ABox (f any)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get ABox) (def get-val ((x ABox)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-ABox 1)))))",
      "which contains a any value",
    },
    std::vector<AlVal>{
      "t21_d5_fn_field",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (struct FBox (f (fn (i64) i64))) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get FBox) (def get-val ((x FBox)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-FBox (lambda ((v i64)) -> i64 v))))))",
      "Unmodelled dyn value: (dyn get) packs fbox, which contains a fn value",
    },
    std::vector<AlVal>{
      "t21_d6_exported",
      "(module a (export Get get-val Pt make-Pt) (trait (Get s) (get-val ((x s)) -> i64)) (struct Pt (v i64)) (impl (Get Pt) (def get-val ((x Pt)) -> i64 1))) (import a) (def run ((d (dyn a/Get))) -> (i64 (>= result 1)) (a/get-val d)) (def lib-use () -> i64 (run (pack-dyn a/Get (a/make-Pt 1))))",
      "is exported and the verified input is not a whole program, so its pack sites are not closed",
    },
    std::vector<AlVal>{
      "t21_d7_meta",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (__xa_impl_meta \"other_unit\" get three) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
      "Unmodelled dyn value: (dyn get) may be packed by precompiled unit",
    },
    std::vector<AlVal>{
      "t21_d8_rec",
      "(trait (Get a) (get-val ((x a) (n i64)) -> i64)) (struct One (v i64)) (def walk ((n i64)) -> i64 (if (<= n 0) 0 (get-val (pack-dyn Get (make-One 1)) (- n 1)))) (impl (Get One) (def get-val ((x One) (n i64)) -> i64 (walk n))) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (get-val d 3)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
      "Unmodelled dyn recursion: walk reaches itself through (dyn get) with no termination measure",
    },
    std::vector<AlVal>{
      "t21_d9_budget",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (+ (get-val d) (get-val d) (get-val d) (get-val d) (get-val d) (get-val d) (get-val d) (get-val d) (get-val d))) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 3)))))",
      "exceeds the closed-world budget (512 cases)",
    },
    std::vector<AlVal>{
      "t21_thread_bad_pack_dyn",
      "(def f ((x i64)) -> i64 (ensures (= result x)) (->> x (pack-dyn Foo)))",
      "Invalid ->> step:",
    },
    std::vector<AlVal>{
      "t21_thread_bad_if_some",
      "(def f ((x (? i64))) -> i64 (->> x (if-some (v 1) v)))",
      "Invalid ->> step:",
    },
    std::vector<AlVal>{
      "t21_law_dyn",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (law lget ((d (dyn Get))) (get-val d) (get-val d)) (def bad ((d (dyn Get))) -> i64 0) (def main () -> i64 (bad (pack-dyn Get (make-One 3))))",
      "(dyn get) in law lget",
    },
    std::vector<AlVal>{
      "t21_rf_free",
      "(def f ((x (i64 p (> p z)))) -> i64 x)",
      "uses the free name 'z'",
    },
    std::vector<AlVal>{
      "t21_rf_r1_container",
      "(def f ((xs (list (i64 p (> p 0))))) -> i64 0)",
      "Unmodelled refinement: inline refinement type",
    },
    std::vector<AlVal>{
      "t21_rf_r1_let",
      "(def f ((x i64)) -> i64 (let (((y (i64 p (> p 0))) x)) y))",
      "Unmodelled refinement: inline refinement type",
    },
    std::vector<AlVal>{
      "t21_rf_r2",
      "(def f ((x i64 (let ((g (lambda (q) q))) (> x 0)))) -> i64 x)",
      "a lambda is supported only as (funcall (lambda ...) args)",
    },
    std::vector<AlVal>{
      "t21_rf_r3",
      "(def f ((x i64 (let ((y 1)) (setq y 2) (> x y)))) -> i64 x)",
      "setq is not a pure modelled operation",
    },
    std::vector<AlVal>{
      "t21_rf_r3_if_some",
      "(def f ((o (? i64)) (x (i64 b (if-some (x o) (< b x) t)))) -> (i64 (= result 0)) (if (null o) 0 1))",
      "if-some is not a pure modelled operation",
    },
    std::vector<AlVal>{
      "t21_rf_r3_when_some_let",
      "(def g ((o (? i64)) (x i64 (let ((y 100)) (or (null o) (when-some (y o) (< x y)))))) -> (i64 (< result 100)) (if (null o) 0 x))",
      "when-some is not a pure modelled operation",
    },
    std::vector<AlVal>{
      "t21_rf_r3_if_match",
      "(data Opt (Som (v i64)) (Non)) (def f ((o Opt) (x (i64 b (if-match (Som x) o (< b x) t)))) -> (i64 (= result 0)) (match o ((Som v) 1) (_ 0)))",
      "if-match is not a pure modelled operation",
    },
    std::vector<AlVal>{
      "t21_rf_reserved",
      "(def f ((x i64)) -> i64 (let ((__xa_q x)) __xa_q))",
      "Invalid binder __xa_q: the __xa_ prefix is reserved",
    },
    std::vector<AlVal>{
      "t21_rf_reserved_inline",
      "(def f ((x (i64 __xa_p (> __xa_p 0)))) -> i64 x)",
      "Invalid binder __xa_p: the __xa_ prefix is reserved",
    },
    std::vector<AlVal>{
      "t21_rf_reserved_type",
      "(type Bad (i64 __xa_v (> __xa_v 0))) (def f ((x Bad)) -> i64 x)",
      "Invalid binder __xa_v: the __xa_ prefix is reserved",
    },
    std::vector<AlVal>{
      "t21_rf_reserved_match",
      "(data Opt (Non) (Som (v i64))) (def f ((o Opt)) -> i64 (match o ((Som __xa_v) __xa_v) (_ 0)))",
      "Invalid binder __xa_v: the __xa_ prefix is reserved",
    },
    std::vector<AlVal>{
      "t21_rf_dup_let",
      "(def f ((x i64 (let ((y x) (y 5)) (> y 0)))) -> i64 x)",
      "Duplicate binding y in let",
    },
    std::vector<AlVal>{
      "t21_rf_dup_lambda",
      "(def f ((x i64 (funcall (lambda (q q) (> q 0)) x 5))) -> i64 x)",
      "Duplicate parameter q in lambda",
    },
    std::vector<AlVal>{
      "t21_rf_free_cond",
      "(def f ((x (i64 p (cond (z (> p 0)) (t (> p 1)))))) -> i64 x)",
      "uses the free name 'z'",
    },
    std::vector<AlVal>{
      "t21_rf_quote_binder",
      "(def f ((x (i64 quote (> quote 0)))) -> (i64 (> result 0)) x)",
      "Invalid binder quote: the compiler cannot bind the name of the quote form",
    },
    std::vector<AlVal>{
      "t21_rf_quote_let",
      "(def f ((x (i64 p (let ((QUOTE (> p 0))) quote)))) -> (i64 (> result 0)) x)",
      "Invalid binder quote: the compiler cannot bind the name of the quote form",
    },
    std::vector<AlVal>{
      "t21_rf_quote_ret",
      "(def f ((x i64)) -> (i64 quote (> quote 0)) (if (> x 0) x 1))",
      "Invalid binder quote: the compiler cannot bind the name of the quote form",
    },
    std::vector<AlVal>{
      "t21_rf_quote_lambda",
      "(def f ((x (i64 p (funcall (lambda (quote) (> quote 0)) p)))) -> (i64 (> result 0)) x)",
      "Invalid binder quote: the compiler cannot bind the name of the quote form",
    },
    xat21_st_qbind(
      "t21_rf_quote_requires_let",
      "(def f ((x i64)) -> (i64 (> result 0)) (requires (let ((quote (> x 0))) quote)) x)"
    ),
    xat21_st_qbind(
      "t21_rf_quote_requires_let_uc",
      "(def f ((x i64)) -> (i64 (> result 0)) (requires (let ((QUOTE (> x 0))) quote)) x)"
    ),
    xat21_st_qbind(
      "t21_rf_quote_ensures_let",
      "(def f ((x i64)) -> i64 (ensures (let ((quote (> result 0))) quote)) (if (> x 0) x 1))"
    ),
    xat21_st_qbind(
      "t21_rf_quote_ensures_letstar",
      "(def f ((x i64)) -> i64 (ensures (let* ((a (> result 0)) (quote a)) quote)) (if (> x 0) x 1))"
    ),
    xat21_st_qbind(
      "t21_rf_quote_decreases_let",
      "(def f ((n i64)) -> i64 (requires (>= n 0)) (decreases (let ((quote n)) quote)) (if (= n 0) 0 (f (- n 1))))"
    ),
    xat21_st_qbind(
      "t21_rf_quote_body_let",
      "(def f ((x i64)) -> (i64 (> result 0)) (let ((quote 1)) (if (> x 0) x quote)))"
    ),
    xat21_st_qbind(
      "t21_rf_quote_body_letstar",
      "(def f ((x i64)) -> (i64 (> result 0)) (let* ((quote 1)) (if (> x 0) x quote)))"
    ),
    xat21_st_qbind(
      "t21_rf_quote_body_parlet",
      "(def f ((x i64)) -> (i64 (> result 0)) (par-let ((quote 1)) (if (> x 0) x quote)))"
    ),
    xat21_st_qbind(
      "t21_rf_quote_body_typed_let",
      "(def f ((x i64)) -> (i64 (> result 0)) (let (((quote i64) 1)) (if (> x 0) x quote)))"
    ),
    xat21_st_qbind(
      "t21_rf_quote_param_binder",
      "(def f ((quote i64 (> quote 0))) -> (i64 (> result 0)) quote)"
    ),
    xat21_st_qbind(
      "t21_rf_quote_param_binder_uc",
      "(def f ((QUOTE i64 (> quote 0))) -> (i64 (> result 0)) quote)"
    ),
    xat21_st_qbind(
      "t21_rf_quote_mv_let",
      "(def f ((x i64)) -> (i64 (> result 0)) (mv-let (quote b) (values 1 2) (if (> x 0) x quote)))"
    ),
    xat21_st_qbind(
      "t21_rf_quote_bind",
      "(def f ((x i64)) -> (i64 (> result 0)) (bind (quote b) (values 1 2) (if (> x 0) x quote)))"
    ),
    xat21_st_qbind(
      "t21_rf_quote_match",
      "(data Opt (Non) (Som (v i64))) (def f ((o Opt)) -> (i64 (>= result 0)) (match o ((Som quote) (if (> quote 0) quote 0)) (_ 0)))"
    ),
    std::vector<AlVal>{
      "t21_rf_quote_sig_param_pred",
      "(def f ((quote i64) (y i64 (> y quote))) -> (i64 (> result 0)) (requires (> quote 0)) y)",
      "Invalid quote in the signature of f: the compiler refuses the quote symbol in a parameter or return type",
    },
    std::vector<AlVal>{
      "t21_rf_quote_sig_inline_pred",
      "(def f ((quote i64) (y (i64 v (> v quote)))) -> (i64 (> result 0)) (requires (> quote 0)) y)",
      "Invalid quote in the signature of f: the compiler refuses the quote symbol in a parameter or return type",
    },
    std::vector<AlVal>{
      "t21_rf_quote_sig_ret_pred",
      "(def f ((quote i64)) -> (i64 (>= result quote)) quote)",
      "Invalid quote in the signature of f: the compiler refuses the quote symbol in a parameter or return type",
    }
  );
}

/// Fail-closed case `(vec name source text)` expecting the exact refused `quote` binder diagnostic.
[[nodiscard]] AlVal xat21_st_qbind(std::string name, std::string src) {
  return std::vector<AlVal>{
    name,
    src,
    "Invalid binder quote: the compiler cannot bind the name of the quote form",
  };
}

