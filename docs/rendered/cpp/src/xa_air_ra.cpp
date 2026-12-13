// [Alien pure view (cpp) | 313 fns, 0 structs | 0 effectful]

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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}

/// List of physical register names for target register descriptors and ABI pools.
using XaAirRaRegList = std::vector<std::string>;

/// Canonical sorted ascending deduplicated integer set used by liveness and CFG passes.
using XaAirRaIset = std::vector<int64_t>;

/// Sorted integer position vector used for safepoint, call, and clobber binary searches.
using XaAirRaIntVec = std::vector<int64_t>;

/// Register-name to 0-based index map used by target descriptors.
using XaAirRaRegIdxMap = std::unordered_map<std::string, int64_t>;

/// Integer membership set used by worklists and handler must-spill maps.
using XaAirRaIntSet = std::unordered_map<int64_t, bool>;

/// String/register membership set used for physical register tracking.
using XaAirRaStrSet = std::unordered_map<std::string, bool>;

/// Integer-to-integer map alias (e.g. block order positions, raw slot sizes).
using XaAirRaIntMap = std::unordered_map<int64_t, int64_t>;

/// Pair of fixnum integers (e.g. `[start . end]` live spans and slot tallies).
using XaAirRaIntPair = std::pair<int64_t, int64_t>;

/// Map from vreg ID to its `[start . end]` linear live-interval span pair.
using XaAirRaSpanMap = std::unordered_map<int64_t, XaAirRaIntPair>;

/// Amortized-O(1) two-list FIFO queue `(cons front back)` parameterized by element type.
template <typename A = AlVal>
using XaAirRaQueue = std::pair<std::vector<A>, std::vector<A>>;

/// Checked strict-less-than comparator function type for polymorphic sorting.
template <typename A = AlVal>
using XaAirRaCmp = std::function<bool(A, A)>;

[[nodiscard]] AlVal xa_air_ra_tgt_idx_pools(auto pools, auto idx_m, auto acc);
[[nodiscard]] AlVal xa_air_ra_tgt_idx_list(auto regs, auto idx_m, auto acc);
[[nodiscard]] AlVal xa_air_ra_tgt_idx_mask(auto regs, auto idx_m, auto acc);
[[nodiscard]] AlVal xa_air_ra_tgt_pool_masks(auto ipools, auto acc);
[[nodiscard]] AlVal xa_air_ra_idx_list_mask(auto xs, auto acc);
[[nodiscard]] AlVal xa_air_ra_mk_mblk_hca(auto bid, auto name, auto cold_p, auto handler_p, auto params, auto minsts, auto succs, auto edge_copies, auto catch_enters, auto norm_succs);
[[nodiscard]] AlVal xa_air_ra_norm_rep(auto ty);
[[nodiscard]] AlVal xa_air_ra_norm_rep_slow(auto ty);
[[nodiscard]] AlVal xa_air_ra_bridge_vregs_scan(auto vars, auto valtbl, auto vid, auto ok, auto reps, auto acc);
[[nodiscard]] AlMap xa_air_ra_bridge_vmap_loop(auto vars, auto vid, AlMap vmap);
[[nodiscard]] AlVal xa_air_ra_rpo_order_cv(auto mfn, auto cold_v);
[[nodiscard]] AlVal xa_air_ra_xc_inst_defs(auto insts, auto i, auto n, auto d);
[[nodiscard]] AlVal xa_air_ra_xc_insts_out_p(auto insts, auto i, auto n, auto dv);
[[nodiscard]] AlVal xa_air_ra_lx_partner_idxs(auto ps, auto loc_map, auto idx_m, auto acc);
[[nodiscard]] std::vector<int64_t> xa_air_ra_lx_partner_hist(auto ps, std::vector<int64_t> counts);
[[nodiscard]] AlVal xa_air_ra_lx_partner_best(auto ps, auto all, auto eligible, auto active, auto rs, auto s, auto best, auto best_k);
[[nodiscard]] AlVal xa_air_ra_chain_maps(auto ivs, auto ch, auto eo);
[[nodiscard]] AlVal xa_air_ra_chain_fit(auto ps, auto src, auto ecw, auto eligible, auto active, auto rs, auto s, auto loc_map, auto idx_m, auto best, auto best_w);
[[nodiscard]] AlVal xa_air_ra_lx_partner_w(auto iv, auto cmask, auto active, auto rs, auto s, auto cm, auto loc_map, auto idx_m, auto cx);
[[nodiscard]] AlVal xa_air_ra_remat_keep_val(auto ks, auto defs, auto split);
[[nodiscard]] AlVal xa_air_ra_bs_rf64_defs(auto i, auto k, auto acc);
[[nodiscard]] AlVal xa_air_ra_bs_rf64_bits(auto i);
[[nodiscard]] AlVal xa_air_ra_bs_rf64_uses(auto i, auto k, auto acc);
[[nodiscard]] AlVal xa_air_ra_loop_stats_res(auto mfn, auto res, auto fw);
[[nodiscard]] AlVal xa_air_ra_ls_fw(auto rm, auto target);
[[nodiscard]] AlVal xa_air_ra_rpo_mark_path(auto frames, auto hd, auto depth, auto heads);
[[nodiscard]] AlVal xa_air_ra_rpo_sort_hot(auto ss, auto al, auto acc);
[[nodiscard]] int64_t xa_air_ra_hot_end(auto ord, auto blks, auto blk_spans, int64_t hi);
[[nodiscard]] AlVal xa_air_ra_lx_chain_partner_core(auto iv, auto vid, auto eligible, auto active, auto rs, auto s, auto loc_map, auto idx_m, auto cx);

/// Normalizes a list or vector into a vector for O(1) indexed access in RA passes.
[[nodiscard]] std::vector<AlVal> xa_air_ra_to_vec(auto xs) {
  if (al_is_vec(xs)) {
    return al_narrow<std::vector<AlVal>>(xs);
  } else {
    return xa_air_list_to_vec(xs);
  }
}

/// Structural membership predicate over a list using `equal`.
template <typename A = AlVal>
[[nodiscard]] bool xa_air_ra_in_list_p(A x, std::vector<A> xs) {
  if (al_list_empty(xs)) {
    return false;
  } else if (al_equal(x, al_head(xs))) {
    return true;
  } else {
    return xa_air_ra_in_list_p(x, al_tail(xs));
  }
}

/// Prepends an element to a list only if an `equal` entry is not already present.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xa_air_ra_add_unique(A x, std::vector<A> xs) {
  if (xa_air_ra_in_list_p(x, xs)) {
    return xs;
  } else {
    return al_cons(x, xs);
  }
}

/// Accumulator loop indexing list elements to their 0-based positions for O(1) class lookup.
template <typename A = AlVal>
[[nodiscard]] std::unordered_map<A, int64_t> xa_air_ra_map_from_list_loop(std::vector<A> xs, int64_t idx, std::unordered_map<A, int64_t> m) {
  if (al_list_empty(xs)) {
    return m;
  } else {
    return xa_air_ra_map_from_list_loop(
      al_tail(xs),
      al_fx_add(idx, int64_t{1}),
      al_put(m, al_head(xs), idx)
    );
  }
}

/// Builds an element-to-index map from a register or symbol list for fast membership tests.
template <typename A = AlVal>
[[nodiscard]] std::unordered_map<A, int64_t> xa_air_ra_map_from_list(std::vector<A> xs) {
  return xa_air_ra_map_from_list_loop(xs, int64_t{0}, AlMap{});
}

/// Inserts every item of a list into a boolean set map used by worklists and checks.
template <typename A = AlVal>
[[nodiscard]] std::unordered_map<A, bool> xa_air_ra_wl_set_loop(std::vector<A> xs, std::unordered_map<A, bool> m) {
  if (al_list_empty(xs)) {
    return m;
  } else {
    return xa_air_ra_wl_set_loop(al_tail(xs), al_put(m, al_head(xs), true));
  }
}

/// Rounds a byte size up to the next multiple of the required stack alignment boundary.
[[nodiscard]] int64_t xa_air_ra_align_up(int64_t n, int64_t align) {
  if ((align <= int64_t{1}) || (n <= int64_t{0})) {
    if (n < int64_t{0}) {
      return int64_t{0};
    } else {
      return n;
    }
  } else {
    const auto rem = al_mod(n, align);
    if (rem == int64_t{0}) {
      return n;
    } else {
      return al_fx_add(n, al_fx_sub(align, rem));
    }
  }
}

/// Fixnum maximum used for extending live-interval endpoints and frame alignment.
[[nodiscard]] int64_t xa_air_ra_max2(int64_t a, int64_t b) {
  if (a >= b) {
    return a;
  } else {
    return b;
  }
}

/// Fixnum minimum used for tracking earliest live-interval start positions.
[[nodiscard]] int64_t xa_air_ra_min2(int64_t a, int64_t b) {
  if (a <= b) {
    return a;
  } else {
    return b;
  }
}

/// Two-list FIFO queue: (cons front back)
/// Returns true when both front and back stacks of the amortized-O(1) FIFO queue are empty.
template <typename A = AlVal>
[[nodiscard]] bool xa_air_ra_q_empty_p(XaAirRaQueue<A> q) {
  return (al_is_null(al_head(q)) && al_is_null(al_tail(q)));
}

/// Enqueues an item at the back of the two-list FIFO worklist queue in O(1).
template <typename A = AlVal>
[[nodiscard]] XaAirRaQueue<A> xa_air_ra_q_push(A x, XaAirRaQueue<A> q) {
  return al_cons(al_head(q), al_cons(x, al_tail(q)));
}

/// Dequeues the head item and returns `(cons item next-queue)`, reversing the back stack when needed.
template <typename A = AlVal>
[[nodiscard]] std::pair<A, XaAirRaQueue<A>> xa_air_ra_q_pop(XaAirRaQueue<A> q) {
  const auto front = al_head(q);
  const auto back = al_tail(q);
  if (!al_is_null(front)) {
    return std::pair<A, XaAirRaQueue<A>>{al_head(front), al_cons(al_tail(front), back)};
  } else {
    const auto nf = al_reverse(back);
    return std::pair<A, XaAirRaQueue<A>>{al_head(nf), al_cons(al_tail(nf), front)};
  }
}

/// Sorted ascending integer lists (deduplicated)
/// Two-pointer merge loop computing the deduplicated union of two sorted integer sets.
[[nodiscard]] XaAirRaIset xa_air_ra_iset_union_loop(XaAirRaIset a, XaAirRaIset b, XaAirRaIset acc) {
  if (al_list_empty(a)) {
    return xa_rev_prepend(acc, b);
  } else if (al_list_empty(b)) {
    return xa_rev_prepend(acc, a);
  } else {
    const auto x = al_head(a);
    const auto y = al_head(b);
    if (x < y) {
      return xa_air_ra_iset_union_loop(al_tail(a), b, al_cons(x, acc));
    } else if (x > y) {
      return xa_air_ra_iset_union_loop(a, al_tail(b), al_cons(y, acc));
    } else {
      return xa_air_ra_iset_union_loop(al_tail(a), al_tail(b), al_cons(x, acc));
    }
  }
}

/// Computes the sorted set union of two deduplicated integer lists for dataflow liveness.
[[nodiscard]] XaAirRaIset xa_air_ra_iset_union(XaAirRaIset a, XaAirRaIset b) {
  if (al_list_empty(a)) {
    return b;
  } else if (al_list_empty(b)) {
    return a;
  } else {
    return xa_air_ra_iset_union_loop(a, b, {});
  }
}

/// Two-pointer merge loop subtracting sorted integer set `b` from `a`.
[[nodiscard]] XaAirRaIset xa_air_ra_iset_diff_loop(XaAirRaIset a, XaAirRaIset b, XaAirRaIset acc) {
  if (al_list_empty(a)) {
    return al_reverse(acc);
  } else if (al_list_empty(b)) {
    return xa_rev_prepend(acc, a);
  } else {
    const auto x = al_head(a);
    const auto y = al_head(b);
    if (x < y) {
      return xa_air_ra_iset_diff_loop(al_tail(a), b, al_cons(x, acc));
    } else if (x > y) {
      return xa_air_ra_iset_diff_loop(a, al_tail(b), acc);
    } else {
      return xa_air_ra_iset_diff_loop(al_tail(a), al_tail(b), acc);
    }
  }
}

/// Computes the sorted set difference `a \ b` used for live-out minus block defs/params.
[[nodiscard]] XaAirRaIset xa_air_ra_iset_diff(XaAirRaIset a, XaAirRaIset b) {
  if (al_list_empty(a)) {
    return {};
  } else if (al_list_empty(b)) {
    return a;
  } else {
    return xa_air_ra_iset_diff_loop(a, b, {});
  }
}

/// Merge loop of xa-air-ra-iset-union-diff: `x` the remaining set to keep, `a` the remaining set to filter by the
/// sorted set `b`, `out` the reversed result.
[[nodiscard]] XaAirRaIset xa_air_ra_iset_ud_loop(XaAirRaIset x, XaAirRaIset a, XaAirRaIset b, XaAirRaIset out) {
  if (al_list_empty(a)) {
    return xa_rev_prepend(out, x);
  } else {
    const auto v = al_head(a);
    if (al_is_pair(b) && (al_head(b) < v)) {
      return xa_air_ra_iset_ud_loop(x, a, al_tail(b), out);
    } else if (al_is_pair(b) && (al_head(b) == v)) {
      return xa_air_ra_iset_ud_loop(x, al_tail(a), al_tail(b), out);
    } else if (al_is_pair(x) && (al_head(x) < v)) {
      return xa_air_ra_iset_ud_loop(al_tail(x), a, b, al_cons(al_head(x), out));
    } else if (al_is_pair(x) && (al_head(x) == v)) {
      return xa_air_ra_iset_ud_loop(al_tail(x), al_tail(a), b, al_cons(v, out));
    } else {
      return xa_air_ra_iset_ud_loop(x, al_tail(a), b, al_cons(v, out));
    }
  }
}

/// Computes `x U (a \ b)` on sorted deduplicated integer sets in one merge pass (the liveness transfer function
/// without the intermediate difference list).
[[nodiscard]] XaAirRaIset xa_air_ra_iset_union_diff(XaAirRaIset x, XaAirRaIset a, XaAirRaIset b) {
  if (al_list_empty(a)) {
    return x;
  } else if (al_list_empty(b)) {
    return xa_air_ra_iset_union(x, a);
  } else if (al_list_empty(x)) {
    return xa_air_ra_iset_diff(a, b);
  } else {
    return xa_air_ra_iset_ud_loop(x, a, b, {});
  }
}

/// Linear equality check on canonical sorted integer sets for liveness fixpoint detection.
[[nodiscard]] bool xa_air_ra_iset_eq_p(XaAirRaIset a, XaAirRaIset b) {
  if (al_list_empty(a) && al_list_empty(b)) {
    return true;
  } else if (al_list_empty(a) || al_list_empty(b)) {
    return false;
  } else if (al_head(a) == al_head(b)) {
    return xa_air_ra_iset_eq_p(al_tail(a), al_tail(b));
  } else {
    return false;
  }
}

/// 60-bit fixnum bitmask helpers (valid for element IDs in 0..59)
/// Computes bitwise `a & ~b` on 60-bit fixnum bitmasks for fast small-CFG liveness.
[[nodiscard]] int64_t xa_air_ra_bm_andnot(int64_t a, int64_t b) {
  return (a ^ (a & b));
}

/// Encodes integer IDs into a 60-bit bitmask, returning `-1` if any ID falls outside `0..59`.
[[nodiscard]] int64_t xa_air_ra_bm_from_list_loop(std::vector<AlVal> xs, int64_t acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    const auto x = al_head(xs);
    if ((!al_is_int(x)) || (x < int64_t{0}) || (x >= int64_t{60})) {
      return int64_t{-1};
    } else {
      return xa_air_ra_bm_from_list_loop(al_tail(xs), (acc | al_shl(int64_t{1}, x)));
    }
  }
}

/// Extracts set bit indices from a bitmask into an ascending integer list, skipping 8 zero bits at a time.
[[nodiscard]] XaAirRaIset xa_air_ra_bm_to_list_loop(int64_t m, int64_t v, XaAirRaIset acc) {
  if (m == int64_t{0}) {
    return al_reverse(acc);
  } else if ((m & int64_t{255}) == int64_t{0}) {
    return xa_air_ra_bm_to_list_loop(al_shr(m, int64_t{8}), al_fx_add(v, int64_t{8}), acc);
  } else if ((m & int64_t{15}) == int64_t{0}) {
    return xa_air_ra_bm_to_list_loop(al_shr(m, int64_t{4}), al_fx_add(v, int64_t{4}), acc);
  } else {
    return xa_air_ra_bm_to_list_loop(
      al_shr(m, int64_t{1}),
      al_fx_add(v, int64_t{1}),
      al_if((!((m & int64_t{1}) == int64_t{0})), [&]() { return al_cons(v, acc); }, [&]() { return acc; })
    );
  }
}

/// Conses the set bit indices of bitmask `m`, biased by the current bit offset `v`, onto `acc` and returns it
/// unreversed (descending order), for callers that already hold a reversed accumulator.
[[nodiscard]] XaAirRaIset xa_air_ra_bm_to_list_rev(int64_t m, int64_t v, XaAirRaIset acc) {
  if (m == int64_t{0}) {
    return acc;
  } else if ((m & int64_t{255}) == int64_t{0}) {
    return xa_air_ra_bm_to_list_rev(al_shr(m, int64_t{8}), al_fx_add(v, int64_t{8}), acc);
  } else if ((m & int64_t{15}) == int64_t{0}) {
    return xa_air_ra_bm_to_list_rev(al_shr(m, int64_t{4}), al_fx_add(v, int64_t{4}), acc);
  } else {
    return xa_air_ra_bm_to_list_rev(
      al_shr(m, int64_t{1}),
      al_fx_add(v, int64_t{1}),
      al_if((!((m & int64_t{1}) == int64_t{0})), [&]() { return al_cons(v, acc); }, [&]() { return acc; })
    );
  }
}

/// Converts a 60-bit liveness bitmask back into the canonical sorted integer-set list.
[[nodiscard]] XaAirRaIset xa_air_ra_bm_to_list(auto m) {
  if (al_is_null(m) || (m == int64_t{0})) {
    return {};
  } else {
    return xa_air_ra_bm_to_list_loop(al_narrow<int64_t>(m), int64_t{0}, {});
  }
}

/// Tail-recursive bottom-up natural merge sorts (specialized for pair-car and interval-start order)
/// Collects an ascending run of pairs by integer `car` from `xs` after car `prev`, reversed in `acc`;
/// returns `(reversed-run . rest)`.
[[nodiscard]] AlVal xa_air_ra_csort_asc(auto xs, auto prev, auto acc) {
  if (al_is_null(xs) || (al_head(al_head(xs)) < prev)) {
    return al_cons(acc, xs);
  } else {
    return xa_air_ra_csort_asc(al_tail(xs), al_head(al_head(xs)), al_cons(al_head(xs), acc));
  }
}

/// Collects a strictly descending run of pairs by integer `car` (accumulated ascending); returns `(run . rest)`.
[[nodiscard]] AlVal xa_air_ra_csort_desc(auto xs, auto prev, auto acc) {
  if (al_is_pair(xs) && (al_head(al_head(xs)) < prev)) {
    return xa_air_ra_csort_desc(al_tail(xs), al_head(al_head(xs)), al_cons(al_head(xs), acc));
  } else {
    return al_cons(acc, xs);
  }
}

/// Natural runs of a pair list by integer `car`, each ascending, in order.
[[nodiscard]] AlVal xa_air_ra_csort_runs(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_tail(xs)) && (al_head(al_head(al_tail(xs))) < al_head(al_head(xs)))) {
    const auto r = xa_air_ra_csort_desc(al_tail(xs), al_head(al_head(xs)), al_list(al_head(xs)));
    return xa_air_ra_csort_runs(al_tail(r), al_cons(al_head(r), acc));
  } else {
    const auto r = xa_air_ra_csort_asc(al_tail(xs), al_head(al_head(xs)), al_list(al_head(xs)));
    return xa_air_ra_csort_runs(al_tail(r), al_cons(al_reverse(al_head(r)), acc));
  }
}

/// Stable merge of two pair lists ascending by integer `car` (ties keep `a` first).
[[nodiscard]] AlVal xa_air_ra_csort_merge(auto a, auto b, auto acc) {
  if (al_is_null(a)) {
    return xa_rev_prepend(acc, b);
  } else if (al_is_null(b)) {
    return xa_rev_prepend(acc, a);
  } else if (al_head(al_head(b)) < al_head(al_head(a))) {
    return xa_air_ra_csort_merge(a, al_tail(b), al_cons(al_head(b), acc));
  } else {
    return xa_air_ra_csort_merge(al_tail(a), b, al_cons(al_head(a), acc));
  }
}

/// One pairwise merge pass over the runs.
[[nodiscard]] AlVal xa_air_ra_csort_pass(auto runs, auto acc) {
  if (al_is_null(runs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_tail(runs))) {
    return al_reverse(al_cons(al_head(runs), acc));
  } else {
    return xa_air_ra_csort_pass(
      al_tail(al_tail(runs)),
      al_cons(xa_air_ra_csort_merge(al_head(runs), al_head(al_tail(runs)), nullptr), acc)
    );
  }
}

/// Merges the runs until one remains.
[[nodiscard]] AlVal xa_air_ra_csort_outer(auto runs) {
  if (al_is_null(al_tail(runs))) {
    return al_head(runs);
  } else {
    return xa_air_ra_csort_outer(xa_air_ra_csort_pass(runs, nullptr));
  }
}

/// Stable natural merge sort of pairs by integer `car`, specialized (no comparator call) for the interval walk's
/// vid-keyed hint events.
[[nodiscard]] AlVal xa_air_ra_sort_car(auto xs) {
  if (al_is_null(xs) || al_is_null(al_tail(xs))) {
    return xs;
  } else {
    return xa_air_ra_csort_outer(xa_air_ra_csort_runs(xs, nullptr));
  }
}

/// Drops the leading events of `vid`.
[[nodiscard]] AlVal xa_air_ra_ev_drop_eq(auto evs, auto vid) {
  if (al_is_pair(evs) && (al_head(al_head(evs)) == vid)) {
    return xa_air_ra_ev_drop_eq(al_tail(evs), vid);
  } else {
    return evs;
  }
}

/// Value of the first leading event of `vid`, or nil.
[[nodiscard]] AlVal xa_air_ra_ev_first(auto evs, auto vid) {
  if (al_is_pair(evs) && (al_head(al_head(evs)) == vid)) {
    return al_tail(al_head(evs));
  } else {
    return nullptr;
  }
}

/// Folds the leading tied-hint events of `vid` in program order: `(vid . src)` (a tied def) sets the hint, `(vid src)`
/// (a pure copy) sets it only while unset.
[[nodiscard]] AlVal xa_air_ra_ev_tied(auto evs, auto vid, auto acc) {
  if (al_is_pair(evs) && (al_head(al_head(evs)) == vid)) {
    const auto x = al_tail(al_head(evs));
    return xa_air_ra_ev_tied(
      al_tail(evs),
      vid,
      [&]() -> AlVal {
        if (al_is_pair(x)) {
          if (al_is_null(acc)) {
            return al_head(x);
          } else {
            return acc;
          }
        } else {
          return x;
        }
      }()
    );
  } else {
    return acc;
  }
}

/// Folds the leading partner events of `vid` in program order into a list of distinct partners (newest first).
[[nodiscard]] AlVal xa_air_ra_ev_uniq(auto evs, auto vid, auto acc) {
  if (al_is_pair(evs) && (al_head(al_head(evs)) == vid)) {
    return xa_air_ra_ev_uniq(al_tail(evs), vid, xa_air_ra_add_unique(al_tail(al_head(evs)), acc));
  } else {
    return acc;
  }
}

/// Merge intervals by (start, vreg ID), keeping the left run first on exact ties. This is the hot merge
/// path; avoid dispatching a comparator closure for each pair of interval heads.
// local
[[nodiscard]] std::vector<AlVal> xa_air_ra_ivsort_merge(std::vector<AlVal> a, std::vector<AlVal> b, std::vector<AlVal> acc) {
  if (al_list_empty(a)) {
    return xa_rev_prepend(acc, b);
  } else if (al_list_empty(b)) {
    return xa_rev_prepend(acc, a);
  } else {
    const auto av = al_head(a);
    const auto bv = al_head(b);
    const auto ap = al_at_c<2>(av);
    const auto bp = al_at_c<2>(bv);
    if ((bp < ap) || ((bp == ap) && (al_at_c<0>(bv) < al_at_c<0>(av)))) {
      return xa_air_ra_ivsort_merge(a, al_tail(b), al_cons(bv, acc));
    } else {
      return xa_air_ra_ivsort_merge(al_tail(a), b, al_cons(av, acc));
    }
  }
}

/// Collects an ascending run of intervals (none ordered before its predecessor by (start, vreg ID), the order of
/// xa-air-ra-cmp-iv-start-lt) from `xs` after `prev`, reversed in `acc`; returns `(reversed-run . rest)`.
// local
[[nodiscard]] AlVal xa_air_ra_ivsort_asc(auto xs, auto prev, int64_t sp, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(acc, xs);
  } else {
    const auto x = al_head(xs);
    const auto sx = al_at_c<2>(x);
    if ((sx < sp) || ((sx == sp) && (al_at_c<0>(x) < al_at_c<0>(prev)))) {
      return al_cons(acc, xs);
    } else {
      return xa_air_ra_ivsort_asc(al_tail(xs), x, sx, al_cons(x, acc));
    }
  }
}

/// Collects a strictly descending run of intervals by (start, vreg ID) (accumulated ascending); returns `(run . rest)`.
// local
[[nodiscard]] AlVal xa_air_ra_ivsort_desc(auto xs, auto prev, int64_t sp, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(acc, xs);
  } else {
    const auto x = al_head(xs);
    const auto sx = al_at_c<2>(x);
    if ((sx < sp) || ((sx == sp) && (al_at_c<0>(x) < al_at_c<0>(prev)))) {
      return xa_air_ra_ivsort_desc(al_tail(xs), x, sx, al_cons(x, acc));
    } else {
      return al_cons(acc, xs);
    }
  }
}

/// Natural ascending runs of an interval list by (start, vreg ID), in order: xa-air-ra-nat-runs specialized to the
/// interval order so the hot interval sort makes no comparator call per element.
[[nodiscard]] AlVal xa_air_ra_ivsort_runs(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto x0 = al_head(xs);
    const auto rest = al_tail(xs);
    const auto s0 = al_at_c<2>(x0);
    if (al_is_pair(rest) &&
      al_truthy([&]() -> AlVal {
        const auto x1 = al_head(rest);
        const auto s1 = al_at_c<2>(x1);
        return ((s1 < s0) || ((s1 == s0) && (al_at_c<0>(x1) < al_at_c<0>(x0))));
      }())) {
      const auto r = xa_air_ra_ivsort_desc(rest, x0, s0, al_list(x0));
      return xa_air_ra_ivsort_runs(al_tail(r), al_cons(al_head(r), acc));
    } else {
      const auto r = xa_air_ra_ivsort_asc(rest, x0, s0, al_list(x0));
      return xa_air_ra_ivsort_runs(al_tail(r), al_cons(al_reverse(al_head(r)), acc));
    }
  }
}

/// Merges adjacent pairs of sorted interval runs for one bottom-up merge-sort level.
[[nodiscard]] std::vector<AlVal> xa_air_ra_msort_pass(std::vector<AlVal> runs, std::vector<AlVal> acc) {
  if (al_list_empty(runs)) {
    return al_reverse(acc);
  } else if (al_list_empty(al_tail(runs))) {
    return al_reverse(al_cons(al_head(runs), acc));
  } else {
    const auto a = al_head(runs);
    const auto tail = al_tail(runs);
    const auto b = al_head(tail);
    return xa_air_ra_msort_pass(al_tail(tail), al_cons(xa_air_ra_ivsort_merge(a, b, {}), acc));
  }
}

/// Repeatedly merges interval runs until a single fully sorted list remains.
[[nodiscard]] std::vector<AlVal> xa_air_ra_msort_outer(std::vector<AlVal> runs) {
  if (al_list_empty(runs)) {
    return {};
  } else if (al_list_empty(al_tail(runs))) {
    return al_head(runs);
  } else {
    return xa_air_ra_msort_outer(xa_air_ra_msort_pass(runs, {}));
  }
}

/// Stable, tail-recursive bottom-up natural merge sort ordering live intervals by (start, vreg ID).
[[nodiscard]] std::vector<AlVal> xa_air_ra_sort(std::vector<AlVal> xs, [[maybe_unused]] auto cmp_kind) {
  if (al_list_empty(xs) || al_list_empty(al_tail(xs))) {
    return xs;
  } else {
    return xa_air_ra_msort_outer(xa_air_ra_ivsort_runs(xs, nullptr));
  }
}

/// Collapses adjacent duplicate integers in an already-sorted list.
[[nodiscard]] XaAirRaIset xa_air_ra_dedup_sorted_int_loop(XaAirRaIset xs, int64_t prev, bool has_prev, XaAirRaIset acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else {
    const auto x = al_head(xs);
    if (has_prev && (x == prev)) {
      return xa_air_ra_dedup_sorted_int_loop(al_tail(xs), prev, has_prev, acc);
    } else {
      return xa_air_ra_dedup_sorted_int_loop(al_tail(xs), x, true, al_cons(x, acc));
    }
  }
}

/// Collects an ascending (non-decreasing) integer run from `xs` after `prev`, reversed in `acc`; returns
/// `(reversed-run . rest)`.
[[nodiscard]] AlVal xa_air_ra_isort_asc(auto xs, auto prev, auto acc) {
  if (al_is_null(xs) || (al_head(xs) < prev)) {
    return al_cons(acc, xs);
  } else {
    return xa_air_ra_isort_asc(al_tail(xs), al_head(xs), al_cons(al_head(xs), acc));
  }
}

/// Collects a strictly descending integer run (accumulated ascending); returns `(run . rest)`.
[[nodiscard]] AlVal xa_air_ra_isort_desc(auto xs, auto prev, auto acc) {
  if (al_is_pair(xs) && (al_head(xs) < prev)) {
    return xa_air_ra_isort_desc(al_tail(xs), al_head(xs), al_cons(al_head(xs), acc));
  } else {
    return al_cons(acc, xs);
  }
}

/// Natural ascending runs of an integer list, in order.
[[nodiscard]] AlVal xa_air_ra_isort_runs(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_tail(xs)) && (al_head(al_tail(xs)) < al_head(xs))) {
    const auto r = xa_air_ra_isort_desc(al_tail(xs), al_head(xs), al_list(al_head(xs)));
    return xa_air_ra_isort_runs(al_tail(r), al_cons(al_head(r), acc));
  } else {
    const auto r = xa_air_ra_isort_asc(al_tail(xs), al_head(xs), al_list(al_head(xs)));
    return xa_air_ra_isort_runs(al_tail(r), al_cons(al_reverse(al_head(r)), acc));
  }
}

/// Merge of two ascending integer lists.
[[nodiscard]] AlVal xa_air_ra_isort_merge(auto a, auto b, auto acc) {
  if (al_is_null(a)) {
    return xa_rev_prepend(acc, b);
  } else if (al_is_null(b)) {
    return xa_rev_prepend(acc, a);
  } else if (al_head(b) < al_head(a)) {
    return xa_air_ra_isort_merge(a, al_tail(b), al_cons(al_head(b), acc));
  } else {
    return xa_air_ra_isort_merge(al_tail(a), b, al_cons(al_head(a), acc));
  }
}

/// One pairwise merge pass over integer runs.
[[nodiscard]] AlVal xa_air_ra_isort_pass(auto runs, auto acc) {
  if (al_is_null(runs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_tail(runs))) {
    return al_reverse(al_cons(al_head(runs), acc));
  } else {
    return xa_air_ra_isort_pass(
      al_tail(al_tail(runs)),
      al_cons(xa_air_ra_isort_merge(al_head(runs), al_head(al_tail(runs)), nullptr), acc)
    );
  }
}

/// Merges integer runs until one remains.
[[nodiscard]] AlVal xa_air_ra_isort_outer(auto runs) {
  if (al_is_null(al_tail(runs))) {
    return al_head(runs);
  } else {
    return xa_air_ra_isort_outer(xa_air_ra_isort_pass(runs, nullptr));
  }
}

/// Ascending natural merge sort of an integer list, specialized (no comparator call) for vreg sets.
[[nodiscard]] AlVal xa_air_ra_isort(auto xs) {
  if (al_is_null(xs) || al_is_null(al_tail(xs))) {
    return xs;
  } else {
    return xa_air_ra_isort_outer(xa_air_ra_isort_runs(xs, nullptr));
  }
}

/// Canonicalizes an arbitrary integer list into a sorted, deduplicated integer set.
[[nodiscard]] XaAirRaIset xa_air_ra_iset_from_list(XaAirRaIset xs) {
  if (al_list_empty(xs)) {
    return {};
  } else {
    return xa_air_ra_dedup_sorted_int_loop(xa_air_ra_isort(xs), int64_t{0}, false, {});
  }
}

/// Iterative tail-recursive skew min-heap: node = (vec key val left right)
/// Min-heap ordering comparator breaking key ties deterministically on numeric values.
[[nodiscard]] bool xa_air_ra_heap_lt(int64_t k1, auto v1, int64_t k2, auto v2) {
  if (k1 == k2) {
    if (al_is_int(v1) && al_is_int(v2)) {
      return (v1 < v2);
    } else {
      return false;
    }
  } else {
    return (k1 < k2);
  }
}

/// Rebuilds skew-heap nodes along the merge spine while swapping children to preserve amortized balance.
[[nodiscard]] AlVal xa_air_ra_heap_up(auto acc, std::vector<AlVal> stk) {
  if (al_list_empty(stk)) {
    return acc;
  } else {
    const auto fr = al_head(stk);
    return xa_air_ra_heap_up(
      std::vector<AlVal>{al_at_c<0>(fr), al_at_c<1>(fr), acc, al_at_c<2>(fr)},
      al_tail(stk)
    );
  }
}

/// Iteratively descends the right spines of two skew heaps onto an explicit continuation stack.
[[nodiscard]] AlVal xa_air_ra_heap_down(auto h1, auto h2, std::vector<AlVal> stk) {
  if (al_is_null(h1)) {
    return xa_air_ra_heap_up(h2, stk);
  } else if (al_is_null(h2)) {
    return xa_air_ra_heap_up(h1, stk);
  } else if (xa_air_ra_heap_lt(al_at_c<0>(h1), al_at_c<1>(h1), al_at_c<0>(h2), al_at_c<1>(h2))) {
    return xa_air_ra_heap_down(
      al_at_c<3>(h1),
      h2,
      al_cons(std::vector<AlVal>{al_at_c<0>(h1), al_at_c<1>(h1), al_at_c<2>(h1)}, stk)
    );
  } else {
    return xa_air_ra_heap_down(
      h1,
      al_at_c<3>(h2),
      al_cons(std::vector<AlVal>{al_at_c<0>(h2), al_at_c<1>(h2), al_at_c<2>(h2)}, stk)
    );
  }
}

/// Merges two skew min-heaps in amortized O(log n) for spill-slot expiration and recycling.
[[nodiscard]] AlVal xa_air_ra_heap_merge(auto h1, auto h2) {
  if (al_is_null(h1)) {
    return h2;
  } else if (al_is_null(h2)) {
    return h1;
  } else {
    return xa_air_ra_heap_down(h1, h2, {});
  }
}

/// Inserts a `(key, val)` entry into the skew min-heap by merging a singleton node.
[[nodiscard]] std::vector<AlVal> xa_air_ra_heap_push(auto h, int64_t k, auto v) {
  return xa_air_ra_heap_merge(h, std::vector<AlVal>{k, v, nullptr, nullptr});
}

/// Reads the minimum key at the root of a non-empty skew min-heap.
[[nodiscard]] int64_t xa_air_ra_heap_min_key(std::vector<AlVal> h) {
  return al_at_c<0>(h);
}

/// Reads the payload value associated with the root of a non-empty skew min-heap.
[[nodiscard]] AlVal xa_air_ra_heap_min_val(std::vector<AlVal> h) {
  return al_at_c<1>(h);
}

/// Removes the minimum root node by merging its left and right sub-heaps.
[[nodiscard]] AlVal xa_air_ra_heap_pop(std::vector<AlVal> h) {
  return xa_air_ra_heap_merge(al_at_c<2>(h), al_at_c<3>(h));
}

/// Binary search on sorted int vector: returns t iff any x in v satisfies lo < x < hi
[[nodiscard]] bool xa_air_ra_vec_any_between_loop(XaAirRaIntVec v, int64_t lo, int64_t hi, int64_t l, int64_t r) {
  if (l > r) {
    return false;
  } else {
    const auto mid = al_shr(al_fx_add(l, r), int64_t{1});
    const auto x = al_vec_ref(v, mid);
    if (x <= lo) {
      return xa_air_ra_vec_any_between_loop(v, lo, hi, al_fx_add(mid, int64_t{1}), r);
    } else if (x >= hi) {
      return xa_air_ra_vec_any_between_loop(v, lo, hi, l, al_fx_sub(mid, int64_t{1}));
    } else {
      return true;
    }
  }
}

/// Entry point checking via binary search whether any sorted position lies strictly inside `(lo, hi)`.
/// Used to detect safepoint, call, and register-clobber crossings over a live interval.
[[nodiscard]] bool xa_air_ra_vec_any_between_p(auto v, int64_t lo, int64_t hi) {
  if (al_is_null(v) || (al_len(v) == int64_t{0}) || (al_fx_add(lo, int64_t{1}) >= hi)) {
    return false;
  } else {
    return xa_air_ra_vec_any_between_loop(
      al_narrow<XaAirRaIntVec>(v),
      lo,
      hi,
      int64_t{0},
      al_fx_sub(al_len(v), int64_t{1})
    );
  }
}

/// Binary search over sorted int vector index range [l, r): index of the first element strictly greater than `x`
/// (`r` when none is).
[[nodiscard]] int64_t xa_air_ra_vec_first_gt(XaAirRaIntVec v, int64_t x, int64_t l, int64_t r) {
  if (l >= r) {
    return l;
  } else {
    const auto mid = al_shr(al_fx_add(l, r), int64_t{1});
    if (al_vec_ref(v, mid) <= x) {
      return xa_air_ra_vec_first_gt(v, x, al_fx_add(mid, int64_t{1}), r);
    } else {
      return xa_air_ra_vec_first_gt(v, x, l, mid);
    }
  }
}

/// Membership test on a sorted int vector (nil or empty vectors contain nothing).
[[nodiscard]] bool xa_air_ra_vec_has_p(auto v, int64_t x) {
  if (al_is_null(v) || (al_len(v) == int64_t{0})) {
    return false;
  } else {
    const auto k = xa_air_ra_vec_first_gt(
      al_narrow<XaAirRaIntVec>(v),
      al_fx_sub(x, int64_t{1}),
      int64_t{0},
      al_len(v)
    );
    return ((k < al_len(v)) && (al_vec_ref(v, k) == x));
  }
}

/// Constructs a target register descriptor with pre-indexed class maps and combined unprotected pools, plus the
/// register numbering the linear scan works in (slots 23..27: index -> name vector, name -> index map, caller-saved
/// mask, and the ten candidate pools as index lists with their masks, see xa-air-ra-lx-cand-code).
[[nodiscard]] std::vector<AlVal> xa_air_ra_mk_target(std::string name, XaAirRaRegList root, XaAirRaRegList rawsave, XaAirRaRegList scratch, XaAirRaRegList fp, XaAirRaRegList fpsave, XaAirRaRegList pinned, XaAirRaRegList reserved, int64_t stack_align, XaAirRaRegList args, XaAirRaRegList rets) {
  const auto names = xa_append_fast(
    root,
    xa_append_fast(rawsave, xa_append_fast(scratch, xa_append_fast(fp, fpsave)))
  );
  [[maybe_unused]] const auto _lim = [&]() -> AlVal {
    if (xa_list_len(names) > int64_t{60}) {
      throw std::runtime_error(al_str(al_cat("air-ra: more than 60 allocatable registers on ", name)));
    } else {
      return nullptr;
    }
  }();
  const auto idx_m = xa_air_ra_map_from_list(names);
  const auto pools = al_list(
    root,
    xa_append_fast(scratch, root),
    rawsave,
    xa_append_fast(rawsave, root),
    xa_append_fast(scratch, rawsave),
    xa_append_fast(xa_append_fast(scratch, rawsave), root),
    fpsave,
    xa_append_fast(fp, fpsave),
    fp,
    xa_append_fast(root, scratch)
  );
  const auto ipools = xa_air_ra_tgt_idx_pools(pools, idx_m, nullptr);
  return std::vector<AlVal>{
    al_sym("ra-target"),
    name,
    root,
    rawsave,
    scratch,
    fp,
    fpsave,
    pinned,
    reserved,
    stack_align,
    args,
    rets,
    xa_air_ra_map_from_list(root),
    xa_air_ra_map_from_list(rawsave),
    xa_air_ra_map_from_list(scratch),
    xa_air_ra_map_from_list(fp),
    xa_air_ra_map_from_list(fpsave),
    xa_air_ra_map_from_list(pinned),
    xa_air_ra_map_from_list(reserved),
    xa_append_fast(scratch, root),
    xa_append_fast(scratch, rawsave),
    xa_append_fast(fp, fpsave),
    xa_append_fast(scratch, fp),
    xa_air_list_to_vec(names),
    idx_m,
    xa_air_ra_tgt_idx_mask(xa_append_fast(scratch, fp), idx_m, int64_t{0}),
    xa_air_list_to_vec(ipools),
    xa_air_list_to_vec(xa_air_ra_tgt_pool_masks(ipools, nullptr)),
  };
}

/// Register indices of every name list in `pools`, in order (names outside the numbering are dropped).
[[nodiscard]] AlVal xa_air_ra_tgt_idx_pools(auto pools, auto idx_m, auto acc) {
  if (al_is_null(pools)) {
    return al_reverse(acc);
  } else {
    return xa_air_ra_tgt_idx_pools(
      al_tail(pools),
      idx_m,
      al_cons(xa_air_ra_tgt_idx_list(al_head(pools), idx_m, nullptr), acc)
    );
  }
}

/// Register indices of a name list, in order.
[[nodiscard]] AlVal xa_air_ra_tgt_idx_list(auto regs, auto idx_m, auto acc) {
  if (al_is_null(regs)) {
    return al_reverse(acc);
  } else {
    const auto i = al_get(idx_m, al_head(regs));
    return xa_air_ra_tgt_idx_list(
      al_tail(regs),
      idx_m,
      al_if(al_is_null(i), [&]() { return acc; }, [&]() { return al_cons(i, acc); })
    );
  }
}

/// Fixnum register mask of a name list.
[[nodiscard]] AlVal xa_air_ra_tgt_idx_mask(auto regs, auto idx_m, auto acc) {
  if (al_is_null(regs)) {
    return acc;
  } else {
    const auto i = al_get(idx_m, al_head(regs));
    return xa_air_ra_tgt_idx_mask(
      al_tail(regs),
      idx_m,
      al_if(al_is_null(i), [&]() { return acc; }, [&]() { return (acc | al_shl(int64_t{1}, i)); })
    );
  }
}

/// Fixnum masks of index lists.
[[nodiscard]] AlVal xa_air_ra_tgt_pool_masks(auto ipools, auto acc) {
  if (al_is_null(ipools)) {
    return al_reverse(acc);
  } else {
    return xa_air_ra_tgt_pool_masks(
      al_tail(ipools),
      al_cons(xa_air_ra_idx_list_mask(al_head(ipools), int64_t{0}), acc)
    );
  }
}

/// Fixnum mask of a register index list.
[[nodiscard]] AlVal xa_air_ra_idx_list_mask(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_air_ra_idx_list_mask(al_tail(xs), (acc | al_shl(int64_t{1}, al_head(xs))));
  }
}

/// Accessor for the target architecture name (e.g. `"x86-64"` or `"aarch64"`).
[[nodiscard]] std::string xa_air_ra_tgt_name(std::vector<AlVal> tgt) {
  return al_at_c<1>(tgt);
}

/// Accessor for callee-saved GPRs scanned as GC roots across safepoints.
[[nodiscard]] XaAirRaRegList xa_air_ra_tgt_root(std::vector<AlVal> tgt) {
  return al_at_c<2>(tgt);
}

/// Accessor for callee-saved GPRs reserved for raw non-GC integers across calls/safepoints.
[[nodiscard]] XaAirRaRegList xa_air_ra_tgt_rawsave(std::vector<AlVal> tgt) {
  return al_at_c<3>(tgt);
}

/// Accessor for caller-saved GPRs clobbered across calls and safepoints.
[[nodiscard]] XaAirRaRegList xa_air_ra_tgt_scratch(std::vector<AlVal> tgt) {
  return al_at_c<4>(tgt);
}

/// Accessor for caller-saved FP/SIMD registers clobbered across calls and safepoints.
[[nodiscard]] XaAirRaRegList xa_air_ra_tgt_fp(std::vector<AlVal> tgt) {
  return al_at_c<5>(tgt);
}

/// Accessor for callee-saved FP registers preserved across calls and safepoints.
[[nodiscard]] XaAirRaRegList xa_air_ra_tgt_fpsave(std::vector<AlVal> tgt) {
  return al_at_c<6>(tgt);
}

/// Accessor for dedicated scratch registers reserved for parallel-copy cycle breaking and fixups.
[[nodiscard]] XaAirRaRegList xa_air_ra_tgt_reserved(std::vector<AlVal> tgt) {
  return al_at_c<8>(tgt);
}

/// Accessor for the target's minimum stack frame alignment in bytes (8 on x86-64, 16 on AArch64).
[[nodiscard]] int64_t xa_air_ra_tgt_stack_align(std::vector<AlVal> tgt) {
  return al_at_c<9>(tgt);
}

/// Accessor for the ordered integer ABI argument registers used when lowering call uses.
[[nodiscard]] XaAirRaRegList xa_air_ra_tgt_args(std::vector<AlVal> tgt) {
  return al_at_c<10>(tgt);
}

/// Accessor for the ordered integer ABI return registers used when lowering call/ret defs.
[[nodiscard]] XaAirRaRegList xa_air_ra_tgt_rets(std::vector<AlVal> tgt) {
  return al_at_c<11>(tgt);
}

/// Accessor for the pre-concatenated `scratch + fp` caller-saved register clobber list.
[[nodiscard]] XaAirRaRegList xa_air_ra_tgt_all_caller(std::vector<AlVal> tgt) {
  return al_at_c<22>(tgt);
}

/// Accessor for the allocatable register names by linear-scan register index (root, rawsave, scratch, fp, fpsave).
[[nodiscard]] std::vector<AlVal> xa_air_ra_tgt_reg_names(std::vector<AlVal> tgt) {
  return al_at_c<23>(tgt);
}

/// Accessor for the register name -> linear-scan index map.
[[nodiscard]] AlVal xa_air_ra_tgt_reg_idx_map(std::vector<AlVal> tgt) {
  return al_at_c<24>(tgt);
}

/// Accessor for the fixnum mask of the caller-saved registers (scratch and fp) a call or default safepoint clobbers.
[[nodiscard]] int64_t xa_air_ra_tgt_caller_mask(std::vector<AlVal> tgt) {
  return al_at_c<25>(tgt);
}

/// Accessor for the ten candidate pools as register index lists (see xa-air-ra-lx-cand-code for the numbering).
[[nodiscard]] std::vector<AlVal> xa_air_ra_tgt_idx_pools_vec(std::vector<AlVal> tgt) {
  return al_at_c<26>(tgt);
}

/// Accessor for the fixnum masks of the ten candidate pools.
[[nodiscard]] std::vector<AlVal> xa_air_ra_tgt_pool_mask_vec(std::vector<AlVal> tgt) {
  return al_at_c<27>(tgt);
}

/// O(1) predicate testing whether a physical register belongs to the target's GC root class.
[[nodiscard]] bool xa_air_ra_tgt_is_root_p(std::vector<AlVal> tgt, auto r) {
  return al_has(al_at_c<12>(tgt), r);
}

/// O(1) predicate testing whether a physical register belongs to the callee-saved raw GPR class.
[[nodiscard]] bool xa_air_ra_tgt_is_rawsave_p(std::vector<AlVal> tgt, auto r) {
  return al_has(al_at_c<13>(tgt), r);
}

/// O(1) predicate testing whether a physical register belongs to the caller-saved GPR class.
[[nodiscard]] bool xa_air_ra_tgt_is_scratch_p(std::vector<AlVal> tgt, auto r) {
  return al_has(al_at_c<14>(tgt), r);
}

/// O(1) predicate testing whether a physical register belongs to the caller-saved FP/SIMD class.
[[nodiscard]] bool xa_air_ra_tgt_is_fp_p(std::vector<AlVal> tgt, auto r) {
  return al_has(al_at_c<15>(tgt), r);
}

/// O(1) predicate testing whether a physical register belongs to the callee-saved FP class.
[[nodiscard]] bool xa_air_ra_tgt_is_fpsave_p(std::vector<AlVal> tgt, auto r) {
  return al_has(al_at_c<16>(tgt), r);
}

/// O(1) predicate testing whether a physical register is runtime-pinned and forbidden to RA.
[[nodiscard]] bool xa_air_ra_tgt_is_pinned_p(std::vector<AlVal> tgt, auto r) {
  return al_has(al_at_c<17>(tgt), r);
}

/// O(1) predicate testing whether a physical register is reserved for lowering temporaries.
[[nodiscard]] bool xa_air_ra_tgt_is_reserved_p(std::vector<AlVal> tgt, auto r) {
  return al_has(al_at_c<18>(tgt), r);
}

/// Classifies a physical register name into its target register class symbol for legality checks.
[[nodiscard]] AlSym xa_air_ra_tgt_reg_class(std::vector<AlVal> tgt, auto r) {
  if (xa_air_ra_tgt_is_root_p(tgt, r)) {
    return al_sym("root");
  } else if (xa_air_ra_tgt_is_rawsave_p(tgt, r)) {
    return al_sym("rawsave");
  } else if (xa_air_ra_tgt_is_scratch_p(tgt, r)) {
    return al_sym("scratch");
  } else if (xa_air_ra_tgt_is_fp_p(tgt, r)) {
    return al_sym("fp");
  } else if (xa_air_ra_tgt_is_fpsave_p(tgt, r)) {
    return al_sym("fpsave");
  } else if (xa_air_ra_tgt_is_pinned_p(tgt, r)) {
    return al_sym("pinned");
  } else if (xa_air_ra_tgt_is_reserved_p(tgt, r)) {
    return al_sym("reserved");
  } else {
    return al_sym("unknown");
  }
}

/// Shared x86-64 target descriptor builder parameterized by root, volatile-FP, pinned and reserved register sets.
// local
[[nodiscard]] AlVal xa_air_ra_mk_target_x64(auto roots, auto fps, auto pinned, auto reserved) {
  return xa_air_ra_mk_target(
    "x86-64",
    al_narrow<XaAirRaRegList>(roots),
    {},
    XaAirRaRegList{"rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10"},
    al_narrow<XaAirRaRegList>(fps),
    {},
    al_narrow<XaAirRaRegList>(pinned),
    al_narrow<XaAirRaRegList>(reserved),
    int64_t{8},
    XaAirRaRegList{"rdi", "rsi", "rdx", "rcx", "r8", "r9"},
    XaAirRaRegList{"rax", "rdx", "rcx", "r8"}
  );
}

/// Defines the x86-64 target register descriptor (root `rbx/r14/r15`, pinned `r12/r13/rbp/rsp`, reserved `r11` and
/// the scalar FP scratch `xmm15`, which every SysV caller-saved lowering temporary may clobber without a save).
[[nodiscard]] AlVal xa_air_ra_target_x64() {
  return xa_air_ra_mk_target_x64(
    al_list("rbx", "r14", "r15"),
    al_list(
      "xmm0",
      "xmm1",
      "xmm2",
      "xmm3",
      "xmm4",
      "xmm5",
      "xmm6",
      "xmm7",
      "xmm8",
      "xmm9",
      "xmm10",
      "xmm11",
      "xmm12",
      "xmm13",
      "xmm14"
    ),
    al_list("r12", "r13", "rbp", "rsp"),
    al_list("r11", "xmm15")
  );
}

/// Defines the x86-64 r15-pinned-TC descriptor (x86-64 Android: root `rbx/r14`, pinned `r12/r13/r15/rbp/rsp`, reserved
/// `r11` and the FP scratch `xmm15`).
[[nodiscard]] AlVal xa_air_ra_target_x64_r15() {
  return xa_air_ra_mk_target_x64(
    al_list("rbx", "r14"),
    al_list(
      "xmm0",
      "xmm1",
      "xmm2",
      "xmm3",
      "xmm4",
      "xmm5",
      "xmm6",
      "xmm7",
      "xmm8",
      "xmm9",
      "xmm10",
      "xmm11",
      "xmm12",
      "xmm13",
      "xmm14"
    ),
    al_list("r12", "r13", "r15", "rbp", "rsp"),
    al_list("r11", "xmm15")
  );
}

/// Defines the Windows x64 descriptor (root `rbx/r14`, pinned `r12/r13/r15/rbp/rsp`, volatile FP `xmm0..xmm5` only;
/// `xmm15` is callee-saved there, so lowering temporaries keep saving it).
[[nodiscard]] AlVal xa_air_ra_target_win64() {
  return xa_air_ra_mk_target_x64(
    al_list("rbx", "r14"),
    al_list("xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5"),
    al_list("r12", "r13", "r15", "rbp", "rsp"),
    al_list("r11")
  );
}

/// Defines the x86-64 no-heap-regs descriptor unlocking `r12`/`r13` as callee-saved GPRs (`rbx/r14/r15/r12/r13`;
/// reserved `r11` and the FP scratch `xmm15`, as in `xa-air-ra-target-x64`).
[[nodiscard]] AlVal xa_air_ra_target_x64_nhr() {
  return xa_air_ra_mk_target_x64(
    al_list("rbx", "r14", "r15", "r12", "r13"),
    al_list(
      "xmm0",
      "xmm1",
      "xmm2",
      "xmm3",
      "xmm4",
      "xmm5",
      "xmm6",
      "xmm7",
      "xmm8",
      "xmm9",
      "xmm10",
      "xmm11",
      "xmm12",
      "xmm13",
      "xmm14"
    ),
    al_list("rbp", "rsp"),
    al_list("r11", "xmm15")
  );
}

/// Defines the x86-64 r15-pinned-TC no-heap-regs descriptor (`rbx/r14/r12/r13`, pinned `r15/rbp/rsp`, reserved `r11`
/// and the FP scratch `xmm15`).
[[nodiscard]] AlVal xa_air_ra_target_x64_r15_nhr() {
  return xa_air_ra_mk_target_x64(
    al_list("rbx", "r14", "r12", "r13"),
    al_list(
      "xmm0",
      "xmm1",
      "xmm2",
      "xmm3",
      "xmm4",
      "xmm5",
      "xmm6",
      "xmm7",
      "xmm8",
      "xmm9",
      "xmm10",
      "xmm11",
      "xmm12",
      "xmm13",
      "xmm14"
    ),
    al_list("r15", "rbp", "rsp"),
    al_list("r11", "xmm15")
  );
}

/// Defines the Windows x64 no-heap-regs descriptor (`rbx/r14/r12/r13`, pinned `r15/rbp/rsp`, volatile FP `xmm0..xmm5`;
/// `xmm15` stays callee-saved, as in `xa-air-ra-target-win64`).
[[nodiscard]] AlVal xa_air_ra_target_win64_nhr() {
  return xa_air_ra_mk_target_x64(
    al_list("rbx", "r14", "r12", "r13"),
    al_list("xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5"),
    al_list("r15", "rbp", "rsp"),
    al_list("r11")
  );
}

/// Map an x86-64 RA target descriptor to its matching no-heap-regs twin (unlocking `r12`/`r13`), or unchanged if already unlocked/non-x64.
[[nodiscard]] AlVal xa_air_ra_target_x64_for_nhr(auto tgt) {
  if (al_is_null(tgt) ||
    (!(al_equal(xa_air_ra_tgt_name(al_narrow<std::vector<AlVal>>(tgt)), "x86-64")))) {
    return tgt;
  } else if ((!(xa_air_ra_tgt_is_pinned_p(al_narrow<std::vector<AlVal>>(tgt), "r12"))) &&
    (!(xa_air_ra_tgt_is_pinned_p(al_narrow<std::vector<AlVal>>(tgt), "r13")))) {
    return tgt;
  } else if (xa_list_len(xa_air_ra_tgt_fp(al_narrow<std::vector<AlVal>>(tgt))) <= int64_t{6}) {
    return xa_air_ra_target_win64_nhr();
  } else if (xa_air_ra_tgt_is_pinned_p(al_narrow<std::vector<AlVal>>(tgt), "r15")) {
    return xa_air_ra_target_x64_r15_nhr();
  } else {
    return xa_air_ra_target_x64_nhr();
  }
}

/// Select the appropriate x86-64 RA target descriptor for a canonical target descriptor (or nil for default Linux).
[[nodiscard]] AlVal xa_air_ra_target_for_x64_td(auto td) {
  if ((!al_is_null(td)) && al_truthy(xa_tgt_win64_abi_p(td))) {
    return xa_air_ra_target_win64();
  } else if ((!al_is_null(td)) && al_truthy(xa_tgt_tc_r15_p(td))) {
    return xa_air_ra_target_x64_r15();
  } else {
    return xa_air_ra_target_x64();
  }
}

/// Defines the AArch64 target register descriptor (root `x19..x22`, rawsave `x23..x25`, fpsave `d8..d15`, reserved `x16/x17`).
[[nodiscard]] AlVal xa_air_ra_target_a64() {
  return xa_air_ra_mk_target(
    "aarch64",
    XaAirRaRegList{"x19", "x20", "x21", "x22"},
    XaAirRaRegList{"x23", "x24", "x25"},
    XaAirRaRegList{
      "x0",
      "x1",
      "x2",
      "x3",
      "x4",
      "x5",
      "x6",
      "x7",
      "x8",
      "x9",
      "x10",
      "x11",
      "x12",
      "x13",
      "x14",
      "x15",
    },
    XaAirRaRegList{
      "d0",
      "d1",
      "d2",
      "d3",
      "d4",
      "d5",
      "d6",
      "d7",
      "d16",
      "d17",
      "d18",
      "d19",
      "d20",
      "d21",
      "d22",
      "d23",
      "d24",
      "d25",
      "d26",
      "d27",
      "d28",
      "d29",
    },
    XaAirRaRegList{"d8", "d9", "d10", "d11", "d12", "d13", "d14", "d15"},
    XaAirRaRegList{"x26", "x27", "x28", "x29", "x30", "sp", "x18"},
    XaAirRaRegList{"x16", "x17"},
    int64_t{16},
    XaAirRaRegList{"x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"},
    XaAirRaRegList{"x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"}
  );
}

/// vreg: (vec vid name rep-type)
/// Constructs a virtual register record after normalizing its AIR representation type.
[[nodiscard]] AlVal xa_air_ra_mk_vreg(auto vid, auto name, auto rep_type) {
  return std::vector<AlVal>{vid, name, xa_air_ra_norm_rep(rep_type)};
}

/// Accessor for the dense integer virtual register ID.
[[nodiscard]] AlVal xa_air_ra_vreg_id(auto v) {
  return al_at_c<0>(v);
}

/// Accessor for the source AIR variable name associated with a vreg.
[[nodiscard]] AlVal xa_air_ra_vreg_name(auto v) {
  return al_at_c<1>(v);
}

/// Accessor for the normalized representation string (`"val"`, `"i64"`, `"f64"`, `"ptr"`, `"b1"`, `"simd"`).
[[nodiscard]] AlVal xa_air_ra_vreg_rep(auto v) {
  return al_at_c<2>(v);
}

/// use / def operands
/// Constructs an instruction use operand pairing a vreg ID with its register constraint.
[[nodiscard]] AlVal xa_air_ra_mk_use(auto vid, auto constraint) {
  return std::vector<AlVal>{al_sym("use"), vid, constraint};
}

/// Constructs an instruction def operand pairing a vreg ID with its register/tied/early constraint.
[[nodiscard]] AlVal xa_air_ra_mk_def(auto vid, auto constraint) {
  return std::vector<AlVal>{al_sym("def"), vid, constraint};
}

/// minst: (vec op uses defs clobbers flags)
/// flags bitmask: 1=safepoint, 2=call, 4=flag-def, 8=flag-use,
///                16=arena-enter, 32=arena-exit, 64=catch-enter, 128=catch-exit
[[nodiscard]] AlVal xa_air_ra_mk_minst(auto op, auto uses, auto defs, auto clobbers, auto flags) {
  return std::vector<AlVal>{op, uses, defs, clobbers, flags};
}

/// Accessor for the list of physical registers explicitly clobbered by a MIR instruction.
[[nodiscard]] AlVal xa_air_ra_minst_clobbers(auto mi) {
  return al_at_c<3>(mi);
}

/// Accessor for the MIR instruction's effect/control bitmask (safepoint, call, flags, arena, catch).
[[nodiscard]] AlVal xa_air_ra_minst_flags(auto mi) {
  return al_at_c<4>(mi);
}

/// mblk: (vec bid name cold-p params minsts succs edge-copies handler-p)
/// Constructs a standard (non-handler) MIR basic block with its instructions stored as a vector.
[[nodiscard]] AlVal xa_air_ra_mk_mblk(auto bid, auto name, auto cold_p, auto params, auto minsts, auto succs, auto edge_copies) {
  return std::vector<AlVal>{
    bid,
    name,
    cold_p,
    params,
    xa_air_ra_to_vec(minsts),
    succs,
    edge_copies,
    nullptr,
  };
}

/// Constructs a MIR basic block with an explicit catch-handler flag for must-spill enforcement.
[[nodiscard]] AlVal xa_air_ra_mk_mblk_h(auto bid, auto name, auto cold_p, auto handler_p, auto params, auto minsts, auto succs, auto edge_copies) {
  return std::vector<AlVal>{
    bid,
    name,
    cold_p,
    params,
    xa_air_ra_to_vec(minsts),
    succs,
    edge_copies,
    (!al_is_null(handler_p)),
  };
}

/// Constructs a MIR basic block with an explicit catch-handler flag and optional `h.catch.enter` target list
/// `((inst-idx . handler-bid) ...)` so arena-CFG analysis snapshots each handler's entry stack at `h.catch.enter`.
/// Every successor of a block built here is a normal successor; one with abnormal catch edges uses
/// xa-air-ra-mk-mblk-hca.
[[nodiscard]] AlVal xa_air_ra_mk_mblk_hc(auto bid, auto name, auto cold_p, auto handler_p, auto params, auto minsts, auto succs, auto edge_copies, auto catch_enters) {
  if (al_is_pair(catch_enters)) {
    return std::vector<AlVal>{
      bid,
      name,
      cold_p,
      params,
      xa_air_ra_to_vec(minsts),
      succs,
      edge_copies,
      (!al_is_null(handler_p)),
      catch_enters,
    };
  } else {
    return std::vector<AlVal>{
      bid,
      name,
      cold_p,
      params,
      xa_air_ra_to_vec(minsts),
      succs,
      edge_copies,
      (!al_is_null(handler_p)),
    };
  }
}

/// Constructs a MIR basic block whose normal successors `norm-succs` (ascending, a subset of `succs`) are given
/// explicitly, for hand-built fixtures: `succs` minus `norm-succs` are abnormal catch edges, and slot 9 keeps the
/// normal successors only when some successor is reached solely by such an edge.
[[nodiscard]] AlVal xa_air_ra_mk_mblk_hn(auto bid, auto name, auto cold_p, auto handler_p, auto params, auto minsts, auto succs, auto norm_succs, auto edge_copies, auto catch_enters) {
  if (!(al_eq(norm_succs, succs) ||
    xa_air_ra_iset_eq_p(al_narrow<XaAirRaIset>(norm_succs), al_narrow<XaAirRaIset>(succs)))) {
    return xa_air_ra_mk_mblk_hca(
      bid,
      name,
      cold_p,
      handler_p,
      params,
      minsts,
      succs,
      edge_copies,
      catch_enters,
      norm_succs
    );
  } else {
    return xa_air_ra_mk_mblk_hc(
      bid,
      name,
      cold_p,
      handler_p,
      params,
      minsts,
      succs,
      edge_copies,
      catch_enters
    );
  }
}

/// Constructs a MIR basic block carrying both `catch-enters` and the exact normal successor list `norm-succs`
/// (excluding abnormal catch-unwind edges) whenever abnormal edges are present on the block.
[[nodiscard]] AlVal xa_air_ra_mk_mblk_hca(auto bid, auto name, auto cold_p, auto handler_p, auto params, auto minsts, auto succs, auto edge_copies, auto catch_enters, auto norm_succs) {
  return std::vector<AlVal>{
    bid,
    name,
    cold_p,
    params,
    xa_air_ra_to_vec(minsts),
    succs,
    edge_copies,
    (!al_is_null(handler_p)),
    catch_enters,
    norm_succs,
  };
}

/// Accessor for the symbolic/string block label name.
[[nodiscard]] AlVal xa_air_ra_mblk_name(auto b) {
  return al_at_c<1>(b);
}

/// Accessor for the block's SSA parameter vreg IDs.
[[nodiscard]] AlVal xa_air_ra_mblk_params(auto b) {
  return al_at_c<3>(b);
}

/// Accessor for the block's vector of MIR instructions (including its lowered terminator).
[[nodiscard]] AlVal xa_air_ra_mblk_minsts(auto b) {
  return al_at_c<4>(b);
}

/// Returns the ascending `((inst-idx . handler-bid) ...)` list of `h.catch.enter` targets in `b`, or nil.
[[nodiscard]] AlVal xa_air_ra_mblk_catch_enters(auto b) {
  if (al_len(b) > int64_t{8}) {
    return al_at_c<8>(b);
  } else {
    return nullptr;
  }
}

/// Returns true when the block carries an explicit normal-successor list (slot 9) separate from abnormal catch edges.
[[nodiscard]] AlVal xa_air_ra_mblk_has_norm_succs_p(auto b) {
  return (al_len(b) > int64_t{9});
}

/// Returns the block's normal CFG successor IDs (excluding abnormal catch-unwind edges when slot 9 is populated).
[[nodiscard]] AlVal xa_air_ra_mblk_norm_succs(auto b) {
  if (al_len(b) > int64_t{9}) {
    return al_at_c<9>(b);
  } else {
    return al_at_c<5>(b);
  }
}

/// mfn: (vec 'ra-mfn name vregs blks has-safepoint has-catch attrs)
/// Constructs a MIR function record with vreg and block vectors plus safepoint/catch summary flags.
[[nodiscard]] AlVal xa_air_ra_mk_mfn(auto name, auto vregs, auto blks, auto has_safepoint, auto has_catch, auto attrs) {
  return std::vector<AlVal>{
    al_sym("ra-mfn"),
    name,
    xa_air_ra_to_vec(vregs),
    xa_air_ra_to_vec(blks),
    has_safepoint,
    has_catch,
    attrs,
  };
}

/// Accessor for the MIR function's vreg descriptor vector.
[[nodiscard]] AlVal xa_air_ra_mfn_vregs(auto f) {
  return al_at_c<2>(f);
}

/// Accessor for the MIR function's MIR basic block vector.
[[nodiscard]] AlVal xa_air_ra_mfn_blks(auto f) {
  return al_at_c<3>(f);
}

/// Accessor for whether the function contains any safepoint (forcing a GC-counted frame).
[[nodiscard]] AlVal xa_air_ra_mfn_has_safepoint(auto f) {
  return al_at_c<4>(f);
}

/// Canonicalizes AIR value types (including narrow ints, f32/f64, and vector forms) to allocator rep strings.
/// Already-canonical lowercase spellings (the common case) return without allocating a downcased copy.
[[nodiscard]] AlVal xa_air_ra_norm_rep(auto ty) {
  if (al_is_str(ty)) {
    if (al_equal(ty, "val")) {
      return "val";
    } else if (al_equal(ty, "i64")) {
      return "i64";
    } else if (al_equal(ty, "ptr")) {
      return "ptr";
    } else if (al_equal(ty, "f64")) {
      return "f64";
    } else if (al_equal(ty, "b1")) {
      return "b1";
    } else {
      return xa_air_ra_norm_rep_slow(ty);
    }
  } else if (al_is_sym(ty)) {
    return xa_air_ra_norm_rep(al_string_downcase(al_str(ty)));
  } else if (al_is_pair(ty) &&
    (al_equal(al_head(ty), al_sym("vec")) || al_equal(al_head(ty), al_sym("v")))) {
    return "simd";
  } else {
    return "val";
  }
}

/// Case-insensitive fallback of `xa-air-ra-norm-rep` for string types outside the canonical fast path.
[[nodiscard]] AlVal xa_air_ra_norm_rep_slow(auto ty) {
  const auto s = al_string_downcase(ty);
  if (al_equal(s, "val")) {
    return "val";
  } else if (al_equal(s, "i64") || al_equal(s, "i32") || al_equal(s, "i16") || al_equal(s, "i8")) {
    return "i64";
  } else if (al_equal(s, "f64") || al_equal(s, "f32")) {
    return "f64";
  } else if (al_equal(s, "ptr")) {
    return "ptr";
  } else if (al_equal(s, "b1")) {
    return "b1";
  } else if (al_equal(s, "simd")) {
    return "simd";
  } else {
    return "val";
  }
}

/// Maps a normalized rep string into the allocator's four register/spill classes: `val`, `fp`, `simd`, or `raw-int`.
[[nodiscard]] AlVal xa_air_ra_rep_kind(auto rep) {
  const auto nr = xa_air_ra_norm_rep(rep);
  if (al_equal(nr, "val")) {
    return al_sym("val");
  } else if (al_equal(nr, "f64")) {
    return al_sym("fp");
  } else if (al_equal(nr, "simd")) {
    return al_sym("simd");
  } else {
    return al_sym("raw-int");
  }
}

/// Vreg id of AIR variable `nm` in a name table: a name -> id map, or a function value table whose `(vid ty ...)` entries
/// carry the bridge ids (see `xa-air-ra-bridge-vregs-v`); nil when absent.
[[nodiscard]] AlVal xa_air_ra_vmap_get(auto vmap, auto nm) {
  const auto v = al_get(vmap, nm);
  if (al_is_pair(v)) {
    return al_head(v);
  } else {
    return v;
  }
}

/// Representation of vreg `vid` in a rep table: a vector indexed by vreg id, or a vid -> rep map; nil when absent.
[[nodiscard]] AlVal xa_air_ra_vrep_get(auto vrep, auto vid) {
  if (al_is_vec(vrep)) {
    if (al_is_int(vid) && (vid >= int64_t{0}) && (vid < al_len(vrep))) {
      return al_vec_ref(vrep, vid);
    } else {
      return nullptr;
    }
  } else {
    return al_get(vrep, vid);
  }
}

/// Bridge vregs for the ordered variables `vars` with no map insert per variable: `(list vmap vrep vregs)` with the same
/// ids as `xa-air-ra-bridge-vregs-loop`, where vrep is the rep vector indexed by vreg id and vmap is `valtbl` itself
/// when its entries already carry every variable's position as their id (a freshly rebuilt table holding exactly the
/// variables), else a name -> id map. Read both through `xa-air-ra-vmap-get` and `xa-air-ra-vrep-get`.
[[nodiscard]] AlVal xa_air_ra_bridge_vregs_v(auto vars, auto valtbl) {
  const auto r = xa_air_ra_bridge_vregs_scan(vars, valtbl, int64_t{0}, true, nullptr, nullptr);
  return al_list(
    al_if((al_truthy(al_at_c<0>(r)) && (!al_is_null(valtbl)) && (al_len(valtbl) == al_at_c<1>(r))), [&]() { return valtbl; }, [&]() { return xa_air_ra_bridge_vmap_loop(vars, int64_t{0}, {}); }),
    xa_air_list_to_vec(al_reverse(al_at_c<2>(r))),
    xa_air_list_to_vec(al_reverse(al_at_c<3>(r)))
  );
}

/// One pass of `xa-air-ra-bridge-vregs-v`: `(vec ok n reps-rev vregs-rev)`, `ok` while each variable's value-table
/// entry holds its own position as the id.
[[nodiscard]] AlVal xa_air_ra_bridge_vregs_scan(auto vars, auto valtbl, auto vid, auto ok, auto reps, auto acc) {
  if (al_is_null(vars)) {
    return std::vector<AlVal>{ok, vid, reps, acc};
  } else {
    const auto nm = al_head(vars);
    const auto ent = al_if(al_is_null(valtbl), [&]() { return nullptr; }, [&]() { return al_get(valtbl, nm); });
    const auto ty = al_nth(int64_t{1}, ent);
    const auto rep = xa_air_ra_norm_rep(al_if(al_is_null(ty), [&]() { return "val"; }, [&]() { return ty; }));
    return xa_air_ra_bridge_vregs_scan(
      al_tail(vars),
      valtbl,
      al_fx_add(vid, int64_t{1}),
      al_and(ok, [&]() -> AlVal { return (al_is_pair(ent) && al_eq(al_head(ent), vid)); }),
      al_cons(rep, reps),
      al_cons(std::vector<AlVal>{vid, nm, rep}, acc)
    );
  }
}

/// Name -> vreg id map of the ordered variables `vars` (a later duplicate name keeps the later id).
// !unique: vmap: !map, -> !map
[[nodiscard]] AlMap xa_air_ra_bridge_vmap_loop(auto vars, auto vid, AlMap vmap) {
  if (al_is_null(vars)) {
    return vmap;
  } else {
    return xa_air_ra_bridge_vmap_loop(
      al_tail(vars),
      al_fx_add(vid, int64_t{1}),
      al_put(vmap, al_head(vars), vid)
    );
  }
}

/// AIR -> Mock-MIR Bridge (xa-air-ra-from-air-fn)
/// Assigns dense sequential vreg IDs to ordered AIR variables and builds name-to-vid and vid-to-rep maps.
[[nodiscard]] AlVal xa_air_ra_bridge_vregs_loop(auto vars, auto valtbl, auto vid, auto vmap, auto vrep_m, auto acc) {
  if (al_is_null(vars)) {
    return al_list(vmap, vrep_m, xa_air_list_to_vec(al_reverse(acc)));
  } else {
    const auto nm = al_head(vars);
    const auto ty = al_nth(int64_t{1}, al_if(al_is_null(valtbl), [&]() { return nullptr; }, [&]() { return al_get(valtbl, nm); }));
    const auto rep = xa_air_ra_norm_rep(al_if(al_is_null(ty), [&]() { return "val"; }, [&]() { return ty; }));
    return xa_air_ra_bridge_vregs_loop(
      al_tail(vars),
      valtbl,
      al_fx_add(vid, int64_t{1}),
      al_put(vmap, nm, vid),
      al_put(vrep_m, vid, rep),
      al_cons(std::vector<AlVal>{vid, nm, rep}, acc)
    );
  }
}

/// Maps every AIR block label name to its dense integer block ID.
// !unique: bmap: !map, -> !map
[[nodiscard]] AlMap xa_air_ra_bridge_blk_map_loop(auto blocks, auto i, auto n, AlMap bmap) {
  if (i >= n) {
    return bmap;
  } else {
    const auto blk = xa_air_v_blk_at(blocks, i);
    const auto bname = xa_air_blk_name(blk);
    return xa_air_ra_bridge_blk_map_loop(
      blocks,
      al_fx_add(i, int64_t{1}),
      n,
      al_put(bmap, bname, i)
    );
  }
}

/// Resolves an AIR block's formal parameter names to their assigned MIR vreg IDs.
[[nodiscard]] AlVal xa_air_ra_bridge_param_vids(auto params, auto vmap, auto acc) {
  if (al_is_null(params)) {
    return al_reverse(acc);
  } else {
    const auto nm = xa_air_v_param_name(al_head(params));
    const auto vid = xa_air_ra_vmap_get(vmap, nm);
    return xa_air_ra_bridge_param_vids(
      al_tail(params),
      vmap,
      al_if(al_is_null(vid), [&]() { return acc; }, [&]() { return al_cons(vid, acc); })
    );
  }
}

/// Builds a block-indexed vector of formal parameter vreg ID lists for edge-copy construction.
[[nodiscard]] AlVal xa_air_ra_bridge_blk_param_vids_loop(auto blocks, auto i, auto n, auto vmap, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = xa_air_v_blk_at(blocks, i);
    return xa_air_ra_bridge_blk_param_vids_loop(
      blocks,
      al_fx_add(i, int64_t{1}),
      n,
      vmap,
      al_cons(xa_air_ra_bridge_param_vids(xa_air_blk_params(blk), vmap, nullptr), acc)
    );
  }
}

/// Classifies high-level AIR heap/runtime ops that may trigger GC and therefore act as safepoints.
[[nodiscard]] AlVal xa_air_ra_bridge_is_h_gc_op_p(auto opstr) {
  return (al_equal(opstr, "h.cons") ||
    al_equal(opstr, "h.vec.new") ||
    al_equal(opstr, "h.vec.set") ||
    al_equal(opstr, "h.vec.set.reuse") ||
    al_equal(opstr, "h.map.put") ||
    al_equal(opstr, "h.map.put.reuse") ||
    al_equal(opstr, "h.rev.reuse") ||
    al_equal(opstr, "h.str.cat") ||
    al_equal(opstr, "h.struct.new") ||
    al_equal(opstr, "h.clo.new") ||
    al_equal(opstr, "h.f64.box") ||
    al_equal(opstr, "h.add") ||
    al_equal(opstr, "h.sub") ||
    al_equal(opstr, "h.mul") ||
    al_equal(opstr, "h.div") ||
    al_equal(opstr, "h.mod") ||
    al_equal(opstr, "h.equal") ||
    al_equal(opstr, "l.alloc") ||
    al_equal(opstr, "l.alloc.fill") ||
    al_equal(opstr, "h.car") ||
    al_equal(opstr, "h.cdr") ||
    al_equal(opstr, "h.vec.ref") ||
    al_equal(opstr, "h.map.get") ||
    al_equal(opstr, "h.catch.exit"));
}

/// Classifies AIR comparison and overflow-arithmetic ops that define hardware condition flags.
[[nodiscard]] AlVal xa_air_ra_bridge_is_flag_def_op_p(auto opstr) {
  return (al_equal(opstr, "l.add.ovf") ||
    al_equal(opstr, "l.sub.ovf") ||
    al_equal(opstr, "l.mul.ovf") ||
    al_equal(opstr, "l.add.c") ||
    al_equal(opstr, "l.sub.c") ||
    al_equal(opstr, "l.eq") ||
    al_equal(opstr, "l.ne") ||
    al_equal(opstr, "l.lt") ||
    al_equal(opstr, "l.le") ||
    al_equal(opstr, "l.gt") ||
    al_equal(opstr, "l.ge") ||
    al_equal(opstr, "l.ult") ||
    al_equal(opstr, "l.ule") ||
    al_equal(opstr, "l.ugt") ||
    al_equal(opstr, "l.uge") ||
    al_equal(opstr, "l.fcmp") ||
    al_equal(opstr, "h.is") ||
    al_equal(opstr, "h.null?") ||
    al_equal(opstr, "h.lt") ||
    al_equal(opstr, "h.le") ||
    al_equal(opstr, "h.gt") ||
    al_equal(opstr, "h.ge") ||
    al_equal(opstr, "h.eq") ||
    al_equal(opstr, "h.ne"));
}

/// Classifies AIR binary ops lowered to destructive two-address x86-64 instructions needing a tied def.
[[nodiscard]] AlVal xa_air_ra_bridge_is_x64_2addr_p(auto opstr) {
  return (al_equal(opstr, "l.add") ||
    al_equal(opstr, "l.sub") ||
    al_equal(opstr, "l.and") ||
    al_equal(opstr, "l.or") ||
    al_equal(opstr, "l.xor") ||
    al_equal(opstr, "l.shl") ||
    al_equal(opstr, "l.shr") ||
    al_equal(opstr, "l.sar") ||
    al_equal(opstr, "l.add.ovf") ||
    al_equal(opstr, "l.sub.ovf") ||
    al_equal(opstr, "l.add.c") ||
    al_equal(opstr, "l.sub.c") ||
    al_equal(opstr, "h.fx.add") ||
    al_equal(opstr, "h.fx.sub") ||
    al_equal(opstr, "h.fx.and") ||
    al_equal(opstr, "h.fx.or") ||
    al_equal(opstr, "h.fx.xor") ||
    al_equal(opstr, "l.fadd") ||
    al_equal(opstr, "l.fsub") ||
    al_equal(opstr, "l.fmul") ||
    al_equal(opstr, "l.fdiv") ||
    al_equal(opstr, "l.fmin") ||
    al_equal(opstr, "l.fmax"));
}

/// Resolves an AIR instruction's destination names to their MIR vreg IDs.
[[nodiscard]] AlVal xa_air_ra_bridge_dst_vids(auto dsts, auto vmap, auto acc) {
  if (al_is_null(dsts)) {
    return al_reverse(acc);
  } else {
    const auto vid = xa_air_ra_vmap_get(vmap, xa_air_v_dst_name(al_head(dsts)));
    return xa_air_ra_bridge_dst_vids(
      al_tail(dsts),
      vmap,
      al_if(al_is_null(vid), [&]() { return acc; }, [&]() { return al_cons(vid, acc); })
    );
  }
}

/// Build uses preserving raw argument positions!
/// For calls: handles closure arg0 (`clo-reg`) + separate GPR vs FP arg register indices.
[[nodiscard]] AlVal xa_air_ra_bridge_build_uses_raw(auto raw_args, auto raw_idx, auto vmap, auto vrep_m, auto opstr, auto target, auto call_p, auto clo_call_p, auto x64_p, auto gidx, auto fidx, auto acc) {
  if (al_is_null(raw_args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(raw_args);
    if (!(al_eq(xa_air_v_op_tag(a), al_sym("var")))) {
      return xa_air_ra_bridge_build_uses_raw(
        al_tail(raw_args),
        al_fx_add(raw_idx, int64_t{1}),
        vmap,
        vrep_m,
        opstr,
        target,
        call_p,
        clo_call_p,
        x64_p,
        gidx,
        fidx,
        acc
      );
    } else {
      const auto vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(a));
      if (al_is_null(vid)) {
        return xa_air_ra_bridge_build_uses_raw(
          al_tail(raw_args),
          al_fx_add(raw_idx, int64_t{1}),
          vmap,
          vrep_m,
          opstr,
          target,
          call_p,
          clo_call_p,
          x64_p,
          gidx,
          fidx,
          acc
        );
      } else {
        const auto rep0 = xa_air_ra_vrep_get(vrep_m, vid);
        const auto rep = al_if(al_is_null(rep0), [&]() { return "val"; }, [&]() { return rep0; });
        const auto rk = xa_air_ra_rep_kind(rep);
        const auto targs = xa_air_ra_tgt_args(al_narrow<std::vector<AlVal>>(target));
        const auto tfp = xa_air_ra_tgt_fp(al_narrow<std::vector<AlVal>>(target));
        const auto clo_reg = (al_truthy(x64_p) ? "r10" : "x9");
        const auto sdiv_p = (al_equal(opstr, "l.sdiv") ||
          al_equal(opstr, "l.udiv") ||
          al_equal(opstr, "l.srem") ||
          al_equal(opstr, "l.urem"));
        const auto mulh_p = (al_equal(opstr, "l.mulh") || al_equal(opstr, "l.umulh"));
        const auto shift_p = (al_equal(opstr, "l.shl") || al_equal(opstr, "l.shr") || al_equal(opstr, "l.sar"));
        const auto con = [&]() -> AlVal {
          if (al_truthy(clo_call_p) && (raw_idx == int64_t{0})) {
            return al_list(al_sym("fixed"), clo_reg);
          } else if (al_truthy(call_p)) {
            if (al_eq(rk, al_sym("fp"))) {
              if ((fidx < int64_t{8}) && (fidx < xa_list_len(tfp))) {
                return al_list(al_sym("fixed"), al_nth(fidx, tfp));
              } else {
                return al_sym("fp");
              }
            } else if (al_eq(rk, al_sym("simd"))) {
              return al_sym("fp");
            } else {
              if (gidx < xa_list_len(targs)) {
                return al_list(al_sym("fixed"), al_nth(gidx, targs));
              } else {
                return al_sym("any");
              }
            }
          } else if (al_truthy(x64_p) && (al_truthy(sdiv_p) || al_truthy(mulh_p)) && (raw_idx == int64_t{0})) {
            return al_list(al_sym("fixed"), "rax");
          } else if (al_truthy(x64_p) && al_truthy(sdiv_p) && (raw_idx == int64_t{1})) {
            return al_sym("scratch");
          } else if (al_truthy(x64_p) && al_truthy(shift_p) && (raw_idx == int64_t{1})) {
            return al_list(al_sym("fixed"), "rcx");
          } else if (al_eq(rk, al_sym("fp")) || al_eq(rk, al_sym("simd"))) {
            return al_sym("fp");
          } else {
            return al_sym("any");
          }
        }();
        const auto gidx1 = [&]() -> AlVal {
          if (al_truthy(call_p) &&
            (!(al_truthy(clo_call_p) && (raw_idx == int64_t{0}))) &&
            (!(al_eq(rk, al_sym("fp")))) &&
            (!(al_eq(rk, al_sym("simd"))))) {
            return al_fx_add(gidx, int64_t{1});
          } else {
            return gidx;
          }
        }();
        const auto fidx1 = al_if((al_truthy(call_p) && al_eq(rk, al_sym("fp"))), [&]() { return al_fx_add(fidx, int64_t{1}); }, [&]() { return fidx; });
        return xa_air_ra_bridge_build_uses_raw(
          al_tail(raw_args),
          al_fx_add(raw_idx, int64_t{1}),
          vmap,
          vrep_m,
          opstr,
          target,
          call_p,
          clo_call_p,
          x64_p,
          gidx1,
          fidx1,
          al_cons(xa_air_ra_mk_use(vid, con), acc)
        );
      }
    }
  }
}

/// Build defs separating GPR vs FP return regs and checking raw arg0 for tied0
[[nodiscard]] AlVal xa_air_ra_bridge_build_defs(auto dvids, auto idx, auto vrep_m, auto opstr, auto target, auto call_p, auto ret_p, auto tied0_ok, auto x64_p, auto gidx, auto fidx, auto acc) {
  if (al_is_null(dvids)) {
    return al_reverse(acc);
  } else {
    const auto vid = al_head(dvids);
    const auto rep0 = xa_air_ra_vrep_get(vrep_m, vid);
    const auto rep = al_if(al_is_null(rep0), [&]() { return "val"; }, [&]() { return rep0; });
    const auto rk = xa_air_ra_rep_kind(rep);
    const auto trets = xa_air_ra_tgt_rets(al_narrow<std::vector<AlVal>>(target));
    const auto tfp = xa_air_ra_tgt_fp(al_narrow<std::vector<AlVal>>(target));
    const auto sdiv_p = (al_equal(opstr, "l.sdiv") || al_equal(opstr, "l.udiv"));
    const auto srem_p = (al_equal(opstr, "l.srem") || al_equal(opstr, "l.urem"));
    const auto mulh_p = (al_equal(opstr, "l.mulh") || al_equal(opstr, "l.umulh"));
    const auto con = [&]() -> AlVal {
      if ((idx == int64_t{0}) && al_truthy(x64_p) && al_truthy(sdiv_p)) {
        return al_list(al_sym("fixed"), "rax");
      } else if ((idx == int64_t{0}) && al_truthy(x64_p) && (al_truthy(srem_p) || al_truthy(mulh_p))) {
        return al_list(al_sym("fixed"), "rdx");
      } else if ((idx == int64_t{0}) && al_truthy(tied0_ok)) {
        return al_list(al_sym("tied"), int64_t{0});
      } else if (al_truthy(call_p) || al_truthy(ret_p)) {
        if (al_eq(rk, al_sym("fp"))) {
          if ((fidx < int64_t{8}) && (fidx < xa_list_len(tfp))) {
            return al_list(al_sym("fixed"), al_nth(fidx, tfp));
          } else {
            return al_sym("fp");
          }
        } else if (al_eq(rk, al_sym("simd"))) {
          return al_sym("fp");
        } else {
          if (gidx < xa_list_len(trets)) {
            return al_list(al_sym("fixed"), al_nth(gidx, trets));
          } else {
            return al_sym("any");
          }
        }
      } else if (al_eq(rk, al_sym("fp")) || al_eq(rk, al_sym("simd"))) {
        return al_sym("fp");
      } else {
        return al_sym("any");
      }
    }();
    const auto gidx1 = [&]() -> AlVal {
      if ((al_truthy(call_p) || al_truthy(ret_p)) &&
        (!(al_eq(rk, al_sym("fp")))) &&
        (!(al_eq(rk, al_sym("simd"))))) {
        return al_fx_add(gidx, int64_t{1});
      } else {
        return gidx;
      }
    }();
    const auto fidx1 = al_if(((al_truthy(call_p) || al_truthy(ret_p)) && al_eq(rk, al_sym("fp"))), [&]() { return al_fx_add(fidx, int64_t{1}); }, [&]() { return fidx; });
    return xa_air_ra_bridge_build_defs(
      al_tail(dvids),
      al_fx_add(idx, int64_t{1}),
      vrep_m,
      opstr,
      target,
      call_p,
      ret_p,
      tied0_ok,
      x64_p,
      gidx1,
      fidx1,
      al_cons(xa_air_ra_mk_def(vid, con), acc)
    );
  }
}

/// Checks whether raw argument 0 is a variable operand so x86-64 two-address ops can legally tie def0 to use0.
[[nodiscard]] AlVal xa_air_ra_bridge_raw_arg0_var_p(auto raw_args) {
  return (al_is_pair(raw_args) && al_eq(xa_air_v_op_tag(al_head(raw_args)), al_sym("var")));
}

/// Lowers one AIR instruction into a MIR instruction with ABI constraints, clobber sets, and effect flags.
[[nodiscard]] AlVal xa_air_ra_bridge_inst(auto ins, auto vmap, auto vrep_m, auto target) {
  const auto op = xa_air_inst_op(ins);
  const auto opstr = al_str(op);
  const auto x64_p = al_equal(xa_air_ra_tgt_name(al_narrow<std::vector<AlVal>>(target)), "x86-64");
  const auto raw_args = xa_air_inst_args(ins);
  const auto def_vids = xa_air_ra_bridge_dst_vids(xa_air_inst_dsts(ins), vmap, nullptr);
  const auto attrs = xa_air_inst_attrs(ins);
  const auto in_nurs_p = al_and(
    x64_p,
    [&]() -> AlVal {
      return al_and(
        al_equal(opstr, "call.rt"),
        [&]() -> AlVal {
          return al_and(
            [&]() -> AlVal {
              const auto cn = xa_air_v_callee_name(raw_args);
              return (al_equal(cn, "rt_w1d_in_nursery") || al_equal(cn, "rt_w1d_vec_writable"));
            }(),
            [&]() -> AlVal {
              return ((xa_list_len(raw_args) == int64_t{2}) && (xa_list_len(def_vids) == int64_t{1}));
            }
          );
        }
      );
    }
  );
  const auto call_p = al_and((!al_truthy(in_nurs_p)), [&]() -> AlVal { return xa_air_v_any_call_op_p(opstr); });
  const auto ext_call_p = al_equal(opstr, "call.ext");
  const auto ext_raw_p = al_equal(opstr, "call.ext.raw");
  const auto clo_call_p = (al_equal(opstr, "call.clo") || al_equal(opstr, "h.mv.call"));
  const auto ng_attr = xa_air_v_get_attr(attrs, "nogc");
  const auto aeres = xa_air_v_attr_eff_mask(attrs, int64_t{0}, nullptr);
  const auto nogc_call_p = al_or(
    ext_raw_p,
    [&]() -> AlVal {
      return (al_equal(opstr, "call.rt") &&
        (!al_is_null(ng_attr)) &&
        (!al_is_null(al_tail(ng_attr))) &&
        ((al_tail(aeres) & int64_t{28}) == int64_t{0}) &&
        al_is_null(xa_air_v_has_attr_p(attrs, "safepoint")));
    }
  );
  const auto arena_enter_p = al_equal(opstr, "h.arena.enter");
  const auto arena_exit_p = al_equal(opstr, "h.arena.exit");
  const auto catch_enter_p = al_equal(opstr, "h.catch.enter");
  const auto catch_exit_p = al_equal(opstr, "h.catch.exit");
  const auto safepoint_p = al_or(
    al_and(call_p, [&]() -> AlVal { return (!al_truthy(nogc_call_p)); }),
    [&]() -> AlVal {
      return al_or(
        arena_exit_p,
        [&]() -> AlVal {
          return al_or(
            catch_enter_p,
            [&]() -> AlVal {
              return al_or(catch_exit_p, [&]() -> AlVal { return xa_air_ra_bridge_is_h_gc_op_p(opstr); });
            }
          );
        }
      );
    }
  );
  const auto flag_def_p = xa_air_ra_bridge_is_flag_def_op_p(opstr);
  const auto flag_use_p = al_equal(opstr, "l.select");
  const auto f0 = (al_truthy(safepoint_p) ? int64_t{1} : int64_t{0});
  const auto f1 = al_if(al_truthy(call_p), [&]() { return (f0 | int64_t{2}); }, [&]() { return f0; });
  const auto f2 = al_if(al_truthy(flag_def_p), [&]() { return (f1 | int64_t{4}); }, [&]() { return f1; });
  const auto f3 = al_if(al_truthy(flag_use_p), [&]() { return (f2 | int64_t{8}); }, [&]() { return f2; });
  const auto f4 = al_if(al_truthy(arena_enter_p), [&]() { return (f3 | int64_t{16}); }, [&]() { return f3; });
  const auto f5 = al_if(al_truthy(arena_exit_p), [&]() { return (f4 | int64_t{32}); }, [&]() { return f4; });
  const auto f6 = al_if(al_truthy(catch_enter_p), [&]() { return (f5 | int64_t{64}); }, [&]() { return f5; });
  const auto flags = al_if(al_truthy(catch_exit_p), [&]() { return (f6 | int64_t{128}); }, [&]() { return f6; });
  const auto sdiv_p = (al_equal(opstr, "l.sdiv") ||
    al_equal(opstr, "l.udiv") ||
    al_equal(opstr, "l.srem") ||
    al_equal(opstr, "l.urem"));
  const auto mul_clob_p = (al_equal(opstr, "l.mulh") ||
    al_equal(opstr, "l.umulh") ||
    al_equal(opstr, "l.mul.ovf") ||
    al_equal(opstr, "h.fx.div") ||
    al_equal(opstr, "h.fx.mod"));
  const auto sys_p = al_equal(opstr, "l.sys");
  const auto isa_p = al_equal(opstr, "l.isa");
  const auto isa_kind = [&]() -> AlVal {
    if (al_truthy(isa_p)) {
      const auto ka = xa_air_v_get_attr(xa_air_inst_attrs(ins), "isa");
      if ((!al_is_null(ka)) && al_is_str(al_tail(ka))) {
        return al_tail(ka);
      } else {
        return "";
      }
    } else {
      return "";
    }
  }();
  const auto clobbers = [&]() -> AlVal {
    if (al_truthy(ext_call_p)) {
      return al_append(xa_air_ra_tgt_all_caller(al_narrow<std::vector<AlVal>>(target)), xa_air_ra_tgt_root(al_narrow<std::vector<AlVal>>(target)));
    } else if (al_truthy(call_p) ||
      al_truthy(arena_exit_p) ||
      al_truthy(safepoint_p) ||
      al_truthy(arena_enter_p)) {
      return xa_air_ra_tgt_all_caller(al_narrow<std::vector<AlVal>>(target));
    } else if (al_truthy(in_nurs_p)) {
      return al_list("r10", "flags");
    } else if (al_truthy(x64_p) && al_truthy(isa_p)) {
      return al_list("rax", "rcx", "rdx", "flags");
    } else if (al_truthy(isa_p) && (al_equal(isa_kind, "a64-hvc0") || al_equal(isa_kind, "a64-smc0"))) {
      return al_cons("flags", xa_air_ra_tgt_all_caller(al_narrow<std::vector<AlVal>>(target)));
    } else if (al_truthy(isa_p) && (al_equal(isa_kind, "a64-rndr") || al_equal(isa_kind, "a64-rndrrs"))) {
      return al_cons("flags", xa_air_ra_tgt_scratch(al_narrow<std::vector<AlVal>>(target)));
    } else if (al_truthy(isa_p)) {
      return xa_air_ra_tgt_scratch(al_narrow<std::vector<AlVal>>(target));
    } else if (al_truthy(x64_p) && al_truthy(sys_p)) {
      return al_list("rax", "rcx", "r11");
    } else if (al_truthy(sys_p)) {
      return xa_air_ra_tgt_scratch(al_narrow<std::vector<AlVal>>(target));
    } else if (al_truthy(x64_p) && (al_truthy(sdiv_p) || al_truthy(mul_clob_p))) {
      return al_list("rax", "rdx");
    } else {
      return nullptr;
    }
  }();
  const auto uses = xa_air_ra_bridge_build_uses_raw(
    raw_args,
    int64_t{0},
    vmap,
    vrep_m,
    opstr,
    target,
    call_p,
    clo_call_p,
    x64_p,
    int64_t{0},
    int64_t{0},
    nullptr
  );
  const auto tied0_ok = al_and(
    x64_p,
    [&]() -> AlVal {
      return al_and(
        xa_air_ra_bridge_is_x64_2addr_p(opstr),
        [&]() -> AlVal {
          return al_and(
            xa_air_ra_bridge_raw_arg0_var_p(raw_args),
            [&]() -> AlVal {
              return (al_is_pair(uses) && al_is_pair(def_vids));
            }
          );
        }
      );
    }
  );
  const auto defs = xa_air_ra_bridge_build_defs(
    def_vids,
    int64_t{0},
    vrep_m,
    opstr,
    target,
    call_p,
    nullptr,
    tied0_ok,
    x64_p,
    int64_t{0},
    int64_t{0},
    nullptr
  );
  const auto mop = [&]() -> AlVal {
    if (al_equal(opstr, "l.fix.word") &&
      al_truthy([&]() -> AlVal {
        const auto ta = xa_air_v_get_attr(xa_air_inst_attrs(ins), "tag0");
        return ((!al_is_null(ta)) && (!al_is_null(al_tail(ta))));
      }())) {
      return "l.fix.word.t0";
    } else {
      return opstr;
    }
  }();
  return xa_air_ra_mk_minst(mop, uses, defs, clobbers, flags);
}

/// Lowers all body instructions of an AIR block into an ordered list of MIR instructions.
[[nodiscard]] AlVal xa_air_ra_bridge_insts_loop(auto insts, auto i, auto n, auto vmap, auto vrep_m, auto target, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_air_ra_bridge_insts_loop(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      vmap,
      vrep_m,
      target,
      al_cons(xa_air_ra_bridge_inst(xa_air_v_inst_at(insts, i), vmap, vrep_m, target), acc)
    );
  }
}

/// Zips successor block parameter vregs with branch variable arguments to form `(dst . src)` edge-copy pairs.
[[nodiscard]] AlVal xa_air_ra_bridge_edge_pairs(auto params, auto args, auto vmap, auto acc) {
  if (al_is_null(params) || al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto pvid = al_head(params);
    const auto aop = al_head(args);
    if (al_eq(xa_air_v_op_tag(aop), al_sym("var"))) {
      const auto vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(aop));
      if (al_is_null(vid)) {
        return xa_air_ra_bridge_edge_pairs(al_tail(params), al_tail(args), vmap, acc);
      } else {
        return xa_air_ra_bridge_edge_pairs(
          al_tail(params),
          al_tail(args),
          vmap,
          al_cons(al_cons(pvid, vid), acc)
        );
      }
    } else {
      return xa_air_ra_bridge_edge_pairs(al_tail(params), al_tail(args), vmap, acc);
    }
  }
}

/// Extracts successor block IDs and edge-copy lists from branch/switch target operands.
[[nodiscard]] AlVal xa_air_ra_bridge_blk_refs_loop(auto xs, auto bmap, auto bpvids, auto vmap, auto succs_acc, auto ec_acc) {
  if (al_is_null(xs)) {
    return al_cons(al_reverse(succs_acc), al_reverse(ec_acc));
  } else {
    const auto it = al_head(xs);
    const auto bref = al_if(al_eq(xa_air_v_op_tag(it), al_sym("sw-arm")), [&]() { return xa_air_v_op_arg2(it); }, [&]() { return it; });
    if (al_eq(xa_air_v_op_tag(bref), al_sym("blk-ref"))) {
      const auto bname = xa_air_v_op_arg1(bref);
      const auto bargs = xa_air_v_op_arg2(bref);
      const auto sbid = al_get(bmap, bname);
      if (al_is_null(sbid)) {
        return xa_air_ra_bridge_blk_refs_loop(al_tail(xs), bmap, bpvids, vmap, succs_acc, ec_acc);
      } else {
        const auto sparams = al_if((al_is_vec(bpvids) && (sbid < al_len(bpvids))), [&]() { return al_vec_ref(bpvids, sbid); }, [&]() { return nullptr; });
        const auto pairs = xa_air_ra_bridge_edge_pairs(sparams, bargs, vmap, nullptr);
        return xa_air_ra_bridge_blk_refs_loop(
          al_tail(xs),
          bmap,
          bpvids,
          vmap,
          al_cons(sbid, succs_acc),
          al_if(al_is_null(pairs), [&]() { return ec_acc; }, [&]() { return al_cons(al_list(sbid, pairs), ec_acc); })
        );
      }
    } else {
      return xa_air_ra_bridge_blk_refs_loop(al_tail(xs), bmap, bpvids, vmap, succs_acc, ec_acc);
    }
  }
}

/// Scans block body instructions for `h.case` dispatch ops to collect their target successors and edge copies.
[[nodiscard]] AlVal xa_air_ra_bridge_hcase_refs_insts(auto insts, auto i, auto n, auto bmap, auto bpvids, auto vmap, auto succs_acc, auto ec_acc) {
  if (i >= n) {
    return al_cons(succs_acc, ec_acc);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto opstr = al_str(xa_air_inst_op(ins));
    if (al_equal(opstr, "h.case")) {
      const auto refs = xa_air_ra_bridge_blk_refs_loop(
        xa_air_inst_args(ins),
        bmap,
        bpvids,
        vmap,
        nullptr,
        nullptr
      );
      return xa_air_ra_bridge_hcase_refs_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        bmap,
        bpvids,
        vmap,
        xa_append_fast(succs_acc, al_head(refs)),
        xa_append_fast(ec_acc, al_tail(refs))
      );
    } else {
      return xa_air_ra_bridge_hcase_refs_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        bmap,
        bpvids,
        vmap,
        succs_acc,
        ec_acc
      );
    }
  }
}

/// Compute catch handler targets & active catch stack per block on air-fn
/// Simulates `h.catch.enter`/`h.catch.exit` stack updates across a block and records abnormal edges to active handlers.
[[nodiscard]] AlVal xa_air_ra_bridge_catch_step_insts(auto insts, auto i, auto n, auto bmap, auto cstk, auto abn_acc, auto htargets_acc, auto pushed_full) {
  if (i >= n) {
    return al_list(cstk, abn_acc, htargets_acc);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto opstr = al_str(xa_air_inst_op(ins));
    if (al_equal(opstr, "h.catch.enter")) {
      const auto refs = xa_air_ra_bridge_blk_refs_loop(
        xa_air_inst_args(ins),
        bmap,
        std::vector<AlVal>{},
        AlMap{},
        nullptr,
        nullptr
      );
      const auto hid = al_if(al_is_pair(al_head(refs)), [&]() { return al_head(al_head(refs)); }, [&]() { return nullptr; });
      if (al_is_null(hid)) {
        return xa_air_ra_bridge_catch_step_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          bmap,
          cstk,
          abn_acc,
          htargets_acc,
          pushed_full
        );
      } else {
        return xa_air_ra_bridge_catch_step_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          bmap,
          al_cons(hid, cstk),
          al_cons(hid, abn_acc),
          al_cons(al_list(hid, cstk), htargets_acc),
          nullptr
        );
      }
    } else if (al_equal(opstr, "h.catch.exit")) {
      return xa_air_ra_bridge_catch_step_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        bmap,
        al_if(al_is_pair(cstk), [&]() { return al_tail(cstk); }, [&]() { return nullptr; }),
        abn_acc,
        htargets_acc,
        nullptr
      );
    } else {
      const auto throw_p = al_or(
        xa_air_v_any_call_op_p(opstr),
        [&]() -> AlVal {
          return al_or(
            xa_air_ra_bridge_is_h_gc_op_p(opstr),
            [&]() -> AlVal {
              return (al_equal(opstr, "h.arena.enter") || al_equal(opstr, "h.arena.exit"));
            }
          );
        }
      );
      if (al_truthy(throw_p) && al_is_pair(cstk)) {
        if (al_truthy(pushed_full)) {
          return xa_air_ra_bridge_catch_step_insts(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            bmap,
            cstk,
            abn_acc,
            htargets_acc,
            true
          );
        } else {
          return xa_air_ra_bridge_catch_step_insts(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            bmap,
            cstk,
            xa_append_fast(cstk, abn_acc),
            htargets_acc,
            true
          );
        }
      } else {
        return xa_air_ra_bridge_catch_step_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          bmap,
          cstk,
          abn_acc,
          htargets_acc,
          pushed_full
        );
      }
    }
  }
}

/// Collects normal CFG successors of an AIR block for forward catch-stack propagation.
[[nodiscard]] AlVal xa_air_ra_bridge_catch_succs([[maybe_unused]] auto blocks, auto blk, auto bmap) {
  const auto insts = xa_air_blk_insts(blk);
  const auto term = xa_air_blk_term(blk);
  const auto hr = xa_air_ra_bridge_hcase_refs_insts(
    insts,
    int64_t{0},
    xa_air_v_ninsts(insts),
    bmap,
    std::vector<AlVal>{},
    AlMap{},
    nullptr,
    nullptr
  );
  const auto tr = [&]() -> AlVal {
    if (al_is_null(term)) {
      return al_cons(nullptr, nullptr);
    } else {
      return xa_air_ra_bridge_blk_refs_loop(
        xa_air_term_args(term),
        bmap,
        std::vector<AlVal>{},
        AlMap{},
        nullptr,
        nullptr
      );
    }
  }();
  return xa_air_ra_iset_from_list(xa_append_fast(al_head(hr), al_head(tr)));
}

/// Seeds unvisited successor blocks onto the catch-stack BFS worklist with the outgoing catch stack.
[[nodiscard]] AlVal xa_air_ra_bridge_catch_wl_push(auto targets, auto cstk, auto cstk_in, auto q, auto vis) {
  if (al_is_null(targets)) {
    return al_list(cstk_in, q, vis);
  } else {
    const auto tb = al_head(targets);
    if (!(al_has(vis, tb))) {
      return xa_air_ra_bridge_catch_wl_push(
        al_tail(targets),
        cstk,
        al_put(cstk_in, tb, cstk),
        xa_air_ra_q_push(tb, q),
        al_put(vis, tb, true)
      );
    } else {
      return xa_air_ra_bridge_catch_wl_push(al_tail(targets), cstk, cstk_in, q, vis);
    }
  }
}

/// Enqueues newly discovered catch handler blocks with the enclosing catch stack active before `h.catch.enter`.
[[nodiscard]] AlVal xa_air_ra_bridge_catch_prop_handlers(auto htargets, auto cstk_in, auto q, auto vis) {
  if (al_is_null(htargets)) {
    return al_list(cstk_in, q, vis);
  } else {
    const auto h = al_head(htargets);
    const auto res = xa_air_ra_bridge_catch_wl_push(
      al_list(al_nth(int64_t{0}, h)),
      al_nth(int64_t{1}, h),
      cstk_in,
      q,
      vis
    );
    return xa_air_ra_bridge_catch_prop_handlers(
      al_tail(htargets),
      al_nth(int64_t{0}, res),
      al_nth(int64_t{1}, res),
      al_nth(int64_t{2}, res)
    );
  }
}

/// Runs forward BFS over the AIR CFG to compute abnormal control-flow edges from throwing blocks to active handlers.
[[nodiscard]] AlVal xa_air_ra_bridge_catch_wl(auto q, auto vis, auto blocks, auto bmap, auto cstk_in, auto abn_edges_m) {
  if (xa_air_ra_q_empty_p(q)) {
    return abn_edges_m;
  } else {
    const auto pop = xa_air_ra_q_pop(q);
    const auto bid = al_head(pop);
    const auto q1 = al_tail(pop);
    const auto blk = xa_air_v_blk_at(blocks, bid);
    const auto insts = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    const auto tm_op = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
    const auto stk0 = al_get(cstk_in, bid);
    const auto sr = xa_air_ra_bridge_catch_step_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      bmap,
      stk0,
      nullptr,
      nullptr,
      nullptr
    );
    const auto stk1 = al_nth(int64_t{0}, sr);
    const auto abn0 = al_nth(int64_t{1}, sr);
    const auto htargets = al_nth(int64_t{2}, sr);
    const auto abn2 = al_if((al_is_pair(stk1) && (al_equal(tm_op, "h.catch-ret") || al_equal(tm_op, "trap"))), [&]() { return xa_append_fast(stk1, abn0); }, [&]() { return abn0; });
    const auto abn_m1 = al_if(al_is_null(abn2), [&]() { return abn_edges_m; }, [&]() { return al_put(abn_edges_m, bid, xa_air_ra_iset_from_list(abn2)); });
    const auto succs = xa_air_ra_bridge_catch_succs(blocks, blk, bmap);
    const auto pr1 = xa_air_ra_bridge_catch_wl_push(succs, stk1, cstk_in, q1, vis);
    const auto pr2 = xa_air_ra_bridge_catch_prop_handlers(
      htargets,
      al_nth(int64_t{0}, pr1),
      al_nth(int64_t{1}, pr1),
      al_nth(int64_t{2}, pr1)
    );
    return xa_air_ra_bridge_catch_wl(
      al_nth(int64_t{1}, pr2),
      al_nth(int64_t{2}, pr2),
      blocks,
      bmap,
      al_nth(int64_t{0}, pr2),
      abn_m1
    );
  }
}

/// Scans AIR block body instructions for `h.catch.enter` sites and returns `(inst-idx . handler-bid)` pairs in order.
[[nodiscard]] AlVal xa_air_ra_bridge_catch_enters_insts(auto insts, auto i, auto n, auto bmap, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_inst_op(ins);
    if (al_eq(op, al_sym("h.catch.enter")) || al_equal(op, "h.catch.enter")) {
      const auto refs = xa_air_ra_bridge_blk_refs_loop(
        xa_air_inst_args(ins),
        bmap,
        std::vector<AlVal>{},
        AlMap{},
        nullptr,
        nullptr
      );
      const auto hid = al_if(al_is_pair(al_head(refs)), [&]() { return al_head(al_head(refs)); }, [&]() { return nullptr; });
      return xa_air_ra_bridge_catch_enters_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        bmap,
        al_if(al_is_null(hid), [&]() { return acc; }, [&]() { return al_cons(al_cons(i, hid), acc); })
      );
    } else {
      return xa_air_ra_bridge_catch_enters_insts(insts, al_fx_add(i, int64_t{1}), n, bmap, acc);
    }
  }
}

/// Returns true if any MIR instruction in a list has at least one bit set from the given flags mask.
[[nodiscard]] AlVal xa_air_ra_bridge_any_flag_p(auto minsts, auto mask) {
  if (al_is_null(minsts)) {
    return nullptr;
  } else if (!((al_at_c<4>(al_head(minsts)) & mask) == int64_t{0})) {
    return true;
  } else {
    return xa_air_ra_bridge_any_flag_p(al_tail(minsts), mask);
  }
}

/// Lowers every AIR block (body, terminator, normal/abnormal successors, edge copies) and tracks function-wide safepoint/catch flags.
[[nodiscard]] AlVal xa_air_ra_bridge_blocks_loop(auto blocks, auto i, auto n, auto bmap, auto bpvids, auto vmap, auto vrep_m, auto abn_edges_m, auto target, auto blk_acc, auto sp_p, auto catch_p) {
  if (i >= n) {
    return al_list(xa_air_list_to_vec(al_reverse(blk_acc)), sp_p, catch_p);
  } else {
    const auto blk = xa_air_v_blk_at(blocks, i);
    const auto bname = xa_air_blk_name(blk);
    const auto battrs = xa_air_blk_attrs(blk);
    const auto cold_p = al_or(
      xa_air_v_has_attr_p(battrs, "cold"),
      [&]() -> AlVal {
        return xa_air_v_has_attr_p(battrs, "pwf-cold");
      }
    );
    const auto handler_p = xa_air_v_has_attr_p(battrs, "handler");
    const auto params = al_vec_ref(bpvids, i);
    const auto insts = xa_air_blk_insts(blk);
    const auto minsts_body = xa_air_ra_bridge_insts_loop(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      vmap,
      vrep_m,
      target,
      nullptr
    );
    const auto tm = xa_air_blk_term(blk);
    const auto tm_op = al_str(xa_air_term_op(tm));
    const auto tm_args = xa_air_term_args(tm);
    const auto tcall_p = xa_air_v_tailcall_op_p(tm_op);
    const auto clo_tcall_p = al_equal(tm_op, "tailcall.clo");
    const auto ret_p = al_equal(tm_op, "ret");
    const auto br_p = al_equal(tm_op, "br");
    const auto cret_p = al_equal(tm_op, "h.catch-ret");
    const auto user_trap_p = (al_equal(tm_op, "trap") &&
      al_is_pair(tm_args) &&
      al_equal(xa_air_v_op_arg1(al_head(tm_args)), "user"));
    const auto x64_p = al_equal(xa_air_ra_tgt_name(al_narrow<std::vector<AlVal>>(target)), "x86-64");
    const auto tm_uses = xa_air_ra_bridge_build_uses_raw(
      tm_args,
      int64_t{0},
      vmap,
      vrep_m,
      tm_op,
      target,
      al_or(ret_p, [&]() -> AlVal { return tcall_p; }),
      clo_tcall_p,
      x64_p,
      int64_t{0},
      int64_t{0},
      nullptr
    );
    const auto tm_flags = ((al_truthy(br_p) ? int64_t{8} : int64_t{0}) | ((al_truthy(cret_p) || al_truthy(user_trap_p)) ? int64_t{1} : int64_t{0}));
    const auto tm_minst = xa_air_ra_mk_minst(tm_op, tm_uses, nullptr, nullptr, tm_flags);
    const auto minsts = xa_append_fast(minsts_body, al_list(tm_minst));
    const auto hcase_refs = xa_air_ra_bridge_hcase_refs_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      bmap,
      bpvids,
      vmap,
      nullptr,
      nullptr
    );
    const auto trefs = xa_air_ra_bridge_blk_refs_loop(tm_args, bmap, bpvids, vmap, nullptr, nullptr);
    const auto abn_succs = al_get(abn_edges_m, i);
    const auto norm_succs = xa_air_ra_iset_from_list(xa_append_fast(al_head(hcase_refs), al_head(trefs)));
    const auto succs = al_if(al_is_null(abn_succs), [&]() { return norm_succs; }, [&]() { return xa_air_ra_iset_union(abn_succs, norm_succs); });
    const auto ecs = xa_append_fast(al_tail(hcase_refs), al_tail(trefs));
    const auto has_ce = xa_air_ra_bridge_any_flag_p(minsts_body, int64_t{64});
    const auto ce_targets = [&]() -> AlVal {
      if (al_truthy(has_ce)) {
        return xa_air_ra_bridge_catch_enters_insts(
          insts,
          int64_t{0},
          xa_air_v_ninsts(insts),
          bmap,
          nullptr
        );
      } else {
        return nullptr;
      }
    }();
    const auto blk_catch = al_or(
      handler_p,
      [&]() -> AlVal {
        return al_or(
          has_ce,
          [&]() -> AlVal {
            return al_or(xa_air_ra_bridge_any_flag_p(minsts, int64_t{128}), [&]() -> AlVal { return cret_p; });
          }
        );
      }
    );
    const auto blk_sp = al_or(blk_catch, [&]() -> AlVal { return xa_air_ra_bridge_any_flag_p(minsts, int64_t{1}); });
    const auto mblk = [&]() -> AlVal {
      if (al_is_null(abn_succs)) {
        return xa_air_ra_mk_mblk_hc(
          i,
          bname,
          cold_p,
          handler_p,
          params,
          minsts,
          succs,
          ecs,
          ce_targets
        );
      } else {
        return xa_air_ra_mk_mblk_hca(
          i,
          bname,
          cold_p,
          handler_p,
          params,
          minsts,
          succs,
          ecs,
          ce_targets,
          norm_succs
        );
      }
    }();
    return xa_air_ra_bridge_blocks_loop(
      blocks,
      al_fx_add(i, int64_t{1}),
      n,
      bmap,
      bpvids,
      vmap,
      vrep_m,
      abn_edges_m,
      target,
      al_cons(mblk, blk_acc),
      al_or(sp_p, [&]() -> AlVal { return blk_sp; }),
      al_or(catch_p, [&]() -> AlVal { return blk_catch; })
    );
  }
}

/// Fast pre-check detecting whether any AIR block has the `handler` attribute so non-catching functions skip catch BFS.
[[nodiscard]] AlVal xa_air_ra_blocks_have_handler_p(auto blocks, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(blocks, i)), "handler"))) {
    return true;
  } else {
    return xa_air_ra_blocks_have_handler_p(blocks, al_fx_add(i, int64_t{1}), n);
  }
}

/// Top-level AIR-to-MIR bridge producing a complete `ra-mfn` ready for RPO, liveness, and register allocation.
[[nodiscard]] AlVal xa_air_ra_from_air_fn(auto air_fn, auto target) {
  const auto blocks = xa_air_fn_blocks(air_fn);
  const auto nblks = xa_air_v_nblks(blocks);
  const auto valtbl = xa_air_fn_valtbl(air_fn);
  const auto vars = xa_air_v_ordered_vars(air_fn);
  const auto vr = xa_air_ra_bridge_vregs_loop(vars, valtbl, int64_t{0}, AlMap{}, AlMap{}, nullptr);
  const auto vmap = al_nth(int64_t{0}, vr);
  const auto vrep_m = al_nth(int64_t{1}, vr);
  const auto vregs = al_nth(int64_t{2}, vr);
  const auto bmap = xa_air_ra_bridge_blk_map_loop(blocks, int64_t{0}, nblks, {});
  const auto bpvids = xa_air_ra_bridge_blk_param_vids_loop(blocks, int64_t{0}, nblks, vmap, nullptr);
  const auto abn_edges_m = [&]() -> AlVal {
    if ((nblks == int64_t{0}) ||
      (!(al_truthy(xa_air_ra_blocks_have_handler_p(blocks, int64_t{0}, nblks))))) {
      return AlMap{};
    } else {
      return xa_air_ra_bridge_catch_wl(
        xa_air_ra_q_push(int64_t{0}, al_cons(nullptr, nullptr)),
        al_put(AlMap{}, int64_t{0}, true),
        blocks,
        bmap,
        al_put(AlMap{}, int64_t{0}, nullptr),
        AlMap{}
      );
    }
  }();
  const auto bres = xa_air_ra_bridge_blocks_loop(
    blocks,
    int64_t{0},
    nblks,
    bmap,
    bpvids,
    vmap,
    vrep_m,
    abn_edges_m,
    target,
    nullptr,
    nullptr,
    nullptr
  );
  return xa_air_ra_mk_mfn(
    xa_air_fn_name(air_fn),
    vregs,
    al_nth(int64_t{0}, bres),
    al_nth(int64_t{1}, bres),
    al_nth(int64_t{2}, bres),
    xa_air_fn_attrs(air_fn)
  );
}

/// Returns true if `needle` occurs anywhere inside `hay` (non-allocating native substring search).
[[nodiscard]] AlVal xa_air_ra_str_has_p(auto hay, auto needle) {
  return (al_string_find(hay, needle, int64_t{0}) >= int64_t{0});
}

/// True when all bytes of `s` from index `i` to `n` are ASCII digits `0..9`.
[[nodiscard]] AlVal xa_air_ra_all_digits_p(auto s, auto i, auto n) {
  if (i >= n) {
    return true;
  } else {
    const auto c = al_at(s, i);
    if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      return xa_air_ra_all_digits_p(s, al_fx_add(i, int64_t{1}), n);
    } else {
      return nullptr;
    }
  }
}

/// Fast negative filter for compiler-generated `<2..3 lowercase letters>_<digits>` block names (such as `lb_0`,
/// `cth_1`, `cel_2`, `thn_0`, `els_1`, `ifj_3`, `and_2`, `or_3`, `entry`) that cannot contain slow/err/trap/oob/fail.
[[nodiscard]] AlVal xa_air_ra_cold_name_p(auto nm) {
  const auto n = al_len(nm);
  if (n < int64_t{3}) {
    return nullptr;
  } else if ((n == int64_t{5}) && al_equal(nm, "entry")) {
    return nullptr;
  } else if ((n >= int64_t{4}) &&
    (al_at_c<2>(nm) == int64_t{95}) &&
    al_truthy(xa_air_ra_all_digits_p(nm, int64_t{3}, n))) {
    return nullptr;
  } else if ((n >= int64_t{5}) &&
    (al_at_c<3>(nm) == int64_t{95}) &&
    al_truthy(xa_air_ra_all_digits_p(nm, int64_t{4}, n)) &&
    al_truthy([&]() -> AlVal {
      const auto c0 = al_at_c<0>(nm);
      return ((!(c0 == int64_t{101})) &&
        (!(c0 == int64_t{69})) &&
        (!(c0 == int64_t{111})) &&
        (!(c0 == int64_t{79})));
    }())) {
    return nullptr;
  } else {
    const auto low = al_string_downcase(nm);
    return al_or(
      xa_air_ra_str_has_p(low, "slow"),
      [&]() -> AlVal {
        return al_or(
          xa_air_ra_str_has_p(low, "err"),
          [&]() -> AlVal {
            return al_or(
              xa_air_ra_str_has_p(low, "trap"),
              [&]() -> AlVal {
                return al_or(
                  xa_air_ra_str_has_p(low, "oob"),
                  [&]() -> AlVal {
                    return xa_air_ra_str_has_p(low, "fail");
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

/// Heuristically identifies cold blocks (cold/handler attr, trap/tailcall terminator, or slow/err/oob label) to defer in layout.
[[nodiscard]] AlVal xa_air_ra_rpo_cold_blk_p(auto blk) {
  return al_or(
    al_at_c<2>(blk),
    [&]() -> AlVal {
      return al_or(
        al_at_c<7>(blk),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto minsts = al_at_c<4>(blk);
            const auto nm = al_len(minsts);
            const auto tm_op = al_if((nm > int64_t{0}), [&]() { return al_at_c<0>(al_vec_ref(minsts, al_fx_sub(nm, int64_t{1}))); }, [&]() { return ""; });
            return al_or(
              xa_air_v_tailcall_op_p(tm_op),
              [&]() -> AlVal {
                return al_or(
                  al_equal(tm_op, "trap"),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      const auto bn = al_at_c<1>(blk);
                      return xa_air_ra_cold_name_p(al_if(al_is_str(bn), [&]() { return bn; }, [&]() { return al_str(bn); }));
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

/// Evaluates `xa-air-ra-rpo-cold-blk-p` once per block into a vector so successor ordering never re-derives it per edge.
[[nodiscard]] AlVal xa_air_ra_rpo_cold_vec_loop(auto blks, auto i, auto n, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_ra_rpo_cold_vec_loop(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(xa_air_ra_rpo_cold_blk_p(al_vec_ref(blks, i)), acc)
    );
  }
}

/// Orders DFS successors with cold blocks pushed first so reverse postorder places hot paths before cold paths
/// (`cold-v` holds the precomputed per-block cold predicate).
[[nodiscard]] AlVal xa_air_ra_rpo_split_succs(auto succs, auto cold_v, auto hot_acc, auto cold_acc) {
  if (al_is_null(succs)) {
    return xa_append_fast(al_reverse(cold_acc), al_reverse(hot_acc));
  } else {
    const auto s = al_head(succs);
    const auto cold_p = al_and(
      (s >= int64_t{0}),
      [&]() -> AlVal {
        return al_and((s < al_len(cold_v)), [&]() -> AlVal { return al_vec_ref(cold_v, s); });
      }
    );
    if (al_truthy(cold_p)) {
      return xa_air_ra_rpo_split_succs(al_tail(succs), cold_v, hot_acc, al_cons(s, cold_acc));
    } else {
      return xa_air_ra_rpo_split_succs(al_tail(succs), cold_v, al_cons(s, hot_acc), cold_acc);
    }
  }
}

/// Block-id sets for the DFS walks: a fixnum bitmask when the function has at most 60 blocks, else a persistent
/// i64-vec of 32-bit words (an update copies only nblks/32 words, no map node).
[[nodiscard]] AlVal xa_air_ra_bset_new(auto nblks) {
  if (nblks <= int64_t{60}) {
    return int64_t{0};
  } else {
    return al_i64_vec_make(al_fx_add(al_shr(nblks, int64_t{5}), int64_t{1}), int64_t{0});
  }
}

/// True when block `b` is in block set `bs`.
[[nodiscard]] AlVal xa_air_ra_bset_has(auto bs, auto b) {
  if (al_is_int(bs)) {
    return (!((bs & al_shl(int64_t{1}, b)) == int64_t{0}));
  } else {
    return (!((al_vec_ref(bs, al_shr(b, int64_t{5})) & al_shl(int64_t{1}, (b & int64_t{31}))) == int64_t{0}));
  }
}

/// Block set `bs` with `b` added.
[[nodiscard]] AlVal xa_air_ra_bset_add(auto bs, auto b) {
  if (al_is_int(bs)) {
    return (bs | al_shl(int64_t{1}, b));
  } else {
    const auto w = al_shr(b, int64_t{5});
    return al_vec_set(bs, w, (al_vec_ref(bs, w) | al_shl(int64_t{1}, (b & int64_t{31}))));
  }
}

/// Block set `bs` with `b` removed.
[[nodiscard]] AlVal xa_air_ra_bset_del(auto bs, auto b) {
  if (al_is_int(bs)) {
    return xa_air_ra_bm_andnot(al_narrow<int64_t>(bs), al_shl(int64_t{1}, b));
  } else {
    const auto w = al_shr(b, int64_t{5});
    return al_vec_set(bs, w, xa_air_ra_bm_andnot(al_vec_ref(bs, w), al_shl(int64_t{1}, (b & int64_t{31}))));
  }
}

/// Returns the DFS stack depth (frames at/below `hd`, higher = deeper inner loop) of loop header `hd`, or 0 if absent.
/// Higher depth identifies an inner loop header so inner-loop bodies stay contiguous in RPO layout.
// local
[[nodiscard]] AlVal xa_air_ra_rpo_hd_depth(auto frames, auto hd) {
  if (al_is_null(frames)) {
    return int64_t{0};
  } else if (al_head(al_head(frames)) == hd) {
    return xa_list_len(frames);
  } else {
    return xa_air_ra_rpo_hd_depth(al_tail(frames), hd);
  }
}

/// Finds loop headers and in-loop path edges by an explicit-stack DFS from entry, recording each edge's innermost
/// enclosing header depth in `heads` (`parent -> ((child . depth) ...)`).
[[nodiscard]] AlVal xa_air_ra_rpo_heads_loop(auto stk, auto blks, auto nblks, auto vis, auto onstk, auto heads) {
  if (al_is_null(stk)) {
    return heads;
  } else {
    const auto top = al_head(stk);
    const auto rem_stk = al_tail(stk);
    const auto bid = al_head(top);
    const auto rem_succs = al_tail(top);
    if (al_is_null(rem_succs)) {
      return xa_air_ra_rpo_heads_loop(
        rem_stk,
        blks,
        nblks,
        vis,
        xa_air_ra_bset_del(onstk, bid),
        heads
      );
    } else {
      const auto s = al_head(rem_succs);
      const auto nstk = al_cons(al_cons(bid, al_tail(rem_succs)), rem_stk);
      if ((s < int64_t{0}) || (s >= nblks)) {
        return xa_air_ra_rpo_heads_loop(nstk, blks, nblks, vis, onstk, heads);
      } else if (al_truthy(xa_air_ra_bset_has(onstk, s))) {
        const auto d = xa_air_ra_rpo_hd_depth(nstk, s);
        const auto nh = xa_air_ra_rpo_mark_path(nstk, s, d, heads);
        return xa_air_ra_rpo_heads_loop(nstk, blks, nblks, vis, onstk, nh);
      } else if (al_truthy(xa_air_ra_bset_has(vis, s))) {
        return xa_air_ra_rpo_heads_loop(nstk, blks, nblks, vis, onstk, heads);
      } else {
        return xa_air_ra_rpo_heads_loop(
          al_cons(al_cons(s, al_at_c<5>(al_vec_ref(blks, s))), nstk),
          blks,
          nblks,
          xa_air_ra_bset_add(vis, s),
          xa_air_ra_bset_add(onstk, s),
          heads
        );
      }
    }
  }
}

/// Recorded innermost loop depth for edge `(* -> s)` in alist `al`, or 0 when outside all loops.
// local
[[nodiscard]] AlVal xa_air_ra_rpo_edge_depth(auto s, auto al) {
  if (al_is_null(al)) {
    return int64_t{0};
  } else if (al_head(al_head(al)) == s) {
    return al_tail(al_head(al));
  } else {
    return xa_air_ra_rpo_edge_depth(s, al_tail(al));
  }
}

/// Splits successors into `(cold-list . hot-list)` preserving original order in each partition.
// local
[[nodiscard]] AlVal xa_air_ra_rpo_part_cold(auto succs, auto cold_v, auto cold_acc, auto hot_acc) {
  if (al_is_null(succs)) {
    return al_cons(al_reverse(cold_acc), al_reverse(hot_acc));
  } else {
    const auto s = al_head(succs);
    if ((s >= int64_t{0}) && (s < al_len(cold_v)) && al_truthy(al_vec_ref(cold_v, s))) {
      return xa_air_ra_rpo_part_cold(al_tail(succs), cold_v, al_cons(s, cold_acc), hot_acc);
    } else {
      return xa_air_ra_rpo_part_cold(al_tail(succs), cold_v, cold_acc, al_cons(s, hot_acc));
    }
  }
}

/// DFS successor order of block `bid`: cold successors first, then hot ones ordered by ascending innermost loop depth
/// so reverse postorder keeps inner loop bodies contiguous right after their header and before exit/outer-loop paths.
[[nodiscard]] AlVal xa_air_ra_rpo_order_succs(auto bid, auto blks, auto cold_v, auto heads, [[maybe_unused]] auto nblks) {
  const auto part = xa_air_ra_rpo_part_cold(al_at_c<5>(al_vec_ref(blks, bid)), cold_v, nullptr, nullptr);
  const auto cold = al_head(part);
  const auto hot = al_tail(part);
  const auto hot1 = al_if((al_is_pair(hot) && al_is_pair(al_tail(hot)) && al_has(heads, bid)), [&]() { return xa_air_ra_rpo_sort_hot(hot, al_get(heads, bid), nullptr); }, [&]() { return hot; });
  if (al_is_null(cold)) {
    return hot1;
  } else {
    return xa_append_fast(cold, hot1);
  }
}

/// Iterative explicit-stack DFS building reverse postorder over reachable CFG blocks.
[[nodiscard]] AlVal xa_air_ra_rpo_dfs_loop(auto stk, auto blks, auto cold_v, auto heads, auto nblks, auto vis, auto rpo) {
  if (al_is_null(stk)) {
    return al_cons(vis, rpo);
  } else {
    const auto top = al_head(stk);
    const auto rem_stk = al_tail(stk);
    const auto bid = al_head(top);
    const auto rem_succs = al_tail(top);
    if (al_is_null(rem_succs)) {
      return xa_air_ra_rpo_dfs_loop(rem_stk, blks, cold_v, heads, nblks, vis, al_cons(bid, rpo));
    } else {
      const auto s = al_head(rem_succs);
      const auto nstk = al_cons(al_cons(bid, al_tail(rem_succs)), rem_stk);
      if ((s >= int64_t{0}) && (s < nblks) && (!(al_truthy(xa_air_ra_bset_has(vis, s))))) {
        const auto ssuccs = xa_air_ra_rpo_order_succs(s, blks, cold_v, heads, nblks);
        return xa_air_ra_rpo_dfs_loop(
          al_cons(al_cons(s, ssuccs), nstk),
          blks,
          cold_v,
          heads,
          nblks,
          xa_air_ra_bset_add(vis, s),
          rpo
        );
      } else {
        return xa_air_ra_rpo_dfs_loop(nstk, blks, cold_v, heads, nblks, vis, rpo);
      }
    }
  }
}

/// Appends RPO traversals of any unreachable blocks after reachable blocks so every block gets a linear span.
[[nodiscard]] AlVal xa_air_ra_rpo_unreached_loop(auto i, auto nblks, auto blks, auto cold_v, auto heads, auto vis, auto acc) {
  if (i >= nblks) {
    return acc;
  } else if (!(al_truthy(xa_air_ra_bset_has(vis, i)))) {
    const auto ssuccs = xa_air_ra_rpo_order_succs(i, blks, cold_v, heads, nblks);
    const auto res = xa_air_ra_rpo_dfs_loop(
      al_list(al_cons(i, ssuccs)),
      blks,
      cold_v,
      heads,
      nblks,
      xa_air_ra_bset_add(vis, i),
      nullptr
    );
    return xa_air_ra_rpo_unreached_loop(
      al_fx_add(i, int64_t{1}),
      nblks,
      blks,
      cold_v,
      heads,
      al_head(res),
      xa_append_fast(acc, al_tail(res))
    );
  } else {
    return xa_air_ra_rpo_unreached_loop(
      al_fx_add(i, int64_t{1}),
      nblks,
      blks,
      cold_v,
      heads,
      vis,
      acc
    );
  }
}

/// Computes the linear block order for interval numbering with entry block 0 first and cold/unreachable blocks last.
[[nodiscard]] AlVal xa_air_ra_rpo_order(auto mfn) {
  const auto blks = al_at_c<3>(mfn);
  return xa_air_ra_rpo_order_cv(
    mfn,
    xa_air_ra_rpo_cold_vec_loop(blks, int64_t{0}, al_len(blks), nullptr)
  );
}

/// In-place block set of `nblks` (more than 60) blocks holding block 0.
// local
// !unique: -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_bset_u0(auto nblks) {
  return al_vec_set(al_i64_vec_make(al_fx_add(al_shr(nblks, int64_t{5}), int64_t{1}), int64_t{0}), int64_t{0}, int64_t{1});
}

/// xa-air-ra-rpo-heads-loop over in-place block sets (`vis`, `onstk`: unique bsets of more than 60 blocks).
// local
// !unique: vis: !i64-vec, onstk: !i64-vec
[[nodiscard]] AlVal xa_air_ra_rpo_heads_loop_u(auto stk, auto blks, auto nblks, std::vector<int64_t> vis, std::vector<int64_t> onstk, auto heads) {
  if (al_is_null(stk)) {
    return heads;
  } else {
    const auto top = al_head(stk);
    const auto rem_stk = al_tail(stk);
    const auto bid = al_head(top);
    const auto rem_succs = al_tail(top);
    if (al_is_null(rem_succs)) {
      return xa_air_ra_rpo_heads_loop_u(
        rem_stk,
        blks,
        nblks,
        vis,
        al_vec_set(onstk, al_shr(bid, int64_t{5}), xa_air_ra_bm_andnot(
          al_vec_ref(onstk, al_shr(bid, int64_t{5})),
          al_shl(int64_t{1}, (bid & int64_t{31}))
        )),
        heads
      );
    } else {
      const auto s = al_head(rem_succs);
      const auto nstk = al_cons(al_cons(bid, al_tail(rem_succs)), rem_stk);
      if ((s < int64_t{0}) || (s >= nblks)) {
        return xa_air_ra_rpo_heads_loop_u(nstk, blks, nblks, vis, onstk, heads);
      } else if (!((al_vec_ref(onstk, al_shr(s, int64_t{5})) & al_shl(int64_t{1}, (s & int64_t{31}))) == int64_t{0})) {
        const auto d = xa_air_ra_rpo_hd_depth(nstk, s);
        const auto nh = xa_air_ra_rpo_mark_path(nstk, s, d, heads);
        return xa_air_ra_rpo_heads_loop_u(nstk, blks, nblks, vis, onstk, nh);
      } else if (!((al_vec_ref(vis, al_shr(s, int64_t{5})) & al_shl(int64_t{1}, (s & int64_t{31}))) == int64_t{0})) {
        return xa_air_ra_rpo_heads_loop_u(nstk, blks, nblks, vis, onstk, heads);
      } else {
        return xa_air_ra_rpo_heads_loop_u(
          al_cons(al_cons(s, al_at_c<5>(al_vec_ref(blks, s))), nstk),
          blks,
          nblks,
          al_vec_set(vis, al_shr(s, int64_t{5}), (al_vec_ref(vis, al_shr(s, int64_t{5})) | al_shl(int64_t{1}, (s & int64_t{31})))),
          al_vec_set(onstk, al_shr(s, int64_t{5}), (al_vec_ref(onstk, al_shr(s, int64_t{5})) | al_shl(int64_t{1}, (s & int64_t{31})))),
          heads
        );
      }
    }
  }
}

/// xa-air-ra-rpo-dfs-loop then xa-air-ra-rpo-unreached-loop over an in-place visited set `vis` (more than 60 blocks):
/// a finished traversal `rpo` is appended to `acc`, then the next unvisited block from `i` on starts another; returns
/// the whole order.
// local
// !unique: vis: !i64-vec
[[nodiscard]] AlVal xa_air_ra_rpo_dfs_all_u(auto stk, auto i, auto blks, auto cold_v, auto heads, auto nblks, std::vector<int64_t> vis, auto rpo, auto acc) {
  if (al_is_null(stk)) {
    const auto acc1 = al_if(al_is_null(rpo), [&]() { return acc; }, [&]() { return xa_append_fast(acc, rpo); });
    if (i >= nblks) {
      return acc1;
    } else if ((al_vec_ref(vis, al_shr(i, int64_t{5})) & al_shl(int64_t{1}, (i & int64_t{31}))) == int64_t{0}) {
      return xa_air_ra_rpo_dfs_all_u(
        al_list(al_cons(i, xa_air_ra_rpo_order_succs(i, blks, cold_v, heads, nblks))),
        al_fx_add(i, int64_t{1}),
        blks,
        cold_v,
        heads,
        nblks,
        al_vec_set(vis, al_shr(i, int64_t{5}), (al_vec_ref(vis, al_shr(i, int64_t{5})) | al_shl(int64_t{1}, (i & int64_t{31})))),
        nullptr,
        acc1
      );
    } else {
      return xa_air_ra_rpo_dfs_all_u(
        nullptr,
        al_fx_add(i, int64_t{1}),
        blks,
        cold_v,
        heads,
        nblks,
        vis,
        nullptr,
        acc1
      );
    }
  } else {
    const auto top = al_head(stk);
    const auto rem_stk = al_tail(stk);
    const auto bid = al_head(top);
    const auto rem_succs = al_tail(top);
    if (al_is_null(rem_succs)) {
      return xa_air_ra_rpo_dfs_all_u(
        rem_stk,
        i,
        blks,
        cold_v,
        heads,
        nblks,
        vis,
        al_cons(bid, rpo),
        acc
      );
    } else {
      const auto s = al_head(rem_succs);
      const auto nstk = al_cons(al_cons(bid, al_tail(rem_succs)), rem_stk);
      if ((s >= int64_t{0}) &&
        (s < nblks) &&
        ((al_vec_ref(vis, al_shr(s, int64_t{5})) & al_shl(int64_t{1}, (s & int64_t{31}))) == int64_t{0})) {
        return xa_air_ra_rpo_dfs_all_u(
          al_cons(al_cons(s, xa_air_ra_rpo_order_succs(s, blks, cold_v, heads, nblks)), nstk),
          i,
          blks,
          cold_v,
          heads,
          nblks,
          al_vec_set(vis, al_shr(s, int64_t{5}), (al_vec_ref(vis, al_shr(s, int64_t{5})) | al_shl(int64_t{1}, (s & int64_t{31})))),
          rpo,
          acc
        );
      } else {
        return xa_air_ra_rpo_dfs_all_u(nstk, i, blks, cold_v, heads, nblks, vis, rpo, acc);
      }
    }
  }
}

/// xa-air-ra-rpo-order with the per-block cold predicates `cold-v` already computed (in-place visited and on-stack
/// sets above 60 blocks).
[[nodiscard]] AlVal xa_air_ra_rpo_order_cv(auto mfn, auto cold_v) {
  const auto blks = al_at_c<3>(mfn);
  const auto nblks = al_len(blks);
  if (nblks == int64_t{0}) {
    return nullptr;
  } else if (nblks > int64_t{60}) {
    const auto heads = xa_air_ra_rpo_heads_loop_u(
      al_list(al_cons(int64_t{0}, al_at_c<5>(al_at_c<0>(blks)))),
      blks,
      nblks,
      xa_air_ra_bset_u0(nblks),
      xa_air_ra_bset_u0(nblks),
      AlMap{}
    );
    const auto s0 = xa_air_ra_rpo_order_succs(int64_t{0}, blks, cold_v, heads, nblks);
    return xa_air_ra_rpo_dfs_all_u(
      al_list(al_cons(int64_t{0}, s0)),
      int64_t{1},
      blks,
      cold_v,
      heads,
      nblks,
      xa_air_ra_bset_u0(nblks),
      nullptr,
      nullptr
    );
  } else {
    const auto s00 = xa_air_ra_bset_add(xa_air_ra_bset_new(nblks), int64_t{0});
    const auto heads = xa_air_ra_rpo_heads_loop(
      al_list(al_cons(int64_t{0}, al_at_c<5>(al_at_c<0>(blks)))),
      blks,
      nblks,
      s00,
      s00,
      AlMap{}
    );
    const auto s0 = xa_air_ra_rpo_order_succs(int64_t{0}, blks, cold_v, heads, nblks);
    const auto res0 = xa_air_ra_rpo_dfs_loop(
      al_list(al_cons(int64_t{0}, s0)),
      blks,
      cold_v,
      heads,
      nblks,
      s00,
      nullptr
    );
    const auto reach_rpo = al_tail(res0);
    const auto all_rpo = xa_air_ra_rpo_unreached_loop(
      int64_t{1},
      nblks,
      blks,
      cold_v,
      heads,
      al_head(res0),
      reach_rpo
    );
    return all_rpo;
  }
}

/// Fills `pv[b]` with the position of block `b` in the order `ord` (from position `k`); ids outside `pv` are skipped.
// local
// !unique: pv: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_ld_pos_fill(auto ord, int64_t k, std::vector<int64_t> pv) {
  if (al_is_null(ord)) {
    return pv;
  } else {
    const auto b = al_head(ord);
    return xa_air_ra_ld_pos_fill(
      al_tail(ord),
      al_fx_add(k, int64_t{1}),
      al_if(((b >= int64_t{0}) && (b < al_len(pv))), [&]() { return al_vec_set(pv, b, k); }, [&]() { return pv; })
    );
  }
}

/// Conses the retreating edges `(h . b)` of block `b` (position `bp`) to its successors `succs` onto `acc`.
[[nodiscard]] AlVal xa_air_ra_ld_edges_succs(auto succs, auto b, auto bp, auto posv, auto n, auto acc) {
  if (al_is_null(succs)) {
    return acc;
  } else {
    const auto s = al_head(succs);
    return xa_air_ra_ld_edges_succs(
      al_tail(succs),
      b,
      bp,
      posv,
      n,
      [&]() -> AlVal {
        if ((s >= int64_t{0}) &&
          (s < n) &&
          (al_vec_ref(posv, s) >= int64_t{0}) &&
          (al_vec_ref(posv, s) <= bp)) {
          return al_cons(al_cons(s, b), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Retreating edges `(header . latch)` of the blocks of `ord`, consed onto `acc`.
[[nodiscard]] AlVal xa_air_ra_ld_edges(auto ord, auto blks, auto posv, auto n, auto acc) {
  if (al_is_null(ord)) {
    return acc;
  } else {
    const auto b = al_head(ord);
    return xa_air_ra_ld_edges(
      al_tail(ord),
      blks,
      posv,
      n,
      xa_air_ra_ld_edges_succs(
        al_at_c<5>(al_vec_ref(blks, b)),
        b,
        al_vec_ref(posv, b),
        posv,
        n,
        acc
      )
    );
  }
}

/// Conses the predecessor entries `pv[base + k]` for `k` in [k, e) (xa-air-ra-liv-preds-pv) onto `stk`.
[[nodiscard]] AlVal xa_air_ra_ld_preds(auto pv, auto base, auto k, auto e, auto stk) {
  if (k >= e) {
    return stk;
  } else {
    return xa_air_ra_ld_preds(
      pv,
      base,
      al_fx_add(k, int64_t{1}),
      e,
      al_cons(al_vec_ref(pv, al_fx_add(base, k)), stk)
    );
  }
}

/// Natural-loop walk of header `h` (position `hp`) over the vector `dm` (`dm[b]`: depth, `dm[n + b]`: the last
/// header walk that reached b, plus one): pops `stk`, and a block first reached in this walk, not above h in the
/// order, gains one depth level and, unless it is h, pushes its predecessors (table `pv`).
// local
// !unique: dm: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_ld_walk(auto stk, int64_t h, int64_t hp, auto posv, auto pv, int64_t n, std::vector<int64_t> dm) {
  if (al_is_null(stk)) {
    return dm;
  } else {
    const auto b = al_head(stk);
    if ((al_vec_ref(dm, al_fx_add(n, b)) == al_fx_add(h, int64_t{1})) ||
      (al_vec_ref(posv, b) < hp)) {
      return xa_air_ra_ld_walk(al_tail(stk), h, hp, posv, pv, n, dm);
    } else {
      const auto d = al_vec_ref(dm, b);
      return xa_air_ra_ld_walk(
        [&]() -> AlVal {
          if (b == h) {
            return al_tail(stk);
          } else {
            return xa_air_ra_ld_preds(
              pv,
              al_fx_mul(int64_t{2}, n),
              xa_air_ra_lp_start(pv, b),
              al_vec_ref(pv, b),
              al_tail(stk)
            );
          }
        }(),
        h,
        hp,
        posv,
        pv,
        n,
        al_vec_set(al_vec_set(dm, al_fx_add(n, b), al_fx_add(h, int64_t{1})), b, al_fx_add(d, int64_t{1}))
      );
    }
  }
}

/// The leading latches of header `h` in the header-sorted edges `hl`, consed onto `acc`: `(latches . rest)`.
[[nodiscard]] AlVal xa_air_ra_ld_latches(auto hl, auto h, auto acc) {
  if (al_is_pair(hl) && (al_head(al_head(hl)) == h)) {
    return xa_air_ra_ld_latches(al_tail(hl), h, al_cons(al_tail(al_head(hl)), acc));
  } else {
    return al_cons(acc, hl);
  }
}

/// One natural-loop walk per header of the header-sorted retreating edges `hl`, started from its latches.
// local
// !unique: dm: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_ld_groups(auto hl, auto posv, auto pv, int64_t n, std::vector<int64_t> dm) {
  if (al_is_null(hl)) {
    return dm;
  } else {
    const auto h = al_head(al_head(hl));
    const auto g = xa_air_ra_ld_latches(hl, h, al_list(h));
    return xa_air_ra_ld_groups(
      al_tail(g),
      posv,
      pv,
      n,
      xa_air_ra_ld_walk(al_head(g), h, al_vec_ref(posv, h), posv, pv, n, dm)
    );
  }
}

/// Natural-loop nesting depth of every block of `blks` laid out in `ord`: an i64-vec whose slot b is block b's depth
/// (the slots past the block count are walk scratch), or nil when the order has no retreating edge (no loop).
[[nodiscard]] AlVal xa_air_ra_loop_depths(auto ord, auto blks) {
  const auto n = al_len(blks);
  const auto posv = xa_air_ra_ld_pos_fill(ord, int64_t{0}, al_i64_vec_make(n, int64_t{-1}));
  const auto hl = xa_air_ra_ld_edges(ord, blks, posv, n, nullptr);
  if (al_is_null(hl)) {
    return nullptr;
  } else {
    return xa_air_ra_ld_groups(
      xa_air_ra_sort_car(hl),
      posv,
      xa_air_ra_liv_preds_pv(blks, n),
      n,
      al_i64_vec_make(al_fx_mul(int64_t{2}, n), int64_t{0})
    );
  }
}

/// Block indices named by the `blk-ref` and `sw-arm` operands of `args` (`bm`: block name -> index), consed onto `acc`.
[[nodiscard]] AlVal xa_air_ra_xc_refs(auto args, auto bm, auto acc) {
  if (al_is_null(args)) {
    return acc;
  } else {
    const auto a = al_head(args);
    const auto tag = xa_air_v_op_tag(a);
    const auto r = [&]() -> AlVal {
      if (al_eq(tag, al_sym("blk-ref"))) {
        return a;
      } else if (al_eq(tag, al_sym("sw-arm"))) {
        return xa_air_v_op_arg2(a);
      } else {
        return nullptr;
      }
    }();
    const auto id = al_if((al_is_pair(r) && al_eq(xa_air_v_op_tag(r), al_sym("blk-ref"))), [&]() { return al_get(bm, xa_air_v_op_arg1(r)); }, [&]() { return nullptr; });
    return xa_air_ra_xc_refs(
      al_tail(args),
      bm,
      al_if(al_is_null(id), [&]() { return acc; }, [&]() { return al_cons(id, acc); })
    );
  }
}

/// True for the call ops x86-64 MIR turns into cold safepoints in a cold block (xa-be-x64-mir-cold-call).
[[nodiscard]] AlVal xa_air_ra_xc_call_op_p(auto op) {
  return (al_equal(op, "call") ||
    al_equal(op, "call.u") ||
    al_equal(op, "call.rt") ||
    al_equal(op, "call.clo"));
}

/// Scans instructions [i, n) of a block: `(vec refs ncalls region-p)`, the block references of their operands consed
/// onto `refs`, the number of calls added to `ncalls`, and whether a catch or arena region opens.
[[nodiscard]] AlVal xa_air_ra_xc_scan(auto insts, auto i, auto n, auto bm, auto refs, auto ncalls, auto region) {
  if (i >= n) {
    return std::vector<AlVal>{refs, ncalls, region};
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto call_p = xa_air_ra_xc_call_op_p(op);
    return xa_air_ra_xc_scan(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      bm,
      xa_air_ra_xc_refs(xa_air_inst_args(ins), bm, refs),
      al_if(al_truthy(call_p), [&]() { return al_fx_add(ncalls, int64_t{1}); }, [&]() { return ncalls; }),
      al_or(
        region,
        [&]() -> AlVal {
          return (al_equal(op, "h.catch.enter") || al_equal(op, "h.arena.enter"));
        }
      )
    );
  }
}

/// `(vec succs calls region-p)` of AIR blocks [i, n): successor index lists (a superset of the CFG edges: every block
/// reference of the terminator and the instructions), per-block call counts (0 for a block ending in `trap` or
/// `unreachable`, whose calls never resume), and whether a region or handler exists.
[[nodiscard]] AlVal xa_air_ra_xc_blocks(auto blocks, auto i, auto n, auto bm, auto succs, auto calls, auto region) {
  if (i >= n) {
    return std::vector<AlVal>{xa_air_list_to_vec(al_reverse(succs)), al_reverse(calls), region};
  } else {
    const auto blk = al_vec_ref(blocks, i);
    const auto insts = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto sc = xa_air_ra_xc_scan(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      bm,
      xa_air_ra_xc_refs(
        al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); }),
        bm,
        nullptr
      ),
      int64_t{0},
      nullptr
    );
    const auto top = al_if(al_is_null(tm), [&]() { return "trap"; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto trap_p = (al_equal(top, "trap") || al_equal(top, "unreachable"));
    const auto ba = xa_air_blk_attrs(blk);
    return xa_air_ra_xc_blocks(
      blocks,
      al_fx_add(i, int64_t{1}),
      n,
      bm,
      al_cons(al_at_c<0>(sc), succs),
      al_cons(al_if(al_truthy(trap_p), [&]() { return int64_t{0}; }, [&]() { return al_at_c<1>(sc); }), calls),
      al_or(
        region,
        [&]() -> AlVal {
          return al_or(
            al_at_c<2>(sc),
            [&]() -> AlVal {
              return al_and(al_is_pair(ba), [&]() -> AlVal { return xa_air_v_has_attr_p(ba, "handler"); });
            }
          );
        }
      )
    );
  }
}

/// Adds block `b` to the predecessor list of each successor in `ss` (`preds`: index -> list, one entry per edge).
[[nodiscard]] AlVal xa_air_ra_xc_add_preds(auto ss, auto b, auto preds) {
  if (al_is_null(ss)) {
    return preds;
  } else {
    return xa_air_ra_xc_add_preds(
      al_tail(ss),
      b,
      al_put(preds, al_head(ss), al_cons(b, al_get(preds, al_head(ss))))
    );
  }
}

/// `(preds . degs)` of the successor vector `sv` from index i: predecessor lists and out-degrees by block index.
[[nodiscard]] AlVal xa_air_ra_xc_preds(auto sv, auto i, auto n, auto preds, auto degs) {
  if (i >= n) {
    return al_cons(preds, degs);
  } else {
    return xa_air_ra_xc_preds(
      sv,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_ra_xc_add_preds(al_vec_ref(sv, i), i, preds),
      al_put(degs, i, xa_list_len(al_vec_ref(sv, i)))
    );
  }
}

/// Lowers the out-degree of every predecessor in `ps` and queues the ones left with none: `(degs . q)`.
[[nodiscard]] AlVal xa_air_ra_xc_dec(auto ps, auto degs, auto q) {
  if (al_is_null(ps)) {
    return al_cons(degs, q);
  } else {
    const auto k = al_fx_sub(al_get(degs, al_head(ps)), int64_t{1});
    return xa_air_ra_xc_dec(
      al_tail(ps),
      al_put(degs, al_head(ps), k),
      al_if((k == int64_t{0}), [&]() { return al_cons(al_head(ps), q); }, [&]() { return q; })
    );
  }
}

/// Peels from the successor-free blocks queued in `q` every block whose successors all peel: the result `b -> t` holds
/// exactly the blocks that reach no cycle (and so belong to no loop).
[[nodiscard]] AlVal xa_air_ra_xc_peel(auto q, auto preds, auto degs, auto done) {
  if (al_is_null(q)) {
    return done;
  } else if (al_has(done, al_head(q))) {
    return xa_air_ra_xc_peel(al_tail(q), preds, degs, done);
  } else {
    const auto r = xa_air_ra_xc_dec(al_get(preds, al_head(q)), degs, al_tail(q));
    return xa_air_ra_xc_peel(al_tail(r), preds, al_head(r), al_put(done, al_head(q), true));
  }
}

/// Block indices in [i, n) whose out-degree in `degs` is 0 (`want-p`) or with no `done` entry (otherwise).
[[nodiscard]] AlVal xa_air_ra_xc_pick(auto degs, auto done, auto want_p, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else if (al_truthy((al_truthy(want_p) ? (al_get(degs, i) == int64_t{0}) : (!(al_has(done, i)))))) {
    return xa_air_ra_xc_pick(degs, done, want_p, al_fx_add(i, int64_t{1}), n, al_cons(i, acc));
  } else {
    return xa_air_ra_xc_pick(degs, done, want_p, al_fx_add(i, int64_t{1}), n, acc);
  }
}

/// Blocks reached from the worklist `wl` along the successor vector `sv`, added to `seen` (`b -> t`).
[[nodiscard]] AlVal xa_air_ra_xc_reach(auto wl, auto sv, auto seen) {
  if (al_is_null(wl)) {
    return seen;
  } else if (al_has(seen, al_head(wl))) {
    return xa_air_ra_xc_reach(al_tail(wl), sv, seen);
  } else {
    return xa_air_ra_xc_reach(
      xa_rev_prepend(al_vec_ref(sv, al_head(wl)), al_tail(wl)),
      sv,
      al_put(seen, al_head(wl), true)
    );
  }
}

/// In-degree map `b -> k` of blocks [i, n) from the predecessor lists `preds`.
[[nodiscard]] AlVal xa_air_ra_xc_indeg(auto preds, auto i, auto n, auto m) {
  if (i >= n) {
    return m;
  } else {
    return xa_air_ra_xc_indeg(
      preds,
      al_fx_add(i, int64_t{1}),
      n,
      al_put(m, i, xa_list_len(al_get(preds, i)))
    );
  }
}

/// Forward peel from the predecessor-free blocks queued in `q`: every block whose predecessors all peel. The result
/// `b -> t` holds exactly the blocks that no cycle reaches (the region ahead of every loop).
[[nodiscard]] AlVal xa_air_ra_xc_fpeel(auto q, auto sv, auto indeg, auto acc) {
  if (al_is_null(q)) {
    return acc;
  } else if (al_has(acc, al_head(q))) {
    return xa_air_ra_xc_fpeel(al_tail(q), sv, indeg, acc);
  } else {
    const auto r = xa_air_ra_xc_dec(al_vec_ref(sv, al_head(q)), indeg, al_tail(q));
    return xa_air_ra_xc_fpeel(al_tail(r), sv, al_head(r), al_put(acc, al_head(q), true));
  }
}

/// The worklist `ks` followed by the successors (in `sv`) of each of its blocks.
[[nodiscard]] AlVal xa_air_ra_xc_with_succs(auto ks, auto sv, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_air_ra_xc_with_succs(
      al_tail(ks),
      sv,
      al_cons(al_head(ks), xa_rev_prepend(al_vec_ref(sv, al_head(ks)), acc))
    );
  }
}

/// Exit-region (`done`) blocks reached from the worklist `wl` along `sv` without leaving the exit region, added to `seen`.
[[nodiscard]] AlVal xa_air_ra_xc_reach_in(auto wl, auto sv, auto done, auto seen) {
  if (al_is_null(wl)) {
    return seen;
  } else if (al_has(seen, al_head(wl)) || (!(al_has(done, al_head(wl))))) {
    return xa_air_ra_xc_reach_in(al_tail(wl), sv, done, seen);
  } else {
    return xa_air_ra_xc_reach_in(
      xa_rev_prepend(al_vec_ref(sv, al_head(wl)), al_tail(wl)),
      sv,
      done,
      al_put(seen, al_head(wl), true)
    );
  }
}

/// Exit-region blocks some path from the entry reaches without passing a loop: those reached, inside the exit region,
/// from the blocks no cycle reaches (`preds`: predecessor lists, `sv`: successor vector).
[[nodiscard]] AlVal xa_air_ra_xc_bypass(auto sv, auto preds, auto n, auto done) {
  const auto ahead = xa_air_ra_xc_fpeel(
    xa_air_ra_xc_pick(
      xa_air_ra_xc_indeg(preds, int64_t{0}, n, AlMap{}),
      nullptr,
      true,
      int64_t{0},
      n,
      nullptr
    ),
    sv,
    xa_air_ra_xc_indeg(preds, int64_t{0}, n, AlMap{}),
    AlMap{}
  );
  return xa_air_ra_xc_reach_in(
    xa_air_ra_xc_with_succs(al_map_keys(ahead), sv, nullptr),
    sv,
    done,
    AlMap{}
  );
}

/// `(marks . ncalls)`: marks (`acc`: index -> t) each non-entry, not yet cold block of [i, n) with calls (`calls`, the
/// per-block counts from index i) that reaches no cycle (`done`) and is reached only through one (`seen` holds it,
/// `byp` does not), and their calls.
[[nodiscard]] AlVal xa_air_ra_xc_cands(auto blocks, auto i, auto n, auto calls, auto done, auto seen, auto byp, auto acc, auto k) {
  if (i >= n) {
    return al_cons(acc, k);
  } else {
    const auto ba = xa_air_blk_attrs(al_vec_ref(blocks, i));
    const auto ok = ((i > int64_t{0}) &&
      (al_head(calls) > int64_t{0}) &&
      al_has(done, i) &&
      al_has(seen, i) &&
      (!(al_has(byp, i))) &&
      (!(al_is_pair(ba) && al_truthy(xa_air_v_has_attr_p(ba, "cold")))));
    return xa_air_ra_xc_cands(
      blocks,
      al_fx_add(i, int64_t{1}),
      n,
      al_tail(calls),
      done,
      seen,
      byp,
      al_if(al_truthy(ok), [&]() { return al_put(acc, i, true); }, [&]() { return acc; }),
      al_if(al_truthy(ok), [&]() { return al_fx_add(k, al_head(calls)); }, [&]() { return k; })
    );
  }
}

/// Adds the names of the (name type) entries `ps` (block parameters or instruction destinations) to the set `d`.
[[nodiscard]] AlVal xa_air_ra_xc_name_set(auto ps, auto d) {
  if (al_is_null(ps)) {
    return d;
  } else {
    return xa_air_ra_xc_name_set(al_tail(ps), al_put(d, xa_air_v_param_name(al_head(ps)), true));
  }
}

/// The set `d` plus every name defined in the `done` blocks of [i, n): the values the exit region computes itself.
[[nodiscard]] AlVal xa_air_ra_xc_region_defs(auto blocks, auto i, auto n, auto done, auto d) {
  if (i >= n) {
    return d;
  } else if (!(al_has(done, i))) {
    return xa_air_ra_xc_region_defs(blocks, al_fx_add(i, int64_t{1}), n, done, d);
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, i));
    return xa_air_ra_xc_region_defs(
      blocks,
      al_fx_add(i, int64_t{1}),
      n,
      done,
      xa_air_ra_xc_inst_defs(
        insts,
        int64_t{0},
        xa_air_v_ninsts(insts),
        xa_air_ra_xc_name_set(xa_air_blk_params(al_vec_ref(blocks, i)), d)
      )
    );
  }
}

/// The set `d` plus the destination names of instructions [i, n).
[[nodiscard]] AlVal xa_air_ra_xc_inst_defs(auto insts, auto i, auto n, auto d) {
  if (i >= n) {
    return d;
  } else {
    return xa_air_ra_xc_inst_defs(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_ra_xc_name_set(xa_air_inst_dsts(xa_air_v_inst_at(insts, i)), d)
    );
  }
}

/// True when a name of `vs` is a raw (neither `val` nor SIMD) value from outside the exit region; `dv` is `(defs .
/// valtbl)`, the names the region defines and the function's value table.
[[nodiscard]] AlVal xa_air_ra_xc_any_out_p(auto vs, auto dv) {
  if (al_is_null(vs)) {
    return nullptr;
  } else if ((!(al_has(al_head(dv), al_head(vs)))) &&
    al_truthy([&]() -> AlVal {
      const auto ty = xa_air_v_val_type(al_head(vs), al_tail(dv));
      const auto r = xa_air_ra_norm_rep(al_if(al_is_null(ty), [&]() { return "val"; }, [&]() { return ty; }));
      return (!(al_equal(r, "val") || al_equal(r, "simd")));
    }())) {
    return true;
  } else {
    return xa_air_ra_xc_any_out_p(al_tail(vs), dv);
  }
}

/// Index just past the first call among instructions [i, n), or n without one.
[[nodiscard]] AlVal xa_air_ra_xc_after_call(auto insts, auto i, auto n) {
  if (i >= n) {
    return n;
  } else if (al_truthy(xa_air_ra_xc_call_op_p(al_str(xa_air_inst_op(xa_air_v_inst_at(insts, i)))))) {
    return al_fx_add(i, int64_t{1});
  } else {
    return xa_air_ra_xc_after_call(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// True when block `blk` reads a raw value from outside the exit region (`dv`, xa-air-ra-xc-any-out-p) from
/// instruction `i` on, or in its terminator.
[[nodiscard]] AlVal xa_air_ra_xc_blk_out_p(auto blk, auto i, auto dv) {
  const auto insts = xa_air_blk_insts(blk);
  const auto tm = xa_air_blk_term(blk);
  return al_or(
    xa_air_ra_xc_insts_out_p(insts, i, xa_air_v_ninsts(insts), dv),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(tm)),
        [&]() -> AlVal {
          return xa_air_ra_xc_any_out_p(xa_air_v_term_vars(tm), dv);
        }
      );
    }
  );
}

/// True when an instruction of [i, n) reads a raw value from outside the exit region (`dv`).
[[nodiscard]] AlVal xa_air_ra_xc_insts_out_p(auto insts, auto i, auto n, auto dv) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_air_ra_xc_any_out_p(xa_air_v_inst_vars(xa_air_v_inst_at(insts, i)), dv))) {
    return true;
  } else {
    return xa_air_ra_xc_insts_out_p(insts, al_fx_add(i, int64_t{1}), n, dv);
  }
}

/// True when an exit-region (`done`) block of the worklist `wl`, or one it reaches, reads a raw value from outside the
/// exit region (`dv`).
[[nodiscard]] AlVal xa_air_ra_xc_reach_out_p(auto wl, auto blocks, auto sv, auto done, auto dv, auto seen) {
  if (al_is_null(wl)) {
    return nullptr;
  } else if (al_has(seen, al_head(wl)) || (!(al_has(done, al_head(wl))))) {
    return xa_air_ra_xc_reach_out_p(al_tail(wl), blocks, sv, done, dv, seen);
  } else if (al_truthy(xa_air_ra_xc_blk_out_p(al_vec_ref(blocks, al_head(wl)), int64_t{0}, dv))) {
    return true;
  } else {
    return xa_air_ra_xc_reach_out_p(
      xa_rev_prepend(al_vec_ref(sv, al_head(wl)), al_tail(wl)),
      blocks,
      sv,
      done,
      dv,
      al_put(seen, al_head(wl), true)
    );
  }
}

/// `(marks . ncalls)` restricted to the candidates `ks` (calls per block in the vector `cv`) after whose first call a
/// raw value from outside the exit region (`dv`) is read, in the block or in exit blocks it reaches.
[[nodiscard]] AlVal xa_air_ra_xc_gainers(auto ks, auto blocks, auto sv, auto done, auto dv, auto cv, auto acc, auto k) {
  if (al_is_null(ks)) {
    return al_cons(acc, k);
  } else {
    const auto b = al_head(ks);
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto g = al_or(
      xa_air_ra_xc_blk_out_p(
        al_vec_ref(blocks, b),
        xa_air_ra_xc_after_call(insts, int64_t{0}, xa_air_v_ninsts(insts)),
        dv
      ),
      [&]() -> AlVal {
        return xa_air_ra_xc_reach_out_p(al_vec_ref(sv, b), blocks, sv, done, dv, AlMap{});
      }
    );
    return xa_air_ra_xc_gainers(
      al_tail(ks),
      blocks,
      sv,
      done,
      dv,
      cv,
      al_if(al_truthy(g), [&]() { return al_put(acc, b, true); }, [&]() { return acc; }),
      al_if(al_truthy(g), [&]() { return al_fx_add(k, al_vec_ref(cv, b)); }, [&]() { return k; })
    );
  }
}

/// Blocks [i, n) as a vector, with "cold" added to the attributes of the blocks marked in `mk`.
[[nodiscard]] AlVal xa_air_ra_xc_mark(auto blocks, auto i, auto n, auto mk, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, i);
    return xa_air_ra_xc_mark(
      blocks,
      al_fx_add(i, int64_t{1}),
      n,
      mk,
      al_cons([&]() -> AlVal {
        if (al_has(mk, i)) {
          return xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_blk_insts(blk),
            xa_air_blk_term(blk),
            al_cons("cold", xa_air_blk_attrs(blk))
          );
        } else {
          return blk;
        }
      }(), acc)
    );
  }
}

/// True for the targets whose cold-block calls become cold safepoints: x86-64 when `r12` is pinned (the no-heap-regs twin
/// descriptors unpin it) and AArch64, whose no-heap-regs exclusion is per call (xa-be-a64-mir-cold-call).
[[nodiscard]] AlVal xa_air_ra_tgt_cold_calls_p(auto target) {
  const auto nm = xa_air_ra_tgt_name(al_narrow<std::vector<AlVal>>(target));
  return al_or(
    (al_equal(nm, "x86-64") &&
      xa_air_ra_tgt_is_pinned_p(al_narrow<std::vector<AlVal>>(target), "r12")),
    [&]() -> AlVal {
      return al_equal(nm, "aarch64");
    }
  );
}

/// `air-fn` with its loop-exit call blocks that gain marked `cold` (section 3c) on targets with cold-safepoint calls
/// (xa-air-ra-tgt-cold-calls-p), or `air-fn` itself when there are none, they hold more than 2 calls, or it has a
/// handler, catch or arena region.
[[nodiscard]] AlVal xa_air_ra_xc_mark_exit_calls(auto air_fn, auto target) {
  const auto blocks = xa_air_fn_blocks(air_fn);
  const auto n = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  if ((n < int64_t{2}) || (!al_truthy(xa_air_ra_tgt_cold_calls_p(target)))) {
    return air_fn;
  } else {
    const auto bi0 = xa_air_fn_blkidx(air_fn);
    const auto bmap = al_if((al_is_map(bi0) && (al_len(bi0) == n)), [&]() { return bi0; }, [&]() { return xa_air_ra_bridge_blk_map_loop(blocks, int64_t{0}, n, {}); });
    if (!(al_truthy(xa_air_opt_licm_has_retreat_p(blocks, int64_t{0}, n, bmap)))) {
      return air_fn;
    } else {
      const auto bi = xa_air_ra_xc_blocks(blocks, int64_t{0}, n, bmap, nullptr, nullptr, nullptr);
      const auto pd = al_if(al_truthy(al_at_c<2>(bi)), [&]() { return nullptr; }, [&]() { return xa_air_ra_xc_preds(al_at_c<0>(bi), int64_t{0}, n, AlMap{}, AlMap{}); });
      const auto done = [&]() -> AlVal {
        if (al_is_null(pd)) {
          return nullptr;
        } else {
          return xa_air_ra_xc_peel(
            xa_air_ra_xc_pick(al_tail(pd), nullptr, true, int64_t{0}, n, nullptr),
            al_head(pd),
            al_tail(pd),
            AlMap{}
          );
        }
      }();
      const auto cands = [&]() -> AlVal {
        if (al_is_null(done) || (al_len(done) == n)) {
          return al_cons(AlMap{}, int64_t{0});
        } else {
          return xa_air_ra_xc_cands(
            blocks,
            int64_t{0},
            n,
            al_at_c<1>(bi),
            done,
            xa_air_ra_xc_reach(
              xa_air_ra_xc_pick(nullptr, done, nullptr, int64_t{0}, n, nullptr),
              al_at_c<0>(bi),
              AlMap{}
            ),
            xa_air_ra_xc_bypass(al_at_c<0>(bi), al_head(pd), n, done),
            AlMap{},
            int64_t{0}
          );
        }
      }();
      const auto mk = [&]() -> AlVal {
        if (al_len(al_head(cands)) == int64_t{0}) {
          return cands;
        } else {
          return xa_air_ra_xc_gainers(
            al_map_keys(al_head(cands)),
            blocks,
            al_at_c<0>(bi),
            done,
            al_cons(xa_air_ra_xc_region_defs(blocks, int64_t{0}, n, done, AlMap{}), xa_air_fn_valtbl(air_fn)),
            xa_air_list_to_vec(al_at_c<1>(bi)),
            AlMap{},
            int64_t{0}
          );
        }
      }();
      if ((al_len(al_head(mk)) == int64_t{0}) || (al_tail(mk) > int64_t{2})) {
        return air_fn;
      } else {
        return xa_air_mk_fn(
          xa_air_fn_name(air_fn),
          xa_air_fn_params(air_fn),
          xa_air_fn_rets(air_fn),
          xa_air_fn_effects(air_fn),
          xa_air_fn_caps(air_fn),
          xa_air_ra_xc_mark(blocks, int64_t{0}, n, al_head(mk), nullptr),
          xa_air_fn_valtbl(air_fn),
          xa_air_fn_valord(air_fn),
          xa_air_fn_blkidx(air_fn),
          xa_air_fn_attrs(air_fn)
        );
      }
    }
  }
}

/// Copy-coalescing register hint (index) for `iv`: among the registers of its edge-copy partners (the sources copied
/// into this block parameter, then the parameters it is copied into) that `iv` fits in, the one held by the most
/// partners (each partner sharing it turns one edge copy into a self-move; a source live only up to its block's end-1
/// never meets the parameter's ranges); -1 when none qualifies.
[[nodiscard]] AlVal xa_air_ra_lx_partner(auto iv, auto cmask, auto active, auto rs, auto s, auto cm, auto loc_map, auto idx_m) {
  const auto ein = xa_air_ra_iv_ein(iv);
  const auto eout = xa_air_ra_iv_eout(iv);
  if (al_is_null(ein) && al_is_null(eout)) {
    return int64_t{-1};
  } else {
    const auto locs = [&]() -> AlVal {
      if (al_is_null(eout)) {
        return xa_air_ra_lx_partner_idxs(ein, loc_map, idx_m, nullptr);
      } else {
        return xa_air_ra_lx_partner_idxs(
          eout,
          loc_map,
          idx_m,
          al_if(al_is_null(ein), [&]() { return nullptr; }, [&]() { return xa_air_ra_lx_partner_idxs(ein, loc_map, idx_m, nullptr); })
        );
      }
    }();
    if (al_is_null(locs)) {
      return int64_t{-1};
    } else {
      const auto eligible = xa_air_ra_bm_andnot(al_narrow<int64_t>(cmask), al_narrow<int64_t>(cm));
      if (eligible == int64_t{0}) {
        return int64_t{-1};
      } else if (al_is_null(al_tail(locs))) {
        const auto i = al_head(locs);
        if ((!((eligible & al_shl(int64_t{1}, i)) == int64_t{0})) &&
          al_truthy(xa_air_ra_lx_fits_p(al_vec_ref(active, i), rs, s))) {
          return i;
        } else {
          return int64_t{-1};
        }
      } else {
        const auto counts = [&]() -> AlVal {
          if (al_is_null(al_nth(int64_t{8}, locs))) {
            return locs;
          } else {
            const std::vector<int64_t> a = al_i64_vec_make(al_len(active), int64_t{0}); // !unique
            return xa_air_ra_lx_partner_hist(locs, a);
          }
        }();
        return xa_air_ra_lx_partner_best(
          al_reverse(locs),
          counts,
          eligible,
          active,
          rs,
          s,
          int64_t{-1},
          int64_t{0}
        );
      }
    }
  }
}

/// Prepends the register indices of the partners `ps` held in registers to `acc`.
[[nodiscard]] AlVal xa_air_ra_lx_partner_idxs(auto ps, auto loc_map, auto idx_m, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    const auto l = al_get(loc_map, al_head(ps));
    const auto i = al_if(al_is_str(l), [&]() { return al_get(idx_m, l); }, [&]() { return nullptr; });
    return xa_air_ra_lx_partner_idxs(
      al_tail(ps),
      loc_map,
      idx_m,
      al_if(al_is_null(i), [&]() { return acc; }, [&]() { return al_cons(i, acc); })
    );
  }
}

/// Number of occurrences of register index `x` in a short partner list.
[[nodiscard]] AlVal xa_air_ra_lx_count_eq(auto x, auto xs, auto k) {
  if (al_is_null(xs)) {
    return k;
  } else if (x == al_head(xs)) {
    return xa_air_ra_lx_count_eq(x, al_tail(xs), al_fx_add(k, int64_t{1}));
  } else {
    return xa_air_ra_lx_count_eq(x, al_tail(xs), k);
  }
}

/// Count a large fan-in once in a dense register-indexed histogram. The vector is unique while building it.
// local
// !unique: counts: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_ra_lx_partner_hist(auto ps, std::vector<int64_t> counts) {
  if (al_is_null(ps)) {
    return counts;
  } else {
    const auto i = al_head(ps);
    const auto n = al_vec_ref(counts, i);
    return xa_air_ra_lx_partner_hist(al_tail(ps), al_vec_set(counts, i, al_fx_add(n, int64_t{1})));
  }
}

/// Visit only the first occurrence of each eligible register. A strict count comparison preserves
/// the original edge order as the tie breaker, including when some candidate registers do not fit.
[[nodiscard]] AlVal xa_air_ra_lx_partner_best(auto ps, auto all, auto eligible, auto active, auto rs, auto s, auto best, auto best_k) {
  if (al_is_null(ps) || (eligible == int64_t{0})) {
    return best;
  } else {
    const auto i = al_head(ps);
    const auto bit = al_shl(int64_t{1}, i);
    if ((eligible & bit) == int64_t{0}) {
      return xa_air_ra_lx_partner_best(al_tail(ps), all, eligible, active, rs, s, best, best_k);
    } else {
      const auto k = al_if(al_is_pair(all), [&]() { return xa_air_ra_lx_count_eq(i, all, int64_t{0}); }, [&]() { return al_vec_ref(all, i); });
      const auto rest_mask = al_fx_sub(eligible, bit);
      if ((k > best_k) && al_truthy(xa_air_ra_lx_fits_p(al_vec_ref(active, i), rs, s))) {
        return xa_air_ra_lx_partner_best(al_tail(ps), all, rest_mask, active, rs, s, i, k);
      } else {
        return xa_air_ra_lx_partner_best(al_tail(ps), all, rest_mask, active, rs, s, best, best_k);
      }
    }
  }
}

/// Key of the edge copy `dst <- src` in the edge-copy weight map (both vreg IDs below 2^24).
[[nodiscard]] AlVal xa_air_ra_ecw_key(auto d, auto s) {
  return (al_shl(d, int64_t{24}) | s);
}

/// Adds weight `w` to every `(dst . src)` pair of `pairs` in the edge-copy weight map `m`.
[[nodiscard]] AlVal xa_air_ra_ecw_pairs(auto pairs, auto w, auto m) {
  if (al_is_null(pairs)) {
    return m;
  } else {
    const auto k = xa_air_ra_ecw_key(al_head(al_head(pairs)), al_tail(al_head(pairs)));
    const auto c = al_get(m, k);
    return xa_air_ra_ecw_pairs(
      al_tail(pairs),
      w,
      al_put(m, k, al_if(al_is_null(c), [&]() { return w; }, [&]() { return al_fx_add(c, w); }))
    );
  }
}

/// Adds the edge copies `ecs` (`(succ pairs)` entries of one block) at weight `w`.
[[nodiscard]] AlVal xa_air_ra_ecw_ecs(auto ecs, auto w, auto m) {
  if (al_is_null(ecs)) {
    return m;
  } else {
    return xa_air_ra_ecw_ecs(
      al_tail(ecs),
      w,
      xa_air_ra_ecw_pairs(al_nth(int64_t{1}, al_head(ecs)), w, m)
    );
  }
}

/// Edge-copy weight map over the blocks of `ord` (loop depths `dv`): each copy weighs its source block's spill weight.
[[nodiscard]] AlVal xa_air_ra_ecw_blks(auto ord, auto blks, auto dv, auto m) {
  if (al_is_null(ord)) {
    return m;
  } else {
    const auto blk = al_vec_ref(blks, al_head(ord));
    return xa_air_ra_ecw_blks(
      al_tail(ord),
      blks,
      dv,
      al_if(al_is_null(al_at_c<6>(blk)), [&]() { return m; }, [&]() { return xa_air_ra_ecw_ecs(al_at_c<6>(blk), xa_air_ra_w_blk_bw(blk, al_head(ord), dv), m); })
    );
  }
}

/// Extends linear-scan context `cx` with slot 14 (edge-copy weights), slot 15 (partner-before-tie flag on non-x86-64),
/// slots 16 and 17 (tie-children and edge-copy maps), and slot 18 (hot-end position excluding cold tail blocks for
/// active-range spill density).
[[nodiscard]] AlVal xa_air_ra_lx_loop_cx(auto cx, auto target, auto ord, auto blks, auto blk_spans, auto nv, auto ivs) {
  if ((nv >= int64_t{16777216}) || (!(al_truthy(xa_air_ra_has_any_ecs_p(ord, blks))))) {
    return cx;
  } else {
    const auto ch = xa_air_ra_chain_maps(ivs, AlMap{}, AlMap{});
    return std::vector<AlVal>{
      al_at_c<0>(cx),
      al_at_c<1>(cx),
      al_at_c<2>(cx),
      al_at_c<3>(cx),
      al_at_c<4>(cx),
      al_at_c<5>(cx),
      al_at_c<6>(cx),
      al_at_c<7>(cx),
      al_at_c<8>(cx),
      al_at_c<9>(cx),
      al_at_c<10>(cx),
      al_at_c<11>(cx),
      al_at_c<12>(cx),
      al_at_c<13>(cx),
      xa_air_ra_ecw_blks(ord, blks, xa_air_ra_loop_depths(ord, blks), AlMap{}),
      (!(al_equal(xa_air_ra_tgt_name(al_narrow<std::vector<AlVal>>(target)), "x86-64"))),
      al_head(ch),
      al_tail(ch),
      xa_air_ra_hot_end(ord, blks, blk_spans, int64_t{-1}),
    };
  }
}

/// `(children . eouts)` of the intervals `ivs`: vreg -> the vregs whose primary or commutative tie hint names it, and
/// vreg -> the block parameters it is edge-copied into (only for vregs with some).
[[nodiscard]] AlVal xa_air_ra_chain_maps(auto ivs, auto ch, auto eo) {
  if (al_is_null(ivs)) {
    return al_cons(ch, eo);
  } else {
    const auto iv = al_head(ivs);
    const auto vid = al_at_c<0>(iv);
    const auto t0 = al_at_c<7>(iv);
    const auto t2 = xa_air_ra_iv_tied2(iv);
    const auto ch1 = al_if(al_is_int(t0), [&]() { return al_put(ch, t0, al_cons(vid, al_get(ch, t0))); }, [&]() { return ch; });
    const auto ch2 = al_if((al_is_int(t2) && (!(al_equal(t2, t0)))), [&]() { return al_put(ch1, t2, al_cons(vid, al_get(ch1, t2))); }, [&]() { return ch1; });
    const auto out = xa_air_ra_iv_eout(iv);
    return xa_air_ra_chain_maps(
      al_tail(ivs),
      ch2,
      al_if(al_is_null(out), [&]() { return eo; }, [&]() { return al_put(eo, vid, out); })
    );
  }
}

/// Lookahead coalescing hint for `iv`: the register of the heaviest already-allocated block parameter reachable from `iv`
/// via tie hints and multi-hop edge-copy chains (breadth first, up to 12 visits) that `iv` fits in and is eligible; -1 if none.
[[nodiscard]] AlVal xa_air_ra_lx_chain_partner(auto iv, auto cmask, auto active, auto rs, auto s, auto cm, auto loc_map, auto idx_m, auto cx) {
  if (al_len(cx) < int64_t{18}) {
    return int64_t{-1};
  } else {
    const auto eligible = xa_air_ra_bm_andnot(al_narrow<int64_t>(cmask), al_narrow<int64_t>(cm));
    if (eligible == int64_t{0}) {
      return int64_t{-1};
    } else {
      return xa_air_ra_lx_chain_partner_core(
        iv,
        al_at_c<0>(iv),
        eligible,
        active,
        rs,
        s,
        loc_map,
        idx_m,
        cx
      );
    }
  }
}

/// Breadth-first walk of xa-air-ra-lx-chain-partner over queue `q` (then `nq`), skipping visited vregs in `seen`.
[[nodiscard]] AlVal xa_air_ra_chain_walk(auto q, auto nq, auto seen, auto k, auto ch, auto eo, auto ecw, auto eligible, auto active, auto rs, auto s, auto loc_map, auto idx_m) {
  if (k <= int64_t{0}) {
    return int64_t{-1};
  } else if (al_is_null(q)) {
    if (al_is_null(nq)) {
      return int64_t{-1};
    } else {
      return xa_air_ra_chain_walk(
        al_reverse(nq),
        nullptr,
        seen,
        k,
        ch,
        eo,
        ecw,
        eligible,
        active,
        rs,
        s,
        loc_map,
        idx_m
      );
    }
  } else if (al_truthy(xa_air_ra_memq_int(al_head(q), seen))) {
    return xa_air_ra_chain_walk(
      al_tail(q),
      nq,
      seen,
      k,
      ch,
      eo,
      ecw,
      eligible,
      active,
      rs,
      s,
      loc_map,
      idx_m
    );
  } else {
    const auto v = al_head(q);
    const auto outs = al_get(eo, v);
    const auto r = xa_air_ra_chain_fit(
      outs,
      v,
      ecw,
      eligible,
      active,
      rs,
      s,
      loc_map,
      idx_m,
      int64_t{-1},
      int64_t{0}
    );
    if (r >= int64_t{0}) {
      return r;
    } else {
      return xa_air_ra_chain_walk(
        al_tail(q),
        xa_rev_prepend(al_get(ch, v), xa_rev_prepend(outs, nq)),
        al_cons(v, seen),
        al_fx_sub(k, int64_t{1}),
        ch,
        eo,
        ecw,
        eligible,
        active,
        rs,
        s,
        loc_map,
        idx_m
      );
    }
  }
}

/// Heaviest eligible register held by an allocated parameter in `ps` (copied from `src`) that ranges `rs` fit in, or -1.
[[nodiscard]] AlVal xa_air_ra_chain_fit(auto ps, auto src, auto ecw, auto eligible, auto active, auto rs, auto s, auto loc_map, auto idx_m, auto best, auto best_w) {
  if (al_is_null(ps)) {
    return best;
  } else {
    const auto q = al_head(ps);
    const auto l = al_get(loc_map, q);
    const auto i = al_if(al_is_str(l), [&]() { return al_get(idx_m, l); }, [&]() { return nullptr; });
    const auto w0 = al_if(al_is_null(ecw), [&]() { return int64_t{1}; }, [&]() { return al_get(ecw, xa_air_ra_ecw_key(q, src)); });
    const auto w = al_if(al_is_null(w0), [&]() { return int64_t{1}; }, [&]() { return w0; });
    if ((!al_is_null(i)) &&
      (w > best_w) &&
      (!((eligible & al_shl(int64_t{1}, i)) == int64_t{0})) &&
      al_truthy(xa_air_ra_lx_fits_p(al_vec_ref(active, i), rs, s))) {
      return xa_air_ra_chain_fit(
        al_tail(ps),
        src,
        ecw,
        eligible,
        active,
        rs,
        s,
        loc_map,
        idx_m,
        i,
        w
      );
    } else {
      return xa_air_ra_chain_fit(
        al_tail(ps),
        src,
        ecw,
        eligible,
        active,
        rs,
        s,
        loc_map,
        idx_m,
        best,
        best_w
      );
    }
  }
}

/// True when the context ranks edge-copy partners above soft copy hints (xa-air-ra-lx-loop-cx slot 15).
[[nodiscard]] AlVal xa_air_ra_lx_partner_first_p(auto cx) {
  return al_and((al_len(cx) > int64_t{15}), [&]() -> AlVal { return al_at_c<15>(cx); });
}

/// Edge-copy partner register (xa-air-ra-lx-partner-w) taken ahead of the tie hints, or -1: on AArch64 any partner
/// (xa-air-ra-lx-partner-first-p), elsewhere only a callee-saved one for an interval live across a call or cold
/// safepoint, which a caller-saved tie register would make the save plan store and reload around every such call.
[[nodiscard]] AlVal xa_air_ra_lx_partner_pre(auto iv, auto cmask, auto active, auto rs, auto s, auto cm, auto loc_map, auto idx_m, auto cx) {
  if (al_truthy(xa_air_ra_lx_partner_first_p(cx))) {
    return xa_air_ra_lx_partner_w(iv, cmask, active, rs, s, cm, loc_map, idx_m, cx);
  } else if ((al_len(cx) < int64_t{15}) || (!al_truthy(xa_air_ra_iv_crosses_any_p(iv)))) {
    return int64_t{-1};
  } else {
    const auto p = xa_air_ra_lx_partner_w(iv, cmask, active, rs, s, cm, loc_map, idx_m, cx);
    if ((p >= int64_t{0}) && ((al_at_c<10>(cx) & al_shl(int64_t{1}, p)) == int64_t{0})) {
      return p;
    } else {
      return int64_t{-1};
    }
  }
}

/// Adds weight `w` to register index `i` in the first-seen ordered `(idx . weight)` list `acc` (`out`: the entries
/// already passed, reversed), appending a new entry for an unseen index.
[[nodiscard]] AlVal xa_air_ra_pw_bump(auto acc, auto i, auto w, auto out) {
  if (al_is_null(acc)) {
    return xa_rev_prepend(out, al_list(al_cons(i, w)));
  } else if (al_head(al_head(acc)) == i) {
    return xa_rev_prepend(
      out,
      al_cons(al_cons(i, al_fx_add(al_tail(al_head(acc)), w)), al_tail(acc))
    );
  } else {
    return xa_air_ra_pw_bump(al_tail(acc), i, w, al_cons(al_head(acc), out));
  }
}

/// Accumulates the eligible registers of the partners `ps` of `vid` with their edge weights (`in-p`: `ps` are the
/// sources copied into `vid`, else the parameters `vid` is copied into); a copy missing from `ecw` weighs 1.
[[nodiscard]] AlVal xa_air_ra_pw_add(auto ps, auto vid, auto in_p, auto loc_map, auto idx_m, auto ecw, auto eligible, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    const auto q = al_head(ps);
    const auto l = al_get(loc_map, q);
    const auto i = al_if(al_is_str(l), [&]() { return al_get(idx_m, l); }, [&]() { return nullptr; });
    return xa_air_ra_pw_add(
      al_tail(ps),
      vid,
      in_p,
      loc_map,
      idx_m,
      ecw,
      eligible,
      [&]() -> AlVal {
        if (al_is_null(i) || ((eligible & al_shl(int64_t{1}, i)) == int64_t{0})) {
          return acc;
        } else {
          const auto w = al_get(ecw, al_if(al_truthy(in_p), [&]() { return xa_air_ra_ecw_key(vid, q); }, [&]() { return xa_air_ra_ecw_key(q, vid); }));
          return xa_air_ra_pw_bump(
            acc,
            i,
            al_if(al_is_null(w), [&]() { return int64_t{1}; }, [&]() { return w; }),
            nullptr
          );
        }
      }()
    );
  }
}

/// Heaviest register of the first-seen ordered `(idx . weight)` list `ws` that `rs` fits in (the earliest on ties),
/// or -1.
[[nodiscard]] AlVal xa_air_ra_pw_best(auto ws, auto active, auto rs, auto s, auto best, auto best_w) {
  if (al_is_null(ws)) {
    return best;
  } else if ((al_tail(al_head(ws)) > best_w) &&
    al_truthy(xa_air_ra_lx_fits_p(al_vec_ref(active, al_head(al_head(ws))), rs, s))) {
    return xa_air_ra_pw_best(
      al_tail(ws),
      active,
      rs,
      s,
      al_head(al_head(ws)),
      al_tail(al_head(ws))
    );
  } else {
    return xa_air_ra_pw_best(al_tail(ws), active, rs, s, best, best_w);
  }
}

/// Edge-weighted copy-coalescing hint (register index) for `iv`: among the eligible registers of its allocated edge-copy
/// partners that it fits in, the one whose partners' copies carry the largest total edge weight (ties keep the
/// xa-air-ra-lx-partner order); xa-air-ra-lx-partner itself without a weight map; -1 when none qualifies.
[[nodiscard]] AlVal xa_air_ra_lx_partner_w(auto iv, auto cmask, auto active, auto rs, auto s, auto cm, auto loc_map, auto idx_m, auto cx) {
  const auto ecw = al_if((al_len(cx) > int64_t{14}), [&]() { return al_at_c<14>(cx); }, [&]() { return nullptr; });
  const auto ein = xa_air_ra_iv_ein(iv);
  const auto eout = xa_air_ra_iv_eout(iv);
  if (al_is_null(ein) && al_is_null(eout)) {
    return int64_t{-1};
  } else if (al_is_null(ecw)) {
    return xa_air_ra_lx_partner(iv, cmask, active, rs, s, cm, loc_map, idx_m);
  } else {
    const auto eligible = xa_air_ra_bm_andnot(al_narrow<int64_t>(cmask), al_narrow<int64_t>(cm));
    const auto vid = al_at_c<0>(iv);
    if (eligible == int64_t{0}) {
      return int64_t{-1};
    } else {
      const auto ws = xa_air_ra_pw_add(
        eout,
        vid,
        nullptr,
        loc_map,
        idx_m,
        ecw,
        eligible,
        xa_air_ra_pw_add(ein, vid, true, loc_map, idx_m, ecw, eligible, nullptr)
      );
      return xa_air_ra_pw_best(ws, active, rs, s, int64_t{-1}, int64_t{0});
    }
  }
}

/// Free candidate (xa-air-ra-lx-pick-free) that avoids a fresh callee-saved register: when the first free candidate
/// is callee-saved (outside the caller mask, context slot 10) and not yet used (state slot 4), a free callee-saved
/// register already used by another interval (its prologue save is paid anyway) is taken instead. Interval candidates
/// are tried in their pool order, so caller-saved registers still come first and call-free leaf functions gain no
/// saves; -1 when no candidate is free.
/// Free candidate register index for `iv`, taking `used` mask directly (zero `st` boxing).
[[nodiscard]] AlVal xa_air_ra_lx_pick_free_cs_u(auto cands, auto active, auto rs, auto s, auto cm, auto cx, int64_t used, auto vid) {
  const auto r = xa_air_ra_lx_pick_free(cands, active, rs, s, cm, al_at_c<11>(cx), vid);
  const auto bit = al_if((r < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return al_shl(int64_t{1}, r); });
  if ((bit == int64_t{0}) ||
    (!((al_at_c<10>(cx) & bit) == int64_t{0})) ||
    (!((used & bit) == int64_t{0}))) {
    return r;
  } else {
    const auto r2 = xa_air_ra_lx_free_pass(
      cands,
      active,
      rs,
      s,
      (cm | al_fx_sub(int64_t{-1}, xa_air_ra_bm_andnot(used, al_at_c<10>(cx)))),
      nullptr,
      vid
    );
    if (r2 >= int64_t{0}) {
      return r2;
    } else {
      return r;
    }
  }
}

[[nodiscard]] AlVal xa_air_ra_lx_pick_free_cs(auto cands, auto active, auto rs, auto s, auto cm, auto cx, auto st, auto vid) {
  return xa_air_ra_lx_pick_free_cs_u(cands, active, rs, s, cm, cx, al_at_c<4>(st), vid);
}

/// True when the AIR-L instruction `op dsts args` is an `f64` constant (`(l.bitcast (type f64) (i bits))`) that one
/// register instruction rebuilds on `tname`, cheaper than a stack reload: `+0.0` (all bits clear, never `-0.0`) on both
/// targets (x86-64 `pxor`, AArch64 `movi`) and on AArch64 every `fmov` 8-bit immediate (0.5, 1.0, -1.25, ...).
[[nodiscard]] AlVal xa_air_ra_remat_f64_p(auto op, auto dsts, auto args, auto tname) {
  return al_and(
    al_equal(op, "l.bitcast"),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(dsts),
        [&]() -> AlVal {
          return al_and(
            al_is_null(al_tail(dsts)),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_str(al_nth(int64_t{1}, al_head(dsts))), "f64"),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(args),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_pair(al_tail(args)),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_null(al_tail(al_tail(args))),
                            [&]() -> AlVal {
                              return al_and(
                                al_is_pair(al_head(args)),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_eq(al_head(al_head(args)), al_sym("imm-type")),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_is_pair(al_tail(al_head(args))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_equal(al_str(al_nth(int64_t{1}, al_head(args))), "f64"),
                                            [&]() -> AlVal {
                                              return [&]() -> AlVal {
                                                const auto b = al_nth(int64_t{1}, args);
                                                return al_and(
                                                  al_is_pair(b),
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      al_eq(al_head(b), al_sym("imm-i")),
                                                      [&]() -> AlVal {
                                                        return al_and(
                                                          al_is_pair(al_tail(b)),
                                                          [&]() -> AlVal {
                                                            return [&]() -> AlVal {
                                                              const auto bits = al_nth(int64_t{1}, b);
                                                              return (al_equal(bits, int64_t{0}) ||
                                                                (al_equal(tname, "aarch64") &&
                                                                  al_is_int(bits) &&
                                                                  (!al_is_f64(bits)) &&
                                                                  (bits >= int64_t{0}) &&
                                                                  (bits < (int64_t{4294967296LL} * int64_t{4294967296LL})) &&
                                                                  (xa_be_a64_fmov_imm8(bits) >= int64_t{0})));
                                                            }();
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

/// The pre-allocation split set `split` (name -> t) without its `f64` constants (`defs`: name -> defining instruction)
/// unless `target` is x86-64: there an `f64` live across a call or safepoint always takes a stack slot, while AArch64
/// keeps it in a callee-saved FP register whose one save beats a rebuild at every use (a spill still triggers the
/// spill-driven retry, xa-air-ra-remat-fn).
[[nodiscard]] AlVal xa_air_ra_remat_presplit_keep(auto split, auto defs, auto target) {
  if (al_equal(xa_air_ra_tgt_name(al_narrow<std::vector<AlVal>>(target)), "x86-64")) {
    return split;
  } else {
    return xa_air_ra_remat_keep_val(al_map_keys(split), defs, split);
  }
}

/// `split` without the names of `ks` whose definition in `defs` is not an `h.const`.
[[nodiscard]] AlVal xa_air_ra_remat_keep_val(auto ks, auto defs, auto split) {
  if (al_is_null(ks)) {
    return split;
  } else if (al_equal(al_str(xa_air_inst_op(al_get(defs, al_head(ks)))), "h.const")) {
    return xa_air_ra_remat_keep_val(al_tail(ks), defs, split);
  } else {
    return xa_air_ra_remat_keep_val(al_tail(ks), defs, al_del(split, al_head(ks)));
  }
}

/// AArch64 coalescing preference kind of a single-def AIR-L op (first character after `l.` is `c`), in the encoding of
/// xa-air-ra-op-hint-kind: 3 (prefer the first operand's register, then the second's) for the three-address integer and
/// float ALU ops and 1 for the unary ones, so a value updated in a loop keeps its register when its old value dies at the
/// update and the backedge copy becomes a self-move; else 0. Only a preference: the operands need no tie.
[[nodiscard]] AlVal xa_air_ra_a64_hint_kind(auto op, auto c) {
  if (c == int64_t{97}) {
    if (al_equal(op, "l.add") || al_equal(op, "l.and")) {
      return int64_t{3};
    } else {
      return int64_t{0};
    }
  } else if (c == int64_t{115}) {
    if (al_equal(op, "l.sub") ||
      al_equal(op, "l.shl") ||
      al_equal(op, "l.shr") ||
      al_equal(op, "l.sar")) {
      return int64_t{3};
    } else {
      return int64_t{0};
    }
  } else if (c == int64_t{111}) {
    if (al_equal(op, "l.or")) {
      return int64_t{3};
    } else {
      return int64_t{0};
    }
  } else if (c == int64_t{120}) {
    if (al_equal(op, "l.xor")) {
      return int64_t{3};
    } else {
      return int64_t{0};
    }
  } else if (c == int64_t{109}) {
    if (al_equal(op, "l.mul")) {
      return int64_t{3};
    } else {
      return int64_t{0};
    }
  } else if (c == int64_t{110}) {
    if (al_equal(op, "l.not") || al_equal(op, "l.neg")) {
      return int64_t{1};
    } else {
      return int64_t{0};
    }
  } else if (c == int64_t{102}) {
    if (al_equal(op, "l.fadd") ||
      al_equal(op, "l.fsub") ||
      al_equal(op, "l.fmul") ||
      al_equal(op, "l.fdiv") ||
      al_equal(op, "l.fmin") ||
      al_equal(op, "l.fmax")) {
      return int64_t{3};
    } else {
      return int64_t{0};
    }
  } else {
    return int64_t{0};
  }
}

/// AIR-L remat fixture: `+0.0` and `fmov`-immediate `f64` constants (k of them past the first two) live across two calls.
[[nodiscard]] AlVal xa_air_ra_bs_remat_f64_src(auto k) {
  return al_cat("(func rm_f64 ((x val) (w f64)) -> (f64) (attrs (effects read write alloc move hp trap div)) ", "(block entry ((x val) (w f64)) (= (z0 f64) (l.bitcast (type f64) (i 0))) ", "(= (z1 f64) (l.bitcast (type f64) (i 4607182418800017408))) ", xa_air_ra_bs_rf64_defs(int64_t{0}, k, ""), "(= (r1 val) (call g x)) (= (a0 f64) (l.fadd w z0)) (= (r2 val) (call g r1)) (= (b0 f64) (l.fmul a0 z1)) ", xa_air_ra_bs_rf64_uses(int64_t{0}, k, ""), "(= (c f64) (l.fadd b", al_str(k), " z0)) (ret c)))");
}

/// Definitions `q<i> = 0.5 * (i + 2)` (exact `fmov` immediates for i < 14) for i in [i, k).
[[nodiscard]] AlVal xa_air_ra_bs_rf64_defs(auto i, auto k, auto acc) {
  if (i >= k) {
    return acc;
  } else {
    return xa_air_ra_bs_rf64_defs(
      al_fx_add(i, int64_t{1}),
      k,
      al_cat(acc, "(= (q", al_str(i), " f64) (l.bitcast (type f64) (i ", al_str(xa_air_ra_bs_rf64_bits(i)), "))) ")
    );
  }
}

/// IEEE-754 bits of `0.5 * (i + 2)` for 0 <= i < 14 (1.0 through 7.5).
[[nodiscard]] AlVal xa_air_ra_bs_rf64_bits(auto i) {
  return al_nth(i, al_list(
    int64_t{4607182418800017408LL},
    int64_t{4609434218613702656LL},
    int64_t{4611686018427387904LL},
    int64_t{4612811918334230528LL},
    int64_t{4613937818241073152LL},
    int64_t{4615063718147915776LL},
    int64_t{4616189618054758400LL},
    int64_t{4617315517961601024LL},
    int64_t{4617878467915022336LL},
    int64_t{4618441417868443648LL},
    int64_t{4619004367821864960LL},
    int64_t{4619567317775286272LL},
    int64_t{4620130267728707584LL},
    int64_t{4620693217682128896LL}
  ));
}

/// Uses `b<i+1> = b<i> + q<i>` after the calls for i in [i, k).
[[nodiscard]] AlVal xa_air_ra_bs_rf64_uses(auto i, auto k, auto acc) {
  if (i >= k) {
    return acc;
  } else {
    return xa_air_ra_bs_rf64_uses(
      al_fx_add(i, int64_t{1}),
      k,
      al_cat(acc, "(= (b", al_str(al_fx_add(i, int64_t{1})), " f64) (l.fadd b", al_str(i), " q", al_str(i), ")) ")
    );
  }
}

/// True when no rematerializable `f64` constant of the final function `fn1` (allocation `ra1` of `mfn1`) lives in a
/// stack slot.
[[nodiscard]] AlVal xa_air_ra_bs_rf64_none_left_p(auto fn1, auto mfn1, auto ra1, auto target) {
  const auto sc = xa_air_ra_remat_scan_blks(
    xa_air_fn_blocks(fn1),
    int64_t{0},
    al_len(xa_air_fn_blocks(fn1)),
    xa_air_ra_tgt_name(al_narrow<std::vector<AlVal>>(target)),
    AlMap{},
    AlMap{}
  );
  return (al_len(xa_air_ra_remat_spilled(
    al_at_c<2>(mfn1),
    int64_t{0},
    al_len(al_at_c<2>(mfn1)),
    xa_air_ra_res_loc_map(ra1),
    al_nth(int64_t{0}, sc),
    AlMap{},
    AlMap{}
  )) == int64_t{0});
}

/// One target's `f64` remat check through the backend allocation `rm` (xa-be-x64-ra-remat / xa-be-a64-ra-remat):
/// the function was split, the frame is strictly smaller than the unsplit allocation's, the post-RA checker accepts it
/// and no cheap `f64` constant is left in a stack slot.
[[nodiscard]] AlVal xa_air_ra_bs_rf64_ok_p(auto air_fn, auto mir0, auto rm, auto target) {
  const auto ra0 = xa_air_ra_allocate(al_nth(int64_t{0}, mir0), target);
  const auto mfn1 = al_nth(int64_t{0}, al_nth(int64_t{1}, rm));
  const auto ra1 = al_nth(int64_t{2}, rm);
  return al_and(
    (!(al_eq(al_nth(int64_t{0}, rm), air_fn))),
    [&]() -> AlVal {
      return al_and(
        (xa_air_ra_res_total_frame_bytes(ra1) < xa_air_ra_res_total_frame_bytes(ra0)),
        [&]() -> AlVal {
          return al_and(
            (!(al_is_null(al_head(xa_air_ra_check_result(mfn1, target, ra1))))),
            [&]() -> AlVal {
              return xa_air_ra_bs_rf64_none_left_p(al_nth(int64_t{0}, rm), mfn1, ra1, target);
            }
          );
        }
      );
    }
  );
}

/// Bench-suite group: x86-64 splits `+0.0` across calls before allocation (no callee-saved FP register), AArch64 keeps
/// the two-constant fixture in callee-saved FP registers (unsplit) and rematerializes the spilled `fmov` immediates of
/// the 12-constant fixture by the spill-driven retry, both with a clean post-RA check and a smaller frame.
[[nodiscard]] AlVal xa_air_ra_bs_remat_f64(auto tx64, auto ta64) {
  const auto f0 = al_tail(xa_air_parse_func(al_head(xa_std_parse_lisp(xa_air_ra_bs_remat_f64_src(int64_t{0})))));
  const auto f12 = al_tail(xa_air_parse_func(al_head(xa_std_parse_lisp(xa_air_ra_bs_remat_f64_src(int64_t{12})))));
  return al_and(
    xa_air_ra_bs_rf64_ok_p(
      f0,
      xa_be_x64_build_mir(f0, tx64),
      xa_be_x64_ra_remat(f0, nullptr, true, tx64, nullptr),
      tx64
    ),
    [&]() -> AlVal {
      return al_and(
        al_eq(xa_air_ra_remat_presplit(f0, ta64), f0),
        [&]() -> AlVal {
          return xa_air_ra_bs_rf64_ok_p(
            f12,
            xa_be_a64_build_mir_with_scan(f12, ta64, nullptr),
            xa_be_a64_ra_remat(f12, nullptr, true, ta64, nullptr),
            ta64
          );
        }
      );
    }
  );
}

/// AIR-L loop-coalescing fixture 1: four `val` accumulators updated through raw arithmetic and re-tagged with
/// `l.fix.word`, so every update can stay in its loop parameter's register.
[[nodiscard]] AlVal xa_air_ra_bs_lc_src1() {
  return al_cat("(func lc ((n val) (i val) (a val) (b val) (c val)) -> (val) (attrs (effects div)) ", "(block entry ((n val) (i val) (a val) (b val) (c val)) (jump hd i a b c)) ", "(block hd ((i1 val) (a1 val) (b1 val) (c1 val)) (attrs loop-header) ", "(= (li i64) (l.val.bits i1)) (= (ln i64) (l.val.bits n)) (= (k b1) (l.lt li ln)) (br k body ex)) ", "(block body () (= (la i64) (l.val.bits a1)) (= (lb i64) (l.val.bits b1)) (= (lc i64) (l.val.bits c1)) ", "(= (ni i64) (l.add li (i 8))) (= (na i64) (l.add la li)) (= (nb i64) (l.xor lb (i 16))) ", "(= (nc i64) (l.sub lc (i 24))) (= (vc val) (l.fix.word nc) (attr tag0 t)) ", "(= (vb val) (l.fix.word nb) (attr tag0 t)) (= (va val) (l.fix.word na) (attr tag0 t)) ", "(= (vi val) (l.fix.word ni) (attr tag0 t)) (jump hd vi va vb vc)) ", "(block ex () (= (r1 i64) (l.val.bits a1)) (= (r2 i64) (l.val.bits b1)) (= (r3 i64) (l.add r1 r2)) ", "(= (r val) (l.fix.word r3)) (ret r)))");
}

/// AIR-L loop-coalescing fixture 2: a loop join whose parameter is fed by a hot fast path and two cold runtime calls (both
/// results in the return register), so the edge weights, not the partner count, steer the parameter to the hot value.
[[nodiscard]] AlVal xa_air_ra_bs_lc_src2() {
  return al_cat("(func lj ((n val) (i val) (a val)) -> (val) (attrs (effects read write alloc move hp trap div)) ", "(block entry ((n val) (i val) (a val)) (jump hd i a)) ", "(block hd ((i1 val) (a1 val)) (attrs loop-header) ", "(= (li i64) (l.val.bits i1)) (= (ln i64) (l.val.bits n)) (= (k b1) (l.lt li ln)) (br k body ex)) ", "(block body () (= (la i64) (l.val.bits a1)) (= (sh i64) (l.shl la (i 1))) (= (ov b1) (l.lt sh la)) ", "(br ov cold1 chk)) ", "(block chk () (= (z b1) (l.eq sh (i 0))) (br z cold2 hot)) ", "(block hot () (= (vf val) (l.fix.word sh) (attr tag0 t)) (jump join vf)) ", "(block cold1 () (attrs cold) (= (vb val) (call.rt (sym rt_i64_to_val) sh)) (jump join vb)) ", "(block cold2 () (attrs cold) (= (vc val) (call.rt (sym rt_i64_to_val) la)) (jump join vc)) ", "(block join ((p val)) (= (lp i64) (l.val.bits p)) (= (na i64) (l.and lp (i 65528))) ", "(= (ni i64) (l.add li (i 8))) (= (va val) (l.fix.word na) (attr tag0 t)) ", "(= (vi val) (l.fix.word ni) (attr tag0 t)) (jump hd vi va)) ", "(block ex () (ret a1)))");
}

/// True when the vregs named `a` and `b` share one register in the backend allocation `rm` (`(air-fn mir-res ra-res)`).
[[nodiscard]] AlVal xa_air_ra_bs_lc_same_p(auto rm, auto a, auto b) {
  const auto vmap = al_nth(int64_t{1}, al_nth(int64_t{1}, rm));
  const auto lm = xa_air_ra_res_loc_map(al_nth(int64_t{2}, rm));
  const auto la = al_get(lm, xa_air_ra_vmap_get(vmap, a));
  return (al_is_str(la) && al_equal(la, al_get(lm, xa_air_ra_vmap_get(vmap, b))));
}

/// One target's loop-coalescing check of the backend allocation `rm` of a fixture: the post-RA checker accepts it,
/// the allocator sees the loop, the hot loop blocks need at most `max-movs` register moves and (when `a` is a name) vregs `a` and `b` share a register.
[[nodiscard]] AlVal xa_air_ra_bs_lc_ok_p(auto rm, auto target, auto max_movs, auto a, auto b) {
  const auto mfn = al_nth(int64_t{0}, al_nth(int64_t{1}, rm));
  const auto res = al_nth(int64_t{2}, rm);
  return al_and(
    (!(al_is_null(al_head(xa_air_ra_check_result(mfn, target, res))))),
    [&]() -> AlVal {
      return al_and(
        (!(al_is_null(xa_air_ra_loop_depths(xa_air_ra_res_order(res), al_at_c<3>(mfn))))),
        [&]() -> AlVal {
          return al_and(
            (al_nth(int64_t{1}, xa_air_ra_loop_stats_res(mfn, res, xa_air_ra_ls_fw(rm, target))) <= max_movs),
            [&]() -> AlVal {
              return al_or(al_is_null(a), [&]() -> AlVal { return xa_air_ra_bs_lc_same_p(rm, a, b); });
            }
          );
        }
      );
    }
  );
}

/// Bench-suite group: the loop accumulators of fixture 1 keep their registers across the backedge (x86-64: only the
/// induction update, whose old value is still read, moves; AArch64: one move), and the join parameter of fixture 2
/// shares the hot path's register (the moves go to the cold call edges) on both targets.
[[nodiscard]] AlVal xa_air_ra_bs_loop_coalesce(auto tx64, auto ta64) {
  const auto f1 = al_tail(xa_air_parse_func(al_head(xa_std_parse_lisp(xa_air_ra_bs_lc_src1()))));
  const auto f2 = al_tail(xa_air_parse_func(al_head(xa_std_parse_lisp(xa_air_ra_bs_lc_src2()))));
  return al_and(
    xa_air_ra_bs_lc_ok_p(
      xa_be_x64_ra_remat(f1, nullptr, true, tx64, nullptr),
      tx64,
      int64_t{2},
      nullptr,
      nullptr
    ),
    [&]() -> AlVal {
      return al_and(
        xa_air_ra_bs_lc_ok_p(
          xa_be_a64_ra_remat(f1, nullptr, true, ta64, nullptr),
          ta64,
          int64_t{1},
          nullptr,
          nullptr
        ),
        [&]() -> AlVal {
          return al_and(
            xa_air_ra_bs_lc_ok_p(
              xa_be_x64_ra_remat(f2, nullptr, true, tx64, nullptr),
              tx64,
              int64_t{2},
              "p",
              "sh"
            ),
            [&]() -> AlVal {
              return xa_air_ra_bs_lc_ok_p(
                xa_be_a64_ra_remat(f2, nullptr, true, ta64, nullptr),
                ta64,
                int64_t{4},
                "p",
                "sh"
              );
            }
          );
        }
      );
    }
  );
}

/// Loop depth of block `b` under the depth vector `dv` (nil: no loop), 0 for a cold block.
[[nodiscard]] AlVal xa_air_ra_ls_depth(auto blks, auto dv, auto b) {
  if (al_is_null(dv) || al_truthy(al_at_c<2>(al_vec_ref(blks, b)))) {
    return int64_t{0};
  } else {
    return al_vec_ref(dv, b);
  }
}

/// `(total . in-loop)` edge-copy moves of the resolved parallel copies `pcs` (`(bid succ movs)` entries).
[[nodiscard]] AlVal xa_air_ra_ls_edge_movs(auto pcs, auto blks, auto dv, auto tot, auto lp) {
  if (al_is_null(pcs)) {
    return al_cons(tot, lp);
  } else {
    const auto pc = al_head(pcs);
    const auto k = xa_list_len(al_nth(int64_t{2}, pc));
    const auto in_p = ((xa_air_ra_ls_depth(blks, dv, al_nth(int64_t{0}, pc)) > int64_t{0}) &&
      (xa_air_ra_ls_depth(blks, dv, al_nth(int64_t{1}, pc)) > int64_t{0}));
    return xa_air_ra_ls_edge_movs(
      al_tail(pcs),
      blks,
      dv,
      al_fx_add(tot, k),
      al_if(al_truthy(in_p), [&]() { return al_fx_add(lp, k); }, [&]() { return lp; })
    );
  }
}

/// Operands of `opnds` whose vreg lives in a stack slot of `loc-map`, added to `acc`.
[[nodiscard]] AlVal xa_air_ra_ls_slot_opnds(auto opnds, auto loc_map, auto acc) {
  if (al_is_null(opnds)) {
    return acc;
  } else {
    return xa_air_ra_ls_slot_opnds(
      al_tail(opnds),
      loc_map,
      al_if(al_truthy(xa_air_ra_any_slot_p(al_get(loc_map, al_at_c<1>(al_head(opnds))))), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Register moves operand constraints of `opnds` (uses, or defs with uses `uses`) need under `loc-map`: a fixed
/// register other than the location, or a tied def away from its source.
[[nodiscard]] AlVal xa_air_ra_ls_con_movs(auto opnds, auto uses, auto loc_map, auto acc) {
  if (al_is_null(opnds)) {
    return acc;
  } else {
    const auto o = al_head(opnds);
    const auto con = al_at_c<2>(o);
    const auto loc = al_get(loc_map, al_at_c<1>(o));
    const auto k = [&]() -> AlVal {
      if (!al_is_pair(con)) {
        return int64_t{0};
      } else if (al_eq(al_head(con), al_sym("fixed"))) {
        if (al_equal(loc, al_nth(int64_t{1}, con))) {
          return int64_t{0};
        } else {
          return int64_t{1};
        }
      } else if (al_eq(al_head(con), al_sym("tied")) &&
        al_is_int(al_nth(int64_t{1}, con)) &&
        (al_nth(int64_t{1}, con) < xa_list_len(uses))) {
        if (al_equal(loc, al_get(loc_map, al_at_c<1>(al_nth(al_nth(int64_t{1}, con), uses))))) {
          return int64_t{0};
        } else {
          return int64_t{1};
        }
      } else {
        return int64_t{0};
      }
    }();
    return xa_air_ra_ls_con_movs(al_tail(opnds), uses, loc_map, al_fx_add(acc, k));
  }
}

/// 1 when the single-def re-typing instruction `mi` (lowered to a register move) moves between two different
/// locations under `lx` = `#(loc-map fw)`, else 0. An `l.fix.word` counts when `fw` is t (x86-64: two-address, so a
/// different destination costs a move) or holds its def (AArch64: a proven tag makes it a plain move, else one `and`).
[[nodiscard]] AlVal xa_air_ra_ls_copy_mov(auto mi, auto lx) {
  const auto op = al_at_c<0>(mi);
  const auto uses = al_at_c<1>(mi);
  const auto defs = al_at_c<2>(mi);
  const auto lm = al_at_c<0>(lx);
  const auto fw = al_at_c<1>(lx);
  if (al_is_pair(uses) &&
    al_is_null(al_tail(uses)) &&
    al_is_pair(defs) &&
    al_is_null(al_tail(defs)) &&
    (al_truthy(xa_air_ra_copy_op_p(op)) ||
      (al_equal(op, "l.fix.word") &&
        (al_eq(fw, true) || ((!al_is_null(fw)) && al_has(fw, al_at_c<1>(al_head(defs))))))) &&
    (!(al_equal(al_get(lm, al_at_c<1>(al_head(uses))), al_get(lm, al_at_c<1>(al_head(defs))))))) {
    return int64_t{1};
  } else {
    return int64_t{0};
  }
}

/// `(moves . slot-refs)` of the instructions `minsts[i..n)` added to `acc`: constraint and copy moves, and stack-slot
/// operand references (`lx` as in xa-air-ra-ls-copy-mov).
[[nodiscard]] AlVal xa_air_ra_ls_slot_insts(auto minsts, auto i, auto n, auto lx, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto mi = al_vec_ref(minsts, i);
    const auto uses = al_at_c<1>(mi);
    const auto defs = al_at_c<2>(mi);
    const auto lm = al_at_c<0>(lx);
    const auto mv = al_fx_add(xa_air_ra_ls_copy_mov(mi, lx), xa_air_ra_ls_con_movs(defs, uses, lm, xa_air_ra_ls_con_movs(uses, uses, lm, int64_t{0})));
    return xa_air_ra_ls_slot_insts(
      minsts,
      al_fx_add(i, int64_t{1}),
      n,
      lx,
      al_cons(al_fx_add(al_head(acc), mv), xa_air_ra_ls_slot_opnds(defs, lm, xa_air_ra_ls_slot_opnds(uses, lm, al_tail(acc))))
    );
  }
}

/// `(moves . slot-refs)` (xa-air-ra-ls-slot-insts) inside the hot loop blocks of `ord`.
[[nodiscard]] AlVal xa_air_ra_ls_slot_refs(auto ord, auto blks, auto dv, auto lx, auto acc) {
  if (al_is_null(ord)) {
    return acc;
  } else {
    const auto b = al_head(ord);
    return xa_air_ra_ls_slot_refs(
      al_tail(ord),
      blks,
      dv,
      lx,
      [&]() -> AlVal {
        if (xa_air_ra_ls_depth(blks, dv, b) > int64_t{0}) {
          const auto mis = al_at_c<4>(al_vec_ref(blks, b));
          return xa_air_ra_ls_slot_insts(mis, int64_t{0}, al_len(mis), lx, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Execution-weighted move cost of an allocation: every edge-copy move, constraint or copy move and stack-slot operand
/// reference of `ord`'s blocks times its block's spill weight (xa-air-ra-w-blk-bw), with edge copies `pcs`.
[[nodiscard]] AlVal xa_air_ra_ls_wcost(auto ord, auto blks, auto dv, auto lx, auto pcs, auto acc) {
  if (al_is_pair(pcs)) {
    const auto pc = al_head(pcs);
    return xa_air_ra_ls_wcost(
      ord,
      blks,
      dv,
      lx,
      al_tail(pcs),
      al_fx_add(acc, al_fx_mul(xa_list_len(al_nth(int64_t{2}, pc)), xa_air_ra_w_blk_bw(al_vec_ref(blks, al_nth(int64_t{0}, pc)), al_nth(int64_t{0}, pc), dv)))
    );
  } else if (al_is_null(ord)) {
    return acc;
  } else {
    const auto b = al_head(ord);
    const auto blk = al_vec_ref(blks, b);
    const auto mis = al_at_c<4>(blk);
    const auto r = xa_air_ra_ls_slot_insts(
      mis,
      int64_t{0},
      al_len(mis),
      lx,
      al_cons(int64_t{0}, int64_t{0})
    );
    return xa_air_ra_ls_wcost(
      al_tail(ord),
      blks,
      dv,
      lx,
      nullptr,
      al_fx_add(acc, al_fx_mul(al_fx_add(al_head(r), al_tail(r)), xa_air_ra_w_blk_bw(blk, b, dv)))
    );
  }
}

/// Vreg IDs (under the MIR name map `vmap`) of the `l.fix.word` definitions of `insts[i..n)` with a proven tag
/// (`tag0`), added to `m`.
[[nodiscard]] AlVal xa_air_ra_ls_tag0_insts(auto insts, auto i, auto n, auto vmap, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto vid = [&]() -> AlVal {
      if (al_equal(al_str(xa_air_inst_op(ins)), "l.fix.word") &&
        al_is_pair(dsts) &&
        al_truthy(xa_be_a64_attr_flag_p(xa_air_inst_attrs(ins), "tag0"))) {
        return xa_air_ra_vmap_get(vmap, al_nth(int64_t{0}, al_head(dsts)));
      } else {
        return nullptr;
      }
    }();
    return xa_air_ra_ls_tag0_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      vmap,
      al_if(al_is_int(vid), [&]() { return al_put(m, vid, true); }, [&]() { return m; })
    );
  }
}

/// xa-air-ra-ls-tag0-insts over every block of `blocks` from `b`.
[[nodiscard]] AlVal xa_air_ra_ls_tag0(auto blocks, auto b, auto vmap, auto m) {
  if (b >= al_len(blocks)) {
    return m;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_ra_ls_tag0(
      blocks,
      al_fx_add(b, int64_t{1}),
      vmap,
      xa_air_ra_ls_tag0_insts(insts, int64_t{0}, al_len(insts), vmap, m)
    );
  }
}

/// Number of vregs `vregs[i..n)` placed in a stack slot.
[[nodiscard]] AlVal xa_air_ra_ls_n_slots(auto vregs, auto i, auto n, auto loc_map, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_ra_ls_n_slots(
      vregs,
      al_fx_add(i, int64_t{1}),
      n,
      loc_map,
      al_if(al_truthy(xa_air_ra_any_slot_p(al_get(loc_map, al_at_c<0>(al_vec_ref(vregs, i))))), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Statistics `(edge-movs loop-movs loop-slot-refs slots callee-saves frame-bytes wcost)` of allocation `res` of `mfn`
/// (MIR-level estimates: an instruction may count both a copy and a constraint move, and an operand per reference):
/// all edge-copy moves; the register moves inside hot loop blocks (their outgoing edge copies, unmet fixed and tied
/// constraints and re-typing copies between two registers); the stack-slot operand references there (reloads and spill
/// stores); the stack-slot vregs; the callee-saved registers saved; the frame size; the weighted cost xa-air-ra-ls-wcost
/// (`fw`: the `l.fix.word` move rule of xa-air-ra-ls-copy-mov).
[[nodiscard]] AlVal xa_air_ra_loop_stats_res(auto mfn, auto res, auto fw) {
  const auto blks = al_at_c<3>(mfn);
  const auto vregs = al_at_c<2>(mfn);
  const auto ord = xa_air_ra_res_order(res);
  const auto dv = xa_air_ra_loop_depths(ord, blks);
  const auto lm = xa_air_ra_res_loc_map(res);
  const auto lx = std::vector<AlVal>{lm, fw};
  const auto em = xa_air_ra_ls_edge_movs(xa_air_ra_res_parcopies(res), blks, dv, int64_t{0}, int64_t{0});
  const auto sr = xa_air_ra_ls_slot_refs(ord, blks, dv, lx, al_cons(int64_t{0}, int64_t{0}));
  return al_list(
    al_head(em),
    al_fx_add(al_tail(em), al_head(sr)),
    al_tail(sr),
    xa_air_ra_ls_n_slots(vregs, int64_t{0}, al_len(vregs), lm, int64_t{0}),
    al_fx_add(xa_list_len(xa_air_ra_res_saved_roots(res)), al_fx_add(xa_list_len(xa_air_ra_res_saved_rawsave(res)), xa_list_len(xa_air_ra_res_saved_fpsave(res)))),
    xa_air_ra_res_total_frame_bytes(res),
    xa_air_ra_ls_wcost(ord, blks, dv, lx, xa_air_ra_res_parcopies(res), int64_t{0})
  );
}

/// Per-target statistics of AIR-L function `fn` through the backend rematerializing allocations.
[[nodiscard]] AlVal xa_air_ra_loop_stats_fn(auto fn, auto tx, auto ta) {
  const auto rx = xa_be_x64_ra_remat(fn, nullptr, nullptr, tx, nullptr);
  const auto ra = xa_be_a64_ra_remat(fn, nullptr, nullptr, ta, nullptr);
  return al_list(
    xa_air_fn_name(fn),
    al_cons(al_sym("x64"), xa_air_ra_loop_stats_res(
      al_nth(int64_t{0}, al_nth(int64_t{1}, rx)),
      al_nth(int64_t{2}, rx),
      xa_air_ra_ls_fw(rx, tx)
    )),
    al_cons(al_sym("a64"), xa_air_ra_loop_stats_res(
      al_nth(int64_t{0}, al_nth(int64_t{1}, ra)),
      al_nth(int64_t{2}, ra),
      xa_air_ra_ls_fw(ra, ta)
    ))
  );
}

/// The `l.fix.word` move rule (xa-air-ra-ls-copy-mov) of the backend allocation `rm` (`(air-fn mir-res ra-res)`) on
/// `target`: t on x86-64, else the proven-tag definitions of its final function.
[[nodiscard]] AlVal xa_air_ra_ls_fw(auto rm, auto target) {
  if (al_equal(xa_air_ra_tgt_name(al_narrow<std::vector<AlVal>>(target)), "x86-64")) {
    return true;
  } else {
    return xa_air_ra_ls_tag0(
      xa_air_fn_blocks(al_nth(int64_t{0}, rm)),
      int64_t{0},
      al_nth(int64_t{1}, al_nth(int64_t{1}, rm)),
      AlMap{}
    );
  }
}

/// Statistics of the `func` forms of `forms` whose names do not start with `xa-` (the embedded standard library).
[[nodiscard]] AlVal xa_air_ra_loop_stats_forms(auto forms, auto tx, auto ta, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(forms)) &&
    al_equal(xa_air_ident_str(al_head(al_head(forms))), "func") &&
    (!(al_truthy(xa_air_ra_parcopy_starts_with_p(
      xa_air_ident_str(al_nth(int64_t{1}, al_head(forms))),
      "xa-"
    ))))) {
    const auto pr = xa_air_parse_func(al_head(forms));
    return xa_air_ra_loop_stats_forms(
      al_tail(forms),
      tx,
      ta,
      al_cons([&]() -> AlVal {
        if (al_truthy(al_head(pr))) {
          return xa_air_ra_loop_stats_fn(al_tail(pr), tx, ta);
        } else {
          return al_list(
            xa_air_ident_str(al_nth(int64_t{1}, al_head(forms))),
            al_sym("error"),
            al_tail(pr)
          );
        }
      }(), acc)
    );
  } else {
    return xa_air_ra_loop_stats_forms(al_tail(forms), tx, ta, acc);
  }
}

/// `--call xa-air-ra-loop-stats --aln-file-arg <air-l>`: per-function loop allocation statistics of an AIR-L module
/// dump (`alien --emit-air-l`, or bare `func` forms), one `(name (x64 ...) (a64 ...))` entry each (fields as
/// xa-air-ra-loop-stats-res), or `(name error msg)` for a function that does not parse.
[[nodiscard]] AlVal xa_air_ra_loop_stats(auto forms) {
  const auto fs = [&]() -> AlVal {
    if (al_is_pair(forms) &&
      al_is_pair(al_head(forms)) &&
      al_equal(xa_air_ident_str(al_head(al_head(forms))), "air-module")) {
      return al_tail(al_head(forms));
    } else if (al_is_pair(forms)) {
      return forms;
    } else {
      return nullptr;
    }
  }();
  return xa_air_ra_loop_stats_forms(fs, xa_air_ra_target_x64(), xa_air_ra_target_a64(), nullptr);
}

/// Updates `(child . depth)` in alist `al` to keep the maximum enclosing loop depth for `child`.
// local
[[nodiscard]] AlVal xa_air_ra_rpo_alist_max(auto al, auto child, auto depth, auto acc) {
  if (al_is_null(al)) {
    return al_cons(al_cons(child, depth), acc);
  } else if (al_head(al_head(al)) == child) {
    return xa_rev_prepend(
      acc,
      al_cons(al_cons(child, al_if((depth > al_tail(al_head(al))), [&]() { return depth; }, [&]() { return al_tail(al_head(al)); })), al_tail(al))
    );
  } else {
    return xa_air_ra_rpo_alist_max(al_tail(al), child, depth, al_cons(al_head(al), acc));
  }
}

/// Marks every `(parent -> child)` DFS-path edge from backedge source down to loop header `hd` with `hd`'s depth.
// local
[[nodiscard]] AlVal xa_air_ra_rpo_mark_path(auto frames, auto hd, auto depth, auto heads) {
  if (al_is_null(frames) ||
    (depth <= int64_t{0}) ||
    (al_head(al_head(frames)) == hd) ||
    al_is_null(al_tail(frames))) {
    return heads;
  } else {
    const auto child = al_head(al_head(frames));
    const auto parent = al_head(al_head(al_tail(frames)));
    const auto cur = al_get(heads, parent);
    return xa_air_ra_rpo_mark_path(
      al_tail(frames),
      hd,
      depth,
      al_put(heads, parent, xa_air_ra_rpo_alist_max(cur, child, depth, nullptr))
    );
  }
}

/// Inserts successor `s` (of loop depth `ds`) into `acc` sorted stably by ascending loop depth.
// local
[[nodiscard]] AlVal xa_air_ra_rpo_ins_depth(auto s, auto ds, auto al, auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(al_cons(s, acc));
  } else if (ds < xa_air_ra_rpo_edge_depth(al_head(xs), al)) {
    return xa_rev_prepend(acc, al_cons(s, xs));
  } else {
    return xa_air_ra_rpo_ins_depth(s, ds, al, al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Sorts hot successors stably by ascending innermost loop depth (outer/exit first in DFS -> inner body first in RPO).
// local
[[nodiscard]] AlVal xa_air_ra_rpo_sort_hot(auto ss, auto al, auto acc) {
  if (al_is_null(ss)) {
    return acc;
  } else {
    const auto s = al_head(ss);
    return xa_air_ra_rpo_sort_hot(
      al_tail(ss),
      al,
      xa_air_ra_rpo_ins_depth(s, xa_air_ra_rpo_edge_depth(s, al), al, acc, nullptr)
    );
  }
}

/// Builds full per-register occupancy lists `(end . (ranges . iv))` from all register-assigned intervals in `ivs`.
[[nodiscard]] AlVal xa_air_ra_lx_refill_occ(auto ivs, auto loc_map, auto idx_m, auto occ) {
  if (al_is_null(ivs)) {
    return occ;
  } else {
    const auto iv = al_head(ivs);
    const auto s = al_at_c<2>(iv);
    const auto loc = al_if((s < int64_t{0}), [&]() { return nullptr; }, [&]() { return al_get(loc_map, al_at_c<0>(iv)); });
    const auto i = al_if(al_is_str(loc), [&]() { return al_get(idx_m, loc); }, [&]() { return nullptr; });
    return xa_air_ra_lx_refill_occ(
      al_tail(ivs),
      loc_map,
      idx_m,
      al_if(al_is_null(i), [&]() { return occ; }, [&]() { return al_vec_set(occ, i, al_cons(al_cons(al_at_c<3>(iv), al_cons(xa_air_ra_iv_ranges(iv), iv)), al_vec_ref(occ, i))); })
    );
  }
}

/// Tags each spilled interval with negated spill weight so `xa-air-ra-sort-car` orders heaviest spills first.
// local
[[nodiscard]] AlVal xa_air_ra_lx_refill_tag(auto spills, auto wm, auto acc) {
  if (al_is_null(spills)) {
    return xa_air_ra_sort_car(acc);
  } else {
    const auto iv = al_head(spills);
    return xa_air_ra_lx_refill_tag(
      al_tail(spills),
      wm,
      al_cons(al_cons(al_fx_sub(int64_t{0}, xa_air_ra_iv_weight(al_at_c<0>(iv), wm)), iv), acc)
    );
  }
}

/// Picks the first register in `cands` present in `elig` whose full occupancy list in `occ` does not meet `rs`, or -1.
// local
[[nodiscard]] int64_t xa_air_ra_lx_refill_pick(auto cands, int64_t elig, auto occ, auto rs) {
  if (al_is_null(cands)) {
    return int64_t{-1};
  } else {
    const auto r = al_head(cands);
    if ((!((elig & al_shl(int64_t{1}, r)) == int64_t{0})) &&
      al_truthy(xa_air_ra_lx_fits_all_p(al_vec_ref(occ, r), rs))) {
      return r;
    } else {
      return xa_air_ra_lx_refill_pick(al_tail(cands), elig, occ, rs);
    }
  }
}

/// Retries spilled intervals against full occupancy after eviction freed earlier holes (preferring zero-new-save regs).
// local
[[nodiscard]] AlVal xa_air_ra_lx_refill_loop(auto pairs, auto cx, auto loc_map, auto occ, int64_t used, auto rem) {
  if (al_is_null(pairs)) {
    return al_list(loc_map, rem, used, occ);
  } else {
    const auto p = al_head(pairs);
    const auto w = al_fx_sub(int64_t{0}, al_head(p));
    const auto iv = al_tail(p);
    const auto s = al_at_c<2>(iv);
    const auto code0 = al_if((s < int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_ra_lx_cand_code(iv, al_at_c<3>(cx)); });
    if (al_is_null(code0)) {
      return xa_air_ra_lx_refill_loop(al_tail(pairs), cx, loc_map, occ, used, al_cons(iv, rem));
    } else {
      const auto rs = xa_air_ra_iv_ranges(iv);
      const auto rp = al_at_c<12>(cx);
      const auto val_p = (code0 == int64_t{1});
      const auto hot = al_and(
        val_p,
        [&]() -> AlVal {
          return al_and((!al_is_null(rp)), [&]() -> AlVal { return xa_air_ra_raw_hot_p(rp, rs); });
        }
      );
      const auto code = al_if(al_truthy(hot), [&]() { return int64_t{9}; }, [&]() { return code0; });
      const auto cands = al_vec_ref(al_at_c<6>(cx), code);
      const auto pmask = al_at_c<7>(cx);
      const auto cmask = [&]() -> AlVal {
        if (al_truthy(hot)) {
          return al_at_c<1>(pmask);
        } else if (al_truthy(val_p) && al_has(al_at_c<13>(cx), xa_air_ra_iv_class(iv))) {
          return xa_air_ra_bm_andnot(al_at_c<1>(pmask), al_at_c<0>(pmask));
        } else {
          return al_vec_ref(pmask, code);
        }
      }();
      const auto elig = xa_air_ra_bm_andnot(cmask, xa_air_ra_lx_clob_mask(iv, cx));
      const auto elig1 = (elig & (al_at_c<10>(cx) | used));
      const auto fi = xa_air_ra_lx_cand_idx(al_at_c<6>(iv), al_at_c<5>(cx), elig1);
      const auto tl = al_if(al_is_null(al_at_c<7>(iv)), [&]() { return nullptr; }, [&]() { return al_get(loc_map, al_at_c<7>(iv)); });
      const auto ti = al_if(al_is_str(tl), [&]() { return xa_air_ra_lx_cand_idx(tl, al_at_c<5>(cx), elig1); }, [&]() { return int64_t{-1}; });
      const auto pi = al_if((elig1 == int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return xa_air_ra_lx_partner_w(iv, elig1, occ, rs, s, int64_t{0}, loc_map, al_at_c<5>(cx), cx); });
      const auto r0 = [&]() -> AlVal {
        if ((fi >= int64_t{0}) && al_truthy(xa_air_ra_lx_fits_all_p(al_vec_ref(occ, fi), rs))) {
          return fi;
        } else if ((ti >= int64_t{0}) && al_truthy(xa_air_ra_lx_fits_all_p(al_vec_ref(occ, ti), rs))) {
          return ti;
        } else if (pi >= int64_t{0}) {
          return pi;
        } else if (!(elig1 == int64_t{0})) {
          return xa_air_ra_lx_refill_pick(cands, elig1, occ, rs);
        } else {
          return int64_t{-1};
        }
      }();
      const auto r = al_if(((r0 < int64_t{0}) && (w >= int64_t{40}) && (!(elig == elig1))), [&]() { return xa_air_ra_lx_refill_pick(cands, elig, occ, rs); }, [&]() { return r0; });
      if (r < int64_t{0}) {
        return xa_air_ra_lx_refill_loop(al_tail(pairs), cx, loc_map, occ, used, al_cons(iv, rem));
      } else {
        return xa_air_ra_lx_refill_loop(
          al_tail(pairs),
          cx,
          al_put(loc_map, al_at_c<0>(iv), al_vec_ref(al_at_c<4>(cx), r)),
          al_vec_set(occ, r, al_cons(al_cons(al_at_c<3>(iv), al_cons(rs, iv)), al_vec_ref(occ, r))),
          (used | al_shl(int64_t{1}, r)),
          rem
        );
      }
    }
  }
}

/// Post-scan spill refill and edge-copy recoalescing: refills spills freed by eviction and recoalesces edge-copy
/// intervals into already-used partner registers (running recoalesce-only when eviction did not run and edges exist).
[[nodiscard]] AlVal xa_air_ra_lx_refill_spills(auto sorted_ivs, auto cx, auto st) {
  const auto spills = al_at_c<2>(st);
  const auto wm = al_at_c<3>(st);
  if (al_is_null(spills) || al_is_vec(wm)) {
    if (al_len(cx) > int64_t{16}) {
      return xa_air_ra_lx_recoal_only(sorted_ivs, cx, st);
    } else {
      return st;
    }
  } else {
    const auto n = al_len(al_at_c<4>(cx));
    const auto occ = xa_air_ra_lx_refill_occ(
      sorted_ivs,
      al_at_c<0>(st),
      al_at_c<5>(cx),
      xa_air_list_to_vec(xa_air_ra_lx_nils(n, nullptr))
    );
    const auto hk = xa_air_ra_lx_refill_split(
      xa_air_ra_lx_refill_tag(spills, wm, nullptr),
      int64_t{256},
      nullptr
    );
    const auto res0 = xa_air_ra_lx_refill_loop(al_head(hk), cx, al_at_c<0>(st), occ, al_at_c<4>(st), nullptr);
    const auto res = al_list(
      al_nth(int64_t{0}, res0),
      xa_air_ra_lx_refill_rest(al_tail(hk), al_nth(int64_t{1}, res0)),
      al_nth(int64_t{2}, res0),
      al_nth(int64_t{3}, res0)
    );
    const auto lm1 = xa_air_ra_lx_recoal_loop(
      sorted_ivs,
      cx,
      al_nth(int64_t{0}, res),
      al_nth(int64_t{3}, res),
      al_nth(int64_t{2}, res)
    );
    return std::vector<AlVal>{
      lm1,
      al_at_c<1>(st),
      al_nth(int64_t{1}, res),
      wm,
      al_nth(int64_t{2}, res),
      al_at_c<5>(st),
    };
  }
}

/// True when AIR-L instruction `ins` is an x86-64 RIP-relative global constant (`imm-t`, `imm-sym`, or empty `imm-str`).
// local
[[nodiscard]] AlVal xa_air_ra_remat_rip_p(auto ins) {
  return al_and(
    (!al_is_null(ins)),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_str(xa_air_inst_op(ins)), "h.const"),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto args = xa_air_inst_args(ins);
            return al_and(
              al_is_pair(args),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(al_head(args)),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      const auto tag = al_head(al_head(args));
                      return (al_eq(tag, al_sym("imm-t")) ||
                        al_eq(tag, al_sym("imm-sym")) ||
                        al_eq(tag, al_sym("imm-str")));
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

/// True when any name in `ks` maps in `defs` to a RIP-relative global constant.
// local
[[nodiscard]] AlVal xa_air_ra_remat_any_rip_p(auto ks, auto defs) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_truthy(xa_air_ra_remat_rip_p(al_get(defs, al_head(ks))))) {
    return true;
  } else {
    return xa_air_ra_remat_any_rip_p(al_tail(ks), defs);
  }
}

/// Drops all RIP-relative global constants from `split` (preserving immediates and f64 zero).
// local
[[nodiscard]] AlVal xa_air_ra_remat_drop_rips(auto ks, auto defs, auto split) {
  if (al_is_null(ks)) {
    return split;
  } else if (al_truthy(xa_air_ra_remat_rip_p(al_get(defs, al_head(ks))))) {
    return xa_air_ra_remat_drop_rips(al_tail(ks), defs, al_del(split, al_head(ks)));
  } else {
    return xa_air_ra_remat_drop_rips(al_tail(ks), defs, split);
  }
}

/// Increments use counts in `cnts` for every variable in `vns` present in `rips`.
// local
[[nodiscard]] AlVal xa_air_ra_remat_bump_uses(auto vns, auto rips, auto cnts) {
  if (al_is_null(vns)) {
    return cnts;
  } else {
    const auto vn = al_head(vns);
    return xa_air_ra_remat_bump_uses(
      al_tail(vns),
      rips,
      [&]() -> AlVal {
        if (al_has(rips, vn)) {
          const auto c = al_get(cnts, vn);
          return al_put(cnts, vn, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); }));
        } else {
          return cnts;
        }
      }()
    );
  }
}

/// Counts uses of RIP-relative candidates across instructions `i..n` of one block.
// local
[[nodiscard]] AlVal xa_air_ra_remat_cnt_insts(auto insts, int64_t i, int64_t n, auto rips, auto cnts) {
  if (i >= n) {
    return cnts;
  } else {
    return xa_air_ra_remat_cnt_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      rips,
      xa_air_ra_remat_bump_uses(
        xa_air_ra_remat_all_vars(xa_air_inst_args(al_vec_ref(insts, i)), nullptr),
        rips,
        cnts
      )
    );
  }
}

/// Counts uses of RIP-relative candidates across blocks `b..nb`.
// local
[[nodiscard]] AlVal xa_air_ra_remat_cnt_blks(auto blocks, int64_t b, int64_t nb, auto rips, auto cnts) {
  if (b >= nb) {
    return cnts;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto is = xa_air_blk_insts(blk);
    const auto c1 = xa_air_ra_remat_cnt_insts(is, int64_t{0}, al_len(is), rips, cnts);
    const auto tm = xa_air_blk_term(blk);
    return xa_air_ra_remat_cnt_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      rips,
      [&]() -> AlVal {
        if (al_is_null(tm)) {
          return c1;
        } else {
          return xa_air_ra_remat_bump_uses(
            xa_air_ra_remat_all_vars(xa_air_term_args(tm), nullptr),
            rips,
            c1
          );
        }
      }()
    );
  }
}

/// Drops RIP-relative candidates from `split` whose use count in `cnts` exceeds `max-uses`.
// local
[[nodiscard]] AlVal xa_air_ra_remat_prune_rip_uses(auto ks, auto defs, auto cnts, int64_t max_uses, auto split) {
  if (al_is_null(ks)) {
    return split;
  } else if (al_truthy(xa_air_ra_remat_rip_p(al_get(defs, al_head(ks)))) &&
    al_truthy([&]() -> AlVal {
      const auto c = al_get(cnts, al_head(ks));
      return ((!al_is_null(c)) && (c > max_uses));
    }())) {
    return xa_air_ra_remat_prune_rip_uses(
      al_tail(ks),
      defs,
      cnts,
      max_uses,
      al_del(split, al_head(ks))
    );
  } else {
    return xa_air_ra_remat_prune_rip_uses(al_tail(ks), defs, cnts, max_uses, split);
  }
}

/// Filters `split` for x86-64 pre-allocation splitting: keeps RIP-relative symbol/t constants only in loop-free
/// functions and with at most 3 uses (preventing loop-sinking and code bloat while freeing callee-saved roots across calls).
[[nodiscard]] AlVal xa_air_ra_remat_presplit_keep_blks(auto split, auto defs, auto target, auto air_fn) {
  if (!(al_equal(xa_air_ra_tgt_name(al_narrow<std::vector<AlVal>>(target)), "x86-64"))) {
    return xa_air_ra_remat_keep_val(al_map_keys(split), defs, split);
  } else {
    const auto ks = al_map_keys(split);
    if (!(al_truthy(xa_air_ra_remat_any_rip_p(ks, defs)))) {
      return split;
    } else {
      const auto blocks = xa_air_fn_blocks(air_fn);
      const auto nb = al_len(blocks);
      const auto bi0 = xa_air_fn_blkidx(air_fn);
      const auto bmap = al_if((al_is_map(bi0) && (al_len(bi0) == nb)), [&]() { return bi0; }, [&]() { return xa_air_ra_bridge_blk_map_loop(blocks, int64_t{0}, nb, {}); });
      if (al_truthy(xa_air_opt_licm_has_retreat_p(blocks, int64_t{0}, nb, bmap))) {
        return xa_air_ra_remat_drop_rips(ks, defs, split);
      } else {
        return xa_air_ra_remat_prune_rip_uses(
          ks,
          defs,
          xa_air_ra_remat_cnt_blks(blocks, int64_t{0}, nb, split, AlMap{}),
          int64_t{3},
          split
        );
      }
    }
  }
}

/// True when `op dsts args` is a spilled-only rematerializable `i64` constant `(l.add (i K) (i 0))` (any 64-bit `K` on
/// x86-64 via single-insn `mov`/`movabs`; 16-bit single-insn `movz`/`movn` range on AArch64).
[[nodiscard]] AlVal xa_air_ra_remat_i64_p(auto op, auto dsts, auto args, auto tname) {
  return al_and(
    al_equal(op, "l.add"),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(dsts),
        [&]() -> AlVal {
          return al_and(
            al_is_null(al_tail(dsts)),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_str(al_nth(int64_t{1}, al_head(dsts))), "i64"),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(args),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_pair(al_tail(args)),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_null(al_tail(al_tail(args))),
                            [&]() -> AlVal {
                              return al_and(
                                al_is_pair(al_head(args)),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_eq(al_head(al_head(args)), al_sym("imm-i")),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_is_pair(al_tail(al_head(args))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_is_pair(al_nth(int64_t{1}, args)),
                                            [&]() -> AlVal {
                                              return al_and(
                                                al_eq(al_head(al_nth(int64_t{1}, args)), al_sym("imm-i")),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    al_is_pair(al_tail(al_nth(int64_t{1}, args))),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, args)), int64_t{0}),
                                                        [&]() -> AlVal {
                                                          return [&]() -> AlVal {
                                                            const auto k = al_nth(int64_t{1}, al_head(args));
                                                            return (al_is_int(k) &&
                                                              (!al_is_f64(k)) &&
                                                              (al_equal(tname, "x86-64") || ((k >= int64_t{-65536}) && (k < int64_t{65536}))));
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

/// True when `ins` is a wide 64-bit `i64` constant (needs 10-byte `movabs` on x86-64).
// local
[[nodiscard]] AlVal xa_air_ra_remat_wide_i64_p(auto ins) {
  return al_and(
    (!al_is_null(ins)),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_str(xa_air_inst_op(ins)), "l.add"),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto args = xa_air_inst_args(ins);
            return al_and(
              al_is_pair(args),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(al_head(args)),
                  [&]() -> AlVal {
                    return al_and(
                      al_eq(al_head(al_head(args)), al_sym("imm-i")),
                      [&]() -> AlVal {
                        return [&]() -> AlVal {
                          const auto k = al_nth(int64_t{1}, al_head(args));
                          return ((k < int64_t{-2147483648}) || (k >= int64_t{2147483648LL}));
                        }();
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

/// Drops wide 64-bit `i64` constants with more than `max-uses` uses from `split` to avoid code bloat.
// local
[[nodiscard]] AlVal xa_air_ra_remat_prune_wide_i64(auto ks, auto defs, auto cnts, int64_t max_uses, auto split) {
  if (al_is_null(ks)) {
    return split;
  } else if (al_truthy(xa_air_ra_remat_wide_i64_p(al_get(defs, al_head(ks)))) &&
    al_truthy([&]() -> AlVal {
      const auto c = al_get(cnts, al_head(ks));
      return ((!al_is_null(c)) && (c > max_uses));
    }())) {
    return xa_air_ra_remat_prune_wide_i64(
      al_tail(ks),
      defs,
      cnts,
      max_uses,
      al_del(split, al_head(ks))
    );
  } else {
    return xa_air_ra_remat_prune_wide_i64(al_tail(ks), defs, cnts, max_uses, split);
  }
}

/// True when any key of `ks` maps in `defs` to a wide 64-bit `i64` constant.
// local
[[nodiscard]] AlVal xa_air_ra_remat_any_wide_i64_p(auto ks, auto defs) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_truthy(xa_air_ra_remat_wide_i64_p(al_get(defs, al_head(ks))))) {
    return true;
  } else {
    return xa_air_ra_remat_any_wide_i64_p(al_tail(ks), defs);
  }
}

/// Prunes high-fanout wide 64-bit `i64` constants (> 8 uses) from spill-driven rematerialization set `split`.
[[nodiscard]] AlVal xa_air_ra_remat_filter_i64(auto blocks, int64_t nb, auto defs, auto split) {
  const auto ks = al_map_keys(split);
  if (!(al_truthy(xa_air_ra_remat_any_wide_i64_p(ks, defs)))) {
    return split;
  } else {
    return xa_air_ra_remat_prune_wide_i64(
      ks,
      defs,
      xa_air_ra_remat_cnt_blks(blocks, int64_t{0}, nb, split, AlMap{}),
      int64_t{8},
      split
    );
  }
}

/// Builds a map `vid -> t` for intervals in `ivs` that cross a call or safepoint.
// local
[[nodiscard]] AlVal xa_air_ra_rvb_cross_map(auto ivs, auto m) {
  if (al_is_null(ivs)) {
    return m;
  } else {
    const auto iv = al_head(ivs);
    return xa_air_ra_rvb_cross_map(
      al_tail(ivs),
      al_if(al_truthy(xa_air_ra_iv_crosses_any_p(iv)), [&]() { return al_put(m, al_at_c<0>(iv), true); }, [&]() { return m; })
    );
  }
}

/// Collects x86-64 GPR-resident `val` regs (`rm`), `i64` GPR/crossing-`'spill` locs (`vloc`), and whether any `i64` spilled.
// local
[[nodiscard]] AlVal xa_air_ra_rvb_locs(auto vregs, int64_t i, int64_t n, auto loc_map, auto cm, auto rm, auto vloc, auto i64sp) {
  if (i >= n) {
    return al_list(rm, vloc, i64sp);
  } else {
    const auto vr = al_vec_ref(vregs, i);
    const auto vid = al_at_c<0>(vr);
    const auto rep = al_at_c<2>(vr);
    const auto nm = al_at_c<1>(vr);
    const auto loc = al_get(loc_map, vid);
    const auto sp = al_and(al_equal(rep, "i64"), [&]() -> AlVal { return xa_air_ra_any_slot_p(loc); });
    return xa_air_ra_rvb_locs(
      vregs,
      al_fx_add(i, int64_t{1}),
      n,
      loc_map,
      cm,
      al_if((al_equal(rep, "val") && al_is_str(loc)), [&]() { return al_put(rm, nm, loc); }, [&]() { return rm; }),
      [&]() -> AlVal {
        if (al_equal(rep, "i64") && al_is_str(loc)) {
          return al_put(vloc, nm, loc);
        } else if (al_truthy(sp) && al_has(cm, vid)) {
          return al_put(vloc, nm, al_sym("spill"));
        } else {
          return vloc;
        }
      }(),
      al_or(i64sp, [&]() -> AlVal { return sp; })
    );
  }
}

/// Scans block `b`'s instructions for `(l.val.bits fix_var)` copies (root-split GPR or spilled `i64`), nil on arena ops.
// local
[[nodiscard]] AlVal xa_air_ra_rvb_scan_insts(auto insts, int64_t i, int64_t n, int64_t b, auto valtbl, auto rm, auto vloc, auto defs, auto bad, auto vbd, auto dup) {
  if (i >= n) {
    return al_cons(vbd, dup);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    if (al_equal(op, "h.arena.enter") || al_equal(op, "h.arena.exit")) {
      return nullptr;
    } else {
      const auto ds = xa_air_inst_dsts(ins);
      const auto as = xa_air_inst_args(ins);
      const auto hit = al_and(
        al_equal(op, "l.val.bits"),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(ds),
            [&]() -> AlVal {
              return al_and(
                al_is_null(al_tail(ds)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_str(al_nth(int64_t{1}, al_head(ds))), "i64"),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_pair(as),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_null(al_tail(as)),
                            [&]() -> AlVal {
                              return al_and(
                                al_is_pair(al_head(as)),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_eq(al_head(al_head(as)), al_sym("var")),
                                    [&]() -> AlVal {
                                      return [&]() -> AlVal {
                                        const auto y = al_nth(int64_t{0}, al_head(ds));
                                        const auto x = al_nth(int64_t{1}, al_head(as));
                                        const auto ly = al_get(vloc, y);
                                        const auto rx = al_get(rm, x);
                                        const auto rt = (al_equal(rx, "rbx") || al_equal(rx, "r14") || al_equal(rx, "r15"));
                                        const auto ent = al_if(al_is_null(rx), [&]() { return nullptr; }, [&]() { return xa_air_v_val_entry(x, valtbl); });
                                        return al_and(
                                          (!al_is_null(rx)),
                                          [&]() -> AlVal {
                                            return al_and(
                                              (!al_is_null(ly)),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  al_or(
                                                    al_eq(ly, al_sym("spill")),
                                                    [&]() -> AlVal {
                                                      return al_and(rt, [&]() -> AlVal { return (!(al_equal(ly, rx))); });
                                                    }
                                                  ),
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      (!(al_has(defs, x))),
                                                      [&]() -> AlVal {
                                                        return al_and(
                                                          (!(al_has(defs, y))),
                                                          [&]() -> AlVal {
                                                            return al_and(
                                                              (!(al_has(bad, y))),
                                                              [&]() -> AlVal {
                                                                return al_and(
                                                                  (!al_is_null(ent)),
                                                                  [&]() -> AlVal {
                                                                    return xa_air_v_has_fact_p(al_nth(int64_t{2}, ent), "fix");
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
      );
      if (!al_truthy(hit)) {
        return xa_air_ra_rvb_scan_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          valtbl,
          rm,
          vloc,
          defs,
          bad,
          vbd,
          dup
        );
      } else {
        const auto y = al_nth(int64_t{0}, al_head(ds));
        return xa_air_ra_rvb_scan_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          valtbl,
          rm,
          vloc,
          defs,
          bad,
          [&]() -> AlVal {
            if (al_has(dup, y)) {
              return vbd;
            } else if (al_has(vbd, y)) {
              return al_del(vbd, y);
            } else {
              return al_put(vbd, y, al_cons(b, ins));
            }
          }(),
          al_if(al_has(vbd, y), [&]() { return al_put(dup, y, true); }, [&]() { return dup; })
        );
      }
    }
  }
}

/// Scans blocks `b..nb` for GPR-resident `(l.val.bits fix_var)` copies, returning nil if any block uses arenas.
// local
[[nodiscard]] AlVal xa_air_ra_rvb_scan_blks(auto blocks, int64_t b, int64_t nb, auto valtbl, auto rm, auto vloc, auto defs, auto bad, auto vbd, auto dup) {
  if (b >= nb) {
    return vbd;
  } else {
    const auto is = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto r = xa_air_ra_rvb_scan_insts(
      is,
      int64_t{0},
      al_len(is),
      b,
      valtbl,
      rm,
      vloc,
      defs,
      bad,
      vbd,
      dup
    );
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xa_air_ra_rvb_scan_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        valtbl,
        rm,
        vloc,
        defs,
        bad,
        al_head(r),
        al_tail(r)
      );
    }
  }
}

/// Updates `(count . cross-blk-p)` in `uc` for uses in `vns` inside block `b`.
// local
[[nodiscard]] AlVal xa_air_ra_rvb_bump(auto vns, int64_t b, auto vbd, auto uc) {
  if (al_is_null(vns)) {
    return uc;
  } else {
    const auto vn = al_head(vns);
    return xa_air_ra_rvb_bump(
      al_tail(vns),
      b,
      vbd,
      [&]() -> AlVal {
        if (!(al_has(vbd, vn))) {
          return uc;
        } else {
          const auto cur = al_get(uc, vn);
          const auto xb = (!(b == al_head(al_get(vbd, vn))));
          return al_put(uc, vn, al_if(al_is_null(cur), [&]() { return al_cons(int64_t{1}, xb); }, [&]() { return al_cons(al_fx_add(al_head(cur), int64_t{1}), al_or(al_tail(cur), [&]() -> AlVal { return xb; })); }));
        }
      }()
    );
  }
}

/// Counts uses and cross-block flag for `vbd` across `insts[i..n)` of block `b`.
// local
[[nodiscard]] AlVal xa_air_ra_rvb_cnt_insts(auto insts, int64_t i, int64_t n, int64_t b, auto vbd, auto uc) {
  if (i >= n) {
    return uc;
  } else {
    return xa_air_ra_rvb_cnt_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      vbd,
      xa_air_ra_rvb_bump(
        xa_air_ra_remat_all_vars(xa_air_inst_args(al_vec_ref(insts, i)), nullptr),
        b,
        vbd,
        uc
      )
    );
  }
}

/// Counts uses and cross-block flag for `vbd` across blocks `b..nb`.
// local
[[nodiscard]] AlVal xa_air_ra_rvb_cnt_blks(auto blocks, int64_t b, int64_t nb, auto vbd, auto uc) {
  if (b >= nb) {
    return uc;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto is = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto u1 = xa_air_ra_rvb_cnt_insts(is, int64_t{0}, al_len(is), b, vbd, uc);
    return xa_air_ra_rvb_cnt_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      vbd,
      al_if(al_is_null(tm), [&]() { return u1; }, [&]() { return xa_air_ra_rvb_bump(xa_air_ra_remat_all_vars(xa_air_term_args(tm), nullptr), b, vbd, u1); })
    );
  }
}

/// Returns the list of cross-block `l.val.bits` candidate names from `ks` with 1..6 uses.
// local
[[nodiscard]] AlVal xa_air_ra_rvb_pick(auto ks, auto vbd, auto uc, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto c = al_get(uc, k);
    return xa_air_ra_rvb_pick(
      al_tail(ks),
      vbd,
      uc,
      al_if(((!al_is_null(c)) && al_truthy(al_tail(c)) && (al_head(c) <= int64_t{6})), [&]() { return al_cons(k, acc); }, [&]() { return acc; })
    );
  }
}

/// Installs picked `l.val.bits` candidates into `(defs . split)`.
// local
[[nodiscard]] AlVal xa_air_ra_rvb_install(auto ks, auto vbd, auto defs, auto split) {
  if (al_is_null(ks)) {
    return al_cons(defs, split);
  } else {
    const auto k = al_head(ks);
    return xa_air_ra_rvb_install(
      al_tail(ks),
      vbd,
      al_put(defs, k, al_tail(al_get(vbd, k))),
      al_put(split, k, true)
    );
  }
}

/// On x86-64 `i64`-spilling arena-free loops, rematerializes cross-block `(l.val.bits fix_var)` copies that either
/// hold a duplicate scratch GPR beside a root-GPR `val` or spill across a call/safepoint while their `val` is in a GPR.
[[nodiscard]] AlVal xa_air_ra_remat_vb_x64(auto blocks, int64_t nb, auto valtbl, auto vregs, auto ra_res, auto defs, auto bad, auto split0) {
  const auto ivinfo = xa_air_ra_res_ivinfo(ra_res);
  const auto cm = al_if(al_is_null(ivinfo), [&]() { return AlMap{}; }, [&]() { return xa_air_ra_rvb_cross_map(xa_air_ra_ivinfo_ivs(ivinfo), AlMap{}); });
  const auto ls = xa_air_ra_rvb_locs(
    vregs,
    int64_t{0},
    al_len(vregs),
    xa_air_ra_res_loc_map(ra_res),
    cm,
    AlMap{},
    AlMap{},
    nullptr
  );
  const auto rm = al_nth(int64_t{0}, ls);
  const auto vloc = al_nth(int64_t{1}, ls);
  const auto i64sp = al_nth(int64_t{2}, ls);
  if ((!al_truthy(i64sp)) || (al_len(rm) == int64_t{0})) {
    return al_cons(defs, split0);
  } else {
    const auto vbd = xa_air_ra_rvb_scan_blks(
      blocks,
      int64_t{0},
      nb,
      valtbl,
      rm,
      vloc,
      defs,
      bad,
      AlMap{},
      AlMap{}
    );
    if (al_is_null(vbd) || (al_len(vbd) == int64_t{0})) {
      return al_cons(defs, split0);
    } else {
      const auto uc = xa_air_ra_rvb_cnt_blks(blocks, int64_t{0}, nb, vbd, AlMap{});
      const auto picked = xa_air_ra_rvb_pick(al_map_keys(vbd), vbd, uc, nullptr);
      if (al_is_null(picked)) {
        return al_cons(defs, split0);
      } else {
        return xa_air_ra_rvb_install(picked, vbd, defs, split0);
      }
    }
  }
}

/// End position of the last non-cold block in `ord`, or -1 when `blk-spans` is nil or every block is cold.
[[nodiscard]] int64_t xa_air_ra_hot_end(auto ord, auto blks, auto blk_spans, int64_t hi) {
  if (al_is_null(ord) || al_is_null(blk_spans)) {
    return hi;
  } else if (al_truthy(al_at_c<2>(al_vec_ref(blks, al_head(ord))))) {
    return xa_air_ra_hot_end(al_tail(ord), blks, blk_spans, hi);
  } else {
    const auto sp = al_get(blk_spans, al_head(ord));
    return xa_air_ra_hot_end(
      al_tail(ord),
      blks,
      blk_spans,
      al_if(al_is_null(sp), [&]() { return hi; }, [&]() { return xa_air_ra_max2(hi, al_tail(sp)); })
    );
  }
}

/// Core lookahead walk for `xa-air-ra-lx-chain-partner`, restricting non-crossing multi-hop edge-copy chains to caller-saved.
// local
[[nodiscard]] AlVal xa_air_ra_lx_chain_partner_core(auto iv, auto vid, auto eligible, auto active, auto rs, auto s, auto loc_map, auto idx_m, auto cx) {
  const auto ch = al_at_c<16>(cx);
  const auto eo = al_at_c<17>(cx);
  const auto q_ch = al_get(ch, vid);
  const auto r0 = [&]() -> AlVal {
    if (al_is_null(q_ch)) {
      return int64_t{-1};
    } else {
      return xa_air_ra_chain_walk(
        q_ch,
        nullptr,
        al_list(vid),
        int64_t{12},
        ch,
        eo,
        al_at_c<14>(cx),
        eligible,
        active,
        rs,
        s,
        loc_map,
        idx_m
      );
    }
  }();
  if (r0 >= int64_t{0}) {
    return r0;
  } else {
    const auto q_eo = al_get(eo, vid);
    const auto e_elig = al_if(al_truthy(xa_air_ra_iv_crosses_any_p(iv)), [&]() { return eligible; }, [&]() { return (eligible & al_at_c<10>(cx)); });
    if ((e_elig == int64_t{0}) || al_is_null(q_eo)) {
      return int64_t{-1};
    } else {
      return xa_air_ra_chain_walk(
        q_eo,
        nullptr,
        al_list(vid),
        int64_t{12},
        ch,
        eo,
        al_at_c<14>(cx),
        e_elig,
        active,
        rs,
        s,
        loc_map,
        idx_m
      );
    }
  }
}

/// Stably partitions one contiguous same-start run (`s >= 0`) so intervals with outgoing edge-copy partners come first.
// local
[[nodiscard]] AlVal xa_air_ra_prio_run(auto xs, int64_t s, auto hi, auto lo) {
  if (al_is_pair(xs) && (al_at_c<2>(al_head(xs)) == s)) {
    const auto iv = al_head(xs);
    if (!al_is_null(xa_air_ra_iv_eout(iv))) {
      return xa_air_ra_prio_run(al_tail(xs), s, al_cons(iv, hi), lo);
    } else {
      return xa_air_ra_prio_run(al_tail(xs), s, hi, al_cons(iv, lo));
    }
  } else {
    return al_cons(xa_rev_prepend(hi, al_reverse(lo)), xs);
  }
}

/// Reorders ties at equal start positions (`s >= 0`) so partnered block params allocate before un-partnered siblings.
[[nodiscard]] AlVal xa_air_ra_prio_same_start(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_tail(xs)) ||
    (al_at_c<2>(al_head(xs)) < int64_t{0}) ||
    (!(al_at_c<2>(al_head(xs)) == al_at_c<2>(al_head(al_tail(xs)))))) {
    return xa_air_ra_prio_same_start(al_tail(xs), al_cons(al_head(xs), acc));
  } else {
    const auto pr = xa_air_ra_prio_run(xs, al_at_c<2>(al_head(xs)), nullptr, nullptr);
    return xa_air_ra_prio_same_start(al_tail(pr), xa_rev_prepend(al_head(pr), acc));
  }
}

/// Total active positions in ascending closed ranges `rs` at or after `from-s`.
[[nodiscard]] int64_t xa_air_ra_ranges_len_from(auto rs, int64_t from_s, int64_t acc) {
  if (al_is_null(rs)) {
    return acc;
  } else {
    const auto r = al_head(rs);
    const auto hi = al_tail(r);
    if (hi < from_s) {
      return xa_air_ra_ranges_len_from(al_tail(rs), from_s, acc);
    } else {
      const auto lo = al_if((al_head(r) < from_s), [&]() { return from_s; }, [&]() { return al_head(r); });
      return xa_air_ra_ranges_len_from(
        al_tail(rs),
        from_s,
        al_fx_add(acc, al_fx_add(al_fx_sub(hi, lo), int64_t{1}))
      );
    }
  }
}

/// Smoothed spill density `w * 1024 / (16 + max(0, rlen))` over active register-time `rlen`.
[[nodiscard]] int64_t xa_air_ra_density_len(int64_t w, int64_t rlen) {
  if (w <= int64_t{0}) {
    return int64_t{0};
  } else {
    return al_fx_div(al_fx_mul(w, int64_t{1024}), al_if((rlen > int64_t{0}), [&]() { return al_fx_add(int64_t{16}, rlen); }, [&]() { return int64_t{16}; }));
  }
}

/// Eviction density of lone conflict `ent` over remaining hot active time from `s` (clamped at `hot-end`), or -1 when
/// too valuable: cold non-loop raw-int non-ptr victims (`w < 100`) yield to loop-live intervals (`iv-w >= 100`) by
/// density `ow`; cheaper victims evict on lower density; heavier ones need >= 32x range & < 0.25x density.
[[nodiscard]] int64_t xa_air_ra_evict_one_w(auto ent, int64_t s, int64_t hot_end, int64_t iv_len, int64_t iv_d, int64_t iv_w, auto weight_m) {
  const auto other = al_tail(al_tail(ent));
  const auto w = xa_air_ra_iv_weight(al_at_c<0>(other), weight_m);
  const auto olen = xa_air_ra_ranges_len_hot(al_head(al_tail(ent)), s, hot_end);
  const auto ow = xa_air_ra_density_len(w, olen);
  if ((w < int64_t{100}) &&
    (iv_w >= int64_t{100}) &&
    al_eq(xa_air_ra_rep_kind(al_at_c<1>(other)), al_sym("raw-int")) &&
    (!(al_equal(al_at_c<1>(other), "ptr"))) &&
    (!((al_len(other) > int64_t{4}) && al_truthy(al_at_c<4>(other))))) {
    return ow;
  } else if ((w < iv_w) && ((ow < iv_d) || ((olen >= iv_len) && (ow <= iv_d)))) {
    return ow;
  } else if ((w <= al_fx_mul(iv_w, int64_t{2})) &&
    (olen >= al_fx_mul(iv_len, int64_t{32})) &&
    (al_fx_mul(ow, int64_t{4}) < iv_d)) {
    return ow;
  } else {
    return int64_t{-1};
  }
}

/// Direct unit checks for fused-b1 zeroing, pwf_ ordering, x86-64 l.add const decay, and 32x/0.25x eviction bounds.
[[nodiscard]] AlVal xa_air_ra_weight_evict_selftest() {
  const auto m0 = std::vector<AlVal>{
    std::vector<AlVal>{
      "l.add",
      nullptr,
      al_list(std::vector<AlVal>{al_sym("def"), int64_t{0}, al_sym("any")}),
      nullptr,
      int64_t{0},
    },
    std::vector<AlVal>{
      "l.ult",
      al_list(std::vector<AlVal>{al_sym("use"), int64_t{0}, al_sym("any")}),
      al_list(std::vector<AlVal>{al_sym("def"), int64_t{1}, al_sym("any")}),
      nullptr,
      int64_t{0},
    },
    std::vector<AlVal>{
      "br",
      al_list(std::vector<AlVal>{al_sym("use"), int64_t{1}, al_sym("any")}),
      nullptr,
      nullptr,
      int64_t{0},
    },
  };
  const auto m1 = std::vector<AlVal>{
    std::vector<AlVal>{
      "l.add",
      al_list(
        std::vector<AlVal>{al_sym("use"), int64_t{0}, al_sym("any")},
        std::vector<AlVal>{al_sym("use"), int64_t{2}, al_sym("any")}
      ),
      al_list(std::vector<AlVal>{al_sym("def"), int64_t{3}, al_sym("any")}),
      nullptr,
      int64_t{0},
    },
  };
  const auto m2 = std::vector<AlVal>{
    std::vector<AlVal>{
      "l.add",
      al_list(
        std::vector<AlVal>{al_sym("use"), int64_t{2}, al_sym("any")},
        std::vector<AlVal>{al_sym("use"), int64_t{2}, al_sym("any")},
        std::vector<AlVal>{al_sym("use"), int64_t{2}, al_sym("any")},
        std::vector<AlVal>{al_sym("use"), int64_t{2}, al_sym("any")}
      ),
      nullptr,
      nullptr,
      int64_t{0},
    },
    std::vector<AlVal>{
      "l.eq",
      al_list(std::vector<AlVal>{al_sym("use"), int64_t{0}, al_sym("any")}),
      al_list(std::vector<AlVal>{al_sym("def"), int64_t{2}, al_sym("any")}),
      nullptr,
      int64_t{0},
    },
    std::vector<AlVal>{
      "br",
      al_list(std::vector<AlVal>{al_sym("use"), int64_t{2}, al_sym("any")}),
      nullptr,
      nullptr,
      int64_t{0},
    },
  };
  const auto blks = std::vector<AlVal>{
    std::vector<AlVal>{
      int64_t{0},
      "e",
      nullptr,
      nullptr,
      m0,
      al_list(int64_t{1}),
      nullptr,
      nullptr,
    },
    std::vector<AlVal>{
      int64_t{1},
      "l",
      nullptr,
      nullptr,
      m1,
      al_list(int64_t{1}, int64_t{2}),
      nullptr,
      nullptr,
    },
    std::vector<AlVal>{int64_t{2}, "x", nullptr, nullptr, m2, nullptr, nullptr, nullptr},
  };
  const auto vrs = std::vector<AlVal>{
    std::vector<AlVal>{int64_t{0}, "c0", "i64"},
    std::vector<AlVal>{int64_t{1}, "b0", "b1"},
    std::vector<AlVal>{int64_t{2}, "pwf_0", "b1"},
    std::vector<AlVal>{int64_t{3}, "t", "i64"},
  };
  const auto wx = xa_air_ra_compute_weights_tgt(
    al_list(int64_t{0}, int64_t{1}, int64_t{2}),
    blks,
    vrs,
    std::vector<AlVal>{al_sym("ra-target"), "x86-64"}
  );
  const auto wa = xa_air_ra_compute_weights(al_list(int64_t{0}, int64_t{1}, int64_t{2}), blks, vrs);
  const auto wm300 = al_put(AlMap{}, int64_t{0}, int64_t{300});
  const auto wm500 = al_put(AlMap{}, int64_t{0}, int64_t{500});
  const auto e200 = al_cons(int64_t{209}, al_cons(al_list(al_cons(int64_t{10}, int64_t{209})), std::vector<AlVal>{int64_t{0}, "i64", int64_t{10}, int64_t{209}}));
  const auto e400 = al_cons(int64_t{409}, al_cons(al_list(al_cons(int64_t{10}, int64_t{409})), std::vector<AlVal>{int64_t{0}, "i64", int64_t{10}, int64_t{409}}));
  return al_list(
    (al_at_c<0>(wx) == int64_t{8}),
    (al_at_c<0>(wa) == int64_t{130}),
    (al_at_c<1>(wx) == int64_t{0}),
    (al_at_c<1>(wa) == int64_t{0}),
    (al_at_c<2>(wx) == int64_t{20}),
    (xa_air_ra_evict_one_w(
      e200,
      int64_t{10},
      int64_t{500},
      int64_t{10},
      int64_t{7876},
      int64_t{200},
      wm300
    ) == int64_t{-1}),
    (xa_air_ra_evict_one_w(
      e400,
      int64_t{10},
      int64_t{500},
      int64_t{10},
      int64_t{7876},
      int64_t{200},
      wm300
    ) == int64_t{738}),
    (xa_air_ra_evict_one_w(
      e400,
      int64_t{10},
      int64_t{500},
      int64_t{10},
      int64_t{7876},
      int64_t{200},
      wm500
    ) == int64_t{-1}),
    (xa_air_ra_evict_one_w(
      e400,
      int64_t{10},
      int64_t{500},
      int64_t{10},
      int64_t{2000},
      int64_t{200},
      wm300
    ) == int64_t{-1})
  );
}

