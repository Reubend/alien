// [Alien pure view (cpp) | 314 fns, 0 structs | 0 effectful]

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

[[nodiscard]] AlVal xa_air_sroa_mark_edge_targets(auto ops, auto badt);
[[nodiscard]] AlVal xa_air_sroa_arg_lens_p(auto arglists, auto n);
[[nodiscard]] AlVal xa_air_sroa_inst_succs(auto insts, auto i, auto n, auto acc);
[[nodiscard]] AlVal xa_air_sroa_edge_names(auto ops, auto acc);
[[nodiscard]] AlVal xa_air_sroa_alias_nested(auto ops, auto ctx, auto good, auto acc);
[[nodiscard]] AlVal xa_air_sroa_grp_edge_p(auto ctx, auto good, auto pn, auto rn);
[[nodiscard]] AlVal xa_air_sroa_param_name_at(auto ctx, auto bname, auto j);
[[nodiscard]] AlVal xa_air_sroa_grp_prop(auto gids, auto gmem, auto good, auto chg);
[[nodiscard]] AlVal xa_air_sroa_all_in_p(auto xs, auto s);
[[nodiscard]] AlVal xa_air_sroa_any_in_p(auto xs, auto s);
[[nodiscard]] AlVal xa_air_sroa_del_all(auto xs, auto s);
[[nodiscard]] AlVal xa_air_sroa_plan_dels(auto keys, auto act);
[[nodiscard]] AlVal xa_air_sroa_plan_acts(auto as, auto act, auto subst);
[[nodiscard]] AlVal xa_air_sroa_int_in_p(auto j, auto xs);
[[nodiscard]] AlVal xa_air_sroa_subst_blk_ref(auto op, auto tbl);
[[nodiscard]] AlVal xa_air_sroa_drop_args(auto args, auto j, auto dj, auto sp, auto tbl, auto acc);
[[nodiscard]] AlVal xa_air_sroa_assq(auto j, auto sp);
[[nodiscard]] AlVal xa_air_sroa_expand(auto op, auto specs, auto tbl, auto acc);
[[nodiscard]] AlVal xa_air_sroa_round_core(auto fn);
[[nodiscard]] AlVal xa_air_sroa_apply(auto fn, auto blocks, auto nb, auto ctx, auto af, auto gx, auto sv);
[[nodiscard]] AlVal xa_air_sroa_plan_split(auto ps, auto good, auto spl);
[[nodiscard]] AlVal xa_air_sroa_spec_params(auto specs, auto acc);
[[nodiscard]] AlVal xa_air_sroa_defs_dsts(auto ds, auto s);
[[nodiscard]] AlVal xa_air_sroa_gx(auto blocks, auto nb, auto cfg, auto alias, auto disc);
[[nodiscard]] AlVal xa_air_sroa_vp_params(auto ps, auto g, auto cand, auto vp);
[[nodiscard]] AlVal xa_air_sroa_vg_tails(auto blocks, auto b, auto nb, auto inc, auto acc);
[[nodiscard]] AlVal xa_air_sroa_version_try(auto fn, auto tails_ok);
[[nodiscard]] AlVal xa_air_sroa_dst_names(auto ds, auto acc);
[[nodiscard]] AlVal xa_air_sroa_ve_any_p(auto ops, auto vx);
[[nodiscard]] AlVal xa_air_sroa_chain_extend(auto fn, auto vx);
[[nodiscard]] AlVal xa_air_sroa_ce_blocks(auto blocks, auto b, auto nb, auto vx, auto st, auto acc);
[[nodiscard]] AlVal xa_air_sroa_version(auto fn, auto vx);
[[nodiscard]] AlVal xa_air_sroa_self_scan(auto blocks, auto b, auto nb, auto s);
[[nodiscard]] AlVal xa_air_sroa_clo_alias_ps(auto ps, auto rn, auto alias);
[[nodiscard]] AlVal xa_air_sroa_clo_pmap(auto ps, auto cand, auto pmap);
[[nodiscard]] AlVal xa_air_sroa_has_vg_p(auto fn);
[[nodiscard]] AlVal xa_air_sroa_vg_name_in_p(auto ns);
[[nodiscard]] AlVal xa_air_sroa_n_insts(auto blocks, auto b, auto nb, auto acc);
[[nodiscard]] AlVal xa_air_sroa_traps_cold_p(auto blocks, auto b, auto nb);
[[nodiscard]] AlVal xa_air_sroa_returns_fresh_p(auto blocks, auto b, auto nb);
[[nodiscard]] AlVal xa_air_sroa_defined_fresh_p(auto insts, auto i, auto n, auto v);
[[nodiscard]] AlVal xa_air_opt_sroa_fn_dk(auto fn, auto dk);
[[nodiscard]] AlVal xa_air_opt_h_fn_dk_lit(auto fn, auto dk, auto literals);
[[nodiscard]] AlVal xa_air_sroa_st_count_insts(auto insts, auto i, auto n, auto op, auto acc);
[[nodiscard]] AlVal xa_air_bsw_scan_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto defs, auto has_cand);
[[nodiscard]] AlVal xa_air_bsw_put_list(auto xs, auto defs);
[[nodiscard]] AlVal xa_air_uiv2_edges_ops(auto ops, int64_t b, auto hname, int64_t pos, auto acc);
[[nodiscard]] AlVal xa_air_uiv2_vbits_pays_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto vbits);
[[nodiscard]] AlVal xa_air_uiv2_chk_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto p, auto in_lp, auto cold_p, auto has_vb, auto any_val);
[[nodiscard]] AlVal xa_air_uiv2_chk_tm(auto ops, auto p, auto hname, int64_t pos, auto in_lp, auto cold_p, auto cand_pos_m, auto any_val);
[[nodiscard]] AlVal xa_air_uiv2_chk_bref(auto ea, int64_t j, auto p, int64_t pos, auto in_lp, auto cold_p, auto cand_pos_m, auto any_val);
[[nodiscard]] AlVal xa_air_uiv2_ops_has_p(auto ops, auto v);
[[nodiscard]] AlVal xa_air_uiv2_eds_vars_p(auto eds);
[[nodiscard]] AlVal xa_air_uiv2_find_vbits_body(auto bks, std::vector<AlVal> blocks, auto p);
[[nodiscard]] AlVal xa_air_uiv2_rw_tops(auto ops, int64_t b, auto hname, auto sel_pos, auto sel_nm, auto valtbl, auto blocks, auto idom, int64_t tid, auto acc, auto adds, auto chg);
[[nodiscard]] AlVal xa_air_uiv2_rw_ea(auto ea, int64_t j, int64_t b, auto sel_pos, auto sel_nm, auto valtbl, auto blocks, auto idom, int64_t tid, auto acc, auto adds);
[[nodiscard]] AlVal xa_air_uiv2_hoist_inv_fix(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t pre_b, int64_t hbid, auto valtbl, auto idom, auto shl_by_p, int64_t tid, auto adds, auto sub, auto qseen);
[[nodiscard]] AlVal xa_air_uiv2_build_sel(auto sel, auto pos_m, auto nm_m, auto shl_m, auto prep, auto f60_m);
[[nodiscard]] AlVal xa_air_uiv2_ilist_has_p(auto insts, auto v);
[[nodiscard]] AlVal xa_air_uiv2_rw_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t hbid, auto sel_pos, auto sel_nm, auto shl_by_p, auto prep, auto add_m, auto tm_m, auto valtbl, int64_t tid, auto sub, auto acc);
[[nodiscard]] AlVal xa_air_uiv2_strip_vbits(std::vector<AlVal> iv, int64_t i, int64_t n, auto shl_by_p, auto sub, auto acc);
[[nodiscard]] AlVal xa_air_uiv2_iv_gc_p(std::vector<AlVal> iv, int64_t i, int64_t n);
[[nodiscard]] AlVal xa_air_uiv2_filter_pos(auto sel, int64_t only_pos);
[[nodiscard]] AlVal xa_air_uiv2_sel_pos_set(auto sel, auto m);

/// Integer key of instruction `i` of block `b` in the per-function action maps.
[[nodiscard]] AlVal xa_air_sroa_key(auto b, auto i) {
  return al_fx_add(al_fx_mul(b, int64_t{1048576}), i);
}

/// Variable name of a `(var name)` operand, or nil for any other operand.
[[nodiscard]] AlVal xa_air_sroa_vname(auto op) {
  if (al_is_pair(op) && al_eq(al_head(op), al_sym("var"))) {
    return al_nth(int64_t{1}, op);
  } else {
    return nullptr;
  }
}

/// Fixnum payload of an `(imm-i k)` operand, or nil (also for a 64-bit literal outside the fixnum range, so constant
/// folding never feeds a BigInt to the `fx*` ops).
[[nodiscard]] AlVal xa_air_sroa_imm_int(auto op) {
  if (al_is_pair(op) &&
    al_eq(al_head(op), al_sym("imm-i")) &&
    al_is_int(al_nth(int64_t{1}, op)) &&
    (!(al_is_f64(al_nth(int64_t{1}, op)))) &&
    al_truthy(xa_air_l_fixnum_fits(al_nth(int64_t{1}, op)))) {
    return al_nth(int64_t{1}, op);
  } else {
    return nullptr;
  }
}

/// Type string of an `(imm-type T)` operand, or nil.
[[nodiscard]] AlVal xa_air_sroa_imm_type(auto op) {
  if (al_is_pair(op) && al_eq(al_head(op), al_sym("imm-type"))) {
    return al_str(al_nth(int64_t{1}, op));
  } else {
    return nullptr;
  }
}

/// Single destination name of an instruction, or nil when it has none or several.
[[nodiscard]] AlVal xa_air_sroa_dst1(auto ins) {
  const auto dsts = xa_air_inst_dsts(ins);
  if (al_is_pair(dsts) && al_is_null(al_tail(dsts))) {
    return xa_air_v_dst_name(al_head(dsts));
  } else {
    return nullptr;
  }
}

/// True when a field operand of AIR type `ty` can stand in for a read: a variable, or an immediate one instruction
/// rematerializes (`h.const` for `val`, `l.add k 0` for `i64`).
[[nodiscard]] AlVal xa_air_sroa_op_ok_p(auto op, auto ty) {
  const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
  if (al_eq(tag, al_sym("var"))) {
    return true;
  } else if (al_equal(ty, "i64")) {
    return al_eq(tag, al_sym("imm-i"));
  } else if (al_equal(ty, "val")) {
    return (al_eq(tag, al_sym("imm-i")) ||
      al_eq(tag, al_sym("imm-nil")) ||
      al_eq(tag, al_sym("imm-t")) ||
      al_eq(tag, al_sym("imm-sym")));
  } else {
    return nullptr;
  }
}

/// Root record of one candidate: (kind tag hdr slots elems ptr def-key del-keys). `slots` maps a tagged byte offset to
/// `(type . operand)`, `elems` holds the pair fields `(car cdr)`, `ptr` names the raw allocation (or nil), `def-key`
/// keys the defining instruction and `del-keys` the allocation and its initializing stores.
[[nodiscard]] AlVal xa_air_sroa_mk_root(auto kind, auto tag, auto hdr, auto slots, auto elems, auto ptr, auto def_key, auto del_keys) {
  return al_list(kind, tag, hdr, slots, elems, ptr, def_key, del_keys);
}

/// Kind name of a root record.
[[nodiscard]] AlVal xa_air_sroa_r_kind(auto r) {
  return al_nth(int64_t{0}, r);
}

/// Pointer tag of a root record.
[[nodiscard]] AlVal xa_air_sroa_r_tag(auto r) {
  return al_nth(int64_t{1}, r);
}

/// Header word of a root record (nil for a pair).
[[nodiscard]] AlVal xa_air_sroa_r_hdr(auto r) {
  return al_nth(int64_t{2}, r);
}

/// Tagged-offset slot map of a root record.
[[nodiscard]] AlVal xa_air_sroa_r_slots(auto r) {
  return al_nth(int64_t{3}, r);
}

/// Pair fields `(car cdr)` of a root record.
[[nodiscard]] AlVal xa_air_sroa_r_elems(auto r) {
  return al_nth(int64_t{4}, r);
}

/// Header kind name of a scalar-replaceable raw allocation (raw i64/f64 struct or boxed vector), or nil.
[[nodiscard]] AlVal xa_air_sroa_hdr_kind(auto hdr) {
  const auto k = (hdr & int64_t{255});
  if (k == int64_t{152}) {
    return "raw-i64-struct";
  } else if (k == int64_t{120}) {
    return "raw-f64-struct";
  } else if (k == int64_t{104}) {
    return "vec";
  } else {
    return nullptr;
  }
}

/// Static result of an `h.is` / `h.check` kind test on a root ('yes, 'no, or nil when undecided), evaluated exactly as
/// H-to-L lowers the test (`xa-air-h2l-kind-spec`): a pair has pointer tag 1, every other root pointer tag 5 and the
/// header subtag of its kind (so `vec` also holds for a raw struct), and a fresh record is never nil or a number.
[[nodiscard]] AlVal xa_air_sroa_kind_test(auto r, auto k) {
  const auto spec = xa_air_h2l_kind_spec(k);
  const auto tag = xa_air_sroa_r_tag(r);
  const auto hdr = xa_air_sroa_r_hdr(r);
  const auto sub = al_if(al_is_null(hdr), [&]() { return nullptr; }, [&]() { return (hdr & int64_t{248}); });
  if (al_is_null(spec)) {
    return nullptr;
  } else if (al_eq(al_head(spec), al_sym("word"))) {
    return al_sym("no");
  } else if (al_eq(al_head(spec), al_sym("tag"))) {
    if (al_equal(al_tail(spec), tag)) {
      return al_sym("yes");
    } else {
      return al_sym("no");
    }
  } else if (al_eq(al_head(spec), al_sym("subtags"))) {
    if (al_equal(tag, int64_t{5}) &&
      (!al_is_null(sub)) &&
      al_truthy(xa_air_sroa_int_in_p(sub, al_tail(spec)))) {
      return al_sym("yes");
    } else {
      return al_sym("no");
    }
  } else if (al_eq(al_head(spec), al_sym("number"))) {
    return al_sym("no");
  } else if (al_eq(al_head(spec), al_sym("list"))) {
    if (al_equal(tag, int64_t{1})) {
      return al_sym("yes");
    } else {
      return al_sym("no");
    }
  } else {
    return nullptr;
  }
}

/// Static truth of an `h.refine` / `h.check` fact on a root: kind and pointer-tag facts are decided, any other fact is not.
[[nodiscard]] AlVal xa_air_sroa_fact_test(auto r, auto f) {
  if (al_is_pair(f) && al_equal(al_head(f), "kind")) {
    return xa_air_sroa_kind_test(r, al_nth(int64_t{1}, f));
  } else if (al_is_pair(f) && al_equal(al_head(f), "tag")) {
    if (al_equal(al_nth(int64_t{1}, f), xa_air_sroa_r_tag(r))) {
      return al_sym("yes");
    } else {
      return al_sym("no");
    }
  } else {
    return nullptr;
  }
}

/// Adds one to `cnt[name]` for each `(var name)` of `ops` (block-reference arguments included) that `keys` holds.
[[nodiscard]] AlVal xa_air_sroa_count_refs(auto ops, auto keys, auto cnt) {
  if (al_is_null(ops)) {
    return cnt;
  } else {
    const auto op = al_head(ops);
    const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
    if (al_eq(tag, al_sym("var"))) {
      const auto nm = al_nth(int64_t{1}, op);
      const auto c = al_get(cnt, nm);
      return xa_air_sroa_count_refs(
        al_tail(ops),
        keys,
        al_if(al_has(keys, nm), [&]() { return al_put(cnt, nm, al_fx_add(al_if(al_is_null(c), [&]() { return int64_t{0}; }, [&]() { return c; }), int64_t{1})); }, [&]() { return cnt; })
      );
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_air_sroa_count_refs(xa_append_fast(al_nth(int64_t{2}, op), al_tail(ops)), keys, cnt);
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      return xa_air_sroa_count_refs(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), keys, cnt);
    } else {
      return xa_air_sroa_count_refs(al_tail(ops), keys, cnt);
    }
  }
}

/// Pass A over one block: indexes `l.alloc` results as `name -> (blk idx size hdr)`.
[[nodiscard]] AlVal xa_air_sroa_scan_allocs(auto insts, auto i, auto n, auto b, auto allocs) {
  if (i >= n) {
    return allocs;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto args = xa_air_inst_args(ins);
    const auto d0 = xa_air_sroa_dst1(ins);
    const auto ok = ((!al_is_null(d0)) &&
      al_equal(al_str(xa_air_inst_op(ins)), "l.alloc") &&
      (xa_list_len(args) == int64_t{2}) &&
      (!(al_is_null(xa_air_sroa_imm_int(al_nth(int64_t{0}, args))))) &&
      (!(al_is_null(xa_air_sroa_imm_int(al_nth(int64_t{1}, args))))));
    return xa_air_sroa_scan_allocs(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      [&]() -> AlVal {
        if (al_truthy(ok)) {
          return al_put(allocs, d0, al_list(
            b,
            i,
            xa_air_sroa_imm_int(al_nth(int64_t{0}, args)),
            xa_air_sroa_imm_int(al_nth(int64_t{1}, args))
          ));
        } else {
          return allocs;
        }
      }()
    );
  }
}

/// Pass B over one block: for every `l.alloc` pointer, records its `l.store`s `(b i type off val)` and `l.tag`s
/// `(b i dst tag)` and counts every reference. Returns `(stores tags refs)`.
[[nodiscard]] AlVal xa_air_sroa_scan_ptr_uses(auto insts, auto i, auto n, auto b, auto allocs, auto st) {
  if (i >= n) {
    return st;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto p = al_if(al_is_pair(args), [&]() { return xa_air_sroa_vname(al_if(al_equal(op, "l.tag"), [&]() { return al_head(args); }, [&]() { return al_nth(int64_t{1}, args); })); }, [&]() { return nullptr; });
    const auto hit = ((!al_is_null(p)) && al_has(allocs, p));
    const auto refs = xa_air_sroa_count_refs(args, allocs, al_nth(int64_t{2}, st));
    const auto stores = [&]() -> AlVal {
      if (al_truthy(hit) &&
        al_equal(op, "l.store") &&
        (xa_list_len(args) == int64_t{4}) &&
        (!(al_is_null(xa_air_sroa_imm_type(al_nth(int64_t{0}, args))))) &&
        (!(al_is_null(xa_air_sroa_imm_int(al_nth(int64_t{2}, args)))))) {
        return al_put(al_nth(int64_t{0}, st), p, al_cons(al_list(
          b,
          i,
          xa_air_sroa_imm_type(al_nth(int64_t{0}, args)),
          xa_air_sroa_imm_int(al_nth(int64_t{2}, args)),
          al_nth(int64_t{3}, args)
        ), al_get(al_nth(int64_t{0}, st), p)));
      } else {
        return al_nth(int64_t{0}, st);
      }
    }();
    const auto tags = [&]() -> AlVal {
      if (al_truthy(hit) &&
        al_equal(op, "l.tag") &&
        (xa_list_len(args) == int64_t{2}) &&
        (!al_is_null(xa_air_sroa_dst1(ins))) &&
        (!(al_is_null(xa_air_sroa_imm_int(al_nth(int64_t{1}, args)))))) {
        return al_put(al_nth(int64_t{1}, st), p, al_cons(al_list(b, i, xa_air_sroa_dst1(ins), xa_air_sroa_imm_int(al_nth(int64_t{1}, args))), al_get(al_nth(int64_t{1}, st), p)));
      } else {
        return al_nth(int64_t{1}, st);
      }
    }();
    return xa_air_sroa_scan_ptr_uses(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      allocs,
      al_list(stores, tags, refs)
    );
  }
}

/// Folds a raw allocation's stores into a tagged-offset slot map plus the keys to delete, or nil when a store is not an
/// 8-byte aligned in-bounds i64/val/f64 field write between the allocation `ai` and the tag `ti` of block `ab`, writes a
/// slot twice, or stores a value no read can rematerialize.
[[nodiscard]] AlVal xa_air_sroa_store_slots(auto sts, auto ab, auto ai, auto ti, auto size, auto tag, auto slots, auto dels) {
  if (al_is_null(sts)) {
    return al_cons(slots, dels);
  } else {
    const auto s = al_head(sts);
    const auto ty = al_nth(int64_t{2}, s);
    const auto off = al_nth(int64_t{3}, s);
    const auto key = al_fx_sub(off, tag);
    if ((al_nth(int64_t{0}, s) == ab) &&
      (al_nth(int64_t{1}, s) > ai) &&
      (al_nth(int64_t{1}, s) < ti) &&
      (al_equal(ty, "i64") || al_equal(ty, "val") || al_equal(ty, "f64")) &&
      (off >= int64_t{8}) &&
      (al_fx_add(off, int64_t{8}) <= size) &&
      (al_mod(off, int64_t{8}) == int64_t{0}) &&
      (!(al_has(slots, key))) &&
      al_truthy(xa_air_sroa_op_ok_p(al_nth(int64_t{4}, s), ty))) {
      return xa_air_sroa_store_slots(
        al_tail(sts),
        ab,
        ai,
        ti,
        size,
        tag,
        al_put(slots, key, al_cons(ty, al_nth(int64_t{4}, s))),
        al_cons(xa_air_sroa_key(al_nth(int64_t{0}, s), al_nth(int64_t{1}, s)), dels)
      );
    } else {
      return nullptr;
    }
  }
}

/// Root record `(name . record)` of one tagged raw allocation, or nil when its tag, header, stores or reference count
/// (every reference must be one of its own initializing stores or its single `l.tag`) disqualify it.
[[nodiscard]] AlVal xa_air_sroa_alloc_root(auto p, auto ainfo, auto stores, auto tags, auto refs) {
  const auto tg = al_get(tags, p);
  const auto sts = al_get(stores, p);
  const auto nref = al_get(refs, p);
  const auto ab = al_nth(int64_t{0}, ainfo);
  const auto ai = al_nth(int64_t{1}, ainfo);
  const auto size = al_nth(int64_t{2}, ainfo);
  const auto hdr = al_nth(int64_t{3}, ainfo);
  const auto kind = xa_air_sroa_hdr_kind(hdr);
  if (al_is_pair(tg) &&
    al_is_null(al_tail(tg)) &&
    (!al_is_null(kind)) &&
    (al_nth(int64_t{3}, al_head(tg)) == int64_t{5}) &&
    (al_nth(int64_t{0}, al_head(tg)) == ab) &&
    (al_fx_div(hdr, int64_t{256}) == size) &&
    (!al_is_null(nref)) &&
    (nref == al_fx_add(xa_list_len(sts), int64_t{1}))) {
    const auto sr = xa_air_sroa_store_slots(
      sts,
      ab,
      ai,
      al_nth(int64_t{1}, al_head(tg)),
      size,
      int64_t{5},
      AlMap{},
      nullptr
    );
    if (al_is_null(sr)) {
      return nullptr;
    } else {
      return al_cons(al_nth(int64_t{2}, al_head(tg)), xa_air_sroa_mk_root(
        kind,
        int64_t{5},
        hdr,
        al_head(sr),
        nullptr,
        p,
        xa_air_sroa_key(ab, al_nth(int64_t{1}, al_head(tg))),
        al_cons(xa_air_sroa_key(ab, ai), al_tail(sr))
      ));
    }
  } else {
    return nullptr;
  }
}

/// Element slots of an `h.vec.new` root (element k at tagged offset 11+8k), or nil when an element cannot be read back.
[[nodiscard]] AlVal xa_air_sroa_vec_slots(auto args, auto k, auto slots) {
  if (al_is_null(args)) {
    return slots;
  } else if (!(al_truthy(xa_air_sroa_op_ok_p(al_head(args), "val")))) {
    return nullptr;
  } else {
    return xa_air_sroa_vec_slots(
      al_tail(args),
      al_fx_add(k, int64_t{1}),
      al_put(slots, al_fx_add(int64_t{11}, al_fx_mul(k, int64_t{8})), al_cons("val", al_head(args)))
    );
  }
}

/// Root record of a fresh composite value instruction (`h.vec.new` boxed vector or `h.cons` pair), or nil.
[[nodiscard]] AlVal xa_air_sroa_value_root(auto op, auto args, auto key) {
  if (al_equal(op, "h.cons") &&
    (xa_list_len(args) == int64_t{2}) &&
    al_truthy(xa_air_sroa_op_ok_p(al_nth(int64_t{0}, args), "val")) &&
    al_truthy(xa_air_sroa_op_ok_p(al_nth(int64_t{1}, args), "val"))) {
    return xa_air_sroa_mk_root("pair", int64_t{1}, nullptr, AlMap{}, args, nullptr, key, nullptr);
  } else if (al_equal(op, "h.vec.new") && al_is_pair(args)) {
    const auto n = xa_list_len(args);
    const auto slots = xa_air_sroa_vec_slots(
      args,
      int64_t{0},
      al_put(AlMap{}, int64_t{3}, al_cons("i64", al_list(al_sym("imm-i"), n)))
    );
    if (al_is_null(slots)) {
      return nullptr;
    } else {
      return xa_air_sroa_mk_root(
        "vec",
        int64_t{5},
        al_fx_add(al_fx_mul(al_fx_add(int64_t{16}, al_fx_mul(n, int64_t{8})), int64_t{256}), int64_t{104}),
        slots,
        nullptr,
        nullptr,
        key,
        nullptr
      );
    }
  } else {
    return nullptr;
  }
}

/// Pass C over one block: collects composite value roots, the `h.refine` / `h.check` forwarding pairs `(dst . src)` and
/// `h.const` integer and symbol constants. Returns `(roots names fwds)`.
[[nodiscard]] AlVal xa_air_sroa_scan_values(auto insts, auto i, auto n, auto b, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto d0 = xa_air_sroa_dst1(ins);
    const auto r = al_if(al_is_null(d0), [&]() { return nullptr; }, [&]() { return xa_air_sroa_value_root(op, args, xa_air_sroa_key(b, i)); });
    const auto src = [&]() -> AlVal {
      if (al_is_null(d0)) {
        return nullptr;
      } else if (al_equal(op, "h.refine")) {
        return xa_air_sroa_vname(al_head(args));
      } else if (al_equal(op, "h.check")) {
        return xa_air_sroa_vname(al_nth(int64_t{1}, args));
      } else {
        return nullptr;
      }
    }();
    return xa_air_sroa_scan_values(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      al_list(
        al_if(al_is_null(r), [&]() { return al_nth(int64_t{0}, acc); }, [&]() { return al_put(al_nth(int64_t{0}, acc), d0, r); }),
        al_if(al_is_null(r), [&]() { return al_nth(int64_t{1}, acc); }, [&]() { return al_cons(d0, al_nth(int64_t{1}, acc)); }),
        al_if(al_is_null(src), [&]() { return al_nth(int64_t{2}, acc); }, [&]() { return al_cons(al_cons(d0, src), al_nth(int64_t{2}, acc)); })
      )
    );
  }
}

/// Adds the raw allocation roots of `ps` (allocation pointer names) to `(roots names fwds)`.
[[nodiscard]] AlVal xa_air_sroa_add_alloc_roots(auto ps, auto allocs, auto st, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    const auto pr = xa_air_sroa_alloc_root(
      al_head(ps),
      al_get(allocs, al_head(ps)),
      al_nth(int64_t{0}, st),
      al_nth(int64_t{1}, st),
      al_nth(int64_t{2}, st)
    );
    return xa_air_sroa_add_alloc_roots(
      al_tail(ps),
      allocs,
      st,
      [&]() -> AlVal {
        if (al_is_null(pr)) {
          return acc;
        } else {
          return al_list(
            al_put(al_nth(int64_t{0}, acc), al_head(pr), al_tail(pr)),
            al_cons(al_head(pr), al_nth(int64_t{1}, acc)),
            al_nth(int64_t{2}, acc)
          );
        }
      }()
    );
  }
}

/// Discovery pass C over all blocks: composite value roots and forwarding pairs. Returns `(roots names fwds)`.
[[nodiscard]] AlVal xa_air_sroa_values_loop(auto blocks, auto b, auto nb, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_sroa_values_loop(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_sroa_scan_values(insts, int64_t{0}, al_len(insts), b, acc)
    );
  }
}

/// Discovery pass B over all blocks (terminators included in the reference counts). Returns `(stores tags refs)`.
[[nodiscard]] AlVal xa_air_sroa_ptr_loop(auto blocks, auto b, auto nb, auto allocs, auto st) {
  if (b >= nb) {
    return st;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto st1 = xa_air_sroa_scan_ptr_uses(insts, int64_t{0}, al_len(insts), b, allocs, st);
    const auto refs = xa_air_sroa_count_refs(
      xa_air_term_args(xa_air_blk_term(blk)),
      allocs,
      al_nth(int64_t{2}, st1)
    );
    return xa_air_sroa_ptr_loop(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      allocs,
      al_list(al_nth(int64_t{0}, st1), al_nth(int64_t{1}, st1), refs)
    );
  }
}

/// Collects the `l.alloc` pointers of all blocks as `name -> (blk idx size hdr)`.
[[nodiscard]] AlVal xa_air_sroa_allocs_loop(auto blocks, auto b, auto nb, auto allocs) {
  if (b >= nb) {
    return allocs;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_sroa_allocs_loop(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_sroa_scan_allocs(insts, int64_t{0}, al_len(insts), b, allocs)
    );
  }
}

/// Runs candidate discovery over a function's blocks. Returns `(roots names fwds)`.
[[nodiscard]] AlVal xa_air_sroa_discover(auto blocks, auto nb) {
  const auto acc = xa_air_sroa_values_loop(blocks, int64_t{0}, nb, al_list(AlMap{}, nullptr, nullptr));
  const auto allocs = xa_air_sroa_allocs_loop(blocks, int64_t{0}, nb, AlMap{});
  if (al_len(allocs) == int64_t{0}) {
    return acc;
  } else {
    const auto st = xa_air_sroa_ptr_loop(blocks, int64_t{0}, nb, allocs, al_list(AlMap{}, AlMap{}, AlMap{}));
    return xa_air_sroa_add_alloc_roots(al_map_keys(al_nth(int64_t{1}, st)), allocs, st, acc);
  }
}

/// Records every block-reference target of `ops` (and its argument list) into `inc` (name -> list of arg lists).
[[nodiscard]] AlVal xa_air_sroa_edges(auto ops, auto inc) {
  if (al_is_null(ops)) {
    return inc;
  } else {
    const auto op = al_head(ops);
    const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
    if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_air_sroa_edges(
        al_tail(ops),
        al_put(inc, al_nth(int64_t{1}, op), al_cons(al_nth(int64_t{2}, op), al_get(inc, al_nth(int64_t{1}, op))))
      );
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      return xa_air_sroa_edges(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), inc);
    } else {
      return xa_air_sroa_edges(al_tail(ops), inc);
    }
  }
}

/// Marks block-reference targets of instruction operands (handlers) as ineligible for parameter aliasing.
[[nodiscard]] AlVal xa_air_sroa_inst_targets(auto insts, auto i, auto n, auto badt) {
  if (i >= n) {
    return badt;
  } else {
    return xa_air_sroa_inst_targets(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_sroa_mark_edge_targets(xa_air_inst_args(al_vec_ref(insts, i)), badt)
    );
  }
}

/// Adds every block-reference target name of `ops` to the set `badt`.
[[nodiscard]] AlVal xa_air_sroa_mark_edge_targets(auto ops, auto badt) {
  if (al_is_null(ops)) {
    return badt;
  } else {
    const auto op = al_head(ops);
    const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
    if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_air_sroa_mark_edge_targets(al_tail(ops), al_put(badt, al_nth(int64_t{1}, op), true));
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      return xa_air_sroa_mark_edge_targets(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), badt);
    } else {
      return xa_air_sroa_mark_edge_targets(al_tail(ops), badt);
    }
  }
}

/// Builds `(inc . badt)`: the terminator edges into each block and the blocks whose parameters may not alias (entry,
/// handler blocks and instruction-level targets).
[[nodiscard]] AlVal xa_air_sroa_cfg_loop(auto blocks, auto b, auto nb, auto inc, auto badt) {
  if (b >= nb) {
    return al_cons(inc, badt);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto badt1 = al_if(((b == int64_t{0}) || al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))), [&]() { return al_put(badt, xa_air_blk_name(blk), true); }, [&]() { return badt; });
    return xa_air_sroa_cfg_loop(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_sroa_edges(xa_air_term_args(xa_air_blk_term(blk)), inc),
      xa_air_sroa_inst_targets(insts, int64_t{0}, al_len(insts), badt1)
    );
  }
}

/// Forwards aliases through `h.refine` / `h.check` pairs. Returns `(alias . changed)`.
[[nodiscard]] AlVal xa_air_sroa_alias_fwds(auto fwds, auto alias, auto chg) {
  if (al_is_null(fwds)) {
    return al_cons(alias, chg);
  } else {
    const auto f = al_head(fwds);
    const auto r = al_get(alias, al_tail(f));
    if (al_is_null(r) || al_has(alias, al_head(f))) {
      return xa_air_sroa_alias_fwds(al_tail(fwds), alias, chg);
    } else {
      return xa_air_sroa_alias_fwds(al_tail(fwds), al_put(alias, al_head(f), r), true);
    }
  }
}

/// Common root of argument `j` over every incoming argument list, or nil when one is missing or not an alias of it.
[[nodiscard]] AlVal xa_air_sroa_common_root(auto arglists, auto j, auto alias, auto root) {
  if (al_is_null(arglists)) {
    return root;
  } else {
    const auto nm = xa_air_sroa_vname(al_nth(j, al_head(arglists)));
    const auto r = al_if(al_is_null(nm), [&]() { return nullptr; }, [&]() { return al_get(alias, nm); });
    if (al_is_null(r) || ((!al_is_null(root)) && (!(al_equal(r, root))))) {
      return nullptr;
    } else {
      return xa_air_sroa_common_root(al_tail(arglists), j, alias, r);
    }
  }
}

/// Aliases each parameter of one block whose incoming arguments all alias one root; records it in `pmap`
/// (name -> (block . index)). Returns `(alias pmap changed)`.
[[nodiscard]] AlVal xa_air_sroa_alias_bparams(auto ps, auto j, auto bname, auto arglists, auto nps, auto alias, auto pmap, auto chg) {
  if (al_is_null(ps)) {
    return al_list(alias, pmap, chg);
  } else {
    const auto nm = xa_air_v_param_name(al_head(ps));
    const auto r = al_if((al_has(alias, nm) || al_is_null(arglists)), [&]() { return nullptr; }, [&]() { return xa_air_sroa_common_root(arglists, j, alias, nullptr); });
    const auto lens_ok = xa_air_sroa_arg_lens_p(arglists, nps);
    if ((!al_is_null(r)) && al_truthy(lens_ok)) {
      return xa_air_sroa_alias_bparams(
        al_tail(ps),
        al_fx_add(j, int64_t{1}),
        bname,
        arglists,
        nps,
        al_put(alias, nm, r),
        al_put(pmap, nm, al_cons(bname, j)),
        true
      );
    } else {
      return xa_air_sroa_alias_bparams(
        al_tail(ps),
        al_fx_add(j, int64_t{1}),
        bname,
        arglists,
        nps,
        alias,
        pmap,
        chg
      );
    }
  }
}

/// True when every incoming argument list has exactly `n` entries.
[[nodiscard]] AlVal xa_air_sroa_arg_lens_p(auto arglists, auto n) {
  if (al_is_null(arglists)) {
    return true;
  } else if (!(xa_list_len(al_head(arglists)) == n)) {
    return nullptr;
  } else {
    return xa_air_sroa_arg_lens_p(al_tail(arglists), n);
  }
}

/// One parameter-aliasing sweep over all eligible blocks. Returns `(alias pmap changed)`.
[[nodiscard]] AlVal xa_air_sroa_alias_blocks(auto blocks, auto b, auto nb, auto inc, auto badt, auto alias, auto pmap, auto chg) {
  if (b >= nb) {
    return al_list(alias, pmap, chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto bname = xa_air_blk_name(blk);
    const auto ps = xa_air_blk_params(blk);
    if (al_is_null(ps) || al_has(badt, bname)) {
      return xa_air_sroa_alias_blocks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        inc,
        badt,
        alias,
        pmap,
        chg
      );
    } else {
      const auto r = xa_air_sroa_alias_bparams(
        ps,
        int64_t{0},
        bname,
        al_get(inc, bname),
        xa_list_len(ps),
        alias,
        pmap,
        chg
      );
      return xa_air_sroa_alias_blocks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        inc,
        badt,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r)
      );
    }
  }
}

/// Alias fixpoint over forwarding instructions and block parameters (bounded by `fuel` sweeps).
/// Returns `(alias . pmap)`, `alias` mapping every alias name (roots included) to its root name.
[[nodiscard]] AlVal xa_air_sroa_alias_fix(auto blocks, auto inc, auto badt, auto fwds, auto alias, auto pmap, int64_t fuel) {
  const auto fr = xa_air_sroa_alias_fwds(fwds, alias, nullptr);
  const auto br = xa_air_sroa_alias_blocks(
    blocks,
    int64_t{0},
    al_len(blocks),
    inc,
    badt,
    al_head(fr),
    pmap,
    nullptr
  );
  if ((fuel > int64_t{0}) && (al_truthy(al_tail(fr)) || al_truthy(al_nth(int64_t{2}, br)))) {
    return xa_air_sroa_alias_fix(
      blocks,
      inc,
      badt,
      fwds,
      al_nth(int64_t{0}, br),
      al_nth(int64_t{1}, br),
      al_fx_sub(fuel, int64_t{1})
    );
  } else {
    return al_cons(al_nth(int64_t{0}, br), al_nth(int64_t{1}, br));
  }
}

/// Seeds the alias map with each root naming itself.
[[nodiscard]] AlVal xa_air_sroa_seed_alias(auto names, auto alias) {
  if (al_is_null(names)) {
    return alias;
  } else {
    return xa_air_sroa_seed_alias(al_tail(names), al_put(alias, al_head(names), al_head(names)));
  }
}

/// Active root record of an operand (an alias of a root in `good`), or nil.
[[nodiscard]] AlVal xa_air_sroa_op_root(auto op, auto ctx, auto good) {
  const auto nm = xa_air_sroa_vname(op);
  const auto rn = al_if(al_is_null(nm), [&]() { return nullptr; }, [&]() { return al_get(al_nth(int64_t{1}, ctx), nm); });
  if ((!al_is_null(rn)) && al_has(good, rn)) {
    return al_get(al_nth(int64_t{0}, ctx), rn);
  } else {
    return nullptr;
  }
}

/// Known i64 integer of an operand (`imm-i` or a propagated i64 constant), or nil.
[[nodiscard]] AlVal xa_air_sroa_ci_of(auto op, auto ci) {
  const auto k = xa_air_sroa_imm_int(op);
  if (!al_is_null(k)) {
    return k;
  } else {
    const auto nm = xa_air_sroa_vname(op);
    if (al_is_null(nm)) {
      return nullptr;
    } else {
      return al_get(ci, nm);
    }
  }
}

/// Known val constant of an operand as `(i . k)` or `(s . name)`, or nil.
[[nodiscard]] AlVal xa_air_sroa_cv_of(auto op, auto cv) {
  const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
  if (al_eq(tag, al_sym("imm-i"))) {
    if (al_is_null(xa_air_sroa_imm_int(op))) {
      return nullptr;
    } else {
      return al_cons(al_sym("i"), al_nth(int64_t{1}, op));
    }
  } else if (al_eq(tag, al_sym("imm-sym"))) {
    return al_cons(al_sym("s"), al_str(al_nth(int64_t{1}, op)));
  } else if (al_eq(tag, al_sym("var"))) {
    return al_get(cv, al_nth(int64_t{1}, op));
  } else {
    return nullptr;
  }
}

/// Exact 2^k for k >= 0 (uses BigInt `*` so shifts >= 60 never wrap 61-bit fixnums).
[[nodiscard]] AlVal xa_air_sroa_pow2(int64_t k, auto acc) {
  if (k <= int64_t{0}) {
    return acc;
  } else {
    return xa_air_sroa_pow2(al_fx_sub(k, int64_t{1}), (acc * int64_t{2}));
  }
}

/// Folds an `l.shr` / `l.and` of a non-negative known 61-bit i64 fixnum by an immediate shift/mask, or nil.
[[nodiscard]] AlVal xa_air_sroa_fold_i64(auto op, auto args, auto ci) {
  const auto a = xa_air_sroa_ci_of(al_nth(int64_t{0}, args), ci);
  const auto k = xa_air_sroa_imm_int(al_nth(int64_t{1}, args));
  if (al_is_null(a) || al_is_null(k) || (a < int64_t{0}) || (k < int64_t{0})) {
    return nullptr;
  } else if (al_equal(op, "l.shr") && (k < int64_t{64})) {
    if (k >= int64_t{60}) {
      return int64_t{0};
    } else {
      return al_shr(a, k);
    }
  } else if (al_equal(op, "l.and")) {
    return (a & k);
  } else {
    return nullptr;
  }
}

/// Folds an integer comparison of two non-negative known i64 operands to 'true / 'false, or nil.
[[nodiscard]] AlVal xa_air_sroa_fold_cmp(auto op, auto args, auto ci) {
  const auto a = xa_air_sroa_ci_of(al_nth(int64_t{0}, args), ci);
  const auto b = xa_air_sroa_ci_of(al_nth(int64_t{1}, args), ci);
  if (al_is_null(a) || al_is_null(b) || (a < int64_t{0}) || (b < int64_t{0})) {
    return nullptr;
  } else {
    const auto r = [&]() -> AlVal {
      if (al_equal(op, "l.eq")) {
        return (a == b);
      } else if (al_equal(op, "l.ne")) {
        return (!(a == b));
      } else if (al_equal(op, "l.uge") || al_equal(op, "l.ge")) {
        return (a >= b);
      } else if (al_equal(op, "l.ugt") || al_equal(op, "l.gt")) {
        return (a > b);
      } else if (al_equal(op, "l.ule") || al_equal(op, "l.le")) {
        return (a <= b);
      } else if (al_equal(op, "l.ult") || al_equal(op, "l.lt")) {
        return (a < b);
      } else {
        return al_sym("none");
      }
    }();
    if (al_eq(r, al_sym("none"))) {
      return nullptr;
    } else if (al_truthy(r)) {
      return al_sym("true");
    } else {
      return al_sym("false");
    }
  }
}

/// Folds a fixnum comparison or identity test of two known val constants to 'true / 'false, or nil.
[[nodiscard]] AlVal xa_air_sroa_fold_vcmp(auto op, auto args, auto cv) {
  const auto a = xa_air_sroa_cv_of(al_nth(int64_t{0}, args), cv);
  const auto b = xa_air_sroa_cv_of(al_nth(int64_t{1}, args), cv);
  if (al_is_null(a) || al_is_null(b)) {
    return nullptr;
  } else if (al_equal(op, "h.eq")) {
    if (al_eq(al_head(a), al_head(b)) && al_equal(al_tail(a), al_tail(b))) {
      return al_sym("true");
    } else {
      return al_sym("false");
    }
  } else if (!(al_eq(al_head(a), al_sym("i")) && al_eq(al_head(b), al_sym("i")))) {
    return nullptr;
  } else if (al_equal(op, "h.fx.eq")) {
    if (al_tail(a) == al_tail(b)) {
      return al_sym("true");
    } else {
      return al_sym("false");
    }
  } else if (al_equal(op, "h.fx.lt")) {
    if (al_tail(a) < al_tail(b)) {
      return al_sym("true");
    } else {
      return al_sym("false");
    }
  } else if (al_equal(op, "h.fx.le")) {
    if (al_tail(a) <= al_tail(b)) {
      return al_sym("true");
    } else {
      return al_sym("false");
    }
  } else if (al_equal(op, "h.fx.gt")) {
    if (al_tail(a) > al_tail(b)) {
      return al_sym("true");
    } else {
      return al_sym("false");
    }
  } else if (al_equal(op, "h.fx.ge")) {
    if (al_tail(a) >= al_tail(b)) {
      return al_sym("true");
    } else {
      return al_sym("false");
    }
  } else {
    return nullptr;
  }
}

/// Field operand a read of root `r` yields, or nil: `l.load` (type `ty`, tagged offset), `h.car` / `h.cdr`, or
/// `h.vec.ref` with a known non-negative index. A header read is resolved separately.
[[nodiscard]] AlVal xa_air_sroa_field_op(auto r, auto op, auto args, [[maybe_unused]] auto ci, auto cv) {
  if (al_equal(op, "l.load")) {
    const auto ty = xa_air_sroa_imm_type(al_nth(int64_t{0}, args));
    const auto off = xa_air_sroa_imm_int(al_nth(int64_t{2}, args));
    const auto s = al_if((al_is_null(ty) || al_is_null(off) || (!(xa_list_len(args) == int64_t{3}))), [&]() { return nullptr; }, [&]() { return al_get(xa_air_sroa_r_slots(r), off); });
    if (al_is_pair(s) && al_equal(al_head(s), ty)) {
      return al_tail(s);
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "h.car") && al_equal(xa_air_sroa_r_kind(r), "pair")) {
    return al_nth(int64_t{0}, xa_air_sroa_r_elems(r));
  } else if (al_equal(op, "h.cdr") && al_equal(xa_air_sroa_r_kind(r), "pair")) {
    return al_nth(int64_t{1}, xa_air_sroa_r_elems(r));
  } else if (al_equal(op, "h.vec.ref") &&
    al_equal(xa_air_sroa_r_kind(r), "vec") &&
    (xa_list_len(args) == int64_t{2})) {
    const auto kc = xa_air_sroa_cv_of(al_nth(int64_t{1}, args), cv);
    const auto k = al_if((al_is_pair(kc) && al_eq(al_head(kc), al_sym("i"))), [&]() { return al_tail(kc); }, [&]() { return nullptr; });
    const auto s = al_if((al_is_null(k) || (k < int64_t{0})), [&]() { return nullptr; }, [&]() { return al_get(xa_air_sroa_r_slots(r), al_fx_add(int64_t{11}, al_fx_mul(k, int64_t{8}))); });
    if (al_is_pair(s) && al_equal(al_head(s), "val")) {
      return al_tail(s);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when an `l.load` of root `r` reads its header word.
[[nodiscard]] AlVal xa_air_sroa_hdr_load_p(auto r, auto args) {
  return ((!al_is_null(xa_air_sroa_r_hdr(r))) &&
    (xa_list_len(args) == int64_t{3}) &&
    al_equal(xa_air_sroa_imm_type(al_nth(int64_t{0}, args)), "i64") &&
    al_equal(xa_air_sroa_imm_int(al_nth(int64_t{2}, args)), al_fx_sub(int64_t{0}, xa_air_sroa_r_tag(r))));
}

/// Vector length of an active vector root, from its length slot, or nil.
[[nodiscard]] AlVal xa_air_sroa_vec_len(auto r) {
  const auto s = al_get(xa_air_sroa_r_slots(r), int64_t{3});
  if (al_equal(xa_air_sroa_r_kind(r), "vec") && al_is_pair(s) && al_equal(al_head(s), "i64")) {
    return xa_air_sroa_imm_int(al_tail(s));
  } else {
    return nullptr;
  }
}

/// Records the constant facts one instruction defines given the active roots: header and field reads, kind tests,
/// vector lengths and the comparisons over them. Returns `(ci cv cb)`.
[[nodiscard]] AlVal xa_air_sroa_const_inst(auto ins, auto ctx, auto good, auto cs) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  const auto d0 = xa_air_sroa_dst1(ins);
  const auto ci = al_nth(int64_t{0}, cs);
  const auto cv = al_nth(int64_t{1}, cs);
  const auto cb = al_nth(int64_t{2}, cs);
  const auto r0 = al_if(al_is_pair(args), [&]() { return xa_air_sroa_op_root(al_head(args), ctx, good); }, [&]() { return nullptr; });
  const auto r1 = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xa_air_sroa_op_root(al_nth(int64_t{1}, args), ctx, good); }, [&]() { return nullptr; });
  if (al_is_null(d0) || al_has(ci, d0) || al_has(cv, d0) || al_has(cb, d0)) {
    return cs;
  } else if (al_equal(op, "h.const")) {
    const auto c = xa_air_sroa_cv_of(al_head(args), cv);
    if (al_is_null(c)) {
      return cs;
    } else {
      return al_list(ci, al_put(cv, d0, c), cb);
    }
  } else if ((!al_is_null(r1)) && al_equal(op, "l.load") && al_truthy(xa_air_sroa_hdr_load_p(r1, args))) {
    return al_list(al_put(ci, d0, xa_air_sroa_r_hdr(r1)), cv, cb);
  } else if ((!al_is_null(r1)) && al_equal(op, "l.load")) {
    const auto f = xa_air_sroa_field_op(r1, op, args, ci, cv);
    const auto ty = xa_air_sroa_imm_type(al_nth(int64_t{0}, args));
    if (al_is_null(f)) {
      return cs;
    } else if (al_equal(ty, "i64")) {
      const auto k = xa_air_sroa_ci_of(f, ci);
      if (al_is_null(k)) {
        return cs;
      } else {
        return al_list(al_put(ci, d0, k), cv, cb);
      }
    } else if (al_equal(ty, "val")) {
      const auto c = xa_air_sroa_cv_of(f, cv);
      if (al_is_null(c)) {
        return cs;
      } else {
        return al_list(ci, al_put(cv, d0, c), cb);
      }
    } else {
      return cs;
    }
  } else if ((!al_is_null(r1)) &&
    al_equal(op, "h.is") &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-kind"))) {
    const auto k = xa_air_sroa_kind_test(r1, al_str(al_nth(int64_t{1}, al_head(args))));
    if (al_is_null(k)) {
      return cs;
    } else {
      return al_list(
        ci,
        cv,
        al_put(cb, d0, (al_eq(k, al_sym("yes")) ? al_sym("true") : al_sym("false")))
      );
    }
  } else if ((!al_is_null(r0)) && al_equal(op, "h.null?")) {
    return al_list(ci, cv, al_put(cb, d0, al_sym("false")));
  } else if ((!al_is_null(r0)) && al_equal(op, "h.vec.len")) {
    const auto n = xa_air_sroa_vec_len(r0);
    if (al_is_null(n)) {
      return cs;
    } else {
      return al_list(ci, al_put(cv, d0, al_cons(al_sym("i"), n)), cb);
    }
  } else if ((!al_is_null(r0)) &&
    (al_equal(op, "h.car") || al_equal(op, "h.cdr") || al_equal(op, "h.vec.ref"))) {
    const auto f = xa_air_sroa_field_op(r0, op, args, ci, cv);
    const auto c = al_if(al_is_null(f), [&]() { return nullptr; }, [&]() { return xa_air_sroa_cv_of(f, cv); });
    if (al_is_null(c)) {
      return cs;
    } else {
      return al_list(ci, al_put(cv, d0, c), cb);
    }
  } else if (al_equal(op, "l.shr") || al_equal(op, "l.and")) {
    const auto k = xa_air_sroa_fold_i64(op, args, ci);
    if (al_is_null(k)) {
      return cs;
    } else {
      return al_list(al_put(ci, d0, k), cv, cb);
    }
  } else if ((al_len(op) > int64_t{2}) &&
    al_equal(al_sub(op, int64_t{0}, int64_t{2}), "l.") &&
    (xa_list_len(args) == int64_t{2})) {
    const auto t1 = xa_air_sroa_fold_cmp(op, args, ci);
    if (al_is_null(t1)) {
      return cs;
    } else {
      return al_list(ci, cv, al_put(cb, d0, t1));
    }
  } else if ((al_len(op) > int64_t{2}) &&
    al_equal(al_sub(op, int64_t{0}, int64_t{2}), "h.") &&
    (xa_list_len(args) == int64_t{2})) {
    const auto t1 = xa_air_sroa_fold_vcmp(op, args, cv);
    if (al_is_null(t1)) {
      return cs;
    } else {
      return al_list(ci, cv, al_put(cb, d0, t1));
    }
  } else {
    return cs;
  }
}

/// Constant sweep over one block's instructions.
[[nodiscard]] AlVal xa_air_sroa_const_insts(auto insts, auto i, auto n, auto ctx, auto good, auto cs) {
  if (i >= n) {
    return cs;
  } else {
    return xa_air_sroa_const_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      ctx,
      good,
      xa_air_sroa_const_inst(al_vec_ref(insts, i), ctx, good, cs)
    );
  }
}

/// Constant sweeps over all blocks, repeated (bounded by `fuel`) until no new fact appears. Returns `(ci cv cb)`.
[[nodiscard]] AlVal xa_air_sroa_consts(auto blocks, auto b, auto nb, auto ctx, auto good, auto cs, int64_t fuel, int64_t n0) {
  if (b >= nb) {
    const auto n1 = al_fx_add(al_len(al_nth(int64_t{0}, cs)), al_fx_add(al_len(al_nth(int64_t{1}, cs)), al_len(al_nth(int64_t{2}, cs))));
    if ((fuel > int64_t{0}) && (!(n1 == n0))) {
      return xa_air_sroa_consts(
        blocks,
        int64_t{0},
        nb,
        ctx,
        good,
        cs,
        al_fx_sub(fuel, int64_t{1}),
        n1
      );
    } else {
      return cs;
    }
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_sroa_consts(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      ctx,
      good,
      xa_air_sroa_const_insts(insts, int64_t{0}, al_len(insts), ctx, good, cs),
      fuel,
      n0
    );
  }
}

/// Successor block names of one block under the decided branches of `cb` (instruction-level targets included).
[[nodiscard]] AlVal xa_air_sroa_succ_names(auto blk, auto cb) {
  const auto term = xa_air_opt_cfold_term(xa_air_blk_term(blk), cb);
  const auto insts = xa_air_blk_insts(blk);
  return xa_air_sroa_inst_succs(
    insts,
    int64_t{0},
    al_len(insts),
    xa_air_sroa_edge_names(xa_air_term_args(term), nullptr)
  );
}

/// Appends the instruction-level block-reference targets of `insts` to `acc`.
[[nodiscard]] AlVal xa_air_sroa_inst_succs(auto insts, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_sroa_inst_succs(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_sroa_edge_names(xa_air_inst_args(al_vec_ref(insts, i)), acc)
    );
  }
}

/// Prepends the block-reference target names of `ops` to `acc`.
[[nodiscard]] AlVal xa_air_sroa_edge_names(auto ops, auto acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto op = al_head(ops);
    const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
    if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_air_sroa_edge_names(al_tail(ops), al_cons(al_nth(int64_t{1}, op), acc));
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      return xa_air_sroa_edge_names(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), acc);
    } else {
      return xa_air_sroa_edge_names(al_tail(ops), acc);
    }
  }
}

/// Worklist reachability from the entry block over decided edges. Returns the set of reachable block names.
[[nodiscard]] AlVal xa_air_sroa_reach(auto work, auto blocks, auto blkidx, auto cb, auto seen) {
  if (al_is_null(work)) {
    return seen;
  } else {
    const auto nm = al_head(work);
    if (al_has(seen, nm)) {
      return xa_air_sroa_reach(al_tail(work), blocks, blkidx, cb, seen);
    } else {
      const auto bi = al_get(blkidx, nm);
      if (al_is_null(bi)) {
        return xa_air_sroa_reach(al_tail(work), blocks, blkidx, cb, seen);
      } else {
        return xa_air_sroa_reach(
          xa_append_fast(xa_air_sroa_succ_names(al_vec_ref(blocks, bi), cb), al_tail(work)),
          blocks,
          blkidx,
          cb,
          al_put(seen, nm, true)
        );
      }
    }
  }
}

/// Positions of the operands of `args` that alias an active root, as a list of `(pos . root-name)`. An alias nested in
/// a `blk-ref` or `sw-arm` operand (an `h.case` target argument) gets position -1, which no use action accepts.
[[nodiscard]] AlVal xa_air_sroa_alias_args(auto args, auto j, auto ctx, auto good, auto acc) {
  if (al_is_null(args)) {
    return acc;
  } else {
    const auto op = al_head(args);
    const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
    const auto nm = xa_air_sroa_vname(op);
    const auto rn = al_if(al_is_null(nm), [&]() { return nullptr; }, [&]() { return al_get(al_nth(int64_t{1}, ctx), nm); });
    return xa_air_sroa_alias_args(
      al_tail(args),
      al_fx_add(j, int64_t{1}),
      ctx,
      good,
      [&]() -> AlVal {
        if (al_eq(tag, al_sym("blk-ref")) || al_eq(tag, al_sym("sw-arm"))) {
          return xa_air_sroa_alias_nested(al_list(op), ctx, good, acc);
        } else if ((!al_is_null(rn)) && al_has(good, rn)) {
          return al_cons(al_cons(j, rn), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Worklist walk of nested `blk-ref` / `sw-arm` operands: every active alias found is recorded at position -1.
[[nodiscard]] AlVal xa_air_sroa_alias_nested(auto ops, auto ctx, auto good, auto acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto op = al_head(ops);
    const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
    const auto nm = xa_air_sroa_vname(op);
    const auto rn = al_if(al_is_null(nm), [&]() { return nullptr; }, [&]() { return al_get(al_nth(int64_t{1}, ctx), nm); });
    if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_air_sroa_alias_nested(
        xa_append_fast(al_nth(int64_t{2}, op), al_tail(ops)),
        ctx,
        good,
        acc
      );
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      return xa_air_sroa_alias_nested(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), ctx, good, acc);
    } else if ((!al_is_null(rn)) && al_has(good, rn)) {
      return xa_air_sroa_alias_nested(
        al_tail(ops),
        ctx,
        good,
        al_cons(al_cons(int64_t{-1}, rn), acc)
      );
    } else {
      return xa_air_sroa_alias_nested(al_tail(ops), ctx, good, acc);
    }
  }
}

/// Marks every root of a `(pos . root)` list bad.
[[nodiscard]] AlVal xa_air_sroa_mark_bad(auto hits, auto bad) {
  if (al_is_null(hits)) {
    return bad;
  } else {
    return xa_air_sroa_mark_bad(al_tail(hits), al_put(bad, al_tail(al_head(hits)), true));
  }
}

/// Rewrite action for one use of root `r` at operand `pos` of instruction `ins`, or nil when the use escapes:
/// 'del (a decided forwarding check whose result `alias` maps to the same root `rn`), `(rep inst)` or
/// `(val dst type operand)` for a field read.
[[nodiscard]] AlVal xa_air_sroa_use_action(auto r, auto rn, auto pos, auto ins, auto cs, auto alias) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  const auto dsts = xa_air_inst_dsts(ins);
  const auto src = xa_air_inst_src(ins);
  const auto ci = al_nth(int64_t{0}, cs);
  const auto cv = al_nth(int64_t{1}, cs);
  if (pos < int64_t{0}) {
    return nullptr;
  } else if (!(al_is_pair(dsts) && al_is_null(al_tail(dsts)))) {
    return nullptr;
  } else if ((al_equal(op, "h.refine") || al_equal(op, "h.check")) &&
    (!(al_equal(al_get(alias, xa_air_v_dst_name(al_head(dsts))), rn)))) {
    return nullptr;
  } else if (al_equal(op, "h.refine") &&
    (pos == int64_t{0}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-fact"))) {
    if (al_eq(xa_air_sroa_fact_test(r, al_nth(int64_t{1}, al_nth(int64_t{1}, args))), al_sym("yes"))) {
      return al_sym("del");
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "h.check") &&
    (pos == int64_t{1}) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-kind"))) {
    if (al_eq(xa_air_sroa_kind_test(r, al_str(al_nth(int64_t{1}, al_head(args)))), al_sym("yes"))) {
      return al_sym("del");
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "h.is") &&
    (pos == int64_t{1}) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-kind"))) {
    const auto k = xa_air_sroa_kind_test(r, al_str(al_nth(int64_t{1}, al_head(args))));
    if (al_is_null(k)) {
      return nullptr;
    } else {
      return al_list(
        al_sym("rep"),
        xa_air_opt_h_b1_fold_inst(dsts, src, nullptr, al_eq(k, al_sym("yes")))
      );
    }
  } else if (al_equal(op, "h.null?") && (pos == int64_t{0})) {
    return al_list(al_sym("rep"), xa_air_opt_h_b1_fold_inst(dsts, src, nullptr, nullptr));
  } else if (al_equal(op, "l.load") &&
    (pos == int64_t{1}) &&
    al_truthy(xa_air_sroa_hdr_load_p(r, args))) {
    return al_list(
      al_sym("rep"),
      xa_air_mk_inst(
        dsts,
        "l.add",
        al_list(
          al_list(al_sym("imm-i"), xa_air_sroa_r_hdr(r)),
          al_list(al_sym("imm-i"), int64_t{0})
        ),
        nullptr,
        src,
        nullptr
      )
    );
  } else if (al_equal(op, "h.vec.len") && (pos == int64_t{0}) && (!al_is_null(xa_air_sroa_vec_len(r)))) {
    const auto c = al_list(al_sym("imm-i"), xa_air_sroa_vec_len(r));
    return al_list(
      al_sym("rep"),
      xa_air_mk_inst(dsts, "h.const", al_list(c), al_list("fix"), src, nullptr)
    );
  } else if ((al_equal(op, "l.load") && (pos == int64_t{1})) ||
    ((pos == int64_t{0}) &&
      (al_equal(op, "h.car") || al_equal(op, "h.cdr") || al_equal(op, "h.vec.ref")))) {
    const auto f = xa_air_sroa_field_op(r, op, args, ci, cv);
    const auto ty = al_if(al_equal(op, "l.load"), [&]() { return xa_air_sroa_imm_type(al_nth(int64_t{0}, args)); }, [&]() { return "val"; });
    if (al_is_null(f)) {
      return nullptr;
    } else {
      return al_list(al_sym("val"), xa_air_v_dst_name(al_head(dsts)), ty, f);
    }
  } else {
    return nullptr;
  }
}

/// Classifies the instructions of one reachable block. Returns `(bad acts)`, `acts` mapping a root name to its list of
/// `(key . action)`.
[[nodiscard]] AlVal xa_air_sroa_classify_insts(auto insts, auto i, auto n, auto b, auto ctx, auto good, auto cs, auto bad, auto acts) {
  if (i >= n) {
    return al_list(bad, acts);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto hits = xa_air_sroa_alias_args(xa_air_inst_args(ins), int64_t{0}, ctx, good, nullptr);
    if (al_is_null(hits)) {
      return xa_air_sroa_classify_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        ctx,
        good,
        cs,
        bad,
        acts
      );
    } else if (al_is_pair(al_tail(hits))) {
      return xa_air_sroa_classify_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        ctx,
        good,
        cs,
        xa_air_sroa_mark_bad(hits, bad),
        acts
      );
    } else {
      const auto rn = al_tail(al_head(hits));
      const auto a = xa_air_sroa_use_action(
        al_get(al_nth(int64_t{0}, ctx), rn),
        rn,
        al_head(al_head(hits)),
        ins,
        cs,
        al_nth(int64_t{1}, ctx)
      );
      if (al_is_null(a)) {
        return xa_air_sroa_classify_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          ctx,
          good,
          cs,
          al_put(bad, rn, true),
          acts
        );
      } else {
        return xa_air_sroa_classify_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          ctx,
          good,
          cs,
          bad,
          al_put(acts, rn, al_cons(al_cons(xa_air_sroa_key(b, i), a), al_get(acts, rn)))
        );
      }
    }
  }
}

/// Checks the block-reference arguments of a reachable terminator: an active alias may only flow into a parameter that
/// aliases the same root. Returns the updated bad set.
[[nodiscard]] AlVal xa_air_sroa_classify_edge(auto bname, auto args, auto j, auto ctx, auto good, auto bad) {
  if (al_is_null(args)) {
    return bad;
  } else {
    const auto nm = xa_air_sroa_vname(al_head(args));
    const auto rn = al_if(al_is_null(nm), [&]() { return nullptr; }, [&]() { return al_get(al_nth(int64_t{1}, ctx), nm); });
    const auto pn = xa_air_sroa_param_name_at(ctx, bname, j);
    const auto ok = al_or(
      al_is_null(rn),
      [&]() -> AlVal {
        return al_or(
          (!(al_has(good, rn))),
          [&]() -> AlVal {
            return al_or(
              ((!al_is_null(pn)) &&
                al_has(al_nth(int64_t{4}, ctx), pn) &&
                al_equal(al_get(al_nth(int64_t{1}, ctx), pn), rn)),
              [&]() -> AlVal {
                return xa_air_sroa_grp_edge_p(ctx, good, pn, rn);
              }
            );
          }
        );
      }
    );
    return xa_air_sroa_classify_edge(
      bname,
      al_tail(args),
      al_fx_add(j, int64_t{1}),
      ctx,
      good,
      al_if(al_truthy(ok), [&]() { return bad; }, [&]() { return al_put(bad, rn, true); })
    );
  }
}

/// True when root `rn` may flow into active phi-group parameter `pn`: a parameter or feeding root of the same group.
[[nodiscard]] AlVal xa_air_sroa_grp_edge_p(auto ctx, auto good, auto pn, auto rn) {
  const auto gid = al_if(al_is_null(pn), [&]() { return nullptr; }, [&]() { return al_get(al_nth(int64_t{6}, ctx), pn); });
  return al_and(
    (!al_is_null(gid)),
    [&]() -> AlVal {
      return al_and(
        al_has(good, pn),
        [&]() -> AlVal {
          return al_or(
            al_equal(al_get(al_nth(int64_t{6}, ctx), rn), gid),
            [&]() -> AlVal {
              return xa_air_sroa_int_in_p(gid, al_get(al_nth(int64_t{7}, ctx), rn));
            }
          );
        }
      );
    }
  );
}

/// Name of parameter `j` of block `bname`, or nil.
[[nodiscard]] AlVal xa_air_sroa_param_name_at(auto ctx, auto bname, auto j) {
  const auto bi = al_get(al_nth(int64_t{3}, ctx), bname);
  if (al_is_null(bi)) {
    return nullptr;
  } else {
    const auto p = al_nth(j, xa_air_blk_params(al_vec_ref(al_nth(int64_t{2}, ctx), bi)));
    if (al_is_null(p)) {
      return nullptr;
    } else {
      return xa_air_v_param_name(p);
    }
  }
}

/// Checks all operands of a reachable terminator (decided branches folded first): a direct alias operand escapes.
[[nodiscard]] AlVal xa_air_sroa_classify_term(auto ops, auto ctx, auto good, auto bad) {
  if (al_is_null(ops)) {
    return bad;
  } else {
    const auto op = al_head(ops);
    const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
    if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_air_sroa_classify_term(
        al_tail(ops),
        ctx,
        good,
        xa_air_sroa_classify_edge(
          al_nth(int64_t{1}, op),
          al_nth(int64_t{2}, op),
          int64_t{0},
          ctx,
          good,
          bad
        )
      );
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      return xa_air_sroa_classify_term(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), ctx, good, bad);
    } else {
      return xa_air_sroa_classify_term(
        al_tail(ops),
        ctx,
        good,
        xa_air_sroa_mark_bad(
          xa_air_sroa_alias_args(al_list(op), int64_t{0}, ctx, good, nullptr),
          bad
        )
      );
    }
  }
}

/// Classifies every reachable block. Returns `(bad acts)`.
[[nodiscard]] AlVal xa_air_sroa_classify(auto blocks, auto b, auto nb, auto ctx, auto good, auto cs, auto reach, auto bad, auto acts) {
  if (b >= nb) {
    return al_list(bad, acts);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    if (!(al_has(reach, xa_air_blk_name(blk)))) {
      return xa_air_sroa_classify(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        ctx,
        good,
        cs,
        reach,
        bad,
        acts
      );
    } else {
      const auto insts = xa_air_blk_insts(blk);
      const auto r = xa_air_sroa_classify_insts(
        insts,
        int64_t{0},
        al_len(insts),
        b,
        ctx,
        good,
        cs,
        bad,
        acts
      );
      const auto term = xa_air_opt_cfold_term(xa_air_blk_term(blk), al_nth(int64_t{2}, cs));
      const auto bad2 = xa_air_sroa_classify_term(xa_air_term_args(term), ctx, good, al_nth(int64_t{0}, r));
      return xa_air_sroa_classify(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        ctx,
        good,
        cs,
        reach,
        bad2,
        al_nth(int64_t{1}, r)
      );
    }
  }
}

/// Removes the roots of `names` that `bad` holds from the active set. Returns `(good . removed-any)`.
[[nodiscard]] AlVal xa_air_sroa_drop_bad(auto names, auto bad, auto good, auto chg) {
  if (al_is_null(names)) {
    return al_cons(good, chg);
  } else if (al_has(bad, al_head(names)) && al_has(good, al_head(names))) {
    return xa_air_sroa_drop_bad(al_tail(names), bad, al_del(good, al_head(names)), true);
  } else {
    return xa_air_sroa_drop_bad(al_tail(names), bad, good, chg);
  }
}

/// Shrinks the active root set to a fixed point: constant facts and reachability come from the active roots only, and a
/// root with an escaping use in a reachable block leaves the set. Returns `(good cs reach acts)`.
[[nodiscard]] AlVal xa_air_sroa_solve(auto ctx, auto good, int64_t fuel) {
  const auto blocks = al_nth(int64_t{2}, ctx);
  const auto nb = al_len(blocks);
  const auto cs = xa_air_sroa_consts(
    blocks,
    int64_t{0},
    nb,
    ctx,
    good,
    al_list(AlMap{}, AlMap{}, AlMap{}),
    int64_t{6},
    int64_t{0}
  );
  const auto reach = xa_air_sroa_reach(
    al_list(xa_air_blk_name(al_at_c<0>(blocks))),
    blocks,
    al_nth(int64_t{3}, ctx),
    al_nth(int64_t{2}, cs),
    AlMap{}
  );
  const auto cr = xa_air_sroa_classify(blocks, int64_t{0}, nb, ctx, good, cs, reach, AlMap{}, AlMap{});
  const auto dr = xa_air_sroa_drop_bad(al_nth(int64_t{5}, ctx), al_nth(int64_t{0}, cr), good, nullptr);
  const auto gp = xa_air_sroa_grp_prop(
    al_map_keys(al_nth(int64_t{8}, ctx)),
    al_nth(int64_t{8}, ctx),
    al_head(dr),
    nullptr
  );
  const auto chg = al_or(al_tail(dr), [&]() -> AlVal { return al_tail(gp); });
  if (al_truthy(chg) && (fuel > int64_t{0}) && (al_len(al_head(gp)) > int64_t{0})) {
    return xa_air_sroa_solve(ctx, al_head(gp), al_fx_sub(fuel, int64_t{1}));
  } else {
    return al_list(
      al_if(al_truthy(chg), [&]() { return AlMap{}; }, [&]() { return good; }),
      cs,
      reach,
      al_nth(int64_t{1}, cr)
    );
  }
}

/// Drops every parameter of a phi group that has a parameter or feeding root outside the active set. Returns
/// `(good . removed-any)`.
[[nodiscard]] AlVal xa_air_sroa_grp_prop(auto gids, auto gmem, auto good, auto chg) {
  if (al_is_null(gids)) {
    return al_cons(good, chg);
  } else {
    const auto m = al_get(gmem, al_head(gids));
    const auto dead = ((!(al_truthy(xa_air_sroa_all_in_p(al_head(m), good)))) ||
      (!(al_truthy(xa_air_sroa_all_in_p(al_tail(m), good)))));
    const auto live = xa_air_sroa_any_in_p(al_head(m), good);
    if (al_truthy(dead) && al_truthy(live)) {
      return xa_air_sroa_grp_prop(al_tail(gids), gmem, xa_air_sroa_del_all(al_head(m), good), true);
    } else {
      return xa_air_sroa_grp_prop(al_tail(gids), gmem, good, chg);
    }
  }
}

/// True when the set `s` holds every name of `xs`.
[[nodiscard]] AlVal xa_air_sroa_all_in_p(auto xs, auto s) {
  if (al_is_null(xs)) {
    return true;
  } else if (!(al_has(s, al_head(xs)))) {
    return nullptr;
  } else {
    return xa_air_sroa_all_in_p(al_tail(xs), s);
  }
}

/// True when the set `s` holds some name of `xs`.
[[nodiscard]] AlVal xa_air_sroa_any_in_p(auto xs, auto s) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_has(s, al_head(xs))) {
    return true;
  } else {
    return xa_air_sroa_any_in_p(al_tail(xs), s);
  }
}

/// Removes every name of `xs` from the set `s`.
[[nodiscard]] AlVal xa_air_sroa_del_all(auto xs, auto s) {
  if (al_is_null(xs)) {
    return s;
  } else {
    return xa_air_sroa_del_all(
      al_tail(xs),
      al_if(al_has(s, al_head(xs)), [&]() { return al_del(s, al_head(xs)); }, [&]() { return s; })
    );
  }
}

/// Builds the rewrite tables of the surviving roots: `(act subst dead drop)` with `act` (key -> action), `subst`
/// (field read dst -> variable), `dead` (alias names) and `drop` (block name -> dropped parameter indices).
[[nodiscard]] AlVal xa_air_sroa_plan(auto names, auto ctx, auto good, auto acts, auto tbl) {
  if (al_is_null(names)) {
    return tbl;
  } else {
    const auto rn = al_head(names);
    if (!(al_has(good, rn))) {
      return xa_air_sroa_plan(al_tail(names), ctx, good, acts, tbl);
    } else {
      const auto r = al_get(al_nth(int64_t{0}, ctx), rn);
      const auto act0 = xa_air_sroa_plan_dels(
        al_cons(al_nth(int64_t{6}, r), al_nth(int64_t{7}, r)),
        al_nth(int64_t{0}, tbl)
      );
      const auto st = xa_air_sroa_plan_acts(al_get(acts, rn), act0, al_nth(int64_t{1}, tbl));
      return xa_air_sroa_plan(
        al_tail(names),
        ctx,
        good,
        acts,
        al_list(al_head(st), al_tail(st), al_nth(int64_t{2}, tbl), al_nth(int64_t{3}, tbl))
      );
    }
  }
}

/// Marks the defining, allocation and store instruction keys of a surviving root for deletion.
[[nodiscard]] AlVal xa_air_sroa_plan_dels(auto keys, auto act) {
  if (al_is_null(keys)) {
    return act;
  } else if (al_is_null(al_head(keys))) {
    return xa_air_sroa_plan_dels(al_tail(keys), act);
  } else {
    return xa_air_sroa_plan_dels(al_tail(keys), al_put(act, al_head(keys), al_sym("del")));
  }
}

/// Adds one root's use actions to `act`, routing variable field reads into `subst`. Returns `(act . subst)`.
[[nodiscard]] AlVal xa_air_sroa_plan_acts(auto as, auto act, auto subst) {
  if (al_is_null(as)) {
    return al_cons(act, subst);
  } else {
    const auto k = al_head(al_head(as));
    const auto a = al_tail(al_head(as));
    if (al_is_pair(a) &&
      al_eq(al_head(a), al_sym("val")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, a)), al_sym("var"))) {
      return xa_air_sroa_plan_acts(
        al_tail(as),
        al_put(act, k, al_sym("del")),
        al_put(subst, al_nth(int64_t{1}, a), al_nth(int64_t{3}, a))
      );
    } else {
      return xa_air_sroa_plan_acts(al_tail(as), al_put(act, k, a), subst);
    }
  }
}

/// Collects the dead alias names and dropped block parameters of the surviving roots by walking the alias names.
[[nodiscard]] AlVal xa_air_sroa_plan_aliases(auto anames, auto ctx, auto good, auto dead, auto drop) {
  if (al_is_null(anames)) {
    return al_cons(dead, drop);
  } else {
    const auto nm = al_head(anames);
    const auto rn = al_get(al_nth(int64_t{1}, ctx), nm);
    const auto pp = al_get(al_nth(int64_t{4}, ctx), nm);
    if (!(al_has(good, rn))) {
      return xa_air_sroa_plan_aliases(al_tail(anames), ctx, good, dead, drop);
    } else {
      return xa_air_sroa_plan_aliases(
        al_tail(anames),
        ctx,
        good,
        al_put(dead, nm, true),
        al_if(al_is_null(pp), [&]() { return drop; }, [&]() { return al_put(drop, al_head(pp), al_cons(al_tail(pp), al_get(drop, al_head(pp)))); })
      );
    }
  }
}

/// Resolves an operand through the substitution map (bounded chain walk).
[[nodiscard]] AlVal xa_air_sroa_resolve(auto op, auto subst, int64_t fuel) {
  const auto nm = xa_air_sroa_vname(op);
  const auto rep = al_if(al_is_null(nm), [&]() { return nullptr; }, [&]() { return al_get(subst, nm); });
  if (al_is_null(rep) || (fuel <= int64_t{0})) {
    return op;
  } else {
    return xa_air_sroa_resolve(rep, subst, al_fx_sub(fuel, int64_t{1}));
  }
}

/// True when integer `j` occurs in list `xs`.
[[nodiscard]] AlVal xa_air_sroa_int_in_p(auto j, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_head(xs) == j) {
    return true;
  } else {
    return xa_air_sroa_int_in_p(j, al_tail(xs));
  }
}

/// Substitutes operands under the plan `tbl`, dropping or expanding the arguments of removed or split parameters.
[[nodiscard]] AlVal xa_air_sroa_subst_ops(auto ops, auto tbl, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto op = al_head(ops);
    const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
    return xa_air_sroa_subst_ops(
      al_tail(ops),
      tbl,
      al_cons([&]() -> AlVal {
        if (al_eq(tag, al_sym("var"))) {
          return xa_air_sroa_resolve(op, al_nth(int64_t{1}, tbl), int64_t{64});
        } else if (al_eq(tag, al_sym("blk-ref"))) {
          return xa_air_sroa_subst_blk_ref(op, tbl);
        } else if (al_eq(tag, al_sym("sw-arm")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, op)), al_sym("blk-ref"))) {
          return al_list(
            al_sym("sw-arm"),
            al_nth(int64_t{1}, op),
            xa_air_sroa_subst_blk_ref(al_nth(int64_t{2}, op), tbl)
          );
        } else {
          return op;
        }
      }(), acc)
    );
  }
}

/// Block reference with the arguments of its target's removed parameters dropped, split ones expanded, rest substituted.
[[nodiscard]] AlVal xa_air_sroa_subst_blk_ref(auto op, auto tbl) {
  return al_list(
    al_sym("blk-ref"),
    al_nth(int64_t{1}, op),
    xa_air_sroa_drop_args(
      al_nth(int64_t{2}, op),
      int64_t{0},
      al_get(al_nth(int64_t{3}, tbl), al_nth(int64_t{1}, op)),
      al_get(al_nth(int64_t{4}, tbl), al_nth(int64_t{1}, op)),
      tbl,
      nullptr
    )
  );
}

/// Block-reference argument list without the dropped indices `dj`, split indices `sp` expanded, the rest substituted.
[[nodiscard]] AlVal xa_air_sroa_drop_args(auto args, auto j, auto dj, auto sp, auto tbl, auto acc) {
  const auto se = al_if(al_is_null(args), [&]() { return nullptr; }, [&]() { return xa_air_sroa_assq(j, sp); });
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_air_sroa_int_in_p(j, dj))) {
    return xa_air_sroa_drop_args(al_tail(args), al_fx_add(j, int64_t{1}), dj, sp, tbl, acc);
  } else if (!al_is_null(se)) {
    return xa_air_sroa_drop_args(
      al_tail(args),
      al_fx_add(j, int64_t{1}),
      dj,
      sp,
      tbl,
      xa_air_sroa_expand(al_head(args), al_tail(se), tbl, acc)
    );
  } else {
    return xa_air_sroa_drop_args(
      al_tail(args),
      al_fx_add(j, int64_t{1}),
      dj,
      sp,
      tbl,
      al_cons(xa_air_sroa_resolve(al_head(args), al_nth(int64_t{1}, tbl), int64_t{64}), acc)
    );
  }
}

/// Entry `(j . specs)` of a split list, or nil.
[[nodiscard]] AlVal xa_air_sroa_assq(auto j, auto sp) {
  if (al_is_null(sp)) {
    return nullptr;
  } else if (al_head(al_head(sp)) == j) {
    return al_head(sp);
  } else {
    return xa_air_sroa_assq(j, al_tail(sp));
  }
}

/// Pushes the field operands (spec order) of the root an argument into a split parameter aliases onto `acc`.
[[nodiscard]] AlVal xa_air_sroa_expand(auto op, auto specs, auto tbl, auto acc) {
  if (al_is_null(specs)) {
    return acc;
  } else {
    const auto ctx = al_nth(int64_t{5}, tbl);
    const auto r = al_get(al_nth(int64_t{0}, ctx), al_get(al_nth(int64_t{1}, ctx), xa_air_sroa_vname(op)));
    const auto k = al_nth(int64_t{0}, al_head(specs));
    const auto f = [&]() -> AlVal {
      if (k == int64_t{-1}) {
        return al_nth(int64_t{0}, xa_air_sroa_r_elems(r));
      } else if (k == int64_t{-2}) {
        return al_nth(int64_t{1}, xa_air_sroa_r_elems(r));
      } else {
        return al_tail(al_get(xa_air_sroa_r_slots(r), k));
      }
    }();
    return xa_air_sroa_expand(
      op,
      al_tail(specs),
      tbl,
      al_cons(xa_air_sroa_resolve(f, al_nth(int64_t{1}, tbl), int64_t{64}), acc)
    );
  }
}

/// Facts with `len-of` references renamed through `subst` and dropped when they name a dead alias or a non-variable.
[[nodiscard]] AlVal xa_air_sroa_facts(auto facts, auto subst, auto dead, auto acc) {
  if (al_is_null(facts)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(facts);
    if (al_is_pair(f) && al_equal(al_head(f), "len-of") && al_is_pair(al_tail(f))) {
      const auto rep = xa_air_sroa_resolve(al_list(al_sym("var"), al_nth(int64_t{1}, f)), subst, int64_t{64});
      return xa_air_sroa_facts(
        al_tail(facts),
        subst,
        dead,
        al_if(((!(al_eq(al_head(rep), al_sym("var")))) || al_has(dead, al_nth(int64_t{1}, rep))), [&]() { return acc; }, [&]() { return al_cons(al_list("len-of", al_nth(int64_t{1}, rep)), acc); })
      );
    } else {
      return xa_air_sroa_facts(al_tail(facts), subst, dead, al_cons(f, acc));
    }
  }
}

/// Materializes a non-variable field operand read into `dst` of type `ty` (`h.const` or `l.add k 0`).
[[nodiscard]] AlVal xa_air_sroa_remat(auto dst, auto ty, auto op, auto src) {
  if (al_equal(ty, "i64")) {
    return xa_air_mk_inst(
      al_list(al_list(dst, "i64")),
      "l.add",
      al_list(op, al_list(al_sym("imm-i"), int64_t{0})),
      nullptr,
      src,
      nullptr
    );
  } else {
    return xa_air_mk_inst(
      al_list(al_list(dst, "val")),
      "h.const",
      al_list(op),
      nullptr,
      src,
      nullptr
    );
  }
}

/// Rewrites one block's instructions under the plan. Returns the new instruction list (reversed in `acc`).
[[nodiscard]] AlVal xa_air_sroa_rw_insts(auto insts, auto i, auto n, auto b, auto tbl, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto a = al_get(al_nth(int64_t{0}, tbl), xa_air_sroa_key(b, i));
    const auto subst = al_nth(int64_t{1}, tbl);
    if (al_eq(a, al_sym("del"))) {
      return xa_air_sroa_rw_insts(insts, al_fx_add(i, int64_t{1}), n, b, tbl, acc);
    } else if (al_is_pair(a) && al_eq(al_head(a), al_sym("rep"))) {
      return xa_air_sroa_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        tbl,
        al_cons(al_nth(int64_t{1}, a), acc)
      );
    } else if (al_is_pair(a) && al_eq(al_head(a), al_sym("val"))) {
      return xa_air_sroa_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        tbl,
        al_cons(xa_air_sroa_remat(
          al_nth(int64_t{1}, a),
          al_nth(int64_t{2}, a),
          xa_air_sroa_resolve(al_nth(int64_t{3}, a), subst, int64_t{64}),
          xa_air_inst_src(ins)
        ), acc)
      );
    } else {
      return xa_air_sroa_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        tbl,
        al_cons(xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          xa_air_inst_op(ins),
          xa_air_sroa_subst_ops(xa_air_inst_args(ins), tbl, nullptr),
          xa_air_sroa_facts(xa_air_inst_facts(ins), subst, al_nth(int64_t{2}, tbl), nullptr),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        ), acc)
      );
    }
  }
}

/// Block parameters without the dropped indices, split ones replaced by their field parameters, the `len-of` facts of
/// the rest renamed like instruction facts.
[[nodiscard]] AlVal xa_air_sroa_rw_params(auto ps, auto j, auto dj, auto sp, auto tbl, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_air_sroa_int_in_p(j, dj))) {
    return xa_air_sroa_rw_params(al_tail(ps), al_fx_add(j, int64_t{1}), dj, sp, tbl, acc);
  } else if (!(al_is_null(xa_air_sroa_assq(j, sp)))) {
    return xa_air_sroa_rw_params(
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      dj,
      sp,
      tbl,
      xa_air_sroa_spec_params(al_tail(xa_air_sroa_assq(j, sp)), acc)
    );
  } else {
    const auto p = al_head(ps);
    return xa_air_sroa_rw_params(
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      dj,
      sp,
      tbl,
      al_cons([&]() -> AlVal {
        if (al_is_pair(al_tail(p)) && al_is_pair(al_tail(al_tail(p)))) {
          return al_list(
            al_nth(int64_t{0}, p),
            al_nth(int64_t{1}, p),
            xa_air_sroa_facts(
              al_nth(int64_t{2}, p),
              al_nth(int64_t{1}, tbl),
              al_nth(int64_t{2}, tbl),
              nullptr
            )
          );
        } else {
          return p;
        }
      }(), acc)
    );
  }
}

/// Rewrites every reachable block (decided branches become jumps) and drops the unreachable ones.
[[nodiscard]] AlVal xa_air_sroa_rw_blocks(auto blocks, auto b, auto nb, auto reach, auto cb, auto tbl, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto bname = xa_air_blk_name(blk);
    if (!(al_has(reach, bname))) {
      return xa_air_sroa_rw_blocks(blocks, al_fx_add(b, int64_t{1}), nb, reach, cb, tbl, acc);
    } else {
      const auto insts = xa_air_blk_insts(blk);
      const auto term = xa_air_opt_cfold_term(xa_air_blk_term(blk), cb);
      const auto nterm = xa_air_mk_term(
        xa_air_term_op(term),
        xa_air_sroa_subst_ops(xa_air_term_args(term), tbl, nullptr),
        xa_air_term_src(term),
        xa_air_term_attrs(term)
      );
      const auto nblk = xa_air_mk_blk(
        xa_air_blk_id(blk),
        bname,
        xa_air_sroa_rw_params(
          xa_air_blk_params(blk),
          int64_t{0},
          al_get(al_nth(int64_t{3}, tbl), bname),
          al_get(al_nth(int64_t{4}, tbl), bname),
          tbl,
          nullptr
        ),
        xa_air_list_to_vec(xa_air_sroa_rw_insts(insts, int64_t{0}, al_len(insts), b, tbl, nullptr)),
        nterm,
        xa_air_blk_attrs(blk)
      );
      return xa_air_sroa_rw_blocks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        reach,
        cb,
        tbl,
        al_cons(nblk, acc)
      );
    }
  }
}

/// Block-name index of a block vector, rebuilt here because an inliner may leave the function's own index stale.
[[nodiscard]] AlVal xa_air_sroa_blkidx(auto blocks, auto b, auto nb, auto idx) {
  if (b >= nb) {
    return idx;
  } else {
    return xa_air_sroa_blkidx(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_put(idx, xa_air_blk_name(al_vec_ref(blocks, b)), b)
    );
  }
}

/// Initial active set: every discovered root.
[[nodiscard]] AlVal xa_air_sroa_all_good(auto names, auto good) {
  if (al_is_null(names)) {
    return good;
  } else {
    return xa_air_sroa_all_good(al_tail(names), al_put(good, al_head(names), true));
  }
}

/// One SROA round over a function, retried on a loop-versioned copy when nothing changes (extending the guard tails of
/// this pass invocation only when `tails-ok`). Returns `fn` itself when no root survives.
[[nodiscard]] AlVal xa_air_sroa_round(auto fn, auto tails_ok) {
  const auto r = xa_air_sroa_round_core(fn);
  if (al_eq(r, fn)) {
    return xa_air_sroa_version_try(fn, tails_ok);
  } else {
    return r;
  }
}

/// One SROA round without loop versioning: discovery, aliasing, loop-carried phi groups, the escape fixed point and
/// the rewrite. Returns `fn` itself when no root survives.
[[nodiscard]] AlVal xa_air_sroa_round_core(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto disc = xa_air_sroa_discover(blocks, nb);
  const auto names = al_nth(int64_t{1}, disc);
  if (al_is_null(names)) {
    return fn;
  } else {
    const auto cfg = xa_air_sroa_cfg_loop(blocks, int64_t{0}, nb, AlMap{}, AlMap{});
    const auto af0 = xa_air_sroa_alias_fix(
      blocks,
      al_head(cfg),
      al_tail(cfg),
      al_nth(int64_t{2}, disc),
      xa_air_sroa_seed_alias(names, AlMap{}),
      AlMap{},
      int64_t{8}
    );
    const auto gx = xa_air_sroa_gx(blocks, nb, cfg, al_head(af0), disc);
    const auto af = [&]() -> AlVal {
      if (al_is_null(al_nth(int64_t{5}, gx))) {
        return af0;
      } else {
        return xa_air_sroa_alias_fix(
          blocks,
          al_head(cfg),
          al_tail(cfg),
          al_nth(int64_t{2}, disc),
          xa_air_sroa_seed_alias(al_nth(int64_t{1}, gx), AlMap{}),
          AlMap{},
          int64_t{8}
        );
      }
    }();
    const auto blkidx = xa_air_sroa_blkidx(blocks, int64_t{0}, nb, AlMap{});
    const auto ctx = al_list(
      al_nth(int64_t{0}, gx),
      al_head(af),
      blocks,
      blkidx,
      al_tail(af),
      al_nth(int64_t{1}, gx),
      al_nth(int64_t{2}, gx),
      al_nth(int64_t{3}, gx),
      al_nth(int64_t{4}, gx)
    );
    const auto sv = xa_air_sroa_solve(
      ctx,
      xa_air_sroa_all_good(al_nth(int64_t{1}, gx), AlMap{}),
      al_fx_mul(int64_t{2}, al_fx_add(xa_list_len(al_nth(int64_t{1}, gx)), int64_t{1}))
    );
    if (al_len(al_nth(int64_t{0}, sv)) == int64_t{0}) {
      return fn;
    } else {
      return xa_air_sroa_apply(fn, blocks, nb, ctx, af, gx, sv);
    }
  }
}

/// Rewrites `fn` under the solved active set `sv`: deletions, field substitutions, dropped and split parameters.
[[nodiscard]] AlVal xa_air_sroa_apply(auto fn, auto blocks, auto nb, auto ctx, auto af, auto gx, auto sv) {
  const auto good = al_nth(int64_t{0}, sv);
  const auto t0 = xa_air_sroa_plan(
    al_nth(int64_t{5}, ctx),
    ctx,
    good,
    al_nth(int64_t{3}, sv),
    al_list(AlMap{}, AlMap{}, AlMap{}, AlMap{})
  );
  const auto dd = xa_air_sroa_plan_aliases(al_map_keys(al_head(af)), ctx, good, AlMap{}, AlMap{});
  const auto tbl = al_list(
    al_nth(int64_t{0}, t0),
    al_nth(int64_t{1}, t0),
    al_head(dd),
    al_tail(dd),
    xa_air_sroa_plan_split(al_nth(int64_t{5}, gx), good, AlMap{}),
    ctx
  );
  return xa_air_opt_rebuild_fn(
    fn,
    xa_air_sroa_rw_blocks(
      blocks,
      int64_t{0},
      nb,
      al_nth(int64_t{2}, sv),
      al_nth(int64_t{2}, al_nth(int64_t{1}, sv)),
      tbl,
      nullptr
    )
  );
}

/// Split table of the surviving group parameters `(p bname j specs)`: block name -> list of `(j . specs)`.
[[nodiscard]] AlVal xa_air_sroa_plan_split(auto ps, auto good, auto spl) {
  if (al_is_null(ps)) {
    return spl;
  } else {
    const auto e = al_head(ps);
    return xa_air_sroa_plan_split(
      al_tail(ps),
      good,
      al_if(al_has(good, al_nth(int64_t{0}, e)), [&]() { return al_put(spl, al_nth(int64_t{1}, e), al_cons(al_cons(al_nth(int64_t{2}, e), al_nth(int64_t{3}, e)), al_get(spl, al_nth(int64_t{1}, e)))); }, [&]() { return spl; })
    );
  }
}

/// Field parameters `(name type)` of one split parameter's specs `((slot type name) ...)`, pushed onto `acc`.
[[nodiscard]] AlVal xa_air_sroa_spec_params(auto specs, auto acc) {
  if (al_is_null(specs)) {
    return acc;
  } else {
    return xa_air_sroa_spec_params(
      al_tail(specs),
      al_cons(al_list(al_nth(int64_t{2}, al_head(specs)), al_nth(int64_t{1}, al_head(specs)), nullptr), acc)
    );
  }
}

/// Records the `h.const` symbol or fixnum operand of each destination of one block's instructions into `cvm`.
[[nodiscard]] AlVal xa_air_sroa_cv_insts(auto insts, auto i, auto n, auto cvm) {
  if (i >= n) {
    return cvm;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto d0 = xa_air_sroa_dst1(ins);
    const auto args = xa_air_inst_args(ins);
    const auto a0 = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
    const auto ok = ((!al_is_null(d0)) &&
      al_equal(al_str(xa_air_inst_op(ins)), "h.const") &&
      al_is_pair(a0) &&
      (al_eq(al_head(a0), al_sym("imm-sym")) || (!al_is_null(xa_air_sroa_imm_int(a0)))));
    return xa_air_sroa_cv_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_truthy(ok), [&]() { return al_put(cvm, d0, a0); }, [&]() { return cvm; })
    );
  }
}

/// Symbol and fixnum constants of every `h.const` destination of a function.
[[nodiscard]] AlVal xa_air_sroa_cv_scan(auto blocks, auto b, auto nb, auto cvm) {
  if (b >= nb) {
    return cvm;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_sroa_cv_scan(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_sroa_cv_insts(insts, int64_t{0}, al_len(insts), cvm)
    );
  }
}

/// Constant immediate a field operand stands for (a symbol or fixnum immediate, or an `h.const` of one), or nil.
[[nodiscard]] AlVal xa_air_sroa_op_const(auto op, auto cvm) {
  const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
  if (al_eq(tag, al_sym("var"))) {
    return al_get(cvm, al_nth(int64_t{1}, op));
  } else if (al_eq(tag, al_sym("imm-sym"))) {
    return op;
  } else if (!al_is_null(xa_air_sroa_imm_int(op))) {
    return op;
  } else {
    return nullptr;
  }
}

/// Adds the names one block defines (parameters and destinations) to the set `s`.
[[nodiscard]] AlVal xa_air_sroa_defs_insts(auto insts, auto i, auto n, auto s) {
  if (i >= n) {
    return s;
  } else {
    return xa_air_sroa_defs_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_sroa_defs_dsts(xa_air_inst_dsts(al_vec_ref(insts, i)), s)
    );
  }
}

/// Adds the destination names of `ds` (or block parameters) to the set `s`.
[[nodiscard]] AlVal xa_air_sroa_defs_dsts(auto ds, auto s) {
  if (al_is_null(ds)) {
    return s;
  } else {
    return xa_air_sroa_defs_dsts(al_tail(ds), al_put(s, al_nth(int64_t{0}, al_head(ds)), true));
  }
}

/// Every SSA name the blocks define (rebuilt here because an inliner may leave the value table stale).
[[nodiscard]] AlVal xa_air_sroa_defnames(auto blocks, auto b, auto nb, auto s) {
  if (b >= nb) {
    return s;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    return xa_air_sroa_defnames(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_sroa_defs_insts(
        insts,
        int64_t{0},
        al_len(insts),
        xa_air_sroa_defs_dsts(xa_air_blk_params(blk), s)
      )
    );
  }
}

/// Adds the terminator edges of `ops` leaving block `b` to `inc` as `target -> list of (b . args)`.
[[nodiscard]] AlVal xa_air_sroa_inc_edges(auto ops, auto b, auto inc) {
  if (al_is_null(ops)) {
    return inc;
  } else {
    const auto op = al_head(ops);
    const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
    if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_air_sroa_inc_edges(
        al_tail(ops),
        b,
        al_put(inc, al_nth(int64_t{1}, op), al_cons(al_cons(b, al_nth(int64_t{2}, op)), al_get(inc, al_nth(int64_t{1}, op))))
      );
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      return xa_air_sroa_inc_edges(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), b, inc);
    } else {
      return xa_air_sroa_inc_edges(al_tail(ops), b, inc);
    }
  }
}

/// Terminator edges into every block with their source block index.
[[nodiscard]] AlVal xa_air_sroa_inc_src(auto blocks, auto b, auto nb, auto inc) {
  if (b >= nb) {
    return inc;
  } else {
    return xa_air_sroa_inc_src(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_sroa_inc_edges(xa_air_term_args(xa_air_blk_term(al_vec_ref(blocks, b))), b, inc)
    );
  }
}

/// True when every incoming edge `(src . args)` of `es` carries exactly `n` arguments.
[[nodiscard]] AlVal xa_air_sroa_src_lens_p(auto es, auto n) {
  if (al_is_null(es)) {
    return true;
  } else if (!(xa_list_len(al_tail(al_head(es))) == n)) {
    return nullptr;
  } else {
    return xa_air_sroa_src_lens_p(al_tail(es), n);
  }
}

/// Adds the unaliased `val` parameters of one block to the candidates `cand` (name -> (block . index)).
[[nodiscard]] AlVal xa_air_sroa_gc_params(auto ps, auto j, auto bname, auto alias, auto cand) {
  if (al_is_null(ps)) {
    return cand;
  } else {
    const auto nm = xa_air_v_param_name(al_head(ps));
    return xa_air_sroa_gc_params(
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      bname,
      alias,
      al_if((al_equal(al_str(xa_air_v_param_type(al_head(ps))), "val") && (!(al_has(alias, nm)))), [&]() { return al_put(cand, nm, al_cons(bname, j)); }, [&]() { return cand; })
    );
  }
}

/// Candidate phi parameters: unaliased `val` parameters of blocks eligible for aliasing with uniform incoming edges.
[[nodiscard]] AlVal xa_air_sroa_gc_blocks(auto blocks, auto b, auto nb, auto inc, auto badt, auto alias, auto cand) {
  if (b >= nb) {
    return cand;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto bname = xa_air_blk_name(blk);
    const auto ps = xa_air_blk_params(blk);
    const auto es = al_get(inc, bname);
    return xa_air_sroa_gc_blocks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      inc,
      badt,
      alias,
      [&]() -> AlVal {
        if (al_is_null(ps) ||
          al_is_null(es) ||
          al_has(badt, bname) ||
          (!(al_truthy(xa_air_sroa_src_lens_p(es, xa_list_len(ps)))))) {
          return cand;
        } else {
          return xa_air_sroa_gc_params(ps, int64_t{0}, bname, alias, cand);
        }
      }()
    );
  }
}

/// Class of an incoming argument of a candidate: 'param (a candidate), 'root (an alias of a discovered root), 'ext (a
/// variable passed by a source block of the set `ext-ok`, or by any block when it is `t`), or nil.
[[nodiscard]] AlVal xa_air_sroa_arg_class(auto op, auto src, auto alias, auto roots, auto cand, auto ext_ok) {
  const auto nm = xa_air_sroa_vname(op);
  if (al_is_null(nm)) {
    return nullptr;
  } else if (al_has(cand, nm)) {
    return al_sym("param");
  } else if (al_has(alias, nm) && al_has(roots, al_get(alias, nm))) {
    return al_sym("root");
  } else if ((!al_is_null(ext_ok)) && (al_eq(ext_ok, true) || al_has(ext_ok, src))) {
    return al_sym("ext");
  } else {
    return nullptr;
  }
}

/// True when argument `j` of every incoming edge of `es` classifies.
[[nodiscard]] AlVal xa_air_sroa_gc_args_ok(auto es, auto j, auto alias, auto roots, auto cand, auto ext_ok) {
  if (al_is_null(es)) {
    return true;
  } else if (al_is_null(xa_air_sroa_arg_class(
    al_nth(j, al_tail(al_head(es))),
    al_head(al_head(es)),
    alias,
    roots,
    cand,
    ext_ok
  ))) {
    return nullptr;
  } else {
    return xa_air_sroa_gc_args_ok(al_tail(es), j, alias, roots, cand, ext_ok);
  }
}

/// One greatest-fixed-point sweep dropping candidates with an unclassifiable incoming argument. Returns (cand . changed).
[[nodiscard]] AlVal xa_air_sroa_gc_sweep(auto names, auto inc, auto alias, auto roots, auto cand, auto ext_ok, auto chg) {
  if (al_is_null(names)) {
    return al_cons(cand, chg);
  } else {
    const auto pj = al_get(cand, al_head(names));
    if (al_is_null(pj) ||
      al_truthy(xa_air_sroa_gc_args_ok(
        al_get(inc, al_head(pj)),
        al_tail(pj),
        alias,
        roots,
        cand,
        ext_ok
      ))) {
      return xa_air_sroa_gc_sweep(al_tail(names), inc, alias, roots, cand, ext_ok, chg);
    } else {
      return xa_air_sroa_gc_sweep(
        al_tail(names),
        inc,
        alias,
        roots,
        al_del(cand, al_head(names)),
        ext_ok,
        true
      );
    }
  }
}

/// Coinductive candidate set: sweeps until stable, or no candidate when `fuel` runs out first.
[[nodiscard]] AlVal xa_air_sroa_gc_fix(auto names, auto inc, auto alias, auto roots, auto cand, auto ext_ok, int64_t fuel) {
  const auto r = xa_air_sroa_gc_sweep(names, inc, alias, roots, cand, ext_ok, nullptr);
  if (!al_truthy(al_tail(r))) {
    return al_head(r);
  } else if (fuel > int64_t{0}) {
    return xa_air_sroa_gc_fix(
      names,
      inc,
      alias,
      roots,
      al_head(r),
      ext_ok,
      al_fx_sub(fuel, int64_t{1})
    );
  } else {
    return AlMap{};
  }
}

/// Appends `(p . q)` for every incoming argument `j` of `es` that names a candidate `q`.
[[nodiscard]] AlVal xa_air_sroa_gc_pairs_es(auto es, auto j, auto p, auto cand, auto acc) {
  if (al_is_null(es)) {
    return acc;
  } else {
    const auto q = xa_air_sroa_vname(al_nth(j, al_tail(al_head(es))));
    return xa_air_sroa_gc_pairs_es(
      al_tail(es),
      j,
      p,
      cand,
      al_if(((!al_is_null(q)) && al_has(cand, q)), [&]() { return al_cons(al_cons(p, q), acc); }, [&]() { return acc; })
    );
  }
}

/// Parameter flow pairs `(p . q)`: candidate `q` passed into candidate `p`.
[[nodiscard]] AlVal xa_air_sroa_gc_pairs(auto names, auto inc, auto cand, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto pj = al_get(cand, al_head(names));
    return xa_air_sroa_gc_pairs(
      al_tail(names),
      inc,
      cand,
      [&]() -> AlVal {
        if (al_is_null(pj)) {
          return acc;
        } else {
          return xa_air_sroa_gc_pairs_es(
            al_get(inc, al_head(pj)),
            al_tail(pj),
            al_head(names),
            cand,
            acc
          );
        }
      }()
    );
  }
}

/// Initial component labels: the k-th name gets label k.
[[nodiscard]] AlVal xa_air_sroa_lab_init(auto names, int64_t k, auto lab) {
  if (al_is_null(names)) {
    return lab;
  } else {
    return xa_air_sroa_lab_init(
      al_tail(names),
      al_fx_add(k, int64_t{1}),
      al_put(lab, al_head(names), k)
    );
  }
}

/// One label sweep: both ends of each pair take the smaller label. Returns (lab . changed).
[[nodiscard]] AlVal xa_air_sroa_lab_sweep(auto pairs, auto lab, auto chg) {
  if (al_is_null(pairs)) {
    return al_cons(lab, chg);
  } else {
    const auto p = al_head(al_head(pairs));
    const auto q = al_tail(al_head(pairs));
    const auto a = al_get(lab, p);
    const auto b = al_get(lab, q);
    if (a == b) {
      return xa_air_sroa_lab_sweep(al_tail(pairs), lab, chg);
    } else if (a < b) {
      return xa_air_sroa_lab_sweep(al_tail(pairs), al_put(lab, q, a), true);
    } else {
      return xa_air_sroa_lab_sweep(al_tail(pairs), al_put(lab, p, b), true);
    }
  }
}

/// Connected-component labels of the flow pairs (bounded sweeps; an unconverged split only forms smaller groups).
[[nodiscard]] AlVal xa_air_sroa_lab_fix(auto pairs, auto lab, int64_t fuel) {
  const auto r = xa_air_sroa_lab_sweep(pairs, lab, nullptr);
  if (al_truthy(al_tail(r)) && (fuel > int64_t{0})) {
    return xa_air_sroa_lab_fix(pairs, al_head(r), al_fx_sub(fuel, int64_t{1}));
  } else {
    return al_head(r);
  }
}

/// Surviving candidates grouped by label: label -> list of names.
[[nodiscard]] AlVal xa_air_sroa_lab_groups(auto names, auto lab, auto cand, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else if (!(al_has(cand, al_head(names)))) {
    return xa_air_sroa_lab_groups(al_tail(names), lab, cand, acc);
  } else {
    const auto l = al_get(lab, al_head(names));
    return xa_air_sroa_lab_groups(
      al_tail(names),
      lab,
      cand,
      al_put(acc, l, al_cons(al_head(names), al_get(acc, l)))
    );
  }
}

/// Feeding roots of argument `j` of the edges `es` (a set) and whether an entry value feeds it. Returns (fs . ext).
[[nodiscard]] AlVal xa_air_sroa_gf_es(auto es, auto j, auto alias, auto roots, auto cand, auto fs, auto ext) {
  if (al_is_null(es)) {
    return al_cons(fs, ext);
  } else {
    const auto op = al_nth(j, al_tail(al_head(es)));
    const auto cl = xa_air_sroa_arg_class(op, al_head(al_head(es)), alias, roots, cand, true);
    return xa_air_sroa_gf_es(
      al_tail(es),
      j,
      alias,
      roots,
      cand,
      al_if(al_eq(cl, al_sym("root")), [&]() { return al_put(fs, al_get(alias, xa_air_sroa_vname(op)), true); }, [&]() { return fs; }),
      al_or(ext, [&]() -> AlVal { return al_eq(cl, al_sym("ext")); })
    );
  }
}

/// Feeding roots and entry-value flag of the parameters `ps` of one group. Returns (fs . ext).
[[nodiscard]] AlVal xa_air_sroa_gf(auto ps, auto inc, auto alias, auto roots, auto cand, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    const auto pj = al_get(cand, al_head(ps));
    return xa_air_sroa_gf(
      al_tail(ps),
      inc,
      alias,
      roots,
      cand,
      xa_air_sroa_gf_es(
        al_get(inc, al_head(pj)),
        al_tail(pj),
        alias,
        roots,
        cand,
        al_head(acc),
        al_tail(acc)
      )
    );
  }
}

/// True when every slot of `keys` has the same type in slot maps `a` and `b`.
[[nodiscard]] AlVal xa_air_sroa_slots_match(auto keys, auto a, auto b) {
  if (al_is_null(keys)) {
    return true;
  } else if (!(al_has(b, al_head(keys)) &&
    al_equal(al_head(al_get(a, al_head(keys))), al_head(al_get(b, al_head(keys)))))) {
    return nullptr;
  } else {
    return xa_air_sroa_slots_match(al_tail(keys), a, b);
  }
}

/// True when every feeding root of `fs` has the kind, pointer tag, header and slot layout of `r0`.
[[nodiscard]] AlVal xa_air_sroa_shapes_ok(auto fs, auto roots, auto r0) {
  if (al_is_null(fs)) {
    return true;
  } else {
    const auto r = al_get(roots, al_head(fs));
    return al_and(
      al_equal(xa_air_sroa_r_kind(r), xa_air_sroa_r_kind(r0)),
      [&]() -> AlVal {
        return al_and(
          al_equal(xa_air_sroa_r_tag(r), xa_air_sroa_r_tag(r0)),
          [&]() -> AlVal {
            return al_and(
              al_equal(xa_air_sroa_r_hdr(r), xa_air_sroa_r_hdr(r0)),
              [&]() -> AlVal {
                return al_and(
                  (al_len(xa_air_sroa_r_slots(r)) == al_len(xa_air_sroa_r_slots(r0))),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_sroa_slots_match(
                        al_map_keys(xa_air_sroa_r_slots(r0)),
                        xa_air_sroa_r_slots(r0),
                        xa_air_sroa_r_slots(r)
                      ),
                      [&]() -> AlVal {
                        return xa_air_sroa_shapes_ok(al_tail(fs), roots, r0);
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

/// Constant of slot `k` agreed on by every feeding root of `fs`, or nil.
[[nodiscard]] AlVal xa_air_sroa_slot_const(auto fs, auto roots, auto k, auto cvm, auto c) {
  if (al_is_null(fs)) {
    return c;
  } else {
    const auto x = xa_air_sroa_op_const(
      al_tail(al_get(xa_air_sroa_r_slots(al_get(roots, al_head(fs))), k)),
      cvm
    );
    if (al_is_null(x) || ((!al_is_null(c)) && (!(al_equal(x, c))))) {
      return nullptr;
    } else {
      return xa_air_sroa_slot_const(al_tail(fs), roots, k, cvm, x);
    }
  }
}

/// Splits the slots of the group shape into `(consts . fields)`: consts maps a slot to `(type . immediate)`, fields lists
/// the varying `(slot . type)` in slot order.
[[nodiscard]] AlVal xa_air_sroa_slot_split(auto keys, auto r0, auto fs, auto roots, auto cvm, auto consts, auto fields) {
  if (al_is_null(keys)) {
    return al_cons(consts, al_reverse(fields));
  } else {
    const auto k = al_head(keys);
    const auto ty = al_head(al_get(xa_air_sroa_r_slots(r0), k));
    const auto c = xa_air_sroa_slot_const(fs, roots, k, cvm, nullptr);
    if (al_is_null(c)) {
      return xa_air_sroa_slot_split(
        al_tail(keys),
        r0,
        fs,
        roots,
        cvm,
        consts,
        al_cons(al_cons(k, ty), fields)
      );
    } else {
      return xa_air_sroa_slot_split(
        al_tail(keys),
        r0,
        fs,
        roots,
        cvm,
        al_put(consts, k, al_cons(ty, c)),
        fields
      );
    }
  }
}

/// True when block `bname` lies on a CFG cycle (it is reachable from one of its successors).
[[nodiscard]] AlVal xa_air_sroa_on_cycle_p(auto bname, auto blocks, auto blkidx) {
  const auto bi = al_get(blkidx, bname);
  return ((!al_is_null(bi)) &&
    al_has(xa_air_sroa_reach(
      xa_air_sroa_succ_names(al_vec_ref(blocks, bi), AlMap{}),
      blocks,
      blkidx,
      AlMap{},
      AlMap{}
    ), bname));
}

/// True when some parameter of `ps` belongs to a block on a CFG cycle (the group is loop-carried).
[[nodiscard]] AlVal xa_air_sroa_loop_grp_p(auto ps, auto cand, auto blocks, auto blkidx) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_truthy(xa_air_sroa_on_cycle_p(al_head(al_get(cand, al_head(ps))), blocks, blkidx))) {
    return true;
  } else {
    return xa_air_sroa_loop_grp_p(al_tail(ps), cand, blocks, blkidx);
  }
}

/// One phi group `(ps fs fields consts r0 ext)` from a component `ps`, or nil without a uniformly shaped feeding root,
/// or with an entry value feeding it unless `ext-ok` and the group is loop-carried (only a loop can version on its
/// shape). A group every edge feeds with fresh roots may be acyclic: an `if` or `match` whose arms each build the record.
[[nodiscard]] AlVal xa_air_sroa_mk_group(auto ps, auto bx, auto inc, auto alias, auto roots, auto cand, auto cvm, auto ext_ok) {
  const auto fe = xa_air_sroa_gf(ps, inc, alias, roots, cand, al_cons(AlMap{}, nullptr));
  const auto fs = al_map_keys(al_head(fe));
  const auto r0 = al_if(al_list_empty(fs), [&]() { return nullptr; }, [&]() { return al_get(roots, al_head(fs)); });
  if (al_is_null(r0) ||
    (al_truthy(al_tail(fe)) && (!al_truthy(ext_ok))) ||
    (!(al_truthy(xa_air_sroa_shapes_ok(fs, roots, r0)))) ||
    (al_truthy(al_tail(fe)) &&
      (!(al_truthy(xa_air_sroa_loop_grp_p(ps, cand, al_head(bx), al_tail(bx))))))) {
    return nullptr;
  } else {
    const auto sp = [&]() -> AlVal {
      if (al_equal(xa_air_sroa_r_kind(r0), "pair")) {
        return al_cons(AlMap{}, al_list(al_cons(int64_t{-1}, "val"), al_cons(int64_t{-2}, "val")));
      } else {
        return xa_air_sroa_slot_split(
          al_map_keys(xa_air_sroa_r_slots(r0)),
          r0,
          fs,
          roots,
          cvm,
          AlMap{},
          nullptr
        );
      }
    }();
    if (xa_list_len(al_tail(sp)) > int64_t{16}) {
      return nullptr;
    } else {
      return al_list(ps, fs, al_tail(sp), al_head(sp), r0, al_tail(fe));
    }
  }
}

/// Builds the groups of every component label of `labs`.
[[nodiscard]] AlVal xa_air_sroa_mk_groups(auto labs, auto gm, auto bx, auto inc, auto alias, auto roots, auto cand, auto cvm, auto ext_ok, auto acc) {
  if (al_is_null(labs)) {
    return acc;
  } else {
    const auto g = xa_air_sroa_mk_group(
      al_get(gm, al_head(labs)),
      bx,
      inc,
      alias,
      roots,
      cand,
      cvm,
      ext_ok
    );
    return xa_air_sroa_mk_groups(
      al_tail(labs),
      gm,
      bx,
      inc,
      alias,
      roots,
      cand,
      cvm,
      ext_ok,
      al_if(al_is_null(g), [&]() { return acc; }, [&]() { return al_cons(g, acc); })
    );
  }
}

/// Phi groups of a function: candidate parameters every incoming edge feeds with a root alias or another candidate
/// (greatest fixed point), split into connected components. Returns `(cand . groups)`.
[[nodiscard]] AlVal xa_air_sroa_groups(auto blocks, auto nb, auto inc, auto badt, auto alias, auto roots, auto cvm, auto ext_ok) {
  const auto cand0 = xa_air_sroa_gc_blocks(blocks, int64_t{0}, nb, inc, badt, alias, AlMap{});
  const auto names = al_map_keys(cand0);
  const auto n = al_fx_add(xa_list_len(names), int64_t{1});
  if (al_list_empty(names)) {
    return al_cons(cand0, nullptr);
  } else {
    const auto cand = xa_air_sroa_gc_fix(names, inc, alias, roots, cand0, ext_ok, n);
    const auto pairs = xa_air_sroa_gc_pairs(names, inc, cand, nullptr);
    const auto lab = xa_air_sroa_lab_fix(pairs, xa_air_sroa_lab_init(names, int64_t{0}, AlMap{}), n);
    const auto gm = xa_air_sroa_lab_groups(names, lab, cand, AlMap{});
    return al_cons(cand, xa_air_sroa_mk_groups(
      al_map_keys(gm),
      gm,
      al_cons(blocks, xa_air_sroa_blkidx(blocks, int64_t{0}, nb, AlMap{})),
      inc,
      alias,
      roots,
      cand,
      cvm,
      ext_ok,
      nullptr
    ));
  }
}

/// Field specs `((slot type name) ...)` of group parameter `p` with fresh names. Returns (specs . taken).
[[nodiscard]] AlVal xa_air_sroa_fnames(auto fields, auto p, auto vt, auto taken, int64_t k, auto acc) {
  if (al_is_null(fields)) {
    return al_cons(al_reverse(acc), taken);
  } else {
    const auto nm = xa_air_opt_licm_fresh(p, "_sr", k, vt, taken);
    return xa_air_sroa_fnames(
      al_tail(fields),
      p,
      vt,
      al_put(taken, nm, true),
      al_fx_add(k, int64_t{1}),
      al_cons(al_list(al_head(al_head(fields)), al_tail(al_head(fields)), nm), acc)
    );
  }
}

/// Slot map of a group parameter's root record: the constants plus one field variable per spec.
[[nodiscard]] AlVal xa_air_sroa_spec_slots(auto specs, auto slots) {
  if (al_is_null(specs)) {
    return slots;
  } else {
    return xa_air_sroa_spec_slots(
      al_tail(specs),
      al_put(slots, al_nth(int64_t{0}, al_head(specs)), al_cons(al_nth(int64_t{1}, al_head(specs)), al_list(al_sym("var"), al_nth(int64_t{2}, al_head(specs)))))
    );
  }
}

/// Root record of a group parameter: the group shape read through its field variables (no defining instruction).
[[nodiscard]] AlVal xa_air_sroa_pseudo_root(auto r0, auto consts, auto specs) {
  if (al_equal(xa_air_sroa_r_kind(r0), "pair")) {
    return xa_air_sroa_mk_root(
      "pair",
      int64_t{1},
      nullptr,
      AlMap{},
      al_list(
        al_list(al_sym("var"), al_nth(int64_t{2}, al_nth(int64_t{0}, specs))),
        al_list(al_sym("var"), al_nth(int64_t{2}, al_nth(int64_t{1}, specs)))
      ),
      nullptr,
      nullptr,
      nullptr
    );
  } else {
    return xa_air_sroa_mk_root(
      xa_air_sroa_r_kind(r0),
      xa_air_sroa_r_tag(r0),
      xa_air_sroa_r_hdr(r0),
      xa_air_sroa_spec_slots(specs, consts),
      nullptr,
      nullptr,
      nullptr,
      nullptr
    );
  }
}

/// Adds the parameters of group `g` (number `gid`) to the extension `(roots names gmap gfeed gmem psplit taken)`.
[[nodiscard]] AlVal xa_air_sroa_gx_params(auto ps, auto g, auto gid, auto cand, auto vt, auto gx) {
  if (al_is_null(ps)) {
    return gx;
  } else {
    const auto p = al_head(ps);
    const auto fr = xa_air_sroa_fnames(
      al_nth(int64_t{2}, g),
      p,
      vt,
      al_nth(int64_t{6}, gx),
      int64_t{0},
      nullptr
    );
    const auto pj = al_get(cand, p);
    return xa_air_sroa_gx_params(
      al_tail(ps),
      g,
      gid,
      cand,
      vt,
      al_list(
        al_put(al_nth(int64_t{0}, gx), p, xa_air_sroa_pseudo_root(al_nth(int64_t{4}, g), al_nth(int64_t{3}, g), al_head(fr))),
        al_cons(p, al_nth(int64_t{1}, gx)),
        al_put(al_nth(int64_t{2}, gx), p, gid),
        al_nth(int64_t{3}, gx),
        al_nth(int64_t{4}, gx),
        al_cons(al_list(p, al_head(pj), al_tail(pj), al_head(fr)), al_nth(int64_t{5}, gx)),
        al_tail(fr)
      )
    );
  }
}

/// Records group `gid` as a group of each feeding root of `fs`.
[[nodiscard]] AlVal xa_air_sroa_gx_feed(auto fs, auto gid, auto gfeed) {
  if (al_is_null(fs)) {
    return gfeed;
  } else {
    return xa_air_sroa_gx_feed(
      al_tail(fs),
      gid,
      al_put(gfeed, al_head(fs), al_cons(gid, al_get(gfeed, al_head(fs))))
    );
  }
}

/// Adds every group of `gs` to the extension.
[[nodiscard]] AlVal xa_air_sroa_gx_loop(auto gs, int64_t gid, auto cand, auto vt, auto gx) {
  if (al_is_null(gs)) {
    return gx;
  } else {
    const auto g = al_head(gs);
    const auto gx1 = xa_air_sroa_gx_params(al_nth(int64_t{0}, g), g, gid, cand, vt, gx);
    return xa_air_sroa_gx_loop(
      al_tail(gs),
      al_fx_add(gid, int64_t{1}),
      cand,
      vt,
      al_list(
        al_nth(int64_t{0}, gx1),
        al_nth(int64_t{1}, gx1),
        al_nth(int64_t{2}, gx1),
        xa_air_sroa_gx_feed(al_nth(int64_t{1}, g), gid, al_nth(int64_t{3}, gx1)),
        al_put(al_nth(int64_t{4}, gx1), gid, al_cons(al_nth(int64_t{0}, g), al_nth(int64_t{1}, g))),
        al_nth(int64_t{5}, gx1),
        al_nth(int64_t{6}, gx1)
      )
    );
  }
}

/// Phi-group extension of the discovered roots: `(roots names gmap gfeed gmem psplit taken)`, where group parameters
/// become roots of their own read through fresh field variables.
[[nodiscard]] AlVal xa_air_sroa_gx(auto blocks, auto nb, auto cfg, auto alias, auto disc) {
  const auto gr = xa_air_sroa_groups(
    blocks,
    nb,
    xa_air_sroa_inc_src(blocks, int64_t{0}, nb, AlMap{}),
    al_tail(cfg),
    alias,
    al_nth(int64_t{0}, disc),
    xa_air_sroa_cv_scan(blocks, int64_t{0}, nb, AlMap{}),
    nullptr
  );
  const auto gx0 = al_list(
    al_nth(int64_t{0}, disc),
    al_nth(int64_t{1}, disc),
    AlMap{},
    AlMap{},
    AlMap{},
    nullptr,
    AlMap{}
  );
  if (al_is_null(al_tail(gr))) {
    return gx0;
  } else {
    return xa_air_sroa_gx_loop(
      al_tail(gr),
      int64_t{0},
      al_head(gr),
      xa_air_sroa_defnames(blocks, int64_t{0}, nb, AlMap{}),
      gx0
    );
  }
}

/// Gives a function whose entry block is a loop header a fresh parameter-passing entry block (`fn` when it is not).
[[nodiscard]] AlVal xa_air_sroa_entry_split(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto inc = al_head(xa_air_sroa_cfg_loop(blocks, int64_t{0}, nb, AlMap{}, AlMap{}));
  if (!(al_has(inc, xa_air_blk_name(al_at_c<0>(blocks))))) {
    return fn;
  } else {
    return xa_air_opt_rebuild_fn(
      fn,
      xa_air_list_to_vec(
        xa_air_opt_licm_entry_pre(
          xa_air_opt_licm_vec_to_list(blocks, al_fx_sub(nb, int64_t{1}), nullptr),
          nullptr,
          xa_air_sroa_blkidx(blocks, int64_t{0}, nb, AlMap{}),
          xa_air_sroa_defnames(blocks, int64_t{0}, nb, AlMap{})
        )
      )
    );
  }
}

/// Versioned group parameters of the groups `gs` fed by an entry value: block name -> (index -> group).
[[nodiscard]] AlVal xa_air_sroa_vp_map(auto gs, auto cand, auto vp) {
  if (al_is_null(gs)) {
    return vp;
  } else {
    return xa_air_sroa_vp_map(
      al_tail(gs),
      cand,
      al_if(al_truthy(al_nth(int64_t{5}, al_head(gs))), [&]() { return xa_air_sroa_vp_params(al_nth(int64_t{0}, al_head(gs)), al_head(gs), cand, vp); }, [&]() { return vp; })
    );
  }
}

/// Adds each parameter of group `g` to the versioning map.
[[nodiscard]] AlVal xa_air_sroa_vp_params(auto ps, auto g, auto cand, auto vp) {
  if (al_is_null(ps)) {
    return vp;
  } else {
    const auto pj = al_get(cand, al_head(ps));
    const auto m = al_get(vp, al_head(pj));
    return xa_air_sroa_vp_params(
      al_tail(ps),
      g,
      cand,
      al_put(vp, al_head(pj), al_put(al_if(al_is_null(m), [&]() { return AlMap{}; }, [&]() { return m; }), al_tail(pj), g))
    );
  }
}

/// Versioning plan `(vp alias roots tails)` of a function, or nil when no group needs a guard or the function has
/// handlers or instruction-level block targets. Unknown values may enter from the entry block or from the
/// tail of an earlier version guard (`tails`: block index -> failure edge).
[[nodiscard]] AlVal xa_air_sroa_vplan(auto fn, auto tails_ok) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto disc = xa_air_sroa_discover(blocks, nb);
  const auto cfg = xa_air_sroa_cfg_loop(blocks, int64_t{0}, nb, AlMap{}, AlMap{});
  if (al_is_null(al_nth(int64_t{1}, disc)) || (!(al_len(al_tail(cfg)) == int64_t{1}))) {
    return nullptr;
  } else {
    const auto af = xa_air_sroa_alias_fix(
      blocks,
      al_head(cfg),
      al_tail(cfg),
      al_nth(int64_t{2}, disc),
      xa_air_sroa_seed_alias(al_nth(int64_t{1}, disc), AlMap{}),
      AlMap{},
      int64_t{8}
    );
    const auto inc = xa_air_sroa_inc_src(blocks, int64_t{0}, nb, AlMap{});
    const auto tails = al_if(al_truthy(tails_ok), [&]() { return xa_air_sroa_vg_tails(blocks, int64_t{1}, nb, inc, AlMap{}); }, [&]() { return AlMap{}; });
    const auto gr = xa_air_sroa_groups(
      blocks,
      nb,
      inc,
      al_tail(cfg),
      al_head(af),
      al_nth(int64_t{0}, disc),
      xa_air_sroa_cv_scan(blocks, int64_t{0}, nb, AlMap{}),
      al_put(tails, int64_t{0}, true)
    );
    const auto vp = xa_air_sroa_vp_map(al_tail(gr), al_head(gr), AlMap{});
    if (al_len(vp) == int64_t{0}) {
      return nullptr;
    } else {
      return al_list(vp, al_head(af), al_nth(int64_t{0}, disc), tails);
    }
  }
}

/// True when every instruction of `insts` is a side-effect-free guard or copy operation of a version guard chain.
[[nodiscard]] AlVal xa_air_sroa_vg_pure_p(auto insts, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto op = al_str(xa_air_inst_op(al_vec_ref(insts, i)));
    return al_and(
      (al_equal(op, "l.load") ||
        al_equal(op, "h.refine") ||
        al_equal(op, "h.is") ||
        al_equal(op, "h.const") ||
        al_equal(op, "h.car") ||
        al_equal(op, "h.cdr") ||
        al_equal(op, "l.eq") ||
        al_equal(op, "h.eq") ||
        al_equal(op, "l.alloc") ||
        al_equal(op, "l.store") ||
        al_equal(op, "l.tag") ||
        al_equal(op, "h.cons") ||
        al_equal(op, "h.vec.new") ||
        al_equal(op, "l.add")),
      [&]() -> AlVal {
        return xa_air_sroa_vg_pure_p(insts, al_fx_add(i, int64_t{1}), n);
      }
    );
  }
}

/// Failure edge of a version guard tail: block `b` named `sroa_vg*` ending in a jump, with one predecessor ending in a
/// guard `br` to it, both holding only guard and copy instructions. Returns the failure edge or nil.
[[nodiscard]] AlVal xa_air_sroa_vg_tail(auto blocks, auto b, auto inc) {
  const auto blk = al_vec_ref(blocks, b);
  const auto bn = xa_air_blk_name(blk);
  const auto es = al_get(inc, bn);
  const auto pb = al_if((al_is_pair(es) && al_is_null(al_tail(es))), [&]() { return al_vec_ref(blocks, al_head(al_head(es))); }, [&]() { return nullptr; });
  const auto pt = al_if(al_is_null(pb), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(pb); });
  const auto pa = al_if(al_is_null(pt), [&]() { return nullptr; }, [&]() { return xa_air_term_args(pt); });
  if ((al_len(bn) > int64_t{7}) &&
    al_equal(al_sub(bn, int64_t{0}, int64_t{7}), "sroa_vg") &&
    al_equal(al_str(xa_air_term_op(xa_air_blk_term(blk))), "jump") &&
    (!al_is_null(pt)) &&
    al_equal(al_str(xa_air_term_op(pt)), "br") &&
    (xa_list_len(pa) == int64_t{3}) &&
    al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, pa)), bn) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, pa)), al_sym("blk-ref")) &&
    (!(al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, pa)), bn))) &&
    al_truthy(xa_air_sroa_vg_pure_p(xa_air_blk_insts(blk), int64_t{0}, al_len(xa_air_blk_insts(blk)))) &&
    al_truthy(xa_air_sroa_vg_pure_p(xa_air_blk_insts(pb), int64_t{0}, al_len(xa_air_blk_insts(pb))))) {
    return al_nth(int64_t{2}, pa);
  } else {
    return nullptr;
  }
}

/// Version guard tails of blocks `b`..: block index -> failure edge.
[[nodiscard]] AlVal xa_air_sroa_vg_tails(auto blocks, auto b, auto nb, auto inc, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto f = xa_air_sroa_vg_tail(blocks, b, inc);
    return xa_air_sroa_vg_tails(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      inc,
      al_if(al_is_null(f), [&]() { return acc; }, [&]() { return al_put(acc, b, f); })
    );
  }
}

/// Second chance for a function the plain round left unchanged: versions its loops whose phi groups an unknown entry
/// value also feeds, kept only when SROA then replaces every guard-built copy.
[[nodiscard]] AlVal xa_air_sroa_version_try(auto fn, auto tails_ok) {
  const auto d = xa_air_sroa_discover(xa_air_fn_blocks(fn), al_len(xa_air_fn_blocks(fn)));
  if (al_is_null(al_nth(int64_t{1}, d))) {
    return fn;
  } else {
    const auto fn1 = xa_air_sroa_entry_split(fn);
    const auto vx = xa_air_sroa_vplan(fn1, tails_ok);
    if (al_is_null(vx)) {
      return fn;
    } else {
      const auto b1 = xa_air_fn_blocks(fn1);
      const auto full = xa_air_sroa_ve_any_p(xa_air_term_args(xa_air_blk_term(al_at_c<0>(b1))), vx);
      const auto vr = [&]() -> AlVal {
        if (!al_truthy(full)) {
          return xa_air_sroa_chain_extend(fn1, vx);
        } else if (xa_air_sroa_n_insts(b1, int64_t{0}, al_len(b1), int64_t{0}) <= int64_t{400}) {
          return xa_air_sroa_version(fn1, vx);
        } else {
          return nullptr;
        }
      }();
      const auto r = al_if(al_is_null(vr), [&]() { return fn; }, [&]() { return xa_air_sroa_round_core(al_head(vr)); });
      const auto bs = xa_air_fn_blocks(r);
      if ((!al_is_null(vr)) &&
        (!(al_eq(r, al_head(vr)))) &&
        (!(al_truthy(xa_air_sroa_any_in_p(
          al_tail(vr),
          xa_air_sroa_defnames(bs, int64_t{0}, al_len(bs), AlMap{})
        ))))) {
        return r;
      } else {
        return fn;
      }
    }
  }
}

/// Names an instruction list defines, pushed onto `acc`.
[[nodiscard]] AlVal xa_air_sroa_insts_defs(auto insts, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_sroa_insts_defs(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_sroa_dst_names(xa_air_inst_dsts(al_vec_ref(insts, i)), acc)
    );
  }
}

/// Destination (or parameter) names of `ds`, pushed onto `acc`.
[[nodiscard]] AlVal xa_air_sroa_dst_names(auto ds, auto acc) {
  if (al_is_null(ds)) {
    return acc;
  } else {
    return xa_air_sroa_dst_names(al_tail(ds), al_cons(al_nth(int64_t{0}, al_head(ds)), acc));
  }
}

/// Renaming map entries `name -> (var fresh)` for the names `ns`. Returns (vm . taken).
[[nodiscard]] AlVal xa_air_sroa_cl_names(auto ns, auto vt, auto vm, auto taken) {
  if (al_is_null(ns)) {
    return al_cons(vm, taken);
  } else {
    const auto nn = xa_air_opt_licm_fresh(al_head(ns), "_ov", int64_t{0}, vt, taken);
    return xa_air_sroa_cl_names(
      al_tail(ns),
      vt,
      al_put(vm, al_head(ns), al_list(al_sym("var"), nn)),
      al_put(taken, nn, true)
    );
  }
}

/// Clone maps of blocks `b`.. (block and SSA names to fresh `_ov` names). Returns (vm bm bi taken).
[[nodiscard]] AlVal xa_air_sroa_cl_maps(auto blocks, auto b, auto nb, auto vt, auto bi, auto vm, auto bm, auto taken) {
  if (b >= nb) {
    return al_list(vm, bm, bi, taken);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto bn = xa_air_opt_licm_fresh_blk(al_cat(xa_air_blk_name(blk), "_ov"), int64_t{0}, bi);
    const auto r = xa_air_sroa_cl_names(
      xa_air_sroa_insts_defs(
        insts,
        int64_t{0},
        al_len(insts),
        xa_air_sroa_dst_names(xa_air_blk_params(blk), nullptr)
      ),
      vt,
      vm,
      taken
    );
    return xa_air_sroa_cl_maps(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      vt,
      al_put(bi, bn, true),
      al_head(r),
      al_put(bm, xa_air_blk_name(blk), bn),
      al_tail(r)
    );
  }
}

/// Variable operands renamed through `vm`.
[[nodiscard]] AlVal xa_air_sroa_cl_vars(auto ops, auto vm, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto r = al_if(al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("var")), [&]() { return al_get(vm, al_nth(int64_t{1}, al_head(ops))); }, [&]() { return nullptr; });
    return xa_air_sroa_cl_vars(
      al_tail(ops),
      vm,
      al_cons(al_if(al_is_null(r), [&]() { return al_head(ops); }, [&]() { return r; }), acc)
    );
  }
}

/// Block reference retargeted through `bm` with renamed arguments.
[[nodiscard]] AlVal xa_air_sroa_cl_ref(auto op, auto vm, auto bm) {
  const auto n = al_get(bm, al_nth(int64_t{1}, op));
  return al_list(
    al_sym("blk-ref"),
    al_if(al_is_null(n), [&]() { return al_nth(int64_t{1}, op); }, [&]() { return n; }),
    xa_air_sroa_cl_vars(al_nth(int64_t{2}, op), vm, nullptr)
  );
}

/// Operands renamed through the clone maps (block references and switch arms included).
[[nodiscard]] AlVal xa_air_sroa_cl_ops(auto ops, auto vm, auto bm, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto op = al_head(ops);
    const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
    return xa_air_sroa_cl_ops(
      al_tail(ops),
      vm,
      bm,
      al_cons([&]() -> AlVal {
        if (al_eq(tag, al_sym("var"))) {
          return al_head(xa_air_sroa_cl_vars(al_list(op), vm, nullptr));
        } else if (al_eq(tag, al_sym("blk-ref"))) {
          return xa_air_sroa_cl_ref(op, vm, bm);
        } else if (al_eq(tag, al_sym("sw-arm")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, op)), al_sym("blk-ref"))) {
          return al_list(
            al_sym("sw-arm"),
            al_nth(int64_t{1}, op),
            xa_air_sroa_cl_ref(al_nth(int64_t{2}, op), vm, bm)
          );
        } else {
          return op;
        }
      }(), acc)
    );
  }
}

/// Renamed destinations or parameters: the name from `vm`, the type and the facts (`len-of` renamed) kept.
[[nodiscard]] AlVal xa_air_sroa_cl_dsts(auto ds, auto vm, auto acc) {
  if (al_is_null(ds)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(ds);
    const auto nn = al_nth(int64_t{1}, al_get(vm, al_nth(int64_t{0}, d)));
    const auto rest = [&]() -> AlVal {
      if (al_is_pair(al_tail(d)) && al_is_pair(al_tail(al_tail(d)))) {
        return al_list(
          al_nth(int64_t{1}, d),
          xa_air_sroa_facts(al_nth(int64_t{2}, d), vm, AlMap{}, nullptr)
        );
      } else {
        return al_tail(d);
      }
    }();
    return xa_air_sroa_cl_dsts(al_tail(ds), vm, al_cons(al_cons(nn, rest), acc));
  }
}

/// Renamed copy of an instruction vector.
[[nodiscard]] AlVal xa_air_sroa_cl_insts(auto insts, auto i, auto n, auto vm, auto bm, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(insts, i);
    return xa_air_sroa_cl_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      vm,
      bm,
      al_cons(xa_air_mk_inst(
        xa_air_sroa_cl_dsts(xa_air_inst_dsts(ins), vm, nullptr),
        xa_air_inst_op(ins),
        xa_air_sroa_cl_ops(xa_air_inst_args(ins), vm, bm, nullptr),
        xa_air_sroa_facts(xa_air_inst_facts(ins), vm, AlMap{}, nullptr),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      ), acc)
    );
  }
}

/// Renamed copies of blocks `b`.. (the original loop version a failed entry guard runs).
[[nodiscard]] AlVal xa_air_sroa_cl_blocks(auto blocks, auto b, auto nb, auto vm, auto bm, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    const auto insts = xa_air_blk_insts(blk);
    return xa_air_sroa_cl_blocks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      vm,
      bm,
      al_cons(xa_air_mk_blk(
        int64_t{-1},
        al_get(bm, xa_air_blk_name(blk)),
        xa_air_sroa_cl_dsts(xa_air_blk_params(blk), vm, nullptr),
        xa_air_sroa_cl_insts(insts, int64_t{0}, al_len(insts), vm, bm, nullptr),
        xa_air_mk_term(
          xa_air_term_op(term),
          xa_air_sroa_cl_ops(xa_air_term_args(term), vm, bm, nullptr),
          xa_air_term_src(term),
          xa_air_term_attrs(term)
        ),
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Guard builder state `(vt taken bi cnt blocks records cur-name cur-insts)`: fresh SSA name `<base><n>`.
[[nodiscard]] AlVal xa_air_sroa_vg_fresh(auto base, auto st) {
  const auto nm = xa_air_opt_licm_fresh(
    base,
    "",
    al_nth(int64_t{3}, st),
    al_nth(int64_t{0}, st),
    al_nth(int64_t{1}, st)
  );
  return al_cons(nm, al_list(
    al_nth(int64_t{0}, st),
    al_put(al_nth(int64_t{1}, st), nm, true),
    al_nth(int64_t{2}, st),
    al_fx_add(al_nth(int64_t{3}, st), int64_t{1}),
    al_nth(int64_t{4}, st),
    al_nth(int64_t{5}, st),
    al_nth(int64_t{6}, st),
    al_nth(int64_t{7}, st)
  ));
}

/// Fresh guard block name; returns (name . st).
[[nodiscard]] AlVal xa_air_sroa_vg_fresh_blk(auto st) {
  const auto nm = xa_air_opt_licm_fresh_blk("sroa_vg", al_nth(int64_t{3}, st), al_nth(int64_t{2}, st));
  return al_cons(nm, al_list(
    al_nth(int64_t{0}, st),
    al_nth(int64_t{1}, st),
    al_put(al_nth(int64_t{2}, st), nm, true),
    al_fx_add(al_nth(int64_t{3}, st), int64_t{1}),
    al_nth(int64_t{4}, st),
    al_nth(int64_t{5}, st),
    al_nth(int64_t{6}, st),
    al_nth(int64_t{7}, st)
  ));
}

/// Appends an instruction to the current guard block.
[[nodiscard]] AlVal xa_air_sroa_vg_emit(auto ins, auto st) {
  return al_list(
    al_nth(int64_t{0}, st),
    al_nth(int64_t{1}, st),
    al_nth(int64_t{2}, st),
    al_nth(int64_t{3}, st),
    al_nth(int64_t{4}, st),
    al_nth(int64_t{5}, st),
    al_nth(int64_t{6}, st),
    al_cons(ins, al_nth(int64_t{7}, st))
  );
}

/// Emits `(= (<fresh> ty) (op args...))`; returns (var . st).
[[nodiscard]] AlVal xa_air_sroa_vg_def(auto base, auto ty, auto op, auto args, auto st) {
  const auto nr = xa_air_sroa_vg_fresh(base, st);
  return al_cons(al_list(al_sym("var"), al_head(nr)), xa_air_sroa_vg_emit(
    xa_air_mk_inst(al_list(al_list(al_head(nr), ty)), op, args, nullptr, nullptr, nullptr),
    al_tail(nr)
  ));
}

/// Ends the current guard block with `term` and opens block `next` (nil for none).
[[nodiscard]] AlVal xa_air_sroa_vg_close(auto term, auto next, auto st) {
  const auto blk = xa_air_mk_blk(
    int64_t{-1},
    al_nth(int64_t{6}, st),
    nullptr,
    xa_air_list_to_vec(al_reverse(al_nth(int64_t{7}, st))),
    term,
    nullptr
  );
  return al_list(
    al_nth(int64_t{0}, st),
    al_nth(int64_t{1}, st),
    al_nth(int64_t{2}, st),
    al_nth(int64_t{3}, st),
    al_cons(blk, al_nth(int64_t{4}, st)),
    al_nth(int64_t{5}, st),
    next,
    nullptr
  );
}

/// Ends the current guard block with `br cnd next fail` and continues in a fresh block `next`.
[[nodiscard]] AlVal xa_air_sroa_vg_br(auto cnd, auto fail, auto st) {
  const auto nr = xa_air_sroa_vg_fresh_blk(st);
  return xa_air_sroa_vg_close(
    xa_air_mk_term(
      "br",
      al_list(cnd, al_list(al_sym("blk-ref"), al_head(nr), nullptr), fail),
      nullptr,
      nullptr
    ),
    al_head(nr),
    al_tail(nr)
  );
}

/// Emits one equality check per constant slot of `keys` on the refined entry value `ur`, failing to `fail`.
[[nodiscard]] AlVal xa_air_sroa_vg_consts(auto keys, auto consts, auto ur, auto fail, auto st) {
  if (al_is_null(keys)) {
    return st;
  } else {
    const auto c = al_get(consts, al_head(keys));
    const auto ty = al_head(c);
    const auto x = xa_air_sroa_vg_def(
      "sroa_vf",
      ty,
      "l.load",
      al_list(al_list(al_sym("imm-type"), ty), ur, al_list(al_sym("imm-i"), al_head(keys))),
      st
    );
    const auto e = [&]() -> AlVal {
      if (al_equal(ty, "val")) {
        const auto y = xa_air_sroa_vg_def("sroa_vc", "val", "h.const", al_list(al_tail(c)), al_tail(x));
        return xa_air_sroa_vg_def("sroa_vk", "b1", "h.eq", al_list(al_head(x), al_head(y)), al_tail(y));
      } else {
        return xa_air_sroa_vg_def("sroa_vk", "b1", "l.eq", al_list(al_head(x), al_tail(c)), al_tail(x));
      }
    }();
    return xa_air_sroa_vg_consts(
      al_tail(keys),
      consts,
      ur,
      fail,
      xa_air_sroa_vg_br(al_head(e), fail, al_tail(e))
    );
  }
}

/// Loads the varying fields of the refined entry value `ur`. Returns (slot -> (type . var) . st).
[[nodiscard]] AlVal xa_air_sroa_vg_loads(auto fields, auto ur, auto st, auto vals) {
  if (al_is_null(fields)) {
    return al_cons(vals, st);
  } else {
    const auto k = al_head(al_head(fields));
    const auto ty = al_tail(al_head(fields));
    const auto x = xa_air_sroa_vg_def(
      "sroa_vf",
      ty,
      "l.load",
      al_list(al_list(al_sym("imm-type"), ty), ur, al_list(al_sym("imm-i"), k)),
      st
    );
    return xa_air_sroa_vg_loads(
      al_tail(fields),
      ur,
      al_tail(x),
      al_put(vals, k, al_cons(ty, al_head(x)))
    );
  }
}

/// Operand `(type . op)` of slot `k` for the copy: a loaded field, an `h.const` of a `val` constant or the immediate.
[[nodiscard]] AlVal xa_air_sroa_vg_slot_op(auto k, auto vals, auto consts, auto st) {
  const auto v = al_get(vals, k);
  const auto c = al_get(consts, k);
  if (!al_is_null(v)) {
    return al_cons(v, st);
  } else if (al_equal(al_head(c), "val")) {
    const auto r = xa_air_sroa_vg_def("sroa_vc", "val", "h.const", al_list(al_tail(c)), st);
    return al_cons(al_cons("val", al_head(r)), al_tail(r));
  } else {
    return al_cons(c, st);
  }
}

/// Emits the initializing stores of a raw copy `p` for the slots `keys`.
[[nodiscard]] AlVal xa_air_sroa_vg_stores(auto keys, auto p, auto vals, auto consts, auto st) {
  if (al_is_null(keys)) {
    return st;
  } else {
    const auto o = xa_air_sroa_vg_slot_op(al_head(keys), vals, consts, st);
    return xa_air_sroa_vg_stores(
      al_tail(keys),
      p,
      vals,
      consts,
      xa_air_sroa_vg_emit(
        xa_air_mk_inst(
          nullptr,
          "l.store",
          al_list(
            al_list(al_sym("imm-type"), al_head(al_head(o))),
            p,
            al_list(al_sym("imm-i"), al_fx_add(al_head(keys), int64_t{5})),
            al_tail(al_head(o))
          ),
          nullptr,
          nullptr,
          nullptr
        ),
        al_tail(o)
      )
    );
  }
}

/// Emits the elements `k`.. of a boxed vector copy and the `h.vec.new`. Returns (var . st).
[[nodiscard]] AlVal xa_air_sroa_vg_vec(auto n, auto k, auto vals, auto consts, auto st, auto acc) {
  if (k >= n) {
    return xa_air_sroa_vg_def("sroa_vr", "val", "h.vec.new", al_reverse(acc), st);
  } else {
    const auto o = xa_air_sroa_vg_slot_op(
      al_fx_add(int64_t{11}, al_fx_mul(k, int64_t{8})),
      vals,
      consts,
      st
    );
    return xa_air_sroa_vg_vec(
      n,
      al_fx_add(k, int64_t{1}),
      vals,
      consts,
      al_tail(o),
      al_cons(al_tail(al_head(o)), acc)
    );
  }
}

/// Emits a fresh record of group `g`'s shape holding the fields of the refined entry value `ur`. Returns (var . st).
[[nodiscard]] AlVal xa_air_sroa_vg_build(auto ur, auto g, auto st) {
  const auto r0 = al_nth(int64_t{4}, g);
  const auto ld = xa_air_sroa_vg_loads(al_nth(int64_t{2}, g), ur, st, AlMap{});
  if (al_is_null(al_nth(int64_t{5}, r0))) {
    return xa_air_sroa_vg_vec(
      xa_air_sroa_vec_len(r0),
      int64_t{0},
      al_head(ld),
      al_nth(int64_t{3}, g),
      al_tail(ld),
      nullptr
    );
  } else {
    const auto hdr = xa_air_sroa_r_hdr(r0);
    const auto p = xa_air_sroa_vg_def(
      "sroa_vp",
      "ptr",
      "l.alloc",
      al_list(
        al_list(al_sym("imm-i"), al_fx_div(hdr, int64_t{256})),
        al_list(al_sym("imm-i"), hdr)
      ),
      al_tail(ld)
    );
    const auto s1 = xa_air_sroa_vg_stores(
      al_map_keys(xa_air_sroa_r_slots(r0)),
      al_head(p),
      al_head(ld),
      al_nth(int64_t{3}, g),
      al_tail(p)
    );
    return xa_air_sroa_vg_def(
      "sroa_vr",
      "val",
      "l.tag",
      al_list(al_head(p), al_list(al_sym("imm-i"), int64_t{5})),
      s1
    );
  }
}

/// Emits the guard and copy of entry value `u` for group `g`: kind and exact header tests, constant slot checks, field
/// loads and a fresh record of the group shape, any failed test jumping to `fail`. Returns (var . st).
[[nodiscard]] AlVal xa_air_sroa_vg_ext(auto u, auto g, auto fail, auto st) {
  const auto r0 = al_nth(int64_t{4}, g);
  const auto k = xa_air_sroa_r_kind(r0);
  const auto c1 = xa_air_sroa_vg_def(
    "sroa_vk",
    "b1",
    "h.is",
    al_list(al_list(al_sym("imm-kind"), k), u),
    st
  );
  const auto ur = xa_air_sroa_vg_def(
    "sroa_vu",
    "val",
    "h.refine",
    al_list(u, al_list(al_sym("imm-fact"), al_list("kind", k))),
    xa_air_sroa_vg_br(al_head(c1), fail, al_tail(c1))
  );
  if (al_equal(k, "pair")) {
    const auto a = xa_air_sroa_vg_def("sroa_vf", "val", "h.car", al_list(al_head(ur)), al_tail(ur));
    const auto d = xa_air_sroa_vg_def("sroa_vf", "val", "h.cdr", al_list(al_head(ur)), al_tail(a));
    return xa_air_sroa_vg_def(
      "sroa_vr",
      "val",
      "h.cons",
      al_list(al_head(a), al_head(d)),
      al_tail(d)
    );
  } else {
    const auto h = xa_air_sroa_vg_def(
      "sroa_vh",
      "i64",
      "l.load",
      al_list(
        al_list(al_sym("imm-type"), "i64"),
        al_head(ur),
        al_list(al_sym("imm-i"), al_fx_sub(int64_t{0}, xa_air_sroa_r_tag(r0)))
      ),
      al_tail(ur)
    );
    const auto c2 = xa_air_sroa_vg_def(
      "sroa_vk",
      "b1",
      "l.eq",
      al_list(al_head(h), al_list(al_sym("imm-i"), xa_air_sroa_r_hdr(r0))),
      al_tail(h)
    );
    const auto s3 = xa_air_sroa_vg_consts(
      al_map_keys(al_nth(int64_t{3}, g)),
      al_nth(int64_t{3}, g),
      al_head(ur),
      fail,
      xa_air_sroa_vg_br(al_head(c2), fail, al_tail(c2))
    );
    return xa_air_sroa_vg_build(al_head(ur), g, s3);
  }
}

/// Entry-value positions `(j . group)` of one entry edge: versioned parameters fed a variable that aliases no root.
[[nodiscard]] AlVal xa_air_sroa_ve_exts(auto args, int64_t j, auto gm, auto vx, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto g = al_if(al_is_null(gm), [&]() { return nullptr; }, [&]() { return al_get(gm, j); });
    const auto nm = xa_air_sroa_vname(al_head(args));
    const auto ext = ((!al_is_null(g)) &&
      (!al_is_null(nm)) &&
      (!(al_has(al_nth(int64_t{1}, vx), nm) &&
        al_has(al_nth(int64_t{2}, vx), al_get(al_nth(int64_t{1}, vx), nm)))));
    return xa_air_sroa_ve_exts(
      al_tail(args),
      al_fx_add(j, int64_t{1}),
      gm,
      vx,
      al_if(al_truthy(ext), [&]() { return al_cons(al_cons(j, g), acc); }, [&]() { return acc; })
    );
  }
}

/// Guards and copies every entry value of `ex`. Returns (index -> copy var . st), recording the copies in `st`.
[[nodiscard]] AlVal xa_air_sroa_vg_exts(auto ex, auto args, auto fail, auto st, auto subs) {
  if (al_is_null(ex)) {
    return al_cons(subs, st);
  } else {
    const auto j = al_head(al_head(ex));
    const auto r = xa_air_sroa_vg_ext(al_nth(j, args), al_tail(al_head(ex)), fail, st);
    const auto s1 = al_tail(r);
    return xa_air_sroa_vg_exts(
      al_tail(ex),
      args,
      fail,
      al_list(
        al_nth(int64_t{0}, s1),
        al_nth(int64_t{1}, s1),
        al_nth(int64_t{2}, s1),
        al_nth(int64_t{3}, s1),
        al_nth(int64_t{4}, s1),
        al_cons(al_nth(int64_t{1}, al_head(r)), al_nth(int64_t{5}, s1)),
        al_nth(int64_t{6}, s1),
        al_nth(int64_t{7}, s1)
      ),
      al_put(subs, j, al_head(r))
    );
  }
}

/// Edge arguments with the guarded positions replaced by their copies.
[[nodiscard]] AlVal xa_air_sroa_ve_subargs(auto args, int64_t j, auto subs, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto r = al_get(subs, j);
    return xa_air_sroa_ve_subargs(
      al_tail(args),
      al_fx_add(j, int64_t{1}),
      subs,
      al_cons(al_if(al_is_null(r), [&]() { return al_head(args); }, [&]() { return r; }), acc)
    );
  }
}

/// Routes one edge through a guard chain when it feeds an unknown value to a versioned parameter: success copies the
/// value and continues into the loop, failure takes `bm` (a fixed edge, or the clone of the target under the map `bm`).
/// Returns (edge . st).
[[nodiscard]] AlVal xa_air_sroa_ve_edge(auto ref, auto vx, auto bm, auto st) {
  const auto ex = xa_air_sroa_ve_exts(
    al_nth(int64_t{2}, ref),
    int64_t{0},
    al_get(al_nth(int64_t{0}, vx), al_nth(int64_t{1}, ref)),
    vx,
    nullptr
  );
  if (al_is_null(ex)) {
    return al_cons(ref, st);
  } else {
    const auto nr = xa_air_sroa_vg_fresh_blk(st);
    const auto s0 = al_tail(nr);
    const auto s1 = al_list(
      al_nth(int64_t{0}, s0),
      al_nth(int64_t{1}, s0),
      al_nth(int64_t{2}, s0),
      al_nth(int64_t{3}, s0),
      al_nth(int64_t{4}, s0),
      al_nth(int64_t{5}, s0),
      al_head(nr),
      nullptr
    );
    const auto gr = xa_air_sroa_vg_exts(
      ex,
      al_nth(int64_t{2}, ref),
      al_if(al_is_map(bm), [&]() { return al_list(al_sym("blk-ref"), al_get(bm, al_nth(int64_t{1}, ref)), al_nth(int64_t{2}, ref)); }, [&]() { return bm; }),
      s1,
      AlMap{}
    );
    const auto jt = xa_air_mk_term(
      "jump",
      al_list(
        al_list(
          al_sym("blk-ref"),
          al_nth(int64_t{1}, ref),
          xa_air_sroa_ve_subargs(al_nth(int64_t{2}, ref), int64_t{0}, al_head(gr), nullptr)
        )
      ),
      nullptr,
      nullptr
    );
    return al_cons(al_list(al_sym("blk-ref"), al_head(nr), nullptr), xa_air_sroa_vg_close(jt, nullptr, al_tail(gr)));
  }
}

/// Rewrites the entry terminator operands edge by edge. Returns (ops . st).
[[nodiscard]] AlVal xa_air_sroa_ve_ops(auto ops, auto vx, auto bm, auto st, auto acc) {
  if (al_is_null(ops)) {
    return al_cons(al_reverse(acc), st);
  } else {
    const auto op = al_head(ops);
    const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
    if (al_eq(tag, al_sym("blk-ref"))) {
      const auto r = xa_air_sroa_ve_edge(op, vx, bm, st);
      return xa_air_sroa_ve_ops(al_tail(ops), vx, bm, al_tail(r), al_cons(al_head(r), acc));
    } else if (al_eq(tag, al_sym("sw-arm")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, op)), al_sym("blk-ref"))) {
      const auto r = xa_air_sroa_ve_edge(al_nth(int64_t{2}, op), vx, bm, st);
      return xa_air_sroa_ve_ops(
        al_tail(ops),
        vx,
        bm,
        al_tail(r),
        al_cons(al_list(al_sym("sw-arm"), al_nth(int64_t{1}, op), al_head(r)), acc)
      );
    } else {
      return xa_air_sroa_ve_ops(al_tail(ops), vx, bm, st, al_cons(op, acc));
    }
  }
}

/// True when some edge of `ops` feeds an unknown value to a versioned parameter.
[[nodiscard]] AlVal xa_air_sroa_ve_any_p(auto ops, auto vx) {
  if (al_is_null(ops)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("blk-ref")) &&
    al_is_pair(xa_air_sroa_ve_exts(
      al_nth(int64_t{2}, al_head(ops)),
      int64_t{0},
      al_get(al_nth(int64_t{0}, vx), al_nth(int64_t{1}, al_head(ops))),
      vx,
      nullptr
    ))) {
    return true;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("sw-arm"))) {
    return xa_air_sroa_ve_any_p(al_cons(al_nth(int64_t{2}, al_head(ops)), al_tail(ops)), vx);
  } else {
    return xa_air_sroa_ve_any_p(al_tail(ops), vx);
  }
}

/// Extends the guard tails of an already versioned function: each tail edge feeding unknown values (fields an earlier
/// copy loaded) to versioned parameters gets its own guard chain failing to the tail's failure edge. Returns
/// (fn . copy-names).
[[nodiscard]] AlVal xa_air_sroa_chain_extend(auto fn, auto vx) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto st0 = al_list(
    xa_air_sroa_defnames(blocks, int64_t{0}, nb, AlMap{}),
    AlMap{},
    xa_air_sroa_blkidx(blocks, int64_t{0}, nb, AlMap{}),
    int64_t{0},
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto r = xa_air_sroa_ce_blocks(blocks, int64_t{0}, nb, vx, st0, nullptr);
  return al_cons(xa_air_opt_rebuild_fn(
    fn,
    xa_air_list_to_vec(xa_append_fast(al_head(r), al_reverse(al_nth(int64_t{4}, al_tail(r)))))
  ), al_nth(int64_t{5}, al_tail(r)));
}

/// Blocks with every guard tail terminator routed through new guard chains. Returns (blocks . st).
[[nodiscard]] AlVal xa_air_sroa_ce_blocks(auto blocks, auto b, auto nb, auto vx, auto st, auto acc) {
  if (b >= nb) {
    return al_cons(al_reverse(acc), st);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto f = al_get(al_nth(int64_t{3}, vx), b);
    const auto term = xa_air_blk_term(blk);
    const auto er = al_if(al_is_null(f), [&]() { return nullptr; }, [&]() { return xa_air_sroa_ve_ops(xa_air_term_args(term), vx, f, st, nullptr); });
    return xa_air_sroa_ce_blocks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      vx,
      al_if(al_is_null(er), [&]() { return st; }, [&]() { return al_tail(er); }),
      al_cons([&]() -> AlVal {
        if (al_is_null(er)) {
          return blk;
        } else {
          return xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_blk_insts(blk),
            xa_air_mk_term(
              xa_air_term_op(term),
              al_head(er),
              xa_air_term_src(term),
              xa_air_term_attrs(term)
            ),
            xa_air_blk_attrs(blk)
          );
        }
      }(), acc)
    );
  }
}

/// Loop-versioned copy of `fn` under plan `vx`: the entry block, its guard chains, the blocks to optimize and a renamed
/// original copy behind every failed guard. Returns (fn . copy-names).
[[nodiscard]] AlVal xa_air_sroa_version(auto fn, auto vx) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto vt = xa_air_sroa_defnames(blocks, int64_t{0}, nb, AlMap{});
  const auto cm = xa_air_sroa_cl_maps(
    blocks,
    int64_t{1},
    nb,
    vt,
    xa_air_sroa_blkidx(blocks, int64_t{0}, nb, AlMap{}),
    AlMap{},
    AlMap{},
    AlMap{}
  );
  const auto e = al_at_c<0>(blocks);
  const auto term = xa_air_blk_term(e);
  const auto er = xa_air_sroa_ve_ops(
    xa_air_term_args(term),
    vx,
    al_nth(int64_t{1}, cm),
    al_list(
      vt,
      al_nth(int64_t{3}, cm),
      al_nth(int64_t{2}, cm),
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      nullptr
    ),
    nullptr
  );
  const auto ne = xa_air_mk_blk(
    int64_t{0},
    xa_air_blk_name(e),
    xa_air_blk_params(e),
    xa_air_blk_insts(e),
    xa_air_mk_term(
      xa_air_term_op(term),
      al_head(er),
      xa_air_term_src(term),
      xa_air_term_attrs(term)
    ),
    xa_air_blk_attrs(e)
  );
  const auto ob = xa_air_sroa_cl_blocks(
    blocks,
    int64_t{1},
    nb,
    al_nth(int64_t{0}, cm),
    al_nth(int64_t{1}, cm),
    nullptr
  );
  const auto body = al_tail(xa_air_opt_licm_vec_to_list(blocks, al_fx_sub(nb, int64_t{1}), nullptr));
  return al_cons(xa_air_opt_rebuild_fn(
    fn,
    xa_air_list_to_vec(al_cons(ne, xa_append_fast(body, xa_append_fast(al_reverse(al_nth(int64_t{4}, al_tail(er))), ob))))
  ), al_nth(int64_t{5}, al_tail(er)));
}

/// Name -> function index of a module's functions.
[[nodiscard]] AlVal xa_air_sroa_fn_map(auto fns, auto m) {
  if (al_is_null(fns)) {
    return m;
  } else {
    return xa_air_sroa_fn_map(al_tail(fns), al_put(m, xa_air_fn_name(al_head(fns)), al_head(fns)));
  }
}

/// True when every attribute of a closure call site is semantic-free for a direct call: `pure`, `cap` (the inliner checks
/// the callee's capabilities) or a `ret-guard` of `any`.
[[nodiscard]] AlVal xa_air_sroa_clo_attrs_ok(auto attrs) {
  if (al_is_null(attrs)) {
    return true;
  } else if (!al_is_pair(al_head(attrs))) {
    return nullptr;
  } else if (al_equal(al_head(al_head(attrs)), "pure") || al_equal(al_head(al_head(attrs)), "cap")) {
    return xa_air_sroa_clo_attrs_ok(al_tail(attrs));
  } else if (al_equal(al_head(al_head(attrs)), "ret-guard") &&
    al_equal(al_nth(int64_t{1}, al_head(attrs)), "any")) {
    return xa_air_sroa_clo_attrs_ok(al_tail(attrs));
  } else {
    return nullptr;
  }
}

/// True when every parameter spec of `ps` has type `val`.
[[nodiscard]] AlVal xa_air_sroa_all_val_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (!(al_equal(al_str(xa_air_v_param_type(al_head(ps))), "val"))) {
    return nullptr;
  } else {
    return xa_air_sroa_all_val_p(al_tail(ps));
  }
}

/// True when `fn` can stand behind a devirtualized closure: one `val` result, `val` parameters, no instrumentation or
/// special entry attribute and no variadic result.
[[nodiscard]] AlVal xa_air_sroa_lam_ok_p(auto fn) {
  return al_and(
    (!al_is_null(fn)),
    [&]() -> AlVal {
      return al_and(
        al_equal(xa_air_fn_rets(fn), al_list("val")),
        [&]() -> AlVal {
          return al_and(
            (!al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(fn))),
            [&]() -> AlVal {
              return al_and(
                xa_air_sroa_all_val_p(xa_air_fn_params(fn)),
                [&]() -> AlVal {
                  return (xa_list_len(xa_air_blk_params(al_at_c<0>(xa_air_fn_blocks(fn)))) == xa_list_len(xa_air_fn_params(fn)));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Collects `l.clo.self` results of one block's instructions into the set `s`.
[[nodiscard]] AlVal xa_air_sroa_self_insts(auto insts, auto i, auto n, auto s) {
  if (i >= n) {
    return s;
  } else {
    const auto ins = al_vec_ref(insts, i);
    return xa_air_sroa_self_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      [&]() -> AlVal {
        if (al_equal(al_str(xa_air_inst_op(ins)), "l.clo.self") &&
          (!al_is_null(xa_air_sroa_dst1(ins)))) {
          return al_put(s, xa_air_sroa_dst1(ins), true);
        } else {
          return s;
        }
      }()
    );
  }
}

/// Environment rewrite of one block of a lambda: capture loads become cap parameters (`subst`), `l.clo.self` and those
/// loads are deleted (`dels`). Returns `(subst dels)` or nil when the closure itself is used any other way.
[[nodiscard]] AlVal xa_air_sroa_env_insts(auto insts, auto i, auto n, auto b, auto selfs, auto ncaps, auto cps, auto st) {
  if (i >= n) {
    return st;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto hit = (al_len(xa_air_sroa_count_refs(args, selfs, AlMap{})) > int64_t{0});
    const auto off = al_if((xa_list_len(args) == int64_t{3}), [&]() { return xa_air_sroa_imm_int(al_nth(int64_t{2}, args)); }, [&]() { return nullptr; });
    const auto k = al_if(al_is_null(off), [&]() { return int64_t{-1}; }, [&]() { return al_fx_div(al_fx_sub(off, int64_t{36}), int64_t{8}); });
    const auto cap_p = al_and(
      hit,
      [&]() -> AlVal {
        return (al_equal(op, "l.load") &&
          al_equal(xa_air_sroa_imm_type(al_head(args)), "val") &&
          al_has(selfs, xa_air_sroa_vname(al_nth(int64_t{1}, args))) &&
          (!al_is_null(off)) &&
          (off >= int64_t{36}) &&
          (al_mod(al_fx_sub(off, int64_t{36}), int64_t{8}) == int64_t{0}) &&
          (k < ncaps) &&
          (!al_is_null(xa_air_sroa_dst1(ins))));
      }
    );
    if (al_equal(op, "l.clo.self")) {
      return xa_air_sroa_env_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        selfs,
        ncaps,
        cps,
        al_list(
          al_nth(int64_t{0}, st),
          al_put(al_nth(int64_t{1}, st), xa_air_sroa_key(b, i), true)
        )
      );
    } else if (!al_truthy(hit)) {
      return xa_air_sroa_env_insts(insts, al_fx_add(i, int64_t{1}), n, b, selfs, ncaps, cps, st);
    } else if (al_truthy(cap_p)) {
      return xa_air_sroa_env_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        selfs,
        ncaps,
        cps,
        al_list(
          al_put(al_nth(int64_t{0}, st), xa_air_sroa_dst1(ins), al_list(al_sym("var"), al_nth(k, cps))),
          al_put(al_nth(int64_t{1}, st), xa_air_sroa_key(b, i), true)
        )
      );
    } else {
      return nullptr;
    }
  }
}

/// Environment rewrite over every block of a lambda (terminators may not use the closure). Returns `(subst dels)` or nil.
[[nodiscard]] AlVal xa_air_sroa_env_blocks(auto blocks, auto b, auto nb, auto selfs, auto ncaps, auto cps, auto st) {
  if (al_is_null(st) || (b >= nb)) {
    return st;
  } else if (al_len(xa_air_sroa_count_refs(
    xa_air_term_args(xa_air_blk_term(al_vec_ref(blocks, b))),
    selfs,
    AlMap{}
  )) > int64_t{0}) {
    return nullptr;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_sroa_env_blocks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      selfs,
      ncaps,
      cps,
      xa_air_sroa_env_insts(insts, int64_t{0}, al_len(insts), b, selfs, ncaps, cps, st)
    );
  }
}

/// Instructions of one block without the keys of `dels`.
[[nodiscard]] AlVal xa_air_sroa_keep_insts(auto insts, auto i, auto n, auto b, auto dels, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_sroa_keep_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      dels,
      al_if(al_has(dels, xa_air_sroa_key(b, i)), [&]() { return acc; }, [&]() { return al_cons(al_vec_ref(insts, i), acc); })
    );
  }
}

/// Blocks without the deleted instructions; the entry block gets `pre` prepended to its parameters.
[[nodiscard]] AlVal xa_air_sroa_env_rebuild(auto blocks, auto b, auto nb, auto dels, auto pre, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    return xa_air_sroa_env_rebuild(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      dels,
      pre,
      al_cons(xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        al_if((b == int64_t{0}), [&]() { return xa_append_fast(pre, xa_air_blk_params(blk)); }, [&]() { return xa_air_blk_params(blk); }),
        xa_air_sroa_keep_insts(insts, int64_t{0}, al_len(insts), b, dels, nullptr),
        xa_air_blk_term(blk),
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Fresh parameter specs `(name val nil)` for `n` captured values.
[[nodiscard]] AlVal xa_air_sroa_cap_params(auto n, int64_t k, auto vt, auto taken, auto acc) {
  if (k >= n) {
    return al_reverse(acc);
  } else {
    const auto nm = xa_air_opt_licm_fresh("sroa_cap", "", k, vt, taken);
    return xa_air_sroa_cap_params(
      n,
      al_fx_add(k, int64_t{1}),
      vt,
      al_put(taken, nm, true),
      al_cons(al_list(nm, "val", nullptr), acc)
    );
  }
}

/// Builds the function `name` taking `pre` (fresh parameter specs) before the parameters of `fn`, over `blocks`.
[[nodiscard]] AlVal xa_air_sroa_mk_like(auto fn, auto name, auto pre, auto blocks) {
  return xa_air_opt_rebuild_fn(
    xa_air_mk_fn(
      name,
      xa_append_fast(pre, xa_air_fn_params(fn)),
      xa_air_fn_rets(fn),
      xa_air_fn_effects(fn),
      xa_air_fn_caps(fn),
      blocks,
      AlMap{},
      nullptr,
      AlMap{},
      xa_air_fn_attrs(fn)
    ),
    blocks
  );
}

/// Environment-unpacked copy `name` of lambda `fn` for `ncaps` captures: the captures become leading parameters and every
/// capture load reads them, or nil when the lambda uses its closure any other way.
[[nodiscard]] AlVal xa_air_sroa_env_fn(auto fn, auto ncaps, auto name) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto selfs = xa_air_sroa_self_scan(blocks, int64_t{0}, nb, AlMap{});
  const auto vt = xa_air_sroa_defnames(blocks, int64_t{0}, nb, AlMap{});
  const auto pre = xa_air_sroa_cap_params(ncaps, int64_t{0}, vt, AlMap{}, nullptr);
  const auto cps = xa_air_sroa_dst_names(al_reverse(pre), nullptr);
  const auto st = xa_air_sroa_env_blocks(
    blocks,
    int64_t{0},
    nb,
    selfs,
    ncaps,
    cps,
    al_list(AlMap{}, AlMap{})
  );
  if (al_is_null(st)) {
    return nullptr;
  } else {
    const auto bs = xa_air_sroa_env_rebuild(blocks, int64_t{0}, nb, al_nth(int64_t{1}, st), pre, nullptr);
    return xa_air_sroa_mk_like(
      fn,
      name,
      pre,
      xa_air_opt_apply_subst_blks(bs, int64_t{0}, nb, al_nth(int64_t{0}, st), nullptr)
    );
  }
}

/// `l.clo.self` results of every block.
[[nodiscard]] AlVal xa_air_sroa_self_scan(auto blocks, auto b, auto nb, auto s) {
  if (b >= nb) {
    return s;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_sroa_self_scan(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_sroa_self_insts(insts, int64_t{0}, al_len(insts), s)
    );
  }
}

/// Data kinds under which an unpacked lambda or specialized higher-order function is checked as an inline candidate.
[[nodiscard]] AlVal xa_air_sroa_clo_kinds(auto dk) {
  return al_put(al_put(dk, al_sym("rt-ok"), true), al_sym("trap-ok"), true);
}

/// Fresh module-unique name `<base>__sroa_env<k>`.
[[nodiscard]] AlVal xa_air_sroa_clo_name(auto base, auto fm, auto pend, int64_t k) {
  const auto nm = al_cat(base, al_cat("__sroa_env", al_str(k)));
  if (al_has(fm, nm) || al_has(pend, nm)) {
    return xa_air_sroa_clo_name(base, fm, pend, al_fx_add(k, int64_t{1}));
  } else {
    return nm;
  }
}

/// Local closure roots of one block: `name -> (target nparams caps)` for each `h.clo.new` of a known lambda.
[[nodiscard]] AlVal xa_air_sroa_clo_insts(auto insts, auto i, auto n, auto fm, auto roots) {
  if (i >= n) {
    return roots;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto args = xa_air_inst_args(ins);
    const auto d0 = xa_air_sroa_dst1(ins);
    const auto tgt = [&]() -> AlVal {
      if ((!al_is_null(d0)) &&
        al_equal(al_str(xa_air_inst_op(ins)), "h.clo.new") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
        return al_get(fm, al_str(al_nth(int64_t{1}, al_head(args))));
      } else {
        return nullptr;
      }
    }();
    const auto ok = al_and(
      (!al_is_null(tgt)),
      [&]() -> AlVal {
        return al_and(
          xa_air_sroa_lam_ok_p(tgt),
          [&]() -> AlVal {
            return ((!al_truthy(xa_air_v_is_consuming_p(ins))) &&
              (!(al_truthy(xa_air_v_has_fact_p(xa_air_inst_facts(ins), "unique")))));
          }
        );
      }
    );
    return xa_air_sroa_clo_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      fm,
      al_if(al_truthy(ok), [&]() { return al_put(roots, d0, al_list(xa_air_fn_name(tgt), xa_list_len(xa_air_fn_params(tgt)), al_tail(args))); }, [&]() { return roots; })
    );
  }
}

/// Local closure roots of a function.
[[nodiscard]] AlVal xa_air_sroa_clo_roots(auto blocks, auto b, auto nb, auto fm, auto roots) {
  if (b >= nb) {
    return roots;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_sroa_clo_roots(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      fm,
      xa_air_sroa_clo_insts(insts, int64_t{0}, al_len(insts), fm, roots)
    );
  }
}

/// Aliases each parameter of the components `labs` fed by exactly one closure root. Returns (alias . pmap).
[[nodiscard]] AlVal xa_air_sroa_clo_alias_grps(auto labs, auto gm, auto inc, auto alias, auto roots, auto cand, auto pmap) {
  if (al_is_null(labs)) {
    return al_cons(alias, pmap);
  } else {
    const auto ps = al_get(gm, al_head(labs));
    const auto fe = xa_air_sroa_gf(ps, inc, alias, roots, cand, al_cons(AlMap{}, nullptr));
    const auto fs = al_map_keys(al_head(fe));
    if (al_is_pair(fs) && al_list_empty(al_tail(fs)) && (!al_truthy(al_tail(fe)))) {
      return xa_air_sroa_clo_alias_grps(
        al_tail(labs),
        gm,
        inc,
        xa_air_sroa_clo_alias_ps(ps, al_head(fs), alias),
        roots,
        cand,
        xa_air_sroa_clo_pmap(ps, cand, pmap)
      );
    } else {
      return xa_air_sroa_clo_alias_grps(al_tail(labs), gm, inc, alias, roots, cand, pmap);
    }
  }
}

/// Maps every name of `ps` to root `rn`.
[[nodiscard]] AlVal xa_air_sroa_clo_alias_ps(auto ps, auto rn, auto alias) {
  if (al_is_null(ps)) {
    return alias;
  } else {
    return xa_air_sroa_clo_alias_ps(al_tail(ps), rn, al_put(alias, al_head(ps), rn));
  }
}

/// Records the `(block . index)` of every parameter of `ps`.
[[nodiscard]] AlVal xa_air_sroa_clo_pmap(auto ps, auto cand, auto pmap) {
  if (al_is_null(ps)) {
    return pmap;
  } else {
    return xa_air_sroa_clo_pmap(
      al_tail(ps),
      cand,
      al_put(pmap, al_head(ps), al_get(cand, al_head(ps)))
    );
  }
}

/// Aliases of the closure roots through block parameters every edge feeds with one closure (greatest fixed point, so a
/// closure carried unchanged around a loop stays known). Returns (alias . pmap).
[[nodiscard]] AlVal xa_air_sroa_clo_alias(auto blocks, auto nb, auto badt, auto roots) {
  const auto alias = xa_air_sroa_seed_alias(al_map_keys(roots), AlMap{});
  const auto inc = xa_air_sroa_inc_src(blocks, int64_t{0}, nb, AlMap{});
  const auto cand0 = xa_air_sroa_gc_blocks(blocks, int64_t{0}, nb, inc, badt, alias, AlMap{});
  const auto names = al_map_keys(cand0);
  const auto n = al_fx_add(xa_list_len(names), int64_t{1});
  if (al_list_empty(names)) {
    return al_cons(alias, AlMap{});
  } else {
    const auto cand = xa_air_sroa_gc_fix(names, inc, alias, roots, cand0, nullptr, n);
    const auto pairs = xa_air_sroa_gc_pairs(names, inc, cand, nullptr);
    const auto gm = xa_air_sroa_lab_groups(
      names,
      xa_air_sroa_lab_fix(pairs, xa_air_sroa_lab_init(names, int64_t{0}, AlMap{}), n),
      cand,
      AlMap{}
    );
    return xa_air_sroa_clo_alias_grps(al_map_keys(gm), gm, inc, alias, roots, cand, AlMap{});
  }
}

/// Site of a closure use at operand `pos` of instruction `ins`, or nil when it escapes: 'fc (`rt_b_funcall`), 'clo
/// (`call.clo`) with the target's arity, or `(hof . name)` (the closure passed to a known function).
[[nodiscard]] AlVal xa_air_sroa_clo_site(auto ins, auto pos, auto info, auto fm, auto fname) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  const auto dsts = xa_air_inst_dsts(ins);
  const auto one = (al_is_pair(dsts) &&
    al_is_null(al_tail(dsts)) &&
    al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "val"));
  const auto aok = xa_air_sroa_clo_attrs_ok(xa_air_inst_attrs(ins));
  const auto n = xa_list_len(args);
  if (!(al_truthy(one) && al_truthy(aok))) {
    return nullptr;
  } else if (al_equal(op, "call.rt") &&
    (pos == int64_t{1}) &&
    al_equal(xa_air_v_callee_name(args), "rt_b_funcall") &&
    (al_fx_sub(n, int64_t{2}) == al_nth(int64_t{1}, info))) {
    return al_sym("fc");
  } else if (al_equal(op, "call.clo") &&
    (pos == int64_t{0}) &&
    (al_fx_sub(n, int64_t{1}) == al_nth(int64_t{1}, info))) {
    return al_sym("clo");
  } else if (al_equal(op, "call") &&
    (pos >= int64_t{1}) &&
    al_is_null(xa_air_inst_attrs(ins)) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
    al_has(fm, xa_air_v_callee_name(args)) &&
    (!(al_equal(xa_air_v_callee_name(args), fname)))) {
    return al_list(al_sym("hof"), xa_air_v_callee_name(args), pos);
  } else {
    return nullptr;
  }
}

/// Classifies the closure uses of one block's instructions. Returns `(bad sites)`, sites mapping a root to `(key . site)`.
[[nodiscard]] AlVal xa_air_sroa_clo_cls_insts(auto insts, auto i, auto n, auto b, auto cctx, auto st) {
  if (i >= n) {
    return st;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto good = al_nth(int64_t{0}, cctx);
    const auto hits = xa_air_sroa_alias_args(
      xa_air_inst_args(ins),
      int64_t{0},
      al_nth(int64_t{4}, cctx),
      good,
      nullptr
    );
    const auto rn = al_if((al_is_pair(hits) && al_is_null(al_tail(hits))), [&]() { return al_tail(al_head(hits)); }, [&]() { return nullptr; });
    const auto s = [&]() -> AlVal {
      if (al_is_null(rn)) {
        return nullptr;
      } else {
        return xa_air_sroa_clo_site(
          ins,
          al_head(al_head(hits)),
          al_get(good, rn),
          al_nth(int64_t{2}, cctx),
          al_nth(int64_t{3}, cctx)
        );
      }
    }();
    return xa_air_sroa_clo_cls_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      cctx,
      [&]() -> AlVal {
        if (al_is_null(hits)) {
          return st;
        } else if (al_is_null(s)) {
          return al_list(xa_air_sroa_mark_bad(hits, al_nth(int64_t{0}, st)), al_nth(int64_t{1}, st));
        } else {
          return al_list(
            al_nth(int64_t{0}, st),
            al_put(al_nth(int64_t{1}, st), rn, al_cons(al_cons(xa_air_sroa_key(b, i), s), al_get(al_nth(int64_t{1}, st), rn)))
          );
        }
      }()
    );
  }
}

/// Classifies a terminator: a `tailcall.clo` of a closure with matching arity is a 'tail site (keyed -1-b); other
/// operands escape unless they are edges into a parameter aliasing the same closure.
[[nodiscard]] AlVal xa_air_sroa_clo_cls_term(auto term, auto b, auto cctx, auto st) {
  const auto args = xa_air_term_args(term);
  const auto good = al_nth(int64_t{0}, cctx);
  const auto hits = xa_air_sroa_alias_args(args, int64_t{0}, al_nth(int64_t{4}, cctx), good, nullptr);
  const auto rn = al_if((al_is_pair(hits) && al_is_null(al_tail(hits)) && (al_head(al_head(hits)) == int64_t{0})), [&]() { return al_tail(al_head(hits)); }, [&]() { return nullptr; });
  if ((!al_is_null(rn)) &&
    al_equal(al_str(xa_air_term_op(term)), "tailcall.clo") &&
    al_truthy(xa_air_sroa_clo_attrs_ok(xa_air_term_attrs(term))) &&
    (al_fx_sub(xa_list_len(args), int64_t{1}) == al_nth(int64_t{1}, al_get(good, rn)))) {
    return al_list(
      al_nth(int64_t{0}, st),
      al_put(al_nth(int64_t{1}, st), rn, al_cons(al_cons(al_fx_sub(int64_t{-1}, b), al_sym("tail")), al_get(al_nth(int64_t{1}, st), rn)))
    );
  } else {
    return al_list(
      xa_air_sroa_classify_term(args, al_nth(int64_t{4}, cctx), good, al_nth(int64_t{0}, st)),
      al_nth(int64_t{1}, st)
    );
  }
}

/// Classifies the closure uses of every block. Returns `(bad sites)`.
[[nodiscard]] AlVal xa_air_sroa_clo_cls(auto blocks, auto b, auto nb, auto cctx, auto st) {
  if (b >= nb) {
    return st;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto s1 = xa_air_sroa_clo_cls_insts(insts, int64_t{0}, al_len(insts), b, cctx, st);
    return xa_air_sroa_clo_cls(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      cctx,
      xa_air_sroa_clo_cls_term(xa_air_blk_term(blk), b, cctx, s1)
    );
  }
}

/// Closure analysis of a function: `(roots alias pmap bad sites)` for the closure roots `roots`.
[[nodiscard]] AlVal xa_air_sroa_clo_analyze(auto fn, auto roots, auto fm) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto cfg = xa_air_sroa_cfg_loop(blocks, int64_t{0}, nb, AlMap{}, AlMap{});
  const auto ap = xa_air_sroa_clo_alias(blocks, nb, al_tail(cfg), roots);
  const auto ectx = al_list(
    nullptr,
    al_head(ap),
    blocks,
    xa_air_sroa_blkidx(blocks, int64_t{0}, nb, AlMap{}),
    al_tail(ap),
    nullptr,
    AlMap{},
    AlMap{},
    AlMap{}
  );
  const auto cl = xa_air_sroa_clo_cls(
    blocks,
    int64_t{0},
    nb,
    al_list(roots, al_head(ap), fm, xa_air_fn_name(fn), ectx),
    al_list(AlMap{}, AlMap{})
  );
  return al_list(roots, al_head(ap), al_tail(ap), al_nth(int64_t{0}, cl), al_nth(int64_t{1}, cl));
}

/// First closure root of `rns` free of escapes with at least one site, or nil.
[[nodiscard]] AlVal xa_air_sroa_clo_pick(auto rns, auto an) {
  if (al_is_null(rns)) {
    return nullptr;
  } else if ((!(al_has(al_nth(int64_t{3}, an), al_head(rns)))) &&
    al_is_pair(al_get(al_nth(int64_t{4}, an), al_head(rns)))) {
    return al_head(rns);
  } else {
    return xa_air_sroa_clo_pick(al_tail(rns), an);
  }
}

/// First higher-order site `(key . (hof . name))` among `sites`, or nil.
[[nodiscard]] AlVal xa_air_sroa_clo_hof_site(auto sites) {
  if (al_is_null(sites)) {
    return nullptr;
  } else if (al_is_pair(al_tail(al_head(sites)))) {
    return al_head(sites);
  } else {
    return xa_air_sroa_clo_hof_site(al_tail(sites));
  }
}

/// Instruction at key `key` of a block vector.
[[nodiscard]] AlVal xa_air_sroa_inst_at(auto blocks, auto key) {
  return al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, al_fx_div(key, int64_t{1048576}))), al_mod(key, int64_t{1048576}));
}

/// List `xs` without its element at index `k`.
[[nodiscard]] AlVal xa_air_sroa_drop_nth(auto xs, int64_t k, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (k == int64_t{0}) {
    return xa_append_fast(al_reverse(acc), al_tail(xs));
  } else {
    return xa_air_sroa_drop_nth(al_tail(xs), al_fx_sub(k, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Variable operands of parameter specs.
[[nodiscard]] AlVal xa_air_sroa_param_vars(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_air_sroa_param_vars(
      al_tail(ps),
      al_cons(al_list(al_sym("var"), al_nth(int64_t{0}, al_head(ps))), acc)
    );
  }
}

/// Direct call of a devirtualized closure site: `(call (sym tgt) caps... rest...)` with the site's results and facts.
[[nodiscard]] AlVal xa_air_sroa_clo_call(auto ins, auto tgt, auto caps, auto rest) {
  return xa_air_mk_inst(
    xa_air_inst_dsts(ins),
    "call",
    al_cons(al_list(al_sym("imm-sym"), tgt), xa_append_fast(caps, rest)),
    xa_air_inst_facts(ins),
    xa_air_inst_src(ins),
    nullptr
  );
}

/// Instruction replacements of the direct sites `sites` (key -> inst) for target `tgt` and captured operands `caps`.
[[nodiscard]] AlVal xa_air_sroa_clo_reps(auto sites, auto blocks, auto tgt, auto caps, auto reps) {
  if (al_is_null(sites)) {
    return reps;
  } else {
    const auto k = al_head(al_head(sites));
    const auto s = al_tail(al_head(sites));
    const auto ins = al_if((k < int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_sroa_inst_at(blocks, k); });
    const auto args = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
    return xa_air_sroa_clo_reps(
      al_tail(sites),
      blocks,
      tgt,
      caps,
      [&]() -> AlVal {
        if (al_eq(s, al_sym("fc"))) {
          return al_put(reps, k, xa_air_sroa_clo_call(ins, tgt, caps, al_tail(al_tail(args))));
        } else if (al_eq(s, al_sym("clo"))) {
          return al_put(reps, k, xa_air_sroa_clo_call(ins, tgt, caps, al_tail(args)));
        } else {
          return reps;
        }
      }()
    );
  }
}

/// Terminator replacements of the tail sites (block -> (extra-inst . term)): a direct `tailcall` when `spec`, else a
/// direct call returning its result. Returns (treps . taken).
[[nodiscard]] AlVal xa_air_sroa_clo_treps(auto sites, auto blocks, auto tgt, auto caps, auto spec, auto vt, auto taken, auto treps) {
  if (al_is_null(sites)) {
    return al_cons(treps, taken);
  } else {
    const auto k = al_head(al_head(sites));
    const auto b = al_fx_sub(int64_t{-1}, k);
    const auto term = al_if((k < int64_t{0}), [&]() { return xa_air_blk_term(al_vec_ref(blocks, b)); }, [&]() { return nullptr; });
    const auto rest = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return al_tail(xa_air_term_args(term)); });
    const auto cargs = al_cons(al_list(al_sym("imm-sym"), tgt), xa_append_fast(caps, rest));
    const auto nm = al_if((al_is_null(term) || al_truthy(spec)), [&]() { return nullptr; }, [&]() { return xa_air_opt_licm_fresh("sroa_ct", "", b, vt, taken); });
    return xa_air_sroa_clo_treps(
      al_tail(sites),
      blocks,
      tgt,
      caps,
      spec,
      vt,
      al_if(al_is_null(nm), [&]() { return taken; }, [&]() { return al_put(taken, nm, true); }),
      [&]() -> AlVal {
        if (al_is_null(term)) {
          return treps;
        } else if (al_truthy(spec)) {
          return al_put(treps, b, al_cons(nullptr, xa_air_mk_term("tailcall", cargs, xa_air_term_src(term), nullptr)));
        } else {
          return al_put(treps, b, al_cons(xa_air_mk_inst(
            al_list(al_list(nm, "val")),
            "call",
            cargs,
            nullptr,
            xa_air_term_src(term),
            nullptr
          ), xa_air_mk_term(
            "ret",
            al_list(al_list(al_sym("var"), nm)),
            xa_air_term_src(term),
            nullptr
          )));
        }
      }()
    );
  }
}

/// Dropped alias parameters of closure root `rn`: block name -> indices.
[[nodiscard]] AlVal xa_air_sroa_clo_drop(auto ps, auto alias, auto pmap, auto rn, auto drop) {
  if (al_is_null(ps)) {
    return drop;
  } else {
    const auto pj = al_get(pmap, al_head(ps));
    return xa_air_sroa_clo_drop(
      al_tail(ps),
      alias,
      pmap,
      rn,
      al_if(al_equal(al_get(alias, al_head(ps)), rn), [&]() { return al_put(drop, al_head(pj), al_cons(al_tail(pj), al_get(drop, al_head(pj)))); }, [&]() { return drop; })
    );
  }
}

/// Instructions of one block under the replacements `reps`, reversed onto `acc`.
[[nodiscard]] AlVal xa_air_sroa_clo_rw_insts(auto insts, auto i, auto n, auto b, auto reps, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto r = al_get(reps, xa_air_sroa_key(b, i));
    return xa_air_sroa_clo_rw_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      reps,
      al_cons(al_if(al_is_null(r), [&]() { return al_vec_ref(insts, i); }, [&]() { return r; }), acc)
    );
  }
}

/// Rewrites every block for closure devirtualization: replaced instructions and terminators, alias parameters and
/// their edge arguments dropped.
[[nodiscard]] AlVal xa_air_sroa_clo_rw(auto blocks, auto b, auto nb, auto reps, auto treps, auto drop, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto bname = xa_air_blk_name(blk);
    const auto insts = xa_air_blk_insts(blk);
    const auto tr = al_get(treps, b);
    const auto tbl = al_list(AlMap{}, AlMap{}, AlMap{}, drop, AlMap{}, nullptr);
    const auto ri = xa_air_sroa_clo_rw_insts(insts, int64_t{0}, al_len(insts), b, reps, nullptr);
    const auto t0 = xa_air_blk_term(blk);
    const auto term = [&]() -> AlVal {
      if (al_is_null(tr)) {
        return xa_air_mk_term(
          xa_air_term_op(t0),
          xa_air_sroa_subst_ops(xa_air_term_args(t0), tbl, nullptr),
          xa_air_term_src(t0),
          xa_air_term_attrs(t0)
        );
      } else {
        return al_tail(tr);
      }
    }();
    return xa_air_sroa_clo_rw(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      reps,
      treps,
      drop,
      al_cons(xa_air_mk_blk(
        xa_air_blk_id(blk),
        bname,
        xa_air_sroa_rw_params(
          xa_air_blk_params(blk),
          int64_t{0},
          al_get(drop, bname),
          nullptr,
          tbl,
          nullptr
        ),
        xa_air_list_to_vec(al_reverse(al_if(((!al_is_null(tr)) && (!al_is_null(al_head(tr)))), [&]() { return al_cons(al_head(tr), ri); }, [&]() { return ri; }))),
        term,
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Devirtualized blocks of closure root `rn` under analysis `an`: every site calls `tgt` with `caps` directly (tail sites
/// as a direct tailcall when `spec`), alias parameters dropped, plus the extra dropped parameters `drop0`.
[[nodiscard]] AlVal xa_air_sroa_clo_apply(auto blocks, auto an, auto rn, auto tgt, auto caps, auto spec, auto drop0) {
  const auto sites = al_get(al_nth(int64_t{4}, an), rn);
  const auto nb = al_len(blocks);
  const auto tr = xa_air_sroa_clo_treps(
    sites,
    blocks,
    tgt,
    caps,
    spec,
    xa_air_sroa_defnames(blocks, int64_t{0}, nb, AlMap{}),
    AlMap{},
    AlMap{}
  );
  return xa_air_sroa_clo_rw(
    blocks,
    int64_t{0},
    nb,
    xa_air_sroa_clo_reps(sites, blocks, tgt, caps, AlMap{}),
    al_head(tr),
    xa_air_sroa_clo_drop(
      al_map_keys(al_nth(int64_t{2}, an)),
      al_nth(int64_t{1}, an),
      al_nth(int64_t{2}, an),
      rn,
      drop0
    ),
    nullptr
  );
}

/// True when no block of `blocks` ends in a direct or unknown tail call.
[[nodiscard]] AlVal xa_air_sroa_no_tail_p(auto blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto op = al_str(xa_air_term_op(xa_air_blk_term(al_vec_ref(blocks, b))));
    return (al_equal(op, "tailcall") || al_equal(op, "tailcall.u") || al_equal(op, "tailcall.clo"));
  }())) {
    return nullptr;
  } else {
    return xa_air_sroa_no_tail_p(blocks, al_fx_add(b, int64_t{1}), nb);
  }
}

/// True when a site list holds a tail site.
[[nodiscard]] AlVal xa_air_sroa_has_tail_p(auto sites) {
  if (al_is_null(sites)) {
    return nullptr;
  } else if (al_eq(al_tail(al_head(sites)), al_sym("tail"))) {
    return true;
  } else {
    return xa_air_sroa_has_tail_p(al_tail(sites));
  }
}

/// Specialization `name` of higher-order function `h` for a closure passed as its parameter `idx`: the parameter becomes
/// leading capture parameters and every call of it a direct call of `tgt`. Nil when `h` uses the closure otherwise.
[[nodiscard]] AlVal xa_air_sroa_hof_spec(auto h, auto idx, auto tgt, auto nparams, auto ncaps, auto name, auto fm) {
  const auto blocks = xa_air_fn_blocks(h);
  const auto nb = al_len(blocks);
  const auto e = al_at_c<0>(blocks);
  const auto p = al_nth(idx, xa_air_blk_params(e));
  const auto v = al_if(al_is_null(p), [&]() { return nullptr; }, [&]() { return xa_air_v_param_name(p); });
  const auto roots = al_if(al_is_null(v), [&]() { return AlMap{}; }, [&]() { return al_put(AlMap{}, v, al_list(tgt, nparams, nullptr)); });
  const auto an = al_if((al_is_null(v) || (!al_truthy(xa_air_sroa_lam_ok_p(h)))), [&]() { return nullptr; }, [&]() { return xa_air_sroa_clo_analyze(h, roots, fm); });
  const auto sites = al_if(al_is_null(an), [&]() { return nullptr; }, [&]() { return al_get(al_nth(int64_t{4}, an), v); });
  if (al_is_null(an) ||
    al_has(al_nth(int64_t{3}, an), v) ||
    al_is_null(sites) ||
    (!al_is_null(xa_air_sroa_clo_hof_site(sites)))) {
    return nullptr;
  } else {
    const auto pre = xa_air_sroa_cap_params(
      ncaps,
      int64_t{0},
      xa_air_sroa_defnames(blocks, int64_t{0}, nb, AlMap{}),
      AlMap{},
      nullptr
    );
    const auto bs = xa_air_sroa_clo_apply(
      blocks,
      an,
      v,
      tgt,
      xa_air_sroa_param_vars(pre, nullptr),
      true,
      al_put(AlMap{}, xa_air_blk_name(e), al_list(idx))
    );
    const auto bs2 = xa_air_sroa_env_rebuild(bs, int64_t{0}, nb, AlMap{}, pre, nullptr);
    return xa_air_opt_rebuild_fn(
      xa_air_mk_fn(
        name,
        xa_append_fast(
          pre,
          xa_air_sroa_drop_nth(xa_air_fn_params(h), al_narrow<int64_t>(idx), nullptr)
        ),
        xa_air_fn_rets(h),
        xa_air_fn_effects(h),
        xa_air_fn_caps(h),
        bs2,
        AlMap{},
        nullptr,
        AlMap{},
        xa_air_fn_attrs(h)
      ),
      bs2
    );
  }
}

/// True when an operand list names one of the functions of `pend` by symbol.
[[nodiscard]] AlVal xa_air_sroa_names_pend_p(auto ops, auto pend) {
  if (al_is_null(ops)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("imm-sym")) &&
    al_has(pend, al_str(al_nth(int64_t{1}, al_head(ops))))) {
    return true;
  } else {
    return xa_air_sroa_names_pend_p(al_tail(ops), pend);
  }
}

/// True when some instruction of `insts` names a function of `pend`.
[[nodiscard]] AlVal xa_air_sroa_insts_pend_p(auto insts, int64_t i, int64_t n, auto pend) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_air_sroa_names_pend_p(xa_air_inst_args(al_vec_ref(insts, i)), pend))) {
    return true;
  } else {
    return xa_air_sroa_insts_pend_p(insts, al_fx_add(i, int64_t{1}), n, pend);
  }
}

/// True when some block still refers to a function of `pend` (an unpacked lambda the inliner did not splice).
[[nodiscard]] AlVal xa_air_sroa_refs_pend_p(auto blocks, int64_t b, int64_t nb, auto pend) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    return al_or(
      xa_air_sroa_insts_pend_p(
        xa_air_blk_insts(blk),
        int64_t{0},
        al_len(xa_air_blk_insts(blk)),
        pend
      ),
      [&]() -> AlVal {
        return al_or(
          xa_air_sroa_names_pend_p(xa_air_term_args(xa_air_blk_term(blk)), pend),
          [&]() -> AlVal {
            return xa_air_sroa_refs_pend_p(blocks, al_fx_add(b, int64_t{1}), nb, pend);
          }
        );
      }
    );
  }
}

/// Instructions of one block without the unused `h.clo.new` of the devirtualized closures `names`.
[[nodiscard]] AlVal xa_air_sroa_dead_clo_insts(auto insts, int64_t i, int64_t n, auto names, auto uses, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto d0 = xa_air_sroa_dst1(ins);
    const auto dead = ((!al_is_null(d0)) &&
      al_has(names, d0) &&
      al_equal(al_str(xa_air_inst_op(ins)), "h.clo.new") &&
      (!(al_has(uses, d0))));
    return xa_air_sroa_dead_clo_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      names,
      uses,
      al_if(al_truthy(dead), [&]() { return acc; }, [&]() { return al_cons(ins, acc); })
    );
  }
}

/// Blocks without the unused allocations of the devirtualized closures.
[[nodiscard]] AlVal xa_air_sroa_dead_clo_blks(auto blocks, int64_t b, int64_t nb, auto names, auto uses, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    return xa_air_sroa_dead_clo_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      names,
      uses,
      al_cons(xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_sroa_dead_clo_insts(
          xa_air_blk_insts(blk),
          int64_t{0},
          al_len(xa_air_blk_insts(blk)),
          names,
          uses,
          nullptr
        ),
        xa_air_blk_term(blk),
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Devirtualizes the higher-order site `site` of closure `rn` (unpacked lambda `ename`): the callee is specialized for
/// the closure and inlined. Returns the new function, or nil when specialization or inlining fails.
[[nodiscard]] AlVal xa_air_sroa_clo_hof(auto fn, auto an, auto rn, auto site, auto ename, auto fm, auto dk, auto pend) {
  const auto info = al_get(al_nth(int64_t{0}, an), rn);
  const auto hname = al_nth(int64_t{1}, al_tail(site));
  const auto pos = al_nth(int64_t{2}, al_tail(site));
  const auto sname = xa_air_sroa_clo_name(hname, fm, pend, int64_t{0});
  const auto hc = xa_air_sroa_hof_spec(
    al_get(fm, hname),
    al_fx_sub(pos, int64_t{1}),
    ename,
    al_nth(int64_t{1}, info),
    xa_list_len(al_nth(int64_t{2}, info)),
    sname,
    fm
  );
  if (al_is_null(hc) ||
    (!(al_truthy(xa_air_opt_h_inline_callee_ok_p(hc, xa_air_sroa_clo_kinds(dk)))))) {
    return nullptr;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto ins = xa_air_sroa_inst_at(blocks, al_head(site));
    const auto call = xa_air_sroa_clo_call(
      ins,
      sname,
      al_nth(int64_t{2}, info),
      xa_air_sroa_drop_nth(
        al_tail(xa_air_inst_args(ins)),
        al_fx_sub(pos, int64_t{1}),
        nullptr
      )
    );
    const auto bs = xa_air_sroa_clo_rw(
      blocks,
      int64_t{0},
      al_len(blocks),
      al_put(AlMap{}, al_head(site), call),
      AlMap{},
      AlMap{},
      nullptr
    );
    const auto fn2 = xa_air_opt_h_inline_fn(
      xa_air_opt_rebuild_fn(fn, bs),
      al_put(AlMap{}, sname, hc),
      AlMap{}
    );
    const auto b2 = xa_air_fn_blocks(fn2);
    if (al_truthy(xa_air_sroa_refs_pend_p(b2, int64_t{0}, al_len(b2), al_put(AlMap{}, sname, true)))) {
      return nullptr;
    } else {
      return fn2;
    }
  }
}

/// One devirtualization step for closure `rn`: its unpacked lambda `ef` replaces either one higher-order site
/// (specialized and inlined) or every direct site. Returns the new function, or nil when the step is not possible.
[[nodiscard]] AlVal xa_air_sroa_clo_step(auto fn, auto an, auto rn, auto ef, auto fm, auto dk, auto pend) {
  const auto sites = al_get(al_nth(int64_t{4}, an), rn);
  const auto hs = xa_air_sroa_clo_hof_site(sites);
  const auto ename = xa_air_fn_name(ef);
  const auto eb = xa_air_fn_blocks(ef);
  if (!(al_truthy(xa_air_opt_h_inline_callee_ok_p(ef, xa_air_sroa_clo_kinds(dk))))) {
    return nullptr;
  } else if (al_truthy(xa_air_sroa_has_tail_p(sites)) &&
    (!(al_truthy(xa_air_sroa_no_tail_p(eb, int64_t{0}, al_len(eb)))))) {
    return nullptr;
  } else if (!al_is_null(hs)) {
    return xa_air_sroa_clo_hof(fn, an, rn, hs, ename, fm, dk, pend);
  } else {
    return xa_air_opt_rebuild_fn(
      fn,
      xa_air_sroa_clo_apply(
        xa_air_fn_blocks(fn),
        an,
        rn,
        ename,
        al_nth(int64_t{2}, al_get(al_nth(int64_t{0}, an), rn)),
        nullptr,
        AlMap{}
      )
    );
  }
}

/// Devirtualizes the local closures of `fn` one step at a time (bounded by `fuel`; closures in `skip` failed). Returns
/// `(fn pend names)`: the unpacked lambdas still to inline and the devirtualized closure names.
[[nodiscard]] AlVal xa_air_sroa_clo_iter(auto fn, auto fm, auto dk, auto pend, auto names, auto skip, int64_t fuel) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto roots = xa_air_sroa_del_all(
    al_map_keys(skip),
    xa_air_sroa_clo_roots(blocks, int64_t{0}, al_len(blocks), fm, AlMap{})
  );
  const auto an = al_if((al_len(roots) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_sroa_clo_analyze(fn, roots, fm); });
  const auto rn = al_if(al_is_null(an), [&]() { return nullptr; }, [&]() { return xa_air_sroa_clo_pick(al_map_keys(roots), an); });
  if (al_is_null(rn) || (fuel <= int64_t{0})) {
    return al_list(fn, pend, names);
  } else {
    const auto info = al_get(roots, rn);
    const auto ename = xa_air_sroa_clo_name(al_nth(int64_t{0}, info), fm, pend, int64_t{0});
    const auto ef = xa_air_sroa_env_fn(
      al_get(fm, al_nth(int64_t{0}, info)),
      xa_list_len(al_nth(int64_t{2}, info)),
      ename
    );
    const auto fn2 = al_if(al_is_null(ef), [&]() { return nullptr; }, [&]() { return xa_air_sroa_clo_step(fn, an, rn, ef, fm, dk, pend); });
    if (al_is_null(fn2)) {
      return xa_air_sroa_clo_iter(
        fn,
        fm,
        dk,
        pend,
        names,
        al_put(skip, rn, true),
        al_fx_sub(fuel, int64_t{1})
      );
    } else {
      return xa_air_sroa_clo_iter(
        fn2,
        fm,
        dk,
        al_put(pend, ename, ef),
        al_put(names, rn, true),
        skip,
        al_fx_sub(fuel, int64_t{1})
      );
    }
  }
}

/// Devirtualizes the escape-free local closures of one `-O2` (`loop-opt`) function: every unpacked lambda is inlined and
/// the dead closure allocations dropped, or `fn` is returned unchanged when any unpacked call would remain.
[[nodiscard]] AlVal xa_air_sroa_clo_fn(auto fn, auto fm, auto dk) {
  if (!(al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt")))) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto roots = xa_air_sroa_clo_roots(blocks, int64_t{0}, al_len(blocks), fm, AlMap{});
    if (al_len(roots) == int64_t{0}) {
      return fn;
    } else {
      const auto r = xa_air_sroa_clo_iter(fn, fm, dk, AlMap{}, AlMap{}, AlMap{}, int64_t{8});
      if (al_len(al_nth(int64_t{1}, r)) == int64_t{0}) {
        return fn;
      } else {
        const auto fn2 = xa_air_opt_h_inline_fn(al_nth(int64_t{0}, r), al_nth(int64_t{1}, r), AlMap{});
        const auto b2 = xa_air_fn_blocks(fn2);
        const auto nb = al_len(b2);
        if (al_truthy(xa_air_sroa_refs_pend_p(b2, int64_t{0}, nb, al_nth(int64_t{1}, r)))) {
          return fn;
        } else {
          return xa_air_opt_rebuild_fn(
            fn2,
            xa_air_sroa_dead_clo_blks(
              b2,
              int64_t{0},
              nb,
              al_nth(int64_t{2}, r),
              xa_air_opt_count_uses_blks(b2, int64_t{0}, nb, AlMap{}),
              nullptr
            )
          );
        }
      }
    }
  }
}

/// Applies `xa-air-sroa-clo-fn` across `fs`, preserving the list identity `orig` when nothing changes.
[[nodiscard]] AlVal xa_air_sroa_clo_fns_loop(auto fs, auto orig, auto fm, auto dk, auto acc, auto chg) {
  if (al_is_null(fs)) {
    if (al_truthy(chg)) {
      return al_reverse(acc);
    } else {
      return orig;
    }
  } else {
    const auto nf = xa_air_sroa_clo_fn(al_head(fs), fm, dk);
    return xa_air_sroa_clo_fns_loop(
      al_tail(fs),
      orig,
      fm,
      dk,
      al_cons(nf, acc),
      al_or(chg, [&]() -> AlVal { return (!(al_eq(nf, al_head(fs)))); })
    );
  }
}

/// Module entry of closure devirtualization, run before the AIR-H inliner: escape-free local closures of `-O2` functions
/// become direct inlined calls of their lambdas (captures passed as values), and their allocations disappear.
[[nodiscard]] AlVal xa_air_sroa_clo_fns(auto fns, auto dk) {
  return xa_air_opt_par_sroa_clo_fns(fns, dk);
}

/// Repeats SROA rounds (bounded by `fuel`) so a record that only escaped into another record's fields (`Point` inside
/// `Rect`) is replaced once its container is gone. Guard tails become extensible once this invocation versions a
/// function that had none, so no other pass can have retargeted their failure edges.
[[nodiscard]] AlVal xa_air_sroa_fn_loop(auto fn, int64_t fuel, auto tails_ok) {
  if (fuel <= int64_t{0}) {
    return fn;
  } else {
    const auto r = xa_air_sroa_round(fn, tails_ok);
    if (al_eq(r, fn)) {
      return fn;
    } else {
      return xa_air_sroa_fn_loop(
        r,
        al_fx_sub(fuel, int64_t{1}),
        al_or(
          tails_ok,
          [&]() -> AlVal {
            return al_and(
              (!al_truthy(xa_air_sroa_has_vg_p(fn))),
              [&]() -> AlVal {
                return xa_air_sroa_has_vg_p(r);
              }
            );
          }
        )
      );
    }
  }
}

/// True when some block of `fn` is a loop-version guard block (`sroa_vg*`).
[[nodiscard]] AlVal xa_air_sroa_has_vg_p(auto fn) {
  const auto bi = xa_air_sroa_blkidx(
    xa_air_fn_blocks(fn),
    int64_t{0},
    al_len(xa_air_fn_blocks(fn)),
    AlMap{}
  );
  return xa_air_sroa_vg_name_in_p(al_map_keys(bi));
}

/// True when some name of `ns` starts with `sroa_vg`.
[[nodiscard]] AlVal xa_air_sroa_vg_name_in_p(auto ns) {
  if (al_is_null(ns)) {
    return nullptr;
  } else if ((al_len(al_head(ns)) > int64_t{7}) &&
    al_equal(al_sub(al_head(ns), int64_t{0}, int64_t{7}), "sroa_vg")) {
    return true;
  } else {
    return xa_air_sroa_vg_name_in_p(al_tail(ns));
  }
}

/// Public per-function entry without module data kinds: scalar-replaces non-escaping fresh records of `-O2`
/// (`loop-opt`) functions and forwards their `f64` boxes (`xa-air-opt-sroa-fn-dk`), returning other functions unchanged.
[[nodiscard]] AlVal xa_air_opt_sroa_fn(auto fn) {
  return xa_air_opt_sroa_fn_dk(fn, nullptr);
}

/// Data-kind table for a multi-block inline candidate. An `-O2` (`loop-opt`) user callee is marked `rt-ok`, admitting
/// the boxing and checked-read slow paths of its inlined struct reads (`xa-air-opt-sroa-inl-rt-p`). It is also marked
/// `trap-ok`, so the AIR-H inliner clones its `trap` exits as the x86-64 M4b inliner does, when those exits are all
/// `cold` (typed-parameter unboxing), the callee returns a record it allocates (a constructor or wrapper whose record
/// SROA can then replace in the caller), or it is tiny (at most 40 instructions: a guarded struct consumer such as a
/// point sum). Larger callees with error exits stay out of line, so hot callers keep their inline budget. Generated
/// struct accessors and updaters (`__xa_sv` first parameter) keep their out-of-line cold error path, and runtime
/// routines (no `loop-opt`) keep the stricter rule.
[[nodiscard]] AlVal xa_air_opt_sroa_inl_kinds(auto fn, auto data_kinds) {
  const auto p0 = al_head(xa_air_fn_params(fn));
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  if ((!(al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt")))) ||
    (al_is_pair(p0) && al_equal(al_str(xa_air_v_param_name(p0)), "__xa_sv"))) {
    return data_kinds;
  } else if (al_truthy(xa_air_sroa_traps_cold_p(blocks, int64_t{0}, nb)) ||
    al_truthy(xa_air_sroa_returns_fresh_p(blocks, int64_t{0}, nb)) ||
    (xa_air_sroa_n_insts(blocks, int64_t{0}, nb, int64_t{0}) <= int64_t{40})) {
    return al_put(al_put(data_kinds, al_sym("rt-ok"), true), al_sym("trap-ok"), true);
  } else {
    return al_put(data_kinds, al_sym("rt-ok"), true);
  }
}

/// Total instruction count of a block vector.
[[nodiscard]] AlVal xa_air_sroa_n_insts(auto blocks, auto b, auto nb, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    return xa_air_sroa_n_insts(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_fx_add(acc, al_len(xa_air_blk_insts(al_vec_ref(blocks, b))))
    );
  }
}

/// True when every block ending in `trap` is marked `cold`.
[[nodiscard]] AlVal xa_air_sroa_traps_cold_p(auto blocks, auto b, auto nb) {
  if (b >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    if ((!al_is_null(term)) &&
      al_equal(al_str(xa_air_term_op(term)), "trap") &&
      (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))))) {
      return nullptr;
    } else {
      return xa_air_sroa_traps_cold_p(blocks, al_fx_add(b, int64_t{1}), nb);
    }
  }
}

/// True when some block returns a record it allocates itself (`l.tag`, `h.vec.new` or `h.cons` result).
[[nodiscard]] AlVal xa_air_sroa_returns_fresh_p(auto blocks, auto b, auto nb) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    const auto v = al_if(((!al_is_null(term)) && al_equal(al_str(xa_air_term_op(term)), "ret")), [&]() { return xa_air_sroa_vname(al_head(xa_air_term_args(term))); }, [&]() { return nullptr; });
    const auto insts = xa_air_blk_insts(blk);
    if ((!al_is_null(v)) &&
      al_truthy(xa_air_sroa_defined_fresh_p(insts, int64_t{0}, al_len(insts), v))) {
      return true;
    } else {
      return xa_air_sroa_returns_fresh_p(blocks, al_fx_add(b, int64_t{1}), nb);
    }
  }
}

/// True when `insts` define `v` by a fresh-record instruction.
[[nodiscard]] AlVal xa_air_sroa_defined_fresh_p(auto insts, auto i, auto n, auto v) {
  if (i >= n) {
    return nullptr;
  } else if (al_equal(xa_air_sroa_dst1(al_vec_ref(insts, i)), v)) {
    const auto op = al_str(xa_air_inst_op(al_vec_ref(insts, i)));
    return (al_equal(op, "l.tag") || al_equal(op, "h.vec.new") || al_equal(op, "h.cons"));
  } else {
    return xa_air_sroa_defined_fresh_p(insts, al_fx_add(i, int64_t{1}), n, v);
  }
}

/// Runtime routines an AIR-H inline candidate may call: the leaf FFI whitelist, plus, for an `-O2` callee (`rt-ok`),
/// the scalar boxing/unboxing and checked-read slow paths of typed struct constructors and accessors.
[[nodiscard]] AlVal xa_air_opt_sroa_inl_rt_p(auto rt_name, auto data_kinds) {
  return al_or(
    xa_air_opt_h_inline_leaf_rt_p(rt_name),
    [&]() -> AlVal {
      return al_and(
        (!(al_is_null(al_get(data_kinds, al_sym("rt-ok"))))),
        [&]() -> AlVal {
          return al_or(
            xa_word_rt_bitop_p(rt_name),
            [&]() -> AlVal {
              return al_or(
                xa_word_rt_fix_p(rt_name),
                [&]() -> AlVal {
                  return al_or(
                    xa_word_u64_rt_p(rt_name),
                    [&]() -> AlVal {
                      return (al_equal(rt_name, "rt_val_to_raw_i64") ||
                        al_equal(rt_name, "rt_i64_to_val") ||
                        al_equal(rt_name, "rt_b_vec_ref") ||
                        al_equal(rt_name, "rt_b_f64") ||
                        al_equal(rt_name, "rt_b_f64_i64") ||
                        al_equal(rt_name, "rt_f64_from_i64_u") ||
                        al_equal(rt_name, "rt_b_f64_add") ||
                        al_equal(rt_name, "rt_b_f64_sub") ||
                        al_equal(rt_name, "rt_b_f64_mul") ||
                        al_equal(rt_name, "rt_b_f64_div") ||
                        al_equal(rt_name, "rt_b_f64_lt") ||
                        al_equal(rt_name, "rt_b_f64_gt") ||
                        al_equal(rt_name, "rt_b_f64_eq") ||
                        al_equal(rt_name, "rt_b_f64_sqrt") ||
                        al_equal(rt_name, "rt_b_f64_floor") ||
                        al_equal(rt_name, "rt_b_f64_ceil") ||
                        al_equal(rt_name, "rt_b_f64_trunc") ||
                        al_equal(rt_name, "rt_b_f64_to_int") ||
                        al_equal(rt_name, "rt_b_f64_to_bits") ||
                        al_equal(rt_name, "rt_b_bits_to_f64") ||
                        al_equal(rt_name, "rt_b_f64_vec_ref") ||
                        al_equal(rt_name, "rt_b_f32_vec_ref") ||
                        al_equal(rt_name, "rt_b_i64_vec_ref") ||
                        al_equal(rt_name, "rt_b_i32_vec_ref") ||
                        al_equal(rt_name, "rt_b_u8_vec_ref") ||
                        al_equal(rt_name, "rt_fbip_i64_vec_set") ||
                        al_equal(rt_name, "rt_fbip_f64_vec_set") ||
                        al_equal(rt_name, "rt_fbip_i32_vec_set") ||
                        al_equal(rt_name, "rt_fbip_f32_vec_set") ||
                        al_equal(rt_name, "rt_fbip_u8_vec_set"));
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

/// Per-function `-O2` entry with the module data kinds `dk` (or nil): SROA rounds, then f64 box forwarding, on
/// `loop-opt` functions; other functions (the runtime, `-O1` code) are returned unchanged.
[[nodiscard]] AlVal xa_air_opt_sroa_fn_dk(auto fn, auto dk) {
  if (al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt"))) {
    return xa_air_sroa_bx_fn(xa_air_sroa_fn_loop(fn, int64_t{6}, nullptr), dk);
  } else {
    return fn;
  }
}

/// Optimizes an isolated function (after `-O2` SROA and f64 box forwarding with the module data kinds `dk`, the
/// H-to-L data-kind table its caller lowers with). A `loop-opt` function whose cleaned-up CFG then threads a constant
/// tag dispatch (`xa-air-sroa-tt-clean`) runs SROA, box forwarding and the AIR-H pipeline once more on the result.
[[nodiscard]] AlVal xa_air_opt_h_fn_dk(auto fn, auto dk) {
  return xa_air_opt_h_fn_dk_lit(fn, dk, nullptr);
}

/// `xa-air-opt-h-fn-dk` with the module's literal vectors `literals` for AIR-H constant folding (the module optimizer
/// `xa-air-opt-h-mod-opts`, so `--emit-air-l` shows the code native lowering emits). A function the W13-C certifier
/// already finalized (`h-final`) is returned unchanged, so the certified AIR-H text is exactly what H2L lowers.
[[nodiscard]] AlVal xa_air_opt_h_fn_dk_lit(auto fn, auto dk, auto literals) {
  if (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "h-final"))) {
    return fn;
  } else {
    const auto h1 = xa_air_opt_h_fn_with_literals(xa_air_opt_sroa_fn_dk(fn, dk), literals);
    if (!(al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(h1), "loop-opt")))) {
      return h1;
    } else {
      const auto t1 = xa_air_sroa_tt_clean(h1);
      if (al_eq(t1, h1)) {
        return h1;
      } else {
        return xa_air_opt_h_fn_with_literals(xa_air_opt_sroa_fn_dk(t1, dk), literals);
      }
    }
  }
}

/// Self-test fixture functions, part 1: a raw struct read through a join, its cold slow path and its header check (all
/// replaced), the same struct returned (kept), the same struct in a function without `loop-opt` (untouched), and a
/// `vec` kind test on a raw struct (true, as H-to-L lowers it).
[[nodiscard]] AlVal xa_air_sroa_st_src_a() {
  const auto alloc = al_cat("      (= (s val) (h.const (sym __struct_pt)))\n      (= (p ptr) (l.alloc (i 32) (i 8344)))\n", "      (l.store (type val) p (i 8) s)\n      (l.store (type i64) p (i 16) a)\n", "      (l.store (type i64) p (i 24) b)\n      (= (r val) (l.tag p (i 5)))\n");
  const auto reads = al_cat("    (block j ((q val))\n      (= (k b1) (h.is (kind raw-i64-struct) q))\n      (br k ok slow))\n", "    (block ok ()\n      (= (q2 val) (h.refine q (fact (kind raw-i64-struct))))\n", "      (= (h i64) (l.load (type i64) q2 (i -5)))\n      (= (sz i64) (l.shr h (i 8)))\n", "      (= (big b1) (l.uge sz (i 32)))\n      (br big rd slow))\n", "    (block rd ()\n      (= (x i64) (l.load (type i64) q2 (i 11)))\n", "      (= (y i64) (l.load (type i64) q2 (i 19)))\n      (= (z i64) (l.add x y))\n", "      (= (zv val) (l.fix.word z))\n      (ret zv))\n", "    (block slow ()\n      (= (one val) (h.const (i 1)))\n", "      (= (e val) (call.rt (sym rt_b_vec_ref) q one))\n      (ret e)))\n");
  return al_cat("  (func sroa_raw ((a i64) (b i64)) -> (val)\n    (attrs (effects read write alloc move hp trap div) loop-opt)\n", "    (block entry ((a i64) (b i64))\n", alloc, "      (jump j r))\n", reads, "  (func sroa_noattr ((a i64) (b i64)) -> (val)\n    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((a i64) (b i64))\n", alloc, "      (jump j r))\n", reads, "  (func sroa_ret ((a i64) (b i64)) -> (val)\n    (attrs (effects read write alloc move hp trap div) loop-opt)\n", "    (block entry ((a i64) (b i64))\n", alloc, "      (ret r)))\n", "  (func sroa_vecp ((a i64) (b i64) (y val) (n val)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div) loop-opt)\n", "    (block entry ((a i64) (b i64) (y val) (n val))\n", alloc, "      (= (kv b1) (h.is (kind vec) r))\n      (br kv yes no))\n", "    (block yes ()\n      (ret y))\n    (block no ()\n      (ret n)))\n");
}

/// Self-test fixture functions, part 2: a pair forwarded through a block parameter (replaced), two pairs merged at a join
/// (replaced: an acyclic phi group) and returned from it (kept), a pair compared by identity (kept), and a tuple read by
/// constant index and length (replaced).
[[nodiscard]] AlVal xa_air_sroa_st_src_b() {
  return al_cat("  (func sroa_pair ((a val) (b val)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n", "    (block entry ((a val) (b val))\n      (= (c val) (h.cons a b))\n      (jump j c))\n", "    (block j ((d val))\n      (= (x val) (h.cdr d))\n      (ret x)))\n", "  (func sroa_merge ((a val) (b val) (f b1)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n", "    (block entry ((a val) (b val) (f b1))\n      (br f l r))\n", "    (block l ()\n      (= (c1 val) (h.cons a b))\n      (jump j c1))\n", "    (block r ()\n      (= (c2 val) (h.cons b a))\n      (jump j c2))\n", "    (block j ((d val))\n      (= (x val) (h.car d))\n      (ret x)))\n", "  (func sroa_merge_esc ((a val) (b val) (f b1)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n", "    (block entry ((a val) (b val) (f b1))\n      (br f l r))\n", "    (block l ()\n      (= (c1 val) (h.cons a b))\n      (jump j c1))\n", "    (block r ()\n      (= (c2 val) (h.cons b a))\n      (jump j c2))\n", "    (block j ((d val))\n      (ret d)))\n", "  (func sroa_eq ((a val) (b val)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n", "    (block entry ((a val) (b val))\n      (= (c val) (h.cons a b))\n      (= (e b1) (h.eq c c))\n", "      (br e y n))\n    (block y ()\n      (= (x val) (h.car c))\n      (ret x))\n", "    (block n ()\n      (ret b)))\n", "  (func sroa_vec ((a val) (b val)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n", "    (block entry ((a val) (b val))\n      (= (s val) (h.const (sym __struct_gp)))\n", "      (= (v val) (h.vec.new s a b))\n      (= (n val) (h.vec.len v))\n      (= (k val) (h.const (i 3)))\n", "      (= (ok b1) (h.fx.eq n k))\n      (br ok rd bad))\n", "    (block rd ()\n      (= (i2 val) (h.const (i 2)))\n      (= (x val) (h.vec.ref v i2))\n      (ret x))\n", "    (block bad ()\n      (ret v)))\n");
}

/// Self-test fixture functions, part 3: a pair passed as an `h.case` target argument (kept: the nested block reference
/// is an escape) and a raw struct holding a non-fixnum 64-bit literal compared by `l.eq` (replaced, never folded).
[[nodiscard]] AlVal xa_air_sroa_st_src_c() {
  return al_cat("  (func sroa_case ((a val) (b val) (x val)) -> (val)\n    (attrs (effects read alloc move hp trap div) loop-opt)\n", "    (block entry ((a val) (b val) (x val))\n      (= (c val) (h.cons a b))\n", "      (h.case x (((i 1) (t1 c))) (default (t1 c)))\n      (jump (t1 c)))\n", "    (block t1 ((p val))\n      (= (y val) (h.car p))\n      (ret y)))\n", "  (func sroa_big ((a i64) (b i64)) -> (val)\n    (attrs (effects read write alloc move hp trap div) loop-opt)\n", "    (block entry ((a i64) (b i64))\n      (= (s val) (h.const (sym __struct_pt)))\n", "      (= (p ptr) (l.alloc (i 32) (i 8344)))\n      (l.store (type val) p (i 8) s)\n", "      (l.store (type i64) p (i 16) (i 4611686018427387904))\n      (l.store (type i64) p (i 24) b)\n", "      (= (r val) (l.tag p (i 5)))\n      (= (x i64) (l.load (type i64) r (i 11)))\n", "      (= (e b1) (l.eq x (i 4611686018427387904)))\n      (br e y n))\n", "    (block y ()\n      (= (av val) (l.fix.word a))\n      (ret av))\n", "    (block n ()\n      (= (bv val) (l.fix.word b))\n      (ret bv))))\n");
}

/// Self-test fixture text allocating a raw `pt` struct `r<sfx>` from `x<sfx>` and `y<sfx>`.
[[nodiscard]] AlVal xa_air_sroa_st_pt(auto sfx) {
  return al_cat("      (= (s", sfx, " val) (h.const (sym __struct_pt)))\n      (= (p", sfx, " ptr) (l.alloc (i 32) (i 8344)))\n", "      (l.store (type val) p", sfx, " (i 8) s", sfx, ")\n      (l.store (type i64) p", sfx, " (i 16) x", sfx, ")\n", "      (l.store (type i64) p", sfx, " (i 24) y", sfx, ")\n      (= (r", sfx, " val) (l.tag p", sfx, " (i 5)))\n");
}

/// Self-test fixture functions, part 4: loop-carried phi groups. A raw `pt` struct and a pair accumulator (replaced), the
/// pair returned at loop exit (kept), two struct shapes merged around the loop (kept) and an unknown entry struct
/// (loop-versioned: only the original copy behind the failed guard allocates).
[[nodiscard]] AlVal xa_air_sroa_st_src_d() {
  const auto pt = xa_air_sroa_st_pt("1");
  const auto pt0 = xa_air_sroa_st_pt("0");
  const auto hd = al_cat("    (block hd ((q val) (k i64))\n      (= (kq b1) (h.is (kind raw-i64-struct) q))\n      (br kq ok slow))\n", "    (block ok ()\n      (= (q2 val) (h.refine q (fact (kind raw-i64-struct))))\n", "      (= (x i64) (l.load (type i64) q2 (i 11)))\n      (= (y i64) (l.load (type i64) q2 (i 19)))\n", "      (= (c b1) (l.lt k n))\n      (br c bd ex))\n", "    (block slow ()\n      (= (one val) (h.const (i 1)))\n", "      (= (e val) (call.rt (sym rt_b_vec_ref) q one))\n      (ret e))\n", "    (block ex ()\n      (= (z i64) (l.add x y))\n      (= (zv val) (l.fix.word z))\n      (ret zv))\n", "    (block bd ()\n      (= (x1 i64) (l.add x (i 1)))\n      (= (y1 i64) (l.add y k))\n");
  const auto attrs = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
  const auto cons_hd = al_cat("    (block hd ((p val) (k i64))\n      (= (x val) (h.car p))\n      (= (y val) (h.cdr p))\n", "      (= (z b1) (l.eq k (i 0)))\n      (br z ex bd))\n", "    (block bd ()\n      (= (c1 val) (h.cons y x))\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump hd c1 k1))\n");
  return al_cat("  (func phi_pt ((a i64) (n i64)) -> (val)\n", attrs, "    (block entry ((a i64) (n i64))\n", "      (= (x0 i64) (l.add a (i 0)))\n      (= (y0 i64) (l.add a (i 1)))\n", pt0, "      (jump hd r0 (i 0)))\n", hd, pt, "      (= (k1 i64) (l.add k (i 1)))\n      (jump hd r1 k1)))\n", "  (func phi_mixed ((a i64) (n i64)) -> (val)\n", attrs, "    (block entry ((a i64) (n i64))\n", "      (= (x0 i64) (l.add a (i 0)))\n      (= (y0 i64) (l.add a (i 1)))\n", pt0, "      (jump hd r0 (i 0)))\n", hd, "      (= (p2 ptr) (l.alloc (i 24) (i 6296)))\n      (l.store (type val) p2 (i 8) s0)\n", "      (l.store (type i64) p2 (i 16) y1)\n      (= (r2 val) (l.tag p2 (i 5)))\n", "      (= (k1 i64) (l.add k (i 1)))\n      (jump hd r2 k1)))\n", "  (func phi_ver ((q0 val) (n i64)) -> (val)\n", attrs, "    (block entry ((q0 val) (n i64))\n      (jump hd q0 (i 0)))\n", hd, pt, "      (= (k1 i64) (l.add k (i 1)))\n      (jump hd r1 k1)))\n", "  (func phi_cons ((a val) (b val) (n i64)) -> (val)\n", attrs, "    (block entry ((a val) (b val) (n i64))\n", "      (= (c val) (h.cons a b))\n      (jump hd c n))\n", cons_hd, "    (block ex ()\n      (ret x)))\n", "  (func phi_esc ((a val) (b val) (n i64)) -> (val)\n", attrs, "    (block entry ((a val) (b val) (n i64))\n", "      (= (c val) (h.cons a b))\n      (jump hd c n))\n", cons_hd, "    (block ex ()\n      (ret p)))\n");
}

/// Self-test fixture functions, part 5: local closures. Called through `rt_b_funcall`, through `call.clo` in a loop, by a
/// tail call and through a known higher-order function (all devirtualized and inlined), returned or stored (kept), and
/// in a function without `loop-opt` (untouched).
[[nodiscard]] AlVal xa_air_sroa_st_src_e() {
  const auto attrs = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
  return al_cat("  (func clo_lam ((x val)) -> (val)\n    (attrs (effects read trap))\n    (block entry ((x val))\n", "      (= (s val) (l.clo.self))\n      (= (cp val) (l.load (type val) s (i 36)))\n", "      (= (y val) (h.fx.add x cp))\n      (ret y)))\n", "  (func clo_ap ((f val) (x val)) -> (val)\n    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((f val) (x val))\n      (= (r val) (call.rt (sym rt_b_funcall) f x))\n      (ret r)))\n", "  (func clo_fc ((a val) (k val)) -> (val)\n", attrs, "    (block entry ((a val) (k val))\n", "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.rt (sym rt_b_funcall) c a))\n      (ret r)))\n", "  (func clo_noattr ((a val) (k val)) -> (val)\n    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((a val) (k val))\n", "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.rt (sym rt_b_funcall) c a))\n      (ret r)))\n", "  (func clo_loop ((a val) (k val) (n i64)) -> (val)\n", attrs, "    (block entry ((a val) (k val) (n i64))\n", "      (jump hd a (i 0)))\n    (block hd ((acc val) (i i64))\n      (= (z b1) (l.lt i n))\n      (br z bd ex))\n", "    (block bd ()\n      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.clo c acc) (attr pure t))\n", "      (= (i1 i64) (l.add i (i 1)))\n      (jump hd r i1))\n    (block ex ()\n      (ret acc)))\n", "  (func clo_tail ((a val) (k val)) -> (val)\n", attrs, "    (block entry ((a val) (k val))\n", "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (tailcall.clo c a (attr pure t))))\n", "  (func clo_hof ((a val) (k val)) -> (val)\n", attrs, "    (block entry ((a val) (k val))\n", "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call (sym clo_ap) c a))\n      (ret r)))\n", "  (func clo_esc ((a val) (k val)) -> (val)\n", attrs, "    (block entry ((a val) (k val))\n", "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.rt (sym rt_b_funcall) c a))\n      (ret c)))\n", "  (func clo_st ((a val) (k val)) -> (val)\n", attrs, "    (block entry ((a val) (k val))\n", "      (= (c val) (h.clo.new (sym clo_lam) k))\n      (= (r val) (call.clo c a) (attr pure t))\n      (= (p val) (h.cons r c))\n", "      (ret p)))\n");
}

/// Number of instructions with opcode `op` over all blocks of a function.
[[nodiscard]] AlVal xa_air_sroa_st_count(auto blocks, auto b, auto nb, auto op, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_sroa_st_count(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      op,
      xa_air_sroa_st_count_insts(insts, int64_t{0}, al_len(insts), op, acc)
    );
  }
}

/// Instruction walk of `xa-air-sroa-st-count`.
[[nodiscard]] AlVal xa_air_sroa_st_count_insts(auto insts, auto i, auto n, auto op, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_sroa_st_count_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      op,
      al_if(al_equal(al_str(xa_air_inst_op(al_vec_ref(insts, i))), op), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Count of opcode `op` in function `fname` of module `m` (-1 when the function is missing).
[[nodiscard]] AlVal xa_air_sroa_st_n(auto m, auto fname, auto op) {
  const auto fn = xa_air_opt_licm_st_find_fn(m, fname);
  if (al_is_null(fn)) {
    return int64_t{-1};
  } else {
    const auto bs = xa_air_fn_blocks(fn);
    return xa_air_sroa_st_count(bs, int64_t{0}, al_len(bs), op, int64_t{0});
  }
}

/// True when function `fname` of module `m` has a block named `bname`.
[[nodiscard]] AlVal xa_air_sroa_st_blk_p(auto m, auto fname, auto bname) {
  const auto fn = xa_air_opt_licm_st_find_fn(m, fname);
  return ((!al_is_null(fn)) &&
    al_has(xa_air_sroa_blkidx(
      xa_air_fn_blocks(fn),
      int64_t{0},
      al_len(xa_air_fn_blocks(fn)),
      AlMap{}
    ), bname));
}

/// Applies `xa-air-opt-sroa-fn` to every function of a module.
[[nodiscard]] AlVal xa_air_sroa_st_map(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_sroa_st_map(al_tail(fns), al_cons(xa_air_opt_sroa_fn(al_head(fns)), acc));
  }
}

/// Runs the SROA self-test: replaced fixtures lose their allocations and dead slow paths, escaping ones keep them, a
/// function without `loop-opt` is untouched, and the rewritten module passes the AIR verifier; the box-forwarding checks
/// (`xa-air-sroa-bx-selftest`) run first. Returns nil on success or the failing check names.
[[nodiscard]] AlVal xa_air_sroa_selftest() {
  const auto pr = xa_air_parse_str(al_cat("(air-module st_sroa\n", al_cat(xa_air_sroa_st_src_a(), al_cat(xa_air_sroa_st_src_b(), al_cat(xa_air_sroa_st_src_d(), al_cat(xa_air_sroa_st_src_e(), xa_air_sroa_st_src_c()))))));
  if (al_truthy(xa_air_err_p(pr))) {
    return al_list(al_cat("sroa-parse: ", al_str(al_tail(pr))));
  } else {
    const auto m0 = al_tail(pr);
    const auto fns = xa_air_sroa_st_map(xa_air_sroa_clo_fns(xa_air_mod_funcs(m0), AlMap{}), nullptr);
    const auto m = xa_air_mk_mod(xa_air_mod_name(m0), xa_air_mod_data(m0), fns, xa_air_mod_attrs(m0));
    const auto v0 = xa_air_verify_mod(m0);
    const auto v1 = xa_air_verify_mod(m);
    return xa_air_opt_licm_st_fails(
      al_list(
        xa_air_opt_licm_st_check((!al_is_null(al_head(v0))), "sroa-fixture-verify"),
        xa_air_opt_licm_st_check((!al_is_null(al_head(v1))), "sroa-out-verify"),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "sroa_raw", "l.alloc") == int64_t{0}),
          "sroa-raw-alloc-gone"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "sroa_raw", "l.store") == int64_t{0}),
          "sroa-raw-stores-gone"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "sroa_raw", "call.rt") == int64_t{0}),
          "sroa-raw-slow-path-gone"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "sroa_raw", "l.load") == int64_t{0}),
          "sroa-raw-loads-gone"
        ),
        xa_air_opt_licm_st_check(
          al_eq(xa_air_opt_licm_st_find_fn(m, "sroa_noattr"), xa_air_opt_licm_st_find_fn(m0, "sroa_noattr")),
          "sroa-no-attr-untouched"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "sroa_ret", "l.alloc") == int64_t{1}),
          "sroa-returned-kept"
        ),
        xa_air_opt_licm_st_check(
          al_and(
            (xa_air_sroa_st_n(m, "sroa_vecp", "l.alloc") == int64_t{0}),
            [&]() -> AlVal {
              return al_and(
                xa_air_sroa_st_blk_p(m, "sroa_vecp", "yes"),
                [&]() -> AlVal {
                  return (!(al_truthy(xa_air_sroa_st_blk_p(m, "sroa_vecp", "no"))));
                }
              );
            }
          ),
          "sroa-raw-struct-is-vec"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "sroa_pair", "h.cons") == int64_t{0}),
          "sroa-pair-param-replaced"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "sroa_merge", "h.cons") == int64_t{0}),
          "sroa-merged-pairs-replaced"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "sroa_merge_esc", "h.cons") == int64_t{2}),
          "sroa-merged-returned-kept"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "sroa_eq", "h.cons") == int64_t{1}),
          "sroa-identity-kept"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "sroa_vec", "h.vec.new") == int64_t{0}),
          "sroa-tuple-replaced"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "sroa_case", "h.cons") == int64_t{1}),
          "sroa-hcase-arg-kept"
        ),
        xa_air_opt_licm_st_check(
          al_and(
            (xa_air_sroa_st_n(m, "sroa_big", "l.alloc") == int64_t{0}),
            [&]() -> AlVal {
              return al_and(
                (xa_air_sroa_st_n(m, "sroa_big", "l.eq") == int64_t{1}),
                [&]() -> AlVal {
                  return al_and(
                    xa_air_sroa_st_blk_p(m, "sroa_big", "y"),
                    [&]() -> AlVal {
                      return xa_air_sroa_st_blk_p(m, "sroa_big", "n");
                    }
                  );
                }
              );
            }
          ),
          "sroa-big-imm-not-folded"
        ),
        xa_air_opt_licm_st_check(
          ((xa_air_sroa_st_n(m, "phi_pt", "l.alloc") == int64_t{0}) &&
            (xa_air_sroa_st_n(m, "phi_pt", "call.rt") == int64_t{0})),
          "sroa-phi-pt-loop-replaced"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "phi_cons", "h.cons") == int64_t{0}),
          "sroa-phi-cons-loop-replaced"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "phi_esc", "h.cons") == int64_t{2}),
          "sroa-phi-escaping-kept"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "phi_mixed", "l.alloc") == int64_t{2}),
          "sroa-phi-mixed-shape-kept"
        ),
        xa_air_opt_licm_st_check(
          ((xa_air_sroa_st_n(m, "phi_ver", "l.alloc") == int64_t{1}) &&
            (xa_air_sroa_st_n(m, "phi_ver", "h.is") == int64_t{2})),
          "sroa-phi-entry-versioned"
        ),
        xa_air_opt_licm_st_check(
          ((xa_air_sroa_st_n(m, "clo_fc", "h.clo.new") == int64_t{0}) &&
            (xa_air_sroa_st_n(m, "clo_fc", "call.rt") == int64_t{0}) &&
            (xa_air_sroa_st_n(m, "clo_fc", "h.fx.add") == int64_t{1})),
          "sroa-clo-funcall-devirt"
        ),
        xa_air_opt_licm_st_check(
          ((xa_air_sroa_st_n(m, "clo_loop", "h.clo.new") == int64_t{0}) &&
            (xa_air_sroa_st_n(m, "clo_loop", "call.clo") == int64_t{0})),
          "sroa-clo-loop-devirt"
        ),
        xa_air_opt_licm_st_check(
          ((xa_air_sroa_st_n(m, "clo_tail", "h.clo.new") == int64_t{0}) &&
            (xa_air_sroa_st_n(m, "clo_tail", "h.fx.add") == int64_t{1})),
          "sroa-clo-tail-devirt"
        ),
        xa_air_opt_licm_st_check(
          ((xa_air_sroa_st_n(m, "clo_hof", "h.clo.new") == int64_t{0}) &&
            (xa_air_sroa_st_n(m, "clo_hof", "call") == int64_t{0})),
          "sroa-clo-hof-devirt"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "clo_noattr", "h.clo.new") == int64_t{1}),
          "sroa-clo-no-attr-untouched"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "clo_esc", "h.clo.new") == int64_t{1}),
          "sroa-clo-returned-kept"
        ),
        xa_air_opt_licm_st_check(
          (xa_air_sroa_st_n(m, "clo_st", "h.clo.new") == int64_t{1}),
          "sroa-clo-stored-kept"
        )
      ),
      al_reverse(xa_air_sroa_bx_selftest())
    );
  }
}

/// Opcode string of an AIR-L instruction.
// local
[[nodiscard]] AlVal xa_air_bsw_op(auto ins) {
  const auto o = xa_air_inst_op(ins);
  if (al_is_str(o)) {
    return o;
  } else {
    return al_str(o);
  }
}

/// Single destination SSA name of an instruction when its type is `want` (or any when `want` is nil), else nil.
// local
[[nodiscard]] AlVal xa_air_bsw_dst(auto ins, auto want) {
  const auto ds = xa_air_inst_dsts(ins);
  if (al_is_pair(ds) &&
    al_is_null(al_tail(ds)) &&
    (al_is_null(want) || al_equal(al_str(xa_air_v_dst_type(al_head(ds))), want))) {
    return xa_air_v_dst_name(al_head(ds));
  } else {
    return nullptr;
  }
}

/// SSA variable name of operand `o`, or nil.
// local
[[nodiscard]] AlVal xa_air_bsw_var(auto o) {
  if (al_is_pair(o) && al_eq(xa_air_v_op_tag(o), al_sym("var"))) {
    return xa_air_v_op_arg1(o);
  } else {
    return nullptr;
  }
}

/// Integer immediate value of operand `o` (non-f64), or nil.
// local
[[nodiscard]] AlVal xa_air_bsw_imm(auto o) {
  if (al_is_pair(o) &&
    al_eq(xa_air_v_op_tag(o), al_sym("imm-i")) &&
    al_is_int(xa_air_v_op_arg1(o)) &&
    (!al_is_f64(xa_air_v_op_arg1(o)))) {
    return xa_air_v_op_arg1(o);
  } else {
    return nullptr;
  }
}

/// Map `(var . imm)` for commutative `(l.and v k)` / `(l.and k v)` instruction `ins`, else nil.
// local
[[nodiscard]] AlVal xa_air_bsw_and_vk(auto ins) {
  if (!(al_equal(xa_air_bsw_op(ins), "l.and"))) {
    return nullptr;
  } else {
    const auto as = xa_air_inst_args(ins);
    const auto v0 = al_if((xa_list_len(as) == int64_t{2}), [&]() { return xa_air_bsw_var(al_nth(int64_t{0}, as)); }, [&]() { return nullptr; });
    const auto v1 = al_if((xa_list_len(as) == int64_t{2}), [&]() { return xa_air_bsw_var(al_nth(int64_t{1}, as)); }, [&]() { return nullptr; });
    const auto k0 = al_if((xa_list_len(as) == int64_t{2}), [&]() { return xa_air_bsw_imm(al_nth(int64_t{0}, as)); }, [&]() { return nullptr; });
    const auto k1 = al_if((xa_list_len(as) == int64_t{2}), [&]() { return xa_air_bsw_imm(al_nth(int64_t{1}, as)); }, [&]() { return nullptr; });
    if ((!al_is_null(v0)) && (!al_is_null(k1))) {
      return al_cons(v0, k1);
    } else if ((!al_is_null(v1)) && (!al_is_null(k0))) {
      return al_cons(v1, k0);
    } else {
      return nullptr;
    }
  }
}

/// `(var . k)` for `(l.shl|l.shr|l.sar v k)` matching predicate `sh-ok` (0=shl, 1=shr/sar), else nil.
// local
[[nodiscard]] AlVal xa_air_bsw_sh_vk(auto ins, auto dir) {
  const auto op = xa_air_bsw_op(ins);
  if (!(al_truthy(((dir == int64_t{0}) ? al_equal(op, "l.shl") : (al_equal(op, "l.shr") || al_equal(op, "l.sar")))))) {
    return nullptr;
  } else {
    const auto as = xa_air_inst_args(ins);
    const auto v = al_if((xa_list_len(as) == int64_t{2}), [&]() { return xa_air_bsw_var(al_nth(int64_t{0}, as)); }, [&]() { return nullptr; });
    const auto k = al_if((xa_list_len(as) == int64_t{2}), [&]() { return xa_air_bsw_imm(al_nth(int64_t{1}, as)); }, [&]() { return nullptr; });
    if ((!al_is_null(v)) && (!al_is_null(k))) {
      return al_cons(v, k);
    } else {
      return nullptr;
    }
  }
}

/// Type string of SSA operand `o`, checking newly emitted `defs` before `valtbl`.
// local
[[nodiscard]] AlVal xa_air_bsw_op_ty(auto o, auto defs, auto valtbl) {
  const auto vn = xa_air_bsw_var(o);
  const auto di = al_if(al_is_null(vn), [&]() { return nullptr; }, [&]() { return al_get(defs, vn); });
  if (!al_is_null(di)) {
    return al_str(xa_air_v_dst_type(al_head(xa_air_inst_dsts(di))));
  } else {
    return al_str(xa_air_v_op_type(o, valtbl));
  }
}

/// True when SSA name `vn` is provably bounded unsigned in `[0, lim]` (bits above `lim` are zero).
// local
[[nodiscard]] AlVal xa_air_bsw_ubound_p(auto vn, auto lim, auto defs, auto valtbl) {
  const auto ins = al_get(defs, vn);
  if (al_is_null(ins)) {
    return nullptr;
  } else {
    const auto op = xa_air_bsw_op(ins);
    const auto as = xa_air_inst_args(ins);
    if (al_equal(op, "l.and")) {
      const auto vk = xa_air_bsw_and_vk(ins);
      return ((!al_is_null(vk)) && (al_tail(vk) >= int64_t{0}) && (al_tail(vk) <= lim));
    } else if (al_equal(op, "l.zext") && (xa_list_len(as) == int64_t{2})) {
      const auto st = xa_air_bsw_op_ty(al_nth(int64_t{1}, as), defs, valtbl);
      return ((al_equal(st, "i8") && (lim >= int64_t{255})) ||
        (al_equal(st, "i16") && (lim >= int64_t{65535})) ||
        (al_equal(st, "i32") && (lim >= int64_t{4294967295LL})));
    } else if (al_equal(op, "l.shl") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_equal(xa_air_bsw_imm(al_nth(int64_t{1}, as)), int64_t{3}) &&
      (!(al_is_null(xa_air_bsw_var(al_nth(int64_t{0}, as)))))) {
      return xa_air_bsw_ubound_p(
        xa_air_bsw_var(al_nth(int64_t{0}, as)),
        al_shr(lim, int64_t{3}),
        defs,
        valtbl
      );
    } else {
      return nullptr;
    }
  }
}

/// Unwrap `(l.val.bits (l.fix.word (attr tag0 t) w))` to SSA name `w`, else return `vn`.
// local
[[nodiscard]] AlVal xa_air_bsw_peel_bits(auto vn, auto defs) {
  const auto di = al_get(defs, vn);
  if ((!al_is_null(di)) &&
    al_equal(xa_air_bsw_op(di), "l.val.bits") &&
    al_is_pair(xa_air_inst_args(di))) {
    const auto fv = xa_air_bsw_var(al_head(xa_air_inst_args(di)));
    const auto fi = al_if(al_is_null(fv), [&]() { return nullptr; }, [&]() { return al_get(defs, fv); });
    if ((!al_is_null(fi)) &&
      al_equal(xa_air_bsw_op(fi), "l.fix.word") &&
      al_truthy(xa_air_opt_tags_has_p(xa_air_inst_attrs(fi), "tag0")) &&
      al_is_pair(xa_air_inst_args(fi)) &&
      (!al_is_null(xa_air_bsw_var(al_head(xa_air_inst_args(fi)))))) {
      return xa_air_bsw_var(al_head(xa_air_inst_args(fi)));
    } else {
      return vn;
    }
  } else {
    return vn;
  }
}

/// Classify a shifted+masked byte-extraction leaf `vn` into `(x-var . (kind . lane-bit))` for bswap32/bswap16
/// (kind 32=raw32, 35=tagged32, 16=raw16, 19=tagged16), or nil.
// local
[[nodiscard]] AlVal xa_air_bsw_leaf(auto vn, auto defs, auto valtbl) {
  const auto ins = al_get(defs, vn);
  if (al_is_null(ins)) {
    return nullptr;
  } else {
    const auto ak = xa_air_bsw_and_vk(ins);
    const auto sl = xa_air_bsw_sh_vk(ins, int64_t{0});
    const auto sr = xa_air_bsw_sh_vk(ins, int64_t{1});
    if (!al_is_null(sl)) {
      const auto d1 = al_get(defs, al_head(sl));
      const auto a1 = al_if(al_is_null(d1), [&]() { return nullptr; }, [&]() { return xa_air_bsw_and_vk(d1); });
      const auto k = al_tail(sl);
      const auto m = al_if(al_is_null(a1), [&]() { return int64_t{-1}; }, [&]() { return al_tail(a1); });
      if (al_is_null(a1)) {
        return nullptr;
      } else if ((k == int64_t{24}) && al_equal(m, int64_t{255})) {
        return al_cons(al_head(a1), al_cons(int64_t{32}, int64_t{1}));
      } else if ((k == int64_t{8}) && al_equal(m, int64_t{65280})) {
        return al_cons(al_head(a1), al_cons(int64_t{32}, int64_t{2}));
      } else if ((k == int64_t{24}) && al_equal(m, int64_t{2040})) {
        return al_cons(al_head(a1), al_cons(int64_t{35}, int64_t{1}));
      } else if ((k == int64_t{8}) && al_equal(m, int64_t{522240})) {
        return al_cons(al_head(a1), al_cons(int64_t{35}, int64_t{2}));
      } else if ((k == int64_t{8}) && al_equal(m, int64_t{255})) {
        return al_cons(al_head(a1), al_cons(int64_t{16}, int64_t{1}));
      } else if ((k == int64_t{8}) && al_equal(m, int64_t{2040})) {
        return al_cons(al_head(a1), al_cons(int64_t{19}, int64_t{1}));
      } else {
        return nullptr;
      }
    } else if (!al_is_null(sr)) {
      const auto d1 = al_get(defs, al_head(sr));
      const auto a1 = al_if(al_is_null(d1), [&]() { return nullptr; }, [&]() { return xa_air_bsw_and_vk(d1); });
      const auto k = al_tail(sr);
      const auto m = al_if(al_is_null(a1), [&]() { return int64_t{-1}; }, [&]() { return al_tail(a1); });
      if ((!al_is_null(a1)) && (k == int64_t{8}) && al_equal(m, int64_t{16711680})) {
        return al_cons(al_head(a1), al_cons(int64_t{32}, int64_t{4}));
      } else if ((!al_is_null(a1)) && (k == int64_t{24}) && al_equal(m, int64_t{4278190080LL})) {
        return al_cons(al_head(a1), al_cons(int64_t{32}, int64_t{8}));
      } else if ((!al_is_null(a1)) && (k == int64_t{8}) && al_equal(m, int64_t{133693440})) {
        return al_cons(al_head(a1), al_cons(int64_t{35}, int64_t{4}));
      } else if ((!al_is_null(a1)) && (k == int64_t{24}) && al_equal(m, int64_t{34225520640LL})) {
        return al_cons(al_head(a1), al_cons(int64_t{35}, int64_t{8}));
      } else if ((!al_is_null(a1)) && (k == int64_t{8}) && al_equal(m, int64_t{65280})) {
        return al_cons(al_head(a1), al_cons(int64_t{16}, int64_t{2}));
      } else if ((!al_is_null(a1)) && (k == int64_t{8}) && al_equal(m, int64_t{522240})) {
        return al_cons(al_head(a1), al_cons(int64_t{19}, int64_t{2}));
      } else if ((k == int64_t{24}) &&
        al_truthy(xa_air_bsw_ubound_p(al_head(sr), int64_t{4294967295LL}, defs, valtbl))) {
        return al_cons(al_head(sr), al_cons(int64_t{32}, int64_t{8}));
      } else if ((k == int64_t{8}) &&
        al_truthy(xa_air_bsw_ubound_p(al_head(sr), int64_t{65535}, defs, valtbl))) {
        return al_cons(al_head(sr), al_cons(int64_t{16}, int64_t{2}));
      } else {
        return nullptr;
      }
    } else if (!al_is_null(ak)) {
      const auto d1 = al_get(defs, al_head(ak));
      const auto s0 = al_if(al_is_null(d1), [&]() { return nullptr; }, [&]() { return xa_air_bsw_sh_vk(d1, int64_t{0}); });
      const auto s1 = al_if(al_is_null(d1), [&]() { return nullptr; }, [&]() { return xa_air_bsw_sh_vk(d1, int64_t{1}); });
      const auto m = al_tail(ak);
      if ((!al_is_null(s0)) && (al_tail(s0) == int64_t{24}) && al_equal(m, int64_t{4278190080LL})) {
        return al_cons(al_head(s0), al_cons(int64_t{32}, int64_t{1}));
      } else if ((!al_is_null(s0)) && (al_tail(s0) == int64_t{8}) && al_equal(m, int64_t{16711680})) {
        return al_cons(al_head(s0), al_cons(int64_t{32}, int64_t{2}));
      } else if ((!al_is_null(s0)) && (al_tail(s0) == int64_t{24}) && al_equal(m, int64_t{34225520640LL})) {
        return al_cons(al_head(s0), al_cons(int64_t{35}, int64_t{1}));
      } else if ((!al_is_null(s0)) && (al_tail(s0) == int64_t{8}) && al_equal(m, int64_t{133693440})) {
        return al_cons(al_head(s0), al_cons(int64_t{35}, int64_t{2}));
      } else if ((!al_is_null(s0)) && (al_tail(s0) == int64_t{8}) && al_equal(m, int64_t{65280})) {
        return al_cons(al_head(s0), al_cons(int64_t{16}, int64_t{1}));
      } else if ((!al_is_null(s0)) && (al_tail(s0) == int64_t{8}) && al_equal(m, int64_t{522240})) {
        return al_cons(al_head(s0), al_cons(int64_t{19}, int64_t{1}));
      } else if ((!al_is_null(s1)) && (al_tail(s1) == int64_t{8}) && al_equal(m, int64_t{65280})) {
        return al_cons(al_head(s1), al_cons(int64_t{32}, int64_t{4}));
      } else if ((!al_is_null(s1)) && (al_tail(s1) == int64_t{24}) && al_equal(m, int64_t{255})) {
        return al_cons(al_head(s1), al_cons(int64_t{32}, int64_t{8}));
      } else if ((!al_is_null(s1)) && (al_tail(s1) == int64_t{8}) && al_equal(m, int64_t{522240})) {
        return al_cons(al_head(s1), al_cons(int64_t{35}, int64_t{4}));
      } else if ((!al_is_null(s1)) && (al_tail(s1) == int64_t{24}) && al_equal(m, int64_t{2040})) {
        return al_cons(al_head(s1), al_cons(int64_t{35}, int64_t{8}));
      } else if ((!al_is_null(s1)) && (al_tail(s1) == int64_t{8}) && al_equal(m, int64_t{255})) {
        return al_cons(al_head(s1), al_cons(int64_t{16}, int64_t{2}));
      } else if ((!al_is_null(s1)) && (al_tail(s1) == int64_t{8}) && al_equal(m, int64_t{2040})) {
        return al_cons(al_head(s1), al_cons(int64_t{19}, int64_t{2}));
      } else if ((!al_is_null(s1)) &&
        (al_tail(s1) == int64_t{24}) &&
        al_equal(m, int64_t{-8}) &&
        al_truthy(xa_air_bsw_ubound_p(al_head(s1), int64_t{34359738360LL}, defs, valtbl))) {
        return al_cons(al_head(s1), al_cons(int64_t{35}, int64_t{8}));
      } else if ((!al_is_null(s1)) &&
        (al_tail(s1) == int64_t{8}) &&
        al_equal(m, int64_t{-8}) &&
        al_truthy(xa_air_bsw_ubound_p(al_head(s1), int64_t{524280}, defs, valtbl))) {
        return al_cons(al_head(s1), al_cons(int64_t{19}, int64_t{2}));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Flatten an `l.or`/`l.xor` tree (worklist `wl`) into up to 4 leaf variable names, or nil if deeper/non-var.
// local
[[nodiscard]] AlVal xa_air_bsw_flat(auto wl, auto defs, auto acc, int64_t n) {
  if (n > int64_t{4}) {
    return nullptr;
  } else if (al_is_null(wl)) {
    return acc;
  } else {
    const auto vn = xa_air_bsw_var(al_head(wl));
    const auto ins = al_if(al_is_null(vn), [&]() { return nullptr; }, [&]() { return al_get(defs, vn); });
    const auto op = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return xa_air_bsw_op(ins); });
    const auto as = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
    if (al_is_null(vn)) {
      return nullptr;
    } else if ((al_equal(op, "l.or") || al_equal(op, "l.xor")) && (xa_list_len(as) == int64_t{2})) {
      return xa_air_bsw_flat(
        al_cons(al_nth(int64_t{0}, as), al_cons(al_nth(int64_t{1}, as), al_tail(wl))),
        defs,
        acc,
        n
      );
    } else {
      return xa_air_bsw_flat(al_tail(wl), defs, al_cons(vn, acc), al_fx_add(n, int64_t{1}));
    }
  }
}

/// Match flattened leaves `ls` as one complete bswap32 (4 lanes) or bswap16 (2 lanes) over one `x`: `(x . kind)` or nil.
// local
[[nodiscard]] AlVal xa_air_bsw_check_leaves(auto ls, auto defs, auto valtbl, auto x, int64_t kd, int64_t mask) {
  if (al_is_null(ls)) {
    if ((((kd == int64_t{32}) || (kd == int64_t{35})) && (mask == int64_t{15})) ||
      (((kd == int64_t{16}) || (kd == int64_t{19})) && (mask == int64_t{3}))) {
      return al_cons(x, kd);
    } else {
      return nullptr;
    }
  } else {
    const auto lf = xa_air_bsw_leaf(al_head(ls), defs, valtbl);
    if (al_is_null(lf)) {
      return nullptr;
    } else {
      const auto lx = al_head(lf);
      const auto lk = al_head(al_tail(lf));
      const auto lb = al_tail(al_tail(lf));
      if (((!al_is_null(x)) && (!(al_equal(lx, x)))) ||
        ((kd > int64_t{0}) && (!(lk == kd))) ||
        (!((mask & lb) == int64_t{0}))) {
        return nullptr;
      } else {
        return xa_air_bsw_check_leaves(al_tail(ls), defs, valtbl, lx, lk, (mask | lb));
      }
    }
  }
}

/// Fresh SSA name `bsw_<n>` absent from `valtbl`, returning `(name . next-id)`.
// local
[[nodiscard]] AlVal xa_air_bsw_fresh(int64_t nid, auto valtbl) {
  const auto nm = al_cat("bsw_", al_str(nid));
  if (al_has(valtbl, nm)) {
    return xa_air_bsw_fresh(al_fx_add(nid, int64_t{1}), valtbl);
  } else {
    return al_cons(nm, al_fx_add(nid, int64_t{1}));
  }
}

/// Emit the `l.bswap` instruction sequence replacing SWAR root `dst` (`(x . kd)`): `(rev-insts . next-id)`.
// local
[[nodiscard]] AlVal xa_air_bsw_emit(auto dst, auto x, int64_t kd, auto src, int64_t nid, auto valtbl) {
  const auto tag_p = ((kd == int64_t{35}) || (kd == int64_t{19}));
  const auto mty = (((kd == int64_t{32}) || (kd == int64_t{35})) ? "i32" : "i16");
  const auto r0 = al_if(al_truthy(tag_p), [&]() { return xa_air_bsw_fresh(nid, valtbl); }, [&]() { return al_cons(x, nid); });
  const auto r1 = xa_air_bsw_fresh(al_tail(r0), valtbl);
  const auto r2 = xa_air_bsw_fresh(al_tail(r1), valtbl);
  const auto r3 = al_if(al_truthy(tag_p), [&]() { return xa_air_bsw_fresh(al_tail(r2), valtbl); }, [&]() { return al_cons(dst, al_tail(r2)); });
  const auto i_sar = [&]() -> AlVal {
    if (al_truthy(tag_p)) {
      return al_list(
        xa_air_mk_inst(
          al_list(al_list(al_head(r0), "i64")),
          "l.sar",
          al_list(al_list(al_sym("var"), x), al_list(al_sym("imm-i"), int64_t{3})),
          nullptr,
          src,
          nullptr
        )
      );
    } else {
      return nullptr;
    }
  }();
  const auto i_tr = xa_air_mk_inst(
    al_list(al_list(al_head(r1), mty)),
    "l.trunc",
    al_list(al_list(al_sym("imm-type"), mty), al_list(al_sym("var"), al_head(r0))),
    nullptr,
    src,
    nullptr
  );
  const auto i_bs = xa_air_mk_inst(
    al_list(al_list(al_head(r2), mty)),
    "l.bswap",
    al_list(al_list(al_sym("var"), al_head(r1))),
    nullptr,
    src,
    nullptr
  );
  const auto i_zx = xa_air_mk_inst(
    al_list(al_list(al_head(r3), "i64")),
    "l.zext",
    al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), al_head(r2))),
    nullptr,
    src,
    nullptr
  );
  const auto i_sh = [&]() -> AlVal {
    if (al_truthy(tag_p)) {
      return al_list(
        xa_air_mk_inst(
          al_list(al_list(dst, "i64")),
          "l.shl",
          al_list(al_list(al_sym("var"), al_head(r3)), al_list(al_sym("imm-i"), int64_t{3})),
          nullptr,
          src,
          nullptr
        )
      );
    } else {
      return nullptr;
    }
  }();
  return al_cons(al_append(al_reverse(i_sh), al_cons(i_zx, al_cons(i_bs, al_cons(i_tr, i_sar)))), al_tail(r3));
}

/// Collect single-dst `i64`/`i32`/`i16` instruction definitions across all blocks and detect any `l.or`/`l.xor` candidate.
// local
[[nodiscard]] AlVal xa_air_bsw_scan_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto defs, auto has_cand) {
  if (b >= nb) {
    return al_cons(defs, has_cand);
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto r = xa_air_bsw_scan_insts(insts, int64_t{0}, al_len(insts), defs, has_cand);
    return xa_air_bsw_scan_blks(blocks, al_fx_add(b, int64_t{1}), nb, al_head(r), al_tail(r));
  }
}

/// Scan one block's instructions for `xa-air-bsw-scan-blks`.
// local
[[nodiscard]] AlVal xa_air_bsw_scan_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto defs, auto has_cand) {
  if (i >= n) {
    return al_cons(defs, has_cand);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto d = xa_air_bsw_dst(ins, nullptr);
    const auto op = xa_air_bsw_op(ins);
    return xa_air_bsw_scan_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_is_null(d), [&]() { return defs; }, [&]() { return al_put(defs, d, ins); }),
      al_or(
        has_cand,
        [&]() -> AlVal {
          return ((!al_is_null(d)) &&
            (al_equal(op, "l.or") ||
              al_equal(op, "l.xor") ||
              al_equal(op, "l.trunc") ||
              al_equal(op, "l.sar")));
        }
      )
    );
  }
}

/// Rewrite SWAR bswap32/bswap16 trees and narrow `(sar (shl (zext x) 3) 3)` / `(trunc (zext x))` round-trips in one block.
// local
[[nodiscard]] AlVal xa_air_bsw_rw_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto defs, auto valtbl, int64_t nid, auto sub, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }),
      defs,
      nid,
      sub,
      chg
    );
  } else {
    const auto ins0 = al_vec_ref(insts, i);
    const auto ins = al_if((al_len(sub) == int64_t{0}), [&]() { return ins0; }, [&]() { return xa_air_opt_subst_inst(ins0, sub); });
    const auto op = xa_air_bsw_op(ins);
    const auto as = xa_air_inst_args(ins);
    const auto d = xa_air_bsw_dst(ins, nullptr);
    const auto dty = al_if(al_is_null(d), [&]() { return ""; }, [&]() { return al_str(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins)))); });
    if ((!al_is_null(d)) &&
      al_equal(dty, "i64") &&
      (al_equal(op, "l.or") || al_equal(op, "l.xor")) &&
      (xa_list_len(as) == int64_t{2})) {
      const auto ls = xa_air_bsw_flat(as, defs, nullptr, int64_t{0});
      const auto m = al_if((al_is_null(ls) || (!((xa_list_len(ls) == int64_t{4}) || (xa_list_len(ls) == int64_t{2})))), [&]() { return nullptr; }, [&]() { return xa_air_bsw_check_leaves(ls, defs, valtbl, nullptr, int64_t{0}, int64_t{0}); });
      if (al_is_null(m)) {
        return xa_air_bsw_rw_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          al_put(defs, d, ins),
          valtbl,
          nid,
          sub,
          al_cons(ins, acc),
          al_or(chg, [&]() -> AlVal { return (!(al_eq(ins, ins0))); })
        );
      } else {
        const auto em = xa_air_bsw_emit(d, al_head(m), al_tail(m), xa_air_inst_src(ins), nid, valtbl);
        const auto d1 = xa_air_bsw_put_list(al_head(em), defs);
        return xa_air_bsw_rw_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          d1,
          valtbl,
          al_tail(em),
          sub,
          xa_append_fast(al_head(em), acc),
          true
        );
      }
    } else if ((!al_is_null(d)) &&
      al_equal(op, "l.sar") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_equal(xa_air_bsw_imm(al_nth(int64_t{1}, as)), int64_t{3}) &&
      (!(al_is_null(xa_air_bsw_var(al_nth(int64_t{0}, as)))))) {
      const auto di = al_get(defs, xa_air_bsw_peel_bits(xa_air_bsw_var(al_nth(int64_t{0}, as)), defs));
      const auto sh = al_if(al_is_null(di), [&]() { return nullptr; }, [&]() { return xa_air_bsw_sh_vk(di, int64_t{0}); });
      const auto zv = al_if(((!al_is_null(sh)) && (al_tail(sh) == int64_t{3})), [&]() { return al_head(sh); }, [&]() { return nullptr; });
      const auto zi = al_if(al_is_null(zv), [&]() { return nullptr; }, [&]() { return al_get(defs, zv); });
      if ((!al_is_null(zi)) &&
        al_equal(xa_air_bsw_op(zi), "l.zext") &&
        al_truthy(xa_air_bsw_ubound_p(zv, int64_t{4294967295LL}, defs, valtbl))) {
        return xa_air_bsw_rw_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          defs,
          valtbl,
          nid,
          al_put(sub, d, al_list(al_sym("var"), zv)),
          acc,
          true
        );
      } else {
        return xa_air_bsw_rw_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          al_put(defs, d, ins),
          valtbl,
          nid,
          sub,
          al_cons(ins, acc),
          al_or(chg, [&]() -> AlVal { return (!(al_eq(ins, ins0))); })
        );
      }
    } else if ((!al_is_null(d)) &&
      al_equal(op, "l.trunc") &&
      (xa_list_len(as) == int64_t{2}) &&
      (!(al_is_null(xa_air_bsw_var(al_nth(int64_t{1}, as)))))) {
      const auto zi = al_get(defs, xa_air_bsw_var(al_nth(int64_t{1}, as)));
      const auto zas = al_if(((!al_is_null(zi)) && al_equal(xa_air_bsw_op(zi), "l.zext")), [&]() { return xa_air_inst_args(zi); }, [&]() { return nullptr; });
      const auto xv = al_if((al_is_pair(zas) && (xa_list_len(zas) == int64_t{2})), [&]() { return xa_air_bsw_var(al_nth(int64_t{1}, zas)); }, [&]() { return nullptr; });
      const auto xdi = al_if(al_is_null(xv), [&]() { return nullptr; }, [&]() { return al_get(defs, xv); });
      const auto xty = [&]() -> AlVal {
        if (al_is_null(xv)) {
          return "";
        } else if (!al_is_null(xdi)) {
          return al_str(xa_air_v_dst_type(al_head(xa_air_inst_dsts(xdi))));
        } else {
          return al_str(xa_air_v_op_type(al_list(al_sym("var"), xv), valtbl));
        }
      }();
      if ((!al_is_null(xv)) && al_equal(xty, dty)) {
        return xa_air_bsw_rw_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          defs,
          valtbl,
          nid,
          al_put(sub, d, al_list(al_sym("var"), xv)),
          acc,
          true
        );
      } else {
        return xa_air_bsw_rw_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          al_put(defs, d, ins),
          valtbl,
          nid,
          sub,
          al_cons(ins, acc),
          al_or(chg, [&]() -> AlVal { return (!(al_eq(ins, ins0))); })
        );
      }
    } else {
      return xa_air_bsw_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_if(al_is_null(d), [&]() { return defs; }, [&]() { return al_put(defs, d, ins); }),
        valtbl,
        nid,
        sub,
        al_cons(ins, acc),
        al_or(chg, [&]() -> AlVal { return (!(al_eq(ins, ins0))); })
      );
    }
  }
}

/// Add instructions in list `xs` into `defs` by their single destination name.
// local
[[nodiscard]] AlVal xa_air_bsw_put_list(auto xs, auto defs) {
  if (al_is_null(xs)) {
    return defs;
  } else {
    const auto d = xa_air_bsw_dst(al_head(xs), nullptr);
    return xa_air_bsw_put_list(
      al_tail(xs),
      al_if(al_is_null(d), [&]() { return defs; }, [&]() { return al_put(defs, d, al_head(xs)); })
    );
  }
}

/// Rewrite all blocks of `blocks` in order for `xa-air-opt-l-bswap-fn`.
// local
[[nodiscard]] AlVal xa_air_bsw_rw_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto defs, auto valtbl, int64_t nid, auto sub, auto acc, auto chg) {
  if (b >= nb) {
    return al_list(al_reverse(acc), sub, chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto r = xa_air_bsw_rw_insts(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      defs,
      valtbl,
      nid,
      sub,
      nullptr,
      nullptr
    );
    const auto ni = al_nth(int64_t{0}, r);
    const auto tm0 = xa_air_blk_term(blk);
    const auto tm = al_if((al_is_null(tm0) || (al_len(al_nth(int64_t{3}, r)) == int64_t{0})), [&]() { return tm0; }, [&]() { return xa_air_opt_subst_term(tm0, al_nth(int64_t{3}, r)); });
    const auto bchg = al_or(al_nth(int64_t{4}, r), [&]() -> AlVal { return (!(al_eq(tm, tm0))); });
    const auto nbk = [&]() -> AlVal {
      if (al_truthy(bchg)) {
        return xa_air_mk_blk(
          xa_air_blk_id(blk),
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          ni,
          tm,
          xa_air_blk_attrs(blk)
        );
      } else {
        return blk;
      }
    }();
    return xa_air_bsw_rw_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_nth(int64_t{1}, r),
      valtbl,
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r),
      al_cons(nbk, acc),
      al_or(chg, [&]() -> AlVal { return bchg; })
    );
  }
}

/// Recognize tagged/untagged SWAR bswap32 and bswap16 byte-reversal trees into `l.bswap` and fold narrow round-trips.
[[nodiscard]] AlVal xa_air_opt_l_bswap_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  if (nb == int64_t{0}) {
    return fn;
  } else {
    const auto sc = xa_air_bsw_scan_blks(blocks, int64_t{0}, nb, AlMap{}, nullptr);
    if (!al_truthy(al_tail(sc))) {
      return fn;
    } else {
      const auto valtbl = xa_air_fn_valtbl(fn);
      const auto r = xa_air_bsw_rw_blks(
        blocks,
        int64_t{0},
        nb,
        al_head(sc),
        valtbl,
        int64_t{0},
        AlMap{},
        nullptr,
        nullptr
      );
      if (!(al_truthy(al_nth(int64_t{2}, r)))) {
        return fn;
      } else {
        const auto bv0 = xa_air_list_to_vec(al_nth(int64_t{0}, r));
        const auto bv = al_if((al_len(al_nth(int64_t{1}, r)) == int64_t{0}), [&]() { return bv0; }, [&]() { return xa_air_opt_apply_subst_blks(bv0, int64_t{0}, nb, al_nth(int64_t{1}, r), nullptr); });
        return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, bv));
      }
    }
  }
}

/// Keep GC-/call-invariant dom-prop `ptr-m` keys across calls and merges (incl. immutable length & `ult` facts).
[[nodiscard]] AlVal xa_air_opt_dp_keep_ptr_inv2(auto ptr_m) {
  return al_map_fold([=](auto out, auto k, auto v) -> AlVal {
    if (al_is_str(k) &&
      (((al_len(k) >= int64_t{5}) &&
          (al_string_eq_at(k, int64_t{0}, "s104:") ||
            al_string_eq_at(k, int64_t{0}, "shl3:") ||
            al_string_eq_at(k, int64_t{0}, "ub8v:"))) ||
        ((al_len(k) >= int64_t{4}) &&
          (al_string_eq_at(k, int64_t{0}, "ref:") ||
            al_string_eq_at(k, int64_t{0}, "ls3:") ||
            al_string_eq_at(k, int64_t{0}, "lb8:") ||
            al_string_eq_at(k, int64_t{0}, "lbv:") ||
            al_string_eq_at(k, int64_t{0}, "ubv:"))) ||
        ((al_len(k) >= int64_t{3}) &&
          (al_string_eq_at(k, int64_t{0}, "lv:") ||
            al_string_eq_at(k, int64_t{0}, "lb:") ||
            al_string_eq_at(k, int64_t{0}, "ul:") ||
            al_string_eq_at(k, int64_t{0}, "um:") ||
            al_string_eq_at(k, int64_t{0}, "ak:"))))) {
      return al_put(out, k, v);
    } else {
      return out;
    }
  }, AlMap{}, ptr_m);
}

/// Track immutable string/packed-vec length (`lv:`/`ls3:`/`lb:`/`lb8:`/`lbv:`), derived bounds (`ubv:`/`ub8v:`), and `ak:`.
[[nodiscard]] AlVal xa_air_opt_dp_track_rel(auto d0, auto dty, auto op, auto args, auto valtbl, auto ptr_m) {
  if (al_equal(dty, "val") &&
    al_equal(op, "l.fix.word") &&
    al_is_pair(args) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
    const auto h = al_get(ptr_m, al_cat("lb8:", xa_air_v_op_arg1(al_head(args))));
    if (al_is_null(h)) {
      return ptr_m;
    } else {
      return al_put(ptr_m, al_cat("lbv:", d0), h);
    }
  } else if (!(al_equal(dty, "i64"))) {
    return ptr_m;
  } else if (al_equal(op, "l.load") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_pair(al_tail(al_tail(args))) &&
    al_eq(xa_air_v_op_tag(al_head(al_tail(args))), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("imm-i"))) {
    const auto v = xa_air_v_op_arg1(al_head(al_tail(args)));
    const auto rv = xa_air_opt_dp_ref_get(v, ptr_m);
    const auto off = xa_air_v_op_arg1(al_nth(int64_t{2}, args));
    if (al_truthy(xa_air_opt_licm_vec_len_args_p(args, valtbl)) ||
      (al_equal(off, int64_t{3}) &&
        (al_has(ptr_m, al_cat("s104:", v)) || al_has(ptr_m, al_cat("s104:", rv))))) {
      return al_put(al_put(ptr_m, al_cat("lv:", d0), rv), al_cat("lb:", d0), al_cons(rv, int64_t{0}));
    } else {
      return ptr_m;
    }
  } else if (al_equal(op, "l.val.bits") &&
    al_is_pair(args) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
    const auto h = al_get(ptr_m, al_cat("lbv:", xa_air_v_op_arg1(al_head(args))));
    if (al_is_null(h)) {
      return ptr_m;
    } else {
      return al_put(ptr_m, al_cat("lb8:", d0), h);
    }
  } else if (al_equal(op, "l.shl") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    al_equal(al_head(al_tail(args)), sexp(al_sym("imm-i"), int64_t{3}))) {
    const auto rv = al_get(ptr_m, al_cat("lv:", xa_air_v_op_arg1(al_head(args))));
    if (al_is_null(rv)) {
      return ptr_m;
    } else {
      return al_put(al_put(ptr_m, al_cat("ls3:", d0), rv), al_cat("lb8:", d0), al_cons(rv, int64_t{0}));
    }
  } else if (al_equal(op, "l.sar") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    al_equal(al_head(al_tail(args)), sexp(al_sym("imm-i"), int64_t{3}))) {
    const auto u = al_get(ptr_m, al_cat("ub8v:", xa_air_v_op_arg1(al_head(args))));
    if (al_is_null(u)) {
      return ptr_m;
    } else {
      return al_put(ptr_m, al_cat("ubv:", d0), u);
    }
  } else if ((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args))) {
    const auto a0 = al_head(args);
    const auto a1 = al_head(al_tail(args));
    const auto sub_p = al_equal(op, "l.sub");
    const auto v0 = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) && al_eq(xa_air_v_op_tag(a1), al_sym("imm-i"))) {
        return al_cons(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1));
      } else if ((!al_truthy(sub_p)) &&
        al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(a0), al_sym("imm-i"))) {
        return al_cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0));
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(v0) ||
      (!al_truthy(xa_air_opt_kb_word_p(al_tail(v0)))) ||
      (al_tail(v0) == int64_t{-9223372036854775807LL-1})) {
      return ptr_m;
    } else {
      const auto bn = al_head(v0);
      const auto d = al_if(al_truthy(sub_p), [&]() { return (int64_t{0} - al_tail(v0)); }, [&]() { return al_tail(v0); });
      const auto p1 = al_if(((d >= int64_t{1}) && (d <= int64_t{64})), [&]() { return al_put(ptr_m, al_cat("ak:", d0), al_cons(bn, d)); }, [&]() { return ptr_m; });
      const auto lv = al_get(ptr_m, al_cat("lv:", bn));
      const auto ls3 = al_get(ptr_m, al_cat("ls3:", bn));
      const auto ub = al_get(ptr_m, al_cat("ubv:", bn));
      const auto p2 = al_if(((!al_is_null(lv)) && (d >= int64_t{-64}) && (d <= int64_t{0})), [&]() { return al_put(p1, al_cat("lb:", d0), al_cons(lv, (int64_t{0} - d))); }, [&]() { return p1; });
      const auto p3 = [&]() -> AlVal {
        if ((!al_is_null(ls3)) &&
          (d >= int64_t{-512}) &&
          (d <= int64_t{0}) &&
          (al_mod(d, int64_t{8}) == int64_t{0})) {
          return al_put(p2, al_cat("lb8:", d0), al_cons(ls3, al_div((int64_t{0} - d), int64_t{8})));
        } else {
          return p2;
        }
      }();
      if ((!al_is_null(ub)) && (d >= int64_t{1}) && (d < al_tail(ub))) {
        return al_put(p3, al_cat("ubv:", d0), al_cons(al_head(ub), (al_tail(ub) - d)));
      } else {
        return p3;
      }
    }
  } else {
    return ptr_m;
  }
}

/// True when `(l.ult a0 a1)` is mathematically guaranteed by dominating `ul:`/`um:` or derived-bound `ubv:` in `ptr-m`.
[[nodiscard]] AlVal xa_air_opt_dp_eval_rel_ult(auto a0, auto a1, auto ptr_m) {
  return al_and(
    (al_len(ptr_m) > int64_t{0}),
    [&]() -> AlVal {
      return al_and(
        al_eq(xa_air_v_op_tag(a0), al_sym("var")),
        [&]() -> AlVal {
          return al_and(
            al_eq(xa_air_v_op_tag(a1), al_sym("var")),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto ia = xa_air_v_op_arg1(a0);
                const auto lb = xa_air_v_op_arg1(a1);
                return al_or(
                  al_has(ptr_m, al_cat("ul:", al_cat(ia, al_cat(":", lb)))),
                  [&]() -> AlVal {
                    return al_or(
                      [&]() -> AlVal {
                        const auto lv = al_get(ptr_m, al_cat("lv:", lb));
                        const auto ub = al_get(ptr_m, al_cat("ubv:", ia));
                        return ((!al_is_null(lv)) &&
                          (!al_is_null(ub)) &&
                          al_equal(lv, al_head(ub)) &&
                          (al_tail(ub) >= int64_t{1}));
                      }(),
                      [&]() -> AlVal {
                        return [&]() -> AlVal {
                          const auto ak = al_get(ptr_m, al_cat("ak:", ia));
                          return al_and(
                            (!al_is_null(ak)),
                            [&]() -> AlVal {
                              return [&]() -> AlVal {
                                const auto mk = al_get(ptr_m, al_cat("um:", al_cat(al_head(ak), al_cat(":", lb))));
                                return (al_is_int(mk) && (al_tail(ak) <= mk));
                              }();
                            }
                          );
                        }();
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

/// True when `blocks` contains a `call.rt` to `rt_fbip_*_vec_set` (skip unboxing before PTW rewrites vector sets).
// local
[[nodiscard]] AlVal xa_air_uiv2_has_fbip_vec_p(std::vector<AlVal> blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blocks, b));
    if (al_truthy(xa_air_cs_has_fbip_p(iv, int64_t{0}, al_len(iv)))) {
      return true;
    } else {
      return xa_air_uiv2_has_fbip_vec_p(blocks, al_fx_add(b, int64_t{1}), nb);
    }
  }
}

/// Collect all incoming `(pred-bid . arg-op)` edges targeting `(hname, pos)` across `blocks`.
[[nodiscard]] AlVal xa_air_uiv2_edges(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto hname, int64_t pos, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blocks, b));
    const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    return xa_air_uiv2_edges(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      hname,
      pos,
      xa_air_uiv2_edges_ops(tas, b, hname, pos, acc)
    );
  }
}

/// Appends `(b . arg)` entries from terminator operands `ops` targeting `(hname, pos)`.
// local
[[nodiscard]] AlVal xa_air_uiv2_edges_ops(auto ops, int64_t b, auto hname, int64_t pos, auto acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(op)), hname)) {
      const auto ea = xa_air_v_op_arg2(op);
      return xa_air_uiv2_edges_ops(
        al_tail(ops),
        b,
        hname,
        pos,
        al_if((pos < xa_list_len(ea)), [&]() { return al_cons(al_cons(b, al_nth(pos, ea)), acc); }, [&]() { return acc; })
      );
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_uiv2_edges_ops(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), b, hname, pos, acc);
    } else {
      return xa_air_uiv2_edges_ops(al_tail(ops), b, hname, pos, acc);
    }
  }
}

/// True when `vbits` (result of `l.val.bits p`) feeds `l.sar 3`, `l.add`/`l.sub`, or signed/eq comparison in `bks`.
// local
[[nodiscard]] AlVal xa_air_uiv2_vbits_pays_p(auto vbits, auto bks, std::vector<AlVal> blocks) {
  if (al_is_null(bks)) {
    return nullptr;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blocks, al_head(bks)));
    if (al_truthy(xa_air_uiv2_vbits_pays_is(iv, int64_t{0}, al_len(iv), vbits))) {
      return true;
    } else {
      return xa_air_uiv2_vbits_pays_p(vbits, al_tail(bks), blocks);
    }
  }
}

/// Checks whether `vbits` feeds an untaggable shift, add/sub, or comparison inside instruction vector `iv`.
// local
[[nodiscard]] AlVal xa_air_uiv2_vbits_pays_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto vbits) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto hit = (al_is_pair(as) &&
      al_is_pair(al_tail(as)) &&
      ((al_equal(op, "l.sar") &&
          al_equal(al_nth(int64_t{0}, as), al_list(al_sym("var"), vbits)) &&
          al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{3}))) ||
        ((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
          (al_equal(al_nth(int64_t{0}, as), al_list(al_sym("var"), vbits)) ||
            al_equal(al_nth(int64_t{1}, as), al_list(al_sym("var"), vbits)))) ||
        ((al_equal(op, "l.eq") ||
            al_equal(op, "l.ne") ||
            al_equal(op, "l.lt") ||
            al_equal(op, "l.le") ||
            al_equal(op, "l.gt") ||
            al_equal(op, "l.ge")) &&
          (al_equal(al_nth(int64_t{0}, as), al_list(al_sym("var"), vbits)) ||
            al_equal(al_nth(int64_t{1}, as), al_list(al_sym("var"), vbits))))));
    if (al_truthy(hit)) {
      return true;
    } else {
      return xa_air_uiv2_vbits_pays_is(iv, al_fx_add(i, int64_t{1}), n, vbits);
    }
  }
}

/// Check `p`'s uses across `blocks`: rejects hot-loop non-`l.val.bits` uses (except edges to `cand-pos-m` of `hname`).
/// Returns `(has-any-vbits . has-val-use-anywhere)` or nil.
// local
[[nodiscard]] AlVal xa_air_uiv2_chk_uses(auto p, int64_t hbid, auto hname, int64_t pos, auto body_set, std::vector<AlVal> blocks, int64_t b, int64_t nb, auto cand_pos_m, auto has_vb, auto any_val) {
  if (b >= nb) {
    return al_cons(has_vb, any_val);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto in_lp = al_has(body_set, b);
    const auto cold_p = al_or(
      xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"),
      [&]() -> AlVal {
        return xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "pwf-cold");
      }
    );
    const auto iv = xa_air_blk_insts(blk);
    const auto ir = xa_air_uiv2_chk_is(iv, int64_t{0}, al_len(iv), p, in_lp, cold_p, has_vb, any_val);
    if (al_is_null(ir)) {
      return nullptr;
    } else {
      const auto tm = xa_air_blk_term(blk);
      const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
      const auto tr = xa_air_uiv2_chk_tm(tas, p, hname, pos, in_lp, cold_p, cand_pos_m, al_tail(ir));
      if (al_is_null(tr)) {
        return nullptr;
      } else {
        return xa_air_uiv2_chk_uses(
          p,
          hbid,
          hname,
          pos,
          body_set,
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          cand_pos_m,
          al_head(ir),
          al_tail(tr)
        );
      }
    }
  }
}

/// Validates uses of `p` inside one block's instructions, rejecting hot-loop non-`l.val.bits` and pinned uses.
// local
[[nodiscard]] AlVal xa_air_uiv2_chk_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto p, auto in_lp, auto cold_p, auto has_vb, auto any_val) {
  if (i >= n) {
    return al_cons(has_vb, any_val);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (!(al_truthy(xa_air_uiv2_ops_has_p(as, p)))) {
      return xa_air_uiv2_chk_is(iv, al_fx_add(i, int64_t{1}), n, p, in_lp, cold_p, has_vb, any_val);
    } else if (al_truthy(xa_air_r1_pinned_inst_p(ins))) {
      return nullptr;
    } else if (al_equal(op, "l.val.bits") &&
      al_is_pair(as) &&
      al_is_null(al_tail(as)) &&
      al_equal(al_head(as), al_list(al_sym("var"), p))) {
      return xa_air_uiv2_chk_is(iv, al_fx_add(i, int64_t{1}), n, p, in_lp, cold_p, true, any_val);
    } else if (al_truthy(in_lp) && (!al_truthy(cold_p))) {
      return nullptr;
    } else {
      return xa_air_uiv2_chk_is(iv, al_fx_add(i, int64_t{1}), n, p, in_lp, cold_p, has_vb, true);
    }
  }
}

/// Validates uses of `p` inside one block's terminator, allowing self/partner header edges and exit uses.
// local
[[nodiscard]] AlVal xa_air_uiv2_chk_tm(auto ops, auto p, auto hname, int64_t pos, auto in_lp, auto cold_p, auto cand_pos_m, auto any_val) {
  if (al_is_null(ops)) {
    return al_cons(true, any_val);
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(op)), hname)) {
      const auto er = xa_air_uiv2_chk_bref(
        xa_air_v_op_arg2(op),
        int64_t{0},
        p,
        pos,
        in_lp,
        cold_p,
        cand_pos_m,
        any_val
      );
      if (al_is_null(er)) {
        return nullptr;
      } else {
        return xa_air_uiv2_chk_tm(al_tail(ops), p, hname, pos, in_lp, cold_p, cand_pos_m, al_tail(er));
      }
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      if (al_truthy(xa_air_uiv2_ops_has_p(xa_air_v_op_arg2(op), p))) {
        if (al_truthy(in_lp) && (!al_truthy(cold_p))) {
          return nullptr;
        } else {
          return xa_air_uiv2_chk_tm(al_tail(ops), p, hname, pos, in_lp, cold_p, cand_pos_m, true);
        }
      } else {
        return xa_air_uiv2_chk_tm(al_tail(ops), p, hname, pos, in_lp, cold_p, cand_pos_m, any_val);
      }
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_uiv2_chk_tm(
        al_cons(al_nth(int64_t{2}, op), al_tail(ops)),
        p,
        hname,
        pos,
        in_lp,
        cold_p,
        cand_pos_m,
        any_val
      );
    } else if (al_eq(tg, al_sym("var")) && al_equal(xa_air_v_op_arg1(op), p)) {
      if (al_truthy(in_lp) && (!al_truthy(cold_p))) {
        return nullptr;
      } else {
        return xa_air_uiv2_chk_tm(al_tail(ops), p, hname, pos, in_lp, cold_p, cand_pos_m, true);
      }
    } else {
      return xa_air_uiv2_chk_tm(al_tail(ops), p, hname, pos, in_lp, cold_p, cand_pos_m, any_val);
    }
  }
}

/// Checks header-edge argument list `ea` for direct uses of `p` targeting non-candidate slots.
// local
[[nodiscard]] AlVal xa_air_uiv2_chk_bref(auto ea, int64_t j, auto p, int64_t pos, auto in_lp, auto cold_p, auto cand_pos_m, auto any_val) {
  if (al_is_null(ea)) {
    return al_cons(true, any_val);
  } else {
    const auto a = al_head(ea);
    if (!(al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_equal(xa_air_v_op_arg1(a), p))) {
      return xa_air_uiv2_chk_bref(
        al_tail(ea),
        al_fx_add(j, int64_t{1}),
        p,
        pos,
        in_lp,
        cold_p,
        cand_pos_m,
        any_val
      );
    } else if ((j == pos) || al_has(cand_pos_m, j)) {
      return xa_air_uiv2_chk_bref(
        al_tail(ea),
        al_fx_add(j, int64_t{1}),
        p,
        pos,
        in_lp,
        cold_p,
        cand_pos_m,
        any_val
      );
    } else if (al_truthy(in_lp) && (!al_truthy(cold_p))) {
      return nullptr;
    } else {
      return xa_air_uiv2_chk_bref(
        al_tail(ea),
        al_fx_add(j, int64_t{1}),
        p,
        pos,
        in_lp,
        cold_p,
        cand_pos_m,
        true
      );
    }
  }
}

/// Tail-recursively returns true when operand list `ops` references SSA variable `v`.
// local
[[nodiscard]] AlVal xa_air_uiv2_ops_has_p(auto ops, auto v) {
  if (al_is_null(ops)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(ops)), v)) {
    return true;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("blk-ref"))) {
    return xa_air_uiv2_ops_has_p(xa_append_fast(xa_air_v_op_arg2(al_head(ops)), al_tail(ops)), v);
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("sw-arm"))) {
    return xa_air_uiv2_ops_has_p(al_cons(al_nth(int64_t{2}, al_head(ops)), al_tail(ops)), v);
  } else {
    return xa_air_uiv2_ops_has_p(al_tail(ops), v);
  }
}

/// Extracts `(src-bid . arg[pos])` pairs from precomputed `xa-air-sroa-inc-src` edge list in O(deg_in).
[[nodiscard]] AlVal xa_air_sroa_inc_pos(auto es, int64_t pos, auto acc) {
  if (al_is_null(es)) {
    return acc;
  } else {
    const auto e = al_head(es);
    return xa_air_sroa_inc_pos(
      al_tail(es),
      pos,
      al_if((pos < xa_list_len(al_tail(e))), [&]() { return al_cons(al_cons(al_head(e), al_nth(pos, al_tail(e))), acc); }, [&]() { return acc; })
    );
  }
}

/// Select all profitable `val (fix)` params of header `hbid` (recording proven `fit60` range flag in element 3).
// local
[[nodiscard]] AlVal xa_air_uiv2_pick_params(auto ps, int64_t j, int64_t hbid, auto hname, auto body_set, auto all_ks, auto blocks, auto nb, auto valtbl, auto frefs, auto cand_m, auto inc_m, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto pfs = xa_air_v_param_facts(p);
    const auto ok0 = al_and(
      al_equal(al_str(xa_air_v_param_type(p)), "val"),
      [&]() -> AlVal {
        return al_and(
          xa_air_v_has_fact_p(pfs, "fix"),
          [&]() -> AlVal {
            return ((!(al_has(frefs, pn))) &&
              (!(al_has(valtbl, al_cat("uiv2_", pn)))) &&
              (!(al_has(valtbl, al_cat("uiv2s_", pn)))));
          }
        );
      }
    );
    const auto eds = al_if(al_truthy(ok0), [&]() { return xa_air_sroa_inc_pos(al_get(inc_m, hname), j, nullptr); }, [&]() { return nullptr; });
    const auto ok1 = al_and(
      ok0,
      [&]() -> AlVal {
        return al_and(
          al_is_pair(eds),
          [&]() -> AlVal {
            return al_and(al_is_pair(al_tail(eds)), [&]() -> AlVal { return xa_air_uiv2_eds_vars_p(eds); });
          }
        );
      }
    );
    const auto ur = [&]() -> AlVal {
      if (al_truthy(ok1)) {
        return xa_air_uiv2_chk_uses(
          pn,
          hbid,
          hname,
          j,
          body_set,
          al_narrow<std::vector<AlVal>>(blocks),
          int64_t{0},
          al_narrow<int64_t>(nb),
          cand_m,
          nullptr,
          nullptr
        );
      } else {
        return nullptr;
      }
    }();
    const auto vb_nm = al_if((al_is_pair(ur) && al_truthy(al_head(ur))), [&]() { return xa_air_uiv2_find_vbits_body(all_ks, al_narrow<std::vector<AlVal>>(blocks), pn); }, [&]() { return nullptr; });
    const auto pays = al_and(
      (!al_is_null(vb_nm)),
      [&]() -> AlVal {
        return xa_air_uiv2_vbits_pays_p(vb_nm, all_ks, al_narrow<std::vector<AlVal>>(blocks));
      }
    );
    const auto rg = al_if(al_truthy(pays), [&]() { return xa_air_opt_kb_param_rng(pfs); }, [&]() { return nullptr; });
    const auto f60 = (al_is_pair(rg) &&
      (al_head(rg) >= int64_t{-288230376151711744LL}) &&
      (al_tail(rg) <= int64_t{288230376151711743LL}));
    return xa_air_uiv2_pick_params(
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      hbid,
      hname,
      body_set,
      all_ks,
      blocks,
      nb,
      valtbl,
      frefs,
      cand_m,
      inc_m,
      al_if(al_truthy(pays), [&]() { return al_cons(al_list(j, pn, al_tail(ur), f60), acc); }, [&]() { return acc; })
    );
  }
}

/// Returns true when every incoming edge argument in `eds` is a `'var` operand.
// local
[[nodiscard]] AlVal xa_air_uiv2_eds_vars_p(auto eds) {
  if (al_is_null(eds)) {
    return true;
  } else if (!(al_eq(xa_air_v_op_tag(al_tail(al_head(eds))), al_sym("var")))) {
    return nullptr;
  } else {
    return xa_air_uiv2_eds_vars_p(al_tail(eds));
  }
}

/// Finds the first `(l.val.bits p)` destination name across blocks `bks`.
// local
[[nodiscard]] AlVal xa_air_uiv2_find_vbits_body(auto bks, std::vector<AlVal> blocks, auto p) {
  if (al_is_null(bks)) {
    return nullptr;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blocks, al_head(bks)));
    const auto r = xa_air_uiv_find_vbits(iv, int64_t{0}, al_len(iv), p);
    if (!al_is_null(r)) {
      return r;
    } else {
      return xa_air_uiv2_find_vbits_body(al_tail(bks), blocks, p);
    }
  }
}

/// Collects parameter slot indices of eligible `val (fix)` header params not referenced in facts.
// local
[[nodiscard]] AlVal xa_air_uiv2_cand_pos(auto ps, int64_t j, auto frefs, auto valtbl, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto ok = al_and(
      al_equal(al_str(xa_air_v_param_type(p)), "val"),
      [&]() -> AlVal {
        return al_and(
          xa_air_v_has_fact_p(xa_air_v_param_facts(p), "fix"),
          [&]() -> AlVal {
            return ((!(al_has(frefs, pn))) &&
              (!(al_has(valtbl, al_cat("uiv2_", pn)))) &&
              (!(al_has(valtbl, al_cat("uiv2s_", pn)))));
          }
        );
      }
    );
    return xa_air_uiv2_cand_pos(
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      frefs,
      valtbl,
      al_if(al_truthy(ok), [&]() { return al_put(m, j, true); }, [&]() { return m; })
    );
  }
}

/// Rewrites all incoming edges targeting `hname` to pass untagged `i64` values and records edge pre-insts.
// local
[[nodiscard]] AlVal xa_air_uiv2_rw_edges(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto hname, auto sel_pos, auto sel_nm, auto valtbl, auto idom, int64_t tid, auto add_m, auto tm_m) {
  if (b >= nb) {
    return al_list(add_m, tm_m, tid);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    if (al_is_null(tm)) {
      return xa_air_uiv2_rw_edges(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        hname,
        sel_pos,
        sel_nm,
        valtbl,
        idom,
        tid,
        add_m,
        tm_m
      );
    } else {
      const auto r = xa_air_uiv2_rw_tops(
        xa_air_term_args(tm),
        b,
        hname,
        sel_pos,
        sel_nm,
        valtbl,
        blocks,
        idom,
        tid,
        nullptr,
        nullptr,
        nullptr
      );
      return xa_air_uiv2_rw_edges(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        hname,
        sel_pos,
        sel_nm,
        valtbl,
        idom,
        al_nth(int64_t{2}, r),
        al_if(al_is_null(al_nth(int64_t{1}, r)), [&]() { return add_m; }, [&]() { return al_put(add_m, b, al_reverse(al_nth(int64_t{1}, r))); }),
        [&]() -> AlVal {
          if (al_truthy(al_nth(int64_t{3}, r))) {
            return al_put(tm_m, b, xa_air_mk_term(
              xa_air_term_op(tm),
              al_nth(int64_t{0}, r),
              xa_air_term_src(tm),
              xa_air_term_attrs(tm)
            ));
          } else {
            return tm_m;
          }
        }()
      );
    }
  }
}

/// Rewrites one `blk-ref` targeting `hname`, emitting edge untag instructions into `adds`.
// local
[[nodiscard]] AlVal xa_air_uiv2_rw_bref(auto op, int64_t b, auto hname, auto sel_pos, auto sel_nm, auto valtbl, auto blocks, auto idom, int64_t tid, auto adds) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("blk-ref")) &&
    al_equal(al_str(xa_air_v_op_arg1(op)), hname)) {
    const auto r = xa_air_uiv2_rw_ea(
      xa_air_v_op_arg2(op),
      int64_t{0},
      b,
      sel_pos,
      sel_nm,
      valtbl,
      blocks,
      idom,
      tid,
      nullptr,
      adds
    );
    return al_list(
      al_list(al_sym("blk-ref"), xa_air_v_op_arg1(op), al_nth(int64_t{0}, r)),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      true
    );
  } else {
    return al_list(op, adds, tid, nullptr);
  }
}

/// Rewrites all `blk-ref` and `sw-arm` terminator operands targeting `hname` for block `b`.
// local
[[nodiscard]] AlVal xa_air_uiv2_rw_tops(auto ops, int64_t b, auto hname, auto sel_pos, auto sel_nm, auto valtbl, auto blocks, auto idom, int64_t tid, auto acc, auto adds, auto chg) {
  if (al_is_null(ops)) {
    return al_list(al_reverse(acc), adds, tid, chg);
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("blk-ref"))) {
      const auto r = xa_air_uiv2_rw_bref(op, b, hname, sel_pos, sel_nm, valtbl, blocks, idom, tid, adds);
      return xa_air_uiv2_rw_tops(
        al_tail(ops),
        b,
        hname,
        sel_pos,
        sel_nm,
        valtbl,
        blocks,
        idom,
        al_nth(int64_t{2}, r),
        al_cons(al_nth(int64_t{0}, r), acc),
        al_nth(int64_t{1}, r),
        al_or(chg, [&]() -> AlVal { return al_nth(int64_t{3}, r); })
      );
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      const auto r = xa_air_uiv2_rw_bref(
        al_nth(int64_t{2}, op),
        b,
        hname,
        sel_pos,
        sel_nm,
        valtbl,
        blocks,
        idom,
        tid,
        adds
      );
      return xa_air_uiv2_rw_tops(
        al_tail(ops),
        b,
        hname,
        sel_pos,
        sel_nm,
        valtbl,
        blocks,
        idom,
        al_nth(int64_t{2}, r),
        al_cons(al_list(al_sym("sw-arm"), al_nth(int64_t{1}, op), al_nth(int64_t{0}, r)), acc),
        al_nth(int64_t{1}, r),
        al_or(chg, [&]() -> AlVal { return al_nth(int64_t{3}, r); })
      );
    } else {
      return xa_air_uiv2_rw_tops(
        al_tail(ops),
        b,
        hname,
        sel_pos,
        sel_nm,
        valtbl,
        blocks,
        idom,
        tid,
        al_cons(op, acc),
        adds,
        chg
      );
    }
  }
}

/// Rewrites one edge's argument list, bypassing `(l.fix.word w)` when dominating `b` or reusing existing `l.sar 3`.
// local
[[nodiscard]] AlVal xa_air_uiv2_rw_ea(auto ea, int64_t j, int64_t b, auto sel_pos, auto sel_nm, auto valtbl, auto blocks, auto idom, int64_t tid, auto acc, auto adds) {
  if (al_is_null(ea)) {
    return al_list(al_reverse(acc), adds, tid);
  } else {
    const auto a = al_head(ea);
    const auto sp = al_get(sel_pos, j);
    if (al_is_null(sp)) {
      return xa_air_uiv2_rw_ea(
        al_tail(ea),
        al_fx_add(j, int64_t{1}),
        b,
        sel_pos,
        sel_nm,
        valtbl,
        blocks,
        idom,
        tid,
        al_cons(a, acc),
        adds
      );
    } else {
      const auto av = xa_air_v_op_arg1(a);
      const auto hit_u = al_get(sel_nm, av);
      if (!al_is_null(hit_u)) {
        return xa_air_uiv2_rw_ea(
          al_tail(ea),
          al_fx_add(j, int64_t{1}),
          b,
          sel_pos,
          sel_nm,
          valtbl,
          blocks,
          idom,
          tid,
          al_cons(al_list(al_sym("var"), hit_u), acc),
          adds
        );
      } else {
        const auto iv = xa_air_blk_insts(al_vec_ref(blocks, b));
        const auto ni = al_len(iv);
        const auto fw = xa_air_uiv2_fixword_src(av, b, valtbl, blocks, idom);
        const auto vb = [&]() -> AlVal {
          if (al_is_null(fw)) {
            if (al_eq(xa_air_v_op_tag(a), al_sym("var"))) {
              return xa_air_uiv_find_vbits(iv, int64_t{0}, ni, av);
            } else {
              return nullptr;
            }
          } else {
            return fw;
          }
        }();
        const auto hs = al_if(al_is_null(vb), [&]() { return nullptr; }, [&]() { return xa_air_uiv2_find_sar3(iv, int64_t{0}, ni, vb); });
        if (!al_is_null(hs)) {
          return xa_air_uiv2_rw_ea(
            al_tail(ea),
            al_fx_add(j, int64_t{1}),
            b,
            sel_pos,
            sel_nm,
            valtbl,
            blocks,
            idom,
            tid,
            al_cons(al_list(al_sym("var"), hs), acc),
            adds
          );
        } else if (!al_is_null(vb)) {
          const auto fr = xa_air_opt_fresh_var("uiv2e_", tid, valtbl);
          const auto un = al_head(fr);
          const auto i1 = xa_air_mk_inst(
            al_list(al_list(un, "i64")),
            "l.sar",
            al_list(al_list(al_sym("var"), vb), sexp(al_sym("imm-i"), int64_t{3})),
            nullptr,
            nullptr,
            nullptr
          );
          return xa_air_uiv2_rw_ea(
            al_tail(ea),
            al_fx_add(j, int64_t{1}),
            b,
            sel_pos,
            sel_nm,
            valtbl,
            blocks,
            idom,
            al_tail(fr),
            al_cons(al_list(al_sym("var"), un), acc),
            al_cons(i1, adds)
          );
        } else {
          const auto fr1 = xa_air_opt_fresh_var("uiv2b_", tid, valtbl);
          const auto bn = al_head(fr1);
          const auto fr2 = xa_air_opt_fresh_var("uiv2e_", al_tail(fr1), valtbl);
          const auto un = al_head(fr2);
          const auto i1 = xa_air_mk_inst(
            al_list(al_list(bn, "i64")),
            "l.val.bits",
            al_list(a),
            nullptr,
            nullptr,
            nullptr
          );
          const auto i2 = xa_air_mk_inst(
            al_list(al_list(un, "i64")),
            "l.sar",
            al_list(al_list(al_sym("var"), bn), sexp(al_sym("imm-i"), int64_t{3})),
            nullptr,
            nullptr,
            nullptr
          );
          return xa_air_uiv2_rw_ea(
            al_tail(ea),
            al_fx_add(j, int64_t{1}),
            b,
            sel_pos,
            sel_nm,
            valtbl,
            blocks,
            idom,
            al_tail(fr2),
            al_cons(al_list(al_sym("var"), un), acc),
            al_cons(i2, al_cons(i1, adds))
          );
        }
      }
    }
  }
}

/// Rewrite header params, prepend `l.shl`, drop `(l.val.bits p)` into `subst`, materialize `val` re-tags ONLY inside
/// exit/cold blocks that actually use `p` directly (never in the hot loop header!), and hoist invariant `l.val.bits(fix)` in `H`.
// local
[[nodiscard]] AlVal xa_air_uiv2_apply_hdr(auto fn, std::vector<AlVal> blocks, int64_t hbid, auto hname, auto body_ks, auto sel, auto valtbl, auto idom, auto f60_m) {
  const auto nb = al_len(blocks);
  const auto sm = xa_air_uiv2_build_sel(sel, AlMap{}, AlMap{}, AlMap{}, nullptr, f60_m);
  const auto sel_pos = al_nth(int64_t{0}, sm);
  const auto sel_nm = al_nth(int64_t{1}, sm);
  const auto shl_by_p = al_nth(int64_t{2}, sm);
  const auto prep = al_nth(int64_t{3}, sm);
  const auto f60_1 = al_nth(int64_t{4}, sm);
  const auto er = xa_air_uiv2_rw_edges(
    blocks,
    int64_t{0},
    nb,
    hname,
    sel_pos,
    sel_nm,
    valtbl,
    idom,
    int64_t{0},
    AlMap{},
    AlMap{}
  );
  const auto add_m0 = al_nth(int64_t{0}, er);
  const auto tm_m = al_nth(int64_t{1}, er);
  const auto tid0 = al_nth(int64_t{2}, er);
  const auto pre_b = al_get(idom, hbid);
  const auto hiv = xa_air_blk_insts(al_vec_ref(blocks, hbid));
  const auto hr = [&]() -> AlVal {
    if ((!al_is_null(body_ks)) && (!al_is_null(pre_b)) && (!(pre_b == hbid))) {
      return xa_air_uiv2_hoist_inv_fix(
        hiv,
        int64_t{0},
        al_len(hiv),
        pre_b,
        hbid,
        valtbl,
        idom,
        shl_by_p,
        tid0,
        nullptr,
        AlMap{},
        AlMap{}
      );
    } else {
      return al_list(nullptr, AlMap{}, AlMap{}, tid0);
    }
  }();
  const auto add_m = al_if(al_is_null(al_nth(int64_t{0}, hr)), [&]() { return add_m0; }, [&]() { return al_put(add_m0, pre_b, xa_append_fast(al_get(add_m0, pre_b), al_reverse(al_nth(int64_t{0}, hr)))); });
  const auto br = xa_air_uiv2_rw_blks(
    blocks,
    int64_t{0},
    nb,
    hbid,
    sel_pos,
    sel_nm,
    shl_by_p,
    prep,
    add_m,
    tm_m,
    valtbl,
    al_nth(int64_t{3}, hr),
    al_nth(int64_t{1}, hr),
    nullptr
  );
  const auto bv0 = al_head(br);
  const auto sub = al_tail(br);
  const auto bv = al_if((al_len(sub) == int64_t{0}), [&]() { return bv0; }, [&]() { return xa_air_opt_apply_subst_blks(bv0, int64_t{0}, nb, sub, nullptr); });
  return al_cons(xa_air_opt_rebuild_fn_bi(fn, bv, xa_air_fn_blkidx(fn)), f60_1);
}

/// Hoists loop-invariant `(l.val.bits q)` (`q` a dominating `val (fix)`) from `H` to `pre-b` for cmp untagging.
// local
[[nodiscard]] AlVal xa_air_uiv2_hoist_inv_fix(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t pre_b, int64_t hbid, auto valtbl, auto idom, auto shl_by_p, int64_t tid, auto adds, auto sub, auto qseen) {
  if (i >= n) {
    return al_list(adds, sub, qseen, tid);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto ok = (al_equal(op, "l.val.bits") &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_is_pair(as) &&
      al_is_null(al_tail(as)) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      (!(al_has(shl_by_p, xa_air_v_op_arg1(al_head(as))))));
    if (!al_truthy(ok)) {
      return xa_air_uiv2_hoist_inv_fix(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        pre_b,
        hbid,
        valtbl,
        idom,
        shl_by_p,
        tid,
        adds,
        sub,
        qseen
      );
    } else {
      const auto qn = xa_air_v_op_arg1(al_head(as));
      const auto dn = xa_air_v_dst_name(al_head(ds));
      const auto prev = al_get(qseen, qn);
      if (!al_is_null(prev)) {
        return xa_air_uiv2_hoist_inv_fix(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          pre_b,
          hbid,
          valtbl,
          idom,
          shl_by_p,
          tid,
          adds,
          al_put(sub, dn, al_list(al_sym("var"), prev)),
          qseen
        );
      } else {
        const auto qfs = xa_air_v_val_facts(qn, valtbl);
        const auto qe = xa_air_v_val_entry(qn, valtbl);
        const auto qdef = al_if(al_is_pair(qe), [&]() { return al_nth(int64_t{3}, qe); }, [&]() { return nullptr; });
        const auto inv = al_and(
          xa_air_v_has_fact_p(qfs, "fix"),
          [&]() -> AlVal {
            return al_and(
              al_is_int(qdef),
              [&]() -> AlVal {
                return al_and((!(qdef == hbid)), [&]() -> AlVal { return xa_air_v_dom_p(qdef, pre_b, idom); });
              }
            );
          }
        );
        if (!al_truthy(inv)) {
          return xa_air_uiv2_hoist_inv_fix(
            iv,
            al_fx_add(i, int64_t{1}),
            n,
            pre_b,
            hbid,
            valtbl,
            idom,
            shl_by_p,
            tid,
            adds,
            sub,
            qseen
          );
        } else {
          const auto f1 = xa_air_opt_fresh_var("uiv2ib_", tid, valtbl);
          const auto bn = al_head(f1);
          const auto f2 = xa_air_opt_fresh_var("uiv2iu_", al_tail(f1), valtbl);
          const auto un = al_head(f2);
          const auto f3 = xa_air_opt_fresh_var("uiv2is_", al_tail(f2), valtbl);
          const auto sn = al_head(f3);
          const auto i1 = xa_air_mk_inst(
            al_list(al_list(bn, "i64")),
            "l.val.bits",
            al_list(al_list(al_sym("var"), qn)),
            nullptr,
            nullptr,
            nullptr
          );
          const auto i2 = xa_air_mk_inst(
            al_list(al_list(un, "i64")),
            "l.sar",
            al_list(al_list(al_sym("var"), bn), sexp(al_sym("imm-i"), int64_t{3})),
            nullptr,
            nullptr,
            nullptr
          );
          const auto i3 = xa_air_mk_inst(
            al_list(al_list(sn, "i64")),
            "l.shl",
            al_list(al_list(al_sym("var"), un), sexp(al_sym("imm-i"), int64_t{3})),
            nullptr,
            nullptr,
            nullptr
          );
          return xa_air_uiv2_hoist_inv_fix(
            iv,
            al_fx_add(i, int64_t{1}),
            n,
            pre_b,
            hbid,
            valtbl,
            idom,
            shl_by_p,
            al_tail(f3),
            al_cons(i3, al_cons(i2, al_cons(i1, adds))),
            al_put(sub, dn, al_list(al_sym("var"), sn)),
            al_put(qseen, qn, sn)
          );
        }
      }
    }
  }
}

/// Builds parameter-rewrite tables, header `l.shl` pre-instructions, and proven `fit60` seeds for `sel`.
// local
[[nodiscard]] AlVal xa_air_uiv2_build_sel(auto sel, auto pos_m, auto nm_m, auto shl_m, auto prep, auto f60_m) {
  if (al_is_null(sel)) {
    return al_list(pos_m, nm_m, shl_m, al_reverse(prep), f60_m);
  } else {
    const auto it = al_head(sel);
    const auto pos = al_nth(int64_t{0}, it);
    const auto pn = al_nth(int64_t{1}, it);
    const auto is60 = al_nth(int64_t{3}, it);
    const auto un = al_cat("uiv2_", pn);
    const auto sn = al_cat("uiv2s_", pn);
    const auto i1 = xa_air_mk_inst(
      al_list(al_list(sn, "i64")),
      "l.shl",
      al_list(al_list(al_sym("var"), un), sexp(al_sym("imm-i"), int64_t{3})),
      nullptr,
      nullptr,
      nullptr
    );
    return xa_air_uiv2_build_sel(
      al_tail(sel),
      al_put(pos_m, pos, al_cons(pn, un)),
      al_put(nm_m, pn, un),
      al_put(shl_m, pn, sn),
      al_cons(i1, prep),
      al_if(al_truthy(is60), [&]() { return al_put(f60_m, un, true); }, [&]() { return f60_m; })
    );
  }
}

/// Replaces selected `val (fix)` parameters in header parameter list `ps` with unboxed `i64` params.
// local
[[nodiscard]] AlVal xa_air_uiv2_rw_ps(auto ps, int64_t j, auto sel_pos, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto sp = al_get(sel_pos, j);
    return xa_air_uiv2_rw_ps(
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      sel_pos,
      al_cons(al_if(al_is_null(sp), [&]() { return al_head(ps); }, [&]() { return al_list(al_tail(sp), "i64", nullptr); }), acc)
    );
  }
}

/// Insert `adds` at end of `insts`, keeping any trailing `b1` compare at the very end for x86-64 `cmp; jcc` fusion.
// local
[[nodiscard]] AlVal xa_air_uiv2_append_adds(auto insts, auto adds) {
  if (al_is_null(adds) || al_is_null(insts)) {
    return xa_append_fast(insts, adds);
  } else {
    const auto rev = al_reverse(insts);
    const auto last = al_head(rev);
    const auto ds = xa_air_inst_dsts(last);
    if (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "b1")) {
      return xa_append_fast(al_reverse(al_tail(rev)), xa_append_fast(adds, al_list(last)));
    } else {
      return xa_append_fast(insts, adds);
    }
  }
}

/// Materialize `(l.fix.word (l.shl uiv2_p 3))` locally at the top of an exit/cold block `b` for each unboxed `p` used there.
// local
[[nodiscard]] AlVal xa_air_uiv2_blk_mat(auto pks, auto sel_nm, auto insts, auto tm, auto valtbl, int64_t tid, auto prep, auto lsub) {
  if (al_is_null(pks)) {
    return al_list(al_reverse(prep), lsub, tid);
  } else {
    const auto pn = al_head(pks);
    const auto used = al_or(
      xa_air_uiv2_ilist_has_p(insts, pn),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(tm)),
          [&]() -> AlVal {
            return xa_air_uiv2_ops_has_p(xa_air_term_args(tm), pn);
          }
        );
      }
    );
    if (!al_truthy(used)) {
      return xa_air_uiv2_blk_mat(al_tail(pks), sel_nm, insts, tm, valtbl, tid, prep, lsub);
    } else {
      const auto un = al_get(sel_nm, pn);
      const auto f1 = xa_air_opt_fresh_var("uiv2xs_", tid, valtbl);
      const auto sn = al_head(f1);
      const auto f2 = xa_air_opt_fresh_var("uiv2xv_", al_tail(f1), valtbl);
      const auto vn = al_head(f2);
      const auto i1 = xa_air_mk_inst(
        al_list(al_list(sn, "i64")),
        "l.shl",
        al_list(al_list(al_sym("var"), un), sexp(al_sym("imm-i"), int64_t{3})),
        nullptr,
        nullptr,
        nullptr
      );
      const auto i2 = xa_air_mk_inst(
        al_list(al_list(vn, "val")),
        "l.fix.word",
        al_list(al_list(al_sym("var"), sn)),
        nullptr,
        nullptr,
        al_list(al_list("tag0", true))
      );
      return xa_air_uiv2_blk_mat(
        al_tail(pks),
        sel_nm,
        insts,
        tm,
        valtbl,
        al_tail(f2),
        al_cons(i2, al_cons(i1, prep)),
        al_put(lsub, pn, al_list(al_sym("var"), vn))
      );
    }
  }
}

/// Returns true when any instruction in list `insts` references SSA variable `v`.
// local
[[nodiscard]] AlVal xa_air_uiv2_ilist_has_p(auto insts, auto v) {
  if (al_is_null(insts)) {
    return nullptr;
  } else if (al_truthy(xa_air_uiv2_ops_has_p(xa_air_inst_args(al_head(insts)), v))) {
    return true;
  } else {
    return xa_air_uiv2_ilist_has_p(al_tail(insts), v);
  }
}

/// Applies local substitution map `lsub` to every instruction in list `insts`.
// local
[[nodiscard]] AlVal xa_air_uiv2_subst_ilist(auto insts, auto lsub, auto acc) {
  if (al_is_null(insts)) {
    return al_reverse(acc);
  } else {
    return xa_air_uiv2_subst_ilist(
      al_tail(insts),
      lsub,
      al_cons(xa_air_opt_subst_inst(al_head(insts), lsub), acc)
    );
  }
}

/// Rewrites all blocks with unboxed header params, stripped `l.val.bits`, edge adds, and exit re-tags.
// local
[[nodiscard]] AlVal xa_air_uiv2_rw_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t hbid, auto sel_pos, auto sel_nm, auto shl_by_p, auto prep, auto add_m, auto tm_m, auto valtbl, int64_t tid, auto sub, auto acc) {
  if (b >= nb) {
    return al_cons(xa_air_list_to_vec(al_reverse(acc)), sub);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto ir = xa_air_uiv2_strip_vbits(iv, int64_t{0}, al_len(iv), shl_by_p, sub, nullptr);
    const auto insts0 = al_head(ir);
    const auto sub1 = al_tail(ir);
    const auto ntm0 = al_if(al_has(tm_m, b), [&]() { return al_get(tm_m, b); }, [&]() { return xa_air_blk_term(blk); });
    const auto mr = xa_air_uiv2_blk_mat(
      al_map_keys(sel_nm),
      sel_nm,
      insts0,
      ntm0,
      valtbl,
      tid,
      nullptr,
      AlMap{}
    );
    const auto mprep = al_nth(int64_t{0}, mr);
    const auto lsub = al_nth(int64_t{1}, mr);
    const auto tid1 = al_nth(int64_t{2}, mr);
    const auto insts0b = al_if((al_len(lsub) == int64_t{0}), [&]() { return insts0; }, [&]() { return xa_air_r1_prepend_list(mprep, xa_air_uiv2_subst_ilist(insts0, lsub, nullptr)); });
    const auto ntm = al_if((al_len(lsub) == int64_t{0}), [&]() { return ntm0; }, [&]() { return xa_air_opt_subst_term(ntm0, lsub); });
    const auto insts1 = al_if((b == hbid), [&]() { return xa_air_r1_prepend_list(prep, insts0b); }, [&]() { return insts0b; });
    const auto adds = al_get(add_m, b);
    const auto insts2 = al_if(al_is_null(adds), [&]() { return insts1; }, [&]() { return xa_air_uiv2_append_adds(insts1, adds); });
    const auto nbp = al_if((b == hbid), [&]() { return xa_air_uiv2_rw_ps(xa_air_blk_params(blk), int64_t{0}, sel_pos, nullptr); }, [&]() { return xa_air_blk_params(blk); });
    return xa_air_uiv2_rw_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      hbid,
      sel_pos,
      sel_nm,
      shl_by_p,
      prep,
      add_m,
      tm_m,
      valtbl,
      tid1,
      sub1,
      al_cons(xa_air_mk_blk(
        b,
        xa_air_blk_name(blk),
        nbp,
        xa_air_list_to_vec(insts2),
        ntm,
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Drops `(l.val.bits p)` instructions for unboxed params and records their replacements in `sub`.
// local
[[nodiscard]] AlVal xa_air_uiv2_strip_vbits(std::vector<AlVal> iv, int64_t i, int64_t n, auto shl_by_p, auto sub, auto acc) {
  if (i >= n) {
    return al_cons(al_reverse(acc), sub);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dn = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto hit = [&]() -> AlVal {
      if (al_equal(op, "l.val.bits") &&
        (!al_is_null(dn)) &&
        al_is_pair(as) &&
        al_is_null(al_tail(as)) &&
        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var"))) {
        return al_get(shl_by_p, xa_air_v_op_arg1(al_head(as)));
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(hit)) {
      return xa_air_uiv2_strip_vbits(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        shl_by_p,
        al_put(sub, dn, al_list(al_sym("var"), hit)),
        acc
      );
    } else if ((!al_is_null(dn)) && al_has(sub, dn)) {
      return xa_air_uiv2_strip_vbits(iv, al_fx_add(i, int64_t{1}), n, shl_by_p, sub, acc);
    } else {
      return xa_air_uiv2_strip_vbits(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        shl_by_p,
        sub,
        al_cons(ins, acc)
      );
    }
  }
}

/// Check whether a non-loop join block param `p` (`val`) has ALL incoming edges from `(l.fix.word w)` dominating each pred
/// and ALL uses across `fn` strictly `(l.val.bits p)` (proving `p` is `fix` even when `bw` omitted `(facts fix)`).
// local
[[nodiscard]] AlVal xa_air_uiv2_join_eds_fw_p(auto eds, auto blocks, auto valtbl, auto idom) {
  if (al_is_null(eds)) {
    return true;
  } else if (!(al_eq(xa_air_v_op_tag(al_tail(al_head(eds))), al_sym("var")))) {
    return nullptr;
  } else if (al_is_null(xa_air_uiv2_fixword_src(
    xa_air_v_op_arg1(al_tail(al_head(eds))),
    al_head(al_head(eds)),
    valtbl,
    blocks,
    idom
  ))) {
    return nullptr;
  } else {
    return xa_air_uiv2_join_eds_fw_p(al_tail(eds), blocks, valtbl, idom);
  }
}

/// Picks non-loop `val` join parameters fed strictly by `l.fix.word` and consumed strictly by `l.val.bits`.
// local
[[nodiscard]] AlVal xa_air_uiv2_pick_join(auto ps, int64_t j, int64_t jbid, auto jname, auto all_ks, auto blocks, auto nb, auto valtbl, auto idom, auto frefs, auto inc_m, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto ok0 = (al_equal(al_str(xa_air_v_param_type(p)), "val") &&
      (!(al_has(frefs, pn))) &&
      (!(al_has(valtbl, al_cat("uiv2_", pn)))) &&
      (!(al_has(valtbl, al_cat("uiv2s_", pn)))));
    const auto eds = al_if(al_truthy(ok0), [&]() { return xa_air_sroa_inc_pos(al_get(inc_m, jname), j, nullptr); }, [&]() { return nullptr; });
    const auto ok1 = al_and(
      ok0,
      [&]() -> AlVal {
        return al_and(
          al_is_pair(eds),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_tail(eds)),
              [&]() -> AlVal {
                return xa_air_uiv2_join_eds_fw_p(eds, blocks, valtbl, idom);
              }
            );
          }
        );
      }
    );
    const auto ur = [&]() -> AlVal {
      if (al_truthy(ok1)) {
        return xa_air_uiv2_chk_uses(
          pn,
          jbid,
          jname,
          j,
          AlMap{},
          al_narrow<std::vector<AlVal>>(blocks),
          int64_t{0},
          al_narrow<int64_t>(nb),
          AlMap{},
          nullptr,
          nullptr
        );
      } else {
        return nullptr;
      }
    }();
    const auto ok2 = al_and(
      al_is_pair(ur),
      [&]() -> AlVal {
        return al_and(al_head(ur), [&]() -> AlVal { return (!al_truthy(al_tail(ur))); });
      }
    );
    return xa_air_uiv2_pick_join(
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      jbid,
      jname,
      all_ks,
      blocks,
      nb,
      valtbl,
      idom,
      frefs,
      inc_m,
      al_if(al_truthy(ok2), [&]() { return al_cons(al_list(j, pn, nullptr, nullptr), acc); }, [&]() { return acc; })
    );
  }
}

/// True when any non-cold block in `bks` contains a GC-capable call (skip `uiv2` when a hot call forces raw-`i64` spills).
// local
[[nodiscard]] AlVal xa_air_uiv2_body_hot_gc_p(auto bks, std::vector<AlVal> blocks) {
  if (al_is_null(bks)) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, al_head(bks));
    const auto ba = xa_air_blk_attrs(blk);
    const auto cold = al_or(
      xa_air_v_has_attr_p(ba, "cold"),
      [&]() -> AlVal {
        return xa_air_v_has_attr_p(ba, "pwf-cold");
      }
    );
    const auto iv = xa_air_blk_insts(blk);
    if ((!al_truthy(cold)) && al_truthy(xa_air_uiv2_iv_gc_p(iv, int64_t{0}, al_len(iv)))) {
      return true;
    } else {
      return xa_air_uiv2_body_hot_gc_p(al_tail(bks), blocks);
    }
  }
}

/// Scans one block's instructions for any GC-capable call (`call`, `call.u`, `call.clo`, or GC `call.rt`; excludes `nogc` and `rt_w1d_vec_writable`).
// local
[[nodiscard]] AlVal xa_air_uiv2_iv_gc_p(std::vector<AlVal> iv, int64_t i, int64_t n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto is_call = (al_equal(op, "call") ||
      al_equal(op, "call.u") ||
      al_equal(op, "call.clo") ||
      al_equal(op, "call.rt"));
    const auto nogc_rt = al_and(
      al_equal(op, "call.rt"),
      [&]() -> AlVal {
        return al_or(
          xa_air_opt_l_dp_nogc_call_p(op, xa_air_inst_attrs(ins)),
          [&]() -> AlVal {
            return (al_is_pair(as) &&
              al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
              al_equal(al_str(xa_air_v_op_arg1(al_head(as))), "rt_w1d_vec_writable"));
          }
        );
      }
    );
    if (al_truthy(is_call) && (!al_truthy(nogc_rt))) {
      return true;
    } else {
      return xa_air_uiv2_iv_gc_p(iv, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Iterates `xa-air-uiv2-pick-params` to a fixpoint so partner-slot chains (p0 -> p1 -> p2) close cleanly.
// local
[[nodiscard]] AlVal xa_air_uiv2_pick_fix(auto bps, int64_t h, auto bn, auto body_set, auto all_ks, auto blocks, int64_t nb, auto valtbl, auto frefs, auto cm, int64_t only_pos, auto inc_m) {
  if (al_len(cm) == int64_t{0}) {
    return nullptr;
  } else {
    const auto sel = xa_air_uiv2_filter_pos(
      xa_air_uiv2_pick_params(
        bps,
        int64_t{0},
        h,
        bn,
        body_set,
        all_ks,
        blocks,
        nb,
        valtbl,
        frefs,
        cm,
        inc_m,
        nullptr
      ),
      only_pos
    );
    const auto cm1 = xa_air_uiv2_sel_pos_set(sel, AlMap{});
    if (al_is_null(sel) || (al_len(cm1) == al_len(cm))) {
      return sel;
    } else {
      return xa_air_uiv2_pick_fix(
        bps,
        h,
        bn,
        body_set,
        all_ks,
        blocks,
        nb,
        valtbl,
        frefs,
        cm1,
        only_pos,
        inc_m
      );
    }
  }
}

/// Finds the first eligible loop header or fixnum join block in `rpo` and unboxes its selected params.
// local
[[nodiscard]] AlVal xa_air_uiv2_try_rpo(auto fn, auto rpo, auto all_ks, std::vector<AlVal> blocks, auto preds_m, auto idom, auto be_m, auto valtbl, auto frefs, auto inst_tgts, int64_t only_pos, auto f60_m, auto inc_m) {
  if (al_is_null(rpo)) {
    return nullptr;
  } else {
    const auto h = al_head(rpo);
    const auto blk = al_vec_ref(blocks, h);
    const auto bn = al_str(xa_air_blk_name(blk));
    const auto bes = al_get(be_m, h);
    const auto bps = xa_air_blk_params(blk);
    const auto is_hdr = al_and(
      (h > int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(bes),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(bps),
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
          }
        );
      }
    );
    const auto is_join = ((!al_truthy(is_hdr)) &&
      (only_pos < int64_t{0}) &&
      (h > int64_t{0}) &&
      al_is_null(bes) &&
      al_is_pair(bps) &&
      (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) &&
      (!(al_has(inst_tgts, bn))));
    if (al_truthy(is_hdr)) {
      const auto body_set = xa_air_cs_loop_bfs(bes, h, preds_m, al_put(AlMap{}, h, true));
      const auto body_ks = al_map_keys(body_set);
      const auto hot_gc = xa_air_uiv2_body_hot_gc_p(body_ks, blocks);
      const auto cm0 = [&]() -> AlVal {
        if (al_truthy(hot_gc)) {
          return AlMap{};
        } else if (only_pos >= int64_t{0}) {
          return al_put(AlMap{}, only_pos, true);
        } else {
          return xa_air_uiv2_cand_pos(bps, int64_t{0}, frefs, valtbl, AlMap{});
        }
      }();
      const auto sel = xa_air_uiv2_pick_fix(
        bps,
        h,
        bn,
        body_set,
        all_ks,
        blocks,
        al_len(blocks),
        valtbl,
        frefs,
        cm0,
        only_pos,
        inc_m
      );
      if (al_is_null(sel)) {
        return xa_air_uiv2_try_rpo(
          fn,
          al_tail(rpo),
          all_ks,
          blocks,
          preds_m,
          idom,
          be_m,
          valtbl,
          frefs,
          inst_tgts,
          only_pos,
          f60_m,
          inc_m
        );
      } else {
        return xa_air_uiv2_apply_hdr(fn, blocks, h, bn, body_ks, sel, valtbl, idom, f60_m);
      }
    } else if (al_truthy(is_join)) {
      const auto sel = xa_air_uiv2_pick_join(
        bps,
        int64_t{0},
        h,
        bn,
        all_ks,
        blocks,
        al_len(blocks),
        valtbl,
        idom,
        frefs,
        inc_m,
        nullptr
      );
      if (al_is_null(sel)) {
        return xa_air_uiv2_try_rpo(
          fn,
          al_tail(rpo),
          all_ks,
          blocks,
          preds_m,
          idom,
          be_m,
          valtbl,
          frefs,
          inst_tgts,
          only_pos,
          f60_m,
          inc_m
        );
      } else {
        return xa_air_uiv2_apply_hdr(fn, blocks, h, bn, nullptr, sel, valtbl, idom, f60_m);
      }
    } else {
      return xa_air_uiv2_try_rpo(
        fn,
        al_tail(rpo),
        all_ks,
        blocks,
        preds_m,
        idom,
        be_m,
        valtbl,
        frefs,
        inst_tgts,
        only_pos,
        f60_m,
        inc_m
      );
    }
  }
}

/// Filters selected parameter list `sel` to a single slot `only-pos` when non-negative.
// local
[[nodiscard]] AlVal xa_air_uiv2_filter_pos(auto sel, int64_t only_pos) {
  if (only_pos < int64_t{0}) {
    return sel;
  } else if (al_is_null(sel)) {
    return nullptr;
  } else if (al_nth(int64_t{0}, al_head(sel)) == only_pos) {
    return al_list(al_head(sel));
  } else {
    return xa_air_uiv2_filter_pos(al_tail(sel), only_pos);
  }
}

/// Builds a slot-index set from selected parameter tuples `sel`.
// local
[[nodiscard]] AlVal xa_air_uiv2_sel_pos_set(auto sel, auto m) {
  if (al_is_null(sel)) {
    return m;
  } else {
    return xa_air_uiv2_sel_pos_set(al_tail(sel), al_put(m, al_nth(int64_t{0}, al_head(sel)), true));
  }
}

/// Runs up to `rem` unboxing rounds across eligible loop headers and fixnum joins, accumulating `f60-m`.
// local
[[nodiscard]] AlVal xa_air_uiv2_rounds(auto fn, int64_t rem, int64_t only_pos, auto f60_m) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  if ((rem <= int64_t{0}) ||
    (nb < int64_t{3}) ||
    (!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb))) {
    return al_cons(fn, f60_m);
  } else {
    const auto blkidx = xa_air_fn_blkidx(fn);
    const auto pri = xa_air_opt_blks_pri(blocks, blkidx);
    const auto preds_m = al_nth(int64_t{0}, pri);
    const auto rpo = al_nth(int64_t{1}, pri);
    const auto idom = al_nth(int64_t{2}, pri);
    if (al_truthy(xa_air_opt_rpo_has_hcase_p(rpo, blocks))) {
      return al_cons(fn, f60_m);
    } else {
      const auto be_m = xa_air_cs_back_edges(rpo, blocks, blkidx, idom, AlMap{});
      const auto frefs = xa_air_uiv_fact_refs(
        fn,
        blocks,
        int64_t{0},
        nb,
        xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), AlMap{})
      );
      const auto it = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
      const auto inc_m = xa_air_sroa_inc_src(blocks, int64_t{0}, nb, AlMap{});
      const auto hit = xa_air_uiv2_try_rpo(
        fn,
        rpo,
        rpo,
        blocks,
        preds_m,
        idom,
        be_m,
        xa_air_fn_valtbl(fn),
        frefs,
        it,
        only_pos,
        f60_m,
        inc_m
      );
      if (al_is_null(hit)) {
        return al_cons(fn, f60_m);
      } else {
        return xa_air_uiv2_rounds(al_head(hit), al_fx_sub(rem, int64_t{1}), only_pos, al_tail(hit));
      }
    }
  }
}

/// Generalized `-O2` `val (fix)` loop-header + fixnum-join unboxing returning `(new-fn . f60-seed)`.
[[nodiscard]] AlVal xa_air_opt_uiv2_fn_ex(auto fn) {
  return xa_air_uiv2_rounds(fn, int64_t{10}, int64_t{-1}, AlMap{});
}

/// Unboxes a single `val (fix)` loop-header parameter slot `pos`, returning `(new-fn . f60-seed)`.
[[nodiscard]] AlVal xa_air_opt_uiv2_one_fn_ex(auto fn, int64_t pos, auto f60_m) {
  return xa_air_uiv2_rounds(fn, int64_t{1}, pos, f60_m);
}

