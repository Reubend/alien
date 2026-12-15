// [Alien pure view (cpp) | 108 fns, 0 structs | 11 effectful]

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
template <typename C> inline auto al_vec_from_list(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;
  else { (void)xs; return std::vector<AlVal>{}; }
}
template <typename X, typename C> inline bool al_member(const X& x, const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    for (const auto& e : xs) { if (al_equal(x, e)) return true; }
    return false;
  } else { (void)x; (void)xs; return false; }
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
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
inline AlVal al_unquote_splice(AlVal x) { return x; }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_format_sexp(const AlVal&) { return {}; }
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline AlVal al_print_err(const AlVal&) { return nullptr; }
inline int64_t al_sys_time_ns() { return 0; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }

/// List of strings.
using XaoStrList = std::vector<std::string>;

/// List of symbols.
using XaoSymList = std::vector<AlSym>;

/// List of integer e-node / e-class IDs.
using XaoIntList = std::vector<int64_t>;

/// List of rewrite guard requirements ((var . kind) pairs).
using XaoReqList = std::vector<std::pair<AlSym, AlSym>>;

/// Set of string keys (type parameter scopes, seen theorem/binder names, visited module paths).
using XaoStrSet = std::unordered_map<std::string, bool>;

/// Unique linear builder for string sets.
using XaoUniqStrSet = std::unordered_map<std::string, bool>;

/// Set of symbol keys (built-in law names, relevant ops, impure functions, macro names).
using XaoSymSet = std::unordered_map<AlSym, bool>;

/// Unique linear builder for symbol sets.
using XaoUniqSymSet = std::unordered_map<AlSym, bool>;

/// Lexical/top-level shadow set: key present means the name is not the builtin; value `t` marks a genuine value
/// binding, `'type` a struct/ADT type name that names no runtime value (referencing it traps).
using XaoShadowSet = std::unordered_map<AlVal, AlVal>;

/// Unique linear builder for lexical/top-level shadow sets (same `t` vs `'type` value convention).
using XaoUniqShadowSet = std::unordered_map<AlVal, AlVal>;

/// Set of integer node/class IDs (reduced markers, visited extraction classes).
using XaoIntSet = std::unordered_map<int64_t, bool>;

/// Unique linear builder for integer ID sets.
using XaoUniqIntSet = std::unordered_map<int64_t, bool>;

/// Union-find parent table mapping e-node/e-class IDs to parent IDs.
using XaoIntMap = std::unordered_map<int64_t, int64_t>;

/// Unique linear builder for union-find parent tables.
using XaoUniqIntMap = std::unordered_map<int64_t, int64_t>;

/// Substitution environment mapping pattern variable symbols to e-class/e-node IDs.
using XaoSymIntMap = std::unordered_map<AlSym, int64_t>;

/// Unique linear builder for pattern-variable-to-ID environments.
using XaoUniqSymIntMap = std::unordered_map<AlSym, int64_t>;

/// Symbol-keyed map to strings (Lean 4 certificate variable-to-term environment).
using XaoSymStrMap = std::unordered_map<AlSym, std::string>;

/// Symbol-keyed map to arbitrary values (known int/fix/list var info, sexp substitution envs, pred envs).
using XaoSymAnyMap = std::unordered_map<AlSym, AlVal>;

/// Name-indexed map of compiled rewrite law vectors.
using XaoLawMap = std::unordered_map<AlSym, std::vector<AlVal>>;

/// Unique linear builder for name-indexed law maps.
using XaoUniqLawMap = std::unordered_map<AlSym, std::vector<AlVal>>;

/// E-graph raw node table mapping e-node IDs to node-data vectors.
using XaoRawTable = std::unordered_map<int64_t, std::vector<AlVal>>;

/// E-graph hash-cons table mapping canonical e-nodes to canonical e-node IDs.
using XaoHconsMap = std::unordered_map<AlVal, int64_t>;

/// Unique linear builder for e-graph hash-cons tables.
using XaoUniqHconsMap = std::unordered_map<AlVal, int64_t>;

/// E-graph class membership table mapping root class IDs to member node ID lists.
using XaoClassMap = std::unordered_map<int64_t, XaoIntList>;

/// Unique linear builder for e-graph class membership tables.
using XaoUniqClassMap = std::unordered_map<int64_t, XaoIntList>;

/// Operator index mapping operator symbols to lists of canonical e-node IDs.
using XaoOpnidsMap = std::unordered_map<AlSym, XaoIntList>;

/// Unique linear builder for operator-to-node-ID indices.
using XaoUniqOpnidsMap = std::unordered_map<AlSym, XaoIntList>;

/// Operator index mapping operator symbols to lists of directed rewrite rule vectors.
using XaoOpRulesMap = std::unordered_map<AlSym, std::vector<std::vector<AlVal>>>;

/// Sparse extraction costs for graphs too large for the packed table.
using XaoSparseCosts = std::unordered_map<int64_t, std::pair<int64_t, int64_t>>;

/// Unique builder preserves the same cost and node tie-breaks beyond the packed capacity.
using XaoUniqSparseCosts = std::unordered_map<int64_t, std::pair<int64_t, int64_t>>;

/// Proof-graph adjacency table mapping e-node IDs to incident edge records.
using XaoAdjMap = std::unordered_map<int64_t, std::vector<std::vector<AlVal>>>;

/// Unique linear builder for proof-graph adjacency tables.
using XaoUniqAdjMap = std::unordered_map<int64_t, std::vector<std::vector<AlVal>>>;

/// BFS parent table mapping visited e-node IDs to (parent-nid . (fwd-p . edge)) records.
using XaoBfsParMap = std::unordered_map<int64_t, std::pair<int64_t, std::pair<bool, std::vector<AlVal>>>>;

/// Unique linear builder for BFS parent tables.
using XaoUniqBfsParMap = std::unordered_map<int64_t, std::pair<int64_t, std::pair<bool, std::vector<AlVal>>>>;

/// Module export table mapping lowercased module names to exported shadow symbol sets.
using XaoModExports = std::unordered_map<std::string, XaoShadowSet>;

/// CLI options map keyed by option name strings.
using XaoOptsMap = std::unordered_map<std::string, AlVal>;

[[nodiscard]] int64_t xao_ast_size_loop(auto stk, int64_t acc);
[[nodiscard]] AlVal xao_needs_dec_loop(auto stk, auto mode);
[[nodiscard]] AlVal xao_needs_enc_loop(auto stk, auto check_sym);
[[nodiscard]] AlVal xao_proper_list_p(auto l);
[[nodiscard]] AlVal xao_improper_loop(auto stack, AlVal macros);
[[nodiscard]] AlVal xao_improper_walk(auto l, auto rest, auto whole, AlVal macros);
[[nodiscard]] AlVal xao_check_thread_qq(auto e, int64_t depth, AlVal macros);
[[nodiscard]] AlVal xao_check_thread_expr(auto expr, AlVal macros);
[[nodiscard]] bool xao_reader_macro_p(auto hd, AlVal macros);
[[nodiscard]] bool xao_macro_reserved_p(auto s);

/// Hygienic Result short-circuiting binders for (cons t val) / (cons nil err).
// macro
[[nodiscard]] AlVal xao_let_ok(auto bnds, const std::vector<AlVal>& body) {
  if (al_is_null(bnds)) {
    if (al_list_empty(body)) {
      return nullptr;
    } else if (al_list_empty(al_tail(body))) {
      return al_head(body);
    } else {
      return al_quasiquote(sexp(al_sym("progn"), al_unquote_splice(body)));
    }
  } else {
    const auto b = al_head(bnds);
    return al_quasiquote(sexp(
      al_sym("let"),
      sexp(sexp(al_sym("res#"), al_unquote(al_nth(int64_t{1}, b)))),
      sexp(
        al_sym("if"),
        sexp(al_sym("null"), sexp(al_sym("car"), al_sym("res#"))),
        al_sym("res#"),
        sexp(
          al_sym("let"),
          sexp(sexp(al_unquote(al_head(b)), sexp(al_sym("cdr"), al_sym("res#")))),
          sexp(al_sym("xao-let-ok"), al_unquote(al_tail(bnds)), al_unquote_splice(body))
        )
      )
    ));
  }
}

/// Hygienic Result short-circuiting binder that invokes a custom error handler on failure.
// macro
[[nodiscard]] AlVal xao_let_ok_or(auto err_fn, auto bnds, const std::vector<AlVal>& body) {
  if (al_is_null(bnds)) {
    if (al_list_empty(body)) {
      return nullptr;
    } else if (al_list_empty(al_tail(body))) {
      return al_head(body);
    } else {
      return al_quasiquote(sexp(al_sym("progn"), al_unquote_splice(body)));
    }
  } else {
    const auto b = al_head(bnds);
    return al_quasiquote(sexp(
      al_sym("let"),
      sexp(sexp(al_sym("res#"), al_unquote(al_nth(int64_t{1}, b)))),
      sexp(
        al_sym("if"),
        sexp(al_sym("null"), sexp(al_sym("car"), al_sym("res#"))),
        sexp(al_unquote(err_fn), sexp(al_sym("cdr"), al_sym("res#"))),
        sexp(
          al_sym("let"),
          sexp(sexp(al_unquote(al_head(b)), sexp(al_sym("cdr"), al_sym("res#")))),
          sexp(
            al_sym("xao-let-ok-or"),
            al_unquote(err_fn),
            al_unquote(al_tail(bnds)),
            al_unquote_splice(body)
          )
        )
      )
    ));
  }
}

/// Checked fixnum binary constant-folding helper (single-eval, zero capture).
// macro
[[nodiscard]] AlVal xao_fold_fx_bin(auto op, auto a, auto b) {
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(sexp(al_sym("a#"), al_unquote(a)), sexp(al_sym("b#"), al_unquote(b))),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("xao-fixnum-fits"), al_sym("a#")),
        sexp(al_sym("xao-fixnum-fits"), al_sym("b#"))
      ),
      sexp(al_sym("xao-fold-fixnum-result"), sexp(al_unquote(op), al_sym("a#"), al_sym("b#"))),
      sexp(al_sym("cons"), nullptr, nullptr)
    )
  ));
}

/// Concise law builder: quotes name, vars, lhs, rhs, fwd-pure, bwd-pure.
// macro
[[nodiscard]] AlVal xao_def_law(auto name, auto is_bidi, auto vars, auto lhs, auto rhs, const std::vector<AlVal>& opts) {
  const auto fp = al_list_head_or(opts, nullptr);
  const auto bp = al_if((al_is_pair(opts) && al_is_pair(al_tail(opts))), [&]() { return al_head(al_tail(opts)); }, [&]() { return nullptr; });
  const auto fr = al_if((al_is_pair(opts) && al_is_pair(al_tail(opts)) && al_is_pair(al_tail(al_tail(opts)))), [&]() { return al_nth(int64_t{2}, opts); }, [&]() { return nullptr; });
  const auto br = [&]() -> AlVal {
    if (al_is_pair(opts) &&
      al_is_pair(al_tail(opts)) &&
      al_is_pair(al_tail(al_tail(opts))) &&
      al_is_pair(al_tail(al_tail(al_tail(opts))))) {
      return al_nth(int64_t{3}, opts);
    } else {
      return nullptr;
    }
  }();
  return al_quasiquote(sexp(
    al_sym("xao-make-law-ex"),
    sexp(al_sym("quote"), al_unquote(name)),
    al_unquote(is_bidi),
    sexp(al_sym("quote"), al_unquote(vars)),
    sexp(al_sym("quote"), al_unquote(lhs)),
    sexp(al_sym("quote"), al_unquote(rhs)),
    sexp(al_sym("quote"), al_unquote(fp)),
    sexp(al_sym("quote"), al_unquote(bp)),
    al_unquote(fr),
    al_unquote(br)
  ));
}

/// Eager self-test runner (runs every form without short-circuiting) + kept check.
// macro
[[nodiscard]] AlVal xao_all_pass(const std::vector<AlVal>& forms) {
  if (al_list_empty(forms)) {
    return al_quasiquote(sexp(al_sym("not"), nullptr));
  } else if (al_list_empty(al_tail(forms))) {
    return al_head(forms);
  } else {
    return al_quasiquote(sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("ok#"), al_unquote(al_head(forms))),
        sexp(al_sym("rest#"), sexp(al_sym("xao-all-pass"), al_unquote_splice(al_tail(forms))))
      ),
      sexp(al_sym("and"), al_sym("ok#"), al_sym("rest#"))
    ));
  }
}

/// Self-test helper asserting that an expression survives optimization unchanged.
// macro
[[nodiscard]] AlVal xao_st_kept(auto name, auto expr, auto laws) {
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(sexp(al_sym("e#"), al_unquote(expr))),
    sexp(
      al_sym("xao-st-check-opt"),
      al_unquote(name),
      al_sym("e#"),
      al_sym("e#"),
      al_unquote(laws)
    )
  ));
}

/// Discovered pure macro (via alien-fmt --discover-macros)
/// Check that a form is a proper list of an exact length.
// macro
[[nodiscard]] AlVal xao_list_len_eq(auto xs, auto n) {
  return al_quasiquote(sexp(al_sym("fx="), sexp(al_sym("xao-proper-list-len"), al_unquote(xs)), al_unquote(n)));
}

/// Write text to stdout without duplicating a trailing newline.
// effects: !io
[[nodiscard]] AlVal xao_write_stdout(std::string s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return nullptr;
  } else if (al_at(s, int64_t{-1}) == int64_t{10}) {
    return al_print(al_sub(s, int64_t{0}, al_fx_sub(n, int64_t{1})));
  } else {
    return al_print(s);
  }
}

/// Write text to stderr, falling back to stdout if /dev/stderr is absent.
// effects: (!io !fs)
[[nodiscard]] AlVal xao_write_stderr(std::string s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return nullptr;
  } else if (!al_is_null(al_sys_stat("/dev/stderr"))) {
    if (al_at(s, int64_t{-1}) == int64_t{10}) {
      return al_print_err(al_sub(s, int64_t{0}, al_fx_sub(n, int64_t{1})));
    } else {
      return al_print_err(s);
    }
  } else {
    return xao_write_stdout(s);
  }
}

/// Report a fatal xa_opt CLI error to stderr and return exit code 1.
// effects: (!io !fs)
[[nodiscard]] int64_t xao_err(std::string msg) {
  (void)(xao_write_stderr(al_cat("xa_opt: error: ", msg, "\n")));
  return int64_t{1};
}

/// Tail-recursively prepend reversed list elements onto a tail (proper list or dotted atom) without stack growth.
[[nodiscard]] AlVal xao_rev_append(auto rxs, auto tail) {
  if (al_is_null(rxs)) {
    return tail;
  } else {
    return xao_rev_append(al_tail(rxs), al_cons(al_head(rxs), tail));
  }
}

/// Concatenate two proper lists in O(n) via tail-recursive reverse-append.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xao_append_fast(std::vector<A> xs, std::vector<A> ys) {
  return xao_rev_append(al_reverse(xs), ys);
}

/// Check that a value is a proper list whose every element satisfies a checked predicate.
[[nodiscard]] bool xao_proper_list_all_p(auto xs, std::function<bool(AlVal)> pred) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && al_truthy(pred(al_head(xs)))) {
    return xao_proper_list_all_p(al_tail(xs), pred);
  } else {
    return false;
  }
}

/// Tail-recursive proper-list length counter returning -1 on dotted lists.
[[nodiscard]] int64_t xao_proper_list_len_loop(auto xs, int64_t acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (al_is_pair(xs)) {
    return xao_proper_list_len_loop(al_tail(xs), al_fx_add(acc, int64_t{1}));
  } else {
    return int64_t{-1};
  }
}

/// Return the length of a proper list, or -1 if the value is improper/dotted.
[[nodiscard]] int64_t xao_proper_list_len(auto xs) {
  return xao_proper_list_len_loop(xs, int64_t{0});
}

/// Return true if a value is a non-nil symbol.
[[nodiscard]] bool xao_non_nil_sym_p(auto x) {
  return (al_is_sym(x) && (!al_is_null(x)));
}

/// Verify that every element of a proper list is a symbol (used for law variable lists).
[[nodiscard]] bool xao_all_symbols_p(auto xs) {
  return xao_proper_list_all_p(xs, symbolp);
}

/// Return true if a symbol is a valid effect parameter (!e, not a builtin cap, !pure, unique base, or containing '/').
[[nodiscard]] bool xao_eparam_sym_p(auto x) {
  return (xao_non_nil_sym_p(x) &&
    al_truthy([&]() -> AlVal {
      const auto raw = al_str(x);
      return al_and(
        (al_len(raw) > int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            (al_at_c<0>(raw) == int64_t{33}),
            [&]() -> AlVal {
              return al_and(
                (!al_truthy(xao_str_has_slash(raw))),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto low = al_string_downcase(al_sub(raw, int64_t{1}, al_len(raw)));
                    return ((!al_truthy(xao_cap_name_valid_p(low))) &&
                      (!(al_equal(low, "pure"))) &&
                      (!al_truthy(xao_type_fbip_base_p(low))));
                  }();
                }
              );
            }
          );
        }
      );
    }()));
}

/// Trait names name a Wave-T9C trait, never a builtin type, effect sigil or module-qualified symbol, so a constraint
/// naming one of those is malformed and must fail closed rather than silently type-check.
[[nodiscard]] bool xao_trait_name_p(auto x) {
  return (xao_non_nil_sym_p(x) &&
    al_truthy([&]() -> AlVal {
      const auto low = al_string_downcase(al_str(x));
      return ((al_len(low) > int64_t{0}) &&
        (!(al_at_c<0>(low) == int64_t{33})) &&
        (!al_truthy(xao_str_has_slash(low))) &&
        (!al_truthy(xao_reserved_type_alias_name_p(low))));
    }()));
}

/// Validate every trait name in a constrained generic binder `(tyvar Trait1 Trait2 ...)`, rejecting
/// non-trait names and duplicate trait bounds on the same type variable.
// local
[[nodiscard]] bool xao_trait_names_valid_loop(auto xs, auto seen) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return false;
  } else if (!xao_trait_name_p(al_head(xs))) {
    return false;
  } else {
    const auto low = al_string_downcase(al_str(al_head(xs)));
    if (al_has(seen, low)) {
      return false;
    } else {
      return xao_trait_names_valid_loop(al_tail(xs), al_put(seen, low, true));
    }
  }
}

/// Recognize a Wave-T9C constrained generic binder `(tyvar Trait1 ...)` in a def header tail; empty or
/// 1-element lists, non-symbol members, builtin types in trait position, or duplicate trait bounds are rejected.
[[nodiscard]] bool xao_fn_hdr_constraint_p(auto x) {
  return (al_is_pair(x) &&
    al_truthy(xao_proper_list_p(x)) &&
    al_is_pair(al_tail(x)) &&
    xao_non_nil_sym_p(al_head(x)) &&
    xao_trait_names_valid_loop(al_tail(x), AlMap{}));
}

/// Reduce a header-tail entry to the binder it introduces: the tyvar of a `(tyvar TraitName)` constraint, else itself.
[[nodiscard]] AlVal xao_fn_hdr_param_binder(auto p) {
  if (al_is_pair(p)) {
    return al_head(p);
  } else {
    return p;
  }
}

/// Validate generic type, constrained `(tyvar TraitName)`, and effect parameter symbols in a function header,
/// rejecting empty, duplicate, and invalid ! names.
[[nodiscard]] bool xao_fn_hdr_params_valid_loop(auto xs, auto seen) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return false;
  } else {
    const auto p0 = al_head(xs);
    const auto cstr = al_is_pair(p0);
    const auto p = xao_fn_hdr_param_binder(p0);
    if ((al_truthy(cstr) && (!xao_fn_hdr_constraint_p(p0))) || (!xao_non_nil_sym_p(p))) {
      return false;
    } else {
      const auto low = al_string_downcase(al_str(p));
      if (al_len(low) == int64_t{0}) {
        return false;
      } else if (al_at_c<0>(low) == int64_t{58}) {
        return false;
      } else if (al_truthy(xao_str_has_slash(low))) {
        return false;
      } else if (al_has(seen, low)) {
        return false;
      } else if (al_at_c<0>(low) == int64_t{33}) {
        if ((!al_truthy(cstr)) && xao_eparam_sym_p(p)) {
          return xao_fn_hdr_params_valid_loop(al_tail(xs), al_put(seen, low, true));
        } else {
          return false;
        }
      } else if (al_truthy(xao_reserved_type_alias_name_p(low))) {
        return false;
      } else {
        return xao_fn_hdr_params_valid_loop(al_tail(xs), al_put(seen, low, true));
      }
    }
  }
}

/// Tail-recursively extract either value type params (want-eff=nil) or effect params (want-eff=t) from a header tail,
/// reporting a constrained `(tyvar TraitName)` binder as the plain value type param `tyvar`.
[[nodiscard]] AlVal xao_fn_hdr_filter_params_loop(auto xs, bool want_eff, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto p0 = al_head(xs);
    const auto is_eff = al_and((!al_is_pair(p0)), [&]() -> AlVal { return xao_sym_bang_p(p0); });
    return xao_fn_hdr_filter_params_loop(
      al_tail(xs),
      want_eff,
      al_if(al_eq(is_eff, want_eff), [&]() { return al_cons(xao_fn_hdr_param_binder(p0), acc); }, [&]() { return acc; })
    );
  }
}

/// Validate a def/def-/defun/defun-local header: a non-empty symbol or (name p1 ...) of unique type, constrained
/// `(tyvar TraitName)`, and effect params, optionally followed by a non-empty Wave-T15 `:where` constraint tail.
[[nodiscard]] AlVal xao_fn_hdr_valid_p(auto hdr) {
  if (xao_non_nil_sym_p(hdr) && (al_len(al_str(hdr)) > int64_t{0})) {
    return true;
  } else if (al_is_pair(hdr) &&
    al_truthy(xao_proper_list_p(hdr)) &&
    xao_non_nil_sym_p(al_head(hdr)) &&
    (al_len(al_str(al_head(hdr))) > int64_t{0}) &&
    al_is_pair(al_tail(hdr)) &&
    al_is_pair(xao_t15_hdr_pre(al_tail(hdr))) &&
    xao_fn_hdr_params_valid_loop(xao_t15_hdr_pre(al_tail(hdr)), AlMap{}) &&
    al_truthy(xao_t15_hdr_where_ok_p(al_tail(hdr)))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Extract the function name symbol from a plain or parameterized (name p1 ...) function header, or nil if invalid.
[[nodiscard]] AlVal xao_fn_hdr_name(auto hdr) {
  if (al_truthy(xao_fn_hdr_valid_p(hdr))) {
    if (al_is_pair(hdr)) {
      return al_head(hdr);
    } else {
      return hdr;
    }
  } else {
    return nullptr;
  }
}

/// Extract value type parameters (excluding !e effect params, constrained binders reduced to their tyvar) from a
/// parameterized function header, or nil.
[[nodiscard]] AlVal xao_fn_hdr_tparams(auto hdr) {
  if (al_is_pair(hdr) && al_truthy(xao_fn_hdr_valid_p(hdr))) {
    return xao_fn_hdr_filter_params_loop(xao_t15_hdr_pre(al_tail(hdr)), false, nullptr);
  } else {
    return nullptr;
  }
}

/// Extract !e effect parameters from a parameterized function header, or nil.
[[nodiscard]] AlVal xao_fn_hdr_eparams(auto hdr) {
  if (al_is_pair(hdr) && al_truthy(xao_fn_hdr_valid_p(hdr))) {
    return xao_fn_hdr_filter_params_loop(xao_t15_hdr_pre(al_tail(hdr)), true, nullptr);
  } else {
    return nullptr;
  }
}

/// Prepend an element onto a list only if not already present (preserving membership uniqueness).
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xao_add_uniq_elem(A x, std::vector<A> xs) {
  if (al_truthy(al_member(x, xs))) {
    return xs;
  } else {
    return al_cons(x, xs);
  }
}

/// Prepend a symbol onto a list only if not already present.
[[nodiscard]] XaoSymList xao_add_uniq_sym(AlSym s, XaoSymList xs) {
  return xao_add_uniq_elem(s, xs);
}

/// Check whether an integer falls within Alien's signed 61-bit tagged fixnum range.
[[nodiscard]] AlVal xao_fixnum_fits(auto n) {
  return (al_is_int(n) &&
    (n >= int64_t{-1152921504606846976LL}) &&
    (n <= int64_t{1152921504606846975LL}));
}

/// Compute clamped non-negative elapsed milliseconds since a sys-time-ns timestamp.
// effects: !io
[[nodiscard]] AlVal xao_ms_since(auto t0) {
  const auto dt = (al_sys_time_ns() - t0);
  if (dt < int64_t{0}) {
    return int64_t{0};
  } else {
    return al_div(dt, int64_t{1000000});
  }
}

/// Format a nanosecond duration as milliseconds with one decimal place.
[[nodiscard]] AlVal xao_format_ms(auto dt_ns) {
  const auto safe_dt = al_if((dt_ns < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return dt_ns; });
  const auto tenths = al_div((safe_dt + int64_t{50000}), int64_t{100000});
  const auto whole = al_div(tenths, int64_t{10});
  const auto frac = al_mod(tenths, int64_t{10});
  return al_cat(al_str(whole), ".", al_str(frac));
}

/// Accumulate an unsigned decimal integer in signed 61-bit fixnum range, returning nil on invalid bytes or overflow.
[[nodiscard]] AlVal xao_parse_uint_loop(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto c = al_at(s, i);
    if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      const auto d = al_fx_sub(c, int64_t{48});
      if ((acc > int64_t{115292150460684697LL}) ||
        ((acc == int64_t{115292150460684697LL}) && (d > int64_t{5}))) {
        return nullptr;
      } else {
        return xao_parse_uint_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(al_fx_mul(acc, int64_t{10}), d)
        );
      }
    } else {
      return nullptr;
    }
  }
}

/// Parse a non-empty unsigned decimal string for CLI integer flags (--iters, --node-cap).
[[nodiscard]] AlVal xao_parse_uint(auto s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return nullptr;
  } else {
    return xao_parse_uint_loop(s, int64_t{0}, n, int64_t{0});
  }
}

/// Find the index of the final '/' byte in a path string, or -1 if none.
[[nodiscard]] AlVal xao_last_slash(auto s, auto i) {
  if (i < int64_t{0}) {
    return int64_t{-1};
  } else if (al_at(s, i) == int64_t{47}) {
    return i;
  } else {
    return xao_last_slash(s, al_fx_sub(i, int64_t{1}));
  }
}

/// Return the parent directory of a file path (used to locate sibling imported modules).
[[nodiscard]] AlVal xao_dirname(auto path) {
  const auto n = al_len(path);
  const auto idx = xao_last_slash(path, al_fx_sub(n, int64_t{1}));
  if (idx < int64_t{0}) {
    return ".";
  } else if (idx == int64_t{0}) {
    return "/";
  } else {
    return al_sub(path, int64_t{0}, idx);
  }
}

/// Join a directory path and filename with a single slash separator.
[[nodiscard]] AlVal xao_path_join(auto dir, auto name) {
  const auto n = al_len(dir);
  if (n == int64_t{0}) {
    return name;
  } else if (al_at(dir, int64_t{-1}) == int64_t{47}) {
    return al_cat(dir, name);
  } else {
    return al_cat(dir, "/", name);
  }
}

/// Return true if path exists and is not a directory according to sys-stat.
// effects: !fs-ro
[[nodiscard]] AlVal xao_regular_file_p(auto path) {
  const auto st = al_sys_stat(path);
  return ((!al_is_null(st)) && (!(al_truthy(al_nth(int64_t{3}, st)))));
}

/// Stat a path safely under xa-try, returning #(ok stat) on success or #(err msg) on I/O errors (EACCES/ELOOP).
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xao_try_stat(std::string path) {
  return al_try([=]() -> AlVal {
    return al_sys_stat(path);
  });
}

/// Probe whether path is an existing regular file, returning t, nil, or 'err on a stat I/O failure.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xao_mod_file_probe(std::string path) {
  const auto r = xao_try_stat(path);
  if (!(al_eq(al_at_c<0>(r), al_sym("ok")))) {
    return al_sym("err");
  } else {
    const auto st = al_at_c<1>(r);
    return ((!al_is_null(st)) && ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768}));
  }
}

/// Return true if path exists and is a regular file (S_IFREG) according to sys-stat.
// effects: (!fs-ro !try)
[[nodiscard]] bool xao_mod_file_p(std::string path) {
  return al_eq(xao_mod_file_probe(path), true);
}

/// Return true if path exists and is a directory according to sys-stat, failing closed on stat I/O errors.
// effects: (!fs-ro !try)
[[nodiscard]] bool xao_dir_p(std::string path) {
  const auto r = xao_try_stat(path);
  if (!(al_eq(al_at_c<0>(r), al_sym("ok")))) {
    return false;
  } else {
    const auto st = al_at_c<1>(r);
    return ((!al_is_null(st)) && (!(al_is_null(al_nth(int64_t{3}, st)))));
  }
}

/// Byte-scan loop checking for ASCII control bytes (< 32 or 127) in CLI paths.
[[nodiscard]] bool xao_has_bad_path_ctrl_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else {
    const auto c = al_at(s, i);
    if ((c < int64_t{32}) || (c == int64_t{127})) {
      return true;
    } else {
      return xao_has_bad_path_ctrl_loop(s, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Return true if a CLI path contains ASCII control bytes.
[[nodiscard]] bool xao_has_bad_path_ctrl_p(std::string s) {
  return xao_has_bad_path_ctrl_loop(s, int64_t{0}, al_len(s));
}

/// Validate every --lib-dir entry is non-empty, control-char-free, and an existing directory; return nil or an error message.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xao_validate_lib_dirs(XaoStrList dirs) {
  if (al_list_empty(dirs)) {
    return nullptr;
  } else {
    const auto ld = al_head(dirs);
    if ((al_len(ld) == int64_t{0}) || xao_has_bad_path_ctrl_p(ld)) {
      return al_cat("--lib-dir is invalid: ", ld);
    } else if (!xao_dir_p(ld)) {
      return al_cat("--lib-dir is not an existing directory: ", ld);
    } else {
      return xao_validate_lib_dirs(al_tail(dirs));
    }
  }
}

/// Return true if path is a regular file with at least one execute permission bit set.
// effects: !fs-ro
[[nodiscard]] AlVal xao_executable_p(auto path) {
  const auto st = al_sys_stat(path);
  return ((!al_is_null(st)) &&
    (!(al_truthy(al_nth(int64_t{3}, st)))) &&
    (!((al_nth(int64_t{2}, st) & int64_t{73}) == int64_t{0})));
}

/// Push vector elements in reverse index order onto an explicit traversal stack.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xao_push_vec_elems(std::vector<A> v, int64_t idx, std::vector<A> stk) {
  if (idx < int64_t{0}) {
    return stk;
  } else {
    return xao_push_vec_elems(v, al_fx_sub(idx, int64_t{1}), al_cons(al_at(v, idx), stk));
  }
}

/// Count atom children directly and queue only nested lists, treating a dotted tail as another atom.
[[nodiscard]] int64_t xao_ast_size_spine(auto xs, auto stk, int64_t acc) {
  if (al_is_null(xs)) {
    return xao_ast_size_loop(stk, acc);
  } else if (!al_is_pair(xs)) {
    return xao_ast_size_loop(stk, al_fx_add(acc, int64_t{1}));
  } else {
    const auto e = al_head(xs);
    if (al_is_pair(e) && (!(al_eq(al_head(e), al_sym("quote"))))) {
      return xao_ast_size_spine(al_tail(xs), al_cons(e, stk), acc);
    } else {
      return xao_ast_size_spine(al_tail(xs), stk, al_fx_add(acc, int64_t{1}));
    }
  }
}

/// Count queued, unquoted lists without allocating worklist cells for their atoms.
[[nodiscard]] int64_t xao_ast_size_loop(auto stk, int64_t acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    return xao_ast_size_spine(al_head(stk), al_tail(stk), acc);
  }
}

/// Compute the AST node count of a single expression for cost and stats reporting.
[[nodiscard]] int64_t xao_ast_size(auto expr) {
  if (al_is_pair(expr) && (!(al_eq(al_head(expr), al_sym("quote"))))) {
    return xao_ast_size_spine(expr, nullptr, int64_t{0});
  } else {
    return int64_t{1};
  }
}

/// Sum AST node counts across a list of top-level forms.
[[nodiscard]] AlVal xao_prog_ast_size_loop(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    return xao_prog_ast_size_loop(al_tail(forms), al_fx_add(acc, xao_ast_size(al_head(forms))));
  }
}

/// Compute total AST node count across an entire program for --stats.
[[nodiscard]] AlVal xao_prog_ast_size(auto forms) {
  return xao_prog_ast_size_loop(forms, int64_t{0});
}

/// f64 literals. The e-graph hash-conses leaves with `equal`, which identifies 0.0 with -0.0 (and never matches NaN), so
/// a raw f64 atom would let two different literals share one e-class. Literals are therefore carried through the
/// optimizer as the pure private call (%f64 "<canonical text>") -- distinct text, distinct leaf -- and turned back into
/// f64 atoms by xao-fl-dec before anything is printed. No built-in law rewrites an f64 expression: every arithmetic law
/// demands a proven fixnum/integer operand, and the folder only folds integer literals.
[[nodiscard]] AlVal xao_fl_enc(auto s) {
  return al_list(al_sym("%f64"), al_str(al_f64(s)));
}

/// Recognize the internal (%f64 "<text>") wrapper used to keep float leaves distinct in the e-graph.
[[nodiscard]] AlVal xao_fl_form_p(auto x) {
  return (al_is_pair(x) &&
    al_eq(al_head(x), al_sym("%f64")) &&
    al_is_pair(al_tail(x)) &&
    al_is_str(al_head(al_tail(x))) &&
    al_is_null(al_tail(al_tail(x))));
}

/// The encoding must be unforgeable: user symbols whose name starts with "%f64" are escaped by inserting a "~" after that
/// prefix ("%f64" -> "%f64~", "%f64~" -> "%f64~~", "%f64x" -> "%f64~x"), so the bare symbol %f64 (and the print-time
/// sentinels %f64pinf / %f64ninf) can only ever come from the encoder itself. Escaping is injective and undone on decode.
[[nodiscard]] AlVal xao_f64_pfx_p(auto n, auto k) {
  return (al_is_str(n) &&
    (al_len(n) >= k) &&
    (al_at_c<0>(n) == int64_t{37}) &&
    (al_at_c<1>(n) == int64_t{102}) &&
    (al_at_c<2>(n) == int64_t{54}) &&
    (al_at_c<3>(n) == int64_t{52}) &&
    ((k == int64_t{4}) || (al_at_c<4>(n) == int64_t{126})));
}

/// Fast byte-scan helper looking for any `%f64` substring starting at `i` via `bytes-find-byte` on `'%'`.
[[nodiscard]] AlVal xao_str_has_f64_pfx_loop(auto s, auto i, auto n) {
  if (al_fx_add(i, int64_t{4}) > n) {
    return nullptr;
  } else {
    const auto hit = al_bytes_find_byte(s, i, int64_t{37});
    if ((hit < int64_t{0}) || (al_fx_add(hit, int64_t{4}) > n)) {
      return nullptr;
    } else if ((al_at(s, al_fx_add(hit, int64_t{1})) == int64_t{102}) &&
      (al_at(s, al_fx_add(hit, int64_t{2})) == int64_t{54}) &&
      (al_at(s, al_fx_add(hit, int64_t{3})) == int64_t{52})) {
      return true;
    } else {
      return xao_str_has_f64_pfx_loop(s, al_fx_add(hit, int64_t{1}), n);
    }
  }
}

/// Quick pre-check for whether serialized text contains `%f64` so the print-mode float fixup pass can be skipped when absent.
[[nodiscard]] AlVal xao_str_has_f64_pfx_p(auto s) {
  return xao_str_has_f64_pfx_loop(s, int64_t{0}, al_len(s));
}

/// Escape user symbols starting with "%f64" by inserting '~' so the internal float wrapper is unforgeable.
[[nodiscard]] AlVal xao_esc_sym(auto x) {
  const auto n = al_str(x);
  if (al_truthy(xao_f64_pfx_p(n, int64_t{4}))) {
    return al_sym(al_cat("%f64~", al_sub(n, int64_t{4}, al_len(n))));
  } else {
    return x;
  }
}

/// Undo the "%f64~" escape on user symbols when decoding ASTs back to external form.
[[nodiscard]] AlVal xao_unesc_sym(auto x) {
  const auto n = al_str(x);
  if (al_truthy(xao_f64_pfx_p(n, int64_t{5}))) {
    return al_sym(al_cat("%f64", al_sub(n, int64_t{5}, al_len(n))));
  } else {
    return x;
  }
}

/// Decoders. mode 1 ("compare"): real f64 atoms (inf included), symbols unescaped -- equals the compiler reader's output.
/// mode 0 ("print"): +-inf become the symbols %f64pinf / %f64ninf and escaped symbols stay escaped; xao-format-out then
/// prints and rewrites those tokens to the literals 1e999 / -1e999 (format-program would print a bare, unreadable inf).
[[nodiscard]] AlVal xao_fl_lit(auto text, auto mode) {
  if ((mode == int64_t{0}) && al_equal(text, "inf")) {
    return al_sym("%f64pinf");
  } else if ((mode == int64_t{0}) && al_equal(text, "-inf")) {
    return al_sym("%f64ninf");
  } else {
    return al_f64(text);
  }
}

/// Check whether any element of a vector AST node requires float-wrapper decoding or `%f64~` symbol unescaping.
[[nodiscard]] AlVal xao_needs_dec_vec_p(auto v, auto i, auto mode) {
  if (i < int64_t{0}) {
    return nullptr;
  } else if (al_truthy(xao_needs_dec_loop(al_list(al_at(v, i)), mode))) {
    return true;
  } else {
    return xao_needs_dec_vec_p(v, al_fx_sub(i, int64_t{1}), mode);
  }
}

/// Worklist scan checking whether an AST contains any `%f64` float wrapper (or escaped `%f64~` symbol in compare mode) so unchanged trees avoid rebuilding.
[[nodiscard]] AlVal xao_needs_dec_loop(auto stk, auto mode) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_truthy(xao_fl_form_p(x))) {
      return true;
    } else if (al_is_pair(x)) {
      return xao_needs_dec_loop(al_cons(al_head(x), al_cons(al_tail(x), rem)), mode);
    } else if (al_is_vec(x)) {
      if (al_truthy(xao_needs_dec_vec_p(x, al_fx_sub(al_len(x), int64_t{1}), mode))) {
        return true;
      } else {
        return xao_needs_dec_loop(rem, mode);
      }
    } else if ((mode == int64_t{1}) && al_is_sym(x) && al_truthy(xao_f64_pfx_p(al_str(x), int64_t{5}))) {
      return true;
    } else {
      return xao_needs_dec_loop(rem, mode);
    }
  }
}

/// Self-tail-recursive O(1)-stack float-wrapper decoder over explicit list/vector continuation frames.
/// Frame kinds: 0 list spine #(0 tail rev-acc), 1 dotted tail #(1 rev-acc), 2 vector #(2 vec idx rev-acc).
// local
[[nodiscard]] AlVal xao_fl_dec_work(bool ret_p, auto val, std::vector<std::vector<AlVal>> stk, int64_t mode) {
  if (ret_p) {
    if (al_list_empty(stk)) {
      return val;
    } else {
      const auto fr = al_head(stk);
      const auto rest = al_tail(stk);
      const auto k = al_at_c<0>(fr);
      if (k == int64_t{0}) {
        const auto tail = al_at_c<1>(fr);
        const auto acc = al_cons(val, al_at_c<2>(fr));
        if (al_truthy(xao_fl_form_p(tail))) {
          return xao_fl_dec_work(
            true,
            xao_rev_append(acc, xao_fl_lit(al_head(al_tail(tail)), mode)),
            rest,
            mode
          );
        } else if (al_is_pair(tail)) {
          return xao_fl_dec_work(
            false,
            al_head(tail),
            al_cons(std::vector<AlVal>{int64_t{0}, al_tail(tail), acc}, rest),
            mode
          );
        } else if (al_is_null(tail)) {
          return xao_fl_dec_work(true, al_reverse(acc), rest, mode);
        } else {
          return xao_fl_dec_work(false, tail, al_cons(std::vector<AlVal>{int64_t{1}, acc}, rest), mode);
        }
      } else if (k == int64_t{1}) {
        return xao_fl_dec_work(true, xao_rev_append(al_at_c<1>(fr), val), rest, mode);
      } else {
        const auto v = al_at_c<1>(fr);
        const auto i = al_at_c<2>(fr);
        const auto acc = al_cons(val, al_at_c<3>(fr));
        if (i < int64_t{0}) {
          return xao_fl_dec_work(true, al_vec_from_list(acc), rest, mode);
        } else {
          return xao_fl_dec_work(
            false,
            al_at(v, i),
            al_cons(std::vector<AlVal>{int64_t{2}, v, al_fx_sub(i, int64_t{1}), acc}, rest),
            mode
          );
        }
      }
    }
  } else if (al_truthy(xao_fl_form_p(val))) {
    return xao_fl_dec_work(true, xao_fl_lit(al_head(al_tail(val)), mode), stk, mode);
  } else if (al_is_pair(val)) {
    return xao_fl_dec_work(
      false,
      al_head(val),
      al_cons(std::vector<AlVal>{int64_t{0}, al_tail(val), nullptr}, stk),
      mode
    );
  } else if (al_is_vec(val)) {
    const auto n = al_len(val);
    if (n == int64_t{0}) {
      return xao_fl_dec_work(true, val, stk, mode);
    } else {
      return xao_fl_dec_work(
        false,
        al_at(val, al_fx_sub(n, int64_t{1})),
        al_cons(std::vector<AlVal>{int64_t{2}, val, al_fx_sub(n, int64_t{2}), nullptr}, stk),
        mode
      );
    }
  } else if ((mode == int64_t{1}) && al_is_sym(val)) {
    return xao_fl_dec_work(true, xao_unesc_sym(val), stk, mode);
  } else {
    return xao_fl_dec_work(true, val, stk, mode);
  }
}

/// Decode `(%f64 <text>)` wrappers back into `f64` literals (or print sentinels) and unescape `%f64~` symbols in O(1) stack.
[[nodiscard]] AlVal xao_fl_dec_m_core(auto x, auto mode) {
  return xao_fl_dec_work(false, x, {}, al_narrow<int64_t>(mode));
}

/// Recursively decode internal float wrappers and symbol escapes in compare (1) or print (0) mode.
[[nodiscard]] AlVal xao_fl_dec_m(auto x, auto mode) {
  if (al_truthy(xao_needs_dec_loop(al_list(x), mode))) {
    return xao_fl_dec_m_core(x, mode);
  } else {
    return x;
  }
}

/// Decode an optimizer AST back into compiler-equivalent S-expressions with real f64 atoms.
[[nodiscard]] AlVal xao_fl_dec(auto x) {
  return xao_fl_dec_m(x, int64_t{1});
}

/// ---- print-back: format-program on the print-mode tree, then a string/|sym|-aware token rewrite ----
/// Return true if a byte delimits S-expression atoms during print-back token fixup.
[[nodiscard]] AlVal xao_tok_delim_p(auto c) {
  return ((c == int64_t{32}) ||
    (c == int64_t{9}) ||
    (c == int64_t{10}) ||
    (c == int64_t{13}) ||
    (c == int64_t{40}) ||
    (c == int64_t{41}) ||
    (c == int64_t{59}) ||
    (c == int64_t{34}) ||
    (c == int64_t{39}) ||
    (c == int64_t{44}) ||
    (c == int64_t{96}));
}

/// Advance past a line comment up to the terminating newline or end of text.
[[nodiscard]] int64_t xao_skip_comment(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return n;
  } else if (al_at(s, i) == int64_t{10}) {
    return i;
  } else {
    return xao_skip_comment(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Scan forward to the next delimiter byte to isolate one printed atom token.
[[nodiscard]] AlVal xao_tok_end(auto s, auto i, auto n) {
  if ((i < n) && (!(al_truthy(xao_tok_delim_p(al_at(s, i)))))) {
    return xao_tok_end(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Scan past a double-quoted string literal (honoring backslash escapes) during print-back fixup.
[[nodiscard]] AlVal xao_str_end(auto s, auto i, auto n) {
  if (i >= n) {
    return n;
  } else if (al_at(s, i) == int64_t{92}) {
    return xao_str_end(s, al_fx_add(i, int64_t{2}), n);
  } else if (al_at(s, i) == int64_t{34}) {
    return al_fx_add(i, int64_t{1});
  } else {
    return xao_str_end(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Scan past a |...| bar-quoted symbol (honoring backslash escapes), returning -1 if unterminated.
[[nodiscard]] AlVal xao_bar_end(auto s, auto i, auto n) {
  if (i >= n) {
    return int64_t{-1};
  } else if (al_at(s, i) == int64_t{92}) {
    return xao_bar_end(s, al_fx_add(i, int64_t{2}), n);
  } else if (al_at(s, i) == int64_t{124}) {
    return al_fx_add(i, int64_t{1});
  } else {
    return xao_bar_end(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Rewrite print-mode inf sentinels to readable 1e999/-1e999 literals and unescape %f64~ atoms.
[[nodiscard]] AlVal xao_rewrite_atom(auto tok) {
  if (al_equal(tok, "%f64pinf")) {
    return "1e999";
  } else if (al_equal(tok, "%f64ninf")) {
    return "-1e999";
  } else if (al_truthy(xao_f64_pfx_p(tok, int64_t{5}))) {
    return al_cat("%f64", al_sub(tok, int64_t{5}, al_len(tok)));
  } else {
    return tok;
  }
}

/// Append the pending unmodified source slice followed by a rewritten token into the string-builder accumulator.
[[nodiscard]] AlVal xao_fixup_flush(auto s, auto start, auto end, auto repl, auto acc) {
  const auto acc1 = al_if((end > start), [&]() { return al_cons(al_sub(s, start, end), acc); }, [&]() { return acc; });
  return al_cons(repl, acc1);
}

/// String- and |sym|-aware post-pass rewriting print-mode float sentinels without altering literal text.
[[nodiscard]] AlVal xao_fixup_loop(auto s, auto i, auto n, auto start, auto acc) {
  if (i >= n) {
    if (al_is_null(acc) && (start == int64_t{0})) {
      return s;
    } else {
      const auto acc1 = al_if((start < n), [&]() { return al_cons(al_sub(s, start, n), acc); }, [&]() { return acc; });
      return al_bytes_concat(al_reverse(acc1));
    }
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{34}) {
      return xao_fixup_loop(s, xao_str_end(s, al_fx_add(i, int64_t{1}), n), n, start, acc);
    } else if (c == int64_t{59}) {
      return xao_fixup_loop(
        s,
        xao_skip_comment(
          al_narrow<std::string>(s),
          al_fx_add(i, int64_t{1}),
          al_narrow<int64_t>(n)
        ),
        n,
        start,
        acc
      );
    } else if (c == int64_t{124}) {
      const auto e = xao_bar_end(s, al_fx_add(i, int64_t{1}), n);
      if (e < int64_t{0}) {
        return xao_fixup_loop(s, n, n, start, acc);
      } else if ((al_fx_sub(e, i) >= int64_t{7}) &&
        (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{37}) &&
        (al_at(s, al_fx_add(i, int64_t{2})) == int64_t{102}) &&
        (al_at(s, al_fx_add(i, int64_t{3})) == int64_t{54}) &&
        (al_at(s, al_fx_add(i, int64_t{4})) == int64_t{52}) &&
        (al_at(s, al_fx_add(i, int64_t{5})) == int64_t{126})) {
        const auto repl = al_cat("|%f64", al_sub(s, al_fx_add(i, int64_t{6}), al_fx_sub(e, int64_t{1})), "|");
        return xao_fixup_loop(s, e, n, e, xao_fixup_flush(s, start, i, repl, acc));
      } else {
        return xao_fixup_loop(s, e, n, start, acc);
      }
    } else if (al_truthy(xao_tok_delim_p(c))) {
      return xao_fixup_loop(s, al_fx_add(i, int64_t{1}), n, start, acc);
    } else if (c == int64_t{37}) {
      const auto e = xao_tok_end(s, i, n);
      const auto tok = al_sub(s, i, e);
      const auto rtok = xao_rewrite_atom(tok);
      if (al_eq(rtok, tok)) {
        return xao_fixup_loop(s, e, n, start, acc);
      } else {
        return xao_fixup_loop(s, e, n, e, xao_fixup_flush(s, start, i, rtok, acc));
      }
    } else {
      return xao_fixup_loop(s, xao_tok_end(s, i, n), n, start, acc);
    }
  }
}

/// Render optimized AST forms to readable Alien source with exact f64 and escaped-symbol round-tripping.
[[nodiscard]] AlVal xao_format_out(auto forms) {
  const auto txt = format_program(xao_fl_dec_m(forms, int64_t{0}));
  if (al_truthy(xao_str_has_f64_pfx_p(txt))) {
    return xao_fixup_loop(txt, int64_t{0}, al_len(txt), int64_t{0}, nullptr);
  } else {
    return txt;
  }
}

/// Reader: the compiler's own builtin parse-lisp (authoritative: |...| symbols, strings, comments, #( ), quotes, dots and
/// f64 literals all tokenize exactly as the compiler does). f64 atoms are then carried as (%f64 "text") leaves (see above).
[[nodiscard]] AlVal xao_needs_enc_vec_p(auto v, auto i, auto check_sym) {
  if (i < int64_t{0}) {
    return nullptr;
  } else if (al_truthy(xao_needs_enc_loop(al_list(al_at(v, i)), check_sym))) {
    return true;
  } else {
    return xao_needs_enc_vec_p(v, al_fx_sub(i, int64_t{1}), check_sym);
  }
}

/// Worklist scan checking whether an AST contains any `f64` value (or `%f64`-prefixed symbol when `check-sym` is set) so float-free trees skip encoding.
[[nodiscard]] AlVal xao_needs_enc_loop(auto stk, auto check_sym) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_pair(x)) {
      return xao_needs_enc_loop(al_cons(al_head(x), al_cons(al_tail(x), rem)), check_sym);
    } else if (al_is_f64(x)) {
      return true;
    } else if (al_truthy(check_sym) && al_is_sym(x)) {
      if (al_truthy(xao_f64_pfx_p(al_str(x), int64_t{4}))) {
        return true;
      } else {
        return xao_needs_enc_loop(rem, check_sym);
      }
    } else if (al_is_vec(x)) {
      if (al_truthy(xao_needs_enc_vec_p(x, al_fx_sub(al_len(x), int64_t{1}), check_sym))) {
        return true;
      } else {
        return xao_needs_enc_loop(rem, check_sym);
      }
    } else {
      return xao_needs_enc_loop(rem, check_sym);
    }
  }
}

/// Self-tail-recursive O(1)-stack float-wrapper encoder over explicit list/vector continuation frames.
/// Frame kinds: 0 list spine #(0 tail rev-acc), 1 dotted tail #(1 rev-acc), 2 vector #(2 vec idx rev-acc).
// local
[[nodiscard]] AlVal xao_enc_work(bool ret_p, auto val, std::vector<std::vector<AlVal>> stk) {
  if (ret_p) {
    if (al_list_empty(stk)) {
      return val;
    } else {
      const auto fr = al_head(stk);
      const auto rest = al_tail(stk);
      const auto k = al_at_c<0>(fr);
      if (k == int64_t{0}) {
        const auto tail = al_at_c<1>(fr);
        const auto acc = al_cons(val, al_at_c<2>(fr));
        if (al_is_pair(tail)) {
          return xao_enc_work(
            false,
            al_head(tail),
            al_cons(std::vector<AlVal>{int64_t{0}, al_tail(tail), acc}, rest)
          );
        } else if (al_is_null(tail)) {
          return xao_enc_work(true, al_reverse(acc), rest);
        } else if (al_is_f64(tail)) {
          return xao_enc_work(true, xao_rev_append(acc, xao_fl_enc(tail)), rest);
        } else {
          return xao_enc_work(false, tail, al_cons(std::vector<AlVal>{int64_t{1}, acc}, rest));
        }
      } else if (k == int64_t{1}) {
        return xao_enc_work(true, xao_rev_append(al_at_c<1>(fr), val), rest);
      } else {
        const auto v = al_at_c<1>(fr);
        const auto i = al_at_c<2>(fr);
        const auto acc = al_cons(val, al_at_c<3>(fr));
        if (i < int64_t{0}) {
          return xao_enc_work(true, al_vec_from_list(acc), rest);
        } else {
          return xao_enc_work(
            false,
            al_at(v, i),
            al_cons(std::vector<AlVal>{int64_t{2}, v, al_fx_sub(i, int64_t{1}), acc}, rest)
          );
        }
      }
    }
  } else if (al_is_pair(val)) {
    return xao_enc_work(
      false,
      al_head(val),
      al_cons(std::vector<AlVal>{int64_t{0}, al_tail(val), nullptr}, stk)
    );
  } else if (al_is_vec(val)) {
    const auto n = al_len(val);
    if (n == int64_t{0}) {
      return xao_enc_work(true, val, stk);
    } else {
      return xao_enc_work(
        false,
        al_at(val, al_fx_sub(n, int64_t{1})),
        al_cons(std::vector<AlVal>{int64_t{2}, val, al_fx_sub(n, int64_t{2}), nullptr}, stk)
      );
    }
  } else if (al_is_f64(val)) {
    return xao_enc_work(true, al_list(al_sym("%f64"), al_str(val)), stk);
  } else if (al_is_sym(val)) {
    return xao_enc_work(true, xao_esc_sym(val), stk);
  } else {
    return xao_enc_work(true, val, stk);
  }
}

/// Wrap `f64` literals as `(%f64 <text>)` and escape `%f64`-prefixed user symbols in O(1) call stack.
[[nodiscard]] AlVal xao_enc_core(auto x) {
  return xao_enc_work(false, x, {});
}

/// Encode an AST for e-graph rewriting only when a fast pre-scan finds floats or (if `check-sym`) `%f64`-prefixed symbols.
[[nodiscard]] AlVal xao_enc_with_hint(auto x, auto check_sym) {
  if (al_truthy(xao_needs_enc_loop(al_list(x), check_sym))) {
    return xao_enc_core(x);
  } else {
    return x;
  }
}

/// Unquoted dotted code (a . b) is not a program the optimizer can walk: return the first offending form, else nil.
[[nodiscard]] AlVal xao_proper_list_p(auto l) {
  if (al_is_null(l)) {
    return true;
  } else if (al_is_pair(l)) {
    return xao_proper_list_p(al_tail(l));
  } else {
    return nullptr;
  }
}

/// Push the elements of a list onto the improper-check worklist as (form . qq-depth) items.
[[nodiscard]] AlVal xao_improper_push(auto xs, int64_t d, auto stk) {
  if (al_is_pair(xs)) {
    return xao_improper_push(al_tail(xs), d, al_cons(al_cons(al_head(xs), d), stk));
  } else {
    return stk;
  }
}

/// Push the elements of a vector (quasiquote templates evaluate unquotes inside #(...)) at qq depth d.
[[nodiscard]] AlVal xao_improper_push_vec(auto v, int64_t i, int64_t d, auto stk) {
  if (i < int64_t{0}) {
    return stk;
  } else {
    return xao_improper_push_vec(
      v,
      al_fx_sub(i, int64_t{1}),
      d,
      al_cons(al_cons(al_at(v, i), d), stk)
    );
  }
}

/// True when a code list spine is proper and does not end in an encoded dotted float tail (the reader's (a . 1.5)).
[[nodiscard]] bool xao_code_spine_ok_p(auto l) {
  if (al_is_null(l)) {
    return true;
  } else if (!al_is_pair(l)) {
    return false;
  } else if (al_truthy(xao_fl_form_p(l))) {
    return false;
  } else {
    return xao_code_spine_ok_p(al_tail(l));
  }
}

/// Accept a defmacro parameter list that is proper or ends in a dotted rest symbol `(a . rest)`, as the compiler does
/// (an encoded dotted float tail `(a . 1.5)` is not a rest symbol).
[[nodiscard]] AlVal xao_macro_params_ok_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_truthy(xao_fl_form_p(ps))) {
    return nullptr;
  } else if (al_is_pair(ps)) {
    return xao_macro_params_ok_p(al_tail(ps));
  } else {
    return (al_is_sym(ps) && (!(al_eq(ps, true))));
  }
}

/// Push case/match/recv-match clauses as code while skipping their data slots (case keys, match patterns); a
/// recv-match `((:after ms) ...)` head is code. Returns the new worklist, or (nil . clause) for a malformed clause.
[[nodiscard]] AlVal xao_improper_push_clauses(auto cls, AlSym kind, auto stk) {
  if (!al_is_pair(cls)) {
    return al_cons(true, stk);
  } else if (!al_is_pair(al_head(cls))) {
    return xao_improper_push_clauses(al_tail(cls), kind, stk);
  } else {
    const auto cl = al_head(cls);
    const auto after_p = (al_eq(kind, al_sym("recv-match")) &&
      al_is_pair(al_head(cl)) &&
      al_is_sym(al_head(al_head(cl))) &&
      al_equal(al_string_downcase(al_str(al_head(al_head(cl)))), ":after"));
    if (!xao_code_spine_ok_p(cl)) {
      return al_cons(nullptr, cl);
    } else {
      const auto s0 = [&]() -> AlVal {
        if (al_eq(kind, al_sym("match")) ||
          (al_eq(kind, al_sym("recv-match")) && (!al_truthy(after_p)))) {
          return xao_t18_improper_push_pat(al_head(cl), stk);
        } else {
          return stk;
        }
      }();
      return xao_improper_push_clauses(
        al_tail(cls),
        kind,
        xao_improper_push(
          al_if(al_truthy(after_p), [&]() { return cl; }, [&]() { return al_tail(cl); }),
          int64_t{0},
          s0
        )
      );
    }
  }
}

/// Check one quasiquote template node at depth d >= 1: dotted data is fine, (unquote x) at depth 1 is code again.
[[nodiscard]] AlVal xao_improper_qq(auto x, int64_t d, auto rest, AlVal macros) {
  const auto hd = al_head(x);
  if (al_eq(hd, al_sym("quasiquote"))) {
    if (xao_code_spine_ok_p(al_tail(x))) {
      return xao_improper_loop(xao_improper_push(al_tail(x), al_fx_add(d, int64_t{1}), rest), macros);
    } else {
      return x;
    }
  } else if (al_eq(hd, al_sym("unquote")) || al_eq(hd, al_sym("unquote-splicing"))) {
    if (xao_code_spine_ok_p(al_tail(x))) {
      return xao_improper_loop(xao_improper_push(al_tail(x), al_fx_sub(d, int64_t{1}), rest), macros);
    } else {
      return x;
    }
  } else {
    return xao_improper_loop(
      al_cons(al_cons(al_head(x), d), al_cons(al_cons(al_tail(x), d), rest)),
      macros
    );
  }
}

/// Iterative worklist of (form . qq-depth) items: depth 0 is code where dotted lists are rejected, depth > 0 is
/// quasiquote template data (dotted allowed). Data slots are skipped: quote, case keys, match patterns, defmacro rest
/// params and the arguments of calls headed by a name in `macros`.
[[nodiscard]] AlVal xao_improper_loop(auto stack, AlVal macros) {
  if (al_is_null(stack)) {
    return nullptr;
  } else {
    const auto it = al_head(stack);
    const auto x = al_head(it);
    const auto d = al_tail(it);
    const auto rest = al_tail(stack);
    if (al_is_vec(x)) {
      return xao_improper_loop(
        al_if((d > int64_t{0}), [&]() { return xao_improper_push_vec(x, al_fx_sub(al_len(x), int64_t{1}), d, rest); }, [&]() { return rest; }),
        macros
      );
    } else if (!al_is_pair(x)) {
      return xao_improper_loop(rest, macros);
    } else if (al_truthy(xao_fl_form_p(x))) {
      return xao_improper_loop(rest, macros);
    } else if (d > int64_t{0}) {
      return xao_improper_qq(x, d, rest, macros);
    } else if (al_eq(al_head(x), al_sym("quote"))) {
      if (xao_code_spine_ok_p(al_tail(x))) {
        return xao_improper_loop(rest, macros);
      } else {
        return x;
      }
    } else if (al_eq(al_head(x), al_sym("quasiquote"))) {
      return xao_improper_qq(x, int64_t{0}, rest, macros);
    } else if (al_eq(al_head(x), al_sym("defmacro")) &&
      xao_code_spine_ok_p(x) &&
      al_is_pair(al_tail(x)) &&
      al_is_pair(al_tail(al_tail(x)))) {
      if (al_truthy(xao_macro_params_ok_p(al_nth(int64_t{2}, x)))) {
        return xao_improper_loop(
          xao_improper_push(al_tail(al_tail(al_tail(x))), int64_t{0}, rest),
          macros
        );
      } else {
        return al_nth(int64_t{2}, x);
      }
    } else if (al_eq(al_head(x), al_sym("case")) ||
      al_eq(al_head(x), al_sym("match")) ||
      al_eq(al_head(x), al_sym("recv-match"))) {
      if (!xao_code_spine_ok_p(x)) {
        return x;
      } else {
        const auto recv = al_eq(al_head(x), al_sym("recv-match"));
        const auto stk1 = al_if(((!al_truthy(recv)) && al_is_pair(al_tail(x))), [&]() { return al_cons(al_cons(al_head(al_tail(x)), int64_t{0}), rest); }, [&]() { return rest; });
        const auto pc = xao_improper_push_clauses(
          [&]() -> AlVal {
            if (al_truthy(recv)) {
              return al_tail(x);
            } else if (al_is_pair(al_tail(x))) {
              return al_tail(al_tail(x));
            } else {
              return nullptr;
            }
          }(),
          al_head(x),
          stk1
        );
        if (al_truthy(al_head(pc))) {
          return xao_improper_loop(al_tail(pc), macros);
        } else {
          return al_tail(pc);
        }
      }
    } else if (al_eq(al_head(x), al_sym("if-match")) || al_eq(al_head(x), al_sym("when-match"))) {
      if (!xao_code_spine_ok_p(x)) {
        return x;
      } else {
        const auto s1 = [&]() -> AlVal {
          if (al_is_pair(al_tail(x))) {
            return xao_t18_improper_push_pat(
              al_head(al_tail(x)),
              xao_improper_push(al_tail(al_tail(x)), int64_t{0}, rest)
            );
          } else {
            return rest;
          }
        }();
        return xao_improper_loop(s1, macros);
      }
    } else if (al_is_sym(al_head(x)) && xao_reader_macro_p(al_head(x), macros)) {
      if (xao_code_spine_ok_p(x)) {
        return xao_improper_loop(rest, macros);
      } else {
        return x;
      }
    } else {
      return xao_improper_walk(x, rest, x, macros);
    }
  }
}

/// Traverse one code list spine looking for a non-nil dotted tail outside quote.
[[nodiscard]] AlVal xao_improper_walk(auto l, auto rest, auto whole, AlVal macros) {
  if (al_is_pair(l)) {
    if (al_truthy(xao_fl_form_p(l))) {
      return whole;
    } else {
      return xao_improper_walk(
        al_tail(l),
        al_cons(al_cons(al_head(l), int64_t{0}), rest),
        whole,
        macros
      );
    }
  } else if (al_is_null(l)) {
    return xao_improper_loop(rest, macros);
  } else {
    return whole;
  }
}

/// Return the first improper (dotted) code form in a program treating calls to `macros` as data, or nil if none.
[[nodiscard]] AlVal xao_improper_code_m(std::vector<AlVal> forms, AlVal macros) {
  return xao_improper_loop(xao_improper_push(forms, int64_t{0}, nullptr), macros);
}

/// Return the first unquoted improper (dotted) code form in a program (no macro knowledge), or nil if none.
[[nodiscard]] AlVal xao_improper_code(auto forms) {
  return xao_improper_code_m(al_narrow<std::vector<AlVal>>(forms), AlMap{});
}

/// the compiler's error messages start with a capital letter; this tool reports them lower-cased (its historical wording)
[[nodiscard]] AlVal xao_lc_first(auto msg) {
  if (al_is_str(msg) && (al_len(msg) > int64_t{0})) {
    return al_cat(al_string_downcase(al_sub(msg, int64_t{0}, int64_t{1})), al_sub(msg, int64_t{1}, al_len(msg)));
  } else {
    return msg;
  }
}

/// Parse Alien source via pure builtin try-parse-lisp and encode f64 leaves for the e-graph.
[[nodiscard]] std::pair<bool, AlVal> xao_parse_lisp(std::string src) {
  const auto r = al_try_parse_lisp(src);
  if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
    return std::pair<bool, AlVal>{true, xao_enc_with_hint(
      al_at_c<1>(r),
      (al_bytes_find_byte(src, int64_t{0}, int64_t{37}) >= int64_t{0})
    )};
  } else {
    return std::pair<bool, AlVal>{nullptr, xao_lc_first(al_at_c<1>(r))};
  }
}

/// Thread-last (->>) step heads the compiler's xa-mac-thread-bad-head-p rejects (One Reader parity; a bound `t` is a
/// valid step, only `nil` is refused separately).
[[nodiscard]] bool xao_thread_bad_head_p(std::string hn) {
  return (al_equal(hn, "quote") ||
    al_equal(hn, "__xa_vec_lit") ||
    al_equal(hn, "if") ||
    al_equal(hn, "cond") ||
    al_equal(hn, "pack-dyn") ||
    al_equal(hn, "case") ||
    al_equal(hn, "match") ||
    al_equal(hn, "recv-match") ||
    al_equal(hn, "if-some") ||
    al_equal(hn, "when-some") ||
    al_equal(hn, "if-match") ||
    al_equal(hn, "when-match") ||
    al_equal(hn, "let") ||
    al_equal(hn, "let*") ||
    al_equal(hn, "par-let") ||
    al_equal(hn, "mv-let") ||
    al_equal(hn, "bind") ||
    al_equal(hn, "lambda") ||
    al_equal(hn, "progn") ||
    al_equal(hn, "and") ||
    al_equal(hn, "or") ||
    al_equal(hn, "def") ||
    al_equal(hn, "defun") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun-local") ||
    al_equal(hn, "struct") ||
    al_equal(hn, "defstruct") ||
    al_equal(hn, "data") ||
    al_equal(hn, "newtype") ||
    al_equal(hn, "module") ||
    al_equal(hn, "import") ||
    al_equal(hn, "export") ||
    al_equal(hn, "setq") ||
    al_equal(hn, "defvar") ||
    al_equal(hn, "while") ||
    al_equal(hn, "with-arena") ||
    al_equal(hn, "catch-return") ||
    al_equal(hn, "return-val") ||
    al_equal(hn, "values") ||
    al_equal(hn, "future") ||
    al_equal(hn, "map") ||
    al_equal(hn, "->>") ||
    al_equal(hn, "quasiquote") ||
    al_equal(hn, "unquote") ||
    al_equal(hn, "unquote-splicing") ||
    al_equal(hn, "defmacro"));
}

/// Validate ->> steps across a list of expressions, returning the first error string or nil.
[[nodiscard]] AlVal xao_check_thread_list(auto xs, AlVal macros) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto err = xao_check_thread_expr(al_head(xs), macros);
    if (al_is_null(err)) {
      return xao_check_thread_list(al_tail(xs), macros);
    } else {
      return err;
    }
  }
}

/// Validate ->> steps inside unquoted expressions nested within a quasiquoted vector literal.
[[nodiscard]] AlVal xao_check_thread_qq_vec(auto v, int64_t i, int64_t n, int64_t depth, AlVal macros) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto err = xao_check_thread_qq(al_at(v, i), depth, macros);
    if (al_is_null(err)) {
      return xao_check_thread_qq_vec(v, al_fx_add(i, int64_t{1}), n, depth, macros);
    } else {
      return err;
    }
  }
}

/// Validate ->> steps inside unquoted expressions nested within a quasiquoted list.
[[nodiscard]] AlVal xao_check_thread_qq_list(auto xs, int64_t depth, AlVal macros) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto err = xao_check_thread_qq(al_head(xs), depth, macros);
    if (al_is_null(err)) {
      return xao_check_thread_qq_list(al_tail(xs), depth, macros);
    } else {
      return err;
    }
  }
}

/// Track quasiquote nesting depth and validate ->> forms only when unquoted back to depth 0.
[[nodiscard]] AlVal xao_check_thread_qq(auto e, int64_t depth, AlVal macros) {
  if (al_is_vec(e)) {
    return xao_check_thread_qq_vec(e, int64_t{0}, al_len(e), depth, macros);
  } else if (!al_is_pair(e)) {
    return nullptr;
  } else if (al_truthy(xao_fl_form_p(e))) {
    return nullptr;
  } else if (al_is_sym(al_head(e)) && al_eq(al_head(e), al_sym("quasiquote"))) {
    if (al_truthy(xao_proper_list_p(al_tail(e)))) {
      return xao_check_thread_qq_list(al_tail(e), al_fx_add(depth, int64_t{1}), macros);
    } else {
      return nullptr;
    }
  } else if (al_is_sym(al_head(e)) &&
    (al_eq(al_head(e), al_sym("unquote")) || al_eq(al_head(e), al_sym("unquote-splicing")))) {
    if (al_truthy(xao_proper_list_p(al_tail(e)))) {
      if (depth <= int64_t{1}) {
        return xao_check_thread_list(al_tail(e), macros);
      } else {
        return xao_check_thread_qq_list(al_tail(e), al_fx_sub(depth, int64_t{1}), macros);
      }
    } else {
      return nullptr;
    }
  } else {
    const auto err = xao_check_thread_qq(al_head(e), depth, macros);
    if (al_is_null(err)) {
      return xao_check_thread_qq(al_tail(e), depth, macros);
    } else {
      return err;
    }
  }
}

/// Validate every pipeline step of a ->> form against forbidden heads and malformed step shapes. The compiler never
/// macro-expands a step head, so step arguments are code even when the head names a macro.
[[nodiscard]] AlVal xao_check_thread_steps(auto steps, AlVal macros) {
  if (al_is_null(steps)) {
    return nullptr;
  } else {
    const auto st = al_head(steps);
    if (al_is_sym(st)) {
      if (al_is_null(st) || xao_thread_bad_head_p(al_string_downcase(al_str(st)))) {
        return al_cat("Invalid ->> step: ", al_format_sexp(xao_fl_dec(st)));
      } else {
        return xao_check_thread_steps(al_tail(steps), macros);
      }
    } else if (al_is_pair(st) && (!al_truthy(xao_fl_form_p(st))) && al_truthy(xao_proper_list_p(st))) {
      const auto shd = al_head(st);
      if ((al_is_pair(shd) && (!al_truthy(xao_fl_form_p(shd)))) ||
        (al_is_sym(shd) &&
          (!al_is_null(shd)) &&
          (!xao_thread_bad_head_p(al_string_downcase(al_str(shd)))))) {
        const auto err = xao_check_thread_list(st, macros);
        if (al_is_null(err)) {
          return xao_check_thread_steps(al_tail(steps), macros);
        } else {
          return err;
        }
      } else {
        return al_cat("Invalid ->> step: ", al_format_sexp(xao_fl_dec(st)));
      }
    } else {
      return al_cat("Invalid ->> step: ", al_format_sexp(xao_fl_dec(st)));
    }
  }
}

/// Validate ->> steps in the RHS expressions of let/let*/par-let bindings.
[[nodiscard]] AlVal xao_check_thread_bnds(auto bnds, AlVal macros) {
  if (al_is_null(bnds)) {
    return nullptr;
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) && al_truthy(xao_proper_list_p(b)) && (xao_proper_list_len(b) == int64_t{2})) {
      const auto err = xao_check_thread_expr(al_head(al_tail(b)), macros);
      if (al_is_null(err)) {
        return xao_check_thread_bnds(al_tail(bnds), macros);
      } else {
        return err;
      }
    } else {
      return xao_check_thread_bnds(al_tail(bnds), macros);
    }
  }
}

/// Validate ->> steps across all clauses of a cond form.
[[nodiscard]] AlVal xao_check_thread_cond(auto cls, AlVal macros) {
  if (al_is_null(cls)) {
    return nullptr;
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && al_truthy(xao_proper_list_p(cl))) {
      const auto err = xao_check_thread_list(cl, macros);
      if (al_is_null(err)) {
        return xao_check_thread_cond(al_tail(cls), macros);
      } else {
        return err;
      }
    } else {
      return xao_check_thread_cond(al_tail(cls), macros);
    }
  }
}

/// Validate ->> steps across case branch bodies while skipping match key lists.
[[nodiscard]] AlVal xao_check_thread_case(auto cls, AlVal macros) {
  if (al_is_null(cls)) {
    return nullptr;
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && al_truthy(xao_proper_list_p(cl))) {
      const auto err = xao_check_thread_list(al_tail(cl), macros);
      if (al_is_null(err)) {
        return xao_check_thread_case(al_tail(cls), macros);
      } else {
        return err;
      }
    } else {
      return xao_check_thread_case(al_tail(cls), macros);
    }
  }
}

/// Validate ->> steps across match :when guards and clause bodies while skipping patterns.
[[nodiscard]] AlVal xao_check_thread_match(auto cls, AlVal macros) {
  if (al_is_null(cls)) {
    return nullptr;
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && al_truthy(xao_proper_list_p(cl)) && al_is_pair(al_tail(cl))) {
      const auto de = xao_t18_check_thread_pat(al_head(cl), macros);
      if (!al_is_null(de)) {
        return de;
      } else {
        const auto rest = al_tail(cl);
        if (al_is_sym(al_head(rest)) &&
          al_equal(al_string_downcase(al_str(al_head(rest))), ":when") &&
          al_is_pair(al_tail(rest)) &&
          al_is_pair(al_tail(al_tail(rest)))) {
          const auto err = xao_check_thread_expr(al_head(al_tail(rest)), macros);
          if (al_is_null(err)) {
            const auto err2 = xao_check_thread_list(al_tail(al_tail(rest)), macros);
            if (al_is_null(err2)) {
              return xao_check_thread_match(al_tail(cls), macros);
            } else {
              return err2;
            }
          } else {
            return err;
          }
        } else {
          const auto err = xao_check_thread_list(rest, macros);
          if (al_is_null(err)) {
            return xao_check_thread_match(al_tail(cls), macros);
          } else {
            return err;
          }
        }
      }
    } else {
      return xao_check_thread_match(al_tail(cls), macros);
    }
  }
}

/// Validate ->> steps across recv-match timeout expressions, :when guards, and branch bodies.
[[nodiscard]] AlVal xao_check_thread_recv(auto cls, AlVal macros) {
  if (al_is_null(cls)) {
    return nullptr;
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) && al_truthy(xao_proper_list_p(cl)))) {
      return xao_check_thread_recv(al_tail(cls), macros);
    } else if (al_is_pair(al_head(cl)) &&
      al_is_sym(al_head(al_head(cl))) &&
      al_truthy([&]() -> AlVal {
        const auto kw = al_string_downcase(al_str(al_head(al_head(cl))));
        return (al_equal(kw, ":after") || al_equal(kw, ":timeout"));
      }())) {
      const auto err = al_if(al_is_pair(al_tail(al_head(cl))), [&]() { return xao_check_thread_expr(al_head(al_tail(al_head(cl))), macros); }, [&]() { return nullptr; });
      if (al_is_null(err)) {
        const auto err2 = xao_check_thread_list(al_tail(cl), macros);
        if (al_is_null(err2)) {
          return xao_check_thread_recv(al_tail(cls), macros);
        } else {
          return err2;
        }
      } else {
        return err;
      }
    } else {
      const auto err = xao_check_thread_match(al_list(cl), macros);
      if (al_is_null(err)) {
        return xao_check_thread_recv(al_tail(cls), macros);
      } else {
        return err;
      }
    }
  }
}

/// Validate ->> forms recursively within an expression, respecting quoting and special binding forms; the
/// arguments of a known macro call are unevaluated syntax handed to the macro, so they are never checked.
[[nodiscard]] AlVal xao_check_thread_expr(auto expr, AlVal macros) {
  if (!al_is_pair(expr)) {
    return nullptr;
  } else if (al_truthy(xao_fl_form_p(expr))) {
    return nullptr;
  } else if (!al_truthy(xao_proper_list_p(expr))) {
    return nullptr;
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (!al_is_sym(hd)) {
      return xao_check_thread_list(expr, macros);
    } else if (xao_reader_macro_p(hd, macros)) {
      return nullptr;
    } else {
      const auto hn = al_string_downcase(al_str(hd));
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return nullptr;
      } else if (al_equal(hn, "quasiquote")) {
        if (al_is_pair(args)) {
          return xao_check_thread_qq(al_head(args), int64_t{1}, macros);
        } else {
          return nullptr;
        }
      } else if (al_equal(hn, "->>")) {
        if (al_is_null(args)) {
          return "Syntax error: ->> requires at least 1 argument";
        } else {
          const auto err = xao_check_thread_expr(al_head(args), macros);
          if (al_is_null(err)) {
            return xao_check_thread_steps(al_tail(args), macros);
          } else {
            return err;
          }
        }
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
        al_is_pair(args) &&
        al_truthy(xao_proper_list_p(al_head(args)))) {
        const auto err = xao_check_thread_bnds(al_head(args), macros);
        if (al_is_null(err)) {
          return xao_check_thread_list(al_tail(args), macros);
        } else {
          return err;
        }
      } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args))) {
        const auto err = xao_check_thread_expr(al_head(al_tail(args)), macros);
        if (al_is_null(err)) {
          return xao_check_thread_list(al_tail(al_tail(args)), macros);
        } else {
          return err;
        }
      } else if (al_equal(hn, "lambda") && al_is_pair(args)) {
        const auto rest = al_tail(args);
        if (al_is_pair(rest) &&
          al_is_sym(al_head(rest)) &&
          al_equal(al_string_downcase(al_str(al_head(rest))), "->") &&
          al_is_pair(al_tail(rest)) &&
          al_is_pair(al_tail(al_tail(rest)))) {
          return xao_check_thread_list(al_tail(al_tail(rest)), macros);
        } else {
          return xao_check_thread_list(rest, macros);
        }
      } else if (al_equal(hn, "cond")) {
        return xao_check_thread_cond(args, macros);
      } else if (al_equal(hn, "case") && al_is_pair(args)) {
        const auto err = xao_check_thread_expr(al_head(args), macros);
        if (al_is_null(err)) {
          return xao_check_thread_case(al_tail(args), macros);
        } else {
          return err;
        }
      } else if (al_equal(hn, "pack-dyn") && al_truthy(xao_list_len_eq_fast(args, int64_t{2}))) {
        return xao_check_thread_expr(al_head(al_tail(args)), macros);
      } else if (al_equal(hn, "match") && al_is_pair(args)) {
        const auto err = xao_check_thread_expr(al_head(args), macros);
        if (al_is_null(err)) {
          return xao_check_thread_match(al_tail(args), macros);
        } else {
          return err;
        }
      } else if (al_equal(hn, "recv-match")) {
        return xao_check_thread_recv(args, macros);
      } else if (al_equal(hn, "if-some") || al_equal(hn, "when-some")) {
        return xao_t18_check_thread_some(args, macros);
      } else if (al_equal(hn, "if-match") || al_equal(hn, "when-match")) {
        return xao_t18_check_thread_ifmatch(args, macros);
      } else {
        return xao_check_thread_list(args, macros);
      }
    }
  }
}

/// Validate ->> steps inside inline parameter refinement predicates.
[[nodiscard]] AlVal xao_check_thread_params(auto ps, AlVal macros) {
  if (al_is_null(ps)) {
    return nullptr;
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) && al_truthy(xao_proper_list_p(p)) && (xao_proper_list_len(p) == int64_t{3})) {
      const auto err = xao_check_thread_expr(al_nth(int64_t{2}, p), macros);
      if (al_is_null(err)) {
        return xao_check_thread_params(al_tail(ps), macros);
      } else {
        return err;
      }
    } else {
      return xao_check_thread_params(al_tail(ps), macros);
    }
  }
}

/// Validate ->> steps in a defun tail with in-scope type/effect params: at most one `-> ret` (its refinement predicate
/// checked) and one capability slot are skipped exactly like xao-split-def-parts, then the whole remaining tail is code.
[[nodiscard]] AlVal xao_check_thread_def_rest_with_eff(auto rest, auto tpset, auto epset, AlVal macros) {
  const auto has_ret = (al_is_pair(rest) &&
    al_is_sym(al_head(rest)) &&
    al_equal(al_string_downcase(al_str(al_head(rest))), "->") &&
    al_is_pair(al_tail(rest)) &&
    al_is_pair(al_tail(al_tail(rest))));
  const auto pred = al_if(al_truthy(has_ret), [&]() { return al_tail(xao_split_ret_refinement_with_eff(al_head(al_tail(rest)), tpset, epset)); }, [&]() { return nullptr; });
  const auto err0 = al_if(al_is_null(pred), [&]() { return nullptr; }, [&]() { return xao_check_thread_expr(pred, macros); });
  const auto rem0 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(rest)); }, [&]() { return rest; });
  const auto rem1 = al_if((al_is_pair(rem0) && al_is_pair(al_tail(rem0)) && al_truthy(xao_cap_slot_p(al_head(rem0)))), [&]() { return al_tail(rem0); }, [&]() { return rem0; });
  if (al_is_null(err0)) {
    return xao_check_thread_list(rem1, macros);
  } else {
    return err0;
  }
}

/// Validate ->> steps across all top-level and module forms, skipping type/struct/data/import/export declarations
/// and the unevaluated arguments of calls to the known macros in `macros`.
[[nodiscard]] AlVal xao_check_thread_top(auto forms, AlVal macros) {
  if (al_is_null(forms)) {
    return nullptr;
  } else {
    const auto f = al_head(forms);
    const auto err = [&]() -> AlVal {
      if ((!al_is_pair(f)) || (!al_truthy(xao_proper_list_p(f))) || (!al_is_sym(al_head(f)))) {
        return xao_check_thread_expr(f, macros);
      } else {
        const auto hn = al_string_downcase(al_str(al_head(f)));
        if (al_equal(hn, "struct") ||
          al_equal(hn, "defstruct") ||
          al_equal(hn, "data") ||
          al_equal(hn, "newtype") ||
          al_equal(hn, "type") ||
          al_equal(hn, "import") ||
          al_equal(hn, "export")) {
          return nullptr;
        } else if (al_equal(hn, "module") && al_is_pair(al_tail(f))) {
          return xao_check_thread_top(al_tail(al_tail(f)), macros);
        } else if ((al_equal(hn, "def") ||
            al_equal(hn, "defun") ||
            al_equal(hn, "def-") ||
            al_equal(hn, "defun-local")) &&
          (xao_proper_list_len(f) >= int64_t{4}) &&
          al_truthy(xao_fn_hdr_valid_p(al_head(al_tail(f)))) &&
          al_truthy(xao_proper_list_p(al_nth(int64_t{2}, f)))) {
          const auto tpset = xao_tparams_set(xao_fn_hdr_tparams(al_head(al_tail(f))), AlMap{});
          const auto epset = xao_eparams_set(xao_fn_hdr_eparams(al_head(al_tail(f))), AlMap{});
          const auto pe = xao_check_thread_params(al_nth(int64_t{2}, f), macros);
          if (al_is_null(pe)) {
            return xao_check_thread_def_rest_with_eff(al_tail(al_tail(al_tail(f))), tpset, epset, macros);
          } else {
            return pe;
          }
        } else if (al_equal(hn, "defmacro") && (xao_proper_list_len(f) >= int64_t{4})) {
          return xao_check_thread_list(al_tail(al_tail(al_tail(f))), macros);
        } else if ((al_equal(hn, "law") || al_equal(hn, "bidi-law") || al_equal(hn, "verify-theorem")) &&
          (xao_proper_list_len(f) >= int64_t{5})) {
          return xao_check_thread_list(al_tail(al_tail(al_tail(f))), macros);
        } else if (al_equal(hn, "defvar") && (xao_proper_list_len(f) == int64_t{3})) {
          return xao_check_thread_expr(al_nth(int64_t{2}, f), macros);
        } else {
          return xao_check_thread_expr(f, macros);
        }
      }
    }();
    if (al_is_null(err)) {
      return xao_check_thread_top(al_tail(forms), macros);
    } else {
      return err;
    }
  }
}

/// Clean error message for the first improper (dotted) code form found by xao-improper-code-m.
[[nodiscard]] std::string xao_improper_msg(auto bad) {
  if (al_is_pair(bad) && al_eq(al_head(bad), al_sym("quote"))) {
    return "malformed quote: improper argument list";
  } else {
    return al_cat("improper (dotted) list outside quote: ", al_format_sexp(xao_fl_dec(bad)));
  }
}

/// The lenient reader treats every non-reserved symbol in the input as a possible macro head.
/// Check that case on demand rather than collecting, sorting and filtering the whole symbol set.
[[nodiscard]] bool xao_reader_macro_p(auto hd, AlVal macros) {
  if (al_is_null(macros)) {
    return ((!al_is_null(hd)) && (!xao_macro_reserved_p(hd)));
  } else {
    return al_has(macros, hd);
  }
}

/// Reader core: builtin parse plus a first, lenient dotted-code check (any non-reserved head may be a macro, so only
/// special-form structure is checked), enough for import resolution to walk the forms safely.
[[nodiscard]] std::pair<bool, AlVal> xao_parse_program_raw(std::string src) {
  const auto r = xao_parse_lisp(src);
  if (al_is_null(al_head(r))) {
    return r;
  } else {
    const auto bad = xao_improper_code_m(al_tail(r), nullptr);
    if (al_is_null(bad)) {
      return r;
    } else {
      return std::pair<bool, AlVal>{nullptr, xao_improper_msg(bad)};
    }
  }
}

/// Names the compiler refuses as defmacro names (xa-umac-reserved-p), so a call headed by one is never a macro call.
[[nodiscard]] bool xao_macro_reserved_p(auto s) {
  const auto hn = al_string_downcase(al_str(s));
  const auto n = al_len(hn);
  return (al_equal(hn, "nil") ||
    al_equal(hn, "t") ||
    al_equal(hn, "quote") ||
    al_equal(hn, "quasiquote") ||
    al_equal(hn, "unquote") ||
    al_equal(hn, "unquote-splicing") ||
    al_equal(hn, "if") ||
    al_equal(hn, "cond") ||
    al_equal(hn, "pack-dyn") ||
    al_equal(hn, "case") ||
    al_equal(hn, "match") ||
    al_equal(hn, "recv-match") ||
    al_equal(hn, "if-some") ||
    al_equal(hn, "when-some") ||
    al_equal(hn, "if-match") ||
    al_equal(hn, "when-match") ||
    al_equal(hn, "let") ||
    al_equal(hn, "let*") ||
    al_equal(hn, "par-let") ||
    al_equal(hn, "mv-let") ||
    al_equal(hn, "bind") ||
    al_equal(hn, "lambda") ||
    al_equal(hn, "progn") ||
    al_equal(hn, "and") ||
    al_equal(hn, "or") ||
    al_equal(hn, "def") ||
    al_equal(hn, "defun") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun-local") ||
    al_equal(hn, "defmacro") ||
    al_equal(hn, "struct") ||
    al_equal(hn, "defstruct") ||
    al_equal(hn, "data") ||
    al_equal(hn, "newtype") ||
    al_equal(hn, "module") ||
    al_equal(hn, "import") ||
    al_equal(hn, "export") ||
    al_equal(hn, "law") ||
    al_equal(hn, "bidi-law") ||
    al_equal(hn, "verify-theorem") ||
    al_equal(hn, "requires") ||
    al_equal(hn, "ensures") ||
    al_equal(hn, "decreases") ||
    al_equal(hn, "setq") ||
    al_equal(hn, "defvar") ||
    al_equal(hn, "while") ||
    al_equal(hn, "with-arena") ||
    al_equal(hn, "catch-return") ||
    al_equal(hn, "return-val") ||
    al_equal(hn, "values") ||
    al_equal(hn, "future") ||
    al_equal(hn, "map") ||
    al_equal(hn, "->>") ||
    ((n >= int64_t{5}) && al_equal(al_sub(hn, int64_t{0}, int64_t{5}), "__xa_")) ||
    ((n >= int64_t{6}) && al_equal(al_sub(hn, int64_t{0}, int64_t{6}), "__xam_")) ||
    ((n >= int64_t{7}) && al_equal(al_sub(hn, int64_t{0}, int64_t{7}), "xa-std-")));
}

/// Post-resolution source checks (dotted code, then ->> shapes) outside macro-call arguments; returns an error or nil.
/// When the guard keeps the program verbatim (unresolved import, external or local strict mode) any non-reserved head
/// may be an unseen macro, so only special-form structure is checked.
[[nodiscard]] AlVal xao_check_res(std::vector<AlVal> forms, std::string src, std::vector<AlVal> res) {
  const auto sc = xao_mg_scan_toplevel(forms, nullptr, al_at_c<0>(res));
  const auto fc = al_or(
    al_at_c<1>(res),
    [&]() -> AlVal {
      return al_or(al_at_c<4>(res), [&]() -> AlVal { return al_head(sc); });
    }
  );
  const auto macros = al_if(al_truthy(fc), [&]() { return nullptr; }, [&]() { return al_tail(sc); });
  const auto bad = al_if(al_truthy(fc), [&]() { return nullptr; }, [&]() { return xao_improper_code_m(forms, macros); });
  if (!al_is_null(bad)) {
    return xao_improper_msg(bad);
  } else if (!(al_truthy(xao_str_contains_p(src, ">>")) || al_truthy(xao_str_contains_p(src, "|")))) {
    return nullptr;
  } else {
    return xao_check_thread_top(forms, macros);
  }
}

/// Program reader: like xao-parse-lisp, but unquoted dotted code and malformed ->> are clean errors. File-system
/// free: in-file macros are known and any import counts as unresolved (the CLI uses xao-parse-program-file).
[[nodiscard]] std::pair<bool, AlVal> xao_parse_program(std::string src) {
  const auto r = xao_parse_program_raw(src);
  if (al_is_null(al_head(r))) {
    return r;
  } else {
    const auto forms = al_tail(r);
    const auto res = std::vector<AlVal>{
      xao_mg_collect(forms, nullptr, nullptr, AlMap{}),
      (!(al_is_null(xao_mg_imports(forms, nullptr)))),
      nullptr,
      nullptr,
      nullptr,
    };
    const auto err = xao_check_res(forms, src, res);
    if (al_is_null(err)) {
      return r;
    } else {
      return std::pair<bool, AlVal>{nullptr, err};
    }
  }
}

