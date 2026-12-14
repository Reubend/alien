// [Alien pure view (cpp) | 221 fns, 0 structs | 0 effectful]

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
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
inline std::string al_bytes_u64(int64_t) { return std::string(8, '\0'); }
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_qs_fix_ir(auto a0);
[[nodiscard]] AlVal xa_air_m4b_init_program_core(auto qmod0, auto rquos, auto top_fn, auto sst, auto pre_ir);
[[nodiscard]] AlVal xa_air_m4b_export_p(auto cmod, auto nm);
[[nodiscard]] AlVal xa_air_m4b_union_keys(auto ks, auto acc);
[[nodiscard]] AlVal xa_air_m4b_inline_private(auto names, auto locals, auto exports, auto acc);
[[nodiscard]] AlVal xa_air_m4b_inline_data_ok_p(auto args, auto kinds);
[[nodiscard]] AlVal xa_air_m4b_inline_call_facts(auto sig, auto nrets, auto tret);
[[nodiscard]] AlVal xa_air_m4b_inline_results(auto rets, auto used, auto next, auto acc);
[[nodiscard]] AlVal xa_air_m4b_inline_result_ops(auto dsts, auto acc);
[[nodiscard]] AlVal xa_air_m4b_inline_capfree_p(auto fn, auto fmap);
[[nodiscard]] AlVal xa_air_m4b_inline_clones(auto blks, auto i, auto n, auto acc);
[[nodiscard]] AlVal xa_air_m4b_inline_post_params(auto dsts, auto facts, auto acc);
[[nodiscard]] AlVal xa_air_m4b_inline_air_fns(auto fns, auto candidates, auto thin, auto acc);
[[nodiscard]] AlVal xa_air_m4b_mj_mem_p(auto x, auto xs);
[[nodiscard]] AlVal xa_air_m4b_merge_jumps(auto fn);
[[nodiscard]] AlVal xa_air_lpt_assign_u(auto witems, std::vector<int64_t> loads, AlMap bmap, int64_t k);
[[nodiscard]] AlVal xa_air_mk_lower_tasks(auto chunks, auto idx, auto sigs, auto top_fn, auto pure_clo, auto acc);
[[nodiscard]] AlVal xa_air_m4b_f64_clean(auto fn, auto kinds);
[[nodiscard]] AlVal xa_air_m4b_rmv_del_tgts(auto tgts, auto specs);
[[nodiscard]] AlVal xa_air_m4b_o1_chunk_opt(auto hfuncs, auto o1_ctx, auto data_kinds);
[[nodiscard]] AlVal xa_air_m4b_scan_sexp_bclos(auto stk, auto tbl, auto seen, auto acc);
[[nodiscard]] AlVal xa_air_m4b_collect_blks_bclos(auto blks, auto nb, auto tbl, auto seen, auto acc);
[[nodiscard]] AlVal xa_air_m4b_hrel_meta_push(auto fn, auto kd_ctx, auto meta);
[[nodiscard]] AlVal xa_air_m4b_opt_l_fn_post_ro(auto fn, auto ro_fns);
[[nodiscard]] AlVal xa_air_m4b_opt_l_fn(auto fn0);

/// Smallest cons-cell count shipped as a global-DAG static image; 16 packs medium quoted lists off the startup heap.
[[nodiscard]] AlVal xa_qs_min_cells() {
  return int64_t{16};
}

/// Whether the global static quote DAG totals 64Ki+ cells, the compiler-sized case `xa-qs-prefault-ir` serves.
[[nodiscard]] AlVal xa_qs_prefault_p(auto ncells) {
  return (ncells >= int64_t{65536});
}

/// Direct-spine cons-cell counter for static quote eligibility: walks `x` with work stack `stk`, returning total cons
/// cells or -1 at the first vector/map/other non-encodable value without pushing nil/atom tails onto `stk`.
// local
[[nodiscard]] int64_t xa_qs_cells_walk(auto x, auto stk, int64_t n) {
  if (al_is_pair(x)) {
    const auto hd = al_head(x);
    const auto tl = al_tail(x);
    if (al_truthy(xa_qs_marker_p(hd))) {
      return int64_t{-1};
    } else if (al_is_pair(hd)) {
      if (al_is_pair(tl)) {
        return xa_qs_cells_walk(hd, al_cons(tl, stk), al_fx_add(n, int64_t{1}));
      } else if (al_is_null(tl) || al_is_int(tl) || al_is_f64(tl) || al_is_str(tl) || al_is_sym(tl)) {
        return xa_qs_cells_walk(hd, stk, al_fx_add(n, int64_t{1}));
      } else {
        return int64_t{-1};
      }
    } else if (al_is_null(hd) || al_is_int(hd) || al_is_f64(hd) || al_is_str(hd) || al_is_sym(hd)) {
      if (al_is_pair(tl)) {
        return xa_qs_cells_walk(tl, stk, al_fx_add(n, int64_t{1}));
      } else if (al_is_null(tl) || al_is_int(tl) || al_is_f64(tl) || al_is_str(tl) || al_is_sym(tl)) {
        if (al_is_null(stk)) {
          return al_fx_add(n, int64_t{1});
        } else {
          return xa_qs_cells_walk(al_head(stk), al_tail(stk), al_fx_add(n, int64_t{1}));
        }
      } else {
        return int64_t{-1};
      }
    } else {
      return int64_t{-1};
    }
  } else if (al_is_null(x) || al_is_int(x) || al_is_f64(x) || al_is_str(x) || al_is_sym(x)) {
    if (al_is_null(stk)) {
      return n;
    } else {
      return xa_qs_cells_walk(al_head(stk), al_tail(stk), n);
    }
  } else {
    return int64_t{-1};
  }
}

/// Count the cons cells of the quoted data on the work stack `stk` while every atom has a static encoding (nil,
/// numbers, strings, symbols); -1 at the first vector or map literal or other value.
[[nodiscard]] AlVal xa_qs_cells_loop(auto stk, auto n) {
  if (al_is_null(stk)) {
    return n;
  } else {
    return xa_qs_cells_walk(al_head(stk), al_tail(stk), al_narrow<int64_t>(n));
  }
}

/// True when quoted datum `qv` ships as a lazily unpacked static image: an encodable pair of at least
/// `xa-qs-min-cells` cells.
[[nodiscard]] AlVal xa_qs_static_p(auto qv) {
  return (al_is_pair(qv) && (xa_qs_cells_loop(al_list(qv), int64_t{0}) >= xa_qs_min_cells()));
}

/// Static quote slot labels added to the quote list `qs` in front of the pre-compile list `old`.
[[nodiscard]] AlVal xa_qs_new_lbls(auto qs, auto old, auto mod, auto acc) {
  if (al_is_null(qs) || al_eq(qs, old)) {
    return acc;
  } else {
    const auto ent = al_head(qs);
    return xa_qs_new_lbls(
      al_tail(qs),
      old,
      mod,
      al_if(al_truthy(xa_qs_static_p(al_tail(ent))), [&]() { return al_cons(xa_obj_sym("xq_", al_head(ent), mod), acc); }, [&]() { return acc; })
    );
  }
}

/// True when slot label `s` appears in `lbls`.
[[nodiscard]] AlVal xa_qs_lbl_in_p(auto s, auto lbls) {
  if (al_is_null(lbls)) {
    return nullptr;
  } else if (al_equal(s, al_head(lbls))) {
    return true;
  } else {
    return xa_qs_lbl_in_p(s, al_tail(lbls));
  }
}

/// True when an instruction's operand list `ops` references any static quote slot in `lbls`.
[[nodiscard]] AlVal xa_qs_ins_has_p(auto ops, auto lbls) {
  if (!al_is_pair(ops)) {
    return nullptr;
  } else if (al_is_str(al_head(ops)) && al_truthy(xa_qs_lbl_in_p(al_head(ops), lbls))) {
    return true;
  } else {
    return xa_qs_ins_has_p(al_tail(ops), lbls);
  }
}

/// Rewrite one function's final IR so every instruction touching a static quote slot first runs `call xa_qs_chk`,
/// which leaves the flags and all registers intact.
[[nodiscard]] AlVal xa_qs_rewrite_ir(auto ir, auto lbls, auto acc) {
  if (al_is_null(ir)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(ir);
    const auto hit = al_and(al_is_pair(ins), [&]() -> AlVal { return xa_qs_ins_has_p(al_tail(ins), lbls); });
    return xa_qs_rewrite_ir(
      al_tail(ir),
      lbls,
      al_cons(ins, al_if(al_truthy(hit), [&]() { return al_cons(al_list(int64_t{9}, "xa_qs_chk"), acc); }, [&]() { return acc; }))
    );
  }
}

/// Resolve non-pair, non-nil, non-small-fixnum atom `x` to `(list lbl tag qmod1 wide-m1 wide-rev1 nwide1)` for `xa-qs-hc-u`.
// local
[[nodiscard]] AlVal xa_qs_atom_info(auto x, auto qmod, auto wide_m, auto wide_rev, auto nwide) {
  if (al_is_f64(x)) {
    const auto pr = xa_cmod_add_quote(x, qmod);
    return al_list(
      xa_obj_sym("xq_", al_head(pr), al_tail(pr)),
      int64_t{2},
      al_tail(pr),
      wide_m,
      wide_rev,
      nwide
    );
  } else if (al_is_int(x)) {
    if (al_truthy(xa_fixnum_fits(x))) {
      const auto hit = al_get(wide_m, x);
      if (!al_is_null(hit)) {
        return al_list(hit, int64_t{2}, qmod, wide_m, wide_rev, nwide);
      } else {
        const auto lbl = xa_obj_sym("xqw_", nwide, qmod);
        return al_list(
          lbl,
          int64_t{2},
          qmod,
          al_put(wide_m, x, lbl),
          al_cons(al_cons(lbl, (x * int64_t{8})), wide_rev),
          al_fx_add(nwide, int64_t{1})
        );
      }
    } else {
      const auto pr = xa_cmod_intern_big(al_str(x), qmod);
      return al_list(
        xa_obj_sym("xbig_", al_head(pr), al_tail(pr)),
        int64_t{2},
        al_tail(pr),
        wide_m,
        wide_rev,
        nwide
      );
    }
  } else if (al_is_str(x)) {
    if (al_len(x) == int64_t{0}) {
      return al_list("rt_val_empty_str", int64_t{2}, qmod, wide_m, wide_rev, nwide);
    } else {
      const auto pr = xa_cmod_intern_str(x, qmod);
      return al_list(
        xa_obj_sym("xstr_", al_head(pr), al_tail(pr)),
        int64_t{4},
        al_tail(pr),
        wide_m,
        wide_rev,
        nwide
      );
    }
  } else {
    const auto low = al_string_downcase(al_str(x));
    if (al_equal(low, "t")) {
      return al_list("rt_val_t", int64_t{2}, qmod, wide_m, wide_rev, nwide);
    } else {
      const auto pr = xa_cmod_intern_sym(low, qmod);
      return al_list(
        xa_obj_sym("xsym_", al_head(pr), al_tail(pr)),
        int64_t{2},
        al_tail(pr),
        wide_m,
        wide_rev,
        nwide
      );
    }
  }
}

/// Little-endian 8-byte image word for wide fixnum `w` (may exceed fixnum range, split into two 32-bit halves).
[[nodiscard]] AlVal xa_qs_word_bytes(auto w) {
  if ((w >= int64_t{-1152921504606846976LL}) && (w <= int64_t{1152921504606846975LL})) {
    return al_bytes_u64(w);
  } else {
    const auto lo = al_mod(w, int64_t{4294967296LL});
    const auto hi = al_mod(al_div((w - lo), int64_t{4294967296LL}), int64_t{4294967296LL});
    return al_bytes_concat(al_list(al_bytes_u32(lo), al_bytes_u32(hi)));
  }
}

/// Append packed 8-byte little-endian `[car-w LE32][cdr-w LE32]` onto reversed chunk list `acc`.
// local
[[nodiscard]] AlVal xa_qs_push_cell(auto car_w, auto cdr_w, auto acc) {
  if (cdr_w < int64_t{268435456}) {
    return al_cons(al_bytes_u64((car_w | al_shl(cdr_w, int64_t{32}))), acc);
  } else {
    return al_cons(al_bytes_u32(cdr_w), al_cons(al_bytes_u32(car_w), acc));
  }
}

/// Fused in-place `!map`/`!vec` bottom-up DAG hash-conser for static quotes using unique `(vec)` sentinel `mark`
/// (collision-free since `xa-qs-static-p` rejects vectors), eliminating per-pair vector/HAMT copies and tag conses.
// local
// !unique: src_m: !map, hc_f: !map, hc_s: !map, misc: !vec
[[nodiscard]] AlVal xa_qs_hc_u(auto sq, auto roots_rev, auto qid, auto stk, auto w_stk, auto mark, AlMap src_m, AlMap hc_f, AlMap hc_s, std::vector<AlVal> misc, auto bytes_rev, int64_t ncells) {
  if (al_is_null(stk)) {
    const auto roots1 = al_cons(al_cons(qid, al_shr(al_head(w_stk), int64_t{3})), roots_rev);
    if (al_is_null(sq)) {
      return std::vector<AlVal>{
        al_reverse(roots1),
        std::vector<AlVal>{
          al_at_c<0>(misc),
          src_m,
          al_at_c<1>(misc),
          al_at_c<2>(misc),
          al_at_c<3>(misc),
          al_at_c<4>(misc),
          al_at_c<5>(misc),
          hc_f,
          hc_s,
          bytes_rev,
          ncells,
        },
      };
    } else {
      const auto ent = al_head(sq);
      return xa_qs_hc_u(
        al_tail(sq),
        roots1,
        al_head(ent),
        al_list(al_tail(ent)),
        nullptr,
        mark,
        src_m,
        hc_f,
        hc_s,
        misc,
        bytes_rev,
        ncells
      );
    }
  } else {
    const auto top = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_eq(top, mark)) {
      const auto cdr_w = al_head(w_stk);
      const auto w1 = al_tail(w_stk);
      const auto car_w = al_head(w1);
      const auto w2 = al_tail(w1);
      const auto fast_p = ((car_w < int64_t{1073741824}) && (cdr_w < int64_t{1073741824}));
      const auto k = al_if(al_truthy(fast_p), [&]() { return (al_shl(car_w, int64_t{30}) | cdr_w); }, [&]() { return ((car_w * int64_t{4294967296LL}) + cdr_w); });
      const auto hit = al_if(al_truthy(fast_p), [&]() { return al_get(hc_f, k); }, [&]() { return al_get(hc_s, k); });
      if (!al_is_null(hit)) {
        return xa_qs_hc_u(
          sq,
          roots_rev,
          qid,
          rem,
          al_cons((al_shl(hit, int64_t{3}) | int64_t{1}), w2),
          mark,
          src_m,
          hc_f,
          hc_s,
          misc,
          bytes_rev,
          ncells
        );
      } else {
        [[maybe_unused]] const auto _chk = [&]() -> AlVal {
          if (ncells >= int64_t{536870912}) {
            throw std::runtime_error(al_str("xa-qs-intern-pair: DAG cell index overflow"));
          } else {
            return nullptr;
          }
        }();
        return xa_qs_hc_u(
          sq,
          roots_rev,
          qid,
          rem,
          al_cons((al_shl(ncells, int64_t{3}) | int64_t{1}), w2),
          mark,
          src_m,
          al_if(al_truthy(fast_p), [&]() { return al_put(hc_f, k, ncells); }, [&]() { return hc_f; }),
          al_if(al_truthy(fast_p), [&]() { return hc_s; }, [&]() { return al_put(hc_s, k, ncells); }),
          misc,
          xa_qs_push_cell(car_w, cdr_w, bytes_rev),
          al_fx_add(ncells, int64_t{1})
        );
      }
    } else if (al_is_pair(top)) {
      return xa_qs_hc_u(
        sq,
        roots_rev,
        qid,
        al_cons(al_head(top), al_cons(al_tail(top), al_cons(mark, rem))),
        w_stk,
        mark,
        src_m,
        hc_f,
        hc_s,
        misc,
        bytes_rev,
        ncells
      );
    } else if (al_is_null(top)) {
      return xa_qs_hc_u(
        sq,
        roots_rev,
        qid,
        rem,
        al_cons(int64_t{7}, w_stk),
        mark,
        src_m,
        hc_f,
        hc_s,
        misc,
        bytes_rev,
        ncells
      );
    } else if (al_is_int(top) &&
      (!al_is_f64(top)) &&
      (top >= int64_t{-268435456}) &&
      (top <= int64_t{268435455})) {
      const auto w0 = al_fx_mul(top, int64_t{8});
      return xa_qs_hc_u(
        sq,
        roots_rev,
        qid,
        rem,
        al_cons(al_if((w0 < int64_t{0}), [&]() { return (w0 + int64_t{4294967296LL}); }, [&]() { return w0; }), w_stk),
        mark,
        src_m,
        hc_f,
        hc_s,
        misc,
        bytes_rev,
        ncells
      );
    } else {
      const auto info = xa_qs_atom_info(
        top,
        al_at_c<0>(misc),
        al_at_c<3>(misc),
        al_at_c<4>(misc),
        al_at_c<5>(misc)
      );
      const auto lbl = al_nth(int64_t{0}, info);
      const auto tag = al_nth(int64_t{1}, info);
      const std::vector<AlVal> m1 = al_vec_set(al_vec_set(al_vec_set(al_vec_set(misc, int64_t{0}, al_nth(int64_t{2}, info)), int64_t{3}, al_nth(int64_t{3}, info)), int64_t{4}, al_nth(int64_t{4}, info)), int64_t{5}, al_nth(int64_t{5}, info)); // !unique
      const auto hit = al_get(src_m, lbl);
      if (!al_is_null(hit)) {
        return xa_qs_hc_u(
          sq,
          roots_rev,
          qid,
          rem,
          al_cons((al_shl(hit, int64_t{3}) | tag), w_stk),
          mark,
          src_m,
          hc_f,
          hc_s,
          m1,
          bytes_rev,
          ncells
        );
      } else {
        const auto idx = al_at_c<2>(m1);
        [[maybe_unused]] const auto _chk = [&]() -> AlVal {
          if (idx >= int64_t{536870912}) {
            throw std::runtime_error(al_str("xa-qs-src-word: source table index overflow"));
          } else {
            return nullptr;
          }
        }();
        const std::vector<AlVal> m2 = al_vec_set(al_vec_set(m1, int64_t{1}, al_cons(lbl, al_at_c<1>(m1))), int64_t{2}, al_fx_add(idx, int64_t{1})); // !unique
        return xa_qs_hc_u(
          sq,
          roots_rev,
          qid,
          rem,
          al_cons((al_shl(idx, int64_t{3}) | tag), w_stk),
          mark,
          al_put(src_m, lbl, idx),
          hc_f,
          hc_s,
          m2,
          bytes_rev,
          ncells
        );
      }
    }
  }
}

/// Hash-cons every static quote of `sq` (`(qid . datum)` entries) into one shared DAG; returns `#(roots-fwd st)`.
[[nodiscard]] AlVal xa_qs_images_loop(auto sq, auto roots_rev, auto st) {
  if (al_is_null(sq)) {
    return std::vector<AlVal>{al_reverse(roots_rev), st};
  } else {
    const auto ent = al_head(sq);
    const auto s1 = al_at_c<1>(st);
    const auto s7 = al_at_c<7>(st);
    const auto s8 = al_at_c<8>(st);
    const AlMap src_m = al_if((al_len(s1) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_copy_to_umap(al_map_keys(s1), s1, AlMap{}); }); // !unique
    const AlMap hc_f = al_if((al_len(s7) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_copy_to_umap(al_map_keys(s7), s7, AlMap{}); }); // !unique
    const AlMap hc_s = al_if((al_len(s8) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_copy_to_umap(al_map_keys(s8), s8, AlMap{}); }); // !unique
    const std::vector<AlVal> misc = std::vector<AlVal>{
      al_at_c<0>(st),
      al_at_c<2>(st),
      al_at_c<3>(st),
      al_at_c<4>(st),
      al_at_c<5>(st),
      al_at_c<6>(st),
    }; // !unique
    return xa_qs_hc_u(
      al_tail(sq),
      roots_rev,
      al_head(ent),
      al_list(al_tail(ent)),
      nullptr,
      std::vector<AlVal>{},
      src_m,
      hc_f,
      hc_s,
      misc,
      al_at_c<9>(st),
      al_at_c<10>(st)
    );
  }
}

/// Static quote entries of the emission-ordered quote list `rquos`, kept in order.
[[nodiscard]] AlVal xa_qs_static_quos(auto rquos, auto acc) {
  if (al_is_null(rquos)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_qs_static_p(al_tail(al_head(rquos))))) {
    return xa_qs_static_quos(al_tail(rquos), al_cons(al_head(rquos), acc));
  } else {
    return xa_qs_static_quos(al_tail(rquos), acc);
  }
}

/// Build a map of static quote IDs for O(1) filtering in `xa-qs-eager-quos`.
[[nodiscard]] AlVal xa_qs_qid_set(auto sq, auto m) {
  if (al_is_null(sq)) {
    return m;
  } else {
    return xa_qs_qid_set(al_tail(sq), al_put(m, al_head(al_head(sq)), true));
  }
}

/// The emission-ordered quote list `rquos` without the static entries in `sq-m`: the quotes `xa_init_program` builds.
[[nodiscard]] AlVal xa_qs_eager_quos(auto rquos, auto sq_m, auto acc) {
  if (al_is_null(rquos)) {
    return al_reverse(acc);
  } else if (al_has(sq_m, al_head(al_head(rquos)))) {
    return xa_qs_eager_quos(al_tail(rquos), sq_m, acc);
  } else {
    return xa_qs_eager_quos(al_tail(rquos), sq_m, al_cons(al_head(rquos), acc));
  }
}

/// Prepend wide-fixnum 8-byte data slots onto reversed data accumulator `acc`.
// local
[[nodiscard]] AlVal xa_qs_wide_items(auto ws, auto acc) {
  if (al_is_null(ws)) {
    return acc;
  } else {
    const auto w = al_head(ws);
    return xa_qs_wide_items(
      al_tail(ws),
      al_cons(al_list(int64_t{48}, xa_qs_word_bytes(al_tail(w))), al_cons(al_list(int64_t{0}, al_head(w)), acc))
    );
  }
}

/// Prepend `(root-byte-off+1, &xq_<qid>)` pairs for each static quote onto reversed data accumulator `acc`.
// local
[[nodiscard]] AlVal xa_qs_root_items(auto roots, auto mod, auto acc) {
  if (al_is_null(roots)) {
    return acc;
  } else {
    const auto r = al_head(roots);
    return xa_qs_root_items(
      al_tail(roots),
      mod,
      al_cons(al_list(int64_t{47}, xa_obj_sym("xq_", al_head(r), mod)), al_cons(al_list(int64_t{46}, al_fx_add(al_fx_mul(al_tail(r), int64_t{24}), int64_t{1})), acc))
    );
  }
}

/// Prepend the source table entries (labels in index order) onto `acc`.
[[nodiscard]] AlVal xa_qs_src_items(auto lbls, auto acc) {
  if (al_is_null(lbls)) {
    return acc;
  } else {
    return xa_qs_src_items(al_tail(lbls), al_cons(al_list(int64_t{47}, al_head(lbls)), acc));
  }
}

/// User-data records for the compact global DAG (`xa_qs_state`, wide fixnums, `xa_qs_src`, `xa_qs_roots`, `xqp_all`)
/// followed by the 16-aligned `.bss` target buffer `xa_qs_cells` (moved to NOBITS by `xa-rt-bss-split`).
[[nodiscard]] AlVal xa_qs_data(auto roots, auto wide_rev, auto srcs, auto packed_bytes, auto ncells, auto mod) {
  const auto bss_bytes = (al_fx_add(al_fx_mul(ncells, int64_t{24}), int64_t{15}) & int64_t{-16});
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(
      al_list(int64_t{46}, bss_bytes),
      al_list(int64_t{46}, xa_list_len(roots)),
      al_list(int64_t{46}, ncells),
      al_list(int64_t{46}, int64_t{0}),
      al_list(int64_t{46}, int64_t{0}),
      al_list(int64_t{46}, int64_t{0}),
      al_list(int64_t{0}, "xa_qs_state"),
      al_list(int64_t{50})
    );
    [[maybe_unused]] const auto _x_th_2 = xa_qs_wide_items(al_reverse(wide_rev), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{0}, "xa_qs_src"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_qs_src_items(srcs, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{0}, "xa_qs_roots"), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_qs_root_items(roots, mod, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{0}, "xqp_all"), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{48}, packed_bytes), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{51}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{0}, "xa_qs_cells"), _x_th_9);
    return al_cons(al_list(int64_t{49}, bss_bytes), _x_th_10);
  }());
}

/// Append one field unpack of `xa_qs_fix`: load u32 `[rdi+src-off]`, decode tag 1 (DAG cell), 2 (source slot),
/// 4 (static string), or sign-extended small fixnum / nil (7), and store the 64-bit value at `[rdx+dst-off]`.
[[nodiscard]] AlVal xa_qs_fix_field_ir(auto src_off, auto dst_off, auto sfx, auto acc) {
  const auto la = al_cat(".Lxa_qs_fa", sfx);
  const auto lb = al_cat(".Lxa_qs_fb", sfx);
  const auto lc = al_cat(".Lxa_qs_fc", sfx);
  const auto le = al_cat(".Lxa_qs_fe", sfx);
  return xa_asm(
    acc,
    mov_rm32(int64_t{0}, int64_t{7}, src_off),
    mov_rr(int64_t{9}, int64_t{0}),
    and_ri(int64_t{9}, int64_t{7}),
    cmp_ri(int64_t{9}, int64_t{1}),
    jcc("ne", la),
    shr_ri(int64_t{0}, int64_t{3}),
    imul_rri(int64_t{0}, int64_t{0}, int64_t{24}),
    add_rr(int64_t{0}, int64_t{6}),
    add_ri(int64_t{0}, int64_t{1}),
    jmp(le),
    label(la),
    cmp_ri(int64_t{9}, int64_t{2}),
    jcc("ne", lb),
    shr_ri(int64_t{0}, int64_t{3}),
    mov_rx64(int64_t{0}, int64_t{8}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{0}, int64_t{0}),
    jmp(le),
    label(lb),
    cmp_ri(int64_t{9}, int64_t{4}),
    jcc("ne", lc),
    shr_ri(int64_t{0}, int64_t{3}),
    mov_rx64(int64_t{0}, int64_t{8}, int64_t{0}),
    add_ri(int64_t{0}, int64_t{2}),
    jmp(le),
    label(lc),
    shl_ri(int64_t{0}, int64_t{32}),
    sar_ri(int64_t{0}, int64_t{32}),
    label(le),
    mov_mr(int64_t{2}, dst_off, int64_t{0})
  );
}

/// Raw `xa_qs_chk` / `xa_qs_fix` routines (forward IR). `xa_qs_chk` returns immediately when `[xa_qs_state]` is set;
/// otherwise it takes the spin lock at `[xa_qs_state+8]`, optionally kicks `rt_w2s_qs_pf_kick` on `xa_qs_cells`,
/// runs `xa_qs_fix` to unpack `xqp_all` into `.bss` `xa_qs_cells` and populate all `xq_*` root slots, publishes the
/// flag and unlocks while preserving flags and every register.
[[nodiscard]] AlVal xa_qs_routines_ir() {
  const auto pushfq = al_bytes_byte(int64_t{156});
  const auto popfq = al_bytes_byte(int64_t{157});
  const auto a0 = xa_asm(
    nullptr,
    label("xa_qs_chk"),
    ascii(pushfq),
    push(int64_t{0}),
    mov_rrip(int64_t{0}, "xa_qs_state"),
    test_rr(int64_t{0}, int64_t{0}),
    jcc("e", ".Lxa_qs_slow"),
    pop(int64_t{0}),
    ascii(popfq),
    ret(),
    label(".Lxa_qs_slow"),
    push(int64_t{3}),
    push(int64_t{1}),
    push(int64_t{2}),
    push(int64_t{6}),
    push(int64_t{7}),
    push(int64_t{8}),
    push(int64_t{9}),
    push(int64_t{10}),
    push(int64_t{11}),
    lea_rip(int64_t{3}, "xa_qs_state"),
    mov_rm(int64_t{0}, int64_t{3}, int64_t{16}),
    cmp_ri(int64_t{0}, int64_t{1}),
    jcc("ne", ".Lxa_qs_retry"),
    mov_rgs(int64_t{0}, int64_t{224}),
    push(int64_t{0}),
    mov_rr(int64_t{3}, int64_t{4}),
    and_ri(int64_t{4}, int64_t{-16}),
    lea_rip(int64_t{7}, "xa_qs_state"),
    add_ri(int64_t{7}, int64_t{16}),
    lea_rip(int64_t{6}, "xa_qs_cells"),
    mov_rm(int64_t{2}, int64_t{7}, int64_t{24}),
    add_rr(int64_t{2}, int64_t{6}),
    call("rt_w2s_qs_pf_kick"),
    mov_rr(int64_t{4}, int64_t{3}),
    pop(int64_t{0}),
    mov_gsr(int64_t{224}, int64_t{0}),
    lea_rip(int64_t{3}, "xa_qs_state"),
    label(".Lxa_qs_retry"),
    mov_rm(int64_t{0}, int64_t{3}, int64_t{0}),
    test_rr(int64_t{0}, int64_t{0}),
    jcc("ne", ".Lxa_qs_out"),
    mov_ri(int64_t{0}, int64_t{0}),
    mov_ri(int64_t{1}, int64_t{1}),
    lock_cmpxchg_mr(int64_t{3}, int64_t{8}, int64_t{1}),
    jcc("ne", ".Lxa_qs_spin"),
    mov_rm(int64_t{0}, int64_t{3}, int64_t{0}),
    test_rr(int64_t{0}, int64_t{0}),
    jcc("ne", ".Lxa_qs_unlock"),
    call("xa_qs_fix"),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{3}, int64_t{0}, int64_t{0}),
    label(".Lxa_qs_unlock"),
    mov_ri(int64_t{0}, int64_t{0}),
    mov_mr(int64_t{3}, int64_t{8}, int64_t{0}),
    jmp(".Lxa_qs_out"),
    label(".Lxa_qs_spin"),
    pause(),
    jmp(".Lxa_qs_retry"),
    label(".Lxa_qs_out"),
    pop(int64_t{11}),
    pop(int64_t{10}),
    pop(int64_t{9}),
    pop(int64_t{8}),
    pop(int64_t{7}),
    pop(int64_t{6}),
    pop(int64_t{2}),
    pop(int64_t{1}),
    pop(int64_t{3}),
    pop(int64_t{0}),
    ascii(popfq),
    ret()
  );
  return xa_qs_fix_ir(a0);
}

/// Append leaf `xa_qs_fix` IR onto reversed accumulator `a0` and return the combined forward IR list.
/// Unpacks `xqp_all` into `.bss` `xa_qs_cells` and populates `xa_qs_roots` without touching `rsp`/`rbp`/XMM.
[[nodiscard]] AlVal xa_qs_fix_ir(auto a0) {
  const auto a1 = xa_asm(
    a0,
    label("xa_qs_fix"),
    lea_rip(int64_t{6}, "xa_qs_cells"),
    mov_rr(int64_t{2}, int64_t{6}),
    lea_rip(int64_t{7}, "xqp_all"),
    mov_rm(int64_t{1}, int64_t{3}, int64_t{24}),
    lea_rip(int64_t{8}, "xa_qs_src"),
    mov_ri(int64_t{11}, int64_t{6152}),
    label(".Lxa_qs_cell"),
    test_rr(int64_t{1}, int64_t{1}),
    jcc("e", ".Lxa_qs_roots"),
    mov_mr(int64_t{2}, int64_t{0}, int64_t{11})
  );
  const auto a2 = xa_qs_fix_field_ir(
    int64_t{4},
    int64_t{16},
    "d",
    xa_qs_fix_field_ir(int64_t{0}, int64_t{8}, "a", a1)
  );
  return al_reverse(xa_asm(
    a2,
    add_ri(int64_t{7}, int64_t{8}),
    add_ri(int64_t{2}, int64_t{24}),
    sub_ri(int64_t{1}, int64_t{1}),
    jmp(".Lxa_qs_cell"),
    label(".Lxa_qs_roots"),
    lea_rip(int64_t{7}, "xa_qs_roots"),
    mov_rm(int64_t{1}, int64_t{3}, int64_t{32}),
    label(".Lxa_qs_rloop"),
    test_rr(int64_t{1}, int64_t{1}),
    jcc("e", ".Lxa_qs_done"),
    mov_rm(int64_t{0}, int64_t{7}, int64_t{0}),
    add_rr(int64_t{0}, int64_t{6}),
    mov_rm(int64_t{9}, int64_t{7}, int64_t{8}),
    mov_mr(int64_t{9}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{7}, int64_t{16}),
    sub_ri(int64_t{1}, int64_t{1}),
    jmp(".Lxa_qs_rloop"),
    label(".Lxa_qs_done"),
    ret()
  ));
}

/// Startup IR run first in `xa_init_program` when the global DAG has 64Ki+ cells: it calls `rt_w2s_qs_prefault`
/// over the `.bss` cell buffer `[xa_qs_cells, xa_qs_cells + bss_bytes)`.
[[nodiscard]] AlVal xa_qs_prefault_ir() {
  return al_reverse(xa_asm(
    nullptr,
    lea_rip(int64_t{7}, "xa_qs_state"),
    add_ri(int64_t{7}, int64_t{16}),
    lea_rip(int64_t{6}, "xa_qs_cells"),
    mov_rm(int64_t{2}, int64_t{7}, int64_t{24}),
    add_rr(int64_t{2}, int64_t{6}),
    call("rt_w2s_qs_prefault")
  ));
}

/// `xa-air-m4b-compile-init-program` for the par-fused M4b paths, whose workers rewrote every static quote slot load
/// (`xa-qs-rewrite-ir`). Returns `((cmod . sst) . qs-data)`: static quotes are hash-consed into one compact global
/// DAG unpacked lazily into `.bss` `xa_qs_cells`, while small quotes stay in `xa_init_program`.
[[nodiscard]] AlVal xa_air_m4b_compile_init_program_qs(auto cmod, auto top_fn, auto sst) {
  const auto qmod0 = xa_cmod_upd(cmod, al_sym(":code"), nullptr, al_sym(":cold"), nullptr);
  const auto sq = xa_qs_static_quos(al_reverse(xa_cmod_xcmquos(qmod0)), nullptr);
  if (al_is_null(sq)) {
    return al_cons(xa_air_m4b_init_program_core(
      qmod0,
      al_reverse(xa_cmod_xcmquos(qmod0)),
      top_fn,
      sst,
      nullptr
    ), nullptr);
  } else {
    const auto st0 = std::vector<AlVal>{
      qmod0,
      AlMap{},
      nullptr,
      int64_t{0},
      AlMap{},
      nullptr,
      int64_t{0},
      AlMap{},
      AlMap{},
      nullptr,
      int64_t{0},
    };
    const auto ir = xa_qs_images_loop(sq, nullptr, st0);
    const auto st1 = al_at_c<1>(ir);
    const auto qmod1 = al_at_c<0>(st1);
    const auto ncells = al_at_c<10>(st1);
    const auto pre_ir = al_if(al_truthy(xa_qs_prefault_p(ncells)), [&]() { return xa_qs_prefault_ir(); }, [&]() { return nullptr; });
    const auto eager = xa_qs_eager_quos(
      al_reverse(xa_cmod_xcmquos(qmod1)),
      xa_qs_qid_set(sq, AlMap{}),
      nullptr
    );
    const auto ipr = xa_air_m4b_init_program_core(qmod1, eager, top_fn, sst, pre_ir);
    const auto sst2 = xa_stream_add_ir(xa_qs_routines_ir(), int64_t{4194304}, al_tail(ipr));
    const auto packed = al_bytes_concat(al_reverse(al_at_c<9>(st1)));
    return al_cons(al_cons(al_head(ipr), sst2), xa_qs_data(
      al_at_c<0>(ir),
      al_at_c<5>(st1),
      al_reverse(al_at_c<2>(st1)),
      packed,
      ncells,
      qmod1
    ));
  }
}

/// Build pooled AOT data, then append the separately laid-out static quote images when present.
[[nodiscard]] AlVal xa_air_m4b_user_data_qs(auto mod, auto qsd) {
  const auto data = xa_build_user_data_pooled(mod);
  if (al_is_null(qsd)) {
    return data;
  } else {
    return xa_append_fast(data, qsd);
  }
}

/// Compile `xa_init_program` for M4b ELF binaries, honoring `rt_opt_sbworker` skip and 16-byte stack alignment.
[[nodiscard]] AlVal xa_air_m4b_compile_init_program(auto cmod, auto top_fn, auto sst) {
  const auto qmod0 = xa_cmod_upd(cmod, al_sym(":code"), nullptr, al_sym(":cold"), nullptr);
  return xa_air_m4b_init_program_core(
    qmod0,
    al_reverse(xa_cmod_xcmquos(qmod0)),
    top_fn,
    sst,
    nullptr
  );
}

/// Init program body over the code-reset module `qmod0`, building the emission-ordered quotes `rquos`; the forward
/// IR `pre-ir` runs right after the prologue, before symbol interning.
[[nodiscard]] AlVal xa_air_m4b_init_program_core(auto qmod0, auto rquos, auto top_fn, auto sst, auto pre_ir) {
  const auto initregs = al_list(int64_t{3}, int64_t{14}, int64_t{15});
  const auto ctx0 = make_xa_fnctx(
    "",
    "",
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    initregs,
    int64_t{0},
    nullptr
  );
  if (xa_list_len(rquos) >= int64_t{16}) {
    const auto pi = xa_init_preintern_quotes(rquos, int64_t{0}, int64_t{0}, int64_t{0}, nullptr, qmod0);
    const auto maxs = al_nth(int64_t{0}, pi);
    const auto totw = al_nth(int64_t{1}, pi);
    const auto wquos = al_nth(int64_t{2}, pi);
    const auto smod2 = al_nth(int64_t{3}, pi);
    const auto nslots0 = (int64_t{3} + maxs);
    const auto nslots = al_if(((nslots0 & int64_t{1}) == int64_t{0}), [&]() { return al_fx_add(nslots0, int64_t{1}); }, [&]() { return nslots0; });
    const auto objpfx = xa_cmod_xcmobjpfx(smod2);
    const auto pbuf0 = xa_asm(nullptr, label("xa_init_program"));
    const auto pbuf1 = xa_rt_pro_with(nslots, int64_t{0}, pbuf0);
    const auto pbuf2 = xa_init_syms_buf(
      al_reverse(xa_cmod_xcmsymord(smod2)),
      objpfx,
      xa_rev_prepend(pre_ir, pbuf1)
    );
    const auto pbuf3 = xa_init_bigs_buf(al_reverse(xa_cmod_xcmbigord(smod2)), objpfx, pbuf2);
    const auto sst1 = xa_stream_add_ir(xa_peephole_for_mod(al_reverse(pbuf3), smod2), int64_t{4194304}, sst);
    const auto sst2 = xa_init_stream_par_quotes(
      wquos,
      rquos,
      totw,
      int64_t{0},
      xa_cmod_o2_p(smod2),
      smod2,
      int64_t{4194304},
      sst1
    );
    const auto fbuf = xa_asm(nullptr, call("rt_freeze_const_globals"));
    const auto topcode = al_if(al_is_null(xa_cmod_xcmtops(smod2)), [&]() { return nullptr; }, [&]() { return xa_asm(nullptr, call(al_cat("xfn_", top_fn))); });
    const auto tpr = xa_emit_init_topcode(topcode, true, smod2, fbuf);
    const auto smod2b = al_tail(tpr);
    const auto tbuf = xa_rt_epi_onto(al_head(tpr));
    const auto sst3 = xa_stream_add_ir(xa_peephole_for_mod(al_reverse(tbuf), smod2b), int64_t{4194304}, sst2);
    const auto smod3 = xa_cmod_upd(smod2b, al_sym(":code"), nullptr);
    return al_cons(smod3, sst3);
  } else {
    const auto rq = xa_init_quotes_loop(rquos, ctx0, qmod0);
    const auto ctx2 = al_head(rq);
    const auto qmod1 = al_tail(rq);
    const auto quocode = al_reverse(xa_cmod_xcmcode(qmod1));
    const auto smod2 = xa_cmod_upd(qmod1, al_sym(":code"), nullptr);
    const auto objpfx = xa_cmod_xcmobjpfx(smod2);
    const auto nslots0 = (int64_t{3} + xa_fnctx_xfcmaxslot(ctx2));
    const auto nslots = al_if(((nslots0 & int64_t{1}) == int64_t{0}), [&]() { return al_fx_add(nslots0, int64_t{1}); }, [&]() { return nslots0; });
    const auto buf = xa_asm(nullptr, label("xa_init_program"));
    const auto buf_2 = xa_rt_pro_with(nslots, int64_t{0}, buf);
    const auto buf_3 = xa_init_syms_buf(
      al_reverse(xa_cmod_xcmsymord(smod2)),
      objpfx,
      xa_rev_prepend(pre_ir, buf_2)
    );
    const auto buf_4 = xa_init_bigs_buf(al_reverse(xa_cmod_xcmbigord(smod2)), objpfx, buf_3);
    const auto buf_5 = xa_rev_prepend(quocode, buf_4);
    const auto buf_6 = xa_asm(buf_5, call("rt_freeze_const_globals"));
    const auto topcode = al_if(al_is_null(xa_cmod_xcmtops(smod2)), [&]() { return nullptr; }, [&]() { return xa_asm(nullptr, call(al_cat("xfn_", top_fn))); });
    const auto tpr = xa_emit_init_topcode(topcode, true, smod2, buf_6);
    const auto smod2b = al_tail(tpr);
    const auto buf_7 = xa_rt_epi_onto(al_head(tpr));
    const auto opt = xa_peephole_for_mod(al_reverse(buf_7), smod2b);
    const auto sst2 = xa_stream_add_ir(opt, int64_t{4194304}, sst);
    const auto smod3 = xa_cmod_upd(smod2b, al_sym(":code"), nullptr);
    return al_cons(smod3, sst2);
  }
}

/// Resolve referenced builtin closure labels (`rt_clo_*`) to their underlying runtime function names as tree-shaking roots.
[[nodiscard]] AlVal xa_air_m4b_bclo_target_fns(auto refs, auto tbl, auto acc) {
  if (al_is_null(refs)) {
    return acc;
  } else {
    const auto hit = xa_sb_get(al_head(refs), tbl);
    if (al_is_null(hit)) {
      return xa_air_m4b_bclo_target_fns(al_tail(refs), tbl, acc);
    } else {
      return xa_air_m4b_bclo_target_fns(
        al_tail(refs),
        tbl,
        al_cons(al_nth(int64_t{0}, al_tail(hit)), acc)
      );
    }
  }
}

/// Deduplicate a concatenated list of builtin closure label names while preserving first-seen order.
[[nodiscard]] AlVal xa_air_m4b_merge_bclos_loop(auto xs, auto seen, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto x = al_head(xs);
    if (al_is_null(xa_sb_get(x, seen))) {
      return xa_air_m4b_merge_bclos_loop(al_tail(xs), xa_sb_put(x, true, seen), al_cons(x, acc));
    } else {
      return xa_air_m4b_merge_bclos_loop(al_tail(xs), seen, acc);
    }
  }
}

/// Merge two builtin-closure reference lists without duplicates.
[[nodiscard]] AlVal xa_air_m4b_merge_bclos(auto a, auto b) {
  return xa_air_m4b_merge_bclos_loop(xa_append_fast(a, b), AlMap{}, nullptr);
}

/// Runtime functions the fixed M4b trampolines, startup and CLI paths call in every static ELF, whatever the program.
[[nodiscard]] AlVal xa_air_m4b_static_rt_roots() {
  return al_list(
    "rt_gc_run",
    "rt_intern_buf",
    "rt_err_notfn",
    "rt_err_arity",
    "rt_err_arity_clo",
    "rt_err_type",
    "rt_err_i64_val",
    "rt_err_catch_depth",
    "rt_fatal_str",
    "rt_b_vec",
    "rt_arena_unwind_to",
    "rt_arena_unwind_to_depth",
    "rt_sigaction_ign_pipe",
    "rt_init_main_stk",
    "rt_w1s_init_heap",
    "rt_freeze_const_globals",
    "rt_find_export",
    "rt_write_cstr",
    "rt_write_all",
    "rt_w1s_str_from_cstr",
    "rt_b_cons",
    "rt_b_reverse",
    "rt_prim_oob",
    "rt_sb_stack_err",
    "rt_alloc",
    "rt_alloc_slow",
    "rt_rem_slot",
    "rt_cli_env_telemetry",
    "rt_print_profile"
  );
}

/// Minimal startup roots for compact shaken static ELFs (`dd-p` adds `m4b_parse_cli_dashdash` deps when `cli-args` is live).
[[nodiscard]] AlVal xa_air_m4b_static_rt_roots_compact(auto dd_p) {
  const auto base = al_list(
    "rt_intern_buf",
    "rt_freeze_const_globals",
    "rt_sigaction_ign_pipe",
    "rt_init_main_stk",
    "rt_w1s_init_heap",
    "rt_find_export",
    "rt_write_cstr",
    "rt_write_all",
    "rt_cli_env_telemetry",
    "rt_print_profile",
    "rt_fatal_str",
    "rt_call_clo"
  );
  if (al_truthy(dd_p)) {
    return al_cons("rt_w1s_str_from_cstr", al_cons("rt_b_cons", base));
  } else {
    return base;
  }
}

/// Runtime calls only the generic startup dispatcher emits; an exported xa-cli-main already owns argument handling.
[[nodiscard]] AlVal xa_air_m4b_generic_cli_roots() {
  return al_list(
    "rt_cstr_to_num",
    "rt_b_parse_lisp",
    "rt_cli_args_list",
    "rt_apply_list",
    "rt_w1s_str_from_cstr",
    "rt_b_cons",
    "rt_b_reverse",
    "rt_cli_file_arg",
    "rt_cli_aln_file_arg",
    "rt_cli_aln_manifest",
    "rt_cli_validate_flags",
    "rt_cli_run_repl",
    "rt_cli_run_comp_daemon",
    "rt_cli_emit_result"
  );
}

/// Check every exported function in `names` against `funs`: mode `'zero` requires arity == 0, `'repl` checks arity == 2 or -1.
// local
[[nodiscard]] AlVal xa_air_m4b_exports_arity_loop(auto names, auto cmod, auto funs, auto mode) {
  if (al_is_null(names)) {
    return al_eq(mode, al_sym("zero"));
  } else {
    const auto nm = al_head(names);
    if (!(al_truthy(xa_air_m4b_export_p(cmod, nm)))) {
      return xa_air_m4b_exports_arity_loop(al_tail(names), cmod, funs, mode);
    } else {
      const auto rec = xa_sb_get_val(nm, funs);
      const auto ar = al_if(al_is_pair(rec), [&]() { return al_nth(int64_t{1}, rec); }, [&]() { return int64_t{-1}; });
      if (al_eq(mode, al_sym("zero"))) {
        if (al_is_int(ar) && (ar == int64_t{0})) {
          return xa_air_m4b_exports_arity_loop(al_tail(names), cmod, funs, mode);
        } else {
          return nullptr;
        }
      } else if (al_is_int(ar) && ((ar == int64_t{2}) || (ar == int64_t{-1}))) {
        return true;
      } else {
        return xa_air_m4b_exports_arity_loop(al_tail(names), cmod, funs, mode);
      }
    }
  }
}

/// True when every exported function in `cmod` has fixed arity 0 (so CLI argument flags cannot invoke any export).
[[nodiscard]] AlVal xa_air_m4b_exports_all_zero_p(auto cmod) {
  return al_and(
    (!al_is_null(cmod)),
    [&]() -> AlVal {
      return xa_air_m4b_exports_arity_loop(
        xa_cmod_xcmfunord(cmod),
        cmod,
        xa_cmod_xcmfuns(cmod),
        al_sym("zero")
      );
    }
  );
}

/// True when at least one exported function in `cmod` can serve as a 2-arg `--repl-step` handler (arity 2 or variadic).
[[nodiscard]] AlVal xa_air_m4b_exports_has_repl_step_p(auto cmod) {
  return al_and(
    (!al_is_null(cmod)),
    [&]() -> AlVal {
      return xa_air_m4b_exports_arity_loop(
        xa_cmod_xcmfunord(cmod),
        cmod,
        xa_cmod_xcmfuns(cmod),
        al_sym("repl")
      );
    }
  );
}

/// Compute the shaken x86-64 trampoline bitmask from `cli-main-p`, kept runtime set `rt-kept`, `u-refs`, and `bclo-refs0`.
[[nodiscard]] AlVal xa_air_m4b_tramp_mask_from_kept(auto cli_main_p, auto rt_kept, auto u_refs, auto bclo_refs0) {
  const auto m0 = (al_truthy(cli_main_p) ? int64_t{1} : int64_t{0});
  const auto m1 = al_if(al_truthy(xa_sb_has_p("rt_gc_run", rt_kept)), [&]() { return (m0 | int64_t{2}); }, [&]() { return m0; });
  const auto try_p = al_or(
    xa_sb_has_p("rt_b_xa_try", rt_kept),
    [&]() -> AlVal {
      return al_or(
        xa_air_rt_refs_use_try_p(u_refs),
        [&]() -> AlVal {
          return al_or(
            xa_sb_has_p("rt_w2p_try_fresh_arena", rt_kept),
            [&]() -> AlVal {
              return xa_sb_has_p("rt_w2p_exec_future_inline_try", rt_kept);
            }
          );
        }
      );
    }
  );
  const auto catch_p = al_and(
    (!al_truthy(try_p)),
    [&]() -> AlVal {
      return al_or(
        xa_sb_has_p("rt_catch_barrier", rt_kept),
        [&]() -> AlVal {
          return al_or(
            xa_sb_has_p("rt_unwind_return", rt_kept),
            [&]() -> AlVal {
              return al_or(
                xa_sb_has_p("rt_bad_ret", rt_kept),
                [&]() -> AlVal {
                  return al_or(
                    xa_sb_has_p("rt_w2p_call_clo_barrier", rt_kept),
                    [&]() -> AlVal {
                      return al_or(
                        xa_air_rt_in_list_p("rt_catch_barrier", u_refs),
                        [&]() -> AlVal {
                          return xa_air_rt_in_list_p("rt_unwind_return", u_refs);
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
  const auto m2 = [&]() -> AlVal {
    if (al_truthy(try_p)) {
      return (m1 | int64_t{4});
    } else if (al_truthy(catch_p)) {
      return (m1 | int64_t{1024});
    } else {
      return m1;
    }
  }();
  const auto m3 = [&]() -> AlVal {
    if (al_truthy(xa_sb_has_p("rt_clone_thread", rt_kept)) ||
      al_truthy(xa_sb_has_p("rt_pal_spawn_thread", rt_kept)) ||
      al_truthy(xa_sb_has_p("rt_pal_thread_spawn", rt_kept))) {
      return (m2 | int64_t{8});
    } else {
      return m2;
    }
  }();
  const auto m4 = [&]() -> AlVal {
    if (al_truthy(xa_sb_has_p("rt_tail_guard", rt_kept)) ||
      al_truthy(xa_sb_has_p("rt_tail_guard_chk", rt_kept)) ||
      al_truthy(xa_air_rt_in_list_p("rt_tail_guard", u_refs))) {
      return (m3 | int64_t{32});
    } else {
      return m3;
    }
  }();
  const auto m5 = [&]() -> AlVal {
    if (al_truthy(xa_sb_has_p("rt_call_clo_vec", rt_kept)) ||
      al_truthy(xa_sb_has_p("rt_b_apply", rt_kept)) ||
      al_truthy(xa_sb_has_p("rt_w1s_apply", rt_kept)) ||
      al_truthy(xa_sb_has_p("rt_apply_list", rt_kept)) ||
      al_truthy(xa_sb_has_p("rt_apply_list_plain", rt_kept)) ||
      al_truthy(xa_sb_has_p("rt_w2p_task_vec_entry", rt_kept)) ||
      al_truthy(xa_sb_has_p("rt_call_clo_task_vec", rt_kept))) {
      return (m4 | int64_t{64});
    } else {
      return m4;
    }
  }();
  const auto m6 = [&]() -> AlVal {
    if (al_truthy(xa_sb_has_p("rt_b_cli_args", rt_kept)) ||
      al_truthy(xa_air_rt_in_list_p("rt_b_cli_args", u_refs)) ||
      al_truthy(xa_air_rt_in_list_p("rt_clo_cli_args", bclo_refs0))) {
      return (m5 | int64_t{128});
    } else {
      return m5;
    }
  }();
  const auto sblj_p = al_or(
    try_p,
    [&]() -> AlVal {
      return al_or(
        xa_sb_has_p("rt_fatal_str", rt_kept),
        [&]() -> AlVal {
          return al_or(
            xa_sb_has_p("rt_b_error", rt_kept),
            [&]() -> AlVal {
              return al_or(
                xa_sb_has_p("rt_w2s_error_uncaught", rt_kept),
                [&]() -> AlVal {
                  return al_or(
                    xa_sb_has_p("rt_sb_longjmp", rt_kept),
                    [&]() -> AlVal {
                      return al_or(
                        xa_sb_has_p("rt_jit_invoke_tramp", rt_kept),
                        [&]() -> AlVal {
                          return xa_sb_has_p("rt_w2p_actor_catch", rt_kept);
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
  const auto m7 = al_if(al_truthy(sblj_p), [&]() { return (m6 | int64_t{256}); }, [&]() { return m6; });
  const auto m8 = [&]() -> AlVal {
    if (al_truthy(xa_sb_has_p("rt_crc32c_raw", rt_kept)) ||
      al_truthy(xa_sb_has_p("rt_crc32c_hw", rt_kept))) {
      return (m7 | int64_t{512});
    } else {
      return m7;
    }
  }();
  const auto m9 = [&]() -> AlVal {
    if (al_truthy(xa_sb_has_p("rt_w1d_vec_writable", rt_kept)) ||
      al_truthy(xa_sb_has_p("rt_x64_wr_slow", rt_kept)) ||
      al_truthy(xa_air_rt_in_list_p("rt_w1d_vec_writable", u_refs))) {
      return (m8 | int64_t{2048});
    } else {
      return m8;
    }
  }();
  const auto m10 = [&]() -> AlVal {
    if (al_truthy(xa_sb_has_p("rt_soft_f64_floor", rt_kept)) ||
      al_truthy(xa_sb_has_p("rt_soft_f64_ceil", rt_kept)) ||
      al_truthy(xa_sb_has_p("rt_soft_f64_trunc", rt_kept)) ||
      al_truthy(xa_sb_has_p("rt_soft_f64_round", rt_kept)) ||
      al_truthy(xa_sb_has_p("rt_b_f64_floor", rt_kept)) ||
      al_truthy(xa_sb_has_p("rt_b_f64_ceil", rt_kept)) ||
      al_truthy(xa_sb_has_p("rt_b_f64_trunc", rt_kept)) ||
      al_truthy(xa_air_rt_in_list_p("rt_soft_f64_floor", u_refs)) ||
      al_truthy(xa_air_rt_in_list_p("rt_soft_f64_ceil", u_refs)) ||
      al_truthy(xa_air_rt_in_list_p("rt_soft_f64_trunc", u_refs)) ||
      al_truthy(xa_air_rt_in_list_p("rt_has_sse41", u_refs))) {
      return (m9 | int64_t{4096});
    } else {
      return m9;
    }
  }();
  if (al_truthy(xa_air_rt_in_list_p("rt_has_avx512vl_dq", u_refs))) {
    return (m10 | int64_t{8192});
  } else {
    return m10;
  }
}

/// Prove the startup lookup for export name `nm` succeeds using the exact export rules of `xa-build-user-data`.
[[nodiscard]] AlVal xa_air_m4b_export_p(auto cmod, auto nm) {
  return al_and(
    xa_sb_has_p(nm, xa_cmod_xcmfuns(cmod)),
    [&]() -> AlVal {
      return al_and(
        xa_str_in_list_p(nm, xa_cmod_xcmfunord(cmod)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto exps = xa_cmod_xcmexports(cmod);
            if (al_is_null(exps)) {
              return al_is_null(xa_sb_get_val(nm, xa_cmod_xcmlocals(cmod)));
            } else {
              return xa_str_in_list_p(nm, exps);
            }
          }();
        }
      );
    }
  );
}

/// Prove the startup lookup succeeds using the same export rules as xa-build-user-data, not mere name presence.
[[nodiscard]] AlVal xa_air_m4b_main_export_p(auto cmod) {
  return xa_air_m4b_export_p(cmod, "xa-cli-main");
}

/// True when `cmod` exports both `--compile-daemon` hooks (`xa-daemon-prefix` and `xa-daemon-compile`).
[[nodiscard]] AlVal xa_air_m4b_daemon_export_p(auto cmod) {
  return al_and(
    xa_air_m4b_export_p(cmod, "xa-daemon-prefix"),
    [&]() -> AlVal {
      return xa_air_m4b_export_p(cmod, "xa-daemon-compile");
    }
  );
}

/// Build the set of runtime functions directly called by M4b trampolines, quote/bignum init, and builtin closures for RT tree-shaking.
[[nodiscard]] AlVal xa_air_m4b_extra_roots_opts(auto cmod, auto bclo_refs, auto bclo_tbl, auto uses_jit_p) {
  const auto base = xa_air_m4b_static_rt_roots();
  const auto r0a = al_if(al_truthy(xa_air_m4b_main_export_p(cmod)), [&]() { return base; }, [&]() { return xa_rev_prepend(xa_air_m4b_generic_cli_roots(), base); });
  const auto r0 = al_if(al_truthy(uses_jit_p), [&]() { return al_cons("rt_sandbox_worker_main", al_cons("rt_w2s_jit_cli_exec", al_cons("rt_w2s_jit_cli_cleanup", r0a))); }, [&]() { return r0a; });
  [[maybe_unused]] const auto _x_th_1 = al_if(al_is_null(xa_cmod_xcmbigord(cmod)), [&]() { return r0; }, [&]() { return al_cons("rt_cstr_to_num", r0); });
  [[maybe_unused]] const auto _x_th_2 = xa_air_rt_scan_quos_roots(xa_cmod_xcmquos(cmod), nullptr, _x_th_1);
  return xa_air_m4b_bclo_target_fns(bclo_refs, bclo_tbl, _x_th_2);
}

/// True when the shaken runtime retains any SHA-256 routine that calls `rt_sha256_blocks_shani`.
// local
[[nodiscard]] AlVal xa_rt_shani_needed_p(auto rt_names) {
  return xa_air_m4b_rt_shani_needed_p(rt_names);
}

/// Emit minimal fallback stubs for shaken-out JIT/sandbox CLI entrypoints (`rt_sandbox_worker_main`, `rt_w2s_jit_cli_*`) in non-JIT M4b builds.
/// `rt-names` is the name -> t membership map of the kept runtime routines.
[[nodiscard]] AlVal xa_air_m4b_nonjit_stubs_ir(auto rt_names) {
  const auto a0 = nullptr;
  const auto a1 = [&]() -> AlVal {
    if (al_is_null(xa_sb_has_p("rt_sandbox_worker_main", rt_names))) {
      return xa_asm(
        a0,
        label("rt_sandbox_worker_main"),
        mov_ri(int64_t{7}, int64_t{1}),
        mov_ri(int64_t{0}, int64_t{231}),
        syscall()
      );
    } else {
      return a0;
    }
  }();
  const auto a2 = [&]() -> AlVal {
    if (!(al_truthy(xa_sb_has_p("rt_w2s_jit_cli_exec", rt_names)) ||
      al_truthy(xa_sb_has_p("rt_aot_jit_cli_exec", rt_names)))) {
      return xa_asm(
        a1,
        label("rt_w2s_jit_cli_exec"),
        mov_ri(int64_t{7}, int64_t{1}),
        mov_ri(int64_t{0}, int64_t{231}),
        syscall()
      );
    } else {
      return a1;
    }
  }();
  const auto a3 = al_if(al_is_null(xa_sb_has_p("rt_w2s_jit_cli_cleanup", rt_names)), [&]() { return xa_asm(a2, label("rt_w2s_jit_cli_cleanup"), ret()); }, [&]() { return a2; });
  const auto base = al_reverse(xa_air_m4b_standalone_jit_stubs(xa_air_rt_standalone_jit_alts(), rt_names, a3));
  const auto with_shani = al_if(al_truthy(xa_rt_shani_needed_p(rt_names)), [&]() { return xa_append_fast(base, al_reverse(xa_air_m4b_tramp_shani_only_ir(nullptr))); }, [&]() { return base; });
  const auto with_aead = al_if(al_truthy(xa_rt_aead_needed_p(rt_names)), [&]() { return xa_append_fast(with_shani, xa_rt_aead_x64_ir()); }, [&]() { return with_shani; });
  const auto with_ecc = al_if(al_truthy(xa_rt_ecc_needed_p(rt_names)), [&]() { return xa_append_fast(with_aead, xa_rt_ecc_x64_ir()); }, [&]() { return with_aead; });
  const auto with_modexp = al_if(al_truthy(xa_rt_modexp_needed_p(rt_names)), [&]() { return xa_append_fast(with_ecc, xa_rt_modexp_x64_ir()); }, [&]() { return with_ecc; });
  if (al_truthy(xa_rt_ffi_bmi2_needed_p(rt_names))) {
    return xa_append_fast(with_modexp, xa_rt_ffi_bmi2_x64_ir());
  } else {
    return with_modexp;
  }
}

/// Emit the 16 `rt_err_i64_r0..15` compatibility stubs jumping to `rt_err_not_num` for JIT-emitted code in M4b binaries.
[[nodiscard]] AlVal xa_air_m4b_jit_err_i64_stubs(auto i, auto acc) {
  if (i > int64_t{15}) {
    return acc;
  } else {
    return xa_air_m4b_jit_err_i64_stubs(
      (i + int64_t{1}),
      xa_asm(acc, label(al_cat("rt_err_i64_r", al_str(i))), jmp("rt_err_not_num"))
    );
  }
}

/// Emit JIT runtime compatibility bridges (`rt_bytes_notstr`, `rt_cons_slow`, `rt_f64_xmm0_to_int`, `rt_err_i64_r*`) and AEAD + ECC HW leaves for M4b.
[[nodiscard]] AlVal xa_air_m4b_jit_compat_ir() {
  return xa_append_fast(
    al_reverse(xa_air_m4b_jit_err_i64_stubs(
      int64_t{0},
      xa_asm(
        nullptr,
        label("rt_bytes_notstr"),
        jmp("rt_err_not_str"),
        label("rt_f64_xmm0_to_int"),
        movq_rx(int64_t{1}, int64_t{0}),
        shr_ri(int64_t{1}, int64_t{52}),
        and_ri(int64_t{1}, int64_t{2047}),
        cmp_ri(int64_t{1}, int64_t{2047}),
        jcc("e", "rt_err_type"),
        cvttsd2si_rx(int64_t{7}, int64_t{0}),
        mov_ri(int64_t{1}, int64_t{1}),
        shl_ri(int64_t{1}, int64_t{63}),
        cmp_rr(int64_t{7}, int64_t{1}),
        jcc("ne", "rt_i64_to_val"),
        movq_rx(int64_t{1}, int64_t{0}),
        mov_ri(int64_t{2}, int64_t{50144}),
        shl_ri(int64_t{2}, int64_t{48}),
        cmp_rr(int64_t{1}, int64_t{2}),
        jcc("ne", "rt_err_type"),
        jmp("rt_i64_to_val")
      )
    )),
    xa_append_fast(
      al_reverse(xa_air_m4b_tramp_shani_only_ir(nullptr)),
      xa_append_fast(
        xa_rt_aead_x64_ir(),
        xa_append_fast(
          xa_rt_ecc_x64_ir(),
          xa_append_fast(xa_rt_modexp_x64_ir(), xa_rt_ffi_bmi2_x64_ir())
        )
      )
    )
  );
}

/// Append unseen string references from `xs` into `acc` while updating the deduplication map `seen`.
[[nodiscard]] AlVal xa_air_m4b_dedup_refs_loop(auto xs, auto seen, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(seen, acc);
  } else {
    const auto x = al_head(xs);
    if (al_is_str(x) && al_is_null(xa_sb_get(x, seen))) {
      return xa_air_m4b_dedup_refs_loop(al_tail(xs), xa_sb_put(x, true, seen), al_cons(x, acc));
    } else {
      return xa_air_m4b_dedup_refs_loop(al_tail(xs), seen, acc);
    }
  }
}

/// Scan newly prepended prefix `[cur .. stop)` of a bclo accumulator for full-runtime references in O(delta).
// local
[[nodiscard]] AlVal xa_air_m4b_any_full_rt_until_p(auto cur, auto stop) {
  if (al_is_null(cur) || al_eq(cur, stop)) {
    return nullptr;
  } else if (al_truthy(xa_air_m4b_full_runtime_ref_p(al_head(cur)))) {
    return true;
  } else {
    return xa_air_m4b_any_full_rt_until_p(al_tail(cur), stop);
  }
}

/// Lower one fused worker chunk `hfuncs` through H-opt -> H2L -> L-opt -> optional `--profile` fid tag,
/// collecting runtime-shaker refs, builtin-closure refs (or raw `"rt_clo_*"` candidates when `bclo-tbl` is `'raw`),
/// optional `hrel` param metadata (`meta`), and JIT usage. Returns `(list lfuncs jit bseen bacc rt-acc meta)`.
// local
[[nodiscard]] AlVal xa_air_m4b_par_fused_lower_loop(auto hfuncs, auto data_kinds, auto bclo_tbl, auto jit_p, auto bclo_seen, auto bclo_acc, auto rt_seen, auto rt_acc, auto pctx, auto kd_ctx, auto meta, auto acc) {
  if (al_is_null(hfuncs)) {
    return al_list(al_reverse(acc), jit_p, bclo_seen, bclo_acc, rt_acc, meta);
  } else {
    const auto it = al_head(hfuncs);
    const auto afn2 = [&]() -> AlVal {
      if (al_eq(al_head(it), al_sym("ptw-l"))) {
        return xa_air_opt_kd_apply_one(al_tail(it), kd_ctx);
      } else {
        return xa_air_opt_kd_apply_one(
          xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(it, data_kinds), data_kinds),
          kd_ctx
        );
      }
    }();
    const auto meta1 = al_if(al_is_null(meta), [&]() { return nullptr; }, [&]() { return xa_air_m4b_hrel_meta_push(afn2, kd_ctx, meta); });
    const auto afn3 = al_if(al_eq(al_head(it), al_sym("ptw-l")), [&]() { return xa_air_m4b_opt_l_fn_post_ro(afn2, nullptr); }, [&]() { return xa_air_m4b_opt_l_fn(afn2); });
    const auto afn4 = al_if(al_is_null(pctx), [&]() { return afn3; }, [&]() { return xa_air_attach_prof_fid_one(afn3, al_head(pctx), al_tail(pctx)); });
    const auto blks = xa_air_fn_blocks(afn3);
    const auto nb = xa_air_v_nblks(blks);
    const auto fn_refs = al_if(al_truthy(jit_p), [&]() { return nullptr; }, [&]() { return xa_air_rt_shake_scan_blks(blks, int64_t{0}, nb, nullptr); });
    const auto br = al_if(al_truthy(jit_p), [&]() { return al_cons(bclo_seen, bclo_acc); }, [&]() { return xa_air_m4b_collect_blks_bclos(blks, nb, bclo_tbl, bclo_seen, bclo_acc); });
    const auto nb_seen = al_head(br);
    const auto nb_acc = al_tail(br);
    const auto jit1 = al_or(
      jit_p,
      [&]() -> AlVal {
        return al_or(
          xa_air_rt_jit_fn_name_p(xa_air_fn_name(afn3)),
          [&]() -> AlVal {
            return al_or(
              xa_air_m4b_any_full_runtime_ref_p(fn_refs),
              [&]() -> AlVal {
                return xa_air_m4b_any_full_rt_until_p(nb_acc, bclo_acc);
              }
            );
          }
        );
      }
    );
    const auto rr = al_if(al_truthy(jit1), [&]() { return al_cons(rt_seen, rt_acc); }, [&]() { return xa_air_m4b_dedup_refs_loop(fn_refs, rt_seen, rt_acc); });
    return xa_air_m4b_par_fused_lower_loop(
      al_tail(hfuncs),
      data_kinds,
      bclo_tbl,
      jit1,
      nb_seen,
      nb_acc,
      al_head(rr),
      al_tail(rr),
      pctx,
      kd_ctx,
      meta1,
      al_cons(afn4, acc)
    );
  }
}

/// Compile and stream already-lowered chunk `lfuncs` with chunk-wide GC and no-heap-regs facts.
// local
[[nodiscard]] AlVal xa_air_m4b_par_fused_be_loop(auto lfuncs, auto fn_lbl_map, auto data_map, auto mod, auto sst, auto sdefs, auto target, auto nogc_fns, auto nhr_ctx) {
  if (al_is_null(lfuncs)) {
    return al_list(mod, sst, sdefs);
  } else {
    const auto res = xa_be_x64_compile_fn_with_facts_nhr(
      al_head(lfuncs),
      fn_lbl_map,
      data_map,
      mod,
      nullptr,
      nullptr,
      target,
      nullptr,
      nogc_fns,
      nhr_ctx
    );
    if (al_truthy(xa_air_err_p(res))) {
      throw std::runtime_error(al_str(al_tail(res)));
    } else {
      const auto payload = al_tail(res);
      const auto ir_list = al_nth(int64_t{0}, payload);
      const auto new_mod = al_nth(int64_t{1}, payload);
      const auto opt0 = xa_peephole_o2(ir_list);
      const auto nq = xa_cmod_xcmquos(new_mod);
      const auto qsl = al_if(al_eq(nq, xa_cmod_xcmquos(mod)), [&]() { return nullptr; }, [&]() { return xa_qs_new_lbls(nq, xa_cmod_xcmquos(mod), new_mod, nullptr); });
      const auto opt = al_if(al_is_null(qsl), [&]() { return opt0; }, [&]() { return xa_qs_rewrite_ir(opt0, qsl, nullptr); });
      const auto streamed = xa_par_stream_fn(opt, sst, sdefs);
      const auto nsst = al_head(streamed);
      const auto nsdefs = al_tail(streamed);
      return xa_air_m4b_par_fused_be_loop(
        al_tail(lfuncs),
        fn_lbl_map,
        data_map,
        xa_par_reset_code(new_mod),
        nsst,
        nsdefs,
        target,
        nogc_fns,
        nhr_ctx
      );
    }
  }
}

/// Fast 1-pass streaming fused M4b worker loop for known full-JIT builds (`jit-p` already true, `meta` nil), skipping dead
/// runtime-shaker and builtin-closure scans per function while preserving exact output code and quote rewrites.
// local
[[nodiscard]] AlVal xa_air_m4b_par_fused_stream_jit_loop(auto hfuncs, auto data_kinds, auto fn_lbl_map, auto data_map, auto mod, auto sst, auto sdefs, auto target, auto ptw_nogc, auto nhr_ctx, auto bclo_seen, auto bclo_acc, auto rt_acc, auto pctx, auto kd_ctx) {
  if (al_is_null(hfuncs)) {
    return al_list(mod, sst, sdefs, true, bclo_seen, bclo_acc, rt_acc, nullptr);
  } else {
    const auto it = al_head(hfuncs);
    const auto afn2 = [&]() -> AlVal {
      if (al_eq(al_head(it), al_sym("ptw-l"))) {
        if (al_is_null(kd_ctx)) {
          return al_tail(it);
        } else {
          return xa_air_opt_kd_apply_one(al_tail(it), kd_ctx);
        }
      } else {
        const auto l0 = xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(it, data_kinds), data_kinds);
        if (al_is_null(kd_ctx)) {
          return l0;
        } else {
          return xa_air_opt_kd_apply_one(l0, kd_ctx);
        }
      }
    }();
    const auto afn3 = al_if(al_eq(al_head(it), al_sym("ptw-l")), [&]() { return xa_air_m4b_opt_l_fn_post_ro(afn2, nullptr); }, [&]() { return xa_air_m4b_opt_l_fn(afn2); });
    const auto afn4 = al_if(al_is_null(pctx), [&]() { return afn3; }, [&]() { return xa_air_attach_prof_fid_one(afn3, al_head(pctx), al_tail(pctx)); });
    const auto res = xa_be_x64_compile_fn_with_facts_nhr(
      afn4,
      fn_lbl_map,
      data_map,
      mod,
      nullptr,
      nullptr,
      target,
      nullptr,
      ptw_nogc,
      nhr_ctx
    );
    if (al_truthy(xa_air_err_p(res))) {
      throw std::runtime_error(al_str(al_tail(res)));
    } else {
      const auto payload = al_tail(res);
      const auto ir_list = al_nth(int64_t{0}, payload);
      const auto new_mod = al_nth(int64_t{1}, payload);
      const auto opt0 = xa_peephole_o2(ir_list);
      const auto nq = xa_cmod_xcmquos(new_mod);
      const auto qsl = al_if(al_eq(nq, xa_cmod_xcmquos(mod)), [&]() { return nullptr; }, [&]() { return xa_qs_new_lbls(nq, xa_cmod_xcmquos(mod), new_mod, nullptr); });
      const auto opt = al_if(al_is_null(qsl), [&]() { return opt0; }, [&]() { return xa_qs_rewrite_ir(opt0, qsl, nullptr); });
      const auto streamed = xa_par_stream_fn(opt, sst, sdefs);
      return xa_air_m4b_par_fused_stream_jit_loop(
        al_tail(hfuncs),
        data_kinds,
        fn_lbl_map,
        data_map,
        xa_par_reset_code(new_mod),
        al_head(streamed),
        al_tail(streamed),
        target,
        ptw_nogc,
        nhr_ctx,
        bclo_seen,
        bclo_acc,
        rt_acc,
        pctx,
        kd_ctx
      );
    }
  }
}

/// Streaming 1-pass fused M4b worker loop for large chunks (>128 fns): drops each AIR-L function immediately after
/// codegen so nursery/GC pressure stays O(1), while forwarding whole-PTW `ptw-nogc` + `nhr-ctx` facts.
// local
[[nodiscard]] AlVal xa_air_m4b_par_fused_stream_loop(auto hfuncs, auto data_kinds, auto fn_lbl_map, auto data_map, auto bclo_tbl, auto mod, auto sst, auto sdefs, auto target, auto ptw_nogc, auto nhr_ctx, auto jit_p, auto bclo_seen, auto bclo_acc, auto rt_seen, auto rt_acc, auto pctx, auto kd_ctx, auto meta) {
  if (al_is_null(hfuncs)) {
    return al_list(mod, sst, sdefs, jit_p, bclo_seen, bclo_acc, rt_acc, meta);
  } else if (al_truthy(jit_p) && al_is_null(meta)) {
    return xa_air_m4b_par_fused_stream_jit_loop(
      hfuncs,
      data_kinds,
      fn_lbl_map,
      data_map,
      mod,
      sst,
      sdefs,
      target,
      ptw_nogc,
      nhr_ctx,
      bclo_seen,
      bclo_acc,
      rt_acc,
      pctx,
      kd_ctx
    );
  } else {
    const auto it = al_head(hfuncs);
    const auto afn2 = [&]() -> AlVal {
      if (al_eq(al_head(it), al_sym("ptw-l"))) {
        return xa_air_opt_kd_apply_one(al_tail(it), kd_ctx);
      } else {
        return xa_air_opt_kd_apply_one(
          xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(it, data_kinds), data_kinds),
          kd_ctx
        );
      }
    }();
    const auto meta1 = al_if(al_is_null(meta), [&]() { return nullptr; }, [&]() { return xa_air_m4b_hrel_meta_push(afn2, kd_ctx, meta); });
    const auto afn3 = al_if(al_eq(al_head(it), al_sym("ptw-l")), [&]() { return xa_air_m4b_opt_l_fn_post_ro(afn2, nullptr); }, [&]() { return xa_air_m4b_opt_l_fn(afn2); });
    const auto afn4 = al_if(al_is_null(pctx), [&]() { return afn3; }, [&]() { return xa_air_attach_prof_fid_one(afn3, al_head(pctx), al_tail(pctx)); });
    const auto blks = xa_air_fn_blocks(afn3);
    const auto nb = xa_air_v_nblks(blks);
    const auto fn_refs = al_if(al_truthy(jit_p), [&]() { return nullptr; }, [&]() { return xa_air_rt_shake_scan_blks(blks, int64_t{0}, nb, nullptr); });
    const auto br = al_if(al_truthy(jit_p), [&]() { return al_cons(bclo_seen, bclo_acc); }, [&]() { return xa_air_m4b_collect_blks_bclos(blks, nb, bclo_tbl, bclo_seen, bclo_acc); });
    const auto nb_seen = al_head(br);
    const auto nb_acc = al_tail(br);
    const auto jit1 = al_or(
      jit_p,
      [&]() -> AlVal {
        return al_or(
          xa_air_rt_jit_fn_name_p(xa_air_fn_name(afn3)),
          [&]() -> AlVal {
            return al_or(
              xa_air_m4b_any_full_runtime_ref_p(fn_refs),
              [&]() -> AlVal {
                return xa_air_m4b_any_full_rt_until_p(nb_acc, bclo_acc);
              }
            );
          }
        );
      }
    );
    const auto rr = al_if(al_truthy(jit1), [&]() { return al_cons(rt_seen, rt_acc); }, [&]() { return xa_air_m4b_dedup_refs_loop(fn_refs, rt_seen, rt_acc); });
    const auto afn4b = [&]() -> AlVal {
      if ((!al_truthy(jit_p)) &&
        (!al_truthy(jit1)) &&
        (!al_is_null(kd_ctx)) &&
        al_is_null(xa_cmod_sandbox_p(mod))) {
        return xa_air_opt_no_sb2_fn(afn4);
      } else {
        return afn4;
      }
    }();
    const auto res = xa_be_x64_compile_fn_with_facts_nhr(
      afn4b,
      fn_lbl_map,
      data_map,
      mod,
      nullptr,
      nullptr,
      target,
      nullptr,
      ptw_nogc,
      nhr_ctx
    );
    if (al_truthy(xa_air_err_p(res))) {
      throw std::runtime_error(al_str(al_tail(res)));
    } else {
      const auto payload = al_tail(res);
      const auto ir_list = al_nth(int64_t{0}, payload);
      const auto new_mod = al_nth(int64_t{1}, payload);
      const auto opt0 = xa_peephole_o2(ir_list);
      const auto nq = xa_cmod_xcmquos(new_mod);
      const auto qsl = al_if(al_eq(nq, xa_cmod_xcmquos(mod)), [&]() { return nullptr; }, [&]() { return xa_qs_new_lbls(nq, xa_cmod_xcmquos(mod), new_mod, nullptr); });
      const auto opt = al_if(al_is_null(qsl), [&]() { return opt0; }, [&]() { return xa_qs_rewrite_ir(opt0, qsl, nullptr); });
      const auto streamed = xa_par_stream_fn(opt, sst, sdefs);
      return xa_air_m4b_par_fused_stream_loop(
        al_tail(hfuncs),
        data_kinds,
        fn_lbl_map,
        data_map,
        bclo_tbl,
        xa_par_reset_code(new_mod),
        al_head(streamed),
        al_tail(streamed),
        target,
        ptw_nogc,
        nhr_ctx,
        jit1,
        nb_seen,
        nb_acc,
        al_head(rr),
        al_tail(rr),
        pctx,
        kd_ctx,
        meta1
      );
    }
  }
}

/// Union two optional string-set maps (`a` and `b`), returning nil when both are empty.
// local
[[nodiscard]] AlVal xa_air_m4b_union_sets(auto a, auto b) {
  if (al_is_null(a)) {
    return b;
  } else if (al_is_null(b)) {
    return a;
  } else {
    return xa_air_m4b_union_keys(al_map_keys(b), a);
  }
}

// local
[[nodiscard]] AlVal xa_air_m4b_union_keys(auto ks, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_air_m4b_union_keys(al_tail(ks), al_put(acc, al_head(ks), true));
  }
}

/// Merge chunk-local `nhr-ctx` with precomputed whole-PTW `nhr-m` (`nil` or map).
// local
[[nodiscard]] AlVal xa_air_m4b_merge_nhr_ctx(auto nhr_ctx, auto ptw_nhr, auto target) {
  if (al_is_null(ptw_nhr)) {
    return nhr_ctx;
  } else if (al_is_pair(nhr_ctx) && al_truthy(xa_cmod_map_p(al_head(nhr_ctx)))) {
    return al_cons(xa_air_m4b_union_sets(al_head(nhr_ctx), ptw_nhr), al_tail(nhr_ctx));
  } else {
    return al_cons(ptw_nhr, xa_air_ra_target_x64_for_nhr(target));
  }
}

/// Fused M4b worker inner loop with optional precomputed whole-PTW facts and optional `hrel` metadata capture (`want-meta`).
[[nodiscard]] AlVal xa_air_m4b_par_fused_chunk_loop_meta(auto hfuncs, auto data_kinds, auto fn_lbl_map, auto data_map, auto bclo_tbl, auto mod, auto sst, auto sdefs, auto target, auto jit_p, auto bclo_seen, auto bclo_acc, auto rt_seen, auto rt_acc, auto pctx, auto kd_ctx, auto ptw_facts, auto want_meta) {
  const auto ptw_nogc = al_if(al_is_pair(ptw_facts), [&]() { return al_head(ptw_facts); }, [&]() { return nullptr; });
  const auto ptw_nhr = al_if(al_is_pair(ptw_facts), [&]() { return al_tail(ptw_facts); }, [&]() { return nullptr; });
  const auto meta0 = al_if(al_truthy(want_meta), [&]() { return al_list(al_sym("meta")); }, [&]() { return nullptr; });
  if (xa_list_len(hfuncs) > int64_t{128}) {
    return xa_air_m4b_par_fused_stream_loop(
      hfuncs,
      data_kinds,
      fn_lbl_map,
      data_map,
      bclo_tbl,
      mod,
      sst,
      sdefs,
      target,
      ptw_nogc,
      al_if(al_is_null(ptw_nhr), [&]() { return al_cons(al_sym("local"), xa_air_ra_target_x64_for_nhr(target)); }, [&]() { return al_cons(ptw_nhr, xa_air_ra_target_x64_for_nhr(target)); }),
      jit_p,
      bclo_seen,
      bclo_acc,
      rt_seen,
      rt_acc,
      pctx,
      kd_ctx,
      meta0
    );
  } else {
    const auto lr = xa_air_m4b_par_fused_lower_loop(
      hfuncs,
      data_kinds,
      bclo_tbl,
      jit_p,
      bclo_seen,
      bclo_acc,
      rt_seen,
      rt_acc,
      pctx,
      kd_ctx,
      meta0,
      nullptr
    );
    const auto lfuncs0 = al_nth(int64_t{0}, lr);
    const auto lfuncs = [&]() -> AlVal {
      if ((!al_truthy(jit_p)) &&
        (!(al_truthy(al_nth(int64_t{1}, lr)))) &&
        (!al_is_null(kd_ctx)) &&
        al_is_null(xa_cmod_sandbox_p(mod))) {
        return xa_air_opt_no_sb2_fns(lfuncs0, nullptr);
      } else {
        return lfuncs0;
      }
    }();
    const auto nogc_fns = xa_air_m4b_union_sets(xa_be_x64_compute_nogc_fns(lfuncs), ptw_nogc);
    const auto nhr_ctx = xa_air_m4b_merge_nhr_ctx(xa_be_x64_mk_nhr_ctx(lfuncs, target), ptw_nhr, target);
    const auto br = xa_air_m4b_par_fused_be_loop(
      lfuncs,
      fn_lbl_map,
      data_map,
      mod,
      sst,
      sdefs,
      target,
      nogc_fns,
      nhr_ctx
    );
    return al_list(
      al_nth(int64_t{0}, br),
      al_nth(int64_t{1}, br),
      al_nth(int64_t{2}, br),
      al_nth(int64_t{1}, lr),
      al_nth(int64_t{2}, lr),
      al_nth(int64_t{3}, lr),
      al_nth(int64_t{4}, lr),
      al_nth(int64_t{5}, lr)
    );
  }
}

/// Fused M4b worker inner loop with optional precomputed whole-PTW `(ptw-nogc . ptw-nhr)` facts.
[[nodiscard]] AlVal xa_air_m4b_par_fused_chunk_loop_ex(auto hfuncs, auto data_kinds, auto fn_lbl_map, auto data_map, auto bclo_tbl, auto mod, auto sst, auto sdefs, auto target, auto jit_p, auto bclo_seen, auto bclo_acc, auto rt_seen, auto rt_acc, auto pctx, auto kd_ctx, auto ptw_facts) {
  return xa_air_m4b_par_fused_chunk_loop_meta(
    hfuncs,
    data_kinds,
    fn_lbl_map,
    data_map,
    bclo_tbl,
    mod,
    sst,
    sdefs,
    target,
    jit_p,
    bclo_seen,
    bclo_acc,
    rt_seen,
    rt_acc,
    pctx,
    kd_ctx,
    ptw_facts,
    nullptr
  );
}

/// Fused M4b worker inner loop (wrapper without precomputed PTW facts).
[[nodiscard]] AlVal xa_air_m4b_par_fused_chunk_loop(auto hfuncs, auto data_kinds, auto fn_lbl_map, auto data_map, auto bclo_tbl, auto mod, auto sst, auto sdefs, auto target, auto jit_p, auto bclo_seen, auto bclo_acc, auto rt_seen, auto rt_acc, auto pctx, auto kd_ctx) {
  return xa_air_m4b_par_fused_chunk_loop_ex(
    hfuncs,
    data_kinds,
    fn_lbl_map,
    data_map,
    bclo_tbl,
    mod,
    sst,
    sdefs,
    target,
    jit_p,
    bclo_seen,
    bclo_acc,
    rt_seen,
    rt_acc,
    pctx,
    kd_ctx,
    nullptr
  );
}

/// Whether source-level instrumentation requires preserving M4b calls as written.
[[nodiscard]] AlVal xa_air_m4b_no_inline_p(auto cmod, auto prof) {
  return al_or(
    prof,
    [&]() -> AlVal {
      return al_or(xa_cmod_trace_fn(cmod), [&]() -> AlVal { return xa_cmod_contracts_p(cmod); });
    }
  );
}

/// Find private inlinees using the -O2 inliner's 95-node AST screen, without admitting a self-recursive peel.
[[nodiscard]] AlVal xa_air_m4b_inline_candidates(auto names, auto funs, auto counts, auto utbl, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto name = al_head(names);
    const auto count = xa_o2_cc_get(name, counts);
    const auto rec = xa_sb_get_val(name, funs);
    const auto body = al_nth(int64_t{3}, rec);
    const auto uniq = al_tail(xa_uq_utbl_get(name, utbl));
    const auto cost = [&]() -> AlVal {
      if ((count > int64_t{0}) &&
        (count <= int64_t{3}) &&
        (al_nth(int64_t{1}, rec) <= int64_t{6}) &&
        al_is_pair(body) &&
        al_is_null(al_tail(body)) &&
        al_is_null(uniq)) {
        return xa_o2_inline_ast_loop(body, name, funs, int64_t{0}, int64_t{0}, int64_t{0});
      } else {
        return nullptr;
      }
    }();
    return xa_air_m4b_inline_candidates(
      al_tail(names),
      funs,
      counts,
      utbl,
      [&]() -> AlVal {
        if (al_truthy(cost) &&
          (al_nth(int64_t{1}, cost) == int64_t{0}) &&
          ((count == int64_t{1}) || (al_head(cost) <= int64_t{35}))) {
          return al_put(acc, name, count);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Thin inlinee screen over every definition the private screen did not pick: called at least once, non-recursive, at
/// most 8 parameters, none unique, and a single-form body of at most 16 AST nodes (accessor-style getters and the thin
/// wrappers a module exports over its private kernels). Maps a private name to 0 and any other name to -1; the lowered
/// body must still fit the thin AIR budget (`xa-air-m4b-thin-fits-p`).
// local
[[nodiscard]] AlVal xa_air_m4b_inline_thin_cands(auto names, auto funs, auto counts, auto utbl, auto privs, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto name = al_head(names);
    const auto rec = xa_sb_get_val(name, funs);
    const auto body = al_nth(int64_t{3}, rec);
    const auto cost = [&]() -> AlVal {
      if ((!(al_has(acc, name))) &&
        (xa_o2_cc_get(name, counts) > int64_t{0}) &&
        al_is_int(al_nth(int64_t{1}, rec)) &&
        (al_nth(int64_t{1}, rec) <= int64_t{8}) &&
        al_is_pair(body) &&
        al_is_null(al_tail(body)) &&
        al_is_null(al_tail(xa_uq_utbl_get(name, utbl)))) {
        return xa_o2_inline_ast_loop(body, name, funs, int64_t{0}, int64_t{0}, int64_t{0});
      } else {
        return nullptr;
      }
    }();
    return xa_air_m4b_inline_thin_cands(
      al_tail(names),
      funs,
      counts,
      utbl,
      privs,
      [&]() -> AlVal {
        if (al_truthy(cost) &&
          (al_nth(int64_t{1}, cost) == int64_t{0}) &&
          (al_head(cost) <= (al_truthy(xa_sb_has_p(name, privs)) ? int64_t{28} : int64_t{16}))) {
          return al_put(acc, name, (al_truthy(xa_sb_has_p(name, privs)) ? int64_t{0} : int64_t{-1}));
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Reuse the -O2 inliner's call-site cost estimate for private callees (count >= 1) and add the thin screen's entries
/// (0 for private, -1 for exported names). Dead-definition removal separately proves there are no references.
[[nodiscard]] AlVal xa_air_m4b_inline_plan(auto cmod) {
  const auto locals = xa_cmod_xcmlocals(cmod);
  const auto names = xa_cmod_xcmfunord(cmod);
  const auto exports = xa_build_name_set(xa_cmod_xcmexports(cmod), nullptr);
  const auto private_ = xa_air_m4b_inline_private(names, locals, exports, nullptr);
  const auto funs = xa_cmod_xcmfuns(cmod);
  const auto utbl = xa_cmod_utbl(cmod);
  const auto counts = xa_o2_cc_defuns(names, funs, xa_o2_cc_scan(xa_cmod_xcmtops(cmod), "", funs, AlMap{}));
  return xa_air_m4b_inline_thin_cands(
    names,
    funs,
    counts,
    utbl,
    xa_build_name_set(private_, nullptr),
    al_if(al_is_null(private_), [&]() { return AlMap{}; }, [&]() { return xa_air_m4b_inline_candidates(private_, funs, counts, utbl, AlMap{}); })
  );
}

/// Collect only private definitions which are not named in an explicit export list.
[[nodiscard]] AlVal xa_air_m4b_inline_private(auto names, auto locals, auto exports, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto name = al_head(names);
    return xa_air_m4b_inline_private(
      al_tail(names),
      locals,
      exports,
      al_if((al_truthy(xa_sb_get_val(name, locals)) && (!(al_truthy(xa_sb_has_p(name, exports))))), [&]() { return al_cons(name, acc); }, [&]() { return acc; })
    );
  }
}

/// Reject context-sensitive ops and ownership facts before reusing the AIR-H instruction cloner.
[[nodiscard]] AlVal xa_air_m4b_inline_safe_insts(auto insts, auto i, auto n, auto vt, auto kinds) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_at(insts, i);
    const auto op = xa_air_inst_op(ins);
    return al_and(
      (!(al_equal(op, "h.catch.enter") ||
        al_equal(op, "h.catch.exit") ||
        al_equal(op, "h.arena.enter") ||
        al_equal(op, "h.arena.exit") ||
        al_equal(op, "h.clo.new") ||
        al_equal(op, "h.case") ||
        al_equal(op, "call.clo") ||
        al_equal(op, "h.mv.call") ||
        (al_equal(op, "call.rt") &&
          al_truthy(xa_air_v_fbip_rt_p(xa_air_v_callee_name(xa_air_inst_args(ins))))))),
      [&]() -> AlVal {
        return al_and(
          (!al_truthy(xa_air_v_is_consuming_p(ins))),
          [&]() -> AlVal {
            return al_and(
              (!(al_truthy(xa_air_v_has_fact_p(xa_air_inst_facts(ins), "unique")))),
              [&]() -> AlVal {
                return al_and(
                  (!(al_truthy(xa_air_opt_h_inline_dsts_unique_p(xa_air_inst_dsts(ins), vt)))),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_m4b_inline_data_ok_p(xa_air_inst_args(ins), kinds),
                      [&]() -> AlVal {
                        return xa_air_m4b_inline_safe_insts(insts, al_fx_add(i, int64_t{1}), n, vt, kinds);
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

/// `xa-air-opt-h-inline-data-ok-p` that also admits a boxed `f64` literal (immutable shared data, as the single M4b data
/// list makes every label module-wide), so an `f64` kernel comparing against `0.0` stays inlinable.
// local
[[nodiscard]] AlVal xa_air_m4b_inline_data_ok_p(auto args, auto kinds) {
  if (al_is_null(args)) {
    return true;
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-data")) &&
    al_equal(al_get(kinds, al_str(xa_air_v_op_arg1(al_head(args)))), "f64")) {
    return xa_air_m4b_inline_data_ok_p(al_tail(args), kinds);
  } else if (al_truthy(xa_air_opt_h_inline_data_ok_p(al_list(al_head(args)), kinds))) {
    return xa_air_m4b_inline_data_ok_p(al_tail(args), kinds);
  } else {
    return nullptr;
  }
}

/// Normalize a fixed-width forwarding tail call so each cloned exit can jump to the caller's continuation.
[[nodiscard]] AlVal xa_air_m4b_inline_returning_block(auto blk, auto sigs, auto nrets, auto rets, auto used, auto next) {
  const auto term = xa_air_blk_term(blk);
  const auto args = xa_air_term_args(term);
  const auto op = xa_air_term_op(term);
  const auto sig = al_if(al_equal(op, "tailcall"), [&]() { return xa_sb_get_val(xa_air_v_callee_name(args), sigs); }, [&]() { return nullptr; });
  const auto tret = al_if((al_truthy(sig) && (xa_list_len(sig) > int64_t{5}) && al_is_pair(al_nth(int64_t{5}, sig))), [&]() { return al_tail(al_nth(int64_t{5}, sig)); }, [&]() { return "val"; });
  if (!al_truthy(xa_air_v_tailcall_op_p(op))) {
    return al_cons(blk, next);
  } else if (al_truthy(sig) &&
    al_is_null(xa_air_term_attrs(term)) &&
    (al_nth(int64_t{1}, sig) == nrets) &&
    (((nrets == int64_t{1}) && al_equal(tret, al_head(rets))) ||
      ((nrets > int64_t{1}) && al_truthy(al_nth(int64_t{4}, sig))))) {
    const auto fr = xa_air_m4b_inline_results(rets, used, next, nullptr);
    const auto dsts = al_head(fr);
    const auto c = xa_air_mk_inst(
      dsts,
      "call",
      args,
      xa_air_m4b_inline_call_facts(sig, nrets, tret),
      xa_air_term_src(term),
      al_if((nrets > int64_t{1}), [&]() { return al_list(al_list("mv-exact", true)); }, [&]() { return nullptr; })
    );
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = xa_air_list_to_vec(al_reverse(al_cons(c, xa_air_opt_vec_to_rev_list(insts, int64_t{0}, al_len(insts), nullptr))));
    const auto ret = xa_air_mk_term(
      "ret",
      xa_air_m4b_inline_result_ops(dsts, nullptr),
      xa_air_term_src(term),
      nullptr
    );
    return al_cons(xa_air_mk_blk(
      xa_air_blk_id(blk),
      xa_air_blk_name(blk),
      xa_air_blk_params(blk),
      ni,
      ret,
      xa_air_blk_attrs(blk)
    ), al_tail(fr));
  } else {
    return nullptr;
  }
}

/// The fact a normalized single-value `val` tail call's result carries: the one its target's single return guard proves
/// (as `xa-air-l-emit-call1` gives every direct call), so a join of an inlined chain keeps the result's `f64` kind.
// local
[[nodiscard]] AlVal xa_air_m4b_inline_call_facts(auto sig, auto nrets, auto tret) {
  const auto rg = al_if(((nrets == int64_t{1}) && al_equal(tret, "val")), [&]() { return al_nth(int64_t{3}, sig); }, [&]() { return nullptr; });
  const auto f = al_if((al_is_pair(rg) && al_is_null(al_tail(rg))), [&]() { return xa_air_l_retguard_fact(al_head(rg)); }, [&]() { return nullptr; });
  if (al_is_null(f)) {
    return nullptr;
  } else {
    return al_list(f);
  }
}

/// Make collision-free AIR destinations preserving exact return types for a fixed-width tail call.
[[nodiscard]] AlVal xa_air_m4b_inline_results(auto rets, auto used, auto next, auto acc) {
  if (al_is_null(rets)) {
    return al_cons(al_reverse(acc), next);
  } else {
    const auto fr = xa_air_opt_fresh_var("inlret", next, used);
    return xa_air_m4b_inline_results(
      al_tail(rets),
      used,
      al_tail(fr),
      al_cons(al_list(al_head(fr), al_head(rets)), acc)
    );
  }
}

/// Project SSA variables from a fixed-width result list.
[[nodiscard]] AlVal xa_air_m4b_inline_result_ops(auto dsts, auto acc) {
  if (al_is_null(dsts)) {
    return al_reverse(acc);
  } else {
    return xa_air_m4b_inline_result_ops(
      al_tail(dsts),
      al_cons(al_list(al_sym("var"), al_head(al_head(dsts))), acc)
    );
  }
}

/// Validate an acyclic lowered body and normalize its fixed-width exits for the existing AIR cloner.
[[nodiscard]] AlVal xa_air_m4b_inline_callee_blocks(auto blocks, auto i, auto n, auto vt, auto kinds, auto sigs, auto nrets, auto rets, auto next, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto blk = al_at(blocks, i);
    const auto ins = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    const auto op = xa_air_term_op(term);
    if ((!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) &&
      al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_blk_params(blk), vt)) &&
      al_truthy(xa_air_m4b_inline_safe_insts(ins, int64_t{0}, al_len(ins), vt, kinds)) &&
      al_truthy([&]() -> AlVal {
        if (al_equal(op, "ret")) {
          return (al_is_null(xa_air_term_attrs(term)) && (xa_list_len(xa_air_term_args(term)) == nrets));
        } else {
          return al_or(
            al_equal(op, "jump"),
            [&]() -> AlVal {
              return al_or(
                al_equal(op, "br"),
                [&]() -> AlVal {
                  return al_or(
                    al_equal(op, "switch"),
                    [&]() -> AlVal {
                      return al_or(al_equal(op, "trap"), [&]() -> AlVal { return xa_air_v_tailcall_op_p(op); });
                    }
                  );
                }
              );
            }
          );
        }
      }())) {
      const auto r = xa_air_m4b_inline_returning_block(blk, sigs, nrets, rets, vt, next);
      if (al_truthy(r)) {
        return xa_air_m4b_inline_callee_blocks(
          blocks,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          kinds,
          sigs,
          nrets,
          rets,
          al_tail(r),
          al_cons(al_head(r), acc)
        );
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Index private fixed-width callees with bounded, acyclic AIR bodies; keep all of their lowered type checks. A callee
/// must also pass xa-air-m4b-inline-capfree-p (`fmap` maps names to functions), so a clone never moves a capability.
[[nodiscard]] AlVal xa_air_m4b_inline_air_candidates(auto fns, auto plan, auto sigs, auto kinds, auto fmap, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    const auto name = xa_air_fn_name(fn);
    const auto sig = al_if(al_has(plan, name), [&]() { return xa_sb_get_val(name, sigs); }, [&]() { return nullptr; });
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    const auto rets = xa_air_fn_rets(fn);
    const auto nrets = al_if(al_truthy(sig), [&]() { return al_nth(int64_t{1}, sig); }, [&]() { return int64_t{0}; });
    const auto new_ = [&]() -> AlVal {
      if (al_truthy(sig) &&
        (nrets > int64_t{0}) &&
        (xa_list_len(rets) == nrets) &&
        ((nrets == int64_t{1}) || al_truthy(al_nth(int64_t{4}, sig))) &&
        (nb <= int64_t{16}) &&
        (xa_air_fn_caps(fn) == int64_t{0}) &&
        (!al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(fn))) &&
        al_truthy(xa_air_opt_h_inline_acyclic_p(blocks, xa_air_fn_blkidx(fn))) &&
        al_truthy(xa_air_m4b_inline_capfree_p(fn, fmap))) {
        return xa_air_m4b_inline_callee_blocks(
          blocks,
          int64_t{0},
          nb,
          xa_air_fn_valtbl(fn),
          kinds,
          sigs,
          nrets,
          rets,
          int64_t{0},
          nullptr
        );
      } else {
        return nullptr;
      }
    }();
    return xa_air_m4b_inline_air_candidates(
      al_tail(fns),
      plan,
      sigs,
      kinds,
      fmap,
      al_if(al_truthy(new_), [&]() { return al_put(acc, name, xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(new_))); }, [&]() { return acc; })
    );
  }
}

/// True when `fn` is pure under an empty capability grant: the AIR verifier's capability walk (xa-air-v-caps-eff-blks,
/// zero caps, unprivileged) finds no `(cap ...)` / `(caps ...)` attribute, privileged op, unproven-pure dynamic call or
/// call of a function holding a capability (`fmap` maps names to functions). Inlining such a body into any caller,
/// under any `--caps` grant, adds no capability use to it.
// local
[[nodiscard]] AlVal xa_air_m4b_inline_capfree_p(auto fn, auto fmap) {
  const auto bs = xa_air_fn_blocks(fn);
  return al_is_null(al_tail(xa_air_v_caps_eff_blks(
    bs,
    int64_t{0},
    al_len(bs),
    nullptr,
    int64_t{0},
    fmap,
    xa_air_fn_name(fn),
    int64_t{0},
    nullptr
  )));
}

/// The inline plan `acc` with the raw worker of each dual-entry function among `names` (the xa-air-l-dual-target of its
/// signature in `sigs`) given its wrapper's plan entry: every direct call of the function enters the worker, so the
/// inliner takes the worker there, and a call site it skips still passes `f64` arguments unboxed.
// local
[[nodiscard]] AlVal xa_air_m4b_inline_plan_duals(auto names, auto sigs, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto w = xa_air_l_dual_target(xa_sb_get_val(al_head(names), sigs));
    return xa_air_m4b_inline_plan_duals(
      al_tail(names),
      sigs,
      al_if(al_is_str(w), [&]() { return al_put(acc, w, al_get(acc, al_head(names))); }, [&]() { return acc; })
    );
  }
}

/// Thin AIR budget: a normalized private `def-` inlinee of at most 20 instructions over at most 10 blocks (or an
/// exported cross-module thin callee of at most 8 instructions over at most 8 blocks).
// local
[[nodiscard]] AlVal xa_air_m4b_thin_fits_p(auto fn, auto priv_p) {
  const auto blocks = xa_air_fn_blocks(fn);
  return ((al_len(blocks) <= (al_truthy(priv_p) ? int64_t{10} : int64_t{8})) &&
    (xa_air_opt_h_inline_count_insts_blks(blocks, int64_t{0}, al_len(blocks), int64_t{0}) <= (al_truthy(priv_p) ? int64_t{20} : int64_t{8})));
}

/// Split the normalized candidates `cands` (names `names`): thin ones join the thin set and inline under the per-caller
/// thin cap, other ones stay only when the private screen picked them (plan count >= 1). Returns `(cands . thin)`.
// local
[[nodiscard]] AlVal xa_air_m4b_inline_thin_split(auto names, auto cands, auto plan, auto acc, auto thin) {
  if (al_is_null(names)) {
    return al_cons(acc, thin);
  } else {
    const auto nm = al_head(names);
    const auto fn = al_get(cands, nm);
    const auto pv = al_get(plan, nm);
    const auto tp = xa_air_m4b_thin_fits_p(fn, (al_is_int(pv) && (pv >= int64_t{0})));
    return xa_air_m4b_inline_thin_split(
      al_tail(names),
      cands,
      plan,
      al_if((al_truthy(tp) || (al_is_int(pv) && (pv > int64_t{0}))), [&]() { return al_put(acc, nm, fn); }, [&]() { return acc; }),
      al_if(al_truthy(tp), [&]() { return al_put(thin, nm, true); }, [&]() { return thin; })
    );
  }
}

/// The entries of map `m` whose names `keep` holds.
// local
[[nodiscard]] AlVal xa_air_m4b_inline_sub_map(auto names, auto m, auto keep, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else if (al_has(keep, al_head(names))) {
    return xa_air_m4b_inline_sub_map(
      al_tail(names),
      m,
      keep,
      al_put(acc, al_head(names), al_get(m, al_head(names)))
    );
  } else {
    return xa_air_m4b_inline_sub_map(al_tail(names), m, keep, acc);
  }
}

/// Collapse thin-to-thin chains once, keeping an expanded body within the private (28/14) or exported (16/12) cap.
// local
[[nodiscard]] AlVal xa_air_m4b_inline_thin_chain(auto names, auto cands, auto thin, auto tcands, auto plan, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto nm = al_head(names);
    const auto fn = al_get(cands, nm);
    const auto pv = al_get(plan, nm);
    const auto priv_p = (al_is_int(pv) && (pv >= int64_t{0}));
    const auto nf = al_if(al_has(thin, nm), [&]() { return al_head(xa_air_m4b_inline_air_fns(al_list(fn), tcands, thin, nullptr)); }, [&]() { return fn; });
    const auto nbs = xa_air_fn_blocks(nf);
    return xa_air_m4b_inline_thin_chain(
      al_tail(names),
      cands,
      thin,
      tcands,
      plan,
      al_put(acc, nm, [&]() -> AlVal {
        if ((!(al_eq(nf, fn))) &&
          (al_len(nbs) <= (al_truthy(priv_p) ? int64_t{14} : int64_t{12})) &&
          (xa_air_opt_h_inline_count_insts_blks(nbs, int64_t{0}, al_len(nbs), int64_t{0}) <= (al_truthy(priv_p) ? int64_t{28} : int64_t{16}))) {
          return nf;
        } else {
          return fn;
        }
      }())
    );
  }
}

/// Final candidate set for one compile: the private picks plus thin callees with their thin chains collapsed.
/// Returns `(cands . thin)`.
// local
[[nodiscard]] AlVal xa_air_m4b_inline_final_cands(auto cands0, auto plan) {
  const auto ct = xa_air_m4b_inline_thin_split(al_map_keys(cands0), cands0, plan, AlMap{}, AlMap{});
  const auto cands = al_head(ct);
  const auto thin = al_tail(ct);
  if (al_len(thin) == int64_t{0}) {
    return ct;
  } else {
    return al_cons(xa_air_m4b_inline_thin_chain(
      al_map_keys(cands),
      cands,
      thin,
      xa_air_m4b_inline_sub_map(al_map_keys(cands), cands, thin, AlMap{}),
      plan,
      AlMap{}
    ), thin);
  }
}

/// Pick an ordinary direct call whose result ABI agrees exactly with the normalized inlinee.
[[nodiscard]] AlVal xa_air_m4b_inline_call_candidate(auto ins, auto caller, auto candidates) {
  const auto args = xa_air_inst_args(ins);
  const auto name = al_if(al_equal(xa_air_inst_op(ins), "call"), [&]() { return xa_air_v_callee_name(args); }, [&]() { return nullptr; });
  const auto cand = al_if((al_truthy(name) && (!(al_equal(name, xa_air_fn_name(caller))))), [&]() { return al_get(candidates, name); }, [&]() { return nullptr; });
  const auto attrs = xa_air_inst_attrs(ins);
  const auto dsts = xa_air_inst_dsts(ins);
  const auto vt = xa_air_fn_valtbl(caller);
  if (al_truthy(cand) &&
    (al_is_null(attrs) || al_equal(attrs, sexp(sexp("mv-exact", true)))) &&
    (!(al_truthy(xa_air_v_has_fact_p(xa_air_inst_facts(ins), "unique")))) &&
    (!(al_truthy(xa_air_opt_h_inline_dsts_unique_p(dsts, vt)))) &&
    al_truthy(xa_air_opt_h_inline_dsts_match_p(dsts, xa_air_fn_rets(cand))) &&
    al_truthy(xa_air_opt_h_inline_args_match_p(al_tail(args), xa_air_fn_params(cand), vt))) {
    return cand;
  } else {
    return nullptr;
  }
}

/// Split the original block once per selected call. Never rescan a cloned body, including mutual recursion.
/// `ctx` is `(vt cnt used-bnames b-cnt out n-private thin n-thin cold)`: at most 3 private and 16 thin sites per caller,
/// and no thin site in a cold block (`cold` marks the original block being scanned), where inlining buys nothing.
[[nodiscard]] AlVal xa_air_m4b_inline_block(auto ins, auto i, auto n, auto cur_name, auto params, auto attrs, auto term, auto caller, auto candidates, auto acc, auto ctx) {
  if (i >= n) {
    return al_list(
      al_cons(xa_air_mk_blk(
        int64_t{0},
        cur_name,
        params,
        xa_air_list_to_vec(al_reverse(acc)),
        term,
        attrs
      ), al_nth(int64_t{4}, ctx)),
      al_nth(int64_t{0}, ctx),
      al_nth(int64_t{1}, ctx),
      al_nth(int64_t{2}, ctx),
      al_nth(int64_t{3}, ctx),
      al_nth(int64_t{5}, ctx),
      al_nth(int64_t{7}, ctx)
    );
  } else {
    const auto site = al_at(ins, i);
    const auto cand0 = xa_air_m4b_inline_call_candidate(site, caller, candidates);
    const auto thin_p = al_and(
      cand0,
      [&]() -> AlVal {
        return al_has(al_nth(int64_t{6}, ctx), xa_air_fn_name(cand0));
      }
    );
    const auto cand = [&]() -> AlVal {
      if (al_is_null(cand0)) {
        return nullptr;
      } else if (al_truthy(thin_p)) {
        if ((al_nth(int64_t{7}, ctx) < int64_t{16}) && (!(al_truthy(al_nth(int64_t{8}, ctx))))) {
          return cand0;
        } else {
          return nullptr;
        }
      } else if (al_nth(int64_t{5}, ctx) < int64_t{3}) {
        return cand0;
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(cand)) {
      return xa_air_m4b_inline_block(
        ins,
        al_fx_add(i, int64_t{1}),
        n,
        cur_name,
        params,
        attrs,
        term,
        caller,
        candidates,
        al_cons(site, acc),
        ctx
      );
    } else {
      const auto blocks = xa_air_fn_blocks(cand);
      const auto src = xa_air_inst_src(site);
      const auto abn = xa_air_opt_h_inline_alloc_bnames(
        blocks,
        int64_t{0},
        al_len(blocks),
        al_nth(int64_t{2}, ctx),
        al_nth(int64_t{3}, ctx),
        AlMap{}
      );
      const auto bmap = al_nth(int64_t{2}, abn);
      const auto post = xa_air_opt_fresh_var("inljoin", al_nth(int64_t{1}, abn), al_nth(int64_t{0}, abn));
      const auto entry = al_get(bmap, xa_air_blk_name(al_at_c<0>(blocks)));
      const auto args = al_tail(xa_air_inst_args(site));
      const auto bp = xa_air_opt_h_inline_bind_params(
        xa_air_fn_params(cand),
        args,
        src,
        al_nth(int64_t{0}, ctx),
        xa_air_fn_valtbl(caller),
        al_nth(int64_t{1}, ctx),
        AlMap{},
        acc,
        int64_t{0}
      );
      const auto jmp = xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), entry, nullptr)),
        src,
        nullptr
      );
      const auto pre = xa_air_mk_blk(
        int64_t{0},
        cur_name,
        params,
        xa_air_list_to_vec(al_reverse(al_nth(int64_t{4}, bp))),
        jmp,
        attrs
      );
      const auto crpo = al_head(xa_air_opt_blks_rpo(blocks, xa_air_fn_blkidx(cand)));
      const auto cl = xa_air_opt_h_inline_clone_blks_rpo(
        crpo,
        blocks,
        bmap,
        al_head(post),
        xa_dws_inl_ctx(src, xa_air_fn_name(cand), al_head(post)),
        al_nth(int64_t{0}, bp),
        al_nth(int64_t{1}, bp),
        al_nth(int64_t{2}, bp),
        al_nth(int64_t{3}, bp),
        int64_t{0},
        AlMap{}
      );
      const auto out = xa_air_m4b_inline_clones(
        al_nth(int64_t{5}, cl),
        int64_t{0},
        al_nth(int64_t{4}, cl),
        al_cons(pre, al_nth(int64_t{4}, ctx))
      );
      const auto post_params = xa_air_m4b_inline_post_params(xa_air_inst_dsts(site), xa_air_inst_facts(site), nullptr);
      const auto next = al_list(
        al_nth(int64_t{0}, cl),
        al_nth(int64_t{2}, cl),
        al_put(al_nth(int64_t{0}, abn), al_head(post), true),
        al_tail(post),
        out,
        al_if(al_truthy(thin_p), [&]() { return al_nth(int64_t{5}, ctx); }, [&]() { return al_fx_add(al_nth(int64_t{5}, ctx), int64_t{1}); }),
        al_nth(int64_t{6}, ctx),
        al_if(al_truthy(thin_p), [&]() { return al_fx_add(al_nth(int64_t{7}, ctx), int64_t{1}); }, [&]() { return al_nth(int64_t{7}, ctx); }),
        al_nth(int64_t{8}, ctx)
      );
      return xa_air_m4b_inline_block(
        ins,
        al_fx_add(i, int64_t{1}),
        n,
        al_head(post),
        post_params,
        nullptr,
        term,
        caller,
        candidates,
        nullptr,
        next
      );
    }
  }
}

/// Append cloned CFG blocks in RPO to the reversed output; rebuild assigns the final block IDs.
[[nodiscard]] AlVal xa_air_m4b_inline_clones(auto blks, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_m4b_inline_clones(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_get(blks, i), acc)
    );
  }
}

/// Bind the original call result names, including all MV slots, on the continuation block.
[[nodiscard]] AlVal xa_air_m4b_inline_post_params(auto dsts, auto facts, auto acc) {
  if (al_is_null(dsts)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(dsts);
    return xa_air_m4b_inline_post_params(
      al_tail(dsts),
      facts,
      al_cons(al_list(xa_air_v_dst_name(d), xa_air_v_dst_type(d), facts), acc)
    );
  }
}

/// Walk only original blocks and preserve the original function when no call was changed.
[[nodiscard]] AlVal xa_air_m4b_inline_blocks(auto blocks, auto i, auto n, auto caller, auto candidates, auto ctx) {
  if (i >= n) {
    if ((al_nth(int64_t{5}, ctx) == int64_t{0}) && (al_nth(int64_t{7}, ctx) == int64_t{0})) {
      return caller;
    } else {
      return xa_air_opt_rebuild_fn(caller, xa_air_list_to_vec(al_reverse(al_nth(int64_t{4}, ctx))));
    }
  } else {
    const auto blk = al_at(blocks, i);
    const auto ins = xa_air_blk_insts(blk);
    const auto r = xa_air_m4b_inline_block(
      ins,
      int64_t{0},
      al_len(ins),
      xa_air_blk_name(blk),
      xa_air_blk_params(blk),
      xa_air_blk_attrs(blk),
      xa_air_blk_term(blk),
      caller,
      candidates,
      nullptr,
      ctx
    );
    return xa_air_m4b_inline_blocks(
      blocks,
      al_fx_add(i, int64_t{1}),
      n,
      caller,
      candidates,
      al_list(
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r),
        al_nth(int64_t{4}, r),
        al_nth(int64_t{0}, r),
        al_nth(int64_t{5}, r),
        al_nth(int64_t{6}, ctx),
        al_nth(int64_t{6}, r),
        al_and(
          (al_fx_add(i, int64_t{1}) < n),
          [&]() -> AlVal {
            return xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(blocks, al_fx_add(i, int64_t{1}))), "cold");
          }
        )
      )
    );
  }
}

/// Rewrite one caller with a small per-function expansion budget (`thin` names thin callees) and jump merging,
/// skipping callers with zero matching `call` sites before allocating block-name maps.
[[nodiscard]] AlVal xa_air_m4b_inline_air_one(auto fn, auto candidates, auto thin) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  if ((nb <= int64_t{0}) ||
    (!(al_truthy(xa_air_opt_h_inline_has_site_p(blocks, int64_t{0}, nb, candidates, xa_air_fn_name(fn)))))) {
    return fn;
  } else {
    const auto nf = xa_air_m4b_inline_blocks(
      blocks,
      int64_t{0},
      nb,
      fn,
      candidates,
      al_list(
        xa_air_fn_valtbl(fn),
        int64_t{0},
        xa_air_opt_h_inline_seed_bnames(blocks, int64_t{0}, nb, AlMap{}),
        int64_t{0},
        nullptr,
        int64_t{0},
        thin,
        int64_t{0},
        xa_air_v_has_attr_p(xa_air_blk_attrs(al_at_c<0>(blocks)), "cold")
      )
    );
    if (al_eq(nf, fn)) {
      return fn;
    } else {
      return xa_air_m4b_merge_jumps(nf);
    }
  }
}

/// Rewrite callers with a small per-function expansion budget (`thin` names the thin callees), retaining original
/// exported definitions.
[[nodiscard]] AlVal xa_air_m4b_inline_air_fns(auto fns, auto candidates, auto thin, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_m4b_inline_air_fns(
      al_tail(fns),
      candidates,
      thin,
      al_cons(xa_air_m4b_inline_air_one(al_head(fns), candidates, thin), acc)
    );
  }
}

/// Count each terminator edge into a block (`blk-ref`, also inside `sw-arm`) in `cnt`.
// local
[[nodiscard]] AlVal xa_air_m4b_mj_count(auto ops, auto cnt) {
  if (al_is_null(ops)) {
    return cnt;
  } else if (al_is_pair(al_head(ops)) && al_eq(al_head(al_head(ops)), al_sym("blk-ref"))) {
    const auto o = al_get(cnt, al_nth(int64_t{1}, al_head(ops)));
    return xa_air_m4b_mj_count(
      al_tail(ops),
      al_put(cnt, al_nth(int64_t{1}, al_head(ops)), al_if(al_is_null(o), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(o, int64_t{1}); }))
    );
  } else if (al_is_pair(al_head(ops)) && al_eq(al_head(al_head(ops)), al_sym("sw-arm"))) {
    return xa_air_m4b_mj_count(al_cons(al_nth(int64_t{2}, al_head(ops)), al_tail(ops)), cnt);
  } else {
    return xa_air_m4b_mj_count(al_tail(ops), cnt);
  }
}

/// True when an instruction of `insts` from `i` on opens or closes a catch or arena region or names a block (`h.case`).
// local
[[nodiscard]] AlVal xa_air_m4b_mj_region_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto op = al_str(xa_air_inst_op(al_vec_ref(insts, i)));
    return (al_equal(op, "h.catch.enter") ||
      al_equal(op, "h.catch.exit") ||
      al_equal(op, "h.arena.enter") ||
      al_equal(op, "h.arena.exit") ||
      al_equal(op, "h.case"));
  }())) {
    return true;
  } else {
    return xa_air_m4b_mj_region_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// True when no instruction of `insts` from `i` on is pinned (`h.refine` or a flag-4 op): the AIR verifier keeps those
/// in the leading prefix of their own block, justified by its entry edge.
// local
[[nodiscard]] AlVal xa_air_m4b_mj_unpinned_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto op = xa_air_inst_op(al_vec_ref(insts, i));
    const auto info = xa_air_op_info(op);
    return (al_is_null(info) ||
      al_equal(al_str(op), "h.refine") ||
      (!((xa_air_v_op_flags(info) & int64_t{4}) == int64_t{0})));
  }())) {
    return nullptr;
  } else {
    return xa_air_m4b_mj_unpinned_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// Predecessor-edge count of every block name, and whether some instruction opens a region or names a block (such a
/// function is left alone). Returns `(cnt . region)`.
// local
[[nodiscard]] AlVal xa_air_m4b_mj_scan(auto blocks, auto b, auto nb, auto cnt, auto region) {
  if (b >= nb) {
    return al_cons(cnt, region);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    const auto insts = xa_air_blk_insts(blk);
    return xa_air_m4b_mj_scan(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_if(al_is_null(term), [&]() { return cnt; }, [&]() { return xa_air_m4b_mj_count(xa_air_term_args(term), cnt); }),
      al_or(
        region,
        [&]() -> AlVal {
          return xa_air_m4b_mj_region_p(insts, int64_t{0}, al_len(insts));
        }
      )
    );
  }
}

/// True when every fact of `pfs` (a block parameter's facts) is `equal` to one of `afs` (its argument's facts).
// local
[[nodiscard]] AlVal xa_air_m4b_mj_facts_in_p(auto pfs, auto afs) {
  if (al_is_null(pfs)) {
    return true;
  } else if (al_truthy(xa_air_m4b_mj_mem_p(al_head(pfs), afs))) {
    return xa_air_m4b_mj_facts_in_p(al_tail(pfs), afs);
  } else {
    return nullptr;
  }
}

/// True when `x` is `equal` to an element of `xs`.
// local
[[nodiscard]] AlVal xa_air_m4b_mj_mem_p(auto x, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(x, al_head(xs))) {
    return true;
  } else {
    return xa_air_m4b_mj_mem_p(x, al_tail(xs));
  }
}

/// Facts value `nm` is known to carry: its value-table facts, plus the kind an `h.check` defining it proves (the check
/// traps otherwise), which AIR-H facts only record later.
// local
[[nodiscard]] AlVal xa_air_m4b_mj_arg_facts(auto nm, auto vt, auto blocks) {
  const auto ve = xa_air_v_val_entry(nm, vt);
  const auto fs = al_nth(int64_t{2}, ve);
  const auto ins = [&]() -> AlVal {
    if (al_is_pair(ve) &&
      al_equal(al_nth(int64_t{5}, ve), "h.check") &&
      al_is_int(al_nth(int64_t{3}, ve)) &&
      al_is_int(al_nth(int64_t{4}, ve))) {
      return al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, al_nth(int64_t{3}, ve))), al_nth(int64_t{4}, ve));
    } else {
      return nullptr;
    }
  }();
  const auto a0 = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return al_head(xa_air_inst_args(ins)); });
  const auto k = al_if((al_is_pair(a0) && al_eq(xa_air_v_op_tag(a0), al_sym("imm-kind"))), [&]() { return al_str(xa_air_v_op_arg1(a0)); }, [&]() { return nullptr; });
  if (al_is_null(k)) {
    return fs;
  } else if (al_equal(k, "fix")) {
    return al_cons("fix", fs);
  } else {
    return al_cons(al_list("kind", k), fs);
  }
}

/// Bind the parameters `ps` of a block being absorbed to its edge arguments `args` (resolved through the substitution
/// built so far) in `subst`; nil when an argument is not a variable or is not known (`xa-air-m4b-mj-arg-facts`) to carry
/// a fact its parameter carries, so no fact is ever lost.
// local
[[nodiscard]] AlVal xa_air_m4b_mj_bind(auto ps, auto args, auto vt, auto blocks, auto subst) {
  const auto a = al_if(al_is_pair(args), [&]() { return xa_air_opt_subst_resolve(al_head(args), subst, int64_t{0}); }, [&]() { return nullptr; });
  if (al_is_null(ps) && al_is_null(args)) {
    return subst;
  } else if (al_is_null(ps) || al_is_null(args)) {
    return nullptr;
  } else if (!(al_eq(xa_air_v_op_tag(a), al_sym("var")))) {
    return nullptr;
  } else if (!(al_truthy(xa_air_m4b_mj_facts_in_p(
    al_nth(int64_t{2}, al_head(ps)),
    xa_air_m4b_mj_arg_facts(xa_air_v_op_arg1(a), vt, blocks)
  )))) {
    return nullptr;
  } else {
    return xa_air_m4b_mj_bind(
      al_tail(ps),
      al_tail(args),
      vt,
      blocks,
      al_put(subst, al_nth(int64_t{0}, al_head(ps)), a)
    );
  }
}

/// Index of the block that terminator `term` of block `self` may absorb: the target of an unconditional `jump` that no
/// other edge enters, holding no pinned instruction, and neither the entry, a handler nor a loop header; else nil.
// local
[[nodiscard]] AlVal xa_air_m4b_mj_target(auto term, auto self, auto entry, auto blocks, auto blkidx, auto cnt, auto absorbed) {
  const auto targs = al_if(((!al_is_null(term)) && al_equal(al_str(xa_air_term_op(term)), "jump")), [&]() { return xa_air_term_args(term); }, [&]() { return nullptr; });
  const auto r = [&]() -> AlVal {
    if (al_is_pair(targs) &&
      al_is_null(al_tail(targs)) &&
      al_is_pair(al_head(targs)) &&
      al_eq(al_head(al_head(targs)), al_sym("blk-ref"))) {
      return al_head(targs);
    } else {
      return nullptr;
    }
  }();
  const auto nm = al_if(al_is_null(r), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, r); });
  const auto ci = al_if(al_is_null(nm), [&]() { return nullptr; }, [&]() { return al_get(blkidx, nm); });
  const auto c = al_if(al_is_null(ci), [&]() { return nullptr; }, [&]() { return al_vec_ref(blocks, ci); });
  if ((!al_is_null(c)) &&
    (!(al_equal(nm, self))) &&
    (!(al_equal(nm, entry))) &&
    al_equal(al_get(cnt, nm), int64_t{1}) &&
    (!(al_has(absorbed, ci))) &&
    (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(c), "handler")))) &&
    (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(c), "loop-header")))) &&
    al_truthy(xa_air_m4b_mj_unpinned_p(xa_air_blk_insts(c), int64_t{0}, al_len(xa_air_blk_insts(c))))) {
    return ci;
  } else {
    return nullptr;
  }
}

/// Absorb the chain of single-entry jump targets that follows block `self` (reversed instructions `insts-rev`, current
/// terminator `term`), at most `fuel` blocks. Returns `(insts-rev term absorbed subst)`.
// local
[[nodiscard]] AlVal xa_air_m4b_mj_chain(auto self, auto insts_rev, auto term, auto blocks, auto blkidx, auto entry, auto cnt, auto vt, auto absorbed, auto subst, auto fuel) {
  const auto ci = al_if((fuel <= int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_m4b_mj_target(term, self, entry, blocks, blkidx, cnt, absorbed); });
  const auto c = al_if(al_is_null(ci), [&]() { return nullptr; }, [&]() { return al_vec_ref(blocks, ci); });
  const auto s2 = [&]() -> AlVal {
    if (al_is_null(c)) {
      return nullptr;
    } else {
      return xa_air_m4b_mj_bind(
        xa_air_blk_params(c),
        al_nth(int64_t{2}, al_head(xa_air_term_args(term))),
        vt,
        blocks,
        subst
      );
    }
  }();
  if (al_is_null(s2)) {
    return al_list(insts_rev, term, absorbed, subst);
  } else {
    return xa_air_m4b_mj_chain(
      self,
      xa_air_opt_vec_to_rev_list(
        xa_air_blk_insts(c),
        int64_t{0},
        al_len(xa_air_blk_insts(c)),
        insts_rev
      ),
      xa_air_blk_term(c),
      blocks,
      blkidx,
      entry,
      cnt,
      vt,
      al_put(absorbed, ci, true),
      s2,
      al_fx_sub(fuel, int64_t{1})
    );
  }
}

/// Visit the blocks of `rpo` in order, each absorbing its chain (absorbed blocks are skipped; a block's only
/// predecessor precedes it in RPO). Returns `(rewritten-map absorbed subst)`.
// local
[[nodiscard]] AlVal xa_air_m4b_mj_loop(auto rpo, auto blocks, auto blkidx, auto entry, auto cnt, auto vt, auto out, auto absorbed, auto subst) {
  if (al_is_null(rpo)) {
    return al_list(out, absorbed, subst);
  } else if (al_has(absorbed, al_head(rpo))) {
    return xa_air_m4b_mj_loop(al_tail(rpo), blocks, blkidx, entry, cnt, vt, out, absorbed, subst);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto r = xa_air_m4b_mj_chain(
      xa_air_blk_name(blk),
      xa_air_opt_vec_to_rev_list(insts, int64_t{0}, al_len(insts), nullptr),
      xa_air_blk_term(blk),
      blocks,
      blkidx,
      entry,
      cnt,
      vt,
      absorbed,
      subst,
      int64_t{64}
    );
    return xa_air_m4b_mj_loop(
      al_tail(rpo),
      blocks,
      blkidx,
      entry,
      cnt,
      vt,
      [&]() -> AlVal {
        if (al_eq(al_nth(int64_t{1}, r), xa_air_blk_term(blk))) {
          return out;
        } else {
          return al_put(out, b, xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_list_to_vec(al_reverse(al_nth(int64_t{0}, r))),
            al_nth(int64_t{1}, r),
            xa_air_blk_attrs(blk)
          ));
        }
      }(),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r)
    );
  }
}

/// Blocks `b`..`nb`-1 with the rewritten ones of `out`, dropping the absorbed ones.
// local
[[nodiscard]] AlVal xa_air_m4b_mj_keep(auto blocks, auto b, auto nb, auto out, auto absorbed, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else if (al_has(absorbed, b)) {
    return xa_air_m4b_mj_keep(blocks, al_fx_add(b, int64_t{1}), nb, out, absorbed, acc);
  } else {
    return xa_air_m4b_mj_keep(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      out,
      absorbed,
      al_cons([&]() -> AlVal {
        const auto o = al_get(out, b);
        if (al_is_null(o)) {
          return al_vec_ref(blocks, b);
        } else {
          return o;
        }
      }(), acc)
    );
  }
}

/// In a function the M4b inliner rewrote, merge every block that a single unconditional `jump` enters into the block
/// ending in that jump, binding its parameters to the edge arguments. Inlining splits the caller around each clone; this
/// removes the split, the clone's entry-to-body hand-off and a single-return continuation, so the f64 join analysis
/// (`xa-air-h2l-fp-select`) sees no single-entry parameter that would keep an inlined helper's float boxed. A function
/// with a catch, arena or `h.case` region is left unchanged.
// local
[[nodiscard]] AlVal xa_air_m4b_merge_jumps(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto blkidx = xa_air_fn_blkidx(fn);
  const auto sc = xa_air_m4b_mj_scan(blocks, int64_t{0}, nb, AlMap{}, nullptr);
  const auto r = [&]() -> AlVal {
    if (al_truthy(al_tail(sc))) {
      return al_list(nullptr, AlMap{}, nullptr);
    } else {
      return xa_air_m4b_mj_loop(
        al_head(xa_air_opt_blks_rpo(blocks, blkidx)),
        blocks,
        blkidx,
        xa_air_blk_name(al_at_c<0>(blocks)),
        al_head(sc),
        xa_air_fn_valtbl(fn),
        AlMap{},
        AlMap{},
        AlMap{}
      );
    }
  }();
  if (al_len(al_nth(int64_t{1}, r)) == int64_t{0}) {
    return fn;
  } else {
    const auto kept = xa_air_m4b_mj_keep(
      blocks,
      int64_t{0},
      nb,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      nullptr
    );
    return xa_air_m4b_f64_clean(
      xa_air_opt_rebuild_fn(
        fn,
        xa_air_opt_apply_subst_blks(
          kept,
          int64_t{0},
          al_len(kept),
          al_nth(int64_t{2}, r),
          nullptr
        )
      ),
      nullptr
    );
  }
}

/// Direct-spine AST node weight walker skipping atoms and single-tail pushes, capping at `lim`.
// local
[[nodiscard]] int64_t xa_air_expr_weight_walk(auto x, auto stk, int64_t w, int64_t lim) {
  if (w >= lim) {
    return w;
  } else if (al_is_pair(x)) {
    const auto hd = al_head(x);
    const auto tl = al_tail(x);
    if (al_eq(hd, al_sym("quote"))) {
      const auto w2 = al_fx_add(w, int64_t{2});
      if ((w2 >= lim) || al_is_null(stk)) {
        return w2;
      } else {
        return xa_air_expr_weight_walk(al_head(stk), al_tail(stk), w2, lim);
      }
    } else if (al_is_pair(hd)) {
      return xa_air_expr_weight_walk(
        hd,
        al_if(al_is_pair(tl), [&]() { return al_cons(tl, stk); }, [&]() { return stk; }),
        al_fx_add(w, int64_t{1}),
        lim
      );
    } else if (al_is_pair(tl)) {
      return xa_air_expr_weight_walk(tl, stk, al_fx_add(w, int64_t{1}), lim);
    } else if (al_is_null(stk)) {
      return al_fx_add(w, int64_t{1});
    } else {
      return xa_air_expr_weight_walk(al_head(stk), al_tail(stk), al_fx_add(w, int64_t{1}), lim);
    }
  } else if (al_is_null(stk)) {
    return w;
  } else {
    return xa_air_expr_weight_walk(al_head(stk), al_tail(stk), w, lim);
  }
}

/// Estimate unquoted AST node weight of an expression, skipping inside `(quote ...)` and capping at `lim`.
[[nodiscard]] AlVal xa_air_expr_weight_loop(auto stk, auto w, auto lim) {
  if (al_is_null(stk) || (w >= lim)) {
    return w;
  } else {
    return xa_air_expr_weight_walk(
      al_head(stk),
      al_tail(stk),
      al_narrow<int64_t>(w),
      al_narrow<int64_t>(lim)
    );
  }
}

/// Compute unquoted AST compilation weight for a scanned definition record `(fname params retcnt caps body ...)`.
[[nodiscard]] AlVal xa_air_def_weight(auto d) {
  return xa_air_expr_weight_loop(al_list(al_nth(int64_t{4}, d)), int64_t{1}, int64_t{2500});
}

/// Sum AIR block instruction counts across a function's block vector to weight parallel compilation chunks.
[[nodiscard]] AlVal xa_air_hfn_blks_weight(auto blks, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_hfn_blks_weight(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(acc, al_fx_add(int64_t{2}, al_len(xa_air_blk_insts(al_at(blks, i)))))
    );
  }
}

/// Compute total AIR instruction weight for an already-lowered AIR-H function (or `'ptw-l` pre-lowered entry).
[[nodiscard]] AlVal xa_air_hfn_weight(auto afn) {
  const auto blks = xa_air_fn_blocks(al_if(al_eq(al_head(afn), al_sym("ptw-l")), [&]() { return al_tail(afn); }, [&]() { return afn; }));
  return xa_air_hfn_blks_weight(blks, int64_t{0}, al_len(blks), int64_t{1});
}

/// Sum total AIR-H instruction counts across a list of lowered functions for O(n) inline size guarding.
[[nodiscard]] AlVal xa_air_m4b_count_fns_insts(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    return xa_air_m4b_count_fns_insts(
      al_tail(fns),
      al_fx_add(acc, xa_air_hfn_weight(al_head(fns)))
    );
  }
}

/// Stable descending merge of two `(weight . item)` lists sorted by non-increasing fixnum weight.
[[nodiscard]] AlVal xa_air_wmerge_desc(auto a, auto b, auto acc) {
  if (al_is_null(a)) {
    return xa_rev_prepend(acc, b);
  } else if (al_is_null(b)) {
    return xa_rev_prepend(acc, a);
  } else if (al_head(al_head(a)) >= al_head(al_head(b))) {
    return xa_air_wmerge_desc(al_tail(a), b, al_cons(al_head(a), acc));
  } else {
    return xa_air_wmerge_desc(a, al_tail(b), al_cons(al_head(b), acc));
  }
}

/// Merge adjacent pairs of descending sorted runs into a single pass of bottom-up merge sort.
[[nodiscard]] AlVal xa_air_wmerge_pass_desc(auto runs, auto acc) {
  if (al_is_null(runs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_tail(runs))) {
    return al_reverse(al_cons(al_head(runs), acc));
  } else {
    return xa_air_wmerge_pass_desc(
      al_tail(al_tail(runs)),
      al_cons(xa_air_wmerge_desc(al_head(runs), al_nth(int64_t{1}, runs), nullptr), acc)
    );
  }
}

/// Split `(weight . item)` pairs into maximal non-increasing runs for bottom-up natural merge sort.
[[nodiscard]] AlVal xa_air_wruns_desc(auto xs, auto cur_rev, auto runs) {
  if (al_is_null(xs)) {
    return al_reverse(al_if(al_is_null(cur_rev), [&]() { return runs; }, [&]() { return al_cons(al_reverse(cur_rev), runs); }));
  } else if (al_is_null(cur_rev) || (al_head(al_head(cur_rev)) >= al_head(al_head(xs)))) {
    return xa_air_wruns_desc(al_tail(xs), al_cons(al_head(xs), cur_rev), runs);
  } else {
    return xa_air_wruns_desc(al_tail(xs), al_list(al_head(xs)), al_cons(al_reverse(cur_rev), runs));
  }
}

/// Repeatedly merge descending run lists until a single globally sorted list remains.
[[nodiscard]] AlVal xa_air_wmsort_runs_desc(auto runs) {
  if (al_is_null(runs)) {
    return nullptr;
  } else if (al_is_null(al_tail(runs))) {
    return al_head(runs);
  } else {
    return xa_air_wmsort_runs_desc(xa_air_wmerge_pass_desc(runs, nullptr));
  }
}

/// Deterministically sort `(weight . item)` pairs by non-increasing fixnum weight (preserving input order on ties).
[[nodiscard]] AlVal xa_air_wsort_desc(auto xs) {
  return xa_air_wmsort_runs_desc(xa_air_wruns_desc(xs, nullptr, nullptr));
}

/// Attach unquoted AST weights to scanned defs in module order.
[[nodiscard]] AlVal xa_air_weight_defs_loop(auto defs, auto acc) {
  if (al_is_null(defs)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(defs);
    return xa_air_weight_defs_loop(al_tail(defs), al_cons(al_cons(xa_air_def_weight(d), d), acc));
  }
}

/// Attach AIR instruction weights to lowered AIR-H functions in module order.
[[nodiscard]] AlVal xa_air_weight_hfns_loop(auto hfns, auto acc) {
  if (al_is_null(hfns)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(hfns);
    return xa_air_weight_hfns_loop(al_tail(hfns), al_cons(al_cons(xa_air_hfn_weight(f), f), acc));
  }
}

/// Maps each pre-certification function name to its original weight so LPT chunking preserves exact baseline layout.
// local
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_air_hfn_weight_map(auto hfns, AlMap acc) {
  if (al_is_null(hfns)) {
    return acc;
  } else {
    const auto f = al_head(hfns);
    return xa_air_hfn_weight_map(
      al_tail(hfns),
      al_put(acc, xa_air_fn_name(f), xa_air_hfn_weight(f))
    );
  }
}

/// Pairs each function in `hfns` with its pre-certification weight from `wmap` (falling back to current weight).
// local
[[nodiscard]] AlVal xa_air_weight_hfns_orig_loop(auto hfns, auto wmap, auto acc) {
  if (al_is_null(hfns)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(hfns);
    const auto af = al_if(al_eq(al_head(f), al_sym("ptw-l")), [&]() { return al_tail(f); }, [&]() { return f; });
    const auto w0 = al_get(wmap, xa_air_fn_name(af));
    return xa_air_weight_hfns_orig_loop(
      al_tail(hfns),
      wmap,
      al_cons(al_cons(al_if(al_is_null(w0), [&]() { return xa_air_hfn_weight(af); }, [&]() { return w0; }), f), acc)
    );
  }
}

/// Find the bucket index in `[0, k)` with minimum current load (breaking ties by smallest index).
[[nodiscard]] AlVal xa_air_lpt_min_idx(auto loads, auto i, auto k, auto best_i, auto best_v) {
  if (i >= k) {
    return best_i;
  } else {
    const auto v = al_vec_ref(loads, i);
    if (v < best_v) {
      return xa_air_lpt_min_idx(loads, al_fx_add(i, int64_t{1}), k, i, v);
    } else {
      return xa_air_lpt_min_idx(loads, al_fx_add(i, int64_t{1}), k, best_i, best_v);
    }
  }
}

/// Greedily assign descending weighted items to the lightest of `k` buckets (deterministic LPT scheduling).
[[nodiscard]] AlVal xa_air_lpt_assign(auto witems, auto loads, auto bmap, auto k) {
  if (al_is_null(witems)) {
    return al_cons(loads, bmap);
  } else {
    const auto wi = al_head(witems);
    const auto w = al_head(wi);
    const auto it = al_tail(wi);
    const auto bi = xa_air_lpt_min_idx(loads, int64_t{1}, k, int64_t{0}, al_at_c<0>(loads));
    const auto nloads = al_vec_set(loads, bi, al_fx_add(al_vec_ref(loads, bi), w));
    const auto cur = xa_sb_get_val(bi, bmap);
    const auto nbmap = xa_sb_put(bi, al_cons(it, cur), bmap);
    return xa_air_lpt_assign(al_tail(witems), nloads, nbmap, k);
  }
}

/// Collect non-empty LPT buckets as `(load . forward-items)` pairs for heaviest-first work-stealing ordering.
[[nodiscard]] AlVal xa_air_lpt_collect(auto loads, auto bmap, auto i, auto k, auto acc) {
  if (i >= k) {
    return al_reverse(acc);
  } else {
    const auto rev = xa_sb_get_val(i, bmap);
    if (al_is_null(rev)) {
      return xa_air_lpt_collect(loads, bmap, al_fx_add(i, int64_t{1}), k, acc);
    } else {
      return xa_air_lpt_collect(
        loads,
        bmap,
        al_fx_add(i, int64_t{1}),
        k,
        al_cons(al_cons(al_vec_ref(loads, i), al_reverse(rev)), acc)
      );
    }
  }
}

/// Strip total-load keys from sorted LPT buckets to produce the final chunk list (heaviest chunk first).
[[nodiscard]] AlVal xa_air_lpt_strip_loads(auto wbuckets, auto acc) {
  if (al_is_null(wbuckets)) {
    return al_reverse(acc);
  } else {
    return xa_air_lpt_strip_loads(al_tail(wbuckets), al_cons(al_tail(al_head(wbuckets)), acc));
  }
}

/// Scan `!i64-vec` `loads[i..k)` for the lightest bucket, update `loads` and `!map` `bmap` in place, and continue `xa-air-lpt-assign-u`.
// local
// !unique: loads: !i64-vec, bmap: !map
[[nodiscard]] AlVal xa_air_lpt_scan_u(auto witems, std::vector<int64_t> loads, AlMap bmap, int64_t i, int64_t k, int64_t bi, int64_t bv) {
  if (i >= k) {
    const auto wi = al_head(witems);
    const auto nw = al_fx_add(bv, al_head(wi));
    const auto cur = al_get(bmap, bi);
    return xa_air_lpt_assign_u(
      al_tail(witems),
      al_vec_set(loads, bi, nw),
      al_put(bmap, bi, al_cons(al_tail(wi), cur)),
      k
    );
  } else {
    const auto v = al_vec_ref(loads, i);
    if (v < bv) {
      return xa_air_lpt_scan_u(witems, loads, bmap, al_fx_add(i, int64_t{1}), k, i, v);
    } else {
      return xa_air_lpt_scan_u(witems, loads, bmap, al_fx_add(i, int64_t{1}), k, bi, bv);
    }
  }
}

/// Greedily assign descending weighted items to the lightest of `k` buckets using in-place `!i64-vec` and `!map` updates.
// local
// !unique: loads: !i64-vec, bmap: !map
[[nodiscard]] AlVal xa_air_lpt_assign_u(auto witems, std::vector<int64_t> loads, AlMap bmap, int64_t k) {
  if (al_is_null(witems)) {
    return al_cons(loads, bmap);
  } else {
    const auto v0 = al_at_c<0>(loads);
    return xa_air_lpt_scan_u(witems, loads, bmap, int64_t{1}, k, int64_t{0}, v0);
  }
}

/// Partition weighted items into up to `nchunks` (clamped >= 1) deterministic LPT buckets ordered heaviest-first for `pmap-vec`.
[[nodiscard]] AlVal xa_air_lpt_partition(auto witems, auto nchunks) {
  if (al_is_null(witems)) {
    return nullptr;
  } else {
    const auto n = xa_list_len(witems);
    const auto nc = al_if((nchunks < int64_t{1}), [&]() { return int64_t{1}; }, [&]() { return nchunks; });
    const auto k = al_if((n < nc), [&]() { return n; }, [&]() { return nc; });
    const auto sorted = xa_air_wsort_desc(witems);
    const std::vector<int64_t> loads = al_i64_vec_make(k, int64_t{0}); // !unique
    const AlMap bmap = {}; // !unique
    const auto res = xa_air_lpt_assign_u(sorted, loads, bmap, k);
    const auto raw_b = xa_air_lpt_collect(al_head(res), al_tail(res), int64_t{0}, k, nullptr);
    return xa_air_lpt_strip_loads(xa_air_wsort_desc(raw_b), nullptr);
  }
}

/// Choose deterministic user chunk count: compiler-scale unified-JIT builds use 64 chunks so each chunk stays
/// L3-resident inside the 16 MiB worker nursery and avoids wave-tail stragglers; all non-JIT builds keep exact layout.
[[nodiscard]] AlVal xa_air_choose_nchunks(auto n, auto unified_jit_p) {
  if (al_truthy(unified_jit_p) && (n >= int64_t{4096})) {
    return int64_t{64};
  } else if (n >= int64_t{256}) {
    return int64_t{16};
  } else if (n >= int64_t{48}) {
    if (al_truthy(unified_jit_p)) {
      return int64_t{11};
    } else {
      return int64_t{12};
    }
  } else if (al_truthy(unified_jit_p)) {
    return int64_t{7};
  } else {
    return int64_t{8};
  }
}

/// Lower a list of scanned definitions to AIR-H, using LPT-balanced parallel chunks from 64 defs on.
[[nodiscard]] AlVal xa_air_m4b_lower_defs_par(auto defs, auto sigs, auto top_fn, auto pure_clo) {
  const auto n = xa_list_len(defs);
  if (n >= int64_t{64}) {
    const auto k = ((n >= int64_t{160}) ? int64_t{16} : int64_t{8});
    const auto chunks = xa_air_lpt_partition(xa_air_weight_defs_loop(defs, nullptr), k);
    const auto tasks = xa_air_mk_lower_tasks(chunks, int64_t{0}, sigs, top_fn, pure_clo, nullptr);
    return xa_air_merge_lower_chunks(
      al_pmap(xa_air_par_lower_chunk, tasks),
      int64_t{0},
      nullptr,
      nullptr
    );
  } else {
    const auto r = xa_air_par_lower_chunk(al_list(int64_t{0}, defs, sigs, top_fn, pure_clo));
    if (al_truthy(xa_air_err_p(r))) {
      throw std::runtime_error(al_str(al_tail(r)));
    } else {
      return al_tail(r);
    }
  }
}

/// Pack LPT def chunks into a vector of `xa-air-par-lower-chunk` tasks with disjoint data-label base IDs.
[[nodiscard]] AlVal xa_air_mk_lower_tasks(auto chunks, auto idx, auto sigs, auto top_fn, auto pure_clo, auto acc) {
  if (al_is_null(chunks)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_mk_lower_tasks(
      al_tail(chunks),
      al_fx_add(idx, int64_t{1}),
      sigs,
      top_fn,
      pure_clo,
      al_cons(al_list(
        (al_fx_add(idx, int64_t{1}) * int64_t{1000000}),
        al_head(chunks),
        sigs,
        top_fn,
        pure_clo
      ), acc)
    );
  }
}

/// Prove a private definition has no remaining direct call, tail call, or closure reference.
[[nodiscard]] AlVal xa_air_m4b_inline_live_name(auto op, auto args, auto candidates, auto live) {
  if (al_truthy(xa_air_v_call_op_p(op)) || al_equal(op, "h.clo.new")) {
    const auto name = xa_air_v_callee_name(args);
    if (al_has(candidates, name)) {
      return al_put(live, name, true);
    } else {
      return live;
    }
  } else {
    return live;
  }
}

/// Accumulate candidate references in one lowered instruction vector.
[[nodiscard]] AlVal xa_air_m4b_inline_live_insts(auto ins, auto i, auto n, auto candidates, auto live) {
  if (i >= n) {
    return live;
  } else {
    const auto in = al_at(ins, i);
    return xa_air_m4b_inline_live_insts(
      ins,
      al_fx_add(i, int64_t{1}),
      n,
      candidates,
      xa_air_m4b_inline_live_name(xa_air_inst_op(in), xa_air_inst_args(in), candidates, live)
    );
  }
}

/// Include terminators so a surviving tail call keeps its target and closure metadata.
[[nodiscard]] AlVal xa_air_m4b_inline_live_blocks(auto blocks, auto i, auto n, auto candidates, auto live) {
  if (i >= n) {
    return live;
  } else {
    const auto b = al_at(blocks, i);
    const auto ins = xa_air_blk_insts(b);
    const auto term = xa_air_blk_term(b);
    const auto next = xa_air_m4b_inline_live_name(
      xa_air_term_op(term),
      xa_air_term_args(term),
      candidates,
      live
    );
    return xa_air_m4b_inline_live_blocks(
      blocks,
      al_fx_add(i, int64_t{1}),
      n,
      candidates,
      xa_air_m4b_inline_live_insts(ins, int64_t{0}, al_len(ins), candidates, next)
    );
  }
}

/// Scan all rewritten functions, including top-level and lifted closures, before filtering any definitions.
[[nodiscard]] AlVal xa_air_m4b_inline_live_fns(auto fns, auto candidates, auto live) {
  if (al_is_null(fns)) {
    return live;
  } else {
    const auto blocks = xa_air_fn_blocks(al_head(fns));
    return xa_air_m4b_inline_live_fns(
      al_tail(fns),
      candidates,
      xa_air_m4b_inline_live_blocks(blocks, int64_t{0}, al_len(blocks), candidates, live)
    );
  }
}

/// Keep emitted code in order; retain runtime hooks even when they have no source-level callers.
[[nodiscard]] AlVal xa_air_m4b_inline_shake_fns(auto fns, auto candidates, auto live, auto dead, auto kept) {
  if (al_is_null(fns)) {
    return al_cons(al_reverse(kept), dead);
  } else {
    const auto fn = al_head(fns);
    const auto name = xa_air_fn_name(fn);
    if (al_has(candidates, name) &&
      (!(al_has(live, name))) &&
      (!al_truthy(xa_fp_std_hook_p(name))) &&
      (!al_truthy(xa_air_rt_jit_fn_name_p(name)))) {
      return xa_air_m4b_inline_shake_fns(
        al_tail(fns),
        candidates,
        live,
        al_put(dead, name, true),
        kept
      );
    } else {
      return xa_air_m4b_inline_shake_fns(al_tail(fns), candidates, live, dead, al_cons(fn, kept));
    }
  }
}

/// Drop closure and backtrace data for the private definitions removed from codegen.
[[nodiscard]] AlVal xa_air_m4b_inline_keep_ord(auto names, auto dead, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    return xa_air_m4b_inline_keep_ord(
      al_tail(names),
      dead,
      al_if(al_has(dead, al_head(names)), [&]() { return acc; }, [&]() { return al_cons(al_head(names), acc); })
    );
  }
}

/// Keep just the codegen flags and literal IDs that M4b fused workers consume; the parent retains analysis state.
[[nodiscard]] AlVal xa_air_m4b_worker_cmod(auto mod, auto prof) {
  return make_xa_cmod(
    nullptr,
    nullptr,
    xa_cmod_xcmid(mod),
    al_if(al_truthy(prof), [&]() { return xa_cmod_xcmfuns(mod); }, [&]() { return nullptr; }),
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    xa_cmod_xcmsyms(mod),
    nullptr,
    xa_cmod_xcmstrs(mod),
    nullptr,
    xa_cmod_xcmbigs(mod),
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    xa_cmod_xcmprof(mod),
    xa_cmod_xcmobjpfx(mod),
    xa_cmod_xcmpure(mod),
    xa_cmod_o2_p(mod),
    xa_cmod_xcmqlbls(mod),
    xa_cmod_xcmdbg(mod)
  );
}

/// Fused M4b parallel worker: lowers a slice of defs to AIR, specializes known local closures when inline-p is set,
/// registers lifted lambdas, and compiles each function into a packed x86-64 chunk.
[[nodiscard]] AlVal xa_air_m4b_par_fused_chunk(auto task) {
  const auto k = al_nth(int64_t{0}, task);
  const auto base_id = al_nth(int64_t{1}, task);
  const auto base_did = al_nth(int64_t{2}, task);
  const auto chunk_defs = al_nth(int64_t{3}, task);
  const auto cmodp = al_nth(int64_t{4}, task);
  const auto fn_sigs = al_nth(int64_t{5}, task);
  const auto flm_in = al_nth(int64_t{6}, task);
  const auto fn_lbl_map0 = al_if(((!al_is_null(flm_in)) && al_has(flm_in, al_sym("xa-fpx-preconditions"))), [&]() { return flm_in; }, [&]() { return xa_be_x64_fpx_label_map(flm_in); });
  const auto top_fn = al_nth(int64_t{7}, task);
  const auto wopts = al_nth(int64_t{8}, task);
  const auto init_jit_p = al_nth(int64_t{0}, wopts);
  const auto prof = al_nth(int64_t{1}, wopts);
  const auto inline_p = al_nth(int64_t{2}, wopts);
  const auto pure_clo = al_nth(int64_t{3}, wopts);
  const auto wt4 = al_tail(al_tail(al_tail(al_tail(wopts))));
  const auto hoist_bclo = al_if(al_is_pair(wt4), [&]() { return al_head(wt4); }, [&]() { return nullptr; });
  const auto hoist_tgt = al_if((al_is_pair(wt4) && al_is_pair(al_tail(wt4))), [&]() { return al_head(al_tail(wt4)); }, [&]() { return nullptr; });
  const auto o1_ctx = al_if((al_is_pair(wt4) && al_is_pair(al_tail(wt4)) && al_is_pair(al_tail(al_tail(wt4)))), [&]() { return al_head(al_tail(al_tail(wt4))); }, [&]() { return nullptr; });
  const auto st0 = xa_air_l_mk_st(fn_sigs, AlMap{}, nullptr, base_did);
  const auto st0a = xa_air_l_st_set_opts(st0, pure_clo, nullptr, nullptr, top_fn);
  const auto lr = xa_air_l_lower_defs_loop(chunk_defs, st0a, nullptr);
  if (al_truthy(xa_air_err_p(lr))) {
    throw std::runtime_error(al_str(al_tail(lr)));
  } else {
    const auto hfuncs0 = al_head(al_tail(lr));
    const auto chunk_data = al_tail(al_tail(lr));
    const auto leaf_data = al_if(al_is_null(o1_ctx), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, o1_ctx); });
    const auto dm0 = xa_air_build_data_map_loop(chunk_data, AlMap{});
    const auto data_map = al_if(al_is_null(leaf_data), [&]() { return dm0; }, [&]() { return xa_air_build_data_map_loop(leaf_data, dm0); });
    const auto dk0 = xa_air_h2l_build_data_kinds(chunk_data, AlMap{});
    const auto data_kinds = al_if(al_is_null(leaf_data), [&]() { return dk0; }, [&]() { return xa_air_h2l_build_data_kinds(leaf_data, dk0); });
    const auto hfuncs1 = [&]() -> AlVal {
      if (al_truthy(inline_p)) {
        return xa_air_opt_h_known_clo_local(hfuncs0);
      } else if (!al_is_null(o1_ctx)) {
        return xa_air_m4b_o1_chunk_opt(hfuncs0, o1_ctx, data_kinds);
      } else {
        return hfuncs0;
      }
    }();
    const auto objpfx = xa_cat3("_c", al_str(k), "_");
    const auto fn_lbl_map = xa_air_reg_lifted_lams_pfx_loop(hfuncs1, fn_lbl_map0, objpfx, int64_t{0});
    const auto m0 = xa_cmod_upd(
      cmodp,
      al_sym(":code"),
      nullptr,
      al_sym(":cold"),
      nullptr,
      al_sym(":id"),
      base_id,
      al_sym(":lams"),
      nullptr,
      al_sym(":symord"),
      nullptr,
      al_sym(":strord"),
      nullptr,
      al_sym(":bigord"),
      nullptr,
      al_sym(":quos"),
      nullptr,
      al_sym(":data"),
      xa_air_emit_lam_clos_loop(hfuncs1, fn_lbl_map, top_fn, fn_lbl_map0, nullptr),
      al_sym(":dbg"),
      xa_dws_dbg_worker(xa_cmod_xcmdbg(cmodp), base_id)
    );
    const auto bclo_tbl = [&]() -> AlVal {
      if (al_truthy(init_jit_p)) {
        return AlMap{};
      } else if (!al_is_null(hoist_bclo)) {
        return hoist_bclo;
      } else {
        return xa_air_rt_bclo_table();
      }
    }();
    const auto target = al_if(al_is_null(hoist_tgt), [&]() { return xa_air_ra_target_x64(); }, [&]() { return hoist_tgt; });
    const auto pctx = al_if(al_is_null(prof), [&]() { return nullptr; }, [&]() { return al_cons(xa_cmod_xcmfuns(m0), top_fn); });
    const auto res = xa_air_m4b_par_fused_chunk_loop(
      hfuncs1,
      data_kinds,
      fn_lbl_map,
      data_map,
      bclo_tbl,
      m0,
      xa_stream_new(int64_t{0}, nullptr),
      nullptr,
      target,
      init_jit_p,
      AlMap{},
      nullptr,
      AlMap{},
      nullptr,
      pctx,
      nullptr
    );
    const auto mf = al_nth(int64_t{0}, res);
    const auto csst = al_nth(int64_t{1}, res);
    const auto sdefs = al_nth(int64_t{2}, res);
    const auto jit0 = al_nth(int64_t{3}, res);
    const auto bseen0 = al_nth(int64_t{4}, res);
    const auto bacc0 = al_nth(int64_t{5}, res);
    const auto rt_refs = al_nth(int64_t{6}, res);
    const auto b1 = al_if((al_truthy(jit0) || al_is_null(chunk_data)), [&]() { return al_cons(bseen0, bacc0); }, [&]() { return xa_air_m4b_scan_sexp_bclos(chunk_data, bclo_tbl, bseen0, bacc0); });
    const auto mfd = xa_cmod_xcmdata(mf);
    const auto mfq = xa_cmod_xcmquos(mf);
    const auto b2 = al_if((al_truthy(jit0) || al_is_null(mfd)), [&]() { return b1; }, [&]() { return xa_air_m4b_scan_sexp_bclos(mfd, bclo_tbl, al_head(b1), al_tail(b1)); });
    const auto b3 = al_if((al_truthy(jit0) || al_is_null(mfq)), [&]() { return b2; }, [&]() { return xa_air_m4b_scan_sexp_bclos(mfq, bclo_tbl, al_head(b2), al_tail(b2)); });
    const auto bclos = al_if(al_truthy(jit0), [&]() { return nullptr; }, [&]() { return al_reverse(al_tail(b3)); });
    const auto jit_f = al_or(jit0, [&]() -> AlVal { return xa_air_m4b_any_full_runtime_ref_p(bclos); });
    const auto cpos0 = al_head(csst);
    const auto cpad = al_if(al_truthy(xa_cmod_o2_p(mf)), [&]() { return xa_align32_pad(cpos0); }, [&]() { return int64_t{0}; });
    const auto cpos = al_fx_add(cpos0, cpad);
    const auto cacc = xa_push_nops(cpad, al_nth(int64_t{2}, csst));
    const auto packed = xa_par_pack_cacc(cacc, int64_t{0}, nullptr, nullptr);
    const auto pchunk = al_list(
      cpos,
      al_nth(int64_t{0}, packed),
      al_nth(int64_t{1}, packed),
      al_nth(int64_t{2}, packed),
      sdefs,
      xa_cmod_xcmcold(mf),
      xa_cmod_xcmsymord(mf),
      xa_cmod_xcmstrord(mf),
      xa_cmod_xcmbigord(mf),
      mfq,
      mfd,
      xa_cmod_xcmdbg(mf)
    );
    return al_list(
      pchunk,
      jit_f,
      bclos,
      al_if(al_truthy(jit_f), [&]() { return nullptr; }, [&]() { return rt_refs; })
    );
  }
}

/// Sum cons-cell counts of all static quote images (`>= xa-qs-min-cells` cells) in `(qid . qv)` list `quos`.
// local
[[nodiscard]] AlVal xa_air_m4b_qs_cells_sum(auto quos, auto acc) {
  if (al_is_null(quos)) {
    return acc;
  } else {
    const auto qv = al_tail(al_head(quos));
    const auto n = al_if(al_is_pair(qv), [&]() { return xa_qs_cells_loop(al_list(qv), int64_t{0}); }, [&]() { return int64_t{-1}; });
    return xa_air_m4b_qs_cells_sum(
      al_tail(quos),
      al_if((n >= xa_qs_min_cells()), [&]() { return al_fx_add(acc, n); }, [&]() { return acc; })
    );
  }
}

/// True when `call.rt` callee `rtn` always allocates and returns a fresh boxed `f64` value (`rt_b_f64` is excluded
/// because it returns an existing `f64` argument unchanged, preserving `eq` identity).
// local
[[nodiscard]] AlVal xa_air_m4b_f64_rt_fresh_p(auto op, auto args) {
  return al_and(
    al_equal(op, "call.rt"),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(args),
        [&]() -> AlVal {
          return al_and(
            al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto rtn = al_str(xa_air_v_op_arg1(al_head(args)));
                return (al_equal(rtn, "rt_b_f64_add") ||
                  al_equal(rtn, "rt_b_f64_sub") ||
                  al_equal(rtn, "rt_b_f64_mul") ||
                  al_equal(rtn, "rt_b_f64_div") ||
                  al_equal(rtn, "rt_b_f64_sqrt") ||
                  al_equal(rtn, "rt_b_f64_floor") ||
                  al_equal(rtn, "rt_b_f64_ceil") ||
                  al_equal(rtn, "rt_b_f64_trunc") ||
                  al_equal(rtn, "rt_b_f64_vec_ref") ||
                  al_equal(rtn, "rt_b_f32_vec_ref"));
              }();
            }
          );
        }
      );
    }
  );
}

/// True when `call.rt` callee `rtn` is guaranteed to return a boxed `f64` value (may alias its input, e.g. `rt_b_f64`).
// local
[[nodiscard]] AlVal xa_air_m4b_f64_rt_known_p(auto op, auto args) {
  return al_or(
    xa_air_m4b_f64_rt_fresh_p(op, args),
    [&]() -> AlVal {
      return (al_equal(op, "call.rt") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_head(args))), "rt_b_f64"));
    }
  );
}

/// True when instruction `(op args)` consumes boxed `f64` operands without observing `eq` identity or escaping them.
/// When `allow-unbox-p` is nil, `h.f64.unbox` is treated as escaping so Rule 2(b) leaves box->unbox chains for Rule 1.
// local
[[nodiscard]] AlVal xa_air_m4b_f64_rt_safe_use_p(auto op, auto args, auto allow_unbox_p) {
  return al_or(
    al_and(allow_unbox_p, [&]() -> AlVal { return al_equal(op, "h.f64.unbox"); }),
    [&]() -> AlVal {
      return al_and(
        al_equal(op, "call.rt"),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(args),
            [&]() -> AlVal {
              return al_and(
                al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto rtn = al_str(xa_air_v_op_arg1(al_head(args)));
                    return (al_equal(rtn, "rt_b_f64_add") ||
                      al_equal(rtn, "rt_b_f64_sub") ||
                      al_equal(rtn, "rt_b_f64_mul") ||
                      al_equal(rtn, "rt_b_f64_div") ||
                      al_equal(rtn, "rt_b_f64_sqrt") ||
                      al_equal(rtn, "rt_b_f64_floor") ||
                      al_equal(rtn, "rt_b_f64_ceil") ||
                      al_equal(rtn, "rt_b_f64_trunc") ||
                      al_equal(rtn, "rt_b_f64_lt") ||
                      al_equal(rtn, "rt_b_f64_gt") ||
                      al_equal(rtn, "rt_b_f64_eq") ||
                      al_equal(rtn, "rt_b_f64_to_int") ||
                      al_equal(rtn, "rt_b_f64_vec_set") ||
                      al_equal(rtn, "rt_b_f32_vec_set"));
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

/// Record every variable referenced in operand list `ops` (including inside `blk-ref` and `sw-arm`) into `esc`.
// local
[[nodiscard]] AlVal xa_air_m4b_mark_ops(auto ops, auto esc) {
  if (al_is_null(ops)) {
    return esc;
  } else {
    const auto o = al_head(ops);
    const auto tg = xa_air_v_op_tag(o);
    if (al_eq(tg, al_sym("var"))) {
      return xa_air_m4b_mark_ops(al_tail(ops), al_put(esc, xa_air_v_op_arg1(o), true));
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_m4b_mark_ops(xa_append_fast(al_nth(int64_t{2}, o), al_tail(ops)), esc);
    } else if (al_is_pair(o) && al_eq(al_head(o), al_sym("sw-arm"))) {
      return xa_air_m4b_mark_ops(al_cons(al_nth(int64_t{2}, o), al_tail(ops)), esc);
    } else {
      return xa_air_m4b_mark_ops(al_tail(ops), esc);
    }
  }
}

/// Record operands of instructions that may escape or observe identity on a `val` into `esc`.
// local
[[nodiscard]] AlVal xa_air_m4b_f64_esc_insts(auto insts, auto i, auto n, auto allow_unbox_p, auto esc) {
  if (i >= n) {
    return esc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    return xa_air_m4b_f64_esc_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      allow_unbox_p,
      al_if(al_truthy(xa_air_m4b_f64_rt_safe_use_p(op, args, allow_unbox_p)), [&]() { return esc; }, [&]() { return xa_air_m4b_mark_ops(args, esc); })
    );
  }
}

/// Collect all variables in `blocks` that reach a terminator or any non-f64-consumer instruction.
// local
[[nodiscard]] AlVal xa_air_m4b_f64_esc_blks(auto blocks, auto b, auto nb, auto allow_unbox_p, auto esc) {
  if (b >= nb) {
    return esc;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    const auto e1 = xa_air_m4b_f64_esc_insts(iv, int64_t{0}, al_len(iv), allow_unbox_p, esc);
    const auto e2 = al_if(al_is_null(term), [&]() { return e1; }, [&]() { return xa_air_m4b_mark_ops(xa_air_term_args(term), e1); });
    return xa_air_m4b_f64_esc_blks(blocks, al_fx_add(b, int64_t{1}), nb, allow_unbox_p, e2);
  }
}

/// Live use count of `nm` from incremental map `rem` (falling back to initial `uses`).
// local
[[nodiscard]] AlVal xa_air_m4b_live_use(auto nm, auto uses, auto rem) {
  const auto c0 = al_get(rem, nm);
  const auto c = al_if(al_is_null(c0), [&]() { return al_get(uses, nm); }, [&]() { return c0; });
  if (al_is_int(c)) {
    return c;
  } else {
    return int64_t{0};
  }
}

/// Update live use counts `rem` when folding instruction `d0 -> tgt` that consumed operand `consumed`.
// local
[[nodiscard]] AlVal xa_air_m4b_transfer_uses(auto d0, auto consumed, auto tgt, auto uses, auto rem) {
  const auto dc = xa_air_m4b_live_use(d0, uses, rem);
  const auto cc = xa_air_m4b_live_use(consumed, uses, rem);
  const auto r1 = al_put(rem, consumed, al_fx_sub(cc, int64_t{1}));
  const auto tc = xa_air_m4b_live_use(tgt, uses, r1);
  return al_put(r1, tgt, al_fx_add(tc, dc));
}

/// Fast check for whether any instruction in `blocks` is `h.f64.box` or `h.f64.unbox`.
// local
[[nodiscard]] AlVal xa_air_m4b_has_f64_box_insts_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto op = al_str(xa_air_inst_op(al_vec_ref(insts, i)));
    return (al_equal(op, "h.f64.box") || al_equal(op, "h.f64.unbox"));
  }())) {
    return true;
  } else {
    return xa_air_m4b_has_f64_box_insts_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// Fast scan across all blocks of a function to skip `xa-air-m4b-f64-clean` with zero allocations when absent.
// local
[[nodiscard]] AlVal xa_air_m4b_has_f64_box_p(auto blocks, auto b, auto nb) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blocks, b));
    if (al_truthy(xa_air_m4b_has_f64_box_insts_p(iv, int64_t{0}, al_len(iv)))) {
      return true;
    } else {
      return xa_air_m4b_has_f64_box_p(blocks, al_fx_add(b, int64_t{1}), nb);
    }
  }
}

/// Fold same-block `(h.f64.unbox (h.f64.box raw))` and `(h.f64.box (h.f64.unbox x))` roundtrips in one block.
/// `st` is `(box-src unb-src fresh-f64 known-f64 rem cand-dead sub chg)`. Returns `(insts-vec rem cand-dead sub chg)`.
// local
[[nodiscard]] AlVal xa_air_m4b_f64_clean_insts(auto insts, auto i, auto n, auto vt, auto kinds, auto uses, auto esc, auto st, auto acc) {
  if (i >= n) {
    return al_list(
      xa_air_list_to_vec(al_reverse(acc)),
      al_nth(int64_t{4}, st),
      al_nth(int64_t{5}, st),
      al_nth(int64_t{6}, st),
      al_nth(int64_t{7}, st)
    );
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto sub = al_nth(int64_t{6}, st);
    const auto args0 = xa_air_inst_args(ins);
    const auto args = al_if((al_len(sub) == int64_t{0}), [&]() { return args0; }, [&]() { return xa_air_opt_subst_ops(args0, sub, nullptr); });
    const auto ins1 = [&]() -> AlVal {
      if (al_eq(args, args0)) {
        return ins;
      } else {
        return xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          xa_air_inst_op(ins),
          args,
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
      }
    }();
    const auto ds = xa_air_inst_dsts(ins);
    const auto d0 = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto uq = al_or(
      xa_air_v_has_fact_p(xa_air_inst_facts(ins), "unique"),
      [&]() -> AlVal {
        return al_and(d0, [&]() -> AlVal { return xa_air_opt_h_inline_dsts_unique_p(ds, vt); });
      }
    );
    const auto a0v = [&]() -> AlVal {
      if (al_is_pair(args) &&
        al_is_null(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
        return xa_air_v_op_arg1(al_head(args));
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(d0) &&
      (!al_truthy(uq)) &&
      al_truthy(a0v) &&
      al_equal(op, "h.f64.unbox") &&
      al_has(al_nth(int64_t{0}, st), a0v)) {
      const auto raw = al_get(al_nth(int64_t{0}, st), a0v);
      const auto rem1 = xa_air_m4b_transfer_uses(d0, a0v, raw, uses, al_nth(int64_t{4}, st));
      return xa_air_m4b_f64_clean_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        kinds,
        uses,
        esc,
        al_list(
          al_nth(int64_t{0}, st),
          al_nth(int64_t{1}, st),
          al_nth(int64_t{2}, st),
          al_nth(int64_t{3}, st),
          rem1,
          al_put(al_nth(int64_t{5}, st), a0v, true),
          al_put(sub, d0, al_list(al_sym("var"), raw)),
          true
        ),
        acc
      );
    } else if (al_truthy(d0) &&
      (!al_truthy(uq)) &&
      al_truthy(a0v) &&
      al_equal(op, "h.f64.box") &&
      al_has(al_nth(int64_t{1}, st), a0v) &&
      al_truthy([&]() -> AlVal {
        const auto x = al_get(al_nth(int64_t{1}, st), a0v);
        return al_and(
          (!(al_truthy(xa_air_v_has_fact_p(xa_air_v_val_facts(x, vt), "unique")))),
          [&]() -> AlVal {
            return al_or(
              (al_has(al_nth(int64_t{2}, st), x) &&
                (xa_air_m4b_live_use(x, uses, al_nth(int64_t{4}, st)) == int64_t{1}) &&
                (xa_air_m4b_live_use(a0v, uses, al_nth(int64_t{4}, st)) == int64_t{1})),
              [&]() -> AlVal {
                return al_and(
                  (!(al_has(esc, d0))),
                  [&]() -> AlVal {
                    return al_or(
                      al_has(al_nth(int64_t{3}, st), x),
                      [&]() -> AlVal {
                        return xa_air_opt_h_facts_satisfy_p(xa_air_v_val_facts(x, vt), "f64");
                      }
                    );
                  }
                );
              }
            );
          }
        );
      }())) {
      const auto x = al_get(al_nth(int64_t{1}, st), a0v);
      const auto fr1 = al_if(al_has(al_nth(int64_t{2}, st), x), [&]() { return al_del(al_nth(int64_t{2}, st), x); }, [&]() { return al_nth(int64_t{2}, st); });
      const auto rem1 = xa_air_m4b_transfer_uses(d0, a0v, x, uses, al_nth(int64_t{4}, st));
      return xa_air_m4b_f64_clean_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        kinds,
        uses,
        esc,
        al_list(
          al_nth(int64_t{0}, st),
          al_nth(int64_t{1}, st),
          fr1,
          al_nth(int64_t{3}, st),
          rem1,
          al_put(al_nth(int64_t{5}, st), a0v, true),
          al_put(sub, d0, al_list(al_sym("var"), x)),
          true
        ),
        acc
      );
    } else {
      const auto bs1 = al_if((al_truthy(d0) && (!al_truthy(uq)) && al_truthy(a0v) && al_equal(op, "h.f64.box")), [&]() { return al_put(al_nth(int64_t{0}, st), d0, a0v); }, [&]() { return al_nth(int64_t{0}, st); });
      const auto us1 = al_if((al_truthy(d0) && (!al_truthy(uq)) && al_truthy(a0v) && al_equal(op, "h.f64.unbox")), [&]() { return al_put(al_nth(int64_t{1}, st), d0, a0v); }, [&]() { return al_nth(int64_t{1}, st); });
      const auto is_fr = al_and(
        d0,
        [&]() -> AlVal {
          return al_and(
            (!al_truthy(uq)),
            [&]() -> AlVal {
              return al_or(
                al_equal(op, "h.f64.box"),
                [&]() -> AlVal {
                  return xa_air_m4b_f64_rt_fresh_p(op, args);
                }
              );
            }
          );
        }
      );
      const auto fr1 = al_if(al_truthy(is_fr), [&]() { return al_put(al_nth(int64_t{2}, st), d0, true); }, [&]() { return al_nth(int64_t{2}, st); });
      const auto is_kn = al_or(
        is_fr,
        [&]() -> AlVal {
          return al_or(
            al_and(
              d0,
              [&]() -> AlVal {
                return al_and((!al_truthy(uq)), [&]() -> AlVal { return xa_air_m4b_f64_rt_known_p(op, args); });
              }
            ),
            [&]() -> AlVal {
              return al_and(
                d0,
                [&]() -> AlVal {
                  return ((!al_is_null(kinds)) &&
                    al_equal(op, "h.const") &&
                    al_is_pair(args) &&
                    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-data")) &&
                    al_equal(xa_sb_get_val(al_str(xa_air_v_op_arg1(al_head(args))), kinds), "f64"));
                }
              );
            }
          );
        }
      );
      const auto kn1 = al_if(al_truthy(is_kn), [&]() { return al_put(al_nth(int64_t{3}, st), d0, true); }, [&]() { return al_nth(int64_t{3}, st); });
      return xa_air_m4b_f64_clean_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        kinds,
        uses,
        esc,
        al_list(
          bs1,
          us1,
          fr1,
          kn1,
          al_nth(int64_t{4}, st),
          al_nth(int64_t{5}, st),
          sub,
          al_nth(int64_t{7}, st)
        ),
        al_cons(ins1, acc)
      );
    }
  }
}

/// Filter instructions of `iv` dropping any `cand-dead` def whose final post-substitution use count in `uses2` is 0.
// local
[[nodiscard]] AlVal xa_air_m4b_prune_dead_insts(auto iv, auto i, auto n, auto cand_dead, auto uses2, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto d0 = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto drop = al_and(
      d0,
      [&]() -> AlVal {
        return (al_has(cand_dead, d0) && al_is_null(al_get(uses2, d0)));
      }
    );
    return xa_air_m4b_prune_dead_insts(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      cand_dead,
      uses2,
      al_if(al_truthy(drop), [&]() { return acc; }, [&]() { return al_cons(ins, acc); })
    );
  }
}

/// Drop truly dead `cand-dead` box/unbox instructions across all substituted blocks using exact post-subst `uses2`.
// local
[[nodiscard]] AlVal xa_air_m4b_prune_dead_blks(auto blocks, auto b, auto nb, auto cand_dead, auto uses2, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto niv = xa_air_m4b_prune_dead_insts(iv, int64_t{0}, al_len(iv), cand_dead, uses2, nullptr);
    return xa_air_m4b_prune_dead_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      cand_dead,
      uses2,
      al_cons(xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        niv,
        xa_air_blk_term(blk),
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Run same-block `h.f64.box`/`h.f64.unbox` cleanup over all blocks of a function.
// local
[[nodiscard]] AlVal xa_air_m4b_f64_clean_blks(auto blocks, auto b, auto nb, auto vt, auto kinds, auto uses, auto esc, auto rem, auto cdead, auto sub, auto chg, auto acc) {
  if (b >= nb) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), cdead, sub, chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto r = xa_air_m4b_f64_clean_insts(
      iv,
      int64_t{0},
      al_len(iv),
      vt,
      kinds,
      uses,
      esc,
      al_list(AlMap{}, AlMap{}, AlMap{}, AlMap{}, rem, cdead, sub, chg),
      nullptr
    );
    const auto sub1 = al_nth(int64_t{3}, r);
    const auto term0 = xa_air_blk_term(blk);
    const auto term1 = al_if((al_len(sub1) == int64_t{0}), [&]() { return term0; }, [&]() { return xa_air_opt_subst_term(term0, sub1); });
    return xa_air_m4b_f64_clean_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      vt,
      kinds,
      uses,
      esc,
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      sub1,
      al_nth(int64_t{4}, r),
      al_cons(xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        al_nth(int64_t{0}, r),
        term1,
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Eliminate redundant same-block `h.f64.box`/`h.f64.unbox` pairs left by M4b jump merging or -O1 `_rmv` unboxing.
[[nodiscard]] AlVal xa_air_m4b_f64_clean(auto fn, auto kinds) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  if (!(al_truthy(xa_air_m4b_has_f64_box_p(blocks, int64_t{0}, nb)))) {
    return fn;
  } else {
    const auto vt = xa_air_fn_valtbl(fn);
    const auto uses = xa_air_opt_count_uses_blks(blocks, int64_t{0}, nb, AlMap{});
    const auto esc = xa_air_m4b_f64_esc_blks(blocks, int64_t{0}, nb, nullptr, AlMap{});
    const auto r = xa_air_m4b_f64_clean_blks(
      blocks,
      int64_t{0},
      nb,
      vt,
      kinds,
      uses,
      esc,
      AlMap{},
      AlMap{},
      AlMap{},
      nullptr,
      nullptr
    );
    if (!(al_truthy(al_nth(int64_t{3}, r)))) {
      return fn;
    } else {
      const auto bs1 = al_nth(int64_t{0}, r);
      const auto cdead = al_nth(int64_t{1}, r);
      const auto sub = al_nth(int64_t{2}, r);
      const auto bs2 = al_if((al_len(sub) == int64_t{0}), [&]() { return bs1; }, [&]() { return xa_air_opt_apply_subst_blks(bs1, int64_t{0}, al_len(bs1), sub, nullptr); });
      const auto bs3 = [&]() -> AlVal {
        if (al_len(cdead) == int64_t{0}) {
          return bs2;
        } else {
          return xa_air_m4b_prune_dead_blks(
            bs2,
            int64_t{0},
            al_len(bs2),
            cdead,
            xa_air_opt_count_uses_blks(bs2, int64_t{0}, al_len(bs2), AlMap{}),
            nullptr
          );
        }
      }();
      return xa_air_opt_rebuild_fn(fn, bs3);
    }
  }
}

/// True when `fn` is a closed-world `_rmv` / `_rmv6` multi-return worker eligible for in-place `f64` slot unboxing.
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_worker_p(auto fn) {
  const auto nm = xa_air_fn_name(fn);
  const auto rets = xa_air_fn_rets(fn);
  const auto n = xa_list_len(rets);
  return al_and(
    xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "closed-world"),
    [&]() -> AlVal {
      return al_and(
        al_or(
          xa_air_w13b_ends_with_p(nm, "_rmv"),
          [&]() -> AlVal {
            return xa_air_w13b_ends_with_p(nm, "_rmv6");
          }
        ),
        [&]() -> AlVal {
          return al_and(
            (n >= int64_t{2}),
            [&]() -> AlVal {
              return al_and((n <= int64_t{8}), [&]() -> AlVal { return xa_air_ipa_all_val_p(rets); });
            }
          );
        }
      );
    }
  );
}

/// True when `fns` contains at least one closed-world `_rmv` / `_rmv6` worker.
[[nodiscard]] AlVal xa_air_m4b_rmv_any_p(auto fns) {
  if (al_is_null(fns)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto nm = xa_air_fn_name(al_head(fns));
    return al_and(
      xa_air_v_has_attr_p(xa_air_fn_attrs(al_head(fns)), "closed-world"),
      [&]() -> AlVal {
        return al_or(
          xa_air_w13b_ends_with_p(nm, "_rmv"),
          [&]() -> AlVal {
            return xa_air_w13b_ends_with_p(nm, "_rmv6");
          }
        );
      }
    );
  }())) {
    return true;
  } else {
    return xa_air_m4b_rmv_any_p(al_tail(fns));
  }
}

/// True when any function in `fns` already carries the `raw-mv` attribute (indicating `xa-air-w13b-promote-mod` ran).
[[nodiscard]] AlVal xa_air_m4b_any_raw_mv_p(auto fns) {
  if (al_is_null(fns)) {
    return nullptr;
  } else if (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(al_head(fns)), "raw-mv"))) {
    return true;
  } else {
    return xa_air_m4b_any_raw_mv_p(al_tail(fns));
  }
}

/// True when S-expression worklist `stk` contains a `(values ...)` form anywhere outside quotes.
// local
[[nodiscard]] AlVal xa_air_m4b_sexp_has_values_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(x)) {
      return xa_air_m4b_sexp_has_values_p(rem);
    } else if (al_eq(al_head(x), al_sym("quote"))) {
      return xa_air_m4b_sexp_has_values_p(rem);
    } else if (al_is_sym(al_head(x)) &&
      al_equal(al_str(al_head(x)), "values") &&
      al_is_pair(al_tail(x)) &&
      al_is_pair(al_tail(al_tail(x)))) {
      return true;
    } else {
      return xa_air_m4b_sexp_has_values_p(al_cons(al_head(x), al_cons(al_tail(x), rem)));
    }
  }
}

/// True when any private `def-` in `names` contains a multi-value `(values ...)` form.
// local
[[nodiscard]] AlVal xa_air_m4b_priv_has_values_p(auto names, auto funs) {
  if (al_is_null(names)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto rec = xa_sb_get_val(al_head(names), funs);
    return al_and(
      al_is_pair(rec),
      [&]() -> AlVal {
        return xa_air_m4b_sexp_has_values_p(al_nth(int64_t{3}, rec));
      }
    );
  }())) {
    return true;
  } else {
    return xa_air_m4b_priv_has_values_p(al_tail(names), funs);
  }
}

/// Fast AST check for whether `-O1` `cmod` can produce any closed-world `_rmv` workers.
[[nodiscard]] AlVal xa_air_m4b_o1_has_rmv_p(auto cmod) {
  return al_and(
    xa_air_w13b_mode_on_p(cmod),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto exports = xa_build_name_set(xa_cmod_xcmexports(cmod), nullptr);
        const auto priv = xa_air_m4b_inline_private(
          xa_cmod_xcmfunord(cmod),
          xa_cmod_xcmlocals(cmod),
          exports,
          nullptr
        );
        return xa_air_m4b_priv_has_values_p(priv, xa_cmod_xcmfuns(cmod));
      }();
    }
  );
}

/// Collect eligible closed-world `_rmv` workers into map `acc`.
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_collect_cands(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    return xa_air_m4b_rmv_collect_cands(
      al_tail(fns),
      al_if(al_truthy(xa_air_m4b_rmv_worker_p(fn)), [&]() { return al_put(acc, xa_air_fn_name(fn), fn); }, [&]() { return acc; })
    );
  }
}

/// Bitmask of destination indices `j` in `dsts` whose variable appears in `esc` (cannot unbox `'const` slots).
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_dst_esc_mask(auto dsts, auto j, auto esc, auto mask) {
  if (al_is_null(dsts)) {
    return mask;
  } else {
    const auto nm = xa_air_v_dst_name(al_head(dsts));
    return xa_air_m4b_rmv_dst_esc_mask(
      al_tail(dsts),
      al_fx_add(j, int64_t{1}),
      esc,
      al_if(al_has(esc, nm), [&]() { return (mask | al_shl(int64_t{1}, j)); }, [&]() { return mask; })
    );
  }
}

/// Scan instructions of one caller block for calls targeting `_rmv` candidates `cands`, updating `(bad . ncm)`.
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_scan_insts(auto insts, auto i, auto n, auto vt, auto esc, auto cands, auto bad, auto ncm) {
  if (i >= n) {
    return al_cons(bad, ncm);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto cname = [&]() -> AlVal {
      if ((al_equal(op, "call") || al_equal(op, "call.u")) &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
        return al_str(xa_air_v_op_arg1(al_head(args)));
      } else {
        return nullptr;
      }
    }();
    const auto cfn = al_if(al_is_null(cname), [&]() { return nullptr; }, [&]() { return al_get(cands, cname); });
    if (al_is_null(cfn)) {
      return xa_air_m4b_rmv_scan_insts(insts, al_fx_add(i, int64_t{1}), n, vt, esc, cands, bad, ncm);
    } else {
      const auto ok = al_and(
        al_equal(op, "call"),
        [&]() -> AlVal {
          return al_and(
            xa_air_ipa_call_ok_p(ins, vt),
            [&]() -> AlVal {
              return al_and(
                al_is_null(xa_air_inst_facts(ins)),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(xa_air_v_get_attr(xa_air_inst_attrs(ins), "abi")),
                    [&]() -> AlVal {
                      return al_and(
                        xa_air_opt_h_inline_args_match_p(al_tail(args), xa_air_fn_params(cfn), vt),
                        [&]() -> AlVal {
                          return xa_air_opt_h_inline_dsts_match_p(xa_air_inst_dsts(ins), xa_air_fn_rets(cfn));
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
      const auto nbad = al_if(al_truthy(ok), [&]() { return bad; }, [&]() { return al_put(bad, cname, true); });
      const auto m0 = [&]() -> AlVal {
        const auto v = al_get(ncm, cname);
        if (al_is_null(v)) {
          return int64_t{0};
        } else {
          return v;
        }
      }();
      const auto m1 = xa_air_m4b_rmv_dst_esc_mask(xa_air_inst_dsts(ins), int64_t{0}, esc, m0);
      return xa_air_m4b_rmv_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        esc,
        cands,
        nbad,
        al_put(ncm, cname, m1)
      );
    }
  }
}

/// Scan blocks of one caller for `_rmv` call safety and non-plain `tailcall` / `tailcall.u` into candidates.
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_scan_blks(auto blocks, auto b, auto nb, auto vt, auto esc, auto cands, auto bad, auto ncm) {
  if (b >= nb) {
    return al_cons(bad, ncm);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto r = xa_air_m4b_rmv_scan_insts(iv, int64_t{0}, al_len(iv), vt, esc, cands, bad, ncm);
    const auto term = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    const auto tc = [&]() -> AlVal {
      if ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
        al_is_pair(targs) &&
        al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("imm-sym"))) {
        return al_str(xa_air_v_op_arg1(al_head(targs)));
      } else {
        return nullptr;
      }
    }();
    const auto nbad = [&]() -> AlVal {
      if (al_truthy(tc) &&
        al_has(cands, tc) &&
        (al_equal(top, "tailcall.u") || (!al_is_null(xa_air_term_attrs(term))))) {
        return al_put(al_head(r), tc, true);
      } else {
        return al_head(r);
      }
    }();
    return xa_air_m4b_rmv_scan_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      vt,
      esc,
      cands,
      nbad,
      al_tail(r)
    );
  }
}

/// Scan all callers in `fns` for unsafe `_rmv` sites and per-slot escape masks. Returns `(bad . ncm)`.
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_scan_callers(auto fns, auto cands, auto bad, auto ncm) {
  if (al_is_null(fns)) {
    return al_cons(bad, ncm);
  } else {
    const auto fn = al_head(fns);
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    const auto esc = xa_air_m4b_f64_esc_blks(blks, int64_t{0}, nb, true, AlMap{});
    const auto r = xa_air_m4b_rmv_scan_blks(
      blks,
      int64_t{0},
      nb,
      xa_air_fn_valtbl(fn),
      esc,
      cands,
      bad,
      ncm
    );
    return xa_air_m4b_rmv_scan_callers(al_tail(fns), cands, al_head(r), al_tail(r));
  }
}

/// True when operand `op` has exact use count 1 at every hop along single-edge params and checks back to a fresh
/// non-aliasing producer (rejecting `rt_b_f64` and any box that also escapes into a list, vec, or sibling slot).
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_unique_chain_p(auto op, auto vt, auto blocks, auto inc1, auto use_cnt, auto fuel) {
  if ((fuel <= int64_t{0}) || (!(al_eq(xa_air_v_op_tag(op), al_sym("var"))))) {
    return nullptr;
  } else {
    const auto nm = xa_air_v_op_arg1(op);
    if (!(al_equal(al_get(use_cnt, nm), int64_t{1}))) {
      return nullptr;
    } else {
      const auto ve = al_get(vt, nm);
      const auto dop = al_if(al_is_null(ve), [&]() { return ""; }, [&]() { return al_nth(int64_t{5}, ve); });
      if (al_equal(dop, "param")) {
        const auto blk = al_vec_ref(blocks, al_nth(int64_t{3}, ve));
        const auto args = al_get(inc1, xa_air_blk_name(blk));
        const auto j = al_if(al_is_null(args), [&]() { return int64_t{-1}; }, [&]() { return xa_air_ipa_param_idx(xa_air_blk_params(blk), nm, int64_t{0}); });
        if ((j < int64_t{0}) || (j >= xa_list_len(args))) {
          return nullptr;
        } else {
          return xa_air_m4b_rmv_unique_chain_p(
            al_nth(j, args),
            vt,
            blocks,
            inc1,
            use_cnt,
            al_fx_sub(fuel, int64_t{1})
          );
        }
      } else if (al_equal(dop, "h.check") || al_equal(dop, "h.refine")) {
        const auto ins = xa_air_ipa_def_inst(nm, vt, blocks);
        const auto args = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
        const auto src = al_if(al_equal(dop, "h.check"), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
        if (al_is_null(src)) {
          return nullptr;
        } else {
          return xa_air_m4b_rmv_unique_chain_p(
            src,
            vt,
            blocks,
            inc1,
            use_cnt,
            al_fx_sub(fuel, int64_t{1})
          );
        }
      } else if (al_equal(dop, "call.rt")) {
        const auto ins = xa_air_ipa_def_inst(nm, vt, blocks);
        const auto args = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
        return (!(al_is_pair(args) &&
          al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
          al_equal(al_str(xa_air_v_op_arg1(al_head(args))), "rt_b_f64")));
      } else {
        return true;
      }
    }
  }
}

/// Classify slot `j` across all return `sites`: `'f64` when every site is uniquely-used fresh (or fresh/const with >=1
/// uniquely-used fresh and `allow-const` true), else `'val`.
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_slot_cls(auto sites, auto j, auto ctx, auto use_cnt, auto allow_const, auto has_fresh) {
  if (al_is_null(sites)) {
    if (al_truthy(has_fresh)) {
      return al_sym("f64");
    } else {
      return al_sym("val");
    }
  } else {
    const auto op = al_nth(j, al_nth(int64_t{1}, al_head(sites)));
    const auto c = xa_air_ipa_f64_class(op, ctx);
    if (al_eq(c, al_sym("fresh")) &&
      al_truthy(xa_air_m4b_rmv_unique_chain_p(
        op,
        al_nth(int64_t{0}, ctx),
        al_nth(int64_t{1}, ctx),
        al_nth(int64_t{2}, ctx),
        use_cnt,
        int64_t{16}
      ))) {
      return xa_air_m4b_rmv_slot_cls(al_tail(sites), j, ctx, use_cnt, allow_const, true);
    } else if (al_truthy(allow_const) && al_eq(c, al_sym("const"))) {
      return xa_air_m4b_rmv_slot_cls(al_tail(sites), j, ctx, use_cnt, allow_const, has_fresh);
    } else {
      return al_sym("val");
    }
  }
}

/// Classify all `n` return slots of a candidate `_rmv` worker from `j` upward.
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_cls_loop(auto sites, auto j, auto n, auto ctx, auto use_cnt, auto ncm, auto acc) {
  if (j >= n) {
    return al_reverse(acc);
  } else {
    const auto allow_c = ((ncm & al_shl(int64_t{1}, j)) == int64_t{0});
    return xa_air_m4b_rmv_cls_loop(
      sites,
      al_fx_add(j, int64_t{1}),
      n,
      ctx,
      use_cnt,
      ncm,
      al_cons(xa_air_m4b_rmv_slot_cls(sites, j, ctx, use_cnt, allow_c, nullptr), acc)
    );
  }
}

/// True when `cls` fits `raw-mv` hardware registers (`ng <= 4`, `nf <= fp-lim`, `ng + nf <= 8`).
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_lanes_ok_p(auto cls, auto fp_lim, auto ng, auto nf) {
  if (al_is_null(cls)) {
    return ((ng <= int64_t{4}) && (nf <= fp_lim) && (al_fx_add(ng, nf) <= int64_t{8}));
  } else if (al_eq(al_head(cls), al_sym("f64"))) {
    return xa_air_m4b_rmv_lanes_ok_p(al_tail(cls), fp_lim, ng, al_fx_add(nf, int64_t{1}));
  } else {
    return xa_air_m4b_rmv_lanes_ok_p(al_tail(cls), fp_lim, al_fx_add(ng, int64_t{1}), nf);
  }
}

/// Local multi-return `f64`-unboxing analysis of closed-world `_rmv` worker `fn` (`2..8` slots).
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_local(auto fn, auto dk, auto ncm) {
  const auto nm = xa_air_fn_name(fn);
  const auto rets = xa_air_fn_rets(fn);
  const auto n = xa_list_len(rets);
  const auto fp_lim = (al_truthy(xa_air_w13b_ends_with_p(nm, "_rmv6")) ? int64_t{6} : int64_t{8});
  if (!(al_truthy(xa_air_ipa_callee_ok_p(fn, int64_t{600})))) {
    return nullptr;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    const auto inc = xa_air_ipa_inc_blks(blocks, int64_t{0}, nb, AlMap{});
    const auto rc = xa_air_ipa_rj_cands(blocks, int64_t{0}, nb, n, inc, AlMap{});
    const auto joins = xa_air_ipa_rj_keep(al_map_keys(rc), rc, al_fx_add(al_len(rc), int64_t{1}), AlMap{});
    const auto sf = xa_air_ipa_ret_sites(blocks, int64_t{0}, nb, joins, nullptr, nullptr);
    if (al_is_null(sf) ||
      (al_is_null(al_nth(int64_t{0}, sf)) && al_is_null(al_nth(int64_t{1}, sf)))) {
      return nullptr;
    } else {
      const auto vt = xa_air_fn_valtbl(fn);
      const auto use_cnt = xa_air_opt_count_uses_blks(blocks, int64_t{0}, nb, AlMap{});
      const auto ctx = al_list(
        vt,
        blocks,
        xa_air_ipa_inc1(al_map_keys(inc), inc, xa_air_blk_name(al_at_c<0>(blocks)), AlMap{}),
        dk
      );
      const auto cls = [&]() -> AlVal {
        if (al_is_null(al_nth(int64_t{0}, sf))) {
          return nullptr;
        } else {
          return xa_air_m4b_rmv_cls_loop(
            al_nth(int64_t{0}, sf),
            int64_t{0},
            n,
            ctx,
            use_cnt,
            ncm,
            nullptr
          );
        }
      }();
      const auto sp = [&]() -> AlVal {
        if (al_truthy(cls) &&
          al_truthy(xa_air_v_in_list_p(al_sym("f64"), cls)) &&
          al_truthy(xa_air_m4b_rmv_lanes_ok_p(cls, fp_lim, int64_t{0}, int64_t{0}))) {
          return al_list(al_sym("mv"), cls);
        } else {
          return nullptr;
        }
      }();
      return al_list(al_nth(int64_t{0}, sf), al_nth(int64_t{1}, sf), joins, sp, ctx, use_cnt);
    }
  }
}

/// Analyze all non-escaped, non-bad `_rmv` candidates in `names` into `(lcs . specs)`.
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_analyze(auto names, auto cands, auto esc, auto bad_mv, auto bad, auto nstail, auto ncm, auto dk, auto lcs, auto specs) {
  if (al_is_null(names)) {
    return al_cons(lcs, specs);
  } else {
    const auto nm = al_head(names);
    const auto skip = (al_has(esc, nm) || al_has(bad_mv, nm) || al_has(bad, nm));
    const auto mask = [&]() -> AlVal {
      if (al_has(nstail, nm)) {
        return int64_t{-1};
      } else {
        const auto v = al_get(ncm, nm);
        if (al_is_null(v)) {
          return int64_t{0};
        } else {
          return v;
        }
      }
    }();
    const auto lc = al_if(al_truthy(skip), [&]() { return nullptr; }, [&]() { return xa_air_m4b_rmv_local(al_get(cands, nm), dk, mask); });
    const auto sp0 = al_if(al_is_null(lc), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{3}, lc); });
    return xa_air_m4b_rmv_analyze(
      al_tail(names),
      cands,
      esc,
      bad_mv,
      bad,
      nstail,
      ncm,
      dk,
      al_if(al_is_null(lc), [&]() { return lcs; }, [&]() { return al_put(lcs, nm, lc); }),
      [&]() -> AlVal {
        if (al_is_null(lc)) {
          return specs;
        } else if (!al_is_null(sp0)) {
          return al_put(specs, nm, sp0);
        } else if (!(al_is_null(al_nth(int64_t{1}, lc)))) {
          return al_put(specs, nm, al_sym("pending"));
        } else {
          return specs;
        }
      }()
    );
  }
}

/// Resolve forwarding `fwds` of candidate `nm` against `specs`: returns `cur`, `'pending`, or `nil` (reject).
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_fwds_ok(auto fwds, auto nm, auto cur, auto specs) {
  if (al_is_null(fwds)) {
    return cur;
  } else {
    const auto tgt = al_nth(int64_t{1}, al_head(fwds));
    const auto tsp = al_if(al_equal(tgt, nm), [&]() { return cur; }, [&]() { return al_get(specs, tgt); });
    if (al_equal(tgt, nm)) {
      return xa_air_m4b_rmv_fwds_ok(al_tail(fwds), nm, cur, specs);
    } else if (al_is_null(tsp)) {
      return nullptr;
    } else if (al_eq(tsp, al_sym("pending"))) {
      return xa_air_m4b_rmv_fwds_ok(
        al_tail(fwds),
        nm,
        al_if(al_is_null(cur), [&]() { return al_sym("pending"); }, [&]() { return cur; }),
        specs
      );
    } else if (al_is_null(cur) || al_eq(cur, al_sym("pending"))) {
      return xa_air_m4b_rmv_fwds_ok(al_tail(fwds), nm, tsp, specs);
    } else if (al_equal(cur, tsp)) {
      return xa_air_m4b_rmv_fwds_ok(al_tail(fwds), nm, cur, specs);
    } else {
      return nullptr;
    }
  }
}

/// True when every tailcall target in `tgts` of caller `caller` agrees with `caller`'s spec in `specs`.
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_tedge_ok_p(auto tgts, auto caller, auto csp, auto specs) {
  if (al_is_null(tgts)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto tgt = al_head(tgts);
    const auto tsp = al_if(al_is_sym(tgt), [&]() { return nullptr; }, [&]() { return al_get(specs, tgt); });
    return (((!al_is_null(csp)) && (!(al_equal(csp, tsp)))) ||
      ((!al_is_null(tsp)) && (!(al_equal(csp, tsp)))));
  }())) {
    return nullptr;
  } else {
    return xa_air_m4b_rmv_tedge_ok_p(al_tail(tgts), caller, csp, specs);
  }
}

/// Demote any candidate in `specs` touched by an inconsistent tailcall edge in `tkeys` / `tedges`.
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_demote_tedges(auto tkeys, auto tedges, auto specs, auto chg) {
  if (al_is_null(tkeys)) {
    return al_cons(specs, chg);
  } else {
    const auto caller = al_head(tkeys);
    const auto tgts = al_get(tedges, caller);
    const auto csp = al_get(specs, caller);
    if (al_truthy(xa_air_m4b_rmv_tedge_ok_p(tgts, caller, csp, specs))) {
      return xa_air_m4b_rmv_demote_tedges(al_tail(tkeys), tedges, specs, chg);
    } else {
      const auto s1 = al_if(al_is_null(csp), [&]() { return specs; }, [&]() { return al_del(specs, caller); });
      const auto s2 = xa_air_m4b_rmv_del_tgts(tgts, s1);
      return xa_air_m4b_rmv_demote_tedges(al_tail(tkeys), tedges, s2, true);
    }
  }
}

/// Remove every string target in `tgts` present in `specs`.
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_del_tgts(auto tgts, auto specs) {
  if (al_is_null(tgts)) {
    return specs;
  } else {
    const auto t0 = al_head(tgts);
    return xa_air_m4b_rmv_del_tgts(
      al_tail(tgts),
      al_if((al_is_str(t0) && al_has(specs, t0)), [&]() { return al_del(specs, t0); }, [&]() { return specs; })
    );
  }
}

/// One pass resolving `fwds` and checking symmetric tailcall agreement across `lcs` and `tedges`.
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_fix_step(auto names, auto lcs, auto specs, auto acc, auto chg) {
  if (al_is_null(names)) {
    return al_cons(acc, chg);
  } else {
    const auto nm = al_head(names);
    const auto old = al_get(specs, nm);
    const auto lc = al_get(lcs, nm);
    const auto cur = al_if((al_is_null(old) || al_eq(old, al_sym("pending"))), [&]() { return al_nth(int64_t{3}, lc); }, [&]() { return old; });
    const auto nxt = al_if(al_is_null(old), [&]() { return nullptr; }, [&]() { return xa_air_m4b_rmv_fwds_ok(al_nth(int64_t{1}, lc), nm, cur, specs); });
    return xa_air_m4b_rmv_fix_step(
      al_tail(names),
      lcs,
      specs,
      al_if(al_is_null(nxt), [&]() { return acc; }, [&]() { return al_put(acc, nm, nxt); }),
      al_or(chg, [&]() -> AlVal { return (!(al_equal(nxt, old))); })
    );
  }
}

/// Drop any unresolved `'pending` entries from `specs`.
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_drop_pending(auto names, auto specs, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto sp = al_get(specs, al_head(names));
    return xa_air_m4b_rmv_drop_pending(
      al_tail(names),
      specs,
      al_if((al_is_pair(sp) && al_eq(al_head(sp), al_sym("mv"))), [&]() { return al_put(acc, al_head(names), sp); }, [&]() { return acc; })
    );
  }
}

/// Resolve forwarding `fwds` to fixpoint before dropping unresolved `'pending` entries.
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_resolve_loop(auto names, auto lcs, auto specs, auto fuel) {
  if (fuel <= int64_t{0}) {
    return xa_air_m4b_rmv_drop_pending(al_map_keys(specs), specs, AlMap{});
  } else {
    const auto r = xa_air_m4b_rmv_fix_step(names, lcs, specs, AlMap{}, nullptr);
    if (!al_truthy(al_tail(r))) {
      return xa_air_m4b_rmv_drop_pending(al_map_keys(al_head(r)), al_head(r), AlMap{});
    } else {
      return xa_air_m4b_rmv_resolve_loop(names, lcs, al_head(r), al_fx_sub(fuel, int64_t{1}));
    }
  }
}

/// Repeatedly demote any candidate in `specs` incident to an inconsistent tailcall edge until fixpoint.
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_demote_loop(auto tkeys, auto tedges, auto specs, auto fuel) {
  if (fuel <= int64_t{0}) {
    return specs;
  } else {
    const auto r = xa_air_m4b_rmv_demote_tedges(tkeys, tedges, specs, nullptr);
    if (!al_truthy(al_tail(r))) {
      return al_head(r);
    } else {
      return xa_air_m4b_rmv_demote_loop(tkeys, tedges, al_head(r), al_fx_sub(fuel, int64_t{1}));
    }
  }
}

/// Iterate `_rmv` spec resolution first, then symmetric tailcall demotion to fixpoint.
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_fix(auto names, auto tkeys, auto lcs, auto tedges, auto specs, auto fuel) {
  const auto sp1 = xa_air_m4b_rmv_resolve_loop(names, lcs, specs, fuel);
  return xa_air_m4b_rmv_demote_loop(tkeys, tedges, sp1, fuel);
}

/// Identity map `nm -> nm` for in-place `_rmv` rewrites.
// local
[[nodiscard]] AlVal xa_air_m4b_id_map(auto names, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xa_air_m4b_id_map(al_tail(names), al_put(acc, al_head(names), al_head(names)));
  }
}

/// Rewrite one surviving `_rmv` worker in place to return raw `f64` lanes for its unboxed slots.
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_rewrite_callee(auto fn, auto sp, auto lc, auto names, auto dk) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto sm = xa_air_ipa_by_blk(al_nth(int64_t{0}, lc), AlMap{});
  const auto fwm = xa_air_ipa_by_blk(al_nth(int64_t{1}, lc), AlMap{});
  const auto tys = xa_air_ipa_spec_rets(sp);
  const auto nblks = xa_air_ipa_clone_blks(
    blks,
    int64_t{0},
    al_len(blks),
    fn,
    sp,
    lc,
    sm,
    fwm,
    names,
    tys,
    AlMap{},
    nullptr
  );
  const auto eff = ([&]() -> AlVal {
    const auto e = xa_air_fn_effects(fn);
    if (al_is_int(e)) {
      return e;
    } else {
      return int64_t{0};
    }
  }() | xa_air_eff_bit("trap"));
  const auto nf0 = xa_air_mk_fn(
    xa_air_fn_name(fn),
    xa_air_fn_params(fn),
    tys,
    eff,
    xa_air_fn_caps(fn),
    nblks,
    nullptr,
    nullptr,
    nullptr,
    xa_air_fn_attrs(fn)
  );
  return xa_air_m4b_f64_clean(xa_air_opt_rebuild_fn(nf0, nblks), dk);
}

/// Rewrite direct `call` sites targeting in-place unboxed `_rmv` workers in one block's instructions.
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_rw_insts(auto insts, auto i, auto n, auto specs, auto used, auto cnt, auto chg, auto acc) {
  if (i >= n) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), used, cnt, chg);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto args = xa_air_inst_args(ins);
    const auto cname = [&]() -> AlVal {
      if (al_equal(al_str(xa_air_inst_op(ins)), "call") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
        return al_str(xa_air_v_op_arg1(al_head(args)));
      } else {
        return nullptr;
      }
    }();
    const auto sp = al_if(al_is_null(cname), [&]() { return nullptr; }, [&]() { return al_get(specs, cname); });
    if (al_is_null(sp)) {
      return xa_air_m4b_rmv_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        specs,
        used,
        cnt,
        chg,
        al_cons(ins, acc)
      );
    } else {
      const auto src = xa_air_inst_src(ins);
      const auto mr = xa_air_ipa_mv_dsts(
        al_nth(int64_t{1}, sp),
        xa_air_inst_dsts(ins),
        src,
        used,
        cnt,
        nullptr,
        nullptr
      );
      const auto attrs0 = xa_air_inst_attrs(ins);
      const auto attrs = al_if(al_truthy(xa_air_v_has_attr_p(attrs0, "mv-exact")), [&]() { return attrs0; }, [&]() { return al_cons(al_list("mv-exact", true), attrs0); });
      const auto ncall = xa_air_mk_inst(al_nth(int64_t{0}, mr), "call", args, nullptr, src, attrs);
      return xa_air_m4b_rmv_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        specs,
        al_nth(int64_t{2}, mr),
        al_nth(int64_t{3}, mr),
        true,
        xa_append_fast(al_nth(int64_t{1}, mr), al_cons(ncall, acc))
      );
    }
  }
}

/// Rewrite all blocks of one caller for in-place unboxed `_rmv` callees in `specs`.
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_rw_blks(auto blocks, auto b, auto nb, auto specs, auto used, auto cnt, auto chg, auto acc) {
  if (b >= nb) {
    return al_cons(xa_air_list_to_vec(al_reverse(acc)), chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto r = xa_air_m4b_rmv_rw_insts(iv, int64_t{0}, al_len(iv), specs, used, cnt, chg, nullptr);
    return xa_air_m4b_rmv_rw_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      specs,
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r),
      al_cons(xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        al_nth(int64_t{0}, r),
        xa_air_blk_term(blk),
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Rewrite one function in place: first its own return sites if in `specs`, then every direct call to `specs`.
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_rw_fn(auto fn, auto specs, auto lcs, auto names, auto dk) {
  const auto nm = xa_air_fn_name(fn);
  const auto sp = al_get(specs, nm);
  const auto f1 = al_if(al_is_null(sp), [&]() { return fn; }, [&]() { return xa_air_m4b_rmv_rewrite_callee(fn, sp, al_get(lcs, nm), names, dk); });
  const auto blks = xa_air_fn_blocks(f1);
  const auto nb = al_len(blks);
  const auto r = xa_air_m4b_rmv_rw_blks(
    blks,
    int64_t{0},
    nb,
    specs,
    xa_air_fn_valtbl(f1),
    int64_t{0},
    nullptr,
    nullptr
  );
  if (!al_truthy(al_tail(r))) {
    return f1;
  } else {
    return xa_air_m4b_f64_clean(xa_air_opt_rebuild_fn(f1, al_head(r)), dk);
  }
}

/// Apply in-place `_rmv` rewrites to all functions of `fns`.
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_rw_fns(auto fns, auto specs, auto lcs, auto names, auto dk, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_m4b_rmv_rw_fns(
      al_tail(fns),
      specs,
      lcs,
      names,
      dk,
      al_cons(xa_air_m4b_rmv_rw_fn(al_head(fns), specs, lcs, names, dk), acc)
    );
  }
}

/// Strip `"closed-world"` from `attrs` so an excluded `_rmv` worker stays on legacy multi-return.
// local
[[nodiscard]] AlVal xa_air_m4b_drop_cw_attr(auto attrs, auto acc) {
  if (al_is_null(attrs)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(attrs), "closed-world") ||
    (al_is_sym(al_head(attrs)) && al_equal(al_str(al_head(attrs)), "closed-world"))) {
    return xa_air_m4b_drop_cw_attr(al_tail(attrs), acc);
  } else {
    return xa_air_m4b_drop_cw_attr(al_tail(attrs), al_cons(al_head(attrs), acc));
  }
}

/// Strip `"closed-world"` from any function in `fns` not in `allow` so cross-chunk callers keep their legacy ABI.
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_keep_cw(auto fns, auto allow, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    return xa_air_m4b_rmv_keep_cw(
      al_tail(fns),
      allow,
      al_cons([&]() -> AlVal {
        if (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "closed-world")) &&
          (!(al_has(allow, xa_air_fn_name(fn))))) {
          return xa_air_mk_fn(
            xa_air_fn_name(fn),
            xa_air_fn_params(fn),
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            xa_air_fn_blocks(fn),
            xa_air_fn_valtbl(fn),
            xa_air_fn_valord(fn),
            xa_air_fn_blkidx(fn),
            xa_air_m4b_drop_cw_attr(xa_air_fn_attrs(fn), nullptr)
          );
        } else {
          return fn;
        }
      }(), acc)
    );
  }
}

/// Run closed-world in-place `_rmv` `f64` slot unboxing followed by `xa-air-w13b-promote-mod`.
/// When `allow` is non-nil (chunk-0 parallel `-O1`), only workers in `allow` keep `"closed-world"` so non-co-located
/// workers (such as `raw-f64-v2` helpers called from other chunks) keep their legacy ABI.
[[nodiscard]] AlVal xa_air_m4b_o1_unbox_rmv_fns_allow(auto fns, auto data_kinds, auto allow) {
  const auto fns0 = al_if(al_is_null(allow), [&]() { return fns; }, [&]() { return xa_air_m4b_rmv_keep_cw(fns, allow, nullptr); });
  if (!al_truthy(xa_air_m4b_rmv_any_p(fns0))) {
    if (al_is_null(allow)) {
      return xa_air_w13b_promote_mod(fns0, data_kinds);
    } else {
      return fns0;
    }
  } else {
    const auto cands = xa_air_m4b_rmv_collect_cands(fns0, AlMap{});
    const auto fns1 = [&]() -> AlVal {
      if (al_len(cands) == int64_t{0}) {
        return fns0;
      } else {
        const auto fm = xa_air_l_build_fn_map(fns0, AlMap{});
        const auto sc = xa_air_w13b_scan_mod(fns0, fm, al_list(AlMap{}, AlMap{}, AlMap{}, AlMap{}));
        const auto cr = xa_air_m4b_rmv_scan_callers(fns0, cands, AlMap{}, AlMap{});
        const auto an = xa_air_m4b_rmv_analyze(
          al_map_keys(cands),
          cands,
          al_nth(int64_t{0}, sc),
          al_nth(int64_t{3}, sc),
          al_head(cr),
          al_nth(int64_t{1}, sc),
          al_tail(cr),
          data_kinds,
          AlMap{},
          AlMap{}
        );
        const auto lcs = al_head(an);
        const auto specs = xa_air_m4b_rmv_fix(
          al_map_keys(lcs),
          al_map_keys(al_nth(int64_t{2}, sc)),
          lcs,
          al_nth(int64_t{2}, sc),
          al_tail(an),
          al_fx_add(al_len(lcs), int64_t{4})
        );
        if (al_len(specs) == int64_t{0}) {
          return fns0;
        } else {
          return xa_air_m4b_rmv_rw_fns(
            fns0,
            specs,
            lcs,
            xa_air_m4b_id_map(al_map_keys(specs), AlMap{}),
            data_kinds,
            nullptr
          );
        }
      }
    }();
    return xa_air_w13b_promote_mod(fns1, data_kinds);
  }
}

/// Run closed-world in-place `_rmv` `f64` slot unboxing followed by `xa-air-w13b-promote-mod` (`raw-mv` + `(attr abi ...)`).
[[nodiscard]] AlVal xa_air_m4b_o1_unbox_rmv_fns(auto fns, auto data_kinds) {
  return xa_air_m4b_o1_unbox_rmv_fns_allow(fns, data_kinds, nullptr);
}

/// Fast AST screen for `-O1` tiny trap-free leaf helpers (pre-gated by `xa-air-expr-weight-loop` so large functions exit
/// in <= 20 steps with zero full-AST walks): private `def-` (<= 6 args, <= 20 AST nodes) -> 0, exported (<= 4 args,
/// <= 12 AST nodes) -> -1.
// local
[[nodiscard]] AlVal xa_air_m4b_o1_leaf_ast_loop(auto names, auto funs, auto utbl, auto privs, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto name = al_head(names);
    const auto priv_p = xa_sb_has_p(name, privs);
    const auto rec = xa_sb_get_val(name, funs);
    const auto body = al_nth(int64_t{3}, rec);
    const auto max_ar = (al_truthy(priv_p) ? int64_t{6} : int64_t{4});
    const auto max_nd = (al_truthy(priv_p) ? int64_t{20} : int64_t{12});
    const auto cost = [&]() -> AlVal {
      if (al_is_int(al_nth(int64_t{1}, rec)) &&
        (al_nth(int64_t{1}, rec) <= max_ar) &&
        al_is_pair(body) &&
        al_is_null(al_tail(body)) &&
        (xa_air_expr_weight_loop(body, int64_t{0}, al_fx_add(max_nd, int64_t{1})) <= max_nd) &&
        (!(al_truthy(xa_uq_fn_has_uparam_p(name, utbl))))) {
        return xa_o2_inline_ast_loop(body, name, funs, int64_t{0}, int64_t{0}, int64_t{0});
      } else {
        return nullptr;
      }
    }();
    return xa_air_m4b_o1_leaf_ast_loop(
      al_tail(names),
      funs,
      utbl,
      privs,
      [&]() -> AlVal {
        if (al_truthy(cost) &&
          (al_nth(int64_t{1}, cost) == int64_t{0}) &&
          (al_nth(int64_t{2}, cost) == int64_t{0}) &&
          (al_head(cost) <= max_nd)) {
          return al_put(acc, name, (al_truthy(priv_p) ? int64_t{0} : int64_t{-1}));
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Build the `-O1` tiny leaf inline plan without any whole-module call-count scan.
[[nodiscard]] AlVal xa_air_m4b_o1_inline_plan(auto cmod) {
  const auto names = xa_cmod_xcmfunord(cmod);
  const auto exports = xa_build_name_set(xa_cmod_xcmexports(cmod), nullptr);
  const auto privs = xa_build_name_set(
    xa_air_m4b_inline_private(names, xa_cmod_xcmlocals(cmod), exports, nullptr),
    nullptr
  );
  if (al_is_null(names)) {
    return AlMap{};
  } else {
    return xa_air_m4b_o1_leaf_ast_loop(
      names,
      xa_cmod_xcmfuns(cmod),
      xa_cmod_utbl(cmod),
      privs,
      AlMap{}
    );
  }
}

/// True when every instruction in `insts` is strictly trap-free (never traps at runtime, so `-O1` backtraces never drop
/// a frame): pure arithmetic/compare on proven params, `h.const`, `h.f64.box`/`unbox`, and compiler struct `l.load`.
// local
[[nodiscard]] AlVal xa_air_m4b_o1_trapfree_insts_p(auto insts, auto i, auto n, auto vt) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto ok = [&]() -> AlVal {
      if (al_equal(op, "h.const") ||
        al_equal(op, "h.f64.box") ||
        al_equal(op, "h.null?") ||
        al_equal(op, "h.truthy?") ||
        al_equal(op, "h.eq") ||
        al_equal(op, "h.fx.add") ||
        al_equal(op, "h.fx.sub") ||
        al_equal(op, "h.fx.mul") ||
        al_equal(op, "h.fx.and") ||
        al_equal(op, "h.fx.or") ||
        al_equal(op, "h.fx.xor") ||
        al_equal(op, "h.fx.shl") ||
        al_equal(op, "h.fx.shr") ||
        al_equal(op, "h.fx.lt") ||
        al_equal(op, "h.fx.le") ||
        al_equal(op, "h.fx.gt") ||
        al_equal(op, "h.fx.ge") ||
        al_equal(op, "h.fx.eq")) {
        return true;
      } else if (al_equal(op, "h.f64.unbox") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
        const auto v = xa_air_v_op_arg1(al_head(args));
        const auto ve = al_get(vt, v);
        const auto dop = al_if(al_is_null(ve), [&]() { return ""; }, [&]() { return al_nth(int64_t{5}, ve); });
        return al_or(
          al_equal(dop, "h.f64.box"),
          [&]() -> AlVal {
            return al_or(
              al_equal(dop, "call.rt"),
              [&]() -> AlVal {
                return xa_air_opt_h_facts_satisfy_p(
                  al_if(al_is_null(ve), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, ve); }),
                  "f64"
                );
              }
            );
          }
        );
      } else if (al_equal(op, "l.load") &&
        (xa_list_len(args) == int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), "__xa_sv")) {
        return true;
      } else if (al_equal(op, "call.rt") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
        const auto rtn = al_str(xa_air_v_op_arg1(al_head(args)));
        return (al_equal(rtn, "rt_b_f64_add") ||
          al_equal(rtn, "rt_b_f64_sub") ||
          al_equal(rtn, "rt_b_f64_mul") ||
          al_equal(rtn, "rt_b_f64_div") ||
          al_equal(rtn, "rt_b_f64_sqrt") ||
          al_equal(rtn, "rt_b_f64_floor") ||
          al_equal(rtn, "rt_b_f64_ceil") ||
          al_equal(rtn, "rt_b_f64_trunc") ||
          al_equal(rtn, "rt_b_f64_lt") ||
          al_equal(rtn, "rt_b_f64_gt") ||
          al_equal(rtn, "rt_b_f64_eq") ||
          al_equal(rtn, "rt_b_null") ||
          al_equal(rtn, "rt_b_eq"));
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(ok)) {
      return xa_air_m4b_o1_trapfree_insts_p(insts, al_fx_add(i, int64_t{1}), n, vt);
    } else {
      return nullptr;
    }
  }
}

/// True when all blocks of `fn` use only strictly trap-free ops and non-trapping terminators.
// local
[[nodiscard]] AlVal xa_air_m4b_o1_leaf_blks_p(auto blocks, auto b, auto nb, auto vt) {
  if (b >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
    if ((al_equal(top, "ret") ||
        al_equal(top, "jump") ||
        al_equal(top, "br") ||
        al_equal(top, "switch")) &&
      al_truthy(xa_air_m4b_o1_trapfree_insts_p(iv, int64_t{0}, al_len(iv), vt))) {
      return xa_air_m4b_o1_leaf_blks_p(blocks, al_fx_add(b, int64_t{1}), nb, vt);
    } else {
      return nullptr;
    }
  }
}

/// True when every parameter of a trap-free `-O1` leaf has a statically proven scalar/struct type (never trapping on entry).
// local
[[nodiscard]] AlVal xa_air_m4b_o1_trapfree_params_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (!al_is_pair(al_head(ps))) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto nm = xa_air_v_param_name(al_head(ps));
    const auto ty = al_str(xa_air_v_param_type(al_head(ps)));
    const auto fs = xa_air_v_param_facts(al_head(ps));
    return al_or(
      al_equal(ty, "f64"),
      [&]() -> AlVal {
        return al_or(
          al_equal(ty, "i64"),
          [&]() -> AlVal {
            return al_or(
              al_equal(ty, "b1"),
              [&]() -> AlVal {
                return al_or(
                  xa_air_v_has_fact_p(fs, "fix"),
                  [&]() -> AlVal {
                    return al_or(
                      xa_air_opt_h_facts_satisfy_p(fs, "f64"),
                      [&]() -> AlVal {
                        return al_and(
                          al_equal(nm, "__xa_sv"),
                          [&]() -> AlVal {
                            return al_or(
                              xa_air_opt_h_facts_satisfy_p(fs, "vec"),
                              [&]() -> AlVal {
                                return al_or(
                                  xa_air_opt_h_facts_satisfy_p(fs, "raw-f64-struct"),
                                  [&]() -> AlVal {
                                    return xa_air_opt_h_facts_satisfy_p(fs, "raw-i64-struct");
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
  }())) {
    return xa_air_m4b_o1_trapfree_params_p(al_tail(ps));
  } else {
    return nullptr;
  }
}

/// Filter normalized AIR-H inline candidates `cands` into `(all . micro)` for `-O1`: strictly trap-free single-return
/// leaves (`nb <= 2`, private `ni <= 10`, exported `ni <= 6`; `micro` holds size-neutral `ni <= 6` leaves).
[[nodiscard]] AlVal xa_air_m4b_o1_leaf_cands(auto names, auto cands, auto plan, auto all, auto micro) {
  if (al_is_null(names)) {
    return al_cons(all, micro);
  } else {
    const auto nm = al_head(names);
    const auto fn = al_get(cands, nm);
    const auto pv = al_get(plan, nm);
    const auto priv_p = (al_is_int(pv) && (pv >= int64_t{0}));
    const auto bs = xa_air_fn_blocks(fn);
    const auto nb = al_len(bs);
    const auto ni = xa_air_opt_h_inline_count_insts_blks(bs, int64_t{0}, nb, int64_t{0});
    const auto nrets = xa_list_len(xa_air_fn_rets(fn));
    const auto ok = al_and(
      (nrets == int64_t{1}),
      [&]() -> AlVal {
        return al_and(
          (nb <= int64_t{2}),
          [&]() -> AlVal {
            return al_and(
              (ni <= (al_truthy(priv_p) ? int64_t{10} : int64_t{6})),
              [&]() -> AlVal {
                return al_and(
                  xa_air_m4b_o1_trapfree_params_p(xa_air_fn_params(fn)),
                  [&]() -> AlVal {
                    return xa_air_m4b_o1_leaf_blks_p(bs, int64_t{0}, nb, xa_air_fn_valtbl(fn));
                  }
                );
              }
            );
          }
        );
      }
    );
    const auto mic_p = al_and(ok, [&]() -> AlVal { return (ni <= int64_t{6}); });
    return xa_air_m4b_o1_leaf_cands(
      al_tail(names),
      cands,
      plan,
      al_if(al_truthy(ok), [&]() { return al_put(all, nm, fn); }, [&]() { return all; }),
      al_if(al_truthy(mic_p), [&]() { return al_put(micro, nm, fn); }, [&]() { return micro; })
    );
  }
}

/// Build a name -> t set from list `names`.
[[nodiscard]] AlVal xa_air_m4b_name_set(auto names, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xa_air_m4b_name_set(al_tail(names), al_put(acc, al_head(names), true));
  }
}

/// Run `xa-air-m4b-f64-clean` with `kinds` on every function in `fns` whose identity changed during inlining.
[[nodiscard]] AlVal xa_air_m4b_f64_clean_changed(auto orig, auto cur, auto kinds, auto acc) {
  if (al_is_null(cur)) {
    return al_reverse(acc);
  } else {
    const auto o = al_head(orig);
    const auto c = al_head(cur);
    return xa_air_m4b_f64_clean_changed(
      al_tail(orig),
      al_tail(cur),
      kinds,
      al_cons(al_if(al_eq(o, c), [&]() { return c; }, [&]() { return xa_air_m4b_f64_clean(c, kinds); }), acc)
    );
  }
}

/// Keep only scanned `defs` in `plan` that are single-return, cap-free, and already pass `xa-air-m4b-o1-trapfree-params-p`
/// so untyped defs are never lowered unnecessarily on the parent thread.
[[nodiscard]] AlVal xa_air_m4b_filter_defs(auto defs, auto plan, auto acc) {
  if (al_is_null(defs)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(defs);
    return xa_air_m4b_filter_defs(
      al_tail(defs),
      plan,
      [&]() -> AlVal {
        if (al_has(plan, al_nth(int64_t{0}, d)) &&
          al_equal(al_nth(int64_t{2}, d), int64_t{1}) &&
          al_truthy([&]() -> AlVal {
            const auto c = al_nth(int64_t{3}, d);
            return (al_is_null(c) || al_equal(c, int64_t{0}));
          }()) &&
          al_truthy(xa_air_m4b_o1_trapfree_params_p(al_nth(int64_t{1}, d)))) {
          return al_cons(d, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Collect `_rmv` / `_rmv6` worker names present in `defs` into map `acc`.
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_def_workers(auto defs, auto acc) {
  if (al_is_null(defs)) {
    return acc;
  } else {
    const auto nm = al_nth(int64_t{0}, al_head(defs));
    return xa_air_m4b_rmv_def_workers(
      al_tail(defs),
      [&]() -> AlVal {
        if (al_truthy(xa_air_w13b_ends_with_p(nm, "_rmv")) ||
          al_truthy(xa_air_w13b_ends_with_p(nm, "_rmv6"))) {
          return al_put(acc, nm, true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Map every `_rmv` worker and its dual-entry owner name (and lowercased spelling) to its worker name in `acc`.
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_owner_map(auto keys, auto sigs, auto rmv_w, auto acc) {
  if (al_is_null(keys)) {
    return acc;
  } else {
    const auto k = al_head(keys);
    const auto w = xa_air_l_dual_target(xa_sb_get_val(k, sigs));
    if (al_is_str(w) && al_has(rmv_w, w)) {
      return xa_air_m4b_rmv_owner_map(
        al_tail(keys),
        sigs,
        rmv_w,
        al_put(al_put(al_put(al_put(acc, k, w), al_string_downcase(k), w), w, w), al_string_downcase(w), w)
      );
    } else {
      return xa_air_m4b_rmv_owner_map(al_tail(keys), sigs, rmv_w, acc);
    }
  }
}

/// Collect every worker name in `omap` referenced by any symbol in S-expression worklist `stk`.
// local
[[nodiscard]] AlVal xa_air_m4b_sexp_hit_omap(auto stk, auto omap, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      const auto s = al_str(x);
      const auto w0 = al_get(omap, s);
      const auto w = al_if(al_is_null(w0), [&]() { return al_get(omap, al_string_downcase(s)); }, [&]() { return w0; });
      return xa_air_m4b_sexp_hit_omap(
        rem,
        omap,
        al_if(al_is_null(w), [&]() { return acc; }, [&]() { return al_put(acc, w, true); })
      );
    } else if (al_is_pair(x)) {
      return xa_air_m4b_sexp_hit_omap(al_cons(al_head(x), al_cons(al_tail(x), rem)), omap, acc);
    } else {
      return xa_air_m4b_sexp_hit_omap(rem, omap, acc);
    }
  }
}

/// True when S-expression worklist `stk` contains any symbol present in `omap`.
// local
[[nodiscard]] AlVal xa_air_m4b_sexp_any_omap_p(auto stk, auto omap) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      const auto s = al_str(x);
      if (al_has(omap, s) || al_has(omap, al_string_downcase(s))) {
        return true;
      } else {
        return xa_air_m4b_sexp_any_omap_p(rem, omap);
      }
    } else if (al_is_pair(x)) {
      return xa_air_m4b_sexp_any_omap_p(al_cons(al_head(x), al_cons(al_tail(x), rem)), omap);
    } else {
      return xa_air_m4b_sexp_any_omap_p(rem, omap);
    }
  }
}

/// Partition `defs` into `(rmv-defs . rest-defs)`: any def naming or mentioning an `_rmv` worker/owner joins `rmv-defs`.
// local
[[nodiscard]] AlVal xa_air_m4b_split_rmv_defs(auto defs, auto omap, auto r_acc, auto o_acc) {
  if (al_is_null(defs)) {
    return al_cons(al_reverse(r_acc), al_reverse(o_acc));
  } else {
    const auto d = al_head(defs);
    const auto nm = al_nth(int64_t{0}, d);
    const auto hit = al_or(
      al_has(omap, nm),
      [&]() -> AlVal {
        return al_or(
          al_has(omap, al_string_downcase(nm)),
          [&]() -> AlVal {
            return xa_air_m4b_sexp_any_omap_p(al_list(al_nth(int64_t{4}, d)), omap);
          }
        );
      }
    );
    return xa_air_m4b_split_rmv_defs(
      al_tail(defs),
      omap,
      al_if(al_truthy(hit), [&]() { return al_cons(d, r_acc); }, [&]() { return r_acc; }),
      al_if(al_truthy(hit), [&]() { return o_acc; }, [&]() { return al_cons(d, o_acc); })
    );
  }
}

/// Collect any `_rmv` worker names mentioned by `top-defs` into `acc` (excluded from chunk-0 `_rmv` promotion).
// local
[[nodiscard]] AlVal xa_air_m4b_top_rmv_excl(auto top_defs, auto omap, auto acc) {
  if (al_is_null(top_defs)) {
    return acc;
  } else {
    return xa_air_m4b_top_rmv_excl(
      al_tail(top_defs),
      omap,
      xa_air_m4b_sexp_hit_omap(al_list(al_nth(int64_t{4}, al_head(top_defs))), omap, acc)
    );
  }
}

/// Collect `_rmv` / `_rmv6` worker names present in `omap` and not excluded by `rmv-excl` (safe to promote in chunk 0).
// local
[[nodiscard]] AlVal xa_air_m4b_rmv_allow_set(auto keys, auto omap, auto rmv_excl, auto acc) {
  if (al_is_null(keys)) {
    return acc;
  } else {
    const auto w = al_get(omap, al_head(keys));
    return xa_air_m4b_rmv_allow_set(
      al_tail(keys),
      omap,
      rmv_excl,
      al_if((al_is_str(w) && (!(al_has(rmv_excl, w)))), [&]() { return al_put(acc, w, true); }, [&]() { return acc; })
    );
  }
}

/// Prepare `-O1` parallel fused-chunk metadata on the parent: lower only tiny trap-free leaf defs (with `base-did = 0`)
/// and co-locate any `_rmv` workers with all of their referencing defs in chunk 0.
/// Returns `(list u-chunks has-rmv-chunk o1-leaves o1-micro leaf-data rmv-allow)`.
[[nodiscard]] AlVal xa_air_m4b_o1_par_prep(auto cmod0, auto fn_sigs, auto defs, auto top_defs, auto top_fn, auto pure_clo, auto nchunks) {
  const auto plan0 = xa_air_m4b_o1_inline_plan(cmod0);
  const auto plan = al_if((al_len(plan0) == int64_t{0}), [&]() { return plan0; }, [&]() { return xa_air_m4b_inline_plan_duals(al_map_keys(plan0), fn_sigs, plan0); });
  const auto ldefs = al_if((al_len(plan) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_m4b_filter_defs(defs, plan, nullptr); });
  const auto lres = [&]() -> AlVal {
    if (al_is_null(ldefs)) {
      return al_list(AlMap{}, AlMap{}, nullptr);
    } else {
      const auto lr = xa_air_l_lower_defs_loop(
        ldefs,
        xa_air_l_st_set_opts(
          xa_air_l_mk_st(fn_sigs, AlMap{}, nullptr, int64_t{0}),
          pure_clo,
          nullptr,
          nullptr,
          top_fn
        ),
        nullptr
      );
      if (al_truthy(xa_air_err_p(lr))) {
        return al_list(AlMap{}, AlMap{}, nullptr);
      } else {
        const auto lfns = al_head(al_tail(lr));
        const auto ldata = al_tail(al_tail(lr));
        const auto ldk = xa_air_opt_h_inline_build_data_kinds(ldata, AlMap{});
        const auto c0 = xa_air_m4b_inline_air_candidates(
          lfns,
          plan,
          fn_sigs,
          ldk,
          xa_air_l_build_fn_map(lfns, AlMap{}),
          AlMap{}
        );
        const auto cp = al_if((al_len(c0) == int64_t{0}), [&]() { return al_cons(AlMap{}, AlMap{}); }, [&]() { return xa_air_m4b_o1_leaf_cands(al_map_keys(c0), c0, plan, AlMap{}, AlMap{}); });
        return al_list(
          al_head(cp),
          al_tail(cp),
          al_if((al_len(al_head(cp)) == int64_t{0}), [&]() { return nullptr; }, [&]() { return ldata; })
        );
      }
    }
  }();
  const auto rmv_w = xa_air_m4b_rmv_def_workers(defs, AlMap{});
  const auto omap = al_if((al_len(rmv_w) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_m4b_rmv_owner_map(al_map_keys(fn_sigs), fn_sigs, rmv_w, AlMap{}); });
  const auto rmv_excl = al_if((al_len(omap) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_m4b_top_rmv_excl(top_defs, omap, AlMap{}); });
  const auto rmv_allow = al_if((al_len(omap) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_m4b_rmv_allow_set(al_map_keys(omap), omap, rmv_excl, AlMap{}); });
  const auto sp = al_if((al_len(rmv_allow) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_m4b_split_rmv_defs(defs, omap, nullptr, nullptr); });
  const auto use_rc = ((!al_is_null(sp)) &&
    (!al_is_null(al_head(sp))) &&
    (xa_list_len(al_head(sp)) <= int64_t{128}));
  const auto chunks = [&]() -> AlVal {
    if (al_truthy(use_rc)) {
      const auto rc = [&]() -> AlVal {
        if (al_is_null(al_tail(sp))) {
          return nullptr;
        } else {
          return xa_air_lpt_partition(
            xa_air_weight_defs_loop(al_tail(sp), nullptr),
            al_if((nchunks > int64_t{1}), [&]() { return al_fx_sub(nchunks, int64_t{1}); }, [&]() { return int64_t{1}; })
          );
        }
      }();
      return al_cons(al_head(sp), rc);
    } else {
      return xa_air_lpt_partition(xa_air_weight_defs_loop(defs, nullptr), nchunks);
    }
  }();
  return al_list(
    chunks,
    use_rc,
    al_nth(int64_t{0}, lres),
    al_nth(int64_t{1}, lres),
    al_nth(int64_t{2}, lres),
    rmv_allow
  );
}

/// Run per-chunk `-O1` bounded trap-free tiny leaf inlining and (on chunk 0) closed-world `_rmv` unboxing in parallel.
[[nodiscard]] AlVal xa_air_m4b_o1_chunk_opt(auto hfuncs, auto o1_ctx, auto data_kinds) {
  const auto leaves = al_nth(int64_t{0}, o1_ctx);
  const auto micro = al_nth(int64_t{1}, o1_ctx);
  const auto rmv_p = al_nth(int64_t{3}, o1_ctx);
  const auto rmv_allow = al_nth(int64_t{4}, o1_ctx);
  const auto h1 = [&]() -> AlVal {
    if (al_len(leaves) == int64_t{0}) {
      return hfuncs;
    } else {
      const auto room = al_fx_div(al_fx_mul(int64_t{15}, al_fx_add(xa_air_m4b_fns_insts(hfuncs, int64_t{0}), int64_t{200})), int64_t{1000});
      const auto p1 = xa_air_m4b_thin_pass(
        hfuncs,
        leaves,
        xa_air_m4b_name_set(al_map_keys(leaves), AlMap{}),
        true,
        room,
        nullptr,
        nullptr
      );
      const auto p2 = [&]() -> AlVal {
        if (al_len(micro) == int64_t{0}) {
          return p1;
        } else {
          return xa_air_m4b_thin_pass(
            al_nth(int64_t{0}, p1),
            micro,
            xa_air_m4b_name_set(al_map_keys(micro), AlMap{}),
            nullptr,
            al_nth(int64_t{1}, p1),
            al_nth(int64_t{2}, p1),
            nullptr
          );
        }
      }();
      if (al_truthy(al_nth(int64_t{2}, p2))) {
        return xa_air_m4b_f64_clean_changed(hfuncs, al_nth(int64_t{0}, p2), data_kinds, nullptr);
      } else {
        return hfuncs;
      }
    }
  }();
  if (al_truthy(rmv_p)) {
    return xa_air_m4b_o1_unbox_rmv_fns_allow(h1, data_kinds, rmv_allow);
  } else {
    return h1;
  }
}

/// True when `lbl` is an unseen `"rt_clo_*"` candidate string (zero `bclo-tbl` lookup inside parallel workers).
// local
[[nodiscard]] AlVal xa_air_m4b_raw_bclo_p(auto lbl, auto seen) {
  return ((al_len(lbl) >= int64_t{7}) &&
    (al_at_c<0>(lbl) == int64_t{114}) &&
    al_string_eq_at(lbl, int64_t{0}, "rt_clo_") &&
    (!(al_truthy(xa_sb_has_p(lbl, seen)))));
}

/// Iteratively collect unseen `"rt_clo_*"` candidate strings from S-expression worklist `xs`/`stk` without `bclo-tbl`.
// local
[[nodiscard]] AlVal xa_air_m4b_scan_list_raw_bclos(auto xs, auto stk, auto seen, auto acc) {
  if (al_is_null(xs)) {
    if (al_is_null(stk)) {
      return al_cons(seen, acc);
    } else {
      return xa_air_m4b_scan_list_raw_bclos(al_head(stk), al_tail(stk), seen, acc);
    }
  } else if (al_is_pair(xs)) {
    const auto hd = al_head(xs);
    const auto tl = al_tail(xs);
    if (al_is_pair(hd)) {
      const auto h1 = al_head(hd);
      const auto h2 = al_tail(hd);
      if (al_is_pair(h2) &&
        al_is_null(al_tail(h2)) &&
        al_is_sym(h1) &&
        al_truthy(xa_air_rt_air_tag_sym_p(h1))) {
        const auto v = al_head(h2);
        if (al_is_str(v)) {
          if (al_truthy(xa_air_m4b_raw_bclo_p(v, seen))) {
            return xa_air_m4b_scan_list_raw_bclos(tl, stk, xa_sb_put(v, true, seen), al_cons(v, acc));
          } else {
            return xa_air_m4b_scan_list_raw_bclos(tl, stk, seen, acc);
          }
        } else if (al_is_int(v) || al_is_null(v) || al_is_f64(v)) {
          return xa_air_m4b_scan_list_raw_bclos(tl, stk, seen, acc);
        } else {
          return xa_air_m4b_scan_list_raw_bclos(
            h2,
            al_if(al_is_null(tl), [&]() { return stk; }, [&]() { return al_cons(tl, stk); }),
            seen,
            acc
          );
        }
      } else {
        return xa_air_m4b_scan_list_raw_bclos(
          hd,
          al_if(al_is_null(tl), [&]() { return stk; }, [&]() { return al_cons(tl, stk); }),
          seen,
          acc
        );
      }
    } else if (al_is_str(hd)) {
      if (al_truthy(xa_air_m4b_raw_bclo_p(hd, seen))) {
        return xa_air_m4b_scan_list_raw_bclos(tl, stk, xa_sb_put(hd, true, seen), al_cons(hd, acc));
      } else {
        return xa_air_m4b_scan_list_raw_bclos(tl, stk, seen, acc);
      }
    } else if (al_is_sym(hd)) {
      if (al_truthy(xa_air_rt_air_tag_sym_p(hd))) {
        return xa_air_m4b_scan_list_raw_bclos(tl, stk, seen, acc);
      } else {
        const auto s = al_str(hd);
        if (al_truthy(xa_air_m4b_raw_bclo_p(s, seen))) {
          return xa_air_m4b_scan_list_raw_bclos(tl, stk, xa_sb_put(s, true, seen), al_cons(s, acc));
        } else {
          return xa_air_m4b_scan_list_raw_bclos(tl, stk, seen, acc);
        }
      }
    } else if (al_is_vec(hd)) {
      return xa_air_m4b_scan_list_raw_bclos(
        xa_air_rt_push_vec_elems(hd, int64_t{0}, al_len(hd), nullptr),
        al_if(al_is_null(tl), [&]() { return stk; }, [&]() { return al_cons(tl, stk); }),
        seen,
        acc
      );
    } else {
      return xa_air_m4b_scan_list_raw_bclos(tl, stk, seen, acc);
    }
  } else if (al_is_str(xs) || al_is_sym(xs) || al_is_vec(xs)) {
    return xa_air_m4b_scan_list_raw_bclos(al_list(xs), stk, seen, acc);
  } else {
    return xa_air_m4b_scan_list_raw_bclos(nullptr, stk, seen, acc);
  }
}

/// Collect unseen `"rt_clo_*"` candidates from block instructions `insts[i..n)` (including `h.clo.new` callees).
// local
[[nodiscard]] AlVal xa_air_m4b_collect_insts_raw_bclos(auto insts, auto i, auto n, auto seen, auto acc) {
  if (i >= n) {
    return al_cons(seen, acc);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    const auto args = xa_air_inst_args(ins);
    const auto res1 = [&]() -> AlVal {
      if ((al_len(op) == int64_t{9}) && al_equal(op, "h.clo.new")) {
        const auto lbl = xa_air_rt_resolve_clo_lbl(xa_air_v_callee_name(args));
        if (al_is_str(lbl) && al_truthy(xa_air_m4b_raw_bclo_p(lbl, seen))) {
          return xa_air_m4b_scan_list_raw_bclos(
            args,
            nullptr,
            xa_sb_put(lbl, true, seen),
            al_cons(lbl, acc)
          );
        } else {
          return xa_air_m4b_scan_list_raw_bclos(args, nullptr, seen, acc);
        }
      } else {
        return xa_air_m4b_scan_list_raw_bclos(args, nullptr, seen, acc);
      }
    }();
    return xa_air_m4b_collect_insts_raw_bclos(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_head(res1),
      al_tail(res1)
    );
  }
}

/// Collect unseen `"rt_clo_*"` candidates across all blocks and terminators `blks[b..nb)` without `bclo-tbl`.
// local
[[nodiscard]] AlVal xa_air_m4b_collect_blks_raw_bclos(auto blks, auto b, auto nb, auto seen, auto acc) {
  if (b >= nb) {
    return al_cons(seen, acc);
  } else {
    const auto blk = xa_air_v_blk_at(blks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto r0 = xa_air_m4b_collect_insts_raw_bclos(insts, int64_t{0}, xa_air_v_ninsts(insts), seen, acc);
    const auto tm = xa_air_blk_term(blk);
    const auto r1 = al_if(al_is_null(tm), [&]() { return r0; }, [&]() { return xa_air_m4b_scan_list_raw_bclos(xa_air_term_args(tm), nullptr, al_head(r0), al_tail(r0)); });
    return xa_air_m4b_collect_blks_raw_bclos(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_head(r1),
      al_tail(r1)
    );
  }
}

/// Dispatch S-expression bclo scanning to raw `"rt_clo_*"` collection when `tbl` is `'raw`, else `xa-air-rt-scan-sexp-bclos`.
[[nodiscard]] AlVal xa_air_m4b_scan_sexp_bclos(auto stk, auto tbl, auto seen, auto acc) {
  if (al_eq(tbl, al_sym("raw"))) {
    return xa_air_m4b_scan_list_raw_bclos(stk, nullptr, seen, acc);
  } else {
    return xa_air_rt_scan_sexp_bclos(stk, tbl, seen, acc);
  }
}

/// Dispatch AIR block bclo scanning to raw `"rt_clo_*"` collection when `tbl` is `'raw`, else `xa-air-rt-collect-blks-bclos`.
[[nodiscard]] AlVal xa_air_m4b_collect_blks_bclos(auto blks, auto nb, auto tbl, auto seen, auto acc) {
  if (al_eq(tbl, al_sym("raw"))) {
    return xa_air_m4b_collect_blks_raw_bclos(blks, int64_t{0}, nb, seen, acc);
  } else {
    return xa_air_rt_collect_blks_bclos(blks, int64_t{0}, nb, tbl, seen, acc);
  }
}

/// Filter worker raw `"rt_clo_*"` candidate list `xs` against parent `bclo-tbl` while preserving order.
[[nodiscard]] AlVal xa_air_m4b_filter_bclos(auto xs, auto tbl, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto x = al_head(xs);
    return xa_air_m4b_filter_bclos(
      al_tail(xs),
      tbl,
      al_if(al_truthy(xa_sb_has_p(x, tbl)), [&]() { return al_cons(x, acc); }, [&]() { return acc; })
    );
  }
}

/// Strip trailing `"__pwf"` suffix from a PTW twin function name to match its base function's closed-world key.
[[nodiscard]] AlVal xa_air_m4b_base_nm(auto nm) {
  const auto n = al_len(nm);
  if ((n > int64_t{5}) && al_string_eq_at(nm, al_fx_sub(n, int64_t{5}), "__pwf")) {
    return al_sub(nm, int64_t{0}, al_fx_sub(n, int64_t{5}));
  } else {
    return nm;
  }
}

/// True when `fn` is an eligible non-entry, non-FFI `mod-local` candidate for closed-world KD/`hrel` seeding.
[[nodiscard]] AlVal xa_air_m4b_mod_local_ok_p(auto fn) {
  const auto a = xa_air_fn_attrs(fn);
  return al_and(
    xa_air_v_has_attr_p(a, "mod-local"),
    [&]() -> AlVal {
      return ((!(al_truthy(xa_air_v_has_attr_p(a, "entry")))) &&
        (!(al_truthy(xa_air_v_has_attr_p(a, "ffi-export")))));
    }
  );
}

/// Capture minimal `(nm fn-params b0-params)` metadata for post-wave `hrel` hit validation when `fn` is eligible.
// local
[[nodiscard]] AlVal xa_air_m4b_hrel_meta_push(auto fn, auto kd_ctx, auto meta) {
  const auto nm = al_str(xa_air_fn_name(fn));
  const auto bnm = xa_air_m4b_base_nm(nm);
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blks) ? al_len(blks) : int64_t{0});
  if ((nb > int64_t{0}) &&
    al_truthy(xa_air_opt_loop_enabled_p(fn)) &&
    (al_is_null(kd_ctx) ||
      ((!(al_has(al_head(kd_ctx), nm))) && (!(al_has(al_head(kd_ctx), bnm))))) &&
    (al_truthy(xa_air_m4b_mod_local_ok_p(fn)) || (!(al_equal(nm, bnm))))) {
    return al_cons(al_list(nm, xa_air_fn_params(fn), xa_air_blk_params(al_at_c<0>(blks))), meta);
  } else {
    return meta;
  }
}

/// Collect block-index successor list from terminator operands `args` (`blk-ref` and `sw-arm` targets).
// local
[[nodiscard]] AlVal xa_air_m4b_term_succs(auto args, auto blkidx, auto acc) {
  if (al_is_null(args)) {
    return acc;
  } else {
    const auto a = al_head(args);
    const auto tg = xa_air_v_op_tag(a);
    const auto bref = [&]() -> AlVal {
      if (al_eq(tg, al_sym("blk-ref"))) {
        return a;
      } else if (al_eq(tg, al_sym("sw-arm"))) {
        return al_nth(int64_t{2}, a);
      } else {
        return nullptr;
      }
    }();
    const auto tid = al_if((al_is_pair(bref) && al_eq(al_head(bref), al_sym("blk-ref"))), [&]() { return al_get(blkidx, xa_air_v_op_arg1(bref)); }, [&]() { return nullptr; });
    return xa_air_m4b_term_succs(
      al_tail(args),
      blkidx,
      al_if(al_is_int(tid), [&]() { return al_cons(tid, acc); }, [&]() { return acc; })
    );
  }
}

/// True when any instruction in `insts[i..n)` is `h.case` or references a block (`blk-ref`) via an abnormal edge.
// local
[[nodiscard]] AlVal xa_air_m4b_insts_abn_p(std::vector<AlVal> insts, int64_t i, int64_t n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    if (al_equal(op, "h.case") || al_equal(op, "h.catch.enter")) {
      return true;
    } else {
      return xa_air_m4b_insts_abn_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Iterative 3-color DFS over `!i64-vec` `color` (0=white, 1=gray, 2=black) detecting any cycle reachable from block 0.
// local
// !unique: color: !i64-vec
[[nodiscard]] AlVal xa_air_m4b_dfs_cycle(auto stk, std::vector<int64_t> color, std::vector<AlVal> blocks, auto blkidx) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto top = al_head(stk);
    const auto u = al_head(top);
    const auto ss = al_tail(top);
    if (al_is_null(ss)) {
      return xa_air_m4b_dfs_cycle(al_tail(stk), al_vec_set(color, u, int64_t{2}), blocks, blkidx);
    } else {
      const auto v = al_head(ss);
      const auto rem = al_tail(ss);
      const auto cv = al_vec_ref(color, v);
      if (cv == int64_t{1}) {
        return true;
      } else if (cv == int64_t{2}) {
        return xa_air_m4b_dfs_cycle(al_cons(al_cons(u, rem), al_tail(stk)), color, blocks, blkidx);
      } else {
        const auto vblk = al_vec_ref(blocks, v);
        const auto viv = xa_air_blk_insts(vblk);
        if (al_truthy(xa_air_m4b_insts_abn_p(viv, int64_t{0}, al_len(viv)))) {
          return true;
        } else {
          const auto vtm = xa_air_blk_term(vblk);
          const auto vss = al_if(al_is_null(vtm), [&]() { return nullptr; }, [&]() { return xa_air_m4b_term_succs(xa_air_term_args(vtm), blkidx, nullptr); });
          return xa_air_m4b_dfs_cycle(
            al_cons(al_cons(v, vss), al_cons(al_cons(u, rem), al_tail(stk))),
            al_vec_set(color, v, int64_t{1}),
            blocks,
            blkidx
          );
        }
      }
    }
  }
}

/// True when `blocks` contains any reachable cycle or abnormal block-target op (`h.case`/`h.catch.enter`) from block 0.
/// Uses `xa-air-opt-licm-has-retreat-p` first so forward-ordered DAGs return `nil` with zero `!i64-vec` allocations.
[[nodiscard]] AlVal xa_air_m4b_blks_has_cycle_p(std::vector<AlVal> blocks, auto blkidx) {
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  if ((nb <= int64_t{0}) ||
    al_is_null(blkidx) ||
    (!(al_truthy(xa_air_opt_licm_has_retreat_p(blocks, int64_t{0}, nb, blkidx))))) {
    return nullptr;
  } else {
    const auto b0 = al_at_c<0>(blocks);
    const auto iv0 = xa_air_blk_insts(b0);
    if (al_truthy(xa_air_m4b_insts_abn_p(iv0, int64_t{0}, al_len(iv0)))) {
      return true;
    } else {
      const auto tm0 = xa_air_blk_term(b0);
      const auto s0 = al_if(al_is_null(tm0), [&]() { return nullptr; }, [&]() { return xa_air_m4b_term_succs(xa_air_term_args(tm0), blkidx, nullptr); });
      return xa_air_m4b_dfs_cycle(
        al_list(al_cons(int64_t{0}, s0)),
        al_vec_set(al_i64_vec_make(nb, int64_t{0}), int64_t{0}, int64_t{1}),
        blocks,
        blkidx
      );
    }
  }
}

/// Scan instructions `insts[i..n)` setting feature bits: 4=l.sar, 8=l.ult, 16=l.loadx, 32=f64, 64=l.sdiv/udiv, 128=l.load, 256=or/xor/trunc.
// local
[[nodiscard]] int64_t xa_air_m4b_l_op_mask_insts(std::vector<AlVal> insts, int64_t i, int64_t n, int64_t m) {
  if ((i >= n) || ((m & int64_t{508}) == int64_t{508})) {
    return m;
  } else {
    const auto op = al_str(xa_air_inst_op(al_vec_ref(insts, i)));
    const auto bit = [&]() -> AlVal {
      if (al_equal(op, "l.sar")) {
        return int64_t{4};
      } else if (al_equal(op, "l.ult")) {
        return int64_t{8};
      } else if (al_equal(op, "l.loadx")) {
        return int64_t{16};
      } else if (al_equal(op, "l.load")) {
        return int64_t{128};
      } else if (al_equal(op, "l.or") || al_equal(op, "l.xor") || al_equal(op, "l.trunc")) {
        return int64_t{256};
      } else if (al_equal(op, "l.sdiv") || al_equal(op, "l.udiv")) {
        return int64_t{64};
      } else if (al_equal(op, "l.fcmp") ||
        al_equal(op, "l.fmin") ||
        al_equal(op, "l.fmax") ||
        al_equal(op, "l.fsub") ||
        al_equal(op, "l.fneg") ||
        al_equal(op, "l.fabs") ||
        al_equal(op, "l.fadd") ||
        al_equal(op, "l.fmul") ||
        al_equal(op, "l.fdiv") ||
        al_equal(op, "l.fsqrt") ||
        al_equal(op, "l.ffloor") ||
        al_equal(op, "l.fceil") ||
        al_equal(op, "l.ftrunc") ||
        al_equal(op, "h.f64.box") ||
        al_equal(op, "h.f64.unbox")) {
        return int64_t{32};
      } else {
        return int64_t{0};
      }
    }();
    return xa_air_m4b_l_op_mask_insts(insts, al_fx_add(i, int64_t{1}), n, (m | bit));
  }
}

/// Single-pass O(insts) feature bitmask across `blocks[b..nb)` (bit 1=cold/pwf-cold, 2=loop-header, 4..256=opcodes).
// local
[[nodiscard]] int64_t xa_air_m4b_l_scan_mask_loop(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t m) {
  if ((b >= nb) || (m == int64_t{511})) {
    return m;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto ba = xa_air_blk_attrs(blk);
    const auto m1 = [&]() -> AlVal {
      if (al_truthy(xa_air_v_has_attr_p(ba, "cold")) ||
        al_truthy(xa_air_v_has_attr_p(ba, "pwf-cold"))) {
        return (m | int64_t{1});
      } else {
        return m;
      }
    }();
    const auto m2 = al_if(al_truthy(xa_air_v_has_attr_p(ba, "loop-header")), [&]() { return (m1 | int64_t{2}); }, [&]() { return m1; });
    const auto iv = xa_air_blk_insts(blk);
    return xa_air_m4b_l_scan_mask_loop(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_m4b_l_op_mask_insts(iv, int64_t{0}, al_len(iv), m2)
    );
  }
}

/// Prescanned bit-identical M4b twin of `xa-air-opt-l-fn-pre`: skips provably no-op loop/f64/bswap/str-bypass/O2 passes.
[[nodiscard]] AlVal xa_air_m4b_opt_l_fn_pre(auto fn0) {
  const auto f00 = xa_air_opt_l_fn_core(xa_air_wproof_peer_drop(fn0));
  const auto b00 = xa_air_fn_blocks(f00);
  const auto nb0 = (al_is_vec(b00) ? al_len(b00) : int64_t{0});
  const auto loop_p = xa_air_opt_loop_enabled_p(f00);
  const auto pm = al_if((nb0 >= (al_truthy(loop_p) ? int64_t{12} : int64_t{32})), [&]() { return xa_air_m4b_l_scan_mask_loop(b00, int64_t{0}, nb0, int64_t{0}); }, [&]() { return int64_t{511}; });
  if (!al_truthy(loop_p)) {
    const auto fa1 = al_if(((pm & int64_t{260}) == int64_t{0}), [&]() { return f00; }, [&]() { return xa_air_opt_l_bswap_fn(f00); });
    const auto fa2 = xa_air_opt_l_unswitch_fn(fa1);
    const auto f0a = al_if((al_eq(fa2, f00) && ((pm & int64_t{32}) == int64_t{0})), [&]() { return fa2; }, [&]() { return xa_air_opt_l_fminmax_fn(fa2); });
    const auto cyc = xa_air_m4b_blks_has_cycle_p(xa_air_fn_blocks(f0a), xa_air_fn_blkidx(f0a));
    const auto f1 = al_if(al_truthy(cyc), [&]() { return xa_air_opt_licm_fn(xa_air_opt_licm_vsum_fn(f0a)); }, [&]() { return f0a; });
    const auto caps1 = xa_air_fn_caps(f1);
    const auto f2 = [&]() -> AlVal {
      if ((!(al_eq(f1, f0a))) &&
        al_is_int(caps1) &&
        (!((caps1 & int64_t{512}) == int64_t{0})) &&
        (!(al_len(xa_air_fn_blocks(f1)) == al_len(xa_air_fn_blocks(f0a))))) {
        return xa_air_opt_l_fn_core(f1);
      } else {
        return f1;
      }
    }();
    const auto f2a = al_if(al_truthy(cyc), [&]() { return xa_air_opt_l_hoist_imm64_fn(xa_air_opt_l_unroll_scan_fn(f2)); }, [&]() { return f2; });
    return xa_air_opt_l_cse_imm64_fn(f2a);
  } else {
    const auto fa1 = al_if(((pm & int64_t{260}) == int64_t{0}), [&]() { return f00; }, [&]() { return xa_air_opt_l_bswap_fn(f00); });
    const auto fa2 = xa_air_opt_licm_sink_fn(fa1);
    const auto fa3 = xa_air_opt_l_unswitch_fn(fa2);
    const auto fa4 = [&]() -> AlVal {
      if (al_eq(fa3, f00) &&
        (((pm & int64_t{8}) == int64_t{0}) || ((pm & int64_t{128}) == int64_t{0}))) {
        return fa3;
      } else {
        return xa_air_opt_l_str_bypass_fn(fa3);
      }
    }();
    const auto fa5 = al_if((al_eq(fa4, f00) && ((pm & int64_t{32}) == int64_t{0})), [&]() { return fa4; }, [&]() { return xa_air_opt_l_fminmax_fn(fa4); });
    const auto f0 = xa_air_opt_l_alg_fold_fn(xa_air_opt_l_ifconv_fn(fa5));
    const auto cyc = xa_air_m4b_blks_has_cycle_p(xa_air_fn_blocks(f0), xa_air_fn_blkidx(f0));
    const auto f1 = al_if(al_truthy(cyc), [&]() { return xa_air_opt_licm_fn(xa_air_opt_licm_vsum_fn(f0)); }, [&]() { return f0; });
    const auto caps1 = xa_air_fn_caps(f1);
    const auto f2 = [&]() -> AlVal {
      if ((!(al_eq(f1, f0))) &&
        al_is_int(caps1) &&
        (!((caps1 & int64_t{512}) == int64_t{0})) &&
        (!(al_len(xa_air_fn_blocks(f1)) == al_len(xa_air_fn_blocks(f0))))) {
        return xa_air_opt_l_fn_core(f1);
      } else {
        return f1;
      }
    }();
    if (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(f2), "opt-size"))) {
      return xa_air_opt_l_o2_post_pre(xa_air_opt_l_cse_imm64_fn(al_if(al_truthy(cyc), [&]() { return xa_air_opt_l_hoist_imm64_fn(xa_air_opt_l_o2_pre(f2)); }, [&]() { return xa_air_opt_l_o2_pre(f2); })));
    } else if (al_truthy(cyc)) {
      return xa_air_opt_l_o2_post_pre(xa_air_opt_l_cse_imm64_fn(xa_air_opt_l_hoist_imm64_fn(xa_air_opt_bw_fn(xa_air_opt_loop_fn(xa_air_opt_l_o2_pre(xa_air_opt_l_unroll_scan_fn(f2)))))));
    } else {
      const auto f2p = al_if((al_eq(f2, f00) && ((pm & int64_t{40}) == int64_t{0})), [&]() { return f2; }, [&]() { return xa_air_opt_l_o2_pre(f2); });
      const auto f2b = al_if((al_eq(f2p, f00) && ((pm & int64_t{8}) == int64_t{0})), [&]() { return f2p; }, [&]() { return xa_air_opt_bw_fn(f2p); });
      return xa_air_opt_l_o2_post_pre(xa_air_opt_l_cse_imm64_fn(f2b));
    }
  }
}

/// Prescanned bit-identical M4b twin of `xa-air-opt-l-fn-post-ro`: skips provably no-op DAG `uiv2` rollback loops
/// (`c-base == 0`), `-O1`-only skips, and idempotent `r1-sar3` / `r1-sink-br` re-runs.
[[nodiscard]] AlVal xa_air_m4b_opt_l_fn_post_ro(auto fn, auto ro_fns) {
  const auto nm = al_str(xa_air_fn_name(fn));
  const auto bnm = xa_air_m4b_base_nm(nm);
  if (!(al_equal(nm, bnm))) {
    return xa_air_opt_l_fn_post_ro(fn, ro_fns);
  } else {
    const auto loop_p = xa_air_opt_loop_enabled_p(fn);
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = (al_is_vec(blks) ? al_len(blks) : int64_t{0});
    const auto probe_p = al_and(
      (nb >= int64_t{4}),
      [&]() -> AlVal {
        return xa_air_pwf_any_probe_p(blks, int64_t{0}, nb);
      }
    );
    const auto cyc = al_if((al_truthy(loop_p) && (!al_truthy(probe_p))), [&]() { return xa_air_m4b_blks_has_cycle_p(blks, xa_air_fn_blkidx(fn)); }, [&]() { return true; });
    const auto q0 = al_if(al_truthy(probe_p), [&]() { return xa_air_opt_pwf_fn_ro(fn, ro_fns); }, [&]() { return fn; });
    const auto q1a = [&]() -> AlVal {
      if (!al_truthy(loop_p)) {
        return q0;
      } else if (al_truthy(probe_p) || al_truthy(cyc)) {
        return xa_air_opt_l_shl_factor_fn(q0);
      } else {
        const auto fb0 = xa_air_opt_l_shl_factor_core(q0);
        const auto fb1 = xa_air_opt_l_cold_sink_fn(fb0);
        if (al_eq(fb0, q0) && al_eq(fb1, fb0)) {
          return fb1;
        } else {
          return xa_air_opt_l_shl_factor_core(fb1);
        }
      }
    }();
    const auto q1 = al_if(((!al_truthy(loop_p)) || al_eq(q1a, q0)), [&]() { return q1a; }, [&]() { return xa_air_opt_l_demanded_mask_fn(xa_air_opt_l_idx_disp_fn(xa_air_opt_l_ovf_cse_fn(q1a))); });
    if (!al_truthy(loop_p)) {
      const auto q5 = xa_air_opt_br_select_fn(xa_air_opt_sb_batch_fn(q1));
      if (al_is_null(xa_air_wproof_calls_of(q5))) {
        return q5;
      } else {
        return xa_air_wproof_l_check(q5);
      }
    } else {
      const auto q6 = xa_air_opt_r1_dedup_phi_fn(xa_air_opt_br_select_fn(xa_air_opt_sb_batch_fn(xa_air_opt_lv_id_tramp_fn(q1))));
      const auto qblks = xa_air_fn_blocks(q6);
      const auto qnb = al_len(qblks);
      const auto qm = al_if((qnb >= int64_t{16}), [&]() { return xa_air_m4b_l_scan_mask_loop(qblks, int64_t{0}, qnb, int64_t{0}); }, [&]() { return int64_t{511}; });
      const auto q7 = xa_air_opt_r1_sar3_fn(q6);
      const auto s3f1 = al_eq(q7, q6);
      const auto q8 = al_if(((qm & int64_t{2}) == int64_t{0}), [&]() { return q7; }, [&]() { return xa_air_opt_r1_unbox_lh_fn(q7); });
      const auto q9 = al_if((al_eq(q8, q7) && (((qm & int64_t{4}) == int64_t{0}) || ((qm & int64_t{8}) == int64_t{0}))), [&]() { return q8; }, [&]() { return xa_air_opt_r1_ult_add_fn(q8); });
      const auto skip10 = al_and(s3f1, [&]() -> AlVal { return (al_eq(q8, q7) && al_eq(q9, q8)); });
      const auto q10 = al_if(al_truthy(skip10), [&]() { return q9; }, [&]() { return xa_air_opt_r1_sar3_fn(q9); });
      const auto s3f2 = (al_truthy(skip10) ? true : al_eq(q10, q9));
      const auto q11 = al_if((al_eq(q10, q6) && ((qm & int64_t{8}) == int64_t{0})), [&]() { return q10; }, [&]() { return xa_air_opt_r1_bce_win_fn(q10); });
      const auto q12 = al_if((al_eq(q11, q6) && ((qm & int64_t{4}) == int64_t{0})), [&]() { return q11; }, [&]() { return xa_air_opt_r1_untag_use_fn(q11); });
      const auto q13 = al_if((al_truthy(s3f2) && al_eq(q11, q10) && al_eq(q12, q11)), [&]() { return q12; }, [&]() { return xa_air_opt_r1_sar3_fn(q12); });
      const auto q14 = xa_air_opt_r2_post_dom_fn(q13);
      const auto q15 = xa_air_opt_r1_sink_br_fn(q14);
      const auto q16 = al_if((al_eq(q15, q6) && ((qm & int64_t{16}) == int64_t{0})), [&]() { return q15; }, [&]() { return xa_air_opt_r1_load2_win_fn(q15); });
      const auto q17 = al_if((al_eq(q15, q14) && al_eq(q16, q15)), [&]() { return q16; }, [&]() { return xa_air_opt_r1_sink_br_fn(q16); });
      const auto q18 = xa_air_opt_r1_sink_cold_fn(q17);
      if (al_is_null(xa_air_wproof_calls_of(q18))) {
        return q18;
      } else {
        return xa_air_wproof_l_check(q18);
      }
    }
  }
}

/// Prescanned bit-identical M4b twin of `xa-air-opt-l-fn`.
[[nodiscard]] AlVal xa_air_m4b_opt_l_fn(auto fn0) {
  return xa_air_m4b_opt_l_fn_post_ro(xa_air_m4b_opt_l_fn_pre(fn0), nullptr);
}

