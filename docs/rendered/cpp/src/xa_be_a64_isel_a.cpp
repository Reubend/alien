// [Alien pure view (cpp) | 134 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

[[nodiscard]] AlVal xa_be_a64_emit_cmp_flags(auto forbid, auto op_a, auto op_b, auto loc_map, auto vmap, auto fr, auto data_map, auto st);
[[nodiscard]] AlVal xa_be_a64_reg_off_regs_ok_p(auto bg, auto ig);
[[nodiscard]] AlVal xa_be_a64_emit_alloc_const(auto dst_xloc, auto attrs, auto fr, auto saves, auto st, auto op_hdr, auto imm_eff_sz);
[[nodiscard]] AlVal xa_be_a64_emit_alloc_dyn(auto dst_xloc, auto args, auto fill_p, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto saves, auto st, auto op_sz, auto op_hdr, auto sz_imm_p, auto imm_oob, auto imm_eff_sz);
[[nodiscard]] AlVal xa_be_a64_emit_alloc_fill_loop(auto dst_xloc, auto op_hdr, auto val_fill_p, auto tmp0, auto tmp1, auto tmp2, auto tmp3, auto fill_stage_off, auto fill_slot, auto st6);
[[nodiscard]] AlVal xa_be_a64_emit_entry_params_v2(auto air_fn, auto ra_res, auto loc_map, auto vmap, auto fr, auto target, auto clo_self_vids, auto st);
[[nodiscard]] AlVal xa_be_a64_emit_abi_args_setup(auto lay, auto args, auto extra_pairs, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto is_tail_p, auto st);
[[nodiscard]] AlVal xa_be_a64_emit_recv_raw_mv(auto dsts, auto loc_map, auto vmap, auto fr, auto use_cnt_m, auto st);

/// Save callee-saved root GPRs into counted GC slots, pairing adjacent slots into `stp-off` when in simm7 range.
[[nodiscard]] AlVal xa_be_a64_save_regs_onto_gc(auto regs, auto idx, auto st) {
  if (al_is_null(regs)) {
    return st;
  } else {
    const auto rid0 = xa_be_a64_gpr_id(al_head(regs));
    const auto off0 = xa_be_a64_gc_slot_off(idx);
    if (al_is_pair(al_tail(regs))) {
      const auto rid1 = xa_be_a64_gpr_id(al_head(al_tail(regs)));
      const auto off1 = xa_be_a64_gc_slot_off(al_fx_add(idx, int64_t{1}));
      if ((off1 >= int64_t{-512}) && (off1 <= int64_t{504}) && ((off1 & int64_t{7}) == int64_t{0})) {
        return xa_be_a64_save_regs_onto_gc(
          al_tail(al_tail(regs)),
          al_fx_add(idx, int64_t{2}),
          xa_be_a64_emit(
            al_list(al_sym("stp-off"), rid1, rid0, int64_t{29}, al_div(off1, int64_t{8})),
            st
          )
        );
      } else {
        return xa_be_a64_save_regs_onto_gc(
          al_tail(regs),
          al_fx_add(idx, int64_t{1}),
          xa_be_a64_emit_store_off(al_sym("x"), rid0, int64_t{29}, off0, int64_t{17}, st)
        );
      }
    } else {
      return xa_be_a64_save_regs_onto_gc(
        al_tail(regs),
        al_fx_add(idx, int64_t{1}),
        xa_be_a64_emit_store_off(al_sym("x"), rid0, int64_t{29}, off0, int64_t{17}, st)
      );
    }
  }
}

/// Zero-initialize remaining counted GC slots with tagged nil in `nreg` (`16` or `17`), pairing adjacent stores via `stp-off`.
// local
[[nodiscard]] AlVal xa_be_a64_init_nil_slots_loop_reg(auto nreg, auto idx, auto lim, auto st) {
  if (idx >= lim) {
    return st;
  } else if (al_fx_add(idx, int64_t{1}) < lim) {
    const auto off1 = xa_be_a64_gc_slot_off(al_fx_add(idx, int64_t{1}));
    if ((off1 >= int64_t{-512}) && (off1 <= int64_t{504}) && ((off1 & int64_t{7}) == int64_t{0})) {
      return xa_be_a64_init_nil_slots_loop_reg(
        nreg,
        al_fx_add(idx, int64_t{2}),
        lim,
        xa_be_a64_emit(
          al_list(al_sym("stp-off"), nreg, nreg, int64_t{29}, al_shr(off1, int64_t{3})),
          st
        )
      );
    } else {
      return xa_be_a64_init_nil_slots_loop_reg(
        nreg,
        al_fx_add(idx, int64_t{1}),
        lim,
        xa_be_a64_emit_store_off(
          al_sym("x"),
          nreg,
          int64_t{29},
          xa_be_a64_gc_slot_off(idx),
          ((nreg == int64_t{17}) ? int64_t{16} : int64_t{17}),
          st
        )
      );
    }
  } else {
    return xa_be_a64_init_nil_slots_loop_reg(
      nreg,
      al_fx_add(idx, int64_t{1}),
      lim,
      xa_be_a64_emit_store_off(
        al_sym("x"),
        nreg,
        int64_t{29},
        xa_be_a64_gc_slot_off(idx),
        ((nreg == int64_t{17}) ? int64_t{16} : int64_t{17}),
        st
      )
    );
  }
}

/// Zero-initialize remaining counted GC slots with tagged nil (`x16 = 7`), pairing adjacent stores via `stp-off`.
[[nodiscard]] AlVal xa_be_a64_init_nil_slots_loop(auto idx, auto lim, auto st) {
  return xa_be_a64_init_nil_slots_loop_reg(int64_t{16}, idx, lim, st);
}

/// Fill aligned runs of four counted root slots with one pair of 128-bit nil vectors.
[[nodiscard]] AlVal xa_be_a64_init_nil_quads(auto idx, auto end, auto st) {
  if (idx >= end) {
    return st;
  } else {
    const auto off = xa_be_a64_gc_slot_off(al_fx_add(idx, int64_t{3}));
    return xa_be_a64_init_nil_quads(
      al_fx_add(idx, int64_t{4}),
      end,
      xa_be_a64_emit(
        al_list(
          al_sym("stp-q-off"),
          int64_t{31},
          int64_t{31},
          int64_t{29},
          al_shr(off, int64_t{4})
        ),
        st
      )
    );
  }
}

/// Fill counted GC slots `idx..lim-1` from tagged-nil GPR `nreg` (`16` or `17`), using 128-bit `stp-q` for >=8 aligned slots.
[[nodiscard]] AlVal xa_be_a64_init_nil_slots_reg(auto nreg, auto idx, auto lim, auto st) {
  const auto start = al_if(((idx & int64_t{1}) == int64_t{0}), [&]() { return al_fx_add(idx, int64_t{1}); }, [&]() { return idx; });
  const auto bound = al_if((lim < int64_t{127}), [&]() { return lim; }, [&]() { return int64_t{127}; });
  const auto n = al_fx_sub(bound, start);
  if (n < int64_t{8}) {
    return xa_be_a64_init_nil_slots_loop_reg(nreg, idx, lim, st);
  } else {
    const auto end = al_fx_add(start, (n & int64_t{-4}));
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_init_nil_slots_loop_reg(nreg, idx, start, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("v-dup-gpr"), al_sym("d2"), int64_t{31}, nreg), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_init_nil_quads(start, end, _x_th_3);
    return xa_be_a64_init_nil_slots_loop_reg(nreg, end, lim, _x_th_4);
  }
}

/// Use the reserved v31 scratch only in entry initialization, where no SIMD operands are live in it.
/// Retain the scalar path unless at least two aligned quads fit the pair store's signed imm7.
[[nodiscard]] AlVal xa_be_a64_init_nil_slots(auto idx, auto lim, auto st) {
  return xa_be_a64_init_nil_slots_reg(int64_t{16}, idx, lim, st);
}

/// Pair each callee-saved root GPR with its counted GC slot offset (`-16, -24, ...`).
[[nodiscard]] AlVal xa_be_a64_root_reg_offs(auto regs, auto idx, auto acc) {
  if (al_is_null(regs)) {
    return al_reverse(acc);
  } else {
    return xa_be_a64_root_reg_offs(
      al_tail(regs),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_cons(al_head(regs), xa_be_a64_gc_slot_off(idx)), acc)
    );
  }
}

/// Save raw callee-saved GPRs or FPRs to their frame slots, pairing adjacent GPR/FP slots into `stp-off`/`stp-d-off`.
[[nodiscard]] AlVal xa_be_a64_save_raw_pairs(auto wk, auto pairs, auto st) {
  if (al_is_null(pairs)) {
    return st;
  } else {
    const auto p0 = al_head(pairs);
    const auto r0 = al_if(al_eq(wk, al_sym("d")), [&]() { return xa_be_a64_fpr_id(al_head(p0)); }, [&]() { return xa_be_a64_gpr_id(al_head(p0)); });
    const auto off0 = al_tail(p0);
    if ((al_eq(wk, al_sym("x")) || al_eq(wk, al_sym("d"))) && al_is_pair(al_tail(pairs))) {
      const auto p1 = al_head(al_tail(pairs));
      const auto r1 = al_if(al_eq(wk, al_sym("d")), [&]() { return xa_be_a64_fpr_id(al_head(p1)); }, [&]() { return xa_be_a64_gpr_id(al_head(p1)); });
      const auto off1 = al_tail(p1);
      const auto pop = (al_eq(wk, al_sym("d")) ? al_sym("stp-d-off") : al_sym("stp-off"));
      if ((off1 == al_fx_sub(off0, int64_t{8})) &&
        (off1 >= int64_t{-512}) &&
        (off1 <= int64_t{504}) &&
        ((off1 & int64_t{7}) == int64_t{0})) {
        return xa_be_a64_save_raw_pairs(
          wk,
          al_tail(al_tail(pairs)),
          xa_be_a64_emit(al_list(pop, r1, r0, int64_t{29}, al_div(off1, int64_t{8})), st)
        );
      } else {
        return xa_be_a64_save_raw_pairs(
          wk,
          al_tail(pairs),
          xa_be_a64_emit_store_off(wk, r0, int64_t{29}, off0, int64_t{17}, st)
        );
      }
    } else {
      return xa_be_a64_save_raw_pairs(
        wk,
        al_tail(pairs),
        xa_be_a64_emit_store_off(wk, r0, int64_t{29}, off0, int64_t{17}, st)
      );
    }
  }
}

/// Restore callee-saved root GPRs from counted GC slots, pairing adjacent loads into `ldp-off` when safe.
[[nodiscard]] AlVal xa_be_a64_restore_roots_counted(auto regs, auto idx, auto st) {
  if (al_is_null(regs)) {
    return st;
  } else {
    const auto rid0 = xa_be_a64_gpr_id(al_head(regs));
    const auto off0 = xa_be_a64_gc_slot_off(idx);
    if (al_is_pair(al_tail(regs))) {
      const auto rid1 = xa_be_a64_gpr_id(al_head(al_tail(regs)));
      const auto off1 = xa_be_a64_gc_slot_off(al_fx_add(idx, int64_t{1}));
      if ((!(rid0 == rid1)) &&
        (off1 >= int64_t{-512}) &&
        (off1 <= int64_t{504}) &&
        ((off1 & int64_t{7}) == int64_t{0})) {
        return xa_be_a64_restore_roots_counted(
          al_tail(al_tail(regs)),
          al_fx_add(idx, int64_t{2}),
          xa_be_a64_emit(
            al_list(al_sym("ldp-off"), rid1, rid0, int64_t{29}, al_div(off1, int64_t{8})),
            st
          )
        );
      } else {
        return xa_be_a64_restore_roots_counted(
          al_tail(regs),
          al_fx_add(idx, int64_t{1}),
          xa_be_a64_emit_load_off(al_sym("x"), rid0, int64_t{29}, off0, int64_t{17}, st)
        );
      }
    } else {
      return xa_be_a64_restore_roots_counted(
        al_tail(regs),
        al_fx_add(idx, int64_t{1}),
        xa_be_a64_emit_load_off(al_sym("x"), rid0, int64_t{29}, off0, int64_t{17}, st)
      );
    }
  }
}

/// Restore raw callee-saved GPRs or FPRs from their frame slots, pairing adjacent GPR/FP loads via `ldp-off`/`ldp-d-off`.
[[nodiscard]] AlVal xa_be_a64_restore_raw_pairs(auto wk, auto pairs, auto st) {
  if (al_is_null(pairs)) {
    return st;
  } else {
    const auto p0 = al_head(pairs);
    const auto r0 = al_if(al_eq(wk, al_sym("d")), [&]() { return xa_be_a64_fpr_id(al_head(p0)); }, [&]() { return xa_be_a64_gpr_id(al_head(p0)); });
    const auto off0 = al_tail(p0);
    if ((al_eq(wk, al_sym("x")) || al_eq(wk, al_sym("d"))) && al_is_pair(al_tail(pairs))) {
      const auto p1 = al_head(al_tail(pairs));
      const auto r1 = al_if(al_eq(wk, al_sym("d")), [&]() { return xa_be_a64_fpr_id(al_head(p1)); }, [&]() { return xa_be_a64_gpr_id(al_head(p1)); });
      const auto off1 = al_tail(p1);
      const auto pop = (al_eq(wk, al_sym("d")) ? al_sym("ldp-d-off") : al_sym("ldp-off"));
      if ((!(r0 == r1)) &&
        (off1 == al_fx_sub(off0, int64_t{8})) &&
        (off1 >= int64_t{-512}) &&
        (off1 <= int64_t{504}) &&
        ((off1 & int64_t{7}) == int64_t{0})) {
        return xa_be_a64_restore_raw_pairs(
          wk,
          al_tail(al_tail(pairs)),
          xa_be_a64_emit(al_list(pop, r1, r0, int64_t{29}, al_div(off1, int64_t{8})), st)
        );
      } else {
        return xa_be_a64_restore_raw_pairs(
          wk,
          al_tail(pairs),
          xa_be_a64_emit_load_off(wk, r0, int64_t{29}, off0, int64_t{17}, st)
        );
      }
    } else {
      return xa_be_a64_restore_raw_pairs(
        wk,
        al_tail(pairs),
        xa_be_a64_emit_load_off(wk, r0, int64_t{29}, off0, int64_t{17}, st)
      );
    }
  }
}

/// When `(prof-fid N)` is set, increment `xpc_N_c` and record entry `CNTVCT_EL0` counter in the frame.
[[nodiscard]] AlVal xa_be_a64_emit_prof_entry(auto fr, auto st) {
  const auto fid = xa_be_a64_fr_prof_fid(fr);
  if (al_is_null(fid)) {
    return st;
  } else {
    const auto clbl = al_cat("xpc_", al_str(fid), "_c");
    const auto poff = xa_be_a64_fr_prof_off(fr);
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("adr-lbl"), int64_t{16}, clbl), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{17}, int64_t{16}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("add-i"), int64_t{17}, int64_t{17}, int64_t{1}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{17}, int64_t{16}, int64_t{0}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("mrs-cntvct"), int64_t{16}), _x_th_5);
    return xa_be_a64_emit_store_off(
      al_sym("x"),
      int64_t{16},
      int64_t{29},
      poff,
      int64_t{17},
      _x_th_6
    );
  }
}

/// When `(prof-fid N)` is set, add elapsed `CNTVCT_EL0` ticks since entry into `xpc_N_t`.
[[nodiscard]] AlVal xa_be_a64_emit_prof_exit(auto fr, auto st) {
  const auto fid = xa_be_a64_fr_prof_fid(fr);
  if (al_is_null(fid)) {
    return st;
  } else {
    const auto tlbl = al_cat("xpc_", al_str(fid), "_t");
    const auto poff = xa_be_a64_fr_prof_off(fr);
    const auto t0 = xa_be_a64_pick_gpr_temp(nullptr);
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("str-x"), t0, int64_t{31}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("mrs-cntvct"), int64_t{16}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit_load_off(al_sym("x"), t0, int64_t{29}, poff, int64_t{17}, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("sub-r"), int64_t{16}, int64_t{16}, t0), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit(al_list(al_sym("adr-lbl"), t0, tlbl), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{17}, t0, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_be_a64_emit(al_list(al_sym("add-r"), int64_t{16}, int64_t{16}, int64_t{17}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{16}, t0, int64_t{0}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_be_a64_emit(al_list(al_sym("ldr-x"), t0, int64_t{31}, int64_t{0}), _x_th_10);
    return xa_be_a64_emit(
      al_list(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
      _x_th_11
    );
  }
}

/// Flatten string/symbol/list entry alias specs into assembly label names.
[[nodiscard]] AlVal xa_be_a64_collect_entry_names(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto x = al_head(xs);
    if (al_is_str(x)) {
      return xa_be_a64_collect_entry_names(al_tail(xs), al_cons(x, acc));
    } else if (al_is_sym(x)) {
      return xa_be_a64_collect_entry_names(al_tail(xs), al_cons(al_str(x), acc));
    } else if (al_is_pair(x)) {
      if (al_truthy(xa_air_proper_list_p(x))) {
        return xa_be_a64_collect_entry_names(xa_append_fast(x, al_tail(xs)), acc);
      } else {
        return xa_be_a64_collect_entry_names(al_tail(xs), acc);
      }
    } else {
      return xa_be_a64_collect_entry_names(al_tail(xs), acc);
    }
  }
}

/// Extract additional public entry labels declared via `(entry ...)` function attributes.
[[nodiscard]] AlVal xa_be_a64_fn_entry_aliases(auto attrs, auto acc) {
  if (al_is_null(attrs)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(attrs);
    if (al_is_pair(it) && al_equal(al_str(al_head(it)), "entry") && al_is_pair(al_tail(it))) {
      return xa_be_a64_fn_entry_aliases(
        al_tail(attrs),
        xa_be_a64_collect_entry_names(al_tail(it), acc)
      );
    } else {
      return xa_be_a64_fn_entry_aliases(al_tail(attrs), acc);
    }
  }
}

/// Emit label definitions for all extra function entry aliases.
[[nodiscard]] AlVal xa_be_a64_emit_entry_aliases(auto aliases, auto st) {
  if (al_is_null(aliases)) {
    return st;
  } else {
    return xa_be_a64_emit_entry_aliases(
      al_tail(aliases),
      xa_be_a64_emit(al_list(al_sym("lbl"), al_head(aliases)), st)
    );
  }
}

/// Emit `sp -= nbytes` using imm12, shifted imm12 (`sub-i12`), 2-step 24-bit imm, or `imm64 + sub-ext` for large frames.
[[nodiscard]] AlVal xa_be_a64_sub_sp(auto nbytes, auto st) {
  if (nbytes <= int64_t{0}) {
    return st;
  } else if (nbytes <= int64_t{4095}) {
    return xa_be_a64_emit(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, nbytes), st);
  } else if ((nbytes <= int64_t{16773120}) && (al_mod(nbytes, int64_t{4096}) == int64_t{0})) {
    return xa_be_a64_emit(
      al_list(al_sym("sub-i12"), int64_t{31}, int64_t{31}, al_div(nbytes, int64_t{4096})),
      st
    );
  } else if (nbytes <= int64_t{16777215}) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
      al_list(al_sym("sub-i12"), int64_t{31}, int64_t{31}, al_div(nbytes, int64_t{4096})),
      _x_th_1
    );
    return xa_be_a64_emit(
      al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, (nbytes & int64_t{4095})),
      _x_th_2
    );
  } else {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_imm64(int64_t{16}, nbytes, _x_th_1);
    return xa_be_a64_emit(
      al_list(al_sym("sub-ext"), int64_t{31}, int64_t{31}, int64_t{16}),
      _x_th_2
    );
  }
}

/// Emit a sandbox fuel decrement on `[x28 + 328]`, trapping to `rt_sandbox_fuel_err` when negative.
[[nodiscard]] AlVal xa_be_a64_emit_sb_fuel(auto st) {
  [[maybe_unused]] const auto _x_th_1 = st;
  [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{328}),
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("subs-i"), int64_t{16}, int64_t{16}, int64_t{1}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(
    al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{328}),
    _x_th_3
  );
  return xa_be_a64_emit(al_list(al_sym("bcond"), "lt", "rt_sandbox_fuel_err"), _x_th_4);
}

/// Emit the `[x28 + 504]` entry stack guard; frames larger than 4 KiB add `frame-bytes` to the limit
/// with unsigned-wrap trapping so a large `sub sp` cannot jump into or past a guard page.
[[nodiscard]] AlVal xa_be_a64_emit_stack_guard(auto frame_bytes, auto st) {
  if (frame_bytes <= int64_t{4096}) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
      al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504}),
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cmp-sp"), int64_t{31}, int64_t{16}), _x_th_2);
    return xa_be_a64_emit(al_list(al_sym("bcond"), "ls", "rt_sb_stack_err"), _x_th_3);
  } else {
    const auto lr = xa_be_a64_new_lbl(".Lsg_", st);
    const auto lok = al_head(lr);
    [[maybe_unused]] const auto _x_th_1 = al_tail(lr);
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
      al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504}),
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cbz"), int64_t{16}, lok), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_imm64(int64_t{17}, frame_bytes, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(
      al_list(al_sym("adds-r"), int64_t{16}, int64_t{16}, int64_t{17}),
      _x_th_4
    );
    [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("bcond"), "cs", "rt_sb_stack_err"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit(al_list(al_sym("cmp-sp"), int64_t{31}, int64_t{16}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_a64_emit(al_list(al_sym("bcond"), "ls", "rt_sb_stack_err"), _x_th_7);
    return xa_be_a64_emit(al_list(al_sym("lbl"), lok), _x_th_8);
  }
}

/// Emit counted-frame `[x29 - 8]` GC header, saved callee-saved root registers, and nil-initialized GC slots
/// using 16-byte-aligned `stp` pairs so `[x29 - 8]` pairs with slot 0 and any odd trailing root pairs with nil.
// local
[[nodiscard]] AlVal xa_be_a64_save_counted_gc(auto saved_roots, auto k_roots, auto n_tot, auto st) {
  if (k_roots == int64_t{0}) {
    if (n_tot == int64_t{7}) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(
        al_list(al_sym("stp-off"), int64_t{16}, int64_t{16}, int64_t{29}, int64_t{-2}),
        _x_th_2
      );
      return xa_be_a64_init_nil_slots(int64_t{1}, int64_t{7}, _x_th_3);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_imm64(int64_t{16}, n_tot, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("movz"), int64_t{17}, int64_t{7}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(
        al_list(al_sym("stp-off"), int64_t{17}, int64_t{16}, int64_t{29}, int64_t{-2}),
        _x_th_3
      );
      return xa_be_a64_init_nil_slots_reg(int64_t{17}, int64_t{1}, n_tot, _x_th_4);
    }
  } else {
    const auto rid0 = xa_be_a64_gpr_id(al_head(saved_roots));
    const auto s0 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_imm64(int64_t{16}, n_tot, _x_th_1);
      return xa_be_a64_emit(
        al_list(al_sym("stp-off"), rid0, int64_t{16}, int64_t{29}, int64_t{-2}),
        _x_th_2
      );
    }();
    const auto rem = al_tail(saved_roots);
    if ((k_roots & int64_t{1}) == int64_t{1}) {
      const auto s1 = xa_be_a64_save_regs_onto_gc(rem, int64_t{1}, s0);
      if (n_tot == k_roots) {
        return s1;
      } else {
        const auto s2 = al_if((n_tot == int64_t{7}), [&]() { return s1; }, [&]() { return xa_be_a64_emit(al_list(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}), s1); });
        return xa_be_a64_init_nil_slots(k_roots, n_tot, s2);
      }
    } else {
      const auto s1 = [&]() -> AlVal {
        if (k_roots == int64_t{4}) {
          return xa_be_a64_emit(
            al_list(
              al_sym("stp-off"),
              xa_be_a64_gpr_id(al_head(al_tail(rem))),
              xa_be_a64_gpr_id(al_head(rem)),
              int64_t{29},
              int64_t{-4}
            ),
            s0
          );
        } else {
          return s0;
        }
      }();
      const auto rlast = al_if((k_roots == int64_t{4}), [&]() { return al_nth(int64_t{2}, rem); }, [&]() { return al_head(rem); });
      [[maybe_unused]] const auto _x_th_1 = al_if((n_tot == int64_t{7}), [&]() { return s1; }, [&]() { return xa_be_a64_emit(al_list(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}), s1); });
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
        al_list(
          al_sym("stp-off"),
          int64_t{16},
          xa_be_a64_gpr_id(rlast),
          int64_t{29},
          al_fx_sub(int64_t{-2}, k_roots)
        ),
        _x_th_1
      );
      return xa_be_a64_init_nil_slots(al_fx_add(k_roots, int64_t{1}), n_tot, _x_th_2);
    }
  }
}

/// Emit AArch64 function prologue: entry label(s), `[x28 + 504]` stack guard, optional sandbox fuel check,
/// counted/uncounted/frameless `stp x29, x30` setup, `[x29 - 8]` GC header, callee saves, and profiler hook.
/// A counted frame whose GC slot count the GC walkers could not scan fails the compile (`xa-frame-slots-check`).
[[nodiscard]] AlVal xa_be_a64_emit_prologue_opts(auto fn_lbl, auto aliases, auto noguard_p, auto fr, auto st) {
  const auto counted_p = xa_be_a64_fr_counted_p(fr);
  const auto frameless_p = xa_be_a64_fr_frameless_p(fr);
  const auto n_tot = xa_be_a64_fr_n_tot(fr);
  const auto saved_roots = xa_be_a64_fr_saved_roots(fr);
  const auto k_roots = xa_list_len(saved_roots);
  const auto tot_below = xa_be_a64_fr_tot_below(fr);
  const auto sb_p = al_and(
    (!al_truthy(noguard_p)),
    [&]() -> AlVal {
      return xa_cmod_sandbox_p(al_nth(int64_t{2}, st));
    }
  );
  [[maybe_unused]] const auto _sb_fchk = [&]() -> AlVal {
    if (al_truthy(sb_p) && (tot_below > int64_t{32768})) {
      throw std::runtime_error(al_str("Sandbox frame size limit exceeded"));
    } else {
      return true;
    }
  }();
  [[maybe_unused]] const auto _gc_fchk = al_if(al_truthy(counted_p), [&]() { return xa_frame_slots_check(n_tot); }, [&]() { return int64_t{0}; });
  const auto st0 = xa_be_a64_emit_entry_aliases(
    aliases,
    xa_be_a64_emit(al_list(al_sym("lbl"), fn_lbl), st)
  );
  const auto st1a = [&]() -> AlVal {
    if (al_truthy(noguard_p)) {
      return st0;
    } else {
      return xa_be_a64_emit_stack_guard(
        al_if(al_truthy(frameless_p), [&]() { return int64_t{0}; }, [&]() { return al_fx_add(tot_below, int64_t{16}); }),
        st0
      );
    }
  }();
  const auto st1 = al_if(al_truthy(sb_p), [&]() { return xa_be_a64_emit_sb_fuel(st1a); }, [&]() { return st1a; });
  if (al_truthy(frameless_p)) {
    return st1;
  } else {
    const auto st2a = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
        al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}), _x_th_2);
      return xa_be_a64_sub_sp(tot_below, _x_th_3);
    }();
    const auto st3 = [&]() -> AlVal {
      if (al_truthy(counted_p)) {
        [[maybe_unused]] const auto _x_th_1 = st2a;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_save_counted_gc(saved_roots, k_roots, n_tot, _x_th_1);
        return xa_be_a64_save_raw_pairs(al_sym("x"), xa_be_a64_fr_saved_rawsave(fr), _x_th_2);
      } else {
        const auto all_x = xa_append_fast(xa_be_a64_fr_saved_raw_offs(fr), xa_be_a64_fr_saved_rawsave(fr));
        if (al_is_pair(all_x) &&
          (al_tail(al_head(all_x)) == int64_t{-16}) &&
          ((xa_list_len(all_x) & int64_t{1}) == int64_t{1})) {
          const auto s2 = xa_be_a64_emit(
            al_list(
              al_sym("stp-off"),
              xa_be_a64_gpr_id(al_head(al_head(all_x))),
              int64_t{31},
              int64_t{29},
              int64_t{-2}
            ),
            st2a
          );
          return xa_be_a64_save_raw_pairs(al_sym("x"), al_tail(all_x), s2);
        } else {
          return xa_be_a64_save_raw_pairs(
            al_sym("x"),
            all_x,
            xa_be_a64_emit(al_list(al_sym("stur-x"), int64_t{31}, int64_t{29}, int64_t{-8}), st2a)
          );
        }
      }
    }();
    [[maybe_unused]] const auto _x_th_1 = st3;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_save_raw_pairs(al_sym("d"), xa_be_a64_fr_saved_fpsave(fr), _x_th_1);
    return xa_be_a64_emit_prof_entry(fr, _x_th_2);
  }
}

/// Restore callee-saved GC/raw/FP registers and tear down the AArch64 frame (`mov sp, x29; ldp x29, x30`).
[[nodiscard]] AlVal xa_be_a64_emit_epilogue(auto fr, auto st) {
  if (al_truthy(xa_be_a64_fr_frameless_p(fr))) {
    return st;
  } else {
    const auto gpr_pairs = xa_append_fast(
      al_if(al_truthy(xa_be_a64_fr_counted_p(fr)), [&]() { return xa_be_a64_root_reg_offs(xa_be_a64_fr_saved_roots(fr), int64_t{0}, nullptr); }, [&]() { return xa_be_a64_fr_saved_raw_offs(fr); }),
      xa_be_a64_fr_saved_rawsave(fr)
    );
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_restore_raw_pairs(al_sym("x"), gpr_pairs, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_restore_raw_pairs(al_sym("d"), xa_be_a64_fr_saved_fpsave(fr), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("mov-rr"), int64_t{31}, int64_t{29}), _x_th_3);
    return xa_be_a64_emit(
      al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
      _x_th_4
    );
  }
}

/// Bounds-check an overflow parameter/argument slot against the 1024-qword `[x28 + 512..]` buffer.
[[nodiscard]] AlVal xa_be_a64_extra_arg_slot_ok_p(auto eidx, auto rk) {
  const auto nq = (al_eq(rk, al_sym("simd")) ? int64_t{2} : int64_t{1});
  return (al_fx_add(eidx, nq) <= int64_t{1024});
}

/// Split incoming parameters into AAPCS64 register parcopy pairs (8 GPR, 8 FPR) and `[x28 + 512..]` overflow loads.
[[nodiscard]] AlVal xa_be_a64_entry_param_split(auto params, auto gidx, auto fidx, auto eidx, auto loc_map, auto vmap, auto live_m, auto target, auto reg_pairs, auto extras) {
  if (al_is_null(params)) {
    if (eidx > int64_t{1024}) {
      throw std::runtime_error(al_str(al_cat("A64 entry extra-args overflow: max 1024 qwords, got ", al_str(eidx))));
    } else {
      return al_list(al_reverse(reg_pairs), al_reverse(extras), (eidx > int64_t{0}));
    }
  } else {
    const auto p = al_head(params);
    const auto pname = xa_air_v_param_name(p);
    const auto pty = xa_air_v_param_type(p);
    const auto rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(pty));
    const auto fp_or_simd = (al_eq(rk, al_sym("fp")) || al_eq(rk, al_sym("simd")));
    const auto simd_p = al_eq(rk, al_sym("simd"));
    const auto vh = xa_air_ra_vmap_get(vmap, pname);
    const auto vid = al_if(al_is_null(vh), [&]() { return int64_t{-1}; }, [&]() { return vh; });
    const auto live_p = ((vid >= int64_t{0}) && al_has(live_m, vid));
    const auto loc_raw = al_if((!al_truthy(live_p)), [&]() { return nullptr; }, [&]() { return xa_be_a64_ra_loc(loc_map, vid); });
    const auto loc = al_if(((!al_is_null(loc_raw)) && al_truthy(simd_p) && al_truthy(xa_air_ra_raw_slot_p(loc_raw))), [&]() { return al_list(al_sym("simd-slot"), al_nth(int64_t{1}, loc_raw)); }, [&]() { return loc_raw; });
    const auto targs = xa_air_ra_tgt_args(target);
    const auto tfp = xa_air_ra_tgt_fp(target);
    if (al_truthy(fp_or_simd)) {
      if (al_truthy(xa_air_int_fp_arg_reg_p(nullptr, fidx))) {
        return xa_be_a64_entry_param_split(
          al_tail(params),
          gidx,
          al_fx_add(fidx, int64_t{1}),
          eidx,
          loc_map,
          vmap,
          live_m,
          target,
          al_if(al_is_null(loc), [&]() { return reg_pairs; }, [&]() { return al_cons(al_cons(loc, al_nth(fidx, tfp)), reg_pairs); }),
          extras
        );
      } else {
        const auto next_eidx = al_fx_add(eidx, (al_truthy(simd_p) ? int64_t{2} : int64_t{1}));
        if (!(al_truthy(xa_be_a64_extra_arg_slot_ok_p(eidx, rk)))) {
          throw std::runtime_error(al_str(al_cat("A64 entry extra-args overflow at slot ", al_str(eidx))));
        } else {
          return xa_be_a64_entry_param_split(
            al_tail(params),
            gidx,
            al_fx_add(fidx, int64_t{1}),
            next_eidx,
            loc_map,
            vmap,
            live_m,
            target,
            reg_pairs,
            al_if(al_is_null(loc), [&]() { return extras; }, [&]() { return al_cons(al_list(eidx, rk, loc), extras); })
          );
        }
      }
    } else if (gidx < int64_t{8}) {
      return xa_be_a64_entry_param_split(
        al_tail(params),
        al_fx_add(gidx, int64_t{1}),
        fidx,
        eidx,
        loc_map,
        vmap,
        live_m,
        target,
        al_if(al_is_null(loc), [&]() { return reg_pairs; }, [&]() { return al_cons(al_cons(loc, al_nth(gidx, targs)), reg_pairs); }),
        extras
      );
    } else {
      if (!(al_truthy(xa_be_a64_extra_arg_slot_ok_p(eidx, al_sym("gpr"))))) {
        throw std::runtime_error(al_str(al_cat("A64 entry extra-args overflow at slot ", al_str(eidx))));
      } else {
        return xa_be_a64_entry_param_split(
          al_tail(params),
          al_fx_add(gidx, int64_t{1}),
          fidx,
          al_fx_add(eidx, int64_t{1}),
          loc_map,
          vmap,
          live_m,
          target,
          reg_pairs,
          al_if(al_is_null(loc), [&]() { return extras; }, [&]() { return al_cons(al_list(eidx, rk, loc), extras); })
        );
      }
    }
  }
}

/// Load each overflow parameter from `[x28 + 512 + 8*eidx]` into its allocated GPR, FPR, or stack slot.
[[nodiscard]] AlVal xa_be_a64_load_extra_params_loop(auto extras, auto fr, auto st) {
  if (al_is_null(extras)) {
    return st;
  } else {
    const auto it = al_head(extras);
    const auto eidx = al_nth(int64_t{0}, it);
    const auto rk = al_nth(int64_t{1}, it);
    [[maybe_unused]] const auto _chk = [&]() -> AlVal {
      if (al_truthy(xa_be_a64_extra_arg_slot_ok_p(eidx, rk))) {
        return nullptr;
      } else {
        throw std::runtime_error(al_str(al_cat("A64 callee extra-args overflow at slot ", al_str(eidx))));
      }
    }();
    const auto xloc = xa_be_a64_resolve_loc_typed(al_nth(int64_t{2}, it), al_eq(rk, al_sym("simd")), fr);
    const auto off = al_fx_add(int64_t{512}, al_fx_mul(int64_t{8}, eidx));
    const auto st1 = [&]() -> AlVal {
      if (al_eq(rk, al_sym("simd"))) {
        if (al_eq(al_head(xloc), al_sym("fpr"))) {
          return xa_be_a64_emit_load_off(al_sym("q"), al_tail(xloc), int64_t{28}, off, int64_t{17}, st);
        } else {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(
            al_sym("q"),
            int64_t{30},
            int64_t{28},
            off,
            int64_t{17},
            _x_th_1
          );
          return xa_be_a64_store_fpr(xloc, int64_t{30}, fr, _x_th_2);
        }
      } else if (al_eq(rk, al_sym("fp"))) {
        if (al_eq(al_head(xloc), al_sym("fpr"))) {
          return xa_be_a64_emit_load_off(al_sym("d"), al_tail(xloc), int64_t{28}, off, int64_t{17}, st);
        } else {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(
            al_sym("x"),
            int64_t{16},
            int64_t{28},
            off,
            int64_t{17},
            _x_th_1
          );
          return xa_be_a64_store_gpr(xloc, int64_t{16}, _x_th_2);
        }
      } else if (al_eq(al_head(xloc), al_sym("gpr"))) {
        return xa_be_a64_emit_load_off(al_sym("x"), al_tail(xloc), int64_t{28}, off, int64_t{17}, st);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(
          al_sym("x"),
          int64_t{16},
          int64_t{28},
          off,
          int64_t{17},
          _x_th_1
        );
        return xa_be_a64_store_gpr(xloc, int64_t{16}, _x_th_2);
      }
    }();
    return xa_be_a64_load_extra_params_loop(al_tail(extras), fr, st1);
  }
}

/// Load overflow parameters (>8 GPR / >8 FPR) and clear `[x28 + 200]` (`extra-argc`) via XZR store.
[[nodiscard]] AlVal xa_be_a64_load_extra_params(auto has_extra_p, auto extras, auto fr, auto st) {
  if (!al_truthy(has_extra_p)) {
    return st;
  } else {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_extra_params_loop(extras, fr, _x_th_1);
    return xa_be_a64_emit(
      al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{200}),
      _x_th_2
    );
  }
}

/// Build entry parcopy pairs capturing closure-self from `x9` for live `l.clo.self` vregs.
[[nodiscard]] AlVal xa_be_a64_clo_self_pairs(auto vids, auto loc_map, auto live_m, auto acc) {
  if (al_is_null(vids)) {
    return al_reverse(acc);
  } else {
    const auto vid = al_head(vids);
    const auto live_p = al_has(live_m, vid);
    const auto lh = al_if(al_truthy(live_p), [&]() { return xa_be_a64_ra_loc(loc_map, vid); }, [&]() { return nullptr; });
    return xa_be_a64_clo_self_pairs(
      al_tail(vids),
      loc_map,
      live_m,
      al_if(al_is_null(lh), [&]() { return acc; }, [&]() { return al_cons(al_cons(lh, "x9"), acc); })
    );
  }
}

/// Resolve and emit cycle-free entry parameter and `x9` closure-self copies plus overflow parameter loads.
[[nodiscard]] AlVal xa_be_a64_emit_entry_params(auto air_fn, auto ra_res, auto loc_map, auto vmap, auto fr, auto target, auto clo_self_vids, auto st) {
  if (al_truthy(xa_air_int_fn_v2_p(air_fn))) {
    return xa_be_a64_emit_entry_params_v2(
      air_fn,
      ra_res,
      loc_map,
      vmap,
      fr,
      target,
      clo_self_vids,
      st
    );
  } else {
    const auto params = xa_air_fn_params(air_fn);
    const auto live_m = xa_be_a64_fr_live_m(fr);
    const auto sp = xa_be_a64_entry_param_split(
      params,
      int64_t{0},
      int64_t{0},
      int64_t{0},
      loc_map,
      vmap,
      live_m,
      target,
      nullptr,
      nullptr
    );
    const auto clo_pairs = xa_be_a64_clo_self_pairs(clo_self_vids, loc_map, live_m, nullptr);
    const auto reg_pairs = xa_append_fast(al_nth(int64_t{0}, sp), clo_pairs);
    const auto extras = al_nth(int64_t{1}, sp);
    const auto has_extra_p = al_nth(int64_t{2}, sp);
    const auto movs = xa_be_a64_resolve_parcopy_fast(reg_pairs);
    if (al_is_pair(movs) && al_eq(al_head(movs), al_sym("err"))) {
      throw std::runtime_error(al_str(al_cat("A64 entry parcopy error: ", al_nth(int64_t{1}, movs))));
    } else {
      const auto st1 = xa_be_a64_emit_parcopy_movs(movs, fr, st);
      return xa_be_a64_load_extra_params(has_extra_p, extras, fr, st1);
    }
  }
}

/// Dispatch AArch64 entry parameter emission, honoring Wave 4A-3 `"leaf-c-abi"` classifier plans in `data-map`.
[[nodiscard]] AlVal xa_be_a64_emit_entry_params_dm(auto air_fn, auto ra_res, auto loc_map, auto vmap, auto fr, auto target, auto clo_self_vids, auto data_map, auto st) {
  const auto plan = xa_be_leaf_c_abi_plan(data_map);
  if (!al_is_null(plan)) {
    return xa_be_a64_emit_entry_params_leaf_c_abi(
      air_fn,
      ra_res,
      loc_map,
      vmap,
      fr,
      target,
      clo_self_vids,
      plan,
      st
    );
  } else {
    return xa_be_a64_emit_entry_params(
      air_fn,
      ra_res,
      loc_map,
      vmap,
      fr,
      target,
      clo_self_vids,
      st
    );
  }
}

/// Width wrapping on GPR
/// Narrow and sign- or zero-extend a GPR via `sbfm`/`ubfm`/`and-bm` for i8, i16, i32, and b1 widths.
[[nodiscard]] AlVal xa_be_a64_wrap_reg_width(auto reg, auto wty, auto signed_p, auto st) {
  if (al_equal(wty, "i8")) {
    return xa_be_a64_emit(
      al_list(
        (al_truthy(signed_p) ? al_sym("sbfm") : al_sym("ubfm")),
        reg,
        reg,
        int64_t{0},
        int64_t{7}
      ),
      st
    );
  } else if (al_equal(wty, "i16")) {
    return xa_be_a64_emit(
      al_list(
        (al_truthy(signed_p) ? al_sym("sbfm") : al_sym("ubfm")),
        reg,
        reg,
        int64_t{0},
        int64_t{15}
      ),
      st
    );
  } else if (al_equal(wty, "i32")) {
    return xa_be_a64_emit(
      al_list(
        (al_truthy(signed_p) ? al_sym("sbfm") : al_sym("ubfm")),
        reg,
        reg,
        int64_t{0},
        int64_t{31}
      ),
      st
    );
  } else if (al_equal(wty, "b1")) {
    return xa_be_a64_emit(al_list(al_sym("and-bm"), reg, reg, int64_t{0}, int64_t{0}), st);
  } else {
    return st;
  }
}

/// Return `k` in `1..59` when fixnum `v` equals `2^k`, else `-1`.
// local
[[nodiscard]] int64_t xa_be_a64_pow2_shift_loop(int64_t v, int64_t k) {
  if (v == int64_t{1}) {
    return k;
  } else if (k >= int64_t{59}) {
    return int64_t{-1};
  } else {
    return xa_be_a64_pow2_shift_loop(al_shr(v, int64_t{1}), al_fx_add(k, int64_t{1}));
  }
}

/// Return exact shift count `k` in `1..59` when integer `c` is an exact power of two `2^k`, else `-1`.
[[nodiscard]] int64_t xa_be_a64_imm_pow2_k(auto c) {
  if (al_is_int(c) &&
    (!al_is_f64(c)) &&
    (c >= int64_t{2}) &&
    (c <= int64_t{576460752303423488LL}) &&
    ((c & al_fx_sub(c, int64_t{1})) == int64_t{0})) {
    return xa_be_a64_pow2_shift_loop(al_narrow<int64_t>(c), int64_t{0});
  } else {
    return int64_t{-1};
  }
}

/// Emit a single-instruction ARMv8 strength-reduced multiply by `imm` (`0`, `±1`, `2^k`, `2^k+1`, `1-2^k`), or return nil.
// local
[[nodiscard]] AlVal xa_be_a64_try_mul_imm(auto r_d, auto ra, auto imm, auto st) {
  if (al_equal(imm, int64_t{0})) {
    return xa_be_a64_emit(al_list(al_sym("movz"), r_d, int64_t{0}, int64_t{0}), st);
  } else if (al_equal(imm, int64_t{1})) {
    if (r_d == ra) {
      return st;
    } else {
      return xa_be_a64_emit(al_list(al_sym("mov-rr"), r_d, ra), st);
    }
  } else if (al_equal(imm, int64_t{-1})) {
    return xa_be_a64_emit(al_list(al_sym("neg-r"), r_d, ra), st);
  } else {
    const auto k0 = xa_be_a64_imm_pow2_k(imm);
    if (k0 > int64_t{0}) {
      return xa_be_a64_emit(
        al_list(al_sym("ubfm"), r_d, ra, al_fx_sub(int64_t{64}, k0), al_fx_sub(int64_t{63}, k0)),
        st
      );
    } else {
      const auto k1 = al_if((imm > int64_t{2}), [&]() { return xa_be_a64_imm_pow2_k((imm - int64_t{1})); }, [&]() { return int64_t{-1}; });
      if (k1 > int64_t{0}) {
        return xa_be_a64_emit(al_list(al_sym("add-r-lsl"), r_d, ra, ra, k1), st);
      } else {
        const auto k2 = al_if((imm < int64_t{-1}), [&]() { return xa_be_a64_imm_pow2_k((int64_t{1} - imm)); }, [&]() { return int64_t{-1}; });
        if (k2 > int64_t{0}) {
          return xa_be_a64_emit(al_list(al_sym("sub-r-lsl"), r_d, ra, ra, k2), st);
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Emit 2-instruction 24-bit `add-i12 + add-i` / `sub-i12 + sub-i` when `|imm|` in `(65535, 16777215]` avoids 3-insn `movz+movk+add`.
// local
[[nodiscard]] AlVal xa_be_a64_try_addsub24(auto kind, auto r_d, auto ra, auto imm, auto st) {
  const auto neg_p = (imm < int64_t{0});
  const auto mag = al_if(al_truthy(neg_p), [&]() { return (int64_t{0} - imm); }, [&]() { return imm; });
  if ((mag > int64_t{65535}) &&
    (mag <= int64_t{16777215}) &&
    (!(al_mod(mag, int64_t{4096}) == int64_t{0}))) {
    const auto sub_p = al_if(al_eq(kind, al_sym("add")), [&]() { return neg_p; }, [&]() { return (!al_truthy(neg_p)); });
    const auto hi = al_div(mag, int64_t{4096});
    const auto lo = al_mod(mag, int64_t{4096});
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
      al_list((al_truthy(sub_p) ? al_sym("sub-i12") : al_sym("add-i12")), r_d, ra, hi),
      _x_th_1
    );
    return xa_be_a64_emit(
      al_list((al_truthy(sub_p) ? al_sym("sub-i") : al_sym("add-i")), r_d, r_d, lo),
      _x_th_2
    );
  } else {
    return nullptr;
  }
}

/// Helper for 3-address GPR ALU
/// Lower 3-address GPR ALU ops (`l.add/sub/mul/and/or/xor`), exploiting commuted immediates,
/// 12-bit/shifted/24-bit ADD/SUB immediates, 1-insn MUL strength reduction, and ARMv8 bitmask encodings.
[[nodiscard]] AlVal xa_be_a64_emit_alu_gpr(auto rr_op, auto kind, auto dst_xloc, auto op_a, auto op_b, auto dty, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto swap_p = (al_eq(xa_air_v_op_tag(op_a), al_sym("imm-i")) &&
    (!(al_eq(xa_air_v_op_tag(op_b), al_sym("imm-i")))) &&
    (al_eq(kind, al_sym("add")) ||
      al_eq(kind, al_sym("mul")) ||
      al_eq(kind, al_sym("and")) ||
      al_eq(kind, al_sym("or")) ||
      al_eq(kind, al_sym("xor"))));
  const auto lhs = al_if(al_truthy(swap_p), [&]() { return op_b; }, [&]() { return op_a; });
  const auto rhs = al_if(al_truthy(swap_p), [&]() { return op_a; }, [&]() { return op_b; });
  const auto l_var_p = al_eq(xa_air_v_op_tag(lhs), al_sym("var"));
  const auto r_var_p = al_eq(xa_air_v_op_tag(rhs), al_sym("var"));
  const auto l_xloc = al_if(al_truthy(l_var_p), [&]() { return xa_be_a64_vreg_loc(xa_air_v_op_arg1(lhs), loc_map, vmap, fr); }, [&]() { return nullptr; });
  const auto r_xloc = al_if(al_truthy(r_var_p), [&]() { return xa_be_a64_vreg_loc(xa_air_v_op_arg1(rhs), loc_map, vmap, fr); }, [&]() { return nullptr; });
  const auto dg = xa_be_a64_op_gpr_id(dst_xloc);
  const auto lg = al_if(al_truthy(l_var_p), [&]() { return xa_be_a64_op_gpr_id(l_xloc); }, [&]() { return int64_t{-1}; });
  const auto rg = al_if(al_truthy(r_var_p), [&]() { return xa_be_a64_op_gpr_id(r_xloc); }, [&]() { return int64_t{-1}; });
  const auto r_imm_p = al_eq(xa_air_v_op_tag(rhs), al_sym("imm-i"));
  const auto r_imm = al_if(al_truthy(r_imm_p), [&]() { return xa_air_v_op_arg1(rhs); }, [&]() { return int64_t{0}; });
  const auto is_addsub = (al_eq(kind, al_sym("add")) || al_eq(kind, al_sym("sub")));
  const auto as_imm = [&]() -> AlVal {
    if (!(al_truthy(r_imm_p) && al_truthy(is_addsub))) {
      return nullptr;
    } else if ((r_imm >= int64_t{0}) && (r_imm <= int64_t{4095})) {
      return al_cons((al_eq(kind, al_sym("add")) ? al_sym("add-i") : al_sym("sub-i")), r_imm);
    } else if ((r_imm < int64_t{0}) && (r_imm >= int64_t{-4095})) {
      return al_cons((al_eq(kind, al_sym("add")) ? al_sym("sub-i") : al_sym("add-i")), (int64_t{0} - r_imm));
    } else if ((r_imm > int64_t{0}) &&
      (r_imm <= int64_t{16773120}) &&
      (al_mod(r_imm, int64_t{4096}) == int64_t{0})) {
      return al_cons((al_eq(kind, al_sym("add")) ? al_sym("add-i12") : al_sym("sub-i12")), al_div(r_imm, int64_t{4096}));
    } else if ((r_imm < int64_t{0}) &&
      (r_imm >= int64_t{-16773120}) &&
      (al_mod((int64_t{0} - r_imm), int64_t{4096}) == int64_t{0})) {
      return al_cons((al_eq(kind, al_sym("add")) ? al_sym("sub-i12") : al_sym("add-i12")), al_div((int64_t{0} - r_imm), int64_t{4096}));
    } else {
      return nullptr;
    }
  }();
  const auto bm = [&]() -> AlVal {
    if (al_truthy(r_imm_p) &&
      (al_eq(kind, al_sym("and")) || al_eq(kind, al_sym("or")) || al_eq(kind, al_sym("xor")))) {
      return xa_be_a64_encode_bitmask(r_imm);
    } else {
      return nullptr;
    }
  }();
  const auto r_d = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
  if (al_eq(kind, al_sym("sub")) &&
    al_eq(xa_air_v_op_tag(lhs), al_sym("imm-i")) &&
    al_equal(xa_air_v_op_arg1(lhs), int64_t{0})) {
    const auto rb = al_if((rg >= int64_t{0}), [&]() { return rg; }, [&]() { return r_d; });
    [[maybe_unused]] const auto _x_th_1 = al_if((rg >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_gpr(rhs, r_d, loc_map, vmap, fr, nullptr, data_map, st); });
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("neg-r"), r_d, rb), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_wrap_reg_width(r_d, dty, true, _x_th_2);
    return xa_be_a64_store_gpr(dst_xloc, r_d, _x_th_3);
  } else if (al_eq(kind, al_sym("xor")) && al_truthy(r_imm_p) && al_equal(r_imm, int64_t{-1})) {
    const auto ra = al_if((lg >= int64_t{0}), [&]() { return lg; }, [&]() { return int64_t{16}; });
    [[maybe_unused]] const auto _x_th_1 = al_if((lg >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_gpr(lhs, ra, loc_map, vmap, fr, nullptr, data_map, st); });
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("mvn-r"), r_d, ra), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_wrap_reg_width(r_d, dty, true, _x_th_2);
    return xa_be_a64_store_gpr(dst_xloc, r_d, _x_th_3);
  } else if (al_truthy(is_addsub) &&
    al_truthy(r_imm_p) &&
    al_equal(r_imm, int64_t{0}) &&
    (!(al_equal(dty, "i8") || al_equal(dty, "i16") || al_equal(dty, "i32") || al_equal(dty, "b1")))) {
    return xa_be_a64_move_op_to_xloc(dst_xloc, lhs, loc_map, vmap, fr, nullptr, data_map, st);
  } else if (!al_is_null(as_imm)) {
    const auto ra = al_if((lg >= int64_t{0}), [&]() { return lg; }, [&]() { return int64_t{16}; });
    [[maybe_unused]] const auto _x_th_1 = al_if((lg >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_gpr(lhs, ra, loc_map, vmap, fr, nullptr, data_map, st); });
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_head(as_imm), r_d, ra, al_tail(as_imm)), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_wrap_reg_width(r_d, dty, true, _x_th_2);
    return xa_be_a64_store_gpr(dst_xloc, r_d, _x_th_3);
  } else if (al_truthy(is_addsub) &&
    al_truthy(r_imm_p) &&
    al_truthy([&]() -> AlVal {
      const auto mag = al_if((r_imm < int64_t{0}), [&]() { return (int64_t{0} - r_imm); }, [&]() { return r_imm; });
      return ((mag >= int64_t{65536}) &&
        (mag <= int64_t{16777215}) &&
        (!(al_mod(mag, int64_t{4096}) == int64_t{0})));
    }())) {
    const auto ra = al_if((lg >= int64_t{0}), [&]() { return lg; }, [&]() { return int64_t{16}; });
    const auto s0 = al_if((lg >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_gpr(lhs, ra, loc_map, vmap, fr, nullptr, data_map, st); });
    [[maybe_unused]] const auto _x_th_1 = xa_be_a64_try_addsub24(kind, r_d, ra, r_imm, s0);
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_wrap_reg_width(r_d, dty, true, _x_th_1);
    return xa_be_a64_store_gpr(dst_xloc, r_d, _x_th_2);
  } else if (al_eq(kind, al_sym("mul")) && al_truthy(r_imm_p) && al_equal(r_imm, int64_t{0})) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("movz"), r_d, int64_t{0}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_wrap_reg_width(r_d, dty, true, _x_th_2);
    return xa_be_a64_store_gpr(dst_xloc, r_d, _x_th_3);
  } else if (al_eq(kind, al_sym("mul")) &&
    al_truthy(r_imm_p) &&
    al_truthy([&]() -> AlVal {
      const auto ra = al_if((lg >= int64_t{0}), [&]() { return lg; }, [&]() { return int64_t{16}; });
      [[maybe_unused]] const auto _x_th_1 = al_if((lg >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_gpr(lhs, ra, loc_map, vmap, fr, nullptr, data_map, st); });
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_try_mul_imm(r_d, ra, r_imm, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_is_null(_x_th_2);
      return (!al_truthy(_x_th_3));
    }())) {
    const auto ra = al_if((lg >= int64_t{0}), [&]() { return lg; }, [&]() { return int64_t{16}; });
    const auto s0 = al_if((lg >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_gpr(lhs, ra, loc_map, vmap, fr, nullptr, data_map, st); });
    [[maybe_unused]] const auto _x_th_1 = xa_be_a64_try_mul_imm(r_d, ra, r_imm, s0);
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_wrap_reg_width(r_d, dty, true, _x_th_1);
    return xa_be_a64_store_gpr(dst_xloc, r_d, _x_th_2);
  } else if (!al_is_null(bm)) {
    const auto ra = al_if((lg >= int64_t{0}), [&]() { return lg; }, [&]() { return int64_t{16}; });
    const auto base_bm = [&]() -> AlVal {
      const auto xar_case_k = kind;
      if (al_equal(xar_case_k, al_sym("and"))) {
        return al_sym("and-bm");
      } else if (al_equal(xar_case_k, al_sym("or"))) {
        return al_sym("orr-bm");
      } else {
        return al_sym("eor-bm");
      }
    }();
    const auto bm_op = al_if((al_nth(int64_t{0}, bm) == int64_t{1}), [&]() { return base_bm; }, [&]() { return xa_be_a64_bm0_op(base_bm); });
    [[maybe_unused]] const auto _x_th_1 = al_if((lg >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_gpr(lhs, ra, loc_map, vmap, fr, nullptr, data_map, st); });
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
      al_list(bm_op, r_d, ra, al_nth(int64_t{1}, bm), al_nth(int64_t{2}, bm)),
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_wrap_reg_width(r_d, dty, true, _x_th_2);
    return xa_be_a64_store_gpr(dst_xloc, r_d, _x_th_3);
  } else if ((lg >= int64_t{0}) && (rg >= int64_t{0})) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(rr_op, r_d, lg, rg), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_wrap_reg_width(r_d, dty, true, _x_th_2);
    return xa_be_a64_store_gpr(dst_xloc, r_d, _x_th_3);
  } else if (lg >= int64_t{0}) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(rhs, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(rr_op, r_d, lg, int64_t{16}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_wrap_reg_width(r_d, dty, true, _x_th_3);
    return xa_be_a64_store_gpr(dst_xloc, r_d, _x_th_4);
  } else if (rg >= int64_t{0}) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(lhs, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(rr_op, r_d, int64_t{16}, rg), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_wrap_reg_width(r_d, dty, true, _x_th_3);
    return xa_be_a64_store_gpr(dst_xloc, r_d, _x_th_4);
  } else {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(lhs, int64_t{17}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_load_op_gpr(rhs, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(rr_op, r_d, int64_t{17}, int64_t{16}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_a64_wrap_reg_width(r_d, dty, true, _x_th_4);
    return xa_be_a64_store_gpr(dst_xloc, r_d, _x_th_5);
  }
}

/// Overflow & Carry arithmetic: sets res_dst and NZCV; optionally materializes flag_dst
[[nodiscard]] AlVal xa_be_a64_emit_alu_ovf_core(auto op_kind, auto d_res, auto d_flag, auto mat_flag_p, auto op_a, auto op_b, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto dg = xa_be_a64_op_gpr_id(d_res);
  const auto fg = al_if(al_truthy(mat_flag_p), [&]() { return xa_be_a64_op_gpr_id(d_flag); }, [&]() { return int64_t{0}; });
  const auto is_mul = al_eq(op_kind, al_sym("mul-ovf"));
  const auto comm_p = al_and(
    al_or(
      is_mul,
      [&]() -> AlVal {
        return (al_eq(op_kind, al_sym("add-ovf")) || al_eq(op_kind, al_sym("add-c")));
      }
    ),
    [&]() -> AlVal {
      return (al_eq(xa_air_v_op_tag(op_a), al_sym("imm-i")) &&
        (!(al_eq(xa_air_v_op_tag(op_b), al_sym("imm-i")))));
    }
  );
  const auto lhs = al_if(al_truthy(comm_p), [&]() { return op_b; }, [&]() { return op_a; });
  const auto rhs = al_if(al_truthy(comm_p), [&]() { return op_a; }, [&]() { return op_b; });
  const auto a_var_p = al_eq(xa_air_v_op_tag(lhs), al_sym("var"));
  const auto b_var_p = al_eq(xa_air_v_op_tag(rhs), al_sym("var"));
  const auto a_xloc = al_if(al_truthy(a_var_p), [&]() { return xa_be_a64_vreg_loc(xa_air_v_op_arg1(lhs), loc_map, vmap, fr); }, [&]() { return nullptr; });
  const auto b_xloc = al_if(al_truthy(b_var_p), [&]() { return xa_be_a64_vreg_loc(xa_air_v_op_arg1(rhs), loc_map, vmap, fr); }, [&]() { return nullptr; });
  const auto ag = al_if(al_truthy(a_var_p), [&]() { return xa_be_a64_op_gpr_id(a_xloc); }, [&]() { return int64_t{-1}; });
  const auto bg = al_if(al_truthy(b_var_p), [&]() { return xa_be_a64_op_gpr_id(b_xloc); }, [&]() { return int64_t{-1}; });
  const auto cc = [&]() -> AlVal {
    const auto xar_case_k = op_kind;
    if (al_equal(xar_case_k, al_sym("add-ovf")) || al_equal(xar_case_k, al_sym("sub-ovf"))) {
      return "vs";
    } else if (al_equal(xar_case_k, al_sym("add-c"))) {
      return "cs";
    } else if (al_equal(xar_case_k, al_sym("sub-c"))) {
      return "cc";
    } else {
      return "ne";
    }
  }();
  if (!al_truthy(is_mul)) {
    const auto is_add = (al_eq(op_kind, al_sym("add-ovf")) || al_eq(op_kind, al_sym("add-c")));
    const auto is_ovf = (al_eq(op_kind, al_sym("add-ovf")) || al_eq(op_kind, al_sym("sub-ovf")));
    const auto b_imm_p = al_eq(xa_air_v_op_tag(rhs), al_sym("imm-i"));
    const auto b_imm = al_if(al_truthy(b_imm_p), [&]() { return xa_air_v_op_arg1(rhs); }, [&]() { return int64_t{0}; });
    const auto imm_pair = [&]() -> AlVal {
      if (!al_truthy(b_imm_p)) {
        return nullptr;
      } else if ((b_imm >= int64_t{0}) && (b_imm <= int64_t{4095})) {
        return al_cons((al_truthy(is_add) ? al_sym("adds-i") : al_sym("subs-i")), b_imm);
      } else if (al_truthy(is_ovf) && (b_imm < int64_t{0}) && (b_imm >= int64_t{-4095})) {
        return al_cons((al_eq(op_kind, al_sym("add-ovf")) ? al_sym("subs-i") : al_sym("adds-i")), (int64_t{0} - b_imm));
      } else if ((b_imm > int64_t{0}) &&
        (b_imm <= int64_t{16773120}) &&
        (al_mod(b_imm, int64_t{4096}) == int64_t{0})) {
        return al_cons((al_truthy(is_add) ? al_sym("adds-i12") : al_sym("subs-i12")), al_div(b_imm, int64_t{4096}));
      } else if (al_truthy(is_ovf) &&
        (b_imm < int64_t{0}) &&
        (b_imm >= int64_t{-16773120}) &&
        (al_mod((int64_t{0} - b_imm), int64_t{4096}) == int64_t{0})) {
        return al_cons((al_eq(op_kind, al_sym("add-ovf")) ? al_sym("subs-i12") : al_sym("adds-i12")), al_div((int64_t{0} - b_imm), int64_t{4096}));
      } else {
        return nullptr;
      }
    }();
    const auto rr_op = (al_truthy(is_add) ? al_sym("adds-r") : al_sym("subs-r"));
    const auto r_res = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
    const auto st1 = [&]() -> AlVal {
      if (!al_is_null(imm_pair)) {
        const auto ra = al_if((ag >= int64_t{0}), [&]() { return ag; }, [&]() { return int64_t{16}; });
        [[maybe_unused]] const auto _x_th_1 = al_if((ag >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_gpr(lhs, ra, loc_map, vmap, fr, nullptr, data_map, st); });
        return xa_be_a64_emit(al_list(al_head(imm_pair), r_res, ra, al_tail(imm_pair)), _x_th_1);
      } else if ((ag >= int64_t{0}) && (bg >= int64_t{0})) {
        return xa_be_a64_emit(al_list(rr_op, r_res, ag, bg), st);
      } else if (ag >= int64_t{0}) {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(rhs, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
        return xa_be_a64_emit(al_list(rr_op, r_res, ag, int64_t{16}), _x_th_2);
      } else if (bg >= int64_t{0}) {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(lhs, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
        return xa_be_a64_emit(al_list(rr_op, r_res, int64_t{16}, bg), _x_th_2);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(lhs, int64_t{17}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_a64_load_op_gpr(rhs, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, _x_th_2);
        return xa_be_a64_emit(al_list(rr_op, r_res, int64_t{17}, int64_t{16}), _x_th_3);
      }
    }();
    const auto st2 = al_if((dg < int64_t{0}), [&]() { return xa_be_a64_store_gpr(d_res, r_res, st1); }, [&]() { return st1; });
    const auto st3 = [&]() -> AlVal {
      if (!al_truthy(mat_flag_p)) {
        return st2;
      } else {
        const auto r_flg = al_if((fg >= int64_t{0}), [&]() { return fg; }, [&]() { return int64_t{16}; });
        [[maybe_unused]] const auto _x_th_1 = st2;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("cset"), r_flg, cc), _x_th_1);
        return xa_be_a64_store_gpr(d_flag, r_flg, _x_th_2);
      }
    }();
    return al_cons(cc, st3);
  } else {
    return xa_be_a64_emit_mul_ovf_core(
      d_res,
      d_flag,
      mat_flag_p,
      dg,
      fg,
      lhs,
      rhs,
      ag,
      bg,
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  }
}

/// Reverse an AArch64 condition code for swapped comparison operands (`a < b` -> `b > a`), or nil if unknown.
[[nodiscard]] AlVal xa_be_a64_swap_cc(auto cc) {
  if (al_equal(cc, "eq")) {
    return "eq";
  } else if (al_equal(cc, "ne")) {
    return "ne";
  } else if (al_equal(cc, "lt")) {
    return "gt";
  } else if (al_equal(cc, "gt")) {
    return "lt";
  } else if (al_equal(cc, "le")) {
    return "ge";
  } else if (al_equal(cc, "ge")) {
    return "le";
  } else if (al_equal(cc, "lo") || al_equal(cc, "cc")) {
    return "hi";
  } else if (al_equal(cc, "hi")) {
    return "lo";
  } else if (al_equal(cc, "ls")) {
    return "hs";
  } else if (al_equal(cc, "hs") || al_equal(cc, "cs")) {
    return "ls";
  } else {
    return nullptr;
  }
}

/// Check whether an integer immediate encodes directly in a single `cmp-i`/`cmn-i`/`cmp-i12`/`cmn-i12` instruction.
[[nodiscard]] AlVal xa_be_a64_cmp_imm_fits_p(auto v) {
  return (al_is_int(v) &&
    (!al_is_f64(v)) &&
    (((v >= int64_t{-4095}) && (v <= int64_t{4095})) ||
      ((v >= int64_t{-16773120}) &&
        (v <= int64_t{16773120}) &&
        (al_mod(al_if((v < int64_t{0}), [&]() { return (int64_t{0} - v); }, [&]() { return v; }), int64_t{4096}) == int64_t{0}))));
}

/// Emit a single-instruction `cmp-i`/`cmn-i`/`cmp-i12`/`cmn-i12` comparing GPR `rn` with immediate `v`, or nil.
[[nodiscard]] AlVal xa_be_a64_mk_cmp_imm(auto rn, auto v) {
  if ((v >= int64_t{0}) && (v <= int64_t{4095})) {
    return al_list(al_sym("cmp-i"), rn, v);
  } else if ((v < int64_t{0}) && (v >= int64_t{-4095})) {
    return al_list(al_sym("cmn-i"), rn, (int64_t{0} - v));
  } else if ((v > int64_t{0}) && (v <= int64_t{16773120}) && (al_mod(v, int64_t{4096}) == int64_t{0})) {
    return al_list(al_sym("cmp-i12"), rn, al_div(v, int64_t{4096}));
  } else if ((v < int64_t{0}) &&
    (v >= int64_t{-16773120}) &&
    (al_mod((int64_t{0} - v), int64_t{4096}) == int64_t{0})) {
    return al_list(al_sym("cmn-i12"), rn, al_div((int64_t{0} - v), int64_t{4096}));
  } else {
    return nullptr;
  }
}

/// Emit comparison flags for `op-a0` vs `op-b0`, commuting an immediate LHS with swapped condition `cc0`.
[[nodiscard]] AlVal xa_be_a64_emit_cmp_flags_cc(auto cc0, auto forbid, auto op_a0, auto op_b0, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto a_imm0 = al_if(al_eq(xa_air_v_op_tag(op_a0), al_sym("imm-i")), [&]() { return xa_air_v_op_arg1(op_a0); }, [&]() { return nullptr; });
  const auto swap_cc = [&]() -> AlVal {
    if ((!al_is_null(cc0)) &&
      (!al_is_null(a_imm0)) &&
      al_truthy(xa_be_a64_cmp_imm_fits_p(a_imm0)) &&
      al_eq(xa_air_v_op_tag(op_b0), al_sym("var"))) {
      return xa_be_a64_swap_cc(cc0);
    } else {
      return nullptr;
    }
  }();
  const auto cc = al_if(al_is_null(swap_cc), [&]() { return cc0; }, [&]() { return swap_cc; });
  const auto op_a = al_if(al_is_null(swap_cc), [&]() { return op_a0; }, [&]() { return op_b0; });
  const auto op_b = al_if(al_is_null(swap_cc), [&]() { return op_b0; }, [&]() { return op_a0; });
  const auto st1 = xa_be_a64_emit_cmp_flags(forbid, op_a, op_b, loc_map, vmap, fr, data_map, st);
  return al_cons(cc, st1);
}

/// Emit an integer comparison (`cmp-i`/`cmn-i`/`cmp-i12`/`cmn-i12`, or `cmp-r`) into NZCV flags without clobbering live vregs.
[[nodiscard]] AlVal xa_be_a64_emit_cmp_flags([[maybe_unused]] auto forbid, auto op_a, auto op_b, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto a_var_p = al_eq(xa_air_v_op_tag(op_a), al_sym("var"));
  const auto b_var_p = al_eq(xa_air_v_op_tag(op_b), al_sym("var"));
  const auto a_xloc = al_if(al_truthy(a_var_p), [&]() { return xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr); }, [&]() { return nullptr; });
  const auto b_xloc = al_if(al_truthy(b_var_p), [&]() { return xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr); }, [&]() { return nullptr; });
  const auto ag = al_if(al_truthy(a_var_p), [&]() { return xa_be_a64_op_gpr_id(a_xloc); }, [&]() { return int64_t{-1}; });
  const auto bg = al_if(al_truthy(b_var_p), [&]() { return xa_be_a64_op_gpr_id(b_xloc); }, [&]() { return int64_t{-1}; });
  const auto b_imm_p = al_eq(xa_air_v_op_tag(op_b), al_sym("imm-i"));
  const auto b_imm = al_if(al_truthy(b_imm_p), [&]() { return xa_air_v_op_arg1(op_b); }, [&]() { return int64_t{0}; });
  const auto c_imm = [&]() -> AlVal {
    if (al_truthy(b_imm_p) && al_is_int(b_imm) && (!al_is_f64(b_imm))) {
      return xa_be_a64_mk_cmp_imm(
        al_if((ag >= int64_t{0}), [&]() { return ag; }, [&]() { return int64_t{16}; }),
        b_imm
      );
    } else {
      return nullptr;
    }
  }();
  if ((ag >= int64_t{0}) && (!al_is_null(c_imm))) {
    return xa_be_a64_emit(c_imm, st);
  } else if ((ag >= int64_t{0}) && (bg >= int64_t{0})) {
    return xa_be_a64_emit(al_list(al_sym("cmp-r"), ag, bg), st);
  } else if (ag >= int64_t{0}) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(op_b, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
    return xa_be_a64_emit(al_list(al_sym("cmp-r"), ag, int64_t{16}), _x_th_2);
  } else if (!al_is_null(c_imm)) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(op_a, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
    return xa_be_a64_emit(c_imm, _x_th_2);
  } else if (bg >= int64_t{0}) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(op_a, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
    return xa_be_a64_emit(al_list(al_sym("cmp-r"), int64_t{16}, bg), _x_th_2);
  } else {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(op_a, int64_t{17}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_load_op_gpr(op_b, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, _x_th_2);
    return xa_be_a64_emit(al_list(al_sym("cmp-r"), int64_t{17}, int64_t{16}), _x_th_3);
  }
}

/// Emit an integer comparison and materialize a 0/1 boolean via `cset`.
[[nodiscard]] AlVal xa_be_a64_emit_cmp_b1(auto cc, auto d_xloc, auto op_a, auto op_b, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto dg = xa_be_a64_op_gpr_id(d_xloc);
  const auto cres = xa_be_a64_emit_cmp_flags_cc(
    cc,
    al_if((dg >= int64_t{0}), [&]() { return al_list(dg); }, [&]() { return nullptr; }),
    op_a,
    op_b,
    loc_map,
    vmap,
    fr,
    data_map,
    st
  );
  const auto eff_cc = al_head(cres);
  const auto st1 = al_tail(cres);
  const auto r_d = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
  [[maybe_unused]] const auto _x_th_1 = st1;
  [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("cset"), r_d, eff_cc), _x_th_1);
  return xa_be_a64_store_gpr(d_xloc, r_d, _x_th_2);
}

/// Lower shifts with direct GPR sources when no input width normalization is needed.
[[nodiscard]] AlVal xa_be_a64_emit_shift(auto skind, auto dty, auto dst_xloc, auto op_a, auto op_b, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto dg = xa_be_a64_op_gpr_id(dst_xloc);
  const auto r_d = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
  const auto is_shr = al_equal(skind, "shr");
  const auto is_sar = al_equal(skind, "sar");
  const auto sub64_rshift = al_and(
    al_or(is_shr, [&]() -> AlVal { return is_sar; }),
    [&]() -> AlVal {
      return (al_equal(dty, "i8") || al_equal(dty, "i16") || al_equal(dty, "i32"));
    }
  );
  const auto a_var_p = al_eq(xa_air_v_op_tag(op_a), al_sym("var"));
  const auto b_var_p = al_eq(xa_air_v_op_tag(op_b), al_sym("var"));
  const auto ag = al_if(al_truthy(a_var_p), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto bg = al_if(al_truthy(b_var_p), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  if (al_eq(xa_air_v_op_tag(op_b), al_sym("imm-i"))) {
    const auto cnt = al_mod(xa_air_v_op_arg1(op_b), int64_t{64});
    const auto direct = ((ag >= int64_t{0}) && (!al_truthy(sub64_rshift)) && (cnt > int64_t{0}));
    const auto ra = al_if(al_truthy(direct), [&]() { return ag; }, [&]() { return r_d; });
    const auto s0 = al_if(al_truthy(direct), [&]() { return st; }, [&]() { return xa_be_a64_load_op_gpr(op_a, r_d, loc_map, vmap, fr, nullptr, data_map, st); });
    const auto s1 = al_if(al_truthy(sub64_rshift), [&]() { return xa_be_a64_wrap_reg_width(r_d, dty, is_sar, s0); }, [&]() { return s0; });
    const auto s2 = [&]() -> AlVal {
      if (cnt == int64_t{0}) {
        return s1;
      } else if (al_equal(skind, "shl")) {
        return xa_be_a64_emit(
          al_list(
            al_sym("ubfm"),
            r_d,
            ra,
            al_fx_sub(int64_t{64}, cnt),
            al_fx_sub(int64_t{63}, cnt)
          ),
          s1
        );
      } else if (al_truthy(is_shr)) {
        return xa_be_a64_emit(al_list(al_sym("ubfm"), r_d, ra, cnt, int64_t{63}), s1);
      } else {
        return xa_be_a64_emit(al_list(al_sym("sbfm"), r_d, ra, cnt, int64_t{63}), s1);
      }
    }();
    [[maybe_unused]] const auto _x_th_1 = s2;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_wrap_reg_width(r_d, dty, true, _x_th_1);
    return xa_be_a64_store_gpr(dst_xloc, r_d, _x_th_2);
  } else {
    const auto vop = [&]() -> AlVal {
      if (al_equal(skind, "shl")) {
        return al_sym("lslv");
      } else if (al_truthy(is_shr)) {
        return al_sym("lsrv");
      } else {
        return al_sym("asrv");
      }
    }();
    const auto rb = al_if((bg >= int64_t{0}), [&]() { return bg; }, [&]() { return int64_t{17}; });
    const auto s0 = al_if((bg < int64_t{0}), [&]() { return xa_be_a64_load_op_gpr(op_b, int64_t{17}, loc_map, vmap, fr, nullptr, data_map, st); }, [&]() { return st; });
    const auto ra = [&]() -> AlVal {
      if (al_truthy(sub64_rshift)) {
        return int64_t{16};
      } else if (ag >= int64_t{0}) {
        return ag;
      } else {
        return int64_t{16};
      }
    }();
    const auto s1 = [&]() -> AlVal {
      if (al_truthy(sub64_rshift)) {
        [[maybe_unused]] const auto _x_th_1 = s0;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(op_a, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
        return xa_be_a64_wrap_reg_width(int64_t{16}, dty, is_sar, _x_th_2);
      } else if (ag < int64_t{0}) {
        return xa_be_a64_load_op_gpr(op_a, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, s0);
      } else {
        return s0;
      }
    }();
    const auto s2 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = s1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(vop, r_d, ra, rb), _x_th_1);
      return xa_be_a64_wrap_reg_width(r_d, dty, true, _x_th_2);
    }();
    return xa_be_a64_store_gpr(dst_xloc, r_d, s2);
  }
}

/// Signed/unsigned div/rem (AArch64 sdiv handles INT64_MIN/-1 -> INT64_MIN directly; guards div0 unless `(attr nz t)`).
/// Uses 32-bit `udiv32` when `(attr u32 t)` proves both operands fit in [0, 2^32-1], and stages constant operands
/// in scratch `x16`/`x17` when `not rem-p` to avoid spilling live allocated GPRs.
[[nodiscard]] AlVal xa_be_a64_emit_divrem(auto opstr, auto d0_ty, auto dst_xloc, auto op_a, auto op_b, auto attrs, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto signed_p = (al_equal(opstr, "l.sdiv") || al_equal(opstr, "l.srem"));
  const auto rem_p = (al_equal(opstr, "l.srem") || al_equal(opstr, "l.urem"));
  const auto nz_p = xa_be_a64_attr_flag_p(attrs, "nz");
  const auto u32_p = al_and(
    (!al_truthy(signed_p)),
    [&]() -> AlVal {
      return al_and(
        (!al_truthy(rem_p)),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_str(d0_ty), "i64"),
            [&]() -> AlVal {
              return xa_be_a64_attr_flag_p(attrs, "u32");
            }
          );
        }
      );
    }
  );
  const auto wty = al_str(d0_ty);
  const auto sub64_p = (al_equal(wty, "i8") || al_equal(wty, "i16") || al_equal(wty, "i32"));
  const auto dg = xa_be_a64_op_gpr_id(dst_xloc);
  const auto ag = al_if(al_eq(xa_air_v_op_tag(op_a), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto bg = al_if(al_eq(xa_air_v_op_tag(op_b), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto a_const_p = al_eq(xa_air_v_op_tag(op_a), al_sym("imm-i"));
  const auto b_const_p = al_eq(xa_air_v_op_tag(op_b), al_sym("imm-i"));
  const auto forb = [&]() -> AlVal {
    const auto f0 = al_if((dg >= int64_t{0}), [&]() { return al_list(dg); }, [&]() { return nullptr; });
    const auto f1 = al_if((ag >= int64_t{0}), [&]() { return al_cons(ag, f0); }, [&]() { return f0; });
    if (bg >= int64_t{0}) {
      return al_cons(bg, f1);
    } else {
      return f1;
    }
  }();
  const auto t0 = xa_be_a64_pick_gpr_temp(forb);
  const auto t1 = xa_be_a64_pick_gpr_temp(al_cons(t0, forb));
  const auto tmp0 = xa_be_a64_fr_tmp0(fr);
  const auto tmp1 = xa_be_a64_fr_tmp1(fr);
  const auto use_s16_a = al_and(
    (!al_truthy(rem_p)),
    [&]() -> AlVal {
      return al_and(
        (!al_truthy(sub64_p)),
        [&]() -> AlVal {
          return al_and((ag < int64_t{0}), [&]() -> AlVal { return a_const_p; });
        }
      );
    }
  );
  const auto use_s17_b = al_and(
    (!al_truthy(rem_p)),
    [&]() -> AlVal {
      return al_and(
        (!al_truthy(sub64_p)),
        [&]() -> AlVal {
          return al_and((bg < int64_t{0}), [&]() -> AlVal { return b_const_p; });
        }
      );
    }
  );
  const auto ra = [&]() -> AlVal {
    if ((ag >= int64_t{0}) && (!al_truthy(sub64_p))) {
      return ag;
    } else if (al_truthy(use_s16_a)) {
      return int64_t{16};
    } else {
      return t0;
    }
  }();
  const auto rb = [&]() -> AlVal {
    if ((bg >= int64_t{0}) && (!al_truthy(sub64_p))) {
      return bg;
    } else if (al_truthy(use_s17_b)) {
      return int64_t{17};
    } else {
      return t1;
    }
  }();
  const auto save_t0 = ((!(ra == ag)) && (!al_truthy(use_s16_a)));
  const auto save_t1 = ((!(rb == bg)) && (!al_truthy(use_s17_b)));
  const auto load_a = (!(ra == ag));
  const auto load_b = (!(rb == bg));
  const auto r_d = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
  const auto s0 = al_if(al_truthy(save_t0), [&]() { return xa_be_a64_emit_store_off(al_sym("x"), ra, int64_t{29}, tmp0, int64_t{17}, st); }, [&]() { return st; });
  const auto s1 = al_if(al_truthy(save_t1), [&]() { return xa_be_a64_emit_store_off(al_sym("x"), rb, int64_t{29}, tmp1, int64_t{17}, s0); }, [&]() { return s0; });
  const auto s2 = [&]() -> AlVal {
    if (al_truthy(load_a)) {
      [[maybe_unused]] const auto _x_th_1 = s1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(op_a, ra, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
      return xa_be_a64_wrap_reg_width(ra, wty, signed_p, _x_th_2);
    } else {
      return s1;
    }
  }();
  const auto s3 = [&]() -> AlVal {
    if (al_truthy(load_b)) {
      [[maybe_unused]] const auto _x_th_1 = s2;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(op_b, rb, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
      return xa_be_a64_wrap_reg_width(rb, wty, signed_p, _x_th_2);
    } else {
      return s2;
    }
  }();
  const auto div_op = [&]() -> AlVal {
    if (al_truthy(signed_p)) {
      return al_sym("sdiv");
    } else if (al_truthy(u32_p)) {
      return al_sym("udiv32");
    } else {
      return al_sym("udiv");
    }
  }();
  const auto s4 = [&]() -> AlVal {
    if (al_truthy(nz_p)) {
      return s3;
    } else {
      const auto lz_r = xa_be_a64_new_lbl(".La_divz_", s3);
      const auto ldivz = al_head(lz_r);
      [[maybe_unused]] const auto _x_th_1 = al_tail(lz_r);
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("cbz"), rb, ldivz), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_cold(al_list(al_sym("lbl"), ldivz), _x_th_2);
      return xa_be_a64_emit_trap_call_cold("rt_div_zero", fr, _x_th_3);
    }
  }();
  const auto s5 = [&]() -> AlVal {
    if (al_truthy(rem_p)) {
      [[maybe_unused]] const auto _x_th_1 = s4;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(div_op, int64_t{16}, ra, rb), _x_th_1);
      return xa_be_a64_emit(al_list(al_sym("msub"), r_d, int64_t{16}, rb, ra), _x_th_2);
    } else {
      return xa_be_a64_emit(al_list(div_op, r_d, ra, rb), s4);
    }
  }();
  const auto s6 = xa_be_a64_wrap_reg_width(r_d, wty, true, s5);
  const auto s7 = al_if((al_truthy(save_t1) && (!(rb == r_d))), [&]() { return xa_be_a64_emit_load_off(al_sym("x"), rb, int64_t{29}, tmp1, int64_t{17}, s6); }, [&]() { return s6; });
  const auto s8 = al_if((al_truthy(save_t0) && (!(ra == r_d))), [&]() { return xa_be_a64_emit_load_off(al_sym("x"), ra, int64_t{29}, tmp0, int64_t{17}, s7); }, [&]() { return s7; });
  return xa_be_a64_store_gpr(dst_xloc, r_d, s8);
}

/// Compute effective address (base + off) into `addr-reg` (never clobbers addr-reg before reading base/off)
[[nodiscard]] AlVal xa_be_a64_emit_addr_add(auto addr_reg, auto op_base, auto op_off, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto b_var_p = al_eq(xa_air_v_op_tag(op_base), al_sym("var"));
  const auto b_xloc = al_if(al_truthy(b_var_p), [&]() { return xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr); }, [&]() { return nullptr; });
  const auto bg = al_if(al_truthy(b_var_p), [&]() { return xa_be_a64_op_gpr_id(b_xloc); }, [&]() { return int64_t{-1}; });
  const auto off_imm_p = al_eq(xa_air_v_op_tag(op_off), al_sym("imm-i"));
  const auto imm_off = al_if(al_truthy(off_imm_p), [&]() { return xa_air_v_op_arg1(op_off); }, [&]() { return int64_t{0}; });
  if ((bg >= int64_t{0}) && al_truthy(off_imm_p)) {
    return xa_be_a64_emit_add_off(
      addr_reg,
      bg,
      imm_off,
      ((addr_reg == int64_t{17}) ? int64_t{16} : int64_t{17}),
      st
    );
  } else if (al_truthy(off_imm_p)) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(op_base, addr_reg, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
    return xa_be_a64_emit_add_off(
      addr_reg,
      addr_reg,
      imm_off,
      ((addr_reg == int64_t{17}) ? int64_t{16} : int64_t{17}),
      _x_th_2
    );
  } else {
    const auto o_var_p = al_eq(xa_air_v_op_tag(op_off), al_sym("var"));
    const auto og = al_if(al_truthy(o_var_p), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_off), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
    if (al_truthy(o_var_p) && (og >= int64_t{0}) && (!(og == addr_reg))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(op_base, addr_reg, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
      return xa_be_a64_emit(al_list(al_sym("add-r"), addr_reg, addr_reg, og), _x_th_2);
    } else if (!(addr_reg == int64_t{17})) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
        op_off,
        int64_t{17},
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_load_op_gpr(op_base, addr_reg, loc_map, vmap, fr, nullptr, data_map, _x_th_2);
      return xa_be_a64_emit(al_list(al_sym("add-r"), addr_reg, addr_reg, int64_t{17}), _x_th_3);
    } else {
      const auto t0 = xa_be_a64_pick_gpr_temp(al_if((bg >= int64_t{0}), [&]() { return al_list(addr_reg, bg); }, [&]() { return al_list(addr_reg); }));
      const auto tmp2 = xa_be_a64_fr_tmp2(fr);
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_store_off(al_sym("x"), t0, int64_t{29}, tmp2, int64_t{17}, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_load_op_gpr(op_off, t0, loc_map, vmap, fr, nullptr, data_map, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_load_op_gpr(op_base, addr_reg, loc_map, vmap, fr, nullptr, data_map, _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("add-r"), addr_reg, addr_reg, t0), _x_th_4);
      return xa_be_a64_emit_load_off(al_sym("x"), t0, int64_t{29}, tmp2, int64_t{17}, _x_th_5);
    }
  }
}

/// Load a typed value (f64/f32/b1/i8/i16/i32/i64/val) from `[base + disp]` with sign extension or b1 normalization.
[[nodiscard]] AlVal xa_be_a64_load_from_mem(auto dst_xloc, auto ty, auto base_reg, auto disp, [[maybe_unused]] auto fr, auto st) {
  if (al_equal(ty, "f64")) {
    const auto dx = xa_be_a64_op_fpr_id(dst_xloc);
    if (dx >= int64_t{0}) {
      return xa_be_a64_emit_load_off(al_sym("d"), dx, base_reg, disp, int64_t{17}, st);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(al_sym("x"), int64_t{16}, base_reg, disp, int64_t{17}, _x_th_1);
      return xa_be_a64_store_gpr(dst_xloc, int64_t{16}, _x_th_2);
    }
  } else if (al_equal(ty, "f32")) {
    const auto dx = xa_be_a64_op_fpr_id(dst_xloc);
    if (dx >= int64_t{0}) {
      return xa_be_a64_emit_load_off(al_sym("s"), dx, base_reg, disp, int64_t{17}, st);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(al_sym("w"), int64_t{16}, base_reg, disp, int64_t{17}, _x_th_1);
      return xa_be_a64_store_gpr(dst_xloc, int64_t{16}, _x_th_2);
    }
  } else if (al_equal(ty, "b1")) {
    const auto dg = xa_be_a64_op_gpr_id(dst_xloc);
    const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(al_sym("b"), rd, base_reg, disp, int64_t{17}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cmp-i"), rd, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("cset"), rd, "ne"), _x_th_3);
    return xa_be_a64_store_gpr(dst_xloc, rd, _x_th_4);
  } else if (al_equal(ty, "i8") || al_equal(ty, "i16") || al_equal(ty, "i32")) {
    const auto dg = xa_be_a64_op_gpr_id(dst_xloc);
    const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
    const auto wk = [&]() -> AlVal {
      if (al_equal(ty, "i8")) {
        return al_sym("sb");
      } else if (al_equal(ty, "i16")) {
        return al_sym("sh");
      } else {
        return al_sym("sw");
      }
    }();
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(wk, rd, base_reg, disp, int64_t{17}, _x_th_1);
    return xa_be_a64_store_gpr(dst_xloc, rd, _x_th_2);
  } else {
    const auto dg = xa_be_a64_op_gpr_id(dst_xloc);
    const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(al_sym("x"), rd, base_reg, disp, int64_t{17}, _x_th_1);
    return xa_be_a64_store_gpr(dst_xloc, rd, _x_th_2);
  }
}

/// Verify one GPR id is a valid non-scratch register (`0..30` excluding `x16`/`x17`) for register-offset loads/stores.
[[nodiscard]] AlVal xa_be_a64_reg_ok_p(auto r) {
  return ((r >= int64_t{0}) && (r <= int64_t{30}) && (!(r == int64_t{16})) && (!(r == int64_t{17})));
}

/// Emit one register-offset load `[base, idx, LSL #scale]` into `dst-xloc` (supporting GPR, FP, b1, and signed/unsigned widths).
[[nodiscard]] AlVal xa_be_a64_emit_regoff_load(auto dst_xloc, auto mty, auto zext_p, auto base, auto idx, auto sbit, [[maybe_unused]] auto fr, auto st) {
  if (al_equal(mty, "f64") || al_equal(mty, "f32")) {
    const auto dx = xa_be_a64_op_fpr_id(dst_xloc);
    const auto fop = (al_equal(mty, "f64") ? al_sym("ldr-rd") : al_sym("ldr-rs"));
    const auto gop = (al_equal(mty, "f64") ? al_sym("ldr-rx") : al_sym("ldr-rw"));
    if (dx >= int64_t{0}) {
      return xa_be_a64_emit(al_list(fop, dx, base, idx, sbit), st);
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(gop, int64_t{16}, base, idx, sbit), _x_th_1);
      return xa_be_a64_store_gpr(dst_xloc, int64_t{16}, _x_th_2);
    }
  } else if (al_equal(mty, "b1")) {
    const auto dg = xa_be_a64_op_gpr_id(dst_xloc);
    const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("ldr-rb"), rd, base, idx, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cmp-i"), rd, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("cset"), rd, "ne"), _x_th_3);
    return xa_be_a64_store_gpr(dst_xloc, rd, _x_th_4);
  } else {
    const auto dg = xa_be_a64_op_gpr_id(dst_xloc);
    const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
    const auto lop = [&]() -> AlVal {
      if (al_equal(mty, "i8")) {
        if (al_truthy(zext_p)) {
          return al_sym("ldr-rb");
        } else {
          return al_sym("ldrsb-rx");
        }
      } else if (al_equal(mty, "i16")) {
        if (al_truthy(zext_p)) {
          return al_sym("ldr-rh");
        } else {
          return al_sym("ldrsh-rx");
        }
      } else if (al_equal(mty, "i32")) {
        if (al_truthy(zext_p)) {
          return al_sym("ldr-rw");
        } else {
          return al_sym("ldrsw-rx");
        }
      } else {
        return al_sym("ldr-rx");
      }
    }();
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(lop, rd, base, idx, sbit), _x_th_1);
    return xa_be_a64_store_gpr(dst_xloc, rd, _x_th_2);
  }
}

/// Lower `l.load*`: emits zero-offset `ldar-*` for acquire/SC atomics, direct `[base + disp]`, register-offset `[base, off]`
/// (even when one of `base`/`off` is spilled, loading into `x16`), or general computed address.
[[nodiscard]] AlVal xa_be_a64_emit_load_ex(auto dst_xloc, auto args, auto dty, auto atom_p, auto zext_p, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
  const auto mty = al_str(al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return dty; }));
  const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
  const auto op_base = al_nth(int64_t{0}, rem);
  const auto op_off = al_nth(int64_t{1}, rem);
  const auto b_var_p = al_eq(xa_air_v_op_tag(op_base), al_sym("var"));
  const auto b_xloc = al_if(al_truthy(b_var_p), [&]() { return xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr); }, [&]() { return nullptr; });
  const auto bg = al_if(al_truthy(b_var_p), [&]() { return xa_be_a64_op_gpr_id(b_xloc); }, [&]() { return int64_t{-1}; });
  const auto off_imm_p = al_eq(xa_air_v_op_tag(op_off), al_sym("imm-i"));
  const auto o_var_p = al_eq(xa_air_v_op_tag(op_off), al_sym("var"));
  const auto og = al_if(al_truthy(o_var_p), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_off), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  if (al_truthy(atom_p)) {
    const auto dg = xa_be_a64_op_gpr_id(dst_xloc);
    const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
    const auto ldar_op = [&]() -> AlVal {
      if (al_equal(mty, "b1") || al_equal(mty, "i8")) {
        return al_sym("ldar-b");
      } else if (al_equal(mty, "i16")) {
        return al_sym("ldar-h");
      } else if (al_equal(mty, "i32") || al_equal(mty, "f32")) {
        return al_sym("ldar-w");
      } else {
        return al_sym("ldar-x");
      }
    }();
    const auto s1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_addr_add(
        int64_t{16},
        op_base,
        op_off,
        loc_map,
        vmap,
        fr,
        data_map,
        _x_th_1
      );
      return xa_be_a64_emit(al_list(ldar_op, rd, int64_t{16}), _x_th_2);
    }();
    const auto s2 = [&]() -> AlVal {
      if (al_equal(mty, "b1")) {
        [[maybe_unused]] const auto _x_th_1 = s1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("cmp-i"), rd, int64_t{0}), _x_th_1);
        return xa_be_a64_emit(al_list(al_sym("cset"), rd, "ne"), _x_th_2);
      } else if ((!al_truthy(zext_p)) &&
        (al_equal(mty, "i8") || al_equal(mty, "i16") || al_equal(mty, "i32"))) {
        return xa_be_a64_wrap_reg_width(rd, mty, true, s1);
      } else {
        return s1;
      }
    }();
    return xa_be_a64_store_gpr(dst_xloc, rd, s2);
  } else if ((bg >= int64_t{0}) && al_truthy(off_imm_p)) {
    const auto disp = xa_air_v_op_arg1(op_off);
    if (al_truthy(zext_p) && (al_equal(mty, "i8") || al_equal(mty, "i16") || al_equal(mty, "i32"))) {
      const auto dg = xa_be_a64_op_gpr_id(dst_xloc);
      const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
      const auto wk = [&]() -> AlVal {
        if (al_equal(mty, "i8")) {
          return al_sym("b");
        } else if (al_equal(mty, "i16")) {
          return al_sym("h");
        } else {
          return al_sym("w");
        }
      }();
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(wk, rd, bg, disp, int64_t{17}, _x_th_1);
      return xa_be_a64_store_gpr(dst_xloc, rd, _x_th_2);
    } else {
      return xa_be_a64_load_from_mem(dst_xloc, mty, bg, disp, fr, st);
    }
  } else if (al_truthy(off_imm_p)) {
    const auto disp = xa_air_v_op_arg1(op_off);
    const auto s1 = xa_be_a64_load_op_gpr(op_base, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, st);
    if (al_truthy(zext_p) && (al_equal(mty, "i8") || al_equal(mty, "i16") || al_equal(mty, "i32"))) {
      const auto dg = xa_be_a64_op_gpr_id(dst_xloc);
      const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
      const auto wk = [&]() -> AlVal {
        if (al_equal(mty, "i8")) {
          return al_sym("b");
        } else if (al_equal(mty, "i16")) {
          return al_sym("h");
        } else {
          return al_sym("w");
        }
      }();
      [[maybe_unused]] const auto _x_th_1 = s1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(wk, rd, int64_t{16}, disp, int64_t{17}, _x_th_1);
      return xa_be_a64_store_gpr(dst_xloc, rd, _x_th_2);
    } else {
      return xa_be_a64_load_from_mem(dst_xloc, mty, int64_t{16}, disp, fr, s1);
    }
  } else if (al_truthy(xa_be_a64_reg_off_regs_ok_p(bg, og))) {
    return xa_be_a64_emit_regoff_load(dst_xloc, mty, zext_p, bg, og, int64_t{0}, fr, st);
  } else if (al_truthy(xa_be_a64_reg_ok_p(og))) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
      op_base,
      int64_t{16},
      loc_map,
      vmap,
      fr,
      nullptr,
      data_map,
      _x_th_1
    );
    return xa_be_a64_emit_regoff_load(
      dst_xloc,
      mty,
      zext_p,
      int64_t{16},
      og,
      int64_t{0},
      fr,
      _x_th_2
    );
  } else if (al_truthy(xa_be_a64_reg_ok_p(bg))) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
      op_off,
      int64_t{16},
      loc_map,
      vmap,
      fr,
      nullptr,
      data_map,
      _x_th_1
    );
    return xa_be_a64_emit_regoff_load(
      dst_xloc,
      mty,
      zext_p,
      bg,
      int64_t{16},
      int64_t{0},
      fr,
      _x_th_2
    );
  } else {
    const auto s1 = xa_be_a64_emit_addr_add(int64_t{16}, op_base, op_off, loc_map, vmap, fr, data_map, st);
    if (al_truthy(zext_p) && (al_equal(mty, "i8") || al_equal(mty, "i16") || al_equal(mty, "i32"))) {
      const auto dg = xa_be_a64_op_gpr_id(dst_xloc);
      const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
      const auto wk = [&]() -> AlVal {
        if (al_equal(mty, "i8")) {
          return al_sym("b");
        } else if (al_equal(mty, "i16")) {
          return al_sym("h");
        } else {
          return al_sym("w");
        }
      }();
      [[maybe_unused]] const auto _x_th_1 = s1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(wk, rd, int64_t{16}, int64_t{0}, int64_t{17}, _x_th_1);
      return xa_be_a64_store_gpr(dst_xloc, rd, _x_th_2);
    } else {
      return xa_be_a64_load_from_mem(dst_xloc, mty, int64_t{16}, int64_t{0}, fr, s1);
    }
  }
}

/// Lower `l.load*` without forced zero-extension via `xa-be-a64-emit-load-ex`.
[[nodiscard]] AlVal xa_be_a64_emit_load(auto dst_xloc, auto args, auto dty, auto atom_p, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  return xa_be_a64_emit_load_ex(
    dst_xloc,
    args,
    dty,
    atom_p,
    nullptr,
    loc_map,
    vmap,
    fr,
    data_map,
    st
  );
}

/// Load an operand into an FPR using `tmp-gpr` for constants, narrowing f64 immediates via `fcvt-sd` for f32.
[[nodiscard]] AlVal xa_be_a64_load_op_fpr_typed_with_tmp(auto op, auto ety, auto freg, auto tmp_gpr, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto st1 = xa_be_a64_load_op_fpr_with_tmp(op, freg, tmp_gpr, loc_map, vmap, fr, data_map, st);
  if (al_equal(ety, "f32") && (!(al_eq(xa_air_v_op_tag(op), al_sym("var"))))) {
    return xa_be_a64_emit(al_list(al_sym("fcvt-sd"), freg, freg), st1);
  } else {
    return st1;
  }
}

/// Load an operand into an FPR with f32 immediate narrowing, using default scratch `x16`.
[[nodiscard]] AlVal xa_be_a64_load_op_fpr_typed(auto op, auto ety, auto freg, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  return xa_be_a64_load_op_fpr_typed_with_tmp(
    op,
    ety,
    freg,
    int64_t{16},
    loc_map,
    vmap,
    fr,
    data_map,
    st
  );
}

/// Store a typed value to `[base + disp]`, emitting `stlr-*` for release/SC atomics without clobbering `base`.
[[nodiscard]] AlVal xa_be_a64_store_to_mem(auto ty, auto base_reg, auto disp, auto op_val, auto atom_p, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto v_var_p = al_eq(xa_air_v_op_tag(op_val), al_sym("var"));
  const auto v_xloc = al_if(al_truthy(v_var_p), [&]() { return xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr); }, [&]() { return nullptr; });
  const auto vg = al_if(al_truthy(v_var_p), [&]() { return xa_be_a64_op_gpr_id(v_xloc); }, [&]() { return int64_t{-1}; });
  const auto vx = al_if(al_truthy(v_var_p), [&]() { return xa_be_a64_op_fpr_id(v_xloc); }, [&]() { return int64_t{-1}; });
  const auto ctmp = ((base_reg == int64_t{16}) ? int64_t{17} : int64_t{16});
  if (al_truthy(atom_p)) {
    const auto areg = ((base_reg == int64_t{17}) ? int64_t{16} : int64_t{17});
    const auto stlr_op = [&]() -> AlVal {
      if (al_equal(ty, "b1") || al_equal(ty, "i8")) {
        return al_sym("stlr-b");
      } else if (al_equal(ty, "i16")) {
        return al_sym("stlr-h");
      } else if (al_equal(ty, "i32") || al_equal(ty, "f32")) {
        return al_sym("stlr-w");
      } else {
        return al_sym("stlr-x");
      }
    }();
    const auto plain_int_p = ((!(al_equal(ty, "b1"))) && (!(al_equal(ty, "f32"))) && (!(al_equal(ty, "f64"))));
    const auto imm0_p = al_and(
      plain_int_p,
      [&]() -> AlVal {
        return (al_eq(xa_air_v_op_tag(op_val), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(op_val), int64_t{0}));
      }
    );
    if (al_truthy(plain_int_p) && ((vg >= int64_t{0}) || al_truthy(imm0_p))) {
      const auto vreg = al_if((vg >= int64_t{0}), [&]() { return vg; }, [&]() { return int64_t{31}; });
      if (al_equal(disp, int64_t{0})) {
        return xa_be_a64_emit(al_list(stlr_op, vreg, base_reg), st);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_add_off(
          areg,
          base_reg,
          disp,
          ((areg == int64_t{17}) ? int64_t{16} : int64_t{17}),
          _x_th_1
        );
        return xa_be_a64_emit(al_list(stlr_op, vreg, areg), _x_th_2);
      }
    } else if (al_truthy(plain_int_p) && al_equal(disp, int64_t{0})) {
      const auto vreg = ((base_reg == int64_t{16}) ? int64_t{17} : int64_t{16});
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(op_val, vreg, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
      return xa_be_a64_emit(al_list(stlr_op, vreg, base_reg), _x_th_2);
    } else if (al_truthy(plain_int_p) &&
      (!(base_reg == int64_t{16})) &&
      (!(base_reg == int64_t{17})) &&
      (disp >= int64_t{-4095}) &&
      (disp <= int64_t{4095})) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
        op_val,
        int64_t{16},
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_add_off(int64_t{17}, base_reg, disp, int64_t{17}, _x_th_2);
      return xa_be_a64_emit(al_list(stlr_op, int64_t{16}, int64_t{17}), _x_th_3);
    } else {
      const auto t0 = xa_be_a64_pick_gpr_temp(al_list(base_reg));
      const auto tmp1 = xa_be_a64_fr_tmp1(fr);
      const auto s0 = xa_be_a64_emit_store_off(al_sym("x"), t0, int64_t{29}, tmp1, int64_t{17}, st);
      const auto s1 = [&]() -> AlVal {
        if (al_equal(ty, "f32")) {
          [[maybe_unused]] const auto _x_th_1 = s0;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_fpr_typed_with_tmp(
            op_val,
            "f32",
            int64_t{30},
            ctmp,
            loc_map,
            vmap,
            fr,
            data_map,
            _x_th_1
          );
          return xa_be_a64_emit(al_list(al_sym("fmov-xs"), t0, int64_t{30}), _x_th_2);
        } else if (al_equal(ty, "f64")) {
          [[maybe_unused]] const auto _x_th_1 = s0;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_fpr_with_tmp(
            op_val,
            int64_t{30},
            ctmp,
            loc_map,
            vmap,
            fr,
            data_map,
            _x_th_1
          );
          return xa_be_a64_emit(al_list(al_sym("fmov-xd"), t0, int64_t{30}), _x_th_2);
        } else {
          return xa_be_a64_load_op_gpr(op_val, t0, loc_map, vmap, fr, nullptr, data_map, s0);
        }
      }();
      const auto s2 = [&]() -> AlVal {
        if (al_equal(ty, "b1")) {
          [[maybe_unused]] const auto _x_th_1 = s1;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("cmp-i"), t0, int64_t{0}), _x_th_1);
          return xa_be_a64_emit(al_list(al_sym("cset"), t0, "ne"), _x_th_2);
        } else {
          return s1;
        }
      }();
      [[maybe_unused]] const auto _x_th_1 = s2;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_add_off(
        areg,
        base_reg,
        disp,
        ((areg == int64_t{17}) ? int64_t{16} : int64_t{17}),
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(stlr_op, t0, areg), _x_th_2);
      return xa_be_a64_emit_load_off(al_sym("x"), t0, int64_t{29}, tmp1, int64_t{17}, _x_th_3);
    }
  } else if (al_equal(ty, "f64")) {
    if (vx >= int64_t{0}) {
      return xa_be_a64_emit_store_off(
        al_sym("d"),
        vx,
        base_reg,
        disp,
        ((base_reg == int64_t{17}) ? int64_t{16} : int64_t{17}),
        st
      );
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_fpr_with_tmp(
        op_val,
        int64_t{30},
        ctmp,
        loc_map,
        vmap,
        fr,
        data_map,
        _x_th_1
      );
      return xa_be_a64_emit_store_off(
        al_sym("d"),
        int64_t{30},
        base_reg,
        disp,
        ((base_reg == int64_t{17}) ? int64_t{16} : int64_t{17}),
        _x_th_2
      );
    }
  } else if (al_equal(ty, "f32")) {
    if (vx >= int64_t{0}) {
      return xa_be_a64_emit_store_off(
        al_sym("s"),
        vx,
        base_reg,
        disp,
        ((base_reg == int64_t{17}) ? int64_t{16} : int64_t{17}),
        st
      );
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_fpr_typed_with_tmp(
        op_val,
        "f32",
        int64_t{30},
        ctmp,
        loc_map,
        vmap,
        fr,
        data_map,
        _x_th_1
      );
      return xa_be_a64_emit_store_off(
        al_sym("s"),
        int64_t{30},
        base_reg,
        disp,
        ((base_reg == int64_t{17}) ? int64_t{16} : int64_t{17}),
        _x_th_2
      );
    }
  } else if (al_equal(ty, "b1")) {
    const auto th = ((base_reg == int64_t{17}) ? int64_t{16} : int64_t{17});
    if (!(base_reg == int64_t{16})) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
        op_val,
        int64_t{16},
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cmp-i"), int64_t{16}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("cset"), int64_t{16}, "ne"), _x_th_3);
      return xa_be_a64_emit_store_off(al_sym("b"), int64_t{16}, base_reg, disp, int64_t{17}, _x_th_4);
    } else if (al_truthy(xa_be_a64_off_direct_p(disp, int64_t{1}))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
        op_val,
        int64_t{17},
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cmp-i"), int64_t{17}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("cset"), int64_t{17}, "ne"), _x_th_3);
      return xa_be_a64_emit_store_off(al_sym("b"), int64_t{17}, base_reg, disp, int64_t{17}, _x_th_4);
    } else {
      const auto t0 = xa_be_a64_pick_gpr_temp(al_list(base_reg));
      const auto tmp1 = xa_be_a64_fr_tmp1(fr);
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_store_off(al_sym("x"), t0, int64_t{29}, tmp1, int64_t{17}, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_load_op_gpr(op_val, t0, loc_map, vmap, fr, nullptr, data_map, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("cmp-i"), t0, int64_t{0}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("cset"), t0, "ne"), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit_store_off(al_sym("b"), t0, base_reg, disp, th, _x_th_5);
      return xa_be_a64_emit_load_off(al_sym("x"), t0, int64_t{29}, tmp1, int64_t{17}, _x_th_6);
    }
  } else {
    const auto wk = [&]() -> AlVal {
      if (al_equal(ty, "i8")) {
        return al_sym("b");
      } else if (al_equal(ty, "i16")) {
        return al_sym("h");
      } else if (al_equal(ty, "i32")) {
        return al_sym("w");
      } else {
        return al_sym("x");
      }
    }();
    const auto th = ((base_reg == int64_t{17}) ? int64_t{16} : int64_t{17});
    if (vg >= int64_t{0}) {
      return xa_be_a64_emit_store_off(wk, vg, base_reg, disp, th, st);
    } else if (al_eq(xa_air_v_op_tag(op_val), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(op_val), int64_t{0})) {
      return xa_be_a64_emit_store_off(wk, int64_t{31}, base_reg, disp, th, st);
    } else if (!(base_reg == int64_t{16})) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
        op_val,
        int64_t{16},
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        _x_th_1
      );
      return xa_be_a64_emit_store_off(wk, int64_t{16}, base_reg, disp, int64_t{17}, _x_th_2);
    } else if (al_truthy(xa_be_a64_off_direct_p(disp, xa_be_a64_wk_scale(wk)))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
        op_val,
        int64_t{17},
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        _x_th_1
      );
      return xa_be_a64_emit_store_off(wk, int64_t{17}, base_reg, disp, int64_t{17}, _x_th_2);
    } else {
      const auto t0 = xa_be_a64_pick_gpr_temp(al_list(base_reg));
      const auto tmp1 = xa_be_a64_fr_tmp1(fr);
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_store_off(al_sym("x"), t0, int64_t{29}, tmp1, int64_t{17}, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_load_op_gpr(op_val, t0, loc_map, vmap, fr, nullptr, data_map, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_store_off(wk, t0, base_reg, disp, th, _x_th_3);
      return xa_be_a64_emit_load_off(al_sym("x"), t0, int64_t{29}, tmp1, int64_t{17}, _x_th_4);
    }
  }
}

/// Lower `l.store` / `l.store.vol` / `l.store.rel` / `l.store.sc` via direct `[base + disp]` or computed address in `x16`.
[[nodiscard]] AlVal xa_be_a64_emit_store(auto args, auto atom_p, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
  const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
  const auto op_base = al_nth(int64_t{0}, rem);
  const auto op_off = al_nth(int64_t{1}, rem);
  const auto op_val = al_nth(int64_t{2}, rem);
  const auto mty = al_str([&]() -> AlVal {
    if (al_truthy(has_ty)) {
      return xa_air_v_op_arg1(al_head(args));
    } else if (al_eq(xa_air_v_op_tag(op_val), al_sym("var"))) {
      if (al_has(vmap, xa_air_v_op_arg1(op_val))) {
        return "val";
      } else {
        return "i64";
      }
    } else {
      return "i64";
    }
  }());
  const auto b_var_p = al_eq(xa_air_v_op_tag(op_base), al_sym("var"));
  const auto b_xloc = al_if(al_truthy(b_var_p), [&]() { return xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr); }, [&]() { return nullptr; });
  const auto bg = al_if(al_truthy(b_var_p), [&]() { return xa_be_a64_op_gpr_id(b_xloc); }, [&]() { return int64_t{-1}; });
  const auto off_imm_p = al_eq(xa_air_v_op_tag(op_off), al_sym("imm-i"));
  const auto o_var_p = al_eq(xa_air_v_op_tag(op_off), al_sym("var"));
  const auto og = al_if(al_truthy(o_var_p), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_off), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  if ((bg >= int64_t{0}) && al_truthy(off_imm_p) && (!al_truthy(atom_p))) {
    return xa_be_a64_store_to_mem(
      mty,
      bg,
      xa_air_v_op_arg1(op_off),
      op_val,
      nullptr,
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else if (al_truthy(off_imm_p) && (!al_truthy(atom_p))) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
      op_base,
      int64_t{16},
      loc_map,
      vmap,
      fr,
      nullptr,
      data_map,
      _x_th_1
    );
    return xa_be_a64_store_to_mem(
      mty,
      int64_t{16},
      xa_air_v_op_arg1(op_off),
      op_val,
      nullptr,
      loc_map,
      vmap,
      fr,
      data_map,
      _x_th_2
    );
  } else if ((!al_truthy(atom_p)) &&
    (!(al_equal(mty, "b1"))) &&
    (!(al_equal(mty, "f64"))) &&
    (!(al_equal(mty, "f32"))) &&
    (al_truthy(xa_be_a64_reg_ok_p(bg)) || al_truthy(xa_be_a64_reg_ok_p(og)))) {
    const auto v_var_p = al_eq(xa_air_v_op_tag(op_val), al_sym("var"));
    const auto vg = al_if(al_truthy(v_var_p), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
    const auto z_p = (al_eq(xa_air_v_op_tag(op_val), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(op_val), int64_t{0}));
    const auto sop = [&]() -> AlVal {
      if (al_equal(mty, "i8")) {
        return al_sym("str-rb");
      } else if (al_equal(mty, "i16")) {
        return al_sym("str-rh");
      } else if (al_equal(mty, "i32")) {
        return al_sym("str-rw");
      } else {
        return al_sym("str-rx");
      }
    }();
    if (al_truthy(xa_be_a64_reg_off_regs_ok_p(bg, og))) {
      if (vg >= int64_t{0}) {
        return xa_be_a64_emit(al_list(sop, vg, bg, og, int64_t{0}), st);
      } else if (al_truthy(z_p)) {
        return xa_be_a64_emit(al_list(sop, int64_t{31}, bg, og, int64_t{0}), st);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
          op_val,
          int64_t{16},
          loc_map,
          vmap,
          fr,
          nullptr,
          data_map,
          _x_th_1
        );
        return xa_be_a64_emit(al_list(sop, int64_t{16}, bg, og, int64_t{0}), _x_th_2);
      }
    } else if (al_truthy(xa_be_a64_reg_ok_p(og)) && (al_truthy(xa_be_a64_reg_ok_p(vg)) || al_truthy(z_p))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
        op_base,
        int64_t{16},
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        _x_th_1
      );
      return xa_be_a64_emit(
        al_list(
          sop,
          al_if(al_truthy(z_p), [&]() { return int64_t{31}; }, [&]() { return vg; }),
          int64_t{16},
          og,
          int64_t{0}
        ),
        _x_th_2
      );
    } else if (al_truthy(xa_be_a64_reg_ok_p(bg)) && (al_truthy(xa_be_a64_reg_ok_p(vg)) || al_truthy(z_p))) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
        op_off,
        int64_t{16},
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        _x_th_1
      );
      return xa_be_a64_emit(
        al_list(
          sop,
          al_if(al_truthy(z_p), [&]() { return int64_t{31}; }, [&]() { return vg; }),
          bg,
          int64_t{16},
          int64_t{0}
        ),
        _x_th_2
      );
    } else {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_addr_add(
        int64_t{16},
        op_base,
        op_off,
        loc_map,
        vmap,
        fr,
        data_map,
        _x_th_1
      );
      return xa_be_a64_store_to_mem(
        mty,
        int64_t{16},
        int64_t{0},
        op_val,
        nullptr,
        loc_map,
        vmap,
        fr,
        data_map,
        _x_th_2
      );
    }
  } else {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_addr_add(
      int64_t{16},
      op_base,
      op_off,
      loc_map,
      vmap,
      fr,
      data_map,
      _x_th_1
    );
    return xa_be_a64_store_to_mem(
      mty,
      int64_t{16},
      int64_t{0},
      op_val,
      atom_p,
      loc_map,
      vmap,
      fr,
      data_map,
      _x_th_2
    );
  }
}

/// Compute indexed byte address `base + idx * scale + disp` into `areg` without clobbering live vregs.
[[nodiscard]] AlVal xa_be_a64_emit_idx_addr(auto areg, auto op_base, auto op_idx, auto op_sc, auto op_disp, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto b_var_p = al_eq(xa_air_v_op_tag(op_base), al_sym("var"));
  const auto bg = al_if(al_truthy(b_var_p), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto ig = al_if(al_eq(xa_air_v_op_tag(op_idx), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_idx), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto sc_var_p = ((!al_is_null(op_sc)) && al_eq(xa_air_v_op_tag(op_sc), al_sym("var")));
  const auto sg = al_if(al_truthy(sc_var_p), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_sc), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto disp_var_p = ((!al_is_null(op_disp)) && al_eq(xa_air_v_op_tag(op_disp), al_sym("var")));
  const auto dg = al_if(al_truthy(disp_var_p), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_disp), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto sc_imm_p = ((!al_is_null(op_sc)) && al_eq(xa_air_v_op_tag(op_sc), al_sym("imm-i")));
  const auto sc_val = [&]() -> AlVal {
    if (al_is_null(op_sc)) {
      return int64_t{8};
    } else if (al_truthy(sc_imm_p)) {
      return xa_air_v_op_arg1(op_sc);
    } else {
      return int64_t{-1};
    }
  }();
  const auto disp_imm_p = (al_is_null(op_disp) || al_eq(xa_air_v_op_tag(op_disp), al_sym("imm-i")));
  const auto disp_val = al_if(((!al_is_null(op_disp)) && al_truthy(disp_imm_p)), [&]() { return xa_air_v_op_arg1(op_disp); }, [&]() { return int64_t{0}; });
  const auto sh = [&]() -> AlVal {
    if (sc_val == int64_t{1}) {
      return int64_t{0};
    } else if (sc_val == int64_t{2}) {
      return int64_t{1};
    } else if (sc_val == int64_t{4}) {
      return int64_t{2};
    } else if (sc_val == int64_t{8}) {
      return int64_t{3};
    } else {
      return int64_t{-1};
    }
  }();
  if ((!(areg == int64_t{17})) && al_truthy(disp_imm_p) && (sh >= int64_t{0})) {
    const auto ri = al_if(((ig >= int64_t{0}) && (!(ig == areg))), [&]() { return ig; }, [&]() { return int64_t{17}; });
    const auto s0 = al_if((ri == int64_t{17}), [&]() { return xa_be_a64_load_op_gpr(op_idx, int64_t{17}, loc_map, vmap, fr, nullptr, data_map, st); }, [&]() { return st; });
    const auto rb = al_if(((bg >= int64_t{0}) && (!(bg == areg))), [&]() { return bg; }, [&]() { return areg; });
    const auto s1 = al_if((rb == areg), [&]() { return xa_be_a64_load_op_gpr(op_base, areg, loc_map, vmap, fr, nullptr, data_map, s0); }, [&]() { return s0; });
    const auto s2 = al_if((sh == int64_t{0}), [&]() { return xa_be_a64_emit(al_list(al_sym("add-r"), areg, rb, ri), s1); }, [&]() { return xa_be_a64_emit(al_list(al_sym("add-r-lsl"), areg, rb, ri, sh), s1); });
    if (!(al_equal(disp_val, int64_t{0}))) {
      return xa_be_a64_emit_add_off(areg, areg, disp_val, int64_t{17}, s2);
    } else {
      return s2;
    }
  } else {
    const auto forb0 = al_if((bg >= int64_t{0}), [&]() { return al_list(areg, bg); }, [&]() { return al_list(areg); });
    const auto forb1 = al_if((sg >= int64_t{0}), [&]() { return al_cons(sg, forb0); }, [&]() { return forb0; });
    const auto forb = al_if((dg >= int64_t{0}), [&]() { return al_cons(dg, forb1); }, [&]() { return forb1; });
    const auto t0 = xa_be_a64_pick_gpr_temp(forb);
    const auto tmp1 = xa_be_a64_fr_tmp1(fr);
    const auto s0 = xa_be_a64_emit_store_off(al_sym("x"), t0, int64_t{29}, tmp1, int64_t{17}, st);
    const auto s1 = xa_be_a64_load_op_gpr(op_idx, t0, loc_map, vmap, fr, nullptr, data_map, s0);
    const auto s2 = [&]() -> AlVal {
      if (sc_val == int64_t{1}) {
        return s1;
      } else if (sc_val == int64_t{2}) {
        return xa_be_a64_emit(al_list(al_sym("ubfm"), t0, t0, int64_t{63}, int64_t{62}), s1);
      } else if (sc_val == int64_t{4}) {
        return xa_be_a64_emit(al_list(al_sym("ubfm"), t0, t0, int64_t{62}, int64_t{61}), s1);
      } else if (sc_val == int64_t{8}) {
        return xa_be_a64_emit(al_list(al_sym("ubfm"), t0, t0, int64_t{61}, int64_t{60}), s1);
      } else if (sc_val >= int64_t{0}) {
        [[maybe_unused]] const auto _x_th_1 = s1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_imm64(int64_t{17}, sc_val, _x_th_1);
        return xa_be_a64_emit(al_list(al_sym("mul"), t0, t0, int64_t{17}), _x_th_2);
      } else {
        [[maybe_unused]] const auto _x_th_1 = s1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(op_sc, int64_t{17}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
        return xa_be_a64_emit(al_list(al_sym("mul"), t0, t0, int64_t{17}), _x_th_2);
      }
    }();
    const auto s3 = [&]() -> AlVal {
      if ((!al_is_null(op_disp)) && (!al_truthy(disp_imm_p))) {
        [[maybe_unused]] const auto _x_th_1 = s2;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
          op_disp,
          int64_t{17},
          loc_map,
          vmap,
          fr,
          nullptr,
          data_map,
          _x_th_1
        );
        return xa_be_a64_emit(al_list(al_sym("add-r"), t0, t0, int64_t{17}), _x_th_2);
      } else {
        return s2;
      }
    }();
    const auto s4 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = s3;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(op_base, areg, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
      return xa_be_a64_emit(al_list(al_sym("add-r"), areg, areg, t0), _x_th_2);
    }();
    const auto s5 = al_if((al_truthy(disp_imm_p) && (!(al_equal(disp_val, int64_t{0})))), [&]() { return xa_be_a64_emit_add_off(areg, areg, disp_val, int64_t{17}, s4); }, [&]() { return s4; });
    return xa_be_a64_emit_load_off(al_sym("x"), t0, int64_t{29}, tmp1, int64_t{17}, s5);
  }
}

/// Test whether an optional indexed-memory displacement operand is absent or immediate zero.
[[nodiscard]] AlVal xa_be_a64_zero_disp_p(auto op_disp) {
  return (al_is_null(op_disp) ||
    (al_eq(xa_air_v_op_tag(op_disp), al_sym("imm-i")) &&
      (xa_air_v_op_arg1(op_disp) == int64_t{0})));
}

/// Extract an i32-bounded immediate displacement for indexed addressing, or nil if dynamic.
[[nodiscard]] AlVal xa_be_a64_disp_imm(auto op_disp) {
  if (al_is_null(op_disp)) {
    return int64_t{0};
  } else if (al_eq(xa_air_v_op_tag(op_disp), al_sym("imm-i")) &&
    al_truthy(xa_be_a64_i32_fits(xa_air_v_op_arg1(op_disp)))) {
    return xa_air_v_op_arg1(op_disp);
  } else {
    return nullptr;
  }
}

/// Extract an immediate index scale factor (defaulting to 8 when omitted), or -1 if dynamic.
[[nodiscard]] AlVal xa_be_a64_imm_scale(auto op_sc) {
  if (al_is_null(op_sc)) {
    return int64_t{8};
  } else if (al_eq(xa_air_v_op_tag(op_sc), al_sym("imm-i"))) {
    return xa_air_v_op_arg1(op_sc);
  } else {
    return int64_t{-1};
  }
}

/// Verify base and index GPRs are valid non-scratch registers (0..30 excluding x16/x17) for register-offset loads/stores.
[[nodiscard]] AlVal xa_be_a64_reg_off_regs_ok_p(auto bg, auto ig) {
  return ((bg >= int64_t{0}) &&
    (bg <= int64_t{30}) &&
    (!(bg == int64_t{16})) &&
    (!(bg == int64_t{17})) &&
    (ig >= int64_t{0}) &&
    (ig <= int64_t{30}) &&
    (!(ig == int64_t{16})) &&
    (!(ig == int64_t{17})));
}

/// Return the natural byte width (1, 2, 4, or 8) of an AIR scalar memory type.
[[nodiscard]] AlVal xa_be_a64_mty_access_size(auto mty) {
  if (al_equal(mty, "f64") ||
    al_equal(mty, "i64") ||
    al_equal(mty, "val") ||
    al_equal(mty, "ptr")) {
    return int64_t{8};
  } else if (al_equal(mty, "f32") || al_equal(mty, "i32")) {
    return int64_t{4};
  } else if (al_equal(mty, "i16")) {
    return int64_t{2};
  } else if (al_equal(mty, "i8") || al_equal(mty, "b1")) {
    return int64_t{1};
  } else {
    return int64_t{8};
  }
}

/// Lower `l.loadx` using native AArch64 `[Xn, Xm, LSL #scale]` register-offset loads when scale is 1 or access-size,
/// including when either `base` or `idx` is spilled (loaded into `x16` without `tmp1` spill/reload).
[[nodiscard]] AlVal xa_be_a64_emit_loadx_ex(auto dst_xloc, auto args, auto dty, auto zext_p, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
  const auto mty = al_str(al_if(al_truthy(has_ty), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return dty; }));
  const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
  const auto op_base = al_nth(int64_t{0}, rem);
  const auto op_idx = al_nth(int64_t{1}, rem);
  const auto nrem = xa_list_len(rem);
  const auto op_sc = al_if((nrem >= int64_t{3}), [&]() { return al_nth(int64_t{2}, rem); }, [&]() { return nullptr; });
  const auto op_disp = al_if((nrem >= int64_t{4}), [&]() { return al_nth(int64_t{3}, rem); }, [&]() { return nullptr; });
  const auto bg = al_if(al_eq(xa_air_v_op_tag(op_base), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto ig = al_if(al_eq(xa_air_v_op_tag(op_idx), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_idx), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto sc_val = xa_be_a64_imm_scale(op_sc);
  const auto asz = xa_be_a64_mty_access_size(mty);
  const auto disp_val = xa_be_a64_disp_imm(op_disp);
  const auto sc_ok = ((!al_is_null(disp_val)) && ((sc_val == int64_t{1}) || (sc_val == asz)));
  const auto sbit = ((sc_val == int64_t{1}) ? int64_t{0} : int64_t{1});
  if (al_truthy(sc_ok) && al_truthy(xa_be_a64_reg_off_regs_ok_p(bg, ig))) {
    const auto has_disp = (!(disp_val == int64_t{0}));
    const auto base = al_if(al_truthy(has_disp), [&]() { return int64_t{16}; }, [&]() { return bg; });
    const auto st0 = al_if(al_truthy(has_disp), [&]() { return xa_be_a64_emit_add_off(int64_t{16}, bg, disp_val, int64_t{17}, st); }, [&]() { return st; });
    return xa_be_a64_emit_regoff_load(dst_xloc, mty, zext_p, base, ig, sbit, fr, st0);
  } else if (al_truthy(sc_ok) && al_truthy(xa_be_a64_reg_ok_p(ig))) {
    const auto st0 = xa_be_a64_load_op_gpr(op_base, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, st);
    const auto st1 = al_if((!(disp_val == int64_t{0})), [&]() { return xa_be_a64_emit_add_off(int64_t{16}, int64_t{16}, disp_val, int64_t{17}, st0); }, [&]() { return st0; });
    return xa_be_a64_emit_regoff_load(dst_xloc, mty, zext_p, int64_t{16}, ig, sbit, fr, st1);
  } else if (al_truthy(sc_ok) && (disp_val == int64_t{0}) && al_truthy(xa_be_a64_reg_ok_p(bg))) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
      op_idx,
      int64_t{16},
      loc_map,
      vmap,
      fr,
      nullptr,
      data_map,
      _x_th_1
    );
    return xa_be_a64_emit_regoff_load(dst_xloc, mty, zext_p, bg, int64_t{16}, sbit, fr, _x_th_2);
  } else {
    const auto s1 = xa_be_a64_emit_idx_addr(
      int64_t{16},
      op_base,
      op_idx,
      op_sc,
      op_disp,
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
    if (al_truthy(zext_p) && (al_equal(mty, "i8") || al_equal(mty, "i16") || al_equal(mty, "i32"))) {
      const auto dg = xa_be_a64_op_gpr_id(dst_xloc);
      const auto rd = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{16}; });
      const auto wk = [&]() -> AlVal {
        if (al_equal(mty, "i8")) {
          return al_sym("b");
        } else if (al_equal(mty, "i16")) {
          return al_sym("h");
        } else {
          return al_sym("w");
        }
      }();
      [[maybe_unused]] const auto _x_th_1 = s1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(wk, rd, int64_t{16}, int64_t{0}, int64_t{17}, _x_th_1);
      return xa_be_a64_store_gpr(dst_xloc, rd, _x_th_2);
    } else {
      return xa_be_a64_load_from_mem(dst_xloc, mty, int64_t{16}, int64_t{0}, fr, s1);
    }
  }
}

/// Lower indexed `l.loadx` without forced zero-extension via `xa-be-a64-emit-loadx-ex`.
[[nodiscard]] AlVal xa_be_a64_emit_loadx(auto dst_xloc, auto args, auto dty, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  return xa_be_a64_emit_loadx_ex(dst_xloc, args, dty, nullptr, loc_map, vmap, fr, data_map, st);
}

/// Lower `l.storex` using native AArch64 `[Xn, Xm, LSL #scale]` register-offset stores when scale is 1 or access-size,
/// including when either `base` or `idx` is spilled and the stored value is already in a register or zero.
[[nodiscard]] AlVal xa_be_a64_emit_storex(auto args, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
  const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
  const auto op_base = al_nth(int64_t{0}, rem);
  const auto op_idx = al_nth(int64_t{1}, rem);
  const auto nrem = xa_list_len(rem);
  const auto op_val = al_head(al_reverse(rem));
  const auto vty = xa_air_v_op_type(op_val, valtbl);
  const auto mty = al_str([&]() -> AlVal {
    if (al_truthy(has_ty)) {
      return xa_air_v_op_arg1(al_head(args));
    } else if (!al_is_null(vty)) {
      return vty;
    } else {
      return "i64";
    }
  }());
  const auto op_sc = al_if((nrem >= int64_t{4}), [&]() { return al_nth(int64_t{2}, rem); }, [&]() { return nullptr; });
  const auto op_disp = al_if((nrem >= int64_t{5}), [&]() { return al_nth(int64_t{3}, rem); }, [&]() { return nullptr; });
  const auto bg = al_if(al_eq(xa_air_v_op_tag(op_base), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto ig = al_if(al_eq(xa_air_v_op_tag(op_idx), al_sym("var")), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_idx), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto sc_val = xa_be_a64_imm_scale(op_sc);
  const auto asz = xa_be_a64_mty_access_size(mty);
  const auto disp_val = xa_be_a64_disp_imm(op_disp);
  const auto sc_ok = ((!al_is_null(disp_val)) && ((sc_val == int64_t{1}) || (sc_val == asz)));
  const auto sbit = ((sc_val == int64_t{1}) ? int64_t{0} : int64_t{1});
  const auto v_var_p = al_eq(xa_air_v_op_tag(op_val), al_sym("var"));
  const auto v_xloc = al_if(al_truthy(v_var_p), [&]() { return xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr); }, [&]() { return nullptr; });
  const auto vg = al_if(al_truthy(v_var_p), [&]() { return xa_be_a64_op_gpr_id(v_xloc); }, [&]() { return int64_t{-1}; });
  const auto vx = al_if(al_truthy(v_var_p), [&]() { return xa_be_a64_op_fpr_id(v_xloc); }, [&]() { return int64_t{-1}; });
  const auto z_p = (al_eq(xa_air_v_op_tag(op_val), al_sym("imm-i")) &&
    al_equal(xa_air_v_op_arg1(op_val), int64_t{0}));
  if (al_truthy(sc_ok) && al_truthy(xa_be_a64_reg_off_regs_ok_p(bg, ig))) {
    const auto has_disp = (!(disp_val == int64_t{0}));
    const auto base = al_if(al_truthy(has_disp), [&]() { return int64_t{16}; }, [&]() { return bg; });
    const auto vtmp = (al_truthy(has_disp) ? int64_t{17} : int64_t{16});
    if (al_equal(mty, "f64") || al_equal(mty, "f32")) {
      const auto fop = (al_equal(mty, "f64") ? al_sym("str-rd") : al_sym("str-rs"));
      if (vx >= int64_t{0}) {
        const auto st0 = al_if(al_truthy(has_disp), [&]() { return xa_be_a64_emit_add_off(int64_t{16}, bg, disp_val, int64_t{17}, st); }, [&]() { return st; });
        return xa_be_a64_emit(al_list(fop, vx, base, ig, sbit), st0);
      } else {
        const auto st0 = xa_be_a64_load_op_fpr_typed_with_tmp(
          op_val,
          mty,
          int64_t{30},
          int64_t{16},
          loc_map,
          vmap,
          fr,
          data_map,
          st
        );
        [[maybe_unused]] const auto _x_th_1 = al_if(al_truthy(has_disp), [&]() { return xa_be_a64_emit_add_off(int64_t{16}, bg, disp_val, int64_t{17}, st0); }, [&]() { return st0; });
        return xa_be_a64_emit(al_list(fop, int64_t{30}, base, ig, sbit), _x_th_1);
      }
    } else if (al_equal(mty, "b1")) {
      const auto st0 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(op_val, vtmp, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cmp-i"), vtmp, int64_t{0}), _x_th_2);
        return xa_be_a64_emit(al_list(al_sym("cset"), vtmp, "ne"), _x_th_3);
      }();
      [[maybe_unused]] const auto _x_th_1 = al_if(al_truthy(has_disp), [&]() { return xa_be_a64_emit_add_off(int64_t{16}, bg, disp_val, int64_t{17}, st0); }, [&]() { return st0; });
      return xa_be_a64_emit(al_list(al_sym("str-rb"), vtmp, base, ig, int64_t{0}), _x_th_1);
    } else {
      const auto sop = [&]() -> AlVal {
        if (al_equal(mty, "i8")) {
          return al_sym("str-rb");
        } else if (al_equal(mty, "i16")) {
          return al_sym("str-rh");
        } else if (al_equal(mty, "i32")) {
          return al_sym("str-rw");
        } else {
          return al_sym("str-rx");
        }
      }();
      if (vg >= int64_t{0}) {
        const auto st0 = al_if(al_truthy(has_disp), [&]() { return xa_be_a64_emit_add_off(int64_t{16}, bg, disp_val, int64_t{17}, st); }, [&]() { return st; });
        return xa_be_a64_emit(al_list(sop, vg, base, ig, sbit), st0);
      } else if (al_truthy(z_p)) {
        const auto st0 = al_if(al_truthy(has_disp), [&]() { return xa_be_a64_emit_add_off(int64_t{16}, bg, disp_val, int64_t{17}, st); }, [&]() { return st; });
        return xa_be_a64_emit(al_list(sop, int64_t{31}, base, ig, sbit), st0);
      } else {
        const auto st0 = xa_be_a64_load_op_gpr(op_val, vtmp, loc_map, vmap, fr, nullptr, data_map, st);
        [[maybe_unused]] const auto _x_th_1 = al_if(al_truthy(has_disp), [&]() { return xa_be_a64_emit_add_off(int64_t{16}, bg, disp_val, int64_t{17}, st0); }, [&]() { return st0; });
        return xa_be_a64_emit(al_list(sop, vtmp, base, ig, sbit), _x_th_1);
      }
    }
  } else if (al_truthy(sc_ok) &&
    al_truthy(xa_be_a64_reg_ok_p(ig)) &&
    (((al_equal(mty, "f64") || al_equal(mty, "f32")) && (vx >= int64_t{0})) ||
      ((!(al_equal(mty, "b1"))) &&
        (!(al_equal(mty, "f64"))) &&
        (!(al_equal(mty, "f32"))) &&
        (al_truthy(xa_be_a64_reg_ok_p(vg)) || al_truthy(z_p))))) {
    const auto st0 = xa_be_a64_load_op_gpr(op_base, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, st);
    const auto st1 = al_if((!(disp_val == int64_t{0})), [&]() { return xa_be_a64_emit_add_off(int64_t{16}, int64_t{16}, disp_val, int64_t{17}, st0); }, [&]() { return st0; });
    if (al_equal(mty, "f64") || al_equal(mty, "f32")) {
      return xa_be_a64_emit(
        al_list(
          (al_equal(mty, "f64") ? al_sym("str-rd") : al_sym("str-rs")),
          vx,
          int64_t{16},
          ig,
          sbit
        ),
        st1
      );
    } else {
      const auto sop = [&]() -> AlVal {
        if (al_equal(mty, "i8")) {
          return al_sym("str-rb");
        } else if (al_equal(mty, "i16")) {
          return al_sym("str-rh");
        } else if (al_equal(mty, "i32")) {
          return al_sym("str-rw");
        } else {
          return al_sym("str-rx");
        }
      }();
      return xa_be_a64_emit(
        al_list(
          sop,
          al_if(al_truthy(z_p), [&]() { return int64_t{31}; }, [&]() { return vg; }),
          int64_t{16},
          ig,
          sbit
        ),
        st1
      );
    }
  } else if (al_truthy(sc_ok) &&
    (disp_val == int64_t{0}) &&
    al_truthy(xa_be_a64_reg_ok_p(bg)) &&
    (((al_equal(mty, "f64") || al_equal(mty, "f32")) && (vx >= int64_t{0})) ||
      ((!(al_equal(mty, "b1"))) &&
        (!(al_equal(mty, "f64"))) &&
        (!(al_equal(mty, "f32"))) &&
        (al_truthy(xa_be_a64_reg_ok_p(vg)) || al_truthy(z_p))))) {
    const auto st0 = xa_be_a64_load_op_gpr(op_idx, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, st);
    if (al_equal(mty, "f64") || al_equal(mty, "f32")) {
      return xa_be_a64_emit(
        al_list(
          (al_equal(mty, "f64") ? al_sym("str-rd") : al_sym("str-rs")),
          vx,
          bg,
          int64_t{16},
          sbit
        ),
        st0
      );
    } else {
      const auto sop = [&]() -> AlVal {
        if (al_equal(mty, "i8")) {
          return al_sym("str-rb");
        } else if (al_equal(mty, "i16")) {
          return al_sym("str-rh");
        } else if (al_equal(mty, "i32")) {
          return al_sym("str-rw");
        } else {
          return al_sym("str-rx");
        }
      }();
      return xa_be_a64_emit(
        al_list(
          sop,
          al_if(al_truthy(z_p), [&]() { return int64_t{31}; }, [&]() { return vg; }),
          bg,
          int64_t{16},
          sbit
        ),
        st0
      );
    }
  } else {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_idx_addr(
      int64_t{16},
      op_base,
      op_idx,
      op_sc,
      op_disp,
      loc_map,
      vmap,
      fr,
      data_map,
      _x_th_1
    );
    return xa_be_a64_store_to_mem(
      mty,
      int64_t{16},
      int64_t{0},
      op_val,
      nullptr,
      loc_map,
      vmap,
      fr,
      data_map,
      _x_th_2
    );
  }
}

/// Lower `l.store.wb`: write slot, fast-skip fixnums/nil and nursery-only writes when no arena is active,
/// and call `rt_rem_slot` only for old-gen or arena-active pointer writes.
[[nodiscard]] AlVal xa_be_a64_emit_store_wb(auto args, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
  const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
  const auto op_base = al_nth(int64_t{0}, rem);
  const auto op_off = al_nth(int64_t{1}, rem);
  const auto op_val = al_nth(int64_t{2}, rem);
  const auto v_var_p = al_eq(xa_air_v_op_tag(op_val), al_sym("var"));
  const auto vg = al_if(al_truthy(v_var_p), [&]() { return xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr)); }, [&]() { return int64_t{-1}; });
  const auto tmp0 = xa_be_a64_fr_tmp0(fr);
  const auto lskip_r = xa_be_a64_new_lbl(".Lwbs_", st);
  const auto lskip = al_head(lskip_r);
  const auto lcall_r = xa_be_a64_new_lbl(".Lwbc_", al_tail(lskip_r));
  const auto lcall = al_head(lcall_r);
  const auto st1 = [&]() -> AlVal {
    if (vg == int64_t{0}) {
      [[maybe_unused]] const auto _x_th_1 = al_tail(lcall_r);
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_store_off(
        al_sym("x"),
        int64_t{0},
        int64_t{29},
        tmp0,
        int64_t{17},
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_addr_add(
        int64_t{0},
        op_base,
        op_off,
        loc_map,
        vmap,
        fr,
        data_map,
        _x_th_2
      );
      return xa_be_a64_emit_load_off(
        al_sym("x"),
        int64_t{1},
        int64_t{29},
        tmp0,
        int64_t{17},
        _x_th_3
      );
    } else {
      [[maybe_unused]] const auto _x_th_1 = al_tail(lcall_r);
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_addr_add(
        int64_t{0},
        op_base,
        op_off,
        loc_map,
        vmap,
        fr,
        data_map,
        _x_th_1
      );
      return xa_be_a64_load_op_gpr(op_val, int64_t{1}, loc_map, vmap, fr, nullptr, data_map, _x_th_2);
    }
  }();
  [[maybe_unused]] const auto _x_th_1 = st1;
  [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{0}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("tst-bm"), int64_t{1}, int64_t{0}, int64_t{2}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("bcond"), "eq", lskip), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("cmp-i"), int64_t{1}, int64_t{7}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("bcond"), "eq", lskip), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{16}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_be_a64_emit(al_list(al_sym("sub-r"), int64_t{16}, int64_t{0}, int64_t{16}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{17}, int64_t{28}, int64_t{32}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_be_a64_emit(al_list(al_sym("cmp-r"), int64_t{16}, int64_t{17}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_be_a64_emit(al_list(al_sym("bcond"), "cs", lcall), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_be_a64_emit_load_off(
    al_sym("x"),
    int64_t{16},
    int64_t{28},
    int64_t{65496},
    int64_t{17},
    _x_th_11
  );
  [[maybe_unused]] const auto _x_th_13 = xa_be_a64_emit(al_list(al_sym("cbnz"), int64_t{16}, lcall), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xa_be_a64_emit(al_list(al_sym("lbl"), lskip), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = xa_be_a64_emit_cold(al_list(al_sym("lbl"), lcall), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = xa_be_a64_emit_cold(al_list(al_sym("bl"), "rt_rem_slot"), _x_th_15);
  return xa_be_a64_emit_cold(al_list(al_sym("b"), lskip), _x_th_16);
}

/// Index the RA cold-safepoint save plan by linear instruction position.
[[nodiscard]] AlVal xa_be_a64_save_plan_map(auto plan, auto m) {
  if (al_is_null(plan)) {
    return m;
  } else {
    return xa_be_a64_save_plan_map(
      al_tail(plan),
      al_put(m, al_head(al_head(plan)), al_tail(al_head(plan)))
    );
  }
}

/// Look up RA cold-safepoint save entries `((reg save-loc rk) ...)` for linear position `ipos`, or nil.
[[nodiscard]] AlVal xa_be_a64_csp_saves(auto ctx, auto ipos) {
  if (al_len(ctx) > int64_t{10}) {
    return al_get(al_at_c<10>(ctx), ipos);
  } else {
    return nullptr;
  }
}

/// Find the highest raw save slot index across one cold-safepoint position's save entries, at least `mx`.
[[nodiscard]] AlVal xa_be_a64_pairs_max_raw(auto pairs, auto mx) {
  if (al_is_null(pairs)) {
    return mx;
  } else if (al_truthy(xa_air_ra_raw_slot_p(al_nth(int64_t{1}, al_head(pairs))))) {
    return xa_be_a64_pairs_max_raw(
      al_tail(pairs),
      xa_be_a64_max2(mx, al_nth(int64_t{1}, al_nth(int64_t{1}, al_head(pairs))))
    );
  } else {
    return xa_be_a64_pairs_max_raw(al_tail(pairs), mx);
  }
}

/// Find the highest raw save slot index in a cold-safepoint save plan, at least `mx`.
[[nodiscard]] AlVal xa_be_a64_plan_max_raw(auto plan, auto mx) {
  if (al_is_null(plan)) {
    return mx;
  } else {
    return xa_be_a64_plan_max_raw(
      al_tail(plan),
      xa_be_a64_pairs_max_raw(al_tail(al_head(plan)), mx)
    );
  }
}

/// Emit cold-path stores saving every caller-saved register live across a cold safepoint into its save slot.
[[nodiscard]] AlVal xa_be_a64_emit_csp_saves_cold_onto(auto saves, auto fr, auto cold_acc) {
  if (al_is_null(saves)) {
    return cold_acc;
  } else {
    const auto sv = al_head(saves);
    const auto rx = xa_be_a64_resolve_loc(al_nth(int64_t{0}, sv), fr);
    const auto sx = xa_be_a64_resolve_loc(al_nth(int64_t{1}, sv), fr);
    const auto wk = (al_eq(al_head(rx), al_sym("fpr")) ? al_sym("d") : al_sym("x"));
    return xa_be_a64_emit_csp_saves_cold_onto(
      al_tail(saves),
      fr,
      xa_be_a64_emit_store_off_onto(
        wk,
        al_tail(rx),
        int64_t{29},
        al_tail(sx),
        int64_t{17},
        cold_acc
      )
    );
  }
}

/// Emit cold-path reloads restoring every caller-saved register after a cold-safepoint slow call.
[[nodiscard]] AlVal xa_be_a64_emit_csp_reloads_cold_onto(auto saves, auto fr, auto cold_acc) {
  if (al_is_null(saves)) {
    return cold_acc;
  } else {
    const auto sv = al_head(saves);
    const auto rx = xa_be_a64_resolve_loc(al_nth(int64_t{0}, sv), fr);
    const auto sx = xa_be_a64_resolve_loc(al_nth(int64_t{1}, sv), fr);
    const auto wk = (al_eq(al_head(rx), al_sym("fpr")) ? al_sym("d") : al_sym("x"));
    return xa_be_a64_emit_csp_reloads_cold_onto(
      al_tail(saves),
      fr,
      xa_be_a64_emit_load_off_onto(
        wk,
        al_tail(rx),
        int64_t{29},
        al_tail(sx),
        int64_t{17},
        cold_acc
      )
    );
  }
}

/// Reset every counted GC save slot in `saves` to tagged nil (7) on the cold path so no stale root outlives the call.
[[nodiscard]] AlVal xa_be_a64_emit_csp_scrub_gc_cold_onto(auto saves, auto fr, auto nil_loaded, auto cold_acc) {
  if (al_is_null(saves)) {
    return cold_acc;
  } else {
    const auto sv = al_head(saves);
    const auto sl = al_nth(int64_t{1}, sv);
    if (!al_truthy(xa_air_ra_gc_slot_p(sl))) {
      return xa_be_a64_emit_csp_scrub_gc_cold_onto(al_tail(saves), fr, nil_loaded, cold_acc);
    } else {
      const auto off = al_tail(xa_be_a64_resolve_loc(sl, fr));
      const auto c0 = al_if(al_truthy(nil_loaded), [&]() { return cold_acc; }, [&]() { return al_cons(al_list(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}), cold_acc); });
      const auto c1 = xa_be_a64_emit_store_off_onto(
        al_sym("x"),
        int64_t{16},
        int64_t{29},
        off,
        int64_t{17},
        c0
      );
      const auto keep_nil = ((off >= int64_t{-16777215}) && (off <= int64_t{16777215}));
      return xa_be_a64_emit_csp_scrub_gc_cold_onto(al_tail(saves), fr, keep_nil, c1);
    }
  }
}

/// Emit cold-path saves for a cold safepoint onto codegen state.
[[nodiscard]] AlVal xa_be_a64_emit_csp_saves_cold(auto saves, auto fr, auto st) {
  if (al_is_null(saves)) {
    return st;
  } else {
    return al_list(
      al_nth(int64_t{0}, st),
      xa_be_a64_emit_csp_saves_cold_onto(saves, fr, al_nth(int64_t{1}, st)),
      al_nth(int64_t{2}, st)
    );
  }
}

/// Emit cold-path reloads followed by GC-save-slot nil scrubbing onto codegen state.
[[nodiscard]] AlVal xa_be_a64_emit_csp_restores_cold(auto saves, auto fr, auto st) {
  if (al_is_null(saves)) {
    return st;
  } else {
    const auto c1 = xa_be_a64_emit_csp_reloads_cold_onto(saves, fr, al_nth(int64_t{1}, st));
    const auto c2 = xa_be_a64_emit_csp_scrub_gc_cold_onto(saves, fr, nullptr, c1);
    return al_list(al_nth(int64_t{0}, st), c2, al_nth(int64_t{2}, st));
  }
}

/// Emit fast bump-pointer allocation (`x27`/`x26`) for constant 8B-aligned sizes, supporting batched
/// nursery checks (`alloc-batch-total` / `alloc-batch-member`) and cold-safepoint `rt_alloc` fallback.
[[nodiscard]] AlVal xa_be_a64_emit_alloc_const_fast(auto dst_xloc, auto n, auto ntot, auto hdr, auto batch_member_p, auto saves, auto fr, auto st) {
  const auto dg = xa_be_a64_op_gpr_id(dst_xloc);
  const auto r_dst = al_if((dg >= int64_t{0}), [&]() { return dg; }, [&]() { return int64_t{17}; });
  if (al_truthy(batch_member_p)) {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("mov-rr"), r_dst, int64_t{27}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_add_off(int64_t{27}, int64_t{27}, n, int64_t{16}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_imm64(int64_t{16}, hdr, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{16}, r_dst, int64_t{0}), _x_th_4);
    return xa_be_a64_store_gpr(dst_xloc, r_dst, _x_th_5);
  } else {
    const auto lslow_r = xa_be_a64_new_lbl(".Lalslow_", st);
    const auto lslow = al_head(lslow_r);
    const auto ldone_r = xa_be_a64_new_lbl(".Laldon_", al_tail(lslow_r));
    const auto ldone = al_head(ldone_r);
    const auto st1a = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_tail(ldone_r);
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_add_off(int64_t{16}, int64_t{27}, ntot, int64_t{17}, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cmp-r"), int64_t{16}, int64_t{26}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("bcond"), "hi", lslow), _x_th_3);
      return xa_be_a64_emit(al_list(al_sym("mov-rr"), r_dst, int64_t{27}), _x_th_4);
    }();
    const auto st1 = al_if((ntot == n), [&]() { return xa_be_a64_emit(al_list(al_sym("mov-rr"), int64_t{27}, int64_t{16}), st1a); }, [&]() { return xa_be_a64_emit_add_off(int64_t{27}, int64_t{27}, n, int64_t{16}, st1a); });
    const auto st2 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_cold(al_list(al_sym("lbl"), lslow), _x_th_1);
      return xa_be_a64_emit_csp_saves_cold(saves, fr, _x_th_2);
    }();
    const auto st2b = al_list(
      al_nth(int64_t{0}, st2),
      xa_be_a64_emit_imm64_onto(int64_t{0}, ntot, al_nth(int64_t{1}, st2)),
      al_nth(int64_t{2}, st2)
    );
    const auto st2c = xa_be_a64_emit_cold(al_list(al_sym("bl"), "rt_alloc"), st2b);
    const auto st3 = [&]() -> AlVal {
      if (ntot > n) {
        const auto c3 = xa_be_a64_emit_add_off_onto(
          int64_t{27},
          int64_t{0},
          n,
          int64_t{17},
          al_nth(int64_t{1}, st2c)
        );
        return al_list(al_nth(int64_t{0}, st2c), c3, al_nth(int64_t{2}, st2c));
      } else {
        return st2c;
      }
    }();
    if (dg >= int64_t{0}) {
      const auto st4 = al_if((dg == int64_t{0}), [&]() { return st3; }, [&]() { return xa_be_a64_emit_cold(al_list(al_sym("mov-rr"), dg, int64_t{0}), st3); });
      const auto st5 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st4;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_csp_restores_cold(saves, fr, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_cold(al_list(al_sym("b"), ldone), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("lbl"), ldone), _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit_imm64(int64_t{16}, hdr, _x_th_4);
        return xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{16}, dg, int64_t{0}), _x_th_5);
      }();
      return st5;
    } else {
      const auto c_hdr = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = al_nth(int64_t{1}, st3);
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_imm64_onto(int64_t{16}, hdr, _x_th_1);
        return al_cons(al_list(al_sym("str-x"), int64_t{16}, int64_t{0}, int64_t{0}), _x_th_2);
      }();
      const auto c_st = [&]() -> AlVal {
        if (al_is_null(dst_xloc)) {
          return c_hdr;
        } else if (al_eq(al_head(dst_xloc), al_sym("mem"))) {
          return xa_be_a64_emit_store_off_onto(
            al_sym("x"),
            int64_t{0},
            int64_t{29},
            al_tail(dst_xloc),
            int64_t{17},
            c_hdr
          );
        } else if (al_eq(al_head(dst_xloc), al_sym("fpr"))) {
          return al_cons(al_list(al_sym("fmov-dx"), al_tail(dst_xloc), int64_t{0}), c_hdr);
        } else {
          return c_hdr;
        }
      }();
      const auto st4 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = al_list(al_nth(int64_t{0}, st3), c_st, al_nth(int64_t{2}, st3));
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_csp_restores_cold(saves, fr, _x_th_1);
        return xa_be_a64_emit_cold(al_list(al_sym("b"), ldone), _x_th_2);
      }();
      [[maybe_unused]] const auto _x_th_1 = st4;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_imm64(int64_t{16}, hdr, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_store_gpr(dst_xloc, int64_t{17}, _x_th_3);
      return xa_be_a64_emit(al_list(al_sym("lbl"), ldone), _x_th_4);
    }
  }
}

/// Lower `l.alloc` and `l.alloc.fill`: const bump fast path or dynamic bounds/alignment check,
/// cold `rt_alloc` slow path (with cold-safepoint saves/restores for `l.alloc`), fill loop, and write barrier.
[[nodiscard]] AlVal xa_be_a64_emit_alloc(auto dst_xloc, auto args, auto attrs, auto fill_p, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto saves, auto st) {
  const auto op_sz = al_nth(int64_t{0}, args);
  const auto op_hdr = al_nth(int64_t{1}, args);
  const auto sz_imm_p = al_and(
    al_eq(xa_air_v_op_tag(op_sz), al_sym("imm-i")),
    [&]() -> AlVal {
      return xa_be_a64_i32_fits(xa_air_v_op_arg1(op_sz));
    }
  );
  const auto imm_raw_sz = al_if(al_truthy(sz_imm_p), [&]() { return xa_air_v_op_arg1(op_sz); }, [&]() { return int64_t{0}; });
  const auto imm_oob = al_and(
    sz_imm_p,
    [&]() -> AlVal {
      return ((imm_raw_sz < int64_t{0}) || (imm_raw_sz > int64_t{536870912}));
    }
  );
  const auto imm_eff_sz = [&]() -> AlVal {
    if (al_truthy(sz_imm_p) && (!al_truthy(imm_oob))) {
      const auto a = xa_be_a64_align_up(imm_raw_sz, int64_t{8});
      if (a < int64_t{8}) {
        return int64_t{8};
      } else {
        return a;
      }
    } else {
      return int64_t{0};
    }
  }();
  const auto const_fast_p = al_and((!al_truthy(fill_p)), [&]() -> AlVal { return xa_be_a64_alloc_const_fast_p(args); });
  if (al_truthy(const_fast_p)) {
    return xa_be_a64_emit_alloc_const(dst_xloc, attrs, fr, saves, st, op_hdr, imm_eff_sz);
  } else {
    return xa_be_a64_emit_alloc_dyn(
      dst_xloc,
      args,
      fill_p,
      valtbl,
      loc_map,
      vmap,
      fr,
      data_map,
      saves,
      st,
      op_sz,
      op_hdr,
      sz_imm_p,
      imm_oob,
      imm_eff_sz
    );
  }
}

/// Lower an `l.alloc` whose constant size takes the bump fast path, honoring `alloc-batch-total` batching hints.
// local
[[nodiscard]] AlVal xa_be_a64_emit_alloc_const(auto dst_xloc, auto attrs, auto fr, auto saves, auto st, auto op_hdr, auto imm_eff_sz) {
  const auto batch_member_p = xa_be_a64_attr_flag_p(attrs, "alloc-batch-member");
  const auto bt_h = xa_air_v_get_attr(attrs, "alloc-batch-total");
  const auto ntot = [&]() -> AlVal {
    if ((!al_is_null(bt_h)) &&
      al_is_int(al_tail(bt_h)) &&
      (al_tail(bt_h) >= imm_eff_sz) &&
      (al_tail(bt_h) <= int64_t{32768})) {
      return al_tail(bt_h);
    } else {
      return imm_eff_sz;
    }
  }();
  return xa_be_a64_emit_alloc_const_fast(
    dst_xloc,
    imm_eff_sz,
    ntot,
    xa_air_v_op_arg1(op_hdr),
    batch_member_p,
    saves,
    fr,
    st
  );
}

/// Lower a dynamic or `l.alloc.fill` allocation: bounds/alignment check, cold `rt_alloc` slow path with cold-safepoint
/// saves/restores, then the fill loop (via `xa-be-a64-emit-alloc-fill-loop`) or the plain result store.
// local
[[nodiscard]] AlVal xa_be_a64_emit_alloc_dyn(auto dst_xloc, auto args, auto fill_p, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto saves, auto st, auto op_sz, auto op_hdr, auto sz_imm_p, auto imm_oob, auto imm_eff_sz) {
  const auto op_fill = al_if(al_truthy(fill_p), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; });
  const auto val_fill_p = al_and(
    fill_p,
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto ft = xa_air_v_op_tag(op_fill);
        if (al_eq(ft, al_sym("var"))) {
          const auto fty = xa_air_v_op_type(op_fill, valtbl);
          return (al_is_null(fty) || al_equal(al_str(fty), "val"));
        } else {
          return (al_eq(ft, al_sym("imm-nil")) ||
            al_eq(ft, al_sym("imm-t")) ||
            al_eq(ft, al_sym("imm-sym")) ||
            al_eq(ft, al_sym("imm-str")) ||
            al_eq(ft, al_sym("imm-data")) ||
            al_eq(ft, al_sym("imm-quote")));
        }
      }();
    }
  );
  const auto lslow_r = xa_be_a64_new_lbl(".Lalslow_", st);
  const auto lslow = al_head(lslow_r);
  const auto ldone_r = xa_be_a64_new_lbl(".Laldon_", al_tail(lslow_r));
  const auto ldone = al_head(ldone_r);
  const auto tmp0 = xa_be_a64_fr_tmp0(fr);
  const auto tmp1 = xa_be_a64_fr_tmp1(fr);
  const auto tmp2 = xa_be_a64_fr_tmp2(fr);
  const auto tmp3 = xa_be_a64_fr_tmp3(fr);
  const auto fill_stage_off = xa_be_a64_stage_slot_off(fr, int64_t{0});
  const auto fill_slot = al_if(al_truthy(val_fill_p), [&]() { return fill_stage_off; }, [&]() { return tmp2; });
  const auto st1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(ldone_r);
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(op_sz, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_store_off(
      al_sym("x"),
      int64_t{16},
      int64_t{29},
      tmp0,
      int64_t{17},
      _x_th_2
    );
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_load_op_gpr(
      op_hdr,
      int64_t{16},
      loc_map,
      vmap,
      fr,
      nullptr,
      data_map,
      _x_th_3
    );
    return xa_be_a64_emit_store_off(
      al_sym("x"),
      int64_t{16},
      int64_t{29},
      tmp1,
      int64_t{17},
      _x_th_4
    );
  }();
  const auto st2a = [&]() -> AlVal {
    if (al_truthy(fill_p)) {
      [[maybe_unused]] const auto _x_th_1 = st1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
        op_fill,
        int64_t{16},
        loc_map,
        vmap,
        fr,
        val_fill_p,
        data_map,
        _x_th_1
      );
      return xa_be_a64_emit_store_off(
        al_sym("x"),
        int64_t{16},
        int64_t{29},
        fill_slot,
        int64_t{17},
        _x_th_2
      );
    } else {
      return st1;
    }
  }();
  const auto st2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = st2a;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(
      al_sym("x"),
      int64_t{0},
      int64_t{29},
      tmp0,
      int64_t{17},
      _x_th_1
    );
    return xa_be_a64_emit_load_off(
      al_sym("x"),
      int64_t{1},
      int64_t{29},
      tmp1,
      int64_t{17},
      _x_th_2
    );
  }();
  const auto st3 = [&]() -> AlVal {
    if (al_truthy(imm_oob)) {
      return xa_be_a64_emit(al_list(al_sym("b"), lslow), st2);
    } else if (al_truthy(sz_imm_p)) {
      [[maybe_unused]] const auto _x_th_1 = st2;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_imm64(int64_t{16}, imm_eff_sz, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_store_off(
        al_sym("x"),
        int64_t{16},
        int64_t{29},
        tmp0,
        int64_t{17},
        _x_th_2
      );
      return xa_be_a64_emit_add_off(int64_t{16}, int64_t{27}, imm_eff_sz, int64_t{17}, _x_th_3);
    } else {
      const auto lnz_r = xa_be_a64_new_lbl(".Laln0_", st2);
      const auto lnz = al_head(lnz_r);
      [[maybe_unused]] const auto _x_th_1 = al_tail(lnz_r);
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_imm64(int64_t{16}, int64_t{536870912}, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cmp-r"), int64_t{0}, int64_t{16}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("bcond"), "hi", lslow), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("bcond"), "gt", lnz), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit(al_list(al_sym("movz"), int64_t{0}, int64_t{8}, int64_t{0}), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = xa_be_a64_emit(al_list(al_sym("lbl"), lnz), _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = xa_be_a64_emit(al_list(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{7}), _x_th_8);
      [[maybe_unused]] const auto _x_th_10 = xa_be_a64_emit_bitm(
        al_sym("and-bm"),
        al_sym("and-r"),
        int64_t{0},
        int64_t{0},
        int64_t{-8},
        int64_t{16},
        _x_th_9
      );
      [[maybe_unused]] const auto _x_th_11 = xa_be_a64_emit_store_off(
        al_sym("x"),
        int64_t{0},
        int64_t{29},
        tmp0,
        int64_t{17},
        _x_th_10
      );
      return xa_be_a64_emit(al_list(al_sym("add-r"), int64_t{16}, int64_t{27}, int64_t{0}), _x_th_11);
    }
  }();
  const auto st4 = [&]() -> AlVal {
    if (al_truthy(imm_oob)) {
      return st3;
    } else {
      [[maybe_unused]] const auto _x_th_1 = st3;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("cmp-r"), int64_t{16}, int64_t{26}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("bcond"), "hi", lslow), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("mov-rr"), int64_t{0}, int64_t{27}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("mov-rr"), int64_t{27}, int64_t{16}), _x_th_4);
      return xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{0}), _x_th_5);
    }
  }();
  const auto st5a = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = st4;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_cold(al_list(al_sym("lbl"), lslow), _x_th_1);
    return xa_be_a64_emit_csp_saves_cold(saves, fr, _x_th_2);
  }();
  const auto st5b = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(
      al_nth(int64_t{0}, st5a),
      xa_be_a64_emit_load_off_onto(
        al_sym("x"),
        int64_t{0},
        int64_t{29},
        tmp0,
        int64_t{17},
        al_nth(int64_t{1}, st5a)
      ),
      al_nth(int64_t{2}, st5a)
    );
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_cold(al_list(al_sym("bl"), "rt_alloc"), _x_th_1);
    return xa_be_a64_emit_csp_restores_cold(saves, fr, _x_th_2);
  }();
  const auto c_body2 = [&]() -> AlVal {
    const auto l1 = xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{1},
      int64_t{29},
      tmp1,
      int64_t{17},
      al_nth(int64_t{1}, st5b)
    );
    const auto l2 = al_cons(al_list(al_sym("str-x"), int64_t{1}, int64_t{0}, int64_t{0}), l1);
    const auto l3 = al_cons(al_list(al_sym("b"), ldone), l2);
    return l3;
  }();
  const auto st5 = al_list(al_nth(int64_t{0}, st5b), c_body2, al_nth(int64_t{2}, st5b));
  const auto st6 = xa_be_a64_emit(al_list(al_sym("lbl"), ldone), st5);
  if (!al_truthy(fill_p)) {
    return xa_be_a64_store_gpr(dst_xloc, int64_t{0}, st6);
  } else {
    return xa_be_a64_emit_alloc_fill_loop(
      dst_xloc,
      op_hdr,
      val_fill_p,
      tmp0,
      tmp1,
      tmp2,
      tmp3,
      fill_stage_off,
      fill_slot,
      st6
    );
  }
}

/// Emit the `l.alloc.fill` loop that stores the fill value into every payload word, plus the write-barrier pass
/// for heap-valued fills, then store the result.
// local
[[nodiscard]] AlVal xa_be_a64_emit_alloc_fill_loop(auto dst_xloc, auto op_hdr, auto val_fill_p, auto tmp0, auto tmp1, auto tmp2, auto tmp3, auto fill_stage_off, auto fill_slot, auto st6) {
  const auto lloop_r = xa_be_a64_new_lbl(".Lalfill_", st6);
  const auto lloop = al_head(lloop_r);
  const auto lfend_r = xa_be_a64_new_lbl(".Lalfdn_", al_tail(lloop_r));
  const auto lfend = al_head(lfend_r);
  const auto st7 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(lfend_r);
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(
      al_sym("x"),
      int64_t{1},
      int64_t{29},
      tmp0,
      int64_t{17},
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_load_off(
      al_sym("x"),
      int64_t{2},
      int64_t{29},
      fill_slot,
      int64_t{17},
      _x_th_2
    );
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("add-i"), int64_t{3}, int64_t{0}, int64_t{8}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("add-r"), int64_t{4}, int64_t{0}, int64_t{1}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("lbl"), lloop), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit(al_list(al_sym("cmp-r"), int64_t{3}, int64_t{4}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_a64_emit(al_list(al_sym("bcond"), "cs", lfend), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{2}, int64_t{3}, int64_t{0}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_be_a64_emit(al_list(al_sym("add-i"), int64_t{3}, int64_t{3}, int64_t{8}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_be_a64_emit(al_list(al_sym("b"), lloop), _x_th_10);
    return xa_be_a64_emit(al_list(al_sym("lbl"), lfend), _x_th_11);
  }();
  if ((!al_truthy(val_fill_p)) ||
    (al_eq(xa_air_v_op_tag(op_hdr), al_sym("imm-i")) &&
      (!(al_truthy(xa_air_v_hdr_kind_has_val_p(al_mod(xa_air_v_op_arg1(op_hdr), int64_t{256}))))))) {
    return xa_be_a64_store_gpr(dst_xloc, int64_t{0}, st7);
  } else {
    const auto lwb_r = xa_be_a64_new_lbl(".Lalwb_", st7);
    const auto lwb = al_head(lwb_r);
    const auto lwbn_r = xa_be_a64_new_lbl(".Lalwbn_", al_tail(lwb_r));
    const auto lwbn = al_head(lwbn_r);
    const auto lwbdn_r = xa_be_a64_new_lbl(".Lalwbdn_", al_tail(lwbn_r));
    const auto lwbdn = al_head(lwbdn_r);
    const auto lskip_r = xa_be_a64_new_lbl(".Lalwbsk_", al_tail(lwbdn_r));
    const auto lskip = al_head(lskip_r);
    const auto wb_start = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(op_hdr), al_sym("imm-i")) &&
        (al_mod(xa_air_v_op_arg1(op_hdr), int64_t{256}) == int64_t{104})) {
        return int64_t{16};
      } else {
        return int64_t{8};
      }
    }();
    const auto st8 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_tail(lskip_r);
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("tst-bm"), int64_t{2}, int64_t{0}, int64_t{2}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("bcond"), "eq", lskip), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("cmp-i"), int64_t{2}, int64_t{7}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("bcond"), "eq", lskip), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{5}, int64_t{28}, int64_t{16}), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit(al_list(al_sym("sub-r"), int64_t{16}, int64_t{0}, int64_t{5}), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{5}, int64_t{28}, int64_t{32}), _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = xa_be_a64_emit(al_list(al_sym("cmp-r"), int64_t{16}, int64_t{5}), _x_th_8);
      [[maybe_unused]] const auto _x_th_10 = xa_be_a64_emit(al_list(al_sym("bcond"), "cs", lwb), _x_th_9);
      [[maybe_unused]] const auto _x_th_11 = xa_be_a64_emit_load_off(
        al_sym("x"),
        int64_t{16},
        int64_t{28},
        int64_t{65496},
        int64_t{17},
        _x_th_10
      );
      [[maybe_unused]] const auto _x_th_12 = xa_be_a64_emit(al_list(al_sym("cbnz"), int64_t{16}, lwb), _x_th_11);
      [[maybe_unused]] const auto _x_th_13 = xa_be_a64_emit(al_list(al_sym("b"), lskip), _x_th_12);
      [[maybe_unused]] const auto _x_th_14 = xa_be_a64_emit(al_list(al_sym("lbl"), lwb), _x_th_13);
      [[maybe_unused]] const auto _x_th_15 = xa_be_a64_emit_store_off(
        al_sym("x"),
        int64_t{0},
        int64_t{29},
        tmp1,
        int64_t{17},
        _x_th_14
      );
      [[maybe_unused]] const auto _x_th_16 = xa_be_a64_emit(al_list(al_sym("add-i"), int64_t{3}, int64_t{0}, wb_start), _x_th_15);
      [[maybe_unused]] const auto _x_th_17 = xa_be_a64_emit_store_off(
        al_sym("x"),
        int64_t{3},
        int64_t{29},
        tmp2,
        int64_t{17},
        _x_th_16
      );
      [[maybe_unused]] const auto _x_th_18 = xa_be_a64_emit_store_off(
        al_sym("x"),
        int64_t{4},
        int64_t{29},
        tmp3,
        int64_t{17},
        _x_th_17
      );
      [[maybe_unused]] const auto _x_th_19 = xa_be_a64_emit(al_list(al_sym("lbl"), lwbn), _x_th_18);
      [[maybe_unused]] const auto _x_th_20 = xa_be_a64_emit_load_off(
        al_sym("x"),
        int64_t{3},
        int64_t{29},
        tmp2,
        int64_t{17},
        _x_th_19
      );
      [[maybe_unused]] const auto _x_th_21 = xa_be_a64_emit_load_off(
        al_sym("x"),
        int64_t{4},
        int64_t{29},
        tmp3,
        int64_t{17},
        _x_th_20
      );
      [[maybe_unused]] const auto _x_th_22 = xa_be_a64_emit(al_list(al_sym("cmp-r"), int64_t{3}, int64_t{4}), _x_th_21);
      [[maybe_unused]] const auto _x_th_23 = xa_be_a64_emit(al_list(al_sym("bcond"), "cs", lwbdn), _x_th_22);
      [[maybe_unused]] const auto _x_th_24 = xa_be_a64_emit(al_list(al_sym("mov-rr"), int64_t{0}, int64_t{3}), _x_th_23);
      [[maybe_unused]] const auto _x_th_25 = xa_be_a64_emit_load_off(
        al_sym("x"),
        int64_t{1},
        int64_t{29},
        fill_stage_off,
        int64_t{17},
        _x_th_24
      );
      [[maybe_unused]] const auto _x_th_26 = xa_be_a64_emit(al_list(al_sym("bl"), "rt_rem_slot"), _x_th_25);
      [[maybe_unused]] const auto _x_th_27 = xa_be_a64_emit_load_off(
        al_sym("x"),
        int64_t{3},
        int64_t{29},
        tmp2,
        int64_t{17},
        _x_th_26
      );
      [[maybe_unused]] const auto _x_th_28 = xa_be_a64_emit(al_list(al_sym("add-i"), int64_t{3}, int64_t{3}, int64_t{8}), _x_th_27);
      [[maybe_unused]] const auto _x_th_29 = xa_be_a64_emit_store_off(
        al_sym("x"),
        int64_t{3},
        int64_t{29},
        tmp2,
        int64_t{17},
        _x_th_28
      );
      [[maybe_unused]] const auto _x_th_30 = xa_be_a64_emit(al_list(al_sym("b"), lwbn), _x_th_29);
      [[maybe_unused]] const auto _x_th_31 = xa_be_a64_emit(al_list(al_sym("lbl"), lwbdn), _x_th_30);
      [[maybe_unused]] const auto _x_th_32 = xa_be_a64_emit_load_off(
        al_sym("x"),
        int64_t{0},
        int64_t{29},
        tmp1,
        int64_t{17},
        _x_th_31
      );
      [[maybe_unused]] const auto _x_th_33 = xa_be_a64_emit(al_list(al_sym("lbl"), lskip), _x_th_32);
      [[maybe_unused]] const auto _x_th_34 = xa_be_a64_emit(al_list(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}), _x_th_33);
      return xa_be_a64_emit_store_off(
        al_sym("x"),
        int64_t{16},
        int64_t{29},
        fill_stage_off,
        int64_t{17},
        _x_th_34
      );
    }();
    return xa_be_a64_store_gpr(dst_xloc, int64_t{0}, st8);
  }
}

/// Initialize captured environment slots of a newly allocated closure via `rt_rem_slot` write barriers.
[[nodiscard]] AlVal xa_be_a64_emit_fill_clo_env(auto envs, auto idx, auto fr, auto st) {
  if (al_is_null(envs)) {
    return st;
  } else {
    const auto clo_off = xa_be_a64_stage_slot_off(fr, int64_t{0});
    const auto env_off = xa_be_a64_stage_slot_off(fr, al_fx_add(idx, int64_t{1}));
    const auto slot_off = al_fx_add(int64_t{36}, al_fx_mul(int64_t{8}, idx));
    return xa_be_a64_emit_fill_clo_env(
      al_tail(envs),
      al_fx_add(idx, int64_t{1}),
      fr,
      [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(
          al_sym("x"),
          int64_t{0},
          int64_t{29},
          clo_off,
          int64_t{17},
          _x_th_1
        );
        [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_add_off(int64_t{0}, int64_t{0}, slot_off, int64_t{17}, _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_load_off(
          al_sym("x"),
          int64_t{1},
          int64_t{29},
          env_off,
          int64_t{17},
          _x_th_3
        );
        return xa_be_a64_emit(al_list(al_sym("bl"), "rt_rem_slot"), _x_th_4);
      }()
    );
  }
}

/// Store operands sequentially into GC-rooted staging slots across a safepoint.
[[nodiscard]] AlVal xa_be_a64_stage_args_loop(auto args, auto idx, auto base_slot, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_is_null(args)) {
    return st;
  } else {
    const auto off = xa_be_a64_gc_slot_off(al_fx_add(base_slot, idx));
    return xa_be_a64_stage_args_loop(
      al_tail(args),
      al_fx_add(idx, int64_t{1}),
      base_slot,
      loc_map,
      vmap,
      fr,
      data_map,
      xa_be_a64_move_op_to_xloc(
        al_cons(al_sym("mem"), off),
        al_head(args),
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        st
      )
    );
  }
}

/// Stage variadic/closure arguments in reverse GC-slot order so `[argv_ptr + 8*j]` ascends with `j`.
[[nodiscard]] AlVal xa_be_a64_stage_argv_loop(auto args, auto j, auto argc, auto fr, auto loc_map, auto vmap, auto data_map, auto st) {
  if (al_is_null(args)) {
    return st;
  } else {
    const auto off = xa_be_a64_gc_slot_off(al_fx_add(xa_be_a64_fr_stage_start(fr), al_fx_sub(al_fx_sub(argc, int64_t{1}), j)));
    return xa_be_a64_stage_argv_loop(
      al_tail(args),
      al_fx_add(j, int64_t{1}),
      argc,
      fr,
      loc_map,
      vmap,
      data_map,
      xa_be_a64_move_op_to_xloc(
        al_cons(al_sym("mem"), off),
        al_head(args),
        loc_map,
        vmap,
        fr,
        nullptr,
        data_map,
        st
      )
    );
  }
}

/// Tail-recursively overwrite staged GC slots with tagged nil (`x16 = 7`), pairing adjacent slots into `stp-off` when in range.
[[nodiscard]] AlVal xa_be_a64_scrub_stage_slots_loop(auto idx, auto cnt, auto fr, auto st) {
  if (idx >= cnt) {
    return st;
  } else {
    const auto off = xa_be_a64_stage_slot_off(fr, idx);
    if ((al_fx_add(idx, int64_t{1}) < cnt) &&
      (al_fx_sub(off, int64_t{8}) >= int64_t{-512}) &&
      (al_fx_sub(off, int64_t{8}) <= int64_t{504}) &&
      (al_mod(off, int64_t{8}) == int64_t{0})) {
      return xa_be_a64_scrub_stage_slots_loop(
        al_fx_add(idx, int64_t{2}),
        cnt,
        fr,
        xa_be_a64_emit(
          al_list(
            al_sym("stp-off"),
            int64_t{16},
            int64_t{16},
            int64_t{29},
            al_div(al_fx_sub(off, int64_t{8}), int64_t{8})
          ),
          st
        )
      );
    } else {
      return xa_be_a64_scrub_stage_slots_loop(
        al_fx_add(idx, int64_t{1}),
        cnt,
        fr,
        xa_be_a64_emit_store_off(al_sym("x"), int64_t{16}, int64_t{29}, off, int64_t{17}, st)
      );
    }
  }
}

/// Scrub used GC staging slots back to tagged nil after a call so dead pointers are not retained.
[[nodiscard]] AlVal xa_be_a64_scrub_stage_slots(auto cnt, auto fr, auto st) {
  if (cnt <= int64_t{0}) {
    return st;
  } else {
    const auto st1 = xa_be_a64_emit(al_list(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}), st);
    return xa_be_a64_scrub_stage_slots_loop(int64_t{0}, cnt, fr, st1);
  }
}

/// Lower `h.clo.new`: load static tag-4 closure pointer when 0 captures, else stage captures,
/// call `rt_alloc_clo`, populate env slots with write barriers, and scrub staging slots.
[[nodiscard]] AlVal xa_be_a64_emit_clo_new(auto dst_xloc, auto args, auto fn_lbl_map, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto fname = xa_air_v_callee_name(args);
  const auto envs = al_tail(args);
  const auto nenv = xa_list_len(envs);
  if (nenv == int64_t{0}) {
    const auto clbl = xa_be_a64_clo_lbl(fname, fn_lbl_map);
    if (al_is_null(clbl)) {
      throw std::runtime_error(al_str(al_cat("Unknown builtin closure: ", fname)));
    } else {
      const auto r_d = al_if((xa_be_a64_op_gpr_id(dst_xloc) >= int64_t{0}), [&]() { return xa_be_a64_op_gpr_id(dst_xloc); }, [&]() { return int64_t{16}; });
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("adr-lbl-add"), r_d, clbl, int64_t{4}), _x_th_1);
      return xa_be_a64_store_gpr(dst_xloc, r_d, _x_th_2);
    }
  } else {
    const auto flbl = xa_be_a64_fn_lbl(fname, fn_lbl_map);
    const auto fh = al_if(al_is_null(fn_lbl_map), [&]() { return nullptr; }, [&]() { return al_get(fn_lbl_map, fname); });
    const auto arity = al_if(al_is_null(fh), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{2}, fh); });
    const auto clo_off = xa_be_a64_stage_slot_off(fr, int64_t{0});
    const auto st1 = xa_be_a64_stage_args_loop(
      envs,
      int64_t{1},
      xa_be_a64_fr_stage_start(fr),
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
    [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("adr-lbl"), int64_t{0}, flbl), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_imm64(int64_t{1}, arity, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_imm64(int64_t{2}, nenv, _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("movz"), int64_t{3}, int64_t{7}, int64_t{0}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_a64_emit(al_list(al_sym("bl"), "rt_alloc_clo"), _x_th_5);
      return xa_be_a64_emit_store_off(
        al_sym("x"),
        int64_t{0},
        int64_t{29},
        clo_off,
        int64_t{17},
        _x_th_6
      );
    }();
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_fill_clo_env(envs, int64_t{0}, fr, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_load_gpr(al_cons(al_sym("mem"), clo_off), int64_t{0}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_scrub_stage_slots(al_fx_add(int64_t{1}, nenv), fr, _x_th_3);
    return xa_be_a64_store_gpr(dst_xloc, int64_t{0}, _x_th_4);
  }
}

/// Direct fixed-arg call setup (a0..a7 -> x0..x7, d0..d7, overflow -> [x28 + 512..])
[[nodiscard]] AlVal xa_be_a64_split_call_args(auto args, auto gidx, auto fidx, auto eidx, auto vmap, auto valtbl, auto loc_map, auto reg_pairs, auto imm_regs, auto extras) {
  if (al_is_null(args)) {
    if (eidx > int64_t{1024}) {
      throw std::runtime_error(al_str(al_cat("A64 call extra-args overflow: max 1024 qwords, got ", al_str(eidx))));
    } else {
      return al_list(al_reverse(reg_pairs), al_reverse(imm_regs), al_reverse(extras), eidx);
    }
  } else {
    const auto op = al_head(args);
    const auto tag = xa_air_v_op_tag(op);
    const auto oty = xa_air_v_op_type(op, valtbl);
    const auto rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(al_if(al_is_null(oty), [&]() { return "val"; }, [&]() { return oty; })));
    const auto fp_or_simd = (al_eq(rk, al_sym("fp")) || al_eq(rk, al_sym("simd")));
    const auto simd_p = al_eq(rk, al_sym("simd"));
    const auto targs = sexp("x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7");
    const auto tfp = sexp("d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7");
    if (al_truthy(fp_or_simd)) {
      if (al_truthy(xa_air_int_fp_arg_reg_p(nullptr, fidx))) {
        const auto dst_reg = al_nth(fidx, tfp);
        if (al_eq(tag, al_sym("var"))) {
          const auto loc0 = xa_be_a64_ra_loc(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)));
          const auto loc = al_if((al_truthy(simd_p) && al_truthy(xa_air_ra_raw_slot_p(loc0))), [&]() { return al_list(al_sym("simd-slot"), al_nth(int64_t{1}, loc0)); }, [&]() { return loc0; });
          return xa_be_a64_split_call_args(
            al_tail(args),
            gidx,
            al_fx_add(fidx, int64_t{1}),
            eidx,
            vmap,
            valtbl,
            loc_map,
            al_cons(al_cons(dst_reg, loc), reg_pairs),
            imm_regs,
            extras
          );
        } else {
          return xa_be_a64_split_call_args(
            al_tail(args),
            gidx,
            al_fx_add(fidx, int64_t{1}),
            eidx,
            vmap,
            valtbl,
            loc_map,
            reg_pairs,
            al_cons(al_cons(dst_reg, op), imm_regs),
            extras
          );
        }
      } else if (!(al_truthy(xa_be_a64_extra_arg_slot_ok_p(eidx, rk)))) {
        throw std::runtime_error(al_str(al_cat("A64 call extra-args overflow at slot ", al_str(eidx))));
      } else {
        return xa_be_a64_split_call_args(
          al_tail(args),
          gidx,
          al_fx_add(fidx, int64_t{1}),
          al_fx_add(eidx, (al_truthy(simd_p) ? int64_t{2} : int64_t{1})),
          vmap,
          valtbl,
          loc_map,
          reg_pairs,
          imm_regs,
          al_cons(al_list(eidx, rk, op), extras)
        );
      }
    } else if (gidx < int64_t{8}) {
      const auto dst_reg = al_nth(gidx, targs);
      if (al_eq(tag, al_sym("var"))) {
        const auto loc = xa_be_a64_ra_loc(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)));
        return xa_be_a64_split_call_args(
          al_tail(args),
          al_fx_add(gidx, int64_t{1}),
          fidx,
          eidx,
          vmap,
          valtbl,
          loc_map,
          al_cons(al_cons(dst_reg, loc), reg_pairs),
          imm_regs,
          extras
        );
      } else {
        return xa_be_a64_split_call_args(
          al_tail(args),
          al_fx_add(gidx, int64_t{1}),
          fidx,
          eidx,
          vmap,
          valtbl,
          loc_map,
          reg_pairs,
          al_cons(al_cons(dst_reg, op), imm_regs),
          extras
        );
      }
    } else {
      if (!(al_truthy(xa_be_a64_extra_arg_slot_ok_p(eidx, al_sym("gpr"))))) {
        throw std::runtime_error(al_str(al_cat("A64 call extra-args overflow at slot ", al_str(eidx))));
      } else {
        return xa_be_a64_split_call_args(
          al_tail(args),
          al_fx_add(gidx, int64_t{1}),
          fidx,
          al_fx_add(eidx, int64_t{1}),
          vmap,
          valtbl,
          loc_map,
          reg_pairs,
          imm_regs,
          al_cons(al_list(eidx, al_sym("gpr"), op), extras)
        );
      }
    }
  }
}

/// Store each overflow call argument (>8 GPR / >8 FPR) directly into `[x28 + 512 + 8*eidx]` via `xzr`, live regs, or `x16`.
[[nodiscard]] AlVal xa_be_a64_store_extra_call_args_loop(auto extras, auto last_c, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_is_null(extras)) {
    return st;
  } else {
    const auto it = al_head(extras);
    const auto eidx = al_nth(int64_t{0}, it);
    const auto rk = al_nth(int64_t{1}, it);
    [[maybe_unused]] const auto _chk = [&]() -> AlVal {
      if (al_truthy(xa_be_a64_extra_arg_slot_ok_p(eidx, rk))) {
        return nullptr;
      } else {
        throw std::runtime_error(al_str(al_cat("A64 call extra-args overflow at slot ", al_str(eidx))));
      }
    }();
    const auto op = al_nth(int64_t{2}, it);
    const auto off = al_fx_add(int64_t{512}, al_fx_mul(int64_t{8}, eidx));
    const auto tag = xa_air_v_op_tag(op);
    if (al_eq(rk, al_sym("simd")) || al_eq(rk, al_sym("fp"))) {
      const auto wk = (al_eq(rk, al_sym("simd")) ? al_sym("q") : al_sym("d"));
      const auto xl = al_if(al_eq(tag, al_sym("var")), [&]() { return xa_be_a64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr); }, [&]() { return nullptr; });
      const auto fid = al_if((al_is_pair(xl) && al_eq(al_head(xl), al_sym("fpr"))), [&]() { return al_tail(xl); }, [&]() { return int64_t{-1}; });
      const auto st1 = [&]() -> AlVal {
        if (fid >= int64_t{0}) {
          return xa_be_a64_emit_store_off(wk, fid, int64_t{28}, off, int64_t{17}, st);
        } else {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_fpr(op, int64_t{30}, loc_map, vmap, fr, data_map, _x_th_1);
          return xa_be_a64_emit_store_off(wk, int64_t{30}, int64_t{28}, off, int64_t{17}, _x_th_2);
        }
      }();
      return xa_be_a64_store_extra_call_args_loop(
        al_tail(extras),
        al_if((fid >= int64_t{0}), [&]() { return last_c; }, [&]() { return nullptr; }),
        loc_map,
        vmap,
        fr,
        data_map,
        st1
      );
    } else if (al_eq(tag, al_sym("imm-i")) && al_equal(xa_air_v_op_arg1(op), int64_t{0})) {
      return xa_be_a64_store_extra_call_args_loop(
        al_tail(extras),
        last_c,
        loc_map,
        vmap,
        fr,
        data_map,
        xa_be_a64_emit_store_off(al_sym("x"), int64_t{31}, int64_t{28}, off, int64_t{17}, st)
      );
    } else if (al_eq(tag, al_sym("imm-i"))) {
      const auto iv = xa_air_v_op_arg1(op);
      [[maybe_unused]] const auto _x_th_1 = al_if(al_equal(last_c, iv), [&]() { return st; }, [&]() { return xa_be_a64_load_const_reg(op, int64_t{16}, nullptr, data_map, st); });
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_store_off(
        al_sym("x"),
        int64_t{16},
        int64_t{28},
        off,
        int64_t{17},
        _x_th_1
      );
      return xa_be_a64_store_extra_call_args_loop(
        al_tail(extras),
        iv,
        loc_map,
        vmap,
        fr,
        data_map,
        _x_th_2
      );
    } else if (al_eq(tag, al_sym("var"))) {
      const auto xl = xa_be_a64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr);
      const auto gid = [&]() -> AlVal {
        if (al_is_pair(xl) &&
          al_eq(al_head(xl), al_sym("gpr")) &&
          (!(al_tail(xl) == int64_t{16})) &&
          (!(al_tail(xl) == int64_t{17}))) {
          return al_tail(xl);
        } else {
          return int64_t{-1};
        }
      }();
      const auto st1 = [&]() -> AlVal {
        if (gid >= int64_t{0}) {
          return xa_be_a64_emit_store_off(al_sym("x"), gid, int64_t{28}, off, int64_t{17}, st);
        } else {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_gpr(xl, int64_t{16}, _x_th_1);
          return xa_be_a64_emit_store_off(
            al_sym("x"),
            int64_t{16},
            int64_t{28},
            off,
            int64_t{17},
            _x_th_2
          );
        }
      }();
      return xa_be_a64_store_extra_call_args_loop(
        al_tail(extras),
        al_if((gid >= int64_t{0}), [&]() { return last_c; }, [&]() { return nullptr; }),
        loc_map,
        vmap,
        fr,
        data_map,
        st1
      );
    } else {
      const auto st1 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(op, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
        return xa_be_a64_emit_store_off(
          al_sym("x"),
          int64_t{16},
          int64_t{28},
          off,
          int64_t{17},
          _x_th_2
        );
      }();
      return xa_be_a64_store_extra_call_args_loop(
        al_tail(extras),
        nullptr,
        loc_map,
        vmap,
        fr,
        data_map,
        st1
      );
    }
  }
}

/// Spill overflow call arguments into `[x28 + 512..]` and store the qword count in `[x28 + 200]`.
[[nodiscard]] AlVal xa_be_a64_store_extra_call_args(auto extras, auto n_qwords, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_is_null(extras)) {
    return st;
  } else {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_store_extra_call_args_loop(
      extras,
      nullptr,
      loc_map,
      vmap,
      fr,
      data_map,
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_imm64(int64_t{16}, n_qwords, _x_th_2);
    return xa_be_a64_emit(
      al_list(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{200}),
      _x_th_3
    );
  }
}

/// Load immediate GPR and FPR call arguments after register-to-register parcopies finish.
[[nodiscard]] AlVal xa_be_a64_load_imm_call_args(auto imm_regs, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_is_null(imm_regs)) {
    return st;
  } else {
    const auto it = al_head(imm_regs);
    const auto rname = al_head(it);
    const auto op = al_tail(it);
    const auto gid = xa_be_a64_gpr_id(rname);
    if (gid >= int64_t{0}) {
      return xa_be_a64_load_imm_call_args(
        al_tail(imm_regs),
        loc_map,
        vmap,
        fr,
        data_map,
        xa_be_a64_load_const_reg(op, gid, nullptr, data_map, st)
      );
    } else {
      const auto fid = xa_be_a64_fpr_id(rname);
      return xa_be_a64_load_imm_call_args(
        al_tail(imm_regs),
        loc_map,
        vmap,
        fr,
        data_map,
        xa_be_a64_load_op_fpr(op, fid, loc_map, vmap, fr, data_map, st)
      );
    }
  }
}

/// Prepare arguments for a fixed-arity direct call: overflow args to `[x28 + 512..]`,
/// cycle-free parcopy into `x0..x7` / `d0..d7`, then immediate loads.
[[nodiscard]] AlVal xa_be_a64_emit_fixed_args_setup(auto args, auto extra_pairs, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto sp = xa_be_a64_split_call_args(
    args,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    vmap,
    valtbl,
    loc_map,
    nullptr,
    nullptr,
    nullptr
  );
  const auto reg_pairs = xa_append_fast(al_nth(int64_t{0}, sp), extra_pairs);
  const auto imm_regs = al_nth(int64_t{1}, sp);
  const auto extras = al_nth(int64_t{2}, sp);
  const auto n_qwords = al_nth(int64_t{3}, sp);
  const auto st1 = xa_be_a64_store_extra_call_args(extras, n_qwords, loc_map, vmap, fr, data_map, st);
  const auto movs = xa_be_a64_resolve_parcopy_fast(reg_pairs);
  if (al_is_pair(movs) && al_eq(al_head(movs), al_sym("err"))) {
    throw std::runtime_error(al_str(al_cat("A64 call parcopy error: ", al_nth(int64_t{1}, movs))));
  } else {
    [[maybe_unused]] const auto _x_th_1 = st1;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_parcopy_movs(movs, fr, _x_th_1);
    return xa_be_a64_load_imm_call_args(imm_regs, loc_map, vmap, fr, data_map, _x_th_2);
  }
}

/// MV Return / Receive (MV_REG_COUNT = 8 -> x0..x7; overflow 8+ in [x28 + 232..])
/// Map multi-value return index 0..7 to its AAPCS64 return GPR (`"x0"`..`"x7"`).
[[nodiscard]] AlVal xa_be_a64_mv_reg_for_idx(auto i) {
  const auto xar_case_k = i;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      {
        return "x0";
      }
      case int64_t{1}:
      {
        return "x1";
      }
      case int64_t{2}:
      {
        return "x2";
      }
      case int64_t{3}:
      {
        return "x3";
      }
      case int64_t{4}:
      {
        return "x4";
      }
      case int64_t{5}:
      {
        return "x5";
      }
      case int64_t{6}:
      {
        return "x6";
      }
      case int64_t{7}:
      {
        return "x7";
      }
      default: break;
    }
  }
  return nullptr;
}

/// Fill live secondary multi-value destinations with tagged nil when the callee returned a single value.
[[nodiscard]] AlVal xa_be_a64_emit_recv_fill_nil_xlocs(auto xlocs, auto lives, auto st) {
  if (al_is_null(xlocs) || al_is_null(lives)) {
    return st;
  } else {
    return xa_be_a64_emit_recv_fill_nil_xlocs(
      al_tail(xlocs),
      al_tail(lives),
      [&]() -> AlVal {
        if (al_truthy(al_head(lives))) {
          return xa_be_a64_store_const_xloc(
            al_head(xlocs),
            al_list(al_sym("imm-nil")),
            nullptr,
            nullptr,
            st
          );
        } else {
          return st;
        }
      }()
    );
  }
}

/// Build parcopy pairs moving secondary return values (`x1..x7`) into live destination locations.
[[nodiscard]] AlVal xa_be_a64_mv_build_parcopy_1to7(auto raw_locs, auto lives, auto idx, auto acc) {
  if (al_is_null(raw_locs) || al_is_null(lives) || (idx >= int64_t{8})) {
    return al_reverse(acc);
  } else if (al_truthy(al_head(lives))) {
    return xa_be_a64_mv_build_parcopy_1to7(
      al_tail(raw_locs),
      al_tail(lives),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_cons(al_head(raw_locs), xa_be_a64_mv_reg_for_idx(idx)), acc)
    );
  } else {
    return xa_be_a64_mv_build_parcopy_1to7(
      al_tail(raw_locs),
      al_tail(lives),
      al_fx_add(idx, int64_t{1}),
      acc
    );
  }
}

/// Check whether any live flag in `lives` is truthy within the first `cnt` entries.
[[nodiscard]] AlVal xa_be_a64_any_live_in_n_p(auto lives, auto cnt) {
  if (al_is_null(lives) || (cnt <= int64_t{0})) {
    return nullptr;
  } else if (al_truthy(al_head(lives))) {
    return true;
  } else {
    return xa_be_a64_any_live_in_n_p(al_tail(lives), al_fx_sub(cnt, int64_t{1}));
  }
}

/// Clamp live secondary return registers (`x1..x{max-reg}`) to tagged nil (`x16 = 7`) using `csel` against `mv-count`.
[[nodiscard]] AlVal xa_be_a64_clamp_mv_regs_loop(auto idx, auto max_reg, auto lives, auto st) {
  if ((idx > max_reg) || al_is_null(lives)) {
    return st;
  } else {
    return xa_be_a64_clamp_mv_regs_loop(
      al_fx_add(idx, int64_t{1}),
      max_reg,
      al_tail(lives),
      [&]() -> AlVal {
        if (al_truthy(al_head(lives))) {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("cmp-i"), int64_t{17}, idx), _x_th_1);
          return xa_be_a64_emit(al_list(al_sym("csel"), idx, idx, int64_t{16}, "gt"), _x_th_2);
        } else {
          return st;
        }
      }()
    );
  }
}

/// Bounds-check multi-value return index >=8 against the 4-qword thread-context mv-roots area (TC 232..263).
[[nodiscard]] AlVal xa_be_a64_mv_off_ok_p(auto idx) {
  return (al_fx_add(int64_t{232}, al_fx_mul(int64_t{8}, al_fx_sub(idx, int64_t{8}))) < int64_t{264});
}

/// Verify FP/SIMD return count fits within `d0..d7` (max 8 registers).
[[nodiscard]] AlVal xa_be_a64_fp_ret_count_ok_p(auto n) {
  return (n <= int64_t{8});
}

/// Receive multi-value return slots 8..11 from `[x28 + 232..256]`, clamping missing values to nil via `mv-count`.
[[nodiscard]] AlVal xa_be_a64_emit_recv_mv_extra_8plus(auto xlocs, auto lives, auto idx, auto fr, auto st) {
  if (al_is_null(xlocs) || al_is_null(lives)) {
    return st;
  } else if (!al_truthy(xa_be_a64_mv_off_ok_p(idx))) {
    throw std::runtime_error(al_str(al_cat("A64 MV recv overflow: mv-roots max 4 qwords (TC 232..263), got idx ", al_str(idx))));
  } else if (!al_truthy(al_head(lives))) {
    return xa_be_a64_emit_recv_mv_extra_8plus(
      al_tail(xlocs),
      al_tail(lives),
      al_fx_add(idx, int64_t{1}),
      fr,
      st
    );
  } else {
    const auto xloc = al_head(xlocs);
    const auto tmp1 = xa_be_a64_fr_tmp1(fr);
    const auto tc_off = al_fx_add(int64_t{232}, al_fx_mul(int64_t{8}, al_fx_sub(idx, int64_t{8})));
    const auto lnil_r = xa_be_a64_new_lbl(".Lmv8n_", st);
    const auto lnil = al_head(lnil_r);
    const auto ldone_r = xa_be_a64_new_lbl(".Lmv8d_", al_tail(lnil_r));
    const auto ldone = al_head(ldone_r);
    const auto st1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_tail(ldone_r);
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(
        al_sym("x"),
        int64_t{16},
        int64_t{29},
        tmp1,
        int64_t{17},
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cmp-i"), int64_t{16}, idx), _x_th_2);
      return xa_be_a64_emit(al_list(al_sym("bcond"), "le", lnil), _x_th_3);
    }();
    const auto st2 = [&]() -> AlVal {
      if (al_eq(al_head(xloc), al_sym("gpr"))) {
        return xa_be_a64_emit_load_off(
          al_sym("x"),
          al_tail(xloc),
          int64_t{28},
          tc_off,
          int64_t{17},
          st1
        );
      } else {
        [[maybe_unused]] const auto _x_th_1 = st1;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(
          al_sym("x"),
          int64_t{16},
          int64_t{28},
          tc_off,
          int64_t{17},
          _x_th_1
        );
        return xa_be_a64_store_gpr(xloc, int64_t{16}, _x_th_2);
      }
    }();
    const auto st3 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st2;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("b"), ldone), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("lbl"), lnil), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_store_const_xloc(xloc, al_list(al_sym("imm-nil")), nullptr, nullptr, _x_th_3);
      return xa_be_a64_emit(al_list(al_sym("lbl"), ldone), _x_th_4);
    }();
    return xa_be_a64_emit_recv_mv_extra_8plus(
      al_tail(xlocs),
      al_tail(lives),
      al_fx_add(idx, int64_t{1}),
      fr,
      st3
    );
  }
}

/// Skip the first `n` elements of a list (used to slice return destinations 8+).
[[nodiscard]] AlVal xa_be_a64_drop_first_n(auto xs, auto n) {
  if (al_is_null(xs) || (n <= int64_t{0})) {
    return xs;
  } else {
    return xa_be_a64_drop_first_n(al_tail(xs), al_fx_sub(n, int64_t{1}));
  }
}

/// Return true when `dsts` has any used GPR destination beyond the first GPR return lane (requiring full MV receive).
[[nodiscard]] AlVal xa_be_a64_dsts_need_mv_p(auto dsts, auto use_cnt_m, auto seen_g0) {
  if (al_is_null(dsts)) {
    return nullptr;
  } else {
    const auto d = al_head(dsts);
    const auto rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(xa_air_v_dst_type(d)));
    if (al_eq(rk, al_sym("fp")) || al_eq(rk, al_sym("simd"))) {
      return xa_be_a64_dsts_need_mv_p(al_tail(dsts), use_cnt_m, seen_g0);
    } else if (!al_truthy(seen_g0)) {
      return xa_be_a64_dsts_need_mv_p(al_tail(dsts), use_cnt_m, true);
    } else if (al_is_null(use_cnt_m) || al_truthy(xa_be_a64_use_cnt_has(use_cnt_m, xa_air_v_dst_name(d)))) {
      return true;
    } else {
      return xa_be_a64_dsts_need_mv_p(al_tail(dsts), use_cnt_m, true);
    }
  }
}

/// Clamp live secondary return registers (`x1..x{max-reg}`) to tagged nil (`x16 = 7`) using a monotonic
/// `ccmp-i`/`csel` cascade: the first live lane tests `eq` (`mv_marker == x29`), and each later lane chains `gt`.
// local
[[nodiscard]] AlVal xa_be_a64_clamp_mv_ccmp_loop(auto idx, auto max_reg, auto lives, auto cc, auto st) {
  if ((idx > max_reg) || al_is_null(lives)) {
    return st;
  } else if (al_truthy(al_head(lives))) {
    return xa_be_a64_clamp_mv_ccmp_loop(
      al_fx_add(idx, int64_t{1}),
      max_reg,
      al_tail(lives),
      "gt",
      [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("ccmp-i"), int64_t{17}, idx, int64_t{4}, cc), _x_th_1);
        return xa_be_a64_emit(al_list(al_sym("csel"), idx, idx, int64_t{16}, "gt"), _x_th_2);
      }()
    );
  } else {
    return xa_be_a64_clamp_mv_ccmp_loop(
      al_fx_add(idx, int64_t{1}),
      max_reg,
      al_tail(lives),
      cc,
      st
    );
  }
}

/// Cycle-free multi-value GPR receiver shared by calls and catch handlers: checks `[x28+224] == x29`,
/// nil-clamps only live `x1..x{min(n-1,7)}` branchlessly via `ldp`+`ccmp-i`+`csel` (for `n <= 8`), runs unified
/// `x0..x7` parcopy (zero tmp0 spill), loads 8..11 if present, and clears marker.
/// When no lane beyond lane 0 is live and n <= 12 (so >12 lanes still hit the overflow error), emits only the lane-0 store + marker clear.
[[nodiscard]] AlVal xa_be_a64_emit_mv_gpr_recv_core(auto ra_locs, auto xlocs, auto live_flags, auto fr, auto skip_clear_marker_p, auto st) {
  const auto n = xa_list_len(xlocs);
  const auto xloc0 = al_head(xlocs);
  const auto live0 = al_head(live_flags);
  const auto max_reg = al_if((n > int64_t{8}), [&]() { return int64_t{7}; }, [&]() { return al_fx_sub(n, int64_t{1}); });
  const auto rest8 = xa_be_a64_drop_first_n(xlocs, int64_t{8});
  const auto rest8_l = xa_be_a64_drop_first_n(live_flags, int64_t{8});
  const auto need_8plus = al_or(
    (xa_list_len(rest8) > int64_t{4}),
    [&]() -> AlVal {
      return xa_be_a64_any_live_in_n_p(rest8_l, int64_t{4});
    }
  );
  const auto need_clamp = xa_be_a64_any_live_in_n_p(al_tail(live_flags), max_reg);
  if ((!al_truthy(need_clamp)) && (!al_truthy(need_8plus))) {
    const auto st1 = al_if(al_truthy(live0), [&]() { return xa_be_a64_store_gpr(xloc0, int64_t{0}, st); }, [&]() { return st; });
    if (al_truthy(skip_clear_marker_p)) {
      return st1;
    } else {
      return xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), st1);
    }
  } else if (!al_truthy(need_8plus)) {
    const auto pairs07 = xa_be_a64_mv_build_parcopy_1to7(ra_locs, live_flags, int64_t{0}, nullptr);
    const auto movs07 = xa_be_a64_resolve_parcopy_fast(pairs07);
    const auto st1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
        al_list(al_sym("ldp-off"), int64_t{17}, int64_t{16}, int64_t{28}, int64_t{27}),
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cmp-r"), int64_t{16}, int64_t{29}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}), _x_th_3);
      return xa_be_a64_clamp_mv_ccmp_loop(int64_t{1}, max_reg, al_tail(live_flags), "eq", _x_th_4);
    }();
    const auto st2 = [&]() -> AlVal {
      if (al_is_pair(movs07) && al_eq(al_head(movs07), al_sym("err"))) {
        throw std::runtime_error(al_str(al_cat("A64 MV recv parcopy error: ", al_nth(int64_t{1}, movs07))));
      } else {
        return xa_be_a64_emit_parcopy_movs(movs07, fr, st1);
      }
    }();
    if (al_truthy(skip_clear_marker_p)) {
      return st2;
    } else {
      return xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), st2);
    }
  } else {
    const auto lsng_r = xa_be_a64_new_lbl(".Lmvsng_", st);
    const auto lsng = al_head(lsng_r);
    const auto ldone_r = xa_be_a64_new_lbl(".Lmvdon_", al_tail(lsng_r));
    const auto ldone = al_head(ldone_r);
    const auto tmp1 = xa_be_a64_fr_tmp1(fr);
    const auto pairs07 = xa_be_a64_mv_build_parcopy_1to7(ra_locs, live_flags, int64_t{0}, nullptr);
    const auto movs07 = xa_be_a64_resolve_parcopy_fast(pairs07);
    const auto st1a = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_tail(ldone_r);
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
        al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{224}),
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cmp-r"), int64_t{16}, int64_t{29}), _x_th_2);
      return xa_be_a64_emit(al_list(al_sym("bcond"), "ne", lsng), _x_th_3);
    }();
    const auto st1b = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{17}, int64_t{28}, int64_t{216}), st1a);
    const auto st1c = xa_be_a64_emit_store_off(al_sym("x"), int64_t{17}, int64_t{29}, tmp1, int64_t{17}, st1b);
    const auto st1 = [&]() -> AlVal {
      if (al_truthy(need_clamp)) {
        [[maybe_unused]] const auto _x_th_1 = st1c;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}), _x_th_1);
        return xa_be_a64_clamp_mv_regs_loop(int64_t{1}, max_reg, al_tail(live_flags), _x_th_2);
      } else {
        return st1c;
      }
    }();
    const auto st2 = [&]() -> AlVal {
      if (al_is_pair(movs07) && al_eq(al_head(movs07), al_sym("err"))) {
        throw std::runtime_error(al_str(al_cat("A64 MV recv parcopy error: ", al_nth(int64_t{1}, movs07))));
      } else {
        return xa_be_a64_emit_parcopy_movs(movs07, fr, st1);
      }
    }();
    const auto st3 = xa_be_a64_emit_recv_mv_extra_8plus(rest8, rest8_l, int64_t{8}, fr, st2);
    const auto st5 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st3;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("b"), ldone), _x_th_1);
      return xa_be_a64_emit(al_list(al_sym("lbl"), lsng), _x_th_2);
    }();
    const auto st6 = al_if(al_truthy(live0), [&]() { return xa_be_a64_store_gpr(xloc0, int64_t{0}, st5); }, [&]() { return st5; });
    const auto st7 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st6;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_recv_fill_nil_xlocs(al_tail(xlocs), al_tail(live_flags), _x_th_1);
      return xa_be_a64_emit(al_list(al_sym("lbl"), ldone), _x_th_2);
    }();
    if (al_truthy(skip_clear_marker_p)) {
      return st7;
    } else {
      return xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), st7);
    }
  }
}

/// Check whether a named vreg is live according to RA intervals.
[[nodiscard]] AlVal xa_be_a64_vname_live_p(auto vname, auto vmap, auto live_m) {
  const auto vid = xa_air_ra_vmap_get(vmap, vname);
  return ((!al_is_null(vid)) && al_has(live_m, vid));
}

/// Partition call return destinations into GPR return lanes and `d0..d7` FP/SIMD parcopy pairs,
/// marking zero-use destinations dead when `use-cnt-m` is supplied.
[[nodiscard]] AlVal xa_be_a64_split_recv_dsts_ex(auto dsts, auto loc_map, auto vmap, auto fr, auto use_cnt_m, auto fidx, auto gpr_ra, auto gpr_xl, auto gpr_live, auto fp_pairs) {
  if (al_is_null(dsts)) {
    return al_list(
      al_reverse(gpr_ra),
      al_reverse(gpr_xl),
      al_reverse(gpr_live),
      al_reverse(fp_pairs)
    );
  } else {
    const auto d = al_head(dsts);
    const auto dname = xa_air_v_dst_name(d);
    const auto dty = xa_air_v_dst_type(d);
    const auto rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(dty));
    const auto fp_or_simd = (al_eq(rk, al_sym("fp")) || al_eq(rk, al_sym("simd")));
    const auto vid = xa_air_ra_vmap_get(vmap, dname);
    const auto live_p = al_and(
      al_has(xa_be_a64_fr_live_m(fr), vid),
      [&]() -> AlVal {
        return al_or(
          al_is_null(use_cnt_m),
          [&]() -> AlVal {
            return xa_be_a64_use_cnt_has(use_cnt_m, dname);
          }
        );
      }
    );
    const auto loc0 = xa_be_a64_ra_loc(loc_map, vid);
    const auto loc = al_if((al_eq(rk, al_sym("simd")) && al_truthy(xa_air_ra_raw_slot_p(loc0))), [&]() { return al_list(al_sym("simd-slot"), al_nth(int64_t{1}, loc0)); }, [&]() { return loc0; });
    const auto tfp = sexp("d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7");
    if (al_truthy(fp_or_simd)) {
      if (!(al_truthy(xa_be_a64_fp_ret_count_ok_p(al_fx_add(fidx, int64_t{1}))))) {
        throw std::runtime_error(al_str(al_cat("A64 recv FP overflow: max 8 FP/SIMD return regs, got idx ", al_str(fidx))));
      } else {
        const auto np = al_if(al_truthy(live_p), [&]() { return al_cons(al_cons(loc, al_nth(fidx, tfp)), fp_pairs); }, [&]() { return fp_pairs; });
        return xa_be_a64_split_recv_dsts_ex(
          al_tail(dsts),
          loc_map,
          vmap,
          fr,
          use_cnt_m,
          al_fx_add(fidx, int64_t{1}),
          gpr_ra,
          gpr_xl,
          gpr_live,
          np
        );
      }
    } else {
      return xa_be_a64_split_recv_dsts_ex(
        al_tail(dsts),
        loc_map,
        vmap,
        fr,
        use_cnt_m,
        fidx,
        al_cons(loc, gpr_ra),
        al_cons(xa_be_a64_resolve_loc(loc, fr), gpr_xl),
        al_cons(live_p, gpr_live),
        fp_pairs
      );
    }
  }
}

/// Partition call return destinations into GPR return lanes and `d0..d7` FP/SIMD parcopy pairs.
[[nodiscard]] AlVal xa_be_a64_split_recv_dsts(auto dsts, auto loc_map, auto vmap, auto fr, auto fidx, auto gpr_ra, auto gpr_xl, auto gpr_live, auto fp_pairs) {
  return xa_be_a64_split_recv_dsts_ex(
    dsts,
    loc_map,
    vmap,
    fr,
    nullptr,
    fidx,
    gpr_ra,
    gpr_xl,
    gpr_live,
    fp_pairs
  );
}

/// `l.fmin` / `l.fmax` (exact `(a < b) ? a : b` / `(a > b) ? a : b`, the select xa-air-opt-l-fminmax-fn fuses) as
/// `fcmp a, b` + `fcsel d, a, b, mi|gt`: an unordered compare sets NZCV to 0011, so `mi` (N) is the ordered less-than
/// and `gt` (Z=0 and N=V) the ordered greater-than, each picking `b` on NaN and on equal (signed-zero) operands
/// exactly as x86-64 minsd/maxsd. Operands outside an FPR use the d30/d31 scratch pair.
[[nodiscard]] AlVal xa_be_a64_emit_fminmax(auto opstr, auto dst_xloc, auto op_a, auto op_b, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto dx = xa_be_a64_op_fpr_id(dst_xloc);
  const auto ax = xa_be_a64_op_fpr_reg(op_a, loc_map, vmap, fr);
  const auto bx = xa_be_a64_op_fpr_reg(op_b, loc_map, vmap, fr);
  const auto r_d = al_if((dx >= int64_t{0}), [&]() { return dx; }, [&]() { return int64_t{30}; });
  const auto ra = al_if((ax >= int64_t{0}), [&]() { return ax; }, [&]() { return int64_t{30}; });
  const auto rb = al_if((bx >= int64_t{0}), [&]() { return bx; }, [&]() { return int64_t{31}; });
  const auto s0 = al_if((ax >= int64_t{0}), [&]() { return st; }, [&]() { return xa_be_a64_load_op_fpr_typed(op_a, "f64", ra, loc_map, vmap, fr, data_map, st); });
  const auto s1 = al_if((bx >= int64_t{0}), [&]() { return s0; }, [&]() { return xa_be_a64_load_op_fpr_typed(op_b, "f64", rb, loc_map, vmap, fr, data_map, s0); });
  [[maybe_unused]] const auto _x_th_1 = s1;
  [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("fcmp-d"), ra, rb), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(
    al_list(al_sym("fcsel-d"), r_d, ra, rb, (al_equal(opstr, "l.fmin") ? "mi" : "gt")),
    _x_th_2
  );
  return xa_be_a64_store_fpr(dst_xloc, r_d, fr, _x_th_3);
}

/// Lower single- or multi-value call return reception across FPR and GPR/TC lanes, skipping unused MV lanes.
[[nodiscard]] AlVal xa_be_a64_emit_recv_results_ex(auto dsts, auto loc_map, auto vmap, auto fr, auto use_cnt_m, auto st) {
  if (al_is_null(dsts)) {
    return st;
  } else {
    const auto sp = xa_be_a64_split_recv_dsts_ex(
      dsts,
      loc_map,
      vmap,
      fr,
      use_cnt_m,
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      nullptr
    );
    const auto gpr_ra = al_nth(int64_t{0}, sp);
    const auto gpr_xl = al_nth(int64_t{1}, sp);
    const auto gpr_live = al_nth(int64_t{2}, sp);
    const auto fp_pairs = al_nth(int64_t{3}, sp);
    const auto fp_movs = xa_be_a64_resolve_parcopy_fast(fp_pairs);
    const auto st1 = [&]() -> AlVal {
      if (al_is_pair(fp_movs) && al_eq(al_head(fp_movs), al_sym("err"))) {
        throw std::runtime_error(al_str(al_cat("A64 recv FP parcopy error: ", al_nth(int64_t{1}, fp_movs))));
      } else {
        return xa_be_a64_emit_parcopy_movs(fp_movs, fr, st);
      }
    }();
    const auto ng = xa_list_len(gpr_xl);
    if (ng == int64_t{0}) {
      return st1;
    } else if (ng == int64_t{1}) {
      if (al_truthy(al_head(gpr_live))) {
        return xa_be_a64_store_gpr(al_head(gpr_xl), int64_t{0}, st1);
      } else {
        return st1;
      }
    } else {
      return xa_be_a64_emit_mv_gpr_recv_core(gpr_ra, gpr_xl, gpr_live, fr, nullptr, st1);
    }
  }
}

/// Lower single- or multi-value call return reception across both FPR and GPR/TC return lanes.
[[nodiscard]] AlVal xa_be_a64_emit_recv_results(auto dsts, auto loc_map, auto vmap, auto fr, auto st) {
  return xa_be_a64_emit_recv_results_ex(dsts, loc_map, vmap, fr, nullptr, st);
}

/// Compute the base pointer to GC-staged argv slots (or 0 when `argc == 0`) into `reg`.
[[nodiscard]] AlVal xa_be_a64_emit_argv_ptr(auto reg, auto argc, auto fr, auto st) {
  if (argc == int64_t{0}) {
    return xa_be_a64_emit(al_list(al_sym("movz"), reg, int64_t{0}, int64_t{0}), st);
  } else {
    return xa_be_a64_emit_add_off(
      reg,
      int64_t{29},
      xa_be_a64_stage_argv_off(fr, argc),
      int64_t{17},
      st
    );
  }
}

/// Check whether all closure-call arguments are GPR/val (eligible for the inline direct `blr` fast path).
[[nodiscard]] AlVal xa_be_a64_args_all_gpr_p(auto args, auto valtbl) {
  if (al_is_null(args)) {
    return true;
  } else {
    const auto oty = xa_air_v_op_type(al_head(args), valtbl);
    const auto rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(al_if(al_is_null(oty), [&]() { return "val"; }, [&]() { return oty; })));
    if (al_eq(rk, al_sym("fp")) || al_eq(rk, al_sym("simd"))) {
      return nullptr;
    } else {
      return xa_be_a64_args_all_gpr_p(al_tail(args), valtbl);
    }
  }
}

/// Stage already-materialized AAPCS64 argument registers `x0..x(argc-1)` into GC staging slots for the `call.clo` slow path.
// local
[[nodiscard]] AlVal xa_be_a64_stage_argv_regs_loop(auto j, auto argc, auto fr, auto st) {
  if (j >= argc) {
    return st;
  } else {
    const auto off = xa_be_a64_gc_slot_off(al_fx_add(xa_be_a64_fr_stage_start(fr), al_fx_sub(al_fx_sub(argc, int64_t{1}), j)));
    return xa_be_a64_stage_argv_regs_loop(
      al_fx_add(j, int64_t{1}),
      argc,
      fr,
      xa_be_a64_emit_store_off(al_sym("x"), j, int64_t{29}, off, int64_t{17}, st)
    );
  }
}

/// Lower `call.clo` / `h.mv.call`: inline tag-4 + arity check with direct `blr` for <=8 GPR args,
/// falling back to GC-staged argv + `rt_call_clo` for variadic, mismatched, or multi-value calls.
[[nodiscard]] AlVal xa_be_a64_emit_call_clo_ex(auto dsts, auto args, auto loc_map, auto vmap, auto fr, auto valtbl, auto data_map, auto use_cnt_m, auto st) {
  const auto op_clo = al_head(args);
  const auto cargs = al_tail(args);
  const auto argc = xa_list_len(cargs);
  if ((argc <= int64_t{8}) &&
    (xa_list_len(dsts) <= int64_t{1}) &&
    al_truthy(xa_be_a64_args_all_gpr_p(cargs, valtbl))) {
    const auto lslow_r = xa_be_a64_new_lbl(".Lccslw_", st);
    const auto lslow = al_head(lslow_r);
    const auto ldone_r = xa_be_a64_new_lbl(".Lccdn_", al_tail(lslow_r));
    const auto ldone = al_head(ldone_r);
    const auto st0 = al_tail(ldone_r);
    const auto clo_pair = al_if(al_eq(xa_air_v_op_tag(op_clo), al_sym("var")), [&]() { return al_list(al_cons("x9", xa_be_a64_ra_loc(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op_clo))))); }, [&]() { return nullptr; });
    const auto st1 = xa_be_a64_emit_fixed_args_setup(
      cargs,
      clo_pair,
      valtbl,
      loc_map,
      vmap,
      fr,
      data_map,
      st0
    );
    const auto st2 = al_if(al_eq(xa_air_v_op_tag(op_clo), al_sym("var")), [&]() { return st1; }, [&]() { return xa_be_a64_load_op_gpr(op_clo, int64_t{9}, loc_map, vmap, fr, nullptr, data_map, st1); });
    const auto st3a = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st2;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
        al_list(al_sym("and-bm"), int64_t{17}, int64_t{9}, int64_t{0}, int64_t{2}),
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cmp-i"), int64_t{17}, int64_t{4}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit(al_list(al_sym("bcond"), "ne", lslow), _x_th_3);
      return xa_be_a64_emit(al_list(al_sym("ldur-x"), int64_t{17}, int64_t{9}, int64_t{12}), _x_th_4);
    }();
    const auto st3 = [&]() -> AlVal {
      if (argc == int64_t{0}) {
        return xa_be_a64_emit(al_list(al_sym("cbnz"), int64_t{17}, lslow), st3a);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st3a;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("cmp-i"), int64_t{17}, argc), _x_th_1);
        return xa_be_a64_emit(al_list(al_sym("bcond"), "ne", lslow), _x_th_2);
      }
    }();
    const auto st4 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st3;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("ldur-x"), int64_t{16}, int64_t{9}, int64_t{4}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("blr"), int64_t{16}), _x_th_2);
      return xa_be_a64_emit(al_list(al_sym("lbl"), ldone), _x_th_3);
    }();
    const auto st5a = xa_be_a64_stage_argv_regs_loop(
      int64_t{0},
      argc,
      fr,
      al_list(
        al_cons(al_list(al_sym("lbl"), lslow), al_nth(int64_t{1}, st4)),
        al_nth(int64_t{0}, st4),
        al_nth(int64_t{2}, st4)
      )
    );
    const auto st5b = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st5a;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("mov-rr"), int64_t{0}, int64_t{9}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_imm64(int64_t{1}, argc, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_a64_emit_argv_ptr(int64_t{2}, argc, fr, _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit(al_list(al_sym("bl"), "rt_call_clo"), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_be_a64_scrub_stage_slots(argc, fr, _x_th_5);
      return xa_be_a64_emit(al_list(al_sym("b"), ldone), _x_th_6);
    }();
    const auto st5 = al_list(al_nth(int64_t{1}, st5b), al_nth(int64_t{0}, st5b), al_nth(int64_t{2}, st5b));
    return xa_be_a64_emit_recv_results_ex(dsts, loc_map, vmap, fr, use_cnt_m, st5);
  } else {
    const auto st0 = al_if(al_truthy(xa_be_a64_dsts_need_mv_p(dsts, use_cnt_m, nullptr)), [&]() { return xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), st); }, [&]() { return st; });
    const auto st1 = xa_be_a64_stage_argv_loop(cargs, int64_t{0}, argc, fr, loc_map, vmap, data_map, st0);
    const auto st2 = xa_be_a64_load_op_gpr(op_clo, int64_t{0}, loc_map, vmap, fr, nullptr, data_map, st1);
    [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st2;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_imm64(int64_t{1}, argc, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_argv_ptr(int64_t{2}, argc, fr, _x_th_2);
      return xa_be_a64_emit(al_list(al_sym("bl"), "rt_call_clo"), _x_th_3);
    }();
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_scrub_stage_slots(argc, fr, _x_th_1);
    return xa_be_a64_emit_recv_results_ex(dsts, loc_map, vmap, fr, use_cnt_m, _x_th_2);
  }
}

/// Lower `call.clo` / `h.mv.call` using conservative full-MV reception when use counts are absent.
[[nodiscard]] AlVal xa_be_a64_emit_call_clo(auto dsts, auto args, auto loc_map, auto vmap, auto fr, auto valtbl, auto data_map, auto st) {
  return xa_be_a64_emit_call_clo_ex(dsts, args, loc_map, vmap, fr, valtbl, data_map, nullptr, st);
}

/// Lower `call.rt` via GC-staged `(argc, argv)` for variadic runtime entries or fixed AAPCS64 register setup.
[[nodiscard]] AlVal xa_be_a64_emit_call_rt_ex(auto dsts, auto args, auto loc_map, auto vmap, auto fr, auto valtbl, auto data_map, auto use_cnt_m, auto st) {
  const auto rt_name = xa_air_v_callee_name(args);
  const auto cargs = al_tail(args);
  const auto var_p = xa_be_a64_rt_variadic_p(rt_name);
  const auto st0 = al_if(al_truthy(xa_be_a64_dsts_need_mv_p(dsts, use_cnt_m, nullptr)), [&]() { return xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), st); }, [&]() { return st; });
  if (al_truthy(var_p)) {
    const auto argc = xa_list_len(cargs);
    const auto st1 = xa_be_a64_stage_argv_loop(cargs, int64_t{0}, argc, fr, loc_map, vmap, data_map, st0);
    [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st1;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_imm64(int64_t{0}, argc, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_argv_ptr(int64_t{1}, argc, fr, _x_th_2);
      return xa_be_a64_emit(al_list(al_sym("bl"), rt_name), _x_th_3);
    }();
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_scrub_stage_slots(argc, fr, _x_th_1);
    return xa_be_a64_emit_recv_results_ex(dsts, loc_map, vmap, fr, use_cnt_m, _x_th_2);
  } else {
    const auto st1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = st0;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_fixed_args_setup(
        cargs,
        nullptr,
        valtbl,
        loc_map,
        vmap,
        fr,
        data_map,
        _x_th_1
      );
      return xa_be_a64_emit(al_list(al_sym("bl"), rt_name), _x_th_2);
    }();
    return xa_be_a64_emit_recv_results_ex(dsts, loc_map, vmap, fr, use_cnt_m, st1);
  }
}

/// Lower `call.rt` using conservative full-MV reception when use counts are absent.
[[nodiscard]] AlVal xa_be_a64_emit_call_rt(auto dsts, auto args, auto loc_map, auto vmap, auto fr, auto valtbl, auto data_map, auto st) {
  return xa_be_a64_emit_call_rt_ex(dsts, args, loc_map, vmap, fr, valtbl, data_map, nullptr, st);
}

/// Stage the arguments of a direct `call` / `call.u` instruction `ins` (operands `args`, callee first) into
/// `x0..x7` / `d0..d7` (+ Tier-1 `d16..d23` / Tier-2 `[sp + 8*j]` when `ins` carries `(attr abi ...)`).
[[nodiscard]] AlVal xa_be_a64_call_stage_args(auto ins, auto args, auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto lay = xa_air_int_call_layout(ins, xa_air_ra_target_a64());
  if (al_is_null(lay)) {
    return xa_be_a64_emit_fixed_args_setup(
      al_tail(args),
      nullptr,
      valtbl,
      loc_map,
      vmap,
      fr,
      data_map,
      st
    );
  } else {
    return xa_be_a64_emit_abi_args_setup(
      lay,
      al_tail(args),
      nullptr,
      valtbl,
      loc_map,
      vmap,
      fr,
      data_map,
      nullptr,
      st
    );
  }
}

/// Receive the results `dsts` of a direct call instruction `ins` from their ABI registers (direct parcopy for `raw-mv`).
[[nodiscard]] AlVal xa_be_a64_call_recv(auto ins, auto dsts, auto loc_map, auto vmap, auto fr, auto use_cnt_m, auto st) {
  if (al_truthy(xa_air_int_call_raw_mv_p(ins))) {
    return xa_be_a64_emit_recv_raw_mv(dsts, loc_map, vmap, fr, use_cnt_m, st);
  } else {
    return xa_be_a64_emit_recv_results_ex(dsts, loc_map, vmap, fr, use_cnt_m, st);
  }
}

/// Maximum Tier-2 outgoing slot count across all instructions of block `insts` from `i` to `n`.
[[nodiscard]] AlVal xa_be_a64_tier2_max_insts(auto insts, auto i, auto n, auto tgt, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto m = al_if((al_equal(op, "call") || al_equal(op, "call.u")), [&]() { return xa_air_int_tier2_count(xa_air_int_call_layout(ins, tgt)); }, [&]() { return int64_t{0}; });
    return xa_be_a64_tier2_max_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      tgt,
      al_if((m > acc), [&]() { return m; }, [&]() { return acc; })
    );
  }
}

/// Maximum Tier-2 outgoing slot count across all blocks of `blks` from `b` to `nb`.
[[nodiscard]] AlVal xa_be_a64_tier2_max_blks(auto blks, auto b, auto nb, auto tgt, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blks, b));
    const auto acc1 = xa_be_a64_tier2_max_insts(insts, int64_t{0}, al_len(insts), tgt, acc);
    return xa_be_a64_tier2_max_blks(blks, al_fx_add(b, int64_t{1}), nb, tgt, acc1);
  }
}

/// Bytes of the outgoing Tier-2 argument area reserved at the bottom of the frame of AIR function `x`: the 16-byte
/// rounded maximum over its Tier-2 call sites, stored in the frame record (`fr-tier2-out-bytes`).
[[nodiscard]] AlVal xa_be_a64_tier2_out_bytes(auto x) {
  if (!(al_is_pair(x) && al_eq(al_head(x), al_sym("air-fn")))) {
    return int64_t{0};
  } else {
    const auto blks = xa_air_fn_blocks(x);
    return xa_air_int_tier2_bytes(
      xa_be_a64_tier2_max_blks(
        blks,
        int64_t{0},
        al_len(blks),
        xa_air_ra_target_a64(),
        int64_t{0}
      )
    );
  }
}

/// True when AArch64 MIR list `xs` loads any incoming Tier-2 parameter from `[x29 + disp]` (`disp >= 16`).
[[nodiscard]] AlVal xa_be_a64_ir_has_tier2_in_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    if ((al_eq(op, al_sym("ldr-d")) || al_eq(op, al_sym("ldr-x"))) &&
      al_is_pair(al_tail(al_tail(al_tail(ins)))) &&
      (al_nth(int64_t{2}, ins) == int64_t{29}) &&
      (al_nth(int64_t{3}, ins) >= int64_t{16})) {
      return true;
    } else if ((al_eq(op, al_sym("ldp-d-off")) || al_eq(op, al_sym("ldp-off"))) &&
      al_is_pair(al_tail(al_tail(al_tail(al_tail(ins))))) &&
      (al_nth(int64_t{3}, ins) == int64_t{29}) &&
      (al_nth(int64_t{4}, ins) >= int64_t{2})) {
      return true;
    } else {
      return xa_be_a64_ir_has_tier2_in_p(al_tail(xs));
    }
  }
}

/// True when `x` (an AIR function or its MIR list) has incoming Tier-2 parameters and so must stay framed.
[[nodiscard]] AlVal xa_be_a64_tier2_in_p(auto x) {
  if (al_is_pair(x) && al_eq(al_head(x), al_sym("air-fn"))) {
    return (xa_air_int_tier2_count(xa_air_int_fn_layout(x, xa_air_ra_target_a64())) > int64_t{0});
  } else if (al_is_pair(x)) {
    return xa_be_a64_ir_has_tier2_in_p(x);
  } else {
    return nullptr;
  }
}

/// Split AArch64 entry parameters under a `raw-f64-v2` layout `lay` into `(reg-pairs extras has-extra-p t2-loads)`.
[[nodiscard]] AlVal xa_be_a64_entry_split_v2(auto params, auto pos, auto lay, auto loc_map, auto vmap, auto live_m, auto target, auto reg_pairs, auto extras, auto t2_loads, auto has_ex) {
  if (al_is_null(params)) {
    return al_list(al_reverse(reg_pairs), al_reverse(extras), has_ex, al_reverse(t2_loads));
  } else {
    const auto p = al_head(params);
    const auto pname = xa_air_v_param_name(p);
    const auto vid0 = xa_air_ra_vmap_get(vmap, pname);
    const auto vid = al_if(al_is_null(vid0), [&]() { return int64_t{-1}; }, [&]() { return vid0; });
    const auto live_p = ((vid >= int64_t{0}) && al_has(live_m, vid));
    const auto loc = al_if(al_truthy(live_p), [&]() { return xa_be_a64_ra_loc(loc_map, vid); }, [&]() { return nullptr; });
    const auto slot = xa_air_int_arg_slot(lay, pos);
    const auto kind = al_head(slot);
    const auto targs = xa_air_ra_tgt_args(target);
    if (al_eq(kind, al_sym("gpr"))) {
      return xa_be_a64_entry_split_v2(
        al_tail(params),
        al_fx_add(pos, int64_t{1}),
        lay,
        loc_map,
        vmap,
        live_m,
        target,
        al_if(al_is_null(loc), [&]() { return reg_pairs; }, [&]() { return al_cons(al_cons(loc, al_nth(al_nth(int64_t{1}, slot), targs)), reg_pairs); }),
        extras,
        t2_loads,
        has_ex
      );
    } else if (al_eq(kind, al_sym("fp"))) {
      return xa_be_a64_entry_split_v2(
        al_tail(params),
        al_fx_add(pos, int64_t{1}),
        lay,
        loc_map,
        vmap,
        live_m,
        target,
        al_if(al_is_null(loc), [&]() { return reg_pairs; }, [&]() { return al_cons(al_cons(loc, al_nth(int64_t{1}, slot)), reg_pairs); }),
        extras,
        t2_loads,
        has_ex
      );
    } else if (al_eq(kind, al_sym("tier2"))) {
      return xa_be_a64_entry_split_v2(
        al_tail(params),
        al_fx_add(pos, int64_t{1}),
        lay,
        loc_map,
        vmap,
        live_m,
        target,
        reg_pairs,
        extras,
        al_if(al_is_null(loc), [&]() { return t2_loads; }, [&]() { return al_cons(al_cons(al_nth(int64_t{1}, slot), loc), t2_loads); }),
        has_ex
      );
    } else if (al_eq(kind, al_sym("extra"))) {
      return xa_be_a64_entry_split_v2(
        al_tail(params),
        al_fx_add(pos, int64_t{1}),
        lay,
        loc_map,
        vmap,
        live_m,
        target,
        reg_pairs,
        al_if(al_is_null(loc), [&]() { return extras; }, [&]() { return al_cons(al_list(al_nth(int64_t{1}, slot), al_nth(int64_t{2}, slot), loc), extras); }),
        t2_loads,
        true
      );
    } else {
      return xa_be_a64_entry_split_v2(
        al_tail(params),
        al_fx_add(pos, int64_t{1}),
        lay,
        loc_map,
        vmap,
        live_m,
        target,
        reg_pairs,
        extras,
        t2_loads,
        has_ex
      );
    }
  }
}

/// Emit loads for incoming Tier-2 stack parameters from `[x29 + 16 + 8*j]` into their AArch64 RA locations.
[[nodiscard]] AlVal xa_be_a64_load_tier2_params(auto t2_loads, auto fr, auto st) {
  if (al_is_null(t2_loads)) {
    return st;
  } else {
    const auto it = al_head(t2_loads);
    const auto j = al_head(it);
    const auto xloc = xa_be_a64_resolve_loc(al_tail(it), fr);
    const auto disp = al_fx_add(int64_t{16}, al_fx_mul(int64_t{8}, j));
    const auto st1 = [&]() -> AlVal {
      if (al_eq(al_head(xloc), al_sym("fpr"))) {
        return xa_be_a64_emit(al_list(al_sym("ldr-d"), al_tail(xloc), int64_t{29}, disp), st);
      } else if (al_eq(al_head(xloc), al_sym("gpr"))) {
        return xa_be_a64_emit(al_list(al_sym("ldr-x"), al_tail(xloc), int64_t{29}, disp), st);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("ldr-x"), int64_t{16}, int64_t{29}, disp), _x_th_1);
        return xa_be_a64_store_gpr(xloc, int64_t{16}, _x_th_2);
      }
    }();
    return xa_be_a64_load_tier2_params(al_tail(t2_loads), fr, st1);
  }
}

/// Emit entry parameter copies for an AArch64 `raw-f64-v2` function (Tier-1 `d16..d23` + Tier-2 `[x29 + 16 + 8*j]`).
[[nodiscard]] AlVal xa_be_a64_emit_entry_params_v2(auto air_fn, [[maybe_unused]] auto ra_res, auto loc_map, auto vmap, auto fr, auto target, auto clo_self_vids, auto st) {
  const auto params = xa_air_fn_params(air_fn);
  const auto live_m = xa_be_a64_fr_live_m(fr);
  const auto lay = xa_air_int_fn_layout(air_fn, target);
  const auto sp = xa_be_a64_entry_split_v2(
    params,
    int64_t{0},
    lay,
    loc_map,
    vmap,
    live_m,
    target,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto clo_pairs = xa_be_a64_clo_self_pairs(clo_self_vids, loc_map, live_m, nullptr);
  const auto reg_pairs = xa_append_fast(al_nth(int64_t{0}, sp), clo_pairs);
  const auto extras = al_nth(int64_t{1}, sp);
  const auto has_extra_p = al_nth(int64_t{2}, sp);
  const auto t2_loads = al_nth(int64_t{3}, sp);
  const auto movs = xa_be_a64_resolve_parcopy_fast(reg_pairs);
  if (al_is_pair(movs) && al_eq(al_head(movs), al_sym("err"))) {
    throw std::runtime_error(al_str(al_cat("A64 entry v2 parcopy error: ", al_nth(int64_t{1}, movs))));
  } else {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_parcopy_movs(movs, fr, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_load_extra_params(has_extra_p, extras, fr, _x_th_2);
    return xa_be_a64_load_tier2_params(t2_loads, fr, _x_th_3);
  }
}

/// Split AArch64 call arguments `args` under layout `lay` into `(reg-pairs imm-regs extras max-e t2-stores)`.
[[nodiscard]] AlVal xa_be_a64_split_call_args_lay(auto args, auto pos, auto lay, auto vmap, auto loc_map, auto target, auto reg_pairs, auto imm_regs, auto extras, auto max_e, auto t2_stores) {
  if (al_is_null(args)) {
    return al_list(
      al_reverse(reg_pairs),
      al_reverse(imm_regs),
      al_reverse(extras),
      max_e,
      al_reverse(t2_stores)
    );
  } else {
    const auto op = al_head(args);
    const auto tag = xa_air_v_op_tag(op);
    const auto slot = xa_air_int_arg_slot(lay, pos);
    const auto kind = al_head(slot);
    const auto targs = xa_air_ra_tgt_args(target);
    if (al_eq(kind, al_sym("gpr")) || al_eq(kind, al_sym("fp"))) {
      const auto dst_reg = al_if(al_eq(kind, al_sym("gpr")), [&]() { return al_nth(al_nth(int64_t{1}, slot), targs); }, [&]() { return al_nth(int64_t{1}, slot); });
      if (al_eq(tag, al_sym("var"))) {
        const auto loc = xa_be_a64_ra_loc(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)));
        return xa_be_a64_split_call_args_lay(
          al_tail(args),
          al_fx_add(pos, int64_t{1}),
          lay,
          vmap,
          loc_map,
          target,
          al_cons(al_cons(dst_reg, loc), reg_pairs),
          imm_regs,
          extras,
          max_e,
          t2_stores
        );
      } else {
        return xa_be_a64_split_call_args_lay(
          al_tail(args),
          al_fx_add(pos, int64_t{1}),
          lay,
          vmap,
          loc_map,
          target,
          reg_pairs,
          al_cons(al_cons(dst_reg, op), imm_regs),
          extras,
          max_e,
          t2_stores
        );
      }
    } else if (al_eq(kind, al_sym("tier2"))) {
      return xa_be_a64_split_call_args_lay(
        al_tail(args),
        al_fx_add(pos, int64_t{1}),
        lay,
        vmap,
        loc_map,
        target,
        reg_pairs,
        imm_regs,
        extras,
        max_e,
        al_cons(al_cons(al_nth(int64_t{1}, slot), op), t2_stores)
      );
    } else if (al_eq(kind, al_sym("extra"))) {
      const auto ei = al_nth(int64_t{1}, slot);
      const auto rk = al_nth(int64_t{2}, slot);
      const auto ne = al_fx_add(ei, (al_eq(rk, al_sym("simd")) ? int64_t{2} : int64_t{1}));
      return xa_be_a64_split_call_args_lay(
        al_tail(args),
        al_fx_add(pos, int64_t{1}),
        lay,
        vmap,
        loc_map,
        target,
        reg_pairs,
        imm_regs,
        al_cons(al_list(ei, rk, op), extras),
        al_if((ne > max_e), [&]() { return ne; }, [&]() { return max_e; }),
        t2_stores
      );
    } else {
      return xa_be_a64_split_call_args_lay(
        al_tail(args),
        al_fx_add(pos, int64_t{1}),
        lay,
        vmap,
        loc_map,
        target,
        reg_pairs,
        imm_regs,
        extras,
        max_e,
        t2_stores
      );
    }
  }
}

/// Store AArch64 Tier-2 call arguments into `[sp + 8*j]` using only `x16` (before Tier-1/ABI register parcopy).
[[nodiscard]] AlVal xa_be_a64_store_tier2_args(auto t2_stores, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_is_null(t2_stores)) {
    return st;
  } else {
    const auto it = al_head(t2_stores);
    const auto j = al_head(it);
    const auto op = al_tail(it);
    const auto disp = al_fx_mul(int64_t{8}, j);
    const auto var_p = al_eq(xa_air_v_op_tag(op), al_sym("var"));
    const auto xloc = al_if(al_truthy(var_p), [&]() { return xa_be_a64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr); }, [&]() { return nullptr; });
    const auto st1 = [&]() -> AlVal {
      if (al_truthy(var_p) && al_eq(al_head(xloc), al_sym("fpr"))) {
        return xa_be_a64_emit(al_list(al_sym("str-d"), al_tail(xloc), int64_t{31}, disp), st);
      } else if (al_truthy(var_p) && al_eq(al_head(xloc), al_sym("mem"))) {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off(
          al_sym("x"),
          int64_t{16},
          int64_t{29},
          al_tail(xloc),
          int64_t{17},
          _x_th_1
        );
        return xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{16}, int64_t{31}, disp), _x_th_2);
      } else if (al_truthy(var_p) && al_eq(al_head(xloc), al_sym("gpr"))) {
        return xa_be_a64_emit(al_list(al_sym("str-x"), al_tail(xloc), int64_t{31}, disp), st);
      } else {
        [[maybe_unused]] const auto _x_th_1 = st;
        [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(op, int64_t{16}, loc_map, vmap, fr, nullptr, data_map, _x_th_1);
        return xa_be_a64_emit(al_list(al_sym("str-x"), int64_t{16}, int64_t{31}, disp), _x_th_2);
      }
    }();
    return xa_be_a64_store_tier2_args(al_tail(t2_stores), loc_map, vmap, fr, data_map, st1);
  }
}

/// Set up AArch64 arguments under layout `lay`: extras -> Tier-2 `[sp + 8*j]` -> register parcopy -> immediates.
[[nodiscard]] AlVal xa_be_a64_emit_abi_args_setup(auto lay, auto args, auto extra_pairs, [[maybe_unused]] auto valtbl, auto loc_map, auto vmap, auto fr, auto data_map, auto is_tail_p, auto st) {
  [[maybe_unused]] const auto _chk = [&]() -> AlVal {
    if (al_truthy(is_tail_p) && (xa_air_int_tier2_count(lay) > int64_t{0})) {
      throw std::runtime_error(al_str("A64 Tier-2 tailcall is forbidden (must demote)"));
    } else {
      return nullptr;
    }
  }();
  const auto target = xa_air_ra_target_a64();
  const auto sp = xa_be_a64_split_call_args_lay(
    args,
    int64_t{0},
    lay,
    vmap,
    loc_map,
    target,
    nullptr,
    nullptr,
    nullptr,
    int64_t{0},
    nullptr
  );
  const auto reg_pairs = xa_append_fast(al_nth(int64_t{0}, sp), extra_pairs);
  const auto imm_regs = al_nth(int64_t{1}, sp);
  const auto extras = al_nth(int64_t{2}, sp);
  const auto n_qwords = al_nth(int64_t{3}, sp);
  const auto t2_stores = al_nth(int64_t{4}, sp);
  const auto st1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_store_extra_call_args(extras, n_qwords, loc_map, vmap, fr, data_map, _x_th_1);
    return xa_be_a64_store_tier2_args(t2_stores, loc_map, vmap, fr, data_map, _x_th_2);
  }();
  const auto movs = xa_be_a64_resolve_parcopy_fast(reg_pairs);
  if (al_is_pair(movs) && al_eq(al_head(movs), al_sym("err"))) {
    throw std::runtime_error(al_str(al_cat("A64 ABI call parcopy error: ", al_nth(int64_t{1}, movs))));
  } else {
    [[maybe_unused]] const auto _x_th_1 = st1;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_parcopy_movs(movs, fr, _x_th_1);
    return xa_be_a64_load_imm_call_args(imm_regs, loc_map, vmap, fr, data_map, _x_th_2);
  }
}

/// Build parcopy pairs for direct `raw-mv` GPR results (`x0..x7`, no marker check, no nil clamp, no mv-roots).
[[nodiscard]] AlVal xa_be_a64_raw_mv_gpr_pairs(auto ra_locs, auto lives, auto idx, auto acc) {
  if (al_is_null(ra_locs) || al_is_null(lives)) {
    return al_reverse(acc);
  } else if (idx >= int64_t{8}) {
    throw std::runtime_error(al_str(al_cat("A64 raw-mv GPR recv overflow: max 8 regs, got idx ", al_str(idx))));
  } else if (al_truthy(al_head(lives))) {
    return xa_be_a64_raw_mv_gpr_pairs(
      al_tail(ra_locs),
      al_tail(lives),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_cons(al_head(ra_locs), al_cat("x", al_str(idx))), acc)
    );
  } else {
    return xa_be_a64_raw_mv_gpr_pairs(
      al_tail(ra_locs),
      al_tail(lives),
      al_fx_add(idx, int64_t{1}),
      acc
    );
  }
}

/// Receive `raw-mv` call results directly from `d0..d7` and `x0..x7` via parallel copies (zero TC access).
[[nodiscard]] AlVal xa_be_a64_emit_recv_raw_mv(auto dsts, auto loc_map, auto vmap, auto fr, auto use_cnt_m, auto st) {
  if (al_is_null(dsts)) {
    return st;
  } else {
    const auto sp = xa_be_a64_split_recv_dsts_ex(
      dsts,
      loc_map,
      vmap,
      fr,
      use_cnt_m,
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      nullptr
    );
    const auto gpr_ra = al_nth(int64_t{0}, sp);
    const auto gpr_live = al_nth(int64_t{2}, sp);
    const auto fp_pairs = al_nth(int64_t{3}, sp);
    const auto fp_movs = xa_be_a64_resolve_parcopy_fast(fp_pairs);
    const auto st1 = [&]() -> AlVal {
      if (al_is_pair(fp_movs) && al_eq(al_head(fp_movs), al_sym("err"))) {
        throw std::runtime_error(al_str(al_cat("A64 raw-mv recv FP parcopy error: ", al_nth(int64_t{1}, fp_movs))));
      } else {
        return xa_be_a64_emit_parcopy_movs(fp_movs, fr, st);
      }
    }();
    const auto gpr_pairs = xa_be_a64_raw_mv_gpr_pairs(gpr_ra, gpr_live, int64_t{0}, nullptr);
    const auto gpr_movs = xa_be_a64_resolve_parcopy_fast(gpr_pairs);
    if (al_is_pair(gpr_movs) && al_eq(al_head(gpr_movs), al_sym("err"))) {
      throw std::runtime_error(al_str(al_cat("A64 raw-mv recv GPR parcopy error: ", al_nth(int64_t{1}, gpr_movs))));
    } else {
      return xa_be_a64_emit_parcopy_movs(gpr_movs, fr, st1);
    }
  }
}

/// Scan AArch64 MIR `ir-list` before the first call for `[x29 + 16 + 8*j]` Tier-2 entry loads (single or paired).
[[nodiscard]] AlVal xa_be_a64_t2_scan_entry(auto xs, auto idx, auto start, auto end, auto acc) {
  if (al_is_null(xs)) {
    return al_list(start, end, al_reverse(acc));
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    if (al_eq(op, al_sym("bl")) || al_eq(op, al_sym("blr"))) {
      return al_list(start, end, al_reverse(acc));
    } else if ((al_eq(op, al_sym("ldr-d")) || al_eq(op, al_sym("ldr-x"))) &&
      al_is_pair(al_tail(al_tail(al_tail(ins)))) &&
      (al_nth(int64_t{2}, ins) == int64_t{29}) &&
      (al_nth(int64_t{3}, ins) >= int64_t{16}) &&
      (al_mod(al_fx_sub(al_nth(int64_t{3}, ins), int64_t{16}), int64_t{8}) == int64_t{0})) {
      const auto j = al_fx_div(al_fx_sub(al_nth(int64_t{3}, ins), int64_t{16}), int64_t{8});
      return xa_be_a64_t2_scan_entry(
        al_tail(xs),
        al_fx_add(idx, int64_t{1}),
        al_if((start < int64_t{0}), [&]() { return idx; }, [&]() { return start; }),
        al_fx_add(idx, int64_t{1}),
        al_cons(al_list(j, idx, al_nth(int64_t{1}, ins)), acc)
      );
    } else if ((al_eq(op, al_sym("ldp-d-off")) || al_eq(op, al_sym("ldp-off"))) &&
      al_is_pair(al_tail(al_tail(al_tail(al_tail(ins))))) &&
      (al_nth(int64_t{3}, ins) == int64_t{29}) &&
      (al_nth(int64_t{4}, ins) >= int64_t{2})) {
      const auto j = al_fx_sub(al_nth(int64_t{4}, ins), int64_t{2});
      return xa_be_a64_t2_scan_entry(
        al_tail(xs),
        al_fx_add(idx, int64_t{1}),
        al_if((start < int64_t{0}), [&]() { return idx; }, [&]() { return start; }),
        al_fx_add(idx, int64_t{1}),
        al_cons(al_list(al_fx_add(j, int64_t{1}), idx, al_nth(int64_t{2}, ins)), al_cons(al_list(j, idx, al_nth(int64_t{1}, ins)), acc))
      );
    } else {
      return xa_be_a64_t2_scan_entry(al_tail(xs), al_fx_add(idx, int64_t{1}), start, end, acc);
    }
  }
}

/// Scan AArch64 MIR `ir-list` for Tier-2 call sites: `(bl-idx callee (j store-idx) ...)` (single or paired stores).
[[nodiscard]] AlVal xa_be_a64_t2_scan_calls(auto xs, auto idx, auto cur_stores, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    if ((al_eq(op, al_sym("str-d")) || al_eq(op, al_sym("str-x"))) &&
      al_is_pair(al_tail(al_tail(al_tail(ins)))) &&
      (al_nth(int64_t{2}, ins) == int64_t{31}) &&
      (al_nth(int64_t{3}, ins) >= int64_t{0}) &&
      (al_mod(al_nth(int64_t{3}, ins), int64_t{8}) == int64_t{0})) {
      const auto j = al_fx_div(al_nth(int64_t{3}, ins), int64_t{8});
      return xa_be_a64_t2_scan_calls(
        al_tail(xs),
        al_fx_add(idx, int64_t{1}),
        al_cons(al_cons(j, idx), cur_stores),
        acc
      );
    } else if ((al_eq(op, al_sym("stp-d-off")) || al_eq(op, al_sym("stp-off"))) &&
      al_is_pair(al_tail(al_tail(al_tail(al_tail(ins))))) &&
      (al_nth(int64_t{3}, ins) == int64_t{31}) &&
      (al_nth(int64_t{4}, ins) >= int64_t{0})) {
      const auto j = al_nth(int64_t{4}, ins);
      return xa_be_a64_t2_scan_calls(
        al_tail(xs),
        al_fx_add(idx, int64_t{1}),
        al_cons(al_cons(al_fx_add(j, int64_t{1}), idx), al_cons(al_cons(j, idx), cur_stores)),
        acc
      );
    } else if (al_eq(op, al_sym("bl")) && al_is_pair(al_tail(ins))) {
      return xa_be_a64_t2_scan_calls(
        al_tail(xs),
        al_fx_add(idx, int64_t{1}),
        nullptr,
        al_if(al_is_null(cur_stores), [&]() { return acc; }, [&]() { return al_cons(al_list(idx, al_str(al_nth(int64_t{1}, ins)), al_reverse(cur_stores)), acc); })
      );
    } else if (al_eq(op, al_sym("lbl")) ||
      al_eq(op, al_sym("b")) ||
      al_eq(op, al_sym("bcond")) ||
      al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("blr")) ||
      al_eq(op, al_sym("ret")) ||
      ((al_eq(op, al_sym("sub-i")) ||
          al_eq(op, al_sym("add-i")) ||
          al_eq(op, al_sym("sub-r")) ||
          al_eq(op, al_sym("add-r")) ||
          al_eq(op, al_sym("mov-rr"))) &&
        al_is_pair(al_tail(ins)) &&
        (al_nth(int64_t{1}, ins) == int64_t{31}))) {
      return xa_be_a64_t2_scan_calls(al_tail(xs), al_fx_add(idx, int64_t{1}), nullptr, acc);
    } else {
      return xa_be_a64_t2_scan_calls(al_tail(xs), al_fx_add(idx, int64_t{1}), cur_stores, acc);
    }
  }
}

/// Text of the `(air-fn ...) (tier2-v1 ...)` sections of one AArch64 dump entry for AIR function `afn` and `ir-list`.
[[nodiscard]] AlVal xa_be_a64_tier2_dump_ev(auto afn, auto ir_list) {
  const auto tgt = xa_air_ra_target_a64();
  const auto ob = xa_be_a64_tier2_out_bytes(afn);
  const auto m_in = xa_air_int_tier2_count(xa_air_int_fn_layout(afn, tgt));
  const auto ec = al_if((m_in > int64_t{0}), [&]() { return xa_be_a64_t2_scan_entry(ir_list, int64_t{0}, int64_t{-1}, int64_t{0}, nullptr); }, [&]() { return al_list(int64_t{0}, int64_t{0}, nullptr); });
  const auto cs = al_if((ob > int64_t{0}), [&]() { return xa_be_a64_t2_scan_calls(ir_list, int64_t{0}, nullptr, nullptr); }, [&]() { return nullptr; });
  const auto afn_sec = al_cat("(air-fn ", al_cat(xa_ir_sexp_esc(xa_air_fn_name(afn)), ") "));
  return al_cat(afn_sec, xa_be_t2_fmt_section(afn, tgt, ob, ec, cs));
}

/// Resolves the `i`-th destination `xloc` of a multi-dst AArch64 `l.isa` instruction.
// local
[[nodiscard]] AlVal xa_be_a64_isa_dst_xloc(auto dsts, auto i, auto loc_map, auto vmap, auto fr) {
  return xa_be_a64_vreg_loc(xa_air_v_dst_name(al_nth(i, dsts)), loc_map, vmap, fr);
}

/// Lowers AArch64 `hvc #0` / `smc #0` (SMCCC `x0..x3` -> `x0..x3`) using frame temp slots to avoid overlaps.
// local
[[nodiscard]] AlVal xa_be_a64_lower_isa_smccc(auto op, auto dsts, auto args, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto d0 = xa_be_a64_isa_dst_xloc(dsts, int64_t{0}, loc_map, vmap, fr);
  const auto d1 = xa_be_a64_isa_dst_xloc(dsts, int64_t{1}, loc_map, vmap, fr);
  const auto d2 = xa_be_a64_isa_dst_xloc(dsts, int64_t{2}, loc_map, vmap, fr);
  const auto d3 = xa_be_a64_isa_dst_xloc(dsts, int64_t{3}, loc_map, vmap, fr);
  const auto t0 = xa_be_a64_fr_tmp0(fr);
  const auto t1 = xa_be_a64_fr_tmp1(fr);
  const auto t2 = xa_be_a64_fr_tmp2(fr);
  const auto t3 = xa_be_a64_fr_tmp3(fr);
  [[maybe_unused]] const auto _x_th_1 = st;
  [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
    al_nth(int64_t{0}, args),
    int64_t{16},
    loc_map,
    vmap,
    fr,
    nullptr,
    data_map,
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_store_off(
    al_sym("x"),
    int64_t{16},
    int64_t{29},
    t0,
    int64_t{17},
    _x_th_2
  );
  [[maybe_unused]] const auto _x_th_4 = xa_be_a64_load_op_gpr(
    al_nth(int64_t{1}, args),
    int64_t{16},
    loc_map,
    vmap,
    fr,
    nullptr,
    data_map,
    _x_th_3
  );
  [[maybe_unused]] const auto _x_th_5 = xa_be_a64_emit_store_off(
    al_sym("x"),
    int64_t{16},
    int64_t{29},
    t1,
    int64_t{17},
    _x_th_4
  );
  [[maybe_unused]] const auto _x_th_6 = xa_be_a64_load_op_gpr(
    al_nth(int64_t{2}, args),
    int64_t{16},
    loc_map,
    vmap,
    fr,
    nullptr,
    data_map,
    _x_th_5
  );
  [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit_store_off(
    al_sym("x"),
    int64_t{16},
    int64_t{29},
    t2,
    int64_t{17},
    _x_th_6
  );
  [[maybe_unused]] const auto _x_th_8 = xa_be_a64_load_op_gpr(
    al_nth(int64_t{3}, args),
    int64_t{16},
    loc_map,
    vmap,
    fr,
    nullptr,
    data_map,
    _x_th_7
  );
  [[maybe_unused]] const auto _x_th_9 = xa_be_a64_emit_store_off(
    al_sym("x"),
    int64_t{16},
    int64_t{29},
    t3,
    int64_t{17},
    _x_th_8
  );
  [[maybe_unused]] const auto _x_th_10 = xa_be_a64_emit_load_off(al_sym("x"), int64_t{0}, int64_t{29}, t0, int64_t{17}, _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_be_a64_emit_load_off(al_sym("x"), int64_t{1}, int64_t{29}, t1, int64_t{17}, _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_be_a64_emit_load_off(al_sym("x"), int64_t{2}, int64_t{29}, t2, int64_t{17}, _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = xa_be_a64_emit_load_off(al_sym("x"), int64_t{3}, int64_t{29}, t3, int64_t{17}, _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xa_be_a64_emit(al_list(op, int64_t{0}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = xa_be_a64_emit_store_off(
    al_sym("x"),
    int64_t{0},
    int64_t{29},
    t0,
    int64_t{17},
    _x_th_14
  );
  [[maybe_unused]] const auto _x_th_16 = xa_be_a64_emit_store_off(
    al_sym("x"),
    int64_t{1},
    int64_t{29},
    t1,
    int64_t{17},
    _x_th_15
  );
  [[maybe_unused]] const auto _x_th_17 = xa_be_a64_emit_store_off(
    al_sym("x"),
    int64_t{2},
    int64_t{29},
    t2,
    int64_t{17},
    _x_th_16
  );
  [[maybe_unused]] const auto _x_th_18 = xa_be_a64_emit_store_off(
    al_sym("x"),
    int64_t{3},
    int64_t{29},
    t3,
    int64_t{17},
    _x_th_17
  );
  [[maybe_unused]] const auto _x_th_19 = xa_be_a64_emit_load_off(
    al_sym("x"),
    int64_t{16},
    int64_t{29},
    t0,
    int64_t{17},
    _x_th_18
  );
  [[maybe_unused]] const auto _x_th_20 = xa_be_a64_store_gpr(d0, int64_t{16}, _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = xa_be_a64_emit_load_off(
    al_sym("x"),
    int64_t{16},
    int64_t{29},
    t1,
    int64_t{17},
    _x_th_20
  );
  [[maybe_unused]] const auto _x_th_22 = xa_be_a64_store_gpr(d1, int64_t{16}, _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = xa_be_a64_emit_load_off(
    al_sym("x"),
    int64_t{16},
    int64_t{29},
    t2,
    int64_t{17},
    _x_th_22
  );
  [[maybe_unused]] const auto _x_th_24 = xa_be_a64_store_gpr(d2, int64_t{16}, _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = xa_be_a64_emit_load_off(
    al_sym("x"),
    int64_t{16},
    int64_t{29},
    t3,
    int64_t{17},
    _x_th_24
  );
  return xa_be_a64_store_gpr(d3, int64_t{16}, _x_th_25);
}

/// Lowers privileged & ISA AArch64 `l.isa` instructions (`mrs`/`msr`, `rndr`/`rndrrs`, `hvc0`/`smc0`, `wfi`,
/// cache maintenance by VA, and explicit barriers); fails closed on non-AArch64 or disallowed sysregs.
[[nodiscard]] AlVal xa_be_a64_lower_isa(auto ins, auto dsts, auto args, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  const auto attrs = xa_air_inst_attrs(ins);
  const auto ka = xa_air_v_get_attr(attrs, "isa");
  const auto kind = al_if(((!al_is_null(ka)) && al_is_str(al_tail(ka))), [&]() { return al_tail(ka); }, [&]() { return ""; });
  if (al_equal(kind, "a64-mrs")) {
    const auto sa = xa_air_v_get_attr(attrs, "sysreg");
    const auto sname = al_if(((!al_is_null(sa)) && al_is_str(al_tail(sa))), [&]() { return al_tail(sa); }, [&]() { return ""; });
    const auto sinfo = xa_air_a64_sysreg_info(sname);
    [[maybe_unused]] const auto _ok = [&]() -> AlVal {
      if ((!al_is_null(sinfo)) && (!(al_equal(al_nth(int64_t{1}, sinfo), "wo")))) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("xa_be_a64: disallowed mrs sysreg ", sname)));
      }
    }();
    const auto d0 = xa_be_a64_isa_dst_xloc(dsts, int64_t{0}, loc_map, vmap, fr);
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(
      al_list(al_sym("mrs-sysreg"), int64_t{16}, al_nth(int64_t{0}, sinfo)),
      _x_th_1
    );
    return xa_be_a64_store_gpr(d0, int64_t{16}, _x_th_2);
  } else if (al_equal(kind, "a64-msr")) {
    const auto sa = xa_air_v_get_attr(attrs, "sysreg");
    const auto sname = al_if(((!al_is_null(sa)) && al_is_str(al_tail(sa))), [&]() { return al_tail(sa); }, [&]() { return ""; });
    const auto sinfo = xa_air_a64_sysreg_info(sname);
    [[maybe_unused]] const auto _ok = [&]() -> AlVal {
      if ((!al_is_null(sinfo)) && (!(al_equal(al_nth(int64_t{1}, sinfo), "ro")))) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("xa_be_a64: disallowed msr sysreg ", sname)));
      }
    }();
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
      al_nth(int64_t{0}, args),
      int64_t{16},
      loc_map,
      vmap,
      fr,
      nullptr,
      data_map,
      _x_th_1
    );
    return xa_be_a64_emit(
      al_list(al_sym("msr-sysreg"), int64_t{16}, al_nth(int64_t{0}, sinfo)),
      _x_th_2
    );
  } else if (al_equal(kind, "a64-rndr") || al_equal(kind, "a64-rndrrs")) {
    const auto d0 = xa_be_a64_isa_dst_xloc(dsts, int64_t{0}, loc_map, vmap, fr);
    const auto d1 = xa_be_a64_isa_dst_xloc(dsts, int64_t{1}, loc_map, vmap, fr);
    const auto enc = (al_equal(kind, "a64-rndr") ? int64_t{22816} : int64_t{22817});
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("mrs-sysreg"), int64_t{16}, enc), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit(al_list(al_sym("cset"), int64_t{17}, "ne"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_a64_store_gpr(d1, int64_t{17}, _x_th_3);
    return xa_be_a64_store_gpr(d0, int64_t{16}, _x_th_4);
  } else if (al_equal(kind, "a64-hvc0")) {
    return xa_be_a64_lower_isa_smccc(al_sym("hvc"), dsts, args, loc_map, vmap, fr, data_map, st);
  } else if (al_equal(kind, "a64-smc0")) {
    return xa_be_a64_lower_isa_smccc(al_sym("smc"), dsts, args, loc_map, vmap, fr, data_map, st);
  } else if (al_equal(kind, "a64-wfi")) {
    return xa_be_a64_emit(al_list(al_sym("wfi")), st);
  } else if (al_equal(kind, "a64-dsb-sy")) {
    return xa_be_a64_emit(al_list(al_sym("dsb-sy")), st);
  } else if (al_equal(kind, "a64-dsb-ish")) {
    return xa_be_a64_emit(al_list(al_sym("dsb-ish")), st);
  } else if (al_equal(kind, "a64-dsb-ishst")) {
    return xa_be_a64_emit(al_list(al_sym("dsb-ishst")), st);
  } else if (al_equal(kind, "a64-isb")) {
    return xa_be_a64_emit(al_list(al_sym("isb")), st);
  } else if (al_equal(kind, "a64-dc-cvac") ||
    al_equal(kind, "a64-dc-civac") ||
    al_equal(kind, "a64-dc-ivac") ||
    al_equal(kind, "a64-ic-ivau")) {
    const auto mop = [&]() -> AlVal {
      if (al_equal(kind, "a64-dc-cvac")) {
        return al_sym("dc-cvac");
      } else if (al_equal(kind, "a64-dc-civac")) {
        return al_sym("dc-civac");
      } else if (al_equal(kind, "a64-dc-ivac")) {
        return al_sym("dc-ivac");
      } else {
        return al_sym("ic-ivau");
      }
    }();
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_op_gpr(
      al_nth(int64_t{0}, args),
      int64_t{16},
      loc_map,
      vmap,
      fr,
      nullptr,
      data_map,
      _x_th_1
    );
    return xa_be_a64_emit(al_list(mop, int64_t{16}), _x_th_2);
  } else {
    throw std::runtime_error(al_str(al_cat("xa_be_a64: unsupported or wrong-arch l.isa kind: ", kind)));
  }
}

