// [Alien pure view (cpp) | 235 fns, 0 structs | 0 effectful]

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
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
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
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_air_l_r1w_eq2(auto s, auto a, auto b);
[[nodiscard]] AlVal xa_air_h2l_open_blk(auto bname, auto bparams, auto battrs, auto st);
[[nodiscard]] AlVal xa_air_h2l_close_blk(auto term, auto st);
[[nodiscard]] AlVal xa_air_h2l_emit_trap_blk(auto bname, auto trap_kind, auto src, auto st);
[[nodiscard]] AlVal xa_air_h2l_op_is_kind_p(auto orig_op, auto kind_map, auto target_kind);
[[nodiscard]] AlVal xa_air_h2l_fx_bin_l_op(auto op);
[[nodiscard]] AlVal xa_air_h2l_mul_untag_p(auto w_op, auto c, auto trusted);
[[nodiscard]] AlVal xa_air_h2l_b3_sink_term_p(auto tm);
[[nodiscard]] AlVal xa_air_h2l_b3_box_at_sink_l(auto insts, auto tm, auto f64map, auto st);
[[nodiscard]] AlVal xa_air_wproof_has_atoms_p(auto nd, auto have);
[[nodiscard]] AlVal xa_air_wproof_struct_blks_p(auto blocks, auto b);
[[nodiscard]] AlVal xa_air_wproof_struct_insts_p(auto insts, auto i);
[[nodiscard]] AlVal xa_air_wproof_shape_needs(auto fn);
[[nodiscard]] AlVal xa_air_wproof_needs_ps(auto fi, auto ps, auto j, auto acc);
[[nodiscard]] AlVal xa_air_wproof_atom_sym(auto as);
[[nodiscard]] AlVal xa_air_wproof_tested_atoms(auto fi, auto r, auto c, auto nb, auto acc);
[[nodiscard]] AlVal xa_air_wproof_shape_efs(auto efs, auto acc);
[[nodiscard]] AlVal xa_air_wproof_fold_blks(auto fi, auto ps, auto efs, auto b, auto acc, auto ch);
[[nodiscard]] AlVal xa_air_wproof_drop_is(auto insts, auto c_op, auto blocks);
[[nodiscard]] AlVal xa_air_wproof_vec_drop(auto v, auto k, auto i, auto acc);
[[nodiscard]] AlVal xa_air_wproof_var_uses(auto blocks, auto b, auto c, auto n);
[[nodiscard]] AlVal xa_air_wproof_tree_uses(auto stk, auto c, auto k, auto n);
[[nodiscard]] AlVal xa_air_wproof_fold_p(auto fi, auto ps, auto efs, auto c_op);
[[nodiscard]] AlVal xa_air_wproof_ends_p(auto s, auto sfx);
[[nodiscard]] AlVal xa_air_wproof_lpt_wrap(auto bkts, int64_t i, int64_t nw, auto dk, auto acc);
[[nodiscard]] AlVal xa_air_r2_apply_edits(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto edits, auto acc);
[[nodiscard]] AlVal xa_air_r2_ch_apply(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto edits, auto app_m, auto acc);

/// State vector: 6-slot hot (vec vid insts-rev fblks-rev bid blk-hdr cold) + 15-slot cold
/// Hot slots:
///  0: next-vid       1: cur-binsts-rev  2: fblks-rev       3: next-bid
///  4: blk-hdr (nil or (vec bname bparams battrs))           5: cold (15 slots)
/// Cold slots:
///  0: used-vals      1: used-blks       2: subst           3: cur-src
///  4: kind-map       5: data-kind-map   6: f64-unbox-map   7: elide-box-set
///  8: trap-type (nil or (cons bid src))
///  9: vector shape facts (nil or 9-slot vec, see xa-air-h2l-vs-*)
/// 10: block-local `h.f64.unbox` results (used only in their defining block; renamed instead of copied)
/// 11: structurally tag-0 fixnum values (xa-air-h2l-note-fxw)
/// 12: u64-unbox-map (boxed `val` -> raw unboxed `i64` SSA vreg)
/// 13: elide-u64-set (u64-producing destinations whose `val` boxing is elided)
/// 14: o2-p (non-nil for `-O2` non-compact functions enabling heavy inline HAMT lowerings)
[[nodiscard]] AlVal xa_air_h2l_mk_st(auto used_vals, auto used_blks, auto subst) {
  return std::vector<AlVal>{
    int64_t{0},
    nullptr,
    nullptr,
    int64_t{0},
    nullptr,
    std::vector<AlVal>{
      used_vals,
      used_blks,
      subst,
      nullptr,
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{},
      nullptr,
      nullptr,
      nullptr,
      AlMap{},
      AlMap{},
      AlMap{},
      nullptr,
    },
  };
}

/// Read the next SSA value counter for fresh `l_*` AIR-L virtual registers.
[[nodiscard]] AlVal xa_air_h2l_st_vid(auto st) {
  return al_at_c<0>(st);
}

/// Read the reversed instruction list accumulated in the currently open AIR-L block.
[[nodiscard]] AlVal xa_air_h2l_st_insts(auto st) {
  return al_at_c<1>(st);
}

/// Read the reversed list of finalized raw AIR-L basic blocks for the current function.
[[nodiscard]] AlVal xa_air_h2l_st_fblks(auto st) {
  return al_at_c<2>(st);
}

/// Read the next basic-block counter for fresh `lb_*` AIR-L block labels.
[[nodiscard]] AlVal xa_air_h2l_st_bid(auto st) {
  return al_at_c<3>(st);
}

/// Read the set of pre-existing SSA value names in the function that fresh `l_*` names must skip.
[[nodiscard]] AlVal xa_air_h2l_st_uvals(auto st) {
  return al_at_c<0>(al_at_c<5>(st));
}

/// Read the set of pre-existing basic-block labels in the function that fresh `lb_*` names must skip.
[[nodiscard]] AlVal xa_air_h2l_st_ublks(auto st) {
  return al_at_c<1>(al_at_c<5>(st));
}

/// Read the variable substitution map collapsing eliminated `h.refine`/`h.check` results to their source
/// SSA values.
[[nodiscard]] AlVal xa_air_h2l_st_subst(auto st) {
  return al_at_c<2>(al_at_c<5>(st));
}

/// Read the source-location metadata attached to the AIR-H instruction currently being lowered.
[[nodiscard]] AlVal xa_air_h2l_st_src(auto st) {
  return al_at_c<3>(al_at_c<5>(st));
}

/// Read the SSA value-to-kind map used to elide redundant tag checks during H->L lowering.
[[nodiscard]] AlVal xa_air_h2l_st_kmap(auto st) {
  return al_at_c<4>(al_at_c<5>(st));
}

/// Read the module data-label-to-kind map used to infer constant kinds from `imm-data` operands.
[[nodiscard]] AlVal xa_air_h2l_st_dkmap(auto st) {
  return al_at_c<5>(al_at_c<5>(st));
}

/// Read the per-block map from boxed `val` f64 destinations to their live unboxed `f64` SSA counterparts.
[[nodiscard]] AlVal xa_air_h2l_st_f64map(auto st) {
  return al_at_c<6>(al_at_c<5>(st));
}

/// Read the set of f64-producing SSA destinations whose heap box allocation can be elided safely.
[[nodiscard]] AlVal xa_air_h2l_st_elidebox(auto st) {
  return al_at_c<7>(al_at_c<5>(st));
}

/// Read the shared per-function trap-block alist `(kind bid . src)`, or `'no-share` inside arena/catch regions.
[[nodiscard]] AlVal xa_air_h2l_st_traptype(auto st) {
  return al_at_c<8>(al_at_c<5>(st));
}

/// Rebuild the hot 6-slot H->L state vector with a replacement cold state vector.
[[nodiscard]] AlVal xa_air_h2l_st_with_cold(auto st, auto ncold) {
  return std::vector<AlVal>{
    al_at_c<0>(st),
    al_at_c<1>(st),
    al_at_c<2>(st),
    al_at_c<3>(st),
    al_at_c<4>(st),
    ncold,
  };
}

/// Advance the hot `l_*` SSA value counter in the H->L state.
[[nodiscard]] AlVal xa_air_h2l_st_set_vid(auto st, auto vid) {
  return std::vector<AlVal>{
    vid,
    al_at_c<1>(st),
    al_at_c<2>(st),
    al_at_c<3>(st),
    al_at_c<4>(st),
    al_at_c<5>(st),
  };
}

/// Atomically advance the `l_*` SSA value counter and prepend an emitted AIR-L instruction.
[[nodiscard]] AlVal xa_air_h2l_st_set_vid_inst(auto st, auto vid, auto ins) {
  return std::vector<AlVal>{
    vid,
    al_cons(ins, al_at_c<1>(st)),
    al_at_c<2>(st),
    al_at_c<3>(st),
    al_at_c<4>(st),
    al_at_c<5>(st),
  };
}

/// Prepend a lowered AIR-L instruction onto the currently open block's reversed instruction list.
[[nodiscard]] AlVal xa_air_h2l_st_push_inst(auto st, auto ins) {
  return al_vec_set(st, int64_t{1}, al_cons(ins, al_at_c<1>(st)));
}

/// Update the next `lb_*` basic-block ID counter in the hot H->L state.
[[nodiscard]] AlVal xa_air_h2l_st_set_bid(auto st, auto bid) {
  return std::vector<AlVal>{
    al_at_c<0>(st),
    al_at_c<1>(st),
    al_at_c<2>(st),
    bid,
    al_at_c<4>(st),
    al_at_c<5>(st),
  };
}

/// Replace the currently open AIR-L block header and instruction list.
[[nodiscard]] AlVal xa_air_h2l_st_set_blk(auto st, auto bname, auto bparams, auto binsts, auto battrs) {
  const auto hdr = al_if((al_is_null(bname) && al_is_null(bparams) && al_is_null(battrs)), [&]() { return nullptr; }, [&]() { return std::vector<AlVal>{bname, bparams, battrs}; });
  return std::vector<AlVal>{
    al_at_c<0>(st),
    binsts,
    al_at_c<2>(st),
    al_at_c<3>(st),
    hdr,
    al_at_c<5>(st),
  };
}

/// Append a closed raw AIR-L block to the finished list and clear the open block header and instructions.
[[nodiscard]] AlVal xa_air_h2l_st_add_fblk(auto st, auto fblk) {
  return std::vector<AlVal>{
    al_at_c<0>(st),
    nullptr,
    al_cons(fblk, al_at_c<2>(st)),
    al_at_c<3>(st),
    nullptr,
    al_at_c<5>(st),
  };
}

/// Set the current source-location tag propagated to all AIR-L instructions emitted for the active H instruction.
[[nodiscard]] AlVal xa_air_h2l_st_set_src(auto st, auto src) {
  const auto c = al_at_c<5>(st);
  if (al_eq(al_at_c<3>(c), src)) {
    return st;
  } else {
    return xa_air_h2l_st_with_cold(st, al_vec_set(c, int64_t{3}, src));
  }
}

/// Install the precomputed SSA `kind-map` and module `data-kind-map` into the H->L state.
[[nodiscard]] AlVal xa_air_h2l_st_set_kinds(auto st, auto kind_map, auto data_map) {
  const auto c = al_at_c<5>(st);
  return xa_air_h2l_st_with_cold(
    st,
    std::vector<AlVal>{
      al_at_c<0>(c),
      al_at_c<1>(c),
      al_at_c<2>(c),
      al_at_c<3>(c),
      kind_map,
      data_map,
      al_at_c<6>(c),
      al_at_c<7>(c),
      al_at_c<8>(c),
      al_at_c<9>(c),
      al_at_c<10>(c),
      al_at_c<11>(c),
      al_at_c<12>(c),
      al_at_c<13>(c),
      al_at_c<14>(c),
    }
  );
}

/// Read the function-wide boxed-to-unboxed `u64` raw `i64` tracking map.
[[nodiscard]] AlVal xa_air_h2l_st_u64map(auto st) {
  return al_at_c<12>(al_at_c<5>(st));
}

/// Replace the boxed-to-unboxed `u64` raw `i64` tracking map.
[[nodiscard]] AlVal xa_air_h2l_st_set_u64map(auto st, auto u64map) {
  const auto c = al_at_c<5>(st);
  if (al_eq(al_at_c<12>(c), u64map)) {
    return st;
  } else {
    return xa_air_h2l_st_with_cold(st, al_vec_set(c, int64_t{12}, u64map));
  }
}

/// Read the precomputed set of u64 destinations whose `val` boxing can be elided.
[[nodiscard]] AlVal xa_air_h2l_st_elideu64(auto st) {
  return al_at_c<13>(al_at_c<5>(st));
}

/// Install the precomputed set of u64 destinations whose `val` boxing can be elided.
[[nodiscard]] AlVal xa_air_h2l_st_set_elideu64(auto st, auto m) {
  const auto c = al_at_c<5>(st);
  return xa_air_h2l_st_with_cold(st, al_vec_set(c, int64_t{13}, m));
}

/// Read whether heavy `-O2` inline H->L lowerings (e.g. fixnum/short-string HAMT map-get) are enabled.
[[nodiscard]] AlVal xa_air_h2l_st_o2_p(auto st) {
  return al_at_c<14>(al_at_c<5>(st));
}

/// Enable or disable heavy `-O2` inline H->L lowerings for the current function.
[[nodiscard]] AlVal xa_air_h2l_st_set_o2(auto st, auto o2_p) {
  const auto c = al_at_c<5>(st);
  return xa_air_h2l_st_with_cold(st, al_vec_set(c, int64_t{14}, o2_p));
}

/// Replace the function-wide boxed-to-unboxed `f64` tracking map (entries valid wherever `def-blk[dst]` dominates under SSA).
[[nodiscard]] AlVal xa_air_h2l_st_set_f64map(auto st, auto f64map) {
  const auto c = al_at_c<5>(st);
  if (al_eq(al_at_c<6>(c), f64map)) {
    return st;
  } else {
    return xa_air_h2l_st_with_cold(st, al_vec_set(c, int64_t{6}, f64map));
  }
}

/// Install the precomputed set of f64 destinations whose heap boxing can be elided.
[[nodiscard]] AlVal xa_air_h2l_st_set_elidebox(auto st, auto elidebox) {
  const auto c = al_at_c<5>(st);
  return xa_air_h2l_st_with_cold(st, al_vec_set(c, int64_t{7}, elidebox));
}

/// Update the shared trap-block registry (or set `'no-share` for functions containing regions).
[[nodiscard]] AlVal xa_air_h2l_st_set_traptype(auto st, auto tt) {
  const auto c = al_at_c<5>(st);
  return xa_air_h2l_st_with_cold(st, al_vec_set(c, int64_t{8}, tt));
}

/// Read the set of block-local `h.f64.unbox` results.
[[nodiscard]] AlVal xa_air_h2l_st_localf(auto st) {
  return al_at_c<10>(al_at_c<5>(st));
}

/// Install the set of block-local `h.f64.unbox` results.
[[nodiscard]] AlVal xa_air_h2l_st_set_localf(auto st, auto m) {
  const auto c = al_at_c<5>(st);
  return xa_air_h2l_st_with_cold(st, al_vec_set(c, int64_t{10}, m));
}

/// Replace the substitution map (block-local renames are added and dropped around one block).
[[nodiscard]] AlVal xa_air_h2l_st_set_subst(auto st, auto subst) {
  const auto c = al_at_c<5>(st);
  if (al_eq(al_at_c<2>(c), subst)) {
    return st;
  } else {
    return xa_air_h2l_st_with_cold(st, al_vec_set(c, int64_t{2}, subst));
  }
}

/// Read the per-function vector shape facts (`xa-air-h2l-vs-analyze`), or nil when disabled.
[[nodiscard]] AlVal xa_air_h2l_st_vs(auto st) {
  return al_at_c<9>(al_at_c<5>(st));
}

/// Replace the vector shape facts.
[[nodiscard]] AlVal xa_air_h2l_st_set_vs(auto st, auto vs) {
  const auto c = al_at_c<5>(st);
  return xa_air_h2l_st_with_cold(st, al_vec_set(c, int64_t{9}, vs));
}

/// Read the set of values whose lowering made them fixnums by construction (xa-air-h2l-note-fxw).
[[nodiscard]] AlVal xa_air_h2l_st_fxw(auto st) {
  return al_at_c<11>(al_at_c<5>(st));
}

/// True when instruction `ins` defines `w` with its low 3 bits zero by construction: a left shift by 3 or more, or an
/// `l.and` or `l.mul` with an immediate multiple of 8. alien-ir-verify proves the same results fixnums (GC-root rule
/// R1) from the machine code alone, without the compiler's facts.
[[nodiscard]] AlVal xa_air_h2l_tag0_def_p(auto ins, auto w) {
  const auto ds = xa_air_inst_dsts(ins);
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  return al_and(
    al_is_pair(ds),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_tail(ds)),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_air_v_dst_name(al_head(ds)), w),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "i64"),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(args),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_pair(al_tail(args)),
                        [&]() -> AlVal {
                          return [&]() -> AlVal {
                            const auto a0 = al_head(args);
                            const auto a1 = al_nth(int64_t{1}, args);
                            if (al_equal(op, "l.shl")) {
                              return al_and(
                                al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_air_l_fixnum_fits(xa_air_v_op_arg1(a1)),
                                    [&]() -> AlVal {
                                      return ((xa_air_v_op_arg1(a1) & int64_t{63}) >= int64_t{3});
                                    }
                                  );
                                }
                              );
                            } else if (al_equal(op, "l.and") || al_equal(op, "l.mul")) {
                              return ((al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
                                  (al_mod(xa_air_v_op_arg1(a1), int64_t{8}) == int64_t{0})) ||
                                (al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
                                  (al_mod(xa_air_v_op_arg1(a0), int64_t{8}) == int64_t{0})));
                            } else {
                              return nullptr;
                            }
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

/// Before `dname` is defined by `(l.fix.word w)`, record it as a fixnum by construction when the instruction emitted
/// just before defines `w` that way (xa-air-h2l-tag0-def-p), as the inline word, byte and shift lowerings do; returns
/// the state. A product keeps such a value as its tagged factor (xa-air-h2l-mul-untag-b-p).
[[nodiscard]] AlVal xa_air_h2l_note_fxw(auto dname, auto op, auto args, auto st) {
  if (al_equal(op, "l.fix.word") &&
    al_is_pair(args) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    al_is_pair(xa_air_h2l_st_insts(st)) &&
    al_truthy(xa_air_h2l_tag0_def_p(al_head(xa_air_h2l_st_insts(st)), xa_air_v_op_arg1(al_head(args))))) {
    const auto c = al_at_c<5>(st);
    return xa_air_h2l_st_with_cold(
      st,
      al_vec_set(c, int64_t{11}, al_put(al_at_c<11>(c), dname, true))
    );
  } else {
    return st;
  }
}

/// True when operand `opnd` of a fixnum product carries a tag witness alien-ir-verify sees in the machine code: this
/// lowering tag-checks it (`fix` nil: not statically proven) or it is a fixnum by construction (xa-air-h2l-note-fxw).
[[nodiscard]] AlVal xa_air_h2l_mul_witness_p(auto opnd, auto fix, auto st) {
  return ((!al_truthy(fix)) ||
    (al_eq(xa_air_v_op_tag(opnd), al_sym("var")) &&
      al_has(xa_air_h2l_st_fxw(st), xa_air_v_op_arg1(opnd))));
}

/// True when a product of two variable fixnums untags its second operand instead of its first. `(w >> 3) * v` is
/// tag-correct only when `v` is a fixnum, so the tagged factor must be the operand with a visible witness whenever
/// only one has one. Untagging a fixnum by construction (`x << 3`) lets strength reduction fold `(x << 3) >> 3` to
/// the raw `x`, leaving a raw times a fact-trusted factor that alien-ir-verify cannot prove a fixnum (R1) when the
/// product is live across a GC call, such as the cold call of an inline `bytes-u64-at`.
[[nodiscard]] AlVal xa_air_h2l_mul_untag_b_p(auto a_op, auto b_op, auto a_fix, auto b_fix, auto st) {
  return al_and(
    (!(al_truthy(xa_air_h2l_mul_witness_p(b_op, b_fix, st)))),
    [&]() -> AlVal {
      return xa_air_h2l_mul_witness_p(a_op, a_fix, st);
    }
  );
}

/// Defining instruction of SSA var `vn` in `fn` (its first destination is `vn`), or nil for a block parameter.
[[nodiscard]] AlVal xa_air_l_r1w_def(auto vn, auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto ve = xa_air_v_val_entry(vn, xa_air_fn_valtbl(fn));
  const auto b = al_if(al_is_null(ve), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{3}, ve); });
  const auto i = al_if(al_is_null(ve), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{4}, ve); });
  if ((!al_is_int(b)) ||
    (!al_is_int(i)) ||
    (b < int64_t{0}) ||
    (i < int64_t{0}) ||
    (b >= xa_air_v_nblks(blocks))) {
    return nullptr;
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, b));
    const auto d = al_if((i < xa_air_v_ninsts(insts)), [&]() { return xa_air_v_inst_at(insts, i); }, [&]() { return nullptr; });
    const auto ds = al_if(al_is_null(d), [&]() { return nullptr; }, [&]() { return xa_air_inst_dsts(d); });
    if (al_is_pair(ds) && al_equal(xa_air_v_dst_name(al_head(ds)), vn)) {
      return d;
    } else {
      return nullptr;
    }
  }
}

/// True when `ins` may reach a safepoint or a call: a call, an allocation, a barrier store (`l.store.wb`, whose
/// remembered-set slow path is a call) or any AIR-H op.
[[nodiscard]] AlVal xa_air_l_r1w_call_ins_p(auto ins) {
  const auto o = al_str(xa_air_inst_op(ins));
  return al_or(
    xa_air_v_any_call_op_p(o),
    [&]() -> AlVal {
      return (al_string_eq_at(o, int64_t{0}, "l.alloc") ||
        al_equal(o, "l.store.wb") ||
        al_string_eq_at(o, int64_t{0}, "h."));
    }
  );
}

/// True when an instruction of `insts[i..n)` satisfies xa-air-l-r1w-call-ins-p.
[[nodiscard]] AlVal xa_air_l_r1w_calls_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_air_l_r1w_call_ins_p(al_vec_ref(insts, i)))) {
    return true;
  } else {
    return xa_air_l_r1w_calls_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// Block names a terminator's operands `args` target (`blk-ref` operands and the targets of `sw-arm` operands).
[[nodiscard]] AlVal xa_air_l_r1w_targets(auto args, auto acc) {
  if (al_is_null(args)) {
    return acc;
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("blk-ref"))) {
    return xa_air_l_r1w_targets(al_tail(args), al_cons(xa_air_v_op_arg1(al_head(args)), acc));
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("sw-arm"))) {
    return xa_air_l_r1w_targets(
      al_tail(args),
      al_cons(xa_air_v_op_arg1(al_nth(int64_t{2}, al_head(args))), acc)
    );
  } else {
    return xa_air_l_r1w_targets(al_tail(args), acc);
  }
}

/// xa-air-l-r1w-preds entries for edges from block `b` to the names `ts` using in-place `!map`.
// !unique: m: !map, -> !map
[[nodiscard]] AlMap xa_air_l_r1w_preds_add(auto ts, auto b, AlMap m) {
  if (al_is_null(ts)) {
    return m;
  } else {
    const auto e = al_get(m, al_head(ts));
    return xa_air_l_r1w_preds_add(
      al_tail(ts),
      b,
      al_put(m, al_head(ts), al_if(al_is_null(e), [&]() { return al_cons(int64_t{1}, b); }, [&]() { return al_cons(al_fx_add(al_head(e), int64_t{1}), b); }))
    );
  }
}

/// Names of the handler blocks `h.catch.enter` instructions of `insts[i..n)` name (implicit unwind edges).
[[nodiscard]] AlVal xa_air_l_r1w_catch_targets(auto insts, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    return xa_air_l_r1w_catch_targets(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_equal(al_str(xa_air_inst_op(ins)), "h.catch.enter"), [&]() { return xa_air_l_r1w_targets(xa_air_inst_args(ins), acc); }, [&]() { return acc; })
    );
  }
}

/// Map from block name to `(edge-count . last-predecessor-index)` over `blocks[b..nb)`: terminator edges, the implicit
/// edges of `h.catch.enter` handlers, and (seeded by xa-air-l-r1w-fn) the function entry into block 0.
// !unique: m: !map, -> !map
[[nodiscard]] AlMap xa_air_l_r1w_preds(auto blocks, auto b, auto nb, AlMap m) {
  if (b >= nb) {
    return m;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto insts = xa_air_blk_insts(blk);
    const auto ts = al_if((!al_is_null(tm)), [&]() { return xa_air_l_r1w_targets(xa_air_term_args(tm), nullptr); }, [&]() { return nullptr; });
    return xa_air_l_r1w_preds(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_l_r1w_preds_add(
        xa_air_l_r1w_catch_targets(insts, int64_t{0}, al_len(insts), ts),
        b,
        m
      )
    );
  }
}

/// True when SSA var `vn` is defined before position `j` of block `b` with no instruction that may call in between
/// (xa-air-l-r1w-call-ins-p): in `b` itself, or in one of up to `k` unique predecessors reached through call-free blocks.
[[nodiscard]] AlVal xa_air_l_r1w_local_p(auto vn, auto b, auto j, auto fn, auto preds, auto k) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto ve = xa_air_v_val_entry(vn, xa_air_fn_valtbl(fn));
  const auto db = al_if(al_is_null(ve), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{3}, ve); });
  const auto di = al_if(al_is_null(ve), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{4}, ve); });
  const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
  const auto here = (al_is_int(db) && (db == b));
  if (!al_is_int(di)) {
    return nullptr;
  } else if (al_truthy(xa_air_l_r1w_calls_p(
    insts,
    al_if(al_truthy(here), [&]() { return al_fx_add(di, int64_t{1}); }, [&]() { return int64_t{0}; }),
    j
  ))) {
    return nullptr;
  } else if (al_truthy(here)) {
    return (di < j);
  } else if (k <= int64_t{0}) {
    return nullptr;
  } else {
    const auto e = al_get(preds, xa_air_blk_name(al_vec_ref(blocks, b)));
    return al_and(
      (!al_is_null(e)),
      [&]() -> AlVal {
        return al_and(
          (al_head(e) == int64_t{1}),
          [&]() -> AlVal {
            return al_and(
              (al_tail(e) >= int64_t{0}),
              [&]() -> AlVal {
                return xa_air_l_r1w_local_p(
                  vn,
                  al_tail(e),
                  al_len(xa_air_blk_insts(al_vec_ref(blocks, al_tail(e)))),
                  fn,
                  preds,
                  al_fx_sub(k, int64_t{1})
                );
              }
            );
          }
        );
      }
    );
  }
}

/// True when product factor `op` of the multiply at `insts[j]` of block `b` is a fixnum word alien-ir-verify proves
/// whatever the register allocation: a constant multiple of 8, or an i64 left shift by 3 or more or `l.and` / `l.mul`
/// by a multiple of 8 defined with no call before the multiply (xa-air-l-r1w-local-p; the proof then survives every
/// move, spill and reload).
[[nodiscard]] AlVal xa_air_l_r1w_built_p(auto op, auto b, auto j, auto fn, auto preds) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("imm-i"))) {
    const auto n = xa_air_v_op_arg1(op);
    return (al_is_int(n) && (!al_is_f64(n)) && (al_mod(n, int64_t{8}) == int64_t{0}));
  } else if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
    const auto d = xa_air_l_r1w_def(xa_air_v_op_arg1(op), fn);
    return al_and(
      (!al_is_null(d)),
      [&]() -> AlVal {
        return al_and(
          xa_air_h2l_tag0_def_p(d, xa_air_v_op_arg1(op)),
          [&]() -> AlVal {
            return xa_air_l_r1w_local_p(xa_air_v_op_arg1(op), b, j, fn, preds, int64_t{4});
          }
        );
      }
    );
  } else {
    return nullptr;
  }
}

/// True when `insts[j]` (an `l.mul`) is followed by an `l.mulh` / `l.umulh` of the same operands, which the x86-64
/// backend fuses into a one-operand multiply that carries no fixnum proof.
[[nodiscard]] AlVal xa_air_l_r1w_mulh_next_p(auto insts, auto j) {
  return al_and(
    (al_fx_add(j, int64_t{1}) < al_len(insts)),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto nx = al_vec_ref(insts, al_fx_add(j, int64_t{1}));
        return al_and(
          xa_air_l_r1w_eq2(al_str(xa_air_inst_op(nx)), "l.mulh", "l.umulh"),
          [&]() -> AlVal {
            return al_equal(xa_air_inst_args(nx), xa_air_inst_args(al_vec_ref(insts, j)));
          }
        );
      }();
    }
  );
}

/// True when string `s` equals `a` or `b`.
[[nodiscard]] AlVal xa_air_l_r1w_eq2(auto s, auto a, auto b) {
  return (al_equal(s, a) || al_equal(s, b));
}

/// True when the `l.mul` / `l.mul.ovf` at `insts[j]` of block `b` has a register-allocation-proof fixnum factor
/// (xa-air-l-r1w-built-p) and no fused high multiply (xa-air-l-r1w-mulh-next-p): its product is a proven fixnum.
[[nodiscard]] AlVal xa_air_l_r1w_mul_ok_p(auto insts, auto j, auto b, auto fn, auto preds) {
  const auto a = xa_air_inst_args(al_vec_ref(insts, j));
  return al_and(
    al_is_pair(a),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(a)),
        [&]() -> AlVal {
          return al_and(
            (!(al_truthy(xa_air_l_r1w_mulh_next_p(insts, j)))),
            [&]() -> AlVal {
              return al_or(
                xa_air_l_r1w_built_p(al_nth(int64_t{0}, a), b, j, fn, preds),
                [&]() -> AlVal {
                  return xa_air_l_r1w_built_p(al_nth(int64_t{1}, a), b, j, fn, preds);
                }
              );
            }
          );
        }
      );
    }
  );
}

/// True when operand `op` is a var in the tainted set `tm`.
[[nodiscard]] AlVal xa_air_l_r1w_tainted_op_p(auto op, auto tm) {
  return (al_eq(xa_air_v_op_tag(op), al_sym("var")) && al_has(tm, xa_air_v_op_arg1(op)));
}

/// True when some operand of `args` is tainted (xa-air-l-r1w-tainted-op-p).
[[nodiscard]] AlVal xa_air_l_r1w_any_tainted_p(auto args, auto tm) {
  if (al_is_null(args)) {
    return nullptr;
  } else if (al_truthy(xa_air_l_r1w_tainted_op_p(al_head(args), tm))) {
    return true;
  } else {
    return xa_air_l_r1w_any_tainted_p(al_tail(args), tm);
  }
}

/// True when `ins` re-establishes a fixnum proof whatever its inputs: an `l.and` with an immediate multiple of 8 or a
/// left shift by an immediate 3 or more.
[[nodiscard]] AlVal xa_air_l_r1w_clears_p(auto ins) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto a = xa_air_inst_args(ins);
  return al_and(
    al_is_pair(a),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(a)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto c = al_nth(int64_t{1}, a);
            return al_and(
              al_eq(xa_air_v_op_tag(c), al_sym("imm-i")),
              [&]() -> AlVal {
                return al_and(
                  al_is_int(xa_air_v_op_arg1(c)),
                  [&]() -> AlVal {
                    return al_and(
                      (!al_is_f64(xa_air_v_op_arg1(c))),
                      [&]() -> AlVal {
                        return al_or(
                          (al_equal(op, "l.and") && (al_mod(xa_air_v_op_arg1(c), int64_t{8}) == int64_t{0})),
                          [&]() -> AlVal {
                            return al_and(
                              al_equal(op, "l.shl"),
                              [&]() -> AlVal {
                                return al_and(
                                  xa_air_l_fixnum_fits(xa_air_v_op_arg1(c)),
                                  [&]() -> AlVal {
                                    return ((xa_air_v_op_arg1(c) & int64_t{63}) >= int64_t{3});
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

/// True when the first destination of `ins` is tainted by it, given the tainted set `tm`: an unproven product
/// (xa-air-l-r1w-mul-ok-p) or an `i64` op other than a proof-restoring one (xa-air-l-r1w-clears-p) with a tainted
/// operand. A tainted value may be a raw word to alien-ir-verify.
[[nodiscard]] AlVal xa_air_l_r1w_taints_p(auto insts, auto j, auto b, auto fn, auto preds, auto tm) {
  const auto ins = al_vec_ref(insts, j);
  const auto ds = xa_air_inst_dsts(ins);
  const auto op = al_str(xa_air_inst_op(ins));
  return al_and(
    al_is_pair(ds),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "i64"),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            if (al_truthy(xa_air_l_r1w_eq2(op, "l.mul", "l.mul.ovf"))) {
              return (!(al_truthy(xa_air_l_r1w_mul_ok_p(insts, j, b, fn, preds))));
            } else if (al_truthy(xa_air_l_r1w_clears_p(ins))) {
              return nullptr;
            } else if (al_string_eq_at(op, int64_t{0}, "l.")) {
              return xa_air_l_r1w_any_tainted_p(xa_air_inst_args(ins), tm);
            } else {
              return nullptr;
            }
          }();
        }
      );
    }
  );
}

/// Tainted set `tm` after the instructions `insts[j..n)` of block `b`.
[[nodiscard]] AlVal xa_air_l_r1w_taint_insts(auto insts, auto j, auto n, auto b, auto fn, auto preds, auto tm) {
  if (j >= n) {
    return tm;
  } else {
    return xa_air_l_r1w_taint_insts(
      insts,
      al_fx_add(j, int64_t{1}),
      n,
      b,
      fn,
      preds,
      al_if(al_truthy(xa_air_l_r1w_taints_p(insts, j, b, fn, preds, tm)), [&]() { return al_put(tm, xa_air_v_dst_name(al_head(xa_air_inst_dsts(al_vec_ref(insts, j)))), true); }, [&]() { return tm; })
    );
  }
}

/// Tainted set `tm` after marking each `i64` block parameter of `params` whose incoming argument in `vals` is tainted.
[[nodiscard]] AlVal xa_air_l_r1w_taint_params(auto params, auto vals, auto tm) {
  if (al_is_null(params) || al_is_null(vals)) {
    return tm;
  } else {
    return xa_air_l_r1w_taint_params(
      al_tail(params),
      al_tail(vals),
      [&]() -> AlVal {
        if (al_equal(al_str(xa_air_v_param_type(al_head(params))), "i64") &&
          al_truthy(xa_air_l_r1w_tainted_op_p(al_head(vals), tm))) {
          return al_put(tm, xa_air_v_param_name(al_head(params)), true);
        } else {
          return tm;
        }
      }()
    );
  }
}

/// Tainted set `tm` after the edge arguments of terminator operands `args` (`blk-ref` and `sw-arm` targets).
[[nodiscard]] AlVal xa_air_l_r1w_taint_edges(auto args, auto fn, auto tm) {
  if (al_is_null(args)) {
    return tm;
  } else {
    const auto a = al_head(args);
    const auto br = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(a), al_sym("blk-ref"))) {
        return a;
      } else if (al_eq(xa_air_v_op_tag(a), al_sym("sw-arm"))) {
        return al_nth(int64_t{2}, a);
      } else {
        return nullptr;
      }
    }();
    const auto bi = al_if(al_is_null(br), [&]() { return nullptr; }, [&]() { return al_get(xa_air_fn_blkidx(fn), xa_air_v_op_arg1(br)); });
    return xa_air_l_r1w_taint_edges(
      al_tail(args),
      fn,
      [&]() -> AlVal {
        if (al_is_int(bi)) {
          return xa_air_l_r1w_taint_params(
            xa_air_blk_params(al_vec_ref(xa_air_fn_blocks(fn), bi)),
            al_nth(int64_t{2}, br),
            tm
          );
        } else {
          return tm;
        }
      }()
    );
  }
}

/// One pass of the taint analysis over `blocks[b..nb)`.
[[nodiscard]] AlVal xa_air_l_r1w_taint_blks(auto blocks, auto b, auto nb, auto fn, auto preds, auto tm) {
  if (b >= nb) {
    return tm;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto tm1 = xa_air_l_r1w_taint_insts(insts, int64_t{0}, al_len(insts), b, fn, preds, tm);
    const auto term = xa_air_blk_term(blk);
    return xa_air_l_r1w_taint_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      fn,
      preds,
      al_if((!al_is_null(term)), [&]() { return xa_air_l_r1w_taint_edges(xa_air_term_args(term), fn, tm1); }, [&]() { return tm1; })
    );
  }
}

/// Fixpoint of xa-air-l-r1w-taint-blks from `tm` (the set only grows, so it ends within the number of values).
[[nodiscard]] AlVal xa_air_l_r1w_taint_fix(auto blocks, auto nb, auto fn, auto preds, auto tm) {
  const auto tm1 = xa_air_l_r1w_taint_blks(blocks, int64_t{0}, nb, fn, preds, tm);
  if (al_len(tm1) == al_len(tm)) {
    return tm1;
  } else {
    return xa_air_l_r1w_taint_fix(blocks, nb, fn, preds, tm1);
  }
}

/// `attrs` without its `tag0` entries.
[[nodiscard]] AlVal xa_air_l_r1w_drop_tag0(auto attrs, auto acc) {
  if (al_is_null(attrs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(attrs)) && al_equal(al_str(al_head(al_head(attrs))), "tag0")) {
    return xa_air_l_r1w_drop_tag0(al_tail(attrs), acc);
  } else {
    return xa_air_l_r1w_drop_tag0(al_tail(attrs), al_cons(al_head(attrs), acc));
  }
}

/// True when `ins` is an `l.fix.word` carrying `tag0` whose operand is tainted in `tm`.
[[nodiscard]] AlVal xa_air_l_r1w_strip_p(auto ins, auto tm) {
  return al_and(
    al_equal(al_str(xa_air_inst_op(ins)), "l.fix.word"),
    [&]() -> AlVal {
      return al_and(
        xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "tag0"),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(xa_air_inst_args(ins)),
            [&]() -> AlVal {
              return xa_air_l_r1w_tainted_op_p(al_head(xa_air_inst_args(ins)), tm);
            }
          );
        }
      );
    }
  );
}

/// Instructions of one block with the `tag0` of every tainted `l.fix.word` dropped, or nil when none is.
[[nodiscard]] AlVal xa_air_l_r1w_insts(auto insts, auto i, auto n, auto tm, auto acc, auto chg) {
  if (i >= n) {
    if (al_truthy(chg)) {
      return xa_air_list_to_vec(al_reverse(acc));
    } else {
      return nullptr;
    }
  } else {
    const auto ins = al_vec_ref(insts, i);
    if (al_truthy(xa_air_l_r1w_strip_p(ins, tm))) {
      return xa_air_l_r1w_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        tm,
        al_cons(xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          xa_air_inst_op(ins),
          xa_air_inst_args(ins),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_l_r1w_drop_tag0(xa_air_inst_attrs(ins), nullptr)
        ), acc),
        true
      );
    } else {
      return xa_air_l_r1w_insts(insts, al_fx_add(i, int64_t{1}), n, tm, al_cons(ins, acc), chg);
    }
  }
}

/// Blocks `blocks[b..)` rewritten by xa-air-l-r1w-insts onto `acc`, with `chg` true once any block changed.
[[nodiscard]] AlVal xa_air_l_r1w_blks(auto blocks, auto b, auto nb, auto tm, auto acc, auto chg) {
  if (b >= nb) {
    if (al_truthy(chg)) {
      return xa_air_list_to_vec(al_reverse(acc));
    } else {
      return nullptr;
    }
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = xa_air_l_r1w_insts(insts, int64_t{0}, al_len(insts), tm, nullptr, nullptr);
    return xa_air_l_r1w_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      tm,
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

/// Scan `insts[i..n)` for R1W necessity bitmask: bit 1 `l.mul`/`l.mul.ovf` seed, bit 2 `l.fix.word` sink.
// local
[[nodiscard]] int64_t xa_air_l_r1w_need_insts(auto insts, int64_t i, int64_t n, int64_t mask) {
  if ((i >= n) || (mask == int64_t{3})) {
    return mask;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto o0 = al_if(al_is_vec(ins), [&]() { return al_at_c<2>(ins); }, [&]() { return xa_air_inst_op(ins); });
    const auto op = al_if(al_is_str(o0), [&]() { return o0; }, [&]() { return al_str(o0); });
    const auto m1 = [&]() -> AlVal {
      if (al_equal(op, "l.mul") || al_equal(op, "l.mul.ovf")) {
        return (mask | int64_t{1});
      } else if (al_equal(op, "l.fix.word")) {
        return (mask | int64_t{2});
      } else {
        return mask;
      }
    }();
    return xa_air_l_r1w_need_insts(insts, al_fx_add(i, int64_t{1}), n, m1);
  }
}

/// True when `blocks[b..nb)` contains both an `l.mul`/`l.mul.ovf` taint source and an `l.fix.word` target.
// local
[[nodiscard]] bool xa_air_l_r1w_needs_p(auto blocks, int64_t b, int64_t nb, int64_t mask) {
  if (mask == int64_t{3}) {
    return true;
  } else if (b >= nb) {
    return false;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_l_r1w_needs_p(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_l_r1w_need_insts(insts, int64_t{0}, al_len(insts), mask)
    );
  }
}

/// GC-root rule R1 legalization of a function's final AIR-L, run by both backends before instruction selection.
/// Products whose fixnum proof alien-ir-verify might not see after register allocation (no constant or call-free
/// built factor, xa-air-l-r1w-mul-ok-p) taint every `i64` value computed from them up to a proof-restoring mask or
/// shift, through block parameters too; each `l.fix.word` of a tainted value loses `tag0`, so the backend masks it.
[[nodiscard]] AlVal xa_air_l_r1w_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = xa_air_v_nblks(blocks);
  if ((nb == int64_t{0}) || (!(xa_air_l_r1w_needs_p(blocks, int64_t{0}, nb, int64_t{0})))) {
    return fn;
  } else {
    const AlMap preds0 = al_put(AlMap{}, xa_air_blk_name(al_at_c<0>(blocks)), al_cons(int64_t{1}, int64_t{-1})); // !unique
    const auto preds = xa_air_l_r1w_preds(blocks, int64_t{0}, nb, preds0);
    const auto tm = xa_air_l_r1w_taint_fix(blocks, nb, fn, preds, AlMap{});
    const auto nbs = al_if((al_len(tm) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_l_r1w_blks(blocks, int64_t{0}, nb, tm, nullptr, nullptr); });
    if (al_is_null(nbs)) {
      return fn;
    } else {
      return xa_air_mk_fn(
        xa_air_fn_name(fn),
        xa_air_fn_params(fn),
        xa_air_fn_rets(fn),
        xa_air_fn_effects(fn),
        xa_air_fn_caps(fn),
        nbs,
        xa_air_fn_valtbl(fn),
        xa_air_fn_valord(fn),
        xa_air_fn_blkidx(fn),
        xa_air_fn_attrs(fn)
      );
    }
  }
}

/// Zero-allocation static RO-data `"l_64".."l_127"` lookup via binary dispatch.
// local
[[nodiscard]] std::string xa_air_h2l_l_name_hi(int64_t vid) {
  if (vid < int64_t{96}) {
    if (vid < int64_t{80}) {
      if (vid < int64_t{72}) {
        const auto xar_case_k = vid;
        switch (al_int(xar_case_k)) {
          case int64_t{64}:
          {
            return "l_64";
          }
          case int64_t{65}:
          {
            return "l_65";
          }
          case int64_t{66}:
          {
            return "l_66";
          }
          case int64_t{67}:
          {
            return "l_67";
          }
          case int64_t{68}:
          {
            return "l_68";
          }
          case int64_t{69}:
          {
            return "l_69";
          }
          case int64_t{70}:
          {
            return "l_70";
          }
          default: {
            return "l_71";
          }
        }
      } else {
        const auto xar_case_k = vid;
        switch (al_int(xar_case_k)) {
          case int64_t{72}:
          {
            return "l_72";
          }
          case int64_t{73}:
          {
            return "l_73";
          }
          case int64_t{74}:
          {
            return "l_74";
          }
          case int64_t{75}:
          {
            return "l_75";
          }
          case int64_t{76}:
          {
            return "l_76";
          }
          case int64_t{77}:
          {
            return "l_77";
          }
          case int64_t{78}:
          {
            return "l_78";
          }
          default: {
            return "l_79";
          }
        }
      }
    } else if (vid < int64_t{88}) {
      const auto xar_case_k = vid;
      switch (al_int(xar_case_k)) {
        case int64_t{80}:
        {
          return "l_80";
        }
        case int64_t{81}:
        {
          return "l_81";
        }
        case int64_t{82}:
        {
          return "l_82";
        }
        case int64_t{83}:
        {
          return "l_83";
        }
        case int64_t{84}:
        {
          return "l_84";
        }
        case int64_t{85}:
        {
          return "l_85";
        }
        case int64_t{86}:
        {
          return "l_86";
        }
        default: {
          return "l_87";
        }
      }
    } else {
      const auto xar_case_k = vid;
      switch (al_int(xar_case_k)) {
        case int64_t{88}:
        {
          return "l_88";
        }
        case int64_t{89}:
        {
          return "l_89";
        }
        case int64_t{90}:
        {
          return "l_90";
        }
        case int64_t{91}:
        {
          return "l_91";
        }
        case int64_t{92}:
        {
          return "l_92";
        }
        case int64_t{93}:
        {
          return "l_93";
        }
        case int64_t{94}:
        {
          return "l_94";
        }
        default: {
          return "l_95";
        }
      }
    }
  } else if (vid < int64_t{112}) {
    if (vid < int64_t{104}) {
      const auto xar_case_k = vid;
      switch (al_int(xar_case_k)) {
        case int64_t{96}:
        {
          return "l_96";
        }
        case int64_t{97}:
        {
          return "l_97";
        }
        case int64_t{98}:
        {
          return "l_98";
        }
        case int64_t{99}:
        {
          return "l_99";
        }
        case int64_t{100}:
        {
          return "l_100";
        }
        case int64_t{101}:
        {
          return "l_101";
        }
        case int64_t{102}:
        {
          return "l_102";
        }
        default: {
          return "l_103";
        }
      }
    } else {
      const auto xar_case_k = vid;
      switch (al_int(xar_case_k)) {
        case int64_t{104}:
        {
          return "l_104";
        }
        case int64_t{105}:
        {
          return "l_105";
        }
        case int64_t{106}:
        {
          return "l_106";
        }
        case int64_t{107}:
        {
          return "l_107";
        }
        case int64_t{108}:
        {
          return "l_108";
        }
        case int64_t{109}:
        {
          return "l_109";
        }
        case int64_t{110}:
        {
          return "l_110";
        }
        default: {
          return "l_111";
        }
      }
    }
  } else if (vid < int64_t{120}) {
    const auto xar_case_k = vid;
    switch (al_int(xar_case_k)) {
      case int64_t{112}:
      {
        return "l_112";
      }
      case int64_t{113}:
      {
        return "l_113";
      }
      case int64_t{114}:
      {
        return "l_114";
      }
      case int64_t{115}:
      {
        return "l_115";
      }
      case int64_t{116}:
      {
        return "l_116";
      }
      case int64_t{117}:
      {
        return "l_117";
      }
      case int64_t{118}:
      {
        return "l_118";
      }
      default: {
        return "l_119";
      }
    }
  } else {
    const auto xar_case_k = vid;
    switch (al_int(xar_case_k)) {
      case int64_t{120}:
      {
        return "l_120";
      }
      case int64_t{121}:
      {
        return "l_121";
      }
      case int64_t{122}:
      {
        return "l_122";
      }
      case int64_t{123}:
      {
        return "l_123";
      }
      case int64_t{124}:
      {
        return "l_124";
      }
      case int64_t{125}:
      {
        return "l_125";
      }
      case int64_t{126}:
      {
        return "l_126";
      }
      default: {
        return "l_127";
      }
    }
  }
}

/// Zero-allocation static RO-data `"l_0".."l_127"` lookup via binary dispatch, else `cat` + `number-to-string`.
// local
[[nodiscard]] std::string xa_air_h2l_l_name(int64_t vid) {
  if ((vid < int64_t{0}) || (vid >= int64_t{128})) {
    return al_cat("l_", al_str(vid));
  } else if (vid >= int64_t{64}) {
    return xa_air_h2l_l_name_hi(vid);
  } else if (vid < int64_t{32}) {
    if (vid < int64_t{16}) {
      if (vid < int64_t{8}) {
        const auto xar_case_k = vid;
        switch (al_int(xar_case_k)) {
          case int64_t{0}:
          {
            return "l_0";
          }
          case int64_t{1}:
          {
            return "l_1";
          }
          case int64_t{2}:
          {
            return "l_2";
          }
          case int64_t{3}:
          {
            return "l_3";
          }
          case int64_t{4}:
          {
            return "l_4";
          }
          case int64_t{5}:
          {
            return "l_5";
          }
          case int64_t{6}:
          {
            return "l_6";
          }
          default: {
            return "l_7";
          }
        }
      } else {
        const auto xar_case_k = vid;
        switch (al_int(xar_case_k)) {
          case int64_t{8}:
          {
            return "l_8";
          }
          case int64_t{9}:
          {
            return "l_9";
          }
          case int64_t{10}:
          {
            return "l_10";
          }
          case int64_t{11}:
          {
            return "l_11";
          }
          case int64_t{12}:
          {
            return "l_12";
          }
          case int64_t{13}:
          {
            return "l_13";
          }
          case int64_t{14}:
          {
            return "l_14";
          }
          default: {
            return "l_15";
          }
        }
      }
    } else if (vid < int64_t{24}) {
      const auto xar_case_k = vid;
      switch (al_int(xar_case_k)) {
        case int64_t{16}:
        {
          return "l_16";
        }
        case int64_t{17}:
        {
          return "l_17";
        }
        case int64_t{18}:
        {
          return "l_18";
        }
        case int64_t{19}:
        {
          return "l_19";
        }
        case int64_t{20}:
        {
          return "l_20";
        }
        case int64_t{21}:
        {
          return "l_21";
        }
        case int64_t{22}:
        {
          return "l_22";
        }
        default: {
          return "l_23";
        }
      }
    } else {
      const auto xar_case_k = vid;
      switch (al_int(xar_case_k)) {
        case int64_t{24}:
        {
          return "l_24";
        }
        case int64_t{25}:
        {
          return "l_25";
        }
        case int64_t{26}:
        {
          return "l_26";
        }
        case int64_t{27}:
        {
          return "l_27";
        }
        case int64_t{28}:
        {
          return "l_28";
        }
        case int64_t{29}:
        {
          return "l_29";
        }
        case int64_t{30}:
        {
          return "l_30";
        }
        default: {
          return "l_31";
        }
      }
    }
  } else if (vid < int64_t{48}) {
    if (vid < int64_t{40}) {
      const auto xar_case_k = vid;
      switch (al_int(xar_case_k)) {
        case int64_t{32}:
        {
          return "l_32";
        }
        case int64_t{33}:
        {
          return "l_33";
        }
        case int64_t{34}:
        {
          return "l_34";
        }
        case int64_t{35}:
        {
          return "l_35";
        }
        case int64_t{36}:
        {
          return "l_36";
        }
        case int64_t{37}:
        {
          return "l_37";
        }
        case int64_t{38}:
        {
          return "l_38";
        }
        default: {
          return "l_39";
        }
      }
    } else {
      const auto xar_case_k = vid;
      switch (al_int(xar_case_k)) {
        case int64_t{40}:
        {
          return "l_40";
        }
        case int64_t{41}:
        {
          return "l_41";
        }
        case int64_t{42}:
        {
          return "l_42";
        }
        case int64_t{43}:
        {
          return "l_43";
        }
        case int64_t{44}:
        {
          return "l_44";
        }
        case int64_t{45}:
        {
          return "l_45";
        }
        case int64_t{46}:
        {
          return "l_46";
        }
        default: {
          return "l_47";
        }
      }
    }
  } else if (vid < int64_t{56}) {
    const auto xar_case_k = vid;
    switch (al_int(xar_case_k)) {
      case int64_t{48}:
      {
        return "l_48";
      }
      case int64_t{49}:
      {
        return "l_49";
      }
      case int64_t{50}:
      {
        return "l_50";
      }
      case int64_t{51}:
      {
        return "l_51";
      }
      case int64_t{52}:
      {
        return "l_52";
      }
      case int64_t{53}:
      {
        return "l_53";
      }
      case int64_t{54}:
      {
        return "l_54";
      }
      default: {
        return "l_55";
      }
    }
  } else {
    const auto xar_case_k = vid;
    switch (al_int(xar_case_k)) {
      case int64_t{56}:
      {
        return "l_56";
      }
      case int64_t{57}:
      {
        return "l_57";
      }
      case int64_t{58}:
      {
        return "l_58";
      }
      case int64_t{59}:
      {
        return "l_59";
      }
      case int64_t{60}:
      {
        return "l_60";
      }
      case int64_t{61}:
      {
        return "l_61";
      }
      case int64_t{62}:
      {
        return "l_62";
      }
      default: {
        return "l_63";
      }
    }
  }
}

/// Scan forward from `vid` until `"l_<vid>"` is absent from `used`, returning `(name . next-vid)`.
// local
[[nodiscard]] AlVal xa_air_h2l_fresh_l_loop(int64_t vid, auto used) {
  const auto cand = xa_air_h2l_l_name(vid);
  if (al_is_null(al_has(used, cand))) {
    return al_cons(cand, al_fx_add(vid, int64_t{1}));
  } else {
    return xa_air_h2l_fresh_l_loop(al_fx_add(vid, int64_t{1}), used);
  }
}

/// Allocate a fresh `l_*` SSA variable name avoiding all pre-existing value names in the function.
[[nodiscard]] AlVal xa_air_h2l_fresh_val(auto st) {
  const auto vid = xa_air_h2l_st_vid(st);
  const auto uv = xa_air_h2l_st_uvals(st);
  if (al_is_null(uv)) {
    return al_cons(xa_air_h2l_l_name(vid), xa_air_h2l_st_set_vid(st, al_fx_add(vid, int64_t{1})));
  } else {
    const auto r = xa_air_h2l_fresh_l_loop(vid, uv);
    return al_cons(al_head(r), xa_air_h2l_st_set_vid(st, al_tail(r)));
  }
}

/// Allocate a fresh `lb_*` basic-block label avoiding all pre-existing block labels in the function.
[[nodiscard]] AlVal xa_air_h2l_fresh_blk(auto st) {
  const auto r = xa_air_l_fresh_val_loop("lb_", xa_air_h2l_st_bid(st), xa_air_h2l_st_ublks(st));
  return al_cons(al_head(r), xa_air_h2l_st_set_bid(st, al_tail(r)));
}

/// Look up an existing shared trap block entry by trap kind in the function's trap alist.
[[nodiscard]] AlVal xa_air_h2l_trap_find(auto kind, auto lst) {
  if (al_is_null(lst)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(lst)), kind)) {
    return al_head(lst);
  } else {
    return xa_air_h2l_trap_find(kind, al_tail(lst));
  }
}

/// Shared per-function trap blocks, one per trap kind (an alist of (kind bid . src)); 'no-share inside regions.
[[nodiscard]] AlVal xa_air_h2l_ensure_type_trap_blk(auto kind, auto src, auto st) {
  const auto cur = xa_air_h2l_st_traptype(st);
  const auto ent = al_if(al_is_pair(cur), [&]() { return xa_air_h2l_trap_find(kind, cur); }, [&]() { return nullptr; });
  if (al_is_pair(ent)) {
    return al_cons(al_head(al_tail(ent)), st);
  } else if (al_eq(cur, al_sym("no-share"))) {
    return xa_air_h2l_fresh_blk(st);
  } else {
    const auto brt = xa_air_h2l_fresh_blk(st);
    const auto tblk = al_head(brt);
    return al_cons(tblk, xa_air_h2l_st_set_traptype(
      al_tail(brt),
      al_cons(al_cons(kind, al_cons(tblk, src)), cur)
    ));
  }
}

/// Emit a local cold trap block immediately when trap-block sharing is disabled (`'no-share`); no-op when shared.
[[nodiscard]] AlVal xa_air_h2l_finish_local_trap_blk(auto kind, auto tblk, auto src, auto st) {
  if (al_eq(xa_air_h2l_st_traptype(st), al_sym("no-share"))) {
    return xa_air_h2l_emit_trap_blk(tblk, kind, src, st);
  } else {
    return st;
  }
}

/// Trap block carrying the offending value (kind "i64": typed-i64 guard failure needs the value's type for the message).
/// Always emitted locally (the value is only in scope here), right after the branch that targets it.
[[nodiscard]] AlVal xa_air_h2l_emit_trap_blk_val(auto bname, auto trap_kind, auto vop, auto src, auto st) {
  [[maybe_unused]] const auto _x_th_1 = st;
  [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_open_blk(bname, nullptr, al_list("cold"), _x_th_1);
  return xa_air_h2l_close_blk(
    xa_air_mk_term(
      "trap",
      al_list(al_list(al_sym("imm-sym"), trap_kind), vop),
      src,
      nullptr
    ),
    _x_th_2
  );
}

/// Open an AIR-L basic block with empty instructions, explicit parameters, and attributes.
[[nodiscard]] AlVal xa_air_h2l_open_blk(auto bname, auto bparams, auto battrs, auto st) {
  return xa_air_h2l_st_set_blk(st, bname, bparams, nullptr, battrs);
}

/// Append a pre-constructed AIR-L instruction to the currently open block.
[[nodiscard]] AlVal xa_air_h2l_emit_inst(auto ins, auto st) {
  return xa_air_h2l_st_push_inst(st, ins);
}

/// Specialize 1-arg `tailcall.rt rt_b_print` / `rt_b_print_err` on a proven `"string"` argument to `rt_b_print*_str`.
// local
[[nodiscard]] AlVal xa_air_h2l_spec_print_term(auto term, auto kmap) {
  if ((!al_is_null(term)) && al_equal(al_str(xa_air_term_op(term)), "tailcall.rt")) {
    const auto args = xa_air_term_args(term);
    if (al_is_pair(args) &&
      (xa_list_len(args) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-sym")) &&
      al_truthy([&]() -> AlVal {
        const auto cn = al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, args)));
        return (al_equal(cn, "rt_b_print") || al_equal(cn, "rt_b_print_err"));
      }()) &&
      al_truthy(xa_air_h2l_op_is_kind_p(al_nth(int64_t{1}, args), kmap, "string"))) {
      const auto cn = (al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, args))), "rt_b_print") ? "rt_b_print_str" : "rt_b_print_err_str");
      return xa_air_mk_term(
        "tailcall.rt",
        al_list(al_list(al_sym("imm-sym"), cn), al_nth(int64_t{1}, args)),
        xa_air_term_src(term),
        xa_air_term_attrs(term)
      );
    } else {
      return term;
    }
  } else {
    return term;
  }
}

/// Record a raw block in lowering order, unpacking the shared header only once; for cold B3 error-sink blocks
/// carrying unboxed `f64` values in `f64map`, materializes `rt_f64_box` immediately before each audited sink use.
[[nodiscard]] AlVal xa_air_h2l_close_blk(auto term, auto st) {
  const auto term_2 = xa_air_h2l_spec_print_term(term, xa_air_h2l_st_kmap(st));
  const auto hdr = al_at_c<4>(st);
  const auto insts0 = al_reverse(xa_air_h2l_st_insts(st));
  const auto battrs = al_if(al_is_null(hdr), [&]() { return nullptr; }, [&]() { return al_at_c<2>(hdr); });
  const auto f64m = xa_air_h2l_st_f64map(st);
  const auto b3_p = al_and(
    (!al_is_null(f64m)),
    [&]() -> AlVal {
      return al_and(
        (al_len(f64m) > int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            xa_air_v_has_attr_p(battrs, "cold"),
            [&]() -> AlVal {
              return xa_air_h2l_b3_sink_term_p(term_2);
            }
          );
        }
      );
    }
  );
  const auto rw = al_if(al_truthy(b3_p), [&]() { return xa_air_h2l_b3_box_at_sink_l(insts0, term_2, f64m, st); }, [&]() { return al_list(insts0, term_2, st); });
  const auto fblk = [&]() -> AlVal {
    if (al_is_null(hdr)) {
      return al_list(nullptr, nullptr, al_nth(int64_t{0}, rw), al_nth(int64_t{1}, rw), nullptr);
    } else {
      return al_list(
        al_at_c<0>(hdr),
        al_at_c<1>(hdr),
        al_nth(int64_t{0}, rw),
        al_nth(int64_t{1}, rw),
        battrs
      );
    }
  }();
  return xa_air_h2l_st_add_fblk(al_nth(int64_t{2}, rw), fblk);
}

/// Emit an AIR-L instruction carrying the current source location and empty fact list.
[[nodiscard]] AlVal xa_air_h2l_emit(auto dsts, auto op, auto args, auto attrs, auto st) {
  return xa_air_h2l_emit_inst(
    xa_air_mk_inst(dsts, op, args, nullptr, xa_air_h2l_st_src(st), attrs),
    st
  );
}

/// Emit an AIR-L instruction preserving explicit type/aliasing facts and attributes.
[[nodiscard]] AlVal xa_air_h2l_emit_facts(auto dsts, auto op, auto args, auto facts, auto attrs, auto st) {
  return xa_air_h2l_emit_inst(
    xa_air_mk_inst(dsts, op, args, facts, xa_air_h2l_st_src(st), attrs),
    st
  );
}

/// Emit a single-destination AIR-L instruction writing into an already-named SSA variable (noting a fixnum built by
/// construction, xa-air-h2l-note-fxw).
[[nodiscard]] AlVal xa_air_h2l_emit_dst(auto dname, auto ty, auto op, auto args, auto attrs, auto st) {
  return xa_air_h2l_emit(
    al_list(al_list(dname, ty)),
    op,
    args,
    attrs,
    xa_air_h2l_note_fxw(dname, op, args, st)
  );
}

/// Emit a single-destination AIR-L instruction into a fresh `l_*` SSA variable with no attributes.
[[nodiscard]] AlVal xa_air_h2l_emit_fresh(auto ty, auto op, auto args, auto st) {
  const auto vid = xa_air_h2l_st_vid(st);
  const auto uv = xa_air_h2l_st_uvals(st);
  if (al_is_null(uv)) {
    const auto vn = xa_air_h2l_l_name(vid);
    const auto ins = xa_air_mk_inst(
      al_list(al_list(vn, ty)),
      op,
      args,
      nullptr,
      xa_air_h2l_st_src(st),
      nullptr
    );
    return al_cons(vn, xa_air_h2l_st_set_vid_inst(st, al_fx_add(vid, int64_t{1}), ins));
  } else {
    const auto vr = xa_air_h2l_fresh_l_loop(vid, uv);
    const auto vn = al_head(vr);
    const auto ins = xa_air_mk_inst(
      al_list(al_list(vn, ty)),
      op,
      args,
      nullptr,
      xa_air_h2l_st_src(st),
      nullptr
    );
    return al_cons(vn, xa_air_h2l_st_set_vid_inst(st, al_tail(vr), ins));
  }
}

/// Emit a single-destination AIR-L instruction into a fresh `l_*` SSA variable with explicit attributes.
[[nodiscard]] AlVal xa_air_h2l_emit_fresh_attrs(auto ty, auto op, auto args, auto attrs, auto st) {
  const auto vid = xa_air_h2l_st_vid(st);
  const auto uv = xa_air_h2l_st_uvals(st);
  if (al_is_null(uv)) {
    const auto vn = xa_air_h2l_l_name(vid);
    const auto ins = xa_air_mk_inst(
      al_list(al_list(vn, ty)),
      op,
      args,
      nullptr,
      xa_air_h2l_st_src(st),
      attrs
    );
    return al_cons(vn, xa_air_h2l_st_set_vid_inst(st, al_fx_add(vid, int64_t{1}), ins));
  } else {
    const auto vr = xa_air_h2l_fresh_l_loop(vid, uv);
    const auto vn = al_head(vr);
    const auto ins = xa_air_mk_inst(
      al_list(al_list(vn, ty)),
      op,
      args,
      nullptr,
      xa_air_h2l_st_src(st),
      attrs
    );
    return al_cons(vn, xa_air_h2l_st_set_vid_inst(st, al_tail(vr), ins));
  }
}

/// Construct an unconditional AIR-L `jump` terminator forwarding SSA variable arguments.
[[nodiscard]] AlVal xa_air_h2l_jump_term(auto target, auto arg_vars, auto src) {
  return xa_air_mk_term(
    "jump",
    al_list(al_list(al_sym("blk-ref"), target, xa_air_l_map_vars(arg_vars, nullptr))),
    src,
    nullptr
  );
}

/// Construct a conditional AIR-L `br` terminator forwarding branch arguments to both target blocks.
[[nodiscard]] AlVal xa_air_h2l_br_term(auto cond_v, auto t_blk, auto t_args, auto f_blk, auto f_args, auto src) {
  return xa_air_mk_term(
    "br",
    al_list(
      al_list(al_sym("var"), cond_v),
      al_list(al_sym("blk-ref"), t_blk, xa_air_l_map_vars(t_args, nullptr)),
      al_list(al_sym("blk-ref"), f_blk, xa_air_l_map_vars(f_args, nullptr))
    ),
    src,
    nullptr
  );
}

/// Emit a standalone cold basic block terminating immediately with `(trap <kind>)`.
[[nodiscard]] AlVal xa_air_h2l_emit_trap_blk(auto bname, auto trap_kind, auto src, auto st) {
  [[maybe_unused]] const auto _x_th_1 = st;
  [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_open_blk(bname, nullptr, al_list("cold"), _x_th_1);
  return xa_air_h2l_close_blk(
    xa_air_mk_term("trap", al_list(al_list(al_sym("imm-sym"), trap_kind)), src, nullptr),
    _x_th_2
  );
}

/// True when every element in `[i, n)` of static vector datum `v` is an inline 61-bit fixnum (never BigInt/f64/heap).
[[nodiscard]] AlVal xa_air_h2l_all_fix_vec_p(auto v, auto i, auto n) {
  if (i >= n) {
    return true;
  } else {
    const auto e = al_vec_ref(v, i);
    if (al_is_int(e) &&
      al_is_null(al_is_f64(e)) &&
      (e >= int64_t{-1152921504606846976LL}) &&
      (e <= int64_t{1152921504606846975LL})) {
      return xa_air_h2l_all_fix_vec_p(v, al_fx_add(i, int64_t{1}), n);
    } else {
      return nullptr;
    }
  }
}

/// Fact / kind helpers for H->L
/// Map each module data label to its runtime kind string (`string`, `f64`, `vec`, `pair`, `bigint`); a string
/// payload of at most 32 bytes is also kept under "$s:<label>" for `xa-air-h2l-short-str-const`, an `f64`
/// payload under "$f:<label>" for `xa-air-h2l-f64-const-raw`, and a plain subtag-104 `vec` literal's exact
/// length under "$vl:<label>" (plus "$vf:<label>" = t when every element is a fixnum).
[[nodiscard]] AlVal xa_air_h2l_build_data_kinds(auto data, auto acc) {
  if (al_is_null(data)) {
    return acc;
  } else {
    const auto d = al_head(data);
    return xa_air_h2l_build_data_kinds(
      al_tail(data),
      [&]() -> AlVal {
        if (al_is_pair(d) && al_is_pair(al_tail(d)) && al_is_str(al_nth(int64_t{0}, d))) {
          const auto k = al_str(al_nth(int64_t{1}, d));
          const auto pl_p = al_is_pair(al_tail(al_tail(d)));
          const auto acc1 = xa_sb_put(al_nth(int64_t{0}, d), k, acc);
          if (al_equal(k, "string") &&
            al_truthy(pl_p) &&
            al_is_str(al_nth(int64_t{2}, d)) &&
            (al_len(al_nth(int64_t{2}, d)) <= int64_t{32})) {
            return xa_sb_put(al_cat("$s:", al_nth(int64_t{0}, d)), al_nth(int64_t{2}, d), acc1);
          } else if (al_equal(k, "f64") && al_truthy(pl_p) && al_is_f64(al_nth(int64_t{2}, d))) {
            return xa_sb_put(al_cat("$f:", al_nth(int64_t{0}, d)), al_nth(int64_t{2}, d), acc1);
          } else if (al_equal(k, "vec") && al_truthy(pl_p) && al_is_vec(al_nth(int64_t{2}, d))) {
            const auto v = al_nth(int64_t{2}, d);
            const auto vn = al_len(v);
            const auto acc2 = xa_sb_put(al_cat("$vl:", al_nth(int64_t{0}, d)), vn, acc1);
            if (al_truthy(xa_air_h2l_all_fix_vec_p(v, int64_t{0}, vn))) {
              return xa_sb_put(al_cat("$vf:", al_nth(int64_t{0}, d)), true, acc2);
            } else {
              return acc2;
            }
          } else if (al_equal(k, "bigint") &&
            al_truthy(pl_p) &&
            al_is_int(al_nth(int64_t{2}, d)) &&
            al_is_null(al_is_f64(al_nth(int64_t{2}, d)))) {
            const auto nv = al_nth(int64_t{2}, d);
            const auto u64 = al_mod(nv, al_big_int("18446744073709551616"));
            const auto i64v = al_if((u64 >= al_big_int("9223372036854775808")), [&]() { return (u64 - al_big_int("18446744073709551616")); }, [&]() { return u64; });
            const auto acc2 = xa_sb_put(al_cat("$i:", al_nth(int64_t{0}, d)), i64v, acc1);
            if ((nv >= int64_t{0}) && (nv < al_big_int("18446744073709551616"))) {
              return xa_sb_put(al_cat("$u:", al_nth(int64_t{0}, d)), true, acc2);
            } else {
              return acc2;
            }
          } else {
            return acc1;
          }
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Extract the first recognized runtime kind name from an AIR fact list (`"pair"`, `("kind" "pair")`, or the
/// fixnum fact `"fix"`, which maps to kind "fix").
[[nodiscard]] AlVal xa_air_h2l_extract_fact_kind(auto facts) {
  if (al_is_null(facts)) {
    return nullptr;
  } else {
    const auto f = al_head(facts);
    if (al_is_str(f)) {
      if (al_equal(f, "fix") || (!al_is_null(xa_air_kind_info(f)))) {
        return f;
      } else {
        return xa_air_h2l_extract_fact_kind(al_tail(facts));
      }
    } else if (al_is_pair(f) && al_equal(al_str(al_head(f)), "kind") && al_is_pair(al_tail(f))) {
      return al_str(al_nth(int64_t{1}, f));
    } else {
      return xa_air_h2l_extract_fact_kind(al_tail(facts));
    }
  }
}

/// Check whether a variable operand is recorded as having `target-kind` in the function's kind map.
[[nodiscard]] AlVal xa_air_h2l_op_is_kind_p(auto orig_op, auto kind_map, auto target_kind) {
  return (al_eq(xa_air_v_op_tag(orig_op), al_sym("var")) &&
    al_equal(xa_sb_get_val(xa_air_v_op_arg1(orig_op), kind_map), target_kind));
}

/// Normalize short kind aliases (`str`/`sym`/`clo`/`struct`) before kind-disjointness checks.
[[nodiscard]] AlVal xa_air_h2l_norm_kind(auto k) {
  if (al_equal(k, "str")) {
    return "string";
  } else if (al_equal(k, "sym")) {
    return "symbol";
  } else if (al_equal(k, "clo")) {
    return "closure";
  } else if (al_equal(k, "struct")) {
    return "vec";
  } else {
    return k;
  }
}

/// Return the known static kind string of a variable operand from `kind-map` or the verifier fact chain, else nil.
[[nodiscard]] AlVal xa_air_h2l_op_known_kind(auto op, auto kind_map, auto valtbl, auto blocks) {
  if (!(al_eq(xa_air_v_op_tag(op), al_sym("var")))) {
    return nullptr;
  } else {
    const auto vn = xa_air_v_op_arg1(op);
    const auto km = xa_sb_get_val(vn, kind_map);
    if (al_is_str(km)) {
      return km;
    } else if (al_is_null(valtbl) || al_is_null(blocks)) {
      return nullptr;
    } else {
      const auto kf = xa_air_v_chain_get_fact_loop(vn, "kind", valtbl, blocks, AlMap{}, int64_t{0});
      if (al_is_null(kf)) {
        return nullptr;
      } else {
        return al_str(al_tail(kf));
      }
    }
  }
}

/// Test whether a value statically known to have kind `known` (or nil if unknown) can possibly match `target`.
[[nodiscard]] AlVal xa_air_h2l_kind_may_be_p(auto known, auto target) {
  if (al_is_null(known)) {
    return true;
  } else {
    const auto kk = xa_air_h2l_norm_kind(known);
    const auto tk = xa_air_h2l_norm_kind(target);
    if (al_equal(kk, tk)) {
      return true;
    } else if (al_equal(tk, "vec")) {
      return (al_equal(kk, "raw-f64-struct") || al_equal(kk, "raw-i64-struct"));
    } else if (al_equal(tk, "raw-f64-struct") || al_equal(tk, "raw-i64-struct")) {
      return al_equal(kk, "vec");
    } else if (al_equal(tk, "pair")) {
      return al_equal(kk, "list");
    } else if (al_equal(tk, "nil")) {
      return al_equal(kk, "list");
    } else if (al_equal(tk, "list")) {
      return (al_equal(kk, "pair") || al_equal(kk, "nil"));
    } else if (al_equal(tk, "number")) {
      return (al_equal(kk, "fix") ||
        al_equal(kk, "bigint") ||
        al_equal(kk, "int") ||
        al_equal(kk, "f64"));
    } else if (al_equal(tk, "fix") || al_equal(tk, "bigint")) {
      return (al_equal(kk, "number") || al_equal(kk, "int"));
    } else if (al_equal(tk, "f64")) {
      return al_equal(kk, "number");
    } else if (al_equal(tk, "int")) {
      return (al_equal(kk, "fix") || al_equal(kk, "bigint") || al_equal(kk, "number"));
    } else {
      return nullptr;
    }
  }
}

/// Test whether `op` can possibly have runtime kind `target`, avoiding dead tagged loads on conflicting `(kind ...)` facts.
[[nodiscard]] AlVal xa_air_h2l_op_may_be_kind_p(auto op, auto kind_map, auto valtbl, auto blocks, auto target) {
  return xa_air_h2l_kind_may_be_p(xa_air_h2l_op_known_kind(op, kind_map, valtbl, blocks), target);
}

/// True for `at` on a receiver proven to be an i32/u8 vector or a string: every element or byte code it returns is a
/// fixnum (any other outcome traps), so arithmetic and index uses of the result need no tag test.
[[nodiscard]] AlVal xa_air_h2l_at_fix_p(auto rtn, auto args, auto kind_map) {
  return al_and(
    al_equal(rtn, "rt_b_at"),
    [&]() -> AlVal {
      return al_and(
        (xa_list_len(args) == int64_t{3}),
        [&]() -> AlVal {
          return al_and(
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto k = xa_sb_get_val(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), kind_map);
                return (al_equal(k, "i32-vec") ||
                  al_equal(k, "u8-vec") ||
                  al_equal(k, "string") ||
                  al_equal(k, "str"));
              }();
            }
          );
        }
      );
    }
  );
}

/// Infer the static runtime kind produced by an AIR-H instruction from its facts, opcode, constant
/// payload, or runtime callee.
[[nodiscard]] AlVal xa_air_h2l_inst_kind(auto op, auto args, auto facts, auto kind_map, auto data_map) {
  const auto fk = xa_air_h2l_extract_fact_kind(facts);
  if (!al_is_null(fk)) {
    return fk;
  } else if (al_equal(op, "h.const")) {
    if (al_is_null(args)) {
      return nullptr;
    } else {
      const auto tg = xa_air_v_op_tag(al_head(args));
      if (al_eq(tg, al_sym("imm-i"))) {
        return "fix";
      } else if (al_eq(tg, al_sym("imm-nil"))) {
        return "nil";
      } else if (al_eq(tg, al_sym("imm-sym"))) {
        return "symbol";
      } else if (al_eq(tg, al_sym("imm-str"))) {
        return "string";
      } else if (al_eq(tg, al_sym("imm-data"))) {
        return xa_sb_get_val(al_str(xa_air_v_op_arg1(al_head(args))), data_map);
      } else {
        return nullptr;
      }
    }
  } else if (al_equal(op, "l.fix.word")) {
    return "fix";
  } else if (al_string_eq_at(op, int64_t{0}, "l.")) {
    return nullptr;
  } else if (al_equal(op, "h.refine")) {
    const auto f1 = al_if(al_is_pair(al_tail(args)), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{1}, args)); }, [&]() { return nullptr; });
    const auto rk = al_if(al_is_null(f1), [&]() { return nullptr; }, [&]() { return xa_air_h2l_extract_fact_kind(al_list(f1)); });
    if (!al_is_null(rk)) {
      return rk;
    } else if (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
      return xa_sb_get_val(xa_air_v_op_arg1(al_head(args)), kind_map);
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "h.check")) {
    if (al_is_pair(args)) {
      return al_str(xa_air_v_op_arg1(al_head(args)));
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "h.cons")) {
    return "pair";
  } else if (al_equal(op, "h.vec.new")) {
    return "vec";
  } else if (al_equal(op, "h.f64.box")) {
    return "f64";
  } else if (al_equal(op, "h.map.put") || al_equal(op, "h.map.put.reuse")) {
    return "map";
  } else if ((al_string_eq_at(op, int64_t{0}, "h.fx.") &&
      ((!al_is_null(xa_air_h2l_fx_bin_l_op(op))) ||
        al_equal(op, "h.fx.mul") ||
        al_equal(op, "h.fx.shl") ||
        al_equal(op, "h.fx.shr") ||
        al_equal(op, "h.fx.div") ||
        al_equal(op, "h.fx.mod"))) ||
    al_equal(op, "h.vec.len") ||
    al_equal(op, "h.str.len") ||
    al_equal(op, "h.str.byte")) {
    return "fix";
  } else if (al_equal(op, "call.rt")) {
    const auto rtn = al_if((al_is_pair(args) && al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-sym"))), [&]() { return al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, args))); }, [&]() { return nullptr; });
    if (al_equal(rtn, "rt_b_f64_add") ||
      al_equal(rtn, "rt_b_f64_sub") ||
      al_equal(rtn, "rt_b_f64_mul") ||
      al_equal(rtn, "rt_b_f64_div") ||
      al_equal(rtn, "rt_b_f64_fma") ||
      al_equal(rtn, "rt_b_f32_fma") ||
      al_equal(rtn, "rt_b_f64_sqrt") ||
      al_equal(rtn, "rt_b_f64_floor") ||
      al_equal(rtn, "rt_b_f64_ceil") ||
      al_equal(rtn, "rt_b_f64_trunc") ||
      al_equal(rtn, "rt_b_f64") ||
      al_equal(rtn, "rt_b_f64_i64")) {
      return "f64";
    } else if (al_equal(rtn, "rt_b_make_map") ||
      al_equal(rtn, "rt_b_map_put") ||
      al_equal(rtn, "rt_fbip_map_put") ||
      al_equal(rtn, "rt_b_map_from_pairs") ||
      al_equal(rtn, "rt_b_map_merge") ||
      al_equal(rtn, "rt_b_map_del")) {
      return "map";
    } else if (al_equal(rtn, "rt_b_sym") ||
      al_equal(rtn, "rt_b_string_to_symbol") ||
      al_equal(rtn, "rt_str_range_to_sym")) {
      return "symbol";
    } else if (al_equal(rtn, "rt_b_f64_to_str") ||
      al_equal(rtn, "rt_b_str") ||
      al_equal(rtn, "rt_str_append2") ||
      al_equal(rtn, "rt_b_string_append") ||
      al_equal(rtn, "rt_b_number_to_string") ||
      al_equal(rtn, "rt_b_symbol_to_string") ||
      al_equal(rtn, "rt_b_mmap_file") ||
      al_equal(rtn, "rt_b_read_file") ||
      al_equal(rtn, "rt_b_bytes_concat") ||
      al_equal(rtn, "rt_b_strbuf_to_str") ||
      al_equal(rtn, "rt_b_print_str") ||
      al_equal(rtn, "rt_b_print_err_str")) {
      return "string";
    } else if (al_equal(rtn, "rt_b_vec") ||
      al_equal(rtn, "rt_b_vec_set") ||
      al_equal(rtn, "rt_fbip_vec_set")) {
      return "vec";
    } else if (al_equal(rtn, "rt_b_f64_vec_ref") ||
      al_equal(rtn, "rt_b_f32_vec_ref") ||
      al_equal(rtn, "rt_ext_bytes_f32_dot_at") ||
      al_equal(rtn, "rt_ext_bytes_f32_l2_at") ||
      al_equal(rtn, "rt_ffi_read_f64") ||
      al_equal(rtn, "rt_ffi_read_f32") ||
      al_equal(rtn, "rt_ffi_f64_dot_ptr") ||
      (al_equal(rtn, "rt_b_at") &&
        (xa_list_len(args) == int64_t{3}) &&
        (al_truthy(xa_air_h2l_op_is_kind_p(al_nth(int64_t{1}, args), kind_map, "f64-vec")) ||
          al_truthy(xa_air_h2l_op_is_kind_p(al_nth(int64_t{1}, args), kind_map, "f32-vec"))))) {
      return "f64";
    } else if (al_equal(rtn, "rt_b_i64_vec_make") ||
      al_equal(rtn, "rt_b_i64_vec_from_list") ||
      al_equal(rtn, "rt_b_i64_vec_set") ||
      al_equal(rtn, "rt_fbip_i64_vec_set") ||
      al_truthy(xa_word_ntt_rt_p(rtn)) ||
      al_equal(rtn, "rt_b_fd_mmap_read_i64_vec") ||
      al_equal(rtn, "rt_b_bytes_to_i64_vec") ||
      al_equal(rtn, "rt_b_i32_vec_hist")) {
      return "i64-vec";
    } else if (al_equal(rtn, "rt_b_f64_vec_from_list") ||
      al_equal(rtn, "rt_b_f64_vec_set") ||
      al_equal(rtn, "rt_fbip_f64_vec_set") ||
      al_equal(rtn, "rt_b_fd_mmap_read_f64_vec") ||
      al_equal(rtn, "rt_b_bytes_to_f64_vec") ||
      al_equal(rtn, "rt_b_f64_vec_scatter_add") ||
      al_equal(rtn, "rt_b_f64_vec_mul_add1")) {
      return "f64-vec";
    } else if (al_equal(rtn, "rt_b_i32_vec_make") ||
      al_equal(rtn, "rt_b_i32_vec_from_list") ||
      al_equal(rtn, "rt_b_i32_vec_set") ||
      al_equal(rtn, "rt_fbip_i32_vec_set") ||
      al_equal(rtn, "rt_b_fd_mmap_read_i32_vec") ||
      al_equal(rtn, "rt_b_bytes_to_i32_vec") ||
      al_equal(rtn, "rt_b_i32_vec_filter_range") ||
      al_equal(rtn, "rt_b_f64_vec_filter_sel") ||
      al_equal(rtn, "rt_b_i32_vec_pack_cond") ||
      al_equal(rtn, "rt_b_i32_vec_filter_sel")) {
      return "i32-vec";
    } else if (al_equal(rtn, "rt_b_f32_vec_make") ||
      al_equal(rtn, "rt_b_f32_vec_from_list") ||
      al_equal(rtn, "rt_b_f32_vec_set") ||
      al_equal(rtn, "rt_fbip_f32_vec_set") ||
      al_equal(rtn, "rt_b_fd_mmap_read_f32_vec") ||
      al_equal(rtn, "rt_b_bytes_to_f32_vec")) {
      return "f32-vec";
    } else if (al_equal(rtn, "rt_b_u8_vec_make") ||
      al_equal(rtn, "rt_b_u8_vec_from_list") ||
      al_equal(rtn, "rt_b_u8_vec_set") ||
      al_equal(rtn, "rt_fbip_u8_vec_set") ||
      al_equal(rtn, "rt_b_fd_mmap_read_u8") ||
      al_equal(rtn, "rt_b_i32_vec_mask_range") ||
      al_equal(rtn, "rt_b_f64_vec_mask_filter")) {
      return "u8-vec";
    } else if (al_equal(rtn, "rt_ext_bytes_from_str") ||
      al_equal(rtn, "rt_ext_bytes_slice") ||
      al_equal(rtn, "rt_ffi_ext_bytes_wrap")) {
      return "ext-bytes";
    } else if (al_equal(rtn, "rt_mut_bytes_set_u8") ||
      al_equal(rtn, "rt_mut_bytes_set_u16") ||
      al_equal(rtn, "rt_mut_bytes_set_u32") ||
      al_equal(rtn, "rt_mut_bytes_set_i64") ||
      al_equal(rtn, "rt_mut_bytes_fill") ||
      al_equal(rtn, "rt_mut_bytes_copy_from") ||
      al_equal(rtn, "rt_mut_bytes_swizzle4") ||
      al_equal(rtn, "rt_mut_bytes_color_conv") ||
      al_equal(rtn, "rt_mut_bytes_png_unfilter") ||
      al_equal(rtn, "rt_mut_bytes_yuv420_to_rgba")) {
      return "mut-bytes";
    } else if (al_equal(rtn, "rt_ext_bytes_to_str")) {
      return "string";
    } else if (al_equal(rtn, "rt_ext_bytes_len") ||
      al_equal(rtn, "rt_ext_bytes_u8_at") ||
      al_equal(rtn, "rt_ext_bytes_u16_at") ||
      al_equal(rtn, "rt_ext_bytes_u32_at") ||
      al_equal(rtn, "rt_ext_bytes_crc32c") ||
      al_equal(rtn, "rt_ext_bytes_cmp_str_range") ||
      al_equal(rtn, "rt_mut_bytes_len") ||
      al_equal(rtn, "rt_mut_bytes_u8_at") ||
      al_equal(rtn, "rt_mut_bytes_u16_at") ||
      al_equal(rtn, "rt_mut_bytes_u32_at")) {
      return "fix";
    } else if (al_equal(rtn, "rt_b_i64_vec_ref") ||
      al_equal(rtn, "rt_i64_to_val") ||
      al_equal(rtn, "rt_u64_to_val") ||
      al_equal(rtn, "rt_b_f64_to_int") ||
      al_equal(rtn, "rt_b_int") ||
      al_equal(rtn, "rt_ffi_i64_to_val") ||
      al_equal(rtn, "rt_ffi_u64_to_val") ||
      al_equal(rtn, "rt_ffi_read_i64") ||
      al_equal(rtn, "rt_ffi_read_i32") ||
      al_equal(rtn, "rt_ffi_read_u32") ||
      al_equal(rtn, "rt_ffi_read_u8") ||
      al_equal(rtn, "rt_ffi_read_u32_be") ||
      al_equal(rtn, "rt_ffi_read_u64_be")) {
      return "int";
    } else if (al_equal(rtn, "rt_add2") ||
      al_equal(rtn, "rt_sub2") ||
      al_equal(rtn, "rt_mul2") ||
      al_equal(rtn, "rt_div2") ||
      al_equal(rtn, "rt_mod2") ||
      al_equal(rtn, "rt_neg")) {
      return "number";
    } else if (al_equal(rtn, "rt_b_future")) {
      return "future";
    } else if (al_equal(rtn, "rt_b_len") ||
      al_equal(rtn, "rt_b_length") ||
      al_equal(rtn, "rt_b_i64_vec_len") ||
      al_equal(rtn, "rt_b_f64_vec_len") ||
      al_equal(rtn, "rt_b_i32_vec_len") ||
      al_equal(rtn, "rt_b_f32_vec_len") ||
      al_equal(rtn, "rt_b_u8_vec_len") ||
      al_equal(rtn, "rt_b_i32_vec_ref") ||
      al_equal(rtn, "rt_b_u8_vec_ref") ||
      al_equal(rtn, "rt_b_vec_len") ||
      al_equal(rtn, "rt_b_string_length") ||
      al_equal(rtn, "rt_b_bytes_skip_ws") ||
      al_equal(rtn, "rt_b_bytes_scan_atom") ||
      al_equal(rtn, "rt_b_bytes_find_byte") ||
      al_truthy(xa_word_rt_fix_p(rtn)) ||
      al_equal(rtn, "rt_b_bytes_crc32c") ||
      al_equal(rtn, "rt_b_i64_vec_count_distinct_sel") ||
      al_equal(rtn, "rt_b_bytes_find_byte_in") ||
      al_equal(rtn, "rt_b_bytes_find_json_special") ||
      al_equal(rtn, "rt_b_bytes_find_html_special") ||
      al_equal(rtn, "rt_b_bytes_skip_json_ws") ||
      al_equal(rtn, "rt_b_strbuf_len") ||
      al_truthy(xa_air_h2l_at_fix_p(rtn, args, kind_map))) {
      return "fix";
    } else {
      return xa_word_rt_kind(rtn);
    }
  } else {
    return nullptr;
  }
}

/// True when an `h.refine` re-proves a heap kind contradicting the static kind its input already carries, so
/// collapsing the refinement into that input would strip the justification a guarded header or field read at a
/// negative offset needs to pass `xa-air-verify-mod` on the AIR-L module. Such a refinement is lowered as a
/// real AIR-L instruction (both backend kits emit it as a move) instead of being substituted away.
[[nodiscard]] AlVal xa_air_h2l_refine_narrows_p(auto args, auto kind_map) {
  if ((!al_is_pair(args)) ||
    (!al_is_pair(al_tail(args))) ||
    (!(al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))))) {
    return nullptr;
  } else {
    const auto f1 = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
    const auto rk = al_if(al_is_null(f1), [&]() { return nullptr; }, [&]() { return xa_air_h2l_extract_fact_kind(al_list(f1)); });
    const auto pk = xa_sb_get_val(xa_air_v_op_arg1(al_head(args)), kind_map);
    return ((!al_is_null(rk)) && (!al_is_null(pk)) && (!(al_equal(rk, pk))));
  }
}

/// Kind classification for h.is / h.check
/// Classify an AIR kind name into its low-level representation test: exact word (`nil`), 3-bit low tag,
/// heap header subtag list, `list`, or `number`.
[[nodiscard]] AlVal xa_air_h2l_kind_spec(auto k) {
  if (al_equal(k, "nil")) {
    return al_cons(al_sym("word"), int64_t{7});
  } else if (al_equal(k, "fix")) {
    return al_cons(al_sym("tag"), int64_t{0});
  } else if (al_equal(k, "pair")) {
    return al_cons(al_sym("tag"), int64_t{1});
  } else if (al_equal(k, "string") || al_equal(k, "str")) {
    return al_cons(al_sym("tag"), int64_t{2});
  } else if (al_equal(k, "symbol") || al_equal(k, "sym")) {
    return al_cons(al_sym("tag"), int64_t{3});
  } else if (al_equal(k, "closure") || al_equal(k, "clo")) {
    return al_cons(al_sym("tag"), int64_t{4});
  } else if (al_equal(k, "bigint")) {
    return al_cons(al_sym("tag"), int64_t{6});
  } else if (al_equal(k, "number")) {
    return al_cons(al_sym("number"), nullptr);
  } else if (al_equal(k, "list")) {
    return al_cons(al_sym("list"), nullptr);
  } else if (al_equal(k, "cell")) {
    return al_cons(al_sym("subtags"), al_list(int64_t{40}));
  } else if (al_equal(k, "f64-vec")) {
    return al_cons(al_sym("subtags"), al_list(int64_t{56}));
  } else if (al_equal(k, "ext-bytes")) {
    return al_cons(al_sym("subtags"), al_list(int64_t{64}));
  } else if (al_equal(k, "mut-bytes")) {
    return al_cons(al_sym("subtags"), al_list(int64_t{96}));
  } else if (al_equal(k, "pid")) {
    return al_cons(al_sym("subtags"), al_list(int64_t{72}));
  } else if (al_equal(k, "f32-vec")) {
    return al_cons(al_sym("subtags"), al_list(int64_t{88}));
  } else if (al_equal(k, "vec") || al_equal(k, "struct")) {
    return al_cons(al_sym("subtags"), al_list(int64_t{104}, int64_t{120}, int64_t{152}));
  } else if (al_equal(k, "raw-f64-struct")) {
    return al_cons(al_sym("subtags"), al_list(int64_t{120}));
  } else if (al_equal(k, "i64-vec")) {
    return al_cons(al_sym("subtags"), al_list(int64_t{136}));
  } else if (al_equal(k, "raw-i64-struct")) {
    return al_cons(al_sym("subtags"), al_list(int64_t{152}));
  } else if (al_equal(k, "map")) {
    return al_cons(al_sym("subtags"), al_list(int64_t{168}));
  } else if (al_equal(k, "future")) {
    return al_cons(al_sym("subtags"), al_list(int64_t{176}));
  } else if (al_equal(k, "i32-vec")) {
    return al_cons(al_sym("subtags"), al_list(int64_t{184}));
  } else if (al_equal(k, "slice")) {
    return al_cons(al_sym("subtags"), al_list(int64_t{200}));
  } else if (al_equal(k, "strbuf")) {
    return al_cons(al_sym("subtags"), al_list(int64_t{208}));
  } else if (al_equal(k, "f64")) {
    return al_cons(al_sym("subtags"), al_list(int64_t{216}));
  } else if (al_equal(k, "hnode")) {
    return al_cons(al_sym("subtags"), al_list(int64_t{232}));
  } else if (al_equal(k, "u8-vec")) {
    return al_cons(al_sym("subtags"), al_list(int64_t{248}));
  } else {
    return nullptr;
  }
}

/// Refine a value on the edge where its 3-bit pointer tag was just proven to be 5, so the header read at `-5`
/// stays inside the window `xa-air-verify-mod` checks even when the value still carries a disjoint static kind
/// fact. A union member guard reaches exactly that: `(or f64 str)` tests the `f64` subtag on a value the
/// compiler already knows is a string. Non-variable operands carry no facts and pass through unchanged.
[[nodiscard]] AlVal xa_air_h2l_refine_tag5(auto x_op, auto st) {
  if (!(al_eq(xa_air_v_op_tag(x_op), al_sym("var")))) {
    return al_cons(x_op, st);
  } else {
    const auto rr = xa_air_h2l_emit_fresh(
      "val",
      "h.refine",
      al_list(x_op, al_list(al_sym("imm-fact"), al_list("tag", int64_t{5}))),
      st
    );
    return al_cons(al_list(al_sym("var"), al_head(rr)), al_tail(rr));
  }
}

/// Emit a short-circuiting chain of `l.eq` branches checking an object's masked header subtag against one
/// or more valid subtag codes.
[[nodiscard]] AlVal xa_air_h2l_emit_subtag_loop(auto subv, auto subtags, auto jblk, auto src, auto st) {
  const auto st1 = al_head(subtags);
  const auto rem = al_tail(subtags);
  if (al_is_null(rem)) {
    const auto cr = xa_air_h2l_emit_fresh(
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), subv), al_list(al_sym("imm-i"), st1)),
      st
    );
    const auto st2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(cr)), src), al_tail(cr));
    return st2;
  } else {
    const auto cr = xa_air_h2l_emit_fresh(
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), subv), al_list(al_sym("imm-i"), st1)),
      st
    );
    const auto brn = xa_air_h2l_fresh_blk(al_tail(cr));
    const auto nblk = al_head(brn);
    [[maybe_unused]] const auto _x_th_1 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(cr), jblk, al_list(al_head(cr)), nblk, nullptr, src),
      al_tail(brn)
    );
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_open_blk(nblk, nullptr, nullptr, _x_th_1);
    return xa_air_h2l_emit_subtag_loop(subv, rem, jblk, src, _x_th_2);
  }
}

/// Choose the destination `b1` SSA variable name for a multi-block `h.is` join block (reusing `dst-opt`
/// or allocating fresh).
[[nodiscard]] AlVal xa_air_h2l_emit_is_join_res(auto dst_opt, auto st) {
  if (al_is_null(dst_opt)) {
    return xa_air_h2l_fresh_val(st);
  } else {
    return al_cons(dst_opt, st);
  }
}

/// Lower an `h.is` / `h.check` runtime kind test into AIR-L low-tag, word, or tag-5 header subtag comparisons.
[[nodiscard]] AlVal xa_air_h2l_emit_is(auto kind, auto x_op, auto dst_opt, auto st) {
  const auto spec = xa_air_h2l_kind_spec(kind);
  const auto known = xa_air_h2l_op_known_kind(x_op, xa_air_h2l_st_kmap(st), nullptr, nullptr);
  const auto src = xa_air_h2l_st_src(st);
  if (al_is_null(spec) || (!(al_truthy(xa_air_h2l_kind_may_be_p(known, kind))))) {
    if (al_is_null(dst_opt)) {
      return xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{1})),
        st
      );
    } else {
      return al_cons(dst_opt, xa_air_h2l_emit_dst(
        dst_opt,
        "b1",
        "l.eq",
        al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{1})),
        nullptr,
        st
      ));
    }
  } else if (al_eq(al_head(spec), al_sym("number")) &&
    (al_equal(known, "fix") ||
      al_equal(known, "bigint") ||
      al_equal(known, "f64") ||
      al_equal(known, "number"))) {
    if (al_is_null(dst_opt)) {
      return xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{0})),
        st
      );
    } else {
      return al_cons(dst_opt, xa_air_h2l_emit_dst(
        dst_opt,
        "b1",
        "l.eq",
        al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{0})),
        nullptr,
        st
      ));
    }
  } else {
    const auto wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(x_op), st);
    const auto wv = al_head(wr);
    const auto st1 = al_tail(wr);
    if (al_eq(al_head(spec), al_sym("word"))) {
      if (al_is_null(dst_opt)) {
        return xa_air_h2l_emit_fresh(
          "b1",
          "l.eq",
          al_list(al_list(al_sym("var"), wv), al_list(al_sym("imm-i"), al_tail(spec))),
          st1
        );
      } else {
        return al_cons(dst_opt, xa_air_h2l_emit_dst(
          dst_opt,
          "b1",
          "l.eq",
          al_list(al_list(al_sym("var"), wv), al_list(al_sym("imm-i"), al_tail(spec))),
          nullptr,
          st1
        ));
      }
    } else if (al_eq(al_head(spec), al_sym("tag"))) {
      const auto tr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        al_list(al_list(al_sym("var"), wv), al_list(al_sym("imm-i"), int64_t{7})),
        st1
      );
      const auto tv = al_head(tr);
      const auto st2 = al_tail(tr);
      if (al_is_null(dst_opt)) {
        return xa_air_h2l_emit_fresh(
          "b1",
          "l.eq",
          al_list(al_list(al_sym("var"), tv), al_list(al_sym("imm-i"), al_tail(spec))),
          st2
        );
      } else {
        return al_cons(dst_opt, xa_air_h2l_emit_dst(
          dst_opt,
          "b1",
          "l.eq",
          al_list(al_list(al_sym("var"), tv), al_list(al_sym("imm-i"), al_tail(spec))),
          nullptr,
          st2
        ));
      }
    } else if (al_eq(al_head(spec), al_sym("list"))) {
      const auto nr = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        al_list(al_list(al_sym("var"), wv), al_list(al_sym("imm-i"), int64_t{7})),
        st1
      );
      const auto is_nil = al_head(nr);
      const auto brp = xa_air_h2l_fresh_blk(al_tail(nr));
      const auto pblk = al_head(brp);
      const auto brj = xa_air_h2l_fresh_blk(al_tail(brp));
      const auto jblk = al_head(brj);
      const auto st2 = xa_air_h2l_close_blk(
        xa_air_h2l_br_term(is_nil, jblk, al_list(is_nil), pblk, nullptr, src),
        al_tail(brj)
      );
      const auto st3 = xa_air_h2l_open_blk(pblk, nullptr, nullptr, st2);
      const auto tr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        al_list(al_list(al_sym("var"), wv), al_list(al_sym("imm-i"), int64_t{7})),
        st3
      );
      const auto pr = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        al_list(al_list(al_sym("var"), al_head(tr)), al_list(al_sym("imm-i"), int64_t{1})),
        al_tail(tr)
      );
      const auto st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(pr)), src), al_tail(pr));
      const auto rr = xa_air_h2l_emit_is_join_res(dst_opt, st4);
      const auto rv = al_head(rr);
      return al_cons(rv, xa_air_h2l_open_blk(jblk, al_list(al_list(rv, "b1", nullptr)), nullptr, al_tail(rr)));
    } else if (al_eq(al_head(spec), al_sym("subtags"))) {
      const auto tr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        al_list(al_list(al_sym("var"), wv), al_list(al_sym("imm-i"), int64_t{7})),
        st1
      );
      const auto t5r = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        al_list(al_list(al_sym("var"), al_head(tr)), al_list(al_sym("imm-i"), int64_t{5})),
        al_tail(tr)
      );
      const auto is_t5 = al_head(t5r);
      const auto brh = xa_air_h2l_fresh_blk(al_tail(t5r));
      const auto hblk = al_head(brh);
      const auto brj = xa_air_h2l_fresh_blk(al_tail(brh));
      const auto jblk = al_head(brj);
      const auto st2 = xa_air_h2l_close_blk(
        xa_air_h2l_br_term(is_t5, hblk, nullptr, jblk, al_list(is_t5), src),
        al_tail(brj)
      );
      const auto st3 = xa_air_h2l_open_blk(hblk, nullptr, nullptr, st2);
      const auto rfr = xa_air_h2l_refine_tag5(x_op, st3);
      const auto hr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        al_list(
          al_list(al_sym("imm-type"), "i64"),
          al_head(rfr),
          al_list(al_sym("imm-i"), int64_t{-5})
        ),
        al_tail(rfr)
      );
      const auto sr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        al_list(al_list(al_sym("var"), al_head(hr)), al_list(al_sym("imm-i"), int64_t{248})),
        al_tail(hr)
      );
      const auto st4 = xa_air_h2l_emit_subtag_loop(al_head(sr), al_tail(spec), jblk, src, al_tail(sr));
      const auto rr = xa_air_h2l_emit_is_join_res(dst_opt, st4);
      const auto rv = al_head(rr);
      return al_cons(rv, xa_air_h2l_open_blk(jblk, al_list(al_list(rv, "b1", nullptr)), nullptr, al_tail(rr)));
    } else {
      const auto tr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        al_list(al_list(al_sym("var"), wv), al_list(al_sym("imm-i"), int64_t{7})),
        st1
      );
      const auto tg = al_head(tr);
      const auto fr = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        al_list(al_list(al_sym("var"), tg), al_list(al_sym("imm-i"), int64_t{0})),
        al_tail(tr)
      );
      const auto is_fix = al_head(fr);
      const auto brb = xa_air_h2l_fresh_blk(al_tail(fr));
      const auto bblk = al_head(brb);
      const auto br5 = xa_air_h2l_fresh_blk(al_tail(brb));
      const auto t5blk = al_head(br5);
      const auto brh = xa_air_h2l_fresh_blk(al_tail(br5));
      const auto hblk = al_head(brh);
      const auto brj = xa_air_h2l_fresh_blk(al_tail(brh));
      const auto jblk = al_head(brj);
      const auto st2 = xa_air_h2l_close_blk(
        xa_air_h2l_br_term(is_fix, jblk, al_list(is_fix), bblk, nullptr, src),
        al_tail(brj)
      );
      const auto st3 = xa_air_h2l_open_blk(bblk, nullptr, nullptr, st2);
      const auto bir = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        al_list(al_list(al_sym("var"), tg), al_list(al_sym("imm-i"), int64_t{6})),
        st3
      );
      const auto st4 = xa_air_h2l_close_blk(
        xa_air_h2l_br_term(al_head(bir), jblk, al_list(al_head(bir)), t5blk, nullptr, src),
        al_tail(bir)
      );
      const auto st5 = xa_air_h2l_open_blk(t5blk, nullptr, nullptr, st4);
      const auto t5r = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        al_list(al_list(al_sym("var"), tg), al_list(al_sym("imm-i"), int64_t{5})),
        st5
      );
      const auto st6 = xa_air_h2l_close_blk(
        xa_air_h2l_br_term(al_head(t5r), hblk, nullptr, jblk, al_list(al_head(t5r)), src),
        al_tail(t5r)
      );
      const auto st7 = xa_air_h2l_open_blk(hblk, nullptr, nullptr, st6);
      const auto rfr = xa_air_h2l_refine_tag5(x_op, st7);
      const auto hr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        al_list(
          al_list(al_sym("imm-type"), "i64"),
          al_head(rfr),
          al_list(al_sym("imm-i"), int64_t{-5})
        ),
        al_tail(rfr)
      );
      const auto sr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        al_list(al_list(al_sym("var"), al_head(hr)), al_list(al_sym("imm-i"), int64_t{248})),
        al_tail(hr)
      );
      const auto f64r = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        al_list(al_list(al_sym("var"), al_head(sr)), al_list(al_sym("imm-i"), int64_t{216})),
        al_tail(sr)
      );
      const auto st8 = xa_air_h2l_close_blk(
        xa_air_h2l_jump_term(jblk, al_list(al_head(f64r)), src),
        al_tail(f64r)
      );
      const auto rr = xa_air_h2l_emit_is_join_res(dst_opt, st8);
      const auto rv = al_head(rr);
      return al_cons(rv, xa_air_h2l_open_blk(jblk, al_list(al_list(rv, "b1", nullptr)), nullptr, al_tail(rr)));
    }
  }
}

/// Constant fixnum, known-fixnum, and power-of-2 helpers
/// Resolve an SSA operand back to its compile-time 61-bit fixnum immediate `(t . n)` if defined by
/// `h.const`, else nil.
[[nodiscard]] AlVal xa_air_h2l_const_fixnum(auto opnd, auto valtbl, auto blocks) {
  if (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")))) {
    return nullptr;
  } else {
    const auto ve = xa_air_v_val_entry(xa_air_v_op_arg1(opnd), valtbl);
    if (al_is_null(ve)) {
      return nullptr;
    } else {
      const auto def_site = al_tail(al_tail(al_tail(ve)));
      const auto def_inst = al_tail(def_site);
      const auto op0 = al_head(al_tail(def_inst));
      if (!(al_equal(al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); }), "h.const"))) {
        return nullptr;
      } else {
        const auto b = al_head(def_site);
        const auto i = al_head(def_inst);
        if ((b >= int64_t{0}) && (b < al_len(blocks)) && (i >= int64_t{0})) {
          const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
          if (i < al_len(insts)) {
            const auto inst = al_vec_ref(insts, i);
            const auto iargs = al_if(al_is_vec(inst), [&]() { return al_at_c<3>(inst); }, [&]() { return xa_air_inst_args(inst); });
            if (al_is_pair(iargs) && al_eq(xa_air_v_op_tag(al_head(iargs)), al_sym("imm-i"))) {
              const auto n = xa_air_v_op_arg1(al_head(iargs));
              if (al_is_int(n) && (!al_is_f64(n)) && al_truthy(xa_air_l_fixnum_fits(n))) {
                return al_cons(true, n);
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
  }
}

/// Check whether an operand is statically known to hold a tagged fixnum via immediate, `fix` fact chain,
/// or `h.const`.
[[nodiscard]] AlVal xa_air_h2l_op_known_fix_p(auto opnd, auto valtbl, auto blocks) {
  const auto tg = xa_air_v_op_tag(opnd);
  if (al_eq(tg, al_sym("imm-i"))) {
    return xa_air_l_fixnum_fits(xa_air_v_op_arg1(opnd));
  } else if (al_eq(tg, al_sym("var"))) {
    const auto vn = xa_air_v_op_arg1(opnd);
    return al_or(
      xa_air_v_chain_has_fact_loop(vn, "fix", valtbl, blocks, AlMap{}, int64_t{0}),
      [&]() -> AlVal {
        return (!(al_is_null(xa_air_h2l_const_fixnum(opnd, valtbl, blocks))));
      }
    );
  } else {
    return nullptr;
  }
}

/// Check whether an SSA operand is directly produced by `h.vec.new` (guaranteeing standard boxed vector
/// layout, subtag 104).
[[nodiscard]] AlVal xa_air_h2l_known_vec_new_p(auto opnd, auto valtbl) {
  return al_and(
    al_eq(xa_air_v_op_tag(opnd), al_sym("var")),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto ve = xa_air_v_val_entry(xa_air_v_op_arg1(opnd), valtbl);
        return ((!al_is_null(ve)) && al_equal(al_str(al_nth(int64_t{5}, ve)), "h.vec.new"));
      }();
    }
  );
}

/// Repeatedly divide by 2 to find the exponent `k` (<= 59) of a power-of-two integer, or return -1.
[[nodiscard]] int64_t xa_air_h2l_pow2_exp_loop(auto n, int64_t k) {
  if (k > int64_t{59}) {
    return int64_t{-1};
  } else if (n == int64_t{1}) {
    return k;
  } else if (!(al_mod(n, int64_t{2}) == int64_t{0})) {
    return int64_t{-1};
  } else {
    return xa_air_h2l_pow2_exp_loop(al_div(n, int64_t{2}), al_fx_add(k, int64_t{1}));
  }
}

/// Return `k >= 1` when `n` is a positive integer power of two (`2^k`), or -1 otherwise.
[[nodiscard]] int64_t xa_air_h2l_pow2_exp(auto n) {
  if ((!al_is_int(n)) || al_is_f64(n) || (n <= int64_t{1})) {
    return int64_t{-1};
  } else {
    return xa_air_h2l_pow2_exp_loop(n, int64_t{0});
  }
}

/// Compute `2^k` iteratively for building power-of-two modulo bitmasks.
[[nodiscard]] AlVal xa_air_h2l_pow2_val_loop(int64_t k, auto acc) {
  if (k <= int64_t{0}) {
    return acc;
  } else {
    return xa_air_h2l_pow2_val_loop(al_fx_sub(k, int64_t{1}), (acc * int64_t{2}));
  }
}

/// Extract a tagged fixnum operand's 64-bit bit pattern (folded to `n * 8` when constant, or via `l.val.bits`).
[[nodiscard]] AlVal xa_air_h2l_fx_unbox(auto opnd, auto cnst, auto st) {
  if (!al_is_null(cnst)) {
    return al_cons(al_list(al_sym("imm-i"), (al_tail(cnst) * int64_t{8})), st);
  } else {
    const auto r = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(opnd), st);
    return al_cons(al_list(al_sym("var"), al_head(r)), al_tail(r));
  }
}

/// Emit the minimal low-3-bit tag-zero check covering only operands not statically proven to be fixnums.
[[nodiscard]] AlVal xa_air_h2l_fx_tag_cond(auto wa_op, auto wb_op, auto a_fix, auto b_fix, auto st) {
  if (al_truthy(a_fix) && al_truthy(b_fix)) {
    return al_cons(nullptr, st);
  } else if (al_truthy(a_fix)) {
    const auto andr = xa_air_h2l_emit_fresh(
      "i64",
      "l.and",
      al_list(wb_op, al_list(al_sym("imm-i"), int64_t{7})),
      st
    );
    const auto okr = xa_air_h2l_emit_fresh(
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(andr)), al_list(al_sym("imm-i"), int64_t{0})),
      al_tail(andr)
    );
    return al_cons(al_head(okr), al_tail(okr));
  } else if (al_truthy(b_fix)) {
    const auto andr = xa_air_h2l_emit_fresh(
      "i64",
      "l.and",
      al_list(wa_op, al_list(al_sym("imm-i"), int64_t{7})),
      st
    );
    const auto okr = xa_air_h2l_emit_fresh(
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(andr)), al_list(al_sym("imm-i"), int64_t{0})),
      al_tail(andr)
    );
    return al_cons(al_head(okr), al_tail(okr));
  } else {
    const auto orr = xa_air_h2l_emit_fresh("i64", "l.or", al_list(wa_op, wb_op), st);
    const auto andr = xa_air_h2l_emit_fresh(
      "i64",
      "l.and",
      al_list(al_list(al_sym("var"), al_head(orr)), al_list(al_sym("imm-i"), int64_t{7})),
      al_tail(orr)
    );
    const auto okr = xa_air_h2l_emit_fresh(
      "b1",
      "l.eq",
      al_list(al_list(al_sym("var"), al_head(andr)), al_list(al_sym("imm-i"), int64_t{0})),
      al_tail(andr)
    );
    return al_cons(al_head(okr), al_tail(okr));
  }
}

/// Fixnum guard + op lowering for h.fx.*
/// Unbox two `h.fx.*` operands and emit a branch to an `int` type-trap block if either operand lacks a
/// static fixnum proof.
[[nodiscard]] AlVal xa_air_h2l_guard_fx2(auto a_op, auto b_op, auto a_fix, auto b_fix, auto a_const, auto b_const, auto st) {
  const auto src = xa_air_h2l_st_src(st);
  const auto ar = xa_air_h2l_fx_unbox(a_op, a_const, st);
  const auto wa_op = al_head(ar);
  const auto br = xa_air_h2l_fx_unbox(b_op, b_const, al_tail(ar));
  const auto wb_op = al_head(br);
  const auto cr = xa_air_h2l_fx_tag_cond(wa_op, wb_op, a_fix, b_fix, al_tail(br));
  const auto ok_v = al_head(cr);
  const auto st1 = al_tail(cr);
  if (al_is_null(ok_v)) {
    return al_list(wa_op, wb_op, st1);
  } else {
    const auto bro = xa_air_h2l_fresh_blk(st1);
    const auto oblk = al_head(bro);
    const auto brt = xa_air_h2l_ensure_type_trap_blk("int", src, al_tail(bro));
    const auto tblk = al_head(brt);
    [[maybe_unused]] const auto _x_th_1 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(ok_v, oblk, nullptr, tblk, nullptr, src),
      al_tail(brt)
    );
    [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_finish_local_trap_blk("int", tblk, src, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_h2l_open_blk(oblk, nullptr, nullptr, _x_th_2);
    return al_list(wa_op, wb_op, _x_th_3);
  }
}

/// Map fixnum arithmetic/bitwise AIR-H opcodes whose tagged-word representations operate directly (`add`,
/// `sub`, `and`, `or`, `xor`) to AIR-L ops.
[[nodiscard]] AlVal xa_air_h2l_fx_bin_l_op(auto op) {
  if (al_equal(op, "h.fx.add")) {
    return "l.add";
  } else if (al_equal(op, "h.fx.sub")) {
    return "l.sub";
  } else if (al_equal(op, "h.fx.and")) {
    return "l.and";
  } else if (al_equal(op, "h.fx.or")) {
    return "l.or";
  } else if (al_equal(op, "h.fx.xor")) {
    return "l.xor";
  } else {
    return nullptr;
  }
}

/// Map fixnum comparison AIR-H opcodes (`h.fx.eq`/`lt`/`le`/`gt`/`ge`) to signed AIR-L integer comparisons.
[[nodiscard]] AlVal xa_air_h2l_fx_cmp_l_op(auto op) {
  if (al_equal(op, "h.fx.eq")) {
    return "l.eq";
  } else if (al_equal(op, "h.fx.lt")) {
    return "l.lt";
  } else if (al_equal(op, "h.fx.le")) {
    return "l.le";
  } else if (al_equal(op, "h.fx.gt")) {
    return "l.gt";
  } else if (al_equal(op, "h.fx.ge")) {
    return "l.ge";
  } else {
    return nullptr;
  }
}

/// Emit strength-reduced floored division (`sar k` + mask `-8`) or modulo (`and (2^k - 1)*8`) on tagged
/// fixnum words for power-of-two divisors.
[[nodiscard]] AlVal xa_air_h2l_emit_pow2_divmod_body(auto is_div, auto wa_op, auto k, auto dst_opt, auto attrs, auto st) {
  const auto rr = [&]() -> AlVal {
    if (al_truthy(is_div)) {
      const auto sr = xa_air_h2l_emit_fresh("i64", "l.sar", al_list(wa_op, al_list(al_sym("imm-i"), k)), st);
      return xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        al_list(al_list(al_sym("var"), al_head(sr)), al_list(al_sym("imm-i"), int64_t{-8})),
        al_tail(sr)
      );
    } else {
      const auto mask = ((xa_air_h2l_pow2_val_loop(al_narrow<int64_t>(k), int64_t{1}) - int64_t{1}) * int64_t{8});
      return xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        al_list(wa_op, al_list(al_sym("imm-i"), mask)),
        st
      );
    }
  }();
  const auto fattrs = al_if(al_truthy(xa_air_v_has_attr_p(attrs, "tag0")), [&]() { return attrs; }, [&]() { return al_cons(al_list("tag0", true), attrs); });
  if (al_is_null(dst_opt)) {
    return xa_air_h2l_emit_fresh_attrs(
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(rr))),
      fattrs,
      al_tail(rr)
    );
  } else {
    return xa_air_h2l_emit_dst(
      dst_opt,
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(rr))),
      fattrs,
      al_tail(rr)
    );
  }
}

/// Produce -1 when the truncated remainder must be adjusted for a variable divisor, else 0.
/// A fixnum remainder cannot be INT64_MIN: xor/sub can select rem or -rem before testing its sign.
[[nodiscard]] AlVal xa_air_h2l_floor_adjust_mask(auto rem, auto bu_op, auto st) {
  const auto sign = xa_air_h2l_emit_fresh(
    "i64",
    "l.sar",
    al_list(bu_op, al_list(al_sym("imm-i"), int64_t{63})),
    st
  );
  const auto sop = al_list(al_sym("var"), al_head(sign));
  const auto flip = xa_air_h2l_emit_fresh(
    "i64",
    "l.xor",
    al_list(al_list(al_sym("var"), rem), sop),
    al_tail(sign)
  );
  const auto dir = xa_air_h2l_emit_fresh(
    "i64",
    "l.sub",
    al_list(al_list(al_sym("var"), al_head(flip)), sop),
    al_tail(flip)
  );
  return xa_air_h2l_emit_fresh(
    "i64",
    "l.sar",
    al_list(al_list(al_sym("var"), al_head(dir)), al_list(al_sym("imm-i"), int64_t{63})),
    al_tail(dir)
  );
}

/// Branch-free floor fix for a constant divisor d != 0: m = (d > 0 ? rem : -rem) >> 63 is -1 iff rem's sign opposes d
/// (|rem| < |d|, no overflow); the floored result is q + m or rem + (m & d). Returns (i64-var . st).
[[nodiscard]] AlVal xa_air_h2l_floor_adjust_const(auto is_div, auto q, auto rem, auto d, auto st) {
  const auto tr = [&]() -> AlVal {
    if (d > int64_t{0}) {
      return al_cons(rem, st);
    } else {
      return xa_air_h2l_emit_fresh(
        "i64",
        "l.sub",
        al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("var"), rem)),
        st
      );
    }
  }();
  const auto mr = xa_air_h2l_emit_fresh(
    "i64",
    "l.sar",
    al_list(al_list(al_sym("var"), al_head(tr)), al_list(al_sym("imm-i"), int64_t{63})),
    al_tail(tr)
  );
  if (al_truthy(is_div)) {
    return xa_air_h2l_emit_fresh(
      "i64",
      "l.add",
      al_list(al_list(al_sym("var"), q), al_list(al_sym("var"), al_head(mr))),
      al_tail(mr)
    );
  } else {
    const auto ar = xa_air_h2l_emit_fresh(
      "i64",
      "l.and",
      al_list(al_list(al_sym("var"), al_head(mr)), al_list(al_sym("imm-i"), d)),
      al_tail(mr)
    );
    return xa_air_h2l_emit_fresh(
      "i64",
      "l.add",
      al_list(al_list(al_sym("var"), rem), al_list(al_sym("var"), al_head(ar))),
      al_tail(ar)
    );
  }
}

/// Lower general fixnum floored division or modulo using signed `l.sdiv`/`l.srem` with branchless
/// sign-mismatch floor adjustment.
[[nodiscard]] AlVal xa_air_h2l_emit_floored_divmod_body(auto is_div, auto wa_op, auto wb_op, auto a_const, auto b_const, auto dst_opt, auto attrs, auto st) {
  const auto aur = [&]() -> AlVal {
    if (!al_is_null(a_const)) {
      return al_cons(al_list(al_sym("imm-i"), al_tail(a_const)), st);
    } else {
      const auto r = xa_air_h2l_emit_fresh(
        "i64",
        "l.sar",
        al_list(wa_op, al_list(al_sym("imm-i"), int64_t{3})),
        st
      );
      return al_cons(al_list(al_sym("var"), al_head(r)), al_tail(r));
    }
  }();
  const auto au_op = al_head(aur);
  const auto bur = [&]() -> AlVal {
    if (!al_is_null(b_const)) {
      return al_cons(al_list(al_sym("imm-i"), al_tail(b_const)), al_tail(aur));
    } else {
      const auto r = xa_air_h2l_emit_fresh(
        "i64",
        "l.sar",
        al_list(wb_op, al_list(al_sym("imm-i"), int64_t{3})),
        al_tail(aur)
      );
      return al_cons(al_list(al_sym("var"), al_head(r)), al_tail(r));
    }
  }();
  const auto bu_op = al_head(bur);
  const auto qrr = [&]() -> AlVal {
    if (al_truthy(is_div)) {
      const auto qr = xa_air_h2l_emit_fresh("i64", "l.sdiv", al_list(au_op, bu_op), al_tail(bur));
      const auto qv = al_head(qr);
      const auto pr = xa_air_h2l_emit_fresh(
        "i64",
        "l.mul",
        al_list(al_list(al_sym("var"), qv), bu_op),
        al_tail(qr)
      );
      const auto rr = xa_air_h2l_emit_fresh(
        "i64",
        "l.sub",
        al_list(au_op, al_list(al_sym("var"), al_head(pr))),
        al_tail(pr)
      );
      return al_list(qv, al_head(rr), al_tail(rr));
    } else {
      const auto rr = xa_air_h2l_emit_fresh("i64", "l.srem", al_list(au_op, bu_op), al_tail(bur));
      return al_list(nullptr, al_head(rr), al_tail(rr));
    }
  }();
  const auto q = al_nth(int64_t{0}, qrr);
  const auto rem = al_nth(int64_t{1}, qrr);
  const auto selr = [&]() -> AlVal {
    if ((!al_is_null(b_const)) && (!(al_tail(b_const) == int64_t{0}))) {
      return xa_air_h2l_floor_adjust_const(is_div, q, rem, al_tail(b_const), al_nth(int64_t{2}, qrr));
    } else {
      const auto mr = xa_air_h2l_floor_adjust_mask(rem, bu_op, al_nth(int64_t{2}, qrr));
      const auto mask = al_list(al_sym("var"), al_head(mr));
      if (al_truthy(is_div)) {
        return xa_air_h2l_emit_fresh(
          "i64",
          "l.add",
          al_list(al_list(al_sym("var"), q), mask),
          al_tail(mr)
        );
      } else {
        const auto ar = xa_air_h2l_emit_fresh("i64", "l.and", al_list(mask, bu_op), al_tail(mr));
        return xa_air_h2l_emit_fresh(
          "i64",
          "l.add",
          al_list(al_list(al_sym("var"), rem), al_list(al_sym("var"), al_head(ar))),
          al_tail(ar)
        );
      }
    }
  }();
  const auto shr = xa_air_h2l_emit_fresh(
    "i64",
    "l.shl",
    al_list(al_list(al_sym("var"), al_head(selr)), al_list(al_sym("imm-i"), int64_t{3})),
    al_tail(selr)
  );
  const auto fattrs = al_if(al_truthy(xa_air_v_has_attr_p(attrs, "tag0")), [&]() { return attrs; }, [&]() { return al_cons(al_list("tag0", true), attrs); });
  if (al_is_null(dst_opt)) {
    return xa_air_h2l_emit_fresh_attrs(
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(shr))),
      fattrs,
      al_tail(shr)
    );
  } else {
    return xa_air_h2l_emit_dst(
      dst_opt,
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(shr))),
      fattrs,
      al_tail(shr)
    );
  }
}

/// Lower `h.fx.div`/`h.fx.mod` with a zero-divisor `div0` trap check (skipped for non-zero constants) and
/// power-of-two fast path.
[[nodiscard]] AlVal xa_air_h2l_emit_fx_divmod(auto is_div, auto wa_op, auto wb_op, auto a_const, auto b_const, auto dst, auto attrs, auto st) {
  const auto src = xa_air_h2l_st_src(st);
  const auto nb = al_if(al_is_null(b_const), [&]() { return nullptr; }, [&]() { return al_tail(b_const); });
  const auto p2k = al_if(al_is_null(nb), [&]() { return int64_t{-1}; }, [&]() { return xa_air_h2l_pow2_exp(nb); });
  const auto is_pow2_fast = al_and(
    (p2k >= int64_t{1}),
    [&]() -> AlVal {
      return al_or(is_div, [&]() -> AlVal { return (p2k <= int64_t{28}); });
    }
  );
  const auto st_body = [&]() -> AlVal {
    if ((!al_is_null(nb)) && (!(nb == int64_t{0}))) {
      return st;
    } else {
      const auto nzr = xa_air_h2l_emit_fresh(
        "b1",
        "l.ne",
        al_list(wb_op, al_list(al_sym("imm-i"), int64_t{0})),
        st
      );
      const auto brd = xa_air_h2l_fresh_blk(al_tail(nzr));
      const auto dblk = al_head(brd);
      const auto br0 = xa_air_h2l_fresh_blk(al_tail(brd));
      const auto zblk = al_head(br0);
      [[maybe_unused]] const auto _x_th_1 = xa_air_h2l_close_blk(
        xa_air_h2l_br_term(al_head(nzr), dblk, nullptr, zblk, nullptr, src),
        al_tail(br0)
      );
      [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_emit_trap_blk(zblk, "div0", src, _x_th_1);
      return xa_air_h2l_open_blk(dblk, nullptr, nullptr, _x_th_2);
    }
  }();
  if (al_truthy(is_pow2_fast)) {
    return xa_air_h2l_emit_pow2_divmod_body(is_div, wa_op, p2k, dst, attrs, st_body);
  } else {
    return xa_air_h2l_emit_floored_divmod_body(
      is_div,
      wa_op,
      wb_op,
      a_const,
      b_const,
      dst,
      attrs,
      st_body
    );
  }
}

/// Split a positive integer into `(s . q)` with `n = 2^s * q` and `q` odd.
[[nodiscard]] AlVal xa_air_h2l_odd_split(auto n, int64_t s) {
  if (al_mod(n, int64_t{2}) == int64_t{0}) {
    return xa_air_h2l_odd_split(al_div(n, int64_t{2}), al_fx_add(s, int64_t{1}));
  } else {
    return al_cons(s, n);
  }
}

/// One Newton step `x * (2 - q*x) mod 2^64` per call (operands kept non-negative), doubling the correct low
/// bits of the inverse of odd `q`; the seed `q` is right to 3 bits, so 5 steps reach 64.
[[nodiscard]] AlVal xa_air_h2l_u64_inv_loop(auto q, auto x, int64_t k) {
  if (k <= int64_t{0}) {
    return x;
  } else {
    const auto w = al_big_int("18446744073709551616");
    const auto qx = al_mod((q * x), w);
    const auto f = al_mod(((w + int64_t{2}) - qx), w);
    return xa_air_h2l_u64_inv_loop(q, al_mod((x * f), w), al_fx_sub(k, int64_t{1}));
  }
}

/// The inverse of odd `q` modulo 2^64, in signed i64 form for an `imm-i` operand.
[[nodiscard]] AlVal xa_air_h2l_u64_inv(auto q) {
  const auto x = xa_air_h2l_u64_inv_loop(q, q, int64_t{5});
  if (x >= al_big_int("9223372036854775808")) {
    return (x - al_big_int("18446744073709551616"));
  } else {
    return x;
  }
}

/// `(x . d)` when operand `m` (unsubstituted, so it still names the dividend's `h.fx.mod`) is the result of
/// `(h.fx.mod x C)` for a variable dividend `x` (after substitution) and a constant C whose |C| = d has an odd
/// factor of at least 3 (powers of two keep their cheaper mask lowering), else nil.
[[nodiscard]] AlVal xa_air_h2l_fxmod_def(auto m_orig, auto m_op, auto valtbl, auto blocks, auto subst) {
  if ((!(al_eq(xa_air_v_op_tag(m_orig), al_sym("var")))) || (!(al_equal(m_orig, m_op)))) {
    return nullptr;
  } else {
    const auto ve = xa_air_v_val_entry(xa_air_v_op_arg1(m_orig), valtbl);
    if (al_is_null(ve) ||
      (!(al_equal(al_str(al_nth(int64_t{5}, ve)), "h.fx.mod"))) ||
      (al_nth(int64_t{3}, ve) < int64_t{0}) ||
      (al_nth(int64_t{4}, ve) < int64_t{0})) {
      return nullptr;
    } else {
      const auto iargs = xa_air_inst_args(
        xa_air_v_inst_at(
          xa_air_blk_insts(xa_air_v_blk_at(blocks, al_nth(int64_t{3}, ve))),
          al_nth(int64_t{4}, ve)
        )
      );
      if (!(al_is_pair(iargs) && al_is_pair(al_tail(iargs)))) {
        return nullptr;
      } else {
        const auto c = xa_air_h2l_const_fixnum(al_head(al_tail(iargs)), valtbl, blocks);
        const auto cv = al_if(al_is_null(c), [&]() { return int64_t{0}; }, [&]() { return al_tail(c); });
        const auto d = al_if((cv < int64_t{0}), [&]() { return (int64_t{0} - cv); }, [&]() { return cv; });
        const auto x = al_head(xa_air_h2l_subst_ops(al_list(al_head(iargs)), subst));
        if ((d > int64_t{2}) &&
          al_eq(xa_air_v_op_tag(x), al_sym("var")) &&
          (al_tail(xa_air_h2l_odd_split(d, int64_t{0})) > int64_t{1})) {
          return al_cons(x, d);
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// `(x . d)` when an `h.fx.eq` compares a qualifying `(h.fx.mod x C)` result (xa-air-h2l-fxmod-def) with the
/// constant 0, on either side, else nil.
[[nodiscard]] AlVal xa_air_h2l_fx_eq0_mod(auto orig_args, auto args, auto a_const, auto b_const, auto valtbl, auto blocks, auto subst) {
  if (!(al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_pair(orig_args) &&
    al_is_pair(al_tail(orig_args)))) {
    return nullptr;
  } else if ((!al_is_null(b_const)) && (al_tail(b_const) == int64_t{0}) && al_is_null(a_const)) {
    return xa_air_h2l_fxmod_def(al_head(orig_args), al_head(args), valtbl, blocks, subst);
  } else if ((!al_is_null(a_const)) && (al_tail(a_const) == int64_t{0}) && al_is_null(b_const)) {
    return xa_air_h2l_fxmod_def(
      al_head(al_tail(orig_args)),
      al_head(al_tail(args)),
      valtbl,
      blocks,
      subst
    );
  } else {
    return nullptr;
  }
}

/// Lower `(fx= (fxmod x C) 0)` to a multiply divisibility test on the dividend (the `h.fx.mod`, which dominates the
/// compare, already checked x's fixnum tag; its value goes dead when the compare was its only use). With |C| = d =
/// 2^s * q, q odd: x' = x + K*d (K*d = ceil(2^60/d)*d) is a non-negative u64 below 2^62 and d | x iff d | x', and
/// d | x' iff rotr64(x' * q^-1 mod 2^64, s) <=u floor((2^64 - 1) / d).
[[nodiscard]] AlVal xa_air_h2l_emit_fx_divisible(auto x, auto d, auto dst, auto st) {
  const auto sq = xa_air_h2l_odd_split(d, int64_t{0});
  const auto s = al_head(sq);
  const auto kd = (al_div((int64_t{1152921504606846975LL} + d), d) * d);
  const auto xb = xa_air_h2l_emit_fresh("i64", "l.val.bits", al_list(x), st);
  const auto xu = xa_air_h2l_emit_fresh(
    "i64",
    "l.sar",
    al_list(al_list(al_sym("var"), al_head(xb)), al_list(al_sym("imm-i"), int64_t{3})),
    al_tail(xb)
  );
  const auto xp = xa_air_h2l_emit_fresh(
    "i64",
    "l.add",
    al_list(al_list(al_sym("var"), al_head(xu)), al_list(al_sym("imm-i"), kd)),
    al_tail(xu)
  );
  const auto pr = xa_air_h2l_emit_fresh(
    "i64",
    "l.mul",
    al_list(
      al_list(al_sym("var"), al_head(xp)),
      al_list(al_sym("imm-i"), xa_air_h2l_u64_inv(al_tail(sq)))
    ),
    al_tail(xp)
  );
  const auto rr = [&]() -> AlVal {
    if (s == int64_t{0}) {
      return pr;
    } else {
      const auto lo = xa_air_h2l_emit_fresh(
        "i64",
        "l.shr",
        al_list(al_list(al_sym("var"), al_head(pr)), al_list(al_sym("imm-i"), s)),
        al_tail(pr)
      );
      const auto hi = xa_air_h2l_emit_fresh(
        "i64",
        "l.shl",
        al_list(
          al_list(al_sym("var"), al_head(pr)),
          al_list(al_sym("imm-i"), al_fx_sub(int64_t{64}, s))
        ),
        al_tail(lo)
      );
      return xa_air_h2l_emit_fresh(
        "i64",
        "l.or",
        al_list(al_list(al_sym("var"), al_head(lo)), al_list(al_sym("var"), al_head(hi))),
        al_tail(hi)
      );
    }
  }();
  return xa_air_h2l_emit_dst(
    dst,
    "b1",
    "l.ule",
    al_list(
      al_list(al_sym("var"), al_head(rr)),
      al_list(al_sym("imm-i"), al_div(al_big_int("18446744073709551615"), d))
    ),
    nullptr,
    al_tail(rr)
  );
}

/// Lower any `h.fx.*` arithmetic, bitwise, shift, comparison, or divmod instruction into guarded AIR-L
/// integer operations. A product of two variables untags the operand without a visible tag witness
/// (xa-air-h2l-mul-untag-b-p), so its tagged factor is the checked or by-construction one.
[[nodiscard]] AlVal xa_air_h2l_emit_fx(auto op, auto a_op, auto b_op, auto dst, auto attrs, auto a_fix, auto b_fix, auto a_const, auto b_const, auto st) {
  const auto gr = xa_air_h2l_guard_fx2(a_op, b_op, a_fix, b_fix, a_const, b_const, st);
  const auto wa_op = al_nth(int64_t{0}, gr);
  const auto wb_op = al_nth(int64_t{1}, gr);
  const auto st1 = al_nth(int64_t{2}, gr);
  const auto binop = xa_air_h2l_fx_bin_l_op(op);
  const auto cmpop = xa_air_h2l_fx_cmp_l_op(op);
  const auto t0_attrs = al_if(al_truthy(xa_air_v_has_attr_p(attrs, "tag0")), [&]() { return attrs; }, [&]() { return al_cons(al_list("tag0", true), attrs); });
  if (!al_is_null(binop)) {
    const auto rr = xa_air_h2l_emit_fresh("i64", binop, al_list(wa_op, wb_op), st1);
    return xa_air_h2l_emit_dst(
      dst,
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(rr))),
      t0_attrs,
      al_tail(rr)
    );
  } else if (!al_is_null(cmpop)) {
    return xa_air_h2l_emit_dst(dst, "b1", cmpop, al_list(wa_op, wb_op), attrs, st1);
  } else if (al_equal(op, "h.fx.mul")) {
    const auto rr = [&]() -> AlVal {
      if ((!al_is_null(a_const)) &&
        al_truthy(xa_air_h2l_mul_untag_p(wb_op, al_tail(a_const), b_fix))) {
        const auto sr = xa_air_h2l_emit_fresh(
          "i64",
          "l.sar",
          al_list(wb_op, al_list(al_sym("imm-i"), int64_t{3})),
          st1
        );
        return xa_air_h2l_emit_fresh(
          "i64",
          "l.mul",
          al_list(
            al_list(al_sym("imm-i"), (al_tail(a_const) * int64_t{8})),
            al_list(al_sym("var"), al_head(sr))
          ),
          al_tail(sr)
        );
      } else if (!al_is_null(a_const)) {
        return xa_air_h2l_emit_fresh(
          "i64",
          "l.mul",
          al_list(al_list(al_sym("imm-i"), al_tail(a_const)), wb_op),
          st1
        );
      } else if ((!al_is_null(b_const)) &&
        al_truthy(xa_air_h2l_mul_untag_p(wa_op, al_tail(b_const), a_fix))) {
        const auto sr = xa_air_h2l_emit_fresh(
          "i64",
          "l.sar",
          al_list(wa_op, al_list(al_sym("imm-i"), int64_t{3})),
          st1
        );
        return xa_air_h2l_emit_fresh(
          "i64",
          "l.mul",
          al_list(
            al_list(al_sym("var"), al_head(sr)),
            al_list(al_sym("imm-i"), (al_tail(b_const) * int64_t{8}))
          ),
          al_tail(sr)
        );
      } else if (!al_is_null(b_const)) {
        return xa_air_h2l_emit_fresh(
          "i64",
          "l.mul",
          al_list(wa_op, al_list(al_sym("imm-i"), al_tail(b_const))),
          st1
        );
      } else {
        const auto sw = xa_air_h2l_mul_untag_b_p(a_op, b_op, a_fix, b_fix, st1);
        const auto ur = xa_air_h2l_emit_fresh(
          "i64",
          "l.sar",
          al_list(
            al_if(al_truthy(sw), [&]() { return wb_op; }, [&]() { return wa_op; }),
            al_list(al_sym("imm-i"), int64_t{3})
          ),
          st1
        );
        return xa_air_h2l_emit_fresh(
          "i64",
          "l.mul",
          al_list(
            al_list(al_sym("var"), al_head(ur)),
            al_if(al_truthy(sw), [&]() { return wa_op; }, [&]() { return wb_op; })
          ),
          al_tail(ur)
        );
      }
    }();
    return xa_air_h2l_emit_dst(
      dst,
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(rr))),
      t0_attrs,
      al_tail(rr)
    );
  } else if (al_equal(op, "h.fx.shl")) {
    const auto sr = [&]() -> AlVal {
      if (!al_is_null(b_const)) {
        return al_cons(al_list(al_sym("imm-i"), al_tail(b_const)), st1);
      } else {
        const auto r = xa_air_h2l_emit_fresh(
          "i64",
          "l.sar",
          al_list(wb_op, al_list(al_sym("imm-i"), int64_t{3})),
          st1
        );
        return al_cons(al_list(al_sym("var"), al_head(r)), al_tail(r));
      }
    }();
    const auto rr = xa_air_h2l_emit_fresh("i64", "l.shl", al_list(wa_op, al_head(sr)), al_tail(sr));
    return xa_air_h2l_emit_dst(
      dst,
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(rr))),
      t0_attrs,
      al_tail(rr)
    );
  } else if (al_equal(op, "h.fx.shr")) {
    const auto aur = [&]() -> AlVal {
      if (!al_is_null(a_const)) {
        return al_cons(al_list(al_sym("imm-i"), al_tail(a_const)), st1);
      } else {
        const auto r = xa_air_h2l_emit_fresh(
          "i64",
          "l.sar",
          al_list(wa_op, al_list(al_sym("imm-i"), int64_t{3})),
          st1
        );
        return al_cons(al_list(al_sym("var"), al_head(r)), al_tail(r));
      }
    }();
    const auto sr = [&]() -> AlVal {
      if (!al_is_null(b_const)) {
        return al_cons(al_list(al_sym("imm-i"), al_tail(b_const)), al_tail(aur));
      } else {
        const auto r = xa_air_h2l_emit_fresh(
          "i64",
          "l.sar",
          al_list(wb_op, al_list(al_sym("imm-i"), int64_t{3})),
          al_tail(aur)
        );
        return al_cons(al_list(al_sym("var"), al_head(r)), al_tail(r));
      }
    }();
    const auto rur = xa_air_h2l_emit_fresh("i64", "l.sar", al_list(al_head(aur), al_head(sr)), al_tail(sr));
    const auto rr = xa_air_h2l_emit_fresh(
      "i64",
      "l.shl",
      al_list(al_list(al_sym("var"), al_head(rur)), al_list(al_sym("imm-i"), int64_t{3})),
      al_tail(rur)
    );
    return xa_air_h2l_emit_dst(
      dst,
      "val",
      "l.fix.word",
      al_list(al_list(al_sym("var"), al_head(rr))),
      t0_attrs,
      al_tail(rr)
    );
  } else {
    return xa_air_h2l_emit_fx_divmod(
      al_equal(op, "h.fx.div"),
      wa_op,
      wb_op,
      a_const,
      b_const,
      dst,
      attrs,
      st1
    );
  }
}

/// Generic arithmetic (h.add / h.sub / h.mul) and comparisons (h.lt / h.le / h.gt / h.ge / h.num.eq)
/// Map generic `h.add`/`h.sub`/`h.mul` to `(overflow-l-op runtime-fallback is-mul)` descriptors.
[[nodiscard]] AlVal xa_air_h2l_gen_arith_info(auto op) {
  if (al_equal(op, "h.add")) {
    return al_list("l.add.ovf", "rt_add2", nullptr);
  } else if (al_equal(op, "h.sub")) {
    return al_list("l.sub.ovf", "rt_sub2", nullptr);
  } else if (al_equal(op, "h.mul")) {
    return al_list("l.mul.ovf", "rt_mul2", true);
  } else {
    return nullptr;
  }
}

/// Like xa-air-h2l-gen-arith-info, but a later step of a direct n-ary fold (`(attr vfold t)`) falls back to the
/// rt_*2_fold routine, which raises the f64-fold diagnostic when the accumulator is f64 and the operand is not.
[[nodiscard]] AlVal xa_air_h2l_gen_arith_info_attrs(auto op, auto attrs) {
  if (!(al_truthy(xa_air_v_has_attr_p(attrs, "vfold")))) {
    return xa_air_h2l_gen_arith_info(op);
  } else if (al_equal(op, "h.add")) {
    return al_list("l.add.ovf", "rt_add2_fold", nullptr);
  } else if (al_equal(op, "h.sub")) {
    return al_list("l.sub.ovf", "rt_sub2_fold", nullptr);
  } else if (al_equal(op, "h.mul")) {
    return al_list("l.mul.ovf", "rt_mul2_fold", true);
  } else {
    return nullptr;
  }
}

/// Map generic numeric comparisons (`h.lt`/`le`/`gt`/`ge`/`h.num.eq`) to `(l-cmp-op runtime-fallback)` descriptors.
[[nodiscard]] AlVal xa_air_h2l_gen_cmp_info(auto op) {
  if (al_equal(op, "h.lt")) {
    return al_list("l.lt", "rt_b_lt");
  } else if (al_equal(op, "h.le")) {
    return al_list("l.le", "rt_b_le");
  } else if (al_equal(op, "h.gt")) {
    return al_list("l.gt", "rt_b_gt");
  } else if (al_equal(op, "h.ge")) {
    return al_list("l.ge", "rt_b_ge");
  } else if (al_equal(op, "h.num.eq")) {
    return al_list("l.eq", "rt_b_num_eq");
  } else {
    return nullptr;
  }
}

/// True when a generic `h.mul` fast path by fixnum constant `c` must untag its variable operand `w-op` first. The
/// tagged word times the untagged `c` is tag-correct only for a proven fixnum, and a fact-trusted operand (`trusted`:
/// no tag check was emitted, as for a typed call result or a closed-world `def-` parameter) carries no proof that
/// alien-ir-verify can see, so its product would be raw (R1) whenever it stays live across a GC call.
[[nodiscard]] AlVal xa_air_h2l_mul_untag_p(auto w_op, auto c, auto trusted) {
  return al_and(
    trusted,
    [&]() -> AlVal {
      return (al_eq(al_head(w_op), al_sym("var")) && (!(al_mod(c, int64_t{8}) == int64_t{0})));
    }
  );
}

/// Emit the fixnum fast-path overflow-checked arithmetic op (`l.add/sub/mul.ovf`) branching to the slow
/// path on signed overflow. A constant multiplier against a fact-trusted operand (xa-air-h2l-mul-untag-p) multiplies
/// `(w >> 3)` by the tagged constant `8c` like the variable-multiplier path: the same product and overflow flag for
/// every fixnum `w`, with the low 3 bits zero whatever `w` holds, so the result is a fixnum word by construction.
[[nodiscard]] AlVal xa_air_h2l_emit_gen_arith_body(auto ovf_op, auto is_mul, auto wa_op, auto wb_op, auto a_const, auto b_const, auto trusted, auto oblk, auto sblk, auto src, auto st) {
  const auto lr = [&]() -> AlVal {
    if (!al_truthy(is_mul)) {
      return al_list(wa_op, wb_op, st);
    } else if ((!al_is_null(a_const)) &&
      al_truthy(xa_air_h2l_mul_untag_p(wb_op, al_tail(a_const), trusted))) {
      const auto sr = xa_air_h2l_emit_fresh(
        "i64",
        "l.sar",
        al_list(wb_op, al_list(al_sym("imm-i"), int64_t{3})),
        st
      );
      return al_list(
        al_list(al_sym("imm-i"), (al_tail(a_const) * int64_t{8})),
        al_list(al_sym("var"), al_head(sr)),
        al_tail(sr)
      );
    } else if (!al_is_null(a_const)) {
      return al_list(al_list(al_sym("imm-i"), al_tail(a_const)), wb_op, st);
    } else if ((!al_is_null(b_const)) &&
      al_truthy(xa_air_h2l_mul_untag_p(wa_op, al_tail(b_const), trusted))) {
      const auto sr = xa_air_h2l_emit_fresh(
        "i64",
        "l.sar",
        al_list(wa_op, al_list(al_sym("imm-i"), int64_t{3})),
        st
      );
      return al_list(
        al_list(al_sym("var"), al_head(sr)),
        al_list(al_sym("imm-i"), (al_tail(b_const) * int64_t{8})),
        al_tail(sr)
      );
    } else if (!al_is_null(b_const)) {
      return al_list(wa_op, al_list(al_sym("imm-i"), al_tail(b_const)), st);
    } else {
      const auto sr = xa_air_h2l_emit_fresh(
        "i64",
        "l.sar",
        al_list(wa_op, al_list(al_sym("imm-i"), int64_t{3})),
        st
      );
      return al_list(al_list(al_sym("var"), al_head(sr)), wb_op, al_tail(sr));
    }
  }();
  const auto lhs = al_nth(int64_t{0}, lr);
  const auto rhs = al_nth(int64_t{1}, lr);
  const auto st1 = al_nth(int64_t{2}, lr);
  const auto rwr = xa_air_h2l_fresh_val(st1);
  const auto rw = al_head(rwr);
  const auto ovfr = xa_air_h2l_fresh_val(al_tail(rwr));
  const auto ovf = al_head(ovfr);
  [[maybe_unused]] const auto _x_th_1 = xa_air_h2l_emit(
    al_list(al_list(rw, "i64"), al_list(ovf, "b1")),
    ovf_op,
    al_list(lhs, rhs),
    nullptr,
    al_tail(ovfr)
  );
  [[maybe_unused]] const auto _x_th_2 = xa_air_h2l_close_blk(
    xa_air_h2l_br_term(ovf, sblk, nullptr, oblk, nullptr, src),
    _x_th_1
  );
  return al_cons(rw, _x_th_2);
}

/// Lower generic `h.add`/`h.sub`/`h.mul` into an inline fixnum fast path with overflow check and cold
/// runtime fallback (`rt_add2`/`sub2`/`mul2`). A product of two variables passes its operands swapped when only the
/// first has a visible tag witness (xa-air-h2l-mul-untag-b-p), so the body untags the other one.
[[nodiscard]] AlVal xa_air_h2l_emit_gen_arith(auto info, auto a_op, auto b_op, auto dst, auto a_fix, auto b_fix, auto a_const, auto b_const, auto st) {
  const auto ovf_op = al_nth(int64_t{0}, info);
  const auto rt_lbl = al_nth(int64_t{1}, info);
  const auto is_mul = al_nth(int64_t{2}, info);
  const auto src = xa_air_h2l_st_src(st);
  const auto ar = xa_air_h2l_fx_unbox(a_op, a_const, st);
  const auto wa_op = al_head(ar);
  const auto br = xa_air_h2l_fx_unbox(b_op, b_const, al_tail(ar));
  const auto wb_op = al_head(br);
  const auto cr = xa_air_h2l_fx_tag_cond(wa_op, wb_op, a_fix, b_fix, al_tail(br));
  const auto ok_v = al_head(cr);
  const auto st1 = al_tail(cr);
  const auto bro = xa_air_h2l_fresh_blk(st1);
  const auto oblk = al_head(bro);
  const auto brs = xa_air_h2l_fresh_blk(al_tail(bro));
  const auto sblk = al_head(brs);
  const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
  const auto jblk = al_head(brj);
  const auto st2 = [&]() -> AlVal {
    if (al_is_null(ok_v)) {
      return al_tail(brj);
    } else {
      const auto brf = xa_air_h2l_fresh_blk(al_tail(brj));
      const auto fblk = al_head(brf);
      const auto s0 = xa_air_h2l_close_blk(
        xa_air_h2l_br_term(ok_v, fblk, nullptr, sblk, nullptr, src),
        al_tail(brf)
      );
      return xa_air_h2l_open_blk(fblk, nullptr, nullptr, s0);
    }
  }();
  const auto sw = al_and(
    is_mul,
    [&]() -> AlVal {
      return al_and(
        al_is_null(a_const),
        [&]() -> AlVal {
          return al_and(
            al_is_null(b_const),
            [&]() -> AlVal {
              return xa_air_h2l_mul_untag_b_p(a_op, b_op, a_fix, b_fix, st2);
            }
          );
        }
      );
    }
  );
  const auto bdr = xa_air_h2l_emit_gen_arith_body(
    ovf_op,
    is_mul,
    al_if(al_truthy(sw), [&]() { return wb_op; }, [&]() { return wa_op; }),
    al_if(al_truthy(sw), [&]() { return wa_op; }, [&]() { return wb_op; }),
    a_const,
    b_const,
    al_is_null(ok_v),
    oblk,
    sblk,
    src,
    st2
  );
  const auto rw = al_head(bdr);
  const auto st5 = al_tail(bdr);
  const auto st6 = xa_air_h2l_open_blk(oblk, nullptr, nullptr, st5);
  const auto fvr = xa_air_h2l_emit_fresh_attrs(
    "val",
    "l.fix.word",
    al_list(al_list(al_sym("var"), rw)),
    al_list(al_list("tag0", true)),
    st6
  );
  const auto st7 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(jblk, al_list(al_head(fvr)), src),
    al_tail(fvr)
  );
  const auto st8 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st7);
  const auto svr = xa_air_h2l_emit_fresh(
    "val",
    "call.rt",
    al_list(al_list(al_sym("imm-sym"), rt_lbl), a_op, b_op),
    st8
  );
  const auto st9 = xa_air_h2l_close_blk(
    xa_air_h2l_jump_term(jblk, al_list(al_head(svr)), src),
    al_tail(svr)
  );
  return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, st9);
}

/// Lower generic numeric comparisons into an inline fixnum comparison fast path with cold runtime
/// fallback for bignums/f64.
[[nodiscard]] AlVal xa_air_h2l_emit_gen_cmp(auto info, auto a_op, auto b_op, auto dst, auto a_fix, auto b_fix, auto a_const, auto b_const, auto st) {
  const auto lcmp = al_nth(int64_t{0}, info);
  const auto rt_lbl = al_nth(int64_t{1}, info);
  const auto src = xa_air_h2l_st_src(st);
  const auto ar = xa_air_h2l_fx_unbox(a_op, a_const, st);
  const auto wa_op = al_head(ar);
  const auto br = xa_air_h2l_fx_unbox(b_op, b_const, al_tail(ar));
  const auto wb_op = al_head(br);
  const auto cr = xa_air_h2l_fx_tag_cond(wa_op, wb_op, a_fix, b_fix, al_tail(br));
  const auto ok_v = al_head(cr);
  const auto st1 = al_tail(cr);
  if (al_is_null(ok_v)) {
    return xa_air_h2l_emit_dst(dst, "b1", lcmp, al_list(wa_op, wb_op), nullptr, st1);
  } else {
    const auto brf = xa_air_h2l_fresh_blk(st1);
    const auto fblk = al_head(brf);
    const auto brs = xa_air_h2l_fresh_blk(al_tail(brf));
    const auto sblk = al_head(brs);
    const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
    const auto jblk = al_head(brj);
    const auto st2 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(ok_v, fblk, nullptr, sblk, nullptr, src),
      al_tail(brj)
    );
    const auto st3 = xa_air_h2l_open_blk(fblk, nullptr, nullptr, st2);
    const auto fcr = xa_air_h2l_emit_fresh("b1", lcmp, al_list(wa_op, wb_op), st3);
    const auto st4 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(fcr)), src),
      al_tail(fcr)
    );
    const auto st5 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st4);
    const auto srr = xa_air_h2l_emit_fresh(
      "val",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), rt_lbl), a_op, b_op),
      st5
    );
    const auto swr = xa_air_h2l_emit_fresh(
      "i64",
      "l.val.bits",
      al_list(al_list(al_sym("var"), al_head(srr))),
      al_tail(srr)
    );
    const auto scr = xa_air_h2l_emit_fresh(
      "b1",
      "l.ne",
      al_list(al_list(al_sym("var"), al_head(swr)), al_list(al_sym("imm-i"), int64_t{7})),
      al_tail(swr)
    );
    const auto st6 = xa_air_h2l_close_blk(
      xa_air_h2l_jump_term(jblk, al_list(al_head(scr)), src),
      al_tail(scr)
    );
    return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "b1", nullptr)), nullptr, st6);
  }
}

/// Emit the chained fast-path guards (fixnum tags, non-zero divisor, and `INT_MIN / -1` overflow) routing
/// edge cases to the runtime fallback.
[[nodiscard]] AlVal xa_air_h2l_emit_gen_divmod_guards(auto wa_op, auto wb_op, auto a_fix, auto b_fix, [[maybe_unused]] auto a_const, auto nb, auto need_tag, auto need_nz, auto need_ovf, auto fblk, auto sblk, auto src, auto st) {
  const auto st1 = [&]() -> AlVal {
    if (!al_truthy(need_tag)) {
      return st;
    } else {
      const auto cr = xa_air_h2l_fx_tag_cond(wa_op, wb_op, a_fix, b_fix, st);
      const auto ok_v = al_head(cr);
      if (al_truthy(need_nz) || al_truthy(need_ovf)) {
        const auto br = xa_air_h2l_fresh_blk(al_tail(cr));
        const auto nxblk = al_head(br);
        const auto s0 = xa_air_h2l_close_blk(
          xa_air_h2l_br_term(ok_v, nxblk, nullptr, sblk, nullptr, src),
          al_tail(br)
        );
        return xa_air_h2l_open_blk(nxblk, nullptr, nullptr, s0);
      } else {
        return xa_air_h2l_close_blk(
          xa_air_h2l_br_term(ok_v, fblk, nullptr, sblk, nullptr, src),
          al_tail(cr)
        );
      }
    }
  }();
  const auto st2 = [&]() -> AlVal {
    if (!al_truthy(need_nz)) {
      return st1;
    } else {
      const auto nzr = xa_air_h2l_emit_fresh(
        "b1",
        "l.ne",
        al_list(wb_op, al_list(al_sym("imm-i"), int64_t{0})),
        st1
      );
      if (al_truthy(need_ovf)) {
        const auto br = xa_air_h2l_fresh_blk(al_tail(nzr));
        const auto ovblk = al_head(br);
        const auto s0 = xa_air_h2l_close_blk(
          xa_air_h2l_br_term(al_head(nzr), ovblk, nullptr, sblk, nullptr, src),
          al_tail(br)
        );
        return xa_air_h2l_open_blk(ovblk, nullptr, nullptr, s0);
      } else {
        return xa_air_h2l_close_blk(
          xa_air_h2l_br_term(al_head(nzr), fblk, nullptr, sblk, nullptr, src),
          al_tail(nzr)
        );
      }
    }
  }();
  if (!al_truthy(need_ovf)) {
    return st2;
  } else if ((!al_is_null(nb)) && (nb == int64_t{-1})) {
    const auto nminr = xa_air_h2l_emit_fresh(
      "b1",
      "l.ne",
      al_list(wa_op, al_list(al_sym("imm-i"), int64_t{-9223372036854775807LL-1})),
      st2
    );
    return xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(nminr), fblk, nullptr, sblk, nullptr, src),
      al_tail(nminr)
    );
  } else {
    const auto ism1r = xa_air_h2l_emit_fresh(
      "b1",
      "l.eq",
      al_list(wb_op, al_list(al_sym("imm-i"), int64_t{-8})),
      st2
    );
    const auto brm = xa_air_h2l_fresh_blk(al_tail(ism1r));
    const auto m1blk = al_head(brm);
    const auto s0 = xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(ism1r), m1blk, nullptr, fblk, nullptr, src),
      al_tail(brm)
    );
    const auto s1 = xa_air_h2l_open_blk(m1blk, nullptr, al_list("cold"), s0);
    const auto nminr = xa_air_h2l_emit_fresh(
      "b1",
      "l.ne",
      al_list(wa_op, al_list(al_sym("imm-i"), int64_t{-9223372036854775807LL-1})),
      s1
    );
    return xa_air_h2l_close_blk(
      xa_air_h2l_br_term(al_head(nminr), fblk, nullptr, sblk, nullptr, src),
      al_tail(nminr)
    );
  }
}

/// Lower generic `h.div`/`h.mod` using power-of-two or floored fixnum fast paths with cold
/// `rt_div2`/`rt_mod2` fallback for bignums, zero, or overflow.
[[nodiscard]] AlVal xa_air_h2l_emit_gen_divmod(auto is_div, auto a_op, auto b_op, auto dst, auto a_fix, auto b_fix, auto a_const, auto b_const, auto st) {
  const auto src = xa_air_h2l_st_src(st);
  const auto rt_lbl = (al_truthy(is_div) ? "rt_div2" : "rt_mod2");
  const auto nb = al_if(al_is_null(b_const), [&]() { return nullptr; }, [&]() { return al_tail(b_const); });
  const auto p2k = al_if(al_is_null(nb), [&]() { return int64_t{-1}; }, [&]() { return xa_air_h2l_pow2_exp(nb); });
  const auto is_pow2_fast = al_and(
    (p2k >= int64_t{1}),
    [&]() -> AlVal {
      return al_or(is_div, [&]() -> AlVal { return (p2k <= int64_t{28}); });
    }
  );
  if ((!al_is_null(nb)) && (nb == int64_t{0})) {
    return xa_air_h2l_emit_dst(
      dst,
      "val",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), rt_lbl), a_op, b_op),
      nullptr,
      st
    );
  } else if (al_truthy(is_pow2_fast)) {
    const auto ar = xa_air_h2l_fx_unbox(a_op, a_const, st);
    const auto wa_op = al_head(ar);
    const auto st1 = al_tail(ar);
    if (al_truthy(a_fix)) {
      return xa_air_h2l_emit_pow2_divmod_body(is_div, wa_op, p2k, dst, nullptr, st1);
    } else {
      const auto andr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        al_list(wa_op, al_list(al_sym("imm-i"), int64_t{7})),
        st1
      );
      const auto fxr = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        al_list(al_list(al_sym("var"), al_head(andr)), al_list(al_sym("imm-i"), int64_t{0})),
        al_tail(andr)
      );
      const auto brf = xa_air_h2l_fresh_blk(al_tail(fxr));
      const auto fblk = al_head(brf);
      const auto brs = xa_air_h2l_fresh_blk(al_tail(brf));
      const auto sblk = al_head(brs);
      const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
      const auto jblk = al_head(brj);
      const auto st2 = xa_air_h2l_close_blk(
        xa_air_h2l_br_term(al_head(fxr), fblk, nullptr, sblk, nullptr, src),
        al_tail(brj)
      );
      const auto st3 = xa_air_h2l_open_blk(fblk, nullptr, nullptr, st2);
      const auto rr = xa_air_h2l_emit_pow2_divmod_body(is_div, wa_op, p2k, nullptr, nullptr, st3);
      const auto st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(rr)), src), al_tail(rr));
      const auto st5 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st4);
      const auto svr = xa_air_h2l_emit_fresh(
        "val",
        "call.rt",
        al_list(al_list(al_sym("imm-sym"), rt_lbl), a_op, b_op),
        st5
      );
      const auto st6 = xa_air_h2l_close_blk(
        xa_air_h2l_jump_term(jblk, al_list(al_head(svr)), src),
        al_tail(svr)
      );
      return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, st6);
    }
  } else {
    const auto ar = xa_air_h2l_fx_unbox(a_op, a_const, st);
    const auto wa_op = al_head(ar);
    const auto br = xa_air_h2l_fx_unbox(b_op, b_const, al_tail(ar));
    const auto wb_op = al_head(br);
    const auto st1 = al_tail(br);
    const auto need_tag = (!(al_truthy(a_fix) && al_truthy(b_fix)));
    const auto need_nz = al_is_null(nb);
    const auto need_ovf = ((al_is_null(nb) || (nb == int64_t{-1})) &&
      (al_is_null(a_const) || (al_tail(a_const) == int64_t{-1152921504606846976LL})));
    if ((!al_truthy(need_tag)) && (!al_truthy(need_nz)) && (!al_truthy(need_ovf))) {
      return xa_air_h2l_emit_floored_divmod_body(
        is_div,
        wa_op,
        wb_op,
        a_const,
        b_const,
        dst,
        nullptr,
        st1
      );
    } else {
      const auto brf = xa_air_h2l_fresh_blk(st1);
      const auto fblk = al_head(brf);
      const auto brs = xa_air_h2l_fresh_blk(al_tail(brf));
      const auto sblk = al_head(brs);
      const auto brj = xa_air_h2l_fresh_blk(al_tail(brs));
      const auto jblk = al_head(brj);
      const auto st2 = xa_air_h2l_emit_gen_divmod_guards(
        wa_op,
        wb_op,
        a_fix,
        b_fix,
        a_const,
        nb,
        need_tag,
        need_nz,
        need_ovf,
        fblk,
        sblk,
        src,
        al_tail(brj)
      );
      const auto st3 = xa_air_h2l_open_blk(fblk, nullptr, nullptr, st2);
      const auto rr = xa_air_h2l_emit_floored_divmod_body(
        is_div,
        wa_op,
        wb_op,
        a_const,
        b_const,
        nullptr,
        nullptr,
        st3
      );
      const auto st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, al_list(al_head(rr)), src), al_tail(rr));
      const auto st5 = xa_air_h2l_open_blk(sblk, nullptr, al_list("cold"), st4);
      const auto svr = xa_air_h2l_emit_fresh(
        "val",
        "call.rt",
        al_list(al_list(al_sym("imm-sym"), rt_lbl), a_op, b_op),
        st5
      );
      const auto st6 = xa_air_h2l_close_blk(
        xa_air_h2l_jump_term(jblk, al_list(al_head(svr)), src),
        al_tail(svr)
      );
      return xa_air_h2l_open_blk(jblk, al_list(al_list(dst, "val", nullptr)), nullptr, st6);
    }
  }
}

/// True when terminator `tm` is a B3 cold-sink terminator (`trap`, `unreachable`, or audited `tailcall.rt`).
[[nodiscard]] AlVal xa_air_h2l_b3_sink_term_p(auto tm) {
  const auto top = al_str(xa_air_term_op(tm));
  const auto targs = xa_air_term_args(tm);
  if (al_equal(top, "trap") || al_equal(top, "unreachable")) {
    return true;
  } else if (al_equal(top, "tailcall.rt") &&
    al_is_pair(targs) &&
    al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("imm-sym"))) {
    return xa_air_dual_b3_sink_p(al_str(xa_air_v_op_arg1(al_head(targs))));
  } else {
    return nullptr;
  }
}

/// Emit AIR-L `call.rt rt_f64_box` immediately before each audited B3 sink operand whose var is mapped in `f64map`.
[[nodiscard]] AlVal xa_air_h2l_b3_box_args_l(auto args, auto f64map, auto st, auto pre, auto acc) {
  if (al_is_null(args)) {
    return al_list(pre, al_reverse(acc), st);
  } else {
    const auto op = al_head(args);
    if (al_eq(xa_air_v_op_tag(op), al_sym("var")) && al_has(f64map, xa_air_v_op_arg1(op))) {
      const auto rawv = al_get(f64map, xa_air_v_op_arg1(op));
      const auto fr = xa_air_h2l_fresh_val(st);
      const auto bnm = al_head(fr);
      const auto bins = xa_air_mk_inst(
        al_list(al_list(bnm, "val")),
        "call.rt",
        al_list(al_list(al_sym("imm-sym"), "rt_f64_box"), al_list(al_sym("var"), rawv)),
        nullptr,
        nullptr,
        nullptr
      );
      return xa_air_h2l_b3_box_args_l(
        al_tail(args),
        f64map,
        al_tail(fr),
        al_cons(bins, pre),
        al_cons(al_list(al_sym("var"), bnm), acc)
      );
    } else {
      return xa_air_h2l_b3_box_args_l(al_tail(args), f64map, st, pre, al_cons(op, acc));
    }
  }
}

/// Rewrite an AIR-L instruction list `insts` in a cold B3 sink block, placing `rt_f64_box` directly before audited sinks.
[[nodiscard]] AlVal xa_air_h2l_b3_rw_insts_l(auto insts, auto f64map, auto st, auto acc) {
  if (al_is_null(insts)) {
    return al_cons(al_reverse(acc), st);
  } else {
    const auto ins = al_head(insts);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto is_sink = al_and(
      al_equal(op, "call.rt"),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(args),
          [&]() -> AlVal {
            return al_and(
              al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")),
              [&]() -> AlVal {
                return xa_air_dual_b3_sink_p(al_str(xa_air_v_op_arg1(al_head(args))));
              }
            );
          }
        );
      }
    );
    if (!al_truthy(is_sink)) {
      return xa_air_h2l_b3_rw_insts_l(al_tail(insts), f64map, st, al_cons(ins, acc));
    } else {
      const auto br = xa_air_h2l_b3_box_args_l(al_tail(args), f64map, st, nullptr, nullptr);
      const auto nins = xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        xa_air_inst_op(ins),
        al_cons(al_head(args), al_nth(int64_t{1}, br)),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      const auto acc1 = al_if(al_is_null(al_nth(int64_t{0}, br)), [&]() { return acc; }, [&]() { return xa_append_fast(al_nth(int64_t{0}, br), acc); });
      return xa_air_h2l_b3_rw_insts_l(
        al_tail(insts),
        f64map,
        al_nth(int64_t{2}, br),
        al_cons(nins, acc1)
      );
    }
  }
}

/// Materialize AIR-L `rt_f64_box` directly before audited B3 sink instructions/terminators in a cold block.
[[nodiscard]] AlVal xa_air_h2l_b3_box_at_sink_l(auto insts, auto tm, auto f64map, auto st) {
  const auto ir = xa_air_h2l_b3_rw_insts_l(insts, f64map, st, nullptr);
  const auto top = al_str(xa_air_term_op(tm));
  const auto targs = xa_air_term_args(tm);
  const auto is_tsink = al_or(
    al_and(
      al_equal(top, "tailcall.rt"),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(targs),
          [&]() -> AlVal {
            return al_and(
              al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("imm-sym")),
              [&]() -> AlVal {
                return xa_air_dual_b3_sink_p(al_str(xa_air_v_op_arg1(al_head(targs))));
              }
            );
          }
        );
      }
    ),
    [&]() -> AlVal {
      return (al_equal(top, "trap") && al_is_pair(targs) && al_is_pair(al_tail(targs)));
    }
  );
  if (!al_truthy(is_tsink)) {
    return al_list(al_head(ir), tm, al_tail(ir));
  } else {
    const auto br = xa_air_h2l_b3_box_args_l(al_tail(targs), f64map, al_tail(ir), nullptr, nullptr);
    const auto ntm = xa_air_mk_term(
      xa_air_term_op(tm),
      al_cons(al_head(targs), al_nth(int64_t{1}, br)),
      xa_air_term_src(tm),
      xa_air_term_attrs(tm)
    );
    const auto ninsts = al_if(al_is_null(al_nth(int64_t{0}, br)), [&]() { return al_head(ir); }, [&]() { return xa_append_fast(al_head(ir), al_reverse(al_nth(int64_t{0}, br))); });
    return al_list(ninsts, ntm, al_nth(int64_t{2}, br));
  }
}

/// True when block `blk` is a cold block ending in `trap`, `unreachable`, or a `tailcall.rt` to an audited B3 sink.
[[nodiscard]] AlVal xa_air_h2l_b3_sink_blk_p(auto blk) {
  return al_and(
    xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"),
    [&]() -> AlVal {
      return xa_air_h2l_b3_sink_term_p(xa_air_blk_term(blk));
    }
  );
}

/// Emit `h.f64.box` immediately before each audited B3 sink operand in `args` whose var is in `f64-set`.
[[nodiscard]] AlVal xa_air_h2l_b3_box_args(auto args, auto f64_set, auto uid, auto pre, auto acc) {
  if (al_is_null(args)) {
    return al_list(pre, al_reverse(acc), uid);
  } else {
    const auto op = al_head(args);
    if (al_eq(xa_air_v_op_tag(op), al_sym("var")) && al_has(f64_set, xa_air_v_op_arg1(op))) {
      const auto bnm = al_cat("__b3_box_", al_str(uid));
      const auto bins = xa_air_mk_inst(
        al_list(al_list(bnm, "val")),
        "h.f64.box",
        al_list(op),
        nullptr,
        nullptr,
        nullptr
      );
      return xa_air_h2l_b3_box_args(
        al_tail(args),
        f64_set,
        al_fx_add(uid, int64_t{1}),
        al_cons(bins, pre),
        al_cons(al_list(al_sym("var"), bnm), acc)
      );
    } else {
      return xa_air_h2l_b3_box_args(al_tail(args), f64_set, uid, pre, al_cons(op, acc));
    }
  }
}

/// Rewrite instructions of cold sink block `insts` to materialize `h.f64.box` directly before audited `call.rt` sinks.
[[nodiscard]] AlVal xa_air_h2l_b3_rw_insts(auto insts, auto i, auto n, auto f64_set, auto uid, auto acc) {
  if (i >= n) {
    return al_cons(xa_air_list_to_vec(al_reverse(acc)), uid);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto is_sink = al_and(
      al_equal(op, "call.rt"),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(args),
          [&]() -> AlVal {
            return al_and(
              al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")),
              [&]() -> AlVal {
                return xa_air_dual_b3_sink_p(al_str(xa_air_v_op_arg1(al_head(args))));
              }
            );
          }
        );
      }
    );
    if (!al_truthy(is_sink)) {
      return xa_air_h2l_b3_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        f64_set,
        uid,
        al_cons(ins, acc)
      );
    } else {
      const auto br = xa_air_h2l_b3_box_args(al_tail(args), f64_set, uid, nullptr, nullptr);
      const auto nins = xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        xa_air_inst_op(ins),
        al_cons(al_head(args), al_nth(int64_t{1}, br)),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      const auto acc1 = al_if(al_is_null(al_nth(int64_t{0}, br)), [&]() { return acc; }, [&]() { return xa_append_fast(al_nth(int64_t{0}, br), acc); });
      return xa_air_h2l_b3_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        f64_set,
        al_nth(int64_t{2}, br),
        al_cons(nins, acc1)
      );
    }
  }
}

/// Materialize `h.f64.box` immediately before each audited B3 sink use in cold block `blk` (never lifted to block entry).
[[nodiscard]] AlVal xa_air_h2l_b3_box_at_sink(auto blk, auto f64_set) {
  if (!al_truthy(xa_air_h2l_b3_sink_blk_p(blk))) {
    return blk;
  } else {
    const auto insts = xa_air_blk_insts(blk);
    const auto ir = xa_air_h2l_b3_rw_insts(insts, int64_t{0}, al_len(insts), f64_set, int64_t{0}, nullptr);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_str(xa_air_term_op(tm));
    const auto targs = xa_air_term_args(tm);
    const auto is_tsink = al_and(
      al_equal(top, "tailcall.rt"),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(targs),
          [&]() -> AlVal {
            return al_and(
              al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("imm-sym")),
              [&]() -> AlVal {
                return xa_air_dual_b3_sink_p(al_str(xa_air_v_op_arg1(al_head(targs))));
              }
            );
          }
        );
      }
    );
    if (!al_truthy(is_tsink)) {
      return xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        al_head(ir),
        tm,
        xa_air_blk_attrs(blk)
      );
    } else {
      const auto br = xa_air_h2l_b3_box_args(al_tail(targs), f64_set, al_tail(ir), nullptr, nullptr);
      const auto ntm = xa_air_mk_term(
        xa_air_term_op(tm),
        al_cons(al_head(targs), al_nth(int64_t{1}, br)),
        xa_air_term_src(tm),
        xa_air_term_attrs(tm)
      );
      const auto ninsts = [&]() -> AlVal {
        if (al_is_null(al_nth(int64_t{0}, br))) {
          return al_head(ir);
        } else {
          return xa_air_list_to_vec(
            xa_append_fast(
              xa_air_w13b_vec_to_list(al_head(ir), int64_t{0}, al_len(al_head(ir)), nullptr),
              al_reverse(al_nth(int64_t{0}, br))
            )
          );
        }
      }();
      return xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        ninsts,
        ntm,
        xa_air_blk_attrs(blk)
      );
    }
  }
}

/// True when `l.load` instruction `d` reads root `r` at an immediate offset.
[[nodiscard]] AlVal xa_air_wproof_load_of_p(auto fi, auto d, auto r) {
  const auto as = xa_air_inst_args(d);
  return (al_equal(al_str(xa_air_inst_op(d)), "l.load") &&
    (xa_list_len(as) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
    al_equal(xa_air_h2l_vs_root(al_nth(int64_t{1}, as), al_at_c<3>(fi)), r));
}

/// Atoms on root `r` that dominating guard success edges establish at the site before instruction `i` of block `b`:
/// walking `b`'s dominator chain, every block entered only through the true edge of a guard whose witness origins
/// reach the site kill-free.
[[nodiscard]] AlVal xa_air_wproof_guard_atoms(auto fi, auto lvl, auto r, auto c, auto b, auto i, auto steps, auto acc) {
  if ((!al_is_int(c)) || (c < int64_t{0}) || (steps <= int64_t{0})) {
    return acc;
  } else {
    const auto ps = al_get(al_at_c<5>(fi), c);
    const auto p = al_if((al_is_pair(ps) && al_is_null(al_tail(ps))), [&]() { return al_head(ps); }, [&]() { return int64_t{-1}; });
    const auto term = al_if((p < int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(al_vec_ref(al_at_c<1>(fi), p)); });
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    const auto tr = al_if(((!al_is_null(term)) && al_equal(al_str(xa_air_term_op(term)), "br")), [&]() { return xa_air_wproof_edge_truth(targs, xa_air_blk_name(al_vec_ref(al_at_c<1>(fi), c))); }, [&]() { return nullptr; });
    const auto as = al_if(al_eq(tr, true), [&]() { return xa_air_wproof_cond_atoms(fi, al_nth(int64_t{0}, targs), r, true); }, [&]() { return nullptr; });
    const auto ok = al_and(
      al_is_pair(as),
      [&]() -> AlVal {
        return xa_air_wproof_ops_kf_p(fi, lvl, al_list(al_nth(int64_t{0}, targs)), b, i);
      }
    );
    const auto d = al_get(al_at_c<7>(fi), c);
    return xa_air_wproof_guard_atoms(
      fi,
      lvl,
      r,
      al_if(((c == int64_t{0}) || al_is_null(d) || (d == c)), [&]() { return int64_t{-1}; }, [&]() { return d; }),
      b,
      i,
      al_fx_sub(steps, int64_t{1}),
      al_if(al_truthy(ok), [&]() { return xa_air_wproof_atoms_union(acc, as); }, [&]() { return acc; })
    );
  }
}

/// Facts `acc` plus, for each argument root of `roots` (position `j` on), its raw `shape` atom set: the W1 atoms of a
/// constructor that reaches the site kill-free and the W2 guard atoms, kept when they name a struct symbol.
[[nodiscard]] AlVal xa_air_wproof_shape_raw(auto fi, auto roots, auto lvl, auto b, auto i, auto j, auto acc) {
  if (al_is_null(roots)) {
    return acc;
  } else {
    const auto r = al_head(roots);
    const auto oa = al_if(al_is_str(r), [&]() { return xa_air_wproof_obj_atoms(fi, r); }, [&]() { return nullptr; });
    const auto w1 = [&]() -> AlVal {
      if (al_is_pair(oa) &&
        al_truthy(xa_air_wproof_ops_kf_p(fi, lvl, al_list(al_list(al_sym("var"), r)), b, i))) {
        return oa;
      } else {
        return nullptr;
      }
    }();
    const auto as = al_if(al_is_str(r), [&]() { return xa_air_wproof_guard_atoms(fi, lvl, r, b, b, i, int64_t{64}, w1); }, [&]() { return nullptr; });
    return xa_air_wproof_shape_raw(
      fi,
      al_tail(roots),
      lvl,
      b,
      i,
      al_fx_add(j, int64_t{1}),
      al_if(al_is_str(xa_air_wproof_atom_tail(as, "w:")), [&]() { return al_cons(al_cons(j, al_cons("shape", al_cons("*", as))), acc); }, [&]() { return acc; })
    );
  }
}

/// `shape` facts of `needs` (`(J . ("shape" S ATOM ...))`) whose atoms one `shape` fact of `have` at the same position
/// contains, consed onto `acc`.
[[nodiscard]] AlVal xa_air_wproof_shape_up(auto needs, auto have, auto acc) {
  if (al_is_null(needs)) {
    return acc;
  } else if (al_truthy(xa_air_wproof_shape_p(al_tail(al_head(needs)))) &&
    al_truthy(xa_air_wproof_has_atoms_p(al_head(needs), have))) {
    return xa_air_wproof_shape_up(al_tail(needs), have, al_cons(al_head(needs), acc));
  } else {
    return xa_air_wproof_shape_up(al_tail(needs), have, acc);
  }
}

/// True when a `shape` fact of `have` at the position of `nd` contains every atom of `nd`.
[[nodiscard]] AlVal xa_air_wproof_has_atoms_p(auto nd, auto have) {
  if (al_is_null(have)) {
    return nullptr;
  } else if (al_is_pair(al_head(have)) &&
    al_equal(al_head(al_head(have)), al_head(nd)) &&
    al_truthy(xa_air_wproof_shape_p(al_tail(al_head(have)))) &&
    al_truthy(xa_air_wproof_atoms_sub_p(
      al_tail(al_tail(al_tail(nd))),
      al_tail(al_tail(al_tail(al_head(have))))
    ))) {
    return true;
  } else {
    return xa_air_wproof_has_atoms_p(nd, al_tail(have));
  }
}

/// True when AIR-H function `fn` loads a struct symbol constant (`h.const (sym __struct_...)`), the only functions
/// whose guards can need a `shape` fact.
[[nodiscard]] AlVal xa_air_wproof_struct_fn_p(auto fn) {
  return xa_air_wproof_struct_blks_p(xa_air_fn_blocks(fn), int64_t{0});
}

/// Scan of blocks `b..` for xa-air-wproof-struct-fn-p.
[[nodiscard]] AlVal xa_air_wproof_struct_blks_p(auto blocks, auto b) {
  if (b >= al_len(blocks)) {
    return nullptr;
  } else if (al_truthy(xa_air_wproof_struct_insts_p(xa_air_blk_insts(al_vec_ref(blocks, b)), int64_t{0}))) {
    return true;
  } else {
    return xa_air_wproof_struct_blks_p(blocks, al_fx_add(b, int64_t{1}));
  }
}

/// Scan of instructions `i..` for a struct symbol constant.
[[nodiscard]] AlVal xa_air_wproof_struct_insts_p(auto insts, auto i) {
  if (i >= al_len(insts)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto x = al_vec_ref(insts, i);
    const auto a = al_head(xa_air_inst_args(x));
    return (al_equal(al_str(xa_air_inst_op(x)), "h.const") &&
      al_eq(xa_air_v_op_tag(a), al_sym("imm-sym")) &&
      al_string_eq_at(al_str(xa_air_v_op_arg1(a)), int64_t{0}, "__struct_"));
  }())) {
    return true;
  } else {
    return xa_air_wproof_struct_insts_p(insts, al_fx_add(i, int64_t{1}));
  }
}

/// Map from each function of `fns` whose struct guards test a parameter to its `shape` needs.
[[nodiscard]] AlVal xa_air_wproof_needs_map(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto ns = al_if(al_truthy(xa_air_wproof_struct_fn_p(al_head(fns))), [&]() { return xa_air_wproof_shape_needs(al_head(fns)); }, [&]() { return nullptr; });
    return xa_air_wproof_needs_map(
      al_tail(fns),
      al_if(al_is_null(ns), [&]() { return acc; }, [&]() { return al_put(acc, xa_air_fn_name(al_head(fns)), ns); })
    );
  }
}

/// `shape` facts `(J . ("shape" S ATOM ...))` the struct guards of AIR-H function `fn` test on its parameters: per
/// parameter, the atoms of every guard branch the entry reaches kill-free, when they include a struct symbol word.
[[nodiscard]] AlVal xa_air_wproof_shape_needs(auto fn) {
  return xa_air_wproof_needs_ps(
    xa_air_wproof_h_info(fn),
    xa_air_fn_params(fn),
    int64_t{0},
    nullptr
  );
}

/// Needs of the parameters `ps` (position `j` on).
[[nodiscard]] AlVal xa_air_wproof_needs_ps(auto fi, auto ps, auto j, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto as = xa_air_wproof_tested_atoms(
      fi,
      xa_air_v_param_name(al_head(ps)),
      int64_t{0},
      al_len(al_at_c<1>(fi)),
      nullptr
    );
    const auto sy = xa_air_wproof_atom_sym(as);
    return xa_air_wproof_needs_ps(
      fi,
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      al_if(al_is_null(sy), [&]() { return acc; }, [&]() { return al_cons(al_cons(j, al_cons("shape", al_cons(sy, as))), acc); })
    );
  }
}

/// Struct symbol of the first `w:O:s:S` atom of `as` that names a `__struct_` symbol, else nil.
[[nodiscard]] AlVal xa_air_wproof_atom_sym(auto as) {
  if (al_is_null(as)) {
    return nullptr;
  } else if (al_string_eq_at(al_head(as), int64_t{0}, "w:") &&
    (al_string_find(al_head(as), ":s:__struct_", int64_t{0}) >= int64_t{0})) {
    return al_sub(al_head(as), al_fx_add(al_string_find(al_head(as), ":s:", int64_t{0}), int64_t{3}), al_len(al_head(as)));
  } else {
    return xa_air_wproof_atom_sym(al_tail(as));
  }
}

/// Atoms on root `r` of the `br` guards of blocks `c..nb-1` that the entry reaches kill-free.
[[nodiscard]] AlVal xa_air_wproof_tested_atoms(auto fi, auto r, auto c, auto nb, auto acc) {
  if (c >= nb) {
    return acc;
  } else {
    const auto term = xa_air_blk_term(al_vec_ref(al_at_c<1>(fi), c));
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    const auto as = al_if(((!al_is_null(term)) && al_equal(al_str(xa_air_term_op(term)), "br")), [&]() { return xa_air_wproof_cond_atoms(fi, al_nth(int64_t{0}, targs), r, nullptr); }, [&]() { return nullptr; });
    return xa_air_wproof_tested_atoms(
      fi,
      r,
      al_fx_add(c, int64_t{1}),
      nb,
      [&]() -> AlVal {
        if (al_is_pair(as) &&
          al_truthy(xa_air_wproof_kf_p(fi, AlMap{}, int64_t{0}, int64_t{-1}, c, int64_t{-1}))) {
          return xa_air_wproof_atoms_union(acc, as);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Shared guard elision (C3), also called by hook B for `__air_lam_<name>_f64`: in an AIR-H `(wproof-body twin ...)`
/// twin, every struct guard whose atoms a kill-free certified `shape` entry fact of the tested parameter contains is
/// folded to its success edge; any other function and a scanned (certificate-free) definition come back unchanged.
[[nodiscard]] AlVal xa_air_l_worker_drop_guards(auto fn) {
  const auto efs = al_if((al_is_pair(fn) && al_eq(al_head(fn), al_sym("air-fn"))), [&]() { return xa_air_wproof_shape_efs(xa_air_wproof_twin_facts(fn), nullptr); }, [&]() { return nullptr; });
  if (al_is_null(efs)) {
    return fn;
  } else {
    const auto fi = xa_air_wproof_h_info(fn);
    const auto r = xa_air_wproof_fold_blks(fi, xa_air_fn_params(fn), efs, int64_t{0}, nullptr, nullptr);
    if (al_is_null(al_tail(r))) {
      return fn;
    } else {
      return xa_air_mk_fn(
        xa_air_fn_name(fn),
        xa_air_fn_params(fn),
        xa_air_fn_rets(fn),
        xa_air_fn_effects(fn),
        xa_air_fn_caps(fn),
        xa_air_list_to_vec(al_head(r)),
        xa_air_fn_valtbl(fn),
        xa_air_fn_valord(fn),
        xa_air_fn_blkidx(fn),
        xa_air_fn_attrs(fn)
      );
    }
  }
}

/// `shape` facts of the entry list `efs`.
[[nodiscard]] AlVal xa_air_wproof_shape_efs(auto efs, auto acc) {
  if (al_is_null(efs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(efs)) && al_truthy(xa_air_wproof_shape_p(al_tail(al_head(efs))))) {
    return xa_air_wproof_shape_efs(al_tail(efs), al_cons(al_head(efs), acc));
  } else {
    return xa_air_wproof_shape_efs(al_tail(efs), acc);
  }
}

/// `(blocks . changed)` of blocks `b..` with the certified guard branches folded.
[[nodiscard]] AlVal xa_air_wproof_fold_blks(auto fi, auto ps, auto efs, auto b, auto acc, auto ch) {
  if (b >= al_len(al_at_c<1>(fi))) {
    return al_cons(al_reverse(acc), ch);
  } else {
    const auto blk = al_vec_ref(al_at_c<1>(fi), b);
    const auto term = xa_air_blk_term(blk);
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    const auto fold = al_and(
      (!al_is_null(term)),
      [&]() -> AlVal {
        return al_and(
          al_equal(al_str(xa_air_term_op(term)), "br"),
          [&]() -> AlVal {
            return al_and(
              (xa_list_len(targs) == int64_t{3}),
              [&]() -> AlVal {
                return al_and(
                  xa_air_wproof_fold_p(fi, ps, efs, al_nth(int64_t{0}, targs)),
                  [&]() -> AlVal {
                    return xa_air_wproof_kf_p(fi, AlMap{}, int64_t{0}, int64_t{-1}, b, int64_t{-1});
                  }
                );
              }
            );
          }
        );
      }
    );
    return xa_air_wproof_fold_blks(
      fi,
      ps,
      efs,
      al_fx_add(b, int64_t{1}),
      al_cons([&]() -> AlVal {
        if (al_truthy(fold)) {
          return xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_wproof_drop_is(xa_air_blk_insts(blk), al_nth(int64_t{0}, targs), al_at_c<1>(fi)),
            xa_air_mk_term(
              "jump",
              al_list(al_nth(int64_t{1}, targs)),
              xa_air_term_src(term),
              xa_air_term_attrs(term)
            ),
            xa_air_blk_attrs(blk)
          );
        } else {
          return blk;
        }
      }(), acc),
      al_or(ch, [&]() -> AlVal { return fold; })
    );
  }
}

/// Instructions `insts` without the `h.is` that defines the folded condition `c-op` when nothing else of `blocks` uses
/// it (H2L lowers an `h.is` value to branches that the AIR-L cleanup would otherwise keep alive).
[[nodiscard]] AlVal xa_air_wproof_drop_is(auto insts, auto c_op, auto blocks) {
  const auto c = al_if(al_eq(xa_air_v_op_tag(c_op), al_sym("var")), [&]() { return xa_air_v_op_arg1(c_op); }, [&]() { return nullptr; });
  const auto k = al_if(al_is_null(c), [&]() { return int64_t{-1}; }, [&]() { return xa_air_wproof_dst_idx(insts, int64_t{0}, c); });
  if ((k < int64_t{0}) ||
    (!(al_equal(al_str(xa_air_inst_op(al_vec_ref(insts, k))), "h.is"))) ||
    (xa_air_wproof_var_uses(blocks, int64_t{0}, c, int64_t{0}) > int64_t{1})) {
    return insts;
  } else {
    return xa_air_list_to_vec(xa_air_wproof_vec_drop(insts, k, int64_t{0}, nullptr));
  }
}

/// Elements of `v` from `i` without index `k`, as a list.
[[nodiscard]] AlVal xa_air_wproof_vec_drop(auto v, auto k, auto i, auto acc) {
  if (i >= al_len(v)) {
    return al_reverse(acc);
  } else if (i == k) {
    return xa_air_wproof_vec_drop(v, k, al_fx_add(i, int64_t{1}), acc);
  } else {
    return xa_air_wproof_vec_drop(v, k, al_fx_add(i, int64_t{1}), al_cons(al_vec_ref(v, i), acc));
  }
}

/// Number of operand occurrences of variable `c` in the instructions and terminators of blocks `b..` (from `n`).
[[nodiscard]] AlVal xa_air_wproof_var_uses(auto blocks, auto b, auto c, auto n) {
  if (b >= al_len(blocks)) {
    return n;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    const auto ts = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    return xa_air_wproof_var_uses(
      blocks,
      al_fx_add(b, int64_t{1}),
      c,
      xa_air_wproof_tree_uses(
        al_list(ts, xa_air_wproof_triples_insts(xa_air_blk_insts(blk), int64_t{0}, nullptr)),
        c,
        int64_t{100000},
        n
      )
    );
  }
}

/// Occurrences of the operand `(var c)` in the tree worklist `stk` (at most `k` nodes), added to `n`.
[[nodiscard]] AlVal xa_air_wproof_tree_uses(auto stk, auto c, auto k, auto n) {
  if (al_is_null(stk) || (k <= int64_t{0})) {
    return n;
  } else if (al_is_pair(al_head(stk)) &&
    al_eq(al_head(al_head(stk)), al_sym("var")) &&
    al_is_pair(al_tail(al_head(stk))) &&
    al_equal(al_nth(int64_t{1}, al_head(stk)), c)) {
    return xa_air_wproof_tree_uses(
      al_tail(stk),
      c,
      al_fx_sub(k, int64_t{1}),
      al_fx_add(n, int64_t{1})
    );
  } else if (al_is_pair(al_head(stk))) {
    return xa_air_wproof_tree_uses(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      c,
      al_fx_sub(k, int64_t{1}),
      n
    );
  } else {
    return xa_air_wproof_tree_uses(al_tail(stk), c, al_fx_sub(k, int64_t{1}), n);
  }
}

/// True when condition `c-op` tests atoms of one entry parameter that its `shape` fact of `efs` contains.
[[nodiscard]] AlVal xa_air_wproof_fold_p(auto fi, auto ps, auto efs, auto c_op) {
  if (al_is_null(efs)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto j = al_head(al_head(efs));
    const auto as = al_if((j < xa_list_len(ps)), [&]() { return xa_air_wproof_cond_atoms(fi, c_op, xa_air_v_param_name(al_nth(j, ps)), nullptr); }, [&]() { return nullptr; });
    return al_and(
      al_is_pair(as),
      [&]() -> AlVal {
        return xa_air_wproof_atoms_sub_p(as, al_tail(al_tail(al_tail(al_head(efs)))));
      }
    );
  }())) {
    return true;
  } else {
    return xa_air_wproof_fold_p(fi, ps, al_tail(efs), c_op);
  }
}

/// True when the AST worklist `stk` holds both a length read (`len`, `vec-len`, `*-vec-len`) and a W1/W2 source
/// (`=`, `*-vec-make`), the shape of every site the certifier can accept.
[[nodiscard]] AlVal xa_air_wproof_ast_scan(auto stk, auto l, auto w, auto steps) {
  if (al_truthy(l) && al_truthy(w)) {
    return true;
  } else if (al_is_null(stk) || (steps <= int64_t{0})) {
    return nullptr;
  } else if (al_is_pair(al_head(stk))) {
    return xa_air_wproof_ast_scan(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      l,
      w,
      al_fx_sub(steps, int64_t{1})
    );
  } else if (al_is_sym(al_head(stk)) && (!al_is_null(al_head(stk)))) {
    const auto s = al_str(al_head(stk));
    return xa_air_wproof_ast_scan(
      al_tail(stk),
      al_or(
        l,
        [&]() -> AlVal {
          return al_or(
            al_equal(s, "len"),
            [&]() -> AlVal {
              return al_or(
                al_equal(s, "vec-len"),
                [&]() -> AlVal {
                  return xa_air_wproof_ends_p(s, "-vec-len");
                }
              );
            }
          );
        }
      ),
      al_or(
        w,
        [&]() -> AlVal {
          return al_or(al_equal(s, "="), [&]() -> AlVal { return xa_air_wproof_ends_p(s, "-vec-make"); });
        }
      ),
      al_fx_sub(steps, int64_t{1})
    );
  } else {
    return xa_air_wproof_ast_scan(al_tail(stk), l, w, al_fx_sub(steps, int64_t{1}));
  }
}

/// True when the AST worklist `stk` calls a struct constructor (a `make-*` symbol), the W1 source of a `shape` fact.
[[nodiscard]] AlVal xa_air_wproof_ast_mk_p(auto stk, auto steps) {
  if (al_is_null(stk) || (steps <= int64_t{0})) {
    return nullptr;
  } else if (al_is_pair(al_head(stk))) {
    return xa_air_wproof_ast_mk_p(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      al_fx_sub(steps, int64_t{1})
    );
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    al_string_eq_at(al_str(al_head(stk)), int64_t{0}, "make-")) {
    return true;
  } else {
    return xa_air_wproof_ast_mk_p(al_tail(stk), al_fx_sub(steps, int64_t{1}));
  }
}

/// True when string `s` ends with `sfx`.
[[nodiscard]] AlVal xa_air_wproof_ends_p(auto s, auto sfx) {
  return ((al_len(s) >= al_len(sfx)) && al_string_eq_at(s, al_fx_sub(al_len(s), al_len(sfx)), sfx));
}

/// True when some definition named in `names` has a body the scan accepts, or calls a struct constructor (`make-*`,
/// a `shape` W1 source).
[[nodiscard]] AlVal xa_air_wproof_ast_defs_p(auto names, auto funs) {
  if (al_is_null(names)) {
    return nullptr;
  } else {
    const auto h = xa_sb_get(al_head(names), funs);
    if (al_is_pair(h) &&
      al_is_pair(al_tail(h)) &&
      (al_truthy(xa_air_wproof_ast_scan(
          al_list(al_nth(int64_t{3}, al_tail(h))),
          nullptr,
          nullptr,
          int64_t{200000}
        )) ||
        al_truthy(xa_air_wproof_ast_mk_p(al_list(al_nth(int64_t{3}, al_tail(h))), int64_t{200000})))) {
      return true;
    } else {
      return xa_air_wproof_ast_defs_p(al_tail(names), funs);
    }
  }
}

/// Sound over-approximation of "may carry W13-C proposals" that keeps certificate-blind chunk-local workers off: an
/// `-O2` module (twins are `loop-opt` kernels only) with an inter-procedural `bcetbl`, or a definition that both reads
/// a length and compares or constructs one. A false answer can only lose the optimization, never fold a guard.
[[nodiscard]] AlVal xa_air_wproof_module_proposals_p(auto cmod) {
  return al_and(
    xa_cmod_o2_p(cmod),
    [&]() -> AlVal {
      return al_or(
        (!al_is_null(xa_lintbl_bce(xa_cmod_lintbl(cmod)))),
        [&]() -> AlVal {
          return xa_air_wproof_ast_defs_p(xa_cmod_xcmfunord(cmod), xa_cmod_xcmfuns(cmod));
        }
      );
    }
  );
}

/// In-place `!map` predecessor accumulator matching `xa-air-v-add-preds` semantics with zero HAMT node copies.
// !unique: preds_m: !map, -> !map
[[nodiscard]] AlMap xa_air_opt_add_preds_u(int64_t b, auto succs, AlMap preds_m) {
  if (al_is_null(succs)) {
    return preds_m;
  } else {
    const auto s = al_head(succs);
    return xa_air_opt_add_preds_u(
      b,
      al_tail(succs),
      al_put(preds_m, s, al_cons(b, al_get(preds_m, s)))
    );
  }
}

/// In-place `!map` incoming-edge accumulator matching `xa-air-v-add-in-edges` semantics with zero HAMT node copies.
// !unique: in_edges_m: !map, -> !map
[[nodiscard]] AlMap xa_air_opt_add_in_edges_u(int64_t b, auto edges, AlMap in_edges_m) {
  if (al_is_null(edges)) {
    return in_edges_m;
  } else {
    const auto e = al_head(edges);
    const auto s = al_head(e);
    return xa_air_opt_add_in_edges_u(
      b,
      al_tail(edges),
      al_put(in_edges_m, s, al_cons(al_cons(b, al_tail(e)), al_get(in_edges_m, s)))
    );
  }
}

/// True when any candidate in `cand-map` has >= 2 return values (the only case `xa-air-opt-h-inline-post-slot-facts`
/// queries `fn-fix-m`).
[[nodiscard]] bool xa_air_opt_h_mv_cands_p(auto ks, auto cand_map) {
  if (al_is_null(ks)) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto fn = al_get(cand_map, al_head(ks));
    return ((!al_is_null(fn)) && al_is_pair(al_tail(xa_air_fn_rets(fn))));
  }())) {
    return true;
  } else {
    return xa_air_opt_h_mv_cands_p(al_tail(ks), cand_map);
  }
}

/// Filters `funcs` to multi-return functions (`nrets >= 2`); tailcalls match return arity so 1-return functions never
/// affect multi-return slot fixpoint results.
[[nodiscard]] AlVal xa_air_opt_h_filter_mv_fns(auto funcs, auto acc) {
  if (al_is_null(funcs)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(funcs);
    return xa_air_opt_h_filter_mv_fns(
      al_tail(funcs),
      al_if(al_is_pair(al_tail(xa_air_fn_rets(fn))), [&]() { return al_cons(fn, acc); }, [&]() { return acc; })
    );
  }
}

/// Populates dense predecessor vector `pv` from `preds-m` over `0..nb-1`.
// local
// !unique: pv: !vec, -> !vec
[[nodiscard]] std::vector<AlVal> xa_air_opt_idom_pv_loop(auto preds_m, int64_t b, int64_t nb, std::vector<AlVal> pv) {
  if (b >= nb) {
    return pv;
  } else {
    return xa_air_opt_idom_pv_loop(
      preds_m,
      al_fx_add(b, int64_t{1}),
      nb,
      al_vec_set(pv, b, al_get(preds_m, b))
    );
  }
}

/// Single-function `!i64-vec` CHK dominator pass (state-machine arms keep `idv` uniquely owned without borrows).
/// Modes: `0` intersect, `1` merge remaining preds, `2` find first processed pred, `3` next RPO block (single-pred fast path).
// local
// !unique: idv: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_opt_idom_d_step(int64_t mode, auto rpo, std::vector<AlVal> pv, int64_t nb, int64_t b, auto ps, int64_t cur, int64_t f1, int64_t f2, std::vector<int64_t> idv, std::vector<int64_t> rnv) {
  if (mode == int64_t{0}) {
    if (f1 == f2) {
      return xa_air_opt_idom_d_step(
        int64_t{1},
        rpo,
        pv,
        nb,
        b,
        ps,
        f1,
        int64_t{0},
        int64_t{0},
        idv,
        rnv
      );
    } else if (al_vec_ref(rnv, f1) > al_vec_ref(rnv, f2)) {
      return xa_air_opt_idom_d_step(
        int64_t{0},
        rpo,
        pv,
        nb,
        b,
        ps,
        cur,
        al_vec_ref(idv, f1),
        f2,
        idv,
        rnv
      );
    } else {
      return xa_air_opt_idom_d_step(
        int64_t{0},
        rpo,
        pv,
        nb,
        b,
        ps,
        cur,
        f1,
        al_vec_ref(idv, f2),
        idv,
        rnv
      );
    }
  } else if (mode == int64_t{1}) {
    if (al_is_null(ps)) {
      if (al_vec_ref(idv, b) == cur) {
        return xa_air_opt_idom_d_step(
          int64_t{3},
          rpo,
          pv,
          nb,
          int64_t{0},
          nullptr,
          int64_t{0},
          int64_t{0},
          int64_t{0},
          idv,
          rnv
        );
      } else {
        return xa_air_opt_idom_d_step(
          int64_t{3},
          rpo,
          pv,
          nb,
          int64_t{0},
          nullptr,
          int64_t{0},
          int64_t{0},
          int64_t{0},
          al_vec_set(al_vec_set(idv, b, cur), nb, int64_t{1}),
          rnv
        );
      }
    } else {
      const auto p = al_head(ps);
      if (al_vec_ref(idv, p) < int64_t{0}) {
        return xa_air_opt_idom_d_step(
          int64_t{1},
          rpo,
          pv,
          nb,
          b,
          al_tail(ps),
          cur,
          int64_t{0},
          int64_t{0},
          idv,
          rnv
        );
      } else {
        return xa_air_opt_idom_d_step(int64_t{0}, rpo, pv, nb, b, al_tail(ps), cur, p, cur, idv, rnv);
      }
    }
  } else if (mode == int64_t{2}) {
    if (al_is_null(ps)) {
      return xa_air_opt_idom_d_step(
        int64_t{3},
        rpo,
        pv,
        nb,
        int64_t{0},
        nullptr,
        int64_t{0},
        int64_t{0},
        int64_t{0},
        idv,
        rnv
      );
    } else if (al_vec_ref(idv, al_head(ps)) >= int64_t{0}) {
      return xa_air_opt_idom_d_step(
        int64_t{1},
        rpo,
        pv,
        nb,
        b,
        al_tail(ps),
        al_head(ps),
        int64_t{0},
        int64_t{0},
        idv,
        rnv
      );
    } else {
      return xa_air_opt_idom_d_step(
        int64_t{2},
        rpo,
        pv,
        nb,
        b,
        al_tail(ps),
        int64_t{0},
        int64_t{0},
        int64_t{0},
        idv,
        rnv
      );
    }
  } else if (al_is_null(rpo)) {
    return idv;
  } else {
    const auto nb0 = al_head(rpo);
    const auto ps0 = al_if((nb0 == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_vec_ref(pv, nb0); });
    if (al_is_null(ps0)) {
      return xa_air_opt_idom_d_step(
        int64_t{3},
        al_tail(rpo),
        pv,
        nb,
        int64_t{0},
        nullptr,
        int64_t{0},
        int64_t{0},
        int64_t{0},
        idv,
        rnv
      );
    } else if (al_is_null(al_tail(ps0))) {
      const auto p0 = al_head(ps0);
      if ((al_vec_ref(idv, p0) < int64_t{0}) || (al_vec_ref(idv, nb0) == p0)) {
        return xa_air_opt_idom_d_step(
          int64_t{3},
          al_tail(rpo),
          pv,
          nb,
          int64_t{0},
          nullptr,
          int64_t{0},
          int64_t{0},
          int64_t{0},
          idv,
          rnv
        );
      } else {
        return xa_air_opt_idom_d_step(
          int64_t{3},
          al_tail(rpo),
          pv,
          nb,
          int64_t{0},
          nullptr,
          int64_t{0},
          int64_t{0},
          int64_t{0},
          al_vec_set(al_vec_set(idv, nb0, p0), nb, int64_t{1}),
          rnv
        );
      }
    } else {
      return xa_air_opt_idom_d_step(
        int64_t{2},
        al_tail(rpo),
        pv,
        nb,
        nb0,
        ps0,
        int64_t{0},
        int64_t{0},
        int64_t{0},
        idv,
        rnv
      );
    }
  }
}

/// Converges dense CHK dominators in place over `idv[0..nb)` (slot `nb` is the per-sweep changed flag).
// local
// !unique: idv: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_opt_idom_d_fix(auto rpo, std::vector<AlVal> pv, int64_t nb, std::vector<int64_t> idv, std::vector<int64_t> rnv) {
  const std::vector<int64_t> v1 = xa_air_opt_idom_d_step(
    int64_t{3},
    rpo,
    pv,
    nb,
    int64_t{0},
    nullptr,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    al_vec_set(idv, nb, int64_t{0}),
    rnv
  ); // !unique
  if (al_vec_ref(v1, nb) == int64_t{0}) {
    return v1;
  } else {
    return xa_air_opt_idom_d_fix(rpo, pv, nb, v1, rnv);
  }
}

/// Materializes converged dense `idv` into a `!map` (`b -> idom(b)`) once at the end of dominator computation.
// local
// !unique: m: !map, -> !map
[[nodiscard]] AlMap xa_air_opt_idom_d_tomap(auto rpo, auto idv, AlMap m) {
  if (al_is_null(rpo)) {
    return m;
  } else {
    const auto b = al_head(rpo);
    const auto d = al_vec_ref(idv, b);
    return xa_air_opt_idom_d_tomap(
      al_tail(rpo),
      idv,
      al_if((d >= int64_t{0}), [&]() { return al_put(m, b, d); }, [&]() { return m; })
    );
  }
}

/// Computes the exact Cooper-Harvey-Kennedy immediate-dominator map using dense `!i64-vec` tables for `nb <= dense-cap`.
// !unique: -> !map
[[nodiscard]] AlMap xa_air_opt_idom_dense(auto rpo, auto preds_m, int64_t nb, auto rnv) {
  if (al_is_null(rpo)) {
    return {};
  } else if (al_is_null(al_tail(rpo)) && (al_head(rpo) == int64_t{0})) {
    return al_put(AlMap{}, int64_t{0}, int64_t{0});
  } else {
    const auto pv = xa_air_opt_idom_pv_loop(preds_m, int64_t{0}, nb, xa_air_mk_vec_fill(nb, nullptr));
    const std::vector<int64_t> idv = xa_air_opt_idom_d_fix(
      rpo,
      pv,
      nb,
      al_vec_set(al_i64_vec_make(al_fx_add(nb, int64_t{1}), int64_t{-1}), int64_t{0}, int64_t{0}),
      al_narrow<std::vector<int64_t>>(rnv)
    ); // !unique
    return xa_air_opt_idom_d_tomap(rpo, idv, {});
  }
}

/// True when every successor in `ss` has strictly greater RPO rank than `ru`.
// local
[[nodiscard]] bool xa_air_wproof_dag_succs_p(auto ss, int64_t ru, std::vector<int64_t> rnv) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_vec_ref(rnv, al_head(ss)) <= ru) {
    return false;
  } else {
    return xa_air_wproof_dag_succs_p(al_tail(ss), ru, rnv);
  }
}

/// True when the reachable subgraph of `sm` is a DAG under RPO rank vector `rnv`.
[[nodiscard]] bool xa_air_wproof_dag_p(std::vector<AlVal> sm, std::vector<int64_t> rnv, int64_t b, int64_t nb) {
  if (b >= nb) {
    return true;
  } else {
    const auto ru = al_vec_ref(rnv, b);
    if ((ru >= int64_t{0}) && (!(xa_air_wproof_dag_succs_p(al_vec_ref(sm, b), ru, rnv)))) {
      return false;
    } else {
      return xa_air_wproof_dag_p(sm, rnv, al_fx_add(b, int64_t{1}), nb);
    }
  }
}

/// Analysis record of an AIR-H function with optional RPO and dominators plus slot 11 DAG RPO rank vector.
[[nodiscard]] AlVal xa_air_wproof_h_info_opts(auto fn, auto need_rpo, auto need_idom) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto valtbl = xa_air_fn_valtbl(fn);
  const auto subst = xa_air_wproof_subst_of(fn);
  const auto lenof = xa_air_wproof_scan_lenof_blks(blocks, int64_t{0}, nb, valtbl, subst, AlMap{});
  const auto blkidx = xa_air_fn_blkidx(fn);
  if (nb > xa_air_opt_dense_cap()) {
    const auto cr = xa_air_opt_blks_cfg_rpo(blocks, blkidx);
    const auto preds = al_nth(int64_t{2}, al_nth(int64_t{0}, cr));
    return std::vector<AlVal>{
      fn,
      blocks,
      valtbl,
      subst,
      lenof,
      preds,
      al_nth(int64_t{1}, cr),
      al_nth(int64_t{3}, cr),
      int64_t{-1},
      AlMap{},
      xa_air_wproof_succs_v(preds, int64_t{0}, nb, xa_air_mk_vec_fill(nb, nullptr)),
      nullptr,
    };
  } else {
    const auto has_hnd = xa_air_opt_has_handler_p(blocks, int64_t{0}, nb);
    const auto sp = xa_air_opt_pri_loop(
      blocks,
      al_fx_sub(nb, int64_t{1}),
      blkidx,
      has_hnd,
      nullptr,
      AlMap{}
    );
    const auto preds = al_tail(sp);
    const auto sm = al_head(sp);
    const auto rpo = xa_air_opt_rpo_dense(blocks, blkidx, has_hnd, sm);
    const auto rnv = xa_air_opt_rpo_rank(rpo, nb);
    const auto idom = al_if(al_truthy(need_idom), [&]() { return xa_air_opt_idom_dense(rpo, preds, nb, rnv); }, [&]() { return nullptr; });
    const auto dag_rnv = al_if(xa_air_wproof_dag_p(sm, rnv, int64_t{0}, nb), [&]() { return rnv; }, [&]() { return nullptr; });
    return std::vector<AlVal>{
      fn,
      blocks,
      valtbl,
      subst,
      lenof,
      preds,
      al_if(al_truthy(need_rpo), [&]() { return rpo; }, [&]() { return nullptr; }),
      idom,
      int64_t{-1},
      AlMap{},
      sm,
      dag_rnv,
    };
  }
}

/// Collect `!map` of function names that load a `__struct_*` constant.
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_air_wproof_struct_set(auto fns, AlMap acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    return xa_air_wproof_struct_set(
      al_tail(fns),
      al_if(al_truthy(xa_air_wproof_struct_fn_p(fn)), [&]() { return al_put(acc, xa_air_fn_name(fn), true); }, [&]() { return acc; })
    );
  }
}

/// Role bitmask over `insts[i..n)`: bit 1 call to `names`, bit 2 len-src, bit 4 shape-src, bit 8 call to `sfs-m`/clo.
// local
[[nodiscard]] int64_t xa_air_wproof_role_insts(auto insts, int64_t i, int64_t n, auto names, auto sfs_m, auto has_st, int64_t mask) {
  if ((i >= n) || (mask == (al_truthy(has_st) ? int64_t{15} : int64_t{3}))) {
    return mask;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto isv = al_is_vec(ins);
    const auto op0 = al_if(al_truthy(isv), [&]() { return al_at_c<2>(ins); }, [&]() { return xa_air_inst_op(ins); });
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto c0 = al_if((al_len(op) > int64_t{0}), [&]() { return al_at_c<0>(op); }, [&]() { return int64_t{0}; });
    if (c0 == int64_t{99}) {
      const auto args = al_if(al_truthy(isv), [&]() { return al_at_c<3>(ins); }, [&]() { return xa_air_inst_args(ins); });
      const auto is_dir = (al_equal(op, "call") || al_equal(op, "call.u"));
      const auto is_clo = ((!al_truthy(is_dir)) && al_equal(op, "call.clo"));
      const auto cn = al_if(al_truthy(is_dir), [&]() { return xa_air_v_callee_name(args); }, [&]() { return nullptr; });
      const auto m1 = [&]() -> AlVal {
        if ((!((mask & int64_t{1}) == int64_t{0})) ||
          al_truthy(is_clo) ||
          (al_is_str(cn) && al_truthy(xa_sb_has_p(cn, names)))) {
          return (mask | int64_t{1});
        } else {
          return mask;
        }
      }();
      const auto m2 = [&]() -> AlVal {
        if (((m1 & int64_t{2}) == int64_t{0}) &&
          (!al_truthy(is_dir)) &&
          (!al_truthy(is_clo)) &&
          al_equal(op, "call.rt") &&
          al_is_pair(args) &&
          al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
          al_truthy(xa_air_wproof_make_rt_p(al_str(xa_air_v_op_arg1(al_head(args)))))) {
          return (m1 | int64_t{2});
        } else {
          return m1;
        }
      }();
      const auto m4 = [&]() -> AlVal {
        if (al_truthy(has_st) &&
          ((m2 & int64_t{8}) == int64_t{0}) &&
          (al_truthy(is_clo) || (al_is_str(cn) && al_has(sfs_m, cn)))) {
          return (m2 | int64_t{8});
        } else {
          return m2;
        }
      }();
      return xa_air_wproof_role_insts(insts, al_fx_add(i, int64_t{1}), n, names, sfs_m, has_st, m4);
    } else if (c0 == int64_t{104}) {
      const auto m2 = [&]() -> AlVal {
        if (((mask & int64_t{2}) == int64_t{0}) &&
          (al_equal(op, "h.num.eq") || al_equal(op, "h.vec.new"))) {
          return (mask | int64_t{2});
        } else {
          return mask;
        }
      }();
      const auto m3 = [&]() -> AlVal {
        if (al_truthy(has_st) &&
          ((m2 & int64_t{4}) == int64_t{0}) &&
          (al_equal(op, "h.is") ||
            al_equal(op, "h.fx.eq") ||
            al_equal(op, "h.eq") ||
            al_equal(op, "h.vec.new"))) {
          return (m2 | int64_t{4});
        } else {
          return m2;
        }
      }();
      return xa_air_wproof_role_insts(insts, al_fx_add(i, int64_t{1}), n, names, sfs_m, has_st, m3);
    } else if (al_truthy(has_st) &&
      (c0 == int64_t{108}) &&
      ((mask & int64_t{4}) == int64_t{0}) &&
      (al_equal(op, "l.tag") || al_equal(op, "l.eq"))) {
      return xa_air_wproof_role_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        names,
        sfs_m,
        has_st,
        (mask | int64_t{4})
      );
    } else {
      return xa_air_wproof_role_insts(insts, al_fx_add(i, int64_t{1}), n, names, sfs_m, has_st, mask);
    }
  }
}

/// Role bitmask over blocks `b..nb-1` for Stage-A selective finalization.
// local
[[nodiscard]] int64_t xa_air_wproof_role_blks(auto blocks, int64_t b, int64_t nb, auto names, auto sfs_m, auto has_st, int64_t mask) {
  if ((b >= nb) || (mask == (al_truthy(has_st) ? int64_t{15} : int64_t{3}))) {
    return mask;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    const auto top = [&]() -> AlVal {
      if (al_is_null(term)) {
        return "";
      } else {
        const auto o = xa_air_term_op(term);
        if (al_is_str(o)) {
          return o;
        } else {
          return al_str(o);
        }
      }
    }();
    const auto is_dir = (al_equal(top, "tailcall") || al_equal(top, "tailcall.u"));
    const auto cn = al_if(al_truthy(is_dir), [&]() { return xa_air_v_callee_name(xa_air_term_args(term)); }, [&]() { return nullptr; });
    const auto is_clo = al_equal(top, "tailcall.clo");
    const auto m0 = [&]() -> AlVal {
      if ((!((mask & int64_t{1}) == int64_t{0})) ||
        al_truthy(is_clo) ||
        (al_is_str(cn) && al_truthy(xa_sb_has_p(cn, names)))) {
        return (mask | int64_t{1});
      } else {
        return mask;
      }
    }();
    const auto m1 = [&]() -> AlVal {
      if (al_truthy(has_st) &&
        ((m0 & int64_t{8}) == int64_t{0}) &&
        (al_truthy(is_clo) || (al_is_str(cn) && al_has(sfs_m, cn)))) {
        return (m0 | int64_t{8});
      } else {
        return m0;
      }
    }();
    const auto insts = xa_air_blk_insts(blk);
    return xa_air_wproof_role_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      names,
      sfs_m,
      has_st,
      xa_air_wproof_role_insts(insts, int64_t{0}, al_len(insts), names, sfs_m, has_st, m1)
    );
  }
}

/// Partition `fns` into `(list stage-a-fns wcaller-names sfunc-names)` for Stage-A selective wproof finalization.
[[nodiscard]] AlVal xa_air_wproof_stage_a_split(auto fns, auto names, auto sfs_m, auto has_st, auto stg, auto wcs, auto sfs) {
  if (al_is_null(fns)) {
    return al_list(al_reverse(stg), al_reverse(wcs), al_reverse(sfs));
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    const auto blks = xa_air_fn_blocks(fn);
    const auto role = xa_air_wproof_role_blks(
      blks,
      int64_t{0},
      al_len(blks),
      names,
      sfs_m,
      has_st,
      int64_t{0}
    );
    const auto is_wc = (((!((role & int64_t{1}) == int64_t{0})) && (!((role & int64_t{2}) == int64_t{0}))) ||
      ((!((role & int64_t{8}) == int64_t{0})) && (!((role & int64_t{4}) == int64_t{0}))));
    const auto is_sf = al_and(has_st, [&]() -> AlVal { return al_has(sfs_m, nm); });
    return xa_air_wproof_stage_a_split(
      al_tail(fns),
      names,
      sfs_m,
      has_st,
      al_if((al_truthy(is_wc) || al_truthy(is_sf)), [&]() { return al_cons(fn, stg); }, [&]() { return stg; }),
      al_if(al_truthy(is_wc), [&]() { return al_cons(nm, wcs); }, [&]() { return wcs; }),
      al_if(al_truthy(is_sf), [&]() { return al_cons(nm, sfs); }, [&]() { return sfs; })
    );
  }
}

/// True when `insts[i..)` holds a direct `call` or a `call.clo` that AIR-H opt may devirtualize into `call`.
// local
[[nodiscard]] bool xa_air_wproof_has_call_or_clo_p(auto insts, int64_t i) {
  if (i >= al_len(insts)) {
    return false;
  } else {
    const auto o0 = xa_air_inst_op(al_vec_ref(insts, i));
    const auto o = al_if(al_is_str(o0), [&]() { return o0; }, [&]() { return al_str(o0); });
    if (al_equal(o, "call") || al_equal(o, "call.clo")) {
      return true;
    } else {
      return xa_air_wproof_has_call_or_clo_p(insts, al_fx_add(i, int64_t{1}));
    }
  }
}

/// True when `blocks[b..)` holds a `loop-header`, a direct `call`, or a devirtualizable `call.clo`.
[[nodiscard]] bool xa_air_wproof_has_loop_or_clo_p(auto blocks, int64_t b) {
  if (b >= al_len(blocks)) {
    return false;
  } else if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "loop-header"))) {
    return true;
  } else if (xa_air_wproof_has_call_or_clo_p(xa_air_blk_insts(al_vec_ref(blocks, b)), int64_t{0})) {
    return true;
  } else {
    return xa_air_wproof_has_loop_or_clo_p(blocks, al_fx_add(b, int64_t{1}));
  }
}

/// Map functions of `fns` by name into `!map` `acc`.
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_air_wproof_fn_map_u(auto fns, AlMap acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    return xa_air_wproof_fn_map_u(
      al_tail(fns),
      al_put(acc, xa_air_fn_name(al_head(fns)), al_head(fns))
    );
  }
}

/// Add functions of `fns` by name into persistent map `acc`.
[[nodiscard]] AlVal xa_air_wproof_fn_map_add(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    return xa_air_wproof_fn_map_add(
      al_tail(fns),
      al_put(acc, xa_air_fn_name(al_head(fns)), al_head(fns))
    );
  }
}

/// Collect functions named in `ks` from `fm` that are not yet in `fin-m`, have a free twin name in `fm`, and may satisfy `loop-kernel-p`.
[[nodiscard]] AlVal xa_air_wproof_pick_cands(auto ks, auto fm, auto fin_m, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    const auto k = al_head(ks);
    const auto fn = al_if((al_has(fin_m, k) || al_has(fm, xa_air_wproof_twin_name(k))), [&]() { return nullptr; }, [&]() { return al_get(fm, k); });
    return xa_air_wproof_pick_cands(
      al_tail(ks),
      fm,
      fin_m,
      [&]() -> AlVal {
        if ((!al_is_null(fn)) &&
          al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt")) &&
          xa_air_wproof_has_loop_or_clo_p(xa_air_fn_blocks(fn), int64_t{0})) {
          return al_cons(fn, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Drop keys of `ks` whose twin name is already taken in module map `fm0`.
[[nodiscard]] AlVal xa_air_wproof_free_keys(auto ks, auto fm0, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    return xa_air_wproof_free_keys(
      al_tail(ks),
      fm0,
      al_if(al_has(fm0, xa_air_wproof_twin_name(al_head(ks))), [&]() { return acc; }, [&]() { return al_cons(al_head(ks), acc); })
    );
  }
}

/// Replace every function in `fns` whose name appears in `fin-m` with its finalized record, preserving order.
[[nodiscard]] AlVal xa_air_wproof_merge_final(auto fns, auto fin_m, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    const auto hit = al_get(fin_m, xa_air_fn_name(fn));
    return xa_air_wproof_merge_final(
      al_tail(fns),
      fin_m,
      al_cons(al_if(al_is_null(hit), [&]() { return fn; }, [&]() { return hit; }), acc)
    );
  }
}

/// Collect functions in `fns` not yet finalized in `fin-m`, preserving order.
[[nodiscard]] AlVal xa_air_wproof_unfinalized(auto fns, auto fin_m, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    return xa_air_wproof_unfinalized(
      al_tail(fns),
      fin_m,
      al_if(al_has(fin_m, xa_air_fn_name(fn)), [&]() { return acc; }, [&]() { return al_cons(fn, acc); })
    );
  }
}

/// Look up each name in `ks` inside `fin-m`, preserving order.
[[nodiscard]] AlVal xa_air_wproof_lookup_fns(auto ks, auto fin_m, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_get(fin_m, al_head(ks));
    return xa_air_wproof_lookup_fns(
      al_tail(ks),
      fin_m,
      al_if(al_is_null(fn), [&]() { return acc; }, [&]() { return al_cons(fn, acc); })
    );
  }
}

/// Extend cached site list `sl-m` (caller -> t) with any twin in `tw` not yet analyzed, returning list `sl`.
[[nodiscard]] AlVal xa_air_wproof_sl_add_twins(auto ks, auto fm, auto nm, auto sl_m, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    if (al_has(sl_m, k)) {
      return xa_air_wproof_sl_add_twins(al_tail(ks), fm, nm, sl_m, acc);
    } else {
      const auto fn = al_get(fm, k);
      return xa_air_wproof_sl_add_twins(
        al_tail(ks),
        fm,
        nm,
        al_put(sl_m, k, true),
        al_if(al_is_null(fn), [&]() { return acc; }, [&]() { return al_cons(al_cons(k, xa_air_wproof_fn_sites(fn, fm, nm)), acc); })
      );
    }
  }
}

/// Build `(name -> t)` set of callers already present in site list `sl`.
// !unique: m: !map, -> !map
[[nodiscard]] AlMap xa_air_wproof_sl_keys(auto sl, AlMap m) {
  if (al_is_null(sl)) {
    return m;
  } else {
    return xa_air_wproof_sl_keys(al_tail(sl), al_put(m, al_head(al_head(sl)), true));
  }
}

/// Distribute `fns` across `nw` load-balanced buckets weighted by block count using uniquely owned `!i64-vec` / `!vec`;
/// `i < nw` scans for the lightest bucket `bi` with weight `bv`, `i = nw` assigns `(car fns)` to `bi` and advances.
// local
// !unique: loads: !i64-vec, bkts: !vec
[[nodiscard]] AlVal xa_air_wproof_lpt_pack(auto fns, int64_t nw, int64_t i, int64_t bi, int64_t bv, auto dk, std::vector<int64_t> loads, std::vector<AlVal> bkts) {
  if (al_is_null(fns)) {
    return xa_air_wproof_lpt_wrap(bkts, int64_t{0}, nw, dk, nullptr);
  } else if (i < nw) {
    const auto v = al_vec_ref(loads, i);
    if (v < bv) {
      return xa_air_wproof_lpt_pack(fns, nw, al_fx_add(i, int64_t{1}), i, v, dk, loads, bkts);
    } else {
      return xa_air_wproof_lpt_pack(fns, nw, al_fx_add(i, int64_t{1}), bi, bv, dk, loads, bkts);
    }
  } else {
    const auto fn = al_head(fns);
    const auto w = al_fx_add(al_len(xa_air_fn_blocks(fn)), int64_t{1});
    const std::vector<int64_t> loads1 = al_vec_set(loads, bi, al_fx_add(al_vec_ref(loads, bi), w)); // !unique
    const std::vector<AlVal> bkts1 = al_vec_set(bkts, bi, al_cons(fn, al_vec_ref(bkts, bi))); // !unique
    const auto rest = al_tail(fns);
    if (al_is_null(rest)) {
      return xa_air_wproof_lpt_wrap(bkts1, int64_t{0}, nw, dk, nullptr);
    } else {
      return xa_air_wproof_lpt_pack(
        rest,
        nw,
        int64_t{1},
        int64_t{0},
        al_at_c<0>(loads1),
        dk,
        loads1,
        bkts1
      );
    }
  }
}

/// Wrap non-empty LPT buckets `bkts[i..nw)` into a task vector of `(fns . dk)` pairs.
// local
[[nodiscard]] AlVal xa_air_wproof_lpt_wrap(auto bkts, int64_t i, int64_t nw, auto dk, auto acc) {
  if (i >= nw) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto b = al_vec_ref(bkts, i);
    return xa_air_wproof_lpt_wrap(
      bkts,
      al_fx_add(i, int64_t{1}),
      nw,
      dk,
      al_if(al_is_null(b), [&]() { return acc; }, [&]() { return al_cons(al_cons(b, dk), acc); })
    );
  }
}

/// Insert finalized function lists from worker result vector `res[i..n)` into map `acc`.
// local
[[nodiscard]] AlVal xa_air_wproof_merge_map_res(auto res, int64_t i, int64_t n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_wproof_merge_map_res(
      res,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_wproof_fn_map_add(al_vec_ref(res, i), acc)
    );
  }
}

/// Finalize `fns` in parallel using up to 16 load-balanced buckets and merge results into `acc` (unordered map insert).
[[nodiscard]] AlVal xa_air_wproof_final_h_map(auto fns, auto dk, auto acc) {
  const auto n = xa_list_len(fns);
  if (n < int64_t{24}) {
    return xa_air_wproof_fn_map_add(xa_air_wproof_final_loop(fns, dk, nullptr), acc);
  } else {
    const auto nw = ((n >= int64_t{128}) ? int64_t{16} : int64_t{8});
    const auto tasks = xa_air_wproof_lpt_pack(
      fns,
      nw,
      int64_t{1},
      int64_t{0},
      int64_t{0},
      dk,
      al_i64_vec_make(nw, int64_t{0}),
      [&]() -> AlVal {
        if (nw == int64_t{16}) {
          return std::vector<AlVal>{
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
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
          };
        } else {
          return std::vector<AlVal>{
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
          };
        }
      }()
    );
    const auto res = al_pmap(xa_air_wproof_final_chunk, tasks);
    return xa_air_wproof_merge_map_res(res, int64_t{0}, al_len(res), acc);
  }
}

/// Collect twin names in `ks` absent from `sfs-m` whose entry facts in `tw` carry a `shape` fact (W3-propagated shape twins).
// local
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_air_wproof_tw_extra_shape(auto ks, auto tw, auto sfs_m, AlMap acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return xa_air_wproof_tw_extra_shape(
      al_tail(ks),
      tw,
      sfs_m,
      al_if(((!(al_has(sfs_m, k))) && al_truthy(xa_air_wproof_any_shape_p(al_get(tw, k)))), [&]() { return al_put(acc, k, true); }, [&]() { return acc; })
    );
  }
}

/// Append site lists for finalized callers in `fns` not yet in `sl-m` that witness a shape fact for a W3 non-`sfs-m` twin in `tsh`.
// local
[[nodiscard]] AlVal xa_air_wproof_sl_add_sh_loop(auto fns, auto fm, auto nm, auto tsh, auto sl_m, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    const auto k = xa_air_fn_name(fn);
    if (al_has(sl_m, k)) {
      return xa_air_wproof_sl_add_sh_loop(al_tail(fns), fm, nm, tsh, sl_m, acc);
    } else {
      const auto blks = xa_air_fn_blocks(fn);
      const auto role = xa_air_wproof_role_blks(blks, int64_t{0}, al_len(blks), fm, tsh, true, int64_t{0});
      return xa_air_wproof_sl_add_sh_loop(
        al_tail(fns),
        fm,
        nm,
        tsh,
        sl_m,
        al_if(((!((role & int64_t{4}) == int64_t{0})) && (!((role & int64_t{8}) == int64_t{0}))), [&]() { return al_cons(al_cons(k, xa_air_wproof_fn_sites(fn, fm, nm)), acc); }, [&]() { return acc; })
      );
    }
  }
}

/// Extend `sl` with any non-`wcs` shape-witness callers of W3 twins that gained a `shape` entry fact without being in `sfs-m`.
[[nodiscard]] AlVal xa_air_wproof_sl_add_extra_shape(auto fns, auto fm, auto nm, auto tw, auto sfs_m, auto sl) {
  const auto tsh = xa_air_wproof_tw_extra_shape(al_map_keys(tw), tw, sfs_m, {});
  if (al_len(tsh) == int64_t{0}) {
    return sl;
  } else {
    return xa_air_wproof_sl_add_sh_loop(fns, fm, nm, tsh, xa_air_wproof_sl_keys(sl, {}), sl);
  }
}

/// True when SSA name `nm` starts with `"l_"` (may collide with H2L fresh names).
// local
[[nodiscard]] bool xa_air_h2l_l_pfx_p(auto nm) {
  return (al_is_str(nm) &&
    (al_len(nm) >= int64_t{2}) &&
    (al_at_c<0>(nm) == int64_t{108}) &&
    (al_at_c<1>(nm) == int64_t{95}));
}

/// True when any destination in `dsts` starts with `"l_"`.
// local
[[nodiscard]] bool xa_air_h2l_dsts_l_pfx_p(auto dsts) {
  if (al_is_null(dsts)) {
    return false;
  } else if (xa_air_h2l_l_pfx_p(al_head(al_head(dsts)))) {
    return true;
  } else {
    return xa_air_h2l_dsts_l_pfx_p(al_tail(dsts));
  }
}

/// Fused in-place `!map` H2L metadata seeder over `blocks[0..nb)` (plus `fparams`): populates `subst` and `localf`
/// via `!map` with zero HAMT spine copies and tracks `has-f64` (bit 1), `has-claim` (bit 2), and `has-l-pfx` (bit 4).
// !unique: subst: !map, localf: !map
[[nodiscard]] AlVal xa_air_h2l_seed_blks_u(auto blocks, int64_t b, int64_t nb, auto bparams, auto insts, int64_t i, int64_t ni, AlMap subst, auto kind_map, auto sites, AlMap localf, int64_t flags, auto data_map) {
  if (al_is_pair(bparams)) {
    const auto p = al_head(bparams);
    const auto pn = al_head(p);
    const auto pf = al_nth(int64_t{2}, p);
    const auto pk = xa_air_h2l_extract_fact_kind(pf);
    const auto f1 = al_if((((flags & int64_t{1}) == int64_t{0}) && al_equal(pk, "f64")), [&]() { return (flags | int64_t{1}); }, [&]() { return flags; });
    const auto f2 = [&]() -> AlVal {
      if (((f1 & int64_t{2}) == int64_t{0}) &&
        al_is_pair(pf) &&
        al_truthy(xa_air_wproof_facts_claim_p(pf))) {
        return (f1 | int64_t{2});
      } else {
        return f1;
      }
    }();
    const auto f3 = al_if((((f2 & int64_t{4}) == int64_t{0}) && xa_air_h2l_l_pfx_p(pn)), [&]() { return (f2 | int64_t{4}); }, [&]() { return f2; });
    return xa_air_h2l_seed_blks_u(
      blocks,
      b,
      nb,
      al_tail(bparams),
      insts,
      i,
      ni,
      subst,
      al_if(al_is_null(pk), [&]() { return kind_map; }, [&]() { return al_put(kind_map, pn, pk); }),
      sites,
      localf,
      f3,
      data_map
    );
  } else if (i < ni) {
    const auto ins = al_vec_ref(insts, i);
    const auto isv = al_is_vec(ins);
    const auto dsts = al_if(al_truthy(isv), [&]() { return al_at_c<1>(ins); }, [&]() { return xa_air_inst_dsts(ins); });
    const auto facts = al_if(al_truthy(isv), [&]() { return al_at_c<4>(ins); }, [&]() { return xa_air_inst_facts(ins); });
    const auto f0 = [&]() -> AlVal {
      if (((flags & int64_t{2}) == int64_t{0}) &&
        al_is_pair(facts) &&
        al_truthy(xa_air_wproof_facts_claim_p(facts))) {
        return (flags | int64_t{2});
      } else {
        return flags;
      }
    }();
    if (al_is_null(dsts) || (!al_is_null(al_tail(dsts)))) {
      const auto fl = al_if((al_is_pair(dsts) && ((f0 & int64_t{4}) == int64_t{0}) && xa_air_h2l_dsts_l_pfx_p(dsts)), [&]() { return (f0 | int64_t{4}); }, [&]() { return f0; });
      return xa_air_h2l_seed_blks_u(
        blocks,
        b,
        nb,
        nullptr,
        insts,
        al_fx_add(i, int64_t{1}),
        ni,
        subst,
        kind_map,
        sites,
        localf,
        fl,
        data_map
      );
    } else {
      const auto dnm = al_head(al_head(dsts));
      const auto op0 = al_if(al_truthy(isv), [&]() { return al_at_c<2>(ins); }, [&]() { return xa_air_inst_op(ins); });
      const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
      const auto args = al_if(al_truthy(isv), [&]() { return al_at_c<3>(ins); }, [&]() { return xa_air_inst_args(ins); });
      const AlMap ns = [&]() -> AlVal {
        if (al_equal(op, "h.refine") &&
          al_is_pair(args) &&
          al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
          if (al_truthy(xa_air_h2l_refine_narrows_p(args, kind_map))) {
            return subst;
          } else {
            return al_put(subst, dnm, xa_air_v_op_arg1(al_head(args)));
          }
        } else if (al_equal(op, "h.check") &&
          al_is_pair(al_tail(args)) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var"))) {
          return al_put(subst, dnm, xa_air_v_op_arg1(al_nth(int64_t{1}, args)));
        } else {
          return subst;
        }
      }(); // !unique
      const auto ik = xa_air_h2l_inst_kind(op, args, facts, kind_map, data_map);
      const auto nkm = al_if(al_is_null(ik), [&]() { return kind_map; }, [&]() { return al_put(kind_map, dnm, ik); });
      const auto is_unb = al_equal(op, "h.f64.unbox");
      const AlMap nl = al_if(al_truthy(is_unb), [&]() { return al_put(localf, dnm, al_fx_sub(b, int64_t{1})); }, [&]() { return localf; }); // !unique
      const auto is_fs = xa_air_h2l_f64_site_p(op, args);
      const auto nsites = al_if(al_truthy(is_fs), [&]() { return al_cons(al_cons(al_fx_sub(b, int64_t{1}), ins), sites); }, [&]() { return sites; });
      const auto f1 = [&]() -> AlVal {
        if (((f0 & int64_t{1}) == int64_t{0}) &&
          (al_truthy(is_fs) || al_truthy(is_unb) || al_equal(ik, "f64"))) {
          return (f0 | int64_t{1});
        } else {
          return f0;
        }
      }();
      const auto f2 = [&]() -> AlVal {
        if (((f1 & int64_t{4}) == int64_t{0}) &&
          (al_len(dnm) >= int64_t{2}) &&
          (al_at_c<0>(dnm) == int64_t{108}) &&
          (al_at_c<1>(dnm) == int64_t{95})) {
          return (f1 | int64_t{4});
        } else {
          return f1;
        }
      }();
      return xa_air_h2l_seed_blks_u(
        blocks,
        b,
        nb,
        nullptr,
        insts,
        al_fx_add(i, int64_t{1}),
        ni,
        ns,
        nkm,
        nsites,
        nl,
        f2,
        data_map
      );
    }
  } else if (b >= nb) {
    return al_list(
      subst,
      kind_map,
      sites,
      localf,
      (!((flags & int64_t{1}) == int64_t{0})),
      (!((flags & int64_t{2}) == int64_t{0})),
      (!((flags & int64_t{4}) == int64_t{0}))
    );
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    return xa_air_h2l_seed_blks_u(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_blk_params(blk),
      iv,
      int64_t{0},
      al_len(iv),
      subst,
      kind_map,
      sites,
      localf,
      flags,
      data_map
    );
  }
}

/// In-place `!map` terminator edge recorder matching `xa-air-h2l-rec-edge-args`.
// local
// !unique: emap: !map, -> !map
[[nodiscard]] AlMap xa_air_h2l_rec_edge_u(auto ops, int64_t b, AlMap emap) {
  if (al_is_null(ops)) {
    return emap;
  } else {
    const auto opnd = al_head(ops);
    if (al_eq(xa_air_v_op_tag(opnd), al_sym("blk-ref"))) {
      const auto tname = al_nth(int64_t{1}, opnd);
      return xa_air_h2l_rec_edge_u(
        al_tail(ops),
        b,
        al_put(emap, tname, al_cons(al_cons(b, al_nth(int64_t{2}, opnd)), al_get(emap, tname)))
      );
    } else if (al_is_pair(opnd) && al_eq(al_head(opnd), al_sym("sw-arm"))) {
      return xa_air_h2l_rec_edge_u(al_cons(al_nth(int64_t{2}, opnd), al_tail(ops)), b, emap);
    } else {
      return xa_air_h2l_rec_edge_u(al_tail(ops), b, emap);
    }
  }
}

/// In-place `!map` instruction block-ref collector matching `xa-air-h2l-mark-inst-blkrefs`.
// local
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_air_h2l_mark_refs_u(auto ops, AlMap acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto o = al_head(ops);
    const auto tag = al_if(al_is_pair(o), [&]() { return al_head(o); }, [&]() { return nullptr; });
    if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_air_h2l_mark_refs_u(al_tail(ops), al_put(acc, al_head(al_tail(o)), true));
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      return xa_air_h2l_mark_refs_u(al_cons(al_nth(int64_t{2}, o), al_tail(ops)), acc);
    } else {
      return xa_air_h2l_mark_refs_u(al_tail(ops), acc);
    }
  }
}

/// Fused in-place `!map` H2L metadata scanner collecting `((emap . irefs) region cls)` with zero HAMT spine copies.
// !unique: emap: !map, irefs: !map
[[nodiscard]] AlVal xa_air_h2l_scan_meta_u(auto blocks, int64_t b, int64_t nb, auto insts, int64_t i, int64_t ni, auto subst, auto valtbl, AlMap emap, AlMap irefs, auto region, auto cls) {
  if (i < ni) {
    const auto ins = al_vec_ref(insts, i);
    const auto isv = al_is_vec(ins);
    const auto op0 = al_if(al_truthy(isv), [&]() { return al_at_c<2>(ins); }, [&]() { return xa_air_inst_op(ins); });
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto args = al_if(al_truthy(isv), [&]() { return al_at_c<3>(ins); }, [&]() { return xa_air_inst_args(ins); });
    const AlMap next_refs = xa_air_h2l_mark_refs_u(args, irefs); // !unique
    const auto next_region = al_or(
      region,
      [&]() -> AlVal {
        return (al_equal(op, "h.arena.enter") ||
          al_equal(op, "h.arena.exit") ||
          al_equal(op, "h.catch.enter") ||
          al_equal(op, "h.catch.exit"));
      }
    );
    const auto next_cls = [&]() -> AlVal {
      if (al_truthy(next_region) || (al_len(next_refs) > int64_t{0})) {
        return al_sym("none");
      } else if (al_eq(cls, al_sym("fbip"))) {
        return cls;
      } else if (al_truthy(xa_air_h2l_vs_fbip_p(op, args))) {
        return al_sym("fbip");
      } else if (al_eq(cls, al_sym("none")) &&
        ((!(al_is_null(xa_air_h2l_vs_desc(op, ins, subst, valtbl, blocks)))) ||
          (!(al_is_null(xa_air_h2l_bce_var_read(op, ins, subst, valtbl, blocks)))))) {
        return al_sym("ok");
      } else {
        return cls;
      }
    }();
    return xa_air_h2l_scan_meta_u(
      blocks,
      b,
      nb,
      insts,
      al_fx_add(i, int64_t{1}),
      ni,
      subst,
      valtbl,
      emap,
      next_refs,
      next_region,
      next_cls
    );
  } else if (b >= nb) {
    return al_list(al_cons(emap, irefs), region, cls);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    const auto iv = xa_air_blk_insts(blk);
    const AlMap nemap = al_if(al_is_null(term), [&]() { return emap; }, [&]() { return xa_air_h2l_rec_edge_u(xa_air_term_args(term), b, emap); }); // !unique
    return xa_air_h2l_scan_meta_u(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      iv,
      int64_t{0},
      al_len(iv),
      subst,
      valtbl,
      nemap,
      irefs,
      al_or(
        region,
        [&]() -> AlVal {
          return xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler");
        }
      ),
      cls
    );
  }
}

/// Clamped fixnum interval constructor `[-10^15, 10^15]` (always safe from 61-bit fixnum overflow).
// local
[[nodiscard]] AlVal xa_air_r2_mk_iv(int64_t lo, int64_t hi) {
  if (al_is_int(lo) &&
    al_is_int(hi) &&
    (lo <= hi) &&
    (lo >= int64_t{-1000000000000000LL}) &&
    (hi <= int64_t{1000000000000000LL})) {
    return al_cons(lo, hi);
  } else {
    return nullptr;
  }
}

/// Intersect two half-open signed intervals `(lo . hi)` where `nil` means unbounded (`-inf` or `+inf`).
/// Returns `nil` when empty (`lo > hi`); never fabricates finite bounds on unbounded endpoints.
// local
[[nodiscard]] AlVal xa_air_r2_iv_inter(auto a, auto b) {
  if (al_is_null(a)) {
    return b;
  } else if (al_is_null(b)) {
    return a;
  } else {
    const auto alo = al_head(a);
    const auto ahi = al_tail(a);
    const auto blo = al_head(b);
    const auto bhi = al_tail(b);
    const auto lo = [&]() -> AlVal {
      if (al_is_null(alo)) {
        return blo;
      } else if (al_is_null(blo)) {
        return alo;
      } else if (alo > blo) {
        return alo;
      } else {
        return blo;
      }
    }();
    const auto hi = [&]() -> AlVal {
      if (al_is_null(ahi)) {
        return bhi;
      } else if (al_is_null(bhi)) {
        return ahi;
      } else if (ahi < bhi) {
        return ahi;
      } else {
        return bhi;
      }
    }();
    if ((!al_is_null(lo)) && (!al_is_null(hi)) && (lo > hi)) {
      return nullptr;
    } else {
      return al_cons(lo, hi);
    }
  }
}

/// Interval of operand `opnd` under `rng-m` (or nil).
// local
[[nodiscard]] AlVal xa_air_r2_op_iv(auto opnd, auto rng_m) {
  if (al_eq(xa_air_v_op_tag(opnd), al_sym("imm-i"))) {
    const auto k = xa_air_v_op_arg1(opnd);
    if (al_truthy(xa_air_s3_fixnum_p(k))) {
      return xa_air_r2_mk_iv(k, k);
    } else {
      return nullptr;
    }
  } else if (al_eq(xa_air_v_op_tag(opnd), al_sym("var"))) {
    return al_get(rng_m, xa_air_v_op_arg1(opnd));
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r2_iv_bnd_p(auto iv) {
  return ((!al_is_null(iv)) && (!al_is_null(al_head(iv))) && (!al_is_null(al_tail(iv))));
}

/// Exact interval for a single `i64` instruction under `rng-m` and `vt`.
// local
[[nodiscard]] AlVal xa_air_r2_inst_iv(auto op, auto as, auto rng_m, auto vt) {
  const auto na = xa_list_len(as);
  if (al_equal(op, "l.sext") &&
    (na == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
    const auto ty = al_str(xa_air_v_val_type(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), vt));
    if (al_equal(ty, "i32")) {
      return al_cons(int64_t{-2147483648}, int64_t{2147483647});
    } else if (al_equal(ty, "i16")) {
      return al_cons(int64_t{-32768}, int64_t{32767});
    } else if (al_equal(ty, "i8")) {
      return al_cons(int64_t{-128}, int64_t{127});
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "l.zext") &&
    (na == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
    const auto ty = al_str(xa_air_v_val_type(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), vt));
    if (al_equal(ty, "i32")) {
      return al_cons(int64_t{0}, int64_t{4294967295LL});
    } else if (al_equal(ty, "i16")) {
      return al_cons(int64_t{0}, int64_t{65535});
    } else if (al_equal(ty, "i8")) {
      return al_cons(int64_t{0}, int64_t{255});
    } else if (al_equal(ty, "b1")) {
      return al_cons(int64_t{0}, int64_t{1});
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "l.val.bits") &&
    (na == int64_t{1}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var"))) {
    const auto vn = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
    const auto fs = xa_air_v_val_facts(vn, vt);
    const auto rg = al_if(al_truthy(xa_air_opt_tags_has_p(fs, "fix")), [&]() { return xa_air_opt_bw_range_fact(fs); }, [&]() { return nullptr; });
    if ((!al_is_null(rg)) &&
      al_truthy(xa_air_s3_fixnum_p(al_head(rg))) &&
      al_truthy(xa_air_s3_fixnum_p(al_tail(rg))) &&
      (al_head(rg) >= int64_t{-1000000000000LL}) &&
      (al_tail(rg) <= int64_t{1000000000000LL})) {
      return al_cons((al_head(rg) * int64_t{8}), (al_tail(rg) * int64_t{8}));
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "l.and") &&
    (na == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as))))) {
    const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
    if ((k >= int64_t{0}) && (k <= int64_t{1000000000000000LL})) {
      return al_cons(int64_t{0}, k);
    } else {
      return nullptr;
    }
  } else if ((al_equal(op, "l.rem") || al_equal(op, "l.urem")) &&
    (na == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as))))) {
    const auto d = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
    const auto ia = xa_air_r2_op_iv(al_nth(int64_t{0}, as), rng_m);
    if ((d >= int64_t{1}) && (d <= int64_t{1073741823})) {
      if (al_equal(op, "l.urem") ||
        ((!al_is_null(ia)) && (!al_is_null(al_head(ia))) && (al_head(ia) >= int64_t{0}))) {
        return al_cons(int64_t{0}, al_fx_sub(d, int64_t{1}));
      } else {
        return al_cons(al_fx_sub(int64_t{1}, d), al_fx_sub(d, int64_t{1}));
      }
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "l.shl") &&
    (na == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as))))) {
    const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
    const auto ia = xa_air_r2_op_iv(al_nth(int64_t{0}, as), rng_m);
    if (al_truthy(xa_air_r2_iv_bnd_p(ia)) &&
      (k >= int64_t{1}) &&
      (k <= int64_t{10}) &&
      (al_head(ia) >= int64_t{-100000000000LL}) &&
      (al_tail(ia) <= int64_t{100000000000LL})) {
      return xa_air_r2_mk_iv(al_shl(al_head(ia), k), al_shl(al_tail(ia), k));
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "l.sar") &&
    (na == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as))))) {
    const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
    const auto ia = xa_air_r2_op_iv(al_nth(int64_t{0}, as), rng_m);
    if (al_truthy(xa_air_r2_iv_bnd_p(ia)) && (k >= int64_t{1}) && (k <= int64_t{30})) {
      return al_cons(xa_air_dp_sar_exact(al_head(ia), k), xa_air_dp_sar_exact(al_tail(ia), k));
    } else if ((k >= int64_t{33}) && (k <= int64_t{62})) {
      const auto h = al_shl(int64_t{1}, al_fx_sub(int64_t{63}, k));
      return al_cons(al_fx_sub(int64_t{0}, h), al_fx_sub(h, int64_t{1}));
    } else {
      return nullptr;
    }
  } else if ((al_equal(op, "l.add") || al_equal(op, "l.sub")) && (na == int64_t{2})) {
    const auto ia = xa_air_r2_op_iv(al_nth(int64_t{0}, as), rng_m);
    const auto ib = xa_air_r2_op_iv(al_nth(int64_t{1}, as), rng_m);
    if ((!al_truthy(xa_air_r2_iv_bnd_p(ia))) ||
      (!al_truthy(xa_air_r2_iv_bnd_p(ib))) ||
      (al_head(ia) < int64_t{-100000000000000LL}) ||
      (al_tail(ia) > int64_t{100000000000000LL}) ||
      (al_head(ib) < int64_t{-100000000000000LL}) ||
      (al_tail(ib) > int64_t{100000000000000LL})) {
      return nullptr;
    } else if (al_equal(op, "l.add")) {
      return xa_air_r2_mk_iv((al_head(ia) + al_head(ib)), (al_tail(ia) + al_tail(ib)));
    } else {
      return xa_air_r2_mk_iv((al_head(ia) - al_tail(ib)), (al_tail(ia) - al_head(ib)));
    }
  } else if (al_equal(op, "l.select") && (na == int64_t{3})) {
    const auto ia = xa_air_r2_op_iv(al_nth(int64_t{1}, as), rng_m);
    const auto ib = xa_air_r2_op_iv(al_nth(int64_t{2}, as), rng_m);
    if ((!al_truthy(xa_air_r2_iv_bnd_p(ia))) || (!al_truthy(xa_air_r2_iv_bnd_p(ib)))) {
      return nullptr;
    } else {
      return al_cons(al_if((al_head(ia) < al_head(ib)), [&]() { return al_head(ia); }, [&]() { return al_head(ib); }), al_if((al_tail(ia) > al_tail(ib)), [&]() { return al_tail(ia); }, [&]() { return al_tail(ib); }));
    }
  } else {
    return nullptr;
  }
}

/// Build canonical upper-bound key for `(l.ult x L)` when `L < 2^56` is guaranteed (`len-m` var or small const).
// local
[[nodiscard]] AlVal xa_air_r2_ult_key(auto lim, auto len_m) {
  if (al_eq(xa_air_v_op_tag(lim), al_sym("var")) && al_has(len_m, xa_air_v_op_arg1(lim))) {
    return al_cat("v:", xa_air_v_op_arg1(lim));
  } else if (al_eq(xa_air_v_op_tag(lim), al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(lim))) &&
    (xa_air_v_op_arg1(lim) > int64_t{0}) &&
    (xa_air_v_op_arg1(lim) < int64_t{72057594037927936LL})) {
    return al_cat("i:", al_str(xa_air_v_op_arg1(lim)));
  } else {
    return nullptr;
  }
}

/// Extract `(base . k)` for `v = (l.add base (i k))` with `0 <= k <= 64`, else `(v . 0)`.
// local
[[nodiscard]] AlVal xa_air_r2_base_off(auto v, auto def_m) {
  const auto ins = al_get(def_m, v);
  if ((!al_is_null(ins)) && al_equal(al_str(xa_air_inst_op(ins)), "l.add")) {
    const auto as = xa_air_inst_args(ins);
    if ((xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{0}) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{64})) {
      return al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
    } else {
      return al_cons(v, int64_t{0});
    }
  } else {
    return al_cons(v, int64_t{0});
  }
}

/// Record `(l.ult v L)` into `(rng-m ult-m win-m)`. Uses half-open `(0 . nil)` when `L` is var or `> 10^15`.
// local
[[nodiscard]] AlVal xa_air_r2_add_ult(auto v, auto lim, auto len_m, auto def_m, auto rng_m, auto ult_m, auto win_m) {
  const auto lk = xa_air_r2_ult_key(lim, len_m);
  if (al_is_null(lk)) {
    return al_list(rng_m, ult_m, win_m);
  } else {
    const auto k_hi = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(lim), al_sym("imm-i"))) {
        const auto kv = xa_air_v_op_arg1(lim);
        if (kv <= int64_t{1000000000000000LL}) {
          return al_fx_sub(kv, int64_t{1});
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }();
    const auto iv1 = xa_air_r2_iv_inter(al_get(rng_m, v), al_cons(int64_t{0}, k_hi));
    const auto rm1 = al_if(al_is_null(iv1), [&]() { return rng_m; }, [&]() { return al_put(rng_m, v, iv1); });
    const auto um1 = al_put(ult_m, al_cat(v, ":", lk), true);
    const auto bo = xa_air_r2_base_off(v, def_m);
    const auto wk = al_cat(al_head(bo), ":", lk);
    const auto dk = al_tail(bo);
    const auto old = al_get(win_m, wk);
    const auto wm1 = [&]() -> AlVal {
      if (al_is_null(old)) {
        return al_put(win_m, wk, al_cons(dk, dk));
      } else {
        return al_put(win_m, wk, al_cons(al_if((dk < al_head(old)), [&]() { return dk; }, [&]() { return al_head(old); }), al_if((dk > al_tail(old)), [&]() { return dk; }, [&]() { return al_tail(old); })));
      }
    }();
    return al_list(rm1, um1, wm1);
  }
}

/// Refine `(rng-m ult-m win-m)` across a single-predecessor conditional branch edge `p -> b` using exact half-open intervals.
// local
[[nodiscard]] AlVal xa_air_r2_refine_edge(auto pblk, auto bname, auto len_m, auto def_m, auto st) {
  const auto rm = al_nth(int64_t{0}, st);
  const auto um = al_nth(int64_t{1}, st);
  const auto wm = al_nth(int64_t{2}, st);
  const auto tm = xa_air_blk_term(pblk);
  if (al_is_null(tm) || (!(al_equal(al_str(xa_air_term_op(tm)), "br")))) {
    return st;
  } else {
    const auto tas = xa_air_term_args(tm);
    if ((xa_list_len(tas) < int64_t{3}) ||
      (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")))) ||
      (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")))) ||
      (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref"))))) {
      return st;
    } else {
      const auto tnm = al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas)));
      const auto fnm = al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas)));
      if (al_equal(tnm, fnm)) {
        return st;
      } else {
        const auto is_t = al_equal(tnm, bname);
        const auto is_f = al_equal(fnm, bname);
        const auto cins = al_if((al_truthy(is_t) || al_truthy(is_f)), [&]() { return al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, tas))); }, [&]() { return nullptr; });
        const auto cop = al_if(al_is_null(cins), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(cins)); });
        const auto cas = al_if(al_is_null(cins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(cins); });
        if (!(xa_list_len(cas) == int64_t{2})) {
          return st;
        } else if (al_truthy(is_t) &&
          al_equal(cop, "l.ult") &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var"))) {
          return xa_air_r2_add_ult(
            xa_air_v_op_arg1(al_nth(int64_t{0}, cas)),
            al_nth(int64_t{1}, cas),
            len_m,
            def_m,
            rm,
            um,
            wm
          );
        } else if (al_truthy(is_f) &&
          al_equal(cop, "l.ult") &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var"))) {
          const auto vx = xa_air_v_op_arg1(al_nth(int64_t{0}, cas));
          const auto lim = al_nth(int64_t{1}, cas);
          const auto ivx = al_get(rm, vx);
          const auto lk = xa_air_r2_ult_key(lim, len_m);
          if ((!al_is_null(lk)) &&
            (!al_is_null(ivx)) &&
            (!al_is_null(al_head(ivx))) &&
            (al_head(ivx) >= int64_t{0})) {
            const auto um1 = al_put(um, al_cat("ge:", al_cat(vx, al_cat(":", lk))), true);
            const auto rm1 = [&]() -> AlVal {
              if (al_eq(xa_air_v_op_tag(lim), al_sym("imm-i"))) {
                const auto ni = xa_air_r2_iv_inter(ivx, al_cons(xa_air_v_op_arg1(lim), nullptr));
                if (al_is_null(ni)) {
                  return rm;
                } else {
                  return al_put(rm, vx, ni);
                }
              } else {
                return rm;
              }
            }();
            return al_list(rm1, um1, wm);
          } else {
            return st;
          }
        } else if (al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, cas)))) &&
          (xa_air_v_op_arg1(al_nth(int64_t{1}, cas)) >= int64_t{-100000000000000LL}) &&
          (xa_air_v_op_arg1(al_nth(int64_t{1}, cas)) <= int64_t{100000000000000LL})) {
          const auto x = xa_air_v_op_arg1(al_nth(int64_t{0}, cas));
          const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, cas));
          const auto eff = [&]() -> AlVal {
            if ((al_truthy(is_t) && al_equal(cop, "l.ge")) || (al_truthy(is_f) && al_equal(cop, "l.lt"))) {
              return al_cons(k, nullptr);
            } else if ((al_truthy(is_t) && al_equal(cop, "l.gt")) || (al_truthy(is_f) && al_equal(cop, "l.le"))) {
              return al_cons((k + int64_t{1}), nullptr);
            } else if ((al_truthy(is_t) && al_equal(cop, "l.le")) || (al_truthy(is_f) && al_equal(cop, "l.gt"))) {
              return al_cons(nullptr, k);
            } else if ((al_truthy(is_t) && al_equal(cop, "l.lt")) || (al_truthy(is_f) && al_equal(cop, "l.ge"))) {
              return al_cons(nullptr, (k - int64_t{1}));
            } else {
              return nullptr;
            }
          }();
          const auto ni = al_if(al_is_null(eff), [&]() { return nullptr; }, [&]() { return xa_air_r2_iv_inter(al_get(rm, x), eff); });
          if (al_is_null(ni)) {
            return st;
          } else {
            return al_list(al_put(rm, x, ni), um, wm);
          }
        } else {
          return st;
        }
      }
    }
  }
}

/// Evaluate a `b1` comparison under `(rm um wm)` with half-open `nil` endpoints; returns `1`, `0`, or `-1` (unknown).
// local
[[nodiscard]] int64_t xa_air_r2_eval_cmp(auto op, auto as, auto rm, auto um, auto wm, auto len_m, auto def_m) {
  if (!(xa_list_len(as) == int64_t{2})) {
    return int64_t{-1};
  } else {
    const auto a = al_nth(int64_t{0}, as);
    const auto b = al_nth(int64_t{1}, as);
    if (al_equal(op, "l.ult")) {
      const auto ia = xa_air_r2_op_iv(a, rm);
      const auto lk = xa_air_r2_ult_key(b, len_m);
      if (al_truthy(xa_air_r2_iv_bnd_p(ia)) &&
        al_eq(xa_air_v_op_tag(b), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(b))) &&
        (xa_air_v_op_arg1(b) > int64_t{0}) &&
        (al_head(ia) >= int64_t{0}) &&
        (al_tail(ia) < xa_air_v_op_arg1(b))) {
        return int64_t{1};
      } else if ((!al_is_null(lk)) && al_eq(xa_air_v_op_tag(a), al_sym("var"))) {
        const auto vx = xa_air_v_op_arg1(a);
        if (al_has(um, al_cat(vx, ":", lk))) {
          return int64_t{1};
        } else {
          const auto ai = al_get(def_m, vx);
          const auto ge_false = al_and(
            (!al_is_null(ai)),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_str(xa_air_inst_op(ai)), "l.add"),
                [&]() -> AlVal {
                  return al_and(
                    (xa_list_len(xa_air_inst_args(ai)) == int64_t{2}),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto x0 = al_nth(int64_t{0}, xa_air_inst_args(ai));
                        const auto x1 = al_nth(int64_t{1}, xa_air_inst_args(ai));
                        return ((al_equal(x1, b) &&
                            al_eq(xa_air_v_op_tag(x0), al_sym("var")) &&
                            al_has(um, al_cat("ge:", al_cat(xa_air_v_op_arg1(x0), al_cat(":", lk))))) ||
                          (al_equal(x0, b) &&
                            al_eq(xa_air_v_op_tag(x1), al_sym("var")) &&
                            al_has(um, al_cat("ge:", al_cat(xa_air_v_op_arg1(x1), al_cat(":", lk))))));
                      }();
                    }
                  );
                }
              );
            }
          );
          if (al_truthy(ge_false)) {
            return int64_t{0};
          } else {
            const auto bo = xa_air_r2_base_off(vx, def_m);
            const auto w = al_get(wm, al_cat(al_head(bo), ":", lk));
            if ((!al_is_null(w)) &&
              (al_head(w) == int64_t{0}) &&
              (al_tail(bo) >= int64_t{0}) &&
              (al_tail(bo) <= al_tail(w))) {
              return int64_t{1};
            } else {
              return int64_t{-1};
            }
          }
        }
      } else {
        return int64_t{-1};
      }
    } else if (al_equal(op, "l.lt") ||
      al_equal(op, "l.le") ||
      al_equal(op, "l.gt") ||
      al_equal(op, "l.ge")) {
      const auto ia = xa_air_r2_op_iv(a, rm);
      const auto ib = xa_air_r2_op_iv(b, rm);
      if (al_is_null(ia) || al_is_null(ib)) {
        return int64_t{-1};
      } else {
        const auto l0 = al_head(ia);
        const auto h0 = al_tail(ia);
        const auto l1 = al_head(ib);
        const auto h1 = al_tail(ib);
        if (al_equal(op, "l.lt")) {
          if ((!al_is_null(h0)) && (!al_is_null(l1)) && (h0 < l1)) {
            return int64_t{1};
          } else if ((!al_is_null(l0)) && (!al_is_null(h1)) && (l0 >= h1)) {
            return int64_t{0};
          } else {
            return int64_t{-1};
          }
        } else if (al_equal(op, "l.le")) {
          if ((!al_is_null(h0)) && (!al_is_null(l1)) && (h0 <= l1)) {
            return int64_t{1};
          } else if ((!al_is_null(l0)) && (!al_is_null(h1)) && (l0 > h1)) {
            return int64_t{0};
          } else {
            return int64_t{-1};
          }
        } else if (al_equal(op, "l.gt")) {
          if ((!al_is_null(l0)) && (!al_is_null(h1)) && (l0 > h1)) {
            return int64_t{1};
          } else if ((!al_is_null(h0)) && (!al_is_null(l1)) && (h0 <= l1)) {
            return int64_t{0};
          } else {
            return int64_t{-1};
          }
        } else {
          if ((!al_is_null(l0)) && (!al_is_null(h1)) && (l0 >= h1)) {
            return int64_t{1};
          } else if ((!al_is_null(h0)) && (!al_is_null(l1)) && (h0 < l1)) {
            return int64_t{0};
          } else {
            return int64_t{-1};
          }
        }
      }
    } else {
      return int64_t{-1};
    }
  }
}

/// Rewrite instructions of one block under `(rm um wm)`, updating `rm` with freshly defined intervals.
// local
[[nodiscard]] AlVal xa_air_r2_dom_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto rm, auto um, auto wm, auto len_m, auto def_m, auto vt, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }),
      rm,
      chg
    );
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto one = (al_is_pair(ds) && al_is_null(al_tail(ds)));
    const auto dty = al_if(al_truthy(one), [&]() { return al_str(xa_air_v_dst_type(al_head(ds))); }, [&]() { return ""; });
    const auto ev = al_if((al_truthy(one) && al_equal(dty, "b1")), [&]() { return xa_air_r2_eval_cmp(op, as, rm, um, wm, len_m, def_m); }, [&]() { return int64_t{-1}; });
    if (ev >= int64_t{0}) {
      const auto nins = xa_air_mk_inst(
        ds,
        "l.eq",
        al_if((ev == int64_t{1}), [&]() { return al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{0})); }, [&]() { return al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{1})); }),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      return xa_air_r2_dom_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        rm,
        um,
        wm,
        len_m,
        def_m,
        vt,
        al_cons(nins, acc),
        true
      );
    } else {
      const auto iv = al_if((al_truthy(one) && al_equal(dty, "i64")), [&]() { return xa_air_r2_inst_iv(op, as, rm, vt); }, [&]() { return nullptr; });
      const auto rm1 = al_if(al_is_null(iv), [&]() { return rm; }, [&]() { return al_put(rm, xa_air_v_dst_name(al_head(ds)), iv); });
      return xa_air_r2_dom_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        rm1,
        um,
        wm,
        len_m,
        def_m,
        vt,
        al_cons(ins, acc),
        chg
      );
    }
  }
}

/// Multi-predecessor `l.ult` parameter intersection (covers Python-style negative-index wrap joins `els_1 + lb_3 -> lb_2(p0)`):
/// if `b` has 1 `i64` param `p0`, is not a loop-header/handler, and EVERY incoming edge `p -> b` comes from the true branch
/// of `(br (l.ult a_j L) (blk-ref b (a_j)) _)` with the exact same upper bound `L` (`len-m` or small const), then `p0 <u L`!
// local
[[nodiscard]] AlVal xa_air_r2_edge_ult_lim(auto pblk, auto bnm, auto def_m, auto len_m) {
  const auto tm = xa_air_blk_term(pblk);
  if (al_is_null(tm) || (!(al_equal(al_str(xa_air_term_op(tm)), "br")))) {
    return nullptr;
  } else {
    const auto tas = xa_air_term_args(tm);
    if ((xa_list_len(tas) < int64_t{3}) ||
      (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")))) ||
      (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")))) ||
      (!(al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))), bnm))) ||
      (al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))), bnm))) {
      return nullptr;
    } else {
      const auto eargs = al_nth(int64_t{2}, al_nth(int64_t{1}, tas));
      const auto ci = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, tas)));
      const auto cas = al_if(((!al_is_null(ci)) && al_equal(al_str(xa_air_inst_op(ci)), "l.ult")), [&]() { return xa_air_inst_args(ci); }, [&]() { return nullptr; });
      if (al_is_pair(eargs) &&
        al_is_null(al_tail(eargs)) &&
        (xa_list_len(cas) == int64_t{2}) &&
        al_equal(al_head(eargs), al_nth(int64_t{0}, cas)) &&
        (!(al_is_null(xa_air_r2_ult_key(al_nth(int64_t{1}, cas), len_m))))) {
        return al_nth(int64_t{1}, cas);
      } else {
        return nullptr;
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2_all_preds_ult(auto ps, auto blocks, auto bnm, auto def_m, auto len_m, auto lim) {
  if (al_is_null(ps)) {
    return lim;
  } else {
    const auto l1 = xa_air_r2_edge_ult_lim(al_vec_ref(blocks, al_head(ps)), bnm, def_m, len_m);
    if (al_is_null(l1)) {
      return nullptr;
    } else if (al_is_null(lim)) {
      return xa_air_r2_all_preds_ult(al_tail(ps), blocks, bnm, def_m, len_m, l1);
    } else if (al_equal(l1, lim)) {
      return xa_air_r2_all_preds_ult(al_tail(ps), blocks, bnm, def_m, len_m, lim);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2_refine_multi(auto blk, int64_t b, auto blocks, auto preds_m, auto def_m, auto len_m, auto st) {
  const auto bps = xa_air_blk_params(blk);
  const auto ps = al_get(preds_m, b);
  if (al_is_null(ps) ||
    (!al_is_pair(bps)) ||
    al_is_pair(al_tail(bps)) ||
    (!(al_equal(al_str(xa_air_v_param_type(al_head(bps))), "i64"))) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "loop-header"))) {
    return st;
  } else {
    const auto lim = xa_air_r2_all_preds_ult(ps, blocks, al_str(xa_air_blk_name(blk)), def_m, len_m, nullptr);
    if (al_is_null(lim)) {
      return st;
    } else {
      return xa_air_r2_add_ult(
        xa_air_v_param_name(al_head(bps)),
        lim,
        len_m,
        def_m,
        al_nth(int64_t{0}, st),
        al_nth(int64_t{1}, st),
        al_nth(int64_t{2}, st)
      );
    }
  }
}

/// RPO dominator walk for post-PTW bounds-check & interval folding (resets on handlers & instruction-edge targets).
// local
[[nodiscard]] AlVal xa_air_r2_dom_walk(auto rpo, auto blocks, auto idom, auto pred_cnt, auto preds_m, auto inst_tgts, auto len_m, auto def_m, auto vt, auto ex_m, auto edits, auto chg) {
  if (al_is_null(rpo)) {
    return al_cons(edits, chg);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto is_h = al_or(
      xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"),
      [&]() -> AlVal {
        return al_has(inst_tgts, al_str(xa_air_blk_name(blk)));
      }
    );
    const auto pid = al_if(((b == int64_t{0}) || al_truthy(is_h)), [&]() { return nullptr; }, [&]() { return al_get(idom, b); });
    const auto pst = [&]() -> AlVal {
      if (al_is_null(pid)) {
        return al_list(AlMap{}, AlMap{}, AlMap{});
      } else {
        const auto s = al_get(ex_m, pid);
        if (al_is_null(s)) {
          return al_list(AlMap{}, AlMap{}, AlMap{});
        } else {
          return s;
        }
      }
    }();
    const auto st0 = [&]() -> AlVal {
      if ((!al_is_null(pid)) && al_equal(al_get(pred_cnt, b), int64_t{1})) {
        return xa_air_r2_refine_edge(
          al_vec_ref(blocks, pid),
          al_str(xa_air_blk_name(blk)),
          len_m,
          def_m,
          pst
        );
      } else if ((!al_is_null(pid)) && (!al_truthy(is_h))) {
        return xa_air_r2_refine_multi(blk, b, blocks, preds_m, def_m, len_m, pst);
      } else {
        return pst;
      }
    }();
    const auto insts = xa_air_blk_insts(blk);
    const auto ir = xa_air_r2_dom_insts(
      insts,
      int64_t{0},
      al_len(insts),
      al_nth(int64_t{0}, st0),
      al_nth(int64_t{1}, st0),
      al_nth(int64_t{2}, st0),
      len_m,
      def_m,
      vt,
      nullptr,
      nullptr
    );
    const auto ed1 = [&]() -> AlVal {
      if (al_truthy(al_nth(int64_t{2}, ir))) {
        return al_put(edits, b, xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_nth(int64_t{0}, ir),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        ));
      } else {
        return edits;
      }
    }();
    const auto ex1 = al_put(ex_m, b, al_list(al_nth(int64_t{1}, ir), al_nth(int64_t{1}, st0), al_nth(int64_t{2}, st0)));
    return xa_air_r2_dom_walk(
      al_tail(rpo),
      blocks,
      idom,
      pred_cnt,
      preds_m,
      inst_tgts,
      len_m,
      def_m,
      vt,
      ex1,
      ed1,
      al_or(chg, [&]() -> AlVal { return al_nth(int64_t{2}, ir); })
    );
  }
}

/// Public entry R2-B1: Post-PTW dominator BCE + multi-pred wrap-join BCE + window-interior BCE + s32/non-neg interval folding.
[[nodiscard]] AlVal xa_air_opt_r2_post_dom_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    if (nb < int64_t{2}) {
      return fn;
    } else {
      const auto blkidx = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto pri = xa_air_opt_blks_pri(blocks, blkidx);
      const auto len_m = xa_air_bp_objlen_def_blk(blocks, int64_t{0}, nb, vt, AlMap{});
      const auto sc = xa_air_r1_scan_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{});
      const auto pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, int64_t{0}, nb, blkidx, AlMap{});
      const auto preds_m = xa_air_r2u_preds(blocks, int64_t{0}, nb, blkidx, AlMap{});
      const auto inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
      const auto wr = xa_air_r2_dom_walk(
        al_nth(int64_t{1}, pri),
        blocks,
        al_nth(int64_t{2}, pri),
        pred_cnt,
        preds_m,
        inst_tgts,
        len_m,
        al_nth(int64_t{0}, sc),
        vt,
        AlMap{},
        AlMap{},
        nullptr
      );
      if (!al_truthy(al_tail(wr))) {
        return fn;
      } else {
        const auto nblks = xa_air_r2_apply_edits(blocks, int64_t{0}, nb, al_head(wr), nullptr);
        return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, nblks));
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_r2_apply_edits(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto edits, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_r2_apply_edits(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      edits,
      al_cons(al_if(al_has(edits, b), [&]() { return al_get(edits, b); }, [&]() { return al_vec_ref(blocks, b); }), acc)
    );
  }
}

/// R2-B2: Hoist metadata-free constant `(l.trunc (type i8|i16|i32) (imm-i K))` from single-preheader loop bodies into preheader.
// local
[[nodiscard]] AlVal xa_air_r2_ch_strip(std::vector<AlVal> insts, int64_t i, int64_t n, auto kept, auto hoisted) {
  if (i >= n) {
    return al_cons(xa_air_list_to_vec(al_reverse(kept)), al_reverse(hoisted));
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dty = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return al_str(xa_air_v_dst_type(al_head(ds))); }, [&]() { return ""; });
    if (al_equal(al_str(xa_air_inst_op(ins)), "l.trunc") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      (al_equal(dty, "i8") || al_equal(dty, "i16") || al_equal(dty, "i32")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
      return xa_air_r2_ch_strip(insts, al_fx_add(i, int64_t{1}), n, kept, al_cons(ins, hoisted));
    } else {
      return xa_air_r2_ch_strip(insts, al_fx_add(i, int64_t{1}), n, al_cons(ins, kept), hoisted);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2_ch_scan(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto idom, auto pre_m, auto edits, auto app_m, auto chg) {
  if (b >= nb) {
    return al_list(edits, app_m, chg);
  } else {
    const auto pid = al_get(idom, b);
    const auto pre = al_if(al_is_null(pid), [&]() { return nullptr; }, [&]() { return al_get(pre_m, pid); });
    if (al_is_null(pre)) {
      return xa_air_r2_ch_scan(blocks, al_fx_add(b, int64_t{1}), nb, idom, pre_m, edits, app_m, chg);
    } else {
      const auto blk = al_vec_ref(blocks, b);
      const auto r = xa_air_r2_ch_strip(
        xa_air_blk_insts(blk),
        int64_t{0},
        al_len(xa_air_blk_insts(blk)),
        nullptr,
        nullptr
      );
      if (al_is_null(al_tail(r))) {
        return xa_air_r2_ch_scan(blocks, al_fx_add(b, int64_t{1}), nb, idom, pre_m, edits, app_m, chg);
      } else {
        const auto nbk = xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_head(r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        );
        return xa_air_r2_ch_scan(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          idom,
          pre_m,
          al_put(edits, b, nbk),
          al_put(app_m, pre, xa_append_fast(al_get(app_m, pre), al_tail(r))),
          true
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2_ch_pre_map(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto idom, auto inst_tgts, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto bn = al_str(xa_air_blk_name(blk));
    const auto ok = al_and(
      (b > int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "loop-header"),
          [&]() -> AlVal {
            return ((!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) &&
              (!(al_has(inst_tgts, bn))));
          }
        );
      }
    );
    const auto pb = al_if(al_truthy(ok), [&]() { return al_get(idom, b); }, [&]() { return nullptr; });
    const auto ptm = al_if(al_is_null(pb), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(al_vec_ref(blocks, pb)); });
    const auto p_ok = ((!al_is_null(ptm)) &&
      al_equal(al_str(xa_air_term_op(ptm)), "jump") &&
      al_is_pair(xa_air_term_args(ptm)) &&
      al_equal(al_str(xa_air_v_op_arg1(al_head(xa_air_term_args(ptm)))), bn));
    return xa_air_r2_ch_pre_map(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      idom,
      inst_tgts,
      al_if(al_truthy(p_ok), [&]() { return al_put(m, b, pb); }, [&]() { return m; })
    );
  }
}

[[nodiscard]] AlVal xa_air_opt_r2_const_hoist_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    if (nb < int64_t{3}) {
      return fn;
    } else {
      const auto blkidx = xa_air_fn_blkidx(fn);
      const auto idom = al_nth(int64_t{2}, xa_air_opt_blks_pri(blocks, blkidx));
      const auto pre_m = xa_air_r2_ch_pre_map(
        blocks,
        int64_t{1},
        nb,
        idom,
        xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{}),
        AlMap{}
      );
      if (al_len(pre_m) == int64_t{0}) {
        return fn;
      } else {
        const auto r = xa_air_r2_ch_scan(blocks, int64_t{1}, nb, idom, pre_m, AlMap{}, AlMap{}, nullptr);
        if (!(al_truthy(al_nth(int64_t{2}, r)))) {
          return fn;
        } else {
          return xa_air_opt_rebuild_fn(
            fn,
            xa_air_r2_ch_apply(
              blocks,
              int64_t{0},
              nb,
              al_nth(int64_t{0}, r),
              al_nth(int64_t{1}, r),
              nullptr
            )
          );
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2_ch_apply(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto edits, auto app_m, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto b0 = al_if(al_has(edits, b), [&]() { return al_get(edits, b); }, [&]() { return al_vec_ref(blocks, b); });
    const auto ex = al_get(app_m, b);
    const auto b1 = [&]() -> AlVal {
      if (al_is_null(ex)) {
        return b0;
      } else {
        return xa_air_mk_blk(
          b,
          xa_air_blk_name(b0),
          xa_air_blk_params(b0),
          xa_air_list_to_vec(
            xa_append_fast(
              al_reverse(xa_air_opt_gvn_prefix(
                xa_air_blk_insts(b0),
                int64_t{0},
                al_len(xa_air_blk_insts(b0)),
                nullptr
              )),
              ex
            )
          ),
          xa_air_blk_term(b0),
          xa_air_blk_attrs(b0)
        );
      }
    }();
    return xa_air_r2_ch_apply(blocks, al_fx_add(b, int64_t{1}), nb, edits, app_m, al_cons(b1, acc));
  }
}

