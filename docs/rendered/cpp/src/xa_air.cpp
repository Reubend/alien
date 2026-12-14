// [Alien pure view (cpp) | 292 fns, 0 structs | 0 effectful]
// effects: pmap=3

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
template <typename C> inline auto al_vec_from_list(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;
  else { (void)xs; return std::vector<AlVal>{}; }
}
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

// Alien `int` is an exact integer; this C++20 view spells it as 64-bit AlInt: int arithmetic is checked and
// throws std::overflow_error past the int64_t range, as does evaluating an integer literal beyond it.
using AlInt = int64_t;

/// List of AIR identifiers, names, tokens, or verifier diagnostic messages.
using XaAirStrList = std::vector<std::string>;

/// List of AIR integer block IDs or indices.
using XaAirIntList = std::vector<int64_t>;

/// String-to-string AIR lookup map alias.
using XaAirStrMap = std::unordered_map<std::string, std::string>;

/// String-to-integer AIR index map alias (e.g., block-name to block-ID maps).
using XaAirIdMap = std::unordered_map<std::string, int64_t>;

/// String membership set alias for AIR passes.
using XaAirSet = std::unordered_map<std::string, bool>;

/// Integer membership set alias for AIR CFG and verifier passes.
using XaAirIntSet = std::unordered_map<int64_t, bool>;

/// Pair of fixnum integers for AIR bounds and counts.
using XaAirIntPair = std::pair<int64_t, int64_t>;

/// Tagged AIR parse/verify result pair: `(t . val)` on success, `(nil . msg)` on error.
using XaAirRes = AlPair;

/// Checked unary mapping function type for AIR list transformers.
template <typename A = AlVal, typename B = AlVal>
using XaAirMapper = std::function<B(A)>;

[[nodiscard]] std::vector<AlVal> xa_air_list_to_vec_long(std::vector<AlVal> xs, auto t8);
[[nodiscard]] AlVal xa_tgt_x64_p(auto td);
[[nodiscard]] AlVal xa_air_fact_len_lin_ok_p(auto k, auto terms);
[[nodiscard]] AlVal xa_air_fact_len_lin_terms_ok_p(auto terms);
[[nodiscard]] AlVal xa_air_v_clo_local(auto name, auto fn_map);
[[nodiscard]] AlVal xa_air_v_dyn_thunk_p(auto nm);
[[nodiscard]] AlVal xa_air_v_cap_atom_mask(auto r);
[[nodiscard]] AlVal xa_air_v_eff_sweep(auto ss, auto em, auto chg);
[[nodiscard]] AlVal xa_air_v_eff_deps_or(auto deps, auto em, auto acc);
[[nodiscard]] AlVal xa_air_v_eff_caps_map(auto funcs, auto fn_map);
[[nodiscard]] AlVal xa_air_v_build_cfg_desc(auto blocks, auto b, auto blkidx, auto edges_m, auto succs_m, auto preds_m, auto in_edges_m, auto htargets_m, auto catch_p);
[[nodiscard]] AlVal xa_air_v_build_cfg_opts(auto blocks, auto b, auto nb, auto blkidx, auto edges_m, auto succs_m, auto preds_m, auto in_edges_m, auto htargets_m, auto catch_p);
[[nodiscard]] AlVal xa_air_v_dfs_rpo_cursor(auto b, auto rem_s, auto parents, auto visited, auto post, auto succs_m);
[[nodiscard]] AlVal xa_air_v_p1_bs_df(auto wl, auto ctx, std::vector<AlVal> din, std::vector<AlVal> pin, std::vector<int64_t> seen, std::vector<int64_t> in_wl);

/// Wraps a successful AIR parse or verification result in a (t . value) pair.
[[nodiscard]] XaAirRes xa_air_ok(auto v) {
  return al_cons(true, v);
}

/// Constructs a tagged AIR error result (nil . msg) for uniform failure propagation.
[[nodiscard]] XaAirRes xa_air_err(auto msg) {
  return al_cons(nullptr, msg);
}

/// Tests whether an AIR result pair represents an error (car is nil).
[[nodiscard]] bool xa_air_err_p(XaAirRes res) {
  return al_is_null(al_head(res));
}

/// Converts a Lisp list into a fixed-length vector, handling the empty-list case. Lists of up to 16 elements build the
/// vector with one direct `vec` call: `apply` on the variadic `vec` walks the list twice and allocates twice.
[[nodiscard]] std::vector<AlVal> xa_air_list_to_vec(std::vector<AlVal> xs) {
  if (al_list_empty(xs)) {
    return std::vector<AlVal>{};
  } else {
    const auto t1 = al_tail(xs);
    if (al_list_empty(t1)) {
      return std::vector<AlVal>{al_head(xs)};
    } else {
      const auto t2 = al_tail(t1);
      if (al_list_empty(t2)) {
        return std::vector<AlVal>{al_head(xs), al_head(t1)};
      } else {
        const auto t3 = al_tail(t2);
        if (al_list_empty(t3)) {
          return std::vector<AlVal>{al_head(xs), al_head(t1), al_head(t2)};
        } else {
          const auto t4 = al_tail(t3);
          if (al_list_empty(t4)) {
            return std::vector<AlVal>{al_head(xs), al_head(t1), al_head(t2), al_head(t3)};
          } else {
            const auto t5 = al_tail(t4);
            if (al_list_empty(t5)) {
              return std::vector<AlVal>{al_head(xs), al_head(t1), al_head(t2), al_head(t3), al_head(t4)};
            } else {
              const auto t6 = al_tail(t5);
              if (al_list_empty(t6)) {
                return std::vector<AlVal>{
                  al_head(xs),
                  al_head(t1),
                  al_head(t2),
                  al_head(t3),
                  al_head(t4),
                  al_head(t5),
                };
              } else {
                const auto t7 = al_tail(t6);
                if (al_list_empty(t7)) {
                  return std::vector<AlVal>{
                    al_head(xs),
                    al_head(t1),
                    al_head(t2),
                    al_head(t3),
                    al_head(t4),
                    al_head(t5),
                    al_head(t6),
                  };
                } else if (al_list_empty(al_tail(t7))) {
                  return std::vector<AlVal>{
                    al_head(xs),
                    al_head(t1),
                    al_head(t2),
                    al_head(t3),
                    al_head(t4),
                    al_head(t5),
                    al_head(t6),
                    al_head(t7),
                  };
                } else {
                  return xa_air_list_to_vec_long(xs, al_tail(t7));
                }
              }
            }
          }
        }
      }
    }
  }
}

/// xa-air-list-to-vec for a list of more than 8 elements (`t8`: the cell of its ninth): one direct `vec` call up to 16
/// elements, `apply` beyond.
[[nodiscard]] std::vector<AlVal> xa_air_list_to_vec_long(std::vector<AlVal> xs, auto t8) {
  const auto c1 = al_tail(xs);
  const auto c2 = al_tail(c1);
  const auto c3 = al_tail(c2);
  const auto c4 = al_tail(c3);
  const auto c5 = al_tail(c4);
  const auto c6 = al_tail(c5);
  const auto c7 = al_tail(c6);
  const auto t9 = al_tail(t8);
  if (al_is_null(t9)) {
    return std::vector<AlVal>{
      al_head(xs),
      al_head(c1),
      al_head(c2),
      al_head(c3),
      al_head(c4),
      al_head(c5),
      al_head(c6),
      al_head(c7),
      al_head(t8),
    };
  } else {
    const auto t10 = al_tail(t9);
    if (al_is_null(t10)) {
      return std::vector<AlVal>{
        al_head(xs),
        al_head(c1),
        al_head(c2),
        al_head(c3),
        al_head(c4),
        al_head(c5),
        al_head(c6),
        al_head(c7),
        al_head(t8),
        al_head(t9),
      };
    } else {
      const auto t11 = al_tail(t10);
      if (al_is_null(t11)) {
        return std::vector<AlVal>{
          al_head(xs),
          al_head(c1),
          al_head(c2),
          al_head(c3),
          al_head(c4),
          al_head(c5),
          al_head(c6),
          al_head(c7),
          al_head(t8),
          al_head(t9),
          al_head(t10),
        };
      } else {
        const auto t12 = al_tail(t11);
        if (al_is_null(t12)) {
          return std::vector<AlVal>{
            al_head(xs),
            al_head(c1),
            al_head(c2),
            al_head(c3),
            al_head(c4),
            al_head(c5),
            al_head(c6),
            al_head(c7),
            al_head(t8),
            al_head(t9),
            al_head(t10),
            al_head(t11),
          };
        } else {
          const auto t13 = al_tail(t12);
          if (al_is_null(t13)) {
            return std::vector<AlVal>{
              al_head(xs),
              al_head(c1),
              al_head(c2),
              al_head(c3),
              al_head(c4),
              al_head(c5),
              al_head(c6),
              al_head(c7),
              al_head(t8),
              al_head(t9),
              al_head(t10),
              al_head(t11),
              al_head(t12),
            };
          } else {
            const auto t14 = al_tail(t13);
            if (al_is_null(t14)) {
              return std::vector<AlVal>{
                al_head(xs),
                al_head(c1),
                al_head(c2),
                al_head(c3),
                al_head(c4),
                al_head(c5),
                al_head(c6),
                al_head(c7),
                al_head(t8),
                al_head(t9),
                al_head(t10),
                al_head(t11),
                al_head(t12),
                al_head(t13),
              };
            } else {
              const auto t15 = al_tail(t14);
              if (al_is_null(t15)) {
                return std::vector<AlVal>{
                  al_head(xs),
                  al_head(c1),
                  al_head(c2),
                  al_head(c3),
                  al_head(c4),
                  al_head(c5),
                  al_head(c6),
                  al_head(c7),
                  al_head(t8),
                  al_head(t9),
                  al_head(t10),
                  al_head(t11),
                  al_head(t12),
                  al_head(t13),
                  al_head(t14),
                };
              } else if (al_is_null(al_tail(t15))) {
                return std::vector<AlVal>{
                  al_head(xs),
                  al_head(c1),
                  al_head(c2),
                  al_head(c3),
                  al_head(c4),
                  al_head(c5),
                  al_head(c6),
                  al_head(c7),
                  al_head(t8),
                  al_head(t9),
                  al_head(t10),
                  al_head(t11),
                  al_head(t12),
                  al_head(t13),
                  al_head(t14),
                  al_head(t15),
                };
              } else {
                return al_vec_from_list(xs);
              }
            }
          }
        }
      }
    }
  }
}

/// Tail-recursively maps a unary function over a list into an accumulator, preserving order.
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] std::vector<B> xa_air_map_list_loop(XaAirMapper<A, B> f, std::vector<A> xs, std::vector<B> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else {
    return xa_air_map_list_loop(f, al_tail(xs), al_cons(f(al_head(xs)), acc));
  }
}

/// Validates that an S-expression is nil-terminated rather than an improper dotted pair.
[[nodiscard]] bool xa_air_proper_list_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    return xa_air_proper_list_p(al_tail(xs));
  } else {
    return false;
  }
}

/// Normalizes a non-empty symbol or string into an AIR identifier string (downcasing strings).
[[nodiscard]] AlVal xa_air_ident_str(auto x) {
  if (al_is_sym(x)) {
    const auto s = al_str(x);
    if (al_len(s) > int64_t{0}) {
      return s;
    } else {
      return nullptr;
    }
  } else if (al_is_str(x)) {
    if (al_len(x) > int64_t{0}) {
      return al_string_downcase(x);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Extracts a valid SSA value identifier, rejecting empty names and the reserved boolean t.
[[nodiscard]] AlVal xa_air_val_ident_str(auto x) {
  const auto s = xa_air_ident_str(x);
  if (al_is_null(s) || al_equal(s, "t")) {
    return nullptr;
  } else {
    return s;
  }
}

/// Formats a symbol name for canonical AIR printing, bar-escaping nil and t so they round-trip.
[[nodiscard]] std::string xa_air_sym_repr(auto s) {
  if (!al_is_str(s)) {
    return xa_std_format_sexp(s);
  } else {
    const auto low = al_string_downcase(s);
    if (al_equal(low, "nil") || al_equal(low, "t")) {
      return xa_std_sym_bar_esc(s, int64_t{0}, al_len(s), al_list("|"));
    } else {
      return xa_std_sym_repr(s);
    }
  }
}

/// Tests whether an ASCII byte code is a valid hexadecimal digit (0-9, a-f, A-F).
[[nodiscard]] bool xa_air_hex_char_p(int64_t c) {
  return (((c >= int64_t{48}) && (c <= int64_t{57})) ||
    ((c >= int64_t{97}) && (c <= int64_t{102})) ||
    ((c >= int64_t{65}) && (c <= int64_t{70})));
}

/// Tail-recursively checks that all remaining characters from the given index are hex digits.
[[nodiscard]] bool xa_air_hex_digits_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if (xa_air_hex_char_p(al_at(s, i))) {
    return xa_air_hex_digits_loop(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return false;
  }
}

/// Recognizes #x... / #X... hexadecimal float bit-pattern immediates of 1 to 16 digits.
[[nodiscard]] bool xa_air_hex_imm_p(std::string s) {
  const auto n = al_len(s);
  if ((n < int64_t{3}) || (n > int64_t{18})) {
    return false;
  } else {
    const auto c0 = al_at_c<0>(s);
    const auto c1 = al_at_c<1>(s);
    if ((c0 == int64_t{35}) && ((c1 == int64_t{120}) || (c1 == int64_t{88}))) {
      return xa_air_hex_digits_loop(s, int64_t{2}, n);
    } else {
      return false;
    }
  }
}

/// Tail-recursively accumulates string tokens separated by single spaces in reverse order.
[[nodiscard]] std::string xa_air_join_sp_loop(XaAirStrList xs, XaAirStrList acc) {
  if (al_list_empty(xs)) {
    return xa_join_rev(acc);
  } else {
    const auto nxt = al_tail(xs);
    if (al_list_empty(nxt)) {
      return xa_join_rev(al_cons(al_head(xs), acc));
    } else {
      return xa_air_join_sp_loop(nxt, al_cons(" ", al_cons(al_head(xs), acc)));
    }
  }
}

/// Joins a list of string tokens with single spaces for canonical AIR rendering.
[[nodiscard]] std::string xa_air_join_sp(XaAirStrList xs) {
  if (al_list_empty(xs)) {
    return "";
  } else {
    return xa_air_join_sp_loop(xs, {});
  }
}

/// Module: (list 'air-mod name data funcs attrs)
[[nodiscard]] AlVal xa_air_mk_mod(auto name, auto data, auto funcs, auto attrs) {
  return al_list(al_sym("air-mod"), name, data, funcs, attrs);
}

/// Extracts the module name string from an air-mod record.
[[nodiscard]] AlVal xa_air_mod_name(auto m) {
  return al_nth(int64_t{1}, m);
}

/// Extracts the list of static data definitions from an air-mod record.
[[nodiscard]] AlVal xa_air_mod_data(auto m) {
  return al_nth(int64_t{2}, m);
}

/// Extracts the list of air-fn function records from an air-mod record.
[[nodiscard]] AlVal xa_air_mod_funcs(auto m) {
  return al_nth(int64_t{3}, m);
}

/// Extracts the module-level attribute list from an air-mod record.
[[nodiscard]] AlVal xa_air_mod_attrs(auto m) {
  return al_nth(int64_t{3}, al_if(al_is_pair(m), [&]() { return al_tail(m); }, [&]() { return nullptr; }));
}

/// Function: (list 'air-fn name params rets effects caps blocks valtbl valord blkidx attrs)
[[nodiscard]] AlVal xa_air_mk_fn(auto name, auto params, auto rets, auto effects, auto caps, auto blocks, auto valtbl, auto valord, auto blkidx, auto attrs) {
  return al_list(
    al_sym("air-fn"),
    name,
    params,
    rets,
    effects,
    caps,
    blocks,
    valtbl,
    valord,
    blkidx,
    attrs
  );
}

/// Extracts the function symbol name from an air-fn record.
[[nodiscard]] AlVal xa_air_fn_name(auto f) {
  return al_nth(int64_t{1}, f);
}

/// Extracts the parameter specification list from an air-fn record.
[[nodiscard]] AlVal xa_air_fn_params(auto f) {
  return al_nth(int64_t{2}, f);
}

/// Extracts the declared return type list from an air-fn record.
[[nodiscard]] AlVal xa_air_fn_rets(auto f) {
  return al_nth(int64_t{3}, f);
}

/// Extracts the declared effect bitmask from an air-fn record.
[[nodiscard]] AlVal xa_air_fn_effects(auto f) {
  return al_nth(int64_t{3}, al_if(al_is_pair(f), [&]() { return al_tail(f); }, [&]() { return nullptr; }));
}

/// Extracts the declared capability bitmask from an air-fn record.
[[nodiscard]] AlVal xa_air_fn_caps(auto f) {
  const auto t1 = al_if(al_is_pair(f), [&]() { return al_tail(f); }, [&]() { return nullptr; });
  const auto t2 = al_if(al_is_pair(t1), [&]() { return al_tail(t1); }, [&]() { return nullptr; });
  return al_nth(int64_t{3}, t2);
}

/// Extracts the ordered list of air-blk basic blocks from an air-fn record.
[[nodiscard]] AlVal xa_air_fn_blocks(auto f) {
  const auto t1 = al_if(al_is_pair(f), [&]() { return al_tail(f); }, [&]() { return nullptr; });
  const auto t2 = al_if(al_is_pair(t1), [&]() { return al_tail(t1); }, [&]() { return nullptr; });
  const auto t3 = al_if(al_is_pair(t2), [&]() { return al_tail(t2); }, [&]() { return nullptr; });
  return al_nth(int64_t{3}, t3);
}

/// Extracts the SSA value table mapping names to type and definition metadata.
[[nodiscard]] AlVal xa_air_fn_valtbl(auto f) {
  const auto t1 = al_if(al_is_pair(f), [&]() { return al_tail(f); }, [&]() { return nullptr; });
  const auto t2 = al_if(al_is_pair(t1), [&]() { return al_tail(t1); }, [&]() { return nullptr; });
  const auto t3 = al_if(al_is_pair(t2), [&]() { return al_tail(t2); }, [&]() { return nullptr; });
  const auto t4 = al_if(al_is_pair(t3), [&]() { return al_tail(t3); }, [&]() { return nullptr; });
  return al_nth(int64_t{3}, t4);
}

/// Extracts the canonical definition-order list of SSA value names in a function.
[[nodiscard]] AlVal xa_air_fn_valord(auto f) {
  const auto t1 = al_if(al_is_pair(f), [&]() { return al_tail(f); }, [&]() { return nullptr; });
  const auto t2 = al_if(al_is_pair(t1), [&]() { return al_tail(t1); }, [&]() { return nullptr; });
  const auto t3 = al_if(al_is_pair(t2), [&]() { return al_tail(t2); }, [&]() { return nullptr; });
  const auto t4 = al_if(al_is_pair(t3), [&]() { return al_tail(t3); }, [&]() { return nullptr; });
  const auto t5 = al_if(al_is_pair(t4), [&]() { return al_tail(t4); }, [&]() { return nullptr; });
  return al_nth(int64_t{3}, t5);
}

/// Extracts the block-name-to-index map used for fast CFG target lookups.
[[nodiscard]] AlVal xa_air_fn_blkidx(auto f) {
  const auto t1 = al_if(al_is_pair(f), [&]() { return al_tail(f); }, [&]() { return nullptr; });
  const auto t2 = al_if(al_is_pair(t1), [&]() { return al_tail(t1); }, [&]() { return nullptr; });
  const auto t3 = al_if(al_is_pair(t2), [&]() { return al_tail(t2); }, [&]() { return nullptr; });
  const auto t4 = al_if(al_is_pair(t3), [&]() { return al_tail(t3); }, [&]() { return nullptr; });
  const auto t5 = al_if(al_is_pair(t4), [&]() { return al_tail(t4); }, [&]() { return nullptr; });
  const auto t6 = al_if(al_is_pair(t5), [&]() { return al_tail(t5); }, [&]() { return nullptr; });
  return al_nth(int64_t{3}, t6);
}

/// Extracts the function-level attribute list from an air-fn record.
[[nodiscard]] AlVal xa_air_fn_attrs(auto f) {
  const auto t1 = al_if(al_is_pair(f), [&]() { return al_tail(f); }, [&]() { return nullptr; });
  const auto t2 = al_if(al_is_pair(t1), [&]() { return al_tail(t1); }, [&]() { return nullptr; });
  const auto t3 = al_if(al_is_pair(t2), [&]() { return al_tail(t2); }, [&]() { return nullptr; });
  const auto t4 = al_if(al_is_pair(t3), [&]() { return al_tail(t3); }, [&]() { return nullptr; });
  const auto t5 = al_if(al_is_pair(t4), [&]() { return al_tail(t4); }, [&]() { return nullptr; });
  const auto t6 = al_if(al_is_pair(t5), [&]() { return al_tail(t5); }, [&]() { return nullptr; });
  const auto t7 = al_if(al_is_pair(t6), [&]() { return al_tail(t6); }, [&]() { return nullptr; });
  return al_nth(int64_t{3}, t7);
}

/// Block: `#('air-blk id name params insts term attrs)`, flat 7-slot vector (1 GC object vs 7 cons cells, O(1) reads).
[[nodiscard]] AlVal xa_air_mk_blk(auto id, auto name, auto params, auto insts, auto term, auto attrs) {
  return std::vector<AlVal>{al_sym("air-blk"), id, name, params, insts, term, attrs};
}

/// Extracts the numeric block index from an air-blk record.
[[nodiscard]] AlVal xa_air_blk_id(auto b) {
  if (al_is_vec(b)) {
    return al_at_c<1>(b);
  } else {
    return al_nth(int64_t{1}, b);
  }
}

/// Extracts the label string from an air-blk record.
[[nodiscard]] AlVal xa_air_blk_name(auto b) {
  if (al_is_vec(b)) {
    return al_at_c<2>(b);
  } else {
    return al_nth(int64_t{2}, b);
  }
}

/// Extracts the block-argument (SSA phi) parameter list from an air-blk record.
[[nodiscard]] AlVal xa_air_blk_params(auto b) {
  if (al_is_vec(b)) {
    return al_at_c<3>(b);
  } else {
    return al_nth(int64_t{3}, b);
  }
}

/// Extracts the sequential air-inst instruction vector from an air-blk record.
[[nodiscard]] AlVal xa_air_blk_insts(auto b) {
  if (al_is_vec(b)) {
    return al_at_c<4>(b);
  } else {
    return al_nth(int64_t{3}, al_if(al_is_pair(b), [&]() { return al_tail(b); }, [&]() { return nullptr; }));
  }
}

/// Extracts the terminating air-term record that ends a basic block.
[[nodiscard]] AlVal xa_air_blk_term(auto b) {
  if (al_is_vec(b)) {
    return al_at_c<5>(b);
  } else {
    const auto t1 = al_if(al_is_pair(b), [&]() { return al_tail(b); }, [&]() { return nullptr; });
    const auto t2 = al_if(al_is_pair(t1), [&]() { return al_tail(t1); }, [&]() { return nullptr; });
    return al_nth(int64_t{3}, t2);
  }
}

/// Extracts the block-level attribute list from an air-blk record.
[[nodiscard]] AlVal xa_air_blk_attrs(auto b) {
  if (al_is_vec(b)) {
    return al_at_c<6>(b);
  } else {
    const auto t1 = al_if(al_is_pair(b), [&]() { return al_tail(b); }, [&]() { return nullptr; });
    const auto t2 = al_if(al_is_pair(t1), [&]() { return al_tail(t1); }, [&]() { return nullptr; });
    const auto t3 = al_if(al_is_pair(t2), [&]() { return al_tail(t2); }, [&]() { return nullptr; });
    return al_nth(int64_t{3}, t3);
  }
}

/// Inst: `#('air-inst dsts op args facts src attrs)`, flat 7-slot vector (1 GC object vs 4-7 cons cells, O(1) reads).
[[nodiscard]] AlVal xa_air_mk_inst(auto dsts, auto op, auto args, auto facts, auto src, auto attrs) {
  return std::vector<AlVal>{al_sym("air-inst"), dsts, op, args, facts, src, attrs};
}

/// Extracts the list of (name type) SSA destinations defined by an instruction.
[[nodiscard]] AlVal xa_air_inst_dsts(auto ins) {
  if (al_is_vec(ins)) {
    return al_at_c<1>(ins);
  } else {
    return al_nth(int64_t{1}, ins);
  }
}

/// Extracts the operation mnemonic string from an air-inst record.
[[nodiscard]] AlVal xa_air_inst_op(auto ins) {
  if (al_is_vec(ins)) {
    return al_at_c<2>(ins);
  } else {
    return al_nth(int64_t{2}, ins);
  }
}

/// Extracts the parsed operand list from an air-inst record.
[[nodiscard]] AlVal xa_air_inst_args(auto ins) {
  if (al_is_vec(ins)) {
    return al_at_c<3>(ins);
  } else {
    return al_nth(int64_t{3}, ins);
  }
}

/// Extracts the refinement facts attached to an instruction's result.
[[nodiscard]] AlVal xa_air_inst_facts(auto ins) {
  if (al_is_vec(ins)) {
    return al_at_c<4>(ins);
  } else {
    return al_nth(int64_t{3}, al_if(al_is_pair(ins), [&]() { return al_tail(ins); }, [&]() { return nullptr; }));
  }
}

/// Extracts the optional source-location span tag from an air-inst record.
[[nodiscard]] AlVal xa_air_inst_src(auto ins) {
  if (al_is_vec(ins)) {
    return al_at_c<5>(ins);
  } else {
    const auto t1 = al_if(al_is_pair(ins), [&]() { return al_tail(ins); }, [&]() { return nullptr; });
    const auto t2 = al_if(al_is_pair(t1), [&]() { return al_tail(t1); }, [&]() { return nullptr; });
    return al_nth(int64_t{3}, t2);
  }
}

/// Extracts the trailing (key value) attribute alist from an air-inst record.
[[nodiscard]] AlVal xa_air_inst_attrs(auto ins) {
  if (al_is_vec(ins)) {
    return al_at_c<6>(ins);
  } else {
    const auto t1 = al_if(al_is_pair(ins), [&]() { return al_tail(ins); }, [&]() { return nullptr; });
    const auto t2 = al_if(al_is_pair(t1), [&]() { return al_tail(t1); }, [&]() { return nullptr; });
    const auto t3 = al_if(al_is_pair(t2), [&]() { return al_tail(t2); }, [&]() { return nullptr; });
    return al_nth(int64_t{3}, t3);
  }
}

/// Term: `#('air-term op args src attrs)`, flat 5-slot vector (1 GC object vs 3-5 cons cells, O(1) reads).
[[nodiscard]] AlVal xa_air_mk_term(auto op, auto args, auto src, auto attrs) {
  return std::vector<AlVal>{al_sym("air-term"), op, args, src, attrs};
}

/// Extracts the terminator mnemonic string from an air-term record.
[[nodiscard]] AlVal xa_air_term_op(auto tm) {
  if (al_is_vec(tm)) {
    return al_at_c<1>(tm);
  } else {
    return al_nth(int64_t{1}, tm);
  }
}

/// Extracts the parsed operand and branch-target list from an air-term record.
[[nodiscard]] AlVal xa_air_term_args(auto tm) {
  if (al_is_vec(tm)) {
    return al_at_c<2>(tm);
  } else {
    return al_nth(int64_t{2}, tm);
  }
}

/// Extracts the optional source-location span tag from an air-term record.
[[nodiscard]] AlVal xa_air_term_src(auto tm) {
  if (al_is_vec(tm)) {
    return al_at_c<3>(tm);
  } else {
    return al_nth(int64_t{3}, tm);
  }
}

/// Extracts the trailing (key value) attribute alist from an air-term record.
[[nodiscard]] AlVal xa_air_term_attrs(auto tm) {
  if (al_is_vec(tm)) {
    return al_at_c<4>(tm);
  } else {
    return al_nth(int64_t{3}, al_if(al_is_pair(tm), [&]() { return al_tail(tm); }, [&]() { return nullptr; }));
  }
}

/// Maximum object byte size (32 KiB) eligible for young-generation nursery allocation.
[[nodiscard]] int64_t xa_air_young_max() {
  return int64_t{32768};
}

/// Maps each AIR scalar type name to its byte width (0 for b1, -1 if unknown).
[[nodiscard]] int64_t xa_air_scalar_type_bytes(std::string ty) {
  if (al_equal(ty, "val")) {
    return int64_t{8};
  } else if (al_equal(ty, "i64")) {
    return int64_t{8};
  } else if (al_equal(ty, "f64")) {
    return int64_t{8};
  } else if (al_equal(ty, "ptr")) {
    return int64_t{8};
  } else if (al_equal(ty, "i32")) {
    return int64_t{4};
  } else if (al_equal(ty, "f32")) {
    return int64_t{4};
  } else if (al_equal(ty, "i16")) {
    return int64_t{2};
  } else if (al_equal(ty, "i8")) {
    return int64_t{1};
  } else if (al_equal(ty, "b1")) {
    return int64_t{0};
  } else {
    return int64_t{-1};
  }
}

/// Tests whether a scalar type is a valid SIMD vector lane element (i8..i64, f32, f64).
[[nodiscard]] bool xa_air_vec_elem_type_p(std::string ty) {
  return (al_equal(ty, "i64") ||
    al_equal(ty, "i32") ||
    al_equal(ty, "i16") ||
    al_equal(ty, "i8") ||
    al_equal(ty, "f64") ||
    al_equal(ty, "f32"));
}

/// Validates that an AIR type is a known scalar or a (vec elem lanes) with 1..65536 lanes.
[[nodiscard]] bool xa_air_type_valid_p(auto ty) {
  if (al_is_str(ty)) {
    return (xa_air_scalar_type_bytes(al_narrow<std::string>(ty)) >= int64_t{0});
  } else if (al_is_pair(ty) &&
    al_equal(al_head(ty), al_sym("vec")) &&
    al_is_pair(al_tail(ty)) &&
    al_is_pair(al_tail(al_tail(ty))) &&
    al_is_null(al_tail(al_tail(al_tail(ty))))) {
    const auto elem = al_nth(int64_t{1}, ty);
    const auto lanes = al_nth(int64_t{2}, ty);
    return (al_is_str(elem) &&
      xa_air_vec_elem_type_p(elem) &&
      al_is_int(lanes) &&
      (lanes >= int64_t{1}) &&
      (lanes <= int64_t{65536}));
  } else {
    return false;
  }
}

/// Checks structural equality between two normalized AIR scalar or vector types.
[[nodiscard]] bool xa_air_type_eq_p(auto t1, auto t2) {
  if (al_is_str(t1) && al_is_str(t2)) {
    return al_equal(t1, t2);
  } else if (al_is_pair(t1) &&
    al_is_pair(t2) &&
    al_equal(al_head(t1), al_sym("vec")) &&
    al_equal(al_head(t2), al_sym("vec"))) {
    return (al_equal(al_nth(int64_t{1}, t1), al_nth(int64_t{1}, t2)) &&
      al_equal(al_nth(int64_t{2}, t1), al_nth(int64_t{2}, t2)));
  } else {
    return false;
  }
}

/// Computes the total storage size in bytes for a scalar or SIMD vector AIR type.
[[nodiscard]] int64_t xa_air_type_bytes(auto ty) {
  if (al_is_str(ty)) {
    const auto b = xa_air_scalar_type_bytes(al_narrow<std::string>(ty));
    if (b >= int64_t{0}) {
      return b;
    } else {
      return int64_t{0};
    }
  } else if (al_is_pair(ty) &&
    al_equal(al_head(ty), al_sym("vec")) &&
    al_is_pair(al_tail(ty)) &&
    al_is_pair(al_tail(al_tail(ty))) &&
    al_is_null(al_tail(al_tail(al_tail(ty))))) {
    const auto eb = al_if(al_is_str(al_nth(int64_t{1}, ty)), [&]() { return xa_air_scalar_type_bytes(al_nth(int64_t{1}, ty)); }, [&]() { return int64_t{-1}; });
    const auto lanes = al_nth(int64_t{2}, ty);
    if ((eb > int64_t{0}) &&
      al_is_int(lanes) &&
      (lanes >= int64_t{1}) &&
      (lanes <= int64_t{65536})) {
      return (eb * lanes);
    } else {
      return int64_t{0};
    }
  } else {
    return int64_t{0};
  }
}

/// Maps a canonical AIR effect name (read..noreturn) to its single-bit mask value.
[[nodiscard]] int64_t xa_air_eff_bit(std::string name) {
  if (al_equal(name, "read")) {
    return int64_t{1};
  } else if (al_equal(name, "write")) {
    return int64_t{2};
  } else if (al_equal(name, "alloc")) {
    return int64_t{4};
  } else if (al_equal(name, "move")) {
    return int64_t{8};
  } else if (al_equal(name, "hp")) {
    return int64_t{16};
  } else if (al_equal(name, "trap")) {
    return int64_t{32};
  } else if (al_equal(name, "div")) {
    return int64_t{64};
  } else if (al_equal(name, "sync")) {
    return int64_t{128};
  } else if (al_equal(name, "noreturn")) {
    return int64_t{256};
  } else {
    return int64_t{0};
  }
}

/// Decodes a 9-bit effect bitmask into its canonical ordered list of effect names.
[[nodiscard]] XaAirStrList xa_air_eff_names(auto mask) {
  if ((!al_is_int(mask)) || (mask < int64_t{0}) || (mask > int64_t{511})) {
    return {};
  } else {
    const auto e8 = al_if((!(al_equal((mask & int64_t{256}), int64_t{0}))), [&]() { return al_list("noreturn"); }, [&]() { return nullptr; });
    const auto e7 = al_if((!(al_equal((mask & int64_t{128}), int64_t{0}))), [&]() { return al_cons("sync", e8); }, [&]() { return e8; });
    const auto e6 = al_if((!(al_equal((mask & int64_t{64}), int64_t{0}))), [&]() { return al_cons("div", e7); }, [&]() { return e7; });
    const auto e5 = al_if((!(al_equal((mask & int64_t{32}), int64_t{0}))), [&]() { return al_cons("trap", e6); }, [&]() { return e6; });
    const auto e4 = al_if((!(al_equal((mask & int64_t{16}), int64_t{0}))), [&]() { return al_cons("hp", e5); }, [&]() { return e5; });
    const auto e3 = al_if((!(al_equal((mask & int64_t{8}), int64_t{0}))), [&]() { return al_cons("move", e4); }, [&]() { return e4; });
    const auto e2 = al_if((!(al_equal((mask & int64_t{4}), int64_t{0}))), [&]() { return al_cons("alloc", e3); }, [&]() { return e3; });
    const auto e1 = al_if((!(al_equal((mask & int64_t{2}), int64_t{0}))), [&]() { return al_cons("write", e2); }, [&]() { return e2; });
    if (!(al_equal((mask & int64_t{1}), int64_t{0}))) {
      return al_cons("read", e1);
    } else {
      return e1;
    }
  }
}

/// Maps a capability name (io, fs-ro, fs-rw, fs, net, ..., ffi) to its bitmask value.
[[nodiscard]] int64_t xa_air_cap_bit(std::string name) {
  if (al_equal(name, "io")) {
    return int64_t{1};
  } else if (al_equal(name, "fs-ro")) {
    return int64_t{2};
  } else if (al_equal(name, "fs-rw")) {
    return int64_t{4};
  } else if (al_equal(name, "fs")) {
    return int64_t{6};
  } else if (al_equal(name, "net")) {
    return int64_t{8};
  } else if (al_equal(name, "exec")) {
    return int64_t{16};
  } else if (al_equal(name, "actors")) {
    return int64_t{32};
  } else if (al_equal(name, "jit")) {
    return int64_t{64};
  } else if (al_equal(name, "try")) {
    return int64_t{128};
  } else if (al_equal(name, "dyn")) {
    return int64_t{256};
  } else if (al_equal(name, "ffi")) {
    return int64_t{512};
  } else if (al_equal(name, "io+ffi")) {
    return int64_t{513};
  } else if (al_equal(name, "io+fs-ro")) {
    return int64_t{3};
  } else if (al_equal(name, "io+fs-rw")) {
    return int64_t{5};
  } else {
    return int64_t{0};
  }
}

/// Decodes a 10-bit capability bitmask (0..1023) into its canonical ordered list of capability names.
[[nodiscard]] XaAirStrList xa_air_cap_names(auto mask) {
  if ((!al_is_int(mask)) || (mask < int64_t{0}) || (mask > int64_t{1023})) {
    return {};
  } else {
    const auto c9 = al_if((!(al_equal((mask & int64_t{512}), int64_t{0}))), [&]() { return al_list("ffi"); }, [&]() { return nullptr; });
    const auto c8 = al_if((!(al_equal((mask & int64_t{256}), int64_t{0}))), [&]() { return al_cons("dyn", c9); }, [&]() { return c9; });
    const auto c7 = al_if((!(al_equal((mask & int64_t{128}), int64_t{0}))), [&]() { return al_cons("try", c8); }, [&]() { return c8; });
    const auto c6 = al_if((!(al_equal((mask & int64_t{64}), int64_t{0}))), [&]() { return al_cons("jit", c7); }, [&]() { return c7; });
    const auto c5 = al_if((!(al_equal((mask & int64_t{32}), int64_t{0}))), [&]() { return al_cons("actors", c6); }, [&]() { return c6; });
    const auto c4 = al_if((!(al_equal((mask & int64_t{16}), int64_t{0}))), [&]() { return al_cons("exec", c5); }, [&]() { return c5; });
    const auto c3 = al_if((!(al_equal((mask & int64_t{8}), int64_t{0}))), [&]() { return al_cons("net", c4); }, [&]() { return c4; });
    const auto c2 = al_if((!(al_equal((mask & int64_t{4}), int64_t{0}))), [&]() { return al_cons("fs-rw", c3); }, [&]() { return c3; });
    const auto c1 = al_if((!(al_equal((mask & int64_t{2}), int64_t{0}))), [&]() { return al_cons("fs-ro", c2); }, [&]() { return c2; });
    if (!(al_equal((mask & int64_t{1}), int64_t{0}))) {
      return al_cons("io", c1);
    } else {
      return c1;
    }
  }
}

/// Checks whether required capabilities are permitted, treating fs-rw as implying fs-ro.
[[nodiscard]] bool xa_air_cap_allowed_p(auto req, auto allowed) {
  if ((!al_is_int(req)) ||
    (!al_is_int(allowed)) ||
    (req < int64_t{0}) ||
    (req > int64_t{1023}) ||
    (allowed < int64_t{0}) ||
    (allowed > int64_t{1023})) {
    return false;
  } else {
    const auto eff = al_if((!(al_equal((allowed & int64_t{4}), int64_t{0}))), [&]() { return (allowed | int64_t{2}); }, [&]() { return allowed; });
    return al_equal((req & eff), req);
  }
}

/// Named target capability-deny bitmasks derived directly from canonical capability bits (io=1..ffi=512).
[[nodiscard]] AlInt xa_tgt_cap_deny_ios() {
  return (xa_air_cap_bit("exec") | xa_air_cap_bit("jit"));
}

/// Return the Windows x64 denied capability bitmask (!jit until W^X JIT support is added).
[[nodiscard]] AlInt xa_tgt_cap_deny_win64() {
  return xa_air_cap_bit("jit");
}

/// Return the Android NDK denied capability bitmask (!exec | !jit): app sandboxes forbid exec and W^X JIT pages, while
/// actors run on Bionic pthreads (stock OS-thread actors and the --acr epoll green-actor runtime).
[[nodiscard]] AlInt xa_tgt_cap_deny_android() {
  return (xa_air_cap_bit("exec") | xa_air_cap_bit("jit"));
}

/// Reject capabilities without a runtime implementation on browser wasm32.
[[nodiscard]] AlInt xa_tgt_cap_deny_wasm_unknown() {
  return (xa_air_cap_bit("try") | (xa_air_cap_bit("fs-ro") | (xa_air_cap_bit("fs-rw") | (xa_air_cap_bit("net") | (xa_air_cap_bit("exec") | (xa_air_cap_bit("actors") | xa_air_cap_bit("jit")))))));
}

/// WASI implements stdio and clocks but not filesystem access or xa-try, so use the same deny mask.
[[nodiscard]] AlInt xa_tgt_cap_deny_wasm_wasi() {
  return xa_tgt_cap_deny_wasm_unknown();
}

/// Return the freestanding denied capability bitmask covering all 10 canonical capability bits (io=1..ffi=512).
[[nodiscard]] AlInt xa_tgt_cap_deny_freestanding() {
  return int64_t{1023};
}

/// Lookup canonical target descriptor (name isa os obj-fmt sym-pfx macho-plat caps-deny impl-chain) or nil.
[[nodiscard]] AlVal xa_tgt_lookup(auto raw_name) {
  if (!al_is_str(raw_name)) {
    return nullptr;
  } else {
    const auto s = al_string_downcase(raw_name);
    if (al_equal(s, "x86-64-linux") || al_equal(s, "x86_64-linux") || al_equal(s, "x86-64")) {
      return al_list(
        "x86-64-linux",
        "x86-64",
        "linux",
        "elf64",
        "",
        int64_t{0},
        int64_t{0},
        al_list("x86-64-linux", "linux-glibc", "linux", "linux-kernel", "x86-64", "portable")
      );
    } else if (al_equal(s, "aarch64-linux") || al_equal(s, "arm64-linux") || al_equal(s, "aarch64")) {
      return al_list(
        "aarch64-linux",
        "aarch64",
        "linux",
        "elf64",
        "",
        int64_t{0},
        int64_t{0},
        al_list("aarch64-linux", "linux-glibc", "linux", "linux-kernel", "aarch64", "portable")
      );
    } else if (al_equal(s, "aarch64-apple-darwin") ||
      al_equal(s, "arm64-apple-darwin") ||
      al_equal(s, "arm64-macos") ||
      al_equal(s, "aarch64-darwin")) {
      return al_list(
        "aarch64-apple-darwin",
        "aarch64",
        "darwin",
        "macho64",
        "_",
        int64_t{1},
        int64_t{0},
        al_list("aarch64-apple-darwin", "darwin", "apple", "aarch64", "portable")
      );
    } else if (al_equal(s, "aarch64-apple-ios") || al_equal(s, "arm64-ios")) {
      return al_list(
        "aarch64-apple-ios",
        "aarch64",
        "ios",
        "macho64",
        "_",
        int64_t{2},
        xa_tgt_cap_deny_ios(),
        al_list("aarch64-apple-ios", "ios", "apple", "aarch64", "portable")
      );
    } else if (al_equal(s, "aarch64-apple-ios-sim") || al_equal(s, "arm64-ios-sim")) {
      return al_list(
        "aarch64-apple-ios-sim",
        "aarch64",
        "ios-sim",
        "macho64",
        "_",
        int64_t{7},
        xa_tgt_cap_deny_ios(),
        al_list("aarch64-apple-ios-sim", "ios-sim", "ios", "apple", "aarch64", "portable")
      );
    } else if (al_equal(s, "aarch64-linux-android") ||
      al_equal(s, "aarch64-android") ||
      al_equal(s, "arm64-android") ||
      al_equal(s, "android-arm64")) {
      return al_list(
        "aarch64-linux-android",
        "aarch64",
        "android",
        "elf64",
        "",
        int64_t{0},
        xa_tgt_cap_deny_android(),
        al_list("aarch64-linux-android", "android", "linux-kernel", "aarch64", "portable")
      );
    } else if (al_equal(s, "x86-64-linux-android") ||
      al_equal(s, "x86_64-linux-android") ||
      al_equal(s, "android-x64")) {
      return al_list(
        "x86-64-linux-android",
        "x86-64",
        "android",
        "elf64",
        "",
        int64_t{0},
        xa_tgt_cap_deny_android(),
        al_list("x86-64-linux-android", "android", "linux-kernel", "x86-64", "portable")
      );
    } else if (al_equal(s, "x86-64-pc-windows-msvc") ||
      al_equal(s, "x86_64-pc-windows-msvc") ||
      al_equal(s, "x86-64-windows") ||
      al_equal(s, "win64")) {
      return al_list(
        "x86-64-pc-windows-msvc",
        "x86-64",
        "windows",
        "coff64",
        "",
        int64_t{0},
        xa_tgt_cap_deny_win64(),
        al_list("x86-64-pc-windows-msvc", "windows", "x86-64", "portable")
      );
    } else if (al_equal(s, "wasm32-unknown-unknown") ||
      al_equal(s, "wasm32") ||
      al_equal(s, "wasm32-web")) {
      return al_list(
        "wasm32-unknown-unknown",
        "wasm32",
        "wasm",
        "wasm32",
        "",
        int64_t{0},
        xa_tgt_cap_deny_wasm_unknown(),
        al_list("wasm32-unknown-unknown", "wasm32", "portable")
      );
    } else if (al_equal(s, "wasm32-wasi") || al_equal(s, "wasm32-wasip1")) {
      return al_list(
        "wasm32-wasi",
        "wasm32",
        "wasi",
        "wasm32",
        "",
        int64_t{0},
        xa_tgt_cap_deny_wasm_wasi(),
        al_list("wasm32-wasi", "wasi", "wasm32", "portable")
      );
    } else if (al_equal(s, "x86-64-none") ||
      al_equal(s, "x86_64-none") ||
      al_equal(s, "x86_64-unknown-none") ||
      al_equal(s, "x86-64-unknown-none") ||
      al_equal(s, "x86_64-none-elf")) {
      return al_list(
        "x86-64-none",
        "x86-64",
        "none",
        "elf64",
        "",
        int64_t{0},
        xa_tgt_cap_deny_freestanding(),
        al_list("x86-64-none", "freestanding", "x86-64", "portable")
      );
    } else if (al_equal(s, "aarch64-none") ||
      al_equal(s, "arm64-none") ||
      al_equal(s, "aarch64-unknown-none") ||
      al_equal(s, "aarch64-none-elf")) {
      return al_list(
        "aarch64-none",
        "aarch64",
        "none",
        "elf64",
        "",
        int64_t{0},
        xa_tgt_cap_deny_freestanding(),
        al_list("aarch64-none", "freestanding", "aarch64", "portable")
      );
    } else {
      return nullptr;
    }
  }
}

/// Return the canonical triple name string of a target descriptor.
[[nodiscard]] AlVal xa_tgt_name(auto td) {
  return al_nth(int64_t{0}, td);
}

/// Return the ISA string ("x86-64", "aarch64", or "wasm32") of a target descriptor.
[[nodiscard]] AlVal xa_tgt_isa(auto td) {
  return al_nth(int64_t{1}, td);
}

/// Return the OS string ("linux", "darwin", "ios", "ios-sim", "android", "windows", "wasm", or "wasi").
[[nodiscard]] AlVal xa_tgt_os(auto td) {
  return al_nth(int64_t{2}, td);
}

/// Return the object format string ("elf64", "macho64", "coff64", or "wasm32") of a target descriptor.
[[nodiscard]] AlVal xa_tgt_obj_fmt(auto td) {
  return al_nth(int64_t{3}, td);
}

/// Return the C symbol prefix string ("" on Linux/Android/Win64/Wasm32, "_" on Apple).
[[nodiscard]] AlVal xa_tgt_sym_pfx(auto td) {
  return al_nth(int64_t{4}, td);
}

/// Return the bitmask of capabilities denied at compile time on this target.
[[nodiscard]] AlVal xa_tgt_caps_deny(auto td) {
  return al_nth(int64_t{6}, td);
}

/// Return the ordered (impl ...) fallback key chain for this target descriptor.
[[nodiscard]] AlVal xa_tgt_impl_chain(auto td) {
  return al_nth(int64_t{7}, td);
}

/// Return true when target descriptor represents any Apple OS (macOS, iOS, or iOS Simulator).
[[nodiscard]] AlVal xa_tgt_apple_p(auto td) {
  return al_equal(al_nth(int64_t{3}, td), "macho64");
}

/// Return true when target descriptor represents macOS (aarch64-apple-darwin).
[[nodiscard]] AlVal xa_tgt_darwin_p(auto td) {
  return al_equal(al_nth(int64_t{2}, td), "darwin");
}

/// Return true when target descriptor represents iOS device or iOS Simulator.
[[nodiscard]] AlVal xa_tgt_ios_p(auto td) {
  return (al_equal(al_nth(int64_t{2}, td), "ios") || al_equal(al_nth(int64_t{2}, td), "ios-sim"));
}

/// Return true when target descriptor represents pure GNU/static Linux (x86-64 or AArch64).
[[nodiscard]] AlVal xa_tgt_linux_p(auto td) {
  return al_equal(al_nth(int64_t{2}, td), "linux");
}

/// Return true when target descriptor represents Android NDK (aarch64 or x86-64).
[[nodiscard]] AlVal xa_tgt_android_p(auto td) {
  return al_equal(al_nth(int64_t{2}, td), "android");
}

/// Return true when target descriptor uses the Linux kernel ABI (Linux or Android).
[[nodiscard]] AlVal xa_tgt_linux_kernel_p(auto td) {
  return al_or(xa_tgt_linux_p(td), [&]() -> AlVal { return xa_tgt_android_p(td); });
}

/// Return true when target descriptor represents Windows x64.
[[nodiscard]] AlVal xa_tgt_windows_p(auto td) {
  return al_equal(al_nth(int64_t{2}, td), "windows");
}

/// Return true when target descriptor uses the Windows x64 ABI.
[[nodiscard]] AlVal xa_tgt_win64_abi_p(auto td) {
  return al_and(xa_tgt_x64_p(td), [&]() -> AlVal { return xa_tgt_windows_p(td); });
}

/// Return true when target impl-chain list contains tag string.
[[nodiscard]] AlVal xa_tgt_impl_has_p(auto xs, auto tag) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(al_head(xs), tag)) {
    return true;
  } else {
    return xa_tgt_impl_has_p(al_tail(xs), tag);
  }
}

/// Return true when x86-64 target pins r15 as TC instead of gs: (Win64, Android x64, or Linux --lib-tc=r15).
[[nodiscard]] AlVal xa_tgt_tc_r15_p(auto td) {
  return al_or(
    xa_tgt_win64_abi_p(td),
    [&]() -> AlVal {
      return al_and(
        xa_tgt_x64_p(td),
        [&]() -> AlVal {
          return al_or(
            xa_tgt_android_p(td),
            [&]() -> AlVal {
              return xa_tgt_impl_has_p(al_nth(int64_t{7}, td), "tc-r15");
            }
          );
        }
      );
    }
  );
}

/// Return true when target descriptor uses the WebAssembly 32-bit ISA.
[[nodiscard]] AlVal xa_tgt_wasm_p(auto td) {
  return al_equal(al_nth(int64_t{1}, td), "wasm32");
}

/// Return true when target descriptor represents WASI Preview 1 (wasm32-wasi).
[[nodiscard]] AlVal xa_tgt_wasi_p(auto td) {
  return al_equal(al_nth(int64_t{2}, td), "wasi");
}

/// Return true when target descriptor emits PE/COFF x86-64 relocatable objects.
[[nodiscard]] AlVal xa_tgt_coff_p(auto td) {
  return al_equal(al_nth(int64_t{3}, td), "coff64");
}

/// Return true when target descriptor uses the x86-64 ISA.
[[nodiscard]] AlVal xa_tgt_x64_p(auto td) {
  return al_equal(al_nth(int64_t{1}, td), "x86-64");
}

/// Return true when target descriptor uses the AArch64 ISA.
[[nodiscard]] AlVal xa_tgt_a64_p(auto td) {
  return al_equal(al_nth(int64_t{1}, td), "aarch64");
}

/// Return true when target descriptor represents a freestanding bare-metal target (os = "none").
[[nodiscard]] AlVal xa_tgt_freestanding_p(auto td) {
  return al_equal(al_nth(int64_t{2}, td), "none");
}

/// Validates that a trap reason name belongs to the fixed set of AIR runtime traps.
[[nodiscard]] bool xa_air_trap_valid_p(std::string name) {
  return (al_equal(name, "type") ||
    al_equal(name, "pair") ||
    al_equal(name, "int") ||
    al_equal(name, "i64") ||
    al_equal(name, "bounds") ||
    al_equal(name, "div0") ||
    al_equal(name, "arity") ||
    al_equal(name, "overflow") ||
    al_equal(name, "cap") ||
    al_equal(name, "stack") ||
    al_equal(name, "fuel") ||
    al_equal(name, "oom") ||
    al_equal(name, "user"));
}

/// Recognizes explicit hardware I/O orderings, which are valid only on l.fence.
[[nodiscard]] bool xa_air_io_ord_p(auto name) {
  return (al_equal(name, "io-acq") || al_equal(name, "io-rel") || al_equal(name, "io-seq"));
}

/// Recognizes the shared AIR ordering vocabulary; the verifier enforces per-op legality.
[[nodiscard]] bool xa_air_ord_valid_p(auto name) {
  return (al_equal(name, "rlx") ||
    al_equal(name, "acq") ||
    al_equal(name, "rel") ||
    al_equal(name, "acqrel") ||
    al_equal(name, "sc") ||
    xa_air_io_ord_p(name));
}

/// Returns (list kind-num tag min-off max-off var-size-p) or nil
[[nodiscard]] AlVal xa_air_kind_info_lo(auto name) {
  if (al_equal(name, "bigint")) {
    return sexp(int64_t{48}, int64_t{6}, int64_t{-6}, int64_t{-1}, true);
  } else if (al_equal(name, "cell")) {
    return sexp(int64_t{40}, int64_t{5}, int64_t{-5}, int64_t{3}, nullptr);
  } else if (al_equal(name, "closure")) {
    return sexp(int64_t{32}, int64_t{4}, int64_t{-4}, int64_t{-1}, true);
  } else if (al_equal(name, "ext-bytes")) {
    return sexp(int64_t{64}, int64_t{5}, int64_t{-5}, int64_t{35}, nullptr);
  } else if (al_equal(name, "f32-vec")) {
    return sexp(int64_t{88}, int64_t{5}, int64_t{-5}, int64_t{-1}, true);
  } else if (al_equal(name, "f64")) {
    return sexp(int64_t{216}, int64_t{5}, int64_t{-5}, int64_t{3}, nullptr);
  } else if (al_equal(name, "f64-vec")) {
    return sexp(int64_t{56}, int64_t{5}, int64_t{-5}, int64_t{-1}, true);
  } else if (al_equal(name, "future")) {
    return sexp(int64_t{176}, int64_t{5}, int64_t{-5}, int64_t{11}, nullptr);
  } else if (al_equal(name, "hnode")) {
    return sexp(int64_t{232}, int64_t{5}, int64_t{-5}, int64_t{-1}, true);
  } else if (al_equal(name, "i32-vec")) {
    return sexp(int64_t{184}, int64_t{5}, int64_t{-5}, int64_t{-1}, true);
  } else if (al_equal(name, "i64-vec")) {
    return sexp(int64_t{136}, int64_t{5}, int64_t{-5}, int64_t{-1}, true);
  } else if (al_equal(name, "map")) {
    return sexp(int64_t{168}, int64_t{5}, int64_t{-5}, int64_t{11}, nullptr);
  } else if (al_equal(name, "mut-bytes")) {
    return sexp(int64_t{96}, int64_t{5}, int64_t{-5}, int64_t{27}, nullptr);
  } else {
    return nullptr;
  }
}

/// Upper lookup partition (pair..vec) mapping heap header kinds to (kind-num tag min-off max-off var-size-p).
[[nodiscard]] AlVal xa_air_kind_info_hi(auto name) {
  if (al_equal(name, "pair")) {
    return sexp(int64_t{8}, int64_t{1}, int64_t{-1}, int64_t{15}, nullptr);
  } else if (al_equal(name, "pid")) {
    return sexp(int64_t{72}, int64_t{5}, int64_t{-5}, int64_t{3}, nullptr);
  } else if (al_equal(name, "raw-f64-struct")) {
    return sexp(int64_t{120}, int64_t{5}, int64_t{-5}, int64_t{-1}, true);
  } else if (al_equal(name, "raw-i64-struct")) {
    return sexp(int64_t{152}, int64_t{5}, int64_t{-5}, int64_t{-1}, true);
  } else if (al_equal(name, "slice")) {
    return sexp(int64_t{200}, int64_t{5}, int64_t{-5}, int64_t{19}, nullptr);
  } else if (al_equal(name, "strbuf")) {
    return sexp(int64_t{208}, int64_t{5}, int64_t{-5}, int64_t{-1}, true);
  } else if (al_equal(name, "string")) {
    return sexp(int64_t{16}, int64_t{2}, int64_t{-2}, int64_t{-1}, true);
  } else if (al_equal(name, "symbol")) {
    return sexp(int64_t{24}, int64_t{3}, int64_t{-3}, int64_t{21}, nullptr);
  } else if (al_equal(name, "u8-vec")) {
    return sexp(int64_t{248}, int64_t{5}, int64_t{-5}, int64_t{-1}, true);
  } else if (al_equal(name, "vec")) {
    return sexp(int64_t{104}, int64_t{5}, int64_t{-5}, int64_t{-1}, true);
  } else {
    return nullptr;
  }
}

/// Dispatches heap object header kind metadata lookup across the split alphabetical tables.
[[nodiscard]] AlVal xa_air_kind_info(auto name) {
  if ((!al_is_str(name)) || (al_len(name) == int64_t{0})) {
    return nullptr;
  } else if (al_at_c<0>(name) < int64_t{112}) {
    return xa_air_kind_info_lo(name);
  } else {
    return xa_air_kind_info_hi(name);
  }
}

/// Returns (list off scanned-p) or nil
[[nodiscard]] AlVal xa_air_tc_slot_info_lo(auto name) {
  if (al_equal(name, "arena-base")) {
    return sexp(int64_t{65488}, nullptr);
  } else if (al_equal(name, "arena-depth")) {
    return sexp(int64_t{65496}, nullptr);
  } else if (al_equal(name, "arena-epoch")) {
    return sexp(int64_t{70112}, nullptr);
  } else if (al_equal(name, "arena-epoch-gen")) {
    return sexp(int64_t{70120}, nullptr);
  } else if (al_equal(name, "arena-epochs")) {
    return sexp(int64_t{72192}, nullptr);
  } else if (al_equal(name, "arena-stack")) {
    return sexp(int64_t{63424}, nullptr);
  } else if (al_equal(name, "base")) {
    return sexp(int64_t{0}, nullptr);
  } else if (al_equal(name, "caps-mask")) {
    return sexp(int64_t{496}, nullptr);
  } else if (al_equal(name, "catch-records")) {
    return sexp(int64_t{8704}, nullptr);
  } else if (al_equal(name, "catch-top")) {
    return sexp(int64_t{208}, nullptr);
  } else if (al_equal(name, "efw")) {
    return sexp(int64_t{66560}, nullptr);
  } else if (al_equal(name, "equal-depth")) {
    return sexp(int64_t{440}, nullptr);
  } else if (al_equal(name, "errbuf")) {
    return sexp(int64_t{65536}, nullptr);
  } else if (al_equal(name, "extra-argc")) {
    return sexp(int64_t{200}, nullptr);
  } else if (al_equal(name, "extra-args")) {
    return sexp(int64_t{512}, true);
  } else if (al_equal(name, "ext-bytes-live-cnt")) {
    return sexp(int64_t{73752}, nullptr);
  } else if (al_equal(name, "ext-bytes-owner-id")) {
    return sexp(int64_t{73728}, nullptr);
  } else if (al_equal(name, "ext-bytes-tab-cap")) {
    return sexp(int64_t{73744}, nullptr);
  } else if (al_equal(name, "ext-bytes-tab-ptr")) {
    return sexp(int64_t{73736}, nullptr);
  } else if (al_equal(name, "ffi-cleanup-top")) {
    return sexp(int64_t{70064}, nullptr);
  } else if (al_equal(name, "ffi-depth")) {
    return sexp(int64_t{70040}, nullptr);
  } else if (al_equal(name, "ffi-host-gs")) {
    return sexp(int64_t{70032}, nullptr);
  } else if (al_equal(name, "ffi-last-err")) {
    return sexp(int64_t{70048}, nullptr);
  } else if (al_equal(name, "ffi-saved-fp")) {
    return sexp(int64_t{70056}, nullptr);
  } else if (al_equal(name, "ffi-saved-hl")) {
    return sexp(int64_t{70024}, nullptr);
  } else if (al_equal(name, "ffi-saved-hp")) {
    return sexp(int64_t{70016}, nullptr);
  } else if (al_equal(name, "ffi-tramp-prev")) {
    return sexp(int64_t{70072}, nullptr);
  } else if (al_equal(name, "fmt-depth")) {
    return sexp(int64_t{448}, nullptr);
  } else if (al_equal(name, "gc-bytes-alloc")) {
    return sexp(int64_t{160}, nullptr);
  } else if (al_equal(name, "gc-bytes-live")) {
    return sexp(int64_t{168}, nullptr);
  } else if (al_equal(name, "gc-major-cnt")) {
    return sexp(int64_t{152}, nullptr);
  } else if (al_equal(name, "gc-minor-cnt")) {
    return sexp(int64_t{144}, nullptr);
  } else {
    return nullptr;
  }
}

/// Middle lookup partition (is-major..old-start) mapping TC slot names to (offset scanned-p).
[[nodiscard]] AlVal xa_air_tc_slot_info_mid(auto name) {
  if (al_equal(name, "is-major")) {
    return sexp(int64_t{96}, nullptr);
  } else if (al_equal(name, "jit-chain")) {
    return sexp(int64_t{400}, true);
  } else if (al_equal(name, "jit-roots")) {
    return sexp(int64_t{280}, true);
  } else if (al_equal(name, "mv-count")) {
    return sexp(int64_t{216}, nullptr);
  } else if (al_equal(name, "mv-marker")) {
    return sexp(int64_t{224}, nullptr);
  } else if (al_equal(name, "mv-roots")) {
    return sexp(int64_t{232}, true);
  } else if (al_equal(name, "non-main")) {
    return sexp(int64_t{272}, nullptr);
  } else if (al_equal(name, "nursery-end")) {
    return sexp(int64_t{24}, nullptr);
  } else if (al_equal(name, "nursery-size")) {
    return sexp(int64_t{32}, nullptr);
  } else if (al_equal(name, "nursery-start")) {
    return sexp(int64_t{16}, nullptr);
  } else if (al_equal(name, "old-alt-end")) {
    return sexp(int64_t{72}, nullptr);
  } else if (al_equal(name, "old-alt-start")) {
    return sexp(int64_t{64}, nullptr);
  } else if (al_equal(name, "old-bump")) {
    return sexp(int64_t{56}, nullptr);
  } else if (al_equal(name, "old-end")) {
    return sexp(int64_t{48}, nullptr);
  } else if (al_equal(name, "old-start")) {
    return sexp(int64_t{40}, nullptr);
  } else {
    return nullptr;
  }
}

/// Upper lookup partition (remset-buf..weak-sym-head) mapping TC slot names to (offset scanned-p).
[[nodiscard]] AlVal xa_air_tc_slot_info_hi(auto name) {
  if (al_equal(name, "remset-buf")) {
    return sexp(int64_t{120}, nullptr);
  } else if (al_equal(name, "remset-cap")) {
    return sexp(int64_t{136}, nullptr);
  } else if (al_equal(name, "remset-count")) {
    return sexp(int64_t{128}, nullptr);
  } else if (al_equal(name, "root-stash")) {
    return sexp(int64_t{65480}, true);
  } else if (al_equal(name, "sandbox")) {
    return sexp(int64_t{320}, nullptr);
  } else if (al_equal(name, "sb-stack-limit")) {
    return sexp(int64_t{65472}, nullptr);
  } else if (al_equal(name, "semi-size")) {
    return sexp(int64_t{80}, nullptr);
  } else if (al_equal(name, "stack-limit")) {
    return sexp(int64_t{504}, nullptr);
  } else if (al_equal(name, "thread-kind")) {
    return sexp(int64_t{8}, nullptr);
  } else if (al_equal(name, "weak-sym-dirty")) {
    return sexp(int64_t{112}, nullptr);
  } else if (al_equal(name, "weak-sym-head")) {
    return sexp(int64_t{104}, nullptr);
  } else {
    return nullptr;
  }
}

/// Dispatches thread-context (TC) slot metadata lookup by first character across three partitions.
[[nodiscard]] AlVal xa_air_tc_slot_info(auto name) {
  if ((!al_is_str(name)) || (al_len(name) == int64_t{0})) {
    return nullptr;
  } else {
    const auto c0 = al_at_c<0>(name);
    if (c0 < int64_t{105}) {
      return xa_air_tc_slot_info_lo(name);
    } else if (c0 < int64_t{114}) {
      return xa_air_tc_slot_info_mid(name);
    } else {
      return xa_air_tc_slot_info_hi(name);
    }
  }
}

/// Identifies the small set of TC slots accessible to non-privileged AIR code (extra-args and mv slots).
[[nodiscard]] AlVal xa_air_tc_slot_public_p(auto slot) {
  return (al_equal(slot, "extra-args") ||
    al_equal(slot, "mv-roots") ||
    al_equal(slot, "extra-argc") ||
    al_equal(slot, "mv-count") ||
    al_equal(slot, "mv-marker"));
}

/// Returns the 64-bit word count of a named TC slot for bounds-checking indexed TC accesses.
[[nodiscard]] AlVal xa_air_tc_slot_qwords(auto slot) {
  if (al_equal(slot, "mv-roots")) {
    return int64_t{4};
  } else if (al_equal(slot, "extra-args")) {
    return int64_t{1024};
  } else if (al_equal(slot, "jit-roots")) {
    return int64_t{2};
  } else if (al_equal(slot, "sandbox")) {
    return int64_t{10};
  } else if (al_equal(slot, "catch-records")) {
    return int64_t{6836};
  } else if (al_equal(slot, "arena-stack")) {
    return int64_t{256};
  } else if (al_equal(slot, "arena-epochs")) {
    return int64_t{64};
  } else if (al_equal(slot, "errbuf")) {
    return int64_t{128};
  } else if (al_equal(slot, "efw")) {
    return int64_t{8};
  } else if (!al_is_null(xa_air_tc_slot_info(slot))) {
    return int64_t{1};
  } else {
    return int64_t{0};
  }
}

/// Validates an atomic or structured AIR refinement fact (fix, kind, tag, range, len-of, len-is, len-class, etc.).
[[nodiscard]] AlVal xa_air_fact_valid_p(auto f) {
  if (al_is_str(f)) {
    return (al_equal(f, "fix") ||
      al_equal(f, "nonzero") ||
      al_equal(f, "immutable") ||
      al_equal(f, "unique") ||
      al_equal(f, "young") ||
      al_equal(f, "noescape") ||
      al_equal(f, "nogc-imm"));
  } else if (al_is_pair(f) && xa_air_proper_list_p(f)) {
    const auto hd = al_head(f);
    const auto n = xa_list_len(f);
    if (al_equal(hd, "kind") && al_equal(n, int64_t{2})) {
      return (al_is_str(al_nth(int64_t{1}, f)) &&
        (al_equal(al_nth(int64_t{1}, f), "list") ||
          (!(al_is_null(xa_air_kind_info(al_nth(int64_t{1}, f)))))));
    } else if (al_equal(hd, "tag") && al_equal(n, int64_t{2})) {
      const auto tg = al_nth(int64_t{1}, f);
      return (al_is_int(tg) && (tg >= int64_t{0}) && (tg <= int64_t{7}));
    } else if (al_equal(hd, "range") && al_equal(n, int64_t{3})) {
      const auto lo = al_nth(int64_t{1}, f);
      const auto hi = al_nth(int64_t{2}, f);
      return (al_is_int(lo) && al_is_int(hi) && (lo <= hi));
    } else if (al_equal(hd, "len-of") && al_equal(n, int64_t{2})) {
      return (al_is_str(al_nth(int64_t{1}, f)) && (al_len(al_nth(int64_t{1}, f)) > int64_t{0}));
    } else if (al_equal(hd, "len-is") && al_equal(n, int64_t{2})) {
      const auto k = al_nth(int64_t{1}, f);
      return (al_is_int(k) && al_is_null(al_is_f64(k)) && (k >= int64_t{0}) && (k <= int64_t{1048576}));
    } else if (al_equal(hd, "len-class") && al_equal(n, int64_t{2})) {
      return (al_is_str(al_nth(int64_t{1}, f)) && (al_len(al_nth(int64_t{1}, f)) > int64_t{0}));
    } else if (al_equal(hd, "len-lin") && (n >= int64_t{2}) && (n <= int64_t{6})) {
      return xa_air_fact_len_lin_ok_p(al_nth(int64_t{1}, f), al_tail(al_tail(f)));
    } else if (al_equal(hd, "shape") && al_equal(n, int64_t{2})) {
      return (al_is_str(al_nth(int64_t{1}, f)) && (al_len(al_nth(int64_t{1}, f)) > int64_t{0}));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True for one `(C P)` term of a `len-lin` fact: integer coefficient `1 <= C <= 2^16` over a named peer `P`.
[[nodiscard]] AlVal xa_air_fact_len_lin_term_ok_p(auto tm) {
  return al_and(
    al_is_pair(tm),
    [&]() -> AlVal {
      return al_and(
        xa_air_proper_list_p(tm),
        [&]() -> AlVal {
          return al_and(
            (xa_list_len(tm) == int64_t{2}),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto c = al_nth(int64_t{0}, tm);
                const auto p = al_nth(int64_t{1}, tm);
                return (al_is_int(c) &&
                  al_is_null(al_is_f64(c)) &&
                  (c >= int64_t{1}) &&
                  (c <= int64_t{65536}) &&
                  al_is_str(p) &&
                  (al_len(p) > int64_t{0}));
              }();
            }
          );
        }
      );
    }
  );
}

/// Validates the `len-lin` schema of Section 7.2: integer `K` with `|K| < 2^40` (`K >= 0` without terms) and
/// 0..4 well-formed peer terms.
[[nodiscard]] AlVal xa_air_fact_len_lin_ok_p(auto k, auto terms) {
  return al_and(
    al_is_int(k),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_is_f64(k)),
        [&]() -> AlVal {
          return al_and(
            (k < int64_t{1099511627776LL}),
            [&]() -> AlVal {
              return al_and(
                (k > int64_t{-1099511627776LL}),
                [&]() -> AlVal {
                  return al_and(
                    (al_is_pair(terms) || (k >= int64_t{0})),
                    [&]() -> AlVal {
                      return al_and(
                        (xa_list_len(terms) <= int64_t{4}),
                        [&]() -> AlVal {
                          return xa_air_fact_len_lin_terms_ok_p(terms);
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

/// True when every element of a proper `len-lin` term list passes `xa-air-fact-len-lin-term-ok-p`.
[[nodiscard]] AlVal xa_air_fact_len_lin_terms_ok_p(auto terms) {
  if (al_is_null(terms)) {
    return true;
  } else if (!al_is_pair(terms)) {
    return nullptr;
  } else if (al_truthy(xa_air_fact_len_lin_term_ok_p(al_head(terms)))) {
    return xa_air_fact_len_lin_terms_ok_p(al_tail(terms));
  } else {
    return nullptr;
  }
}

/// True for a valid fact that names another value of the same function (`len-of`, `len-lin` with peer terms);
/// such facts must be dropped or renamed whenever their carrier is copied out of that function.
[[nodiscard]] AlVal xa_air_fact_peer_p(auto f) {
  return al_and(
    al_is_pair(f),
    [&]() -> AlVal {
      return al_and(
        xa_air_fact_valid_p(f),
        [&]() -> AlVal {
          return (al_equal(al_head(f), "len-of") ||
            (al_equal(al_head(f), "len-lin") && al_is_pair(al_tail(al_tail(f)))));
        }
      );
    }
  );
}

/// Tests whether a valid AIR fact is dynamically checkable at runtime vs. static ownership metadata.
[[nodiscard]] AlVal xa_air_fact_dyn_p(auto f) {
  if (!al_truthy(xa_air_fact_valid_p(f))) {
    return nullptr;
  } else if (al_is_str(f)) {
    return (al_equal(f, "fix") || al_equal(f, "nonzero"));
  } else if (al_equal(al_head(f), "len-is") ||
    al_equal(al_head(f), "len-class") ||
    al_equal(al_head(f), "len-lin")) {
    return nullptr;
  } else if (al_equal(al_head(f), "shape")) {
    return true;
  } else {
    return true;
  }
}

/// Operation metadata table for AIR-H fixnum arithmetic, bitwise, and comparison ops (h.fx.*).
[[nodiscard]] AlVal xa_air_op_info_h_fx(auto op) {
  if (al_equal(op, "h.fx.add")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.fx.sub")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.fx.mul")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.fx.div")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.fx.mod")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.fx.and")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.fx.or")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.fx.xor")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.fx.shl")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.fx.shr")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.fx.eq")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.fx.lt")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.fx.le")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.fx.gt")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.fx.ge")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else {
    return nullptr;
  }
}

/// Operation metadata table for AIR-H h.c* ops (constants, checks, pairs, closures, catches, cases).
[[nodiscard]] AlVal xa_air_op_info_h_c(auto op) {
  if (al_equal(op, "h.const")) {
    return sexp("h", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "h.check")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.cons")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{28}, int64_t{17});
  } else if (al_equal(op, "h.car")) {
    return sexp("h", "op", int64_t{1}, int64_t{1}, int64_t{33}, int64_t{16});
  } else if (al_equal(op, "h.cdr")) {
    return sexp("h", "op", int64_t{1}, int64_t{1}, int64_t{33}, int64_t{16});
  } else if (al_equal(op, "h.clo.new")) {
    return sexp("h", "op", int64_t{1}, int64_t{-1}, int64_t{28}, int64_t{17});
  } else if (al_equal(op, "h.catch.enter")) {
    return sexp("h", "op", int64_t{1}, int64_t{1}, int64_t{56}, int64_t{128});
  } else if (al_equal(op, "h.catch.exit")) {
    return sexp("h", "op", int64_t{0}, int64_t{-1}, int64_t{24}, int64_t{273});
  } else if (al_equal(op, "h.catch-ret")) {
    return sexp("h", "term", int64_t{0}, int64_t{-1}, int64_t{280}, int64_t{17});
  } else if (al_equal(op, "h.case")) {
    return sexp("h", "op", int64_t{2}, int64_t{-1}, int64_t{32}, int64_t{0});
  } else {
    return nullptr;
  }
}

/// Operation metadata table for AIR-H h.a*..h.m* ops (generic arithmetic, arenas, f64 box, maps, mv-call).
[[nodiscard]] AlVal xa_air_op_info_h_am(auto op) {
  if (al_equal(op, "h.add")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{60}, int64_t{17});
  } else if (al_equal(op, "h.arena.enter")) {
    return sexp("h", "op", int64_t{0}, int64_t{0}, int64_t{48}, int64_t{32});
  } else if (al_equal(op, "h.arena.exit")) {
    return sexp("h", "op", int64_t{1}, int64_t{-1}, int64_t{60}, int64_t{65});
  } else if (al_equal(op, "h.div")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{60}, int64_t{17});
  } else if (al_equal(op, "h.eq")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "h.equal")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{1}, int64_t{16});
  } else if (al_equal(op, "h.f64.box")) {
    return sexp("h", "op", int64_t{1}, int64_t{1}, int64_t{28}, int64_t{17});
  } else if (al_equal(op, "h.f64.unbox")) {
    return sexp("h", "op", int64_t{1}, int64_t{1}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.fuel")) {
    return sexp("h", "op", int64_t{0}, int64_t{1}, int64_t{32}, int64_t{16});
  } else if (al_equal(op, "h.ge")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.gt")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.is")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "h.le")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.lt")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.mul")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{60}, int64_t{17});
  } else if (al_equal(op, "h.mod")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{60}, int64_t{17});
  } else if (al_equal(op, "h.map.get")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{33}, int64_t{16});
  } else if (al_equal(op, "h.map.put")) {
    return sexp("h", "op", int64_t{3}, int64_t{3}, int64_t{60}, int64_t{17});
  } else if (al_equal(op, "h.map.put.reuse")) {
    return sexp("h", "op", int64_t{3}, int64_t{3}, int64_t{62}, int64_t{19});
  } else if (al_equal(op, "h.mv.call")) {
    return sexp("h", "op", int64_t{1}, int64_t{-1}, int64_t{127}, int64_t{17});
  } else {
    return nullptr;
  }
}

/// Operation metadata table for AIR-H h.n*..h.z* ops (predicates, refinement, strings, structs, vectors).
[[nodiscard]] AlVal xa_air_op_info_h_nz(auto op) {
  if (al_equal(op, "h.null?")) {
    return sexp("h", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "h.num.eq")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.ne")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "h.refine")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{4});
  } else if (al_equal(op, "h.rev.reuse")) {
    return sexp("h", "op", int64_t{1}, int64_t{2}, int64_t{62}, int64_t{19});
  } else if (al_equal(op, "h.sub")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{60}, int64_t{17});
  } else if (al_equal(op, "h.str.len")) {
    return sexp("h", "op", int64_t{1}, int64_t{1}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.str.byte")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.str.cat")) {
    return sexp("h", "op", int64_t{2}, int64_t{-1}, int64_t{60}, int64_t{17});
  } else if (al_equal(op, "h.struct.new")) {
    return sexp("h", "op", int64_t{1}, int64_t{-1}, int64_t{60}, int64_t{17});
  } else if (al_equal(op, "h.struct.get")) {
    return sexp("h", "op", int64_t{2}, int64_t{3}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.vec.new")) {
    return sexp("h", "op", int64_t{0}, int64_t{-1}, int64_t{60}, int64_t{17});
  } else if (al_equal(op, "h.vec.ref")) {
    return sexp("h", "op", int64_t{2}, int64_t{2}, int64_t{33}, int64_t{16});
  } else if (al_equal(op, "h.vec.len")) {
    return sexp("h", "op", int64_t{1}, int64_t{1}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "h.vec.set")) {
    return sexp("h", "op", int64_t{3}, int64_t{3}, int64_t{60}, int64_t{17});
  } else if (al_equal(op, "h.vec.set.reuse")) {
    return sexp("h", "op", int64_t{3}, int64_t{3}, int64_t{62}, int64_t{19});
  } else {
    return nullptr;
  }
}

/// Dispatches AIR-H operation descriptor lookup by prefix character to keep Stage-0 cond chains shallow.
[[nodiscard]] AlVal xa_air_op_info_h(auto op) {
  if ((al_len(op) < int64_t{3}) || (!(al_at_c<1>(op) == int64_t{46}))) {
    return nullptr;
  } else {
    const auto c2 = al_at_c<2>(op);
    if (c2 == int64_t{99}) {
      return xa_air_op_info_h_c(op);
    } else if (c2 == int64_t{102}) {
      if ((al_len(op) >= int64_t{4}) && (al_at_c<3>(op) == int64_t{120})) {
        return xa_air_op_info_h_fx(op);
      } else {
        return xa_air_op_info_h_am(op);
      }
    } else if (c2 <= int64_t{109}) {
      return xa_air_op_info_h_am(op);
    } else {
      return xa_air_op_info_h_nz(op);
    }
  }
}

/// Operation metadata table for AIR-L l.a*..l.e* ops (integer arithmetic, alloc, bitcasts, CAS, casts).
[[nodiscard]] AlVal xa_air_op_info_l_ae(auto op) {
  if (al_equal(op, "l.add")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.add.ovf")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.add.c")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.and")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.alloc")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{28}, int64_t{17});
  } else if (al_equal(op, "l.alloc.fill")) {
    return sexp("l", "op", int64_t{3}, int64_t{3}, int64_t{28}, int64_t{17});
  } else if (al_equal(op, "l.addr")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.alloca")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{1024});
  } else if (al_equal(op, "l.bitcast")) {
    return sexp("l", "op", int64_t{1}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.bswap")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.cas")) {
    return sexp("l", "op", int64_t{5}, int64_t{5}, int64_t{131}, int64_t{24});
  } else if (al_equal(op, "l.clz")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.ctz")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.cycles")) {
    return sexp("l", "op", int64_t{0}, int64_t{0}, int64_t{129}, int64_t{528});
  } else if (al_equal(op, "l.clo.self")) {
    return sexp("l", "op", int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.cpu.has")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.cvt.i64.f64")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.cvt.f64.i64")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.cvt.f32.f64")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.cvt.f64.f32")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.eq")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else {
    return nullptr;
  }
}

/// Operation metadata table for AIR-L l.f*..l.l* ops (floats, fences, heap/frame pointers, loads).
[[nodiscard]] AlVal xa_air_op_info_l_fl(auto op) {
  if (al_equal(op, "l.fadd")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.fsub")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.fmul")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.fdiv")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.fsqrt") ||
    al_equal(op, "l.ffloor") ||
    al_equal(op, "l.fceil") ||
    al_equal(op, "l.ftrunc")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.fma")) {
    return sexp("l", "op", int64_t{3}, int64_t{3}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.fmsub")) {
    return sexp("l", "op", int64_t{3}, int64_t{3}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.f16.widen")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.f16.narrow")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.fcmp")) {
    return sexp("l", "op", int64_t{2}, int64_t{3}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.fmin")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.fmax")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.fence")) {
    return sexp("l", "op", int64_t{0}, int64_t{1}, int64_t{128}, int64_t{24});
  } else if (al_equal(op, "l.fp.get")) {
    return sexp("l", "op", int64_t{0}, int64_t{0}, int64_t{1}, int64_t{1040});
  } else if (al_equal(op, "l.fix.word")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.ge")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.gt")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.hp.get")) {
    return sexp("l", "op", int64_t{0}, int64_t{0}, int64_t{1}, int64_t{1040});
  } else if (al_equal(op, "l.hp.set")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{16}, int64_t{1040});
  } else if (al_equal(op, "l.hl.get")) {
    return sexp("l", "op", int64_t{0}, int64_t{0}, int64_t{1}, int64_t{1040});
  } else if (al_equal(op, "l.hl.set")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{16}, int64_t{1040});
  } else if (al_equal(op, "l.i64.to.ptr")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{1024});
  } else if (al_equal(op, "l.icache.flush")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{128}, int64_t{1024});
  } else if (al_equal(op, "l.isa")) {
    return sexp("l", "op", int64_t{0}, int64_t{4}, int64_t{131}, int64_t{1552});
  } else if (al_equal(op, "l.le")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.lt")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.load")) {
    return sexp("l", "op", int64_t{3}, int64_t{3}, int64_t{1}, int64_t{16});
  } else if (al_equal(op, "l.load.imm")) {
    return sexp("l", "op", int64_t{3}, int64_t{3}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.load.vol")) {
    return sexp("l", "op", int64_t{3}, int64_t{3}, int64_t{129}, int64_t{528});
  } else if (al_equal(op, "l.loadx")) {
    return sexp("l", "op", int64_t{4}, int64_t{5}, int64_t{1}, int64_t{16});
  } else if (al_equal(op, "l.load.acq")) {
    return sexp("l", "op", int64_t{3}, int64_t{3}, int64_t{129}, int64_t{24});
  } else if (al_equal(op, "l.load.sc")) {
    return sexp("l", "op", int64_t{3}, int64_t{3}, int64_t{129}, int64_t{24});
  } else {
    return nullptr;
  }
}

/// Operation metadata table for AIR-L l.m*..l.p* ops (memcpy/memset, multiply, bitwise, raw pointer math).
[[nodiscard]] AlVal xa_air_op_info_l_mp(auto op) {
  if (al_equal(op, "l.memcpy")) {
    return sexp("l", "op", int64_t{3}, int64_t{3}, int64_t{3}, int64_t{16});
  } else if (al_equal(op, "l.memset")) {
    return sexp("l", "op", int64_t{3}, int64_t{3}, int64_t{2}, int64_t{16});
  } else if (al_equal(op, "l.mul")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.mul.ovf")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.mulh")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.ne")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.neg")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.not")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.or")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.popcnt")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.ptr.to.i64")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{1024});
  } else if (al_equal(op, "l.ptr.add")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{1024});
  } else {
    return nullptr;
  }
}

/// Operation metadata table for AIR-L l.r*..l.s* ops (shifts, signed div/rem, select, stores, syscalls).
[[nodiscard]] AlVal xa_air_op_info_l_rs(auto op) {
  if (al_equal(op, "l.rotr32")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.sar")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.sdiv")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "l.select")) {
    return sexp("l", "op", int64_t{3}, int64_t{3}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.sext")) {
    return sexp("l", "op", int64_t{1}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.shl")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.shr")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.spin-hint")) {
    return sexp("l", "op", int64_t{0}, int64_t{0}, int64_t{128}, int64_t{24});
  } else if (al_equal(op, "l.srem")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "l.store")) {
    return sexp("l", "op", int64_t{4}, int64_t{4}, int64_t{2}, int64_t{16});
  } else if (al_equal(op, "l.store.vol")) {
    return sexp("l", "op", int64_t{4}, int64_t{4}, int64_t{130}, int64_t{528});
  } else if (al_equal(op, "l.storex")) {
    return sexp("l", "op", int64_t{5}, int64_t{6}, int64_t{2}, int64_t{16});
  } else if (al_equal(op, "l.store.wb")) {
    return sexp("l", "op", int64_t{3}, int64_t{4}, int64_t{2}, int64_t{16});
  } else if (al_equal(op, "l.store.rel")) {
    return sexp("l", "op", int64_t{4}, int64_t{4}, int64_t{130}, int64_t{24});
  } else if (al_equal(op, "l.store.sc")) {
    return sexp("l", "op", int64_t{4}, int64_t{4}, int64_t{130}, int64_t{24});
  } else if (al_equal(op, "l.sub")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.sub.ovf")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.sub.c")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.sym.addr")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{1024});
  } else if (al_equal(op, "l.sys")) {
    return sexp("l", "op", int64_t{1}, int64_t{7}, int64_t{227}, int64_t{16});
  } else {
    return nullptr;
  }
}

/// Operation metadata table for AIR-L l.t*..l.z* ops (tagging, TC access, unsigned div/rem, atomics, casts).
[[nodiscard]] AlVal xa_air_op_info_l_tz(auto op) {
  if (al_equal(op, "l.tag")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.tc.load")) {
    return sexp("l", "op", int64_t{1}, int64_t{3}, int64_t{1}, int64_t{16});
  } else if (al_equal(op, "l.tc.store")) {
    return sexp("l", "op", int64_t{2}, int64_t{4}, int64_t{2}, int64_t{16});
  } else if (al_equal(op, "l.trunc")) {
    return sexp("l", "op", int64_t{1}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.udiv")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "l.uge")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.ugt")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.ule")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.ult")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.umulh")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.urem")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{32}, int64_t{0});
  } else if (al_equal(op, "l.val.bits")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.val.from.i64")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{1024});
  } else if (al_equal(op, "l.xadd")) {
    return sexp("l", "op", int64_t{4}, int64_t{4}, int64_t{131}, int64_t{24});
  } else if (al_equal(op, "l.xchg")) {
    return sexp("l", "op", int64_t{4}, int64_t{4}, int64_t{131}, int64_t{24});
  } else if (al_equal(op, "l.xor")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "l.zext")) {
    return sexp("l", "op", int64_t{1}, int64_t{2}, int64_t{0}, int64_t{0});
  } else {
    return nullptr;
  }
}

/// Dispatches AIR-L operation descriptor lookup across the five alphabetical sub-tables.
[[nodiscard]] AlVal xa_air_op_info_l(auto op) {
  if ((al_len(op) < int64_t{3}) || (!(al_at_c<1>(op) == int64_t{46}))) {
    return nullptr;
  } else {
    const auto c2 = al_at_c<2>(op);
    if (c2 <= int64_t{101}) {
      return xa_air_op_info_l_ae(op);
    } else if (c2 <= int64_t{108}) {
      return xa_air_op_info_l_fl(op);
    } else if (c2 <= int64_t{112}) {
      return xa_air_op_info_l_mp(op);
    } else if (c2 <= int64_t{115}) {
      return xa_air_op_info_l_rs(op);
    } else {
      return xa_air_op_info_l_tz(op);
    }
  }
}

/// Operation metadata table for AIR-L SIMD vector ops (v.*). `v.widen` widens the low lanes of a vector to
/// double-width lanes (f32 -> f64 exactly, i32 -> i64 sign-extended); `v.or` is the lane-wise bitwise OR; `v.extract` reads lane k (scalar type) or the k-th narrower sub-vector (vector type);
/// `v.div` / `v.sqrt` are the lane-wise IEEE-754 `(vec f64 2)` (or x86-64 `(vec f64 4)`) quotient and square root (each
/// lane exactly `l.fdiv` / `l.fsqrt`); `v.zeroupper` marks the end of a 256-bit region (x86-64 `vzeroupper`, a no-op elsewhere).
/// `v.sdot` accumulates signed i16/i8 dot products in i32 lanes; FP16 conversions have separate width and lane rules.
[[nodiscard]] AlVal xa_air_op_info_v(auto op) {
  if (al_equal(op, "v.load")) {
    return sexp("l", "op", int64_t{3}, int64_t{3}, int64_t{1}, int64_t{16});
  } else if (al_equal(op, "v.store")) {
    return sexp("l", "op", int64_t{4}, int64_t{4}, int64_t{2}, int64_t{16});
  } else if (al_equal(op, "v.add")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "v.sub")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "v.mul")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "v.div")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "v.sqrt")) {
    return sexp("l", "op", int64_t{1}, int64_t{1}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "v.min")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "v.max")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "v.or")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "v.and")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "v.xor")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "v.fma")) {
    return sexp("l", "op", int64_t{3}, int64_t{3}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "v.sdot")) {
    return sexp("l", "op", int64_t{3}, int64_t{3}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "v.f16.widen")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "v.f16.narrow")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "v.broadcast")) {
    return sexp("l", "op", int64_t{1}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "v.pack")) {
    return sexp("l", "op", int64_t{3}, int64_t{3}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "v.packh")) {
    return sexp("l", "op", int64_t{3}, int64_t{3}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "v.cmpeq")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "v.cmpgt")) {
    return sexp("l", "op", int64_t{2}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "v.movemask")) {
    return sexp("l", "op", int64_t{1}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "v.reduce")) {
    return sexp("l", "op", int64_t{1}, int64_t{3}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "v.widen")) {
    return sexp("l", "op", int64_t{1}, int64_t{2}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "v.extract")) {
    return sexp("l", "op", int64_t{3}, int64_t{3}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "v.zeroupper")) {
    return sexp("l", "op", int64_t{0}, int64_t{0}, int64_t{128}, int64_t{0});
  } else {
    return nullptr;
  }
}

/// Operation metadata table for direct, unboxed, closure, runtime, and external C call instructions.
[[nodiscard]] AlVal xa_air_op_info_call(auto op) {
  if (al_equal(op, "call")) {
    return sexp("both", "op", int64_t{1}, int64_t{-1}, int64_t{127}, int64_t{17});
  } else if (al_equal(op, "call.u")) {
    return sexp("both", "op", int64_t{1}, int64_t{-1}, int64_t{127}, int64_t{17});
  } else if (al_equal(op, "call.clo")) {
    return sexp("both", "op", int64_t{1}, int64_t{-1}, int64_t{127}, int64_t{17});
  } else if (al_equal(op, "call.rt")) {
    return sexp("both", "op", int64_t{1}, int64_t{-1}, int64_t{127}, int64_t{17});
  } else if (al_equal(op, "call.ext")) {
    return sexp("l", "op", int64_t{2}, int64_t{-1}, int64_t{127}, int64_t{1041});
  } else if (al_equal(op, "call.ext.raw")) {
    return sexp("l", "op", int64_t{2}, int64_t{-1}, int64_t{35}, int64_t{1040});
  } else {
    return nullptr;
  }
}

/// Operation metadata table for all AIR block terminators (jump, br, switch, ret, tailcalls, trap, etc.).
[[nodiscard]] AlVal xa_air_op_info_term(auto op) {
  if (al_equal(op, "jump")) {
    return sexp("both", "term", int64_t{1}, int64_t{-1}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "br")) {
    return sexp("both", "term", int64_t{3}, int64_t{3}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "switch")) {
    return sexp("both", "term", int64_t{2}, int64_t{-1}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "ret")) {
    return sexp("both", "term", int64_t{0}, int64_t{-1}, int64_t{0}, int64_t{0});
  } else if (al_equal(op, "tailcall")) {
    return sexp("both", "term", int64_t{1}, int64_t{-1}, int64_t{127}, int64_t{16});
  } else if (al_equal(op, "tailcall.u")) {
    return sexp("both", "term", int64_t{1}, int64_t{-1}, int64_t{127}, int64_t{16});
  } else if (al_equal(op, "tailcall.clo")) {
    return sexp("both", "term", int64_t{1}, int64_t{-1}, int64_t{127}, int64_t{16});
  } else if (al_equal(op, "tailcall.rt")) {
    return sexp("both", "term", int64_t{1}, int64_t{-1}, int64_t{127}, int64_t{16});
  } else if (al_equal(op, "h.catch-ret")) {
    return sexp("h", "term", int64_t{0}, int64_t{-1}, int64_t{280}, int64_t{17});
  } else if (al_equal(op, "trap")) {
    return sexp("both", "term", int64_t{1}, int64_t{-1}, int64_t{288}, int64_t{16});
  } else if (al_equal(op, "unreachable")) {
    return sexp("both", "term", int64_t{0}, int64_t{0}, int64_t{256}, int64_t{0});
  } else {
    return nullptr;
  }
}

/// Top-level operation table lookup returning (level cat min-args max-args eff-mask flags) for any opcode.
[[nodiscard]] AlVal xa_air_op_info(auto op) {
  if ((!al_is_str(op)) || (al_len(op) == int64_t{0})) {
    return nullptr;
  } else {
    const auto c0 = al_at_c<0>(op);
    if (c0 == int64_t{104}) {
      return xa_air_op_info_h(op);
    } else if (c0 == int64_t{108}) {
      return xa_air_op_info_l(op);
    } else if (c0 == int64_t{118}) {
      return xa_air_op_info_v(op);
    } else if (c0 == int64_t{99}) {
      return xa_air_op_info_call(op);
    } else {
      return xa_air_op_info_term(op);
    }
  }
}

/// Formats a verifier diagnostic prefixed with [AIR verify], function name, optional block, and src span.
[[nodiscard]] std::string xa_air_v_err_fmt(auto fn_name, auto blk_name, auto src, std::string msg) {
  const auto p0 = al_cat("[AIR verify] ", al_str(fn_name));
  const auto p1 = al_if(al_is_null(blk_name), [&]() { return p0; }, [&]() { return xa_cat4(p0, " (", al_str(blk_name), ")"); });
  const auto spos = [&]() -> AlVal {
    if (al_is_int(src)) {
      return src;
    } else if (al_is_vec(src) && (al_len(src) >= int64_t{2}) && al_eq(al_at_c<0>(src), al_sym("inl"))) {
      return al_at_c<1>(src);
    } else {
      return src;
    }
  }();
  const auto p2 = al_if(al_is_null(spos), [&]() { return p1; }, [&]() { return xa_cat4(p1, " (src ", al_str(spos), ")"); });
  return xa_cat3(p2, ": ", msg);
}

/// Prepends a formatted AIR verifier diagnostic message to the accumulated error list.
[[nodiscard]] XaAirStrList xa_air_v_push_err(XaAirStrList errs, auto fn_name, auto blk_name, auto src, std::string msg) {
  return al_cons(xa_air_v_err_fmt(fn_name, blk_name, src, msg), errs);
}

/// Returns the number of basic blocks whether stored as a vector or a plain list.
[[nodiscard]] int64_t xa_air_v_nblks(auto blocks) {
  if (al_is_vec(blocks)) {
    return al_len(blocks);
  } else {
    return xa_list_len(blocks);
  }
}

/// Indexes the i-th basic block in the compiler's vector representation or in a list fixture.
[[nodiscard]] AlVal xa_air_v_blk_at(auto blocks, int64_t i) {
  if (al_is_pair(blocks)) {
    return al_nth(i, blocks);
  } else if (al_is_null(blocks)) {
    return nullptr;
  } else {
    return al_vec_ref(blocks, i);
  }
}

/// Returns the instruction count of a block whether stored as a vector or a list.
[[nodiscard]] int64_t xa_air_v_ninsts(auto insts) {
  if (al_is_vec(insts)) {
    return al_len(insts);
  } else {
    return xa_list_len(insts);
  }
}

/// Indexes the i-th instruction in the compiler's vector representation or in a list fixture.
[[nodiscard]] AlVal xa_air_v_inst_at(auto insts, int64_t i) {
  if (al_is_pair(insts)) {
    return al_nth(i, insts);
  } else if (al_is_null(insts)) {
    return nullptr;
  } else {
    return al_vec_ref(insts, i);
  }
}

/// Safely extracts the SSA name from a (name type [facts]) parameter entry.
[[nodiscard]] AlVal xa_air_v_param_name(auto p) {
  if (al_is_pair(p)) {
    return al_head(p);
  } else {
    return nullptr;
  }
}

/// Safely extracts the AIR type from a parameter entry.
[[nodiscard]] AlVal xa_air_v_param_type(auto p) {
  if (al_is_pair(p) && al_is_pair(al_tail(p))) {
    return al_nth(int64_t{1}, p);
  } else {
    return nullptr;
  }
}

/// Safely extracts the refinement fact list from a parameter entry.
[[nodiscard]] AlVal xa_air_v_param_facts(auto p) {
  if (al_is_pair(p) && al_is_pair(al_tail(p)) && al_is_pair(al_tail(al_tail(p)))) {
    return al_nth(int64_t{2}, p);
  } else {
    return nullptr;
  }
}

/// Safely extracts the SSA variable name from a (name type) instruction destination.
[[nodiscard]] AlVal xa_air_v_dst_name(auto d) {
  if (al_is_pair(d)) {
    return al_head(d);
  } else {
    return nullptr;
  }
}

/// Safely extracts the leading tag symbol (var, imm-i, blk-ref, etc.) from a parsed operand.
[[nodiscard]] AlVal xa_air_v_op_tag(auto op) {
  if (al_is_pair(op)) {
    return al_head(op);
  } else {
    return nullptr;
  }
}

/// Reads the first payload field, returning nil on a short or malformed operand (inline cadr, zero `rt_b_nth` call).
[[nodiscard]] AlVal xa_air_v_op_arg1(auto op) {
  if (al_is_pair(op)) {
    const auto d = al_tail(op);
    if (al_is_pair(d)) {
      return al_head(d);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Reads the second payload field, returning nil on a short or malformed operand (inline caddr, zero `rt_b_nth` call).
[[nodiscard]] AlVal xa_air_v_op_arg2(auto op) {
  if (al_is_pair(op)) {
    const auto d = al_tail(op);
    if (al_is_pair(d)) {
      const auto d2 = al_tail(d);
      if (al_is_pair(d2)) {
        return al_head(d2);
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

/// Linearly tests whether a value is equal to any element of a list.
template <typename A = AlVal>
[[nodiscard]] bool xa_air_v_in_list_p(A x, std::vector<A> xs) {
  if (al_list_empty(xs)) {
    return false;
  } else if (al_equal(x, al_head(xs))) {
    return true;
  } else {
    return xa_air_v_in_list_p(x, al_tail(xs));
  }
}

/// Tail-recursively deduplicates a list of integer block IDs while preserving first-seen order.
[[nodiscard]] XaAirIntList xa_air_v_dedup_ints_loop(XaAirIntList xs, auto seen, XaAirIntList acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else {
    const auto x = al_head(xs);
    if (!(al_truthy(xa_sb_has_p(x, seen)))) {
      return xa_air_v_dedup_ints_loop(al_tail(xs), xa_sb_put(x, true, seen), al_cons(x, acc));
    } else {
      return xa_air_v_dedup_ints_loop(al_tail(xs), seen, acc);
    }
  }
}

/// Removes duplicate integer IDs from a list while preserving order.
[[nodiscard]] XaAirIntList xa_air_v_dedup_ints(XaAirIntList xs) {
  return xa_air_v_dedup_ints_loop(xs, nullptr, {});
}

/// Tests bare tags and pair heads without formatting the whole pair for a normal tag key.
[[nodiscard]] bool xa_air_v_has_tag_p(std::vector<AlVal> items, std::string key) {
  if (al_list_empty(items)) {
    return false;
  } else {
    const auto it = al_head(items);
    if (al_truthy([&]() -> AlVal {
      if (al_is_pair(it)) {
        return al_or(
          al_equal(al_str(al_head(it)), key),
          [&]() -> AlVal {
            return al_and(
              (al_string_eq_at(key, int64_t{0}, "(") || al_string_eq_at(key, int64_t{0}, "'")),
              [&]() -> AlVal {
                return al_equal(al_str(it), key);
              }
            );
          }
        );
      } else {
        return al_equal(al_str(it), key);
      }
    }())) {
      return true;
    } else {
      return xa_air_v_has_tag_p(al_tail(items), key);
    }
  }
}

/// Looks up a (key val) pair in an attribute or fact list, returning (t . val) or nil.
[[nodiscard]] AlVal xa_air_v_get_tag_val(std::vector<AlVal> items, std::string key) {
  if (al_list_empty(items)) {
    return nullptr;
  } else {
    const auto it = al_head(items);
    const auto tail = al_if(al_is_pair(it), [&]() { return al_tail(it); }, [&]() { return nullptr; });
    if (al_is_pair(tail) && al_equal(al_str(al_head(it)), key)) {
      return al_cons(true, al_head(tail));
    } else {
      return xa_air_v_get_tag_val(al_tail(items), key);
    }
  }
}

/// Counts how many (key ...) pair entries in a list match a given tag name.
[[nodiscard]] int64_t xa_air_v_count_tag(std::vector<AlVal> items, std::string key, int64_t acc) {
  if (al_list_empty(items)) {
    return acc;
  } else {
    const auto it = al_head(items);
    if (al_is_pair(it) && al_equal(al_str(al_head(it)), key)) {
      return xa_air_v_count_tag(al_tail(items), key, al_fx_add(acc, int64_t{1}));
    } else {
      return xa_air_v_count_tag(al_tail(items), key, acc);
    }
  }
}

/// Tests whether an attribute list contains a given attribute key.
[[nodiscard]] bool xa_air_v_has_attr_p(std::vector<AlVal> attrs, std::string key) {
  return xa_air_v_has_tag_p(attrs, key);
}

/// Retrieves the value associated with a key in an attribute list as (t . val) or nil.
[[nodiscard]] AlVal xa_air_v_get_attr(std::vector<AlVal> attrs, std::string key) {
  return xa_air_v_get_tag_val(attrs, key);
}

/// Tests whether a refinement fact list contains a given fact name.
[[nodiscard]] bool xa_air_v_has_fact_p(std::vector<AlVal> facts, std::string fname) {
  return xa_air_v_has_tag_p(facts, fname);
}

/// Retrieves the payload of a structured refinement fact as (t . val) or nil.
[[nodiscard]] AlVal xa_air_v_get_fact(std::vector<AlVal> facts, std::string fname) {
  return xa_air_v_get_tag_val(facts, fname);
}

/// Removes a key from a map-backed verifier set, treating nil as the empty set.
[[nodiscard]] AlVal xa_air_v_set_del(auto k, auto m) {
  if (al_is_null(m)) {
    return nullptr;
  } else {
    return al_del(m, k);
  }
}

/// Removes all block parameter SSA names from a map set (killing block-entry definitions).
[[nodiscard]] AlVal xa_air_v_set_del_params(auto params, auto m) {
  if (al_is_null(params)) {
    return m;
  } else {
    return xa_air_v_set_del_params(
      al_tail(params),
      xa_air_v_set_del(xa_air_v_param_name(al_head(params)), m)
    );
  }
}

/// Removes all instruction destination SSA names from a map set (killing instruction definitions).
[[nodiscard]] AlVal xa_air_v_set_del_dsts(auto dsts, auto m) {
  if (al_is_null(dsts)) {
    return m;
  } else {
    return xa_air_v_set_del_dsts(
      al_tail(dsts),
      xa_air_v_set_del(xa_air_v_dst_name(al_head(dsts)), m)
    );
  }
}

/// Computes the union of two map-backed verifier sets with first-map values winning: one native unsorted `map-merge`
/// (m2 overwritten by m1), avoiding a redundant pre-merge subset allocation.
[[nodiscard]] AlVal xa_air_v_set_union(auto m1, auto m2, [[maybe_unused]] auto ordered_keys) {
  if (al_is_null(m1) || (al_len(m1) == int64_t{0})) {
    if (al_is_null(m2)) {
      return AlMap{};
    } else {
      return m2;
    }
  } else if (al_is_null(m2) || (al_len(m2) == int64_t{0}) || al_eq(m1, m2)) {
    return m1;
  } else {
    return map_merge(m2, m1);
  }
}

/// True when every key of the non-empty map `m1` is a key of the map `m2` (one native unsorted merge).
[[nodiscard]] AlVal xa_air_v_set_keys_sub_p(auto m1, auto m2) {
  return (al_eq(m1, m2) || (al_len(map_merge(m2, m1)) == al_len(m2)));
}

/// Retains keys present in both maps while keeping values from the first map.
[[nodiscard]] AlVal xa_air_v_set_inter_loop(auto keys, auto m1, auto m2, auto acc) {
  if (al_is_null(keys)) {
    return acc;
  } else {
    const auto k = al_head(keys);
    const auto h1 = xa_sb_get(k, m1);
    if ((!al_is_null(h1)) && al_truthy(xa_sb_has_p(k, m2))) {
      return xa_air_v_set_inter_loop(al_tail(keys), m1, m2, xa_sb_put(k, al_tail(h1), acc));
    } else {
      return xa_air_v_set_inter_loop(al_tail(keys), m1, m2, acc);
    }
  }
}

/// Computes the intersection of two map-backed verifier sets (values from the first map): `m1` itself when its keys
/// all lie in `m2`, else a scan of the smaller map's keys.
[[nodiscard]] AlVal xa_air_v_set_inter(auto m1, auto m2, [[maybe_unused]] auto ordered_keys) {
  if (al_is_null(m1) || (al_len(m1) == int64_t{0})) {
    return AlMap{};
  } else if (al_is_null(m2) || (al_len(m2) == int64_t{0})) {
    return AlMap{};
  } else if (al_len(m1) <= al_len(m2)) {
    if (al_truthy(xa_air_v_set_keys_sub_p(m1, m2))) {
      return m1;
    } else {
      return xa_air_v_set_inter_loop(al_map_keys(m1), m1, m2, AlMap{});
    }
  } else {
    return xa_air_v_set_inter_loop(al_map_keys(m2), m1, m2, AlMap{});
  }
}

/// Tests set equality between two map-backed sets via cardinality and key containment.
[[nodiscard]] AlVal xa_air_v_set_eq_p(auto m1, auto m2, [[maybe_unused]] auto ordered_keys) {
  const auto n1 = al_if(al_is_null(m1), [&]() { return int64_t{0}; }, [&]() { return al_len(m1); });
  const auto n2 = al_if(al_is_null(m2), [&]() { return int64_t{0}; }, [&]() { return al_len(m2); });
  if (!(n1 == n2)) {
    return nullptr;
  } else if (n1 == int64_t{0}) {
    return true;
  } else {
    return xa_air_v_set_keys_sub_p(m1, m2);
  }
}

/// True when `new`, the xa-air-v-set-union of the set `old` (nil for empty) with another set, has more members than
/// `old`: a union contains `old`, so equal sizes mean equal sets and no key scan is needed.
[[nodiscard]] AlVal xa_air_v_set_grew_p(auto old, auto new_) {
  return (!(al_if(al_is_null(old), [&]() { return int64_t{0}; }, [&]() { return al_len(old); }) == al_if(al_is_null(new_), [&]() { return int64_t{0}; }, [&]() { return al_len(new_); })));
}

/// Pushes a block ID onto a dataflow worklist if not already queued, updating the membership map.
[[nodiscard]] AlVal xa_air_v_wl_push(auto b, auto wl, auto in_wl) {
  if (!(al_truthy(xa_sb_has_p(b, in_wl)))) {
    return al_cons(al_cons(b, wl), xa_sb_put(b, true, in_wl));
  } else {
    return al_cons(wl, in_wl);
  }
}

/// Enqueues a list of block IDs onto a deduplicated dataflow worklist.
[[nodiscard]] AlVal xa_air_v_wl_push_list(auto bs, auto wl, auto in_wl) {
  if (al_is_null(bs)) {
    return al_cons(wl, in_wl);
  } else {
    const auto p = xa_air_v_wl_push(al_head(bs), wl, in_wl);
    return xa_air_v_wl_push_list(al_tail(bs), al_head(p), al_tail(p));
  }
}

/// Initializes a deduplicated dataflow worklist and membership map from an ordered block list.
[[nodiscard]] AlVal xa_air_v_wl_init_loop(auto bs, auto wl, auto in_wl) {
  if (al_is_null(bs)) {
    return al_cons(al_reverse(wl), in_wl);
  } else {
    const auto b = al_head(bs);
    if (!(al_truthy(xa_sb_has_p(b, in_wl)))) {
      return xa_air_v_wl_init_loop(al_tail(bs), al_cons(b, wl), xa_sb_put(b, true, in_wl));
    } else {
      return xa_air_v_wl_init_loop(al_tail(bs), wl, in_wl);
    }
  }
}

/// Records unique SSA destination names of an instruction into a seen-set and ordered list.
[[nodiscard]] AlVal xa_air_v_collect_all_vars_dsts(auto dsts, auto seen, auto acc) {
  if (al_is_null(dsts)) {
    return al_cons(seen, acc);
  } else {
    const auto nm = xa_air_v_dst_name(al_head(dsts));
    if (!(al_truthy(xa_sb_has_p(nm, seen)))) {
      return xa_air_v_collect_all_vars_dsts(
        al_tail(dsts),
        xa_sb_put(nm, true, seen),
        al_cons(nm, acc)
      );
    } else {
      return xa_air_v_collect_all_vars_dsts(al_tail(dsts), seen, acc);
    }
  }
}

/// Records unique SSA parameter names into a seen-set and ordered list.
[[nodiscard]] AlVal xa_air_v_collect_all_vars_params(auto params, auto seen, auto acc) {
  if (al_is_null(params)) {
    return al_cons(seen, acc);
  } else {
    const auto nm = xa_air_v_param_name(al_head(params));
    if (!(al_truthy(xa_sb_has_p(nm, seen)))) {
      return xa_air_v_collect_all_vars_params(
        al_tail(params),
        xa_sb_put(nm, true, seen),
        al_cons(nm, acc)
      );
    } else {
      return xa_air_v_collect_all_vars_params(al_tail(params), seen, acc);
    }
  }
}

/// Collects unique SSA variable names defined across a block's instruction array.
[[nodiscard]] AlVal xa_air_v_collect_all_vars_insts(auto insts, auto i, auto n, auto seen, auto acc) {
  if (i >= n) {
    return al_cons(seen, acc);
  } else {
    const auto inst = xa_air_v_inst_at(insts, al_narrow<int64_t>(i));
    const auto res = xa_air_v_collect_all_vars_dsts(xa_air_inst_dsts(inst), seen, acc);
    return xa_air_v_collect_all_vars_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_head(res),
      al_tail(res)
    );
  }
}

/// Collects all SSA variable names defined across every block when valord is not pre-populated.
[[nodiscard]] AlVal xa_air_v_collect_all_vars_blks(auto blocks, auto b, auto nb, auto seen, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = xa_air_v_blk_at(blocks, al_narrow<int64_t>(b));
    const auto r1 = xa_air_v_collect_all_vars_params(xa_air_blk_params(blk), seen, acc);
    const auto insts = xa_air_blk_insts(blk);
    const auto r2 = xa_air_v_collect_all_vars_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      al_head(r1),
      al_tail(r1)
    );
    return xa_air_v_collect_all_vars_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_head(r2),
      al_tail(r2)
    );
  }
}

/// Returns the function's canonical SSA variable order, scanning blocks if valord is absent.
[[nodiscard]] AlVal xa_air_v_ordered_vars(auto fn) {
  const auto vo = xa_air_fn_valord(fn);
  if (!al_is_null(vo)) {
    return vo;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    return xa_air_v_collect_all_vars_blks(
      blocks,
      int64_t{0},
      xa_air_v_nblks(blocks),
      nullptr,
      nullptr
    );
  }
}

/// Looks up an SSA variable's metadata tuple (vid ty facts blk idx op) in valtbl (nil when absent or without a table).
[[nodiscard]] AlVal xa_air_v_val_entry(auto vname, auto valtbl) {
  if (al_is_null(valtbl)) {
    return nullptr;
  } else {
    return al_get(valtbl, vname);
  }
}

/// Looks up an SSA variable's declared AIR type from valtbl; nth already handles an absent entry.
[[nodiscard]] AlVal xa_air_v_val_type(auto vname, auto valtbl) {
  return al_nth(int64_t{1}, al_if(al_is_null(valtbl), [&]() { return nullptr; }, [&]() { return al_get(valtbl, vname); }));
}

/// Looks up an SSA variable's declared refinement facts from valtbl.
[[nodiscard]] AlVal xa_air_v_val_facts(auto vname, auto valtbl) {
  return al_nth(int64_t{2}, al_if(al_is_null(valtbl), [&]() { return nullptr; }, [&]() { return al_get(valtbl, vname); }));
}

/// Infers an operand's AIR type from valtbl for SSA vars or from immediate literal tags.
[[nodiscard]] AlVal xa_air_v_op_type(auto op, auto valtbl) {
  const auto tag = xa_air_v_op_tag(op);
  if (al_eq(tag, al_sym("var"))) {
    return xa_air_v_val_type(xa_air_v_op_arg1(op), valtbl);
  } else if (al_eq(tag, al_sym("imm-i"))) {
    return "i64";
  } else if (al_eq(tag, al_sym("imm-f"))) {
    return "f64";
  } else if (al_eq(tag, al_sym("imm-nil"))) {
    return "val";
  } else if (al_eq(tag, al_sym("imm-t"))) {
    return "val";
  } else if (al_eq(tag, al_sym("imm-sym"))) {
    return "val";
  } else if (al_eq(tag, al_sym("imm-str"))) {
    return "val";
  } else if (al_eq(tag, al_sym("imm-data"))) {
    return "val";
  } else {
    return nullptr;
  }
}

/// Tests whether a non-nil AIR type equals a given scalar type name.
[[nodiscard]] AlVal xa_air_v_type_is_p(auto ty, auto name) {
  return ((!al_is_null(ty)) && al_equal(al_str(ty), name));
}

/// Checks whether a static data kind represents a tagged heap `val` constant.
[[nodiscard]] AlVal xa_air_v_data_kind_val_p(auto kind) {
  return (al_equal(kind, "string") ||
    al_equal(kind, "bytes") ||
    al_equal(kind, "symbol") ||
    al_equal(kind, "bigint") ||
    al_equal(kind, "u8-vec") ||
    al_equal(kind, "i32-vec") ||
    al_equal(kind, "i64-vec") ||
    al_equal(kind, "pair") ||
    al_equal(kind, "vec") ||
    al_equal(kind, "map"));
}

/// Checks whether an operand evaluates to a tagged `val`, resolving `imm-data` via the module data-kind map.
[[nodiscard]] AlVal xa_air_v_op_is_val_p(auto op, auto valtbl, auto data_map) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("imm-data"))) {
    const auto kind = xa_sb_get_val(xa_air_v_op_arg1(op), data_map);
    return xa_air_v_data_kind_val_p(kind);
  } else {
    return xa_air_v_type_is_p(xa_air_v_op_type(op, valtbl), "val");
  }
}

/// Tests whether a type is one of the unboxed raw integer types (i8, i16, i32, i64).
[[nodiscard]] AlVal xa_air_v_raw_int_type_p(auto ty) {
  const auto s = [&]() -> AlVal {
    if (al_is_str(ty)) {
      return ty;
    } else if (al_is_sym(ty)) {
      return al_str(ty);
    } else {
      return "";
    }
  }();
  return (al_equal(s, "i64") || al_equal(s, "i32") || al_equal(s, "i16") || al_equal(s, "i8"));
}

/// Tests whether a type is an unboxed scalar float type (f32 or f64).
[[nodiscard]] AlVal xa_air_v_float_type_p(auto ty) {
  const auto s = [&]() -> AlVal {
    if (al_is_str(ty)) {
      return ty;
    } else if (al_is_sym(ty)) {
      return al_str(ty);
    } else {
      return "";
    }
  }();
  return (al_equal(s, "f64") || al_equal(s, "f32"));
}

/// Tests whether a type is a structured (vec elem lanes) SIMD vector type.
[[nodiscard]] AlVal xa_air_v_vec_type_p(auto ty) {
  return (al_is_pair(ty) &&
    al_equal(al_head(ty), al_sym("vec")) &&
    al_is_pair(al_tail(ty)) &&
    al_is_pair(al_tail(al_tail(ty))));
}

/// Identifies the signed-dot and FP16 conversion ops that use the W13-D operand shape checks.
[[nodiscard]] bool xa_air_v_typing_w13_op_p(auto opstr) {
  return (al_equal(opstr, "v.sdot") ||
    al_equal(opstr, "v.f16.widen") ||
    al_equal(opstr, "v.f16.narrow") ||
    al_equal(opstr, "l.f16.widen") ||
    al_equal(opstr, "l.f16.narrow"));
}

/// True when `ty` is exactly the vector type `(vec EL N)`.
[[nodiscard]] bool xa_air_v_vec_shape_p(auto ty, std::string el, int64_t n) {
  return (al_truthy(xa_air_v_vec_type_p(ty)) &&
    al_equal(al_str(al_nth(int64_t{1}, ty)), el) &&
    al_equal(al_nth(int64_t{2}, ty), n));
}

/// Operand and result types of the W13-D ops (Section 8.1): `v.sdot` into `(vec i32 4)` from i16x8 or i8x16 pairs,
/// the f16 widen/narrow lane forms between `(vec i16 8)` and `(vec f32 4)`, and the scalar `i64` <-> `f32` forms.
[[nodiscard]] AlVal xa_air_v_check_inst_typing_w13(auto inst, auto valtbl, auto fn_name, auto blk_name, auto errs) {
  const auto opstr = al_str(xa_air_inst_op(inst));
  const auto args = xa_air_inst_args(inst);
  const auto dsts = xa_air_inst_dsts(inst);
  const auto src = xa_air_inst_src(inst);
  const auto d0ty = al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return xa_air_v_param_type(al_head(dsts)); }, [&]() { return nullptr; });
  const auto nargs = xa_list_len(args);
  const auto t0 = al_if((nargs >= int64_t{1}), [&]() { return xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl); }, [&]() { return nullptr; });
  const auto t1 = al_if((nargs >= int64_t{2}), [&]() { return xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl); }, [&]() { return nullptr; });
  const auto t2 = al_if((nargs >= int64_t{3}), [&]() { return xa_air_v_op_type(al_nth(int64_t{2}, args), valtbl); }, [&]() { return nullptr; });
  const auto ok = [&]() -> AlVal {
    if (al_equal(opstr, "v.sdot")) {
      return al_and(
        (nargs == int64_t{3}),
        [&]() -> AlVal {
          return al_and(
            xa_air_v_vec_shape_p(d0ty, "i32", int64_t{4}),
            [&]() -> AlVal {
              return al_and(
                xa_air_v_vec_shape_p(t0, "i32", int64_t{4}),
                [&]() -> AlVal {
                  return al_or(
                    (xa_air_v_vec_shape_p(t1, "i16", int64_t{8}) && xa_air_v_vec_shape_p(t2, "i16", int64_t{8})),
                    [&]() -> AlVal {
                      return (xa_air_v_vec_shape_p(t1, "i8", int64_t{16}) && xa_air_v_vec_shape_p(t2, "i8", int64_t{16}));
                    }
                  );
                }
              );
            }
          );
        }
      );
    } else if (al_equal(opstr, "v.f16.widen")) {
      const auto h = al_nth(int64_t{1}, args);
      return ((nargs == int64_t{2}) &&
        xa_air_v_vec_shape_p(d0ty, "f32", int64_t{4}) &&
        xa_air_v_vec_shape_p(t0, "i16", int64_t{8}) &&
        al_eq(xa_air_v_op_tag(h), al_sym("imm-i")) &&
        (al_equal(xa_air_v_op_arg1(h), int64_t{0}) || al_equal(xa_air_v_op_arg1(h), int64_t{1})));
    } else if (al_equal(opstr, "v.f16.narrow")) {
      return ((nargs == int64_t{2}) &&
        xa_air_v_vec_shape_p(d0ty, "i16", int64_t{8}) &&
        xa_air_v_vec_shape_p(t0, "f32", int64_t{4}) &&
        xa_air_v_vec_shape_p(t1, "f32", int64_t{4}));
    } else if (al_equal(opstr, "l.f16.widen")) {
      return al_and(
        (nargs == int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            xa_air_v_type_is_p(d0ty, "f32"),
            [&]() -> AlVal {
              return xa_air_v_type_is_p(t0, "i64");
            }
          );
        }
      );
    } else {
      return al_and(
        (nargs == int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            xa_air_v_type_is_p(d0ty, "i64"),
            [&]() -> AlVal {
              return xa_air_v_type_is_p(t0, "f32");
            }
          );
        }
      );
    }
  }();
  if (al_truthy(ok)) {
    return errs;
  } else {
    return xa_air_v_push_err(
      al_narrow<XaAirStrList>(errs),
      fn_name,
      blk_name,
      src,
      al_cat(opstr, " has invalid operand or result types")
    );
  }
}

/// Whether a `v.extract` sub-vector result is 4, 8 or 16 bytes (the part sizes both backends move as one unit).
[[nodiscard]] AlVal xa_air_v_extract_part_bytes_ok_p(auto vty) {
  const auto ety = al_str(al_nth(int64_t{1}, vty));
  const auto eb = [&]() -> AlVal {
    if (al_equal(ety, "i8") || al_equal(ety, "u8")) {
      return int64_t{1};
    } else if (al_equal(ety, "i16")) {
      return int64_t{2};
    } else if (al_equal(ety, "i32") || al_equal(ety, "f32")) {
      return int64_t{4};
    } else {
      return int64_t{8};
    }
  }();
  const auto nb = (eb * al_nth(int64_t{2}, vty));
  return ((nb == int64_t{4}) || (nb == int64_t{8}) || (nb == int64_t{16}));
}

/// Tests whether a type belongs to the FP/SIMD register class (scalar float or vector).
[[nodiscard]] AlVal xa_air_v_fp_type_p(auto ty) {
  return al_or(xa_air_v_float_type_p(ty), [&]() -> AlVal { return xa_air_v_vec_type_p(ty); });
}

/// Enforces the ABI limit of at most 8 GPR-class and 8 FP-class multi-value returns.
[[nodiscard]] AlVal xa_air_v_check_mv_counts(auto gcnt, auto fcnt, auto ctx, auto fn_name, auto blk_name, auto src, auto errs) {
  const auto e1 = [&]() -> AlVal {
    if (gcnt > int64_t{8}) {
      return xa_air_v_push_err(
        al_narrow<XaAirStrList>(errs),
        fn_name,
        blk_name,
        src,
        xa_cat4(ctx, " exceeds max 8 GPR-class return values (got ", al_str(gcnt), ")")
      );
    } else {
      return errs;
    }
  }();
  if (fcnt > int64_t{8}) {
    return xa_air_v_push_err(
      e1,
      fn_name,
      blk_name,
      src,
      xa_cat4(ctx, " exceeds max 8 FP-class return values (got ", al_str(fcnt), ")")
    );
  } else {
    return e1;
  }
}

/// Tallies GPR-class vs. FP-class return slots across a function's return type signature.
[[nodiscard]] AlVal xa_air_v_count_mv_types(auto tys, auto gcnt, auto fcnt) {
  if (al_is_null(tys)) {
    return al_cons(gcnt, fcnt);
  } else if (al_truthy(xa_air_v_fp_type_p(al_head(tys)))) {
    return xa_air_v_count_mv_types(al_tail(tys), gcnt, al_fx_add(fcnt, int64_t{1}));
  } else {
    return xa_air_v_count_mv_types(al_tail(tys), al_fx_add(gcnt, int64_t{1}), fcnt);
  }
}

/// Tallies GPR-class vs. FP-class return slots across the operands of a ret terminator.
[[nodiscard]] AlVal xa_air_v_count_mv_ops(auto ops, auto valtbl, auto gcnt, auto fcnt) {
  if (al_is_null(ops)) {
    return al_cons(gcnt, fcnt);
  } else {
    const auto ty = xa_air_v_op_type(al_head(ops), valtbl);
    if (al_truthy(xa_air_v_fp_type_p(ty))) {
      return xa_air_v_count_mv_ops(al_tail(ops), valtbl, gcnt, al_fx_add(fcnt, int64_t{1}));
    } else {
      return xa_air_v_count_mv_ops(al_tail(ops), valtbl, al_fx_add(gcnt, int64_t{1}), fcnt);
    }
  }
}

/// Tallies GPR-class vs. FP-class return slots across the destinations of a multi-value call.
[[nodiscard]] AlVal xa_air_v_count_mv_dsts(auto dsts, auto gcnt, auto fcnt) {
  if (al_is_null(dsts)) {
    return al_cons(gcnt, fcnt);
  } else {
    const auto ty = xa_air_v_param_type(al_head(dsts));
    if (al_truthy(xa_air_v_fp_type_p(ty))) {
      return xa_air_v_count_mv_dsts(al_tail(dsts), gcnt, al_fx_add(fcnt, int64_t{1}));
    } else {
      return xa_air_v_count_mv_dsts(al_tail(dsts), al_fx_add(gcnt, int64_t{1}), fcnt);
    }
  }
}

/// Counts overflow qwords spilled into TC extra-args beyond 6 GPR and 8 XMM parameter registers.
[[nodiscard]] AlVal xa_air_v_extra_qwords_params(auto params, auto gidx, auto fidx, auto eidx) {
  if (al_is_null(params)) {
    return eidx;
  } else {
    const auto ty = xa_air_v_param_type(al_head(params));
    if (al_truthy(xa_air_v_vec_type_p(ty))) {
      if (fidx < int64_t{8}) {
        return xa_air_v_extra_qwords_params(al_tail(params), gidx, al_fx_add(fidx, int64_t{1}), eidx);
      } else {
        return xa_air_v_extra_qwords_params(
          al_tail(params),
          gidx,
          al_fx_add(fidx, int64_t{1}),
          al_fx_add(eidx, int64_t{2})
        );
      }
    } else if (al_truthy(xa_air_v_float_type_p(ty))) {
      if (fidx < int64_t{8}) {
        return xa_air_v_extra_qwords_params(al_tail(params), gidx, al_fx_add(fidx, int64_t{1}), eidx);
      } else {
        return xa_air_v_extra_qwords_params(
          al_tail(params),
          gidx,
          al_fx_add(fidx, int64_t{1}),
          al_fx_add(eidx, int64_t{1})
        );
      }
    } else if (gidx < int64_t{6}) {
      return xa_air_v_extra_qwords_params(al_tail(params), al_fx_add(gidx, int64_t{1}), fidx, eidx);
    } else {
      return xa_air_v_extra_qwords_params(
        al_tail(params),
        al_fx_add(gidx, int64_t{1}),
        fidx,
        al_fx_add(eidx, int64_t{1})
      );
    }
  }
}

/// Counts overflow qwords needed in TC extra-args for a call site's argument operands.
[[nodiscard]] AlVal xa_air_v_extra_qwords_ops(auto ops, auto valtbl, auto gidx, auto fidx, auto eidx) {
  if (al_is_null(ops)) {
    return eidx;
  } else {
    const auto ty = xa_air_v_op_type(al_head(ops), valtbl);
    if (al_truthy(xa_air_v_vec_type_p(ty))) {
      if (fidx < int64_t{8}) {
        return xa_air_v_extra_qwords_ops(al_tail(ops), valtbl, gidx, al_fx_add(fidx, int64_t{1}), eidx);
      } else {
        return xa_air_v_extra_qwords_ops(
          al_tail(ops),
          valtbl,
          gidx,
          al_fx_add(fidx, int64_t{1}),
          al_fx_add(eidx, int64_t{2})
        );
      }
    } else if (al_truthy(xa_air_v_float_type_p(ty))) {
      if (fidx < int64_t{8}) {
        return xa_air_v_extra_qwords_ops(al_tail(ops), valtbl, gidx, al_fx_add(fidx, int64_t{1}), eidx);
      } else {
        return xa_air_v_extra_qwords_ops(
          al_tail(ops),
          valtbl,
          gidx,
          al_fx_add(fidx, int64_t{1}),
          al_fx_add(eidx, int64_t{1})
        );
      }
    } else if (gidx < int64_t{6}) {
      return xa_air_v_extra_qwords_ops(al_tail(ops), valtbl, al_fx_add(gidx, int64_t{1}), fidx, eidx);
    } else {
      return xa_air_v_extra_qwords_ops(
        al_tail(ops),
        valtbl,
        al_fx_add(gidx, int64_t{1}),
        fidx,
        al_fx_add(eidx, int64_t{1})
      );
    }
  }
}

/// Verifies that overflow call arguments fit within the 1024-qword TC extra-args buffer.
[[nodiscard]] AlVal xa_air_v_check_extra_args(auto eidx, auto ctx, auto fn_name, auto blk_name, auto src, auto errs) {
  if (eidx > int64_t{1024}) {
    return xa_air_v_push_err(
      al_narrow<XaAirStrList>(errs),
      fn_name,
      blk_name,
      src,
      al_cat(ctx, ": Too many call arguments (max 1030; extra-args exceeds 1024 qwords)")
    );
  } else {
    return errs;
  }
}

/// Extracts all referenced SSA variable names from operands, descending into blk-ref and sw-arm args.
[[nodiscard]] AlVal xa_air_v_collect_vars_wl(auto wl, auto acc) {
  if (al_is_null(wl)) {
    return al_reverse(acc);
  } else {
    const auto op = al_head(wl);
    const auto rem = al_tail(wl);
    const auto tag = xa_air_v_op_tag(op);
    if (al_eq(tag, al_sym("var"))) {
      return xa_air_v_collect_vars_wl(rem, al_cons(xa_air_v_op_arg1(op), acc));
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_air_v_collect_vars_wl(xa_append_fast(xa_air_v_op_arg2(op), rem), acc);
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      const auto bref = xa_air_v_op_arg2(op);
      if (al_eq(xa_air_v_op_tag(bref), al_sym("blk-ref"))) {
        return xa_air_v_collect_vars_wl(xa_append_fast(xa_air_v_op_arg2(bref), rem), acc);
      } else {
        return xa_air_v_collect_vars_wl(rem, acc);
      }
    } else {
      return xa_air_v_collect_vars_wl(rem, acc);
    }
  }
}

/// Returns all SSA variable names read by an instruction's operands.
[[nodiscard]] AlVal xa_air_v_inst_vars(auto inst) {
  return xa_air_v_collect_vars_wl(xa_air_inst_args(inst), nullptr);
}

/// Returns all SSA variable names read by a block terminator's operands and branch arguments.
[[nodiscard]] AlVal xa_air_v_term_vars(auto term) {
  return xa_air_v_collect_vars_wl(xa_air_term_args(term), nullptr);
}

/// Extracts the flags bitmask (field 5) from an xa-air-op-info descriptor.
[[nodiscard]] AlVal xa_air_v_op_flags(auto info) {
  if (al_is_pair(info)) {
    const auto t5 = al_tail(al_tail(al_tail(al_tail(al_tail(info)))));
    if (al_is_pair(t5)) {
      return al_head(t5);
    } else {
      return int64_t{0};
    }
  } else {
    return int64_t{0};
  }
}

/// Extracts the default effect bitmask (field 4) from an xa-air-op-info descriptor.
[[nodiscard]] AlVal xa_air_v_op_eff(auto info) {
  if (al_is_pair(info)) {
    const auto t4 = al_tail(al_tail(al_tail(al_tail(info))));
    if (al_is_pair(t4)) {
      return al_head(t4);
    } else {
      return int64_t{0};
    }
  } else {
    return int64_t{0};
  }
}

/// Extracts an optional extra capability tag (field 6) from an op descriptor if present.
[[nodiscard]] AlVal xa_air_v_op_extra_cap(auto info) {
  if (al_is_pair(info)) {
    const auto t5 = al_tail(al_tail(al_tail(al_tail(al_tail(info)))));
    if (al_is_pair(t5) && al_is_pair(al_tail(t5))) {
      return al_head(al_tail(t5));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Extracts the target function or runtime symbol name from the leading argument of a call op.
[[nodiscard]] AlVal xa_air_v_callee_name(auto args) {
  if (al_is_null(args)) {
    return nullptr;
  } else {
    const auto a0 = al_head(args);
    const auto tag = xa_air_v_op_tag(a0);
    if (al_eq(tag, al_sym("imm-sym")) || al_eq(tag, al_sym("imm-str"))) {
      return al_str(xa_air_v_op_arg1(a0));
    } else if (al_is_str(a0)) {
      return a0;
    } else if (al_is_sym(a0)) {
      return al_str(a0);
    } else {
      return nullptr;
    }
  }
}

/// Tests whether an opcode is a direct function call or tailcall (call, call.u, tailcall, tailcall.u).
[[nodiscard]] AlVal xa_air_v_call_op_p(auto opstr) {
  return (al_equal(opstr, "call") ||
    al_equal(opstr, "call.u") ||
    al_equal(opstr, "tailcall") ||
    al_equal(opstr, "tailcall.u"));
}

/// Module function an op charges at its effective mask: a direct call's callee, or the module function an h.clo.new
/// packs (xa-air-v-clo-local) other than a (dyn Trait) thunk (whose packing charges nothing); nil for anything else.
[[nodiscard]] AlVal xa_air_v_eff_dep(auto opstr, auto args, auto fn_map) {
  const auto clo = al_equal(opstr, "h.clo.new");
  const auto cn = al_if((al_truthy(clo) || al_truthy(xa_air_v_call_op_p(opstr))), [&]() { return xa_air_v_callee_name(args); }, [&]() { return nullptr; });
  if (al_is_str(cn) &&
    (!(al_truthy(clo) && al_truthy(xa_air_v_dyn_thunk_p(cn)))) &&
    (!(al_is_null(al_if(al_truthy(clo), [&]() { return xa_air_v_clo_local(cn, fn_map); }, [&]() { return xa_sb_get_val(cn, fn_map); }))))) {
    return cn;
  } else {
    return nullptr;
  }
}

/// True for an h.clo.new target name that never denotes a module function: a `__xa_b_*` builtin alias, which every
/// backend resolves to the builtin's closure first, or an `__acr_b_*` ACR builtin closure, which the ACR backends' label
/// map (xa-acr-all-bclo-fn-lbls) binds over any module function of that name.
[[nodiscard]] AlVal xa_air_v_clo_builtin_name_p(auto name) {
  return (al_string_eq_at(name, int64_t{0}, "__xa_b_") ||
    al_string_eq_at(name, int64_t{0}, "__acr_b_"));
}

/// Module function record an h.clo.new of `name` packs, resolved as the backends' closure labels are: nil for a builtin
/// closure name (xa-air-v-clo-builtin-name-p), even when a module function has that name.
[[nodiscard]] AlVal xa_air_v_clo_local(auto name, auto fn_map) {
  if (al_is_str(name) && (!al_truthy(xa_air_v_clo_builtin_name_p(name)))) {
    return xa_sb_get_val(name, fn_map);
  } else {
    return nullptr;
  }
}

/// Compiler-validated sibling signature `(arity rets caps)` an h.clo.new of `name` packs when it names neither a module
/// function nor a builtin closure, or nil.
[[nodiscard]] AlVal xa_air_v_clo_ext(auto name, auto fn_map) {
  if (al_is_str(name) &&
    (!al_truthy(xa_air_v_clo_builtin_name_p(name))) &&
    al_is_null(xa_sb_get_val(name, fn_map))) {
    return xa_sb_get_val(name, xa_sb_get_val(al_sym("xa-verify-extern-sigs"), fn_map));
  } else {
    return nullptr;
  }
}

/// True when `nm` is a compiler-generated `(dyn Trait)` vtable thunk (`__xat_dyn_*`): user source cannot name it,
/// and packing a dyn value does not charge the thunk's capabilities (each dyn method call charges its own effects).
[[nodiscard]] AlVal xa_air_v_dyn_thunk_p(auto nm) {
  return (al_is_str(nm) &&
    (al_len(nm) > int64_t{10}) &&
    al_equal(al_sub(nm, int64_t{0}, int64_t{10}), "__xat_dyn_"));
}

/// True for a capability mask, a fixnum in 0..1023.
[[nodiscard]] AlVal xa_air_v_cap_mask_p(auto m) {
  return (al_is_int(m) && (m >= int64_t{0}) && (m <= int64_t{1023}));
}

/// Declared caps of the module function an h.clo.new charges at its effective mask (xa-air-v-eff-dep): the lowering
/// copies them onto the op's (cap ...) / (caps ...) attrs, so those attrs may name them too; 0 for any other op.
[[nodiscard]] AlVal xa_air_v_clo_decl_mask(auto opstr, auto args, auto fn_map) {
  const auto dep = al_if(al_equal(opstr, "h.clo.new"), [&]() { return xa_air_v_eff_dep(opstr, args, fn_map); }, [&]() { return nullptr; });
  const auto d = al_if(al_is_null(dep), [&]() { return nullptr; }, [&]() { return xa_air_fn_caps(xa_sb_get_val(dep, fn_map)); });
  if (al_truthy(xa_air_v_cap_mask_p(d))) {
    return d;
  } else {
    return int64_t{0};
  }
}

/// Capabilities an op's (cap ...) / (caps ...) attrs may name: the function's own, plus, once the module's effective
/// masks are attached to `fn-map`, the declared caps of the module function an h.clo.new packs (xa-air-v-clo-decl-mask).
/// Unknown names and bits beyond both still fail, and the target's effective mask is charged separately.
[[nodiscard]] AlVal xa_air_v_attr_allowed(auto opstr, auto args, auto fn_caps, auto fn_map) {
  if (al_equal(opstr, "h.clo.new") &&
    al_truthy(xa_air_v_cap_mask_p(fn_caps)) &&
    (!(al_is_null(xa_sb_get_val(al_sym("xa-verify-eff-caps"), fn_map))))) {
    return (fn_caps | xa_air_v_clo_decl_mask(opstr, args, fn_map));
  } else {
    return fn_caps;
  }
}

/// Bits of the mask `req` that `allowed` does not grant (fs-rw also granting fs-ro, as xa-air-cap-allowed-p reads it).
[[nodiscard]] AlVal xa_air_v_cap_minus(auto req, auto allowed) {
  return al_fx_sub(req, (req & al_if(((allowed & int64_t{4}) == int64_t{0}), [&]() { return allowed; }, [&]() { return (allowed | int64_t{2}); })));
}

/// The function map a module's functions are verified against, with an unprivileged module's effective capability masks
/// (xa-air-v-eff-caps-map) attached; every module-level verifier entry builds it this way, so they agree.
[[nodiscard]] AlVal xa_air_v_attach_eff_caps(auto funcs, auto fn_map, auto priv_p) {
  if (al_truthy(priv_p)) {
    return fn_map;
  } else {
    return al_put(fn_map, al_sym("xa-verify-eff-caps"), xa_air_v_eff_caps_map(funcs, fn_map));
  }
}

/// Mask a capability requirement charges (nil, a mask, a name or a list of them) OR'ed onto `acc`.
[[nodiscard]] AlVal xa_air_v_req_mask(auto req, auto acc) {
  if (al_is_null(req)) {
    return acc;
  } else if (al_is_pair(req)) {
    return xa_air_v_req_mask(al_tail(req), (acc | xa_air_v_cap_atom_mask(al_head(req))));
  } else {
    return (acc | xa_air_v_cap_atom_mask(req));
  }
}

/// Mask one capability (a mask or a name) charges; an unknown name or a nested list, which the verifier's own check
/// rejects, charges all 10 bits.
[[nodiscard]] AlVal xa_air_v_cap_atom_mask(auto r) {
  if (al_is_int(r)) {
    return r;
  } else if (al_is_pair(r)) {
    return int64_t{1023};
  } else {
    const auto b = xa_air_cap_bit(al_str(r));
    if (b == int64_t{0}) {
      return int64_t{1023};
    } else {
      return b;
    }
  }
}

/// Mask of the (cap ...) / (caps ...) attrs of an op, as the AIR verifier checks them, OR'ed onto `acc`.
[[nodiscard]] AlVal xa_air_v_attrs_req_mask(auto attrs, auto acc) {
  if (al_is_null(attrs)) {
    return acc;
  } else {
    const auto a = al_head(attrs);
    return xa_air_v_attrs_req_mask(
      al_tail(attrs),
      [&]() -> AlVal {
        if (!al_is_pair(a)) {
          return acc;
        } else if (al_equal(al_str(al_head(a)), "cap") && al_is_pair(al_tail(a))) {
          return xa_air_v_req_mask(al_nth(int64_t{1}, a), acc);
        } else if (al_equal(al_str(al_head(a)), "caps")) {
          return xa_air_v_req_mask(al_tail(a), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Seed map of xa-air-v-eff-fp: the name of each `(name own . deps)` summary of `ss` to its own mask (OR'ed when a
/// name repeats).
[[nodiscard]] AlVal xa_air_v_eff_seed(auto ss, auto em) {
  if (al_is_null(ss)) {
    return em;
  } else {
    const auto s = al_head(ss);
    return xa_air_v_eff_seed(
      al_tail(ss),
      al_put(em, al_head(s), (al_if(al_has(em, al_head(s)), [&]() { return al_get(em, al_head(s)); }, [&]() { return int64_t{0}; }) | al_nth(int64_t{1}, s)))
    );
  }
}

/// Least fixpoint of the capability summaries `ss` from the seed `em`: each mask grows by its dependencies' masks until a
/// sweep changes none (masks only grow, so it ends); an unknown dependency charges all 10 bits.
[[nodiscard]] AlVal xa_air_v_eff_fp(auto ss, auto em) {
  const auto r = xa_air_v_eff_sweep(ss, em, nullptr);
  if (al_truthy(al_tail(r))) {
    return xa_air_v_eff_fp(ss, al_head(r));
  } else {
    return al_head(r);
  }
}

/// One sweep of xa-air-v-eff-fp over `ss`, returning `(em . changed)`.
[[nodiscard]] AlVal xa_air_v_eff_sweep(auto ss, auto em, auto chg) {
  if (al_is_null(ss)) {
    return al_cons(em, chg);
  } else {
    const auto s = al_head(ss);
    const auto old = al_get(em, al_head(s));
    const auto new_ = xa_air_v_eff_deps_or(al_tail(al_tail(s)), em, old);
    if (new_ == old) {
      return xa_air_v_eff_sweep(al_tail(ss), em, chg);
    } else {
      return xa_air_v_eff_sweep(al_tail(ss), al_put(em, al_head(s), new_), true);
    }
  }
}

/// `acc` OR'ed with the masks in `em` of the names `deps`.
[[nodiscard]] AlVal xa_air_v_eff_deps_or(auto deps, auto em, auto acc) {
  if (al_is_null(deps)) {
    return acc;
  } else {
    return xa_air_v_eff_deps_or(
      al_tail(deps),
      em,
      (acc | al_if(al_has(em, al_head(deps)), [&]() { return al_get(em, al_head(deps)); }, [&]() { return int64_t{1023}; }))
    );
  }
}

/// `(name own . deps)` summaries of `funcs` onto `acc`: own is the body's charges plus the declared !dyn, or the declared
/// caps alone (every bit when not a mask) for a body with a direct call out of the module.
[[nodiscard]] AlVal xa_air_v_eff_summs(auto funcs, auto fn_map, auto acc) {
  if (al_is_null(funcs)) {
    return acc;
  } else {
    const auto f = al_head(funcs);
    const auto d = xa_air_fn_caps(f);
    const auto bs = xa_air_fn_blocks(f);
    const auto s = [&]() -> AlVal {
      if (al_is_int(d)) {
        return xa_air_v_eff_blks(
          bs,
          int64_t{0},
          xa_air_v_nblks(bs),
          fn_map,
          al_cons((d & int64_t{256}), nullptr)
        );
      } else {
        return al_sym("unk");
      }
    }();
    return xa_air_v_eff_summs(
      al_tail(funcs),
      fn_map,
      al_cons(al_cons(xa_air_fn_name(f), al_if(al_eq(s, al_sym("unk")), [&]() { return al_list(al_if(al_is_int(d), [&]() { return d; }, [&]() { return int64_t{1023}; })); }, [&]() { return s; })), acc)
    );
  }
}

/// Effective capability masks (name -> mask) of `funcs`, the least fixpoint the frontend's transitive inference
/// (xa-fncap-fp-loop) computes: calling or packing a function that declares more than it uses needs only what it uses.
[[nodiscard]] AlVal xa_air_v_eff_caps_map(auto funcs, auto fn_map) {
  const auto ss = xa_air_v_eff_summs(funcs, fn_map, nullptr);
  return xa_air_v_eff_fp(ss, xa_air_v_eff_seed(ss, AlMap{}));
}

/// Capability mask a call or closure of module function `name` (record `f`) needs: its effective mask when the module's
/// xa-air-v-eff-caps-map is attached to `fn-map`, else its declared caps.
[[nodiscard]] AlVal xa_air_v_fn_eff_caps(auto name, auto f, auto fn_map) {
  const auto em = xa_sb_get_val(al_sym("xa-verify-eff-caps"), fn_map);
  const auto m = al_if(((!al_is_null(em)) && al_has(em, name)), [&]() { return al_get(em, name); }, [&]() { return nullptr; });
  if (al_is_int(m)) {
    return m;
  } else {
    return xa_air_fn_caps(f);
  }
}

/// Tests whether an instruction opcode is any non-tail call (call, call.u, call.clo, call.rt, call.ext, call.ext.raw, h.mv.call).
[[nodiscard]] AlVal xa_air_v_any_call_op_p(auto opstr) {
  return (al_equal(opstr, "call") ||
    al_equal(opstr, "call.u") ||
    al_equal(opstr, "call.clo") ||
    al_equal(opstr, "call.rt") ||
    al_equal(opstr, "call.ext") ||
    al_equal(opstr, "call.ext.raw") ||
    al_equal(opstr, "h.mv.call"));
}

/// Tests whether a terminator opcode is any tailcall variant.
[[nodiscard]] AlVal xa_air_v_tailcall_op_p(auto opstr) {
  return (al_equal(opstr, "tailcall") ||
    al_equal(opstr, "tailcall.u") ||
    al_equal(opstr, "tailcall.clo") ||
    al_equal(opstr, "tailcall.rt"));
}

/// Extracts and ORs numeric (eff ...)/(effects ...) override masks from an instruction's attributes.
[[nodiscard]] AlVal xa_air_v_attr_eff_mask(auto attrs, auto acc, auto found_p) {
  if (al_is_null(attrs)) {
    return al_cons(found_p, acc);
  } else {
    const auto a = al_head(attrs);
    if (al_is_pair(a) &&
      (al_equal(al_str(al_head(a)), "eff") || al_equal(al_str(al_head(a)), "effects")) &&
      al_is_pair(al_tail(a))) {
      const auto v = al_nth(int64_t{1}, a);
      if (al_is_int(v)) {
        return xa_air_v_attr_eff_mask(al_tail(attrs), (acc | v), true);
      } else {
        return xa_air_v_attr_eff_mask(al_tail(attrs), acc, found_p);
      }
    } else {
      return xa_air_v_attr_eff_mask(al_tail(attrs), acc, found_p);
    }
  }
}

/// Shares the safepoint rules with callers that have already decoded the opcode flags.
[[nodiscard]] AlVal xa_air_v_safepoint_op_p(auto inst, auto opstr, auto flags, auto fn_map, auto priv_p) {
  if (al_equal(opstr, "call") || al_equal(opstr, "call.u")) {
    const auto cname = xa_air_v_callee_name(xa_air_inst_args(inst));
    const auto callee = al_if(al_is_null(cname), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(cname, fn_map); });
    if (al_is_null(callee)) {
      return true;
    } else {
      const auto ceff = xa_air_fn_effects(callee);
      return al_and(
        (!al_is_null(ceff)),
        [&]() -> AlVal {
          return ((!((ceff & int64_t{28}) == int64_t{0})) ||
            xa_air_v_has_attr_p(xa_air_inst_attrs(inst), "safepoint"));
        }
      );
    }
  } else if (al_equal(opstr, "call.clo") || al_equal(opstr, "h.mv.call")) {
    return true;
  } else if (al_equal(opstr, "call.ext")) {
    return true;
  } else if (al_equal(opstr, "call.ext.raw")) {
    return nullptr;
  } else if (al_equal(opstr, "call.rt")) {
    if (al_is_null(priv_p)) {
      return true;
    } else {
      const auto attrs = xa_air_inst_attrs(inst);
      const auto ng = xa_air_v_get_attr(attrs, "nogc");
      return (!((!al_is_null(ng)) &&
        (!al_is_null(al_tail(ng))) &&
        ((al_tail(xa_air_v_attr_eff_mask(attrs, int64_t{0}, nullptr)) & int64_t{28}) == int64_t{0}) &&
        al_is_null(xa_air_v_has_attr_p(attrs, "safepoint"))));
    }
  } else if (al_equal(opstr, "l.alloc") || al_equal(opstr, "l.alloc.fill")) {
    return true;
  } else {
    return ((!((flags & int64_t{65}) == int64_t{0})) || al_equal(opstr, "h.arena.exit"));
  }
}

/// Determines whether an instruction can trigger GC, honoring callee effects and privileged nogc attrs.
[[nodiscard]] AlVal xa_air_v_is_safepoint_p(auto inst, auto fn_map, auto priv_p) {
  const auto op = xa_air_inst_op(inst);
  return xa_air_v_safepoint_op_p(
    inst,
    al_str(op),
    xa_air_v_op_flags(xa_air_op_info(op)),
    fn_map,
    priv_p
  );
}

/// Determines whether the opcode or its attributes consume a unique operand in place.
[[nodiscard]] AlVal xa_air_v_consuming_op_p(auto opstr, auto flags, auto attrs) {
  return al_or(
    (!((flags & int64_t{2}) == int64_t{0})),
    [&]() -> AlVal {
      return al_or(
        al_equal(opstr, "h.vec.set.reuse"),
        [&]() -> AlVal {
          return al_or(
            al_equal(opstr, "h.map.put.reuse"),
            [&]() -> AlVal {
              return al_or(
                al_equal(opstr, "h.rev.reuse"),
                [&]() -> AlVal {
                  return al_and(
                    (!al_is_null(attrs)),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto rattr = xa_air_v_get_attr(al_narrow<std::vector<AlVal>>(attrs), "reuse");
                        return (((!al_is_null(rattr)) && (!al_is_null(al_tail(rattr)))) ||
                          xa_air_v_in_list_p(std::string("reuse"), attrs) ||
                          xa_air_v_in_list_p(al_sym("reuse"), attrs));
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

/// Determines whether an instruction consumes a unique operand in place (reuse flag, op, or attr).
[[nodiscard]] AlVal xa_air_v_is_consuming_p(auto inst) {
  const auto op = xa_air_inst_op(inst);
  return xa_air_v_consuming_op_p(
    al_str(op),
    xa_air_v_op_flags(xa_air_op_info(op)),
    xa_air_inst_attrs(inst)
  );
}

/// For an SSA value defined by h.refine, returns (parent-var . refined-fact) for refinement-chain walks.
[[nodiscard]] AlVal xa_air_v_refine_info(auto vname, auto valtbl, auto blocks) {
  const auto ve = xa_air_v_val_entry(vname, valtbl);
  if (al_is_null(ve)) {
    return nullptr;
  } else {
    const auto def_op = al_str(al_nth(int64_t{5}, ve));
    const auto def_blk = al_nth(int64_t{3}, ve);
    const auto def_idx = al_nth(int64_t{4}, ve);
    if (al_equal(def_op, "h.refine") && (def_blk >= int64_t{0}) && (def_idx >= int64_t{0})) {
      const auto blk = xa_air_v_blk_at(blocks, def_blk);
      const auto inst = xa_air_v_inst_at(xa_air_blk_insts(blk), def_idx);
      const auto args = xa_air_inst_args(inst);
      const auto p_op = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
      const auto f_op = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
      const auto pname = al_if(al_eq(xa_air_v_op_tag(p_op), al_sym("var")), [&]() { return xa_air_v_op_arg1(p_op); }, [&]() { return nullptr; });
      const auto rfact = al_if(al_eq(xa_air_v_op_tag(f_op), al_sym("imm-fact")), [&]() { return xa_air_v_op_arg1(f_op); }, [&]() { return nullptr; });
      return al_cons(pname, rfact);
    } else {
      return nullptr;
    }
  }
}

/// Walks an SSA value's h.refine chain (up to 64 steps, cycle-guarded) to fetch a structured fact by key.
[[nodiscard]] AlVal xa_air_v_chain_get_fact_loop(auto vname, auto key, auto valtbl, auto blocks, auto visited, auto steps) {
  if (al_is_null(vname) || (steps >= int64_t{64}) || al_truthy(xa_sb_has_p(vname, visited))) {
    return nullptr;
  } else {
    const auto vf = xa_air_v_val_facts(vname, valtbl);
    const auto h0 = xa_air_v_get_fact(vf, al_narrow<std::string>(key));
    if (!al_is_null(h0)) {
      return h0;
    } else {
      const auto ri = xa_air_v_refine_info(vname, valtbl, blocks);
      if (al_is_null(ri)) {
        return nullptr;
      } else {
        const auto rf = al_tail(ri);
        const auto h1 = al_if(al_is_null(rf), [&]() { return nullptr; }, [&]() { return xa_air_v_get_fact(std::vector<AlVal>{rf}, al_narrow<std::string>(key)); });
        if (!al_is_null(h1)) {
          return h1;
        } else {
          return xa_air_v_chain_get_fact_loop(
            al_head(ri),
            key,
            valtbl,
            blocks,
            xa_sb_put(vname, true, visited),
            al_fx_add(steps, int64_t{1})
          );
        }
      }
    }
  }
}

/// Walks an SSA value's h.refine chain to test whether a named refinement fact holds on it or an ancestor.
[[nodiscard]] AlVal xa_air_v_chain_has_fact_loop(auto vname, auto key, auto valtbl, auto blocks, auto visited, auto steps) {
  if (al_is_null(vname) || (steps >= int64_t{64}) || al_truthy(xa_sb_has_p(vname, visited))) {
    return nullptr;
  } else {
    const auto vf = xa_air_v_val_facts(vname, valtbl);
    if (xa_air_v_has_fact_p(vf, al_narrow<std::string>(key))) {
      return true;
    } else {
      const auto ri = xa_air_v_refine_info(vname, valtbl, blocks);
      if (al_is_null(ri)) {
        return nullptr;
      } else {
        const auto rf = al_tail(ri);
        if ((!al_is_null(rf)) &&
          xa_air_v_has_fact_p(std::vector<AlVal>{rf}, al_narrow<std::string>(key))) {
          return true;
        } else {
          return xa_air_v_chain_has_fact_loop(
            al_head(ri),
            key,
            valtbl,
            blocks,
            xa_sb_put(vname, true, visited),
            al_fx_add(steps, int64_t{1})
          );
        }
      }
    }
  }
}

/// Follows h.refine parents to test whether an SSA value originates from h.const or static imm-data.
[[nodiscard]] AlVal xa_air_v_val_const_origin_loop(auto vname, auto valtbl, auto blocks, auto visited, auto steps) {
  if (al_is_null(vname) || (steps >= int64_t{64}) || al_truthy(xa_sb_has_p(vname, visited))) {
    return nullptr;
  } else {
    const auto ve = xa_air_v_val_entry(vname, valtbl);
    if (al_is_null(ve)) {
      return nullptr;
    } else {
      const auto def_op = al_str(al_nth(int64_t{5}, ve));
      if (al_equal(def_op, "h.const") || al_equal(def_op, "imm-data")) {
        return true;
      } else if (al_equal(def_op, "h.refine")) {
        const auto ri = xa_air_v_refine_info(vname, valtbl, blocks);
        if (al_is_null(ri)) {
          return nullptr;
        } else {
          return xa_air_v_val_const_origin_loop(
            al_head(ri),
            valtbl,
            blocks,
            xa_sb_put(vname, true, visited),
            al_fx_add(steps, int64_t{1})
          );
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Checks whether an SSA value is guaranteed immutable via an immutable fact or constant/static-data origin.
[[nodiscard]] AlVal xa_air_v_val_immutable_p(auto vname, auto valtbl, auto blocks) {
  return al_or(
    xa_air_v_chain_has_fact_loop(vname, "immutable", valtbl, blocks, AlMap{}, int64_t{0}),
    [&]() -> AlVal {
      return xa_air_v_val_const_origin_loop(vname, valtbl, blocks, AlMap{}, int64_t{0});
    }
  );
}

/// Walks h.refine links back to the underlying root SSA value for aliasing and ownership tracking.
[[nodiscard]] AlVal xa_air_v_refine_root(auto vname, auto valtbl, auto blocks, auto visited, auto steps) {
  if (al_is_null(vname) || (steps >= int64_t{64}) || al_truthy(xa_sb_has_p(vname, visited))) {
    return vname;
  } else {
    const auto ri = xa_air_v_refine_info(vname, valtbl, blocks);
    if (al_is_null(ri) || al_is_null(al_head(ri))) {
      return vname;
    } else {
      return xa_air_v_refine_root(
        al_head(ri),
        valtbl,
        blocks,
        xa_sb_put(vname, true, visited),
        al_fx_add(steps, int64_t{1})
      );
    }
  }
}

/// Tests whether an instruction's operand list contains any static imm-data reference.
[[nodiscard]] AlVal xa_air_v_has_imm_data_arg_p(auto args) {
  if (al_is_null(args)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-data"))) {
    return true;
  } else {
    return xa_air_v_has_imm_data_arg_p(al_tail(args));
  }
}

/// `(kind x k dst)` for `dst = l.shl|l.shr x k` with an i64 var x and dst and a constant count 1..63 (kind 'shl or
/// 'shr), else nil: one half of the 64-bit rotate idiom `xa-air-rotl-match` recognizes. The count is compared with
/// generic `>=`/`<=` because an `imm-i` past the fixnum range (a BigInt such as 2^62) is a valid i64 immediate.
[[nodiscard]] AlVal xa_air_rot_half(auto ins, auto valtbl) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  const auto ds = xa_air_inst_dsts(ins);
  if ((al_equal(op, "l.shl") || al_equal(op, "l.shr")) &&
    al_is_pair(ds) &&
    al_is_null(al_tail(ds)) &&
    xa_air_type_eq_p(xa_air_v_param_type(al_head(ds)), "i64") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_null(al_tail(al_tail(args))) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    xa_air_type_eq_p(xa_air_v_op_type(al_head(args), valtbl), "i64") &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
    al_is_int(xa_air_v_op_arg1(al_nth(int64_t{1}, args))) &&
    (xa_air_v_op_arg1(al_nth(int64_t{1}, args)) >= int64_t{1}) &&
    (xa_air_v_op_arg1(al_nth(int64_t{1}, args)) <= int64_t{63})) {
    return al_list(
      (al_equal(op, "l.shl") ? al_sym("shl") : al_sym("shr")),
      xa_air_v_op_arg1(al_head(args)),
      xa_air_v_op_arg1(al_nth(int64_t{1}, args)),
      xa_air_v_dst_name(al_head(ds))
    );
  } else {
    return nullptr;
  }
}

/// Destination of `d = l.or|l.xor|l.add a b` (either operand order, i64 d), else nil. The two rotate halves have
/// disjoint bits, so all three combine ops give the same word.
[[nodiscard]] AlVal xa_air_rot_comb(auto ins, auto a, auto b) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  const auto ds = xa_air_inst_dsts(ins);
  if ((al_equal(op, "l.or") || al_equal(op, "l.xor") || al_equal(op, "l.add")) &&
    al_is_pair(ds) &&
    al_is_null(al_tail(ds)) &&
    xa_air_type_eq_p(xa_air_v_param_type(al_head(ds)), "i64") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_null(al_tail(al_tail(args))) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
    ((al_equal(xa_air_v_op_arg1(al_head(args)), a) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), b)) ||
      (al_equal(xa_air_v_op_arg1(al_head(args)), b) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), a)))) {
    return xa_air_v_dst_name(al_head(ds));
  } else {
    return nullptr;
  }
}

/// The 64-bit rotate idiom in the three adjacent instructions at index i: `a = l.shl x k` and `b = l.shr x (64 - k)`
/// in either order, then `d = l.or|l.xor|l.add a b`. Returns `(x k d a b)` (d = rotl(x, k) = rotr(x, 64 - k)) or
/// nil; a backend may emit one rotate for the three only after proving a and b have no other use.
[[nodiscard]] AlVal xa_air_rotl_match(auto insts, auto i, auto n, auto valtbl) {
  if (al_fx_add(i, int64_t{3}) > n) {
    return nullptr;
  } else {
    const auto h0 = xa_air_rot_half(xa_air_v_inst_at(insts, al_narrow<int64_t>(i)), valtbl);
    const auto h1 = al_if(al_is_null(h0), [&]() { return nullptr; }, [&]() { return xa_air_rot_half(xa_air_v_inst_at(insts, al_fx_add(i, int64_t{1})), valtbl); });
    if (al_is_null(h1) ||
      al_eq(al_head(h0), al_head(h1)) ||
      (!(al_equal(al_nth(int64_t{1}, h0), al_nth(int64_t{1}, h1)))) ||
      (!(al_fx_add(al_nth(int64_t{2}, h0), al_nth(int64_t{2}, h1)) == int64_t{64}))) {
      return nullptr;
    } else {
      const auto d = xa_air_rot_comb(
        xa_air_v_inst_at(insts, al_fx_add(i, int64_t{2})),
        al_nth(int64_t{3}, h0),
        al_nth(int64_t{3}, h1)
      );
      if (al_is_null(d)) {
        return nullptr;
      } else {
        return al_list(
          al_nth(int64_t{1}, h0),
          al_nth(int64_t{2}, al_if(al_eq(al_head(h0), al_sym("shl")), [&]() { return h0; }, [&]() { return h1; })),
          d,
          al_nth(int64_t{3}, h0),
          al_nth(int64_t{3}, h1)
        );
      }
    }
  }
}

/// Extracts outgoing CFG edges (target-bid arg-ops nil) from a terminator's blk-ref and sw-arm arguments.
[[nodiscard]] AlVal xa_air_v_term_edges_loop(auto args, auto blkidx, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(args);
    const auto tag = xa_air_v_op_tag(a);
    if (al_eq(tag, al_sym("blk-ref"))) {
      const auto bid = xa_sb_get_val(xa_air_v_op_arg1(a), blkidx);
      if (al_is_null(bid)) {
        return xa_air_v_term_edges_loop(al_tail(args), blkidx, acc);
      } else {
        return xa_air_v_term_edges_loop(
          al_tail(args),
          blkidx,
          al_cons(al_list(bid, xa_air_v_op_arg2(a), nullptr), acc)
        );
      }
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      const auto bref = xa_air_v_op_arg2(a);
      if (al_eq(xa_air_v_op_tag(bref), al_sym("blk-ref"))) {
        const auto bid = xa_sb_get_val(xa_air_v_op_arg1(bref), blkidx);
        if (al_is_null(bid)) {
          return xa_air_v_term_edges_loop(al_tail(args), blkidx, acc);
        } else {
          return xa_air_v_term_edges_loop(
            al_tail(args),
            blkidx,
            al_cons(al_list(bid, xa_air_v_op_arg2(bref), nullptr), acc)
          );
        }
      } else {
        return xa_air_v_term_edges_loop(al_tail(args), blkidx, acc);
      }
    } else {
      return xa_air_v_term_edges_loop(al_tail(args), blkidx, acc);
    }
  }
}

/// Extracts exception handler CFG edges (target-bid arg-ops t) from h.catch.enter arguments.
[[nodiscard]] AlVal xa_air_v_inst_handler_edges_args(auto args, auto blkidx, auto acc) {
  if (al_is_null(args)) {
    return acc;
  } else {
    const auto a = al_head(args);
    if (al_eq(xa_air_v_op_tag(a), al_sym("blk-ref"))) {
      const auto bid = xa_sb_get_val(xa_air_v_op_arg1(a), blkidx);
      if (al_is_null(bid)) {
        return xa_air_v_inst_handler_edges_args(al_tail(args), blkidx, acc);
      } else {
        return xa_air_v_inst_handler_edges_args(
          al_tail(args),
          blkidx,
          al_cons(al_list(bid, xa_air_v_op_arg2(a), true), acc)
        );
      }
    } else {
      return xa_air_v_inst_handler_edges_args(al_tail(args), blkidx, acc);
    }
  }
}

/// Scans for the sole catch-enter opcode, collecting handler CFG edges and target IDs.
[[nodiscard]] AlVal xa_air_v_catch_edges_insts(auto insts, auto i, auto n, auto blkidx, auto acc, auto targets_m) {
  if (i >= n) {
    return al_cons(al_reverse(acc), targets_m);
  } else {
    const auto inst = xa_air_v_inst_at(insts, al_narrow<int64_t>(i));
    const auto op = xa_air_inst_op(inst);
    if (al_equal(al_if(al_is_str(op), [&]() { return op; }, [&]() { return al_str(op); }), "h.catch.enter")) {
      const auto hes = xa_air_v_inst_handler_edges_args(xa_air_inst_args(inst), blkidx, nullptr);
      const auto ntm = al_if(al_is_pair(hes), [&]() { return xa_sb_put(al_head(al_head(hes)), true, targets_m); }, [&]() { return targets_m; });
      return xa_air_v_catch_edges_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        blkidx,
        xa_rev_prepend(hes, acc),
        ntm
      );
    } else {
      return xa_air_v_catch_edges_insts(insts, al_fx_add(i, int64_t{1}), n, blkidx, acc, targets_m);
    }
  }
}

/// Projects an edge list to unique successors in first-seen order, without a map for ordinary branches.
[[nodiscard]] AlVal xa_air_v_edges_to_succs(auto edges, auto acc) {
  if (al_is_null(edges)) {
    return xa_air_v_dedup_ints(al_reverse(acc));
  } else if (al_is_null(acc) && al_is_null(al_tail(edges))) {
    return al_list(al_head(al_head(edges)));
  } else if (al_is_null(acc) && al_is_null(al_tail(al_tail(edges)))) {
    const auto first = al_head(al_head(edges));
    const auto second = al_head(al_head(al_tail(edges)));
    if (first == second) {
      return al_list(first);
    } else {
      return al_list(first, second);
    }
  } else {
    return xa_air_v_edges_to_succs(al_tail(edges), al_cons(al_head(al_head(edges)), acc));
  }
}

/// Records a source block as a predecessor of each target block in the CFG predecessor map.
[[nodiscard]] AlVal xa_air_v_add_preds(auto from_b, auto tos, auto preds_map) {
  if (al_is_null(tos)) {
    return preds_map;
  } else {
    const auto to_b = al_head(tos);
    const auto cur = xa_sb_get_val(to_b, preds_map);
    return xa_air_v_add_preds(
      from_b,
      al_tail(tos),
      xa_sb_put(to_b, al_cons(from_b, cur), preds_map)
    );
  }
}

/// Records outgoing edges (from-b arg-ops handler-p) into each target block's incoming-edge list.
[[nodiscard]] AlVal xa_air_v_add_in_edges(auto from_b, auto edges, auto in_edges_map) {
  if (al_is_null(edges)) {
    return in_edges_map;
  } else {
    const auto ed = al_head(edges);
    const auto to_b = al_head(ed);
    const auto arg_ops = al_nth(int64_t{1}, ed);
    const auto handler_p = al_nth(int64_t{2}, ed);
    const auto cur = xa_sb_get_val(to_b, in_edges_map);
    return xa_air_v_add_in_edges(
      from_b,
      al_tail(edges),
      xa_sb_put(to_b, al_cons(al_list(from_b, arg_ops, handler_p), cur), in_edges_map)
    );
  }
}

/// Reverses accumulated predecessor or incoming-edge lists across all blocks to restore block order.
[[nodiscard]] AlVal xa_air_v_rev_map_lists(auto b, auto nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto xs = xa_sb_get_val(b, m);
    if (al_is_null(xs) || al_is_null(al_tail(xs))) {
      return xa_air_v_rev_map_lists(al_fx_add(b, int64_t{1}), nb, m);
    } else {
      return xa_air_v_rev_map_lists(al_fx_add(b, int64_t{1}), nb, xa_sb_put(b, al_reverse(xs), m));
    }
  }
}

/// Builds the full CFG representation (edges, succs, preds, in-edges, handler-targets) across all blocks.
/// A fresh build can prepend from the last block down; incremental callers retain the original accumulation order.
[[nodiscard]] AlVal xa_air_v_build_cfg_loop(auto blocks, auto b, auto nb, auto blkidx, auto edges_m, auto succs_m, auto preds_m, auto in_edges_m, auto htargets_m) {
  if ((b == int64_t{0}) &&
    al_is_map(edges_m) &&
    al_is_map(succs_m) &&
    al_is_map(preds_m) &&
    al_is_map(in_edges_m) &&
    al_is_map(htargets_m) &&
    (al_len(edges_m) == int64_t{0}) &&
    (al_len(succs_m) == int64_t{0}) &&
    (al_len(preds_m) == int64_t{0}) &&
    (al_len(in_edges_m) == int64_t{0}) &&
    (al_len(htargets_m) == int64_t{0})) {
    return xa_air_v_build_cfg_desc(
      blocks,
      al_fx_sub(nb, int64_t{1}),
      blkidx,
      edges_m,
      succs_m,
      preds_m,
      in_edges_m,
      htargets_m,
      true
    );
  } else {
    return xa_air_v_build_cfg_opts(
      blocks,
      b,
      nb,
      blkidx,
      edges_m,
      succs_m,
      preds_m,
      in_edges_m,
      htargets_m,
      true
    );
  }
}

/// Build fresh predecessor and incoming-edge tables directly in canonical order. Reverse just a source's
/// edges when it has more than one: duplicate-target switch arms and handler edges must keep their order.
// local
[[nodiscard]] AlVal xa_air_v_build_cfg_desc(auto blocks, auto b, auto blkidx, auto edges_m, auto succs_m, auto preds_m, auto in_edges_m, auto htargets_m, auto catch_p) {
  if (b < int64_t{0}) {
    return al_list(edges_m, succs_m, preds_m, in_edges_m, htargets_m);
  } else {
    const auto blk = xa_air_v_blk_at(blocks, al_narrow<int64_t>(b));
    const auto term = xa_air_blk_term(blk);
    const auto tedges = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_v_term_edges_loop(xa_air_term_args(term), blkidx, nullptr); });
    const auto cres = [&]() -> AlVal {
      if (al_truthy(catch_p)) {
        const auto insts = xa_air_blk_insts(blk);
        return xa_air_v_catch_edges_insts(
          insts,
          int64_t{0},
          xa_air_v_ninsts(insts),
          blkidx,
          nullptr,
          htargets_m
        );
      } else {
        return nullptr;
      }
    }();
    const auto alledges = al_if(al_is_null(cres), [&]() { return tedges; }, [&]() { return xa_append_fast(tedges, al_head(cres)); });
    const auto succs = xa_air_v_edges_to_succs(alledges, nullptr);
    const auto incoming = al_if((al_is_pair(alledges) && al_is_pair(al_tail(alledges))), [&]() { return al_reverse(alledges); }, [&]() { return alledges; });
    return xa_air_v_build_cfg_desc(
      blocks,
      al_fx_sub(b, int64_t{1}),
      blkidx,
      xa_sb_put(b, alledges, edges_m),
      xa_sb_put(b, succs, succs_m),
      xa_air_v_add_preds(b, succs, preds_m),
      xa_air_v_add_in_edges(b, incoming, in_edges_m),
      al_if(al_is_null(cres), [&]() { return htargets_m; }, [&]() { return al_tail(cres); }),
      catch_p
    );
  }
}

/// Shares the CFG construction path while eliding the catch-edge rescan for a known catch-free function.
[[nodiscard]] AlVal xa_air_v_build_cfg_opts(auto blocks, auto b, auto nb, auto blkidx, auto edges_m, auto succs_m, auto preds_m, auto in_edges_m, auto htargets_m, auto catch_p) {
  if (b >= nb) {
    return al_list(
      edges_m,
      succs_m,
      xa_air_v_rev_map_lists(int64_t{0}, nb, preds_m),
      xa_air_v_rev_map_lists(int64_t{0}, nb, in_edges_m),
      htargets_m
    );
  } else {
    const auto blk = xa_air_v_blk_at(blocks, al_narrow<int64_t>(b));
    const auto term = xa_air_blk_term(blk);
    const auto tedges = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_v_term_edges_loop(xa_air_term_args(term), blkidx, nullptr); });
    const auto cres = [&]() -> AlVal {
      if (al_truthy(catch_p)) {
        const auto insts = xa_air_blk_insts(blk);
        return xa_air_v_catch_edges_insts(
          insts,
          int64_t{0},
          xa_air_v_ninsts(insts),
          blkidx,
          nullptr,
          htargets_m
        );
      } else {
        return nullptr;
      }
    }();
    const auto alledges = al_if(al_is_null(cres), [&]() { return tedges; }, [&]() { return xa_append_fast(tedges, al_head(cres)); });
    const auto succs = xa_air_v_edges_to_succs(alledges, nullptr);
    return xa_air_v_build_cfg_opts(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      xa_sb_put(b, alledges, edges_m),
      xa_sb_put(b, succs, succs_m),
      xa_air_v_add_preds(b, succs, preds_m),
      xa_air_v_add_in_edges(b, alledges, in_edges_m),
      al_if(al_is_null(cres), [&]() { return htargets_m; }, [&]() { return al_tail(cres); }),
      catch_p
    );
  }
}

/// Iterative DFS computing reverse postorder (RPO) over reachable CFG blocks from the entry block.
[[nodiscard]] AlVal xa_air_v_dfs_rpo_loop(auto stk, auto visited, auto post, auto succs_m) {
  if (al_is_null(stk)) {
    return post;
  } else {
    const auto top = al_head(stk);
    return xa_air_v_dfs_rpo_cursor(
      al_head(top),
      al_tail(top),
      al_tail(stk),
      visited,
      post,
      succs_m
    );
  }
}

/// Keep the current DFS frame in arguments. Only descent saves a frame; already-visited edges
/// advance their cursor without allocating, preserving the original successor and RPO order.
// local
[[nodiscard]] AlVal xa_air_v_dfs_rpo_cursor(auto b, auto rem_s, auto parents, auto visited, auto post, auto succs_m) {
  if (al_is_null(rem_s)) {
    const auto next = al_cons(b, post);
    if (al_is_null(parents)) {
      return next;
    } else {
      const auto top = al_head(parents);
      return xa_air_v_dfs_rpo_cursor(
        al_head(top),
        al_tail(top),
        al_tail(parents),
        visited,
        next,
        succs_m
      );
    }
  } else {
    const auto s = al_head(rem_s);
    const auto rest = al_tail(rem_s);
    if (al_truthy(xa_sb_has_p(s, visited))) {
      return xa_air_v_dfs_rpo_cursor(b, rest, parents, visited, post, succs_m);
    } else {
      return xa_air_v_dfs_rpo_cursor(
        s,
        xa_sb_get_val(s, succs_m),
        al_cons(al_cons(b, rest), parents),
        xa_sb_put(s, true, visited),
        post,
        succs_m
      );
    }
  }
}

/// Maps each reachable block ID to its 0-based RPO index for Cooper-Harvey-Kennedy dominator computation.
[[nodiscard]] AlVal xa_air_v_build_rpo_num(auto rpo, auto idx, auto m) {
  if (al_is_null(rpo)) {
    return m;
  } else {
    return xa_air_v_build_rpo_num(
      al_tail(rpo),
      al_fx_add(idx, int64_t{1}),
      xa_sb_put(al_head(rpo), idx, m)
    );
  }
}

/// Walks a dominator-tree finger upward along idom links until its RPO index is at or before the target.
[[nodiscard]] AlVal xa_air_v_chk_up(auto f, auto target, auto idom, auto rpo_num) {
  const auto rf = xa_sb_get_val(f, rpo_num);
  const auto rt = xa_sb_get_val(target, rpo_num);
  if (rf > rt) {
    return xa_air_v_chk_up(xa_sb_get_val(f, idom), target, idom, rpo_num);
  } else {
    return f;
  }
}

/// Computes the nearest common dominator of two blocks using the Cooper-Harvey-Kennedy two-finger algorithm.
[[nodiscard]] AlVal xa_air_v_chk_intersect(auto b1, auto b2, auto idom, auto rpo_num) {
  if (b1 == b2) {
    return b1;
  } else {
    const auto f1 = xa_air_v_chk_up(b1, b2, idom, rpo_num);
    const auto f2 = xa_air_v_chk_up(b2, f1, idom, rpo_num);
    return xa_air_v_chk_intersect(f1, f2, idom, rpo_num);
  }
}

/// Finds the first predecessor of a block that already has a computed idom entry.
[[nodiscard]] AlVal xa_air_v_chk_first_pred(auto preds, auto idom) {
  if (al_is_null(preds)) {
    return nullptr;
  } else if (!(al_truthy(xa_sb_has_p(al_head(preds), idom)))) {
    return xa_air_v_chk_first_pred(al_tail(preds), idom);
  } else {
    return al_cons(al_head(preds), al_tail(preds));
  }
}

/// Intersects all processed predecessors' dominator chains to compute a block's new immediate dominator.
[[nodiscard]] AlVal xa_air_v_chk_merge_preds(auto preds, auto cur_idom, auto idom, auto rpo_num) {
  if (al_is_null(preds)) {
    return cur_idom;
  } else {
    const auto p = al_head(preds);
    if (!(al_truthy(xa_sb_has_p(p, idom)))) {
      return xa_air_v_chk_merge_preds(al_tail(preds), cur_idom, idom, rpo_num);
    } else {
      return xa_air_v_chk_merge_preds(
        al_tail(preds),
        xa_air_v_chk_intersect(p, cur_idom, idom, rpo_num),
        idom,
        rpo_num
      );
    }
  }
}

/// Runs one iterative Cooper-Harvey-Kennedy pass over RPO blocks, returning updated idom map and changed flag.
[[nodiscard]] AlVal xa_air_v_chk_pass(auto rpo, auto preds_m, auto idom, auto rpo_num, auto changed) {
  if (al_is_null(rpo)) {
    return al_cons(idom, changed);
  } else {
    const auto b = al_head(rpo);
    if (b == int64_t{0}) {
      return xa_air_v_chk_pass(al_tail(rpo), preds_m, idom, rpo_num, changed);
    } else {
      const auto ps = xa_sb_get_val(b, preds_m);
      const auto fp = xa_air_v_chk_first_pred(ps, idom);
      if (al_is_null(fp)) {
        return xa_air_v_chk_pass(al_tail(rpo), preds_m, idom, rpo_num, changed);
      } else {
        const auto new_id = xa_air_v_chk_merge_preds(al_tail(fp), al_head(fp), idom, rpo_num);
        const auto old_id = xa_sb_get_val(b, idom);
        if (al_is_null(old_id) || (!(old_id == new_id))) {
          return xa_air_v_chk_pass(al_tail(rpo), preds_m, xa_sb_put(b, new_id, idom), rpo_num, true);
        } else {
          return xa_air_v_chk_pass(al_tail(rpo), preds_m, idom, rpo_num, changed);
        }
      }
    }
  }
}

/// Iterates CHK dominator passes until convergence to produce the exact immediate-dominator tree.
[[nodiscard]] AlVal xa_air_v_compute_idom_loop(auto rpo, auto preds_m, auto idom, auto rpo_num) {
  const auto res = xa_air_v_chk_pass(rpo, preds_m, idom, rpo_num, nullptr);
  if (al_is_null(al_tail(res))) {
    return al_head(res);
  } else {
    return xa_air_v_compute_idom_loop(rpo, preds_m, al_head(res), rpo_num);
  }
}

/// Tests whether block a dominates block b by walking idom links toward the entry block.
[[nodiscard]] AlVal xa_air_v_dom_p(auto a, auto b, auto idom) {
  if (a == b) {
    return true;
  } else if (b == int64_t{0}) {
    return nullptr;
  } else {
    const auto p = xa_sb_get_val(b, idom);
    if (al_is_null(p)) {
      return nullptr;
    } else if (p == b) {
      return nullptr;
    } else {
      return xa_air_v_dom_p(a, p, idom);
    }
  }
}

/// Verifies that every SSA variable used at (b, idx) is strictly dominated by its defining site.
[[nodiscard]] AlVal xa_air_v_check_var_dom(auto vars, auto b, auto idx, auto reachable_p, auto valtbl, auto idom, auto fn_name, auto blk_name, auto src, auto errs) {
  if (al_is_null(vars)) {
    return errs;
  } else {
    const auto vn = al_head(vars);
    const auto ve = xa_air_v_val_entry(vn, valtbl);
    if (al_is_null(ve)) {
      return xa_air_v_check_var_dom(
        al_tail(vars),
        b,
        idx,
        reachable_p,
        valtbl,
        idom,
        fn_name,
        blk_name,
        src,
        errs
      );
    } else {
      const auto def_blk = al_nth(int64_t{3}, ve);
      const auto def_idx = al_nth(int64_t{4}, ve);
      const auto def_op = al_str(al_nth(int64_t{5}, ve));
      const auto ok = [&]() -> AlVal {
        if (def_blk == b) {
          return ((def_idx < int64_t{0}) || (def_idx < idx) || al_equal(def_op, "param"));
        } else if (al_is_null(reachable_p)) {
          return true;
        } else {
          return xa_air_v_dom_p(def_blk, b, idom);
        }
      }();
      if (al_truthy(ok)) {
        return xa_air_v_check_var_dom(
          al_tail(vars),
          b,
          idx,
          reachable_p,
          valtbl,
          idom,
          fn_name,
          blk_name,
          src,
          errs
        );
      } else {
        return xa_air_v_check_var_dom(
          al_tail(vars),
          b,
          idx,
          reachable_p,
          valtbl,
          idom,
          fn_name,
          blk_name,
          src,
          xa_air_v_push_err(
            al_narrow<XaAirStrList>(errs),
            fn_name,
            blk_name,
            src,
            xa_cat5(
              "SSA dominance violation: use of ",
              al_str(vn),
              " (defined in blk ",
              al_str(def_blk),
              xa_cat3(" idx ", al_str(def_idx), ") not dominated")
            )
          )
        );
      }
    }
  }
}

/// Checks SSA dominance for all operand uses across a block's instruction sequence.
[[nodiscard]] AlVal xa_air_v_check_dom_insts(auto insts, auto i, auto n, auto b, auto reachable_p, auto valtbl, auto idom, auto fn_name, auto blk_name, auto errs) {
  if (i >= n) {
    return errs;
  } else {
    const auto inst = xa_air_v_inst_at(insts, al_narrow<int64_t>(i));
    const auto vars = xa_air_v_inst_vars(inst);
    const auto e1 = xa_air_v_check_var_dom(
      vars,
      b,
      i,
      reachable_p,
      valtbl,
      idom,
      fn_name,
      blk_name,
      xa_air_inst_src(inst),
      errs
    );
    return xa_air_v_check_dom_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      reachable_p,
      valtbl,
      idom,
      fn_name,
      blk_name,
      e1
    );
  }
}

/// Checks SSA dominance across all blocks and rejects orphan handler blocks untargeted by reachable h.catch.enter.
[[nodiscard]] AlVal xa_air_v_check_dom_blks(auto blocks, auto b, auto nb, auto rpo_num, auto valtbl, auto idom, auto htargets_m, auto fn_name, auto errs) {
  if (b >= nb) {
    return errs;
  } else {
    const auto blk = xa_air_v_blk_at(blocks, al_narrow<int64_t>(b));
    const auto bname = xa_air_blk_name(blk);
    const auto insts = xa_air_blk_insts(blk);
    const auto n = xa_air_v_ninsts(insts);
    const auto reachable_p = xa_sb_has_p(b, rpo_num);
    const auto is_h = xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler");
    const auto e0 = [&]() -> AlVal {
      if (al_truthy(is_h) && (al_is_null(reachable_p) || (!(al_truthy(xa_sb_has_p(b, htargets_m)))))) {
        return xa_air_v_push_err(
          al_narrow<XaAirStrList>(errs),
          fn_name,
          bname,
          nullptr,
          "Orphan handler block not targeted by any reachable h.catch.enter"
        );
      } else {
        return errs;
      }
    }();
    const auto e1 = xa_air_v_check_dom_insts(
      insts,
      int64_t{0},
      n,
      b,
      reachable_p,
      valtbl,
      idom,
      fn_name,
      bname,
      e0
    );
    const auto term = xa_air_blk_term(blk);
    const auto e2 = [&]() -> AlVal {
      if (al_is_null(term)) {
        return e1;
      } else {
        return xa_air_v_check_var_dom(
          xa_air_v_term_vars(term),
          b,
          n,
          reachable_p,
          valtbl,
          idom,
          fn_name,
          bname,
          xa_air_term_src(term),
          e1
        );
      }
    }();
    return xa_air_v_check_dom_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      rpo_num,
      valtbl,
      idom,
      htargets_m,
      fn_name,
      e2
    );
  }
}

/// Enforces that edges into a unique block param pass a single-use, non-constant unique variable.
[[nodiscard]] AlVal xa_air_v_check_unique_edge_params(auto arg_ops, auto bparams, auto idx, auto valtbl, auto blocks, auto uses_m, auto fn_name, auto blk_name, auto errs) {
  if (al_is_null(arg_ops) || al_is_null(bparams)) {
    return errs;
  } else {
    const auto bp = al_head(bparams);
    const auto aop = al_head(arg_ops);
    const auto bfacts = xa_air_v_param_facts(bp);
    const auto bname = xa_air_v_param_name(bp);
    const auto is_u = (xa_air_v_has_fact_p(bfacts, "unique") ||
      xa_air_v_has_fact_p(xa_air_v_val_facts(bname, valtbl), "unique"));
    if (al_is_null(is_u)) {
      return xa_air_v_check_unique_edge_params(
        al_tail(arg_ops),
        al_tail(bparams),
        al_fx_add(idx, int64_t{1}),
        valtbl,
        blocks,
        uses_m,
        fn_name,
        blk_name,
        errs
      );
    } else if (al_eq(xa_air_v_op_tag(aop), al_sym("var")) &&
      al_truthy([&]() -> AlVal {
        const auto anm = xa_air_v_op_arg1(aop);
        return (xa_air_v_has_fact_p(xa_air_v_val_facts(anm, valtbl), "unique") &&
          al_is_null(xa_air_v_val_const_origin_loop(anm, valtbl, blocks, AlMap{}, int64_t{0})));
      }())) {
      const auto anm = xa_air_v_op_arg1(aop);
      const auto aroot = xa_air_v_refine_root(anm, valtbl, blocks, AlMap{}, int64_t{0});
      const auto uc = [&]() -> AlVal {
        const auto u = xa_sb_get_val(aroot, uses_m);
        if (al_is_null(u)) {
          return int64_t{0};
        } else {
          return u;
        }
      }();
      const auto e1 = [&]() -> AlVal {
        if (uc > int64_t{1}) {
          return xa_air_v_push_err(
            al_narrow<XaAirStrList>(errs),
            fn_name,
            blk_name,
            nullptr,
            al_cat("Block param ", al_cat(al_str(bname), al_cat(" carries unique fact but edge arg ", al_cat(al_str(anm), " has multiple uses"))))
          );
        } else {
          return errs;
        }
      }();
      return xa_air_v_check_unique_edge_params(
        al_tail(arg_ops),
        al_tail(bparams),
        al_fx_add(idx, int64_t{1}),
        valtbl,
        blocks,
        uses_m,
        fn_name,
        blk_name,
        e1
      );
    } else {
      return xa_air_v_check_unique_edge_params(
        al_tail(arg_ops),
        al_tail(bparams),
        al_fx_add(idx, int64_t{1}),
        valtbl,
        blocks,
        uses_m,
        fn_name,
        blk_name,
        xa_air_v_push_err(
          al_narrow<XaAirStrList>(errs),
          fn_name,
          blk_name,
          nullptr,
          al_cat("Block param ", al_cat(al_str(bname), " carries unique fact but edge passes non-unique or constant arg"))
        )
      );
    }
  }
}

/// Checks all incoming CFG edges to a block against its unique block parameters.
[[nodiscard]] AlVal xa_air_v_check_unique_edges_loop(auto in_edges, auto bparams, auto valtbl, auto blocks, auto uses_m, auto fn_name, auto blk_name, auto errs) {
  if (al_is_null(in_edges)) {
    return errs;
  } else {
    const auto ed = al_head(in_edges);
    return xa_air_v_check_unique_edges_loop(
      al_tail(in_edges),
      bparams,
      valtbl,
      blocks,
      uses_m,
      fn_name,
      blk_name,
      xa_air_v_check_unique_edge_params(
        al_nth(int64_t{1}, ed),
        bparams,
        int64_t{0},
        valtbl,
        blocks,
        uses_m,
        fn_name,
        blk_name,
        errs
      )
    );
  }
}

/// Audits unique block-parameter ownership transfer across all non-entry blocks using root use counts.
[[nodiscard]] AlVal xa_air_v_check_unique_blks_uses(auto blocks, auto b, auto nb, auto in_edges_m, auto valtbl, auto uses_m, auto fn_name, auto errs) {
  if (b >= nb) {
    return errs;
  } else {
    const auto blk = xa_air_v_blk_at(blocks, al_narrow<int64_t>(b));
    const auto bname = xa_air_blk_name(blk);
    const auto bparams = xa_air_blk_params(blk);
    const auto ies = xa_sb_get_val(b, in_edges_m);
    const auto e1 = [&]() -> AlVal {
      if ((b == int64_t{0}) || al_is_null(ies)) {
        return errs;
      } else {
        return xa_air_v_check_unique_edges_loop(
          ies,
          bparams,
          valtbl,
          blocks,
          uses_m,
          fn_name,
          bname,
          errs
        );
      }
    }();
    return xa_air_v_check_unique_blks_uses(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      in_edges_m,
      valtbl,
      uses_m,
      fn_name,
      e1
    );
  }
}

/// Find the data label recorded for the identical source datum object `src` in bucket `ents`, scanning at most `lim`
/// recent entries to stay linear on pathological identical-content tables, or nil.
[[nodiscard]] AlVal xa_air_l_ident_find(auto ents, auto src, auto lim) {
  if (al_is_null(ents) || (lim <= int64_t{0})) {
    return nullptr;
  } else if (al_eq(al_head(al_head(ents)), src)) {
    return al_tail(al_head(ents));
  } else {
    return xa_air_l_ident_find(al_tail(ents), src, al_fx_sub(lim, int64_t{1}));
  }
}

/// Compute a cheap deterministic `datatbl` bucket key for source-identity lookup so distinct literals do not trigger
/// O(n^2) linear scans and large (>128-node) literals avoid megabyte formatting.
[[nodiscard]] AlVal xa_air_l_ident_bkey(auto kind, auto payload) {
  if (al_equal(kind, "vec")) {
    if (al_truthy(xa_air_l_small_sexp_p(payload, nullptr, int64_t{128}))) {
      return al_cat("QV:", xa_std_format_sexp(payload));
    } else {
      return al_cat("QVL:", al_str(al_len(payload)));
    }
  } else if (al_truthy(xa_air_l_small_sexp_p(payload, nullptr, int64_t{128}))) {
    return al_cat("QP:", xa_std_format_sexp(payload));
  } else if (al_is_sym(al_head(payload))) {
    return al_cat("QPL:S:", al_str(al_head(payload)));
  } else {
    return "QPL:";
  }
}

/// Reuse the module data label recorded for the identical source datum object `src` (bucketed by `kind` and compact
/// content or coarse shape, checking the newest 256 entries), or allocate a fresh label preserving per-occurrence identity.
[[nodiscard]] AlVal xa_air_l_ident_data(auto pfx, auto kind, auto src, auto payload, auto st) {
  const auto tbl = xa_air_l_st_datatbl(st);
  const auto bkey = xa_air_l_ident_bkey(kind, payload);
  const auto ents = al_get(tbl, bkey);
  const auto hit = xa_air_l_ident_find(ents, src, int64_t{256});
  if (!al_is_null(hit)) {
    return al_cons(hit, st);
  } else {
    const auto did = xa_air_l_st_dataid(st);
    const auto lbl = al_cat(pfx, al_str(did));
    const auto ntbl = al_put(tbl, bkey, al_cons(al_cons(src, lbl), ents));
    const auto ndata = al_cons(al_list(lbl, kind, payload), xa_air_l_st_datarev(st));
    const auto st1 = xa_air_l_st_set_data(st, ntbl, ndata, al_fx_add(did, int64_t{1}));
    return al_cons(lbl, st1);
  }
}

/// Classify portable non-allocating FFI runtime helpers shared by x86-64, AArch64, and wasm32 call.rt sites so they
/// omit safepoint flags and avoid forcing counted GC frames.
[[nodiscard]] AlVal xa_air_ffi_nogc_p(auto nm) {
  return al_or(
    al_equal(nm, "rt_ffi_find_json_special"),
    [&]() -> AlVal {
      return al_or(
        al_equal(nm, "rt_ffi_skip_json_ws"),
        [&]() -> AlVal {
          return al_or(
            al_equal(nm, "rt_ffi_span_eq"),
            [&]() -> AlVal {
              return al_or(
                al_equal(nm, "rt_ffi_memeq"),
                [&]() -> AlVal {
                  return al_or(
                    al_equal(nm, "rt_ffi_copy_at"),
                    [&]() -> AlVal {
                      return al_or(
                        al_equal(nm, "rt_ffi_memcpy"),
                        [&]() -> AlVal {
                          return al_or(
                            al_equal(nm, "rt_ffi_memset"),
                            [&]() -> AlVal {
                              return al_or(
                                al_equal(nm, "rt_ffi_read_u8"),
                                [&]() -> AlVal {
                                  return al_or(
                                    al_equal(nm, "rt_ffi_write_u8"),
                                    [&]() -> AlVal {
                                      return al_or(
                                        al_equal(nm, "rt_ffi_read_i64_fx"),
                                        [&]() -> AlVal {
                                          return al_or(
                                            al_equal(nm, "rt_ffi_read_i32"),
                                            [&]() -> AlVal {
                                              return al_or(
                                                al_equal(nm, "rt_ffi_read_u32"),
                                                [&]() -> AlVal {
                                                  return al_or(
                                                    al_equal(nm, "rt_ffi_write_i32"),
                                                    [&]() -> AlVal {
                                                      return al_or(
                                                        al_equal(nm, "rt_ffi_write_i64"),
                                                        [&]() -> AlVal {
                                                          return al_or(
                                                            al_equal(nm, "rt_ffi_write_f64"),
                                                            [&]() -> AlVal {
                                                              return al_or(
                                                                al_equal(nm, "rt_ffi_write_f32"),
                                                                [&]() -> AlVal {
                                                                  return al_or(
                                                                    al_equal(nm, "rt_ffi_read_u32_be"),
                                                                    [&]() -> AlVal {
                                                                      return al_or(
                                                                        al_equal(nm, "rt_ffi_write_u32_be"),
                                                                        [&]() -> AlVal {
                                                                          return al_or(
                                                                            al_equal(nm, "rt_ffi_write_u64_be"),
                                                                            [&]() -> AlVal {
                                                                              return al_or(
                                                                                al_equal(nm, "rt_ffi_f64_dot_ptr_u"),
                                                                                [&]() -> AlVal {
                                                                                  return al_or(
                                                                                    al_equal(nm, "rt_ffi_scan_copy_json_str"),
                                                                                    [&]() -> AlVal {
                                                                                      return al_or(
                                                                                        al_equal(nm, "rt_ffi_parse_i64_to"),
                                                                                        [&]() -> AlVal {
                                                                                          return al_or(
                                                                                            al_equal(nm, "rt_ffi_parse_f64_to"),
                                                                                            [&]() -> AlVal {
                                                                                              return al_or(
                                                                                                al_equal(nm, "rt_ffi_read_leb128_to"),
                                                                                                [&]() -> AlVal {
                                                                                                  return al_or(
                                                                                                    al_equal(nm, "rt_ffi_read_zigzag_to"),
                                                                                                    [&]() -> AlVal {
                                                                                                      return al_or(
                                                                                                        al_equal(nm, "rt_ffi_read_zigzag_array"),
                                                                                                        [&]() -> AlVal {
                                                                                                          return al_or(
                                                                                                            al_equal(nm, "rt_ffi_write_leb128"),
                                                                                                            [&]() -> AlVal {
                                                                                                              return al_or(
                                                                                                                al_equal(nm, "rt_ffi_write_zigzag"),
                                                                                                                [&]() -> AlVal {
                                                                                                                  return al_or(
                                                                                                                    al_equal(nm, "rt_ffi_write_zigzag_from"),
                                                                                                                    [&]() -> AlVal {
                                                                                                                      return al_or(
                                                                                                                        al_equal(nm, "rt_ffi_write_zigzag_array"),
                                                                                                                        [&]() -> AlVal {
                                                                                                                          return al_or(
                                                                                                                            al_equal(nm, "rt_ffi_write_bytes"),
                                                                                                                            [&]() -> AlVal {
                                                                                                                              return al_or(
                                                                                                                                al_equal(nm, "rt_ffi_write_i64_dec"),
                                                                                                                                [&]() -> AlVal {
                                                                                                                                  return xa_word_rt_zc_ffi_p(nm);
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
              );
            }
          );
        }
      );
    }
  );
}

/// Returns `(arch nargs ndsts sysreg-dir)` for a known privileged `l.isa` intrinsic kind, or nil when unknown.
[[nodiscard]] AlVal xa_air_isa_info(auto kind) {
  if (al_equal(kind, "x64-in8") ||
    al_equal(kind, "x64-in16") ||
    al_equal(kind, "x64-in32") ||
    al_equal(kind, "x64-rdmsr")) {
    return sexp("x64", int64_t{1}, int64_t{1}, nullptr);
  } else if (al_equal(kind, "x64-out8") ||
    al_equal(kind, "x64-out16") ||
    al_equal(kind, "x64-out32") ||
    al_equal(kind, "x64-wrmsr")) {
    return sexp("x64", int64_t{2}, int64_t{0}, nullptr);
  } else if (al_equal(kind, "x64-cpuid")) {
    return sexp("x64", int64_t{2}, int64_t{4}, nullptr);
  } else if (al_equal(kind, "x64-rdtsc")) {
    return sexp("x64", int64_t{0}, int64_t{1}, nullptr);
  } else if (al_equal(kind, "x64-rdrand") || al_equal(kind, "x64-rdseed")) {
    return sexp("x64", int64_t{0}, int64_t{2}, nullptr);
  } else if (al_equal(kind, "x64-hlt")) {
    return sexp("x64", int64_t{0}, int64_t{0}, nullptr);
  } else if (al_equal(kind, "a64-mrs")) {
    return sexp("a64", int64_t{0}, int64_t{1}, "r");
  } else if (al_equal(kind, "a64-msr")) {
    return sexp("a64", int64_t{1}, int64_t{0}, "w");
  } else if (al_equal(kind, "a64-rndr") || al_equal(kind, "a64-rndrrs")) {
    return sexp("a64", int64_t{0}, int64_t{2}, nullptr);
  } else if (al_equal(kind, "a64-hvc0") || al_equal(kind, "a64-smc0")) {
    return sexp("a64", int64_t{4}, int64_t{4}, nullptr);
  } else if (al_equal(kind, "a64-wfi") ||
    al_equal(kind, "a64-dsb-sy") ||
    al_equal(kind, "a64-dsb-ish") ||
    al_equal(kind, "a64-dsb-ishst") ||
    al_equal(kind, "a64-isb")) {
    return sexp("a64", int64_t{0}, int64_t{0}, nullptr);
  } else if (al_equal(kind, "a64-dc-cvac") ||
    al_equal(kind, "a64-dc-civac") ||
    al_equal(kind, "a64-dc-ivac") ||
    al_equal(kind, "a64-ic-ivau")) {
    return sexp("a64", int64_t{1}, int64_t{0}, nullptr);
  } else {
    return nullptr;
  }
}

/// Tail-recursively compares two strings of equal length ASCII case-insensitively.
// local
[[nodiscard]] AlVal xa_air_ascii_eq_ci_loop(auto a, auto b, auto i, auto n) {
  if (i >= n) {
    return true;
  } else {
    const auto ca = al_at(a, i);
    const auto cb = al_at(b, i);
    const auto ua = al_if(((ca >= int64_t{97}) && (ca <= int64_t{122})), [&]() { return al_fx_sub(ca, int64_t{32}); }, [&]() { return ca; });
    const auto ub = al_if(((cb >= int64_t{97}) && (cb <= int64_t{122})), [&]() { return al_fx_sub(cb, int64_t{32}); }, [&]() { return cb; });
    if (ua == ub) {
      return xa_air_ascii_eq_ci_loop(a, b, al_fx_add(i, int64_t{1}), n);
    } else {
      return nullptr;
    }
  }
}

/// True when string `a` equals ASCII uppercase string `b` case-insensitively.
// local
[[nodiscard]] AlVal xa_air_ascii_eq_ci(auto a, auto b) {
  return al_and(
    al_is_str(a),
    [&]() -> AlVal {
      return al_and(
        (al_len(a) == al_len(b)),
        [&]() -> AlVal {
          return xa_air_ascii_eq_ci_loop(a, b, int64_t{0}, al_len(b));
        }
      );
    }
  );
}

/// Returns `(enc15 access)` (`"ro"`, `"wo"`, or `"rw"`) for an allowlisted AArch64 system register, or nil.
[[nodiscard]] AlVal xa_air_a64_sysreg_info(auto name) {
  if (al_truthy(xa_air_ascii_eq_ci(name, "CNTVCT_EL0"))) {
    return sexp(int64_t{24322}, "ro");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "CNTFRQ_EL0"))) {
    return sexp(int64_t{24320}, "ro");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "CNTV_CTL_EL0"))) {
    return sexp(int64_t{24345}, "rw");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "CNTV_CVAL_EL0"))) {
    return sexp(int64_t{24346}, "rw");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "CNTV_TVAL_EL0"))) {
    return sexp(int64_t{24344}, "rw");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "MPIDR_EL1"))) {
    return sexp(int64_t{16389}, "ro");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "ID_AA64ISAR0_EL1"))) {
    return sexp(int64_t{16432}, "ro");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "RNDR"))) {
    return sexp(int64_t{22816}, "ro");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "RNDRRS"))) {
    return sexp(int64_t{22817}, "ro");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "ICC_PMR_EL1"))) {
    return sexp(int64_t{16944}, "rw");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "ICC_IAR0_EL1"))) {
    return sexp(int64_t{17984}, "ro");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "ICC_EOIR0_EL1"))) {
    return sexp(int64_t{17985}, "wo");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "ICC_HPPIR0_EL1"))) {
    return sexp(int64_t{17986}, "ro");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "ICC_BPR0_EL1"))) {
    return sexp(int64_t{17987}, "rw");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "ICC_DIR_EL1"))) {
    return sexp(int64_t{18009}, "wo");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "ICC_RPR_EL1"))) {
    return sexp(int64_t{18011}, "ro");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "ICC_SGI1R_EL1"))) {
    return sexp(int64_t{18013}, "wo");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "ICC_ASGI1R_EL1"))) {
    return sexp(int64_t{18014}, "wo");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "ICC_SGI0R_EL1"))) {
    return sexp(int64_t{18015}, "wo");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "ICC_IAR1_EL1"))) {
    return sexp(int64_t{18016}, "ro");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "ICC_EOIR1_EL1"))) {
    return sexp(int64_t{18017}, "wo");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "ICC_HPPIR1_EL1"))) {
    return sexp(int64_t{18018}, "ro");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "ICC_BPR1_EL1"))) {
    return sexp(int64_t{18019}, "rw");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "ICC_CTLR_EL1"))) {
    return sexp(int64_t{18020}, "rw");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "ICC_SRE_EL1"))) {
    return sexp(int64_t{18021}, "rw");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "ICC_IGRPEN0_EL1"))) {
    return sexp(int64_t{18022}, "rw");
  } else if (al_truthy(xa_air_ascii_eq_ci(name, "ICC_IGRPEN1_EL1"))) {
    return sexp(int64_t{18023}, "rw");
  } else {
    return nullptr;
  }
}

/// Checks that every operand in `args` has type `i64` for `l.isa`.
// local
[[nodiscard]] AlVal xa_air_v_check_isa_args(auto args, auto valtbl, auto fn_name, auto blk_name, auto src, auto errs) {
  if (al_is_null(args)) {
    return errs;
  } else {
    const auto ty = xa_air_v_op_type(al_head(args), valtbl);
    const auto e1 = [&]() -> AlVal {
      if ((!al_is_null(ty)) && al_truthy(xa_air_v_type_is_p(ty, "i64"))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          al_narrow<XaAirStrList>(errs),
          fn_name,
          blk_name,
          src,
          "l.isa operands must have type i64"
        );
      }
    }();
    return xa_air_v_check_isa_args(al_tail(args), valtbl, fn_name, blk_name, src, e1);
  }
}

/// Checks that every destination in `dsts` has type `i64` for `l.isa`.
// local
[[nodiscard]] AlVal xa_air_v_check_isa_dsts(auto dsts, auto fn_name, auto blk_name, auto src, auto errs) {
  if (al_is_null(dsts)) {
    return errs;
  } else {
    const auto ty = xa_air_v_param_type(al_head(dsts));
    const auto e1 = [&]() -> AlVal {
      if (al_truthy(xa_air_v_type_is_p(ty, "i64"))) {
        return errs;
      } else {
        return xa_air_v_push_err(
          al_narrow<XaAirStrList>(errs),
          fn_name,
          blk_name,
          src,
          "l.isa destinations must have type i64"
        );
      }
    }();
    return xa_air_v_check_isa_dsts(al_tail(dsts), fn_name, blk_name, src, e1);
  }
}

/// Fail-closed AIR verifier check for privileged `l.isa` instructions (kind, arity, i64 types, and sysreg allowlist).
[[nodiscard]] AlVal xa_air_v_check_isa_inst(auto inst, auto valtbl, auto fn_name, auto blk_name, auto errs) {
  const auto attrs = xa_air_inst_attrs(inst);
  const auto args = xa_air_inst_args(inst);
  const auto dsts = xa_air_inst_dsts(inst);
  const auto src = xa_air_inst_src(inst);
  const auto ka = xa_air_v_get_attr(attrs, "isa");
  const auto kind = al_if(((!al_is_null(ka)) && al_is_str(al_tail(ka))), [&]() { return al_tail(ka); }, [&]() { return nullptr; });
  const auto info = al_if(al_is_null(kind), [&]() { return nullptr; }, [&]() { return xa_air_isa_info(kind); });
  if (al_is_null(info)) {
    return xa_air_v_push_err(
      al_narrow<XaAirStrList>(errs),
      fn_name,
      blk_name,
      src,
      "l.isa requires valid (attr isa ...) kind"
    );
  } else {
    const auto nargs = al_nth(int64_t{1}, info);
    const auto ndsts = al_nth(int64_t{2}, info);
    const auto sdir = al_nth(int64_t{3}, info);
    const auto e1 = [&]() -> AlVal {
      if (xa_list_len(args) == nargs) {
        return errs;
      } else {
        return xa_air_v_push_err(
          al_narrow<XaAirStrList>(errs),
          fn_name,
          blk_name,
          src,
          al_cat("l.isa wrong arg count for ", kind)
        );
      }
    }();
    const auto e2 = [&]() -> AlVal {
      if (xa_list_len(dsts) == ndsts) {
        return e1;
      } else {
        return xa_air_v_push_err(
          e1,
          fn_name,
          blk_name,
          src,
          al_cat("l.isa wrong dst count for ", kind)
        );
      }
    }();
    const auto e3 = xa_air_v_check_isa_args(args, valtbl, fn_name, blk_name, src, e2);
    const auto e4 = xa_air_v_check_isa_dsts(dsts, fn_name, blk_name, src, e3);
    const auto sa = xa_air_v_get_attr(attrs, "sysreg");
    if (al_is_null(sdir)) {
      if (al_is_null(sa)) {
        return e4;
      } else {
        return xa_air_v_push_err(
          e4,
          fn_name,
          blk_name,
          src,
          al_cat("l.isa unexpected sysreg attr for ", kind)
        );
      }
    } else {
      const auto sname = al_if(((!al_is_null(sa)) && al_is_str(al_tail(sa))), [&]() { return al_tail(sa); }, [&]() { return nullptr; });
      const auto sinfo = al_if(al_is_null(sname), [&]() { return nullptr; }, [&]() { return xa_air_a64_sysreg_info(sname); });
      if (al_is_null(sinfo)) {
        return xa_air_v_push_err(
          e4,
          fn_name,
          blk_name,
          src,
          "l.isa unknown or disallowed AArch64 sysreg"
        );
      } else if (al_equal(sdir, "r") && al_equal(al_nth(int64_t{1}, sinfo), "wo")) {
        return xa_air_v_push_err(
          e4,
          fn_name,
          blk_name,
          src,
          al_cat("l.isa cannot read write-only sysreg ", sname)
        );
      } else if (al_equal(sdir, "w") && al_equal(al_nth(int64_t{1}, sinfo), "ro")) {
        return xa_air_v_push_err(
          e4,
          fn_name,
          blk_name,
          src,
          al_cat("l.isa cannot write read-only sysreg ", sname)
        );
      } else {
        return e4;
      }
    }
  }
}

/// True when every word of multi-word bitset `bs` is zero.
// local
[[nodiscard]] bool xa_air_v_bs_zero_loop(std::vector<int64_t> bs, int64_t i, int64_t nw) {
  if (i >= nw) {
    return true;
  } else if (!(al_vec_ref(bs, i) == int64_t{0})) {
    return false;
  } else {
    return xa_air_v_bs_zero_loop(bs, al_fx_add(i, int64_t{1}), nw);
  }
}

/// True when bitset `bs` (single `i64` for `nw = 1`, else `i64-vec` of `nw` words) is empty.
// local
[[nodiscard]] bool xa_air_v_bs_empty_p(auto bs, int64_t nw) {
  if (nw == int64_t{1}) {
    return (bs == int64_t{0});
  } else {
    return xa_air_v_bs_zero_loop(al_narrow<std::vector<int64_t>>(bs), int64_t{0}, nw);
  }
}

/// True when bit `bit` is set in bitset `bs`.
// local
[[nodiscard]] bool xa_air_v_bs_has_p(auto bs, int64_t bit, int64_t nw) {
  if (nw == int64_t{1}) {
    return (!((bs & al_shl(int64_t{1}, bit)) == int64_t{0}));
  } else {
    return (!((al_vec_ref(bs, al_fx_div(bit, int64_t{58})) & al_shl(int64_t{1}, al_mod(bit, int64_t{58}))) == int64_t{0}));
  }
}

/// Returns bitset `bs` with `bit` set (reusing `bs` when already set).
// local
[[nodiscard]] AlVal xa_air_v_bs_set(auto bs, int64_t bit, int64_t nw) {
  if (nw == int64_t{1}) {
    return (bs | al_shl(int64_t{1}, bit));
  } else {
    const auto w = al_fx_div(bit, int64_t{58});
    const auto m = al_shl(int64_t{1}, al_mod(bit, int64_t{58}));
    const auto old = al_vec_ref(bs, w);
    if (!((old & m) == int64_t{0})) {
      return bs;
    } else {
      return al_vec_set(bs, w, (old | m));
    }
  }
}

/// Returns bitset `bs` with `bit` cleared (reusing `bs` when already clear).
// local
[[nodiscard]] AlVal xa_air_v_bs_del(auto bs, int64_t bit, int64_t nw) {
  if (nw == int64_t{1}) {
    return (bs & (int64_t{-1} ^ al_shl(int64_t{1}, bit)));
  } else {
    const auto w = al_fx_div(bit, int64_t{58});
    const auto m = al_shl(int64_t{1}, al_mod(bit, int64_t{58}));
    const auto old = al_vec_ref(bs, w);
    if ((old & m) == int64_t{0}) {
      return bs;
    } else {
      return al_vec_set(bs, w, (old & (int64_t{-1} ^ m)));
    }
  }
}

/// True when every bit of `b` is already set in `a`.
// local
[[nodiscard]] bool xa_air_v_bs_sub_loop(std::vector<int64_t> a, std::vector<int64_t> b, int64_t i, int64_t nw) {
  if (i >= nw) {
    return true;
  } else if (!((al_vec_ref(b, i) & (int64_t{-1} ^ al_vec_ref(a, i))) == int64_t{0})) {
    return false;
  } else {
    return xa_air_v_bs_sub_loop(a, b, al_fx_add(i, int64_t{1}), nw);
  }
}

/// Fills `!i64-vec` `dst` with word-wise OR of `a` and `b`.
// local
// !unique: dst: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_air_v_bs_or_loop(std::vector<int64_t> a, std::vector<int64_t> b, int64_t i, int64_t nw, std::vector<int64_t> dst) {
  if (i >= nw) {
    return dst;
  } else {
    return xa_air_v_bs_or_loop(
      a,
      b,
      al_fx_add(i, int64_t{1}),
      nw,
      al_vec_set(dst, i, (al_vec_ref(a, i) | al_vec_ref(b, i)))
    );
  }
}

/// Union of bitsets `a` and `b`, returning `a` identically (zero allocation) whenever `b` is a subset of `a`.
// local
[[nodiscard]] AlVal xa_air_v_bs_or(auto a, auto b, int64_t nw) {
  if (nw == int64_t{1}) {
    return (a | b);
  } else if (al_eq(a, b)) {
    return a;
  } else if (xa_air_v_bs_sub_loop(
    al_narrow<std::vector<int64_t>>(a),
    al_narrow<std::vector<int64_t>>(b),
    int64_t{0},
    nw
  )) {
    return a;
  } else {
    return xa_air_v_bs_or_loop(
      al_narrow<std::vector<int64_t>>(a),
      al_narrow<std::vector<int64_t>>(b),
      int64_t{0},
      nw,
      al_i64_vec_make(nw, int64_t{0})
    );
  }
}

/// Registers `ptr` fparams, all block params, and `ptr` inst dsts into `(pmap nid has-ptr)` in one `!map` tail loop.
// local
// !unique: pmap: !map
[[nodiscard]] AlVal xa_air_v_p1_col_all(auto fparams, auto blocks, int64_t b, int64_t nb, auto bparams, bool b0_p, int64_t i, auto insts, int64_t ni, auto dsts, auto valtbl, AlMap pmap, int64_t nid, auto has_ptr) {
  if (al_is_pair(fparams)) {
    const auto p = al_head(fparams);
    const auto nm = xa_air_v_param_name(p);
    const auto is_p = al_or(
      xa_air_v_type_is_p(xa_air_v_param_type(p), "ptr"),
      [&]() -> AlVal {
        return xa_air_v_type_is_p(xa_air_v_val_type(nm, valtbl), "ptr");
      }
    );
    if (al_truthy(is_p) && (!(al_has(pmap, nm)))) {
      return xa_air_v_p1_col_all(
        al_tail(fparams),
        blocks,
        b,
        nb,
        bparams,
        b0_p,
        i,
        insts,
        ni,
        dsts,
        valtbl,
        al_put(pmap, nm, nid),
        al_fx_add(nid, int64_t{1}),
        true
      );
    } else {
      return xa_air_v_p1_col_all(
        al_tail(fparams),
        blocks,
        b,
        nb,
        bparams,
        b0_p,
        i,
        insts,
        ni,
        dsts,
        valtbl,
        pmap,
        nid,
        al_or(has_ptr, [&]() -> AlVal { return is_p; })
      );
    }
  } else if (al_is_pair(bparams)) {
    const auto p = al_head(bparams);
    const auto nm = xa_air_v_param_name(p);
    const auto is_p = al_and(
      b0_p,
      [&]() -> AlVal {
        return al_or(
          xa_air_v_type_is_p(xa_air_v_param_type(p), "ptr"),
          [&]() -> AlVal {
            return xa_air_v_type_is_p(xa_air_v_val_type(nm, valtbl), "ptr");
          }
        );
      }
    );
    if (!(al_has(pmap, nm))) {
      return xa_air_v_p1_col_all(
        nullptr,
        blocks,
        b,
        nb,
        al_tail(bparams),
        b0_p,
        i,
        insts,
        ni,
        dsts,
        valtbl,
        al_put(pmap, nm, nid),
        al_fx_add(nid, int64_t{1}),
        al_or(has_ptr, [&]() -> AlVal { return is_p; })
      );
    } else {
      return xa_air_v_p1_col_all(
        nullptr,
        blocks,
        b,
        nb,
        al_tail(bparams),
        b0_p,
        i,
        insts,
        ni,
        dsts,
        valtbl,
        pmap,
        nid,
        al_or(has_ptr, [&]() -> AlVal { return is_p; })
      );
    }
  } else if (al_is_pair(dsts)) {
    const auto d = al_head(dsts);
    const auto is_p = xa_air_v_type_is_p(xa_air_v_param_type(d), "ptr");
    const auto nm = al_if(al_truthy(is_p), [&]() { return xa_air_v_dst_name(d); }, [&]() { return nullptr; });
    if (al_truthy(is_p) && (!(al_has(pmap, nm)))) {
      return xa_air_v_p1_col_all(
        nullptr,
        blocks,
        b,
        nb,
        nullptr,
        false,
        i,
        insts,
        ni,
        al_tail(dsts),
        valtbl,
        al_put(pmap, nm, nid),
        al_fx_add(nid, int64_t{1}),
        true
      );
    } else {
      return xa_air_v_p1_col_all(
        nullptr,
        blocks,
        b,
        nb,
        nullptr,
        false,
        i,
        insts,
        ni,
        al_tail(dsts),
        valtbl,
        pmap,
        nid,
        al_or(has_ptr, [&]() -> AlVal { return is_p; })
      );
    }
  } else if (i < ni) {
    const auto ds = xa_air_inst_dsts(al_vec_ref(insts, i));
    return xa_air_v_p1_col_all(
      nullptr,
      blocks,
      b,
      nb,
      nullptr,
      false,
      al_fx_add(i, int64_t{1}),
      insts,
      ni,
      ds,
      valtbl,
      pmap,
      nid,
      has_ptr
    );
  } else if (b >= nb) {
    return al_list(pmap, nid, has_ptr);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto is = xa_air_blk_insts(blk);
    return xa_air_v_p1_col_all(
      nullptr,
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_blk_params(blk),
      (b == int64_t{0}),
      int64_t{0},
      is,
      al_len(is),
      nullptr,
      valtbl,
      pmap,
      nid,
      has_ptr
    );
  }
}

/// Seeds entry bitset with `ptr`-typed function or entry-block parameters.
// local
[[nodiscard]] AlVal xa_air_v_p1_bs_seed(auto params, auto valtbl, auto pmap, auto bs, int64_t nw) {
  if (al_is_null(params)) {
    return bs;
  } else {
    const auto p = al_head(params);
    const auto nm = xa_air_v_param_name(p);
    const auto is_p = al_or(
      xa_air_v_type_is_p(xa_air_v_param_type(p), "ptr"),
      [&]() -> AlVal {
        return xa_air_v_type_is_p(xa_air_v_val_type(nm, valtbl), "ptr");
      }
    );
    const auto bit = al_if(al_truthy(is_p), [&]() { return al_get(pmap, nm); }, [&]() { return nullptr; });
    return xa_air_v_p1_bs_seed(
      al_tail(params),
      valtbl,
      pmap,
      al_if(al_is_null(bit), [&]() { return bs; }, [&]() { return xa_air_v_bs_set(bs, bit, nw); }),
      nw
    );
  }
}

/// Clears all names in `dsts` from bitset `bs`.
// local
[[nodiscard]] AlVal xa_air_v_p1_bs_del_dsts(auto dsts, auto bs, auto pmap, int64_t nw) {
  if (al_is_null(dsts)) {
    return bs;
  } else {
    const auto bit = al_get(pmap, xa_air_v_dst_name(al_head(dsts)));
    return xa_air_v_p1_bs_del_dsts(
      al_tail(dsts),
      al_if(al_is_null(bit), [&]() { return bs; }, [&]() { return xa_air_v_bs_del(bs, bit, nw); }),
      pmap,
      nw
    );
  }
}

/// Clears all names in `params` from bitset `bs`.
// local
[[nodiscard]] AlVal xa_air_v_p1_bs_del_params(auto params, auto bs, auto pmap, int64_t nw) {
  if (al_is_null(params)) {
    return bs;
  } else {
    const auto bit = al_get(pmap, xa_air_v_param_name(al_head(params)));
    return xa_air_v_p1_bs_del_params(
      al_tail(params),
      al_if(al_is_null(bit), [&]() { return bs; }, [&]() { return xa_air_v_bs_del(bs, bit, nw); }),
      pmap,
      nw
    );
  }
}

/// Adds all `ptr`-typed names in `dsts` to bitset `bs`.
// local
[[nodiscard]] AlVal xa_air_v_p1_bs_add_ptrs(auto dsts, auto bs, auto pmap, int64_t nw) {
  if (al_is_null(dsts)) {
    return bs;
  } else {
    const auto d = al_head(dsts);
    const auto bit = al_if(al_truthy(xa_air_v_type_is_p(xa_air_v_param_type(d), "ptr")), [&]() { return al_get(pmap, xa_air_v_dst_name(d)); }, [&]() { return nullptr; });
    return xa_air_v_p1_bs_add_ptrs(
      al_tail(dsts),
      al_if(al_is_null(bit), [&]() { return bs; }, [&]() { return xa_air_v_bs_set(bs, bit, nw); }),
      pmap,
      nw
    );
  }
}

/// True when any top-level `var` operand of `args` is set in bitset `bs`.
// local
[[nodiscard]] AlVal xa_air_v_p1_bs_args_any_p(auto args, auto bs, auto pmap, int64_t nw) {
  if (al_is_null(args)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    al_truthy([&]() -> AlVal {
      const auto bit = al_get(pmap, xa_air_v_op_arg1(al_head(args)));
      return ((!al_is_null(bit)) && xa_air_v_bs_has_p(bs, bit, nw));
    }())) {
    return true;
  } else {
    return xa_air_v_p1_bs_args_any_p(al_tail(args), bs, pmap, nw);
  }
}

/// True when a store or atomic writes a live SSA `ptr` (set in `defd`) into memory.
// local
[[nodiscard]] AlVal xa_air_v_p1_bs_stores_ptr_p(auto opstr, auto args, auto defd, auto pmap, int64_t nw) {
  return al_and(
    xa_air_v_ptr_mem_store_op_p(opstr),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto v = xa_air_v_last_arg(args);
        return al_and(
          al_eq(xa_air_v_op_tag(v), al_sym("var")),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto bit = al_get(pmap, xa_air_v_op_arg1(v));
              return ((!al_is_null(bit)) && xa_air_v_bs_has_p(defd, bit, nw));
            }();
          }
        );
      }();
    }
  );
}

/// Emits Rule P1 errors for any variable in `vars` set in `poisoned`.
// local
[[nodiscard]] AlVal xa_air_v_p1_bs_chk_vars(auto vars, auto poisoned, auto pmap, int64_t nw, auto fn_name, auto blk_name, auto src, auto errs) {
  if (al_is_null(vars)) {
    return errs;
  } else {
    const auto vn = al_head(vars);
    const auto bit = al_get(pmap, vn);
    if ((!al_is_null(bit)) && xa_air_v_bs_has_p(poisoned, bit, nw)) {
      return xa_air_v_p1_bs_chk_vars(
        al_tail(vars),
        poisoned,
        pmap,
        nw,
        fn_name,
        blk_name,
        src,
        xa_air_v_push_err(
          al_narrow<XaAirStrList>(errs),
          fn_name,
          blk_name,
          src,
          al_cat("Rule P1 violation: ptr ", al_cat(al_str(vn), " used after a safepoint"))
        )
      );
    } else {
      return xa_air_v_p1_bs_chk_vars(al_tail(vars), poisoned, pmap, nw, fn_name, blk_name, src, errs);
    }
  }
}

/// Emits Rule P1 errors for any live heap `ptr` in `vars` passed to a safepointing unknown call.
// local
[[nodiscard]] AlVal xa_air_v_p1_bs_chk_call(auto vars, auto defd, auto pmap, int64_t nw, auto opstr, auto fn_name, auto blk_name, auto src, auto errs) {
  if (al_is_null(vars)) {
    return errs;
  } else {
    const auto vn = al_head(vars);
    const auto bit = al_get(pmap, vn);
    if ((!al_is_null(bit)) && xa_air_v_bs_has_p(defd, bit, nw)) {
      return xa_air_v_p1_bs_chk_call(
        al_tail(vars),
        defd,
        pmap,
        nw,
        opstr,
        fn_name,
        blk_name,
        src,
        xa_air_v_push_err(
          al_narrow<XaAirStrList>(errs),
          fn_name,
          blk_name,
          src,
          xa_cat4(
            "Rule P1 violation: live heap ptr ",
            al_str(vn),
            " passed to safepointing ",
            opstr
          )
        )
      );
    } else {
      return xa_air_v_p1_bs_chk_call(
        al_tail(vars),
        defd,
        pmap,
        nw,
        opstr,
        fn_name,
        blk_name,
        src,
        errs
      );
    }
  }
}

/// Transfers live and poisoned `ptr` bits from edge arguments `arg-ops` to block parameters `params`.
// local
[[nodiscard]] AlVal xa_air_v_p1_bs_edge_params(auto arg_ops, auto params, auto dout, auto pout, auto dacc, auto pacc, auto pmap, int64_t nw) {
  if (al_is_null(arg_ops) || al_is_null(params)) {
    return al_cons(dacc, pacc);
  } else {
    const auto aop = al_head(arg_ops);
    if (al_eq(xa_air_v_op_tag(aop), al_sym("var"))) {
      const auto abit = al_get(pmap, xa_air_v_op_arg1(aop));
      const auto pbit = al_get(pmap, xa_air_v_param_name(al_head(params)));
      if (al_is_null(abit) || al_is_null(pbit)) {
        return xa_air_v_p1_bs_edge_params(
          al_tail(arg_ops),
          al_tail(params),
          dout,
          pout,
          dacc,
          pacc,
          pmap,
          nw
        );
      } else {
        return xa_air_v_p1_bs_edge_params(
          al_tail(arg_ops),
          al_tail(params),
          dout,
          pout,
          al_if(xa_air_v_bs_has_p(dout, abit, nw), [&]() { return xa_air_v_bs_set(dacc, pbit, nw); }, [&]() { return dacc; }),
          al_if(xa_air_v_bs_has_p(pout, abit, nw), [&]() { return xa_air_v_bs_set(pacc, pbit, nw); }, [&]() { return pacc; }),
          pmap,
          nw
        );
      }
    } else {
      return xa_air_v_p1_bs_edge_params(
        al_tail(arg_ops),
        al_tail(params),
        dout,
        pout,
        dacc,
        pacc,
        pmap,
        nw
      );
    }
  }
}

/// Bitset twin of `xa-air-v-step-p1-insts`: skips `inst-vars` when `emit-p` is nil and operates on 58-bit word bitsets.
// local
[[nodiscard]] AlVal xa_air_v_p1_bs_step(auto insts, int64_t i, int64_t n, auto rstk, auto defd, auto poisoned, auto ctx, auto emit_p, auto blk_name, auto errs, auto hs) {
  if (i >= n) {
    return al_list(rstk, defd, poisoned, errs, hs);
  } else {
    const auto inst = al_vec_ref(insts, i);
    const auto op = xa_air_inst_op(inst);
    const auto opstr = al_if(al_is_str(op), [&]() { return op; }, [&]() { return al_str(op); });
    const auto args = xa_air_inst_args(inst);
    const auto dsts = xa_air_inst_dsts(inst);
    const auto pmap = al_at_c<0>(ctx);
    const auto nw = al_at_c<1>(ctx);
    const auto zbs = al_at_c<2>(ctx);
    const auto fn_map = al_at_c<5>(ctx);
    const auto priv_p = al_at_c<6>(ctx);
    const auto blkidx = al_at_c<4>(ctx);
    const auto p_empty = xa_air_v_bs_empty_p(poisoned, nw);
    const auto d_empty = xa_air_v_bs_empty_p(defd, nw);
    const auto ivars = al_if((al_truthy(emit_p) && ((!al_truthy(p_empty)) || (!al_truthy(d_empty)))), [&]() { return xa_air_v_inst_vars(inst); }, [&]() { return nullptr; });
    const auto e1 = [&]() -> AlVal {
      if ((!al_truthy(emit_p)) || al_truthy(p_empty)) {
        return errs;
      } else {
        return xa_air_v_p1_bs_chk_vars(
          ivars,
          poisoned,
          pmap,
          nw,
          al_at_c<8>(ctx),
          blk_name,
          xa_air_inst_src(inst),
          errs
        );
      }
    }();
    const auto sp_p = xa_air_v_is_safepoint_p(inst, fn_map, priv_p);
    const auto is_call = xa_air_v_any_call_op_p(opstr);
    const auto callee_known = al_and(
      sp_p,
      [&]() -> AlVal {
        return al_and(
          is_call,
          [&]() -> AlVal {
            return al_and(
              (al_equal(opstr, "call") || al_equal(opstr, "call.u")),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto cn = xa_air_v_callee_name(args);
                  return al_and((!al_is_null(cn)), [&]() -> AlVal { return xa_sb_has_p(cn, fn_map); });
                }();
              }
            );
          }
        );
      }
    );
    const auto e2 = [&]() -> AlVal {
      if (al_truthy(emit_p) &&
        al_truthy(sp_p) &&
        al_truthy(is_call) &&
        al_is_null(callee_known) &&
        (!al_truthy(d_empty))) {
        return xa_air_v_p1_bs_chk_call(
          ivars,
          defd,
          pmap,
          nw,
          opstr,
          al_at_c<8>(ctx),
          blk_name,
          xa_air_inst_src(inst),
          e1
        );
      } else {
        return e1;
      }
    }();
    const auto p1 = al_if((al_truthy(sp_p) && (!al_truthy(d_empty))), [&]() { return xa_air_v_bs_or(poisoned, defd, nw); }, [&]() { return poisoned; });
    const auto p2 = al_if((al_is_null(dsts) || xa_air_v_bs_empty_p(p1, nw)), [&]() { return p1; }, [&]() { return xa_air_v_p1_bs_del_dsts(dsts, p1, pmap, nw); });
    const auto d0 = [&]() -> AlVal {
      if (al_is_null(dsts)) {
        if (al_truthy(sp_p)) {
          return zbs;
        } else {
          return defd;
        }
      } else {
        return xa_air_v_p1_bs_add_ptrs(
          dsts,
          al_if(al_truthy(sp_p), [&]() { return zbs; }, [&]() { return defd; }),
          pmap,
          nw
        );
      }
    }();
    const auto d1 = [&]() -> AlVal {
      if ((!al_truthy(d_empty)) &&
        al_truthy(xa_air_v_p1_bs_stores_ptr_p(opstr, args, defd, pmap, nw))) {
        return xa_air_v_bs_set(d0, int64_t{0}, nw);
      } else {
        return d0;
      }
    }();
    const auto p3 = [&]() -> AlVal {
      if ((!al_is_null(dsts)) &&
        (!al_truthy(p_empty)) &&
        (al_truthy(xa_air_v_p1_bs_args_any_p(args, poisoned, pmap, nw)) ||
          (al_truthy(xa_air_v_ptr_mem_load_op_p(opstr)) &&
            xa_air_v_bs_has_p(poisoned, int64_t{0}, nw)))) {
        return xa_air_v_p1_bs_add_ptrs(dsts, p2, pmap, nw);
      } else {
        return p2;
      }
    }();
    const auto flags = xa_air_v_op_flags(xa_air_op_info(op));
    const auto cf = xa_air_v_stack_catch_frame(rstk);
    const auto is_ce = ((!((flags & int64_t{128}) == int64_t{0})) || al_equal(opstr, "h.catch.enter"));
    const auto need_hs = al_or(
      is_ce,
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(cf)),
          [&]() -> AlVal {
            return al_and((!(al_is_null(al_nth(int64_t{1}, cf)))), [&]() -> AlVal { return is_call; });
          }
        );
      }
    );
    const auto p3c = al_if((al_truthy(need_hs) && (!(xa_air_v_bs_empty_p(d1, nw)))), [&]() { return xa_air_v_bs_or(p3, d1, nw); }, [&]() { return p3; });
    const auto hs1 = al_if(((!al_is_null(cf)) && (!(al_is_null(al_nth(int64_t{1}, cf)))) && al_truthy(is_call)), [&]() { return al_cons(al_list(al_list(al_list(al_nth(int64_t{1}, cf), nullptr, true)), d1, p3c), hs); }, [&]() { return hs; });
    if (al_truthy(is_ce)) {
      const auto hes = xa_air_v_inst_handler_edges_args(args, blkidx, nullptr);
      const auto hid = al_if(al_is_pair(hes), [&]() { return al_head(al_head(hes)); }, [&]() { return nullptr; });
      return xa_air_v_p1_bs_step(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_cons(al_list(al_sym("catch"), hid, int64_t{0}, int64_t{0}), rstk),
        d1,
        p3,
        ctx,
        emit_p,
        blk_name,
        e2,
        al_cons(al_list(hes, d1, p3c), hs1)
      );
    } else if ((!((flags & int64_t{256}) == int64_t{0})) || al_equal(opstr, "h.catch.exit")) {
      const auto nr = [&]() -> AlVal {
        if (al_is_pair(rstk) &&
          al_is_pair(al_head(rstk)) &&
          al_eq(al_head(al_head(rstk)), al_sym("catch"))) {
          return al_tail(rstk);
        } else {
          return rstk;
        }
      }();
      return xa_air_v_p1_bs_step(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        nr,
        d1,
        p3,
        ctx,
        emit_p,
        blk_name,
        e2,
        hs1
      );
    } else if ((!((flags & int64_t{32}) == int64_t{0})) || al_equal(opstr, "h.arena.enter")) {
      return xa_air_v_p1_bs_step(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_cons(al_sym("arena"), rstk),
        d1,
        p3,
        ctx,
        emit_p,
        blk_name,
        e2,
        hs1
      );
    } else if ((!((flags & int64_t{64}) == int64_t{0})) || al_equal(opstr, "h.arena.exit")) {
      const auto nr = al_if((al_is_pair(rstk) && al_eq(al_head(rstk), al_sym("arena"))), [&]() { return al_tail(rstk); }, [&]() { return rstk; });
      return xa_air_v_p1_bs_step(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        nr,
        d1,
        p3,
        ctx,
        emit_p,
        blk_name,
        e2,
        hs1
      );
    } else {
      return xa_air_v_p1_bs_step(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        rstk,
        d1,
        p3,
        ctx,
        emit_p,
        blk_name,
        e2,
        hs1
      );
    }
  }
}

/// Propagates all queued `(edges dout pout)` groups into dense `!vec`/`!i64-vec` tables, then resumes `xa-air-v-p1-bs-df`.
// local
// !unique: din: !vec, pin: !vec, seen: !i64-vec, in_wl: !i64-vec
[[nodiscard]] AlVal xa_air_v_p1_bs_prop(auto edges, auto dout, auto pout, auto pending, auto wl, auto ctx, std::vector<AlVal> din, std::vector<AlVal> pin, std::vector<int64_t> seen, std::vector<int64_t> in_wl) {
  if (al_is_pair(edges)) {
    const auto ed = al_head(edges);
    const auto tb = al_head(ed);
    const auto blocks = al_at_c<3>(ctx);
    const auto pmap = al_at_c<0>(ctx);
    const auto nw = al_at_c<1>(ctx);
    const auto tparams = xa_air_blk_params(al_vec_ref(blocks, tb));
    const auto ep = [&]() -> AlVal {
      if (al_is_null(tparams)) {
        return al_cons(dout, pout);
      } else {
        return xa_air_v_p1_bs_edge_params(
          al_nth(int64_t{1}, ed),
          tparams,
          dout,
          pout,
          xa_air_v_p1_bs_del_params(tparams, dout, pmap, nw),
          xa_air_v_p1_bs_del_params(tparams, pout, pmap, nw),
          pmap,
          nw
        );
      }
    }();
    const auto ed_d = al_head(ep);
    const auto ed_p = al_tail(ep);
    const auto was_seen = (!(al_vec_ref(seen, tb) == int64_t{0}));
    const auto old_d = al_vec_ref(din, tb);
    const auto old_p = al_vec_ref(pin, tb);
    const auto new_d = al_if(al_truthy(was_seen), [&]() { return xa_air_v_bs_or(old_d, ed_d, nw); }, [&]() { return ed_d; });
    const auto new_p = al_if(al_truthy(was_seen), [&]() { return xa_air_v_bs_or(old_p, ed_p, nw); }, [&]() { return ed_p; });
    const auto chg = al_or(
      (!al_truthy(was_seen)),
      [&]() -> AlVal {
        return ((nw == int64_t{1}) ? ((!(old_d == new_d)) || (!(old_p == new_p))) : ((!(al_eq(old_d, new_d))) || (!(al_eq(old_p, new_p)))));
      }
    );
    const auto push_p = al_and(chg, [&]() -> AlVal { return (al_vec_ref(in_wl, tb) == int64_t{0}); });
    return xa_air_v_p1_bs_prop(
      al_tail(edges),
      dout,
      pout,
      pending,
      al_if(al_truthy(push_p), [&]() { return al_cons(tb, wl); }, [&]() { return wl; }),
      ctx,
      al_if(al_truthy(chg), [&]() { return al_vec_set(din, tb, new_d); }, [&]() { return din; }),
      al_if(al_truthy(chg), [&]() { return al_vec_set(pin, tb, new_p); }, [&]() { return pin; }),
      al_if(al_truthy(was_seen), [&]() { return seen; }, [&]() { return al_vec_set(seen, tb, int64_t{1}); }),
      al_if(al_truthy(push_p), [&]() { return al_vec_set(in_wl, tb, int64_t{1}); }, [&]() { return in_wl; })
    );
  } else if (al_is_pair(pending)) {
    const auto hs = al_head(pending);
    const auto raw = al_head(hs);
    const auto hedges = al_if((al_is_pair(raw) && al_is_pair(al_head(raw)) && al_is_int(al_head(al_head(raw)))), [&]() { return raw; }, [&]() { return xa_air_v_inst_handler_edges_args(raw, al_at_c<4>(ctx), nullptr); });
    return xa_air_v_p1_bs_prop(
      hedges,
      al_nth(int64_t{1}, hs),
      al_nth(int64_t{2}, hs),
      al_tail(pending),
      wl,
      ctx,
      din,
      pin,
      seen,
      in_wl
    );
  } else {
    return xa_air_v_p1_bs_df(wl, ctx, din, pin, seen, in_wl);
  }
}

/// Dense bitset forward fixpoint computing per-block Rule P1 live and poisoned `ptr` sets.
// local
// !unique: din: !vec, pin: !vec, seen: !i64-vec, in_wl: !i64-vec
[[nodiscard]] AlVal xa_air_v_p1_bs_df(auto wl, auto ctx, std::vector<AlVal> din, std::vector<AlVal> pin, std::vector<int64_t> seen, std::vector<int64_t> in_wl) {
  if (al_is_null(wl)) {
    return al_list(din, pin, seen);
  } else {
    const auto b = al_head(wl);
    const auto blocks = al_at_c<3>(ctx);
    const auto nw = al_at_c<1>(ctx);
    const auto rh = xa_sb_get(b, al_at_c<7>(ctx));
    const auto rstk = al_if(al_is_null(rh), [&]() { return nullptr; }, [&]() { return al_tail(rh); });
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto sres = xa_air_v_p1_bs_step(
      insts,
      int64_t{0},
      al_len(insts),
      rstk,
      al_vec_ref(din, b),
      al_vec_ref(pin, b),
      ctx,
      nullptr,
      nullptr,
      nullptr,
      nullptr
    );
    const auto orstk = al_head(sres);
    const auto dout = al_nth(int64_t{1}, sres);
    const auto pout = al_nth(int64_t{2}, sres);
    const auto hs0 = al_nth(int64_t{4}, sres);
    const auto term = xa_air_blk_term(blk);
    const auto cf = xa_air_v_stack_catch_frame(orstk);
    const auto hs = [&]() -> AlVal {
      if ((!al_is_null(term)) &&
        (!al_is_null(cf)) &&
        (!(al_is_null(al_nth(int64_t{1}, cf)))) &&
        al_equal([&]() -> AlVal {
          const auto to = xa_air_term_op(term);
          if (al_is_str(to)) {
            return to;
          } else {
            return al_str(to);
          }
        }(), "h.catch-ret")) {
        return al_cons(al_list(
          al_list(al_list(al_nth(int64_t{1}, cf), nullptr, true)),
          dout,
          al_if(xa_air_v_bs_empty_p(dout, nw), [&]() { return pout; }, [&]() { return xa_air_v_bs_or(pout, dout, nw); })
        ), hs0);
      } else {
        return hs0;
      }
    }();
    const auto tedges = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_v_term_edges_loop(xa_air_term_args(term), al_at_c<4>(ctx), nullptr); });
    return xa_air_v_p1_bs_prop(
      tedges,
      dout,
      pout,
      hs,
      al_tail(wl),
      ctx,
      din,
      pin,
      seen,
      al_vec_set(in_wl, b, int64_t{0})
    );
  }
}

/// Emits final Rule P1 diagnostics over all blocks using the converged dense bitsets `din`, `pin`, and `seen`.
// local
[[nodiscard]] AlVal xa_air_v_p1_bs_emit(auto blocks, int64_t b, int64_t nb, auto rpo_num, auto din, auto pin, auto seen, auto ctx, auto errs) {
  if (b >= nb) {
    return errs;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto bname = xa_air_blk_name(blk);
    const auto insts = xa_air_blk_insts(blk);
    const auto rh = xa_sb_get(b, al_at_c<7>(ctx));
    const auto rstk = al_if(al_is_null(rh), [&]() { return nullptr; }, [&]() { return al_tail(rh); });
    const auto zbs = al_at_c<2>(ctx);
    const auto ok = al_and(
      xa_sb_has_p(b, rpo_num),
      [&]() -> AlVal {
        return (!(al_vec_ref(seen, b) == int64_t{0}));
      }
    );
    const auto sres = xa_air_v_p1_bs_step(
      insts,
      int64_t{0},
      al_len(insts),
      rstk,
      al_if(al_truthy(ok), [&]() { return al_vec_ref(din, b); }, [&]() { return zbs; }),
      al_if(al_truthy(ok), [&]() { return al_vec_ref(pin, b); }, [&]() { return zbs; }),
      ctx,
      true,
      bname,
      errs,
      nullptr
    );
    const auto dout = al_nth(int64_t{1}, sres);
    const auto pout = al_nth(int64_t{2}, sres);
    const auto e1 = al_nth(int64_t{3}, sres);
    const auto term = xa_air_blk_term(blk);
    if (al_is_null(term)) {
      return xa_air_v_p1_bs_emit(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        rpo_num,
        din,
        pin,
        seen,
        ctx,
        e1
      );
    } else {
      const auto pmap = al_at_c<0>(ctx);
      const auto nw = al_at_c<1>(ctx);
      const auto fn_map = al_at_c<5>(ctx);
      const auto p_empty = xa_air_v_bs_empty_p(pout, nw);
      const auto d_empty = xa_air_v_bs_empty_p(dout, nw);
      const auto tvars = al_if((al_truthy(p_empty) && al_truthy(d_empty)), [&]() { return nullptr; }, [&]() { return xa_air_v_term_vars(term); });
      const auto e2 = [&]() -> AlVal {
        if (al_truthy(p_empty)) {
          return e1;
        } else {
          return xa_air_v_p1_bs_chk_vars(
            tvars,
            pout,
            pmap,
            nw,
            al_at_c<8>(ctx),
            bname,
            xa_air_term_src(term),
            e1
          );
        }
      }();
      const auto to = xa_air_term_op(term);
      const auto tc_op = al_if(al_is_str(to), [&]() { return to; }, [&]() { return al_str(to); });
      const auto tc_known = al_and(
        (!al_truthy(d_empty)),
        [&]() -> AlVal {
          return al_and(
            (al_equal(tc_op, "tailcall") || al_equal(tc_op, "tailcall.u")),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto cn = xa_air_v_callee_name(xa_air_term_args(term));
                return al_and((!al_is_null(cn)), [&]() -> AlVal { return xa_sb_has_p(cn, fn_map); });
              }();
            }
          );
        }
      );
      const auto e3 = [&]() -> AlVal {
        if ((!al_truthy(d_empty)) &&
          al_is_null(tc_known) &&
          al_truthy(xa_air_v_tailcall_safepoint_p(term, fn_map, al_at_c<6>(ctx)))) {
          return xa_air_v_p1_bs_chk_call(
            tvars,
            dout,
            pmap,
            nw,
            tc_op,
            al_at_c<8>(ctx),
            bname,
            xa_air_term_src(term),
            e2
          );
        } else {
          return e2;
        }
      }();
      return xa_air_v_p1_bs_emit(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        rpo_num,
        din,
        pin,
        seen,
        ctx,
        e3
      );
    }
  }
}

/// Builds an `n`-element list repeating `v`, tail-recursively.
// local
[[nodiscard]] std::vector<AlVal> xa_air_rep_val(int64_t n, auto v, auto acc) {
  if (n <= int64_t{0}) {
    return al_narrow<std::vector<AlVal>>(acc);
  } else {
    return xa_air_rep_val(al_fx_sub(n, int64_t{1}), v, al_cons(v, acc));
  }
}

/// Allocates a fresh unique `n`-element vector filled with `v` (Stage-0 safe alternative to `vec-make`).
// !unique: -> !vec
[[nodiscard]] std::vector<AlVal> xa_air_mk_vec_fill(int64_t n, auto v) {
  return al_vec_from_list(xa_air_rep_val(n, v, nullptr));
}

