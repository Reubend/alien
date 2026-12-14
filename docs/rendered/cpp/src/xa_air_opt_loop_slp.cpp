// [Alien pure view (cpp) | 205 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_air_opt_lv_u_pwf_insts_p(auto insts, int64_t i, int64_t n, auto pb, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_u_chk(auto c, auto pb, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_ev_var(auto vn, auto cx, auto xv, auto ms, auto flags, int64_t d);
[[nodiscard]] AlVal xa_air_opt_lv_ev_ins(auto ins, auto cx, auto xv, auto ms, auto flags, int64_t d);
[[nodiscard]] AlVal xa_air_opt_lv_ev_args(auto args, auto cx, auto xv, auto ms, auto flags, int64_t d, auto acc, int64_t k, int64_t ndep, int64_t dpos);
[[nodiscard]] AlVal xa_air_opt_lv_ev_op(auto op, auto dn, auto dty, auto ops, auto ms, auto flags, int64_t ndep, int64_t dpos, auto dkey, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_sks(auto as, auto cx, int64_t d, auto acc);
[[nodiscard]] AlVal xa_air_opt_lv_u_ults(auto is, auto n, auto ms, auto fx, auto conds);
[[nodiscard]] AlVal xa_air_opt_lv_cn(auto a, auto cx, int64_t d);
[[nodiscard]] AlVal xa_air_opt_lv_cn_var(auto vn, auto cx, int64_t d);
[[nodiscard]] AlVal xa_air_opt_lv_cn_comb(auto x, auto y, int64_t sgn);
[[nodiscard]] AlVal xa_air_opt_lv_cn_sar(auto x, auto cx);
[[nodiscard]] AlVal xa_air_opt_lv_vt_subint_bin(auto op, auto args, auto ety, auto is_u8, auto tag_p, auto wrap_p, auto cx, auto lds, int64_t d);
[[nodiscard]] AlVal xa_air_opt_lv_vt_op(auto r, auto cx, auto ety, auto lds, int64_t d);
[[nodiscard]] AlVal xa_air_opt_lv_slp_idx_key(auto op, auto pb, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_mem_op_p(auto a, auto xs);
[[nodiscard]] AlVal xa_air_opt_lv_slp_part_out(auto rk, auto m, auto acc);
[[nodiscard]] AlVal xa_air_opt_lv_sv_op(auto r, auto cx, auto env, auto bm, auto lds, auto vty, auto ms, int64_t d);
[[nodiscard]] AlVal xa_air_opt_lv_sv_comm_p(auto a, auto vop, auto cx, auto bm, auto vty);
[[nodiscard]] AlVal xa_air_opt_lv_sv_tree_op(auto node, auto cx, auto env, auto bm, auto lds, auto vty, auto ms, int64_t d);
[[nodiscard]] AlVal xa_air_opt_lv_sv_rebc(auto a, auto cx, auto env, auto bm, auto vty, auto ms);
[[nodiscard]] AlVal xa_air_opt_lv_uses_any_p(auto args, auto m);
[[nodiscard]] AlVal xa_air_opt_lv_put_ds(auto ds, auto m);
[[nodiscard]] AlVal xa_air_opt_lv_slp_gk(auto gs, int64_t k, auto cx, auto env, auto bm, auto lds, auto vty, auto ms, auto acc, auto any);
[[nodiscard]] AlVal xa_air_opt_lv_slp_stores(auto evs, auto cx, auto env, auto vty, auto ms);
[[nodiscard]] AlVal xa_air_opt_lv_u_fold(auto its, auto adds, auto acc);
[[nodiscard]] AlVal xa_air_opt_lv_u_sink(auto insts, auto jargs);
[[nodiscard]] AlVal xa_air_opt_lv_u_sink_names(auto as, auto m);
[[nodiscard]] AlVal xa_air_opt_lv_u_sink_scan(auto rv, auto luse, auto nuse, auto lat);
[[nodiscard]] AlVal xa_air_opt_lv_u_sink_op_p(auto op);
[[nodiscard]] AlVal xa_air_opt_lv_u_sink_pick(auto insts, auto lat, auto moved, auto acc);
[[nodiscard]] AlVal xa_air_opt_lv_slp_nn(auto nn, auto invs, auto cx, auto ms, auto conds, auto bm);
[[nodiscard]] AlVal xa_air_opt_lv_u_dual_asm(auto fn, auto fx, auto lp, auto dk, auto wa, auto d1, auto d2, auto nm, auto arm2, auto arm4);
[[nodiscard]] AlVal xa_air_opt_lv_mark_wfh(auto b);
[[nodiscard]] AlVal xa_air_opt_lv_u_has_w_p(auto chks);
[[nodiscard]] AlVal xa_air_opt_lv_w4_ety_p(auto ety, auto gs);
[[nodiscard]] AlVal xa_air_opt_lv_w4_ops_p(auto wl, auto allow);
[[nodiscard]] AlVal xa_air_opt_lv_w4_gs_p(auto gs, int64_t w256);
[[nodiscard]] AlVal xa_air_opt_lv_press_ok_p(auto vb, auto vh, auto bm, auto fx, auto strict, auto multi);
[[nodiscard]] AlVal xa_air_opt_lv_press(auto vb, auto vh, auto bm, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_press_gvn(auto insts, int64_t i, int64_t n, auto cn, auto seen, auto acc);
[[nodiscard]] AlVal xa_air_opt_lv_press_scan(auto insts, int64_t i, auto bt, auto pt, auto bm, auto fx, auto s);
[[nodiscard]] AlVal xa_air_opt_lv_press_live_p(auto ds, auto s);
[[nodiscard]] AlVal xa_air_opt_lv_press_use(auto as, auto bt, auto pt, auto bm, auto fx, auto s);
[[nodiscard]] AlVal xa_air_opt_lv_press_kill(auto ds, auto s);
[[nodiscard]] AlVal xa_air_opt_lv_ps_set(auto s, int64_t j, auto v);
[[nodiscard]] AlVal xa_air_opt_lv_press_dnames(auto ds, auto acc);
[[nodiscard]] AlVal xa_air_opt_lv_press_defs(auto insts, int64_t i, int64_t n, auto m);
[[nodiscard]] AlVal xa_air_opt_lv_press_ds(auto ds, auto m);
[[nodiscard]] AlVal xa_air_opt_lv_press_of(auto nm, auto bt, auto pt, auto bm, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_press_cls(auto ty);
[[nodiscard]] AlVal xa_air_opt_lv_dv(auto r, auto cx, int64_t c, int64_t d);
[[nodiscard]] AlVal xa_air_opt_lv_dv1(auto r, auto cx, int64_t c, int64_t d);
[[nodiscard]] AlVal xa_air_opt_lv_dv2(auto r, auto cx, int64_t c, int64_t d);
[[nodiscard]] AlVal xa_air_opt_lv_fr_emit_op(auto nd, auto off, auto lmap, auto smap, auto vty, auto ms, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_fr_mk_exit(auto ve_nm, auto lp, auto mode, auto specs, auto cidxs, auto vty, auto fx, auto taken);
[[nodiscard]] AlVal xa_air_opt_lv_fmm_has_uidx_p(int64_t uidx, auto items);

/// Normalized relation (rel . t-on-true) of a header comparison `cop` read as `A rel B` with A its first operand, or
/// its second when `swapped` (`(l.lt B A)` is `not (A <= B)`); nil for any other opcode.
[[nodiscard]] AlVal xa_air_opt_lv_u_rel(auto cop, auto swapped) {
  if (al_equal(cop, "l.lt")) {
    if (al_truthy(swapped)) {
      return al_cons(al_sym("le"), nullptr);
    } else {
      return al_cons(al_sym("lt"), true);
    }
  } else if (al_equal(cop, "l.le")) {
    if (al_truthy(swapped)) {
      return al_cons(al_sym("lt"), nullptr);
    } else {
      return al_cons(al_sym("le"), true);
    }
  } else if (al_equal(cop, "l.gt")) {
    if (al_truthy(swapped)) {
      return al_cons(al_sym("lt"), true);
    } else {
      return al_cons(al_sym("le"), nullptr);
    }
  } else if (al_equal(cop, "l.ge")) {
    if (al_truthy(swapped)) {
      return al_cons(al_sym("le"), true);
    } else {
      return al_cons(al_sym("lt"), nullptr);
    }
  } else {
    return nullptr;
  }
}

/// IV side of a guard operand.
[[nodiscard]] AlVal xa_air_opt_lv_u_xside(auto a, auto h, auto fx) {
  const auto op = xa_air_opt_loop_def_op(a, fx);
  const auto aa = al_if(al_equal(op, "l.add"), [&]() { return xa_air_opt_loop_def_args(a, fx); }, [&]() { return nullptr; });
  const auto c0 = al_if((xa_list_len(aa) == int64_t{2}), [&]() { return xa_air_opt_loop_imm(al_nth(int64_t{1}, aa)); }, [&]() { return nullptr; });
  const auto c1 = al_if((xa_list_len(aa) == int64_t{2}), [&]() { return xa_air_opt_loop_imm(al_nth(int64_t{0}, aa)); }, [&]() { return nullptr; });
  const auto xc = [&]() -> AlVal {
    if (al_is_int(c0)) {
      return al_cons(al_nth(int64_t{0}, aa), c0);
    } else if (al_is_int(c1)) {
      return al_cons(al_nth(int64_t{1}, aa), c1);
    } else {
      return al_cons(a, int64_t{0});
    }
  }();
  const auto x = al_head(xc);
  const auto hps = xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), h));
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
  const auto k = al_if(al_truthy(xa_air_opt_licm_var_p(pv)), [&]() { return xa_air_opt_loop_param_idx(hps, al_nth(int64_t{1}, pv), int64_t{0}); }, [&]() { return int64_t{-1}; });
  const auto pty = al_if((k < int64_t{0}), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, al_nth(k, hps)); });
  const auto tagged = al_and(
    al_equal(pty, "val"),
    [&]() -> AlVal {
      return al_and(
        al_equal(xop, "l.val.bits"),
        [&]() -> AlVal {
          return xa_air_opt_licm_tag_p(al_nth(int64_t{2}, al_nth(k, hps)), "fix");
        }
      );
    }
  );
  const auto c = al_tail(xc);
  if ((k >= int64_t{0}) &&
    (c >= int64_t{0}) &&
    (c < int64_t{1048576}) &&
    (al_truthy(tagged) || (al_equal(pty, "i64") && (!(al_equal(xop, "l.val.bits"))))) &&
    ((!al_truthy(tagged)) || ((c & int64_t{7}) == int64_t{0})) &&
    (!(al_truthy(xa_air_opt_loop_all_latches_inv_p(
      al_get(al_at_c<6>(fx), h),
      xa_air_blk_name(al_vec_ref(al_at_c<0>(fx), h)),
      al_nth(int64_t{1}, pv),
      k,
      al_at_c<0>(fx)
    ))))) {
    return al_list(k, al_nth(int64_t{1}, pv), tagged, c, x);
  } else {
    return nullptr;
  }
}

/// Guard of a two-latch header `h`: #(t-ref e-ref pidx pname tagged c rel l-opnd x-opnd) where the main arm T runs
/// while `X + c REL L` (REL 'lt or 'le) holds and E is the remainder arm, or nil.
[[nodiscard]] AlVal xa_air_opt_lv_u_guard(auto h, auto fx) {
  const auto term = xa_air_blk_term(al_vec_ref(al_at_c<0>(fx), h));
  const auto args = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  const auto ok = al_and(
    (!al_is_null(term)),
    [&]() -> AlVal {
      return al_and(
        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br"),
        [&]() -> AlVal {
          return al_and(
            (xa_list_len(args) == int64_t{3}),
            [&]() -> AlVal {
              return al_and(
                xa_air_opt_licm_var_p(al_nth(int64_t{0}, args)),
                [&]() -> AlVal {
                  return al_and(
                    xa_air_opt_loop_ref_p(al_nth(int64_t{1}, args)),
                    [&]() -> AlVal {
                      return al_and(
                        xa_air_opt_loop_ref_p(al_nth(int64_t{2}, args)),
                        [&]() -> AlVal {
                          return al_equal(xa_air_opt_loop_dblk(al_nth(int64_t{1}, al_nth(int64_t{0}, args)), fx), h);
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
  const auto cop = al_if(al_truthy(ok), [&]() { return xa_air_opt_loop_def_op(al_nth(int64_t{0}, args), fx); }, [&]() { return nullptr; });
  const auto ca = al_if(al_truthy(ok), [&]() { return xa_air_opt_loop_def_args(al_nth(int64_t{0}, args), fx); }, [&]() { return nullptr; });
  const auto s0 = al_if((xa_list_len(ca) == int64_t{2}), [&]() { return xa_air_opt_lv_u_xside(al_nth(int64_t{0}, ca), h, fx); }, [&]() { return nullptr; });
  const auto s1 = al_if((al_is_null(s0) && (xa_list_len(ca) == int64_t{2})), [&]() { return xa_air_opt_lv_u_xside(al_nth(int64_t{1}, ca), h, fx); }, [&]() { return nullptr; });
  const auto rl = [&]() -> AlVal {
    if (!al_is_null(s0)) {
      return xa_air_opt_lv_u_rel(cop, nullptr);
    } else if (!al_is_null(s1)) {
      return xa_air_opt_lv_u_rel(cop, true);
    } else {
      return nullptr;
    }
  }();
  const auto xs = al_if(al_is_null(s0), [&]() { return s1; }, [&]() { return s0; });
  if (al_is_null(rl)) {
    return nullptr;
  } else {
    return std::vector<AlVal>{
      al_nth((al_truthy(al_tail(rl)) ? int64_t{1} : int64_t{2}), args),
      al_nth((al_truthy(al_tail(rl)) ? int64_t{2} : int64_t{1}), args),
      al_nth(int64_t{0}, xs),
      al_nth(int64_t{1}, xs),
      al_nth(int64_t{2}, xs),
      al_nth(int64_t{3}, xs),
      al_head(rl),
      al_if(al_is_null(s0), [&]() { return al_nth(int64_t{0}, ca); }, [&]() { return al_nth(int64_t{1}, ca); }),
      al_nth(int64_t{4}, xs),
    };
  }
}

/// True when no block of `bids` other than `h` lies in the block-id map `other`.
[[nodiscard]] AlVal xa_air_opt_lv_u_disj_p(auto bids, int64_t h, auto other) {
  if (al_is_null(bids)) {
    return true;
  } else if ((!(al_head(bids) == h)) && al_has(other, al_head(bids))) {
    return nullptr;
  } else {
    return xa_air_opt_lv_u_disj_p(al_tail(bids), h, other);
  }
}

/// Virtual canonical loop #(h body bids latch pre hname la pa) of the main arm of two-latch header `h` with guard.
[[nodiscard]] AlVal xa_air_opt_lv_u_rec(auto h, auto g, auto fx) {
  const auto blocks = al_at_c<0>(fx);
  const auto preds_m = al_at_c<3>(fx);
  const auto latches = al_get(al_at_c<6>(fx), h);
  const auto ti = al_get(al_at_c<1>(fx), al_nth(int64_t{1}, al_at_c<0>(g)));
  const auto ei = al_get(al_at_c<1>(fx), al_nth(int64_t{1}, al_at_c<1>(g)));
  const auto two = (al_is_pair(latches) &&
    al_is_pair(al_tail(latches)) &&
    al_is_null(al_tail(al_tail(latches))) &&
    al_is_int(ti) &&
    al_is_int(ei));
  const auto b1 = [&]() -> AlVal {
    if (al_truthy(two)) {
      return xa_air_opt_licm_body_wl(
        al_list(al_head(latches)),
        al_put(AlMap{}, h, true),
        preds_m,
        al_at_c<7>(fx)
      );
    } else {
      return nullptr;
    }
  }();
  const auto b2 = [&]() -> AlVal {
    if (al_truthy(two)) {
      return xa_air_opt_licm_body_wl(
        al_list(al_nth(int64_t{1}, latches)),
        al_put(AlMap{}, h, true),
        preds_m,
        al_at_c<7>(fx)
      );
    } else {
      return nullptr;
    }
  }();
  const auto m1 = al_and(
    two,
    [&]() -> AlVal {
      return (al_has(b1, ti) && (!(al_has(b1, ei))) && al_has(b2, ei) && (!(al_has(b2, ti))));
    }
  );
  const auto m2 = al_and(
    two,
    [&]() -> AlVal {
      return (al_has(b2, ti) && (!(al_has(b2, ei))) && al_has(b1, ei) && (!(al_has(b1, ti))));
    }
  );
  const auto bm = [&]() -> AlVal {
    if (al_truthy(m1)) {
      return b1;
    } else if (al_truthy(m2)) {
      return b2;
    } else {
      return nullptr;
    }
  }();
  const auto bo = al_if(al_truthy(m1), [&]() { return b2; }, [&]() { return b1; });
  const auto bids = al_if(al_is_null(bm), [&]() { return nullptr; }, [&]() { return xa_air_opt_licm_body_order(al_at_c<4>(fx), bm, nullptr); });
  const auto outs = [&]() -> AlVal {
    if (al_is_null(bm)) {
      return nullptr;
    } else {
      return xa_air_opt_licm_outside_preds(
        xa_air_opt_licm_outside_preds(al_get(preds_m, h), bm, nullptr),
        bo,
        nullptr
      );
    }
  }();
  const auto pre = [&]() -> AlVal {
    if (al_is_null(bm)) {
      return nullptr;
    } else if (h == int64_t{0}) {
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
  const auto lat = al_if(al_truthy(m1), [&]() { return al_head(latches); }, [&]() { return al_nth(int64_t{1}, latches); });
  const auto hname = xa_air_blk_name(al_vec_ref(blocks, h));
  if (al_is_null(pre) ||
    (xa_list_len(bids) > int64_t{96}) ||
    (!(al_truthy(xa_air_opt_lv_u_disj_p(bids, al_narrow<int64_t>(h), bo)))) ||
    (!(al_equal(al_get(preds_m, ti), al_list(h)))) ||
    al_truthy(xa_air_opt_loop_nested_p(bids, h, al_at_c<6>(fx)))) {
    return nullptr;
  } else if (al_eq(pre, al_sym("entry"))) {
    return al_sym("entry");
  } else {
    const auto la = xa_air_opt_loop_edge_args(al_vec_ref(blocks, lat), hname);
    const auto pa = xa_air_opt_loop_edge_args(al_vec_ref(blocks, pre), hname);
    if (al_eq(la, al_sym("no")) || al_eq(pa, al_sym("no"))) {
      return nullptr;
    } else {
      return std::vector<AlVal>{h, bm, bids, lat, pre, hname, la, pa};
    }
  }
}

/// IV record #(pidx pname pval x l step t-ref e-ref 'add nil nil nil k span) of a two-latch main arm, whose latch.
[[nodiscard]] AlVal xa_air_opt_lv_u_iv(auto lp, auto g, auto fx) {
  const auto pidx = al_at_c<2>(g);
  const auto pval = al_at_c<4>(g);
  const auto d = xa_air_opt_loop_plain_step(al_nth(pidx, al_at_c<6>(lp)), al_at_c<3>(g), pval, fx);
  const auto c = al_at_c<5>(g);
  const auto kg = al_if(al_eq(al_at_c<6>(g), al_sym("lt")), [&]() { return al_fx_add(c, (al_truthy(pval) ? int64_t{8} : int64_t{1})); }, [&]() { return c; });
  const auto k = al_if((al_is_int(d) && (d > kg)), [&]() { return d; }, [&]() { return kg; });
  if (al_is_int(d)) {
    return std::vector<AlVal>{
      pidx,
      al_at_c<3>(g),
      pval,
      al_at_c<8>(g),
      al_at_c<7>(g),
      d,
      al_at_c<0>(g),
      al_at_c<1>(g),
      al_sym("add"),
      nullptr,
      nullptr,
      nullptr,
      k,
      int64_t{0},
    };
  } else {
    return nullptr;
  }
}

/// Operand `a` resolved through the hot-path block-parameter bindings `pb`.
[[nodiscard]] AlVal xa_air_opt_lv_u_res(auto a, auto pb, int64_t d) {
  if (al_truthy(xa_air_opt_licm_var_p(a)) &&
    al_has(pb, al_nth(int64_t{1}, a)) &&
    (d < int64_t{64})) {
    return xa_air_opt_lv_u_res(al_get(pb, al_nth(int64_t{1}, a)), pb, al_fx_add(d, int64_t{1}));
  } else {
    return a;
  }
}

/// True when `(l.load (type f64|f32) V (i off))` reads an immutable constant datum (`(h.const (data ...))`) at off >= 0.
// local
[[nodiscard]] AlVal xa_air_opt_lv_u_constld_p(auto args, auto pb, auto fx) {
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
                [&]() -> AlVal {
                  const auto ty = al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, args)));
                  return (al_equal(ty, "f64") || al_equal(ty, "f32"));
                }(),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto v = xa_air_opt_lv_u_res(al_nth(int64_t{1}, args), pb, int64_t{0});
                    const auto off = xa_air_opt_loop_imm(al_nth(int64_t{2}, args));
                    const auto dins = al_if(al_truthy(xa_air_opt_licm_var_p(v)), [&]() { return xa_air_opt_loop_def(al_nth(int64_t{1}, v), fx); }, [&]() { return nullptr; });
                    const auto da = al_if(((!al_is_null(dins)) && al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(dins)), "h.const")), [&]() { return xa_air_inst_args(dins); }, [&]() { return nullptr; });
                    return (al_is_int(off) &&
                      (off >= int64_t{0}) &&
                      al_is_pair(da) &&
                      al_is_null(al_tail(da)) &&
                      al_is_pair(al_head(da)) &&
                      al_eq(al_head(al_head(da)), al_sym("imm-data")));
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

/// True when `(l.load (type T) V (i off))` reads an immutable packed-vector/string length word or constant float datum.
[[nodiscard]] AlVal xa_air_opt_lv_u_lenld_p(auto args, auto pb, auto fx) {
  return al_or(
    xa_air_opt_lv_u_constld_p(args, pb, fx),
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
                      return [&]() -> AlVal {
                        const auto v = xa_air_opt_lv_u_res(al_nth(int64_t{1}, args), pb, int64_t{0});
                        const auto f = al_if(al_truthy(xa_air_opt_licm_var_p(v)), [&]() { return xa_air_opt_licm_facts_of(al_nth(int64_t{1}, v), al_at_c<2>(fx)); }, [&]() { return nullptr; });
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

/// Walk class of a main-arm instruction.
[[nodiscard]] AlVal xa_air_opt_lv_u_class(auto ins, auto pb, auto fx) {
  const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  if (al_eq(xa_air_opt_licm_op_class(op), al_sym("pure")) && (!(al_equal(op, "l.sym.addr")))) {
    return al_sym("emit");
  } else if (al_truthy(xa_air_opt_lv_cmp_op_p(op))) {
    return al_sym("emit");
  } else if (al_equal(op, "l.load")) {
    if (al_truthy(xa_air_opt_lv_u_lenld_p(args, pb, fx))) {
      return al_sym("emit");
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "l.loadx")) {
    return al_sym("ld");
  } else if (al_equal(op, "l.storex")) {
    if ((xa_list_len(args) == int64_t{6}) &&
      al_is_pair(al_nth(int64_t{0}, args)) &&
      al_eq(al_head(al_nth(int64_t{0}, args)), al_sym("imm-type")) &&
      al_truthy(xa_air_opt_licm_str_in_p(
        al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, args))),
        al_list("f64", "i64", "i32", "i16", "i8", "f32")
      ))) {
      return al_sym("st");
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "call.rt") && al_equal(xa_air_v_callee_name(args), "rt_w1d_vec_writable")) {
    return al_sym("wr");
  } else if (al_truthy(xa_air_opt_licm_sandbox_tc_p(op, args))) {
    return al_sym("sb");
  } else {
    return nullptr;
  }
}

/// Walk state #(env pb items lds sts chks taken n la lar) with field `i` replaced by `v`.
[[nodiscard]] AlVal xa_air_opt_lv_u_ws(auto ws, int64_t i, auto v) {
  return std::vector<AlVal>{
    al_if((i == int64_t{0}), [&]() { return v; }, [&]() { return al_at_c<0>(ws); }),
    al_if((i == int64_t{1}), [&]() { return v; }, [&]() { return al_at_c<1>(ws); }),
    al_if((i == int64_t{2}), [&]() { return v; }, [&]() { return al_at_c<2>(ws); }),
    al_if((i == int64_t{3}), [&]() { return v; }, [&]() { return al_at_c<3>(ws); }),
    al_if((i == int64_t{4}), [&]() { return v; }, [&]() { return al_at_c<4>(ws); }),
    al_if((i == int64_t{5}), [&]() { return v; }, [&]() { return al_at_c<5>(ws); }),
    al_if((i == int64_t{6}), [&]() { return v; }, [&]() { return al_at_c<6>(ws); }),
    al_if((i == int64_t{7}), [&]() { return v; }, [&]() { return al_at_c<7>(ws); }),
    al_if((i == int64_t{8}), [&]() { return v; }, [&]() { return al_at_c<8>(ws); }),
    al_if((i == int64_t{9}), [&]() { return v; }, [&]() { return al_at_c<9>(ws); }),
  };
}

/// Appends main-arm instruction `ins` of class `cls` to the walk state.
[[nodiscard]] AlVal xa_air_opt_lv_u_inst(auto ins, auto cls, auto ws, auto fx) {
  const auto ds = xa_air_inst_dsts(ins);
  if (al_eq(cls, al_sym("wr")) || al_eq(cls, al_sym("sb"))) {
    if (al_is_pair(ds) && al_is_null(al_tail(ds))) {
      return xa_air_opt_lv_u_ws(
        ws,
        int64_t{0},
        al_put(al_at_c<0>(ws), al_nth(int64_t{0}, al_head(ds)), al_list(al_sym("imm-i"), (al_eq(cls, al_sym("wr")) ? int64_t{1} : int64_t{0})))
      );
    } else {
      return nullptr;
    }
  } else {
    const auto r = xa_air_opt_loop_name_vals(ds, fx, al_at_c<0>(ws), al_at_c<6>(ws));
    const auto si = xa_air_opt_subst_inst(ins, al_at_c<0>(ws));
    const auto ni = xa_air_mk_inst(
      xa_air_opt_loop_ren_ds(xa_air_inst_dsts(si), al_head(r), nullptr),
      xa_air_inst_op(si),
      xa_air_inst_args(si),
      xa_air_inst_facts(si),
      xa_air_inst_src(si),
      xa_air_inst_attrs(si)
    );
    const auto pos = al_at_c<7>(ws);
    return std::vector<AlVal>{
      al_head(r),
      al_at_c<1>(ws),
      al_cons(al_cons(cls, ni), al_at_c<2>(ws)),
      al_if((al_eq(cls, al_sym("ld")) && al_is_pair(ds)), [&]() { return al_put(al_at_c<3>(ws), al_nth(int64_t{0}, al_head(ds)), al_cons(pos, ins)); }, [&]() { return al_at_c<3>(ws); }),
      al_if(al_eq(cls, al_sym("st")), [&]() { return al_cons(al_cons(pos, ins), al_at_c<4>(ws)); }, [&]() { return al_at_c<4>(ws); }),
      al_at_c<5>(ws),
      al_tail(r),
      al_fx_add(pos, int64_t{1}),
      al_at_c<8>(ws),
      al_at_c<9>(ws),
    };
  }
}

/// Appends the instructions.
[[nodiscard]] AlVal xa_air_opt_lv_u_insts(auto insts, int64_t i, int64_t n, auto ws, auto fx) {
  if (i >= n) {
    return ws;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto cls = xa_air_opt_lv_u_class(ins, al_at_c<1>(ws), fx);
    const auto w1 = al_if(al_is_null(cls), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_u_inst(ins, cls, ws, fx); });
    if (al_is_null(w1)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_u_insts(insts, al_fx_add(i, int64_t{1}), n, w1, fx);
    }
  }
}

/// Byte width of a supported SLP vector element type (`f64`/`i64` = 8, `f32`/`i32` = 4, `i8` = 1), else 0.
// local
[[nodiscard]] AlVal xa_air_opt_lv_eb(auto ety) {
  if (al_equal(ety, "f64") || al_equal(ety, "i64")) {
    return int64_t{8};
  } else if (al_equal(ety, "f32") || al_equal(ety, "i32")) {
    return int64_t{4};
  } else if (al_equal(ety, "i8")) {
    return int64_t{1};
  } else {
    return int64_t{0};
  }
}

/// 128-bit lane count of a supported SLP vector element type (`f64`/`i64` = 2, `f32`/`i32` = 4, `i8` = 16), else 0.
// local
[[nodiscard]] AlVal xa_air_opt_lv_vf(auto ety) {
  if (al_equal(ety, "f64") || al_equal(ety, "i64")) {
    return int64_t{2};
  } else if (al_equal(ety, "f32") || al_equal(ety, "i32")) {
    return int64_t{4};
  } else if (al_equal(ety, "i8")) {
    return int64_t{16};
  } else {
    return int64_t{0};
  }
}

/// Map of `pwfc-<name>` proven-writable flag header parameter names of header block `hblk`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_u_pwf_map(auto hps, auto attrs, auto m) {
  if (al_is_null(hps)) {
    return m;
  } else if (al_truthy(xa_air_opt_licm_tag_p(attrs, al_cat("pwfc-", al_nth(int64_t{0}, al_head(hps)))))) {
    return xa_air_opt_lv_u_pwf_map(
      al_tail(hps),
      attrs,
      al_put(m, al_nth(int64_t{0}, al_head(hps)), true)
    );
  } else {
    return xa_air_opt_lv_u_pwf_map(al_tail(hps), attrs, m);
  }
}

/// True when block `bid` is a pure check-only PWF slow-check chain (`sandbox != 2` / `rt_w1d_vec_writable`, cold fail)
/// joining directly into `fnm` within `steps` blocks (no loads or stores).
// local
[[nodiscard]] AlVal xa_air_opt_lv_u_pwf_ok_p(int64_t bid, auto fnm, auto pb, auto fx, int64_t steps) {
  if (steps <= int64_t{0}) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(al_at_c<0>(fx), bid);
    const auto insts = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    const auto args = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    if (!(al_is_null(xa_air_blk_params(blk)) &&
      (!(al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold")))) &&
      al_truthy(xa_air_opt_lv_u_pwf_insts_p(insts, int64_t{0}, al_len(insts), pb, fx)) &&
      (!al_is_null(term)) &&
      al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br") &&
      (xa_list_len(args) == int64_t{3}) &&
      al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, args))) &&
      al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{1}, args))) &&
      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, args))) &&
      al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{2}, args))))) {
      return nullptr;
    } else {
      const auto fi = al_get(al_at_c<1>(fx), al_nth(int64_t{1}, al_nth(int64_t{2}, args)));
      const auto ck = xa_air_opt_lv_u_chk(al_nth(int64_t{0}, args), pb, fx);
      const auto tnm = al_nth(int64_t{1}, al_nth(int64_t{1}, args));
      if (!(al_is_int(fi) &&
        al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(al_at_c<0>(fx), fi)), "cold")) &&
        al_is_pair(ck) &&
        (al_eq(al_head(ck), al_sym("s")) || al_eq(al_head(ck), al_sym("w"))))) {
        return nullptr;
      } else if (al_equal(tnm, fnm)) {
        return true;
      } else {
        const auto ti = al_get(al_at_c<1>(fx), tnm);
        return al_and(
          al_is_int(ti),
          [&]() -> AlVal {
            return xa_air_opt_lv_u_pwf_ok_p(ti, fnm, pb, fx, al_fx_sub(steps, int64_t{1}));
          }
        );
      }
    }
  }
}

/// True when every instruction.
// local
[[nodiscard]] AlVal xa_air_opt_lv_u_pwf_insts_p(auto insts, int64_t i, int64_t n, auto pb, auto fx) {
  if (i >= n) {
    return true;
  } else {
    const auto cls = xa_air_opt_lv_u_class(al_vec_ref(insts, i), pb, fx);
    if (al_eq(cls, al_sym("emit")) || al_eq(cls, al_sym("wr")) || al_eq(cls, al_sym("sb"))) {
      return xa_air_opt_lv_u_pwf_insts_p(insts, al_fx_add(i, int64_t{1}), n, pb, fx);
    } else {
      return nullptr;
    }
  }
}

/// Check record of hot-path branch condition `c`.
[[nodiscard]] AlVal xa_air_opt_lv_u_chk(auto c, auto pb, auto fx) {
  const auto cop = xa_air_opt_loop_def_op(c, fx);
  const auto ca = xa_air_opt_loop_def_args(c, fx);
  const auto c0 = al_if((xa_list_len(ca) == int64_t{2}), [&]() { return al_nth(int64_t{0}, ca); }, [&]() { return nullptr; });
  const auto w = al_if(al_truthy(xa_air_opt_licm_var_p(c0)), [&]() { return xa_air_opt_loop_def(al_nth(int64_t{1}, c0), fx); }, [&]() { return nullptr; });
  const auto wop = al_if(al_is_null(w), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_inst_op(w)); });
  const auto wa = al_if(al_is_null(w), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(w); });
  if (!(xa_list_len(ca) == int64_t{2})) {
    return nullptr;
  } else if (al_equal(cop, "l.ult")) {
    return al_list(al_sym("b"), al_nth(int64_t{0}, ca), al_nth(int64_t{1}, ca));
  } else if (al_equal(cop, "l.ge") &&
    al_equal(al_nth(int64_t{1}, ca), al_list(al_sym("imm-i"), int64_t{-2147483648}))) {
    return al_list(al_sym("r32-lo"), xa_air_opt_lv_u_res(al_nth(int64_t{0}, ca), pb, int64_t{0}));
  } else if (al_equal(cop, "l.le") &&
    al_equal(al_nth(int64_t{1}, ca), al_list(al_sym("imm-i"), int64_t{2147483647}))) {
    return al_list(al_sym("r32-hi"), xa_air_opt_lv_u_res(al_nth(int64_t{0}, ca), pb, int64_t{0}));
  } else if (al_equal(cop, "l.ule") &&
    al_equal(al_nth(int64_t{1}, ca), al_list(al_sym("imm-i"), int64_t{255}))) {
    return al_list(al_sym("r8"), xa_air_opt_lv_u_res(al_nth(int64_t{0}, ca), pb, int64_t{0}));
  } else if (!(al_equal(cop, "l.ne"))) {
    return nullptr;
  } else if (al_equal(al_nth(int64_t{1}, ca), al_list(al_sym("imm-i"), int64_t{0})) &&
    al_equal(wop, "call.rt") &&
    al_equal(xa_air_v_callee_name(wa), "rt_w1d_vec_writable") &&
    (xa_list_len(wa) == int64_t{2}) &&
    al_equal(xa_air_opt_loop_def_op(al_nth(int64_t{1}, wa), fx), "l.sub") &&
    al_equal(al_nth(int64_t{1}, xa_air_opt_loop_def_args(al_nth(int64_t{1}, wa), fx)), al_list(al_sym("imm-i"), int64_t{5})) &&
    al_equal(xa_air_opt_loop_def_op(
      al_nth(int64_t{0}, xa_air_opt_loop_def_args(al_nth(int64_t{1}, wa), fx)),
      fx
    ), "l.val.bits")) {
    return al_list(
      al_sym("w"),
      xa_air_opt_lv_u_res(
        al_head(xa_air_opt_loop_def_args(
          al_nth(int64_t{0}, xa_air_opt_loop_def_args(al_nth(int64_t{1}, wa), fx)),
          fx
        )),
        pb,
        int64_t{0}
      )
    );
  } else if (al_equal(al_nth(int64_t{1}, ca), al_list(al_sym("imm-i"), int64_t{2})) &&
    (!al_is_null(w)) &&
    al_truthy(xa_air_opt_licm_sandbox_tc_p(wop, wa))) {
    return al_list(al_sym("s"));
  } else {
    return nullptr;
  }
}

/// Hot-path successor of main-arm block `blk`.
[[nodiscard]] AlVal xa_air_opt_lv_u_next(auto blk, auto pb, auto pwfm, auto fx) {
  const auto term = xa_air_blk_term(blk);
  const auto op = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_term_op(term)); });
  const auto args = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  if (al_equal(op, "jump") &&
    (xa_list_len(args) == int64_t{1}) &&
    al_truthy(xa_air_opt_loop_ref_p(al_head(args)))) {
    return al_cons(al_head(args), nullptr);
  } else if (!(al_equal(op, "br") &&
    (xa_list_len(args) == int64_t{3}) &&
    al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, args))) &&
    al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{1}, args))) &&
    al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{2}, args))))) {
    return nullptr;
  } else {
    const auto fi = al_get(al_at_c<1>(fx), al_nth(int64_t{1}, al_nth(int64_t{2}, args)));
    const auto ck = xa_air_opt_lv_u_chk(al_nth(int64_t{0}, args), pb, fx);
    if (al_is_int(fi) &&
      (!al_is_null(ck)) &&
      al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(al_at_c<0>(fx), fi)), "cold"))) {
      return al_cons(al_nth(int64_t{1}, args), ck);
    } else if ((al_len(pwfm) > int64_t{0}) &&
      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, args))) &&
      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, args))) &&
      al_equal(xa_air_opt_loop_def_op(al_nth(int64_t{0}, args), fx), "l.eq") &&
      al_truthy([&]() -> AlVal {
        const auto ea = xa_air_opt_loop_def_args(al_nth(int64_t{0}, args), fx);
        return al_and(
          (xa_list_len(ea) == int64_t{2}),
          [&]() -> AlVal {
            return al_and(
              al_equal(al_nth(int64_t{1}, ea), al_list(al_sym("imm-i"), int64_t{0})),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto rv = xa_air_opt_lv_u_res(al_nth(int64_t{0}, ea), pb, int64_t{0});
                  return al_and(
                    xa_air_opt_licm_var_p(rv),
                    [&]() -> AlVal {
                      return al_has(pwfm, al_nth(int64_t{1}, rv));
                    }
                  );
                }();
              }
            );
          }
        );
      }())) {
      const auto ti = al_get(al_at_c<1>(fx), al_nth(int64_t{1}, al_nth(int64_t{1}, args)));
      if (al_is_int(ti) &&
        al_truthy(xa_air_opt_lv_u_pwf_ok_p(
          ti,
          al_nth(int64_t{1}, al_nth(int64_t{2}, args)),
          pb,
          fx,
          int64_t{2}
        ))) {
        return al_cons(al_nth(int64_t{1}, args), nullptr);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Binds hot-path block parameters `ps` to edge arguments `as`, resolved through the bindings, in both the binding map
/// and the rename environment: returns the state or nil on an arity mismatch.
[[nodiscard]] AlVal xa_air_opt_lv_u_bind(auto ps, auto as, auto ws) {
  if (al_is_null(ps) && al_is_null(as)) {
    return ws;
  } else if (al_is_null(ps) || al_is_null(as)) {
    return nullptr;
  } else {
    const auto ra = xa_air_opt_lv_u_res(al_head(as), al_at_c<1>(ws), int64_t{0});
    const auto pn = al_nth(int64_t{0}, al_head(ps));
    return xa_air_opt_lv_u_bind(
      al_tail(ps),
      al_tail(as),
      xa_air_opt_lv_u_ws(
        xa_air_opt_lv_u_ws(
          ws,
          int64_t{0},
          al_put(al_at_c<0>(ws), pn, xa_air_opt_subst_op(ra, al_at_c<0>(ws)))
        ),
        int64_t{1},
        al_put(al_at_c<1>(ws), pn, ra)
      )
    );
  }
}

/// Resolved (through the bindings) or renamed (through the environment) forms of the operands `as`.
[[nodiscard]] AlVal xa_air_opt_lv_u_args(auto as, auto ws, auto ren, auto acc) {
  if (al_is_null(as)) {
    return al_reverse(acc);
  } else {
    const auto ra = xa_air_opt_lv_u_res(al_head(as), al_at_c<1>(ws), int64_t{0});
    return xa_air_opt_lv_u_args(
      al_tail(as),
      ws,
      ren,
      al_cons(al_if(al_truthy(ren), [&]() { return xa_air_opt_subst_op(ra, al_at_c<0>(ws)); }, [&]() { return ra; }), acc)
    );
  }
}

/// Walks the hot path of the main arm from block `b` up to the main latch's jump to the header (at most 160 blocks and
/// 400 instructions): returns the final state carrying the resolved and renamed latch arguments, or nil.
[[nodiscard]] AlVal xa_air_opt_lv_u_walk(int64_t b, auto ws, auto lp, auto pwfm, auto fx, int64_t steps) {
  if ((steps > int64_t{160}) ||
    (al_at_c<7>(ws) > int64_t{400}) ||
    (!(al_has(al_at_c<1>(lp), b))) ||
    (b == al_at_c<0>(lp)) ||
    al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(al_at_c<0>(fx), b)), "cold"))) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(al_at_c<0>(fx), b);
    const auto w1 = xa_air_opt_lv_u_insts(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      ws,
      fx
    );
    const auto nx = al_if(al_is_null(w1), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_u_next(blk, al_at_c<1>(w1), pwfm, fx); });
    const auto ref = al_if(al_is_null(nx), [&]() { return nullptr; }, [&]() { return al_head(nx); });
    const auto tid = al_if(al_is_null(ref), [&]() { return nullptr; }, [&]() { return al_get(al_at_c<1>(fx), al_nth(int64_t{1}, ref)); });
    if (al_is_null(ref)) {
      return nullptr;
    } else if (al_equal(al_nth(int64_t{1}, ref), al_at_c<5>(lp))) {
      if ((b == al_at_c<3>(lp)) && al_is_null(al_tail(nx))) {
        return xa_air_opt_lv_u_ws(
          xa_air_opt_lv_u_ws(
            w1,
            int64_t{8},
            xa_air_opt_lv_u_args(al_nth(int64_t{2}, ref), w1, nullptr, nullptr)
          ),
          int64_t{9},
          xa_air_opt_lv_u_args(al_nth(int64_t{2}, ref), w1, true, nullptr)
        );
      } else {
        return nullptr;
      }
    } else if (!al_is_int(tid)) {
      return nullptr;
    } else {
      const auto w2 = xa_air_opt_lv_u_bind(
        xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), tid)),
        al_nth(int64_t{2}, ref),
        al_if(al_is_null(al_tail(nx)), [&]() { return w1; }, [&]() { return xa_air_opt_lv_u_ws(w1, int64_t{5}, al_cons(al_tail(nx), al_at_c<5>(w1))); })
      );
      if (al_is_null(w2)) {
        return nullptr;
      } else {
        return xa_air_opt_lv_u_walk(tid, w2, lp, pwfm, fx, al_fx_add(steps, int64_t{1}));
      }
    }
  }
}

/// Runs the hot-path walk of the main arm (the header's instructions, then T onwards) with initial rename environment
/// `env0` and name map `taken`: returns the final walk state or nil.
[[nodiscard]] AlVal xa_air_opt_lv_u_run(auto lp, auto iv, auto fx, auto env0, auto taken) {
  const auto hblk = al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp));
  const auto pwfm = xa_air_opt_lv_u_pwf_map(xa_air_blk_params(hblk), xa_air_blk_attrs(hblk), AlMap{});
  const auto w0 = std::vector<AlVal>{
    env0,
    AlMap{},
    nullptr,
    AlMap{},
    nullptr,
    nullptr,
    taken,
    int64_t{0},
    nullptr,
    nullptr,
  };
  const auto w1 = xa_air_opt_lv_u_insts(
    xa_air_blk_insts(hblk),
    int64_t{0},
    al_len(xa_air_blk_insts(hblk)),
    w0,
    fx
  );
  const auto tref = al_at_c<6>(iv);
  const auto ti = al_get(al_at_c<1>(fx), al_nth(int64_t{1}, tref));
  const auto w2 = [&]() -> AlVal {
    if (al_is_null(w1) || (!al_is_int(ti))) {
      return nullptr;
    } else {
      return xa_air_opt_lv_u_bind(
        xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), ti)),
        al_nth(int64_t{2}, tref),
        w1
      );
    }
  }();
  if (al_is_null(w2)) {
    return nullptr;
  } else {
    return xa_air_opt_lv_u_walk(ti, w2, lp, pwfm, fx, int64_t{0});
  }
}

/// Count of `pwfc-` header parameters whose resolved latch argument is `(imm-i 1)` (excluding IV `pidx`).
// local
[[nodiscard]] AlVal xa_air_opt_lv_u_pwf_cnt(auto hps, auto la, int64_t k, int64_t pidx, auto pwfm, int64_t n) {
  if (al_is_null(hps) || al_is_null(la)) {
    return n;
  } else if ((!(k == pidx)) &&
    al_has(pwfm, al_nth(int64_t{0}, al_head(hps))) &&
    al_equal(al_head(la), al_list(al_sym("imm-i"), int64_t{1}))) {
    return xa_air_opt_lv_u_pwf_cnt(
      al_tail(hps),
      al_tail(la),
      al_fx_add(k, int64_t{1}),
      pidx,
      pwfm,
      al_fx_add(n, int64_t{1})
    );
  } else {
    return xa_air_opt_lv_u_pwf_cnt(
      al_tail(hps),
      al_tail(la),
      al_fx_add(k, int64_t{1}),
      pidx,
      pwfm,
      n
    );
  }
}

/// Header-parameter map of the names the resolved main latch arguments `la` pass back unchanged (the IV excluded).
[[nodiscard]] AlVal xa_air_opt_lv_u_hinv(auto hps, auto la, int64_t k, int64_t pidx, auto m) {
  if (al_is_null(hps) || al_is_null(la)) {
    return m;
  } else if ((!(k == pidx)) &&
    al_equal(al_head(la), al_list(al_sym("var"), al_nth(int64_t{0}, al_head(hps))))) {
    return xa_air_opt_lv_u_hinv(
      al_tail(hps),
      al_tail(la),
      al_fx_add(k, int64_t{1}),
      pidx,
      al_put(m, al_nth(int64_t{0}, al_head(hps)), true)
    );
  } else {
    return xa_air_opt_lv_u_hinv(al_tail(hps), al_tail(la), al_fx_add(k, int64_t{1}), pidx, m);
  }
}

/// Materializes main-arm operand `a` in the dispatch (context #(lp fx am pb ivname tagged hinv)) with the raw IV.
[[nodiscard]] AlVal xa_air_opt_lv_ev(auto a, auto cx, auto xv, auto ms, auto flags, int64_t d) {
  const auto r = xa_air_opt_lv_u_res(a, al_at_c<3>(cx), int64_t{0});
  const auto dkey = al_if((al_truthy(xa_air_opt_licm_var_p(r)) && (!al_is_null(xv))), [&]() { return al_cat(al_nth(int64_t{1}, r), al_cat("@", al_str(xv))); }, [&]() { return ""; });
  if (!al_truthy(xa_air_opt_licm_var_p(r))) {
    return al_list(r, ms, flags, nullptr);
  } else if (d > int64_t{20}) {
    return nullptr;
  } else if (al_has(al_at_c<2>(ms), al_nth(int64_t{1}, r))) {
    return al_list(al_get(al_at_c<2>(ms), al_nth(int64_t{1}, r)), ms, flags, nullptr);
  } else if (al_has(al_at_c<2>(ms), dkey)) {
    return al_list(al_get(al_at_c<2>(ms), dkey), ms, flags, true);
  } else {
    return xa_air_opt_lv_ev_var(al_nth(int64_t{1}, r), cx, xv, ms, flags, d);
  }
}

/// Variable case of xa-air-opt-lv-ev: outside values stay, hot-invariant header parameters read the dispatch copies,
/// an untagged IV reads `xv`, and main-arm instructions go to xa-air-opt-lv-ev-ins.
[[nodiscard]] AlVal xa_air_opt_lv_ev_var(auto vn, auto cx, auto xv, auto ms, auto flags, int64_t d) {
  const auto lp = al_at_c<0>(cx);
  const auto fx = al_at_c<1>(cx);
  const auto site = xa_air_opt_licm_site(vn, al_at_c<2>(fx), al_at_c<0>(fx));
  if (al_is_null(site)) {
    return nullptr;
  } else if (!(al_has(al_at_c<1>(lp), al_nth(int64_t{0}, site)))) {
    return al_list(al_list(al_sym("var"), vn), ms, flags, nullptr);
  } else if (!(al_is_null(al_nth(int64_t{1}, site)))) {
    return xa_air_opt_lv_ev_ins(al_nth(int64_t{1}, site), cx, xv, ms, flags, d);
  } else if (!(al_nth(int64_t{0}, site) == al_at_c<0>(lp))) {
    return nullptr;
  } else if (al_equal(vn, al_at_c<4>(cx))) {
    if (al_truthy(al_at_c<5>(cx)) || al_is_null(xv)) {
      return nullptr;
    } else {
      return al_list(xv, ms, flags, true);
    }
  } else if (al_has(al_at_c<6>(cx), vn)) {
    return al_list(al_get(al_at_c<2>(cx), vn), ms, flags, nullptr);
  } else {
    return nullptr;
  }
}

/// Instruction case of xa-air-opt-lv-ev (one non-pointer, non-`b1` result).
[[nodiscard]] AlVal xa_air_opt_lv_ev_ins(auto ins, auto cx, auto xv, auto ms, auto flags, int64_t d) {
  const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  const auto ds = xa_air_inst_dsts(ins);
  const auto dty = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return al_nth(int64_t{1}, al_head(ds)); }, [&]() { return nullptr; });
  if (!(al_is_str(dty) && (!(al_equal(dty, "ptr"))) && (!(al_equal(dty, "b1"))))) {
    return nullptr;
  } else if (al_equal(op, "l.val.bits") &&
    al_truthy(al_at_c<5>(cx)) &&
    al_equal(xa_air_opt_lv_u_res(al_head(args), al_at_c<3>(cx), int64_t{0}), al_list(al_sym("var"), al_at_c<4>(cx)))) {
    if (al_is_null(xv)) {
      return nullptr;
    } else {
      return al_list(xv, ms, flags, true);
    }
  } else if ((al_eq(xa_air_opt_licm_op_class(op), al_sym("pure")) && (!(al_equal(op, "l.sym.addr")))) ||
    (al_equal(op, "l.load") &&
      al_truthy(xa_air_opt_lv_u_lenld_p(args, al_at_c<3>(cx), al_at_c<1>(cx))))) {
    const auto r = xa_air_opt_lv_ev_args(
      args,
      cx,
      xv,
      ms,
      flags,
      d,
      nullptr,
      int64_t{0},
      int64_t{0},
      int64_t{-1}
    );
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_ev_op(
        op,
        al_nth(int64_t{0}, al_head(ds)),
        dty,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r),
        al_nth(int64_t{4}, r),
        al_if(al_is_null(xv), [&]() { return ""; }, [&]() { return al_cat(al_nth(int64_t{0}, al_head(ds)), al_cat("@", al_str(xv))); }),
        al_at_c<1>(cx)
      );
    }
  } else {
    return nullptr;
  }
}

/// Materializes an operand list for xa-air-opt-lv-ev: (list ops ms flags ndep dpos), with ndep the number of
/// IV-dependent operands and dpos the index of the last one, or nil.
[[nodiscard]] AlVal xa_air_opt_lv_ev_args(auto args, auto cx, auto xv, auto ms, auto flags, int64_t d, auto acc, int64_t k, int64_t ndep, int64_t dpos) {
  if (al_is_null(args)) {
    return al_list(al_reverse(acc), ms, flags, ndep, dpos);
  } else {
    const auto r = xa_air_opt_lv_ev(al_head(args), cx, xv, ms, flags, al_fx_add(d, int64_t{1}));
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_ev_args(
        al_tail(args),
        cx,
        xv,
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        d,
        al_cons(al_nth(int64_t{0}, r), acc),
        al_fx_add(k, int64_t{1}),
        al_if(al_truthy(al_nth(int64_t{3}, r)), [&]() { return al_fx_add(ndep, int64_t{1}); }, [&]() { return ndep; }),
        (al_truthy(al_nth(int64_t{3}, r)) ? k : dpos)
      );
    }
  }
}

/// Small constant factor (|c| in 1..64) of a `l.mul` with its other operand at `dpos`, or 2^s of `l.shl` by 0 <= s <= 6.
[[nodiscard]] AlVal xa_air_opt_lv_ev_factor(auto op, auto ops, int64_t dpos) {
  const auto c = xa_air_opt_loop_imm(al_nth(((dpos == int64_t{0}) ? int64_t{1} : int64_t{0}), ops));
  if (!al_is_int(c)) {
    return nullptr;
  } else if (al_equal(op, "l.shl")) {
    if ((dpos == int64_t{0}) && (c >= int64_t{0}) && (c <= int64_t{6})) {
      return al_shl(int64_t{1}, c);
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "l.mul")) {
    if ((c >= int64_t{-64}) && (c <= int64_t{64}) && (!(c == int64_t{0}))) {
      return c;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Emits one evaluated instruction for xa-air-opt-lv-ev.
[[nodiscard]] AlVal xa_air_opt_lv_ev_op(auto op, auto dn, auto dty, auto ops, auto ms, auto flags, int64_t ndep, int64_t dpos, auto dkey, auto fx) {
  const auto fac = al_if((ndep == int64_t{1}), [&]() { return xa_air_opt_lv_ev_factor(op, ops, dpos); }, [&]() { return nullptr; });
  const auto e = [&]() -> AlVal {
    if (ndep == int64_t{0}) {
      const auto e0 = xa_air_opt_loop_emit(ms, dn, dty, op, ops, fx);
      return al_list(al_head(e0), nullptr, al_tail(e0));
    } else if (!((ndep == int64_t{1}) && al_equal(dty, "i64"))) {
      return nullptr;
    } else if (al_equal(op, "l.add") || al_equal(op, "l.sub")) {
      return xa_air_opt_loop_emit2(ms, dn, "i64", "lv_of", "b1", al_cat(op, ".ovf"), ops, fx);
    } else if (al_equal(op, "l.sar") &&
      (dpos == int64_t{0}) &&
      al_is_int(xa_air_opt_loop_imm(al_nth(int64_t{1}, ops)))) {
      const auto e0 = xa_air_opt_loop_emit(ms, dn, "i64", op, ops, fx);
      return al_list(al_head(e0), nullptr, al_tail(e0));
    } else if (al_is_int(fac)) {
      return xa_air_opt_loop_emit2(
        ms,
        dn,
        "i64",
        "lv_of",
        "b1",
        "l.mul.ovf",
        al_list(al_nth(dpos, ops), al_list(al_sym("imm-i"), fac)),
        fx
      );
    } else {
      return nullptr;
    }
  }();
  const auto m2 = al_if(al_is_null(e), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, e); });
  if (al_is_null(e)) {
    return nullptr;
  } else {
    return al_list(
      al_nth(int64_t{0}, e),
      std::vector<AlVal>{
        al_at_c<0>(m2),
        al_at_c<1>(m2),
        al_put(al_at_c<2>(m2), al_if((ndep == int64_t{0}), [&]() { return dn; }, [&]() { return dkey; }), al_nth(int64_t{0}, e)),
      },
      al_if(al_is_null(al_nth(int64_t{1}, e)), [&]() { return flags; }, [&]() { return al_cons(al_nth(int64_t{1}, e), flags); }),
      (ndep > int64_t{0})
    );
  }
}

/// One condition `no flag of fs is set` (their zero-extensions or-ed together and compared with 0) added to `conds`:
/// returns (conds . ms).
[[nodiscard]] AlVal xa_air_opt_lv_u_noflags(auto fs, auto ms, auto fx, auto conds) {
  if (al_is_null(fs)) {
    return al_cons(conds, ms);
  } else {
    const auto o = xa_air_opt_loop_fold("l.or", fs, ms, fx);
    const auto e = xa_air_opt_loop_emit(
      al_tail(o),
      "lv_nf",
      "b1",
      "l.eq",
      al_list(al_head(o), al_list(al_sym("imm-i"), int64_t{0})),
      fx
    );
    return al_cons(al_cons(al_head(e), conds), al_tail(e));
  }
}

/// Structural key of main-arm operand `a`: immediates as is, outside values and parameters by name, pure ops and
/// length words of the main arm as (op keys...), anything else by name.
[[nodiscard]] AlVal xa_air_opt_lv_sk(auto a, auto cx, int64_t d) {
  const auto r = xa_air_opt_lv_u_res(a, al_at_c<3>(cx), int64_t{0});
  const auto fx = al_at_c<1>(cx);
  const auto site = al_if(al_truthy(xa_air_opt_licm_var_p(r)), [&]() { return xa_air_opt_licm_site(al_nth(int64_t{1}, r), al_at_c<2>(fx), al_at_c<0>(fx)); }, [&]() { return nullptr; });
  const auto ins = al_if((al_is_null(site) || (!(al_has(al_at_c<1>(al_at_c<0>(cx)), al_nth(int64_t{0}, site))))), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, site); });
  const auto op = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_inst_op(ins)); });
  if (!al_truthy(xa_air_opt_licm_var_p(r))) {
    return r;
  } else if (al_is_null(ins) ||
    (d > int64_t{8}) ||
    (!((al_eq(xa_air_opt_licm_op_class(op), al_sym("pure")) && (!(al_equal(op, "l.sym.addr")))) ||
      (al_equal(op, "l.load") &&
        al_truthy(xa_air_opt_lv_u_lenld_p(xa_air_inst_args(ins), al_at_c<3>(cx), fx)))))) {
    return al_list(al_sym("n"), al_nth(int64_t{1}, r));
  } else {
    return al_cons(op, xa_air_opt_lv_sks(xa_air_inst_args(ins), cx, al_fx_add(d, int64_t{1}), nullptr));
  }
}

/// Structural keys of an operand list (xa-air-opt-lv-sk).
[[nodiscard]] AlVal xa_air_opt_lv_sks(auto as, auto cx, int64_t d, auto acc) {
  if (al_is_null(as)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_lv_sks(
      al_tail(as),
      cx,
      d,
      al_cons(xa_air_opt_lv_sk(al_head(as), cx, d), acc)
    );
  }
}

/// Constant `c` when |c| < 2^20, else nil.
[[nodiscard]] AlVal xa_air_opt_lv_small(auto c) {
  if (al_is_int(c) && (c < int64_t{1048576}) && (c > int64_t{-1048576})) {
    return c;
  } else {
    return nullptr;
  }
}

/// Group record (key base s c n) of bounds check ('b I N).
[[nodiscard]] AlVal xa_air_opt_lv_u_bkey(auto ck, auto cx) {
  const auto r = xa_air_opt_lv_u_res(al_nth(int64_t{1}, ck), al_at_c<3>(cx), int64_t{0});
  const auto fx = al_at_c<1>(cx);
  const auto s = (al_equal(xa_air_opt_loop_def_op(r, fx), "l.sar") &&
    al_equal(al_nth(int64_t{1}, xa_air_opt_loop_def_args(r, fx)), al_list(al_sym("imm-i"), int64_t{3})));
  const auto in = xa_air_opt_lv_u_res(
    al_if(al_truthy(s), [&]() { return al_head(xa_air_opt_loop_def_args(r, fx)); }, [&]() { return r; }),
    al_at_c<3>(cx),
    int64_t{0}
  );
  const auto op = xa_air_opt_loop_def_op(in, fx);
  const auto ia = xa_air_opt_loop_def_args(in, fx);
  const auto c1 = al_if((xa_list_len(ia) == int64_t{2}), [&]() { return xa_air_opt_lv_small(xa_air_opt_loop_imm(al_nth(int64_t{1}, ia))); }, [&]() { return nullptr; });
  const auto c0 = al_if((al_equal(op, "l.add") && (xa_list_len(ia) == int64_t{2})), [&]() { return xa_air_opt_lv_small(xa_air_opt_loop_imm(al_nth(int64_t{0}, ia))); }, [&]() { return nullptr; });
  const auto bc = [&]() -> AlVal {
    if (al_equal(op, "l.add") && al_is_int(c1)) {
      return al_cons(al_nth(int64_t{0}, ia), c1);
    } else if (al_equal(op, "l.sub") && al_is_int(c1)) {
      return al_cons(al_nth(int64_t{0}, ia), al_fx_sub(int64_t{0}, c1));
    } else if (al_is_int(c0)) {
      return al_cons(al_nth(int64_t{1}, ia), c0);
    } else {
      return al_cons(in, int64_t{0});
    }
  }();
  return al_list(
    al_str(al_list(
      xa_air_opt_lv_sk(al_head(bc), cx, int64_t{0}),
      s,
      xa_air_opt_lv_sk(al_nth(int64_t{2}, ck), cx, int64_t{0})
    )),
    al_head(bc),
    s,
    al_tail(bc),
    al_nth(int64_t{2}, ck)
  );
}

/// Groups the bounds checks of `chks` by key: returns (groups . keys) with groups mapping a key to (base s n cmin
/// cmax) and keys in first-seen order.
[[nodiscard]] AlVal xa_air_opt_lv_u_bgroups(auto chks, auto cx, auto gm, auto keys) {
  if (al_is_null(chks)) {
    return al_cons(gm, keys);
  } else if (!(al_eq(al_head(al_head(chks)), al_sym("b")))) {
    return xa_air_opt_lv_u_bgroups(al_tail(chks), cx, gm, keys);
  } else {
    const auto b = xa_air_opt_lv_u_bkey(al_head(chks), cx);
    const auto k = al_nth(int64_t{0}, b);
    const auto c = al_nth(int64_t{3}, b);
    const auto old = al_get(gm, k);
    if (al_is_null(old)) {
      return xa_air_opt_lv_u_bgroups(
        al_tail(chks),
        cx,
        al_put(gm, k, al_list(al_nth(int64_t{1}, b), al_nth(int64_t{2}, b), al_nth(int64_t{4}, b), c, c)),
        al_cons(k, keys)
      );
    } else {
      return xa_air_opt_lv_u_bgroups(
        al_tail(chks),
        cx,
        al_put(gm, k, al_list(
          al_nth(int64_t{0}, old),
          al_nth(int64_t{1}, old),
          al_nth(int64_t{2}, old),
          al_if((c < al_nth(int64_t{3}, old)), [&]() { return c; }, [&]() { return al_nth(int64_t{3}, old); }),
          al_if((c > al_nth(int64_t{4}, old)), [&]() { return c; }, [&]() { return al_nth(int64_t{4}, old); })
        )),
        keys
      );
    }
  }
}

/// Index `base + c` (a plain wrapping add, as in the trace), untagged when `s`, at IV bits `xv`: returns (list opnd ms
/// flags dep) or nil. The base itself is evaluated with flag-checked arithmetic.
[[nodiscard]] AlVal xa_air_opt_lv_u_bidx(auto base, auto s, int64_t c, auto cx, auto xv, auto ms, auto flags) {
  const auto fx = al_at_c<1>(cx);
  const auto rb = xa_air_opt_lv_ev(base, cx, xv, ms, flags, int64_t{0});
  const auto ra = [&]() -> AlVal {
    if (al_is_null(rb) || (c == int64_t{0})) {
      return rb;
    } else {
      const auto e = xa_air_opt_loop_emit(
        al_nth(int64_t{1}, rb),
        "lv_bc",
        "i64",
        "l.add",
        al_list(al_nth(int64_t{0}, rb), al_list(al_sym("imm-i"), c)),
        fx
      );
      return al_list(al_head(e), al_tail(e), al_nth(int64_t{2}, rb), al_nth(int64_t{3}, rb));
    }
  }();
  if (al_is_null(ra) || (!al_truthy(s))) {
    return ra;
  } else {
    const auto e = xa_air_opt_loop_emit(
      al_nth(int64_t{1}, ra),
      "lv_bs",
      "i64",
      "l.sar",
      al_list(al_nth(int64_t{0}, ra), al_list(al_sym("imm-i"), int64_t{3})),
      fx
    );
    return al_list(al_head(e), al_tail(e), al_nth(int64_t{2}, ra), al_nth(int64_t{3}, ra));
  }
}

/// Dispatch conditions of the bounds-check groups `keys` of `gm`, each with N invariant and below 2^58.
[[nodiscard]] AlVal xa_air_opt_lv_u_bconds(auto keys, auto gm, auto cx, auto x0, auto xl, auto ms, auto conds, auto flags) {
  if (al_is_null(keys)) {
    return al_list(conds, ms, flags);
  } else {
    const auto g = al_get(gm, al_head(keys));
    const auto fx = al_at_c<1>(cx);
    const auto rn = xa_air_opt_lv_ev(al_nth(int64_t{2}, g), cx, nullptr, ms, flags, int64_t{0});
    const auto cb = [&]() -> AlVal {
      if (al_is_null(rn) || al_truthy(al_nth(int64_t{3}, rn))) {
        return nullptr;
      } else {
        return xa_air_opt_loop_emit(
          al_nth(int64_t{1}, rn),
          "lv_nb",
          "b1",
          "l.ult",
          al_list(al_nth(int64_t{0}, rn), al_list(al_sym("imm-i"), int64_t{288230376151711744LL})),
          fx
        );
      }
    }();
    const auto bn = xa_air_opt_lv_cn(al_nth(int64_t{0}, g), cx, int64_t{0});
    const auto dv = al_if(al_is_pair(bn), [&]() { return xa_air_opt_lv_dv(al_head(bn), cx, int64_t{8}, int64_t{0}); }, [&]() { return nullptr; });
    const auto l0 = [&]() -> AlVal {
      if (al_is_null(cb)) {
        return nullptr;
      } else {
        return xa_air_opt_lv_u_bidx(
          al_nth(int64_t{0}, g),
          al_nth(int64_t{1}, g),
          al_nth(int64_t{3}, g),
          cx,
          x0,
          al_tail(cb),
          al_nth(int64_t{2}, rn)
        );
      }
    }();
    const auto h0 = [&]() -> AlVal {
      if (al_is_null(l0)) {
        return nullptr;
      } else {
        return xa_air_opt_lv_u_bidx(
          al_nth(int64_t{0}, g),
          al_nth(int64_t{1}, g),
          al_nth(int64_t{4}, g),
          cx,
          x0,
          al_nth(int64_t{1}, l0),
          al_nth(int64_t{2}, l0)
        );
      }
    }();
    const auto dep = al_and(
      (!al_is_null(h0)),
      [&]() -> AlVal {
        return al_or(al_nth(int64_t{3}, l0), [&]() -> AlVal { return al_nth(int64_t{3}, h0); });
      }
    );
    const auto l1 = [&]() -> AlVal {
      if (al_truthy(dep)) {
        return xa_air_opt_lv_u_bidx(
          al_nth(int64_t{0}, g),
          al_nth(int64_t{1}, g),
          al_nth(int64_t{3}, g),
          cx,
          xl,
          al_nth(int64_t{1}, h0),
          al_nth(int64_t{2}, h0)
        );
      } else {
        return h0;
      }
    }();
    const auto h1 = [&]() -> AlVal {
      if (al_truthy(dep) && (!al_is_null(l1))) {
        return xa_air_opt_lv_u_bidx(
          al_nth(int64_t{0}, g),
          al_nth(int64_t{1}, g),
          al_nth(int64_t{4}, g),
          cx,
          xl,
          al_nth(int64_t{1}, l1),
          al_nth(int64_t{2}, l1)
        );
      } else {
        return l1;
      }
    }();
    const auto is = [&]() -> AlVal {
      if (al_is_null(h1)) {
        return nullptr;
      } else if (!al_truthy(dep)) {
        return al_list(al_nth(int64_t{0}, l0), al_nth(int64_t{0}, h0));
      } else if (al_is_int(dv) && (dv > int64_t{0})) {
        return al_list(al_nth(int64_t{0}, l0), al_nth(int64_t{0}, h1));
      } else if (al_is_int(dv) && (dv < int64_t{0})) {
        return al_list(al_nth(int64_t{0}, l1), al_nth(int64_t{0}, h0));
      } else {
        return al_list(
          al_nth(int64_t{0}, l0),
          al_nth(int64_t{0}, h0),
          al_nth(int64_t{0}, l1),
          al_nth(int64_t{0}, h1)
        );
      }
    }();
    if (al_is_null(is)) {
      return nullptr;
    } else {
      const auto cs = xa_air_opt_lv_u_ults(
        is,
        al_nth(int64_t{0}, rn),
        al_nth(int64_t{1}, h1),
        fx,
        al_cons(al_head(cb), conds)
      );
      return xa_air_opt_lv_u_bconds(
        al_tail(keys),
        gm,
        cx,
        x0,
        xl,
        al_tail(cs),
        al_head(cs),
        al_nth(int64_t{2}, h1)
      );
    }
  }
}

/// Conditions `(l.ult i n)` for every index operand of `is` (duplicates skipped): returns (conds . ms).
[[nodiscard]] AlVal xa_air_opt_lv_u_ults(auto is, auto n, auto ms, auto fx, auto conds) {
  if (al_is_null(is)) {
    return al_cons(conds, ms);
  } else if (al_truthy(xa_air_opt_lv_mem_op_p(al_head(is), al_tail(is)))) {
    return xa_air_opt_lv_u_ults(al_tail(is), n, ms, fx, conds);
  } else {
    const auto e = xa_air_opt_loop_emit(ms, "lv_bk", "b1", "l.ult", al_list(al_head(is), n), fx);
    return xa_air_opt_lv_u_ults(al_tail(is), n, al_tail(e), fx, al_cons(al_head(e), conds));
  }
}

/// One `rt_w1d_vec_writable` probe per stored vector of the 'w checks in `chks` (keyed in `seen`), emitted before any
/// raw pointer bits are taken; then one sandbox test when an 's check exists. Returns (conds . ms) or nil.
[[nodiscard]] AlVal xa_air_opt_lv_u_wchks(auto chks, auto cx, auto ms, auto conds, auto seen) {
  if (al_is_null(chks)) {
    if (al_has(seen, "s")) {
      const auto fx = al_at_c<1>(cx);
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
        "lv_ns",
        "b1",
        "l.ne",
        al_list(al_head(sb), al_list(al_sym("imm-i"), int64_t{2})),
        fx
      );
      return al_cons(al_cons(al_head(cs), conds), al_tail(cs));
    } else {
      return al_cons(conds, ms);
    }
  } else {
    const auto ck = al_head(chks);
    const auto fx = al_at_c<1>(cx);
    const auto key = al_cat("w:", al_str(al_nth(int64_t{1}, ck)));
    if (al_eq(al_head(ck), al_sym("s"))) {
      return xa_air_opt_lv_u_wchks(al_tail(chks), cx, ms, conds, al_put(seen, "s", true));
    } else if ((!(al_eq(al_head(ck), al_sym("w")))) || al_has(seen, key)) {
      return xa_air_opt_lv_u_wchks(al_tail(chks), cx, ms, conds, seen);
    } else {
      const auto rd = xa_air_opt_lv_ev(al_nth(int64_t{1}, ck), cx, nullptr, ms, nullptr, int64_t{0});
      const auto bits = [&]() -> AlVal {
        if (al_is_null(rd) || al_truthy(al_nth(int64_t{3}, rd))) {
          return nullptr;
        } else {
          return xa_air_opt_loop_emit(
            al_nth(int64_t{1}, rd),
            "lv_d0",
            "i64",
            "l.val.bits",
            al_list(al_nth(int64_t{0}, rd)),
            fx
          );
        }
      }();
      const auto dp = [&]() -> AlVal {
        if (al_is_null(bits)) {
          return nullptr;
        } else {
          return xa_air_opt_loop_emit(
            al_tail(bits),
            "lv_dp",
            "i64",
            "l.sub",
            al_list(al_head(bits), al_list(al_sym("imm-i"), int64_t{5})),
            fx
          );
        }
      }();
      const auto wr = [&]() -> AlVal {
        if (al_is_null(dp)) {
          return nullptr;
        } else {
          return xa_air_opt_loop_emit(
            al_tail(dp),
            "lv_wr",
            "i64",
            "call.rt",
            al_list(al_list(al_sym("imm-sym"), "rt_w1d_vec_writable"), al_head(dp)),
            fx
          );
        }
      }();
      const auto cw = [&]() -> AlVal {
        if (al_is_null(wr)) {
          return nullptr;
        } else {
          return xa_air_opt_loop_emit(
            al_tail(wr),
            "lv_cw",
            "b1",
            "l.ne",
            al_list(al_head(wr), al_list(al_sym("imm-i"), int64_t{0})),
            fx
          );
        }
      }();
      if (al_is_null(cw)) {
        return nullptr;
      } else {
        return xa_air_opt_lv_u_wchks(
          al_tail(chks),
          cx,
          al_tail(cw),
          al_cons(al_head(cw), conds),
          al_put(seen, key, true)
        );
      }
    }
  }
}

/// Tail-recursive worklist proof that every `(opnd tag-p depth)` item in `wl` stays inside signed `i32`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_in_range_p(auto wl, auto is_u8, auto cx, auto lds, auto acc) {
  if (al_is_null(wl)) {
    return al_cons(true, acc);
  } else {
    const auto it = al_head(wl);
    const auto r = xa_air_opt_lv_u_res(al_nth(int64_t{0}, it), al_at_c<3>(cx), int64_t{0});
    const auto tag_p = al_nth(int64_t{1}, it);
    const auto d = al_nth(int64_t{2}, it);
    const auto fx = al_at_c<1>(cx);
    const auto ev = al_if((d < int64_t{10}), [&]() { return xa_air_opt_lv_ev(r, cx, nullptr, xa_air_opt_loop_ms(AlMap{}), nullptr, int64_t{0}); }, [&]() { return nullptr; });
    if (d > int64_t{10}) {
      return nullptr;
    } else if (al_is_pair(ev) && al_is_null(al_nth(int64_t{3}, ev))) {
      return xa_air_opt_lv_in_range_p(al_tail(wl), is_u8, cx, lds, al_cons(al_cons(r, tag_p), acc));
    } else if (!al_truthy(xa_air_opt_licm_var_p(r))) {
      return nullptr;
    } else {
      const auto op = xa_air_opt_loop_def_op(r, fx);
      const auto args = xa_air_opt_loop_def_args(r, fx);
      const auto msk = (al_truthy(tag_p) ? int64_t{2040} : int64_t{255});
      if ((!al_truthy(tag_p)) &&
        al_equal(op, "l.sar") &&
        (xa_list_len(args) == int64_t{2}) &&
        al_equal(al_nth(int64_t{1}, args), al_list(al_sym("imm-i"), int64_t{3}))) {
        return xa_air_opt_lv_in_range_p(
          al_cons(al_list(al_nth(int64_t{0}, args), true, al_fx_add(d, int64_t{1})), al_tail(wl)),
          is_u8,
          cx,
          lds,
          acc
        );
      } else if (al_truthy(tag_p) &&
        al_equal(op, "l.shl") &&
        (xa_list_len(args) == int64_t{2}) &&
        al_equal(al_nth(int64_t{1}, args), al_list(al_sym("imm-i"), int64_t{3}))) {
        return xa_air_opt_lv_in_range_p(
          al_cons(al_list(al_nth(int64_t{0}, args), nullptr, al_fx_add(d, int64_t{1})), al_tail(wl)),
          is_u8,
          cx,
          lds,
          acc
        );
      } else if (al_truthy(is_u8) &&
        al_equal(op, "l.and") &&
        (xa_list_len(args) == int64_t{2}) &&
        (al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, args)), msk) ||
          al_equal(xa_air_opt_loop_imm(al_nth(int64_t{0}, args)), msk))) {
        return xa_air_opt_lv_in_range_p(al_tail(wl), is_u8, cx, lds, acc);
      } else if ((!al_truthy(tag_p)) &&
        al_equal(op, (al_truthy(is_u8) ? "l.zext" : "l.sext")) &&
        (xa_list_len(args) == int64_t{2}) &&
        al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{1}, args))) &&
        al_has(lds, al_nth(int64_t{1}, al_nth(int64_t{1}, args))) &&
        al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, xa_air_inst_args(al_tail(al_get(lds, al_nth(int64_t{1}, al_nth(int64_t{1}, args)))))))), (al_truthy(is_u8) ? "i8" : "i32"))) {
        return xa_air_opt_lv_in_range_p(al_tail(wl), is_u8, cx, lds, acc);
      } else if ((al_equal(op, "l.xor") || al_equal(op, "l.and") || al_equal(op, "l.or")) &&
        (xa_list_len(args) == int64_t{2})) {
        return xa_air_opt_lv_in_range_p(
          al_cons(al_list(al_nth(int64_t{0}, args), tag_p, al_fx_add(d, int64_t{1})), al_cons(al_list(al_nth(int64_t{1}, args), tag_p, al_fx_add(d, int64_t{1})), al_tail(wl))),
          is_u8,
          cx,
          lds,
          acc
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Emit D2 range checks for each `(op . tag-p)` scalar leaf of a proven `i32` (`is-u8 = nil`) or `u8` (`is-u8 = t`)
/// expression: returns `(conds . ms)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_lv_u_rsc_chks(auto scs, auto is_u8, auto cx, auto ms, auto conds, auto seen) {
  if (al_is_null(scs)) {
    return al_cons(conds, ms);
  } else {
    const auto sc = al_head(scs);
    const auto key = al_cat((al_truthy(is_u8) ? "ru8:" : "ri32:"), al_str(sc));
    const auto fx = al_at_c<1>(cx);
    if (al_has(seen, key)) {
      return xa_air_opt_lv_u_rsc_chks(al_tail(scs), is_u8, cx, ms, conds, seen);
    } else {
      const auto ri = xa_air_opt_lv_ev(al_head(sc), cx, nullptr, ms, nullptr, int64_t{0});
      if (al_is_null(ri) || al_truthy(al_nth(int64_t{3}, ri))) {
        return nullptr;
      } else {
        const auto tag_p = al_tail(sc);
        const auto tl = [&]() -> AlVal {
          if (al_truthy(tag_p)) {
            return xa_air_opt_loop_emit(
              al_nth(int64_t{1}, ri),
              "lv_tl",
              "i64",
              "l.and",
              al_list(al_nth(int64_t{0}, ri), al_list(al_sym("imm-i"), int64_t{7})),
              fx
            );
          } else {
            return nullptr;
          }
        }();
        const auto ct = [&]() -> AlVal {
          if (al_truthy(tag_p)) {
            return xa_air_opt_loop_emit(
              al_tail(tl),
              "lv_tf",
              "b1",
              "l.eq",
              al_list(al_head(tl), al_list(al_sym("imm-i"), int64_t{0})),
              fx
            );
          } else {
            return nullptr;
          }
        }();
        const auto su = [&]() -> AlVal {
          if (al_truthy(tag_p)) {
            return xa_air_opt_loop_emit(
              al_tail(ct),
              "lv_su",
              "i64",
              "l.sar",
              al_list(al_nth(int64_t{0}, ri), al_list(al_sym("imm-i"), int64_t{3})),
              fx
            );
          } else {
            return al_cons(al_nth(int64_t{0}, ri), al_nth(int64_t{1}, ri));
          }
        }();
        const auto cs0 = al_if(al_truthy(tag_p), [&]() { return al_cons(al_head(ct), conds); }, [&]() { return conds; });
        if (al_truthy(is_u8)) {
          const auto cu = xa_air_opt_loop_emit(
            al_tail(su),
            "lv_r8",
            "b1",
            "l.ult",
            al_list(al_head(su), al_list(al_sym("imm-i"), int64_t{256})),
            fx
          );
          return xa_air_opt_lv_u_rsc_chks(
            al_tail(scs),
            is_u8,
            cx,
            al_tail(cu),
            al_cons(al_head(cu), cs0),
            al_put(seen, key, true)
          );
        } else {
          const auto c1 = xa_air_opt_loop_emit(
            al_tail(su),
            "lv_r1",
            "b1",
            "l.ge",
            al_list(al_head(su), al_list(al_sym("imm-i"), int64_t{-2147483648})),
            fx
          );
          const auto c2 = xa_air_opt_loop_emit(
            al_tail(c1),
            "lv_r2",
            "b1",
            "l.le",
            al_list(al_head(su), al_list(al_sym("imm-i"), int64_t{2147483647})),
            fx
          );
          return xa_air_opt_lv_u_rsc_chks(
            al_tail(scs),
            is_u8,
            cx,
            al_tail(c2),
            al_cons(al_head(c2), al_cons(al_head(c1), cs0)),
            al_put(seen, key, true)
          );
        }
      }
    }
  }
}

/// Hoist or statically discharge every `'r32-lo`/`'r32-hi`/`'r8` value-range check in `chks` (SLP plans only): returns
/// `(conds . ms)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_lv_u_rchks(auto chks, auto cx, auto lds, auto slp_p, auto ms, auto conds, auto seen) {
  if (al_is_null(chks)) {
    return al_cons(conds, ms);
  } else {
    const auto ck = al_head(chks);
    const auto k = al_head(ck);
    if (!(al_eq(k, al_sym("r32-lo")) || al_eq(k, al_sym("r32-hi")) || al_eq(k, al_sym("r8")))) {
      return xa_air_opt_lv_u_rchks(al_tail(chks), cx, lds, slp_p, ms, conds, seen);
    } else if (!al_truthy(slp_p)) {
      return nullptr;
    } else {
      const auto is_u8 = al_eq(k, al_sym("r8"));
      const auto pr = xa_air_opt_lv_in_range_p(
        al_list(al_list(al_nth(int64_t{1}, ck), nullptr, int64_t{0})),
        is_u8,
        cx,
        lds,
        nullptr
      );
      if (al_is_null(pr)) {
        return nullptr;
      } else {
        const auto rc = xa_air_opt_lv_u_rsc_chks(al_tail(pr), is_u8, cx, ms, conds, seen);
        if (al_is_null(rc)) {
          return nullptr;
        } else {
          return xa_air_opt_lv_u_rchks(al_tail(chks), cx, lds, slp_p, al_tail(rc), al_head(rc), seen);
        }
      }
    }
  }
}

/// Hoists every recorded check of a trace into dispatch conditions.
[[nodiscard]] AlVal xa_air_opt_lv_u_hoist(auto chks, auto cx, auto x0, auto xl, auto ms, auto lds, auto slp_p) {
  const auto hw = xa_air_opt_lv_u_wchks(chks, cx, ms, nullptr, AlMap{});
  const auto hr = al_if(al_is_null(hw), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_u_rchks(chks, cx, lds, slp_p, al_tail(hw), al_head(hw), AlMap{}); });
  const auto gk = al_if(al_is_null(hr), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_u_bgroups(chks, cx, AlMap{}, nullptr); });
  const auto hb = [&]() -> AlVal {
    if (al_is_null(hr)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_u_bconds(
        al_reverse(al_tail(gk)),
        al_head(gk),
        cx,
        x0,
        xl,
        al_tail(hr),
        al_head(hr),
        nullptr
      );
    }
  }();
  if (al_is_null(hb)) {
    return nullptr;
  } else {
    return xa_air_opt_lv_u_noflags(
      al_nth(int64_t{2}, hb),
      al_nth(int64_t{1}, hb),
      al_at_c<1>(cx),
      al_nth(int64_t{0}, hb)
    );
  }
}

/// Canonical index form (root . c) of main-arm integer operand `a`, its value being root + c.
[[nodiscard]] AlVal xa_air_opt_lv_cn(auto a, auto cx, int64_t d) {
  const auto r = xa_air_opt_lv_u_res(a, al_at_c<3>(cx), int64_t{0});
  if (al_is_int(xa_air_opt_loop_imm(r))) {
    return al_cons(nullptr, xa_air_opt_loop_imm(r));
  } else if (!al_truthy(xa_air_opt_licm_var_p(r))) {
    return nullptr;
  } else if (d > int64_t{12}) {
    return al_cons(al_list(al_sym("v"), al_nth(int64_t{1}, r)), int64_t{0});
  } else {
    return xa_air_opt_lv_cn_var(al_nth(int64_t{1}, r), cx, d);
  }
}

/// Variable case of xa-air-opt-lv-cn.
[[nodiscard]] AlVal xa_air_opt_lv_cn_var(auto vn, auto cx, int64_t d) {
  const auto fx = al_at_c<1>(cx);
  const auto site = xa_air_opt_licm_site(vn, al_at_c<2>(fx), al_at_c<0>(fx));
  const auto ins = al_if(al_is_null(site), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, site); });
  const auto op = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_inst_op(ins)); });
  const auto args = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
  const auto two = (xa_list_len(args) == int64_t{2});
  if (al_is_null(site)) {
    return nullptr;
  } else if (!(al_has(al_at_c<1>(al_at_c<0>(cx)), al_nth(int64_t{0}, site)))) {
    return al_cons(al_list(al_sym("o"), vn), int64_t{0});
  } else if (al_is_null(ins)) {
    return al_cons(al_list(al_sym("hp"), vn), int64_t{0});
  } else if (al_truthy(two) && al_equal(op, "l.add")) {
    return xa_air_opt_lv_cn_comb(
      xa_air_opt_lv_cn(al_nth(int64_t{0}, args), cx, al_fx_add(d, int64_t{1})),
      xa_air_opt_lv_cn(al_nth(int64_t{1}, args), cx, al_fx_add(d, int64_t{1})),
      int64_t{1}
    );
  } else if (al_truthy(two) && al_equal(op, "l.sub")) {
    return xa_air_opt_lv_cn_comb(
      xa_air_opt_lv_cn(al_nth(int64_t{0}, args), cx, al_fx_add(d, int64_t{1})),
      xa_air_opt_lv_cn(al_nth(int64_t{1}, args), cx, al_fx_add(d, int64_t{1})),
      int64_t{-1}
    );
  } else if (al_truthy(two) &&
    al_equal(op, "l.sar") &&
    al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, args)), int64_t{3})) {
    return xa_air_opt_lv_cn_sar(
      xa_air_opt_lv_cn(al_nth(int64_t{0}, args), cx, al_fx_add(d, int64_t{1})),
      cx
    );
  } else if (al_equal(op, "l.val.bits") && al_is_pair(args)) {
    const auto x = xa_air_opt_lv_cn(al_head(args), cx, al_fx_add(d, int64_t{1}));
    if (al_is_pair(x) && (!al_is_null(al_head(x))) && (al_tail(x) == int64_t{0})) {
      return al_cons(al_list(al_sym("bits"), al_head(x)), int64_t{0});
    } else {
      return al_cons(al_list(al_sym("v"), vn), int64_t{0});
    }
  } else {
    return al_cons(al_list(al_sym("v"), vn), int64_t{0});
  }
}

/// Sum (sgn 1) or difference (sgn -1) of two canonical index forms, or nil.
[[nodiscard]] AlVal xa_air_opt_lv_cn_comb(auto x, auto y, int64_t sgn) {
  if (al_is_null(x) || al_is_null(y)) {
    return nullptr;
  } else if (al_is_null(al_head(y))) {
    return al_cons(al_head(x), al_fx_add(al_tail(x), al_fx_mul(sgn, al_tail(y))));
  } else if (al_is_null(al_head(x)) && (sgn == int64_t{1})) {
    return al_cons(al_head(y), al_fx_add(al_tail(x), al_tail(y)));
  } else {
    return al_cons(al_list(((sgn == int64_t{1}) ? al_sym("add") : al_sym("sub")), al_head(x), al_head(y)), al_fx_add(al_tail(x), al_fx_mul(sgn, al_tail(y))));
  }
}

/// Split of an untagging `(l.sar x 3)` of a canonical form: (('sar r) . c/8) when c is a multiple of 8, since floor((r
/// + 8k) / 8) = floor(r / 8) + k for the overflow-free indices the dispatch proves; else an opaque root.
[[nodiscard]] AlVal xa_air_opt_lv_cn_sar(auto x, [[maybe_unused]] auto cx) {
  if (al_is_null(x)) {
    return nullptr;
  } else if ((al_tail(x) & int64_t{7}) == int64_t{0}) {
    return al_cons(al_if(al_is_null(al_head(x)), [&]() { return nullptr; }, [&]() { return al_list(al_sym("sar"), al_head(x)); }), al_fx_div(al_tail(x), int64_t{8}));
  } else {
    return al_cons(al_list(al_sym("sar3"), al_head(x), al_tail(x)), int64_t{0});
  }
}

/// True when every root of the worklist `wl` is a multiple of 8: raw bits of a `fix` value, or sums and differences.
[[nodiscard]] AlVal xa_air_opt_lv_m8_p(auto wl, auto cx) {
  if (al_is_null(wl)) {
    return true;
  } else {
    const auto r = al_head(wl);
    if (al_is_null(r)) {
      return xa_air_opt_lv_m8_p(al_tail(wl), cx);
    } else if (al_eq(al_head(r), al_sym("add")) || al_eq(al_head(r), al_sym("sub"))) {
      return xa_air_opt_lv_m8_p(
        al_cons(al_nth(int64_t{1}, r), al_cons(al_nth(int64_t{2}, r), al_tail(wl))),
        cx
      );
    } else if (al_eq(al_head(r), al_sym("bits")) &&
      al_is_pair(al_nth(int64_t{1}, r)) &&
      (al_eq(al_head(al_nth(int64_t{1}, r)), al_sym("hp")) ||
        al_eq(al_head(al_nth(int64_t{1}, r)), al_sym("o"))) &&
      al_truthy(xa_air_opt_licm_tag_p(
        xa_air_opt_licm_facts_of(
          al_nth(int64_t{1}, al_nth(int64_t{1}, r)),
          al_at_c<2>(al_at_c<1>(cx))
        ),
        "fix"
      ))) {
      return xa_air_opt_lv_m8_p(al_tail(wl), cx);
    } else {
      return nullptr;
    }
  }
}

/// Byte position (root . c) of an `l.loadx`/`l.storex` address `base + idx * sc` relative to its base.
[[nodiscard]] AlVal xa_air_opt_lv_bpos(auto idx, int64_t sc, auto cx) {
  const auto x = xa_air_opt_lv_cn(idx, cx, int64_t{0});
  if (al_is_null(x)) {
    return nullptr;
  } else if (sc == int64_t{1}) {
    return x;
  } else if (sc == int64_t{4}) {
    if (al_is_null(al_head(x))) {
      return al_cons(nullptr, al_fx_mul(int64_t{4}, al_tail(x)));
    } else {
      return al_cons(al_list(al_sym("x4"), al_head(x)), al_fx_mul(int64_t{4}, al_tail(x)));
    }
  } else if (!(sc == int64_t{8})) {
    return nullptr;
  } else if (al_is_null(al_head(x))) {
    return al_cons(nullptr, al_fx_mul(int64_t{8}, al_tail(x)));
  } else if (al_eq(al_head(al_head(x)), al_sym("sar")) &&
    al_truthy(xa_air_opt_lv_m8_p(al_list(al_nth(int64_t{1}, al_head(x))), cx))) {
    return al_cons(al_nth(int64_t{1}, al_head(x)), al_fx_mul(int64_t{8}, al_tail(x)));
  } else {
    return al_cons(al_list(al_sym("x8"), al_head(x)), al_fx_mul(int64_t{8}, al_tail(x)));
  }
}

/// Fields (ety vterm root cb sc off val idx) of a raw packed-vector `l.loadx`/`l.storex`.
[[nodiscard]] AlVal xa_air_opt_lv_mem(auto ins, auto cx) {
  const auto args = xa_air_inst_args(ins);
  const auto st = al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.storex");
  const auto ok = (xa_list_len(args) == (al_truthy(st) ? int64_t{6} : int64_t{5}));
  const auto ety = [&]() -> AlVal {
    if (al_truthy(ok) &&
      al_is_pair(al_nth(int64_t{0}, args)) &&
      al_eq(al_head(al_nth(int64_t{0}, args)), al_sym("imm-type"))) {
      return al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, args)));
    } else {
      return "";
    }
  }();
  const auto eb = xa_air_opt_lv_eb(ety);
  const auto vt = al_if((al_truthy(ok) && (eb > int64_t{0})), [&]() { return xa_air_opt_lv_cn(al_nth(int64_t{1}, args), cx, int64_t{0}); }, [&]() { return nullptr; });
  const auto sc = al_if((al_truthy(ok) && (eb > int64_t{0})), [&]() { return xa_air_opt_loop_imm(al_nth(int64_t{3}, args)); }, [&]() { return nullptr; });
  const auto off = al_if((al_truthy(ok) && (eb > int64_t{0})), [&]() { return xa_air_opt_loop_imm(al_nth(int64_t{4}, args)); }, [&]() { return nullptr; });
  const auto sc_ok = (al_is_int(sc) && ((sc == eb) || ((eb == int64_t{8}) && (sc == int64_t{1}))));
  const auto bp = al_if(al_truthy(sc_ok), [&]() { return xa_air_opt_lv_bpos(al_nth(int64_t{2}, args), sc, cx); }, [&]() { return nullptr; });
  if ((eb > int64_t{0}) &&
    al_is_pair(vt) &&
    al_is_pair(al_head(vt)) &&
    (al_tail(vt) == int64_t{0}) &&
    (al_eq(al_head(al_head(vt)), al_sym("o")) ||
      (al_eq(al_head(al_head(vt)), al_sym("hp")) &&
        al_has(al_at_c<6>(cx), al_nth(int64_t{1}, al_head(vt))))) &&
    al_equal(xa_air_opt_licm_type_of(al_nth(int64_t{1}, al_head(vt)), al_at_c<2>(al_at_c<1>(cx))), "val") &&
    al_is_pair(bp) &&
    al_is_int(off)) {
    return al_list(
      ety,
      al_head(vt),
      al_head(bp),
      al_fx_add(al_tail(bp), off),
      sc,
      off,
      al_if(al_truthy(st), [&]() { return al_nth(int64_t{5}, args); }, [&]() { return nullptr; }),
      xa_air_opt_lv_u_res(al_nth(int64_t{2}, args), al_at_c<3>(cx), int64_t{0})
    );
  } else {
    return nullptr;
  }
}

/// Build an `'l` trace-load leaf `(list 'l vterm root cb sc off pos idx load-nm)` for load variable `lnm` of type
/// `ety`, or nil if `lnm` is not a matching trace load.
// local
[[nodiscard]] AlVal xa_air_opt_lv_vt_ld(auto lnm, auto cx, auto ety, auto lds) {
  if (!(al_has(lds, lnm))) {
    return nullptr;
  } else {
    const auto m = xa_air_opt_lv_mem(al_tail(al_get(lds, lnm)), cx);
    if (al_is_pair(m) && al_equal(al_nth(int64_t{0}, m), ety)) {
      return al_list(
        al_sym("l"),
        al_nth(int64_t{1}, m),
        al_nth(int64_t{2}, m),
        al_nth(int64_t{3}, m),
        al_nth(int64_t{4}, m),
        al_nth(int64_t{5}, m),
        al_head(al_get(lds, lnm)),
        al_nth(int64_t{7}, m),
        lnm
      );
    } else {
      return nullptr;
    }
  }
}

/// True when operand `r` is IV-free in `cx` (can be materialized in the dispatch block).
// local
[[nodiscard]] AlVal xa_air_opt_lv_vt_inv_p(auto r, auto cx) {
  const auto e = xa_air_opt_lv_ev(r, cx, nullptr, xa_air_opt_loop_ms(AlMap{}), nullptr, int64_t{0});
  return (al_is_pair(e) && al_is_null(al_nth(int64_t{3}, e)));
}

/// Match one leaf of a widened `f32` op (`l.cvt.f64.f32` of a trace `f32` load, or an IV-free `f64` scalar guarded to
/// exact `f32` round-trip in D2): returns `'l` or `('if32 r)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_lv_vt_f32_leaf(auto a, auto cx, auto lds) {
  const auto r = xa_air_opt_lv_u_res(a, al_at_c<3>(cx), int64_t{0});
  const auto fx = al_at_c<1>(cx);
  if (al_truthy(xa_air_opt_licm_var_p(r)) &&
    al_equal(xa_air_opt_loop_def_op(r, fx), "l.cvt.f64.f32")) {
    const auto la = xa_air_opt_lv_u_res(
      al_head(xa_air_opt_loop_def_args(r, fx)),
      al_at_c<3>(cx),
      int64_t{0}
    );
    if (al_truthy(xa_air_opt_licm_var_p(la))) {
      return xa_air_opt_lv_vt_ld(al_nth(int64_t{1}, la), cx, "f32", lds);
    } else {
      return nullptr;
    }
  } else if (((!al_truthy(xa_air_opt_licm_var_p(r))) ||
      al_equal(xa_air_opt_licm_type_of(al_nth(int64_t{1}, r), al_at_c<2>(fx)), "f64")) &&
    al_truthy(xa_air_opt_lv_vt_inv_p(r, cx))) {
    return al_list(al_sym("if32"), r);
  } else {
    return nullptr;
  }
}

/// Match one operand of an explicit `f32` `l.fma` (raw trace `f32` load or IV-free `f32`): returns `'l`, `('i r)`, or nil.
// local
[[nodiscard]] AlVal xa_air_opt_lv_vt_f32_raw(auto a, auto cx, auto lds) {
  const auto r = xa_air_opt_lv_u_res(a, al_at_c<3>(cx), int64_t{0});
  const auto fx = al_at_c<1>(cx);
  if (al_truthy(xa_air_opt_licm_var_p(r)) && al_has(lds, al_nth(int64_t{1}, r))) {
    return xa_air_opt_lv_vt_ld(al_nth(int64_t{1}, r), cx, "f32", lds);
  } else if (al_truthy(xa_air_opt_licm_var_p(r)) &&
    al_equal(xa_air_opt_licm_type_of(al_nth(int64_t{1}, r), al_at_c<2>(fx)), "f32") &&
    al_truthy(xa_air_opt_lv_vt_inv_p(r, cx))) {
    return al_list(al_sym("i"), r);
  } else {
    return nullptr;
  }
}

/// Value tree of a stored `f32` operand `a`: IV-free `f32` fill, direct/widened-narrowed `f32` copy, single widened
/// `f64` op (`+`/`-`/`*`/`min`/`max`, zero double-rounding on `f32` leaves), or explicit `f32` `l.fma`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_vt_f32(auto a, auto cx, auto lds) {
  const auto r = xa_air_opt_lv_u_res(a, al_at_c<3>(cx), int64_t{0});
  const auto fx = al_at_c<1>(cx);
  const auto ty = al_if(al_truthy(xa_air_opt_licm_var_p(r)), [&]() { return xa_air_opt_licm_type_of(al_nth(int64_t{1}, r), al_at_c<2>(fx)); }, [&]() { return nullptr; });
  if (!(al_equal(ty, "f32"))) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_lv_vt_inv_p(r, cx))) {
    return al_list(al_sym("i"), r);
  } else if (al_has(lds, al_nth(int64_t{1}, r))) {
    return xa_air_opt_lv_vt_ld(al_nth(int64_t{1}, r), cx, "f32", lds);
  } else if (al_equal(xa_air_opt_loop_def_op(r, fx), "l.fma") &&
    (xa_list_len(xa_air_opt_loop_def_args(r, fx)) == int64_t{3})) {
    const auto fa = xa_air_opt_loop_def_args(r, fx);
    const auto x = xa_air_opt_lv_vt_f32_raw(al_nth(int64_t{0}, fa), cx, lds);
    const auto y = al_if(al_truthy(x), [&]() { return xa_air_opt_lv_vt_f32_raw(al_nth(int64_t{1}, fa), cx, lds); }, [&]() { return nullptr; });
    const auto z = al_if(al_truthy(y), [&]() { return xa_air_opt_lv_vt_f32_raw(al_nth(int64_t{2}, fa), cx, lds); }, [&]() { return nullptr; });
    if (al_truthy(z)) {
      return al_list(al_sym("f"), "v.fma", x, y, z);
    } else {
      return nullptr;
    }
  } else if (al_equal(xa_air_opt_loop_def_op(r, fx), "l.cvt.f32.f64")) {
    const auto w = xa_air_opt_lv_u_res(
      al_head(xa_air_opt_loop_def_args(r, fx)),
      al_at_c<3>(cx),
      int64_t{0}
    );
    const auto wop = al_if(al_truthy(xa_air_opt_licm_var_p(w)), [&]() { return xa_air_opt_loop_def_op(w, fx); }, [&]() { return ""; });
    const auto wa = al_if(al_truthy(xa_air_opt_licm_var_p(w)), [&]() { return xa_air_opt_loop_def_args(w, fx); }, [&]() { return nullptr; });
    if (al_equal(wop, "l.cvt.f64.f32")) {
      const auto ld = xa_air_opt_lv_u_res(al_head(wa), al_at_c<3>(cx), int64_t{0});
      if (al_truthy(xa_air_opt_licm_var_p(ld)) && al_has(lds, al_nth(int64_t{1}, ld))) {
        const auto ll = xa_air_opt_lv_vt_ld(al_nth(int64_t{1}, ld), cx, "f32", lds);
        if (al_truthy(ll)) {
          return al_list(al_sym("o"), "v.add", ll, al_list(al_sym("if32-nz")));
        } else {
          return nullptr;
        }
      } else if (al_truthy(xa_air_opt_licm_var_p(ld)) && al_equal(xa_air_opt_loop_def_op(ld, fx), "l.fma")) {
        return xa_air_opt_lv_vt_f32(ld, cx, lds);
      } else {
        return nullptr;
      }
    } else if ((xa_list_len(wa) == int64_t{2}) &&
      (al_equal(wop, "l.fadd") ||
        al_equal(wop, "l.fsub") ||
        al_equal(wop, "l.fmul") ||
        al_equal(wop, "l.fmin") ||
        al_equal(wop, "l.fmax"))) {
      const auto vop = xa_air_opt_lv_map_vop(wop, "f32");
      const auto lx = xa_air_opt_lv_vt_f32_leaf(al_nth(int64_t{0}, wa), cx, lds);
      const auto ly0 = xa_air_opt_lv_vt_f32_leaf(al_nth(int64_t{1}, wa), cx, lds);
      const auto ly = [&]() -> AlVal {
        if (al_is_pair(ly0) &&
          al_eq(al_head(ly0), al_sym("l")) &&
          (al_equal(vop, "v.min") || al_equal(vop, "v.max"))) {
          return al_list(al_sym("o"), "v.add", ly0, al_list(al_sym("if32-nz")));
        } else {
          return ly0;
        }
      }();
      if (al_truthy(vop) && al_truthy(lx) && al_truthy(ly)) {
        return al_list(al_sym("o"), vop, lx, ly);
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

/// Value tree inside a peeled `i32` (`is-u8 = nil`) or `i8` (`is-u8 = t`) expression of `i64` ops.
// local
[[nodiscard]] AlVal xa_air_opt_lv_vt_subint(auto a, auto is_u8, auto tag_p, auto wrap_p, auto cx, auto lds, int64_t d) {
  const auto r = xa_air_opt_lv_u_res(a, al_at_c<3>(cx), int64_t{0});
  const auto fx = al_at_c<1>(cx);
  const auto ety = (al_truthy(is_u8) ? "i8" : "i32");
  if (d > int64_t{10}) {
    return nullptr;
  } else if ((al_is_int(xa_air_opt_loop_imm(r)) ||
      (al_truthy(xa_air_opt_licm_var_p(r)) &&
        al_equal(xa_air_opt_licm_type_of(al_nth(int64_t{1}, r), al_at_c<2>(fx)), "i64"))) &&
    al_truthy(xa_air_opt_lv_vt_inv_p(r, cx))) {
    return al_list(
      [&]() -> AlVal {
        if (!al_truthy(is_u8)) {
          return al_sym("ii32");
        } else if (al_truthy(wrap_p)) {
          return al_sym("ii8w");
        } else {
          return al_sym("ii8");
        }
      }(),
      r,
      tag_p
    );
  } else if (!al_truthy(xa_air_opt_licm_var_p(r))) {
    return nullptr;
  } else {
    const auto op = xa_air_opt_loop_def_op(r, fx);
    const auto args = xa_air_opt_loop_def_args(r, fx);
    if (al_truthy(tag_p) &&
      al_equal(op, "l.shl") &&
      (xa_list_len(args) == int64_t{2}) &&
      al_equal(al_nth(int64_t{1}, args), al_list(al_sym("imm-i"), int64_t{3}))) {
      return xa_air_opt_lv_vt_subint(
        al_nth(int64_t{0}, args),
        is_u8,
        nullptr,
        wrap_p,
        cx,
        lds,
        al_fx_add(d, int64_t{1})
      );
    } else if ((!al_truthy(tag_p)) &&
      al_equal(op, (al_truthy(is_u8) ? "l.zext" : "l.sext")) &&
      (xa_list_len(args) == int64_t{2})) {
      const auto la = xa_air_opt_lv_u_res(al_nth(int64_t{1}, args), al_at_c<3>(cx), int64_t{0});
      if (al_truthy(xa_air_opt_licm_var_p(la))) {
        return xa_air_opt_lv_vt_ld(al_nth(int64_t{1}, la), cx, ety, lds);
      } else {
        return nullptr;
      }
    } else if (al_truthy(is_u8) &&
      (!al_truthy(wrap_p)) &&
      (d == int64_t{0}) &&
      al_equal(op, "l.and") &&
      (xa_list_len(args) == int64_t{2}) &&
      al_truthy([&]() -> AlVal {
        const auto msk = (al_truthy(tag_p) ? int64_t{2040} : int64_t{255});
        return (al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, args)), msk) ||
          al_equal(xa_air_opt_loop_imm(al_nth(int64_t{0}, args)), msk));
      }())) {
      const auto msk = (al_truthy(tag_p) ? int64_t{2040} : int64_t{255});
      const auto in = al_if(al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, args)), msk), [&]() { return al_nth(int64_t{0}, args); }, [&]() { return al_nth(int64_t{1}, args); });
      if (al_equal(xa_air_opt_loop_def_op(in, fx), "l.add")) {
        return xa_air_opt_lv_vt_subint(in, true, tag_p, true, cx, lds, al_fx_add(d, int64_t{1}));
      } else {
        return nullptr;
      }
    } else if ((xa_list_len(args) == int64_t{2}) &&
      (al_equal(op, "l.xor") ||
        al_equal(op, "l.and") ||
        al_equal(op, "l.or") ||
        (al_truthy(is_u8) && al_truthy(wrap_p) && al_equal(op, "l.add")))) {
      return xa_air_opt_lv_vt_subint_bin(op, args, ety, is_u8, tag_p, wrap_p, cx, lds, d);
    } else {
      return nullptr;
    }
  }
}

/// Mutual helper for binary ops inside `xa-air-opt-lv-vt-subint` (keeps `vt-subint` free of non-tail self-recursion).
// local
[[nodiscard]] AlVal xa_air_opt_lv_vt_subint_bin(auto op, auto args, auto ety, auto is_u8, auto tag_p, auto wrap_p, auto cx, auto lds, int64_t d) {
  const auto vop = al_if(al_equal(op, "l.add"), [&]() { return "v.add"; }, [&]() { return xa_air_opt_lv_map_vop(op, ety); });
  const auto lx = xa_air_opt_lv_vt_subint(
    al_nth(int64_t{0}, args),
    is_u8,
    tag_p,
    wrap_p,
    cx,
    lds,
    al_fx_add(d, int64_t{1})
  );
  const auto ly = xa_air_opt_lv_vt_subint(
    al_nth(int64_t{1}, args),
    is_u8,
    tag_p,
    wrap_p,
    cx,
    lds,
    al_fx_add(d, int64_t{1})
  );
  if (al_truthy(vop) && al_truthy(lx) && al_truthy(ly)) {
    return al_list(al_sym("o"), vop, lx, ly);
  } else {
    return nullptr;
  }
}

/// Value tree of a stored `i32` or `i8` operand `a`: direct trace load, or `(l.trunc ety x)` (peeling `(l.sar y 3)`).
// local
[[nodiscard]] AlVal xa_air_opt_lv_vt_int(auto a, auto cx, auto ety, auto lds) {
  const auto r = xa_air_opt_lv_u_res(a, al_at_c<3>(cx), int64_t{0});
  const auto fx = al_at_c<1>(cx);
  const auto is_u8 = al_equal(ety, "i8");
  const auto ty = al_if(al_truthy(xa_air_opt_licm_var_p(r)), [&]() { return xa_air_opt_licm_type_of(al_nth(int64_t{1}, r), al_at_c<2>(fx)); }, [&]() { return nullptr; });
  if (!(al_equal(ty, ety))) {
    return nullptr;
  } else if (al_has(lds, al_nth(int64_t{1}, r))) {
    return xa_air_opt_lv_vt_ld(al_nth(int64_t{1}, r), cx, ety, lds);
  } else if (al_equal(xa_air_opt_loop_def_op(r, fx), "l.trunc") &&
    (xa_list_len(xa_air_opt_loop_def_args(r, fx)) == int64_t{2})) {
    const auto ta = xa_air_opt_lv_u_res(
      al_nth(int64_t{1}, xa_air_opt_loop_def_args(r, fx)),
      al_at_c<3>(cx),
      int64_t{0}
    );
    const auto sar_p = al_and(
      xa_air_opt_licm_var_p(ta),
      [&]() -> AlVal {
        return (al_equal(xa_air_opt_loop_def_op(ta, fx), "l.sar") &&
          al_equal(al_nth(int64_t{1}, xa_air_opt_loop_def_args(ta, fx)), al_list(al_sym("imm-i"), int64_t{3})));
      }
    );
    const auto v0 = al_if(al_truthy(sar_p), [&]() { return al_nth(int64_t{0}, xa_air_opt_loop_def_args(ta, fx)); }, [&]() { return ta; });
    return xa_air_opt_lv_vt_subint(v0, is_u8, sar_p, nullptr, cx, lds, int64_t{0});
  } else if (al_truthy(xa_air_opt_lv_vt_inv_p(r, cx))) {
    return al_list(al_sym("i"), r);
  } else {
    return nullptr;
  }
}

/// Value tree of lane operand `a` for SLP matching over element type `ety`.
[[nodiscard]] AlVal xa_air_opt_lv_vt(auto a, auto cx, auto ety, auto lds, int64_t d) {
  if (al_equal(ety, "f32")) {
    if (d == int64_t{0}) {
      return xa_air_opt_lv_vt_f32(a, cx, lds);
    } else {
      return nullptr;
    }
  } else if (al_equal(ety, "i32") || al_equal(ety, "i8")) {
    if (d == int64_t{0}) {
      return xa_air_opt_lv_vt_int(a, cx, ety, lds);
    } else {
      return nullptr;
    }
  } else {
    const auto r = xa_air_opt_lv_u_res(a, al_at_c<3>(cx), int64_t{0});
    const auto fx = al_at_c<1>(cx);
    const auto ty = [&]() -> AlVal {
      if (al_truthy(xa_air_opt_licm_var_p(r))) {
        return xa_air_opt_licm_type_of(al_nth(int64_t{1}, r), al_at_c<2>(fx));
      } else if (al_is_int(xa_air_opt_loop_imm(r))) {
        return "i64";
      } else {
        return nullptr;
      }
    }();
    const auto inv = al_and(
      al_equal(ty, ety),
      [&]() -> AlVal {
        return al_and((d < int64_t{18}), [&]() -> AlVal { return xa_air_opt_lv_vt_inv_p(r, cx); });
      }
    );
    if ((d > int64_t{18}) || (!(al_equal(ty, ety)))) {
      return nullptr;
    } else if (al_truthy(inv)) {
      return al_list(al_sym("i"), r);
    } else if (al_has(lds, al_nth(int64_t{1}, r))) {
      return xa_air_opt_lv_vt_ld(al_nth(int64_t{1}, r), cx, ety, lds);
    } else {
      return xa_air_opt_lv_vt_op(r, cx, ety, lds, d);
    }
  }
}

/// Arithmetic node case of xa-air-opt-lv-vt. A negative product can only feed a store because it is emitted per lane.
[[nodiscard]] AlVal xa_air_opt_lv_vt_op(auto r, auto cx, auto ety, auto lds, int64_t d) {
  const auto ins = xa_air_opt_loop_def(al_nth(int64_t{1}, r), al_at_c<1>(cx));
  const auto op = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_inst_op(ins)); });
  const auto args = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
  const auto vop = al_if((al_equal(ety, "f64") && al_equal(op, "l.fmsub") && (d == int64_t{0})), [&]() { return "l.fmsub"; }, [&]() { return xa_air_opt_lv_map_vop(op, ety); });
  const auto un = al_equal(vop, "v.sqrt");
  const auto ternary = (al_equal(vop, "v.fma") || al_equal(vop, "l.fmsub"));
  const auto site = xa_air_opt_licm_site(
    al_nth(int64_t{1}, r),
    al_at_c<2>(al_at_c<1>(cx)),
    al_at_c<0>(al_at_c<1>(cx))
  );
  if (al_is_null(vop) ||
    (!(xa_list_len(args) == [&]() -> AlVal {
      if (al_truthy(un)) {
        return int64_t{1};
      } else if (al_truthy(ternary)) {
        return int64_t{3};
      } else {
        return int64_t{2};
      }
    }())) ||
    al_is_null(site) ||
    (!(al_has(al_at_c<1>(al_at_c<0>(cx)), al_nth(int64_t{0}, site))))) {
    return nullptr;
  } else {
    const auto x = xa_air_opt_lv_vt(al_nth(int64_t{0}, args), cx, ety, lds, al_fx_add(d, int64_t{1}));
    const auto y = al_if(al_truthy(un), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_vt(al_nth(int64_t{1}, args), cx, ety, lds, al_fx_add(d, int64_t{1})); });
    const auto z = al_if(al_truthy(ternary), [&]() { return xa_air_opt_lv_vt(al_nth(int64_t{2}, args), cx, ety, lds, al_fx_add(d, int64_t{1})); }, [&]() { return nullptr; });
    if (al_is_null(x)) {
      return nullptr;
    } else if (al_truthy(un)) {
      return al_list(al_sym("u"), vop, x);
    } else if (al_is_null(y)) {
      return nullptr;
    } else if (al_truthy(ternary)) {
      if (al_is_null(z)) {
        return nullptr;
      } else {
        return al_list(al_sym("f"), vop, x, y, z);
      }
    } else {
      return al_list(al_sym("o"), vop, x, y);
    }
  }
}

/// True when `node` is any SLP invariant leaf (`'i`, `'if32`, `'if32-nz`, `'ii32`, `'ii8`, or `'ii8w`).
// local
[[nodiscard]] AlVal xa_air_opt_lv_vt_inv_node_p(auto node) {
  return (al_is_pair(node) &&
    (al_eq(al_head(node), al_sym("i")) ||
      al_eq(al_head(node), al_sym("if32")) ||
      al_eq(al_head(node), al_sym("if32-nz")) ||
      al_eq(al_head(node), al_sym("ii32")) ||
      al_eq(al_head(node), al_sym("ii8")) ||
      al_eq(al_head(node), al_sym("ii8w"))));
}

/// Dispatch-table invariant payload for an invariant leaf node: operand itself for `'i`, whole node for typed scalars.
// local
[[nodiscard]] AlVal xa_air_opt_lv_vt_inv_key(auto node) {
  if (al_eq(al_head(node), al_sym("i"))) {
    return al_nth(int64_t{1}, node);
  } else {
    return node;
  }
}

/// True when value tree `y` of lane l equals tree `x` of lane 0 with every load's byte position advanced by `eb * l`
/// (worklist `wl` of tree pairs).
[[nodiscard]] AlVal xa_air_opt_lv_vt_eq(auto wl, int64_t l, int64_t eb) {
  if (al_is_null(wl)) {
    return true;
  } else {
    const auto x = al_head(al_head(wl));
    const auto y = al_tail(al_head(wl));
    if (al_is_null(x) || al_is_null(y) || (!(al_eq(al_head(x), al_head(y))))) {
      return nullptr;
    } else if (al_truthy(xa_air_opt_lv_vt_inv_node_p(x))) {
      if (al_equal(x, y)) {
        return xa_air_opt_lv_vt_eq(al_tail(wl), l, eb);
      } else {
        return nullptr;
      }
    } else if (al_eq(al_head(x), al_sym("l"))) {
      if (al_equal(al_nth(int64_t{1}, x), al_nth(int64_t{1}, y)) &&
        al_equal(al_nth(int64_t{2}, x), al_nth(int64_t{2}, y)) &&
        (al_fx_add(al_nth(int64_t{3}, x), al_fx_mul(eb, l)) == al_nth(int64_t{3}, y)) &&
        al_equal(al_nth(int64_t{4}, x), al_nth(int64_t{4}, y))) {
        return xa_air_opt_lv_vt_eq(al_tail(wl), l, eb);
      } else {
        return nullptr;
      }
    } else if (al_eq(al_head(x), al_sym("o")) || al_eq(al_head(x), al_sym("f"))) {
      if (al_equal(al_nth(int64_t{1}, x), al_nth(int64_t{1}, y))) {
        const auto rest = al_if(al_eq(al_head(x), al_sym("f")), [&]() { return al_cons(al_cons(al_nth(int64_t{4}, x), al_nth(int64_t{4}, y)), al_tail(wl)); }, [&]() { return al_tail(wl); });
        return xa_air_opt_lv_vt_eq(
          al_cons(al_cons(al_nth(int64_t{2}, x), al_nth(int64_t{2}, y)), al_cons(al_cons(al_nth(int64_t{3}, x), al_nth(int64_t{3}, y)), rest)),
          l,
          eb
        );
      } else {
        return nullptr;
      }
    } else if (al_eq(al_head(x), al_sym("u"))) {
      if (al_equal(al_nth(int64_t{1}, x), al_nth(int64_t{1}, y))) {
        return xa_air_opt_lv_vt_eq(
          al_cons(al_cons(al_nth(int64_t{2}, x), al_nth(int64_t{2}, y)), al_tail(wl)),
          l,
          eb
        );
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Load leaves ('l ...) and invariant leaves of the value trees in worklist `wl` (a unary node's missing second child
/// is nil and skipped): returns (loads . invs).
[[nodiscard]] AlVal xa_air_opt_lv_vt_leaves(auto wl, auto lds, auto invs) {
  if (al_is_null(wl)) {
    return al_cons(lds, invs);
  } else if (al_is_null(al_head(wl))) {
    return xa_air_opt_lv_vt_leaves(al_tail(wl), lds, invs);
  } else if (al_eq(al_head(al_head(wl)), al_sym("l"))) {
    return xa_air_opt_lv_vt_leaves(al_tail(wl), al_cons(al_head(wl), lds), invs);
  } else if (al_truthy(xa_air_opt_lv_vt_inv_node_p(al_head(wl)))) {
    return xa_air_opt_lv_vt_leaves(
      al_tail(wl),
      lds,
      al_cons(xa_air_opt_lv_vt_inv_key(al_head(wl)), invs)
    );
  } else if (al_eq(al_head(al_head(wl)), al_sym("f"))) {
    return xa_air_opt_lv_vt_leaves(
      al_append(al_tail(al_tail(al_head(wl))), al_tail(wl)),
      lds,
      invs
    );
  } else {
    return xa_air_opt_lv_vt_leaves(
      al_cons(al_nth(int64_t{2}, al_head(wl)), al_cons(al_nth(int64_t{3}, al_head(wl)), al_tail(wl))),
      lds,
      invs
    );
  }
}

/// Store entries `(pos inst ety vterm root cb sc off val idx)` of the trace store records `sts`.
[[nodiscard]] AlVal xa_air_opt_lv_slp_ents(auto sts, auto cx, auto acc) {
  if (al_is_null(sts)) {
    return al_reverse(acc);
  } else {
    const auto m = xa_air_opt_lv_mem(al_tail(al_head(sts)), cx);
    if (al_is_null(m) || al_is_null(al_nth(int64_t{6}, m))) {
      return nullptr;
    } else {
      return xa_air_opt_lv_slp_ents(
        al_tail(sts),
        cx,
        al_cons(al_cons(al_head(al_head(sts)), al_cons(al_tail(al_head(sts)), m)), acc)
      );
    }
  }
}

/// Store entry of `es` with the least byte position (ties keep the earlier one).
[[nodiscard]] AlVal xa_air_opt_lv_slp_min(auto es, auto best) {
  if (al_is_null(es)) {
    return best;
  } else if (al_nth(int64_t{5}, al_head(es)) < al_nth(int64_t{5}, best)) {
    return xa_air_opt_lv_slp_min(al_tail(es), al_head(es));
  } else {
    return xa_air_opt_lv_slp_min(al_tail(es), best);
  }
}

/// Lane map ((cb - c0) / eb -> store entry) when every entry of `es` shares the element type, vector, root, scale and
/// displacement of `first` and the byte positions are distinct multiples of `eb` above c0 within g lanes; else nil.
[[nodiscard]] AlVal xa_air_opt_lv_slp_lanes(auto es, auto first, int64_t c0, int64_t g, int64_t eb, auto m) {
  if (al_is_null(es)) {
    return m;
  } else {
    const auto e = al_head(es);
    const auto dc = al_fx_sub(al_nth(int64_t{5}, e), c0);
    const auto k = al_fx_div(dc, eb);
    if ((!(al_fx_mul(k, eb) == dc)) ||
      (k < int64_t{0}) ||
      (k >= g) ||
      al_has(m, k) ||
      (!(al_equal(al_nth(int64_t{2}, e), al_nth(int64_t{2}, first)))) ||
      (!(al_equal(al_nth(int64_t{3}, e), al_nth(int64_t{3}, first)))) ||
      (!(al_equal(al_nth(int64_t{4}, e), al_nth(int64_t{4}, first)))) ||
      (!(al_equal(al_nth(int64_t{6}, e), al_nth(int64_t{6}, first))))) {
      return nullptr;
    } else {
      return xa_air_opt_lv_slp_lanes(al_tail(es), first, c0, g, eb, al_put(m, k, e));
    }
  }
}

/// Value trees of lanes l..g-1, each checked against lane 0's tree `t0` advanced by its lane: returns all trees or nil.
[[nodiscard]] AlVal xa_air_opt_lv_slp_trees(auto lanes, int64_t l, int64_t g, int64_t eb, auto cx, auto ety, auto lds, auto t0, auto acc) {
  if (l >= g) {
    return acc;
  } else {
    const auto tl = xa_air_opt_lv_vt(al_nth(int64_t{8}, al_get(lanes, l)), cx, ety, lds, int64_t{0});
    if ((!al_is_null(tl)) && al_truthy(xa_air_opt_lv_vt_eq(al_list(al_cons(t0, tl)), l, eb))) {
      return xa_air_opt_lv_slp_trees(
        lanes,
        al_fx_add(l, int64_t{1}),
        g,
        eb,
        cx,
        ety,
        lds,
        t0,
        al_cons(tl, acc)
      );
    } else {
      return nullptr;
    }
  }
}

/// True when no store entry of `es` before trace position `pos` writes byte position `c`.
[[nodiscard]] AlVal xa_air_opt_lv_slp_unwritten_p(auto es, int64_t pos, int64_t c) {
  if (al_is_null(es)) {
    return true;
  } else if ((al_nth(int64_t{0}, al_head(es)) < pos) && (al_nth(int64_t{5}, al_head(es)) == c)) {
    return nullptr;
  } else {
    return xa_air_opt_lv_slp_unwritten_p(al_tail(es), pos, c);
  }
}

/// Same-vector screen of load leaf `x` against the lane group `gr` (#(g lanes dterm droot trees es c0 early)).
[[nodiscard]] AlVal xa_air_opt_lv_ms_same_p(auto x, auto gr, auto mode, int64_t u, int64_t eb) {
  const auto e = al_head(al_at_c<5>(gr));
  const auto dc = al_fx_sub(al_at_c<6>(gr), al_nth(int64_t{3}, x));
  const auto k = al_fx_div(dc, eb);
  return al_and(
    al_equal(al_nth(int64_t{2}, x), al_at_c<3>(gr)),
    [&]() -> AlVal {
      return al_and(
        (al_fx_mul(k, eb) == dc),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            if (al_eq(mode, al_sym("u"))) {
              return xa_air_opt_lv_slp_unwritten_p(
                al_at_c<5>(gr),
                al_nth(int64_t{6}, x),
                al_nth(int64_t{3}, x)
              );
            } else if (al_eq(mode, al_sym("s2"))) {
              return al_and(
                xa_air_opt_lv_slp_unwritten_p(
                  al_at_c<5>(gr),
                  al_nth(int64_t{6}, x),
                  al_nth(int64_t{3}, x)
                ),
                [&]() -> AlVal {
                  return (!((k >= int64_t{1}) && (k < al_fx_mul(int64_t{2}, u))));
                }
              );
            } else {
              return (!(((k >= int64_t{1}) && (k < u)) ||
                ((k == int64_t{0}) && (al_nth(int64_t{6}, x) > al_nth(int64_t{0}, e)))));
            }
          }();
        }
      );
    }
  );
}

/// Vector pair list `ps` with the unordered pair (a . b) added unless present.
[[nodiscard]] AlVal xa_air_opt_lv_pair_plus_(auto a, auto b, auto ps) {
  if (al_truthy(xa_air_opt_lv_mem_op_p(al_cons(a, b), ps)) ||
    al_truthy(xa_air_opt_lv_mem_op_p(al_cons(b, a), ps))) {
    return ps;
  } else {
    return al_cons(al_cons(a, b), ps);
  }
}

/// Same-vector runtime non-overlap guard record `('noov d-idx d-sc d-off l-idx l-sc l-off wbytes lbef)` for a single-latch
/// `'s` load `x` reading group `gr`'s vector at a distinct root advancing `eb` bytes/iter; nil when unsupported.
// local
[[nodiscard]] AlVal xa_air_opt_lv_ms_noov(auto x, auto gr, int64_t eb, int64_t vf) {
  const auto e = al_head(al_at_c<5>(gr));
  const auto wbytes = al_fx_mul(al_fx_mul(int64_t{2}, vf), eb);
  if ((wbytes > int64_t{0}) &&
    (!(al_is_null(al_nth(int64_t{9}, e)))) &&
    (!(al_is_null(al_nth(int64_t{7}, x))))) {
    return al_list(
      al_sym("noov"),
      al_nth(int64_t{9}, e),
      al_nth(int64_t{6}, e),
      al_nth(int64_t{7}, e),
      al_nth(int64_t{7}, x),
      al_nth(int64_t{4}, x),
      al_nth(int64_t{5}, x),
      wbytes,
      (al_nth(int64_t{6}, x) < al_nth(int64_t{0}, e))
    );
  } else {
    return nullptr;
  }
}

/// Load leaf `x` against the lane groups `gs`: a group whose vector it reads must pass xa-air-opt-lv-ms-same-p (or emit
/// a `'noov` runtime offset guard on `'s`), every other group's vector is paired for a dispatch inequality test.
[[nodiscard]] AlVal xa_air_opt_lv_ms_x(auto x, auto gs, auto mode, int64_t u, int64_t eb, int64_t vf, auto ps) {
  if (al_is_null(gs)) {
    return ps;
  } else if (al_equal(al_nth(int64_t{1}, x), al_at_c<2>(al_head(gs)))) {
    if (al_truthy(xa_air_opt_lv_ms_same_p(x, al_head(gs), mode, u, eb))) {
      return xa_air_opt_lv_ms_x(x, al_tail(gs), mode, u, eb, vf, ps);
    } else if (al_eq(mode, al_sym("s"))) {
      const auto nv = xa_air_opt_lv_ms_noov(x, al_head(gs), eb, vf);
      if (al_is_null(nv)) {
        return al_sym("no");
      } else {
        return xa_air_opt_lv_ms_x(
          x,
          al_tail(gs),
          mode,
          u,
          eb,
          vf,
          al_if(al_truthy(xa_air_opt_lv_mem_op_p(nv, ps)), [&]() { return ps; }, [&]() { return al_cons(nv, ps); })
        );
      }
    } else {
      return al_sym("no");
    }
  } else {
    return xa_air_opt_lv_ms_x(
      x,
      al_tail(gs),
      mode,
      u,
      eb,
      vf,
      xa_air_opt_lv_pair_plus_(
        al_list(al_sym("var"), al_nth(int64_t{1}, al_at_c<2>(al_head(gs)))),
        al_list(al_sym("var"), al_nth(int64_t{1}, al_nth(int64_t{1}, x))),
        ps
      )
    );
  }
}

/// Alias and coverage screen of the load leaves `ls` against the lane groups `gs` (xa-air-opt-lv-ms-x).
[[nodiscard]] AlVal xa_air_opt_lv_ms_alias(auto ls, auto gs, auto mode, auto cx, int64_t c, int64_t u, int64_t eb, int64_t vf, auto chk, auto poss, auto ps) {
  if (al_is_null(ls)) {
    return al_cons(poss, ps);
  } else {
    const auto x = al_head(ls);
    const auto ok = [&]() -> AlVal {
      if (al_eq(mode, al_sym("u"))) {
        return al_has(chk, xa_air_opt_lv_slp_idx_key(al_nth(int64_t{7}, x), al_at_c<3>(cx), al_at_c<1>(cx)));
      } else if (al_eq(mode, al_sym("s2"))) {
        return al_equal(xa_air_opt_lv_dv(al_nth(int64_t{2}, x), cx, c, int64_t{0}), al_fx_mul(int64_t{2}, eb));
      } else {
        return al_equal(xa_air_opt_lv_dv(al_nth(int64_t{2}, x), cx, c, int64_t{0}), eb);
      }
    }();
    const auto p2 = al_if(al_truthy(ok), [&]() { return xa_air_opt_lv_ms_x(x, gs, mode, u, eb, vf, ps); }, [&]() { return al_sym("no"); });
    if (al_eq(p2, al_sym("no"))) {
      return nullptr;
    } else {
      return xa_air_opt_lv_ms_alias(
        al_tail(ls),
        gs,
        mode,
        cx,
        c,
        u,
        eb,
        vf,
        chk,
        al_put(poss, al_nth(int64_t{6}, x), true),
        p2
      );
    }
  }
}

/// Inequality pairs `ps` extended with every pair of lane-group vectors (`rest` the groups after the first of `gs`):
/// 'no when two groups store the same vector, which a dispatch could not order.
[[nodiscard]] AlVal xa_air_opt_lv_ms_gpairs(auto gs, auto rest, auto ps) {
  if (al_is_null(gs)) {
    return ps;
  } else if (al_is_null(rest)) {
    return xa_air_opt_lv_ms_gpairs(
      al_tail(gs),
      al_if(al_is_pair(al_tail(gs)), [&]() { return al_tail(al_tail(gs)); }, [&]() { return nullptr; }),
      ps
    );
  } else if (al_equal(al_at_c<2>(al_head(gs)), al_at_c<2>(al_head(rest)))) {
    return al_sym("no");
  } else {
    return xa_air_opt_lv_ms_gpairs(
      gs,
      al_tail(rest),
      xa_air_opt_lv_pair_plus_(
        al_list(al_sym("var"), al_nth(int64_t{1}, al_at_c<2>(al_head(gs)))),
        al_list(al_sym("var"), al_nth(int64_t{1}, al_at_c<2>(al_head(rest)))),
        ps
      )
    );
  }
}

/// Value trees of every lane group of `gs`, appended in group order.
[[nodiscard]] AlVal xa_air_opt_lv_ms_trees(auto gs, auto acc) {
  if (al_is_null(gs)) {
    return acc;
  } else {
    return xa_air_opt_lv_ms_trees(al_tail(gs), al_append(acc, al_at_c<4>(al_head(gs))));
  }
}

/// True when a load leaf of `ls` reads vector `dterm`.
[[nodiscard]] AlVal xa_air_opt_lv_ms_ld_p(auto ls, auto dterm) {
  if (al_is_null(ls)) {
    return nullptr;
  } else if (al_equal(al_nth(int64_t{1}, al_head(ls)), dterm)) {
    return true;
  } else {
    return xa_air_opt_lv_ms_ld_p(al_tail(ls), dterm);
  }
}

/// Lane groups `gs` with field 7 set: true when a single-latch group's vector no later group's value trees load, so
/// its stores may follow its own values at once (other vectors are proven distinct); two-latch groups store last.
[[nodiscard]] AlVal xa_air_opt_lv_ms_early(auto gs, auto mode, auto acc) {
  if (al_is_null(gs)) {
    return al_reverse(acc);
  } else {
    const auto gr = al_head(gs);
    const auto ok = (al_eq(mode, al_sym("s")) &&
      (!(al_truthy(xa_air_opt_lv_ms_ld_p(
        al_head(xa_air_opt_lv_vt_leaves(xa_air_opt_lv_ms_trees(al_tail(gs), nullptr), nullptr, nullptr)),
        al_at_c<2>(gr)
      )))));
    return xa_air_opt_lv_ms_early(
      al_tail(gs),
      mode,
      al_cons(std::vector<AlVal>{
        al_at_c<0>(gr),
        al_at_c<1>(gr),
        al_at_c<2>(gr),
        al_at_c<3>(gr),
        al_at_c<4>(gr),
        al_at_c<5>(gr),
        al_at_c<6>(gr),
        ok,
      }, acc)
    );
  }
}

/// Invariant first operands (deduplicated) of the `v.add`/`v.mul` nodes of the value trees in worklist `wl`.
[[nodiscard]] AlVal xa_air_opt_lv_nn_scan(auto wl, auto acc) {
  if (al_is_null(wl)) {
    return acc;
  } else if (al_is_null(al_head(wl))) {
    return xa_air_opt_lv_nn_scan(al_tail(wl), acc);
  } else if (al_eq(al_head(al_head(wl)), al_sym("o"))) {
    const auto x = al_head(wl);
    const auto a = al_nth(int64_t{2}, x);
    const auto hit = ((al_equal(al_nth(int64_t{1}, x), "v.add") || al_equal(al_nth(int64_t{1}, x), "v.mul")) &&
      al_eq(al_head(a), al_sym("i")) &&
      (!(al_truthy(xa_air_opt_lv_mem_op_p(al_nth(int64_t{1}, a), acc)))));
    return xa_air_opt_lv_nn_scan(
      al_cons(al_nth(int64_t{2}, x), al_cons(al_nth(int64_t{3}, x), al_tail(wl))),
      al_if(al_truthy(hit), [&]() { return al_cons(al_nth(int64_t{1}, a), acc); }, [&]() { return acc; })
    );
  } else if (al_eq(al_head(al_head(wl)), al_sym("u"))) {
    return xa_air_opt_lv_nn_scan(al_cons(al_nth(int64_t{2}, al_head(wl)), al_tail(wl)), acc);
  } else {
    return xa_air_opt_lv_nn_scan(al_tail(wl), acc);
  }
}

/// Plan #(ety u groups pairs invs mode nn) of the lane groups `gs` (nil on failure) whose load leaves pass the alias.
[[nodiscard]] AlVal xa_air_opt_lv_ms_plan(auto gs, auto ety, int64_t u, auto mode, auto cx, int64_t c, auto chk, auto lds) {
  const auto eb = xa_air_opt_lv_eb(ety);
  const auto vf = xa_air_opt_lv_vf(ety);
  const auto ts = al_if((al_is_null(gs) || (eb <= int64_t{0})), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_ms_trees(gs, nullptr); });
  const auto lv = al_if(al_is_null(ts), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_vt_leaves(ts, nullptr, nullptr); });
  const auto gp = al_if(al_is_null(ts), [&]() { return al_sym("no"); }, [&]() { return xa_air_opt_lv_ms_gpairs(gs, al_tail(gs), nullptr); });
  const auto al = al_if(al_eq(gp, al_sym("no")), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_ms_alias(al_head(lv), gs, mode, cx, c, u, eb, vf, chk, AlMap{}, gp); });
  if (al_is_null(al) || (!(al_len(al_head(al)) == al_len(lds)))) {
    return nullptr;
  } else {
    return std::vector<AlVal>{
      ety,
      u,
      xa_air_opt_lv_ms_early(gs, mode, nullptr),
      al_tail(al),
      al_tail(lv),
      mode,
      al_if((al_equal(ety, "f64") || al_equal(ety, "f32")), [&]() { return xa_air_opt_lv_nn_scan(ts, nullptr); }, [&]() { return nullptr; }),
    };
  }
}

/// Canonical bounds-check key for `op`: normalizes `(l.val.bits v)` of a non-pointer `v` to `"vb:<v>"`.
[[nodiscard]] AlVal xa_air_opt_lv_slp_idx_key(auto op, auto pb, auto fx) {
  const auto da = al_if(al_equal(xa_air_opt_loop_def_op(op, fx), "l.val.bits"), [&]() { return xa_air_opt_loop_def_args(op, fx); }, [&]() { return nullptr; });
  const auto v = al_if((al_is_pair(da) && al_is_null(al_tail(da))), [&]() { return xa_air_opt_lv_u_res(al_head(da), pb, int64_t{0}); }, [&]() { return nullptr; });
  if (al_truthy(xa_air_opt_licm_var_p(v)) &&
    al_truthy(xa_air_opt_bw_nonptr_p(al_nth(int64_t{1}, v), fx))) {
    return al_cat("vb:", al_nth(int64_t{1}, v));
  } else {
    return al_str(op);
  }
}

/// Map of the resolved index operands (canonicalized keys) of the bounds checks among `chks`.
[[nodiscard]] AlVal xa_air_opt_lv_slp_chk(auto chks, auto pb, auto fx, auto m) {
  if (al_is_null(chks)) {
    return m;
  } else if (al_eq(al_head(al_head(chks)), al_sym("b"))) {
    return xa_air_opt_lv_slp_chk(
      al_tail(chks),
      pb,
      fx,
      al_put(m, xa_air_opt_lv_slp_idx_key(
        xa_air_opt_lv_u_res(al_nth(int64_t{1}, al_head(chks)), pb, int64_t{0}),
        pb,
        fx
      ), true)
    );
  } else {
    return xa_air_opt_lv_slp_chk(al_tail(chks), pb, fx, m);
  }
}

/// True when the index of every store entry of `es` is a checked index of `chk`.
[[nodiscard]] AlVal xa_air_opt_lv_slp_st_chk_p(auto es, auto chk, auto pb, auto fx) {
  if (al_is_null(es)) {
    return true;
  } else if (al_has(chk, xa_air_opt_lv_slp_idx_key(al_nth(int64_t{9}, al_head(es)), pb, fx))) {
    return xa_air_opt_lv_slp_st_chk_p(al_tail(es), chk, pb, fx);
  } else {
    return nullptr;
  }
}

/// True when operand `a` is in the list `xs`.
[[nodiscard]] AlVal xa_air_opt_lv_mem_op_p(auto a, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(a, al_head(xs))) {
    return true;
  } else {
    return xa_air_opt_lv_mem_op_p(a, al_tail(xs));
  }
}

/// Store entries `es` (in trace order) partitioned by element type, vector, root, scale and displacement into
/// lane-group candidates, in first-seen order (`keys` reversed), entries in trace order.
[[nodiscard]] AlVal xa_air_opt_lv_slp_part(auto es, auto keys, auto m) {
  if (al_is_null(es)) {
    return xa_air_opt_lv_slp_part_out(keys, m, nullptr);
  } else {
    const auto e = al_head(es);
    const auto k = al_str(al_list(
      al_nth(int64_t{2}, e),
      al_nth(int64_t{3}, e),
      al_nth(int64_t{4}, e),
      al_nth(int64_t{6}, e)
    ));
    return xa_air_opt_lv_slp_part(
      al_tail(es),
      al_if(al_has(m, k), [&]() { return keys; }, [&]() { return al_cons(k, keys); }),
      al_put(m, k, al_cons(e, al_get(m, k)))
    );
  }
}

/// Partitions of `m` for the reversed key list `rk`, returned in first-seen order with entries in trace order.
[[nodiscard]] AlVal xa_air_opt_lv_slp_part_out(auto rk, auto m, auto acc) {
  if (al_is_null(rk)) {
    return acc;
  } else {
    return xa_air_opt_lv_slp_part_out(
      al_tail(rk),
      m,
      al_cons(al_reverse(al_get(m, al_head(rk))), acc)
    );
  }
}

/// Lane groups #(g lanes dterm droot trees es c0 early) of the store partitions `ps` of a two-latch trace.
[[nodiscard]] AlVal xa_air_opt_lv_slp_gbuild(auto ps, auto cx, auto ety, auto lds, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto eb = xa_air_opt_lv_eb(ety);
    const auto vf = xa_air_opt_lv_vf(ety);
    const auto es = al_head(ps);
    const auto g = xa_list_len(es);
    const auto first = xa_air_opt_lv_slp_min(al_tail(es), al_head(es));
    const auto lanes = [&]() -> AlVal {
      if ((eb > int64_t{0}) &&
        (g >= vf) &&
        (g <= al_fx_mul(int64_t{8}, vf)) &&
        (al_mod(g, vf) == int64_t{0}) &&
        al_equal(al_nth(int64_t{2}, first), ety)) {
        return xa_air_opt_lv_slp_lanes(es, first, al_nth(int64_t{5}, first), g, eb, AlMap{});
      } else {
        return nullptr;
      }
    }();
    const auto t0 = [&]() -> AlVal {
      if (al_is_null(lanes)) {
        return nullptr;
      } else {
        return xa_air_opt_lv_vt(
          al_nth(int64_t{8}, al_get(lanes, int64_t{0})),
          cx,
          ety,
          lds,
          int64_t{0}
        );
      }
    }();
    const auto ts = al_if(al_is_null(t0), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_slp_trees(lanes, int64_t{1}, g, eb, cx, ety, lds, t0, al_list(t0)); });
    if (al_is_null(ts)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_slp_gbuild(
        al_tail(ps),
        cx,
        ety,
        lds,
        al_cons(std::vector<AlVal>{
          g,
          lanes,
          al_nth(int64_t{3}, first),
          al_nth(int64_t{4}, first),
          ts,
          es,
          al_nth(int64_t{5}, first),
          nullptr,
        }, acc)
      );
    }
  }
}

/// SLP plan (xa-air-opt-lv-ms-plan) of a two-latch trace with walk state `ws`.
[[nodiscard]] AlVal xa_air_opt_lv_slp_plan(auto ws, auto cx) {
  const auto es = xa_air_opt_lv_slp_ents(al_reverse(al_at_c<4>(ws)), cx, nullptr);
  const auto chk = xa_air_opt_lv_slp_chk(al_at_c<5>(ws), al_at_c<1>(ws), al_at_c<1>(cx), AlMap{});
  const auto ety = al_if(al_is_pair(es), [&]() { return al_nth(int64_t{2}, al_head(es)); }, [&]() { return ""; });
  const auto ps = [&]() -> AlVal {
    if (al_is_pair(es) &&
      al_truthy(xa_air_opt_lv_slp_st_chk_p(es, chk, al_at_c<1>(ws), al_at_c<1>(cx)))) {
      return xa_air_opt_lv_slp_part(es, nullptr, AlMap{});
    } else {
      return nullptr;
    }
  }();
  const auto gs = al_if((al_is_pair(ps) && (xa_list_len(ps) <= int64_t{4})), [&]() { return xa_air_opt_lv_slp_gbuild(ps, cx, ety, al_at_c<3>(ws), nullptr); }, [&]() { return nullptr; });
  return xa_air_opt_lv_ms_plan(
    gs,
    ety,
    int64_t{0},
    al_sym("u"),
    cx,
    int64_t{0},
    chk,
    al_at_c<3>(ws)
  );
}

/// Byte offset `idx * sc + off` of renamed element index `idx` (`sc` 1, 4, or 8): returns (opnd . ms).
[[nodiscard]] AlVal xa_air_opt_lv_sv_boff(auto idx, int64_t sc, int64_t off, auto env, auto pb, auto ms, auto fx) {
  const auto ri = xa_air_opt_subst_op(xa_air_opt_lv_u_res(idx, pb, int64_t{0}), env);
  const auto sh = [&]() -> AlVal {
    if (sc == int64_t{8}) {
      return xa_air_opt_loop_emit(
        ms,
        "lv_sh",
        "i64",
        "l.shl",
        al_list(ri, al_list(al_sym("imm-i"), int64_t{3})),
        fx
      );
    } else if (sc == int64_t{4}) {
      return xa_air_opt_loop_emit(
        ms,
        "lv_s4",
        "i64",
        "l.shl",
        al_list(ri, al_list(al_sym("imm-i"), int64_t{2})),
        fx
      );
    } else {
      return al_cons(ri, ms);
    }
  }();
  return xa_air_opt_loop_emit(
    al_tail(sh),
    "lv_bo",
    "i64",
    "l.add",
    al_list(al_head(sh), al_list(al_sym("imm-i"), off)),
    fx
  );
}

/// Rematerializable `f64` constant descriptor `('bc imm-i)` or `('dl imm-data off)` for in-body broadcast, else nil.
// local
[[nodiscard]] AlVal xa_air_opt_lv_kc_info(auto op, auto fx) {
  const auto ins = al_if(al_truthy(xa_air_opt_licm_var_p(op)), [&]() { return xa_air_opt_loop_def(al_nth(int64_t{1}, op), fx); }, [&]() { return nullptr; });
  const auto iop = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_inst_op(ins)); });
  const auto ia = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
  if (al_equal(iop, "l.bitcast") &&
    (xa_list_len(ia) == int64_t{2}) &&
    al_is_pair(al_nth(int64_t{1}, ia)) &&
    al_eq(al_head(al_nth(int64_t{1}, ia)), al_sym("imm-i"))) {
    return al_list(al_sym("bc"), al_nth(int64_t{1}, ia));
  } else if (al_equal(iop, "l.load") &&
    (xa_list_len(ia) == int64_t{3}) &&
    al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{1}, ia))) &&
    al_is_int(xa_air_opt_loop_imm(al_nth(int64_t{2}, ia)))) {
    const auto di = xa_air_opt_loop_def(al_nth(int64_t{1}, al_nth(int64_t{1}, ia)), fx);
    const auto da = al_if(((!al_is_null(di)) && al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(di)), "h.const")), [&]() { return xa_air_inst_args(di); }, [&]() { return nullptr; });
    if (al_is_pair(da) &&
      al_is_null(al_tail(da)) &&
      al_is_pair(al_head(da)) &&
      al_eq(al_head(al_head(da)), al_sym("imm-data"))) {
      return al_list(al_sym("dl"), al_head(da), al_nth(int64_t{2}, ia));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Emit in-body scalar constant + `v.broadcast` for descriptor `kc` (`('bc imm)` or `('dl data off)`): returns `(op . ms)`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_sv_kc(auto kc, auto vty, auto ms, auto fx) {
  const auto sc = [&]() -> AlVal {
    if (al_eq(al_head(kc), al_sym("bc"))) {
      return xa_air_opt_loop_emit(
        ms,
        "lv_kf",
        "f64",
        "l.bitcast",
        al_list(al_list(al_sym("imm-type"), "f64"), al_nth(int64_t{1}, kc)),
        fx
      );
    } else {
      const auto dc = xa_air_opt_loop_emit(ms, "lv_kd", "val", "h.const", al_list(al_nth(int64_t{1}, kc)), fx);
      return xa_air_opt_loop_emit(
        al_tail(dc),
        "lv_kl",
        "f64",
        "l.load",
        al_list(al_list(al_sym("imm-type"), "f64"), al_head(dc), al_nth(int64_t{2}, kc)),
        fx
      );
    }
  }();
  return xa_air_opt_loop_emit(
    al_tail(sc),
    "lv_kv",
    vty,
    "v.broadcast",
    al_list(al_list(al_sym("imm-type"), vty), al_head(sc)),
    fx
  );
}

/// Vector value of lane operand `a` for the sub-group that starts at its lane.
[[nodiscard]] AlVal xa_air_opt_lv_sv(auto a, auto cx, auto env, auto bm, auto lds, auto vty, auto ms, int64_t d) {
  const auto r = xa_air_opt_lv_u_res(a, al_at_c<3>(cx), int64_t{0});
  const auto fx = al_at_c<1>(cx);
  const auto key = al_str(r);
  if (d > int64_t{20}) {
    return nullptr;
  } else if (al_has(bm, key)) {
    return al_cons(al_get(bm, key), ms);
  } else if (al_has(bm, al_cat("kc:", key))) {
    return xa_air_opt_lv_sv_kc(al_get(bm, al_cat("kc:", key)), vty, ms, fx);
  } else if (!al_truthy(xa_air_opt_licm_var_p(r))) {
    return nullptr;
  } else if (al_has(al_at_c<2>(ms), al_nth(int64_t{1}, r))) {
    return al_cons(al_get(al_at_c<2>(ms), al_nth(int64_t{1}, r)), ms);
  } else {
    const auto e = [&]() -> AlVal {
      if (al_has(lds, al_nth(int64_t{1}, r))) {
        const auto args = xa_air_inst_args(al_tail(al_get(lds, al_nth(int64_t{1}, r))));
        const auto bo = xa_air_opt_lv_sv_boff(
          al_nth(int64_t{2}, args),
          xa_air_opt_loop_imm(al_nth(int64_t{3}, args)),
          xa_air_opt_loop_imm(al_nth(int64_t{4}, args)),
          env,
          al_at_c<3>(cx),
          ms,
          fx
        );
        const auto vb = xa_air_opt_subst_op(
          xa_air_opt_lv_u_res(al_nth(int64_t{1}, args), al_at_c<3>(cx), int64_t{0}),
          env
        );
        return xa_air_opt_loop_emit(
          al_tail(bo),
          "lv_vl",
          vty,
          "v.load",
          al_list(al_list(al_sym("imm-type"), vty), vb, al_head(bo)),
          fx
        );
      } else {
        return xa_air_opt_lv_sv_op(r, cx, env, bm, lds, vty, ms, d);
      }
    }();
    if (al_is_null(e)) {
      return nullptr;
    } else {
      return al_cons(al_head(e), std::vector<AlVal>{
        al_at_c<0>(al_tail(e)),
        al_at_c<1>(al_tail(e)),
        al_put(al_at_c<2>(al_tail(e)), al_nth(int64_t{1}, r), al_head(e)),
      });
    }
  }
}

/// Unary-, binary-, and ternary-op case of xa-air-opt-lv-sv (evaluates `v.fma` arg 2 first so Horner chains need <= 4 YMMs).
[[nodiscard]] AlVal xa_air_opt_lv_sv_op(auto r, auto cx, auto env, auto bm, auto lds, auto vty, auto ms, int64_t d) {
  const auto ins = xa_air_opt_loop_def(al_nth(int64_t{1}, r), al_at_c<1>(cx));
  const auto args = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
  const auto vop = [&]() -> AlVal {
    if (al_is_null(ins)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_map_vop(
        xa_air_opt_licm_opstr(xa_air_inst_op(ins)),
        al_nth(int64_t{1}, vty)
      );
    }
  }();
  const auto un = al_equal(vop, "v.sqrt");
  const auto ternary = al_equal(vop, "v.fma");
  const auto ok = ((!al_is_null(vop)) &&
    (xa_list_len(args) == [&]() -> AlVal {
      if (al_truthy(un)) {
        return int64_t{1};
      } else if (al_truthy(ternary)) {
        return int64_t{3};
      } else {
        return int64_t{2};
      }
    }()));
  if (!al_truthy(ok)) {
    return nullptr;
  } else if (al_truthy(ternary)) {
    const auto z = xa_air_opt_lv_sv(
      al_nth(int64_t{2}, args),
      cx,
      env,
      bm,
      lds,
      vty,
      ms,
      al_fx_add(d, int64_t{1})
    );
    const auto x = [&]() -> AlVal {
      if (al_truthy(z)) {
        return xa_air_opt_lv_sv(
          al_nth(int64_t{0}, args),
          cx,
          env,
          bm,
          lds,
          vty,
          al_tail(z),
          al_fx_add(d, int64_t{1})
        );
      } else {
        return nullptr;
      }
    }();
    const auto y = [&]() -> AlVal {
      if (al_truthy(x)) {
        return xa_air_opt_lv_sv(
          al_nth(int64_t{1}, args),
          cx,
          env,
          bm,
          lds,
          vty,
          al_tail(x),
          al_fx_add(d, int64_t{1})
        );
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(y)) {
      return nullptr;
    } else {
      return xa_air_opt_loop_emit(
        al_tail(y),
        "lv_vo",
        vty,
        vop,
        al_list(al_head(x), al_head(y), al_head(z)),
        al_at_c<1>(cx)
      );
    }
  } else {
    const auto cm = al_and(
      (!al_truthy(un)),
      [&]() -> AlVal {
        return xa_air_opt_lv_sv_comm_p(al_nth(int64_t{0}, args), vop, cx, bm, vty);
      }
    );
    const auto rb = al_if(((!al_truthy(un)) && (!al_truthy(cm))), [&]() { return xa_air_opt_lv_sv_rebc(al_nth(int64_t{0}, args), cx, env, bm, vty, ms); }, [&]() { return nullptr; });
    const auto x = [&]() -> AlVal {
      if (al_truthy(cm)) {
        return xa_air_opt_lv_sv(
          al_nth(int64_t{1}, args),
          cx,
          env,
          bm,
          lds,
          vty,
          ms,
          al_fx_add(d, int64_t{1})
        );
      } else if (!al_is_null(rb)) {
        return rb;
      } else {
        return xa_air_opt_lv_sv(
          al_nth(int64_t{0}, args),
          cx,
          env,
          bm,
          lds,
          vty,
          ms,
          al_fx_add(d, int64_t{1})
        );
      }
    }();
    const auto y = [&]() -> AlVal {
      if (al_is_null(x) || al_truthy(un)) {
        return x;
      } else if (al_truthy(cm)) {
        return xa_air_opt_lv_sv(
          al_nth(int64_t{0}, args),
          cx,
          env,
          bm,
          lds,
          vty,
          al_tail(x),
          al_fx_add(d, int64_t{1})
        );
      } else {
        return xa_air_opt_lv_sv(
          al_nth(int64_t{1}, args),
          cx,
          env,
          bm,
          lds,
          vty,
          al_tail(x),
          al_fx_add(d, int64_t{1})
        );
      }
    }();
    if (al_is_null(y)) {
      return nullptr;
    } else {
      return xa_air_opt_loop_emit(
        al_tail(y),
        "lv_vo",
        vty,
        vop,
        al_if(al_truthy(un), [&]() { return al_list(al_head(x)); }, [&]() { return al_list(al_head(x), al_head(y)); }),
        al_at_c<1>(cx)
      );
    }
  }
}

/// Pack the three vector inputs of a store-root FMSUB for ordered, fused lane stores.
[[nodiscard]] AlVal xa_air_opt_lv_sv_fmsub(auto args, auto cx, auto env, auto bm, auto lds, auto vty, auto ms, auto acc) {
  if (al_is_null(args)) {
    return al_cons(al_cons(al_sym("fmsub"), al_reverse(acc)), ms);
  } else {
    const auto r = xa_air_opt_lv_sv(al_head(args), cx, env, bm, lds, vty, ms, int64_t{1});
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_sv_fmsub(
        al_tail(args),
        cx,
        env,
        bm,
        lds,
        vty,
        al_tail(r),
        al_cons(al_head(r), acc)
      );
    }
  }
}

/// True when the body may compute `a vop b` as `b vop a` with the hoisted broadcast of the invariant.
[[nodiscard]] AlVal xa_air_opt_lv_sv_comm_p(auto a, auto vop, auto cx, auto bm, auto vty) {
  const auto key = al_str(xa_air_opt_lv_u_res(a, al_at_c<3>(cx), int64_t{0}));
  return al_and(
    al_has(bm, "cm"),
    [&]() -> AlVal {
      return al_and(
        al_has(bm, key),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            if (al_equal(al_nth(int64_t{1}, vty), "f64") || al_equal(al_nth(int64_t{1}, vty), "f32")) {
              return ((al_equal(vop, "v.add") || al_equal(vop, "v.mul")) && al_has(bm, al_cat("nn:", key)));
            } else {
              return (al_equal(vop, "v.add") ||
                al_equal(vop, "v.and") ||
                al_equal(vop, "v.or") ||
                al_equal(vop, "v.xor"));
            }
          }();
        }
      );
    }
  );
}

/// Emit vector value directly from a parsed `f32`/`i32`/`i8` value tree `node`, memoizing trace loads by load name in
/// `ms[2]` so multi-store bodies share loads across stores. Returns `(opnd . ms)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_lv_sv_tree(auto node, auto cx, auto env, auto bm, auto lds, auto vty, auto ms, int64_t d) {
  const auto fx = al_at_c<1>(cx);
  if (al_is_null(node) || (d > int64_t{12})) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_lv_vt_inv_node_p(node))) {
    const auto key = al_str(xa_air_opt_lv_vt_inv_key(node));
    if (al_has(bm, key)) {
      return al_cons(al_get(bm, key), ms);
    } else {
      return nullptr;
    }
  } else if (al_eq(al_head(node), al_sym("l"))) {
    const auto lnm = al_nth(int64_t{8}, node);
    if (al_has(al_at_c<2>(ms), lnm)) {
      return al_cons(al_get(al_at_c<2>(ms), lnm), ms);
    } else if (!(al_has(lds, lnm))) {
      return nullptr;
    } else {
      const auto args = xa_air_inst_args(al_tail(al_get(lds, lnm)));
      const auto bo = xa_air_opt_lv_sv_boff(
        al_nth(int64_t{2}, args),
        xa_air_opt_loop_imm(al_nth(int64_t{3}, args)),
        xa_air_opt_loop_imm(al_nth(int64_t{4}, args)),
        env,
        al_at_c<3>(cx),
        ms,
        fx
      );
      const auto vb = xa_air_opt_subst_op(
        xa_air_opt_lv_u_res(al_nth(int64_t{1}, args), al_at_c<3>(cx), int64_t{0}),
        env
      );
      const auto e = xa_air_opt_loop_emit(
        al_tail(bo),
        "lv_vl",
        vty,
        "v.load",
        al_list(al_list(al_sym("imm-type"), vty), vb, al_head(bo)),
        fx
      );
      return al_cons(al_head(e), std::vector<AlVal>{
        al_at_c<0>(al_tail(e)),
        al_at_c<1>(al_tail(e)),
        al_put(al_at_c<2>(al_tail(e)), lnm, al_head(e)),
      });
    }
  } else if (al_eq(al_head(node), al_sym("f")) || al_eq(al_head(node), al_sym("o"))) {
    return xa_air_opt_lv_sv_tree_op(node, cx, env, bm, lds, vty, ms, d);
  } else {
    return nullptr;
  }
}

/// Mutual helper for `'f` and `'o` nodes of `xa-air-opt-lv-sv-tree` (keeps `sv-tree` free of non-tail self-recursion).
// local
[[nodiscard]] AlVal xa_air_opt_lv_sv_tree_op(auto node, auto cx, auto env, auto bm, auto lds, auto vty, auto ms, int64_t d) {
  const auto fx = al_at_c<1>(cx);
  if (al_eq(al_head(node), al_sym("f"))) {
    const auto rx = xa_air_opt_lv_sv_tree(
      al_nth(int64_t{2}, node),
      cx,
      env,
      bm,
      lds,
      vty,
      ms,
      al_fx_add(d, int64_t{1})
    );
    const auto ry = [&]() -> AlVal {
      if (al_truthy(rx)) {
        return xa_air_opt_lv_sv_tree(
          al_nth(int64_t{3}, node),
          cx,
          env,
          bm,
          lds,
          vty,
          al_tail(rx),
          al_fx_add(d, int64_t{1})
        );
      } else {
        return nullptr;
      }
    }();
    const auto rz = [&]() -> AlVal {
      if (al_truthy(ry)) {
        return xa_air_opt_lv_sv_tree(
          al_nth(int64_t{4}, node),
          cx,
          env,
          bm,
          lds,
          vty,
          al_tail(ry),
          al_fx_add(d, int64_t{1})
        );
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(rz)) {
      return xa_air_opt_loop_emit(
        al_tail(rz),
        "lv_vo",
        vty,
        al_nth(int64_t{1}, node),
        al_list(al_head(rx), al_head(ry), al_head(rz)),
        fx
      );
    } else {
      return nullptr;
    }
  } else {
    const auto vop = al_nth(int64_t{1}, node);
    const auto nx = al_nth(int64_t{2}, node);
    const auto ny = al_nth(int64_t{3}, node);
    const auto xkey = al_if(al_truthy(xa_air_opt_lv_vt_inv_node_p(nx)), [&]() { return al_str(xa_air_opt_lv_vt_inv_key(nx)); }, [&]() { return ""; });
    const auto cm = al_and(
      xa_air_opt_lv_vt_inv_node_p(nx),
      [&]() -> AlVal {
        return al_and(
          al_has(bm, "cm"),
          [&]() -> AlVal {
            return al_and(
              al_has(bm, xkey),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  if (al_equal(al_nth(int64_t{1}, vty), "f32")) {
                    return ((al_equal(vop, "v.add") || al_equal(vop, "v.mul")) && al_has(bm, al_cat("nn:", xkey)));
                  } else {
                    return (al_equal(vop, "v.add") ||
                      al_equal(vop, "v.and") ||
                      al_equal(vop, "v.or") ||
                      al_equal(vop, "v.xor"));
                  }
                }();
              }
            );
          }
        );
      }
    );
    const auto r0 = xa_air_opt_lv_sv_tree(
      al_if(al_truthy(cm), [&]() { return ny; }, [&]() { return nx; }),
      cx,
      env,
      bm,
      lds,
      vty,
      ms,
      al_fx_add(d, int64_t{1})
    );
    const auto r1 = [&]() -> AlVal {
      if (al_truthy(r0)) {
        return xa_air_opt_lv_sv_tree(
          al_if(al_truthy(cm), [&]() { return nx; }, [&]() { return ny; }),
          cx,
          env,
          bm,
          lds,
          vty,
          al_tail(r0),
          al_fx_add(d, int64_t{1})
        );
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(r1)) {
      return xa_air_opt_loop_emit(
        al_tail(r1),
        "lv_vo",
        vty,
        vop,
        al_list(al_head(r0), al_head(r1)),
        fx
      );
    } else {
      return nullptr;
    }
  }
}

/// In-body `v.broadcast` of an invariant first operand `a` that is a header parameter or an outside value.
[[nodiscard]] AlVal xa_air_opt_lv_sv_rebc(auto a, auto cx, auto env, auto bm, auto vty, auto ms) {
  const auto fx = al_at_c<1>(cx);
  const auto r = xa_air_opt_lv_u_res(a, al_at_c<3>(cx), int64_t{0});
  const auto nm = al_if(al_truthy(xa_air_opt_licm_var_p(r)), [&]() { return al_nth(int64_t{1}, r); }, [&]() { return ""; });
  const auto site = al_if(al_truthy(xa_air_opt_licm_var_p(r)), [&]() { return xa_air_opt_licm_site(nm, al_at_c<2>(fx), al_at_c<0>(fx)); }, [&]() { return nullptr; });
  const auto inv_ok = (al_is_pair(site) &&
    al_has(bm, al_str(r)) &&
    ((!(al_has(al_at_c<1>(al_at_c<0>(cx)), al_nth(int64_t{0}, site)))) ||
      al_has(al_at_c<6>(cx), nm)));
  if (al_truthy(inv_ok)) {
    return xa_air_opt_loop_emit(
      ms,
      "lv_vr",
      vty,
      "v.broadcast",
      al_list(al_list(al_sym("imm-type"), vty), xa_air_opt_subst_op(r, env)),
      fx
    );
  } else {
    return nullptr;
  }
}

/// Trace items kept by an SLP body from the item list `items` in trace order.
[[nodiscard]] AlVal xa_air_opt_lv_slp_keep(auto items, auto dropped, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    const auto it = al_head(items);
    const auto ins = al_tail(it);
    const auto ds = xa_air_inst_dsts(ins);
    const auto iop = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto fconst = (al_is_pair(ds) &&
      (al_equal(al_nth(int64_t{1}, al_head(ds)), "f64") ||
        al_equal(al_nth(int64_t{1}, al_head(ds)), "f32")) &&
      (al_equal(iop, "l.bitcast") || al_equal(iop, "l.load")));
    const auto ok = (al_eq(al_head(it), al_sym("emit")) &&
      (!al_truthy(fconst)) &&
      (!(al_truthy(xa_air_opt_lv_uses_any_p(xa_air_inst_args(ins), dropped)))));
    if (al_truthy(ok)) {
      return xa_air_opt_lv_slp_keep(al_tail(items), dropped, al_cons(ins, acc));
    } else {
      return xa_air_opt_lv_slp_keep(al_tail(items), xa_air_opt_lv_put_ds(ds, dropped), acc);
    }
  }
}

/// True when an operand list names a variable of the map `m`.
[[nodiscard]] AlVal xa_air_opt_lv_uses_any_p(auto args, auto m) {
  if (al_is_null(args)) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_licm_var_p(al_head(args))) &&
    al_has(m, al_nth(int64_t{1}, al_head(args)))) {
    return true;
  } else {
    return xa_air_opt_lv_uses_any_p(al_tail(args), m);
  }
}

/// The map `m` with every destination name of `ds` added.
[[nodiscard]] AlVal xa_air_opt_lv_put_ds(auto ds, auto m) {
  if (al_is_null(ds)) {
    return m;
  } else {
    return xa_air_opt_lv_put_ds(al_tail(ds), al_put(m, al_nth(int64_t{0}, al_head(ds)), true));
  }
}

/// Materialize and guard one invariant payload of `invs` (`'if32`, `'if32-nz`, `'ii32`, `'ii8`, `'ii8w`, or plain
/// operand): returns `(list scalar-op conds ms nn-p)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_lv_slp_inv_one(auto inv, auto cx, auto ms, auto conds) {
  const auto fx = al_at_c<1>(cx);
  const auto tag = al_if(al_is_pair(inv), [&]() { return al_head(inv); }, [&]() { return nullptr; });
  if (al_eq(tag, al_sym("if32-nz"))) {
    const auto f0 = xa_air_opt_loop_emit(
      ms,
      "lv_nz",
      "f64",
      "l.bitcast",
      al_list(
        al_list(al_sym("imm-type"), "f64"),
        al_list(al_sym("imm-i"), int64_t{-9223372036854775807LL-1})
      ),
      fx
    );
    const auto s32 = xa_air_opt_loop_emit(
      al_tail(f0),
      "lv_nf",
      "f32",
      "l.cvt.f32.f64",
      al_list(al_head(f0)),
      fx
    );
    return al_list(al_head(s32), conds, al_tail(s32), true);
  } else if (al_eq(tag, al_sym("if32"))) {
    const auto ri = xa_air_opt_lv_ev(al_nth(int64_t{1}, inv), cx, nullptr, ms, nullptr, int64_t{0});
    if (al_is_null(ri) || al_truthy(al_nth(int64_t{3}, ri))) {
      return nullptr;
    } else {
      const auto s32 = xa_air_opt_loop_emit(
        al_nth(int64_t{1}, ri),
        "lv_sf",
        "f32",
        "l.cvt.f32.f64",
        al_list(al_nth(int64_t{0}, ri)),
        fx
      );
      const auto sb = xa_air_opt_loop_emit(
        al_tail(s32),
        "lv_sb",
        "f64",
        "l.cvt.f64.f32",
        al_list(al_head(s32)),
        fx
      );
      const auto ceq = xa_air_opt_loop_emit(
        al_tail(sb),
        "lv_se",
        "b1",
        "l.fcmp",
        al_list(al_list(al_sym("imm-sym"), "oeq"), al_head(sb), al_nth(int64_t{0}, ri)),
        fx
      );
      return al_list(al_head(s32), al_cons(al_head(ceq), conds), al_tail(ceq), true);
    }
  } else if (al_eq(tag, al_sym("ii32")) || al_eq(tag, al_sym("ii8")) || al_eq(tag, al_sym("ii8w"))) {
    const auto ri = xa_air_opt_lv_ev(al_nth(int64_t{1}, inv), cx, nullptr, ms, nullptr, int64_t{0});
    if (al_is_null(ri) || al_truthy(al_nth(int64_t{3}, ri))) {
      return nullptr;
    } else {
      const auto tp = al_nth(int64_t{2}, inv);
      const auto tl = [&]() -> AlVal {
        if (al_truthy(tp)) {
          return xa_air_opt_loop_emit(
            al_nth(int64_t{1}, ri),
            "lv_tl",
            "i64",
            "l.and",
            al_list(al_nth(int64_t{0}, ri), al_list(al_sym("imm-i"), int64_t{7})),
            fx
          );
        } else {
          return nullptr;
        }
      }();
      const auto ct = [&]() -> AlVal {
        if (al_truthy(tp)) {
          return xa_air_opt_loop_emit(
            al_tail(tl),
            "lv_tf",
            "b1",
            "l.eq",
            al_list(al_head(tl), al_list(al_sym("imm-i"), int64_t{0})),
            fx
          );
        } else {
          return nullptr;
        }
      }();
      const auto su = [&]() -> AlVal {
        if (al_truthy(tp)) {
          return xa_air_opt_loop_emit(
            al_tail(ct),
            "lv_su",
            "i64",
            "l.sar",
            al_list(al_nth(int64_t{0}, ri), al_list(al_sym("imm-i"), int64_t{3})),
            fx
          );
        } else {
          return al_cons(al_nth(int64_t{0}, ri), al_nth(int64_t{1}, ri));
        }
      }();
      const auto cs0 = al_if(al_truthy(tp), [&]() { return al_cons(al_head(ct), conds); }, [&]() { return conds; });
      if (al_eq(tag, al_sym("ii8w"))) {
        return al_list(al_head(su), cs0, al_tail(su), nullptr);
      } else if (al_eq(tag, al_sym("ii8"))) {
        const auto cu = xa_air_opt_loop_emit(
          al_tail(su),
          "lv_s8",
          "b1",
          "l.ult",
          al_list(al_head(su), al_list(al_sym("imm-i"), int64_t{256})),
          fx
        );
        return al_list(al_head(su), al_cons(al_head(cu), cs0), al_tail(cu), nullptr);
      } else {
        const auto c1 = xa_air_opt_loop_emit(
          al_tail(su),
          "lv_s1",
          "b1",
          "l.ge",
          al_list(al_head(su), al_list(al_sym("imm-i"), int64_t{-2147483648})),
          fx
        );
        const auto c2 = xa_air_opt_loop_emit(
          al_tail(c1),
          "lv_s2",
          "b1",
          "l.le",
          al_list(al_head(su), al_list(al_sym("imm-i"), int64_t{2147483647})),
          fx
        );
        return al_list(
          al_head(su),
          al_cons(al_head(c2), al_cons(al_head(c1), cs0)),
          al_tail(c2),
          nullptr
        );
      }
    }
  } else {
    const auto ri = xa_air_opt_lv_ev(inv, cx, nullptr, ms, nullptr, int64_t{0});
    if (al_is_null(ri) || al_truthy(al_nth(int64_t{3}, ri))) {
      return nullptr;
    } else {
      return al_list(al_nth(int64_t{0}, ri), conds, al_nth(int64_t{1}, ri), nullptr);
    }
  }
}

/// Materialize and guard all invariant leaves `invs` once in D2: returns `(list conds ms scmap bm)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_lv_slp_inv_prep(auto invs, auto cx, auto ms, auto conds, auto scmap, auto bm) {
  if (al_is_null(invs)) {
    return al_list(conds, ms, scmap, bm);
  } else if (al_has(scmap, al_str(al_head(invs)))) {
    return xa_air_opt_lv_slp_inv_prep(al_tail(invs), cx, ms, conds, scmap, bm);
  } else {
    const auto r = xa_air_opt_lv_slp_inv_one(al_head(invs), cx, ms, conds);
    if (al_is_null(r)) {
      return nullptr;
    } else {
      const auto k = al_str(al_head(invs));
      const auto bm1 = al_if(al_truthy(al_nth(int64_t{3}, r)), [&]() { return al_put(bm, al_cat("nn:", k), true); }, [&]() { return bm; });
      return xa_air_opt_lv_slp_inv_prep(
        al_tail(invs),
        cx,
        al_nth(int64_t{2}, r),
        al_nth(int64_t{1}, r),
        al_put(scmap, k, al_nth(int64_t{0}, r)),
        bm1
      );
    }
  }
}

/// Broadcast each pre-materialized invariant of `invs` (looked up in `scmap`) at vector type `vty`: returns `(ms . bm)`.
/// Under `ibc` (high-degree `f64` polynomials with > 6 invariants when `cm` is off), rematerializable constants go in-body.
// local
[[nodiscard]] AlVal xa_air_opt_lv_slp_bcast(auto invs, auto scmap, auto vty, auto ms, auto bm, auto fx) {
  if (al_is_null(invs)) {
    return al_cons(ms, bm);
  } else if (al_has(bm, al_str(al_head(invs))) || al_has(bm, al_cat("kc:", al_str(al_head(invs))))) {
    return xa_air_opt_lv_slp_bcast(al_tail(invs), scmap, vty, ms, bm, fx);
  } else {
    const auto k = al_str(al_head(invs));
    const auto kc = al_if((al_has(bm, "ibc") && al_equal(al_nth(int64_t{1}, vty), "f64")), [&]() { return xa_air_opt_lv_kc_info(al_head(invs), fx); }, [&]() { return nullptr; });
    if (!al_is_null(kc)) {
      return xa_air_opt_lv_slp_bcast(
        al_tail(invs),
        scmap,
        vty,
        ms,
        al_put(bm, al_cat("kc:", k), kc),
        fx
      );
    } else {
      const auto vb = xa_air_opt_loop_emit(
        ms,
        "lv_vs",
        vty,
        "v.broadcast",
        al_list(al_list(al_sym("imm-type"), vty), al_get(scmap, k)),
        fx
      );
      return xa_air_opt_lv_slp_bcast(
        al_tail(invs),
        scmap,
        vty,
        al_tail(vb),
        al_put(al_put(bm, k, al_head(vb)), al_cat("bc:", al_nth(int64_t{1}, al_head(vb))), true),
        fx
      );
    }
  }
}

/// Evaluate one byte offset `idx * sc + off` at entry IV `x0`: returns `(list opnd ms flags)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_lv_noov_off(auto idx, int64_t sc, int64_t off, auto cx, auto x0, auto ms, auto flags) {
  const auto ri = xa_air_opt_lv_ev(idx, cx, x0, ms, flags, int64_t{0});
  if (al_is_null(ri)) {
    return nullptr;
  } else {
    const auto fx = al_at_c<1>(cx);
    const auto sh = [&]() -> AlVal {
      if (sc == int64_t{8}) {
        return xa_air_opt_loop_emit(
          al_nth(int64_t{1}, ri),
          "lv_ns",
          "i64",
          "l.shl",
          al_list(al_nth(int64_t{0}, ri), al_list(al_sym("imm-i"), int64_t{3})),
          fx
        );
      } else if (sc == int64_t{4}) {
        return xa_air_opt_loop_emit(
          al_nth(int64_t{1}, ri),
          "lv_ns",
          "i64",
          "l.shl",
          al_list(al_nth(int64_t{0}, ri), al_list(al_sym("imm-i"), int64_t{2})),
          fx
        );
      } else {
        return al_cons(al_nth(int64_t{0}, ri), al_nth(int64_t{1}, ri));
      }
    }();
    const auto ad = xa_air_opt_loop_emit(
      al_tail(sh),
      "lv_no",
      "i64",
      "l.add",
      al_list(al_head(sh), al_list(al_sym("imm-i"), off)),
      fx
    );
    return al_list(al_head(ad), al_tail(ad), al_nth(int64_t{2}, ri));
  }
}

/// Emit one same-vector non-overlap guard `('noov d-idx d-sc d-off l-idx l-sc l-off wbytes lbef)` at `x0`: `(conds . ms)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_lv_noov_chk(auto rec, auto cx, auto x0, auto ms, auto conds) {
  const auto fx = al_at_c<1>(cx);
  const auto rd = xa_air_opt_lv_noov_off(
    al_nth(int64_t{1}, rec),
    al_nth(int64_t{2}, rec),
    al_nth(int64_t{3}, rec),
    cx,
    x0,
    ms,
    nullptr
  );
  const auto rl = [&]() -> AlVal {
    if (al_is_null(rd)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_noov_off(
        al_nth(int64_t{4}, rec),
        al_nth(int64_t{5}, rec),
        al_nth(int64_t{6}, rec),
        cx,
        x0,
        al_nth(int64_t{1}, rd),
        al_nth(int64_t{2}, rd)
      );
    }
  }();
  if (al_is_null(rl)) {
    return nullptr;
  } else {
    const auto nf = xa_air_opt_lv_u_noflags(al_nth(int64_t{2}, rl), al_nth(int64_t{1}, rl), fx, conds);
    const auto df = xa_air_opt_loop_emit(
      al_tail(nf),
      "lv_nd",
      "i64",
      "l.sub",
      al_list(al_nth(int64_t{0}, rd), al_nth(int64_t{0}, rl)),
      fx
    );
    const auto wb = al_nth(int64_t{7}, rec);
    const auto ok = [&]() -> AlVal {
      if (al_truthy(al_nth(int64_t{8}, rec))) {
        const auto dm = xa_air_opt_loop_emit(
          al_tail(df),
          "lv_nm",
          "i64",
          "l.sub",
          al_list(al_head(df), al_list(al_sym("imm-i"), int64_t{1})),
          fx
        );
        return xa_air_opt_loop_emit(
          al_tail(dm),
          "lv_nk",
          "b1",
          "l.uge",
          al_list(al_head(dm), al_list(al_sym("imm-i"), al_fx_sub(wb, int64_t{1}))),
          fx
        );
      } else {
        return xa_air_opt_loop_emit(
          al_tail(df),
          "lv_nk",
          "b1",
          "l.uge",
          al_list(al_head(df), al_list(al_sym("imm-i"), wb)),
          fx
        );
      }
    }();
    return al_cons(al_cons(al_head(ok), al_head(nf)), al_tail(ok));
  }
}

/// SLP dispatch extras after the hoisted checks: vector disjointness / `'noov` offset guards for `pairs`, guarded
/// materialization + optional `v.broadcast` (`vty` non-nil) per invariant leaf of `invs`, and NaN tests for `nn`.
[[nodiscard]] AlVal xa_air_opt_lv_slp_pre(auto pairs, auto invs, auto nn, auto cx, auto vty, auto x0, auto ms, auto conds, auto bm) {
  const auto fx = al_at_c<1>(cx);
  if (al_is_pair(pairs) &&
    al_is_pair(al_head(pairs)) &&
    al_eq(al_head(al_head(pairs)), al_sym("noov"))) {
    const auto nv = xa_air_opt_lv_noov_chk(al_head(pairs), cx, x0, ms, conds);
    if (al_is_null(nv)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_slp_pre(
        al_tail(pairs),
        invs,
        nn,
        cx,
        vty,
        x0,
        al_tail(nv),
        al_head(nv),
        bm
      );
    }
  } else if (al_is_pair(pairs)) {
    const auto rd = xa_air_opt_lv_ev(al_head(al_head(pairs)), cx, nullptr, ms, nullptr, int64_t{0});
    const auto rs = [&]() -> AlVal {
      if (al_is_null(rd) || al_truthy(al_nth(int64_t{3}, rd))) {
        return nullptr;
      } else {
        return xa_air_opt_lv_ev(
          al_tail(al_head(pairs)),
          cx,
          nullptr,
          al_nth(int64_t{1}, rd),
          nullptr,
          int64_t{0}
        );
      }
    }();
    const auto db = [&]() -> AlVal {
      if (al_is_null(rs) || al_truthy(al_nth(int64_t{3}, rs))) {
        return nullptr;
      } else {
        return xa_air_opt_loop_emit(
          al_nth(int64_t{1}, rs),
          "lv_db",
          "i64",
          "l.val.bits",
          al_list(al_nth(int64_t{0}, rd)),
          fx
        );
      }
    }();
    const auto sb = [&]() -> AlVal {
      if (al_is_null(db)) {
        return nullptr;
      } else {
        return xa_air_opt_loop_emit(
          al_tail(db),
          "lv_sb",
          "i64",
          "l.val.bits",
          al_list(al_nth(int64_t{0}, rs)),
          fx
        );
      }
    }();
    const auto ne = [&]() -> AlVal {
      if (al_is_null(sb)) {
        return nullptr;
      } else {
        return xa_air_opt_loop_emit(
          al_tail(sb),
          "lv_dj",
          "b1",
          "l.ne",
          al_list(al_head(db), al_head(sb)),
          fx
        );
      }
    }();
    if (al_is_null(ne)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_slp_pre(
        al_tail(pairs),
        invs,
        nn,
        cx,
        vty,
        x0,
        al_tail(ne),
        al_cons(al_head(ne), conds),
        bm
      );
    }
  } else {
    const auto ip = xa_air_opt_lv_slp_inv_prep(invs, cx, ms, conds, AlMap{}, bm);
    if (al_is_null(ip)) {
      return nullptr;
    } else {
      const auto bc = [&]() -> AlVal {
        if (al_is_null(vty)) {
          return al_cons(al_nth(int64_t{1}, ip), al_nth(int64_t{3}, ip));
        } else {
          return xa_air_opt_lv_slp_bcast(
            invs,
            al_nth(int64_t{2}, ip),
            vty,
            al_nth(int64_t{1}, ip),
            al_nth(int64_t{3}, ip),
            fx
          );
        }
      }();
      const auto sn = xa_air_opt_lv_slp_nn(nn, invs, cx, al_head(bc), al_nth(int64_t{0}, ip), al_tail(bc));
      return al_list(
        al_nth(int64_t{0}, sn),
        al_nth(int64_t{1}, sn),
        al_nth(int64_t{2}, sn),
        al_nth(int64_t{2}, ip)
      );
    }
  }
}

/// Sub-group vector values (sub-group index k from 0, w = the lane count of `vty`) of every lane group of the plan.
[[nodiscard]] AlVal xa_air_opt_lv_slp_groups(auto plan, int64_t k, auto cx, auto env, auto bm, auto lds, auto vty, auto ms, auto acc) {
  const auto r = xa_air_opt_lv_slp_gk(
    al_at_c<2>(plan),
    k,
    cx,
    env,
    bm,
    lds,
    vty,
    std::vector<AlVal>{al_at_c<0>(ms), al_at_c<1>(ms), AlMap{}},
    acc,
    nullptr
  );
  if (al_is_null(r)) {
    return nullptr;
  } else if (al_truthy(al_nth(int64_t{2}, r))) {
    return xa_air_opt_lv_slp_groups(
      plan,
      al_fx_add(k, int64_t{1}),
      cx,
      env,
      bm,
      lds,
      vty,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r)
    );
  } else {
    return xa_air_opt_lv_slp_stores(
      al_reverse(al_nth(int64_t{1}, r)),
      cx,
      env,
      vty,
      al_nth(int64_t{0}, r)
    );
  }
}

/// Sub-group k of each lane group of `gs`: its vector value (xa-air-opt-lv-sv for 8-byte lanes, xa-air-opt-lv-sv-tree
/// for sub-64-bit lanes), stored at once for an early group or queued in `acc`. Returns (list ms acc any) or nil.
[[nodiscard]] AlVal xa_air_opt_lv_slp_gk(auto gs, int64_t k, auto cx, auto env, auto bm, auto lds, auto vty, auto ms, auto acc, auto any) {
  const auto w = al_nth(int64_t{2}, vty);
  const auto ety = al_nth(int64_t{1}, vty);
  if (al_is_null(gs)) {
    return al_list(ms, acc, any);
  } else if (al_fx_mul(k, w) >= al_at_c<0>(al_head(gs))) {
    return xa_air_opt_lv_slp_gk(al_tail(gs), k, cx, env, bm, lds, vty, ms, acc, any);
  } else {
    const auto e = al_get(al_at_c<1>(al_head(gs)), al_fx_mul(k, w));
    const auto a = xa_air_opt_lv_u_res(al_nth(int64_t{8}, e), al_at_c<3>(cx), int64_t{0});
    const auto fx = al_at_c<1>(cx);
    const auto v = [&]() -> AlVal {
      if (al_equal(ety, "f32") || al_equal(ety, "i32") || al_equal(ety, "i8")) {
        return xa_air_opt_lv_sv_tree(
          xa_air_opt_lv_vt(a, cx, ety, lds, int64_t{0}),
          cx,
          env,
          bm,
          lds,
          vty,
          ms,
          int64_t{0}
        );
      } else if (al_equal(xa_air_opt_loop_def_op(a, fx), "l.fmsub")) {
        return xa_air_opt_lv_sv_fmsub(
          xa_air_opt_loop_def_args(a, fx),
          cx,
          env,
          bm,
          lds,
          vty,
          ms,
          nullptr
        );
      } else {
        return xa_air_opt_lv_sv(a, cx, env, bm, lds, vty, ms, int64_t{0});
      }
    }();
    if (al_is_null(v)) {
      return nullptr;
    } else if (al_truthy(al_at_c<7>(al_head(gs)))) {
      return xa_air_opt_lv_slp_gk(
        al_tail(gs),
        k,
        cx,
        env,
        bm,
        lds,
        vty,
        xa_air_opt_lv_slp_stores(al_list(al_cons(e, al_head(v))), cx, env, vty, al_tail(v)),
        acc,
        true
      );
    } else {
      return xa_air_opt_lv_slp_gk(
        al_tail(gs),
        k,
        cx,
        env,
        bm,
        lds,
        vty,
        al_tail(v),
        al_cons(al_cons(e, al_head(v)), acc),
        true
      );
    }
  }
}

/// Emits the `v.store` of each (store-entry . vector) pair at its first lane's byte offset: returns ms.
[[nodiscard]] AlVal xa_air_opt_lv_slp_stores(auto evs, auto cx, auto env, auto vty, auto ms) {
  if (al_is_null(evs)) {
    return ms;
  } else {
    const auto e = al_head(al_head(evs));
    const auto args = xa_air_inst_args(al_nth(int64_t{1}, e));
    const auto bo = xa_air_opt_lv_sv_boff(
      al_nth(int64_t{2}, args),
      al_nth(int64_t{6}, e),
      al_nth(int64_t{7}, e),
      env,
      al_at_c<3>(cx),
      ms,
      al_at_c<1>(cx)
    );
    const auto db = xa_air_opt_subst_op(
      xa_air_opt_lv_u_res(al_nth(int64_t{1}, args), al_at_c<3>(cx), int64_t{0}),
      env
    );
    const auto v = al_tail(al_head(evs));
    const auto m1 = al_tail(bo);
    const auto m2 = [&]() -> AlVal {
      if (al_eq(al_head(v), al_sym("fmsub"))) {
        return xa_air_opt_lv_fmsub_stores(
          al_tail(v),
          db,
          al_head(bo),
          vty,
          int64_t{0},
          m1,
          al_at_c<1>(cx)
        );
      } else {
        const auto si = xa_air_mk_inst(
          nullptr,
          "v.store",
          al_list(al_list(al_sym("imm-type"), vty), db, al_head(bo), v),
          nullptr,
          nullptr,
          nullptr
        );
        return std::vector<AlVal>{al_cons(si, al_at_c<0>(m1)), al_at_c<1>(m1), al_at_c<2>(m1)};
      }
    }();
    return xa_air_opt_lv_slp_stores(al_tail(evs), cx, env, vty, m2);
  }
}

/// Constant addend (y . c) of a trace instruction `(l.add y (i c))`, `(l.add (i c) y)` or `(l.sub y (i c))` with an
/// `i64` result and |c| < 2^20, or nil.
[[nodiscard]] AlVal xa_air_opt_lv_u_addk(auto ins) {
  const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  const auto ds = xa_air_inst_dsts(ins);
  const auto c1 = al_if((xa_list_len(args) == int64_t{2}), [&]() { return xa_air_opt_loop_imm(al_nth(int64_t{1}, args)); }, [&]() { return nullptr; });
  const auto c0 = al_if((xa_list_len(args) == int64_t{2}), [&]() { return xa_air_opt_loop_imm(al_nth(int64_t{0}, args)); }, [&]() { return nullptr; });
  const auto r = [&]() -> AlVal {
    if (!(al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_equal(al_nth(int64_t{1}, al_head(ds)), "i64"))) {
      return nullptr;
    } else if (al_equal(op, "l.add") &&
      al_is_int(c1) &&
      al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, args)))) {
      return al_cons(al_nth(int64_t{0}, args), c1);
    } else if (al_equal(op, "l.add") &&
      al_is_int(c0) &&
      al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{1}, args)))) {
      return al_cons(al_nth(int64_t{1}, args), c0);
    } else if (al_equal(op, "l.sub") &&
      al_is_int(c1) &&
      al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, args)))) {
      return al_cons(al_nth(int64_t{0}, args), al_fx_sub(int64_t{0}, c1));
    } else {
      return nullptr;
    }
  }();
  if (al_is_pair(r) && (al_tail(r) < int64_t{1048576}) && (al_tail(r) > int64_t{-1048576})) {
    return r;
  } else {
    return nullptr;
  }
}

/// Index operand `idx` and displacement `off` of an access with scale `sc` after folding the constant addends.
[[nodiscard]] AlVal xa_air_opt_lv_u_fold_idx(auto idx, int64_t sc, int64_t off, auto adds, int64_t d) {
  const auto a = al_if((al_truthy(xa_air_opt_licm_var_p(idx)) && (d < int64_t{4})), [&]() { return al_get(adds, al_nth(int64_t{1}, idx)); }, [&]() { return nullptr; });
  if (al_is_pair(a) &&
    (al_fx_add(off, al_fx_mul(sc, al_tail(a))) < int64_t{1073741824}) &&
    (al_fx_add(off, al_fx_mul(sc, al_tail(a))) > int64_t{-1073741824})) {
    return xa_air_opt_lv_u_fold_idx(
      al_head(a),
      sc,
      al_fx_add(off, al_fx_mul(sc, al_tail(a))),
      adds,
      al_fx_add(d, int64_t{1})
    );
  } else {
    return al_cons(idx, off);
  }
}

/// Instructions of the reversed trace item list `items` in trace order, every `l.loadx`/`l.storex` index's constant
/// addends folded into its displacement (xa-air-opt-lv-u-fold-idx).
[[nodiscard]] AlVal xa_air_opt_lv_u_items(auto items, [[maybe_unused]] auto acc) {
  return xa_air_opt_lv_u_fold(al_reverse(items), AlMap{}, nullptr);
}

/// Forward fold loop of xa-air-opt-lv-u-items over trace items `its` in order: returns the instruction list.
[[nodiscard]] AlVal xa_air_opt_lv_u_fold(auto its, auto adds, auto acc) {
  if (al_is_null(its)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_tail(al_head(its));
    const auto args = xa_air_inst_args(ins);
    const auto ak = xa_air_opt_lv_u_addk(ins);
    const auto sc = al_if((xa_list_len(args) >= int64_t{5}), [&]() { return xa_air_opt_loop_imm(al_nth(int64_t{3}, args)); }, [&]() { return nullptr; });
    const auto off = al_if((xa_list_len(args) >= int64_t{5}), [&]() { return xa_air_opt_loop_imm(al_nth(int64_t{4}, args)); }, [&]() { return nullptr; });
    const auto mem = ((al_eq(al_head(al_head(its)), al_sym("ld")) || al_eq(al_head(al_head(its)), al_sym("st"))) &&
      al_is_int(sc) &&
      al_is_int(off));
    const auto fo = al_if(al_truthy(mem), [&]() { return xa_air_opt_lv_u_fold_idx(al_nth(int64_t{2}, args), sc, off, adds, int64_t{0}); }, [&]() { return nullptr; });
    const auto ni = [&]() -> AlVal {
      if (al_truthy(mem) && (!(al_equal(al_tail(fo), off)))) {
        return xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          xa_air_inst_op(ins),
          xa_air_opt_lv_set_nth(
            xa_air_opt_lv_set_nth(args, int64_t{2}, al_head(fo), int64_t{0}, nullptr),
            int64_t{4},
            al_list(al_sym("imm-i"), al_tail(fo)),
            int64_t{0},
            nullptr
          ),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
      } else {
        return ins;
      }
    }();
    return xa_air_opt_lv_u_fold(
      al_tail(its),
      al_if(al_is_null(ak), [&]() { return adds; }, [&]() { return al_put(adds, al_nth(int64_t{0}, al_head(xa_air_inst_dsts(ins))), ak); }),
      al_cons(ni, acc)
    );
  }
}

/// Vector-loop body block.
[[nodiscard]] AlVal xa_air_opt_lv_u_body(auto vb_nm, auto vh, auto wc, auto plan, auto cx, auto bm, auto iv, int64_t w) {
  const auto fx = al_at_c<1>(cx);
  const auto ms = [&]() -> AlVal {
    if (al_is_null(plan)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_slp_groups(
        plan,
        int64_t{0},
        cx,
        al_at_c<0>(wc),
        bm,
        al_at_c<3>(wc),
        al_list(al_sym("vec"), al_at_c<0>(plan), w),
        std::vector<AlVal>{
          xa_air_opt_lv_slp_keep(al_reverse(al_at_c<2>(wc)), AlMap{}, nullptr),
          al_at_c<6>(wc),
          AlMap{},
        },
        nullptr
      );
    }
  }();
  const auto sv = ((!al_is_null(ms)) &&
    (al_eq(al_at_c<5>(plan), al_sym("s")) || al_eq(al_at_c<5>(plan), al_sym("s2"))));
  const auto in = al_if(al_truthy(sv), [&]() { return xa_air_opt_lv_step_iv(al_nth(int64_t{4}, vh), iv, al_at_c<1>(plan), ms, fx); }, [&]() { return nullptr; });
  const auto ms2 = al_if(al_truthy(sv), [&]() { return al_tail(in); }, [&]() { return ms; });
  const auto args = [&]() -> AlVal {
    if (al_truthy(sv)) {
      return xa_air_opt_lv_set_nth(
        al_nth(int64_t{2}, vh),
        al_at_c<0>(iv),
        al_head(in),
        int64_t{0},
        nullptr
      );
    } else {
      return al_at_c<9>(wc);
    }
  }();
  const auto term = xa_air_opt_loop_jump(al_list(al_sym("blk-ref"), al_nth(int64_t{1}, vh), args));
  if (al_is_null(plan)) {
    return al_cons(xa_air_mk_blk(
      int64_t{-1},
      vb_nm,
      nullptr,
      xa_air_list_to_vec(xa_air_opt_lv_u_items(al_at_c<2>(wc), nullptr)),
      term,
      nullptr
    ), al_at_c<6>(wc));
  } else if (al_is_null(ms2)) {
    return nullptr;
  } else {
    return al_cons(xa_air_mk_blk(
      int64_t{-1},
      vb_nm,
      nullptr,
      xa_air_list_to_vec(xa_air_opt_lv_u_sink(al_reverse(al_at_c<0>(ms2)), args)),
      term,
      nullptr
    ), al_at_c<1>(ms2));
  }
}

/// SLP body instructions `insts` (in order) with every pure integer instruction whose results only the latch jump.
[[nodiscard]] AlVal xa_air_opt_lv_u_sink(auto insts, auto jargs) {
  const auto lat = xa_air_opt_lv_u_sink_scan(
    al_reverse(insts),
    xa_air_opt_lv_u_sink_names(jargs, AlMap{}),
    AlMap{},
    AlMap{}
  );
  if (al_len(lat) == int64_t{0}) {
    return insts;
  } else {
    return al_append(xa_air_opt_lv_u_sink_pick(insts, lat, nullptr, nullptr), xa_air_opt_lv_u_sink_pick(insts, lat, true, nullptr));
  }
}

/// The map `m` with the variable names among operands `as` added.
[[nodiscard]] AlVal xa_air_opt_lv_u_sink_names(auto as, auto m) {
  if (al_is_null(as)) {
    return m;
  } else if (al_truthy(xa_air_opt_licm_var_p(al_head(as)))) {
    return xa_air_opt_lv_u_sink_names(
      al_tail(as),
      al_put(m, al_nth(int64_t{1}, al_head(as)), true)
    );
  } else {
    return xa_air_opt_lv_u_sink_names(al_tail(as), m);
  }
}

/// Backward scan of xa-air-opt-lv-u-sink over the reversed instructions `rv`: `luse` holds the names the latch jump or
/// a latch-only instruction reads, `nuse` the names any other instruction reads.
[[nodiscard]] AlVal xa_air_opt_lv_u_sink_scan(auto rv, auto luse, auto nuse, auto lat) {
  if (al_is_null(rv)) {
    return lat;
  } else {
    const auto ins = al_head(rv);
    const auto ds = xa_air_inst_dsts(ins);
    const auto nm = al_if(al_is_pair(ds), [&]() { return al_nth(int64_t{0}, al_head(ds)); }, [&]() { return nullptr; });
    const auto ok = al_and(
      al_is_str(nm),
      [&]() -> AlVal {
        return al_and(
          al_is_null(al_tail(ds)),
          [&]() -> AlVal {
            return al_and(
              al_has(luse, nm),
              [&]() -> AlVal {
                return al_and(
                  (!(al_has(nuse, nm))),
                  [&]() -> AlVal {
                    return xa_air_opt_lv_u_sink_op_p(xa_air_opt_licm_opstr(xa_air_inst_op(ins)));
                  }
                );
              }
            );
          }
        );
      }
    );
    if (al_truthy(ok)) {
      return xa_air_opt_lv_u_sink_scan(
        al_tail(rv),
        xa_air_opt_lv_u_sink_names(xa_air_inst_args(ins), luse),
        nuse,
        al_put(lat, nm, true)
      );
    } else {
      return xa_air_opt_lv_u_sink_scan(
        al_tail(rv),
        luse,
        xa_air_opt_lv_u_sink_names(xa_air_inst_args(ins), nuse),
        lat
      );
    }
  }
}

/// True for the pure, trap-free integer ops an SLP body may move toward its latch.
[[nodiscard]] AlVal xa_air_opt_lv_u_sink_op_p(auto op) {
  return (al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.shl") ||
    al_equal(op, "l.sar") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.fix.word") ||
    al_equal(op, "l.val.bits"));
}

/// Instructions of `insts` in order whose first destination is (`moved` true) or is not (`moved` nil) in `lat`.
[[nodiscard]] AlVal xa_air_opt_lv_u_sink_pick(auto insts, auto lat, auto moved, auto acc) {
  if (al_is_null(insts)) {
    return al_reverse(acc);
  } else {
    const auto ds = xa_air_inst_dsts(al_head(insts));
    const auto in_p = (al_is_pair(ds) && al_has(lat, al_nth(int64_t{0}, al_head(ds))));
    return xa_air_opt_lv_u_sink_pick(
      al_tail(insts),
      lat,
      moved,
      al_if(al_eq(al_if(al_truthy(in_p), [&]() { return true; }, [&]() { return nullptr; }), moved), [&]() { return al_cons(al_head(insts), acc); }, [&]() { return acc; })
    );
  }
}

/// First dispatch stage of a trace or SLP rewrite.
[[nodiscard]] AlVal xa_air_opt_lv_u_d1(auto iv, auto dk, auto cx, auto fx, int64_t m) {
  const auto b0 = xa_air_opt_loop_b0(iv, dk, xa_air_opt_loop_ms(al_at_c<3>(dk)), fx);
  const auto rl = xa_air_opt_lv_ev(al_at_c<4>(iv), cx, nullptr, al_tail(b0), nullptr, int64_t{0});
  const auto xl = [&]() -> AlVal {
    if (al_is_null(rl) || al_truthy(al_nth(int64_t{3}, rl))) {
      return nullptr;
    } else {
      return xa_air_opt_loop_emit2(
        al_nth(int64_t{1}, rl),
        "lv_xl",
        "i64",
        "lv_xo",
        "b1",
        "l.sub.ovf",
        al_list(al_nth(int64_t{0}, rl), al_list(al_sym("imm-i"), al_at_c<12>(iv))),
        fx
      );
    }
  }();
  const auto xm = [&]() -> AlVal {
    if (al_is_null(xl)) {
      return nullptr;
    } else {
      return xa_air_opt_loop_emit2(
        al_nth(int64_t{2}, xl),
        "lv_xm",
        "i64",
        "lv_xo",
        "b1",
        "l.sub.ovf",
        al_list(
          al_nth(int64_t{0}, xl),
          al_list(al_sym("imm-i"), al_fx_mul(al_fx_sub(m, int64_t{1}), al_at_c<12>(iv)))
        ),
        fx
      );
    }
  }();
  if (al_is_null(xm)) {
    return nullptr;
  } else {
    const auto nf = xa_air_opt_lv_u_noflags(
      al_list(al_nth(int64_t{1}, xl), al_nth(int64_t{1}, xm)),
      al_nth(int64_t{2}, xm),
      fx,
      nullptr
    );
    const auto c1 = xa_air_opt_loop_emit(
      al_tail(nf),
      "lv_x1",
      "b1",
      "l.le",
      al_list(al_head(b0), al_nth(int64_t{0}, xm)),
      fx
    );
    const auto a1 = xa_air_opt_loop_all(al_list(al_head(al_head(nf)), al_head(c1)), al_tail(c1), fx);
    return al_list(
      al_head(b0),
      al_nth(int64_t{0}, xl),
      al_head(a1),
      al_tail(a1),
      al_nth(int64_t{0}, xm)
    );
  }
}

/// Adds (name . entry-operand) for the vector operand of trace access `ins` to `acc` (deduplicated) when it resolves.
[[nodiscard]] AlVal xa_air_opt_lv_u_route(auto ins, auto cx, auto hps, auto dps, auto acc) {
  const auto fx = al_at_c<1>(cx);
  const auto v = xa_air_opt_lv_u_res(
    al_nth(int64_t{1}, xa_air_inst_args(ins)),
    al_at_c<3>(cx),
    int64_t{0}
  );
  const auto nm = al_if(al_truthy(xa_air_opt_licm_var_p(v)), [&]() { return al_nth(int64_t{1}, v); }, [&]() { return ""; });
  const auto site = al_if(al_truthy(xa_air_opt_licm_var_p(v)), [&]() { return xa_air_opt_licm_site(nm, al_at_c<2>(fx), al_at_c<0>(fx)); }, [&]() { return nullptr; });
  const auto j = xa_air_opt_loop_param_idx(hps, nm, int64_t{0});
  const auto op = [&]() -> AlVal {
    if (al_is_null(site) ||
      al_has(acc, nm) ||
      (!(al_equal(xa_air_opt_licm_type_of(nm, al_at_c<2>(fx)), "val")))) {
      return nullptr;
    } else if (!(al_has(al_at_c<1>(al_at_c<0>(cx)), al_nth(int64_t{0}, site)))) {
      return v;
    } else if ((j >= int64_t{0}) && al_has(al_at_c<6>(cx), nm)) {
      return al_nth(j, dps);
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(op)) {
    return acc;
  } else {
    return al_put(acc, nm, op);
  }
}

/// Map name -> entry operand of the outside or hot-invariant `val` vectors the trace's loads (keys `ks` of `lds`) and
/// stores (`sts`) address (for xa-air-opt-lv-u-rsel).
[[nodiscard]] AlVal xa_air_opt_lv_u_routes(auto ks, auto lds, auto sts, auto cx, auto hps, auto dps, auto acc) {
  if (al_is_pair(ks)) {
    return xa_air_opt_lv_u_routes(
      al_tail(ks),
      lds,
      sts,
      cx,
      hps,
      dps,
      xa_air_opt_lv_u_route(al_tail(al_get(lds, al_head(ks))), cx, hps, dps, acc)
    );
  } else if (al_is_pair(sts)) {
    return xa_air_opt_lv_u_routes(
      nullptr,
      lds,
      al_tail(sts),
      cx,
      hps,
      dps,
      xa_air_opt_lv_u_route(al_tail(al_head(sts)), cx, hps, dps, acc)
    );
  } else {
    return acc;
  }
}

/// Rebinds every routed vector (names `ns` of map `rm`) in the dispatch block as `(l.select c v v)`.
[[nodiscard]] AlVal xa_air_opt_lv_u_rsel(auto ns, auto rm, auto c, auto hps, auto ms, auto fx, auto env, auto args) {
  if (al_is_null(ns)) {
    return al_list(env, args, ms);
  } else {
    const auto e = xa_air_opt_loop_emit(
      ms,
      "lv_rb",
      "val",
      "l.select",
      al_list(c, al_get(rm, al_head(ns)), al_get(rm, al_head(ns))),
      fx
    );
    const auto j = xa_air_opt_loop_param_idx(hps, al_head(ns), int64_t{0});
    return xa_air_opt_lv_u_rsel(
      al_tail(ns),
      rm,
      c,
      hps,
      al_tail(e),
      fx,
      al_if((j >= int64_t{0}), [&]() { return env; }, [&]() { return al_put(env, al_head(ns), al_head(e)); }),
      al_if((j >= int64_t{0}), [&]() { return xa_air_opt_lv_set_nth(args, j, al_head(e), int64_t{0}, nullptr); }, [&]() { return args; })
    );
  }
}

/// Environment `env` extended with the entries `ks` of map `m`.
[[nodiscard]] AlVal xa_air_opt_lv_u_env_plus_(auto ks, auto m, auto env) {
  if (al_is_null(ks)) {
    return env;
  } else {
    return xa_air_opt_lv_u_env_plus_(
      al_tail(ks),
      m,
      al_put(env, al_head(ks), al_get(m, al_head(ks)))
    );
  }
}

/// Shared dispatch prefix of a trace or SLP rewrite: stage D1 (xa-air-opt-lv-u-d1, at least `m` vector iterations) and
/// the trace checks hoisted into D2 over IV bits [X0, XL + span]. Returns (list d1 hb), hb = (conds . ms), or nil.
[[nodiscard]] AlVal xa_air_opt_lv_u_pfx(auto fx, auto iv, auto dk, auto cx, auto wa, auto slp_p, int64_t m) {
  const auto d1 = xa_air_opt_lv_u_d1(iv, dk, cx, fx, m);
  const auto ms1 = al_if(al_is_null(d1), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{3}, d1); });
  const auto xs = [&]() -> AlVal {
    if (al_is_null(d1)) {
      return nullptr;
    } else if (al_at_c<13>(iv) == int64_t{0}) {
      return al_cons(al_nth(int64_t{1}, d1), std::vector<AlVal>{nullptr, al_at_c<1>(ms1), al_at_c<2>(ms1)});
    } else {
      return xa_air_opt_loop_emit(
        std::vector<AlVal>{nullptr, al_at_c<1>(ms1), al_at_c<2>(ms1)},
        "lv_xs",
        "i64",
        "l.add",
        al_list(al_nth(int64_t{1}, d1), al_list(al_sym("imm-i"), al_at_c<13>(iv))),
        fx
      );
    }
  }();
  const auto hb = [&]() -> AlVal {
    if (al_is_null(xs)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_u_hoist(
        al_at_c<5>(wa),
        cx,
        al_nth(int64_t{0}, d1),
        al_head(xs),
        al_tail(xs),
        al_at_c<3>(wa),
        slp_p
      );
    }
  }();
  if (al_is_null(hb)) {
    return nullptr;
  } else {
    return al_list(d1, hb);
  }
}

/// D2 tail shared by the single- and dual-width builds over the D2 conditions `conds` and state `ms`.
[[nodiscard]] AlVal xa_air_opt_lv_u_d2(auto fx, auto lp, auto dk, auto cx, auto wa, auto conds, auto ms, auto c1) {
  const auto a2 = al_if(al_is_null(conds), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_all(conds, ms, fx); });
  const auto ms2a = al_if(al_is_null(a2), [&]() { return ms; }, [&]() { return al_tail(a2); });
  const auto hps = xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp)));
  const auto dps = xa_air_opt_loop_param_vars(al_at_c<1>(dk), nullptr);
  const auto rm = xa_air_opt_lv_u_routes(
    al_map_keys(al_at_c<3>(wa)),
    al_at_c<3>(wa),
    al_at_c<4>(wa),
    cx,
    hps,
    dps,
    AlMap{}
  );
  return al_list(
    a2,
    xa_air_opt_lv_u_rsel(
      al_map_keys(rm),
      rm,
      al_if(al_is_null(a2), [&]() { return c1; }, [&]() { return al_head(a2); }),
      hps,
      ms2a,
      fx,
      AlMap{},
      dps
    ),
    dps
  );
}

/// Builds and assembles a trace or SLP rewrite.
[[nodiscard]] AlVal xa_air_opt_lv_u_build(auto fn, auto fx, auto lp, auto iv, auto dk, auto cx, auto plan, auto wa, auto cm) {
  const auto w128 = al_if(al_is_null(plan), [&]() { return int64_t{2}; }, [&]() { return xa_air_opt_lv_vf(al_at_c<0>(plan)); });
  const auto pf = xa_air_opt_lv_u_pfx(
    fx,
    iv,
    dk,
    cx,
    wa,
    (!al_is_null(plan)),
    [&]() -> AlVal {
      if (al_is_null(plan)) {
        return int64_t{3};
      } else if (w128 >= int64_t{16}) {
        return int64_t{1};
      } else {
        return int64_t{2};
      }
    }()
  );
  const auto d1 = al_head(pf);
  const auto hb = al_nth(int64_t{1}, pf);
  const auto vty = al_if(al_is_null(plan), [&]() { return nullptr; }, [&]() { return al_list(al_sym("vec"), al_at_c<0>(plan), w128); });
  const auto sp = [&]() -> AlVal {
    if (al_is_null(pf)) {
      return nullptr;
    } else if (al_is_null(plan)) {
      return al_list(al_head(hb), al_tail(hb), AlMap{});
    } else {
      return xa_air_opt_lv_slp_pre(
        al_at_c<3>(plan),
        al_at_c<4>(plan),
        al_if(al_truthy(cm), [&]() { return al_at_c<6>(plan); }, [&]() { return nullptr; }),
        cx,
        vty,
        al_nth(int64_t{0}, d1),
        al_tail(hb),
        al_head(hb),
        [&]() -> AlVal {
          if (al_truthy(cm)) {
            return al_put(AlMap{}, "cm", true);
          } else if (al_equal(al_at_c<0>(plan), "f64") && (xa_list_len(al_at_c<4>(plan)) > int64_t{6})) {
            return al_put(AlMap{}, "ibc", true);
          } else {
            return AlMap{};
          }
        }()
      );
    }
  }();
  if (al_is_null(sp)) {
    return nullptr;
  } else {
    const auto tk0 = al_at_c<1>(al_nth(int64_t{1}, sp));
    const auto d2_nm = xa_air_opt_loop_fresh_blk(al_at_c<5>(lp), "_lve", int64_t{0}, al_at_c<1>(fx), tk0);
    const auto vb_nm = xa_air_opt_loop_fresh_blk(
      al_at_c<5>(lp),
      "_vb",
      int64_t{0},
      al_at_c<1>(fx),
      al_put(tk0, d2_nm, true)
    );
    const auto d2 = xa_air_opt_lv_u_d2(
      fx,
      lp,
      dk,
      cx,
      wa,
      al_nth(int64_t{0}, sp),
      al_nth(int64_t{1}, sp),
      al_nth(int64_t{2}, d1)
    );
    const auto a2 = al_nth(int64_t{0}, d2);
    const auto rsel = al_nth(int64_t{1}, d2);
    const auto dps = al_nth(int64_t{2}, d2);
    const auto ms2 = al_nth(int64_t{2}, rsel);
    const auto hps = xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp)));
    const auto vh = xa_air_opt_lv_mk_vhdr(
      lp,
      iv,
      fx,
      al_nth(int64_t{1}, d1),
      nullptr,
      vb_nm,
      nullptr,
      al_put(al_put(al_at_c<1>(ms2), d2_nm, true), vb_nm, true)
    );
    const auto env0 = xa_air_opt_lv_u_env_plus_(
      al_map_keys(al_nth(int64_t{0}, rsel)),
      al_nth(int64_t{0}, rsel),
      xa_air_opt_loop_am_from(hps, al_nth(int64_t{2}, vh), AlMap{})
    );
    const auto wc = xa_air_opt_lv_u_run(lp, iv, fx, env0, al_nth(int64_t{5}, vh));
    const auto vbr = al_if(al_is_null(wc), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_u_body(vb_nm, vh, wc, plan, cx, al_nth(int64_t{2}, sp), iv, w128); });
    const auto vb0 = al_if(al_is_null(vbr), [&]() { return nullptr; }, [&]() { return al_head(vbr); });
    const auto vb = [&]() -> AlVal {
      if (al_is_null(vb0) ||
        al_is_null(plan) ||
        al_truthy(xa_air_opt_lv_press_ok_p(
          vb0,
          vh,
          al_nth(int64_t{2}, sp),
          fx,
          cm,
          al_is_pair(al_tail(al_at_c<2>(plan)))
        ))) {
        return vb0;
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(vb)) {
      return nullptr;
    } else {
      const auto href = al_list(al_sym("blk-ref"), al_at_c<5>(lp), dps);
      const auto vref = al_list(al_sym("blk-ref"), al_nth(int64_t{1}, vh), al_nth(int64_t{1}, rsel));
      const auto wf = al_and(
        (!al_is_null(a2)),
        [&]() -> AlVal {
          return xa_air_opt_lv_u_has_w_p(al_at_c<5>(wa));
        }
      );
      const auto b1 = xa_air_opt_loop_disp_blk(
        dk,
        al_nth(int64_t{3}, d1),
        xa_air_mk_term(
          "br",
          al_list(al_nth(int64_t{2}, d1), al_list(al_sym("blk-ref"), d2_nm, nullptr), href),
          nullptr,
          nullptr
        )
      );
      const auto b2 = xa_air_mk_blk(
        int64_t{-1},
        d2_nm,
        nullptr,
        xa_air_list_to_vec(al_reverse(al_at_c<0>(ms2))),
        al_if(al_is_null(a2), [&]() { return xa_air_opt_loop_jump(vref); }, [&]() { return xa_air_mk_term("br", al_list(al_head(a2), vref, href), nullptr, nullptr); }),
        al_if(al_truthy(wf), [&]() { return al_list("lv-wdisp"); }, [&]() { return nullptr; })
      );
      const auto vhb = al_if(al_truthy(wf), [&]() { return xa_air_opt_lv_mark_wfh(al_nth(int64_t{0}, vh)); }, [&]() { return al_nth(int64_t{0}, vh); });
      return al_cons(xa_air_opt_loop_assemble(fn, fx, lp, AlMap{}, al_list(b1, b2, vhb, vb), al_at_c<0>(dk)), al_nth(int64_t{1}, vh));
    }
  }
}

/// NaN tests of a dual-width SLP dispatch: an ordered self-comparison per plain scalar of `nn` that is an invariant
/// leaf of `invs`, marked "nn:" in `bm` for xa-air-opt-lv-sv-comm-p (skipping keys already marked).
[[nodiscard]] AlVal xa_air_opt_lv_slp_nn(auto nn, auto invs, auto cx, auto ms, auto conds, auto bm) {
  if (al_is_null(nn)) {
    return al_list(conds, ms, bm);
  } else {
    const auto key = al_str(al_head(nn));
    const auto ri = [&]() -> AlVal {
      if ((!(al_has(bm, al_cat("nn:", key)))) &&
        al_truthy(xa_air_opt_lv_mem_op_p(al_head(nn), invs))) {
        return xa_air_opt_lv_ev(al_head(nn), cx, nullptr, ms, nullptr, int64_t{0});
      } else {
        return nullptr;
      }
    }();
    const auto ce = [&]() -> AlVal {
      if (al_is_null(ri) || al_truthy(al_nth(int64_t{3}, ri))) {
        return nullptr;
      } else {
        return xa_air_opt_loop_emit(
          al_nth(int64_t{1}, ri),
          "lv_nn",
          "b1",
          "l.fcmp",
          al_list(
            al_list(al_sym("imm-sym"), "oeq"),
            al_nth(int64_t{0}, ri),
            al_nth(int64_t{0}, ri)
          ),
          al_at_c<1>(cx)
        );
      }
    }();
    if (al_is_null(ce)) {
      return xa_air_opt_lv_slp_nn(al_tail(nn), invs, cx, ms, conds, bm);
    } else {
      return xa_air_opt_lv_slp_nn(
        al_tail(nn),
        invs,
        cx,
        al_tail(ce),
        al_cons(al_head(ce), conds),
        al_put(bm, al_cat("nn:", key), true)
      );
    }
  }
}

/// One arm of a dual-width SLP rewrite at `w` lanes per vector.
[[nodiscard]] AlVal xa_air_opt_lv_u_arm(auto fx, auto lp, auto iv, auto cx, auto plan, int64_t w, auto lim, auto pre_nm, auto vb_nm, auto vz_nm, auto bm0, auto scmap, auto rsel, auto memo, auto taken) {
  const auto hps = xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp)));
  const auto vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, lim, nullptr, vb_nm, nullptr, taken);
  const auto bc = xa_air_opt_lv_slp_bcast(
    al_at_c<4>(plan),
    scmap,
    al_list(al_sym("vec"), al_at_c<0>(plan), w),
    std::vector<AlVal>{nullptr, al_nth(int64_t{5}, vh), memo},
    bm0,
    fx
  );
  const auto bm = al_tail(bc);
  const auto env0 = xa_air_opt_lv_u_env_plus_(
    al_map_keys(al_nth(int64_t{0}, rsel)),
    al_nth(int64_t{0}, rsel),
    xa_air_opt_loop_am_from(hps, al_nth(int64_t{2}, vh), AlMap{})
  );
  const auto wc = xa_air_opt_lv_u_run(lp, iv, fx, env0, al_at_c<1>(al_head(bc)));
  const auto vbr = al_if(al_is_null(wc), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_u_body(vb_nm, vh, wc, plan, cx, bm, iv, w); });
  const auto wide_p = (w > xa_air_opt_lv_vf(al_at_c<0>(plan)));
  if (al_is_null(vbr) ||
    (!(al_truthy(xa_air_opt_lv_press_ok_p(
      al_head(vbr),
      vh,
      bm,
      fx,
      al_or(wide_p, [&]() -> AlVal { return al_has(bm, "cm"); }),
      al_is_pair(al_tail(al_at_c<2>(plan)))
    ))))) {
    return nullptr;
  } else {
    return al_list(
      al_if(al_is_null(vz_nm), [&]() { return al_nth(int64_t{0}, vh); }, [&]() { return xa_air_opt_lv_avx2_hexit(al_nth(int64_t{0}, vh), vz_nm); }),
      xa_air_mk_blk(
        int64_t{-1},
        pre_nm,
        nullptr,
        xa_air_list_to_vec(al_reverse(al_at_c<0>(al_head(bc)))),
        xa_air_opt_loop_jump(al_list(al_sym("blk-ref"), al_nth(int64_t{1}, vh), al_nth(int64_t{1}, rsel))),
        nullptr
      ),
      al_head(vbr),
      al_nth(int64_t{1}, vh),
      al_tail(vbr),
      al_nth(int64_t{2}, vh)
    );
  }
}

/// Fresh block names #(d2 sel p4 p2 vb4 vb2 vz taken) of a dual-width rewrite of loop `lp`, `taken` extended with all.
[[nodiscard]] AlVal xa_air_opt_lv_u_dual_names(auto lp, auto fx, auto taken) {
  const auto h = al_at_c<5>(lp);
  const auto bi = al_at_c<1>(fx);
  const auto n0 = xa_air_opt_loop_fresh_blk(h, "_lve", int64_t{0}, bi, taken);
  const auto t0 = al_put(taken, n0, true);
  const auto n1 = xa_air_opt_loop_fresh_blk(h, "_lvx", int64_t{0}, bi, t0);
  const auto t1 = al_put(t0, n1, true);
  const auto n2 = xa_air_opt_loop_fresh_blk(h, "_vp", int64_t{0}, bi, t1);
  const auto t2 = al_put(t1, n2, true);
  const auto n3 = xa_air_opt_loop_fresh_blk(h, "_vp", int64_t{0}, bi, t2);
  const auto t3 = al_put(t2, n3, true);
  const auto n4 = xa_air_opt_loop_fresh_blk(h, "_vb", int64_t{0}, bi, t3);
  const auto t4 = al_put(t3, n4, true);
  const auto n5 = xa_air_opt_loop_fresh_blk(h, "_vb", int64_t{0}, bi, t4);
  const auto t5 = al_put(t4, n5, true);
  const auto n6 = xa_air_opt_loop_fresh_blk(h, "_vz", int64_t{0}, bi, t5);
  return std::vector<AlVal>{n0, n1, n2, n3, n4, n5, n6, al_put(t5, n6, true)};
}

/// Dual-width SLP rewrite of `plan` (128-bit, `w128` lanes) and `plan4` (256-bit, `2 * w128` lanes).
[[nodiscard]] AlVal xa_air_opt_lv_u_dual(auto fn, auto fx, auto lp, auto iv, auto dk, auto cx, auto plan, auto plan4, auto wa, auto cm) {
  const auto w128 = xa_air_opt_lv_vf(al_at_c<0>(plan));
  const auto pf = xa_air_opt_lv_u_pfx(fx, iv, dk, cx, wa, true, int64_t{2});
  const auto d1 = al_head(pf);
  const auto hb = al_nth(int64_t{1}, pf);
  const auto sp = [&]() -> AlVal {
    if (al_is_null(pf)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_slp_pre(
        al_at_c<3>(plan),
        al_at_c<4>(plan),
        al_if(al_truthy(cm), [&]() { return al_at_c<6>(plan); }, [&]() { return nullptr; }),
        cx,
        nullptr,
        al_nth(int64_t{0}, d1),
        al_tail(hb),
        al_head(hb),
        [&]() -> AlVal {
          if (al_truthy(cm)) {
            return al_put(AlMap{}, "cm", true);
          } else if (al_equal(al_at_c<0>(plan), "f64") && (xa_list_len(al_at_c<4>(plan)) > int64_t{6})) {
            return al_put(AlMap{}, "ibc", true);
          } else {
            return AlMap{};
          }
        }()
      );
    }
  }();
  if (al_is_null(sp)) {
    return nullptr;
  } else {
    const auto d2 = xa_air_opt_lv_u_d2(
      fx,
      lp,
      dk,
      cx,
      wa,
      al_nth(int64_t{0}, sp),
      al_nth(int64_t{1}, sp),
      al_nth(int64_t{2}, d1)
    );
    const auto rsel = al_nth(int64_t{1}, d2);
    const auto ms2 = al_nth(int64_t{2}, rsel);
    const auto nm = xa_air_opt_lv_u_dual_names(lp, fx, al_at_c<1>(ms2));
    const auto arm2 = xa_air_opt_lv_u_arm(
      fx,
      lp,
      iv,
      cx,
      plan,
      w128,
      al_nth(int64_t{1}, d1),
      al_at_c<3>(nm),
      al_at_c<5>(nm),
      nullptr,
      al_nth(int64_t{2}, sp),
      al_nth(int64_t{3}, sp),
      rsel,
      al_at_c<2>(ms2),
      al_at_c<7>(nm)
    );
    const auto lim4 = al_if((al_eq(al_at_c<5>(plan), al_sym("s")) || al_eq(al_at_c<5>(plan4), al_sym("s2"))), [&]() { return al_nth(int64_t{4}, d1); }, [&]() { return al_nth(int64_t{1}, d1); });
    const auto arm4 = [&]() -> AlVal {
      if (al_is_null(arm2)) {
        return nullptr;
      } else {
        return xa_air_opt_lv_u_arm(
          fx,
          lp,
          iv,
          cx,
          plan4,
          al_fx_mul(int64_t{2}, w128),
          lim4,
          al_at_c<2>(nm),
          al_at_c<4>(nm),
          al_at_c<6>(nm),
          al_nth(int64_t{2}, sp),
          al_nth(int64_t{3}, sp),
          rsel,
          al_at_c<2>(ms2),
          al_nth(int64_t{4}, arm2)
        );
      }
    }();
    if (al_is_null(arm4)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_u_dual_asm(fn, fx, lp, dk, wa, d1, d2, nm, arm2, arm4);
    }
  }
}

/// Blocks of a dual-width rewrite.
[[nodiscard]] AlVal xa_air_opt_lv_u_dual_asm(auto fn, auto fx, auto lp, auto dk, auto wa, auto d1, auto d2, auto nm, auto arm2, auto arm4) {
  const auto a2 = al_nth(int64_t{0}, d2);
  const auto ms2 = al_nth(int64_t{2}, al_nth(int64_t{1}, d2));
  const auto href = al_list(al_sym("blk-ref"), al_at_c<5>(lp), al_nth(int64_t{2}, d2));
  const auto sref = al_list(al_sym("blk-ref"), al_at_c<1>(nm), nullptr);
  const auto wf = al_and(
    (!al_is_null(a2)),
    [&]() -> AlVal {
      return xa_air_opt_lv_u_has_w_p(al_at_c<5>(wa));
    }
  );
  const auto sel = xa_air_opt_lv_avx2_sel(
    al_at_c<1>(nm),
    al_at_c<2>(nm),
    al_at_c<3>(nm),
    al_nth(int64_t{4}, arm4),
    fx
  );
  const auto b1 = xa_air_opt_loop_disp_blk(
    dk,
    al_nth(int64_t{3}, d1),
    xa_air_mk_term(
      "br",
      al_list(
        al_nth(int64_t{2}, d1),
        al_list(al_sym("blk-ref"), al_at_c<0>(nm), nullptr),
        href
      ),
      nullptr,
      nullptr
    )
  );
  const auto b2 = xa_air_mk_blk(
    int64_t{-1},
    al_at_c<0>(nm),
    nullptr,
    xa_air_list_to_vec(al_reverse(al_at_c<0>(ms2))),
    al_if(al_is_null(a2), [&]() { return xa_air_opt_loop_jump(sref); }, [&]() { return xa_air_mk_term("br", al_list(al_head(a2), sref, href), nullptr, nullptr); }),
    al_if(al_truthy(wf), [&]() { return al_list("lv-wdisp"); }, [&]() { return nullptr; })
  );
  const auto vz = xa_air_opt_lv_avx2_vz(al_at_c<6>(nm), al_at_c<5>(lp), al_nth(int64_t{5}, arm4));
  const auto h4 = al_if(al_truthy(wf), [&]() { return xa_air_opt_lv_mark_wfh(al_nth(int64_t{0}, arm4)); }, [&]() { return al_nth(int64_t{0}, arm4); });
  const auto h2 = al_if(al_truthy(wf), [&]() { return xa_air_opt_lv_mark_wfh(al_nth(int64_t{0}, arm2)); }, [&]() { return al_nth(int64_t{0}, arm2); });
  return al_cons(xa_air_opt_lv_avx2_eff(
    xa_air_opt_loop_assemble(
      fn,
      fx,
      lp,
      AlMap{},
      al_list(
        b1,
        b2,
        al_head(sel),
        al_nth(int64_t{1}, arm4),
        h4,
        al_nth(int64_t{2}, arm4),
        vz,
        al_nth(int64_t{1}, arm2),
        h2,
        al_nth(int64_t{2}, arm2)
      ),
      al_at_c<0>(dk)
    )
  ), al_list(al_nth(int64_t{3}, arm2), al_nth(int64_t{3}, arm4)));
}

/// Vector header block `b` with the `lv-wfh` mark added (the fast header ACR revocation must find unreachable).
[[nodiscard]] AlVal xa_air_opt_lv_mark_wfh(auto b) {
  return xa_air_mk_blk(
    xa_air_blk_id(b),
    xa_air_blk_name(b),
    xa_air_blk_params(b),
    xa_air_blk_insts(b),
    xa_air_blk_term(b),
    al_cons("lv-wfh", xa_air_blk_attrs(b))
  );
}

/// True when the check records `chks` hold a writability probe ('w): the dispatch then proves ownership once for the
/// whole vector loop, so ACR revocation (xa-air-opt-loop-unforce-fn) must be able to route it to the checked loop.
[[nodiscard]] AlVal xa_air_opt_lv_u_has_w_p(auto chks) {
  if (al_is_null(chks)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(chks)), al_sym("w"))) {
    return true;
  } else {
    return xa_air_opt_lv_u_has_w_p(al_tail(chks));
  }
}

/// SLP rewrite of `plan`.
[[nodiscard]] AlVal xa_air_opt_lv_u_slp(auto fn, auto fx, auto lp, auto iv, auto dk, auto cx, auto plan, auto wa, auto plan4) {
  const auto d0 = al_if(al_is_null(plan4), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_u_dual(fn, fx, lp, iv, dk, cx, plan, plan4, wa, true); });
  const auto d = al_if(((!al_is_null(d0)) || al_is_null(plan4)), [&]() { return d0; }, [&]() { return xa_air_opt_lv_u_dual(fn, fx, lp, iv, dk, cx, plan, plan4, wa, nullptr); });
  if (!al_is_null(d)) {
    return d;
  } else {
    const auto r = xa_air_opt_lv_u_build(fn, fx, lp, iv, dk, cx, plan, wa, true);
    if (al_is_null(r)) {
      return xa_air_opt_lv_u_build(fn, fx, lp, iv, dk, cx, plan, wa, nullptr);
    } else {
      return r;
    }
  }
}

/// The plan of a two-latch trace when it also runs 256-bit vectors (every lane group a multiple of 2*vf lanes and
/// every value-tree op supported at 256-bit width by xa-air-opt-lv-w4-ety-p), else nil.
[[nodiscard]] AlVal xa_air_opt_lv_w4_plan(auto plan) {
  if ((!al_is_null(plan)) &&
    al_truthy(xa_air_opt_lv_w4_ety_p(al_at_c<0>(plan), al_at_c<2>(plan))) &&
    al_truthy(xa_air_opt_lv_w4_gs_p(
      al_at_c<2>(plan),
      al_fx_mul(int64_t{2}, xa_air_opt_lv_vf(al_at_c<0>(plan)))
    ))) {
    return plan;
  } else {
    return nullptr;
  }
}

/// True when lane groups `gs` of element type `ety` have a register-resident 256-bit form for every value-tree op: any
/// `f64` tree, `i64` add/xor/or, `f32` add/mul/fma, or `i32`/`i8` xor/or (copies and fills always qualify).
[[nodiscard]] AlVal xa_air_opt_lv_w4_ety_p(auto ety, auto gs) {
  if (al_equal(ety, "f64")) {
    return true;
  } else if (al_equal(ety, "i64")) {
    return xa_air_opt_lv_w4_ops_p(
      xa_air_opt_lv_ms_trees(gs, nullptr),
      al_list("v.add", "v.xor", "v.or")
    );
  } else if (al_equal(ety, "f32")) {
    return xa_air_opt_lv_w4_ops_p(
      xa_air_opt_lv_ms_trees(gs, nullptr),
      al_list("v.add", "v.mul", "v.fma")
    );
  } else if (al_equal(ety, "i32") || al_equal(ety, "i8")) {
    return xa_air_opt_lv_w4_ops_p(xa_air_opt_lv_ms_trees(gs, nullptr), al_list("v.xor", "v.or"));
  } else {
    return nullptr;
  }
}

/// True when every op node of the value trees in worklist `wl` is in `allow` (no unary node).
[[nodiscard]] AlVal xa_air_opt_lv_w4_ops_p(auto wl, auto allow) {
  if (al_is_null(wl)) {
    return true;
  } else if (al_is_null(al_head(wl))) {
    return xa_air_opt_lv_w4_ops_p(al_tail(wl), allow);
  } else if (al_eq(al_head(al_head(wl)), al_sym("o"))) {
    return al_and(
      xa_air_opt_licm_str_in_p(al_nth(int64_t{1}, al_head(wl)), allow),
      [&]() -> AlVal {
        return xa_air_opt_lv_w4_ops_p(
          al_cons(al_nth(int64_t{2}, al_head(wl)), al_cons(al_nth(int64_t{3}, al_head(wl)), al_tail(wl))),
          allow
        );
      }
    );
  } else if (al_eq(al_head(al_head(wl)), al_sym("f"))) {
    return al_and(
      xa_air_opt_licm_str_in_p(al_nth(int64_t{1}, al_head(wl)), allow),
      [&]() -> AlVal {
        return xa_air_opt_lv_w4_ops_p(al_append(al_tail(al_tail(al_head(wl))), al_tail(wl)), allow);
      }
    );
  } else if (al_eq(al_head(al_head(wl)), al_sym("u"))) {
    return nullptr;
  } else {
    return xa_air_opt_lv_w4_ops_p(al_tail(wl), allow);
  }
}

/// True when every lane group of `gs` holds a multiple of `w256` lanes.
[[nodiscard]] AlVal xa_air_opt_lv_w4_gs_p(auto gs, int64_t w256) {
  if (al_is_null(gs)) {
    return true;
  } else if ((w256 > int64_t{0}) && (al_mod(al_at_c<0>(al_head(gs)), w256) == int64_t{0})) {
    return xa_air_opt_lv_w4_gs_p(al_tail(gs), w256);
  } else {
    return nullptr;
  }
}

/// True when the vector body `vb` under the vector header `vh` fits the register budget (xa-air-opt-lv-press).
[[nodiscard]] AlVal xa_air_opt_lv_press_ok_p(auto vb, auto vh, auto bm, auto fx, auto strict, auto multi) {
  const auto p = xa_air_opt_lv_press(vb, vh, bm, fx);
  return (((!(al_truthy(strict) || al_truthy(multi))) || (al_head(p) <= int64_t{14})) &&
    ((!al_truthy(multi)) || (al_tail(p) <= int64_t{11})));
}

/// Peak register demand (xmm . gpr) of the vector body `vb` under the vector header `vh`, after the repeated pure.
[[nodiscard]] AlVal xa_air_opt_lv_press(auto vb, auto vh, auto bm, auto fx) {
  const auto hi = xa_air_blk_insts(al_nth(int64_t{0}, vh));
  const auto hg = xa_air_opt_lv_press_gvn(hi, int64_t{0}, al_len(hi), AlMap{}, AlMap{}, nullptr);
  const auto bi = xa_air_blk_insts(vb);
  const auto g = xa_air_opt_lv_press_gvn(
    bi,
    int64_t{0},
    al_len(bi),
    al_nth(int64_t{1}, hg),
    al_nth(int64_t{2}, hg),
    nullptr
  );
  const auto insts = xa_air_list_to_vec(al_reverse(al_nth(int64_t{0}, g)));
  const auto n = al_len(insts);
  const auto bt = xa_air_opt_lv_press_defs(insts, int64_t{0}, n, AlMap{});
  const auto pt = xa_air_opt_lv_press_ds(xa_air_blk_params(al_nth(int64_t{0}, vh)), AlMap{});
  const auto ta = xa_air_term_args(xa_air_blk_term(vb));
  const auto ja = al_if(al_truthy(xa_air_opt_loop_ref_p(al_head(ta))), [&]() { return xa_air_opt_subst_ops(al_nth(int64_t{2}, al_head(ta)), al_nth(int64_t{1}, g), nullptr); }, [&]() { return nullptr; });
  const auto s0 = xa_air_opt_lv_press_use(
    ja,
    bt,
    pt,
    bm,
    fx,
    std::vector<AlVal>{AlMap{}, AlMap{}, AlMap{}, AlMap{}, int64_t{0}, int64_t{0}}
  );
  const auto s = xa_air_opt_lv_press_scan(insts, n, bt, pt, bm, fx, s0);
  return al_cons(al_fx_add(al_at_c<4>(s), al_len(al_at_c<2>(s))), al_fx_add(al_fx_add(al_at_c<5>(s), al_len(al_at_c<3>(s))), int64_t{1}));
}

/// Instructions of insts[i..n) (renamed through `cn`) without the repeats of a pure single-result computation (same.
[[nodiscard]] AlVal xa_air_opt_lv_press_gvn(auto insts, int64_t i, int64_t n, auto cn, auto seen, auto acc) {
  if (i >= n) {
    return al_list(acc, cn, seen);
  } else {
    const auto si = xa_air_opt_subst_inst(al_vec_ref(insts, i), cn);
    const auto ds = xa_air_inst_dsts(si);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(si));
    const auto key = [&]() -> AlVal {
      if (al_is_pair(ds) &&
        al_is_null(al_tail(ds)) &&
        al_eq(xa_air_opt_licm_op_class(op), al_sym("pure"))) {
        return al_str(al_list(op, xa_air_inst_args(si), xa_air_inst_attrs(si)));
      } else {
        return nullptr;
      }
    }();
    const auto old = al_if(al_is_null(key), [&]() { return nullptr; }, [&]() { return al_get(seen, key); });
    if (!al_is_null(old)) {
      return xa_air_opt_lv_press_gvn(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(cn, al_nth(int64_t{0}, al_head(ds)), old),
        seen,
        acc
      );
    } else if (al_is_null(key)) {
      return xa_air_opt_lv_press_gvn(insts, al_fx_add(i, int64_t{1}), n, cn, seen, al_cons(si, acc));
    } else {
      return xa_air_opt_lv_press_gvn(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        cn,
        al_put(seen, key, al_list(al_sym("var"), al_nth(int64_t{0}, al_head(ds)))),
        al_cons(si, acc)
      );
    }
  }
}

/// Backward pressure scan over insts[0..i) from state #(lx lg ox og px.
[[nodiscard]] AlVal xa_air_opt_lv_press_scan(auto insts, int64_t i, auto bt, auto pt, auto bm, auto fx, auto s) {
  if (i <= int64_t{0}) {
    return s;
  } else {
    const auto ins = al_vec_ref(insts, al_fx_sub(i, int64_t{1}));
    const auto ds = xa_air_opt_lv_press_dnames(xa_air_inst_dsts(ins), nullptr);
    if (al_is_pair(ds) && (!(al_truthy(xa_air_opt_lv_press_live_p(ds, s))))) {
      return xa_air_opt_lv_press_scan(insts, al_fx_sub(i, int64_t{1}), bt, pt, bm, fx, s);
    } else {
      const auto s1 = xa_air_opt_lv_press_use(ds, bt, pt, bm, fx, s);
      const auto nx = al_len(al_at_c<0>(s1));
      const auto ng = al_len(al_at_c<1>(s1));
      const auto s2 = xa_air_opt_lv_press_kill(
        ds,
        std::vector<AlVal>{
          al_at_c<0>(s1),
          al_at_c<1>(s1),
          al_at_c<2>(s1),
          al_at_c<3>(s1),
          al_if((nx > al_at_c<4>(s1)), [&]() { return nx; }, [&]() { return al_at_c<4>(s1); }),
          al_if((ng > al_at_c<5>(s1)), [&]() { return ng; }, [&]() { return al_at_c<5>(s1); }),
        }
      );
      return xa_air_opt_lv_press_scan(
        insts,
        al_fx_sub(i, int64_t{1}),
        bt,
        pt,
        bm,
        fx,
        xa_air_opt_lv_press_use(xa_air_inst_args(ins), bt, pt, bm, fx, s2)
      );
    }
  }
}

/// True when a destination operand of `ds` is live in the body sets of scan state `s`.
[[nodiscard]] AlVal xa_air_opt_lv_press_live_p(auto ds, auto s) {
  if (al_is_null(ds)) {
    return nullptr;
  } else if (al_has(al_at_c<0>(s), al_nth(int64_t{1}, al_head(ds))) ||
    al_has(al_at_c<1>(s), al_nth(int64_t{1}, al_head(ds)))) {
    return true;
  } else {
    return xa_air_opt_lv_press_live_p(al_tail(ds), s);
  }
}

/// Scan state `s` after the operands `as` are read: body values (typed in `bt`) join the live sets lx (XMM) / lg
/// (GPR), values from outside the body the whole-loop sets ox / og (classes from xa-air-opt-lv-press-of).
[[nodiscard]] AlVal xa_air_opt_lv_press_use(auto as, auto bt, auto pt, auto bm, auto fx, auto s) {
  if (al_is_null(as)) {
    return s;
  } else if (!al_truthy(xa_air_opt_licm_var_p(al_head(as)))) {
    return xa_air_opt_lv_press_use(al_tail(as), bt, pt, bm, fx, s);
  } else {
    const auto nm = al_nth(int64_t{1}, al_head(as));
    const auto c = xa_air_opt_lv_press_of(nm, bt, pt, bm, fx);
    const auto j = [&]() -> AlVal {
      if (al_eq(c, al_sym("x"))) {
        if (al_has(bt, nm)) {
          return int64_t{0};
        } else {
          return int64_t{2};
        }
      } else if (al_has(bt, nm)) {
        return int64_t{1};
      } else {
        return int64_t{3};
      }
    }();
    return xa_air_opt_lv_press_use(
      al_tail(as),
      bt,
      pt,
      bm,
      fx,
      xa_air_opt_lv_ps_set(s, j, al_put(al_vec_ref(s, j), nm, true))
    );
  }
}

/// Scan state `s` with the destination operands `ds` removed from the live body sets.
[[nodiscard]] AlVal xa_air_opt_lv_press_kill(auto ds, auto s) {
  if (al_is_null(ds)) {
    return s;
  } else {
    const auto nm = al_nth(int64_t{1}, al_head(ds));
    return xa_air_opt_lv_press_kill(
      al_tail(ds),
      std::vector<AlVal>{
        al_if(al_has(al_at_c<0>(s), nm), [&]() { return al_del(al_at_c<0>(s), nm); }, [&]() { return al_at_c<0>(s); }),
        al_if(al_has(al_at_c<1>(s), nm), [&]() { return al_del(al_at_c<1>(s), nm); }, [&]() { return al_at_c<1>(s); }),
        al_at_c<2>(s),
        al_at_c<3>(s),
        al_at_c<4>(s),
        al_at_c<5>(s),
      }
    );
  }
}

/// Pressure scan state `s` with field j (0..5) replaced by `v`.
[[nodiscard]] AlVal xa_air_opt_lv_ps_set(auto s, int64_t j, auto v) {
  return std::vector<AlVal>{
    al_if((j == int64_t{0}), [&]() { return v; }, [&]() { return al_at_c<0>(s); }),
    al_if((j == int64_t{1}), [&]() { return v; }, [&]() { return al_at_c<1>(s); }),
    al_if((j == int64_t{2}), [&]() { return v; }, [&]() { return al_at_c<2>(s); }),
    al_if((j == int64_t{3}), [&]() { return v; }, [&]() { return al_at_c<3>(s); }),
    al_if((j == int64_t{4}), [&]() { return v; }, [&]() { return al_at_c<4>(s); }),
    al_if((j == int64_t{5}), [&]() { return v; }, [&]() { return al_at_c<5>(s); }),
  };
}

/// Operands `(var name)` of the destination list `ds`.
[[nodiscard]] AlVal xa_air_opt_lv_press_dnames(auto ds, auto acc) {
  if (al_is_null(ds)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_lv_press_dnames(
      al_tail(ds),
      al_cons(al_list(al_sym("var"), al_nth(int64_t{0}, al_head(ds))), acc)
    );
  }
}

/// Type map (name -> type) of the destinations.
[[nodiscard]] AlVal xa_air_opt_lv_press_defs(auto insts, int64_t i, int64_t n, auto m) {
  if (i >= n) {
    return m;
  } else {
    return xa_air_opt_lv_press_defs(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_opt_lv_press_ds(xa_air_inst_dsts(al_vec_ref(insts, i)), m)
    );
  }
}

/// Type map `m` extended with the (name type ...) entries of a destination or parameter list.
[[nodiscard]] AlVal xa_air_opt_lv_press_ds(auto ds, auto m) {
  if (al_is_null(ds)) {
    return m;
  } else {
    return xa_air_opt_lv_press_ds(
      al_tail(ds),
      al_put(m, al_nth(int64_t{0}, al_head(ds)), al_nth(int64_t{1}, al_head(ds)))
    );
  }
}

/// Register class ('x XMM or 'g GPR) of a value the vector body reads: its body type (`bt`), else its vector-header
/// parameter type (`pt`), a hoisted broadcast (marked "bc:" in `bm`), else its function-wide type.
[[nodiscard]] AlVal xa_air_opt_lv_press_of(auto nm, auto bt, auto pt, auto bm, auto fx) {
  return xa_air_opt_lv_press_cls(
    [&]() -> AlVal {
      if (al_has(bt, nm)) {
        return al_get(bt, nm);
      } else if (al_has(pt, nm)) {
        return al_get(pt, nm);
      } else if (al_has(bm, al_cat("bc:", nm))) {
        return al_list(al_sym("vec"));
      } else {
        return xa_air_opt_licm_type_of(nm, al_at_c<2>(fx));
      }
    }()
  );
}

/// Register class of a value type: 'x for vector and floating-point types, else 'g (`b1` results live in GPRs too).
[[nodiscard]] AlVal xa_air_opt_lv_press_cls(auto ty) {
  if (al_is_pair(ty)) {
    return al_sym("x");
  } else if (al_equal(ty, "f64") || al_equal(ty, "f32")) {
    return al_sym("x");
  } else {
    return al_sym("g");
  }
}

/// Per-iteration change of byte-position root `r` (a canonical form) when the IV's raw bits advance by `c`.
[[nodiscard]] AlVal xa_air_opt_lv_dv(auto r, auto cx, int64_t c, int64_t d) {
  if (al_is_null(r)) {
    return int64_t{0};
  } else if (d > int64_t{12}) {
    return nullptr;
  } else if (al_eq(al_head(r), al_sym("bits")) &&
    al_equal(al_nth(int64_t{1}, r), al_list(al_sym("hp"), al_at_c<4>(cx)))) {
    if (al_truthy(al_at_c<5>(cx))) {
      return c;
    } else {
      return nullptr;
    }
  } else if (al_eq(al_head(r), al_sym("hp")) && al_equal(al_nth(int64_t{1}, r), al_at_c<4>(cx))) {
    if (al_truthy(al_at_c<5>(cx))) {
      return nullptr;
    } else {
      return c;
    }
  } else if (al_eq(al_head(r), al_sym("add")) || al_eq(al_head(r), al_sym("sub"))) {
    return xa_air_opt_lv_dv2(r, cx, c, d);
  } else if (al_eq(al_head(r), al_sym("sar")) ||
    al_eq(al_head(r), al_sym("x8")) ||
    al_eq(al_head(r), al_sym("x4"))) {
    return xa_air_opt_lv_dv1(r, cx, c, d);
  } else if (al_eq(al_head(r), al_sym("o")) || al_eq(al_head(r), al_sym("hp"))) {
    return int64_t{0};
  } else if (al_eq(al_head(r), al_sym("bits")) &&
    al_is_pair(al_nth(int64_t{1}, r)) &&
    (al_eq(al_head(al_nth(int64_t{1}, r)), al_sym("o")) ||
      al_eq(al_head(al_nth(int64_t{1}, r)), al_sym("hp")))) {
    return int64_t{0};
  } else if (al_eq(al_head(r), al_sym("v")) &&
    al_truthy([&]() -> AlVal {
      const auto e = xa_air_opt_lv_ev(
        al_list(al_sym("var"), al_nth(int64_t{1}, r)),
        cx,
        nullptr,
        xa_air_opt_loop_ms(AlMap{}),
        nullptr,
        int64_t{0}
      );
      return (al_is_pair(e) && al_is_null(al_nth(int64_t{3}, e)));
    }())) {
    return int64_t{0};
  } else {
    return nullptr;
  }
}

/// Change of an untagging ('sar r) (exact when the inner change is a multiple of 8) or a scaling ('x8 / 'x4 r) for
/// xa-air-opt-lv-dv.
[[nodiscard]] AlVal xa_air_opt_lv_dv1(auto r, auto cx, int64_t c, int64_t d) {
  const auto x = xa_air_opt_lv_dv(al_nth(int64_t{1}, r), cx, c, al_fx_add(d, int64_t{1}));
  if (!al_is_int(x)) {
    return nullptr;
  } else if (al_eq(al_head(r), al_sym("x8"))) {
    return al_fx_mul(int64_t{8}, x);
  } else if (al_eq(al_head(r), al_sym("x4"))) {
    return al_fx_mul(int64_t{4}, x);
  } else if ((x & int64_t{7}) == int64_t{0}) {
    return al_fx_div(x, int64_t{8});
  } else {
    return nullptr;
  }
}

/// Change of a sum or difference root for xa-air-opt-lv-dv.
[[nodiscard]] AlVal xa_air_opt_lv_dv2(auto r, auto cx, int64_t c, int64_t d) {
  const auto x = xa_air_opt_lv_dv(al_nth(int64_t{1}, r), cx, c, al_fx_add(d, int64_t{1}));
  const auto y = xa_air_opt_lv_dv(al_nth(int64_t{2}, r), cx, c, al_fx_add(d, int64_t{1}));
  if (al_is_int(x) && al_is_int(y)) {
    if (al_eq(al_head(r), al_sym("add"))) {
      return al_fx_add(x, y);
    } else {
      return al_fx_sub(x, y);
    }
  } else {
    return nullptr;
  }
}

/// One-lane groups #(u lanes dterm droot trees es c0 early) of the single-latch store entries `es`: each stores
/// element type `ety` at a root advancing `eb` bytes per iteration (IV raw step `c`) and has a value tree.
[[nodiscard]] AlVal xa_air_opt_lv_s_gbuild(auto es, auto cx, int64_t c, int64_t u, int64_t eb, auto ety, auto lds, auto acc) {
  if (al_is_null(es)) {
    return al_reverse(acc);
  } else {
    const auto e = al_head(es);
    const auto t0 = [&]() -> AlVal {
      if (al_equal(al_nth(int64_t{2}, e), ety) &&
        al_equal(xa_air_opt_lv_dv(al_nth(int64_t{4}, e), cx, c, int64_t{0}), eb)) {
        return xa_air_opt_lv_vt(al_nth(int64_t{8}, e), cx, ety, lds, int64_t{0});
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(t0)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_s_gbuild(
        al_tail(es),
        cx,
        c,
        u,
        eb,
        ety,
        lds,
        al_cons(std::vector<AlVal>{
          u,
          al_put(AlMap{}, int64_t{0}, e),
          al_nth(int64_t{3}, e),
          al_nth(int64_t{4}, e),
          al_list(t0),
          al_list(e),
          al_nth(int64_t{5}, e),
          nullptr,
        }, acc)
      );
    }
  }
}

/// SLP plan (xa-air-opt-lv-ms-plan) of a single-latch trace whose lanes are `u` consecutive iterations.
[[nodiscard]] AlVal xa_air_opt_lv_s_plan(auto ws, auto cx, int64_t c, int64_t u) {
  const auto es = xa_air_opt_lv_slp_ents(al_reverse(al_at_c<4>(ws)), cx, nullptr);
  const auto ety = al_if(al_is_pair(es), [&]() { return al_nth(int64_t{2}, al_head(es)); }, [&]() { return ""; });
  const auto eb = xa_air_opt_lv_eb(ety);
  const auto gs = al_if((al_is_pair(es) && (eb > int64_t{0}) && (xa_list_len(es) <= int64_t{4})), [&]() { return xa_air_opt_lv_s_gbuild(es, cx, c, u, eb, ety, al_at_c<3>(ws), nullptr); }, [&]() { return nullptr; });
  return xa_air_opt_lv_ms_plan(gs, ety, u, al_sym("s"), cx, c, AlMap{}, al_at_c<3>(ws));
}

/// Element type of the first store in walk state `wa`, or "".
// local
[[nodiscard]] AlVal xa_air_opt_lv_s_ety(auto wa) {
  const auto sts = al_at_c<4>(wa);
  const auto s0 = al_if(al_is_pair(sts), [&]() { return al_tail(al_head(sts)); }, [&]() { return nullptr; });
  const auto a0 = al_if(al_is_null(s0), [&]() { return nullptr; }, [&]() { return al_head(xa_air_inst_args(s0)); });
  if (al_is_pair(a0) && al_eq(al_head(a0), al_sym("imm-type"))) {
    return al_str(al_nth(int64_t{1}, a0));
  } else {
    return "";
  }
}

/// Validate/resize 2-lane groups `gs` for `u` iterations (1 -> 2 lanes, 2 -> 4 lanes) advancing `2*eb` bytes per iter.
// local
[[nodiscard]] AlVal xa_air_opt_lv_s2_gs(auto gs, auto cx, int64_t c, int64_t u, int64_t eb, auto acc) {
  if (al_is_null(gs)) {
    return al_reverse(acc);
  } else {
    const auto gr = al_head(gs);
    if ((al_at_c<0>(gr) == int64_t{2}) &&
      al_equal(xa_air_opt_lv_dv(al_at_c<3>(gr), cx, c, int64_t{0}), al_fx_mul(int64_t{2}, eb))) {
      return xa_air_opt_lv_s2_gs(
        al_tail(gs),
        cx,
        c,
        u,
        eb,
        al_cons(std::vector<AlVal>{
          al_fx_mul(int64_t{2}, u),
          al_at_c<1>(gr),
          al_at_c<2>(gr),
          al_at_c<3>(gr),
          al_at_c<4>(gr),
          al_at_c<5>(gr),
          al_at_c<6>(gr),
          nullptr,
        }, acc)
      );
    } else {
      return nullptr;
    }
  }
}

/// 2x-unrolled single-latch SLP plan (`mode = 's2`, `u = 1` for 128-bit or `u = 2` for 256-bit) over 2-lane groups.
// local
[[nodiscard]] AlVal xa_air_opt_lv_s2_plan(auto ws, auto cx, int64_t c, int64_t u) {
  const auto es = xa_air_opt_lv_slp_ents(al_reverse(al_at_c<4>(ws)), cx, nullptr);
  const auto ety = al_if(al_is_pair(es), [&]() { return al_nth(int64_t{2}, al_head(es)); }, [&]() { return ""; });
  const auto eb = xa_air_opt_lv_eb(ety);
  const auto ps = al_if((al_is_pair(es) && (xa_air_opt_lv_vf(ety) == int64_t{2})), [&]() { return xa_air_opt_lv_slp_part(es, nullptr, AlMap{}); }, [&]() { return nullptr; });
  const auto gs0 = al_if((al_is_pair(ps) && (xa_list_len(ps) <= int64_t{4})), [&]() { return xa_air_opt_lv_slp_gbuild(ps, cx, ety, al_at_c<3>(ws), nullptr); }, [&]() { return nullptr; });
  const auto gs = al_if(al_is_null(gs0), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_s2_gs(gs0, cx, c, u, eb, nullptr); });
  return xa_air_opt_lv_ms_plan(gs, ety, u, al_sym("s2"), cx, c, AlMap{}, al_at_c<3>(ws));
}

/// 256-bit `s2` plan doubling a 2-lane two-latch `plan` across 2 iterations when `iv.k == iv.step` and ops fit 256-bit.
// local
[[nodiscard]] AlVal xa_air_opt_lv_w4_s2_plan(auto plan, auto ws, auto cx, auto iv) {
  const auto ety = al_if(al_is_null(plan), [&]() { return ""; }, [&]() { return al_at_c<0>(plan); });
  const auto eb = xa_air_opt_lv_eb(ety);
  const auto c = al_at_c<5>(iv);
  if ((!al_is_null(plan)) &&
    (xa_air_opt_lv_vf(ety) == int64_t{2}) &&
    (al_at_c<12>(iv) == c) &&
    al_truthy(xa_air_opt_lv_w4_ety_p(ety, al_at_c<2>(plan)))) {
    const auto gs = xa_air_opt_lv_s2_gs(al_at_c<2>(plan), cx, c, int64_t{2}, eb, nullptr);
    if (al_is_null(gs)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_ms_plan(gs, ety, int64_t{2}, al_sym("s2"), cx, c, AlMap{}, al_at_c<3>(ws));
    }
  } else {
    return nullptr;
  }
}

/// True when every dispatch pair or `'noov` guard of `ps` is in `qs` (so a 256-bit arm never drops a guard).
// local
[[nodiscard]] AlVal xa_air_opt_lv_sub_p(auto ps, auto qs) {
  return al_or(
    al_is_null(ps),
    [&]() -> AlVal {
      return al_and(
        xa_air_opt_lv_mem_op_p(al_head(ps), qs),
        [&]() -> AlVal {
          return xa_air_opt_lv_sub_p(al_tail(ps), qs);
        }
      );
    }
  );
}

/// Attempts the iteration-lane SLP rewrite of a canonical single-latch loop (`lp`, `iv`, `step = 1` or 2x-unrolled `step = 2`).
[[nodiscard]] AlVal xa_air_opt_lv_s_try(auto fn, auto fx, auto lp, auto iv) {
  const auto c = al_at_c<5>(iv);
  const auto unit = (al_truthy(al_at_c<2>(iv)) ? int64_t{8} : int64_t{1});
  const auto s2_p = (c == al_fx_mul(int64_t{2}, unit));
  const auto wa = al_if(al_eq(al_at_c<8>(iv), al_sym("add")), [&]() { return xa_air_opt_lv_u_run(lp, iv, fx, AlMap{}, AlMap{}); }, [&]() { return nullptr; });
  const auto vf = al_if(al_is_null(wa), [&]() { return int64_t{0}; }, [&]() { return xa_air_opt_lv_vf(xa_air_opt_lv_s_ety(wa)); });
  if ((vf <= int64_t{0}) || (al_truthy(s2_p) && (!(vf == int64_t{2})))) {
    return nullptr;
  } else {
    const auto lp2 = std::vector<AlVal>{
      al_at_c<0>(lp),
      al_at_c<1>(lp),
      al_at_c<2>(lp),
      al_at_c<3>(lp),
      al_at_c<4>(lp),
      al_at_c<5>(lp),
      al_at_c<8>(wa),
      al_at_c<7>(lp),
    };
    const auto iv2 = std::vector<AlVal>{
      al_at_c<0>(iv),
      al_at_c<1>(iv),
      al_at_c<2>(iv),
      al_at_c<3>(iv),
      al_at_c<4>(iv),
      c,
      al_at_c<6>(iv),
      al_at_c<7>(iv),
      al_sym("add"),
      nullptr,
      nullptr,
      nullptr,
      al_if(al_truthy(s2_p), [&]() { return c; }, [&]() { return al_fx_mul(vf, c); }),
      al_if(al_truthy(s2_p), [&]() { return int64_t{0}; }, [&]() { return al_fx_mul(al_fx_sub(vf, int64_t{1}), c); }),
    };
    const auto hblk = al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp));
    const auto hps = xa_air_blk_params(hblk);
    const auto pwfm = xa_air_opt_lv_u_pwf_map(hps, xa_air_blk_attrs(hblk), AlMap{});
    const auto hinv = xa_air_opt_lv_u_hinv(hps, al_at_c<6>(lp2), int64_t{0}, al_at_c<0>(iv), AlMap{});
    const auto npwf = xa_air_opt_lv_u_pwf_cnt(
      hps,
      al_at_c<6>(lp2),
      int64_t{0},
      al_at_c<0>(iv),
      pwfm,
      int64_t{0}
    );
    const auto dk = xa_air_opt_loop_disp(lp2, fx, AlMap{});
    const auto cx = std::vector<AlVal>{
      lp2,
      fx,
      al_at_c<2>(dk),
      al_at_c<1>(wa),
      al_at_c<1>(iv),
      al_at_c<2>(iv),
      hinv,
    };
    const auto inv_ok = (al_fx_add(al_len(hinv), npwf) == al_fx_sub(xa_list_len(hps), int64_t{1}));
    const auto plan = [&]() -> AlVal {
      if (!al_truthy(inv_ok)) {
        return nullptr;
      } else if (al_truthy(s2_p)) {
        return xa_air_opt_lv_s2_plan(wa, cx, c, int64_t{1});
      } else {
        return xa_air_opt_lv_s_plan(wa, cx, c, vf);
      }
    }();
    const auto p4 = [&]() -> AlVal {
      if ((!al_is_null(plan)) &&
        al_truthy(xa_air_opt_lv_w4_ety_p(al_at_c<0>(plan), al_at_c<2>(plan)))) {
        if (al_truthy(s2_p)) {
          return xa_air_opt_lv_s2_plan(wa, cx, c, int64_t{2});
        } else {
          return xa_air_opt_lv_s_plan(wa, cx, c, al_fx_mul(int64_t{2}, vf));
        }
      } else {
        return nullptr;
      }
    }();
    const auto plan4 = al_if(((!al_is_null(p4)) && al_truthy(xa_air_opt_lv_sub_p(al_at_c<3>(p4), al_at_c<3>(plan)))), [&]() { return p4; }, [&]() { return nullptr; });
    if (al_is_null(plan)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_u_slp(fn, fx, lp2, iv2, dk, cx, plan, wa, plan4);
    }
  }
}

/// True when a header parameter other than the IV (index `pidx`) is a loop-carried `f64` (not in `hinv`).
[[nodiscard]] AlVal xa_air_opt_lv_u_facc_p(auto hps, auto hinv, int64_t pidx, int64_t k) {
  if (al_is_null(hps)) {
    return nullptr;
  } else if ((!(k == pidx)) &&
    al_equal(al_nth(int64_t{1}, al_head(hps)), "f64") &&
    (!(al_has(hinv, al_nth(int64_t{0}, al_head(hps)))))) {
    return true;
  } else {
    return xa_air_opt_lv_u_facc_p(al_tail(hps), hinv, pidx, al_fx_add(k, int64_t{1}));
  }
}

/// Attempts the hot-path trace / SLP rewrite of the two-latch loop headed by `h`.
[[nodiscard]] AlVal xa_air_opt_lv_u_try(auto fn, auto fx, int64_t h) {
  const auto g = al_if(al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "acr-preempt")), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_u_guard(h, fx); });
  const auto lp0 = al_if(al_is_null(g), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_u_rec(h, g, fx); });
  const auto iv = al_if((al_is_null(lp0) || al_eq(lp0, al_sym("entry"))), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_u_iv(lp0, g, fx); });
  const auto wa = al_if(al_is_null(iv), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_u_run(lp0, iv, fx, AlMap{}, AlMap{}); });
  if (al_eq(lp0, al_sym("entry"))) {
    return al_sym("entry");
  } else if (al_is_null(wa)) {
    return nullptr;
  } else {
    const auto lp = std::vector<AlVal>{
      al_at_c<0>(lp0),
      al_at_c<1>(lp0),
      al_at_c<2>(lp0),
      al_at_c<3>(lp0),
      al_at_c<4>(lp0),
      al_at_c<5>(lp0),
      al_at_c<8>(wa),
      al_at_c<7>(lp0),
    };
    const auto hps = xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), h));
    const auto hinv = xa_air_opt_lv_u_hinv(hps, al_at_c<6>(lp), int64_t{0}, al_at_c<0>(iv), AlMap{});
    const auto dk = xa_air_opt_loop_disp(lp, fx, AlMap{});
    const auto cx = std::vector<AlVal>{
      lp,
      fx,
      al_at_c<2>(dk),
      al_at_c<1>(wa),
      al_at_c<1>(iv),
      al_at_c<2>(iv),
      hinv,
    };
    const auto plan = al_if((al_len(hinv) == al_fx_sub(xa_list_len(hps), int64_t{1})), [&]() { return xa_air_opt_lv_slp_plan(wa, cx); }, [&]() { return nullptr; });
    const auto p4a = xa_air_opt_lv_w4_plan(plan);
    const auto p4b = al_if((!al_is_null(p4a)), [&]() { return p4a; }, [&]() { return xa_air_opt_lv_w4_s2_plan(plan, wa, cx, iv); });
    const auto p4 = al_if(((!al_is_null(p4b)) && al_truthy(xa_air_opt_lv_sub_p(al_at_c<3>(p4b), al_at_c<3>(plan)))), [&]() { return p4b; }, [&]() { return nullptr; });
    const auto r = al_if(al_is_null(plan), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_u_slp(fn, fx, lp, iv, dk, cx, plan, wa, p4); });
    if (!al_is_null(r)) {
      return r;
    } else if ((!al_is_null(plan)) && al_is_null(al_tail(al_at_c<2>(plan)))) {
      return nullptr;
    } else if (al_is_null(al_at_c<5>(wa)) ||
      al_truthy(xa_air_opt_lv_u_facc_p(hps, hinv, al_at_c<0>(iv), int64_t{0}))) {
      return nullptr;
    } else {
      return xa_air_opt_lv_u_build(fn, fx, lp, iv, dk, cx, nullptr, wa, nullptr);
    }
  }
}

/// True when `insts[i..n)` contains a `call.rt` to an `rt_ffi_*` routine.
// local
[[nodiscard]] AlVal xa_air_opt_loop_ffi_has_rt_p(auto insts, int64_t i, int64_t n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    if (al_equal(op, "call.rt") &&
      al_truthy([&]() -> AlVal {
        const auto cn = xa_air_v_callee_name(xa_air_inst_args(ins));
        return (al_is_str(cn) && al_string_eq_at(cn, int64_t{0}, "rt_ffi_"));
      }())) {
      return true;
    } else {
      return xa_air_opt_loop_ffi_has_rt_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// True when block id `bid` is a cold block containing a `call.rt rt_ffi_*`.
[[nodiscard]] AlVal xa_air_opt_loop_ffi_cold_p(auto bid, auto blocks) {
  if (!al_is_int(bid)) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, bid);
    const auto insts = xa_air_blk_insts(blk);
    return al_and(
      xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"),
      [&]() -> AlVal {
        return xa_air_opt_loop_ffi_has_rt_p(insts, int64_t{0}, al_len(insts));
      }
    );
  }
}

/// Returns `(op . need-fix-p)` when `a` is an invariant `i64` (already materializable, `need-fix-p = nil`) or
/// `(l.val.bits pv)` for an invariant `val` var `pv` (`need-fix-p = t`), else nil.
// local
[[nodiscard]] AlVal xa_air_opt_loop_ffi_inv_wp(auto a, auto lp, auto fx) {
  if (al_truthy(xa_air_opt_loop_inv_i64_p(a, lp, fx))) {
    return al_cons(a, nullptr);
  } else if (al_equal(xa_air_opt_loop_def_op(a, fx), "l.val.bits") &&
    al_truthy([&]() -> AlVal {
      const auto va = al_head(xa_air_opt_loop_def_args(a, fx));
      return al_and(
        xa_air_opt_licm_var_p(va),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_air_opt_licm_type_of(al_nth(int64_t{1}, va), al_at_c<2>(fx)), "val"),
            [&]() -> AlVal {
              return xa_air_opt_loop_inv_p(va, lp, fx);
            }
          );
        }
      );
    }())) {
    return al_cons(al_head(xa_air_opt_loop_def_args(a, fx)), true);
  } else {
    return nullptr;
  }
}

/// True when operand `a` is `(l.tc.load (type i64) (sym sandbox))`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_ffi_sb_op_p(auto a, auto fx) {
  const auto ins = al_if(al_truthy(xa_air_opt_licm_var_p(a)), [&]() { return xa_air_opt_loop_def(al_nth(int64_t{1}, a), fx); }, [&]() { return nullptr; });
  return al_and(
    (!al_is_null(ins)),
    [&]() -> AlVal {
      return xa_air_opt_licm_sandbox_tc_p(
        xa_air_opt_licm_opstr(xa_air_inst_op(ins)),
        xa_air_inst_args(ins)
      );
    }
  );
}

/// Match `(l.add a0 a1)` as `(wp-spec . wo-spec)` with one invariant base and one linear offset (`sar = nil`, <= 1 term).
// local
[[nodiscard]] AlVal xa_air_opt_loop_ffi_sum_parts(auto a0, auto a1, auto lp, auto iv, auto fx) {
  const auto w0 = xa_air_opt_loop_ffi_inv_wp(a0, lp, fx);
  const auto s1 = al_if(al_is_null(w0), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_idx(a1, lp, iv, fx); });
  if ((!al_is_null(s1)) &&
    (!(al_truthy(al_nth(int64_t{2}, s1)))) &&
    (xa_list_len(al_nth(int64_t{2}, al_nth(int64_t{0}, s1))) <= int64_t{1})) {
    return al_cons(w0, s1);
  } else {
    const auto w1 = xa_air_opt_loop_ffi_inv_wp(a1, lp, fx);
    const auto s0 = al_if(al_is_null(w1), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_idx(a0, lp, iv, fx); });
    if ((!al_is_null(s0)) &&
      (!(al_truthy(al_nth(int64_t{2}, s0)))) &&
      (xa_list_len(al_nth(int64_t{2}, al_nth(int64_t{0}, s0))) <= int64_t{1})) {
      return al_cons(w1, s0);
    } else {
      return nullptr;
    }
  }
}

/// Inspect non-cold body block `b` for an FFI guard branching to a cold `rt_ffi_*` block: returns `(kind bid pass-arm
/// wp-spec extra)` or nil.
[[nodiscard]] AlVal xa_air_opt_loop_ffi_check(auto b, auto lp, auto iv, auto fx) {
  const auto blocks = al_at_c<0>(fx);
  const auto blkidx = al_at_c<1>(fx);
  const auto term = xa_air_blk_term(al_vec_ref(blocks, b));
  const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  const auto c = [&]() -> AlVal {
    if ((!al_is_null(term)) &&
      al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br") &&
      (xa_list_len(targs) == int64_t{3}) &&
      al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, targs)))) {
      return al_nth(int64_t{0}, targs);
    } else {
      return nullptr;
    }
  }();
  const auto cop = al_if(al_is_null(c), [&]() { return ""; }, [&]() { return xa_air_opt_loop_def_op(c, fx); });
  const auto ca = al_if(al_is_null(c), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_def_args(c, fx); });
  const auto tbid = al_if(al_is_null(c), [&]() { return nullptr; }, [&]() { return al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{1}, targs))); });
  const auto fbid = al_if(al_is_null(c), [&]() { return nullptr; }, [&]() { return al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{2}, targs))); });
  if (al_is_null(c) || (!(xa_list_len(ca) == int64_t{2}))) {
    return nullptr;
  } else if (al_equal(cop, "l.eq") &&
    al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, ca)), int64_t{2}) &&
    al_truthy(xa_air_opt_loop_ffi_sb_op_p(al_nth(int64_t{0}, ca), fx)) &&
    al_truthy(xa_air_opt_loop_ffi_cold_p(tbid, blocks))) {
    return al_list(al_sym("sb"), b, int64_t{2}, nullptr, nullptr);
  } else if (al_equal(cop, "l.ne") &&
    al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, ca)), int64_t{2}) &&
    al_truthy(xa_air_opt_loop_ffi_sb_op_p(al_nth(int64_t{0}, ca), fx)) &&
    al_truthy(xa_air_opt_loop_ffi_cold_p(fbid, blocks))) {
    return al_list(al_sym("sb"), b, int64_t{1}, nullptr, nullptr);
  } else if (!(al_truthy(xa_air_opt_loop_ffi_cold_p(fbid, blocks)))) {
    return nullptr;
  } else if (al_equal(cop, "l.eq") &&
    al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, ca)), int64_t{0}) &&
    al_equal(xa_air_opt_loop_def_op(al_nth(int64_t{0}, ca), fx), "l.and") &&
    al_truthy([&]() -> AlVal {
      const auto aa = xa_air_opt_loop_def_args(al_nth(int64_t{0}, ca), fx);
      return ((xa_list_len(aa) == int64_t{2}) &&
        al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, aa)), int64_t{7}));
    }())) {
    const auto ws = xa_air_opt_loop_ffi_inv_wp(
      al_nth(int64_t{0}, xa_air_opt_loop_def_args(al_nth(int64_t{0}, ca), fx)),
      lp,
      fx
    );
    if (al_is_null(ws)) {
      return nullptr;
    } else {
      return al_list(al_sym("fix"), b, int64_t{1}, ws, nullptr);
    }
  } else if ((al_equal(cop, "l.gt") || al_equal(cop, "l.ge")) &&
    al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, ca)), int64_t{0})) {
    const auto lhs = al_nth(int64_t{0}, ca);
    const auto ge_p = al_equal(cop, "l.ge");
    const auto ws = xa_air_opt_loop_ffi_inv_wp(lhs, lp, fx);
    if (!al_is_null(ws)) {
      return al_list(al_sym("pos"), b, int64_t{1}, ws, ge_p);
    } else if (al_equal(xa_air_opt_loop_def_op(lhs, fx), "l.add") &&
      (xa_list_len(xa_air_opt_loop_def_args(lhs, fx)) == int64_t{2})) {
      const auto la = xa_air_opt_loop_def_args(lhs, fx);
      const auto sp = xa_air_opt_loop_ffi_sum_parts(
        al_nth(int64_t{0}, la),
        al_nth(int64_t{1}, la),
        lp,
        iv,
        fx
      );
      if (al_is_null(sp)) {
        return nullptr;
      } else {
        return al_list(al_sym("sum"), b, int64_t{1}, al_head(sp), al_list(al_tail(sp), ge_p));
      }
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Collect FFI guards across non-cold body blocks dominated by the loop guard's continuing arm (up to 64).
[[nodiscard]] AlVal xa_air_opt_loop_ffi_checks(auto bids, auto lp, auto iv, auto fx, auto acc) {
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
    return xa_air_opt_loop_ffi_checks(al_tail(bids), lp, iv, fx, acc);
  } else {
    const auto ck = xa_air_opt_loop_ffi_check(al_head(bids), lp, iv, fx);
    return xa_air_opt_loop_ffi_checks(
      al_tail(bids),
      lp,
      iv,
      fx,
      al_if(al_is_null(ck), [&]() { return acc; }, [&]() { return al_cons(ck, acc); })
    );
  }
}

/// Record each FFI guard's forced pass arm in forcing map `m`.
[[nodiscard]] AlVal xa_air_opt_loop_ffi_fmap(auto fcks, auto m) {
  if (al_is_null(fcks)) {
    return m;
  } else {
    return xa_air_opt_loop_ffi_fmap(
      al_tail(fcks),
      al_put(m, al_nth(int64_t{1}, al_head(fcks)), al_nth(int64_t{2}, al_head(fcks)))
    );
  }
}

/// Force each FFI guard block in cloned blocks `cblks` to jump along its pass arm.
[[nodiscard]] AlVal xa_air_opt_loop_ffi_force(auto fcks, auto cblks, auto blocks, auto bmap) {
  if (al_is_null(fcks)) {
    return cblks;
  } else {
    const auto fc = al_head(fcks);
    return xa_air_opt_loop_ffi_force(
      al_tail(fcks),
      xa_air_opt_loop_force(
        cblks,
        al_list(al_nth(int64_t{1}, fc)),
        blocks,
        bmap,
        al_nth(int64_t{2}, fc)
      ),
      blocks,
      bmap
    );
  }
}

/// Materialize FFI base `ws = (op . need-fix-p)` into dispatch state `st`, adding `mwp & 7 == 0` when `need-fix-p`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_ffi_mat_wp(auto ws, auto lp, auto fx, auto am, auto st) {
  const auto r = xa_air_opt_loop_mat(al_head(ws), lp, fx, am, al_at_c<2>(st), int64_t{0});
  if (al_is_null(r)) {
    return nullptr;
  } else {
    const auto st1 = std::vector<AlVal>{al_at_c<0>(st), al_at_c<1>(st), al_tail(r)};
    if (!al_truthy(al_tail(ws))) {
      return al_cons(al_head(r), st1);
    } else {
      const auto vb = xa_air_opt_loop_semit(st1, "lv_fw", "i64", "l.val.bits", al_list(al_head(r)), fx);
      const auto tg = xa_air_opt_loop_semit(
        al_tail(vb),
        "lv_ft",
        "i64",
        "l.and",
        al_list(al_head(vb), al_list(al_sym("imm-i"), int64_t{7})),
        fx
      );
      const auto st2 = xa_air_opt_loop_good(
        "l.eq",
        al_head(tg),
        al_list(al_sym("imm-i"), int64_t{0}),
        al_tail(tg),
        fx
      );
      return al_cons(al_head(vb), st2);
    }
  }
}

/// Emit dispatch check for one FFI guard `fc` into `(st . seen)`, or nil if an operand cannot materialize.
// local
[[nodiscard]] AlVal xa_air_opt_loop_ffi_cond1(auto fc, auto lp, [[maybe_unused]] auto iv, auto fx, auto am, auto ep, auto st, auto seen) {
  const auto k = al_nth(int64_t{0}, fc);
  if (al_eq(k, al_sym("sb"))) {
    if (al_has(seen, "sb")) {
      return al_cons(st, seen);
    } else {
      const auto sb = xa_air_opt_loop_semit(
        st,
        "lv_sb",
        "i64",
        "l.tc.load",
        al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("imm-sym"), "sandbox")),
        fx
      );
      const auto st1 = xa_air_opt_loop_good(
        "l.ne",
        al_head(sb),
        al_list(al_sym("imm-i"), int64_t{2}),
        al_tail(sb),
        fx
      );
      return al_cons(st1, al_put(seen, "sb", true));
    }
  } else if (al_eq(k, al_sym("fix"))) {
    const auto mw = xa_air_opt_loop_ffi_mat_wp(al_nth(int64_t{3}, fc), lp, fx, am, st);
    if (al_is_null(mw)) {
      return nullptr;
    } else {
      const auto key = al_cat("fx:", al_str(al_head(mw)));
      if (al_has(seen, key)) {
        return al_cons(al_tail(mw), seen);
      } else {
        const auto tg = xa_air_opt_loop_semit(
          al_tail(mw),
          "lv_ft",
          "i64",
          "l.and",
          al_list(al_head(mw), al_list(al_sym("imm-i"), int64_t{7})),
          fx
        );
        const auto st1 = xa_air_opt_loop_good(
          "l.eq",
          al_head(tg),
          al_list(al_sym("imm-i"), int64_t{0}),
          al_tail(tg),
          fx
        );
        return al_cons(st1, al_put(seen, key, true));
      }
    }
  } else if (al_eq(k, al_sym("pos"))) {
    const auto mw = xa_air_opt_loop_ffi_mat_wp(al_nth(int64_t{3}, fc), lp, fx, am, st);
    if (al_is_null(mw)) {
      return nullptr;
    } else {
      const auto op = (al_truthy(al_nth(int64_t{4}, fc)) ? "l.ge" : "l.gt");
      const auto key = al_cat(op, al_cat(":", al_str(al_head(mw))));
      if (al_has(seen, key)) {
        return al_cons(al_tail(mw), seen);
      } else {
        return al_cons(xa_air_opt_loop_good(
          op,
          al_head(mw),
          al_list(al_sym("imm-i"), int64_t{0}),
          al_tail(mw),
          fx
        ), al_put(seen, key, true));
      }
    }
  } else {
    const auto mw = xa_air_opt_loop_ffi_mat_wp(al_nth(int64_t{3}, fc), lp, fx, am, st);
    const auto sp = al_nth(int64_t{0}, al_nth(int64_t{4}, fc));
    const auto ge_p = al_nth(int64_t{1}, al_nth(int64_t{4}, fc));
    const auto l = al_nth(int64_t{0}, sp);
    const auto rs = [&]() -> AlVal {
      if (al_is_null(mw) || al_is_null(al_nth(int64_t{1}, l))) {
        if (al_is_null(mw)) {
          return nullptr;
        } else {
          return al_cons(nullptr, al_at_c<2>(al_tail(mw)));
        }
      } else {
        return xa_air_opt_loop_mat(
          al_nth(int64_t{1}, l),
          lp,
          fx,
          am,
          al_at_c<2>(al_tail(mw)),
          int64_t{0}
        );
      }
    }();
    const auto rt = al_if(al_is_null(rs), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_mat_ts(al_nth(int64_t{2}, l), lp, fx, am, al_tail(rs), nullptr); });
    if (al_is_null(rt)) {
      return nullptr;
    } else {
      const auto st0 = std::vector<AlVal>{al_at_c<0>(al_tail(mw)), al_at_c<1>(al_tail(mw)), al_tail(rt)};
      const auto sv = al_head(rs);
      const auto s = al_nth(int64_t{0}, l);
      const auto bx = al_eq(al_nth(int64_t{1}, sp), al_sym("x"));
      const auto st1 = al_if(al_is_null(sv), [&]() { return st0; }, [&]() { return xa_air_opt_loop_good("l.ge", sv, al_list(al_sym("imm-i"), int64_t{0}), st0, fx); });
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
      const auto tt = xa_air_opt_loop_tsum(al_head(rt), nullptr, al_tail(w1), fx);
      const auto lo = xa_air_opt_loop_gend(
        al_head(al_if((s < int64_t{0}), [&]() { return w1; }, [&]() { return w0; })),
        s,
        al_head(tt),
        al_nth(int64_t{3}, l),
        nullptr,
        al_tail(tt),
        fx
      );
      const auto hi = xa_air_opt_loop_gend(
        al_head(al_if((s < int64_t{0}), [&]() { return w0; }, [&]() { return w1; })),
        s,
        al_head(tt),
        al_nth(int64_t{3}, l),
        nullptr,
        al_tail(lo),
        fx
      );
      const auto sl = xa_air_opt_loop_ovf("l.add.ovf", al_head(mw), al_head(lo), al_tail(hi), fx);
      const auto sh = xa_air_opt_loop_ovf("l.add.ovf", al_head(mw), al_head(hi), al_tail(sl), fx);
      const auto op = (al_truthy(ge_p) ? "l.ge" : "l.gt");
      const auto st2 = xa_air_opt_loop_good(
        op,
        al_head(sh),
        al_list(al_sym("imm-i"), int64_t{0}),
        xa_air_opt_loop_good(
          op,
          al_head(sl),
          al_list(al_sym("imm-i"), int64_t{0}),
          al_tail(sh),
          fx
        ),
        fx
      );
      return al_cons(st2, seen);
    }
  }
}

/// Emit dispatch checks for all FFI guards `fcks` into `st`, returning updated state or nil.
[[nodiscard]] AlVal xa_air_opt_loop_ffi_conds(auto fcks, auto lp, auto iv, auto fx, auto am, auto ep, auto st, auto seen) {
  if (al_is_null(fcks) || al_is_null(st)) {
    return st;
  } else {
    const auto r = xa_air_opt_loop_ffi_cond1(al_head(fcks), lp, iv, fx, am, ep, st, seen);
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xa_air_opt_loop_ffi_conds(al_tail(fcks), lp, iv, fx, am, ep, al_head(r), al_tail(r));
    }
  }
}

/// True when `args` forwards `ps` unchanged (`((var p0) ... (var pk))`) and (when `uses` is non-nil) every param has
/// at most one operand use.
[[nodiscard]] AlVal xa_air_opt_lv_id_fwd_p(auto ps, auto args, auto uses) {
  if (al_is_null(ps) && al_is_null(args)) {
    return true;
  } else if (al_is_null(ps) || al_is_null(args)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto pn = xa_air_v_param_name(al_head(ps));
    return al_and(
      al_equal(al_head(args), al_list(al_sym("var"), pn)),
      [&]() -> AlVal {
        return al_or(
          al_is_null(uses),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto c = al_get(uses, pn);
              return (al_is_int(c) && (c <= int64_t{1}));
            }();
          }
        );
      }
    );
  }())) {
    return xa_air_opt_lv_id_fwd_p(al_tail(ps), al_tail(args), uses);
  } else {
    return nullptr;
  }
}

/// True when any non-entry block has parameters, 0 insts, no attrs, and a `jump` forwarding its params unchanged.
[[nodiscard]] AlVal xa_air_opt_lv_any_tramp_p(auto blocks, auto b, auto nb) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto ps = xa_air_blk_params(blk);
    const auto term = xa_air_blk_term(blk);
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    if (al_is_pair(ps) &&
      (xa_air_v_ninsts(xa_air_blk_insts(blk)) == int64_t{0}) &&
      al_is_null(xa_air_blk_attrs(blk)) &&
      (!al_is_null(term)) &&
      al_equal(al_str(xa_air_term_op(term)), "jump") &&
      al_is_pair(targs) &&
      al_is_null(al_tail(targs)) &&
      al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("blk-ref")) &&
      al_truthy(xa_air_opt_lv_id_fwd_p(ps, xa_air_v_op_arg2(al_head(targs)), nullptr))) {
      return true;
    } else {
      return xa_air_opt_lv_any_tramp_p(blocks, al_fx_add(b, int64_t{1}), nb);
    }
  }
}

/// Map of back-edge identity jump trampolines `B -> T`.
[[nodiscard]] AlVal xa_air_opt_lv_id_tramps(auto blocks, auto b, auto nb, auto idom, auto irr, auto uses, auto blkidx, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto ps = xa_air_blk_params(blk);
    const auto term = xa_air_blk_term(blk);
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    const auto bref = [&]() -> AlVal {
      if (al_is_pair(ps) &&
        (!(al_has(irr, b))) &&
        (xa_air_v_ninsts(xa_air_blk_insts(blk)) == int64_t{0}) &&
        al_is_null(xa_air_blk_attrs(blk)) &&
        (!al_is_null(term)) &&
        al_equal(al_str(xa_air_term_op(term)), "jump") &&
        al_is_pair(targs) &&
        al_is_null(al_tail(targs)) &&
        al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("blk-ref"))) {
        return al_head(targs);
      } else {
        return nullptr;
      }
    }();
    const auto tn = al_if(al_is_null(bref), [&]() { return nullptr; }, [&]() { return xa_air_v_op_arg1(bref); });
    const auto ti = al_if(al_is_null(tn), [&]() { return nullptr; }, [&]() { return al_get(blkidx, tn); });
    return xa_air_opt_lv_id_tramps(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      idom,
      irr,
      uses,
      blkidx,
      [&]() -> AlVal {
        if (al_is_int(ti) &&
          (!(ti == b)) &&
          al_truthy(xa_air_v_dom_p(ti, b, idom)) &&
          al_truthy(xa_air_opt_lv_id_fwd_p(ps, xa_air_v_op_arg2(bref), uses))) {
          return al_put(m, xa_air_blk_name(blk), tn);
        } else {
          return m;
        }
      }()
    );
  }
}

/// Follows trampoline chains in `tm` from `nm` up to `left` steps; returns nil if a cycle or step cap is hit.
[[nodiscard]] AlVal xa_air_opt_lv_tramp_tgt(auto nm, auto tm, auto seen, int64_t left) {
  const auto nx = al_get(tm, nm);
  if (al_is_null(nx)) {
    return nm;
  } else if ((left <= int64_t{0}) || al_has(seen, nx)) {
    return nullptr;
  } else {
    return xa_air_opt_lv_tramp_tgt(nx, tm, al_put(seen, nm, true), al_fx_sub(left, int64_t{1}));
  }
}

/// Resolves every key `ks` of `tm` to its final target, dropping any cycle or self-mapping entry.
[[nodiscard]] AlVal xa_air_opt_lv_tramp_res(auto ks, auto tm, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto t1 = xa_air_opt_lv_tramp_tgt(
      al_head(ks),
      tm,
      al_put(AlMap{}, al_head(ks), true),
      int64_t{16}
    );
    return xa_air_opt_lv_tramp_res(
      al_tail(ks),
      tm,
      al_if((al_is_null(t1) || al_equal(t1, al_head(ks))), [&]() { return acc; }, [&]() { return al_put(acc, al_head(ks), t1); })
    );
  }
}

/// Retargets terminators of `blocks[b..nb-1]` through trampoline map `tm`.
[[nodiscard]] AlVal xa_air_opt_lv_tramp_rw(auto blocks, auto b, auto nb, auto tm, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_opt_lv_tramp_rw(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      tm,
      al_cons(xa_air_opt_loop_retarget(al_vec_ref(blocks, b), tm, nullptr, nullptr), acc)
    );
  }
}

/// Collapses back-edge parameterized identity jump trampolines (merged-latch forwarders left by loop BCE).
[[nodiscard]] AlVal xa_air_opt_lv_id_tramp_fn(auto fn) {
  const auto b0 = xa_air_fn_blocks(fn);
  const auto n0 = (al_is_vec(b0) ? al_len(b0) : int64_t{0});
  if ((n0 < int64_t{3}) ||
    (n0 > int64_t{600}) ||
    (!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    (!(al_truthy(xa_air_opt_lv_any_tramp_p(b0, int64_t{1}, n0))))) {
    return fn;
  } else {
    const auto pr0 = xa_air_opt_prune_unreachable_core(b0, xa_air_fn_blkidx(fn));
    const auto f0 = al_if(al_truthy(al_nth(int64_t{2}, pr0)), [&]() { return xa_air_opt_rebuild_fn(fn, al_head(pr0)); }, [&]() { return fn; });
    const auto blks = xa_air_fn_blocks(f0);
    const auto nb = al_len(blks);
    const auto bi = xa_air_fn_blkidx(f0);
    const auto cfg = xa_air_pwf_cfg(blks, int64_t{0}, nb, bi, AlMap{}, AlMap{});
    const auto idom = al_nth(int64_t{2}, xa_air_opt_blks_pri(blks, bi));
    const auto tm0 = xa_air_opt_lv_id_tramps(
      blks,
      int64_t{1},
      nb,
      idom,
      al_tail(cfg),
      xa_air_pwf_uses(blks, int64_t{0}, nb, AlMap{}),
      bi,
      AlMap{}
    );
    const auto tm = al_if((al_len(tm0) == int64_t{0}), [&]() { return tm0; }, [&]() { return xa_air_opt_lv_tramp_res(al_map_keys(tm0), tm0, AlMap{}); });
    if (al_len(tm) == int64_t{0}) {
      return fn;
    } else {
      const auto f1 = xa_air_opt_rebuild_fn(f0, xa_air_opt_lv_tramp_rw(blks, int64_t{0}, nb, tm, nullptr));
      const auto pr1 = xa_air_opt_prune_unreachable_core(xa_air_fn_blocks(f1), xa_air_fn_blkidx(f1));
      const auto f2 = al_if(al_truthy(al_nth(int64_t{2}, pr1)), [&]() { return xa_air_opt_rebuild_fn(f1, al_head(pr1)); }, [&]() { return f1; });
      if (al_truthy(xa_air_opt_loop_fn_ok_p(f2))) {
        return f2;
      } else {
        return fn;
      }
    }
  }
}

/// Emit a `(vec f64 2)` tree `nd` inside the loop body, memoizing loads in `ms[2]`: `(op . ms)`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_fr_emit_tree(auto nd, auto off, auto lmap, auto smap, auto vty, auto ms, auto fx) {
  const auto tg = al_head(nd);
  if (al_eq(tg, al_sym("sc"))) {
    return al_cons(al_get(smap, al_str(al_nth(int64_t{1}, nd))), ms);
  } else if (al_eq(tg, al_sym("ld"))) {
    const auto k = al_str(al_cons(al_nth(int64_t{1}, nd), al_nth(int64_t{2}, nd)));
    if (al_has(al_at_c<2>(ms), k)) {
      return al_cons(al_get(al_at_c<2>(ms), k), ms);
    } else {
      const auto ent = al_get(lmap, k);
      const auto bo = al_if(al_is_null(al_tail(ent)), [&]() { return al_cons(off, ms); }, [&]() { return xa_air_opt_loop_emit(ms, "lv_lo", "i64", "l.add", al_list(off, al_tail(ent)), fx); });
      const auto ld = xa_air_opt_loop_emit(
        al_tail(bo),
        "lv_vl",
        vty,
        "v.load",
        al_list(al_list(al_sym("imm-type"), vty), al_head(ent), al_head(bo)),
        fx
      );
      return al_cons(al_head(ld), std::vector<AlVal>{
        al_at_c<0>(al_tail(ld)),
        al_at_c<1>(al_tail(ld)),
        al_put(al_at_c<2>(al_tail(ld)), k, al_head(ld)),
      });
    }
  } else {
    return xa_air_opt_lv_fr_emit_op(nd, off, lmap, smap, vty, ms, fx);
  }
}

/// Arithmetic node emitter for `xa-air-opt-lv-fr-emit-tree` (mutual helper, zero non-tail self-recursion).
// local
[[nodiscard]] AlVal xa_air_opt_lv_fr_emit_op(auto nd, auto off, auto lmap, auto smap, auto vty, auto ms, auto fx) {
  const auto tg = al_head(nd);
  if (al_eq(tg, al_sym("un"))) {
    const auto rx = xa_air_opt_lv_fr_emit_tree(al_nth(int64_t{2}, nd), off, lmap, smap, vty, ms, fx);
    return xa_air_opt_loop_emit(
      al_tail(rx),
      "lv_vo",
      vty,
      al_nth(int64_t{1}, nd),
      al_list(al_head(rx)),
      fx
    );
  } else if (al_eq(tg, al_sym("bin"))) {
    const auto rx = xa_air_opt_lv_fr_emit_tree(al_nth(int64_t{2}, nd), off, lmap, smap, vty, ms, fx);
    const auto ry = xa_air_opt_lv_fr_emit_tree(
      al_nth(int64_t{3}, nd),
      off,
      lmap,
      smap,
      vty,
      al_tail(rx),
      fx
    );
    return xa_air_opt_loop_emit(
      al_tail(ry),
      "lv_vo",
      vty,
      al_nth(int64_t{1}, nd),
      al_list(al_head(rx), al_head(ry)),
      fx
    );
  } else {
    const auto rx = xa_air_opt_lv_fr_emit_tree(al_nth(int64_t{1}, nd), off, lmap, smap, vty, ms, fx);
    const auto ry = xa_air_opt_lv_fr_emit_tree(
      al_nth(int64_t{2}, nd),
      off,
      lmap,
      smap,
      vty,
      al_tail(rx),
      fx
    );
    const auto rz = xa_air_opt_lv_fr_emit_tree(
      al_nth(int64_t{3}, nd),
      off,
      lmap,
      smap,
      vty,
      al_tail(ry),
      fx
    );
    return xa_air_opt_loop_emit(
      al_tail(rz),
      "lv_vf",
      vty,
      "v.fma",
      al_list(al_head(rx), al_head(ry), al_head(rz)),
      fx
    );
  }
}

/// Preheader init & bit-equality guards for Mode A pairs `prs`: `(list conds vinits ms)`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_fr_a_inits(auto prs, auto dps, auto vty, auto conds, auto vinits, auto ms, auto fx) {
  if (al_is_null(prs)) {
    return al_list(conds, al_reverse(vinits), ms);
  } else {
    const auto a0 = al_nth(al_nth(int64_t{0}, al_head(prs)), dps);
    const auto a1 = al_nth(al_nth(int64_t{1}, al_head(prs)), dps);
    const auto b0 = xa_air_opt_loop_emit(
      ms,
      "lv_b0",
      "i64",
      "l.bitcast",
      al_list(al_list(al_sym("imm-type"), "i64"), a0),
      fx
    );
    const auto b1 = xa_air_opt_loop_emit(
      al_tail(b0),
      "lv_b1",
      "i64",
      "l.bitcast",
      al_list(al_list(al_sym("imm-type"), "i64"), a1),
      fx
    );
    const auto eq = xa_air_opt_loop_emit(
      al_tail(b1),
      "lv_eq",
      "b1",
      "l.eq",
      al_list(al_head(b0), al_head(b1)),
      fx
    );
    const auto vi = xa_air_opt_loop_emit(
      al_tail(eq),
      "lv_vi",
      vty,
      "v.broadcast",
      al_list(al_list(al_sym("imm-type"), vty), a0),
      fx
    );
    return xa_air_opt_lv_fr_a_inits(
      al_tail(prs),
      dps,
      vty,
      al_cons(al_head(eq), conds),
      al_cons(al_head(vi), vinits),
      al_tail(vi),
      fx
    );
  }
}

/// Emit Mode A body updates for pairs `prs` over vector acc vars `evars`: `(rev-new-vas . ms)`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_fr_a_steps(auto prs, auto evars, auto off, auto lmap, auto smap, auto vty, auto ms, auto fx, auto acc) {
  if (al_is_null(prs)) {
    return al_cons(al_reverse(acc), ms);
  } else {
    const auto u = al_nth(int64_t{2}, al_head(prs));
    const auto va = al_head(evars);
    const auto r = [&]() -> AlVal {
      if (al_eq(al_head(u), al_sym("ufma"))) {
        const auto rx = xa_air_opt_lv_fr_emit_tree(al_nth(int64_t{1}, u), off, lmap, smap, vty, ms, fx);
        const auto ry = xa_air_opt_lv_fr_emit_tree(al_nth(int64_t{2}, u), off, lmap, smap, vty, al_tail(rx), fx);
        return xa_air_opt_loop_emit(
          al_tail(ry),
          "lv_va",
          vty,
          "v.fma",
          al_list(al_head(rx), al_head(ry), va),
          fx
        );
      } else {
        const auto rt = xa_air_opt_lv_fr_emit_tree(al_nth(int64_t{3}, u), off, lmap, smap, vty, ms, fx);
        const auto as = al_if(al_truthy(al_nth(int64_t{2}, u)), [&]() { return al_list(va, al_head(rt)); }, [&]() { return al_list(al_head(rt), va); });
        return xa_air_opt_loop_emit(al_tail(rt), "lv_va", vty, al_nth(int64_t{1}, u), as, fx);
      }
    }();
    return xa_air_opt_lv_fr_a_steps(
      al_tail(prs),
      al_tail(evars),
      off,
      lmap,
      smap,
      vty,
      al_tail(r),
      fx,
      al_cons(al_head(r), acc)
    );
  }
}

/// Emit Mode B body updates (exact lane 0 then lane 1 fold) for `bspecs`: `(hvars' . ms)`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_fr_b_steps(auto bspecs, auto hvars, auto off, auto lmap, auto smap, auto vty, auto ms, auto fx) {
  if (al_is_null(bspecs)) {
    return al_cons(hvars, ms);
  } else {
    const auto sp = al_head(bspecs);
    const auto k = al_nth(int64_t{0}, sp);
    const auto sop = al_nth(int64_t{1}, sp);
    const auto af = al_nth(int64_t{2}, sp);
    const auto ak = al_nth(k, hvars);
    const auto rt = xa_air_opt_lv_fr_emit_tree(al_nth(int64_t{3}, sp), off, lmap, smap, vty, ms, fx);
    const auto e0 = xa_air_opt_loop_emit(
      al_tail(rt),
      "lv_e0",
      "f64",
      "v.extract",
      al_list(
        al_list(al_sym("imm-type"), "f64"),
        al_head(rt),
        al_list(al_sym("imm-i"), int64_t{0})
      ),
      fx
    );
    const auto e1 = xa_air_opt_loop_emit(
      al_tail(e0),
      "lv_e1",
      "f64",
      "v.extract",
      al_list(
        al_list(al_sym("imm-type"), "f64"),
        al_head(rt),
        al_list(al_sym("imm-i"), int64_t{1})
      ),
      fx
    );
    const auto a1 = xa_air_opt_loop_emit(
      al_tail(e1),
      "lv_a1",
      "f64",
      sop,
      al_if(al_truthy(af), [&]() { return al_list(ak, al_head(e0)); }, [&]() { return al_list(al_head(e0), ak); }),
      fx
    );
    const auto a2 = xa_air_opt_loop_emit(
      al_tail(a1),
      "lv_a2",
      "f64",
      sop,
      al_if(al_truthy(af), [&]() { return al_list(al_head(a1), al_head(e1)); }, [&]() { return al_list(al_head(e1), al_head(a1)); }),
      fx
    );
    return xa_air_opt_lv_fr_b_steps(
      al_tail(bspecs),
      xa_air_opt_lv_set_nth(hvars, k, al_head(a2), int64_t{0}, nullptr),
      off,
      lmap,
      smap,
      vty,
      al_tail(a2),
      fx
    );
  }
}

/// Set every cache index in `cidxs` of `hvs` to `nl`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_fr_zero_caches(auto cidxs, auto hvs, auto nl) {
  if (al_is_null(cidxs)) {
    return hvs;
  } else {
    return xa_air_opt_lv_fr_zero_caches(
      al_tail(cidxs),
      xa_air_opt_lv_set_nth(hvs, al_head(cidxs), nl, int64_t{0}, nullptr),
      nl
    );
  }
}

/// Extract lanes 0 and 1 of each Mode A exit vector acc `evars` into `hvs`: `(hvs' . ms)`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_fr_a_ex(auto prs, auto evars, auto hvs, auto ms, auto fx) {
  if (al_is_null(prs)) {
    return al_cons(hvs, ms);
  } else {
    const auto p = al_head(prs);
    const auto e0 = xa_air_opt_loop_emit(
      ms,
      "lv_x0",
      "f64",
      "v.extract",
      al_list(
        al_list(al_sym("imm-type"), "f64"),
        al_head(evars),
        al_list(al_sym("imm-i"), int64_t{0})
      ),
      fx
    );
    const auto e1 = xa_air_opt_loop_emit(
      al_tail(e0),
      "lv_x1",
      "f64",
      "v.extract",
      al_list(
        al_list(al_sym("imm-type"), "f64"),
        al_head(evars),
        al_list(al_sym("imm-i"), int64_t{1})
      ),
      fx
    );
    const auto h1 = xa_air_opt_lv_set_nth(
      xa_air_opt_lv_set_nth(hvs, al_nth(int64_t{0}, p), al_head(e0), int64_t{0}, nullptr),
      al_nth(int64_t{1}, p),
      al_head(e1),
      int64_t{0},
      nullptr
    );
    return xa_air_opt_lv_fr_a_ex(al_tail(prs), al_tail(evars), h1, al_tail(e1), fx);
  }
}

/// Allocate fresh `(name (vec f64 2))` header params for Mode A pairs: `(eps . taken)`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_fr_eps(auto prs, auto vty, auto fx, auto taken, auto acc) {
  if (al_is_null(prs)) {
    return al_cons(al_reverse(acc), taken);
  } else {
    const auto nm = xa_air_opt_licm_fresh("lv_va", "_", int64_t{0}, al_at_c<2>(fx), taken);
    return xa_air_opt_lv_fr_eps(
      al_tail(prs),
      vty,
      fx,
      al_put(taken, nm, true),
      al_cons(al_list(nm, vty), acc)
    );
  }
}

/// Emit Mode A or Mode B `(vec f64 2)` reduction loop with D1 trip-count fast filter and optional 2x body unroll (4 elems/iter).
// local
[[nodiscard]] AlVal xa_air_opt_lv_fr_emit(auto fn, auto fx, auto lp, auto iv, auto mode, auto specs, auto cidxs, auto lds, auto scs, int64_t nacc) {
  const auto vty = al_list(al_sym("vec"), "f64", int64_t{2});
  const auto unit = (al_truthy(al_at_c<2>(iv)) ? int64_t{8} : int64_t{1});
  const auto dk = xa_air_opt_loop_disp(lp, fx, AlMap{});
  const auto u2 = ((xa_list_len(lds) <= int64_t{4}) && (nacc <= int64_t{2}));
  const auto ve = (al_truthy(u2) ? int64_t{4} : int64_t{2});
  const auto min_e = (al_eq(mode, al_sym("b")) ? int64_t{32} : int64_t{16});
  const auto am = al_at_c<2>(dk);
  const auto b0 = xa_air_opt_loop_b0(iv, dk, xa_air_opt_loop_ms(al_at_c<3>(dk)), fx);
  const auto ml = xa_air_opt_loop_mat(al_at_c<4>(iv), lp, fx, am, al_tail(b0), int64_t{0});
  const auto vl = [&]() -> AlVal {
    if (al_is_null(ml)) {
      return nullptr;
    } else {
      return xa_air_opt_loop_emit2(
        al_tail(ml),
        "lv_vl",
        "i64",
        "lv_vo",
        "b1",
        "l.sub.ovf",
        al_list(al_head(ml), al_list(al_sym("imm-i"), al_fx_mul(ve, unit))),
        fx
      );
    }
  }();
  const auto ml2 = [&]() -> AlVal {
    if (al_is_null(vl)) {
      return nullptr;
    } else {
      return xa_air_opt_loop_emit2(
        al_nth(int64_t{2}, vl),
        "lv_ml",
        "i64",
        "lv_mo",
        "b1",
        "l.sub.ovf",
        al_list(al_head(ml), al_list(al_sym("imm-i"), al_fx_mul(min_e, unit))),
        fx
      );
    }
  }();
  const auto nf1 = [&]() -> AlVal {
    if (al_is_null(ml2)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_u_noflags(
        al_list(al_nth(int64_t{1}, vl), al_nth(int64_t{1}, ml2)),
        al_nth(int64_t{2}, ml2),
        fx,
        nullptr
      );
    }
  }();
  const auto c1 = [&]() -> AlVal {
    if (al_is_null(nf1)) {
      return nullptr;
    } else {
      return xa_air_opt_loop_emit(
        al_tail(nf1),
        "lv_ge",
        "b1",
        "l.le",
        al_list(al_head(b0), al_nth(int64_t{0}, ml2)),
        fx
      );
    }
  }();
  const auto a1 = al_if(al_is_null(c1), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_all(al_cons(al_head(c1), al_head(nf1)), al_tail(c1), fx); });
  const auto hl = [&]() -> AlVal {
    if (al_is_null(a1)) {
      return nullptr;
    } else {
      return xa_air_opt_loop_emit(
        xa_air_opt_loop_ms(al_at_c<1>(al_tail(a1))),
        "lv_hl",
        "i64",
        "l.add",
        al_list(
          al_nth(int64_t{0}, vl),
          al_list(al_sym("imm-i"), al_fx_mul(al_fx_sub(ve, int64_t{1}), unit))
        ),
        fx
      );
    }
  }();
  const auto cl = [&]() -> AlVal {
    if (al_is_null(hl)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_fr_chk_lds(
        lds,
        al_head(b0),
        al_head(hl),
        iv,
        lp,
        fx,
        am,
        nullptr,
        AlMap{},
        al_tail(hl)
      );
    }
  }();
  const auto sb = al_if(al_is_null(cl), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_fr_bcast(scs, vty, lp, fx, am, AlMap{}, al_nth(int64_t{2}, cl)); });
  if (al_is_null(sb)) {
    return nullptr;
  } else {
    const auto dps = xa_air_opt_loop_param_vars(al_at_c<1>(dk), nullptr);
    const auto ai = [&]() -> AlVal {
      if (al_eq(mode, al_sym("a"))) {
        return xa_air_opt_lv_fr_a_inits(
          specs,
          dps,
          vty,
          al_nth(int64_t{0}, cl),
          nullptr,
          al_tail(sb),
          fx
        );
      } else {
        return al_list(al_nth(int64_t{0}, cl), nullptr, al_tail(sb));
      }
    }();
    const auto all = xa_air_opt_loop_all(al_nth(int64_t{0}, ai), al_nth(int64_t{2}, ai), fx);
    const auto tk0 = al_at_c<1>(al_tail(all));
    const auto need_ex = (al_eq(mode, al_sym("a")) || al_is_pair(cidxs));
    const auto d2_nm = xa_air_opt_loop_fresh_blk(al_at_c<5>(lp), "_lve", int64_t{0}, al_at_c<1>(fx), tk0);
    const auto vb_nm = xa_air_opt_loop_fresh_blk(
      al_at_c<5>(lp),
      "_vb",
      int64_t{0},
      al_at_c<1>(fx),
      al_put(tk0, d2_nm, true)
    );
    const auto ve_nm = [&]() -> AlVal {
      if (al_truthy(need_ex)) {
        return xa_air_opt_loop_fresh_blk(
          al_at_c<5>(lp),
          "_ve",
          int64_t{0},
          al_at_c<1>(fx),
          al_put(al_put(tk0, d2_nm, true), vb_nm, true)
        );
      } else {
        return nullptr;
      }
    }();
    const auto tk1 = al_if(al_truthy(need_ex), [&]() { return al_put(al_put(al_put(tk0, d2_nm, true), vb_nm, true), ve_nm, true); }, [&]() { return al_put(al_put(tk0, d2_nm, true), vb_nm, true); });
    const auto epr = al_if(al_eq(mode, al_sym("a")), [&]() { return xa_air_opt_lv_fr_eps(specs, vty, fx, tk1, nullptr); }, [&]() { return al_cons(nullptr, tk1); });
    const auto vh = xa_air_opt_lv_mk_vhdr(
      lp,
      iv,
      fx,
      al_nth(int64_t{0}, vl),
      al_head(epr),
      vb_nm,
      ve_nm,
      al_tail(epr)
    );
    const auto off = xa_air_opt_lv_byte_off(
      al_nth(int64_t{4}, vh),
      iv,
      int64_t{8},
      int64_t{11},
      xa_air_opt_loop_ms(al_nth(int64_t{5}, vh)),
      fx
    );
    const auto st1 = [&]() -> AlVal {
      if (al_eq(mode, al_sym("a"))) {
        return xa_air_opt_lv_fr_a_steps(
          specs,
          al_nth(int64_t{3}, vh),
          al_head(off),
          al_nth(int64_t{1}, cl),
          al_head(sb),
          vty,
          al_tail(off),
          fx,
          nullptr
        );
      } else {
        return xa_air_opt_lv_fr_b_steps(
          specs,
          al_nth(int64_t{2}, vh),
          al_head(off),
          al_nth(int64_t{1}, cl),
          al_head(sb),
          vty,
          al_tail(off),
          fx
        );
      }
    }();
    const auto st = [&]() -> AlVal {
      if (!al_truthy(u2)) {
        return st1;
      } else {
        const auto m1 = std::vector<AlVal>{al_at_c<0>(al_tail(st1)), al_at_c<1>(al_tail(st1)), AlMap{}};
        const auto o2 = xa_air_opt_loop_emit(
          m1,
          "lv_o2",
          "i64",
          "l.add",
          al_list(al_head(off), al_list(al_sym("imm-i"), int64_t{16})),
          fx
        );
        if (al_eq(mode, al_sym("a"))) {
          return xa_air_opt_lv_fr_a_steps(
            specs,
            al_head(st1),
            al_head(o2),
            al_nth(int64_t{1}, cl),
            al_head(sb),
            vty,
            al_tail(o2),
            fx,
            nullptr
          );
        } else {
          return xa_air_opt_lv_fr_b_steps(
            specs,
            al_head(st1),
            al_head(o2),
            al_nth(int64_t{1}, cl),
            al_head(sb),
            vty,
            al_tail(o2),
            fx
          );
        }
      }
    }();
    const auto in = xa_air_opt_lv_step_iv(
      al_nth(int64_t{4}, vh),
      iv,
      [&]() -> AlVal {
        if (al_eq(mode, al_sym("a"))) {
          if (al_truthy(u2)) {
            return int64_t{2};
          } else {
            return int64_t{1};
          }
        } else if (al_truthy(u2)) {
          return int64_t{4};
        } else {
          return int64_t{2};
        }
      }(),
      al_tail(st),
      fx
    );
    const auto jargs = [&]() -> AlVal {
      if (al_eq(mode, al_sym("a"))) {
        return al_append(xa_air_opt_lv_set_nth(
          al_nth(int64_t{2}, vh),
          al_at_c<0>(iv),
          al_head(in),
          int64_t{0},
          nullptr
        ), al_head(st));
      } else {
        return xa_air_opt_lv_set_nth(al_head(st), al_at_c<0>(iv), al_head(in), int64_t{0}, nullptr);
      }
    }();
    const auto vbody = xa_air_mk_blk(
      int64_t{-1},
      vb_nm,
      nullptr,
      xa_air_list_to_vec(al_reverse(al_at_c<0>(al_tail(in)))),
      xa_air_opt_loop_jump(al_list(al_sym("blk-ref"), al_nth(int64_t{1}, vh), jargs)),
      nullptr
    );
    const auto vexit = [&]() -> AlVal {
      if (!al_truthy(need_ex)) {
        return nullptr;
      } else {
        return xa_air_opt_lv_fr_mk_exit(
          ve_nm,
          lp,
          mode,
          specs,
          cidxs,
          vty,
          fx,
          al_at_c<1>(al_tail(in))
        );
      }
    }();
    const auto href = al_list(al_sym("blk-ref"), al_at_c<5>(lp), dps);
    const auto dblk = xa_air_opt_loop_disp_blk(
      dk,
      al_tail(a1),
      xa_air_mk_term(
        "br",
        al_list(al_head(a1), al_list(al_sym("blk-ref"), d2_nm, nullptr), href),
        nullptr,
        nullptr
      )
    );
    const auto d2blk = xa_air_mk_blk(
      int64_t{-1},
      d2_nm,
      nullptr,
      xa_air_list_to_vec(al_reverse(al_at_c<0>(al_tail(all)))),
      xa_air_mk_term(
        "br",
        al_list(
          al_head(all),
          al_list(
            al_sym("blk-ref"),
            al_nth(int64_t{1}, vh),
            al_append(dps, al_nth(int64_t{1}, ai))
          ),
          href
        ),
        nullptr,
        nullptr
      ),
      nullptr
    );
    const auto nblks = al_if(al_truthy(need_ex), [&]() { return al_list(dblk, d2blk, al_nth(int64_t{0}, vh), vbody, vexit); }, [&]() { return al_list(dblk, d2blk, al_nth(int64_t{0}, vh), vbody); });
    return al_cons(xa_air_opt_loop_assemble(fn, fx, lp, AlMap{}, nblks, al_at_c<0>(dk)), al_nth(int64_t{1}, vh));
  }
}

/// Build exit block `ve-nm` for Mode A (extract paired lanes) and/or lazy-rebox caches (reset `cidxs` to `nil`).
// local
[[nodiscard]] AlVal xa_air_opt_lv_fr_mk_exit(auto ve_nm, auto lp, auto mode, auto specs, auto cidxs, auto vty, auto fx, auto taken) {
  const auto hps = xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp)));
  const auto rn = xa_air_opt_loop_name_vals(hps, fx, AlMap{}, taken);
  const auto eps0 = xa_air_opt_loop_ren_params(hps, al_head(rn), nullptr);
  const auto hvs0 = xa_air_opt_loop_param_vars(eps0, nullptr);
  const auto epr = al_if(al_eq(mode, al_sym("a")), [&]() { return xa_air_opt_lv_fr_eps(specs, vty, fx, al_tail(rn), nullptr); }, [&]() { return al_cons(nullptr, al_tail(rn)); });
  const auto ms0 = xa_air_opt_loop_ms(al_tail(epr));
  const auto ex1 = [&]() -> AlVal {
    if (al_eq(mode, al_sym("a"))) {
      return xa_air_opt_lv_fr_a_ex(
        specs,
        xa_air_opt_loop_param_vars(al_head(epr), nullptr),
        hvs0,
        ms0,
        fx
      );
    } else {
      return al_cons(hvs0, ms0);
    }
  }();
  const auto nl = [&]() -> AlVal {
    if (al_is_pair(cidxs)) {
      return xa_air_opt_loop_emit(
        al_tail(ex1),
        "lv_nl",
        "val",
        "h.const",
        al_list(al_list(al_sym("imm-nil"))),
        fx
      );
    } else {
      return al_cons(nullptr, al_tail(ex1));
    }
  }();
  const auto hvs2 = al_if(al_is_pair(cidxs), [&]() { return xa_air_opt_lv_fr_zero_caches(cidxs, al_head(ex1), al_head(nl)); }, [&]() { return al_head(ex1); });
  return xa_air_mk_blk(
    int64_t{-1},
    ve_nm,
    al_append(eps0, al_head(epr)),
    xa_air_list_to_vec(al_reverse(al_at_c<0>(al_tail(nl)))),
    xa_air_opt_loop_jump(al_list(al_sym("blk-ref"), al_at_c<5>(lp), hvs2)),
    nullptr
  );
}

/// Collect all expression trees from Mode A pairs or Mode B specs for `xa-air-opt-lv-fr-scan`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_fr_trees(auto mode, auto specs, auto acc) {
  if (al_is_null(specs)) {
    return acc;
  } else if (al_eq(mode, al_sym("a"))) {
    const auto u = al_nth(int64_t{2}, al_head(specs));
    return xa_air_opt_lv_fr_trees(
      mode,
      al_tail(specs),
      al_if(al_eq(al_head(u), al_sym("ufma")), [&]() { return al_cons(al_nth(int64_t{1}, u), al_cons(al_nth(int64_t{2}, u), acc)); }, [&]() { return al_cons(al_nth(int64_t{3}, u), acc); })
    );
  } else {
    return xa_air_opt_lv_fr_trees(
      mode,
      al_tail(specs),
      al_cons(al_nth(int64_t{3}, al_head(specs)), acc)
    );
  }
}

/// Count loads in `lds` carrying non-empty invariant offset addends (`invs`).
// local
[[nodiscard]] AlVal xa_air_opt_lv_fr_noffs(auto lds, int64_t n) {
  if (al_is_null(lds)) {
    return n;
  } else {
    return xa_air_opt_lv_fr_noffs(
      al_tail(lds),
      al_if(al_is_pair(al_tail(al_head(lds))), [&]() { return al_fx_add(n, int64_t{1}); }, [&]() { return n; })
    );
  }
}

/// Try bit-exact `(vec f64 2)` reduction vectorization (Mode A: 2x-unrolled paired accs; Mode B: `2..4` acc term SIMD).
[[nodiscard]] AlVal xa_air_opt_lv_try_f64_red(auto fn, auto fx, auto lp, auto iv) {
  const auto blocks = al_at_c<0>(fx);
  const auto bids = al_at_c<2>(lp);
  const auto unit = (al_truthy(al_at_c<2>(iv)) ? int64_t{8} : int64_t{1});
  const auto mode = [&]() -> AlVal {
    if (al_at_c<5>(iv) == al_fx_mul(int64_t{2}, unit)) {
      return al_sym("a");
    } else if (al_at_c<5>(iv) == unit) {
      return al_sym("b");
    } else {
      return nullptr;
    }
  }();
  const auto tbid = al_get(al_at_c<1>(fx), al_nth(int64_t{1}, al_at_c<6>(iv)));
  const auto tblk = al_if(((!al_is_null(mode)) && (xa_list_len(bids) == int64_t{2}) && al_is_int(tbid)), [&]() { return al_vec_ref(blocks, tbid); }, [&]() { return nullptr; });
  const auto mc = [&]() -> AlVal {
    if ((!al_is_null(tblk)) && al_truthy(xa_air_opt_lv_pure_blk_p(tblk))) {
      return xa_air_opt_lv_mem_counts(
        xa_air_blk_insts(tblk),
        int64_t{0},
        al_len(xa_air_blk_insts(tblk)),
        int64_t{0},
        int64_t{0}
      );
    } else {
      return nullptr;
    }
  }();
  if (!(al_is_pair(mc) && (al_head(mc) >= int64_t{1}) && (al_tail(mc) == int64_t{0}))) {
    return nullptr;
  } else {
    const auto hps = xa_air_blk_params(al_vec_ref(blocks, al_at_c<0>(lp)));
    const auto cmap = xa_air_opt_lv_mv_cache_map(lp, iv, fx);
    const auto pr = xa_air_opt_lv_fr_params(hps, int64_t{0}, iv, lp, cmap, fx, nullptr, nullptr);
    const auto accs = al_if(al_is_null(pr), [&]() { return nullptr; }, [&]() { return al_head(pr); });
    const auto nacc = xa_list_len(accs);
    if (al_is_null(pr) || (nacc < int64_t{2}) || (nacc > int64_t{4})) {
      return nullptr;
    } else if (al_eq(mode, al_sym("a"))) {
      const auto sp = al_if(((nacc == int64_t{2}) || (nacc == int64_t{4})), [&]() { return xa_air_opt_lv_fr_split_a(accs, hps, lp, iv, fx, nullptr, nullptr); }, [&]() { return nullptr; });
      const auto prs = al_if((al_is_pair(sp) && (xa_list_len(al_head(sp)) == xa_list_len(al_tail(sp)))), [&]() { return xa_air_opt_lv_fr_pair_a(al_head(sp), al_tail(sp), AlMap{}, nullptr); }, [&]() { return nullptr; });
      const auto sc = [&]() -> AlVal {
        if (al_is_pair(prs)) {
          return xa_air_opt_lv_fr_scan(
            xa_air_opt_lv_fr_trees(al_sym("a"), prs, nullptr),
            nullptr,
            nullptr,
            nullptr,
            int64_t{0}
          );
        } else {
          return nullptr;
        }
      }();
      if (al_is_pair(sc) &&
        (xa_list_len(al_nth(int64_t{0}, sc)) >= int64_t{1}) &&
        (xa_list_len(al_nth(int64_t{0}, sc)) <= int64_t{5}) &&
        (xa_list_len(al_nth(int64_t{1}, sc)) <= int64_t{6})) {
        return xa_air_opt_lv_fr_emit(
          fn,
          fx,
          lp,
          iv,
          al_sym("a"),
          prs,
          al_tail(pr),
          al_nth(int64_t{0}, sc),
          al_nth(int64_t{1}, sc),
          nacc
        );
      } else {
        return nullptr;
      }
    } else {
      const auto bs = xa_air_opt_lv_fr_match_b(accs, hps, lp, iv, fx, nullptr);
      const auto sc = [&]() -> AlVal {
        if (al_is_pair(bs)) {
          return xa_air_opt_lv_fr_scan(
            xa_air_opt_lv_fr_trees(al_sym("b"), bs, nullptr),
            nullptr,
            nullptr,
            nullptr,
            int64_t{0}
          );
        } else {
          return nullptr;
        }
      }();
      const auto nlds = al_if(al_is_pair(sc), [&]() { return xa_list_len(al_nth(int64_t{0}, sc)); }, [&]() { return int64_t{0}; });
      const auto noffs = al_if(al_is_pair(sc), [&]() { return xa_air_opt_lv_fr_noffs(al_nth(int64_t{0}, sc), int64_t{0}); }, [&]() { return int64_t{0}; });
      if (al_is_pair(sc) &&
        (al_fx_add(nlds, al_nth(int64_t{3}, sc)) > al_fx_add(noffs, nacc)) &&
        (nlds >= int64_t{1}) &&
        (nlds <= int64_t{5}) &&
        (xa_list_len(al_nth(int64_t{1}, sc)) <= int64_t{4})) {
        return xa_air_opt_lv_fr_emit(
          fn,
          fx,
          lp,
          iv,
          al_sym("b"),
          bs,
          al_tail(pr),
          al_nth(int64_t{0}, sc),
          al_nth(int64_t{1}, sc),
          nacc
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// True when a cache `l.select` with condition `cond-op` and new/nil on true arm iff `arm-t` matches `ula` of `unm`.
[[nodiscard]] AlVal xa_air_opt_lv_cache_sel_match_p(auto cond_op, auto arm_t, auto fv_or_nil, auto unm, auto ula, auto fx) {
  const auto uop = xa_air_opt_loop_def_op(ula, fx);
  const auto uas = xa_air_opt_loop_def_args(ula, fx);
  const auto uv = al_list(al_sym("var"), unm);
  if (al_equal(uop, "l.select") &&
    (xa_list_len(uas) == int64_t{3}) &&
    al_equal(al_nth(int64_t{0}, uas), cond_op)) {
    if (al_truthy(arm_t)) {
      return (al_equal(al_nth(int64_t{2}, uas), uv) &&
        (al_is_null(fv_or_nil) || al_equal(al_nth(int64_t{1}, uas), fv_or_nil)));
    } else {
      return (al_equal(al_nth(int64_t{1}, uas), uv) &&
        (al_is_null(fv_or_nil) || al_equal(al_nth(int64_t{2}, uas), fv_or_nil)));
    }
  } else if ((al_equal(uop, "l.fmin") || al_equal(uop, "l.fmax")) &&
    (xa_list_len(uas) == int64_t{2}) &&
    al_equal(al_nth(int64_t{1}, uas), uv) &&
    (al_is_null(fv_or_nil) || al_equal(al_nth(int64_t{0}, uas), fv_or_nil)) &&
    al_equal(xa_air_opt_loop_def_op(cond_op, fx), "l.fcmp")) {
    const auto fa = xa_air_opt_loop_def_args(cond_op, fx);
    const auto cc = [&]() -> AlVal {
      if ((xa_list_len(fa) == int64_t{3}) &&
        al_is_pair(al_nth(int64_t{0}, fa)) &&
        al_eq(al_head(al_nth(int64_t{0}, fa)), al_sym("imm-sym"))) {
        return al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, fa)));
      } else {
        return nullptr;
      }
    }();
    const auto vop = (al_equal(uop, "l.fmin") ? "v.min" : "v.max");
    return ((al_equal(cc, "olt") || al_equal(cc, "ogt")) &&
      al_equal(xa_air_opt_lv_mm_dir(
        cc,
        al_nth(int64_t{1}, fa),
        al_nth(int64_t{2}, fa),
        al_nth(int64_t{0}, uas),
        uv,
        arm_t
      ), al_cons(vop, nullptr)));
  } else {
    return nullptr;
  }
}

/// True when `la` resets cache `cnm` (3 total uses) to `nil` on the exact min/max update condition of `uidx`.
[[nodiscard]] AlVal xa_air_opt_lv_fmm_cache_la_ok_p(auto la, auto cnm, int64_t uidx, auto lp, auto fx) {
  const auto blocks = al_at_c<0>(fx);
  const auto hps = xa_air_blk_params(al_vec_ref(blocks, al_at_c<0>(lp)));
  const auto as = al_if(al_equal(xa_air_opt_loop_def_op(la, fx), "l.select"), [&]() { return xa_air_opt_loop_def_args(la, fx); }, [&]() { return nullptr; });
  const auto cv = al_list(al_sym("var"), cnm);
  const auto nl_t = ((xa_list_len(as) == int64_t{3}) &&
    al_equal(al_nth(int64_t{2}, as), cv) &&
    al_equal(xa_air_opt_loop_def_op(al_nth(int64_t{1}, as), fx), "h.const") &&
    al_equal(xa_air_opt_loop_def_args(al_nth(int64_t{1}, as), fx), al_list(al_list(al_sym("imm-nil")))));
  const auto nl_f = ((xa_list_len(as) == int64_t{3}) &&
    al_equal(al_nth(int64_t{1}, as), cv) &&
    al_equal(xa_air_opt_loop_def_op(al_nth(int64_t{2}, as), fx), "h.const") &&
    al_equal(xa_air_opt_loop_def_args(al_nth(int64_t{2}, as), fx), al_list(al_list(al_sym("imm-nil")))));
  return al_and(
    al_or(nl_t, [&]() -> AlVal { return nl_f; }),
    [&]() -> AlVal {
      return al_and(
        (xa_air_opt_lv_var_uses(blocks, int64_t{0}, al_len(blocks), cv, int64_t{0}) == int64_t{3}),
        [&]() -> AlVal {
          return xa_air_opt_lv_cache_sel_match_p(
            al_nth(int64_t{0}, as),
            nl_t,
            nullptr,
            al_nth(int64_t{0}, al_nth(uidx, hps)),
            al_nth(uidx, al_at_c<6>(lp)),
            fx
          );
        }
      );
    }
  );
}

/// True when every `(cidx . uidx)` pair in `cidxs` targets a matched accumulator `uidx` in `items`.
[[nodiscard]] AlVal xa_air_opt_lv_fmm_cidxs_ok_p(auto cidxs, auto items) {
  return al_or(
    al_is_null(cidxs),
    [&]() -> AlVal {
      return al_and(
        xa_air_opt_lv_fmm_has_uidx_p(al_tail(al_head(cidxs)), items),
        [&]() -> AlVal {
          return xa_air_opt_lv_fmm_cidxs_ok_p(al_tail(cidxs), items);
        }
      );
    }
  );
}

/// True when accumulator index `uidx` appears in Family 5 `items`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_fmm_has_uidx_p(int64_t uidx, auto items) {
  return al_and(
    al_is_pair(items),
    [&]() -> AlVal {
      return al_or(
        (al_nth(int64_t{2}, al_head(items)) == uidx),
        [&]() -> AlVal {
          return xa_air_opt_lv_fmm_has_uidx_p(uidx, al_tail(items));
        }
      );
    }
  );
}

