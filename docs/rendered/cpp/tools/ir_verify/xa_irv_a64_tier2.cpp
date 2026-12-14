// [Alien pure view (cpp) | 196 fns, 0 structs | 0 effectful]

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
inline std::vector<AlVal> al_vec_make(int64_t n, AlVal v) { return std::vector<AlVal>(static_cast<std::size_t>(n > 0 ? n : 0), std::move(v)); }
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
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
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

[[nodiscard]] AlVal xav_t2_find_sec_loop(auto xs, std::string tag);
[[nodiscard]] AlVal xav_t2_recompute_loop(std::string arch, bool v2_p, int64_t gcap, int64_t fcap, auto reps, int64_t pos, int64_t gi, int64_t fi, int64_t t2, int64_t ei, auto acc);
[[nodiscard]] AlVal xav_t2_lmod_funcs_loop(auto items, auto acc);
[[nodiscard]] AlVal xav_t2_find_fn_loop(auto afns, std::string fn_name);
[[nodiscard]] AlVal xav_t2_param_reps(auto ps, auto acc);
[[nodiscard]] std::tuple<bool, std::string> xav_t2_check_air_abi_fns(auto afns, auto fmap);
[[nodiscard]] std::tuple<bool, std::string> xav_t2_check_air_abi_blks(std::string fnm, auto blks, auto fmap);
[[nodiscard]] std::tuple<bool, std::string> xav_t2_check_air_abi_body(std::string fnm, auto forms, auto fmap);
[[nodiscard]] AlVal xav_t2_scan_air_body(std::string arch, auto forms, auto acc, int64_t maxm, bool bad_tc);
[[nodiscard]] bool xav_t2_blks_use_p(auto blks, std::string pnm);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_t2_check_entry_rows(std::string arch, std::string fn_name, auto rows, int64_t s0, int64_t e0, int64_t m_in, auto slot_m, auto imap, auto seen, auto cdefs);
[[nodiscard]] std::tuple<AlVal, AlVal> xav_t2_check_no_stray_in_loads(std::string arch, std::string fn_name, auto imap, int64_t i, int64_t n, int64_t s0, int64_t e0, int64_t m_in);
[[nodiscard]] bool xav_t2_str_lt_loop(std::string a, std::string b, int64_t i, int64_t na, int64_t nb);
[[nodiscard]] AlVal xav_t2_air_switch_succs(auto cases, auto acc);
[[nodiscard]] AlVal xav_t2_air_tok_params(auto ps, auto acc);
[[nodiscard]] bool xav_t2_air_heap_write_p(std::string op, auto rhs);
[[nodiscard]] AlVal xav_t2_air_tok_blks(auto blks, auto hdirty, auto in_ccnt, auto in_pc, auto in_us, auto acc, auto f64v);
[[nodiscard]] AlVal xav_t2_air_call_name(auto op);
[[nodiscard]] AlVal xav_t2_air_tok_body(auto forms, std::string bnm, int64_t si, auto acc, auto ccnt, auto f64v, bool hclean, auto pc, auto us);
[[nodiscard]] bool xav_t2_cc_key_p(auto k);
[[nodiscard]] bool xav_t2_tmap_eq_p(auto ks, auto m1, auto m2);
[[nodiscard]] AlVal xav_t2_push_catch_edges(auto hks, auto ct, auto act1, auto acc);
[[nodiscard]] AlVal xav_t2_set_union(auto ks, auto m1, auto m2);
[[nodiscard]] AlVal xav_t2_collect_slot_idxs(auto slots, auto acc);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_t2_check_call_slots(std::string arch, std::string fn_name, auto slots, int64_t cidx, int64_t mc, auto svmap, auto imap, auto air_toks, auto snaps, auto seen, auto tok_vids, auto used);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_t2_check_calls_loop(std::string arch, std::string fn_name, auto recs, auto acs, auto imap, int64_t n, int64_t out_bytes, auto pset, auto snaps, auto uc, auto us);
[[nodiscard]] std::tuple<AlVal, AlVal> xav_t2_check_no_stray_out_stores(std::string arch, std::string fn_name, auto imap, int64_t i, int64_t n, int64_t out_bytes, auto used);
[[nodiscard]] std::tuple<AlVal, AlVal> xav_t2_check_raw_mv_no_tc_loop(std::string arch, std::string fn_name, auto imap, int64_t i, int64_t n, bool has_call);
[[nodiscard]] std::vector<AlVal> xav_t2_list_to_vec(auto xs);
[[nodiscard]] std::tuple<bool, std::string> xav_tier2_verify_loop(std::string arch, auto fents, auto pos_afns, auto fmap, auto seen_afns, bool v2_p, bool has_lmod, auto lbl_to_air);

/// Extract the first section tagged `tag` from an `(ev 1 ...)` evidence element, or nil.
[[nodiscard]] AlVal xav_t2_find_ev_sec(auto ev, std::string tag) {
  if (!(al_is_pair(ev) &&
    (xav_list_len(ev) >= int64_t{2}) &&
    al_equal(xav_air_id(al_head(ev)), "ev"))) {
    return nullptr;
  } else {
    return xav_t2_find_sec_loop(al_tail(al_tail(ev)), tag);
  }
}

/// Tail loop finding a section tagged `tag` in evidence sections `xs`.
// local
[[nodiscard]] AlVal xav_t2_find_sec_loop(auto xs, std::string tag) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_is_pair(al_head(xs)) && al_equal(xav_air_id(al_head(al_head(xs))), tag)) {
    return al_head(xs);
  } else {
    return xav_t2_find_sec_loop(al_tail(xs), tag);
  }
}

/// Extract the `(tier2-v1 ...)` section from an `(ev 1 ...)` evidence element, or nil.
[[nodiscard]] AlVal xav_t2_find_section(auto ev) {
  return xav_t2_find_ev_sec(ev, "tier2-v1");
}

/// Extract the AIR function name from an `(ev 1 ... (air-fn NAME) ...)` evidence element, or nil.
[[nodiscard]] AlVal xav_t2_find_air_fn_tag(auto ev) {
  const auto s = xav_t2_find_ev_sec(ev, "air-fn");
  if (al_is_pair(s) && (xav_list_len(s) == int64_t{2})) {
    return xav_air_id(al_nth(int64_t{1}, s));
  } else {
    return nullptr;
  }
}

/// True when convention descriptor `conv` contains `tag`.
[[nodiscard]] bool xav_t2_conv_has_p(auto conv, std::string tag) {
  if (al_is_null(conv)) {
    return false;
  } else if (al_is_pair(conv)) {
    return (xav_t2_conv_has_p(al_head(conv), tag) || xav_t2_conv_has_p(al_tail(conv), tag));
  } else {
    return al_equal(xav_air_id(conv), tag);
  }
}

/// True when representation `r` is SIMD (list `(vec ...)` or `"simd"`).
// local
[[nodiscard]] bool xav_t2_rep_simd_p(auto r) {
  return ((al_is_pair(r) && al_equal(xav_air_id(al_head(r)), "vec")) ||
    al_equal(xav_air_id(r), "simd"));
}

/// True when representation `r` is scalar FP (`f64` or `f32`).
// local
[[nodiscard]] bool xav_t2_rep_fp_p(auto r) {
  const auto id = xav_air_id(r);
  return (al_equal(id, "f64") || al_equal(id, "f32"));
}

/// True when any representation in `reps` is SIMD.
// local
[[nodiscard]] bool xav_t2_any_simd_p(auto reps) {
  if (!al_is_pair(reps)) {
    return false;
  } else if (xav_t2_rep_simd_p(al_head(reps))) {
    return true;
  } else {
    return xav_t2_any_simd_p(al_tail(reps));
  }
}

/// FP register name at index `fidx` for `arch` ("x64" or "a64").
// local
[[nodiscard]] std::string xav_t2_fp_reg_name(std::string arch, int64_t fidx) {
  if (al_equal(arch, "a64")) {
    return al_cat("d", al_str(al_if((fidx < int64_t{8}), [&]() { return fidx; }, [&]() { return al_fx_add(fidx, int64_t{8}); })));
  } else {
    return al_cat("xmm", al_str(fidx));
  }
}

/// Independently recompute `(layout-rows . m-tier2)` for `arch`, convention `conv`, and parameter reps `preps`.
[[nodiscard]] AlVal xav_t2_recompute_layout(std::string arch, auto conv, auto preps) {
  const auto v2_p = (xav_t2_conv_has_p(conv, "raw-f64-v2") && (!xav_t2_any_simd_p(preps)));
  const auto a64_p = al_equal(arch, "a64");
  const auto gcap = (al_truthy(a64_p) ? int64_t{8} : int64_t{6});
  const auto fcap = [&]() -> AlVal {
    if (!al_truthy(v2_p)) {
      return int64_t{8};
    } else if (al_truthy(a64_p)) {
      return int64_t{16};
    } else {
      return int64_t{15};
    }
  }();
  return xav_t2_recompute_loop(
    arch,
    al_truthy(v2_p),
    gcap,
    fcap,
    preps,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    nullptr
  );
}

/// Tail loop for xav-t2-recompute-layout building `(POS REP CLASS LOC)` entries.
// local
[[nodiscard]] AlVal xav_t2_recompute_loop(std::string arch, bool v2_p, int64_t gcap, int64_t fcap, auto reps, int64_t pos, int64_t gi, int64_t fi, int64_t t2, int64_t ei, auto acc) {
  if (!al_is_pair(reps)) {
    return al_cons(al_reverse(acc), t2);
  } else {
    const auto r = al_head(reps);
    const auto simd_p = xav_t2_rep_simd_p(r);
    const auto fp_p = xav_t2_rep_fp_p(r);
    if (v2_p && al_truthy(fp_p) && (fi < fcap)) {
      return xav_t2_recompute_loop(
        arch,
        v2_p,
        gcap,
        fcap,
        al_tail(reps),
        al_fx_add(pos, int64_t{1}),
        gi,
        al_fx_add(fi, int64_t{1}),
        t2,
        ei,
        al_cons(al_list(pos, r, "fp", xav_t2_fp_reg_name(arch, fi)), acc)
      );
    } else if (v2_p && al_truthy(fp_p) && (fi < int64_t{32})) {
      return xav_t2_recompute_loop(
        arch,
        v2_p,
        gcap,
        fcap,
        al_tail(reps),
        al_fx_add(pos, int64_t{1}),
        gi,
        al_fx_add(fi, int64_t{1}),
        al_fx_add(t2, int64_t{1}),
        ei,
        al_cons(al_list(pos, r, "tier2", t2), acc)
      );
    } else if (v2_p && al_truthy(fp_p)) {
      return xav_t2_recompute_loop(
        arch,
        v2_p,
        gcap,
        fcap,
        al_tail(reps),
        al_fx_add(pos, int64_t{1}),
        gi,
        al_fx_add(fi, int64_t{1}),
        t2,
        ei,
        al_cons(al_list(pos, r, "boxed", nullptr), acc)
      );
    } else if ((!v2_p) && (al_truthy(fp_p) || al_truthy(simd_p)) && (fi < fcap)) {
      return xav_t2_recompute_loop(
        arch,
        v2_p,
        gcap,
        fcap,
        al_tail(reps),
        al_fx_add(pos, int64_t{1}),
        gi,
        al_fx_add(fi, int64_t{1}),
        t2,
        ei,
        al_cons(al_list(pos, r, "fp", xav_t2_fp_reg_name(arch, fi)), acc)
      );
    } else if ((!v2_p) && (al_truthy(fp_p) || al_truthy(simd_p))) {
      return xav_t2_recompute_loop(
        arch,
        v2_p,
        gcap,
        fcap,
        al_tail(reps),
        al_fx_add(pos, int64_t{1}),
        gi,
        al_fx_add(fi, int64_t{1}),
        t2,
        al_fx_add(ei, (al_truthy(simd_p) ? int64_t{2} : int64_t{1})),
        al_cons(al_list(pos, r, "extra", al_list(ei, (al_truthy(simd_p) ? "simd" : "fp"))), acc)
      );
    } else if (gi < gcap) {
      return xav_t2_recompute_loop(
        arch,
        v2_p,
        gcap,
        fcap,
        al_tail(reps),
        al_fx_add(pos, int64_t{1}),
        al_fx_add(gi, int64_t{1}),
        fi,
        t2,
        ei,
        al_cons(al_list(pos, r, "gpr", gi), acc)
      );
    } else {
      return xav_t2_recompute_loop(
        arch,
        v2_p,
        gcap,
        fcap,
        al_tail(reps),
        al_fx_add(pos, int64_t{1}),
        al_fx_add(gi, int64_t{1}),
        fi,
        t2,
        al_fx_add(ei, int64_t{1}),
        al_cons(al_list(pos, r, "extra", al_list(ei, "gpr")), acc)
      );
    }
  }
}

/// Compare two representation S-expressions (handles atoms and `(vec ...)` lists).
// local
[[nodiscard]] bool xav_t2_rep_eq_p(auto a, auto b) {
  if (al_is_pair(a) && al_is_pair(b)) {
    return (xav_t2_rep_eq_p(al_head(a), al_head(b)) && xav_t2_rep_eq_p(al_tail(a), al_tail(b)));
  } else if (al_is_pair(a) || al_is_pair(b)) {
    return false;
  } else {
    return al_equal(xav_air_id(a), xav_air_id(b));
  }
}

/// Compare two representation lists element-by-element.
// local
[[nodiscard]] bool xav_t2_reps_eq_p(auto xs, auto ys) {
  if (al_is_null(xs) && al_is_null(ys)) {
    return true;
  } else if ((!al_is_pair(xs)) || (!al_is_pair(ys))) {
    return false;
  } else if (xav_t2_rep_eq_p(al_head(xs), al_head(ys))) {
    return xav_t2_reps_eq_p(al_tail(xs), al_tail(ys));
  } else {
    return false;
  }
}

/// Compare one dumped layout row `(POS REP CLASS LOC)` against an expected recomputed row.
// local
[[nodiscard]] bool xav_t2_row_eq_p(auto got, auto exp_) {
  return (al_is_pair(got) &&
    (xav_list_len(got) == int64_t{4}) &&
    al_equal(al_nth(int64_t{0}, got), al_nth(int64_t{0}, exp_)) &&
    xav_t2_rep_eq_p(al_nth(int64_t{1}, got), al_nth(int64_t{1}, exp_)) &&
    al_equal(xav_air_id(al_nth(int64_t{2}, got)), al_nth(int64_t{2}, exp_)) &&
    al_truthy([&]() -> AlVal {
      const auto gl = al_nth(int64_t{3}, got);
      const auto el = al_nth(int64_t{3}, exp_);
      if (al_is_str(el) && al_equal(xav_air_id(gl), el)) {
        return true;
      } else if (al_truthy(fixnump(el)) && al_equal(gl, el)) {
        return true;
      } else if (al_is_null(el) && al_is_null(gl)) {
        return true;
      } else if (al_is_pair(el) &&
        al_is_pair(gl) &&
        (xav_list_len(gl) == int64_t{2}) &&
        al_equal(al_nth(int64_t{0}, gl), al_nth(int64_t{0}, el)) &&
        al_equal(xav_air_id(al_nth(int64_t{1}, gl)), al_nth(int64_t{1}, el))) {
        return true;
      } else {
        return nullptr;
      }
    }()));
}

/// True when dumped layout row list `gots` matches recomputed rows `exps` entry for entry.
// local
[[nodiscard]] bool xav_t2_layout_eq_p(auto gots, auto exps) {
  if (al_is_null(gots) && al_is_null(exps)) {
    return true;
  } else if ((!al_is_pair(gots)) || (!al_is_pair(exps))) {
    return false;
  } else if (xav_t2_row_eq_p(al_head(gots), al_head(exps))) {
    return xav_t2_layout_eq_p(al_tail(gots), al_tail(exps));
  } else {
    return false;
  }
}

/// 16-byte aligned Tier-2 stack reservation in bytes for `m` slots.
[[nodiscard]] int64_t xav_t2_bytes(int64_t m) {
  if (m <= int64_t{0}) {
    return int64_t{0};
  } else {
    return al_fx_mul(al_fx_div(al_fx_add(al_fx_mul(m, int64_t{8}), int64_t{15}), int64_t{16}), int64_t{16});
  }
}

/// Extract `(attr abi VAL)` payload from an AIR-L S-expr instruction/terminator's trailing clauses, or nil.
// local
[[nodiscard]] AlVal xav_t2_clauses_abi(auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_is_pair(al_head(xs)) &&
    (xav_list_len(al_head(xs)) >= int64_t{3}) &&
    al_equal(xav_air_id(al_head(al_head(xs))), "attr") &&
    al_equal(xav_air_id(al_nth(int64_t{1}, al_head(xs))), "abi")) {
    return al_nth(int64_t{2}, al_head(xs));
  } else {
    return xav_t2_clauses_abi(al_tail(xs));
  }
}

/// Collect all `(func ...)` forms from AIR-L module `lmod` in order.
[[nodiscard]] AlVal xav_t2_lmod_funcs(auto lmod) {
  if (!(al_is_pair(lmod) && al_equal(xav_air_id(al_head(lmod)), "air-module"))) {
    return nullptr;
  } else {
    return xav_t2_lmod_funcs_loop(al_tail(al_tail(lmod)), nullptr);
  }
}

/// Tail loop collecting `(func ...)` items from `items`.
// local
[[nodiscard]] AlVal xav_t2_lmod_funcs_loop(auto items, auto acc) {
  if (!al_is_pair(items)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(items);
    return xav_t2_lmod_funcs_loop(
      al_tail(items),
      al_if((al_is_pair(it) && al_equal(xav_air_id(al_head(it)), "func") && al_is_pair(al_tail(it))), [&]() { return al_cons(it, acc); }, [&]() { return acc; })
    );
  }
}

/// Build map `air-fn-name -> (func ...)` from list of AIR-L functions `afns`.
// local
[[nodiscard]] AlVal xav_t2_air_fn_map(auto afns, auto acc) {
  if (!al_is_pair(afns)) {
    return acc;
  } else {
    const auto it = al_head(afns);
    return xav_t2_air_fn_map(al_tail(afns), al_put(acc, xav_air_id(al_nth(int64_t{1}, it)), it));
  }
}

/// Find matching `(func NAME ...)` form in AIR-L module `lmod` for MIR label `fn-name` (exact or `fn_` prefixed).
[[nodiscard]] AlVal xav_t2_find_air_fn(auto lmod, std::string fn_name) {
  const auto afns = xav_t2_lmod_funcs(lmod);
  return xav_t2_find_fn_loop(afns, fn_name);
}

/// Tail loop scanning `afns` for a `(func NAME ...)` matching `fn-name`.
// local
[[nodiscard]] AlVal xav_t2_find_fn_loop(auto afns, std::string fn_name) {
  if (!al_is_pair(afns)) {
    return nullptr;
  } else {
    const auto it = al_head(afns);
    const auto nm = xav_air_id(al_nth(int64_t{1}, it));
    if (al_equal(nm, fn_name) || al_equal(al_cat("fn_", nm), fn_name)) {
      return it;
    } else {
      return xav_t2_find_fn_loop(al_tail(afns), fn_name);
    }
  }
}

/// Bind one MIR entry `fe` to its AIR-L function from `lmod` (using `(air-fn NAME)`, exact name, or positional `pos-afn`).
/// Returns `(values ok msg afn)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_t2_bind_one_air_fn(std::vector<AlVal> fe, std::string fn_name, auto afn_map, auto pos_afn, bool has_lmod) {
  if (!has_lmod) {
    return std::make_tuple(true, "OK", nullptr);
  } else {
    const auto ev = al_if((xav_list_len(fe) == int64_t{7}), [&]() { return al_nth(int64_t{6}, fe); }, [&]() { return nullptr; });
    const auto tag = al_if(al_is_null(ev), [&]() { return nullptr; }, [&]() { return xav_t2_find_air_fn_tag(ev); });
    const auto by_tag = al_if((al_is_str(tag) && al_has(afn_map, tag)), [&]() { return al_get(afn_map, tag); }, [&]() { return nullptr; });
    const auto by_nm = [&]() -> AlVal {
      if (al_has(afn_map, fn_name)) {
        return al_get(afn_map, fn_name);
      } else if ((al_len(fn_name) > int64_t{3}) &&
        al_string_eq_at(fn_name, int64_t{0}, "fn_") &&
        al_has(afn_map, al_sub(fn_name, int64_t{3}, al_len(fn_name)))) {
        return al_get(afn_map, al_sub(fn_name, int64_t{3}, al_len(fn_name)));
      } else {
        return nullptr;
      }
    }();
    if (al_is_str(tag) && al_is_null(by_tag)) {
      return std::make_tuple(nullptr, al_cat(fn_name, ": (air-fn ", tag, ") names unknown AIR-L function"), nullptr);
    } else if ((!al_is_null(by_tag)) &&
      (!al_is_null(pos_afn)) &&
      (!(al_equal(xav_air_id(al_nth(int64_t{1}, by_tag)), xav_air_id(al_nth(int64_t{1}, pos_afn)))))) {
      return std::make_tuple(nullptr, al_cat(fn_name, ": (air-fn ", tag, ") disagrees with positional AIR-L binding ", xav_air_id(al_nth(int64_t{1}, pos_afn))), nullptr);
    } else if (!al_is_null(by_tag)) {
      return std::make_tuple(true, "OK", by_tag);
    } else if (!al_is_null(by_nm)) {
      return std::make_tuple(true, "OK", by_nm);
    } else if (!al_is_null(pos_afn)) {
      return std::make_tuple(true, "OK", pos_afn);
    } else {
      return std::make_tuple(nullptr, al_cat(fn_name, ": no AIR-L function binding for MIR entry"), nullptr);
    }
  }
}

/// Extract `(params-reps rets-reps fn-attrs blocks)` from a parsed AIR-L `(func NAME PARAMS -> RETS [ATTRS] BLOCKS...)`.
[[nodiscard]] AlVal xav_t2_air_fn_parts(auto afn) {
  if (!(al_is_pair(afn) && (xav_list_len(afn) >= int64_t{5}))) {
    return nullptr;
  } else {
    const auto params = al_nth(int64_t{2}, afn);
    const auto preps = xav_t2_param_reps(params, nullptr);
    const auto rreps = al_nth(int64_t{4}, afn);
    const auto rest = al_tail(al_tail(al_tail(al_tail(al_tail(afn)))));
    const auto has_a = (al_is_pair(rest) &&
      al_is_pair(al_head(rest)) &&
      al_equal(xav_air_id(al_head(al_head(rest))), "attrs"));
    const auto attrs = al_if(al_truthy(has_a), [&]() { return al_tail(al_head(rest)); }, [&]() { return nullptr; });
    const auto blks = al_if(al_truthy(has_a), [&]() { return al_tail(rest); }, [&]() { return rest; });
    return al_list(preps, rreps, attrs, blks);
  }
}

/// Extract parameter rep types from AIR-L parameter list `((name type) ...)`.
// local
[[nodiscard]] AlVal xav_t2_param_reps(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xav_t2_param_reps(
      al_tail(ps),
      al_cons(al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return al_nth(int64_t{1}, p); }, [&]() { return "val"; }), acc)
    );
  }
}

/// Derive convention list (`(raw-f64-v2 raw-mv)` / `(raw-f64-v2)` / `(raw-mv)` / `'legacy`) from AIR-L function attrs.
// local
[[nodiscard]] AlVal xav_t2_air_conv(auto attrs) {
  const auto c0 = al_if(xav_t2_conv_has_p(attrs, "raw-mv"), [&]() { return al_list("raw-mv"); }, [&]() { return nullptr; });
  const auto c1 = al_if(xav_t2_conv_has_p(attrs, "raw-f64-v2"), [&]() { return al_cons("raw-f64-v2", c0); }, [&]() { return c0; });
  if (al_list_empty(c1)) {
    return "legacy";
  } else {
    return c1;
  }
}

/// True when two convention descriptors represent the exact same subset of `{raw-f64-v2, raw-mv}`.
// local
[[nodiscard]] bool xav_t2_conv_eq_p(auto a, auto b) {
  return (al_eq(xav_t2_conv_has_p(a, "raw-f64-v2"), xav_t2_conv_has_p(b, "raw-f64-v2")) &&
    al_eq(xav_t2_conv_has_p(a, "raw-mv"), xav_t2_conv_has_p(b, "raw-mv")));
}

/// Extract destination binding rep types from an AIR-L `=` LHS: either `(v ty)` or `((v1 t1) (v2 t2) ...)`.
// local
[[nodiscard]] AlVal xav_t2_lhs_reps(auto lhs) {
  if (!al_is_pair(lhs)) {
    return nullptr;
  } else if (al_is_pair(al_head(lhs))) {
    return xav_t2_param_reps(lhs, nullptr);
  } else if (al_is_pair(al_tail(lhs))) {
    return al_list(al_nth(int64_t{1}, lhs));
  } else {
    return nullptr;
  }
}

/// Extract callee symbol name from an AIR-L call RHS `(call (sym NAME) ...)`, or nil.
// local
[[nodiscard]] AlVal xav_t2_call_callee(auto rhs) {
  if (al_is_pair(rhs) &&
    al_is_pair(al_tail(rhs)) &&
    al_is_pair(al_nth(int64_t{1}, rhs)) &&
    al_equal(xav_air_id(al_head(al_nth(int64_t{1}, rhs))), "sym") &&
    al_is_pair(al_tail(al_nth(int64_t{1}, rhs)))) {
    return xav_air_id(al_nth(int64_t{1}, al_nth(int64_t{1}, rhs)));
  } else {
    return nullptr;
  }
}

/// Verify AIR-L call-vs-callee `(abi ...)` agreement across every function in `lmod` (Sections 6.1 & 6.2).
[[nodiscard]] std::tuple<bool, std::string> xav_t2_check_air_abi_mod(auto lmod) {
  const auto afns = xav_t2_lmod_funcs(lmod);
  if (al_is_null(afns)) {
    return std::make_tuple(true, "OK");
  } else {
    const auto fmap = xav_t2_air_fn_map(afns, AlMap{});
    return xav_t2_check_air_abi_fns(afns, fmap);
  }
}

/// Check all AIR-L functions in `afns` against callee map `fmap`.
// local
[[nodiscard]] std::tuple<bool, std::string> xav_t2_check_air_abi_fns(auto afns, auto fmap) {
  if (!al_is_pair(afns)) {
    return std::make_tuple(true, "OK");
  } else {
    const auto afn = al_head(afns);
    const auto fnm = xav_air_id(al_nth(int64_t{1}, afn));
    const auto parts = xav_t2_air_fn_parts(afn);
    if (al_is_null(parts)) {
      return xav_t2_check_air_abi_fns(al_tail(afns), fmap);
    } else {
      const auto [ok, msg] = xav_t2_check_air_abi_blks(fnm, al_nth(int64_t{3}, parts), fmap);
      if (!al_truthy(ok)) {
        return std::make_tuple(false, msg);
      } else {
        return xav_t2_check_air_abi_fns(al_tail(afns), fmap);
      }
    }
  }
}

/// Check all blocks of `fnm` for AIR-L call-vs-callee `(abi ...)` agreement.
// local
[[nodiscard]] std::tuple<bool, std::string> xav_t2_check_air_abi_blks(std::string fnm, auto blks, auto fmap) {
  if (!al_is_pair(blks)) {
    return std::make_tuple(true, "OK");
  } else {
    const auto blk = al_head(blks);
    if (!(al_is_pair(blk) && al_equal(xav_air_id(al_head(blk)), "block"))) {
      return xav_t2_check_air_abi_blks(fnm, al_tail(blks), fmap);
    } else {
      const auto b0 = al_tail(al_tail(al_tail(blk)));
      const auto body = [&]() -> AlVal {
        if (al_is_pair(b0) &&
          al_is_pair(al_head(b0)) &&
          al_equal(xav_air_id(al_head(al_head(b0))), "attrs")) {
          return al_tail(b0);
        } else {
          return b0;
        }
      }();
      const auto [ok, msg] = xav_t2_check_air_abi_body(fnm, body, fmap);
      if (!al_truthy(ok)) {
        return std::make_tuple(false, msg);
      } else {
        return xav_t2_check_air_abi_blks(fnm, al_tail(blks), fmap);
      }
    }
  }
}

/// Check every call/tailcall form in one AIR-L block body against `fmap` (fast symbol identity check before string alloc).
// local
[[nodiscard]] std::tuple<bool, std::string> xav_t2_check_air_abi_body(std::string fnm, auto forms, auto fmap) {
  if (!al_is_pair(forms)) {
    return std::make_tuple(true, "OK");
  } else {
    const auto f = al_head(forms);
    const auto fh = al_if(al_is_pair(f), [&]() { return al_head(f); }, [&]() { return nullptr; });
    const auto is_eq = (al_is_pair(f) &&
      (al_eq(fh, al_sym("=")) || (al_is_str(fh) && al_equal(fh, "="))) &&
      al_is_pair(al_tail(f)) &&
      al_is_pair(al_tail(al_tail(f))));
    const auto rhs = al_if(al_truthy(is_eq), [&]() { return al_nth(int64_t{2}, f); }, [&]() { return f; });
    const auto rh = al_if(al_is_pair(rhs), [&]() { return al_head(rhs); }, [&]() { return nullptr; });
    const auto is_dir = al_or(
      al_eq(rh, al_sym("call")),
      [&]() -> AlVal {
        return al_or(
          al_eq(rh, al_sym("call.u")),
          [&]() -> AlVal {
            return al_or(
              al_eq(rh, al_sym("tailcall")),
              [&]() -> AlVal {
                return al_or(
                  al_eq(rh, al_sym("tailcall.u")),
                  [&]() -> AlVal {
                    return al_or(
                      al_and(
                        al_is_str(rh),
                        [&]() -> AlVal {
                          return [&]() -> AlVal {
                            const auto op = al_string_downcase(rh);
                            return (al_equal(op, "call") ||
                              al_equal(op, "call.u") ||
                              al_equal(op, "tailcall") ||
                              al_equal(op, "tailcall.u"));
                          }();
                        }
                      ),
                      [&]() -> AlVal {
                        return al_and(
                          al_is_sym(rh),
                          [&]() -> AlVal {
                            return al_and(
                              (!al_is_null(rh)),
                              [&]() -> AlVal {
                                return [&]() -> AlVal {
                                  const auto s = al_str(rh);
                                  return al_and(
                                    (al_len(s) > int64_t{0}),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (al_at_c<0>(s) <= int64_t{90}),
                                        [&]() -> AlVal {
                                          return [&]() -> AlVal {
                                            const auto op = al_string_downcase(s);
                                            return (al_equal(op, "call") ||
                                              al_equal(op, "call.u") ||
                                              al_equal(op, "tailcall") ||
                                              al_equal(op, "tailcall.u"));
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
                    );
                  }
                );
              }
            );
          }
        );
      }
    );
    const auto cname = al_if(al_truthy(is_dir), [&]() { return xav_t2_call_callee(rhs); }, [&]() { return nullptr; });
    if (al_is_null(cname) || (!(al_has(fmap, cname)))) {
      return xav_t2_check_air_abi_body(fnm, al_tail(forms), fmap);
    } else {
      const auto lhs = al_if(al_truthy(is_eq), [&]() { return al_nth(int64_t{1}, f); }, [&]() { return nullptr; });
      const auto cls = [&]() -> AlVal {
        if (al_truthy(is_eq)) {
          return al_tail(al_tail(al_tail(f)));
        } else if (al_is_pair(f)) {
          return al_tail(f);
        } else {
          return nullptr;
        }
      }();
      const auto callee = al_get(fmap, cname);
      const auto cp = xav_t2_air_fn_parts(callee);
      const auto fconv = xav_t2_air_conv(al_nth(int64_t{2}, cp));
      const auto need_p = (!(al_equal(fconv, "legacy")));
      const auto abi = xav_t2_clauses_abi(cls);
      if (al_truthy(need_p) && al_is_null(abi)) {
        return std::make_tuple(false, al_cat(fnm, ": call to ", cname, " missing required (abi ...) clause"));
      } else if ((!al_truthy(need_p)) && (!al_is_null(abi))) {
        return std::make_tuple(false, al_cat(fnm, ": unexpected (abi ...) clause on call to legacy callee ", cname));
      } else if (al_is_null(abi)) {
        return xav_t2_check_air_abi_body(fnm, al_tail(forms), fmap);
      } else if (!(al_is_pair(abi) &&
        (xav_list_len(abi) == int64_t{3}) &&
        al_is_pair(al_nth(int64_t{1}, abi)) &&
        al_equal(xav_air_id(al_head(al_nth(int64_t{1}, abi))), "params") &&
        al_is_pair(al_nth(int64_t{2}, abi)) &&
        al_equal(xav_air_id(al_head(al_nth(int64_t{2}, abi))), "rets"))) {
        return std::make_tuple(false, al_cat(fnm, ": malformed (abi ...) clause on call to ", cname));
      } else if (!(xav_t2_conv_eq_p(al_nth(int64_t{0}, abi), fconv))) {
        return std::make_tuple(false, al_cat(fnm, ": (abi ...) CONVS disagrees with callee ", cname, " header"));
      } else if (!(xav_t2_reps_eq_p(al_tail(al_nth(int64_t{1}, abi)), al_nth(int64_t{0}, cp)))) {
        return std::make_tuple(false, al_cat(fnm, ": (abi ...) param reps disagree with callee ", cname, " header"));
      } else if (!(xav_t2_reps_eq_p(al_tail(al_nth(int64_t{2}, abi)), al_nth(int64_t{1}, cp)))) {
        return std::make_tuple(false, al_cat(fnm, ": (abi ...) ret reps disagree with callee ", cname, " header"));
      } else if (al_truthy(is_eq) &&
        xav_t2_conv_has_p(fconv, "raw-mv") &&
        (!(xav_t2_reps_eq_p(xav_t2_lhs_reps(lhs), al_nth(int64_t{1}, cp))))) {
        return std::make_tuple(false, al_cat(fnm, ": raw-mv call destination reps disagree with callee ", cname, " return reps"));
      } else {
        return xav_t2_check_air_abi_body(fnm, al_tail(forms), fmap);
      }
    }
  }
}

/// Extract AIR-L operand identifier string (`var` symbol name or `"_imm"` for immediate forms).
// local
[[nodiscard]] std::string xav_t2_sexp_op_vid(auto op) {
  if (al_is_pair(op)) {
    return "_imm";
  } else {
    return xav_air_id(op);
  }
}

/// Map Tier-2 slot index `J -> AIR-VID` for a call's argument list `cargs` under recomputed layout `rows`.
// local
[[nodiscard]] AlVal xav_t2_call_slot_vids(auto cargs, auto rows, auto acc) {
  if ((!al_is_pair(cargs)) || (!al_is_pair(rows))) {
    return acc;
  } else if (al_equal(al_nth(int64_t{2}, al_head(rows)), "tier2")) {
    return xav_t2_call_slot_vids(
      al_tail(cargs),
      al_tail(rows),
      al_put(acc, al_nth(int64_t{3}, al_head(rows)), xav_t2_sexp_op_vid(al_head(cargs)))
    );
  } else {
    return xav_t2_call_slot_vids(al_tail(cargs), al_tail(rows), acc);
  }
}

/// Scan AIR-L blocks for Tier-2 calls and forbidden Tier-2 tailcalls: `(call-specs max-m bad-tc-p)`, where each
/// call-spec is `(callee-name m-call slot-vid-map)`.
[[nodiscard]] AlVal xav_t2_scan_air_calls(std::string arch, auto blks, auto acc, int64_t maxm, bool bad_tc) {
  if (!al_is_pair(blks)) {
    return al_list(al_reverse(acc), maxm, bad_tc);
  } else {
    const auto blk = al_head(blks);
    if (!(al_is_pair(blk) && al_equal(xav_air_id(al_head(blk)), "block"))) {
      return xav_t2_scan_air_calls(arch, al_tail(blks), acc, maxm, bad_tc);
    } else {
      const auto b0 = al_tail(al_tail(al_tail(blk)));
      const auto body = [&]() -> AlVal {
        if (al_is_pair(b0) &&
          al_is_pair(al_head(b0)) &&
          al_equal(xav_air_id(al_head(al_head(b0))), "attrs")) {
          return al_tail(b0);
        } else {
          return b0;
        }
      }();
      const auto r = xav_t2_scan_air_body(arch, body, acc, maxm, bad_tc);
      return xav_t2_scan_air_calls(
        arch,
        al_tail(blks),
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_truthy(al_nth(int64_t{2}, r))
      );
    }
  }
}

/// Scan one AIR-L block's instructions and terminator for `(attr abi ...)` Tier-2 calls/tailcalls.
// local
[[nodiscard]] AlVal xav_t2_scan_air_body(std::string arch, auto forms, auto acc, int64_t maxm, bool bad_tc) {
  if (!al_is_pair(forms)) {
    return al_list(acc, maxm, bad_tc);
  } else {
    const auto f = al_head(forms);
    const auto is_eq = (al_is_pair(f) && al_equal(xav_air_id(al_head(f)), "=") && (xav_list_len(f) >= int64_t{3}));
    const auto rhs = al_if(al_truthy(is_eq), [&]() { return al_nth(int64_t{2}, f); }, [&]() { return f; });
    const auto cls = [&]() -> AlVal {
      if (al_truthy(is_eq)) {
        return al_tail(al_tail(al_tail(f)));
      } else if (al_is_pair(f)) {
        return al_tail(f);
      } else {
        return nullptr;
      }
    }();
    const auto op = al_if(al_is_pair(rhs), [&]() { return xav_air_id(al_head(rhs)); }, [&]() { return ""; });
    const auto abi = xav_t2_clauses_abi(cls);
    if (al_is_null(abi)) {
      return xav_t2_scan_air_body(arch, al_tail(forms), acc, maxm, bad_tc);
    } else {
      const auto convs = al_if(al_is_pair(abi), [&]() { return al_nth(int64_t{0}, abi); }, [&]() { return nullptr; });
      const auto preps = [&]() -> AlVal {
        if (al_is_pair(abi) &&
          al_is_pair(al_tail(abi)) &&
          al_is_pair(al_nth(int64_t{1}, abi)) &&
          al_equal(xav_air_id(al_head(al_nth(int64_t{1}, abi))), "params")) {
          return al_tail(al_nth(int64_t{1}, abi));
        } else {
          return nullptr;
        }
      }();
      const auto rc = xav_t2_recompute_layout(arch, convs, preps);
      const auto rows = al_head(rc);
      const auto m = al_tail(rc);
      if ((al_equal(op, "call") || al_equal(op, "call.u")) && (m > int64_t{0})) {
        const auto cname = xav_t2_call_callee(rhs);
        const auto cargs = al_if((al_is_pair(rhs) && al_is_pair(al_tail(rhs))), [&]() { return al_tail(al_tail(rhs)); }, [&]() { return nullptr; });
        const auto svmap = xav_t2_call_slot_vids(cargs, rows, AlMap{});
        return xav_t2_scan_air_body(
          arch,
          al_tail(forms),
          al_cons(al_list(
            al_if(al_is_null(cname), [&]() { return ""; }, [&]() { return cname; }),
            m,
            svmap
          ), acc),
          al_if((m > maxm), [&]() { return m; }, [&]() { return maxm; }),
          bad_tc
        );
      } else if ((al_equal(op, "tailcall") || al_equal(op, "tailcall.u")) && (m > int64_t{0})) {
        return xav_t2_scan_air_body(arch, al_tail(forms), acc, maxm, true);
      } else {
        return xav_t2_scan_air_body(arch, al_tail(forms), acc, maxm, bad_tc);
      }
    }
  }
}

/// True when AIR-L instruction stream contains any use of parameter name `pnm`.
// local
[[nodiscard]] bool xav_t2_sexp_has_id_p(auto x, std::string pnm) {
  if (al_is_pair(x)) {
    return (xav_t2_sexp_has_id_p(al_head(x), pnm) || xav_t2_sexp_has_id_p(al_tail(x), pnm));
  } else {
    return al_equal(xav_air_id(x), pnm);
  }
}

/// Build map `slot-j -> param-name` for all Tier-2 incoming params, and count live ones in `blks`.
// local
[[nodiscard]] AlVal xav_t2_in_param_info(auto params, auto rows, auto blks, auto slot_m, auto pset, int64_t live) {
  if ((!al_is_pair(params)) || (!al_is_pair(rows))) {
    return al_list(slot_m, pset, live);
  } else {
    const auto pnm = al_if(al_is_pair(al_head(params)), [&]() { return xav_air_id(al_head(al_head(params))); }, [&]() { return ""; });
    const auto row = al_head(rows);
    const auto pset1 = al_if((al_len(pnm) > int64_t{0}), [&]() { return al_put(pset, pnm, true); }, [&]() { return pset; });
    if (al_equal(al_nth(int64_t{2}, row), "tier2")) {
      return xav_t2_in_param_info(
        al_tail(params),
        al_tail(rows),
        blks,
        al_put(slot_m, al_nth(int64_t{3}, row), pnm),
        pset1,
        al_if(xav_t2_blks_use_p(blks, pnm), [&]() { return al_fx_add(live, int64_t{1}); }, [&]() { return live; })
      );
    } else {
      return xav_t2_in_param_info(al_tail(params), al_tail(rows), blks, slot_m, pset1, live);
    }
  }
}

/// True when any block body in `blks` references `pnm`.
// local
[[nodiscard]] bool xav_t2_blks_use_p(auto blks, std::string pnm) {
  if (!al_is_pair(blks)) {
    return false;
  } else {
    const auto blk = al_head(blks);
    const auto b0 = al_if((al_is_pair(blk) && (xav_list_len(blk) >= int64_t{4})), [&]() { return al_tail(al_tail(al_tail(blk))); }, [&]() { return nullptr; });
    const auto body = [&]() -> AlVal {
      if (al_is_pair(b0) &&
        al_is_pair(al_head(b0)) &&
        al_equal(xav_air_id(al_head(al_head(b0))), "attrs")) {
        return al_tail(b0);
      } else {
        return b0;
      }
    }();
    if (xav_t2_sexp_has_id_p(body, pnm)) {
      return true;
    } else {
      return xav_t2_blks_use_p(al_tail(blks), pnm);
    }
  }
}

/// Index of first call instruction (`bl`/`blr` on a64, op `9`/`59` on x64) in `imap`, or `n`.
// local
[[nodiscard]] int64_t xav_t2_first_call_idx(std::string arch, auto imap, int64_t i, int64_t n) {
  if (i >= n) {
    return n;
  } else {
    const auto ins = al_vec_ref(imap, i);
    if (al_truthy([&]() -> AlVal {
      if (al_equal(arch, "a64")) {
        return (al_is_pair(ins) &&
          (al_eq(al_head(ins), al_sym("bl")) || al_eq(al_head(ins), al_sym("blr"))));
      } else {
        return (al_is_pair(ins) &&
          (al_equal(al_head(ins), int64_t{9}) || al_equal(al_head(ins), int64_t{59})));
      }
    }())) {
      return i;
    } else {
      return xav_t2_first_call_idx(arch, imap, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Destination register written by Tier-2 incoming load instruction `ins` for slot `j`, or -1 if `ins` is not a valid
/// load from `[fp + 16 + 8*j]`.
// local
[[nodiscard]] int64_t xav_t2_in_load_dst(std::string arch, auto ins, int64_t j) {
  const auto want = al_fx_add(int64_t{16}, al_fx_mul(int64_t{8}, j));
  if (al_equal(arch, "a64")) {
    if (al_is_pair(ins) &&
      (al_eq(al_head(ins), al_sym("ldr-d")) || al_eq(al_head(ins), al_sym("ldr-x"))) &&
      (xav_list_len(ins) >= int64_t{4}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      al_equal(al_nth(int64_t{3}, ins), want) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins)))) {
      return al_nth(int64_t{1}, ins);
    } else if (al_is_pair(ins) &&
      (al_eq(al_head(ins), al_sym("ldp-d-off")) || al_eq(al_head(ins), al_sym("ldp-off"))) &&
      (xav_list_len(ins) >= int64_t{5}) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{29}) &&
      al_truthy(fixnump(al_nth(int64_t{4}, ins)))) {
      if ((al_nth(int64_t{4}, ins) == al_fx_add(j, int64_t{2})) &&
        al_truthy(fixnump(al_nth(int64_t{1}, ins)))) {
        return al_nth(int64_t{1}, ins);
      } else if ((al_fx_add(al_nth(int64_t{4}, ins), int64_t{1}) == al_fx_add(j, int64_t{2})) &&
        al_truthy(fixnump(al_nth(int64_t{2}, ins)))) {
        return al_nth(int64_t{2}, ins);
      } else {
        return int64_t{-1};
      }
    } else {
      return int64_t{-1};
    }
  } else if (al_is_pair(ins) &&
    (al_equal(al_head(ins), int64_t{2}) || al_equal(al_head(ins), int64_t{95})) &&
    (xav_list_len(ins) >= int64_t{4}) &&
    al_equal(al_nth(int64_t{2}, ins), int64_t{5}) &&
    al_equal(al_nth(int64_t{3}, ins), want) &&
    al_truthy(fixnump(al_nth(int64_t{1}, ins)))) {
    return al_nth(int64_t{1}, ins);
  } else {
    return int64_t{-1};
  }
}

/// Return true when `xs` has at least `n` cons cells (O(n) without walking the entire tail).
// local
[[nodiscard]] bool xav_t2_at_least_p(auto xs, int64_t n) {
  if (n <= int64_t{0}) {
    return true;
  } else if (!al_is_pair(xs)) {
    return false;
  } else {
    return xav_t2_at_least_p(al_tail(xs), al_fx_sub(n, int64_t{1}));
  }
}

/// Validate `(entry-copy START END (J AIR-VID MACH-IDX LOC) ...)` against `imap` and bound `slot-m`.
/// Returns `(values ok msg cdef-map)` where `cdef-map` maps `MACH-IDX -> (list (cons dst-reg air-vid) ...)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_t2_check_entry(std::string arch, std::string fn_name, auto ec, int64_t m_in, int64_t live_in, auto slot_m, auto imap) {
  if (!(al_is_pair(ec) &&
    (xav_list_len(ec) >= int64_t{3}) &&
    al_equal(xav_air_id(al_head(ec)), "entry-copy") &&
    al_truthy(fixnump(al_nth(int64_t{1}, ec))) &&
    al_truthy(fixnump(al_nth(int64_t{2}, ec))))) {
    return std::make_tuple(nullptr, al_cat(fn_name, ": malformed tier2-v1 entry-copy clause"), AlMap{});
  } else {
    const auto s0 = al_nth(int64_t{1}, ec);
    const auto e0 = al_nth(int64_t{2}, ec);
    const auto rows = al_tail(al_tail(al_tail(ec)));
    if ((m_in == int64_t{0}) && (!al_is_null(rows))) {
      return std::make_tuple(nullptr, al_cat(fn_name, ": non-empty entry-copy for M-IN=0"), AlMap{});
    } else if ((live_in > int64_t{0}) && (xav_list_len(rows) < live_in)) {
      return std::make_tuple(nullptr, al_cat(fn_name, ": missing Tier-2 entry-copy row for live incoming parameter"), AlMap{});
    } else if ((m_in == int64_t{0}) && al_is_null(rows)) {
      return std::make_tuple(true, "OK", AlMap{});
    } else {
      const auto n = al_len(imap);
      const auto first_call = al_if(al_is_null(rows), [&]() { return n; }, [&]() { return xav_t2_first_call_idx(arch, imap, int64_t{0}, n); });
      if ((!al_is_null(rows)) && ((s0 < int64_t{0}) || (e0 > n) || (s0 > e0) || (e0 > first_call))) {
        return std::make_tuple(nullptr, al_cat(fn_name, ": Tier-2 entry-copy range lies after first call or out of bounds"), AlMap{});
      } else {
        const auto [ok, msg, seen, cdefs] = xav_t2_check_entry_rows(
          arch,
          fn_name,
          rows,
          s0,
          e0,
          m_in,
          slot_m,
          imap,
          AlMap{},
          AlMap{}
        );
        if (!al_truthy(ok)) {
          return std::make_tuple(nullptr, msg, cdefs);
        } else {
          const auto [ok2, msg2] = xav_t2_check_no_stray_in_loads(arch, fn_name, imap, int64_t{0}, n, s0, e0, m_in);
          return std::make_tuple(ok2, msg2, cdefs);
        }
      }
    }
  }
}

/// Check every `(J AIR-VID MACH-IDX LOC)` row in `entry-copy`: in-range `J`, unique `J`, `AIR-VID` & `LOC` match.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_t2_check_entry_rows(std::string arch, std::string fn_name, auto rows, int64_t s0, int64_t e0, int64_t m_in, auto slot_m, auto imap, auto seen, auto cdefs) {
  if (!al_is_pair(rows)) {
    return std::make_tuple(true, "OK", seen, cdefs);
  } else {
    const auto r = al_head(rows);
    if (!(al_is_pair(r) &&
      (xav_list_len(r) == int64_t{4}) &&
      al_truthy(fixnump(al_nth(int64_t{0}, r))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, r))) &&
      al_truthy(fixnump(al_nth(int64_t{3}, r))))) {
      return std::make_tuple(nullptr, al_cat(fn_name, ": malformed entry-copy row (expected (J AIR-VID MACH-IDX LOC))"), seen, cdefs);
    } else {
      const auto j = al_nth(int64_t{0}, r);
      const auto vid = xav_air_id(al_nth(int64_t{1}, r));
      const auto idx = al_nth(int64_t{2}, r);
      const auto loc = al_nth(int64_t{3}, r);
      const auto dst = al_if(((idx >= int64_t{0}) && (idx < al_len(imap))), [&]() { return xav_t2_in_load_dst(arch, al_vec_ref(imap, idx), j); }, [&]() { return int64_t{-1}; });
      const auto exp_vid = al_if(al_has(slot_m, j), [&]() { return al_get(slot_m, j); }, [&]() { return nullptr; });
      if ((j < int64_t{0}) || (j >= m_in)) {
        return std::make_tuple(nullptr, al_cat(fn_name, ": entry-copy slot out of range: ", al_str(j)), seen, cdefs);
      } else if (al_has(seen, j)) {
        return std::make_tuple(nullptr, al_cat(fn_name, ": duplicate entry-copy row for slot ", al_str(j)), seen, cdefs);
      } else if (al_is_str(exp_vid) && (!(al_equal(vid, exp_vid)))) {
        return std::make_tuple(nullptr, al_cat(fn_name, ": entry-copy AIR-VID '", vid, "' disagrees with layout param '", exp_vid, "'"), seen, cdefs);
      } else if ((idx < s0) || (idx >= e0)) {
        return std::make_tuple(nullptr, al_cat(fn_name, ": entry-copy load outside [START, END)"), seen, cdefs);
      } else if (dst < int64_t{0}) {
        return std::make_tuple(nullptr, al_cat(fn_name, ": entry-copy instruction does not load [fp + 16 + 8*J] for slot ", al_str(j)), seen, cdefs);
      } else if (!(dst == loc)) {
        return std::make_tuple(nullptr, al_cat(fn_name, ": entry-copy LOC (", al_str(loc), ") disagrees with load destination (", al_str(dst), ")"), seen, cdefs);
      } else {
        [[maybe_unused]] const auto _x_th_1 = al_if(al_has(cdefs, idx), [&]() { return al_get(cdefs, idx); }, [&]() { return nullptr; });
        [[maybe_unused]] const auto _x_th_2 = al_cons(al_cons(dst, vid), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = al_put(cdefs, idx, _x_th_2);
        return xav_t2_check_entry_rows(
          arch,
          fn_name,
          al_tail(rows),
          s0,
          e0,
          m_in,
          slot_m,
          imap,
          al_put(seen, j, true),
          _x_th_3
        );
      }
    }
  }
}

/// Reject any load from `[fp + 16, fp + 16 + 8*m-in)` outside `[s0, e0)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xav_t2_check_no_stray_in_loads(std::string arch, std::string fn_name, auto imap, int64_t i, int64_t n, int64_t s0, int64_t e0, int64_t m_in) {
  if ((m_in <= int64_t{0}) || (i >= n)) {
    return std::make_tuple(true, "OK");
  } else if ((i >= s0) && (i < e0)) {
    return xav_t2_check_no_stray_in_loads(
      arch,
      fn_name,
      imap,
      al_fx_add(i, int64_t{1}),
      n,
      s0,
      e0,
      m_in
    );
  } else {
    const auto ins = al_vec_ref(imap, i);
    const auto hi = al_fx_add(int64_t{16}, al_fx_mul(int64_t{8}, m_in));
    const auto hit = [&]() -> AlVal {
      if (!al_is_pair(ins)) {
        return nullptr;
      } else if (al_equal(arch, "a64")) {
        const auto op = al_head(ins);
        const auto w = xav_a64_load_width(op);
        const auto di = xav_a64_dyn_index(ins);
        if ((w > int64_t{0}) && (di < int64_t{0})) {
          const auto b = [&]() -> AlVal {
            if (al_eq(op, al_sym("ldp-off")) ||
              al_eq(op, al_sym("ldp-post")) ||
              al_eq(op, al_sym("ldp-d-off")) ||
              al_eq(op, al_sym("ldp-q-off"))) {
              return xav_i3(ins);
            } else {
              return xav_i2(ins);
            }
          }();
          const auto lo = xav_a64_load_off(ins);
          return (al_equal(b, int64_t{29}) && (lo < hi) && (al_fx_add(lo, w) > int64_t{16}));
        } else {
          return nullptr;
        }
      } else {
        const auto [mk, base, disp, w] = xav_amir_mem_info(ins);
        return (((mk == int64_t{1}) || (mk == int64_t{2})) &&
          (base == int64_t{5}) &&
          (disp < hi) &&
          (al_fx_add(disp, w) > int64_t{16}));
      }
    }();
    if (al_truthy(hit)) {
      return std::make_tuple(nullptr, al_cat(fn_name, "@", al_str(i), ": Tier-2 incoming slot read outside entry-copy window"));
    } else {
      return xav_t2_check_no_stray_in_loads(
        arch,
        fn_name,
        imap,
        al_fx_add(i, int64_t{1}),
        n,
        s0,
        e0,
        m_in
      );
    }
  }
}

/// Source register + class (`"fp"` or `"gpr"`) stored to outgoing Tier-2 slot `j` by `ins`, or nil if `ins` does not
/// store `[sp + 8*j]`.
// local
[[nodiscard]] AlVal xav_t2_out_store_src(std::string arch, auto ins, int64_t j) {
  const auto want = al_fx_mul(int64_t{8}, j);
  if (al_equal(arch, "a64")) {
    if (al_is_pair(ins) &&
      al_eq(al_head(ins), al_sym("str-d")) &&
      (xav_list_len(ins) >= int64_t{4}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{31}) &&
      al_equal(al_nth(int64_t{3}, ins), want) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins)))) {
      return al_cons("fp", al_nth(int64_t{1}, ins));
    } else if (al_is_pair(ins) &&
      al_eq(al_head(ins), al_sym("str-x")) &&
      (xav_list_len(ins) >= int64_t{4}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{31}) &&
      al_equal(al_nth(int64_t{3}, ins), want) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins)))) {
      return al_cons("gpr", al_nth(int64_t{1}, ins));
    } else if (al_is_pair(ins) &&
      (al_eq(al_head(ins), al_sym("stp-d-off")) || al_eq(al_head(ins), al_sym("stp-off"))) &&
      (xav_list_len(ins) >= int64_t{5}) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{31}) &&
      al_truthy(fixnump(al_nth(int64_t{4}, ins)))) {
      const auto cls = (al_eq(al_head(ins), al_sym("stp-d-off")) ? "fp" : "gpr");
      if ((al_nth(int64_t{4}, ins) == j) && al_truthy(fixnump(al_nth(int64_t{1}, ins)))) {
        return al_cons(cls, al_nth(int64_t{1}, ins));
      } else if ((al_fx_add(al_nth(int64_t{4}, ins), int64_t{1}) == j) &&
        al_truthy(fixnump(al_nth(int64_t{2}, ins)))) {
        return al_cons(cls, al_nth(int64_t{2}, ins));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (al_is_pair(ins) &&
    al_equal(al_head(ins), int64_t{96}) &&
    (xav_list_len(ins) >= int64_t{4}) &&
    al_equal(al_nth(int64_t{1}, ins), int64_t{4}) &&
    al_equal(al_nth(int64_t{2}, ins), want) &&
    al_truthy(fixnump(al_nth(int64_t{3}, ins)))) {
    return al_cons("fp", al_nth(int64_t{3}, ins));
  } else if (al_is_pair(ins) &&
    al_equal(al_head(ins), int64_t{3}) &&
    (xav_list_len(ins) >= int64_t{4}) &&
    al_equal(al_nth(int64_t{1}, ins), int64_t{4}) &&
    al_equal(al_nth(int64_t{2}, ins), want) &&
    al_truthy(fixnump(al_nth(int64_t{3}, ins)))) {
    return al_cons("gpr", al_nth(int64_t{3}, ins));
  } else {
    return nullptr;
  }
}

/// True when machine instruction `ins` changes `sp` or transfers control between a Tier-2 store and its call.
// local
[[nodiscard]] bool xav_t2_bar_inst_p(std::string arch, auto ins) {
  if (!al_is_pair(ins)) {
    return false;
  } else if (al_equal(arch, "a64")) {
    const auto op = al_head(ins);
    return (al_eq(op, al_sym("lbl")) ||
      al_eq(op, al_sym("b")) ||
      al_eq(op, al_sym("bcond")) ||
      al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("tbz")) ||
      al_eq(op, al_sym("tbnz")) ||
      al_eq(op, al_sym("bl")) ||
      al_eq(op, al_sym("blr")) ||
      al_eq(op, al_sym("br")) ||
      al_eq(op, al_sym("ret")) ||
      al_eq(op, al_sym("brk")) ||
      al_eq(op, al_sym("stp-pre")) ||
      al_eq(op, al_sym("ldp-post")) ||
      ((al_eq(op, al_sym("sub-i")) ||
          al_eq(op, al_sym("add-i")) ||
          al_eq(op, al_sym("sub-i12")) ||
          al_eq(op, al_sym("add-i12")) ||
          al_eq(op, al_sym("sub-r")) ||
          al_eq(op, al_sym("add-r")) ||
          al_eq(op, al_sym("sub-ext")) ||
          al_eq(op, al_sym("add-ext")) ||
          al_eq(op, al_sym("mov-rr"))) &&
        al_is_pair(al_tail(ins)) &&
        al_equal(al_nth(int64_t{1}, ins), int64_t{31})));
  } else {
    const auto op = al_head(ins);
    return (al_equal(op, int64_t{0}) ||
      al_equal(op, int64_t{5}) ||
      al_equal(op, int64_t{6}) ||
      al_equal(op, int64_t{7}) ||
      al_equal(op, int64_t{8}) ||
      al_equal(op, int64_t{9}) ||
      al_equal(op, int64_t{18}) ||
      al_equal(op, int64_t{19}) ||
      al_equal(op, int64_t{20}) ||
      al_equal(op, int64_t{21}) ||
      al_equal(op, int64_t{59}) ||
      al_equal(op, int64_t{60}) ||
      al_truthy([&]() -> AlVal {
        const auto [_rm, wm, _xr, _xw] = xav_amir_rw_masks(ins);
        return (!((wm & int64_t{16}) == int64_t{0}));
      }()));
  }
}

/// Check that no control-flow or `sp`-modifying instruction appears in `[lo, hi)` of `imap`.
// local
[[nodiscard]] bool xav_t2_no_bar_p(std::string arch, auto imap, int64_t lo, int64_t hi) {
  if (lo >= hi) {
    return true;
  } else if (xav_t2_bar_inst_p(arch, al_vec_ref(imap, lo))) {
    return false;
  } else {
    return xav_t2_no_bar_p(arch, imap, al_fx_add(lo, int64_t{1}), hi);
  }
}

/// Map x86-64 SysV ABI argument index `0..5` to physical register number (`rdi=7, rsi=6, rdx=2, rcx=1, r8=8, r9=9`).
// local
[[nodiscard]] int64_t xav_t2_x64_gpr_arg(int64_t i) {
  if (i == int64_t{0}) {
    return int64_t{7};
  } else if (i == int64_t{1}) {
    return int64_t{6};
  } else if (i == int64_t{2}) {
    return int64_t{2};
  } else if (i == int64_t{3}) {
    return int64_t{1};
  } else if (i == int64_t{4}) {
    return int64_t{8};
  } else {
    return int64_t{9};
  }
}

/// Parse FP register number from `"xmmN"` or `"dN"`.
// local
[[nodiscard]] int64_t xav_t2_fp_reg_num(std::string nm) {
  const auto n = al_len(nm);
  if ((n > int64_t{3}) && al_string_eq_at(nm, int64_t{0}, "xmm")) {
    return al_int(al_sub(nm, int64_t{3}, n));
  } else if ((n > int64_t{1}) && al_string_eq_at(nm, int64_t{0}, "d")) {
    return al_int(al_sub(nm, int64_t{1}, n));
  } else {
    return int64_t{-1};
  }
}

/// Seed initial value-token map (`"g:R"` / `"f:R"` / `"m:DISP" -> token`) from entry register parameters and closure-self.
// local
[[nodiscard]] AlVal xav_t2_seed_entry_tokens(std::string arch, auto params, auto rows, auto acc) {
  if ((!al_is_pair(params)) || (!al_is_pair(rows))) {
    const auto ck = (al_equal(arch, "a64") ? "g:9" : "g:10");
    if (al_has(acc, ck)) {
      return acc;
    } else {
      return al_put(acc, ck, "clo:self");
    }
  } else {
    const auto pnm = al_if(al_is_pair(al_head(params)), [&]() { return xav_air_id(al_head(al_head(params))); }, [&]() { return ""; });
    const auto row = al_head(rows);
    const auto cls = al_nth(int64_t{2}, row);
    const auto loc = al_nth(int64_t{3}, row);
    const auto tok = al_cat("param:", pnm);
    if (al_equal(cls, "gpr") && al_truthy(fixnump(loc))) {
      const auto r = al_if(al_equal(arch, "a64"), [&]() { return loc; }, [&]() { return xav_t2_x64_gpr_arg(loc); });
      return xav_t2_seed_entry_tokens(
        arch,
        al_tail(params),
        al_tail(rows),
        al_put(acc, al_cat("g:", al_str(r)), tok)
      );
    } else if (al_equal(cls, "fp") && al_is_str(loc)) {
      const auto r = xav_t2_fp_reg_num(loc);
      return xav_t2_seed_entry_tokens(
        arch,
        al_tail(params),
        al_tail(rows),
        al_if((r >= int64_t{0}), [&]() { return al_put(acc, al_cat("f:", al_str(r)), tok); }, [&]() { return acc; })
      );
    } else if (al_equal(cls, "extra") && al_is_pair(loc) && al_truthy(fixnump(al_head(loc)))) {
      const auto off = al_fx_add(int64_t{512}, al_fx_mul(int64_t{8}, al_head(loc)));
      return xav_t2_seed_entry_tokens(
        arch,
        al_tail(params),
        al_tail(rows),
        al_put(acc, al_cat("tc:", al_str(off)), tok)
      );
    } else {
      return xav_t2_seed_entry_tokens(arch, al_tail(params), al_tail(rows), acc);
    }
  }
}

/// Apply `cdefs` bindings at `idx` (list of `(dst-reg . vid)`) onto token map `tmap` for `ins`.
// local
[[nodiscard]] AlVal xav_t2_apply_cdefs(std::string arch, auto ins, auto binds, auto tmap) {
  if (!al_is_pair(binds)) {
    return tmap;
  } else {
    const auto b = al_head(binds);
    const auto r = al_head(b);
    const auto vid = al_tail(b);
    const auto fp_p = [&]() -> AlVal {
      if (al_equal(arch, "a64")) {
        return (al_is_pair(ins) &&
          (al_eq(al_head(ins), al_sym("ldr-d")) || al_eq(al_head(ins), al_sym("ldp-d-off"))));
      } else {
        return (al_is_pair(ins) && al_equal(al_head(ins), int64_t{95}));
      }
    }();
    const auto k = al_cat((al_truthy(fp_p) ? "f:" : "g:"), al_str(r));
    return xav_t2_apply_cdefs(arch, ins, al_tail(binds), al_put(tmap, k, al_cat("param:", vid)));
  }
}

/// True when token key `k` names an ABI callee-saved register on `arch` (x64: rbx/rbp/r12..r15; a64: x19..x29/d8..d15).
// local
[[nodiscard]] bool xav_t2_callee_saved_key_p(std::string arch, std::string k) {
  if (al_equal(arch, "a64")) {
    if ((al_len(k) > int64_t{2}) && al_string_eq_at(k, int64_t{0}, "g:")) {
      const auto r = al_int(al_sub(k, int64_t{2}, al_len(k)));
      return ((r >= int64_t{19}) && (r <= int64_t{29}));
    } else if ((al_len(k) > int64_t{2}) && al_string_eq_at(k, int64_t{0}, "f:")) {
      const auto r = al_int(al_sub(k, int64_t{2}, al_len(k)));
      return ((r >= int64_t{8}) && (r <= int64_t{15}));
    } else {
      return false;
    }
  } else if ((al_len(k) > int64_t{2}) && al_string_eq_at(k, int64_t{0}, "g:")) {
    const auto r = al_int(al_sub(k, int64_t{2}, al_len(k)));
    return ((r == int64_t{3}) || (r == int64_t{5}) || ((r >= int64_t{12}) && (r <= int64_t{15})));
  } else {
    return false;
  }
}

/// Clear volatile register keys and all `"tc:*"` keys across a call, keeping frame spill slots (`"m:*"`),
/// call counters (`"cc:*"`/`"rcc:*"`), `"sp"`, `"f64clean"`, and ABI callee-saved registers.
// local
[[nodiscard]] AlVal xav_t2_keep_call_tokens(std::string arch, auto ks, auto tmap, auto acc) {
  if (!al_is_pair(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return xav_t2_keep_call_tokens(
      arch,
      al_tail(ks),
      tmap,
      [&]() -> AlVal {
        if (al_is_str(k) &&
          (((al_len(k) >= int64_t{2}) && al_string_eq_at(k, int64_t{0}, "m:")) ||
            xav_t2_cc_key_p(k) ||
            al_truthy(xav_t2_us_key_p(k)) ||
            al_equal(k, "sp") ||
            al_equal(k, "f64clean") ||
            xav_t2_callee_saved_key_p(arch, k))) {
          return al_put(acc, k, al_get(tmap, k));
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Remove every `<pfx><DISP>` key in `tmap` whose 8-byte interval `[DISP, DISP+8)` overlaps `[lo, hi)`.
// local
[[nodiscard]] AlVal xav_t2_drop_pfx_overlap(auto ks, std::string pfx, int64_t plen, int64_t lo, int64_t hi, auto tmap) {
  if (!al_is_pair(ks)) {
    return tmap;
  } else {
    const auto k = al_head(ks);
    if (al_is_str(k) && (al_len(k) > plen) && al_string_eq_at(k, int64_t{0}, pfx)) {
      const auto d = al_int(al_sub(k, plen, al_len(k)));
      if ((d < hi) && (lo < al_fx_add(d, int64_t{8}))) {
        return xav_t2_drop_pfx_overlap(al_tail(ks), pfx, plen, lo, hi, al_del(tmap, k));
      } else {
        return xav_t2_drop_pfx_overlap(al_tail(ks), pfx, plen, lo, hi, tmap);
      }
    } else {
      return xav_t2_drop_pfx_overlap(al_tail(ks), pfx, plen, lo, hi, tmap);
    }
  }
}

/// Remove every `"m:DISP"` key in `tmap` whose 8-byte interval `[DISP, DISP+8)` overlaps `[lo, hi)`.
// local
[[nodiscard]] AlVal xav_t2_drop_mem_overlap(auto ks, int64_t lo, int64_t hi, auto tmap) {
  return xav_t2_drop_pfx_overlap(ks, "m:", int64_t{2}, lo, hi, tmap);
}

/// Remove every `"tc:OFF"` key in `tmap` whose 8-byte interval `[OFF, OFF+8)` overlaps `[lo, hi)`.
// local
[[nodiscard]] AlVal xav_t2_drop_tc_overlap(auto ks, int64_t lo, int64_t hi, auto tmap) {
  return xav_t2_drop_pfx_overlap(ks, "tc:", int64_t{3}, lo, hi, tmap);
}

/// Remove all `"m:*"` keys from `tmap` when an aliased or unknown-base store may clobber frame spill slots.
// local
[[nodiscard]] AlVal xav_t2_drop_all_mem(auto ks, auto tmap) {
  if (!al_is_pair(ks)) {
    return tmap;
  } else {
    const auto k = al_head(ks);
    if (al_is_str(k) && (al_len(k) > int64_t{2}) && al_string_eq_at(k, int64_t{0}, "m:")) {
      return xav_t2_drop_all_mem(al_tail(ks), al_del(tmap, k));
    } else {
      return xav_t2_drop_all_mem(al_tail(ks), tmap);
    }
  }
}

/// Remove all `"tc:*"` keys from `tmap` when a TC-derived store may clobber TC extra-arg slots.
// local
[[nodiscard]] AlVal xav_t2_drop_all_tc(auto ks, auto tmap) {
  if (!al_is_pair(ks)) {
    return tmap;
  } else {
    const auto k = al_head(ks);
    if (al_is_str(k) && (al_len(k) > int64_t{3}) && al_string_eq_at(k, int64_t{0}, "tc:")) {
      return xav_t2_drop_all_tc(al_tail(ks), al_del(tmap, k));
    } else {
      return xav_t2_drop_all_tc(al_tail(ks), tmap);
    }
  }
}

/// Filter `tmap` across a catch-unwind edge: keep only frame spills (`"m:*"`), `"sp"`, `"f64clean"`, and call counters
/// (`"cc:*"`/`"rcc:*"`); drop all registers, `"tc:*"`, and `"hclean"` (callee may have mutated the heap before unwinding).
// local
[[nodiscard]] AlVal xav_t2_catch_keep_tokens(auto ks, auto tmap, auto acc) {
  if (!al_is_pair(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return xav_t2_catch_keep_tokens(
      al_tail(ks),
      tmap,
      [&]() -> AlVal {
        if (al_is_str(k) &&
          (((al_len(k) >= int64_t{2}) && al_string_eq_at(k, int64_t{0}, "m:")) ||
            xav_t2_cc_key_p(k) ||
            al_truthy(xav_t2_us_key_p(k)) ||
            al_equal(k, "sp") ||
            al_equal(k, "f64clean"))) {
          return al_put(acc, k, al_get(tmap, k));
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Stringify a label operand safely (handles symbols, strings, and numeric local labels without crashing `cat`).
// local
[[nodiscard]] std::string xav_t2_lbl_str(auto x) {
  const auto id = xav_air_id(x);
  if (al_is_str(id)) {
    return id;
  } else {
    return al_str(x);
  }
}

/// Parse `"fp:DISP"` token into integer `DISP`, or return `nil`.
// local
[[nodiscard]] AlVal xav_t2_parse_fp_off(auto tok) {
  if (al_is_str(tok) && (al_len(tok) > int64_t{3}) && al_string_eq_at(tok, int64_t{0}, "fp:")) {
    return al_int(al_sub(tok, int64_t{3}, al_len(tok)));
  } else {
    return nullptr;
  }
}

/// True when `imap` at index `i` is an x86-64 epilogue `mov rsp, rbp; pop rbp; ret/jmp`.
// local
[[nodiscard]] bool xav_t2_x64_epi_p(auto imap, int64_t i, int64_t n) {
  return ((al_fx_add(i, int64_t{2}) < n) &&
    al_equal(al_vec_ref(imap, i), sexp(int64_t{1}, int64_t{4}, int64_t{5})) &&
    al_equal(al_vec_ref(imap, al_fx_add(i, int64_t{1})), sexp(int64_t{19}, int64_t{5})) &&
    al_truthy([&]() -> AlVal {
      const auto t2 = al_vec_ref(imap, al_fx_add(i, int64_t{2}));
      return (al_is_pair(t2) &&
        (al_equal(al_head(t2), int64_t{21}) ||
          al_equal(al_head(t2), int64_t{7}) ||
          al_equal(al_head(t2), int64_t{60})));
    }()));
}

/// Prove constant `sp = fp + pro-sp` at every label/branch/call across `imap[0..n)` (allowing balanced intra-block
/// AArch64 scratch-spill `sub-i/add-i 31 31 K` pairs), or return `nil` on any unbalanced or unknown `sp`/`fp` write.
// local
[[nodiscard]] AlVal xav_t2_prove_frame_sp(std::string arch, auto imap, int64_t i, int64_t n, auto pro_sp, auto cur_sp, bool in_pro, bool seen_bp) {
  if (i >= n) {
    if (seen_bp && al_truthy(fixnump(pro_sp)) && (cur_sp == pro_sp)) {
      return pro_sp;
    } else {
      return nullptr;
    }
  } else {
    const auto ins = al_vec_ref(imap, i);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    if (al_equal(arch, "a64")) {
      if (al_equal(ins, sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}))) {
        if (in_pro && (!seen_bp)) {
          return xav_t2_prove_frame_sp(
            arch,
            imap,
            al_fx_add(i, int64_t{1}),
            n,
            int64_t{0},
            int64_t{0},
            true,
            true
          );
        } else {
          return nullptr;
        }
      } else if (al_eq(op, al_sym("sub-i")) &&
        (xav_list_len(ins) >= int64_t{4}) &&
        al_equal(al_nth(int64_t{1}, ins), int64_t{31}) &&
        al_equal(al_nth(int64_t{2}, ins), int64_t{31}) &&
        al_truthy(fixnump(al_nth(int64_t{3}, ins)))) {
        if (!(seen_bp && al_truthy(fixnump(pro_sp)))) {
          return nullptr;
        } else if (in_pro) {
          const auto ns = al_fx_sub(pro_sp, al_nth(int64_t{3}, ins));
          return xav_t2_prove_frame_sp(arch, imap, al_fx_add(i, int64_t{1}), n, ns, ns, true, true);
        } else {
          return xav_t2_prove_frame_sp(
            arch,
            imap,
            al_fx_add(i, int64_t{1}),
            n,
            pro_sp,
            al_fx_sub(cur_sp, al_nth(int64_t{3}, ins)),
            false,
            true
          );
        }
      } else if (al_eq(op, al_sym("add-i")) &&
        (xav_list_len(ins) >= int64_t{4}) &&
        al_equal(al_nth(int64_t{1}, ins), int64_t{31}) &&
        al_equal(al_nth(int64_t{2}, ins), int64_t{31}) &&
        al_truthy(fixnump(al_nth(int64_t{3}, ins)))) {
        if (seen_bp && al_truthy(fixnump(pro_sp)) && (!in_pro)) {
          return xav_t2_prove_frame_sp(
            arch,
            imap,
            al_fx_add(i, int64_t{1}),
            n,
            pro_sp,
            al_fx_add(cur_sp, al_nth(int64_t{3}, ins)),
            false,
            true
          );
        } else {
          return nullptr;
        }
      } else if (al_equal(ins, sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29})) &&
        (al_fx_add(i, int64_t{1}) < n) &&
        al_equal(al_vec_ref(imap, al_fx_add(i, int64_t{1})), sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}))) {
        return xav_t2_prove_frame_sp(
          arch,
          imap,
          al_fx_add(i, int64_t{2}),
          n,
          pro_sp,
          pro_sp,
          false,
          seen_bp
        );
      } else if (seen_bp &&
        (((al_eq(op, al_sym("sub-i")) ||
              al_eq(op, al_sym("add-i")) ||
              al_eq(op, al_sym("sub-r")) ||
              al_eq(op, al_sym("add-r")) ||
              al_eq(op, al_sym("mov-rr"))) &&
            al_is_pair(al_tail(ins)) &&
            (al_equal(al_nth(int64_t{1}, ins), int64_t{31}) ||
              al_equal(al_nth(int64_t{1}, ins), int64_t{29}))) ||
          al_eq(op, al_sym("stp-pre")) ||
          al_eq(op, al_sym("ldp-post")))) {
        return nullptr;
      } else {
        const auto cf = ((i > int64_t{0}) &&
          (al_eq(op, al_sym("lbl")) ||
            al_eq(op, al_sym("b")) ||
            al_eq(op, al_sym("bcond")) ||
            al_eq(op, al_sym("cbz")) ||
            al_eq(op, al_sym("cbnz")) ||
            al_eq(op, al_sym("tbz")) ||
            al_eq(op, al_sym("tbnz")) ||
            al_eq(op, al_sym("bl")) ||
            al_eq(op, al_sym("blr"))));
        if (seen_bp && al_truthy(cf) && al_truthy(fixnump(pro_sp)) && (!(cur_sp == pro_sp))) {
          return nullptr;
        } else {
          return xav_t2_prove_frame_sp(
            arch,
            imap,
            al_fx_add(i, int64_t{1}),
            n,
            pro_sp,
            cur_sp,
            (in_pro && ((!seen_bp) || (!al_truthy(cf)))),
            seen_bp
          );
        }
      }
    } else if (al_equal(ins, sexp(int64_t{1}, int64_t{5}, int64_t{4}))) {
      if (in_pro && (!seen_bp)) {
        return xav_t2_prove_frame_sp(
          arch,
          imap,
          al_fx_add(i, int64_t{1}),
          n,
          int64_t{0},
          int64_t{0},
          true,
          true
        );
      } else {
        return nullptr;
      }
    } else if ((al_equal(op, int64_t{20}) || al_equal(op, int64_t{18})) &&
      in_pro &&
      seen_bp &&
      al_truthy(fixnump(pro_sp))) {
      const auto ns = al_fx_sub(pro_sp, int64_t{8});
      return xav_t2_prove_frame_sp(arch, imap, al_fx_add(i, int64_t{1}), n, ns, ns, true, true);
    } else if (al_equal(op, int64_t{12}) &&
      (xav_list_len(ins) >= int64_t{3}) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{4}) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins)))) {
      if (in_pro && seen_bp && al_truthy(fixnump(pro_sp))) {
        const auto ns = al_fx_sub(pro_sp, al_nth(int64_t{2}, ins));
        return xav_t2_prove_frame_sp(arch, imap, al_fx_add(i, int64_t{1}), n, ns, ns, true, true);
      } else {
        return nullptr;
      }
    } else if (xav_t2_x64_epi_p(imap, i, n)) {
      return xav_t2_prove_frame_sp(
        arch,
        imap,
        al_fx_add(i, int64_t{2}),
        n,
        pro_sp,
        pro_sp,
        false,
        seen_bp
      );
    } else if (seen_bp &&
      (al_equal(op, int64_t{18}) ||
        al_equal(op, int64_t{19}) ||
        al_equal(op, int64_t{20}) ||
        al_truthy([&]() -> AlVal {
          const auto [_rm, wm, _xr, _xw] = xav_amir_rw_masks(ins);
          return (!((wm & int64_t{48}) == int64_t{0}));
        }()))) {
      return nullptr;
    } else {
      const auto pro1 = al_and(
        in_pro,
        [&]() -> AlVal {
          return ((!seen_bp) ||
            (!((i > int64_t{0}) &&
              (al_equal(op, int64_t{0}) ||
                al_equal(op, int64_t{5}) ||
                al_equal(op, int64_t{7}) ||
                al_equal(op, int64_t{9}) ||
                al_equal(op, int64_t{59})))));
        }
      );
      return xav_t2_prove_frame_sp(
        arch,
        imap,
        al_fx_add(i, int64_t{1}),
        n,
        pro_sp,
        cur_sp,
        al_truthy(pro1),
        seen_bp
      );
    }
  }
}

/// Build `MIR-label -> AIR-fn-name` map across `fents` from each entry's `(ev 1 (air-fn ...) ...)` tag.
// local
[[nodiscard]] AlVal xav_t2_lbl_to_air_map(auto fents, auto acc) {
  if (!al_is_pair(fents)) {
    return acc;
  } else {
    const auto fe = al_head(fents);
    const auto lbl = al_if((al_is_pair(fe) && al_is_str(al_nth(int64_t{0}, fe))), [&]() { return al_nth(int64_t{0}, fe); }, [&]() { return nullptr; });
    const auto anm = al_if((al_is_pair(fe) && (xav_list_len(fe) >= int64_t{7})), [&]() { return xav_t2_find_air_fn_tag(al_nth(int64_t{6}, fe)); }, [&]() { return nullptr; });
    return xav_t2_lbl_to_air_map(
      al_tail(fents),
      al_if((al_is_str(lbl) && al_is_str(anm)), [&]() { return al_put(acc, lbl, anm); }, [&]() { return acc; })
    );
  }
}

/// Update token map across a direct or indirect call: drop volatile regs, `tc:*`, and `hclean` (except for pure
/// runtime `rt_f64_unbox`), keep `m:*`/`cc:*`/`rcc:*`/`sp`/callee-saved, model runtime `rt_f64_unbox(arg0)` as
/// `(load <arg0> 3)`, bind `f:0`/`g:0` to `"call:C#K"` for user AIR calls resolved via `lbl-to-air` (`"cc:C"`), and
/// isolate runtime symbols in `"rtcall:T#K"` / `"rcc:T"` so they never collide with user AIR call ordinals.
// local
[[nodiscard]] AlVal xav_t2_step_call_tok(std::string arch, auto tgt, auto lbl_to_air, int64_t idx, auto tmap) {
  if (al_equal(arch, "x64") &&
    al_is_str(tgt) &&
    (!(al_has(lbl_to_air, tgt))) &&
    al_equal(tgt, "rt_x64_wr_slow")) {
    return al_put(al_del(tmap, "g:11"), "g:10", al_cat("inst:", al_str(idx)));
  } else {
    const auto t1 = xav_t2_keep_call_tokens(arch, al_map_keys(tmap), tmap, AlMap{});
    if (!al_is_str(tgt)) {
      return t1;
    } else if ((!(al_has(lbl_to_air, tgt))) && al_equal(tgt, "rt_f64_unbox")) {
      const auto t1c = al_if(al_has(tmap, "hclean"), [&]() { return al_put(t1, "hclean", "1"); }, [&]() { return t1; });
      const auto a0k = (al_equal(arch, "a64") ? "g:0" : "g:7");
      const auto a0t = al_if(al_has(tmap, a0k), [&]() { return al_get(tmap, a0k); }, [&]() { return nullptr; });
      if (al_is_str(a0t)) {
        return al_put(t1c, "f:0", al_cat("(load ", a0t, " 3)"));
      } else {
        const auto ck = "rcc:rt_f64_unbox";
        const auto k = al_if(al_has(t1c, ck), [&]() { return al_get(t1c, ck); }, [&]() { return int64_t{0}; });
        if (al_truthy(fixnump(k))) {
          const auto ctok = al_cat("rtcall:rt_f64_unbox#", al_str(k));
          return al_put(al_put(al_put(t1c, ck, al_fx_add(k, int64_t{1})), "f:0", ctok), "g:0", ctok);
        } else {
          const auto itok = al_cat("inst:", al_str(idx));
          return al_put(al_put(al_put(t1c, ck, "?"), "f:0", itok), "g:0", itok);
        }
      }
    } else {
      const auto is_air = al_has(lbl_to_air, tgt);
      const auto t1a = al_if(((!al_truthy(is_air)) && al_equal(tgt, "rt_w1d_vec_writable") && al_has(tmap, "hclean")), [&]() { return al_put(t1, "hclean", "1"); }, [&]() { return t1; });
      const auto cname = al_if(al_truthy(is_air), [&]() { return al_get(lbl_to_air, tgt); }, [&]() { return tgt; });
      const auto ck = al_cat((al_truthy(is_air) ? "cc:" : "rcc:"), cname);
      const auto pfx = (al_truthy(is_air) ? "call:" : "rtcall:");
      const auto k = al_if(al_has(t1a, ck), [&]() { return al_get(t1a, ck); }, [&]() { return int64_t{0}; });
      const auto uk = al_cat("us:", cname);
      const auto me = al_str(idx);
      const auto pv_u = al_map_get_or(t1a, uk, nullptr);
      const auto nu = [&]() -> AlVal {
        if (al_is_null(pv_u)) {
          return me;
        } else if (al_equal(pv_u, me)) {
          return me;
        } else {
          return "!";
        }
      }();
      const auto t1u = al_if(al_truthy(is_air), [&]() { return al_put(t1a, uk, nu); }, [&]() { return t1a; });
      if (al_truthy(fixnump(k))) {
        const auto ctok = al_cat(pfx, cname, "#", al_str(k));
        return al_put(al_put(al_put(t1u, ck, al_fx_add(k, int64_t{1})), "f:0", ctok), "g:0", ctok);
      } else if (al_truthy(is_air) && al_equal(nu, me)) {
        const auto ctok = al_cat("call:", cname, "#0");
        const auto t1b = xav_t2_drop_tok_sub(al_map_keys(t1u), ctok, t1u);
        return al_put(al_put(al_put(t1b, ck, "?"), "f:0", ctok), "g:0", ctok);
      } else {
        const auto itok = al_cat("inst:", al_str(idx));
        return al_put(al_put(al_put(t1u, ck, "?"), "f:0", itok), "g:0", itok);
      }
    }
  }
}

/// Decode ARM64 8-bit VFP `fmov` immediate `imm8` into its exact 64-bit IEEE-754 decimal bit string.
// local
[[nodiscard]] std::string xav_t2_a64_fmov_imm8_str(int64_t imm8) {
  const auto sgn = (al_shr(imm8, int64_t{7}) & int64_t{1});
  const auto b6 = (al_shr(imm8, int64_t{6}) & int64_t{1});
  const auto nb6 = al_fx_sub(int64_t{1}, b6);
  const auto e10 = (al_shr(imm8, int64_t{4}) & int64_t{3});
  const auto exp11 = (al_shl(nb6, int64_t{10}) | (al_shl(((b6 == int64_t{1}) ? int64_t{255} : int64_t{0}), int64_t{2}) | e10));
  const auto mant = (imm8 & int64_t{15});
  const auto p48 = int64_t{281474976710656LL};
  const auto p52 = int64_t{4503599627370496LL};
  const auto mag = ((exp11 * p52) + (mant * p48));
  return al_str(al_if((sgn == int64_t{0}), [&]() { return mag; }, [&]() { return (mag - al_big_int("18446744073709551616")); }));
}

/// Lexicographical `<` on two strings (for canonical commutative expression tokens).
// local
[[nodiscard]] bool xav_t2_str_lt_p(std::string a, std::string b) {
  return xav_t2_str_lt_loop(a, b, int64_t{0}, al_len(a), al_len(b));
}

/// Tail loop for xav-t2-str-lt-p.
// local
[[nodiscard]] bool xav_t2_str_lt_loop(std::string a, std::string b, int64_t i, int64_t na, int64_t nb) {
  if (i >= na) {
    return (na < nb);
  } else if (i >= nb) {
    return false;
  } else {
    const auto ca = al_at(a, i);
    const auto cb = al_at(b, i);
    if (ca < cb) {
      return true;
    } else if (ca > cb) {
      return false;
    } else {
      return xav_t2_str_lt_loop(a, b, al_fx_add(i, int64_t{1}), na, nb);
    }
  }
}

/// Canonical structural expression token for binary FP op `op` (`"fadd"`, `"fsub"`, `"fmul"`, `"fdiv"`).
// local
[[nodiscard]] std::string xav_t2_bin_tok(std::string op, std::string ta, std::string tb) {
  if ((al_equal(op, "fadd") || al_equal(op, "fmul")) && xav_t2_str_lt_p(tb, ta)) {
    return al_cat("(", op, " ", tb, " ", ta, ")");
  } else {
    return al_cat("(", op, " ", ta, " ", tb, ")");
  }
}

/// Look up expected token for AIR-L operand `op` in `air-toks` (variable name or inline `(i N)` immediate), or nil.
// local
[[nodiscard]] AlVal xav_t2_air_op_tok(auto op, auto air_toks) {
  if (al_is_pair(op) &&
    (xav_list_len(op) == int64_t{2}) &&
    al_equal(xav_air_id(al_head(op)), "i") &&
    al_is_int(al_nth(int64_t{1}, op))) {
    return al_cat("imm:", al_str(al_nth(int64_t{1}, op)));
  } else if (!al_is_pair(op)) {
    const auto id = xav_air_id(op);
    if (al_has(air_toks, id)) {
      return al_get(air_toks, id);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Extract parameter name list from an AIR-L block's param list `((p0 t0) ...)`.
// local
[[nodiscard]] AlVal xav_t2_air_blk_pnames(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xav_t2_air_blk_pnames(
      al_tail(ps),
      al_cons(al_if(al_is_pair(p), [&]() { return xav_air_id(al_head(p)); }, [&]() { return ""; }), acc)
    );
  }
}

/// Target block name of a bare label `lbl` or parameterized branch target `(lbl a0 ...)`.
// local
[[nodiscard]] std::string xav_t2_air_arm_tgt(auto arm) {
  return xav_air_id(al_if(al_is_pair(arm), [&]() { return al_head(arm); }, [&]() { return arm; }));
}

/// Record incoming edge arguments of branch target `arm` (`lbl` or `(lbl a0 ...)`) into `jmap`.
// local
[[nodiscard]] AlVal xav_t2_air_add_arm(auto arm, auto jmap) {
  const auto tgt = xav_t2_air_arm_tgt(arm);
  if (al_len(tgt) > int64_t{0}) {
    return al_put(jmap, tgt, al_cons(al_if(al_is_pair(arm), [&]() { return al_tail(arm); }, [&]() { return nullptr; }), al_map_get_or(jmap, tgt, nullptr)));
  } else {
    return jmap;
  }
}

/// Record incoming edge arguments of `switch` case pairs `((k arm) ...)` into `jmap`.
// local
[[nodiscard]] AlVal xav_t2_air_add_sw_arms(auto cases, auto jmap) {
  if (!al_is_pair(cases)) {
    return jmap;
  } else {
    const auto c = al_head(cases);
    return xav_t2_air_add_sw_arms(
      al_tail(cases),
      al_if((al_is_pair(c) && (xav_list_len(c) >= int64_t{2})), [&]() { return xav_t2_air_add_arm(al_nth(int64_t{1}, c), jmap); }, [&]() { return jmap; })
    );
  }
}

/// Record incoming edge arguments from an AIR-L terminator (`jump`, `br`, `switch`) into `jmap`.
// local
[[nodiscard]] AlVal xav_t2_air_add_term_jumps(auto term, auto jmap) {
  if (!al_is_pair(term)) {
    return jmap;
  } else {
    const auto op = xav_air_id(al_head(term));
    const auto n = xav_list_len(term);
    if (al_equal(op, "jump") && (n >= int64_t{2})) {
      if (al_is_pair(al_nth(int64_t{1}, term))) {
        return xav_t2_air_add_arm(al_nth(int64_t{1}, term), jmap);
      } else {
        const auto tgt = xav_air_id(al_nth(int64_t{1}, term));
        if (al_len(tgt) > int64_t{0}) {
          return al_put(jmap, tgt, al_cons(al_tail(al_tail(term)), al_map_get_or(jmap, tgt, nullptr)));
        } else {
          return jmap;
        }
      }
    } else if (al_equal(op, "br") && (n >= int64_t{4})) {
      return xav_t2_air_add_arm(
        al_nth(int64_t{3}, term),
        xav_t2_air_add_arm(al_nth(int64_t{2}, term), jmap)
      );
    } else if (al_equal(op, "switch") && (n >= int64_t{3})) {
      return xav_t2_air_add_sw_arms(
        al_tail(al_tail(al_tail(term))),
        xav_t2_air_add_arm(al_nth(int64_t{2}, term), jmap)
      );
    } else {
      return jmap;
    }
  }
}

/// Collect `(bname -> param-names)` and `(bname -> list-of-incoming-arg-lists)` across AIR-L blocks `blks`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xav_t2_air_collect_jumps(auto blks, auto bparams, auto jmap) {
  if (!al_is_pair(blks)) {
    return std::make_tuple(bparams, jmap);
  } else {
    const auto blk = al_head(blks);
    if (!(al_is_pair(blk) &&
      al_equal(xav_air_id(al_head(blk)), "block") &&
      (xav_list_len(blk) >= int64_t{4}))) {
      return xav_t2_air_collect_jumps(al_tail(blks), bparams, jmap);
    } else {
      const auto bnm = xav_air_id(al_nth(int64_t{1}, blk));
      const auto bps = xav_t2_air_blk_pnames(al_nth(int64_t{2}, blk), nullptr);
      const auto bp1 = al_if(al_is_pair(bps), [&]() { return al_put(bparams, bnm, bps); }, [&]() { return bparams; });
      const auto b0 = al_tail(al_tail(al_tail(blk)));
      const auto body = [&]() -> AlVal {
        if (al_is_pair(b0) &&
          al_is_pair(al_head(b0)) &&
          al_equal(xav_air_id(al_head(al_head(b0))), "attrs")) {
          return al_tail(b0);
        } else {
          return b0;
        }
      }();
      const auto term = al_if(al_is_pair(body), [&]() { return al_head(al_reverse(body)); }, [&]() { return nullptr; });
      const auto jm1 = xav_t2_air_add_term_jumps(term, jmap);
      return xav_t2_air_collect_jumps(al_tail(blks), bp1, jm1);
    }
  }
}

/// Return the joined expected token (unanimous or 2-way `(phi A B)`) for block param `k` across all incoming edges, or nil.
// local
[[nodiscard]] AlVal xav_t2_air_jump_param_tok(auto jlists, int64_t k, auto air_toks, auto cur) {
  if (!al_is_pair(jlists)) {
    return cur;
  } else {
    const auto args = al_head(jlists);
    const auto tok = al_if((k < xav_list_len(args)), [&]() { return xav_t2_air_op_tok(al_nth(k, args), air_toks); }, [&]() { return nullptr; });
    if (!al_is_str(tok)) {
      return nullptr;
    } else if (al_is_null(cur)) {
      return xav_t2_air_jump_param_tok(al_tail(jlists), k, air_toks, tok);
    } else {
      const auto m = xav_t2_phi_meet(cur, tok);
      if (al_is_str(m)) {
        return xav_t2_air_jump_param_tok(al_tail(jlists), k, air_toks, m);
      } else {
        return nullptr;
      }
    }
  }
}

/// Bind block parameters `pnames` of one block whose incoming `(jump ...)` arguments all agree on one expected token.
// local
[[nodiscard]] AlVal xav_t2_air_bind_bparams(auto pnames, int64_t k, auto jlists, auto air_toks) {
  if (!al_is_pair(pnames)) {
    return air_toks;
  } else {
    const auto pn = al_head(pnames);
    const auto tok = al_if(((al_len(pn) > int64_t{0}) && (!(al_has(air_toks, pn)))), [&]() { return xav_t2_air_jump_param_tok(jlists, k, air_toks, nullptr); }, [&]() { return nullptr; });
    return xav_t2_air_bind_bparams(
      al_tail(pnames),
      al_fx_add(k, int64_t{1}),
      jlists,
      al_if(al_is_str(tok), [&]() { return al_put(air_toks, pn, tok); }, [&]() { return air_toks; })
    );
  }
}

/// Propagate unanimous incoming `(jump ...)` tokens into all AIR-L block parameters.
// local
[[nodiscard]] AlVal xav_t2_air_prop_bparams(auto bks, auto bparams, auto jmap, auto air_toks) {
  if (!al_is_pair(bks)) {
    return air_toks;
  } else {
    const auto b = al_head(bks);
    const auto jlists = al_map_get_or(jmap, b, nullptr);
    return xav_t2_air_prop_bparams(
      al_tail(bks),
      bparams,
      jmap,
      al_if(al_is_pair(jlists), [&]() { return xav_t2_air_bind_bparams(al_get(bparams, b), int64_t{0}, jlists, air_toks); }, [&]() { return air_toks; })
    );
  }
}

/// Extract successor block names from an AIR-L block terminator (`jump`, `br`, `switch`).
// local
[[nodiscard]] AlVal xav_t2_air_term_succs(auto term) {
  if (!al_is_pair(term)) {
    return nullptr;
  } else {
    const auto op = xav_air_id(al_head(term));
    const auto n = xav_list_len(term);
    if (al_equal(op, "jump") && (n >= int64_t{2})) {
      return al_list(xav_t2_air_arm_tgt(al_nth(int64_t{1}, term)));
    } else if (al_equal(op, "br") && (n >= int64_t{4})) {
      return al_list(
        xav_t2_air_arm_tgt(al_nth(int64_t{2}, term)),
        xav_t2_air_arm_tgt(al_nth(int64_t{3}, term))
      );
    } else if (al_equal(op, "switch") && (n >= int64_t{3})) {
      return xav_t2_air_switch_succs(
        al_tail(al_tail(al_tail(term))),
        al_list(xav_t2_air_arm_tgt(al_nth(int64_t{2}, term)))
      );
    } else {
      return nullptr;
    }
  }
}

/// Collect target block names from AIR-L `switch` case pairs `((k lbl) ...)`.
// local
[[nodiscard]] AlVal xav_t2_air_switch_succs(auto cases, auto acc) {
  if (!al_is_pair(cases)) {
    return acc;
  } else {
    const auto c = al_head(cases);
    return xav_t2_air_switch_succs(
      al_tail(cases),
      al_if((al_is_pair(c) && (xav_list_len(c) >= int64_t{2})), [&]() { return al_cons(xav_t2_air_arm_tgt(al_nth(int64_t{1}, c)), acc); }, [&]() { return acc; })
    );
  }
}

/// True when any statement in AIR-L block body `forms` may write mutable heap memory.
// local
[[nodiscard]] bool xav_t2_air_blk_writes_p(auto forms) {
  if (!al_is_pair(forms)) {
    return false;
  } else {
    const auto f = al_head(forms);
    const auto is_eq = (al_is_pair(f) && al_equal(xav_air_id(al_head(f)), "=") && (xav_list_len(f) >= int64_t{3}));
    const auto rhs = al_if(al_truthy(is_eq), [&]() { return al_nth(int64_t{2}, f); }, [&]() { return f; });
    const auto op = al_if(al_is_pair(rhs), [&]() { return xav_air_id(al_head(rhs)); }, [&]() { return ""; });
    if (al_is_str(op) && xav_t2_air_heap_write_p(op, rhs)) {
      return true;
    } else {
      return xav_t2_air_blk_writes_p(al_tail(forms));
    }
  }
}

/// Mark all block names in `succs` as heap-dirty in `hdirty`, returning `(values hdirty chg)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xav_t2_air_mark_dirty(auto succs, auto hdirty, bool chg) {
  if (!al_is_pair(succs)) {
    return std::make_tuple(hdirty, chg);
  } else {
    const auto s = al_head(succs);
    if (al_is_str(s) && (!(al_has(hdirty, s)))) {
      return xav_t2_air_mark_dirty(al_tail(succs), al_put(hdirty, s, true), true);
    } else {
      return xav_t2_air_mark_dirty(al_tail(succs), hdirty, chg);
    }
  }
}

/// One pass propagating AIR-L heap-dirty status across block terminators.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xav_t2_air_dirty_pass(auto blks, auto hdirty, bool chg) {
  if (!al_is_pair(blks)) {
    return std::make_tuple(hdirty, chg);
  } else {
    const auto blk = al_head(blks);
    if (!(al_is_pair(blk) &&
      al_equal(xav_air_id(al_head(blk)), "block") &&
      (xav_list_len(blk) >= int64_t{4}))) {
      return xav_t2_air_dirty_pass(al_tail(blks), hdirty, chg);
    } else {
      const auto bnm = xav_air_id(al_nth(int64_t{1}, blk));
      const auto b0 = al_tail(al_tail(al_tail(blk)));
      const auto body = [&]() -> AlVal {
        if (al_is_pair(b0) &&
          al_is_pair(al_head(b0)) &&
          al_equal(xav_air_id(al_head(al_head(b0))), "attrs")) {
          return al_tail(b0);
        } else {
          return b0;
        }
      }();
      if (al_has(hdirty, bnm) || xav_t2_air_blk_writes_p(body)) {
        const auto term = al_if(al_is_pair(body), [&]() { return al_head(al_reverse(body)); }, [&]() { return nullptr; });
        const auto [hd1, chg1] = xav_t2_air_mark_dirty(xav_t2_air_term_succs(term), hdirty, chg);
        return xav_t2_air_dirty_pass(al_tail(blks), hd1, al_truthy(chg1));
      } else {
        return xav_t2_air_dirty_pass(al_tail(blks), hdirty, chg);
      }
    }
  }
}

/// Compute the fixed-point set of AIR-L block names whose entry is reachable after any heap store or call.
// local
[[nodiscard]] AlVal xav_t2_air_dirty_fix(auto blks, auto hdirty, int64_t steps) {
  if (steps <= int64_t{0}) {
    return hdirty;
  } else {
    const auto [hd1, chg] = xav_t2_air_dirty_pass(blks, hdirty, false);
    if (al_truthy(chg)) {
      return xav_t2_air_dirty_fix(blks, hd1, al_fx_sub(steps, int64_t{1}));
    } else {
      return hd1;
    }
  }
}

/// True when s-expr `x` contains `(kind f64)` (boxed f64 fact on an AIR-L parameter or `=` statement).
// local
[[nodiscard]] bool xav_t2_has_f64_kind_p(auto x) {
  if (!al_is_pair(x)) {
    return false;
  } else if ((xav_list_len(x) == int64_t{2}) &&
    al_equal(xav_air_id(al_head(x)), "kind") &&
    al_equal(xav_air_id(al_nth(int64_t{1}, x)), "f64")) {
    return true;
  } else {
    return (xav_t2_has_f64_kind_p(al_head(x)) || xav_t2_has_f64_kind_p(al_tail(x)));
  }
}

/// Record any parameter in `ps` carrying `(kind f64)` into boxed-f64 set `f64v`.
// local
[[nodiscard]] AlVal xav_t2_air_f64_params(auto ps, auto f64v) {
  if (!al_is_pair(ps)) {
    return f64v;
  } else {
    const auto p = al_head(ps);
    const auto pnm = al_if(al_is_pair(p), [&]() { return xav_air_id(al_head(p)); }, [&]() { return ""; });
    return xav_t2_air_f64_params(
      al_tail(ps),
      al_if(((al_len(pnm) > int64_t{0}) && xav_t2_has_f64_kind_p(p)), [&]() { return al_put(f64v, pnm, true); }, [&]() { return f64v; })
    );
  }
}

/// Poison any callee key in `m2` that is absent from `m1`.
// local
[[nodiscard]] AlVal xav_t2_air_ccnt_meet2(auto ks, auto m1, auto acc) {
  if (!al_is_pair(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return xav_t2_air_ccnt_meet2(
      al_tail(ks),
      m1,
      al_if(al_has(m1, k), [&]() { return acc; }, [&]() { return al_put(acc, k, "?"); })
    );
  }
}

/// Meet two AIR per-callee call-ordinal maps: keep equal counters, poison any disagreeing or one-sided callee to `"?"`.
// local
[[nodiscard]] AlVal xav_t2_air_ccnt_meet(auto ks, auto m1, auto m2, auto acc) {
  if (!al_is_pair(ks)) {
    return xav_t2_air_ccnt_meet2(al_map_keys(m2), m1, acc);
  } else {
    const auto k = al_head(ks);
    return xav_t2_air_ccnt_meet(
      al_tail(ks),
      m1,
      m2,
      al_if((al_has(m2, k) && al_equal(al_get(m1, k), al_get(m2, k))), [&]() { return al_put(acc, k, al_get(m1, k)); }, [&]() { return al_put(acc, k, "?"); })
    );
  }
}

/// Extract the body statement list from an AIR-L `(block BNM PARAMS [(attrs ...)] ...)` form.
// local
[[nodiscard]] AlVal xav_t2_air_blk_body(auto blk) {
  const auto b0 = al_tail(al_tail(al_tail(blk)));
  if (al_is_pair(b0) &&
    al_is_pair(al_head(b0)) &&
    al_equal(xav_air_id(al_head(al_head(b0))), "attrs")) {
    return al_tail(b0);
  } else {
    return b0;
  }
}

/// Build `(values entry-bnm bmap)` mapping AIR-L block names to body statement lists.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xav_t2_air_bmap(auto blks, auto acc, auto entry) {
  if (!al_is_pair(blks)) {
    return std::make_tuple(entry, acc);
  } else {
    const auto blk = al_head(blks);
    if (al_is_pair(blk) &&
      al_equal(xav_air_id(al_head(blk)), "block") &&
      (xav_list_len(blk) >= int64_t{4})) {
      const auto bnm = xav_air_id(al_nth(int64_t{1}, blk));
      return xav_t2_air_bmap(
        al_tail(blks),
        al_put(acc, bnm, xav_t2_air_blk_body(blk)),
        al_if(al_is_null(entry), [&]() { return bnm; }, [&]() { return entry; })
      );
    } else {
      return xav_t2_air_bmap(al_tail(blks), acc, entry);
    }
  }
}

/// Step per-callee call counters `cc` and active catch handlers `act` across one AIR-L block body `forms`,
/// recording `(handler-bnm cc outer-act)` catch-unwind edges in `cedges`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_t2_air_ccnt_step_body(auto forms, auto cc, auto act, auto cedges) {
  if (!al_is_pair(forms)) {
    return std::make_tuple(cc, act, cedges);
  } else {
    const auto f = al_head(forms);
    const auto is_eq = (al_is_pair(f) && al_equal(xav_air_id(al_head(f)), "=") && (xav_list_len(f) >= int64_t{3}));
    const auto rhs = al_if(al_truthy(is_eq), [&]() { return al_nth(int64_t{2}, f); }, [&]() { return f; });
    const auto op = al_if(al_is_pair(rhs), [&]() { return xav_air_id(al_head(rhs)); }, [&]() { return ""; });
    const auto n = al_if(al_is_pair(rhs), [&]() { return xav_list_len(rhs); }, [&]() { return int64_t{0}; });
    if (al_equal(op, "h.catch.enter") &&
      (n >= int64_t{2}) &&
      al_is_pair(al_nth(int64_t{1}, rhs)) &&
      al_equal(xav_air_id(al_head(al_nth(int64_t{1}, rhs))), "blk") &&
      (xav_list_len(al_nth(int64_t{1}, rhs)) >= int64_t{2})) {
      const auto hb = xav_air_id(al_nth(int64_t{1}, al_nth(int64_t{1}, rhs)));
      const auto act1 = al_put(act, hb, true);
      return xav_t2_air_ccnt_step_body(
        al_tail(forms),
        cc,
        act1,
        al_cons(al_list(hb, cc, al_del(act1, hb)), cedges)
      );
    } else if (al_equal(op, "call") ||
      al_equal(op, "call.dir") ||
      al_equal(op, "l.call.dir") ||
      al_equal(op, "call.clo") ||
      al_equal(op, "call.ind") ||
      al_equal(op, "call.rt")) {
      const auto ce1 = al_if((al_len(act) > int64_t{0}), [&]() { return xav_t2_push_catch_edges(al_map_keys(act), cc, act, cedges); }, [&]() { return cedges; });
      const auto cname = [&]() -> AlVal {
        if ((al_equal(op, "call") || al_equal(op, "call.dir") || al_equal(op, "l.call.dir")) &&
          (n >= int64_t{2})) {
          return xav_t2_air_call_name(al_nth(int64_t{1}, rhs));
        } else {
          return nullptr;
        }
      }();
      const auto cc1 = [&]() -> AlVal {
        if (al_is_str(cname) && (al_len(cname) > int64_t{0})) {
          const auto k = al_if(al_has(cc, cname), [&]() { return al_get(cc, cname); }, [&]() { return int64_t{0}; });
          return al_put(cc, cname, al_if(al_truthy(fixnump(k)), [&]() { return al_fx_add(k, int64_t{1}); }, [&]() { return "?"; }));
        } else {
          return cc;
        }
      }();
      return xav_t2_air_ccnt_step_body(al_tail(forms), cc1, act, ce1);
    } else {
      return xav_t2_air_ccnt_step_body(al_tail(forms), cc, act, cedges);
    }
  }
}

/// Propagate `(out-cc, out-act)` into AIR successor block names `succs`, meeting `ccnt` and enqueueing changed blocks.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_t2_air_ccnt_meet_succs(auto succs, auto out_cc, auto out_act, auto in_m, auto act_m, auto wl) {
  if (!al_is_pair(succs)) {
    return std::make_tuple(in_m, act_m, wl);
  } else {
    const auto s = al_head(succs);
    const auto old_a = al_map_get_or(act_m, s, AlMap{});
    const auto new_a = al_if((al_len(out_act) == int64_t{0}), [&]() { return old_a; }, [&]() { return xav_t2_set_union(al_map_keys(out_act), out_act, old_a); });
    const auto a_chg = (!(al_len(new_a) == al_len(old_a)));
    const auto act_m1 = al_if(al_truthy(a_chg), [&]() { return al_put(act_m, s, new_a); }, [&]() { return act_m; });
    if (!(al_has(in_m, s))) {
      return xav_t2_air_ccnt_meet_succs(
        al_tail(succs),
        out_cc,
        out_act,
        al_put(in_m, s, out_cc),
        act_m1,
        al_cons(s, wl)
      );
    } else {
      const auto old = al_get(in_m, s);
      const auto m = xav_t2_air_ccnt_meet(al_map_keys(old), old, out_cc, AlMap{});
      const auto chg = al_or(
        a_chg,
        [&]() -> AlVal {
          return ((!(al_len(m) == al_len(old))) || (!(xav_t2_tmap_eq_p(al_map_keys(m), m, old))));
        }
      );
      return xav_t2_air_ccnt_meet_succs(
        al_tail(succs),
        out_cc,
        out_act,
        al_if(al_truthy(chg), [&]() { return al_put(in_m, s, m); }, [&]() { return in_m; }),
        act_m1,
        al_if(al_truthy(chg), [&]() { return al_cons(s, wl); }, [&]() { return wl; })
      );
    }
  }
}

/// Propagate collected AIR catch-unwind edges `((hb cc outer-act) ...)` into handler entry maps.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_t2_air_ccnt_meet_cedges(auto cedges, auto in_m, auto act_m, auto wl) {
  if (!al_is_pair(cedges)) {
    return std::make_tuple(in_m, act_m, wl);
  } else {
    const auto e = al_head(cedges);
    const auto [in1, am1, wl1] = xav_t2_air_ccnt_meet_succs(
      al_list(al_nth(int64_t{0}, e)),
      al_nth(int64_t{1}, e),
      al_nth(int64_t{2}, e),
      in_m,
      act_m,
      wl
    );
    return xav_t2_air_ccnt_meet_cedges(al_tail(cedges), in1, am1, wl1);
  }
}

/// CFG worklist computing path-sensitive per-block entry call-ordinal maps (`bnm -> ccnt`), failing closed on timeout.
// local
[[nodiscard]] AlVal xav_t2_air_ccnt_wl(auto bmap, auto in_m, auto act_m, auto wl, int64_t steps) {
  if (!al_is_pair(wl)) {
    return in_m;
  } else if (steps <= int64_t{0}) {
    return AlMap{};
  } else {
    const auto b = al_head(wl);
    const auto body = al_map_get_or(bmap, b, nullptr);
    const auto cc0 = al_map_get_or(in_m, b, AlMap{});
    const auto act0 = al_map_get_or(act_m, b, AlMap{});
    if (!al_is_pair(body)) {
      return xav_t2_air_ccnt_wl(bmap, in_m, act_m, al_tail(wl), al_fx_sub(steps, int64_t{1}));
    } else {
      const auto [out_cc, out_act, cedges] = xav_t2_air_ccnt_step_body(body, cc0, act0, nullptr);
      const auto succs = xav_t2_air_term_succs(al_head(al_reverse(body)));
      const auto [in1, am1, wl1] = xav_t2_air_ccnt_meet_succs(succs, out_cc, out_act, in_m, act_m, al_tail(wl));
      const auto [in2, am2, wl2] = xav_t2_air_ccnt_meet_cedges(cedges, in1, am1, wl1);
      return xav_t2_air_ccnt_wl(bmap, in2, am2, wl2, al_fx_sub(steps, int64_t{1}));
    }
  }
}

/// Compute path-sensitive per-block entry call-ordinal map (`bnm -> ccnt`) over AIR-L blocks `blks`.
// local
[[nodiscard]] AlVal xav_t2_air_ccnt_fix(auto blks) {
  const auto [entry, bmap] = xav_t2_air_bmap(blks, AlMap{}, nullptr);
  if (al_is_null(entry)) {
    return AlMap{};
  } else {
    return xav_t2_air_ccnt_wl(
      bmap,
      al_put(AlMap{}, entry, AlMap{}),
      AlMap{},
      al_list(entry),
      al_fx_mul(int64_t{32}, al_fx_add(int64_t{2}, xav_list_len(blks)))
    );
  }
}

/// Fixed-point iteration of AIR-L expected-token discovery across block bodies and `(jump ...)` block params.
// local
[[nodiscard]] AlVal xav_t2_air_tok_fix(auto blks, auto entry, auto bmap, auto bparams, auto jmap, auto hdirty, auto in_ccnt, auto in_us, auto acc, auto f64v, int64_t steps) {
  const auto in_pc = xav_t2_air_pc_fix(
    entry,
    bmap,
    bparams,
    acc,
    xav_t2_air_blk_writes_p,
    xav_t2_air_term_succs
  );
  const auto r = xav_t2_air_tok_blks(blks, hdirty, in_ccnt, in_pc, in_us, acc, f64v);
  const auto acc1 = al_nth(int64_t{0}, r);
  const auto f64v1 = al_nth(int64_t{1}, r);
  const auto acc2 = xav_t2_air_prop_bparams(al_map_keys(bparams), bparams, jmap, acc1);
  if ((steps <= int64_t{1}) ||
    ((al_len(acc2) == al_len(acc)) && (al_len(f64v1) == al_len(f64v)))) {
    return acc2;
  } else {
    return xav_t2_air_tok_fix(
      blks,
      entry,
      bmap,
      bparams,
      jmap,
      hdirty,
      in_ccnt,
      in_us,
      acc2,
      f64v1,
      al_fx_sub(steps, int64_t{1})
    );
  }
}

/// Build expected value-token map (`AIR-VID -> expected-token`) across all parameters and AIR-L blocks `blks`.
// local
[[nodiscard]] AlVal xav_t2_build_air_tokens(auto params, auto blks) {
  const auto [bparams, jmap] = xav_t2_air_collect_jumps(blks, AlMap{}, AlMap{});
  const auto [entry, bmap] = xav_t2_air_bmap(blks, AlMap{}, nullptr);
  const auto hdirty = xav_t2_air_dirty_fix(blks, AlMap{}, al_fx_add(int64_t{2}, xav_list_len(blks)));
  const auto in_ccnt = xav_t2_air_ccnt_fix(blks);
  const auto in_us = xav_t2_air_us_fix(entry, bmap, xav_t2_air_term_succs);
  const auto f64v0 = xav_t2_air_f64_params(params, AlMap{});
  return xav_t2_air_tok_fix(
    blks,
    entry,
    bmap,
    bparams,
    jmap,
    hdirty,
    in_ccnt,
    in_us,
    xav_t2_air_tok_params(params, AlMap{}),
    f64v0,
    int64_t{6}
  );
}

/// Seed expected token map with `"param:<pnm>"` for every function parameter.
// local
[[nodiscard]] AlVal xav_t2_air_tok_params(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return acc;
  } else {
    const auto p = al_head(ps);
    const auto pnm = al_if(al_is_pair(p), [&]() { return xav_air_id(al_head(p)); }, [&]() { return ""; });
    return xav_t2_air_tok_params(
      al_tail(ps),
      al_if((al_len(pnm) > int64_t{0}), [&]() { return al_put(acc, pnm, al_cat("param:", pnm)); }, [&]() { return acc; })
    );
  }
}

/// True when AIR-L operation `op` / `rhs` may write mutable heap memory (invalidating subsequent `l.load` tokens).
// local
[[nodiscard]] bool xav_t2_air_heap_write_p(std::string op, auto rhs) {
  if (al_truthy(xav_str_starts_with_p(op, "l.store")) ||
    al_truthy(xav_str_starts_with_p(op, "l.atomic")) ||
    al_equal(op, "call") ||
    al_equal(op, "call.dir") ||
    al_equal(op, "l.call.dir") ||
    al_equal(op, "call.clo") ||
    al_equal(op, "call.ind")) {
    return true;
  } else if (al_equal(op, "call.rt") && al_is_pair(rhs) && (xav_list_len(rhs) >= int64_t{2})) {
    const auto cn = xav_t2_air_call_name(al_nth(int64_t{1}, rhs));
    return (!(al_equal(cn, "rt_f64_unbox") || al_equal(cn, "rt_w1d_vec_writable")));
  } else {
    return false;
  }
}

/// Walk AIR-L blocks `blks` recording expected tokens for constants, copies, refinements, FP ops, conversions & calls
/// using each block's CFG-computed entry call-ordinal map (`in-ccnt`), clean phi-epoch (`in-pc`), and single-site (`in-us`).
// local
[[nodiscard]] AlVal xav_t2_air_tok_blks(auto blks, auto hdirty, auto in_ccnt, auto in_pc, auto in_us, auto acc, auto f64v) {
  if (!al_is_pair(blks)) {
    return al_list(acc, f64v);
  } else {
    const auto blk = al_head(blks);
    if (!(al_is_pair(blk) &&
      al_equal(xav_air_id(al_head(blk)), "block") &&
      (xav_list_len(blk) >= int64_t{4}))) {
      return xav_t2_air_tok_blks(al_tail(blks), hdirty, in_ccnt, in_pc, in_us, acc, f64v);
    } else {
      const auto bnm = xav_air_id(al_nth(int64_t{1}, blk));
      const auto f64v0 = xav_t2_air_f64_params(al_nth(int64_t{2}, blk), f64v);
      const auto body = xav_t2_air_blk_body(blk);
      const auto cc0 = al_map_get_or(in_ccnt, bnm, nullptr);
      const auto pc0 = al_map_get_or(in_pc, bnm, AlMap{});
      const auto us0 = al_map_get_or(in_us, bnm, AlMap{});
      const auto r = xav_t2_air_tok_body(
        body,
        bnm,
        int64_t{0},
        acc,
        cc0,
        f64v0,
        (!(al_has(hdirty, bnm))),
        pc0,
        us0
      );
      return xav_t2_air_tok_blks(
        al_tail(blks),
        hdirty,
        in_ccnt,
        in_pc,
        in_us,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{2}, r)
      );
    }
  }
}

/// Extract callee name string from AIR-L direct call operand `(sym NAME)` or bare symbol/string, or nil.
// local
[[nodiscard]] AlVal xav_t2_air_call_name(auto op) {
  if (al_is_pair(op) &&
    (xav_list_len(op) >= int64_t{2}) &&
    al_equal(xav_air_id(al_head(op)), "sym")) {
    return xav_air_id(al_nth(int64_t{1}, op));
  } else if (!al_is_pair(op)) {
    return xav_air_id(op);
  } else {
    return nullptr;
  }
}

/// True when `l.load` form `rhs` is an immutable boxed-f64 payload load `(l.load (type f64) X (i 3))` with `X` in `f64v`.
// local
[[nodiscard]] bool xav_t2_air_f64_unbox_load_p(auto rhs, auto f64v) {
  return ((xav_list_len(rhs) >= int64_t{4}) &&
    al_is_pair(al_nth(int64_t{3}, rhs)) &&
    al_equal(xav_air_id(al_head(al_nth(int64_t{3}, rhs))), "i") &&
    al_equal(al_nth(int64_t{1}, al_nth(int64_t{3}, rhs)), int64_t{3}) &&
    al_is_pair(al_nth(int64_t{1}, rhs)) &&
    (xav_list_len(al_nth(int64_t{1}, rhs)) >= int64_t{2}) &&
    al_equal(xav_air_id(al_head(al_nth(int64_t{1}, rhs))), "type") &&
    al_equal(xav_air_id(al_nth(int64_t{1}, al_nth(int64_t{1}, rhs))), "f64") &&
    (!(al_is_pair(al_nth(int64_t{2}, rhs)))) &&
    al_has(f64v, xav_air_id(al_nth(int64_t{2}, rhs))));
}

/// Record expected tokens for one AIR-L block body `forms`, tracking path-sensitive per-callee call ordinals in `ccnt`
/// (or `nil` if unreachable), boxed-f64 value IDs in `f64v`, `hclean`, per-phi clean epoch `pc`, and single-site map `us`.
// local
[[nodiscard]] AlVal xav_t2_air_tok_body(auto forms, std::string bnm, int64_t si, auto acc, auto ccnt, auto f64v, bool hclean, auto pc, auto us) {
  if (!al_is_pair(forms)) {
    return al_list(acc, ccnt, f64v, hclean);
  } else {
    const auto f = al_head(forms);
    const auto is_eq = (al_is_pair(f) &&
      al_equal(xav_air_id(al_head(f)), "=") &&
      (xav_list_len(f) >= int64_t{3}) &&
      al_is_pair(al_nth(int64_t{1}, f)) &&
      (!(al_is_pair(al_head(al_nth(int64_t{1}, f))))));
    if (!al_truthy(is_eq)) {
      const auto fop = al_if(al_is_pair(f), [&]() { return xav_air_id(al_head(f)); }, [&]() { return ""; });
      const auto hw = (al_is_str(fop) && xav_t2_air_heap_write_p(fop, f));
      const auto hc1 = al_if(al_truthy(hw), [&]() { return nullptr; }, [&]() { return hclean; });
      const auto pc1 = al_if(al_truthy(hw), [&]() { return AlMap{}; }, [&]() { return pc; });
      const auto cn0 = [&]() -> AlVal {
        if ((al_equal(fop, "call") || al_equal(fop, "call.dir") || al_equal(fop, "l.call.dir")) &&
          (xav_list_len(f) >= int64_t{2})) {
          return xav_t2_air_call_name(al_nth(int64_t{1}, f));
        } else {
          return nullptr;
        }
      }();
      const auto cc1 = [&]() -> AlVal {
        if ((!al_is_null(ccnt)) && al_is_str(cn0) && (al_len(cn0) > int64_t{0})) {
          const auto k = al_if(al_has(ccnt, cn0), [&]() { return al_get(ccnt, cn0); }, [&]() { return int64_t{0}; });
          return al_put(ccnt, cn0, al_if(al_truthy(fixnump(k)), [&]() { return al_fx_add(k, int64_t{1}); }, [&]() { return "?"; }));
        } else {
          return ccnt;
        }
      }();
      const auto us1 = [&]() -> AlVal {
        if (al_is_str(cn0) && (al_len(cn0) > int64_t{0})) {
          const auto sid = al_cat(bnm, ":", al_str(si));
          const auto pv = al_map_get_or(us, cn0, nullptr);
          return al_put(us, cn0, [&]() -> AlVal {
            if (al_is_null(pv)) {
              return sid;
            } else if (al_equal(pv, sid)) {
              return sid;
            } else {
              return "!";
            }
          }());
        } else {
          return us;
        }
      }();
      return xav_t2_air_tok_body(
        al_tail(forms),
        bnm,
        al_fx_add(si, int64_t{1}),
        acc,
        cc1,
        f64v,
        al_truthy(hc1),
        pc1,
        us1
      );
    } else {
      const auto vid = xav_air_id(al_head(al_nth(int64_t{1}, f)));
      const auto rhs = al_nth(int64_t{2}, f);
      const auto op = al_if(al_is_pair(rhs), [&]() { return xav_air_id(al_head(rhs)); }, [&]() { return ""; });
      const auto n = al_if(al_is_pair(rhs), [&]() { return xav_list_len(rhs); }, [&]() { return int64_t{0}; });
      const auto hw = (al_is_str(op) && xav_t2_air_heap_write_p(op, rhs));
      const auto hc1 = al_if(al_truthy(hw), [&]() { return nullptr; }, [&]() { return hclean; });
      const auto pc1 = al_if(al_truthy(hw), [&]() { return AlMap{}; }, [&]() { return pc; });
      const auto is_f64b = (al_equal(op, "h.f64.box") ||
        xav_t2_has_f64_kind_p(al_tail(al_tail(f))) ||
        ((al_equal(op, "l.copy") || al_equal(op, "h.refine")) &&
          (n >= int64_t{2}) &&
          (!(al_is_pair(al_nth(int64_t{1}, rhs)))) &&
          al_has(f64v, xav_air_id(al_nth(int64_t{1}, rhs)))));
      const auto f64v1 = al_if(al_truthy(is_f64b), [&]() { return al_put(f64v, vid, true); }, [&]() { return f64v; });
      if ((al_equal(op, "call") || al_equal(op, "call.dir") || al_equal(op, "l.call.dir")) &&
        (n >= int64_t{2})) {
        const auto cname = xav_t2_air_call_name(al_nth(int64_t{1}, rhs));
        const auto sid = al_cat(bnm, ":", al_str(si));
        const auto pv = al_if((al_is_str(cname) && (al_len(cname) > int64_t{0})), [&]() { return al_map_get_or(us, cname, nullptr); }, [&]() { return nullptr; });
        const auto nu = [&]() -> AlVal {
          if (al_is_null(pv)) {
            return sid;
          } else if (al_equal(pv, sid)) {
            return sid;
          } else {
            return "!";
          }
        }();
        const auto us1 = al_if((al_is_str(cname) && (al_len(cname) > int64_t{0})), [&]() { return al_put(us, cname, nu); }, [&]() { return us; });
        if (al_is_str(cname) && (al_len(cname) > int64_t{0}) && (!al_is_null(ccnt))) {
          const auto k = al_if(al_has(ccnt, cname), [&]() { return al_get(ccnt, cname); }, [&]() { return int64_t{0}; });
          if (al_truthy(fixnump(k))) {
            const auto tok = al_cat("call:", cname, "#", al_str(k));
            return xav_t2_air_tok_body(
              al_tail(forms),
              bnm,
              al_fx_add(si, int64_t{1}),
              al_put(acc, vid, tok),
              al_put(ccnt, cname, al_fx_add(k, int64_t{1})),
              f64v1,
              false,
              AlMap{},
              us1
            );
          } else {
            const auto acc1 = al_if(al_equal(nu, sid), [&]() { return al_put(acc, vid, al_cat("call:", cname, "#0")); }, [&]() { return acc; });
            return xav_t2_air_tok_body(
              al_tail(forms),
              bnm,
              al_fx_add(si, int64_t{1}),
              acc1,
              al_put(ccnt, cname, "?"),
              f64v1,
              false,
              AlMap{},
              us1
            );
          }
        } else {
          return xav_t2_air_tok_body(
            al_tail(forms),
            bnm,
            al_fx_add(si, int64_t{1}),
            acc,
            ccnt,
            f64v1,
            false,
            AlMap{},
            us1
          );
        }
      } else {
        const auto tok = [&]() -> AlVal {
          if (al_equal(op, "l.bitcast") && (n >= int64_t{3})) {
            return xav_t2_air_op_tok(al_nth(int64_t{2}, rhs), acc);
          } else if ((al_equal(op, "l.const.i64") || al_equal(op, "l.const") || al_equal(op, "l.const.f64")) &&
            (n >= int64_t{2}) &&
            al_is_pair(al_nth(int64_t{1}, rhs)) &&
            al_equal(xav_air_id(al_head(al_nth(int64_t{1}, rhs))), "i") &&
            al_is_int(al_nth(int64_t{1}, al_nth(int64_t{1}, rhs)))) {
            return al_cat("imm:", al_str(al_nth(int64_t{1}, al_nth(int64_t{1}, rhs))));
          } else if (al_equal(op, "h.const") &&
            (n >= int64_t{2}) &&
            al_is_pair(al_nth(int64_t{1}, rhs)) &&
            al_equal(xav_air_id(al_head(al_nth(int64_t{1}, rhs))), "i") &&
            al_truthy(fixnump(al_nth(int64_t{1}, al_nth(int64_t{1}, rhs))))) {
            return al_cat("imm:", al_str(al_shl(al_nth(int64_t{1}, al_nth(int64_t{1}, rhs)), int64_t{3})));
          } else if ((al_equal(op, "l.copy") ||
              al_equal(op, "h.refine") ||
              al_equal(op, "l.bits.f64") ||
              al_equal(op, "l.f64.bits")) &&
            (n >= int64_t{2})) {
            return xav_t2_air_op_tok(al_nth(int64_t{1}, rhs), acc);
          } else if ((al_equal(op, "l.fadd") ||
              al_equal(op, "l.fsub") ||
              al_equal(op, "l.fmul") ||
              al_equal(op, "l.fdiv") ||
              al_equal(op, "l.fmin") ||
              al_equal(op, "l.fmax")) &&
            (n >= int64_t{3})) {
            const auto ta = xav_t2_air_op_tok(al_nth(int64_t{1}, rhs), acc);
            const auto tb = xav_t2_air_op_tok(al_nth(int64_t{2}, rhs), acc);
            if (al_is_str(ta) && al_is_str(tb)) {
              return xav_t2_bin_tok(al_sub(op, int64_t{2}, al_len(op)), ta, tb);
            } else {
              return nullptr;
            }
          } else if (al_equal(op, "l.fneg") && (n >= int64_t{2})) {
            const auto ta = xav_t2_air_op_tok(al_nth(int64_t{1}, rhs), acc);
            if (al_is_str(ta)) {
              return al_cat("(fneg ", ta, ")");
            } else {
              return nullptr;
            }
          } else if ((al_equal(op, "l.fsqrt") ||
              al_equal(op, "l.ffloor") ||
              al_equal(op, "l.fceil") ||
              al_equal(op, "l.ftrunc")) &&
            (n >= int64_t{2})) {
            const auto ta = xav_t2_air_op_tok(al_nth(int64_t{1}, rhs), acc);
            const auto tag = [&]() -> AlVal {
              if (al_equal(op, "l.fsqrt")) {
                return "(fsqrt ";
              } else if (al_equal(op, "l.ffloor")) {
                return "(ffloor ";
              } else if (al_equal(op, "l.fceil")) {
                return "(fceil ";
              } else {
                return "(ftrunc ";
              }
            }();
            if (al_is_str(ta)) {
              return al_cat(tag, ta, ")");
            } else {
              return nullptr;
            }
          } else if ((al_equal(op, "l.cvt.f64.i64") || al_equal(op, "l.i64.to.f64")) && (n >= int64_t{2})) {
            const auto ta = xav_t2_air_op_tok(al_nth(int64_t{1}, rhs), acc);
            if (al_is_str(ta)) {
              return al_cat("(i2f ", ta, ")");
            } else {
              return nullptr;
            }
          } else if (al_equal(op, "l.clo.self")) {
            return "clo:self";
          } else if (al_equal(op, "h.f64.unbox") && (n >= int64_t{2})) {
            const auto ta = xav_t2_air_op_tok(al_nth(int64_t{1}, rhs), acc);
            if (al_is_str(ta)) {
              return al_cat("(load ", ta, " 3)");
            } else {
              return nullptr;
            }
          } else if (al_equal(op, "call.rt") &&
            (n >= int64_t{3}) &&
            al_equal(xav_t2_air_call_name(al_nth(int64_t{1}, rhs)), "rt_f64_unbox")) {
            const auto ta = xav_t2_air_op_tok(al_nth(int64_t{2}, rhs), acc);
            if (al_is_str(ta)) {
              return al_cat("(load ", ta, " 3)");
            } else {
              return nullptr;
            }
          } else if (al_equal(op, "l.load") &&
            (n >= int64_t{4}) &&
            al_is_pair(al_nth(int64_t{3}, rhs)) &&
            al_equal(xav_air_id(al_head(al_nth(int64_t{3}, rhs))), "i") &&
            al_truthy(fixnump(al_nth(int64_t{1}, al_nth(int64_t{3}, rhs))))) {
            const auto ta = xav_t2_air_op_tok(al_nth(int64_t{2}, rhs), acc);
            if (al_is_str(ta) && (hclean || xav_t2_air_f64_unbox_load_p(rhs, f64v1) || al_has(pc, ta))) {
              return al_cat("(load ", ta, " ", al_str(al_nth(int64_t{1}, al_nth(int64_t{3}, rhs))), ")");
            } else {
              return nullptr;
            }
          } else if ((al_equal(op, "l.cvt.f64.f32") || al_equal(op, "l.f32.to.f64")) && (n >= int64_t{2})) {
            const auto ta = xav_t2_air_op_tok(al_nth(int64_t{1}, rhs), acc);
            if (al_is_str(ta)) {
              return al_cat("(f32tof64 ", ta, ")");
            } else {
              return nullptr;
            }
          } else {
            return nullptr;
          }
        }();
        return xav_t2_air_tok_body(
          al_tail(forms),
          bnm,
          al_fx_add(si, int64_t{1}),
          al_if(al_is_str(tok), [&]() { return al_put(acc, vid, tok); }, [&]() { return acc; }),
          ccnt,
          f64v1,
          al_truthy(hc1),
          pc1,
          us
        );
      }
    }
  }
}

/// Parse `(rodata (LBL BITS) ...)` rows into a `lbl -> str(bits)` map.
// local
[[nodiscard]] AlVal xav_t2_parse_rodata_rows(auto rows, auto acc) {
  if (!al_is_pair(rows)) {
    return acc;
  } else {
    const auto r = al_head(rows);
    return xav_t2_parse_rodata_rows(
      al_tail(rows),
      [&]() -> AlVal {
        if (al_is_pair(r) &&
          (xav_list_len(r) == int64_t{2}) &&
          al_is_str(al_nth(int64_t{0}, r)) &&
          al_is_int(al_nth(int64_t{1}, r))) {
          return al_put(acc, al_nth(int64_t{0}, r), al_str(al_nth(int64_t{1}, r)));
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Extract optional `lbl -> str(bits)` rodata constant pool map from `(ev 1 ... (rodata ...) ...)`.
// local
[[nodiscard]] AlVal xav_t2_rodata_map(auto ev) {
  const auto ro = xav_t2_find_ev_sec(ev, "rodata");
  if (al_is_pair(ro)) {
    return xav_t2_parse_rodata_rows(al_tail(ro), AlMap{});
  } else {
    return AlMap{};
  }
}

/// True when observed MIR token `tok` exactly equals expected AIR-L token `exp-tok` (fail-closed, no wildcards).
// local
[[nodiscard]] bool xav_t2_tok_match_p(auto tok, std::string exp_tok) {
  return (al_is_str(tok) && al_equal(tok, exp_tok));
}

/// Invalidate every register in `[0, nreg)` whose bit is set in `mask` to fresh token `tok` under prefix `pfx`.
// local
[[nodiscard]] AlVal xav_t2_inval_mask(int64_t mask, int64_t r, int64_t nreg, std::string pfx, std::string tok, auto tmap) {
  if ((mask == int64_t{0}) || (r >= nreg)) {
    return tmap;
  } else if (!((mask & int64_t{1}) == int64_t{0})) {
    return xav_t2_inval_mask(
      al_shr(mask, int64_t{1}),
      al_fx_add(r, int64_t{1}),
      nreg,
      pfx,
      tok,
      al_put(tmap, al_cat(pfx, al_str(r)), tok)
    );
  } else {
    return xav_t2_inval_mask(
      al_shr(mask, int64_t{1}),
      al_fx_add(r, int64_t{1}),
      nreg,
      pfx,
      tok,
      tmap
    );
  }
}

/// True when x86-64 MIR opcode `op` writes neither GPRs nor XMMs (stores, branches, compares, fences, nops).
// local
[[nodiscard]] bool xav_t2_x64_nowrite_op_p(auto op) {
  return (al_truthy(fixnump(op)) &&
    al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{0}:
          case int64_t{3}:
          case int64_t{5}:
          case int64_t{6}:
          case int64_t{7}:
          case int64_t{8}:
          case int64_t{9}:
          case int64_t{10}:
          case int64_t{13}:
          case int64_t{17}:
          case int64_t{18}:
          case int64_t{20}:
          case int64_t{21}:
          case int64_t{22}:
          case int64_t{28}:
          case int64_t{39}:
          case int64_t{41}:
          case int64_t{43}:
          case int64_t{45}:
          case int64_t{46}:
          case int64_t{47}:
          case int64_t{48}:
          case int64_t{49}:
          case int64_t{50}:
          case int64_t{51}:
          case int64_t{59}:
          case int64_t{60}:
          case int64_t{71}:
          case int64_t{75}:
          case int64_t{91}:
          case int64_t{96}:
          case int64_t{98}:
          case int64_t{105}:
          case int64_t{107}:
          case int64_t{115}:
          case int64_t{122}:
          case int64_t{128}:
          case int64_t{136}:
          case int64_t{142}:
          case int64_t{144}:
          case int64_t{150}:
          case int64_t{151}:
          case int64_t{178}:
          case int64_t{186}:
          case int64_t{188}:
          case int64_t{190}:
          case int64_t{191}:
          case int64_t{211}:
          case int64_t{248}:
          case int64_t{267}:
          {
            return true;
          }
          default: break;
        }
      }
      return nullptr;
    }()));
}

/// Fallback x86-64 token invalidation using exact `xav-amir-rw-masks` (fails closed on unknown opcodes by invalidating
/// both `g:dst` and `f:dst`).
// local
[[nodiscard]] AlVal xav_t2_step_tok_x64_default(auto ins, int64_t idx, auto tmap) {
  const auto [_rm, wm, _xr, xw] = xav_amir_rw_masks(ins);
  const auto tok = al_cat("inst:", al_str(idx));
  if ((!(wm == int64_t{0})) || (!(xw == int64_t{0}))) {
    return xav_t2_inval_mask(
      xw,
      int64_t{0},
      int64_t{16},
      "f:",
      tok,
      xav_t2_inval_mask(wm, int64_t{0}, int64_t{16}, "g:", tok, tmap)
    );
  } else if ((!xav_t2_x64_nowrite_op_p(al_head(ins))) &&
    (xav_list_len(ins) >= int64_t{2}) &&
    al_truthy(fixnump(al_nth(int64_t{1}, ins)))) {
    const auto d = al_str(al_nth(int64_t{1}, ins));
    return al_put(al_put(tmap, al_cat("g:", d), tok), al_cat("f:", d), tok);
  } else {
    return tmap;
  }
}

/// Resolve x86-64 base register `base` (`5`=rbp, `4`=rsp via `"sp"`, or `g:base` `"fp:D"`) to its fp-relative offset,
/// or `nil` when unknown.
// local
[[nodiscard]] AlVal xav_t2_x64_base_fp_off(int64_t base, auto tmap) {
  if (base == int64_t{5}) {
    return int64_t{0};
  } else if (base == int64_t{4}) {
    if (al_has(tmap, "sp")) {
      return xav_t2_parse_fp_off(al_get(tmap, "sp"));
    } else {
      return nullptr;
    }
  } else {
    const auto bk = al_cat("g:", al_str(base));
    if (al_has(tmap, bk)) {
      return xav_t2_parse_fp_off(al_get(tmap, bk));
    } else {
      return nullptr;
    }
  }
}

/// True when `tok` provably names a heap/rodata object disjoint from the current stack frame (`param:*`, `call:*`,
/// `rtcall:*`, `(load ...)`, `rodata:*`, or `clo:self`).
// local
[[nodiscard]] bool xav_t2_heap_base_tok_p(auto tok) {
  return (al_is_str(tok) &&
    (al_truthy(xav_str_starts_with_p(tok, "param:")) ||
      al_truthy(xav_str_starts_with_p(tok, "call:")) ||
      al_truthy(xav_str_starts_with_p(tok, "rtcall:")) ||
      al_truthy(xav_str_starts_with_p(tok, "(load ")) ||
      al_truthy(xav_str_starts_with_p(tok, "(phi ")) ||
      al_truthy(xav_str_starts_with_p(tok, "rodata:")) ||
      al_equal(tok, "clo:self")));
}

/// True when `tok` is a fresh in-function runtime `rtcall:rt_alloc*#k` box-initialization base token.
// local
[[nodiscard]] bool xav_t2_fresh_alloc_tok_p(auto tok) {
  return (al_is_str(tok) && al_truthy(xav_str_starts_with_p(tok, "rtcall:rt_alloc")));
}

/// Parse `"tc:off:DISP"` token into integer `DISP`, or return `nil`.
// local
[[nodiscard]] AlVal xav_t2_parse_tc_off(auto tok) {
  if (al_is_str(tok) &&
    (al_len(tok) > int64_t{7}) &&
    al_string_eq_at(tok, int64_t{0}, "tc:off:")) {
    return al_int(al_sub(tok, int64_t{7}, al_len(tok)));
  } else {
    return nullptr;
  }
}

/// Parse `"imm:N"` token into bounded fixnum `N` (`|N| <= 1<<30`) for pointer arithmetic, or return `nil`.
// local
[[nodiscard]] AlVal xav_t2_parse_imm_fx(auto tok) {
  if (al_is_str(tok) && (al_len(tok) > int64_t{4}) && al_string_eq_at(tok, int64_t{0}, "imm:")) {
    const auto v = al_int(al_sub(tok, int64_t{4}, al_len(tok)));
    if (al_truthy(fixnump(v)) && (v >= int64_t{-1073741824}) && (v <= int64_t{1073741824})) {
      return v;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Advance a TC catch-stack (`"tc:catch"`) or TC offset (`"tc:off:D"`) token by `delta`, promoting offsets `>= 8704`
/// into `"tc:catch"`, or return `nil`.
// local
[[nodiscard]] AlVal xav_t2_tc_add(auto tok, int64_t delta) {
  if (al_equal(tok, "tc:catch") && (delta >= int64_t{0})) {
    return "tc:catch";
  } else {
    const auto d = xav_t2_parse_tc_off(tok);
    if (!al_truthy(fixnump(d))) {
      return nullptr;
    } else {
      const auto no = al_fx_add(d, delta);
      if (no >= int64_t{8704}) {
        return "tc:catch";
      } else if (no >= int64_t{0}) {
        return al_cat("tc:off:", al_str(no));
      } else {
        return nullptr;
      }
    }
  }
}

/// Step x86-64 `add`/`sub reg, imm` (`11`/`12`): track `rsp` fp-offset, carry `fp:D±imm` on frame-derived GPRs,
/// advance `tc:off:D`/`tc:catch`, and drop frame spills on `rbp` writes.
// local
[[nodiscard]] AlVal xav_t2_x64_step_addsub(int64_t op, int64_t dst, int64_t imm, int64_t idx, auto tmap) {
  const auto delta = al_if((op == int64_t{12}), [&]() { return al_fx_sub(int64_t{0}, imm); }, [&]() { return imm; });
  if (dst == int64_t{4}) {
    const auto so = al_if(al_has(tmap, "sp"), [&]() { return xav_t2_parse_fp_off(al_get(tmap, "sp")); }, [&]() { return nullptr; });
    if (al_truthy(fixnump(so))) {
      return al_put(tmap, "sp", al_cat("fp:", al_str(al_fx_add(so, delta))));
    } else {
      return tmap;
    }
  } else if (dst == int64_t{5}) {
    return xav_t2_drop_all_mem(
      al_map_keys(tmap),
      al_del(al_put(tmap, "g:5", al_cat("inst:", al_str(idx))), "sp")
    );
  } else {
    const auto dk = al_cat("g:", al_str(dst));
    const auto cur = al_map_get_or(tmap, dk, nullptr);
    const auto boff = xav_t2_parse_fp_off(cur);
    const auto tc1 = xav_t2_tc_add(cur, delta);
    if (al_truthy(fixnump(boff))) {
      return al_put(tmap, dk, al_cat("fp:", al_str(al_fx_add(boff, delta))));
    } else if (al_is_str(tc1)) {
      return al_put(tmap, dk, tc1);
    } else {
      return al_put(tmap, dk, al_cat("inst:", al_str(idx)));
    }
  }
}

/// Step x86-64 memory store `ins` classified by `xav-amir-mem-info`: preserve `m:*` ONLY on proven frame offsets
/// (invalidating overlaps & recording 8-byte `mov`/`movsd`), proven TC catch-stack slots (`"tc:catch"`), or provably
/// heap bases (`xav-t2-heap-base-tok-p`, clearing `"hclean"`); any unknown/SIB/non-heap base drops ALL `m:*` & `hclean`.
// local
[[nodiscard]] AlVal xav_t2_step_store_x64(auto ins, int64_t idx, int64_t mkind, int64_t base, int64_t disp, int64_t width, auto tmap) {
  const auto op = al_head(ins);
  const auto boff = al_if((mkind == int64_t{7}), [&]() { return nullptr; }, [&]() { return xav_t2_x64_base_fp_off(base, tmap); });
  const auto bt = al_if((mkind == int64_t{7}), [&]() { return nullptr; }, [&]() { return al_map_get_or(tmap, al_cat("g:", al_str(base)), nullptr); });
  const auto t1 = [&]() -> AlVal {
    if (al_equal(bt, "tc:catch")) {
      return xav_t2_drop_all_tc(al_map_keys(tmap), tmap);
    } else if (al_truthy(fixnump(boff))) {
      const auto lo = al_fx_add(boff, disp);
      const auto hi = al_fx_add(lo, ((width > int64_t{0}) ? width : int64_t{8}));
      const auto td = xav_t2_drop_mem_overlap(al_map_keys(tmap), lo, hi, tmap);
      if (al_equal(op, int64_t{3}) &&
        (width == int64_t{8}) &&
        (xav_list_len(ins) >= int64_t{4}) &&
        al_truthy(fixnump(al_nth(int64_t{3}, ins)))) {
        const auto sk = al_cat("g:", al_str(al_nth(int64_t{3}, ins)));
        return al_put(td, al_cat("m:", al_str(lo)), al_if(al_has(tmap, sk), [&]() { return al_get(tmap, sk); }, [&]() { return al_cat("inst:", al_str(idx)); }));
      } else if (al_equal(op, int64_t{96}) &&
        (width == int64_t{8}) &&
        (xav_list_len(ins) >= int64_t{4}) &&
        al_truthy(fixnump(al_nth(int64_t{3}, ins)))) {
        const auto sk = al_cat("f:", al_str(al_nth(int64_t{3}, ins)));
        return al_put(td, al_cat("m:", al_str(lo)), al_if(al_has(tmap, sk), [&]() { return al_get(tmap, sk); }, [&]() { return al_cat("inst:", al_str(idx)); }));
      } else if (al_equal(op, int64_t{142}) &&
        (width == int64_t{8}) &&
        (xav_list_len(ins) >= int64_t{4}) &&
        al_truthy(fixnump(al_nth(int64_t{3}, ins))) &&
        (al_nth(int64_t{3}, ins) >= int64_t{-2147483648}) &&
        (al_nth(int64_t{3}, ins) <= int64_t{2147483647})) {
        return al_put(td, al_cat("m:", al_str(lo)), al_cat("imm:", al_str(al_nth(int64_t{3}, ins))));
      } else {
        return td;
      }
    } else if ((!(mkind == int64_t{7})) && ((base == int64_t{4}) || (base == int64_t{5}))) {
      return xav_t2_drop_all_mem(al_map_keys(tmap), tmap);
    } else if ((!(mkind == int64_t{7})) && xav_t2_heap_base_tok_p(bt)) {
      const auto t0 = xav_t2_drop_hclean(tmap);
      const auto ov = ((width <= int64_t{0}) || ((disp < int64_t{11}) && (int64_t{3} < al_fx_add(disp, width))));
      if (al_truthy(ov) && (!xav_t2_fresh_alloc_tok_p(bt))) {
        return al_del(t0, "f64clean");
      } else {
        return t0;
      }
    } else {
      return xav_t2_drop_all_mem(al_map_keys(tmap), al_del(xav_t2_drop_hclean(tmap), "f64clean"));
    }
  }();
  if (mkind == int64_t{4}) {
    return xav_t2_step_tok_x64_default(ins, idx, t1);
  } else {
    return t1;
  }
}

/// Advance value-token map `tmap` across one x86-64 MIR instruction `ins` at `idx` using exact opcode semantics from
/// `xa_irv_mir.aln` / `xa_irv_dataflow.aln`, rodata map `rmap`, proven frame `pro-sp`, and `lbl-to-air`.
// local
[[nodiscard]] AlVal xav_t2_step_tok_x64(auto ins, int64_t idx, auto rmap, [[maybe_unused]] auto pro_sp, auto lbl_to_air, auto tmap) {
  if (!al_is_pair(ins)) {
    return tmap;
  } else {
    const auto op = al_head(ins);
    if (al_equal(op, int64_t{0})) {
      return tmap;
    } else if (al_equal(op, int64_t{9}) || al_equal(op, int64_t{59})) {
      const auto tgt = al_if((al_equal(op, int64_t{9}) && al_is_pair(al_tail(ins)) && al_is_str(al_nth(int64_t{1}, ins))), [&]() { return al_nth(int64_t{1}, ins); }, [&]() { return nullptr; });
      return xav_t2_step_call_tok("x64", tgt, lbl_to_air, idx, tmap);
    } else if ((al_equal(op, int64_t{71}) || al_equal(op, int64_t{150})) &&
      (xav_list_len(ins) >= int64_t{3}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins)))) {
      return xav_t2_drop_tc_overlap(
        al_map_keys(tmap),
        al_nth(int64_t{1}, ins),
        al_fx_add(al_nth(int64_t{1}, ins), int64_t{8}),
        tmap
      );
    } else if (al_equal(ins, sexp(int64_t{1}, int64_t{5}, int64_t{4}))) {
      return al_put(al_put(tmap, "sp", "fp:0"), "g:5", "fp:0");
    } else if (al_equal(op, int64_t{1}) &&
      (xav_list_len(ins) >= int64_t{3}) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{4}) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins)))) {
      const auto boff = xav_t2_x64_base_fp_off(al_nth(int64_t{2}, ins), tmap);
      if (al_truthy(fixnump(boff))) {
        return al_put(tmap, "sp", al_cat("fp:", al_str(boff)));
      } else {
        return al_del(tmap, "sp");
      }
    } else if (al_equal(op, int64_t{1}) &&
      (xav_list_len(ins) >= int64_t{3}) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{5})) {
      return xav_t2_drop_all_mem(
        al_map_keys(tmap),
        al_del(al_put(tmap, "g:5", al_cat("inst:", al_str(idx))), "sp")
      );
    } else if ((al_equal(op, int64_t{12}) || al_equal(op, int64_t{11})) &&
      (xav_list_len(ins) >= int64_t{3}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins)))) {
      return xav_t2_x64_step_addsub(op, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), idx, tmap);
    } else if (al_equal(op, int64_t{18}) || al_equal(op, int64_t{20})) {
      const auto so = al_if(al_has(tmap, "sp"), [&]() { return xav_t2_parse_fp_off(al_get(tmap, "sp")); }, [&]() { return nullptr; });
      if (al_truthy(fixnump(so))) {
        const auto ns = al_fx_sub(so, int64_t{8});
        return al_put(xav_t2_drop_mem_overlap(al_map_keys(tmap), ns, so, tmap), "sp", al_cat("fp:", al_str(ns)));
      } else {
        return xav_t2_drop_all_mem(al_map_keys(tmap), tmap);
      }
    } else if (al_equal(op, int64_t{19}) &&
      (xav_list_len(ins) >= int64_t{2}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins)))) {
      const auto dst = al_nth(int64_t{1}, ins);
      const auto so = al_if(al_has(tmap, "sp"), [&]() { return xav_t2_parse_fp_off(al_get(tmap, "sp")); }, [&]() { return nullptr; });
      const auto t1 = [&]() -> AlVal {
        if (dst == int64_t{5}) {
          return xav_t2_drop_all_mem(al_map_keys(tmap), al_del(tmap, "sp"));
        } else if (al_truthy(fixnump(so))) {
          return al_put(tmap, "sp", al_cat("fp:", al_str(al_fx_add(so, int64_t{8}))));
        } else {
          return tmap;
        }
      }();
      return al_put(t1, al_cat("g:", al_str(dst)), al_cat("inst:", al_str(idx)));
    } else if (al_equal(op, int64_t{54}) ||
      al_equal(op, int64_t{55}) ||
      al_equal(op, int64_t{243}) ||
      al_equal(op, int64_t{244})) {
      return xav_t2_step_tok_x64_default(
        ins,
        idx,
        xav_t2_drop_all_mem(al_map_keys(tmap), al_del(xav_t2_drop_hclean(tmap), "f64clean"))
      );
    } else if (al_equal(op, int64_t{4}) &&
      (xav_list_len(ins) >= int64_t{3}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_is_int(al_nth(int64_t{2}, ins))) {
      return al_put(tmap, al_cat("g:", al_str(al_nth(int64_t{1}, ins))), al_cat("imm:", al_str(al_nth(int64_t{2}, ins))));
    } else if ((al_equal(op, int64_t{24}) || al_equal(op, int64_t{27}) || al_equal(op, int64_t{163})) &&
      (xav_list_len(ins) >= int64_t{3}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_equal(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins))) {
      return al_put(tmap, al_cat("g:", al_str(al_nth(int64_t{1}, ins))), "imm:0");
    } else if (al_equal(op, int64_t{168}) &&
      (xav_list_len(ins) >= int64_t{3}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_equal(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins))) {
      return al_put(tmap, al_cat("f:", al_str(al_nth(int64_t{1}, ins))), "imm:0");
    } else if (al_equal(op, int64_t{113}) &&
      (xav_list_len(ins) >= int64_t{4}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_equal(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins))) {
      return al_put(tmap, al_cat("f:", al_str(al_nth(int64_t{1}, ins))), "imm:0");
    } else if (al_equal(op, int64_t{180}) &&
      (xav_list_len(ins) >= int64_t{3}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins)))) {
      const auto lbl = xav_t2_lbl_str(al_nth(int64_t{2}, ins));
      return al_put(tmap, al_cat("f:", al_str(al_nth(int64_t{1}, ins))), al_if(al_has(rmap, lbl), [&]() { return al_cat("imm:", al_get(rmap, lbl)); }, [&]() { return al_cat("rodata:", lbl); }));
    } else if (al_equal(op, int64_t{14}) &&
      (xav_list_len(ins) >= int64_t{4}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{3}, ins)))) {
      const auto boff = xav_t2_x64_base_fp_off(al_nth(int64_t{2}, ins), tmap);
      const auto tc1 = xav_t2_tc_add(
        al_map_get_or(tmap, al_cat("g:", al_str(al_nth(int64_t{2}, ins))), nullptr),
        al_nth(int64_t{3}, ins)
      );
      return al_put(tmap, al_cat("g:", al_str(al_nth(int64_t{1}, ins))), [&]() -> AlVal {
        if (al_truthy(fixnump(boff))) {
          return al_cat("fp:", al_str(al_fx_add(boff, al_nth(int64_t{3}, ins))));
        } else if (al_is_str(tc1)) {
          return tc1;
        } else {
          return al_cat("inst:", al_str(idx));
        }
      }());
    } else if (al_equal(op, int64_t{1}) &&
      (xav_list_len(ins) >= int64_t{3}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins)))) {
      const auto sr = al_nth(int64_t{2}, ins);
      const auto dk = al_cat("g:", al_str(al_nth(int64_t{1}, ins)));
      if (sr == int64_t{5}) {
        return al_put(tmap, dk, "fp:0");
      } else if (sr == int64_t{4}) {
        return al_put(tmap, dk, al_if(al_has(tmap, "sp"), [&]() { return al_get(tmap, "sp"); }, [&]() { return al_cat("inst:", al_str(idx)); }));
      } else {
        const auto sk = al_cat("g:", al_str(sr));
        return al_put(tmap, dk, al_if(al_has(tmap, sk), [&]() { return al_get(tmap, sk); }, [&]() { return al_cat("inst:", al_str(idx)); }));
      }
    } else if ((al_equal(op, int64_t{94}) || al_equal(op, int64_t{152})) &&
      (xav_list_len(ins) >= int64_t{3}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins)))) {
      const auto sk = al_cat("f:", al_str(al_nth(int64_t{2}, ins)));
      const auto dk = al_cat("f:", al_str(al_nth(int64_t{1}, ins)));
      return al_put(tmap, dk, al_if(al_has(tmap, sk), [&]() { return al_get(tmap, sk); }, [&]() { return al_cat("inst:", al_str(idx)); }));
    } else if (al_truthy(fixnump(op)) &&
      (((op >= int64_t{86}) && (op <= int64_t{89})) ||
        (op == int64_t{184}) ||
        (op == int64_t{185})) &&
      (xav_list_len(ins) >= int64_t{3}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins)))) {
      const auto dk = al_cat("f:", al_str(al_nth(int64_t{1}, ins)));
      const auto sk = al_cat("f:", al_str(al_nth(int64_t{2}, ins)));
      const auto ta = al_if(al_has(tmap, dk), [&]() { return al_get(tmap, dk); }, [&]() { return nullptr; });
      const auto tb = al_if(al_has(tmap, sk), [&]() { return al_get(tmap, sk); }, [&]() { return nullptr; });
      const auto bop = [&]() -> AlVal {
        if (op == int64_t{86}) {
          return "fadd";
        } else if (op == int64_t{87}) {
          return "fsub";
        } else if (op == int64_t{88}) {
          return "fmul";
        } else if (op == int64_t{89}) {
          return "fdiv";
        } else if (op == int64_t{184}) {
          return "fmin";
        } else {
          return "fmax";
        }
      }();
      return al_put(tmap, dk, al_if((al_is_str(ta) && al_is_str(tb)), [&]() { return xav_t2_bin_tok(bop, ta, tb); }, [&]() { return al_cat("inst:", al_str(idx)); }));
    } else if ((al_equal(op, int64_t{90}) ||
        (al_equal(op, int64_t{262}) &&
          (xav_list_len(ins) >= int64_t{4}) &&
          al_truthy(fixnump(al_nth(int64_t{3}, ins))) &&
          (al_nth(int64_t{3}, ins) >= int64_t{9}) &&
          (al_nth(int64_t{3}, ins) <= int64_t{11}))) &&
      (xav_list_len(ins) >= int64_t{3}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins)))) {
      const auto dk = al_cat("f:", al_str(al_nth(int64_t{1}, ins)));
      const auto sk = al_cat("f:", al_str(al_nth(int64_t{2}, ins)));
      const auto ta = al_if(al_has(tmap, sk), [&]() { return al_get(tmap, sk); }, [&]() { return nullptr; });
      const auto tag = [&]() -> AlVal {
        if (al_equal(op, int64_t{90})) {
          return "(fsqrt ";
        } else if (al_nth(int64_t{3}, ins) == int64_t{9}) {
          return "(ffloor ";
        } else if (al_nth(int64_t{3}, ins) == int64_t{10}) {
          return "(fceil ";
        } else {
          return "(ftrunc ";
        }
      }();
      return al_put(tmap, dk, al_if(al_is_str(ta), [&]() { return al_cat(tag, ta, ")"); }, [&]() { return al_cat("inst:", al_str(idx)); }));
    } else if ((al_equal(op, int64_t{92}) || al_equal(op, int64_t{116})) &&
      (xav_list_len(ins) >= int64_t{3}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins)))) {
      const auto dk = al_cat("f:", al_str(al_nth(int64_t{1}, ins)));
      const auto sk = al_cat((al_equal(op, int64_t{92}) ? "g:" : "f:"), al_str(al_nth(int64_t{2}, ins)));
      const auto ta = al_if(al_has(tmap, sk), [&]() { return al_get(tmap, sk); }, [&]() { return nullptr; });
      const auto tag = (al_equal(op, int64_t{92}) ? "(i2f " : "(f32tof64 ");
      return al_put(tmap, dk, al_if(al_is_str(ta), [&]() { return al_cat(tag, ta, ")"); }, [&]() { return al_cat("inst:", al_str(idx)); }));
    } else if ((al_equal(op, int64_t{79}) || al_equal(op, int64_t{259})) &&
      (xav_list_len(ins) >= int64_t{3}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins)))) {
      const auto sk = al_cat("g:", al_str(al_nth(int64_t{2}, ins)));
      const auto dk = al_cat("f:", al_str(al_nth(int64_t{1}, ins)));
      return al_put(tmap, dk, al_if(al_has(tmap, sk), [&]() { return al_get(tmap, sk); }, [&]() { return al_cat("inst:", al_str(idx)); }));
    } else if ((al_equal(op, int64_t{80}) || al_equal(op, int64_t{260})) &&
      (xav_list_len(ins) >= int64_t{3}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins)))) {
      const auto sk = al_cat("f:", al_str(al_nth(int64_t{2}, ins)));
      const auto dk = al_cat("g:", al_str(al_nth(int64_t{1}, ins)));
      return al_put(tmap, dk, al_if(al_has(tmap, sk), [&]() { return al_get(tmap, sk); }, [&]() { return al_cat("inst:", al_str(idx)); }));
    } else if (al_equal(op, int64_t{70}) &&
      (xav_list_len(ins) >= int64_t{3}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins)))) {
      const auto off = al_nth(int64_t{2}, ins);
      const auto tk = al_cat("tc:", al_str(al_nth(int64_t{2}, ins)));
      const auto dk = al_cat("g:", al_str(al_nth(int64_t{1}, ins)));
      return al_put(tmap, dk, [&]() -> AlVal {
        if (al_has(tmap, tk)) {
          return al_get(tmap, tk);
        } else if (off == int64_t{208}) {
          return "tc:catch";
        } else if (off == int64_t{0}) {
          return "tc:off:0";
        } else {
          return al_cat("inst:", al_str(idx));
        }
      }());
    } else if ((al_equal(op, int64_t{2}) || al_equal(op, int64_t{95})) &&
      (xav_list_len(ins) >= int64_t{4}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{3}, ins)))) {
      const auto boff = xav_t2_x64_base_fp_off(al_nth(int64_t{2}, ins), tmap);
      const auto bk = al_cat("g:", al_str(al_nth(int64_t{2}, ins)));
      const auto bt = al_if(al_has(tmap, bk), [&]() { return al_get(tmap, bk); }, [&]() { return nullptr; });
      const auto dk = al_cat((al_equal(op, int64_t{95}) ? "f:" : "g:"), al_str(al_nth(int64_t{1}, ins)));
      if (al_truthy(fixnump(boff))) {
        const auto mk = al_cat("m:", al_str(al_fx_add(boff, al_nth(int64_t{3}, ins))));
        return al_put(tmap, dk, al_if(al_has(tmap, mk), [&]() { return al_get(tmap, mk); }, [&]() { return al_cat("inst:", al_str(idx)); }));
      } else if (xav_t2_heap_base_tok_p(bt) &&
        (al_has(tmap, "hclean") ||
          ((al_nth(int64_t{3}, ins) == int64_t{3}) && al_has(tmap, "f64clean")) ||
          al_has(tmap, al_cat("pc:", bt)))) {
        return al_put(tmap, dk, al_cat("(load ", bt, " ", al_str(al_nth(int64_t{3}, ins)), ")"));
      } else {
        return al_put(tmap, dk, al_cat("inst:", al_str(idx)));
      }
    } else {
      const auto [mkind, base, disp, width] = xav_amir_mem_info(ins);
      if ((mkind == int64_t{3}) ||
        (mkind == int64_t{4}) ||
        (mkind == int64_t{5}) ||
        (mkind == int64_t{7})) {
        return xav_t2_step_store_x64(ins, idx, mkind, base, disp, width, tmap);
      } else {
        return xav_t2_step_tok_x64_default(ins, idx, tmap);
      }
    }
  }
}

/// Power-of-two multiplier for AArch64 16-bit lane shift `sh` (`0..3` or `0/16/32/48`), or `0` if invalid.
// local
[[nodiscard]] AlVal xav_t2_u16_mult(int64_t sh) {
  if (sh == int64_t{0}) {
    return int64_t{1};
  } else if ((sh == int64_t{1}) || (sh == int64_t{16})) {
    return int64_t{65536};
  } else if ((sh == int64_t{2}) || (sh == int64_t{32})) {
    return int64_t{4294967296LL};
  } else if ((sh == int64_t{3}) || (sh == int64_t{48})) {
    return int64_t{281474976710656LL};
  } else {
    return int64_t{0};
  }
}

/// Shift unsigned 16-bit immediate `imm` left by `sh` (AArch64 hw `0..3` or bit-shift `0/16/32/48`) as full 64-bit integer.
// local
[[nodiscard]] AlVal xav_t2_u16_shift(int64_t imm, int64_t sh) {
  return ((imm & int64_t{65535}) * xav_t2_u16_mult(sh));
}

/// Replace the 16-bit lane at shift `sh` of unsigned 64-bit integer `ov` with `(imm & 0xffff)` (AArch64 `movk`).
// local
[[nodiscard]] AlVal xav_t2_u16_insert(auto ov, int64_t imm, int64_t sh) {
  const auto m = xav_t2_u16_mult(sh);
  if (al_equal(m, int64_t{0})) {
    return nullptr;
  } else {
    const auto old_lane = al_mod(al_div(ov, m), int64_t{65536});
    return ((ov - (old_lane * m)) + ((imm & int64_t{65535}) * m));
  }
}

/// Format unsigned 64-bit integer `u` as signed two's-complement decimal string matching AIR-L `(i N)`.
// local
[[nodiscard]] std::string xav_t2_u64_sstr(auto u) {
  return al_str(al_if((u >= al_big_int("9223372036854775808")), [&]() { return (u - al_big_int("18446744073709551616")); }, [&]() { return u; }));
}

/// True when AArch64 MIR opcode `op` writes no GPR/FP destination register (stores, branches, compares, barriers).
// local
[[nodiscard]] bool xav_t2_a64_nowrite_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("tst-i")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("fcmp-s")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("dmb")) || al_equal(xar_case_k, al_sym("dsb")) || al_equal(xar_case_k, al_sym("isb")) || al_equal(xar_case_k, al_sym("svc"))) {
    return true;
  } else {
    return false;
  }
}

/// Fallback AArch64 token invalidation: uses exact `xav-a64-fp-dest-mask` for all FP/SIMD ops (including `fsqrt-d`)
/// and invalidates `g:dst` for GPR-writing ops.
// local
[[nodiscard]] AlVal xav_t2_step_tok_a64_default(auto ins, int64_t idx, auto tmap) {
  const auto fm = xav_a64_fp_dest_mask(ins);
  const auto tok = al_cat("inst:", al_str(idx));
  if (!(fm == int64_t{0})) {
    return xav_t2_inval_mask(fm, int64_t{0}, int64_t{32}, "f:", tok, tmap);
  } else if ((!xav_t2_a64_nowrite_op_p(al_head(ins))) &&
    (xav_list_len(ins) >= int64_t{2}) &&
    al_truthy(fixnump(al_nth(int64_t{1}, ins)))) {
    return al_put(tmap, al_cat("g:", al_str(al_nth(int64_t{1}, ins))), tok);
  } else {
    return tmap;
  }
}

/// Classify AArch64 fixed-offset store byte span `[lo, hi)` relative to `base`, returning `(values is-store base lo hi)`.
// local
[[nodiscard]] std::tuple<bool, int64_t, int64_t, int64_t> xav_t2_a64_store_span(std::vector<AlVal> ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-d"))) {
    const auto o = xav_i3(ins);
    return std::make_tuple(true, xav_i2(ins), o, al_fx_add(o, int64_t{8}));
  } else if (al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-s"))) {
    const auto o = xav_i3(ins);
    return std::make_tuple(true, xav_i2(ins), o, al_fx_add(o, int64_t{4}));
  } else if (al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-h"))) {
    const auto o = xav_i3(ins);
    return std::make_tuple(true, xav_i2(ins), o, al_fx_add(o, int64_t{2}));
  } else if (al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-b"))) {
    const auto o = xav_i3(ins);
    return std::make_tuple(true, xav_i2(ins), o, al_fx_add(o, int64_t{1}));
  } else if (al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("str-q"))) {
    const auto o = xav_i3(ins);
    return std::make_tuple(true, xav_i2(ins), o, al_fx_add(o, int64_t{16}));
  } else if (al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("stp-pre"))) {
    const auto o = al_fx_mul(int64_t{8}, xav_i4(ins));
    return std::make_tuple(true, xav_i3(ins), o, al_fx_add(o, int64_t{16}));
  } else if (al_equal(xar_case_k, al_sym("stp-q-off"))) {
    const auto o = al_fx_mul(int64_t{16}, xav_i4(ins));
    return std::make_tuple(true, xav_i3(ins), o, al_fx_add(o, int64_t{32}));
  } else {
    return std::make_tuple(false, int64_t{-1}, int64_t{0}, int64_t{0});
  }
}

/// True when AArch64 instruction `ins` is a register-indexed or atomic store (unknown byte offset -> drop all `m:*`).
// local
[[nodiscard]] bool xav_t2_a64_dyn_store_p(std::vector<AlVal> ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("stlr-b")) || al_equal(xar_case_k, al_sym("stlxr-x")) || al_equal(xar_case_k, al_sym("stlxr-w")) || al_equal(xar_case_k, al_sym("stlxr-h")) || al_equal(xar_case_k, al_sym("stlxr-b")) || al_equal(xar_case_k, al_sym("casal-x")) || al_equal(xar_case_k, al_sym("casal-w")) || al_equal(xar_case_k, al_sym("casal-h")) || al_equal(xar_case_k, al_sym("casal-b")) || al_equal(xar_case_k, al_sym("ldaddal-x")) || al_equal(xar_case_k, al_sym("ldaddal-w")) || al_equal(xar_case_k, al_sym("ldaddal-h")) || al_equal(xar_case_k, al_sym("ldaddal-b")) || al_equal(xar_case_k, al_sym("swpal-x")) || al_equal(xar_case_k, al_sym("swpal-w")) || al_equal(xar_case_k, al_sym("swpal-h")) || al_equal(xar_case_k, al_sym("swpal-b")) || al_equal(xar_case_k, al_sym("ldsetal-x")) || al_equal(xar_case_k, al_sym("ldsetal-w")) || al_equal(xar_case_k, al_sym("ldclral-x")) || al_equal(xar_case_k, al_sym("ldclral-w"))) {
    return true;
  } else {
    return false;
  }
}

/// Resolve AArch64 base register `base` (`29`=x29, `31`=sp via `"sp"`, `28`=TC `'tc`, or `g:base` `"fp:D"`).
// local
[[nodiscard]] AlVal xav_t2_a64_base_fp_off(int64_t base, auto tmap) {
  if (base == int64_t{29}) {
    return int64_t{0};
  } else if (base == int64_t{28}) {
    return al_sym("tc");
  } else if (base == int64_t{31}) {
    if (al_has(tmap, "sp")) {
      return xav_t2_parse_fp_off(al_get(tmap, "sp"));
    } else {
      return nullptr;
    }
  } else {
    const auto bk = al_cat("g:", al_str(base));
    if (al_has(tmap, bk)) {
      return xav_t2_parse_fp_off(al_get(tmap, bk));
    } else {
      return nullptr;
    }
  }
}

/// Look up AArch64 stored source value token (`fp-p` for `dN`, else `xN` with `31` = `xzr` -> `"imm:0"`).
// local
[[nodiscard]] std::string xav_t2_a64_src_tok(int64_t r, bool fp_p, int64_t idx, auto tmap) {
  if ((!fp_p) && (r == int64_t{31})) {
    return "imm:0";
  } else {
    const auto sk = al_cat((fp_p ? "f:" : "g:"), al_str(r));
    if (al_has(tmap, sk)) {
      return al_narrow<std::string>(al_get(tmap, sk));
    } else {
      return al_cat("inst:", al_str(idx));
    }
  }
}

/// Step AArch64 fixed-offset store `ins` spanning `[lo, hi)` relative to `base`: preserve `m:*` ONLY on `x28` TC
/// stores, proven TC catch-stack slots (`"tc:catch"`), proven frame offsets (invalidating overlaps & recording 8-byte
/// `str`/`stur`/`stp`), or provably heap bases (`xav-t2-heap-base-tok-p`, clearing `"hclean"`); any unknown/non-heap
/// base drops ALL `m:*` & `hclean`.
// local
[[nodiscard]] AlVal xav_t2_step_store_a64(auto ins, int64_t idx, int64_t base, int64_t lo, int64_t hi, auto tmap) {
  const auto op = al_head(ins);
  const auto boff = xav_t2_a64_base_fp_off(base, tmap);
  const auto bt = al_map_get_or(tmap, al_cat("g:", al_str(base)), nullptr);
  if (al_eq(boff, al_sym("tc"))) {
    return xav_t2_drop_tc_overlap(al_map_keys(tmap), lo, hi, tmap);
  } else if (al_equal(bt, "tc:catch")) {
    return xav_t2_drop_all_tc(al_map_keys(tmap), tmap);
  } else if (al_truthy(fixnump(boff))) {
    const auto elo = al_fx_add(boff, lo);
    const auto ehi = al_fx_add(boff, hi);
    const auto td = xav_t2_drop_mem_overlap(al_map_keys(tmap), elo, ehi, tmap);
    if ((al_eq(op, al_sym("str-x")) ||
        al_eq(op, al_sym("str-d")) ||
        al_eq(op, al_sym("stur-x")) ||
        al_eq(op, al_sym("stur-d"))) &&
      (xav_list_len(ins) >= int64_t{4}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins)))) {
      return al_put(td, al_cat("m:", al_str(elo)), xav_t2_a64_src_tok(
        al_nth(int64_t{1}, ins),
        (al_eq(op, al_sym("str-d")) || al_eq(op, al_sym("stur-d"))),
        idx,
        tmap
      ));
    } else if ((al_eq(op, al_sym("stp-off")) || al_eq(op, al_sym("stp-d-off"))) &&
      (xav_list_len(ins) >= int64_t{5}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins)))) {
      const auto fp_p = al_eq(op, al_sym("stp-d-off"));
      const auto t1 = al_put(td, al_cat("m:", al_str(elo)), xav_t2_a64_src_tok(al_nth(int64_t{1}, ins), al_truthy(fp_p), idx, tmap));
      return al_put(t1, al_cat("m:", al_str(al_fx_add(elo, int64_t{8}))), xav_t2_a64_src_tok(al_nth(int64_t{2}, ins), al_truthy(fp_p), idx, tmap));
    } else if (al_eq(op, al_sym("stp-pre")) && (base == int64_t{31})) {
      return al_put(td, "sp", al_cat("fp:", al_str(elo)));
    } else {
      return td;
    }
  } else if ((base == int64_t{29}) || (base == int64_t{31})) {
    return xav_t2_drop_all_mem(al_map_keys(tmap), tmap);
  } else if ((!(base == int64_t{28})) && xav_t2_heap_base_tok_p(bt)) {
    const auto t0 = xav_t2_drop_hclean(tmap);
    if ((lo < int64_t{11}) && (int64_t{3} < hi) && (!xav_t2_fresh_alloc_tok_p(bt))) {
      return al_del(t0, "f64clean");
    } else {
      return t0;
    }
  } else {
    return xav_t2_drop_all_mem(al_map_keys(tmap), al_del(xav_t2_drop_hclean(tmap), "f64clean"));
  }
}

/// Step AArch64 `sub-i`/`add-i`/`add-i12`: propagate `fp:D±imm` (including `sp` updates) and exact TC catch-stack
/// offsets (`tc:off:D` -> `tc:catch` at `>= 8704`).
// local
[[nodiscard]] AlVal xav_t2_a64_step_addsub_i(auto op, int64_t dst, int64_t src, int64_t imm, int64_t idx, auto tmap) {
  const auto delta = al_if(al_eq(op, al_sym("sub-i")), [&]() { return al_fx_sub(int64_t{0}, imm); }, [&]() { return imm; });
  const auto boff = xav_t2_a64_base_fp_off(src, tmap);
  if (dst == int64_t{29}) {
    return xav_t2_drop_all_mem(
      al_map_keys(tmap),
      al_del(al_put(tmap, "g:29", al_cat("inst:", al_str(idx))), "sp")
    );
  } else if (al_truthy(fixnump(boff))) {
    const auto tok = al_cat("fp:", al_str(al_fx_add(boff, delta)));
    if (dst == int64_t{31}) {
      return al_put(tmap, "sp", tok);
    } else {
      return al_put(tmap, al_cat("g:", al_str(dst)), tok);
    }
  } else if (al_eq(boff, al_sym("tc"))) {
    const auto tc1 = xav_t2_tc_add("tc:off:0", delta);
    return al_put(tmap, al_cat("g:", al_str(dst)), al_if(al_is_str(tc1), [&]() { return tc1; }, [&]() { return al_cat("inst:", al_str(idx)); }));
  } else {
    const auto tc1 = xav_t2_tc_add(al_map_get_or(tmap, al_cat("g:", al_str(src)), nullptr), delta);
    return al_put(tmap, al_cat("g:", al_str(dst)), al_if(al_is_str(tc1), [&]() { return tc1; }, [&]() { return al_cat("inst:", al_str(idx)); }));
  }
}

/// Step AArch64 `add-r`/`sub-r`: carry `fp:D±K` forward when one operand is `fp:D` and the offset is `imm:K`.
// local
[[nodiscard]] AlVal xav_t2_a64_step_addsub_r(auto op, int64_t dst, int64_t s1, int64_t s2, int64_t idx, auto tmap) {
  if (dst == int64_t{29}) {
    return xav_t2_drop_all_mem(
      al_map_keys(tmap),
      al_del(al_put(tmap, "g:29", al_cat("inst:", al_str(idx))), "sp")
    );
  } else if (dst == int64_t{31}) {
    return tmap;
  } else {
    const auto b1 = al_if((s1 == int64_t{31}), [&]() { return nullptr; }, [&]() { return xav_t2_a64_base_fp_off(s1, tmap); });
    const auto k2 = xav_t2_parse_imm_fx(al_if((s2 == int64_t{31}), [&]() { return "imm:0"; }, [&]() { return al_map_get_or(tmap, al_cat("g:", al_str(s2)), nullptr); }));
    const auto b2 = al_if((al_eq(op, al_sym("add-r")) && (!(s2 == int64_t{31}))), [&]() { return xav_t2_a64_base_fp_off(s2, tmap); }, [&]() { return nullptr; });
    const auto k1 = al_if(al_eq(op, al_sym("add-r")), [&]() { return xav_t2_parse_imm_fx(al_if((s1 == int64_t{31}), [&]() { return "imm:0"; }, [&]() { return al_map_get_or(tmap, al_cat("g:", al_str(s1)), nullptr); })); }, [&]() { return nullptr; });
    const auto dk = al_cat("g:", al_str(dst));
    if (al_truthy(fixnump(b1)) && al_truthy(fixnump(k2))) {
      return al_put(tmap, dk, al_cat("fp:", al_str(al_if(al_eq(op, al_sym("sub-r")), [&]() { return al_fx_sub(b1, k2); }, [&]() { return al_fx_add(b1, k2); }))));
    } else if (al_truthy(fixnump(b2)) && al_truthy(fixnump(k1))) {
      return al_put(tmap, dk, al_cat("fp:", al_str(al_fx_add(b2, k1))));
    } else {
      return al_put(tmap, dk, al_cat("inst:", al_str(idx)));
    }
  }
}

/// Advance value-token map `tmap` across one AArch64 MIR instruction `ins` at `idx` using rodata map `rmap`, proven
/// frame `pro-sp`, and `lbl-to-air`.
// local
[[nodiscard]] AlVal xav_t2_step_tok_a64(auto ins, int64_t idx, auto rmap, [[maybe_unused]] auto pro_sp, auto lbl_to_air, auto tmap) {
  if (!al_is_pair(ins)) {
    return tmap;
  } else {
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("lbl"))) {
      return tmap;
    } else if (al_eq(op, al_sym("bl")) || al_eq(op, al_sym("blr"))) {
      const auto tgt = al_if((al_eq(op, al_sym("bl")) && al_is_pair(al_tail(ins)) && al_is_str(al_nth(int64_t{1}, ins))), [&]() { return al_nth(int64_t{1}, ins); }, [&]() { return nullptr; });
      return xav_t2_step_call_tok("a64", tgt, lbl_to_air, idx, tmap);
    } else if (al_equal(ins, sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}))) {
      return al_put(al_put(tmap, "sp", "fp:0"), "g:29", "fp:0");
    } else if (al_equal(ins, sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}))) {
      return al_put(tmap, "sp", "fp:0");
    } else if (al_eq(op, al_sym("fmov-di")) &&
      (xav_list_len(ins) >= int64_t{3}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins)))) {
      return al_put(tmap, al_cat("f:", al_str(al_nth(int64_t{1}, ins))), al_cat("imm:", xav_t2_a64_fmov_imm8_str(al_nth(int64_t{2}, ins))));
    } else if (al_eq(op, al_sym("v-movi0")) &&
      (xav_list_len(ins) >= int64_t{2}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins)))) {
      return al_put(tmap, al_cat("f:", al_str(al_nth(int64_t{1}, ins))), "imm:0");
    } else if (al_eq(op, al_sym("movz")) &&
      (xav_list_len(ins) >= int64_t{4}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{3}, ins)))) {
      return al_put(tmap, al_cat("g:", al_str(al_nth(int64_t{1}, ins))), al_cat("imm:", xav_t2_u64_sstr(xav_t2_u16_shift(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins)))));
    } else if (al_eq(op, al_sym("movn")) &&
      (xav_list_len(ins) >= int64_t{4}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{3}, ins)))) {
      return al_put(tmap, al_cat("g:", al_str(al_nth(int64_t{1}, ins))), al_cat("imm:", xav_t2_u64_sstr((al_big_int("18446744073709551615") - xav_t2_u16_shift(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins))))));
    } else if (al_eq(op, al_sym("movk")) &&
      (xav_list_len(ins) >= int64_t{4}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{3}, ins)))) {
      const auto dk = al_cat("g:", al_str(al_nth(int64_t{1}, ins)));
      const auto old = al_if(al_has(tmap, dk), [&]() { return al_get(tmap, dk); }, [&]() { return nullptr; });
      if (al_is_str(old) && (al_len(old) > int64_t{4}) && al_string_eq_at(old, int64_t{0}, "imm:")) {
        const auto ov0 = al_int(al_sub(old, int64_t{4}, al_len(old)));
        const auto ov = al_if((ov0 < int64_t{0}), [&]() { return (ov0 + al_big_int("18446744073709551616")); }, [&]() { return ov0; });
        const auto nv = xav_t2_u16_insert(ov, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins));
        return al_put(tmap, dk, al_if(al_is_null(nv), [&]() { return al_cat("inst:", al_str(idx)); }, [&]() { return al_cat("imm:", xav_t2_u64_sstr(nv)); }));
      } else {
        return al_put(tmap, dk, al_cat("inst:", al_str(idx)));
      }
    } else if ((al_eq(op, al_sym("adrp")) || al_eq(op, al_sym("adr-lbl"))) &&
      (xav_list_len(ins) >= int64_t{3}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins)))) {
      return al_put(tmap, al_cat("g:", al_str(al_nth(int64_t{1}, ins))), al_cat("rodata:", xav_t2_lbl_str(al_nth(int64_t{2}, ins))));
    } else if (al_eq(op, al_sym("add-lo12")) &&
      (xav_list_len(ins) >= int64_t{4}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins)))) {
      return al_put(tmap, al_cat("g:", al_str(al_nth(int64_t{1}, ins))), al_cat("rodata:", xav_t2_lbl_str(al_nth(int64_t{3}, ins))));
    } else if (al_eq(op, al_sym("mov-rr")) &&
      (xav_list_len(ins) >= int64_t{3}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins)))) {
      const auto sr = al_nth(int64_t{2}, ins);
      const auto dk = al_cat("g:", al_str(al_nth(int64_t{1}, ins)));
      if (sr == int64_t{29}) {
        return al_put(tmap, dk, "fp:0");
      } else if (sr == int64_t{31}) {
        return al_put(tmap, dk, al_map_get_or(tmap, "sp", al_cat("inst:", al_str(idx))));
      } else {
        const auto sk = al_cat("g:", al_str(sr));
        return al_put(tmap, dk, al_if(al_has(tmap, sk), [&]() { return al_get(tmap, sk); }, [&]() { return al_cat("inst:", al_str(idx)); }));
      }
    } else if ((al_eq(op, al_sym("fmov-dd")) || al_eq(op, al_sym("v-mov"))) &&
      (xav_list_len(ins) >= int64_t{3}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins)))) {
      const auto sk = al_cat("f:", al_str(al_nth(int64_t{2}, ins)));
      const auto dk = al_cat("f:", al_str(al_nth(int64_t{1}, ins)));
      return al_put(tmap, dk, al_if(al_has(tmap, sk), [&]() { return al_get(tmap, sk); }, [&]() { return al_cat("inst:", al_str(idx)); }));
    } else if (al_eq(op, al_sym("fmov-dx")) &&
      (xav_list_len(ins) >= int64_t{3}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins)))) {
      const auto dk = al_cat("f:", al_str(al_nth(int64_t{1}, ins)));
      const auto sk = al_cat("g:", al_str(al_nth(int64_t{2}, ins)));
      return al_put(tmap, dk, [&]() -> AlVal {
        if (al_nth(int64_t{2}, ins) == int64_t{31}) {
          return "imm:0";
        } else if (al_has(tmap, sk)) {
          return al_get(tmap, sk);
        } else {
          return al_cat("inst:", al_str(idx));
        }
      }());
    } else if (al_eq(op, al_sym("fmov-xd")) &&
      (xav_list_len(ins) >= int64_t{3}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins)))) {
      const auto sk = al_cat("f:", al_str(al_nth(int64_t{2}, ins)));
      const auto dk = al_cat("g:", al_str(al_nth(int64_t{1}, ins)));
      return al_put(tmap, dk, al_if(al_has(tmap, sk), [&]() { return al_get(tmap, sk); }, [&]() { return al_cat("inst:", al_str(idx)); }));
    } else if ((al_eq(op, al_sym("fadd-d")) ||
        al_eq(op, al_sym("fsub-d")) ||
        al_eq(op, al_sym("fmul-d")) ||
        al_eq(op, al_sym("fdiv-d")) ||
        al_eq(op, al_sym("fmin-d")) ||
        al_eq(op, al_sym("fmax-d"))) &&
      (xav_list_len(ins) >= int64_t{4}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{3}, ins)))) {
      const auto dk = al_cat("f:", al_str(al_nth(int64_t{1}, ins)));
      const auto ta = al_if(al_has(tmap, al_cat("f:", al_str(al_nth(int64_t{2}, ins)))), [&]() { return al_get(tmap, al_cat("f:", al_str(al_nth(int64_t{2}, ins)))); }, [&]() { return nullptr; });
      const auto tb = al_if(al_has(tmap, al_cat("f:", al_str(al_nth(int64_t{3}, ins)))), [&]() { return al_get(tmap, al_cat("f:", al_str(al_nth(int64_t{3}, ins)))); }, [&]() { return nullptr; });
      const auto bop = [&]() -> AlVal {
        if (al_eq(op, al_sym("fadd-d"))) {
          return "fadd";
        } else if (al_eq(op, al_sym("fsub-d"))) {
          return "fsub";
        } else if (al_eq(op, al_sym("fmul-d"))) {
          return "fmul";
        } else if (al_eq(op, al_sym("fdiv-d"))) {
          return "fdiv";
        } else if (al_eq(op, al_sym("fmin-d"))) {
          return "fmin";
        } else {
          return "fmax";
        }
      }();
      return al_put(tmap, dk, al_if((al_is_str(ta) && al_is_str(tb)), [&]() { return xav_t2_bin_tok(bop, ta, tb); }, [&]() { return al_cat("inst:", al_str(idx)); }));
    } else if ((al_eq(op, al_sym("fneg-d")) ||
        al_eq(op, al_sym("fsqrt-d")) ||
        al_eq(op, al_sym("frintm-d")) ||
        al_eq(op, al_sym("frintp-d")) ||
        al_eq(op, al_sym("frintz-d")) ||
        al_eq(op, al_sym("fcvt-ds")) ||
        al_eq(op, al_sym("scvtf-dx"))) &&
      (xav_list_len(ins) >= int64_t{3}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins)))) {
      const auto dk = al_cat("f:", al_str(al_nth(int64_t{1}, ins)));
      const auto sk = al_cat((al_eq(op, al_sym("scvtf-dx")) ? "g:" : "f:"), al_str(al_nth(int64_t{2}, ins)));
      const auto ta = [&]() -> AlVal {
        if (al_eq(op, al_sym("scvtf-dx")) && (al_nth(int64_t{2}, ins) == int64_t{31})) {
          return "imm:0";
        } else if (al_has(tmap, sk)) {
          return al_get(tmap, sk);
        } else {
          return nullptr;
        }
      }();
      const auto tag = [&]() -> AlVal {
        if (al_eq(op, al_sym("fneg-d"))) {
          return "(fneg ";
        } else if (al_eq(op, al_sym("fsqrt-d"))) {
          return "(fsqrt ";
        } else if (al_eq(op, al_sym("frintm-d"))) {
          return "(ffloor ";
        } else if (al_eq(op, al_sym("frintp-d"))) {
          return "(fceil ";
        } else if (al_eq(op, al_sym("frintz-d"))) {
          return "(ftrunc ";
        } else if (al_eq(op, al_sym("scvtf-dx"))) {
          return "(i2f ";
        } else {
          return "(f32tof64 ";
        }
      }();
      return al_put(tmap, dk, al_if(al_is_str(ta), [&]() { return al_cat(tag, ta, ")"); }, [&]() { return al_cat("inst:", al_str(idx)); }));
    } else if ((al_eq(op, al_sym("sub-i")) || al_eq(op, al_sym("add-i")) || al_eq(op, al_sym("add-i12"))) &&
      (xav_list_len(ins) >= int64_t{4}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{3}, ins)))) {
      const auto imm = al_if(al_eq(op, al_sym("add-i12")), [&]() { return al_shl(al_nth(int64_t{3}, ins), int64_t{12}); }, [&]() { return al_nth(int64_t{3}, ins); });
      return xav_t2_a64_step_addsub_i(
        op,
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        imm,
        idx,
        tmap
      );
    } else if ((al_eq(op, al_sym("add-r")) || al_eq(op, al_sym("sub-r"))) &&
      (xav_list_len(ins) >= int64_t{4}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{3}, ins)))) {
      return xav_t2_a64_step_addsub_r(
        op,
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        al_nth(int64_t{3}, ins),
        idx,
        tmap
      );
    } else if ((al_eq(op, al_sym("ldr-x")) ||
        al_eq(op, al_sym("ldr-d")) ||
        al_eq(op, al_sym("ldur-x")) ||
        al_eq(op, al_sym("ldur-d"))) &&
      (xav_list_len(ins) >= int64_t{4}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{3}, ins)))) {
      const auto boff = xav_t2_a64_base_fp_off(al_nth(int64_t{2}, ins), tmap);
      const auto bk = al_cat("g:", al_str(al_nth(int64_t{2}, ins)));
      const auto bt = al_if(al_has(tmap, bk), [&]() { return al_get(tmap, bk); }, [&]() { return nullptr; });
      const auto dk = al_cat(((al_eq(op, al_sym("ldr-d")) || al_eq(op, al_sym("ldur-d"))) ? "f:" : "g:"), al_str(al_nth(int64_t{1}, ins)));
      if (al_truthy(fixnump(boff))) {
        const auto mk = al_cat("m:", al_str(al_fx_add(boff, al_nth(int64_t{3}, ins))));
        return al_put(tmap, dk, al_if(al_has(tmap, mk), [&]() { return al_get(tmap, mk); }, [&]() { return al_cat("inst:", al_str(idx)); }));
      } else if (al_eq(boff, al_sym("tc")) && (al_eq(op, al_sym("ldr-x")) || al_eq(op, al_sym("ldur-x")))) {
        const auto off = al_nth(int64_t{3}, ins);
        const auto tk = al_cat("tc:", al_str(al_nth(int64_t{3}, ins)));
        return al_put(tmap, dk, [&]() -> AlVal {
          if (al_has(tmap, tk)) {
            return al_get(tmap, tk);
          } else if (off == int64_t{208}) {
            return "tc:catch";
          } else {
            return al_cat("inst:", al_str(idx));
          }
        }());
      } else if ((al_nth(int64_t{3}, ins) == int64_t{0}) &&
        al_is_str(bt) &&
        (al_len(bt) > int64_t{7}) &&
        al_string_eq_at(bt, int64_t{0}, "rodata:")) {
        const auto lbl = al_sub(bt, int64_t{7}, al_len(bt));
        return al_put(tmap, dk, al_if(al_has(rmap, lbl), [&]() { return al_cat("imm:", al_get(rmap, lbl)); }, [&]() { return bt; }));
      } else if (xav_t2_heap_base_tok_p(bt) &&
        (al_has(tmap, "hclean") ||
          ((al_nth(int64_t{3}, ins) == int64_t{3}) && al_has(tmap, "f64clean")) ||
          al_has(tmap, al_cat("pc:", bt)))) {
        return al_put(tmap, dk, al_cat("(load ", bt, " ", al_str(al_nth(int64_t{3}, ins)), ")"));
      } else {
        return al_put(tmap, dk, al_cat("inst:", al_str(idx)));
      }
    } else if ((al_eq(op, al_sym("ldp-off")) || al_eq(op, al_sym("ldp-d-off"))) &&
      (xav_list_len(ins) >= int64_t{5}) &&
      al_truthy(fixnump(al_nth(int64_t{3}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{4}, ins)))) {
      const auto boff = xav_t2_a64_base_fp_off(al_nth(int64_t{3}, ins), tmap);
      const auto pfx = (al_eq(op, al_sym("ldp-d-off")) ? "f:" : "g:");
      if (al_truthy(fixnump(boff))) {
        const auto d0 = al_fx_add(boff, al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8}));
        const auto m1 = al_cat("m:", al_str(d0));
        const auto m2 = al_cat("m:", al_str(al_fx_add(d0, int64_t{8})));
        const auto t1 = al_put(tmap, al_cat(pfx, al_str(al_nth(int64_t{1}, ins))), al_if(al_has(tmap, m1), [&]() { return al_get(tmap, m1); }, [&]() { return al_cat("inst:", al_str(idx)); }));
        return al_put(t1, al_cat(pfx, al_str(al_nth(int64_t{2}, ins))), al_if(al_has(tmap, m2), [&]() { return al_get(tmap, m2); }, [&]() { return al_cat("inst:", al_str(idx)); }));
      } else {
        return al_put(al_put(tmap, al_cat(pfx, al_str(al_nth(int64_t{1}, ins))), al_cat("inst:", al_str(idx))), al_cat(pfx, al_str(al_nth(int64_t{2}, ins))), al_cat("inst:", al_str(idx)));
      }
    } else if (xav_t2_a64_dyn_store_p(al_narrow<std::vector<AlVal>>(ins))) {
      const auto b = al_if((xav_list_len(ins) >= int64_t{3}), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return int64_t{-1}; });
      const auto bt = al_if(al_truthy(fixnump(b)), [&]() { return al_map_get_or(tmap, al_cat("g:", al_str(b)), nullptr); }, [&]() { return nullptr; });
      const auto t1 = [&]() -> AlVal {
        if (al_truthy(fixnump(b)) &&
          (!(b == int64_t{29})) &&
          (!(b == int64_t{31})) &&
          (!(b == int64_t{28})) &&
          xav_t2_heap_base_tok_p(bt)) {
          return al_del(xav_t2_drop_hclean(tmap), "f64clean");
        } else {
          return xav_t2_drop_all_mem(al_map_keys(tmap), al_del(xav_t2_drop_hclean(tmap), "f64clean"));
        }
      }();
      return xav_t2_step_tok_a64_default(ins, idx, t1);
    } else {
      const auto [is_st, base, lo, hi] = xav_t2_a64_store_span(al_narrow<std::vector<AlVal>>(ins));
      if (al_truthy(is_st)) {
        return xav_t2_step_store_a64(ins, idx, base, lo, hi, tmap);
      } else {
        return xav_t2_step_tok_a64_default(ins, idx, tmap);
      }
    }
  }
}

/// True when token map key `k` is a per-callee call ordinal (`"cc:C"` or `"rcc:T"`).
// local
[[nodiscard]] bool xav_t2_cc_key_p(auto k) {
  return (al_is_str(k) &&
    (((al_len(k) >= int64_t{3}) && al_string_eq_at(k, int64_t{0}, "cc:")) ||
      ((al_len(k) >= int64_t{4}) && al_string_eq_at(k, int64_t{0}, "rcc:"))));
}

/// Poison any `"cc:C"` key present in `m2` that is absent from `m1`.
// local
[[nodiscard]] AlVal xav_t2_tmap_meet_cc2(auto ks, auto m1, auto acc) {
  if (!al_is_pair(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return xav_t2_tmap_meet_cc2(
      al_tail(ks),
      m1,
      al_if((xav_t2_cc_key_p(k) && (!(al_has(m1, k)))), [&]() { return al_put(acc, k, "?"); }, [&]() { return acc; })
    );
  }
}

/// Meet two token maps `m1` and `m2`: keep equal `(k . v)`, join 2-way `(phi A B)` base tokens on value keys (minting
/// `"pc:<phi>"` when neither side carried `phi` dirty), join `"us:*"` single-site call maps, and poison `"cc:C"` to `"?"`.
// local
[[nodiscard]] AlVal xav_t2_tmap_meet(auto ks, auto m1, auto m2, auto acc) {
  if (!al_is_pair(ks)) {
    return xav_t2_tmap_meet_us2(
      al_map_keys(m2),
      m1,
      m2,
      xav_t2_tmap_meet_cc2(al_map_keys(m2), m1, acc)
    );
  } else {
    const auto k = al_head(ks);
    return xav_t2_tmap_meet(
      al_tail(ks),
      m1,
      m2,
      [&]() -> AlVal {
        if (al_has(m2, k) && al_equal(al_get(m1, k), al_get(m2, k))) {
          return al_put(acc, k, al_get(m1, k));
        } else if (al_truthy(xav_t2_us_key_p(k))) {
          return al_put(acc, k, al_if(al_has(m2, k), [&]() { return "!"; }, [&]() { return al_get(m1, k); }));
        } else if (al_has(m2, k) && al_truthy(xav_t2_val_key_p(k))) {
          const auto j = xav_t2_phi_meet(al_get(m1, k), al_get(m2, k));
          if (al_is_str(j)) {
            const auto a1 = al_put(acc, k, j);
            if (al_truthy(xav_str_starts_with_p(j, "(phi ")) &&
              al_truthy(xav_t2_phi_can_mint_p(m1, m2, j))) {
              return al_put(a1, al_cat("pc:", j), "1");
            } else {
              return a1;
            }
          } else {
            return acc;
          }
        } else if (xav_t2_cc_key_p(k)) {
          return al_put(acc, k, "?");
        } else {
          return acc;
        }
      }()
    );
  }
}

/// True when token maps `m1` and `m2` have identical keys and equal values.
// local
[[nodiscard]] bool xav_t2_tmap_eq_p(auto ks, auto m1, auto m2) {
  if (!al_is_pair(ks)) {
    return true;
  } else if (al_has(m2, al_head(ks)) && al_equal(al_get(m1, al_head(ks)), al_get(m2, al_head(ks)))) {
    return xav_t2_tmap_eq_p(al_tail(ks), m1, m2);
  } else {
    return false;
  }
}

/// True when AArch64 opcode `op` terminates a basic block.
// local
[[nodiscard]] bool xav_t2_a64_term_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("brk"))) {
    return true;
  } else {
    return false;
  }
}

/// Build `(bmap l2b)` for an AArch64 instruction vector `imap[0..n)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xav_t2_a64_index_loop(auto imap, int64_t idx, int64_t n, int64_t cur_s, int64_t nb, bool prev_term, auto blks_rev, auto l2b) {
  if (idx >= n) {
    const auto b2 = al_if((idx > cur_s), [&]() { return al_cons(al_cons(cur_s, idx), blks_rev); }, [&]() { return blks_rev; });
    return std::make_tuple(xav_t2_list_to_vec(al_reverse(b2)), l2b);
  } else {
    const auto ins = al_vec_ref(imap, idx);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    const auto is_lbl = al_eq(op, al_sym("lbl"));
    const auto split = al_and(
      (idx > cur_s),
      [&]() -> AlVal {
        return al_or(is_lbl, [&]() -> AlVal { return prev_term; });
      }
    );
    const auto blks1 = al_if(al_truthy(split), [&]() { return al_cons(al_cons(cur_s, idx), blks_rev); }, [&]() { return blks_rev; });
    const auto ns = (al_truthy(split) ? idx : cur_s);
    const auto nb1 = al_if(al_truthy(split), [&]() { return al_fx_add(nb, int64_t{1}); }, [&]() { return nb; });
    const auto l2b1 = al_if((al_truthy(is_lbl) && al_is_pair(al_tail(ins))), [&]() { return al_put(l2b, xav_lbl_key(al_nth(int64_t{1}, ins)), nb1); }, [&]() { return l2b; });
    return xav_t2_a64_index_loop(
      imap,
      al_fx_add(idx, int64_t{1}),
      n,
      ns,
      nb1,
      xav_t2_a64_term_p(op),
      blks1,
      l2b1
    );
  }
}

/// Build `tbl-lbl -> target-lbls` map from AArch64 jump-table metadata `jtbls`.
// local
[[nodiscard]] AlVal xav_t2_a64_jtbl_map(auto jtbls, auto acc) {
  if (!al_is_pair(jtbls)) {
    return acc;
  } else {
    const auto jt = al_head(jtbls);
    return xav_t2_a64_jtbl_map(
      al_tail(jtbls),
      al_if((al_is_pair(jt) && al_is_str(al_head(jt))), [&]() { return al_put(acc, al_head(jt), al_tail(jt)); }, [&]() { return acc; })
    );
  }
}

/// Scan AArch64 block `[i, e)` backwards for a jump-table label reference in `jtbl-m`, returning its slot list or nil.
// local
[[nodiscard]] AlVal xav_t2_a64_find_jtbl(auto imap, int64_t s, int64_t i, auto jtbl_m) {
  if (i < s) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(imap, i);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    const auto lbl = [&]() -> AlVal {
      if ((al_eq(op, al_sym("adrp")) || al_eq(op, al_sym("adr-lbl"))) &&
        (xav_list_len(ins) >= int64_t{3})) {
        return xav_air_id(al_nth(int64_t{2}, ins));
      } else if (al_eq(op, al_sym("add-lo12")) && (xav_list_len(ins) >= int64_t{4})) {
        return xav_air_id(al_nth(int64_t{3}, ins));
      } else {
        return nullptr;
      }
    }();
    if (al_is_str(lbl) && al_has(jtbl_m, lbl)) {
      return al_get(jtbl_m, lbl);
    } else {
      return xav_t2_a64_find_jtbl(imap, s, al_fx_sub(i, int64_t{1}), jtbl_m);
    }
  }
}

/// Resolve AArch64 jump-table label list `slots` into intra-function block IDs via `l2b`.
// local
[[nodiscard]] AlVal xav_t2_a64_jtbl_succs(auto slots, auto l2b, auto acc) {
  if (!al_is_pair(slots)) {
    return acc;
  } else {
    const auto tk = xav_lbl_key(al_head(slots));
    return xav_t2_a64_jtbl_succs(
      al_tail(slots),
      l2b,
      al_if(al_has(l2b, tk), [&]() { return al_cons(al_get(l2b, tk), acc); }, [&]() { return acc; })
    );
  }
}

/// Compute intra-function CFG successor block IDs for AArch64 block `b` in `[0, nb)`.
// local
[[nodiscard]] AlVal xav_t2_a64_blk_succs(int64_t b, int64_t nb, auto bmap, auto imap, auto l2b, auto jtbl_m) {
  const auto rng = al_at(bmap, b);
  const auto s = al_head(rng);
  const auto e = al_tail(rng);
  const auto ins0 = al_vec_ref(imap, al_fx_sub(e, int64_t{1}));
  const auto op0 = al_if(al_is_pair(ins0), [&]() { return al_head(ins0); }, [&]() { return nullptr; });
  const auto fall = al_if((al_fx_add(b, int64_t{1}) < nb), [&]() { return al_list(al_fx_add(b, int64_t{1})); }, [&]() { return nullptr; });
  const auto xar_case_k = op0;
  if (al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("brk"))) {
    return nullptr;
  } else if (al_equal(xar_case_k, al_sym("b"))) {
    const auto tk = al_if(al_is_pair(al_tail(ins0)), [&]() { return xav_lbl_key(al_nth(int64_t{1}, ins0)); }, [&]() { return nullptr; });
    if ((!al_is_null(tk)) && al_has(l2b, tk)) {
      return al_list(al_get(l2b, tk));
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
    const auto tgt = [&]() -> AlVal {
      if ((al_eq(op0, al_sym("tbz")) || al_eq(op0, al_sym("tbnz"))) &&
        (xav_list_len(ins0) >= int64_t{4})) {
        return al_nth(int64_t{3}, ins0);
      } else if (xav_list_len(ins0) >= int64_t{3}) {
        return al_nth(int64_t{2}, ins0);
      } else {
        return nullptr;
      }
    }();
    const auto tk = al_if(al_is_null(tgt), [&]() { return nullptr; }, [&]() { return xav_lbl_key(tgt); });
    if ((!al_is_null(tk)) && al_has(l2b, tk)) {
      return al_cons(al_get(l2b, tk), fall);
    } else {
      return fall;
    }
  } else if (al_equal(xar_case_k, al_sym("br"))) {
    if (al_len(jtbl_m) > int64_t{0}) {
      const auto slots = xav_t2_a64_find_jtbl(imap, s, al_fx_sub(e, int64_t{2}), jtbl_m);
      if (al_is_pair(slots)) {
        return xav_t2_a64_jtbl_succs(slots, l2b, nullptr);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else {
    return fall;
  }
}

/// Return target local block ID when `ins` takes the address of a local label (`(15 dst lbl)` on x64,
/// `(adr-lbl dst lbl)` / `(adr-lbl-add dst lbl ...)` on AArch64), or `-1` otherwise.
// local
[[nodiscard]] int64_t xav_t2_inst_addr_blk(std::string arch, auto ins, auto l2b) {
  if (!(al_is_pair(ins) && (xav_list_len(ins) >= int64_t{3}))) {
    return int64_t{-1};
  } else if (al_equal(arch, "a64")) {
    if (al_eq(al_head(ins), al_sym("adr-lbl")) || al_eq(al_head(ins), al_sym("adr-lbl-add"))) {
      const auto k = xav_lbl_key(al_nth(int64_t{2}, ins));
      if (al_has(l2b, k)) {
        return al_narrow<int64_t>(al_get(l2b, k));
      } else {
        return int64_t{-1};
      }
    } else {
      return int64_t{-1};
    }
  } else if (al_equal(al_head(ins), int64_t{15})) {
    const auto k = xav_lbl_key(al_nth(int64_t{2}, ins));
    if (al_has(l2b, k)) {
      return al_narrow<int64_t>(al_get(l2b, k));
    } else {
      return int64_t{-1};
    }
  } else {
    return int64_t{-1};
  }
}

/// True when `ins` is a direct or indirect call instruction on `arch`.
// local
[[nodiscard]] bool xav_t2_inst_call_p(std::string arch, auto ins) {
  return (al_is_pair(ins) &&
    al_truthy((al_equal(arch, "a64") ? (al_eq(al_head(ins), al_sym("bl")) || al_eq(al_head(ins), al_sym("blr"))) : (al_equal(al_head(ins), int64_t{9}) || al_equal(al_head(ins), int64_t{59})))));
}

/// Append `(hb ct outer-act)` catch-unwind edges for every active handler block `hb` in `hks`.
// local
[[nodiscard]] AlVal xav_t2_push_catch_edges(auto hks, auto ct, auto act1, auto acc) {
  if (!al_is_pair(hks)) {
    return acc;
  } else {
    const auto hb = al_head(hks);
    return xav_t2_push_catch_edges(
      al_tail(hks),
      ct,
      act1,
      al_cons(al_list(hb, ct, al_del(act1, hb)), acc)
    );
  }
}

/// Union keys of `m1` into `m2`.
// local
[[nodiscard]] AlVal xav_t2_set_union(auto ks, auto m1, auto m2) {
  if (!al_is_pair(ks)) {
    return m2;
  } else {
    const auto k = al_head(ks);
    return xav_t2_set_union(
      al_tail(ks),
      m1,
      al_if(al_has(m2, k), [&]() { return m2; }, [&]() { return al_put(m2, k, true); })
    );
  }
}

/// Step value tokens through one basic block `[i, end)`, tracking active catch handlers `act`, collecting catch-unwind
/// edges `cedges`, and optionally recording pre-instruction snapshots for `want-idxs`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_t2_step_blk(std::string arch, auto imap, int64_t i, int64_t end, auto l2b, auto cdefs, auto rmap, auto pro_sp, auto lbl_to_air, auto want_idxs, bool snap_p, auto tmap, auto snaps, auto act, auto cedges) {
  if (i >= end) {
    return std::make_tuple(tmap, snaps, act, cedges);
  } else {
    const auto snaps1 = al_if((snap_p && al_has(want_idxs, i)), [&]() { return al_put(snaps, i, tmap); }, [&]() { return snaps; });
    const auto ins = al_vec_ref(imap, i);
    const auto hb = al_if(snap_p, [&]() { return int64_t{-1}; }, [&]() { return xav_t2_inst_addr_blk(arch, ins, l2b); });
    const auto act1 = al_if((hb >= int64_t{0}), [&]() { return al_put(act, hb, true); }, [&]() { return act; });
    const auto cedges1 = [&]() -> AlVal {
      if (snap_p) {
        return cedges;
      } else if (hb >= int64_t{0}) {
        return al_cons(al_list(
          hb,
          xav_t2_catch_keep_tokens(al_map_keys(tmap), tmap, AlMap{}),
          al_del(act1, hb)
        ), cedges);
      } else if ((al_len(act1) > int64_t{0}) && xav_t2_inst_call_p(arch, ins)) {
        return xav_t2_push_catch_edges(
          al_map_keys(act1),
          xav_t2_catch_keep_tokens(al_map_keys(tmap), tmap, AlMap{}),
          act1,
          cedges
        );
      } else {
        return cedges;
      }
    }();
    const auto t1 = [&]() -> AlVal {
      if (al_has(cdefs, i)) {
        return xav_t2_apply_cdefs(arch, ins, al_get(cdefs, i), tmap);
      } else if (al_equal(arch, "a64")) {
        return xav_t2_step_tok_a64(ins, i, rmap, pro_sp, lbl_to_air, tmap);
      } else {
        return xav_t2_step_tok_x64(ins, i, rmap, pro_sp, lbl_to_air, tmap);
      }
    }();
    return xav_t2_step_blk(
      arch,
      imap,
      al_fx_add(i, int64_t{1}),
      end,
      l2b,
      cdefs,
      rmap,
      pro_sp,
      lbl_to_air,
      want_idxs,
      snap_p,
      t1,
      snaps1,
      act1,
      cedges1
    );
  }
}

/// Propagate exit token map `out-t` and active handler set `out-act` to every CFG successor in `succs`, returning
/// `(values in-m act-m wl)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_t2_tok_meet_succs(auto succs, auto out_t, auto out_act, auto in_m, auto act_m, auto wl) {
  if (!al_is_pair(succs)) {
    return std::make_tuple(in_m, act_m, wl);
  } else {
    const auto s = al_head(succs);
    const auto old_a = al_map_get_or(act_m, s, AlMap{});
    const auto new_a = al_if((al_len(out_act) == int64_t{0}), [&]() { return old_a; }, [&]() { return xav_t2_set_union(al_map_keys(out_act), out_act, old_a); });
    const auto a_chg = (!(al_len(new_a) == al_len(old_a)));
    const auto act_m1 = al_if(al_truthy(a_chg), [&]() { return al_put(act_m, s, new_a); }, [&]() { return act_m; });
    if (!(al_has(in_m, s))) {
      return xav_t2_tok_meet_succs(
        al_tail(succs),
        out_t,
        out_act,
        al_put(in_m, s, out_t),
        act_m1,
        al_cons(s, wl)
      );
    } else {
      const auto old = al_get(in_m, s);
      const auto j = xav_t2_tmap_meet(al_map_keys(old), old, out_t, AlMap{});
      const auto t_chg = (!((al_len(j) == al_len(old)) && xav_t2_tmap_eq_p(al_map_keys(j), j, old)));
      if (al_truthy(t_chg) || al_truthy(a_chg)) {
        return xav_t2_tok_meet_succs(
          al_tail(succs),
          out_t,
          out_act,
          al_if(al_truthy(t_chg), [&]() { return al_put(in_m, s, j); }, [&]() { return in_m; }),
          act_m1,
          al_cons(s, wl)
        );
      } else {
        return xav_t2_tok_meet_succs(al_tail(succs), out_t, out_act, in_m, act_m1, wl);
      }
    }
  }
}

/// Propagate catch-unwind `(hb ct outer-act)` edges into `in-m` / `act-m` / `wl`, returning `(values in-m act-m wl)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_t2_tok_meet_cedges(auto cedges, auto in_m, auto act_m, auto wl) {
  if (!al_is_pair(cedges)) {
    return std::make_tuple(in_m, act_m, wl);
  } else {
    const auto ce = al_head(cedges);
    const auto [in_m1, act_m1, wl1] = xav_t2_tok_meet_succs(
      al_list(al_nth(int64_t{0}, ce)),
      al_nth(int64_t{1}, ce),
      al_nth(int64_t{2}, ce),
      in_m,
      act_m,
      wl
    );
    return xav_t2_tok_meet_cedges(al_tail(cedges), in_m1, act_m1, wl1);
  }
}

/// CFG worklist solver computing converged block-entry token maps `in-m` for x86-64 or AArch64 (including catch edges).
// local
[[nodiscard]] std::tuple<bool, std::string, AlMap> xav_t2_tok_wl(std::string arch, auto wl, auto in_m, auto act_m, int64_t nb, auto bmap, auto imap, auto llist, auto l2b, std::string fn_name, bool has_jtbl, auto jmap, auto cdefs, auto rmap, auto pro_sp, auto lbl_to_air, int64_t fuel) {
  if (al_is_null(wl)) {
    return std::make_tuple(true, "OK", al_narrow<AlMap>(in_m));
  } else if (fuel <= int64_t{0}) {
    return std::make_tuple(false, al_cat(fn_name, ": Tier-2 token CFG dataflow exceeded step budget"), al_narrow<AlMap>(in_m));
  } else {
    const auto b = al_head(wl);
    const auto br = al_at(bmap, b);
    const auto t0 = al_get(in_m, b);
    const auto a0 = al_map_get_or(act_m, b, AlMap{});
    const auto [out_t, _sn, out_a, cedges] = xav_t2_step_blk(
      arch,
      imap,
      al_head(br),
      al_tail(br),
      l2b,
      cdefs,
      rmap,
      pro_sp,
      lbl_to_air,
      nullptr,
      false,
      t0,
      nullptr,
      a0,
      nullptr
    );
    const auto [in_mc, act_mc, wlc] = xav_t2_tok_meet_cedges(cedges, in_m, act_m, al_tail(wl));
    if (al_equal(arch, "a64")) {
      const auto succs = xav_t2_a64_blk_succs(b, nb, bmap, imap, l2b, jmap);
      const auto [in_m1, act_m1, wl1] = xav_t2_tok_meet_succs(succs, out_t, out_a, in_mc, act_mc, wlc);
      return xav_t2_tok_wl(
        arch,
        wl1,
        in_m1,
        act_m1,
        nb,
        bmap,
        imap,
        llist,
        l2b,
        fn_name,
        has_jtbl,
        jmap,
        cdefs,
        rmap,
        pro_sp,
        lbl_to_air,
        al_fx_sub(fuel, int64_t{1})
      );
    } else {
      const auto [succs, _ij, err, _dt] = xav_amir_block_succs(b, nb, bmap, imap, llist, l2b, fn_name, has_jtbl, jmap);
      if (!al_is_null(err)) {
        return std::make_tuple(false, al_cat(fn_name, ": Tier-2 token CFG error: ", err), al_narrow<AlMap>(in_m));
      } else {
        const auto [in_m1, act_m1, wl1] = xav_t2_tok_meet_succs(succs, out_t, out_a, in_mc, act_mc, wlc);
        return xav_t2_tok_wl(
          arch,
          wl1,
          in_m1,
          act_m1,
          nb,
          bmap,
          imap,
          llist,
          l2b,
          fn_name,
          has_jtbl,
          jmap,
          cdefs,
          rmap,
          pro_sp,
          lbl_to_air,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    }
  }
}

/// Snapshot pre-instruction token maps for every index in `want-idxs` from converged block-entry maps `in-m`.
// local
[[nodiscard]] AlVal xav_t2_snap_blocks(std::string arch, int64_t b, int64_t nb, auto bmap, auto imap, auto l2b, auto in_m, auto cdefs, auto rmap, auto pro_sp, auto lbl_to_air, auto want_idxs, auto snaps) {
  if (b >= nb) {
    return snaps;
  } else if (!(al_has(in_m, b))) {
    return xav_t2_snap_blocks(
      arch,
      al_fx_add(b, int64_t{1}),
      nb,
      bmap,
      imap,
      l2b,
      in_m,
      cdefs,
      rmap,
      pro_sp,
      lbl_to_air,
      want_idxs,
      snaps
    );
  } else {
    const auto br = al_at(bmap, b);
    const auto [_out, snaps1, _oa, _ce] = xav_t2_step_blk(
      arch,
      imap,
      al_head(br),
      al_tail(br),
      l2b,
      cdefs,
      rmap,
      pro_sp,
      lbl_to_air,
      want_idxs,
      true,
      al_get(in_m, b),
      snaps,
      AlMap{},
      nullptr
    );
    return xav_t2_snap_blocks(
      arch,
      al_fx_add(b, int64_t{1}),
      nb,
      bmap,
      imap,
      l2b,
      in_m,
      cdefs,
      rmap,
      pro_sp,
      lbl_to_air,
      want_idxs,
      snaps1
    );
  }
}

/// Run CFG worklist value-token dataflow over `fent`/`imap` and snapshot converged store-time token maps for `want-idxs`.
// local
[[nodiscard]] std::tuple<bool, std::string, AlMap> xav_t2_run_tokens_cfg(std::string arch, std::string fn_name, auto fent, auto imap, auto cdefs, auto rmap, auto pro_sp, auto lbl_to_air, auto want_idxs, auto tmap0) {
  const auto n = al_len(imap);
  if (n <= int64_t{0}) {
    return std::make_tuple(true, "OK", {});
  } else if (al_equal(arch, "a64")) {
    const auto [bmap, l2b] = xav_t2_a64_index_loop(
      imap,
      int64_t{0},
      n,
      int64_t{0},
      int64_t{0},
      false,
      nullptr,
      AlMap{}
    );
    const auto nb = al_len(bmap);
    const auto jtbls = al_if((xav_list_len(fent) >= int64_t{6}), [&]() { return al_nth(int64_t{5}, fent); }, [&]() { return nullptr; });
    const auto jmap = xav_t2_a64_jtbl_map(jtbls, AlMap{});
    const auto [ok, msg, in_m] = xav_t2_tok_wl(
      "a64",
      al_list(int64_t{0}),
      al_put(AlMap{}, int64_t{0}, tmap0),
      AlMap{},
      nb,
      bmap,
      imap,
      nullptr,
      l2b,
      fn_name,
      false,
      jmap,
      cdefs,
      rmap,
      pro_sp,
      lbl_to_air,
      al_fx_add(int64_t{128}, al_fx_mul(nb, int64_t{32}))
    );
    if (!al_truthy(ok)) {
      return std::make_tuple(false, msg, {});
    } else {
      return std::make_tuple(true, "OK", xav_t2_snap_blocks(
        "a64",
        int64_t{0},
        nb,
        bmap,
        imap,
        l2b,
        in_m,
        cdefs,
        rmap,
        pro_sp,
        lbl_to_air,
        want_idxs,
        AlMap{}
      ));
    }
  } else {
    const auto ix = xav_index_fn(al_nth(int64_t{4}, fent));
    const auto bmap = al_nth(int64_t{2}, ix);
    const auto nb = al_nth(int64_t{3}, ix);
    const auto l2b = al_nth(int64_t{4}, ix);
    const auto llist = al_nth(int64_t{5}, ix);
    const auto has_jtbl = ((xav_list_len(fent) >= int64_t{6}) && al_is_pair(al_nth(int64_t{5}, fent)));
    const auto jmap = [&]() -> AlVal {
      if (al_truthy(has_jtbl)) {
        const auto [jok, _je, jm, _cl] = xav_amir_build_jtbl_map(al_nth(int64_t{5}, fent), l2b, fn_name, AlMap{}, AlMap{});
        if (al_truthy(jok)) {
          return jm;
        } else {
          return AlMap{};
        }
      } else {
        return AlMap{};
      }
    }();
    const auto [ok, msg, in_m] = xav_t2_tok_wl(
      "x64",
      al_list(int64_t{0}),
      al_put(AlMap{}, int64_t{0}, tmap0),
      AlMap{},
      nb,
      bmap,
      imap,
      llist,
      l2b,
      fn_name,
      al_truthy(has_jtbl),
      jmap,
      cdefs,
      rmap,
      pro_sp,
      lbl_to_air,
      al_fx_add(int64_t{128}, al_fx_mul(nb, int64_t{32}))
    );
    if (!al_truthy(ok)) {
      return std::make_tuple(false, msg, {});
    } else {
      return std::make_tuple(true, "OK", xav_t2_snap_blocks(
        "x64",
        int64_t{0},
        nb,
        bmap,
        imap,
        l2b,
        in_m,
        cdefs,
        rmap,
        pro_sp,
        lbl_to_air,
        want_idxs,
        AlMap{}
      ));
    }
  }
}

/// Collect all store instruction indices from `(calls ...)` records into a set for token snapshotting.
// local
[[nodiscard]] AlVal xav_t2_collect_store_idxs(auto recs, auto acc) {
  if (!al_is_pair(recs)) {
    return acc;
  } else {
    const auto rec = al_head(recs);
    return xav_t2_collect_store_idxs(
      al_tail(recs),
      al_if((al_is_pair(rec) && (xav_list_len(rec) >= int64_t{3})), [&]() { return xav_t2_collect_slot_idxs(al_tail(al_tail(al_tail(rec))), acc); }, [&]() { return acc; })
    );
  }
}

/// Helper for xav-t2-collect-store-idxs over one call's slot list `(J AIR-VID MACH-IDX)`.
// local
[[nodiscard]] AlVal xav_t2_collect_slot_idxs(auto slots, auto acc) {
  if (!al_is_pair(slots)) {
    return acc;
  } else {
    const auto s = al_head(slots);
    return xav_t2_collect_slot_idxs(
      al_tail(slots),
      [&]() -> AlVal {
        if (al_is_pair(s) &&
          (xav_list_len(s) == int64_t{3}) &&
          al_truthy(fixnump(al_nth(int64_t{2}, s)))) {
          return al_put(acc, al_nth(int64_t{2}, s), true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Verify one `(CALL-IDX CALLEE M-CALL (J AIR-VID MACH-IDX) ...)` record against `imap`, matched AIR call `ac`, and
/// value-token snapshots `snaps`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_t2_check_one_call(std::string arch, std::string fn_name, auto rec, auto ac, auto imap, int64_t n, int64_t out_bytes, auto pset, auto snaps, auto used_c, auto used_s) {
  if (!(al_is_pair(rec) &&
    (xav_list_len(rec) >= int64_t{3}) &&
    al_truthy(fixnump(al_nth(int64_t{0}, rec))) &&
    al_truthy(fixnump(al_nth(int64_t{2}, rec))))) {
    return std::make_tuple(nullptr, al_cat(fn_name, ": malformed tier2-v1 call record"), used_c, used_s);
  } else {
    const auto cidx = al_nth(int64_t{0}, rec);
    const auto clbl = xav_air_id(al_nth(int64_t{1}, rec));
    const auto mc = al_nth(int64_t{2}, rec);
    const auto slots = al_tail(al_tail(al_tail(rec)));
    const auto cins = al_if(((cidx >= int64_t{0}) && (cidx < n)), [&]() { return al_vec_ref(imap, cidx); }, [&]() { return nullptr; });
    const auto mir_tgt = [&]() -> AlVal {
      if (al_equal(arch, "a64") &&
        al_is_pair(cins) &&
        al_eq(al_head(cins), al_sym("bl")) &&
        al_is_pair(al_tail(cins))) {
        return xav_air_id(al_nth(int64_t{1}, cins));
      } else if ((!(al_equal(arch, "a64"))) &&
        al_is_pair(cins) &&
        al_equal(al_head(cins), int64_t{9}) &&
        al_is_pair(al_tail(cins))) {
        return xav_air_id(al_nth(int64_t{1}, cins));
      } else {
        return nullptr;
      }
    }();
    if ((cidx < int64_t{0}) || (cidx >= n)) {
      return std::make_tuple(nullptr, al_cat(fn_name, ": tier2-v1 call index out of bounds"), used_c, used_s);
    } else if (al_has(used_c, cidx)) {
      return std::make_tuple(nullptr, al_cat(fn_name, "@", al_str(cidx), ": duplicate tier2-v1 call record"), used_c, used_s);
    } else if (al_is_null(mir_tgt)) {
      return std::make_tuple(nullptr, al_cat(fn_name, "@", al_str(cidx), ": tier2-v1 call index is not a direct call"), used_c, used_s);
    } else if (!(al_equal(clbl, mir_tgt))) {
      return std::make_tuple(nullptr, al_cat(fn_name, "@", al_str(cidx), ": tier2-v1 callee '", clbl, "' disagrees with MIR target '", mir_tgt, "'"), used_c, used_s);
    } else if ((!al_is_null(ac)) && (!(mc == al_nth(int64_t{1}, ac)))) {
      return std::make_tuple(nullptr, al_cat(fn_name, "@", al_str(cidx), ": tier2-v1 M-CALL (", al_str(mc), ") disagrees with AIR-L layout (", al_str(al_nth(int64_t{1}, ac)), ")"), used_c, used_s);
    } else if ((mc <= int64_t{0}) ||
      (al_fx_mul(mc, int64_t{8}) > out_bytes) ||
      (!(xav_list_len(slots) == mc))) {
      return std::make_tuple(nullptr, al_cat(fn_name, "@", al_str(cidx), ": tier2-v1 call slot count mismatch or exceeds OUT-BYTES"), used_c, used_s);
    } else {
      const auto [ok, msg, used_s1] = xav_t2_check_call_slots(
        arch,
        fn_name,
        slots,
        cidx,
        mc,
        al_if(al_is_null(ac), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, ac); }),
        imap,
        pset,
        snaps,
        AlMap{},
        AlMap{},
        used_s
      );
      return std::make_tuple(ok, msg, al_put(used_c, cidx, true), used_s1);
    }
  }
}

/// Verify every `(J AIR-VID MACH-IDX)` slot of a Tier-2 call record, including full AIR-VID value-token checks.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_t2_check_call_slots(std::string arch, std::string fn_name, auto slots, int64_t cidx, int64_t mc, auto svmap, auto imap, auto air_toks, auto snaps, auto seen, auto tok_vids, auto used) {
  if (!al_is_pair(slots)) {
    return std::make_tuple(true, "OK", used);
  } else {
    const auto s = al_head(slots);
    if (!(al_is_pair(s) &&
      (xav_list_len(s) == int64_t{3}) &&
      al_truthy(fixnump(al_nth(int64_t{0}, s))) &&
      al_truthy(fixnump(al_nth(int64_t{2}, s))))) {
      return std::make_tuple(nullptr, al_cat(fn_name, ": malformed tier2-v1 call slot entry (expected (J AIR-VID MACH-IDX))"), used);
    } else {
      const auto j = al_nth(int64_t{0}, s);
      const auto vid = xav_air_id(al_nth(int64_t{1}, s));
      const auto sidx = al_nth(int64_t{2}, s);
      const auto exp_vid = al_if(((!al_is_null(svmap)) && al_has(svmap, j)), [&]() { return al_get(svmap, j); }, [&]() { return nullptr; });
      const auto src_p = al_if(((sidx >= int64_t{0}) && (sidx < cidx)), [&]() { return xav_t2_out_store_src(arch, al_vec_ref(imap, sidx), j); }, [&]() { return nullptr; });
      const auto tmap = al_if(al_has(snaps, sidx), [&]() { return al_get(snaps, sidx); }, [&]() { return AlMap{}; });
      const auto sk = al_if(al_is_null(src_p), [&]() { return ""; }, [&]() { return al_cat((al_equal(al_head(src_p), "fp") ? "f:" : "g:"), al_str(al_tail(src_p))); });
      const auto tok = al_if(((al_len(sk) > int64_t{0}) && al_has(tmap, sk)), [&]() { return al_get(tmap, sk); }, [&]() { return nullptr; });
      const auto exp_tok = al_if(al_has(air_toks, vid), [&]() { return al_get(air_toks, vid); }, [&]() { return nullptr; });
      if ((j < int64_t{0}) || (j >= mc)) {
        return std::make_tuple(nullptr, al_cat(fn_name, ": tier2-v1 call slot index out of range: ", al_str(j)), used);
      } else if (al_has(seen, j)) {
        return std::make_tuple(nullptr, al_cat(fn_name, ": duplicate Tier-2 store to out slot ", al_str(j)), used);
      } else if (al_is_str(exp_vid) && (!(al_equal(vid, exp_vid)))) {
        return std::make_tuple(nullptr, al_cat(fn_name, "@", al_str(cidx), ": slot ", al_str(j), " AIR-VID '", vid, "' disagrees with AIR-L arg '", exp_vid, "'"), used);
      } else if ((sidx < int64_t{0}) || (sidx >= cidx)) {
        return std::make_tuple(nullptr, al_cat(fn_name, ": Tier-2 store not before its call"), used);
      } else if (al_is_null(src_p)) {
        return std::make_tuple(nullptr, al_cat(fn_name, "@", al_str(sidx), ": instruction is not a Tier-2 store to [sp + 8*J]"), used);
      } else if (!(xav_t2_no_bar_p(arch, imap, al_fx_add(sidx, int64_t{1}), cidx))) {
        return std::make_tuple(nullptr, al_cat(fn_name, "@", al_str(sidx), ": sp change or control transfer between Tier-2 store and call"), used);
      } else if (!al_is_str(exp_tok)) {
        return std::make_tuple(nullptr, al_cat(fn_name, "@", al_str(sidx), ": Tier-2 out slot ", al_str(j), " has unmodeled AIR value '", vid, "'"), used);
      } else if (!(xav_t2_tok_match_p(tok, exp_tok))) {
        return std::make_tuple(nullptr, al_cat(fn_name, "@", al_str(sidx), ": Tier-2 out slot ", al_str(j), " stores token '", al_if(al_is_str(tok), [&]() { return tok; }, [&]() { return "<undef>"; }), "', expected '", exp_tok, "' for '", vid, "'"), used);
      } else {
        return xav_t2_check_call_slots(
          arch,
          fn_name,
          al_tail(slots),
          cidx,
          mc,
          svmap,
          imap,
          air_toks,
          snaps,
          al_put(seen, j, true),
          tok_vids,
          al_put(used, sidx, true)
        );
      }
    }
  }
}

/// Verify all `(calls ...)` records against derived `air-calls` (1-to-1) and reject any stray `[sp + 8*J]` store.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xav_t2_check_calls(std::string arch, std::string fn_name, auto cs, auto air_calls, int64_t out_bytes, int64_t tot_bytes, auto imap, auto pset, auto snaps) {
  if (!(al_is_pair(cs) && al_equal(xav_air_id(al_head(cs)), "calls"))) {
    return std::make_tuple(nullptr, al_cat(fn_name, ": malformed tier2-v1 calls clause"));
  } else {
    const auto recs = al_tail(cs);
    const auto n = al_len(imap);
    const auto exp_cnt = xav_list_len(air_calls);
    if ((out_bytes > int64_t{0}) && (tot_bytes < out_bytes)) {
      return std::make_tuple(nullptr, al_cat(fn_name, ": frame tot-bytes smaller than Tier-2 OUT-BYTES"));
    } else if (!(xav_list_len(recs) == exp_cnt)) {
      return std::make_tuple(nullptr, al_cat(fn_name, ": tier2-v1 calls count (", al_str(xav_list_len(recs)), ") disagrees with derived AIR-L Tier-2 call count (", al_str(exp_cnt), ")"));
    } else {
      const auto [ok, msg, _uc, used] = xav_t2_check_calls_loop(
        arch,
        fn_name,
        recs,
        air_calls,
        imap,
        n,
        out_bytes,
        pset,
        snaps,
        AlMap{},
        AlMap{}
      );
      if (!al_truthy(ok)) {
        return std::make_tuple(nullptr, msg);
      } else {
        return xav_t2_check_no_stray_out_stores(arch, fn_name, imap, int64_t{0}, n, out_bytes, used);
      }
    }
  }
}

/// Tail loop checking each `(calls ...)` record in `recs` paired with its derived AIR-L call spec `acs`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_t2_check_calls_loop(std::string arch, std::string fn_name, auto recs, auto acs, auto imap, int64_t n, int64_t out_bytes, auto pset, auto snaps, auto uc, auto us) {
  if (!al_is_pair(recs)) {
    return std::make_tuple(true, "OK", uc, us);
  } else {
    const auto ac = al_if(al_is_pair(acs), [&]() { return al_head(acs); }, [&]() { return nullptr; });
    const auto [ok, msg, uc1, us1] = xav_t2_check_one_call(
      arch,
      fn_name,
      al_head(recs),
      ac,
      imap,
      n,
      out_bytes,
      pset,
      snaps,
      uc,
      us
    );
    if (!al_truthy(ok)) {
      return std::make_tuple(nullptr, msg, uc1, us1);
    } else {
      return xav_t2_check_calls_loop(
        arch,
        fn_name,
        al_tail(recs),
        al_if(al_is_pair(acs), [&]() { return al_tail(acs); }, [&]() { return nullptr; }),
        imap,
        n,
        out_bytes,
        pset,
        snaps,
        uc1,
        us1
      );
    }
  }
}

/// Reject any `[sp + disp]` overlapping `[0, out-bytes)` store at base `sp` depth not covered by `used` (ignoring
/// AArch64 temporary `(sub-i 31 31 16) (str-x 16 31 0)` scratch spills).
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xav_t2_check_no_stray_out_stores(std::string arch, std::string fn_name, auto imap, int64_t i, int64_t n, int64_t out_bytes, auto used) {
  if ((out_bytes <= int64_t{0}) || (i >= n)) {
    return std::make_tuple(true, "OK");
  } else if (al_has(used, i)) {
    return xav_t2_check_no_stray_out_stores(
      arch,
      fn_name,
      imap,
      al_fx_add(i, int64_t{1}),
      n,
      out_bytes,
      used
    );
  } else {
    const auto ins = al_vec_ref(imap, i);
    const auto prev = al_if((i > int64_t{0}), [&]() { return al_vec_ref(imap, al_fx_sub(i, int64_t{1})); }, [&]() { return nullptr; });
    const auto a64_tmp_spill = (al_equal(arch, "a64") &&
      al_equal(ins, sexp(al_sym("str-x"), int64_t{16}, int64_t{31}, int64_t{0})) &&
      al_equal(prev, sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16})));
    const auto hit = [&]() -> AlVal {
      if (al_truthy(a64_tmp_spill) || (!al_is_pair(ins))) {
        return nullptr;
      } else if (al_equal(arch, "a64")) {
        const auto [is_st, base, lo, hi] = xav_t2_a64_store_span(ins);
        return al_and(
          is_st,
          [&]() -> AlVal {
            return ((base == int64_t{31}) && (lo < out_bytes) && (hi > int64_t{0}));
          }
        );
      } else {
        const auto [mk, base, disp, w] = xav_amir_mem_info(ins);
        return (((mk == int64_t{3}) || (mk == int64_t{4}) || (mk == int64_t{5})) &&
          (base == int64_t{4}) &&
          (disp < out_bytes) &&
          (al_fx_add(disp, w) > int64_t{0}));
      }
    }();
    if (al_truthy(hit)) {
      return std::make_tuple(nullptr, al_cat(fn_name, "@", al_str(i), ": stray store into Tier-2 outgoing stack area"));
    } else {
      return xav_t2_check_no_stray_out_stores(
        arch,
        fn_name,
        imap,
        al_fx_add(i, int64_t{1}),
        n,
        out_bytes,
        used
      );
    }
  }
}

/// True when `imap` contains at least one call instruction (`bl`/`blr` on a64, op `9`/`59` on x64).
// local
[[nodiscard]] bool xav_t2_has_any_call_p(std::string arch, auto imap, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else {
    const auto ins = al_vec_ref(imap, i);
    if (al_truthy([&]() -> AlVal {
      if (al_equal(arch, "a64")) {
        return (al_is_pair(ins) &&
          (al_eq(al_head(ins), al_sym("bl")) || al_eq(al_head(ins), al_sym("blr"))));
      } else {
        return (al_is_pair(ins) &&
          (al_equal(al_head(ins), int64_t{9}) || al_equal(al_head(ins), int64_t{59})));
      }
    }())) {
      return true;
    } else {
      return xav_t2_has_any_call_p(arch, imap, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Reject any TC `mv-count` (216), `mv-roots` (232..263), non-zero `mv-marker` (224), or zero `mv-marker` clear in a
/// call-free `raw-mv` function (where no dynamic MV call exists).
// local
[[nodiscard]] AlVal xav_t2_check_raw_mv_no_tc(std::string arch, std::string fn_name, auto imap, int64_t i, int64_t n) {
  const auto has_call = xav_t2_has_any_call_p(arch, imap, int64_t{0}, n);
  return xav_t2_check_raw_mv_no_tc_loop(arch, fn_name, imap, i, n, al_truthy(has_call));
}

/// Tail loop of xav-t2-check-raw-mv-no-tc.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xav_t2_check_raw_mv_no_tc_loop(std::string arch, std::string fn_name, auto imap, int64_t i, int64_t n, bool has_call) {
  if (i >= n) {
    return std::make_tuple(true, "OK");
  } else {
    const auto ins = al_vec_ref(imap, i);
    const auto hit = [&]() -> AlVal {
      if (!al_is_pair(ins)) {
        return nullptr;
      } else if (al_equal(arch, "a64")) {
        const auto [is_st, base, lo, hi] = xav_t2_a64_store_span(ins);
        if (al_truthy(is_st) && (base == int64_t{28}) && (lo < int64_t{264}) && (hi > int64_t{216})) {
          return (!(has_call &&
            (al_eq(al_head(ins), al_sym("str-x")) || al_eq(al_head(ins), al_sym("stur-x"))) &&
            al_equal(al_nth(int64_t{1}, ins), int64_t{31}) &&
            (lo == int64_t{224})));
        } else {
          return nullptr;
        }
      } else if (al_equal(al_head(ins), int64_t{71}) &&
        (xav_list_len(ins) >= int64_t{3}) &&
        al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
        (al_nth(int64_t{1}, ins) < int64_t{264}) &&
        (al_fx_add(al_nth(int64_t{1}, ins), int64_t{8}) > int64_t{216})) {
        const auto off = al_nth(int64_t{1}, ins);
        const auto reg = al_nth(int64_t{2}, ins);
        const auto prev = al_if((i > int64_t{0}), [&]() { return al_vec_ref(imap, al_fx_sub(i, int64_t{1})); }, [&]() { return nullptr; });
        const auto zero_clr = al_and(
          has_call,
          [&]() -> AlVal {
            return ((off == int64_t{224}) && al_equal(prev, al_list(int64_t{163}, reg, reg)));
          }
        );
        return (!al_truthy(zero_clr));
      } else if (al_equal(al_head(ins), int64_t{150}) &&
        (xav_list_len(ins) >= int64_t{3}) &&
        al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
        (al_nth(int64_t{1}, ins) < int64_t{264}) &&
        (al_fx_add(al_nth(int64_t{1}, ins), int64_t{8}) > int64_t{216})) {
        return (!(has_call &&
          (al_nth(int64_t{1}, ins) == int64_t{224}) &&
          al_equal(al_nth(int64_t{2}, ins), int64_t{0})));
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(hit)) {
      return std::make_tuple(nullptr, al_cat(fn_name, "@", al_str(i), ": raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263)"));
    } else {
      return xav_t2_check_raw_mv_no_tc_loop(
        arch,
        fn_name,
        imap,
        al_fx_add(i, int64_t{1}),
        n,
        has_call
      );
    }
  }
}

/// True when AIR-L function `afn` requires Tier-2 or `raw-mv` evidence.
// local
[[nodiscard]] bool xav_t2_air_fn_needs_ev_p(std::string arch, auto afn) {
  if (al_is_null(afn)) {
    return false;
  } else {
    const auto parts = xav_t2_air_fn_parts(afn);
    if (al_is_null(parts)) {
      return false;
    } else {
      const auto attrs = al_nth(int64_t{2}, parts);
      const auto acalls = xav_t2_scan_air_calls(arch, al_nth(int64_t{3}, parts), nullptr, int64_t{0}, false);
      return (xav_t2_conv_has_p(attrs, "raw-f64-v2") ||
        xav_t2_conv_has_p(attrs, "raw-mv") ||
        al_is_pair(al_nth(int64_t{0}, acalls)) ||
        al_truthy(al_nth(int64_t{2}, acalls)));
    }
  }
}

/// Core Tier-2 + raw-mv verifier for one bound MIR entry `fent` against its bound AIR-L function `afn`.
// local
[[nodiscard]] std::tuple<bool, std::string> xav_tier2_verify_bound(std::string arch, std::vector<AlVal> fent, auto imap, auto afn, bool v2_p, bool has_lmod, auto lbl_to_air) {
  const auto flen = xav_list_len(fent);
  const auto fn_name = al_if((al_is_pair(fent) && al_is_str(al_nth(int64_t{0}, fent))), [&]() { return al_nth(int64_t{0}, fent); }, [&]() { return "?"; });
  const auto tot_bytes = al_if((al_is_pair(fent) && (flen >= int64_t{3}) && al_truthy(fixnump(al_nth(int64_t{2}, fent)))), [&]() { return al_nth(int64_t{2}, fent); }, [&]() { return int64_t{0}; });
  const auto need_t2 = al_or(
    al_and(v2_p, [&]() -> AlVal { return has_lmod; }),
    [&]() -> AlVal {
      return xav_t2_air_fn_needs_ev_p(arch, afn);
    }
  );
  if ((flen < int64_t{7}) && al_truthy(need_t2)) {
    return std::make_tuple(false, al_cat(fn_name, ": missing required (ev 1 (tier2-v1 ...)) evidence"));
  } else if (flen < int64_t{7}) {
    return std::make_tuple(true, "OK");
  } else {
    const auto t2 = xav_t2_find_section(al_nth(int64_t{6}, fent));
    if (al_is_null(t2) && (!al_truthy(need_t2))) {
      return std::make_tuple(true, "OK");
    } else if (al_is_null(t2)) {
      return std::make_tuple(false, al_cat(fn_name, ": (ev 1 ...) evidence missing required (tier2-v1 ...) section"));
    } else if (!(xav_list_len(t2) == int64_t{7})) {
      return std::make_tuple(false, al_cat(fn_name, ": malformed (tier2-v1 ...) section (expected 7 elements)"));
    } else {
      const auto sig = al_nth(int64_t{1}, t2);
      const auto lay_cl = al_nth(int64_t{2}, t2);
      const auto m_in = al_nth(int64_t{3}, t2);
      const auto out_b = al_nth(int64_t{4}, t2);
      const auto ec = al_nth(int64_t{5}, t2);
      const auto cs = al_nth(int64_t{6}, t2);
      const auto sig_ok = (al_is_pair(sig) &&
        (xav_list_len(sig) == int64_t{4}) &&
        al_equal(xav_air_id(al_head(sig)), "sig") &&
        al_is_pair(al_nth(int64_t{1}, sig)) &&
        al_equal(xav_air_id(al_head(al_nth(int64_t{1}, sig))), "params") &&
        al_is_pair(al_nth(int64_t{2}, sig)) &&
        al_equal(xav_air_id(al_head(al_nth(int64_t{2}, sig))), "rets"));
      const auto lay_ok = al_and(
        al_is_pair(lay_cl),
        [&]() -> AlVal {
          return al_and(
            al_equal(xav_air_id(al_head(lay_cl)), "layout"),
            [&]() -> AlVal {
              return al_and(fixnump(m_in), [&]() -> AlVal { return fixnump(out_b); });
            }
          );
        }
      );
      if (!(al_truthy(sig_ok) && al_truthy(lay_ok))) {
        return std::make_tuple(false, al_cat(fn_name, ": malformed tier2-v1 sig/layout header"));
      } else if (al_is_null(afn)) {
        const auto sig_conv = al_nth(int64_t{3}, sig);
        if ((!has_lmod) &&
          al_equal(xav_air_id(sig_conv), "legacy") &&
          (m_in == int64_t{0}) &&
          (out_b == int64_t{0})) {
          const auto recomp = xav_t2_recompute_layout(arch, sig_conv, al_tail(al_nth(int64_t{1}, sig)));
          if (xav_t2_layout_eq_p(al_tail(lay_cl), al_head(recomp))) {
            return std::make_tuple(true, "OK");
          } else {
            return std::make_tuple(false, al_cat(fn_name, ": tier2-v1 layout disagrees with recomputed signature layout"));
          }
        } else {
          return std::make_tuple(false, al_cat(fn_name, ": tier2-v1 evidence requires a bound AIR-L function"));
        }
      } else {
        const auto parts = xav_t2_air_fn_parts(afn);
        const auto air_preps = al_nth(int64_t{0}, parts);
        const auto air_rreps = al_nth(int64_t{1}, parts);
        const auto air_conv = xav_t2_air_conv(al_nth(int64_t{2}, parts));
        const auto air_blks = al_nth(int64_t{3}, parts);
        const auto sig_preps = al_tail(al_nth(int64_t{1}, sig));
        const auto sig_rreps = al_tail(al_nth(int64_t{2}, sig));
        const auto sig_conv = al_nth(int64_t{3}, sig);
        const auto recomp = xav_t2_recompute_layout(arch, air_conv, air_preps);
        const auto exp_rows = al_head(recomp);
        const auto exp_min = al_tail(recomp);
        const auto acalls = xav_t2_scan_air_calls(arch, air_blks, nullptr, int64_t{0}, false);
        const auto air_call_list = al_nth(int64_t{0}, acalls);
        const auto exp_ob = xav_t2_bytes(al_nth(int64_t{1}, acalls));
        const auto pinfo = [&]() -> AlVal {
          if (exp_min == int64_t{0}) {
            return nullptr;
          } else {
            return xav_t2_in_param_info(
              al_nth(int64_t{2}, afn),
              exp_rows,
              air_blks,
              AlMap{},
              AlMap{},
              int64_t{0}
            );
          }
        }();
        const auto slot_m = al_if(al_is_null(pinfo), [&]() { return AlMap{}; }, [&]() { return al_nth(int64_t{0}, pinfo); });
        const auto live_in = al_if(al_is_null(pinfo), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{2}, pinfo); });
        if (!(xav_t2_reps_eq_p(sig_preps, air_preps) &&
          xav_t2_reps_eq_p(sig_rreps, air_rreps) &&
          xav_t2_conv_eq_p(sig_conv, air_conv))) {
          return std::make_tuple(false, al_cat(fn_name, ": tier2-v1 sig disagrees with bound AIR-L function header"));
        } else if (!(xav_t2_layout_eq_p(al_tail(lay_cl), exp_rows))) {
          return std::make_tuple(false, al_cat(fn_name, ": tier2-v1 layout disagrees with recomputed signature layout"));
        } else if (!(m_in == exp_min)) {
          return std::make_tuple(false, al_cat(fn_name, ": tier2-v1 M-IN disagrees with recomputed layout"));
        } else if (al_truthy(al_nth(int64_t{2}, acalls))) {
          return std::make_tuple(false, al_cat(fn_name, ": forbidden Tier-2 tailcall in AIR-L"));
        } else if (!(out_b == exp_ob)) {
          return std::make_tuple(false, al_cat(fn_name, ": tier2-v1 OUT-BYTES disagrees with derived AIR-L Tier-2 calls"));
        } else {
          const auto raw_mv_p = xav_t2_conv_has_p(air_conv, "raw-mv");
          const auto need_imap = al_or(
            (m_in > int64_t{0}),
            [&]() -> AlVal {
              return al_or(
                (out_b > int64_t{0}),
                [&]() -> AlVal {
                  return al_or(
                    al_is_pair(air_call_list),
                    [&]() -> AlVal {
                      return al_or(
                        raw_mv_p,
                        [&]() -> AlVal {
                          return al_or(
                            (al_is_pair(cs) && al_is_pair(al_tail(cs))),
                            [&]() -> AlVal {
                              return (al_is_pair(ec) && xav_t2_at_least_p(ec, int64_t{4}));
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
          const auto imap1 = [&]() -> AlVal {
            if (!al_truthy(need_imap)) {
              return std::vector<AlVal>{};
            } else if (al_is_vec(imap)) {
              return imap;
            } else {
              const auto ins = al_if((al_is_pair(fent) && (flen >= int64_t{5})), [&]() { return al_nth(int64_t{4}, fent); }, [&]() { return nullptr; });
              if (al_is_pair(ins)) {
                return xav_t2_list_to_vec(ins);
              } else {
                return std::vector<AlVal>{};
              }
            }
          }();
          const auto [ok1, msg1, cdefs] = xav_t2_check_entry(arch, fn_name, ec, m_in, live_in, slot_m, imap1);
          if (!al_truthy(ok1)) {
            return std::make_tuple(false, msg1);
          } else {
            const auto want_s = al_if((al_is_pair(cs) && al_is_pair(al_tail(cs)) && al_equal(xav_air_id(al_head(cs)), "calls")), [&]() { return xav_t2_collect_store_idxs(al_tail(cs), AlMap{}); }, [&]() { return AlMap{}; });
            const auto has_ws = (al_len(want_s) > int64_t{0});
            const auto rmap = al_if(al_truthy(has_ws), [&]() { return xav_t2_rodata_map(al_nth(int64_t{6}, fent)); }, [&]() { return AlMap{}; });
            const auto pro_sp = [&]() -> AlVal {
              if (!al_truthy(has_ws)) {
                return nullptr;
              } else {
                return xav_t2_prove_frame_sp(
                  arch,
                  imap1,
                  int64_t{0},
                  al_len(imap1),
                  nullptr,
                  nullptr,
                  true,
                  false
                );
              }
            }();
            const auto tmap0 = [&]() -> AlVal {
              if (!al_truthy(has_ws)) {
                return AlMap{};
              } else {
                return xav_t2_seed_entry_tokens(
                  arch,
                  al_nth(int64_t{2}, afn),
                  exp_rows,
                  al_put(al_put(AlMap{}, "hclean", "1"), "f64clean", "1")
                );
              }
            }();
            const auto [ok_s, msg_s, snaps] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
              if (!al_truthy(has_ws)) {
                return std::make_tuple(true, "OK", AlMap{});
              } else {
                return xav_t2_run_tokens_cfg(
                  arch,
                  fn_name,
                  fent,
                  imap1,
                  cdefs,
                  rmap,
                  pro_sp,
                  lbl_to_air,
                  want_s,
                  tmap0
                );
              }
            }();
            if (!al_truthy(ok_s)) {
              return std::make_tuple(false, msg_s);
            } else {
              const auto air_toks = al_if(al_is_pair(air_call_list), [&]() { return xav_t2_build_air_tokens(al_nth(int64_t{2}, afn), air_blks); }, [&]() { return AlMap{}; });
              const auto [ok2, msg2] = xav_t2_check_calls(
                arch,
                fn_name,
                cs,
                air_call_list,
                out_b,
                tot_bytes,
                imap1,
                air_toks,
                snaps
              );
              if (!al_truthy(ok2)) {
                return std::make_tuple(false, msg2);
              } else if (al_truthy(raw_mv_p)) {
                return xav_t2_check_raw_mv_no_tc(arch, fn_name, imap1, int64_t{0}, al_len(imap1));
              } else {
                return std::make_tuple(true, "OK");
              }
            }
          }
        }
      }
    }
  }
}

/// Fill mutable `!vec` `v` from index `i` with elements of list `xs` in O(N) in place.
// local
// !unique: v: (!vec any)
[[nodiscard]] std::vector<AlVal> xav_t2_fill_vec(auto xs, std::vector<AlVal> v, int64_t i) {
  if (!al_is_pair(xs)) {
    return v;
  } else {
    return xav_t2_fill_vec(al_tail(xs), al_put(v, i, al_head(xs)), al_fx_add(i, int64_t{1}));
  }
}

/// Convert proper list `xs` into a vector of the same elements in O(N).
// local
[[nodiscard]] std::vector<AlVal> xav_t2_list_to_vec(auto xs) {
  const auto n = xav_list_len(xs);
  if (n <= int64_t{0}) {
    return std::vector<AlVal>{};
  } else {
    return xav_t2_fill_vec(xs, al_vec_make(n, nullptr), int64_t{0});
  }
}

/// Count leading GPR `val` return lanes in `rreps` (ignoring `f64` lanes, stopping at any non-`val` GPR like `i64`).
// local
[[nodiscard]] int64_t xav_t2_raw_mv_val_prefix(auto rreps, int64_t acc) {
  if (!al_is_pair(rreps)) {
    return acc;
  } else {
    const auto id = xav_air_id(al_head(rreps));
    if (al_equal(id, "f64") || al_equal(id, "f32")) {
      return xav_t2_raw_mv_val_prefix(al_tail(rreps), acc);
    } else if (al_equal(id, "val")) {
      return xav_t2_raw_mv_val_prefix(al_tail(rreps), al_fx_add(acc, int64_t{1}));
    } else {
      return acc;
    }
  }
}

/// Bitmask of the first `nv` x86-64 GPR return registers (`rax=0, rdx=2, rcx=1, r8=8`).
// local
[[nodiscard]] int64_t xav_t2_x64_ret_mask(int64_t nv) {
  if (nv <= int64_t{0}) {
    return int64_t{0};
  } else if (nv == int64_t{1}) {
    return int64_t{1};
  } else if (nv == int64_t{2}) {
    return int64_t{5};
  } else if (nv == int64_t{3}) {
    return int64_t{7};
  } else {
    return int64_t{263};
  }
}

/// Bitmask of incoming x86-64 GPR argument registers for `ng` GPR parameters (`rdi=7, rsi=6, rdx=2, rcx=1, r8=8, r9=9`).
// local
[[nodiscard]] int64_t xav_t2_x64_entry_gpr_mask(auto preps, int64_t gi, int64_t acc) {
  if ((!al_is_pair(preps)) || (gi >= int64_t{6})) {
    return acc;
  } else if (xav_t2_rep_fp_p(al_head(preps)) || xav_t2_rep_simd_p(al_head(preps))) {
    return xav_t2_x64_entry_gpr_mask(al_tail(preps), gi, acc);
  } else {
    return xav_t2_x64_entry_gpr_mask(
      al_tail(preps),
      al_fx_add(gi, int64_t{1}),
      (acc | al_shl(int64_t{1}, xav_t2_x64_gpr_arg(gi)))
    );
  }
}

/// Intersect two frame-slot sets (`disp -> t`).
// local
[[nodiscard]] AlVal xav_t2_set_inter(auto ks, auto a, auto b, auto acc) {
  if (!al_is_pair(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return xav_t2_set_inter(
      al_tail(ks),
      a,
      b,
      al_if(al_has(b, k), [&]() { return al_put(acc, k, true); }, [&]() { return acc; })
    );
  }
}

/// Update must-defined GPR bitmask `defs` across x86-64 direct call `(9 tgt)` using `cand`, `mvmin`, and `(rax-only . cca-set)`.
// local
[[nodiscard]] int64_t xav_t2_x64_call_defs(auto tgt, int64_t defs, auto cand, auto mvmin, auto rt_p) {
  if (al_equal(tgt, "rt_x64_wr_slow")) {
    return (defs & int64_t{63487});
  } else if (al_is_str(tgt) && al_has(al_head(rt_p), tgt)) {
    return (defs | int64_t{1});
  } else if (al_is_str(tgt) && al_has(al_tail(rt_p), tgt)) {
    return ((defs & int64_t{65465}) | int64_t{1});
  } else if (al_is_str(tgt) && al_truthy(xav_str_ends_with_p(tgt, "$f64"))) {
    return (defs & int64_t{61480});
  } else {
    const auto ntgt = al_if(al_is_str(tgt), [&]() { return xav_norm_callee_fn(tgt); }, [&]() { return nullptr; });
    const auto c1 = al_if((al_is_str(ntgt) && al_has(cand, ntgt)), [&]() { return al_get(cand, ntgt); }, [&]() { return int64_t{1}; });
    const auto c2 = al_if((al_is_str(ntgt) && al_has(mvmin, ntgt)), [&]() { return al_get(mvmin, ntgt); }, [&]() { return int64_t{1}; });
    const auto cnv = al_if((c1 > c2), [&]() { return c1; }, [&]() { return c2; });
    return ((defs & int64_t{61480}) | xav_t2_x64_ret_mask(cnv));
  }
}

/// Step must-defined GPR bitmask `defs` and must-written `[rbp+disp]` frame-slot set `slots` through x86-64 basic
/// block `[i, end)` under candidate `raw-mv` map `cand` and already-verified `mvmin`. Returns `(values ok out-defs out-slots)`.
// local
[[nodiscard]] std::tuple<bool, int64_t, AlMap> xav_t2_cfg_blk_step(auto imap, int64_t i, int64_t end, int64_t need, int64_t defs, auto slots, auto cand, auto mvmin, auto rt_p) {
  if (i >= end) {
    return std::make_tuple(true, defs, al_narrow<AlMap>(slots));
  } else {
    const auto ins = al_vec_ref(imap, i);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return int64_t{-1}; });
    if (al_equal(op, int64_t{21})) {
      if ((defs & need) == need) {
        return xav_t2_cfg_blk_step(
          imap,
          al_fx_add(i, int64_t{1}),
          end,
          need,
          defs,
          slots,
          cand,
          mvmin,
          rt_p
        );
      } else {
        return std::make_tuple(false, defs, al_narrow<AlMap>(slots));
      }
    } else if (al_equal(op, int64_t{9})) {
      const auto tgt = al_if((al_is_pair(al_tail(ins)) && al_is_str(al_nth(int64_t{1}, ins))), [&]() { return al_nth(int64_t{1}, ins); }, [&]() { return nullptr; });
      const auto d1 = xav_t2_x64_call_defs(tgt, defs, cand, mvmin, rt_p);
      return xav_t2_cfg_blk_step(
        imap,
        al_fx_add(i, int64_t{1}),
        end,
        need,
        d1,
        slots,
        cand,
        mvmin,
        rt_p
      );
    } else if (al_equal(op, int64_t{59})) {
      return xav_t2_cfg_blk_step(
        imap,
        al_fx_add(i, int64_t{1}),
        end,
        need,
        ((defs & int64_t{61480}) | int64_t{1}),
        slots,
        cand,
        mvmin,
        rt_p
      );
    } else if (al_equal(op, int64_t{141}) &&
      (xav_list_len(ins) >= int64_t{2}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      (i > int64_t{0}) &&
      al_truthy([&]() -> AlVal {
        const auto prev = al_vec_ref(imap, al_fx_sub(i, int64_t{1}));
        return (al_is_pair(prev) &&
          al_equal(al_head(prev), int64_t{140}) &&
          (xav_list_len(prev) >= int64_t{3}) &&
          al_equal(al_nth(int64_t{2}, prev), al_nth(int64_t{1}, ins)));
      }())) {
      const auto dst = al_nth(int64_t{1}, ins);
      const auto d1 = (defs | al_shl(int64_t{1}, dst));
      return xav_t2_cfg_blk_step(
        imap,
        al_fx_add(i, int64_t{1}),
        end,
        need,
        d1,
        al_if((dst == int64_t{5}), [&]() { return AlMap{}; }, [&]() { return slots; }),
        cand,
        mvmin,
        rt_p
      );
    } else if (al_equal(op, int64_t{76}) &&
      (xav_list_len(ins) >= int64_t{4}) &&
      al_equal(al_nth(int64_t{1}, ins), "le") &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{3}, ins))) &&
      (i > int64_t{0})) {
      const auto dst = al_nth(int64_t{2}, ins);
      const auto src = al_nth(int64_t{3}, ins);
      const auto prev = al_vec_ref(imap, al_fx_sub(i, int64_t{1}));
      const auto mv_k = [&]() -> AlVal {
        if (dst == int64_t{2}) {
          return int64_t{1};
        } else if (dst == int64_t{1}) {
          return int64_t{2};
        } else if (dst == int64_t{8}) {
          return int64_t{3};
        } else {
          return int64_t{-1};
        }
      }();
      const auto mv_cmov = ((mv_k > int64_t{0}) &&
        al_equal(prev, al_list(int64_t{10}, int64_t{11}, mv_k)) &&
        (!((defs & al_shl(int64_t{1}, src)) == int64_t{0})));
      const auto d1 = al_if(al_truthy(mv_cmov), [&]() { return (defs | al_shl(int64_t{1}, dst)); }, [&]() { return defs; });
      return xav_t2_cfg_blk_step(
        imap,
        al_fx_add(i, int64_t{1}),
        end,
        need,
        d1,
        slots,
        cand,
        mvmin,
        rt_p
      );
    } else if (al_equal(op, int64_t{3}) &&
      (xav_list_len(ins) >= int64_t{4}) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{5}) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins))) &&
      al_truthy(fixnump(al_nth(int64_t{3}, ins)))) {
      const auto disp = al_nth(int64_t{2}, ins);
      const auto src = al_nth(int64_t{3}, ins);
      const auto known = ((defs | int64_t{12304}) & int64_t{65535});
      const auto src_ok = (!((known & al_shl(int64_t{1}, src)) == int64_t{0}));
      const auto s1 = al_if(al_truthy(src_ok), [&]() { return al_put(slots, disp, true); }, [&]() { return al_del(slots, disp); });
      return xav_t2_cfg_blk_step(
        imap,
        al_fx_add(i, int64_t{1}),
        end,
        need,
        defs,
        s1,
        cand,
        mvmin,
        rt_p
      );
    } else if (al_equal(op, int64_t{142}) &&
      (xav_list_len(ins) >= int64_t{4}) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{5}) &&
      al_truthy(fixnump(al_nth(int64_t{2}, ins)))) {
      return xav_t2_cfg_blk_step(
        imap,
        al_fx_add(i, int64_t{1}),
        end,
        need,
        defs,
        al_put(slots, al_nth(int64_t{2}, ins), true),
        cand,
        mvmin,
        rt_p
      );
    } else if (al_equal(op, int64_t{2}) &&
      (xav_list_len(ins) >= int64_t{4}) &&
      al_truthy(fixnump(al_nth(int64_t{1}, ins))) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{5}) &&
      al_truthy(fixnump(al_nth(int64_t{3}, ins)))) {
      const auto dst = al_nth(int64_t{1}, ins);
      const auto disp = al_nth(int64_t{3}, ins);
      const auto bit = al_shl(int64_t{1}, dst);
      const auto d1 = al_if(al_has(slots, disp), [&]() { return (defs | bit); }, [&]() { return (defs & (bit ^ int64_t{65535})); });
      return xav_t2_cfg_blk_step(
        imap,
        al_fx_add(i, int64_t{1}),
        end,
        need,
        d1,
        al_if((dst == int64_t{5}), [&]() { return AlMap{}; }, [&]() { return slots; }),
        cand,
        mvmin,
        rt_p
      );
    } else {
      const auto [rm, wm, _xr, _xw] = xav_amir_rw_masks(ins);
      const auto full_w = (!(al_equal(op, int64_t{76}) ||
        al_equal(op, int64_t{140}) ||
        al_equal(op, int64_t{78}) ||
        al_equal(op, int64_t{139}) ||
        al_equal(op, int64_t{53})));
      const auto rm16 = (rm & int64_t{65535});
      const auto wm16 = (wm & int64_t{65535});
      const auto known = ((defs | int64_t{12304}) & int64_t{65535});
      const auto undef_r = (rm16 & (known ^ int64_t{65535}));
      const auto d1 = [&]() -> AlVal {
        if (al_truthy(full_w) && (undef_r == int64_t{0})) {
          return (defs | wm16);
        } else if (!(undef_r == int64_t{0})) {
          return (defs & (wm16 ^ int64_t{65535}));
        } else {
          return defs;
        }
      }();
      const auto s1 = al_if((!((wm & int64_t{32}) == int64_t{0})), [&]() { return AlMap{}; }, [&]() { return slots; });
      return xav_t2_cfg_blk_step(
        imap,
        al_fx_add(i, int64_t{1}),
        end,
        need,
        d1,
        s1,
        cand,
        mvmin,
        rt_p
      );
    }
  }
}

/// Propagate `(out-defs . out-slots)` to every CFG successor in `succs` using must-def meet, returning `(values in-m wl)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xav_t2_cfg_meet_succs(auto succs, int64_t out_defs, auto out_slots, auto in_m, auto wl) {
  if (!al_is_pair(succs)) {
    return std::make_tuple(in_m, wl);
  } else {
    const auto s = al_head(succs);
    if (!(al_has(in_m, s))) {
      return xav_t2_cfg_meet_succs(
        al_tail(succs),
        out_defs,
        out_slots,
        al_put(in_m, s, al_cons(out_defs, out_slots)),
        al_cons(s, wl)
      );
    } else {
      const auto old = al_get(in_m, s);
      const auto od = al_head(old);
      const auto os = al_tail(old);
      const auto nd = (od & out_defs);
      const auto ns = xav_t2_set_inter(al_map_keys(os), os, out_slots, AlMap{});
      if ((nd == od) && (al_len(ns) == al_len(os))) {
        return xav_t2_cfg_meet_succs(al_tail(succs), out_defs, out_slots, in_m, wl);
      } else {
        return xav_t2_cfg_meet_succs(
          al_tail(succs),
          out_defs,
          out_slots,
          al_put(in_m, s, al_cons(nd, ns)),
          al_cons(s, wl)
        );
      }
    }
  }
}

/// Forward must-def CFG worklist checking that every reachable `ret` defines all bits in `need`.
// local
[[nodiscard]] bool xav_t2_cfg_wl(auto wl, auto in_m, int64_t need, int64_t nb, auto bmap, auto imap, auto llist, auto l2b, std::string fn_name, bool has_jtbl, auto jmap, auto cand, auto mvmin, auto rt_p, int64_t fuel) {
  if (al_is_null(wl)) {
    return true;
  } else if (fuel <= int64_t{0}) {
    return false;
  } else {
    const auto b = al_head(wl);
    const auto br = al_at(bmap, b);
    const auto st0 = al_get(in_m, b);
    const auto [ok, out_d, out_s] = xav_t2_cfg_blk_step(
      imap,
      al_head(br),
      al_tail(br),
      need,
      al_head(st0),
      al_tail(st0),
      cand,
      mvmin,
      rt_p
    );
    if (!al_truthy(ok)) {
      return false;
    } else {
      const auto [succs, _ij, err, _dt] = xav_amir_block_succs(b, nb, bmap, imap, llist, l2b, fn_name, has_jtbl, jmap);
      if (!al_is_null(err)) {
        return false;
      } else {
        const auto [in_m1, wl1] = xav_t2_cfg_meet_succs(succs, out_d, out_s, in_m, al_tail(wl));
        return xav_t2_cfg_wl(
          wl1,
          in_m1,
          need,
          nb,
          bmap,
          imap,
          llist,
          l2b,
          fn_name,
          has_jtbl,
          jmap,
          cand,
          mvmin,
          rt_p,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    }
  }
}

/// Seed every address-taken local label block `(15 dst lbl)` in `imap[i..n)` with zero must-def state `(0 . {})`
/// into `(values in-m wl)` so catch handlers and their post-join successors are checked by `xav-t2-cfg-wl`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xav_t2_seed_x64_addr_blks(auto imap, int64_t i, int64_t n, auto l2b, auto in_m, auto wl) {
  if (i >= n) {
    return std::make_tuple(in_m, wl);
  } else {
    const auto ins = al_vec_ref(imap, i);
    const auto hb = xav_t2_inst_addr_blk("x64", ins, l2b);
    if ((hb >= int64_t{0}) && (!(al_has(in_m, hb)))) {
      return xav_t2_seed_x64_addr_blks(
        imap,
        al_fx_add(i, int64_t{1}),
        n,
        l2b,
        al_put(in_m, hb, al_cons(int64_t{0}, AlMap{})),
        al_cons(hb, wl)
      );
    } else {
      return xav_t2_seed_x64_addr_blks(imap, al_fx_add(i, int64_t{1}), n, l2b, in_m, wl);
    }
  }
}

/// Path-sensitive CFG must-def check for x86-64 MIR entry `fe`: every path to every `ret` must define all `nv` GPR
/// return registers (`rax`, `rdx`, `rcx`, `r8`). Fails closed on missing `icache`, unresolved CFG edges, or fuel limit.
// local
[[nodiscard]] bool xav_t2_x64_ret_paths_ok_p(std::string fn_name, auto fe, int64_t nv, int64_t entry_m, auto icache, auto cand, auto mvmin, auto rt_p) {
  const auto idx_res = al_if(((!al_is_null(icache)) && al_has(icache, fn_name)), [&]() { return al_get(icache, fn_name); }, [&]() { return nullptr; });
  if (al_is_null(idx_res)) {
    return false;
  } else {
    const auto imap = al_nth(int64_t{1}, idx_res);
    const auto bmap = al_nth(int64_t{2}, idx_res);
    const auto nb = al_nth(int64_t{3}, idx_res);
    const auto l2b = al_nth(int64_t{4}, idx_res);
    const auto llist = al_nth(int64_t{5}, idx_res);
    const auto has_jtbl = ((xav_list_len(fe) >= int64_t{6}) && al_is_pair(al_nth(int64_t{5}, fe)));
    const auto jmap = [&]() -> AlVal {
      if (al_truthy(has_jtbl)) {
        const auto [jok, _je, jm, _cl] = xav_amir_build_jtbl_map(al_nth(int64_t{5}, fe), l2b, fn_name, AlMap{}, AlMap{});
        if (al_truthy(jok)) {
          return jm;
        } else {
          return AlMap{};
        }
      } else {
        return AlMap{};
      }
    }();
    const auto need = xav_t2_x64_ret_mask(nv);
    if (nb <= int64_t{0}) {
      return false;
    } else {
      const auto [in_m0, wl0] = xav_t2_seed_x64_addr_blks(
        imap,
        int64_t{0},
        al_len(imap),
        l2b,
        al_put(AlMap{}, int64_t{0}, al_cons(entry_m, AlMap{})),
        al_list(int64_t{0})
      );
      return xav_t2_cfg_wl(
        wl0,
        in_m0,
        need,
        nb,
        bmap,
        imap,
        llist,
        l2b,
        fn_name,
        al_truthy(has_jtbl),
        jmap,
        cand,
        mvmin,
        rt_p,
        al_fx_add(int64_t{64}, al_fx_mul(nb, int64_t{16}))
      );
    }
  }
}

/// Collect candidate `raw-mv` entries from `fents` + bound `lmod` AIR-L headers: `(values cand meta)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xav_t2_seed_mvmin_cands(auto fents, auto pos_afns, auto fmap, auto cand, auto meta) {
  if (!al_is_pair(fents)) {
    return std::make_tuple(cand, meta);
  } else {
    const auto fe = al_head(fents);
    const auto pos_afn = al_if(al_is_pair(pos_afns), [&]() { return al_head(pos_afns); }, [&]() { return nullptr; });
    const auto fn_name = al_if((al_is_pair(fe) && al_is_str(al_nth(int64_t{0}, fe))), [&]() { return al_nth(int64_t{0}, fe); }, [&]() { return nullptr; });
    if (!al_is_str(fn_name)) {
      return xav_t2_seed_mvmin_cands(
        al_tail(fents),
        al_if(al_is_pair(pos_afns), [&]() { return al_tail(pos_afns); }, [&]() { return nullptr; }),
        fmap,
        cand,
        meta
      );
    } else {
      const auto [ok, _msg, afn] = xav_t2_bind_one_air_fn(fe, fn_name, fmap, pos_afn, true);
      const auto parts = al_if((al_truthy(ok) && (!al_is_null(afn))), [&]() { return xav_t2_air_fn_parts(afn); }, [&]() { return nullptr; });
      const auto air_conv = al_if(al_is_null(parts), [&]() { return "legacy"; }, [&]() { return xav_t2_air_conv(al_nth(int64_t{2}, parts)); });
      const auto nv = al_if(((!al_is_null(parts)) && xav_t2_conv_has_p(air_conv, "raw-mv")), [&]() { return xav_t2_raw_mv_val_prefix(al_nth(int64_t{1}, parts), int64_t{0}); }, [&]() { return int64_t{0}; });
      const auto entry_m = al_if(al_is_null(parts), [&]() { return int64_t{12304}; }, [&]() { return (int64_t{12304} | xav_t2_x64_entry_gpr_mask(al_nth(int64_t{0}, parts), int64_t{0}, int64_t{0})); });
      return xav_t2_seed_mvmin_cands(
        al_tail(fents),
        al_if(al_is_pair(pos_afns), [&]() { return al_tail(pos_afns); }, [&]() { return nullptr; }),
        fmap,
        al_if((nv >= int64_t{2}), [&]() { return al_put(cand, fn_name, nv); }, [&]() { return cand; }),
        al_if((nv >= int64_t{2}), [&]() { return al_cons(al_list(fn_name, nv, entry_m, fe), meta); }, [&]() { return meta; })
      );
    }
  }
}

/// One greatest-fixpoint pruning pass of candidate `raw-mv` map `cand` via path-sensitive CFG must-def checks.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xav_t2_mvmin_cfg_pass(auto meta, auto cand, auto mvmin, auto icache, auto rt_p, bool chg) {
  if (!al_is_pair(meta)) {
    return std::make_tuple(cand, chg);
  } else {
    const auto m = al_head(meta);
    const auto fn_name = al_nth(int64_t{0}, m);
    if (!(al_has(cand, fn_name))) {
      return xav_t2_mvmin_cfg_pass(al_tail(meta), cand, mvmin, icache, rt_p, chg);
    } else if (xav_t2_x64_ret_paths_ok_p(
      fn_name,
      al_nth(int64_t{3}, m),
      al_nth(int64_t{1}, m),
      al_nth(int64_t{2}, m),
      icache,
      cand,
      mvmin,
      rt_p
    )) {
      return xav_t2_mvmin_cfg_pass(al_tail(meta), cand, mvmin, icache, rt_p, chg);
    } else {
      return xav_t2_mvmin_cfg_pass(al_tail(meta), al_del(cand, fn_name), mvmin, icache, rt_p, true);
    }
  }
}

/// Iterate path-sensitive CFG must-def pruning to its greatest fixpoint (fails closed to empty map on fuel exhaustion).
// local
[[nodiscard]] AlVal xav_t2_mvmin_cfg_fix(auto meta, auto cand, auto mvmin, auto icache, auto rt_p, int64_t steps) {
  if (steps <= int64_t{0}) {
    return AlMap{};
  } else {
    const auto [c2, chg] = xav_t2_mvmin_cfg_pass(meta, cand, mvmin, icache, rt_p, false);
    if (al_truthy(chg)) {
      return xav_t2_mvmin_cfg_fix(meta, c2, mvmin, icache, rt_p, al_fx_sub(steps, int64_t{1}));
    } else {
      return c2;
    }
  }
}

/// Merge verified `raw-mv` counts from `cand` into `mvmin` (taking max per function).
// local
[[nodiscard]] AlVal xav_t2_merge_mvmin(auto ks, auto cand, auto mvmin) {
  if (!al_is_pair(ks)) {
    return mvmin;
  } else {
    const auto k = al_head(ks);
    const auto nv = al_get(cand, k);
    const auto cur = al_map_get_or(mvmin, k, int64_t{0});
    return xav_t2_merge_mvmin(
      al_tail(ks),
      cand,
      al_if((nv > cur), [&]() { return al_put(mvmin, k, nv); }, [&]() { return mvmin; })
    );
  }
}

/// Collect direct/indirect/conditional tailcall targets of x86-64 MIR `imap` (`op 5/6/7/8` to any non-local non-trap
/// target, or non-jump-table `op 60` as `'indirect`); targets outside `fset` (such as `rt_*` helpers) record `'indirect`.
// local
[[nodiscard]] AlVal xav_t2_x64_tail_edges(auto imap, int64_t i, int64_t n, auto l2b, auto fset, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(imap, i);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return int64_t{-1}; });
    if (al_equal(op, int64_t{5}) ||
      al_equal(op, int64_t{6}) ||
      al_equal(op, int64_t{7}) ||
      al_equal(op, int64_t{8})) {
      const auto tgt = [&]() -> AlVal {
        if (al_equal(op, int64_t{5}) || al_equal(op, int64_t{6})) {
          if (xav_list_len(ins) >= int64_t{3}) {
            return al_nth(int64_t{2}, ins);
          } else {
            return nullptr;
          }
        } else if (al_is_pair(al_tail(ins))) {
          return al_nth(int64_t{1}, ins);
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(tgt) || al_has(l2b, xav_lbl_key(tgt)) || al_truthy(xav_trap_label_p(tgt))) {
        return xav_t2_x64_tail_edges(imap, al_fx_add(i, int64_t{1}), n, l2b, fset, acc);
      } else if (al_is_str(tgt) && al_has(fset, tgt)) {
        return xav_t2_x64_tail_edges(imap, al_fx_add(i, int64_t{1}), n, l2b, fset, al_cons(tgt, acc));
      } else {
        return xav_t2_x64_tail_edges(
          imap,
          al_fx_add(i, int64_t{1}),
          n,
          l2b,
          fset,
          al_cons(al_sym("indirect"), acc)
        );
      }
    } else if (al_equal(op, int64_t{60})) {
      const auto [_jl, tlbl] = xav_amir_jtbl_load_site(
        imap,
        int64_t{0},
        al_fx_sub(i, int64_t{1}),
        xav_i1(ins),
        int64_t{3}
      );
      if (al_is_null(tlbl)) {
        return xav_t2_x64_tail_edges(
          imap,
          al_fx_add(i, int64_t{1}),
          n,
          l2b,
          fset,
          al_cons(al_sym("indirect"), acc)
        );
      } else {
        return xav_t2_x64_tail_edges(imap, al_fx_add(i, int64_t{1}), n, l2b, fset, acc);
      }
    } else {
      return xav_t2_x64_tail_edges(imap, al_fx_add(i, int64_t{1}), n, l2b, fset, acc);
    }
  }
}

/// Collect `(fn-name . targets)` tail-edge list across `fents` using indexed `(imap, l2b)` from `icache`.
// local
[[nodiscard]] AlVal xav_t2_collect_tail_edges(auto fents, auto fset, auto icache, auto acc) {
  if (!al_is_pair(fents)) {
    return acc;
  } else {
    const auto fe = al_head(fents);
    const auto fn_name = al_if((al_is_pair(fe) && al_is_str(al_nth(int64_t{0}, fe))), [&]() { return al_nth(int64_t{0}, fe); }, [&]() { return nullptr; });
    const auto idx_res = al_if((al_is_str(fn_name) && (!al_is_null(icache)) && al_has(icache, fn_name)), [&]() { return al_get(icache, fn_name); }, [&]() { return nullptr; });
    const auto ts = [&]() -> AlVal {
      if (al_is_null(idx_res)) {
        if (al_is_str(fn_name)) {
          return al_list(al_sym("indirect"));
        } else {
          return nullptr;
        }
      } else {
        return xav_t2_x64_tail_edges(
          al_nth(int64_t{1}, idx_res),
          int64_t{0},
          al_nth(int64_t{0}, idx_res),
          al_nth(int64_t{4}, idx_res),
          fset,
          nullptr
        );
      }
    }();
    return xav_t2_collect_tail_edges(
      al_tail(fents),
      fset,
      icache,
      al_if(al_is_null(ts), [&]() { return acc; }, [&]() { return al_cons(al_cons(fn_name, ts), acc); })
    );
  }
}

/// Minimum `mvmin` count across tailcall targets `ts` (indirect or unknown -> 1).
// local
[[nodiscard]] int64_t xav_t2_mvmin_tcs(auto ts, auto mvmin, int64_t acc) {
  if (!al_is_pair(ts)) {
    return acc;
  } else {
    const auto t0 = al_head(ts);
    const auto ck = al_if(al_is_str(t0), [&]() { return al_map_get_or(mvmin, t0, int64_t{1}); }, [&]() { return int64_t{1}; });
    return xav_t2_mvmin_tcs(
      al_tail(ts),
      mvmin,
      al_if((ck < acc), [&]() { return ck; }, [&]() { return acc; })
    );
  }
}

/// One greatest-fixpoint pruning pass of `mvmin` over tail-call edges `edges`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xav_t2_mvmin_pass(auto edges, auto mvmin, bool chg) {
  if (!al_is_pair(edges)) {
    return std::make_tuple(mvmin, chg);
  } else {
    const auto e = al_head(edges);
    const auto fn = al_head(e);
    const auto ov = al_map_get_or(mvmin, fn, int64_t{1});
    const auto nv = xav_t2_mvmin_tcs(al_tail(e), mvmin, ov);
    if (nv == ov) {
      return xav_t2_mvmin_pass(al_tail(edges), mvmin, chg);
    } else {
      return xav_t2_mvmin_pass(
        al_tail(edges),
        al_if((nv <= int64_t{1}), [&]() { return al_del(mvmin, fn); }, [&]() { return al_put(mvmin, fn, nv); }),
        true
      );
    }
  }
}

/// Iterate `mvmin` tail-edge fixpoint to convergence (fails closed to empty map on fuel exhaustion).
// local
[[nodiscard]] AlVal xav_t2_mvmin_fix(auto edges, auto mvmin, int64_t steps) {
  if (steps <= int64_t{0}) {
    return AlMap{};
  } else {
    const auto [m2, chg] = xav_t2_mvmin_pass(edges, mvmin, false);
    if (al_truthy(chg)) {
      return xav_t2_mvmin_fix(edges, m2, al_fx_sub(steps, int64_t{1}));
    } else {
      return m2;
    }
  }
}

/// Build set of all MIR function names in `fents`.
// local
[[nodiscard]] AlVal xav_t2_fn_name_set(auto fents, auto acc) {
  if (!al_is_pair(fents)) {
    return acc;
  } else {
    const auto fe = al_head(fents);
    return xav_t2_fn_name_set(
      al_tail(fents),
      al_if((al_is_pair(fe) && al_is_str(al_nth(int64_t{0}, fe))), [&]() { return al_put(acc, al_nth(int64_t{0}, fe), true); }, [&]() { return acc; })
    );
  }
}

/// Augment `mvmin` map ONLY from bound AIR-L `raw-mv` headers whose CFG passes path-sensitive must-def checks along
/// every path to every `ret`, then re-run the tail-edge greatest fixpoint (never trusts dumped `tier2-v1` `sig`).
[[nodiscard]] AlVal xav_t2_seed_raw_mv_mvmin(auto fents, auto lmod, auto mvmin, auto icache) {
  const auto afns = xav_t2_lmod_funcs(lmod);
  if (al_is_null(afns) || (!al_is_pair(fents))) {
    return mvmin;
  } else {
    const auto fmap = xav_t2_air_fn_map(afns, AlMap{});
    const auto pos_ok = (xav_list_len(fents) == xav_list_len(afns));
    const auto [cand0, meta] = xav_t2_seed_mvmin_cands(
      fents,
      al_if(al_truthy(pos_ok), [&]() { return afns; }, [&]() { return nullptr; }),
      fmap,
      AlMap{},
      nullptr
    );
    if (al_len(cand0) == int64_t{0}) {
      return mvmin;
    } else {
      const auto rt_p = al_cons(xav_rt_rax_only_set(), xav_rt_cca_preserve_set());
      const auto cand1 = xav_t2_mvmin_cfg_fix(
        meta,
        cand0,
        mvmin,
        icache,
        rt_p,
        al_fx_add(int64_t{2}, al_len(cand0))
      );
      const auto m1 = xav_t2_merge_mvmin(al_map_keys(cand1), cand1, mvmin);
      const auto fset = xav_t2_fn_name_set(fents, AlMap{});
      const auto edges = xav_t2_collect_tail_edges(fents, fset, icache, nullptr);
      if (al_is_null(edges)) {
        return m1;
      } else {
        return xav_t2_mvmin_fix(
          edges,
          m1,
          al_fx_add(int64_t{2}, al_fx_mul(int64_t{3}, xav_list_len(fents)))
        );
      }
    }
  }
}

/// Verify Tier-2, raw-mv, AIR call-vs-callee `(abi ...)`, and fail-closed 1-to-1 MIR<->AIR binding for `arch`.
[[nodiscard]] std::tuple<bool, std::string> xav_tier2_verify_mod(std::string arch, auto fents, auto lmod, bool v2_p) {
  const auto afns = xav_t2_lmod_funcs(lmod);
  const auto has_lmod = al_is_pair(afns);
  const auto lbl_to_air = xav_t2_lbl_to_air_map(fents, AlMap{});
  if (!al_truthy(has_lmod)) {
    return xav_tier2_verify_loop(arch, fents, nullptr, AlMap{}, AlMap{}, v2_p, false, lbl_to_air);
  } else {
    const auto [ok_a, msg_a] = xav_t2_check_air_abi_mod(lmod);
    if (!al_truthy(ok_a)) {
      return std::make_tuple(false, msg_a);
    } else {
      const auto fmap = xav_t2_air_fn_map(afns, AlMap{});
      const auto nf = xav_list_len(fents);
      const auto na = xav_list_len(afns);
      if ((nf > int64_t{0}) && (!(nf == na))) {
        return std::make_tuple(false, al_cat("MIR entry count (", al_str(nf), ") disagrees with AIR-L function count (", al_str(na), ")"));
      } else {
        return xav_tier2_verify_loop(arch, fents, afns, fmap, AlMap{}, v2_p, true, lbl_to_air);
      }
    }
  }
}

/// Tail loop verifying each MIR entry paired 1-to-1 with its bound AIR-L function (positional + tag + no duplicates).
// local
[[nodiscard]] std::tuple<bool, std::string> xav_tier2_verify_loop(std::string arch, auto fents, auto pos_afns, auto fmap, auto seen_afns, bool v2_p, bool has_lmod, auto lbl_to_air) {
  if (!al_is_pair(fents)) {
    return std::make_tuple(true, "OK");
  } else {
    const auto fe = al_head(fents);
    const auto pos_afn = al_if(al_is_pair(pos_afns), [&]() { return al_head(pos_afns); }, [&]() { return nullptr; });
    const auto fn_name = al_if((al_is_pair(fe) && al_is_str(al_nth(int64_t{0}, fe))), [&]() { return al_nth(int64_t{0}, fe); }, [&]() { return "?"; });
    const auto [ok_b, msg_b, afn] = xav_t2_bind_one_air_fn(fe, fn_name, fmap, pos_afn, has_lmod);
    if (!al_truthy(ok_b)) {
      return std::make_tuple(false, msg_b);
    } else {
      const auto anm = al_if((has_lmod && (!al_is_null(afn))), [&]() { return xav_air_id(al_nth(int64_t{1}, afn)); }, [&]() { return nullptr; });
      if (al_is_str(anm) && al_has(seen_afns, anm)) {
        return std::make_tuple(false, al_cat(fn_name, ": AIR-L function '", anm, "' already bound to MIR entry '", al_get(seen_afns, anm), "'"));
      } else {
        const auto [ok, msg] = xav_tier2_verify_bound(arch, fe, nullptr, afn, v2_p, has_lmod, lbl_to_air);
        if (!al_truthy(ok)) {
          return std::make_tuple(false, msg);
        } else {
          return xav_tier2_verify_loop(
            arch,
            al_tail(fents),
            al_if(al_is_pair(pos_afns), [&]() { return al_tail(pos_afns); }, [&]() { return nullptr; }),
            fmap,
            al_if(al_is_str(anm), [&]() { return al_put(seen_afns, anm, fn_name); }, [&]() { return seen_afns; }),
            v2_p,
            has_lmod,
            lbl_to_air
          );
        }
      }
    }
  }
}

/// Collect set of bound AIR-L `raw-mv` function names across MIR entries `fents` (empty map when `lmod` is absent).
// local
[[nodiscard]] XaiStrSet xav_t2_raw_mv_set_loop(auto fents, auto pos_afns, auto fmap, XaiStrSet acc) {
  if (!al_is_pair(fents)) {
    return acc;
  } else {
    const auto fe = al_head(fents);
    const auto pafn = al_if(al_is_pair(pos_afns), [&]() { return al_head(pos_afns); }, [&]() { return nullptr; });
    const auto next_p = al_if(al_is_pair(pos_afns), [&]() { return al_tail(pos_afns); }, [&]() { return nullptr; });
    const auto fn_name = al_if((al_is_pair(fe) && al_is_str(al_nth(int64_t{0}, fe))), [&]() { return al_nth(int64_t{0}, fe); }, [&]() { return nullptr; });
    if (!al_is_str(fn_name)) {
      return xav_t2_raw_mv_set_loop(al_tail(fents), next_p, fmap, acc);
    } else {
      const auto [ok, _msg, afn] = xav_t2_bind_one_air_fn(fe, fn_name, fmap, pafn, true);
      const auto parts = al_if((al_truthy(ok) && (!al_is_null(afn))), [&]() { return xav_t2_air_fn_parts(afn); }, [&]() { return nullptr; });
      const auto conv = al_if(al_is_null(parts), [&]() { return "legacy"; }, [&]() { return xav_t2_air_conv(al_nth(int64_t{2}, parts)); });
      return xav_t2_raw_mv_set_loop(
        al_tail(fents),
        next_p,
        fmap,
        al_if(xav_t2_conv_has_p(conv, "raw-mv"), [&]() { return al_put(acc, fn_name, true); }, [&]() { return acc; })
      );
    }
  }
}

/// Map each bound AIR-L `raw-mv` MIR function name in `fents` to `t` (empty map when `lmod` is absent).
[[nodiscard]] XaiStrSet xav_t2_raw_mv_set(auto fents, auto lmod) {
  const auto afns = al_if(al_is_null(lmod), [&]() { return nullptr; }, [&]() { return xav_t2_lmod_funcs(lmod); });
  if (al_is_null(afns) || (!al_is_pair(fents))) {
    return AlMap{};
  } else {
    return xav_t2_raw_mv_set_loop(
      fents,
      al_if((xav_list_len(fents) == xav_list_len(afns)), [&]() { return afns; }, [&]() { return nullptr; }),
      xav_t2_air_fn_map(afns, AlMap{}),
      AlMap{}
    );
  }
}

/// Verify Tier-2, raw-mv, AIR call-vs-callee `(abi ...)`, and fail-closed MIR<->AIR binding across all x86-64 entries.
[[nodiscard]] std::tuple<bool, std::string> xav_x64_tier2_verify_mod(auto fents, auto lmod, bool v2_p) {
  return xav_tier2_verify_mod("x64", fents, lmod, v2_p);
}

/// Verify Tier-2, raw-mv, AIR call-vs-callee `(abi ...)`, and fail-closed MIR<->AIR binding across all AArch64 entries.
[[nodiscard]] std::tuple<bool, std::string> xav_a64_tier2_verify_mod(auto fents, auto lmod, bool v2_p) {
  return xav_tier2_verify_mod("a64", fents, lmod, v2_p);
}

