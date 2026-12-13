// [Alien pure view (cpp) | 188 fns, 0 structs | 0 effectful]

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

[[nodiscard]] AlVal xa_air_opt_h_eq_edge_facts(auto fm, auto carcdr_m, auto a_op, auto b_op);
[[nodiscard]] AlVal xa_air_opt_h_enrich_consumer(auto opstr, auto args, auto attrs, auto fm);
[[nodiscard]] AlVal xa_air_opt_h_has_handler_in_edge_p(auto in_edges);
[[nodiscard]] AlVal xa_air_opt_h_facts_multi(auto blocks, auto blkidx, int64_t nb, auto mv_m);
[[nodiscard]] AlVal xa_air_opt_facts_del_unique(auto facts);
[[nodiscard]] AlVal xa_air_opt_h_fn_leaf_only_p(auto fn);
[[nodiscard]] AlVal xa_air_opt_h_fn_with_literals(auto fn, auto literals);
[[nodiscard]] AlVal xa_air_opt_h_refold_loop(auto blocks, auto blkidx, int64_t fuel, auto chg, auto literals, auto mv_m);
[[nodiscard]] AlVal xa_air_opt_h_term_folded_p(auto old, auto new_, int64_t b, int64_t nb);

/// Retrieves known facts for an AIR-H operand from the fact-map or directly from immediate tags.
[[nodiscard]] AlVal xa_air_opt_h_op_facts(auto opnd, auto fm) {
  if (!al_is_pair(opnd)) {
    return nullptr;
  } else {
    const auto tag = al_head(opnd);
    if (al_eq(tag, al_sym("var"))) {
      return xa_air_opt_fmap_get(fm, al_nth(int64_t{1}, opnd));
    } else if (al_eq(tag, al_sym("imm-nil"))) {
      return al_list(al_list("tag", int64_t{7}));
    } else if (al_eq(tag, al_sym("imm-t")) || al_eq(tag, al_sym("imm-sym"))) {
      return al_list(al_list("kind", "symbol"));
    } else {
      return nullptr;
    }
  }
}

/// Seeds a block's entry fact-map with facts already annotated on its SSA block parameters.
[[nodiscard]] AlVal xa_air_opt_h_seed_params(auto params, auto fm) {
  if (al_is_null(params)) {
    return fm;
  } else {
    const auto p = al_head(params);
    const auto nm = xa_air_v_param_name(p);
    const auto pf = xa_air_v_param_facts(p);
    return xa_air_opt_h_seed_params(al_tail(params), xa_air_opt_fmap_add_list(fm, nm, pf));
  }
}

/// Filter unreachable predecessors only when the rank map is supplied. The CFG already deduplicates edges.
// local
[[nodiscard]] AlVal xa_air_opt_h_filter_rpreds(auto preds, auto rpo_num, auto acc) {
  if (al_is_null(preds)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(preds);
    return xa_air_opt_h_filter_rpreds(
      al_tail(preds),
      rpo_num,
      al_if(al_truthy(xa_air_opt_rn_has(rpo_num, p)), [&]() { return al_cons(p, acc); }, [&]() { return acc; })
    );
  }
}

/// The common fully reachable CFG can share its predecessor list directly.
// local
[[nodiscard]] AlVal xa_air_opt_h_rpreds(auto preds, auto rpo_num) {
  if (al_is_null(rpo_num) || al_is_null(preds)) {
    return preds;
  } else if (al_is_null(al_tail(preds))) {
    if (al_truthy(xa_air_opt_rn_has(rpo_num, al_head(preds)))) {
      return preds;
    } else {
      return nullptr;
    }
  } else {
    return xa_air_opt_h_filter_rpreds(preds, rpo_num, nullptr);
  }
}

/// Checks whether every reachable predecessor has finished single-pass RPO fact propagation.
[[nodiscard]] AlVal xa_air_opt_h_all_done_p(auto preds, auto done_m) {
  if (al_is_null(preds)) {
    return true;
  } else if (!(al_has(done_m, al_head(preds)))) {
    return nullptr;
  } else {
    return xa_air_opt_h_all_done_p(al_tail(preds), done_m);
  }
}

/// Read a saved block exit or pre-catch field. An unprocessed predecessor has no snapshot.
// local
[[nodiscard]] AlVal xa_air_opt_h_exit_field(auto exits, auto block, auto field) {
  const auto snapshot = al_get(exits, block);
  if (al_is_null(snapshot)) {
    return nullptr;
  } else {
    return al_vec_ref(snapshot, field);
  }
}

/// Intersects exit fact-maps across all reachable predecessors of a CFG merge block.
[[nodiscard]] AlVal xa_air_opt_h_inter_preds_fm(auto preds, auto exit_m, auto acc) {
  if (al_is_null(preds)) {
    return acc;
  } else {
    const auto pf = xa_air_opt_h_exit_field(exit_m, al_head(preds), int64_t{0});
    return xa_air_opt_h_inter_preds_fm(al_tail(preds), exit_m, xa_air_opt_fmap_inter(acc, pf));
  }
}

/// Intersects exit checked-value maps across all reachable predecessors so reused checks dominate the join.
[[nodiscard]] AlVal xa_air_opt_h_inter_preds_chk(auto preds, auto exits, auto acc) {
  if (al_is_null(preds)) {
    return acc;
  } else {
    const auto pc = xa_air_opt_h_exit_field(exits, al_head(preds), int64_t{1});
    return xa_air_opt_h_inter_preds_chk(al_tail(preds), exits, xa_air_opt_fmap_inter(acc, pc));
  }
}

/// Projects incoming branch-argument facts from one predecessor onto the target block's parameter names.
[[nodiscard]] AlVal xa_air_opt_h_edge_param_facts(auto arg_ops, auto bparams, auto pred_fm, auto acc_m) {
  if (al_is_null(arg_ops) || al_is_null(bparams)) {
    return acc_m;
  } else {
    const auto bp = al_head(bparams);
    const auto bnm = xa_air_v_param_name(bp);
    const auto af = xa_air_opt_h_op_facts(al_head(arg_ops), pred_fm);
    return xa_air_opt_h_edge_param_facts(
      al_tail(arg_ops),
      al_tail(bparams),
      pred_fm,
      al_if(al_is_null(af), [&]() { return acc_m; }, [&]() { return al_put(acc_m, bnm, af); })
    );
  }
}

/// Intersects incoming edge-argument fact maps across multiple predecessors for each block parameter.
[[nodiscard]] AlVal xa_air_opt_h_inter_param_maps(auto bparams, auto m1, auto m2, auto acc) {
  if (al_is_null(bparams)) {
    return acc;
  } else {
    const auto bnm = xa_air_v_param_name(al_head(bparams));
    const auto fl1 = al_get(m1, bnm);
    const auto fl2 = al_get(m2, bnm);
    if (al_is_null(fl1) || al_is_null(fl2)) {
      return xa_air_opt_h_inter_param_maps(al_tail(bparams), m1, m2, acc);
    } else {
      const auto common = xa_air_opt_facts_inter_loop(fl1, fl2, nullptr);
      return xa_air_opt_h_inter_param_maps(
        al_tail(bparams),
        m1,
        m2,
        al_if(al_is_null(common), [&]() { return acc; }, [&]() { return al_put(acc, bnm, common); })
      );
    }
  }
}

/// Collects and intersects incoming branch-argument facts across all non-handler incoming edges.
[[nodiscard]] AlVal xa_air_opt_h_collect_in_param_facts(auto in_edges, auto bparams, auto exit_m, auto cur, auto has_any) {
  if (al_is_null(in_edges)) {
    if (al_truthy(has_any)) {
      return cur;
    } else {
      return AlMap{};
    }
  } else {
    const auto ed = al_head(in_edges);
    const auto pred = al_head(ed);
    const auto arg_ops = al_nth(int64_t{1}, ed);
    const auto handler_p = al_nth(int64_t{2}, ed);
    const auto pfm = xa_air_opt_h_exit_field(exit_m, pred, int64_t{0});
    if (al_truthy(handler_p) || al_is_null(arg_ops)) {
      return AlMap{};
    } else if (al_is_null(pfm)) {
      return xa_air_opt_h_collect_in_param_facts(al_tail(in_edges), bparams, exit_m, cur, has_any);
    } else {
      const auto pm = xa_air_opt_h_edge_param_facts(arg_ops, bparams, pfm, AlMap{});
      if (al_is_null(has_any)) {
        return xa_air_opt_h_collect_in_param_facts(al_tail(in_edges), bparams, exit_m, pm, true);
      } else {
        return xa_air_opt_h_collect_in_param_facts(
          al_tail(in_edges),
          bparams,
          exit_m,
          xa_air_opt_h_inter_param_maps(bparams, cur, pm, AlMap{}),
          true
        );
      }
    }
  }
}

/// Installs intersected incoming edge-argument facts for a block's parameters into its entry fact-map.
[[nodiscard]] AlVal xa_air_opt_h_apply_edge_pfacts(auto bparams, auto pm, auto fm) {
  if (al_is_null(bparams)) {
    return fm;
  } else {
    const auto bnm = xa_air_v_param_name(al_head(bparams));
    const auto fl = al_get(pm, bnm);
    return xa_air_opt_h_apply_edge_pfacts(
      al_tail(bparams),
      pm,
      al_if(al_is_null(fl), [&]() { return fm; }, [&]() { return xa_air_opt_fmap_add_list(fm, bnm, fl); })
    );
  }
}

/// Propagates (kind pair) up the h.car/h.cdr provenance chain once a child value is proven non-nil.
[[nodiscard]] AlVal xa_air_opt_h_add_carcdr_parents(auto v, auto carcdr_m, auto fm, auto steps) {
  if ((steps >= int64_t{16}) || (al_len(carcdr_m) == int64_t{0})) {
    return fm;
  } else {
    const auto p = al_get(carcdr_m, v);
    if (al_is_null(p)) {
      return fm;
    } else {
      return xa_air_opt_h_add_carcdr_parents(
        p,
        carcdr_m,
        xa_air_opt_fmap_add(fm, p, al_list("kind", "pair")),
        al_fx_add(steps, int64_t{1})
      );
    }
  }
}

/// Refines a single-predecessor block's entry fact-map along the true edge of an h.is or h.null? branch,
/// records internal `non-nil` along the false edge of an h.null? branch, propagates (kind pair) up any h.car/h.cdr
/// provenance chain when a value is proven non-nil, and on the true edge of `h.eq a b` shares each operand's type
/// facts with the other.
[[nodiscard]] AlVal xa_air_opt_h_branch_edge_fact(auto pred_blk, auto cur_bname, auto cond_m, auto carcdr_m, auto fm) {
  const auto term = xa_air_blk_term(pred_blk);
  if ((!al_is_null(term)) && al_equal(al_str(xa_air_term_op(term)), "br")) {
    const auto targs = xa_air_term_args(term);
    const auto c_op = al_nth(int64_t{0}, targs);
    const auto t_ref = al_nth(int64_t{1}, targs);
    const auto f_ref = al_nth(int64_t{2}, targs);
    const auto t_name = xa_air_v_op_arg1(t_ref);
    const auto f_name = xa_air_v_op_arg1(f_ref);
    if (al_eq(xa_air_v_op_tag(c_op), al_sym("var")) && (!(al_equal(t_name, f_name)))) {
      const auto ci = al_get(cond_m, xa_air_v_op_arg1(c_op));
      if (al_is_null(ci)) {
        return fm;
      } else if (al_equal(cur_bname, t_name)) {
        if (al_eq(al_head(ci), al_sym("is"))) {
          const auto kf = xa_air_opt_h_kind_to_fact(al_nth(int64_t{1}, ci));
          const auto vn = al_nth(int64_t{2}, ci);
          if (al_is_null(kf)) {
            return fm;
          } else {
            const auto fm1 = xa_air_opt_fmap_add(fm, vn, kf);
            if (al_truthy(xa_air_opt_h_facts_non_nil_p(al_list(kf)))) {
              return xa_air_opt_h_add_carcdr_parents(vn, carcdr_m, fm1, int64_t{0});
            } else {
              return fm1;
            }
          }
        } else if (al_eq(al_head(ci), al_sym("null"))) {
          return xa_air_opt_fmap_add(fm, al_nth(int64_t{1}, ci), al_list("tag", int64_t{7}));
        } else if (al_eq(al_head(ci), al_sym("eq"))) {
          return xa_air_opt_h_eq_edge_facts(fm, carcdr_m, al_nth(int64_t{1}, ci), al_nth(int64_t{2}, ci));
        } else {
          return fm;
        }
      } else if (al_equal(cur_bname, f_name) && al_eq(al_head(ci), al_sym("null"))) {
        const auto vn = al_nth(int64_t{1}, ci);
        const auto fm1 = xa_air_opt_fmap_add(fm, vn, "non-nil");
        return xa_air_opt_h_add_carcdr_parents(vn, carcdr_m, fm1, int64_t{0});
      } else {
        return fm;
      }
    } else {
      return fm;
    }
  } else {
    return fm;
  }
}

/// Keeps only representation facts (fix, kind, tag, non-nil) that hold for every word identical to a value.
[[nodiscard]] AlVal xa_air_opt_h_type_facts(auto flist, auto acc) {
  if (al_is_null(flist)) {
    return acc;
  } else {
    const auto f = al_head(flist);
    return xa_air_opt_h_type_facts(
      al_tail(flist),
      [&]() -> AlVal {
        if (al_equal(f, "fix") ||
          al_equal(f, "non-nil") ||
          (al_is_pair(f) && (al_equal(al_head(f), "kind") || al_equal(al_head(f), "tag")))) {
          return al_cons(f, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// True edge of `h.eq a b`: both operands are the same word, so each var operand inherits the other's representation
/// facts, and a non-nil operand proves pair sources along both operands' h.car/h.cdr provenance chains.
[[nodiscard]] AlVal xa_air_opt_h_eq_edge_facts(auto fm, auto carcdr_m, auto a_op, auto b_op) {
  const auto af = xa_air_opt_h_type_facts(xa_air_opt_h_op_facts(a_op, fm), nullptr);
  const auto bf = xa_air_opt_h_type_facts(xa_air_opt_h_op_facts(b_op, fm), nullptr);
  const auto an = al_if(al_eq(xa_air_v_op_tag(a_op), al_sym("var")), [&]() { return xa_air_v_op_arg1(a_op); }, [&]() { return nullptr; });
  const auto bn = al_if(al_eq(xa_air_v_op_tag(b_op), al_sym("var")), [&]() { return xa_air_v_op_arg1(b_op); }, [&]() { return nullptr; });
  const auto fm1 = al_if(al_is_null(an), [&]() { return fm; }, [&]() { return xa_air_opt_fmap_add_list(fm, an, bf); });
  const auto fm2 = al_if(al_is_null(bn), [&]() { return fm1; }, [&]() { return xa_air_opt_fmap_add_list(fm1, bn, af); });
  if (al_truthy(xa_air_opt_h_facts_non_nil_p(af)) || al_truthy(xa_air_opt_h_facts_non_nil_p(bf))) {
    const auto fm3 = al_if(al_is_null(an), [&]() { return fm2; }, [&]() { return xa_air_opt_h_add_carcdr_parents(an, carcdr_m, fm2, int64_t{0}); });
    if (al_is_null(bn)) {
      return fm3;
    } else {
      return xa_air_opt_h_add_carcdr_parents(bn, carcdr_m, fm3, int64_t{0});
    }
  } else {
    return fm2;
  }
}

/// Maps known call.rt runtime primitive names to their statically guaranteed return kind/fixnum fact.
[[nodiscard]] AlVal xa_air_opt_h_rt_proven_fact(auto rtn) {
  if (!al_is_null(xa_air_rt_simd_fact(rtn))) {
    return xa_air_rt_simd_fact(rtn);
  } else if (al_equal(rtn, "rt_b_f64") ||
    al_equal(rtn, "rt_b_f64_i64") ||
    al_equal(rtn, "rt_b_f64_add") ||
    al_equal(rtn, "rt_b_f64_sub") ||
    al_equal(rtn, "rt_b_f64_mul") ||
    al_equal(rtn, "rt_b_f64_div") ||
    al_equal(rtn, "rt_b_f64_sqrt") ||
    al_equal(rtn, "rt_b_f64_floor") ||
    al_equal(rtn, "rt_b_f64_ceil") ||
    al_equal(rtn, "rt_b_f64_trunc") ||
    al_equal(rtn, "rt_f64_box") ||
    al_equal(rtn, "rt_b_f64_vec_ref") ||
    al_equal(xa_word_rt_kind(rtn), "f64") ||
    al_equal(rtn, "rt_b_f32_vec_ref") ||
    al_equal(rtn, "rt_b_f32_vec_sum") ||
    al_equal(rtn, "rt_b_f32_vec_dot") ||
    al_equal(rtn, "rt_b_f64_vec_sum") ||
    al_equal(rtn, "rt_b_f64_vec_dot") ||
    al_equal(rtn, "rt_ffi_read_f64") ||
    al_equal(rtn, "rt_ffi_read_f32") ||
    al_equal(rtn, "rt_ffi_f64_dot_ptr")) {
    return al_list("kind", "f64");
  } else if (al_equal(rtn, "rt_b_f64_to_str") ||
    al_equal(rtn, "rt_b_number_to_string") ||
    al_equal(rtn, "rt_b_substring") ||
    al_equal(rtn, "rt_b_str") ||
    al_equal(rtn, "rt_b_string_downcase") ||
    al_equal(rtn, "rt_b_string_append") ||
    al_equal(xa_word_rt_kind(rtn), "string") ||
    al_equal(rtn, "rt_str_append2") ||
    al_equal(rtn, "rt_b_symbol_to_string") ||
    al_equal(rtn, "rt_b_string_ref") ||
    al_equal(rtn, "rt_b_string_join") ||
    al_equal(rtn, "rt_b_slice_to_string") ||
    al_equal(rtn, "rt_b_format_sexp") ||
    al_equal(rtn, "rt_b_sha256") ||
    al_equal(rtn, "rt_str_range_to_str") ||
    al_equal(rtn, "rt_b_mmap_file") ||
    al_equal(rtn, "rt_b_read_file") ||
    al_equal(rtn, "rt_b_bytes_concat") ||
    al_equal(rtn, "rt_b_bytes_byte") ||
    al_equal(rtn, "rt_ffi_read_str")) {
    return al_list("kind", "string");
  } else if (al_equal(rtn, "rt_b_string_length") ||
    al_equal(rtn, "rt_b_vec_len") ||
    al_equal(rtn, "rt_b_char_code") ||
    al_equal(rtn, "rt_b_char_code_at") ||
    al_equal(rtn, "rt_b_map_len") ||
    al_equal(rtn, "rt_b_f64_vec_len") ||
    al_equal(rtn, "rt_b_i64_vec_len") ||
    al_equal(rtn, "rt_b_i32_vec_len") ||
    al_equal(rtn, "rt_b_f32_vec_len") ||
    al_equal(rtn, "rt_b_u8_vec_len") ||
    al_equal(rtn, "rt_b_i32_vec_ref") ||
    al_equal(rtn, "rt_b_u8_vec_ref") ||
    al_equal(rtn, "rt_b_len") ||
    al_equal(rtn, "rt_b_length") ||
    al_equal(rtn, "rt_b_string_find") ||
    al_equal(rtn, "rt_b_bytes_skip_ws") ||
    al_equal(rtn, "rt_b_bytes_scan_atom") ||
    al_equal(rtn, "rt_b_bytes_find_byte") ||
    al_truthy(xa_word_rt_fixres_p(rtn)) ||
    al_equal(rtn, "rt_b_bytes_crc32c") ||
    al_equal(rtn, "rt_b_i64_vec_count_distinct_sel") ||
    al_equal(rtn, "rt_b_bytes_find_json_special") ||
    al_equal(rtn, "rt_b_bytes_skip_json_ws") ||
    al_equal(rtn, "rt_b_bytes_find_byte_in") ||
    al_equal(rtn, "rt_b_bytes_find_non_ascii") ||
    al_equal(rtn, "rt_b_bytes_find_html_special") ||
    al_equal(rtn, "rt_ffi_read_u8") ||
    al_equal(rtn, "rt_ffi_read_i64_fx") ||
    al_equal(rtn, "rt_ffi_read_i32") ||
    al_equal(rtn, "rt_ffi_read_u32") ||
    al_equal(rtn, "rt_ffi_read_u32_be") ||
    al_equal(rtn, "rt_ffi_memcpy") ||
    al_equal(rtn, "rt_ffi_memset") ||
    al_equal(rtn, "rt_ffi_find_json_special") ||
    al_equal(rtn, "rt_ffi_skip_json_ws") ||
    al_equal(rtn, "rt_ffi_copy_at") ||
    al_equal(rtn, "rt_ffi_scan_copy_json_str") ||
    al_equal(rtn, "rt_ffi_parse_i64_to") ||
    al_equal(rtn, "rt_ffi_read_leb128_to") ||
    al_equal(rtn, "rt_ffi_read_zigzag_to") ||
    al_equal(rtn, "rt_ffi_read_zigzag_array") ||
    al_equal(rtn, "rt_ffi_parse_f64_to") ||
    al_equal(rtn, "rt_ffi_write_leb128") ||
    al_equal(rtn, "rt_ffi_write_zigzag") ||
    al_equal(rtn, "rt_ffi_write_zigzag_from") ||
    al_equal(rtn, "rt_ffi_write_zigzag_array") ||
    al_equal(rtn, "rt_ffi_write_bytes") ||
    al_equal(rtn, "rt_ffi_write_i64_dec")) {
    return "fix";
  } else if (al_equal(rtn, "rt_ffi_write_i64") ||
    al_equal(rtn, "rt_ffi_write_i32") ||
    al_equal(rtn, "rt_ffi_write_u8") ||
    al_equal(rtn, "rt_ffi_write_f64") ||
    al_equal(rtn, "rt_ffi_write_f32") ||
    al_equal(rtn, "rt_ffi_write_u32_be") ||
    al_equal(rtn, "rt_ffi_write_u64_be")) {
    return al_list("tag", int64_t{7});
  } else if (al_equal(rtn, "rt_ffi_read_i64_vec") ||
    al_equal(rtn, "rt_b_i64_vec_make") ||
    al_equal(rtn, "rt_b_fd_mmap_read_i64_vec") ||
    al_equal(rtn, "rt_b_i64_vec_from_list") ||
    al_equal(rtn, "rt_b_i64_vec_set") ||
    al_equal(rtn, "rt_b_bytes_to_i64_vec") ||
    al_equal(rtn, "rt_fbip_i64_vec_set") ||
    al_equal(rtn, "rt_b_i32_vec_hist") ||
    al_truthy(xa_word_ntt_rt_p(rtn))) {
    return al_list("kind", "i64-vec");
  } else if (al_equal(rtn, "rt_b_i32_vec_make") ||
    al_equal(rtn, "rt_b_i32_vec_from_list") ||
    al_equal(rtn, "rt_b_fd_mmap_read_i32_vec") ||
    al_equal(rtn, "rt_b_bytes_to_i32_vec") ||
    al_equal(rtn, "rt_b_i32_vec_set") ||
    al_equal(rtn, "rt_fbip_i32_vec_set") ||
    al_equal(rtn, "rt_b_i32_vec_filter_range") ||
    al_equal(rtn, "rt_b_f64_vec_filter_sel") ||
    al_equal(rtn, "rt_b_i32_vec_add") ||
    al_equal(rtn, "rt_b_i32_vec_pack_cond") ||
    al_equal(rtn, "rt_b_i32_vec_filter_sel")) {
    return al_list("kind", "i32-vec");
  } else if (al_equal(rtn, "rt_b_f32_vec_make") ||
    al_equal(rtn, "rt_b_f32_vec_from_list") ||
    al_equal(rtn, "rt_b_fd_mmap_read_f32_vec") ||
    al_equal(rtn, "rt_b_f32_vec_set") ||
    al_equal(rtn, "rt_fbip_f32_vec_set") ||
    al_equal(rtn, "rt_b_bytes_to_f32_vec") ||
    al_equal(rtn, "rt_b_f32_vec_add") ||
    al_equal(rtn, "rt_b_f32_vec_scale")) {
    return al_list("kind", "f32-vec");
  } else if (al_equal(rtn, "rt_b_u8_vec_make") ||
    al_equal(rtn, "rt_b_u8_vec_from_list") ||
    al_equal(rtn, "rt_b_fd_mmap_read_u8") ||
    al_equal(rtn, "rt_b_u8_vec_set") ||
    al_equal(rtn, "rt_fbip_u8_vec_set") ||
    al_equal(rtn, "rt_b_i32_vec_mask_range") ||
    al_equal(rtn, "rt_b_u8_vec_copy_str") ||
    al_equal(rtn, "rt_fbip_u8_vec_copy_str") ||
    al_equal(rtn, "rt_b_f64_vec_mask_filter") ||
    al_equal(rtn, "rt_b_u8_vec_copy_str_2d") ||
    al_equal(rtn, "rt_fbip_u8_vec_copy_str_2d") ||
    al_equal(rtn, "rt_b_u8_vec_blit_2d") ||
    al_equal(rtn, "rt_fbip_u8_vec_blit_2d")) {
    return al_list("kind", "u8-vec");
  } else if (al_equal(rtn, "rt_b_make_map") ||
    al_equal(rtn, "rt_b_map_put") ||
    al_equal(rtn, "rt_fbip_map_put") ||
    al_equal(rtn, "rt_b_map_from_pairs") ||
    al_equal(rtn, "rt_b_map_merge") ||
    al_equal(rtn, "rt_b_map_del")) {
    return al_list("kind", "map");
  } else if (al_equal(rtn, "rt_b_sym") ||
    al_equal(rtn, "rt_b_string_to_symbol") ||
    al_equal(rtn, "rt_str_range_to_sym") ||
    al_equal(rtn, "rt_intern_buf_ptr") ||
    al_equal(rtn, "rt_intern_buf")) {
    return al_list("kind", "symbol");
  } else if (al_equal(rtn, "rt_b_f64_vec_from_list") ||
    al_equal(rtn, "rt_b_f64_vec_set") ||
    al_equal(rtn, "rt_fbip_f64_vec_set") ||
    al_equal(rtn, "rt_b_f64_vec_add") ||
    al_equal(rtn, "rt_b_f64_vec_mul") ||
    al_equal(rtn, "rt_b_f64_vec_scale") ||
    al_equal(rtn, "rt_b_f64_vec_axpy") ||
    al_equal(rtn, "rt_fbip_f64_vec_axpy") ||
    al_equal(rtn, "rt_b_fd_mmap_read_f64_vec") ||
    al_equal(rtn, "rt_b_bytes_to_f64_vec") ||
    al_equal(rtn, "rt_ffi_read_f64_vec") ||
    al_equal(rtn, "rt_b_f64_vec_scatter_add") ||
    al_equal(rtn, "rt_b_f64_vec_mul_add1") ||
    al_equal(rtn, "rt_b_f64_vec_make")) {
    return al_list("kind", "f64-vec");
  } else {
    return xa_word_rt_kind_fact(rtn);
  }
}

/// Derives the proven output kind/fixnum/tag fact of an AIR-H defining instruction via prefix-char dispatch.
[[nodiscard]] AlVal xa_air_opt_h_def_proven_fact(auto opstr, auto args) {
  if (al_len(opstr) < int64_t{3}) {
    return nullptr;
  } else {
    const auto c0 = al_at_c<0>(opstr);
    const auto c2 = al_at_c<2>(opstr);
    if (c0 == int64_t{99}) {
      if (al_equal(opstr, "call.rt") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-sym"))) {
        return xa_air_opt_h_rt_proven_fact(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, args))));
      } else {
        return nullptr;
      }
    } else if (!(c0 == int64_t{104})) {
      return nullptr;
    } else if (c2 == int64_t{99}) {
      if (al_equal(opstr, "h.const")) {
        const auto a0 = al_nth(int64_t{0}, args);
        if (al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
          al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(a0)))) {
          return "fix";
        } else if (al_eq(xa_air_v_op_tag(a0), al_sym("imm-nil"))) {
          return al_list("tag", int64_t{7});
        } else if (al_eq(xa_air_v_op_tag(a0), al_sym("imm-t")) ||
          al_eq(xa_air_v_op_tag(a0), al_sym("imm-sym"))) {
          return al_list("kind", "symbol");
        } else {
          return nullptr;
        }
      } else if (al_equal(opstr, "h.cons")) {
        return al_list("kind", "pair");
      } else if (al_equal(opstr, "h.clo.new")) {
        return al_list("kind", "closure");
      } else if (al_equal(opstr, "h.check")) {
        return xa_air_opt_h_kind_to_fact(xa_air_v_op_arg1(al_nth(int64_t{0}, args)));
      } else {
        return nullptr;
      }
    } else if (c2 == int64_t{102}) {
      if (al_equal(opstr, "h.f64.box")) {
        return al_list("kind", "f64");
      } else if (al_equal(opstr, "h.fx.add") ||
        al_equal(opstr, "h.fx.sub") ||
        al_equal(opstr, "h.fx.mul") ||
        al_equal(opstr, "h.fx.div") ||
        al_equal(opstr, "h.fx.mod") ||
        al_equal(opstr, "h.fx.and") ||
        al_equal(opstr, "h.fx.or") ||
        al_equal(opstr, "h.fx.xor") ||
        al_equal(opstr, "h.fx.shl") ||
        al_equal(opstr, "h.fx.shr")) {
        return "fix";
      } else {
        return nullptr;
      }
    } else if (c2 == int64_t{109}) {
      if (al_equal(opstr, "h.map.put") || al_equal(opstr, "h.map.put.reuse")) {
        return al_list("kind", "map");
      } else {
        return nullptr;
      }
    } else if (c2 == int64_t{114}) {
      if (al_equal(opstr, "h.refine")) {
        return xa_air_v_op_arg1(al_nth(int64_t{1}, args));
      } else {
        return nullptr;
      }
    } else if (c2 == int64_t{115}) {
      if (al_equal(opstr, "h.str.cat")) {
        return al_list("kind", "string");
      } else if (al_equal(opstr, "h.str.len") || al_equal(opstr, "h.str.byte")) {
        return "fix";
      } else {
        return nullptr;
      }
    } else if (c2 == int64_t{118}) {
      if (al_equal(opstr, "h.vec.len")) {
        return "fix";
      } else if (al_equal(opstr, "h.vec.new") ||
        al_equal(opstr, "h.vec.set") ||
        al_equal(opstr, "h.vec.set.reuse")) {
        return al_list("kind", "vec");
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Builds the composite "var::kind" key used to remember dominating h.check outputs for copy reuse.
[[nodiscard]] AlVal xa_air_opt_h_chk_key(auto vn, auto kind) {
  return xa_cat3(vn, "::", kind);
}

/// Materializes a folded AIR-H b1 constant as (h.eq nil nil) for true or (h.eq nil t) for false.
[[nodiscard]] AlVal xa_air_opt_h_b1_fold_inst(auto dsts, auto src, auto attrs, auto truth_p) {
  const auto rhs = al_if(al_truthy(truth_p), [&]() { return al_list(al_list(al_sym("imm-nil")), al_list(al_sym("imm-nil"))); }, [&]() { return al_list(al_list(al_sym("imm-nil")), al_list(al_sym("imm-t"))); });
  return xa_air_mk_inst(dsts, "h.eq", rhs, nullptr, src, attrs);
}

/// Extracts a known 61-bit fixnum constant from an 'imm-i operand or the propagated constant-int map.
[[nodiscard]] AlVal xa_air_opt_h_op_int_const(auto opnd, auto cint_m) {
  if (!al_is_pair(opnd)) {
    return nullptr;
  } else if (al_eq(al_head(opnd), al_sym("imm-i"))) {
    const auto v = al_nth(int64_t{1}, opnd);
    if (al_is_int(v) && (!al_is_f64(v)) && al_truthy(xa_air_l_fixnum_fits(v))) {
      return al_cons(true, v);
    } else {
      return nullptr;
    }
  } else if (al_eq(al_head(opnd), al_sym("var"))) {
    return xa_air_opt_pmap_get(cint_m, al_nth(int64_t{1}, opnd));
  } else {
    return nullptr;
  }
}

/// Checks whether an operand is a constant integer in [-2^20, 2^20] for overflow-free shr1 addition proofs.
[[nodiscard]] AlVal xa_air_opt_h_op_small_const_p(auto opnd, auto cint_m) {
  const auto c = xa_air_opt_h_op_int_const(opnd, cint_m);
  return ((!al_is_null(c)) && (al_tail(c) >= int64_t{-1048576}) && (al_tail(c) <= int64_t{1048576}));
}

/// Checks whether a 'var operand is known to come from a fixnum right-shift by 1..60 bits.
[[nodiscard]] AlVal xa_air_opt_h_op_shr1_p(auto opnd, auto shr1_m) {
  return al_and(
    al_eq(xa_air_v_op_tag(opnd), al_sym("var")),
    [&]() -> AlVal {
      return xa_air_opt_pmap_has_p(shr1_m, xa_air_v_op_arg1(opnd));
    }
  );
}

/// Intersects two string-keyed maps, retaining only keys present in both with equal values.
[[nodiscard]] AlVal xa_air_opt_h_inter_sb_loop(auto keys, auto m1, auto m2, auto acc) {
  if (al_is_null(keys)) {
    return acc;
  } else {
    const auto k = al_head(keys);
    const auto h1 = xa_sb_get(k, m1);
    const auto h2 = xa_sb_get(k, m2);
    if ((!al_is_null(h1)) && (!al_is_null(h2)) && al_equal(al_tail(h1), al_tail(h2))) {
      return xa_air_opt_h_inter_sb_loop(al_tail(keys), m1, m2, al_put(acc, k, al_tail(h1)));
    } else {
      return xa_air_opt_h_inter_sb_loop(al_tail(keys), m1, m2, acc);
    }
  }
}

/// Intersects two metadata maps (cint-m or shr1-m) at a CFG join, bailing out above xa-air-opt-join-limit.
[[nodiscard]] AlVal xa_air_opt_h_inter_sb(auto m1, auto m2) {
  if ((al_len(m1) == int64_t{0}) ||
    (al_len(m2) == int64_t{0}) ||
    (al_len(m1) > xa_air_opt_join_limit()) ||
    (al_len(m2) > xa_air_opt_join_limit())) {
    return AlMap{};
  } else {
    return xa_air_opt_h_inter_sb_loop(al_map_keys(m1), m1, m2, AlMap{});
  }
}

/// Intersects (cint-m . shr1-m) fixnum-range metadata pairs across all reachable predecessors.
[[nodiscard]] AlVal xa_air_opt_h_inter_preds_meta(auto rpreds, auto exits, auto cur) {
  if (al_is_null(rpreds)) {
    return cur;
  } else {
    const auto pm = xa_air_opt_h_exit_field(exits, al_head(rpreds), int64_t{2});
    if (al_is_null(pm)) {
      return al_cons(xa_air_opt_pmap_empty(), xa_air_opt_pmap_empty());
    } else {
      return xa_air_opt_h_inter_preds_meta(
        al_tail(rpreds),
        exits,
        al_cons(xa_air_opt_pmap_inter(al_head(cur), al_head(pm)), xa_air_opt_pmap_inter(al_tail(cur), al_tail(pm)))
      );
    }
  }
}

/// Drops a redundant variable check by redirecting its uses to the first dominating checked value, if any.
// local
[[nodiscard]] AlVal xa_air_opt_h_facts_check_subst(auto subst, auto chk_m, auto d0, auto x_op, auto kind) {
  const auto xnm = xa_air_v_op_arg1(x_op);
  const auto chkh = xa_air_opt_fmap_get(chk_m, xa_air_opt_h_chk_key(xnm, kind));
  const auto rep = al_if(al_is_null(chkh), [&]() { return xnm; }, [&]() { return al_head(chkh); });
  return al_put(subst, d0, al_list(al_sym("var"), rep));
}

/// For a retained check, learns the source's kind and propagates non-nil evidence to its pair ancestors.
// local
[[nodiscard]] AlVal xa_air_opt_h_facts_check_source(auto xvar, auto kf, auto carcdr_m, auto fm) {
  if (al_is_str(xvar) && (!al_is_null(kf))) {
    const auto fm2a = xa_air_opt_fmap_add(fm, xvar, kf);
    if (al_truthy(xa_air_opt_h_facts_non_nil_p(al_list(kf)))) {
      return xa_air_opt_h_add_carcdr_parents(xvar, carcdr_m, fm2a, int64_t{0});
    } else {
      return fm2a;
    }
  } else {
    return fm;
  }
}

/// Infers an opcode's result fact, including fixnum add/sub when the range evidence rules out overflow.
// local
[[nodiscard]] AlVal xa_air_opt_h_facts_result(auto single_dst, auto opstr, auto args, auto cint_m, auto shr1_m) {
  const auto pf0 = al_if(al_truthy(single_dst), [&]() { return xa_air_opt_h_def_proven_fact(opstr, args); }, [&]() { return nullptr; });
  if (al_is_null(pf0) &&
    al_truthy(single_dst) &&
    (al_equal(opstr, "h.add") || al_equal(opstr, "h.sub")) &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args))) {
    const auto a0 = al_nth(int64_t{0}, args);
    const auto a1 = al_nth(int64_t{1}, args);
    if ((al_truthy(xa_air_opt_h_op_small_const_p(a0, cint_m)) &&
        al_truthy(xa_air_opt_h_op_shr1_p(a1, shr1_m))) ||
      (al_truthy(xa_air_opt_h_op_small_const_p(a1, cint_m)) &&
        al_truthy(xa_air_opt_h_op_shr1_p(a0, shr1_m)))) {
      return "fix";
    } else {
      return nullptr;
    }
  } else {
    return pf0;
  }
}

/// Extends the fact map with result and successful-consumer evidence, then copies source facts through h.refine.
// local
[[nodiscard]] AlVal xa_air_opt_h_facts_def_map(auto opstr, auto d0, auto args, auto nfacts, auto post_fact, auto carcdr_m, auto fm) {
  const auto fm1 = al_if(al_is_str(d0), [&]() { return xa_air_opt_fmap_add_list(fm, d0, nfacts); }, [&]() { return fm; });
  const auto fm1p = [&]() -> AlVal {
    if (al_is_null(post_fact)) {
      return fm1;
    } else {
      const auto v = al_head(post_fact);
      const auto k = al_tail(post_fact);
      const auto f = xa_air_opt_fmap_add(fm1, v, al_list("kind", k));
      if (al_equal(k, "pair")) {
        return xa_air_opt_h_add_carcdr_parents(v, carcdr_m, f, int64_t{0});
      } else {
        return f;
      }
    }
  }();
  if (al_equal(opstr, "h.refine") &&
    al_is_str(d0) &&
    al_is_pair(args) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
    return xa_air_opt_fmap_add_list(
      fm1p,
      d0,
      xa_air_opt_fmap_get(fm1p, xa_air_v_op_arg1(al_head(args)))
    );
  } else {
    return fm1p;
  }
}

/// Tracks pair ancestry through selectors and refinements, discarding it when the arena exits.
// local
[[nodiscard]] AlVal xa_air_opt_h_facts_carcdr_map(auto is_aexit, auto single_dst, auto opstr, auto d0, auto args, auto carcdr_m) {
  if (al_truthy(is_aexit)) {
    return AlMap{};
  } else if (al_truthy(single_dst) &&
    al_is_str(d0) &&
    (al_equal(opstr, "h.car") || al_equal(opstr, "h.cdr")) &&
    al_is_pair(args) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var"))) {
    return al_put(carcdr_m, d0, xa_air_v_op_arg1(al_nth(int64_t{0}, args)));
  } else if (al_truthy(single_dst) &&
    al_is_str(d0) &&
    al_equal(opstr, "h.refine") &&
    al_is_pair(args) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
    const auto p = al_get(carcdr_m, xa_air_v_op_arg1(al_head(args)));
    if (al_is_null(p)) {
      return carcdr_m;
    } else {
      return al_put(carcdr_m, d0, p);
    }
  } else {
    return carcdr_m;
  }
}

/// Remembers fixnum constants for later arithmetic range proofs.
// local
[[nodiscard]] AlVal xa_air_opt_h_facts_cint_map(auto opstr, auto d0, auto args, auto cint_m) {
  if (al_is_str(d0) && al_equal(opstr, "h.const") && al_is_pair(args)) {
    const auto c0 = xa_air_opt_h_op_int_const(al_nth(int64_t{0}, args), cint_m);
    if (al_is_null(c0)) {
      return cint_m;
    } else {
      return xa_air_opt_pmap_put(cint_m, d0, al_tail(c0));
    }
  } else {
    return cint_m;
  }
}

/// Remembers right shifts that bound the result's magnitude, preserving the bound through h.refine.
// local
[[nodiscard]] AlVal xa_air_opt_h_facts_shr1_map(auto opstr, auto d0, auto args, auto cint_m, auto shr1_m) {
  if (al_is_str(d0) &&
    al_equal(opstr, "h.fx.shr") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args))) {
    const auto sh = xa_air_opt_h_op_int_const(al_nth(int64_t{1}, args), cint_m);
    if ((!al_is_null(sh)) && (al_tail(sh) >= int64_t{1}) && (al_tail(sh) <= int64_t{60})) {
      return xa_air_opt_pmap_put(shr1_m, d0, true);
    } else {
      return shr1_m;
    }
  } else if (al_equal(opstr, "h.refine") &&
    al_is_str(d0) &&
    al_is_pair(args) &&
    al_truthy(xa_air_opt_h_op_shr1_p(al_head(args), shr1_m))) {
    return xa_air_opt_pmap_put(shr1_m, d0, true);
  } else {
    return shr1_m;
  }
}

/// Propagates intra-block facts and substitutions, recording predicate evidence for CFG edges.
/// Carries the pre-catch snapshot and preserves the original instruction vector until an edit.
// local
[[nodiscard]] AlVal xa_air_opt_h_facts_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto fm, auto chk_m, auto cond_m, auto carcdr_m, auto cint_m, auto shr1_m, auto subst, auto pre_fm, auto pre_chk, auto has_ce, auto acc, auto chg, auto mv_m) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }),
      fm,
      chk_m,
      cond_m,
      cint_m,
      shr1_m,
      subst,
      chg,
      pre_fm,
      pre_chk,
      has_ce,
      carcdr_m
    );
  } else {
    const auto orig = al_vec_ref(insts, i);
    const auto ins0 = al_if((al_len(subst) == int64_t{0}), [&]() { return orig; }, [&]() { return xa_air_opt_subst_inst(orig, subst); });
    const auto sub_chg = (!(al_eq(ins0, orig)));
    const auto dsts = xa_air_inst_dsts(ins0);
    const auto op = xa_air_inst_op(ins0);
    const auto args = xa_air_inst_args(ins0);
    const auto facts0 = xa_air_inst_facts(ins0);
    const auto isrc = xa_air_inst_src(ins0);
    const auto attrs = xa_air_inst_attrs(ins0);
    const auto opstr = al_if(al_is_str(op), [&]() { return op; }, [&]() { return al_str(op); });
    const auto d0 = al_if(al_is_pair(dsts), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    const auto is_ce = (al_is_null(has_ce) && al_equal(opstr, "h.catch.enter"));
    const auto npre_fm = al_if(al_truthy(is_ce), [&]() { return fm; }, [&]() { return pre_fm; });
    const auto npre_chk = al_if(al_truthy(is_ce), [&]() { return chk_m; }, [&]() { return pre_chk; });
    const auto nhas_ce = al_or(has_ce, [&]() -> AlVal { return is_ce; });
    const auto class_ = xa_air_opt_h_facts_inst_class(opstr, dsts, args, cond_m);
    if (al_eq(class_, al_sym("check"))) {
      const auto kind = xa_air_v_op_arg1(al_nth(int64_t{0}, args));
      const auto x_op = al_nth(int64_t{1}, args);
      const auto xf = xa_air_opt_h_op_facts(x_op, fm);
      const auto can_elide = al_and(
        xa_air_opt_h_facts_satisfy_p(xf, kind),
        [&]() -> AlVal {
          return (!(al_truthy(xa_air_opt_tags_has_p(facts0, "unique"))));
        }
      );
      if (al_truthy(can_elide)) {
        if (al_eq(xa_air_v_op_tag(x_op), al_sym("var"))) {
          const auto nsubst = xa_air_opt_h_facts_check_subst(subst, chk_m, d0, x_op, kind);
          return xa_air_opt_h_facts_insts(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            fm,
            chk_m,
            cond_m,
            carcdr_m,
            cint_m,
            shr1_m,
            nsubst,
            npre_fm,
            npre_chk,
            nhas_ce,
            al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); }),
            true,
            mv_m
          );
        } else {
          const auto kf = xa_air_opt_h_kind_to_fact(kind);
          const auto nfacts = al_if(al_is_null(kf), [&]() { return facts0; }, [&]() { return xa_air_opt_facts_add(facts0, kf); });
          const auto nins = xa_air_mk_inst(dsts, "h.const", al_list(x_op), nfacts, isrc, attrs);
          const auto nfm = xa_air_opt_fmap_add_list(fm, d0, nfacts);
          return xa_air_opt_h_facts_insts(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            nfm,
            chk_m,
            cond_m,
            carcdr_m,
            cint_m,
            shr1_m,
            subst,
            npre_fm,
            npre_chk,
            nhas_ce,
            xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
            true,
            mv_m
          );
        }
      } else {
        const auto kf = xa_air_opt_h_kind_to_fact(kind);
        const auto nfacts = al_if(al_is_null(kf), [&]() { return facts0; }, [&]() { return xa_air_opt_facts_add(facts0, kf); });
        const auto fchg = (!(al_equal(nfacts, facts0)));
        const auto nins = al_if(al_truthy(fchg), [&]() { return xa_air_mk_inst(dsts, op, args, nfacts, isrc, attrs); }, [&]() { return ins0; });
        const auto fm1 = xa_air_opt_fmap_add_list(fm, d0, nfacts);
        const auto xvar = al_if(al_eq(xa_air_v_op_tag(x_op), al_sym("var")), [&]() { return xa_air_v_op_arg1(x_op); }, [&]() { return nullptr; });
        const auto fm2 = xa_air_opt_h_facts_check_source(xvar, kf, carcdr_m, fm1);
        const auto nchk = al_if(al_is_str(xvar), [&]() { return xa_air_opt_fmap_put_once(chk_m, xa_air_opt_h_chk_key(xvar, kind), al_list(d0)); }, [&]() { return chk_m; });
        return xa_air_opt_h_facts_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          fm2,
          nchk,
          cond_m,
          carcdr_m,
          cint_m,
          shr1_m,
          subst,
          npre_fm,
          npre_chk,
          nhas_ce,
          xa_air_opt_l_sr_acc(
            insts,
            i,
            nins,
            acc,
            chg,
            al_or(sub_chg, [&]() -> AlVal { return fchg; })
          ),
          al_or(chg, [&]() -> AlVal { return al_or(sub_chg, [&]() -> AlVal { return fchg; }); }),
          mv_m
        );
      }
    } else if (al_truthy(class_)) {
      const auto spec = xa_air_opt_h_facts_test_spec(class_, opstr, args, cond_m);
      const auto kind = al_tail(spec);
      const auto x_op = al_head(spec);
      const auto xf = xa_air_opt_h_op_facts(x_op, fm);
      const auto truth = xa_air_opt_h_facts_test_truth(class_, xf, kind);
      if (al_eq(truth, al_sym("unknown"))) {
        const auto ncond = xa_air_opt_h_facts_test_source(class_, cond_m, d0, x_op, kind);
        return xa_air_opt_h_facts_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          fm,
          chk_m,
          ncond,
          carcdr_m,
          cint_m,
          shr1_m,
          subst,
          npre_fm,
          npre_chk,
          nhas_ce,
          xa_air_opt_l_sr_acc(insts, i, ins0, acc, chg, sub_chg),
          al_or(chg, [&]() -> AlVal { return sub_chg; }),
          mv_m
        );
      } else {
        const auto nins = xa_air_opt_h_b1_fold_inst(dsts, isrc, attrs, truth);
        return xa_air_opt_h_facts_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          fm,
          chk_m,
          al_put(cond_m, d0, al_list(al_sym("k"), truth)),
          carcdr_m,
          cint_m,
          shr1_m,
          subst,
          npre_fm,
          npre_chk,
          nhas_ce,
          xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
          true,
          mv_m
        );
      }
    } else {
      const auto single_dst = (al_is_pair(dsts) && al_is_null(al_tail(dsts)));
      const auto pf = xa_air_opt_h_facts_result(single_dst, opstr, args, cint_m, shr1_m);
      const auto nfacts = al_if(al_is_null(pf), [&]() { return facts0; }, [&]() { return xa_air_opt_facts_add(facts0, pf); });
      const auto er = xa_air_opt_h_enrich_consumer(opstr, args, attrs, fm);
      const auto nattrs = al_if(al_is_null(er), [&]() { return attrs; }, [&]() { return al_head(er); });
      const auto post_fact = al_tail(er);
      const auto fchg = ((!(al_equal(nfacts, facts0))) || (!(al_equal(nattrs, attrs))));
      const auto nins = al_if(al_truthy(fchg), [&]() { return xa_air_mk_inst(dsts, op, args, nfacts, isrc, nattrs); }, [&]() { return ins0; });
      const auto nfm = xa_air_opt_h_mv_seed_fm(
        opstr,
        dsts,
        args,
        nattrs,
        mv_m,
        xa_air_opt_h_facts_def_map(opstr, d0, args, nfacts, post_fact, carcdr_m, fm)
      );
      const auto is_aexit = al_equal(opstr, "h.arena.exit");
      const auto nchk = al_if(al_truthy(is_aexit), [&]() { return xa_air_opt_fmap_empty(); }, [&]() { return chk_m; });
      const auto npre_chk2 = al_if((al_truthy(is_aexit) && al_truthy(nhas_ce)), [&]() { return xa_air_opt_fmap_empty(); }, [&]() { return npre_chk; });
      const auto ncarcdr = xa_air_opt_h_facts_carcdr_map(is_aexit, single_dst, opstr, d0, args, carcdr_m);
      const auto ncint = xa_air_opt_h_facts_cint_map(opstr, d0, args, cint_m);
      const auto nshr1 = xa_air_opt_h_facts_shr1_map(opstr, d0, args, cint_m, shr1_m);
      return xa_air_opt_h_facts_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        nfm,
        nchk,
        xa_air_opt_h_note_cond_src(cond_m, opstr, d0, args),
        ncarcdr,
        ncint,
        nshr1,
        subst,
        npre_fm,
        npre_chk2,
        nhas_ce,
        xa_air_opt_l_sr_acc(
          insts,
          i,
          nins,
          acc,
          chg,
          al_or(sub_chg, [&]() -> AlVal { return fchg; })
        ),
        al_or(chg, [&]() -> AlVal { return al_or(sub_chg, [&]() -> AlVal { return fchg; }); }),
        mv_m
      );
    }
  }
}

/// Checks whether an AIR-H opcode consumes two fixnum-fast-path operands (for k0/k1 fixnum attribute hints).
[[nodiscard]] AlVal xa_air_opt_h_fix2_op_p(auto opstr) {
  if ((al_len(opstr) < int64_t{3}) || (!(al_at_c<0>(opstr) == int64_t{104}))) {
    return nullptr;
  } else {
    const auto c2 = al_at_c<2>(opstr);
    if (c2 == int64_t{102}) {
      return (al_equal(opstr, "h.fx.add") ||
        al_equal(opstr, "h.fx.sub") ||
        al_equal(opstr, "h.fx.mul") ||
        al_equal(opstr, "h.fx.div") ||
        al_equal(opstr, "h.fx.mod") ||
        al_equal(opstr, "h.fx.and") ||
        al_equal(opstr, "h.fx.or") ||
        al_equal(opstr, "h.fx.xor") ||
        al_equal(opstr, "h.fx.shl") ||
        al_equal(opstr, "h.fx.shr") ||
        al_equal(opstr, "h.fx.eq") ||
        al_equal(opstr, "h.fx.lt") ||
        al_equal(opstr, "h.fx.le") ||
        al_equal(opstr, "h.fx.gt") ||
        al_equal(opstr, "h.fx.ge"));
    } else if (c2 == int64_t{97}) {
      return al_equal(opstr, "h.add");
    } else if (c2 == int64_t{100}) {
      return al_equal(opstr, "h.div");
    } else if (c2 == int64_t{103}) {
      return (al_equal(opstr, "h.gt") || al_equal(opstr, "h.ge"));
    } else if (c2 == int64_t{108}) {
      return (al_equal(opstr, "h.lt") || al_equal(opstr, "h.le"));
    } else if (c2 == int64_t{109}) {
      return (al_equal(opstr, "h.mul") || al_equal(opstr, "h.mod"));
    } else if (c2 == int64_t{110}) {
      return al_equal(opstr, "h.num.eq");
    } else if (c2 == int64_t{115}) {
      return al_equal(opstr, "h.sub");
    } else {
      return nullptr;
    }
  }
}

/// Attaches flow-sensitive operand-kind attributes (`k0`/`k1`/`k2`/`non-nil`) from `fm` onto H-level
/// consumer instructions so H-to-L lowering elides redundant tag checks; returns `(attrs . (var . kind))`,
/// or nil to keep the existing attributes. The optional fact holds only after normal completion.
[[nodiscard]] AlVal xa_air_opt_h_enrich_consumer(auto opstr, auto args, auto attrs, auto fm) {
  if (al_is_null(args) || (al_len(opstr) < int64_t{3})) {
    return nullptr;
  } else {
    const auto c0 = al_at_c<0>(opstr);
    const auto c2 = al_at_c<2>(opstr);
    if (c0 == int64_t{99}) {
      if (al_equal(opstr, "call.rt") &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-sym")) &&
        al_is_pair(al_tail(args))) {
        const auto rtn = al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, args)));
        if (al_equal(rtn, "rt_b_len") || al_equal(rtn, "rt_b_at")) {
          const auto f1 = xa_air_opt_h_op_facts(al_nth(int64_t{1}, args), fm);
          const auto a1 = [&]() -> AlVal {
            if (al_truthy(xa_air_opt_h_facts_satisfy_p(f1, "string"))) {
              return xa_air_opt_attrs_set(attrs, "k1", "string");
            } else if (al_truthy(xa_air_opt_h_facts_satisfy_p(f1, "vec"))) {
              return xa_air_opt_attrs_set(attrs, "k1", "vec");
            } else {
              return attrs;
            }
          }();
          const auto a2 = [&]() -> AlVal {
            if (al_equal(rtn, "rt_b_at") &&
              al_is_pair(al_tail(al_tail(args))) &&
              al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(int64_t{2}, args), fm), "fix"))) {
              return xa_air_opt_attrs_set(a1, "k2", "fix");
            } else {
              return a1;
            }
          }();
          return al_cons(a2, nullptr);
        } else if (al_equal(rtn, "rt_b_f64") ||
          al_equal(rtn, "rt_b_f64_i64") ||
          al_equal(rtn, "rt_b_f64_to_str")) {
          if (al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(int64_t{1}, args), fm), "fix"))) {
            return al_cons(xa_air_opt_attrs_set(attrs, "k1", "fix"), nullptr);
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else if (!(c0 == int64_t{104})) {
      return nullptr;
    } else if (c2 == int64_t{99}) {
      if (al_equal(opstr, "h.car") || al_equal(opstr, "h.cdr")) {
        const auto a0 = al_head(args);
        const auto f0 = xa_air_opt_h_op_facts(a0, fm);
        const auto v = al_if(al_eq(xa_air_v_op_tag(a0), al_sym("var")), [&]() { return xa_air_v_op_arg1(a0); }, [&]() { return nullptr; });
        if (al_truthy(xa_air_opt_h_facts_satisfy_p(f0, "pair")) ||
          (al_truthy(xa_air_opt_h_facts_satisfy_p(f0, "list")) &&
            al_truthy(xa_air_opt_h_facts_non_nil_p(f0)))) {
          return al_cons(xa_air_opt_attrs_set(attrs, "k0", "pair"), nullptr);
        } else if (al_truthy(xa_air_opt_h_facts_non_nil_p(f0))) {
          return al_cons(xa_air_opt_attrs_set(attrs, "non-nil", true), al_if(al_is_null(v), [&]() { return nullptr; }, [&]() { return al_cons(v, "pair"); }));
        } else if (al_truthy(xa_air_opt_h_facts_satisfy_p(f0, "list"))) {
          return al_cons(xa_air_opt_attrs_set(attrs, "k0", "list"), nullptr);
        } else {
          if (al_is_null(v)) {
            return nullptr;
          } else {
            return al_cons(attrs, al_cons(v, "list"));
          }
        }
      } else {
        return nullptr;
      }
    } else if (c2 == int64_t{118}) {
      if (al_equal(opstr, "h.vec.len")) {
        if (al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(int64_t{0}, args), fm), "vec"))) {
          return al_cons(xa_air_opt_attrs_set(attrs, "k0", "vec"), nullptr);
        } else {
          return nullptr;
        }
      } else if (al_equal(opstr, "h.vec.ref") && al_is_pair(al_tail(args))) {
        const auto a1 = al_if(al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(int64_t{0}, args), fm), "vec")), [&]() { return xa_air_opt_attrs_set(attrs, "k0", "vec"); }, [&]() { return attrs; });
        const auto a2 = al_if(al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(int64_t{1}, args), fm), "fix")), [&]() { return xa_air_opt_attrs_set(a1, "k1", "fix"); }, [&]() { return a1; });
        return al_cons(a2, nullptr);
      } else {
        return nullptr;
      }
    } else if (c2 == int64_t{115}) {
      if (al_equal(opstr, "h.str.len")) {
        if (al_truthy(xa_air_opt_h_facts_satisfy_p(
          xa_air_opt_h_op_facts(al_nth(int64_t{0}, args), fm),
          "string"
        ))) {
          return al_cons(xa_air_opt_attrs_set(attrs, "k0", "string"), nullptr);
        } else {
          return nullptr;
        }
      } else if (al_equal(opstr, "h.str.byte") && al_is_pair(al_tail(args))) {
        const auto a1 = [&]() -> AlVal {
          if (al_truthy(xa_air_opt_h_facts_satisfy_p(
            xa_air_opt_h_op_facts(al_nth(int64_t{0}, args), fm),
            "string"
          ))) {
            return xa_air_opt_attrs_set(attrs, "k0", "string");
          } else {
            return attrs;
          }
        }();
        const auto a2 = al_if(al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(int64_t{1}, args), fm), "fix")), [&]() { return xa_air_opt_attrs_set(a1, "k1", "fix"); }, [&]() { return a1; });
        return al_cons(a2, nullptr);
      } else if (al_equal(opstr, "h.sub") && al_is_pair(al_tail(args))) {
        const auto a1 = al_if(al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(int64_t{0}, args), fm), "fix")), [&]() { return xa_air_opt_attrs_set(attrs, "k0", "fix"); }, [&]() { return attrs; });
        const auto a2 = al_if(al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(int64_t{1}, args), fm), "fix")), [&]() { return xa_air_opt_attrs_set(a1, "k1", "fix"); }, [&]() { return a1; });
        return al_cons(a2, nullptr);
      } else {
        return nullptr;
      }
    } else if (c2 == int64_t{109}) {
      if (al_equal(opstr, "h.map.get") && al_is_pair(al_tail(args))) {
        const auto a1 = al_if(al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(int64_t{0}, args), fm), "map")), [&]() { return xa_air_opt_attrs_set(attrs, "k0", "map"); }, [&]() { return attrs; });
        const auto a2 = [&]() -> AlVal {
          if (al_truthy(xa_air_opt_h_facts_satisfy_p(
            xa_air_opt_h_op_facts(al_nth(int64_t{1}, args), fm),
            "symbol"
          ))) {
            return xa_air_opt_attrs_set(a1, "k1", "symbol");
          } else {
            return a1;
          }
        }();
        return al_cons(a2, nullptr);
      } else if ((al_equal(opstr, "h.mul") || al_equal(opstr, "h.mod")) && al_is_pair(al_tail(args))) {
        const auto a1 = al_if(al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(int64_t{0}, args), fm), "fix")), [&]() { return xa_air_opt_attrs_set(attrs, "k0", "fix"); }, [&]() { return attrs; });
        const auto a2 = al_if(al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(int64_t{1}, args), fm), "fix")), [&]() { return xa_air_opt_attrs_set(a1, "k1", "fix"); }, [&]() { return a1; });
        return al_cons(a2, nullptr);
      } else {
        return nullptr;
      }
    } else if ((c2 == int64_t{102}) && al_equal(opstr, "h.f64.unbox")) {
      if (al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(int64_t{0}, args), fm), "f64"))) {
        return al_cons(xa_air_opt_attrs_set(attrs, "k0", "f64"), nullptr);
      } else {
        return nullptr;
      }
    } else if (al_is_pair(al_tail(args)) && al_truthy(xa_air_opt_h_fix2_op_p(opstr))) {
      const auto a1 = al_if(al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(int64_t{0}, args), fm), "fix")), [&]() { return xa_air_opt_attrs_set(attrs, "k0", "fix"); }, [&]() { return attrs; });
      const auto a2 = al_if(al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(int64_t{1}, args), fm), "fix")), [&]() { return xa_air_opt_attrs_set(a1, "k1", "fix"); }, [&]() { return a1; });
      return al_cons(a2, nullptr);
    } else {
      return nullptr;
    }
  }
}

/// Filters an internal fact list down to verifier-legal AIR facts (`"fix"` and `(kind K)`), dropping internal markers.
[[nodiscard]] AlVal xa_air_opt_h_filter_ir_facts(auto flist, auto acc) {
  if (al_is_null(flist)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(flist);
    if (al_equal(f, "fix") ||
      (al_is_pair(f) &&
        al_equal(al_head(f), "kind") &&
        al_is_pair(al_tail(f)) &&
        al_is_str(al_nth(int64_t{1}, f)) &&
        (!(al_is_null(xa_air_kind_info(al_nth(int64_t{1}, f))))))) {
      return xa_air_opt_h_filter_ir_facts(al_tail(flist), al_cons(f, acc));
    } else {
      return xa_air_opt_h_filter_ir_facts(al_tail(flist), acc);
    }
  }
}

/// Merges converged IR-valid facts from `pm` onto a block's formal parameter specs; returns `(new-params . changed)`.
[[nodiscard]] AlVal xa_air_opt_h_attach_param_facts(auto bparams, auto pm, auto acc, auto chg) {
  if (al_is_null(bparams)) {
    return al_cons(al_reverse(acc), chg);
  } else {
    const auto p = al_head(bparams);
    const auto nm = xa_air_v_param_name(p);
    const auto ty = xa_air_v_param_type(p);
    const auto pf0 = xa_air_v_param_facts(p);
    const auto add0 = al_get(pm, nm);
    const auto add = al_if(al_is_null(add0), [&]() { return nullptr; }, [&]() { return xa_air_opt_h_filter_ir_facts(add0, nullptr); });
    const auto pf1 = al_if(al_is_null(add), [&]() { return pf0; }, [&]() { return xa_air_opt_facts_merge(pf0, add); });
    const auto pchg = (!(al_equal(pf1, pf0)));
    return xa_air_opt_h_attach_param_facts(
      al_tail(bparams),
      pm,
      al_cons(al_if(al_truthy(pchg), [&]() { return al_list(nm, ty, pf1); }, [&]() { return p; }), acc),
      al_or(chg, [&]() -> AlVal { return pchg; })
    );
  }
}

/// Checks whether any reachable predecessor of block `b` has RPO rank >= `b`'s rank (indicating a back-edge).
[[nodiscard]] AlVal xa_air_opt_h_has_backedge_p(auto preds, auto brank, auto rpo_num) {
  if (al_is_null(preds)) {
    return nullptr;
  } else {
    const auto pr = xa_air_opt_rn_get(rpo_num, al_head(preds));
    if ((!al_is_null(pr)) && (pr >= brank)) {
      return true;
    } else {
      return xa_air_opt_h_has_backedge_p(al_tail(preds), brank, rpo_num);
    }
  }
}

/// Collects all non-entry, non-handler loop headers that carry block parameters eligible for fact fixpoint.
[[nodiscard]] AlVal xa_air_opt_h_find_lh_bparams(auto rpo, auto blocks, auto preds_m, auto in_edges_m, auto rpo_num, auto acc) {
  if (al_is_null(rpo)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    if ((!(b == int64_t{0})) &&
      al_is_pair(xa_air_blk_params(blk)) &&
      (!(al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler")))) &&
      (!(al_truthy(xa_air_opt_h_has_handler_in_edge_p(al_get(in_edges_m, b))))) &&
      al_truthy(xa_air_opt_h_has_backedge_p(al_get(preds_m, b), xa_air_opt_rn_get(rpo_num, b), rpo_num))) {
      return xa_air_opt_h_find_lh_bparams(
        al_tail(rpo),
        blocks,
        preds_m,
        in_edges_m,
        rpo_num,
        al_cons(b, acc)
      );
    } else {
      return xa_air_opt_h_find_lh_bparams(al_tail(rpo), blocks, preds_m, in_edges_m, rpo_num, acc);
    }
  }
}

/// Fast fact-only instruction scan (no IR mutation) used inside the loop-header parameter fact fixpoint.
[[nodiscard]] AlVal xa_air_opt_h_lh_scan_insts(auto insts, auto i, auto n, auto fm, auto cond_m, auto carcdr_m, auto pre_fm, auto has_ce, auto mv_m) {
  if (i >= n) {
    return al_list(fm, cond_m, pre_fm, has_ce, carcdr_m);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_inst_op(ins);
    const auto opstr = al_if(al_is_str(op), [&]() { return op; }, [&]() { return al_str(op); });
    const auto dsts = xa_air_inst_dsts(ins);
    const auto args = xa_air_inst_args(ins);
    const auto facts0 = xa_air_inst_facts(ins);
    const auto d0 = al_if(al_is_pair(dsts), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    const auto is_ce = (al_is_null(has_ce) && al_equal(opstr, "h.catch.enter"));
    const auto npre = al_if(al_truthy(is_ce), [&]() { return fm; }, [&]() { return pre_fm; });
    const auto nce = al_or(has_ce, [&]() -> AlVal { return is_ce; });
    if (al_equal(opstr, "h.check") &&
      al_is_pair(dsts) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      const auto kf = xa_air_opt_h_kind_to_fact(xa_air_v_op_arg1(al_nth(int64_t{0}, args)));
      const auto nf = al_if(al_is_null(kf), [&]() { return facts0; }, [&]() { return xa_air_opt_facts_add(facts0, kf); });
      const auto fm1 = xa_air_opt_fmap_add_list(fm, d0, nf);
      const auto xop = al_nth(int64_t{1}, args);
      const auto fm2 = [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(xop), al_sym("var")) && (!al_is_null(kf))) {
          const auto xv = xa_air_v_op_arg1(xop);
          const auto fm2a = xa_air_opt_fmap_add(fm1, xv, kf);
          if (al_truthy(xa_air_opt_h_facts_non_nil_p(al_list(kf)))) {
            return xa_air_opt_h_add_carcdr_parents(xv, carcdr_m, fm2a, int64_t{0});
          } else {
            return fm2a;
          }
        } else {
          return fm1;
        }
      }();
      return xa_air_opt_h_lh_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        fm2,
        cond_m,
        carcdr_m,
        npre,
        nce,
        mv_m
      );
    } else if (al_equal(opstr, "h.is") &&
      al_is_pair(dsts) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      const auto xop = al_nth(int64_t{1}, args);
      const auto nc = al_if(al_eq(xa_air_v_op_tag(xop), al_sym("var")), [&]() { return al_put(cond_m, d0, al_list(al_sym("is"), xa_air_v_op_arg1(al_nth(int64_t{0}, args)), xa_air_v_op_arg1(xop))); }, [&]() { return cond_m; });
      return xa_air_opt_h_lh_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        fm,
        nc,
        carcdr_m,
        npre,
        nce,
        mv_m
      );
    } else if (al_equal(opstr, "h.null?") && al_is_pair(dsts) && al_is_pair(args)) {
      const auto xop = al_nth(int64_t{0}, args);
      const auto nc = al_if(al_eq(xa_air_v_op_tag(xop), al_sym("var")), [&]() { return al_put(cond_m, d0, al_list(al_sym("null"), xa_air_v_op_arg1(xop))); }, [&]() { return cond_m; });
      return xa_air_opt_h_lh_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        fm,
        nc,
        carcdr_m,
        npre,
        nce,
        mv_m
      );
    } else {
      const auto single_dst = (al_is_pair(dsts) && al_is_null(al_tail(dsts)));
      const auto pf = al_if(al_truthy(single_dst), [&]() { return xa_air_opt_h_def_proven_fact(opstr, args); }, [&]() { return nullptr; });
      const auto nf = al_if(al_is_null(pf), [&]() { return facts0; }, [&]() { return xa_air_opt_facts_add(facts0, pf); });
      const auto fm1 = xa_air_opt_h_mv_seed_fm(
        opstr,
        dsts,
        args,
        xa_air_inst_attrs(ins),
        mv_m,
        al_if(al_is_str(d0), [&]() { return xa_air_opt_fmap_add_list(fm, d0, nf); }, [&]() { return fm; })
      );
      const auto fm2 = [&]() -> AlVal {
        if (al_equal(opstr, "h.refine") &&
          al_is_str(d0) &&
          al_is_pair(args) &&
          al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
          return xa_air_opt_fmap_add_list(
            fm1,
            d0,
            xa_air_opt_fmap_get(fm1, xa_air_v_op_arg1(al_head(args)))
          );
        } else {
          return fm1;
        }
      }();
      const auto fm3 = [&]() -> AlVal {
        if ((al_equal(opstr, "h.car") || al_equal(opstr, "h.cdr")) &&
          al_is_pair(args) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
          al_truthy(xa_air_opt_h_facts_non_nil_p(xa_air_opt_h_op_facts(al_nth(int64_t{0}, args), fm2)))) {
          const auto xv = xa_air_v_op_arg1(al_nth(int64_t{0}, args));
          return xa_air_opt_h_add_carcdr_parents(
            xv,
            carcdr_m,
            xa_air_opt_fmap_add(fm2, xv, al_list("kind", "pair")),
            int64_t{0}
          );
        } else {
          return fm2;
        }
      }();
      const auto ncarcdr = [&]() -> AlVal {
        if (al_truthy(single_dst) &&
          al_is_str(d0) &&
          (al_equal(opstr, "h.car") || al_equal(opstr, "h.cdr")) &&
          al_is_pair(args) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var"))) {
          return al_put(carcdr_m, d0, xa_air_v_op_arg1(al_nth(int64_t{0}, args)));
        } else if (al_truthy(single_dst) &&
          al_is_str(d0) &&
          al_equal(opstr, "h.refine") &&
          al_is_pair(args) &&
          al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
          const auto p = al_get(carcdr_m, xa_air_v_op_arg1(al_head(args)));
          if (al_is_null(p)) {
            return carcdr_m;
          } else {
            return al_put(carcdr_m, d0, p);
          }
        } else {
          return carcdr_m;
        }
      }();
      return xa_air_opt_h_lh_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        fm3,
        xa_air_opt_h_note_cond_src(cond_m, opstr, d0, args),
        ncarcdr,
        npre,
        nce,
        mv_m
      );
    }
  }
}

/// Single RPO pass of the loop-header fact-only fixpoint computing block exit fact maps.
[[nodiscard]] AlVal xa_air_opt_h_lh_scan_rpo(auto rpo, auto blocks, auto preds_m, auto in_edges_m, auto rpo_num, auto idom, auto lh_pfacts, auto exit_m, auto cond_m, auto carcdr_m, auto mv_m) {
  if (al_is_null(rpo)) {
    return exit_m;
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto bname = xa_air_blk_name(blk);
    const auto bparams = xa_air_blk_params(blk);
    const auto insts = xa_air_blk_insts(blk);
    const auto in_edges = al_get(in_edges_m, b);
    const auto is_handler = al_or(
      xa_air_opt_h_has_handler_in_edge_p(in_edges),
      [&]() -> AlVal {
        return xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler");
      }
    );
    const auto rpreds = al_if(((b == int64_t{0}) || al_truthy(is_handler)), [&]() { return nullptr; }, [&]() { return xa_air_opt_h_rpreds(al_get(preds_m, b), rpo_num); });
    const auto all_done = al_if(al_is_null(rpreds), [&]() { return nullptr; }, [&]() { return xa_air_opt_h_all_done_p(rpreds, exit_m); });
    const auto in_fm = [&]() -> AlVal {
      if (b == int64_t{0}) {
        return xa_air_opt_h_seed_params(bparams, xa_air_opt_fmap_empty());
      } else if (al_truthy(is_handler)) {
        const auto epf = xa_air_opt_h_collect_in_param_facts(in_edges, bparams, exit_m, AlMap{}, nullptr);
        const auto pfm = xa_air_opt_h_apply_edge_pfacts(bparams, epf, xa_air_opt_fmap_empty());
        return xa_air_opt_h_seed_params(bparams, pfm);
      } else if (al_is_pair(rpreds) && al_is_null(al_tail(rpreds)) && al_truthy(all_done)) {
        const auto p = al_head(rpreds);
        const auto pfm = xa_air_opt_h_exit_field(exit_m, p, int64_t{0});
        const auto pfm1 = xa_air_opt_h_branch_edge_fact(al_vec_ref(blocks, p), bname, cond_m, carcdr_m, pfm);
        const auto epf = al_if(al_is_null(bparams), [&]() { return AlMap{}; }, [&]() { return xa_air_opt_h_collect_in_param_facts(in_edges, bparams, exit_m, AlMap{}, nullptr); });
        const auto pfm2 = al_if(al_is_null(bparams), [&]() { return pfm1; }, [&]() { return xa_air_opt_h_apply_edge_pfacts(bparams, epf, pfm1); });
        if (al_is_null(bparams)) {
          return pfm2;
        } else {
          return xa_air_opt_h_seed_params(bparams, pfm2);
        }
      } else if (al_is_pair(rpreds) && al_truthy(all_done)) {
        const auto p0 = al_head(rpreds);
        const auto fm0 = xa_air_opt_h_exit_field(exit_m, p0, int64_t{0});
        const auto fm1 = xa_air_opt_h_inter_preds_fm(al_tail(rpreds), exit_m, fm0);
        const auto epf = al_if(al_is_null(bparams), [&]() { return AlMap{}; }, [&]() { return xa_air_opt_h_collect_in_param_facts(in_edges, bparams, exit_m, AlMap{}, nullptr); });
        const auto fm2 = al_if(al_is_null(bparams), [&]() { return fm1; }, [&]() { return xa_air_opt_h_apply_edge_pfacts(bparams, epf, fm1); });
        if (al_is_null(bparams)) {
          return fm2;
        } else {
          return xa_air_opt_h_seed_params(bparams, fm2);
        }
      } else {
        const auto dh = xa_sb_get(b, idom);
        const auto dom = al_if(al_is_null(dh), [&]() { return int64_t{0}; }, [&]() { return al_tail(dh); });
        const auto pfm = xa_air_opt_h_exit_field(exit_m, dom, int64_t{3});
        const auto fm1 = al_if((!al_is_null(pfm)), [&]() { return pfm; }, [&]() { return xa_air_opt_h_exit_field(exit_m, dom, int64_t{0}); });
        const auto fm0 = al_if(al_is_null(fm1), [&]() { return xa_air_opt_fmap_empty(); }, [&]() { return fm1; });
        const auto lpm = al_get(lh_pfacts, b);
        const auto epf = [&]() -> AlVal {
          if (!al_is_null(lpm)) {
            return lpm;
          } else if (al_is_null(bparams)) {
            return AlMap{};
          } else {
            return xa_air_opt_h_collect_in_param_facts(in_edges, bparams, exit_m, AlMap{}, nullptr);
          }
        }();
        const auto fm2 = al_if(al_is_null(bparams), [&]() { return fm0; }, [&]() { return xa_air_opt_h_apply_edge_pfacts(bparams, epf, fm0); });
        if (al_is_null(bparams)) {
          return fm2;
        } else {
          return xa_air_opt_h_seed_params(bparams, fm2);
        }
      }
    }();
    const auto sr = xa_air_opt_h_lh_scan_insts(
      insts,
      int64_t{0},
      al_len(insts),
      in_fm,
      cond_m,
      carcdr_m,
      nullptr,
      nullptr,
      mv_m
    );
    const auto efm = al_nth(int64_t{0}, sr);
    const auto ncond = al_nth(int64_t{1}, sr);
    const auto ncarcdr = al_nth(int64_t{4}, sr);
    const auto pre = al_if(al_truthy(al_nth(int64_t{3}, sr)), [&]() { return al_nth(int64_t{2}, sr); }, [&]() { return nullptr; });
    return xa_air_opt_h_lh_scan_rpo(
      al_tail(rpo),
      blocks,
      preds_m,
      in_edges_m,
      rpo_num,
      idom,
      lh_pfacts,
      al_put(exit_m, b, std::vector<AlVal>{efm, nullptr, nullptr, pre}),
      ncond,
      ncarcdr,
      mv_m
    );
  }
}

/// Filters a block-param fact map down to verifier-valid IR facts for each parameter.
[[nodiscard]] AlVal xa_air_opt_h_filter_pm_loop(auto bparams, auto pm, auto acc) {
  if (al_is_null(bparams)) {
    return acc;
  } else {
    const auto nm = xa_air_v_param_name(al_head(bparams));
    const auto fl = al_get(pm, nm);
    const auto vfl = al_if(al_is_null(fl), [&]() { return nullptr; }, [&]() { return xa_air_opt_h_filter_ir_facts(fl, nullptr); });
    return xa_air_opt_h_filter_pm_loop(
      al_tail(bparams),
      pm,
      al_if(al_is_null(vfl), [&]() { return acc; }, [&]() { return al_put(acc, nm, vfl); })
    );
  }
}

/// Updates candidate loop-header parameter fact maps from all incoming edges (forward + back-edges).
[[nodiscard]] AlVal xa_air_opt_h_lh_update_all(auto lhs, auto blocks, auto in_edges_m, auto exit_m, auto prev_m, auto out_m, auto chg) {
  if (al_is_null(lhs)) {
    return al_cons(out_m, chg);
  } else {
    const auto b = al_head(lhs);
    const auto bparams = xa_air_blk_params(al_vec_ref(blocks, b));
    const auto epf0 = xa_air_opt_h_collect_in_param_facts(
      al_get(in_edges_m, b),
      bparams,
      exit_m,
      AlMap{},
      nullptr
    );
    const auto epf = xa_air_opt_h_filter_pm_loop(bparams, epf0, AlMap{});
    const auto prev = al_get(prev_m, b);
    const auto same = ((!al_is_null(prev)) && al_equal(epf, prev));
    return xa_air_opt_h_lh_update_all(
      al_tail(lhs),
      blocks,
      in_edges_m,
      exit_m,
      prev_m,
      al_put(out_m, b, epf),
      al_or(chg, [&]() -> AlVal { return (!al_truthy(same)); })
    );
  }
}

/// Bounded monotonically-shrinking fixpoint proving inductive loop-header block-parameter facts.
[[nodiscard]] AlVal xa_air_opt_h_lh_fixpoint(auto lhs, auto rpo, auto blocks, auto preds_m, auto in_edges_m, auto rpo_num, auto idom, auto cur_m, auto rem, auto mv_m) {
  if (rem <= int64_t{0}) {
    return AlMap{};
  } else {
    const auto exit_m = xa_air_opt_h_lh_scan_rpo(
      rpo,
      blocks,
      preds_m,
      in_edges_m,
      rpo_num,
      idom,
      cur_m,
      AlMap{},
      AlMap{},
      AlMap{},
      mv_m
    );
    const auto ur = xa_air_opt_h_lh_update_all(lhs, blocks, in_edges_m, exit_m, cur_m, AlMap{}, nullptr);
    if (al_is_null(al_tail(ur))) {
      return al_head(ur);
    } else {
      return xa_air_opt_h_lh_fixpoint(
        lhs,
        rpo,
        blocks,
        preds_m,
        in_edges_m,
        rpo_num,
        idom,
        al_head(ur),
        al_fx_sub(rem, int64_t{1}),
        mv_m
      );
    }
  }
}

/// Checks whether any incoming CFG edge to a block is an exception-handler edge.
[[nodiscard]] AlVal xa_air_opt_h_has_handler_in_edge_p(auto in_edges) {
  if (al_is_null(in_edges)) {
    return nullptr;
  } else if (al_truthy(al_nth(int64_t{2}, al_head(in_edges)))) {
    return true;
  } else {
    return xa_air_opt_h_has_handler_in_edge_p(al_tail(in_edges));
  }
}

/// Tests whether the edge from processed predecessor `p` into block `bname` can be taken: `live-m` maps a block whose
/// `br` condition this fact pass folded to its only live successor's name, and a block entered only over dead edges to
/// 'none (all its out-edges are dead).
[[nodiscard]] AlVal xa_air_opt_h_edge_live_p(auto p, auto live_m, auto bname) {
  const auto lv = al_get(live_m, p);
  return (al_is_null(lv) || (al_is_str(lv) && al_equal(lv, bname)));
}

/// Keeps the predecessors in `ps` whose edge into block `bname` can still be taken (xa-air-opt-h-edge-live-p).
[[nodiscard]] AlVal xa_air_opt_h_live_preds(auto ps, auto live_m, auto bname, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_h_live_preds(
      al_tail(ps),
      live_m,
      bname,
      al_if(al_truthy(xa_air_opt_h_edge_live_p(al_head(ps), live_m, bname)), [&]() { return al_cons(al_head(ps), acc); }, [&]() { return acc; })
    );
  }
}

/// Keeps the incoming edges `(pred args handler-p)` of block `bname` that can still be taken.
[[nodiscard]] AlVal xa_air_opt_h_live_in_edges(auto eds, auto live_m, auto bname, auto acc) {
  if (al_is_null(eds)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_h_live_in_edges(
      al_tail(eds),
      live_m,
      bname,
      al_if(al_truthy(xa_air_opt_h_edge_live_p(al_head(al_head(eds)), live_m, bname)), [&]() { return al_cons(al_head(eds), acc); }, [&]() { return acc; })
    );
  }
}

/// Name of the only successor a two-way `br` can take once the fact pass folded its condition (('k truth) in
/// cond-m), or nil while both edges stay live.
[[nodiscard]] AlVal xa_air_opt_h_decided_succ(auto term, auto cond_m) {
  if ((!al_is_null(term)) && al_equal(al_str(xa_air_term_op(term)), "br")) {
    const auto targs = xa_air_term_args(term);
    const auto c_op = al_nth(int64_t{0}, targs);
    const auto t_ref = al_nth(int64_t{1}, targs);
    const auto f_ref = al_nth(int64_t{2}, targs);
    if (al_eq(xa_air_v_op_tag(c_op), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(t_ref), al_sym("blk-ref")) &&
      al_eq(xa_air_v_op_tag(f_ref), al_sym("blk-ref")) &&
      (!(al_equal(xa_air_v_op_arg1(t_ref), xa_air_v_op_arg1(f_ref))))) {
      const auto ci = al_get(cond_m, xa_air_v_op_arg1(c_op));
      if (!(al_is_pair(ci) && al_eq(al_head(ci), al_sym("k")))) {
        return nullptr;
      } else if (al_truthy(al_nth(int64_t{1}, ci))) {
        return xa_air_v_op_arg1(t_ref);
      } else {
        return xa_air_v_op_arg1(f_ref);
      }
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Drives AIR-H forward fact propagation in RPO order, joining predecessors, isolating catch handlers,
/// and falling back to pre-catch immediate-dominator facts at loop headers. Value, parameter and fixnum facts join
/// only predecessors whose edge is live (`live-m`), so a cascade of joins left with one live edge folds in one walk;
/// reusable check results still intersect every CFG predecessor, as they must dominate until cfold drops dead edges.
/// A single snapshot per block contains exit facts, checks, integer metadata and the optional pre-catch state.
// local
// !unique: blks_m: !map
[[nodiscard]] AlVal xa_air_opt_h_facts_rpo_loop(auto rpo, std::vector<AlVal> blocks, auto preds_m, auto in_edges_m, auto rpo_num, auto idom, auto lh_pfacts, auto exit_m, auto cond_m, auto carcdr_m, auto subst, AlMap blks_m, auto live_m, auto mv_m) {
  if (al_is_null(rpo)) {
    return al_list(subst, blks_m);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto bname = xa_air_blk_name(blk);
    const auto bparams0 = xa_air_blk_params(blk);
    const auto insts = xa_air_blk_insts(blk);
    const auto term0 = xa_air_blk_term(blk);
    const auto battrs = xa_air_blk_attrs(blk);
    const auto lpm = al_if(al_is_null(lh_pfacts), [&]() { return nullptr; }, [&]() { return al_get(lh_pfacts, b); });
    const auto ap = al_if((al_is_null(lpm) || al_is_null(bparams0)), [&]() { return al_cons(bparams0, nullptr); }, [&]() { return xa_air_opt_h_attach_param_facts(bparams0, lpm, nullptr, nullptr); });
    const auto bparams = al_head(ap);
    const auto pchg = al_tail(ap);
    const auto in_edges0 = al_get(in_edges_m, b);
    const auto is_handler = al_or(
      xa_air_opt_h_has_handler_in_edge_p(in_edges0),
      [&]() -> AlVal {
        return xa_air_opt_tags_has_p(battrs, "handler");
      }
    );
    const auto rpreds = al_if(((b == int64_t{0}) || al_truthy(is_handler)), [&]() { return nullptr; }, [&]() { return xa_air_opt_h_rpreds(al_get(preds_m, b), rpo_num); });
    const auto all_done = al_if(al_is_null(rpreds), [&]() { return nullptr; }, [&]() { return xa_air_opt_h_all_done_p(rpreds, exit_m); });
    const auto lpreds = al_if((al_truthy(all_done) && (al_len(live_m) > int64_t{0})), [&]() { return xa_air_opt_h_live_preds(rpreds, live_m, bname, nullptr); }, [&]() { return rpreds; });
    const auto dead_p = al_and(all_done, [&]() -> AlVal { return al_is_null(lpreds); });
    const auto fpreds = [&]() -> AlVal {
      if (al_truthy(dead_p) || al_eq(lpreds, rpreds)) {
        return rpreds;
      } else if (xa_list_len(lpreds) == xa_list_len(rpreds)) {
        return rpreds;
      } else {
        return lpreds;
      }
    }();
    const auto in_edges = al_if(al_eq(fpreds, rpreds), [&]() { return in_edges0; }, [&]() { return xa_air_opt_h_live_in_edges(in_edges0, live_m, bname, nullptr); });
    const auto in_meta = [&]() -> AlVal {
      if ((b == int64_t{0}) || al_truthy(is_handler)) {
        return al_cons(xa_air_opt_pmap_empty(), xa_air_opt_pmap_empty());
      } else if (al_is_pair(fpreds) && al_is_null(al_tail(fpreds)) && al_truthy(all_done)) {
        const auto pm = xa_air_opt_h_exit_field(exit_m, al_head(fpreds), int64_t{2});
        if (al_is_null(pm)) {
          return al_cons(xa_air_opt_pmap_empty(), xa_air_opt_pmap_empty());
        } else {
          return pm;
        }
      } else if (al_is_pair(fpreds) && al_truthy(all_done)) {
        const auto pm0 = xa_air_opt_h_exit_field(exit_m, al_head(fpreds), int64_t{2});
        if (al_is_null(pm0)) {
          return al_cons(xa_air_opt_pmap_empty(), xa_air_opt_pmap_empty());
        } else {
          return xa_air_opt_h_inter_preds_meta(al_tail(fpreds), exit_m, pm0);
        }
      } else {
        return al_cons(xa_air_opt_pmap_empty(), xa_air_opt_pmap_empty());
      }
    }();
    const auto in_res = [&]() -> AlVal {
      if (b == int64_t{0}) {
        return al_cons(xa_air_opt_h_seed_params(bparams, xa_air_opt_fmap_empty()), xa_air_opt_fmap_empty());
      } else if (al_truthy(is_handler)) {
        const auto epf = xa_air_opt_h_collect_in_param_facts(in_edges, bparams, exit_m, AlMap{}, nullptr);
        const auto pfm = xa_air_opt_h_apply_edge_pfacts(bparams, epf, xa_air_opt_fmap_empty());
        return al_cons(xa_air_opt_h_seed_params(bparams, pfm), xa_air_opt_fmap_empty());
      } else if (al_is_pair(fpreds) && al_is_null(al_tail(fpreds)) && al_truthy(all_done)) {
        const auto p = al_head(fpreds);
        const auto pfm = xa_air_opt_h_exit_field(exit_m, p, int64_t{0});
        const auto pchk = [&]() -> AlVal {
          if (al_is_null(al_tail(rpreds))) {
            return xa_air_opt_h_exit_field(exit_m, p, int64_t{1});
          } else {
            return xa_air_opt_h_inter_preds_chk(
              al_tail(rpreds),
              exit_m,
              xa_air_opt_h_exit_field(exit_m, al_head(rpreds), int64_t{1})
            );
          }
        }();
        const auto pfm1 = xa_air_opt_h_branch_edge_fact(al_vec_ref(blocks, p), bname, cond_m, carcdr_m, pfm);
        const auto epf = al_if(al_is_null(bparams), [&]() { return AlMap{}; }, [&]() { return xa_air_opt_h_collect_in_param_facts(in_edges, bparams, exit_m, AlMap{}, nullptr); });
        const auto pfm2 = al_if(al_is_null(bparams), [&]() { return pfm1; }, [&]() { return xa_air_opt_h_apply_edge_pfacts(bparams, epf, pfm1); });
        return al_cons(al_if(al_is_null(bparams), [&]() { return pfm2; }, [&]() { return xa_air_opt_h_seed_params(bparams, pfm2); }), pchk);
      } else if (al_is_pair(fpreds) && al_truthy(all_done)) {
        const auto p0 = al_head(fpreds);
        const auto fm0 = xa_air_opt_h_exit_field(exit_m, p0, int64_t{0});
        const auto fm1 = xa_air_opt_h_inter_preds_fm(al_tail(fpreds), exit_m, fm0);
        const auto ck1 = xa_air_opt_h_inter_preds_chk(
          al_tail(rpreds),
          exit_m,
          xa_air_opt_h_exit_field(exit_m, al_head(rpreds), int64_t{1})
        );
        const auto epf = al_if(al_is_null(bparams), [&]() { return AlMap{}; }, [&]() { return xa_air_opt_h_collect_in_param_facts(in_edges, bparams, exit_m, AlMap{}, nullptr); });
        const auto fm2 = al_if(al_is_null(bparams), [&]() { return fm1; }, [&]() { return xa_air_opt_h_apply_edge_pfacts(bparams, epf, fm1); });
        return al_cons(al_if(al_is_null(bparams), [&]() { return fm2; }, [&]() { return xa_air_opt_h_seed_params(bparams, fm2); }), ck1);
      } else {
        const auto dh = xa_sb_get(b, idom);
        const auto dom = al_if(al_is_null(dh), [&]() { return int64_t{0}; }, [&]() { return al_tail(dh); });
        const auto snapshot = al_get(exit_m, dom);
        const auto fm1 = al_if(al_is_null(snapshot), [&]() { return nullptr; }, [&]() { return al_or(al_at_c<3>(snapshot), [&]() -> AlVal { return al_at_c<0>(snapshot); }); });
        const auto ck1 = al_if(al_is_null(snapshot), [&]() { return nullptr; }, [&]() { return al_or(al_at_c<4>(snapshot), [&]() -> AlVal { return al_at_c<1>(snapshot); }); });
        const auto fm0 = al_if(al_is_null(fm1), [&]() { return xa_air_opt_fmap_empty(); }, [&]() { return fm1; });
        const auto ck0 = al_if(al_is_null(ck1), [&]() { return xa_air_opt_fmap_empty(); }, [&]() { return ck1; });
        return al_cons(al_if(al_is_null(bparams), [&]() { return fm0; }, [&]() { return xa_air_opt_h_seed_params(bparams, fm0); }), ck0);
      }
    }();
    const auto ir = xa_air_opt_h_facts_insts(
      insts,
      int64_t{0},
      al_len(insts),
      al_head(in_res),
      al_tail(in_res),
      cond_m,
      carcdr_m,
      al_head(in_meta),
      al_tail(in_meta),
      subst,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      mv_m
    );
    const auto ninsts = al_head(ir);
    const auto ir1 = al_tail(ir);
    const auto efm = al_head(ir1);
    const auto ir2 = al_tail(ir1);
    const auto echk = al_head(ir2);
    const auto ir3 = al_tail(ir2);
    const auto ncond = al_head(ir3);
    const auto ir4 = al_tail(ir3);
    const auto ecint = al_head(ir4);
    const auto ir5 = al_tail(ir4);
    const auto eshr1 = al_head(ir5);
    const auto ir6 = al_tail(ir5);
    const auto nsubst = al_head(ir6);
    const auto ir7 = al_tail(ir6);
    const auto ichg = al_head(ir7);
    const auto ir8 = al_tail(ir7);
    const auto ir9 = al_tail(ir8);
    const auto ir10 = al_tail(ir9);
    const auto has_ce = al_head(ir10);
    const auto ncarcdr = al_head(al_tail(ir10));
    const auto nterm = xa_air_opt_subst_term(term0, nsubst);
    const auto bchg = al_or(
      pchg,
      [&]() -> AlVal {
        return al_or(ichg, [&]() -> AlVal { return (!(al_eq(nterm, term0))); });
      }
    );
    const auto nlive = [&]() -> AlVal {
      if (al_truthy(dead_p)) {
        return al_put(live_m, b, al_sym("none"));
      } else {
        const auto ls = xa_air_opt_h_decided_succ(nterm, ncond);
        if (al_is_null(ls)) {
          return live_m;
        } else {
          return al_put(live_m, b, ls);
        }
      }
    }();
    return xa_air_opt_h_facts_rpo_loop(
      al_tail(rpo),
      blocks,
      preds_m,
      in_edges_m,
      rpo_num,
      idom,
      lh_pfacts,
      al_put(exit_m, b, std::vector<AlVal>{
        efm,
        echk,
        al_cons(ecint, eshr1),
        al_if(al_truthy(has_ce), [&]() { return al_head(ir8); }, [&]() { return nullptr; }),
        al_if(al_truthy(has_ce), [&]() { return al_head(ir9); }, [&]() { return nullptr; }),
      }),
      ncond,
      ncarcdr,
      nsubst,
      al_if(al_truthy(bchg), [&]() { return al_put(blks_m, b, xa_air_mk_blk(b, bname, bparams, ninsts, nterm, battrs)); }, [&]() { return blks_m; }),
      nlive,
      mv_m
    );
  }
}

/// Overlays a sparse map of modified blocks onto the original block vector to build the updated vector.
[[nodiscard]] AlVal xa_air_opt_h_merge_blks(auto blocks, auto b, auto nb, auto blks_m, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto nb1 = al_get(blks_m, b);
    return xa_air_opt_h_merge_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blks_m,
      al_cons(al_if(al_is_null(nb1), [&]() { return al_vec_ref(blocks, b); }, [&]() { return nb1; }), acc)
    );
  }
}

/// Builds succs, preds, and in-edges for AIR-H facts using in-place `!map`s, skipping instruction scans without handlers.
// !unique: succs_m: !map, preds_m: !map, in_edges_m: !map
[[nodiscard]] AlVal xa_air_opt_h_cfg_loop(auto blocks, auto b, auto nb, auto blkidx, auto has_hnd, AlMap succs_m, AlMap preds_m, AlMap in_edges_m) {
  if (b >= nb) {
    return al_list(succs_m, preds_m, in_edges_m);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    const auto tedges = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_v_term_edges_loop(xa_air_term_args(term), blkidx, nullptr); });
    const auto alledges = [&]() -> AlVal {
      if (al_truthy(has_hnd)) {
        const auto insts = xa_air_blk_insts(blk);
        const auto cres = xa_air_v_catch_edges_insts(insts, int64_t{0}, al_len(insts), blkidx, nullptr, AlMap{});
        return xa_append_fast(tedges, al_head(cres));
      } else {
        return tedges;
      }
    }();
    const auto succs = xa_air_v_edges_to_succs(alledges, nullptr);
    return xa_air_opt_h_cfg_loop(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      has_hnd,
      al_put(succs_m, b, succs),
      xa_air_opt_add_preds_u(b, succs, preds_m),
      xa_air_opt_add_in_edges_u(b, alledges, in_edges_m)
    );
  }
}

/// Checks in O(B) whether any reachable block has a backedge (predecessor with RPO rank >= block's rank).
[[nodiscard]] AlVal xa_air_opt_h_any_backedge_p(auto rpo, auto preds_m, auto rpo_num) {
  if (al_is_null(rpo)) {
    return nullptr;
  } else {
    const auto b = al_head(rpo);
    if (al_truthy(xa_air_opt_h_has_backedge_p(al_get(preds_m, b), xa_air_opt_rn_get(rpo_num, b), rpo_num))) {
      return true;
    } else {
      return xa_air_opt_h_any_backedge_p(al_tail(rpo), preds_m, rpo_num);
    }
  }
}

/// Single-block AIR-H needs intra-block facts and substitutions but no predecessor or exit-state tables.
// local
[[nodiscard]] AlVal xa_air_opt_h_facts_one(auto blocks, auto mv_m) {
  const auto blk = al_at_c<0>(blocks);
  const auto params = xa_air_blk_params(blk);
  const auto insts = xa_air_blk_insts(blk);
  const auto term = xa_air_blk_term(blk);
  const auto rr = al_cons(al_list(int64_t{0}), al_put(AlMap{}, int64_t{0}, int64_t{0}));
  const auto ir = xa_air_opt_h_facts_insts(
    insts,
    int64_t{0},
    al_len(insts),
    xa_air_opt_h_seed_params(params, xa_air_opt_fmap_empty()),
    xa_air_opt_fmap_empty(),
    AlMap{},
    AlMap{},
    xa_air_opt_pmap_empty(),
    xa_air_opt_pmap_empty(),
    AlMap{},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    mv_m
  );
  const auto nt = xa_air_opt_subst_term(term, al_nth(int64_t{6}, ir));
  if (al_truthy(al_nth(int64_t{7}, ir)) || (!(al_eq(term, nt)))) {
    return al_list(
      std::vector<AlVal>{
        xa_air_mk_blk(
          int64_t{0},
          xa_air_blk_name(blk),
          params,
          al_head(ir),
          nt,
          xa_air_blk_attrs(blk)
        ),
      },
      true,
      rr
    );
  } else {
    return al_list(blocks, nullptr, rr);
  }
}

/// Executes AIR-H fact propagation and guard elimination with optional multi-value return-slot facts `mv-m`.
[[nodiscard]] AlVal xa_air_opt_h_facts_with_rpo_mv(auto blocks, auto blkidx, auto mv_m) {
  const auto nb = al_len(blocks);
  if (nb <= int64_t{0}) {
    return al_list(blocks, nullptr, nullptr);
  } else if (nb == int64_t{1}) {
    return xa_air_opt_h_facts_one(blocks, mv_m);
  } else {
    return xa_air_opt_h_facts_multi(blocks, blkidx, nb, mv_m);
  }
}

/// Executes AIR-H fact propagation and guard elimination over a block vector and applies deferred substs.
[[nodiscard]] AlVal xa_air_opt_h_facts_with_rpo(auto blocks, auto blkidx) {
  return xa_air_opt_h_facts_with_rpo_mv(blocks, blkidx, nullptr);
}

/// Propagate facts where multiple blocks can contribute incoming facts or exceptional edges.
// local
[[nodiscard]] AlVal xa_air_opt_h_facts_multi(auto blocks, auto blkidx, int64_t nb, auto mv_m) {
  const auto has_hnd = xa_air_opt_has_handler_p(blocks, int64_t{0}, nb);
  const auto hcfg = xa_air_opt_h_cfg_loop(blocks, int64_t{0}, nb, blkidx, has_hnd, {}, {}, {});
  const auto rpo = xa_air_opt_rpo_dense(blocks, blkidx, has_hnd, al_nth(int64_t{0}, hcfg));
  const auto rpo_num = xa_air_opt_rpo_rank(rpo, nb);
  const auto rpo_pair = al_cons(rpo, rpo_num);
  const auto preds_m = al_nth(int64_t{1}, hcfg);
  const auto in_edges_m = al_nth(int64_t{2}, hcfg);
  const auto has_loop = xa_air_opt_h_any_backedge_p(rpo, preds_m, rpo_num);
  const auto idom = [&]() -> AlVal {
    if (al_truthy(has_loop)) {
      if (al_is_vec(rpo_num)) {
        return xa_air_opt_idom_dense(rpo, preds_m, nb, rpo_num);
      } else {
        return xa_air_v_compute_idom_loop(
          rpo,
          preds_m,
          al_put(AlMap{}, int64_t{0}, int64_t{0}),
          xa_air_opt_rn_map(rpo, rpo_num)
        );
      }
    } else {
      return AlMap{};
    }
  }();
  const auto lhs = al_if(al_truthy(has_loop), [&]() { return xa_air_opt_h_find_lh_bparams(rpo, blocks, preds_m, in_edges_m, rpo_num, nullptr); }, [&]() { return nullptr; });
  const auto lh_pfacts = [&]() -> AlVal {
    if (al_is_null(lhs)) {
      return nullptr;
    } else {
      return xa_air_opt_h_lh_fixpoint(
        lhs,
        rpo,
        blocks,
        preds_m,
        in_edges_m,
        rpo_num,
        idom,
        AlMap{},
        int64_t{3},
        mv_m
      );
    }
  }();
  const auto all_vis = (xa_air_opt_rn_count(rpo_num) == nb);
  const auto res = xa_air_opt_h_facts_rpo_loop(
    rpo,
    al_narrow<std::vector<AlVal>>(blocks),
    preds_m,
    in_edges_m,
    al_if(al_truthy(all_vis), [&]() { return nullptr; }, [&]() { return rpo_num; }),
    idom,
    lh_pfacts,
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
    {},
    AlMap{},
    mv_m
  );
  const auto subst = al_nth(int64_t{0}, res);
  const auto blks_m = al_nth(int64_t{1}, res);
  const auto changed = (al_len(blks_m) > int64_t{0});
  const auto has_subst = (al_len(subst) > int64_t{0});
  if (al_truthy(changed) || al_truthy(has_subst)) {
    const auto next = al_if(al_truthy(changed), [&]() { return xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, blks_m, nullptr); }, [&]() { return blocks; });
    return al_list(
      al_if(((!al_truthy(has_subst)) || al_truthy(all_vis)), [&]() { return next; }, [&]() { return xa_air_opt_apply_subst_blks(next, int64_t{0}, nb, subst, nullptr); }),
      true,
      rpo_pair
    );
  } else {
    return al_list(blocks, nullptr, rpo_pair);
  }
}

/// Runs AIR-H fact propagation over raw block arrays and returns `(blocks . changed-p)`.
[[nodiscard]] AlVal xa_air_opt_h_facts_core(auto blocks, auto blkidx) {
  const auto r = xa_air_opt_h_facts_with_rpo(blocks, blkidx);
  return al_cons(al_nth(int64_t{0}, r), al_nth(int64_t{1}, r));
}

/// Standalone AIR-H fact-propagation and redundant-check elimination pass on a function.
[[nodiscard]] AlVal xa_air_opt_h_facts(auto fn) {
  const auto r = xa_air_opt_h_facts_core(xa_air_fn_blocks(fn), xa_air_fn_blkidx(fn));
  if (al_is_null(al_tail(r))) {
    return fn;
  } else {
    return xa_air_opt_rebuild_fn(fn, al_head(r));
  }
}

/// H-level Constant Folding & Branch Simplification
/// Resolves an AIR-H operand to a tagged constant (nil, case-folded sym, or 61-bit fix) from immediates or cval-m.
[[nodiscard]] AlVal xa_air_opt_h_resolve_cval(auto opnd, auto cval_m) {
  if (!al_is_pair(opnd)) {
    return nullptr;
  } else {
    const auto tag = al_head(opnd);
    if (al_eq(tag, al_sym("imm-nil"))) {
      return al_cons(nullptr, nullptr);
    } else if (al_eq(tag, al_sym("imm-t"))) {
      return al_cons(al_sym("sym"), "t");
    } else if (al_eq(tag, al_sym("imm-sym"))) {
      return al_cons(al_sym("sym"), al_string_downcase(al_str(al_nth(int64_t{1}, opnd))));
    } else if (al_eq(tag, al_sym("imm-i"))) {
      const auto n = al_nth(int64_t{1}, opnd);
      if (al_truthy(xa_air_l_fixnum_fits(n))) {
        return al_cons(al_sym("fix"), n);
      } else {
        return nullptr;
      }
    } else if (al_eq(tag, al_sym("var"))) {
      return al_get(cval_m, al_nth(int64_t{1}, opnd));
    } else if (al_eq(tag, al_sym("imm-data"))) {
      const auto literals = al_get(cval_m, al_sym("literal-vecs"));
      const auto v = al_if(al_is_null(literals), [&]() { return nullptr; }, [&]() { return al_get(literals, al_str(al_nth(int64_t{1}, opnd))); });
      if (al_is_null(v)) {
        return nullptr;
      } else {
        return al_cons(al_sym("vec"), v);
      }
    } else {
      return nullptr;
    }
  }
}

/// Evaluates h.eq statically for identical SSA vars or resolved constants (folding t with sym t, case-insensitive).
[[nodiscard]] AlVal xa_air_opt_h_eval_eq(auto a_op, auto b_op, auto cval_m) {
  if (al_eq(xa_air_v_op_tag(a_op), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(b_op), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(a_op), xa_air_v_op_arg1(b_op))) {
    return al_cons(true, true);
  } else {
    const auto ca = xa_air_opt_h_resolve_cval(a_op, cval_m);
    const auto cb = xa_air_opt_h_resolve_cval(b_op, cval_m);
    if (al_is_null(ca) || al_is_null(cb)) {
      return nullptr;
    } else {
      const auto ta = al_head(ca);
      const auto tb = al_head(cb);
      if (!(al_eq(ta, tb))) {
        return al_cons(true, nullptr);
      } else if (al_eq(ta, nullptr) || al_eq(ta, true)) {
        return al_cons(true, true);
      } else if (al_eq(ta, al_sym("sym"))) {
        return al_cons(true, al_equal(al_tail(ca), al_tail(cb)));
      } else if (al_eq(ta, al_sym("fix"))) {
        return al_cons(true, (al_tail(ca) == al_tail(cb)));
      } else {
        return nullptr;
      }
    }
  }
}

/// Constant-folds wrapping fixnum binary ops (h.fx.*), leaving division or modulo by zero unfolded.
[[nodiscard]] AlVal xa_air_opt_h_eval_fx_bin(auto opstr, auto a, auto b) {
  if (al_equal(opstr, "h.fx.add")) {
    return al_cons(true, al_fx_add(a, b));
  } else if (al_equal(opstr, "h.fx.sub")) {
    return al_cons(true, al_fx_sub(a, b));
  } else if (al_equal(opstr, "h.fx.mul")) {
    return al_cons(true, al_fx_mul(a, b));
  } else if (al_equal(opstr, "h.fx.and")) {
    return al_cons(true, (a & b));
  } else if (al_equal(opstr, "h.fx.or")) {
    return al_cons(true, (a | b));
  } else if (al_equal(opstr, "h.fx.xor")) {
    return al_cons(true, (a ^ b));
  } else if (al_equal(opstr, "h.fx.shl")) {
    return al_cons(true, al_shl(a, b));
  } else if (al_equal(opstr, "h.fx.shr")) {
    return al_cons(true, al_shr(a, b));
  } else if (al_equal(opstr, "h.fx.div") && (!(b == int64_t{0}))) {
    return al_cons(true, al_fx_div(a, b));
  } else if (al_equal(opstr, "h.fx.mod") && (!(b == int64_t{0}))) {
    return al_cons(true, al_mod(a, b));
  } else {
    return nullptr;
  }
}

/// Constant-folds fixnum and generic numeric comparisons on two known fixnums.
[[nodiscard]] AlVal xa_air_opt_h_eval_fx_cmp(auto opstr, auto a, auto b) {
  if (al_equal(opstr, "h.fx.eq") || al_equal(opstr, "h.num.eq")) {
    return al_cons(true, (a == b));
  } else if (al_equal(opstr, "h.fx.lt") || al_equal(opstr, "h.lt")) {
    return al_cons(true, (a < b));
  } else if (al_equal(opstr, "h.fx.le") || al_equal(opstr, "h.le")) {
    return al_cons(true, (a <= b));
  } else if (al_equal(opstr, "h.fx.gt") || al_equal(opstr, "h.gt")) {
    return al_cons(true, (a > b));
  } else if (al_equal(opstr, "h.fx.ge") || al_equal(opstr, "h.ge")) {
    return al_cons(true, (a >= b));
  } else {
    return nullptr;
  }
}

/// Constant-folds generic h.add/h.sub/h.mul on two fixnums only when the exact result fits in 61 bits
/// so BigInt-promoting arithmetic is never mis-folded.
[[nodiscard]] AlVal xa_air_opt_h_eval_gen_arith(auto opstr, auto a, auto b) {
  const auto r = [&]() -> AlVal {
    if (al_equal(opstr, "h.add")) {
      return (a + b);
    } else if (al_equal(opstr, "h.sub")) {
      return (a - b);
    } else if (al_equal(opstr, "h.mul")) {
      return (a * b);
    } else {
      return nullptr;
    }
  }();
  if (al_is_int(r) && al_truthy(xa_air_l_fixnum_fits(r))) {
    return al_cons(true, r);
  } else {
    return nullptr;
  }
}

/// Evaluates safe scalar projections of a boxed static vector, preserving errors on other operands.
[[nodiscard]] AlVal xa_air_opt_h_cfold_vec_read(auto op, auto args, auto cval_m) {
  const auto a = xa_air_opt_h_resolve_cval(al_head(args), cval_m);
  if (!(al_eq(al_head(a), al_sym("vec")))) {
    return nullptr;
  } else {
    const auto v = al_tail(a);
    const auto n = al_len(v);
    if (al_equal(op, "h.vec.len")) {
      return al_cons(al_sym("fix"), n);
    } else {
      const auto idx = xa_air_opt_h_resolve_cval(al_nth(int64_t{1}, args), cval_m);
      const auto i = al_tail(idx);
      if (al_eq(al_head(idx), al_sym("fix")) && (i >= int64_t{0}) && (i < n)) {
        const auto e = al_vec_ref(v, i);
        if (al_is_int(e) && (!al_is_f64(e)) && al_truthy(xa_air_l_fixnum_fits(e))) {
          return al_cons(al_sym("fix"), e);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Intra-block AIR-H constant folding for immutable vector reads, predicates, and scalar arithmetic.
[[nodiscard]] AlVal xa_air_opt_h_cfold_insts(auto insts, auto i, auto n, auto cval_m, auto cb1_m, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }),
      cval_m,
      cb1_m,
      chg
    );
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto op = xa_air_inst_op(ins);
    const auto args = xa_air_inst_args(ins);
    const auto facts = xa_air_inst_facts(ins);
    const auto src = xa_air_inst_src(ins);
    const auto attrs = xa_air_inst_attrs(ins);
    const auto opstr = al_if(al_is_str(op), [&]() { return op; }, [&]() { return al_str(op); });
    const auto d0 = al_if(al_is_pair(dsts), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    if (al_equal(opstr, "h.const") && al_is_str(d0) && al_is_pair(args)) {
      const auto cv = xa_air_opt_h_resolve_cval(al_nth(int64_t{0}, args), cval_m);
      return xa_air_opt_h_cfold_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_if(al_is_null(cv), [&]() { return cval_m; }, [&]() { return al_put(cval_m, d0, cv); }),
        cb1_m,
        al_cons(ins, acc),
        chg
      );
    } else if (al_equal(opstr, "h.refine") && al_is_str(d0) && al_is_pair(args)) {
      const auto cv = xa_air_opt_h_resolve_cval(al_head(args), cval_m);
      if (al_is_pair(cv) &&
        al_eq(al_head(cv), al_sym("fix")) &&
        al_is_null(attrs) &&
        al_truthy(xa_air_opt_h_refine_prefix_ok_p(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          al_put(cval_m, d0, cv)
        ))) {
        return xa_air_opt_h_cfold_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          al_put(cval_m, d0, cv),
          cb1_m,
          al_cons(xa_air_mk_inst(
            dsts,
            "h.const",
            al_list(al_list(al_sym("imm-i"), al_tail(cv))),
            al_list("fix"),
            src,
            nullptr
          ), acc),
          true
        );
      } else {
        return xa_air_opt_h_cfold_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          al_if((!al_is_null(cv)), [&]() { return al_put(cval_m, d0, cv); }, [&]() { return cval_m; }),
          cb1_m,
          al_cons(ins, acc),
          chg
        );
      }
    } else if (al_is_str(d0) &&
      al_is_pair(args) &&
      (al_equal(opstr, "h.vec.len") || al_equal(opstr, "h.vec.ref"))) {
      const auto cv = xa_air_opt_h_cfold_vec_read(opstr, args, cval_m);
      if (al_is_null(cv)) {
        return xa_air_opt_h_cfold_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          cval_m,
          cb1_m,
          al_cons(ins, acc),
          chg
        );
      } else {
        const auto ni = xa_air_mk_inst(
          dsts,
          "h.const",
          al_list(al_list(al_sym("imm-i"), al_tail(cv))),
          al_list("fix"),
          src,
          nullptr
        );
        return xa_air_opt_h_cfold_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          al_put(cval_m, d0, cv),
          cb1_m,
          al_cons(ni, acc),
          true
        );
      }
    } else if (al_equal(opstr, "h.is") &&
      al_is_str(d0) &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-kind")) &&
      al_equal(xa_air_v_op_arg1(al_head(args)), "vec") &&
      al_eq(al_head(xa_air_opt_h_resolve_cval(al_nth(int64_t{1}, args), cval_m)), al_sym("vec"))) {
      const auto ni = xa_air_opt_h_b1_fold_inst(dsts, src, attrs, true);
      return xa_air_opt_h_cfold_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        cval_m,
        al_put(cb1_m, d0, al_sym("true")),
        al_cons(ni, acc),
        true
      );
    } else if (al_equal(opstr, "h.null?") && al_is_str(d0) && al_is_pair(args)) {
      const auto ca = xa_air_opt_h_resolve_cval(al_nth(int64_t{0}, args), cval_m);
      if (al_is_null(ca)) {
        return xa_air_opt_h_cfold_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          cval_m,
          cb1_m,
          al_cons(ins, acc),
          chg
        );
      } else {
        const auto truth = al_eq(al_head(ca), nullptr);
        const auto nins = xa_air_opt_h_b1_fold_inst(dsts, src, attrs, truth);
        return xa_air_opt_h_cfold_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          cval_m,
          al_put(cb1_m, d0, (al_truthy(truth) ? al_sym("true") : al_sym("false"))),
          al_cons(nins, acc),
          true
        );
      }
    } else if ((al_equal(opstr, "h.eq") || al_equal(opstr, "h.ne")) &&
      al_is_str(d0) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      const auto er = xa_air_opt_h_eval_eq(al_nth(int64_t{0}, args), al_nth(int64_t{1}, args), cval_m);
      if (al_is_null(er)) {
        return xa_air_opt_h_cfold_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          cval_m,
          cb1_m,
          al_cons(ins, acc),
          chg
        );
      } else {
        const auto truth = al_if(al_equal(opstr, "h.eq"), [&]() { return al_tail(er); }, [&]() { return (!al_truthy(al_tail(er))); });
        const auto nins = xa_air_opt_h_b1_fold_inst(dsts, src, attrs, truth);
        return xa_air_opt_h_cfold_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          cval_m,
          al_put(cb1_m, d0, (al_truthy(truth) ? al_sym("true") : al_sym("false"))),
          al_cons(nins, acc),
          true
        );
      }
    } else if (al_is_str(d0) && al_is_pair(args) && al_is_pair(al_tail(args))) {
      const auto ca = xa_air_opt_h_resolve_cval(al_nth(int64_t{0}, args), cval_m);
      if ((!al_is_null(ca)) && al_eq(al_head(ca), al_sym("fix"))) {
        const auto cb = xa_air_opt_h_resolve_cval(al_nth(int64_t{1}, args), cval_m);
        if ((!al_is_null(cb)) && al_eq(al_head(cb), al_sym("fix"))) {
          const auto av = al_tail(ca);
          const auto bv = al_tail(cb);
          const auto fxr = xa_air_opt_h_eval_fx_bin(opstr, av, bv);
          const auto gar = al_if(al_is_null(fxr), [&]() { return xa_air_opt_h_eval_gen_arith(opstr, av, bv); }, [&]() { return fxr; });
          if (!al_is_null(gar)) {
            const auto rv = xa_air_opt_fx_wrap(al_tail(gar));
            const auto nf = xa_air_opt_facts_add(xa_air_opt_facts_del_unique(facts), "fix");
            const auto nins = xa_air_mk_inst(dsts, "h.const", al_list(al_list(al_sym("imm-i"), rv)), nf, src, attrs);
            return xa_air_opt_h_cfold_insts(
              insts,
              al_fx_add(i, int64_t{1}),
              n,
              al_put(cval_m, d0, al_cons(al_sym("fix"), rv)),
              cb1_m,
              al_cons(nins, acc),
              true
            );
          } else {
            const auto cmpr = xa_air_opt_h_eval_fx_cmp(opstr, av, bv);
            if (al_is_null(cmpr)) {
              return xa_air_opt_h_cfold_insts(
                insts,
                al_fx_add(i, int64_t{1}),
                n,
                cval_m,
                cb1_m,
                al_cons(ins, acc),
                chg
              );
            } else {
              const auto truth = al_tail(cmpr);
              const auto nins = xa_air_opt_h_b1_fold_inst(dsts, src, attrs, truth);
              return xa_air_opt_h_cfold_insts(
                insts,
                al_fx_add(i, int64_t{1}),
                n,
                cval_m,
                al_put(cb1_m, d0, (al_truthy(truth) ? al_sym("true") : al_sym("false"))),
                al_cons(nins, acc),
                true
              );
            }
          }
        } else {
          return xa_air_opt_h_cfold_insts(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            cval_m,
            cb1_m,
            al_cons(ins, acc),
            chg
          );
        }
      } else {
        return xa_air_opt_h_cfold_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          cval_m,
          cb1_m,
          al_cons(ins, acc),
          chg
        );
      }
    } else {
      return xa_air_opt_h_cfold_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        cval_m,
        cb1_m,
        al_cons(ins, acc),
        chg
      );
    }
  }
}

/// Strips "unique" and "young" ownership facts when folding a defining instruction into a constant.
[[nodiscard]] AlVal xa_air_opt_facts_del_unique(auto facts) {
  return xa_air_opt_attrs_del_loop(
    xa_air_opt_attrs_del_loop(facts, "unique", nullptr),
    "young",
    nullptr
  );
}

/// Rewrites a conditional br terminator into an unconditional jump when its b1 condition is statically known.
[[nodiscard]] AlVal xa_air_opt_cfold_term(auto term, auto cb1_m) {
  if ((!al_is_null(term)) && al_equal(al_str(xa_air_term_op(term)), "br")) {
    const auto args = xa_air_term_args(term);
    const auto c_op = al_nth(int64_t{0}, args);
    if (al_eq(xa_air_v_op_tag(c_op), al_sym("var"))) {
      const auto cv = al_get(cb1_m, xa_air_v_op_arg1(c_op));
      if (al_is_null(cv)) {
        return term;
      } else {
        const auto tgt = al_if(al_eq(cv, al_sym("true")), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_nth(int64_t{2}, args); });
        return xa_air_mk_term("jump", al_list(tgt), xa_air_term_src(term), xa_air_term_attrs(term));
      }
    } else {
      return term;
    }
  } else {
    return term;
  }
}

/// Runs AIR-H constant folding and branch simplification across blocks in RPO order.
[[nodiscard]] AlVal xa_air_opt_h_cfold_rpo_loop(auto rpo, auto blocks, auto cval_m, auto cb1_m, auto blks_m) {
  if (al_is_null(rpo)) {
    return blks_m;
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ir = xa_air_opt_h_cfold_insts(
      insts,
      int64_t{0},
      al_len(insts),
      cval_m,
      cb1_m,
      nullptr,
      nullptr
    );
    const auto ncval = al_nth(int64_t{1}, ir);
    const auto ncb1 = al_nth(int64_t{2}, ir);
    const auto ichg = al_nth(int64_t{3}, ir);
    const auto term0 = xa_air_blk_term(blk);
    const auto nterm = xa_air_opt_cfold_term(term0, ncb1);
    const auto bchg = al_or(ichg, [&]() -> AlVal { return (!(al_eq(nterm, term0))); });
    const auto nblks_m = [&]() -> AlVal {
      if (al_truthy(bchg)) {
        return al_put(blks_m, b, xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_nth(int64_t{0}, ir),
          nterm,
          xa_air_blk_attrs(blk)
        ));
      } else {
        return blks_m;
      }
    }();
    return xa_air_opt_h_cfold_rpo_loop(al_tail(rpo), blocks, ncval, ncb1, nblks_m);
  }
}

/// Executes AIR-H constant folding and branch simplification on a block vector and merges modified blocks.
[[nodiscard]] AlVal xa_air_opt_h_cfold_with_rpo(auto blocks, auto blkidx, auto rpo_opt, auto literals) {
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
    const auto cvals = al_if(al_is_null(literals), [&]() { return AlMap{}; }, [&]() { return al_put(AlMap{}, al_sym("literal-vecs"), literals); });
    const auto blks_m = xa_air_opt_h_cfold_rpo_loop(rpo, blocks, cvals, AlMap{}, AlMap{});
    if (al_len(blks_m) == int64_t{0}) {
      return al_cons(blocks, nullptr);
    } else {
      return al_cons(xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, blks_m, nullptr), true);
    }
  }
}

/// Runs AIR-H constant folding and branch simplification without a cached RPO, returning `(blocks . changed-p)`.
[[nodiscard]] AlVal xa_air_opt_h_cfold_core(auto blocks, auto blkidx) {
  return xa_air_opt_h_cfold_with_rpo(blocks, blkidx, nullptr, nullptr);
}

/// Standalone AIR-H constant-folding and branch-simplification pass on a function.
[[nodiscard]] AlVal xa_air_opt_h_cfold(auto fn) {
  const auto r = xa_air_opt_h_cfold_core(xa_air_fn_blocks(fn), xa_air_fn_blkidx(fn));
  if (al_is_null(al_tail(r))) {
    return fn;
  } else {
    return xa_air_opt_rebuild_fn(fn, al_head(r));
  }
}

/// H-level DCE & unreachable block pruning
/// Prunes CFG-unreachable blocks and runs reverse-RPO effect-safe DCE on an AIR-H function.
[[nodiscard]] AlVal xa_air_opt_h_dce(auto fn) {
  return xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(fn));
}

/// Bounded Leaf Inliner at AIR-H
/// True when `fn` carries a wproof-pinned or finalized attribute that inlining must never inline or mutate.
// local
[[nodiscard]] AlVal xa_air_opt_h_inline_pinned_p(auto fn) {
  const auto attrs = xa_air_fn_attrs(fn);
  return al_or(
    xa_air_v_has_attr_p(attrs, "wproof"),
    [&]() -> AlVal {
      return al_or(
        xa_air_v_has_attr_p(attrs, "wproof-body"),
        [&]() -> AlVal {
          return al_or(
            xa_air_v_has_attr_p(attrs, "wproof-calls"),
            [&]() -> AlVal {
              return xa_air_v_has_attr_p(attrs, "h-final");
            }
          );
        }
      );
    }
  );
}

/// Rejects AIR-H candidates with instrumentation, special entry/wproof ABI, or dynamic return arity.
[[nodiscard]] AlVal xa_air_opt_h_inline_fn_forbidden_attr_p(auto fn) {
  const auto attrs = xa_air_fn_attrs(fn);
  return al_or(
    xa_air_v_has_attr_p(attrs, "noinline"),
    [&]() -> AlVal {
      return al_or(
        xa_air_v_has_attr_p(attrs, "entry"),
        [&]() -> AlVal {
          return al_or(
            xa_air_v_has_attr_p(attrs, "noguard"),
            [&]() -> AlVal {
              return al_or(
                xa_air_v_has_attr_p(attrs, "prof-fid"),
                [&]() -> AlVal {
                  return al_or(
                    xa_air_v_has_attr_p(attrs, "trace"),
                    [&]() -> AlVal {
                      return al_or(
                        xa_air_v_has_attr_p(attrs, "noreturn"),
                        [&]() -> AlVal {
                          return al_or(
                            xa_air_v_has_attr_p(attrs, "var-results"),
                            [&]() -> AlVal {
                              return xa_air_opt_h_inline_pinned_p(fn);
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

/// Checks whether any destination SSA value carries the "unique" FBIP ownership fact (blocking inlining).
[[nodiscard]] AlVal xa_air_opt_h_inline_dsts_unique_p(auto dsts, auto valtbl) {
  if (al_is_null(dsts)) {
    return nullptr;
  } else if (al_truthy(xa_air_v_has_fact_p(
    xa_air_v_val_facts(xa_air_v_dst_name(al_head(dsts)), valtbl),
    "unique"
  ))) {
    return true;
  } else {
    return xa_air_opt_h_inline_dsts_unique_p(al_tail(dsts), valtbl);
  }
}

/// Verifies that none of a candidate callee's parameters carry "unique" ownership facts.
[[nodiscard]] AlVal xa_air_opt_h_inline_params_ok_p(auto params, auto valtbl) {
  if (al_is_null(params)) {
    return true;
  } else {
    const auto p = al_head(params);
    const auto nm = xa_air_v_param_name(p);
    if (al_truthy(xa_air_v_has_fact_p(xa_air_v_param_facts(p), "unique")) ||
      al_truthy(xa_air_v_has_fact_p(xa_air_v_val_facts(nm, valtbl), "unique"))) {
      return nullptr;
    } else {
      return xa_air_opt_h_inline_params_ok_p(al_tail(params), valtbl);
    }
  }
}

/// Ensures every imm-data operand in a candidate callee references immutable data (vector literals; boxed f64 if `rt-ok`).
[[nodiscard]] AlVal xa_air_opt_h_inline_data_ok_p(auto args, auto data_kinds) {
  if (al_is_null(args)) {
    return true;
  } else {
    const auto a = al_head(args);
    if (al_eq(xa_air_v_op_tag(a), al_sym("imm-data"))) {
      const auto dk = al_get(data_kinds, al_str(xa_air_v_op_arg1(a)));
      if (al_equal(dk, "string") ||
        al_equal(dk, "symbol") ||
        al_equal(dk, "bigint") ||
        al_equal(dk, "vec") ||
        (al_equal(dk, "f64") && al_truthy(al_get(data_kinds, al_sym("rt-ok"))))) {
        return xa_air_opt_h_inline_data_ok_p(al_tail(args), data_kinds);
      } else {
        return nullptr;
      }
    } else {
      return xa_air_opt_h_inline_data_ok_p(al_tail(args), data_kinds);
    }
  }
}

/// Whitelist of non-reentrant, non-allocating leaf runtime routines that only read or write foreign/ffi
/// memory and never capture continuations, inspect caller frames, mutate the sandbox TLS slot or invoke
/// closures. Added so small `!ffi` helpers (streaming parsers, scanners) that call just one of these
/// leaves can be inlined at AIR-H, letting GVN eliminate repeated `rdi` / `sandbox` checks across calls.
[[nodiscard]] AlVal xa_air_opt_h_inline_leaf_rt_p(auto rt_name) {
  if (!al_is_str(rt_name)) {
    return nullptr;
  } else {
    return (al_equal(rt_name, "rt_ffi_find_json_special") ||
      al_equal(rt_name, "rt_ffi_skip_json_ws") ||
      al_equal(rt_name, "rt_ffi_span_eq") ||
      al_equal(rt_name, "rt_ffi_memeq") ||
      al_equal(rt_name, "rt_ffi_copy_at") ||
      al_equal(rt_name, "rt_ffi_memcpy") ||
      al_equal(rt_name, "rt_ffi_memset") ||
      al_equal(rt_name, "rt_ffi_read_u8") ||
      al_equal(rt_name, "rt_ffi_write_u8") ||
      al_equal(rt_name, "rt_ffi_read_i64_fx") ||
      al_equal(rt_name, "rt_ffi_read_i32") ||
      al_equal(rt_name, "rt_ffi_read_u32") ||
      al_equal(rt_name, "rt_ffi_write_i32") ||
      al_equal(rt_name, "rt_ffi_read_u32_be") ||
      al_equal(rt_name, "rt_ffi_write_u32_be") ||
      al_equal(rt_name, "rt_ffi_read_u64_be") ||
      al_equal(rt_name, "rt_ffi_write_u64_be") ||
      al_equal(rt_name, "rt_ffi_write_i64") ||
      al_equal(rt_name, "rt_ffi_read_f64") ||
      al_equal(rt_name, "rt_ffi_write_f64") ||
      al_equal(rt_name, "rt_ffi_read_f32") ||
      al_equal(rt_name, "rt_ffi_write_f32") ||
      al_equal(rt_name, "rt_ffi_f64_dot_ptr") ||
      al_equal(rt_name, "rt_ffi_scan_copy_json_str") ||
      al_equal(rt_name, "rt_ffi_parse_i64_to") ||
      al_equal(rt_name, "rt_ffi_read_leb128_to") ||
      al_equal(rt_name, "rt_ffi_read_zigzag_to") ||
      al_equal(rt_name, "rt_ffi_read_zigzag_array") ||
      al_equal(rt_name, "rt_ffi_parse_f64_to") ||
      al_equal(rt_name, "rt_ffi_write_leb128") ||
      al_equal(rt_name, "rt_ffi_write_zigzag") ||
      al_equal(rt_name, "rt_ffi_write_zigzag_from") ||
      al_equal(rt_name, "rt_ffi_write_zigzag_array") ||
      al_equal(rt_name, "rt_ffi_write_bytes") ||
      al_equal(rt_name, "rt_ffi_write_i64_dec"));
  }
}

/// True when a direct `call`/`call.u` inside a candidate acyclic callee is safe to clone during AIR-H inlining.
/// Accepts only a static `imm-sym` target distinct from the enclosing callee name (blocking direct self-recursion
/// expansion; caller-name indirect recursion is already bounded by the 360/200-inst caller growth budget and the
/// 2-pass cap in `xa-air-opt-h-inline-local-fns`). Rejects `ret-guard`/`handler`/`noinline`/`unique`/`caps`/
/// `safepoint` attrs (accepting only absent or `(cap ffi)` matching `xa-air-opt-h-inline-call-rt-ok-p`), `unique`
/// facts, `unique` dsts, and enforces immutable-data args. Enables fast-path / cold-slow-path helper inlining.
/// Under the `keep-frames` data-kinds flag (`xa-air-opt-h-inline-mod`) it accepts none: the callee's frame is live
/// across such a non-tail call, so cloning it would drop that frame from runtime backtraces.
[[nodiscard]] AlVal xa_air_opt_h_inline_dir_call_ok_p(auto opstr, auto callee_name, auto valtbl, auto data_kinds, auto args, auto attrs, auto facts, auto dsts) {
  return al_and(
    al_is_null(al_get(data_kinds, al_sym("keep-frames"))),
    [&]() -> AlVal {
      return al_and(
        (al_equal(opstr, "call") || al_equal(opstr, "call.u")),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(args),
            [&]() -> AlVal {
              return al_and(
                al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_equal(al_str(xa_air_v_op_arg1(al_head(args))), callee_name))),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_truthy(xa_air_v_has_attr_p(attrs, "ret-guard")))),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_truthy(xa_air_v_has_attr_p(attrs, "handler")))),
                            [&]() -> AlVal {
                              return al_and(
                                (!(al_truthy(xa_air_v_has_attr_p(attrs, "noinline")))),
                                [&]() -> AlVal {
                                  return al_and(
                                    [&]() -> AlVal {
                                      const auto ca = xa_air_v_get_attr(attrs, "cap");
                                      return (al_is_null(ca) || al_equal(al_str(al_tail(ca)), "ffi"));
                                    }(),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (!(al_truthy(xa_air_v_has_attr_p(attrs, "caps")))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (!(al_truthy(xa_air_v_has_attr_p(attrs, "safepoint")))),
                                            [&]() -> AlVal {
                                              return al_and(
                                                (!(al_truthy(xa_air_v_has_attr_p(attrs, "unique")))),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    (!(al_truthy(xa_air_v_has_fact_p(facts, "unique")))),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        (!(al_truthy(xa_air_opt_h_inline_dsts_unique_p(dsts, valtbl)))),
                                                        [&]() -> AlVal {
                                                          return xa_air_opt_h_inline_data_ok_p(args, data_kinds);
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

/// Zero-alloc pure non-reentrant string/bytes/len runtime leaves safe to clone inside `-O2` multi-value (`mv-rt`) callees.
// local
[[nodiscard]] AlVal xa_air_opt_h_inline_o2_rt_p(auto rt_name, auto data_kinds) {
  return ((!(al_is_null(al_get(data_kinds, al_sym("rt-ok"))))) &&
    (!(al_is_null(al_get(data_kinds, al_sym("mv-rt"))))) &&
    (al_equal(rt_name, "rt_b_len") ||
      al_equal(rt_name, "rt_b_string_length") ||
      al_equal(rt_name, "rt_b_vec_len") ||
      al_equal(rt_name, "rt_b_i64_vec_len") ||
      al_equal(rt_name, "rt_b_i32_vec_len") ||
      al_equal(rt_name, "rt_b_u8_vec_len") ||
      al_equal(rt_name, "rt_b_f64_vec_len") ||
      al_equal(rt_name, "rt_b_f32_vec_len") ||
      al_equal(rt_name, "rt_b_bytes_find_byte") ||
      al_equal(rt_name, "rt_b_bytes_find_byte_in") ||
      al_equal(rt_name, "rt_b_bytes_skip_ws") ||
      al_equal(rt_name, "rt_b_bytes_find_json_special") ||
      al_equal(rt_name, "rt_b_bytes_byte") ||
      al_equal(rt_name, "rt_b_bytes_scan_atom") ||
      al_equal(rt_name, "rt_b_char_code_at") ||
      al_equal(rt_name, "rt_b_string_eq_at") ||
      al_equal(rt_name, "rt_b_string_find")));
}

/// True when a `call.rt` is to a whitelisted leaf runtime safe to clone in an inline (no `unique`/`ret-guard`/
/// `handler`/`caps`/`noinline` attrs, only absent or `(cap ffi)`, no `unique` facts or dsts, immutable data args).
[[nodiscard]] AlVal xa_air_opt_h_inline_call_rt_ok_p([[maybe_unused]] auto ins, auto valtbl, auto data_kinds, auto args, auto attrs, auto facts, auto dsts) {
  return al_and(
    al_is_pair(args),
    [&]() -> AlVal {
      return al_and(
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")),
        [&]() -> AlVal {
          return al_and(
            [&]() -> AlVal {
              const auto rtn = al_str(xa_air_v_op_arg1(al_head(args)));
              return al_or(
                xa_air_opt_sroa_inl_rt_p(rtn, data_kinds),
                [&]() -> AlVal {
                  return xa_air_opt_h_inline_o2_rt_p(rtn, data_kinds);
                }
              );
            }(),
            [&]() -> AlVal {
              return al_and(
                (!(al_truthy(xa_air_v_has_attr_p(attrs, "ret-guard")))),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_truthy(xa_air_v_has_attr_p(attrs, "handler")))),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_truthy(xa_air_v_has_attr_p(attrs, "noinline")))),
                        [&]() -> AlVal {
                          return al_and(
                            [&]() -> AlVal {
                              const auto ca = xa_air_v_get_attr(attrs, "cap");
                              return (al_is_null(ca) || al_equal(al_str(al_tail(ca)), "ffi"));
                            }(),
                            [&]() -> AlVal {
                              return al_and(
                                (!(al_truthy(xa_air_v_has_attr_p(attrs, "caps")))),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!(al_truthy(xa_air_v_has_attr_p(attrs, "safepoint")))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (!(al_truthy(xa_air_v_has_fact_p(facts, "unique")))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (!(al_truthy(xa_air_opt_h_inline_dsts_unique_p(dsts, valtbl)))),
                                            [&]() -> AlVal {
                                              return xa_air_opt_h_inline_data_ok_p(args, data_kinds);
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

/// Checks whether an instruction is safe to clone during AIR-H inlining. In addition to `h.refine` (allowed
/// only in multi-block DAG callees), `call.rt` to a whitelisted leaf runtime and the canonical
/// `l.tc.load sandbox` / `l.i64.to.ptr` ops emitted inline by `xa-air-l-emit-ffi-scalar` are allowed so
/// small `!ffi` helpers whose body is just `(ffi-* ...)` + `(call.rt rt_ffi_*)` can be inlined under the
/// existing cap-subset, data-immutability, unique-ownership and attribute safety checks.
[[nodiscard]] AlVal xa_air_opt_h_inline_inst_ok_p(auto ins, auto valtbl, auto data_kinds, auto allow_refine_p, auto callee_name) {
  const auto op = xa_air_inst_op(ins);
  const auto opstr = al_str(op);
  const auto info = xa_air_op_info(op);
  if (al_is_null(info)) {
    return nullptr;
  } else {
    const auto flags = xa_air_v_op_flags(info);
    const auto attrs = xa_air_inst_attrs(ins);
    const auto facts = xa_air_inst_facts(ins);
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    if (al_equal(opstr, "call.rt")) {
      return xa_air_opt_h_inline_call_rt_ok_p(ins, valtbl, data_kinds, args, attrs, facts, dsts);
    } else if (al_equal(opstr, "call") || al_equal(opstr, "call.u")) {
      return xa_air_opt_h_inline_dir_call_ok_p(
        opstr,
        callee_name,
        valtbl,
        data_kinds,
        args,
        attrs,
        facts,
        dsts
      );
    } else if (al_truthy(xa_air_v_any_call_op_p(opstr))) {
      return nullptr;
    } else if (al_equal(opstr, "h.refine")) {
      const auto a0 = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
      const auto ty0 = al_if(((!al_is_null(a0)) && al_eq(xa_air_v_op_tag(a0), al_sym("var"))), [&]() { return xa_air_v_op_type(a0, valtbl); }, [&]() { return nullptr; });
      return al_and(
        allow_refine_p,
        [&]() -> AlVal {
          return ((!al_is_null(ty0)) &&
            al_equal(al_str(ty0), "val") &&
            (!(al_truthy(xa_air_v_has_fact_p(facts, "unique")))) &&
            (!(al_truthy(xa_air_opt_h_inline_dsts_unique_p(dsts, valtbl)))));
        }
      );
    } else if (al_equal(opstr, "h.catch.enter") ||
      al_equal(opstr, "h.catch.exit") ||
      al_equal(opstr, "h.arena.enter") ||
      al_equal(opstr, "h.arena.exit") ||
      al_equal(opstr, "h.clo.new") ||
      al_equal(opstr, "h.case") ||
      al_equal(opstr, "l.alloca") ||
      al_equal(opstr, "l.clo.self") ||
      al_equal(opstr, "l.sys") ||
      al_equal(opstr, "l.tc.store")) {
      return nullptr;
    } else if (al_equal(opstr, "l.tc.load")) {
      return (al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_is_null(al_tail(al_tail(args))) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")) &&
        al_equal(xa_air_v_op_arg1(al_head(args)), "i64") &&
        al_eq(xa_air_v_op_tag(al_head(al_tail(args))), al_sym("imm-sym")) &&
        al_equal(xa_air_v_op_arg1(al_head(al_tail(args))), "sandbox") &&
        (!(al_truthy(xa_air_v_has_fact_p(facts, "unique")))) &&
        (!(al_truthy(xa_air_opt_h_inline_dsts_unique_p(dsts, valtbl)))));
    } else if (al_equal(opstr, "l.i64.to.ptr")) {
      const auto ca = xa_air_v_get_attr(attrs, "cap");
      return ((!al_is_null(ca)) &&
        al_equal(al_str(al_tail(ca)), "ffi") &&
        (!(al_truthy(xa_air_v_has_fact_p(facts, "unique")))) &&
        (!(al_truthy(xa_air_opt_h_inline_dsts_unique_p(dsts, valtbl)))));
    } else if (!((flags & int64_t{1510}) == int64_t{0})) {
      return nullptr;
    } else if (al_truthy(xa_air_v_is_consuming_p(ins))) {
      return nullptr;
    } else if (al_truthy(xa_air_v_has_fact_p(facts, "unique"))) {
      return nullptr;
    } else if (al_truthy(xa_air_opt_h_inline_dsts_unique_p(dsts, valtbl))) {
      return nullptr;
    } else if (!(al_truthy(xa_air_opt_h_inline_data_ok_p(args, data_kinds)))) {
      return nullptr;
    } else {
      return true;
    }
  }
}

/// Verifies that every instruction in a candidate callee block passes AIR-H inline safety checks.
[[nodiscard]] AlVal xa_air_opt_h_inline_insts_ok_p(auto insts, auto i, auto n, auto valtbl, auto data_kinds, auto allow_refine_p, auto callee_name) {
  if (i >= n) {
    return true;
  } else if (!(al_truthy(xa_air_opt_h_inline_inst_ok_p(
    al_vec_ref(insts, i),
    valtbl,
    data_kinds,
    allow_refine_p,
    callee_name
  )))) {
    return nullptr;
  } else {
    return xa_air_opt_h_inline_insts_ok_p(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      data_kinds,
      allow_refine_p,
      callee_name
    );
  }
}

/// Validates a candidate callee terminator: arity-matching ret, or jump/br/switch (and `trap` for a callee marked
/// `trap-ok` by `xa-air-opt-sroa-inl-kinds`) when multi-block inlining is enabled. Also accepts a direct `tailcall` /
/// `tailcall.u` to a non-self `imm-sym` target in multi-block (allow-ctrl-p) mode: `xa-air-opt-h-inline-clone-term-tc`
/// rewrites it into a `(call g ...)` plus a `(jump post-bname ...)` so fast-path / cold-slow-path helpers inline.
[[nodiscard]] AlVal xa_air_opt_h_inline_term_ok_p(auto term, auto nrets, auto data_kinds, auto allow_ctrl_p, auto callee_name) {
  if (al_is_null(term)) {
    return nullptr;
  } else {
    const auto opstr = al_str(xa_air_term_op(term));
    const auto targs = xa_air_term_args(term);
    const auto tattrs = xa_air_term_attrs(term);
    return al_and(
      xa_air_opt_h_inline_data_ok_p(targs, data_kinds),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          if (al_equal(opstr, "ret")) {
            return (xa_list_len(targs) == nrets);
          } else if (al_truthy(allow_ctrl_p) &&
            (al_equal(opstr, "jump") ||
              al_equal(opstr, "br") ||
              al_equal(opstr, "switch") ||
              (al_equal(opstr, "trap") && al_truthy(al_get(data_kinds, al_sym("trap-ok")))))) {
            return true;
          } else if (al_truthy(allow_ctrl_p) && (al_equal(opstr, "tailcall") || al_equal(opstr, "tailcall.u"))) {
            return al_and(
              al_is_pair(targs),
              [&]() -> AlVal {
                return al_and(
                  al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("imm-sym")),
                  [&]() -> AlVal {
                    return al_and(
                      (!(al_equal(al_str(xa_air_v_op_arg1(al_head(targs))), callee_name))),
                      [&]() -> AlVal {
                        return al_and(
                          (!(al_truthy(xa_air_v_has_attr_p(tattrs, "ret-guard")))),
                          [&]() -> AlVal {
                            return al_and(
                              (!(al_truthy(xa_air_v_has_attr_p(tattrs, "handler")))),
                              [&]() -> AlVal {
                                return al_and(
                                  (!(al_truthy(xa_air_v_has_attr_p(tattrs, "noinline")))),
                                  [&]() -> AlVal {
                                    return al_and(
                                      [&]() -> AlVal {
                                        const auto ca = xa_air_v_get_attr(tattrs, "cap");
                                        return (al_is_null(ca) || al_equal(al_str(al_tail(ca)), "ffi"));
                                      }(),
                                      [&]() -> AlVal {
                                        return ((!(al_truthy(xa_air_v_has_attr_p(tattrs, "caps")))) &&
                                          (!(al_truthy(xa_air_v_has_attr_p(tattrs, "safepoint")))) &&
                                          (!(al_truthy(xa_air_v_has_attr_p(tattrs, "unique")))));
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
        }();
      }
    );
  }
}

/// Verifies that every 'blk-ref and 'sw-arm target in a candidate terminator resolves in the callee's blkidx.
[[nodiscard]] AlVal xa_air_opt_h_inline_term_refs_valid_p(auto ops, auto blkidx) {
  if (al_is_null(ops)) {
    return true;
  } else {
    const auto op = al_head(ops);
    const auto tag = xa_air_v_op_tag(op);
    if (al_eq(tag, al_sym("blk-ref"))) {
      if (al_is_null(al_get(blkidx, xa_air_v_op_arg1(op)))) {
        return nullptr;
      } else {
        return xa_air_opt_h_inline_term_refs_valid_p(al_tail(ops), blkidx);
      }
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      const auto bref = xa_air_v_op_arg2(op);
      if ((!(al_eq(xa_air_v_op_tag(bref), al_sym("blk-ref")))) ||
        al_is_null(al_get(blkidx, xa_air_v_op_arg1(bref)))) {
        return nullptr;
      } else {
        return xa_air_opt_h_inline_term_refs_valid_p(al_tail(ops), blkidx);
      }
    } else {
      return xa_air_opt_h_inline_term_refs_valid_p(al_tail(ops), blkidx);
    }
  }
}

/// Checks whether block 0 has any incoming CFG edge, which disqualifies entry-block splicing during multi-block inlining.
[[nodiscard]] AlVal xa_air_opt_h_inline_entry_has_pred_p(auto blocks, auto b, auto nb, auto blkidx) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto succs = xa_air_opt_blk_succs(al_vec_ref(blocks, b), blkidx);
    if (al_truthy(xa_air_opt_list_has_eq_p(succs, int64_t{0}))) {
      return true;
    } else {
      return xa_air_opt_h_inline_entry_has_pred_p(blocks, al_fx_add(b, int64_t{1}), nb, blkidx);
    }
  }
}

/// Iterative three-color DFS (gray=1, black=2) detecting back-edges from one starting block in a callee CFG.
[[nodiscard]] AlVal xa_air_opt_h_inline_dfs_acyclic(auto stk, auto color, auto blocks, auto blkidx) {
  if (al_is_null(stk)) {
    return al_cons(true, color);
  } else {
    const auto top = al_head(stk);
    const auto b = al_head(top);
    const auto rem = al_tail(top);
    if (al_is_null(rem)) {
      return xa_air_opt_h_inline_dfs_acyclic(
        al_tail(stk),
        al_put(color, b, int64_t{2}),
        blocks,
        blkidx
      );
    } else {
      const auto s = al_head(rem);
      const auto nstk = al_cons(al_cons(b, al_tail(rem)), al_tail(stk));
      const auto sc = al_get(color, s);
      if ((!al_is_null(sc)) && (sc == int64_t{1})) {
        return al_cons(nullptr, color);
      } else if ((!al_is_null(sc)) && (sc == int64_t{2})) {
        return xa_air_opt_h_inline_dfs_acyclic(nstk, color, blocks, blkidx);
      } else {
        const auto ss = xa_air_opt_blk_succs(al_vec_ref(blocks, s), blkidx);
        return xa_air_opt_h_inline_dfs_acyclic(
          al_cons(al_cons(s, ss), nstk),
          al_put(color, s, int64_t{1}),
          blocks,
          blkidx
        );
      }
    }
  }
}

/// Runs three-color cycle detection across all blocks of a callee to prove its CFG is a DAG.
[[nodiscard]] AlVal xa_air_opt_h_inline_acyclic_all_p(auto b, auto nb, auto color, auto blocks, auto blkidx) {
  if (b >= nb) {
    return true;
  } else if (!(al_is_null(al_get(color, b)))) {
    return xa_air_opt_h_inline_acyclic_all_p(al_fx_add(b, int64_t{1}), nb, color, blocks, blkidx);
  } else {
    const auto ss = xa_air_opt_blk_succs(al_vec_ref(blocks, b), blkidx);
    const auto dr = xa_air_opt_h_inline_dfs_acyclic(
      al_list(al_cons(b, ss)),
      al_put(color, b, int64_t{1}),
      blocks,
      blkidx
    );
    if (al_is_null(al_head(dr))) {
      return nullptr;
    } else {
      return xa_air_opt_h_inline_acyclic_all_p(
        al_fx_add(b, int64_t{1}),
        nb,
        al_tail(dr),
        blocks,
        blkidx
      );
    }
  }
}

/// Proves a multi-block callee is acyclic and has an entry block with no predecessors before splicing.
[[nodiscard]] AlVal xa_air_opt_h_inline_acyclic_p(auto blocks, auto blkidx) {
  const auto nb = al_len(blocks);
  return al_and(
    (!(al_truthy(xa_air_opt_h_inline_entry_has_pred_p(blocks, int64_t{0}, nb, blkidx)))),
    [&]() -> AlVal {
      return xa_air_opt_h_inline_acyclic_all_p(int64_t{0}, nb, AlMap{}, blocks, blkidx);
    }
  );
}

/// Validates the instruction budget (`max-insts` whole-callee cap), presence of at least one return, and clone
/// safety of a DAG candidate. Multiple `ret` blocks are allowed: `xa-air-opt-h-inline-clone-term` converts each
/// into a jump passing all return values to the caller's split continuation block.
[[nodiscard]] AlVal xa_air_opt_h_inline_multi_blks_ok_p(auto blocks, auto b, auto nb, auto nrets, auto valtbl, auto blkidx, auto data_kinds, auto tot_insts, auto ret_count, auto max_insts, auto callee_name) {
  if (b >= nb) {
    return (ret_count >= int64_t{1});
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = al_len(insts);
    const auto ntot = al_fx_add(tot_insts, ni);
    const auto term = xa_air_blk_term(blk);
    const auto nret = al_if(al_equal(al_str(xa_air_term_op(term)), "ret"), [&]() { return al_fx_add(ret_count, int64_t{1}); }, [&]() { return ret_count; });
    if ((al_fx_add(ntot, nb) <= max_insts) &&
      (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) &&
      al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_blk_params(blk), valtbl)) &&
      al_truthy(xa_air_opt_h_inline_insts_ok_p(
        insts,
        int64_t{0},
        ni,
        valtbl,
        data_kinds,
        true,
        callee_name
      )) &&
      al_truthy(xa_air_opt_h_inline_term_ok_p(term, nrets, data_kinds, true, callee_name)) &&
      al_truthy(xa_air_opt_h_inline_term_refs_valid_p(xa_air_term_args(term), blkidx))) {
      return xa_air_opt_h_inline_multi_blks_ok_p(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        nrets,
        valtbl,
        blkidx,
        data_kinds,
        ntot,
        nret,
        max_insts,
        callee_name
      );
    } else {
      return nullptr;
    }
  }
}

/// True when `insts[i..n)` has no heavy generic BigInt/box op (`h.div`, `h.mod`, `h.f64.box`).
// local
[[nodiscard]] bool xa_air_opt_h_mv_no_heavy_insts_p(auto insts, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto op = al_str(xa_air_inst_op(al_vec_ref(insts, i)));
    if (al_equal(op, "h.div") || al_equal(op, "h.mod") || al_equal(op, "h.f64.box")) {
      return false;
    } else {
      return xa_air_opt_h_mv_no_heavy_insts_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// True when `blocks[b..nb)` has no heavy generic BigInt/box op (admits >12-block pure multi-value DAGs).
// local
[[nodiscard]] bool xa_air_opt_h_mv_no_heavy_p(auto blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return true;
  } else {
    const auto is = xa_air_blk_insts(al_vec_ref(blocks, b));
    return (xa_air_opt_h_mv_no_heavy_insts_p(is, int64_t{0}, al_len(is)) &&
      xa_air_opt_h_mv_no_heavy_p(blocks, al_fx_add(b, int64_t{1}), nb));
  }
}

/// Classifies a small leaf or bounded acyclic decision tree for inlining under the caller's growth budget. Pure
/// (`caps == 0`) fast multi-value (`2..4` returns) DAGs get `<= 96` insts / `<= 28` blocks (other pure MV: `64` / `12`;
/// impure MV: `160` / `28`), keeping `--opt-size`, `--wasm-compact`, and code size tightly bounded.
[[nodiscard]] AlVal xa_air_opt_h_inline_callee_ok_p(auto fn, auto data_kinds) {
  if (al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(fn))) {
    return nullptr;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    const auto valtbl = xa_air_fn_valtbl(fn);
    const auto nrets = xa_list_len(xa_air_fn_rets(fn));
    const auto pure_p = al_equal(xa_air_fn_caps(fn), int64_t{0});
    const auto compact_p = xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "wasm-compact");
    const auto size_p = al_or(
      compact_p,
      [&]() -> AlVal {
        return xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "opt-size");
      }
    );
    const auto mv_fast = al_and(
      pure_p,
      [&]() -> AlVal {
        return ((nrets > int64_t{1}) && xa_air_opt_h_mv_no_heavy_p(blocks, int64_t{0}, nb));
      }
    );
    const auto max_insts = [&]() -> AlVal {
      if (al_truthy(compact_p)) {
        return int64_t{10};
      } else if (al_truthy(size_p)) {
        return int64_t{12};
      } else if (al_truthy(pure_p)) {
        if (nrets > int64_t{1}) {
          if (al_truthy(mv_fast)) {
            return int64_t{96};
          } else {
            return int64_t{64};
          }
        } else {
          return int64_t{720};
        }
      } else if (nrets > int64_t{1}) {
        return int64_t{160};
      } else {
        return int64_t{180};
      }
    }();
    const auto dk_fn = [&]() -> AlVal {
      const auto d0 = xa_air_opt_sroa_inl_kinds(fn, data_kinds);
      if (nrets > int64_t{1}) {
        return al_put(d0, al_sym("mv-rt"), true);
      } else {
        return d0;
      }
    }();
    if (nb == int64_t{1}) {
      const auto blk0 = al_at_c<0>(blocks);
      const auto insts = xa_air_blk_insts(blk0);
      const auto term = xa_air_blk_term(blk0);
      return al_and(
        (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk0), "handler")))),
        [&]() -> AlVal {
          return al_and(
            (al_len(insts) <= [&]() -> AlVal {
              if (al_truthy(compact_p)) {
                return int64_t{10};
              } else if (al_truthy(size_p)) {
                return int64_t{12};
              } else if (al_truthy(pure_p)) {
                return int64_t{120};
              } else {
                return int64_t{40};
              }
            }()),
            [&]() -> AlVal {
              return al_and(
                xa_air_opt_h_inline_term_ok_p(term, nrets, dk_fn, nullptr, xa_air_fn_name(fn)),
                [&]() -> AlVal {
                  return al_and(
                    (xa_list_len(xa_air_blk_params(blk0)) == xa_list_len(xa_air_fn_params(fn))),
                    [&]() -> AlVal {
                      return al_and(
                        xa_air_opt_h_inline_params_ok_p(xa_air_fn_params(fn), valtbl),
                        [&]() -> AlVal {
                          return xa_air_opt_h_inline_insts_ok_p(
                            insts,
                            int64_t{0},
                            al_len(insts),
                            valtbl,
                            dk_fn,
                            nullptr,
                            xa_air_fn_name(fn)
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
    } else if ((!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "opt-size")))) &&
      (nb >= int64_t{2}) &&
      (nrets <= int64_t{4}) &&
      al_truthy([&]() -> AlVal {
        if (al_truthy(compact_p)) {
          return (nb <= int64_t{3});
        } else if (al_truthy(pure_p)) {
          return (nb <= [&]() -> AlVal {
            if (nrets > int64_t{1}) {
              if (al_truthy(mv_fast)) {
                return int64_t{28};
              } else {
                return int64_t{12};
              }
            } else {
              return int64_t{360};
            }
          }());
        } else {
          return (nb <= ((nrets > int64_t{1}) ? int64_t{28} : int64_t{36}));
        }
      }())) {
      const auto blk0 = al_at_c<0>(blocks);
      const auto blkidx = xa_air_fn_blkidx(fn);
      return al_and(
        (xa_list_len(xa_air_blk_params(blk0)) == xa_list_len(xa_air_fn_params(fn))),
        [&]() -> AlVal {
          return al_and(
            xa_air_opt_h_inline_multi_blks_ok_p(
              blocks,
              int64_t{0},
              nb,
              nrets,
              valtbl,
              blkidx,
              dk_fn,
              int64_t{0},
              int64_t{0},
              max_insts,
              xa_air_fn_name(fn)
            ),
            [&]() -> AlVal {
              return xa_air_opt_h_inline_acyclic_p(blocks, blkidx);
            }
          );
        }
      );
    } else {
      return nullptr;
    }
  }
}

/// Indexes each module function name to its declared AIR return-type list.
// local
[[nodiscard]] AlVal xa_air_opt_h_inline_build_rets_map(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    return xa_air_opt_h_inline_build_rets_map(
      al_tail(fns),
      al_put(acc, xa_air_fn_name(fn), xa_air_fn_rets(fn))
    );
  }
}

/// True when every `tailcall` / `tailcall.u` terminator in `blocks` targets a known function whose return
/// signature exactly matches `fn-rets` (required because rewriting `tailcall g` to non-tail `(call g ...)`
/// enforces exact call return-arity match, unlike shorter-returning `val` tailcalls).
// local
[[nodiscard]] AlVal xa_air_opt_h_inline_tc_rets_match_p(auto blocks, auto b, auto nb, auto fn_rets, auto rets_map) {
  if (b >= nb) {
    return true;
  } else {
    const auto term = xa_air_blk_term(al_vec_ref(blocks, b));
    if (al_is_null(term)) {
      return nullptr;
    } else {
      const auto opstr = al_str(xa_air_term_op(term));
      const auto targs = xa_air_term_args(term);
      if (al_equal(opstr, "tailcall") || al_equal(opstr, "tailcall.u")) {
        const auto tgt = al_if((al_is_pair(targs) && al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("imm-sym"))), [&]() { return al_str(xa_air_v_op_arg1(al_head(targs))); }, [&]() { return nullptr; });
        if ((!al_is_null(tgt)) && al_has(rets_map, tgt) && al_equal(al_get(rets_map, tgt), fn_rets)) {
          return xa_air_opt_h_inline_tc_rets_match_p(
            blocks,
            al_fx_add(b, int64_t{1}),
            nb,
            fn_rets,
            rets_map
          );
        } else {
          return nullptr;
        }
      } else {
        return xa_air_opt_h_inline_tc_rets_match_p(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          fn_rets,
          rets_map
        );
      }
    }
  }
}

/// Accumulates inline-eligible module callees whose tailcalls match their own return signature.
[[nodiscard]] AlVal xa_air_opt_h_inline_build_cands_loop(auto fns, auto data_kinds, auto rets_map, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    const auto blks = xa_air_fn_blocks(fn);
    const auto ok = al_and(
      xa_air_opt_h_inline_callee_ok_p(fn, data_kinds),
      [&]() -> AlVal {
        return xa_air_opt_h_inline_tc_rets_match_p(
          blks,
          int64_t{0},
          al_len(blks),
          xa_air_fn_rets(fn),
          rets_map
        );
      }
    );
    const auto nacc = al_if(al_truthy(ok), [&]() { return al_put(acc, xa_air_fn_name(fn), fn); }, [&]() { return acc; });
    return xa_air_opt_h_inline_build_cands_loop(al_tail(fns), data_kinds, rets_map, nacc);
  }
}

/// Collects all module functions passing xa-air-opt-h-inline-callee-ok-p and tailcall return parity into a callee map.
[[nodiscard]] AlVal xa_air_opt_h_inline_build_cands(auto fns, auto data_kinds, auto acc) {
  return xa_air_opt_h_inline_build_cands_loop(
    fns,
    data_kinds,
    xa_air_opt_h_inline_build_rets_map(fns, AlMap{}),
    acc
  );
}

/// Verifies that call-site argument count and SSA types exactly match the callee's entry parameters.
[[nodiscard]] AlVal xa_air_opt_h_inline_args_match_p(auto cargs, auto cparams, auto valtbl) {
  if (al_is_null(cargs) && al_is_null(cparams)) {
    return true;
  } else if (al_is_null(cargs) || al_is_null(cparams)) {
    return nullptr;
  } else {
    const auto aty = xa_air_v_op_type(al_head(cargs), valtbl);
    const auto pty = xa_air_v_param_type(al_head(cparams));
    if ((!al_is_null(aty)) && al_truthy(xa_air_type_eq_p(aty, pty))) {
      return xa_air_opt_h_inline_args_match_p(al_tail(cargs), al_tail(cparams), valtbl);
    } else {
      return nullptr;
    }
  }
}

/// Verifies that call-site destination count and SSA types exactly match the callee's return signature.
[[nodiscard]] AlVal xa_air_opt_h_inline_dsts_match_p(auto dsts, auto frets) {
  if (al_is_null(dsts) && al_is_null(frets)) {
    return true;
  } else if (al_is_null(dsts) || al_is_null(frets)) {
    return nullptr;
  } else {
    if (al_truthy(xa_air_type_eq_p(xa_air_v_dst_type(al_head(dsts)), al_head(frets)))) {
      return xa_air_opt_h_inline_dsts_match_p(al_tail(dsts), al_tail(frets));
    } else {
      return nullptr;
    }
  }
}

/// Substitutes a cloned callee 'var operand through the inliner's fresh-name/argument map.
[[nodiscard]] AlVal xa_air_opt_h_inline_subst_op(auto opnd, auto subst) {
  if (al_is_pair(opnd) && al_eq(al_head(opnd), al_sym("var"))) {
    const auto rep = al_get(subst, al_nth(int64_t{1}, opnd));
    if (al_is_null(rep)) {
      return opnd;
    } else {
      return rep;
    }
  } else {
    return opnd;
  }
}

/// Applies the inliner's variable-renaming map across a list of cloned callee operands.
[[nodiscard]] AlVal xa_air_opt_h_inline_subst_ops(auto ops, auto subst, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_h_inline_subst_ops(
      al_tail(ops),
      subst,
      al_cons(xa_air_opt_h_inline_subst_op(al_head(ops), subst), acc)
    );
  }
}

/// Rewrites variable names inside ("len-of" v) facts on cloned instructions, dropping the fact if replaced by a non-var.
[[nodiscard]] AlVal xa_air_opt_h_inline_rename_fact(auto f, auto subst) {
  if (al_is_pair(f) && al_equal(al_head(f), "len-of") && al_is_pair(al_tail(f))) {
    const auto rep = xa_air_opt_h_inline_subst_op(al_list(al_sym("var"), al_nth(int64_t{1}, f)), subst);
    if (al_eq(xa_air_v_op_tag(rep), al_sym("var"))) {
      return al_list("len-of", xa_air_v_op_arg1(rep));
    } else {
      return nullptr;
    }
  } else {
    return f;
  }
}

/// Renames all variable-bearing facts on a cloned callee instruction.
[[nodiscard]] AlVal xa_air_opt_h_inline_rename_facts(auto facts, auto subst, auto acc) {
  if (al_is_null(facts)) {
    return al_reverse(acc);
  } else {
    const auto nf = xa_air_opt_h_inline_rename_fact(al_head(facts), subst);
    return xa_air_opt_h_inline_rename_facts(
      al_tail(facts),
      subst,
      al_if(al_is_null(nf), [&]() { return acc; }, [&]() { return al_cons(nf, acc); })
    );
  }
}

/// Binds callee parameters to call-site args, materializing h.const temps for non-var val args to keep 'var invariants.
[[nodiscard]] AlVal xa_air_opt_h_inline_bind_params(auto cparams, auto cargs, auto src, auto used_names, auto cur_vt, auto cnt, auto inl_subst, auto acc, auto emitted) {
  if (al_is_null(cparams)) {
    return al_list(used_names, cur_vt, cnt, inl_subst, acc, emitted);
  } else {
    const auto p = al_head(cparams);
    const auto pname = xa_air_v_param_name(p);
    const auto pty = xa_air_v_param_type(p);
    const auto carg = al_head(cargs);
    if (al_eq(xa_air_v_op_tag(carg), al_sym("var"))) {
      return xa_air_opt_h_inline_bind_params(
        al_tail(cparams),
        al_tail(cargs),
        src,
        used_names,
        cur_vt,
        cnt,
        al_put(inl_subst, pname, carg),
        acc,
        emitted
      );
    } else if (al_equal(al_str(pty), "val")) {
      const auto fr = xa_air_opt_fresh_var(al_cat(pname, "_i"), cnt, used_names);
      const auto tname = al_head(fr);
      const auto pf = xa_air_opt_h_def_proven_fact("h.const", al_list(carg));
      const auto nfacts = al_if(al_is_null(pf), [&]() { return nullptr; }, [&]() { return al_list(pf); });
      const auto cins = xa_air_mk_inst(
        al_list(al_list(tname, "val")),
        "h.const",
        al_list(carg),
        nfacts,
        src,
        nullptr
      );
      return xa_air_opt_h_inline_bind_params(
        al_tail(cparams),
        al_tail(cargs),
        src,
        al_put(used_names, tname, true),
        al_put(cur_vt, tname, al_list(int64_t{-1}, "val", nfacts, int64_t{-1}, int64_t{-1}, "h.const")),
        al_tail(fr),
        al_put(inl_subst, pname, al_list(al_sym("var"), tname)),
        al_cons(cins, acc),
        al_fx_add(emitted, int64_t{1})
      );
    } else {
      return xa_air_opt_h_inline_bind_params(
        al_tail(cparams),
        al_tail(cargs),
        src,
        used_names,
        cur_vt,
        cnt,
        al_put(inl_subst, pname, carg),
        acc,
        emitted
      );
    }
  }
}

/// Allocates caller-unique SSA names for a cloned instruction's destinations and records them in inl-subst and valtbl.
[[nodiscard]] AlVal xa_air_opt_h_inline_rename_dsts(auto cdsts, auto inst_facts, auto op, auto used_names, auto cur_vt, auto cnt, auto inl_subst, auto acc) {
  if (al_is_null(cdsts)) {
    return al_list(al_reverse(acc), used_names, cur_vt, cnt, inl_subst);
  } else {
    const auto d = al_head(cdsts);
    const auto dname = xa_air_v_dst_name(d);
    const auto dty = xa_air_v_dst_type(d);
    const auto fr = xa_air_opt_fresh_var(al_cat(dname, "_i"), cnt, used_names);
    const auto ndname = al_head(fr);
    const auto ncnt = al_tail(fr);
    const auto nused = al_put(used_names, ndname, true);
    const auto ncur_vt = al_put(cur_vt, ndname, al_list(int64_t{-1}, dty, inst_facts, int64_t{-1}, int64_t{-1}, op));
    const auto nsubst = al_put(inl_subst, dname, al_list(al_sym("var"), ndname));
    return xa_air_opt_h_inline_rename_dsts(
      al_tail(cdsts),
      inst_facts,
      op,
      nused,
      ncur_vt,
      ncnt,
      nsubst,
      al_cons(al_list(ndname, dty), acc)
    );
  }
}

/// Clones a callee block's instructions into the caller with fresh destinations, substituted args, renamed facts, and source spans.
[[nodiscard]] AlVal xa_air_opt_h_inline_clone_insts(auto cinsts, auto i, auto n, auto call_src, auto used_names, auto cur_vt, auto cnt, auto inl_subst, auto acc) {
  if (i >= n) {
    return al_list(used_names, cur_vt, cnt, inl_subst, acc);
  } else {
    const auto cins = al_vec_ref(cinsts, i);
    const auto op = xa_air_inst_op(cins);
    const auto cfacts = xa_air_inst_facts(cins);
    const auto nargs = xa_air_opt_h_inline_subst_ops(xa_air_inst_args(cins), inl_subst, nullptr);
    const auto dr = xa_air_opt_h_inline_rename_dsts(
      xa_air_inst_dsts(cins),
      cfacts,
      op,
      used_names,
      cur_vt,
      cnt,
      inl_subst,
      nullptr
    );
    const auto ndsts = al_nth(int64_t{0}, dr);
    const auto u1 = al_nth(int64_t{1}, dr);
    const auto vt1 = al_nth(int64_t{2}, dr);
    const auto cnt1 = al_nth(int64_t{3}, dr);
    const auto sub1 = al_nth(int64_t{4}, dr);
    const auto nfacts = xa_air_opt_h_inline_rename_facts(cfacts, sub1, nullptr);
    const auto csrc = xa_dws_inl_merge(xa_air_inst_src(cins), call_src);
    const auto nins = xa_air_mk_inst(ndsts, op, nargs, nfacts, csrc, xa_air_inst_attrs(cins));
    return xa_air_opt_h_inline_clone_insts(
      cinsts,
      al_fx_add(i, int64_t{1}),
      n,
      call_src,
      u1,
      vt1,
      cnt1,
      sub1,
      al_cons(nins, acc)
    );
  }
}

/// Wires single-block callee return values to call destinations via ret-subst (for vars) or materialized const ops (for immediates).
[[nodiscard]] AlVal xa_air_opt_h_inline_bind_rets(auto dsts, auto srets, auto src, auto ret_subst, auto acc, auto emitted) {
  if (al_is_null(dsts)) {
    return al_list(ret_subst, acc, emitted);
  } else {
    const auto d = al_head(dsts);
    const auto dname = xa_air_v_dst_name(d);
    const auto dty = xa_air_v_dst_type(d);
    const auto r = al_head(srets);
    if (al_eq(xa_air_v_op_tag(r), al_sym("var"))) {
      return xa_air_opt_h_inline_bind_rets(
        al_tail(dsts),
        al_tail(srets),
        src,
        al_put(ret_subst, dname, r),
        acc,
        emitted
      );
    } else if (al_equal(al_str(dty), "val")) {
      const auto pf = xa_air_opt_h_def_proven_fact("h.const", al_list(r));
      const auto nfacts = al_if(al_is_null(pf), [&]() { return nullptr; }, [&]() { return al_list(pf); });
      const auto cins = xa_air_mk_inst(al_list(d), "h.const", al_list(r), nfacts, src, nullptr);
      return xa_air_opt_h_inline_bind_rets(
        al_tail(dsts),
        al_tail(srets),
        src,
        ret_subst,
        al_cons(cins, acc),
        al_fx_add(emitted, int64_t{1})
      );
    } else if (al_equal(al_str(dty), "i64") && al_eq(xa_air_v_op_tag(r), al_sym("imm-i"))) {
      const auto cins = xa_air_mk_inst(
        al_list(d),
        "l.add",
        al_list(r, al_list(al_sym("imm-i"), int64_t{0})),
        nullptr,
        src,
        nullptr
      );
      return xa_air_opt_h_inline_bind_rets(
        al_tail(dsts),
        al_tail(srets),
        src,
        ret_subst,
        al_cons(cins, acc),
        al_fx_add(emitted, int64_t{1})
      );
    } else {
      return xa_air_opt_h_inline_bind_rets(
        al_tail(dsts),
        al_tail(srets),
        src,
        al_put(ret_subst, dname, r),
        acc,
        emitted
      );
    }
  }
}

/// Sums instruction counts across a callee's blocks to enforce the per-caller 200-inst inlining budget.
[[nodiscard]] AlVal xa_air_opt_h_inline_count_insts_blks(auto blocks, auto b, auto nb, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    return xa_air_opt_h_inline_count_insts_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_fx_add(acc, al_len(xa_air_blk_insts(al_vec_ref(blocks, b))))
    );
  }
}

/// Seeds the caller's used-block-name set so cloned callee blocks and split continuations never collide.
[[nodiscard]] AlVal xa_air_opt_h_inline_seed_bnames(auto blocks, auto b, auto nb, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    return xa_air_opt_h_inline_seed_bnames(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_put(acc, xa_air_blk_name(al_vec_ref(blocks, b)), true)
    );
  }
}

/// Allocates fresh caller-unique block names for every block of a multi-block callee.
[[nodiscard]] AlVal xa_air_opt_h_inline_alloc_bnames(auto blocks, auto b, auto nb, auto used_bnames, auto b_cnt, auto bname_map) {
  if (b >= nb) {
    return al_list(used_bnames, b_cnt, bname_map);
  } else {
    const auto old_bn = xa_air_blk_name(al_vec_ref(blocks, b));
    const auto fr = xa_air_opt_fresh_var(al_cat(old_bn, "_ib"), b_cnt, used_bnames);
    const auto new_bn = al_head(fr);
    const auto ncnt = al_tail(fr);
    return xa_air_opt_h_inline_alloc_bnames(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_put(used_bnames, new_bn, true),
      ncnt,
      al_put(bname_map, old_bn, new_bn)
    );
  }
}

/// Allocates fresh SSA names for a cloned non-entry callee block's parameters and updates inl-subst and valtbl.
[[nodiscard]] AlVal xa_air_opt_h_inline_rename_bparams(auto bparams, auto used_names, auto cur_vt, auto cnt, auto inl_subst, auto acc) {
  if (al_is_null(bparams)) {
    return al_list(al_reverse(acc), used_names, cur_vt, cnt, inl_subst);
  } else {
    const auto p = al_head(bparams);
    const auto pname = xa_air_v_param_name(p);
    const auto pty = xa_air_v_param_type(p);
    const auto pfacts = xa_air_v_param_facts(p);
    const auto fr = xa_air_opt_fresh_var(al_cat(pname, "_i"), cnt, used_names);
    const auto npname = al_head(fr);
    const auto ncnt = al_tail(fr);
    const auto nused = al_put(used_names, npname, true);
    const auto ncur_vt = al_put(cur_vt, npname, al_list(int64_t{-1}, pty, pfacts, int64_t{-1}, int64_t{-1}, "param"));
    const auto nsubst = al_put(inl_subst, pname, al_list(al_sym("var"), npname));
    return xa_air_opt_h_inline_rename_bparams(
      al_tail(bparams),
      nused,
      ncur_vt,
      ncnt,
      nsubst,
      al_cons(al_list(npname, pty, pfacts), acc)
    );
  }
}

/// Remaps a cloned 'blk-ref target label through bname-map and substitutes its block-argument operands.
[[nodiscard]] AlVal xa_air_opt_h_inline_rewrite_blk_ref(auto opnd, auto inl_subst, auto bname_map) {
  const auto old_bn = al_nth(int64_t{1}, opnd);
  const auto new_bn = al_get(bname_map, old_bn);
  return al_list(
    al_sym("blk-ref"),
    al_if(al_is_null(new_bn), [&]() { return old_bn; }, [&]() { return new_bn; }),
    xa_air_opt_h_inline_subst_ops(al_nth(int64_t{2}, opnd), inl_subst, nullptr)
  );
}

/// Rewrites a single terminator operand ('var, 'blk-ref, or 'sw-arm) for a cloned callee block.
[[nodiscard]] AlVal xa_air_opt_h_inline_rewrite_term_op(auto opnd, auto inl_subst, auto bname_map) {
  if (!al_is_pair(opnd)) {
    return opnd;
  } else {
    const auto tag = al_head(opnd);
    if (al_eq(tag, al_sym("var"))) {
      return xa_air_opt_h_inline_subst_op(opnd, inl_subst);
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_air_opt_h_inline_rewrite_blk_ref(opnd, inl_subst, bname_map);
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      const auto tgt = al_nth(int64_t{2}, opnd);
      return al_list(
        al_sym("sw-arm"),
        al_nth(int64_t{1}, opnd),
        al_if((al_is_pair(tgt) && al_eq(al_head(tgt), al_sym("blk-ref"))), [&]() { return xa_air_opt_h_inline_rewrite_blk_ref(tgt, inl_subst, bname_map); }, [&]() { return tgt; })
      );
    } else {
      return opnd;
    }
  }
}

/// Rewrites all operands of a cloned callee block's non-return terminator.
[[nodiscard]] AlVal xa_air_opt_h_inline_rewrite_term_ops(auto ops, auto inl_subst, auto bname_map, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_h_inline_rewrite_term_ops(
      al_tail(ops),
      inl_subst,
      bname_map,
      al_cons(xa_air_opt_h_inline_rewrite_term_op(al_head(ops), inl_subst, bname_map), acc)
    );
  }
}

/// Clones a multi-block callee terminator, lowering ret into a jump to the caller's split continuation block.
[[nodiscard]] AlVal xa_air_opt_h_inline_clone_term(auto term, auto post_bname, auto call_src, auto inl_subst, auto bname_map) {
  const auto opstr = al_str(xa_air_term_op(term));
  const auto targs = xa_air_term_args(term);
  const auto tsrc = xa_dws_inl_merge(xa_air_term_src(term), call_src);
  if (al_equal(opstr, "ret")) {
    const auto srets = xa_air_opt_h_inline_subst_ops(targs, inl_subst, nullptr);
    return xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), post_bname, srets)),
      tsrc,
      nullptr
    );
  } else {
    return xa_air_mk_term(
      xa_air_term_op(term),
      xa_air_opt_h_inline_rewrite_term_ops(targs, inl_subst, bname_map, nullptr),
      tsrc,
      xa_air_term_attrs(term)
    );
  }
}

/// Allocates fresh caller-unique SSA dsts (names `_tc_r0`..`_tc_r{k-1}`) of types `frets` for a tailcall rewrite,
/// registering each in `cur-vt`. Returns (list dsts var-ops used-names cur-vt cnt) with var-ops as the `(var name)`
/// operand list the follow-on `jump` will carry as continuation-block arguments.
[[nodiscard]] AlVal xa_air_opt_h_inline_tc_fresh_dsts(auto frets, auto i, auto n, auto used_names, auto cur_vt, auto cnt, auto dsts_acc, auto vars_acc) {
  if (i >= n) {
    return al_list(al_reverse(dsts_acc), al_reverse(vars_acc), used_names, cur_vt, cnt);
  } else {
    const auto ty = al_head(frets);
    const auto fr = xa_air_opt_fresh_var("_tc_r", cnt, used_names);
    const auto nm = al_head(fr);
    const auto ncnt = al_tail(fr);
    return xa_air_opt_h_inline_tc_fresh_dsts(
      al_tail(frets),
      al_fx_add(i, int64_t{1}),
      n,
      al_put(used_names, nm, true),
      al_put(cur_vt, nm, al_list(int64_t{-1}, ty, nullptr, int64_t{-1}, int64_t{-1}, "call")),
      ncnt,
      al_cons(al_list(nm, ty), dsts_acc),
      al_cons(al_list(al_sym("var"), nm), vars_acc)
    );
  }
}

/// Tailcall-aware variant of `xa-air-opt-h-inline-clone-term` used by `xa-air-opt-h-inline-clone-blks-rpo-tc`.
/// Lowers `ret` into a jump to the caller's split continuation block, and lowers a non-self direct `tailcall` /
/// `tailcall.u` (as pre-validated by `xa-air-opt-h-inline-term-ok-p`) into a `(call g ...)` + `(jump post-bname ...)`
/// pair so fast-path / cold-slow-path helpers inline end-to-end. Returns (list new-term extra-insts used cur-vt cnt);
/// extra-insts is nil for non-tailcall terminators.
[[nodiscard]] AlVal xa_air_opt_h_inline_clone_term_tc(auto term, auto post_bname, auto call_src, auto inl_subst, auto bname_map, auto frets, auto mv_exact_p, auto used_names, auto cur_vt, auto cnt) {
  const auto opstr = al_str(xa_air_term_op(term));
  const auto targs = xa_air_term_args(term);
  const auto tsrc = xa_dws_inl_merge(xa_air_term_src(term), call_src);
  if (al_equal(opstr, "ret")) {
    const auto srets = xa_air_opt_h_inline_subst_ops(targs, inl_subst, nullptr);
    return al_list(
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), post_bname, srets)),
        tsrc,
        nullptr
      ),
      nullptr,
      used_names,
      cur_vt,
      cnt
    );
  } else if (al_equal(opstr, "tailcall") || al_equal(opstr, "tailcall.u")) {
    const auto nargs = xa_air_opt_h_inline_subst_ops(targs, inl_subst, nullptr);
    const auto tattrs0 = xa_air_term_attrs(term);
    const auto nrets = xa_list_len(frets);
    const auto tattrs = [&]() -> AlVal {
      if (al_truthy(mv_exact_p) &&
        (nrets >= int64_t{2}) &&
        al_is_null(xa_air_v_get_attr(tattrs0, "mv-exact")) &&
        (!(al_truthy(xa_air_v_has_attr_p(tattrs0, "ret-guard"))))) {
        return al_cons(al_list("mv-exact", true), tattrs0);
      } else {
        return tattrs0;
      }
    }();
    const auto fr = xa_air_opt_h_inline_tc_fresh_dsts(
      frets,
      int64_t{0},
      nrets,
      used_names,
      cur_vt,
      cnt,
      nullptr,
      nullptr
    );
    const auto ndsts = al_nth(int64_t{0}, fr);
    const auto nvars = al_nth(int64_t{1}, fr);
    const auto u1 = al_nth(int64_t{2}, fr);
    const auto vt1 = al_nth(int64_t{3}, fr);
    const auto cnt1 = al_nth(int64_t{4}, fr);
    const auto call_op = (al_equal(opstr, "tailcall.u") ? "call.u" : "call");
    const auto call_ins = xa_air_mk_inst(ndsts, call_op, nargs, nullptr, tsrc, tattrs);
    const auto jump_term = xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), post_bname, nvars)),
      tsrc,
      nullptr
    );
    return al_list(jump_term, al_list(call_ins), u1, vt1, cnt1);
  } else {
    return al_list(
      xa_air_mk_term(
        xa_air_term_op(term),
        xa_air_opt_h_inline_rewrite_term_ops(targs, inl_subst, bname_map, nullptr),
        tsrc,
        xa_air_term_attrs(term)
      ),
      nullptr,
      used_names,
      cur_vt,
      cnt
    );
  }
}

/// Clones a multi-block callee's blocks in RPO order into extra-blks-m so value renamings dominate all cloned uses.
[[nodiscard]] AlVal xa_air_opt_h_inline_clone_blks_rpo(auto crpo, auto cblocks, auto bname_map, auto post_bname, auto call_src, auto used_names, auto cur_vt, auto cnt, auto inl_subst, auto next_bid, auto extra_blks_m) {
  if (al_is_null(crpo)) {
    return al_list(used_names, cur_vt, cnt, inl_subst, next_bid, extra_blks_m);
  } else {
    const auto cb = al_head(crpo);
    const auto cblk = al_vec_ref(cblocks, cb);
    const auto new_bn = al_get(bname_map, xa_air_blk_name(cblk));
    const auto pr = [&]() -> AlVal {
      if (cb == int64_t{0}) {
        return al_list(nullptr, used_names, cur_vt, cnt, inl_subst);
      } else {
        return xa_air_opt_h_inline_rename_bparams(
          xa_air_blk_params(cblk),
          used_names,
          cur_vt,
          cnt,
          inl_subst,
          nullptr
        );
      }
    }();
    const auto nbparams = al_nth(int64_t{0}, pr);
    const auto cinsts = xa_air_blk_insts(cblk);
    const auto cl = xa_air_opt_h_inline_clone_insts(
      cinsts,
      int64_t{0},
      al_len(cinsts),
      call_src,
      al_nth(int64_t{1}, pr),
      al_nth(int64_t{2}, pr),
      al_nth(int64_t{3}, pr),
      al_nth(int64_t{4}, pr),
      nullptr
    );
    const auto ninsts = xa_air_list_to_vec(al_reverse(al_nth(int64_t{4}, cl)));
    const auto nterm = xa_air_opt_h_inline_clone_term(
      xa_air_blk_term(cblk),
      post_bname,
      call_src,
      al_nth(int64_t{3}, cl),
      bname_map
    );
    [[maybe_unused]] const auto _x_th_1 = cblk;
    [[maybe_unused]] const auto _x_th_2 = xa_air_blk_attrs(_x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_mk_blk(next_bid, new_bn, nbparams, ninsts, nterm, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_put(extra_blks_m, next_bid, _x_th_3);
    return xa_air_opt_h_inline_clone_blks_rpo(
      al_tail(crpo),
      cblocks,
      bname_map,
      post_bname,
      call_src,
      al_nth(int64_t{0}, cl),
      al_nth(int64_t{1}, cl),
      al_nth(int64_t{2}, cl),
      al_nth(int64_t{3}, cl),
      al_fx_add(next_bid, int64_t{1}),
      _x_th_4
    );
  }
}

/// True when a candidate acyclic callee contains any `tailcall` / `tailcall.u` terminator that would, after
/// cloning via `xa-air-opt-h-inline-clone-term-tc`, lower to `(call caller-name ...) + (jump post ...)` inside
/// the caller: a non-tail self-recursion that the compiler can never prove bounded. Rejecting such inlinings
/// preserves mutual tail recursion (e.g. the classic `even-p` <-> `odd-p` pair) under our fast-path cold-call
/// inlining extension.
[[nodiscard]] AlVal xa_air_opt_h_inline_blk_tc_targets_p(auto blk, auto caller_name) {
  const auto term = xa_air_blk_term(blk);
  if (al_is_null(term)) {
    return nullptr;
  } else {
    const auto opstr = al_str(xa_air_term_op(term));
    const auto targs = xa_air_term_args(term);
    return ((al_equal(opstr, "tailcall") || al_equal(opstr, "tailcall.u")) &&
      al_is_pair(targs) &&
      al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("imm-sym")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_head(targs))), caller_name));
  }
}

/// Walks every block of a candidate callee rejecting it when any tailcall terminator targets caller-name.
[[nodiscard]] AlVal xa_air_opt_h_inline_callee_tc_safe_p(auto blocks, auto b, auto nb, auto caller_name) {
  if (b >= nb) {
    return true;
  } else if (al_truthy(xa_air_opt_h_inline_blk_tc_targets_p(al_vec_ref(blocks, b), caller_name))) {
    return nullptr;
  } else {
    return xa_air_opt_h_inline_callee_tc_safe_p(blocks, al_fx_add(b, int64_t{1}), nb, caller_name);
  }
}

/// Tailcall-aware RPO clone used by the fast-path / cold-slow-path AIR-H inliner: identical to
/// `xa-air-opt-h-inline-clone-blks-rpo` but threads `callee-frets` through `xa-air-opt-h-inline-clone-term-tc`
/// so block-ending `tailcall` / `tailcall.u` terminators are lowered into `(call g ...)` + `(jump post-bname ...)`.
[[nodiscard]] AlVal xa_air_opt_h_inline_clone_blks_rpo_tc(auto crpo, auto cblocks, auto bname_map, auto post_bname, auto call_src, auto callee_frets, auto mv_exact_p, auto used_names, auto cur_vt, auto cnt, auto inl_subst, auto next_bid, auto extra_blks_m) {
  if (al_is_null(crpo)) {
    return al_list(used_names, cur_vt, cnt, inl_subst, next_bid, extra_blks_m);
  } else {
    const auto cb = al_head(crpo);
    const auto cblk = al_vec_ref(cblocks, cb);
    const auto new_bn = al_get(bname_map, xa_air_blk_name(cblk));
    const auto pr = [&]() -> AlVal {
      if (cb == int64_t{0}) {
        return al_list(nullptr, used_names, cur_vt, cnt, inl_subst);
      } else {
        return xa_air_opt_h_inline_rename_bparams(
          xa_air_blk_params(cblk),
          used_names,
          cur_vt,
          cnt,
          inl_subst,
          nullptr
        );
      }
    }();
    const auto nbparams = al_nth(int64_t{0}, pr);
    const auto cinsts = xa_air_blk_insts(cblk);
    const auto cl = xa_air_opt_h_inline_clone_insts(
      cinsts,
      int64_t{0},
      al_len(cinsts),
      call_src,
      al_nth(int64_t{1}, pr),
      al_nth(int64_t{2}, pr),
      al_nth(int64_t{3}, pr),
      al_nth(int64_t{4}, pr),
      nullptr
    );
    const auto tr = xa_air_opt_h_inline_clone_term_tc(
      xa_air_blk_term(cblk),
      post_bname,
      call_src,
      al_nth(int64_t{3}, cl),
      bname_map,
      callee_frets,
      mv_exact_p,
      al_nth(int64_t{0}, cl),
      al_nth(int64_t{1}, cl),
      al_nth(int64_t{2}, cl)
    );
    const auto nterm = al_nth(int64_t{0}, tr);
    const auto tc_extra = al_nth(int64_t{1}, tr);
    const auto u2 = al_nth(int64_t{2}, tr);
    const auto vt2 = al_nth(int64_t{3}, tr);
    const auto cnt2 = al_nth(int64_t{4}, tr);
    const auto ninsts = xa_air_list_to_vec(al_reverse(al_if(al_is_null(tc_extra), [&]() { return al_nth(int64_t{4}, cl); }, [&]() { return al_cons(al_head(tc_extra), al_nth(int64_t{4}, cl)); })));
    return xa_air_opt_h_inline_clone_blks_rpo_tc(
      al_tail(crpo),
      cblocks,
      bname_map,
      post_bname,
      call_src,
      callee_frets,
      mv_exact_p,
      u2,
      vt2,
      cnt2,
      al_nth(int64_t{3}, cl),
      al_fx_add(next_bid, int64_t{1}),
      al_put(extra_blks_m, next_bid, xa_air_mk_blk(next_bid, new_bn, nbparams, ninsts, nterm, xa_air_blk_attrs(cblk)))
    );
  }
}

/// Operand is provably "fix"-tagged: fixnum-fitting `imm-i`, or SSA `var` whose valtbl facts carry "fix".
[[nodiscard]] AlVal xa_air_opt_h_op_proven_fix_p(auto opnd, auto valtbl) {
  const auto tag = xa_air_v_op_tag(opnd);
  if (al_eq(tag, al_sym("imm-i"))) {
    const auto v = xa_air_v_op_arg1(opnd);
    return al_and(
      al_is_int(v),
      [&]() -> AlVal {
        return al_and((!al_is_f64(v)), [&]() -> AlVal { return xa_air_l_fixnum_fits(v); });
      }
    );
  } else if (al_eq(tag, al_sym("var"))) {
    return xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(opnd), valtbl), "fix");
  } else {
    return nullptr;
  }
}

/// Builds a list of n booleans, all `v` (v=t seeds GFP all-true, v=nil marks unprovable exits).
[[nodiscard]] AlVal xa_air_opt_h_mkbs(auto n, auto v, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_air_opt_h_mkbs(al_fx_sub(n, int64_t{1}), v, al_cons(v, acc));
  }
}

/// Pairwise-AND of two equal-length boolean lists.
[[nodiscard]] AlVal xa_air_opt_h_and_bools(auto xs, auto ys, auto acc) {
  if (al_is_null(xs) || al_is_null(ys)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_h_and_bools(
      al_tail(xs),
      al_tail(ys),
      al_cons(al_and(al_head(xs), [&]() -> AlVal { return al_head(ys); }), acc)
    );
  }
}

/// Per-slot fix booleans for a `ret` operand list; args shorter than nrets fill with nil.
[[nodiscard]] AlVal xa_air_opt_h_ret_args_fix(auto args, auto valtbl, auto i, auto nrets, auto acc) {
  if (i >= nrets) {
    return al_reverse(acc);
  } else {
    const auto a = al_if((i < xa_list_len(args)), [&]() { return al_nth(i, args); }, [&]() { return nullptr; });
    return xa_air_opt_h_ret_args_fix(
      args,
      valtbl,
      al_fx_add(i, int64_t{1}),
      nrets,
      al_cons(al_and((!al_is_null(a)), [&]() -> AlVal { return xa_air_opt_h_op_proven_fix_p(a, valtbl); }), acc)
    );
  }
}

/// Per-slot fix booleans for one exit (`ret` or direct `tailcall`/`tailcall.u`); nil if target unprovable.
[[nodiscard]] AlVal xa_air_opt_h_ret_slot_fix(auto term, auto valtbl, auto fn_fix_map, auto nrets) {
  const auto op = al_str(xa_air_term_op(term));
  const auto args = xa_air_term_args(term);
  if (al_equal(op, "ret")) {
    return xa_air_opt_h_ret_args_fix(args, valtbl, int64_t{0}, nrets, nullptr);
  } else if (al_equal(op, "tailcall") || al_equal(op, "tailcall.u")) {
    const auto cn = al_if((al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))), [&]() { return al_str(xa_air_v_op_arg1(al_head(args))); }, [&]() { return nullptr; });
    const auto entry = al_if(al_is_null(cn), [&]() { return nullptr; }, [&]() { return al_get(fn_fix_map, cn); });
    if ((!al_is_null(entry)) && (xa_list_len(entry) == nrets)) {
      return entry;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Visits every block of one function AND-ing per-slot fix contributions across all exits. Internal
/// terminators (jump/br/switch/null) contribute nothing; unknown exits (tailcall.clo etc.) force all-false.
[[nodiscard]] AlVal xa_air_opt_h_fn_slot_fix_visit_blks(auto blocks, auto b, auto nb, auto valtbl, auto fn_fix_map, auto nrets, auto acc) {
  if (b >= nb) {
    if (al_is_null(acc)) {
      return xa_air_opt_h_mkbs(nrets, nullptr, nullptr);
    } else {
      return acc;
    }
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    const auto op = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return al_str(xa_air_term_op(term)); });
    if (al_is_null(op) ||
      al_equal(op, "jump") ||
      al_equal(op, "br") ||
      al_equal(op, "switch") ||
      al_equal(op, "trap")) {
      return xa_air_opt_h_fn_slot_fix_visit_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        valtbl,
        fn_fix_map,
        nrets,
        acc
      );
    } else if (al_equal(op, "ret") || al_equal(op, "tailcall") || al_equal(op, "tailcall.u")) {
      const auto this_ = xa_air_opt_h_ret_slot_fix(term, valtbl, fn_fix_map, nrets);
      const auto this2 = al_if(al_is_null(this_), [&]() { return xa_air_opt_h_mkbs(nrets, nullptr, nullptr); }, [&]() { return this_; });
      const auto nacc = al_if(al_is_null(acc), [&]() { return this2; }, [&]() { return xa_air_opt_h_and_bools(acc, this2, nullptr); });
      return xa_air_opt_h_fn_slot_fix_visit_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        valtbl,
        fn_fix_map,
        nrets,
        nacc
      );
    } else {
      return xa_air_opt_h_mkbs(nrets, nullptr, nullptr);
    }
  }
}

/// Seeds GFP with all-true booleans for every local fn with at least one return.
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_air_opt_h_fn_slot_fix_init(auto funcs, AlMap acc) {
  if (al_is_null(funcs)) {
    return acc;
  } else {
    const auto fn = al_head(funcs);
    const auto nrets = xa_list_len(xa_air_fn_rets(fn));
    return xa_air_opt_h_fn_slot_fix_init(
      al_tail(funcs),
      al_if((nrets <= int64_t{0}), [&]() { return acc; }, [&]() { return al_put(acc, xa_air_fn_name(fn), xa_air_opt_h_mkbs(nrets, true, nullptr)); })
    );
  }
}

/// One GFP sweep: recomputes every fn's per-slot fix bool list using `prev-map` for tailcall lookups.
// !unique: acc: !map
[[nodiscard]] AlVal xa_air_opt_h_fn_slot_fix_iter(auto funcs, AlMap acc, auto chg, auto prev_map) {
  if (al_is_null(funcs)) {
    return al_cons(acc, chg);
  } else {
    const auto fn = al_head(funcs);
    const auto nrets = xa_list_len(xa_air_fn_rets(fn));
    if (nrets <= int64_t{0}) {
      return xa_air_opt_h_fn_slot_fix_iter(al_tail(funcs), acc, chg, prev_map);
    } else {
      const auto bs = xa_air_opt_h_fn_slot_fix_visit_blks(
        xa_air_fn_blocks(fn),
        int64_t{0},
        al_len(xa_air_fn_blocks(fn)),
        xa_air_fn_valtbl(fn),
        prev_map,
        nrets,
        nullptr
      );
      const auto name = xa_air_fn_name(fn);
      const auto diff = (!(al_equal(al_get(prev_map, name), bs)));
      return xa_air_opt_h_fn_slot_fix_iter(
        al_tail(funcs),
        al_put(acc, name, bs),
        al_or(chg, [&]() -> AlVal { return diff; }),
        prev_map
      );
    }
  }
}

/// Bounded (<=8 sweeps) GFP of `fn-name -> (list bool_0 ...)`; AND across every returning exit so a slot's
/// bool goes from t to nil as soon as any ret returns a non-proven-fix value or any tailcall targets a
/// function whose matching slot is not proven fix.
[[nodiscard]] AlVal xa_air_opt_h_fn_slot_fix_fp(auto funcs, auto prev, auto iter, auto maxi) {
  if (iter >= maxi) {
    return AlMap{};
  } else {
    const auto r = xa_air_opt_h_fn_slot_fix_iter(funcs, {}, nullptr, prev);
    if (!al_truthy(al_tail(r))) {
      return al_head(r);
    } else {
      return xa_air_opt_h_fn_slot_fix_fp(funcs, al_head(r), al_fx_add(iter, int64_t{1}), maxi);
    }
  }
}

/// Public builder: returns the converged fn-slot-fix-map keyed by local fn name.
[[nodiscard]] AlVal xa_air_opt_h_fn_slot_fix_build(auto funcs) {
  return xa_air_opt_h_fn_slot_fix_fp(
    funcs,
    xa_air_opt_h_fn_slot_fix_init(funcs, {}),
    int64_t{0},
    int64_t{8}
  );
}

/// Translates per-slot fix booleans into a list of facts lists; only `val`-typed slots get `("fix")` when proven.
[[nodiscard]] AlVal xa_air_opt_h_inline_mv_slot_facts(auto fix_bs, auto dsts, auto acc) {
  if (al_is_null(dsts)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_h_inline_mv_slot_facts(
      al_if(al_is_pair(fix_bs), [&]() { return al_tail(fix_bs); }, [&]() { return nullptr; }),
      al_tail(dsts),
      al_cons([&]() -> AlVal {
        if (al_is_pair(fix_bs) &&
          al_truthy(al_head(fix_bs)) &&
          al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "val")) {
          return al_list("fix");
        } else {
          return nullptr;
        }
      }(), acc)
    );
  }
}

/// Per-slot facts list for continuation params: scalar calls keep instr facts on the single dst;
/// multi-value calls consult `fn-fix-m` so proven-fix return slots retain their refinement across inlining.
[[nodiscard]] AlVal xa_air_opt_h_inline_post_slot_facts(auto dsts, auto callee_name, auto fn_fix_m, auto scalar_facts) {
  if (al_is_null(dsts)) {
    return nullptr;
  } else if (al_is_null(al_tail(dsts))) {
    return al_list(scalar_facts);
  } else {
    return xa_air_opt_h_inline_mv_slot_facts(al_get(fn_fix_m, callee_name), dsts, nullptr);
  }
}

/// Makes one continuation parameter per call result; `per-slot-facts` lists the facts attached to each dst in
/// order. Scalar calls use the instruction's full fact list; multi-value calls use per-slot fix bits from
/// `fn-fix-m` so proven-fix return slots retain their refinement across the inlined boundary.
[[nodiscard]] AlVal xa_air_opt_h_inline_post_params(auto dsts, auto per_slot_facts, auto acc) {
  if (al_is_null(dsts)) {
    return al_reverse(acc);
  } else {
    const auto d0 = al_head(dsts);
    const auto sf = al_if(al_is_pair(per_slot_facts), [&]() { return al_head(per_slot_facts); }, [&]() { return nullptr; });
    return xa_air_opt_h_inline_post_params(
      al_tail(dsts),
      al_if(al_is_pair(per_slot_facts), [&]() { return al_tail(per_slot_facts); }, [&]() { return nullptr; }),
      al_cons(al_list(xa_air_v_dst_name(d0), xa_air_v_dst_type(d0), sf), acc)
    );
  }
}

/// Splices eligible direct calls or splits the caller block around a cloned DAG, enforcing call guards,
/// types and a caller growth budget of 360 for pure callees or 200 for impure ones.
[[nodiscard]] AlVal xa_air_opt_h_inline_insts(auto insts, auto i, auto n, auto caller_name, auto caller_caps, auto cand_map, auto fn_fix_m, auto cur_bid, auto cur_bname, auto cur_bparams, auto cur_battrs, auto orig_nb, auto used_names, auto cur_vt, auto cnt, auto used_bnames, auto b_cnt, auto next_bid, auto ret_subst, auto added, auto blks_m, auto extra_blks_m, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      xa_air_list_to_vec(al_reverse(acc)),
      cur_bid,
      cur_bname,
      cur_bparams,
      cur_battrs,
      used_names,
      cur_vt,
      cnt,
      used_bnames,
      b_cnt,
      next_bid,
      ret_subst,
      added,
      blks_m,
      extra_blks_m,
      chg
    );
  } else {
    const auto orig = al_vec_ref(insts, i);
    const auto ins = al_if((al_len(ret_subst) == int64_t{0}), [&]() { return orig; }, [&]() { return xa_air_opt_subst_inst(orig, ret_subst); });
    const auto sub_chg = (!(al_eq(ins, orig)));
    const auto op = xa_air_inst_op(ins);
    const auto opstr = al_if(al_is_str(op), [&]() { return op; }, [&]() { return al_str(op); });
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto attrs = xa_air_inst_attrs(ins);
    const auto callee = [&]() -> AlVal {
      if (al_equal(opstr, "call") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
        (!(al_truthy(xa_air_v_has_attr_p(attrs, "noinline")))) &&
        (!(al_truthy(xa_air_v_has_attr_p(attrs, "ret-guard")))) &&
        (!(al_truthy(xa_air_v_has_attr_p(attrs, "cap")))) &&
        (!(al_truthy(xa_air_v_has_attr_p(attrs, "caps")))) &&
        (!(al_truthy(xa_air_v_has_fact_p(xa_air_inst_facts(ins), "unique")))) &&
        (!(al_truthy(xa_air_opt_h_inline_dsts_unique_p(dsts, cur_vt))))) {
        const auto cn = al_str(xa_air_v_op_arg1(al_head(args)));
        if (al_equal(cn, caller_name)) {
          return nullptr;
        } else {
          return al_get(cand_map, cn);
        }
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(callee)) {
      return xa_air_opt_h_inline_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        caller_name,
        caller_caps,
        cand_map,
        fn_fix_m,
        cur_bid,
        cur_bname,
        cur_bparams,
        cur_battrs,
        orig_nb,
        used_names,
        cur_vt,
        cnt,
        used_bnames,
        b_cnt,
        next_bid,
        ret_subst,
        added,
        blks_m,
        extra_blks_m,
        al_cons(ins, acc),
        al_or(chg, [&]() -> AlVal { return sub_chg; })
      );
    } else {
      const auto callee_caps = [&]() -> AlVal {
        const auto c = xa_air_fn_caps(callee);
        if (al_is_int(c)) {
          return c;
        } else {
          return int64_t{0};
        }
      }();
      const auto cargs = al_tail(args);
      const auto cblocks = xa_air_fn_blocks(callee);
      const auto cnb = al_len(cblocks);
      const auto cblk0 = al_at_c<0>(cblocks);
      const auto cparams = xa_air_blk_params(cblk0);
      const auto tot_cni = al_if((cnb == int64_t{1}), [&]() { return al_len(xa_air_blk_insts(cblk0)); }, [&]() { return xa_air_opt_h_inline_count_insts_blks(cblocks, int64_t{0}, cnb, int64_t{0}); });
      const auto nargs = xa_list_len(cargs);
      const auto est_raw = al_fx_add(tot_cni, al_fx_add(nargs, al_fx_add(xa_list_len(dsts), cnb)));
      const auto tiny_leaf = al_and(
        (callee_caps == int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            (tot_cni <= int64_t{20}),
            [&]() -> AlVal {
              return xa_air_opt_h_fn_leaf_only_p(callee);
            }
          );
        }
      );
      const auto const_bonus = al_and(
        (callee_caps == int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            (nargs >= int64_t{4}),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto nc = xa_air_opt_h_inline_const_args(cargs, cur_vt, int64_t{0});
                return ((nc >= int64_t{4}) && (al_fx_mul(nc, int64_t{2}) >= nargs));
              }();
            }
          );
        }
      );
      const auto est_max = al_if((al_truthy(tiny_leaf) || al_truthy(const_bonus)), [&]() { return al_shr(est_raw, int64_t{2}); }, [&]() { return est_raw; });
      const auto caller_budget = [&]() -> AlVal {
        if (al_truthy(tiny_leaf)) {
          return int64_t{1600};
        } else if (al_truthy(const_bonus)) {
          return int64_t{1200};
        } else if (callee_caps == int64_t{0}) {
          return int64_t{400};
        } else {
          return int64_t{300};
        }
      }();
      const auto can_inline = al_and(
        xa_air_cap_allowed_p(callee_caps, caller_caps),
        [&]() -> AlVal {
          return al_and(
            (al_fx_add(added, est_max) <= caller_budget),
            [&]() -> AlVal {
              return al_and(
                xa_air_opt_h_inline_args_match_p(cargs, cparams, cur_vt),
                [&]() -> AlVal {
                  return al_and(
                    xa_air_opt_h_inline_dsts_match_p(dsts, xa_air_fn_rets(callee)),
                    [&]() -> AlVal {
                      return xa_air_opt_h_inline_callee_tc_safe_p(cblocks, int64_t{0}, cnb, caller_name);
                    }
                  );
                }
              );
            }
          );
        }
      );
      if (al_is_null(can_inline)) {
        return xa_air_opt_h_inline_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          caller_name,
          caller_caps,
          cand_map,
          fn_fix_m,
          cur_bid,
          cur_bname,
          cur_bparams,
          cur_battrs,
          orig_nb,
          used_names,
          cur_vt,
          cnt,
          used_bnames,
          b_cnt,
          next_bid,
          ret_subst,
          added,
          blks_m,
          extra_blks_m,
          al_cons(ins, acc),
          al_or(chg, [&]() -> AlVal { return sub_chg; })
        );
      } else if (cnb == int64_t{1}) {
        const auto cinsts = xa_air_blk_insts(cblk0);
        const auto cni = al_len(cinsts);
        const auto ret_args = xa_air_term_args(xa_air_blk_term(cblk0));
        const auto csrc = xa_air_inst_src(ins);
        const auto isrc = xa_dws_inl_ctx(csrc, xa_air_fn_name(callee), al_list(cur_bid, i, cnt));
        const auto bp = xa_air_opt_h_inline_bind_params(
          cparams,
          cargs,
          csrc,
          used_names,
          cur_vt,
          cnt,
          AlMap{},
          acc,
          int64_t{0}
        );
        const auto cl = xa_air_opt_h_inline_clone_insts(
          cinsts,
          int64_t{0},
          cni,
          isrc,
          al_nth(int64_t{0}, bp),
          al_nth(int64_t{1}, bp),
          al_nth(int64_t{2}, bp),
          al_nth(int64_t{3}, bp),
          al_nth(int64_t{4}, bp)
        );
        const auto srets = xa_air_opt_h_inline_subst_ops(ret_args, al_nth(int64_t{3}, cl), nullptr);
        const auto br = xa_air_opt_h_inline_bind_rets(
          dsts,
          srets,
          csrc,
          ret_subst,
          al_nth(int64_t{4}, cl),
          int64_t{0}
        );
        const auto net_added = al_fx_sub(al_fx_add(cni, al_fx_add(al_nth(int64_t{5}, bp), al_nth(int64_t{2}, br))), int64_t{1});
        return xa_air_opt_h_inline_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          caller_name,
          caller_caps,
          cand_map,
          fn_fix_m,
          cur_bid,
          cur_bname,
          cur_bparams,
          cur_battrs,
          orig_nb,
          al_nth(int64_t{0}, cl),
          al_nth(int64_t{1}, cl),
          al_nth(int64_t{2}, cl),
          used_bnames,
          b_cnt,
          next_bid,
          al_nth(int64_t{0}, br),
          al_fx_add(added, net_added),
          blks_m,
          extra_blks_m,
          al_nth(int64_t{1}, br),
          true
        );
      } else {
        const auto csrc = xa_air_inst_src(ins);
        const auto bp = xa_air_opt_h_inline_bind_params(
          cparams,
          cargs,
          csrc,
          used_names,
          cur_vt,
          cnt,
          AlMap{},
          acc,
          int64_t{0}
        );
        const auto u1 = al_nth(int64_t{0}, bp);
        const auto vt1 = al_nth(int64_t{1}, bp);
        const auto cnt1 = al_nth(int64_t{2}, bp);
        const auto inl_sub1 = al_nth(int64_t{3}, bp);
        const auto pre_acc = al_nth(int64_t{4}, bp);
        const auto bp_emit = al_nth(int64_t{5}, bp);
        const auto abn = xa_air_opt_h_inline_alloc_bnames(cblocks, int64_t{0}, cnb, used_bnames, b_cnt, AlMap{});
        const auto ub1 = al_nth(int64_t{0}, abn);
        const auto bc1 = al_nth(int64_t{1}, abn);
        const auto bname_map = al_nth(int64_t{2}, abn);
        const auto post_fr = xa_air_opt_fresh_var(al_cat(cur_bname, "_post"), bc1, ub1);
        const auto post_bn = al_head(post_fr);
        const auto bc2 = al_tail(post_fr);
        const auto ub2 = al_put(ub1, post_bn, true);
        const auto cb0_bn = al_get(bname_map, xa_air_blk_name(cblk0));
        const auto pre_term = xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), cb0_bn, nullptr)),
          csrc,
          nullptr
        );
        const auto pre_blk = xa_air_mk_blk(
          cur_bid,
          cur_bname,
          cur_bparams,
          xa_air_list_to_vec(al_reverse(pre_acc)),
          pre_term,
          cur_battrs
        );
        const auto blks_m1 = al_if((cur_bid < orig_nb), [&]() { return al_put(blks_m, cur_bid, pre_blk); }, [&]() { return blks_m; });
        const auto ex1 = al_if((cur_bid >= orig_nb), [&]() { return al_put(extra_blks_m, cur_bid, pre_blk); }, [&]() { return extra_blks_m; });
        const auto crpo = al_head(xa_air_opt_blks_rpo(cblocks, xa_air_fn_blkidx(callee)));
        const auto clb = xa_air_opt_h_inline_clone_blks_rpo_tc(
          crpo,
          cblocks,
          bname_map,
          post_bn,
          xa_dws_inl_ctx(csrc, xa_air_fn_name(callee), al_list(cur_bid, i, cnt)),
          xa_air_fn_rets(callee),
          ((!(al_is_null(xa_air_v_get_attr(xa_air_inst_attrs(ins), "mv-exact")))) &&
            (xa_list_len(dsts) == xa_list_len(xa_air_fn_rets(callee)))),
          u1,
          vt1,
          cnt1,
          inl_sub1,
          next_bid,
          ex1
        );
        const auto u2 = al_nth(int64_t{0}, clb);
        const auto vt2 = al_nth(int64_t{1}, clb);
        const auto cnt2 = al_nth(int64_t{2}, clb);
        const auto next_bid1 = al_nth(int64_t{4}, clb);
        const auto ex2 = al_nth(int64_t{5}, clb);
        const auto post_bid = next_bid1;
        const auto next_bid2 = al_fx_add(post_bid, int64_t{1});
        const auto post_params = xa_air_opt_h_inline_post_params(
          dsts,
          xa_air_opt_h_inline_post_slot_facts(
            dsts,
            xa_air_fn_name(callee),
            fn_fix_m,
            xa_air_inst_facts(ins)
          ),
          nullptr
        );
        const auto net_added = [&]() -> AlVal {
          const auto raw = al_fx_add(tot_cni, al_fx_add(bp_emit, cnb));
          if (al_truthy(tiny_leaf) || al_truthy(const_bonus)) {
            return al_shr(raw, int64_t{2});
          } else {
            return raw;
          }
        }();
        return xa_air_opt_h_inline_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          caller_name,
          caller_caps,
          cand_map,
          fn_fix_m,
          post_bid,
          post_bn,
          post_params,
          nullptr,
          orig_nb,
          u2,
          vt2,
          cnt2,
          ub2,
          bc2,
          next_bid2,
          ret_subst,
          al_fx_add(added, net_added),
          blks_m1,
          ex2,
          nullptr,
          true
        );
      }
    }
  }
}

/// Walks caller blocks in RPO order to inline calls, rewrite terminators with ret-subst, and collect split blocks.
[[nodiscard]] AlVal xa_air_opt_h_inline_rpo_loop(auto rpo, auto blocks, auto orig_nb, auto caller_name, auto caller_caps, auto cand_map, auto fn_fix_m, auto used_names, auto cur_vt, auto cnt, auto used_bnames, auto b_cnt, auto next_bid, auto ret_subst, auto added, auto blks_m, auto extra_blks_m) {
  if (al_is_null(rpo)) {
    return al_list(ret_subst, blks_m, extra_blks_m, next_bid);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ir = xa_air_opt_h_inline_insts(
      insts,
      int64_t{0},
      al_len(insts),
      caller_name,
      caller_caps,
      cand_map,
      fn_fix_m,
      b,
      xa_air_blk_name(blk),
      xa_air_blk_params(blk),
      xa_air_blk_attrs(blk),
      orig_nb,
      used_names,
      cur_vt,
      cnt,
      used_bnames,
      b_cnt,
      next_bid,
      ret_subst,
      added,
      blks_m,
      extra_blks_m,
      nullptr,
      nullptr
    );
    const auto ninsts = al_nth(int64_t{0}, ir);
    const auto fin_bid = al_nth(int64_t{1}, ir);
    const auto fin_bn = al_nth(int64_t{2}, ir);
    const auto fin_bp = al_nth(int64_t{3}, ir);
    const auto fin_ba = al_nth(int64_t{4}, ir);
    const auto u1 = al_nth(int64_t{5}, ir);
    const auto vt1 = al_nth(int64_t{6}, ir);
    const auto cnt1 = al_nth(int64_t{7}, ir);
    const auto ub1 = al_nth(int64_t{8}, ir);
    const auto bc1 = al_nth(int64_t{9}, ir);
    const auto nbid1 = al_nth(int64_t{10}, ir);
    const auto rsub1 = al_nth(int64_t{11}, ir);
    const auto add1 = al_nth(int64_t{12}, ir);
    const auto blks_m1 = al_nth(int64_t{13}, ir);
    const auto ex1 = al_nth(int64_t{14}, ir);
    const auto ichg = al_nth(int64_t{15}, ir);
    const auto term0 = xa_air_blk_term(blk);
    const auto nterm = xa_air_opt_subst_term(term0, rsub1);
    const auto bchg = al_or(ichg, [&]() -> AlVal { return (!(al_eq(nterm, term0))); });
    const auto fin_blk = al_if((al_truthy(bchg) || (fin_bid >= orig_nb)), [&]() { return xa_air_mk_blk(fin_bid, fin_bn, fin_bp, ninsts, nterm, fin_ba); }, [&]() { return nullptr; });
    const auto nblks_m = al_if(((fin_bid < orig_nb) && (!al_is_null(fin_blk))), [&]() { return al_put(blks_m1, fin_bid, fin_blk); }, [&]() { return blks_m1; });
    const auto nex = al_if((fin_bid >= orig_nb), [&]() { return al_put(ex1, fin_bid, fin_blk); }, [&]() { return ex1; });
    return xa_air_opt_h_inline_rpo_loop(
      al_tail(rpo),
      blocks,
      orig_nb,
      caller_name,
      caller_caps,
      cand_map,
      fn_fix_m,
      u1,
      vt1,
      cnt1,
      ub1,
      bc1,
      nbid1,
      rsub1,
      add1,
      nblks_m,
      nex
    );
  }
}

/// Converts a block vector into a reversed list for O(N) appending of newly cloned inline blocks.
[[nodiscard]] AlVal xa_air_opt_vec_to_rev_list(auto v, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_opt_vec_to_rev_list(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_vec_ref(v, i), acc)
    );
  }
}

/// Appends newly cloned callee and continuation blocks in ID order onto the caller's block vector.
[[nodiscard]] AlVal xa_air_opt_h_inline_append_extra(auto b, auto end_b, auto extra_blks_m, auto acc) {
  if (b >= end_b) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_opt_h_inline_append_extra(
      al_fx_add(b, int64_t{1}),
      end_b,
      extra_blks_m,
      al_cons(al_get(extra_blks_m, b), acc)
    );
  }
}

/// Runs bounded leaf and small-DAG AIR-H inlining on one caller function and rebuilds metadata if modified.
[[nodiscard]] AlVal xa_air_opt_h_inline_fn(auto fn, auto cand_map, auto fn_fix_m) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  if ((nb <= int64_t{0}) ||
    al_truthy(xa_air_opt_h_inline_pinned_p(fn)) ||
    (!(al_truthy(xa_air_opt_h_inline_has_site_p(blocks, int64_t{0}, nb, cand_map, xa_air_fn_name(fn)))))) {
    return fn;
  } else {
    const auto valtbl = [&]() -> AlVal {
      const auto v = xa_air_fn_valtbl(fn);
      if (al_is_map(v)) {
        return v;
      } else {
        return AlMap{};
      }
    }();
    const auto used_names = valtbl;
    const auto used_bnames = xa_air_opt_h_inline_seed_bnames(blocks, int64_t{0}, nb, AlMap{});
    const auto caller_caps = [&]() -> AlVal {
      const auto c = xa_air_fn_caps(fn);
      if (al_is_int(c)) {
        return c;
      } else {
        return int64_t{0};
      }
    }();
    const auto rpo = al_if((nb == int64_t{1}), [&]() { return al_list(int64_t{0}); }, [&]() { return al_head(xa_air_opt_blks_rpo(blocks, xa_air_fn_blkidx(fn))); });
    const auto rr = xa_air_opt_h_inline_rpo_loop(
      rpo,
      blocks,
      nb,
      xa_air_fn_name(fn),
      caller_caps,
      cand_map,
      fn_fix_m,
      used_names,
      valtbl,
      int64_t{0},
      used_bnames,
      int64_t{0},
      nb,
      AlMap{},
      int64_t{0},
      AlMap{},
      AlMap{}
    );
    const auto ret_subst = al_nth(int64_t{0}, rr);
    const auto blks_m = al_nth(int64_t{1}, rr);
    const auto extra_blks_m = al_nth(int64_t{2}, rr);
    const auto end_bid = al_nth(int64_t{3}, rr);
    if ((al_len(blks_m) == int64_t{0}) &&
      (al_len(extra_blks_m) == int64_t{0}) &&
      (al_len(ret_subst) == int64_t{0})) {
      return fn;
    } else {
      const auto blks0 = al_if((al_len(blks_m) == int64_t{0}), [&]() { return blocks; }, [&]() { return xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, blks_m, nullptr); });
      const auto blks1 = [&]() -> AlVal {
        if (al_len(extra_blks_m) == int64_t{0}) {
          return blks0;
        } else {
          return xa_air_opt_h_inline_append_extra(
            nb,
            end_bid,
            extra_blks_m,
            xa_air_opt_vec_to_rev_list(blks0, int64_t{0}, al_len(blks0), nullptr)
          );
        }
      }();
      const auto blks2 = al_if((al_len(ret_subst) == int64_t{0}), [&]() { return blks1; }, [&]() { return xa_air_opt_apply_subst_blks(blks1, int64_t{0}, al_len(blks1), ret_subst, nullptr); });
      return xa_air_opt_rebuild_fn(
        al_if((al_len(ret_subst) == int64_t{0}), [&]() { return fn; }, [&]() { return xa_dws_h_subst_locals(fn, ret_subst); }),
        blks2
      );
    }
  }
}

/// Applies AIR-H inlining to every function in a module's function list, preserving list identity when unchanged.
[[nodiscard]] AlVal xa_air_opt_h_inline_fns_loop(auto fns, auto orig, auto cand_map, auto fn_fix_m, auto acc, auto chg) {
  if (al_is_null(fns)) {
    if (al_truthy(chg)) {
      return al_reverse(acc);
    } else {
      return orig;
    }
  } else {
    const auto fn = al_head(fns);
    const auto nfn = xa_air_opt_h_inline_fn(fn, cand_map, fn_fix_m);
    return xa_air_opt_h_inline_fns_loop(
      al_tail(fns),
      orig,
      cand_map,
      fn_fix_m,
      al_cons(nfn, acc),
      al_or(chg, [&]() -> AlVal { return (!(al_eq(nfn, fn))); })
    );
  }
}

/// Linear scan over one block's instructions for a direct `call` or `call.u` opcode.
[[nodiscard]] AlVal xa_air_opt_h_fn_insts_have_call_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto op = al_str(xa_air_inst_op(al_vec_ref(insts, i)));
    return (al_equal(op, "call") || al_equal(op, "call.u"));
  }())) {
    return true;
  } else {
    return xa_air_opt_h_fn_insts_have_call_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// True when one block's instruction stream or terminator contains a `call`/`call.u`/`tailcall`/`tailcall.u` site.
[[nodiscard]] AlVal xa_air_opt_h_fn_blk_has_call_site_p(auto blk) {
  const auto term = xa_air_blk_term(blk);
  if ((!al_is_null(term)) &&
    al_truthy([&]() -> AlVal {
      const auto top = al_str(xa_air_term_op(term));
      return (al_equal(top, "tailcall") || al_equal(top, "tailcall.u"));
    }())) {
    return true;
  } else {
    const auto insts = xa_air_blk_insts(blk);
    return xa_air_opt_h_fn_insts_have_call_p(insts, int64_t{0}, al_len(insts));
  }
}

/// Tail-recursive block loop backing `xa-air-opt-h-fn-leaf-only-p`.
[[nodiscard]] AlVal xa_air_opt_h_fn_leaf_only_blks(auto blocks, auto b, auto nb) {
  if (b >= nb) {
    return true;
  } else if (al_truthy(xa_air_opt_h_fn_blk_has_call_site_p(al_vec_ref(blocks, b)))) {
    return nullptr;
  } else {
    return xa_air_opt_h_fn_leaf_only_blks(blocks, al_fx_add(b, int64_t{1}), nb);
  }
}

/// True when a callee is a leaf: no `call`/`call.u` insts and no `tailcall`/`tailcall.u` terminators.
/// Required by `xa-air-opt-h-tc-devirt-ok-p`: rewriting a caller's `(tailcall callee ...)` into
/// `(call callee ...) + (ret result)` is only sound when callee cannot reach back into the caller
/// (preserving mutual tail recursion such as `even-p` <-> `odd-p` after the W6A fast-path / cold
/// -slow-path extension relaxed `xa-air-opt-h-inline-term-ok-p` to accept non-self tailcalls).
[[nodiscard]] AlVal xa_air_opt_h_fn_leaf_only_p(auto fn) {
  return xa_air_opt_h_fn_leaf_only_blks(
    xa_air_fn_blocks(fn),
    int64_t{0},
    al_len(xa_air_fn_blocks(fn))
  );
}

/// True when `callee` is a pure/ffi, non-forbidden acyclic LEAF callee (1..4 returns) whose tailcall may be
/// devirtualized into `call` + `ret` so the inliner can splice it. Callsite still requires `(null attrs)` for guards.
[[nodiscard]] AlVal xa_air_opt_h_tc_devirt_ok_p(auto callee, auto caller_caps) {
  return al_and(
    (!al_is_null(callee)),
    [&]() -> AlVal {
      return al_and(
        (!al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(callee))),
        [&]() -> AlVal {
          return al_and(
            [&]() -> AlVal {
              const auto cc = [&]() -> AlVal {
                const auto c = xa_air_fn_caps(callee);
                if (al_is_int(c)) {
                  return c;
                } else {
                  return int64_t{0};
                }
              }();
              return al_and(
                ((cc == int64_t{0}) || (cc == int64_t{512})),
                [&]() -> AlVal {
                  return xa_air_cap_allowed_p(cc, caller_caps);
                }
              );
            }(),
            [&]() -> AlVal {
              return al_and(
                [&]() -> AlVal {
                  const auto nr = xa_list_len(xa_air_fn_rets(callee));
                  return ((nr >= int64_t{1}) && (nr <= int64_t{4}));
                }(),
                [&]() -> AlVal {
                  return xa_air_opt_h_fn_leaf_only_p(callee);
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Allocates fresh `tcd_N` destinations and `(var tcd_N)` operands matching `rets` for tailcall devirtualization.
// local
[[nodiscard]] AlVal xa_air_opt_h_tc_devirt_dsts(auto rets, auto used_names, auto cnt, auto dsts_acc, auto vars_acc) {
  if (al_is_null(rets)) {
    return al_list(al_reverse(dsts_acc), al_reverse(vars_acc), used_names, cnt);
  } else {
    const auto fr = xa_air_opt_fresh_var("tcd_", cnt, used_names);
    const auto nm = al_head(fr);
    return xa_air_opt_h_tc_devirt_dsts(
      al_tail(rets),
      al_put(used_names, nm, true),
      al_tail(fr),
      al_cons(al_list(nm, al_head(rets), nullptr), dsts_acc),
      al_cons(al_list(al_sym("var"), nm), vars_acc)
    );
  }
}

/// Rewrites one eligible `(tailcall (sym <leaf>) args...)` (1..4 exact-matching returns) into a trailing `call`
/// (carrying `(attr mv-exact t)` for 2..4 returns) plus `(ret tcd_0 ...)`. Returns `(blk used-names cnt)`.
[[nodiscard]] AlVal xa_air_opt_h_tc_devirt_blk(auto blk, auto caller_name, auto caller_caps, auto caller_rets, auto cand_map, auto used_names, auto cnt) {
  const auto term = xa_air_blk_term(blk);
  if (al_is_null(term)) {
    return al_list(blk, used_names, cnt);
  } else {
    const auto opstr = al_str(xa_air_term_op(term));
    const auto is_tc = (al_equal(opstr, "tailcall") || al_equal(opstr, "tailcall.u"));
    const auto targs = al_if(al_truthy(is_tc), [&]() { return xa_air_term_args(term); }, [&]() { return nullptr; });
    const auto first = al_if(al_is_pair(targs), [&]() { return al_head(targs); }, [&]() { return nullptr; });
    const auto cnm = [&]() -> AlVal {
      if (al_truthy(is_tc) &&
        (!al_is_null(first)) &&
        al_eq(xa_air_v_op_tag(first), al_sym("imm-sym"))) {
        return al_str(xa_air_v_op_arg1(first));
      } else {
        return nullptr;
      }
    }();
    const auto callee = al_if((al_is_null(cnm) || al_equal(cnm, caller_name)), [&]() { return nullptr; }, [&]() { return al_get(cand_map, cnm); });
    const auto nr = xa_list_len(caller_rets);
    const auto ok = al_and(
      (!al_is_null(callee)),
      [&]() -> AlVal {
        return al_and(
          al_is_null(xa_air_term_attrs(term)),
          [&]() -> AlVal {
            return al_and(
              xa_air_opt_h_tc_devirt_ok_p(callee, caller_caps),
              [&]() -> AlVal {
                return ((nr >= int64_t{1}) && (nr <= int64_t{4}) && al_equal(caller_rets, xa_air_fn_rets(callee)));
              }
            );
          }
        );
      }
    );
    if (!al_truthy(ok)) {
      return al_list(blk, used_names, cnt);
    } else {
      const auto tsrc = xa_air_term_src(term);
      const auto dr = xa_air_opt_h_tc_devirt_dsts(caller_rets, used_names, cnt, nullptr, nullptr);
      const auto cattrs = al_if((nr >= int64_t{2}), [&]() { return al_list(al_list("mv-exact", true)); }, [&]() { return nullptr; });
      const auto call_ins = xa_air_mk_inst(al_nth(int64_t{0}, dr), "call", targs, nullptr, tsrc, cattrs);
      const auto old_insts = xa_air_blk_insts(blk);
      const auto new_insts = xa_air_list_to_vec(al_reverse(al_cons(call_ins, xa_air_opt_vec_to_rev_list(old_insts, int64_t{0}, al_len(old_insts), nullptr))));
      const auto new_term = xa_air_mk_term("ret", al_nth(int64_t{1}, dr), tsrc, nullptr);
      const auto new_blk = xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        new_insts,
        new_term,
        xa_air_blk_attrs(blk)
      );
      return al_list(new_blk, al_nth(int64_t{2}, dr), al_nth(int64_t{3}, dr));
    }
  }
}

/// Walk every block of `fn` running `xa-air-opt-h-tc-devirt-blk`; if any changed, rebuild the function.
[[nodiscard]] AlVal xa_air_opt_h_tc_devirt_fn_loop(auto blocks, auto i, auto n, auto caller_name, auto caller_caps, auto caller_rets, auto cand_map, auto used_names, auto cnt, auto acc, auto chg) {
  if (i >= n) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), chg);
  } else {
    const auto blk = al_vec_ref(blocks, i);
    const auto dr = xa_air_opt_h_tc_devirt_blk(
      blk,
      caller_name,
      caller_caps,
      caller_rets,
      cand_map,
      used_names,
      cnt
    );
    const auto nb = al_nth(int64_t{0}, dr);
    return xa_air_opt_h_tc_devirt_fn_loop(
      blocks,
      al_fx_add(i, int64_t{1}),
      n,
      caller_name,
      caller_caps,
      caller_rets,
      cand_map,
      al_nth(int64_t{1}, dr),
      al_nth(int64_t{2}, dr),
      al_cons(nb, acc),
      al_or(chg, [&]() -> AlVal { return (!(al_eq(nb, blk))); })
    );
  }
}

/// Apply the tailcall-to-call+ret devirtualization across one caller's blocks and rebuild metadata if changed.
[[nodiscard]] AlVal xa_air_opt_h_tc_devirt_fn(auto fn, auto cand_map) {
  if (al_truthy(xa_air_opt_h_inline_pinned_p(fn)) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "var-results"))) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    const auto cc = [&]() -> AlVal {
      const auto c = xa_air_fn_caps(fn);
      if (al_is_int(c)) {
        return c;
      } else {
        return int64_t{0};
      }
    }();
    const auto used = [&]() -> AlVal {
      const auto v = xa_air_fn_valtbl(fn);
      if (al_is_map(v)) {
        return v;
      } else {
        return AlMap{};
      }
    }();
    const auto dr = xa_air_opt_h_tc_devirt_fn_loop(
      blocks,
      int64_t{0},
      nb,
      xa_air_fn_name(fn),
      cc,
      xa_air_fn_rets(fn),
      cand_map,
      used,
      int64_t{0},
      nullptr,
      nullptr
    );
    if (al_is_null(al_nth(int64_t{1}, dr))) {
      return fn;
    } else {
      return xa_air_opt_rebuild_fn(fn, al_nth(int64_t{0}, dr));
    }
  }
}

/// Devirt every function in the module list before the main inliner runs, preserving list identity when unchanged.
[[nodiscard]] AlVal xa_air_opt_h_tc_devirt_fns_loop(auto fns, auto orig, auto cand_map, auto acc, auto chg) {
  if (al_is_null(fns)) {
    if (al_truthy(chg)) {
      return al_reverse(acc);
    } else {
      return orig;
    }
  } else {
    const auto fn = al_head(fns);
    const auto nfn = xa_air_opt_h_tc_devirt_fn(fn, cand_map);
    return xa_air_opt_h_tc_devirt_fns_loop(
      al_tail(fns),
      orig,
      cand_map,
      al_cons(nfn, acc),
      al_or(chg, [&]() -> AlVal { return (!(al_eq(nfn, fn))); })
    );
  }
}

/// At -O2 (`loop-opt`), fold + simplify single-pred block params/merges on changed functions.
// local
[[nodiscard]] AlVal xa_air_opt_h_inline_fold_one(auto fn) {
  const auto f1 = xa_air_opt_h_fn_with_literals(fn, nullptr);
  const auto bs = xa_air_fn_blocks(f1);
  const auto nb = al_len(bs);
  if ((nb <= int64_t{1}) || al_truthy(xa_air_opt_has_handler_p(bs, int64_t{0}, nb))) {
    return f1;
  } else {
    const auto sc = xa_air_opt_l_simp_cfg_core(
      bs,
      bs,
      xa_air_fn_blkidx(f1),
      xa_air_fn_valtbl(f1),
      nullptr,
      nullptr,
      true
    );
    if (al_is_null(al_nth(int64_t{2}, sc))) {
      return f1;
    } else {
      return xa_air_opt_h_fn_with_literals(
        xa_air_opt_rebuild_fn_bi(f1, al_nth(int64_t{0}, sc), al_nth(int64_t{1}, sc)),
        nullptr
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_h_inline_fold_o2(auto old, auto new_, auto acc, auto chg) {
  if (al_is_null(old) || al_is_null(new_)) {
    if (al_truthy(chg)) {
      return al_reverse(acc);
    } else {
      return nullptr;
    }
  } else {
    const auto f0 = al_head(old);
    const auto f1 = al_head(new_);
    const auto nf = al_if(((!(al_eq(f0, f1))) && al_truthy(xa_air_ipa_loop_opt_p(f1))), [&]() { return xa_air_opt_h_inline_fold_one(f1); }, [&]() { return f1; });
    return xa_air_opt_h_inline_fold_o2(
      al_tail(old),
      al_tail(new_),
      al_cons(nf, acc),
      al_or(chg, [&]() -> AlVal { return (!(al_eq(nf, f1))); })
    );
  }
}

/// Bounded multi-pass AIR-H local inlining loop (2 passes at -O1, up to 4 with inter-pass fold at -O2).
// local
[[nodiscard]] AlVal xa_air_opt_h_inline_pass_loop(auto funcs, auto data_kinds, auto rets_map, auto cand_map, auto rem) {
  if ((rem <= int64_t{0}) || (al_len(cand_map) == int64_t{0})) {
    return funcs;
  } else {
    const auto devirt_fns = xa_air_opt_par_tc_devirt_fns(funcs, funcs, cand_map);
    const auto cand_map2 = al_if(al_eq(devirt_fns, funcs), [&]() { return cand_map; }, [&]() { return xa_air_opt_h_inline_update_cands(funcs, devirt_fns, data_kinds, rets_map, cand_map); });
    const auto fix_m = al_if(al_truthy(xa_air_opt_h_mv_cands_p(al_map_keys(cand_map2), cand_map2)), [&]() { return xa_air_opt_h_fn_slot_fix_build(xa_air_opt_h_filter_mv_fns(devirt_fns, nullptr)); }, [&]() { return AlMap{}; });
    const auto pass1 = xa_air_opt_h_inline_fns_loop(devirt_fns, devirt_fns, cand_map2, fix_m, nullptr, nullptr);
    if (al_eq(pass1, devirt_fns) || (rem <= int64_t{1})) {
      return pass1;
    } else {
      const auto p1f0 = xa_air_opt_h_inline_fold_o2(devirt_fns, pass1, nullptr, nullptr);
      const auto pass1b = al_if(al_is_null(p1f0), [&]() { return pass1; }, [&]() { return p1f0; });
      const auto cand_next = xa_air_opt_h_inline_update_cands(devirt_fns, pass1b, data_kinds, rets_map, cand_map2);
      return xa_air_opt_h_inline_pass_loop(
        pass1b,
        data_kinds,
        rets_map,
        cand_next,
        al_fx_sub(rem, int64_t{1})
      );
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_h_inline_local_fns(auto funcs, auto data_kinds) {
  const auto rets_map = xa_air_opt_h_inline_build_rets_map(funcs, AlMap{});
  const auto cand_map = xa_air_opt_h_inline_build_cands_loop(funcs, data_kinds, rets_map, AlMap{});
  return xa_air_opt_h_inline_pass_loop(
    funcs,
    data_kinds,
    rets_map,
    cand_map,
    (al_truthy(xa_air_opt_par_any_loop_opt_p(funcs)) ? int64_t{4} : int64_t{2})
  );
}

/// Resolve a statically made closure through the caller's SSA table, without following phi or mutable loads.
[[nodiscard]] AlVal xa_air_opt_h_known_clo_origin(auto opnd, auto caller) {
  if (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")))) {
    return nullptr;
  } else {
    const auto ve = al_get(xa_air_fn_valtbl(caller), xa_air_v_op_arg1(opnd));
    if (al_is_null(ve) || (!(al_equal(al_nth(int64_t{5}, ve), "h.clo.new")))) {
      return nullptr;
    } else {
      return al_vec_ref(xa_air_blk_insts(al_vec_ref(xa_air_fn_blocks(caller), al_nth(int64_t{3}, ve))), al_nth(int64_t{4}, ve));
    }
  }
}

/// Recognize the fixed-arity, capture-free, scalar closure ABI that is interchangeable with a direct call.
[[nodiscard]] AlVal xa_air_opt_h_known_clo_call(auto args, auto caller, auto targets) {
  const auto origin = xa_air_opt_h_known_clo_origin(al_head(args), caller);
  const auto ca = al_if(al_is_null(origin), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(origin); });
  if (al_is_null(ca) || al_is_pair(al_tail(ca))) {
    return nullptr;
  } else {
    const auto callee = al_get(targets, xa_air_v_callee_name(ca));
    if ((!al_is_null(callee)) &&
      al_truthy(xa_air_opt_h_inline_args_match_p(
        al_tail(args),
        xa_air_fn_params(callee),
        xa_air_fn_valtbl(caller)
      ))) {
      return al_cons(al_head(ca), al_tail(args));
    } else {
      return nullptr;
    }
  }
}

/// Keep only semantic-free dynamic call attributes; never bypass an explicit noinline or effect override.
[[nodiscard]] AlVal xa_air_opt_h_known_clo_attrs_p(auto attrs) {
  return (al_is_null(attrs) ||
    (al_is_null(al_tail(attrs)) &&
      al_is_pair(al_head(attrs)) &&
      (al_equal(al_head(al_head(attrs)), "pure") || al_equal(al_head(attrs), sexp("cap", "dyn")))));
}

/// Scan only instructions which might call a closure, avoiding operand/destination loads on other ops.
[[nodiscard]] AlVal xa_air_opt_h_known_clo_inst(auto ins, auto caller, auto targets) {
  const auto op = xa_air_inst_op(ins);
  if (al_equal(op, "call.clo") ||
    (al_equal(op, "call.rt") &&
      al_equal(xa_air_v_callee_name(xa_air_inst_args(ins)), "rt_b_funcall"))) {
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto cargs = al_if(al_equal(op, "call.clo"), [&]() { return args; }, [&]() { return al_tail(args); });
    if (al_is_pair(cargs) &&
      al_is_pair(dsts) &&
      al_is_null(al_tail(dsts)) &&
      al_equal(xa_air_v_dst_type(al_head(dsts)), "val") &&
      al_truthy(xa_air_opt_h_known_clo_attrs_p(xa_air_inst_attrs(ins)))) {
      const auto direct = xa_air_opt_h_known_clo_call(cargs, caller, targets);
      if (al_is_null(direct)) {
        return ins;
      } else {
        return xa_air_mk_inst(
          dsts,
          "call",
          direct,
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          nullptr
        );
      }
    } else {
      return ins;
    }
  } else {
    return ins;
  }
}

/// A scalar closure target already clears the MV marker. Keep actual type guards and their error order.
[[nodiscard]] AlVal xa_air_opt_h_known_clo_term(auto term, auto caller, auto targets) {
  if ((!al_is_null(term)) && al_equal(xa_air_term_op(term), "tailcall.clo")) {
    const auto attrs = xa_air_term_attrs(term);
    const auto guard = xa_air_v_get_attr(attrs, "ret-guard");
    const auto rest = al_if((al_is_pair(al_head(attrs)) && al_equal(al_head(al_head(attrs)), "ret-guard")), [&]() { return al_tail(attrs); }, [&]() { return attrs; });
    const auto direct = al_if(al_truthy(xa_air_opt_h_known_clo_attrs_p(rest)), [&]() { return xa_air_opt_h_known_clo_call(xa_air_term_args(term), caller, targets); }, [&]() { return nullptr; });
    if (al_is_null(direct)) {
      return term;
    } else {
      return xa_air_mk_term(
        "tailcall",
        direct,
        xa_air_term_src(term),
        al_if((al_is_null(guard) || al_equal(al_tail(guard), "any")), [&]() { return nullptr; }, [&]() { return al_list(al_list("ret-guard", al_tail(guard))); })
      );
    }
  } else {
    return term;
  }
}

/// Rewrite known closure dispatches in one block; preserve the original vector on no change.
[[nodiscard]] AlVal xa_air_opt_h_known_clo_insts(auto insts, auto i, auto n, auto caller, auto targets, auto acc, auto changed) {
  if (i >= n) {
    if (al_truthy(changed)) {
      return xa_air_list_to_vec(al_reverse(acc));
    } else {
      return insts;
    }
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto next = xa_air_opt_h_known_clo_inst(ins, caller, targets);
    return xa_air_opt_h_known_clo_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      caller,
      targets,
      al_cons(next, acc),
      al_or(changed, [&]() -> AlVal { return (!(al_eq(ins, next))); })
    );
  }
}

/// Find a local scalar tail target whose ABI already clears the multiple-value marker.
[[nodiscard]] AlVal xa_air_opt_h_scalar_tail_target(auto term, auto targets) {
  const auto op = xa_air_term_op(term);
  if (al_equal(op, "tailcall") || al_equal(op, "tailcall.u")) {
    return al_get(targets, xa_air_v_callee_name(xa_air_term_args(term)));
  } else {
    return nullptr;
  }
}

/// Drop only the truncation-only guard on a fixed scalar target; preserve all real type guards.
[[nodiscard]] AlVal xa_air_opt_h_scalar_tail_term(auto term, auto targets) {
  if ((!al_is_null(term)) &&
    al_equal(xa_air_term_attrs(term), sexp(sexp("ret-guard", "any"))) &&
    al_truthy(xa_air_opt_h_scalar_tail_target(term, targets))) {
    return xa_air_mk_term(
      xa_air_term_op(term),
      xa_air_term_args(term),
      xa_air_term_src(term),
      nullptr
    );
  } else {
    return term;
  }
}

/// Collect only changed blocks so a function with no specialized calls needs no metadata rebuild.
[[nodiscard]] AlVal xa_air_opt_h_known_clo_blks(auto blocks, auto b, auto nb, auto caller, auto targets, auto changes) {
  if (b >= nb) {
    return changes;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    const auto i1 = xa_air_opt_h_known_clo_insts(
      insts,
      int64_t{0},
      al_len(insts),
      caller,
      targets,
      nullptr,
      nullptr
    );
    const auto t1 = xa_air_opt_h_scalar_tail_term(
      xa_air_opt_h_known_clo_term(term, caller, targets),
      targets
    );
    return xa_air_opt_h_known_clo_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      caller,
      targets,
      [&]() -> AlVal {
        if (al_eq(insts, i1) && al_eq(term, t1)) {
          return changes;
        } else {
          return al_put(changes, b, xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            i1,
            t1,
            xa_air_blk_attrs(blk)
          ));
        }
      }()
    );
  }
}

/// Drop an unused known static closure. M4b materializes it as an address, not a heap allocation.
[[nodiscard]] AlVal xa_air_opt_h_known_clo_dead_p(auto ins, auto uses, auto targets) {
  return al_and(
    al_equal(xa_air_inst_op(ins), "h.clo.new"),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_tail(xa_air_inst_args(ins))),
        [&]() -> AlVal {
          return al_and(
            al_has(targets, xa_air_v_callee_name(xa_air_inst_args(ins))),
            [&]() -> AlVal {
              return xa_air_opt_all_dsts_unused_p(xa_air_inst_dsts(ins), uses);
            }
          );
        }
      );
    }
  );
}

/// Keep every live closure and all potentially allocating captured closures in the rebuilt block.
[[nodiscard]] AlVal xa_air_opt_h_known_clo_live_insts(auto insts, auto i, auto n, auto uses, auto targets, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(insts, i);
    return xa_air_opt_h_known_clo_live_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      uses,
      targets,
      al_if(al_truthy(xa_air_opt_h_known_clo_dead_p(ins, uses, targets)), [&]() { return acc; }, [&]() { return al_cons(ins, acc); })
    );
  }
}

/// Remove now-unused static closure materializations only after counting uses across the whole rewritten CFG.
[[nodiscard]] AlVal xa_air_opt_h_known_clo_live_blks(auto blocks, auto b, auto nb, auto uses, auto targets, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto next = xa_air_opt_h_known_clo_live_insts(
      insts,
      int64_t{0},
      al_len(insts),
      uses,
      targets,
      nullptr
    );
    return xa_air_opt_h_known_clo_live_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      uses,
      targets,
      al_cons(xa_air_mk_blk(
        b,
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        next,
        xa_air_blk_term(blk),
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Keep the original function when dispatch cannot be made direct.
[[nodiscard]] AlVal xa_air_opt_h_known_clo_fn(auto fn, auto targets) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto changes = xa_air_opt_h_known_clo_blks(blocks, int64_t{0}, nb, fn, targets, AlMap{});
  if (al_len(changes) == int64_t{0}) {
    return fn;
  } else {
    const auto rewritten = xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, changes, nullptr);
    const auto uses = xa_air_opt_count_uses_blks(rewritten, int64_t{0}, nb, AlMap{});
    return xa_air_opt_rebuild_fn(
      fn,
      xa_air_opt_h_known_clo_live_blks(rewritten, int64_t{0}, nb, uses, targets, nullptr)
    );
  }
}

/// Index closure targets as well as non-variadic scalar direct callees in the current namespace.
[[nodiscard]] AlVal xa_air_opt_h_known_clo_targets(auto funcs, auto targets) {
  if (al_is_null(funcs)) {
    return targets;
  } else {
    const auto fn = al_head(funcs);
    const auto rets = xa_air_fn_rets(fn);
    return xa_air_opt_h_known_clo_targets(
      al_tail(funcs),
      [&]() -> AlVal {
        if (al_equal(rets, sexp("val")) &&
          al_equal(xa_air_fn_caps(fn), int64_t{0}) &&
          (!al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(fn)))) {
          return al_put(targets, xa_air_fn_name(fn), fn);
        } else {
          return targets;
        }
      }()
    );
  }
}

/// Apply static dispatch before inlining so newly direct calls can also be spliced.
[[nodiscard]] AlVal xa_air_opt_h_known_clo_fns(auto funcs, auto targets, auto acc) {
  if (al_is_null(funcs)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_h_known_clo_fns(
      al_tail(funcs),
      targets,
      al_cons(xa_air_opt_h_known_clo_fn(al_head(funcs), targets), acc)
    );
  }
}

/// Specialize static closures among local AIR-H definitions.
[[nodiscard]] AlVal xa_air_opt_h_known_clo_local(auto funcs) {
  const auto targets = xa_air_opt_h_known_clo_targets(funcs, AlMap{});
  if (al_len(targets) == int64_t{0}) {
    return funcs;
  } else {
    return xa_air_opt_par_known_clo_fns(funcs, targets);
  }
}

/// Collects 2..4-return multi-value inline candidates for the post-IPA-ret-SROA inlining round.
// local
[[nodiscard]] AlVal xa_air_opt_h_inline_mv_cands(auto fns, auto data_kinds, auto rets_map, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    const auto nr = xa_list_len(xa_air_fn_rets(fn));
    const auto blks = xa_air_fn_blocks(fn);
    const auto ok = al_and(
      (nr >= int64_t{2}),
      [&]() -> AlVal {
        return al_and(
          (nr <= int64_t{4}),
          [&]() -> AlVal {
            return al_and(
              xa_air_opt_h_inline_callee_ok_p(fn, data_kinds),
              [&]() -> AlVal {
                return xa_air_opt_h_inline_tc_rets_match_p(
                  blks,
                  int64_t{0},
                  al_len(blks),
                  xa_air_fn_rets(fn),
                  rets_map
                );
              }
            );
          }
        );
      }
    );
    return xa_air_opt_h_inline_mv_cands(
      al_tail(fns),
      data_kinds,
      rets_map,
      al_if(al_truthy(ok), [&]() { return al_put(acc, xa_air_fn_name(fn), fn); }, [&]() { return acc; })
    );
  }
}

/// Post-IPA-ret-SROA `-O2` pass: inlines newly created/eligible 2..4-return multi-value helpers before ABI promotion,
/// under `keep-frames` (a ret-SROA clone calling its recursive owner must keep that frame in runtime backtraces).
// local
[[nodiscard]] AlVal xa_air_opt_h_inline_mv_post_fns(auto funcs, auto data_kinds) {
  if (!al_truthy(xa_air_opt_par_any_loop_opt_p(funcs))) {
    return funcs;
  } else {
    const auto dk = al_put(data_kinds, al_sym("keep-frames"), true);
    const auto rets_map = xa_air_opt_h_inline_build_rets_map(funcs, AlMap{});
    const auto cand_map = xa_air_opt_h_inline_mv_cands(funcs, dk, rets_map, AlMap{});
    if (al_len(cand_map) == int64_t{0}) {
      return funcs;
    } else {
      return xa_air_opt_h_inline_pass_loop(funcs, dk, rets_map, cand_map, int64_t{2});
    }
  }
}

/// Specialize known scalar calls, local closures, IPA HOFs, inlining, IPA return-value SROA, post-SROA MV inlining,
/// and W13-B ABI promotion (x86-64 `-O2` M4b path; may clone non-tail direct calls).
[[nodiscard]] AlVal xa_air_opt_h_inline_m4b_fns(auto funcs, auto data_kinds) {
  return xa_air_ipa_plist_mod(
    xa_air_opt_h_mv_stamp_fns_dk(
      xa_air_w13b_promote_mod(
        xa_air_opt_h_inline_mv_post_fns(
          xa_air_ipa_ret_sroa(
            xa_air_opt_h_inline_leaf_loops_fns(
              xa_air_ipa_spec_fixnum(
                xa_air_opt_h_inline_local_fns(
                  xa_air_ipa_spec_hof(
                    xa_air_sroa_clo_fns(xa_air_opt_h_known_clo_local(funcs), data_kinds),
                    data_kinds
                  ),
                  data_kinds
                )
              ),
              data_kinds
            ),
            data_kinds
          ),
          data_kinds
        ),
        data_kinds
      ),
      data_kinds
    ),
    data_kinds
  );
}

/// True when any function in `fns` carries the `wasm-compact` attribute.
// local
[[nodiscard]] AlVal xa_air_opt_h_any_compact_p(auto fns) {
  if (al_is_null(fns)) {
    return nullptr;
  } else if (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(al_head(fns)), "wasm-compact"))) {
    return true;
  } else {
    return xa_air_opt_h_any_compact_p(al_tail(fns));
  }
}

/// Public AIR-H module inline entry (`keep-frames` preserves non-tail backtrace frames; `--wasm-compact` skips bloat).
[[nodiscard]] AlVal xa_air_opt_h_inline_mod(auto hmod) {
  if (!(al_is_pair(hmod) && al_eq(al_head(hmod), al_sym("air-mod")))) {
    return hmod;
  } else {
    const auto funcs = xa_air_mod_funcs(hmod);
    const auto compact_p = xa_air_opt_h_any_compact_p(funcs);
    const auto data_kinds = al_put(xa_air_opt_h_inline_build_data_kinds(xa_air_mod_data(hmod), AlMap{}), al_sym("keep-frames"), true);
    const auto nfuns = [&]() -> AlVal {
      if (al_truthy(compact_p)) {
        return xa_air_opt_h_mv_stamp_fns_dk(xa_air_sroa_clo_fns(funcs, data_kinds), data_kinds);
      } else {
        return xa_air_ipa_plist_mod(
          xa_air_opt_h_mv_stamp_fns_dk(
            xa_air_w13b_promote_mod(
              xa_air_opt_h_inline_mv_post_fns(
                xa_air_ipa_ret_sroa(
                  xa_air_opt_h_inline_leaf_loops_fns(
                    xa_air_ipa_spec_fixnum(
                      xa_air_opt_h_inline_local_fns(
                        xa_air_ipa_spec_hof(xa_air_sroa_clo_fns(funcs, data_kinds), data_kinds),
                        data_kinds
                      )
                    ),
                    data_kinds
                  ),
                  data_kinds
                ),
                data_kinds
              ),
              data_kinds
            ),
            data_kinds
          ),
          data_kinds
        );
      }
    }();
    if (al_eq(nfuns, funcs)) {
      return hmod;
    } else {
      return xa_air_mk_mod(
        xa_air_mod_name(hmod),
        xa_air_mod_data(hmod),
        nfuns,
        xa_air_mod_attrs(hmod)
      );
    }
  }
}

/// Public AIR-H Entry Points
/// Maps each non-entry empty passthrough block's name to its jump target, the index that drives
/// passthrough-only threading of empty join wrappers (such as `els_1 -> jump ifj_3`).
[[nodiscard]] AlVal xa_air_opt_h_build_pt_map(auto blocks, auto b, auto nb, auto pt_m) {
  if (b >= nb) {
    return pt_m;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto pt = al_if((b == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_passthru_target(blk); });
    return xa_air_opt_h_build_pt_map(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_if(al_is_null(pt), [&]() { return pt_m; }, [&]() { return al_put(pt_m, xa_air_blk_name(blk), pt); })
    );
  }
}

/// Eliminates trivial empty passthrough blocks in AIR-H before fact narrowing and GVN, so empty join
/// wrappers do not destroy branch facts or GVN availability across short-circuit `(and ...)` / `(or ...)` paths.
[[nodiscard]] AlVal xa_air_opt_h_passthru_core(auto blocks) {
  const auto nb = al_len(blocks);
  const auto pt_m = xa_air_opt_h_build_pt_map(blocks, int64_t{0}, nb, AlMap{});
  if (al_len(pt_m) == int64_t{0}) {
    return al_cons(blocks, nullptr);
  } else {
    return xa_air_opt_l_thread_blks_opt(
      blocks,
      int64_t{0},
      nb,
      pt_m,
      AlMap{},
      true,
      nullptr,
      nullptr
    );
  }
}

/// Registers newly appended PRE edge-split blocks into `blkidx` without scanning unchanged blocks.
[[nodiscard]] AlVal xa_air_opt_h_pre_blkidx(auto blocks, auto i, auto nb, auto blkidx) {
  if (i >= nb) {
    return blkidx;
  } else {
    return xa_air_opt_h_pre_blkidx(
      blocks,
      al_fx_add(i, int64_t{1}),
      nb,
      al_put(blkidx, xa_air_blk_name(al_vec_ref(blocks, i)), i)
    );
  }
}

/// Runs the full AIR-H optimization pipeline on a single function (passthrough cleanup, fact narrowing,
/// GVN + jump threading, read-only PRE on threaded joins, constant folding, pruning, DCE, and iterative
/// refolding over any CFG whose joins lost predecessors until no further branch folds).
[[nodiscard]] AlVal xa_air_opt_h_fn_with_literals(auto fn, auto literals) {
  const auto blocks0 = xa_air_fn_blocks(fn);
  const auto blkidx0 = xa_air_fn_blkidx(fn);
  const auto valtbl0 = xa_air_fn_valtbl(fn);
  const auto mv_m = xa_air_opt_h_mv_map_of(fn, literals);
  const auto pt = xa_air_opt_h_passthru_core(blocks0);
  const auto fr = xa_air_opt_h_facts_with_rpo_mv(al_head(pt), blkidx0, mv_m);
  const auto rr0 = al_nth(int64_t{2}, fr);
  const auto nbh = al_len(al_nth(int64_t{0}, fr));
  const auto has_hnd = al_if((nbh <= int64_t{1}), [&]() { return nullptr; }, [&]() { return xa_air_opt_has_handler_p(al_nth(int64_t{0}, fr), int64_t{0}, nbh); });
  const auto gv = xa_air_opt_gvn_jt(al_nth(int64_t{0}, fr), blkidx0, rr0, true, valtbl0, has_hnd, true);
  const auto pre = al_if(al_truthy(al_nth(int64_t{2}, gv)), [&]() { return xa_air_opt_h_pre_after_jt(al_nth(int64_t{0}, gv), blkidx0, valtbl0, has_hnd); }, [&]() { return al_cons(al_nth(int64_t{0}, gv), nullptr); });
  const auto pre_chg = al_tail(pre);
  const auto pre_blks = al_head(pre);
  const auto blkidx1 = al_if((al_truthy(pre_chg) && (al_len(pre_blks) > nbh)), [&]() { return xa_air_opt_h_pre_blkidx(pre_blks, nbh, al_len(pre_blks), blkidx0); }, [&]() { return blkidx0; });
  const auto gv_rr = al_if(al_truthy(pre_chg), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{3}, gv); });
  const auto cr = xa_air_opt_h_cfold_with_rpo(
    pre_blks,
    blkidx1,
    al_if(al_is_null(gv_rr), [&]() { return nullptr; }, [&]() { return al_head(gv_rr); }),
    literals
  );
  const auto pr = xa_air_opt_prune_unreachable_with_rpo(
    al_head(cr),
    blkidx1,
    al_if((al_truthy(pre_chg) || al_truthy(al_tail(cr))), [&]() { return nullptr; }, [&]() { return gv_rr; })
  );
  const auto has_hcase = al_and(
    (!al_truthy(has_hnd)),
    [&]() -> AlVal {
      return al_and(
        (al_len(al_nth(int64_t{0}, pr)) > int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            (!(al_eq(al_nth(int64_t{3}, pr), al_if(al_is_null(gv_rr), [&]() { return nullptr; }, [&]() { return al_head(gv_rr); })))),
            [&]() -> AlVal {
              return xa_air_opt_rpo_has_hcase_p(al_nth(int64_t{3}, pr), al_nth(int64_t{0}, pr));
            }
          );
        }
      );
    }
  );
  const auto dr = xa_air_opt_dce_after_prune(pr, al_or(has_hnd, [&]() -> AlVal { return has_hcase; }));
  const auto rf = [&]() -> AlVal {
    if (al_truthy(al_tail(pt)) ||
      al_truthy(al_nth(int64_t{2}, gv)) ||
      al_truthy(pre_chg) ||
      al_truthy(al_tail(cr)) ||
      al_truthy(al_nth(int64_t{2}, pr))) {
      return xa_air_opt_h_refold_loop(
        al_head(dr),
        al_nth(int64_t{1}, pr),
        al_fx_add(al_len(al_head(dr)), int64_t{2}),
        nullptr,
        literals,
        mv_m
      );
    } else {
      return nullptr;
    }
  }();
  if (al_is_pair(rf) && al_truthy(al_nth(int64_t{1}, rf))) {
    return xa_air_opt_rebuild_fn_bi(fn, al_nth(int64_t{0}, rf), al_nth(int64_t{2}, rf));
  } else if (al_truthy(al_tail(pt)) ||
    al_truthy(al_nth(int64_t{1}, fr)) ||
    al_truthy(al_nth(int64_t{1}, gv)) ||
    al_truthy(pre_chg) ||
    al_truthy(al_tail(cr)) ||
    al_truthy(al_nth(int64_t{2}, pr)) ||
    al_truthy(al_tail(dr))) {
    return xa_air_opt_rebuild_fn_bi(fn, al_head(dr), al_nth(int64_t{1}, pr));
  } else {
    return fn;
  }
}

/// Optimizes an isolated function (after `-O2` SROA) without information about the module's data declarations.
[[nodiscard]] AlVal xa_air_opt_h_fn(auto fn) {
  return xa_air_opt_h_fn_with_literals(xa_air_opt_sroa_fn(fn), nullptr);
}

/// Further AIR-H fact rounds over a CFG that the first round threaded, folded or pruned: a join that lost predecessors
/// gives its parameters the facts of the remaining edge arguments, so type tests that only now became decidable fold,
/// and cfold, pruning and DCE drop their dead tag-dispatch blocks (whose header or field loads on a now statically known
/// kind the AIR verifier rejects). Returns (blocks . changed).
[[nodiscard]] AlVal xa_air_opt_h_refold(auto blocks, auto blkidx) {
  const auto r = xa_air_opt_h_refold_loop(
    blocks,
    blkidx,
    al_fx_add(al_len(blocks), int64_t{2}),
    nullptr,
    nullptr,
    nullptr
  );
  return al_cons(al_nth(int64_t{0}, r), al_nth(int64_t{1}, r));
}

/// One refold round (facts, cfold, pruning, DCE), repeated while its cfold turns a `br` into a `jump` (pruning only
/// follows such a fold): a join that fold strips of a predecessor gets its new facts from the next round's fact pass.
/// Each repeat removes a `br`, so the rounds stay below the block count `fuel` starts from and reach the fixed point.
/// Returns (blocks changed blkidx), `chg` saying an earlier round changed them and `blkidx` indexing the result.
[[nodiscard]] AlVal xa_air_opt_h_refold_loop(auto blocks, auto blkidx, int64_t fuel, auto chg, auto literals, auto mv_m) {
  const auto fr = xa_air_opt_h_facts_with_rpo_mv(blocks, blkidx, mv_m);
  const auto rr = al_nth(int64_t{2}, fr);
  if (al_is_null(al_nth(int64_t{1}, fr))) {
    return al_list(blocks, chg, blkidx);
  } else {
    const auto fb = al_nth(int64_t{0}, fr);
    const auto cr = xa_air_opt_h_cfold_with_rpo(
      fb,
      blkidx,
      al_if(al_is_null(rr), [&]() { return nullptr; }, [&]() { return al_head(rr); }),
      literals
    );
    const auto pr = xa_air_opt_prune_unreachable_with_rpo(
      al_head(cr),
      blkidx,
      al_if(al_truthy(al_tail(cr)), [&]() { return nullptr; }, [&]() { return rr; })
    );
    const auto dr = xa_air_opt_dce_with_rpo(
      al_nth(int64_t{0}, pr),
      al_nth(int64_t{1}, pr),
      al_nth(int64_t{3}, pr)
    );
    if ((fuel > int64_t{0}) &&
      (al_truthy(al_nth(int64_t{2}, pr)) ||
        (al_truthy(al_tail(cr)) &&
          al_truthy(xa_air_opt_h_term_folded_p(fb, al_head(cr), int64_t{0}, al_len(fb)))))) {
      return xa_air_opt_h_refold_loop(
        al_head(dr),
        al_nth(int64_t{1}, pr),
        al_fx_sub(fuel, int64_t{1}),
        true,
        literals,
        mv_m
      );
    } else {
      return al_list(al_head(dr), true, al_nth(int64_t{1}, pr));
    }
  }
}

/// Tests whether AIR-H constant folding turned a terminator of blocks `b`..`nb`-1 into a jump: cfold keeps every
/// terminator it does not fold `eq` to the one it read, so an identity change marks a removed CFG edge.
[[nodiscard]] AlVal xa_air_opt_h_term_folded_p(auto old, auto new_, int64_t b, int64_t nb) {
  if (b >= nb) {
    return nullptr;
  } else if (!(al_eq(xa_air_blk_term(al_vec_ref(old, b)), xa_air_blk_term(al_vec_ref(new_, b))))) {
    return true;
  } else {
    return xa_air_opt_h_term_folded_p(old, new_, al_fx_add(b, int64_t{1}), nb);
  }
}

/// Applies the per-function AIR-H optimization pipeline across a module's function list: the same SROA, box
/// forwarding (with the H-to-L data kinds `dk`) and tag threading as native lowering (`xa-air-opt-h-fn-dk`).
[[nodiscard]] AlVal xa_air_opt_h_fns_loop(auto fns, auto literals, auto dk, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_h_fns_loop(
      al_tail(fns),
      literals,
      dk,
      al_cons(xa_air_opt_h_fn_dk_lit(al_head(fns), dk, literals), acc)
    );
  }
}

/// Runs the AIR-H module optimization pipeline: optional inlining, per-function passes, a second inline+cfold
/// round so freshly-folded constants (such as devirted tailcalls now returning a `h.const (data vec_N)` leaf
/// through a 1-block pure ADT constructor) can further propagate, and an effect fixpoint.
[[nodiscard]] AlVal xa_air_opt_h_mod_opts(auto hmod, auto no_inline_p) {
  if (!(al_is_pair(hmod) && al_eq(al_head(hmod), al_sym("air-mod")))) {
    return xa_air_err("xa-air-opt-h-mod: expected air-mod record");
  } else {
    const auto kinds = xa_air_opt_h_inline_build_data_kinds(xa_air_mod_data(hmod), AlMap{});
    const auto literals = al_get(kinds, al_sym("literal-vecs"));
    const auto dk = xa_air_h2l_build_data_kinds(xa_air_mod_data(hmod), AlMap{});
    const auto hmod1 = al_if(al_truthy(no_inline_p), [&]() { return hmod; }, [&]() { return xa_air_opt_h_inline_mod(hmod); });
    const auto lit1 = xa_air_opt_h_mv_attach_literals(literals, xa_air_mod_funcs(hmod1));
    const auto fns1 = xa_air_opt_par_h_fns(xa_air_mod_funcs(hmod1), lit1, dk);
    const auto hmod2 = [&]() -> AlVal {
      if (al_truthy(no_inline_p)) {
        return hmod1;
      } else {
        return xa_air_opt_h_inline_mod(
          xa_air_mk_mod(
            xa_air_mod_name(hmod1),
            xa_air_mod_data(hmod1),
            fns1,
            xa_air_mod_attrs(hmod1)
          )
        );
      }
    }();
    const auto lit2 = al_if(al_truthy(no_inline_p), [&]() { return lit1; }, [&]() { return xa_air_opt_h_mv_attach_literals(literals, xa_air_mod_funcs(hmod2)); });
    const auto fns2 = al_if(al_truthy(no_inline_p), [&]() { return fns1; }, [&]() { return xa_air_opt_par_h_fns(xa_air_mod_funcs(hmod2), lit2, dk); });
    const auto priv_p = xa_air_v_has_attr_p(xa_air_mod_attrs(hmod2), "privileged");
    const auto fns = xa_air_l_fix_effects_opts(fns2, priv_p);
    return xa_air_ok(
      xa_air_mk_mod(
        xa_air_mod_name(hmod2),
        xa_air_mod_data(hmod2),
        fns,
        xa_air_mod_attrs(hmod2)
      )
    );
  }
}

/// Public AIR-H module optimizer entry point with bounded inlining enabled.
[[nodiscard]] AlVal xa_air_opt_h_mod(auto hmod) {
  return xa_air_opt_h_mod_opts(hmod, nullptr);
}

