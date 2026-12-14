// [Alien pure view (cpp) | 236 fns, 0 structs | 0 effectful]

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
template <typename F, typename A, typename M> inline auto al_map_fold(F&& fn, A acc, const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    for (const auto& kv : m) acc = fn(acc, kv.first, kv.second);
    return acc;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_fold(std::forward<F>(fn), std::move(acc), *mp);
    throw std::runtime_error("Expected map");
  } else { (void)fn; (void)acc; (void)m; throw std::runtime_error("Expected map"); }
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

[[nodiscard]] AlVal xa_air_opt_bw_tag0_fw_p(auto a, auto cx);
[[nodiscard]] AlVal xa_air_opt_bw_nonptr_p(auto vn, auto cx);
[[nodiscard]] AlVal xa_air_opt_bw_unref(auto vn, auto cx, int64_t d);
[[nodiscard]] AlVal xa_air_opt_bw_kind_dom_p(auto vr, int64_t b, auto cx, int64_t n);
[[nodiscard]] AlVal xa_air_opt_bw_peel(auto vn, auto cx, int64_t d);
[[nodiscard]] AlVal xa_air_opt_bw_plroot(auto vn, auto cx, int64_t d, auto stk);
[[nodiscard]] AlVal xa_air_opt_bw_peel_all(auto as, auto cx, auto acc);
[[nodiscard]] AlVal xa_air_opt_bw_pidx(auto ps, auto vn, int64_t j);
[[nodiscard]] AlVal xa_air_opt_bw_in_args(auto ps, auto bn, int64_t j, auto cx, auto acc);
[[nodiscard]] AlVal xa_air_opt_bw_edge_args(auto os, auto bn, int64_t j, auto acc);
[[nodiscard]] AlVal xa_air_opt_bw_any_nil_p(auto xs);
[[nodiscard]] AlVal xa_air_opt_bw_lroot_all(auto ns, auto cx, int64_t d, auto stk, auto r);
[[nodiscard]] AlVal xa_air_opt_bw_kpart(auto x);
[[nodiscard]] AlVal xa_air_opt_bw_kroot(auto r);
[[nodiscard]] AlVal xa_air_opt_bw_group_list(auto keys, auto gm, auto acc);
[[nodiscard]] AlVal xa_air_opt_bw_foreign_sign_p(auto cs, auto hk);
[[nodiscard]] AlVal xa_air_opt_bw_bits_rng(auto x, auto cx);
[[nodiscard]] AlVal xa_air_opt_bw_rng2(auto op, auto x, auto y, auto cx, int64_t d);
[[nodiscard]] AlVal xa_air_opt_bw_nonneg_p(auto root, auto kmin, auto kmax, auto cx);
[[nodiscard]] AlMap xa_air_opt_bw_put_names(auto ds, AlMap acc);
[[nodiscard]] AlMap xa_air_opt_bw_def_insts(std::vector<AlVal> insts, int64_t i, AlMap acc);
[[nodiscard]] AlVal xa_air_opt_bw_ops_uses(auto os, auto dm, auto acc);
[[nodiscard]] AlVal xa_air_opt_bw_fact_uses(auto fs, auto dm, auto acc);
[[nodiscard]] AlVal xa_air_opt_bw_blk_uses(auto blk, auto dm);
[[nodiscard]] AlVal xa_air_opt_bw_param_uses(auto ps, auto dm, auto acc);
[[nodiscard]] AlVal xa_air_opt_bw_doms(int64_t b, auto cx, auto acc);
[[nodiscard]] AlVal xa_air_opt_bw_f64_in(auto bs, auto in, auto cx, auto acc);
[[nodiscard]] AlVal xa_air_opt_bw_f64_insts(std::vector<AlVal> insts, int64_t i, auto in, auto cx, auto acc);
[[nodiscard]] AlVal xa_air_opt_bw_f64_ops(auto os, auto in, auto cx, auto acc);
[[nodiscard]] AlVal xa_air_opt_bw_f64_op(auto o, auto in, auto cx, auto acc);
[[nodiscard]] AlVal xa_air_opt_bw_nf64(auto los, auto cx, int64_t acc);
[[nodiscard]] AlVal xa_air_opt_bw_add_new(auto us, auto seen, auto acc, auto cx);
[[nodiscard]] AlVal xa_air_opt_bw_gkey_in_p(auto k, auto gs);
[[nodiscard]] AlVal xa_air_opt_bw_from(auto bs, int64_t b);
[[nodiscard]] AlVal xa_air_opt_bw_try_ms(auto ms, int64_t n, int64_t h, auto hs, auto inc, auto mems, int64_t ilim, auto cx, auto alt);
[[nodiscard]] AlVal xa_air_opt_bw_head_group(auto gs, auto k);
[[nodiscard]] AlVal xa_air_opt_bw_other_groups(auto gs, auto k, auto acc);
[[nodiscard]] AlVal xa_air_opt_bw_plan_region(int64_t h, auto hs, auto inc, int64_t m, auto mems, int64_t ilim, auto cx);
[[nodiscard]] AlVal xa_air_opt_bw_blk_names_of(auto bs, auto cx, auto acc);
[[nodiscard]] AlVal xa_air_opt_bw_zuses_ok(auto us, int64_t b, auto cx);
[[nodiscard]] AlVal xa_air_opt_bw_ninsts(auto bs, auto cx, int64_t acc);
[[nodiscard]] AlVal xa_air_opt_bw_mems_in_p(auto ss, auto rset, int64_t h);
[[nodiscard]] AlVal xa_air_opt_bw_ren_ops(auto os, auto vren, auto bren, auto acc);
[[nodiscard]] AlVal xa_air_opt_bw_ren_facts(auto fs, auto vren, auto acc);
[[nodiscard]] AlVal xa_air_opt_bw_pfx_vars(auto ns, auto cp, auto vren);
[[nodiscard]] AlVal xa_air_opt_bw_st_fhd(auto name, auto ps);
[[nodiscard]] AlVal xa_air_opt_bw_st_lanes(auto w0, auto w);
[[nodiscard]] AlVal xa_air_opt_bw_st_hot_blks(std::vector<AlVal> blocks, int64_t b, auto op, int64_t acc);
[[nodiscard]] AlVal xa_air_opt_bw_st_fns(auto fns, auto acc);
[[nodiscard]] AlVal xa_air_opt_su_match_body(int64_t h, int64_t b, auto g, auto hop, auto lim, auto inv_h, auto blocks, auto blkidx, auto pred_cnt, auto preds_m, auto idom);
[[nodiscard]] AlVal xa_air_opt_su_latch_step(auto lblk, auto hname, auto g);
[[nodiscard]] AlVal xa_air_opt_su_pfx_free_p(auto names, auto pfx);
[[nodiscard]] AlVal xa_air_opt_su_no_abn_insts_p(std::vector<AlVal> insts, int64_t i, int64_t n);
[[nodiscard]] AlVal xa_air_opt_kd_all_nil_p(auto xs);
[[nodiscard]] AlVal xa_air_opt_kd_nils(auto xs, auto acc);
[[nodiscard]] AlVal xa_air_opt_lh_loops(auto hdrs, auto hm, auto preds_m, auto rn, auto rpo, auto blocks, auto blkidx, auto valtbl, auto bm, auto entry_ins, int64_t id, auto chg);

/// Function context #(blocks blkidx valtbl preds rpo idom nil rpo-num) in the layout of xa-air-opt-loop-fcx, so the
/// loop pass's definition and immediate helpers apply to it.
[[nodiscard]] AlVal xa_air_opt_bw_cx(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto blkidx = xa_air_fn_blkidx(fn);
  const auto pri = xa_air_opt_blks_pri(blocks, blkidx);
  return std::vector<AlVal>{
    blocks,
    blkidx,
    xa_air_fn_valtbl(fn),
    al_nth(int64_t{0}, pri),
    al_nth(int64_t{1}, pri),
    al_nth(int64_t{2}, pri),
    nullptr,
    xa_air_opt_build_rpo_num(al_nth(int64_t{1}, pri), int64_t{0}, AlMap{}),
  };
}

/// Block record of block id `b`.
[[nodiscard]] AlVal xa_air_opt_bw_blk(int64_t b, auto cx) {
  return al_vec_ref(al_at_c<0>(cx), b);
}

/// Block id of the target of operand `r` when it is a `blk-ref`, else nil.
[[nodiscard]] AlVal xa_air_opt_bw_rid(auto r, auto cx) {
  if (al_truthy(xa_air_opt_loop_ref_p(r))) {
    return al_get(al_at_c<1>(cx), al_nth(int64_t{1}, r));
  } else {
    return nullptr;
  }
}

/// True when block id `b` carries the `cold` attribute.
[[nodiscard]] AlVal xa_air_opt_bw_cold_p(auto b, auto cx) {
  return al_and(
    al_is_int(b),
    [&]() -> AlVal {
      return xa_air_opt_licm_tag_p(
        xa_air_blk_attrs(xa_air_opt_bw_blk(al_narrow<int64_t>(b), cx)),
        "cold"
      );
    }
  );
}

/// `(root . k)` when |k| < 2^20, else nil.
[[nodiscard]] AlVal xa_air_opt_bw_lk(auto root, auto k) {
  if ((k < int64_t{1048576}) && (k > int64_t{-1048576})) {
    return al_cons(root, k);
  } else {
    return nullptr;
  }
}

/// `(root . k)` of integer operand `a` read as `root + k` (wrapping) through `l.add`/`l.sub` of constants and the
/// `l.val.bits` of a `tag0` `l.fix.word` (see the section notes), |k| < 2^20: root is an SSA name, `(bits x)` for the
/// raw word of a non-pointer value x (one root however many `l.val.bits x` compute it), or nil for a constant.
[[nodiscard]] AlVal xa_air_opt_bw_lin(auto a, auto cx, auto k, int64_t d) {
  const auto c = xa_air_opt_loop_imm(a);
  if (!al_is_null(c)) {
    return xa_air_opt_bw_lk(nullptr, (k + c));
  } else if (!al_truthy(xa_air_opt_licm_var_p(a))) {
    return nullptr;
  } else if (d > int64_t{8}) {
    return xa_air_opt_bw_lk(al_nth(int64_t{1}, a), k);
  } else {
    const auto op = xa_air_opt_loop_def_op(a, cx);
    const auto as = xa_air_opt_loop_def_args(a, cx);
    const auto n = xa_list_len(as);
    const auto c1 = al_if((n == int64_t{2}), [&]() { return xa_air_opt_loop_imm(al_nth(int64_t{1}, as)); }, [&]() { return nullptr; });
    const auto c0 = al_if((n == int64_t{2}), [&]() { return xa_air_opt_loop_imm(al_nth(int64_t{0}, as)); }, [&]() { return nullptr; });
    if (al_equal(op, "l.add") &&
      al_is_int(c1) &&
      al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, as)))) {
      return xa_air_opt_bw_lin(al_nth(int64_t{0}, as), cx, (k + c1), al_fx_add(d, int64_t{1}));
    } else if (al_equal(op, "l.add") &&
      al_is_int(c0) &&
      al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{1}, as)))) {
      return xa_air_opt_bw_lin(al_nth(int64_t{1}, as), cx, (k + c0), al_fx_add(d, int64_t{1}));
    } else if (al_equal(op, "l.sub") &&
      al_is_int(c1) &&
      al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, as)))) {
      return xa_air_opt_bw_lin(al_nth(int64_t{0}, as), cx, (k - c1), al_fx_add(d, int64_t{1}));
    } else if (al_equal(op, "l.or") &&
      al_is_int(c1) &&
      al_truthy(xa_air_opt_or_disjoint_p(al_nth(int64_t{0}, as), c1, cx))) {
      return xa_air_opt_bw_lin(al_nth(int64_t{0}, as), cx, (k + c1), al_fx_add(d, int64_t{1}));
    } else if (al_equal(op, "l.or") &&
      al_is_int(c0) &&
      al_truthy(xa_air_opt_or_disjoint_p(al_nth(int64_t{1}, as), c0, cx))) {
      return xa_air_opt_bw_lin(al_nth(int64_t{1}, as), cx, (k + c0), al_fx_add(d, int64_t{1}));
    } else if (al_equal(op, "l.val.bits") &&
      (n == int64_t{1}) &&
      al_truthy(xa_air_opt_bw_tag0_fw_p(al_nth(int64_t{0}, as), cx))) {
      return xa_air_opt_bw_lin(
        al_head(xa_air_opt_loop_def_args(al_nth(int64_t{0}, as), cx)),
        cx,
        k,
        al_fx_add(d, int64_t{1})
      );
    } else if (al_equal(op, "l.val.bits") &&
      (n == int64_t{1}) &&
      al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, as))) &&
      al_truthy(xa_air_opt_bw_nonptr_p(al_nth(int64_t{1}, al_nth(int64_t{0}, as)), cx))) {
      return xa_air_opt_bw_lk(al_list(al_sym("bits"), al_nth(int64_t{1}, al_nth(int64_t{0}, as))), k);
    } else {
      return xa_air_opt_bw_lk(al_nth(int64_t{1}, a), k);
    }
  }
}

/// True when operand `a` is defined by an `l.fix.word` with `(attr tag0 t)`, whose input has clear low three bits,
/// so the word equals that input (without the attribute the backend emits `and -8`, which changes the low bits).
[[nodiscard]] AlVal xa_air_opt_bw_tag0_fw_p(auto a, auto cx) {
  const auto ins = al_if(al_truthy(xa_air_opt_licm_var_p(a)), [&]() { return xa_air_opt_loop_def(al_nth(int64_t{1}, a), cx); }, [&]() { return nullptr; });
  return al_and(
    (!al_is_null(ins)),
    [&]() -> AlVal {
      return al_and(
        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.fix.word"),
        [&]() -> AlVal {
          return al_and(
            (xa_list_len(xa_air_inst_args(ins)) == int64_t{1}),
            [&]() -> AlVal {
              return xa_air_opt_tags_has_p(xa_air_inst_attrs(ins), "tag0");
            }
          );
        }
      );
    }
  );
}

/// True when `val` value `vn` is a proven non-pointer word (a fixnum or immediate fact, or an `l.fix.word` or integer
/// or nil `h.const` definition): a moving GC changes a pointer's bits, so only such a value has one `(bits x)` root.
[[nodiscard]] AlVal xa_air_opt_bw_nonptr_p(auto vn, auto cx) {
  const auto ins = xa_air_opt_loop_def(vn, cx);
  return al_or(
    xa_air_opt_licm_nonptr_facts_p(xa_air_opt_licm_facts_of(vn, al_at_c<2>(cx))),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(ins)),
        [&]() -> AlVal {
          return xa_air_opt_licm_nonptr_def_p(
            xa_air_opt_licm_opstr(xa_air_inst_op(ins)),
            xa_air_inst_args(ins)
          );
        }
      );
    }
  );
}

/// True when the facts of SSA value `vn` prove a packed vector, whose element count at +3 never changes, or a
/// dominator of block `b` proves a packed or plain vector by a subtag test (xa-air-opt-bw-kind-dom-p). A `(kind vec)`
/// fact alone does not do: it also holds for a raw struct (subtags 120 and 152), whose word at +3 is no length.
[[nodiscard]] AlVal xa_air_opt_bw_vec_p(auto vn, int64_t b, auto cx) {
  return al_or(
    xa_air_opt_licm_pvec_kind_p(xa_air_opt_licm_facts_of(vn, al_at_c<2>(cx))),
    [&]() -> AlVal {
      return xa_air_opt_bw_kind_dom_p(xa_air_opt_bw_unref(vn, cx, int64_t{0}), b, cx, int64_t{64});
    }
  );
}

/// Root of SSA name `vn` through `h.refine` copies.
[[nodiscard]] AlVal xa_air_opt_bw_unref(auto vn, auto cx, int64_t d) {
  const auto r = al_list(al_sym("var"), vn);
  if ((d < int64_t{8}) &&
    al_equal(xa_air_opt_loop_def_op(r, cx), "h.refine") &&
    al_truthy(xa_air_opt_licm_var_p(al_head(xa_air_opt_loop_def_args(r, cx))))) {
    return xa_air_opt_bw_unref(
      al_nth(int64_t{1}, al_head(xa_air_opt_loop_def_args(r, cx))),
      cx,
      al_fx_add(d, int64_t{1})
    );
  } else {
    return vn;
  }
}

/// True when operand `a` is the constant `k`.
[[nodiscard]] AlVal xa_air_opt_bw_imm_is_p(auto a, auto k) {
  return al_equal(xa_air_opt_loop_imm(a), k);
}

/// True when `b1` operand `c` tests that the value whose root is `vr` has a vector subtag:
/// `(l.eq (l.and (l.load i64 V -5) 248) K)` (either operand order) with K one of 56 88 104 136 184 248.
[[nodiscard]] AlVal xa_air_opt_bw_subtag_test_p(auto c, auto vr, auto cx) {
  const auto as = al_if(al_equal(xa_air_opt_loop_def_op(c, cx), "l.eq"), [&]() { return xa_air_opt_loop_def_args(c, cx); }, [&]() { return nullptr; });
  const auto k = [&]() -> AlVal {
    if (!(xa_list_len(as) == int64_t{2})) {
      return nullptr;
    } else if (al_is_int(xa_air_opt_loop_imm(al_nth(int64_t{1}, as)))) {
      return xa_air_opt_loop_imm(al_nth(int64_t{1}, as));
    } else {
      return xa_air_opt_loop_imm(al_nth(int64_t{0}, as));
    }
  }();
  const auto x = al_if(al_is_int(xa_air_opt_loop_imm(al_nth(int64_t{1}, as))), [&]() { return al_nth(int64_t{0}, as); }, [&]() { return al_nth(int64_t{1}, as); });
  const auto ms = al_if(al_equal(xa_air_opt_loop_def_op(x, cx), "l.and"), [&]() { return xa_air_opt_loop_def_args(x, cx); }, [&]() { return nullptr; });
  const auto ld = [&]() -> AlVal {
    if (!(xa_list_len(ms) == int64_t{2})) {
      return nullptr;
    } else if (al_truthy(xa_air_opt_bw_imm_is_p(al_nth(int64_t{1}, ms), int64_t{248}))) {
      return al_nth(int64_t{0}, ms);
    } else if (al_truthy(xa_air_opt_bw_imm_is_p(al_nth(int64_t{0}, ms), int64_t{248}))) {
      return al_nth(int64_t{1}, ms);
    } else {
      return nullptr;
    }
  }();
  const auto la = al_if(al_equal(xa_air_opt_loop_def_op(ld, cx), "l.load"), [&]() { return xa_air_opt_loop_def_args(ld, cx); }, [&]() { return nullptr; });
  return al_and(
    xa_air_opt_licm_str_in_p(al_str(k), al_list("56", "88", "104", "136", "184", "248")),
    [&]() -> AlVal {
      return al_and(
        (xa_list_len(la) == int64_t{3}),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_nth(int64_t{0}, la)),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, la))), "i64"),
                [&]() -> AlVal {
                  return al_and(
                    xa_air_opt_licm_var_p(al_nth(int64_t{1}, la)),
                    [&]() -> AlVal {
                      return al_and(
                        xa_air_opt_bw_imm_is_p(al_nth(int64_t{2}, la), int64_t{-5}),
                        [&]() -> AlVal {
                          return al_equal(xa_air_opt_bw_unref(al_nth(int64_t{1}, al_nth(int64_t{1}, la)), cx, int64_t{0}), vr);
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

/// True when a dominator of block `b` (up to `n` steps) ends in a `br` whose true arm is the next block down the
/// dominator chain, entered from nowhere else, on a subtag test (xa-air-opt-bw-subtag-test-p) of the value rooted `vr`:
/// a value's kind never changes, so it is then a vector at `b`.
[[nodiscard]] AlVal xa_air_opt_bw_kind_dom_p(auto vr, int64_t b, auto cx, int64_t n) {
  const auto p = al_get(al_at_c<5>(cx), b);
  const auto tm = al_if((al_is_null(p) || (p == b)), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(xa_air_opt_bw_blk(p, cx)); });
  const auto as = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  if (al_is_null(tm) || (n <= int64_t{0})) {
    return nullptr;
  } else if (al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br") &&
    (xa_list_len(as) == int64_t{3}) &&
    al_equal(xa_air_opt_bw_rid(al_nth(int64_t{1}, as), cx), b) &&
    (!(al_equal(xa_air_opt_bw_rid(al_nth(int64_t{2}, as), cx), b))) &&
    al_equal(al_get(al_at_c<3>(cx), b), al_list(p)) &&
    al_truthy(xa_air_opt_bw_subtag_test_p(al_nth(int64_t{0}, as), vr, cx))) {
    return true;
  } else {
    return xa_air_opt_bw_kind_dom_p(vr, p, cx, al_fx_sub(n, int64_t{1}));
  }
}

/// True when operand `o` names the slow path of an inline packed-vector setter, `rt_fbip_<kind>_vec_set`, whose
/// result is as long as its first argument (`<kind>-vec-set` keeps the length) or which does not return.
[[nodiscard]] AlVal xa_air_opt_bw_lset_p(auto o) {
  return al_and(
    al_is_pair(o),
    [&]() -> AlVal {
      return al_and(
        al_eq(al_head(o), al_sym("imm-sym")),
        [&]() -> AlVal {
          return xa_air_opt_licm_str_in_p(
            al_str(al_nth(int64_t{1}, o)),
            al_list(
              "rt_fbip_f64_vec_set",
              "rt_fbip_i64_vec_set",
              "rt_fbip_i32_vec_set",
              "rt_fbip_f32_vec_set",
              "rt_fbip_u8_vec_set",
              "rt_fbip_u8_vec_set_u16",
              "rt_fbip_u8_vec_set_u32",
              "rt_fbip_u8_vec_set_u56"
            )
          );
        }
      );
    }
  );
}

/// Length root of SSA name `vn`: the value whose element count it shares, through `h.refine` copies, setter slow
/// paths (xa-air-opt-bw-lset-p) and block parameters whose incoming values all share one root; `vn` itself
/// otherwise. A parameter met again while it is being resolved (`stk`) keeps its own name, so a loop-carried vector
/// is its own root. The root of every value a parameter receives dominates each edge into it, so between the root's
/// definition and any use of the parameter the root is never redefined without the parameter being set again.
[[nodiscard]] AlVal xa_air_opt_bw_lroot(auto vn, auto cx, int64_t d, auto stk) {
  const auto p = xa_air_opt_bw_peel(vn, cx, int64_t{0});
  if ((d > int64_t{6}) || al_truthy(xa_air_opt_licm_str_in_p(p, stk))) {
    return p;
  } else if (al_is_null(xa_air_opt_loop_def_op(al_list(al_sym("var"), p), cx))) {
    return xa_air_opt_bw_plroot(p, cx, d, stk);
  } else {
    return p;
  }
}

/// Name `vn` past `h.refine` copies and setter slow paths (the steps of xa-air-opt-bw-lroot through instructions).
[[nodiscard]] AlVal xa_air_opt_bw_peel(auto vn, auto cx, int64_t d) {
  const auto r = al_list(al_sym("var"), vn);
  const auto op = al_if((d > int64_t{16}), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_def_op(r, cx); });
  const auto as = al_if(al_is_null(op), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_def_args(r, cx); });
  if (al_equal(op, "h.refine") && al_truthy(xa_air_opt_licm_var_p(al_head(as)))) {
    return xa_air_opt_bw_peel(al_nth(int64_t{1}, al_head(as)), cx, al_fx_add(d, int64_t{1}));
  } else if (al_equal(op, "call.rt") &&
    al_truthy(xa_air_opt_bw_lset_p(al_head(as))) &&
    al_is_pair(al_tail(as)) &&
    al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{1}, as)))) {
    return xa_air_opt_bw_peel(
      al_nth(int64_t{1}, al_nth(int64_t{1}, as)),
      cx,
      al_fx_add(d, int64_t{1})
    );
  } else {
    return vn;
  }
}

/// Length root of block parameter `vn` (xa-air-opt-bw-lroot): the root all its incoming values share, else `vn`. A
/// parameter of the entry block is its own root: the function's arguments reach it too, along no edge, and a self
/// tail call can make the entry block a loop header whose only edges are back edges (functions with handler blocks,
/// also entered along no edge, never reach this pass).
[[nodiscard]] AlVal xa_air_opt_bw_plroot(auto vn, auto cx, int64_t d, auto stk) {
  const auto b = xa_air_opt_loop_dblk(vn, cx);
  const auto blk = al_if((al_is_int(b) && (!(b == int64_t{0}))), [&]() { return xa_air_opt_bw_blk(b, cx); }, [&]() { return nullptr; });
  const auto j = al_if(al_is_null(blk), [&]() { return nullptr; }, [&]() { return xa_air_opt_bw_pidx(xa_air_blk_params(blk), vn, int64_t{0}); });
  const auto args = al_if(al_is_null(j), [&]() { return nullptr; }, [&]() { return xa_air_opt_bw_in_args(al_get(al_at_c<3>(cx), b), xa_air_blk_name(blk), j, cx, nullptr); });
  const auto ns = al_if(al_is_null(args), [&]() { return nullptr; }, [&]() { return xa_air_opt_bw_peel_all(args, cx, nullptr); });
  const auto r = al_if(al_is_null(ns), [&]() { return nullptr; }, [&]() { return xa_air_opt_bw_lroot_all(ns, cx, al_fx_add(d, int64_t{1}), al_cons(vn, stk), nullptr); });
  if (al_is_str(r)) {
    return r;
  } else {
    return vn;
  }
}

/// Distinct names (xa-air-opt-bw-peel) of the operands `as`, onto `acc`; nil when one is not an SSA name.
[[nodiscard]] AlVal xa_air_opt_bw_peel_all(auto as, auto cx, auto acc) {
  if (al_is_null(as)) {
    return acc;
  } else if (!al_truthy(xa_air_opt_licm_var_p(al_head(as)))) {
    return nullptr;
  } else {
    const auto p = xa_air_opt_bw_peel(al_nth(int64_t{1}, al_head(as)), cx, int64_t{0});
    return xa_air_opt_bw_peel_all(
      al_tail(as),
      cx,
      al_if(al_truthy(xa_air_opt_licm_str_in_p(p, acc)), [&]() { return acc; }, [&]() { return al_cons(p, acc); })
    );
  }
}

/// Index of parameter `vn` in the `(name type ...)` entries `ps`, counting from `j`, or nil.
[[nodiscard]] AlVal xa_air_opt_bw_pidx(auto ps, auto vn, int64_t j) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(ps)), vn)) {
    return j;
  } else {
    return xa_air_opt_bw_pidx(al_tail(ps), vn, al_fx_add(j, int64_t{1}));
  }
}

/// Operands the edges from the predecessor blocks `ps` into block `bn` pass at parameter `j`, onto `acc`; nil when
/// a predecessor's terminator is not a `jump` or `br` or an edge passes no such operand.
[[nodiscard]] AlVal xa_air_opt_bw_in_args(auto ps, auto bn, int64_t j, auto cx, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    const auto tm = xa_air_blk_term(xa_air_opt_bw_blk(al_head(ps), cx));
    const auto op = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_term_op(tm)); });
    const auto xs = al_if((al_equal(op, "jump") || al_equal(op, "br")), [&]() { return xa_air_opt_bw_edge_args(xa_air_term_args(tm), bn, j, nullptr); }, [&]() { return nullptr; });
    if (al_is_null(xs) || al_truthy(xa_air_opt_bw_any_nil_p(xs))) {
      return nullptr;
    } else {
      return xa_air_opt_bw_in_args(al_tail(ps), bn, j, cx, xa_append_fast(xs, acc));
    }
  }
}

/// Operand `j` of every `blk-ref` operand of `os` targeting block `bn`, onto `acc` (nil for a missing operand).
[[nodiscard]] AlVal xa_air_opt_bw_edge_args(auto os, auto bn, int64_t j, auto acc) {
  if (!al_is_pair(os)) {
    return acc;
  } else if (al_truthy(xa_air_opt_loop_ref_p(al_head(os))) &&
    al_equal(al_nth(int64_t{1}, al_head(os)), bn)) {
    return xa_air_opt_bw_edge_args(
      al_tail(os),
      bn,
      j,
      al_cons(al_if((j < xa_list_len(al_nth(int64_t{2}, al_head(os)))), [&]() { return al_nth(j, al_nth(int64_t{2}, al_head(os))); }, [&]() { return nullptr; }), acc)
    );
  } else {
    return xa_air_opt_bw_edge_args(al_tail(os), bn, j, acc);
  }
}

/// True when some element of list `xs` is nil.
[[nodiscard]] AlVal xa_air_opt_bw_any_nil_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_is_null(al_head(xs))) {
    return true;
  } else {
    return xa_air_opt_bw_any_nil_p(al_tail(xs));
  }
}

/// Length root shared by every SSA name of `ns`, else nil.
[[nodiscard]] AlVal xa_air_opt_bw_lroot_all(auto ns, auto cx, int64_t d, auto stk, auto r) {
  if (al_is_null(ns)) {
    return r;
  } else {
    const auto x = xa_air_opt_bw_lroot(al_head(ns), cx, d, stk);
    if (al_is_null(r) || al_equal(x, r)) {
      return xa_air_opt_bw_lroot_all(al_tail(ns), cx, d, stk, x);
    } else {
      return nullptr;
    }
  }
}

/// True when the facts of SSA value `vn` prove an immutable string, whose byte length at +6 never changes.
[[nodiscard]] AlVal xa_air_opt_bw_str_p(auto vn, auto cx) {
  return xa_air_opt_licm_str_kind_p(xa_air_opt_licm_facts_of(vn, al_at_c<2>(cx)));
}

/// Length root (xa-air-opt-bw-lroot) of S when operand `n` is `(l.load (type i64) S (i 6))` and that root is a string
/// proven by its facts (xa-air-opt-bw-str-p), so `n` is its byte length; else nil.
[[nodiscard]] AlVal xa_air_opt_bw_str_count(auto n, auto cx) {
  const auto as = xa_air_opt_loop_def_args(n, cx);
  const auto vr = [&]() -> AlVal {
    if (al_equal(xa_air_opt_loop_def_op(n, cx), "l.load") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_is_pair(al_nth(int64_t{0}, as)) &&
      al_eq(al_head(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, as))), "i64") &&
      al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{1}, as))) &&
      al_equal(xa_air_opt_loop_imm(al_nth(int64_t{2}, as)), int64_t{6})) {
      return xa_air_opt_bw_lroot(al_nth(int64_t{1}, al_nth(int64_t{1}, as)), cx, int64_t{0}, nullptr);
    } else {
      return nullptr;
    }
  }();
  if (al_is_str(vr) && al_truthy(xa_air_opt_bw_str_p(vr, cx))) {
    return vr;
  } else {
    return nullptr;
  }
}

/// Length root (xa-air-opt-bw-lroot) of V when operand `n` is `(l.load (type i64) V (i 3))` and that root is a vector
/// proven at block `b` (xa-air-opt-bw-vec-p), so `n` is its element count; else nil.
[[nodiscard]] AlVal xa_air_opt_bw_count(auto n, int64_t b, auto cx) {
  const auto as = xa_air_opt_loop_def_args(n, cx);
  const auto vr = [&]() -> AlVal {
    if (al_equal(xa_air_opt_loop_def_op(n, cx), "l.load") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_is_pair(al_nth(int64_t{0}, as)) &&
      al_eq(al_head(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, as))), "i64") &&
      al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{1}, as))) &&
      al_equal(xa_air_opt_loop_imm(al_nth(int64_t{2}, as)), int64_t{3})) {
      return xa_air_opt_bw_lroot(al_nth(int64_t{1}, al_nth(int64_t{1}, as)), cx, int64_t{0}, nullptr);
    } else {
      return nullptr;
    }
  }();
  if (al_is_str(vr) && al_truthy(xa_air_opt_bw_vec_p(vr, b, cx))) {
    return vr;
  } else {
    return nullptr;
  }
}

/// `(V . lk)` of bound operand `n` of a check in block `b`: lk 'r/'rs for the raw length of a vector/string, 't/'ts for
/// that count shifted left by 3 (the bound of a tagged index). Nil for any other bound.
[[nodiscard]] AlVal xa_air_opt_bw_bound(auto n, int64_t b, auto cx) {
  const auto op = xa_air_opt_loop_def_op(n, cx);
  const auto as = xa_air_opt_loop_def_args(n, cx);
  if (al_equal(op, "l.shl") &&
    (xa_list_len(as) == int64_t{2}) &&
    al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, as)), int64_t{3})) {
    const auto v = xa_air_opt_bw_count(al_nth(int64_t{0}, as), b, cx);
    if (!al_is_null(v)) {
      return al_cons(v, true);
    } else {
      const auto sv = xa_air_opt_bw_str_count(al_nth(int64_t{0}, as), cx);
      if (al_is_null(sv)) {
        return nullptr;
      } else {
        return al_cons(sv, al_sym("ts"));
      }
    }
  } else if (al_equal(op, "l.sub") &&
    (xa_list_len(as) == int64_t{2}) &&
    al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, as)))) {
    const auto k = xa_air_opt_loop_imm(al_nth(int64_t{1}, as));
    const auto v = xa_air_opt_bw_count(al_nth(int64_t{0}, as), b, cx);
    if (al_is_int(k) &&
      (k >= int64_t{1}) &&
      (k <= int64_t{15}) &&
      (!al_is_null(v)) &&
      al_truthy(xa_air_opt_bw_ule_dom_p(v, k, b, cx, int64_t{16}))) {
      return al_cons(v, k);
    } else {
      return nullptr;
    }
  } else {
    const auto v = xa_air_opt_bw_count(n, b, cx);
    if (!al_is_null(v)) {
      return al_cons(v, al_sym("r"));
    } else {
      const auto sv = xa_air_opt_bw_str_count(n, cx);
      if (al_is_null(sv)) {
        return nullptr;
      } else {
        return al_cons(sv, al_sym("rs"));
      }
    }
  }
}

/// `(form root k)` of the index `a` of a check against a bound of shape `lk`: 't a tagged root + k (for 't/'ts bounds),
/// 's an untagged `(l.sar root+k 3)` (including `(l.add (l.sar W 3) d)` -> `root + (k + 8*d)` for |d| <= 131071),
/// 'p a raw root + k, 'c a constant k in [0, 2^31). Nil otherwise.
[[nodiscard]] AlVal xa_air_opt_bw_form(auto a, auto lk, auto cx) {
  const auto l = xa_air_opt_bw_lin(a, cx, int64_t{0}, int64_t{0});
  if (al_is_null(l)) {
    return nullptr;
  } else if (al_eq(lk, true) || al_eq(lk, al_sym("ts"))) {
    if (al_is_null(al_head(l))) {
      return nullptr;
    } else {
      return al_list(true, al_head(l), al_tail(l));
    }
  } else if (al_is_null(al_head(l))) {
    if ((al_tail(l) >= int64_t{0}) && (al_tail(l) < int64_t{2147483648LL})) {
      return al_list(al_sym("c"), nullptr, al_tail(l));
    } else {
      return nullptr;
    }
  } else {
    const auto r = al_list(al_sym("var"), al_head(l));
    const auto d = al_tail(l);
    const auto as = xa_air_opt_loop_def_args(r, cx);
    const auto w = [&]() -> AlVal {
      if (al_is_int(d) &&
        (d >= int64_t{-131071}) &&
        (d <= int64_t{131071}) &&
        al_equal(xa_air_opt_loop_def_op(r, cx), "l.sar") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, as)), int64_t{3})) {
        return xa_air_opt_bw_lin(al_nth(int64_t{0}, as), cx, al_fx_mul(d, int64_t{8}), int64_t{0});
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(w)) &&
      (!al_is_null(al_head(w))) &&
      (al_tail(w) >= int64_t{-1048576}) &&
      (al_tail(w) <= int64_t{1048576})) {
      return al_list(al_sym("s"), al_head(w), al_tail(w));
    } else {
      return al_list(al_sym("p"), al_head(l), al_tail(l));
    }
  }
}

/// Bounds-check site of block `b`: its `br` tests `(l.ult A L)` defined in `b`, with a cold false arm and a non-cold
/// true arm, L a bound of xa-air-opt-bw-bound and A an index of xa-air-opt-bw-form. Returns
/// (b cname t-ref f-ref V lk form root k lname) or nil.
[[nodiscard]] AlVal xa_air_opt_bw_site(int64_t b, auto cx) {
  const auto tm = xa_air_blk_term(xa_air_opt_bw_blk(b, cx));
  const auto as = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  const auto ok = al_and(
    (!al_is_null(tm)),
    [&]() -> AlVal {
      return al_and(
        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br"),
        [&]() -> AlVal {
          return al_and(
            (xa_list_len(as) == int64_t{3}),
            [&]() -> AlVal {
              return al_and(
                xa_air_opt_licm_var_p(al_nth(int64_t{0}, as)),
                [&]() -> AlVal {
                  return al_and(
                    al_is_int(xa_air_opt_bw_rid(al_nth(int64_t{1}, as), cx)),
                    [&]() -> AlVal {
                      return al_and(
                        xa_air_opt_bw_cold_p(xa_air_opt_bw_rid(al_nth(int64_t{2}, as), cx), cx),
                        [&]() -> AlVal {
                          return ((!(al_truthy(xa_air_opt_bw_cold_p(xa_air_opt_bw_rid(al_nth(int64_t{1}, as), cx), cx)))) &&
                            al_equal(xa_air_opt_loop_dblk(al_nth(int64_t{1}, al_nth(int64_t{0}, as)), cx), b) &&
                            al_equal(xa_air_opt_loop_def_op(al_nth(int64_t{0}, as), cx), "l.ult"));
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
  const auto ca = al_if(al_truthy(ok), [&]() { return xa_air_opt_loop_def_args(al_nth(int64_t{0}, as), cx); }, [&]() { return nullptr; });
  const auto bd = [&]() -> AlVal {
    if ((xa_list_len(ca) == int64_t{2}) &&
      al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{1}, ca)))) {
      return xa_air_opt_bw_bound(al_nth(int64_t{1}, ca), b, cx);
    } else {
      return nullptr;
    }
  }();
  const auto fm = al_if(al_is_null(bd), [&]() { return nullptr; }, [&]() { return xa_air_opt_bw_form(al_nth(int64_t{0}, ca), al_tail(bd), cx); });
  if (al_is_null(fm)) {
    return nullptr;
  } else {
    return al_list(
      b,
      al_nth(int64_t{1}, al_nth(int64_t{0}, as)),
      al_nth(int64_t{1}, as),
      al_nth(int64_t{2}, as),
      al_head(bd),
      al_tail(bd),
      al_nth(int64_t{0}, fm),
      al_nth(int64_t{1}, fm),
      al_nth(int64_t{2}, fm),
      al_nth(int64_t{1}, al_nth(int64_t{1}, ca))
    );
  }
}

/// Group key of site `s`: the members of one group share the vector, the bound shape, the index form and the root.
/// Every part is length-prefixed (xa-air-opt-bw-kpart), so distinct parts never spell one key whatever the names hold.
[[nodiscard]] AlVal xa_air_opt_bw_key(auto s) {
  return al_cat(xa_air_opt_bw_kpart(al_nth(int64_t{4}, s)), xa_air_opt_bw_kpart(al_str(al_nth(int64_t{5}, s))), xa_air_opt_bw_kpart(al_str(al_nth(int64_t{6}, s))), xa_air_opt_bw_kroot(al_nth(int64_t{7}, s)));
}

/// Sign key of site `s`: one per root over the byte offsets of a tagged root ('t, 's) or the element offsets of a raw
/// root ('p); nil for a constant index, which needs no lower bound.
[[nodiscard]] AlVal xa_air_opt_bw_skey(auto s) {
  if (al_eq(al_nth(int64_t{6}, s), true) || al_eq(al_nth(int64_t{6}, s), al_sym("s"))) {
    return al_cat("B", xa_air_opt_bw_kroot(al_nth(int64_t{7}, s)));
  } else if (al_eq(al_nth(int64_t{6}, s), al_sym("p"))) {
    return al_cat("E", xa_air_opt_bw_kroot(al_nth(int64_t{7}, s)));
  } else {
    return nullptr;
  }
}

/// String `x` as a key part: its length, a colon, then `x`, so a concatenation of parts parses back uniquely.
[[nodiscard]] AlVal xa_air_opt_bw_kpart(auto x) {
  return al_cat(al_str(al_len(x)), ":", x);
}

/// Index root `r` as a key part: `C` for none (a constant index), `V` and the part of an SSA name, `B` and the part of
/// the value of a `(bits x)` root.
[[nodiscard]] AlVal xa_air_opt_bw_kroot(auto r) {
  if (al_is_null(r)) {
    return "C";
  } else if (al_is_str(r)) {
    return al_cat("V", xa_air_opt_bw_kpart(r));
  } else {
    return al_cat("B", xa_air_opt_bw_kpart(al_str(al_nth(int64_t{1}, r))));
  }
}

/// True when every block of `ps` is one of the block ids `ok` or is cold.
[[nodiscard]] AlVal xa_air_opt_bw_cold_preds_p(auto ps, auto ok, auto cx) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_truthy(xa_air_opt_int_in_list_p(al_head(ps), ok)) ||
    al_truthy(xa_air_opt_bw_cold_p(al_head(ps), cx))) {
    return xa_air_opt_bw_cold_preds_p(al_tail(ps), ok, cx);
  } else {
    return nullptr;
  }
}

/// Target block id of block `b`'s terminator when it is a plain `jump`, else nil.
[[nodiscard]] AlVal xa_air_opt_bw_jump_to(int64_t b, auto cx) {
  const auto tm = xa_air_blk_term(xa_air_opt_bw_blk(b, cx));
  const auto as = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  if ((!al_is_null(tm)) &&
    al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "jump") &&
    (xa_list_len(as) == int64_t{1})) {
    return xa_air_opt_bw_rid(al_nth(int64_t{0}, as), cx);
  } else {
    return nullptr;
  }
}

/// True when block `b` carries no attribute.
[[nodiscard]] AlVal xa_air_opt_bw_bare_p(int64_t b, auto cx) {
  return al_is_null(xa_air_blk_attrs(xa_air_opt_bw_blk(b, cx)));
}

/// Join of the two non-cold arms `x`, `y` of the branch ending block `b`: a diamond whose arms, each entered only from
/// `b`, jump to one block J, or a triangle whose arm entered only from `b` jumps to the other arm J. J is neither `b`
/// nor `h`, has no attribute and no non-cold predecessor but the diamond's. Nil otherwise.
[[nodiscard]] AlVal xa_air_opt_bw_join(int64_t b, int64_t x, int64_t y, int64_t h, auto cx) {
  const auto jx = xa_air_opt_bw_jump_to(x, cx);
  const auto jy = xa_air_opt_bw_jump_to(y, cx);
  const auto sx = al_and(
    al_equal(al_get(al_at_c<3>(cx), x), al_list(b)),
    [&]() -> AlVal {
      return xa_air_opt_bw_bare_p(x, cx);
    }
  );
  const auto sy = al_and(
    al_equal(al_get(al_at_c<3>(cx), y), al_list(b)),
    [&]() -> AlVal {
      return xa_air_opt_bw_bare_p(y, cx);
    }
  );
  const auto jp = [&]() -> AlVal {
    if (al_truthy(sx) && al_truthy(sy) && al_is_int(jx) && al_equal(jx, jy)) {
      return al_cons(jx, al_list(x, y));
    } else if (al_truthy(sx) && al_equal(jx, y)) {
      return al_cons(y, al_list(b, x));
    } else if (al_truthy(sy) && al_equal(jy, x)) {
      return al_cons(x, al_list(b, y));
    } else {
      return nullptr;
    }
  }();
  if ((!al_is_null(jp)) &&
    (!(al_head(jp) == b)) &&
    (!(al_head(jp) == h)) &&
    al_truthy(xa_air_opt_bw_bare_p(al_head(jp), cx)) &&
    al_truthy(xa_air_opt_bw_cold_preds_p(al_get(al_at_c<3>(cx), al_head(jp)), al_tail(jp), cx))) {
    return al_head(jp);
  } else {
    return nullptr;
  }
}

/// Next hot-spine block after block `b` (never the head `h`): its sole non-cold successor (a jump target, or the
/// non-cold arm of a branch whose other arm is cold) when that block has no attributes and every other predecessor is
/// cold, or the join of a two-armed diamond or triangle (xa-air-opt-bw-join). Nil otherwise.
[[nodiscard]] AlVal xa_air_opt_bw_next(int64_t b, int64_t h, auto cx) {
  const auto tm = xa_air_blk_term(xa_air_opt_bw_blk(b, cx));
  const auto op = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_term_op(tm)); });
  const auto as = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  const auto x = al_if((al_equal(op, "br") && (xa_list_len(as) == int64_t{3})), [&]() { return xa_air_opt_bw_rid(al_nth(int64_t{1}, as), cx); }, [&]() { return nullptr; });
  const auto y = al_if((al_equal(op, "br") && (xa_list_len(as) == int64_t{3})), [&]() { return xa_air_opt_bw_rid(al_nth(int64_t{2}, as), cx); }, [&]() { return nullptr; });
  const auto cx1 = xa_air_opt_bw_cold_p(x, cx);
  const auto cy = xa_air_opt_bw_cold_p(y, cx);
  const auto r = [&]() -> AlVal {
    if (al_equal(op, "jump") && (xa_list_len(as) == int64_t{1})) {
      return xa_air_opt_bw_rid(al_nth(int64_t{0}, as), cx);
    } else if (al_is_null(x) || al_is_null(y) || (x == y)) {
      return nullptr;
    } else if (al_truthy(cy) && (!al_truthy(cx1))) {
      return x;
    } else if (al_truthy(cx1) && (!al_truthy(cy))) {
      return y;
    } else {
      return nullptr;
    }
  }();
  if (al_is_int(r) &&
    (!(r == b)) &&
    (!(r == h)) &&
    al_truthy(xa_air_opt_bw_bare_p(r, cx)) &&
    al_truthy(xa_air_opt_bw_cold_preds_p(al_get(al_at_c<3>(cx), r), al_list(b), cx))) {
    return r;
  } else if (al_is_null(r) &&
    al_is_int(x) &&
    al_is_int(y) &&
    (!(x == y)) &&
    (!al_truthy(cx1)) &&
    (!al_truthy(cy))) {
    return xa_air_opt_bw_join(b, x, y, h, cx);
  } else {
    return nullptr;
  }
}

/// Blocks of the hot spine from block `b` below head `h`, in order, within `nlim` blocks and `ilim` instructions.
[[nodiscard]] AlVal xa_air_opt_bw_spine(int64_t b, int64_t h, auto cx, int64_t nlim, int64_t ilim, auto acc) {
  const auto nx = al_if(((nlim <= int64_t{1}) || (ilim <= int64_t{0})), [&]() { return nullptr; }, [&]() { return xa_air_opt_bw_next(b, h, cx); });
  if (al_is_null(nx)) {
    return al_reverse(al_cons(b, acc));
  } else {
    return xa_air_opt_bw_spine(
      nx,
      h,
      cx,
      al_fx_sub(nlim, int64_t{1}),
      al_fx_sub(ilim, al_len(xa_air_blk_insts(xa_air_opt_bw_blk(nx, cx)))),
      al_cons(b, acc)
    );
  }
}

/// Sites of the spine blocks `bs`, in order.
[[nodiscard]] AlVal xa_air_opt_bw_sites(auto bs, auto cx, auto acc) {
  if (al_is_null(bs)) {
    return al_reverse(acc);
  } else {
    const auto s = xa_air_opt_bw_site(al_head(bs), cx);
    return xa_air_opt_bw_sites(
      al_tail(bs),
      cx,
      al_if(al_is_null(s), [&]() { return acc; }, [&]() { return al_cons(s, acc); })
    );
  }
}

/// True when SSA value `vn` is available at the end of block `h`: defined in a block that dominates `h`.
[[nodiscard]] AlVal xa_air_opt_bw_avail_p(auto vn, int64_t h, auto cx) {
  const auto d = al_if(al_is_str(vn), [&]() { return xa_air_opt_loop_dblk(vn, cx); }, [&]() { return nullptr; });
  return al_and(al_is_int(d), [&]() -> AlVal { return xa_air_v_dom_p(d, h, al_at_c<5>(cx)); });
}

/// True when index root `r` (an SSA name or `(bits x)`) is available at the end of block `h`.
[[nodiscard]] AlVal xa_air_opt_bw_root_avail_p(auto r, int64_t h, auto cx) {
  return xa_air_opt_bw_avail_p(
    al_if(al_is_pair(r), [&]() { return al_nth(int64_t{1}, r); }, [&]() { return r; }),
    h,
    cx
  );
}

/// True when a guard at the end of head block `h` can evaluate member site `s`: its root is available there (or it
/// has none), and so is its bound, or else its vector/string, proven there too, whose count the guard then reads.
[[nodiscard]] AlVal xa_air_opt_bw_elig_p(auto s, int64_t h, auto cx) {
  return al_and(
    al_or(
      al_is_null(al_nth(int64_t{7}, s)),
      [&]() -> AlVal {
        return xa_air_opt_bw_root_avail_p(al_nth(int64_t{7}, s), h, cx);
      }
    ),
    [&]() -> AlVal {
      return al_and(
        al_or(
          (!(al_is_int(al_nth(int64_t{5}, s)))),
          [&]() -> AlVal {
            return xa_air_opt_bw_ule_dom_p(
              al_nth(int64_t{4}, s),
              al_nth(int64_t{5}, s),
              h,
              cx,
              int64_t{16}
            );
          }
        ),
        [&]() -> AlVal {
          return al_or(
            xa_air_opt_bw_avail_p(al_nth(int64_t{9}, s), h, cx),
            [&]() -> AlVal {
              return al_and(
                xa_air_opt_bw_avail_p(al_nth(int64_t{4}, s), h, cx),
                [&]() -> AlVal {
                  return al_if((al_eq(al_nth(int64_t{5}, s), al_sym("rs")) || al_eq(al_nth(int64_t{5}, s), al_sym("ts"))), [&]() { return xa_air_opt_bw_str_p(al_nth(int64_t{4}, s), cx); }, [&]() { return xa_air_opt_bw_vec_p(al_nth(int64_t{4}, s), h, cx); });
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Groups of the eligible sites `ss` as `(key . members)` in first-seen key order, members in spine order.
[[nodiscard]] AlVal xa_air_opt_bw_groups(auto ss, int64_t h, auto cx, auto gm, auto keys) {
  if (al_is_null(ss)) {
    return xa_air_opt_bw_group_list(al_reverse(keys), gm, nullptr);
  } else if (!((al_head(al_head(ss)) == h) || al_truthy(xa_air_opt_bw_elig_p(al_head(ss), h, cx)))) {
    return xa_air_opt_bw_groups(al_tail(ss), h, cx, gm, keys);
  } else {
    const auto k = xa_air_opt_bw_key(al_head(ss));
    const auto old = al_get(gm, k);
    return xa_air_opt_bw_groups(
      al_tail(ss),
      h,
      cx,
      al_put(gm, k, al_cons(al_head(ss), al_if(al_is_null(old), [&]() { return nullptr; }, [&]() { return old; }))),
      al_if(al_is_null(old), [&]() { return al_cons(k, keys); }, [&]() { return keys; })
    );
  }
}

/// `(key . members)` pairs of the grouped sites, members back in spine order.
[[nodiscard]] AlVal xa_air_opt_bw_group_list(auto keys, auto gm, auto acc) {
  if (al_is_null(keys)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_bw_group_list(
      al_tail(keys),
      gm,
      al_cons(al_cons(al_head(keys), al_reverse(al_get(gm, al_head(keys)))), acc)
    );
  }
}

/// Member of `ss` with the greatest offset (the first such), or `best`.
[[nodiscard]] AlVal xa_air_opt_bw_top(auto ss, auto best) {
  if (al_is_null(ss)) {
    return best;
  } else if (al_is_null(best) || (al_nth(int64_t{8}, al_head(ss)) > al_nth(int64_t{8}, best))) {
    return xa_air_opt_bw_top(al_tail(ss), al_head(ss));
  } else {
    return xa_air_opt_bw_top(al_tail(ss), best);
  }
}

/// `(hi top-site)` conditions of the groups `gs`, skipping a group whose top member is the head check itself.
[[nodiscard]] AlVal xa_air_opt_bw_hconds(auto gs, auto hs, auto acc) {
  if (al_is_null(gs)) {
    return acc;
  } else {
    const auto top = xa_air_opt_bw_top(al_tail(al_head(gs)), nullptr);
    return xa_air_opt_bw_hconds(
      al_tail(gs),
      hs,
      [&]() -> AlVal {
        if (al_is_null(top) ||
          ((al_head(top) == al_head(hs)) && al_equal(al_nth(int64_t{8}, top), al_nth(int64_t{8}, hs)))) {
          return acc;
        } else {
          return al_cons(al_list(al_sym("hi"), top), acc);
        }
      }()
    );
  }
}

/// Map sign key -> `(least-offset site . greatest offset)` over the members of groups `gs`, keys listed in `ord`.
[[nodiscard]] AlVal xa_air_opt_bw_smap(auto ss, auto sm, auto ord) {
  if (al_is_null(ss)) {
    return al_cons(sm, ord);
  } else {
    const auto s = al_head(ss);
    const auto sk = xa_air_opt_bw_skey(s);
    const auto old = al_if(al_is_null(sk), [&]() { return nullptr; }, [&]() { return al_get(sm, sk); });
    if (al_is_null(sk)) {
      return xa_air_opt_bw_smap(al_tail(ss), sm, ord);
    } else if (al_is_null(old)) {
      return xa_air_opt_bw_smap(
        al_tail(ss),
        al_put(sm, sk, al_cons(s, al_nth(int64_t{8}, s))),
        al_cons(sk, ord)
      );
    } else {
      return xa_air_opt_bw_smap(
        al_tail(ss),
        al_put(sm, sk, al_cons(al_if((al_nth(int64_t{8}, s) < al_nth(int64_t{8}, al_head(old))), [&]() { return s; }, [&]() { return al_head(old); }), al_if((al_nth(int64_t{8}, s) > al_tail(old)), [&]() { return al_nth(int64_t{8}, s); }, [&]() { return al_tail(old); }))),
        ord
      );
    }
  }
}

/// Members of groups `gs`, concatenated.
[[nodiscard]] AlVal xa_air_opt_bw_members(auto gs, auto acc) {
  if (al_is_null(gs)) {
    return acc;
  } else {
    return xa_air_opt_bw_members(al_tail(gs), xa_append_fast(al_tail(al_head(gs)), acc));
  }
}

/// `(sign site)` conditions for the sign keys `ks` of map `sm`, skipping a key the head check covers (same key, offset
/// no greater than the least) or the root's range facts prove non-negative over the key's offsets.
[[nodiscard]] AlVal xa_air_opt_bw_sconds(auto ks, auto sm, auto hs, auto cx, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto e = al_get(sm, al_head(ks));
    const auto s = al_head(e);
    const auto hk = xa_air_opt_bw_skey(hs);
    const auto cov = al_or(
      (al_equal(hk, al_head(ks)) && (al_nth(int64_t{8}, hs) <= al_nth(int64_t{8}, s))),
      [&]() -> AlVal {
        return xa_air_opt_bw_nonneg_p(al_nth(int64_t{7}, s), al_nth(int64_t{8}, s), al_tail(e), cx);
      }
    );
    return xa_air_opt_bw_sconds(
      al_tail(ks),
      sm,
      hs,
      cx,
      al_if(al_truthy(cov), [&]() { return acc; }, [&]() { return al_cons(al_list(al_sym("sign"), s), acc); })
    );
  }
}

/// Guard conditions of the groups `gs` under head site `hs`: one compare each on the hot path.
[[nodiscard]] AlVal xa_air_opt_bw_conds(auto gs, auto hs, auto cx) {
  const auto sm = xa_air_opt_bw_smap(xa_air_opt_bw_members(gs, nullptr), AlMap{}, nullptr);
  return al_reverse(xa_air_opt_bw_sconds(
    al_reverse(al_tail(sm)),
    al_head(sm),
    hs,
    cx,
    xa_air_opt_bw_hconds(gs, hs, nullptr)
  ));
}

/// Hot-path compares saved by guarding the groups `gs`: their members, less the head check that stays, less the guard.
[[nodiscard]] AlVal xa_air_opt_bw_gain(auto gs, auto hs, auto cx) {
  return ((xa_list_len(xa_air_opt_bw_members(gs, nullptr)) - int64_t{1}) - xa_list_len(xa_air_opt_bw_conds(gs, hs, cx)));
}

/// Groups to guard: the head group, then each later group in spine order that raises the gain without a sign test of
/// another root (xa-air-opt-bw-foreign-sign-p).
[[nodiscard]] AlVal xa_air_opt_bw_pick(auto gs, auto inc, auto hs, auto cx) {
  if (al_is_null(gs)) {
    return al_reverse(inc);
  } else {
    const auto with = xa_append_fast(inc, al_list(al_head(gs)));
    return xa_air_opt_bw_pick(
      al_tail(gs),
      [&]() -> AlVal {
        if ((xa_air_opt_bw_gain(with, hs, cx) > xa_air_opt_bw_gain(inc, hs, cx)) &&
          (!(al_truthy(xa_air_opt_bw_foreign_sign_p(xa_air_opt_bw_conds(with, hs, cx), xa_air_opt_bw_skey(hs)))))) {
          return with;
        } else {
          return inc;
        }
      }(),
      hs,
      cx
    );
  }
}

/// True when the conditions `cs` test the sign of a root other than the head's (sign key `hk`). Negative indices are
/// legitimate (a typed read wraps them, and code reads lane -1 of an unused slot), so such a test can fail on the hot
/// path every time, running the guard and then the whole original region; the head's own root reaches the region
/// only after its check has proven it non-negative, so only offsets below the head's can fail there.
[[nodiscard]] AlVal xa_air_opt_bw_foreign_sign_p(auto cs, auto hk) {
  if (al_is_null(cs)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(cs)), al_sym("sign")) &&
    (!(al_equal(xa_air_opt_bw_skey(al_nth(int64_t{1}, al_head(cs))), hk)))) {
    return true;
  } else {
    return xa_air_opt_bw_foreign_sign_p(al_tail(cs), hk);
  }
}

/// `(lo . hi)` of a `(range LO HI)` fact in `fs`, or nil.
[[nodiscard]] AlVal xa_air_opt_bw_range_fact(auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "range") &&
    (xa_list_len(al_head(fs)) == int64_t{3}) &&
    al_is_int(al_nth(int64_t{1}, al_head(fs))) &&
    al_is_int(al_nth(int64_t{2}, al_head(fs)))) {
    return al_cons(al_nth(int64_t{1}, al_head(fs)), al_nth(int64_t{2}, al_head(fs)));
  } else {
    return xa_air_opt_bw_range_fact(al_tail(fs));
  }
}

/// `(lo . hi)` when both lie within +-2^62, else nil.
[[nodiscard]] AlVal xa_air_opt_bw_rok(auto lo, auto hi) {
  if (al_is_int(lo) &&
    al_is_int(hi) &&
    (lo <= hi) &&
    (lo >= int64_t{-4611686018427387904LL}) &&
    (hi <= int64_t{4611686018427387904LL})) {
    return al_cons(lo, hi);
  } else {
    return nullptr;
  }
}

/// Exact interval `(lo . hi)` of integer operand `a`: constants; the `l.val.bits` of a fixnum with a `(range LO HI)`
/// fact (eight times its range) or an `i64` with one; `l.add`, and `l.shl`/`l.mul`/`l.sar` of a non-negative interval
/// by a small constant. Nil when unbounded or beyond +-2^62.
[[nodiscard]] AlVal xa_air_opt_bw_rng(auto a, auto cx, int64_t d) {
  const auto c = xa_air_opt_loop_imm(a);
  if (!al_is_null(c)) {
    return xa_air_opt_bw_rok(c, c);
  } else if ((!al_truthy(xa_air_opt_licm_var_p(a))) || (d > int64_t{6})) {
    return nullptr;
  } else {
    const auto op = xa_air_opt_loop_def_op(a, cx);
    const auto as = xa_air_opt_loop_def_args(a, cx);
    const auto fs = xa_air_opt_licm_facts_of(al_nth(int64_t{1}, a), al_at_c<2>(cx));
    if (al_equal(op, "l.val.bits") &&
      (xa_list_len(as) == int64_t{1}) &&
      al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, as)))) {
      return xa_air_opt_bw_bits_rng(al_nth(int64_t{1}, al_nth(int64_t{0}, as)), cx);
    } else if (!al_is_null(xa_air_opt_bw_range_fact(fs))) {
      if (al_equal(xa_air_opt_licm_type_of(al_nth(int64_t{1}, a), al_at_c<2>(cx)), "i64")) {
        const auto r = xa_air_opt_bw_range_fact(fs);
        return xa_air_opt_bw_rok(al_head(r), al_tail(r));
      } else {
        return nullptr;
      }
    } else if (xa_list_len(as) == int64_t{2}) {
      return xa_air_opt_bw_rng2(op, al_nth(int64_t{0}, as), al_nth(int64_t{1}, as), cx, d);
    } else {
      return nullptr;
    }
  }
}

/// Interval of the raw word of fixnum value `x`: eight times its `(range LO HI)` fact, or nil.
[[nodiscard]] AlVal xa_air_opt_bw_bits_rng(auto x, auto cx) {
  const auto vf = xa_air_opt_licm_facts_of(x, al_at_c<2>(cx));
  const auto r = al_if(al_truthy(xa_air_opt_licm_tag_p(vf, "fix")), [&]() { return xa_air_opt_bw_range_fact(vf); }, [&]() { return nullptr; });
  if (al_is_null(r)) {
    return nullptr;
  } else {
    return xa_air_opt_bw_rok((int64_t{8} * al_head(r)), (int64_t{8} * al_tail(r)));
  }
}

/// Binary step of xa-air-opt-bw-rng.
[[nodiscard]] AlVal xa_air_opt_bw_rng2(auto op, auto x, auto y, auto cx, int64_t d) {
  const auto rx = xa_air_opt_bw_rng(x, cx, al_fx_add(d, int64_t{1}));
  const auto c = xa_air_opt_loop_imm(y);
  const auto ry = al_if(al_is_null(rx), [&]() { return nullptr; }, [&]() { return xa_air_opt_bw_rng(y, cx, al_fx_add(d, int64_t{1})); });
  if (al_is_null(rx) || al_is_null(ry)) {
    return nullptr;
  } else if (al_equal(op, "l.add")) {
    return xa_air_opt_bw_rok((al_head(rx) + al_head(ry)), (al_tail(rx) + al_tail(ry)));
  } else if (al_is_null(c) || (al_head(rx) < int64_t{0}) || (c < int64_t{0})) {
    return nullptr;
  } else if (al_equal(op, "l.shl") && (c <= int64_t{16})) {
    return xa_air_opt_bw_rok(
      (al_head(rx) * xa_air_opt_kb_pow2(c)),
      (al_tail(rx) * xa_air_opt_kb_pow2(c))
    );
  } else if (al_equal(op, "l.mul") && (c < int64_t{1048576})) {
    return xa_air_opt_bw_rok((al_head(rx) * c), (al_tail(rx) * c));
  } else if (al_equal(op, "l.sar") && (c < int64_t{63})) {
    return xa_air_opt_bw_rok(xa_air_opt_kb_sar(al_head(rx), c), xa_air_opt_kb_sar(al_tail(rx), c));
  } else {
    return nullptr;
  }
}

/// True when the range facts prove `root + kmin >= 0` with `root + kmax` below 2^62, so no offset of the key wraps.
[[nodiscard]] AlVal xa_air_opt_bw_nonneg_p(auto root, auto kmin, auto kmax, auto cx) {
  const auto r = [&]() -> AlVal {
    if (al_is_str(root)) {
      return xa_air_opt_bw_rng(al_list(al_sym("var"), root), cx, int64_t{0});
    } else if (al_is_pair(root)) {
      return xa_air_opt_bw_bits_rng(al_nth(int64_t{1}, root), cx);
    } else {
      return nullptr;
    }
  }();
  return ((!al_is_null(r)) &&
    ((al_head(r) + kmin) >= int64_t{0}) &&
    ((al_tail(r) + kmax) < int64_t{4611686018427387904LL}));
}

/// Successor block ids of block `b`.
[[nodiscard]] AlVal xa_air_opt_bw_succs(int64_t b, auto cx) {
  return xa_air_opt_blk_succs(xa_air_opt_bw_blk(b, cx), al_at_c<1>(cx));
}

/// Blocks reached from work list `wl` without passing merge block `m`: `(rset . xset)`, rset holding the blocks with
/// successors and xset the successor-free ones. Nil when the walk meets head `h` or exceeds 320 blocks.
[[nodiscard]] AlVal xa_air_opt_bw_walk(auto wl, int64_t h, int64_t m, auto cx, auto rset, auto xset, int64_t n) {
  if (al_is_null(wl)) {
    return al_cons(rset, xset);
  } else if (n > int64_t{320}) {
    return nullptr;
  } else if ((al_head(wl) == m) || al_has(rset, al_head(wl)) || al_has(xset, al_head(wl))) {
    return xa_air_opt_bw_walk(al_tail(wl), h, m, cx, rset, xset, n);
  } else if (al_head(wl) == h) {
    return nullptr;
  } else {
    const auto ss = xa_air_opt_bw_succs(al_head(wl), cx);
    if (al_is_null(ss)) {
      return xa_air_opt_bw_walk(
        al_tail(wl),
        h,
        m,
        cx,
        rset,
        al_put(xset, al_head(wl), true),
        al_fx_add(n, int64_t{1})
      );
    } else {
      return xa_air_opt_bw_walk(
        xa_append_fast(ss, al_tail(wl)),
        h,
        m,
        cx,
        al_put(rset, al_head(wl), true),
        xset,
        al_fx_add(n, int64_t{1})
      );
    }
  }
}

/// True when every block of `ps` is in `rset`.
[[nodiscard]] AlVal xa_air_opt_bw_preds_in_p(auto ps, auto rset) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_has(rset, al_head(ps))) {
    return xa_air_opt_bw_preds_in_p(al_tail(ps), rset);
  } else {
    return nullptr;
  }
}

/// Splits the successor-free blocks `xs`: one that reads a value the region defines (`dm`) joins the region when only
/// region blocks precede it, one that reads none stays a shared exit. `(rset . shared)`, or nil when a block that
/// reads a region value has another predecessor.
[[nodiscard]] AlVal xa_air_opt_bw_absorb(auto xs, auto cx, auto rset, auto dm, auto shared) {
  if (al_is_null(xs)) {
    return al_cons(rset, shared);
  } else if (al_is_null(xa_air_opt_bw_blk_uses(xa_air_opt_bw_blk(al_head(xs), cx), dm))) {
    return xa_air_opt_bw_absorb(al_tail(xs), cx, rset, dm, al_cons(al_head(xs), shared));
  } else if (al_truthy(xa_air_opt_bw_preds_in_p(al_get(al_at_c<3>(cx), al_head(xs)), rset))) {
    return xa_air_opt_bw_absorb(al_tail(xs), cx, al_put(rset, al_head(xs), true), dm, shared);
  } else {
    return nullptr;
  }
}

/// True when instruction vector `insts` from `i` holds no catch, case or arena instruction.
[[nodiscard]] AlVal xa_air_opt_bw_plain_insts_p(std::vector<AlVal> insts, int64_t i) {
  if (i >= al_len(insts)) {
    return true;
  } else {
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)));
    if (al_equal(op, "h.case") ||
      al_string_eq_at(op, int64_t{0}, "h.catch") ||
      al_string_eq_at(op, int64_t{0}, "h.arena")) {
      return nullptr;
    } else {
      return xa_air_opt_bw_plain_insts_p(insts, al_fx_add(i, int64_t{1}));
    }
  }
}

/// True when attribute list `as` holds only `cold`.
[[nodiscard]] AlVal xa_air_opt_bw_cold_only_p(auto as) {
  if (al_is_null(as)) {
    return true;
  } else if (al_equal(al_str(al_head(as)), "cold")) {
    return xa_air_opt_bw_cold_only_p(al_tail(as));
  } else {
    return nullptr;
  }
}

/// True when each region block of `bs` has no attribute but `cold`, does not end in a `switch` and holds no catch,
/// case or arena instruction.
[[nodiscard]] AlVal xa_air_opt_bw_region_ok_p(auto bs, auto cx) {
  if (al_is_null(bs)) {
    return true;
  } else {
    const auto blk = xa_air_opt_bw_blk(al_head(bs), cx);
    const auto tm = xa_air_blk_term(blk);
    return al_and(
      xa_air_opt_bw_cold_only_p(xa_air_blk_attrs(blk)),
      [&]() -> AlVal {
        return al_and(
          (!((!al_is_null(tm)) && al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "switch"))),
          [&]() -> AlVal {
            return al_and(
              xa_air_opt_bw_plain_insts_p(xa_air_blk_insts(blk), int64_t{0}),
              [&]() -> AlVal {
                return xa_air_opt_bw_region_ok_p(al_tail(bs), cx);
              }
            );
          }
        );
      }
    );
  }
}

/// True when no block of `rset` dominates block `b` (walking its immediate dominators up to the entry).
[[nodiscard]] AlVal xa_air_opt_bw_idoms_clear_p(int64_t b, auto rset, auto idom, int64_t n) {
  const auto p = al_get(idom, b);
  if ((n <= int64_t{0}) || al_is_null(p) || (p == b)) {
    return (n > int64_t{0});
  } else if (al_has(rset, p)) {
    return nullptr;
  } else {
    return xa_air_opt_bw_idoms_clear_p(p, rset, idom, al_fx_sub(n, int64_t{1}));
  }
}

/// Blocks reachable from work list `wl` without entering head `h` or a block of `rset`, as `(seen . zset)` (maps to
/// t), zset holding the region blocks the walk reached; nil when more than `n` would have to be visited.
[[nodiscard]] AlVal xa_air_opt_bw_after(auto wl, int64_t h, auto cx, auto rset, auto seen, auto zset, int64_t n) {
  if (al_is_null(wl)) {
    return al_cons(seen, zset);
  } else if (n <= int64_t{0}) {
    return nullptr;
  } else if ((al_head(wl) == h) || al_has(seen, al_head(wl)) || al_has(zset, al_head(wl))) {
    return xa_air_opt_bw_after(al_tail(wl), h, cx, rset, seen, zset, n);
  } else if (al_has(rset, al_head(wl))) {
    return xa_air_opt_bw_after(al_tail(wl), h, cx, rset, seen, al_put(zset, al_head(wl), true), n);
  } else {
    return xa_air_opt_bw_after(
      xa_append_fast(xa_air_opt_bw_succs(al_head(wl), cx), al_tail(wl)),
      h,
      cx,
      rset,
      al_put(seen, al_head(wl), true),
      zset,
      al_fx_sub(n, int64_t{1})
    );
  }
}

/// Map of every SSA name the blocks `bs` define (parameters and instruction results) to t, built in-place via `!map`.
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_air_opt_bw_defs(auto bs, auto cx, AlMap acc) {
  if (al_is_null(bs)) {
    return acc;
  } else {
    const auto blk = xa_air_opt_bw_blk(al_head(bs), cx);
    return xa_air_opt_bw_defs(
      al_tail(bs),
      cx,
      xa_air_opt_bw_def_insts(
        xa_air_blk_insts(blk),
        int64_t{0},
        xa_air_opt_bw_put_names(xa_air_blk_params(blk), acc)
      )
    );
  }
}

/// `acc` with the names of the `(name type ...)` entries `ds` mapped to t.
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_air_opt_bw_put_names(auto ds, AlMap acc) {
  if (al_is_null(ds)) {
    return acc;
  } else {
    return xa_air_opt_bw_put_names(al_tail(ds), al_put(acc, al_head(al_head(ds)), true));
  }
}

/// `acc` with the destinations of instructions `insts` from `i` mapped to t.
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_air_opt_bw_def_insts(std::vector<AlVal> insts, int64_t i, AlMap acc) {
  if (i >= al_len(insts)) {
    return acc;
  } else {
    return xa_air_opt_bw_def_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      xa_air_opt_bw_put_names(xa_air_inst_dsts(al_vec_ref(insts, i)), acc)
    );
  }
}

/// `acc` (a list) extended with the names of `dm` that operand `o` mentions, through block arguments, switch arms and
/// `len-of` fact operands.
[[nodiscard]] AlVal xa_air_opt_bw_op_uses(auto o, auto dm, auto acc) {
  if (!al_is_pair(o)) {
    return acc;
  } else if (al_eq(al_head(o), al_sym("var"))) {
    if (al_has(dm, al_nth(int64_t{1}, o))) {
      return al_cons(al_nth(int64_t{1}, o), acc);
    } else {
      return acc;
    }
  } else if (al_eq(al_head(o), al_sym("blk-ref"))) {
    return xa_air_opt_bw_ops_uses(al_nth(int64_t{2}, o), dm, acc);
  } else if (al_eq(al_head(o), al_sym("sw-arm"))) {
    return xa_air_opt_bw_op_uses(al_nth(int64_t{2}, o), dm, acc);
  } else if (al_eq(al_head(o), al_sym("imm-fact"))) {
    return xa_air_opt_bw_fact_uses(al_tail(o), dm, acc);
  } else {
    return acc;
  }
}

/// xa-air-opt-bw-op-uses over the operand list `os`.
[[nodiscard]] AlVal xa_air_opt_bw_ops_uses(auto os, auto dm, auto acc) {
  if (!al_is_pair(os)) {
    return acc;
  } else {
    return xa_air_opt_bw_ops_uses(al_tail(os), dm, xa_air_opt_bw_op_uses(al_head(os), dm, acc));
  }
}

/// `acc` extended with the names of `dm` that `len-of` facts in `fs` mention.
[[nodiscard]] AlVal xa_air_opt_bw_fact_uses(auto fs, auto dm, auto acc) {
  if (!al_is_pair(fs)) {
    return acc;
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "len-of") &&
    al_is_pair(al_tail(al_head(fs))) &&
    al_has(dm, al_nth(int64_t{1}, al_head(fs)))) {
    return xa_air_opt_bw_fact_uses(al_tail(fs), dm, al_cons(al_nth(int64_t{1}, al_head(fs)), acc));
  } else {
    return xa_air_opt_bw_fact_uses(al_tail(fs), dm, acc);
  }
}

/// `acc` extended with the names of `dm` that instructions `insts` from `i` read (operands and `len-of` facts).
[[nodiscard]] AlVal xa_air_opt_bw_insts_uses(std::vector<AlVal> insts, int64_t i, auto dm, auto acc) {
  if (i >= al_len(insts)) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    return xa_air_opt_bw_insts_uses(
      insts,
      al_fx_add(i, int64_t{1}),
      dm,
      xa_air_opt_bw_fact_uses(
        xa_air_inst_facts(ins),
        dm,
        xa_air_opt_bw_ops_uses(xa_air_inst_args(ins), dm, acc)
      )
    );
  }
}

/// Names of `dm` that block `blk` reads: instruction operands, `len-of` facts of its parameters and instructions, and
/// its terminator's operands.
[[nodiscard]] AlVal xa_air_opt_bw_blk_uses(auto blk, auto dm) {
  const auto tm = xa_air_blk_term(blk);
  return xa_air_opt_bw_insts_uses(
    xa_air_blk_insts(blk),
    int64_t{0},
    dm,
    xa_air_opt_bw_param_uses(
      xa_air_blk_params(blk),
      dm,
      al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_opt_bw_ops_uses(xa_air_term_args(tm), dm, nullptr); })
    )
  );
}

/// `acc` extended with the names of `dm` that `len-of` facts of parameters `ps` mention.
[[nodiscard]] AlVal xa_air_opt_bw_param_uses(auto ps, auto dm, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    return xa_air_opt_bw_param_uses(
      al_tail(ps),
      dm,
      xa_air_opt_bw_fact_uses(xa_air_v_param_facts(al_head(ps)), dm, acc)
    );
  }
}

/// Live-out values of the region: the names of `dm` read by the blocks `bs` (outside `rset`), in first-seen order.
/// Nil (failure) when a shared exit of `shared`, or a block merge block `m` does not dominate, reads one, or when a
/// live-out is a raw `ptr`. Only blocks reachable from `m` without passing the head, and the shared exits, can read
/// a region value (each read is dominated by its definition), so `bs` lists just those.
[[nodiscard]] AlVal xa_air_opt_bw_liveouts(auto bs, auto cx, auto rset, auto shared, int64_t m, auto dm, auto seen, auto acc) {
  if (al_is_null(bs)) {
    return al_cons(true, al_reverse(acc));
  } else if (al_has(rset, al_head(bs))) {
    return xa_air_opt_bw_liveouts(al_tail(bs), cx, rset, shared, m, dm, seen, acc);
  } else {
    const auto us = xa_air_opt_bw_blk_uses(xa_air_opt_bw_blk(al_head(bs), cx), dm);
    if (al_is_null(us)) {
      return xa_air_opt_bw_liveouts(al_tail(bs), cx, rset, shared, m, dm, seen, acc);
    } else if (al_truthy(xa_air_opt_int_in_list_p(al_head(bs), shared)) ||
      (!(al_truthy(xa_air_v_dom_p(m, al_head(bs), al_at_c<5>(cx)))))) {
      return al_cons(nullptr, nullptr);
    } else {
      const auto r = xa_air_opt_bw_add_new(us, seen, acc, cx);
      if (al_is_null(r)) {
        return al_cons(nullptr, nullptr);
      } else {
        return xa_air_opt_bw_liveouts(al_tail(bs), cx, rset, shared, m, dm, al_head(r), al_tail(r));
      }
    }
  }
}

/// True when the live-outs `los` hold more than 6 `f64` values, or when they and the `f64` values live across the
/// region (defined in head block `h` or a dominator of it and read in `af`, the merge block and what it reaches)
/// number more than 10. Every such value stays live through both copies of the region, so where the vector registers
/// are that crowded the register allocator spills on the hot path, costing more than the saved compares.
[[nodiscard]] AlVal xa_air_opt_bw_f64_crowded_p(auto los, auto af, int64_t h, auto cx) {
  const auto nf = xa_air_opt_bw_nf64(los, cx, int64_t{0});
  return ((nf > int64_t{6}) ||
    (al_fx_add(nf, al_len(xa_air_opt_bw_f64_in(al_map_keys(af), xa_air_opt_bw_doms(h, cx, AlMap{}), cx, AlMap{}))) > int64_t{10}));
}

/// Map (to t) of block `b` and its dominators.
[[nodiscard]] AlVal xa_air_opt_bw_doms(int64_t b, auto cx, auto acc) {
  const auto p = al_get(al_at_c<5>(cx), b);
  if (al_is_null(p) || (p == b) || al_has(acc, p)) {
    return al_put(acc, b, true);
  } else {
    return xa_air_opt_bw_doms(p, cx, al_put(acc, b, true));
  }
}

/// Map (to t) of the `f64` SSA names the blocks `bs` read that a block of `in` defines, added to `acc`.
[[nodiscard]] AlVal xa_air_opt_bw_f64_in(auto bs, auto in, auto cx, auto acc) {
  if (al_is_null(bs)) {
    return acc;
  } else {
    const auto blk = xa_air_opt_bw_blk(al_head(bs), cx);
    const auto tm = xa_air_blk_term(blk);
    return xa_air_opt_bw_f64_in(
      al_tail(bs),
      in,
      cx,
      xa_air_opt_bw_f64_insts(
        xa_air_blk_insts(blk),
        int64_t{0},
        in,
        cx,
        al_if(al_is_null(tm), [&]() { return acc; }, [&]() { return xa_air_opt_bw_f64_ops(xa_air_term_args(tm), in, cx, acc); })
      )
    );
  }
}

/// xa-air-opt-bw-f64-in over the operands of instructions `insts` from `i`.
[[nodiscard]] AlVal xa_air_opt_bw_f64_insts(std::vector<AlVal> insts, int64_t i, auto in, auto cx, auto acc) {
  if (i >= al_len(insts)) {
    return acc;
  } else {
    return xa_air_opt_bw_f64_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      in,
      cx,
      xa_air_opt_bw_f64_ops(xa_air_inst_args(al_vec_ref(insts, i)), in, cx, acc)
    );
  }
}

/// xa-air-opt-bw-f64-in over the operand list `os`, through block arguments and switch arms.
[[nodiscard]] AlVal xa_air_opt_bw_f64_ops(auto os, auto in, auto cx, auto acc) {
  if (!al_is_pair(os)) {
    return acc;
  } else {
    return xa_air_opt_bw_f64_ops(
      al_tail(os),
      in,
      cx,
      xa_air_opt_bw_f64_op(al_head(os), in, cx, acc)
    );
  }
}

/// xa-air-opt-bw-f64-in of operand `o`.
[[nodiscard]] AlVal xa_air_opt_bw_f64_op(auto o, auto in, auto cx, auto acc) {
  if (!al_is_pair(o)) {
    return acc;
  } else if (al_eq(al_head(o), al_sym("var"))) {
    const auto d = xa_air_opt_loop_dblk(al_nth(int64_t{1}, o), cx);
    if ((!(al_has(acc, al_nth(int64_t{1}, o)))) &&
      al_is_int(d) &&
      al_has(in, d) &&
      al_equal(al_str(xa_air_opt_licm_type_of(al_nth(int64_t{1}, o), al_at_c<2>(cx))), "f64")) {
      return al_put(acc, al_nth(int64_t{1}, o), true);
    } else {
      return acc;
    }
  } else if (al_eq(al_head(o), al_sym("blk-ref"))) {
    return xa_air_opt_bw_f64_ops(al_nth(int64_t{2}, o), in, cx, acc);
  } else if (al_eq(al_head(o), al_sym("sw-arm"))) {
    return xa_air_opt_bw_f64_ops(al_tail(al_tail(o)), in, cx, acc);
  } else {
    return acc;
  }
}

/// Number of `f64` names in `los`.
[[nodiscard]] AlVal xa_air_opt_bw_nf64(auto los, auto cx, int64_t acc) {
  if (al_is_null(los)) {
    return acc;
  } else if (al_equal(al_str(xa_air_opt_licm_type_of(al_head(los), al_at_c<2>(cx))), "f64")) {
    return xa_air_opt_bw_nf64(al_tail(los), cx, al_fx_add(acc, int64_t{1}));
  } else {
    return xa_air_opt_bw_nf64(al_tail(los), cx, acc);
  }
}

/// `(seen . acc)` with the unseen names of `us` added to both, or nil when one is a raw `ptr`.
[[nodiscard]] AlVal xa_air_opt_bw_add_new(auto us, auto seen, auto acc, auto cx) {
  if (al_is_null(us)) {
    return al_cons(seen, acc);
  } else if (al_has(seen, al_head(us))) {
    return xa_air_opt_bw_add_new(al_tail(us), seen, acc, cx);
  } else if (al_equal(al_str(xa_air_opt_licm_type_of(al_head(us), al_at_c<2>(cx))), "ptr")) {
    return nullptr;
  } else {
    return xa_air_opt_bw_add_new(
      al_tail(us),
      al_put(seen, al_head(us), true),
      al_cons(al_head(us), acc),
      cx
    );
  }
}

/// Last site of `ss` whose group key is one of the guarded groups `gs`, or `best`.
[[nodiscard]] AlVal xa_air_opt_bw_last(auto ss, auto gs, auto best) {
  if (al_is_null(ss)) {
    return best;
  } else if (al_truthy(xa_air_opt_bw_gkey_in_p(xa_air_opt_bw_key(al_head(ss)), gs))) {
    return xa_air_opt_bw_last(al_tail(ss), gs, al_head(ss));
  } else {
    return xa_air_opt_bw_last(al_tail(ss), gs, best);
  }
}

/// True when `k` keys one of the groups `gs`.
[[nodiscard]] AlVal xa_air_opt_bw_gkey_in_p(auto k, auto gs) {
  if (al_is_null(gs)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(gs)), k)) {
    return true;
  } else {
    return xa_air_opt_bw_gkey_in_p(k, al_tail(gs));
  }
}

/// Map of the member blocks of groups `gs` other than head `h` to t.
[[nodiscard]] AlVal xa_air_opt_bw_mem_set(auto ss, int64_t h, auto acc) {
  if (al_is_null(ss)) {
    return acc;
  } else if (al_head(al_head(ss)) == h) {
    return xa_air_opt_bw_mem_set(al_tail(ss), h, acc);
  } else {
    return xa_air_opt_bw_mem_set(al_tail(ss), h, al_put(acc, al_head(al_head(ss)), true));
  }
}

/// Versioning plan of head check block `h`: #(h head-site conds merge rset shared live-outs members recheck), or nil
/// when no group selection saves a compare or no merge block among the first 4 spine blocks past the last member
/// closes a valid region. `recheck` is nil, or `(region-block-names . region-defs)` for xa-air-opt-bw-zcheck-blks.
[[nodiscard]] AlVal xa_air_opt_bw_plan(int64_t h, auto cx) {
  const auto bs = xa_air_opt_bw_spine(h, h, cx, int64_t{192}, int64_t{1600}, nullptr);
  const auto ss = xa_air_opt_bw_sites(bs, cx, nullptr);
  const auto hs = al_head(ss);
  const auto gs = al_if((al_is_null(hs) || (!(al_head(hs) == h)) || al_is_null(al_tail(ss))), [&]() { return nullptr; }, [&]() { return xa_air_opt_bw_groups(ss, h, cx, AlMap{}, nullptr); });
  const auto h0 = al_if(al_is_null(gs), [&]() { return nullptr; }, [&]() { return xa_air_opt_bw_head_group(gs, xa_air_opt_bw_key(hs)); });
  const auto inc = [&]() -> AlVal {
    if (al_is_null(h0)) {
      return nullptr;
    } else {
      return xa_air_opt_bw_pick(
        xa_air_opt_bw_other_groups(gs, al_head(h0), nullptr),
        al_list(h0),
        hs,
        cx
      );
    }
  }();
  const auto last = al_if((al_is_null(inc) || (xa_air_opt_bw_gain(inc, hs, cx) < int64_t{1})), [&]() { return nullptr; }, [&]() { return xa_air_opt_bw_last(ss, inc, nullptr); });
  const auto after = al_if((al_is_null(last) || (al_head(last) == h)), [&]() { return nullptr; }, [&]() { return al_tail(xa_air_opt_bw_from(bs, al_head(last))); });
  if (al_is_null(last) || (al_head(last) == h)) {
    return nullptr;
  } else {
    return xa_air_opt_bw_try_ms(
      al_if(al_is_null(after), [&]() { return al_list(xa_air_opt_bw_rid(al_nth(int64_t{2}, last), cx)); }, [&]() { return after; }),
      int64_t{4},
      h,
      hs,
      inc,
      xa_air_opt_bw_members(inc, nullptr),
      al_fx_add(int64_t{24}, al_fx_mul(int64_t{24}, xa_air_opt_bw_gain(inc, hs, cx))),
      cx,
      nullptr
    );
  }
}

/// Suffix of list `bs` starting at element `b`.
[[nodiscard]] AlVal xa_air_opt_bw_from(auto bs, int64_t b) {
  if (al_is_null(bs)) {
    return nullptr;
  } else if (al_head(bs) == b) {
    return bs;
  } else {
    return xa_air_opt_bw_from(al_tail(bs), b);
  }
}

/// First valid region plan over the merge candidates `ms` (at most `n` of them) whose region holds at most `ilim`
/// instructions (a budget the plan's gain scales, bounding the code each saved compare duplicates), preferring one
/// that needs no recheck (xa-air-opt-bw-zcheck-blks) to `alt`, the first one that does.
[[nodiscard]] AlVal xa_air_opt_bw_try_ms(auto ms, int64_t n, int64_t h, auto hs, auto inc, auto mems, int64_t ilim, auto cx, auto alt) {
  if (al_is_null(ms) || (n <= int64_t{0}) || (!al_is_int(al_head(ms)))) {
    return alt;
  } else {
    const auto pl = xa_air_opt_bw_plan_region(h, hs, inc, al_head(ms), mems, ilim, cx);
    if (al_is_null(pl)) {
      return xa_air_opt_bw_try_ms(
        al_tail(ms),
        al_fx_sub(n, int64_t{1}),
        h,
        hs,
        inc,
        mems,
        ilim,
        cx,
        alt
      );
    } else if (al_is_null(al_at_c<8>(pl))) {
      return pl;
    } else {
      return xa_air_opt_bw_try_ms(
        al_tail(ms),
        al_fx_sub(n, int64_t{1}),
        h,
        hs,
        inc,
        mems,
        ilim,
        cx,
        al_if(al_is_null(alt), [&]() { return pl; }, [&]() { return alt; })
      );
    }
  }
}

/// The group of `gs` keyed `k`, or nil.
[[nodiscard]] AlVal xa_air_opt_bw_head_group(auto gs, auto k) {
  if (al_is_null(gs)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(gs)), k)) {
    return al_head(gs);
  } else {
    return xa_air_opt_bw_head_group(al_tail(gs), k);
  }
}

/// Groups of `gs` other than the one keyed `k`, in order.
[[nodiscard]] AlVal xa_air_opt_bw_other_groups(auto gs, auto k, auto acc) {
  if (al_is_null(gs)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(al_head(gs)), k)) {
    return xa_air_opt_bw_other_groups(al_tail(gs), k, acc);
  } else {
    return xa_air_opt_bw_other_groups(al_tail(gs), k, al_cons(al_head(gs), acc));
  }
}

/// Region half of xa-air-opt-bw-plan for head `h`, head site `hs`, groups `inc` with members `mems` and merge block
/// `m`: the region is everything reached from the head's true arm before `m`, at most `ilim` instructions. Only
/// region blocks may precede `m`, and no region block may dominate `h`, so values the original copy reads from earlier
/// region blocks are never taken from around a loop. The original copy may have other entries (a shared slow path
/// from above the head); when one is reachable from `m` without passing `h`, the plan asks the rounds to recheck the
/// versioned function (xa-air-opt-bw-zcheck-blks) before keeping it. At most 16 live-outs, and few `f64` ones where the
/// vector registers are crowded (xa-air-opt-bw-f64-crowded-p).
[[nodiscard]] AlVal xa_air_opt_bw_plan_region(int64_t h, auto hs, auto inc, int64_t m, auto mems, int64_t ilim, auto cx) {
  const auto w = xa_air_opt_bw_walk(
    al_list(xa_air_opt_bw_rid(al_nth(int64_t{2}, hs), cx)),
    h,
    m,
    cx,
    AlMap{},
    AlMap{},
    int64_t{0}
  );
  const auto wk = al_if(al_is_null(w), [&]() { return nullptr; }, [&]() { return al_map_keys(al_head(w)); });
  const auto w_ok = ((!al_is_null(w)) && (xa_air_opt_bw_ninsts(wk, cx, int64_t{0}) <= ilim));
  const auto dm = al_if(al_truthy(w_ok), [&]() { return xa_air_opt_bw_defs(wk, cx, {}); }, [&]() { return nullptr; });
  const auto ab = al_if(al_truthy(w_ok), [&]() { return xa_air_opt_bw_absorb(al_map_keys(al_tail(w)), cx, al_head(w), dm, nullptr); }, [&]() { return nullptr; });
  const auto rset = al_if(al_is_null(ab), [&]() { return nullptr; }, [&]() { return al_head(ab); });
  const auto same_rset = ((!al_is_null(ab)) && (al_len(rset) == al_len(al_head(w))));
  const auto rl = [&]() -> AlVal {
    if (al_is_null(ab)) {
      return nullptr;
    } else if (al_truthy(same_rset)) {
      return wk;
    } else {
      return al_map_keys(rset);
    }
  }();
  const auto ok = al_and(
    (!al_is_null(ab)),
    [&]() -> AlVal {
      return al_and(
        xa_air_opt_bw_preds_in_p(al_get(al_at_c<3>(cx), m), rset),
        [&]() -> AlVal {
          return al_and(
            al_or(
              same_rset,
              [&]() -> AlVal {
                return (xa_air_opt_bw_ninsts(rl, cx, int64_t{0}) <= ilim);
              }
            ),
            [&]() -> AlVal {
              return al_and(
                xa_air_opt_bw_mems_in_p(mems, rset, h),
                [&]() -> AlVal {
                  return al_and(
                    xa_air_opt_bw_region_ok_p(rl, cx),
                    [&]() -> AlVal {
                      return xa_air_opt_bw_idoms_clear_p(h, rset, al_at_c<5>(cx), al_len(al_at_c<0>(cx)));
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
  const auto af = [&]() -> AlVal {
    if (al_truthy(ok)) {
      return xa_air_opt_bw_after(
        xa_air_opt_bw_succs(m, cx),
        h,
        cx,
        rset,
        al_put(AlMap{}, m, true),
        AlMap{},
        al_len(al_at_c<0>(cx))
      );
    } else {
      return nullptr;
    }
  }();
  const auto dr = [&]() -> AlVal {
    if (al_is_null(af)) {
      return nullptr;
    } else if (al_truthy(same_rset)) {
      return dm;
    } else {
      return xa_air_opt_bw_defs(rl, cx, {});
    }
  }();
  const auto lo = [&]() -> AlVal {
    if (al_is_null(af)) {
      return nullptr;
    } else {
      return xa_air_opt_bw_liveouts(
        xa_append_fast(al_tail(ab), al_map_keys(al_head(af))),
        cx,
        rset,
        al_tail(ab),
        m,
        dr,
        AlMap{},
        nullptr
      );
    }
  }();
  if (al_is_null(lo) ||
    (!al_truthy(al_head(lo))) ||
    (xa_list_len(al_tail(lo)) > int64_t{16}) ||
    al_truthy(xa_air_opt_bw_f64_crowded_p(al_tail(lo), al_head(af), h, cx))) {
    return nullptr;
  } else {
    return std::vector<AlVal>{
      h,
      hs,
      xa_air_opt_bw_conds(inc, hs, cx),
      m,
      rset,
      al_tail(ab),
      al_tail(lo),
      xa_air_opt_bw_mem_set(mems, h, AlMap{}),
      al_if((al_len(al_tail(af)) == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_cons(xa_air_opt_bw_blk_names_of(rl, cx, nullptr), dr); }),
    };
  }
}

/// Names of the block ids `bs`.
[[nodiscard]] AlVal xa_air_opt_bw_blk_names_of(auto bs, auto cx, auto acc) {
  if (al_is_null(bs)) {
    return acc;
  } else {
    return xa_air_opt_bw_blk_names_of(
      al_tail(bs),
      cx,
      al_cons(xa_air_blk_name(xa_air_opt_bw_blk(al_head(bs), cx)), acc)
    );
  }
}

/// True when, in the versioned function of context `cx`, every use in the original region blocks named `rns` of a
/// value the region defines (map `dm`) is dominated by its definition. Plans whose merge block can reach region
/// blocks again (a shared slow path entering the region from above the head, run on a later loop trip) need this:
/// since no region block dominates the head, a definition that dominates a use here also ran after the last hot copy
/// before it, so no original block reads a value that only the hot copy computed.
[[nodiscard]] AlVal xa_air_opt_bw_zcheck_blks(auto rns, auto dm, auto cx) {
  if (al_is_null(rns)) {
    return true;
  } else {
    const auto b = al_get(al_at_c<1>(cx), al_head(rns));
    const auto us = al_if(al_is_int(b), [&]() { return xa_air_opt_bw_blk_uses(xa_air_opt_bw_blk(b, cx), dm); }, [&]() { return nullptr; });
    return al_and(
      al_is_int(b),
      [&]() -> AlVal {
        return al_and(
          xa_air_opt_bw_zuses_ok(us, b, cx),
          [&]() -> AlVal {
            return xa_air_opt_bw_zcheck_blks(al_tail(rns), dm, cx);
          }
        );
      }
    );
  }
}

/// True when the definition of each SSA name of `us` dominates block `b`.
[[nodiscard]] AlVal xa_air_opt_bw_zuses_ok(auto us, int64_t b, auto cx) {
  if (al_is_null(us)) {
    return true;
  } else {
    const auto d = xa_air_opt_loop_dblk(al_head(us), cx);
    return al_and(
      al_is_int(d),
      [&]() -> AlVal {
        return al_and(
          xa_air_v_dom_p(d, b, al_at_c<5>(cx)),
          [&]() -> AlVal {
            return xa_air_opt_bw_zuses_ok(al_tail(us), b, cx);
          }
        );
      }
    );
  }
}

/// Total instruction count of the blocks `bs`.
[[nodiscard]] AlVal xa_air_opt_bw_ninsts(auto bs, auto cx, int64_t acc) {
  if (al_is_null(bs)) {
    return acc;
  } else {
    return xa_air_opt_bw_ninsts(
      al_tail(bs),
      cx,
      al_fx_add(acc, al_len(xa_air_blk_insts(xa_air_opt_bw_blk(al_head(bs), cx))))
    );
  }
}

/// True when every member site of `ss` other than the head `h` lies in `rset`.
[[nodiscard]] AlVal xa_air_opt_bw_mems_in_p(auto ss, auto rset, int64_t h) {
  if (al_is_null(ss)) {
    return true;
  } else if ((al_head(al_head(ss)) == h) || al_has(rset, al_head(al_head(ss)))) {
    return xa_air_opt_bw_mems_in_p(al_tail(ss), rset, h);
  } else {
    return nullptr;
  }
}

/// Next head check after the blocks of RPO list `rpo`: the first non-cold site block not listed in `failed` (block
/// names) whose plan exists. Returns `(plan . failed)`, the failed set extended with every head tried in vain.
[[nodiscard]] AlVal xa_air_opt_bw_find(auto rpo, auto cx, auto failed, int64_t budget) {
  if (al_is_null(rpo) || (budget <= int64_t{0})) {
    return al_cons(nullptr, failed);
  } else {
    const auto b = al_head(rpo);
    const auto nm = xa_air_blk_name(xa_air_opt_bw_blk(b, cx));
    const auto try_ = ((!(al_has(failed, nm))) &&
      (!(al_truthy(xa_air_opt_bw_cold_p(b, cx)))) &&
      (!(al_is_null(xa_air_opt_bw_site(b, cx)))));
    const auto pl = al_if(al_truthy(try_), [&]() { return xa_air_opt_bw_plan(b, cx); }, [&]() { return nullptr; });
    if (!al_is_null(pl)) {
      return al_cons(pl, failed);
    } else if (al_truthy(try_)) {
      return xa_air_opt_bw_find(
        al_tail(rpo),
        cx,
        al_put(failed, nm, true),
        al_fx_sub(budget, int64_t{1})
      );
    } else {
      return xa_air_opt_bw_find(al_tail(rpo), cx, failed, budget);
    }
  }
}

/// True when no key in map `m` starts with `pfx` (O(|m|) unordered `map-fold`, zero `map-keys` sort).
[[nodiscard]] bool xa_air_opt_bw_pfx_free_m(auto m, std::string pfx) {
  return al_truthy(al_map_fold([=](auto ok, auto k, [[maybe_unused]] auto _v) -> AlVal {
    if (al_truthy(ok) &&
      al_string_eq_at(al_if(al_is_str(k), [&]() { return k; }, [&]() { return al_str(k); }), int64_t{0}, pfx)) {
      return nullptr;
    } else {
      return ok;
    }
  }, true, m));
}

/// Prefix `bw<k>#` that starts no block name and no SSA name of the function, from `k` up. When `fresh` (the function
/// held no name starting `bw` before round 0, so only the rounds' own `bw<j>#` names, j < k, can start so), `bw<k>#`
/// itself without a scan.
[[nodiscard]] AlVal xa_air_opt_bw_pick_pfx(int64_t k, auto cx, auto fresh) {
  const auto pfx = al_cat("bw", al_str(k), "#");
  if (al_truthy(fresh) ||
    (xa_air_opt_bw_pfx_free_m(al_at_c<1>(cx), pfx) &&
      xa_air_opt_bw_pfx_free_m(al_at_c<2>(cx), pfx))) {
    return pfx;
  } else {
    return xa_air_opt_bw_pick_pfx(al_fx_add(k, int64_t{1}), cx, nullptr);
  }
}

/// Operand `o` with SSA names renamed through `vren` (name -> operand) and block names through `bren` (name -> name),
/// through block arguments, switch arms and `len-of` fact operands.
[[nodiscard]] AlVal xa_air_opt_bw_ren_op(auto o, auto vren, auto bren) {
  if (!al_is_pair(o)) {
    return o;
  } else if (al_eq(al_head(o), al_sym("var"))) {
    const auto h = al_get(vren, al_nth(int64_t{1}, o));
    if (al_is_null(h)) {
      return o;
    } else {
      return h;
    }
  } else if (al_eq(al_head(o), al_sym("blk-ref"))) {
    const auto nb = al_get(bren, al_nth(int64_t{1}, o));
    return al_list(
      al_sym("blk-ref"),
      al_if(al_is_null(nb), [&]() { return al_nth(int64_t{1}, o); }, [&]() { return nb; }),
      xa_air_opt_bw_ren_ops(al_nth(int64_t{2}, o), vren, bren, nullptr)
    );
  } else if (al_eq(al_head(o), al_sym("sw-arm"))) {
    return al_cons(al_sym("sw-arm"), al_cons(al_nth(int64_t{1}, o), xa_air_opt_bw_ren_ops(al_tail(al_tail(o)), vren, bren, nullptr)));
  } else if (al_eq(al_head(o), al_sym("imm-fact"))) {
    return al_cons(al_sym("imm-fact"), xa_air_opt_bw_ren_facts(al_tail(o), vren, nullptr));
  } else {
    return o;
  }
}

/// xa-air-opt-bw-ren-op over the operand list `os`.
[[nodiscard]] AlVal xa_air_opt_bw_ren_ops(auto os, auto vren, auto bren, auto acc) {
  if (!al_is_pair(os)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_bw_ren_ops(
      al_tail(os),
      vren,
      bren,
      al_cons(xa_air_opt_bw_ren_op(al_head(os), vren, bren), acc)
    );
  }
}

/// Facts `fs` with the value named by each `len-of` fact renamed through `vren`.
[[nodiscard]] AlVal xa_air_opt_bw_ren_facts(auto fs, auto vren, auto acc) {
  if (!al_is_pair(fs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "len-of") &&
    al_is_pair(al_tail(al_head(fs))) &&
    al_has(vren, al_nth(int64_t{1}, al_head(fs)))) {
    return xa_air_opt_bw_ren_facts(
      al_tail(fs),
      vren,
      al_cons(al_list(
        al_head(al_head(fs)),
        al_nth(int64_t{1}, al_get(vren, al_nth(int64_t{1}, al_head(fs))))
      ), acc)
    );
  } else {
    return xa_air_opt_bw_ren_facts(al_tail(fs), vren, al_cons(al_head(fs), acc));
  }
}

/// `(name type ...)` entries `ds` renamed through `vren` (their facts too).
[[nodiscard]] AlVal xa_air_opt_bw_ren_defs(auto ds, auto vren, auto acc) {
  if (al_is_null(ds)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(ds);
    const auto h = al_get(vren, al_head(d));
    const auto nm = al_if(al_is_null(h), [&]() { return al_head(d); }, [&]() { return al_nth(int64_t{1}, h); });
    return xa_air_opt_bw_ren_defs(
      al_tail(ds),
      vren,
      al_cons([&]() -> AlVal {
        if (al_is_pair(al_tail(al_tail(d)))) {
          return al_list(
            nm,
            al_nth(int64_t{1}, d),
            xa_air_opt_bw_ren_facts(al_nth(int64_t{2}, d), vren, nullptr)
          );
        } else {
          return al_list(nm, al_nth(int64_t{1}, d));
        }
      }(), acc)
    );
  }
}

/// Instructions `insts` from `i` with destinations, operands and `len-of` facts renamed through `vren`/`bren`.
[[nodiscard]] AlVal xa_air_opt_bw_ren_insts(std::vector<AlVal> insts, int64_t i, auto vren, auto bren, auto acc) {
  if (i >= al_len(insts)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(insts, i);
    return xa_air_opt_bw_ren_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      vren,
      bren,
      al_cons(xa_air_mk_inst(
        xa_air_opt_bw_ren_defs(xa_air_inst_dsts(ins), vren, nullptr),
        xa_air_inst_op(ins),
        xa_air_opt_bw_ren_ops(xa_air_inst_args(ins), vren, bren, nullptr),
        xa_air_opt_bw_ren_facts(xa_air_inst_facts(ins), vren, nullptr),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      ), acc)
    );
  }
}

/// Terminator operands `as` renamed through `vren`/`bren`, each edge to merge block `mname` given the extra arguments
/// `extra` after its own.
[[nodiscard]] AlVal xa_air_opt_bw_ren_targs(auto as, auto vren, auto bren, auto mname, auto extra, auto acc) {
  if (!al_is_pair(as)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_air_opt_loop_ref_p(al_head(as))) &&
    al_equal(al_nth(int64_t{1}, al_head(as)), mname)) {
    return xa_air_opt_bw_ren_targs(
      al_tail(as),
      vren,
      bren,
      mname,
      extra,
      al_cons(al_list(
        al_sym("blk-ref"),
        mname,
        xa_append_fast(
          xa_air_opt_bw_ren_ops(al_nth(int64_t{2}, al_head(as)), vren, bren, nullptr),
          extra
        )
      ), acc)
    );
  } else {
    return xa_air_opt_bw_ren_targs(
      al_tail(as),
      vren,
      bren,
      mname,
      extra,
      al_cons(xa_air_opt_bw_ren_op(al_head(as), vren, bren), acc)
    );
  }
}

/// Terminator `tm` renamed through xa-air-opt-bw-ren-targs.
[[nodiscard]] AlVal xa_air_opt_bw_ren_term(auto tm, auto vren, auto bren, auto mname, auto extra) {
  if (al_is_null(tm)) {
    return nullptr;
  } else {
    return xa_air_mk_term(
      xa_air_term_op(tm),
      xa_air_opt_bw_ren_targs(xa_air_term_args(tm), vren, bren, mname, extra, nullptr),
      xa_air_term_src(tm),
      xa_air_term_attrs(tm)
    );
  }
}

/// `(insts . operand)` of the word `root + k` (the root itself when k is 0) emitted as `gname` (a `(bits x)` root as
/// `gname`b first), insts reversed onto `acc`.
[[nodiscard]] AlVal xa_air_opt_bw_g_add(auto root, auto k, auto gname, auto acc) {
  const auto acc1 = [&]() -> AlVal {
    if (al_is_pair(root)) {
      return al_cons(xa_air_mk_inst(
        al_list(al_list(al_cat(gname, "b"), "i64")),
        "l.val.bits",
        al_list(al_list(al_sym("var"), al_nth(int64_t{1}, root))),
        nullptr,
        nullptr,
        nullptr
      ), acc);
    } else {
      return acc;
    }
  }();
  const auto r = al_if(al_is_pair(root), [&]() { return al_list(al_sym("var"), al_cat(gname, "b")); }, [&]() { return al_list(al_sym("var"), root); });
  if (al_equal(k, int64_t{0})) {
    return al_cons(acc1, r);
  } else {
    return al_cons(al_cons(xa_air_mk_inst(
      al_list(al_list(gname, "i64")),
      "l.add",
      al_list(r, al_list(al_sym("imm-i"), k)),
      nullptr,
      nullptr,
      nullptr
    ), acc1), al_list(al_sym("var"), gname));
  }
}

/// `(insts . operand)` of site `s`'s bound at head `h`: its own bound when available there, else the count word of its
/// vector (+3) or string (+6) (shifted left by 3 for a 't/'ts bound) emitted as `gname` and `gname`s.
[[nodiscard]] AlVal xa_air_opt_bw_g_bound(auto s, int64_t h, auto cx, auto gname, auto acc) {
  if (al_truthy(xa_air_opt_bw_avail_p(al_nth(int64_t{9}, s), h, cx))) {
    return al_cons(acc, al_list(al_sym("var"), al_nth(int64_t{9}, s)));
  } else {
    const auto lk = al_nth(int64_t{5}, s);
    const auto off = ((al_eq(lk, al_sym("rs")) || al_eq(lk, al_sym("ts"))) ? int64_t{6} : int64_t{3});
    const auto ld = xa_air_mk_inst(
      al_list(al_list(gname, "i64")),
      "l.load",
      al_list(
        al_list(al_sym("imm-type"), "i64"),
        al_list(al_sym("var"), al_nth(int64_t{4}, s)),
        al_list(al_sym("imm-i"), off)
      ),
      nullptr,
      nullptr,
      nullptr
    );
    const auto op2 = [&]() -> AlVal {
      if (al_eq(lk, true) || al_eq(lk, al_sym("ts"))) {
        return "l.shl";
      } else if (al_is_int(lk)) {
        return "l.sub";
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(op2)) {
      return al_cons(al_cons(ld, acc), al_list(al_sym("var"), gname));
    } else {
      return al_cons(al_cons(xa_air_mk_inst(
        al_list(al_list(al_cat(gname, "s"), "i64")),
        op2,
        al_list(
          al_list(al_sym("var"), gname),
          al_list(
            al_sym("imm-i"),
            al_if(al_is_int(lk), [&]() { return lk; }, [&]() { return int64_t{3}; })
          )
        ),
        nullptr,
        nullptr,
        nullptr
      ), al_cons(ld, acc)), al_list(al_sym("var"), al_cat(gname, "s")));
    }
  }
}

/// Instructions of guard condition `cd` at head `h` with fresh names `gp`<...>, ending in the `b1` named `gp`c:
/// `(hi s)` is `A(kmax) <u L` of site s, `(sign s)` is `root + kmin >= 0`.
[[nodiscard]] AlVal xa_air_opt_bw_g_insts(auto cd, int64_t h, auto cx, auto gp) {
  const auto s = al_nth(int64_t{1}, cd);
  const auto form = al_nth(int64_t{6}, s);
  const auto cn = al_cat(gp, "c");
  const auto ix = [&]() -> AlVal {
    if (al_eq(form, al_sym("c"))) {
      return al_cons(nullptr, al_list(al_sym("imm-i"), al_nth(int64_t{8}, s)));
    } else if (al_eq(al_head(cd), al_sym("sign"))) {
      return xa_air_opt_bw_g_add(
        al_nth(int64_t{7}, s),
        al_nth(int64_t{8}, s),
        al_cat(gp, "a"),
        nullptr
      );
    } else if (al_eq(form, al_sym("s"))) {
      const auto a = xa_air_opt_bw_g_add(
        al_nth(int64_t{7}, s),
        al_nth(int64_t{8}, s),
        al_cat(gp, "a"),
        nullptr
      );
      return al_cons(al_cons(xa_air_mk_inst(
        al_list(al_list(al_cat(gp, "x"), "i64")),
        "l.sar",
        al_list(al_tail(a), al_list(al_sym("imm-i"), int64_t{3})),
        nullptr,
        nullptr,
        nullptr
      ), al_head(a)), al_list(al_sym("var"), al_cat(gp, "x")));
    } else {
      return xa_air_opt_bw_g_add(
        al_nth(int64_t{7}, s),
        al_nth(int64_t{8}, s),
        al_cat(gp, "a"),
        nullptr
      );
    }
  }();
  if (al_eq(al_head(cd), al_sym("sign"))) {
    return al_reverse(al_cons(xa_air_mk_inst(
      al_list(al_list(cn, "b1")),
      "l.ge",
      al_list(al_tail(ix), al_list(al_sym("imm-i"), int64_t{0})),
      nullptr,
      nullptr,
      nullptr
    ), al_head(ix)));
  } else {
    const auto bd = xa_air_opt_bw_g_bound(s, h, cx, al_cat(gp, "n"), al_head(ix));
    return al_reverse(al_cons(xa_air_mk_inst(
      al_list(al_list(cn, "b1")),
      "l.ult",
      al_list(al_tail(ix), al_tail(bd)),
      nullptr,
      nullptr,
      nullptr
    ), al_head(bd)));
  }
}

/// Guard blocks `gpfx`<i> for conditions `cds` (numbered from `i`): each tests one condition and falls back to the
/// head's original true arm `tref`; the last enters the hot copy through `hot`. Returns the blocks in order.
[[nodiscard]] AlVal xa_air_opt_bw_g_blocks(auto cds, int64_t i, int64_t h, auto cx, auto gpfx, auto tref, auto hot, auto acc) {
  if (al_is_null(cds)) {
    return al_reverse(acc);
  } else {
    const auto gp = al_cat(gpfx, al_str(i));
    const auto next = al_if(al_is_null(al_tail(cds)), [&]() { return hot; }, [&]() { return al_list(al_sym("blk-ref"), al_cat(gpfx, al_str(al_fx_add(i, int64_t{1}))), nullptr); });
    const auto blk = xa_air_mk_blk(
      int64_t{-1},
      gp,
      nullptr,
      xa_air_list_to_vec(xa_air_opt_bw_g_insts(al_head(cds), h, cx, gp)),
      xa_air_mk_term(
        "br",
        al_list(al_list(al_sym("var"), al_cat(gp, "c")), next, tref),
        nullptr,
        nullptr
      ),
      nullptr
    );
    return xa_air_opt_bw_g_blocks(
      al_tail(cds),
      al_fx_add(i, int64_t{1}),
      h,
      cx,
      gpfx,
      tref,
      hot,
      al_cons(blk, acc)
    );
  }
}

/// Hot copy of region block `blk`: names renamed through `vren`/`bren`, a member's check (`mem-p`) folded to a jump to
/// its true arm, edges to merge block `mname` extended with `extra` (the copies of the live-out values).
[[nodiscard]] AlVal xa_air_opt_bw_clone_blk(auto blk, auto mem_p, auto vren, auto bren, auto mname, auto extra) {
  const auto tm = xa_air_blk_term(blk);
  const auto ntm = [&]() -> AlVal {
    if (al_truthy(mem_p)) {
      return xa_air_mk_term(
        "jump",
        xa_air_opt_bw_ren_targs(
          al_list(al_nth(int64_t{1}, xa_air_term_args(tm))),
          vren,
          bren,
          mname,
          extra,
          nullptr
        ),
        xa_air_term_src(tm),
        nullptr
      );
    } else {
      return xa_air_opt_bw_ren_term(tm, vren, bren, mname, extra);
    }
  }();
  return xa_air_mk_blk(
    int64_t{-1},
    al_get(bren, xa_air_blk_name(blk)),
    xa_air_opt_bw_ren_defs(xa_air_blk_params(blk), vren, nullptr),
    xa_air_opt_bw_ren_insts(xa_air_blk_insts(blk), int64_t{0}, vren, bren, nullptr),
    ntm,
    xa_air_blk_attrs(blk)
  );
}

/// Original region block `blk`, now the cold fallback: edges to merge block `mname` pass the live-out values `extra`.
[[nodiscard]] AlVal xa_air_opt_bw_cold_blk(auto blk, auto mname, auto extra) {
  const auto as = xa_air_blk_attrs(blk);
  return xa_air_mk_blk(
    int64_t{-1},
    xa_air_blk_name(blk),
    xa_air_blk_params(blk),
    xa_air_blk_insts(blk),
    xa_air_opt_bw_ren_term(xa_air_blk_term(blk), AlMap{}, AlMap{}, mname, extra),
    al_if(al_truthy(xa_air_opt_licm_tag_p(as, "cold")), [&]() { return as; }, [&]() { return al_cons("cold", as); })
  );
}

/// Block `blk` outside the region with live-out reads renamed through `mren` (unchanged when `mren` is empty).
[[nodiscard]] AlVal xa_air_opt_bw_out_blk(auto blk, auto mren) {
  if (al_len(mren) == int64_t{0}) {
    return blk;
  } else {
    return xa_air_mk_blk(
      int64_t{-1},
      xa_air_blk_name(blk),
      xa_air_opt_bw_ren_defs(xa_air_blk_params(blk), mren, nullptr),
      xa_air_opt_bw_ren_insts(xa_air_blk_insts(blk), int64_t{0}, mren, AlMap{}, nullptr),
      xa_air_opt_bw_ren_term(xa_air_blk_term(blk), mren, AlMap{}, "", nullptr),
      xa_air_blk_attrs(blk)
    );
  }
}

/// Rename maps `(vren . bren)` sending each name defined in, and each block of, the region blocks `bs` to its `cp`
/// prefixed copy.
[[nodiscard]] AlVal xa_air_opt_bw_ren_maps(auto bs, auto cx, auto cp, auto vren, auto bren) {
  if (al_is_null(bs)) {
    return al_cons(vren, bren);
  } else {
    const auto blk = xa_air_opt_bw_blk(al_head(bs), cx);
    const auto dm = xa_air_opt_bw_defs(al_list(al_head(bs)), cx, {});
    return xa_air_opt_bw_ren_maps(
      al_tail(bs),
      cx,
      cp,
      xa_air_opt_bw_pfx_vars(al_map_keys(dm), cp, vren),
      al_put(bren, xa_air_blk_name(blk), al_cat(cp, xa_air_blk_name(blk)))
    );
  }
}

/// `vren` with each name of `ns` sent to `(var cp<name>)`.
[[nodiscard]] AlVal xa_air_opt_bw_pfx_vars(auto ns, auto cp, auto vren) {
  if (al_is_null(ns)) {
    return vren;
  } else {
    return xa_air_opt_bw_pfx_vars(
      al_tail(ns),
      cp,
      al_put(vren, al_head(ns), al_list(al_sym("var"), al_cat(cp, al_head(ns))))
    );
  }
}

/// Facts `fs` of a live-out minus the allocation-site facts (`young`, `unique`, `noescape`) a merged parameter cannot
/// keep and the `len-of` facts naming a value of `dm` (the region's definitions) that `mren` does not rename.
[[nodiscard]] AlVal xa_air_opt_bw_merge_facts(auto fs, auto mren, auto dm, auto acc) {
  if (!al_is_pair(fs)) {
    return al_reverse(acc);
  } else if (al_truthy([&]() -> AlVal {
    const auto k = al_str(al_if(al_is_pair(al_head(fs)), [&]() { return al_head(al_head(fs)); }, [&]() { return al_head(fs); }));
    return (al_equal(k, "young") ||
      al_equal(k, "unique") ||
      al_equal(k, "noescape") ||
      (al_equal(k, "len-of") &&
        al_is_pair(al_head(fs)) &&
        al_is_pair(al_tail(al_head(fs))) &&
        al_has(dm, al_nth(int64_t{1}, al_head(fs))) &&
        (!(al_has(mren, al_nth(int64_t{1}, al_head(fs)))))));
  }())) {
    return xa_air_opt_bw_merge_facts(al_tail(fs), mren, dm, acc);
  } else {
    return xa_air_opt_bw_merge_facts(al_tail(fs), mren, dm, al_cons(al_head(fs), acc));
  }
}

/// Merge parameters `(mp<v> type facts)` for the live-out values `los`. A `len-of` fact naming a value the region
/// defines (`dm`) that is no live-out is dropped: that value does not dominate the merge block, and a live-out it names
/// is renamed to its own merge parameter.
[[nodiscard]] AlVal xa_air_opt_bw_merge_params(auto los, auto mp, auto cx, auto mren, auto dm, auto acc) {
  if (al_is_null(los)) {
    return al_reverse(acc);
  } else {
    const auto vn = al_head(los);
    return xa_air_opt_bw_merge_params(
      al_tail(los),
      mp,
      cx,
      mren,
      dm,
      al_cons(al_list(
        al_cat(mp, vn),
        xa_air_opt_licm_type_of(vn, al_at_c<2>(cx)),
        xa_air_opt_bw_ren_facts(
          xa_air_opt_bw_merge_facts(
            xa_air_opt_licm_facts_of(vn, al_at_c<2>(cx)),
            mren,
            dm,
            nullptr
          ),
          mren,
          nullptr
        )
      ), acc)
    );
  }
}

/// Operands `(var x)` for each name of `ns` renamed through `ren` (identity when absent).
[[nodiscard]] AlVal xa_air_opt_bw_var_ops(auto ns, auto ren, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_bw_var_ops(
      al_tail(ns),
      ren,
      al_cons([&]() -> AlVal {
        const auto h = al_get(ren, al_head(ns));
        if (al_is_null(h)) {
          return al_list(al_sym("var"), al_head(ns));
        } else {
          return h;
        }
      }(), acc)
    );
  }
}

/// Region blocks the hot copy reaches from work list `wl` (a map `acc` of block ids): every successor in `rset`, but only
/// the true arm of a member check (`mems`), whose other arm the copy folds away.
[[nodiscard]] AlVal xa_air_opt_bw_hot_set(auto wl, auto rset, auto mems, auto cx, auto acc) {
  if (al_is_null(wl)) {
    return acc;
  } else if (al_has(acc, al_head(wl)) || (!(al_has(rset, al_head(wl))))) {
    return xa_air_opt_bw_hot_set(al_tail(wl), rset, mems, cx, acc);
  } else if (al_has(mems, al_head(wl))) {
    const auto tm = xa_air_blk_term(xa_air_opt_bw_blk(al_head(wl), cx));
    return xa_air_opt_bw_hot_set(
      al_cons(xa_air_opt_bw_rid(al_nth(int64_t{1}, xa_air_term_args(tm)), cx), al_tail(wl)),
      rset,
      mems,
      cx,
      al_put(acc, al_head(wl), true)
    );
  } else {
    return xa_air_opt_bw_hot_set(
      xa_append_fast(xa_air_opt_bw_succs(al_head(wl), cx), al_tail(wl)),
      rset,
      mems,
      cx,
      al_put(acc, al_head(wl), true)
    );
  }
}

/// Hot copies of the region blocks of `blocks` from block `b` on, in order, members (`mems`) folded.
[[nodiscard]] AlVal xa_air_opt_bw_clones(std::vector<AlVal> blocks, int64_t b, auto rset, auto mems, auto vren, auto bren, auto mname, auto extra, auto acc) {
  if (b >= al_len(blocks)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_bw_clones(
      blocks,
      al_fx_add(b, int64_t{1}),
      rset,
      mems,
      vren,
      bren,
      mname,
      extra,
      [&]() -> AlVal {
        if (al_has(rset, b)) {
          return al_cons(xa_air_opt_bw_clone_blk(
            al_vec_ref(blocks, b),
            al_has(mems, b),
            vren,
            bren,
            mname,
            extra
          ), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// `acc` with the elements of `xs` consed on in order, so that the final reverse keeps their order.
[[nodiscard]] AlVal xa_air_opt_bw_rev_onto(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_air_opt_bw_rev_onto(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Blocks of the versioned function from block `b` on: head `h` with terminator `hterm` followed by the guard blocks
/// and the hot copy (`after`), merge block `m` with the new parameters `mps`, every other block with its live-out reads
/// renamed through `mren`, and last the region blocks as cold fallbacks (`colds`, reversed), out of the hot code's way.
[[nodiscard]] AlVal xa_air_opt_bw_assemble(std::vector<AlVal> blocks, int64_t b, int64_t h, auto hterm, auto after, auto rset, int64_t m, auto mps, auto mname, auto extra, auto mren, auto acc, auto colds) {
  if (b >= al_len(blocks)) {
    return xa_air_opt_bw_rev_onto(acc, al_reverse(colds));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    if (al_has(rset, b)) {
      return xa_air_opt_bw_assemble(
        blocks,
        al_fx_add(b, int64_t{1}),
        h,
        hterm,
        after,
        rset,
        m,
        mps,
        mname,
        extra,
        mren,
        acc,
        al_cons(xa_air_opt_bw_cold_blk(blk, mname, extra), colds)
      );
    } else {
      return xa_air_opt_bw_assemble(
        blocks,
        al_fx_add(b, int64_t{1}),
        h,
        hterm,
        after,
        rset,
        m,
        mps,
        mname,
        extra,
        mren,
        [&]() -> AlVal {
          if (b == h) {
            return xa_air_opt_bw_rev_onto(
              after,
              al_cons(xa_air_mk_blk(
                int64_t{-1},
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_blk_insts(blk),
                hterm,
                xa_air_blk_attrs(blk)
              ), acc)
            );
          } else if (b == m) {
            const auto ob = xa_air_opt_bw_out_blk(blk, mren);
            return al_cons(xa_air_mk_blk(
              int64_t{-1},
              xa_air_blk_name(ob),
              xa_append_fast(xa_air_blk_params(ob), mps),
              xa_air_blk_insts(ob),
              xa_air_blk_term(ob),
              xa_air_blk_attrs(ob)
            ), acc);
          } else {
            return al_cons(xa_air_opt_bw_out_blk(blk, mren), acc);
          }
        }(),
        colds
      );
    }
  }
}

/// Names of the blocks `bs`.
[[nodiscard]] AlVal xa_air_opt_bw_blk_names(auto bs, auto acc) {
  if (al_is_null(bs)) {
    return acc;
  } else {
    return xa_air_opt_bw_blk_names(al_tail(bs), al_cons(xa_air_blk_name(al_head(bs)), acc));
  }
}

/// Applies plan `pl` (xa-air-opt-bw-plan) of round `k` to `fn` with context `cx` (`fresh` as in
/// xa-air-opt-bw-pick-pfx). Returns `(new-fn . names)`, names being the head and guard blocks, which later rounds must
/// not take as heads again.
[[nodiscard]] AlVal xa_air_opt_bw_apply(auto fn, auto cx, auto pl, int64_t k, auto fresh) {
  const auto h = al_at_c<0>(pl);
  const auto hs = al_at_c<1>(pl);
  const auto m = al_at_c<3>(pl);
  const auto rset = al_at_c<4>(pl);
  const auto los = al_at_c<6>(pl);
  const auto blocks = al_at_c<0>(cx);
  const auto pfx = xa_air_opt_bw_pick_pfx(k, cx, fresh);
  const auto rm = xa_air_opt_bw_ren_maps(al_map_keys(rset), cx, al_cat(pfx, "c"), AlMap{}, AlMap{});
  const auto mren = xa_air_opt_bw_pfx_vars(los, al_cat(pfx, "m"), AlMap{});
  const auto mname = xa_air_blk_name(al_vec_ref(blocks, m));
  const auto hot_ref = al_head(xa_air_opt_bw_ren_targs(
    al_list(al_nth(int64_t{2}, hs)),
    al_head(rm),
    al_tail(rm),
    "",
    nullptr,
    nullptr
  ));
  const auto gbs = xa_air_opt_bw_g_blocks(
    al_at_c<2>(pl),
    int64_t{1},
    h,
    cx,
    al_cat(pfx, "g"),
    al_nth(int64_t{2}, hs),
    hot_ref,
    nullptr
  );
  const auto htm = xa_air_blk_term(al_vec_ref(blocks, h));
  const auto hterm = xa_air_mk_term(
    "br",
    al_list(
      al_list(al_sym("var"), al_nth(int64_t{1}, hs)),
      al_if(al_is_null(gbs), [&]() { return hot_ref; }, [&]() { return al_list(al_sym("blk-ref"), al_cat(pfx, "g1"), nullptr); }),
      al_nth(int64_t{3}, hs)
    ),
    xa_air_term_src(htm),
    xa_air_term_attrs(htm)
  );
  const auto hot = xa_air_opt_bw_clones(
    blocks,
    int64_t{0},
    xa_air_opt_bw_hot_set(
      al_list(xa_air_opt_bw_rid(al_nth(int64_t{2}, hs), cx)),
      rset,
      al_at_c<7>(pl),
      cx,
      AlMap{}
    ),
    al_at_c<7>(pl),
    al_head(rm),
    al_tail(rm),
    mname,
    xa_air_opt_bw_var_ops(los, al_head(rm), nullptr),
    nullptr
  );
  const auto all = xa_air_opt_bw_assemble(
    blocks,
    int64_t{0},
    h,
    hterm,
    xa_append_fast(gbs, hot),
    rset,
    m,
    xa_air_opt_bw_merge_params(los, al_cat(pfx, "m"), cx, mren, al_head(rm), nullptr),
    mname,
    xa_air_opt_bw_var_ops(los, AlMap{}, nullptr),
    mren,
    nullptr,
    nullptr
  );
  return al_cons(xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(all)), al_cons(xa_air_blk_name(al_vec_ref(blocks, h)), xa_air_opt_bw_blk_names(gbs, nullptr)));
}

/// `m` with each string of `xs` mapped to t.
[[nodiscard]] AlVal xa_air_opt_bw_put_strs(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    return xa_air_opt_bw_put_strs(al_tail(xs), al_put(m, al_head(xs), true));
  }
}

/// Rounds of xa-air-opt-bw-fn from round `n` while the block count stays within `cap`: each versions the region of the
/// first head in RPO (skipping the blocks named in `failed`) whose plan saves a compare. `fresh` is nil in round 0 and
/// computed there (xa-air-opt-bw-pick-pfx); `cx0` is the context of `fn` when a recheck already computed it, else nil.
[[nodiscard]] AlVal xa_air_opt_bw_rounds(auto fn, int64_t n, int64_t cap, auto failed, auto fresh, auto cx0) {
  if ((n >= int64_t{24}) || (al_len(xa_air_fn_blocks(fn)) > cap)) {
    return fn;
  } else {
    const auto cx = al_if(al_is_null(cx0), [&]() { return xa_air_opt_bw_cx(fn); }, [&]() { return cx0; });
    const auto fr = xa_air_opt_bw_find(al_at_c<4>(cx), cx, failed, int64_t{256});
    const auto fr0 = [&]() -> AlVal {
      if (al_is_null(al_head(fr)) || (n > int64_t{0})) {
        return fresh;
      } else {
        return (xa_air_opt_bw_pfx_free_m(al_at_c<1>(cx), "bw") &&
          xa_air_opt_bw_pfx_free_m(al_at_c<2>(cx), "bw"));
      }
    }();
    if (al_is_null(al_head(fr))) {
      return fn;
    } else {
      const auto pl = al_head(fr);
      const auto ar = xa_air_opt_bw_apply(fn, cx, pl, n, fr0);
      const auto zc = al_at_c<8>(pl);
      const auto cx2 = al_if(al_is_null(zc), [&]() { return nullptr; }, [&]() { return xa_air_opt_bw_cx(al_head(ar)); });
      if (al_is_null(zc) || al_truthy(xa_air_opt_bw_zcheck_blks(al_head(zc), al_tail(zc), cx2))) {
        return xa_air_opt_bw_rounds(
          al_head(ar),
          al_fx_add(n, int64_t{1}),
          cap,
          xa_air_opt_bw_put_strs(al_tail(ar), al_tail(fr)),
          fr0,
          cx2
        );
      } else {
        return xa_air_opt_bw_rounds(
          fn,
          al_fx_add(n, int64_t{1}),
          cap,
          al_put(al_tail(fr), xa_air_blk_name(xa_air_opt_bw_blk(al_at_c<0>(pl), cx)), true),
          fr0,
          cx
        );
      }
    }
  }
}

/// Cleanup of a versioned function: xa-air-opt-l-fn-core without its known-bits, dominator-propagation and guard
/// positioning passes, which already ran on the code the copies came from. Strength reduction, jump threading,
/// block-parameter elimination with jump merging, GVN, diamond fusion, pruning, DCE and allocation coalescing merge
/// each hot copy's straight-line blocks and share the guard's index words with it.
[[nodiscard]] AlVal xa_air_opt_bw_tidy(auto fn) {
  const auto blocks0 = xa_air_fn_blocks(fn);
  const auto valtbl0 = xa_air_fn_valtbl(fn);
  const auto blkidx0 = xa_air_fn_blkidx(fn);
  const auto sr = xa_air_opt_l_sr_with_rpo_opt(blocks0, valtbl0, blkidx0, nullptr);
  const auto hc = al_nth(int64_t{3}, sr);
  const auto tr = xa_air_opt_l_jump_thread_core_opt(al_nth(int64_t{0}, sr), hc);
  const auto sc = xa_air_opt_l_simp_cfg_core(
    al_head(tr),
    blocks0,
    blkidx0,
    valtbl0,
    al_if((al_truthy(al_tail(tr)) || al_truthy(hc)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, sr); }),
    hc,
    hc
  );
  const auto gv = xa_air_opt_gvn_jt(
    al_nth(int64_t{0}, sc),
    al_nth(int64_t{1}, sc),
    al_nth(int64_t{3}, sc),
    nullptr,
    valtbl0,
    nullptr,
    hc
  );
  const auto tr1 = al_if(al_truthy(al_nth(int64_t{2}, gv)), [&]() { return xa_air_opt_l_jump_thread_core_opt(al_head(gv), hc); }, [&]() { return al_cons(al_head(gv), nullptr); });
  const auto fd = xa_air_opt_l_fuse_diamonds_core(al_head(tr1), al_nth(int64_t{1}, sc), nullptr, hc);
  const auto pr = xa_air_opt_prune_unreachable_with_rpo(
    al_head(fd),
    al_nth(int64_t{1}, sc),
    al_if((al_truthy(al_tail(tr1)) || al_truthy(al_tail(fd))), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{3}, gv); })
  );
  const auto dr = xa_air_opt_dce_after_prune(pr, hc);
  const auto cr = xa_air_opt_l_coalesce_blks(
    al_head(dr),
    int64_t{0},
    al_len(al_head(dr)),
    nullptr,
    nullptr
  );
  return xa_air_opt_rebuild_fn_bi(fn, al_head(cr), al_nth(int64_t{1}, pr));
}

/// True when instructions `insts` below index `i` define `cn` by an `l.ult`.
[[nodiscard]] AlVal xa_air_opt_bw_ult_def_p(std::vector<AlVal> insts, int64_t i, auto cn) {
  const auto ds = al_if((i < int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_inst_dsts(al_vec_ref(insts, i)); });
  if (i < int64_t{0}) {
    return nullptr;
  } else if (al_is_pair(ds) && al_equal(al_head(al_head(ds)), cn)) {
    return al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i))), "l.ult");
  } else {
    return xa_air_opt_bw_ult_def_p(insts, al_fx_sub(i, int64_t{1}), cn);
  }
}

/// True when at least `k` blocks of `blocks` from `b` on end in a `br` on an `l.ult` of their own, the shape of every
/// bounds check: a cheap filter before the pass computes any CFG facts.
[[nodiscard]] AlVal xa_air_opt_bw_has_checks_p(std::vector<AlVal> blocks, int64_t b, int64_t k) {
  if (k <= int64_t{0}) {
    return true;
  } else if (b >= al_len(blocks)) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto as = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto hit = al_and(
      (!al_is_null(tm)),
      [&]() -> AlVal {
        return al_and(
          al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br"),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(as),
              [&]() -> AlVal {
                return al_and(
                  xa_air_opt_licm_var_p(al_head(as)),
                  [&]() -> AlVal {
                    return xa_air_opt_bw_ult_def_p(
                      xa_air_blk_insts(blk),
                      al_fx_sub(al_len(xa_air_blk_insts(blk)), int64_t{1}),
                      al_nth(int64_t{1}, al_head(as))
                    );
                  }
                );
              }
            );
          }
        );
      }
    );
    return xa_air_opt_bw_has_checks_p(
      blocks,
      al_fx_add(b, int64_t{1}),
      al_if(al_truthy(hit), [&]() { return al_fx_sub(k, int64_t{1}); }, [&]() { return k; })
    );
  }
}

/// Straight-line bounds-check window coalescing of one `loop-opt` AIR-L function (see the section notes). A function
/// with exception handlers, under 3 or over 3000 blocks, or fewer than two bounds-check shaped branches is returned
/// unchanged, a versioned one after xa-air-opt-bw-tidy.
[[nodiscard]] AlVal xa_air_opt_bw_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  if ((nb < int64_t{3}) ||
    (nb > int64_t{3000}) ||
    (!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    (!(al_truthy(xa_air_opt_bw_has_checks_p(blocks, int64_t{0}, int64_t{2})))) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb))) {
    return fn;
  } else {
    const auto r = xa_air_opt_bw_rounds(
      fn,
      int64_t{0},
      al_fx_add(al_fx_mul(nb, int64_t{4}), int64_t{256}),
      AlMap{},
      nullptr,
      nullptr
    );
    if (al_eq(r, fn)) {
      return fn;
    } else {
      return xa_air_opt_bw_tidy(r);
    }
  }
}

/// Rebase arm `name` of a tagged f64 read at index word `w` against count `n`, entering `ld` (or the shared trap).
[[nodiscard]] AlVal xa_air_opt_bw_st_rb(auto name, auto w, auto ld) {
  return al_cat("    (block ", name, " () (attrs cold)\n", "      (= (", name, "r i64) (l.sar ", w, " (i 3)))\n      (= (", name, "s i64) (l.add ", name, "r n))\n", "      (= (", name, "k b1) (l.ult ", name, "s n))\n      (= (", name, "o i64) (l.shl ", name, "s (i 3)))\n", "      (br ", name, "k (", ld, " ", name, "o) oob))\n");
}

/// Read of lane word `w` of `v` in block `blk`: its check `cname`, then the load block `ld` (parameter `p`) holding `x`.
[[nodiscard]] AlVal xa_air_opt_bw_st_rd(auto blk, auto w, auto cname, auto ld, auto p, auto x, auto body) {
  return al_cat("      (= (", cname, " b1) (l.ult ", w, " l))\n      (br ", cname, " (", ld, " ", w, ") ", blk, "rb))\n", xa_air_opt_bw_st_rb(al_cat(blk, "rb"), w, ld), "    (block ", ld, " ((", p, " i64))\n      (= (", x, " f64) (l.loadx (type f64) v ", p, " (i 1) (i 11)))\n", body);
}

/// Header and entry block of window fixture `name`: f64 vector `v`, fixnum base `b`, its word `w`, the count `n` and
/// the tagged bound `l`.
[[nodiscard]] AlVal xa_air_opt_bw_st_hd(auto name) {
  return al_cat("  (func ", name, " ((v val ((kind f64-vec))) (b val (fix))) -> (f64)\n", "    (attrs (effects read trap noreturn) loop-opt)\n", "    (block entry ((v val ((kind f64-vec))) (b val (fix)))\n", "      (= (w i64) (l.val.bits b))\n      (= (n i64) (l.load (type i64) v (i 3)))\n", "      (= (l i64) (l.shl n (i 3)))\n");
}

/// Window fixtures: `bw_xyz` reads lanes b, b+1, b+2 (versioned: two hot checks), `bw_two` lanes b, b+1 (kept: no
/// compare to save), `bw_desc` lanes b+2, b+1, b (versioned with a sign test), and `bw_join` lanes b, b+1, b+2 whose
/// middle read has a slow arm joining after the window, so the merge point must move past that join.
[[nodiscard]] AlVal xa_air_opt_bw_st_src() {
  const auto tl = "    (block oob () (attrs cold)\n      (trap (sym bounds))))\n";
  return al_cat(xa_air_opt_bw_st_hd("bw_xyz"), xa_air_opt_bw_st_rd(
    "entry",
    "w",
    "c0",
    "ld0",
    "p0",
    "x0",
    "      (= (w1 i64) (l.add w (i 8)))\n"
  ), xa_air_opt_bw_st_rd(
    "ld0",
    "w1",
    "c1",
    "ld1",
    "p1",
    "x1",
    "      (= (w2 i64) (l.add w (i 16)))\n"
  ), xa_air_opt_bw_st_rd(
    "ld1",
    "w2",
    "c2",
    "ld2",
    "p2",
    "x2",
    "      (= (t0 f64) (l.fadd x1 x2))\n      (= (t1 f64) (l.fadd x0 t0))\n      (ret t1))\n"
  ), tl, xa_air_opt_bw_st_hd("bw_two"), xa_air_opt_bw_st_rd(
    "entry",
    "w",
    "c0",
    "ld0",
    "p0",
    "x0",
    "      (= (w1 i64) (l.add w (i 8)))\n"
  ), xa_air_opt_bw_st_rd(
    "ld0",
    "w1",
    "c1",
    "ld1",
    "p1",
    "x1",
    "      (= (t1 f64) (l.fadd x0 x1))\n      (ret t1))\n"
  ), tl, xa_air_opt_bw_st_hd("bw_desc"), "      (= (w2 i64) (l.add w (i 16)))\n", xa_air_opt_bw_st_rd(
    "entry",
    "w2",
    "c2",
    "ld2",
    "p2",
    "x2",
    "      (= (w1 i64) (l.add w (i 8)))\n"
  ), xa_air_opt_bw_st_rd("ld2", "w1", "c1", "ld1", "p1", "x1", ""), xa_air_opt_bw_st_rd(
    "ld1",
    "w",
    "c0",
    "ld0",
    "p0",
    "x0",
    "      (= (t0 f64) (l.fadd x1 x2))\n      (= (t1 f64) (l.fadd x0 t0))\n      (ret t1))\n"
  ), tl, xa_air_opt_bw_st_hd("bw_join"), xa_air_opt_bw_st_rd(
    "entry",
    "w",
    "c0",
    "ld0",
    "p0",
    "x0",
    "      (= (w1 i64) (l.add w (i 8)))\n"
  ), "      (= (c1 b1) (l.ult w1 l))\n      (br c1 (ld1 w1) sl1))\n", "    (block sl1 () (attrs cold)\n      (= (z f64) (l.bitcast (type f64) (i 0)))\n      (jump jn z))\n", "    (block ld1 ((p1 i64))\n      (= (x1 f64) (l.loadx (type f64) v p1 (i 1) (i 11)))\n      (= (w2 i64) (l.add w (i 16)))\n", xa_air_opt_bw_st_rd(
    "ld1",
    "w2",
    "c2",
    "ld2",
    "p2",
    "x2",
    "      (= (t0 f64) (l.fadd x1 x2))\n      (jump jn t0))\n"
  ), "    (block jn ((y f64))\n      (= (t1 f64) (l.fadd x0 y))\n      (ret t1))\n", tl);
}

/// Soundness fixtures, three-lane windows: `bw_rv` over a value with only a `(kind vec)` fact (a raw struct has no
/// length at +3), `bw_ft` whose first word is the `l.val.bits` of an `l.fix.word` without `tag0` (`and -8`, so not
/// the raw word `r` the other lanes add to) and `bw_ft0` the same with `tag0`, and `bw_pb` taking the bits of a value
/// that may be a pointer through two `l.val.bits` (a moving GC may change them in between, so no shared root).
[[nodiscard]] AlVal xa_air_opt_bw_st_src2() {
  const auto tl = "    (block oob () (attrs cold)\n      (trap (sym bounds))))\n";
  const auto nl = "      (= (n i64) (l.load (type i64) v (i 3)))\n      (= (l i64) (l.shl n (i 3)))\n";
  return al_cat(xa_air_opt_bw_st_fhd("bw_rv", "(v val ((kind vec))) (b val (fix))"), "      (= (w i64) (l.val.bits b))\n", nl, xa_air_opt_bw_st_lanes("w", "w"), tl, xa_air_opt_bw_st_fhd("bw_ft", "(v val ((kind f64-vec))) (r i64)"), "      (= (f val) (l.fix.word r))\n      (= (u i64) (l.val.bits f))\n", nl, xa_air_opt_bw_st_lanes("u", "r"), tl, xa_air_opt_bw_st_fhd("bw_ft0", "(v val ((kind f64-vec))) (r i64)"), "      (= (f val) (l.fix.word r) (attr tag0 t))\n      (= (u i64) (l.val.bits f))\n", nl, xa_air_opt_bw_st_lanes("u", "r"), tl, xa_air_opt_bw_st_fhd("bw_pb", "(v val ((kind f64-vec))) (q val)"), "      (= (u i64) (l.val.bits q))\n      (= (r i64) (l.val.bits q))\n", nl, xa_air_opt_bw_st_lanes("u", "r"), tl);
}

/// Header and entry block line of fixture `name` with parameters `ps`.
[[nodiscard]] AlVal xa_air_opt_bw_st_fhd(auto name, auto ps) {
  return al_cat("  (func ", name, " (", ps, ") -> (f64)\n    (attrs (effects read trap noreturn) loop-opt)\n    (block entry (", ps, ")\n");
}

/// Fixture `bw_ent` (Opus R113): the entry block is the header of a self-tail loop whose back edge passes `v` for `u`,
/// so `u` holds the caller's vector on the first trip. Lanes b and b+1 of `v` and lane b+2 of `u` must not form one
/// window, whose guard would test b+2 against `v`'s count and drop `u`'s own check.
[[nodiscard]] AlVal xa_air_opt_bw_st_src3() {
  return al_cat("  (func bw_ent ((v val ((kind f64-vec))) (u val ((kind f64-vec))) (b val (fix))) -> (f64)\n", "    (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((v val ((kind f64-vec))) (u val ((kind f64-vec))) (b val (fix)))\n", "      (= (w i64) (l.val.bits b))\n      (= (n i64) (l.load (type i64) v (i 3)))\n      (= (l i64) (l.shl n (i 3)))\n", xa_air_opt_bw_st_rd(
    "entry",
    "w",
    "c0",
    "ld0",
    "p0",
    "x0",
    "      (= (w1 i64) (l.add w (i 8)))\n"
  ), xa_air_opt_bw_st_rd(
    "ld0",
    "w1",
    "c1",
    "ld1",
    "p1",
    "x1",
    "      (= (w2 i64) (l.add w (i 16)))\n"
  ), "      (= (m i64) (l.load (type i64) u (i 3)))\n      (= (k i64) (l.shl m (i 3)))\n", "      (= (c2 b1) (l.ult w2 k))\n      (br c2 (ld2 w2) urb))\n", "    (block urb () (attrs cold)\n      (= (urbr i64) (l.sar w2 (i 3)))\n      (= (urbs i64) (l.add urbr m))\n", "      (= (urbk b1) (l.ult urbs m))\n      (= (urbo i64) (l.shl urbs (i 3)))\n      (br urbk (ld2 urbo) oob))\n", "    (block ld2 ((p2 i64))\n      (= (x2 f64) (l.loadx (type f64) u p2 (i 1) (i 11)))\n", "      (= (t0 f64) (l.fadd x1 x2))\n      (= (t1 f64) (l.fadd x0 t0))\n      (= (c3 b1) (l.lt w (i 0)))\n", "      (br c3 back done))\n    (block back ()\n      (jump entry v v b))\n    (block done ()\n      (ret t1))\n", "    (block oob () (attrs cold)\n      (trap (sym bounds))))\n");
}

/// Diamond string float load steps `i`..7 at constant offsets 1+8*i (cold arms join with no shared trap block).
[[nodiscard]] AlVal xa_air_opt_bw_st_abs_rds(int64_t i, auto acc) {
  if (i >= int64_t{8}) {
    return acc;
  } else {
    const auto k = al_str(i);
    return xa_air_opt_bw_st_abs_rds(
      al_fx_add(i, int64_t{1}),
      al_cat(acc, "      (= (c", k, " b1) (l.ult (i ", al_str(al_fx_add(int64_t{1}, al_fx_mul(i, int64_t{8}))), ") n))\n", "      (br c", k, " ld", k, " sl", k, "))\n", "    (block ld", k, " ()\n      (= (x", k, " f64) (l.load (type f64) s (i ", al_str(al_fx_add(int64_t{15}, al_fx_mul(i, int64_t{8}))), ")))\n      (jump jn", k, " x", k, "))\n", "    (block sl", k, " () (attrs cold)\n      (= (z", k, " f64) (l.bitcast (type f64) (i 0)))\n      (jump jn", k, " z", k, "))\n", "    (block jn", k, " ((v", k, " f64))\n")
    );
  }
}

/// Fixture `bw_abs`: 8 diamond string float loads with no shared trap block before a branch into an absorbed return
/// block reading 7 live-out f64 values; `m = ld7` is the recheck fallback once `jn7` and `done` fail f64 crowding, so
/// `same-rset` must keep the absorbed block in `rl` for `zcheck-blks` to reject it before `jn0` versions the tail.
[[nodiscard]] AlVal xa_air_opt_bw_st_src4() {
  return al_cat("  (func bw_abs ((s val ((kind string)))) -> (f64)\n", "    (attrs (effects read) loop-opt)\n", "    (block entry ((s val ((kind string))))\n      (= (n i64) (l.load (type i64) s (i 6)))\n", xa_air_opt_bw_st_abs_rds(int64_t{0}, ""), "      (= (eq7 b1) (l.fcmp (sym oeq) v7 v7))\n      (br eq7 (done v7) alt))\n", "    (block alt ()\n      (= (za f64) (l.bitcast (type f64) (i 0)))\n      (jump done za))\n", "    (block done ((vy f64))\n", "      (= (s0 f64) (l.fadd v0 v1))\n      (= (s1 f64) (l.fadd s0 v2))\n      (= (s2 f64) (l.fadd s1 v3))\n", "      (= (s3 f64) (l.fadd s2 v4))\n      (= (s4 f64) (l.fadd s3 v5))\n      (= (s5 f64) (l.fadd s4 v6))\n", "      (= (s6 f64) (l.fadd s5 vy))\n      (ret s6)))\n");
}

/// Blocks reading lane words `w0`, `w`+8 and `w`+16 of `v` from the entry block on and returning their sum.
[[nodiscard]] AlVal xa_air_opt_bw_st_lanes(auto w0, auto w) {
  return al_cat(xa_air_opt_bw_st_rd(
    "entry",
    w0,
    "c0",
    "ld0",
    "p0",
    "x0",
    al_cat("      (= (w1 i64) (l.add ", w, " (i 8)))\n")
  ), xa_air_opt_bw_st_rd(
    "ld0",
    "w1",
    "c1",
    "ld1",
    "p1",
    "x1",
    al_cat("      (= (w2 i64) (l.add ", w, " (i 16)))\n")
  ), xa_air_opt_bw_st_rd(
    "ld1",
    "w2",
    "c2",
    "ld2",
    "p2",
    "x2",
    "      (= (t0 f64) (l.fadd x1 x2))\n      (= (t1 f64) (l.fadd x0 t0))\n      (ret t1))\n"
  ));
}

/// Unit checks: names holding the old separator spell distinct keys, a `(bits x)` root differs from an SSA name
/// spelled as its printed form, a merge parameter drops a `len-of` fact naming a region value that is no live-out, and
/// a `len-of` fact operand (`imm-fact`) counts as a use and is renamed.
[[nodiscard]] AlVal xa_air_opt_bw_st_units() {
  const auto s1 = al_list(
    int64_t{0},
    "c",
    nullptr,
    nullptr,
    "a|wt",
    al_sym("w"),
    true,
    "b",
    int64_t{0},
    "l"
  );
  const auto s2 = al_list(
    int64_t{0},
    "c",
    nullptr,
    nullptr,
    "a",
    al_sym("w"),
    true,
    "wt|b",
    int64_t{0},
    "l"
  );
  const auto s3 = al_list(
    int64_t{0},
    "c",
    nullptr,
    nullptr,
    "a",
    al_sym("w"),
    true,
    al_list(al_sym("bits"), "x"),
    int64_t{0},
    "l"
  );
  const auto s4 = al_list(
    int64_t{0},
    "c",
    nullptr,
    nullptr,
    "a",
    al_sym("w"),
    true,
    al_str(al_list(al_sym("bits"), "x")),
    int64_t{0},
    "l"
  );
  const auto dm = al_put(al_put(AlMap{}, "x", true), "y", true);
  const auto mren = al_put(AlMap{}, "y", al_list(al_sym("var"), "mpy"));
  return al_list(
    xa_air_opt_licm_st_check(
      (!(al_equal(xa_air_opt_bw_key(s1), xa_air_opt_bw_key(s2)))),
      "bw-key-injective"
    ),
    xa_air_opt_licm_st_check(
      (!(al_equal(xa_air_opt_bw_key(s3), xa_air_opt_bw_key(s4)))),
      "bw-key-bits-root"
    ),
    xa_air_opt_licm_st_check(
      (!(al_equal(xa_air_opt_bw_skey(s3), xa_air_opt_bw_skey(s4)))),
      "bw-skey-bits-root"
    ),
    xa_air_opt_licm_st_check(
      al_equal(xa_air_opt_bw_merge_facts(
        al_list(al_list("len-of", "x"), al_list("len-of", "y"), al_list("len-of", "z")),
        mren,
        dm,
        nullptr
      ), al_list(al_list("len-of", "y"), al_list("len-of", "z"))),
      "bw-merge-drops-region-len-of"
    ),
    xa_air_opt_licm_st_check(
      al_equal(xa_air_opt_bw_op_uses(al_list(al_sym("imm-fact"), al_list("len-of", "x")), dm, nullptr), al_list("x")),
      "bw-imm-fact-use"
    ),
    xa_air_opt_licm_st_check(
      al_equal(xa_air_opt_bw_ren_op(al_list(al_sym("imm-fact"), al_list("len-of", "y")), mren, AlMap{}), al_list(al_sym("imm-fact"), al_list("len-of", "mpy"))),
      "bw-imm-fact-ren"
    )
  );
}

/// Count of `op` instructions in the non-cold blocks of function `fname` of module `m`, or -1 when it is missing.
[[nodiscard]] AlVal xa_air_opt_bw_st_hot(auto m, auto fname, auto op) {
  const auto fn = xa_air_opt_licm_st_find_fn(m, fname);
  if (al_is_null(fn)) {
    return int64_t{-1};
  } else {
    return xa_air_opt_bw_st_hot_blks(xa_air_fn_blocks(fn), int64_t{0}, op, int64_t{0});
  }
}

/// Loop of xa-air-opt-bw-st-hot over the blocks from `b`.
[[nodiscard]] AlVal xa_air_opt_bw_st_hot_blks(std::vector<AlVal> blocks, int64_t b, auto op, int64_t acc) {
  if (b >= al_len(blocks)) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    return xa_air_opt_bw_st_hot_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      op,
      [&]() -> AlVal {
        if (al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))) {
          return acc;
        } else {
          return xa_air_opt_loop_st_nop_insts(
            xa_air_blk_insts(blk),
            int64_t{0},
            al_len(xa_air_blk_insts(blk)),
            op,
            acc
          );
        }
      }()
    );
  }
}

/// Module `m` with xa-air-opt-bw-fn applied to every function.
[[nodiscard]] AlVal xa_air_opt_bw_st_mod(auto m) {
  return xa_air_mk_mod(
    xa_air_mod_name(m),
    xa_air_mod_data(m),
    xa_air_opt_bw_st_fns(xa_air_mod_funcs(m), nullptr),
    xa_air_mod_attrs(m)
  );
}

/// xa-air-opt-bw-fn over the functions `fns`.
[[nodiscard]] AlVal xa_air_opt_bw_st_fns(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_bw_st_fns(al_tail(fns), al_cons(xa_air_opt_bw_fn(al_head(fns)), acc));
  }
}

/// Window self-test (part of xa-air-opt-lv-selftest): the fixtures verify before and after the pass, three reads keep
/// two hot checks (the head's and one guard), two reads stay as they were, a descending window adds a sign test, a
/// window whose slow arm joins later still verifies, the soundness fixtures (xa-air-opt-bw-st-src2) keep all three
/// checks but `bw_ft0`, `bw_ent` keeps all three (xa-air-opt-bw-st-src3), `bw_abs` rejects the invalid absorbed-exit
/// fallback and versions its 7-load tail to 3 hot checks (xa-air-opt-bw-st-src4), and the unit checks hold
/// (xa-air-opt-bw-st-units). Returns the failing check names.
[[nodiscard]] AlVal xa_air_opt_bw_selftest() {
  const auto pr = xa_air_parse_str(al_cat("(air-module bw_st (attrs privileged)\n", xa_air_opt_bw_st_src(), xa_air_opt_bw_st_src2(), xa_air_opt_bw_st_src3(), xa_air_opt_bw_st_src4(), ")\n"));
  if (al_truthy(xa_air_err_p(pr))) {
    return al_list(al_cat("bw-parse: ", al_str(al_tail(pr))));
  } else {
    const auto m = xa_air_opt_bw_st_mod(al_tail(pr));
    return xa_air_opt_licm_st_fails(
      al_list(
        xa_air_opt_licm_st_check(
          (!(al_is_null(al_head(xa_air_verify_mod_opts(al_tail(pr), true))))),
          "bw-fixture-verify"
        ),
        xa_air_opt_licm_st_check(
          (!(al_is_null(al_head(xa_air_verify_mod_opts(m, true))))),
          "bw-out-verify"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_opt_bw_st_hot(al_tail(pr), "bw_xyz", "l.ult") == int64_t{3}),
          "bw-xyz-before"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_opt_bw_st_hot(m, "bw_xyz", "l.ult") == int64_t{2}),
          "bw-xyz-two-hot-checks"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_opt_bw_st_hot(m, "bw_two", "l.ult") == int64_t{2}),
          "bw-two-kept"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_opt_loop_st_n(m, "bw_two", "l.ult") == int64_t{4}),
          "bw-two-unversioned"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_opt_bw_st_hot(m, "bw_desc", "l.ult") == int64_t{1}),
          "bw-desc-one-ult"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_opt_bw_st_hot(m, "bw_desc", "l.ge") == int64_t{1}),
          "bw-desc-sign"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_opt_bw_st_hot(m, "bw_join", "l.ult") == int64_t{2}),
          "bw-join-versioned"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_opt_bw_st_hot(m, "bw_rv", "l.ult") == int64_t{3}),
          "bw-rv-kind-vec-kept"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_opt_bw_st_hot(m, "bw_ft", "l.ult") == int64_t{3}),
          "bw-ft-untagged-kept"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_opt_bw_st_hot(m, "bw_ft0", "l.ult") == int64_t{2}),
          "bw-ft0-tag0-versioned"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_opt_bw_st_hot(m, "bw_pb", "l.ult") == int64_t{3}),
          "bw-pb-pointer-bits-kept"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_opt_bw_st_hot(m, "bw_ent", "l.ult") == int64_t{3}),
          "bw-ent-entry-param-own-root"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_opt_bw_st_hot(m, "bw_abs", "l.ult") == int64_t{3}),
          "bw-abs-safe-tail-versioned"
        )
      ),
      xa_air_opt_licm_st_fails(xa_air_opt_bw_st_units(), nullptr)
    );
  }
}

/// True when `op` is a pure privileged address-computation op safe to duplicate across unroll steps (never `l.alloca` or I/O).
// local
[[nodiscard]] AlVal xa_air_opt_su_priv_addr_op_p(auto op) {
  return (al_equal(op, "l.ptr.add") ||
    al_equal(op, "l.ptr.to.i64") ||
    al_equal(op, "l.i64.to.ptr") ||
    al_equal(op, "l.sym.addr") ||
    al_equal(op, "l.val.from.i64"));
}

/// True when `ins` is a pure scalar/address op or plain non-volatile/non-atomic `l.load` safe to clone across steps.
// local
[[nodiscard]] AlVal xa_air_opt_su_inst_ok_p(auto ins) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto attrs = xa_air_inst_attrs(ins);
  const auto facts = xa_air_inst_facts(ins);
  const auto ds = xa_air_inst_dsts(ins);
  const auto info = xa_air_op_info(op);
  return al_and(
    al_is_pair(ds),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_tail(ds)),
        [&]() -> AlVal {
          return al_and(
            al_is_null(facts),
            [&]() -> AlVal {
              return al_and(
                al_is_null(attrs),
                [&]() -> AlVal {
                  return al_and(
                    (!al_is_null(info)),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(al_nth(int64_t{0}, info), "l"),
                        [&]() -> AlVal {
                          return al_and(
                            ((al_nth(int64_t{4}, info) & int64_t{510}) == int64_t{0}),
                            [&]() -> AlVal {
                              return al_and(
                                ((al_nth(int64_t{5}, info) & int64_t{1007}) == int64_t{0}),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_or(
                                      ((al_nth(int64_t{5}, info) & int64_t{1024}) == int64_t{0}),
                                      [&]() -> AlVal {
                                        return xa_air_opt_su_priv_addr_op_p(op);
                                      }
                                    ),
                                    [&]() -> AlVal {
                                      return (!(al_equal(op, "l.tc.load")));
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

/// Constant non-negative byte offset (`0..1048576`) of `(l.add g c)` or `(l.load ty ptr c)` for disp8 unroll sizing.
// local
[[nodiscard]] AlVal xa_air_opt_su_inst_off(auto ins, auto g) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto as = xa_air_inst_args(ins);
  if (al_equal(op, "l.add") && al_is_pair(as) && al_is_pair(al_tail(as))) {
    const auto a = al_head(as);
    const auto b = al_nth(int64_t{1}, as);
    if (al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(a), g) &&
      al_eq(xa_air_v_op_tag(b), al_sym("imm-i")) &&
      al_is_int(xa_air_v_op_arg1(b)) &&
      (!al_is_f64(xa_air_v_op_arg1(b))) &&
      (xa_air_v_op_arg1(b) >= int64_t{0})) {
      if (xa_air_v_op_arg1(b) > int64_t{1048576}) {
        return int64_t{1048576};
      } else {
        return xa_air_v_op_arg1(b);
      }
    } else if (al_eq(xa_air_v_op_tag(b), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(b), g) &&
      al_eq(xa_air_v_op_tag(a), al_sym("imm-i")) &&
      al_is_int(xa_air_v_op_arg1(a)) &&
      (!al_is_f64(xa_air_v_op_arg1(a))) &&
      (xa_air_v_op_arg1(a) >= int64_t{0})) {
      if (xa_air_v_op_arg1(a) > int64_t{1048576}) {
        return int64_t{1048576};
      } else {
        return xa_air_v_op_arg1(a);
      }
    } else {
      return int64_t{0};
    }
  } else if (al_equal(op, "l.load") &&
    al_is_pair(as) &&
    al_is_pair(al_tail(as)) &&
    al_is_pair(al_tail(al_tail(as))) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
    al_is_int(xa_air_v_op_arg1(al_nth(int64_t{2}, as))) &&
    (!(al_is_f64(xa_air_v_op_arg1(al_nth(int64_t{2}, as))))) &&
    (xa_air_v_op_arg1(al_nth(int64_t{2}, as)) >= int64_t{0})) {
    const auto k = xa_air_v_op_arg1(al_nth(int64_t{2}, as));
    if (k > int64_t{1048576}) {
      return int64_t{1048576};
    } else {
      return k;
    }
  } else {
    return int64_t{0};
  }
}

/// Checks all instructions of body `B` for scan-unroll eligibility and records max constant byte offset (`>= 0`).
// local
[[nodiscard]] AlVal xa_air_opt_su_body_scan(std::vector<AlVal> insts, int64_t i, int64_t n, auto g, int64_t max_off) {
  if (i >= n) {
    return max_off;
  } else {
    const auto ins = al_vec_ref(insts, i);
    if (!al_truthy(xa_air_opt_su_inst_ok_p(ins))) {
      return int64_t{-1};
    } else {
      const auto off = xa_air_opt_su_inst_off(ins, g);
      return xa_air_opt_su_body_scan(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        g,
        al_if((off > max_off), [&]() { return off; }, [&]() { return max_off; })
      );
    }
  }
}

/// Checks a single simple operand (non-blk-ref) against `def-set` and `g`.
// local
[[nodiscard]] AlVal xa_air_opt_su_simple_ok_p(auto op, auto def_set, auto g, auto allow_g) {
  if (al_is_pair(op) && al_eq(al_head(op), al_sym("var"))) {
    const auto vn = al_nth(int64_t{1}, op);
    return al_and(
      (!(al_has(def_set, vn))),
      [&]() -> AlVal {
        return al_or(allow_g, [&]() -> AlVal { return (!(al_equal(vn, g))); });
      }
    );
  } else {
    return true;
  }
}

/// Tail-recursively checks a flat list of simple operands against `def-set` and `g`.
// local
[[nodiscard]] AlVal xa_air_opt_su_simple_list_ok_p(auto xs, auto def_set, auto g, auto allow_g) {
  if (!al_is_pair(xs)) {
    return true;
  } else if (!(al_truthy(xa_air_opt_su_simple_ok_p(al_head(xs), def_set, g, allow_g)))) {
    return nullptr;
  } else {
    return xa_air_opt_su_simple_list_ok_p(al_tail(xs), def_set, g, allow_g);
  }
}

/// Tail-recursively checks an instruction or terminator operand list (including `blk-ref` and `sw-arm` arg lists).
// local
[[nodiscard]] AlVal xa_air_opt_su_ops_ok_p(auto ops, auto def_set, auto g, auto allow_g) {
  if (!al_is_pair(ops)) {
    return true;
  } else {
    const auto o = al_head(ops);
    const auto ok = [&]() -> AlVal {
      if (!al_is_pair(o)) {
        return true;
      } else if (al_eq(al_head(o), al_sym("blk-ref"))) {
        return xa_air_opt_su_simple_list_ok_p(al_nth(int64_t{2}, o), def_set, g, allow_g);
      } else if (al_eq(al_head(o), al_sym("sw-arm"))) {
        const auto br = al_nth(int64_t{2}, o);
        if (al_is_pair(br) && al_eq(al_head(br), al_sym("blk-ref"))) {
          return xa_air_opt_su_simple_list_ok_p(al_nth(int64_t{2}, br), def_set, g, allow_g);
        } else {
          return true;
        }
      } else {
        return xa_air_opt_su_simple_ok_p(o, def_set, g, allow_g);
      }
    }();
    if (al_truthy(ok)) {
      return xa_air_opt_su_ops_ok_p(al_tail(ops), def_set, g, allow_g);
    } else {
      return nullptr;
    }
  }
}

/// Checks all instructions of one block for disallowed external uses of loop-local SSA names or `g`.
// local
[[nodiscard]] AlVal xa_air_opt_su_blk_uses_ok_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto def_set, auto g, auto allow_g) {
  if (i >= n) {
    return true;
  } else if (al_truthy(xa_air_opt_su_ops_ok_p(xa_air_inst_args(al_vec_ref(insts, i)), def_set, g, allow_g))) {
    return xa_air_opt_su_blk_uses_ok_p(insts, al_fx_add(i, int64_t{1}), n, def_set, g, allow_g);
  } else {
    return nullptr;
  }
}

/// Verifies no block outside `{h, b, l}` uses any value in `def-set`, and every external use of `g` lies in `dom(e)`.
// local
[[nodiscard]] AlVal xa_air_opt_su_ext_ok_p(std::vector<AlVal> blocks, int64_t i, int64_t nb, auto h, auto b, auto l, auto e, auto idom, auto def_set, auto g) {
  if (i >= nb) {
    return true;
  } else if ((i == h) || (i == b) || (i == l)) {
    return xa_air_opt_su_ext_ok_p(
      blocks,
      al_fx_add(i, int64_t{1}),
      nb,
      h,
      b,
      l,
      e,
      idom,
      def_set,
      g
    );
  } else {
    const auto blk = al_vec_ref(blocks, i);
    const auto insts = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto allow_g = xa_air_v_dom_p(e, i, idom);
    if (al_truthy(xa_air_opt_su_blk_uses_ok_p(insts, int64_t{0}, al_len(insts), def_set, g, allow_g)) &&
      (al_is_null(tm) ||
        al_truthy(xa_air_opt_su_ops_ok_p(xa_air_term_args(tm), def_set, g, allow_g)))) {
      return xa_air_opt_su_ext_ok_p(
        blocks,
        al_fx_add(i, int64_t{1}),
        nb,
        h,
        b,
        l,
        e,
        idom,
        def_set,
        g
      );
    } else {
      return nullptr;
    }
  }
}

/// Collects all single-dst SSA names defined in `insts[i..n)` into set `m`.
// local
[[nodiscard]] AlVal xa_air_opt_su_add_defs(std::vector<AlVal> insts, int64_t i, int64_t n, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ds = xa_air_inst_dsts(al_vec_ref(insts, i));
    return xa_air_opt_su_add_defs(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_is_pair(ds), [&]() { return al_put(m, xa_air_v_dst_name(al_head(ds)), true); }, [&]() { return m; })
    );
  }
}

/// Checks every predecessor of `h` other than `l` is not dominated by `h` (so `l` is the sole backedge).
// local
[[nodiscard]] AlVal xa_air_opt_su_sole_be_p(auto ps, auto h, auto l, auto idom) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_head(ps) == l) {
    return xa_air_opt_su_sole_be_p(al_tail(ps), h, l, idom);
  } else if (al_truthy(xa_air_v_dom_p(h, al_head(ps), idom))) {
    return nullptr;
  } else {
    return xa_air_opt_su_sole_be_p(al_tail(ps), h, l, idom);
  }
}

/// Recognizes a 3-block counted early-exit scan loop `(H, B, L)` at header `h`, returning a plan vector or nil.
// local
[[nodiscard]] AlVal xa_air_opt_su_match(int64_t h, auto blocks, auto blkidx, auto pred_cnt, auto preds_m, auto idom) {
  const auto hblk = al_vec_ref(blocks, h);
  const auto hattrs = xa_air_blk_attrs(hblk);
  const auto hparams = xa_air_blk_params(hblk);
  const auto hinsts = xa_air_blk_insts(hblk);
  const auto htm = xa_air_blk_term(hblk);
  if (!((h > int64_t{0}) &&
    al_truthy(xa_air_opt_tags_has_p(hattrs, "loop-header")) &&
    (!(al_truthy(xa_air_opt_tags_has_p(hattrs, "cold")))) &&
    (!(al_truthy(xa_air_opt_tags_has_p(hattrs, "handler")))) &&
    al_is_pair(hparams) &&
    al_is_null(al_tail(hparams)) &&
    al_equal(al_str(xa_air_v_param_type(al_head(hparams))), "i64") &&
    al_is_null(xa_air_v_param_facts(al_head(hparams))) &&
    (al_len(hinsts) == int64_t{1}) &&
    (!al_is_null(htm)) &&
    al_equal(al_str(xa_air_term_op(htm)), "br"))) {
    return nullptr;
  } else {
    const auto g = xa_air_v_param_name(al_head(hparams));
    const auto hi0 = al_at_c<0>(hinsts);
    const auto hop = al_str(xa_air_inst_op(hi0));
    const auto has = xa_air_inst_args(hi0);
    const auto hds = xa_air_inst_dsts(hi0);
    const auto htargs = xa_air_term_args(htm);
    const auto inv_h = (al_equal(hop, "l.gt") || al_equal(hop, "l.ge"));
    const auto ok_h = al_and(
      al_or(
        al_equal(hop, "l.le"),
        [&]() -> AlVal {
          return al_or(al_equal(hop, "l.lt"), [&]() -> AlVal { return inv_h; });
        }
      ),
      [&]() -> AlVal {
        return al_and(
          al_is_null(xa_air_inst_attrs(hi0)),
          [&]() -> AlVal {
            return al_and(
              al_is_null(xa_air_inst_facts(hi0)),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(hds),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_null(al_tail(hds)),
                      [&]() -> AlVal {
                        return al_and(
                          al_is_pair(has),
                          [&]() -> AlVal {
                            return al_and(
                              al_is_pair(al_tail(has)),
                              [&]() -> AlVal {
                                return al_and(
                                  al_eq(xa_air_v_op_tag(al_head(has)), al_sym("var")),
                                  [&]() -> AlVal {
                                    return al_and(
                                      al_equal(xa_air_v_op_arg1(al_head(has)), g),
                                      [&]() -> AlVal {
                                        return al_and(
                                          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, has)), al_sym("imm-i")),
                                          [&]() -> AlVal {
                                            return al_and(
                                              [&]() -> AlVal {
                                                const auto lim = xa_air_v_op_arg1(al_nth(int64_t{1}, has));
                                                return (al_is_int(lim) &&
                                                  (!al_is_f64(lim)) &&
                                                  (lim >= int64_t{-4611686018427387904LL}) &&
                                                  (lim <= int64_t{4611686018427387903LL}));
                                              }(),
                                              [&]() -> AlVal {
                                                return (al_eq(xa_air_v_op_tag(al_head(htargs)), al_sym("var")) &&
                                                  al_equal(xa_air_v_op_arg1(al_head(htargs)), xa_air_v_dst_name(al_head(hds))));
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
    const auto bref = [&]() -> AlVal {
      if (al_truthy(ok_h)) {
        if (al_truthy(inv_h)) {
          return al_nth(int64_t{2}, htargs);
        } else {
          return al_nth(int64_t{1}, htargs);
        }
      } else {
        return nullptr;
      }
    }();
    const auto bid = [&]() -> AlVal {
      if (al_truthy(bref) &&
        al_eq(xa_air_v_op_tag(bref), al_sym("blk-ref")) &&
        al_is_null(xa_air_v_op_arg2(bref))) {
        return al_get(blkidx, xa_air_v_op_arg1(bref));
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(bid) || (bid == h) || (!(al_equal(al_get(pred_cnt, bid), int64_t{1})))) {
      return nullptr;
    } else {
      return xa_air_opt_su_match_body(
        h,
        bid,
        g,
        hop,
        xa_air_v_op_arg1(al_nth(int64_t{1}, has)),
        inv_h,
        blocks,
        blkidx,
        pred_cnt,
        preds_m,
        idom
      );
    }
  }
}

/// Completes scan-loop pattern matching on body `b`, latch `l`, and early-exit `e`.
// local
[[nodiscard]] AlVal xa_air_opt_su_match_body(int64_t h, int64_t b, auto g, auto hop, auto lim, auto inv_h, auto blocks, auto blkidx, auto pred_cnt, auto preds_m, auto idom) {
  const auto bblk = al_vec_ref(blocks, b);
  const auto binsts = xa_air_blk_insts(bblk);
  const auto bn = al_len(binsts);
  const auto btm = xa_air_blk_term(bblk);
  const auto battrs = xa_air_blk_attrs(bblk);
  const auto max_off = [&]() -> AlVal {
    if (al_is_null(xa_air_blk_params(bblk)) &&
      (bn >= int64_t{1}) &&
      (bn <= int64_t{16}) &&
      (!(al_truthy(xa_air_opt_tags_has_p(battrs, "cold")))) &&
      (!(al_truthy(xa_air_opt_tags_has_p(battrs, "handler")))) &&
      (!(al_truthy(xa_air_opt_tags_has_p(battrs, "loop-header")))) &&
      (!al_is_null(btm)) &&
      al_equal(al_str(xa_air_term_op(btm)), "br")) {
      return xa_air_opt_su_body_scan(binsts, int64_t{0}, bn, g, int64_t{0});
    } else {
      return int64_t{-1};
    }
  }();
  if (max_off < int64_t{0}) {
    return nullptr;
  } else {
    const auto btargs = xa_air_term_args(btm);
    const auto t1 = al_nth(int64_t{1}, btargs);
    const auto f1 = al_nth(int64_t{2}, btargs);
    const auto tid1 = al_if((al_eq(xa_air_v_op_tag(t1), al_sym("blk-ref")) && al_is_null(xa_air_v_op_arg2(t1))), [&]() { return al_get(blkidx, xa_air_v_op_arg1(t1)); }, [&]() { return nullptr; });
    const auto fid1 = al_if((al_eq(xa_air_v_op_tag(f1), al_sym("blk-ref")) && al_is_null(xa_air_v_op_arg2(f1))), [&]() { return al_get(blkidx, xa_air_v_op_arg1(f1)); }, [&]() { return nullptr; });
    const auto hname = xa_air_blk_name(al_vec_ref(blocks, h));
    const auto l_t = al_and(
      (!al_is_null(tid1)),
      [&]() -> AlVal {
        return al_and(
          (!(tid1 == h)),
          [&]() -> AlVal {
            return al_and(
              (!(tid1 == b)),
              [&]() -> AlVal {
                return al_and(
                  al_equal(al_get(pred_cnt, tid1), int64_t{1}),
                  [&]() -> AlVal {
                    return xa_air_opt_su_latch_step(al_vec_ref(blocks, tid1), hname, g);
                  }
                );
              }
            );
          }
        );
      }
    );
    const auto l_f = al_and(
      (!al_truthy(l_t)),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(fid1)),
          [&]() -> AlVal {
            return al_and(
              (!(fid1 == h)),
              [&]() -> AlVal {
                return al_and(
                  (!(fid1 == b)),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(al_get(pred_cnt, fid1), int64_t{1}),
                      [&]() -> AlVal {
                        return xa_air_opt_su_latch_step(al_vec_ref(blocks, fid1), hname, g);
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
    const auto step = al_if(al_truthy(l_t), [&]() { return l_t; }, [&]() { return l_f; });
    const auto l_on_t = (!al_is_null(l_t));
    const auto l = al_if(al_truthy(l_on_t), [&]() { return tid1; }, [&]() { return fid1; });
    const auto eeref = al_if(al_truthy(l_on_t), [&]() { return f1; }, [&]() { return t1; });
    const auto e = al_if((al_truthy(step) && al_eq(xa_air_v_op_tag(eeref), al_sym("blk-ref"))), [&]() { return al_get(blkidx, xa_air_v_op_arg1(eeref)); }, [&]() { return nullptr; });
    if (al_is_null(step) ||
      al_is_null(e) ||
      (e == h) ||
      (e == b) ||
      (e == l) ||
      (!(al_equal(al_get(pred_cnt, e), int64_t{1}))) ||
      (!(al_truthy(xa_air_opt_su_sole_be_p(al_get(preds_m, h), h, l, idom))))) {
      return nullptr;
    } else {
      const auto uf = [&]() -> AlVal {
        if ((bn <= int64_t{12}) && (((int64_t{3} * step) + max_off) <= int64_t{127})) {
          return int64_t{4};
        } else if ((step + max_off) <= int64_t{127}) {
          return int64_t{2};
        } else {
          return int64_t{0};
        }
      }();
      const auto defs0 = xa_air_opt_su_add_defs(
        xa_air_blk_insts(al_vec_ref(blocks, h)),
        int64_t{0},
        int64_t{1},
        AlMap{}
      );
      const auto bdefs = xa_air_opt_su_add_defs(binsts, int64_t{0}, bn, AlMap{});
      const auto defs1 = xa_air_opt_su_add_defs(binsts, int64_t{0}, bn, defs0);
      const auto defs2 = xa_air_opt_su_add_defs(
        xa_air_blk_insts(al_vec_ref(blocks, l)),
        int64_t{0},
        int64_t{1},
        defs1
      );
      const auto bc = al_head(btargs);
      const auto bc_in_b = (al_eq(xa_air_v_op_tag(bc), al_sym("var")) && al_has(bdefs, xa_air_v_op_arg1(bc)));
      if ((uf == int64_t{0}) ||
        (!al_truthy(bc_in_b)) ||
        (!(al_truthy(xa_air_opt_su_blk_uses_ok_p(binsts, int64_t{0}, bn, defs0, "", true)))) ||
        (!(al_truthy(xa_air_opt_su_ops_ok_p(btargs, defs0, "", true)))) ||
        (!(al_truthy(xa_air_opt_su_ops_ok_p(xa_air_v_op_arg2(eeref), defs1, "", true)))) ||
        (!(al_truthy(xa_air_opt_su_ext_ok_p(
          al_narrow<std::vector<AlVal>>(blocks),
          int64_t{0},
          al_len(blocks),
          h,
          b,
          l,
          e,
          idom,
          defs2,
          g
        ))))) {
        return nullptr;
      } else {
        return std::vector<AlVal>{h, b, l, e, g, hop, lim, inv_h, step, l_on_t, eeref, uf};
      }
    }
  }
}

/// Returns positive step `S <= 64` if block `lblk` is a clean single-instruction latch `g2 = g + S; jump (hname g2)`.
// local
[[nodiscard]] AlVal xa_air_opt_su_latch_step(auto lblk, auto hname, auto g) {
  const auto li = xa_air_blk_insts(lblk);
  const auto ltm = xa_air_blk_term(lblk);
  const auto lattrs = xa_air_blk_attrs(lblk);
  if (!(al_is_null(xa_air_blk_params(lblk)) &&
    (al_len(li) == int64_t{1}) &&
    (!(al_truthy(xa_air_opt_tags_has_p(lattrs, "cold")))) &&
    (!(al_truthy(xa_air_opt_tags_has_p(lattrs, "handler")))) &&
    (!(al_truthy(xa_air_opt_tags_has_p(lattrs, "loop-header")))) &&
    (!al_is_null(ltm)) &&
    al_equal(al_str(xa_air_term_op(ltm)), "jump"))) {
    return nullptr;
  } else {
    const auto ins = al_at_c<0>(li);
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto tref = al_head(xa_air_term_args(ltm));
    const auto ta = al_if(al_eq(xa_air_v_op_tag(tref), al_sym("blk-ref")), [&]() { return xa_air_v_op_arg2(tref); }, [&]() { return nullptr; });
    if (al_equal(op, "l.add") &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_is_pair(as) &&
      al_is_pair(al_tail(as)) &&
      al_eq(xa_air_v_op_tag(tref), al_sym("blk-ref")) &&
      al_equal(xa_air_v_op_arg1(tref), hname) &&
      al_is_pair(ta) &&
      al_is_null(al_tail(ta)) &&
      al_eq(xa_air_v_op_tag(al_head(ta)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_head(ta)), xa_air_v_dst_name(al_head(ds)))) {
      const auto a = al_head(as);
      const auto b = al_nth(int64_t{1}, as);
      if (al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(a), g) &&
        al_eq(xa_air_v_op_tag(b), al_sym("imm-i")) &&
        al_is_int(xa_air_v_op_arg1(b)) &&
        (!al_is_f64(xa_air_v_op_arg1(b))) &&
        (xa_air_v_op_arg1(b) > int64_t{0}) &&
        (xa_air_v_op_arg1(b) <= int64_t{64})) {
        return xa_air_v_op_arg1(b);
      } else if (al_eq(xa_air_v_op_tag(b), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(b), g) &&
        al_eq(xa_air_v_op_tag(a), al_sym("imm-i")) &&
        al_is_int(xa_air_v_op_arg1(a)) &&
        (!al_is_f64(xa_air_v_op_arg1(a))) &&
        (xa_air_v_op_arg1(a) > int64_t{0}) &&
        (xa_air_v_op_arg1(a) <= int64_t{64})) {
        return xa_air_v_op_arg1(a);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Picks a fresh `su#<k>#` prefix unused by any block name in `blkidx` or SSA name in `valtbl`.
// local
[[nodiscard]] AlVal xa_air_opt_su_fresh_pfx(int64_t k, auto names) {
  const auto pfx = al_cat("su#", al_str(k), "#");
  if (al_truthy(xa_air_opt_su_pfx_free_p(names, pfx))) {
    return pfx;
  } else {
    return xa_air_opt_su_fresh_pfx(al_fx_add(k, int64_t{1}), names);
  }
}

/// True when no string in `names` begins with `pfx`.
// local
[[nodiscard]] AlVal xa_air_opt_su_pfx_free_p(auto names, auto pfx) {
  if (al_is_null(names)) {
    return true;
  } else if ((al_len(al_head(names)) >= al_len(pfx)) &&
    al_equal(al_sub(al_head(names), int64_t{0}, al_len(pfx)), pfx)) {
    return nullptr;
  } else {
    return xa_air_opt_su_pfx_free_p(al_tail(names), pfx);
  }
}

/// Clones body instructions `insts[i..n)` for unroll step `j` with `delta = j * step`, folding `g + c` directly.
/// Cloned defs use `spfx ++ "v#" ++ dn` and pass temporaries use `spfx ++ "t#*"`, so names never collide.
// local
[[nodiscard]] AlVal xa_air_opt_su_clone_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto g, auto g_u, int64_t delta, auto spfx, auto sm, auto acc, auto off_v) {
  if (i >= n) {
    return al_cons(xa_air_list_to_vec(al_reverse(acc)), sm);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto dn = xa_air_v_dst_name(al_head(ds));
    const auto ndn = al_cat(spfx, "v#", dn);
    const auto nds = al_list(al_list(ndn, xa_air_v_dst_type(al_head(ds)), nullptr));
    const auto as = xa_air_inst_args(ins);
    const auto sm1 = al_put(sm, dn, al_list(al_sym("var"), ndn));
    if ((delta > int64_t{0}) &&
      al_equal(op, "l.add") &&
      al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "i64") &&
      al_is_pair(as) &&
      al_is_pair(al_tail(as)) &&
      ((al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_head(as)), g) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
          al_is_int(xa_air_v_op_arg1(al_nth(int64_t{1}, as))) &&
          (!(al_is_f64(xa_air_v_op_arg1(al_nth(int64_t{1}, as))))) &&
          (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{-1048576}) &&
          (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{1048576})) ||
        (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), g) &&
          al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-i")) &&
          al_is_int(xa_air_v_op_arg1(al_head(as))) &&
          (!al_is_f64(xa_air_v_op_arg1(al_head(as)))) &&
          (xa_air_v_op_arg1(al_head(as)) >= int64_t{-1048576}) &&
          (xa_air_v_op_arg1(al_head(as)) <= int64_t{1048576})))) {
      const auto c = al_if(al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-i")), [&]() { return xa_air_v_op_arg1(al_head(as)); }, [&]() { return xa_air_v_op_arg1(al_nth(int64_t{1}, as)); });
      const auto nins = xa_air_mk_inst(
        nds,
        "l.add",
        al_list(al_list(al_sym("var"), g_u), al_list(al_sym("imm-i"), (c + delta))),
        nullptr,
        xa_air_inst_src(ins),
        nullptr
      );
      return xa_air_opt_su_clone_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        g,
        g_u,
        delta,
        spfx,
        sm1,
        al_cons(nins, acc),
        off_v
      );
    } else {
      const auto uses_g = ((delta > int64_t{0}) && (!(al_truthy(xa_air_opt_su_ops_ok_p(as, AlMap{}, g, nullptr)))));
      const auto need_off = al_and(uses_g, [&]() -> AlVal { return al_is_null(off_v); });
      const auto ov = al_if(al_truthy(need_off), [&]() { return al_cat(spfx, "t#g"); }, [&]() { return off_v; });
      const auto acc0 = [&]() -> AlVal {
        if (al_truthy(need_off)) {
          return al_cons(xa_air_mk_inst(
            al_list(al_list(ov, "i64", nullptr)),
            "l.add",
            al_list(al_list(al_sym("var"), g_u), al_list(al_sym("imm-i"), delta)),
            nullptr,
            xa_air_inst_src(ins),
            nullptr
          ), acc);
        } else {
          return acc;
        }
      }();
      const auto sm_cur = al_put(sm, g, al_list(
        al_sym("var"),
        al_if((delta > int64_t{0}), [&]() { return ov; }, [&]() { return g_u; })
      ));
      const auto nas = xa_air_opt_subst_ops(as, sm_cur, nullptr);
      const auto nins = xa_air_mk_inst(nds, op, nas, nullptr, xa_air_inst_src(ins), nullptr);
      return xa_air_opt_su_clone_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        g,
        g_u,
        delta,
        spfx,
        sm1,
        al_cons(nins, acc0),
        ov
      );
    }
  }
}

/// Builds unrolled step blocks `step_0..step_{U-1}` and early-exit stubs `exit_0..exit_{U-1}` in order.
// local
[[nodiscard]] AlVal xa_air_opt_su_build_steps(int64_t j, int64_t uf, auto plan, auto pfx, auto g_u, auto bblk, auto ename, auto acc) {
  if (j >= uf) {
    return al_reverse(acc);
  } else {
    const auto g = al_at_c<4>(plan);
    const auto step = al_at_c<8>(plan);
    const auto l_on_t = al_at_c<9>(plan);
    const auto eeref = al_at_c<10>(plan);
    const auto delta = al_fx_mul(j, step);
    const auto spfx = al_cat(pfx, al_str(j), "#");
    const auto bname = al_cat(spfx, "b");
    const auto exname = al_cat(spfx, "ex");
    const auto next_name = al_if((al_fx_add(j, int64_t{1}) < uf), [&]() { return al_cat(pfx, al_str(al_fx_add(j, int64_t{1})), "#b"); }, [&]() { return al_cat(pfx, "lat"); });
    const auto binsts = xa_air_blk_insts(bblk);
    const auto cr = xa_air_opt_su_clone_insts(
      binsts,
      int64_t{0},
      al_len(binsts),
      g,
      g_u,
      delta,
      spfx,
      AlMap{},
      nullptr,
      nullptr
    );
    const auto bcond = al_head(xa_air_term_args(xa_air_blk_term(bblk)));
    const auto nbcond = xa_air_opt_subst_op(bcond, al_tail(cr));
    const auto nref = al_list(al_sym("blk-ref"), next_name, nullptr);
    const auto exref = al_list(al_sym("blk-ref"), exname, nullptr);
    const auto bterm = xa_air_mk_term(
      "br",
      al_if(al_truthy(l_on_t), [&]() { return al_list(nbcond, nref, exref); }, [&]() { return al_list(nbcond, exref, nref); }),
      xa_air_term_src(xa_air_blk_term(bblk)),
      nullptr
    );
    const auto sblk = xa_air_mk_blk(int64_t{0}, bname, nullptr, al_head(cr), bterm, nullptr);
    const auto ge_nm = al_if((delta == int64_t{0}), [&]() { return g_u; }, [&]() { return al_cat(spfx, "t#ge"); });
    const auto ex_insts = [&]() -> AlVal {
      if (delta == int64_t{0}) {
        return std::vector<AlVal>{};
      } else {
        return std::vector<AlVal>{
          xa_air_mk_inst(
            al_list(al_list(ge_nm, "i64", nullptr)),
            "l.add",
            al_list(al_list(al_sym("var"), g_u), al_list(al_sym("imm-i"), delta)),
            nullptr,
            nullptr,
            nullptr
          ),
        };
      }
    }();
    const auto ee_args0 = xa_air_opt_subst_ops(
      xa_air_v_op_arg2(eeref),
      al_put(AlMap{}, g, al_list(al_sym("var"), ge_nm)),
      nullptr
    );
    const auto ex_term = xa_air_mk_term(
      "jump",
      al_list(
        al_list(
          al_sym("blk-ref"),
          ename,
          xa_append_fast(ee_args0, al_list(al_list(al_sym("var"), ge_nm)))
        )
      ),
      nullptr,
      nullptr
    );
    const auto exblk = xa_air_mk_blk(int64_t{0}, exname, nullptr, ex_insts, ex_term, nullptr);
    return xa_air_opt_su_build_steps(
      al_fx_add(j, int64_t{1}),
      uf,
      plan,
      pfx,
      g_u,
      bblk,
      ename,
      al_cons(exblk, al_cons(sblk, acc))
    );
  }
}

/// Retargets `blk-ref`s naming `old-name` to `new-name` inside terminator operand list `ops`.
// local
[[nodiscard]] AlVal xa_air_opt_su_retarget_ops(auto ops, auto old_name, auto new_name, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto o = al_head(ops);
    return xa_air_opt_su_retarget_ops(
      al_tail(ops),
      old_name,
      new_name,
      al_cons([&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(o), al_sym("blk-ref")) && al_equal(xa_air_v_op_arg1(o), old_name)) {
          return al_list(al_sym("blk-ref"), new_name, xa_air_v_op_arg2(o));
        } else if (al_eq(xa_air_v_op_tag(o), al_sym("sw-arm")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, o)), al_sym("blk-ref")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, o)), old_name)) {
          return al_list(
            al_sym("sw-arm"),
            al_nth(int64_t{1}, o),
            al_list(al_sym("blk-ref"), new_name, xa_air_v_op_arg2(al_nth(int64_t{2}, o)))
          );
        } else {
          return o;
        }
      }(), acc)
    );
  }
}

/// Rewrites original blocks: entries to `h` -> `hu`, `b`'s early exit passes `g`, `e` gains param `g-ee`, `dom(e)` uses `g-ee`.
// local
[[nodiscard]] AlVal xa_air_opt_su_rw_blks(std::vector<AlVal> blocks, int64_t i, int64_t nb, auto plan, auto idom, auto hname, auto huname, auto ename, auto g_ee, auto acc) {
  if (i >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(blocks, i);
    const auto h = al_at_c<0>(plan);
    const auto b = al_at_c<1>(plan);
    const auto l = al_at_c<2>(plan);
    const auto e = al_at_c<3>(plan);
    const auto g = al_at_c<4>(plan);
    const auto l_on_t = al_at_c<9>(plan);
    const auto insts = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto dom_e = xa_air_v_dom_p(e, i, idom);
    const auto sm_e = al_if(al_truthy(dom_e), [&]() { return al_put(AlMap{}, g, al_list(al_sym("var"), g_ee)); }, [&]() { return nullptr; });
    const auto insts1 = al_if(al_truthy(dom_e), [&]() { return xa_air_opt_subst_insts_if_changed(insts, int64_t{0}, al_len(insts), sm_e); }, [&]() { return insts; });
    const auto params1 = al_if((i == e), [&]() { return xa_append_fast(xa_air_blk_params(blk), al_list(al_list(g_ee, "i64", nullptr))); }, [&]() { return xa_air_blk_params(blk); });
    const auto tm1 = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return nullptr;
      } else if (i == b) {
        const auto ta = xa_air_term_args(tm);
        const auto eeref = al_if(al_truthy(l_on_t), [&]() { return al_nth(int64_t{2}, ta); }, [&]() { return al_nth(int64_t{1}, ta); });
        const auto neeref = al_list(
          al_sym("blk-ref"),
          ename,
          xa_append_fast(xa_air_v_op_arg2(eeref), al_list(al_list(al_sym("var"), g)))
        );
        const auto nta = al_if(al_truthy(l_on_t), [&]() { return al_list(al_nth(int64_t{0}, ta), al_nth(int64_t{1}, ta), neeref); }, [&]() { return al_list(al_nth(int64_t{0}, ta), neeref, al_nth(int64_t{2}, ta)); });
        return xa_air_mk_term("br", nta, xa_air_term_src(tm), xa_air_term_attrs(tm));
      } else {
        const auto t0 = al_if(al_truthy(dom_e), [&]() { return xa_air_opt_subst_term(tm, sm_e); }, [&]() { return tm; });
        if (i == l) {
          return t0;
        } else {
          return xa_air_mk_term(
            xa_air_term_op(t0),
            xa_air_opt_su_retarget_ops(xa_air_term_args(t0), hname, huname, nullptr),
            xa_air_term_src(t0),
            xa_air_term_attrs(t0)
          );
        }
      }
    }();
    const auto nblk = xa_air_mk_blk(
      int64_t{0},
      xa_air_blk_name(blk),
      params1,
      insts1,
      tm1,
      xa_air_blk_attrs(blk)
    );
    return xa_air_opt_su_rw_blks(
      blocks,
      al_fx_add(i, int64_t{1}),
      nb,
      plan,
      idom,
      hname,
      huname,
      ename,
      g_ee,
      al_cons(nblk, acc)
    );
  }
}

/// Applies one scan-loop unroll plan `plan` to function `fn` and returns the rebuilt function.
// local
[[nodiscard]] AlVal xa_air_opt_su_apply(auto fn, auto plan, auto idom) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto h = al_at_c<0>(plan);
  const auto b = al_at_c<1>(plan);
  const auto e = al_at_c<3>(plan);
  const auto hop = al_at_c<5>(plan);
  const auto lim = al_at_c<6>(plan);
  const auto inv_h = al_at_c<7>(plan);
  const auto step = al_at_c<8>(plan);
  const auto uf = al_at_c<11>(plan);
  const auto hblk = al_vec_ref(blocks, h);
  const auto bblk = al_vec_ref(blocks, b);
  const auto eblk = al_vec_ref(blocks, e);
  const auto hname = xa_air_blk_name(hblk);
  const auto ename = xa_air_blk_name(eblk);
  const auto names = xa_append_fast(al_map_keys(xa_air_fn_valtbl(fn)), al_map_keys(xa_air_fn_blkidx(fn)));
  const auto pfx = xa_air_opt_su_fresh_pfx(int64_t{0}, names);
  const auto huname = al_cat(pfx, "hdr");
  const auto g_u = al_cat(pfx, "gu");
  const auto c_u = al_cat(pfx, "cu");
  const auto g_ee = al_cat(pfx, "gee");
  const auto ulim = (lim - ((uf - int64_t{1}) * step));
  const auto h_insts = std::vector<AlVal>{
    xa_air_mk_inst(
      al_list(al_list(c_u, "b1", nullptr)),
      hop,
      al_list(al_list(al_sym("var"), g_u), al_list(al_sym("imm-i"), ulim)),
      nullptr,
      nullptr,
      nullptr
    ),
  };
  const auto s0ref = al_list(al_sym("blk-ref"), al_cat(pfx, "0#b"), nullptr);
  const auto tref = al_list(al_sym("blk-ref"), hname, al_list(al_list(al_sym("var"), g_u)));
  const auto h_term = xa_air_mk_term(
    "br",
    al_if(al_truthy(inv_h), [&]() { return al_list(al_list(al_sym("var"), c_u), tref, s0ref); }, [&]() { return al_list(al_list(al_sym("var"), c_u), s0ref, tref); }),
    nullptr,
    nullptr
  );
  const auto hublk = xa_air_mk_blk(
    int64_t{0},
    huname,
    al_list(al_list(g_u, "i64", nullptr)),
    h_insts,
    h_term,
    al_list("loop-header")
  );
  const auto lat_g = al_cat(pfx, "gn");
  const auto latblk = xa_air_mk_blk(
    int64_t{0},
    al_cat(pfx, "lat"),
    nullptr,
    std::vector<AlVal>{
      xa_air_mk_inst(
        al_list(al_list(lat_g, "i64", nullptr)),
        "l.add",
        al_list(al_list(al_sym("var"), g_u), al_list(al_sym("imm-i"), al_fx_mul(uf, step))),
        nullptr,
        nullptr,
        nullptr
      ),
    },
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), huname, al_list(al_list(al_sym("var"), lat_g)))),
      nullptr,
      nullptr
    ),
    nullptr
  );
  const auto steps = xa_air_opt_su_build_steps(int64_t{0}, uf, plan, pfx, g_u, bblk, ename, nullptr);
  const auto orig_rw = xa_air_opt_su_rw_blks(
    blocks,
    int64_t{0},
    nb,
    plan,
    idom,
    hname,
    huname,
    ename,
    g_ee,
    nullptr
  );
  return xa_air_opt_rebuild_fn(
    fn,
    xa_air_list_to_vec(xa_append_fast(orig_rw, al_cons(hublk, xa_append_fast(steps, al_list(latblk)))))
  );
}

/// Finds the first eligible counted early-exit scan loop in `blocks[i..nb)`.
// local
[[nodiscard]] AlVal xa_air_opt_su_find(int64_t i, int64_t nb, auto blocks, auto blkidx, auto pred_cnt, auto preds_m, auto idom) {
  if (i >= nb) {
    return nullptr;
  } else {
    const auto p = xa_air_opt_su_match(i, blocks, blkidx, pred_cnt, preds_m, idom);
    if (!al_is_null(p)) {
      return p;
    } else {
      return xa_air_opt_su_find(
        al_fx_add(i, int64_t{1}),
        nb,
        blocks,
        blkidx,
        pred_cnt,
        preds_m,
        idom
      );
    }
  }
}

/// True when no instruction in `blocks[b..nb)` is an abnormal control-flow op (`h.case` or `h.catch.enter`).
// local
[[nodiscard]] AlVal xa_air_opt_su_no_abn_blks_p(std::vector<AlVal> blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return true;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    if (al_truthy(xa_air_opt_su_no_abn_insts_p(insts, int64_t{0}, al_len(insts)))) {
      return xa_air_opt_su_no_abn_blks_p(blocks, al_fx_add(b, int64_t{1}), nb);
    } else {
      return nullptr;
    }
  }
}

/// Scans `insts[i..n)` rejecting `h.case` and `h.catch.enter`.
// local
[[nodiscard]] AlVal xa_air_opt_su_no_abn_insts_p(std::vector<AlVal> insts, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto op = al_str(xa_air_inst_op(al_vec_ref(insts, i)));
    if (al_equal(op, "h.case") || al_equal(op, "h.catch.enter")) {
      return nullptr;
    } else {
      return xa_air_opt_su_no_abn_insts_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// O(nb) zero-alloc precheck: true iff some non-entry block matches the minimal `xa-air-opt-su-match` header shape
/// (1 plain `i64` param, 1 instruction, `loop-header` attr, `br` terminator). Avoids `blks-pri` on 99% of functions.
// local
[[nodiscard]] AlVal xa_air_opt_su_has_cand_p(std::vector<AlVal> blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto ps = xa_air_blk_params(blk);
    if (al_is_pair(ps) &&
      al_is_null(al_tail(ps)) &&
      (al_len(xa_air_blk_insts(blk)) == int64_t{1}) &&
      al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "loop-header")) &&
      al_truthy([&]() -> AlVal {
        const auto ty = xa_air_v_param_type(al_head(ps));
        return al_equal(al_if(al_is_str(ty), [&]() { return ty; }, [&]() { return al_str(ty); }), "i64");
      }())) {
      return true;
    } else {
      return xa_air_opt_su_has_cand_p(blocks, al_fx_add(b, int64_t{1}), nb);
    }
  }
}

/// Unrolls small counted early-exit scan loops (2x or 4x with exact tail) in AIR-L function `fn`.
[[nodiscard]] AlVal xa_air_opt_l_unroll_scan_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  if ((nb < int64_t{5}) ||
    (!(al_truthy(xa_air_opt_su_has_cand_p(blocks, int64_t{1}, nb)))) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb)) ||
    (!(al_truthy(xa_air_opt_su_no_abn_blks_p(blocks, int64_t{0}, nb))))) {
    return fn;
  } else {
    const auto blkidx = xa_air_fn_blkidx(fn);
    const auto pri = xa_air_opt_blks_pri(blocks, blkidx);
    const auto preds_m = al_nth(int64_t{0}, pri);
    const auto idom = al_nth(int64_t{2}, pri);
    const auto pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, int64_t{0}, nb, blkidx, AlMap{});
    const auto plan = xa_air_opt_su_find(int64_t{1}, nb, blocks, blkidx, pred_cnt, preds_m, idom);
    if (al_is_null(plan)) {
      return fn;
    } else {
      return xa_air_opt_su_apply(fn, plan, idom);
    }
  }
}

/// Fixtures for scan-loop unrolling soundness & edge cases (name collision `g`/`ge`, 2x fallback, inverted `l.gt`, `l.alloca` reject).
// local
[[nodiscard]] AlVal xa_air_opt_su_st_src() {
  return al_cat("(air-module su_st (attrs privileged)\n", "  (func su_name_clash ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n", "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n", "    (block hdr ((iv i64)) (attrs loop-header) (= (c b1) (l.le iv (i 256))) (br c body (dn (i -1))))\n", "    (block body () (= (g i64) (l.load (type i64) p iv)) (= (ge i64) (l.add g (i 1)))\n", "      (= (z b1) (l.eq ge (i 1))) (br z lat hit))\n", "    (block lat () (= (iv2 i64) (l.add iv (i 16))) (jump (hdr iv2)))\n", "    (block hit () (= (r1 i64) (l.add iv (i 1))) (jump (dn r1)))\n", "    (block dn ((r i64)) (ret r)))\n", "  (func su_u2_fb ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n", "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n", "    (block hdr ((iv i64)) (attrs loop-header) (= (c b1) (l.le iv (i 320))) (br c body (dn (i -1))))\n", "    (block body () (= (q ptr) (l.ptr.add p iv)) (= (w i64) (l.load (type i64) q (i 24)))\n", "      (= (z b1) (l.eq w (i 0))) (br z lat hit))\n", "    (block lat () (= (iv2 i64) (l.add iv (i 40))) (jump (hdr iv2)))\n", "    (block hit () (= (r1 i64) (l.add iv (i 1))) (jump (dn r1)))\n", "    (block dn ((r i64)) (ret r)))\n", "  (func su_inv_gt ((b i64) (init i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n", "    (block entry ((b i64) (init i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr init)))\n", "    (block hdr ((iv i64)) (attrs loop-header) (= (c b1) (l.gt iv (i 256))) (br c (dn (i -1)) body))\n", "    (block body () (= (w i64) (l.load (type i64) p iv)) (= (z b1) (l.eq w (i 0))) (br z lat hit))\n", "    (block lat () (= (iv2 i64) (l.add iv (i 16))) (jump (hdr iv2)))\n", "    (block hit () (= (r1 i64) (l.add iv (i 1))) (jump (dn r1)))\n", "    (block dn ((r i64)) (ret r)))\n", "  (func su_alloca_keep ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n", "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n", "    (block hdr ((iv i64)) (attrs loop-header) (= (c b1) (l.le iv (i 256))) (br c body (dn (i -1))))\n", "    (block body () (= (sp ptr) (l.alloca (i 8))) (= (w i64) (l.load (type i64) p iv))\n", "      (= (pi i64) (l.ptr.to.i64 sp)) (= (o i64) (l.and w pi)) (= (z b1) (l.eq o (i 0))) (br z lat hit))\n", "    (block lat () (= (iv2 i64) (l.add iv (i 16))) (jump (hdr iv2)))\n", "    (block hit () (= (r1 i64) (l.add iv (i 1))) (jump (dn r1)))\n", "    (block dn ((r i64)) (ret r))))\n");
}

/// Unit & IR checks for scan-loop unrolling (body var `g`/`ge` hygiene, 2x fallback, inverted `l.gt`, `l.alloca` reject).
[[nodiscard]] AlVal xa_air_opt_su_selftest() {
  const auto pr = xa_air_parse_str(xa_air_opt_su_st_src());
  if (al_truthy(xa_air_err_p(pr))) {
    return al_list(al_cat("su-parse: ", al_str(al_tail(pr))));
  } else {
    const auto m0 = al_tail(pr);
    const auto v0 = xa_air_verify_mod_opts(m0, true);
    const auto lo = xa_air_opt_l_mod(m0);
    const auto m = al_if(al_truthy(xa_air_err_p(lo)), [&]() { return nullptr; }, [&]() { return al_tail(lo); });
    const auto v1 = al_if(al_is_null(m), [&]() { return al_list(nullptr, nullptr); }, [&]() { return xa_air_verify_mod_opts(m, true); });
    const auto f_cl = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_licm_st_find_fn(m, "su_name_clash"); });
    const auto f_u2 = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_licm_st_find_fn(m, "su_u2_fb"); });
    const auto f_inv = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_licm_st_find_fn(m, "su_inv_gt"); });
    const auto f_al = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_licm_st_find_fn(m, "su_alloca_keep"); });
    return xa_air_opt_licm_st_fails(
      al_list(
        xa_air_opt_licm_st_check((!al_is_null(al_head(v0))), "su-in-verify"),
        xa_air_opt_licm_st_check((!al_is_null(al_head(v1))), "su-out-verify"),
        xa_air_opt_licm_st_check(
          al_and(
            f_cl,
            [&]() -> AlVal {
              return (xa_air_opt_loop_st_n(m, "su_name_clash", "l.load") == int64_t{5});
            }
          ),
          "su-name-clash-u4"
        ),
        xa_air_opt_licm_st_check(
          al_and(
            f_u2,
            [&]() -> AlVal {
              return (xa_air_opt_loop_st_n(m, "su_u2_fb", "l.load") == int64_t{3});
            }
          ),
          "su-u2-fallback"
        ),
        xa_air_opt_licm_st_check(
          al_and(
            f_inv,
            [&]() -> AlVal {
              return (xa_air_opt_loop_st_n(m, "su_inv_gt", "l.load") == int64_t{5});
            }
          ),
          "su-inv-gt-u4"
        ),
        xa_air_opt_licm_st_check(
          al_and(
            f_al,
            [&]() -> AlVal {
              return (xa_air_opt_loop_st_n(m, "su_alloca_keep", "l.load") == int64_t{1});
            }
          ),
          "su-alloca-kept"
        )
      ),
      nullptr
    );
  }
}

/// Signed 64-bit interval endpoints (`MIN64` and `MAX64`).
// local
[[nodiscard]] AlVal xa_air_opt_kd_min64() {
  return int64_t{-9223372036854775807LL-1};
}

// local
[[nodiscard]] AlVal xa_air_opt_kd_max64() {
  return int64_t{9223372036854775807LL};
}

/// Construct a normalized signed 64-bit interval `(lo . hi)`, or `nil` for unknown/top.
// local
[[nodiscard]] AlVal xa_air_opt_kd_mk(auto lo, auto hi) {
  const auto mn = xa_air_opt_kd_min64();
  const auto mx = xa_air_opt_kd_max64();
  if (lo > hi) {
    return nullptr;
  } else if ((lo <= mn) && (hi >= mx)) {
    return nullptr;
  } else {
    return al_cons(al_if((lo < mn), [&]() { return mn; }, [&]() { return lo; }), al_if((hi > mx), [&]() { return mx; }, [&]() { return hi; }));
  }
}

/// Least upper bound (union) of two intervals.
// local
[[nodiscard]] AlVal xa_air_opt_kd_join(auto a, auto b) {
  if (al_is_null(a) || al_is_null(b)) {
    return nullptr;
  } else {
    return xa_air_opt_kd_mk(
      al_if((al_head(a) < al_head(b)), [&]() { return al_head(a); }, [&]() { return al_head(b); }),
      al_if((al_tail(a) > al_tail(b)), [&]() { return al_tail(a); }, [&]() { return al_tail(b); })
    );
  }
}

/// Greatest lower bound (intersection) of two intervals (for branch refinement).
// local
[[nodiscard]] AlVal xa_air_opt_kd_meet(auto a, auto b) {
  if (al_is_null(a)) {
    return b;
  } else if (al_is_null(b)) {
    return a;
  } else {
    const auto lo = al_if((al_head(a) > al_head(b)), [&]() { return al_head(a); }, [&]() { return al_head(b); });
    const auto hi = al_if((al_tail(a) < al_tail(b)), [&]() { return al_tail(a); }, [&]() { return al_tail(b); });
    if (lo > hi) {
      return nullptr;
    } else {
      return xa_air_opt_kd_mk(lo, hi);
    }
  }
}

/// True when interval `a` is contained in interval `b` (`a <= b` in the interval lattice).
// local
[[nodiscard]] AlVal xa_air_opt_kd_le_p(auto a, auto b) {
  if (al_is_null(b)) {
    return true;
  } else if (al_is_null(a)) {
    return nullptr;
  } else {
    return ((al_head(a) >= al_head(b)) && (al_tail(a) <= al_tail(b)));
  }
}

/// Interval of an AIR operand under `rng-m`: integer/nil immediates are point intervals, SSA vars read `rng-m`.
// local
[[nodiscard]] AlVal xa_air_opt_kd_opnd(auto op, auto rng_m) {
  const auto tag = xa_air_v_op_tag(op);
  if (al_eq(tag, al_sym("var"))) {
    return al_get(rng_m, xa_air_v_op_arg1(op));
  } else if (al_eq(tag, al_sym("imm-i"))) {
    const auto c = xa_air_v_op_arg1(op);
    if (al_is_int(c) && (!al_is_f64(c))) {
      const auto w = xa_air_opt_kb_wrap(c);
      return al_cons(w, w);
    } else {
      return nullptr;
    }
  } else if (al_eq(tag, al_sym("imm-nil"))) {
    return al_cons(int64_t{7}, int64_t{7});
  } else {
    return nullptr;
  }
}

/// Fast scan checking whether any block in `blocks[b..nb)` contains an `l.sdiv`/`l.udiv`/`l.srem`/`l.urem`.
// local
[[nodiscard]] AlVal xa_air_opt_kd_has_div_insts(std::vector<AlVal> insts, int64_t i, int64_t n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    if (al_equal(op, "l.sdiv") ||
      al_equal(op, "l.udiv") ||
      al_equal(op, "l.srem") ||
      al_equal(op, "l.urem")) {
      return true;
    } else {
      return xa_air_opt_kd_has_div_insts(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_kd_has_div_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    if (al_truthy(xa_air_opt_kd_has_div_insts(insts, int64_t{0}, al_len(insts)))) {
      return true;
    } else {
      return xa_air_opt_kd_has_div_blks(blocks, al_fx_add(b, int64_t{1}), nb);
    }
  }
}

/// Predecessor count map across all reachable blocks `rpo` (counting every `blk-ref`/`sw-arm` terminator target).
// local
[[nodiscard]] AlVal xa_air_opt_kd_pred_args(auto args, auto blkidx, auto pm) {
  if (al_is_null(args)) {
    return pm;
  } else {
    const auto a = al_head(args);
    const auto tag = xa_air_v_op_tag(a);
    const auto bref = [&]() -> AlVal {
      if (al_eq(tag, al_sym("blk-ref"))) {
        return a;
      } else if (al_eq(tag, al_sym("sw-arm"))) {
        return al_nth(int64_t{2}, a);
      } else {
        return nullptr;
      }
    }();
    const auto s = al_if((al_is_pair(bref) && al_eq(al_head(bref), al_sym("blk-ref"))), [&]() { return al_get(blkidx, xa_air_v_op_arg1(bref)); }, [&]() { return nullptr; });
    return xa_air_opt_kd_pred_args(
      al_tail(args),
      blkidx,
      al_if(al_is_null(s), [&]() { return pm; }, [&]() { return al_put(pm, s, al_fx_add(al_if(al_has(pm, s), [&]() { return al_get(pm, s); }, [&]() { return int64_t{0}; }), int64_t{1})); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_kd_preds(auto rpo, auto blocks, auto blkidx, auto pm) {
  if (al_is_null(rpo)) {
    return pm;
  } else {
    const auto term = xa_air_blk_term(al_vec_ref(blocks, al_head(rpo)));
    return xa_air_opt_kd_preds(
      al_tail(rpo),
      blocks,
      blkidx,
      al_if(al_is_null(term), [&]() { return pm; }, [&]() { return xa_air_opt_kd_pred_args(xa_air_term_args(term), blkidx, pm); })
    );
  }
}

/// Apply an alist of single-predecessor branch refinements `((var . rng) ...)` onto `rng-m` (intersection).
// local
[[nodiscard]] AlVal xa_air_opt_kd_apply_refs(auto refs, auto rng_m) {
  if (al_is_null(refs)) {
    return rng_m;
  } else {
    const auto e = al_head(refs);
    const auto v = al_head(e);
    const auto nr = xa_air_opt_kd_meet(al_get(rng_m, v), al_tail(e));
    return xa_air_opt_kd_apply_refs(
      al_tail(refs),
      al_if(al_is_null(nr), [&]() { return rng_m; }, [&]() { return al_put(rng_m, v, nr); })
    );
  }
}

/// Binary arithmetic/bitwise/shift interval transfer function for `xa-air-opt-kd-xfer`.
// local
[[nodiscard]] AlVal xa_air_opt_kd_binop(auto opstr, auto o0, auto o1, auto rng_m) {
  const auto ra = xa_air_opt_kd_opnd(o0, rng_m);
  const auto rb = xa_air_opt_kd_opnd(o1, rng_m);
  const auto ca = al_if((al_is_pair(ra) && (al_head(ra) == al_tail(ra))), [&]() { return al_head(ra); }, [&]() { return nullptr; });
  const auto cb = al_if((al_is_pair(rb) && (al_head(rb) == al_tail(rb))), [&]() { return al_head(rb); }, [&]() { return nullptr; });
  const auto mn = xa_air_opt_kd_min64();
  const auto mx = xa_air_opt_kd_max64();
  if (al_equal(opstr, "l.add") || al_equal(opstr, "l.sub")) {
    if (al_is_null(ra) || al_is_null(rb)) {
      return nullptr;
    } else {
      const auto sub_p = al_equal(opstr, "l.sub");
      const auto lo = al_if(al_truthy(sub_p), [&]() { return (al_head(ra) - al_tail(rb)); }, [&]() { return (al_head(ra) + al_head(rb)); });
      const auto hi = al_if(al_truthy(sub_p), [&]() { return (al_tail(ra) - al_head(rb)); }, [&]() { return (al_tail(ra) + al_tail(rb)); });
      if ((lo >= mn) && (hi <= mx)) {
        return xa_air_opt_kd_mk(lo, hi);
      } else {
        return nullptr;
      }
    }
  } else if (al_equal(opstr, "l.mul")) {
    if (al_is_null(ra) || al_is_null(rb)) {
      return nullptr;
    } else {
      const auto p1 = (al_head(ra) * al_head(rb));
      const auto p2 = (al_head(ra) * al_tail(rb));
      const auto p3 = (al_tail(ra) * al_head(rb));
      const auto p4 = (al_tail(ra) * al_tail(rb));
      const auto lo = [&]() -> AlVal {
        if (p1 < p2) {
          if (p1 < p3) {
            if (p1 < p4) {
              return p1;
            } else {
              return p4;
            }
          } else if (p3 < p4) {
            return p3;
          } else {
            return p4;
          }
        } else if (p2 < p3) {
          if (p2 < p4) {
            return p2;
          } else {
            return p4;
          }
        } else if (p3 < p4) {
          return p3;
        } else {
          return p4;
        }
      }();
      const auto hi = [&]() -> AlVal {
        if (p1 > p2) {
          if (p1 > p3) {
            if (p1 > p4) {
              return p1;
            } else {
              return p4;
            }
          } else if (p3 > p4) {
            return p3;
          } else {
            return p4;
          }
        } else if (p2 > p3) {
          if (p2 > p4) {
            return p2;
          } else {
            return p4;
          }
        } else if (p3 > p4) {
          return p3;
        } else {
          return p4;
        }
      }();
      if ((lo >= mn) && (hi <= mx)) {
        return xa_air_opt_kd_mk(lo, hi);
      } else {
        return nullptr;
      }
    }
  } else if (al_equal(opstr, "l.and")) {
    if ((!al_is_null(cb)) && (cb >= int64_t{0})) {
      return xa_air_opt_kd_mk(
        int64_t{0},
        al_if((al_is_pair(ra) && (al_head(ra) >= int64_t{0}) && (al_tail(ra) < cb)), [&]() { return al_tail(ra); }, [&]() { return cb; })
      );
    } else if ((!al_is_null(ca)) && (ca >= int64_t{0})) {
      return xa_air_opt_kd_mk(
        int64_t{0},
        al_if((al_is_pair(rb) && (al_head(rb) >= int64_t{0}) && (al_tail(rb) < ca)), [&]() { return al_tail(rb); }, [&]() { return ca; })
      );
    } else if ((!al_is_null(cb)) && (cb < int64_t{0}) && al_is_pair(ra) && (al_head(ra) >= int64_t{0})) {
      const auto lo = (al_head(ra) - (int64_t{-1} - cb));
      return xa_air_opt_kd_mk(
        al_if((lo < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return lo; }),
        al_tail(ra)
      );
    } else if ((!al_is_null(ca)) && (ca < int64_t{0}) && al_is_pair(rb) && (al_head(rb) >= int64_t{0})) {
      const auto lo = (al_head(rb) - (int64_t{-1} - ca));
      return xa_air_opt_kd_mk(
        al_if((lo < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return lo; }),
        al_tail(rb)
      );
    } else if (al_is_pair(ra) &&
      al_is_pair(rb) &&
      (al_head(ra) >= int64_t{0}) &&
      (al_head(rb) >= int64_t{0})) {
      return xa_air_opt_kd_mk(
        int64_t{0},
        al_if((al_tail(ra) < al_tail(rb)), [&]() { return al_tail(ra); }, [&]() { return al_tail(rb); })
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(opstr, "l.shl") && (!al_is_null(cb)) && al_is_pair(ra)) {
    const auto k = xa_air_opt_kb_shcount(cb);
    const auto p = xa_air_opt_kb_pow2(k);
    const auto lo = (al_head(ra) * p);
    const auto hi = (al_tail(ra) * p);
    if ((lo >= mn) && (hi <= mx)) {
      return xa_air_opt_kd_mk(lo, hi);
    } else {
      return nullptr;
    }
  } else if (al_equal(opstr, "l.sar") && (!al_is_null(cb))) {
    const auto k = xa_air_opt_kb_shcount(cb);
    const auto la = al_if(al_is_null(ra), [&]() { return mn; }, [&]() { return al_head(ra); });
    const auto ha = al_if(al_is_null(ra), [&]() { return mx; }, [&]() { return al_tail(ra); });
    return xa_air_opt_kd_mk(xa_air_opt_kb_sar(la, k), xa_air_opt_kb_sar(ha, k));
  } else if (al_equal(opstr, "l.shr") && (!al_is_null(cb))) {
    const auto k = xa_air_opt_kb_shcount(cb);
    if (k == int64_t{0}) {
      return ra;
    } else if (al_is_pair(ra) && (al_head(ra) >= int64_t{0})) {
      return xa_air_opt_kd_mk(xa_air_opt_kb_shr(al_head(ra), k), xa_air_opt_kb_shr(al_tail(ra), k));
    } else {
      return xa_air_opt_kd_mk(int64_t{0}, xa_air_opt_kb_shr(int64_t{-1}, k));
    }
  } else if ((al_equal(opstr, "l.or") || al_equal(opstr, "l.xor")) &&
    al_is_pair(ra) &&
    al_is_pair(rb) &&
    (al_head(ra) >= int64_t{0}) &&
    (al_head(rb) >= int64_t{0})) {
    const auto hm = al_if((al_tail(ra) > al_tail(rb)), [&]() { return al_tail(ra); }, [&]() { return al_tail(rb); });
    const auto cv = xa_air_opt_kb_cover(hm);
    if (cv <= mx) {
      return xa_air_opt_kd_mk(
        [&]() -> AlVal {
          if (al_equal(opstr, "l.or")) {
            if (al_head(ra) > al_head(rb)) {
              return al_head(ra);
            } else {
              return al_head(rb);
            }
          } else {
            return int64_t{0};
          }
        }(),
        cv
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Static truth ('true, 'false, or nil) of signed comparison `ra op rb`.
// local
[[nodiscard]] AlVal xa_air_opt_kd_cmp_eval(auto opstr, auto ra, auto rb) {
  if (al_is_null(ra) || al_is_null(rb)) {
    return nullptr;
  } else {
    const auto la = al_head(ra);
    const auto ha = al_tail(ra);
    const auto lb = al_head(rb);
    const auto hb = al_tail(rb);
    if (al_equal(opstr, "l.lt")) {
      if (ha < lb) {
        return al_sym("true");
      } else if (la >= hb) {
        return al_sym("false");
      } else {
        return nullptr;
      }
    } else if (al_equal(opstr, "l.le")) {
      if (ha <= lb) {
        return al_sym("true");
      } else if (la > hb) {
        return al_sym("false");
      } else {
        return nullptr;
      }
    } else if (al_equal(opstr, "l.gt")) {
      if (la > hb) {
        return al_sym("true");
      } else if (ha <= lb) {
        return al_sym("false");
      } else {
        return nullptr;
      }
    } else if (al_equal(opstr, "l.ge")) {
      if (la >= hb) {
        return al_sym("true");
      } else if (ha < lb) {
        return al_sym("false");
      } else {
        return nullptr;
      }
    } else if (al_equal(opstr, "l.eq")) {
      if ((la == ha) && (lb == hb) && (la == lb)) {
        return al_sym("true");
      } else if ((ha < lb) || (hb < la)) {
        return al_sym("false");
      } else {
        return nullptr;
      }
    } else if (al_equal(opstr, "l.ne")) {
      if ((ha < lb) || (hb < la)) {
        return al_sym("true");
      } else if ((la == ha) && (lb == hb) && (la == lb)) {
        return al_sym("false");
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Flip a comparison opcode when swapping operands (`k op v` -> `v flip(op) k`).
// local
[[nodiscard]] AlVal xa_air_opt_kd_flip_cmp(auto opstr) {
  if (al_equal(opstr, "l.lt")) {
    return "l.gt";
  } else if (al_equal(opstr, "l.le")) {
    return "l.ge";
  } else if (al_equal(opstr, "l.gt")) {
    return "l.lt";
  } else if (al_equal(opstr, "l.ge")) {
    return "l.le";
  } else {
    return opstr;
  }
}

/// Compute `(true-rng . false-rng)` bounds on variable `v` implied by `v op k`.
// local
[[nodiscard]] AlVal xa_air_opt_kd_cmp_bounds(auto opstr, auto k) {
  const auto mn = xa_air_opt_kd_min64();
  const auto mx = xa_air_opt_kd_max64();
  if (al_equal(opstr, "l.lt")) {
    return al_cons(al_if((k > mn), [&]() { return xa_air_opt_kd_mk(mn, (k - int64_t{1})); }, [&]() { return nullptr; }), xa_air_opt_kd_mk(k, mx));
  } else if (al_equal(opstr, "l.le")) {
    return al_cons(xa_air_opt_kd_mk(mn, k), al_if((k < mx), [&]() { return xa_air_opt_kd_mk((k + int64_t{1}), mx); }, [&]() { return nullptr; }));
  } else if (al_equal(opstr, "l.gt")) {
    return al_cons(al_if((k < mx), [&]() { return xa_air_opt_kd_mk((k + int64_t{1}), mx); }, [&]() { return nullptr; }), xa_air_opt_kd_mk(mn, k));
  } else if (al_equal(opstr, "l.ge")) {
    return al_cons(xa_air_opt_kd_mk(k, mx), al_if((k > mn), [&]() { return xa_air_opt_kd_mk(mn, (k - int64_t{1})); }, [&]() { return nullptr; }));
  } else if (al_equal(opstr, "l.eq")) {
    return al_cons(al_cons(k, k), nullptr);
  } else if (al_equal(opstr, "l.ne")) {
    return al_cons(nullptr, al_cons(k, k));
  } else {
    return al_cons(nullptr, nullptr);
  }
}

/// Check whether `(l.sub a p)` is the exact non-negative remainder `a - trunc(a / b) * b` with `a >= 0, b >= 1`.
// local
[[nodiscard]] AlVal xa_air_opt_kd_rem_rng(auto a, auto p, auto mul_m, auto div_m) {
  if (!(al_eq(xa_air_v_op_tag(p), al_sym("var")))) {
    return nullptr;
  } else {
    const auto mp = al_get(mul_m, xa_air_v_op_arg1(p));
    if (al_is_null(mp)) {
      return nullptr;
    } else {
      const auto x = al_head(mp);
      const auto y = al_tail(mp);
      const auto dx = al_if(al_eq(xa_air_v_op_tag(x), al_sym("var")), [&]() { return al_get(div_m, xa_air_v_op_arg1(x)); }, [&]() { return nullptr; });
      const auto dy = al_if((al_is_null(dx) && al_eq(xa_air_v_op_tag(y), al_sym("var"))), [&]() { return al_get(div_m, xa_air_v_op_arg1(y)); }, [&]() { return nullptr; });
      const auto de = al_if((!al_is_null(dx)), [&]() { return dx; }, [&]() { return dy; });
      const auto bop = al_if((!al_is_null(dx)), [&]() { return y; }, [&]() { return x; });
      if ((!al_is_null(de)) &&
        al_equal(a, al_nth(int64_t{0}, de)) &&
        al_equal(bop, al_nth(int64_t{1}, de))) {
        return xa_air_opt_kd_mk(int64_t{0}, (al_nth(int64_t{2}, de) - int64_t{1}));
      } else {
        return nullptr;
      }
    }
  }
}

/// True when the FIRST matching `key` entry in `attrs` enables boolean flag `key` (exact first-entry
/// lookup matching backend `xa-be-{x64,a64}-attr-flag-p` so `(attr tag0 nil) (attr tag0 t)` returns nil).
[[nodiscard]] AlVal xa_air_opt_kd_attr_true_p(auto attrs, auto key) {
  if (!al_is_pair(attrs)) {
    return nullptr;
  } else {
    const auto a = al_head(attrs);
    if (al_is_pair(a) && al_equal(al_str(al_head(a)), key)) {
      return (al_is_pair(al_tail(a)) && (!al_is_null(al_head(al_tail(a)))));
    } else if ((!al_is_pair(a)) && al_equal(al_str(a), key)) {
      return true;
    } else {
      return xa_air_opt_kd_attr_true_p(al_tail(attrs), key);
    }
  }
}

/// Step one instruction in block `b`, updating state vec:
///   0: rng-m (global def ranges)  1: loc-rng (with block refs)  2: fold-m  3: cmp-m
///   4: vbits-m (word -> alias vars: l.val.bits src & l.fix.word tag0 dsts)  5: div-m  6: mul-m  7: div-rw-m
// local
[[nodiscard]] AlVal xa_air_opt_kd_add_alias(auto m, auto k, auto v) {
  return al_put(m, k, al_cons(v, al_get(m, k)));
}

// local
[[nodiscard]] AlVal xa_air_opt_kd_add_ref_aliases(auto as, auto r, auto acc) {
  if (al_is_null(as)) {
    return acc;
  } else {
    return xa_air_opt_kd_add_ref_aliases(al_tail(as), r, al_cons(al_cons(al_head(as), r), acc));
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_kd_step_inst(auto ins, auto valtbl, auto st) {
  const auto dsts = xa_air_inst_dsts(ins);
  const auto dn = al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
  const auto dty = al_if(al_is_null(dn), [&]() { return ""; }, [&]() { return al_str(xa_air_v_dst_type(al_head(dsts))); });
  const auto opstr = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  const auto rng_m = al_at_c<0>(st);
  const auto loc_rng = al_at_c<1>(st);
  const auto fold_m = al_at_c<2>(st);
  const auto cmp_m = al_at_c<3>(st);
  const auto vbits_m = al_at_c<4>(st);
  const auto div_m = al_at_c<5>(st);
  const auto mul_m = al_at_c<6>(st);
  const auto div_rw_m = al_at_c<7>(st);
  if (al_is_null(dn)) {
    return st;
  } else if (al_equal(dty, "b1") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    (al_equal(opstr, "l.lt") ||
      al_equal(opstr, "l.le") ||
      al_equal(opstr, "l.gt") ||
      al_equal(opstr, "l.ge") ||
      al_equal(opstr, "l.eq") ||
      al_equal(opstr, "l.ne")) &&
    al_truthy([&]() -> AlVal {
      const auto t0 = al_str(xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl));
      const auto t1 = al_str(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl));
      return ((al_equal(t0, "i64") || al_equal(t0, "val")) &&
        (al_equal(t1, "i64") || al_equal(t1, "val")));
    }())) {
    const auto a0 = al_nth(int64_t{0}, args);
    const auto a1 = al_nth(int64_t{1}, args);
    const auto ra = xa_air_opt_kd_opnd(a0, loc_rng);
    const auto rb = xa_air_opt_kd_opnd(a1, loc_rng);
    const auto tv = xa_air_opt_kd_cmp_eval(opstr, ra, rb);
    const auto nf = al_if(al_is_null(tv), [&]() { return fold_m; }, [&]() { return al_put(fold_m, dn, tv); });
    const auto nc = al_put(cmp_m, dn, al_list(opstr, a0, a1));
    return std::vector<AlVal>{rng_m, loc_rng, nf, nc, vbits_m, div_m, mul_m, div_rw_m};
  } else if (al_equal(dty, "i64") &&
    (al_equal(opstr, "l.sdiv") || al_equal(opstr, "l.udiv")) &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl)), "i64")) {
    const auto a0 = al_nth(int64_t{0}, args);
    const auto a1 = al_nth(int64_t{1}, args);
    const auto ra = xa_air_opt_kd_opnd(a0, loc_rng);
    const auto rb = xa_air_opt_kd_opnd(a1, loc_rng);
    if (al_is_pair(ra) &&
      al_is_pair(rb) &&
      (al_head(ra) >= int64_t{0}) &&
      (al_head(rb) >= int64_t{1})) {
      const auto qr = xa_air_opt_kd_mk(al_div(al_head(ra), al_tail(rb)), al_div(al_tail(ra), al_head(rb)));
      const auto u32_p = ((al_tail(ra) <= int64_t{4294967295LL}) && (al_tail(rb) <= int64_t{4294967295LL}));
      const auto nr0 = al_if(al_is_null(qr), [&]() { return rng_m; }, [&]() { return al_put(rng_m, dn, qr); });
      const auto nr1 = al_if(al_is_null(qr), [&]() { return loc_rng; }, [&]() { return al_put(loc_rng, dn, qr); });
      return std::vector<AlVal>{
        nr0,
        nr1,
        fold_m,
        cmp_m,
        vbits_m,
        al_put(div_m, dn, al_list(a0, a1, al_tail(rb))),
        mul_m,
        al_put(div_rw_m, dn, xa_air_opt_kd_drw(opstr, u32_p, ra, rb, dn, valtbl)),
      };
    } else {
      return st;
    }
  } else if (al_equal(dty, "i64") &&
    (al_equal(opstr, "l.srem") || al_equal(opstr, "l.urem")) &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl)), "i64")) {
    return xa_air_opt_kd_rem_st(
      st,
      dn,
      opstr,
      xa_air_opt_kd_opnd(al_nth(int64_t{0}, args), loc_rng),
      xa_air_opt_kd_opnd(al_nth(int64_t{1}, args), loc_rng),
      valtbl
    );
  } else if (al_equal(dty, "i64") || al_equal(dty, "val")) {
    const auto rem_r = al_if((al_equal(opstr, "l.sub") && al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xa_air_opt_kd_rem_rng(al_nth(int64_t{0}, args), al_nth(int64_t{1}, args), mul_m, div_m); }, [&]() { return nullptr; });
    const auto rv = [&]() -> AlVal {
      if (!al_is_null(rem_r)) {
        return rem_r;
      } else if (al_is_pair(args) && al_is_pair(al_tail(args)) && al_truthy(xa_air_opt_l_bin_op_p(opstr))) {
        return xa_air_opt_kd_binop(opstr, al_nth(int64_t{0}, args), al_nth(int64_t{1}, args), loc_rng);
      } else if (al_equal(opstr, "l.val.bits") || al_equal(opstr, "h.refine")) {
        return xa_air_opt_kd_opnd(al_head(args), loc_rng);
      } else if (al_equal(opstr, "l.fix.word")) {
        const auto r0 = xa_air_opt_kd_opnd(al_head(args), loc_rng);
        if (al_is_null(r0)) {
          return nullptr;
        } else if (al_truthy(xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(ins), "tag0"))) {
          return r0;
        } else if (al_head(r0) >= int64_t{0}) {
          const auto lo = (al_head(r0) - int64_t{7});
          return xa_air_opt_kd_mk(
            al_if((lo < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return lo; }),
            al_tail(r0)
          );
        } else {
          return nullptr;
        }
      } else if (al_equal(opstr, "h.const") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-i")) &&
        al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_head(args))))) {
        const auto w = (int64_t{8} * xa_air_v_op_arg1(al_head(args)));
        return al_cons(w, w);
      } else if (al_equal(opstr, "l.zext") && al_is_pair(args) && al_is_pair(al_tail(args))) {
        const auto w = xa_air_opt_kb_width(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl));
        if (w > int64_t{0}) {
          return xa_air_opt_kd_mk(int64_t{0}, (xa_air_opt_kb_pow2(w) - int64_t{1}));
        } else {
          return nullptr;
        }
      } else if (al_equal(opstr, "l.select") &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_is_pair(al_tail(al_tail(args)))) {
        const auto cv = al_if(al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")), [&]() { return al_get(fold_m, xa_air_v_op_arg1(al_head(args))); }, [&]() { return nullptr; });
        if (al_eq(cv, al_sym("true"))) {
          return xa_air_opt_kd_opnd(al_nth(int64_t{1}, args), loc_rng);
        } else if (al_eq(cv, al_sym("false"))) {
          return xa_air_opt_kd_opnd(al_nth(int64_t{2}, args), loc_rng);
        } else {
          return xa_air_opt_kd_join(
            xa_air_opt_kd_opnd(al_nth(int64_t{1}, args), loc_rng),
            xa_air_opt_kd_opnd(al_nth(int64_t{2}, args), loc_rng)
          );
        }
      } else {
        return nullptr;
      }
    }();
    const auto nvb = [&]() -> AlVal {
      if (al_equal(opstr, "l.val.bits") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
        return xa_air_opt_kd_add_alias(vbits_m, dn, xa_air_v_op_arg1(al_head(args)));
      } else if (al_equal(opstr, "l.fix.word") &&
        al_truthy(xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(ins), "tag0")) &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
        return xa_air_opt_kd_add_alias(vbits_m, xa_air_v_op_arg1(al_head(args)), dn);
      } else {
        return vbits_m;
      }
    }();
    const auto nmul = [&]() -> AlVal {
      if (al_equal(opstr, "l.mul") &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        ((al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
            al_has(div_m, xa_air_v_op_arg1(al_nth(int64_t{0}, args)))) ||
          (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
            al_has(div_m, xa_air_v_op_arg1(al_nth(int64_t{1}, args)))))) {
        return al_put(mul_m, dn, al_cons(al_nth(int64_t{0}, args), al_nth(int64_t{1}, args)));
      } else {
        return mul_m;
      }
    }();
    const auto nr0 = al_if(al_is_null(rv), [&]() { return rng_m; }, [&]() { return al_put(rng_m, dn, rv); });
    const auto nr1 = al_if(al_is_null(rv), [&]() { return loc_rng; }, [&]() { return al_put(loc_rng, dn, rv); });
    return std::vector<AlVal>{nr0, nr1, fold_m, cmp_m, nvb, div_m, nmul, div_rw_m};
  } else {
    return st;
  }
}

/// Walk all instructions of one block.
// local
[[nodiscard]] AlVal xa_air_opt_kd_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto st) {
  if (i >= n) {
    return st;
  } else {
    return xa_air_opt_kd_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      xa_air_opt_kd_step_inst(al_vec_ref(insts, i), valtbl, st)
    );
  }
}

/// Evaluate edge argument intervals under `loc-rng` (returns list of intervals, or `'top` if all nil).
// local
[[nodiscard]] AlVal xa_air_opt_kd_arg_rngs(auto args, auto loc_rng, auto acc, auto any) {
  if (al_is_null(args)) {
    if (al_truthy(any)) {
      return al_reverse(acc);
    } else {
      return al_sym("top");
    }
  } else {
    const auto r = xa_air_opt_kd_opnd(al_head(args), loc_rng);
    return xa_air_opt_kd_arg_rngs(
      al_tail(args),
      loc_rng,
      al_cons(r, acc),
      al_or(any, [&]() -> AlVal { return (!al_is_null(r)); })
    );
  }
}

/// Record one outgoing edge `bref` from block at RPO rank `r` into `pend-m` (forward) or `bpend-m` (back),
/// and propagate single-predecessor branch refinements `srefs` into `ref-m`. Returns `(pend-m bpend-m ref-m)`.
// local
[[nodiscard]] AlVal xa_air_opt_kd_record_edge(auto bref, auto r, auto rn, auto blkidx, auto pred_m, auto back_m, auto spec_m, auto blocks, auto loc_rng, auto srefs, auto pend_m, auto bpend_m, auto ref_m) {
  const auto s = al_if((al_is_pair(bref) && al_eq(al_head(bref), al_sym("blk-ref"))), [&]() { return al_get(blkidx, xa_air_v_op_arg1(bref)); }, [&]() { return nullptr; });
  if (al_is_null(s)) {
    return al_list(pend_m, bpend_m, ref_m);
  } else {
    const auto rs = xa_air_opt_rn_get(rn, s);
    const auto args = xa_air_v_op_arg2(bref);
    const auto evs = al_if(al_is_null(args), [&]() { return nullptr; }, [&]() { return xa_air_opt_kd_arg_rngs(args, loc_rng, nullptr, nullptr); });
    if (al_is_null(rs) || (rs <= r)) {
      return al_list(pend_m, al_put(bpend_m, s, al_cons(evs, al_get(bpend_m, s))), ref_m);
    } else {
      const auto sblk = al_vec_ref(blocks, s);
      const auto can_ref = ((al_if(al_has(pred_m, s), [&]() { return al_get(pred_m, s); }, [&]() { return int64_t{0}; }) == int64_t{1}) &&
        (!(al_has(back_m, s))) &&
        (!(al_has(spec_m, s))) &&
        (!(al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(sblk), "handler")))));
      const auto nref = al_if((al_truthy(can_ref) && (!al_is_null(srefs))), [&]() { return al_put(ref_m, s, srefs); }, [&]() { return ref_m; });
      return al_list(al_put(pend_m, s, al_cons(evs, al_get(pend_m, s))), bpend_m, nref);
    }
  }
}

/// Compute `(t-refs . f-refs)` from branch condition `c` under `cmp-m`, `vbits-m`, and `loc-rng`.
/// Single orientation choice ensures `(v, k, nop)` never mixes operands when both sides have point ranges.
// local
[[nodiscard]] AlVal xa_air_opt_kd_br_refs(auto c, auto cmp_m, auto vbits_m, auto loc_rng, auto cur_refs) {
  const auto ce = al_if(al_eq(xa_air_v_op_tag(c), al_sym("var")), [&]() { return al_get(cmp_m, xa_air_v_op_arg1(c)); }, [&]() { return nullptr; });
  if (al_is_null(ce)) {
    return al_cons(cur_refs, cur_refs);
  } else {
    const auto op = al_nth(int64_t{0}, ce);
    const auto a0 = al_nth(int64_t{1}, ce);
    const auto a1 = al_nth(int64_t{2}, ce);
    const auto r0 = xa_air_opt_kd_opnd(a0, loc_rng);
    const auto r1 = xa_air_opt_kd_opnd(a1, loc_rng);
    const auto c0 = al_if((al_is_pair(r0) && (al_head(r0) == al_tail(r0))), [&]() { return al_head(r0); }, [&]() { return nullptr; });
    const auto c1 = al_if((al_is_pair(r1) && (al_head(r1) == al_tail(r1))), [&]() { return al_head(r1); }, [&]() { return nullptr; });
    const auto orient = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) && (!al_is_null(c1))) {
        return al_list(xa_air_v_op_arg1(a0), c1, op);
      } else if (al_eq(xa_air_v_op_tag(a1), al_sym("var")) && (!al_is_null(c0))) {
        return al_list(xa_air_v_op_arg1(a1), c0, xa_air_opt_kd_flip_cmp(op));
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(orient)) {
      return al_cons(cur_refs, cur_refs);
    } else {
      const auto v = al_nth(int64_t{0}, orient);
      const auto k = al_nth(int64_t{1}, orient);
      const auto nop = al_nth(int64_t{2}, orient);
      const auto bs = xa_air_opt_kd_cmp_bounds(nop, k);
      const auto tr = al_head(bs);
      const auto fr = al_tail(bs);
      const auto vb = al_get(vbits_m, v);
      const auto trs0 = al_if(al_is_null(tr), [&]() { return cur_refs; }, [&]() { return al_cons(al_cons(v, tr), cur_refs); });
      const auto trs = al_if(((!al_is_null(tr)) && (!al_is_null(vb))), [&]() { return xa_air_opt_kd_add_ref_aliases(vb, tr, trs0); }, [&]() { return trs0; });
      const auto frs0 = al_if(al_is_null(fr), [&]() { return cur_refs; }, [&]() { return al_cons(al_cons(v, fr), cur_refs); });
      const auto frs = al_if(((!al_is_null(fr)) && (!al_is_null(vb))), [&]() { return xa_air_opt_kd_add_ref_aliases(vb, fr, frs0); }, [&]() { return frs0; });
      return al_cons(trs, frs);
    }
  }
}

/// Record all live outgoing edges of `term`.
// local
[[nodiscard]] AlVal xa_air_opt_kd_edges_all(auto args, auto r, auto rn, auto blkidx, auto pred_m, auto back_m, auto spec_m, auto blocks, auto loc_rng, auto cur_refs, auto pend_m, auto bpend_m, auto ref_m) {
  if (al_is_null(args)) {
    return al_list(pend_m, bpend_m, ref_m);
  } else {
    const auto a = al_head(args);
    const auto tag = xa_air_v_op_tag(a);
    const auto bref = [&]() -> AlVal {
      if (al_eq(tag, al_sym("blk-ref"))) {
        return a;
      } else if (al_eq(tag, al_sym("sw-arm"))) {
        return al_nth(int64_t{2}, a);
      } else {
        return nullptr;
      }
    }();
    const auto er = [&]() -> AlVal {
      if (al_is_null(bref)) {
        return al_list(pend_m, bpend_m, ref_m);
      } else {
        return xa_air_opt_kd_record_edge(
          bref,
          r,
          rn,
          blkidx,
          pred_m,
          back_m,
          spec_m,
          blocks,
          loc_rng,
          cur_refs,
          pend_m,
          bpend_m,
          ref_m
        );
      }
    }();
    return xa_air_opt_kd_edges_all(
      al_tail(args),
      r,
      rn,
      blkidx,
      pred_m,
      back_m,
      spec_m,
      blocks,
      loc_rng,
      cur_refs,
      al_nth(int64_t{0}, er),
      al_nth(int64_t{1}, er),
      al_nth(int64_t{2}, er)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_kd_edges(auto term, auto r, auto rn, auto blkidx, auto pred_m, auto back_m, auto spec_m, auto blocks, auto loc_rng, auto fold_m, auto cmp_m, auto vbits_m, auto cur_refs, auto pend_m, auto bpend_m, auto ref_m) {
  if (al_is_null(term)) {
    return al_list(pend_m, bpend_m, ref_m);
  } else {
    const auto op = al_str(xa_air_term_op(term));
    const auto args = xa_air_term_args(term);
    if (al_equal(op, "br") &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_is_pair(al_tail(al_tail(args)))) {
      const auto cv = al_if(al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")), [&]() { return al_get(fold_m, xa_air_v_op_arg1(al_head(args))); }, [&]() { return nullptr; });
      if (al_eq(cv, al_sym("true"))) {
        return xa_air_opt_kd_record_edge(
          al_nth(int64_t{1}, args),
          r,
          rn,
          blkidx,
          pred_m,
          back_m,
          spec_m,
          blocks,
          loc_rng,
          cur_refs,
          pend_m,
          bpend_m,
          ref_m
        );
      } else if (al_eq(cv, al_sym("false"))) {
        return xa_air_opt_kd_record_edge(
          al_nth(int64_t{2}, args),
          r,
          rn,
          blkidx,
          pred_m,
          back_m,
          spec_m,
          blocks,
          loc_rng,
          cur_refs,
          pend_m,
          bpend_m,
          ref_m
        );
      } else {
        const auto brs = xa_air_opt_kd_br_refs(al_head(args), cmp_m, vbits_m, loc_rng, cur_refs);
        const auto tloc = xa_air_opt_kd_apply_refs(al_head(brs), loc_rng);
        const auto floc = xa_air_opt_kd_apply_refs(al_tail(brs), loc_rng);
        const auto e1 = xa_air_opt_kd_record_edge(
          al_nth(int64_t{1}, args),
          r,
          rn,
          blkidx,
          pred_m,
          back_m,
          spec_m,
          blocks,
          tloc,
          al_head(brs),
          pend_m,
          bpend_m,
          ref_m
        );
        return xa_air_opt_kd_record_edge(
          al_nth(int64_t{2}, args),
          r,
          rn,
          blkidx,
          pred_m,
          back_m,
          spec_m,
          blocks,
          floc,
          al_tail(brs),
          al_nth(int64_t{0}, e1),
          al_nth(int64_t{1}, e1),
          al_nth(int64_t{2}, e1)
        );
      }
    } else {
      return xa_air_opt_kd_edges_all(
        args,
        r,
        rn,
        blkidx,
        pred_m,
        back_m,
        spec_m,
        blocks,
        loc_rng,
        cur_refs,
        pend_m,
        bpend_m,
        ref_m
      );
    }
  }
}

/// Join incoming edge argument tuples `edges` into one list of intervals per block parameter.
// local
[[nodiscard]] AlVal xa_air_opt_kd_join_col(auto edges, auto acc) {
  if (al_is_null(edges)) {
    return acc;
  } else if (al_is_null(acc)) {
    return nullptr;
  } else {
    return xa_air_opt_kd_join_col(al_tail(edges), xa_air_opt_kd_join(acc, al_head(al_head(edges))));
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_kd_join_edges(auto params, auto edges, auto acc) {
  if (al_is_null(params)) {
    return al_reverse(acc);
  } else {
    const auto j = al_if(al_is_null(edges), [&]() { return nullptr; }, [&]() { return xa_air_opt_kd_join_col(al_tail(edges), al_head(al_head(edges))); });
    return xa_air_opt_kd_join_edges(
      al_tail(params),
      al_if(al_is_null(edges), [&]() { return nullptr; }, [&]() { return xa_air_opt_kb_tails(edges, nullptr); }),
      al_cons(j, acc)
    );
  }
}

/// Bind a list of parameter intervals `pvals` into `rng-m`.
// local
[[nodiscard]] AlVal xa_air_opt_kd_bind_params(auto params, auto pvals, auto rng_m) {
  if (al_is_null(params) || al_is_null(pvals)) {
    return rng_m;
  } else {
    const auto v = al_head(pvals);
    return xa_air_opt_kd_bind_params(
      al_tail(params),
      al_tail(pvals),
      al_if(al_is_null(v), [&]() { return rng_m; }, [&]() { return al_put(rng_m, xa_air_v_param_name(al_head(params)), v); })
    );
  }
}

/// Single RPO walk for `xa-air-opt-kd-fn`; returns `(rng-m fold-m div-rw-m live-m seen-hdr-m bpend-m pend-m)`.
// local
[[nodiscard]] AlVal xa_air_opt_kd_walk(auto rpo, auto blocks, auto blkidx, auto rn, auto valtbl, auto pred_m, auto back_m, auto spec_m, auto hdr_in_m, auto st, auto pend_m, auto bpend_m, auto ref_m, auto live_m, auto seen_hdr_m) {
  if (al_is_null(rpo)) {
    return al_list(
      al_at_c<0>(st),
      al_at_c<2>(st),
      al_at_c<7>(st),
      live_m,
      seen_hdr_m,
      bpend_m,
      pend_m
    );
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto edges = al_get(pend_m, b);
    const auto seeded0 = ((b == int64_t{0}) && al_has(hdr_in_m, int64_t{0}));
    const auto special = al_or(
      ((b == int64_t{0}) && (!al_truthy(seeded0))),
      [&]() -> AlVal {
        return al_or(
          al_has(spec_m, b),
          [&]() -> AlVal {
            return xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler");
          }
        );
      }
    );
    const auto is_hdr = ((!al_truthy(special)) && al_has(back_m, b));
    if ((!al_truthy(special)) &&
      (!al_truthy(seeded0)) &&
      al_is_null(edges) &&
      (!al_truthy(is_hdr))) {
      return xa_air_opt_kd_walk(
        al_tail(rpo),
        blocks,
        blkidx,
        rn,
        valtbl,
        pred_m,
        back_m,
        spec_m,
        hdr_in_m,
        st,
        pend_m,
        bpend_m,
        ref_m,
        live_m,
        seen_hdr_m
      );
    } else {
      const auto params = xa_air_blk_params(blk);
      const auto pvals = [&]() -> AlVal {
        if (al_is_null(params)) {
          return nullptr;
        } else if (al_truthy(special)) {
          return nullptr;
        } else if ((al_truthy(is_hdr) || al_truthy(seeded0)) && al_has(hdr_in_m, b)) {
          return al_get(hdr_in_m, b);
        } else if (al_is_null(edges) || al_truthy(xa_air_opt_kb_any_top_p(edges))) {
          return nullptr;
        } else {
          return xa_air_opt_kd_join_edges(params, edges, nullptr);
        }
      }();
      const auto nseen = al_if(al_truthy(is_hdr), [&]() { return al_put(seen_hdr_m, b, pvals); }, [&]() { return seen_hdr_m; });
      const auto rng1 = xa_air_opt_kd_bind_params(params, pvals, al_at_c<0>(st));
      const auto cur_refs = al_get(ref_m, b);
      const auto loc1 = xa_air_opt_kd_apply_refs(cur_refs, rng1);
      const auto st0 = std::vector<AlVal>{
        rng1,
        loc1,
        al_at_c<2>(st),
        al_at_c<3>(st),
        al_at_c<4>(st),
        al_at_c<5>(st),
        al_at_c<6>(st),
        al_at_c<7>(st),
      };
      const auto insts = xa_air_blk_insts(blk);
      const auto st1 = xa_air_opt_kd_insts(insts, int64_t{0}, al_len(insts), valtbl, st0);
      const auto er = xa_air_opt_kd_edges(
        xa_air_blk_term(blk),
        xa_air_opt_rn_get(rn, b),
        rn,
        blkidx,
        pred_m,
        back_m,
        spec_m,
        blocks,
        al_at_c<1>(st1),
        al_at_c<2>(st1),
        al_at_c<3>(st1),
        al_at_c<4>(st1),
        cur_refs,
        pend_m,
        bpend_m,
        ref_m
      );
      return xa_air_opt_kd_walk(
        al_tail(rpo),
        blocks,
        blkidx,
        rn,
        valtbl,
        pred_m,
        back_m,
        spec_m,
        hdr_in_m,
        st1,
        al_nth(int64_t{0}, er),
        al_nth(int64_t{1}, er),
        al_nth(int64_t{2}, er),
        al_put(live_m, b, true),
        nseen
      );
    }
  }
}

/// Widen one header parameter from `old` to `joined` at pass `step` (1..3: exact join so multi-mode FSMs wake up,
/// 4..5: widen moving ends keeping >=0, 6+: top).
// local
[[nodiscard]] AlVal xa_air_opt_kd_widen_one(auto old, auto j, int64_t step) {
  if (al_truthy(xa_air_opt_kd_le_p(j, old))) {
    return old;
  } else if (al_is_null(j) || (step >= int64_t{6})) {
    return nullptr;
  } else if (al_is_null(old) || (step <= int64_t{3})) {
    return j;
  } else {
    const auto nlo = [&]() -> AlVal {
      if (al_head(j) >= al_head(old)) {
        return al_head(old);
      } else if (al_head(j) >= int64_t{0}) {
        return int64_t{0};
      } else {
        return xa_air_opt_kd_min64();
      }
    }();
    const auto nhi = al_if((al_tail(j) <= al_tail(old)), [&]() { return al_tail(old); }, [&]() { return xa_air_opt_kd_max64(); });
    return xa_air_opt_kd_mk(nlo, nhi);
  }
}

/// Check whether all parameters of one header converged (`joined <= seed`), building widened tuple if not.
// local
[[nodiscard]] AlVal xa_air_opt_kd_check_hdr_ps(auto params, auto seed, auto bvals, int64_t step, auto acc, auto ok) {
  if (al_is_null(params)) {
    return al_cons(ok, al_reverse(acc));
  } else {
    const auto s0 = al_if(al_is_pair(seed), [&]() { return al_head(seed); }, [&]() { return nullptr; });
    const auto j0 = al_if(al_is_pair(bvals), [&]() { return xa_air_opt_kd_join(s0, al_head(bvals)); }, [&]() { return s0; });
    const auto ok1 = al_and(ok, [&]() -> AlVal { return xa_air_opt_kd_le_p(j0, s0); });
    const auto w = xa_air_opt_kd_widen_one(s0, j0, step);
    return xa_air_opt_kd_check_hdr_ps(
      al_tail(params),
      al_if(al_is_pair(seed), [&]() { return al_tail(seed); }, [&]() { return nullptr; }),
      al_if(al_is_pair(bvals), [&]() { return al_tail(bvals); }, [&]() { return nullptr; }),
      step,
      al_cons(w, acc),
      ok1
    );
  }
}

/// Verify all loop headers in `hdrs` against ALL incoming edges (forward `pend-m`, back `bpend-m`, and
/// entry seed `entry-seed` when `h == 0`); returns `(all-ok . next-hdr-m)`.
// local
[[nodiscard]] AlVal xa_air_opt_kd_check_hdrs(auto hdrs, auto blocks, auto seen_hdr_m, auto bpend_m, auto pend_m, auto entry_seed, int64_t step, auto next_m, auto ok) {
  if (al_is_null(hdrs)) {
    return al_cons(ok, next_m);
  } else {
    const auto h = al_head(hdrs);
    const auto blk = al_vec_ref(blocks, h);
    const auto params = xa_air_blk_params(blk);
    const auto fedges = al_get(pend_m, h);
    const auto bedges = al_get(bpend_m, h);
    const auto all0 = xa_append_fast(fedges, bedges);
    const auto all_edges = al_if(((h == int64_t{0}) && (!al_is_null(entry_seed))), [&]() { return al_cons(entry_seed, all0); }, [&]() { return all0; });
    if (al_is_null(params) || al_is_null(all_edges)) {
      return xa_air_opt_kd_check_hdrs(
        al_tail(hdrs),
        blocks,
        seen_hdr_m,
        bpend_m,
        pend_m,
        entry_seed,
        step,
        next_m,
        ok
      );
    } else if (al_truthy(xa_air_opt_kb_any_top_p(all_edges))) {
      const auto seed = al_get(seen_hdr_m, h);
      const auto all_top = xa_air_opt_kd_all_nil_p(seed);
      const auto zeros = xa_air_opt_kd_nils(params, nullptr);
      return xa_air_opt_kd_check_hdrs(
        al_tail(hdrs),
        blocks,
        seen_hdr_m,
        bpend_m,
        pend_m,
        entry_seed,
        step,
        al_put(next_m, h, zeros),
        al_and(ok, [&]() -> AlVal { return all_top; })
      );
    } else {
      const auto seed = al_get(seen_hdr_m, h);
      const auto aj = xa_air_opt_kd_join_edges(params, all_edges, nullptr);
      const auto cr = xa_air_opt_kd_check_hdr_ps(params, seed, aj, step, nullptr, true);
      return xa_air_opt_kd_check_hdrs(
        al_tail(hdrs),
        blocks,
        seen_hdr_m,
        bpend_m,
        pend_m,
        entry_seed,
        step,
        al_put(next_m, h, al_tail(cr)),
        al_and(ok, [&]() -> AlVal { return al_head(cr); })
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_kd_all_nil_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_null(al_head(xs))) {
    return nullptr;
  } else {
    return xa_air_opt_kd_all_nil_p(al_tail(xs));
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_kd_nils(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_air_opt_kd_nils(al_tail(xs), al_cons(nullptr, acc));
  }
}

/// Bounded fixed-point driver (up to 9 walks; returns nil conservatively if any header does not reach a
/// verified post-fixed-point across all forward, back, and entry-seed edges).
// local
[[nodiscard]] AlVal xa_air_opt_kd_fp(auto rpo, auto blocks, auto blkidx, auto rn, auto valtbl, auto pred_m, auto back_m, auto spec_m, auto entry_seed, auto hdr_in_m, int64_t step) {
  const auto st0 = std::vector<AlVal>{
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
  };
  const auto wr = xa_air_opt_kd_walk(
    rpo,
    blocks,
    blkidx,
    rn,
    valtbl,
    pred_m,
    back_m,
    spec_m,
    hdr_in_m,
    st0,
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{}
  );
  if (al_len(back_m) == int64_t{0}) {
    return wr;
  } else {
    const auto init_m = al_if(al_is_null(entry_seed), [&]() { return AlMap{}; }, [&]() { return al_put(AlMap{}, int64_t{0}, entry_seed); });
    const auto cr = xa_air_opt_kd_check_hdrs(
      al_map_keys(back_m),
      blocks,
      al_nth(int64_t{4}, wr),
      al_nth(int64_t{5}, wr),
      al_nth(int64_t{6}, wr),
      entry_seed,
      step,
      init_m,
      true
    );
    if (al_truthy(al_head(cr))) {
      return wr;
    } else if (step >= int64_t{9}) {
      return nullptr;
    } else {
      return xa_air_opt_kd_fp(
        rpo,
        blocks,
        blkidx,
        rn,
        valtbl,
        pred_m,
        back_m,
        spec_m,
        entry_seed,
        al_tail(cr),
        al_fx_add(step, int64_t{1})
      );
    }
  }
}

/// Rewrite instructions of one live block from verified `xa-air-opt-kd-fp` output.
// local
[[nodiscard]] AlVal xa_air_opt_kd_rw_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto rng_m, auto fold_m, auto div_rw_m, auto acc, auto chg) {
  if (i >= n) {
    if (al_truthy(chg)) {
      return xa_air_list_to_vec(al_reverse(acc));
    } else {
      return nullptr;
    }
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto dn = al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    const auto opstr = al_str(xa_air_inst_op(ins));
    const auto tv = al_if(al_is_null(dn), [&]() { return nullptr; }, [&]() { return al_get(fold_m, dn); });
    const auto drw = al_if(al_is_null(dn), [&]() { return nullptr; }, [&]() { return al_get(div_rw_m, dn); });
    const auto rv = al_if(al_is_null(dn), [&]() { return nullptr; }, [&]() { return al_get(rng_m, dn); });
    const auto nins = [&]() -> AlVal {
      if (al_is_null(dn)) {
        return nullptr;
      } else if (!al_is_null(tv)) {
        return xa_air_opt_l_b1_fold_inst(
          dsts,
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins),
          al_eq(tv, al_sym("true"))
        );
      } else if (!al_is_null(drw)) {
        return xa_air_opt_kd_div_rw(ins, opstr, drw);
      } else if (al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "i64") &&
        al_is_pair(rv) &&
        (al_head(rv) == al_tail(rv)) &&
        al_truthy(xa_air_l_fixnum_fits(al_head(rv))) &&
        (al_truthy(xa_air_opt_kb_int_op_p(opstr)) || al_equal(opstr, "l.val.bits")) &&
        (!(al_truthy(xa_air_opt_kb_const_form_p(ins, al_head(rv)))))) {
        return xa_air_mk_inst(
          dsts,
          "l.add",
          al_list(al_list(al_sym("imm-i"), al_head(rv)), al_list(al_sym("imm-i"), int64_t{0})),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          nullptr
        );
      } else {
        return nullptr;
      }
    }();
    return xa_air_opt_kd_rw_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      rng_m,
      fold_m,
      div_rw_m,
      al_if(al_is_pair(nins), [&]() { return xa_append_fast(nins, acc); }, [&]() { return al_cons(al_if(al_is_null(nins), [&]() { return ins; }, [&]() { return nins; }), acc); }),
      al_or(chg, [&]() -> AlVal { return (!al_is_null(nins)); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_kd_rw_blks(auto rpo, auto blocks, auto live_m, auto rng_m, auto fold_m, auto div_rw_m, auto blks_m, auto folded) {
  if (al_is_null(rpo)) {
    return al_cons(blks_m, folded);
  } else {
    const auto b = al_head(rpo);
    if (!(al_has(live_m, b))) {
      return xa_air_opt_kd_rw_blks(
        al_tail(rpo),
        blocks,
        live_m,
        rng_m,
        fold_m,
        div_rw_m,
        blks_m,
        folded
      );
    } else {
      const auto blk = al_vec_ref(blocks, b);
      const auto insts = xa_air_blk_insts(blk);
      const auto ni = xa_air_opt_kd_rw_insts(
        insts,
        int64_t{0},
        al_len(insts),
        rng_m,
        fold_m,
        div_rw_m,
        nullptr,
        nullptr
      );
      const auto term = xa_air_blk_term(blk);
      const auto nterm = xa_air_opt_cfold_term(term, fold_m);
      const auto tchg = (!(al_eq(nterm, term)));
      return xa_air_opt_kd_rw_blks(
        al_tail(rpo),
        blocks,
        live_m,
        rng_m,
        fold_m,
        div_rw_m,
        [&]() -> AlVal {
          if (al_is_null(ni) && (!al_truthy(tchg))) {
            return blks_m;
          } else {
            return al_put(blks_m, b, xa_air_mk_blk(
              xa_air_blk_id(blk),
              xa_air_blk_name(blk),
              xa_air_blk_params(blk),
              al_if(al_is_null(ni), [&]() { return insts; }, [&]() { return ni; }),
              nterm,
              xa_air_blk_attrs(blk)
            ));
          }
        }(),
        al_or(folded, [&]() -> AlVal { return tchg; })
      );
    }
  }
}

/// Public entry: range-aware division narrowing + floor-div sign-adjust folding + branch-refined constant folding.
/// Optional `entry-seed` (list of initial parameter intervals for verified non-escaping `mod-local` functions) seeds block 0.
[[nodiscard]] AlVal xa_air_opt_kd_fn_seeded(auto fn, auto entry_seed) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  if ((nb == int64_t{0}) ||
    ((!(al_truthy(xa_air_opt_kd_has_div_blks(blocks, int64_t{0}, nb)))) &&
      (al_is_null(entry_seed) ||
        (!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
        (nb > int64_t{128})))) {
    return fn;
  } else {
    const auto valtbl = xa_air_fn_valtbl(fn);
    const auto blkidx = xa_air_fn_blkidx(fn);
    const auto has_hnd = xa_air_opt_has_handler_p(blocks, int64_t{0}, nb);
    const auto rr = xa_air_opt_blks_rpo_opt(blocks, blkidx, has_hnd);
    const auto rpo = al_head(rr);
    const auto rn = al_tail(rr);
    const auto back_m = xa_air_opt_kb_back(rpo, blocks, rn, blkidx, AlMap{});
    const auto spec_m = xa_air_opt_kb_spec_scan(rpo, blocks, blkidx, AlMap{});
    const auto pred_m = xa_air_opt_kd_preds(rpo, blocks, blkidx, AlMap{});
    const auto hdr0 = al_if(al_is_null(entry_seed), [&]() { return AlMap{}; }, [&]() { return al_put(AlMap{}, int64_t{0}, entry_seed); });
    const auto wr = xa_air_opt_kd_fp(
      rpo,
      blocks,
      blkidx,
      rn,
      valtbl,
      pred_m,
      back_m,
      spec_m,
      entry_seed,
      hdr0,
      int64_t{1}
    );
    if (al_is_null(wr) ||
      (al_is_null(entry_seed) &&
        (al_len(al_nth(int64_t{1}, wr)) == int64_t{0}) &&
        (al_len(al_nth(int64_t{2}, wr)) == int64_t{0}))) {
      return fn;
    } else {
      const auto rw = xa_air_opt_kd_rw_blks(
        rpo,
        blocks,
        al_nth(int64_t{3}, wr),
        al_nth(int64_t{0}, wr),
        al_nth(int64_t{1}, wr),
        al_nth(int64_t{2}, wr),
        AlMap{},
        nullptr
      );
      if (al_len(al_head(rw)) == int64_t{0}) {
        return fn;
      } else if (al_truthy(al_tail(rw))) {
        return xa_air_opt_l_cfg_dce(
          xa_air_opt_rebuild_fn_bi(
            fn,
            xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, al_head(rw), nullptr),
            blkidx
          )
        );
      } else {
        return xa_air_opt_rebuild_fn_bi(
          fn,
          xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, al_head(rw), nullptr),
          blkidx
        );
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_kd_fn(auto fn) {
  return xa_air_opt_kd_fn_seeded(fn, nullptr);
}

/// Match constant multipliers `2^k - 1` (`sub`), `2^k + 1` (`add`), or `(2^k - 1) * 8` (`sub8`) for `k in 2..16`.
[[nodiscard]] AlVal xa_air_opt_l_mul_k_shape(auto c) {
  if ((!al_is_int(c)) || al_is_f64(c) || (c <= int64_t{2}) || (c > int64_t{524280})) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto k = xa_air_opt_pow2_exp((c + int64_t{1}));
    return ((k >= int64_t{2}) && (k <= int64_t{16}));
  }())) {
    return al_list(al_sym("sub"), xa_air_opt_pow2_exp((c + int64_t{1})));
  } else if (al_truthy([&]() -> AlVal {
    const auto k = xa_air_opt_pow2_exp((c - int64_t{1}));
    return ((k >= int64_t{2}) && (k <= int64_t{16}));
  }())) {
    return al_list(al_sym("add"), xa_air_opt_pow2_exp((c - int64_t{1})));
  } else if ((al_mod(c, int64_t{8}) == int64_t{0}) &&
    al_truthy([&]() -> AlVal {
      const auto k = xa_air_opt_pow2_exp((al_div(c, int64_t{8}) + int64_t{1}));
      return ((k >= int64_t{2}) && (k <= int64_t{16}));
    }())) {
    return al_list(al_sym("sub8"), xa_air_opt_pow2_exp((al_div(c, int64_t{8}) + int64_t{1})));
  } else {
    return nullptr;
  }
}

/// Match `l.mul` by `2^k +/- 1` or tagged `(l.sar tag0_y 3) * (8 * C)`:
///   - `C = 2^k - 1`: returns `("l.sub" y k t)` (replaces sar+mul with `(y << k) - y`)
///   - general `C` fitting signed 32-bit (`|C| > 1`): returns `("l.mul" y C t)` (drops `asr 3` + shrinks imm64 -> imm32!)
///   - plain `2^k +/- 1`: returns `("l.sub"/"l.add" x k tag0-p)`.
[[nodiscard]] AlVal xa_air_opt_l_match_mul_k(auto opstr, auto a0, auto a1, auto ca, auto cb, auto def_m, auto tag0_m) {
  if (!(al_equal(opstr, "l.mul"))) {
    return nullptr;
  } else {
    const auto right_p = ((!al_is_null(cb)) && al_is_null(ca));
    const auto left_p = ((!al_is_null(ca)) && al_is_null(cb));
    const auto x_op = [&]() -> AlVal {
      if (al_truthy(right_p)) {
        return a0;
      } else if (al_truthy(left_p)) {
        return a1;
      } else {
        return nullptr;
      }
    }();
    const auto c = [&]() -> AlVal {
      if (al_truthy(right_p)) {
        return al_tail(cb);
      } else if (al_truthy(left_p)) {
        return al_tail(ca);
      } else {
        return int64_t{0};
      }
    }();
    const auto sh = al_if(al_is_null(x_op), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_mul_k_shape(c); });
    if ((!al_is_null(sh)) && al_eq(al_head(sh), al_sym("sub8"))) {
      const auto dx = al_if(al_eq(xa_air_v_op_tag(x_op), al_sym("var")), [&]() { return al_get(def_m, xa_air_v_op_arg1(x_op)); }, [&]() { return nullptr; });
      if (al_is_pair(dx) &&
        al_eq(al_head(dx), al_sym("sar")) &&
        (al_nth(int64_t{2}, dx) == int64_t{3}) &&
        al_truthy(xa_air_opt_l_op_tag0_p(al_nth(int64_t{1}, dx), tag0_m))) {
        return al_list("l.sub", al_nth(int64_t{1}, dx), al_nth(int64_t{1}, sh), true);
      } else {
        return nullptr;
      }
    } else if (!al_is_null(sh)) {
      return al_list(
        (al_eq(al_head(sh), al_sym("sub")) ? "l.sub" : "l.add"),
        x_op,
        al_nth(int64_t{1}, sh),
        xa_air_opt_l_op_tag0_p(x_op, tag0_m)
      );
    } else if ((!al_is_null(x_op)) &&
      al_is_int(c) &&
      (!al_is_f64(c)) &&
      (al_mod(c, int64_t{8}) == int64_t{0}) &&
      al_truthy([&]() -> AlVal {
        const auto q = al_div(c, int64_t{8});
        return al_and(
          (!(q == int64_t{0})),
          [&]() -> AlVal {
            return al_and(
              (!(q == int64_t{1})),
              [&]() -> AlVal {
                return al_and((!(q == int64_t{-1})), [&]() -> AlVal { return xa_air_opt_kb_imm32_p(q); });
              }
            );
          }
        );
      }())) {
      const auto dx = al_if(al_eq(xa_air_v_op_tag(x_op), al_sym("var")), [&]() { return al_get(def_m, xa_air_v_op_arg1(x_op)); }, [&]() { return nullptr; });
      if (al_is_pair(dx) &&
        al_eq(al_head(dx), al_sym("sar")) &&
        (al_nth(int64_t{2}, dx) == int64_t{3}) &&
        al_truthy(xa_air_opt_l_op_tag0_p(al_nth(int64_t{1}, dx), tag0_m))) {
        return al_list("l.mul", al_nth(int64_t{1}, dx), al_div(c, int64_t{8}), true);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Emit the strength-reduced `l.mul` rewrite matched by `xa-air-opt-l-match-mul-k` and resume `xa-air-opt-l-sr-insts`.
[[nodiscard]] AlVal xa_air_opt_l_sr_mul_k(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto d0, auto dsts, auto facts, auto isrc, auto attrs, auto mk) {
  const auto nt0 = al_if(al_truthy(al_nth(int64_t{3}, mk)), [&]() { return al_put(tag0_m, d0, true); }, [&]() { return tag0_m; });
  if (al_equal(al_nth(int64_t{0}, mk), "l.mul")) {
    const auto nins = xa_air_mk_inst(
      dsts,
      "l.mul",
      al_list(al_nth(int64_t{1}, mk), al_list(al_sym("imm-i"), al_nth(int64_t{2}, mk))),
      facts,
      isrc,
      attrs
    );
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      nt0,
      ci64_m,
      cb1_m,
      not_b1_m,
      def_m,
      subst,
      ext1,
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, true),
      true
    );
  } else {
    const auto tr = xa_air_opt_fresh_var("_sr_mk_", tmp_id, valtbl);
    const auto tv = al_head(tr);
    const auto i1 = xa_air_mk_inst(
      al_list(al_list(tv, "i64")),
      "l.shl",
      al_list(al_nth(int64_t{1}, mk), al_list(al_sym("imm-i"), al_nth(int64_t{2}, mk))),
      nullptr,
      isrc,
      nullptr
    );
    const auto i2 = xa_air_mk_inst(
      dsts,
      al_nth(int64_t{0}, mk),
      al_list(al_list(al_sym("var"), tv), al_nth(int64_t{1}, mk)),
      facts,
      isrc,
      attrs
    );
    const auto acc0 = al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); });
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      nt0,
      ci64_m,
      cb1_m,
      not_b1_m,
      def_m,
      subst,
      ext1,
      al_tail(tr),
      al_cons(i2, al_cons(i1, acc0)),
      true
    );
  }
}

/// Call-free natural-loop non-imm32 constant hoisting (`xa-air-opt-l-hoist-imm64-fn`):
/// Hoists up to 2 repeated or multi-insn non-imm32 `imm-i` constants (`> 32-bit`) out of call-free loops into the
/// loop preheader (never crossing a GC safepoint).
// local
[[nodiscard]] AlVal xa_air_opt_lh_blk_safe_p(std::vector<AlVal> insts, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if (al_truthy(xa_air_opt_ci64_barrier_p(al_vec_ref(insts, i)))) {
    return nullptr;
  } else {
    return xa_air_opt_lh_blk_safe_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

[[nodiscard]] AlVal xa_air_opt_lh_loop_safe_p(auto bids, auto bm) {
  if (al_is_null(bids)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto iv = al_get(bm, al_head(bids));
    return (!(al_truthy(xa_air_opt_lh_blk_safe_p(iv, int64_t{0}, al_len(iv)))));
  }())) {
    return nullptr;
  } else {
    return xa_air_opt_lh_loop_safe_p(al_tail(bids), bm);
  }
}

/// Hoist non-imm32 constants from 64-bit multiplies and wrapping ALU (`l.add`/`l.sub`/`l.xor`): keeps
/// 1-insn AArch64 bitmask immediates (`and-bm`) and `tag0` bitmask proofs from `l.fix.word` untouched.
// local
[[nodiscard]] AlVal xa_air_opt_lh_op_ok_p(auto op) {
  return (al_equal(op, "l.umulh") ||
    al_equal(op, "l.mulh") ||
    al_equal(op, "l.mul") ||
    al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.xor"));
}

// local
[[nodiscard]] AlVal xa_air_opt_lh_count_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto cnt_m, auto ks) {
  if (i >= n) {
    return al_cons(cnt_m, ks);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto dsts = xa_air_inst_dsts(ins);
    const auto args = xa_air_inst_args(ins);
    if (al_truthy(xa_air_opt_lh_op_ok_p(op)) &&
      al_is_pair(dsts) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "i64") &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      (!(al_equal(op, "l.add") &&
        al_equal(al_nth(int64_t{1}, args), sexp(al_sym("imm-i"), int64_t{0})))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i"))) {
      const auto c = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
      if (al_is_int(c) && (!al_is_f64(c)) && (!al_truthy(xa_air_opt_kb_imm32_p(c)))) {
        const auto w = ((al_equal(op, "l.umulh") || al_equal(op, "l.mulh") || al_equal(op, "l.mul")) ? int64_t{6} : int64_t{2});
        const auto prev = al_if(al_has(cnt_m, c), [&]() { return al_get(cnt_m, c); }, [&]() { return int64_t{0}; });
        const auto nks = al_if((prev == int64_t{0}), [&]() { return al_cons(c, ks); }, [&]() { return ks; });
        return xa_air_opt_lh_count_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          al_put(cnt_m, c, al_fx_add(prev, w)),
          nks
        );
      } else {
        return xa_air_opt_lh_count_insts(insts, al_fx_add(i, int64_t{1}), n, cnt_m, ks);
      }
    } else {
      return xa_air_opt_lh_count_insts(insts, al_fx_add(i, int64_t{1}), n, cnt_m, ks);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_lh_count_blks(auto bids, auto bm, auto cnt_m, auto ks) {
  if (al_is_null(bids)) {
    return al_cons(cnt_m, ks);
  } else {
    const auto iv = al_get(bm, al_head(bids));
    const auto r = xa_air_opt_lh_count_insts(iv, int64_t{0}, al_len(iv), cnt_m, ks);
    return xa_air_opt_lh_count_blks(al_tail(bids), bm, al_head(r), al_tail(r));
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_lh_pick_best(auto ks, auto cnt_m, auto taken, auto best_k, int64_t best_w) {
  if (al_is_null(ks)) {
    return best_k;
  } else {
    const auto k = al_head(ks);
    const auto w = al_get(cnt_m, k);
    if ((!(al_has(taken, k))) && (w > best_w)) {
      return xa_air_opt_lh_pick_best(al_tail(ks), cnt_m, taken, k, w);
    } else {
      return xa_air_opt_lh_pick_best(al_tail(ks), cnt_m, taken, best_k, best_w);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_lh_pick_n(auto ks, auto cnt_m, auto valtbl, int64_t rem, int64_t id, auto km, auto ins_acc) {
  if (rem <= int64_t{0}) {
    return al_list(km, al_reverse(ins_acc), id);
  } else {
    const auto bk = xa_air_opt_lh_pick_best(ks, cnt_m, km, nullptr, int64_t{1});
    if (al_is_null(bk)) {
      return al_list(km, al_reverse(ins_acc), id);
    } else {
      const auto fr = xa_air_opt_fresh_var("_lhk_", id, valtbl);
      const auto vn = al_head(fr);
      const auto mi = xa_air_mk_inst(
        al_list(al_list(vn, "i64")),
        "l.add",
        al_list(al_list(al_sym("imm-i"), bk), al_list(al_sym("imm-i"), int64_t{0})),
        nullptr,
        nullptr,
        nullptr
      );
      return xa_air_opt_lh_pick_n(
        ks,
        cnt_m,
        valtbl,
        al_fx_sub(rem, int64_t{1}),
        al_tail(fr),
        al_put(km, bk, vn),
        al_cons(mi, ins_acc)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_lh_rw_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto km, auto acc, auto chg) {
  if (i >= n) {
    if (al_truthy(chg)) {
      return xa_air_list_to_vec(al_reverse(acc));
    } else {
      return nullptr;
    }
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto dsts = xa_air_inst_dsts(ins);
    const auto args = xa_air_inst_args(ins);
    const auto hit = al_and(
      xa_air_opt_lh_op_ok_p(op),
      [&]() -> AlVal {
        return (al_is_pair(dsts) &&
          al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "i64") &&
          al_is_pair(args) &&
          al_is_pair(al_tail(args)) &&
          (!(al_equal(op, "l.add") &&
            al_equal(al_nth(int64_t{1}, args), sexp(al_sym("imm-i"), int64_t{0})))) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
          al_has(km, xa_air_v_op_arg1(al_nth(int64_t{1}, args))));
      }
    );
    if (al_truthy(hit)) {
      const auto vn = al_get(km, xa_air_v_op_arg1(al_nth(int64_t{1}, args)));
      const auto nargs = al_cons(al_nth(int64_t{0}, args), al_cons(al_list(al_sym("var"), vn), al_tail(al_tail(args))));
      const auto nins = xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        xa_air_inst_op(ins),
        nargs,
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      return xa_air_opt_lh_rw_insts(insts, al_fx_add(i, int64_t{1}), n, km, al_cons(nins, acc), true);
    } else {
      return xa_air_opt_lh_rw_insts(insts, al_fx_add(i, int64_t{1}), n, km, al_cons(ins, acc), chg);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_lh_rw_blks(auto bids, auto bm, auto km) {
  if (al_is_null(bids)) {
    return bm;
  } else {
    const auto b = al_head(bids);
    const auto iv = al_get(bm, b);
    const auto nv = xa_air_opt_lh_rw_insts(iv, int64_t{0}, al_len(iv), km, nullptr, nullptr);
    return xa_air_opt_lh_rw_blks(
      al_tail(bids),
      al_if(al_is_null(nv), [&]() { return bm; }, [&]() { return al_put(bm, b, nv); }),
      km
    );
  }
}

/// Zero-alloc pre-check: true when `insts` contains an `l.mul`/`l.mulh`/`l.umulh` with a non-imm32 `imm-i` operand.
// local
[[nodiscard]] bool xa_air_opt_lh_insts_cand_p(std::vector<AlVal> insts, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
    if (al_truthy(xa_air_opt_lh_op_ok_p(op)) &&
      al_truthy([&]() -> AlVal {
        const auto args = xa_air_inst_args(ins);
        return al_and(
          al_is_pair(args),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_tail(args)),
              [&]() -> AlVal {
                return al_and(
                  al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      const auto c = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
                      return (al_is_int(c) && (!al_is_f64(c)) && (!al_truthy(xa_air_opt_kb_imm32_p(c))));
                    }();
                  }
                );
              }
            );
          }
        );
      }())) {
      return true;
    } else {
      return xa_air_opt_lh_insts_cand_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Zero-alloc pre-check across blocks `b..nb-1` before running RPO/dominator analysis for imm64 loop hoisting.
// local
[[nodiscard]] bool xa_air_opt_lh_has_cand_p(std::vector<AlVal> blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto is = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_opt_lh_insts_cand_p(is, int64_t{0}, al_len(is));
  }())) {
    return true;
  } else {
    return xa_air_opt_lh_has_cand_p(blocks, al_fx_add(b, int64_t{1}), nb);
  }
}

/// Hoist up to 2 non-imm32 constants from call-free natural loops into loop preheaders.
[[nodiscard]] AlVal xa_air_opt_l_hoist_imm64_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  const auto blkidx = xa_air_fn_blkidx(fn);
  if ((nb <= int64_t{1}) ||
    al_is_null(blkidx) ||
    (!(xa_air_opt_lh_has_cand_p(blocks, int64_t{0}, nb))) ||
    (!(al_truthy(xa_air_opt_licm_has_retreat_p(blocks, int64_t{0}, nb, blkidx)))) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb)) ||
    al_truthy(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(int64_t{0}, nb, nullptr), blocks))) {
    return fn;
  } else {
    const auto valtbl = xa_air_fn_valtbl(fn);
    const auto pri = xa_air_opt_blks_pri(blocks, blkidx);
    const auto preds_m = al_nth(int64_t{0}, pri);
    const auto rpo = al_nth(int64_t{1}, pri);
    const auto idom = al_nth(int64_t{2}, pri);
    const auto hm = xa_air_opt_licm_backedges(rpo, blocks, blkidx, idom, AlMap{});
    if (al_len(hm) == int64_t{0}) {
      return fn;
    } else {
      const auto rn = xa_air_opt_build_rpo_num(rpo, int64_t{0}, AlMap{});
      const auto bm0 = xa_air_opt_licm_bm_init(blocks, int64_t{0}, nb, AlMap{});
      const auto hdrs = xa_air_opt_licm_headers(rpo, hm, nullptr);
      const auto res = xa_air_opt_lh_loops(
        hdrs,
        hm,
        preds_m,
        rn,
        rpo,
        blocks,
        blkidx,
        valtbl,
        bm0,
        nullptr,
        int64_t{0},
        nullptr
      );
      if (!(al_truthy(al_nth(int64_t{3}, res)))) {
        return fn;
      } else {
        const auto blks = xa_air_opt_licm_blks_from_bm(blocks, int64_t{0}, nb, al_nth(int64_t{0}, res), nullptr);
        const auto blks2 = al_if(al_is_null(al_nth(int64_t{1}, res)), [&]() { return blks; }, [&]() { return xa_air_opt_licm_entry_pre(blks, al_nth(int64_t{1}, res), blkidx, valtbl); });
        return xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(blks2));
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_opt_lh_loops(auto hdrs, auto hm, auto preds_m, auto rn, auto rpo, auto blocks, auto blkidx, auto valtbl, auto bm, auto entry_ins, int64_t id, auto chg) {
  if (al_is_null(hdrs)) {
    return al_list(bm, entry_ins, id, chg);
  } else {
    const auto h = al_head(hdrs);
    const auto li = xa_air_opt_licm_loop_info(h, hm, preds_m, rn, rpo, bm, blocks, blkidx, valtbl);
    const auto bids = al_nth(int64_t{1}, li);
    const auto pre = al_nth(int64_t{2}, li);
    if (al_is_null(pre) ||
      (al_is_int(pre) && al_has(hm, pre)) ||
      (!(al_truthy(xa_air_opt_lh_loop_safe_p(bids, bm))))) {
      return xa_air_opt_lh_loops(
        al_tail(hdrs),
        hm,
        preds_m,
        rn,
        rpo,
        blocks,
        blkidx,
        valtbl,
        bm,
        entry_ins,
        id,
        chg
      );
    } else {
      const auto cr = xa_air_opt_lh_count_blks(bids, bm, AlMap{}, nullptr);
      const auto pr = xa_air_opt_lh_pick_n(al_tail(cr), al_head(cr), valtbl, int64_t{4}, id, AlMap{}, nullptr);
      const auto km = al_nth(int64_t{0}, pr);
      const auto pins = al_nth(int64_t{1}, pr);
      if (al_is_null(pins)) {
        return xa_air_opt_lh_loops(
          al_tail(hdrs),
          hm,
          preds_m,
          rn,
          rpo,
          blocks,
          blkidx,
          valtbl,
          bm,
          entry_ins,
          al_nth(int64_t{2}, pr),
          chg
        );
      } else {
        const auto bm1 = xa_air_opt_lh_rw_blks(bids, bm, km);
        if (al_eq(pre, al_sym("entry"))) {
          return xa_air_opt_lh_loops(
            al_tail(hdrs),
            hm,
            preds_m,
            rn,
            rpo,
            blocks,
            blkidx,
            valtbl,
            bm1,
            xa_append_fast(entry_ins, pins),
            al_nth(int64_t{2}, pr),
            true
          );
        } else {
          const auto pv = al_get(bm1, pre);
          const auto npv = xa_air_opt_licm_vec_append(pv, int64_t{0}, al_len(pv), pins, nullptr);
          return xa_air_opt_lh_loops(
            al_tail(hdrs),
            hm,
            preds_m,
            rn,
            rpo,
            blocks,
            blkidx,
            valtbl,
            al_put(bm1, pre, npv),
            entry_ins,
            al_nth(int64_t{2}, pr),
            true
          );
        }
      }
    }
  }
}

