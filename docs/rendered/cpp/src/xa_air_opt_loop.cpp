// [Alien pure view (cpp) | 270 fns, 0 structs | 0 effectful]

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
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

[[nodiscard]] AlVal xa_air_opt_loop_ncost(auto insts, int64_t i, int64_t n, int64_t acc);
[[nodiscard]] AlVal xa_air_opt_loop_refs_in_p(auto refs, auto body, auto blkidx);
[[nodiscard]] AlVal xa_air_opt_loop_rec_n(auto h, auto fx, int64_t lim);
[[nodiscard]] AlVal xa_air_opt_loop_mat_var(auto vn, auto lp, auto fx, auto am, auto ms, auto d);
[[nodiscard]] AlVal xa_air_opt_loop_imm_dom_p(auto an, auto lp, auto fx, int64_t b, int64_t n);
[[nodiscard]] AlVal xa_air_opt_loop_tag_test_p(auto c, auto an, auto fx);
[[nodiscard]] AlVal xa_air_opt_loop_mat_ins(auto ins, auto lp, auto fx, auto am, auto ms, auto d);
[[nodiscard]] AlVal xa_air_opt_loop_mat_args(auto args, auto lp, auto fx, auto am, auto ms, auto d, auto acc);
[[nodiscard]] AlVal xa_air_opt_loop_inv_p(auto a, auto lp, auto fx);
[[nodiscard]] AlVal xa_air_opt_loop_identity_am(auto lp, auto fx);
[[nodiscard]] AlVal xa_air_opt_loop_am_from(auto params, auto ops, auto m);
[[nodiscard]] AlVal xa_air_opt_loop_slow_edge(auto q, auto r, auto blocks);
[[nodiscard]] AlVal xa_air_opt_loop_ovf_step(auto u, auto lp, auto p, auto fx);
[[nodiscard]] AlVal xa_air_opt_loop_iv_x(auto lp, auto fx, int64_t gm);
[[nodiscard]] AlVal xa_air_opt_loop_clone_list(auto blks, auto bmap, auto vmap, auto acc);
[[nodiscard]] AlVal xa_air_opt_loop_blk_list(auto blocks, int64_t i, int64_t n, auto rm, auto extra, auto acc);
[[nodiscard]] AlVal xa_air_opt_loop_fold(auto op, auto cs, auto ms, auto fx);
[[nodiscard]] AlVal xa_air_opt_loop_fold_defs(auto insts, auto m);
[[nodiscard]] AlVal xa_air_opt_loop_fold_ds(auto ds, auto m);
[[nodiscard]] AlVal xa_air_opt_loop_fold_pend(auto cs, auto defs, auto m);
[[nodiscard]] AlVal xa_air_opt_loop_fold_outs(auto op, auto cs, auto defs, auto seen, auto s, auto fx);
[[nodiscard]] AlVal xa_air_opt_loop_fold_one(auto op, auto c, auto acc, auto ms, auto fx);
[[nodiscard]] AlVal xa_air_opt_loop_fold_walk(auto op, auto insts, auto pend, auto acc, auto ms, auto fx);
[[nodiscard]] AlVal xa_air_opt_loop_fold_dsts(auto op, auto ds, auto pend, auto acc, auto ms, auto fx);
[[nodiscard]] AlVal xa_air_opt_opt_rebuild_or_noop(auto fn, auto fx, auto rm);
[[nodiscard]] AlVal xa_air_opt_loop_lin_small_p(auto ts);
[[nodiscard]] AlVal xa_air_opt_loop_lin1(auto a, auto b, auto lp, auto iv, auto fx, int64_t d);
[[nodiscard]] AlVal xa_air_opt_loop_op2(auto ck, auto op, auto a, auto b, auto st, auto fx);
[[nodiscard]] AlVal xa_air_opt_loop_bce_cond_ex(auto cks, auto fcks, auto wf, auto lp, auto iv, auto fx, auto dk, auto trap_ok);
[[nodiscard]] AlVal xa_air_opt_loop_dset_insts(auto insts, int64_t i, int64_t n, auto m);
[[nodiscard]] AlVal xa_air_opt_loop_dset(auto ds, auto m);
[[nodiscard]] AlVal xa_air_opt_loop_uses_params(auto ps, auto defs, auto acc);
[[nodiscard]] AlVal xa_air_opt_loop_put_all(auto ks, auto m);
[[nodiscard]] AlVal xa_air_opt_loop_lcssa_multi(auto lp, auto fx, auto rg, auto defs, auto taken);
[[nodiscard]] AlVal xa_air_opt_loop_shut_p(auto bids, int64_t g, auto set, auto blocks, auto blkidx, auto defs);
[[nodiscard]] AlVal xa_air_opt_loop_shut_refs_p(auto refs, auto set, auto blocks, auto blkidx, auto defs);
[[nodiscard]] AlVal xa_air_opt_loop_name_vars(auto ns, auto acc);
[[nodiscard]] AlVal xa_air_opt_loop_all_in_p(auto ns, auto g, auto lp, auto fx);
[[nodiscard]] AlVal xa_air_opt_loop_bce_n(auto fn, auto fx, auto lp, auto iv, int64_t mn);
[[nodiscard]] AlVal xa_air_opt_loop_region(auto lp, auto fx);
[[nodiscard]] AlVal xa_air_opt_loop_domtree(auto rpo, auto h, auto fx, auto set, auto rev, int64_t ni);
[[nodiscard]] AlVal xa_air_opt_loop_sinks(auto bids, auto lp, auto fx, auto set, auto rev);
[[nodiscard]] AlVal xa_air_opt_loop_sinks_refs(auto refs, auto lp, auto fx, auto set, auto rev);
[[nodiscard]] AlVal xa_air_opt_loop_all_in_set_p(auto ids, auto set);
[[nodiscard]] AlVal xa_air_opt_loop_iv_sar_cinsts(std::vector<AlVal> insts, int64_t i, int64_t n, auto ivp, auto ivx, int64_t c, auto bits_m, auto add_m);
[[nodiscard]] AlVal xa_air_opt_loop_bce_apply(auto fn, auto fx, auto lp, auto iv, auto cks, auto fcks, auto rm, auto dk, auto cr, auto rids, auto wf);
[[nodiscard]] AlVal xa_air_opt_loop_in_args(int64_t j, auto preds, auto blocks, auto bname, auto acc);
[[nodiscard]] AlVal xa_air_opt_loop_stable_len_hp(auto op, auto args, auto lp, auto fx, auto am);
[[nodiscard]] AlVal xa_air_opt_loop_len_hp(auto ps, auto v, auto lp, auto fx, auto am);
[[nodiscard]] AlVal xa_air_opt_loop_ref_ids(auto refs, auto blkidx, auto wl);
[[nodiscard]] AlVal xa_air_opt_loop_ident_all(auto as, auto lp, auto fx, auto rs, int64_t n, auto hp);
[[nodiscard]] AlVal xa_air_opt_loop_wf_plan(auto fx, auto lp, auto iv, auto cks, auto fcks);
[[nodiscard]] AlVal xa_air_opt_loop_wf_conds(auto wf, auto am, auto ms, auto terms, auto fx);
[[nodiscard]] AlVal xa_air_opt_loop_wr_conds(auto hps, auto am, auto ms, auto terms, auto fx);
[[nodiscard]] AlVal xa_air_opt_loop_wf_force(auto sites, auto cblks, auto blocks, auto bmap, auto hdrop);
[[nodiscard]] AlVal xa_air_opt_loop_mark_fh(auto cblks, auto fh);
[[nodiscard]] AlVal xa_air_opt_loop_sr_mul(auto x, auto k, auto lp, auto iv, auto fx);
[[nodiscard]] AlVal xa_air_opt_loop_fix_param_p(auto pn, auto lp, auto fx);
[[nodiscard]] AlVal xa_air_opt_loop_lsr_apply(auto fn, auto fx, auto lp, auto cands, auto dk, auto ir);
[[nodiscard]] AlVal xa_air_opt_loop_q0s(auto inits, auto acc);
[[nodiscard]] AlVal xa_air_opt_loop_cand_set(auto cands, auto m);
[[nodiscard]] AlVal xa_air_opt_loop_drop_blks(auto bids, auto blocks, auto dead, auto rm);
[[nodiscard]] AlVal xa_air_opt_loop_move_tick(auto blks, auto hn, auto tn);
[[nodiscard]] AlVal xa_air_opt_loop_unroll_head(auto hb, auto tref, auto lp, auto iv, auto vmap, auto lm, auto cu);
[[nodiscard]] AlVal xa_air_opt_loop_unroll_apply(auto fn, auto fx, auto lp, auto iv, auto f, auto dk, auto lm, auto ok);
[[nodiscard]] AlVal xa_air_opt_loop_arity_p(auto r, auto fx);
[[nodiscard]] AlVal xa_air_opt_loop_arg_types_p(auto args, auto ps, auto fx);
[[nodiscard]] AlVal xa_air_opt_loop_dom_use_p(auto e, auto b, int64_t i, auto fx);
[[nodiscard]] AlVal xa_air_opt_loop_fwd_rm(auto ps, auto blocks, auto bm, auto rm);
[[nodiscard]] AlVal xa_air_opt_loop_by_size(auto ls, auto fx, int64_t h, auto acc);
[[nodiscard]] AlVal xa_air_opt_loop_ins_desc(auto x, auto ps, auto acc);
[[nodiscard]] AlVal xa_air_opt_loop_took(auto kind, auto r, auto hdrs, auto fn, auto fx, auto done, auto key);
[[nodiscard]] AlVal xa_air_opt_loop_phase_c(auto kind, auto fn, auto done, int64_t cnt, int64_t left, auto cache);
[[nodiscard]] AlVal xa_air_opt_loop_fns(auto fns, auto acc);
[[nodiscard]] AlVal xa_air_opt_lv_mmt_val_pair_p(auto u, auto v, auto lp, auto fx);

/// True when the function carries the `loop-opt` attribute that enables this pass.
[[nodiscard]] AlVal xa_air_opt_loop_enabled_p(auto fn) {
  return xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt");
}

/// True when an operand is a block reference.
[[nodiscard]] AlVal xa_air_opt_loop_ref_p(auto a) {
  return (al_is_pair(a) && al_eq(al_head(a), al_sym("blk-ref")));
}

/// Integer value of an `imm-i` operand that is a 61-bit fixnum, or nil (a wider BigInt immediate, such as a 64-bit
/// magic multiplier of a divisibility test, is not a usable step or factor).
[[nodiscard]] AlVal xa_air_opt_loop_imm(auto a) {
  const auto v = al_if((al_is_pair(a) && al_eq(al_head(a), al_sym("imm-i")) && al_is_pair(al_tail(a))), [&]() { return al_nth(int64_t{1}, a); }, [&]() { return nullptr; });
  if (al_is_int(v) &&
    (!al_is_f64(v)) &&
    (v >= int64_t{-1152921504606846976LL}) &&
    (v <= int64_t{1152921504606846975LL})) {
    return v;
  } else {
    return nullptr;
  }
}

/// Instruction defining SSA value `vn` (validated against the blocks), or nil for parameters and unknown names.
[[nodiscard]] AlVal xa_air_opt_loop_def(auto vn, auto fx) {
  const auto site = xa_air_opt_licm_site(vn, al_at_c<2>(fx), al_at_c<0>(fx));
  if (al_is_null(site)) {
    return nullptr;
  } else {
    return al_nth(int64_t{1}, site);
  }
}

/// Defining block id of SSA value `vn`, or nil.
[[nodiscard]] AlVal xa_air_opt_loop_dblk(auto vn, auto fx) {
  const auto site = xa_air_opt_licm_site(vn, al_at_c<2>(fx), al_at_c<0>(fx));
  if (al_is_null(site)) {
    return nullptr;
  } else {
    return al_nth(int64_t{0}, site);
  }
}

/// Opcode string of the instruction defining operand `a`, or nil.
[[nodiscard]] AlVal xa_air_opt_loop_def_op(auto a, auto fx) {
  const auto ins = al_if(al_truthy(xa_air_opt_licm_var_p(a)), [&]() { return xa_air_opt_loop_def(al_nth(int64_t{1}, a), fx); }, [&]() { return nullptr; });
  if (al_is_null(ins)) {
    return nullptr;
  } else {
    return xa_air_opt_licm_opstr(xa_air_inst_op(ins));
  }
}

/// Operand list of the instruction defining operand `a`, or nil.
[[nodiscard]] AlVal xa_air_opt_loop_def_args(auto a, auto fx) {
  const auto ins = al_if(al_truthy(xa_air_opt_licm_var_p(a)), [&]() { return xa_air_opt_loop_def(al_nth(int64_t{1}, a), fx); }, [&]() { return nullptr; });
  if (al_is_null(ins)) {
    return nullptr;
  } else {
    return xa_air_inst_args(ins);
  }
}

/// True when a fact list carries `(kind k)` for the kind string `k`.
[[nodiscard]] AlVal xa_air_opt_loop_kind_p(auto facts, auto k) {
  if (al_is_null(facts)) {
    return nullptr;
  } else if (al_is_pair(al_head(facts)) &&
    al_equal(al_str(al_head(al_head(facts))), "kind") &&
    al_is_pair(al_tail(al_head(facts))) &&
    al_equal(al_str(al_nth(int64_t{1}, al_head(facts))), k)) {
    return true;
  } else {
    return xa_air_opt_loop_kind_p(al_tail(facts), k);
  }
}

/// Index of the parameter named `vn` in a parameter list, or -1.
[[nodiscard]] AlVal xa_air_opt_loop_param_idx(auto params, auto vn, int64_t k) {
  if (al_is_null(params)) {
    return int64_t{-1};
  } else if (al_equal(al_nth(int64_t{0}, al_head(params)), vn)) {
    return k;
  } else {
    return xa_air_opt_loop_param_idx(al_tail(params), vn, al_fx_add(k, int64_t{1}));
  }
}

/// Fresh block name `base` + `sfx` + n not present in the block index or the `taken` map.
[[nodiscard]] AlVal xa_air_opt_loop_fresh_blk(auto base, auto sfx, int64_t n, auto blkidx, auto taken) {
  const auto cand = al_cat(base, al_cat(sfx, al_str(n)));
  if (al_has(blkidx, cand) || al_has(taken, cand)) {
    return xa_air_opt_loop_fresh_blk(base, sfx, al_fx_add(n, int64_t{1}), blkidx, taken);
  } else {
    return cand;
  }
}

/// Variable operands naming each parameter of a parameter list, in order.
[[nodiscard]] AlVal xa_air_opt_loop_param_vars(auto params, auto acc) {
  if (al_is_null(params)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_loop_param_vars(
      al_tail(params),
      al_cons(al_list(al_sym("var"), al_nth(int64_t{0}, al_head(params))), acc)
    );
  }
}

/// Number of code-emitting instructions (free re-tags and constants excluded) of the blocks `bids`.
[[nodiscard]] AlVal xa_air_opt_loop_ninsts(auto bids, auto blocks, int64_t acc) {
  if (al_is_null(bids)) {
    return acc;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, al_head(bids)));
    return xa_air_opt_loop_ninsts(
      al_tail(bids),
      blocks,
      xa_air_opt_loop_ncost(insts, int64_t{0}, al_len(insts), acc)
    );
  }
}

/// Adds the code-emitting instructions of insts[i..n) to a count.
[[nodiscard]] AlVal xa_air_opt_loop_ncost(auto insts, int64_t i, int64_t n, int64_t acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_opt_loop_ncost(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_truthy(xa_air_opt_licm_free_op_p(xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i))))), [&]() { return acc; }, [&]() { return al_fx_add(acc, int64_t{1}); })
    );
  }
}

/// Facts of a fact list without `len-of` entries (which would name values of another scope).
[[nodiscard]] AlVal xa_air_opt_loop_local_facts(auto facts, auto acc) {
  if (al_is_null(facts)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(facts)) && al_equal(al_str(al_head(al_head(facts))), "len-of")) {
    return xa_air_opt_loop_local_facts(al_tail(facts), acc);
  } else {
    return xa_air_opt_loop_local_facts(al_tail(facts), al_cons(al_head(facts), acc));
  }
}

/// Block references of a terminator operand list (`blk-ref` operands and `sw-arm` targets), in order.
[[nodiscard]] AlVal xa_air_opt_loop_refs(auto args, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(args);
    const auto r = [&]() -> AlVal {
      if (al_truthy(xa_air_opt_loop_ref_p(a))) {
        return a;
      } else if (al_is_pair(a) && al_eq(al_head(a), al_sym("sw-arm"))) {
        return al_nth(int64_t{2}, a);
      } else {
        return nullptr;
      }
    }();
    return xa_air_opt_loop_refs(
      al_tail(args),
      al_if(al_truthy(xa_air_opt_loop_ref_p(r)), [&]() { return al_cons(r, acc); }, [&]() { return acc; })
    );
  }
}

/// Block references of a block's terminator.
[[nodiscard]] AlVal xa_air_opt_loop_blk_refs(auto blk) {
  const auto term = xa_air_blk_term(blk);
  if (al_is_null(term)) {
    return nullptr;
  } else {
    return xa_air_opt_loop_refs(xa_air_term_args(term), nullptr);
  }
}

/// Block references among `refs` that target block `name`.
[[nodiscard]] AlVal xa_air_opt_loop_refs_to(auto refs, auto name, auto acc) {
  if (al_is_null(refs)) {
    return al_reverse(acc);
  } else if (al_equal(al_nth(int64_t{1}, al_head(refs)), name)) {
    return xa_air_opt_loop_refs_to(al_tail(refs), name, al_cons(al_head(refs), acc));
  } else {
    return xa_air_opt_loop_refs_to(al_tail(refs), name, acc);
  }
}

/// Edge arguments of the single edge from block `blk` to block `name`, or 'no when there is not exactly one.
[[nodiscard]] AlVal xa_air_opt_loop_edge_args(auto blk, auto name) {
  const auto rs = xa_air_opt_loop_refs_to(xa_air_opt_loop_blk_refs(blk), name, nullptr);
  if (al_is_pair(rs) && al_is_null(al_tail(rs))) {
    return al_nth(int64_t{2}, al_head(rs));
  } else {
    return al_sym("no");
  }
}

/// Rewrites one block reference: its target renamed through `bmap`, and `extra` appended to its arguments when it
/// targets `ext-name`.
[[nodiscard]] AlVal xa_air_opt_loop_rt_ref(auto r, auto bmap, auto ext_name, auto extra) {
  const auto args = al_if(al_equal(al_nth(int64_t{1}, r), ext_name), [&]() { return al_append(al_nth(int64_t{2}, r), extra); }, [&]() { return al_nth(int64_t{2}, r); });
  return al_list(
    al_sym("blk-ref"),
    al_if(al_has(bmap, al_nth(int64_t{1}, r)), [&]() { return al_get(bmap, al_nth(int64_t{1}, r)); }, [&]() { return al_nth(int64_t{1}, r); }),
    args
  );
}

/// Rewrites the block references of a terminator operand list (see xa-air-opt-loop-rt-ref).
[[nodiscard]] AlVal xa_air_opt_loop_rt_args(auto args, auto bmap, auto ext_name, auto extra, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(args);
    const auto na = [&]() -> AlVal {
      if (al_truthy(xa_air_opt_loop_ref_p(a))) {
        return xa_air_opt_loop_rt_ref(a, bmap, ext_name, extra);
      } else if (al_is_pair(a) &&
        al_eq(al_head(a), al_sym("sw-arm")) &&
        al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{2}, a)))) {
        return al_list(
          al_sym("sw-arm"),
          al_nth(int64_t{1}, a),
          xa_air_opt_loop_rt_ref(al_nth(int64_t{2}, a), bmap, ext_name, extra)
        );
      } else {
        return a;
      }
    }();
    return xa_air_opt_loop_rt_args(al_tail(args), bmap, ext_name, extra, al_cons(na, acc));
  }
}

/// Terminator with its targets renamed through `bmap` and `extra` arguments appended on the edge to `ext-name`.
[[nodiscard]] AlVal xa_air_opt_loop_rt_term(auto term, auto bmap, auto ext_name, auto extra) {
  if (al_is_null(term)) {
    return term;
  } else {
    return xa_air_mk_term(
      xa_air_term_op(term),
      xa_air_opt_loop_rt_args(xa_air_term_args(term), bmap, ext_name, extra, nullptr),
      xa_air_term_src(term),
      xa_air_term_attrs(term)
    );
  }
}

/// Block with a replaced instruction vector and terminator.
[[nodiscard]] AlVal xa_air_opt_loop_with(auto blk, auto insts, auto term) {
  return xa_air_mk_blk(
    xa_air_blk_id(blk),
    xa_air_blk_name(blk),
    xa_air_blk_params(blk),
    insts,
    term,
    xa_air_blk_attrs(blk)
  );
}

/// Block whose terminator is renamed through `bmap` (see xa-air-opt-loop-rt-term).
[[nodiscard]] AlVal xa_air_opt_loop_retarget(auto blk, auto bmap, auto ext_name, auto extra) {
  return xa_air_opt_loop_with(
    blk,
    xa_air_blk_insts(blk),
    xa_air_opt_loop_rt_term(xa_air_blk_term(blk), bmap, ext_name, extra)
  );
}

/// `jump` terminator along block reference `r`.
[[nodiscard]] AlVal xa_air_opt_loop_jump(auto r) {
  return xa_air_mk_term("jump", al_list(r), nullptr, nullptr);
}

/// True when every successor of the blocks `bids` other than the header lies in the loop body.
[[nodiscard]] AlVal xa_air_opt_loop_closed_p(auto bids, auto h, auto body, auto blocks, auto blkidx) {
  if (al_is_null(bids)) {
    return true;
  } else if (al_head(bids) == h) {
    return xa_air_opt_loop_closed_p(al_tail(bids), h, body, blocks, blkidx);
  } else if (al_truthy(xa_air_opt_loop_refs_in_p(
    xa_air_opt_loop_blk_refs(al_vec_ref(blocks, al_head(bids))),
    body,
    blkidx
  ))) {
    return xa_air_opt_loop_closed_p(al_tail(bids), h, body, blocks, blkidx);
  } else {
    return nullptr;
  }
}

/// True when every block reference targets a body block.
[[nodiscard]] AlVal xa_air_opt_loop_refs_in_p(auto refs, auto body, auto blkidx) {
  if (al_is_null(refs)) {
    return true;
  } else if (al_has(body, al_get(blkidx, al_nth(int64_t{1}, al_head(refs))))) {
    return xa_air_opt_loop_refs_in_p(al_tail(refs), body, blkidx);
  } else {
    return nullptr;
  }
}

/// Function context #(blocks blkidx valtbl preds-m rpo idom hm rn), or nil when the function has no natural loop.
[[nodiscard]] AlVal xa_air_opt_loop_fcx(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto blkidx = xa_air_fn_blkidx(fn);
  const auto pri = xa_air_opt_blks_pri(blocks, blkidx);
  const auto rpo = al_nth(int64_t{1}, pri);
  const auto idom = al_nth(int64_t{2}, pri);
  const auto hm = xa_air_opt_licm_backedges(rpo, blocks, blkidx, idom, AlMap{});
  if (al_len(hm) == int64_t{0}) {
    return nullptr;
  } else {
    return std::vector<AlVal>{
      blocks,
      blkidx,
      xa_air_fn_valtbl(fn),
      al_nth(int64_t{0}, pri),
      rpo,
      idom,
      hm,
      xa_air_opt_build_rpo_num(rpo, int64_t{0}, AlMap{}),
    };
  }
}

/// True when a non-header block of `bids` is itself a loop header (the loop is not innermost).
[[nodiscard]] AlVal xa_air_opt_loop_nested_p(auto bids, auto h, auto hm) {
  if (al_is_null(bids)) {
    return nullptr;
  } else if ((!(al_head(bids) == h)) && al_has(hm, al_head(bids))) {
    return true;
  } else {
    return xa_air_opt_loop_nested_p(al_tail(bids), h, hm);
  }
}

/// Canonical innermost loop of at most 24 body blocks (the strength-reduction, unrolling and vectorizer limit).
[[nodiscard]] AlVal xa_air_opt_loop_rec(auto h, auto fx) {
  return xa_air_opt_loop_rec_n(h, fx, int64_t{24});
}

/// Canonical innermost loop #(h body bids latch pre hname latch-args pre-args) of at most `lim` body blocks for header
/// `h`, or nil. `pre` is the unique outside predecessor, or 'entry for an entry-block header (which needs a preheader
/// before any rewrite).
[[nodiscard]] AlVal xa_air_opt_loop_rec_n(auto h, auto fx, int64_t lim) {
  const auto blocks = al_at_c<0>(fx);
  const auto preds_m = al_at_c<3>(fx);
  const auto latches = al_get(al_at_c<6>(fx), h);
  const auto body = xa_air_opt_licm_body_wl(latches, al_put(AlMap{}, h, true), preds_m, al_at_c<7>(fx));
  const auto bids = xa_air_opt_licm_body_order(al_at_c<4>(fx), body, nullptr);
  const auto outs = xa_air_opt_licm_outside_preds(al_get(preds_m, h), body, nullptr);
  const auto hname = xa_air_blk_name(al_vec_ref(blocks, h));
  const auto pre = [&]() -> AlVal {
    if (h == int64_t{0}) {
      if (al_is_null(outs)) {
        return al_sym("entry");
      } else {
        return nullptr;
      }
    } else if (al_is_pair(outs) && al_is_null(al_tail(outs))) {
      return al_head(outs);
    } else {
      return nullptr;
    }
  }();
  const auto la = al_if((al_is_pair(latches) && al_is_null(al_tail(latches))), [&]() { return xa_air_opt_loop_edge_args(al_vec_ref(blocks, al_head(latches)), hname); }, [&]() { return al_sym("no"); });
  const auto pa = al_if(al_is_int(pre), [&]() { return xa_air_opt_loop_edge_args(al_vec_ref(blocks, pre), hname); }, [&]() { return nullptr; });
  if (al_is_null(pre) ||
    al_eq(la, al_sym("no")) ||
    al_eq(pa, al_sym("no")) ||
    (xa_list_len(bids) > lim) ||
    al_truthy(xa_air_opt_loop_nested_p(bids, h, al_at_c<6>(fx)))) {
    return nullptr;
  } else {
    return std::vector<AlVal>{h, body, bids, al_head(latches), pre, hname, la, pa};
  }
}

/// Incoming edge arguments for a parameter `u` of a non-header body block of `lp`, or nil.
[[nodiscard]] AlVal xa_air_opt_loop_join_in_args(auto u, auto lp, auto fx) {
  const auto site = al_if(al_truthy(xa_air_opt_licm_var_p(u)), [&]() { return xa_air_opt_licm_site(al_nth(int64_t{1}, u), al_at_c<2>(fx), al_at_c<0>(fx)); }, [&]() { return nullptr; });
  const auto m = al_if((al_is_pair(site) && al_is_null(al_nth(int64_t{1}, site))), [&]() { return al_nth(int64_t{0}, site); }, [&]() { return nullptr; });
  const auto mb = al_if(al_is_int(m), [&]() { return al_vec_ref(al_at_c<0>(fx), m); }, [&]() { return nullptr; });
  const auto as = [&]() -> AlVal {
    if (al_is_null(mb) || (m == al_at_c<0>(lp)) || (!(al_has(al_at_c<1>(lp), m)))) {
      return al_sym("no");
    } else {
      return xa_air_opt_loop_in_args(
        xa_air_opt_loop_param_idx(xa_air_blk_params(mb), al_nth(int64_t{1}, u), int64_t{0}),
        al_get(al_at_c<3>(fx), m),
        al_at_c<0>(fx),
        xa_air_blk_name(mb),
        nullptr
      );
    }
  }();
  if (al_eq(as, al_sym("no")) || al_is_null(as)) {
    return nullptr;
  } else {
    return as;
  }
}

/// True when every operand of worklist `ws` equals `want`, directly or through non-header body joins of `lp`.
[[nodiscard]] AlVal xa_air_opt_loop_inv_wl(auto ws, auto want, auto lp, auto fx, auto seen, int64_t n) {
  if (al_is_null(ws)) {
    return true;
  } else if (al_equal(al_head(ws), want)) {
    return xa_air_opt_loop_inv_wl(al_tail(ws), want, lp, fx, seen, n);
  } else if ((n > int64_t{16}) || (!al_truthy(xa_air_opt_licm_var_p(al_head(ws))))) {
    return nullptr;
  } else if (al_has(seen, al_nth(int64_t{1}, al_head(ws)))) {
    return xa_air_opt_loop_inv_wl(al_tail(ws), want, lp, fx, seen, n);
  } else {
    const auto as = xa_air_opt_loop_join_in_args(al_head(ws), lp, fx);
    if (al_is_null(as)) {
      return nullptr;
    } else {
      return xa_air_opt_loop_inv_wl(
        al_append(as, al_tail(ws)),
        want,
        lp,
        fx,
        al_put(seen, al_nth(int64_t{1}, al_head(ws)), true),
        al_fx_add(n, int64_t{1})
      );
    }
  }
}

/// True when header parameter `vn` (at index k) is passed back unchanged by the latch (directly or through
/// non-header body joins, as xa-air-opt-loop-fwd's merged latch).
[[nodiscard]] AlVal xa_air_opt_loop_inv_param_p(auto vn, auto lp, auto fx) {
  const auto k = xa_air_opt_loop_param_idx(
    xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp))),
    vn,
    int64_t{0}
  );
  const auto la = al_if((k < int64_t{0}), [&]() { return nullptr; }, [&]() { return al_nth(k, al_at_c<6>(lp)); });
  const auto want = al_list(al_sym("var"), vn);
  return al_and(
    (k >= int64_t{0}),
    [&]() -> AlVal {
      return al_or(
        al_equal(la, want),
        [&]() -> AlVal {
          return xa_air_opt_loop_inv_wl(al_list(la), want, lp, fx, AlMap{}, int64_t{0});
        }
      );
    }
  );
}

/// Fresh materialization state over the `taken` name map.
[[nodiscard]] AlVal xa_air_opt_loop_ms(auto taken) {
  return std::vector<AlVal>{nullptr, taken, AlMap{}};
}

/// Appends `(= (fresh dty) (op args...))` to the state: returns (operand . state).
[[nodiscard]] AlVal xa_air_opt_loop_emit(auto ms, auto base, auto dty, auto op, auto args, auto fx) {
  const auto nn = xa_air_opt_licm_fresh(base, "_lv", int64_t{0}, al_at_c<2>(fx), al_at_c<1>(ms));
  return al_cons(al_list(al_sym("var"), nn), std::vector<AlVal>{
    al_cons(xa_air_mk_inst(al_list(al_list(nn, dty)), op, args, nullptr, nullptr, nullptr), al_at_c<0>(ms)),
    al_put(al_at_c<1>(ms), nn, true),
    al_at_c<2>(ms),
  });
}

/// Appends a two-destination instruction `(= (fresh1 dty1) (fresh2 dty2) (op args...))` to the state: returns
/// (list op1 op2 state).
[[nodiscard]] AlVal xa_air_opt_loop_emit2(auto ms, auto b1, auto t1, auto b2, auto t2, auto op, auto args, auto fx) {
  const auto n1 = xa_air_opt_licm_fresh(b1, "_lv", int64_t{0}, al_at_c<2>(fx), al_at_c<1>(ms));
  const auto tk1 = al_put(al_at_c<1>(ms), n1, true);
  const auto n2 = xa_air_opt_licm_fresh(b2, "_lv", int64_t{0}, al_at_c<2>(fx), tk1);
  return al_list(
    al_list(al_sym("var"), n1),
    al_list(al_sym("var"), n2),
    std::vector<AlVal>{
      al_cons(xa_air_mk_inst(
        al_list(al_list(n1, t1), al_list(n2, t2)),
        op,
        args,
        nullptr,
        nullptr,
        nullptr
      ), al_at_c<0>(ms)),
      al_put(tk1, n2, true),
      al_at_c<2>(ms),
    }
  );
}

/// True when `(l.load (type i64) V (i off))` reads the immutable length word of a packed vector (off 3) or string
/// (off 6) whose kind V's facts prove.
[[nodiscard]] AlVal xa_air_opt_loop_len_load_p(auto op, auto args, auto fx) {
  return al_and(
    al_equal(op, "l.load"),
    [&]() -> AlVal {
      return al_and(
        (xa_list_len(args) == int64_t{3}),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_nth(int64_t{0}, args)),
            [&]() -> AlVal {
              return al_and(
                al_eq(al_head(al_nth(int64_t{0}, args)), al_sym("imm-type")),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, args))), "i64"),
                    [&]() -> AlVal {
                      return al_and(
                        xa_air_opt_licm_var_p(al_nth(int64_t{1}, args)),
                        [&]() -> AlVal {
                          return [&]() -> AlVal {
                            const auto f = xa_air_opt_licm_facts_of(al_nth(int64_t{1}, al_nth(int64_t{1}, args)), al_at_c<2>(fx));
                            const auto off = xa_air_opt_loop_imm(al_nth(int64_t{2}, args));
                            return al_or(
                              al_and(al_equal(off, int64_t{3}), [&]() -> AlVal { return xa_air_opt_licm_pvec_kind_p(f); }),
                              [&]() -> AlVal {
                                return al_and(
                                  al_equal(off, int64_t{6}),
                                  [&]() -> AlVal {
                                    return xa_air_opt_loop_kind_p(f, "string");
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

/// True when a fact list carries `(len-of V)` where V is a proven packed vector or string that is loop invariant.
[[nodiscard]] AlVal xa_air_opt_loop_len_fact_p(auto facts, auto lp, auto fx) {
  if (al_is_null(facts)) {
    return nullptr;
  } else if (al_is_pair(al_head(facts)) &&
    al_equal(al_str(al_head(al_head(facts))), "len-of") &&
    al_is_pair(al_tail(al_head(facts)))) {
    const auto vn = al_nth(int64_t{1}, al_head(facts));
    const auto vf = xa_air_opt_licm_facts_of(vn, al_at_c<2>(fx));
    if ((al_truthy(xa_air_opt_licm_pvec_kind_p(vf)) ||
        al_truthy(xa_air_opt_loop_kind_p(vf, "string"))) &&
      al_truthy(xa_air_opt_loop_inv_p(al_list(al_sym("var"), vn), lp, fx))) {
      return true;
    } else {
      return xa_air_opt_loop_len_fact_p(al_tail(facts), lp, fx);
    }
  } else {
    return xa_air_opt_loop_len_fact_p(al_tail(facts), lp, fx);
  }
}

/// True when variable operand `n` of loop `lp` is the length word of a loop-invariant or length-stable
/// (xa-air-opt-loop-lenstable-p) packed vector or string (loaded or carrying a propagated `(len-of V)` fact), or that
/// word shifted left by 3 (the limit a raw tagged index is checked against).
[[nodiscard]] AlVal xa_air_opt_loop_len_opnd_p(auto n, auto lp, auto fx, int64_t d) {
  const auto ni = xa_air_opt_loop_def(al_nth(int64_t{1}, n), fx);
  const auto nop = al_if(al_is_null(ni), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_inst_op(ni)); });
  const auto nargs = al_if(al_is_null(ni), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ni); });
  if (al_truthy(xa_air_opt_loop_len_fact_p(
    xa_air_opt_licm_facts_of(al_nth(int64_t{1}, n), al_at_c<2>(fx)),
    lp,
    fx
  ))) {
    return true;
  } else if (al_is_null(ni)) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_loop_len_load_p(nop, nargs, fx)) ||
    al_truthy(xa_air_opt_loop_hoisted_len_p(al_nth(int64_t{1}, n), nop, nargs, lp, fx)) ||
    (!(al_is_null(xa_air_opt_loop_stable_len_hp(nop, nargs, lp, fx, xa_air_opt_loop_identity_am(lp, fx)))))) {
    return true;
  } else {
    return al_and(
      (d == int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          (xa_list_len(nargs) == int64_t{2}),
          [&]() -> AlVal {
            return al_and(
              xa_air_opt_licm_var_p(al_nth(int64_t{0}, nargs)),
              [&]() -> AlVal {
                return al_and(
                  al_or(
                    (al_equal(nop, "l.shl") &&
                      al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, nargs)), int64_t{3})),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(nop, "l.sub"),
                        [&]() -> AlVal {
                          return [&]() -> AlVal {
                            const auto k = xa_air_opt_loop_imm(al_nth(int64_t{1}, nargs));
                            return (al_is_int(k) && (k >= int64_t{1}) && (k <= int64_t{15}));
                          }();
                        }
                      );
                    }
                  ),
                  [&]() -> AlVal {
                    return xa_air_opt_loop_len_opnd_p(al_nth(int64_t{0}, nargs), lp, fx, int64_t{1});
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

/// Materializes operand `a` at the loop entry: (operand . state), or nil when `a` varies in the loop.
[[nodiscard]] AlVal xa_air_opt_loop_mat(auto a, auto lp, auto fx, auto am, auto ms, int64_t d) {
  if (!al_truthy(xa_air_opt_licm_var_p(a))) {
    return al_cons(a, ms);
  } else if (d > int64_t{6}) {
    return nullptr;
  } else if (al_has(al_at_c<2>(ms), al_nth(int64_t{1}, a))) {
    return al_cons(al_get(al_at_c<2>(ms), al_nth(int64_t{1}, a)), ms);
  } else {
    return xa_air_opt_loop_mat_var(al_nth(int64_t{1}, a), lp, fx, am, ms, d);
  }
}

/// Variable case of xa-air-opt-loop-mat: outside values stay, invariant header parameters map through `am`, and pure
/// or length-word instructions of the body are re-emitted over materialized operands.
[[nodiscard]] AlVal xa_air_opt_loop_mat_var(auto vn, auto lp, auto fx, auto am, auto ms, auto d) {
  const auto site = xa_air_opt_licm_site(vn, al_at_c<2>(fx), al_at_c<0>(fx));
  if (al_is_null(site)) {
    return nullptr;
  } else if (!(al_has(al_at_c<1>(lp), al_nth(int64_t{0}, site)))) {
    return al_cons(al_list(al_sym("var"), vn), ms);
  } else if (!(al_is_null(al_nth(int64_t{1}, site)))) {
    return xa_air_opt_loop_mat_ins(al_nth(int64_t{1}, site), lp, fx, am, ms, d);
  } else if ((al_nth(int64_t{0}, site) == al_at_c<0>(lp)) &&
    al_has(am, vn) &&
    al_truthy(xa_air_opt_loop_inv_param_p(vn, lp, fx))) {
    return al_cons(al_get(am, vn), ms);
  } else {
    return nullptr;
  }
}

/// True unless `(l.val.bits A)` reads a `val` not proven a non-pointer (by a fact or a dominating tag test) in a loop
/// with a safepoint (or an unknown or region op): the raw bits of a heap pointer taken at the loop entry go stale once
/// the loop moves the object, the rule LICM follows (xa-air-opt-licm-stable-p).
[[nodiscard]] AlVal xa_air_opt_loop_bits_ok_p(auto op, auto args, auto lp, auto fx) {
  return al_or(
    (!(al_equal(op, "l.val.bits"))),
    [&]() -> AlVal {
      return al_or(
        al_and(
          al_is_pair(args),
          [&]() -> AlVal {
            return al_and(
              xa_air_opt_licm_var_p(al_head(args)),
              [&]() -> AlVal {
                return al_or(
                  xa_air_opt_licm_nonptr_facts_p(xa_air_opt_licm_facts_of(al_nth(int64_t{1}, al_head(args)), al_at_c<2>(fx))),
                  [&]() -> AlVal {
                    return xa_air_opt_loop_imm_dom_p(
                      al_nth(int64_t{1}, al_head(args)),
                      lp,
                      fx,
                      al_at_c<0>(lp),
                      int64_t{0}
                    );
                  }
                );
              }
            );
          }
        ),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto blocks = al_at_c<0>(fx);
            const auto sum = xa_air_opt_licm_summary(
              al_at_c<2>(lp),
              xa_air_opt_licm_bm_init(blocks, int64_t{0}, al_len(blocks), AlMap{}),
              blocks,
              al_list(nullptr, nullptr, nullptr)
            );
            return (!(al_truthy(al_nth(int64_t{0}, sum)) || al_truthy(al_nth(int64_t{2}, sum))));
          }();
        }
      );
    }
  );
}

/// True when a branch on a dominator of block `b` (at most 32 up) tests the low tag bits of the `val` named `an` against
/// 0 or 7 (an immediate, as the entry checks of an `i64` parameter do) and the loop header is reached only through its
/// true arm: the true block is the header entered from outside only from the branch, or a block other than the entry
/// (whose implicit function-entry edge no predecessor list shows) that the branch alone enters and that dominates the
/// header. A then never moves, so its raw bits are stable across safepoints.
[[nodiscard]] AlVal xa_air_opt_loop_imm_dom_p(auto an, auto lp, auto fx, int64_t b, int64_t n) {
  const auto d = xa_sb_get_val(b, al_at_c<5>(fx));
  const auto term = al_if((al_is_int(d) && (!(d == b))), [&]() { return xa_air_blk_term(al_vec_ref(al_at_c<0>(fx), d)); }, [&]() { return nullptr; });
  const auto args = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  const auto br = al_and(
    (!al_is_null(term)),
    [&]() -> AlVal {
      return al_and(
        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br"),
        [&]() -> AlVal {
          return al_and(
            (xa_list_len(args) == int64_t{3}),
            [&]() -> AlVal {
              return al_and(
                xa_air_opt_loop_ref_p(al_nth(int64_t{1}, args)),
                [&]() -> AlVal {
                  return xa_air_opt_loop_ref_p(al_nth(int64_t{2}, args));
                }
              );
            }
          );
        }
      );
    }
  );
  const auto x = al_if(al_truthy(br), [&]() { return al_get(al_at_c<1>(fx), al_nth(int64_t{1}, al_nth(int64_t{1}, args))); }, [&]() { return nullptr; });
  const auto h = al_at_c<0>(lp);
  if (al_is_int(x) &&
    (!(al_equal(x, al_get(al_at_c<1>(fx), al_nth(int64_t{1}, al_nth(int64_t{2}, args)))))) &&
    al_truthy(xa_air_opt_loop_tag_test_p(al_nth(int64_t{0}, args), an, fx)) &&
    al_truthy([&]() -> AlVal {
      if (x == h) {
        return al_equal(al_at_c<4>(lp), d);
      } else {
        return al_and(
          (!(x == int64_t{0})),
          [&]() -> AlVal {
            return al_and(
              al_equal(al_get(al_at_c<3>(fx), x), al_list(d)),
              [&]() -> AlVal {
                return xa_air_v_dom_p(x, h, al_at_c<5>(fx));
              }
            );
          }
        );
      }
    }())) {
    return true;
  } else if ((!al_is_int(d)) || (d == b) || (n >= int64_t{32})) {
    return nullptr;
  } else {
    return xa_air_opt_loop_imm_dom_p(an, lp, fx, d, al_fx_add(n, int64_t{1}));
  }
}

/// True when operand `c` is `(l.eq (l.and (l.val.bits A) 7) k)` with k 0 or 7 and A the `val` named `an`.
[[nodiscard]] AlVal xa_air_opt_loop_tag_test_p(auto c, auto an, auto fx) {
  const auto ca = al_if(al_equal(xa_air_opt_loop_def_op(c, fx), "l.eq"), [&]() { return xa_air_opt_loop_def_args(c, fx); }, [&]() { return nullptr; });
  const auto k = xa_air_opt_loop_imm(al_nth(int64_t{1}, ca));
  const auto m = al_if(al_equal(xa_air_opt_loop_def_op(al_nth(int64_t{0}, ca), fx), "l.and"), [&]() { return xa_air_opt_loop_def_args(al_nth(int64_t{0}, ca), fx); }, [&]() { return nullptr; });
  const auto w = al_if(al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, m)), int64_t{7}), [&]() { return al_nth(int64_t{0}, m); }, [&]() { return nullptr; });
  const auto va = al_if(al_equal(xa_air_opt_loop_def_op(w, fx), "l.val.bits"), [&]() { return al_nth(int64_t{0}, xa_air_opt_loop_def_args(w, fx)); }, [&]() { return nullptr; });
  return al_and(
    (al_equal(k, int64_t{0}) || al_equal(k, int64_t{7})),
    [&]() -> AlVal {
      return al_and(
        xa_air_opt_licm_var_p(va),
        [&]() -> AlVal {
          return al_equal(al_nth(int64_t{1}, va), an);
        }
      );
    }
  );
}

/// Instruction case of xa-air-opt-loop-mat (single non-`b1`, non-`ptr` result; total pure op or length word; raw
/// bits only of a proven non-pointer). The length word of a vector length-equal to a length-stable header parameter
/// reads that parameter's entry operand (xa-air-opt-loop-stable-len-hp). Equal re-emitted instructions are shared.
[[nodiscard]] AlVal xa_air_opt_loop_mat_ins(auto ins, auto lp, auto fx, auto am, auto ms, auto d) {
  const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
  const auto dsts = xa_air_inst_dsts(ins);
  const auto dty = al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return al_nth(int64_t{1}, al_head(dsts)); }, [&]() { return nullptr; });
  const auto args = xa_air_inst_args(ins);
  if (!(al_is_str(dty) &&
    (!(al_equal(dty, "b1"))) &&
    (!(al_equal(dty, "ptr"))) &&
    al_truthy(xa_air_opt_loop_bits_ok_p(op, args, lp, fx)) &&
    (al_eq(xa_air_opt_licm_op_class(op), al_sym("pure")) ||
      al_truthy(xa_air_opt_loop_len_load_p(op, args, fx)) ||
      (!(al_is_null(xa_air_opt_loop_stable_len_hp(op, args, lp, fx, am))))))) {
    return nullptr;
  } else {
    const auto hp = xa_air_opt_loop_stable_len_hp(op, args, lp, fx, am);
    const auto r = al_if(al_is_null(hp), [&]() { return xa_air_opt_loop_mat_args(args, lp, fx, am, ms, al_fx_add(d, int64_t{1}), nullptr); }, [&]() { return al_cons(al_list(al_nth(int64_t{0}, args), al_get(am, hp), al_nth(int64_t{2}, args)), ms); });
    if (al_is_null(r)) {
      return nullptr;
    } else {
      const auto sig = al_cat("#", al_str(al_list(op, dty, al_head(r))));
      const auto hit = al_get(al_at_c<2>(al_tail(r)), sig);
      const auto e = [&]() -> AlVal {
        if (al_is_null(hit)) {
          return xa_air_opt_loop_emit(
            al_tail(r),
            al_nth(int64_t{0}, al_head(dsts)),
            dty,
            xa_air_inst_op(ins),
            al_head(r),
            fx
          );
        } else {
          return al_cons(hit, al_tail(r));
        }
      }();
      const auto ms2 = al_tail(e);
      return al_cons(al_head(e), std::vector<AlVal>{
        al_at_c<0>(ms2),
        al_at_c<1>(ms2),
        al_put(al_put(al_at_c<2>(ms2), al_nth(int64_t{0}, al_head(dsts)), al_head(e)), sig, al_head(e)),
      });
    }
  }
}

/// Materializes an operand list: (operands . state), or nil when any operand varies.
[[nodiscard]] AlVal xa_air_opt_loop_mat_args(auto args, auto lp, auto fx, auto am, auto ms, auto d, auto acc) {
  if (al_is_null(args)) {
    return al_cons(al_reverse(acc), ms);
  } else {
    const auto r = xa_air_opt_loop_mat(al_head(args), lp, fx, am, ms, al_narrow<int64_t>(d));
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xa_air_opt_loop_mat_args(
        al_tail(args),
        lp,
        fx,
        am,
        al_tail(r),
        d,
        al_cons(al_head(r), acc)
      );
    }
  }
}

/// True when operand `a` is loop invariant (a dry materialization succeeds).
[[nodiscard]] AlVal xa_air_opt_loop_inv_p(auto a, auto lp, auto fx) {
  return (!(al_is_null(xa_air_opt_loop_mat(
    a,
    lp,
    fx,
    xa_air_opt_loop_identity_am(lp, fx),
    xa_air_opt_loop_ms(AlMap{}),
    int64_t{0}
  ))));
}

/// Parameter map sending each header parameter to itself (for invariance probes).
[[nodiscard]] AlVal xa_air_opt_loop_identity_am(auto lp, auto fx) {
  return xa_air_opt_loop_am_from(
    xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp))),
    xa_air_opt_loop_param_vars(
      xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp))),
      nullptr
    ),
    AlMap{}
  );
}

/// Map from each parameter name to the operand at the same position of `ops`.
[[nodiscard]] AlVal xa_air_opt_loop_am_from(auto params, auto ops, auto m) {
  if (al_is_null(params) || al_is_null(ops)) {
    return m;
  } else {
    return xa_air_opt_loop_am_from(
      al_tail(params),
      al_tail(ops),
      al_put(m, al_nth(int64_t{0}, al_head(params)), al_head(ops))
    );
  }
}

/// Continue relation ("lt" "le" "gt" "ge" "ne") of a loop that stays on the true arm of a compare `op` (on its false arm
/// when `inv`), or nil.
[[nodiscard]] AlVal xa_air_opt_loop_rel(auto op, auto inv) {
  if (al_equal(op, "l.lt")) {
    if (al_truthy(inv)) {
      return "ge";
    } else {
      return "lt";
    }
  } else if (al_equal(op, "l.le")) {
    if (al_truthy(inv)) {
      return "gt";
    } else {
      return "le";
    }
  } else if (al_equal(op, "l.gt")) {
    if (al_truthy(inv)) {
      return "le";
    } else {
      return "gt";
    }
  } else if (al_equal(op, "l.ge")) {
    if (al_truthy(inv)) {
      return "lt";
    } else {
      return "ge";
    }
  } else if (al_equal(op, "l.ne")) {
    if (al_truthy(inv)) {
      return nullptr;
    } else {
      return "ne";
    }
  } else if (al_equal(op, "l.eq")) {
    if (al_truthy(inv)) {
      return "ne";
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// (Y . k) when operand `a` is `(l.add Y (i k))` (either order) with k in 1..2^20, else nil.
[[nodiscard]] AlVal xa_air_opt_loop_goff(auto a, auto fx) {
  const auto args = al_if(al_equal(xa_air_opt_loop_def_op(a, fx), "l.add"), [&]() { return xa_air_opt_loop_def_args(a, fx); }, [&]() { return nullptr; });
  const auto k0 = xa_air_opt_loop_imm(al_nth(int64_t{1}, args));
  const auto k1 = xa_air_opt_loop_imm(al_nth(int64_t{0}, args));
  const auto k = al_if(al_is_int(k0), [&]() { return k0; }, [&]() { return k1; });
  if ((xa_list_len(args) == int64_t{2}) &&
    al_is_int(k) &&
    (k > int64_t{0}) &&
    (k <= int64_t{1048576})) {
    return al_cons(al_if(al_is_int(k0), [&]() { return al_nth(int64_t{0}, args); }, [&]() { return al_nth(int64_t{1}, args); }), k);
  } else {
    return nullptr;
  }
}

/// (x l incl k eq) of continue relation `rel` over the compare operands (P Q): the loop runs while X + k < L (incl nil)
/// or X + k <= L (incl t), or while X != L (eq t), L invariant. Mode 0 accepts only the strict k = 0 forms.
[[nodiscard]] AlVal xa_air_opt_loop_gform(auto rel, auto ca, auto lp, auto fx, int64_t gm) {
  const auto pq = (al_equal(rel, "lt") || al_equal(rel, "le"));
  const auto ne = al_equal(rel, "ne");
  const auto qi = xa_air_opt_loop_inv_p(al_nth(int64_t{1}, ca), lp, fx);
  const auto a = al_if((al_truthy(pq) || (al_truthy(ne) && al_truthy(qi))), [&]() { return al_nth(int64_t{0}, ca); }, [&]() { return al_nth(int64_t{1}, ca); });
  const auto l = al_if((al_truthy(pq) || (al_truthy(ne) && al_truthy(qi))), [&]() { return al_nth(int64_t{1}, ca); }, [&]() { return al_nth(int64_t{0}, ca); });
  const auto incl = (al_equal(rel, "le") || al_equal(rel, "ge"));
  const auto ao = al_if((al_truthy(ne) || (gm == int64_t{0})), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_goff(a, fx); });
  if (((gm == int64_t{0}) && (al_truthy(incl) || al_truthy(ne))) ||
    al_truthy(xa_air_opt_loop_inv_p(a, lp, fx))) {
    return nullptr;
  } else if (!(al_truthy(xa_air_opt_loop_inv_p(l, lp, fx)))) {
    return nullptr;
  } else if (al_is_null(ao)) {
    return al_list(a, l, incl, int64_t{0}, ne);
  } else {
    return al_list(al_head(ao), l, incl, al_tail(ao), nullptr);
  }
}

/// Guard (cname x-opnd l-opnd t-ref e-ref inv-p gblk incl k eq) ending block `b` of loop `lp`: `br c A B` with c defined
/// in b, one arm T in the body entered only from b, the other E outside, and the loop continuing on T while X and L
/// satisfy the relation of xa-air-opt-loop-gform. inv-p marks continuing on the false arm: mode 0 accepts `l.lt X L`
/// or `l.gt L X`, or the inverted `l.ge X L` or `l.le L X` that `(if (>= i n) done ...)` lowers to; mode 1 adds
/// inclusive, offset (`(fx<= (fx+ i 4) n)`) and `l.eq`/`l.ne` guards. Else nil.
[[nodiscard]] AlVal xa_air_opt_loop_guard_at(auto b, auto lp, auto fx, int64_t gm) {
  const auto term = xa_air_blk_term(al_vec_ref(al_at_c<0>(fx), b));
  const auto args = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  if (!((!al_is_null(term)) &&
    al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br") &&
    (xa_list_len(args) == int64_t{3}) &&
    al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, args))) &&
    al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{1}, args))) &&
    al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{2}, args))) &&
    al_equal(xa_air_opt_loop_dblk(al_nth(int64_t{1}, al_nth(int64_t{0}, args)), fx), b))) {
    return nullptr;
  } else {
    const auto a1 = al_get(al_at_c<1>(fx), al_nth(int64_t{1}, al_nth(int64_t{1}, args)));
    const auto inv = (!(al_has(al_at_c<1>(lp), a1)));
    const auto ti = al_get(al_at_c<1>(fx), al_nth(int64_t{1}, al_nth((al_truthy(inv) ? int64_t{2} : int64_t{1}), args)));
    const auto ei = al_get(al_at_c<1>(fx), al_nth(int64_t{1}, al_nth((al_truthy(inv) ? int64_t{1} : int64_t{2}), args)));
    const auto tps = al_if(al_is_int(ti), [&]() { return al_get(al_at_c<3>(fx), ti); }, [&]() { return nullptr; });
    const auto rel = xa_air_opt_loop_rel(xa_air_opt_loop_def_op(al_nth(int64_t{0}, args), fx), inv);
    const auto ca = xa_air_opt_loop_def_args(al_nth(int64_t{0}, args), fx);
    const auto f = al_if((al_is_str(rel) && (xa_list_len(ca) == int64_t{2})), [&]() { return xa_air_opt_loop_gform(rel, ca, lp, fx, gm); }, [&]() { return nullptr; });
    if ((!al_is_null(f)) &&
      al_is_int(ti) &&
      al_is_int(ei) &&
      al_has(al_at_c<1>(lp), ti) &&
      (!(al_has(al_at_c<1>(lp), ei))) &&
      al_is_pair(tps) &&
      al_is_null(al_tail(tps)) &&
      (al_head(tps) == b)) {
      return al_list(
        al_nth(int64_t{1}, al_nth(int64_t{0}, args)),
        al_nth(int64_t{0}, f),
        al_nth(int64_t{1}, f),
        al_nth((al_truthy(inv) ? int64_t{2} : int64_t{1}), args),
        al_nth((al_truthy(inv) ? int64_t{1} : int64_t{2}), args),
        inv,
        b,
        al_nth(int64_t{2}, f),
        al_nth(int64_t{3}, f),
        al_nth(int64_t{4}, f)
      );
    } else {
      return nullptr;
    }
  }
}

/// Next block of the header's spine after body block `b` of loop `lp`: b ends in a branch with one arm outside the
/// body and the other entering a non-header block that b alone enters, which is returned; else nil.
[[nodiscard]] AlVal xa_air_opt_loop_spine_next(auto b, auto lp, auto fx) {
  const auto rs = xa_air_opt_loop_blk_refs(al_vec_ref(al_at_c<0>(fx), b));
  const auto r1 = al_if((xa_list_len(rs) == int64_t{2}), [&]() { return al_get(al_at_c<1>(fx), al_nth(int64_t{1}, al_nth(int64_t{0}, rs))); }, [&]() { return nullptr; });
  const auto r2 = al_if((xa_list_len(rs) == int64_t{2}), [&]() { return al_get(al_at_c<1>(fx), al_nth(int64_t{1}, al_nth(int64_t{1}, rs))); }, [&]() { return nullptr; });
  const auto i1 = (al_is_int(r1) && al_has(al_at_c<1>(lp), r1));
  const auto i2 = (al_is_int(r2) && al_has(al_at_c<1>(lp), r2));
  const auto nx = [&]() -> AlVal {
    if (al_truthy(i1) && (!al_truthy(i2))) {
      return r1;
    } else if (al_truthy(i2) && (!al_truthy(i1))) {
      return r2;
    } else {
      return nullptr;
    }
  }();
  const auto ps = al_if(al_is_int(nx), [&]() { return al_get(al_at_c<3>(fx), nx); }, [&]() { return nullptr; });
  if (al_is_pair(ps) &&
    al_is_null(al_tail(ps)) &&
    (al_head(ps) == b) &&
    (!(nx == al_at_c<0>(lp)))) {
    return nx;
  } else {
    return nullptr;
  }
}

/// Guard of loop `lp` at block `b` (xa-air-opt-loop-guard-at) or, in mode 2, at a block of the header's spine
/// (xa-air-opt-loop-spine-next, at most 4 deep), a deeper ordered guard beating the first `l.ne` one (`best`): the body
/// past the guard is entered only through its continuing arm, and earlier spine exits just leave the loop sooner.
[[nodiscard]] AlVal xa_air_opt_loop_guard_sp(auto b, auto lp, auto fx, int64_t gm, int64_t n, auto best) {
  const auto g = xa_air_opt_loop_guard_at(b, lp, fx, ((gm > int64_t{1}) ? int64_t{1} : gm));
  const auto nx = al_if(((gm < int64_t{2}) || (n >= int64_t{4})), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_spine_next(b, lp, fx); });
  if (al_is_pair(g) && (!(al_truthy(al_nth(int64_t{9}, g))))) {
    return g;
  } else if (al_is_null(nx)) {
    if (al_is_null(best)) {
      return g;
    } else {
      return best;
    }
  } else {
    return xa_air_opt_loop_guard_sp(
      nx,
      lp,
      fx,
      gm,
      al_fx_add(n, int64_t{1}),
      al_if(al_is_null(best), [&]() { return g; }, [&]() { return best; })
    );
  }
}

/// True when operand `a` is the IV value X of parameter `p`: `(l.val.bits p)` for a tagged p, p itself otherwise.
[[nodiscard]] AlVal xa_air_opt_loop_x_p(auto a, auto p, auto pval, auto fx) {
  if (al_truthy(pval)) {
    return (al_equal(xa_air_opt_loop_def_op(a, fx), "l.val.bits") &&
      al_equal(al_head(xa_air_opt_loop_def_args(a, fx)), al_list(al_sym("var"), p)));
  } else {
    return al_equal(a, al_list(al_sym("var"), p));
  }
}

/// Step c of `(l.add X (i c))` or `(l.add (i c) X)` over the IV value of `p`, or nil (c > 0, below 2^20, a
/// multiple of 8 when p is tagged).
[[nodiscard]] AlVal xa_air_opt_loop_add_step(auto op, auto args, auto p, auto pval, auto fx) {
  const auto c0 = al_if((xa_list_len(args) == int64_t{2}), [&]() { return xa_air_opt_loop_imm(al_nth(int64_t{1}, args)); }, [&]() { return nullptr; });
  const auto c1 = al_if((xa_list_len(args) == int64_t{2}), [&]() { return xa_air_opt_loop_imm(al_nth(int64_t{0}, args)); }, [&]() { return nullptr; });
  const auto c = [&]() -> AlVal {
    if (al_is_int(c0) && al_truthy(xa_air_opt_loop_x_p(al_nth(int64_t{0}, args), p, pval, fx))) {
      return c0;
    } else if (al_is_int(c1) && al_truthy(xa_air_opt_loop_x_p(al_nth(int64_t{1}, args), p, pval, fx))) {
      return c1;
    } else {
      return nullptr;
    }
  }();
  if ((al_equal(op, "l.add") || al_equal(op, "l.add.ovf")) &&
    al_is_int(c) &&
    (c > int64_t{0}) &&
    (c < int64_t{1048576}) &&
    ((!al_truthy(pval)) || ((c & int64_t{7}) == int64_t{0}))) {
    return c;
  } else {
    return nullptr;
  }
}

/// Step of a plain-add latch value `u` of the IV `p`: `(l.add X (i c))`, or `(l.fix.word w)` of one for tagged p.
[[nodiscard]] AlVal xa_air_opt_loop_plain_step(auto u, auto p, auto pval, auto fx) {
  if (!al_truthy(xa_air_opt_licm_var_p(u))) {
    return nullptr;
  } else if (!al_truthy(pval)) {
    if (al_equal(xa_air_opt_loop_def_op(u, fx), "l.add")) {
      return xa_air_opt_loop_add_step("l.add", xa_air_opt_loop_def_args(u, fx), p, nullptr, fx);
    } else {
      return nullptr;
    }
  } else if (al_equal(xa_air_opt_loop_def_op(u, fx), "l.fix.word")) {
    const auto w = al_head(xa_air_opt_loop_def_args(u, fx));
    if (al_equal(xa_air_opt_loop_def_op(w, fx), "l.add")) {
      return xa_air_opt_loop_add_step("l.add", xa_air_opt_loop_def_args(w, fx), p, true, fx);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Step `(c ovf-p slow-rs)` shared by every operand of worklist `ws` (walking non-header body joins of `lp`), each
/// operand a plain step (or, when `pval`, an overflow-merge step) with the same step `c`, or nil.
[[nodiscard]] AlVal xa_air_opt_loop_join_iv(auto ws, auto p, auto pval, auto lp, auto fx, auto c, auto ovf, auto rs, auto seen, int64_t n) {
  if (al_is_null(ws)) {
    if (al_is_int(c)) {
      return al_list(c, ovf, rs);
    } else {
      return nullptr;
    }
  } else if ((n > int64_t{16}) || (!al_truthy(xa_air_opt_licm_var_p(al_head(ws))))) {
    return nullptr;
  } else {
    const auto a = al_head(ws);
    const auto c1 = xa_air_opt_loop_plain_step(a, p, pval, fx);
    const auto ov = al_if((al_is_int(c1) || (!al_truthy(pval))), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_ovf_step(a, lp, p, fx); });
    if (al_is_int(c1) && (al_is_null(c) || al_equal(c, c1))) {
      return xa_air_opt_loop_join_iv(al_tail(ws), p, pval, lp, fx, c1, ovf, rs, seen, n);
    } else if (al_is_pair(ov) && (al_is_null(c) || al_equal(c, al_nth(int64_t{0}, ov)))) {
      return xa_air_opt_loop_join_iv(
        al_tail(ws),
        p,
        pval,
        lp,
        fx,
        al_nth(int64_t{0}, ov),
        true,
        al_append(al_nth(int64_t{1}, ov), rs),
        seen,
        n
      );
    } else if (al_has(seen, al_nth(int64_t{1}, a))) {
      return xa_air_opt_loop_join_iv(al_tail(ws), p, pval, lp, fx, c, ovf, rs, seen, n);
    } else {
      const auto nx = xa_air_opt_loop_join_in_args(a, lp, fx);
      if (al_is_null(nx)) {
        return nullptr;
      } else {
        return xa_air_opt_loop_join_iv(
          al_append(nx, al_tail(ws)),
          p,
          pval,
          lp,
          fx,
          c,
          ovf,
          rs,
          al_put(seen, al_nth(int64_t{1}, a), true),
          al_fx_add(n, int64_t{1})
        );
      }
    }
  }
}

/// Classifies one incoming edge `q -> M` of an overflow-merge latch value: ('fast c flag) for `(l.fix.word w)` of a
/// `l.add.ovf` result, ('slow r flag) when q is reached only from the true arm of `br flag` in block r, else nil.
[[nodiscard]] AlVal xa_air_opt_loop_ovf_edge(auto q, auto mname, auto j, auto lp, auto p, auto fx) {
  const auto blocks = al_at_c<0>(fx);
  const auto al = xa_air_opt_loop_edge_args(al_vec_ref(blocks, q), mname);
  const auto a = al_if((al_eq(al, al_sym("no")) || (j >= xa_list_len(al))), [&]() { return nullptr; }, [&]() { return al_nth(j, al); });
  const auto w = al_if(al_equal(xa_air_opt_loop_def_op(a, fx), "l.fix.word"), [&]() { return al_head(xa_air_opt_loop_def_args(a, fx)); }, [&]() { return nullptr; });
  const auto wi = al_if(al_truthy(xa_air_opt_licm_var_p(w)), [&]() { return xa_air_opt_loop_def(al_nth(int64_t{1}, w), fx); }, [&]() { return nullptr; });
  const auto wds = al_if(al_is_null(wi), [&]() { return nullptr; }, [&]() { return xa_air_inst_dsts(wi); });
  const auto qps = al_get(al_at_c<3>(fx), q);
  if ((!al_is_null(wi)) &&
    (xa_list_len(wds) == int64_t{2}) &&
    al_equal(al_nth(int64_t{0}, al_head(wds)), al_nth(int64_t{1}, w)) &&
    al_is_int(xa_air_opt_loop_add_step(
      xa_air_opt_licm_opstr(xa_air_inst_op(wi)),
      xa_air_inst_args(wi),
      p,
      true,
      fx
    )) &&
    al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(wi)), "l.add.ovf")) {
    return al_list(
      al_sym("fast"),
      xa_air_opt_loop_add_step("l.add.ovf", xa_air_inst_args(wi), p, true, fx),
      al_nth(int64_t{0}, al_nth(int64_t{1}, wds))
    );
  } else if (al_is_pair(qps) &&
    al_is_null(al_tail(qps)) &&
    al_has(al_at_c<1>(lp), al_head(qps)) &&
    (!(al_head(qps) == al_at_c<0>(lp)))) {
    return xa_air_opt_loop_slow_edge(q, al_head(qps), blocks);
  } else {
    return nullptr;
  }
}

/// ('slow r flag) when block r ends in `br flag Q X` whose true arm is block q and false arm another block.
[[nodiscard]] AlVal xa_air_opt_loop_slow_edge(auto q, auto r, auto blocks) {
  const auto term = xa_air_blk_term(al_vec_ref(blocks, r));
  const auto args = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  const auto qn = xa_air_blk_name(al_vec_ref(blocks, q));
  if ((!al_is_null(term)) &&
    al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br") &&
    (xa_list_len(args) == int64_t{3}) &&
    al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, args))) &&
    al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{1}, args))) &&
    al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{2}, args))) &&
    al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, args)), qn) &&
    (!(al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, args)), qn)))) {
    return al_list(al_sym("slow"), r, al_nth(int64_t{1}, al_nth(int64_t{0}, args)));
  } else {
    return nullptr;
  }
}

/// Folds the edge classes of an overflow-merge latch value into (c flag slow-rs), or nil when inconsistent.
[[nodiscard]] AlVal xa_air_opt_loop_ovf_fold(auto qs, auto mname, auto j, auto lp, auto p, auto fx, auto c, auto flag, auto rs) {
  if (al_is_null(qs)) {
    if (al_is_int(c) && (!al_is_null(flag))) {
      return al_list(c, flag, rs);
    } else {
      return nullptr;
    }
  } else {
    const auto e = al_if(al_has(al_at_c<1>(lp), al_head(qs)), [&]() { return xa_air_opt_loop_ovf_edge(al_head(qs), mname, j, lp, p, fx); }, [&]() { return nullptr; });
    if (al_is_null(e)) {
      return nullptr;
    } else if (al_eq(al_nth(int64_t{0}, e), al_sym("fast"))) {
      if ((al_is_null(c) || al_equal(c, al_nth(int64_t{1}, e))) &&
        (al_is_null(flag) || al_equal(flag, al_nth(int64_t{2}, e)))) {
        return xa_air_opt_loop_ovf_fold(
          al_tail(qs),
          mname,
          j,
          lp,
          p,
          fx,
          al_nth(int64_t{1}, e),
          al_nth(int64_t{2}, e),
          rs
        );
      } else {
        return nullptr;
      }
    } else if (al_is_null(flag) || al_equal(flag, al_nth(int64_t{2}, e))) {
      return xa_air_opt_loop_ovf_fold(
        al_tail(qs),
        mname,
        j,
        lp,
        p,
        fx,
        c,
        al_nth(int64_t{2}, e),
        al_cons(al_nth(int64_t{1}, e), rs)
      );
    } else {
      return nullptr;
    }
  }
}

/// Overflow-merge step (c slow-rs) of a tagged latch value `u` that is a body block parameter, or nil.
[[nodiscard]] AlVal xa_air_opt_loop_ovf_step(auto u, auto lp, auto p, auto fx) {
  const auto site = al_if(al_truthy(xa_air_opt_licm_var_p(u)), [&]() { return xa_air_opt_licm_site(al_nth(int64_t{1}, u), al_at_c<2>(fx), al_at_c<0>(fx)); }, [&]() { return nullptr; });
  const auto m = al_if((al_is_pair(site) && al_is_null(al_nth(int64_t{1}, site))), [&]() { return al_nth(int64_t{0}, site); }, [&]() { return nullptr; });
  if (al_is_null(m) || (m == al_at_c<0>(lp)) || (!(al_has(al_at_c<1>(lp), m)))) {
    return nullptr;
  } else {
    const auto mblk = al_vec_ref(al_at_c<0>(fx), m);
    const auto j = xa_air_opt_loop_param_idx(xa_air_blk_params(mblk), al_nth(int64_t{1}, u), int64_t{0});
    const auto r = xa_air_opt_loop_ovf_fold(
      al_get(al_at_c<3>(fx), m),
      xa_air_blk_name(mblk),
      j,
      lp,
      p,
      fx,
      nullptr,
      nullptr,
      nullptr
    );
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return al_list(al_nth(int64_t{0}, r), al_nth(int64_t{2}, r));
    }
  }
}

/// Induction record #(pidx pname pval x l c t-ref e-ref form slow-rs cname inv-p gblk incl k eq) of a canonical loop with
/// a mode-0 header guard (xa-air-opt-loop-iv-x), or nil.
[[nodiscard]] AlVal xa_air_opt_loop_iv(auto lp, auto fx) {
  return xa_air_opt_loop_iv_x(lp, fx, int64_t{0});
}

/// Induction record of loop `lp` under guard mode `gm` (xa-air-opt-loop-guard-sp), or nil. A tagged IV must carry the
/// `fix` fact: its raw bits then never move under a GC, so every `(l.val.bits p)` agrees. inv-p marks an inverted
/// guard (exit on the true arm), gblk is the guard block; an `l.ne`/`l.eq` guard needs a power-of-two step.
[[nodiscard]] AlVal xa_air_opt_loop_iv_x(auto lp, auto fx, int64_t gm) {
  const auto g = xa_air_opt_loop_guard_sp(al_at_c<0>(lp), lp, fx, gm, int64_t{0}, nullptr);
  const auto h = al_at_c<0>(lp);
  const auto hps = xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), h));
  const auto x = al_if(al_is_null(g), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, g); });
  const auto xop = xa_air_opt_loop_def_op(x, fx);
  const auto pv = [&]() -> AlVal {
    if (!al_truthy(xa_air_opt_licm_var_p(x))) {
      return nullptr;
    } else if (al_equal(xop, "l.val.bits")) {
      return al_head(xa_air_opt_loop_def_args(x, fx));
    } else {
      return x;
    }
  }();
  const auto pn = al_if(al_truthy(xa_air_opt_licm_var_p(pv)), [&]() { return al_nth(int64_t{1}, pv); }, [&]() { return nullptr; });
  const auto k = al_if(al_is_null(pn), [&]() { return int64_t{-1}; }, [&]() { return xa_air_opt_loop_param_idx(hps, pn, int64_t{0}); });
  const auto pty = al_if((k < int64_t{0}), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, al_nth(k, hps)); });
  const auto pval = al_equal(pty, "val");
  if ((k < int64_t{0}) ||
    (!(al_truthy(pval) || al_equal(pty, "i64"))) ||
    (al_truthy(pval) &&
      (!(al_equal(xop, "l.val.bits") &&
        al_truthy(xa_air_opt_licm_tag_p(al_nth(int64_t{2}, al_nth(k, hps)), "fix")))))) {
    return nullptr;
  } else {
    const auto u = al_nth(k, al_at_c<6>(lp));
    const auto c1 = xa_air_opt_loop_plain_step(u, pn, pval, fx);
    const auto ov0 = al_if((al_is_int(c1) || (!al_truthy(pval))), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_ovf_step(u, lp, pn, fx); });
    const auto jv = [&]() -> AlVal {
      if (al_is_int(c1) || al_is_pair(ov0) || (gm == int64_t{0})) {
        return nullptr;
      } else {
        const auto as = xa_air_opt_loop_join_in_args(u, lp, fx);
        if (al_is_null(as)) {
          return nullptr;
        } else {
          return xa_air_opt_loop_join_iv(
            as,
            pn,
            pval,
            lp,
            fx,
            nullptr,
            nullptr,
            nullptr,
            AlMap{},
            int64_t{0}
          );
        }
      }
    }();
    const auto c = [&]() -> AlVal {
      if (al_is_int(c1)) {
        return c1;
      } else if (al_is_pair(ov0)) {
        return al_nth(int64_t{0}, ov0);
      } else if (al_is_pair(jv)) {
        return al_nth(int64_t{0}, jv);
      } else {
        return nullptr;
      }
    }();
    const auto ovp = al_or(
      al_is_pair(ov0),
      [&]() -> AlVal {
        return al_and(al_is_pair(jv), [&]() -> AlVal { return al_nth(int64_t{1}, jv); });
      }
    );
    const auto rs = [&]() -> AlVal {
      if (al_is_pair(ov0)) {
        return al_nth(int64_t{1}, ov0);
      } else if (al_is_pair(jv)) {
        return al_nth(int64_t{2}, jv);
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(al_nth(int64_t{9}, g)) &&
      al_is_int(c) &&
      (!((c & al_fx_sub(c, int64_t{1})) == int64_t{0}))) {
      return nullptr;
    } else if (al_is_int(c)) {
      return std::vector<AlVal>{
        k,
        pn,
        pval,
        x,
        al_nth(int64_t{2}, g),
        c,
        al_nth(int64_t{3}, g),
        al_nth(int64_t{4}, g),
        (al_truthy(ovp) ? al_sym("ovf") : al_sym("add")),
        rs,
        al_nth(int64_t{0}, g),
        al_nth(int64_t{5}, g),
        al_nth(int64_t{6}, g),
        al_nth(int64_t{7}, g),
        al_nth(int64_t{8}, g),
        al_nth(int64_t{9}, g),
      };
    } else {
      return nullptr;
    }
  }
}

/// Adds fresh names for the parameters or instruction destinations `ds` to the value map: returns (vmap . taken).
[[nodiscard]] AlVal xa_air_opt_loop_name_vals(auto ds, auto fx, auto vmap, auto taken) {
  if (al_is_null(ds)) {
    return al_cons(vmap, taken);
  } else {
    const auto nn = xa_air_opt_licm_fresh(
      al_nth(int64_t{0}, al_head(ds)),
      "_lc",
      int64_t{0},
      al_at_c<2>(fx),
      taken
    );
    return xa_air_opt_loop_name_vals(
      al_tail(ds),
      fx,
      al_put(vmap, al_nth(int64_t{0}, al_head(ds)), al_list(al_sym("var"), nn)),
      al_put(taken, nn, true)
    );
  }
}

/// Adds fresh names for the destinations of insts[i..n) to the value map: returns (vmap . taken).
[[nodiscard]] AlVal xa_air_opt_loop_name_insts(auto insts, int64_t i, int64_t n, auto fx, auto vmap, auto taken) {
  if (i >= n) {
    return al_cons(vmap, taken);
  } else {
    const auto r = xa_air_opt_loop_name_vals(xa_air_inst_dsts(al_vec_ref(insts, i)), fx, vmap, taken);
    return xa_air_opt_loop_name_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      fx,
      al_head(r),
      al_tail(r)
    );
  }
}

/// Fresh block and value names for a clone of `blks` (block records): returns #(bmap vmap taken).
[[nodiscard]] AlVal xa_air_opt_loop_name_blks(auto blks, auto fx, auto sfx, auto bmap, auto vmap, auto taken) {
  if (al_is_null(blks)) {
    return std::vector<AlVal>{bmap, vmap, taken};
  } else {
    const auto blk = al_head(blks);
    const auto bn = xa_air_opt_loop_fresh_blk(xa_air_blk_name(blk), sfx, int64_t{0}, al_at_c<1>(fx), taken);
    const auto r1 = xa_air_opt_loop_name_vals(xa_air_blk_params(blk), fx, vmap, al_put(taken, bn, true));
    const auto insts = xa_air_blk_insts(blk);
    const auto r2 = xa_air_opt_loop_name_insts(
      insts,
      int64_t{0},
      al_len(insts),
      fx,
      al_head(r1),
      al_tail(r1)
    );
    return xa_air_opt_loop_name_blks(
      al_tail(blks),
      fx,
      sfx,
      al_put(bmap, xa_air_blk_name(blk), bn),
      al_head(r2),
      al_tail(r2)
    );
  }
}

/// Destinations or parameters renamed through the value map.
[[nodiscard]] AlVal xa_air_opt_loop_ren_ds(auto ds, auto vmap, auto acc) {
  if (al_is_null(ds)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(ds);
    return xa_air_opt_loop_ren_ds(
      al_tail(ds),
      vmap,
      al_cons(al_if(al_has(vmap, al_nth(int64_t{0}, d)), [&]() { return al_cons(al_nth(int64_t{1}, al_get(vmap, al_nth(int64_t{0}, d))), al_tail(d)); }, [&]() { return d; }), acc)
    );
  }
}

/// Block parameters renamed through the value map, their `len-of` facts rewritten too.
[[nodiscard]] AlVal xa_air_opt_loop_ren_params(auto ps, auto vmap, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto nn = al_if(al_has(vmap, al_nth(int64_t{0}, p)), [&]() { return al_nth(int64_t{1}, al_get(vmap, al_nth(int64_t{0}, p))); }, [&]() { return al_nth(int64_t{0}, p); });
    return xa_air_opt_loop_ren_params(
      al_tail(ps),
      vmap,
      al_cons([&]() -> AlVal {
        if (al_is_pair(al_tail(al_tail(p)))) {
          return al_list(
            nn,
            al_nth(int64_t{1}, p),
            xa_air_opt_subst_facts(al_nth(int64_t{2}, p), vmap, nullptr)
          );
        } else {
          return al_cons(nn, al_tail(p));
        }
      }(), acc)
    );
  }
}

/// Instructions of a cloned block: operands substituted and destinations renamed.
[[nodiscard]] AlVal xa_air_opt_loop_ren_insts(auto insts, int64_t i, int64_t n, auto vmap, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = xa_air_opt_subst_inst(al_vec_ref(insts, i), vmap);
    return xa_air_opt_loop_ren_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      vmap,
      al_cons(xa_air_mk_inst(
        xa_air_opt_loop_ren_ds(xa_air_inst_dsts(ins), vmap, nullptr),
        xa_air_inst_op(ins),
        xa_air_inst_args(ins),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      ), acc)
    );
  }
}

/// Clone of one block under (bmap vmap): renamed parameters, instructions, edge arguments and in-loop targets.
[[nodiscard]] AlVal xa_air_opt_loop_clone_blk(auto blk, auto bmap, auto vmap) {
  const auto insts = xa_air_blk_insts(blk);
  return xa_air_mk_blk(
    int64_t{-1},
    al_get(bmap, xa_air_blk_name(blk)),
    xa_air_opt_loop_ren_params(xa_air_blk_params(blk), vmap, nullptr),
    xa_air_opt_loop_ren_insts(insts, int64_t{0}, al_len(insts), vmap, nullptr),
    xa_air_opt_loop_rt_term(
      xa_air_opt_subst_term(xa_air_blk_term(blk), vmap),
      bmap,
      nullptr,
      nullptr
    ),
    xa_air_blk_attrs(blk)
  );
}

/// Clones the blocks `blks`: returns #(new-blocks bmap vmap taken), new blocks in the order of `blks`.
[[nodiscard]] AlVal xa_air_opt_loop_clone(auto blks, auto fx, auto sfx, auto taken) {
  const auto nm = xa_air_opt_loop_name_blks(blks, fx, sfx, AlMap{}, AlMap{}, taken);
  return std::vector<AlVal>{
    xa_air_opt_loop_clone_list(blks, al_at_c<0>(nm), al_at_c<1>(nm), nullptr),
    al_at_c<0>(nm),
    al_at_c<1>(nm),
    al_at_c<2>(nm),
  };
}

/// Tail-recursive list loop of xa-air-opt-loop-clone.
[[nodiscard]] AlVal xa_air_opt_loop_clone_list(auto blks, auto bmap, auto vmap, auto acc) {
  if (al_is_null(blks)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_loop_clone_list(
      al_tail(blks),
      bmap,
      vmap,
      al_cons(xa_air_opt_loop_clone_blk(al_head(blks), bmap, vmap), acc)
    );
  }
}

/// Current block records of `bids` from the working replacement map `rm` (falling back to the original blocks).
[[nodiscard]] AlVal xa_air_opt_loop_cur_blks(auto bids, auto rm, auto blocks, auto acc) {
  if (al_is_null(bids)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_loop_cur_blks(
      al_tail(bids),
      rm,
      blocks,
      al_cons(al_if(al_has(rm, al_head(bids)), [&]() { return al_get(rm, al_head(bids)); }, [&]() { return al_vec_ref(blocks, al_head(bids)); }), acc)
    );
  }
}

/// Replaces, in a block list, the block named `name` by the block record `nblk`.
[[nodiscard]] AlVal xa_air_opt_loop_replace_named(auto blks, auto name, auto nblk, auto acc) {
  if (al_is_null(blks)) {
    return al_reverse(acc);
  } else if (al_equal(xa_air_blk_name(al_head(blks)), name)) {
    return xa_air_opt_loop_replace_named(al_tail(blks), name, nblk, al_cons(nblk, acc));
  } else {
    return xa_air_opt_loop_replace_named(al_tail(blks), name, nblk, al_cons(al_head(blks), acc));
  }
}

/// Block named `name` in a block list, or nil.
[[nodiscard]] AlVal xa_air_opt_loop_find_named(auto blks, auto name) {
  if (al_is_null(blks)) {
    return nullptr;
  } else if (al_equal(xa_air_blk_name(al_head(blks)), name)) {
    return al_head(blks);
  } else {
    return xa_air_opt_loop_find_named(al_tail(blks), name);
  }
}

/// Dispatch skeleton #(dname dparams am taken): fresh copies of the header parameters (facts kept) mapping each header
/// parameter name to its copy.
[[nodiscard]] AlVal xa_air_opt_loop_disp(auto lp, auto fx, auto taken) {
  const auto hps = xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp)));
  const auto dn = xa_air_opt_loop_fresh_blk(al_at_c<5>(lp), "_lvd", int64_t{0}, al_at_c<1>(fx), taken);
  const auto r = xa_air_opt_loop_name_vals(hps, fx, AlMap{}, al_put(taken, dn, true));
  const auto dps = xa_air_opt_loop_ren_params(hps, al_head(r), nullptr);
  return std::vector<AlVal>{
    dn,
    dps,
    xa_air_opt_loop_am_from(hps, xa_air_opt_loop_param_vars(dps, nullptr), AlMap{}),
    al_tail(r),
  };
}

/// New function from the original blocks with replacements `rm` (id -> block) and appended blocks `extra`; the
/// preheader's edge to the header is redirected to the block named `dname`.
[[nodiscard]] AlVal xa_air_opt_loop_assemble(auto fn, auto fx, auto lp, auto rm, auto extra, auto dname) {
  const auto pre = al_at_c<4>(lp);
  const auto pblk = al_if(al_has(rm, pre), [&]() { return al_get(rm, pre); }, [&]() { return al_vec_ref(al_at_c<0>(fx), pre); });
  const auto rm2 = al_put(rm, pre, xa_air_opt_loop_retarget(pblk, al_put(AlMap{}, al_at_c<5>(lp), dname), nullptr, nullptr));
  return xa_air_opt_rebuild_fn(
    fn,
    xa_air_list_to_vec(
      xa_air_opt_loop_blk_list(
        al_at_c<0>(fx),
        int64_t{0},
        al_len(al_at_c<0>(fx)),
        rm2,
        extra,
        nullptr
      )
    )
  );
}

/// Tail-recursive block list builder of xa-air-opt-loop-assemble.
[[nodiscard]] AlVal xa_air_opt_loop_blk_list(auto blocks, int64_t i, int64_t n, auto rm, auto extra, auto acc) {
  if (i >= n) {
    return xa_rev_prepend(acc, extra);
  } else {
    return xa_air_opt_loop_blk_list(
      blocks,
      al_fx_add(i, int64_t{1}),
      n,
      rm,
      extra,
      al_cons(al_if(al_has(rm, i), [&]() { return al_get(rm, i); }, [&]() { return al_vec_ref(blocks, i); }), acc)
    );
  }
}

/// Dispatch block from a skeleton, the materialization state's instructions and a terminator.
[[nodiscard]] AlVal xa_air_opt_loop_disp_blk(auto dk, auto ms, auto term) {
  return xa_air_mk_blk(
    int64_t{-1},
    al_at_c<0>(dk),
    al_at_c<1>(dk),
    xa_air_list_to_vec(al_reverse(al_at_c<0>(ms))),
    term,
    nullptr
  );
}

/// Entry IV value B0 at the dispatch block: the raw bits of the entry operand of a tagged IV, the operand otherwise.
[[nodiscard]] AlVal xa_air_opt_loop_b0(auto iv, auto dk, auto ms, auto fx) {
  const auto a0 = al_get(al_at_c<2>(dk), al_at_c<1>(iv));
  if (al_truthy(al_at_c<2>(iv))) {
    return xa_air_opt_loop_emit(ms, "lv_b0", "i64", "l.val.bits", al_list(a0), fx);
  } else {
    return al_cons(a0, ms);
  }
}

/// Conjunction of `b1` operands as one `b1` value: zero-extended, and-ed (xa-air-opt-loop-fold), compared with 0.
/// Returns (operand . state).
[[nodiscard]] AlVal xa_air_opt_loop_all(auto cs, auto ms, auto fx) {
  if (al_is_null(al_tail(cs))) {
    return al_cons(al_head(cs), ms);
  } else {
    const auto a = xa_air_opt_loop_fold("l.and", cs, ms, fx);
    return xa_air_opt_loop_emit(
      al_tail(a),
      "lv_ok",
      "b1",
      "l.ne",
      al_list(al_head(a), al_list(al_sym("imm-i"), int64_t{0})),
      fx
    );
  }
}

/// Bitwise `op` (`l.and` or `l.or`) of the zero-extended `b1` operands `cs` (duplicates once) as one `i64` operand, each
/// extension and fold step placed right after the instruction of state `ms` that defines its operand (operands defined
/// outside `ms` fold first). Every flag of a dispatch then dies where it is made instead of all of them staying live,
/// and spilled, until one chain at the end; the value is the same (`and` / `or` are associative, commutative and
/// idempotent). Returns (operand . state).
[[nodiscard]] AlVal xa_air_opt_loop_fold(auto op, auto cs, auto ms, auto fx) {
  const auto defs = xa_air_opt_loop_fold_defs(al_at_c<0>(ms), AlMap{});
  const auto s0 = xa_air_opt_loop_fold_outs(
    op,
    cs,
    defs,
    AlMap{},
    al_cons(nullptr, std::vector<AlVal>{nullptr, al_at_c<1>(ms), al_at_c<2>(ms)}),
    fx
  );
  return xa_air_opt_loop_fold_walk(
    op,
    al_reverse(al_at_c<0>(ms)),
    xa_air_opt_loop_fold_pend(cs, defs, AlMap{}),
    al_head(s0),
    al_tail(s0),
    fx
  );
}

/// Map of every destination name of the instructions `insts`.
[[nodiscard]] AlVal xa_air_opt_loop_fold_defs(auto insts, auto m) {
  if (al_is_null(insts)) {
    return m;
  } else {
    return xa_air_opt_loop_fold_defs(
      al_tail(insts),
      xa_air_opt_loop_fold_ds(xa_air_inst_dsts(al_head(insts)), m)
    );
  }
}

/// The map `m` with the names of destinations `ds` added.
[[nodiscard]] AlVal xa_air_opt_loop_fold_ds(auto ds, auto m) {
  if (al_is_null(ds)) {
    return m;
  } else {
    return xa_air_opt_loop_fold_ds(al_tail(ds), al_put(m, al_nth(int64_t{0}, al_head(ds)), true));
  }
}

/// Map of the variable operands of `cs` that `defs` defines (folded during the walk).
[[nodiscard]] AlVal xa_air_opt_loop_fold_pend(auto cs, auto defs, auto m) {
  if (al_is_null(cs)) {
    return m;
  } else if (al_truthy(xa_air_opt_licm_var_p(al_head(cs))) &&
    al_has(defs, al_nth(int64_t{1}, al_head(cs)))) {
    return xa_air_opt_loop_fold_pend(
      al_tail(cs),
      defs,
      al_put(m, al_nth(int64_t{1}, al_head(cs)), true)
    );
  } else {
    return xa_air_opt_loop_fold_pend(al_tail(cs), defs, m);
  }
}

/// Folds the operands of `cs` that `defs` does not define (each distinct one once, `seen` by text) into the pair
/// (acc . state), acc nil before the first. Returns the pair.
[[nodiscard]] AlVal xa_air_opt_loop_fold_outs(auto op, auto cs, auto defs, auto seen, auto s, auto fx) {
  if (al_is_null(cs)) {
    return s;
  } else if (al_has(seen, al_str(al_head(cs))) ||
    (al_truthy(xa_air_opt_licm_var_p(al_head(cs))) &&
      al_has(defs, al_nth(int64_t{1}, al_head(cs))))) {
    return xa_air_opt_loop_fold_outs(op, al_tail(cs), defs, seen, s, fx);
  } else {
    return xa_air_opt_loop_fold_outs(
      op,
      al_tail(cs),
      defs,
      al_put(seen, al_str(al_head(cs)), true),
      xa_air_opt_loop_fold_one(op, al_head(cs), al_head(s), al_tail(s), fx),
      fx
    );
  }
}

/// Zero-extension of `c` folded into `acc` (nil: the extension itself becomes the accumulator). Returns (acc . state).
[[nodiscard]] AlVal xa_air_opt_loop_fold_one(auto op, auto c, auto acc, auto ms, auto fx) {
  const auto z = xa_air_opt_loop_emit(
    ms,
    "lv_z",
    "i64",
    "l.zext",
    al_list(al_list(al_sym("imm-type"), "i64"), c),
    fx
  );
  if (al_is_null(acc)) {
    return z;
  } else {
    return xa_air_opt_loop_emit(
      al_tail(z),
      (al_equal(op, "l.and") ? "lv_a" : "lv_or"),
      "i64",
      op,
      al_list(acc, al_head(z)),
      fx
    );
  }
}

/// Forward walk of xa-air-opt-loop-fold over the instructions `insts` in order: each is re-emitted, then every pending
/// flag among its destinations is folded once. Returns (acc . state).
[[nodiscard]] AlVal xa_air_opt_loop_fold_walk(auto op, auto insts, auto pend, auto acc, auto ms, auto fx) {
  if (al_is_null(insts)) {
    return al_cons(acc, ms);
  } else {
    const auto r = xa_air_opt_loop_fold_dsts(
      op,
      xa_air_inst_dsts(al_head(insts)),
      pend,
      acc,
      std::vector<AlVal>{
        al_cons(al_head(insts), al_at_c<0>(ms)),
        al_at_c<1>(ms),
        al_at_c<2>(ms),
      },
      fx
    );
    return xa_air_opt_loop_fold_walk(
      op,
      al_tail(insts),
      al_at_c<0>(r),
      al_at_c<1>(r),
      al_at_c<2>(r),
      fx
    );
  }
}

/// Folds the pending flags among destinations `ds` (removing them from `pend`): returns #(pend acc state).
[[nodiscard]] AlVal xa_air_opt_loop_fold_dsts(auto op, auto ds, auto pend, auto acc, auto ms, auto fx) {
  if (al_is_null(ds)) {
    return std::vector<AlVal>{pend, acc, ms};
  } else if (al_has(pend, al_nth(int64_t{0}, al_head(ds)))) {
    const auto f = xa_air_opt_loop_fold_one(
      op,
      al_list(al_sym("var"), al_nth(int64_t{0}, al_head(ds))),
      acc,
      ms,
      fx
    );
    return xa_air_opt_loop_fold_dsts(
      op,
      al_tail(ds),
      al_del(pend, al_nth(int64_t{0}, al_head(ds))),
      al_head(f),
      al_tail(f),
      fx
    );
  } else {
    return xa_air_opt_loop_fold_dsts(op, al_tail(ds), pend, acc, ms, fx);
  }
}

/// True when every latch block in `latches` passes `(var pname)` unchanged at parameter index `k` of header `hname`.
[[nodiscard]] AlVal xa_air_opt_loop_all_latches_inv_p(auto latches, auto hname, auto pname, int64_t k, auto blocks) {
  if (al_is_null(latches)) {
    return true;
  } else {
    const auto al = xa_air_opt_loop_edge_args(al_vec_ref(blocks, al_head(latches)), hname);
    if ((!(al_eq(al, al_sym("no")))) &&
      (k < xa_list_len(al)) &&
      al_equal(al_nth(k, al), al_list(al_sym("var"), pname))) {
      return xa_air_opt_loop_all_latches_inv_p(al_tail(latches), hname, pname, k, blocks);
    } else {
      return nullptr;
    }
  }
}

/// Common variable name passed at parameter index `k` by all outside predecessors `outs` into `hname`, or nil.
[[nodiscard]] AlVal xa_air_opt_loop_outs_same_var(auto outs, auto hname, int64_t k, auto blocks, auto cur) {
  if (al_is_null(outs)) {
    return cur;
  } else {
    const auto al = xa_air_opt_loop_edge_args(al_vec_ref(blocks, al_head(outs)), hname);
    const auto a = al_if(((!(al_eq(al, al_sym("no")))) && (k < xa_list_len(al))), [&]() { return al_nth(k, al); }, [&]() { return nullptr; });
    if (al_truthy(xa_air_opt_licm_var_p(a)) &&
      (al_is_null(cur) || al_equal(cur, al_nth(int64_t{1}, a)))) {
      return xa_air_opt_loop_outs_same_var(al_tail(outs), hname, k, blocks, al_nth(int64_t{1}, a));
    } else {
      return nullptr;
    }
  }
}

/// True when fact `f` is already present in `facts`.
[[nodiscard]] AlVal xa_air_opt_loop_fact_mem_p(auto f, auto facts) {
  if (al_is_null(facts)) {
    return nullptr;
  } else if (al_equal(al_head(facts), f)) {
    return true;
  } else {
    return xa_air_opt_loop_fact_mem_p(f, al_tail(facts));
  }
}

/// Merges propagatable facts (`fix`, `kind`, and dominating `len-of`) from `src-facts` into `dst-facts`.
[[nodiscard]] AlVal xa_air_opt_loop_merge_facts(auto src_facts, auto dst_facts, auto pty, auto h, auto fx, auto changed) {
  if (al_is_null(src_facts)) {
    return al_cons(dst_facts, changed);
  } else {
    const auto f = al_head(src_facts);
    const auto ok = [&]() -> AlVal {
      if (al_truthy(xa_air_opt_loop_fact_mem_p(f, dst_facts))) {
        return nullptr;
      } else if (al_equal(pty, "val") && al_equal(al_str(f), "fix")) {
        return true;
      } else if (al_equal(pty, "val") && al_is_pair(f) && al_equal(al_str(al_head(f)), "kind")) {
        return true;
      } else if (al_equal(pty, "i64") &&
        al_is_pair(f) &&
        al_equal(al_str(al_head(f)), "len-of") &&
        al_is_pair(al_tail(f))) {
        const auto vb = xa_air_opt_loop_dblk(al_nth(int64_t{1}, f), fx);
        return al_and(al_is_int(vb), [&]() -> AlVal { return xa_air_v_dom_p(vb, h, al_at_c<5>(fx)); });
      } else {
        return nullptr;
      }
    }();
    return xa_air_opt_loop_merge_facts(
      al_tail(src_facts),
      al_if(al_truthy(ok), [&]() { return al_cons(f, dst_facts); }, [&]() { return dst_facts; }),
      pty,
      h,
      fx,
      al_or(changed, [&]() -> AlVal { return ok; })
    );
  }
}

/// Propagates invariant facts into the parameters of one loop header `h`: returns (new-params extra-fm changed-p).
[[nodiscard]] AlVal xa_air_opt_loop_prop_params(auto ps, int64_t k, auto h, auto hname, auto latches, auto outs, auto fx, auto fm, auto acc, auto changed) {
  if (al_is_null(ps)) {
    return al_list(al_reverse(acc), fm, changed);
  } else {
    const auto p = al_head(ps);
    const auto pn = al_nth(int64_t{0}, p);
    const auto pty = al_nth(int64_t{1}, p);
    const auto pfs = al_if(al_is_pair(al_tail(al_tail(p))), [&]() { return al_nth(int64_t{2}, p); }, [&]() { return nullptr; });
    const auto src = [&]() -> AlVal {
      if ((al_equal(pty, "val") || al_equal(pty, "i64")) &&
        al_truthy(xa_air_opt_loop_all_latches_inv_p(latches, hname, pn, k, al_at_c<0>(fx)))) {
        return xa_air_opt_loop_outs_same_var(outs, hname, k, al_at_c<0>(fx), nullptr);
      } else {
        return nullptr;
      }
    }();
    const auto sfs = [&]() -> AlVal {
      if (al_is_null(src)) {
        return nullptr;
      } else if (al_has(fm, src)) {
        return al_get(fm, src);
      } else {
        return xa_air_opt_licm_facts_of(src, al_at_c<2>(fx));
      }
    }();
    const auto mg = al_if(al_is_null(sfs), [&]() { return al_cons(pfs, nullptr); }, [&]() { return xa_air_opt_loop_merge_facts(sfs, pfs, pty, h, fx, nullptr); });
    const auto np = al_if(al_truthy(al_tail(mg)), [&]() { return al_list(pn, pty, al_head(mg)); }, [&]() { return p; });
    const auto fm2 = al_if(al_truthy(al_tail(mg)), [&]() { return al_put(fm, pn, al_head(mg)); }, [&]() { return fm; });
    return xa_air_opt_loop_prop_params(
      al_tail(ps),
      al_fx_add(k, int64_t{1}),
      h,
      hname,
      latches,
      outs,
      fx,
      fm2,
      al_cons(np, acc),
      al_or(changed, [&]() -> AlVal { return al_tail(mg); })
    );
  }
}

/// Walks RPO headers (outer before inner) propagating invariant `kind`, `fix` and `len-of` facts across nested loops.
[[nodiscard]] AlVal xa_air_opt_loop_prop_hdrs(auto rpo, auto fx, auto rm, auto fm, auto changed) {
  if (al_is_null(rpo)) {
    return al_cons(rm, changed);
  } else {
    const auto h = al_head(rpo);
    if (!(al_has(al_at_c<6>(fx), h))) {
      return xa_air_opt_loop_prop_hdrs(al_tail(rpo), fx, rm, fm, changed);
    } else {
      const auto blocks = al_at_c<0>(fx);
      const auto latches = al_get(al_at_c<6>(fx), h);
      const auto body = xa_air_opt_licm_body_wl(
        latches,
        al_put(AlMap{}, h, true),
        al_at_c<3>(fx),
        al_at_c<7>(fx)
      );
      const auto outs = xa_air_opt_licm_outside_preds(al_get(al_at_c<3>(fx), h), body, nullptr);
      const auto hblk = al_vec_ref(blocks, h);
      const auto res = [&]() -> AlVal {
        if (al_is_null(outs)) {
          return nullptr;
        } else {
          return xa_air_opt_loop_prop_params(
            xa_air_blk_params(hblk),
            int64_t{0},
            h,
            xa_air_blk_name(hblk),
            latches,
            outs,
            fx,
            fm,
            nullptr,
            nullptr
          );
        }
      }();
      if ((!al_is_null(res)) && al_truthy(al_nth(int64_t{2}, res))) {
        const auto h2 = xa_air_mk_blk(
          h,
          xa_air_blk_name(hblk),
          al_nth(int64_t{0}, res),
          xa_air_blk_insts(hblk),
          xa_air_blk_term(hblk),
          xa_air_blk_attrs(hblk)
        );
        return xa_air_opt_loop_prop_hdrs(
          al_tail(rpo),
          fx,
          al_put(rm, h, h2),
          al_nth(int64_t{1}, res),
          true
        );
      } else {
        return xa_air_opt_loop_prop_hdrs(
          al_tail(rpo),
          fx,
          rm,
          al_if(al_is_null(res), [&]() { return fm; }, [&]() { return al_nth(int64_t{1}, res); }),
          changed
        );
      }
    }
  }
}

/// Propagates invariant vector/string `kind`, `fix`, and dominating `len-of` facts across the nested loop headers of
/// `fn`, given its already built (non-nil) function context `fx`.
[[nodiscard]] AlVal xa_air_opt_loop_prop_facts_fx(auto fn, auto fx) {
  const auto r = xa_air_opt_loop_prop_hdrs(al_at_c<4>(fx), fx, AlMap{}, AlMap{}, nullptr);
  if (!al_truthy(al_tail(r))) {
    return fn;
  } else {
    return xa_air_opt_opt_rebuild_or_noop(fn, fx, al_head(r));
  }
}

/// Rebuilds `fn` from `fx` with replaced blocks `rm`.
[[nodiscard]] AlVal xa_air_opt_opt_rebuild_or_noop(auto fn, auto fx, auto rm) {
  return xa_air_opt_rebuild_fn(
    fn,
    xa_air_list_to_vec(
      xa_air_opt_loop_blk_list(
        al_at_c<0>(fx),
        int64_t{0},
        al_len(al_at_c<0>(fx)),
        rm,
        nullptr,
        nullptr
      )
    )
  );
}

/// True when operand `a` is the untagged IV `u`: `(l.sar X 3)` for a tagged IV, `(var pn)` otherwise.
[[nodiscard]] AlVal xa_air_opt_loop_u_p(auto a, auto pn, auto pval, auto fx) {
  if (al_truthy(pval)) {
    return al_and(
      al_equal(xa_air_opt_loop_def_op(a, fx), "l.sar"),
      [&]() -> AlVal {
        return al_and(
          al_equal(al_nth(int64_t{1}, xa_air_opt_loop_def_args(a, fx)), al_list(al_sym("imm-i"), int64_t{3})),
          [&]() -> AlVal {
            return xa_air_opt_loop_x_p(al_nth(int64_t{0}, xa_air_opt_loop_def_args(a, fx)), pn, true, fx);
          }
        );
      }
    );
  } else {
    return al_equal(a, al_list(al_sym("var"), pn));
  }
}

/// True when operand `k` is a loop-invariant `i64` constant or variable.
[[nodiscard]] AlVal xa_air_opt_loop_inv_i64_p(auto k, auto lp, auto fx) {
  return al_or(
    al_is_int(xa_air_opt_loop_imm(k)),
    [&]() -> AlVal {
      return al_and(
        xa_air_opt_licm_var_p(k),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_air_opt_licm_type_of(al_nth(int64_t{1}, k), al_at_c<2>(fx)), "i64"),
            [&]() -> AlVal {
              return xa_air_opt_loop_inv_p(k, lp, fx);
            }
          );
        }
      );
    }
  );
}

/// Linear form (s S ts c), S dropped when s = 0, or nil past the small ranges the dispatch assumes (|s|, |k| <= 2^20,
/// |c| <= 2^32, at most 4 terms).
[[nodiscard]] AlVal xa_air_opt_loop_lin_mk(int64_t s, auto sv, auto ts, int64_t c) {
  if ((s > int64_t{1048576}) ||
    (s < int64_t{-1048576}) ||
    (c > int64_t{4294967296LL}) ||
    (c < int64_t{-4294967296LL}) ||
    (xa_list_len(ts) > int64_t{4}) ||
    (!al_truthy(xa_air_opt_loop_lin_small_p(ts)))) {
    return nullptr;
  } else {
    return al_list(
      s,
      al_if((s == int64_t{0}), [&]() { return nullptr; }, [&]() { return sv; }),
      ts,
      c
    );
  }
}

/// True when every term coefficient of `ts` lies in -2^20..2^20.
[[nodiscard]] AlVal xa_air_opt_loop_lin_small_p(auto ts) {
  if (al_is_null(ts)) {
    return true;
  } else if ((al_head(al_head(ts)) > int64_t{1048576}) || (al_head(al_head(ts)) < int64_t{-1048576})) {
    return nullptr;
  } else {
    return xa_air_opt_loop_lin_small_p(al_tail(ts));
  }
}

/// Term list `ts` with `(k . a)` added: k joins the coefficient of an equal operand (a zero sum drops the term).
[[nodiscard]] AlVal xa_air_opt_loop_lin_t1(auto ts, int64_t k, auto a, auto acc) {
  if (al_is_null(ts)) {
    if (k == int64_t{0}) {
      return al_reverse(acc);
    } else {
      return al_reverse(al_cons(al_cons(k, a), acc));
    }
  } else if (al_equal(al_tail(al_head(ts)), a)) {
    return xa_rev_prepend(
      acc,
      al_if((al_fx_add(k, al_head(al_head(ts))) == int64_t{0}), [&]() { return al_tail(ts); }, [&]() { return al_cons(al_cons(al_fx_add(k, al_head(al_head(ts))), a), al_tail(ts)); })
    );
  } else {
    return xa_air_opt_loop_lin_t1(al_tail(ts), k, a, al_cons(al_head(ts), acc));
  }
}

/// Term list `ts` plus every term of `us` scaled by `k`.
[[nodiscard]] AlVal xa_air_opt_loop_lin_ts(auto ts, auto us, int64_t k) {
  if (al_is_null(us)) {
    return ts;
  } else {
    return xa_air_opt_loop_lin_ts(
      xa_air_opt_loop_lin_t1(
        ts,
        al_fx_mul(k, al_head(al_head(us))),
        al_tail(al_head(us)),
        nullptr
      ),
      al_tail(us),
      k
    );
  }
}

/// Linear form l1 + k*l2 (|k| at most 2^20), or nil when either is nil or both scale the base by different strides.
[[nodiscard]] AlVal xa_air_opt_loop_lin_add(auto l1, auto l2, int64_t k) {
  if (al_is_null(l1) ||
    al_is_null(l2) ||
    ((!(al_nth(int64_t{0}, l1) == int64_t{0})) &&
      (!(al_nth(int64_t{0}, l2) == int64_t{0})) &&
      (!(al_equal(al_nth(int64_t{1}, l1), al_nth(int64_t{1}, l2)))))) {
    return nullptr;
  } else {
    return xa_air_opt_loop_lin_mk(
      al_fx_add(al_nth(int64_t{0}, l1), al_fx_mul(k, al_nth(int64_t{0}, l2))),
      al_if((al_nth(int64_t{0}, l1) == int64_t{0}), [&]() { return al_nth(int64_t{1}, l2); }, [&]() { return al_nth(int64_t{1}, l1); }),
      xa_air_opt_loop_lin_ts(al_nth(int64_t{2}, l1), al_nth(int64_t{2}, l2), k),
      al_fx_add(al_nth(int64_t{3}, l1), al_fx_mul(k, al_nth(int64_t{3}, l2)))
    );
  }
}

/// Form (s y nil 0) when `l` is a pure multiple (s nil nil 0) of the base and `y` an invariant `i64` operand, else nil.
[[nodiscard]] AlVal xa_air_opt_loop_lin_str(auto l, auto y, auto lp, auto fx) {
  if (al_is_pair(l) &&
    (!(al_nth(int64_t{0}, l) == int64_t{0})) &&
    al_is_null(al_nth(int64_t{1}, l)) &&
    al_is_null(al_nth(int64_t{2}, l)) &&
    (al_nth(int64_t{3}, l) == int64_t{0}) &&
    al_truthy(xa_air_opt_loop_inv_i64_p(y, lp, fx))) {
    return al_list(al_nth(int64_t{0}, l), y, nullptr, int64_t{0});
  } else {
    return nullptr;
  }
}

/// Linear form (s S ts c) of `i64` operand `a` over IV base B (`b` 'u: untagged, 'x: raw tagged bits): s*B (times the
/// invariant stride S) + sum of k*t over the invariant terms (k . t) of ts + c, through sums, differences, shifts,
/// disjoint-bit `l.or`, and constant multiples, and a pure multiple of B times one invariant operand; else nil.
[[nodiscard]] AlVal xa_air_opt_loop_lin(auto a, auto b, auto lp, auto iv, auto fx, int64_t d) {
  const auto op = xa_air_opt_loop_def_op(a, fx);
  const auto args = xa_air_opt_loop_def_args(a, fx);
  const auto x = al_nth(int64_t{0}, args);
  const auto y = al_nth(int64_t{1}, args);
  const auto ky = xa_air_opt_loop_imm(y);
  const auto kx = xa_air_opt_loop_imm(x);
  const auto ka = xa_air_opt_loop_imm(a);
  if (al_is_int(ka)) {
    return xa_air_opt_loop_lin_mk(int64_t{0}, nullptr, nullptr, ka);
  } else if (al_truthy(al_if(al_eq(b, al_sym("u")), [&]() { return xa_air_opt_loop_u_p(a, al_at_c<1>(iv), al_at_c<2>(iv), fx); }, [&]() { return xa_air_opt_loop_x_p(a, al_at_c<1>(iv), true, fx); }))) {
    return al_list(int64_t{1}, nullptr, nullptr, int64_t{0});
  } else if (al_truthy(xa_air_opt_loop_inv_i64_p(a, lp, fx))) {
    return al_list(int64_t{0}, nullptr, al_list(al_cons(int64_t{1}, a)), int64_t{0});
  } else if ((d > int64_t{8}) || (!(xa_list_len(args) == int64_t{2}))) {
    return nullptr;
  } else if (al_equal(op, "l.add") || al_equal(op, "l.sub")) {
    return xa_air_opt_loop_lin_add(
      xa_air_opt_loop_lin1(x, b, lp, iv, fx, d),
      xa_air_opt_loop_lin1(y, b, lp, iv, fx, d),
      (al_equal(op, "l.add") ? int64_t{1} : int64_t{-1})
    );
  } else if (al_equal(op, "l.or") && al_is_int(ky) && al_truthy(xa_air_opt_or_disjoint_p(x, ky, fx))) {
    return xa_air_opt_loop_lin_add(
      xa_air_opt_loop_lin1(x, b, lp, iv, fx, d),
      xa_air_opt_loop_lin_mk(int64_t{0}, nullptr, nullptr, ky),
      int64_t{1}
    );
  } else if (al_equal(op, "l.or") && al_is_int(kx) && al_truthy(xa_air_opt_or_disjoint_p(y, kx, fx))) {
    return xa_air_opt_loop_lin_add(
      xa_air_opt_loop_lin1(y, b, lp, iv, fx, d),
      xa_air_opt_loop_lin_mk(int64_t{0}, nullptr, nullptr, kx),
      int64_t{1}
    );
  } else if (al_equal(op, "l.shl") && al_is_int(ky) && (ky >= int64_t{0}) && (ky <= int64_t{20})) {
    return xa_air_opt_loop_lin_add(
      al_list(int64_t{0}, nullptr, nullptr, int64_t{0}),
      xa_air_opt_loop_lin1(x, b, lp, iv, fx, d),
      al_shl(int64_t{1}, ky)
    );
  } else if (!(al_equal(op, "l.mul"))) {
    return nullptr;
  } else if (al_is_int(ky) && (ky <= int64_t{1048576}) && (ky >= int64_t{-1048576})) {
    return xa_air_opt_loop_lin_add(
      al_list(int64_t{0}, nullptr, nullptr, int64_t{0}),
      xa_air_opt_loop_lin1(x, b, lp, iv, fx, d),
      ky
    );
  } else if (al_is_int(kx) && (kx <= int64_t{1048576}) && (kx >= int64_t{-1048576})) {
    return xa_air_opt_loop_lin_add(
      al_list(int64_t{0}, nullptr, nullptr, int64_t{0}),
      xa_air_opt_loop_lin1(y, b, lp, iv, fx, d),
      kx
    );
  } else {
    const auto s1 = xa_air_opt_loop_lin_str(xa_air_opt_loop_lin1(x, b, lp, iv, fx, d), y, lp, fx);
    if (al_is_null(s1)) {
      return xa_air_opt_loop_lin_str(xa_air_opt_loop_lin1(y, b, lp, iv, fx, d), x, lp, fx);
    } else {
      return s1;
    }
  }
}

/// Linear form (xa-air-opt-loop-lin) of the subexpression `a` one level deeper.
[[nodiscard]] AlVal xa_air_opt_loop_lin1(auto a, auto b, auto lp, auto iv, auto fx, int64_t d) {
  return xa_air_opt_loop_lin(a, b, lp, iv, fx, al_fx_add(d, int64_t{1}));
}

/// Index spec (l base sar) of bounds-check index `i`: its linear form (xa-air-opt-loop-lin) over the untagged IV
/// ('u), or for a tagged IV over its raw bits ('x), inside `(l.sar W 3)` (sar t) or raw (checked against the length
/// shifted left by 3); else nil.
[[nodiscard]] AlVal xa_air_opt_loop_idx(auto i, auto lp, auto iv, auto fx) {
  const auto l = xa_air_opt_loop_lin(i, al_sym("u"), lp, iv, fx, int64_t{0});
  const auto su = al_if(al_truthy(al_at_c<2>(iv)), [&]() { return xa_air_opt_loop_idx_sar_u(i, iv, fx); }, [&]() { return nullptr; });
  const auto sa = xa_air_opt_loop_def_args(i, fx);
  if (!al_is_null(l)) {
    return al_list(l, al_sym("u"), nullptr);
  } else if (!al_is_null(su)) {
    return al_list(su, al_sym("u"), nullptr);
  } else if (!al_truthy(al_at_c<2>(iv))) {
    return nullptr;
  } else if (al_equal(xa_air_opt_loop_def_op(i, fx), "l.sar") &&
    al_equal(al_nth(int64_t{1}, sa), al_list(al_sym("imm-i"), int64_t{3}))) {
    const auto w = xa_air_opt_loop_lin(al_head(sa), al_sym("x"), lp, iv, fx, int64_t{0});
    if (al_is_null(w)) {
      return nullptr;
    } else {
      return al_list(w, al_sym("x"), true);
    }
  } else {
    const auto w = xa_air_opt_loop_lin(i, al_sym("x"), lp, iv, fx, int64_t{0});
    if (al_is_null(w)) {
      return nullptr;
    } else {
      return al_list(w, al_sym("x"), nullptr);
    }
  }
}

/// Bounds check `(bid cname n-opnd spec)` of body block `b`: it ends in `br (l.ult I N) ...` defined in b, with I an
/// index of spec xa-air-opt-loop-idx (not a negative constant, which always wraps from the end) and N an invariant
/// length operand; else nil.
[[nodiscard]] AlVal xa_air_opt_loop_check(auto b, auto lp, auto iv, auto fx) {
  const auto term = xa_air_blk_term(al_vec_ref(al_at_c<0>(fx), b));
  const auto args = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  const auto c = [&]() -> AlVal {
    if ((!al_is_null(term)) &&
      al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br") &&
      (xa_list_len(args) == int64_t{3}) &&
      al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, args)))) {
      return al_nth(int64_t{0}, args);
    } else {
      return nullptr;
    }
  }();
  const auto cop = al_if(((!al_is_null(c)) && al_equal(xa_air_opt_loop_dblk(al_nth(int64_t{1}, c), fx), b)), [&]() { return xa_air_opt_loop_def_op(c, fx); }, [&]() { return ""; });
  const auto ca = al_if((al_equal(cop, "l.ult") || al_equal(cop, "l.ule")), [&]() { return xa_air_opt_loop_def_args(c, fx); }, [&]() { return nullptr; });
  const auto n = al_if(al_is_pair(ca), [&]() { return al_nth(int64_t{1}, ca); }, [&]() { return nullptr; });
  const auto k0 = al_if((al_equal(cop, "l.ule") && al_is_pair(ca)), [&]() { return xa_air_opt_loop_imm(al_nth(int64_t{0}, ca)); }, [&]() { return nullptr; });
  const auto sp = [&]() -> AlVal {
    if (!al_is_pair(ca)) {
      return nullptr;
    } else if (al_equal(cop, "l.ult")) {
      return xa_air_opt_loop_idx(al_nth(int64_t{0}, ca), lp, iv, fx);
    } else if (al_is_int(k0) && (k0 >= int64_t{1}) && (k0 <= int64_t{15})) {
      return al_list(
        al_list(int64_t{0}, nullptr, nullptr, al_fx_sub(k0, int64_t{1})),
        al_sym("u"),
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  const auto n_ok = al_or(
    al_and(
      xa_air_opt_licm_var_p(n),
      [&]() -> AlVal {
        return al_and(
          xa_air_opt_loop_len_opnd_p(
            n,
            lp,
            fx,
            (al_equal(cop, "l.ule") ? int64_t{1} : int64_t{0})
          ),
          [&]() -> AlVal {
            return xa_air_opt_loop_inv_p(n, lp, fx);
          }
        );
      }
    ),
    [&]() -> AlVal {
      return al_and(
        al_equal(cop, "l.ult"),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto kn = xa_air_opt_loop_imm(n);
            return (al_is_int(kn) && (kn > int64_t{0}));
          }();
        }
      );
    }
  );
  if ((!al_is_null(sp)) &&
    al_truthy(n_ok) &&
    ((!(al_nth(int64_t{0}, al_head(sp)) == int64_t{0})) ||
      al_is_pair(al_nth(int64_t{2}, al_head(sp))) ||
      (al_nth(int64_t{3}, al_head(sp)) >= int64_t{0}))) {
    return al_list(b, al_nth(int64_t{1}, c), n, sp);
  } else {
    return nullptr;
  }
}

/// Bounds checks of the non-cold body blocks `bids` past the guard (dominated by its continuing arm, so the IV stays
/// below its limit there), at most 64. Cold negative-index wraparound blocks (e.g. `i + len <u len`) are skipped so
/// they never pollute the fast-path dispatch conjunction.
[[nodiscard]] AlVal xa_air_opt_loop_checks(auto bids, auto lp, auto iv, auto fx, auto acc) {
  if (al_is_null(bids) || (xa_list_len(acc) >= int64_t{64})) {
    return al_reverse(acc);
  } else if ((al_head(bids) == al_at_c<0>(lp)) ||
    al_truthy(xa_air_opt_licm_tag_p(
      xa_air_blk_attrs(al_vec_ref(al_at_c<0>(fx), al_head(bids))),
      "cold"
    )) ||
    (!(al_truthy(xa_air_v_dom_p(
      al_get(al_at_c<1>(fx), al_nth(int64_t{1}, al_at_c<6>(iv))),
      al_head(bids),
      al_at_c<5>(fx)
    ))))) {
    return xa_air_opt_loop_checks(al_tail(bids), lp, iv, fx, acc);
  } else {
    const auto ck = xa_air_opt_loop_check(al_head(bids), lp, iv, fx);
    return xa_air_opt_loop_checks(
      al_tail(bids),
      lp,
      iv,
      fx,
      al_if(al_is_null(ck), [&]() { return acc; }, [&]() { return al_cons(ck, acc); })
    );
  }
}

/// Appends `(= (fresh dty) (op args...))` to the dispatch state #(good bad ms): returns (operand . state).
[[nodiscard]] AlVal xa_air_opt_loop_semit(auto st, auto base, auto dty, auto op, auto args, auto fx) {
  const auto e = xa_air_opt_loop_emit(al_at_c<2>(st), base, dty, op, args, fx);
  return al_cons(al_head(e), std::vector<AlVal>{al_at_c<0>(st), al_at_c<1>(st), al_tail(e)});
}

/// Emits the test `(op a b)` into the dispatch state, its result joining the terms that must hold: returns the state.
[[nodiscard]] AlVal xa_air_opt_loop_good(auto op, auto a, auto b, auto st, auto fx) {
  const auto e = xa_air_opt_loop_semit(st, "lv_c", "b1", op, al_list(a, b), fx);
  return std::vector<AlVal>{
    al_cons(al_head(e), al_at_c<0>(al_tail(e))),
    al_at_c<1>(al_tail(e)),
    al_at_c<2>(al_tail(e)),
  };
}

/// Emits `(op a b)` with its signed-overflow flag (op `l.add.ovf`, `l.sub.ovf` or `l.mul.ovf`), the flag joining the
/// terms that must not hold: returns (result . state). Adding a zero constant emits nothing.
[[nodiscard]] AlVal xa_air_opt_loop_ovf(auto op, auto a, auto b, auto st, auto fx) {
  if (al_equal(op, "l.add.ovf") && al_equal(b, al_list(al_sym("imm-i"), int64_t{0}))) {
    return al_cons(a, st);
  } else {
    const auto e = xa_air_opt_loop_emit2(
      al_at_c<2>(st),
      "lv_r",
      "i64",
      "lv_o",
      "b1",
      op,
      al_list(a, b),
      fx
    );
    return al_cons(al_nth(int64_t{0}, e), std::vector<AlVal>{
      al_at_c<0>(st),
      al_cons(al_nth(int64_t{1}, e), al_at_c<1>(st)),
      al_nth(int64_t{2}, e),
    });
  }
}

/// Adds one term holding when no overflow flag of the state's `bad` list is set: returns the state (nil stays nil).
[[nodiscard]] AlVal xa_air_opt_loop_nobad(auto st, auto fx) {
  if (al_is_null(st) || al_is_null(al_at_c<1>(st))) {
    return st;
  } else {
    const auto o = xa_air_opt_loop_fold("l.or", al_at_c<1>(st), al_at_c<2>(st), fx);
    const auto e = xa_air_opt_loop_emit(
      al_tail(o),
      "lv_nov",
      "b1",
      "l.eq",
      al_list(al_head(o), al_list(al_sym("imm-i"), int64_t{0})),
      fx
    );
    return std::vector<AlVal>{al_cons(al_head(e), al_at_c<0>(st)), nullptr, al_tail(e)};
  }
}

/// Effective exclusive IV limit L': L, else L - k (+ 1 when inclusive), wrapping for the short-trip test; with `ck` it
/// and L + c are redone overflow-checked, so `X + k` never wraps below L' + c. A constant L' is folded only inside the
/// fixnum range the compiler computes in. Returns (limit . state), or nil for a BigInt L or an out-of-range constant.
[[nodiscard]] AlVal xa_air_opt_loop_leff(auto iv, auto l, auto st, auto fx, auto ck) {
  const auto k = al_at_c<14>(iv);
  const auto incl = al_at_c<13>(iv);
  const auto lv = xa_air_opt_loop_imm(l);
  if ((k == int64_t{0}) && (!al_truthy(incl))) {
    return al_cons(l, st);
  } else if (al_is_int(lv)) {
    if ((lv < al_fx_add(int64_t{-1152921504606846976LL}, k)) ||
      (al_truthy(incl) && (k == int64_t{0}) && (lv == int64_t{1152921504606846975LL}))) {
      return nullptr;
    } else {
      return al_cons(al_list(
        al_sym("imm-i"),
        al_fx_add(al_fx_sub(lv, k), (al_truthy(incl) ? int64_t{1} : int64_t{0}))
      ), st);
    }
  } else if (!al_truthy(xa_air_opt_licm_var_p(l))) {
    return nullptr;
  } else {
    const auto lk = al_if((k == int64_t{0}), [&]() { return al_cons(l, st); }, [&]() { return xa_air_opt_loop_op2(ck, "l.sub", l, al_list(al_sym("imm-i"), k), st, fx); });
    const auto li = [&]() -> AlVal {
      if (al_truthy(incl)) {
        return xa_air_opt_loop_op2(
          ck,
          "l.add",
          al_head(lk),
          al_list(al_sym("imm-i"), int64_t{1}),
          al_tail(lk),
          fx
        );
      } else {
        return lk;
      }
    }();
    if (al_truthy(ck)) {
      return al_cons(al_head(li), al_tail(xa_air_opt_loop_ovf(
        "l.add.ovf",
        l,
        al_list(al_sym("imm-i"), al_at_c<5>(iv)),
        al_tail(li),
        fx
      )));
    } else {
      return li;
    }
  }
}

/// `(op a b)` into the dispatch state: overflow-checked (xa-air-opt-loop-ovf) when `ck`, else wrapping.
[[nodiscard]] AlVal xa_air_opt_loop_op2(auto ck, auto op, auto a, auto b, auto st, auto fx) {
  if (al_truthy(ck)) {
    return xa_air_opt_loop_ovf(al_cat(op, ".ovf"), a, b, st, fx);
  } else {
    return xa_air_opt_loop_semit(st, "lv_le", "i64", op, al_list(a, b), fx);
  }
}

/// Materialized terms ((k . operand) ...) of the term list `ts` at the dispatch: (terms . state), or nil.
[[nodiscard]] AlVal xa_air_opt_loop_mat_ts(auto ts, auto lp, auto fx, auto am, auto ms, auto acc) {
  if (al_is_null(ts)) {
    return al_cons(al_reverse(acc), ms);
  } else {
    const auto r = xa_air_opt_loop_mat(al_tail(al_head(ts)), lp, fx, am, ms, int64_t{0});
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xa_air_opt_loop_mat_ts(
        al_tail(ts),
        lp,
        fx,
        am,
        al_tail(r),
        al_cons(al_cons(al_head(al_head(ts)), al_head(r)), acc)
      );
    }
  }
}

/// Group list `gs` of (key cmin cmax) with the constant `c` joined to the group of `key` (a new one when absent).
[[nodiscard]] AlVal xa_air_opt_loop_gput(auto gs, auto key, int64_t c, auto acc) {
  if (al_is_null(gs)) {
    return al_reverse(al_cons(al_list(key, c, c), acc));
  } else if (al_equal(al_head(al_head(gs)), key)) {
    const auto g = al_head(gs);
    return xa_rev_prepend(
      acc,
      al_cons(al_list(
        key,
        al_if((c < al_nth(int64_t{1}, g)), [&]() { return c; }, [&]() { return al_nth(int64_t{1}, g); }),
        al_if((c > al_nth(int64_t{2}, g)), [&]() { return c; }, [&]() { return al_nth(int64_t{2}, g); })
      ), al_tail(gs))
    );
  } else {
    return xa_air_opt_loop_gput(al_tail(gs), key, c, al_cons(al_head(gs), acc));
  }
}

/// Dispatch groups (key cmin cmax) of the checks `cks`: checks of one length N whose indices differ only in c share
/// the key (N base sar s S terms) of materialized operands. Returns (groups . ms), or nil.
[[nodiscard]] AlVal xa_air_opt_loop_groups(auto cks, auto lp, auto fx, auto am, auto ms, auto acc) {
  if (al_is_null(cks)) {
    return al_cons(acc, ms);
  } else {
    const auto sp = al_nth(int64_t{3}, al_head(cks));
    const auto l = al_nth(int64_t{0}, sp);
    const auto rn = xa_air_opt_loop_mat(al_nth(int64_t{2}, al_head(cks)), lp, fx, am, ms, int64_t{0});
    const auto rs = al_if((al_is_null(rn) || al_is_null(al_nth(int64_t{1}, l))), [&]() { return rn; }, [&]() { return xa_air_opt_loop_mat(al_nth(int64_t{1}, l), lp, fx, am, al_tail(rn), int64_t{0}); });
    const auto rt = al_if(al_is_null(rs), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_mat_ts(al_nth(int64_t{2}, l), lp, fx, am, al_tail(rs), nullptr); });
    if (al_is_null(rt)) {
      return nullptr;
    } else {
      return xa_air_opt_loop_groups(
        al_tail(cks),
        lp,
        fx,
        am,
        al_tail(rt),
        xa_air_opt_loop_gput(
          acc,
          al_list(
            al_head(rn),
            al_nth(int64_t{1}, sp),
            al_nth(int64_t{2}, sp),
            al_nth(int64_t{0}, l),
            al_if(al_is_null(al_nth(int64_t{1}, l)), [&]() { return nullptr; }, [&]() { return al_head(rs); }),
            al_head(rt)
          ),
          al_nth(int64_t{3}, l),
          nullptr
        )
      );
    }
  }
}

/// Sum of the materialized terms `ts` ((k . operand) ...) added to operand `acc` (nil when none yet), overflow-checked:
/// returns (operand-or-nil . state).
[[nodiscard]] AlVal xa_air_opt_loop_tsum(auto ts, auto acc, auto st, auto fx) {
  if (al_is_null(ts)) {
    return al_cons(acc, st);
  } else {
    const auto p = [&]() -> AlVal {
      if (al_head(al_head(ts)) == int64_t{1}) {
        return al_cons(al_tail(al_head(ts)), st);
      } else {
        return xa_air_opt_loop_ovf(
          "l.mul.ovf",
          al_tail(al_head(ts)),
          al_list(al_sym("imm-i"), al_head(al_head(ts))),
          st,
          fx
        );
      }
    }();
    const auto s = al_if(al_is_null(acc), [&]() { return p; }, [&]() { return xa_air_opt_loop_ovf("l.add.ovf", acc, al_head(p), al_tail(p), fx); });
    return xa_air_opt_loop_tsum(al_tail(ts), al_head(s), al_tail(s), fx);
  }
}

/// Group endpoint s*W + T + c (W the IV endpoint already times the stride, T the term sum or nil), shifted right by 3
/// under `sar`, overflow-checked: returns (operand . state), an immediate when s = 0 and T is nil.
[[nodiscard]] AlVal xa_air_opt_loop_gend(auto w, int64_t s, auto tt, int64_t c, auto sar, auto st, auto fx) {
  const auto p = al_if(((s == int64_t{0}) || (s == int64_t{1})), [&]() { return al_cons(al_if((s == int64_t{0}), [&]() { return nullptr; }, [&]() { return w; }), st); }, [&]() { return xa_air_opt_loop_ovf("l.mul.ovf", w, al_list(al_sym("imm-i"), s), st, fx); });
  const auto q = al_if((al_is_null(al_head(p)) || al_is_null(tt)), [&]() { return al_cons(al_if(al_is_null(al_head(p)), [&]() { return tt; }, [&]() { return al_head(p); }), al_tail(p)); }, [&]() { return xa_air_opt_loop_ovf("l.add.ovf", al_head(p), tt, al_tail(p), fx); });
  const auto e = [&]() -> AlVal {
    if (al_is_null(al_head(q))) {
      return al_cons(al_list(
        al_sym("imm-i"),
        [&]() -> AlVal {
          if (!al_truthy(sar)) {
            return c;
          } else if (c < int64_t{0}) {
            return int64_t{-1};
          } else {
            return al_fx_div(c, int64_t{8});
          }
        }()
      ), al_tail(q));
    } else {
      return xa_air_opt_loop_ovf(
        "l.add.ovf",
        al_head(q),
        al_list(al_sym("imm-i"), c),
        al_tail(q),
        fx
      );
    }
  }();
  if (al_truthy(sar) && (!al_is_null(al_head(q)))) {
    return xa_air_opt_loop_semit(
      al_tail(e),
      "lv_ix",
      "i64",
      "l.sar",
      al_list(al_head(e), al_list(al_sym("imm-i"), int64_t{3})),
      fx
    );
  } else {
    return e;
  }
}

/// Dispatch terms of group `g` over the IV endpoints `ep` #(b0 xhi ulo uhi): S >= 0 for a stride S, lo = s*Wlo + T +
/// cmin >= 0 and hi = s*Whi + T + cmax < N (W the endpoints times S, swapped for s < 0; shifted right by 3 under sar),
/// exactly the conjunction of its checks. Returns the state, or nil for a negative constant endpoint.
[[nodiscard]] AlVal xa_air_opt_loop_gcond(auto g, auto ep, auto st, auto fx) {
  const auto key = al_nth(int64_t{0}, g);
  const auto s = al_nth(int64_t{3}, key);
  const auto sv = al_nth(int64_t{4}, key);
  const auto bx = al_eq(al_nth(int64_t{1}, key), al_sym("x"));
  const auto st1 = al_if(al_is_null(sv), [&]() { return st; }, [&]() { return xa_air_opt_loop_good("l.ge", sv, al_list(al_sym("imm-i"), int64_t{0}), st, fx); });
  const auto w0 = [&]() -> AlVal {
    if (al_is_null(sv)) {
      return al_cons(al_vec_ref(ep, (al_truthy(bx) ? int64_t{0} : int64_t{2})), st1);
    } else {
      return xa_air_opt_loop_ovf(
        "l.mul.ovf",
        al_vec_ref(ep, (al_truthy(bx) ? int64_t{0} : int64_t{2})),
        sv,
        st1,
        fx
      );
    }
  }();
  const auto w1 = [&]() -> AlVal {
    if (al_is_null(sv)) {
      return al_cons(al_vec_ref(ep, (al_truthy(bx) ? int64_t{1} : int64_t{3})), al_tail(w0));
    } else {
      return xa_air_opt_loop_ovf(
        "l.mul.ovf",
        al_vec_ref(ep, (al_truthy(bx) ? int64_t{1} : int64_t{3})),
        sv,
        al_tail(w0),
        fx
      );
    }
  }();
  const auto tt = xa_air_opt_loop_tsum(al_nth(int64_t{5}, key), nullptr, al_tail(w1), fx);
  const auto lo = xa_air_opt_loop_gend(
    al_head(al_if((s < int64_t{0}), [&]() { return w1; }, [&]() { return w0; })),
    s,
    al_head(tt),
    al_nth(int64_t{1}, g),
    al_nth(int64_t{2}, key),
    al_tail(tt),
    fx
  );
  const auto hi = xa_air_opt_loop_gend(
    al_head(al_if((s < int64_t{0}), [&]() { return w0; }, [&]() { return w1; })),
    s,
    al_head(tt),
    al_nth(int64_t{2}, g),
    al_nth(int64_t{2}, key),
    al_tail(lo),
    fx
  );
  const auto lv = xa_air_opt_loop_imm(al_head(lo));
  const auto hv = xa_air_opt_loop_imm(al_head(hi));
  const auto nv = xa_air_opt_loop_imm(al_nth(int64_t{0}, key));
  const auto st2 = [&]() -> AlVal {
    if (al_is_int(lv)) {
      return al_tail(hi);
    } else {
      return xa_air_opt_loop_good(
        "l.ge",
        al_head(lo),
        al_list(al_sym("imm-i"), int64_t{0}),
        al_tail(hi),
        fx
      );
    }
  }();
  if (al_is_int(lv) && (lv < int64_t{0})) {
    return nullptr;
  } else if (al_is_int(hv) && al_is_int(nv)) {
    if (hv < nv) {
      return st2;
    } else {
      return nullptr;
    }
  } else if (al_is_int(hv)) {
    return xa_air_opt_loop_good("l.gt", al_nth(int64_t{0}, key), al_head(hi), st2, fx);
  } else {
    return xa_air_opt_loop_good("l.lt", al_head(hi), al_nth(int64_t{0}, key), st2, fx);
  }
}

/// Dispatch terms of every group: returns the state or nil.
[[nodiscard]] AlVal xa_air_opt_loop_gconds(auto gs, auto ep, auto st, auto fx) {
  if (al_is_null(gs) || al_is_null(st)) {
    return st;
  } else {
    return xa_air_opt_loop_gconds(
      al_tail(gs),
      ep,
      xa_air_opt_loop_gcond(al_head(gs), ep, st, fx),
      fx
    );
  }
}

/// BCE dispatch state `#(ok sm k ms)`: `sm` tests a short trip (`L' - B0 < 8c`, L' of xa-air-opt-loop-leff) by the first
/// True when any check in `cks` has a constant positive length immediate `(i K)`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_has_clen_p(auto cks) {
  if (al_is_null(cks)) {
    return nullptr;
  } else if (al_is_int(xa_air_opt_loop_imm(al_nth(int64_t{2}, al_head(cks))))) {
    return true;
  } else {
    return xa_air_opt_loop_has_clen_p(al_tail(cks));
  }
}

/// True when a read-only loop (`wf` nil) merits a low short-trip cutoff (`mt = 2`): constant-length LUT checks
/// where eliminating invariant string checks also unlocks LICM hoisting of the LUT decode chain.
// local
[[nodiscard]] AlVal xa_air_opt_loop_low_mt_p(auto cks, auto wf, [[maybe_unused]] auto lp, [[maybe_unused]] auto iv, [[maybe_unused]] auto fx) {
  return al_and(al_is_null(wf), [&]() -> AlVal { return xa_air_opt_loop_has_clen_p(cks); });
}

/// Emit pure unsigned remainder `rd mod c` (`c > 1`, non-power-of-two) via Granlund-Montgomery `l.umulh`+shifts so
/// exact strided BCE works on every function regardless of whether its effect set carries `div`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_semit_urem(auto st, auto rd, int64_t c, auto fx) {
  const auto lp = xa_air_opt_ceil_log2_pair(c, int64_t{2}, int64_t{1});
  const auto l = al_head(lp);
  const auto p_l = al_tail(lp);
  const auto s = al_fx_sub(l, int64_t{1});
  const auto p_s = al_div(p_l, int64_t{2});
  const auto w64 = al_big_int("18446744073709551616");
  const auto p64s = (w64 * p_s);
  const auto r2 = (c - al_mod(p64s, c));
  const auto nworst = ((w64 - int64_t{1}) - al_mod(w64, c));
  const auto q = [&]() -> AlVal {
    if ((nworst * r2) < p64s) {
      const auto t1 = xa_air_opt_loop_semit(
        st,
        "lv_um",
        "i64",
        "l.umulh",
        al_list(rd, al_list(al_sym("imm-i"), (al_div(p64s, c) + int64_t{1}))),
        fx
      );
      return xa_air_opt_loop_semit(
        al_tail(t1),
        "lv_uq",
        "i64",
        "l.shr",
        al_list(al_head(t1), al_list(al_sym("imm-i"), s)),
        fx
      );
    } else {
      const auto m1 = (al_div((w64 * (p_l - c)), c) + int64_t{1});
      const auto t1 = xa_air_opt_loop_semit(
        st,
        "lv_um",
        "i64",
        "l.umulh",
        al_list(rd, al_list(al_sym("imm-i"), m1)),
        fx
      );
      const auto t2 = xa_air_opt_loop_semit(
        al_tail(t1),
        "lv_ud",
        "i64",
        "l.sub",
        al_list(rd, al_head(t1)),
        fx
      );
      const auto t3 = xa_air_opt_loop_semit(
        al_tail(t2),
        "lv_uh",
        "i64",
        "l.shr",
        al_list(al_head(t2), al_list(al_sym("imm-i"), int64_t{1})),
        fx
      );
      const auto t4 = xa_air_opt_loop_semit(
        al_tail(t3),
        "lv_ua",
        "i64",
        "l.add",
        al_list(al_head(t1), al_head(t3)),
        fx
      );
      return xa_air_opt_loop_semit(
        al_tail(t4),
        "lv_uq",
        "i64",
        "l.shr",
        al_list(al_head(t4), al_list(al_sym("imm-i"), s)),
        fx
      );
    }
  }();
  const auto qd = xa_air_opt_loop_semit(
    al_tail(q),
    "lv_qd",
    "i64",
    "l.mul",
    al_list(al_head(q), al_list(al_sym("imm-i"), c)),
    fx
  );
  return xa_air_opt_loop_semit(
    al_tail(qd),
    "lv_rm",
    "i64",
    "l.sub",
    al_list(rd, al_head(qd)),
    fx
  );
}

/// BCE dispatch state `#(ok sm k ms)`: `sm` tests a short trip (`L' - B0 < mt*c`, L' of xa-air-opt-loop-leff) by the first
/// `k` instructions; the IV spans B0 to its last value below L', exactly `L' - 1 - ((L' - 1 - B0) mod c)` for any
/// constant positive stride c (power-of-two via bitmask, non-power-of-two via pure Granlund-Montgomery `l.umulh`),
/// else `L' - 1` (tagged: & -8). `ok` conjoins `B0 < L'`, `L' + c > L'`, `B0 >= 0` and `(L' - B0) & (c - 1) = 0` under
/// an `l.ne`/`l.eq` guard (`k = 0`, `incl = nil`), every group test (xa-air-opt-loop-gcond) free of signed overflow,
/// and the writable plan's probes (`wf`). Returns nil when a term cannot be materialized.
[[nodiscard]] AlVal xa_air_opt_loop_bce_cond(auto cks, auto fcks, auto wf, auto lp, auto iv, auto fx, auto dk) {
  return xa_air_opt_loop_bce_cond_ex(cks, fcks, wf, lp, iv, fx, dk, true);
}

[[nodiscard]] AlVal xa_air_opt_loop_bce_cond_ex(auto cks, auto fcks, auto wf, auto lp, auto iv, auto fx, auto dk, [[maybe_unused]] auto trap_ok) {
  const auto am = al_at_c<2>(dk);
  const auto pval = al_at_c<2>(iv);
  const auto c = al_at_c<5>(iv);
  const auto b0 = xa_air_opt_loop_b0_lp(lp, iv, dk, xa_air_opt_loop_ms(al_at_c<3>(dk)), fx);
  const auto ml = xa_air_opt_loop_mat(al_at_c<4>(iv), lp, fx, am, al_tail(b0), int64_t{0});
  const auto mt = [&]() -> AlVal {
    if (xa_list_len(cks) >= int64_t{4}) {
      return int64_t{3};
    } else if (al_truthy(xa_air_opt_loop_low_mt_p(cks, wf, lp, iv, fx))) {
      return int64_t{2};
    } else {
      return int64_t{8};
    }
  }();
  const auto le = [&]() -> AlVal {
    if (al_is_null(ml)) {
      return nullptr;
    } else {
      return xa_air_opt_loop_leff(
        iv,
        al_head(ml),
        std::vector<AlVal>{nullptr, nullptr, al_tail(ml)},
        fx,
        nullptr
      );
    }
  }();
  if (al_is_null(le) || al_truthy(xa_air_opt_loop_short_trip_p(al_head(le), iv, fx, c, mt))) {
    return nullptr;
  } else {
    const auto lim = al_head(le);
    const auto tc = xa_air_opt_loop_semit(
      al_tail(le),
      "lv_tc",
      "i64",
      "l.sub",
      al_list(lim, al_head(b0)),
      fx
    );
    const auto sm = xa_air_opt_loop_semit(
      al_tail(tc),
      "lv_sm",
      "b1",
      "l.lt",
      al_list(al_head(tc), al_list(al_sym("imm-i"), al_fx_mul(mt, c))),
      fx
    );
    const auto k = xa_list_len(al_at_c<0>(al_at_c<2>(al_tail(sm))));
    const auto lc = xa_air_opt_loop_semit(
      xa_air_opt_loop_good(
        "l.lt",
        al_head(b0),
        lim,
        al_tail(xa_air_opt_loop_leff(iv, al_head(ml), al_tail(sm), fx, true)),
        fx
      ),
      "lv_lc",
      "i64",
      "l.add",
      al_list(lim, al_list(al_sym("imm-i"), c)),
      fx
    );
    const auto s2 = xa_air_opt_loop_good("l.gt", al_head(lc), lim, al_tail(lc), fx);
    const auto dv = [&]() -> AlVal {
      if ((!al_truthy(al_at_c<15>(iv))) || (c == int64_t{1})) {
        return al_cons(nullptr, s2);
      } else {
        return xa_air_opt_loop_semit(
          s2,
          "lv_dv",
          "i64",
          "l.and",
          al_list(al_head(tc), al_list(al_sym("imm-i"), al_fx_sub(c, int64_t{1}))),
          fx
        );
      }
    }();
    const auto s3b = [&]() -> AlVal {
      if (al_is_null(al_head(dv))) {
        return al_tail(dv);
      } else {
        return xa_air_opt_loop_good(
          "l.eq",
          al_head(dv),
          al_list(al_sym("imm-i"), int64_t{0}),
          al_tail(dv),
          fx
        );
      }
    }();
    const auto s3 = [&]() -> AlVal {
      if (al_truthy(al_at_c<15>(iv)) &&
        al_is_null(al_at_c<13>(iv)) &&
        (al_at_c<14>(iv) == int64_t{0})) {
        return xa_air_opt_loop_good("l.ge", al_head(b0), al_list(al_sym("imm-i"), int64_t{0}), s3b, fx);
      } else {
        return s3b;
      }
    }();
    const auto lim_t0 = [&]() -> AlVal {
      const auto lv = xa_air_opt_loop_imm(lim);
      if (al_is_int(lv)) {
        return (al_mod(lv, int64_t{8}) == int64_t{0});
      } else {
        return xa_air_opt_tag0_i64_p(al_at_c<4>(iv), fx);
      }
    }();
    const auto t0_s8 = al_and(
      pval,
      [&]() -> AlVal {
        return al_and(
          (c == int64_t{8}),
          [&]() -> AlVal {
            return al_and(
              (!al_truthy(al_at_c<13>(iv))),
              [&]() -> AlVal {
                return al_and(
                  (al_at_c<14>(iv) == int64_t{0}),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(al_head(b0), al_list(al_sym("imm-i"), int64_t{0})),
                      [&]() -> AlVal {
                        return lim_t0;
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
    const auto lm1 = [&]() -> AlVal {
      if (al_truthy(t0_s8)) {
        return nullptr;
      } else {
        return xa_air_opt_loop_semit(
          s3,
          "lv_lm1",
          "i64",
          "l.sub",
          al_list(lim, al_list(al_sym("imm-i"), int64_t{1})),
          fx
        );
      }
    }();
    const auto p2 = ((!al_truthy(t0_s8)) && (c > int64_t{1}) && ((c & al_fx_sub(c, int64_t{1})) == int64_t{0}));
    const auto np2 = ((!al_truthy(t0_s8)) &&
      (!al_truthy(p2)) &&
      (c > (al_truthy(pval) ? int64_t{8} : int64_t{1})));
    const auto rd = [&]() -> AlVal {
      if (al_truthy(p2) || al_truthy(np2)) {
        return xa_air_opt_loop_semit(
          al_tail(lm1),
          "lv_rd",
          "i64",
          "l.sub",
          al_list(al_head(lm1), al_head(b0)),
          fx
        );
      } else {
        return lm1;
      }
    }();
    const auto rm = [&]() -> AlVal {
      if (al_truthy(p2)) {
        return xa_air_opt_loop_semit(
          al_tail(rd),
          "lv_rm",
          "i64",
          "l.and",
          al_list(al_head(rd), al_list(al_sym("imm-i"), al_fx_sub(c, int64_t{1}))),
          fx
        );
      } else if (al_truthy(np2)) {
        return xa_air_opt_loop_semit_urem(al_tail(rd), al_head(rd), c, fx);
      } else {
        return rd;
      }
    }();
    const auto xhi = [&]() -> AlVal {
      if (al_truthy(t0_s8)) {
        return xa_air_opt_loop_semit(
          s3,
          "lv_xh",
          "i64",
          "l.sub",
          al_list(lim, al_list(al_sym("imm-i"), int64_t{8})),
          fx
        );
      } else if (al_truthy(p2) || al_truthy(np2)) {
        return xa_air_opt_loop_semit(
          al_tail(rm),
          "lv_xh",
          "i64",
          "l.sub",
          al_list(al_head(lm1), al_head(rm)),
          fx
        );
      } else if (al_truthy(pval)) {
        return xa_air_opt_loop_semit(
          al_tail(lm1),
          "lv_xh",
          "i64",
          "l.and",
          al_list(al_head(lm1), al_list(al_sym("imm-i"), int64_t{-8})),
          fx
        );
      } else {
        return lm1;
      }
    }();
    const auto ulo = [&]() -> AlVal {
      if (al_truthy(pval)) {
        return xa_air_opt_loop_semit(
          al_tail(xhi),
          "lv_ul",
          "i64",
          "l.sar",
          al_list(al_head(b0), al_list(al_sym("imm-i"), int64_t{3})),
          fx
        );
      } else {
        return al_cons(al_head(b0), al_tail(xhi));
      }
    }();
    const auto uhi = [&]() -> AlVal {
      if (al_truthy(pval)) {
        return xa_air_opt_loop_semit(
          al_tail(ulo),
          "lv_uh",
          "i64",
          "l.sar",
          al_list(al_head(xhi), al_list(al_sym("imm-i"), int64_t{3})),
          fx
        );
      } else {
        return al_cons(al_head(xhi), al_tail(ulo));
      }
    }();
    const auto ep = std::vector<AlVal>{al_head(b0), al_head(xhi), al_head(ulo), al_head(uhi)};
    const auto gs = xa_air_opt_loop_groups(cks, lp, fx, am, al_at_c<2>(al_tail(uhi)), nullptr);
    const auto st0 = [&]() -> AlVal {
      if (al_is_null(gs)) {
        return nullptr;
      } else {
        return xa_air_opt_loop_gconds(
          al_head(gs),
          ep,
          std::vector<AlVal>{al_at_c<0>(al_tail(uhi)), al_at_c<1>(al_tail(uhi)), al_tail(gs)},
          fx
        );
      }
    }();
    const auto st1 = al_if(al_is_null(st0), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_ffi_conds(fcks, lp, iv, fx, am, ep, st0, AlMap{}); });
    const auto st = al_if(al_is_null(st1), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_nobad(st1, fx); });
    const auto wc = [&]() -> AlVal {
      if (al_is_null(st)) {
        return nullptr;
      } else if (al_is_null(wf)) {
        return al_cons(al_at_c<0>(st), al_at_c<2>(st));
      } else {
        return xa_air_opt_loop_wf_conds(wf, am, al_at_c<2>(st), al_at_c<0>(st), fx);
      }
    }();
    const auto ok = al_if(al_is_null(wc), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_all(al_head(wc), al_tail(wc), fx); });
    if (al_is_null(ok)) {
      return nullptr;
    } else {
      return std::vector<AlVal>{al_head(ok), al_head(sm), k, al_tail(ok)};
    }
  }
}

/// The first `k` elements of `xs` and the rest: (head . tail).
[[nodiscard]] AlVal xa_air_opt_loop_split(auto xs, int64_t k, auto acc) {
  if (al_is_null(xs) || (k <= int64_t{0})) {
    return al_cons(al_reverse(acc), xs);
  } else {
    return xa_air_opt_loop_split(al_tail(xs), al_fx_sub(k, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Names of the values defined in the blocks `bids` (parameters and instruction destinations) as a set.
[[nodiscard]] AlVal xa_air_opt_loop_defs(auto bids, auto blocks, auto m) {
  if (al_is_null(bids)) {
    return m;
  } else {
    const auto blk = al_vec_ref(blocks, al_head(bids));
    return xa_air_opt_loop_defs(
      al_tail(bids),
      blocks,
      xa_air_opt_loop_dset_insts(
        xa_air_blk_insts(blk),
        int64_t{0},
        al_len(xa_air_blk_insts(blk)),
        xa_air_opt_loop_dset(xa_air_blk_params(blk), m)
      )
    );
  }
}

/// Adds the destination names of insts[i..n) to a set.
[[nodiscard]] AlVal xa_air_opt_loop_dset_insts(auto insts, int64_t i, int64_t n, auto m) {
  if (i >= n) {
    return m;
  } else {
    return xa_air_opt_loop_dset_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_opt_loop_dset(xa_air_inst_dsts(al_vec_ref(insts, i)), m)
    );
  }
}

/// Adds the names of parameters or destinations to a set.
[[nodiscard]] AlVal xa_air_opt_loop_dset(auto ds, auto m) {
  if (al_is_null(ds)) {
    return m;
  } else {
    return xa_air_opt_loop_dset(al_tail(ds), al_put(m, al_nth(int64_t{0}, al_head(ds)), true));
  }
}

/// Adds to `acc` (a set) the names of `defs` read by the operands, edge arguments or `len-of` facts in `ops`.
[[nodiscard]] AlVal xa_air_opt_loop_uses_ops(auto ops, auto defs, auto acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto a = al_head(ops);
    if (al_truthy(xa_air_opt_loop_ref_p(a))) {
      return xa_air_opt_loop_uses_ops(al_append(al_nth(int64_t{2}, a), al_tail(ops)), defs, acc);
    } else if (al_is_pair(a) && al_eq(al_head(a), al_sym("sw-arm"))) {
      return xa_air_opt_loop_uses_ops(al_cons(al_nth(int64_t{2}, a), al_tail(ops)), defs, acc);
    } else if (al_truthy(xa_air_opt_licm_var_p(a)) && al_has(defs, al_nth(int64_t{1}, a))) {
      return xa_air_opt_loop_uses_ops(al_tail(ops), defs, al_put(acc, al_nth(int64_t{1}, a), true));
    } else if (al_is_pair(a) &&
      al_equal(al_str(al_head(a)), "len-of") &&
      al_is_pair(al_tail(a)) &&
      al_has(defs, al_nth(int64_t{1}, a))) {
      return xa_air_opt_loop_uses_ops(al_tail(ops), defs, al_put(acc, al_nth(int64_t{1}, a), true));
    } else {
      return xa_air_opt_loop_uses_ops(al_tail(ops), defs, acc);
    }
  }
}

/// Adds the uses of `defs` by insts[i..n) to a set.
[[nodiscard]] AlVal xa_air_opt_loop_uses_insts(auto insts, int64_t i, int64_t n, auto defs, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    return xa_air_opt_loop_uses_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      defs,
      xa_air_opt_loop_uses_ops(
        xa_air_inst_facts(ins),
        defs,
        xa_air_opt_loop_uses_ops(xa_air_inst_args(ins), defs, acc)
      )
    );
  }
}

/// Set of loop-defined names used by blocks outside the loop body (blocks b..nb-1).
[[nodiscard]] AlVal xa_air_opt_loop_out_uses(auto blocks, int64_t b, int64_t nb, auto body, auto defs, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    const auto acc1 = [&]() -> AlVal {
      if (al_has(body, b)) {
        return acc;
      } else {
        return xa_air_opt_loop_uses_ops(
          al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); }),
          defs,
          xa_air_opt_loop_uses_insts(
            xa_air_blk_insts(blk),
            int64_t{0},
            al_len(xa_air_blk_insts(blk)),
            defs,
            xa_air_opt_loop_uses_params(xa_air_blk_params(blk), defs, acc)
          )
        );
      }
    }();
    return xa_air_opt_loop_out_uses(blocks, al_fx_add(b, int64_t{1}), nb, body, defs, acc1);
  }
}

/// Adds the uses of `defs` by the `len-of` facts of block parameters to a set.
[[nodiscard]] AlVal xa_air_opt_loop_uses_params(auto ps, auto defs, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    return xa_air_opt_loop_uses_params(
      al_tail(ps),
      defs,
      al_if(al_is_pair(al_tail(al_tail(al_head(ps)))), [&]() { return xa_air_opt_loop_uses_ops(al_nth(int64_t{2}, al_head(ps)), defs, acc); }, [&]() { return acc; })
    );
  }
}

/// Exit parameters for the loop values `us` used after the loop: returns (params subst taken) with fresh names, the
/// values' types and their facts minus `len-of`.
[[nodiscard]] AlVal xa_air_opt_loop_exit_params(auto us, auto fx, auto taken, auto ps, auto subst) {
  if (al_is_null(us)) {
    return al_list(al_reverse(ps), subst, taken);
  } else {
    const auto u = al_head(us);
    const auto nn = xa_air_opt_licm_fresh(u, "_lx", int64_t{0}, al_at_c<2>(fx), taken);
    const auto fs = xa_air_opt_loop_local_facts(xa_air_opt_licm_facts_of(u, al_at_c<2>(fx)), nullptr);
    return xa_air_opt_loop_exit_params(
      al_tail(us),
      fx,
      al_put(taken, nn, true),
      al_cons(al_list(nn, xa_air_opt_licm_type_of(u, al_at_c<2>(fx)), fs), ps),
      al_put(subst, u, al_list(al_sym("var"), nn))
    );
  }
}

/// Rewrites every block outside the loop body through `subst`, into the replacement map.
[[nodiscard]] AlVal xa_air_opt_loop_subst_out(auto blocks, int64_t b, int64_t nb, auto body, auto subst, auto rm) {
  if (b >= nb) {
    return rm;
  } else {
    const auto blk = al_if(al_has(rm, b), [&]() { return al_get(rm, b); }, [&]() { return al_vec_ref(blocks, b); });
    const auto one = xa_air_opt_apply_subst_blks(
      std::vector<AlVal>{blk},
      int64_t{0},
      int64_t{1},
      subst,
      nullptr
    );
    return xa_air_opt_loop_subst_out(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      body,
      subst,
      al_if(al_has(body, b), [&]() { return rm; }, [&]() { return al_put(rm, b, al_at_c<0>(one)); })
    );
  }
}

/// Exit SSA repair for versioning region `rg` = (set . ids): loop values used outside it become new parameters of
/// dedicated exit blocks entered only from `rg` (single guard-only exit fast path, or disjoint multi-exit LCSSA).
/// Returns (replacements . taken), or 'no when exits share outside blocks or have outside predecessors.
[[nodiscard]] AlVal xa_air_opt_loop_lcssa(auto lp, auto iv, auto fx, auto rg, auto taken, auto multi_ok) {
  const auto blocks = al_at_c<0>(fx);
  const auto h = al_at_c<12>(iv);
  const auto defs = xa_air_opt_loop_defs(al_tail(rg), blocks, AlMap{});
  const auto us = al_map_keys(xa_air_opt_loop_out_uses(blocks, int64_t{0}, al_len(blocks), al_head(rg), defs, AlMap{}));
  const auto en = al_nth(int64_t{1}, al_at_c<7>(iv));
  const auto ei = al_get(al_at_c<1>(fx), en);
  const auto eps = al_get(al_at_c<3>(fx), ei);
  if (al_list_empty(us)) {
    return al_cons(AlMap{}, taken);
  } else if (al_is_pair(eps) &&
    al_is_null(al_tail(eps)) &&
    (al_head(eps) == h) &&
    al_truthy(xa_air_opt_loop_shut_p(al_tail(rg), h, al_head(rg), blocks, al_at_c<1>(fx), defs)) &&
    al_truthy(xa_air_opt_loop_all_in_p(us, h, lp, fx))) {
    const auto ep = xa_air_opt_loop_exit_params(us, fx, taken, nullptr, AlMap{});
    const auto eblk = al_vec_ref(blocks, ei);
    const auto rm0 = xa_air_opt_loop_subst_out(
      blocks,
      int64_t{0},
      al_len(blocks),
      al_head(rg),
      al_nth(int64_t{1}, ep),
      AlMap{}
    );
    const auto e2 = al_get(rm0, ei);
    const auto hblk = al_vec_ref(blocks, h);
    return al_cons(al_put(al_put(rm0, ei, xa_air_mk_blk(
      xa_air_blk_id(eblk),
      en,
      al_append(xa_air_blk_params(eblk), al_nth(int64_t{0}, ep)),
      xa_air_blk_insts(e2),
      xa_air_blk_term(e2),
      xa_air_blk_attrs(eblk)
    )), h, xa_air_opt_loop_retarget(hblk, AlMap{}, en, xa_air_opt_loop_name_vars(us, nullptr))), al_nth(int64_t{2}, ep));
  } else if (al_truthy(multi_ok)) {
    return xa_air_opt_loop_lcssa_multi(lp, fx, rg, defs, taken);
  } else {
    return al_sym("no");
  }
}

/// True when block `s` outside `rg-set` is a pure zero-use trap sink (no successors and uses no def of `defs`).
// local
[[nodiscard]] AlVal xa_air_opt_loop_ztrap_p(int64_t s, auto rg_set, auto blocks, auto defs) {
  return (al_is_null(xa_air_opt_loop_blk_refs(al_vec_ref(blocks, s))) &&
    (al_len(xa_air_opt_loop_out_uses(blocks, s, al_fx_add(s, int64_t{1}), rg_set, defs, AlMap{})) == int64_t{0}));
}

/// Collect non-ztrap exit targets `(exit-id . pred-id)` from refs `refs` of region block `b`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_exits_refs(auto refs, int64_t b, auto rg_set, auto blocks, auto blkidx, auto defs, auto seen, auto acc) {
  if (al_is_null(refs)) {
    return al_cons(seen, acc);
  } else {
    const auto s = al_get(blkidx, al_nth(int64_t{1}, al_head(refs)));
    if ((!al_is_int(s)) ||
      al_has(rg_set, s) ||
      al_has(seen, s) ||
      al_truthy(xa_air_opt_loop_ztrap_p(s, rg_set, blocks, defs))) {
      return xa_air_opt_loop_exits_refs(al_tail(refs), b, rg_set, blocks, blkidx, defs, seen, acc);
    } else {
      return xa_air_opt_loop_exits_refs(
        al_tail(refs),
        b,
        rg_set,
        blocks,
        blkidx,
        defs,
        al_put(seen, s, true),
        al_cons(al_cons(s, b), acc)
      );
    }
  }
}

/// Collect all unique non-ztrap outside exit blocks `(exit-id . pred-id)` leaving region `bids`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_exits_blks(auto bids, auto rg_set, auto blocks, auto blkidx, auto defs, auto seen, auto acc) {
  if (al_is_null(bids)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(bids);
    const auto r = xa_air_opt_loop_exits_refs(
      xa_air_opt_loop_blk_refs(al_vec_ref(blocks, b)),
      b,
      rg_set,
      blocks,
      blkidx,
      defs,
      seen,
      acc
    );
    return xa_air_opt_loop_exits_blks(
      al_tail(bids),
      rg_set,
      blocks,
      blkidx,
      defs,
      al_head(r),
      al_tail(r)
    );
  }
}

/// BFS outside `rg-set` starting from `wl` (skipping ztraps), returning reachable block set or `'fail` if any block is in `used`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_exit_reach(auto wl, auto rg_set, auto blocks, auto blkidx, auto defs, auto used, auto acc) {
  if (al_is_null(wl)) {
    return acc;
  } else {
    const auto b = al_head(wl);
    if ((!al_is_int(b)) ||
      al_has(rg_set, b) ||
      al_has(acc, b) ||
      al_truthy(xa_air_opt_loop_ztrap_p(b, rg_set, blocks, defs))) {
      return xa_air_opt_loop_exit_reach(al_tail(wl), rg_set, blocks, blkidx, defs, used, acc);
    } else if (al_has(used, b)) {
      return al_sym("fail");
    } else {
      const auto nw = xa_air_opt_loop_ref_ids(
        xa_air_opt_loop_blk_refs(al_vec_ref(blocks, b)),
        blkidx,
        al_tail(wl)
      );
      return xa_air_opt_loop_exit_reach(nw, rg_set, blocks, blkidx, defs, used, al_put(acc, b, true));
    }
  }
}

/// Collect region `defs` used in blocks listed in `bids`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_uses_in_bids(auto bids, auto blocks, auto rg_set, auto defs, auto acc) {
  if (al_is_null(bids)) {
    return acc;
  } else {
    const auto b = al_head(bids);
    return xa_air_opt_loop_uses_in_bids(
      al_tail(bids),
      blocks,
      rg_set,
      defs,
      xa_air_opt_loop_out_uses(blocks, b, al_fx_add(b, int64_t{1}), rg_set, defs, acc)
    );
  }
}

/// Substitute `subst` into every block in `bids` (starting from current replacement in `rm` or `blocks`).
// local
[[nodiscard]] AlVal xa_air_opt_loop_subst_bids(auto bids, auto blocks, auto subst, auto rm) {
  if (al_is_null(bids)) {
    return rm;
  } else {
    const auto b = al_head(bids);
    const auto blk = al_if(al_has(rm, b), [&]() { return al_get(rm, b); }, [&]() { return al_vec_ref(blocks, b); });
    const auto one = xa_air_opt_apply_subst_blks(
      std::vector<AlVal>{blk},
      int64_t{0},
      int64_t{1},
      subst,
      nullptr
    );
    return xa_air_opt_loop_subst_bids(al_tail(bids), blocks, subst, al_put(rm, b, al_at_c<0>(one)));
  }
}

/// Verify no block outside `rg-set` and outside `covered` reads any value in `defs`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_uncovered_clean_p(auto blocks, int64_t b, int64_t nb, auto rg_set, auto covered, auto defs) {
  if (b >= nb) {
    return true;
  } else if (al_has(rg_set, b) || al_has(covered, b)) {
    return xa_air_opt_loop_uncovered_clean_p(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      rg_set,
      covered,
      defs
    );
  } else if (al_len(xa_air_opt_loop_out_uses(blocks, b, al_fx_add(b, int64_t{1}), rg_set, defs, AlMap{})) > int64_t{0}) {
    return nullptr;
  } else {
    return xa_air_opt_loop_uncovered_clean_p(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      rg_set,
      covered,
      defs
    );
  }
}

/// Repair all dedicated exits in `exits` (`((ei . pi) ...)`), accumulating `(rm . taken)` or returning `'no`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lcssa_multi_step(auto exits, auto lp, auto fx, auto rg_set, auto defs, auto covered, auto rm, auto taken) {
  if (al_is_null(exits)) {
    if (al_truthy(xa_air_opt_loop_uncovered_clean_p(
      al_at_c<0>(fx),
      int64_t{0},
      al_len(al_at_c<0>(fx)),
      rg_set,
      covered,
      defs
    ))) {
      return al_cons(rm, taken);
    } else {
      return al_sym("no");
    }
  } else {
    const auto blocks = al_at_c<0>(fx);
    const auto ei = al_head(al_head(exits));
    const auto pi = al_tail(al_head(exits));
    const auto eps = al_get(al_at_c<3>(fx), ei);
    if (!(al_is_pair(eps) && al_is_null(al_tail(eps)) && (al_head(eps) == pi) && al_has(rg_set, pi))) {
      return al_sym("no");
    } else {
      const auto reach = xa_air_opt_loop_exit_reach(
        al_list(ei),
        rg_set,
        blocks,
        al_at_c<1>(fx),
        defs,
        covered,
        AlMap{}
      );
      if (al_eq(reach, al_sym("fail"))) {
        return al_sym("no");
      } else {
        const auto rbids = al_map_keys(reach);
        const auto cov2 = xa_air_opt_loop_put_all(rbids, covered);
        const auto us = al_map_keys(xa_air_opt_loop_uses_in_bids(rbids, blocks, rg_set, defs, AlMap{}));
        if (al_list_empty(us)) {
          return xa_air_opt_loop_lcssa_multi_step(al_tail(exits), lp, fx, rg_set, defs, cov2, rm, taken);
        } else if (!(al_truthy(xa_air_opt_loop_all_in_p(us, pi, lp, fx)))) {
          return al_sym("no");
        } else {
          const auto ep = xa_air_opt_loop_exit_params(us, fx, taken, nullptr, AlMap{});
          const auto rm1 = xa_air_opt_loop_subst_bids(rbids, blocks, al_nth(int64_t{1}, ep), rm);
          const auto e2 = al_get(rm1, ei);
          const auto en = xa_air_blk_name(e2);
          const auto pblk = al_if(al_has(rm1, pi), [&]() { return al_get(rm1, pi); }, [&]() { return al_vec_ref(blocks, pi); });
          const auto rm2 = al_put(al_put(rm1, ei, xa_air_mk_blk(
            xa_air_blk_id(e2),
            en,
            al_append(xa_air_blk_params(e2), al_nth(int64_t{0}, ep)),
            xa_air_blk_insts(e2),
            xa_air_blk_term(e2),
            xa_air_blk_attrs(e2)
          )), pi, xa_air_opt_loop_retarget(pblk, AlMap{}, en, xa_air_opt_loop_name_vars(us, nullptr)));
          return xa_air_opt_loop_lcssa_multi_step(
            al_tail(exits),
            lp,
            fx,
            rg_set,
            defs,
            cov2,
            rm2,
            al_nth(int64_t{2}, ep)
          );
        }
      }
    }
  }
}

/// Add all keys in `ks` to set `m`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_put_all(auto ks, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    return xa_air_opt_loop_put_all(al_tail(ks), al_put(m, al_head(ks), true));
  }
}

/// Multi-exit LCSSA driver for loops with multiple dedicated single-pred exits (e.g. early-exit search loops).
// local
[[nodiscard]] AlVal xa_air_opt_loop_lcssa_multi(auto lp, auto fx, auto rg, auto defs, auto taken) {
  const auto exits = xa_air_opt_loop_exits_blks(
    al_tail(rg),
    al_head(rg),
    al_at_c<0>(fx),
    al_at_c<1>(fx),
    defs,
    AlMap{},
    nullptr
  );
  if (al_is_null(exits)) {
    return al_sym("no");
  } else {
    return xa_air_opt_loop_lcssa_multi_step(
      exits,
      lp,
      fx,
      al_head(rg),
      defs,
      AlMap{},
      AlMap{},
      taken
    );
  }
}

/// True when every successor of the region blocks `bids` but the guard block `g` lies in the region `set` or is a
/// terminal block reading no region value `defs` (a shared trap, which both copies may then enter).
[[nodiscard]] AlVal xa_air_opt_loop_shut_p(auto bids, int64_t g, auto set, auto blocks, auto blkidx, auto defs) {
  if (al_is_null(bids)) {
    return true;
  } else if ((al_head(bids) == g) ||
    al_truthy(xa_air_opt_loop_shut_refs_p(
      xa_air_opt_loop_blk_refs(al_vec_ref(blocks, al_head(bids))),
      set,
      blocks,
      blkidx,
      defs
    ))) {
    return xa_air_opt_loop_shut_p(al_tail(bids), g, set, blocks, blkidx, defs);
  } else {
    return nullptr;
  }
}

/// Successor test of xa-air-opt-loop-shut-p over the block references `refs`.
[[nodiscard]] AlVal xa_air_opt_loop_shut_refs_p(auto refs, auto set, auto blocks, auto blkidx, auto defs) {
  const auto s = al_if(al_is_null(refs), [&]() { return nullptr; }, [&]() { return al_get(blkidx, al_nth(int64_t{1}, al_head(refs))); });
  if (al_is_null(refs)) {
    return true;
  } else if (al_has(set, s) ||
    (al_is_int(s) &&
      al_is_null(xa_air_opt_loop_blk_refs(al_vec_ref(blocks, s))) &&
      (al_len(xa_air_opt_loop_out_uses(blocks, s, al_fx_add(s, int64_t{1}), set, defs, AlMap{})) == int64_t{0}))) {
    return xa_air_opt_loop_shut_refs_p(al_tail(refs), set, blocks, blkidx, defs);
  } else {
    return nullptr;
  }
}

/// Variable operands of a name list.
[[nodiscard]] AlVal xa_air_opt_loop_name_vars(auto ns, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_loop_name_vars(
      al_tail(ns),
      al_cons(al_list(al_sym("var"), al_head(ns)), acc)
    );
  }
}

/// True when every name is defined in a body block of loop `lp` that dominates block `g`.
[[nodiscard]] AlVal xa_air_opt_loop_all_in_p(auto ns, auto g, auto lp, auto fx) {
  const auto d = al_if(al_is_null(ns), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_dblk(al_head(ns), fx); });
  if (al_is_null(ns)) {
    return true;
  } else if (al_is_int(d) &&
    al_has(al_at_c<1>(lp), d) &&
    al_truthy(xa_air_v_dom_p(d, g, al_at_c<5>(fx)))) {
    return xa_air_opt_loop_all_in_p(al_tail(ns), g, lp, fx);
  } else {
    return nullptr;
  }
}

/// Turns, in the cloned blocks, the terminator of the clone of each block id in `bids` from `br c A B` into a jump
/// along arm `arm` (1 = true arm, 2 = false arm).
[[nodiscard]] AlVal xa_air_opt_loop_force(auto cblks, auto bids, auto blocks, auto bmap, auto arm) {
  if (al_is_null(bids)) {
    return cblks;
  } else {
    const auto cn = al_get(bmap, xa_air_blk_name(al_vec_ref(blocks, al_head(bids))));
    const auto cb = xa_air_opt_loop_find_named(cblks, cn);
    const auto term = xa_air_blk_term(cb);
    const auto br_p = ((!al_is_null(term)) && al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br"));
    return xa_air_opt_loop_force(
      [&]() -> AlVal {
        if (al_truthy(br_p)) {
          return xa_air_opt_loop_replace_named(
            cblks,
            cn,
            xa_air_opt_loop_with(
              cb,
              xa_air_blk_insts(cb),
              xa_air_opt_loop_jump(al_nth(arm, xa_air_term_args(term)))
            ),
            nullptr
          );
        } else {
          return cblks;
        }
      }(),
      al_tail(bids),
      blocks,
      bmap,
      arm
    );
  }
}

/// Block ids of a check list.
[[nodiscard]] AlVal xa_air_opt_loop_ck_bids(auto cks, auto acc) {
  if (al_is_null(cks)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_loop_ck_bids(al_tail(cks), al_cons(al_nth(int64_t{0}, al_head(cks)), acc));
  }
}

/// Loop BCE versioning of one canonical loop with at least one bounds check.
[[nodiscard]] AlVal xa_air_opt_loop_bce(auto fn, auto fx, auto lp, auto iv) {
  return xa_air_opt_loop_bce_n(fn, fx, lp, iv, int64_t{1});
}

/// Loop BCE/FFI versioning of one canonical loop with at least `mn` bounds or FFI guards: returns (new-fn . header-names)
/// or nil. When every inline setter of the loop qualifies (xa-air-opt-loop-wf-plan), the dispatch also proves their
/// containers writable and the clone drops their sandbox and ownership checks with the bounds and FFI checks.
[[nodiscard]] AlVal xa_air_opt_loop_bce_n(auto fn, auto fx, auto lp, auto iv, int64_t mn) {
  const auto cks = xa_air_opt_loop_checks(al_at_c<2>(lp), lp, iv, fx, nullptr);
  const auto fcks = xa_air_opt_loop_ffi_checks(al_at_c<2>(lp), lp, iv, fx, nullptr);
  if (al_fx_add(xa_list_len(cks), xa_list_len(fcks)) < mn) {
    return nullptr;
  } else {
    const auto rg = xa_air_opt_loop_region(lp, fx);
    const auto multi_ok = al_or(
      (xa_list_len(cks) >= int64_t{2}),
      [&]() -> AlVal {
        return al_or(
          (xa_list_len(fcks) >= int64_t{2}),
          [&]() -> AlVal {
            return xa_air_opt_loop_has_clen_p(cks);
          }
        );
      }
    );
    const auto lc = xa_air_opt_loop_lcssa(lp, iv, fx, rg, AlMap{}, multi_ok);
    if (al_eq(lc, al_sym("no"))) {
      return nullptr;
    } else {
      const auto wf = xa_air_opt_loop_wf_plan(fx, lp, iv, cks, fcks);
      const auto dk = xa_air_opt_loop_disp(lp, fx, al_tail(lc));
      const auto cr = xa_air_opt_loop_bce_cond_ex(cks, fcks, wf, lp, iv, fx, dk, true);
      if (al_is_null(cr)) {
        return nullptr;
      } else {
        return xa_air_opt_loop_bce_apply(
          fn,
          fx,
          lp,
          iv,
          cks,
          fcks,
          al_head(lc),
          dk,
          cr,
          al_tail(rg),
          wf
        );
      }
    }
  }
}

/// Versioned region (set . ids): every block the header dominates when that subtree is small (its values are used
/// nowhere else, so cloning it needs no SSA repair), else the loop body plus the terminal exits entered only from it.
[[nodiscard]] AlVal xa_air_opt_loop_region(auto lp, auto fx) {
  const auto dt = xa_air_opt_loop_domtree(
    al_at_c<4>(fx),
    al_at_c<0>(lp),
    fx,
    AlMap{},
    nullptr,
    int64_t{0}
  );
  if (al_is_pair(dt)) {
    return dt;
  } else {
    return xa_air_opt_loop_sinks(
      al_at_c<2>(lp),
      lp,
      fx,
      al_at_c<1>(lp),
      al_reverse(al_at_c<2>(lp))
    );
  }
}

/// Blocks of `rpo` dominated by `h` as (set . ids), or nil above 40 blocks or 400 instructions.
[[nodiscard]] AlVal xa_air_opt_loop_domtree(auto rpo, auto h, auto fx, auto set, auto rev, int64_t ni) {
  if ((xa_list_len(rev) > int64_t{40}) || (ni > int64_t{400})) {
    return nullptr;
  } else if (al_is_null(rpo)) {
    return al_cons(set, al_reverse(rev));
  } else if (al_truthy(xa_air_v_dom_p(h, al_head(rpo), al_at_c<5>(fx)))) {
    return xa_air_opt_loop_domtree(
      al_tail(rpo),
      h,
      fx,
      al_put(set, al_head(rpo), true),
      al_cons(al_head(rpo), rev),
      al_fx_add(ni, al_len(xa_air_blk_insts(al_vec_ref(al_at_c<0>(fx), al_head(rpo)))))
    );
  } else {
    return xa_air_opt_loop_domtree(al_tail(rpo), h, fx, set, rev, ni);
  }
}

/// Tail-recursive scan of xa-air-opt-loop-region over the body ids.
[[nodiscard]] AlVal xa_air_opt_loop_sinks(auto bids, auto lp, auto fx, auto set, auto rev) {
  if (al_is_null(bids)) {
    return al_cons(set, al_reverse(rev));
  } else {
    const auto r = xa_air_opt_loop_sinks_refs(
      xa_air_opt_loop_blk_refs(al_vec_ref(al_at_c<0>(fx), al_head(bids))),
      lp,
      fx,
      set,
      rev
    );
    return xa_air_opt_loop_sinks(al_tail(bids), lp, fx, al_head(r), al_tail(r));
  }
}

/// Adds the terminal targets among `refs` whose predecessors all lie in the body to the region: returns (set . ids-rev).
/// A sink also reached from outside the body would stay reachable from the clone through that path.
[[nodiscard]] AlVal xa_air_opt_loop_sinks_refs(auto refs, auto lp, auto fx, auto set, auto rev) {
  if (al_is_null(refs)) {
    return al_cons(set, rev);
  } else {
    const auto s = al_get(al_at_c<1>(fx), al_nth(int64_t{1}, al_head(refs)));
    if (al_is_int(s) &&
      (!(al_has(set, s))) &&
      (xa_list_len(rev) < int64_t{160}) &&
      al_is_null(xa_air_opt_loop_blk_refs(al_vec_ref(al_at_c<0>(fx), s))) &&
      al_truthy(xa_air_opt_loop_all_in_set_p(al_get(al_at_c<3>(fx), s), al_at_c<1>(lp)))) {
      return xa_air_opt_loop_sinks_refs(al_tail(refs), lp, fx, al_put(set, s, true), al_cons(s, rev));
    } else {
      return xa_air_opt_loop_sinks_refs(al_tail(refs), lp, fx, set, rev);
    }
  }
}

/// True when every id of a list is in the set.
[[nodiscard]] AlVal xa_air_opt_loop_all_in_set_p(auto ids, auto set) {
  if (al_is_null(ids)) {
    return true;
  } else if (al_has(set, al_head(ids))) {
    return xa_air_opt_loop_all_in_set_p(al_tail(ids), set);
  } else {
    return nullptr;
  }
}

/// Rewriting half of xa-air-opt-loop-bce: clones the loop (after the exit repair `rm`), forces the checks, the IV
/// overflow branches and the planned setter sites (`wf`) of the clone, and routes the preheader through the dispatch:
/// its first block sends short trips to the original loop, its second block (marked `lv-wdisp` under a writable plan,
/// for the ACR revocation xa-air-opt-loop-unforce-fn) picks the clone when every term `cr` holds.
/// Inside a BCE fast clone whose tagged fixnum IV `ivp` has proven no-overflow `iv + c` (`lim + c > lim` in dispatch),
/// emit `(= (iv_sar0 i64) (l.sar iv_x 3))` in cloned header `fh` and rewrite every `(l.sar (l.add y (i 8*K)) 3)`
/// (where `y` is `iv_x` or `(l.val.bits ivp)` and `0 < 8*K <= c`) to `(l.add iv_sar0 (i K))`, unlocking `l.loadx`/`l.storex`
/// immediate displacement folding in `xa-air-opt-l-idx-disp-fn`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_iv_sar_collect(auto blks, auto ivp, auto ivx, int64_t c, auto bits_m, auto add_m) {
  if (al_is_null(blks)) {
    return al_cons(bits_m, add_m);
  } else {
    const auto insts = xa_air_blk_insts(al_head(blks));
    const auto r = xa_air_opt_loop_iv_sar_cinsts(
      insts,
      int64_t{0},
      al_len(insts),
      ivp,
      ivx,
      c,
      bits_m,
      add_m
    );
    return xa_air_opt_loop_iv_sar_collect(al_tail(blks), ivp, ivx, c, al_head(r), al_tail(r));
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_loop_iv_sar_cinsts(std::vector<AlVal> insts, int64_t i, int64_t n, auto ivp, auto ivx, int64_t c, auto bits_m, auto add_m) {
  if (i >= n) {
    return al_cons(bits_m, add_m);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto d0 = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    if ((!al_is_null(d0)) &&
      al_equal(op, "l.val.bits") &&
      al_is_pair(as) &&
      al_is_null(al_tail(as)) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_head(as)), ivp)) {
      return xa_air_opt_loop_iv_sar_cinsts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        ivp,
        ivx,
        c,
        al_put(bits_m, d0, true),
        add_m
      );
    } else if ((!al_is_null(d0)) &&
      al_equal(op, "l.add") &&
      al_is_pair(as) &&
      al_is_pair(al_tail(as)) &&
      al_is_null(al_tail(al_tail(as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_truthy([&]() -> AlVal {
        const auto vn = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
        const auto m = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
        return al_and(
          (al_equal(vn, ivx) || al_has(bits_m, vn)),
          [&]() -> AlVal {
            return al_and(
              al_is_int(m),
              [&]() -> AlVal {
                return al_and(
                  (!al_is_f64(m)),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_l_fixnum_fits(m),
                      [&]() -> AlVal {
                        return ((m > int64_t{0}) && (m <= c) && ((m & int64_t{7}) == int64_t{0}));
                      }
                    );
                  }
                );
              }
            );
          }
        );
      }())) {
      return xa_air_opt_loop_iv_sar_cinsts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        ivp,
        ivx,
        c,
        bits_m,
        al_put(add_m, d0, al_shr(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3}))
      );
    } else {
      return xa_air_opt_loop_iv_sar_cinsts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        ivp,
        ivx,
        c,
        bits_m,
        add_m
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_loop_iv_sar_rw_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto ivx, auto sar0, auto bits_m, auto add_m, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }), chg);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto ok = (al_equal(op, "l.sar") &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "i64") &&
      al_is_pair(as) &&
      al_is_pair(al_tail(as)) &&
      al_is_null(al_tail(al_tail(as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3}));
    const auto sn = al_if(al_truthy(ok), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{0}, as)); }, [&]() { return nullptr; });
    const auto k = [&]() -> AlVal {
      if (!al_truthy(ok)) {
        return nullptr;
      } else if (al_has(add_m, sn)) {
        return al_get(add_m, sn);
      } else if (al_equal(sn, ivx) || al_has(bits_m, sn)) {
        return int64_t{0};
      } else {
        return nullptr;
      }
    }();
    const auto nins = [&]() -> AlVal {
      if (al_is_null(k)) {
        return ins;
      } else {
        return xa_air_mk_inst(
          ds,
          "l.add",
          al_list(al_list(al_sym("var"), sar0), al_list(al_sym("imm-i"), k)),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
      }
    }();
    const auto chg1 = al_or(chg, [&]() -> AlVal { return (!al_is_null(k)); });
    return xa_air_opt_loop_iv_sar_rw_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      ivx,
      sar0,
      bits_m,
      add_m,
      [&]() -> AlVal {
        if (al_truthy(chg)) {
          return al_cons(nins, acc);
        } else if (!al_is_null(k)) {
          return al_cons(nins, xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr));
        } else {
          return nullptr;
        }
      }(),
      chg1
    );
  }
}

/// Rewrite `(l.sar ... 3)` only in cloned blocks strictly dominated by the loop guard's continuing arm (`ok-blks`),
/// never in `fh`, pre-guard spine blocks, or loop-termination exit blocks where `iv >= lim` can wrap `iv + 8*K`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_iv_sar_rw_blks(auto blks, auto fh, auto ok_blks, auto ivx, auto sar0, auto bits_m, auto add_m, auto acc, auto chg) {
  if (al_is_null(blks)) {
    return al_cons(al_reverse(acc), chg);
  } else {
    const auto blk = al_head(blks);
    const auto bn = xa_air_blk_name(blk);
    const auto insts = xa_air_blk_insts(blk);
    if (al_equal(bn, fh) || (!(al_has(ok_blks, bn)))) {
      return xa_air_opt_loop_iv_sar_rw_blks(
        al_tail(blks),
        fh,
        ok_blks,
        ivx,
        sar0,
        bits_m,
        add_m,
        al_cons(blk, acc),
        chg
      );
    } else {
      const auto r = xa_air_opt_loop_iv_sar_rw_insts(
        insts,
        int64_t{0},
        al_len(insts),
        ivx,
        sar0,
        bits_m,
        add_m,
        nullptr,
        nullptr
      );
      const auto nblk = [&]() -> AlVal {
        if (al_truthy(al_tail(r))) {
          return xa_air_mk_blk(
            xa_air_blk_id(blk),
            bn,
            xa_air_blk_params(blk),
            al_head(r),
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
          );
        } else {
          return blk;
        }
      }();
      return xa_air_opt_loop_iv_sar_rw_blks(
        al_tail(blks),
        fh,
        ok_blks,
        ivx,
        sar0,
        bits_m,
        add_m,
        al_cons(nblk, acc),
        al_or(chg, [&]() -> AlVal { return al_tail(r); })
      );
    }
  }
}

/// Cloned block names whose original block in `rids` is dominated by the loop guard's continuing arm `ti`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_iv_sar_ok_blks(auto rids, auto ti, auto blocks, auto idom, auto bmap, auto acc) {
  if (al_is_null(rids)) {
    return acc;
  } else {
    const auto b = al_head(rids);
    const auto cn = al_if(al_truthy(xa_air_v_dom_p(ti, b, idom)), [&]() { return al_get(bmap, xa_air_blk_name(al_vec_ref(blocks, b))); }, [&]() { return nullptr; });
    return xa_air_opt_loop_iv_sar_ok_blks(
      al_tail(rids),
      ti,
      blocks,
      idom,
      bmap,
      al_if(al_is_null(cn), [&]() { return acc; }, [&]() { return al_put(acc, cn, true); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_loop_iv_sar_ins_hdr(auto blks, auto fh, auto ivx, auto sar0, auto acc) {
  if (al_is_null(blks)) {
    return al_reverse(acc);
  } else {
    const auto blk = al_head(blks);
    if (!(al_equal(xa_air_blk_name(blk), fh))) {
      return xa_air_opt_loop_iv_sar_ins_hdr(al_tail(blks), fh, ivx, sar0, al_cons(blk, acc));
    } else {
      const auto insts = xa_air_blk_insts(blk);
      const auto sins = xa_air_mk_inst(
        al_list(al_list(sar0, "i64")),
        "l.sar",
        al_list(al_list(al_sym("var"), ivx), al_list(al_sym("imm-i"), int64_t{3})),
        nullptr,
        nullptr,
        nullptr
      );
      const auto ninsts = xa_air_list_to_vec(al_reverse(al_cons(sins, xa_air_opt_gvn_prefix(insts, int64_t{0}, al_len(insts), nullptr))));
      const auto nblk = xa_air_mk_blk(
        xa_air_blk_id(blk),
        fh,
        xa_air_blk_params(blk),
        ninsts,
        xa_air_blk_term(blk),
        xa_air_blk_attrs(blk)
      );
      return xa_air_opt_loop_iv_sar_ins_hdr(al_tail(blks), fh, ivx, sar0, al_cons(nblk, acc));
    }
  }
}

/// Locate block named `nm` in list `blks`, else nil.
// local
[[nodiscard]] AlVal xa_air_opt_loop_find_blk(auto blks, auto nm) {
  if (al_is_null(blks)) {
    return nullptr;
  } else if (al_equal(xa_air_blk_name(al_head(blks)), nm)) {
    return al_head(blks);
  } else {
    return xa_air_opt_loop_find_blk(al_tail(blks), nm);
  }
}

/// Locate the first `(= (dst i64) (l.val.bits ivp))` destination name in `insts[i..n)`, else nil.
[[nodiscard]] AlVal xa_air_opt_loop_find_ivx(std::vector<AlVal> insts, int64_t i, int64_t n, auto ivp) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    if (al_equal(al_str(xa_air_inst_op(ins)), "l.val.bits") &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_is_pair(as) &&
      al_is_null(al_tail(as)) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_head(as)), ivp)) {
      return xa_air_v_dst_name(al_head(ds));
    } else {
      return xa_air_opt_loop_find_ivx(insts, al_fx_add(i, int64_t{1}), n, ivp);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_loop_fold_iv_sar(auto cblks, auto fh, auto iv, auto fn, auto fx, auto rids, auto bmap, auto taken) {
  const auto pval = al_at_c<2>(iv);
  const auto c = al_at_c<5>(iv);
  const auto pidx = al_at_c<0>(iv);
  const auto ti = al_get(al_at_c<1>(fx), al_nth(int64_t{1}, al_at_c<6>(iv)));
  const auto fblk = al_if((al_truthy(pval) && (c > int64_t{8}) && al_is_int(ti)), [&]() { return xa_air_opt_loop_find_blk(cblks, fh); }, [&]() { return nullptr; });
  const auto fps = al_if(al_is_null(fblk), [&]() { return nullptr; }, [&]() { return xa_air_blk_params(fblk); });
  const auto ivp = al_if((al_is_pair(fps) && (pidx >= int64_t{0}) && (pidx < xa_list_len(fps))), [&]() { return xa_air_v_dst_name(al_nth(pidx, fps)); }, [&]() { return nullptr; });
  const auto ivx = [&]() -> AlVal {
    if (al_is_null(ivp)) {
      return nullptr;
    } else {
      const auto fi = xa_air_blk_insts(fblk);
      return xa_air_opt_loop_find_ivx(fi, int64_t{0}, al_len(fi), ivp);
    }
  }();
  if (al_is_null(ivp) || al_is_null(ivx)) {
    return cblks;
  } else {
    const auto ok_blks = xa_air_opt_loop_iv_sar_ok_blks(rids, ti, al_at_c<0>(fx), al_at_c<5>(fx), bmap, AlMap{});
    const auto col = al_if((al_len(ok_blks) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_iv_sar_collect(cblks, ivp, ivx, c, al_put(AlMap{}, ivx, true), AlMap{}); });
    const auto bits_m = al_if(al_is_null(col), [&]() { return nullptr; }, [&]() { return al_head(col); });
    const auto add_m = al_if(al_is_null(col), [&]() { return nullptr; }, [&]() { return al_tail(col); });
    if (al_is_null(add_m) || (al_len(add_m) == int64_t{0})) {
      return cblks;
    } else {
      const auto sar0 = xa_air_opt_loop_fresh_blk("lv_s", "", int64_t{0}, xa_air_fn_valtbl(fn), taken);
      const auto rw = xa_air_opt_loop_iv_sar_rw_blks(
        cblks,
        fh,
        ok_blks,
        ivx,
        sar0,
        bits_m,
        add_m,
        nullptr,
        nullptr
      );
      if (al_truthy(al_tail(rw))) {
        return xa_air_opt_loop_iv_sar_ins_hdr(al_head(rw), fh, ivx, sar0, nullptr);
      } else {
        return cblks;
      }
    }
  }
}

/// Stamp `"lv-bce-fh"` on BCE fast-clone header `fh` (whose dispatch proved `lim + c > lim` and `B0 < lim`).
// local
[[nodiscard]] AlVal xa_air_opt_loop_tag_bce_fh(auto blks, auto fh, auto acc) {
  if (al_is_null(blks)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(blks);
    const auto b1 = [&]() -> AlVal {
      if (al_equal(xa_air_blk_name(b), fh)) {
        return xa_air_mk_blk(
          xa_air_blk_id(b),
          xa_air_blk_name(b),
          xa_air_blk_params(b),
          xa_air_blk_insts(b),
          xa_air_blk_term(b),
          al_cons("lv-bce-fh", xa_air_blk_attrs(b))
        );
      } else {
        return b;
      }
    }();
    return xa_air_opt_loop_tag_bce_fh(al_tail(blks), fh, al_cons(b1, acc));
  }
}

/// Emit dispatch blocks + fast clone for one BCE'd loop.
[[nodiscard]] AlVal xa_air_opt_loop_bce_apply(auto fn, auto fx, auto lp, auto iv, auto cks, auto fcks, auto rm, auto dk, auto cr, auto rids, auto wf) {
  const auto blocks = al_at_c<0>(fx);
  const auto ms = al_at_c<3>(cr);
  const auto cl = xa_air_opt_loop_clone(
    xa_air_opt_loop_cur_blks(rids, rm, blocks, nullptr),
    fx,
    "_lf",
    al_at_c<1>(ms)
  );
  const auto bmap = al_at_c<1>(cl);
  const auto cb1 = xa_air_opt_loop_ffi_force(
    fcks,
    xa_air_opt_loop_force(
      al_at_c<0>(cl),
      xa_air_opt_loop_ck_bids(cks, nullptr),
      blocks,
      bmap,
      int64_t{1}
    ),
    blocks,
    bmap
  );
  const auto cb2 = xa_air_opt_loop_force(cb1, al_at_c<9>(iv), blocks, bmap, int64_t{2});
  const auto hn = al_at_c<5>(lp);
  const auto fh = al_get(bmap, hn);
  const auto cb3a = [&]() -> AlVal {
    if (al_is_null(wf)) {
      return cb2;
    } else {
      return xa_air_opt_loop_mark_fh(
        xa_air_opt_loop_wf_force(
          al_nth(int64_t{0}, wf),
          cb2,
          blocks,
          bmap,
          al_nth(int64_t{3}, wf)
        ),
        fh
      );
    }
  }();
  const auto cb3b = xa_air_opt_loop_eq_to_u(cb3a, lp, iv, dk, fx, blocks, bmap, al_at_c<2>(cl));
  const auto cb3c = xa_air_opt_loop_fold_iv_sar(cb3b, fh, iv, fn, fx, rids, bmap, al_at_c<3>(cl));
  const auto cb3d = xa_air_opt_loop_fold_cks_sar(
    cb3c,
    fh,
    al_get(bmap, al_nth(int64_t{1}, al_at_c<6>(iv))),
    cks,
    al_at_c<2>(cl),
    fx
  );
  const auto cb3 = xa_air_opt_loop_tag_bce_fh(cb3d, fh, nullptr);
  const auto dps = xa_air_opt_loop_param_vars(al_at_c<1>(dk), nullptr);
  const auto sp = xa_air_opt_loop_split(al_reverse(al_at_c<0>(ms)), al_at_c<2>(cr), nullptr);
  const auto tn = xa_air_opt_loop_fresh_blk(
    al_at_c<0>(dk),
    "_t",
    int64_t{0},
    al_at_c<1>(fx),
    al_at_c<3>(cl)
  );
  const auto d0 = xa_air_mk_blk(
    int64_t{-1},
    al_at_c<0>(dk),
    al_at_c<1>(dk),
    xa_air_list_to_vec(al_head(sp)),
    xa_air_mk_term(
      "br",
      al_list(
        al_at_c<1>(cr),
        al_list(al_sym("blk-ref"), hn, dps),
        al_list(al_sym("blk-ref"), tn, nullptr)
      ),
      nullptr,
      nullptr
    ),
    nullptr
  );
  const auto d1 = xa_air_mk_blk(
    int64_t{-1},
    tn,
    nullptr,
    xa_air_list_to_vec(al_tail(sp)),
    xa_air_mk_term(
      "br",
      al_list(
        al_at_c<0>(cr),
        al_list(al_sym("blk-ref"), fh, dps),
        al_list(al_sym("blk-ref"), hn, dps)
      ),
      nullptr,
      nullptr
    ),
    al_if(al_is_null(wf), [&]() { return nullptr; }, [&]() { return al_list("lv-wdisp"); })
  );
  return al_cons(xa_air_opt_loop_assemble(fn, fx, lp, rm, al_cons(d0, al_cons(d1, cb3)), al_at_c<0>(dk)), al_list(hn, fh));
}

/// True when `rtn` names a packed setter routine (`rt_fbip_*_vec_set`, `rt_b_*_vec_set` of the five packed kinds): it
/// stores in place and returns its vector, returns a copy of the same length, or raises.
[[nodiscard]] AlVal xa_air_opt_loop_set_rt_p(auto rtn) {
  return (al_is_str(rtn) &&
    (al_equal(rtn, "rt_fbip_i64_vec_set") ||
      al_equal(rtn, "rt_fbip_f64_vec_set") ||
      al_equal(rtn, "rt_fbip_i32_vec_set") ||
      al_equal(rtn, "rt_fbip_f32_vec_set") ||
      al_equal(rtn, "rt_fbip_u8_vec_set") ||
      al_equal(rtn, "rt_fbip_u8_vec_set_u16") ||
      al_equal(rtn, "rt_fbip_u8_vec_set_u32") ||
      al_equal(rtn, "rt_fbip_u8_vec_set_u56") ||
      al_equal(rtn, "rt_b_i64_vec_set") ||
      al_equal(rtn, "rt_b_f64_vec_set") ||
      al_equal(rtn, "rt_b_i32_vec_set") ||
      al_equal(rtn, "rt_b_f32_vec_set") ||
      al_equal(rtn, "rt_b_u8_vec_set") ||
      al_equal(rtn, "rt_b_u8_vec_set_u16") ||
      al_equal(rtn, "rt_b_u8_vec_set_u32") ||
      al_equal(rtn, "rt_b_u8_vec_set_u56")));
}

/// Arguments at parameter index `j` of the edges from the blocks `preds` into the block named `bname`, consed onto
/// `acc`, or 'no when an index is out of range or a predecessor has no single edge there.
[[nodiscard]] AlVal xa_air_opt_loop_in_args(int64_t j, auto preds, auto blocks, auto bname, auto acc) {
  if (al_is_null(preds)) {
    return acc;
  } else {
    const auto al = xa_air_opt_loop_edge_args(al_vec_ref(blocks, al_head(preds)), bname);
    if ((j < int64_t{0}) || al_eq(al, al_sym("no")) || (j >= xa_list_len(al))) {
      return al_sym("no");
    } else {
      return xa_air_opt_loop_in_args(j, al_tail(preds), blocks, bname, al_cons(al_nth(j, al), acc));
    }
  }
}

/// Operands whose length the value `vn` of loop `lp` has (see xa-air-opt-loop-leneq-p), or 'no.
[[nodiscard]] AlVal xa_air_opt_loop_leneq_srcs(auto vn, auto lp, auto fx) {
  const auto site = xa_air_opt_licm_site(vn, al_at_c<2>(fx), al_at_c<0>(fx));
  const auto b = al_if(al_is_pair(site), [&]() { return al_nth(int64_t{0}, site); }, [&]() { return nullptr; });
  const auto ins = al_if(al_is_pair(site), [&]() { return al_nth(int64_t{1}, site); }, [&]() { return nullptr; });
  const auto op = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_inst_op(ins)); });
  const auto args = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
  if (al_is_null(b) || (!(al_has(al_at_c<1>(lp), b)))) {
    return al_sym("no");
  } else if (al_is_null(ins)) {
    if (b == al_at_c<0>(lp)) {
      return al_sym("no");
    } else {
      const auto blk = al_vec_ref(al_at_c<0>(fx), b);
      return xa_air_opt_loop_in_args(
        xa_air_opt_loop_param_idx(xa_air_blk_params(blk), vn, int64_t{0}),
        al_get(al_at_c<3>(fx), b),
        al_at_c<0>(fx),
        xa_air_blk_name(blk),
        nullptr
      );
    }
  } else if ((al_equal(op, "h.refine") || al_equal(op, "l.copy")) && al_is_pair(args)) {
    return al_list(al_head(args));
  } else if (al_equal(op, "call.rt") &&
    (xa_list_len(args) >= int64_t{2}) &&
    al_truthy(xa_air_opt_loop_set_rt_p(xa_air_v_callee_name(args)))) {
    return al_list(al_nth(int64_t{1}, args));
  } else {
    return al_sym("no");
  }
}

/// True when every operand of the worklist `ws` has the length of header parameter `pn` on every path of one
/// iteration: `pn` itself, or a value all of whose sources (xa-air-opt-loop-leneq-srcs) do. `seen` skips values already
/// expanded; at most 48 values are examined.
[[nodiscard]] AlVal xa_air_opt_loop_leneq_p(auto ws, auto pn, auto lp, auto fx, auto seen, int64_t n) {
  if (al_is_null(ws)) {
    return true;
  } else if ((n > int64_t{48}) || (!al_truthy(xa_air_opt_licm_var_p(al_head(ws))))) {
    return nullptr;
  } else if (al_equal(al_nth(int64_t{1}, al_head(ws)), pn) ||
    al_has(seen, al_nth(int64_t{1}, al_head(ws)))) {
    return xa_air_opt_loop_leneq_p(al_tail(ws), pn, lp, fx, seen, n);
  } else {
    const auto nx = xa_air_opt_loop_leneq_srcs(al_nth(int64_t{1}, al_head(ws)), lp, fx);
    if (al_eq(nx, al_sym("no"))) {
      return nullptr;
    } else {
      return xa_air_opt_loop_leneq_p(
        al_append(nx, al_tail(ws)),
        pn,
        lp,
        fx,
        al_put(seen, al_nth(int64_t{1}, al_head(ws)), true),
        al_fx_add(n, int64_t{1})
      );
    }
  }
}

/// True when header parameter `pn` of loop `lp` holds a packed vector of one length on every iteration: it carries a
/// packed kind fact and its latch argument is length-equal to it (xa-air-opt-loop-leneq-p).
[[nodiscard]] AlVal xa_air_opt_loop_lenstable_p(auto pn, auto lp, auto fx) {
  const auto k = xa_air_opt_loop_param_idx(
    xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp))),
    pn,
    int64_t{0}
  );
  return al_and(
    (k >= int64_t{0}),
    [&]() -> AlVal {
      return al_and(
        xa_air_opt_licm_pvec_kind_p(xa_air_opt_licm_facts_of(pn, al_at_c<2>(fx))),
        [&]() -> AlVal {
          return xa_air_opt_loop_leneq_p(
            al_list(al_nth(k, al_at_c<6>(lp))),
            pn,
            lp,
            fx,
            AlMap{},
            int64_t{0}
          );
        }
      );
    }
  );
}

/// Length-stable header parameter P of loop `lp` (xa-air-opt-loop-lenstable-p), covered by the parameter map `am`,
/// whose length the vector V of the load `(l.load (type i64) V (i 3))` (`op`, `args`) has on every path, else nil:
/// the word then materializes from P's entry. V is P or length-equal to it (xa-air-opt-loop-leneq-p), as a setter
/// chain's later updates are; every such value is a vector of P's packed kind (a setter returns its vector or a copy
/// of it, or raises), so offset 3 is its length word even when V itself carries no kind fact.
[[nodiscard]] AlVal xa_air_opt_loop_stable_len_hp(auto op, auto args, auto lp, auto fx, auto am) {
  if (al_equal(op, "l.load") &&
    (xa_list_len(args) == int64_t{3}) &&
    al_is_pair(al_nth(int64_t{0}, args)) &&
    al_eq(al_head(al_nth(int64_t{0}, args)), al_sym("imm-type")) &&
    al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, args))), "i64") &&
    al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{1}, args))) &&
    al_equal(xa_air_opt_loop_imm(al_nth(int64_t{2}, args)), int64_t{3})) {
    return xa_air_opt_loop_len_hp(
      xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp))),
      al_nth(int64_t{1}, args),
      lp,
      fx,
      am
    );
  } else {
    return nullptr;
  }
}

/// First header parameter of `ps` that `am` covers, that is length-stable, and that operand `v` is length-equal to.
[[nodiscard]] AlVal xa_air_opt_loop_len_hp(auto ps, auto v, auto lp, auto fx, auto am) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto pn = al_nth(int64_t{0}, al_head(ps));
    return al_and(
      al_has(am, pn),
      [&]() -> AlVal {
        return al_and(
          xa_air_opt_loop_lenstable_p(pn, lp, fx),
          [&]() -> AlVal {
            return xa_air_opt_loop_leneq_p(al_list(v), pn, lp, fx, AlMap{}, int64_t{0});
          }
        );
      }
    );
  }())) {
    return al_nth(int64_t{0}, al_head(ps));
  } else {
    return xa_air_opt_loop_len_hp(al_tail(ps), v, lp, fx, am);
  }
}

/// Forcing map `m` with arm `arm` (1 true, 2 false) set for every block id of `ids`.
[[nodiscard]] AlVal xa_air_opt_loop_fmap_arm(auto ids, auto arm, auto m) {
  if (al_is_null(ids)) {
    return m;
  } else {
    return xa_air_opt_loop_fmap_arm(al_tail(ids), arm, al_put(m, al_head(ids), arm));
  }
}

/// Forcing map `m` with the check block H and the probe block W of every site forced to their pass arm (1).
[[nodiscard]] AlVal xa_air_opt_loop_fmap_sites(auto sites, auto m) {
  if (al_is_null(sites)) {
    return m;
  } else {
    return xa_air_opt_loop_fmap_sites(
      al_tail(sites),
      al_put(al_put(m, al_nth(int64_t{0}, al_head(sites)), int64_t{1}), al_nth(int64_t{1}, al_head(sites)), int64_t{1})
    );
  }
}

/// Block ids of the block references `refs` pushed onto the worklist `wl`.
[[nodiscard]] AlVal xa_air_opt_loop_ref_ids(auto refs, auto blkidx, auto wl) {
  if (al_is_null(refs)) {
    return wl;
  } else {
    return xa_air_opt_loop_ref_ids(
      al_tail(refs),
      blkidx,
      al_cons(al_get(blkidx, al_nth(int64_t{1}, al_head(refs))), wl)
    );
  }
}

/// Blocks of the body set `body` reachable from the worklist `wl` when each block of the forcing map `fm` follows only
/// the forced arm of its `br`: a set.
[[nodiscard]] AlVal xa_air_opt_loop_reach(auto wl, auto fm, auto blocks, auto blkidx, auto body, auto seen) {
  if (al_is_null(wl)) {
    return seen;
  } else if ((!al_is_int(al_head(wl))) || al_has(seen, al_head(wl)) || (!(al_has(body, al_head(wl))))) {
    return xa_air_opt_loop_reach(al_tail(wl), fm, blocks, blkidx, body, seen);
  } else {
    const auto b = al_head(wl);
    const auto term = xa_air_blk_term(al_vec_ref(blocks, b));
    const auto arm = al_get(fm, b);
    const auto refs = [&]() -> AlVal {
      if (al_is_int(arm) &&
        (!al_is_null(term)) &&
        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br") &&
        (xa_list_len(xa_air_term_args(term)) == int64_t{3})) {
        return al_list(al_nth(arm, xa_air_term_args(term)));
      } else {
        return xa_air_opt_loop_blk_refs(al_vec_ref(blocks, b));
      }
    }();
    return xa_air_opt_loop_reach(
      xa_air_opt_loop_ref_ids(refs, blkidx, al_tail(wl)),
      fm,
      blocks,
      blkidx,
      body,
      al_put(seen, b, true)
    );
  }
}

/// True when every instruction of insts[i..n) keeps a pwf proof (xa-air-pwf-safe-inst-p).
[[nodiscard]] AlVal xa_air_opt_loop_safe_insts_p(auto insts, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if (al_truthy(xa_air_pwf_safe_inst_p(al_vec_ref(insts, i)))) {
    return xa_air_opt_loop_safe_insts_p(insts, al_fx_add(i, int64_t{1}), n);
  } else {
    return nullptr;
  }
}

/// True when every instruction of the blocks `ids` keeps a pwf proof.
[[nodiscard]] AlVal xa_air_opt_loop_safe_blks_p(auto ids, auto blocks) {
  if (al_is_null(ids)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, al_head(ids)));
    return xa_air_opt_loop_safe_insts_p(insts, int64_t{0}, al_len(insts));
  }())) {
    return xa_air_opt_loop_safe_blks_p(al_tail(ids), blocks);
  } else {
    return nullptr;
  }
}

/// The ids of `ids` in the set `rs`.
[[nodiscard]] AlVal xa_air_opt_loop_in_set(auto ids, auto rs, auto acc) {
  if (al_is_null(ids)) {
    return al_reverse(acc);
  } else if (al_has(rs, al_head(ids))) {
    return xa_air_opt_loop_in_set(al_tail(ids), rs, al_cons(al_head(ids), acc));
  } else {
    return xa_air_opt_loop_in_set(al_tail(ids), rs, acc);
  }
}

/// Header parameter that the value `v` is on every path reachable under the forcing (the set `rs`), or nil: `v` itself
/// when it is a length-stable header parameter, else, for a parameter of a non-header body block, the one such
/// parameter that every reachable in-edge passes (at most 8 joins deep).
[[nodiscard]] AlVal xa_air_opt_loop_ident(auto v, auto lp, auto fx, auto rs, int64_t n) {
  const auto site = xa_air_opt_licm_site(v, al_at_c<2>(fx), al_at_c<0>(fx));
  const auto b = al_if(al_is_pair(site), [&]() { return al_nth(int64_t{0}, site); }, [&]() { return nullptr; });
  if (al_is_null(b) || (!(al_is_null(al_nth(int64_t{1}, site)))) || (n > int64_t{8})) {
    return nullptr;
  } else if (b == al_at_c<0>(lp)) {
    if (al_truthy(xa_air_opt_loop_lenstable_p(v, lp, fx))) {
      return v;
    } else {
      return nullptr;
    }
  } else if (!(al_has(al_at_c<1>(lp), b))) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(al_at_c<0>(fx), b);
    const auto as = xa_air_opt_loop_in_args(
      xa_air_opt_loop_param_idx(xa_air_blk_params(blk), v, int64_t{0}),
      xa_air_opt_loop_in_set(al_get(al_at_c<3>(fx), b), rs, nullptr),
      al_at_c<0>(fx),
      xa_air_blk_name(blk),
      nullptr
    );
    if (al_eq(as, al_sym("no")) || al_is_null(as)) {
      return nullptr;
    } else {
      return xa_air_opt_loop_ident_all(as, lp, fx, rs, al_fx_add(n, int64_t{1}), nullptr);
    }
  }
}

/// Common header parameter (xa-air-opt-loop-ident) of the operands `as` (seeded by `hp`), or nil.
[[nodiscard]] AlVal xa_air_opt_loop_ident_all(auto as, auto lp, auto fx, auto rs, int64_t n, auto hp) {
  if (al_is_null(as)) {
    return hp;
  } else {
    const auto h1 = al_if(al_truthy(xa_air_opt_licm_var_p(al_head(as))), [&]() { return xa_air_opt_loop_ident(al_nth(int64_t{1}, al_head(as)), lp, fx, rs, n); }, [&]() { return nullptr; });
    if (al_is_null(h1) || ((!al_is_null(hp)) && (!(al_equal(h1, hp))))) {
      return nullptr;
    } else {
      return xa_air_opt_loop_ident_all(al_tail(as), lp, fx, rs, n, h1);
    }
  }
}

/// True when the string `s` is an element of the list `xs`.
[[nodiscard]] AlVal xa_air_opt_loop_str_mem_p(auto s, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(s, al_head(xs))) {
    return true;
  } else {
    return xa_air_opt_loop_str_mem_p(s, al_tail(xs));
  }
}

/// Distinct container header parameters of `sites` (xa-air-opt-loop-ident under the reachable set `rs`) consed onto
/// `acc`, or 'no when some container is not one or its latch argument is not that very parameter.
[[nodiscard]] AlVal xa_air_opt_loop_wf_hps(auto sites, auto lp, auto fx, auto rs, auto acc) {
  if (al_is_null(sites)) {
    return acc;
  } else {
    const auto hp = xa_air_opt_loop_ident(al_nth(int64_t{4}, al_head(sites)), lp, fx, rs, int64_t{0});
    const auto k = [&]() -> AlVal {
      if (al_is_null(hp)) {
        return int64_t{-1};
      } else {
        return xa_air_opt_loop_param_idx(
          xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp))),
          hp,
          int64_t{0}
        );
      }
    }();
    const auto la = al_if((k < int64_t{0}), [&]() { return nullptr; }, [&]() { return al_nth(k, al_at_c<6>(lp)); });
    if (al_is_null(hp) ||
      (!al_truthy(xa_air_opt_licm_var_p(la))) ||
      (!(al_equal(al_if(al_equal(al_nth(int64_t{1}, la), hp), [&]() { return hp; }, [&]() { return xa_air_opt_loop_ident(al_nth(int64_t{1}, la), lp, fx, rs, int64_t{0}); }), hp)))) {
      return al_sym("no");
    } else if (al_truthy(xa_air_opt_loop_str_mem_p(hp, acc))) {
      return xa_air_opt_loop_wf_hps(al_tail(sites), lp, fx, rs, acc);
    } else {
      return xa_air_opt_loop_wf_hps(al_tail(sites), lp, fx, rs, al_cons(hp, acc));
    }
  }
}

/// Setter sites (pwf records `(h w p f v kind guards)`) of the body blocks `bids` consed onto `acc`, or 'no when one has
/// subtag guards (an unproven container kind) or a block outside the body set `body`.
[[nodiscard]] AlVal xa_air_opt_loop_wf_sites(auto bids, auto blocks, auto preds, auto defs, auto uses, auto blkidx, auto body, auto acc) {
  if (al_is_null(bids)) {
    return acc;
  } else {
    const auto s = xa_air_pwf_site(blocks, al_head(bids), preds, defs, uses, blkidx);
    if (al_is_null(s)) {
      return xa_air_opt_loop_wf_sites(al_tail(bids), blocks, preds, defs, uses, blkidx, body, acc);
    } else if ((!(al_is_null(al_nth(int64_t{6}, s)))) ||
      (!(al_has(body, al_nth(int64_t{0}, s)))) ||
      (!(al_has(body, al_nth(int64_t{2}, s)))) ||
      (!(al_has(body, al_nth(int64_t{3}, s))))) {
      return al_sym("no");
    } else {
      return xa_air_opt_loop_wf_sites(
        al_tail(bids),
        blocks,
        preds,
        defs,
        uses,
        blkidx,
        body,
        al_cons(s, acc)
      );
    }
  }
}

/// Map from each site's check block H to the length of its trailing single-use sandbox test (xa-air-pwf-sb-tail),
/// which the forced clone drops.
[[nodiscard]] AlVal xa_air_opt_loop_hdrop(auto sites, auto blocks, auto uses, auto m) {
  if (al_is_null(sites)) {
    return m;
  } else {
    const auto h = al_nth(int64_t{0}, al_head(sites));
    const auto hb = al_vec_ref(blocks, h);
    return xa_air_opt_loop_hdrop(
      al_tail(sites),
      blocks,
      uses,
      al_put(m, h, xa_air_pwf_sb_tail(
        xa_air_blk_insts(hb),
        xa_air_pwf_var(al_head(xa_air_term_args(xa_air_blk_term(hb)))),
        uses
      ))
    );
  }
}

/// Writable-versioning plan (sites hps fmap hdrop) of a loop with bounds checks `cks`, or nil (see the section
/// header): the body's setter sites, their distinct container parameters, the forcing map and the check-block test
/// lengths (xa-air-opt-loop-hdrop).
[[nodiscard]] AlVal xa_air_opt_loop_wf_plan(auto fx, auto lp, auto iv, auto cks, auto fcks) {
  const auto blocks = al_at_c<0>(fx);
  const auto nb = al_len(blocks);
  const auto blkidx = al_at_c<1>(fx);
  const auto any = xa_air_pwf_any_probe_p(blocks, int64_t{0}, nb);
  const auto preds = al_if(al_truthy(any), [&]() { return al_head(xa_air_pwf_cfg(blocks, int64_t{0}, nb, blkidx, AlMap{}, AlMap{})); }, [&]() { return nullptr; });
  const auto uses = al_if(al_truthy(any), [&]() { return xa_air_pwf_uses(blocks, int64_t{0}, nb, AlMap{}); }, [&]() { return nullptr; });
  const auto sites = [&]() -> AlVal {
    if (al_truthy(any)) {
      return xa_air_opt_loop_wf_sites(
        al_at_c<2>(lp),
        blocks,
        preds,
        xa_air_pwf_defs(blocks, int64_t{0}, nb, nullptr, int64_t{0}, AlMap{}),
        uses,
        blkidx,
        al_at_c<1>(lp),
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(sites) || al_eq(sites, al_sym("no"))) {
    return nullptr;
  } else {
    const auto fm = xa_air_opt_loop_fmap_sites(
      sites,
      xa_air_opt_loop_ffi_fmap(
        fcks,
        xa_air_opt_loop_fmap_arm(
          xa_air_opt_loop_ck_bids(cks, nullptr),
          int64_t{1},
          xa_air_opt_loop_fmap_arm(al_at_c<9>(iv), int64_t{2}, AlMap{})
        )
      )
    );
    const auto rs = xa_air_opt_loop_reach(
      al_list(al_at_c<0>(lp)),
      fm,
      blocks,
      blkidx,
      al_at_c<1>(lp),
      AlMap{}
    );
    const auto hps = al_if(al_truthy(xa_air_opt_loop_safe_blks_p(al_map_keys(rs), blocks)), [&]() { return xa_air_opt_loop_wf_hps(sites, lp, fx, rs, nullptr); }, [&]() { return al_sym("no"); });
    if (al_eq(hps, al_sym("no")) || al_is_null(hps)) {
      return nullptr;
    } else {
      return al_list(sites, hps, fm, xa_air_opt_loop_hdrop(sites, blocks, uses, AlMap{}));
    }
  }
}

/// Appends to the dispatch terms `terms` the writable plan's container terms: `sandbox != 2`, then per container
/// parameter `rt_w1d_vec_writable(obj) != 0` on its entry value (the setters' own probe). Returns (terms . state).
[[nodiscard]] AlVal xa_air_opt_loop_wf_conds(auto wf, auto am, auto ms, auto terms, auto fx) {
  const auto sb = xa_air_opt_loop_emit(
    ms,
    "lv_sb",
    "i64",
    "l.tc.load",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("imm-sym"), "sandbox")),
    fx
  );
  const auto cs = xa_air_opt_loop_emit(
    al_tail(sb),
    "lv_sbok",
    "b1",
    "l.ne",
    al_list(al_head(sb), al_list(al_sym("imm-i"), int64_t{2})),
    fx
  );
  return xa_air_opt_loop_wr_conds(
    al_nth(int64_t{1}, wf),
    am,
    al_tail(cs),
    al_append(terms, al_list(al_head(cs))),
    fx
  );
}

/// Per-parameter ownership probes of xa-air-opt-loop-wf-conds over the container parameter names `hps`.
[[nodiscard]] AlVal xa_air_opt_loop_wr_conds(auto hps, auto am, auto ms, auto terms, auto fx) {
  if (al_is_null(hps)) {
    return al_cons(terms, ms);
  } else {
    const auto vw = xa_air_opt_loop_emit(
      ms,
      "lv_vw",
      "i64",
      "l.val.bits",
      al_list(al_get(am, al_head(hps))),
      fx
    );
    const auto ob = xa_air_opt_loop_emit(
      al_tail(vw),
      "lv_ob",
      "i64",
      "l.sub",
      al_list(al_head(vw), al_list(al_sym("imm-i"), int64_t{5})),
      fx
    );
    const auto ow = xa_air_opt_loop_emit(
      al_tail(ob),
      "lv_ow",
      "i64",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_w1d_vec_writable"), al_head(ob)),
      fx
    );
    const auto cw = xa_air_opt_loop_emit(
      al_tail(ow),
      "lv_wok",
      "b1",
      "l.ne",
      al_list(al_head(ow), al_list(al_sym("imm-i"), int64_t{0})),
      fx
    );
    return xa_air_opt_loop_wr_conds(
      al_tail(hps),
      am,
      al_tail(cw),
      al_append(terms, al_list(al_head(cw))),
      fx
    );
  }
}

/// Cloned blocks `cblks` with every site of `sites` forced: its check block H jumps to its pass arm without its
/// trailing sandbox test (`hdrop`), and its probe block W, whose values are local guard computations only (pwf site
/// rule), becomes an empty jump to the in-place block P. The forced clone header is marked `lv-wfh`.
[[nodiscard]] AlVal xa_air_opt_loop_wf_force(auto sites, auto cblks, auto blocks, auto bmap, auto hdrop) {
  if (al_is_null(sites)) {
    return cblks;
  } else {
    const auto s = al_head(sites);
    const auto hn = al_get(bmap, xa_air_blk_name(al_vec_ref(blocks, al_nth(int64_t{0}, s))));
    const auto wn = al_get(bmap, xa_air_blk_name(al_vec_ref(blocks, al_nth(int64_t{1}, s))));
    const auto hb = xa_air_opt_loop_find_named(cblks, hn);
    const auto wb = xa_air_opt_loop_find_named(cblks, wn);
    const auto hi = xa_air_blk_insts(hb);
    const auto h2 = xa_air_opt_loop_with(
      hb,
      xa_air_pwf_take(
        hi,
        int64_t{0},
        al_fx_sub(al_len(hi), al_get(hdrop, al_nth(int64_t{0}, s))),
        nullptr,
        nullptr
      ),
      xa_air_opt_loop_jump(al_nth(int64_t{1}, xa_air_term_args(xa_air_blk_term(hb))))
    );
    const auto w2 = xa_air_opt_loop_with(
      wb,
      xa_air_list_to_vec(nullptr),
      xa_air_opt_loop_jump(al_nth(int64_t{1}, xa_air_term_args(xa_air_blk_term(wb))))
    );
    return xa_air_opt_loop_wf_force(
      al_tail(sites),
      xa_air_opt_loop_replace_named(
        xa_air_opt_loop_replace_named(cblks, hn, h2, nullptr),
        wn,
        w2,
        nullptr
      ),
      blocks,
      bmap,
      hdrop
    );
  }
}

/// Cloned blocks with the fast header named `fh` carrying the `lv-wfh` mark (xa-air-opt-loop-unforce-fn).
[[nodiscard]] AlVal xa_air_opt_loop_mark_fh(auto cblks, auto fh) {
  const auto b = xa_air_opt_loop_find_named(cblks, fh);
  return xa_air_opt_loop_replace_named(
    cblks,
    fh,
    xa_air_mk_blk(
      xa_air_blk_id(b),
      fh,
      xa_air_blk_params(b),
      xa_air_blk_insts(b),
      xa_air_blk_term(b),
      al_cons("lv-wfh", xa_air_blk_attrs(b))
    ),
    nullptr
  );
}

/// True when some block of `b..nb-1` carries the attribute `key`.
[[nodiscard]] AlVal xa_air_opt_loop_attr_any_p(auto blocks, int64_t b, int64_t nb, auto key) {
  if (b >= nb) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), key))) {
    return true;
  } else {
    return xa_air_opt_loop_attr_any_p(blocks, al_fx_add(b, int64_t{1}), nb, key);
  }
}

/// The blocks `b..nb-1` with every `lv-wdisp` dispatch `br c F S` replaced by an unmarked `jump S` that keeps its
/// parameters and instructions, as a list: LICM or GVN may have placed values there that the original loop uses.
[[nodiscard]] AlVal xa_air_opt_loop_unforce_blks(auto blocks, int64_t b, int64_t nb, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    return xa_air_opt_loop_unforce_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_cons([&]() -> AlVal {
        if (al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "lv-wdisp")) &&
          (!al_is_null(term)) &&
          al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br") &&
          (xa_list_len(targs) == int64_t{3})) {
          return xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_blk_insts(blk),
            xa_air_opt_loop_jump(al_nth(int64_t{2}, targs)),
            nullptr
          );
        } else {
          return blk;
        }
      }(), acc)
    );
  }
}

/// Names of the `lv-wdisp` blocks of `b..nb-1` as a set.
[[nodiscard]] AlVal xa_air_opt_loop_wdisp_names(auto blocks, int64_t b, int64_t nb, auto m) {
  if (b >= nb) {
    return m;
  } else if (al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "lv-wdisp"))) {
    return xa_air_opt_loop_wdisp_names(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_put(m, xa_air_blk_name(al_vec_ref(blocks, b)), true)
    );
  } else {
    return xa_air_opt_loop_wdisp_names(blocks, al_fx_add(b, int64_t{1}), nb, m);
  }
}

/// True when instruction `ins` only computes its result (a pure op, a comparison, a load, a thread-context read, the
/// ownership probe or a CPU-feature query), so it can go once nothing uses that result.
[[nodiscard]] AlVal xa_air_opt_loop_dead_op_p(auto ins) {
  const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
  const auto k = xa_air_opt_licm_op_class(op);
  return (al_eq(k, al_sym("pure")) ||
    al_eq(k, al_sym("load")) ||
    al_eq(k, al_sym("tc-load")) ||
    al_equal(op, "l.cpu.has") ||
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
    (al_equal(op, "call.rt") &&
      al_equal(xa_air_v_callee_name(xa_air_inst_args(ins)), "rt_w1d_vec_writable")));
}

/// Use counts `uses` with one use of every variable operand of `args` taken back.
[[nodiscard]] AlVal xa_air_opt_loop_unuse(auto args, auto uses) {
  if (al_is_null(args)) {
    return uses;
  } else if (al_truthy(xa_air_opt_licm_var_p(al_head(args)))) {
    const auto c = al_get(uses, al_nth(int64_t{1}, al_head(args)));
    return xa_air_opt_loop_unuse(
      al_tail(args),
      al_if(al_is_null(c), [&]() { return uses; }, [&]() { return al_put(uses, al_nth(int64_t{1}, al_head(args)), al_fx_sub(c, int64_t{1})); })
    );
  } else {
    return xa_air_opt_loop_unuse(al_tail(args), uses);
  }
}

/// Instructions insts[0..i] of a revoked dispatch, scanned last to first, minus those whose single result has no use
/// left and whose op only computes it (xa-air-opt-loop-dead-op-p): the dispatch tests die with its branch, a value
/// the loop uses stays. Returns (kept instructions in order . uses).
[[nodiscard]] AlVal xa_air_opt_loop_dce_insts(auto insts, int64_t i, auto uses, auto acc) {
  if (i < int64_t{0}) {
    return al_cons(acc, uses);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dn = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return al_nth(int64_t{0}, al_head(ds)); }, [&]() { return nullptr; });
    const auto c = al_if(al_is_null(dn), [&]() { return nullptr; }, [&]() { return al_get(uses, dn); });
    if ((!al_is_null(dn)) &&
      (al_is_null(c) || (c <= int64_t{0})) &&
      al_truthy(xa_air_opt_loop_dead_op_p(ins))) {
      return xa_air_opt_loop_dce_insts(
        insts,
        al_fx_sub(i, int64_t{1}),
        xa_air_opt_loop_unuse(xa_air_inst_args(ins), uses),
        acc
      );
    } else {
      return xa_air_opt_loop_dce_insts(insts, al_fx_sub(i, int64_t{1}), uses, al_cons(ins, acc));
    }
  }
}

/// The blocks `b..nb-1` with the dead dispatch instructions of the blocks named in `rw` removed, as a list.
[[nodiscard]] AlVal xa_air_opt_loop_dce_blks(auto blocks, int64_t b, int64_t nb, auto rw, auto uses, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    if (!(al_has(rw, xa_air_blk_name(blk)))) {
      return xa_air_opt_loop_dce_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        rw,
        uses,
        al_cons(blk, acc)
      );
    } else {
      const auto insts = xa_air_blk_insts(blk);
      const auto r = xa_air_opt_loop_dce_insts(insts, al_fx_sub(al_len(insts), int64_t{1}), uses, nullptr);
      return xa_air_opt_loop_dce_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        rw,
        al_tail(r),
        al_cons(xa_air_opt_loop_with(blk, xa_air_list_to_vec(al_head(r)), xa_air_blk_term(blk)), acc)
      );
    }
  }
}

/// ACR revocation of the writable-versioned loops of AIR-L function `fn`: every `lv-wdisp` dispatch jumps straight to
/// its original, fully checked loop, the unreachable fast clones are removed, and so are the dispatch tests nothing
/// uses any more. The ACR pass calls this before it puts a preemption poll, a GC safepoint, at every cycle header, so
/// no forced store runs after a safepoint that follows its dispatch probe. A forced clone that is still reachable
/// afterwards is a compiler error (fail closed).
[[nodiscard]] AlVal xa_air_opt_loop_unforce_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  if (!(al_truthy(xa_air_opt_loop_attr_any_p(blocks, int64_t{0}, nb, "lv-wfh")))) {
    return fn;
  } else {
    const auto rw = xa_air_opt_loop_wdisp_names(blocks, int64_t{0}, nb, AlMap{});
    const auto f1 = xa_air_opt_l_cfg_dce(
      xa_air_opt_rebuild_fn(
        fn,
        xa_air_list_to_vec(xa_air_opt_loop_unforce_blks(blocks, int64_t{0}, nb, nullptr))
      )
    );
    const auto b1 = xa_air_fn_blocks(f1);
    const auto n1 = al_len(b1);
    const auto f2 = xa_air_opt_rebuild_fn(
      f1,
      xa_air_list_to_vec(
        xa_air_opt_loop_dce_blks(
          b1,
          int64_t{0},
          n1,
          rw,
          xa_air_pwf_uses(b1, int64_t{0}, n1, AlMap{}),
          nullptr
        )
      )
    );
    if (al_truthy(xa_air_opt_loop_attr_any_p(b1, int64_t{0}, n1, "lv-wfh"))) {
      throw std::runtime_error(al_str(al_cat("loop-opt: writable-versioned loop not revocable for ACR in ", al_str(xa_air_fn_name(fn)))));
    } else {
      return f2;
    }
  }
}

/// True when block `b` is tagged `cold` or `pwf-cold`, or is dominated inside the loop (below `h`) by such a block.
[[nodiscard]] AlVal xa_air_opt_loop_lsr_cold_dom_p(int64_t b, int64_t h, auto blocks, auto idom, int64_t fuel) {
  const auto at = xa_air_blk_attrs(al_vec_ref(blocks, b));
  const auto p = al_get(idom, b);
  if (al_truthy(xa_air_opt_licm_tag_p(at, "cold")) ||
    al_truthy(xa_air_opt_licm_tag_p(at, "pwf-cold"))) {
    return true;
  } else if ((b == h) || (fuel <= int64_t{0}) || al_is_null(p) || (p == b)) {
    return nullptr;
  } else {
    return xa_air_opt_loop_lsr_cold_dom_p(p, h, blocks, idom, al_fx_sub(fuel, int64_t{1}));
  }
}

/// Block/inst scan rejecting `handler` blocks and `h.catch.enter`/`h.arena.{enter,exit}` ops (disables cold safepoints).
[[nodiscard]] AlVal xa_air_opt_loop_lsr_csp_scan(auto blocks, int64_t b, int64_t nb, int64_t i, auto insts, int64_t ni) {
  if (i < ni) {
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)));
    return al_and(
      (!(al_equal(op, "h.catch.enter") ||
        al_equal(op, "h.arena.enter") ||
        al_equal(op, "h.arena.exit"))),
      [&]() -> AlVal {
        return xa_air_opt_loop_lsr_csp_scan(blocks, b, nb, al_fx_add(i, int64_t{1}), insts, ni);
      }
    );
  } else if (b >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto is = xa_air_blk_insts(blk);
    return al_and(
      (!(al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "handler")))),
      [&]() -> AlVal {
        return xa_air_opt_loop_lsr_csp_scan(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          int64_t{0},
          is,
          al_len(is)
        );
      }
    );
  }
}

/// Caller-saved GPR clobber width (0..8); `csp-here` applies only in `cold` blocks of CSP-eligible fns.
[[nodiscard]] int64_t xa_air_opt_loop_lsr_inst_clob(auto ins, auto csp_here) {
  const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
  const auto c0 = al_if((al_len(op) > int64_t{0}), [&]() { return al_at_c<0>(op); }, [&]() { return int64_t{0}; });
  if (c0 == int64_t{108}) {
    if (al_equal(op, "l.store.wb") ||
      al_equal(op, "l.alloc.fill") ||
      al_equal(op, "l.memset") ||
      al_equal(op, "l.sys")) {
      return int64_t{8};
    } else if (al_equal(op, "l.memcpy")) {
      return int64_t{4};
    } else if (al_equal(op, "l.cpu.has")) {
      return int64_t{3};
    } else if (al_equal(op, "l.isa")) {
      const auto ka = xa_air_v_get_attr(xa_air_inst_attrs(ins), "isa");
      if (al_is_pair(ka) && (al_equal(al_tail(ka), "a64-hvc0") || al_equal(al_tail(ka), "a64-smc0"))) {
        return int64_t{8};
      } else {
        return int64_t{3};
      }
    } else if (al_equal(op, "l.alloc") ||
      al_equal(op, "l.sdiv") ||
      al_equal(op, "l.udiv") ||
      al_equal(op, "l.srem") ||
      al_equal(op, "l.urem") ||
      al_equal(op, "l.mulh") ||
      al_equal(op, "l.umulh") ||
      al_equal(op, "l.cycles")) {
      return int64_t{2};
    } else if (al_equal(op, "l.cas") ||
      ((al_equal(op, "l.shl") || al_equal(op, "l.shr") || al_equal(op, "l.sar")) &&
        al_truthy([&]() -> AlVal {
          const auto as = xa_air_inst_args(ins);
          return (al_is_pair(as) &&
            al_is_pair(al_tail(as)) &&
            (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")))));
        }()))) {
      return int64_t{1};
    } else {
      return int64_t{0};
    }
  } else if (c0 == int64_t{118}) {
    return int64_t{0};
  } else if (c0 == int64_t{104}) {
    const auto info = xa_air_op_info(op);
    if (al_is_null(info) || (!((al_nth(int64_t{5}, info) & int64_t{497}) == int64_t{0}))) {
      return int64_t{8};
    } else {
      return int64_t{0};
    }
  } else if (c0 == int64_t{99}) {
    if (al_equal(op, "call.ext") || al_equal(op, "call.ext.raw") || al_equal(op, "call.clo")) {
      return int64_t{8};
    } else if (al_equal(op, "call.rt")) {
      const auto as = xa_air_inst_args(ins);
      const auto nm = xa_air_v_callee_name(as);
      const auto na = xa_list_len(as);
      const auto nd = xa_list_len(xa_air_inst_dsts(ins));
      if (al_equal(nm, "rt_w1d_hash_seed") && (na == int64_t{1}) && (nd == int64_t{1})) {
        return int64_t{0};
      } else if ((al_equal(nm, "rt_w1d_in_nursery") || al_equal(nm, "rt_w1d_vec_writable")) &&
        (na == int64_t{2}) &&
        (nd == int64_t{1})) {
        return int64_t{1};
      } else if (al_truthy(csp_here) &&
        (!(al_truthy(xa_air_opt_l_dp_nogc_call_p(op, xa_air_inst_attrs(ins)))))) {
        return int64_t{0};
      } else {
        return int64_t{8};
      }
    } else if (al_truthy(csp_here) && (al_equal(op, "call") || al_equal(op, "call.u"))) {
      return int64_t{0};
    } else {
      return int64_t{8};
    }
  } else {
    return int64_t{8};
  }
}

/// Maximum caller-saved GPR clobber width (0..8) across `bids`; computes function CSP eligibility lazily on cold blocks.
[[nodiscard]] int64_t xa_air_opt_loop_lsr_clob(auto bids, auto fn, auto blocks, auto csp, int64_t mx, int64_t i, auto insts, int64_t ni, auto csp_here) {
  if (mx >= int64_t{8}) {
    return int64_t{8};
  } else if (i < ni) {
    const auto k = xa_air_opt_loop_lsr_inst_clob(al_vec_ref(insts, i), csp_here);
    return xa_air_opt_loop_lsr_clob(
      bids,
      fn,
      blocks,
      csp,
      al_if((k > mx), [&]() { return k; }, [&]() { return mx; }),
      al_fx_add(i, int64_t{1}),
      insts,
      ni,
      csp_here
    );
  } else if (al_is_null(bids)) {
    return mx;
  } else {
    const auto blk = al_vec_ref(blocks, al_head(bids));
    const auto dc = xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold");
    const auto fa = xa_air_fn_attrs(fn);
    const auto is = xa_air_blk_insts(blk);
    const auto csp1 = [&]() -> AlVal {
      if (al_truthy(dc) && al_eq(csp, al_sym("unk"))) {
        return al_and(
          (!(al_truthy(xa_air_opt_licm_tag_p(fa, "isr")))),
          [&]() -> AlVal {
            return al_and(
              (!(al_truthy(xa_air_opt_licm_tag_p(fa, "acr-preempt")))),
              [&]() -> AlVal {
                return xa_air_opt_loop_lsr_csp_scan(
                  blocks,
                  int64_t{0},
                  al_len(blocks),
                  int64_t{0},
                  nullptr,
                  int64_t{0}
                );
              }
            );
          }
        );
      } else {
        return csp;
      }
    }();
    return xa_air_opt_loop_lsr_clob(
      al_tail(bids),
      fn,
      blocks,
      csp1,
      mx,
      int64_t{0},
      is,
      al_len(is),
      al_and(dc, [&]() -> AlVal { return csp1; })
    );
  }
}

/// Number of `'gp`-class header parameters in `ps` (excludes FP, SIMD, and `b1`).
[[nodiscard]] int64_t xa_air_opt_loop_lsr_hdr_gp(auto ps, int64_t n) {
  if (al_is_null(ps)) {
    return n;
  } else {
    return xa_air_opt_loop_lsr_hdr_gp(
      al_tail(ps),
      al_if(al_eq(xa_air_opt_licm_rclass(al_nth(int64_t{1}, al_head(ps))), al_sym("gp")), [&]() { return al_fx_add(n, int64_t{1}); }, [&]() { return n; })
    );
  }
}

/// Unwraps free copy/re-tag/refine aliases (`l.val.bits`, `l.fix.word`, `l.copy`, `h.refine`) up to 8 hops.
[[nodiscard]] AlVal xa_air_opt_loop_lsr_canon_var(auto vn, auto fx, int64_t d) {
  const auto ins = al_if((d >= int64_t{8}), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_def(vn, fx); });
  if (al_is_null(ins)) {
    return vn;
  } else {
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (al_is_pair(as) &&
      al_truthy(xa_air_opt_licm_var_p(al_head(as))) &&
      (al_equal(op, "l.val.bits") ||
        al_equal(op, "l.fix.word") ||
        al_equal(op, "l.copy") ||
        al_equal(op, "h.refine"))) {
      return xa_air_opt_loop_lsr_canon_var(
        al_nth(int64_t{1}, al_head(as)),
        fx,
        al_fx_add(d, int64_t{1})
      );
    } else {
      return vn;
    }
  }
}

/// True when `ins` defines a cheap rematerializable constant that does not permanently pin an invariant GPR.
[[nodiscard]] AlVal xa_air_opt_loop_lsr_remat_p(auto ins) {
  return al_and(
    (!al_is_null(ins)),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        const auto as = xa_air_inst_args(ins);
        return al_or(
          al_and(
            al_equal(op, "h.const"),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(as),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(al_head(as)),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto tg = al_head(al_head(as));
                        return (al_eq(tg, al_sym("imm-nil")) ||
                          al_eq(tg, al_sym("imm-t")) ||
                          (al_eq(tg, al_sym("imm-i")) &&
                            al_is_int(al_nth(int64_t{1}, al_head(as))) &&
                            (al_nth(int64_t{1}, al_head(as)) >= int64_t{-268435456}) &&
                            (al_nth(int64_t{1}, al_head(as)) < int64_t{268435456})));
                      }();
                    }
                  );
                }
              );
            }
          ),
          [&]() -> AlVal {
            return al_and(al_equal(op, "l.add"), [&]() -> AlVal { return xa_air_opt_licm_no_vars_p(as); });
          }
        );
      }();
    }
  );
}

/// Counts distinct meaningful live-through invariant `'gp` values read in non-cold-dominated blocks of `bids`.
[[nodiscard]] int64_t xa_air_opt_loop_lsr_inv_gp(auto bids, auto lp, auto fx, auto ops, int64_t i, auto insts, int64_t ni, auto inv) {
  if (al_is_pair(ops)) {
    const auto a = al_head(ops);
    if (al_truthy(xa_air_opt_licm_var_p(a))) {
      const auto u = xa_air_opt_loop_lsr_canon_var(al_nth(int64_t{1}, a), fx, int64_t{0});
      const auto vt = al_at_c<2>(fx);
      const auto st = [&]() -> AlVal {
        if ((!(al_has(inv, u))) &&
          al_eq(xa_air_opt_licm_rclass(xa_air_opt_licm_type_of(u, vt)), al_sym("gp"))) {
          return xa_air_opt_licm_site(u, vt, al_at_c<0>(fx));
        } else {
          return nullptr;
        }
      }();
      const auto add = (al_is_pair(st) &&
        (!(al_has(al_at_c<1>(lp), al_nth(int64_t{0}, st)))) &&
        (!(al_truthy(xa_air_opt_loop_lsr_remat_p(al_nth(int64_t{1}, st))))));
      return xa_air_opt_loop_lsr_inv_gp(
        bids,
        lp,
        fx,
        al_tail(ops),
        i,
        insts,
        ni,
        al_if(al_truthy(add), [&]() { return al_put(inv, u, true); }, [&]() { return inv; })
      );
    } else if (al_is_pair(a) && al_eq(al_head(a), al_sym("blk-ref"))) {
      const auto tid = al_get(al_at_c<1>(fx), al_nth(int64_t{1}, a));
      return xa_air_opt_loop_lsr_inv_gp(
        bids,
        lp,
        fx,
        al_if((al_is_int(tid) && al_has(al_at_c<1>(lp), tid)), [&]() { return xa_append_fast(al_nth(int64_t{2}, a), al_tail(ops)); }, [&]() { return al_tail(ops); }),
        i,
        insts,
        ni,
        inv
      );
    } else if (al_is_pair(a) && al_eq(al_head(a), al_sym("sw-arm"))) {
      return xa_air_opt_loop_lsr_inv_gp(
        bids,
        lp,
        fx,
        al_cons(al_nth(int64_t{2}, a), al_tail(ops)),
        i,
        insts,
        ni,
        inv
      );
    } else {
      return xa_air_opt_loop_lsr_inv_gp(bids, lp, fx, al_tail(ops), i, insts, ni, inv);
    }
  } else if (i < ni) {
    return xa_air_opt_loop_lsr_inv_gp(
      bids,
      lp,
      fx,
      xa_air_inst_args(al_vec_ref(insts, i)),
      al_fx_add(i, int64_t{1}),
      insts,
      ni,
      inv
    );
  } else if (al_is_null(bids)) {
    return al_len(inv);
  } else {
    const auto b = al_head(bids);
    const auto blocks = al_at_c<0>(fx);
    if (al_truthy(xa_air_opt_loop_lsr_cold_dom_p(b, al_at_c<0>(lp), blocks, al_at_c<5>(fx), int64_t{32}))) {
      return xa_air_opt_loop_lsr_inv_gp(
        al_tail(bids),
        lp,
        fx,
        nullptr,
        int64_t{0},
        nullptr,
        int64_t{0},
        inv
      );
    } else {
      const auto blk = al_vec_ref(blocks, b);
      const auto is = xa_air_blk_insts(blk);
      const auto tm = xa_air_blk_term(blk);
      return xa_air_opt_loop_lsr_inv_gp(
        al_tail(bids),
        lp,
        fx,
        al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); }),
        int64_t{0},
        is,
        al_len(is),
        inv
      );
    }
  }
}

/// Strength-reduction spec of `ins` for `mode` ('mul or 'shl), or nil: ('b K) for X*K / X<<s, ('s K) for (l.sar X 3)*K.
[[nodiscard]] AlVal xa_air_opt_loop_sr_spec(auto ins, auto lp, auto iv, auto fx, auto mode) {
  const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  const auto ds = xa_air_inst_dsts(ins);
  if (!(al_is_pair(ds) &&
    al_is_null(al_tail(ds)) &&
    al_equal(al_nth(int64_t{1}, al_head(ds)), "i64") &&
    (xa_list_len(args) == int64_t{2}))) {
    return nullptr;
  } else if (al_eq(mode, al_sym("mul")) && al_equal(op, "l.mul")) {
    const auto r = xa_air_opt_loop_sr_mul(al_nth(int64_t{0}, args), al_nth(int64_t{1}, args), lp, iv, fx);
    if (al_is_null(r)) {
      return xa_air_opt_loop_sr_mul(al_nth(int64_t{1}, args), al_nth(int64_t{0}, args), lp, iv, fx);
    } else {
      return r;
    }
  } else if (al_eq(mode, al_sym("shl")) && al_equal(op, "l.shl")) {
    const auto s = xa_air_opt_loop_imm(al_nth(int64_t{1}, args));
    if (al_is_int(s) && (s >= int64_t{1}) && (s <= int64_t{30})) {
      return xa_air_opt_loop_sr_mul(
        al_nth(int64_t{0}, args),
        al_list(al_sym("imm-i"), xa_air_opt_pow2_val(s, int64_t{1})),
        lp,
        iv,
        fx
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Multiplier spec of `x * k` (see xa-air-opt-loop-sr-spec), or nil.
[[nodiscard]] AlVal xa_air_opt_loop_sr_mul(auto x, auto k, auto lp, auto iv, auto fx) {
  const auto pn = al_at_c<1>(iv);
  const auto pval = al_at_c<2>(iv);
  const auto kc = xa_air_opt_loop_imm(k);
  const auto xa = xa_air_opt_loop_def_args(x, fx);
  const auto kok = (al_is_int(kc) &&
    (kc < int64_t{2147483648LL}) &&
    (kc > int64_t{-2147483648}) &&
    (!(kc == int64_t{0})) &&
    (!(kc == int64_t{1})));
  if (al_truthy(xa_air_opt_loop_x_p(x, pn, pval, fx))) {
    if (al_truthy(kok)) {
      return al_list(al_sym("b"), kc);
    } else if (al_truthy(xa_air_opt_licm_var_p(k)) &&
      al_equal(xa_air_opt_licm_type_of(al_nth(int64_t{1}, k), al_at_c<2>(fx)), "i64") &&
      al_truthy(xa_air_opt_loop_inv_p(k, lp, fx))) {
      return al_list(al_sym("b"), k);
    } else {
      return nullptr;
    }
  } else if (al_truthy(pval) &&
    al_truthy(kok) &&
    ((kc & int64_t{7}) == int64_t{0}) &&
    al_equal(xa_air_opt_loop_def_op(x, fx), "l.sar") &&
    al_equal(al_nth(int64_t{1}, xa), al_list(al_sym("imm-i"), int64_t{3})) &&
    al_truthy(xa_air_opt_loop_x_p(al_nth(int64_t{0}, xa), pn, true, fx)) &&
    al_truthy(xa_air_opt_loop_fix_param_p(pn, lp, fx))) {
    return al_list(al_sym("s"), kc);
  } else {
    return nullptr;
  }
}

/// True when header parameter `pn` carries the `fix` fact (tagged fixnum, raw bits a multiple of 8).
[[nodiscard]] AlVal xa_air_opt_loop_fix_param_p(auto pn, auto lp, auto fx) {
  const auto hps = xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp)));
  const auto k = xa_air_opt_loop_param_idx(hps, pn, int64_t{0});
  return al_and(
    (k >= int64_t{0}),
    [&]() -> AlVal {
      return xa_air_opt_licm_tag_p(al_nth(int64_t{2}, al_nth(k, hps)), "fix");
    }
  );
}

/// Fused scan of strength-reduction candidates (dst-name spec) over non-cold-dominated blocks of `bids`, up to `lim`.
[[nodiscard]] AlVal xa_air_opt_loop_sr_cands(auto bids, auto lp, auto iv, auto fx, int64_t lim, auto mode, int64_t i, auto insts, int64_t ni, auto acc) {
  if (lim <= xa_list_len(acc)) {
    return acc;
  } else if (i < ni) {
    const auto ins = al_vec_ref(insts, i);
    const auto sp = xa_air_opt_loop_sr_spec(ins, lp, iv, fx, mode);
    return xa_air_opt_loop_sr_cands(
      bids,
      lp,
      iv,
      fx,
      lim,
      mode,
      al_fx_add(i, int64_t{1}),
      insts,
      ni,
      al_if(al_is_null(sp), [&]() { return acc; }, [&]() { return al_cons(al_list(al_nth(int64_t{0}, al_head(xa_air_inst_dsts(ins))), sp), acc); })
    );
  } else if (al_is_null(bids)) {
    return acc;
  } else {
    const auto b = al_head(bids);
    const auto blocks = al_at_c<0>(fx);
    if (al_truthy(xa_air_opt_loop_lsr_cold_dom_p(b, al_at_c<0>(lp), blocks, al_at_c<5>(fx), int64_t{32}))) {
      return xa_air_opt_loop_sr_cands(
        al_tail(bids),
        lp,
        iv,
        fx,
        lim,
        mode,
        int64_t{0},
        nullptr,
        int64_t{0},
        acc
      );
    } else {
      const auto is = xa_air_blk_insts(al_vec_ref(blocks, b));
      return xa_air_opt_loop_sr_cands(
        al_tail(bids),
        lp,
        iv,
        fx,
        lim,
        mode,
        int64_t{0},
        is,
        al_len(is),
        acc
      );
    }
  }
}

/// Emits entry value Q0 and step S of one candidate at the dispatch block: returns ((q0 s) . state).
[[nodiscard]] AlVal xa_air_opt_loop_sr_init(auto cand, auto b0, auto lp, auto iv, auto fx, auto am, auto ms) {
  const auto sp = al_nth(int64_t{1}, cand);
  const auto k = al_nth(int64_t{1}, sp);
  const auto c = al_at_c<5>(iv);
  const auto cs = al_if(al_eq(al_nth(int64_t{0}, sp), al_sym("s")), [&]() { return al_fx_div(c, int64_t{8}); }, [&]() { return c; });
  const auto x0 = [&]() -> AlVal {
    if (al_eq(al_nth(int64_t{0}, sp), al_sym("s"))) {
      return xa_air_opt_loop_emit(
        ms,
        "lv_x0",
        "i64",
        "l.sar",
        al_list(b0, al_list(al_sym("imm-i"), int64_t{3})),
        fx
      );
    } else {
      return al_cons(b0, ms);
    }
  }();
  const auto km = al_if(al_is_int(k), [&]() { return al_cons(al_list(al_sym("imm-i"), k), al_tail(x0)); }, [&]() { return xa_air_opt_loop_mat(k, lp, fx, am, al_tail(x0), int64_t{0}); });
  const auto q0 = xa_air_opt_loop_emit(
    al_tail(km),
    "lv_q0",
    "i64",
    "l.mul",
    al_list(al_head(x0), al_head(km)),
    fx
  );
  const auto st = [&]() -> AlVal {
    if (al_is_int(k)) {
      return al_cons(al_list(al_sym("imm-i"), al_fx_mul(cs, k)), al_tail(q0));
    } else {
      return xa_air_opt_loop_emit(
        al_tail(q0),
        "lv_qs",
        "i64",
        "l.mul",
        al_list(al_head(km), al_list(al_sym("imm-i"), cs)),
        fx
      );
    }
  }();
  return al_cons(al_list(al_head(q0), al_head(st)), al_tail(st));
}

/// Emits Q0 and S for every candidate: returns (((q0 s) ...) . state).
[[nodiscard]] AlVal xa_air_opt_loop_sr_inits(auto cands, auto b0, auto lp, auto iv, auto fx, auto am, auto ms, auto acc) {
  if (al_is_null(cands)) {
    return al_cons(al_reverse(acc), ms);
  } else {
    const auto r = xa_air_opt_loop_sr_init(al_head(cands), b0, lp, iv, fx, am, ms);
    return xa_air_opt_loop_sr_inits(
      al_tail(cands),
      b0,
      lp,
      iv,
      fx,
      am,
      al_tail(r),
      al_cons(al_head(r), acc)
    );
  }
}

/// New header params (q i64), latch increments `(= (qn i64) (l.add q s))`, latch extra args, subst, and taken.
[[nodiscard]] AlVal xa_air_opt_loop_sr_names(auto cands, auto qs, auto fx, auto taken, auto ps, auto incs, auto las, auto subst) {
  if (al_is_null(cands)) {
    return al_list(al_reverse(ps), al_reverse(incs), al_reverse(las), subst, taken);
  } else {
    const auto q = xa_air_opt_licm_fresh("lv_q", "_", int64_t{0}, al_at_c<2>(fx), taken);
    const auto qn = xa_air_opt_licm_fresh("lv_qn", "_", int64_t{0}, al_at_c<2>(fx), al_put(taken, q, true));
    return xa_air_opt_loop_sr_names(
      al_tail(cands),
      al_tail(qs),
      fx,
      al_put(al_put(taken, q, true), qn, true),
      al_cons(al_list(q, "i64"), ps),
      al_cons(xa_air_mk_inst(
        al_list(al_list(qn, "i64")),
        "l.add",
        al_list(al_list(al_sym("var"), q), al_nth(int64_t{1}, al_head(qs))),
        nullptr,
        nullptr,
        nullptr
      ), incs),
      al_cons(al_list(al_sym("var"), qn), las),
      al_put(subst, al_nth(int64_t{0}, al_head(cands)), al_list(al_sym("var"), q))
    );
  }
}

/// Removes instructions whose single destination is in `dead` from insts[i..n).
[[nodiscard]] AlVal xa_air_opt_loop_drop(auto insts, int64_t i, int64_t n, auto dead, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    return xa_air_opt_loop_drop(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      dead,
      al_if((al_is_pair(ds) && al_is_null(al_tail(ds)) && al_has(dead, al_nth(int64_t{0}, al_head(ds)))), [&]() { return acc; }, [&]() { return al_cons(ins, acc); })
    );
  }
}

/// Strength reduction of one plain-add loop: admits `l.mul` up to `room`, then `l.shl` within x86-64 caller-saved GPR
/// headroom `7 - clob - gp_live` (keeps 1-cycle shifts when `gp_live >= 7` instead of assuming root sharing or 16 GPRs).
[[nodiscard]] AlVal xa_air_opt_loop_lsr(auto fn, auto fx, auto lp, auto iv) {
  const auto blocks = al_at_c<0>(fx);
  const auto bids = al_at_c<2>(lp);
  const auto gp_hps = xa_air_opt_loop_lsr_hdr_gp(
    xa_air_blk_params(al_vec_ref(blocks, al_at_c<0>(lp))),
    int64_t{0}
  );
  const auto room = [&]() -> AlVal {
    if (al_eq(al_at_c<8>(iv), al_sym("add"))) {
      if (gp_hps < int64_t{8}) {
        return int64_t{2};
      } else {
        return al_fx_sub(int64_t{10}, gp_hps);
      }
    } else {
      return int64_t{0};
    }
  }();
  const auto clob = [&]() -> AlVal {
    if (room > int64_t{0}) {
      return xa_air_opt_loop_lsr_clob(
        bids,
        fn,
        blocks,
        al_sym("unk"),
        int64_t{0},
        int64_t{0},
        nullptr,
        int64_t{0},
        nullptr
      );
    } else {
      return int64_t{8};
    }
  }();
  const auto gp_live = [&]() -> AlVal {
    if (al_fx_add(clob, gp_hps) < int64_t{7}) {
      return al_fx_add(gp_hps, xa_air_opt_loop_lsr_inv_gp(
        bids,
        lp,
        fx,
        nullptr,
        int64_t{0},
        nullptr,
        int64_t{0},
        AlMap{}
      ));
    } else {
      return int64_t{8};
    }
  }();
  const auto avail = al_fx_sub(al_fx_sub(int64_t{7}, clob), gp_live);
  const auto shl_room = [&]() -> AlVal {
    if (avail <= int64_t{0}) {
      return int64_t{0};
    } else if (avail < room) {
      return avail;
    } else {
      return room;
    }
  }();
  const auto c1 = [&]() -> AlVal {
    if (room > int64_t{0}) {
      return xa_air_opt_loop_sr_cands(
        bids,
        lp,
        iv,
        fx,
        room,
        al_sym("mul"),
        int64_t{0},
        nullptr,
        int64_t{0},
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  const auto cands = al_reverse([&]() -> AlVal {
    if (xa_list_len(c1) < shl_room) {
      return xa_air_opt_loop_sr_cands(
        bids,
        lp,
        iv,
        fx,
        shl_room,
        al_sym("shl"),
        int64_t{0},
        nullptr,
        int64_t{0},
        c1
      );
    } else {
      return c1;
    }
  }());
  if (al_is_null(cands)) {
    return nullptr;
  } else {
    const auto dk = xa_air_opt_loop_disp(lp, fx, AlMap{});
    const auto b0 = xa_air_opt_loop_b0_lp(lp, iv, dk, xa_air_opt_loop_ms(al_at_c<3>(dk)), fx);
    const auto ir = xa_air_opt_loop_sr_inits(
      cands,
      al_head(b0),
      lp,
      iv,
      fx,
      al_at_c<2>(dk),
      al_tail(b0),
      nullptr
    );
    return xa_air_opt_loop_lsr_apply(fn, fx, lp, cands, dk, ir);
  }
}

/// Rewriting half of xa-air-opt-loop-lsr: adds Q header params and latch increments, drops candidates, substitutes uses.
[[nodiscard]] AlVal xa_air_opt_loop_lsr_apply(auto fn, auto fx, auto lp, auto cands, auto dk, auto ir) {
  const auto blocks = al_at_c<0>(fx);
  const auto h = al_at_c<0>(lp);
  const auto la = al_at_c<3>(lp);
  const auto ms = al_tail(ir);
  const auto dead = xa_air_opt_loop_cand_set(cands, AlMap{});
  const auto nm = xa_air_opt_loop_sr_names(
    cands,
    al_head(ir),
    fx,
    al_at_c<1>(ms),
    nullptr,
    nullptr,
    nullptr,
    AlMap{}
  );
  const auto hblk = al_vec_ref(blocks, h);
  const auto lblk = al_vec_ref(blocks, la);
  const auto lins = xa_air_blk_insts(lblk);
  const auto h2 = xa_air_mk_blk(
    h,
    xa_air_blk_name(hblk),
    al_append(xa_air_blk_params(hblk), al_nth(int64_t{0}, nm)),
    xa_air_blk_insts(hblk),
    xa_air_blk_term(hblk),
    xa_air_blk_attrs(hblk)
  );
  const auto l2 = xa_air_opt_loop_with(
    lblk,
    xa_air_list_to_vec(al_append(xa_air_opt_loop_drop(lins, int64_t{0}, al_len(lins), dead, nullptr), al_nth(int64_t{1}, nm))),
    xa_air_opt_loop_rt_term(
      xa_air_blk_term(lblk),
      AlMap{},
      al_at_c<5>(lp),
      al_nth(int64_t{2}, nm)
    )
  );
  const auto rm = xa_air_opt_loop_drop_blks(
    al_at_c<2>(lp),
    blocks,
    dead,
    al_put(al_put(AlMap{}, la, l2), h, h2)
  );
  const auto dterm = xa_air_opt_loop_jump(
    al_list(
      al_sym("blk-ref"),
      al_at_c<5>(lp),
      al_append(xa_air_opt_loop_param_vars(al_at_c<1>(dk), nullptr), xa_air_opt_loop_q0s(al_head(ir), nullptr))
    )
  );
  const auto dblk = xa_air_opt_loop_disp_blk(
    dk,
    std::vector<AlVal>{al_at_c<0>(ms), al_nth(int64_t{4}, nm), al_at_c<2>(ms)},
    dterm
  );
  const auto f1 = xa_air_opt_loop_assemble(fn, fx, lp, rm, al_list(dblk), al_at_c<0>(dk));
  const auto bs = xa_air_fn_blocks(f1);
  return al_cons(xa_air_opt_rebuild_fn(
    f1,
    xa_air_opt_apply_subst_blks(bs, int64_t{0}, al_len(bs), al_nth(int64_t{3}, nm), nullptr)
  ), al_list(al_at_c<5>(lp)));
}

/// Entry values Q0 of the candidate inits.
[[nodiscard]] AlVal xa_air_opt_loop_q0s(auto inits, auto acc) {
  if (al_is_null(inits)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_loop_q0s(al_tail(inits), al_cons(al_nth(int64_t{0}, al_head(inits)), acc));
  }
}

/// Set of candidate destination names.
[[nodiscard]] AlVal xa_air_opt_loop_cand_set(auto cands, auto m) {
  if (al_is_null(cands)) {
    return m;
  } else {
    return xa_air_opt_loop_cand_set(
      al_tail(cands),
      al_put(m, al_nth(int64_t{0}, al_head(cands)), true)
    );
  }
}

/// Drops the candidate instructions from every loop block into the replacement map (keeping prior replacements).
[[nodiscard]] AlVal xa_air_opt_loop_drop_blks(auto bids, auto blocks, auto dead, auto rm) {
  if (al_is_null(bids)) {
    return rm;
  } else {
    const auto blk = al_if(al_has(rm, al_head(bids)), [&]() { return al_get(rm, al_head(bids)); }, [&]() { return al_vec_ref(blocks, al_head(bids)); });
    const auto is = xa_air_blk_insts(blk);
    return xa_air_opt_loop_drop_blks(
      al_tail(bids),
      blocks,
      dead,
      al_put(rm, al_head(bids), xa_air_opt_loop_with(
        blk,
        xa_air_list_to_vec(xa_air_opt_loop_drop(is, int64_t{0}, al_len(is), dead, nullptr)),
        xa_air_blk_term(blk)
      ))
    );
  }
}

/// True when no loop block is `cold` (tiny hot loops only).
[[nodiscard]] AlVal xa_air_opt_loop_no_cold_p(auto bids, auto blocks) {
  if (al_is_null(bids)) {
    return true;
  } else if (al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, al_head(bids))), "cold"))) {
    return nullptr;
  } else {
    return xa_air_opt_loop_no_cold_p(al_tail(bids), blocks);
  }
}

/// Unroll factor of a canonical loop with induction record `iv`: 4, 2, or 0 when the loop is not a tiny pure loop.
[[nodiscard]] AlVal xa_air_opt_loop_factor(auto lp, [[maybe_unused]] auto iv, auto fx) {
  const auto blocks = al_at_c<0>(fx);
  const auto bids = al_at_c<2>(lp);
  const auto n = xa_air_opt_loop_ninsts(bids, blocks, int64_t{0});
  const auto sum = xa_air_opt_licm_summary(
    bids,
    xa_air_opt_licm_bm_init(blocks, int64_t{0}, al_len(blocks), AlMap{}),
    blocks,
    al_list(nullptr, nullptr, nullptr)
  );
  return xa_word_loop_unroll_factor(bids, blocks, n, sum, lp, fx);
}

/// Clones the loop `f` times: returns (copies . taken) with copies a list of #(blocks bmap vmap).
[[nodiscard]] AlVal xa_air_opt_loop_copies(auto blks, auto fx, int64_t f, auto taken, auto acc) {
  if (f <= int64_t{0}) {
    return al_cons(al_reverse(acc), taken);
  } else {
    const auto cl = xa_air_opt_loop_clone(blks, fx, "_lu", taken);
    return xa_air_opt_loop_copies(
      blks,
      fx,
      al_fx_sub(f, int64_t{1}),
      al_at_c<3>(cl),
      al_cons(cl, acc)
    );
  }
}

/// Rewrites copy j of the unrolled body: its header ends in `br (l.lt X_j Lm) T_j H` for j = 0 and in a jump to T_j
/// otherwise, and its latch edge enters the header of the next copy (copy 0 after the last).
[[nodiscard]] AlVal xa_air_opt_loop_unroll_copy(auto cl, auto next_hn, auto lp, auto iv, auto fx, auto lm, auto cu) {
  const auto bmap = al_at_c<1>(cl);
  const auto vmap = al_at_c<2>(cl);
  const auto hn = al_get(bmap, al_at_c<5>(lp));
  const auto ln = al_get(bmap, xa_air_blk_name(al_vec_ref(al_at_c<0>(fx), al_at_c<3>(lp))));
  const auto hb = xa_air_opt_loop_find_named(al_at_c<0>(cl), hn);
  const auto tref = al_nth((al_truthy(al_at_c<11>(iv)) ? int64_t{2} : int64_t{1}), xa_air_term_args(xa_air_blk_term(hb)));
  const auto hb2 = [&]() -> AlVal {
    if (al_is_null(cu)) {
      return xa_air_mk_blk(
        int64_t{-1},
        xa_air_blk_name(hb),
        xa_word_loop_strip_range_params(xa_air_blk_params(hb), nullptr),
        xa_air_blk_insts(hb),
        xa_air_opt_loop_jump(tref),
        xa_air_blk_attrs(hb)
      );
    } else {
      return xa_air_opt_loop_unroll_head(hb, tref, lp, iv, vmap, lm, cu);
    }
  }();
  const auto b0 = xa_air_opt_loop_replace_named(al_at_c<0>(cl), hn, hb2, nullptr);
  const auto b1 = al_if(al_is_null(cu), [&]() { return b0; }, [&]() { return xa_air_opt_loop_move_tick(b0, hn, al_nth(int64_t{1}, tref)); });
  const auto lb = xa_air_opt_loop_find_named(b1, ln);
  return xa_air_opt_loop_replace_named(
    b1,
    ln,
    xa_air_opt_loop_retarget(lb, al_put(AlMap{}, hn, next_hn), nullptr, nullptr),
    nullptr
  );
}

/// Attribute list without `loop-header` items.
[[nodiscard]] AlVal xa_air_opt_loop_no_lh(auto attrs, auto acc) {
  if (al_is_null(attrs)) {
    return al_reverse(acc);
  } else if (al_equal(al_str(al_head(attrs)), "loop-header")) {
    return xa_air_opt_loop_no_lh(al_tail(attrs), acc);
  } else {
    return xa_air_opt_loop_no_lh(al_tail(attrs), al_cons(al_head(attrs), acc));
  }
}

/// Moves the `loop-header` mark of copy 0 from its header `hn` to its guard's true block `tn`: the sandbox fuel tick then runs
/// once per iteration, and a failing guard reaches the original header (which ticks) without a second tick. A header
/// without the mark leaves `blks` unchanged.
[[nodiscard]] AlVal xa_air_opt_loop_move_tick(auto blks, auto hn, auto tn) {
  const auto hb = xa_air_opt_loop_find_named(blks, hn);
  const auto tb = xa_air_opt_loop_find_named(blks, tn);
  if (!(al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(hb), "loop-header")))) {
    return blks;
  } else {
    const auto h2 = xa_air_mk_blk(
      int64_t{-1},
      xa_air_blk_name(hb),
      xa_air_blk_params(hb),
      xa_air_blk_insts(hb),
      xa_air_blk_term(hb),
      xa_air_opt_loop_no_lh(xa_air_blk_attrs(hb), nullptr)
    );
    const auto t2 = xa_air_mk_blk(
      int64_t{-1},
      tn,
      xa_air_blk_params(tb),
      xa_air_blk_insts(tb),
      xa_air_blk_term(tb),
      al_cons("loop-header", xa_air_opt_loop_no_lh(xa_air_blk_attrs(tb), nullptr))
    );
    return xa_air_opt_loop_replace_named(
      xa_air_opt_loop_replace_named(blks, hn, h2, nullptr),
      tn,
      t2,
      nullptr
    );
  }
}

/// Header of copy 0: appends `(= (cu b1) (l.lt X_0 Lm))` and branches to T_0 or to the original header.
[[nodiscard]] AlVal xa_air_opt_loop_unroll_head(auto hb, auto tref, auto lp, auto iv, auto vmap, auto lm, auto cu) {
  const auto x = al_at_c<3>(iv);
  const auto x0 = al_if(al_has(vmap, al_nth(int64_t{1}, x)), [&]() { return al_get(vmap, al_nth(int64_t{1}, x)); }, [&]() { return x; });
  const auto ci = xa_air_mk_inst(
    al_list(al_list(cu, "b1")),
    "l.lt",
    al_list(x0, lm),
    nullptr,
    nullptr,
    nullptr
  );
  const auto insts = xa_air_blk_insts(hb);
  return xa_air_opt_loop_with(
    hb,
    xa_air_opt_licm_vec_append(insts, int64_t{0}, al_len(insts), al_list(ci), nullptr),
    xa_air_mk_term(
      "br",
      al_list(
        al_list(al_sym("var"), cu),
        tref,
        al_list(
          al_sym("blk-ref"),
          al_at_c<5>(lp),
          xa_air_opt_loop_param_vars(xa_air_blk_params(hb), nullptr)
        )
      ),
      nullptr,
      nullptr
    )
  );
}

/// Rewrites every copy (j = 0..f-1, `hs` the headers from copy j on, `h0` the header of copy 0) and concatenates
/// their blocks.
[[nodiscard]] AlVal xa_air_opt_loop_unroll_all(auto cls, auto hs, auto h0, auto lp, auto iv, auto fx, auto lm, auto cu, int64_t j, auto acc) {
  if (al_is_null(cls)) {
    return acc;
  } else {
    const auto next = al_if(al_is_null(al_tail(hs)), [&]() { return h0; }, [&]() { return al_nth(int64_t{1}, hs); });
    return xa_air_opt_loop_unroll_all(
      al_tail(cls),
      al_tail(hs),
      h0,
      lp,
      iv,
      fx,
      lm,
      cu,
      al_fx_add(j, int64_t{1}),
      al_append(acc, xa_air_opt_loop_unroll_copy(
        al_head(cls),
        next,
        lp,
        iv,
        fx,
        lm,
        al_if((j == int64_t{0}), [&]() { return cu; }, [&]() { return nullptr; })
      ))
    );
  }
}

/// Copy header names of the clone list.
[[nodiscard]] AlVal xa_air_opt_loop_copy_hns(auto cls, auto hn, auto acc) {
  if (al_is_null(cls)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_loop_copy_hns(
      al_tail(cls),
      hn,
      al_cons(al_get(al_at_c<1>(al_head(cls)), hn), acc)
    );
  }
}

/// Unrolling of one tiny canonical loop: returns (new-fn . header-names) or nil.
[[nodiscard]] AlVal xa_air_opt_loop_unroll(auto fn, auto fx, auto lp, auto iv) {
  const auto f = xa_air_opt_loop_factor(lp, iv, fx);
  const auto k = al_fx_mul(al_fx_sub(f, int64_t{1}), al_at_c<5>(iv));
  if ((f == int64_t{0}) || (k >= int64_t{1048576})) {
    return nullptr;
  } else {
    const auto dk = xa_air_opt_loop_disp(lp, fx, AlMap{});
    const auto ml = xa_air_opt_loop_mat(
      al_at_c<4>(iv),
      lp,
      fx,
      al_at_c<2>(dk),
      xa_air_opt_loop_ms(al_at_c<3>(dk)),
      int64_t{0}
    );
    if (al_is_null(ml)) {
      return nullptr;
    } else {
      const auto lm = xa_air_opt_loop_emit(
        al_tail(ml),
        "lv_lm",
        "i64",
        "l.sub",
        al_list(al_head(ml), al_list(al_sym("imm-i"), k)),
        fx
      );
      const auto ok = xa_air_opt_loop_emit(
        al_tail(lm),
        "lv_uk",
        "b1",
        "l.lt",
        al_list(al_head(lm), al_head(ml)),
        fx
      );
      return xa_air_opt_loop_unroll_apply(fn, fx, lp, iv, f, dk, al_head(lm), ok);
    }
  }
}

/// Rewriting half of xa-air-opt-loop-unroll: builds the copies, chains them, and dispatches on the wrap test.
[[nodiscard]] AlVal xa_air_opt_loop_unroll_apply(auto fn, auto fx, auto lp, auto iv, auto f, auto dk, auto lm, auto ok) {
  const auto blocks = al_at_c<0>(fx);
  const auto ms = al_tail(ok);
  const auto cp = xa_air_opt_loop_copies(
    xa_air_opt_loop_cur_blks(al_at_c<2>(lp), AlMap{}, blocks, nullptr),
    fx,
    al_narrow<int64_t>(f),
    al_at_c<1>(ms),
    nullptr
  );
  const auto cu = xa_air_opt_licm_fresh("lv_cu", "_", int64_t{0}, al_at_c<2>(fx), al_tail(cp));
  const auto hns = xa_air_opt_loop_copy_hns(al_head(cp), al_at_c<5>(lp), nullptr);
  const auto cblks = xa_air_opt_loop_unroll_all(
    al_head(cp),
    hns,
    al_head(hns),
    lp,
    iv,
    fx,
    lm,
    cu,
    int64_t{0},
    nullptr
  );
  const auto dps = xa_air_opt_loop_param_vars(al_at_c<1>(dk), nullptr);
  const auto dterm = xa_air_mk_term(
    "br",
    al_list(
      al_head(ok),
      al_list(al_sym("blk-ref"), al_head(hns), dps),
      al_list(al_sym("blk-ref"), al_at_c<5>(lp), dps)
    ),
    nullptr,
    nullptr
  );
  const auto dblk = xa_air_opt_loop_disp_blk(dk, ms, dterm);
  return al_cons(xa_air_opt_loop_assemble(fn, fx, lp, AlMap{}, al_cons(dblk, cblks), al_at_c<0>(dk)), al_cons(al_at_c<5>(lp), hns));
}

/// True when operand `a` (a variable, edge reference or switch arm, recursively) only reads values that dominate
/// position `i` of reachable block `b` (block parameters sit at position -1) and every edge matches its target's arity.
[[nodiscard]] AlVal xa_air_opt_loop_dom_ops_p(auto ops, auto b, int64_t i, auto fx) {
  if (al_is_null(ops)) {
    return true;
  } else {
    const auto a = al_head(ops);
    if (al_truthy(xa_air_opt_loop_ref_p(a))) {
      return al_and(
        xa_air_opt_loop_arity_p(a, fx),
        [&]() -> AlVal {
          return xa_air_opt_loop_dom_ops_p(al_append(al_nth(int64_t{2}, a), al_tail(ops)), b, i, fx);
        }
      );
    } else if (al_is_pair(a) && al_eq(al_head(a), al_sym("sw-arm"))) {
      return xa_air_opt_loop_dom_ops_p(al_cons(al_nth(int64_t{2}, a), al_tail(ops)), b, i, fx);
    } else if (!al_truthy(xa_air_opt_licm_var_p(a))) {
      return xa_air_opt_loop_dom_ops_p(al_tail(ops), b, i, fx);
    } else if (al_truthy(xa_air_opt_loop_dom_use_p(al_get(al_at_c<2>(fx), al_nth(int64_t{1}, a)), b, i, fx))) {
      return xa_air_opt_loop_dom_ops_p(al_tail(ops), b, i, fx);
    } else {
      return nullptr;
    }
  }
}

/// True when block reference `r` names an existing block and passes one argument of the right type per parameter.
[[nodiscard]] AlVal xa_air_opt_loop_arity_p(auto r, auto fx) {
  const auto t0 = al_get(al_at_c<1>(fx), al_nth(int64_t{1}, r));
  return al_and(
    al_is_int(t0),
    [&]() -> AlVal {
      return al_and(
        (xa_list_len(al_nth(int64_t{2}, r)) == xa_list_len(xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), t0)))),
        [&]() -> AlVal {
          return xa_air_opt_loop_arg_types_p(
            al_nth(int64_t{2}, r),
            xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), t0)),
            fx
          );
        }
      );
    }
  );
}

/// True when every variable edge argument has its target parameter's type (immediates are not checked).
[[nodiscard]] AlVal xa_air_opt_loop_arg_types_p(auto args, auto ps, auto fx) {
  if (al_is_null(args) || al_is_null(ps)) {
    return true;
  } else if (al_truthy(xa_air_opt_licm_var_p(al_head(args))) &&
    (!(al_equal(xa_air_opt_licm_type_of(al_nth(int64_t{1}, al_head(args)), al_at_c<2>(fx)), al_nth(int64_t{1}, al_head(ps)))))) {
    return nullptr;
  } else {
    return xa_air_opt_loop_arg_types_p(al_tail(args), al_tail(ps), fx);
  }
}

/// True when the value-table entry `e` of a used value defines it before position `i` of block `b` or in a dominator.
[[nodiscard]] AlVal xa_air_opt_loop_dom_use_p(auto e, auto b, int64_t i, auto fx) {
  return al_and(
    al_is_pair(e),
    [&]() -> AlVal {
      return al_and(
        al_is_int(al_nth(int64_t{3}, e)),
        [&]() -> AlVal {
          return al_and(
            al_is_int(al_nth(int64_t{4}, e)),
            [&]() -> AlVal {
              return al_if((al_nth(int64_t{3}, e) == b), [&]() { return (al_nth(int64_t{4}, e) < i); }, [&]() { return xa_air_v_dom_p(al_nth(int64_t{3}, e), b, al_at_c<5>(fx)); });
            }
          );
        }
      );
    }
  );
}

/// True when every instruction and the terminator of reachable block `b` read only dominating values.
[[nodiscard]] AlVal xa_air_opt_loop_dom_insts_p(auto insts, int64_t i, int64_t n, auto b, auto fx) {
  if (i >= n) {
    return true;
  } else {
    return al_and(
      xa_air_opt_loop_dom_ops_p(xa_air_inst_args(al_vec_ref(insts, i)), b, i, fx),
      [&]() -> AlVal {
        return xa_air_opt_loop_dom_insts_p(insts, al_fx_add(i, int64_t{1}), n, b, fx);
      }
    );
  }
}

/// SSA safety net over the reachable blocks `rpo` of a rewritten function: every use is dominated by its definition.
[[nodiscard]] AlVal xa_air_opt_loop_ssa_ok_p(auto rpo, auto fx) {
  if (al_is_null(rpo)) {
    return true;
  } else {
    const auto blk = al_vec_ref(al_at_c<0>(fx), al_head(rpo));
    const auto insts = xa_air_blk_insts(blk);
    const auto n = al_len(insts);
    const auto term = xa_air_blk_term(blk);
    return al_and(
      xa_air_opt_loop_dom_insts_p(insts, int64_t{0}, n, al_head(rpo), fx),
      [&]() -> AlVal {
        return al_and(
          xa_air_opt_loop_dom_ops_p(
            al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); }),
            al_head(rpo),
            n,
            fx
          ),
          [&]() -> AlVal {
            return xa_air_opt_loop_ssa_ok_p(al_tail(rpo), fx);
          }
        );
      }
    );
  }
}

/// True when a rewritten function keeps SSA dominance on its reachable blocks (checked before it is accepted).
[[nodiscard]] AlVal xa_air_opt_loop_fn_ok_p(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto blkidx = xa_air_fn_blkidx(fn);
  const auto pri = xa_air_opt_blks_pri(blocks, blkidx);
  const auto fx = std::vector<AlVal>{
    blocks,
    blkidx,
    xa_air_fn_valtbl(fn),
    al_nth(int64_t{0}, pri),
    al_nth(int64_t{1}, pri),
    al_nth(int64_t{2}, pri),
    nullptr,
    nullptr,
  };
  return xa_air_opt_loop_ssa_ok_p(al_nth(int64_t{1}, pri), fx);
}

/// Applies transformation `kind` ('bce, 'lsr or 'unroll) to a canonical loop: (new-fn . header-names) or nil.
[[nodiscard]] AlVal xa_air_opt_loop_apply(auto kind, auto fn, auto fx, auto lp, auto iv) {
  if (al_eq(kind, al_sym("bce"))) {
    return xa_air_opt_loop_bce(fn, fx, lp, iv);
  } else if (al_eq(kind, al_sym("lsr"))) {
    return xa_air_opt_loop_lsr(fn, fx, lp, iv);
  } else {
    return xa_air_opt_loop_unroll(fn, fx, lp, iv);
  }
}

/// Marks `kind` done for every header name.
[[nodiscard]] AlVal xa_air_opt_loop_mark(auto kind, auto names, auto done) {
  if (al_is_null(names)) {
    return done;
  } else {
    return xa_air_opt_loop_mark(
      kind,
      al_tail(names),
      al_put(done, al_cat(al_str(kind), al_cat(":", al_head(names))), true)
    );
  }
}

/// Gives an entry-block loop header a fresh empty preheader so the header has a unique outside predecessor.
[[nodiscard]] AlVal xa_air_opt_loop_canon_entry(auto fn, auto fx) {
  const auto blks = xa_air_opt_licm_vec_to_list(
    al_at_c<0>(fx),
    al_fx_sub(al_len(al_at_c<0>(fx)), int64_t{1}),
    nullptr
  );
  return xa_air_opt_rebuild_fn(
    fn,
    xa_air_list_to_vec(xa_air_opt_licm_entry_pre(blks, nullptr, al_at_c<1>(fx), al_at_c<2>(fx)))
  );
}

/// Function `fn` with a fresh block O passing its parameters (copies of header h's, facts kept) on to h, entered instead
/// of h by the predecessors `ps`: the outside ones and all latches but one (that latch alone then closes an inner loop
/// nested in O's, as LLVM's loop-simplify separates nested loops), or every latch (O then is the only latch).
[[nodiscard]] AlVal xa_air_opt_loop_fwd(auto fn, auto fx, int64_t h, auto ps) {
  const auto blocks = al_at_c<0>(fx);
  const auto hb = al_vec_ref(blocks, h);
  const auto on = xa_air_opt_loop_fresh_blk(
    xa_air_blk_name(hb),
    "_lo",
    int64_t{0},
    al_at_c<1>(fx),
    AlMap{}
  );
  const auto r = xa_air_opt_loop_name_vals(xa_air_blk_params(hb), fx, AlMap{}, al_put(AlMap{}, on, true));
  const auto ops = xa_air_opt_loop_ren_params(xa_air_blk_params(hb), al_head(r), nullptr);
  const auto ob = xa_air_mk_blk(
    int64_t{-1},
    on,
    ops,
    xa_air_list_to_vec(nullptr),
    xa_air_opt_loop_jump(
      al_list(
        al_sym("blk-ref"),
        xa_air_blk_name(hb),
        xa_air_opt_loop_param_vars(ops, nullptr)
      )
    ),
    nullptr
  );
  return xa_air_opt_rebuild_fn(
    fn,
    xa_air_list_to_vec(
      xa_air_opt_loop_blk_list(
        blocks,
        int64_t{0},
        al_len(blocks),
        xa_air_opt_loop_fwd_rm(ps, blocks, al_put(AlMap{}, xa_air_blk_name(hb), on), AlMap{}),
        al_list(ob),
        nullptr
      )
    )
  );
}

/// Replacement map retargeting, through `bm`, the edges of every block of `ps`.
[[nodiscard]] AlVal xa_air_opt_loop_fwd_rm(auto ps, auto blocks, auto bm, auto rm) {
  if (al_is_null(ps)) {
    return rm;
  } else {
    return xa_air_opt_loop_fwd_rm(
      al_tail(ps),
      blocks,
      bm,
      al_put(rm, al_head(ps), xa_air_opt_loop_retarget(al_vec_ref(blocks, al_head(ps)), bm, nullptr, nullptr))
    );
  }
}

/// True when block `tgt` is reachable from worklist `wl` without passing through blocks `s1` or `s2`.
[[nodiscard]] AlVal xa_air_opt_loop_reaches_p(auto wl, int64_t tgt, int64_t s1, int64_t s2, auto fx, auto seen) {
  if (al_is_null(wl)) {
    return nullptr;
  } else {
    const auto b = al_head(wl);
    if (!al_is_int(b)) {
      return xa_air_opt_loop_reaches_p(al_tail(wl), tgt, s1, s2, fx, seen);
    } else if (b == tgt) {
      return true;
    } else if ((b == s1) || (b == s2) || al_has(seen, b)) {
      return xa_air_opt_loop_reaches_p(al_tail(wl), tgt, s1, s2, fx, seen);
    } else {
      return xa_air_opt_loop_reaches_p(
        xa_air_opt_loop_ref_ids(
          xa_air_opt_loop_blk_refs(al_vec_ref(al_at_c<0>(fx), b)),
          al_at_c<1>(fx),
          al_tail(wl)
        ),
        tgt,
        s1,
        s2,
        fx,
        al_put(seen, b, true)
      );
    }
  }
}

/// BCE of a loop of header `h` with the latches `ls`, rebuilt by xa-air-opt-loop-fwd: first with every latch merged
/// (the paths of one loop body), then (two latches) with each latch in turn, largest natural loop first, closing an
/// inner loop whose guard exit reaches the separated outer latch: (new-fn . header-names) or nil. `cs` lists
/// `(preds . outer-latch)` candidates; an inner loop needs at least `mn` (4) checks to pay for its per-outer-trip guard.
[[nodiscard]] AlVal xa_air_opt_loop_sep_bce(auto cs, auto fn, auto fx, int64_t h, int64_t mn) {
  if (al_is_null(cs)) {
    return nullptr;
  } else {
    const auto cand = al_head(cs);
    const auto f1 = xa_air_opt_loop_fwd(fn, fx, h, al_head(cand));
    const auto fx1 = xa_air_opt_loop_fcx(f1);
    const auto lp = al_if(al_is_null(fx1), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_rec_n(h, fx1, int64_t{128}); });
    const auto iv = al_if(((!al_is_null(lp)) && al_is_int(al_at_c<4>(lp))), [&]() { return xa_air_opt_loop_iv_x(lp, fx1, int64_t{2}); }, [&]() { return nullptr; });
    const auto ok = al_and(
      (!al_is_null(iv)),
      [&]() -> AlVal {
        return al_or(
          al_is_null(al_tail(cand)),
          [&]() -> AlVal {
            return xa_air_opt_loop_reaches_p(
              al_list(al_get(al_at_c<1>(fx1), al_nth(int64_t{1}, al_at_c<7>(iv)))),
              al_tail(cand),
              h,
              al_at_c<4>(lp),
              fx1,
              AlMap{}
            );
          }
        );
      }
    );
    const auto r = al_if((!al_truthy(ok)), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_bce_n(f1, fx1, lp, iv, mn); });
    if (al_is_null(r)) {
      return xa_air_opt_loop_sep_bce(al_tail(cs), fn, fx, h, int64_t{4});
    } else {
      return r;
    }
  }
}

/// Candidate `(preds . outer-latch)` entries of xa-air-opt-loop-sep-bce for header `h` with latches `ls`: all latches
/// merged (`outer-latch` nil), then, for two latches only, each by decreasing natural-loop size with every other pred.
[[nodiscard]] AlVal xa_air_opt_loop_sep_sets(auto ls, auto fx, int64_t h) {
  return al_cons(al_cons(ls, nullptr), [&]() -> AlVal {
    if (al_is_pair(al_tail(al_tail(ls)))) {
      return nullptr;
    } else {
      const auto ord = xa_air_opt_loop_by_size(ls, fx, h, nullptr);
      const auto ps = al_get(al_at_c<3>(fx), h);
      return al_list(
        al_cons(xa_air_opt_licm_outside_preds(
          ps,
          al_put(AlMap{}, al_nth(int64_t{0}, ord), true),
          nullptr
        ), al_nth(int64_t{1}, ord)),
        al_cons(xa_air_opt_licm_outside_preds(
          ps,
          al_put(AlMap{}, al_nth(int64_t{1}, ord), true),
          nullptr
        ), al_nth(int64_t{0}, ord))
      );
    }
  }());
}

/// Latches `ls` of header `h` by decreasing natural-loop size, inserted as (latch size) into `acc`.
[[nodiscard]] AlVal xa_air_opt_loop_by_size(auto ls, auto fx, int64_t h, auto acc) {
  if (al_is_null(ls)) {
    return xa_air_opt_loop_ck_bids(acc, nullptr);
  } else {
    const auto sz = xa_air_opt_loop_ninsts(
      al_map_keys(xa_air_opt_licm_body_wl(
        al_list(al_head(ls)),
        al_put(AlMap{}, h, true),
        al_at_c<3>(fx),
        al_at_c<7>(fx)
      )),
      al_at_c<0>(fx),
      int64_t{0}
    );
    return xa_air_opt_loop_by_size(
      al_tail(ls),
      fx,
      h,
      xa_air_opt_loop_ins_desc(al_list(al_head(ls), sz), acc, nullptr)
    );
  }
}

/// List `ps` of (latch size) with `x` inserted before the first entry of a smaller size.
[[nodiscard]] AlVal xa_air_opt_loop_ins_desc(auto x, auto ps, auto acc) {
  if (al_is_null(ps) || (al_nth(int64_t{1}, x) > al_nth(int64_t{1}, al_head(ps)))) {
    return xa_rev_prepend(acc, al_cons(x, ps));
  } else {
    return xa_air_opt_loop_ins_desc(x, al_tail(ps), al_cons(al_head(ps), acc));
  }
}

/// Tries `kind` on the headers `hdrs` (inner loops first): returns (fn done real-p), or nil when no header is left.
/// BCE takes loops of up to 128 blocks and guards down the header's spine, and 'mbce only multi-latch loops (2 to 4
/// latches, xa-air-opt-loop-sep-bce); strength reduction takes the mode-1 guards, unrolling only the mode-0 ones.
[[nodiscard]] AlVal xa_air_opt_loop_try(auto kind, auto hdrs, auto fn, auto fx, auto done) {
  if (al_is_null(hdrs)) {
    return nullptr;
  } else {
    const auto h = al_head(hdrs);
    const auto hn = xa_air_blk_name(al_vec_ref(al_at_c<0>(fx), h));
    const auto bi = al_at_c<1>(fx);
    const auto key = al_cat(al_str(kind), al_cat(":", hn));
    const auto bce = (al_eq(kind, al_sym("bce")) || al_eq(kind, al_sym("mbce")));
    const auto skip = al_or(
      al_has(done, key),
      [&]() -> AlVal {
        return al_or(
          al_and(
            bce,
            [&]() -> AlVal {
              return (al_has(bi, al_cat(hn, "_lf0")) || al_has(bi, al_cat(hn, "_lve0")));
            }
          ),
          [&]() -> AlVal {
            return (al_eq(kind, al_sym("unroll")) && al_has(bi, al_cat(hn, "_lu0")));
          }
        );
      }
    );
    const auto ls = al_get(al_at_c<6>(fx), h);
    const auto lp = al_if(al_truthy(skip), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_rec_n(h, fx, (al_truthy(bce) ? int64_t{128} : int64_t{24})); });
    const auto iv = [&]() -> AlVal {
      if (al_is_null(lp)) {
        return nullptr;
      } else {
        return xa_air_opt_loop_iv_x(
          lp,
          fx,
          [&]() -> AlVal {
            if (al_truthy(bce)) {
              return int64_t{2};
            } else if (al_eq(kind, al_sym("lsr"))) {
              return int64_t{1};
            } else {
              return int64_t{0};
            }
          }()
        );
      }
    }();
    if (al_truthy(skip)) {
      return xa_air_opt_loop_try(kind, al_tail(hdrs), fn, fx, al_put(done, key, true));
    } else if (al_eq(kind, al_sym("mbce")) &&
      al_is_null(lp) &&
      al_is_pair(al_tail(ls)) &&
      (xa_list_len(ls) <= int64_t{4})) {
      if (h == int64_t{0}) {
        return al_list(xa_air_opt_loop_canon_entry(fn, fx), done, nullptr);
      } else {
        return xa_air_opt_loop_took(
          kind,
          xa_air_opt_loop_sep_bce(xa_air_opt_loop_sep_sets(ls, fx, h), fn, fx, h, int64_t{1}),
          hdrs,
          fn,
          fx,
          done,
          key
        );
      }
    } else if (al_is_null(iv) || al_eq(kind, al_sym("mbce"))) {
      return xa_air_opt_loop_try(kind, al_tail(hdrs), fn, fx, al_put(done, key, true));
    } else if (al_eq(al_at_c<4>(lp), al_sym("entry"))) {
      return al_list(xa_air_opt_loop_canon_entry(fn, fx), done, nullptr);
    } else {
      return xa_air_opt_loop_took(
        kind,
        xa_air_opt_loop_apply(kind, fn, fx, lp, iv),
        hdrs,
        fn,
        fx,
        done,
        key
      );
    }
  }
}

/// Outcome of xa-air-opt-loop-try for the rewrite `r` (or nil) of loop `key`: (fn done t) when it keeps SSA dominance
/// (xa-air-opt-loop-fn-ok-p), else the search goes on past the loop.
[[nodiscard]] AlVal xa_air_opt_loop_took(auto kind, auto r, auto hdrs, auto fn, auto fx, auto done, auto key) {
  if (al_is_null(r) || (!al_truthy(xa_air_opt_loop_fn_ok_p(al_head(r))))) {
    return xa_air_opt_loop_try(kind, al_tail(hdrs), fn, fx, al_put(done, key, true));
  } else {
    return al_list(
      al_head(r),
      xa_air_opt_loop_mark(kind, al_tail(r), al_put(done, key, true)),
      true
    );
  }
}

/// Runs `kind` until no loop is left, the budget is spent or the function has grown past 600 blocks: (fn done count).
[[nodiscard]] AlVal xa_air_opt_loop_phase(auto kind, auto fn, auto done, int64_t cnt, int64_t left) {
  const auto r = xa_air_opt_loop_phase_c(kind, fn, done, cnt, left, nullptr);
  return al_list(al_nth(int64_t{0}, r), al_nth(int64_t{1}, r), al_nth(int64_t{2}, r));
}

/// Function context of `fn` (xa-air-opt-loop-fcx), reusing `cache` `(fn0 . fx0)` when `fn` is still the very function
/// `fx0` was built for: a phase that rewrites nothing hands its context on, so a loop-carrying function whose loops no
/// phase transforms builds its CFG, RPO and dominator tables once instead of once per phase.
[[nodiscard]] AlVal xa_air_opt_loop_fcx_c(auto fn, auto cache) {
  if (al_is_pair(cache) && al_eq(al_head(cache), fn)) {
    return al_tail(cache);
  } else {
    return xa_air_opt_loop_fcx(fn);
  }
}

/// xa-air-opt-loop-phase threading the context cache `cache` (or nil): (fn done count cache), the returned cache
/// holding the context of the returned function when one was built for it.
[[nodiscard]] AlVal xa_air_opt_loop_phase_c(auto kind, auto fn, auto done, int64_t cnt, int64_t left, auto cache) {
  const auto fx = al_if(((left <= int64_t{0}) || (al_len(xa_air_fn_blocks(fn)) > int64_t{600})), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_fcx_c(fn, cache); });
  if (al_is_null(fx)) {
    return al_list(
      fn,
      done,
      cnt,
      al_if((al_is_pair(cache) && al_eq(al_head(cache), fn)), [&]() { return cache; }, [&]() { return nullptr; })
    );
  } else {
    const auto r = xa_air_opt_loop_try(
      kind,
      xa_air_opt_licm_headers(al_at_c<4>(fx), al_at_c<6>(fx), nullptr),
      fn,
      fx,
      done
    );
    if (al_is_null(r)) {
      return al_list(fn, done, cnt, al_cons(fn, fx));
    } else {
      return xa_air_opt_loop_phase_c(
        kind,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_if(al_truthy(al_nth(int64_t{2}, r)), [&]() { return al_fx_add(cnt, int64_t{1}); }, [&]() { return cnt; }),
        al_fx_sub(left, int64_t{1}),
        nullptr
      );
    }
  }
}

/// Runs nested fact propagation, BCE, 128-bit SIMD vectorization (skipped for functions marked `no-loop-vec`; every
/// target, wasm32 SIMD128 included, lowers the vector ops), multi-latch BCE (only when vectorization, whose two-latch trace and SLP forms
/// serve those loops better, rewrote nothing), strength-reduction and unrolling phases: returns (fn count). Phases share
/// one function context while none of them rewrites the function (xa-air-opt-loop-fcx-c).
[[nodiscard]] AlVal xa_air_opt_loop_phases(auto fn) {
  const auto fx0 = xa_air_opt_loop_fcx(fn);
  const auto f0 = al_if(al_is_null(fx0), [&]() { return fn; }, [&]() { return xa_air_opt_loop_prop_facts_fx(fn, fx0); });
  const auto p1 = xa_air_opt_loop_phase_c(
    al_sym("bce"),
    f0,
    AlMap{},
    int64_t{0},
    int64_t{6},
    al_if(al_eq(f0, fn), [&]() { return al_cons(fn, fx0); }, [&]() { return nullptr; })
  );
  const auto f1a = al_if((al_nth(int64_t{2}, p1) > int64_t{0}), [&]() { return xa_air_opt_l_fn_core(al_nth(int64_t{0}, p1)); }, [&]() { return al_nth(int64_t{0}, p1); });
  const auto f1b = al_if((al_nth(int64_t{2}, p1) > int64_t{0}), [&]() { return xa_word_l_bce_sar_fn(f1a); }, [&]() { return f1a; });
  const auto f1 = al_if(al_eq(f1b, f1a), [&]() { return f1a; }, [&]() { return xa_air_opt_l_fn_core(f1b); });
  const auto no_vec = al_or(
    xa_air_opt_licm_tag_p(xa_air_fn_attrs(f1), "no-loop-vec"),
    [&]() -> AlVal {
      return xa_air_opt_licm_tag_p(xa_air_fn_attrs(f1), "opt-size");
    }
  );
  const auto pv = [&]() -> AlVal {
    if (al_truthy(no_vec)) {
      return al_list(f1, al_nth(int64_t{1}, p1), al_nth(int64_t{2}, p1));
    } else {
      return xa_air_opt_loop_vec_phase_all(
        f1,
        al_nth(int64_t{1}, p1),
        al_nth(int64_t{2}, p1),
        int64_t{4}
      );
    }
  }();
  const auto vd = (al_nth(int64_t{2}, pv) > al_nth(int64_t{2}, p1));
  const auto f2 = al_if(al_truthy(vd), [&]() { return xa_air_opt_l_fn_core(al_nth(int64_t{0}, pv)); }, [&]() { return al_nth(int64_t{0}, pv); });
  const auto pm = [&]() -> AlVal {
    if (al_truthy(vd)) {
      return al_list(f2, al_nth(int64_t{1}, pv), al_nth(int64_t{2}, pv), nullptr);
    } else {
      return xa_air_opt_loop_phase_c(
        al_sym("mbce"),
        f2,
        al_nth(int64_t{1}, pv),
        al_nth(int64_t{2}, pv),
        int64_t{6},
        al_nth(int64_t{3}, p1)
      );
    }
  }();
  const auto f3 = al_if((al_nth(int64_t{2}, pm) > al_nth(int64_t{2}, pv)), [&]() { return xa_air_opt_l_fn_core(al_nth(int64_t{0}, pm)); }, [&]() { return al_nth(int64_t{0}, pm); });
  const auto p2 = xa_air_opt_loop_phase_c(
    al_sym("lsr"),
    f3,
    al_nth(int64_t{1}, pm),
    al_nth(int64_t{2}, pm),
    int64_t{6},
    al_nth(int64_t{3}, pm)
  );
  const auto p3 = xa_air_opt_loop_phase_c(
    al_sym("unroll"),
    al_nth(int64_t{0}, p2),
    al_nth(int64_t{1}, p2),
    al_nth(int64_t{2}, p2),
    int64_t{6},
    al_nth(int64_t{3}, p2)
  );
  return al_list(al_nth(int64_t{0}, p3), al_nth(int64_t{2}, p3));
}

/// Public AIR-L loop pass: loop BCE versioning, IV strength reduction and selective unrolling on `loop-opt`
/// functions, followed by the AIR-L core cleanup and LICM. Returns the input function unchanged when nothing applies.
[[nodiscard]] AlVal xa_air_opt_loop_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  const auto blkidx = xa_air_fn_blkidx(fn);
  if ((nb <= int64_t{1}) || (nb > int64_t{800}) || al_is_null(blkidx)) {
    return fn;
  } else if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else if (!(al_truthy(xa_air_opt_licm_has_retreat_p(blocks, int64_t{0}, nb, blkidx)))) {
    return fn;
  } else if (al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb))) {
    return fn;
  } else if (al_truthy(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(int64_t{0}, nb, nullptr), blocks))) {
    return fn;
  } else {
    const auto r = al_if((nb > int64_t{400}), [&]() { return al_list(fn, int64_t{0}); }, [&]() { return xa_air_opt_loop_phases(fn); });
    const auto f1 = al_if((al_nth(int64_t{1}, r) == int64_t{0}), [&]() { return fn; }, [&]() { return xa_word_loop_post_opt(al_nth(int64_t{0}, r)); });
    const auto f2 = xa_air_opt_r3_ml_loop_fn(f1);
    if (al_eq(f2, f1)) {
      return f1;
    } else {
      return xa_word_loop_post_opt(f2);
    }
  }
}

/// Applies xa-air-opt-loop-fn to every function of an AIR-L module record.
[[nodiscard]] AlVal xa_air_opt_loop_mod(auto lmod) {
  return xa_air_mk_mod(
    xa_air_mod_name(lmod),
    xa_air_mod_data(lmod),
    xa_air_opt_loop_fns(xa_air_mod_funcs(lmod), nullptr),
    xa_air_mod_attrs(lmod)
  );
}

/// Tail-recursive function-list loop backing xa-air-opt-loop-mod.
[[nodiscard]] AlVal xa_air_opt_loop_fns(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_loop_fns(al_tail(fns), al_cons(xa_air_opt_loop_fn(al_head(fns)), acc));
  }
}

/// Unwrap loop-invariant header params and single-predecessor block params to their canonical incoming operand (depth <= 8).
[[nodiscard]] AlVal xa_air_opt_lv_mmt_unwrap_inv(auto op, auto lp, auto fx, int64_t d) {
  if ((d >= int64_t{8}) || (!al_truthy(xa_air_opt_licm_var_p(op)))) {
    return op;
  } else {
    const auto vn = al_nth(int64_t{1}, op);
    const auto blocks = al_at_c<0>(fx);
    const auto site = xa_air_opt_licm_site(vn, al_at_c<2>(fx), blocks);
    const auto bid = al_if((al_is_pair(site) && al_is_null(al_nth(int64_t{1}, site))), [&]() { return al_nth(int64_t{0}, site); }, [&]() { return int64_t{-1}; });
    const auto blk = al_if((bid >= int64_t{0}), [&]() { return al_vec_ref(blocks, bid); }, [&]() { return nullptr; });
    const auto k = al_if(al_is_null(blk), [&]() { return int64_t{-1}; }, [&]() { return xa_air_opt_loop_param_idx(xa_air_blk_params(blk), vn, int64_t{0}); });
    const auto preds = al_if((k < int64_t{0}), [&]() { return nullptr; }, [&]() { return al_get(al_at_c<3>(fx), bid); });
    const auto pid = [&]() -> AlVal {
      if ((bid == al_at_c<0>(lp)) &&
        al_truthy(xa_air_opt_loop_inv_param_p(vn, lp, fx)) &&
        al_is_int(al_at_c<4>(lp))) {
        return al_at_c<4>(lp);
      } else if ((bid > int64_t{0}) && al_is_pair(preds) && al_is_null(al_tail(preds))) {
        return al_head(preds);
      } else {
        return int64_t{-1};
      }
    }();
    const auto arg = [&]() -> AlVal {
      if (pid < int64_t{0}) {
        return nullptr;
      } else {
        return xa_air_opt_lv_uniq_refs_arg(
          xa_air_opt_loop_blk_refs(al_vec_ref(blocks, pid)),
          xa_air_blk_name(blk),
          k,
          nullptr
        );
      }
    }();
    if (al_is_null(arg) || al_eq(arg, al_sym("many")) || al_equal(arg, op)) {
      return op;
    } else {
      return xa_air_opt_lv_mmt_unwrap_inv(arg, lp, fx, al_fx_add(d, int64_t{1}));
    }
  }
}

/// Whether untagged `i64` select operand `arg` matches compare operand `c` (untagged `i64` or tagged `8*x`).
[[nodiscard]] AlVal xa_air_opt_lv_mmt_sel_same_p(auto arg, auto c, auto lp, auto fx) {
  if (al_equal(arg, c)) {
    return true;
  } else if (al_is_pair(arg) &&
    al_eq(al_head(arg), al_sym("imm-i")) &&
    al_is_int(al_nth(int64_t{1}, arg)) &&
    al_equal(c, al_list(al_sym("imm-i"), (int64_t{8} * al_nth(int64_t{1}, arg))))) {
    return true;
  } else if (al_equal(xa_air_opt_loop_def_op(c, fx), "l.shl") &&
    al_equal(xa_air_opt_loop_def_args(c, fx), al_list(arg, al_list(al_sym("imm-i"), int64_t{3})))) {
    return true;
  } else if (al_equal(xa_air_opt_loop_def_op(arg, fx), "l.sar") &&
    al_equal(al_nth(int64_t{1}, xa_air_opt_loop_def_args(arg, fx)), al_list(al_sym("imm-i"), int64_t{3}))) {
    const auto sa = al_nth(int64_t{0}, xa_air_opt_loop_def_args(arg, fx));
    return (al_equal(sa, c) ||
      (al_equal(xa_air_opt_loop_def_op(sa, fx), "l.val.bits") &&
        al_equal(xa_air_opt_loop_def_op(c, fx), "l.val.bits") &&
        al_equal(xa_air_opt_lv_mmt_unwrap_inv(
          al_head(xa_air_opt_loop_def_args(sa, fx)),
          lp,
          fx,
          int64_t{0}
        ), xa_air_opt_lv_mmt_unwrap_inv(
          al_head(xa_air_opt_loop_def_args(c, fx)),
          lp,
          fx,
          int64_t{0}
        ))));
  } else if (al_equal(xa_air_opt_loop_def_op(arg, fx), "l.select") &&
    al_equal(xa_air_opt_loop_def_op(c, fx), "l.val.bits")) {
    const auto sa = xa_air_opt_loop_def_args(arg, fx);
    const auto cv = al_head(xa_air_opt_loop_def_args(c, fx));
    const auto ca = al_if(al_equal(xa_air_opt_loop_def_op(cv, fx), "l.select"), [&]() { return xa_air_opt_loop_def_args(cv, fx); }, [&]() { return nullptr; });
    return al_and(
      (xa_list_len(sa) == int64_t{3}),
      [&]() -> AlVal {
        return al_and(
          (xa_list_len(ca) == int64_t{3}),
          [&]() -> AlVal {
            return al_and(
              al_equal(al_nth(int64_t{0}, sa), al_nth(int64_t{0}, ca)),
              [&]() -> AlVal {
                return al_and(
                  xa_air_opt_lv_mmt_val_pair_p(al_nth(int64_t{1}, sa), al_nth(int64_t{1}, ca), lp, fx),
                  [&]() -> AlVal {
                    return xa_air_opt_lv_mmt_val_pair_p(al_nth(int64_t{2}, sa), al_nth(int64_t{2}, ca), lp, fx);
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

/// Whether untagged `i64` operand `u` represents the same value as tagged `val` operand `v`.
[[nodiscard]] AlVal xa_air_opt_lv_mmt_val_pair_p(auto u, auto v, auto lp, auto fx) {
  if (al_equal(xa_air_opt_loop_def_op(v, fx), "l.fix.word") &&
    al_truthy(xa_air_opt_lv_mmt_sel_same_p(u, al_head(xa_air_opt_loop_def_args(v, fx)), lp, fx))) {
    return true;
  } else if (al_equal(xa_air_opt_loop_def_op(u, fx), "l.sar") &&
    al_equal(al_nth(int64_t{1}, xa_air_opt_loop_def_args(u, fx)), al_list(al_sym("imm-i"), int64_t{3})) &&
    al_equal(xa_air_opt_loop_def_op(al_nth(int64_t{0}, xa_air_opt_loop_def_args(u, fx)), fx), "l.val.bits") &&
    al_equal(xa_air_opt_lv_mmt_unwrap_inv(
      al_head(xa_air_opt_loop_def_args(al_nth(int64_t{0}, xa_air_opt_loop_def_args(u, fx)), fx)),
      lp,
      fx,
      int64_t{0}
    ), xa_air_opt_lv_mmt_unwrap_inv(v, lp, fx, int64_t{0}))) {
    return true;
  } else if (al_is_pair(u) &&
    al_eq(al_head(u), al_sym("imm-i")) &&
    al_is_int(al_nth(int64_t{1}, u)) &&
    ((al_equal(xa_air_opt_loop_def_op(v, fx), "h.const") &&
        al_equal(al_head(xa_air_opt_loop_def_args(v, fx)), u)) ||
      (al_truthy(xa_air_opt_licm_var_p(v)) &&
        al_truthy([&]() -> AlVal {
          const auto ve = al_get(al_at_c<2>(fx), al_nth(int64_t{1}, v));
          const auto rg = al_if(al_is_pair(ve), [&]() { return xa_air_opt_bw_range_fact(al_nth(int64_t{2}, ve)); }, [&]() { return nullptr; });
          return (al_is_pair(rg) &&
            al_equal(al_head(rg), al_nth(int64_t{1}, u)) &&
            al_equal(al_tail(rg), al_nth(int64_t{1}, u)));
        }())))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Resolves `i32` operand `b` (tagged `tag-p = t` or untagged `tag-p = nil`): diamond join parameter or `l.select`
/// becomes `('mm vop A B)` (depth `d` left; integer min/max is exact in either operand order), else an i32 map leaf.
[[nodiscard]] AlVal xa_air_opt_lv_mmt_i32(auto b, int64_t d, auto tag_p, auto lp, auto iv, auto fx) {
  if (!al_truthy(tag_p)) {
    const auto sl = xa_air_opt_lv_mmt_i32_sel(b, d, lp, iv, fx);
    if (!al_is_null(sl)) {
      return sl;
    } else {
      return xa_air_opt_lv_map_leaf(b, "i32", "i32-vec", int64_t{4}, nullptr, lp, iv, fx);
    }
  } else {
    const auto pa = al_if(al_equal(xa_air_opt_loop_def_op(b, fx), "l.val.bits"), [&]() { return al_head(xa_air_opt_loop_def_args(b, fx)); }, [&]() { return nullptr; });
    const auto hit = [&]() -> AlVal {
      if ((d > int64_t{0}) && al_truthy(xa_air_opt_licm_var_p(pa))) {
        return xa_air_opt_lv_find_bparam(
          al_at_c<2>(lp),
          al_at_c<0>(lp),
          al_at_c<0>(fx),
          al_nth(int64_t{1}, pa)
        );
      } else {
        return nullptr;
      }
    }();
    const auto dm = [&]() -> AlVal {
      if (!al_is_null(hit)) {
        return xa_air_opt_lv_mmt_dmd(al_head(hit), lp, fx);
      } else if ((d > int64_t{0}) &&
        (!al_is_null(pa)) &&
        al_equal(xa_air_opt_loop_def_op(pa, fx), "l.select")) {
        const auto sa = xa_air_opt_loop_def_args(pa, fx);
        const auto cm = al_if((xa_list_len(sa) == int64_t{3}), [&]() { return xa_air_opt_lv_mmt_cmp(al_nth(int64_t{0}, sa), fx); }, [&]() { return nullptr; });
        if (al_is_null(cm)) {
          return nullptr;
        } else {
          return al_list(
            al_nth(int64_t{0}, cm),
            al_nth(int64_t{1}, cm),
            al_nth(int64_t{2}, cm),
            al_nth(int64_t{1}, sa),
            al_nth(int64_t{2}, sa)
          );
        }
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(dm)) {
      return xa_air_opt_lv_mmt_i32_dm(dm, d, lp, iv, fx);
    } else if (!al_is_null(hit)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_map_leaf(b, "i32", "i32-vec", int64_t{4}, true, lp, iv, fx);
    }
  }
}

