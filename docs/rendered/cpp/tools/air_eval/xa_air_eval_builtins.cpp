// [Alien pure view (cpp) | 93 fns, 0 structs | 45 effectful]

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
template <typename C, typename D> inline auto al_list_head_or(const C& xs, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { xs.front(); xs.empty(); } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    return xs.empty() ? static_cast<E>(d) : xs.front();
  } else { (void)xs; return AlVal(d); }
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
inline AlVal al_values() { return {}; }
template <typename First, typename... Rest> inline std::decay_t<First> al_values(First&& first, Rest&&...) { return std::forward<First>(first); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_format_sexp(const AlVal&) { return {}; }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline AlVal al_write_stdout(const std::string&) { return nullptr; }

[[nodiscard]] std::tuple<AlVal, AlVal> xaire_return_rvals(XaaeAnyList rvals, XaaeAnyList dsts, bool is_tail, XaaeState st);
[[nodiscard]] AlVal xaire_step_map_fold(AlVal clo_v, AlVal acc_v, XaaePairList<AlVal, AlVal> entries, XaaeAnyList dsts, bool is_tail, XaaeState st);
[[nodiscard]] XaaeState xaire_push_task_rec(XaaeState st, auto fr, int64_t fid);
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_exec_clo_call(AlVal clo_v, XaaeAnyList call_args, XaaeAnyList dsts, bool is_tail, XaaeState st);
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_flatten_apply_args(XaaeAnyList args, XaaeGenSet dgen, XaaeMemMap mem, XaaeAnyList acc);
[[nodiscard]] XaaeAnyList xaire_fit_mv_vals(XaaeAnyList xs, int64_t n, XaaeAnyList acc);
[[nodiscard]] AlVal xaire_result_count_attr(XaaeAnyList attrs, XaaeAnyList args, XaaeEnvMap env);
[[nodiscard]] XaaeAnyList xaire_unwind_cstk_to(XaaeAnyList cstk, int64_t target_fid);
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_fmt_trap_vals(XaaeAnyList vals, XaaeGenSet dgen, XaaeMemMap mem, XaaeStrList acc);
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_step_map_inst(std::vector<AlVal> fn, std::vector<AlVal> blk, std::vector<AlVal> insts, int64_t ninsts, int64_t pc, AlMap env, int64_t fuel, int64_t cyc, XaaeState st);
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_step_slow_inst(XaaeAnyList inst, std::vector<AlVal> fn, std::vector<AlVal> blk, int64_t pc, XaaeEnvMap env, int64_t fuel, int64_t cyc, XaaeState st);
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_step_slow_term(XaaeAnyList term, std::vector<AlVal> fn, std::vector<AlVal> blk, int64_t pc, XaaeEnvMap env, int64_t fuel, int64_t cyc, XaaeState st);
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_step_fast_inst(std::vector<AlVal> fn, std::vector<AlVal> blk, std::vector<AlVal> finsts, int64_t ninsts, int64_t pc, std::vector<AlVal> regs, std::vector<AlVal> blks, int64_t fuel, int64_t cyc, XaaeState st);
[[nodiscard]] AlVal xaire_step_fast_term(std::vector<AlVal> fn, std::vector<AlVal> blk, int64_t pc, std::vector<AlVal> regs, std::vector<AlVal> blks, int64_t fuel, int64_t cyc, XaaeState st);

/// Tests whether a dereferenced scrutinee matches a parsed `switch` / `h.case` key descriptor.
[[nodiscard]] bool xaire_match_sw_key_p(AlVal v, XaaeAnyList kdesc) {
  const auto ktag = al_head(kdesc);
  if (al_eq(ktag, al_sym("k-int"))) {
    const auto nv = xaire_unwrap_strict_int(v);
    return (al_is_int(nv) && (nv == al_nth(int64_t{1}, kdesc)));
  } else if (al_eq(ktag, al_sym("k-sym"))) {
    return ((!al_is_null(v)) &&
      (!(al_eq(v, true))) &&
      al_is_sym(v) &&
      al_equal(al_str(v), al_nth(int64_t{1}, kdesc)));
  } else if (al_eq(ktag, al_sym("k-str"))) {
    return (al_is_str(v) && al_equal(v, al_nth(int64_t{1}, kdesc)));
  } else if (al_eq(ktag, al_sym("k-nil"))) {
    return al_is_null(v);
  } else if (al_eq(ktag, al_sym("k-t"))) {
    return al_eq(v, true);
  } else {
    return false;
  }
}

/// Scans `switch` / `h.case` arms in order, returning the first matching target block or trailing default `blk-ref`.
[[nodiscard]] AlVal xaire_match_case_arms(AlVal v, XaaeAnyList arms, XaaeGenSet dead_gens) {
  if (al_is_null(arms)) {
    return nullptr;
  } else {
    const auto arm = al_head(arms);
    if (al_eq(al_head(arm), al_sym("sw-arm"))) {
      if (xaire_match_sw_key_p(v, al_nth(int64_t{1}, arm))) {
        return al_nth(int64_t{2}, arm);
      } else {
        return xaire_match_case_arms(v, al_tail(arms), dead_gens);
      }
    } else if (al_eq(al_head(arm), al_sym("blk-ref"))) {
      return arm;
    } else {
      return xaire_match_case_arms(v, al_tail(arms), dead_gens);
    }
  }
}

/// Checks a function's attribute list for `var-results`, indicating variable-arity multi-value return padding.
[[nodiscard]] bool xaire_var_results_p(XaaeAnyList attrs) {
  if (al_is_null(attrs)) {
    return false;
  } else if (al_equal(xaire_ident_str(al_head(attrs)), "var-results")) {
    return true;
  } else {
    return xaire_var_results_p(al_tail(attrs));
  }
}

/// Determines whether a call site should pad/truncate multi-value returns (indirect/MV/builtin calls or `var-results` callees).
[[nodiscard]] bool xaire_call_fills_results_p(std::vector<AlVal> callee_fn, XaaeState st) {
  const auto ins = al_vec_ref(al_at_c<3>(xaire_st_blk(st)), xaire_st_pc(st));
  const auto op = al_nth(int64_t{2}, ins);
  const auto args = al_nth(int64_t{3}, ins);
  const auto rname = al_if((al_equal(op, "call.rt") && al_is_pair(args)), [&]() { return al_nth(int64_t{1}, al_head(args)); }, [&]() { return nullptr; });
  return (al_equal(op, "call.clo") ||
    al_equal(op, "h.mv.call") ||
    al_equal(rname, "rt_b_funcall") ||
    al_equal(rname, "rt_b_apply") ||
    xaire_var_results_p(al_at_c<7>(callee_fn)) ||
    (xaire_list_len(al_at_c<3>(callee_fn)) >= int64_t{1}));
}

/// Removes any existing occurrence of guard kind `k` from a pending ret-guard list before move-to-front insertion.
[[nodiscard]] AlVal xaire_rg_remove(auto k, auto rgs, auto acc) {
  if (al_is_null(rgs)) {
    return al_reverse(acc);
  } else if (al_equal(k, al_head(rgs))) {
    return xaire_rg_remove(k, al_tail(rgs), acc);
  } else {
    return xaire_rg_remove(k, al_tail(rgs), al_cons(al_head(rgs), acc));
  }
}

/// Inserts guard kind `k` at the front of the active frame's pending ret-guard list (preserving inner-to-outer order).
[[nodiscard]] AlVal xaire_rg_add(auto k, auto rgs) {
  if (al_is_null(k)) {
    return rgs;
  } else {
    return al_cons(k, xaire_rg_remove(k, rgs, nullptr));
  }
}

/// Extracts the string kind from a terminator's `(attr ret-guard <kind>)` attribute, or nil when absent.
[[nodiscard]] AlVal xaire_term_retguard(auto attrs) {
  if (al_is_null(attrs)) {
    return nullptr;
  } else if (al_is_pair(al_head(attrs)) &&
    al_equal(xaire_ident_str(al_head(al_head(attrs))), "ret-guard") &&
    al_is_pair(al_tail(al_head(attrs)))) {
    const auto v = al_nth(int64_t{1}, al_head(attrs));
    if (al_is_str(v)) {
      return v;
    } else if (al_is_sym(v)) {
      return al_str(v);
    } else {
      return nullptr;
    }
  } else {
    return xaire_term_retguard(al_tail(attrs));
  }
}

/// Records a tailcall's ret-guard kind in O(1) space on the top call-stack frame (or a single `'root-rg` frame).
[[nodiscard]] AlVal xaire_push_tail_rg(auto rg, auto st) {
  if (al_is_null(rg)) {
    return st;
  } else {
    const auto cstk = xaire_st_cstk(st);
    const auto ncstk = [&]() -> AlVal {
      if (al_is_null(cstk)) {
        return al_list(
          al_list(
            al_sym("root-rg"),
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            int64_t{-1},
            nullptr,
            nullptr,
            al_list(rg)
          )
        );
      } else if (al_eq(al_head(al_head(cstk)), al_sym("root-rg"))) {
        const auto fr = al_head(cstk);
        return al_cons(al_list(
          al_sym("root-rg"),
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          int64_t{-1},
          nullptr,
          nullptr,
          xaire_rg_add(rg, al_nth(int64_t{8}, fr))
        ), al_tail(cstk));
      } else if (al_eq(al_head(al_head(cstk)), al_sym("try-frame"))) {
        const auto fr = al_head(cstk);
        return al_cons(al_list(
          al_sym("try-frame"),
          al_nth(int64_t{1}, fr),
          al_nth(int64_t{2}, fr),
          al_nth(int64_t{3}, fr),
          al_nth(int64_t{4}, fr),
          al_nth(int64_t{5}, fr),
          al_nth(int64_t{6}, fr),
          al_nth(int64_t{7}, fr),
          xaire_rg_add(rg, al_nth(int64_t{8}, fr)),
          al_nth(int64_t{9}, fr),
          al_nth(int64_t{10}, fr),
          al_nth(int64_t{11}, fr)
        ), al_tail(cstk));
      } else if (al_eq(al_head(al_head(cstk)), al_sym("fold-frame"))) {
        const auto fr = al_head(cstk);
        return al_cons(al_list(
          al_sym("fold-frame"),
          al_nth(int64_t{1}, fr),
          al_nth(int64_t{2}, fr),
          al_nth(int64_t{3}, fr),
          al_nth(int64_t{4}, fr),
          al_nth(int64_t{5}, fr),
          al_nth(int64_t{6}, fr),
          al_nth(int64_t{7}, fr),
          xaire_rg_add(rg, al_nth(int64_t{8}, fr)),
          al_nth(int64_t{9}, fr),
          al_nth(int64_t{10}, fr),
          al_nth(int64_t{11}, fr),
          al_nth(int64_t{12}, fr),
          al_nth(int64_t{13}, fr)
        ), al_tail(cstk));
      } else {
        const auto fr = al_head(cstk);
        return al_cons(al_list(
          al_nth(int64_t{0}, fr),
          al_nth(int64_t{1}, fr),
          al_nth(int64_t{2}, fr),
          al_nth(int64_t{3}, fr),
          al_nth(int64_t{4}, fr),
          al_nth(int64_t{5}, fr),
          al_nth(int64_t{6}, fr),
          al_nth(int64_t{7}, fr),
          xaire_rg_add(rg, al_nth(int64_t{8}, fr))
        ), al_tail(cstk));
      }
    }();
    return std::vector<AlVal>{
      al_at_c<0>(st),
      al_at_c<1>(st),
      al_at_c<2>(st),
      al_at_c<3>(st),
      ncstk,
      al_at_c<5>(st),
      al_at_c<6>(st),
      al_at_c<7>(st),
      al_at_c<8>(st),
      al_at_c<9>(st),
      al_at_c<10>(st),
      al_at_c<11>(st),
      al_at_c<12>(st),
      al_at_c<13>(st),
      al_at_c<14>(st),
      al_at_c<15>(st),
      al_at_c<16>(st),
      al_at_c<17>(st),
      al_at_c<18>(st),
      al_at_c<19>(st),
      al_at_c<20>(st),
      al_at_c<21>(st),
    };
  }
}

/// Checks a single return value against a pending list of ret-guard kinds in inner-to-outer order, trapping on mismatch.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_check_rgs_loop(auto rgs, auto v, auto dgen, auto mem) {
  if (al_is_null(rgs)) {
    return std::make_tuple(true, true);
  } else if (al_equal(al_head(rgs), "any")) {
    return xaire_check_rgs_loop(al_tail(rgs), v, dgen, mem);
  } else {
    const auto [okm, hit] = xaire_val_is_kind_p(v, al_head(rgs), dgen, mem);
    if (al_is_null(okm)) {
      return std::make_tuple(nullptr, hit);
    } else if (al_is_null(hit)) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", al_cat("ret-guard failed: expected ", al_head(rgs))));
    } else {
      return xaire_check_rgs_loop(al_tail(rgs), v, dgen, mem);
    }
  }
}

/// Truncates multi-value results to one value and runs any pending frame ret-guards before resuming the caller.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_apply_frame_rgs(auto rgs, auto rvals, auto dgen, auto mem) {
  if (al_is_null(rgs)) {
    return std::make_tuple(true, rvals);
  } else {
    const auto v0 = al_if(al_is_pair(rvals), [&]() { return al_head(rvals); }, [&]() { return nullptr; });
    const auto [ok, err] = xaire_check_rgs_loop(rgs, v0, dgen, mem);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, err);
    } else {
      return std::make_tuple(true, al_list(v0));
    }
  }
}

/// Invokes an AIR function (with optional active closure), performing O(1) TCO frame replacement
/// on tail calls and trapping if a tail call occurs inside an active catch or arena region.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_exec_call_clo(std::vector<AlVal> callee_fn, XaaeAnyList arg_vals, AlVal clo_v, XaaeAnyList dsts, bool is_tail, XaaeState st) {
  const auto cfid = xaire_st_cfid(st);
  const auto kstk = xaire_st_kstk(st);
  const auto astk = xaire_st_astk(st);
  if (is_tail &&
    ((al_is_pair(kstk) && (al_nth(int64_t{0}, al_head(kstk)) == cfid)) ||
      (al_is_pair(astk) && (al_tail(al_head(astk)) == cfid)))) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "user", "tailcall illegal inside active catch or arena region"));
  } else {
    const auto [cfn, fmap1] = xaire_ensure_fn(callee_fn, xaire_st_fmap(st));
    const auto fparams = al_at_c<2>(cfn);
    const auto eblk = al_at_c<8>(cfn);
    const auto [ok, env1] = xaire_bind_params_loop(
      fparams,
      arg_vals,
      xaire_new_regs(al_at_c<9>(cfn), al_at_c<10>(cfn)),
      xaire_st_chkf(st),
      xaire_st_dgen(st),
      xaire_st_mem(st),
      al_at_c<1>(cfn)
    );
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, env1);
    } else {
      const auto [ok2, env2] = xaire_bind_params_loop(
        al_at_c<2>(eblk),
        arg_vals,
        env1,
        xaire_st_chkf(st),
        xaire_st_dgen(st),
        xaire_st_mem(st),
        al_cat(al_at_c<1>(cfn), ":entry")
      );
      if (al_is_null(ok2)) {
        return std::make_tuple(nullptr, env2);
      } else if (is_tail) {
        return std::make_tuple(true, std::vector<AlVal>{
          cfn,
          eblk,
          int64_t{0},
          env2,
          al_at_c<4>(st),
          kstk,
          astk,
          al_at_c<7>(st),
          al_at_c<8>(st),
          al_at_c<9>(st),
          al_at_c<10>(st),
          al_at_c<11>(st),
          al_at_c<12>(st),
          (al_at_c<13>(st) - int64_t{1}),
          (al_at_c<14>(st) + int64_t{1}),
          al_at_c<15>(st),
          fmap1,
          al_at_c<17>(st),
          al_at_c<18>(st),
          cfid,
          al_at_c<20>(st),
          clo_v,
        });
      } else {
        const auto nfid = al_at_c<18>(st);
        const auto ret_frame = al_list(
          xaire_st_fn(st),
          xaire_st_blk(st),
          al_fx_add(xaire_st_pc(st), int64_t{1}),
          xaire_st_env(st),
          dsts,
          cfid,
          xaire_st_cur_clo(st),
          xaire_call_fills_results_p(cfn, st),
          nullptr
        );
        return std::make_tuple(true, std::vector<AlVal>{
          cfn,
          eblk,
          int64_t{0},
          env2,
          al_cons(ret_frame, al_at_c<4>(st)),
          kstk,
          astk,
          al_at_c<7>(st),
          al_at_c<8>(st),
          al_at_c<9>(st),
          al_at_c<10>(st),
          al_at_c<11>(st),
          al_at_c<12>(st),
          (al_at_c<13>(st) - int64_t{1}),
          (al_at_c<14>(st) + int64_t{1}),
          al_at_c<15>(st),
          fmap1,
          al_at_c<17>(st),
          (nfid + int64_t{1}),
          nfid,
          al_at_c<20>(st),
          clo_v,
        });
      }
    }
  }
}

/// Direct non-closure wrapper around `xaire-exec-call-clo` for `call`, `call.u`, `tailcall`, and `tailcall.u`.
[[nodiscard]] AlVal xaire_exec_call(std::vector<AlVal> callee_fn, XaaeAnyList arg_vals, XaaeAnyList dsts, bool is_tail, XaaeState st) {
  return xaire_exec_call_clo(callee_fn, arg_vals, nullptr, dsts, is_tail, st);
}

/// Left-folds variadic builtin arithmetic (`+`, `-`, `*`) through two-argument runtime routines.
// effects: !try
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_fold_rt_binop(std::string rname, AlVal acc, XaaeAnyList rest, XaaeState st) {
  if (al_is_null(rest)) {
    return std::make_tuple(true, al_list(acc));
  } else {
    const auto [ok, r] = xaire_call_rt(rname, al_list(acc, al_head(rest)), st);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, r);
    } else {
      return xaire_fold_rt_binop(rname, al_head(r), al_tail(rest), st);
    }
  }
}

/// Puts flat alternating key/value closure arguments into acc for the first-class `map` builtin (rt_b_map_new).
// effects: !try
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_map_new_loop(AlVal acc, XaaeAnyList kvs, XaaeState st) {
  if (al_is_null(kvs)) {
    return std::make_tuple(true, al_list(acc));
  } else {
    const auto [ok, r] = xaire_call_rt("rt_b_map_put", al_list(acc, al_head(kvs), al_head(al_tail(kvs))), st);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, r);
    } else {
      return xaire_map_new_loop(al_head(r), al_tail(al_tail(kvs)), st);
    }
  }
}

/// Translate the spelling of a first-class builtin to a packed runtime label, if it is supported.
[[nodiscard]] std::string xaire_packed_builtin_label(std::string name, int64_t i, XaaeStrList acc) {
  if (i >= al_len(name)) {
    return al_cat("rt_b_", al_bytes_concat(al_reverse(acc)));
  } else {
    const auto ch = al_at(name, i);
    return xaire_packed_builtin_label(
      name,
      al_fx_add(i, int64_t{1}),
      al_cons(al_bytes_byte(al_if((ch == int64_t{45}), [&]() { return int64_t{95}; }, [&]() { return ch; })), acc)
    );
  }
}

/// Maps a first-class Alien builtin name to its direct `rt_b_*` / `rt_*` runtime routine target, or `nil`.
// local
[[nodiscard]] std::optional<std::string> xaire_builtin_rt_alias(std::string bname) {
  const auto xar_case_k = bname;
  if (al_equal(xar_case_k, "vec")) {
    return "rt_b_vec";
  } else if (al_equal(xar_case_k, "/")) {
    return "rt_div2";
  } else if (al_equal(xar_case_k, "mod")) {
    return "rt_mod2";
  } else if (al_equal(xar_case_k, "<")) {
    return "rt_b_lt";
  } else if (al_equal(xar_case_k, "<=")) {
    return "rt_b_le";
  } else if (al_equal(xar_case_k, ">")) {
    return "rt_b_gt";
  } else if (al_equal(xar_case_k, ">=")) {
    return "rt_b_ge";
  } else if (al_equal(xar_case_k, "=")) {
    return "rt_b_num_eq";
  } else if (al_equal(xar_case_k, "equal")) {
    return "rt_b_equal";
  } else if (al_equal(xar_case_k, "cons")) {
    return "rt_b_cons";
  } else if (al_equal(xar_case_k, "numberp") || al_equal(xar_case_k, "integerp")) {
    return "rt_b_numberp";
  } else if (al_equal(xar_case_k, "strbufp")) {
    return "rt_b_strbufp";
  } else if (al_equal(xar_case_k, "strbuf-push-byte!")) {
    return "rt_b_strbuf_push_byte";
  } else if (al_equal(xar_case_k, "strbuf-push-str!")) {
    return "rt_b_strbuf_push_str";
  } else if (al_equal(xar_case_k, "strbuf-push-slice!")) {
    return "rt_b_strbuf_push_slice";
  } else if (al_equal(xar_case_k, "strbuf-push-i64!")) {
    return "rt_b_strbuf_push_i64";
  } else if (al_equal(xar_case_k, "strbuf-push-backref!")) {
    return "rt_b_strbuf_push_backref";
  } else if (al_equal(xar_case_k, "strbuf-push-u16!")) {
    return "rt_b_strbuf_push_u16";
  } else if (al_equal(xar_case_k, "strbuf-push-u32!")) {
    return "rt_b_strbuf_push_u32";
  } else if (al_equal(xar_case_k, "strbuf-push-u56!")) {
    return "rt_b_strbuf_push_u56";
  } else if (al_equal(xar_case_k, "strbuf-push-u64!")) {
    return "rt_b_strbuf_push_u64";
  } else if (al_equal(xar_case_k, "strbuf-push-f64!")) {
    return "rt_b_strbuf_push_f64";
  } else if (al_equal(xar_case_k, "strbuf-push-f32!")) {
    return "rt_b_strbuf_push_f32";
  } else if (al_equal(xar_case_k, "f64-vec-make")) {
    return "rt_b_f64_vec_make";
  } else if (al_equal(xar_case_k, "vec-make")) {
    return "rt_b_vec_make";
  } else if (al_equal(xar_case_k, "bytes-ascii-upcase")) {
    return "rt_b_bytes_ascii_upcase";
  } else if (al_equal(xar_case_k, "bytes-ascii-downcase")) {
    return "rt_b_bytes_ascii_downcase";
  } else if (al_equal(xar_case_k, "f64->bits")) {
    return "rt_b_f64_to_bits";
  } else if (al_equal(xar_case_k, "bits->f64")) {
    return "rt_b_bits_to_f64";
  } else if (al_equal(xar_case_k, "i64-popcnt")) {
    return "rt_b_i64_popcnt";
  } else if (al_equal(xar_case_k, "i64-ctz")) {
    return "rt_b_i64_ctz";
  } else if (al_equal(xar_case_k, "i64-clz")) {
    return "rt_b_i64_clz";
  } else if (al_equal(xar_case_k, "strbuf-clear!")) {
    return "rt_b_strbuf_clear";
  } else if (al_equal(xar_case_k, "vec-len")) {
    return "rt_b_vec_len";
  } else if (al_equal(xar_case_k, "length")) {
    return "rt_b_length";
  } else if (al_equal(xar_case_k, "vec-ref")) {
    return "rt_b_vec_ref";
  } else if (al_equal(xar_case_k, "vec-set")) {
    return "rt_b_vec_set";
  } else if (al_equal(xar_case_k, "vec-append")) {
    return "rt_b_vecx_append";
  } else if (al_equal(xar_case_k, "vec-push")) {
    return "rt_b_vecx_push";
  } else if (al_equal(xar_case_k, "vec-sub")) {
    return "rt_b_vecx_sub";
  } else if (al_equal(xar_case_k, "vec-take")) {
    return "rt_b_vecx_take";
  } else if (al_equal(xar_case_k, "vec-drop")) {
    return "rt_b_vecx_drop";
  } else if (al_equal(xar_case_k, "vec-tail")) {
    return "rt_b_vecx_tail";
  } else if (al_equal(xar_case_k, "string-eq-at") || al_equal(xar_case_k, "bytes-span-eq")) {
    return "rt_b_string_eq_at";
  } else if (al_equal(xar_case_k, "string-join")) {
    return "rt_b_string_join";
  } else if (al_equal(xar_case_k, "string-length")) {
    return "rt_b_string_length";
  } else if (al_equal(xar_case_k, "string-find")) {
    return "rt_b_string_find";
  } else if (al_equal(xar_case_k, "string-ref")) {
    return "rt_b_string_ref";
  } else if (al_equal(xar_case_k, "char-code")) {
    return "rt_b_char_code";
  } else if (al_equal(xar_case_k, "sub") || al_equal(xar_case_k, "substring")) {
    return "rt_b_substring";
  } else if (al_equal(xar_case_k, "string-downcase")) {
    return "rt_b_string_downcase";
  } else if (al_equal(xar_case_k, "string-to-number")) {
    return "rt_b_string_to_number";
  } else if (al_equal(xar_case_k, "string-to-symbol")) {
    return "rt_b_string_to_symbol";
  } else if (al_equal(xar_case_k, "sym")) {
    return "rt_b_sym";
  } else if (al_equal(xar_case_k, "int")) {
    return "rt_b_int";
  } else if (al_equal(xar_case_k, "f64")) {
    return "rt_b_f64";
  } else if (al_equal(xar_case_k, "f64->int")) {
    return "rt_b_f64_to_int";
  } else if (al_equal(xar_case_k, "f64->str")) {
    return "rt_b_f64_to_str";
  } else if (al_equal(xar_case_k, "nth")) {
    return "rt_b_nth";
  } else if (al_equal(xar_case_k, "char-code-at") || al_equal(xar_case_k, "byte")) {
    return "rt_b_char_code_at";
  } else if (al_equal(xar_case_k, "cat") || al_equal(xar_case_k, "string-append")) {
    return "rt_b_string_append";
  } else if (al_equal(xar_case_k, "make-map")) {
    return "rt_b_make_map";
  } else if (al_equal(xar_case_k, "map-len")) {
    return "rt_b_map_len";
  } else if (al_equal(xar_case_k, "get") || al_equal(xar_case_k, "map-get")) {
    return "rt_b_map_get";
  } else if (al_equal(xar_case_k, "has") || al_equal(xar_case_k, "map-has")) {
    return "rt_b_map_has";
  } else if (al_equal(xar_case_k, "map-put")) {
    return "rt_b_map_put";
  } else if (al_equal(xar_case_k, "put")) {
    return "rt_b_put";
  } else if (al_equal(xar_case_k, "len")) {
    return "rt_b_len";
  } else if (al_equal(xar_case_k, "at")) {
    return "rt_b_at";
  } else if (al_equal(xar_case_k, "elt")) {
    return "rt_b_elt";
  } else if (al_equal(xar_case_k, "append")) {
    return "rt_b_append";
  } else if (al_equal(xar_case_k, "assoc")) {
    return "rt_b_assoc";
  } else if (al_equal(xar_case_k, "member")) {
    return "rt_b_member";
  } else if (al_equal(xar_case_k, "map-keys")) {
    return "rt_b_map_keys";
  } else if (al_equal(xar_case_k, "del") || al_equal(xar_case_k, "map-del")) {
    return "rt_b_map_del";
  } else if (al_equal(xar_case_k, "map-from-pairs")) {
    return "rt_b_map_from_pairs";
  } else if (al_equal(xar_case_k, "map-merge")) {
    return "rt_b_map_merge";
  } else if (al_equal(xar_case_k, "map-fold")) {
    return "rt_b_map_fold";
  } else if (al_equal(xar_case_k, "str")) {
    return "rt_b_str";
  } else if (al_equal(xar_case_k, "format-sexp")) {
    return "rt_b_format_sexp";
  } else if (al_equal(xar_case_k, "format-program")) {
    return "rt_b_format_program";
  } else if (al_equal(xar_case_k, "parse-lisp")) {
    return "rt_b_parse_lisp";
  } else if (al_equal(xar_case_k, "number-to-string")) {
    return "rt_b_number_to_string";
  } else if (al_equal(xar_case_k, "symbol-to-string")) {
    return "rt_b_symbol_to_string";
  } else if (al_equal(xar_case_k, "sha256")) {
    return "rt_b_sha256";
  } else if (al_equal(xar_case_k, "hmac-sha256")) {
    return "rt_b_hmac_sha256";
  } else if (al_equal(xar_case_k, "f64+")) {
    return "rt_b_f64_add";
  } else if (al_equal(xar_case_k, "f64-")) {
    return "rt_b_f64_sub";
  } else if (al_equal(xar_case_k, "f64*")) {
    return "rt_b_f64_mul";
  } else if (al_equal(xar_case_k, "f64/")) {
    return "rt_b_f64_div";
  } else if (al_equal(xar_case_k, "f64<")) {
    return "rt_b_f64_lt";
  } else if (al_equal(xar_case_k, "f64>")) {
    return "rt_b_f64_gt";
  } else if (al_equal(xar_case_k, "f64=")) {
    return "rt_b_f64_eq";
  } else if (al_equal(xar_case_k, "f64sqrt")) {
    return "rt_b_f64_sqrt";
  } else if (al_equal(xar_case_k, "f64-floor")) {
    return "rt_b_f64_floor";
  } else if (al_equal(xar_case_k, "f64-ceil")) {
    return "rt_b_f64_ceil";
  } else if (al_equal(xar_case_k, "f64-trunc")) {
    return "rt_b_f64_trunc";
  } else if (al_equal(xar_case_k, "f64-fma")) {
    return "rt_b_f64_fma";
  } else if (al_equal(xar_case_k, "f32-fma")) {
    return "rt_b_f32_fma";
  } else if (al_equal(xar_case_k, "f16-bits->f32")) {
    return "rt_b_f16_bits_to_f32";
  } else if (al_equal(xar_case_k, "f32->f16-bits")) {
    return "rt_b_f32_to_f16_bits";
  } else if (al_equal(xar_case_k, "u64->i64")) {
    return "rt_b_u64_to_i64";
  } else if (al_equal(xar_case_k, "u64+")) {
    return "rt_b_u64_add";
  } else if (al_equal(xar_case_k, "u64-")) {
    return "rt_b_u64_sub";
  } else if (al_equal(xar_case_k, "u64*")) {
    return "rt_b_u64_mul";
  } else if (al_equal(xar_case_k, "u64=")) {
    return "rt_b_u64_eq";
  } else if (al_equal(xar_case_k, "u64<")) {
    return "rt_b_u64_lt";
  } else if (al_equal(xar_case_k, "u64<=")) {
    return "rt_b_u64_le";
  } else if (al_equal(xar_case_k, "u64>")) {
    return "rt_b_u64_gt";
  } else if (al_equal(xar_case_k, "u64>=")) {
    return "rt_b_u64_ge";
  } else if (al_equal(xar_case_k, "reverse")) {
    return "rt_b_reverse";
  } else {
    return std::nullopt;
  }
}

/// Dispatches `__xa_b_*` first-class builtin closures inside `call.clo`.
// effects: !try
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_call_builtin_vals(std::string bname, XaaeAnyList vals, XaaeState st) {
  const auto dgen = xaire_st_dgen(st);
  const auto astk = xaire_st_astk(st);
  const auto mem = xaire_st_mem(st);
  const auto rt_alias = xaire_builtin_rt_alias(bname);
  if (!al_is_null(rt_alias)) {
    return xaire_call_rt(rt_alias, vals, st);
  } else {
    const auto xar_case_k = bname;
    if (al_equal(xar_case_k, "map")) {
      if ((xaire_list_len(vals) & int64_t{1}) == int64_t{1}) {
        return xaire_trap("user", "map expects even number of key/value arguments\n");
      } else {
        return xaire_ok_star_(
          (r0(xaire_call_rt("rt_b_make_map", nullptr, st)))(),
          xaire_map_new_loop(al_head(r0), vals, st)
        );
      }
    } else if (al_equal(xar_case_k, "error")) {
      if (al_is_null(vals)) {
        return xaire_trap("user", "error");
      } else {
        return xaire_ok_star_(
          (parts(xaire_fmt_trap_vals(vals, dgen, mem, nullptr)))(),
          xaire_trap("user", xaire_join_sp(parts))
        );
      }
    } else if (al_equal(xar_case_k, "+")) {
      if (al_is_null(vals)) {
        return std::make_tuple(true, al_list(int64_t{0}));
      } else if (al_is_null(al_tail(vals))) {
        return xaire_call_rt("rt_add2", al_list(al_head(vals), int64_t{0}), st);
      } else {
        return xaire_fold_rt_binop("rt_add2", al_head(vals), al_tail(vals), st);
      }
    } else if (al_equal(xar_case_k, "-")) {
      if (al_is_null(vals)) {
        return xaire_trap("arity", "- expects at least 1 arg");
      } else if (al_is_null(al_tail(vals))) {
        return xaire_call_rt("rt_sub2", al_list(int64_t{0}, al_head(vals)), st);
      } else {
        return xaire_fold_rt_binop("rt_sub2", al_head(vals), al_tail(vals), st);
      }
    } else if (al_equal(xar_case_k, "*")) {
      if (al_is_null(vals)) {
        return std::make_tuple(true, al_list(int64_t{1}));
      } else if (al_is_null(al_tail(vals))) {
        return xaire_call_rt("rt_mul2", al_list(al_head(vals), int64_t{1}), st);
      } else {
        return xaire_fold_rt_binop("rt_mul2", al_head(vals), al_tail(vals), st);
      }
    } else if (al_equal(xar_case_k, "eq")) {
      return xaire_req_arity(
        int64_t{2},
        "eq",
        vals,
        xaire_ok_star_(
          (da(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(db(xaire_deref_mem(al_nth(int64_t{1}, vals), dgen, mem))),
          al_values(true, al_list(
            [&]() -> AlVal {
              if (al_truthy(xaire_tag_head_p(da, al_sym("xaire-href"))) &&
                al_truthy(xaire_tag_head_p(db, al_sym("xaire-href")))) {
                if ((al_nth(int64_t{1}, da) == al_nth(int64_t{1}, db)) &&
                  (al_nth(int64_t{2}, da) == al_nth(int64_t{2}, db))) {
                  return true;
                } else {
                  return nullptr;
                }
              } else if (al_eq(da, db)) {
                return true;
              } else {
                return nullptr;
              }
            }()
          ))
        )
      );
    } else if (al_equal(xar_case_k, "car") || al_equal(xar_case_k, "cdr") || al_equal(xar_case_k, "caar") || al_equal(xar_case_k, "cadr") || al_equal(xar_case_k, "cdar") || al_equal(xar_case_k, "cddr")) {
      return xaire_rt_accessor(al_cat("rt_b_", bname), vals, dgen, mem);
    } else if (al_equal(xar_case_k, "list")) {
      return std::make_tuple(true, al_list(xaire_wrap_arena(vals, astk)));
    } else if (al_equal(xar_case_k, "not") || al_equal(xar_case_k, "null")) {
      return xaire_req_arity(
        int64_t{1},
        bname,
        vals,
        xaire_ok_star_(
          (dv(xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem)))(),
          al_values(true, al_list(al_if(al_is_null(dv), [&]() { return true; }, [&]() { return nullptr; })))
        )
      );
    } else if (al_equal(xar_case_k, "pairp") || al_equal(xar_case_k, "stringp") || al_equal(xar_case_k, "symbolp") || al_equal(xar_case_k, "vecp") || al_equal(xar_case_k, "mapp") || al_equal(xar_case_k, "f64p") || al_equal(xar_case_k, "slicep") || al_equal(xar_case_k, "functionp") || al_equal(xar_case_k, "pidp") || al_equal(xar_case_k, "futurep") || al_equal(xar_case_k, "fixnump")) {
      return xaire_req_arity(
        int64_t{1},
        bname,
        vals,
        [&]() -> AlVal {
          const auto k = [&]() -> AlVal {
            const auto xar_case_k_2 = bname;
            if (al_equal(xar_case_k_2, "functionp")) {
              return "closure";
            } else if (al_equal(xar_case_k_2, "stringp")) {
              return "string";
            } else if (al_equal(xar_case_k_2, "mapp")) {
              return "map";
            } else if (al_equal(xar_case_k_2, "fixnump")) {
              return "fix";
            } else {
              return al_sub(bname, int64_t{0}, al_fx_sub(al_len(bname), int64_t{1}));
            }
          }();
          return xaire_ok_star_(
            (res(xaire_val_is_kind_p(al_nth(int64_t{0}, vals), k, dgen, mem)))(),
            al_values(true, al_list(al_if(al_truthy(res), [&]() { return true; }, [&]() { return nullptr; })))
          );
        }()
      );
    } else if (al_equal(xar_case_k, "fx+") || al_equal(xar_case_k, "fx-") || al_equal(xar_case_k, "fx*") || al_equal(xar_case_k, "fx/") || al_equal(xar_case_k, "fxmod") || al_equal(xar_case_k, "fx<") || al_equal(xar_case_k, "fx>") || al_equal(xar_case_k, "fx<=") || al_equal(xar_case_k, "fx>=") || al_equal(xar_case_k, "fx=") || al_equal(xar_case_k, "fxand") || al_equal(xar_case_k, "fxor") || al_equal(xar_case_k, "fxxor") || al_equal(xar_case_k, "fxshl") || al_equal(xar_case_k, "fxshr") || al_equal(xar_case_k, "fxmulhi")) {
      return xaire_rt_fx(bname, vals, dgen);
    } else {
      const auto rname = xaire_packed_builtin_label(bname, int64_t{0}, nullptr);
      const auto pspec = xaire_packed_rt_spec(rname);
      if (!al_is_null(pspec)) {
        return xaire_call_packed_rt(rname, pspec, vals, st);
      } else {
        const auto bspec = xaire_byte_op(bname);
        if (al_is_null(bspec)) {
          return std::make_tuple(al_sym("unknown"), nullptr);
        } else {
          return xaire_call_byte_op(bspec, vals, st);
        }
      }
    }
  }
}

/// AIR SSA identifiers are strings. Symbol keys keep the result-count
/// tables separate from every identifier the parser can introduce.
[[nodiscard]] XaaeEnvMap xaire_save_result_count(XaaeEnvMap env, AlSym kind, std::string name, AlVal count) {
  if (al_is_vec(env)) {
    const auto rc0 = al_at_c<0>(env);
    const auto rc = al_if(al_is_null(rc0), [&]() { return AlMap{}; }, [&]() { return rc0; });
    const auto counts = al_map_get_or(rc, kind, AlMap{});
    return al_vec_set(env, int64_t{0}, al_put(rc, kind, al_put(counts, name, count)));
  } else {
    const auto counts = al_map_get_or(env, kind, AlMap{});
    return al_put(env, kind, al_put(counts, name, count));
  }
}

/// Looks up a recorded dynamic multi-value result count from slot 0 (`vec` env) or symbol key `kind` (`map` env).
[[nodiscard]] AlVal xaire_read_result_count(XaaeEnvMap env, AlSym kind, std::string name) {
  const auto counts = [&]() -> AlVal {
    if (al_is_vec(env)) {
      const auto rc = al_at_c<0>(env);
      if (al_is_null(rc)) {
        return nullptr;
      } else {
        return al_get(rc, kind);
      }
    } else {
      return al_get(env, kind);
    }
  }();
  if (al_is_null(counts)) {
    return nullptr;
  } else {
    return al_get(counts, name);
  }
}

/// Records the actual returned MV count for multi-destination calls so downstream `catch-result-count` attrs preserve arity.
[[nodiscard]] XaaeEnvMap xaire_save_call_result_count(XaaeAnyList dsts, XaaeAnyList rvals, XaaeEnvMap env) {
  if (al_is_null(dsts) || al_is_null(al_tail(dsts))) {
    return env;
  } else {
    return xaire_save_result_count(
      env,
      al_sym("xaire-call-results"),
      al_nth(int64_t{0}, al_head(dsts)),
      xaire_list_len(rvals)
    );
  }
}

/// Returns engine state with its Thread Context slot map replaced, preserving all other fields.
// local
[[nodiscard]] XaaeState xaire_st_with_tc(XaaeState st, XaaeMemMap ntc) {
  return std::vector<AlVal>{
    al_at_c<0>(st),
    al_at_c<1>(st),
    al_at_c<2>(st),
    al_at_c<3>(st),
    al_at_c<4>(st),
    al_at_c<5>(st),
    al_at_c<6>(st),
    al_at_c<7>(st),
    al_at_c<8>(st),
    al_at_c<9>(st),
    al_at_c<10>(st),
    al_at_c<11>(st),
    ntc,
    al_at_c<13>(st),
    al_at_c<14>(st),
    al_at_c<15>(st),
    al_at_c<16>(st),
    al_at_c<17>(st),
    al_at_c<18>(st),
    al_at_c<19>(st),
    al_at_c<20>(st),
    al_at_c<21>(st),
  };
}

/// Scans a block's instruction vector for `l.clo.self` so `call.clo` distinguishes capture-loading lambdas from legacy arg-prepended ones.
[[nodiscard]] bool xaire_insts_has_clo_self_p(XaaeAnyVec insts, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else if (al_equal(al_nth(int64_t{2}, al_vec_ref(insts, i)), "l.clo.self")) {
    return true;
  } else {
    return xaire_insts_has_clo_self_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// Checks whether a parsed AIR function's entry block accesses its closure via `l.clo.self`.
[[nodiscard]] bool xaire_fn_uses_clo_self_p(std::vector<AlVal> fn) {
  const auto eblk = al_at_c<8>(fn);
  if (al_is_null(eblk)) {
    return false;
  } else {
    const auto insts = al_at_c<3>(eblk);
    return xaire_insts_has_clo_self_p(insts, int64_t{0}, al_len(insts));
  }
}

/// Extracts the string error payload from a `(trap kind msg)` tuple for `xa-try`'s `#(err msg)` result.
[[nodiscard]] std::string xaire_trap_err_msg(XaaeAnyList trap_res) {
  const auto m = al_nth(int64_t{2}, trap_res);
  if (al_is_str(m)) {
    return m;
  } else {
    return xaire_format_val(m);
  }
}

/// Walks the call stack to locate the nearest enclosing `'try-frame` and its outer remainder.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_find_try_frame(XaaeAnyList cstk) {
  if (al_is_null(cstk)) {
    return std::make_tuple(nullptr, nullptr);
  } else if (al_eq(al_head(al_head(cstk)), al_sym("try-frame"))) {
    return std::make_tuple(al_head(cstk), al_tail(cstk));
  } else {
    return xaire_find_try_frame(al_tail(cstk));
  }
}

/// Restores saved caller state from a `'try-frame` while preserving live heap, TC, fuel, and cycle updates.
[[nodiscard]] XaaeState xaire_restore_try_st(XaaeAnyList tf, XaaeAnyList outer_cstk, XaaeArenaStack nastk, XaaeGenSet ndgen, XaaeState st) {
  return std::vector<AlVal>{
    al_nth(int64_t{1}, tf),
    al_nth(int64_t{2}, tf),
    al_nth(int64_t{3}, tf),
    al_nth(int64_t{4}, tf),
    outer_cstk,
    al_nth(int64_t{10}, tf),
    nastk,
    xaire_st_ngen(st),
    ndgen,
    xaire_st_agen(st),
    xaire_st_mem(st),
    xaire_st_hp(st),
    xaire_st_tc(st),
    xaire_st_fuel(st),
    xaire_st_cyc(st),
    xaire_st_data(st),
    xaire_st_fmap(st),
    xaire_st_chkf(st),
    xaire_st_nfid(st),
    al_nth(int64_t{5}, tf),
    xaire_st_asize(st),
    al_nth(int64_t{6}, tf),
  };
}

/// Unwinds arenas to a specific `'try-frame`'s saved depth and delivers `#(err msg)` to its continuation.
// effects: (!io !try)
[[nodiscard]] AlVal xaire_unwind_trap_frame(XaaeAnyList trap_res, XaaeAnyList tf, XaaeAnyList outer_cstk, XaaeState st) {
  const auto ua = xaire_unwind_arenas_to(xaire_st_astk(st), al_nth(int64_t{11}, tf), xaire_st_dgen(st));
  const auto nastk = al_head(ua);
  const auto ndgen = al_tail(ua);
  const auto st_out = xaire_restore_try_st(tf, outer_cstk, nastk, ndgen, st);
  const auto err_vec = xaire_wrap_arena(std::vector<AlVal>{al_sym("err"), xaire_trap_err_msg(trap_res)}, nastk);
  return xaire_return_rvals(
    al_list(err_vec),
    al_nth(int64_t{7}, tf),
    al_truthy(al_nth(int64_t{9}, tf)),
    st_out
  );
}

/// Catches non-fuel `'trap` outcomes into the nearest enclosing `'try-frame`; passes through `'done`, `'fact-fail`, `"fuel"`, and uncaught traps.
// effects: (!io !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_unwind_trap(XaaeAnyList res, XaaeState st) {
  if (al_is_pair(res) &&
    al_eq(al_head(res), al_sym("trap")) &&
    (!(al_equal(al_nth(int64_t{1}, res), "fuel")))) {
    const auto [tf, outer_cstk] = xaire_find_try_frame(xaire_st_cstk(st));
    if (al_is_null(tf)) {
      return std::make_tuple(nullptr, res);
    } else {
      return xaire_unwind_trap_frame(res, tf, outer_cstk, st);
    }
  } else {
    return std::make_tuple(nullptr, res);
  }
}

/// Delivers runtime/builtin return values to the current call's destinations, or directly
/// to the caller frame (popping stale catches and unwinding `'try-frame` boundaries) on tail calls.
// effects: (!io !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_return_rvals(XaaeAnyList rvals, XaaeAnyList dsts, bool is_tail, XaaeState st) {
  const auto fn = xaire_st_fn(st);
  const auto blk = xaire_st_blk(st);
  const auto pc = xaire_st_pc(st);
  const auto env = xaire_st_env(st);
  const auto dgen = xaire_st_dgen(st);
  const auto mem = xaire_st_mem(st);
  const auto chkf = xaire_st_chkf(st);
  if (!is_tail) {
    const auto ins = al_vec_ref(al_at_c<3>(blk), pc);
    const auto facts = al_nth(int64_t{4}, ins);
    const auto [ok2, nenv] = xaire_bind_dsts_loop(
      dsts,
      xaire_fit_mv_vals(rvals, xaire_list_len(dsts), nullptr),
      xaire_save_call_result_count(dsts, rvals, env),
      facts,
      chkf,
      dgen,
      mem,
      al_at_c<1>(fn)
    );
    if (al_is_null(ok2)) {
      return xaire_unwind_trap(nenv, st);
    } else {
      return std::make_tuple(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
    }
  } else {
    const auto cstk = xaire_st_cstk(st);
    if (al_is_null(cstk)) {
      return std::make_tuple(nullptr, al_cons(al_sym("done"), xaire_reify_mem_list(rvals, mem, dgen, nullptr)));
    } else {
      const auto fr = al_head(cstk);
      const auto rgs = al_nth(int64_t{8}, fr);
      const auto [okrg, rvals1] = xaire_apply_frame_rgs(rgs, rvals, dgen, mem);
      if (al_eq(al_head(fr), al_sym("try-frame"))) {
        if (al_is_null(okrg)) {
          return xaire_unwind_trap_frame(rvals1, fr, al_tail(cstk), st);
        } else {
          const auto ua = xaire_unwind_arenas_to(xaire_st_astk(st), al_nth(int64_t{11}, fr), dgen);
          const auto nastk = al_head(ua);
          const auto ndgen = al_tail(ua);
          const auto st_out = xaire_restore_try_st(fr, al_tail(cstk), nastk, ndgen, st);
          const auto v0 = al_if(al_is_pair(rvals1), [&]() { return al_head(rvals1); }, [&]() { return nullptr; });
          const auto ok_vec = xaire_wrap_arena(std::vector<AlVal>{al_sym("ok"), v0}, nastk);
          return xaire_return_rvals(
            al_list(ok_vec),
            al_nth(int64_t{7}, fr),
            al_truthy(al_nth(int64_t{9}, fr)),
            st_out
          );
        }
      } else if (al_eq(al_head(fr), al_sym("fold-frame"))) {
        if (al_is_null(okrg)) {
          return xaire_unwind_trap(rvals1, st);
        } else {
          const auto ua = xaire_unwind_arenas_to(xaire_st_astk(st), al_nth(int64_t{11}, fr), dgen);
          const auto st_out = xaire_restore_try_st(fr, al_tail(cstk), al_head(ua), al_tail(ua), st);
          const auto acc_v = al_if(al_is_pair(rvals1), [&]() { return al_head(rvals1); }, [&]() { return nullptr; });
          const auto rem_es = al_nth(int64_t{13}, fr);
          if (al_is_null(rem_es)) {
            return xaire_return_rvals(
              al_list(acc_v),
              al_nth(int64_t{7}, fr),
              al_truthy(al_nth(int64_t{9}, fr)),
              st_out
            );
          } else {
            return xaire_step_map_fold(
              al_nth(int64_t{12}, fr),
              acc_v,
              rem_es,
              al_nth(int64_t{7}, fr),
              al_truthy(al_nth(int64_t{9}, fr)),
              st_out
            );
          }
        }
      } else if (al_is_null(okrg)) {
        return xaire_unwind_trap(rvals1, st);
      } else if (al_eq(al_head(fr), al_sym("root-rg"))) {
        return std::make_tuple(nullptr, al_cons(al_sym("done"), xaire_reify_mem_list(rvals1, mem, dgen, nullptr)));
      } else {
        const auto rfn = al_nth(int64_t{0}, fr);
        const auto rblk = al_nth(int64_t{1}, fr);
        const auto rpc = al_nth(int64_t{2}, fr);
        const auto renv = al_nth(int64_t{3}, fr);
        const auto rdsts = al_nth(int64_t{4}, fr);
        const auto rfid = al_nth(int64_t{5}, fr);
        const auto rclo = al_nth(int64_t{6}, fr);
        const auto nkstk = xaire_drop_catches_for_frame(xaire_st_kstk(st), rfid);
        const auto rins = al_vec_ref(al_at_c<3>(rblk), al_fx_sub(rpc, int64_t{1}));
        const auto rfacts = al_nth(int64_t{4}, rins);
        const auto [ok2, nenv] = [&]() -> std::tuple<AlVal, AlVal> {
          if (al_is_null(rdsts)) {
            return std::make_tuple(true, renv);
          } else {
            return xaire_bind_dsts_loop(
              rdsts,
              al_if(al_truthy(al_nth(int64_t{7}, fr)), [&]() { return xaire_fit_mv_vals(rvals1, xaire_list_len(rdsts), nullptr); }, [&]() { return rvals1; }),
              xaire_save_call_result_count(rdsts, rvals1, renv),
              rfacts,
              chkf,
              dgen,
              mem,
              al_at_c<1>(rfn)
            );
          }
        }();
        if (al_is_null(ok2)) {
          return xaire_unwind_trap(nenv, st);
        } else {
          return std::make_tuple(true, std::vector<AlVal>{
            rfn,
            rblk,
            rpc,
            nenv,
            al_tail(cstk),
            nkstk,
            xaire_st_astk(st),
            xaire_st_ngen(st),
            dgen,
            xaire_st_agen(st),
            mem,
            xaire_st_hp(st),
            xaire_st_tc(st),
            (xaire_st_fuel(st) - int64_t{1}),
            (xaire_st_cyc(st) + int64_t{1}),
            xaire_st_data(st),
            xaire_st_fmap(st),
            chkf,
            al_at_c<18>(st),
            rfid,
            xaire_st_asize(st),
            rclo,
          });
        }
      }
    }
  }
}

/// Updates a raw-f64-struct (hk=120) or raw-i64-struct (hk=152) heap href per rt_vec_set_raw: preserves raw storage
/// in a fresh virtual-heap copy for representable field writes (idx > 0), or materializes a boxed vector otherwise.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaire_raw_struct_set(AlVal addr, int64_t hk, AlVal idx_v, AlVal rep_v, std::string opname, XaaeState st) {
  const auto mem = xaire_st_mem(st);
  const auto dgen = xaire_st_dgen(st);
  const auto astk = xaire_st_astk(st);
  const auto totb = xaire_href_totb(addr, mem);
  const auto nfields = al_div((totb - int64_t{8}), int64_t{8});
  if (totb < int64_t{16}) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", al_cat(opname, " expects vec or struct")), st);
  } else {
    const auto [oki, idx] = xaire_resolve_idx(idx_v, nfields, opname);
    if (al_is_null(oki)) {
      return std::make_tuple(nullptr, idx, st);
    } else {
      const auto [okv, drep] = xaire_deref_mem(rep_v, dgen, mem);
      if (al_is_null(okv)) {
        return std::make_tuple(nullptr, drep, st);
      } else {
        const auto is_f64 = (hk == int64_t{120});
        const auto raw_ok = al_and(
          (idx > int64_t{0}),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              if (al_truthy(is_f64)) {
                return al_is_f64(drep);
              } else {
                return (al_is_int(drep) &&
                  (!al_is_f64(drep)) &&
                  (drep >= xaire_i64_min()) &&
                  (drep <= xaire_i64_max()));
              }
            }();
          }
        );
        if (al_truthy(raw_ok)) {
          const auto base = xaire_st_hp(st);
          const auto nhp = (base + totb);
          const auto m1 = xaire_memcpy_words_loop(mem, base, addr, int64_t{0}, totb);
          const auto m2 = xaire_mem_store(
            m1,
            (base + int64_t{8} + (idx * int64_t{8})),
            (al_truthy(is_f64) ? "f64" : "i64"),
            al_if(al_truthy(is_f64), [&]() { return xaire_mk_f64(drep); }, [&]() { return xaire_mk_i64(drep); })
          );
          const auto agen0 = xaire_st_agen(st);
          const auto agen1 = al_if(al_is_null(astk), [&]() { return agen0; }, [&]() { return xaire_record_alloc_gen(agen0, base, int64_t{0}, totb, al_head(al_head(astk))); });
          const auto asize1 = al_put(xaire_st_asize(st), base, totb);
          const auto st1 = xaire_st_with_mem(
            st,
            xaire_st_pc(st),
            xaire_st_env(st),
            agen1,
            m2,
            nhp,
            xaire_st_tc(st),
            int64_t{0},
            asize1
          );
          return std::make_tuple(true, xaire_mk_href(base, int64_t{5}), st1);
        } else {
          const auto tag_v = xaire_mem_load(mem, (addr + int64_t{8}), "val");
          const auto fs = al_cons(tag_v, xaire_href_raw_struct_fields(mem, addr, int64_t{16}, totb, is_f64, nullptr));
          const auto nv = xaire_list_to_vec(xaire_list_set(fs, idx, rep_v));
          return std::make_tuple(true, xaire_wrap_arena(nv, astk), st);
        }
      }
    }
  }
}

/// Executes rt_b_vec_set / rt_fbip_vec_set / rt_b_put with virtual-heap state updates for raw-struct hrefs,
/// delegating all other receivers to xaire-call-rt.
// effects: (!io !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_exec_vec_set_or_put(std::string rname, XaaeAnyList vals, XaaeAnyList dsts, bool is_tail, XaaeState st) {
  if (xaire_list_len(vals) == int64_t{3}) {
    const auto [okd, dv] = xaire_deref_live_href(al_nth(int64_t{0}, vals), xaire_st_dgen(st), xaire_st_agen(st));
    if (al_is_null(okd)) {
      return std::make_tuple(nullptr, dv);
    } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-href"))) &&
      (al_nth(int64_t{2}, dv) == int64_t{5}) &&
      (!al_is_null(xaire_st_mem(st)))) {
      const auto addr = al_nth(int64_t{1}, dv);
      const auto hk = xaire_href_hdr_kind(addr, xaire_st_mem(st));
      if (al_equal(hk, int64_t{120}) || al_equal(hk, int64_t{152})) {
        const auto [oks, res, st1] = xaire_raw_struct_set(
          addr,
          hk,
          al_nth(int64_t{1}, vals),
          al_nth(int64_t{2}, vals),
          rname,
          st
        );
        if (al_is_null(oks)) {
          return std::make_tuple(nullptr, res);
        } else {
          return xaire_return_rvals(al_list(res), dsts, is_tail, st1);
        }
      } else {
        const auto [okr, rvals] = xaire_call_rt(rname, vals, st);
        if (al_is_null(okr)) {
          return std::make_tuple(nullptr, rvals);
        } else {
          return xaire_return_rvals(rvals, dsts, is_tail, st);
        }
      }
    } else {
      const auto [okr, rvals] = xaire_call_rt(rname, vals, st);
      if (al_is_null(okr)) {
        return std::make_tuple(nullptr, rvals);
      } else {
        return xaire_return_rvals(rvals, dsts, is_tail, st);
      }
    }
  } else {
    const auto [okr, rvals] = xaire_call_rt(rname, vals, st);
    if (al_is_null(okr)) {
      return std::make_tuple(nullptr, rvals);
    } else {
      return xaire_return_rvals(rvals, dsts, is_tail, st);
    }
  }
}

/// Executes `rt_b_write_stdout` / `__xa_b_write-stdout`, emitting raw bytes to stdout (or capturing into TC slot -3 in self-tests) and returning `t`.
// effects: (!io !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_exec_write_stdout(XaaeAnyList vals, XaaeAnyList dsts, bool is_tail, XaaeState st) {
  if (!(xaire_list_len(vals) == int64_t{1})) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", "rt_b_write_stdout expects 1 arg"));
  } else {
    const auto [okd, dv] = xaire_deref(al_nth(int64_t{0}, vals), xaire_st_dgen(st));
    if (al_is_null(okd)) {
      return std::make_tuple(nullptr, dv);
    } else if (!al_is_str(dv)) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "rt_b_write_stdout expects string"));
    } else {
      const auto tc = xaire_st_tc(st);
      const auto cap = al_get(tc, int64_t{-3});
      const auto st1 = [&]() -> AlVal {
        if (al_is_pair(cap) && al_eq(al_head(cap), al_sym("capture"))) {
          return xaire_st_with_tc(
            st,
            al_put(tc, int64_t{-3}, al_cons(al_sym("capture"), al_cons(dv, al_tail(cap))))
          );
        } else {
          (void)(al_write_stdout(dv));
          return st;
        }
      }();
      const auto [okr, res] = xaire_return_rvals(al_list(true), dsts, is_tail, st1);
      if (!al_is_null(okr)) {
        return std::make_tuple(true, res);
      } else {
        return std::make_tuple(nullptr, al_list(al_sym("xaire-halt"), res, xaire_st_tc(st1)));
      }
    }
  }
}

/// Executes `rt_b_xa_try` / `__xa_b_xa-try`: validates closure before installing a `'try-frame` catch barrier and invokes the 0-arg thunk.
// effects: (!io !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_exec_xa_try(XaaeAnyList vals, XaaeAnyList dsts, bool is_tail, XaaeState st) {
  if (!(xaire_list_len(vals) == int64_t{1})) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", "rt_b_xa_try expects 1 arg"));
  } else {
    const auto clo_v = al_nth(int64_t{0}, vals);
    const auto [ok, dc] = xaire_deref(clo_v, xaire_st_dgen(st));
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, dc);
    } else if (!(al_truthy(xaire_tag_head_p(dc, al_sym("xaire-clo"))))) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "xa-try expects a 0-arg function"));
    } else {
      const auto nfid = xaire_st_nfid(st);
      const auto try_fid = nfid;
      const auto astk = xaire_st_astk(st);
      const auto tf = al_list(
        al_sym("try-frame"),
        xaire_st_fn(st),
        xaire_st_blk(st),
        xaire_st_pc(st),
        xaire_st_env(st),
        xaire_st_cfid(st),
        xaire_st_cur_clo(st),
        dsts,
        nullptr,
        is_tail,
        xaire_st_kstk(st),
        xaire_list_len(astk)
      );
      const auto st_try = std::vector<AlVal>{
        xaire_st_fn(st),
        xaire_st_blk(st),
        xaire_st_pc(st),
        xaire_st_env(st),
        al_cons(tf, xaire_st_cstk(st)),
        nullptr,
        astk,
        xaire_st_ngen(st),
        xaire_st_dgen(st),
        xaire_st_agen(st),
        xaire_st_mem(st),
        xaire_st_hp(st),
        xaire_st_tc(st),
        xaire_st_fuel(st),
        xaire_st_cyc(st),
        xaire_st_data(st),
        xaire_st_fmap(st),
        xaire_st_chkf(st),
        (nfid + int64_t{1}),
        try_fid,
        xaire_st_asize(st),
        xaire_st_cur_clo(st),
      };
      const auto [okc, res] = xaire_exec_clo_call(clo_v, nullptr, nullptr, true, st_try);
      if (!al_is_null(okc)) {
        return std::make_tuple(true, res);
      } else {
        return xaire_unwind_trap(res, st_try);
      }
    }
  }
}

/// Unboxes `(orig-key . val)` entry pairs from a host map for `rt_b_map_fold`.
// local
[[nodiscard]] XaaePairList<AlVal, AlVal> xaire_map_fold_orig_pairs(XaaePairList<AlVal, AlVal> es, XaaePairList<AlVal, AlVal> acc) {
  if (al_is_null(es)) {
    return al_reverse(acc);
  } else {
    const auto e = al_head(es);
    return xaire_map_fold_orig_pairs(
      al_tail(es),
      al_cons(al_cons(xaire_mkv_key(al_head(e), al_tail(e)), xaire_mkv_val(al_tail(e))), acc)
    );
  }
}

/// Pushes a `'fold-frame` continuation for remaining entries and invokes `(fn acc k v)` on the head entry.
// local
// effects: (!io !try)
[[nodiscard]] AlVal xaire_step_map_fold(AlVal clo_v, AlVal acc_v, XaaePairList<AlVal, AlVal> entries, XaaeAnyList dsts, bool is_tail, XaaeState st) {
  const auto e = al_head(entries);
  const auto nfid = xaire_st_nfid(st);
  const auto astk = xaire_st_astk(st);
  const auto ff = al_list(
    al_sym("fold-frame"),
    xaire_st_fn(st),
    xaire_st_blk(st),
    xaire_st_pc(st),
    xaire_st_env(st),
    xaire_st_cfid(st),
    xaire_st_cur_clo(st),
    dsts,
    nullptr,
    is_tail,
    xaire_st_kstk(st),
    xaire_list_len(astk),
    clo_v,
    al_tail(entries)
  );
  const auto st_fold = std::vector<AlVal>{
    xaire_st_fn(st),
    xaire_st_blk(st),
    xaire_st_pc(st),
    xaire_st_env(st),
    al_cons(ff, xaire_st_cstk(st)),
    xaire_st_kstk(st),
    astk,
    xaire_st_ngen(st),
    xaire_st_dgen(st),
    xaire_st_agen(st),
    xaire_st_mem(st),
    xaire_st_hp(st),
    xaire_st_tc(st),
    xaire_st_fuel(st),
    xaire_st_cyc(st),
    xaire_st_data(st),
    xaire_st_fmap(st),
    xaire_st_chkf(st),
    (nfid + int64_t{1}),
    nfid,
    xaire_st_asize(st),
    xaire_st_cur_clo(st),
  };
  return xaire_exec_clo_call(
    clo_v,
    al_list(acc_v, al_head(e), al_tail(e)),
    nullptr,
    true,
    st_fold
  );
}

/// Executes `rt_b_map_fold` / `__xa_b_map-fold`: validates closure and map before folding entries via `'fold-frame`.
// effects: (!io !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_exec_map_fold(XaaeAnyList vals, XaaeAnyList dsts, bool is_tail, XaaeState st) {
  if (!(xaire_list_len(vals) == int64_t{3})) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", "rt_b_map_fold expects 3 args"));
  } else {
    const auto clo_v = al_nth(int64_t{0}, vals);
    const auto init_v = al_nth(int64_t{1}, vals);
    const auto map_v = al_nth(int64_t{2}, vals);
    const auto [okc, dc] = xaire_deref(clo_v, xaire_st_dgen(st));
    if (al_is_null(okc)) {
      return std::make_tuple(nullptr, dc);
    } else if (!(al_truthy(xaire_tag_head_p(dc, al_sym("xaire-clo"))))) {
      return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Expected function"));
    } else {
      const auto [okm, dm] = xaire_deref_mem(map_v, xaire_st_dgen(st), xaire_st_mem(st));
      if (al_is_null(okm)) {
        return std::make_tuple(nullptr, dm);
      } else if (!al_is_map(dm)) {
        return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "Expected map\n"));
      } else {
        const auto entries = xaire_map_fold_orig_pairs(xaire_map_entries(dm), nullptr);
        if (al_is_null(entries)) {
          return xaire_return_rvals(al_list(init_v), dsts, is_tail, st);
        } else {
          return xaire_step_map_fold(clo_v, init_v, entries, dsts, is_tail, st);
        }
      }
    }
  }
}

/// Evaluates `rt_b_force` by invoking the future's wrapped closure thunk in either tail or non-tail position.
// effects: (!io !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_exec_force(XaaeAnyList vals, XaaeAnyList dsts, bool is_tail, XaaeState st) {
  if (!(xaire_list_len(vals) == int64_t{1})) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", "rt_b_force expects 1 arg"));
  } else {
    const auto [okd, dv] = xaire_deref(al_nth(int64_t{0}, vals), xaire_st_dgen(st));
    if (al_is_null(okd)) {
      return std::make_tuple(nullptr, dv);
    } else if (!(al_truthy(xaire_tag_head_p(dv, al_sym("xaire-fut"))))) {
      return std::make_tuple(nullptr, al_list(
        al_sym("trap"),
        "type",
        al_cat("rt_b_force: expected future, got ", xaire_format_val(al_nth(int64_t{0}, vals)))
      ));
    } else {
      const auto cstk0 = xaire_st_cstk(st);
      const auto fid0 = al_if(is_tail, [&]() { return xaire_st_cfid(st); }, [&]() { return xaire_st_nfid(st); });
      const auto [okc, nst] = xaire_exec_clo_call(al_nth(int64_t{1}, dv), nullptr, dsts, is_tail, st);
      if (al_is_null(okc)) {
        return std::make_tuple(okc, nst);
      } else if (is_tail) {
        return std::make_tuple(true, xaire_push_task_rec(
          nst,
          al_if(al_is_pair(cstk0), [&]() { return al_head(cstk0); }, [&]() { return nullptr; }),
          fid0
        ));
      } else if (al_is_pair(xaire_st_cstk(nst)) &&
        (!(al_eq(xaire_st_cstk(nst), cstk0))) &&
        al_eq(al_tail(xaire_st_cstk(nst)), cstk0)) {
        return std::make_tuple(true, xaire_push_task_rec(nst, al_head(xaire_st_cstk(nst)), fid0));
      } else {
        return std::make_tuple(true, nst);
      }
    }
  }
}

/// True when frame record fr is still on the call stack (compared by identity), i.e. the task returning through it
/// has not returned or unwound yet; a nil record (a tail-forced task of the entry frame) stays live.
[[nodiscard]] bool xaire_frame_live_p(auto fr, XaaeAnyList cstk) {
  if (al_is_null(fr)) {
    return true;
  } else if (al_is_null(cstk)) {
    return false;
  } else if (al_eq(al_head(cstk), fr)) {
    return true;
  } else {
    return xaire_frame_live_p(fr, al_tail(cstk));
  }
}

/// Drops task records (innermost first) whose task already returned or unwound.
[[nodiscard]] XaaeAnyList xaire_live_task_recs(XaaeAnyList recs, XaaeAnyList cstk) {
  if (al_is_null(recs)) {
    return nullptr;
  } else if (xaire_frame_live_p(al_head(al_head(recs)), cstk)) {
    return recs;
  } else {
    return xaire_live_task_recs(al_tail(recs), cstk);
  }
}

/// Records a forced future body as a task in TC slot -4: (return-frame . first-frame-id), so arenas it opens get the
/// compiled runtime's fresh per-task with-arena budget (xaire-task-arena-depth).
[[nodiscard]] XaaeState xaire_push_task_rec(XaaeState st, auto fr, int64_t fid) {
  const auto tc = xaire_st_tc(st);
  const auto live = xaire_live_task_recs(
    al_narrow<XaaeAnyList>(al_map_get_or(tc, int64_t{-4}, nullptr)),
    xaire_st_cstk(st)
  );
  return xaire_st_with_tc(st, al_put(tc, int64_t{-4}, al_cons(al_cons(fr, fid), live)));
}

/// Counts arena entries opened by frames with id >= fid (the frames of the innermost live task).
[[nodiscard]] int64_t xaire_count_arenas_from(XaaeArenaStack astk, int64_t fid, int64_t acc) {
  if (al_is_null(astk)) {
    return acc;
  } else if (al_tail(al_head(astk)) >= fid) {
    return xaire_count_arenas_from(al_tail(astk), fid, al_fx_add(acc, int64_t{1}));
  } else {
    return xaire_count_arenas_from(al_tail(astk), fid, acc);
  }
}

/// Depth that counts toward the 64-level with-arena limit: all open arenas, or inside a forced future body only the
/// ones opened since that task began (the compiled runtime gives every task a fresh budget).
[[nodiscard]] int64_t xaire_task_arena_depth(XaaeArenaStack astk, XaaeAnyList cstk, XaaeMemMap tc) {
  const auto n = xaire_list_len(astk);
  if (n < int64_t{64}) {
    return n;
  } else {
    const auto recs = xaire_live_task_recs(
      al_narrow<XaaeAnyList>(al_map_get_or(tc, int64_t{-4}, nullptr)),
      cstk
    );
    if (al_is_null(recs)) {
      return n;
    } else {
      return xaire_count_arenas_from(astk, al_tail(al_head(recs)), int64_t{0});
    }
  }
}

/// Dispatches closure calls to AIR module functions (matching explicit, captured, or self-passing
/// arity) or to `__xa_b_*` builtin routines.
// effects: (!io !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_exec_clo_call(AlVal clo_v, XaaeAnyList call_args, XaaeAnyList dsts, bool is_tail, XaaeState st) {
  const auto [ok, dc] = xaire_deref(clo_v, xaire_st_dgen(st));
  if (al_is_null(ok)) {
    return std::make_tuple(nullptr, dc);
  } else if (!(al_truthy(xaire_tag_head_p(dc, al_sym("xaire-clo"))))) {
    return std::make_tuple(nullptr, al_list(
      al_sym("trap"),
      "type",
      al_cat("call.clo: expected closure, got ", xaire_format_val(clo_v))
    ));
  } else {
    const auto cname = al_nth(int64_t{1}, dc);
    const auto caps = al_nth(int64_t{2}, dc);
    const auto is_bclo = (al_is_pair(al_tail(al_tail(al_tail(dc)))) &&
      al_eq(al_nth(int64_t{3}, dc), al_sym("builtin")));
    const auto callee = al_if(al_truthy(is_bclo), [&]() { return nullptr; }, [&]() { return al_get(xaire_st_fmap(st), cname); });
    if (!al_is_null(callee)) {
      const auto [callee1, fmap1] = xaire_ensure_fn(callee, xaire_st_fmap(st));
      const auto st1 = al_if(al_eq(fmap1, xaire_st_fmap(st)), [&]() { return st; }, [&]() { return al_put(st, int64_t{16}, fmap1); });
      const auto nparams = xaire_list_len(al_at_c<2>(callee1));
      const auto ncaps = xaire_list_len(caps);
      const auto nargs = xaire_list_len(call_args);
      if (nparams == nargs) {
        return xaire_exec_call_clo(callee1, call_args, clo_v, dsts, is_tail, st1);
      } else if ((ncaps > int64_t{0}) &&
        (!xaire_fn_uses_clo_self_p(callee1)) &&
        (nparams == (ncaps + nargs))) {
        return xaire_exec_call_clo(callee1, xaire_append(caps, call_args), clo_v, dsts, is_tail, st1);
      } else if ((ncaps > int64_t{0}) &&
        (!xaire_fn_uses_clo_self_p(callee1)) &&
        (nparams == (int64_t{1} + nargs))) {
        return xaire_exec_call_clo(callee1, al_cons(dc, call_args), clo_v, dsts, is_tail, st1);
      } else {
        return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", al_cat("call.clo arity mismatch to ", cname)));
      }
    } else {
      const auto bargs = xaire_append(caps, call_args);
      if (al_equal(cname, "write-stdout")) {
        return xaire_exec_write_stdout(bargs, dsts, is_tail, st);
      } else if (al_equal(cname, "xa-try")) {
        return xaire_exec_xa_try(bargs, dsts, is_tail, st);
      } else if (al_equal(cname, "map-fold")) {
        return xaire_exec_map_fold(bargs, dsts, is_tail, st);
      } else if (al_equal(cname, "force")) {
        return xaire_exec_force(bargs, dsts, is_tail, st);
      } else if (al_equal(cname, "vec-set")) {
        return xaire_exec_vec_set_or_put("rt_b_vec_set", bargs, dsts, is_tail, st);
      } else if (al_equal(cname, "put")) {
        return xaire_exec_vec_set_or_put("rt_b_put", bargs, dsts, is_tail, st);
      } else if (al_equal(cname, "funcall")) {
        if (al_is_null(bargs)) {
          return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", "rt_b_funcall expects closure"));
        } else {
          return xaire_exec_clo_call(al_head(bargs), al_tail(bargs), dsts, is_tail, st);
        }
      } else if (al_equal(cname, "apply")) {
        if (al_is_null(bargs) || al_is_null(al_tail(bargs))) {
          return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", "rt_b_apply expects closure and args"));
        } else {
          const auto [oka, args] = xaire_flatten_apply_args(al_tail(bargs), xaire_st_dgen(st), xaire_st_mem(st), nullptr);
          if (al_truthy(oka)) {
            return xaire_exec_clo_call(al_head(bargs), args, dsts, is_tail, st);
          } else {
            return std::make_tuple(nullptr, args);
          }
        }
      } else {
        const auto [okb, rvals] = xaire_call_builtin_vals(cname, bargs, st);
        if (al_eq(okb, al_sym("unknown"))) {
          return std::make_tuple(nullptr, al_list(al_sym("trap"), "user", al_cat("call.clo: unknown closure target ", cname)));
        } else if (al_is_null(okb)) {
          return std::make_tuple(nullptr, rvals);
        } else {
          return xaire_return_rvals(rvals, dsts, is_tail, st);
        }
      }
    }
  }
}

/// Dereferences and flattens the trailing proper-list argument of `rt_b_apply` into individual call arguments.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_flatten_apply_tail(AlVal xs, XaaeGenSet dgen, XaaeMemMap mem, XaaeAnyList acc) {
  const auto [ok, dv] = xaire_deref_mem(xs, dgen, mem);
  if (al_is_null(ok)) {
    return std::make_tuple(nullptr, dv);
  } else if (al_is_null(dv)) {
    return std::make_tuple(true, al_reverse(acc));
  } else if (al_is_pair(dv) && (!al_truthy(xaire_raw_p(dv))) && (!al_truthy(xaire_special_val_p(dv)))) {
    const auto [ok1, el] = xaire_deref(al_head(dv), dgen);
    if (al_is_null(ok1)) {
      return std::make_tuple(nullptr, el);
    } else {
      return xaire_flatten_apply_tail(al_tail(dv), dgen, mem, al_cons(el, acc));
    }
  } else {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "rt_b_apply expects proper list"));
  }
}

/// Collects leading positional arguments and appends the flattened final list argument for `rt_b_apply`.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_flatten_apply_args(XaaeAnyList args, XaaeGenSet dgen, XaaeMemMap mem, XaaeAnyList acc) {
  if (al_is_null(args)) {
    return std::make_tuple(nullptr, al_list(al_sym("trap"), "arity", "rt_b_apply expects closure and list"));
  } else if (al_is_null(al_tail(args))) {
    return xaire_flatten_apply_tail(al_head(args), dgen, mem, acc);
  } else {
    return xaire_flatten_apply_args(al_tail(args), dgen, mem, al_cons(al_head(args), acc));
  }
}

/// Binds the instruction operands and interpreter state fields shared by the `xaire-exec-*`
/// opcode-group handlers (expects `inst` and `st` in scope).
// macro
[[nodiscard]] AlVal xaire_with_inst_ctx(const std::vector<AlVal>& body) {
  return al_quasiquote(sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("dsts"), sexp(al_sym("nth"), int64_t{1}, al_sym("inst"))),
      sexp(al_sym("op"), sexp(al_sym("nth"), int64_t{2}, al_sym("inst"))),
      sexp(al_sym("args"), sexp(al_sym("nth"), int64_t{3}, al_sym("inst"))),
      sexp(al_sym("facts"), sexp(al_sym("nth"), int64_t{4}, al_sym("inst"))),
      sexp(al_sym("fn"), sexp(al_sym("xaire-st-fn"), al_sym("st"))),
      sexp(al_sym("blk"), sexp(al_sym("xaire-st-blk"), al_sym("st"))),
      sexp(al_sym("pc"), sexp(al_sym("xaire-st-pc"), al_sym("st"))),
      sexp(al_sym("env"), sexp(al_sym("xaire-st-env"), al_sym("st"))),
      sexp(al_sym("vt"), sexp(al_sym("at"), al_sym("fn"), int64_t{6})),
      sexp(al_sym("astk"), sexp(al_sym("xaire-st-astk"), al_sym("st"))),
      sexp(al_sym("ngen"), sexp(al_sym("xaire-st-ngen"), al_sym("st"))),
      sexp(al_sym("dgen"), sexp(al_sym("xaire-st-dgen"), al_sym("st"))),
      sexp(al_sym("mem"), sexp(al_sym("xaire-st-mem"), al_sym("st"))),
      sexp(al_sym("chkf"), sexp(al_sym("xaire-st-chkf"), al_sym("st"))),
      sexp(al_sym("mdata"), sexp(al_sym("xaire-st-data"), al_sym("st"))),
      sexp(al_sym("fmap"), sexp(al_sym("xaire-st-fmap"), al_sym("st")))
    ),
    al_unquote_splice(body)
  ));
}

/// AIR-H constants, `h.null?`/`h.is` kind predicates, `h.check` and `h.refine` fact checks.
// local
// effects: (!io !try)
[[nodiscard]] AlVal xaire_exec_h_pred(XaaeAnyList inst, XaaeState st) {
  return xaire_with_inst_ctx(
    [&]() -> AlVal {
      const auto xar_case_k = al_head(inst);
      if (al_equal(xar_case_k, al_sym("h.const"))) {
        if (al_is_null(args)) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "h.const expects 1 arg"));
        } else {
          const auto op0 = al_nth(int64_t{0}, args);
          const auto t0 = al_head(op0);
          if (al_eq(t0, al_sym("imm-i"))) {
            const auto [ok2, nenv] = xaire_bind_dsts_loop(
              dsts,
              al_list(al_nth(int64_t{1}, op0)),
              env,
              facts,
              chkf,
              dgen,
              mem,
              al_at_c<1>(fn)
            );
            if (al_is_null(ok2)) {
              return al_values(nullptr, nenv);
            } else {
              return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
            }
          } else if (al_eq(t0, al_sym("imm-f"))) {
            const auto [ok2, nenv] = xaire_bind_dsts_loop(
              dsts,
              al_list(al_nth(int64_t{1}, op0)),
              env,
              facts,
              chkf,
              dgen,
              mem,
              al_at_c<1>(fn)
            );
            if (al_is_null(ok2)) {
              return al_values(nullptr, nenv);
            } else {
              return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
            }
          } else {
            const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
            if (al_is_null(ok)) {
              return al_values(nullptr, vals);
            } else {
              const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, vals, env, facts, chkf, dgen, mem, al_at_c<1>(fn));
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.null?"))) {
        if (xaire_list_len(args) < int64_t{1}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "h.null? expects 1 arg"));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [okd, dv] = xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem);
            if (al_is_null(okd)) {
              return al_values(nullptr, dv);
            } else {
              const auto [ok2, nenv] = xaire_bind_dsts_loop(
                dsts,
                al_list(xaire_mk_b1(al_is_null(dv))),
                env,
                facts,
                chkf,
                dgen,
                mem,
                al_at_c<1>(fn)
              );
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.is"))) {
        if ((xaire_list_len(args) < int64_t{2}) ||
          (!(al_eq(al_head(al_nth(int64_t{0}, args)), al_sym("imm-kind"))))) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "h.is expects kind and val"));
        } else {
          const auto kname = al_nth(int64_t{1}, al_nth(int64_t{0}, args));
          const auto [ok, vals] = xaire_eval_ops(al_tail(args), env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [okk, res] = xaire_val_is_kind_p(al_nth(int64_t{0}, vals), kname, dgen, mem);
            if (al_is_null(okk)) {
              return al_values(nullptr, res);
            } else {
              const auto [ok2, nenv] = xaire_bind_dsts_loop(
                dsts,
                al_list(xaire_mk_b1(res)),
                env,
                facts,
                chkf,
                dgen,
                mem,
                al_at_c<1>(fn)
              );
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.check"))) {
        if ((xaire_list_len(args) < int64_t{2}) ||
          (!(al_eq(al_head(al_nth(int64_t{0}, args)), al_sym("imm-kind"))))) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "h.check expects kind and val"));
        } else {
          const auto kname = al_nth(int64_t{1}, al_nth(int64_t{0}, args));
          const auto [ok, vals] = xaire_eval_ops(al_tail(args), env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [okk, res] = xaire_val_is_kind_p(al_nth(int64_t{0}, vals), kname, dgen, mem);
            if (al_is_null(okk)) {
              return al_values(nullptr, res);
            } else if (al_is_null(res)) {
              return al_values(nullptr, al_list(al_sym("trap"), "type", al_cat("h.check failed: expected ", kname)));
            } else {
              const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, vals, env, facts, chkf, dgen, mem, al_at_c<1>(fn));
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.refine"))) {
        if ((xaire_list_len(args) < int64_t{2}) ||
          (!(al_eq(al_head(al_nth(int64_t{1}, args)), al_sym("imm-fact"))))) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "h.refine expects val and fact"));
        } else {
          const auto rfact = al_nth(int64_t{1}, al_nth(int64_t{1}, args));
          const auto [ok, val0] = xaire_eval_op(al_nth(int64_t{0}, args), env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, val0);
          } else {
            const auto [okc, err] = [&]() -> std::tuple<AlVal, AlVal> {
              if (al_truthy(chkf)) {
                return xaire_check_fact(val0, rfact, env, dgen, mem, al_cat(al_at_c<1>(fn), " h.refine"));
              } else {
                return std::make_tuple(true, nullptr);
              }
            }();
            if (al_is_null(okc)) {
              return al_values(nullptr, err);
            } else {
              const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, al_list(val0), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
              }
            }
          }
        }
      } else {
        return al_values(nullptr, al_list(al_sym("trap"), "user", al_cat("unsupported instruction: ", op)));
      }
    }()
  );
}

/// AIR-H generic/fixnum arithmetic, comparisons, f64 boxing and `h.cons`/`h.car`/`h.cdr`.
// local
// effects: (!io !try)
[[nodiscard]] AlVal xaire_exec_h_arith(XaaeAnyList inst, XaaeState st) {
  return xaire_with_inst_ctx(
    [&]() -> AlVal {
      const auto xar_case_k = al_head(inst);
      if (al_equal(xar_case_k, al_sym("h.add")) || al_equal(xar_case_k, al_sym("h.sub")) || al_equal(xar_case_k, al_sym("h.mul")) || al_equal(xar_case_k, al_sym("h.div")) || al_equal(xar_case_k, al_sym("h.mod"))) {
        if (xaire_list_len(args) < int64_t{2}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", al_cat(op, " expects 2 args")));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [ok1, dv0] = xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem);
            if (al_is_null(ok1)) {
              return al_values(nullptr, dv0);
            } else {
              const auto [ok2, dv1] = xaire_deref_mem(al_nth(int64_t{1}, vals), dgen, mem);
              if (al_is_null(ok2)) {
                return al_values(nullptr, dv1);
              } else {
                const auto [ok3, res] = xaire_eval_h_num_op(op, dv0, dv1, astk);
                if (al_is_null(ok3)) {
                  return al_values(nullptr, res);
                } else {
                  const auto [ok4, nenv] = xaire_bind_dsts_loop(dsts, al_list(res), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
                  if (al_is_null(ok4)) {
                    return al_values(nullptr, nenv);
                  } else {
                    return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
                  }
                }
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.fx.add")) || al_equal(xar_case_k, al_sym("h.fx.sub")) || al_equal(xar_case_k, al_sym("h.fx.mul")) || al_equal(xar_case_k, al_sym("h.fx.div")) || al_equal(xar_case_k, al_sym("h.fx.mod")) || al_equal(xar_case_k, al_sym("h.fx.and")) || al_equal(xar_case_k, al_sym("h.fx.or")) || al_equal(xar_case_k, al_sym("h.fx.xor")) || al_equal(xar_case_k, al_sym("h.fx.shl")) || al_equal(xar_case_k, al_sym("h.fx.shr"))) {
        if (xaire_list_len(args) < int64_t{2}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", al_cat(op, " expects 2 args")));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [okd, dvals] = xaire_deref_list(vals, dgen, nullptr);
            if (al_is_null(okd)) {
              return al_values(nullptr, dvals);
            } else {
              const auto [ok3, res] = xaire_eval_h_fx_op(op, al_nth(int64_t{0}, dvals), al_nth(int64_t{1}, dvals));
              if (al_is_null(ok3)) {
                return al_values(nullptr, res);
              } else {
                const auto [ok4, nenv] = xaire_bind_dsts_loop(dsts, al_list(res), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
                if (al_is_null(ok4)) {
                  return al_values(nullptr, nenv);
                } else {
                  return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
                }
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.lt")) || al_equal(xar_case_k, al_sym("h.le")) || al_equal(xar_case_k, al_sym("h.gt")) || al_equal(xar_case_k, al_sym("h.ge")) || al_equal(xar_case_k, al_sym("h.num.eq")) || al_equal(xar_case_k, al_sym("h.fx.eq")) || al_equal(xar_case_k, al_sym("h.fx.lt")) || al_equal(xar_case_k, al_sym("h.fx.le")) || al_equal(xar_case_k, al_sym("h.fx.gt")) || al_equal(xar_case_k, al_sym("h.fx.ge")) || al_equal(xar_case_k, al_sym("h.eq")) || al_equal(xar_case_k, al_sym("h.ne")) || al_equal(xar_case_k, al_sym("h.equal"))) {
        if (xaire_list_len(args) < int64_t{2}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", al_cat(op, " expects 2 args")));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [okd, dvals] = xaire_deref_list(vals, dgen, nullptr);
            if (al_is_null(okd)) {
              return al_values(nullptr, dvals);
            } else {
              const auto [ok3, res] = xaire_eval_h_cmp(op, al_nth(int64_t{0}, dvals), al_nth(int64_t{1}, dvals), dgen, mem);
              if (al_is_null(ok3)) {
                return al_values(nullptr, res);
              } else {
                const auto [ok4, nenv] = xaire_bind_dsts_loop(dsts, al_list(res), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
                if (al_is_null(ok4)) {
                  return al_values(nullptr, nenv);
                } else {
                  return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
                }
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.f64.box"))) {
        if (xaire_list_len(args) < int64_t{1}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "h.f64.box expects 1 arg"));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto fv = xaire_unwrap_f64(al_nth(int64_t{0}, vals));
            if (!al_is_f64(fv)) {
              return al_values(nullptr, al_list(al_sym("trap"), "type", "h.f64.box expects f64"));
            } else {
              const auto res = xaire_wrap_arena(fv, astk);
              const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, al_list(res), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.f64.unbox"))) {
        if (xaire_list_len(args) < int64_t{1}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "h.f64.unbox expects 1 arg"));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [okd, dv] = xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem);
            if (al_is_null(okd)) {
              return al_values(nullptr, dv);
            } else {
              const auto fv = [&]() -> AlVal {
                if (al_is_f64(dv)) {
                  return dv;
                } else if (al_is_int(dv)) {
                  return al_f64(dv);
                } else {
                  return nullptr;
                }
              }();
              if (!al_is_f64(fv)) {
                return al_values(nullptr, al_list(al_sym("trap"), "type", "h.f64.unbox expects boxed f64 or int"));
              } else {
                const auto [ok2, nenv] = xaire_bind_dsts_loop(
                  dsts,
                  al_list(xaire_mk_f64(fv)),
                  env,
                  facts,
                  chkf,
                  dgen,
                  mem,
                  al_at_c<1>(fn)
                );
                if (al_is_null(ok2)) {
                  return al_values(nullptr, nenv);
                } else {
                  return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
                }
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.cons"))) {
        if (xaire_list_len(args) < int64_t{2}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "h.cons expects 2 args"));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto res = xaire_wrap_arena(al_cons(al_nth(int64_t{0}, vals), al_nth(int64_t{1}, vals)), astk);
            const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, al_list(res), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
            if (al_is_null(ok2)) {
              return al_values(nullptr, nenv);
            } else {
              return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.car")) || al_equal(xar_case_k, al_sym("h.cdr"))) {
        if (xaire_list_len(args) < int64_t{1}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", al_cat(op, " expects 1 arg")));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [okd, dv] = xaire_deref_mem(al_nth(int64_t{0}, vals), dgen, mem);
            if (al_is_null(okd)) {
              return al_values(nullptr, dv);
            } else if (al_is_null(dv)) {
              const auto [ok2, nenv] = xaire_bind_dsts_loop(
                dsts,
                al_list(nullptr),
                env,
                facts,
                chkf,
                dgen,
                mem,
                al_at_c<1>(fn)
              );
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
              }
            } else if ((!al_is_pair(dv)) || al_truthy(xaire_raw_p(dv)) || al_truthy(xaire_special_val_p(dv))) {
              return al_values(nullptr, al_list(al_sym("trap"), "type", al_cat(op, ": expected pair")));
            } else {
              const auto res = al_if(al_equal(op, "h.car"), [&]() { return al_head(dv); }, [&]() { return al_tail(dv); });
              const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, al_list(res), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
              }
            }
          }
        }
      } else {
        return al_values(nullptr, al_list(al_sym("trap"), "user", al_cat("unsupported instruction: ", op)));
      }
    }()
  );
}

/// AIR-H vector construction, `h.vec.len` and bounds-checked `h.vec.ref` (host and AIR-L heap vectors).
// local
// effects: (!io !try)
[[nodiscard]] AlVal xaire_exec_h_vec(XaaeAnyList inst, XaaeState st) {
  return xaire_with_inst_ctx(
    [&]() -> AlVal {
      const auto xar_case_k = al_head(inst);
      if (al_equal(xar_case_k, al_sym("h.vec.new"))) {
        const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
        if (al_is_null(ok)) {
          return al_values(nullptr, vals);
        } else {
          const auto res = xaire_wrap_arena(xaire_list_to_vec(vals), astk);
          const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, al_list(res), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
          if (al_is_null(ok2)) {
            return al_values(nullptr, nenv);
          } else {
            return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.vec.len"))) {
        if (xaire_list_len(args) < int64_t{1}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "h.vec.len expects 1 arg"));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [okd, dv] = xaire_deref(al_nth(int64_t{0}, vals), dgen);
            if (al_is_null(okd)) {
              return al_values(nullptr, dv);
            } else if (al_is_vec(dv)) {
              const auto [ok2, nenv] = xaire_bind_dsts_loop(
                dsts,
                al_list(al_len(dv)),
                env,
                facts,
                chkf,
                dgen,
                mem,
                al_at_c<1>(fn)
              );
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
              }
            } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-struct")))) {
              const auto [ok2, nenv] = xaire_bind_dsts_loop(
                dsts,
                al_list(xaire_list_len(al_nth(int64_t{2}, dv))),
                env,
                facts,
                chkf,
                dgen,
                mem,
                al_at_c<1>(fn)
              );
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
              }
            } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-href"))) &&
              (al_nth(int64_t{2}, dv) == int64_t{5})) {
              const auto addr = al_nth(int64_t{1}, dv);
              const auto hk = xaire_href_hdr_kind(addr, mem);
              const auto vlen = [&]() -> AlVal {
                if (al_is_int(hk) && (hk == int64_t{104})) {
                  return xaire_unwrap_int(xaire_mem_load(mem, (addr + int64_t{8}), "i64"));
                } else if (al_is_int(hk) && ((hk == int64_t{120}) || (hk == int64_t{152}))) {
                  return al_div((xaire_href_totb(addr, mem) - int64_t{8}), int64_t{8});
                } else {
                  return nullptr;
                }
              }();
              if (al_is_null(vlen)) {
                return al_values(nullptr, al_list(al_sym("trap"), "type", "h.vec.len expects vec or struct"));
              } else {
                const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, al_list(vlen), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
                if (al_is_null(ok2)) {
                  return al_values(nullptr, nenv);
                } else {
                  return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
                }
              }
            } else {
              return al_values(nullptr, al_list(al_sym("trap"), "type", "h.vec.len expects vec or struct"));
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.vec.ref"))) {
        if (xaire_list_len(args) < int64_t{2}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "h.vec.ref expects 2 args"));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [okd, dv] = xaire_deref(al_nth(int64_t{0}, vals), dgen);
            if (al_is_null(okd)) {
              return al_values(nullptr, dv);
            } else if (al_is_vec(dv)) {
              const auto [oki, idx] = xaire_resolve_idx(al_nth(int64_t{1}, vals), al_len(dv), "h.vec.ref");
              if (al_is_null(oki)) {
                return al_values(nullptr, idx);
              } else {
                const auto [ok2, nenv] = xaire_bind_dsts_loop(
                  dsts,
                  al_list(al_vec_ref(dv, idx)),
                  env,
                  facts,
                  chkf,
                  dgen,
                  mem,
                  al_at_c<1>(fn)
                );
                if (al_is_null(ok2)) {
                  return al_values(nullptr, nenv);
                } else {
                  return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
                }
              }
            } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-struct")))) {
              const auto fs = al_nth(int64_t{2}, dv);
              const auto [oki, idx] = xaire_resolve_idx(al_nth(int64_t{1}, vals), xaire_list_len(fs), "h.vec.ref");
              if (al_is_null(oki)) {
                return al_values(nullptr, idx);
              } else {
                const auto [ok2, nenv] = xaire_bind_dsts_loop(
                  dsts,
                  al_list(al_nth(idx, fs)),
                  env,
                  facts,
                  chkf,
                  dgen,
                  mem,
                  al_at_c<1>(fn)
                );
                if (al_is_null(ok2)) {
                  return al_values(nullptr, nenv);
                } else {
                  return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
                }
              }
            } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-href"))) &&
              (al_nth(int64_t{2}, dv) == int64_t{5})) {
              const auto addr = al_nth(int64_t{1}, dv);
              const auto hk = xaire_href_hdr_kind(addr, mem);
              if (al_is_int(hk) && (hk == int64_t{104})) {
                const auto vlen = xaire_unwrap_int(xaire_mem_load(mem, (addr + int64_t{8}), "i64"));
                const auto [oki, idx] = xaire_resolve_idx(al_nth(int64_t{1}, vals), vlen, "h.vec.ref");
                if (al_is_null(oki)) {
                  return al_values(nullptr, idx);
                } else {
                  const auto [ok2, nenv] = xaire_bind_dsts_loop(
                    dsts,
                    al_list(xaire_mem_load(mem, (addr + int64_t{16} + (idx * int64_t{8})), "val")),
                    env,
                    facts,
                    chkf,
                    dgen,
                    mem,
                    al_at_c<1>(fn)
                  );
                  if (al_is_null(ok2)) {
                    return al_values(nullptr, nenv);
                  } else {
                    return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
                  }
                }
              } else if (al_is_int(hk) && ((hk == int64_t{120}) || (hk == int64_t{152}))) {
                const auto nfields = al_div((xaire_href_totb(addr, mem) - int64_t{8}), int64_t{8});
                const auto [oki, idx] = xaire_resolve_idx(al_nth(int64_t{1}, vals), nfields, "h.vec.ref");
                if (al_is_null(oki)) {
                  return al_values(nullptr, idx);
                } else {
                  const auto rv = [&]() -> AlVal {
                    if (idx == int64_t{0}) {
                      return xaire_mem_load(mem, (addr + int64_t{8}), "val");
                    } else if (hk == int64_t{120}) {
                      return xaire_wrap_arena(
                        xaire_unwrap_f64(xaire_mem_load(mem, (addr + int64_t{16} + ((idx - int64_t{1}) * int64_t{8})), "f64")),
                        astk
                      );
                    } else {
                      const auto iv = xaire_unwrap_int(xaire_mem_load(mem, (addr + int64_t{16} + ((idx - int64_t{1}) * int64_t{8})), "i64"));
                      if (al_truthy(xaire_fixnum_p(iv))) {
                        return iv;
                      } else {
                        return xaire_wrap_arena(iv, astk);
                      }
                    }
                  }();
                  const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, al_list(rv), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
                  if (al_is_null(ok2)) {
                    return al_values(nullptr, nenv);
                  } else {
                    return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
                  }
                }
              } else {
                return al_values(nullptr, al_list(al_sym("trap"), "type", "h.vec.ref expects vec or struct"));
              }
            } else {
              return al_values(nullptr, al_list(al_sym("trap"), "type", "h.vec.ref expects vec or struct"));
            }
          }
        }
      } else {
        return al_values(nullptr, al_list(al_sym("trap"), "user", al_cat("unsupported instruction: ", op)));
      }
    }()
  );
}

/// AIR-H `h.vec.set[.reuse]` across host, struct and heap vectors, plus `h.str.len`/`h.str.byte`/`h.str.cat`.
// local
// effects: (!io !try)
[[nodiscard]] AlVal xaire_exec_h_vec_set_str(XaaeAnyList inst, XaaeState st) {
  return xaire_with_inst_ctx(
    [&]() -> AlVal {
      const auto xar_case_k = al_head(inst);
      if (al_equal(xar_case_k, al_sym("h.vec.set")) || al_equal(xar_case_k, al_sym("h.vec.set.reuse"))) {
        if (xaire_list_len(args) < int64_t{3}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", al_cat(op, " expects 3 args")));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [okd, dv] = xaire_deref_live_href(al_nth(int64_t{0}, vals), dgen, xaire_st_agen(st));
            if (al_is_null(okd)) {
              return al_values(nullptr, dv);
            } else if (al_is_vec(dv)) {
              const auto [oki, idx] = xaire_resolve_idx(al_nth(int64_t{1}, vals), al_len(dv), op);
              if (al_is_null(oki)) {
                return al_values(nullptr, idx);
              } else {
                const auto res = xaire_wrap_arena(al_vec_set(dv, idx, al_nth(int64_t{2}, vals)), astk);
                const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, al_list(res), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
                if (al_is_null(ok2)) {
                  return al_values(nullptr, nenv);
                } else {
                  return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
                }
              }
            } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-struct")))) {
              const auto fs = al_nth(int64_t{2}, dv);
              const auto sk = al_nth(int64_t{1}, dv);
              const auto [oki, idx] = xaire_resolve_idx(al_nth(int64_t{1}, vals), xaire_list_len(fs), op);
              if (al_is_null(oki)) {
                return al_values(nullptr, idx);
              } else {
                const auto [okv, drep] = xaire_deref_mem(al_nth(int64_t{2}, vals), dgen, mem);
                if (al_is_null(okv)) {
                  return al_values(nullptr, drep);
                } else {
                  const auto keep_raw = [&]() -> AlVal {
                    if (al_equal(sk, "raw-f64-struct")) {
                      return ((idx > int64_t{0}) && al_is_f64(drep));
                    } else if (al_equal(sk, "raw-i64-struct")) {
                      return ((idx > int64_t{0}) &&
                        al_is_int(drep) &&
                        (!al_is_f64(drep)) &&
                        (drep >= xaire_i64_min()) &&
                        (drep <= xaire_i64_max()));
                    } else {
                      return true;
                    }
                  }();
                  const auto nfs = xaire_list_set(fs, idx, al_nth(int64_t{2}, vals));
                  const auto res = xaire_wrap_arena(
                    al_if(al_truthy(keep_raw), [&]() { return xaire_mk_struct(sk, nfs); }, [&]() { return xaire_list_to_vec(nfs); }),
                    astk
                  );
                  const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, al_list(res), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
                  if (al_is_null(ok2)) {
                    return al_values(nullptr, nenv);
                  } else {
                    return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
                  }
                }
              }
            } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-href"))) &&
              (al_nth(int64_t{2}, dv) == int64_t{5}) &&
              (!al_is_null(mem))) {
              const auto addr = al_nth(int64_t{1}, dv);
              const auto hk = xaire_href_hdr_kind(addr, mem);
              if (al_is_int(hk) && (hk == int64_t{104})) {
                const auto vlen = xaire_unwrap_int(xaire_mem_load(mem, (addr + int64_t{8}), "i64"));
                const auto [oki, idx] = xaire_resolve_idx(al_nth(int64_t{1}, vals), vlen, op);
                if (al_is_null(oki)) {
                  return al_values(nullptr, idx);
                } else {
                  const auto nv = xaire_list_to_vec(xaire_href_vec_to_list(mem, addr, int64_t{0}, vlen, nullptr));
                  const auto res = xaire_wrap_arena(al_vec_set(nv, idx, al_nth(int64_t{2}, vals)), astk);
                  const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, al_list(res), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
                  if (al_is_null(ok2)) {
                    return al_values(nullptr, nenv);
                  } else {
                    return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
                  }
                }
              } else if (al_is_int(hk) && ((hk == int64_t{120}) || (hk == int64_t{152}))) {
                const auto [oks, res, st1] = xaire_raw_struct_set(
                  addr,
                  hk,
                  al_nth(int64_t{1}, vals),
                  al_nth(int64_t{2}, vals),
                  op,
                  st
                );
                if (al_is_null(oks)) {
                  return al_values(nullptr, res);
                } else {
                  const auto [ok2, nenv] = xaire_bind_dsts_loop(
                    dsts,
                    al_list(res),
                    env,
                    facts,
                    chkf,
                    dgen,
                    xaire_st_mem(st1),
                    al_at_c<1>(fn)
                  );
                  if (al_is_null(ok2)) {
                    return al_values(nullptr, nenv);
                  } else {
                    return al_values(true, xaire_st_with_pc(st1, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
                  }
                }
              } else {
                return al_values(nullptr, al_list(al_sym("trap"), "type", al_cat(op, " expects vec or struct")));
              }
            } else {
              return al_values(nullptr, al_list(al_sym("trap"), "type", al_cat(op, " expects vec or struct")));
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.str.len"))) {
        if (xaire_list_len(args) < int64_t{1}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "h.str.len expects 1 arg"));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [okd, dv] = xaire_deref(al_nth(int64_t{0}, vals), dgen);
            if (al_is_null(okd)) {
              return al_values(nullptr, dv);
            } else if (!al_is_str(dv)) {
              return al_values(nullptr, al_list(al_sym("trap"), "type", "h.str.len expects string"));
            } else {
              const auto [ok2, nenv] = xaire_bind_dsts_loop(
                dsts,
                al_list(al_len(dv)),
                env,
                facts,
                chkf,
                dgen,
                mem,
                al_at_c<1>(fn)
              );
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.str.byte"))) {
        if (xaire_list_len(args) < int64_t{2}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "h.str.byte expects 2 args"));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [okd, dv] = xaire_deref(al_nth(int64_t{0}, vals), dgen);
            if (al_is_null(okd)) {
              return al_values(nullptr, dv);
            } else if (!al_is_str(dv)) {
              return al_values(nullptr, al_list(al_sym("trap"), "type", "h.str.byte expects string"));
            } else {
              const auto [oki, idx] = xaire_resolve_idx(al_nth(int64_t{1}, vals), al_len(dv), "h.str.byte");
              if (al_is_null(oki)) {
                return al_values(nullptr, idx);
              } else {
                const auto [ok2, nenv] = xaire_bind_dsts_loop(
                  dsts,
                  al_list(al_at(dv, idx)),
                  env,
                  facts,
                  chkf,
                  dgen,
                  mem,
                  al_at_c<1>(fn)
                );
                if (al_is_null(ok2)) {
                  return al_values(nullptr, nenv);
                } else {
                  return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
                }
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.str.cat"))) {
        const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
        if (al_is_null(ok)) {
          return al_values(nullptr, vals);
        } else {
          const auto [okd, dvals] = xaire_deref_list(vals, dgen, nullptr);
          if (al_is_null(okd)) {
            return al_values(nullptr, dvals);
          } else if (!al_truthy(xaire_all_strs_p(dvals))) {
            return al_values(nullptr, al_list(al_sym("trap"), "type", "h.str.cat expects strings"));
          } else {
            const auto res = xaire_wrap_arena(al_bytes_concat(dvals), astk);
            const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, al_list(res), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
            if (al_is_null(ok2)) {
              return al_values(nullptr, nenv);
            } else {
              return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
            }
          }
        }
      } else {
        return al_values(nullptr, al_list(al_sym("trap"), "user", al_cat("unsupported instruction: ", op)));
      }
    }()
  );
}

/// AIR-H map get/put, `h.rev.reuse`, struct construction/access and closure creation.
// local
// effects: (!io !try)
[[nodiscard]] AlVal xaire_exec_h_map_struct(XaaeAnyList inst, XaaeState st) {
  return xaire_with_inst_ctx(
    [&]() -> AlVal {
      const auto xar_case_k = al_head(inst);
      if (al_equal(xar_case_k, al_sym("h.map.get"))) {
        if (xaire_list_len(args) < int64_t{2}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "h.map.get expects 2 args"));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [okd, dm] = xaire_deref(al_nth(int64_t{0}, vals), dgen);
            if (al_is_null(okd)) {
              return al_values(nullptr, dm);
            } else {
              const auto [okc, err] = xaire_check_no_dead_wl(al_list(al_nth(int64_t{1}, vals)), dgen, xaire_st_agen(st));
              if (al_is_null(okc)) {
                return al_values(nullptr, err);
              } else {
                const auto [okd2, dk] = xaire_deref(al_nth(int64_t{1}, vals), dgen);
                if (al_is_null(okd2)) {
                  return al_values(nullptr, dk);
                } else if (!al_is_map(dm)) {
                  return al_values(nullptr, al_list(al_sym("trap"), "type", "h.map.get expects map"));
                } else {
                  const auto [ok2, nenv] = xaire_bind_dsts_loop(
                    dsts,
                    al_list(xaire_map_get_key(dm, dk, mem)),
                    env,
                    facts,
                    chkf,
                    dgen,
                    mem,
                    al_at_c<1>(fn)
                  );
                  if (al_is_null(ok2)) {
                    return al_values(nullptr, nenv);
                  } else {
                    return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
                  }
                }
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.map.put")) || al_equal(xar_case_k, al_sym("h.map.put.reuse"))) {
        if (xaire_list_len(args) < int64_t{3}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", al_cat(op, " expects 3 args")));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [okd, dm] = xaire_deref(al_nth(int64_t{0}, vals), dgen);
            if (al_is_null(okd)) {
              return al_values(nullptr, dm);
            } else {
              const auto [okc, err] = xaire_check_no_dead_wl(al_list(al_nth(int64_t{1}, vals)), dgen, xaire_st_agen(st));
              if (al_is_null(okc)) {
                return al_values(nullptr, err);
              } else {
                const auto [okd2, dk] = xaire_deref(al_nth(int64_t{1}, vals), dgen);
                if (al_is_null(okd2)) {
                  return al_values(nullptr, dk);
                } else if (!al_is_map(dm)) {
                  return al_values(nullptr, al_list(al_sym("trap"), "type", al_cat(op, " expects map")));
                } else {
                  const auto res = xaire_wrap_arena(xaire_map_put_key(dm, dk, al_nth(int64_t{2}, vals), mem), astk);
                  const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, al_list(res), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
                  if (al_is_null(ok2)) {
                    return al_values(nullptr, nenv);
                  } else {
                    return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
                  }
                }
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.rev.reuse"))) {
        if (xaire_list_len(args) < int64_t{1}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "h.rev.reuse expects 1 or 2 args"));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto tail = al_if((xaire_list_len(vals) >= int64_t{2}), [&]() { return al_nth(int64_t{1}, vals); }, [&]() { return nullptr; });
            const auto [okr, revl] = xaire_rev_append_deref(al_nth(int64_t{0}, vals), tail, dgen, mem);
            if (al_is_null(okr)) {
              return al_values(nullptr, revl);
            } else {
              const auto res = xaire_wrap_arena(revl, astk);
              const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, al_list(res), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.struct.new"))) {
        const auto has_k = (al_is_pair(args) && al_eq(al_head(al_nth(int64_t{0}, args)), al_sym("imm-kind")));
        const auto kname = al_if(al_truthy(has_k), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{0}, args)); }, [&]() { return "vec"; });
        const auto fargs = al_if(al_truthy(has_k), [&]() { return al_tail(args); }, [&]() { return args; });
        const auto [ok, vals] = xaire_eval_ops(fargs, env, mdata, vt);
        if (al_is_null(ok)) {
          return al_values(nullptr, vals);
        } else {
          const auto res = xaire_wrap_arena(xaire_mk_struct(kname, vals), astk);
          const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, al_list(res), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
          if (al_is_null(ok2)) {
            return al_values(nullptr, nenv);
          } else {
            return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.struct.get"))) {
        const auto has_k = (al_is_pair(args) && al_eq(al_head(al_nth(int64_t{0}, args)), al_sym("imm-kind")));
        const auto kname = al_if(al_truthy(has_k), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{0}, args)); }, [&]() { return nullptr; });
        const auto rem = al_if(al_truthy(has_k), [&]() { return al_tail(args); }, [&]() { return args; });
        if (xaire_list_len(rem) < int64_t{2}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "h.struct.get expects struct and index"));
        } else {
          const auto [ok, vals] = xaire_eval_ops(rem, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [okd, ds] = xaire_deref(al_nth(int64_t{0}, vals), dgen);
            if (al_is_null(okd)) {
              return al_values(nullptr, ds);
            } else {
              const auto idx = xaire_unwrap_strict_int(al_nth(int64_t{1}, vals));
              if (al_is_null(idx)) {
                return al_values(nullptr, al_list(al_sym("trap"), "type", "h.struct.get expects int index"));
              } else if (al_truthy(xaire_tag_head_p(ds, al_sym("xaire-struct")))) {
                if ((!al_is_null(kname)) && (!(al_equal(kname, al_nth(int64_t{1}, ds))))) {
                  return al_values(nullptr, al_list(al_sym("trap"), "type", al_cat("h.struct.get kind mismatch: expected ", kname)));
                } else {
                  const auto fs = al_nth(int64_t{2}, ds);
                  if ((idx < int64_t{0}) || (idx >= xaire_list_len(fs))) {
                    return al_values(nullptr, al_list(al_sym("trap"), "bounds", "h.struct.get index out of bounds"));
                  } else {
                    const auto [ok2, nenv] = xaire_bind_dsts_loop(
                      dsts,
                      al_list(al_nth(idx, fs)),
                      env,
                      facts,
                      chkf,
                      dgen,
                      mem,
                      al_at_c<1>(fn)
                    );
                    if (al_is_null(ok2)) {
                      return al_values(nullptr, nenv);
                    } else {
                      return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
                    }
                  }
                }
              } else if (al_is_vec(ds)) {
                if ((idx < int64_t{0}) || (idx >= al_len(ds))) {
                  return al_values(nullptr, al_list(al_sym("trap"), "bounds", "h.struct.get index out of bounds"));
                } else {
                  const auto [ok2, nenv] = xaire_bind_dsts_loop(
                    dsts,
                    al_list(al_vec_ref(ds, idx)),
                    env,
                    facts,
                    chkf,
                    dgen,
                    mem,
                    al_at_c<1>(fn)
                  );
                  if (al_is_null(ok2)) {
                    return al_values(nullptr, nenv);
                  } else {
                    return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
                  }
                }
              } else {
                return al_values(nullptr, al_list(al_sym("trap"), "type", "h.struct.get expects struct or vec"));
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.clo.new"))) {
        if ((xaire_list_len(args) < int64_t{1}) ||
          al_is_null(al_nth(int64_t{1}, al_nth(int64_t{0}, args)))) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "h.clo.new expects closure fn name"));
        } else {
          const auto cname = al_nth(int64_t{1}, al_nth(int64_t{0}, args));
          const auto [ok, caps] = xaire_eval_ops(al_tail(args), env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, caps);
          } else {
            const auto clo = [&]() -> AlVal {
              if (al_is_str(cname) &&
                (al_len(cname) > int64_t{7}) &&
                al_equal(al_sub(cname, int64_t{0}, int64_t{7}), "__xa_b_")) {
                return al_list(
                  al_sym("xaire-clo"),
                  al_sub(cname, int64_t{7}, al_len(cname)),
                  caps,
                  al_sym("builtin")
                );
              } else {
                return xaire_mk_clo(cname, caps);
              }
            }();
            const auto res = xaire_wrap_arena(clo, astk);
            const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, al_list(res), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
            if (al_is_null(ok2)) {
              return al_values(nullptr, nenv);
            } else {
              return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
            }
          }
        }
      } else {
        return al_values(nullptr, al_list(al_sym("trap"), "user", al_cat("unsupported instruction: ", op)));
      }
    }()
  );
}

/// AIR-H catch frames, generational arena enter/exit with evacuation, and `h.fuel` accounting.
// local
// effects: (!io !try)
[[nodiscard]] AlVal xaire_exec_h_region(XaaeAnyList inst, XaaeState st) {
  return xaire_with_inst_ctx(
    [&]() -> AlVal {
      const auto xar_case_k = al_head(inst);
      if (al_equal(xar_case_k, al_sym("h.catch.enter"))) {
        if ((xaire_list_len(args) < int64_t{1}) ||
          (!(al_eq(al_head(al_nth(int64_t{0}, args)), al_sym("blk-ref"))))) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "h.catch.enter expects handler block"));
        } else {
          const auto bref = al_nth(int64_t{0}, args);
          const auto hname = al_nth(int64_t{1}, bref);
          const auto harg_ops = al_nth(int64_t{2}, bref);
          const auto [ok, hargs] = xaire_eval_ops(harg_ops, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, hargs);
          } else {
            const auto nenv = xaire_save_result_count(env, al_sym("xaire-catch-results"), hname, nullptr);
            const auto cf = al_list(
              xaire_st_cfid(st),
              fn,
              hname,
              nenv,
              xaire_list_len(astk),
              hargs,
              xaire_st_cur_clo(st)
            );
            const auto nkstk = al_cons(cf, xaire_st_kstk(st));
            return al_values(true, std::vector<AlVal>{
              fn,
              blk,
              al_fx_add(pc, int64_t{1}),
              nenv,
              al_at_c<4>(st),
              nkstk,
              astk,
              ngen,
              dgen,
              al_at_c<9>(st),
              mem,
              al_at_c<11>(st),
              al_at_c<12>(st),
              (al_at_c<13>(st) - int64_t{1}),
              (al_at_c<14>(st) + int64_t{1}),
              mdata,
              fmap,
              chkf,
              al_at_c<18>(st),
              al_at_c<19>(st),
              al_at_c<20>(st),
              al_at_c<21>(st),
            });
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.catch.exit"))) {
        const auto kstk = xaire_st_kstk(st);
        if (al_is_null(kstk) || (!(al_nth(int64_t{0}, al_head(kstk)) == xaire_st_cfid(st)))) {
          return al_values(nullptr, al_list(
            al_sym("trap"),
            "user",
            "h.catch.exit without active catch frame in current call"
          ));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [ok2, nenv] = [&]() -> std::tuple<AlVal, AlVal> {
              if (al_is_null(dsts)) {
                return std::make_tuple(true, env);
              } else {
                return xaire_bind_dsts_loop(dsts, vals, env, facts, chkf, dgen, mem, al_at_c<1>(fn));
              }
            }();
            if (al_is_null(ok2)) {
              return al_values(nullptr, nenv);
            } else {
              return al_values(true, std::vector<AlVal>{
                fn,
                blk,
                al_fx_add(pc, int64_t{1}),
                xaire_save_result_count(
                  nenv,
                  al_sym("xaire-catch-results"),
                  al_nth(int64_t{2}, al_head(kstk)),
                  xaire_result_count_attr(al_nth(int64_t{6}, inst), args, env)
                ),
                al_at_c<4>(st),
                al_tail(kstk),
                astk,
                ngen,
                dgen,
                al_at_c<9>(st),
                mem,
                al_at_c<11>(st),
                al_at_c<12>(st),
                (al_at_c<13>(st) - int64_t{1}),
                (al_at_c<14>(st) + int64_t{1}),
                mdata,
                fmap,
                chkf,
                al_at_c<18>(st),
                al_at_c<19>(st),
                al_at_c<20>(st),
                al_at_c<21>(st),
              });
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.arena.enter"))) {
        if (xaire_task_arena_depth(astk, al_at_c<4>(st), al_at_c<12>(st)) >= int64_t{64}) {
          return al_values(nullptr, al_list(al_sym("trap"), "user", "with-arena nesting depth exceeded"));
        } else {
          const auto nastk = al_cons(al_cons(ngen, xaire_st_cfid(st)), astk);
          return al_values(true, std::vector<AlVal>{
            fn,
            blk,
            al_fx_add(pc, int64_t{1}),
            env,
            al_at_c<4>(st),
            al_at_c<5>(st),
            nastk,
            (ngen + int64_t{1}),
            dgen,
            al_at_c<9>(st),
            mem,
            al_at_c<11>(st),
            al_at_c<12>(st),
            (al_at_c<13>(st) - int64_t{1}),
            (al_at_c<14>(st) + int64_t{1}),
            mdata,
            fmap,
            chkf,
            al_at_c<18>(st),
            al_at_c<19>(st),
            al_at_c<20>(st),
            al_at_c<21>(st),
          });
        }
      } else if (al_equal(xar_case_k, al_sym("h.arena.exit"))) {
        if (al_is_null(astk) || (!(al_tail(al_head(astk)) == xaire_st_cfid(st)))) {
          return al_values(nullptr, al_list(al_sym("trap"), "user", "h.arena.exit without active arena in current frame"));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto cur_gen = al_head(al_head(astk));
            const auto rest_astk = al_tail(astk);
            const auto outer_gen = al_if(al_is_null(rest_astk), [&]() { return int64_t{0}; }, [&]() { return al_head(al_head(rest_astk)); });
            const auto evst = al_list(mem, xaire_st_hp(st), xaire_st_agen(st), xaire_st_asize(st));
            const auto [oke, eres] = xaire_evacuate_list(vals, dgen, outer_gen, evst, nullptr);
            if (al_is_null(oke)) {
              return al_values(nullptr, eres);
            } else {
              const auto evac_vals = al_head(eres);
              const auto nev = al_tail(eres);
              const auto nmem = al_nth(int64_t{0}, nev);
              const auto nhp = al_nth(int64_t{1}, nev);
              const auto nagen = al_nth(int64_t{2}, nev);
              const auto nasize = al_nth(int64_t{3}, nev);
              const auto ndgen = al_put(dgen, cur_gen, true);
              const auto count = xaire_result_count_attr(al_nth(int64_t{6}, inst), args, env);
              const auto renv = [&]() -> AlVal {
                if (al_is_pair(dsts) && al_is_pair(al_tail(dsts))) {
                  return xaire_save_result_count(
                    env,
                    al_sym("xaire-call-results"),
                    al_nth(int64_t{0}, al_head(dsts)),
                    count
                  );
                } else {
                  return env;
                }
              }();
              const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, evac_vals, renv, facts, chkf, ndgen, nmem, al_at_c<1>(fn));
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, std::vector<AlVal>{
                  fn,
                  blk,
                  al_fx_add(pc, int64_t{1}),
                  nenv,
                  al_at_c<4>(st),
                  al_at_c<5>(st),
                  rest_astk,
                  ngen,
                  ndgen,
                  nagen,
                  nmem,
                  nhp,
                  al_at_c<12>(st),
                  (al_at_c<13>(st) - int64_t{1}),
                  (al_at_c<14>(st) + int64_t{1}),
                  mdata,
                  fmap,
                  chkf,
                  al_at_c<18>(st),
                  al_at_c<19>(st),
                  nasize,
                  al_at_c<21>(st),
                });
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.fuel"))) {
        const auto [ok1, amt] = [&]() -> std::tuple<AlVal, AlVal> {
          if (al_is_null(args)) {
            return std::make_tuple(true, int64_t{1});
          } else {
            const auto [okv, fv] = xaire_eval_op(al_nth(int64_t{0}, args), env, mdata, vt);
            if (al_is_null(okv)) {
              return std::make_tuple(nullptr, fv);
            } else {
              const auto iv = xaire_unwrap_strict_int(fv);
              if (al_is_int(iv)) {
                return std::make_tuple(true, iv);
              } else {
                return std::make_tuple(nullptr, al_list(al_sym("trap"), "type", "h.fuel expects integer amount"));
              }
            }
          }
        }();
        if (al_is_null(ok1)) {
          return al_values(nullptr, amt);
        } else if (amt < int64_t{0}) {
          return al_values(nullptr, al_list(al_sym("trap"), "bounds", "h.fuel negative amount"));
        } else {
          const auto cost = al_if((amt > int64_t{0}), [&]() { return amt; }, [&]() { return int64_t{1}; });
          const auto nf = (xaire_st_fuel(st) - cost);
          if (nf < int64_t{0}) {
            return al_values(nullptr, al_list(al_sym("trap"), "fuel", "h.fuel exhausted"));
          } else {
            return al_values(true, std::vector<AlVal>{
              fn,
              blk,
              al_fx_add(pc, int64_t{1}),
              env,
              al_at_c<4>(st),
              al_at_c<5>(st),
              astk,
              ngen,
              dgen,
              al_at_c<9>(st),
              mem,
              al_at_c<11>(st),
              al_at_c<12>(st),
              nf,
              (al_at_c<14>(st) + cost),
              mdata,
              fmap,
              chkf,
              al_at_c<18>(st),
              al_at_c<19>(st),
              al_at_c<20>(st),
              al_at_c<21>(st),
            });
          }
        }
      } else {
        return al_values(nullptr, al_list(al_sym("trap"), "user", al_cat("unsupported instruction: ", op)));
      }
    }()
  );
}

/// AIR-H `h.case` dispatch and the `call`/`call.clo`/`call.ext`/`call.rt`/`h.mv.call` call family.
// local
// effects: (!io !try)
[[nodiscard]] AlVal xaire_exec_h_calls(XaaeAnyList inst, XaaeState st) {
  return xaire_with_inst_ctx(
    [&]() -> AlVal {
      const auto xar_case_k = al_head(inst);
      if (al_equal(xar_case_k, al_sym("h.case"))) {
        if (xaire_list_len(args) < int64_t{1}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "h.case expects scrutinee"));
        } else {
          const auto [ok, v0] = xaire_eval_op(al_nth(int64_t{0}, args), env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, v0);
          } else {
            const auto [okd, dv] = xaire_deref(v0, dgen);
            if (al_is_null(okd)) {
              return al_values(nullptr, dv);
            } else {
              const auto bref = xaire_match_case_arms(dv, al_tail(args), dgen);
              if (al_is_null(bref)) {
                return al_values(nullptr, al_list(al_sym("trap"), "bounds", "h.case: no matching arm and no default"));
              } else {
                return xaire_jump_to_blk(st, fn, al_nth(int64_t{1}, bref), al_nth(int64_t{2}, bref));
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("call")) || al_equal(xar_case_k, al_sym("call.u"))) {
        if ((xaire_list_len(args) < int64_t{1}) ||
          al_is_null(al_nth(int64_t{1}, al_nth(int64_t{0}, args)))) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", al_cat(op, " expects callee")));
        } else {
          const auto cname = al_nth(int64_t{1}, al_nth(int64_t{0}, args));
          const auto callee = al_get(fmap, cname);
          if (al_is_null(callee)) {
            return al_values(nullptr, al_list(al_sym("trap"), "user", al_cat("unknown function: ", cname)));
          } else {
            const auto [ok, vals] = xaire_eval_ops(al_tail(args), env, mdata, vt);
            if (al_is_null(ok)) {
              return al_values(nullptr, vals);
            } else {
              return xaire_exec_call(callee, vals, dsts, false, st);
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("call.clo"))) {
        if (xaire_list_len(args) < int64_t{1}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "call.clo expects closure"));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            return xaire_exec_clo_call(al_head(vals), al_tail(vals), dsts, false, st);
          }
        }
      } else if (al_equal(xar_case_k, al_sym("call.ext")) || al_equal(xar_case_k, al_sym("call.ext.raw"))) {
        if ((xaire_list_len(args) < int64_t{2}) ||
          (!(al_eq(al_head(al_nth(int64_t{0}, args)), al_sym("imm-sym")))) ||
          (!(al_eq(al_head(al_nth(int64_t{1}, args)), al_sym("imm-i")))) ||
          (al_nth(int64_t{1}, al_nth(int64_t{1}, args)) < int64_t{0})) {
          return al_values(nullptr, al_list(
            al_sym("trap"),
            "arity",
            al_cat(op, " expects (sym C_NAME) (i nfixed) metadata operands")
          ));
        } else {
          const auto cname = al_nth(int64_t{1}, al_nth(int64_t{0}, args));
          return al_values(nullptr, al_list(
            al_sym("trap"),
            "cap",
            al_cat(op, " not supported in alien-air-eval interpreter: ", cname)
          ));
        }
      } else if (al_equal(xar_case_k, al_sym("call.rt"))) {
        if ((xaire_list_len(args) < int64_t{1}) ||
          al_is_null(al_nth(int64_t{1}, al_nth(int64_t{0}, args)))) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "call.rt expects runtime fn"));
        } else {
          const auto rname = al_nth(int64_t{1}, al_nth(int64_t{0}, args));
          const auto cfn = al_get(fmap, al_nth(int64_t{1}, al_nth(int64_t{0}, args)));
          const auto [ok, vals] = xaire_eval_ops(al_tail(args), env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else if (!al_is_null(cfn)) {
            return xaire_exec_call(cfn, vals, dsts, false, st);
          } else if (al_equal(rname, "rt_b_funcall")) {
            if (xaire_list_len(vals) < int64_t{1}) {
              return al_values(nullptr, al_list(al_sym("trap"), "arity", "rt_b_funcall expects closure"));
            } else {
              return xaire_exec_clo_call(al_head(vals), al_tail(vals), dsts, false, st);
            }
          } else if (al_equal(rname, "rt_b_apply")) {
            if (xaire_list_len(vals) < int64_t{2}) {
              return al_values(nullptr, al_list(al_sym("trap"), "arity", "rt_b_apply expects closure and args"));
            } else {
              const auto [oka, fargs] = xaire_flatten_apply_args(al_tail(vals), dgen, mem, nullptr);
              if (al_is_null(oka)) {
                return al_values(nullptr, fargs);
              } else {
                return xaire_exec_clo_call(al_head(vals), fargs, dsts, false, st);
              }
            }
          } else if (al_equal(rname, "rt_b_write_stdout")) {
            return xaire_exec_write_stdout(vals, dsts, false, st);
          } else if (al_equal(rname, "rt_b_xa_try")) {
            return xaire_exec_xa_try(vals, dsts, false, st);
          } else if (al_equal(rname, "rt_b_map_fold")) {
            return xaire_exec_map_fold(vals, dsts, false, st);
          } else if (al_equal(rname, "rt_b_force")) {
            return xaire_exec_force(vals, dsts, false, st);
          } else if (al_equal(rname, "rt_b_vec_set") ||
            al_equal(rname, "rt_fbip_vec_set") ||
            al_equal(rname, "rt_b_put")) {
            return xaire_exec_vec_set_or_put(rname, vals, dsts, false, st);
          } else {
            const auto [okr, rvals] = xaire_call_rt(rname, vals, st);
            if (al_is_null(okr)) {
              return al_values(nullptr, rvals);
            } else {
              const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, rvals, env, facts, chkf, dgen, mem, al_at_c<1>(fn));
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.mv.call"))) {
        if (xaire_list_len(args) < int64_t{1}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "h.mv.call expects target"));
        } else {
          const auto a0 = al_nth(int64_t{0}, args);
          if (al_eq(al_head(a0), al_sym("imm-sym")) || al_eq(al_head(a0), al_sym("imm-str"))) {
            const auto cname = al_nth(int64_t{1}, a0);
            const auto callee = al_get(fmap, cname);
            if (al_is_null(callee)) {
              return al_values(nullptr, al_list(al_sym("trap"), "user", al_cat("h.mv.call unknown fn: ", cname)));
            } else {
              const auto [ok, vals] = xaire_eval_ops(al_tail(args), env, mdata, vt);
              if (al_is_null(ok)) {
                return al_values(nullptr, vals);
              } else {
                return xaire_exec_call(callee, vals, dsts, false, st);
              }
            }
          } else {
            const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
            if (al_is_null(ok)) {
              return al_values(nullptr, vals);
            } else {
              return xaire_exec_clo_call(al_head(vals), al_tail(vals), dsts, false, st);
            }
          }
        }
      } else {
        return al_values(nullptr, al_list(al_sym("trap"), "user", al_cat("unsupported instruction: ", op)));
      }
    }()
  );
}

/// AIR-L integer binary/overflow/unary ops, integer comparisons, `l.select` and width conversions.
// local
// effects: (!io !try)
[[nodiscard]] AlVal xaire_exec_l_int(XaaeAnyList inst, XaaeState st) {
  return xaire_with_inst_ctx(
    [&]() -> AlVal {
      const auto xar_case_k = al_head(inst);
      if (al_equal(xar_case_k, al_sym("l.add")) || al_equal(xar_case_k, al_sym("l.sub")) || al_equal(xar_case_k, al_sym("l.mul")) || al_equal(xar_case_k, al_sym("l.and")) || al_equal(xar_case_k, al_sym("l.or")) || al_equal(xar_case_k, al_sym("l.xor")) || al_equal(xar_case_k, al_sym("l.shl")) || al_equal(xar_case_k, al_sym("l.shr")) || al_equal(xar_case_k, al_sym("l.sar")) || al_equal(xar_case_k, al_sym("l.sdiv")) || al_equal(xar_case_k, al_sym("l.udiv")) || al_equal(xar_case_k, al_sym("l.srem")) || al_equal(xar_case_k, al_sym("l.urem")) || al_equal(xar_case_k, al_sym("l.mulh")) || al_equal(xar_case_k, al_sym("l.umulh")) || al_equal(xar_case_k, al_sym("l.rotr32"))) {
        if (xaire_list_len(args) < int64_t{2}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", al_cat(op, " expects 2 args")));
        } else {
          const auto w = al_if(al_is_pair(dsts), [&]() { return xaire_type_bits(al_nth(int64_t{1}, al_head(dsts))); }, [&]() { return int64_t{64}; });
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [ok1, ia] = xaire_req_int(al_nth(int64_t{0}, vals), op);
            if (al_is_null(ok1)) {
              return al_values(nullptr, ia);
            } else {
              const auto [ok2, ib] = xaire_req_int(al_nth(int64_t{1}, vals), op);
              if (al_is_null(ok2)) {
                return al_values(nullptr, ib);
              } else {
                const auto [ok3, res] = xaire_eval_l_int2(op, ia, ib, w);
                if (al_is_null(ok3)) {
                  return al_values(nullptr, res);
                } else {
                  const auto [ok4, nenv] = xaire_bind_dsts_loop(dsts, al_list(res), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
                  if (al_is_null(ok4)) {
                    return al_values(nullptr, nenv);
                  } else {
                    return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
                  }
                }
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("l.add.ovf")) || al_equal(xar_case_k, al_sym("l.sub.ovf")) || al_equal(xar_case_k, al_sym("l.mul.ovf")) || al_equal(xar_case_k, al_sym("l.add.c")) || al_equal(xar_case_k, al_sym("l.sub.c"))) {
        if (xaire_list_len(args) < int64_t{2}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", al_cat(op, " expects 2 args")));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [ok1, ia] = xaire_req_int(al_nth(int64_t{0}, vals), op);
            if (al_is_null(ok1)) {
              return al_values(nullptr, ia);
            } else {
              const auto [ok2, ib] = xaire_req_int(al_nth(int64_t{1}, vals), op);
              if (al_is_null(ok2)) {
                return al_values(nullptr, ib);
              } else {
                const auto [ok3, res] = xaire_eval_l_ovf(op, ia, ib);
                if (al_is_null(ok3)) {
                  return al_values(nullptr, res);
                } else {
                  const auto [ok4, nenv] = xaire_bind_dsts_loop(dsts, res, env, facts, chkf, dgen, mem, al_at_c<1>(fn));
                  if (al_is_null(ok4)) {
                    return al_values(nullptr, nenv);
                  } else {
                    return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
                  }
                }
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("l.not")) || al_equal(xar_case_k, al_sym("l.neg")) || al_equal(xar_case_k, al_sym("l.popcnt")) || al_equal(xar_case_k, al_sym("l.clz")) || al_equal(xar_case_k, al_sym("l.ctz")) || al_equal(xar_case_k, al_sym("l.bswap"))) {
        if (xaire_list_len(args) < int64_t{1}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", al_cat(op, " expects 1 arg")));
        } else {
          const auto w = al_if(al_is_pair(dsts), [&]() { return xaire_type_bits(al_nth(int64_t{1}, al_head(dsts))); }, [&]() { return int64_t{64}; });
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [ok1, a] = xaire_req_int(al_nth(int64_t{0}, vals), op);
            if (al_is_null(ok1)) {
              return al_values(nullptr, a);
            } else {
              const auto rv = [&]() -> AlVal {
                if (al_equal(op, "l.not")) {
                  return xaire_int_wrap(xaire_u64_not(a, w), w);
                } else if (al_equal(op, "l.neg")) {
                  return xaire_int_wrap((int64_t{0} - a), w);
                } else if (al_equal(op, "l.popcnt")) {
                  return xaire_popcnt(a, w);
                } else if (al_equal(op, "l.clz")) {
                  return xaire_clz64(a);
                } else if (al_equal(op, "l.ctz")) {
                  return xaire_ctz64(a);
                } else {
                  return xaire_bswap(a, w);
                }
              }();
              const auto res = xaire_mk_int_typed(
                rv,
                al_if(al_is_pair(dsts), [&]() { return al_nth(int64_t{1}, al_head(dsts)); }, [&]() { return "i64"; })
              );
              const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, al_list(res), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("l.eq")) || al_equal(xar_case_k, al_sym("l.ne")) || al_equal(xar_case_k, al_sym("l.lt")) || al_equal(xar_case_k, al_sym("l.le")) || al_equal(xar_case_k, al_sym("l.gt")) || al_equal(xar_case_k, al_sym("l.ge")) || al_equal(xar_case_k, al_sym("l.ult")) || al_equal(xar_case_k, al_sym("l.ule")) || al_equal(xar_case_k, al_sym("l.ugt")) || al_equal(xar_case_k, al_sym("l.uge"))) {
        if (xaire_list_len(args) < int64_t{2}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", al_cat(op, " expects 2 args")));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [ok1, ia] = xaire_req_int(al_nth(int64_t{0}, vals), op);
            if (al_is_null(ok1)) {
              return al_values(nullptr, ia);
            } else {
              const auto [ok2, ib] = xaire_req_int(al_nth(int64_t{1}, vals), op);
              if (al_is_null(ok2)) {
                return al_values(nullptr, ib);
              } else {
                const auto res = xaire_eval_l_cmp(op, ia, ib);
                const auto [ok3, nenv] = xaire_bind_dsts_loop(dsts, al_list(res), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
                if (al_is_null(ok3)) {
                  return al_values(nullptr, nenv);
                } else {
                  return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
                }
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("l.select"))) {
        if (xaire_list_len(args) < int64_t{3}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "l.select expects 3 args"));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto res = al_if(al_truthy(xaire_b1_true_p(al_nth(int64_t{0}, vals))), [&]() { return al_nth(int64_t{1}, vals); }, [&]() { return al_nth(int64_t{2}, vals); });
            const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, al_list(res), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
            if (al_is_null(ok2)) {
              return al_values(nullptr, nenv);
            } else {
              return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("l.zext")) || al_equal(xar_case_k, al_sym("l.sext")) || al_equal(xar_case_k, al_sym("l.trunc"))) {
        const auto dty = al_if(al_is_pair(dsts), [&]() { return al_nth(int64_t{1}, al_head(dsts)); }, [&]() { return "i64"; });
        const auto mr = xaire_extract_mty_and_rest(args, dty);
        const auto mty = al_head(mr);
        const auto rem = al_tail(mr);
        if (xaire_list_len(rem) < int64_t{1}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", al_cat(op, " expects 1 operand")));
        } else {
          const auto sty = xaire_op_val_type(al_head(rem), vt);
          const auto [ok, vals] = xaire_eval_ops(rem, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [ok1, raw] = xaire_req_int(al_nth(int64_t{0}, vals), op);
            if (al_is_null(ok1)) {
              return al_values(nullptr, raw);
            } else {
              const auto sw = xaire_type_bits(sty);
              const auto dw = xaire_type_bits(mty);
              const auto rv = [&]() -> AlVal {
                if (al_equal(op, "l.zext")) {
                  return xaire_int_wrap(xaire_uwrap(raw, sw), dw);
                } else if (al_equal(op, "l.sext")) {
                  return xaire_int_wrap(xaire_int_wrap(raw, sw), dw);
                } else {
                  return xaire_int_wrap(xaire_uwrap(raw, dw), dw);
                }
              }();
              const auto res = xaire_mk_int_typed(rv, mty);
              const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, al_list(res), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
              }
            }
          }
        }
      } else {
        return al_values(nullptr, al_list(al_sym("trap"), "user", al_cat("unsupported instruction: ", op)));
      }
    }()
  );
}

/// AIR-L `l.bitcast`, `l.val.bits` tagged-word hashing, `l.fix.word` and the float arithmetic/conversion ops.
// local
// effects: (!io !try)
[[nodiscard]] AlVal xaire_exec_l_conv(XaaeAnyList inst, XaaeState st) {
  return xaire_with_inst_ctx(
    [&]() -> AlVal {
      const auto xar_case_k = al_head(inst);
      if (al_equal(xar_case_k, al_sym("l.bitcast"))) {
        const auto dty = al_if(al_is_pair(dsts), [&]() { return al_nth(int64_t{1}, al_head(dsts)); }, [&]() { return "i64"; });
        const auto mr = xaire_extract_mty_and_rest(args, dty);
        const auto mty = al_head(mr);
        const auto rem = al_tail(mr);
        if (xaire_list_len(rem) < int64_t{1}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "l.bitcast expects 1 operand"));
        } else {
          const auto sty = xaire_op_val_type(al_head(rem), vt);
          const auto [ok, vals] = xaire_eval_ops(rem, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto v0 = al_nth(int64_t{0}, vals);
            const auto [okr, res] = [&]() -> std::tuple<AlVal, AlVal> {
              if (al_equal(mty, "f64") &&
                (al_equal(sty, "i64") || al_truthy(xaire_tag_head_p(v0, al_sym("xaire-i64"))))) {
                const auto [oki, iv] = xaire_req_int(v0, op);
                if (al_is_null(oki)) {
                  return std::make_tuple(nullptr, iv);
                } else {
                  return std::make_tuple(true, xaire_mk_f64(xaire_bits_to_f64(iv)));
                }
              } else if (al_equal(mty, "i64") &&
                (al_equal(sty, "f64") || al_truthy(xaire_tag_head_p(v0, al_sym("xaire-f64"))))) {
                const auto [okf, fv] = xaire_req_f64(v0, op);
                if (al_is_null(okf)) {
                  return std::make_tuple(nullptr, fv);
                } else {
                  return std::make_tuple(true, xaire_mk_i64(xaire_f64_to_bits(fv)));
                }
              } else if (al_equal(mty, "f32") &&
                (al_equal(sty, "i32") || al_truthy(xaire_tag_head_p(v0, al_sym("xaire-i64"))))) {
                const auto [oki, iv] = xaire_req_int(v0, op);
                if (al_is_null(oki)) {
                  return std::make_tuple(nullptr, iv);
                } else {
                  return std::make_tuple(true, xaire_mk_f64(xaire_bits32_to_f64(iv)));
                }
              } else if (al_equal(mty, "i32") &&
                (al_equal(sty, "f32") || al_truthy(xaire_tag_head_p(v0, al_sym("xaire-f64"))))) {
                const auto [okf, fv] = xaire_req_f64(v0, op);
                if (al_is_null(okf)) {
                  return std::make_tuple(nullptr, fv);
                } else {
                  return std::make_tuple(true, xaire_mk_int_typed(xaire_f64_to_bits32(fv), "i32"));
                }
              } else if (al_equal(mty, "ptr") &&
                (al_equal(sty, "i64") || al_truthy(xaire_tag_head_p(v0, al_sym("xaire-i64"))))) {
                const auto [oki, iv] = xaire_req_int(v0, op);
                if (al_is_null(oki)) {
                  return std::make_tuple(nullptr, iv);
                } else {
                  return std::make_tuple(true, xaire_mk_ptr(iv));
                }
              } else if (al_equal(mty, "i64") &&
                (al_equal(sty, "ptr") || al_truthy(xaire_tag_head_p(v0, al_sym("xaire-ptr"))))) {
                const auto [oki, iv] = xaire_req_int(v0, op);
                if (al_is_null(oki)) {
                  return std::make_tuple(nullptr, iv);
                } else {
                  return std::make_tuple(true, xaire_mk_i64(iv));
                }
              } else if (al_equal(mty, "i64") && (al_equal(sty, "val") || (!al_truthy(xaire_raw_p(v0))))) {
                const auto [okd, dv] = xaire_deref(v0, dgen);
                if (al_is_null(okd)) {
                  return std::make_tuple(nullptr, dv);
                } else {
                  return std::make_tuple(true, xaire_mk_i64(xaire_val_to_word64(dv)));
                }
              } else if (al_equal(mty, "val") &&
                (al_equal(sty, "i64") ||
                  al_truthy(xaire_tag_head_p(v0, al_sym("xaire-i64"))) ||
                  al_truthy(xaire_tag_head_p(v0, al_sym("xaire-ptr"))))) {
                const auto [oki, iv] = xaire_req_int(v0, op);
                if (al_is_null(oki)) {
                  return std::make_tuple(nullptr, iv);
                } else {
                  return std::make_tuple(true, xaire_word64_to_val(xaire_uwrap(iv, int64_t{64})));
                }
              } else {
                return std::make_tuple(true, v0);
              }
            }();
            if (al_is_null(okr)) {
              return al_values(nullptr, res);
            } else {
              const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, al_list(res), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("l.val.bits"))) {
        if (xaire_list_len(args) < int64_t{1}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "l.val.bits expects 1 operand"));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [okd, dv] = xaire_deref(al_nth(int64_t{0}, vals), dgen);
            if (al_is_null(okd)) {
              return al_values(nullptr, dv);
            } else {
              const auto w64 = [&]() -> AlVal {
                if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-href"))) ||
                  al_truthy(xaire_tag_head_p(dv, al_sym("xaire-ptr"))) ||
                  al_truthy(xaire_tag_head_p(dv, al_sym("xaire-i64"))) ||
                  al_truthy(xaire_tag_head_p(dv, al_sym("xaire-f64"))) ||
                  al_truthy(xaire_tag_head_p(dv, al_sym("xaire-b1"))) ||
                  al_is_null(dv) ||
                  al_eq(dv, true) ||
                  al_truthy(xaire_fixnum_p(dv))) {
                  return xaire_val_to_word64(dv);
                } else if (al_is_int(dv)) {
                  return ((xaire_str_hash56(al_cat("B:", al_str(dv))) * int64_t{8}) + int64_t{6});
                } else if (al_is_sym(dv)) {
                  return ((xaire_str_hash56(al_cat("S:", al_str(dv))) * int64_t{8}) + int64_t{3});
                } else if (al_is_str(dv)) {
                  return ((xaire_str_hash56(al_cat("T:", dv)) * int64_t{8}) + int64_t{2});
                } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-clo")))) {
                  return ((xaire_str_hash56(al_cat("C:", al_format_sexp(dv))) * int64_t{8}) + int64_t{4});
                } else if (al_truthy(xaire_tag_head_p(dv, al_sym("xaire-hamt-fallback")))) {
                  return int64_t{341};
                } else if (al_is_f64(dv)) {
                  return ((xaire_str_hash56(al_cat("F:", al_str(xaire_f64_to_bits(dv)))) * int64_t{8}) + int64_t{5});
                } else if (al_is_pair(dv) && (!al_truthy(xaire_raw_p(dv))) && (!al_truthy(xaire_special_val_p(dv)))) {
                  return ((xaire_str_hash56(al_cat("P:", xaire_format_val(dv))) * int64_t{8}) + int64_t{1});
                } else {
                  const auto [okt, tg] = xaire_val_tag(dv, dgen, mem);
                  if (al_truthy(okt) && al_is_int(tg) && (tg >= int64_t{1}) && (tg <= int64_t{6})) {
                    return ((xaire_str_hash56(al_cat("V:", xaire_format_val(dv))) * int64_t{8}) + tg);
                  } else {
                    return int64_t{0};
                  }
                }
              }();
              const auto [ok2, nenv] = xaire_bind_dsts_loop(
                dsts,
                al_list(xaire_mk_i64(w64)),
                env,
                facts,
                chkf,
                dgen,
                mem,
                al_at_c<1>(fn)
              );
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("l.fix.word"))) {
        if (xaire_list_len(args) < int64_t{1}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "l.fix.word expects 1 operand"));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [oki, w] = xaire_req_int(al_nth(int64_t{0}, vals), op);
            if (al_is_null(oki)) {
              return al_values(nullptr, w);
            } else {
              const auto [ok2, nenv] = xaire_bind_dsts_loop(
                dsts,
                al_list(xaire_fix_word_to_val(w)),
                env,
                facts,
                chkf,
                dgen,
                mem,
                al_at_c<1>(fn)
              );
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("l.fadd")) || al_equal(xar_case_k, al_sym("l.fsub")) || al_equal(xar_case_k, al_sym("l.fmul")) || al_equal(xar_case_k, al_sym("l.fdiv")) || al_equal(xar_case_k, al_sym("l.fsqrt")) || al_equal(xar_case_k, al_sym("l.ffloor")) || al_equal(xar_case_k, al_sym("l.fceil")) || al_equal(xar_case_k, al_sym("l.ftrunc")) || al_equal(xar_case_k, al_sym("l.fma")) || al_equal(xar_case_k, al_sym("l.fmsub")) || al_equal(xar_case_k, al_sym("l.fmin")) || al_equal(xar_case_k, al_sym("l.fmax")) || al_equal(xar_case_k, al_sym("l.cvt.i64.f64")) || al_equal(xar_case_k, al_sym("l.cvt.f64.i64")) || al_equal(xar_case_k, al_sym("l.cvt.f32.f64")) || al_equal(xar_case_k, al_sym("l.cvt.f64.f32")) || al_equal(xar_case_k, al_sym("l.f16.widen")) || al_equal(xar_case_k, al_sym("l.f16.narrow"))) {
        const auto d0ty = al_if(al_is_pair(dsts), [&]() { return al_nth(int64_t{1}, al_head(dsts)); }, [&]() { return "f64"; });
        const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
        if (al_is_null(ok)) {
          return al_values(nullptr, vals);
        } else {
          const auto [ok3, res] = xaire_eval_l_float(op, vals, d0ty);
          if (al_is_null(ok3)) {
            return al_values(nullptr, res);
          } else {
            const auto [ok4, nenv] = xaire_bind_dsts_loop(dsts, al_list(res), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
            if (al_is_null(ok4)) {
              return al_values(nullptr, nenv);
            } else {
              return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
            }
          }
        }
      } else {
        return al_values(nullptr, al_list(al_sym("trap"), "user", al_cat("unsupported instruction: ", op)));
      }
    }()
  );
}

/// AIR-L float compare, cycle counter, closure self, CPU feature probe and raw pointer/word conversions.
// local
// effects: (!io !try)
[[nodiscard]] AlVal xaire_exec_l_word(XaaeAnyList inst, XaaeState st) {
  return xaire_with_inst_ctx(
    [&]() -> AlVal {
      const auto xar_case_k = al_head(inst);
      if (al_equal(xar_case_k, al_sym("l.fcmp"))) {
        const auto has_p = (al_is_pair(args) && al_eq(al_head(al_head(args)), al_sym("imm-sym")));
        const auto pred = al_if(al_truthy(has_p), [&]() { return al_nth(int64_t{1}, al_head(args)); }, [&]() { return "eq"; });
        const auto rem = al_if(al_truthy(has_p), [&]() { return al_tail(args); }, [&]() { return args; });
        if (xaire_list_len(rem) < int64_t{2}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "l.fcmp expects 2 float args"));
        } else {
          const auto [ok, vals] = xaire_eval_ops(rem, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [ok1, fa] = xaire_req_f64(al_nth(int64_t{0}, vals), op);
            if (al_is_null(ok1)) {
              return al_values(nullptr, fa);
            } else {
              const auto [ok2, fb] = xaire_req_f64(al_nth(int64_t{1}, vals), op);
              if (al_is_null(ok2)) {
                return al_values(nullptr, fb);
              } else {
                const auto res = xaire_mk_b1(xaire_fcmp(pred, fa, fb));
                const auto [ok3, nenv] = xaire_bind_dsts_loop(dsts, al_list(res), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
                if (al_is_null(ok3)) {
                  return al_values(nullptr, nenv);
                } else {
                  return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
                }
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("l.cycles"))) {
        const auto [ok2, nenv] = xaire_bind_dsts_loop(
          dsts,
          al_list(xaire_mk_i64(xaire_st_cyc(st))),
          env,
          facts,
          chkf,
          dgen,
          mem,
          al_at_c<1>(fn)
        );
        if (al_is_null(ok2)) {
          return al_values(nullptr, nenv);
        } else {
          return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
        }
      } else if (al_equal(xar_case_k, al_sym("l.clo.self"))) {
        const auto cclo = xaire_st_cur_clo(st);
        if (al_is_null(cclo)) {
          return al_values(nullptr, al_list(al_sym("trap"), "type", "l.clo.self called outside closure invocation"));
        } else {
          const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, al_list(cclo), env, facts, chkf, dgen, mem, al_at_c<1>(fn));
          if (al_is_null(ok2)) {
            return al_values(nullptr, nenv);
          } else {
            return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
          }
        }
      } else if (al_equal(xar_case_k, al_sym("l.cpu.has"))) {
        if ((xaire_list_len(args) < int64_t{1}) ||
          al_is_null(al_nth(int64_t{1}, al_nth(int64_t{0}, args)))) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "l.cpu.has expects feature name"));
        } else {
          const auto feat = al_nth(int64_t{1}, al_nth(int64_t{0}, args));
          const auto [ok2, nenv] = xaire_bind_dsts_loop(
            dsts,
            al_list(xaire_mk_b1(xaire_cpu_has_p(feat))),
            env,
            facts,
            chkf,
            dgen,
            mem,
            al_at_c<1>(fn)
          );
          if (al_is_null(ok2)) {
            return al_values(nullptr, nenv);
          } else {
            return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
          }
        }
      } else if (al_equal(xar_case_k, al_sym("l.ptr.to.i64"))) {
        if (xaire_list_len(args) < int64_t{1}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "l.ptr.to.i64 expects 1 operand"));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [oki, iv] = xaire_req_int(al_nth(int64_t{0}, vals), op);
            if (al_is_null(oki)) {
              return al_values(nullptr, iv);
            } else {
              const auto [ok2, nenv] = xaire_bind_dsts_loop(
                dsts,
                al_list(xaire_mk_i64(iv)),
                env,
                facts,
                chkf,
                dgen,
                mem,
                al_at_c<1>(fn)
              );
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("l.i64.to.ptr"))) {
        if (xaire_list_len(args) < int64_t{1}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "l.i64.to.ptr expects 1 operand"));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [oki, iv] = xaire_req_int(al_nth(int64_t{0}, vals), op);
            if (al_is_null(oki)) {
              return al_values(nullptr, iv);
            } else {
              const auto [ok2, nenv] = xaire_bind_dsts_loop(
                dsts,
                al_list(xaire_mk_ptr(iv)),
                env,
                facts,
                chkf,
                dgen,
                mem,
                al_at_c<1>(fn)
              );
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("l.ptr.add"))) {
        if (xaire_list_len(args) < int64_t{2}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "l.ptr.add expects 2 operands"));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [okb, b] = xaire_req_int(al_nth(int64_t{0}, vals), op);
            if (al_is_null(okb)) {
              return al_values(nullptr, b);
            } else {
              const auto [oko, off] = xaire_req_int(al_nth(int64_t{1}, vals), op);
              if (al_is_null(oko)) {
                return al_values(nullptr, off);
              } else {
                const auto [ok2, nenv] = xaire_bind_dsts_loop(
                  dsts,
                  al_list(xaire_mk_ptr((b + off))),
                  env,
                  facts,
                  chkf,
                  dgen,
                  mem,
                  al_at_c<1>(fn)
                );
                if (al_is_null(ok2)) {
                  return al_values(nullptr, nenv);
                } else {
                  return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
                }
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("l.val.from.i64"))) {
        if (xaire_list_len(args) < int64_t{1}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "l.val.from.i64 expects 1 operand"));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [oki, w] = xaire_req_int(al_nth(int64_t{0}, vals), op);
            if (al_is_null(oki)) {
              return al_values(nullptr, w);
            } else {
              const auto [ok2, nenv] = xaire_bind_dsts_loop(
                dsts,
                al_list(xaire_word64_to_val(xaire_uwrap(w, int64_t{64}))),
                env,
                facts,
                chkf,
                dgen,
                mem,
                al_at_c<1>(fn)
              );
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
              }
            }
          }
        }
      } else {
        return al_values(nullptr, al_list(al_sym("trap"), "user", al_cat("unsupported instruction: ", op)));
      }
    }()
  );
}

/// AIR-L heap pointer/limit and frame pointer access, symbol addresses, `l.alloca`, icache flush,
/// fences and the trapping `l.sys`.
// local
// effects: (!io !try)
[[nodiscard]] AlVal xaire_exec_l_rt(XaaeAnyList inst, XaaeState st) {
  return xaire_with_inst_ctx(
    [&]() -> AlVal {
      const auto xar_case_k = al_head(inst);
      if (al_equal(xar_case_k, al_sym("l.hp.get"))) {
        const auto [ok2, nenv] = xaire_bind_dsts_loop(
          dsts,
          al_list(xaire_mk_i64(xaire_st_hp(st))),
          env,
          facts,
          chkf,
          dgen,
          mem,
          al_at_c<1>(fn)
        );
        if (al_is_null(ok2)) {
          return al_values(nullptr, nenv);
        } else {
          return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
        }
      } else if (al_equal(xar_case_k, al_sym("l.hp.set"))) {
        if (xaire_list_len(args) < int64_t{1}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "l.hp.set expects 1 operand"));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [oki, nhp] = xaire_req_int(al_nth(int64_t{0}, vals), op);
            if (al_is_null(oki)) {
              return al_values(nullptr, nhp);
            } else {
              return al_values(true, xaire_st_with_mem(
                st,
                al_fx_add(pc, int64_t{1}),
                env,
                xaire_st_agen(st),
                mem,
                xaire_uwrap(nhp, int64_t{64}),
                xaire_st_tc(st),
                int64_t{1},
                xaire_st_asize(st)
              ));
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("l.hl.get"))) {
        const auto tc = xaire_st_tc(st);
        const auto hl0 = al_get(tc, int64_t{-1});
        const auto hl = [&]() -> AlVal {
          if (al_is_int(hl0)) {
            return hl0;
          } else {
            const auto ne = al_get(tc, int64_t{24});
            if (al_is_int(ne)) {
              return ne;
            } else {
              return int64_t{268500992};
            }
          }
        }();
        const auto [ok2, nenv] = xaire_bind_dsts_loop(
          dsts,
          al_list(xaire_mk_i64(hl)),
          env,
          facts,
          chkf,
          dgen,
          mem,
          al_at_c<1>(fn)
        );
        if (al_is_null(ok2)) {
          return al_values(nullptr, nenv);
        } else {
          return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
        }
      } else if (al_equal(xar_case_k, al_sym("l.hl.set"))) {
        if (xaire_list_len(args) < int64_t{1}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "l.hl.set expects 1 operand"));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [oki, nhl] = xaire_req_int(al_nth(int64_t{0}, vals), op);
            if (al_is_null(oki)) {
              return al_values(nullptr, nhl);
            } else {
              const auto ntc = al_put(xaire_st_tc(st), int64_t{-1}, xaire_uwrap(nhl, int64_t{64}));
              return al_values(true, xaire_st_with_mem(
                st,
                al_fx_add(pc, int64_t{1}),
                env,
                xaire_st_agen(st),
                mem,
                xaire_st_hp(st),
                ntc,
                int64_t{1},
                xaire_st_asize(st)
              ));
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("l.fp.get"))) {
        const auto fp = (int64_t{140737488355328LL} - ((int64_t{1} + xaire_st_cfid(st)) * int64_t{64}));
        const auto [ok2, nenv] = xaire_bind_dsts_loop(
          dsts,
          al_list(xaire_mk_i64(fp)),
          env,
          facts,
          chkf,
          dgen,
          mem,
          al_at_c<1>(fn)
        );
        if (al_is_null(ok2)) {
          return al_values(nullptr, nenv);
        } else {
          return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
        }
      } else if (al_equal(xar_case_k, al_sym("l.sym.addr"))) {
        if ((xaire_list_len(args) < int64_t{1}) ||
          (!(al_eq(al_head(al_nth(int64_t{0}, args)), al_sym("imm-sym")))) ||
          (!(al_is_str(al_nth(int64_t{1}, al_nth(int64_t{0}, args)))))) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "l.sym.addr expects (sym LABEL)"));
        } else {
          const auto sname = al_nth(int64_t{1}, al_nth(int64_t{0}, args));
          const auto addr = (int64_t{4194304} + (xaire_str_hash56(al_cat("SYM:", sname)) * int64_t{8}));
          const auto [ok2, nenv] = xaire_bind_dsts_loop(
            dsts,
            al_list(xaire_mk_i64(addr)),
            env,
            facts,
            chkf,
            dgen,
            mem,
            al_at_c<1>(fn)
          );
          if (al_is_null(ok2)) {
            return al_values(nullptr, nenv);
          } else {
            return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), nenv));
          }
        }
      } else if (al_equal(xar_case_k, al_sym("l.alloca"))) {
        if (xaire_list_len(args) < int64_t{1}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "l.alloca expects 1 operand"));
        } else {
          const auto a0 = al_nth(int64_t{0}, args);
          if (!(al_eq(al_head(a0), al_sym("imm-i")))) {
            return al_values(nullptr, al_list(al_sym("trap"), "type", "l.alloca expects immediate integer size"));
          } else {
            const auto sz = al_nth(int64_t{1}, a0);
            if ((!al_is_int(sz)) || al_is_f64(sz) || (sz < int64_t{1}) || (sz > int64_t{65536})) {
              return al_values(nullptr, al_list(al_sym("trap"), "bounds", "l.alloca size must be in 1..65536"));
            } else if ((xaire_st_fuel(st) - int64_t{1}) < int64_t{0}) {
              return al_values(nullptr, al_list(al_sym("trap"), "fuel", "l.alloca fuel limit exhausted"));
            } else {
              const auto asz = (al_div((sz + int64_t{15}), int64_t{16}) * int64_t{16});
              const auto tc = xaire_st_tc(st);
              const auto base = al_map_get_or(tc, int64_t{-2}, int64_t{536870912});
              const auto nsp = (base + asz);
              const auto m1 = xaire_zero_mem_loop(mem, base, int64_t{0}, asz);
              const auto ntc = al_put(tc, int64_t{-2}, nsp);
              const auto res = xaire_mk_ptr(base);
              const auto [ok2, nenv] = xaire_bind_dsts_loop(dsts, al_list(res), env, facts, chkf, dgen, m1, al_at_c<1>(fn));
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, xaire_st_with_mem(
                  st,
                  al_fx_add(pc, int64_t{1}),
                  nenv,
                  xaire_st_agen(st),
                  m1,
                  xaire_st_hp(st),
                  ntc,
                  int64_t{1},
                  xaire_st_asize(st)
                ));
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("l.icache.flush"))) {
        if (xaire_list_len(args) < int64_t{2}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "l.icache.flush expects 2 operands"));
        } else {
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            const auto [ok0, _b] = xaire_req_int(al_nth(int64_t{0}, vals), op);
            if (al_is_null(ok0)) {
              return al_values(nullptr, _b);
            } else {
              const auto [ok1, _l] = xaire_req_int(al_nth(int64_t{1}, vals), op);
              if (al_is_null(ok1)) {
                return al_values(nullptr, _l);
              } else {
                return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), env));
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("l.fence")) || al_equal(xar_case_k, al_sym("l.spin-hint"))) {
        return al_values(true, xaire_st_with_pc(st, fn, blk, al_fx_add(pc, int64_t{1}), env));
      } else if (al_equal(xar_case_k, al_sym("l.sys"))) {
        const auto sname = al_if((al_is_pair(args) && al_is_str(al_nth(int64_t{1}, al_nth(int64_t{0}, args)))), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{0}, args)); }, [&]() { return ""; });
        return al_values(nullptr, al_list(
          al_sym("trap"),
          "cap",
          al_cat("l.sys syscall not permitted in interpreter: ", sname)
        ));
      } else {
        return al_values(nullptr, al_list(al_sym("trap"), "user", al_cat("unsupported instruction: ", op)));
      }
    }()
  );
}

/// Main instruction dispatcher: routes one AIR-H or AIR-L non-terminator instruction to its opcode-group
/// handler, returning updated state or a trap (unknown opcodes trap as `user`).
// local
// effects: (!io !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_exec_inst(XaaeAnyList inst, XaaeState st) {
  const auto xar_case_k = al_head(inst);
  if (al_equal(xar_case_k, al_sym("h.const")) || al_equal(xar_case_k, al_sym("h.null?")) || al_equal(xar_case_k, al_sym("h.is")) || al_equal(xar_case_k, al_sym("h.check")) || al_equal(xar_case_k, al_sym("h.refine"))) {
    return xaire_exec_h_pred(inst, st);
  } else if (al_equal(xar_case_k, al_sym("h.add")) || al_equal(xar_case_k, al_sym("h.sub")) || al_equal(xar_case_k, al_sym("h.mul")) || al_equal(xar_case_k, al_sym("h.div")) || al_equal(xar_case_k, al_sym("h.mod")) || al_equal(xar_case_k, al_sym("h.fx.add")) || al_equal(xar_case_k, al_sym("h.fx.sub")) || al_equal(xar_case_k, al_sym("h.fx.mul")) || al_equal(xar_case_k, al_sym("h.fx.div")) || al_equal(xar_case_k, al_sym("h.fx.mod")) || al_equal(xar_case_k, al_sym("h.fx.and")) || al_equal(xar_case_k, al_sym("h.fx.or")) || al_equal(xar_case_k, al_sym("h.fx.xor")) || al_equal(xar_case_k, al_sym("h.fx.shl")) || al_equal(xar_case_k, al_sym("h.fx.shr")) || al_equal(xar_case_k, al_sym("h.lt")) || al_equal(xar_case_k, al_sym("h.le")) || al_equal(xar_case_k, al_sym("h.gt")) || al_equal(xar_case_k, al_sym("h.ge")) || al_equal(xar_case_k, al_sym("h.num.eq")) || al_equal(xar_case_k, al_sym("h.fx.eq")) || al_equal(xar_case_k, al_sym("h.fx.lt")) || al_equal(xar_case_k, al_sym("h.fx.le")) || al_equal(xar_case_k, al_sym("h.fx.gt")) || al_equal(xar_case_k, al_sym("h.fx.ge")) || al_equal(xar_case_k, al_sym("h.eq")) || al_equal(xar_case_k, al_sym("h.ne")) || al_equal(xar_case_k, al_sym("h.equal")) || al_equal(xar_case_k, al_sym("h.f64.box")) || al_equal(xar_case_k, al_sym("h.f64.unbox")) || al_equal(xar_case_k, al_sym("h.cons")) || al_equal(xar_case_k, al_sym("h.car")) || al_equal(xar_case_k, al_sym("h.cdr"))) {
    return xaire_exec_h_arith(inst, st);
  } else if (al_equal(xar_case_k, al_sym("h.vec.new")) || al_equal(xar_case_k, al_sym("h.vec.len")) || al_equal(xar_case_k, al_sym("h.vec.ref"))) {
    return xaire_exec_h_vec(inst, st);
  } else if (al_equal(xar_case_k, al_sym("h.vec.set")) || al_equal(xar_case_k, al_sym("h.vec.set.reuse")) || al_equal(xar_case_k, al_sym("h.str.len")) || al_equal(xar_case_k, al_sym("h.str.byte")) || al_equal(xar_case_k, al_sym("h.str.cat"))) {
    return xaire_exec_h_vec_set_str(inst, st);
  } else if (al_equal(xar_case_k, al_sym("h.map.get")) || al_equal(xar_case_k, al_sym("h.map.put")) || al_equal(xar_case_k, al_sym("h.map.put.reuse")) || al_equal(xar_case_k, al_sym("h.rev.reuse")) || al_equal(xar_case_k, al_sym("h.struct.new")) || al_equal(xar_case_k, al_sym("h.struct.get")) || al_equal(xar_case_k, al_sym("h.clo.new"))) {
    return xaire_exec_h_map_struct(inst, st);
  } else if (al_equal(xar_case_k, al_sym("h.catch.enter")) || al_equal(xar_case_k, al_sym("h.catch.exit")) || al_equal(xar_case_k, al_sym("h.arena.enter")) || al_equal(xar_case_k, al_sym("h.arena.exit")) || al_equal(xar_case_k, al_sym("h.fuel"))) {
    return xaire_exec_h_region(inst, st);
  } else if (al_equal(xar_case_k, al_sym("h.case")) || al_equal(xar_case_k, al_sym("call")) || al_equal(xar_case_k, al_sym("call.u")) || al_equal(xar_case_k, al_sym("call.clo")) || al_equal(xar_case_k, al_sym("call.ext")) || al_equal(xar_case_k, al_sym("call.ext.raw")) || al_equal(xar_case_k, al_sym("call.rt")) || al_equal(xar_case_k, al_sym("h.mv.call"))) {
    return xaire_exec_h_calls(inst, st);
  } else if (al_equal(xar_case_k, al_sym("l.add")) || al_equal(xar_case_k, al_sym("l.sub")) || al_equal(xar_case_k, al_sym("l.mul")) || al_equal(xar_case_k, al_sym("l.and")) || al_equal(xar_case_k, al_sym("l.or")) || al_equal(xar_case_k, al_sym("l.xor")) || al_equal(xar_case_k, al_sym("l.shl")) || al_equal(xar_case_k, al_sym("l.shr")) || al_equal(xar_case_k, al_sym("l.sar")) || al_equal(xar_case_k, al_sym("l.sdiv")) || al_equal(xar_case_k, al_sym("l.udiv")) || al_equal(xar_case_k, al_sym("l.srem")) || al_equal(xar_case_k, al_sym("l.urem")) || al_equal(xar_case_k, al_sym("l.mulh")) || al_equal(xar_case_k, al_sym("l.umulh")) || al_equal(xar_case_k, al_sym("l.rotr32")) || al_equal(xar_case_k, al_sym("l.add.ovf")) || al_equal(xar_case_k, al_sym("l.sub.ovf")) || al_equal(xar_case_k, al_sym("l.mul.ovf")) || al_equal(xar_case_k, al_sym("l.add.c")) || al_equal(xar_case_k, al_sym("l.sub.c")) || al_equal(xar_case_k, al_sym("l.not")) || al_equal(xar_case_k, al_sym("l.neg")) || al_equal(xar_case_k, al_sym("l.popcnt")) || al_equal(xar_case_k, al_sym("l.clz")) || al_equal(xar_case_k, al_sym("l.ctz")) || al_equal(xar_case_k, al_sym("l.bswap")) || al_equal(xar_case_k, al_sym("l.eq")) || al_equal(xar_case_k, al_sym("l.ne")) || al_equal(xar_case_k, al_sym("l.lt")) || al_equal(xar_case_k, al_sym("l.le")) || al_equal(xar_case_k, al_sym("l.gt")) || al_equal(xar_case_k, al_sym("l.ge")) || al_equal(xar_case_k, al_sym("l.ult")) || al_equal(xar_case_k, al_sym("l.ule")) || al_equal(xar_case_k, al_sym("l.ugt")) || al_equal(xar_case_k, al_sym("l.uge")) || al_equal(xar_case_k, al_sym("l.select")) || al_equal(xar_case_k, al_sym("l.zext")) || al_equal(xar_case_k, al_sym("l.sext")) || al_equal(xar_case_k, al_sym("l.trunc"))) {
    return xaire_exec_l_int(inst, st);
  } else if (al_equal(xar_case_k, al_sym("l.bitcast")) || al_equal(xar_case_k, al_sym("l.val.bits")) || al_equal(xar_case_k, al_sym("l.fix.word")) || al_equal(xar_case_k, al_sym("l.fadd")) || al_equal(xar_case_k, al_sym("l.fsub")) || al_equal(xar_case_k, al_sym("l.fmul")) || al_equal(xar_case_k, al_sym("l.fdiv")) || al_equal(xar_case_k, al_sym("l.fsqrt")) || al_equal(xar_case_k, al_sym("l.ffloor")) || al_equal(xar_case_k, al_sym("l.fceil")) || al_equal(xar_case_k, al_sym("l.ftrunc")) || al_equal(xar_case_k, al_sym("l.fma")) || al_equal(xar_case_k, al_sym("l.fmsub")) || al_equal(xar_case_k, al_sym("l.fmin")) || al_equal(xar_case_k, al_sym("l.fmax")) || al_equal(xar_case_k, al_sym("l.cvt.i64.f64")) || al_equal(xar_case_k, al_sym("l.cvt.f64.i64")) || al_equal(xar_case_k, al_sym("l.cvt.f32.f64")) || al_equal(xar_case_k, al_sym("l.cvt.f64.f32")) || al_equal(xar_case_k, al_sym("l.f16.widen")) || al_equal(xar_case_k, al_sym("l.f16.narrow"))) {
    return xaire_exec_l_conv(inst, st);
  } else if (al_equal(xar_case_k, al_sym("l.fcmp")) || al_equal(xar_case_k, al_sym("l.cycles")) || al_equal(xar_case_k, al_sym("l.clo.self")) || al_equal(xar_case_k, al_sym("l.cpu.has")) || al_equal(xar_case_k, al_sym("l.ptr.to.i64")) || al_equal(xar_case_k, al_sym("l.i64.to.ptr")) || al_equal(xar_case_k, al_sym("l.ptr.add")) || al_equal(xar_case_k, al_sym("l.val.from.i64"))) {
    return xaire_exec_l_word(inst, st);
  } else if (al_equal(xar_case_k, al_sym("l.hp.get")) || al_equal(xar_case_k, al_sym("l.hp.set")) || al_equal(xar_case_k, al_sym("l.hl.get")) || al_equal(xar_case_k, al_sym("l.hl.set")) || al_equal(xar_case_k, al_sym("l.fp.get")) || al_equal(xar_case_k, al_sym("l.sym.addr")) || al_equal(xar_case_k, al_sym("l.alloca")) || al_equal(xar_case_k, al_sym("l.icache.flush")) || al_equal(xar_case_k, al_sym("l.fence")) || al_equal(xar_case_k, al_sym("l.spin-hint")) || al_equal(xar_case_k, al_sym("l.sys"))) {
    return xaire_exec_l_rt(inst, st);
  } else if (al_equal(xar_case_k, al_sym("l.alloc")) || al_equal(xar_case_k, al_sym("l.alloc.fill")) || al_equal(xar_case_k, al_sym("l.tag")) || al_equal(xar_case_k, al_sym("l.addr")) || al_equal(xar_case_k, al_sym("l.load")) || al_equal(xar_case_k, al_sym("l.load.imm")) || al_equal(xar_case_k, al_sym("l.load.vol")) || al_equal(xar_case_k, al_sym("l.store")) || al_equal(xar_case_k, al_sym("l.store.vol")) || al_equal(xar_case_k, al_sym("l.loadx")) || al_equal(xar_case_k, al_sym("l.storex")) || al_equal(xar_case_k, al_sym("l.store.wb")) || al_equal(xar_case_k, al_sym("l.memcpy")) || al_equal(xar_case_k, al_sym("l.memset")) || al_equal(xar_case_k, al_sym("l.tc.load")) || al_equal(xar_case_k, al_sym("l.tc.store")) || al_equal(xar_case_k, al_sym("l.load.acq")) || al_equal(xar_case_k, al_sym("l.load.sc")) || al_equal(xar_case_k, al_sym("l.store.rel")) || al_equal(xar_case_k, al_sym("l.store.sc")) || al_equal(xar_case_k, al_sym("l.cas")) || al_equal(xar_case_k, al_sym("l.xchg")) || al_equal(xar_case_k, al_sym("l.xadd"))) {
    return xaire_eval_l_mem(inst, st);
  } else if (al_equal(xar_case_k, al_sym("v.load")) || al_equal(xar_case_k, al_sym("v.store")) || al_equal(xar_case_k, al_sym("v.add")) || al_equal(xar_case_k, al_sym("v.sub")) || al_equal(xar_case_k, al_sym("v.mul")) || al_equal(xar_case_k, al_sym("v.div")) || al_equal(xar_case_k, al_sym("v.sqrt")) || al_equal(xar_case_k, al_sym("v.min")) || al_equal(xar_case_k, al_sym("v.max")) || al_equal(xar_case_k, al_sym("v.fma")) || al_equal(xar_case_k, al_sym("v.sdot")) || al_equal(xar_case_k, al_sym("v.f16.widen")) || al_equal(xar_case_k, al_sym("v.f16.narrow")) || al_equal(xar_case_k, al_sym("v.broadcast")) || al_equal(xar_case_k, al_sym("v.cmpeq")) || al_equal(xar_case_k, al_sym("v.cmpgt")) || al_equal(xar_case_k, al_sym("v.movemask")) || al_equal(xar_case_k, al_sym("v.reduce")) || al_equal(xar_case_k, al_sym("v.or")) || al_equal(xar_case_k, al_sym("v.and")) || al_equal(xar_case_k, al_sym("v.xor")) || al_equal(xar_case_k, al_sym("v.widen")) || al_equal(xar_case_k, al_sym("v.extract")) || al_equal(xar_case_k, al_sym("v.zeroupper"))) {
    return xaire_eval_simd(inst, st);
  } else {
    return std::make_tuple(nullptr, al_list(
      al_sym("trap"),
      "user",
      al_cat("unsupported instruction: ", al_nth(int64_t{2}, inst))
    ));
  }
}

/// Truncates excess multi-value results or pads missing slots with `nil` to match an exact target arity.
[[nodiscard]] XaaeAnyList xaire_fit_mv_vals(XaaeAnyList xs, int64_t n, XaaeAnyList acc) {
  if (n <= int64_t{0}) {
    return al_reverse(acc);
  } else if (al_is_null(xs)) {
    return xaire_fit_mv_vals(nullptr, (n - int64_t{1}), al_cons(nullptr, acc));
  } else {
    return xaire_fit_mv_vals(al_tail(xs), (n - int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Pops any arenas owned by a returning call frame and marks their generations dead in `dead-gens`.
[[nodiscard]] std::pair<XaaeArenaStack, XaaeGenSet> xaire_drop_arenas_for_frame(XaaeArenaStack astk, XaaeGenSet dgen, int64_t cfid) {
  if (al_is_pair(astk) && (al_tail(al_head(astk)) == cfid)) {
    return xaire_drop_arenas_for_frame(
      al_tail(astk),
      al_put(dgen, al_head(al_head(astk)), true),
      cfid
    );
  } else {
    return std::pair<XaaeArenaStack, XaaeGenSet>{astk, dgen};
  }
}

/// Resolves a `catch-result-count` attribute (literal count, prior `call`, `handler`, or `join`) for exact MV propagation.
[[nodiscard]] AlVal xaire_result_count_attr(XaaeAnyList attrs, XaaeAnyList args, XaaeEnvMap env) {
  if (al_is_null(attrs)) {
    return nullptr;
  } else {
    const auto a = al_head(attrs);
    if (al_equal(al_head(a), "catch-result-count")) {
      const auto v = al_nth(int64_t{1}, a);
      if (al_is_int(v) && (!al_is_f64(v)) && (v >= int64_t{0}) && (v <= int64_t{8})) {
        return v;
      } else if (al_equal(v, "call") && al_is_pair(args) && al_eq(al_head(al_head(args)), al_sym("var"))) {
        return xaire_read_result_count(
          env,
          al_sym("xaire-call-results"),
          al_nth(int64_t{1}, al_head(args))
        );
      } else if (al_is_pair(v) && al_is_pair(al_tail(v)) && al_is_str(al_nth(int64_t{1}, v))) {
        if (al_equal(al_head(v), "handler")) {
          return xaire_read_result_count(env, al_sym("xaire-catch-results"), al_nth(int64_t{1}, v));
        } else if (al_equal(al_head(v), "join")) {
          return xaire_read_result_count(env, al_sym("xaire-join-results"), al_nth(int64_t{1}, v));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else {
      return xaire_result_count_attr(al_tail(attrs), args, env);
    }
  }
}

/// Slices a returned value list down to the dynamic result count when fewer values were produced than static slots.
[[nodiscard]] XaaeAnyList xaire_take_result_count(XaaeAnyList vals, AlVal count) {
  const auto n = xaire_list_len(vals);
  if (al_is_null(count) || (count >= n)) {
    return vals;
  } else {
    return xaire_fit_mv_vals(vals, count, nullptr);
  }
}

/// Reads a `catch-result-handler` attribute on `ret` to forward the dynamic MV count delivered to that catch handler.
[[nodiscard]] AlVal xaire_ret_result_count(XaaeAnyList attrs, XaaeEnvMap env) {
  if (al_is_null(attrs)) {
    return nullptr;
  } else {
    const auto a = al_head(attrs);
    if (al_equal(al_head(a), "catch-result-handler")) {
      const auto handler = al_nth(int64_t{1}, a);
      if (al_is_str(handler)) {
        return xaire_read_result_count(env, al_sym("xaire-catch-results"), handler);
      } else {
        return nullptr;
      }
    } else {
      return xaire_ret_result_count(al_tail(attrs), env);
    }
  }
}

/// Binds the terminator operands and interpreter state fields shared by `xaire-exec-term` and
/// its extracted terminator handlers (expects `term` and `st` in scope).
// macro
[[nodiscard]] AlVal xaire_with_term_ctx(const std::vector<AlVal>& body) {
  return al_quasiquote(sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("op"), sexp(al_sym("nth"), int64_t{1}, al_sym("term"))),
      sexp(al_sym("args"), sexp(al_sym("nth"), int64_t{2}, al_sym("term"))),
      sexp(al_sym("fn"), sexp(al_sym("xaire-st-fn"), al_sym("st"))),
      sexp(al_sym("env"), sexp(al_sym("xaire-st-env"), al_sym("st"))),
      sexp(al_sym("vt"), sexp(al_sym("at"), al_sym("fn"), int64_t{6})),
      sexp(al_sym("dgen"), sexp(al_sym("xaire-st-dgen"), al_sym("st"))),
      sexp(al_sym("mem"), sexp(al_sym("xaire-st-mem"), al_sym("st"))),
      sexp(al_sym("chkf"), sexp(al_sym("xaire-st-chkf"), al_sym("st"))),
      sexp(al_sym("mdata"), sexp(al_sym("xaire-st-data"), al_sym("st"))),
      sexp(al_sym("fmap"), sexp(al_sym("xaire-st-fmap"), al_sym("st")))
    ),
    al_unquote_splice(body)
  ));
}

/// `ret` terminator: forwards dynamic MV counts, applies frame return guards and resumes the
/// caller frame (dropping its catches and arenas) or finishes the program.
// local
// effects: (!io !try)
[[nodiscard]] AlVal xaire_term_ret(XaaeAnyList term, XaaeState st) {
  return xaire_with_term_ctx(
    [&]() -> AlVal {
      const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
      if (al_is_null(ok)) {
        return al_values(nullptr, vals);
      } else {
        const auto attrs = al_nth(int64_t{3}, term);
        const auto count = al_or(
          xaire_result_count_attr(attrs, args, env),
          [&]() -> AlVal {
            return xaire_ret_result_count(attrs, env);
          }
        );
        const auto rvals = xaire_take_result_count(vals, count);
        const auto cstk = xaire_st_cstk(st);
        if (al_is_null(cstk)) {
          return al_values(nullptr, al_cons(al_sym("done"), xaire_reify_mem_list(rvals, mem, dgen, nullptr)));
        } else {
          const auto fr = al_head(cstk);
          const auto rgs = al_nth(int64_t{8}, fr);
          if (al_eq(al_head(fr), al_sym("try-frame")) || al_eq(al_head(fr), al_sym("fold-frame"))) {
            return xaire_return_rvals(rvals, nullptr, true, st);
          } else {
            const auto [okrg, rvals1] = xaire_apply_frame_rgs(rgs, rvals, dgen, mem);
            if (al_is_null(okrg)) {
              return al_values(nullptr, rvals1);
            } else if (al_eq(al_head(fr), al_sym("root-rg"))) {
              return al_values(nullptr, al_cons(al_sym("done"), xaire_reify_mem_list(rvals1, mem, dgen, nullptr)));
            } else {
              const auto rfn = al_nth(int64_t{0}, fr);
              const auto rblk = al_nth(int64_t{1}, fr);
              const auto rpc = al_nth(int64_t{2}, fr);
              const auto renv = al_nth(int64_t{3}, fr);
              const auto rdsts = al_nth(int64_t{4}, fr);
              const auto rfid = al_nth(int64_t{5}, fr);
              const auto rclo = al_nth(int64_t{6}, fr);
              const auto nkstk = xaire_drop_catches_for_frame(xaire_st_kstk(st), rfid);
              const auto ad = xaire_drop_arenas_for_frame(xaire_st_astk(st), dgen, xaire_st_cfid(st));
              const auto nastk = al_head(ad);
              const auto ndgen = al_tail(ad);
              const auto rins = al_vec_ref(al_at_c<3>(rblk), al_fx_sub(rpc, int64_t{1}));
              const auto rfacts = al_nth(int64_t{4}, rins);
              const auto [ok2, nenv] = [&]() -> std::tuple<AlVal, AlVal> {
                if (al_is_null(rdsts)) {
                  return std::make_tuple(true, renv);
                } else {
                  return xaire_bind_dsts_loop(
                    rdsts,
                    al_if(al_truthy(al_nth(int64_t{7}, fr)), [&]() { return xaire_fit_mv_vals(rvals1, xaire_list_len(rdsts), nullptr); }, [&]() { return rvals1; }),
                    xaire_save_call_result_count(rdsts, rvals1, renv),
                    rfacts,
                    chkf,
                    ndgen,
                    mem,
                    al_at_c<1>(rfn)
                  );
                }
              }();
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, std::vector<AlVal>{
                  rfn,
                  rblk,
                  rpc,
                  nenv,
                  al_tail(cstk),
                  nkstk,
                  nastk,
                  al_at_c<7>(st),
                  ndgen,
                  al_at_c<9>(st),
                  mem,
                  al_at_c<11>(st),
                  al_at_c<12>(st),
                  (al_at_c<13>(st) - int64_t{1}),
                  (al_at_c<14>(st) + int64_t{1}),
                  mdata,
                  fmap,
                  chkf,
                  al_at_c<18>(st),
                  rfid,
                  al_at_c<20>(st),
                  rclo,
                });
              }
            }
          }
        }
      }
    }()
  );
}

/// `tailcall.rt` terminator: rejects tail calls inside active catch/arena regions, then
/// dispatches to a defined fn, closure helper or runtime routine in tail position.
// local
// effects: (!io !try)
[[nodiscard]] AlVal xaire_term_tailcall_rt(XaaeAnyList term, XaaeState st) {
  return xaire_with_term_ctx(
    [&]() -> AlVal {
      if ((xaire_list_len(args) < int64_t{1}) ||
        al_is_null(al_nth(int64_t{1}, al_nth(int64_t{0}, args)))) {
        return al_values(nullptr, al_list(al_sym("trap"), "arity", "tailcall.rt expects runtime fn"));
      } else {
        const auto cfid = xaire_st_cfid(st);
        const auto kstk = xaire_st_kstk(st);
        const auto astk = xaire_st_astk(st);
        const auto rg = xaire_term_retguard(al_nth(int64_t{3}, term));
        if ((al_is_pair(kstk) && (al_nth(int64_t{0}, al_head(kstk)) == cfid)) ||
          (al_is_pair(astk) && (al_tail(al_head(astk)) == cfid))) {
          return al_values(nullptr, al_list(
            al_sym("trap"),
            "user",
            "tailcall.rt illegal inside active catch or arena region"
          ));
        } else {
          const auto rname = al_nth(int64_t{1}, al_nth(int64_t{0}, args));
          const auto cfn = al_get(fmap, al_nth(int64_t{1}, al_nth(int64_t{0}, args)));
          const auto st1 = xaire_push_tail_rg(rg, st);
          const auto [ok, vals] = xaire_eval_ops(al_tail(args), env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else if (!al_is_null(cfn)) {
            return xaire_exec_call(cfn, vals, nullptr, true, st1);
          } else if (al_equal(rname, "rt_b_funcall")) {
            if (xaire_list_len(vals) < int64_t{1}) {
              return al_values(nullptr, al_list(al_sym("trap"), "arity", "rt_b_funcall expects closure"));
            } else {
              return xaire_exec_clo_call(al_head(vals), al_tail(vals), nullptr, true, st1);
            }
          } else if (al_equal(rname, "rt_b_apply")) {
            if (xaire_list_len(vals) < int64_t{2}) {
              return al_values(nullptr, al_list(al_sym("trap"), "arity", "rt_b_apply expects closure and args"));
            } else {
              const auto [oka, fargs] = xaire_flatten_apply_args(al_tail(vals), dgen, mem, nullptr);
              if (al_is_null(oka)) {
                return al_values(nullptr, fargs);
              } else {
                return xaire_exec_clo_call(al_head(vals), fargs, nullptr, true, st1);
              }
            }
          } else if (al_equal(rname, "rt_b_write_stdout")) {
            return xaire_exec_write_stdout(vals, nullptr, true, st1);
          } else if (al_equal(rname, "rt_b_xa_try")) {
            return xaire_exec_xa_try(vals, nullptr, true, st1);
          } else if (al_equal(rname, "rt_b_map_fold")) {
            return xaire_exec_map_fold(vals, nullptr, true, st1);
          } else if (al_equal(rname, "rt_b_force")) {
            return xaire_exec_force(vals, nullptr, true, st1);
          } else if (al_equal(rname, "rt_b_vec_set") ||
            al_equal(rname, "rt_fbip_vec_set") ||
            al_equal(rname, "rt_b_put")) {
            return xaire_exec_vec_set_or_put(rname, vals, nullptr, true, st1);
          } else {
            const auto [okr, rvals] = xaire_call_rt(rname, vals, st1);
            if (al_is_null(okr)) {
              return al_values(nullptr, rvals);
            } else {
              return xaire_return_rvals(rvals, nullptr, true, st1);
            }
          }
        }
      }
    }()
  );
}

/// `h.catch-ret` terminator: unwinds calls and arenas to the innermost catch frame, evacuates
/// the values and enters its handler block with exact MV binding.
// local
// effects: (!io !try)
[[nodiscard]] AlVal xaire_term_catch_ret(XaaeAnyList term, XaaeState st) {
  return xaire_with_term_ctx(
    [&]() -> AlVal {
      if (al_is_null(xaire_st_kstk(st))) {
        return al_values(nullptr, al_list(al_sym("trap"), "user", "h.catch-ret with no active catch frame"));
      } else {
        const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
        if (al_is_null(ok)) {
          return al_values(nullptr, vals);
        } else {
          const auto rvals = xaire_take_result_count(
            vals,
            xaire_result_count_attr(al_nth(int64_t{3}, term), args, env)
          );
          const auto cf = al_head(xaire_st_kstk(st));
          const auto nkstk = al_tail(xaire_st_kstk(st));
          const auto target_fid = al_nth(int64_t{0}, cf);
          const auto target_fn = al_nth(int64_t{1}, cf);
          const auto hname = al_nth(int64_t{2}, cf);
          const auto senv = al_nth(int64_t{3}, cf);
          const auto sadepth = al_nth(int64_t{4}, cf);
          const auto extra = al_nth(int64_t{5}, cf);
          const auto sclo = al_nth(int64_t{6}, cf);
          const auto ncstk = xaire_unwind_cstk_to(xaire_st_cstk(st), target_fid);
          const auto outer_astk = xaire_unwind_arenas_to(xaire_st_astk(st), sadepth, dgen);
          const auto nastk = al_head(outer_astk);
          const auto ndgen = al_tail(outer_astk);
          const auto outer_gen = al_if(al_is_null(nastk), [&]() { return int64_t{0}; }, [&]() { return al_head(al_head(nastk)); });
          const auto evst = al_list(mem, xaire_st_hp(st), xaire_st_agen(st), xaire_st_asize(st));
          const auto [oke, eres] = xaire_evacuate_list(rvals, dgen, outer_gen, evst, nullptr);
          if (al_is_null(oke)) {
            return al_values(nullptr, eres);
          } else {
            const auto evac_vals = al_head(eres);
            const auto nev = al_tail(eres);
            const auto nmem = al_nth(int64_t{0}, nev);
            const auto nhp = al_nth(int64_t{1}, nev);
            const auto nagen = al_nth(int64_t{2}, nev);
            const auto nasize = al_nth(int64_t{3}, nev);
            const auto hblk = al_get(al_at_c<4>(target_fn), hname);
            if (al_is_null(hblk)) {
              return al_values(nullptr, al_list(al_sym("trap"), "user", al_cat("catch handler block not found: ", hname)));
            } else {
              const auto hparams = al_at_c<2>(hblk);
              const auto np = xaire_list_len(hparams);
              const auto nv = xaire_list_len(evac_vals);
              const auto ne = xaire_list_len(extra);
              const auto cand = [&]() -> AlVal {
                if (np == int64_t{0}) {
                  return nullptr;
                } else if ((ne > int64_t{0}) && (np == nv)) {
                  return evac_vals;
                } else if (ne > int64_t{0}) {
                  return xaire_append(extra, evac_vals);
                } else {
                  return evac_vals;
                }
              }();
              const auto bind_vals = al_if((np == int64_t{0}), [&]() { return nullptr; }, [&]() { return xaire_fit_mv_vals(cand, np, nullptr); });
              const auto henv = xaire_save_result_count(senv, al_sym("xaire-catch-results"), hname, nv);
              const auto [ok2, nenv] = xaire_bind_params_loop(
                hparams,
                bind_vals,
                henv,
                chkf,
                ndgen,
                nmem,
                al_cat(al_at_c<1>(target_fn), ":", hname)
              );
              if (al_is_null(ok2)) {
                return al_values(nullptr, nenv);
              } else {
                return al_values(true, std::vector<AlVal>{
                  target_fn,
                  hblk,
                  int64_t{0},
                  nenv,
                  ncstk,
                  nkstk,
                  nastk,
                  al_at_c<7>(st),
                  ndgen,
                  nagen,
                  nmem,
                  nhp,
                  al_at_c<12>(st),
                  (al_at_c<13>(st) - int64_t{1}),
                  (al_at_c<14>(st) + int64_t{1}),
                  mdata,
                  fmap,
                  chkf,
                  al_at_c<18>(st),
                  target_fid,
                  nasize,
                  sclo,
                });
              }
            }
          }
        }
      }
    }()
  );
}

/// Main terminator dispatcher for `jump`, `br`, `switch`, `tailcall`/`tailcall.clo`, `trap`, `h.case` and
/// `unreachable`, routing `ret`, `tailcall.rt` and `h.catch-ret` to their `xaire-term-*` handlers.
// local
// effects: (!io !try)
[[nodiscard]] AlVal xaire_exec_term(XaaeAnyList term, XaaeState st) {
  return xaire_with_term_ctx(
    [&]() -> AlVal {
      const auto xar_case_k = al_head(term);
      if (al_equal(xar_case_k, al_sym("jump"))) {
        if ((xaire_list_len(args) < int64_t{1}) ||
          (!(al_eq(al_head(al_nth(int64_t{0}, args)), al_sym("blk-ref"))))) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "jump expects block ref"));
        } else {
          const auto bref = al_nth(int64_t{0}, args);
          const auto bname = al_nth(int64_t{1}, bref);
          const auto bargs = al_nth(int64_t{2}, bref);
          const auto attrs = al_nth(int64_t{3}, term);
          const auto count = al_if(al_is_null(attrs), [&]() { return nullptr; }, [&]() { return xaire_result_count_attr(attrs, bargs, env); });
          const auto nst = [&]() -> AlVal {
            if (al_is_null(count) &&
              al_is_null(xaire_read_result_count(env, al_sym("xaire-join-results"), bname))) {
              return st;
            } else {
              return xaire_st_with_pc(
                st,
                fn,
                xaire_st_blk(st),
                xaire_st_pc(st),
                xaire_save_result_count(env, al_sym("xaire-join-results"), bname, count)
              );
            }
          }();
          return xaire_jump_to_blk(nst, fn, bname, bargs);
        }
      } else if (al_equal(xar_case_k, al_sym("br"))) {
        if (xaire_list_len(args) < int64_t{3}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "br expects cond and 2 targets"));
        } else {
          const auto [ok, cnd] = xaire_eval_op(al_nth(int64_t{0}, args), env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, cnd);
          } else {
            const auto bref = al_if(al_truthy(xaire_b1_true_p(cnd)), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_nth(int64_t{2}, args); });
            return xaire_jump_to_blk(st, fn, al_nth(int64_t{1}, bref), al_nth(int64_t{2}, bref));
          }
        }
      } else if (al_equal(xar_case_k, al_sym("switch"))) {
        if (xaire_list_len(args) < int64_t{1}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "switch expects scrutinee"));
        } else {
          const auto [ok, v0] = xaire_eval_op(al_nth(int64_t{0}, args), env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, v0);
          } else {
            const auto [okd, dv] = xaire_deref(v0, dgen);
            if (al_is_null(okd)) {
              return al_values(nullptr, dv);
            } else {
              const auto bref = xaire_match_case_arms(dv, al_tail(args), dgen);
              if (al_is_null(bref)) {
                return al_values(nullptr, al_list(al_sym("trap"), "bounds", "switch: no default block"));
              } else {
                return xaire_jump_to_blk(st, fn, al_nth(int64_t{1}, bref), al_nth(int64_t{2}, bref));
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("ret"))) {
        return xaire_term_ret(term, st);
      } else if (al_equal(xar_case_k, al_sym("tailcall")) || al_equal(xar_case_k, al_sym("tailcall.u"))) {
        if ((xaire_list_len(args) < int64_t{1}) ||
          al_is_null(al_nth(int64_t{1}, al_nth(int64_t{0}, args)))) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", al_cat(op, " expects callee")));
        } else {
          const auto cname = al_nth(int64_t{1}, al_nth(int64_t{0}, args));
          const auto callee = al_get(fmap, cname);
          const auto rg = xaire_term_retguard(al_nth(int64_t{3}, term));
          if (al_is_null(callee)) {
            return al_values(nullptr, al_list(al_sym("trap"), "user", al_cat("tailcall unknown fn: ", cname)));
          } else {
            const auto [ok, vals] = xaire_eval_ops(al_tail(args), env, mdata, vt);
            if (al_is_null(ok)) {
              return al_values(nullptr, vals);
            } else {
              return xaire_exec_call(callee, vals, nullptr, true, xaire_push_tail_rg(rg, st));
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("tailcall.clo"))) {
        if (xaire_list_len(args) < int64_t{1}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "tailcall.clo expects closure"));
        } else {
          const auto rg = xaire_term_retguard(al_nth(int64_t{3}, term));
          const auto [ok, vals] = xaire_eval_ops(args, env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, vals);
          } else {
            return xaire_exec_clo_call(
              al_head(vals),
              al_tail(vals),
              nullptr,
              true,
              xaire_push_tail_rg(rg, st)
            );
          }
        }
      } else if (al_equal(xar_case_k, al_sym("tailcall.rt"))) {
        return xaire_term_tailcall_rt(term, st);
      } else if (al_equal(xar_case_k, al_sym("h.catch-ret"))) {
        return xaire_term_catch_ret(term, st);
      } else if (al_equal(xar_case_k, al_sym("trap"))) {
        const auto kind = al_if((al_is_pair(args) && al_is_str(al_nth(int64_t{1}, al_nth(int64_t{0}, args)))), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{0}, args)); }, [&]() { return "user"; });
        const auto [ok, rvals] = [&]() -> std::tuple<AlVal, AlVal> {
          if (al_is_pair(args)) {
            return xaire_eval_ops(al_tail(args), env, mdata, vt);
          } else {
            return std::make_tuple(true, nullptr);
          }
        }();
        if (al_is_null(ok)) {
          return al_values(nullptr, rvals);
        } else if (al_is_null(rvals)) {
          return al_values(nullptr, al_list(al_sym("trap"), kind, kind));
        } else {
          const auto [okf, parts] = xaire_fmt_trap_vals(rvals, dgen, mem, nullptr);
          if (al_is_null(okf)) {
            return al_values(nullptr, parts);
          } else {
            return al_values(nullptr, al_list(al_sym("trap"), kind, xaire_join_sp(parts)));
          }
        }
      } else if (al_equal(xar_case_k, al_sym("h.case"))) {
        if (xaire_list_len(args) < int64_t{1}) {
          return al_values(nullptr, al_list(al_sym("trap"), "arity", "h.case expects scrutinee"));
        } else {
          const auto [ok, v0] = xaire_eval_op(al_nth(int64_t{0}, args), env, mdata, vt);
          if (al_is_null(ok)) {
            return al_values(nullptr, v0);
          } else {
            const auto [okd, dv] = xaire_deref(v0, dgen);
            if (al_is_null(okd)) {
              return al_values(nullptr, dv);
            } else {
              const auto bref = xaire_match_case_arms(dv, al_tail(args), dgen);
              if (al_is_null(bref)) {
                return al_values(nullptr, al_list(al_sym("trap"), "bounds", "h.case: no matching arm and no default"));
              } else {
                return xaire_jump_to_blk(st, fn, al_nth(int64_t{1}, bref), al_nth(int64_t{2}, bref));
              }
            }
          }
        }
      } else if (al_equal(xar_case_k, al_sym("unreachable"))) {
        return al_values(nullptr, al_list(al_sym("trap"), "user", "reached unreachable"));
      } else {
        return al_values(nullptr, al_list(al_sym("trap"), "user", al_cat("unsupported terminator: ", op)));
      }
    }()
  );
}

/// Unwinds the call stack down to the frame owning a `h.catch-ret` target handler, never crossing a `'try-frame`.
[[nodiscard]] XaaeAnyList xaire_unwind_cstk_to(XaaeAnyList cstk, int64_t target_fid) {
  if (al_is_null(cstk)) {
    return nullptr;
  } else {
    const auto fr = al_head(cstk);
    if (al_eq(al_head(fr), al_sym("root-rg")) ||
      al_eq(al_head(fr), al_sym("try-frame")) ||
      (al_nth(int64_t{5}, fr) < target_fid)) {
      return cstk;
    } else {
      return xaire_unwind_cstk_to(al_tail(cstk), target_fid);
    }
  }
}

/// Formats a list of runtime values via `xaire-format-val` for multi-value output and trap messages.
[[nodiscard]] XaaeStrList xaire_fmt_vals_list(XaaeAnyList vals, XaaeStrList acc) {
  return xaire_list_map_loop(xaire_format_val, vals, acc);
}

/// Formats `(trap kind arg...)` operands with strings unquoted (matching `error` / `xa-try`) and arena/href deref.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_fmt_trap_vals(XaaeAnyList vals, XaaeGenSet dgen, XaaeMemMap mem, XaaeStrList acc) {
  if (al_is_null(vals)) {
    return std::make_tuple(true, al_reverse(acc));
  } else {
    const auto [ok, dv] = xaire_deref(al_head(vals), dgen);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, dv);
    } else {
      const auto s = al_if(al_is_str(dv), [&]() { return dv; }, [&]() { return xaire_format_val(xaire_reify_mem_val(dv, mem)); });
      return xaire_fmt_trap_vals(al_tail(vals), dgen, mem, al_cons(s, acc));
    }
  }
}

/// Syncs unpacked hot-loop registers `(fn, blk, pc, env, fuel, cyc)` back into the 22-slot engine state vector.
// local
[[nodiscard]] XaaeState xaire_sync_st(XaaeState st, std::vector<AlVal> fn, std::vector<AlVal> blk, int64_t pc, XaaeEnvMap env, int64_t fuel, int64_t cyc) {
  return std::vector<AlVal>{
    fn,
    blk,
    pc,
    env,
    al_at_c<4>(st),
    al_at_c<5>(st),
    al_at_c<6>(st),
    al_at_c<7>(st),
    al_at_c<8>(st),
    al_at_c<9>(st),
    al_at_c<10>(st),
    al_at_c<11>(st),
    al_at_c<12>(st),
    fuel,
    cyc,
    al_at_c<15>(st),
    al_at_c<16>(st),
    al_at_c<17>(st),
    al_at_c<18>(st),
    al_at_c<19>(st),
    al_at_c<20>(st),
    al_at_c<21>(st),
  };
}

/// Fast-path lookup macro for an SSA variable operand in string-keyed map `env`.
// macro
[[nodiscard]] AlVal xaire_map_var(auto op, auto env) {
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(sexp(al_sym("_xmv_op"), al_unquote(op))),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("eq"),
        sexp(al_sym("car"), al_sym("_xmv_op")),
        sexp(al_sym("quote"), al_sym("var"))
      ),
      sexp(
        al_sym("get-or"),
        al_unquote(env),
        sexp(al_sym("cadr"), al_sym("_xmv_op")),
        al_sym("xaire-missing-operand")
      ),
      al_sym("xaire-missing-operand")
    )
  ));
}

/// Fast-path 0..3 edge parameter binder for string-keyed map `env` (`nregs > 48`), reading all operands before writes.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_bind_edge_map(XaaeAnyList bps, XaaeAnyList eops, AlMap env, XaaeStrMap mdata, XaaeStrMap vt) {
  if (al_is_null(bps) && al_is_null(eops)) {
    return std::make_tuple(true, env);
  } else if (al_is_null(bps) || al_is_null(eops)) {
    return std::make_tuple(nullptr, nullptr);
  } else if (al_is_null(al_tail(bps)) && al_is_null(al_tail(eops))) {
    const auto [ok0, rv0] = xaire_eval_op(al_head(eops), env, mdata, vt);
    if (al_is_null(ok0)) {
      return std::make_tuple(nullptr, nullptr);
    } else {
      return std::make_tuple(true, al_put(env, al_head(al_head(bps)), rv0));
    }
  } else if (al_is_pair(al_tail(bps)) &&
    al_is_null(al_tail(al_tail(bps))) &&
    al_is_pair(al_tail(eops)) &&
    al_is_null(al_tail(al_tail(eops)))) {
    const auto [ok0, rv0] = xaire_eval_op(al_head(eops), env, mdata, vt);
    if (al_is_null(ok0)) {
      return std::make_tuple(nullptr, nullptr);
    } else {
      const auto [ok1, rv1] = xaire_eval_op(al_head(al_tail(eops)), env, mdata, vt);
      if (al_is_null(ok1)) {
        return std::make_tuple(nullptr, nullptr);
      } else {
        return std::make_tuple(true, al_put(al_put(env, al_head(al_head(bps)), rv0), al_head(al_head(al_tail(bps))), rv1));
      }
    }
  } else {
    return std::make_tuple(nullptr, nullptr);
  }
}

/// Fast-path pure AIR-H binary arithmetic and comparison step on string-keyed map `env` (`nregs > 48`).
// local
// effects: (!io !try)
[[nodiscard]] AlVal xaire_step_map_binop(AlSym tag, std::string dnm, XaaeAnyList args, XaaeAnyList inst, std::vector<AlVal> fn, std::vector<AlVal> blk, std::vector<AlVal> insts, int64_t ninsts, int64_t pc, AlMap env, int64_t fuel, int64_t cyc, XaaeState st) {
  if (!(al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_null(al_tail(al_tail(args))))) {
    return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st);
  } else {
    const auto v0 = xaire_map_var(al_head(args), env);
    const auto v1 = xaire_map_var(al_head(al_tail(args)), env);
    const auto xar_case_k = tag;
    if (al_equal(xar_case_k, al_sym("h.add")) || al_equal(xar_case_k, al_sym("h.sub")) || al_equal(xar_case_k, al_sym("h.mul")) || al_equal(xar_case_k, al_sym("h.div")) || al_equal(xar_case_k, al_sym("h.mod"))) {
      if (al_is_int(v0) &&
        al_is_int(v1) &&
        (((!(al_eq(tag, al_sym("h.div")))) && (!(al_eq(tag, al_sym("h.mod"))))) ||
          (!(v1 == int64_t{0})))) {
        const auto r = [&]() -> AlVal {
          const auto xar_case_k_2 = tag;
          if (al_equal(xar_case_k_2, al_sym("h.add"))) {
            return (v0 + v1);
          } else if (al_equal(xar_case_k_2, al_sym("h.sub"))) {
            return (v0 - v1);
          } else if (al_equal(xar_case_k_2, al_sym("h.mul"))) {
            return (v0 * v1);
          } else if (al_equal(xar_case_k_2, al_sym("h.div"))) {
            return al_div(v0, v1);
          } else {
            return al_mod(v0, v1);
          }
        }();
        if (al_is_null(xaire_st_astk(st)) || al_truthy(xaire_fixnum_p(r))) {
          return xaire_step_map_inst(
            fn,
            blk,
            insts,
            ninsts,
            al_fx_add(pc, int64_t{1}),
            al_put(env, dnm, r),
            al_fx_sub(fuel, int64_t{1}),
            al_fx_add(cyc, int64_t{1}),
            st
          );
        } else {
          return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st);
        }
      } else {
        return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st);
      }
    } else if (al_equal(xar_case_k, al_sym("h.lt")) || al_equal(xar_case_k, al_sym("h.le")) || al_equal(xar_case_k, al_sym("h.gt")) || al_equal(xar_case_k, al_sym("h.ge")) || al_equal(xar_case_k, al_sym("h.num.eq"))) {
      if (al_is_int(v0) && al_is_int(v1)) {
        const auto b = [&]() -> AlVal {
          const auto xar_case_k_2 = tag;
          if (al_equal(xar_case_k_2, al_sym("h.lt"))) {
            return (v0 < v1);
          } else if (al_equal(xar_case_k_2, al_sym("h.le"))) {
            return (v0 <= v1);
          } else if (al_equal(xar_case_k_2, al_sym("h.gt"))) {
            return (v0 > v1);
          } else if (al_equal(xar_case_k_2, al_sym("h.ge"))) {
            return (v0 >= v1);
          } else {
            return (v0 == v1);
          }
        }();
        return xaire_step_map_inst(
          fn,
          blk,
          insts,
          ninsts,
          al_fx_add(pc, int64_t{1}),
          al_put(env, dnm, al_if(al_truthy(b), [&]() { return sexp(al_sym("xaire-b1"), true); }, [&]() { return sexp(al_sym("xaire-b1"), nullptr); })),
          al_fx_sub(fuel, int64_t{1}),
          al_fx_add(cyc, int64_t{1}),
          st
        );
      } else {
        return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st);
      }
    } else if (al_equal(xar_case_k, al_sym("h.fx.add")) || al_equal(xar_case_k, al_sym("h.fx.sub")) || al_equal(xar_case_k, al_sym("h.fx.mul")) || al_equal(xar_case_k, al_sym("h.fx.and")) || al_equal(xar_case_k, al_sym("h.fx.or")) || al_equal(xar_case_k, al_sym("h.fx.xor")) || al_equal(xar_case_k, al_sym("h.fx.shl")) || al_equal(xar_case_k, al_sym("h.fx.shr"))) {
      if (al_truthy(xaire_fixnum_p(v0)) && al_truthy(xaire_fixnum_p(v1))) {
        const auto r = [&]() -> AlVal {
          const auto xar_case_k_2 = tag;
          if (al_equal(xar_case_k_2, al_sym("h.fx.add"))) {
            return al_fx_add(v0, v1);
          } else if (al_equal(xar_case_k_2, al_sym("h.fx.sub"))) {
            return al_fx_sub(v0, v1);
          } else if (al_equal(xar_case_k_2, al_sym("h.fx.mul"))) {
            return al_fx_mul(v0, v1);
          } else if (al_equal(xar_case_k_2, al_sym("h.fx.and"))) {
            return (v0 & v1);
          } else if (al_equal(xar_case_k_2, al_sym("h.fx.or"))) {
            return (v0 | v1);
          } else if (al_equal(xar_case_k_2, al_sym("h.fx.xor"))) {
            return (v0 ^ v1);
          } else if (al_equal(xar_case_k_2, al_sym("h.fx.shl"))) {
            return al_shl(v0, (v1 & int64_t{63}));
          } else {
            return al_shr(v0, (v1 & int64_t{63}));
          }
        }();
        return xaire_step_map_inst(
          fn,
          blk,
          insts,
          ninsts,
          al_fx_add(pc, int64_t{1}),
          al_put(env, dnm, r),
          al_fx_sub(fuel, int64_t{1}),
          al_fx_add(cyc, int64_t{1}),
          st
        );
      } else {
        return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st);
      }
    } else if (al_equal(xar_case_k, al_sym("h.fx.eq")) || al_equal(xar_case_k, al_sym("h.fx.lt")) || al_equal(xar_case_k, al_sym("h.fx.le")) || al_equal(xar_case_k, al_sym("h.fx.gt")) || al_equal(xar_case_k, al_sym("h.fx.ge"))) {
      if (al_truthy(xaire_fixnum_p(v0)) && al_truthy(xaire_fixnum_p(v1))) {
        const auto b = [&]() -> AlVal {
          const auto xar_case_k_2 = tag;
          if (al_equal(xar_case_k_2, al_sym("h.fx.eq"))) {
            return (v0 == v1);
          } else if (al_equal(xar_case_k_2, al_sym("h.fx.lt"))) {
            return (v0 < v1);
          } else if (al_equal(xar_case_k_2, al_sym("h.fx.le"))) {
            return (v0 <= v1);
          } else if (al_equal(xar_case_k_2, al_sym("h.fx.gt"))) {
            return (v0 > v1);
          } else {
            return (v0 >= v1);
          }
        }();
        return xaire_step_map_inst(
          fn,
          blk,
          insts,
          ninsts,
          al_fx_add(pc, int64_t{1}),
          al_put(env, dnm, al_if(al_truthy(b), [&]() { return sexp(al_sym("xaire-b1"), true); }, [&]() { return sexp(al_sym("xaire-b1"), nullptr); })),
          al_fx_sub(fuel, int64_t{1}),
          al_fx_add(cyc, int64_t{1}),
          st
        );
      } else {
        return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st);
      }
    } else if (al_equal(xar_case_k, al_sym("h.eq")) || al_equal(xar_case_k, al_sym("h.ne"))) {
      if ((!(al_eq(v0, xaire_missing_operand))) &&
        (!(al_eq(v1, xaire_missing_operand))) &&
        (!al_is_pair(v0)) &&
        (!al_is_pair(v1))) {
        const auto b = (al_eq(tag, al_sym("h.eq")) ? al_eq(v0, v1) : (!(al_eq(v0, v1))));
        return xaire_step_map_inst(
          fn,
          blk,
          insts,
          ninsts,
          al_fx_add(pc, int64_t{1}),
          al_put(env, dnm, al_if(al_truthy(b), [&]() { return sexp(al_sym("xaire-b1"), true); }, [&]() { return sexp(al_sym("xaire-b1"), nullptr); })),
          al_fx_sub(fuel, int64_t{1}),
          al_fx_add(cyc, int64_t{1}),
          st
        );
      } else {
        return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st);
      }
    } else {
      return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st);
    }
  }
}

/// Fast-path terminator step on string-keyed map `env` (`nregs > 48`) for `br` and `jump` with zero `st` copies.
// local
// effects: (!io !try)
[[nodiscard]] AlVal xaire_step_map_term(std::vector<AlVal> fn, std::vector<AlVal> blk, int64_t pc, AlMap env, int64_t fuel, int64_t cyc, XaaeState st) {
  const auto term = al_at_c<4>(blk);
  const auto ttag = al_head(term);
  const auto targs = al_head(al_tail(al_tail(term)));
  if (!al_is_null(xaire_st_chkf(st))) {
    return xaire_step_slow_term(term, fn, blk, pc, env, fuel, cyc, st);
  } else {
    const auto xar_case_k = ttag;
    if (al_equal(xar_case_k, al_sym("br"))) {
      if (al_is_pair(targs) && al_is_pair(al_tail(targs)) && al_is_pair(al_tail(al_tail(targs)))) {
        const auto cnd = xaire_map_var(al_head(targs), env);
        if (al_eq(cnd, xaire_missing_operand)) {
          return xaire_step_slow_term(term, fn, blk, pc, env, fuel, cyc, st);
        } else {
          const auto bref = al_if(al_truthy(xaire_b1_true_p(cnd)), [&]() { return al_head(al_tail(targs)); }, [&]() { return al_head(al_tail(al_tail(targs))); });
          const auto tblk = al_get(al_at_c<4>(fn), al_head(al_tail(bref)));
          if (al_is_null(tblk)) {
            return xaire_step_slow_term(term, fn, blk, pc, env, fuel, cyc, st);
          } else {
            const auto [ok, nenv] = xaire_bind_edge_map(
              al_at_c<2>(tblk),
              al_head(al_tail(al_tail(bref))),
              env,
              xaire_st_data(st),
              al_at_c<6>(fn)
            );
            if (al_is_null(ok)) {
              return xaire_step_slow_term(term, fn, blk, pc, env, fuel, cyc, st);
            } else {
              const auto ni = al_at_c<3>(tblk);
              return xaire_step_map_inst(
                fn,
                tblk,
                ni,
                al_len(ni),
                int64_t{0},
                nenv,
                al_fx_sub(fuel, int64_t{1}),
                al_fx_add(cyc, int64_t{1}),
                st
              );
            }
          }
        }
      } else {
        return xaire_step_slow_term(term, fn, blk, pc, env, fuel, cyc, st);
      }
    } else if (al_equal(xar_case_k, al_sym("jump"))) {
      if (al_is_null(al_head(al_tail(al_tail(al_tail(term))))) &&
        al_is_pair(targs) &&
        al_eq(al_head(al_head(targs)), al_sym("blk-ref")) &&
        al_is_null(al_map_get_or(env, al_sym("xaire-join-results"), nullptr))) {
        const auto bref = al_head(targs);
        const auto tblk = al_get(al_at_c<4>(fn), al_head(al_tail(bref)));
        if (al_is_null(tblk)) {
          return xaire_step_slow_term(term, fn, blk, pc, env, fuel, cyc, st);
        } else {
          const auto [ok, nenv] = xaire_bind_edge_map(
            al_at_c<2>(tblk),
            al_head(al_tail(al_tail(bref))),
            env,
            xaire_st_data(st),
            al_at_c<6>(fn)
          );
          if (al_is_null(ok)) {
            return xaire_step_slow_term(term, fn, blk, pc, env, fuel, cyc, st);
          } else {
            const auto ni = al_at_c<3>(tblk);
            return xaire_step_map_inst(
              fn,
              tblk,
              ni,
              al_len(ni),
              int64_t{0},
              nenv,
              al_fx_sub(fuel, int64_t{1}),
              al_fx_add(cyc, int64_t{1}),
              st
            );
          }
        }
      } else {
        return xaire_step_slow_term(term, fn, blk, pc, env, fuel, cyc, st);
      }
    } else {
      return xaire_step_slow_term(term, fn, blk, pc, env, fuel, cyc, st);
    }
  }
}

/// Unpacked tail-recursive hot step loop for large functions (`nregs > 48`) on string-keyed map `env`
/// with zero `st` copies on fast ops and zero vector copies on slow ops.
// local
// effects: (!io !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_step_map_inst(std::vector<AlVal> fn, std::vector<AlVal> blk, std::vector<AlVal> insts, int64_t ninsts, int64_t pc, AlMap env, int64_t fuel, int64_t cyc, XaaeState st) {
  if (fuel <= int64_t{0}) {
    return std::make_tuple(al_list(al_sym("trap"), "fuel", "fuel limit exhausted"), xaire_st_tc(st));
  } else if (pc >= ninsts) {
    return xaire_step_map_term(fn, blk, pc, env, fuel, cyc, st);
  } else {
    const auto inst = al_at(insts, pc);
    const auto tag = al_head(inst);
    const auto dsts = al_head(al_tail(inst));
    const auto args = al_head(al_tail(al_tail(al_tail(inst))));
    const auto facts = al_head(al_tail(al_tail(al_tail(al_tail(inst)))));
    if (al_is_pair(dsts) &&
      al_is_null(al_tail(dsts)) &&
      (al_is_null(xaire_st_chkf(st)) || al_is_null(facts))) {
      const auto dnm = al_head(al_head(dsts));
      if (al_eq(tag, al_sym("h.const"))) {
        if (al_is_pair(args) && al_is_null(al_tail(args))) {
          const auto op0 = al_head(args);
          const auto t0 = al_head(op0);
          if (al_eq(t0, al_sym("imm-i")) || al_eq(t0, al_sym("imm-f"))) {
            return xaire_step_map_inst(
              fn,
              blk,
              insts,
              ninsts,
              al_fx_add(pc, int64_t{1}),
              al_put(env, dnm, al_head(al_tail(op0))),
              al_fx_sub(fuel, int64_t{1}),
              al_fx_add(cyc, int64_t{1}),
              st
            );
          } else {
            return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st);
          }
        } else {
          return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st);
        }
      } else if (al_eq(tag, al_sym("h.null?"))) {
        if (al_is_pair(args) && al_is_null(al_tail(args))) {
          const auto v0 = xaire_map_var(al_head(args), env);
          if ((!(al_eq(v0, xaire_missing_operand))) && (!al_is_pair(v0))) {
            return xaire_step_map_inst(
              fn,
              blk,
              insts,
              ninsts,
              al_fx_add(pc, int64_t{1}),
              al_put(env, dnm, al_if(al_is_null(v0), [&]() { return sexp(al_sym("xaire-b1"), true); }, [&]() { return sexp(al_sym("xaire-b1"), nullptr); })),
              al_fx_sub(fuel, int64_t{1}),
              al_fx_add(cyc, int64_t{1}),
              st
            );
          } else {
            return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st);
          }
        } else {
          return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st);
        }
      } else {
        return xaire_step_map_binop(
          tag,
          dnm,
          args,
          inst,
          fn,
          blk,
          insts,
          ninsts,
          pc,
          env,
          fuel,
          cyc,
          st
        );
      }
    } else {
      return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st);
    }
  }
}

/// Re-enters the `!vec` (`nregs <= 48`) or map (`nregs > 48`) fast step loop from an updated state vector `res`.
// local
// effects: (!io !try)
[[nodiscard]] AlVal xaire_resume_fast(XaaeState res) {
  const auto nfn = al_at_c<0>(res);
  const auto nblk = al_at_c<1>(res);
  const auto env = al_at_c<3>(res);
  if (al_is_vec(env)) {
    const auto nfinsts = al_at_c<5>(nblk);
    return xaire_step_fast_inst(
      nfn,
      nblk,
      nfinsts,
      al_len(nfinsts),
      al_at_c<2>(res),
      xaire_thaw_regs(env),
      al_at_c<12>(nfn),
      al_at_c<13>(res),
      al_at_c<14>(res),
      res
    );
  } else {
    const auto ni = al_at_c<3>(nblk);
    return xaire_step_map_inst(
      nfn,
      nblk,
      ni,
      al_len(ni),
      al_at_c<2>(res),
      env,
      al_at_c<13>(res),
      al_at_c<14>(res),
      res
    );
  }
}

/// Cold fallback for instructions that mutate memory, stack, check facts, or take slow/trapping paths.
// local
// effects: (!io !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_step_slow_inst(XaaeAnyList inst, std::vector<AlVal> fn, std::vector<AlVal> blk, int64_t pc, XaaeEnvMap env, int64_t fuel, int64_t cyc, XaaeState st) {
  const auto st1 = xaire_sync_st(st, fn, blk, pc, env, fuel, cyc);
  const auto [ok, res] = xaire_exec_inst(inst, st1);
  if (!al_is_null(ok)) {
    return xaire_resume_fast(res);
  } else {
    const auto [ok2, res2] = xaire_unwind_trap(res, st1);
    if (!al_is_null(ok2)) {
      return xaire_resume_fast(res2);
    } else if (al_is_pair(res2) && al_eq(al_head(res2), al_sym("xaire-halt"))) {
      return std::make_tuple(al_nth(int64_t{1}, res2), al_nth(int64_t{2}, res2));
    } else {
      return std::make_tuple(res2, xaire_st_tc(st1));
    }
  }
}

/// Cold fallback for terminators not handled inline by `xaire-step-fast-term`.
// local
// effects: (!io !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_step_slow_term(XaaeAnyList term, std::vector<AlVal> fn, std::vector<AlVal> blk, int64_t pc, XaaeEnvMap env, int64_t fuel, int64_t cyc, XaaeState st) {
  const auto st1 = xaire_sync_st(st, fn, blk, pc, env, fuel, cyc);
  const auto [ok, res] = xaire_exec_term(term, st1);
  if (!al_is_null(ok)) {
    return xaire_resume_fast(res);
  } else {
    const auto [ok2, res2] = xaire_unwind_trap(res, st1);
    if (!al_is_null(ok2)) {
      return xaire_resume_fast(res2);
    } else if (al_is_pair(res2) && al_eq(al_head(res2), al_sym("xaire-halt"))) {
      return std::make_tuple(al_nth(int64_t{1}, res2), al_nth(int64_t{2}, res2));
    } else {
      return std::make_tuple(res2, xaire_st_tc(st1));
    }
  }
}

/// Fast-path 64-bit AIR-L integer ALU and comparison step writing in place into `!vec` `regs`.
// local
// effects: (!io !try)
// !unique: regs: (!vec any)
[[nodiscard]] AlVal xaire_step_fast_l_inst(std::vector<AlVal> fi, std::vector<AlVal> fn, std::vector<AlVal> blk, std::vector<AlVal> finsts, int64_t ninsts, int64_t pc, std::vector<AlVal> regs, std::vector<AlVal> blks, int64_t fuel, int64_t cyc, XaaeState st) {
  const auto fop = al_at_c<0>(fi);
  const auto dsl = al_at_c<1>(fi);
  const auto o0 = al_at_c<2>(fi);
  const auto o1 = al_at_c<3>(fi);
  const auto v0 = al_if(al_truthy(fixnump(o0)), [&]() { return al_at(regs, o0); }, [&]() { return o0; });
  const auto v1 = al_if(al_truthy(fixnump(o1)), [&]() { return al_at(regs, o1); }, [&]() { return o1; });
  if (al_is_pair(v0) &&
    al_eq(al_head(v0), al_sym("xaire-i64")) &&
    al_is_pair(v1) &&
    al_eq(al_head(v1), al_sym("xaire-i64"))) {
    const auto ia = al_head(al_tail(v0));
    const auto ib = al_head(al_tail(v1));
    if (fop <= int64_t{30}) {
      const auto r = [&]() -> AlVal {
        const auto xar_case_k = fop;
        if (al_is_int(xar_case_k)) {
          switch (al_int(xar_case_k)) {
            case int64_t{28}:
            {
              return xaire_mk_i64((ia + ib));
            }
            case int64_t{29}:
            {
              return xaire_mk_i64((ia - ib));
            }
            default: break;
          }
        }
        return xaire_mk_i64((ia * ib));
      }();
      return xaire_step_fast_inst(
        fn,
        blk,
        finsts,
        ninsts,
        al_fx_add(pc, int64_t{1}),
        al_put(regs, dsl, r),
        blks,
        al_fx_sub(fuel, int64_t{1}),
        al_fx_add(cyc, int64_t{1}),
        st
      );
    } else {
      const auto b = [&]() -> AlVal {
        const auto xar_case_k = fop;
        if (al_is_int(xar_case_k)) {
          switch (al_int(xar_case_k)) {
            case int64_t{31}:
            {
              return (ia == ib);
            }
            case int64_t{32}:
            {
              return (!(ia == ib));
            }
            case int64_t{33}:
            {
              return (ia < ib);
            }
            case int64_t{34}:
            {
              return (ia <= ib);
            }
            case int64_t{35}:
            {
              return (ia > ib);
            }
            default: break;
          }
        }
        return (ia >= ib);
      }();
      return xaire_step_fast_inst(
        fn,
        blk,
        finsts,
        ninsts,
        al_fx_add(pc, int64_t{1}),
        al_put(regs, dsl, al_if(al_truthy(b), [&]() { return sexp(al_sym("xaire-b1"), true); }, [&]() { return sexp(al_sym("xaire-b1"), nullptr); })),
        blks,
        al_fx_sub(fuel, int64_t{1}),
        al_fx_add(cyc, int64_t{1}),
        st
      );
    }
  } else {
    return xaire_step_slow_inst(al_at(al_at_c<3>(blk), pc), fn, blk, pc, regs, fuel, cyc, st);
  }
}

/// Self-tail-recursive hot instruction loop: charges fuel and executes pre-compiled dense opcodes in place on `!vec` `regs`.
// local
// effects: (!io !try)
// !unique: regs: (!vec any)
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_step_fast_inst(std::vector<AlVal> fn, std::vector<AlVal> blk, std::vector<AlVal> finsts, int64_t ninsts, int64_t pc, std::vector<AlVal> regs, std::vector<AlVal> blks, int64_t fuel, int64_t cyc, XaaeState st) {
  if (fuel <= int64_t{0}) {
    return std::make_tuple(al_list(al_sym("trap"), "fuel", "fuel limit exhausted"), xaire_st_tc(st));
  } else if (pc >= ninsts) {
    return xaire_step_fast_term(fn, blk, pc, regs, blks, fuel, cyc, st);
  } else {
    const auto fi = al_at(finsts, pc);
    if (al_is_null(fi)) {
      return xaire_step_slow_inst(al_at(al_at_c<3>(blk), pc), fn, blk, pc, regs, fuel, cyc, st);
    } else {
      const auto fop = al_at_c<0>(fi);
      if (fop >= int64_t{28}) {
        return xaire_step_fast_l_inst(fi, fn, blk, finsts, ninsts, pc, regs, blks, fuel, cyc, st);
      } else {
        const auto dsl = al_at_c<1>(fi);
        const auto a0 = al_at_c<2>(fi);
        const auto a1 = al_at_c<3>(fi);
        const auto xar_case_k = fop;
        if (al_is_int(xar_case_k)) {
          switch (al_int(xar_case_k)) {
            case int64_t{1}:
            {
              return xaire_step_fast_inst(
                fn,
                blk,
                finsts,
                ninsts,
                al_fx_add(pc, int64_t{1}),
                al_put(regs, dsl, a0),
                blks,
                al_fx_sub(fuel, int64_t{1}),
                al_fx_add(cyc, int64_t{1}),
                st
              );
            }
            case int64_t{2}:
            case int64_t{3}:
            case int64_t{4}:
            case int64_t{5}:
            case int64_t{6}:
            {
              const auto v0 = al_at(regs, a0);
              const auto v1 = al_at(regs, a1);
              if (al_is_int(v0) && al_is_int(v1) && ((fop < int64_t{5}) || (!(v1 == int64_t{0})))) {
                const auto r = [&]() -> AlVal {
                  const auto xar_case_k_2 = fop;
                  if (al_is_int(xar_case_k_2)) {
                    switch (al_int(xar_case_k_2)) {
                      case int64_t{2}:
                      {
                        return (v0 + v1);
                      }
                      case int64_t{3}:
                      {
                        return (v0 - v1);
                      }
                      case int64_t{4}:
                      {
                        return (v0 * v1);
                      }
                      case int64_t{5}:
                      {
                        return al_div(v0, v1);
                      }
                      default: break;
                    }
                  }
                  return al_mod(v0, v1);
                }();
                if (al_is_null(xaire_st_astk(st)) || al_truthy(xaire_fixnum_p(r))) {
                  return xaire_step_fast_inst(
                    fn,
                    blk,
                    finsts,
                    ninsts,
                    al_fx_add(pc, int64_t{1}),
                    al_put(regs, dsl, r),
                    blks,
                    al_fx_sub(fuel, int64_t{1}),
                    al_fx_add(cyc, int64_t{1}),
                    st
                  );
                } else {
                  return xaire_step_slow_inst(al_at(al_at_c<3>(blk), pc), fn, blk, pc, regs, fuel, cyc, st);
                }
              } else {
                return xaire_step_slow_inst(al_at(al_at_c<3>(blk), pc), fn, blk, pc, regs, fuel, cyc, st);
              }
            }
            case int64_t{7}:
            case int64_t{8}:
            case int64_t{9}:
            case int64_t{10}:
            case int64_t{11}:
            {
              const auto v0 = al_at(regs, a0);
              const auto v1 = al_at(regs, a1);
              if (al_is_int(v0) && al_is_int(v1)) {
                const auto b = [&]() -> AlVal {
                  const auto xar_case_k_2 = fop;
                  if (al_is_int(xar_case_k_2)) {
                    switch (al_int(xar_case_k_2)) {
                      case int64_t{7}:
                      {
                        return (v0 < v1);
                      }
                      case int64_t{8}:
                      {
                        return (v0 <= v1);
                      }
                      case int64_t{9}:
                      {
                        return (v0 > v1);
                      }
                      case int64_t{10}:
                      {
                        return (v0 >= v1);
                      }
                      default: break;
                    }
                  }
                  return (v0 == v1);
                }();
                return xaire_step_fast_inst(
                  fn,
                  blk,
                  finsts,
                  ninsts,
                  al_fx_add(pc, int64_t{1}),
                  al_put(regs, dsl, al_if(al_truthy(b), [&]() { return sexp(al_sym("xaire-b1"), true); }, [&]() { return sexp(al_sym("xaire-b1"), nullptr); })),
                  blks,
                  al_fx_sub(fuel, int64_t{1}),
                  al_fx_add(cyc, int64_t{1}),
                  st
                );
              } else {
                return xaire_step_slow_inst(al_at(al_at_c<3>(blk), pc), fn, blk, pc, regs, fuel, cyc, st);
              }
            }
            case int64_t{12}:
            case int64_t{13}:
            case int64_t{14}:
            case int64_t{15}:
            case int64_t{16}:
            case int64_t{17}:
            case int64_t{18}:
            case int64_t{19}:
            {
              const auto v0 = al_at(regs, a0);
              const auto v1 = al_at(regs, a1);
              if (al_truthy(xaire_fixnum_p(v0)) && al_truthy(xaire_fixnum_p(v1))) {
                const auto r = [&]() -> AlVal {
                  const auto xar_case_k_2 = fop;
                  if (al_is_int(xar_case_k_2)) {
                    switch (al_int(xar_case_k_2)) {
                      case int64_t{12}:
                      {
                        return al_fx_add(v0, v1);
                      }
                      case int64_t{13}:
                      {
                        return al_fx_sub(v0, v1);
                      }
                      case int64_t{14}:
                      {
                        return al_fx_mul(v0, v1);
                      }
                      case int64_t{15}:
                      {
                        return (v0 & v1);
                      }
                      case int64_t{16}:
                      {
                        return (v0 | v1);
                      }
                      case int64_t{17}:
                      {
                        return (v0 ^ v1);
                      }
                      case int64_t{18}:
                      {
                        return al_shl(v0, (v1 & int64_t{63}));
                      }
                      default: break;
                    }
                  }
                  return al_shr(v0, (v1 & int64_t{63}));
                }();
                return xaire_step_fast_inst(
                  fn,
                  blk,
                  finsts,
                  ninsts,
                  al_fx_add(pc, int64_t{1}),
                  al_put(regs, dsl, r),
                  blks,
                  al_fx_sub(fuel, int64_t{1}),
                  al_fx_add(cyc, int64_t{1}),
                  st
                );
              } else {
                return xaire_step_slow_inst(al_at(al_at_c<3>(blk), pc), fn, blk, pc, regs, fuel, cyc, st);
              }
            }
            case int64_t{20}:
            case int64_t{21}:
            case int64_t{22}:
            case int64_t{23}:
            case int64_t{24}:
            {
              const auto v0 = al_at(regs, a0);
              const auto v1 = al_at(regs, a1);
              if (al_truthy(xaire_fixnum_p(v0)) && al_truthy(xaire_fixnum_p(v1))) {
                const auto b = [&]() -> AlVal {
                  const auto xar_case_k_2 = fop;
                  if (al_is_int(xar_case_k_2)) {
                    switch (al_int(xar_case_k_2)) {
                      case int64_t{20}:
                      {
                        return (v0 == v1);
                      }
                      case int64_t{21}:
                      {
                        return (v0 < v1);
                      }
                      case int64_t{22}:
                      {
                        return (v0 <= v1);
                      }
                      case int64_t{23}:
                      {
                        return (v0 > v1);
                      }
                      default: break;
                    }
                  }
                  return (v0 >= v1);
                }();
                return xaire_step_fast_inst(
                  fn,
                  blk,
                  finsts,
                  ninsts,
                  al_fx_add(pc, int64_t{1}),
                  al_put(regs, dsl, al_if(al_truthy(b), [&]() { return sexp(al_sym("xaire-b1"), true); }, [&]() { return sexp(al_sym("xaire-b1"), nullptr); })),
                  blks,
                  al_fx_sub(fuel, int64_t{1}),
                  al_fx_add(cyc, int64_t{1}),
                  st
                );
              } else {
                return xaire_step_slow_inst(al_at(al_at_c<3>(blk), pc), fn, blk, pc, regs, fuel, cyc, st);
              }
            }
            case int64_t{25}:
            case int64_t{26}:
            {
              const auto v0 = al_at(regs, a0);
              const auto v1 = al_at(regs, a1);
              if ((!(al_eq(v0, xaire_missing_operand))) &&
                (!(al_eq(v1, xaire_missing_operand))) &&
                (!al_is_pair(v0)) &&
                (!al_is_pair(v1))) {
                const auto b = ((fop == int64_t{25}) ? al_eq(v0, v1) : (!(al_eq(v0, v1))));
                return xaire_step_fast_inst(
                  fn,
                  blk,
                  finsts,
                  ninsts,
                  al_fx_add(pc, int64_t{1}),
                  al_put(regs, dsl, al_if(al_truthy(b), [&]() { return sexp(al_sym("xaire-b1"), true); }, [&]() { return sexp(al_sym("xaire-b1"), nullptr); })),
                  blks,
                  al_fx_sub(fuel, int64_t{1}),
                  al_fx_add(cyc, int64_t{1}),
                  st
                );
              } else {
                return xaire_step_slow_inst(al_at(al_at_c<3>(blk), pc), fn, blk, pc, regs, fuel, cyc, st);
              }
            }
            default: break;
          }
        }
        const auto v0 = al_at(regs, a0);
        if ((!(al_eq(v0, xaire_missing_operand))) && (!al_is_pair(v0))) {
          return xaire_step_fast_inst(
            fn,
            blk,
            finsts,
            ninsts,
            al_fx_add(pc, int64_t{1}),
            al_put(regs, dsl, al_if(al_is_null(v0), [&]() { return sexp(al_sym("xaire-b1"), true); }, [&]() { return sexp(al_sym("xaire-b1"), nullptr); })),
            blks,
            al_fx_sub(fuel, int64_t{1}),
            al_fx_add(cyc, int64_t{1}),
            st
          );
        } else {
          return xaire_step_slow_inst(al_at(al_at_c<3>(blk), pc), fn, blk, pc, regs, fuel, cyc, st);
        }
      }
    }
  }
}

/// Transfers control along a pre-resolved `br`/`jump` edge, binding 0..3 edge parameters in parallel on `!vec` `regs`.
// local
// effects: (!io !try)
// !unique: regs: (!vec any)
[[nodiscard]] AlVal xaire_step_fast_edge(std::vector<AlVal> fn, std::vector<AlVal> blk, int64_t pc, std::vector<AlVal> regs, std::vector<AlVal> blks, int64_t fuel, int64_t cyc, XaaeState st, int64_t bid, std::vector<AlVal> ps, std::vector<AlVal> as) {
  const auto np = al_len(ps);
  const auto tblk = al_at(blks, bid);
  const auto xar_case_k = np;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      {
        const auto nf = al_at_c<5>(tblk);
        return xaire_step_fast_inst(
          fn,
          tblk,
          nf,
          al_len(nf),
          int64_t{0},
          regs,
          blks,
          al_fx_sub(fuel, int64_t{1}),
          al_fx_add(cyc, int64_t{1}),
          st
        );
      }
      case int64_t{1}:
      {
        const auto v0 = al_at(regs, al_at_c<0>(as));
        if (al_eq(v0, xaire_missing_operand)) {
          return xaire_step_slow_term(al_at_c<4>(blk), fn, blk, pc, regs, fuel, cyc, st);
        } else {
          const auto nf = al_at_c<5>(tblk);
          return xaire_step_fast_inst(
            fn,
            tblk,
            nf,
            al_len(nf),
            int64_t{0},
            al_put(regs, al_at_c<0>(ps), v0),
            blks,
            al_fx_sub(fuel, int64_t{1}),
            al_fx_add(cyc, int64_t{1}),
            st
          );
        }
      }
      case int64_t{2}:
      {
        const auto v0 = al_at(regs, al_at_c<0>(as));
        const auto v1 = al_at(regs, al_at_c<1>(as));
        if (al_eq(v0, xaire_missing_operand) || al_eq(v1, xaire_missing_operand)) {
          return xaire_step_slow_term(al_at_c<4>(blk), fn, blk, pc, regs, fuel, cyc, st);
        } else {
          const auto nf = al_at_c<5>(tblk);
          return xaire_step_fast_inst(
            fn,
            tblk,
            nf,
            al_len(nf),
            int64_t{0},
            al_put(al_put(regs, al_at_c<0>(ps), v0), al_at_c<1>(ps), v1),
            blks,
            al_fx_sub(fuel, int64_t{1}),
            al_fx_add(cyc, int64_t{1}),
            st
          );
        }
      }
      default: break;
    }
  }
  const auto v0 = al_at(regs, al_at_c<0>(as));
  const auto v1 = al_at(regs, al_at_c<1>(as));
  const auto v2 = al_at(regs, al_at_c<2>(as));
  if (al_eq(v0, xaire_missing_operand) ||
    al_eq(v1, xaire_missing_operand) ||
    al_eq(v2, xaire_missing_operand)) {
    return xaire_step_slow_term(al_at_c<4>(blk), fn, blk, pc, regs, fuel, cyc, st);
  } else {
    const auto nf = al_at_c<5>(tblk);
    return xaire_step_fast_inst(
      fn,
      tblk,
      nf,
      al_len(nf),
      int64_t{0},
      al_put(al_put(al_put(regs, al_at_c<0>(ps), v0), al_at_c<1>(ps), v1), al_at_c<2>(ps), v2),
      blks,
      al_fx_sub(fuel, int64_t{1}),
      al_fx_add(cyc, int64_t{1}),
      st
    );
  }
}

/// Binds 0..3 tail-call arguments into callee's fresh or reused register file `!vec` for both func and entry params.
// local
// !unique: r0: (!vec any), -> (!vec any)
[[nodiscard]] std::vector<AlVal> xaire_write_tcall_regs(std::vector<AlVal> r0, std::vector<AlVal> fps, std::vector<AlVal> eps, int64_t na, AlVal v0, AlVal v1, AlVal v2) {
  const auto xar_case_k = na;
  switch (al_int(xar_case_k)) {
    case int64_t{0}:
    {
      return r0;
    }
    case int64_t{1}:
    {
      const auto f0 = al_at_c<0>(fps);
      const auto e0 = al_at_c<0>(eps);
      if (f0 == e0) {
        return al_put(r0, f0, v0);
      } else {
        return al_put(al_put(r0, f0, v0), e0, v0);
      }
    }
    case int64_t{2}:
    {
      const auto f0 = al_at_c<0>(fps);
      const auto f1 = al_at_c<1>(fps);
      const auto e0 = al_at_c<0>(eps);
      const auto e1 = al_at_c<1>(eps);
      const std::vector<AlVal> r1 = al_put(al_put(r0, f0, v0), f1, v1); // !unique
      const std::vector<AlVal> r2 = al_if((f0 == e0), [&]() { return r1; }, [&]() { return al_put(r1, e0, v0); }); // !unique
      if (f1 == e1) {
        return r2;
      } else {
        return al_put(r2, e1, v1);
      }
    }
    default: {
      const auto f0 = al_at_c<0>(fps);
      const auto f1 = al_at_c<1>(fps);
      const auto f2 = al_at_c<2>(fps);
      const auto e0 = al_at_c<0>(eps);
      const auto e1 = al_at_c<1>(eps);
      const auto e2 = al_at_c<2>(eps);
      const std::vector<AlVal> r1 = al_put(al_put(al_put(r0, f0, v0), f1, v1), f2, v2); // !unique
      const std::vector<AlVal> r2 = al_if((f0 == e0), [&]() { return r1; }, [&]() { return al_put(r1, e0, v0); }); // !unique
      const std::vector<AlVal> r3 = al_if((f1 == e1), [&]() { return r2; }, [&]() { return al_put(r2, e1, v1); }); // !unique
      if (f2 == e2) {
        return r3;
      } else {
        return al_put(r3, e2, v2);
      }
    }
  }
}

/// Executes a pre-compiled `tailcall`/`tailcall.u` with zero-allocation `!vec` reuse on self-tailcalls.
// local
// effects: (!io !try)
// !unique: regs: (!vec any)
[[nodiscard]] AlVal xaire_step_fast_tcall(std::vector<AlVal> fn, std::vector<AlVal> blk, int64_t pc, std::vector<AlVal> regs, int64_t fuel, int64_t cyc, XaaeState st, bool self_p, std::string cname, std::vector<AlVal> as) {
  if ((!al_is_null(xaire_st_kstk(st))) || (!al_is_null(xaire_st_astk(st)))) {
    return xaire_step_slow_term(al_at_c<4>(blk), fn, blk, pc, regs, fuel, cyc, st);
  } else {
    const auto callee0 = al_if(self_p, [&]() { return fn; }, [&]() { return al_get(xaire_st_fmap(st), cname); });
    if (al_is_null(callee0)) {
      return xaire_step_slow_term(al_at_c<4>(blk), fn, blk, pc, regs, fuel, cyc, st);
    } else {
      const auto [callee, fmap1] = [&]() -> std::tuple<AlVal, AlVal> {
        if (self_p) {
          return std::make_tuple(fn, xaire_st_fmap(st));
        } else {
          return xaire_ensure_fn(callee0, xaire_st_fmap(st));
        }
      }();
      const auto st_m = al_if(al_eq(fmap1, xaire_st_fmap(st)), [&]() { return st; }, [&]() { return al_put(st, int64_t{16}, fmap1); });
      if ((!self_p) && (al_at_c<9>(callee) == int64_t{0})) {
        return xaire_step_slow_term(al_at_c<4>(blk), fn, blk, pc, regs, fuel, cyc, st_m);
      } else {
        const auto eblk = al_at_c<8>(callee);
        const auto fps = al_at_c<11>(callee);
        const auto eps = al_at_c<7>(eblk);
        const auto na = al_len(as);
        if ((!(na == al_len(fps))) || (!(na == al_len(eps)))) {
          return xaire_step_slow_term(al_at_c<4>(blk), fn, blk, pc, regs, fuel, cyc, st_m);
        } else {
          const auto v0 = al_if((na >= int64_t{1}), [&]() { return al_at(regs, al_at_c<0>(as)); }, [&]() { return nullptr; });
          const auto v1 = al_if((na >= int64_t{2}), [&]() { return al_at(regs, al_at_c<1>(as)); }, [&]() { return nullptr; });
          const auto v2 = al_if((na >= int64_t{3}), [&]() { return al_at(regs, al_at_c<2>(as)); }, [&]() { return nullptr; });
          const auto miss = (((na >= int64_t{1}) && al_eq(v0, xaire_missing_operand)) ||
            ((na >= int64_t{2}) && al_eq(v1, xaire_missing_operand)) ||
            ((na >= int64_t{3}) && al_eq(v2, xaire_missing_operand)));
          if (al_truthy(miss)) {
            return xaire_step_slow_term(al_at_c<4>(blk), fn, blk, pc, regs, fuel, cyc, st_m);
          } else {
            const auto nf = al_at_c<5>(eblk);
            const auto st2 = al_if(al_is_null(xaire_st_cur_clo(st_m)), [&]() { return st_m; }, [&]() { return al_put(st_m, int64_t{21}, nullptr); });
            const std::vector<AlVal> r2 = xaire_write_tcall_regs(
              al_if(self_p, [&]() { return xaire_clear_regs(regs, al_at_c<9>(callee)); }, [&]() { return xaire_new_regs_mut(al_at_c<9>(callee), al_at_c<10>(callee)); }),
              fps,
              eps,
              na,
              v0,
              v1,
              v2
            ); // !unique
            return xaire_step_fast_inst(
              callee,
              eblk,
              nf,
              al_len(nf),
              int64_t{0},
              r2,
              al_at_c<12>(callee),
              al_fx_sub(fuel, int64_t{1}),
              al_fx_add(cyc, int64_t{1}),
              st2
            );
          }
        }
      }
    }
  }
}

/// Fast-path terminator step: follows pre-compiled `br`, `jump` and `tailcall*` edges directly via block IDs.
// local
// effects: (!io !try)
// !unique: regs: (!vec any)
[[nodiscard]] AlVal xaire_step_fast_term(std::vector<AlVal> fn, std::vector<AlVal> blk, int64_t pc, std::vector<AlVal> regs, std::vector<AlVal> blks, int64_t fuel, int64_t cyc, XaaeState st) {
  const auto ft = al_at_c<6>(blk);
  if (al_is_null(ft) || (!al_is_null(xaire_st_chkf(st)))) {
    return xaire_step_slow_term(al_at_c<4>(blk), fn, blk, pc, regs, fuel, cyc, st);
  } else {
    const auto xar_case_k = al_at_c<0>(ft);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{1}:
        {
          const auto cnd = al_at(regs, al_at_c<1>(ft));
          if (al_eq(cnd, xaire_missing_operand)) {
            return xaire_step_slow_term(al_at_c<4>(blk), fn, blk, pc, regs, fuel, cyc, st);
          } else if (al_truthy(xaire_b1_true_p(cnd))) {
            return xaire_step_fast_edge(
              fn,
              blk,
              pc,
              regs,
              blks,
              fuel,
              cyc,
              st,
              al_at_c<2>(ft),
              al_at_c<3>(ft),
              al_at_c<4>(ft)
            );
          } else {
            return xaire_step_fast_edge(
              fn,
              blk,
              pc,
              regs,
              blks,
              fuel,
              cyc,
              st,
              al_at_c<5>(ft),
              al_at_c<6>(ft),
              al_at_c<7>(ft)
            );
          }
        }
        case int64_t{2}:
        {
          if (al_is_null(al_at_c<0>(regs))) {
            return xaire_step_fast_edge(
              fn,
              blk,
              pc,
              regs,
              blks,
              fuel,
              cyc,
              st,
              al_at_c<1>(ft),
              al_at_c<2>(ft),
              al_at_c<3>(ft)
            );
          } else {
            return xaire_step_slow_term(al_at_c<4>(blk), fn, blk, pc, regs, fuel, cyc, st);
          }
        }
        case int64_t{4}:
        {
          return xaire_step_fast_tcall(
            fn,
            blk,
            pc,
            regs,
            fuel,
            cyc,
            st,
            true,
            al_at_c<1>(ft),
            al_at_c<2>(ft)
          );
        }
        default: break;
      }
    }
    return xaire_step_fast_tcall(
      fn,
      blk,
      pc,
      regs,
      fuel,
      cyc,
      st,
      false,
      al_at_c<1>(ft),
      al_at_c<2>(ft)
    );
  }
}

/// Main trampoline step loop (100% tail-recursive), returning (values outcome final-tc) with `xa-try` trap unwinding.
// local
// effects: (!io !try)
[[nodiscard]] AlVal xaire_step_loop(XaaeState st) {
  return xaire_resume_fast(st);
}

/// Coerces a parsed CLI literal argument into the raw AIR-L wrapper expected by an entry parameter's declared type.
[[nodiscard]] AlVal xaire_coerce_cli_arg(AlVal arg, AlVal pty) {
  if (al_equal(pty, "i64")) {
    return xaire_mk_i64(al_if(al_is_int(arg), [&]() { return arg; }, [&]() { return int64_t{0}; }));
  } else if (al_equal(pty, "i32")) {
    return xaire_mk_int_typed(
      al_if(al_is_int(arg), [&]() { return arg; }, [&]() { return int64_t{0}; }),
      "i32"
    );
  } else if (al_equal(pty, "i16")) {
    return xaire_mk_int_typed(
      al_if(al_is_int(arg), [&]() { return arg; }, [&]() { return int64_t{0}; }),
      "i16"
    );
  } else if (al_equal(pty, "i8")) {
    return xaire_mk_int_typed(
      al_if(al_is_int(arg), [&]() { return arg; }, [&]() { return int64_t{0}; }),
      "i8"
    );
  } else if (al_equal(pty, "f64")) {
    return xaire_mk_f64(
      [&]() -> AlVal {
        if (al_is_f64(arg)) {
          return arg;
        } else if (al_is_int(arg)) {
          return al_f64(arg);
        } else {
          return al_f64(int64_t{0});
        }
      }()
    );
  } else if (al_equal(pty, "f32")) {
    return xaire_mk_f64(
      xaire_round_f32(
        [&]() -> AlVal {
          if (al_is_f64(arg)) {
            return arg;
          } else if (al_is_int(arg)) {
            return al_f64(arg);
          } else {
            return al_f64(int64_t{0});
          }
        }()
      )
    );
  } else if (al_equal(pty, "b1")) {
    return xaire_mk_b1((!al_is_null(arg)));
  } else if (al_equal(pty, "ptr")) {
    return xaire_mk_ptr(al_if(al_is_int(arg), [&]() { return arg; }, [&]() { return int64_t{0}; }));
  } else {
    return arg;
  }
}

/// Coerces CLI arguments pairwise against the entry function's parameter list.
[[nodiscard]] XaaeAnyList xaire_coerce_cli_args(XaaeAnyList args, XaaeAnyList params, XaaeAnyList acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else if (al_is_null(params)) {
    return xaire_append(al_reverse(acc), args);
  } else {
    return xaire_coerce_cli_args(
      al_tail(args),
      al_tail(params),
      al_cons(xaire_coerce_cli_arg(al_head(args), al_nth(int64_t{1}, al_head(params))), acc)
    );
  }
}

/// Writes a `raw` data section's byte sequence into virtual memory and yields the updated memory and byte length.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_write_raw_bytes_loop(XaaeMemMap mem, AlVal addr, XaaeIntList bs, int64_t i) {
  if (al_is_null(bs)) {
    return std::make_tuple(mem, i);
  } else {
    return xaire_write_raw_bytes_loop(
      xaire_write_byte(mem, (addr + i), al_head(bs)),
      addr,
      al_tail(bs),
      al_fx_add(i, int64_t{1})
    );
  }
}

/// Allocates all `xaire-raw-bytes` module data buffers into virtual memory (8-byte aligned from
/// 0x08000000) and rebinds their data labels to raw pointers.
[[nodiscard]] std::tuple<AlVal, AlVal> xaire_materialize_raw_data_loop(XaaeStrList keys, XaaeStrMap mdata, XaaeMemMap mem, AlVal dptr) {
  if (al_is_null(keys)) {
    return std::make_tuple(mdata, mem);
  } else {
    const auto k = al_head(keys);
    const auto v = al_get(mdata, k);
    if (al_truthy(xaire_tag_head_p(v, al_sym("xaire-raw-bytes")))) {
      const auto [nmem, nbytes] = xaire_write_raw_bytes_loop(mem, dptr, al_nth(int64_t{1}, v), int64_t{0});
      const auto step = al_if((nbytes <= int64_t{0}), [&]() { return int64_t{8}; }, [&]() { return (al_div((nbytes + int64_t{7}), int64_t{8}) * int64_t{8}); });
      const auto nmdata = al_put(mdata, k, xaire_mk_ptr(dptr));
      return xaire_materialize_raw_data_loop(al_tail(keys), nmdata, nmem, (dptr + step));
    } else {
      return xaire_materialize_raw_data_loop(al_tail(keys), mdata, mem, dptr);
    }
  }
}

/// Extracts the concatenated stdout string recorded in TC slot -3 when running with I/O capture enabled.
[[nodiscard]] std::string xaire_tc_captured_stdout(XaaeMemMap tc) {
  const auto cap = al_get(tc, int64_t{-3});
  if (al_is_pair(cap) && al_eq(al_head(cap), al_sym("capture"))) {
    return al_bytes_concat(al_reverse(al_tail(cap)));
  } else {
    return "";
  }
}

/// Materializes raw data, selects the entry function, binds coerced CLI args, and runs the step loop
/// with optional stdout capture into TC slot -3 (returning `(values outcome captured-stdout)`).
// effects: (!io !try)
[[nodiscard]] std::tuple<XaaeAnyList, std::string> xaire_eval_module_opts(XaaeAnyList mod, std::optional<std::string> fn_name_opt, XaaeAnyList cli_args, AlVal fuel, bool check_facts, bool capture_io) {
  const auto mdata0 = al_nth(int64_t{2}, mod);
  const auto fmap = al_nth(int64_t{3}, mod);
  const auto forder = al_nth(int64_t{4}, mod);
  const auto fname = [&]() -> AlVal {
    if (!al_is_null(fn_name_opt)) {
      return fn_name_opt;
    } else if (al_has(fmap, "xa_main")) {
      return "xa_main";
    } else if (al_has(fmap, "main")) {
      return "main";
    } else {
      return al_list_head_or(forder, "xa_main");
    }
  }();
  const auto entry_fn0 = al_get(fmap, fname);
  if (al_is_null(entry_fn0)) {
    return std::make_tuple(al_list(al_sym("trap"), "user", al_cat("function not found: ", fname)), "");
  } else {
    const auto [entry_fn, fmap1] = xaire_ensure_fn(entry_fn0, fmap);
    const auto [mdata, mem] = xaire_materialize_raw_data_loop(
      al_map_keys(mdata0),
      mdata0,
      AlMap{},
      int64_t{134217728}
    );
    const auto fparams = al_at_c<2>(entry_fn);
    const auto cargs = xaire_coerce_cli_args(cli_args, fparams, nullptr);
    const auto eblk = al_at_c<8>(entry_fn);
    const auto tc0 = xaire_tc_init();
    const auto tc = al_if(capture_io, [&]() { return al_put(tc0, int64_t{-3}, al_cons(al_sym("capture"), nullptr)); }, [&]() { return tc0; });
    const auto [ok, env1] = xaire_bind_params_loop(
      fparams,
      cargs,
      xaire_new_regs(al_at_c<9>(entry_fn), al_at_c<10>(entry_fn)),
      check_facts,
      AlMap{},
      mem,
      fname
    );
    if (al_is_null(ok)) {
      return std::make_tuple(env1, "");
    } else {
      const auto [ok2, env2] = xaire_bind_params_loop(
        al_at_c<2>(eblk),
        cargs,
        env1,
        check_facts,
        AlMap{},
        mem,
        al_cat(fname, ":entry")
      );
      if (al_is_null(ok2)) {
        return std::make_tuple(env2, "");
      } else {
        const auto [res, final_tc] = xaire_step_loop(
          std::vector<AlVal>{
            entry_fn,
            eblk,
            int64_t{0},
            env2,
            nullptr,
            nullptr,
            nullptr,
            int64_t{1},
            AlMap{},
            AlMap{},
            mem,
            xaire_hp_init(),
            tc,
            fuel,
            int64_t{0},
            mdata,
            fmap1,
            check_facts,
            int64_t{1},
            int64_t{0},
            AlMap{},
            nullptr,
          }
        );
        const auto erets = al_at_c<3>(entry_fn);
        const auto en = xaire_list_len(erets);
        const auto fres = [&]() -> AlVal {
          if (al_is_pair(res) &&
            al_eq(al_head(res), al_sym("done")) &&
            (!xaire_var_results_p(al_at_c<7>(entry_fn))) &&
            (en >= int64_t{1}) &&
            (xaire_list_len(al_tail(res)) < en)) {
            return al_cons(al_sym("done"), xaire_fit_mv_vals(al_tail(res), en, nullptr));
          } else {
            return res;
          }
        }();
        return std::make_tuple(fres, xaire_tc_captured_stdout(final_tc));
      }
    }
  }
}

/// Materializes raw data, selects the entry function (`--call`, `xa_main`, `main`, or first func),
/// binds coerced CLI args, and starts the trampoline step loop.
// effects: (!io !try)
[[nodiscard]] XaaeAnyList xaire_eval_module(XaaeAnyList mod, std::optional<std::string> fn_name_opt, XaaeAnyList cli_args, AlVal fuel, bool check_facts) {
  const auto [res, _out] = xaire_eval_module_opts(mod, fn_name_opt, cli_args, fuel, check_facts, false);
  return res;
}

/// Parses an AIR module source string and executes it, turning parse failures into `(trap "parse" ...)` results.
// effects: (!io !try)
[[nodiscard]] XaaeAnyList xaire_run_src(AlVal src, std::optional<std::string> fn_name, XaaeAnyList args, AlVal fuel, bool check_facts) {
  const auto mr = xaire_parse_module(src);
  if (al_truthy(xaire_err_p(mr))) {
    return al_list(al_sym("trap"), "parse", al_tail(mr));
  } else {
    return xaire_eval_module(al_tail(mr), fn_name, args, fuel, check_facts);
  }
}

/// Parses and runs an AIR module with stdout capture enabled, returning `(values outcome captured-stdout)`.
// effects: (!io !try)
[[nodiscard]] std::tuple<XaaeAnyList, std::string> xaire_run_src_io(AlVal src, std::optional<std::string> fn_name, XaaeAnyList args, AlVal fuel, bool check_facts) {
  const auto mr = xaire_parse_module(src);
  if (al_truthy(xaire_err_p(mr))) {
    return std::make_tuple(al_list(al_sym("trap"), "parse", al_tail(mr)), "");
  } else {
    return xaire_eval_module_opts(al_tail(mr), fn_name, args, fuel, check_facts, true);
  }
}

