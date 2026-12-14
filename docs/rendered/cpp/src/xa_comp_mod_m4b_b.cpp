// [Alien pure view (cpp) | 217 fns, 0 structs | 22 effectful]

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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_air_m4b_select_rt_raw_indexed(auto u_refs, auto cmod0b, auto uses_jit_p, auto bclo_refs0, auto has_quos_p, auto bclo_tbl, auto index);
[[nodiscard]] AlVal xa_air_m4b_select_rt_raw_prep(auto u_refs, auto cmod0b, auto uses_jit_p, auto bclo_refs0, auto has_quos_p, auto bclo_tbl, auto index, auto prep, auto compact_p);
[[nodiscard]] AlVal xa_air_m4b_select_rt_tmpl_alts(auto index, auto u_refs, auto roots, auto bclo_tbl, auto prep, auto compact_p, auto alts, auto par_p);
[[nodiscard]] AlVal xa_air_m4b_stage2_rt_prep_tbl(auto u_refs, auto cmod0b, auto uses_jit_p, auto bclo_refs0, auto has_quos_p, auto jit_note_p, auto prep, auto compact_p, auto bclo_tbl0);
[[nodiscard]] AlVal xa_air_m4b_stage1_user_mt(auto forms, auto caps_str, auto shk, auto pure, auto o2, auto mt_opts);
[[nodiscard]] AlVal xa_air_m4b_stage1_user_mt_opts(auto forms, auto caps_str, auto shk, auto pure, auto o2, auto mt_opts, auto preempt_p);
[[nodiscard]] AlVal xa_air_m4b_stage1_user_mt_fpc(auto forms, auto caps_str, auto shk, auto pure, auto o2, auto mt_opts, auto preempt_p, auto fp_contract);
[[nodiscard]] AlVal xa_air_m4b_verify_user(auto lmod);
[[nodiscard]] AlVal xa_air_m4b_require_verified(auto res);
[[nodiscard]] AlVal xa_air_m4b_elf_from_prep(auto mod1c, auto mres0, auto o2, auto prof);
[[nodiscard]] AlVal xa_air_m4b_verified_cmod_elf(auto cmod, auto prof);
[[nodiscard]] AlVal xa_air_m4b_overlap_elf(auto mod1c, auto mres0, auto o2, auto prof);
[[nodiscard]] AlVal xa_air_m4b_pre_jit_p(auto cmod0);
[[nodiscard]] AlVal xa_air_m4b_rt_prep(auto task);
[[nodiscard]] AlVal xa_air_m4b_rt_prep_index(auto task, auto index);
[[nodiscard]] AlVal xa_air_m4b_static_pal_labels(auto pal);
[[nodiscard]] AlVal xa_air_m4b_tag_tasks_loop(auto tasks, auto tag, auto i, auto acc);
[[nodiscard]] AlVal xa_air_m4b_inl_map_to_pairs(auto ks, auto m, auto acc);
[[nodiscard]] AlVal xa_air_m4b_o2_inline_pick(auto cmod, auto plan0, auto top_fn);
[[nodiscard]] AlVal xa_compile_air_m4b_cmod_elf(auto cmod, auto prof);
[[nodiscard]] AlVal xa_air_m4b_o1_opt_pick(auto cmod, auto plan0, auto top_fn);
[[nodiscard]] AlVal xa_compile_air_m4b_cmod_elf_chk(auto cmod, auto prof, auto chk);
[[nodiscard]] AlVal xa_compile_air_m4b_cmod_elf_plan(auto cmod0, auto prof, auto chk);
[[nodiscard]] AlVal xa_air_m4b_finish_hmod_ir(auto cmod0, auto top_fn, auto prof, auto inline_p, auto no_inl, auto hmod, auto verify_ir);
[[nodiscard]] AlVal xa_air_m4b_finish_hmod_chk(auto cmod0, auto top_fn, auto prof, auto inline_p, auto no_inl, auto hmod, auto verify_ir, auto chk);
[[nodiscard]] AlVal xa_air_m4b_stage3_verified(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto top_fn, auto sst);
[[nodiscard]] AlVal xa_air_opt_loop_pre_b0_imm(auto lp, auto iv, auto fx);
[[nodiscard]] AlVal xa_air_opt_loop_find_edge_arg(auto ops, auto hnm, int64_t idx);
[[nodiscard]] AlVal xa_air_pwf_ptw_insts_call_p(auto insts, auto i, auto n, auto nm);
[[nodiscard]] AlVal xa_air_pwf_ptw_ops_hit_blk_p(auto ops, auto b0n);
[[nodiscard]] AlVal xa_air_pwf_ptw_fwd_push(auto cs, auto wl, auto fmap, auto sel, auto budget);
[[nodiscard]] AlVal xa_air_pwf_ptw_par_prep(auto hfuncs, auto data_kinds, auto mod_data, auto flm0);
[[nodiscard]] AlVal xa_air_m4b_collect_bclo_refs_tbl(auto lmod, auto cmod, auto tbl);
[[nodiscard]] AlVal xa_air_m4b_kd_scan_only(auto fns, auto data);
[[nodiscard]] AlVal xa_air_m4b_pmap_def_bclo(auto tasks, auto chk);
[[nodiscard]] AlVal xa_air_m4b_pmap_hfn_spec(auto tasks, auto chk, auto hrel_arg, auto kd_base);
[[nodiscard]] AlVal xa_air_m4b_par_h2l_bucket(auto task);
[[nodiscard]] AlVal xa_air_m4b_par_hl1_bucket(auto task);
[[nodiscard]] AlVal xa_air_m4b_par_lpre_bucket(auto task);
[[nodiscard]] AlVal xa_air_m4b_par_lpost_bucket(auto task);
[[nodiscard]] AlVal xa_air_m4b_par_r2post_bucket(auto task);
[[nodiscard]] AlVal xa_air_m4b_opt_hmod_par_small(auto hmod, auto no_inline_p, auto o2_p, auto chk);

/// Convert total static quote image cell count `qs-cells` into exact `xa_qs_*` prefault helper roots.
// local
[[nodiscard]] AlVal xa_air_m4b_qs_roots(auto qs_cells) {
  if (qs_cells <= int64_t{0}) {
    return nullptr;
  } else if (qs_cells >= int64_t{65536}) {
    return al_list("rt_w2s_qs_prefault", "rt_w2s_qs_pf_kick");
  } else {
    return al_list("rt_w2s_qs_pf_kick");
  }
}

/// Unpack parallel fused M4b worker results into chunks while merging JIT flags, static quote cell totals, and
/// deduplicated runtime refs (including exact bigint/quote initializer roots discovered per chunk).
[[nodiscard]] AlVal xa_air_m4b_unpack_fused_loop(auto raw_vec, auto idx, auto n, auto chunks_rev, auto jit_p, auto bseen, auto bacc, auto rseen, auto racc, auto qs_cells) {
  if (idx >= n) {
    return al_list(
      xa_air_list_to_vec(al_reverse(chunks_rev)),
      jit_p,
      al_reverse(bacc),
      racc,
      qs_cells
    );
  } else {
    const auto it = al_at(raw_vec, idx);
    const auto pch = al_nth(int64_t{0}, it);
    const auto cjit = al_nth(int64_t{1}, it);
    const auto cbclos = al_nth(int64_t{2}, it);
    const auto crefs = al_nth(int64_t{3}, it);
    const auto njit = al_or(jit_p, [&]() -> AlVal { return cjit; });
    const auto cquos = al_nth(int64_t{9}, pch);
    const auto nqs = al_if(al_truthy(njit), [&]() { return qs_cells; }, [&]() { return xa_air_m4b_qs_cells_sum(cquos, qs_cells); });
    const auto qrefs0 = al_if((al_truthy(njit) || al_is_null(al_nth(int64_t{8}, pch))), [&]() { return nullptr; }, [&]() { return al_list("rt_cstr_to_num"); });
    const auto qrefs = al_if(al_truthy(njit), [&]() { return nullptr; }, [&]() { return xa_air_rt_scan_quos_roots(cquos, nullptr, qrefs0); });
    const auto crefs1 = al_if(al_is_null(qrefs), [&]() { return crefs; }, [&]() { return xa_rev_prepend(qrefs, crefs); });
    const auto br = al_if(al_truthy(njit), [&]() { return al_cons(bseen, bacc); }, [&]() { return xa_air_m4b_dedup_refs_loop(cbclos, bseen, bacc); });
    const auto rr = al_if(al_truthy(njit), [&]() { return al_cons(rseen, racc); }, [&]() { return xa_air_m4b_dedup_refs_loop(crefs1, rseen, racc); });
    return xa_air_m4b_unpack_fused_loop(
      raw_vec,
      al_fx_add(idx, int64_t{1}),
      n,
      al_cons(pch, chunks_rev),
      njit,
      al_head(br),
      al_tail(br),
      al_head(rr),
      al_tail(rr),
      nqs
    );
  }
}

/// Select the raw (unlowered) portable runtime for an air-m4b x86-64 compile: (data rforms sigs lbl-map), the full
/// runtime when the program can JIT (using single-pass fast loading when templates exist), else shaken routines plus kept-name set.
[[nodiscard]] AlVal xa_air_m4b_select_rt_raw(auto u_refs, auto cmod0b, auto uses_jit_p, auto bclo_refs0, auto has_quos_p, auto bclo_tbl) {
  return xa_air_m4b_select_rt_raw_indexed(
    u_refs,
    cmod0b,
    uses_jit_p,
    bclo_refs0,
    has_quos_p,
    bclo_tbl,
    nullptr
  );
}

/// Use dependency prefixes from the same index used by the linker, falling back to the raw graph for missing records.
/// With a complete index (every shard has its link line and every reached routine a record) a non-sandbox compile
/// selects, orders and filters the runtime from the tables alone (`xa-air-m4b-select-rt-tmpl`).
[[nodiscard]] AlVal xa_air_m4b_select_rt_raw_indexed(auto u_refs, auto cmod0b, auto uses_jit_p, auto bclo_refs0, auto has_quos_p, auto bclo_tbl, auto index) {
  return xa_air_m4b_select_rt_raw_prep(
    u_refs,
    cmod0b,
    uses_jit_p,
    bclo_refs0,
    has_quos_p,
    bclo_tbl,
    index,
    nullptr,
    true
  );
}

/// Select the runtime using the fused wave's preparation `prep` when available.
[[nodiscard]] AlVal xa_air_m4b_select_rt_raw_prep(auto u_refs, auto cmod0b, auto uses_jit_p, auto bclo_refs0, auto has_quos_p, auto bclo_tbl, auto index, auto prep, auto compact_p) {
  if (al_truthy(uses_jit_p)) {
    if (al_truthy(xa_air_m4b_tmpl_have_p())) {
      return xa_comp_rt_full_fast();
    } else {
      return xa_air_rt_full_raw_and_lbl_map();
    }
  } else {
    const auto cli_main_p = xa_air_m4b_main_export_p(cmod0b);
    const auto dd_p = al_or(
      xa_air_rt_in_list_p("rt_b_cli_args", u_refs),
      [&]() -> AlVal {
        return xa_air_rt_in_list_p("rt_clo_cli_args", bclo_refs0);
      }
    );
    const auto bclo_fns = xa_air_m4b_bclo_target_fns(bclo_refs0, bclo_tbl, nullptr);
    const auto init_q = xa_air_rt_scan_quos_roots(
      xa_cmod_xcmquos(cmod0b),
      nullptr,
      al_if(al_is_null(xa_cmod_xcmbigord(cmod0b)), [&]() { return nullptr; }, [&]() { return al_list("rt_cstr_to_num"); })
    );
    const auto q_extra = [&]() -> AlVal {
      if (al_is_pair(has_quos_p)) {
        return has_quos_p;
      } else if (al_is_null(has_quos_p)) {
        return nullptr;
      } else {
        return al_list(
          "rt_w2s_qs_prefault",
          "rt_w2s_qs_pf_kick",
          "rt_w2p_alloc_vec_nil",
          "rt_b_cons",
          "rt_b_map_from_pairs",
          "rt_f64_box",
          "rt_cstr_to_num"
        );
      }
    }();
    const auto u_all = xa_append_fast(bclo_fns, xa_append_fast(init_q, q_extra));
    const auto er0 = [&]() -> AlVal {
      if (al_truthy(compact_p)) {
        const auto sb = xa_air_m4b_static_rt_roots_compact(dd_p);
        const auto s1 = al_if(al_truthy(cli_main_p), [&]() { return sb; }, [&]() { return xa_rev_prepend(xa_air_m4b_generic_cli_roots(), sb); });
        return xa_rev_prepend(u_all, s1);
      } else {
        return xa_rev_prepend(
          q_extra,
          al_cons("rt_cstr_to_num", al_cons("rt_f64_box", al_cons("rt_w2p_alloc_vec_nil", xa_air_m4b_extra_roots_opts(cmod0b, bclo_refs0, bclo_tbl, nullptr))))
        );
      }
    }();
    const auto roots = al_if(al_truthy(cli_main_p), [&]() { return er0; }, [&]() { return xa_air_m4b_unbacked_jit_roots(u_refs, bclo_refs0, er0, compact_p); });
    const auto daemon_p = xa_air_m4b_daemon_export_p(cmod0b);
    const auto all_zero_p = al_and(
      (!al_truthy(cli_main_p)),
      [&]() -> AlVal {
        return xa_air_m4b_exports_all_zero_p(cmod0b);
      }
    );
    const auto has_repl_p = al_and(
      (!al_truthy(cli_main_p)),
      [&]() -> AlVal {
        return xa_air_m4b_exports_has_repl_step_p(cmod0b);
      }
    );
    const auto alts = [&]() -> AlVal {
      if (al_truthy(compact_p)) {
        return xa_air_rt_compact_elf_alts_ext(
          u_refs,
          u_all,
          roots,
          daemon_p,
          cmod0b,
          cli_main_p,
          all_zero_p,
          has_repl_p
        );
      } else {
        return nullptr;
      }
    }();
    const auto par_p = al_or(
      xa_air_rt_refs_use_par_p(u_refs),
      [&]() -> AlVal {
        return xa_air_rt_refs_use_par_p(roots);
      }
    );
    const auto link_mode = al_if(al_truthy(compact_p), [&]() { return al_cons(al_sym("compact"), alts); }, [&]() { return true; });
    const auto fast = [&]() -> AlVal {
      if (al_is_null(index) || al_truthy(xa_cmod_sandbox_p(cmod0b))) {
        return nullptr;
      } else {
        return xa_air_m4b_select_rt_tmpl_alts(
          index,
          u_refs,
          roots,
          bclo_tbl,
          prep,
          compact_p,
          alts,
          par_p
        );
      }
    }();
    if (!al_is_null(fast)) {
      return fast;
    } else {
      const auto r1 = xa_air_rt_shaken_raw_from_refs_opts("x86-64", u_refs, roots, link_mode, index);
      const auto v1 = al_nth(int64_t{4}, r1);
      if (al_truthy(xa_sb_has_p("rt_b_xa_jit_sandbox_isolated", v1)) &&
        (!(al_truthy(xa_sb_has_p("rt_sandbox_worker_main", v1))))) {
        return xa_air_rt_shaken_raw_from_refs_opts(
          "x86-64",
          u_refs,
          al_cons("rt_sandbox_worker_main", roots),
          link_mode,
          index
        );
      } else {
        return r1;
      }
    }
  }
}

/// Template-only runtime selection for a static x86-64 compile with explicit compact alias list `alts`.
// local
[[nodiscard]] AlVal xa_air_m4b_select_rt_tmpl_alts(auto index, auto u_refs, auto roots, auto bclo_tbl, auto prep, auto compact_p, auto alts, auto par_p) {
  const auto li = xa_air_m4b_tmpl_standalone_link_info_alts(index, alts);
  if (al_is_null(li)) {
    return nullptr;
  } else {
    const auto rnames = al_head(li);
    const auto recs = al_nth(int64_t{2}, li);
    const auto wl0 = [&]() -> AlVal {
      if (al_truthy(compact_p)) {
        return xa_rev_prepend(xa_air_rt_compact_core_roots(), xa_rev_prepend(roots, u_refs));
      } else {
        return xa_air_m4b_tmpl_err_roots(
          rnames,
          xa_rev_prepend(xa_air_rt_shake_core_roots(), xa_rev_prepend(roots, u_refs))
        );
      }
    }();
    const auto seed = [&]() -> AlVal {
      if ((!al_truthy(compact_p)) &&
        (!al_is_null(prep)) &&
        (!al_is_null(al_at_c<4>(prep))) &&
        al_eq(compact_p, al_at_c<7>(prep)) &&
        (!al_truthy(par_p))) {
        return al_at_c<4>(prep);
      } else {
        return AlMap{};
      }
    }();
    const auto v0 = xa_air_m4b_tmpl_reach(wl0, seed, recs, al_head(al_tail(li)), bclo_tbl, index);
    const auto v1 = [&]() -> AlVal {
      if ((!al_is_null(v0)) &&
        al_truthy(xa_sb_has_p("rt_b_xa_jit_sandbox_isolated", v0)) &&
        (!(al_truthy(xa_sb_has_p("rt_sandbox_worker_main", v0))))) {
        return xa_air_m4b_tmpl_reach(
          al_list("rt_sandbox_worker_main"),
          v0,
          recs,
          al_head(al_tail(li)),
          bclo_tbl,
          index
        );
      } else {
        return v0;
      }
    }();
    const auto kept = al_if(al_is_null(v1), [&]() { return nullptr; }, [&]() { return xa_air_m4b_tmpl_kept(rnames, v1, recs, nullptr); });
    if (xa_list_len(kept) < int64_t{2}) {
      return nullptr;
    } else if (al_is_null(prep)) {
      return al_list(xa_comp_rt_live_data_select(v1), kept, nullptr, nullptr, v1);
    } else {
      const auto live = xa_air_rt_live_data_items(al_at_c<1>(prep), v1, nullptr, nullptr);
      return al_list(al_head(live), kept, nullptr, nullptr, v1, al_list(al_tail(live)));
    }
  }
}

/// Template-only runtime selection for a static x86-64 compile using the default standalone JIT alias set.
[[nodiscard]] AlVal xa_air_m4b_select_rt_tmpl(auto index, auto u_refs, auto roots, auto bclo_tbl, auto prep, auto compact_p) {
  return xa_air_m4b_select_rt_tmpl_alts(
    index,
    u_refs,
    roots,
    bclo_tbl,
    prep,
    compact_p,
    al_if(al_truthy(compact_p), [&]() { return xa_air_rt_standalone_jit_alts(); }, [&]() { return nullptr; }),
    true
  );
}

/// M4b Stage 2 from pre-scanned user runtime refs: shake (or keep whole for JIT hosts) and lower-compile the runtime,
/// stream trampolines + compat/stubs from offset 176 (or 272 when `jit-note-p` reserves the AIR JIT ELF note), and
/// collect `rt_jit_symtab` entries; returns (cmod sst bclo-refs jit-syms cli-main-p rt-kept).
[[nodiscard]] AlVal xa_air_m4b_stage2_rt_from_refs(auto u_refs, auto cmod0b, auto uses_jit_p, auto bclo_refs0, auto has_quos_p, auto jit_note_p, auto compact_p) {
  return xa_air_m4b_stage2_rt_prep_tbl(
    u_refs,
    cmod0b,
    uses_jit_p,
    bclo_refs0,
    has_quos_p,
    jit_note_p,
    nullptr,
    compact_p,
    nullptr
  );
}

/// Link the selected runtime, reusing the fused wave's prepared index, trampolines, roots and data when available.
/// A JIT ELF note moves the code offset, so its link must rebuild the trampoline stream.
[[nodiscard]] AlVal xa_air_m4b_stage2_rt_prep(auto u_refs, auto cmod0b, auto uses_jit_p, auto bclo_refs0, auto has_quos_p, auto jit_note_p, auto prep, auto compact_p) {
  return xa_air_m4b_stage2_rt_prep_tbl(
    u_refs,
    cmod0b,
    uses_jit_p,
    bclo_refs0,
    has_quos_p,
    jit_note_p,
    prep,
    compact_p,
    nullptr
  );
}

/// `xa-air-m4b-stage2-rt-prep` reusing a hoisted `bclo-tbl0` and lazily indexing only the needed template variant/pieces.
// local
[[nodiscard]] AlVal xa_air_m4b_stage2_rt_prep_tbl(auto u_refs, auto cmod0b, auto uses_jit_p, auto bclo_refs0, auto has_quos_p, auto jit_note_p, auto prep, auto compact_p, auto bclo_tbl0) {
  const auto bclo_tbl = al_if(al_is_null(bclo_tbl0), [&]() { return xa_air_rt_bclo_table(); }, [&]() { return bclo_tbl0; });
  const auto index = al_if(al_is_null(prep), [&]() { return xa_comp_tmpl_index_fast(xa_air_m4b_tmpl_texts(), xa_cmod_o2_p(cmod0b)); }, [&]() { return al_at_c<5>(prep); });
  const auto raw = xa_air_m4b_select_rt_raw_prep(
    u_refs,
    cmod0b,
    uses_jit_p,
    bclo_refs0,
    has_quos_p,
    bclo_tbl,
    index,
    prep,
    compact_p
  );
  const auto rt_data = al_nth(int64_t{0}, raw);
  const auto rt_rforms = al_nth(int64_t{1}, raw);
  const auto rt_fn_lbl_map = al_nth(int64_t{3}, raw);
  const auto rt_kept = al_if(al_truthy(uses_jit_p), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{4}, raw); });
  const auto cli_main_p = al_and(
    (!al_truthy(uses_jit_p)),
    [&]() -> AlVal {
      return xa_air_m4b_main_export_p(cmod0b);
    }
  );
  const auto tramp_ir = al_if((al_truthy(compact_p) && (!al_truthy(uses_jit_p))), [&]() { return xa_air_m4b_trampoline_ir_mask((xa_air_m4b_tramp_mask_from_kept(cli_main_p, rt_kept, u_refs, bclo_refs0) | (al_truthy(xa_cmod_o2_p(cmod0b)) ? int64_t{8192} : int64_t{0}))); }, [&]() { return xa_air_m4b_trampoline_ir_opts(cli_main_p); });
  const auto sst1a = xa_stream_add_ir(
    tramp_ir,
    int64_t{4194304},
    xa_stream_new(
      al_if(al_truthy(jit_note_p), [&]() { return xa_elf_air_jit_code_off(); }, [&]() { return xa_elf_code_off(); }),
      nullptr
    )
  );
  const auto sst1 = [&]() -> AlVal {
    if (al_truthy(uses_jit_p)) {
      return xa_stream_add_ir(xa_air_m4b_jit_compat_ir(), int64_t{4194304}, sst1a);
    } else {
      const auto stubs = xa_air_m4b_nonjit_stubs_ir(rt_kept);
      if (al_is_null(stubs)) {
        return sst1a;
      } else {
        return xa_stream_add_ir(stubs, int64_t{4194304}, sst1a);
      }
    }
  }();
  const auto rpr = xa_air_par_lower_compile_rt(
    rt_rforms,
    "x86-64",
    al_nth(int64_t{2}, raw),
    al_if(al_truthy(uses_jit_p), [&]() { return nullptr; }, [&]() { return bclo_tbl; }),
    rt_data,
    rt_fn_lbl_map,
    nullptr,
    cmod0b,
    sst1,
    index
  );
  const auto cmod0d = al_nth(int64_t{0}, rpr);
  const auto sst2a = al_nth(int64_t{1}, rpr);
  const auto sst2 = [&]() -> AlVal {
    if (al_truthy(uses_jit_p)) {
      return sst2a;
    } else {
      return al_list(
        al_head(sst2a),
        xa_m4b_apply_zero_stub_lbls(xa_air_rt_zero_stub_alts(), al_nth(int64_t{1}, sst2a)),
        al_nth(int64_t{2}, sst2a)
      );
    }
  }();
  const auto bclo_refs = [&]() -> AlVal {
    if (al_truthy(uses_jit_p)) {
      return al_map_keys(bclo_tbl);
    } else if (al_is_pair(al_nth(int64_t{5}, raw))) {
      return xa_air_m4b_merge_bclos(
        bclo_refs0,
        xa_air_rt_bclo_refs_from_lists(
          al_nth(int64_t{2}, rpr),
          al_head(al_nth(int64_t{5}, raw))
        )
      );
    } else {
      return xa_air_m4b_merge_bclos(
        bclo_refs0,
        xa_air_rt_bclo_refs_from_fn_lists(al_nth(int64_t{2}, rpr), rt_data, nullptr, bclo_tbl)
      );
    }
  }();
  const auto jit_syms = [&]() -> AlVal {
    if (al_truthy(uses_jit_p)) {
      const auto rt_data0 = xa_air_m4b_rt_data_opts_tbl(bclo_refs, nullptr, bclo_tbl);
      const auto def_lbls = xa_air_m4b_collect_data_lbls(
        rt_data0,
        xa_lbl_put("xa_bss_base", true, al_nth(int64_t{1}, sst2))
      );
      return xa_air_rt_filter_defined_syms(
        xa_air_rt_jit_syms_x64(rt_fn_lbl_map, xa_be_x64_fpx_user_table()),
        def_lbls,
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  return al_list(cmod0d, sst2, bclo_refs, jit_syms, cli_main_p, rt_kept);
}

/// Parallel worker lowering one slice of user defs to AIR-H and running H-opt -> H2L -> L-opt for M4b Stage 1.
[[nodiscard]] AlVal xa_air_m4b_par_vhl_chunk(auto task) {
  const auto base_did = al_nth(int64_t{0}, task);
  const auto chunk_defs = al_nth(int64_t{1}, task);
  const auto fn_sigs = al_nth(int64_t{2}, task);
  const auto top_fn = al_nth(int64_t{3}, task);
  const auto pure_clo = al_nth(int64_t{4}, task);
  const auto st0 = xa_air_l_mk_st(fn_sigs, AlMap{}, nullptr, base_did);
  const auto st0a = xa_air_l_st_set_opts(st0, pure_clo, nullptr, nullptr, top_fn);
  const auto lr = xa_air_l_lower_defs_loop(chunk_defs, st0a, nullptr);
  if (al_truthy(xa_air_err_p(lr))) {
    return lr;
  } else {
    const auto hfuncs = al_head(al_tail(lr));
    const auto chunk_data = al_tail(al_tail(lr));
    const auto data_kinds = xa_air_h2l_build_data_kinds(chunk_data, AlMap{});
    const auto lfuncs = xa_air_par_vhl_list(hfuncs, data_kinds, nullptr, nullptr);
    return xa_air_ok(al_cons(lfuncs, chunk_data));
  }
}

/// M4b Stage 1: prepare user module, lower & optimize user functions to AIR-L (parallel when large), and detect JIT/bclo usage.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_air_m4b_stage1_user(auto forms, auto caps_str, auto shk, auto pure, auto o2) {
  return xa_air_m4b_stage1_user_mt(forms, caps_str, shk, pure, o2, nullptr);
}

/// `xa-air-m4b-stage1-user` for a multi-target object build (`mt-opts` from xa-mt-opts-mk; nil = stock ELF64).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_air_m4b_stage1_user_mt(auto forms, auto caps_str, auto shk, auto pure, auto o2, auto mt_opts) {
  return xa_air_m4b_stage1_user_mt_opts(forms, caps_str, shk, pure, o2, mt_opts, nullptr);
}

/// Prepare lowered user AIR for multi-target callers, checking it against unprivileged rules under sandboxing or a cap grant.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_air_m4b_stage1_user_mt_opts(auto forms, auto caps_str, auto shk, auto pure, auto o2, auto mt_opts, auto preempt_p) {
  return xa_air_m4b_stage1_user_mt_fpc(
    forms,
    caps_str,
    shk,
    pure,
    o2,
    mt_opts,
    preempt_p,
    nullptr
  );
}

/// `xa-air-m4b-stage1-user-mt-opts` threading an explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil` for CLI fallback).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_air_m4b_stage1_user_mt_fpc(auto forms, auto caps_str, auto shk, auto pure, auto o2, auto mt_opts, auto preempt_p, auto fp_contract) {
  const auto cmod00 = [&]() -> AlVal {
    if (al_is_null(mt_opts)) {
      return xa_xao_cmod_fp_contract_mode(
        xa_air_prep_cmod_opts(forms, caps_str, shk, nullptr, pure, o2, nullptr, nullptr, true),
        fp_contract
      );
    } else {
      return xa_xao_cmod_fp_contract_mode(
        xa_air_prep_cmod_core(
          forms,
          caps_str,
          shk,
          nullptr,
          pure,
          o2,
          nullptr,
          nullptr,
          true,
          xa_air_cli_tc_mode(),
          nullptr,
          nullptr,
          mt_opts
        ),
        fp_contract
      );
    }
  }();
  const auto cmod0 = al_if(al_truthy(preempt_p), [&]() { return xa_cmod_with_acr_preempt(cmod00); }, [&]() { return cmod00; });
  const auto top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), int64_t{0});
  const auto n_f0 = al_fx_add(xa_list_len(xa_cmod_xcmfunord(cmod0)), xa_list_len(xa_cmod_xcmtops(cmod0)));
  const auto fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
  const auto sb = xa_cmod_sandbox_p(cmod0);
  const auto verify_p = al_or(sb, [&]() -> AlVal { return (!al_is_null(xa_cmod_caps(cmod0))); });
  const auto par_p = (al_is_null(sb) &&
    al_is_null(verify_p) &&
    (n_f0 >= int64_t{160}) &&
    al_is_null(xa_air_wproof_module_proposals_p(cmod0)));
  const auto res_pr = [&]() -> AlVal {
    if (al_truthy(par_p)) {
      const auto sr = xa_air_l_scan_cmod(cmod0, top_fn, nullptr);
      if (al_truthy(xa_air_err_p(sr))) {
        throw std::runtime_error(al_str(al_tail(sr)));
      } else {
        const auto fn_sigs = al_nth(int64_t{0}, al_tail(sr));
        const auto defs = al_nth(int64_t{1}, al_tail(sr));
        const auto pure_clo = xa_air_l_cmod_pure_clo_p(cmod0, true);
        const auto n_defs = xa_list_len(defs);
        const auto nworkers = int64_t{8};
        const auto qd = al_div(n_defs, nworkers);
        const auto rd = al_mod(n_defs, nworkers);
        const auto tasks = xa_air_split_chunks_loop(
          defs,
          int64_t{0},
          nworkers,
          qd,
          rd,
          int64_t{0},
          int64_t{1000000},
          fn_sigs,
          top_fn,
          pure_clo,
          nullptr,
          nullptr,
          nullptr
        );
        const auto res_vec = al_pmap(xa_air_m4b_par_vhl_chunk, tasks);
        const auto mpr = xa_air_merge_lower_chunks(res_vec, int64_t{0}, nullptr, nullptr);
        const auto lfuncs = al_head(mpr);
        const auto mod_data = al_tail(mpr);
        const auto fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, int64_t{0});
        const auto cmod0b = xa_air_preintern_data_loop(
          mod_data,
          xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0)
        );
        const auto data_map = xa_air_build_data_map_loop(mod_data, AlMap{});
        const auto lmod = xa_air_mk_mod("module", mod_data, lfuncs, al_list("target-independent"));
        return al_list(fn_lbl_map, cmod0b, data_map, lmod);
      }
    } else {
      const auto lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, al_list("module", true, nullptr));
      const auto hmod = [&]() -> AlVal {
        if (al_truthy(xa_air_err_p(lr))) {
          throw std::runtime_error(al_str(al_tail(lr)));
        } else {
          return al_tail(lr);
        }
      }();
      const auto mod_data = xa_air_mod_data(hmod);
      const auto data_map = xa_air_build_data_map_loop(mod_data, AlMap{});
      const auto lmod = xa_air_opt_compile_hmod(nullptr, hmod);
      const auto lfuncs = xa_air_mod_funcs(lmod);
      const auto fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, int64_t{0});
      const auto cmod0b = xa_air_preintern_data_loop(
        mod_data,
        xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0)
      );
      return al_list(fn_lbl_map, cmod0b, data_map, lmod);
    }
  }();
  const auto fn_lbl_map = al_nth(int64_t{0}, res_pr);
  const auto cmod0b = al_nth(int64_t{1}, res_pr);
  const auto data_map = al_nth(int64_t{2}, res_pr);
  const auto lmod0 = al_nth(int64_t{3}, res_pr);
  const auto bclo_refs0 = xa_air_rt_collect_bclo_refs(lmod0, cmod0b);
  const auto uses_jit_p = xa_air_m4b_mod_uses_jit_p(lmod0, bclo_refs0);
  const auto lmod = al_if(((!al_truthy(uses_jit_p)) && al_is_null(xa_cmod_sandbox_p(cmod0b))), [&]() { return xa_air_opt_no_sb2_mod(lmod0); }, [&]() { return lmod0; });
  [[maybe_unused]] const auto _verify = al_if(al_truthy(verify_p), [&]() { return xa_air_m4b_verify_user(lmod); }, [&]() { return true; });
  return al_list(top_fn, fn_lbl_map, cmod0b, data_map, lmod, uses_jit_p, bclo_refs0);
}

/// Abort before emission if user AIR violates the module verifier's unprivileged rules.
[[nodiscard]] AlVal xa_air_m4b_verify_user(auto lmod) {
  return xa_air_m4b_require_verified(xa_air_verify_mod_opts(lmod, nullptr));
}

/// Convert a verifier failure into a compiler diagnostic before any user code emission.
[[nodiscard]] AlVal xa_air_m4b_require_verified(auto res) {
  if (al_truthy(al_head(res))) {
    return true;
  } else {
    throw std::runtime_error(al_str(xa_air_drv_join_errs(al_nth(int64_t{1}, res), "")));
  }
}

/// Collect exact x86-64 initializer runtime roots required by AIR functions `lfuncs` and module data `mod-data`.
// local
[[nodiscard]] AlVal xa_air_m4b_mod_init_roots(auto lfuncs, auto mod_data) {
  return xa_air_rt_scan_mod_data_roots(
    mod_data,
    true,
    al_if(al_truthy(xa_air_rt_scan_fns_immf_p(lfuncs)), [&]() { return al_list("rt_b_f64"); }, [&]() { return nullptr; })
  );
}

/// Build M4b runtime `.data` shaken directly by all labels referenced by `sst` and `udata` using a pre-built `bclo-tbl`.
// local
[[nodiscard]] AlVal xa_air_m4b_rt_data_for_live_tbl(auto bclo_refs, auto jit_syms, auto uses_jit_p, auto sst, auto udata, auto bclo_tbl) {
  const auto live = [&]() -> AlVal {
    if (al_truthy(uses_jit_p)) {
      return nullptr;
    } else {
      return xa_air_m4b_collect_udata_lbls(
        udata,
        xa_air_m4b_collect_codeacc_lbls(al_nth(int64_t{2}, sst), AlMap{})
      );
    }
  }();
  return xa_air_m4b_rt_data_shaken_tbl(bclo_refs, jit_syms, live, bclo_tbl);
}

/// Build M4b runtime `.data` shaken directly by all labels referenced by `sst` and `udata` (full layout for JIT hosts).
// local
[[nodiscard]] AlVal xa_air_m4b_rt_data_for_live(auto bclo_refs, auto jit_syms, auto uses_jit_p, auto sst, auto udata) {
  return xa_air_m4b_rt_data_for_live_tbl(bclo_refs, jit_syms, uses_jit_p, sst, udata, nullptr);
}

/// M4b Stage 2 (`jit-note-p` reserves the AIR JIT ELF note) reusing a hoisted `bclo-tbl`.
// local
[[nodiscard]] AlVal xa_air_m4b_stage2_rt_opts_tbl(auto lmod, auto cmod0b, auto uses_jit_p, auto bclo_refs0, auto jit_note_p, auto bclo_tbl) {
  const auto lfuncs = al_if((al_truthy(uses_jit_p) || al_is_null(lmod)), [&]() { return nullptr; }, [&]() { return xa_air_mod_funcs(lmod); });
  const auto u_refs = al_if(al_is_null(lfuncs), [&]() { return nullptr; }, [&]() { return xa_air_rt_shake_scan_mod_fns(lfuncs, nullptr); });
  const auto q_roots = al_if((al_truthy(uses_jit_p) || al_is_null(lmod)), [&]() { return nullptr; }, [&]() { return xa_air_m4b_mod_init_roots(lfuncs, xa_air_mod_data(lmod)); });
  return xa_air_m4b_stage2_rt_prep_tbl(
    u_refs,
    cmod0b,
    uses_jit_p,
    bclo_refs0,
    q_roots,
    jit_note_p,
    nullptr,
    true,
    bclo_tbl
  );
}

/// M4b Stage 2 (`jit-note-p` reserves the AIR JIT ELF note): select full or shaken AIR runtime, emit trampolines +
/// compat/stubs, compile RT functions, and collect `rt_jit_symtab`.
[[nodiscard]] AlVal xa_air_m4b_stage2_rt_opts(auto lmod, auto cmod0b, auto uses_jit_p, auto bclo_refs0, auto jit_note_p) {
  return xa_air_m4b_stage2_rt_opts_tbl(lmod, cmod0b, uses_jit_p, bclo_refs0, jit_note_p, nullptr);
}

/// True iff an M4b x86-64 binary is a JIT-capable compiler host (it links the JIT runtime and exports `xa-jit-compile`),
/// so it carries the `M4B_X64_JIT_V01` ELF note that `alien --jit-aln` requires.
/// Get the named export's membership without rebuilding the full ordered exports list.
[[nodiscard]] AlVal xa_air_m4b_jit_note_p(auto uses_jit_p, auto cmod) {
  return al_and(
    uses_jit_p,
    [&]() -> AlVal {
      return al_and(
        xa_sb_has_p("xa-jit-compile", xa_cmod_xcmfuns(cmod)),
        [&]() -> AlVal {
          return al_and(
            xa_str_in_list_p("xa-jit-compile", xa_cmod_xcmfunord(cmod)),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto exports = xa_cmod_xcmexports(cmod);
                if (al_is_null(exports)) {
                  return al_is_null(xa_sb_get_val("xa-jit-compile", xa_cmod_xcmlocals(cmod)));
                } else {
                  return xa_str_in_list_p("xa-jit-compile", exports);
                }
              }();
            }
          );
        }
      );
    }
  );
}

/// M4b Stage 3: compile user AIR-L functions in parallel and append `xa_init_program`.
[[nodiscard]] AlVal xa_air_m4b_stage3_compile(auto lfuncs, auto fn_lbl_map, auto data_map, auto cmod0d, auto top_fn, auto sst2) {
  const auto f_sp = xa_air_split_top_fn(lfuncs, top_fn, xa_cmod_xcmfuns(cmod0d), nullptr, nullptr);
  const auto fpr = xa_air_par_compile_fns(
    al_head(f_sp),
    nullptr,
    fn_lbl_map,
    data_map,
    cmod0d,
    nullptr,
    sst2
  );
  const auto cmod1 = xa_cmod_upd(al_head(fpr), al_sym(":code"), nullptr);
  const auto sst3 = al_tail(fpr);
  const auto tpr = xa_air_compile_top_irs(al_tail(f_sp), fn_lbl_map, data_map, cmod1, nullptr, nullptr);
  const auto ipr = xa_air_m4b_compile_init_program(al_head(tpr), top_fn, sst3);
  const auto modf = al_head(ipr);
  const auto sstf = xa_air_stream_irs(al_tail(tpr), al_tail(ipr));
  return al_cons(modf, sstf);
}

/// Compile forms into a full-featured M4b x86-64 ELF64 binary backed completely by the AIR-compiled runtime, honoring
/// `--profile` (per-function fids; the sequential path also disables inlining), `--check-contracts`, and `--trace`.
/// It first tries the overlapped pipeline (`xa-air-m4b-overlap-elf`). If that raises anything, the canonical sequential
/// pipeline runs instead, outside the trap, so every error (and which error wins) is exactly the canonical one.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_air_m4b_elf_full_prof(auto forms, auto caps_str, auto shk, auto prof, auto pure, auto o2, auto contracts, auto trace_fn) {
  const auto hd = xa_air_prep_cmod_head(
    forms,
    caps_str,
    shk,
    prof,
    pure,
    o2,
    contracts,
    trace_fn,
    true,
    xa_air_cli_tc_mode(),
    nullptr,
    nullptr,
    nullptr
  );
  return xa_air_m4b_elf_from_prep(al_at_c<0>(hd), al_at_c<1>(hd), o2, prof);
}

/// Verified builds materialize a whole user module and never retry with the unchecked fused pipeline.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_air_m4b_elf_from_prep(auto mod1c, auto mres0, auto o2, auto prof) {
  const auto mod = xa_xao_cmod_fp_contract(mod1c);
  if (al_truthy(xa_cli_verify_ir_p())) {
    return xa_air_m4b_verified_cmod_elf(xa_air_prep_cmod_canon_tail(mod, mres0, o2), prof);
  } else {
    const auto r = al_try([=]() -> AlVal {
      return xa_air_m4b_overlap_elf(mod, mres0, o2, prof);
    });
    if (al_equal(al_at_c<0>(r), al_sym("ok"))) {
      return al_at_c<1>(r);
    } else {
      return xa_compile_air_m4b_cmod_elf(xa_air_prep_cmod_canon_tail(mod, mres0, o2), prof);
    }
  }
}

/// Checked twin of `xa-compile-air-m4b-cmod-elf-chk`: the same `-O2` or `-O1` plan and optimization decisions, then one
/// sequential finish that verifies the optimized user AIR and every function's backend IR before emission.
// effects: (!jit !try)
[[nodiscard]] AlVal xa_air_m4b_verified_cmod_elf(auto cmod, auto prof) {
  const auto top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod), int64_t{0});
  const auto o2 = xa_cmod_o2_p(cmod);
  const auto no_inl = xa_air_m4b_no_inline_p(cmod, prof);
  const auto can_opt = ((!al_truthy(xa_cmod_sandbox_p(cmod))) && al_is_null(no_inl));
  const auto inline_p = al_and(o2, [&]() -> AlVal { return can_opt; });
  const auto o1_opt_p = al_and(
    (!al_truthy(o2)),
    [&]() -> AlVal {
      return al_and(
        can_opt,
        [&]() -> AlVal {
          return ((al_fx_add(xa_list_len(xa_cmod_xcmfunord(cmod)), xa_list_len(xa_cmod_xcmtops(cmod))) <= int64_t{4096}) &&
            (!al_truthy(xa_air_m4b_pre_jit_p(cmod))));
        }
      );
    }
  );
  const auto plan = [&]() -> AlVal {
    if (al_truthy(inline_p)) {
      return xa_air_m4b_inline_plan(cmod);
    } else if (al_truthy(o1_opt_p)) {
      return xa_air_m4b_o1_inline_plan(cmod);
    } else {
      return AlMap{};
    }
  }();
  if (al_truthy(inline_p) && (al_len(plan) > int64_t{0})) {
    const auto pk = xa_air_m4b_o2_inline_pick(cmod, plan, top_fn);
    return xa_air_m4b_finish_hmod_ir(
      al_nth(int64_t{0}, pk),
      top_fn,
      nullptr,
      nullptr,
      true,
      xa_air_mk_mod(
        "module",
        al_nth(int64_t{2}, pk),
        al_nth(int64_t{1}, pk),
        al_list("target-independent")
      ),
      true
    );
  } else if (al_truthy(o1_opt_p) &&
    ((al_len(plan) > int64_t{0}) || al_truthy(xa_air_m4b_o1_has_rmv_p(cmod)))) {
    const auto pk = xa_air_m4b_o1_opt_pick(cmod, plan, top_fn);
    return xa_air_m4b_finish_hmod_ir(
      al_nth(int64_t{0}, pk),
      top_fn,
      nullptr,
      nullptr,
      true,
      xa_air_mk_mod(
        "module",
        al_nth(int64_t{2}, pk),
        al_nth(int64_t{1}, pk),
        al_list("target-independent")
      ),
      true
    );
  } else {
    const auto lr = xa_air_l_lower_mod_cmod_opts(cmod, top_fn, al_list("module", true, nullptr));
    const auto hmod = [&]() -> AlVal {
      if (al_truthy(xa_air_err_p(lr))) {
        throw std::runtime_error(al_str(al_tail(lr)));
      } else {
        return al_tail(lr);
      }
    }();
    return xa_air_m4b_finish_hmod_ir(cmod, top_fn, prof, inline_p, no_inl, hmod, true);
  }
}

/// Overlapped back half of `xa-compile-air-m4b-elf-full-prof`: the pure validating type check (the `-O2` declared-type
/// precheck when it applies, else the final pass's generic checker) is deferred into the parallel codegen wave as one
/// more task. Every path runs a pending check before returning, and deferring changes no module, so a returned ELF is
/// byte-identical to the canonical one; on any raise the caller falls back to the canonical pipeline.
// effects: (!jit !try)
[[nodiscard]] AlVal xa_air_m4b_overlap_elf(auto mod1c, auto mres0, auto o2, auto prof) {
  const auto chk0 = al_if((al_truthy(o2) && al_truthy(xa_o2_precheck_applies_p(mod1c))), [&]() { return al_list(al_sym("o2pre"), mod1c, mres0); }, [&]() { return nullptr; });
  const auto tl = xa_air_prep_cmod_tail(mod1c, mres0, o2, (!al_list_empty(chk0)), al_list_empty(chk0));
  const auto chk = al_if(al_list_empty(chk0), [&]() { return al_tail(tl); }, [&]() { return chk0; });
  return xa_compile_air_m4b_cmod_elf_chk(al_head(tl), prof, chk);
}

/// Test whether a lowercased symbol name is one of the four JIT/sandbox builtins requiring the full runtime.
[[nodiscard]] AlVal xa_air_m4b_jit_bi_name_p(auto nm) {
  return (al_equal(nm, "xa-jit-call") ||
    al_equal(nm, "xa-jit-sandbox") ||
    al_equal(nm, "xa-jit-sandbox-stats") ||
    al_equal(nm, "xa-jit-sandbox-isolated"));
}

/// Check whether any symbol inside an S-expression binder/pattern tree matches a JIT builtin name.
[[nodiscard]] AlVal xa_air_m4b_sexp_has_jit_bi_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      if (al_truthy(xa_air_m4b_jit_bi_name_p(al_str(x)))) {
        return true;
      } else {
        return xa_air_m4b_sexp_has_jit_bi_p(rem);
      }
    } else if (al_is_pair(x)) {
      return xa_air_m4b_sexp_has_jit_bi_p(al_cons(al_head(x), al_cons(al_tail(x), rem)));
    } else {
      return xa_air_m4b_sexp_has_jit_bi_p(rem);
    }
  }
}

/// Push each element of a proper or dotted expression list onto the scan worklist `stk`.
[[nodiscard]] AlVal xa_air_m4b_push_elems(auto xs, auto stk) {
  if (al_is_pair(xs)) {
    return xa_air_m4b_push_elems(al_tail(xs), al_cons(al_head(xs), stk));
  } else {
    return stk;
  }
}

/// Check whether any binder LHS in a `let`/`let*`/`par-let` binding list shadows a JIT builtin name, pushing RHS expressions onto `stk`.
[[nodiscard]] AlVal xa_air_m4b_scan_let_bnds(auto bnds, auto stk) {
  if (al_is_null(al_is_pair(bnds))) {
    return al_cons(nullptr, stk);
  } else if (al_is_pair(al_head(bnds))) {
    const auto b = al_head(bnds);
    if (al_truthy(xa_air_m4b_sexp_has_jit_bi_p(al_list(al_head(b))))) {
      return al_cons(true, nullptr);
    } else {
      return xa_air_m4b_scan_let_bnds(al_tail(bnds), xa_air_m4b_push_elems(al_tail(b), stk));
    }
  } else {
    return xa_air_m4b_scan_let_bnds(al_tail(bnds), stk);
  }
}

/// Check whether any `match` arm pattern shadows a JIT builtin name, pushing arm body expressions onto `stk`.
[[nodiscard]] AlVal xa_air_m4b_scan_match_arms(auto arms, auto stk) {
  if (al_is_null(al_is_pair(arms))) {
    return al_cons(nullptr, stk);
  } else if (al_is_pair(al_head(arms))) {
    const auto arm = al_head(arms);
    if (al_truthy(xa_air_m4b_sexp_has_jit_bi_p(al_list(al_head(arm))))) {
      return al_cons(true, nullptr);
    } else {
      return xa_air_m4b_scan_match_arms(al_tail(arms), xa_air_m4b_push_elems(al_tail(arm), stk));
    }
  } else {
    return xa_air_m4b_scan_match_arms(al_tail(arms), stk);
  }
}

/// Push test and body expressions of every `cond` clause onto `stk` without treating clauses as call forms.
[[nodiscard]] AlVal xa_air_m4b_push_cond_cls(auto cls, auto stk) {
  if (al_is_null(al_is_pair(cls))) {
    return stk;
  } else if (al_is_pair(al_head(cls))) {
    return xa_air_m4b_push_cond_cls(al_tail(cls), xa_air_m4b_push_elems(al_head(cls), stk));
  } else {
    return xa_air_m4b_push_cond_cls(al_tail(cls), stk);
  }
}

/// Push body expressions of every `case` clause onto `stk`, skipping quoted datum key heads.
[[nodiscard]] AlVal xa_air_m4b_push_case_cls(auto cls, auto stk) {
  if (al_is_null(al_is_pair(cls))) {
    return stk;
  } else if (al_is_pair(al_head(cls))) {
    return xa_air_m4b_push_case_cls(
      al_tail(cls),
      xa_air_m4b_push_elems(al_tail(al_head(cls)), stk)
    );
  } else {
    return xa_air_m4b_push_case_cls(al_tail(cls), stk);
  }
}

/// Scan an unquoted expression worklist for unshadowed `(xa-jit-call ...)` / `(xa-jit-sandbox* ...)` calls.
[[nodiscard]] AlVal xa_air_m4b_expr_jit_scan(auto stk, auto found) {
  if (al_is_null(stk)) {
    return found;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(x)) {
      return xa_air_m4b_expr_jit_scan(rem, found);
    } else {
      const auto hd = al_head(x);
      const auto tl = al_tail(x);
      if (!al_is_sym(hd)) {
        return xa_air_m4b_expr_jit_scan(al_cons(hd, xa_air_m4b_push_elems(tl, rem)), found);
      } else if (al_eq(hd, al_sym("quote"))) {
        return xa_air_m4b_expr_jit_scan(rem, found);
      } else if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("let*")) || al_eq(hd, al_sym("par-let"))) &&
        al_is_pair(tl)) {
        const auto br = xa_air_m4b_scan_let_bnds(al_head(tl), xa_air_m4b_push_elems(al_tail(tl), rem));
        if (al_truthy(al_head(br))) {
          return nullptr;
        } else {
          return xa_air_m4b_expr_jit_scan(al_tail(br), found);
        }
      } else if ((al_eq(hd, al_sym("lambda")) || al_eq(hd, al_sym("mv-let")) || al_eq(hd, al_sym("bind"))) &&
        al_is_pair(tl)) {
        if (al_truthy(xa_air_m4b_sexp_has_jit_bi_p(al_list(al_head(tl))))) {
          return nullptr;
        } else {
          return xa_air_m4b_expr_jit_scan(xa_air_m4b_push_elems(al_tail(tl), rem), found);
        }
      } else if (al_eq(hd, al_sym("match")) && al_is_pair(tl)) {
        const auto mr = xa_air_m4b_scan_match_arms(al_tail(tl), al_cons(al_head(tl), rem));
        if (al_truthy(al_head(mr))) {
          return nullptr;
        } else {
          return xa_air_m4b_expr_jit_scan(al_tail(mr), found);
        }
      } else if (al_eq(hd, al_sym("cond"))) {
        return xa_air_m4b_expr_jit_scan(xa_air_m4b_push_cond_cls(tl, rem), found);
      } else if (al_eq(hd, al_sym("case")) && al_is_pair(tl)) {
        return xa_air_m4b_expr_jit_scan(
          xa_air_m4b_push_case_cls(al_tail(tl), al_cons(al_head(tl), rem)),
          found
        );
      } else {
        const auto hn = al_str(hd);
        if (al_equal(hn, "__xa_vec_lit")) {
          return xa_air_m4b_expr_jit_scan(rem, found);
        } else if ((!(al_equal(hn, "xa-jit-call"))) && al_truthy(xa_air_m4b_jit_bi_name_p(hn))) {
          return xa_air_m4b_expr_jit_scan(xa_air_m4b_push_elems(tl, rem), true);
        } else {
          return xa_air_m4b_expr_jit_scan(xa_air_m4b_push_elems(tl, rem), found);
        }
      }
    }
  }
}

/// Scan reachable module functions for any unshadowed call to a JIT builtin so full RT linking can overlap user codegen.
[[nodiscard]] AlVal xa_air_m4b_defuns_jit_call_p(auto names, auto funs) {
  if (al_is_null(names)) {
    return nullptr;
  } else {
    const auto frec = al_tail(xa_sb_get(al_head(names), funs));
    const auto pnames = xa_param_names_list(al_nth(int64_t{2}, frec), nullptr);
    if ((!al_truthy(xa_air_m4b_sexp_has_jit_bi_p(pnames))) &&
      al_truthy(xa_air_m4b_expr_jit_scan(al_nth(int64_t{3}, frec), nullptr))) {
      return true;
    } else {
      return xa_air_m4b_defuns_jit_call_p(al_tail(names), funs);
    }
  }
}

/// Conservative zero-false-positive pre-JIT check on `cmod0`: true if a JIT host entrypoint is defined or an unshadowed JIT builtin call exists.
[[nodiscard]] AlVal xa_air_m4b_pre_jit_p(auto cmod0) {
  const auto funs0 = xa_cmod_xcmfuns(cmod0);
  if ((!(al_is_null(xa_sb_get("xa-jit-compile", funs0)))) ||
    (!(al_is_null(xa_sb_get("xa-jit-compile-sandbox", funs0)))) ||
    (!(al_is_null(xa_sb_get("xa_jit_compile", funs0)))) ||
    (!(al_is_null(xa_sb_get("xa_jit_compile_sandbox", funs0))))) {
    return true;
  } else if ((!(al_is_null(xa_sb_get("xa-jit-call", funs0)))) ||
    (!(al_is_null(xa_sb_get("xa-jit-sandbox", funs0)))) ||
    (!(al_is_null(xa_sb_get("xa-jit-sandbox-stats", funs0)))) ||
    (!(al_is_null(xa_sb_get("xa-jit-sandbox-isolated", funs0))))) {
    return nullptr;
  } else if (al_truthy(xa_air_m4b_expr_jit_scan(xa_cmod_xcmtops(cmod0), nullptr))) {
    return true;
  } else {
    return xa_air_m4b_defuns_jit_call_p(xa_cmod_xcmfunord(cmod0), funs0);
  }
}

/// Check whether an AIR operand list contains an `imm-sym` (including nested `blk-ref`/`sw-arm` args) referencing any
/// JIT/sandbox runtime routine, closure, or AIR-H sandbox builtin name.
[[nodiscard]] AlVal xa_air_m4b_ops_jit_p(auto ops) {
  if (al_is_null(ops)) {
    return nullptr;
  } else {
    const auto o = al_head(ops);
    const auto tg = al_if(al_is_pair(o), [&]() { return al_head(o); }, [&]() { return nullptr; });
    if (al_eq(tg, al_sym("imm-sym")) &&
      al_truthy([&]() -> AlVal {
        const auto s = al_str(al_nth(int64_t{1}, o));
        return al_or(
          xa_air_m4b_full_runtime_ref_p(s),
          [&]() -> AlVal {
            return (al_equal(s, "xa-jit-sandbox") ||
              al_equal(s, "xa-jit-sandbox-stats") ||
              al_equal(s, "xa-jit-sandbox-isolated"));
          }
        );
      }())) {
      return true;
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_m4b_ops_jit_p(xa_append_fast(al_nth(int64_t{2}, o), al_tail(ops)));
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_m4b_ops_jit_p(al_cons(al_nth(int64_t{2}, o), al_tail(ops)));
    } else {
      return xa_air_m4b_ops_jit_p(al_tail(ops));
    }
  }
}

/// Check whether any instruction in a block instruction vector references a JIT runtime symbol.
[[nodiscard]] AlVal xa_air_m4b_insts_jit_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_air_m4b_ops_jit_p(xa_air_inst_args(al_at(insts, i))))) {
    return true;
  } else {
    return xa_air_m4b_insts_jit_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// Check whether any block of a lowered AIR function references a JIT runtime symbol.
[[nodiscard]] AlVal xa_air_m4b_blks_jit_p(auto blks, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto b = al_at(blks, i);
    const auto ins = xa_air_blk_insts(b);
    if (al_truthy(xa_air_m4b_insts_jit_p(ins, int64_t{0}, al_len(ins))) ||
      al_truthy(xa_air_m4b_ops_jit_p(xa_air_term_args(xa_air_blk_term(b))))) {
      return true;
    } else {
      return xa_air_m4b_blks_jit_p(blks, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Exact JIT-requirement check over already-lowered AIR-H functions (exits on first JIT reference).
[[nodiscard]] AlVal xa_air_m4b_hfuncs_jit_p(auto fns) {
  if (al_is_null(fns)) {
    return nullptr;
  } else {
    const auto fn = al_head(fns);
    const auto blks = xa_air_fn_blocks(fn);
    if (al_truthy(xa_air_rt_jit_fn_name_p(xa_air_fn_name(fn))) ||
      al_truthy(xa_air_m4b_blks_jit_p(blks, int64_t{0}, al_len(blks)))) {
      return true;
    } else {
      return xa_air_m4b_hfuncs_jit_p(al_tail(fns));
    }
  }
}

/// Parallel fused worker compiling a slice of already-lowered AIR-H functions (H-opt -> H2L -> L-opt -> BE -> stream).
/// Supports `hoist-bclo = 'raw` (avoids cloning the 521-entry bclo HAMT across workers) and optional 7th `wopts` flag
/// `want-meta` returning `(nm fn-params b0-params)` for post-wave `hrel` validation.
[[nodiscard]] AlVal xa_air_m4b_par_fused_hfunc_chunk(auto task) {
  const auto base_id = al_nth(int64_t{0}, task);
  const auto chunk_hfuncs = al_nth(int64_t{1}, task);
  const auto cmodw = al_nth(int64_t{2}, task);
  const auto data_kinds = al_nth(int64_t{3}, task);
  const auto flm_in = al_nth(int64_t{4}, task);
  const auto fn_lbl_map = al_if(((!al_is_null(flm_in)) && al_has(flm_in, al_sym("xa-fpx-preconditions"))), [&]() { return flm_in; }, [&]() { return xa_be_x64_fpx_label_map(flm_in); });
  const auto data_map = al_nth(int64_t{5}, task);
  const auto top_fn = al_nth(int64_t{6}, task);
  const auto wopts = al_nth(int64_t{7}, task);
  const auto init_jit_p = al_nth(int64_t{0}, wopts);
  const auto prof = al_nth(int64_t{1}, wopts);
  const auto wt2 = al_tail(al_tail(wopts));
  const auto hoist_bclo = al_if(al_is_pair(wt2), [&]() { return al_head(wt2); }, [&]() { return nullptr; });
  const auto hoist_tgt = al_if((al_is_pair(wt2) && al_is_pair(al_tail(wt2))), [&]() { return al_head(al_tail(wt2)); }, [&]() { return nullptr; });
  const auto kd_ctx = al_if((al_is_pair(wt2) && al_is_pair(al_tail(wt2)) && al_is_pair(al_tail(al_tail(wt2)))), [&]() { return al_head(al_tail(al_tail(wt2))); }, [&]() { return nullptr; });
  const auto wt5 = al_if((al_is_pair(wt2) && al_is_pair(al_tail(wt2)) && al_is_pair(al_tail(al_tail(wt2)))), [&]() { return al_tail(al_tail(al_tail(wt2))); }, [&]() { return nullptr; });
  const auto ptw_facts = al_if(al_is_pair(wt5), [&]() { return al_head(wt5); }, [&]() { return nullptr; });
  const auto want_meta = al_and(
    al_is_pair(wt5),
    [&]() -> AlVal {
      return al_and(al_is_pair(al_tail(wt5)), [&]() -> AlVal { return al_head(al_tail(wt5)); });
    }
  );
  const auto m0 = xa_cmod_upd(
    cmodw,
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
    nullptr,
    al_sym(":dbg"),
    xa_dws_dbg_worker(xa_cmod_xcmdbg(cmodw), base_id)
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
  const auto res = xa_air_m4b_par_fused_chunk_loop_meta(
    chunk_hfuncs,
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
    kd_ctx,
    ptw_facts,
    want_meta
  );
  const auto mf = al_nth(int64_t{0}, res);
  const auto csst = al_nth(int64_t{1}, res);
  const auto sdefs = al_nth(int64_t{2}, res);
  const auto jit0 = al_nth(int64_t{3}, res);
  const auto bseen0 = al_nth(int64_t{4}, res);
  const auto bacc0 = al_nth(int64_t{5}, res);
  const auto rt_refs = al_nth(int64_t{6}, res);
  const auto hmeta = al_nth(int64_t{7}, res);
  const auto mfd = xa_cmod_xcmdata(mf);
  const auto mfq = xa_cmod_xcmquos(mf);
  const auto b2 = al_if((al_truthy(jit0) || al_is_null(mfd)), [&]() { return al_cons(bseen0, bacc0); }, [&]() { return xa_air_m4b_scan_sexp_bclos(mfd, bclo_tbl, bseen0, bacc0); });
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
  if (al_truthy(want_meta)) {
    return al_list(
      pchunk,
      jit_f,
      bclos,
      al_if(al_truthy(jit_f), [&]() { return nullptr; }, [&]() { return rt_refs; }),
      hmeta
    );
  } else {
    return al_list(
      pchunk,
      jit_f,
      bclos,
      al_if(al_truthy(jit_f), [&]() { return nullptr; }, [&]() { return rt_refs; })
    );
  }
}

/// Single-worker full-JIT RT compiler running inside the unified `pmap-vec` wave: loads raw RT forms, pre-interns
/// RT data, parses the template table, links all routines (with live fallback), packs bytes, and builds JIT sym candidates.
[[nodiscard]] AlVal xa_comp_rt_par_full_worker(auto task) {
  const auto base_id = al_nth(int64_t{0}, task);
  const auto mod1b = al_nth(int64_t{1}, task);
  const auto rt_fast = xa_comp_rt_full_fast();
  const auto rt_data = al_nth(int64_t{0}, rt_fast);
  const auto rt_rforms = al_nth(int64_t{1}, rt_fast);
  const auto rt_fn_lbl_map = al_nth(int64_t{3}, rt_fast);
  const auto m0a = xa_cmod_upd(
    mod1b,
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
    nullptr
  );
  const auto m0 = xa_air_preintern_data_loop(rt_data, m0a);
  const auto tmpl = xa_comp_tmpl_index(xa_air_m4b_tmpl_texts());
  const auto starts = xa_comp_rt_tmpl_starts(rt_rforms, tmpl, m0, nullptr);
  const auto res = [&]() -> AlVal {
    if (!al_is_null(starts)) {
      return xa_comp_rt_tmpl_chunk_loop(
        starts,
        xa_cmod_xcmid(m0),
        m0,
        int64_t{0},
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        tmpl
      );
    } else {
      const auto full_forms = xa_air_rt_full_merged_forms();
      const auto sigs = xa_air_rt_scan_mod_sigs(full_forms, xa_air_rt_default_sigs());
      const auto full_lbl_map = xa_air_rt_add_tramp_lbls(xa_air_rt_hdr_lbl_loop(full_forms, AlMap{}));
      const auto rt_dm = xa_be_x64_build_data_map_loop(rt_data, AlMap{});
      const auto target = xa_air_ra_target_x64();
      return xa_air_par_rt_lower_compile_loop(
        rt_rforms,
        "x86-64",
        sigs,
        nullptr,
        full_lbl_map,
        rt_dm,
        m0,
        xa_stream_new(int64_t{0}, nullptr),
        nullptr,
        target,
        nullptr,
        tmpl
      );
    }
  }();
  const auto mf = al_nth(int64_t{0}, res);
  const auto csst = al_nth(int64_t{1}, res);
  const auto cpos0 = al_head(csst);
  const auto cpad = xa_align32_pad(cpos0);
  const auto cpos = al_fx_add(cpos0, cpad);
  const auto cacc = xa_push_nops(cpad, al_nth(int64_t{2}, csst));
  const auto packed = xa_par_pack_cacc(cacc, int64_t{0}, nullptr, nullptr);
  return al_list(
    cpos,
    al_nth(int64_t{0}, packed),
    al_nth(int64_t{1}, packed),
    al_nth(int64_t{2}, packed),
    al_nth(int64_t{2}, res),
    xa_cmod_xcmcold(mf),
    xa_cmod_xcmsymord(mf),
    xa_cmod_xcmstrord(mf),
    xa_cmod_xcmbigord(mf),
    xa_cmod_xcmquos(mf),
    xa_cmod_xcmdata(mf),
    xa_air_rt_jit_syms_x64(rt_fn_lbl_map, xa_be_x64_fpx_user_table())
  );
}

/// Unified single-wave worker dispatching user def chunks, user AIR-H chunks, the full RT worker, and a deferred
/// frontend type check (`tychk`, see `xa-air-run-deferred-chk`) in one `pmap-vec`.
[[nodiscard]] AlVal xa_air_m4b_unified_worker(auto task) {
  const auto tag = al_head(task);
  if (al_eq(tag, al_sym("tychk"))) {
    return xa_air_run_deferred_chk(al_tail(task));
  } else if (al_eq(tag, al_sym("rt-full"))) {
    return xa_comp_rt_par_full_worker(al_tail(task));
  } else if (al_eq(tag, al_sym("rt"))) {
    return xa_comp_rt_par_tmpl_chunk(al_tail(task));
  } else if (al_eq(tag, al_sym("hfn"))) {
    return al_head(xa_air_m4b_par_fused_hfunc_chunk(al_tail(task)));
  } else {
    return al_head(xa_air_m4b_par_fused_chunk(al_tail(task)));
  }
}

/// Pack LPT def chunks into a list of `xa-air-m4b-par-fused-chunk` tasks (tagged with `tag` when non-nil).
[[nodiscard]] AlVal xa_air_m4b_mk_def_tasks(auto chunks, auto k, auto id0, auto cmodw, auto fn_sigs, auto fn_lbl_map0, auto top_fn, auto wopts, auto tag, auto acc) {
  if (al_is_null(chunks)) {
    return al_reverse(acc);
  } else {
    const auto raw = al_list(
      k,
      (id0 + ((k + int64_t{1}) * int64_t{10000000})),
      ((k + int64_t{1}) * int64_t{1000000}),
      al_head(chunks),
      cmodw,
      fn_sigs,
      fn_lbl_map0,
      top_fn,
      wopts
    );
    const auto item = al_if(al_is_null(tag), [&]() { return raw; }, [&]() { return al_cons(tag, raw); });
    return xa_air_m4b_mk_def_tasks(
      al_tail(chunks),
      al_fx_add(k, int64_t{1}),
      id0,
      cmodw,
      fn_sigs,
      fn_lbl_map0,
      top_fn,
      wopts,
      tag,
      al_cons(item, acc)
    );
  }
}

/// Pack LPT AIR-H function chunks into a list of `xa-air-m4b-par-fused-hfunc-chunk` tasks (tagged with `tag` when non-nil).
[[nodiscard]] AlVal xa_air_m4b_mk_hfn_tasks(auto chunks, auto k, auto id0, auto cmodw, auto data_kinds, auto fn_lbl_map, auto data_map, auto top_fn, auto wopts, auto tag, auto acc) {
  if (al_is_null(chunks)) {
    return al_reverse(acc);
  } else {
    const auto raw = al_list(
      (id0 + ((k + int64_t{1}) * int64_t{10000000})),
      al_head(chunks),
      cmodw,
      data_kinds,
      fn_lbl_map,
      data_map,
      top_fn,
      wopts
    );
    const auto item = al_if(al_is_null(tag), [&]() { return raw; }, [&]() { return al_cons(tag, raw); });
    return xa_air_m4b_mk_hfn_tasks(
      al_tail(chunks),
      al_fx_add(k, int64_t{1}),
      id0,
      cmodw,
      data_kinds,
      fn_lbl_map,
      data_map,
      top_fn,
      wopts,
      tag,
      al_cons(item, acc)
    );
  }
}

/// `pmap-vec` worker for a non-JIT fused wave: dispatches deferred type check (`tychk`), runtime prep (`rtprep`),
/// `bclo-tbl` construction (`bclotbl`), `ipa-hrel`/`kd-seeds`, order-preserving small-module buckets, and fused chunks.
[[nodiscard]] AlVal xa_air_m4b_chk_wave_worker(auto task) {
  const auto tag = al_head(task);
  if (al_eq(tag, al_sym("tychk"))) {
    return xa_air_run_deferred_chk(al_tail(task));
  } else if (al_eq(tag, al_sym("rtprep"))) {
    return xa_air_m4b_rt_prep(al_tail(task));
  } else if (al_eq(tag, al_sym("bclotbl"))) {
    return xa_air_rt_bclo_table();
  } else if (al_eq(tag, al_sym("hrel"))) {
    return xa_air_ipa_hrel_mod(al_head(al_tail(task)), al_tail(al_tail(task)));
  } else if (al_eq(tag, al_sym("kdseeds"))) {
    return xa_air_opt_kd_collect_seeds(al_head(al_tail(task)), al_tail(al_tail(task)));
  } else if (al_eq(tag, al_sym("kdscan"))) {
    return xa_air_m4b_kd_scan_only(al_head(al_tail(task)), al_tail(al_tail(task)));
  } else if (al_eq(tag, al_sym("h2l"))) {
    return xa_air_m4b_par_h2l_bucket(al_tail(task));
  } else if (al_eq(tag, al_sym("hl1"))) {
    return xa_air_m4b_par_hl1_bucket(al_tail(task));
  } else if (al_eq(tag, al_sym("lpre"))) {
    return xa_air_m4b_par_lpre_bucket(al_tail(task));
  } else if (al_eq(tag, al_sym("lpost"))) {
    return xa_air_m4b_par_lpost_bucket(al_tail(task));
  } else if (al_eq(tag, al_sym("r2post"))) {
    return xa_air_m4b_par_r2post_bucket(al_tail(task));
  } else if (al_eq(tag, al_sym("hfn"))) {
    return xa_air_m4b_par_fused_hfunc_chunk(al_tail(task));
  } else {
    return xa_air_m4b_par_fused_chunk(al_tail(task));
  }
}

/// Runtime work a shaken static M4b compile needs from no user runtime reference, run as one more task of the fused user
/// wave (a worker that finished its chunks takes it while the slowest chunk finishes) instead of on the critical path
/// after the wave: the trampoline stream at the static code offset, the parsed non-PAL portable data records with their
/// builtin closures, the builtin closures of a module's data and quotes and of AIR data, the template index and the
/// template reachability closure of the roots every static ELF keeps (nil without complete templates). Transferring
/// them back costs the main thread far less than building them. `task` is (cmodp-or-nil ir-data-or-nil cli-main-p o2-p).
/// Returns #(trampoline-sst data-items cmod-bclos data-bclos visited index cli-main-p compact-p).
[[nodiscard]] AlVal xa_air_m4b_rt_prep(auto task) {
  return xa_air_m4b_rt_prep_index(task, xa_comp_tmpl_index(xa_air_m4b_tmpl_texts()));
}

/// `xa-air-m4b-rt-prep` over a given template index (the template generator checks freshly built tables with it).
[[nodiscard]] AlVal xa_air_m4b_rt_prep_index(auto task, auto index) {
  const auto cmodp = al_nth(int64_t{0}, task);
  const auto md = al_nth(int64_t{1}, task);
  const auto cli_main_p = al_nth(int64_t{2}, task);
  const auto bclo_tbl = xa_air_rt_bclo_table();
  const auto pal = xa_air_rt_pal_data();
  const auto compact_p = true;
  const auto prep_alts = al_cons(al_cons("rt_sb_unlock_locks", "rt_sb_unlock_locks_nopar"), xa_air_rt_standalone_jit_alts());
  const auto li = xa_air_m4b_tmpl_standalone_link_info_alts(index, prep_alts);
  return std::vector<AlVal>{
    xa_stream_add_ir(
      xa_air_m4b_trampoline_ir_opts(cli_main_p),
      int64_t{4194304},
      xa_stream_new(xa_elf_code_off(), nullptr)
    ),
    xa_air_rt_static_data_items(
      xa_air_rt_full_data_forms_pal(pal),
      xa_air_m4b_static_pal_labels(pal),
      bclo_tbl,
      nullptr
    ),
    al_if(al_is_null(cmodp), [&]() { return nullptr; }, [&]() { return xa_air_rt_collect_bclo_refs(nullptr, cmodp); }),
    al_if(al_is_null(md), [&]() { return nullptr; }, [&]() { return al_reverse(al_tail(xa_air_rt_scan_sexp_bclos(md, bclo_tbl, AlMap{}, nullptr))); }),
    [&]() -> AlVal {
      if (al_is_null(li)) {
        return nullptr;
      } else {
        return xa_air_m4b_tmpl_reach(
          xa_air_m4b_tmpl_err_roots(
            al_head(li),
            xa_rev_prepend(xa_air_rt_shake_core_roots(), xa_air_m4b_static_rt_roots())
          ),
          AlMap{},
          al_nth(int64_t{2}, li),
          al_head(al_tail(li)),
          bclo_tbl,
          index
        );
      }
    }(),
    index,
    cli_main_p,
    compact_p,
  };
}

/// The PAL-only data labels a static x86-64 ELF drops unconditionally (keeping `rt_d_ffi_*` gated by `rt_ffi_trap_msg`).
[[nodiscard]] AlVal xa_air_m4b_static_pal_labels(auto pal) {
  if (al_truthy(xa_air_rt_static_target_p("x86-64"))) {
    return xa_air_rt_pal_nonffi_label_set(pal, AlMap{});
  } else {
    return AlMap{};
  }
}

/// Collect `v[i..k)` into a fresh vector, walking `k` down (used to drop the deferred-check slot from wave results).
[[nodiscard]] AlVal xa_air_vec_from_loop(auto v, auto i, auto k, auto acc) {
  if (k <= i) {
    return xa_air_list_to_vec(acc);
  } else {
    return xa_air_vec_from_loop(
      v,
      i,
      al_fx_sub(k, int64_t{1}),
      al_cons(al_at(v, al_fx_sub(k, int64_t{1})), acc)
    );
  }
}

/// Scan a `cmod`'s data and quote lists for builtin-closure references using a pre-built `bclo-tbl`.
// local
[[nodiscard]] AlVal xa_air_m4b_cmod_bclos_tbl(auto cmod, auto bclo_tbl) {
  const auto d = xa_cmod_xcmdata(cmod);
  const auto q = xa_cmod_xcmquos(cmod);
  if (al_is_null(d) && al_is_null(q)) {
    return nullptr;
  } else {
    const auto r0 = al_if(al_is_null(d), [&]() { return al_cons(AlMap{}, nullptr); }, [&]() { return xa_air_rt_scan_sexp_bclos(d, bclo_tbl, AlMap{}, nullptr); });
    const auto r1 = al_if(al_is_null(q), [&]() { return r0; }, [&]() { return xa_air_rt_scan_sexp_bclos(q, bclo_tbl, al_head(r0), al_tail(r0)); });
    return al_reverse(al_tail(r1));
  }
}

/// Results of a fused wave `tasks` (`hfn` or `def` chunk tasks) plus optional runtime preparation task `prep`
/// and deferred type check `chk`. Places `tychk` (and `rtprep` when present) at the head of the task vector so
/// long validation runs overlap from t=0 instead of forming a wave-end straggler. Returns (chunk-results . preparation).
[[nodiscard]] AlVal xa_air_m4b_pmap_fused(auto tasks, auto tag, auto chk, auto prep) {
  const auto n = al_len(tasks);
  if (al_is_null(prep) && al_is_null(chk)) {
    return al_cons(al_pmap(al_if(al_eq(tag, al_sym("hfn")), [&]() { return xa_air_m4b_par_fused_hfunc_chunk; }, [&]() { return xa_air_m4b_par_fused_chunk; }), tasks), nullptr);
  } else if (al_is_null(prep)) {
    const auto tlist = al_cons(al_cons(al_sym("tychk"), chk), xa_air_m4b_tag_tasks_loop(tasks, tag, al_fx_sub(n, int64_t{1}), nullptr));
    const auto rv = al_pmap(xa_air_m4b_chk_wave_worker, xa_air_list_to_vec(tlist));
    return al_cons(xa_air_vec_from_loop(rv, int64_t{1}, al_fx_add(n, int64_t{1}), nullptr), nullptr);
  } else if (al_is_null(chk)) {
    const auto tlist = al_cons(al_cons(al_sym("rtprep"), prep), xa_air_m4b_tag_tasks_loop(tasks, tag, al_fx_sub(n, int64_t{1}), nullptr));
    const auto rv = al_pmap(xa_air_m4b_chk_wave_worker, xa_air_list_to_vec(tlist));
    return al_cons(xa_air_vec_from_loop(rv, int64_t{1}, al_fx_add(n, int64_t{1}), nullptr), al_at_c<0>(rv));
  } else {
    const auto tlist = al_cons(al_cons(al_sym("tychk"), chk), al_cons(al_cons(al_sym("rtprep"), prep), xa_air_m4b_tag_tasks_loop(tasks, tag, al_fx_sub(n, int64_t{1}), nullptr)));
    const auto rv = al_pmap(xa_air_m4b_chk_wave_worker, xa_air_list_to_vec(tlist));
    return al_cons(xa_air_vec_from_loop(rv, int64_t{2}, al_fx_add(n, int64_t{2}), nullptr), al_at_c<1>(rv));
  }
}

/// Tag every task of `tasks[0..i]` with `tag`, preserving order.
[[nodiscard]] AlVal xa_air_m4b_tag_tasks_loop(auto tasks, auto tag, auto i, auto acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    return xa_air_m4b_tag_tasks_loop(
      tasks,
      tag,
      al_fx_sub(i, int64_t{1}),
      al_cons(al_cons(tag, al_at(tasks, i)), acc)
    );
  }
}

/// Execute User chunks, optional Top chunk, and the single full RT worker in ONE `pmap-vec` wave for full-JIT builds,
/// hiding all RT loading, template indexing, and linking completely behind user codegen, then emit the deterministic ELF64.
/// A pending deferred type check `chk` runs at task index 0 so it never becomes a tail straggler after user chunks.
[[nodiscard]] AlVal xa_air_m4b_finish_unified_jit(auto cmodp, auto top_fn, auto user_tasks, auto top_task, auto k_user, auto id_base, auto chk) {
  const auto has_top = (!al_is_null(top_task));
  const auto rt_off = al_if(al_truthy(has_top), [&]() { return al_fx_add(k_user, int64_t{1}); }, [&]() { return k_user; });
  const auto cmodw_rt = xa_air_strip_cmod_worker(cmodp, xa_cmod_xcmprof(cmodp));
  const auto id_rt = (id_base + ((rt_off + int64_t{3}) * int64_t{10000000}));
  const auto rt_task = al_cons(al_sym("rt-full"), al_list(id_rt, cmodw_rt));
  const auto tail_tasks = al_if(al_truthy(has_top), [&]() { return al_list(top_task, rt_task); }, [&]() { return al_list(rt_task); });
  const auto all_list = xa_append_fast(user_tasks, tail_tasks);
  const auto res_vec = [&]() -> AlVal {
    if (al_is_null(chk)) {
      return al_pmap(xa_air_m4b_unified_worker, xa_air_list_to_vec(all_list));
    } else {
      const auto rv = al_pmap(xa_air_m4b_unified_worker, xa_air_list_to_vec(al_cons(al_cons(al_sym("tychk"), chk), all_list)));
      return xa_air_vec_from_loop(rv, int64_t{1}, al_len(rv), nullptr);
    }
  }();
  const auto jit_note_p = xa_air_m4b_jit_note_p(true, cmodp);
  const auto sst0 = xa_stream_new(
    al_if(al_truthy(jit_note_p), [&]() { return xa_elf_air_jit_code_off(); }, [&]() { return xa_elf_code_off(); }),
    nullptr
  );
  const auto sst1a = xa_stream_add_ir(xa_air_m4b_trampoline_ir(), int64_t{4194304}, sst0);
  const auto sst1 = xa_stream_add_ir(xa_air_m4b_jit_compat_ir(), int64_t{4194304}, sst1a);
  const auto rpos0 = al_head(sst1);
  const auto rpad0 = xa_align32_pad(rpos0);
  const auto rpr = xa_par_merge_chunks_range(
    res_vec,
    rt_off,
    al_fx_add(rt_off, int64_t{1}),
    cmodp,
    int64_t{4194304},
    al_fx_add(rpos0, rpad0),
    al_nth(int64_t{1}, sst1),
    xa_push_nops(rpad0, al_nth(int64_t{2}, sst1)),
    xa_cmod_xcmcold(cmodp),
    xa_cmod_xcmsyms(cmodp),
    xa_cmod_xcmsymord(cmodp),
    xa_cmod_xcmstrs(cmodp),
    xa_cmod_xcmstrord(cmodp),
    xa_cmod_xcmbigs(cmodp),
    xa_cmod_xcmbigord(cmodp),
    xa_cmod_xcmquos(cmodp),
    xa_cmod_xcmdata(cmodp),
    true
  );
  const auto cmod0d = al_head(rpr);
  const auto sst2 = al_tail(rpr);
  const auto rt_jit_cands = al_nth(int64_t{11}, al_at(res_vec, rt_off));
  const auto bclo_refs = al_map_keys(xa_air_rt_bclo_table());
  const auto rt_data0 = xa_air_m4b_rt_data_opts(bclo_refs, nullptr);
  const auto def_lbls = xa_air_m4b_collect_data_lbls(
    rt_data0,
    xa_lbl_put("xa_bss_base", true, al_nth(int64_t{1}, sst2))
  );
  const auto jit_syms = xa_air_rt_filter_defined_syms(rt_jit_cands, def_lbls, nullptr);
  const auto upos0 = al_head(sst2);
  const auto upad0 = xa_align32_pad(upos0);
  const auto fpr = xa_par_merge_chunks_range(
    res_vec,
    int64_t{0},
    k_user,
    cmod0d,
    int64_t{4194304},
    al_fx_add(upos0, upad0),
    al_nth(int64_t{1}, sst2),
    xa_push_nops(upad0, al_nth(int64_t{2}, sst2)),
    xa_cmod_xcmcold(cmod0d),
    xa_cmod_xcmsyms(cmod0d),
    xa_cmod_xcmsymord(cmod0d),
    xa_cmod_xcmstrs(cmod0d),
    xa_cmod_xcmstrord(cmod0d),
    xa_cmod_xcmbigs(cmod0d),
    xa_cmod_xcmbigord(cmod0d),
    xa_cmod_xcmquos(cmod0d),
    xa_cmod_xcmdata(cmod0d),
    true
  );
  const auto top_cres = al_if(al_truthy(has_top), [&]() { return al_at(res_vec, k_user); }, [&]() { return nullptr; });
  const auto cmod1a = xa_cmod_upd(al_head(fpr), al_sym(":code"), nullptr);
  const auto cmod1b = al_if(al_is_null(top_cres), [&]() { return cmod1a; }, [&]() { return xa_air_merge_chunk_cmod(top_cres, cmod1a); });
  const auto cmod1 = xa_cmod_upd(
    cmod1b,
    al_sym(":id"),
    (id_base + ((rt_off + int64_t{5}) * int64_t{10000000}))
  );
  const auto sst3 = al_tail(fpr);
  const auto iq = xa_air_m4b_compile_init_program_qs(cmod1, top_fn, sst3);
  const auto ipr = al_head(iq);
  const auto modf = al_head(ipr);
  const auto sstf0 = al_tail(ipr);
  const auto sstf = al_if(al_is_null(top_cres), [&]() { return sstf0; }, [&]() { return xa_air_append_chunk_code(top_cres, int64_t{4194304}, sstf0); });
  const auto rtdata = xa_air_m4b_rt_data_opts(bclo_refs, jit_syms);
  const auto udata = xa_air_m4b_user_data_qs(modf, al_tail(iq));
  return xa_dwarf_finish_elf(
    modf,
    sstf,
    rtdata,
    udata,
    al_if(al_truthy(jit_note_p), [&]() { return al_cat("M4B_X64_", "JIT_V01"); }, [&]() { return nullptr; })
  );
}

/// Compile already-lowered AIR-H functions in a parallel fused pipeline (LPT chunks + single-wave RT overlap when JIT),
/// overlapping `bclo-tbl`, deferred `chk`, and (at `-O2`) `ipa-hrel` behind user codegen with exact hit recompilation.
[[nodiscard]] AlVal xa_air_m4b_finish_hmod_par(auto cmod0, auto top_fn, auto prof, auto hfuncs, auto mod_data, auto chk) {
  const auto fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
  const auto dk0 = xa_air_h2l_build_data_kinds(mod_data, AlMap{});
  const auto hfuncs0 = al_if((al_truthy(xa_air_m4b_rmv_any_p(hfuncs)) && (!al_truthy(xa_air_m4b_any_raw_mv_p(hfuncs)))), [&]() { return xa_air_w13b_promote_mod(hfuncs, dk0); }, [&]() { return hfuncs; });
  const auto wcr = xa_air_wproof_certify_fns_opt(hfuncs0, dk0);
  const auto data_kinds = al_tail(wcr);
  const auto o2_p = xa_cmod_o2_p(cmod0);
  const auto hjit = xa_air_m4b_hfuncs_jit_p(hfuncs0);
  const auto cmod_d_sc = al_if(al_truthy(hjit), [&]() { return al_cons(AlMap{}, nullptr); }, [&]() { return xa_air_m4b_scan_sexp_bclos(xa_cmod_xcmdata(cmod0), al_sym("raw"), AlMap{}, nullptr); });
  const auto cmod_q_sc = [&]() -> AlVal {
    if (al_truthy(hjit)) {
      return cmod_d_sc;
    } else {
      return xa_air_m4b_scan_sexp_bclos(
        xa_cmod_xcmquos(cmod0),
        al_sym("raw"),
        al_head(cmod_d_sc),
        al_tail(cmod_d_sc)
      );
    }
  }();
  const auto md_raw_sc = [&]() -> AlVal {
    if (al_truthy(hjit) || al_is_null(mod_data)) {
      return cmod_q_sc;
    } else {
      return xa_air_m4b_scan_sexp_bclos(
        mod_data,
        al_sym("raw"),
        al_head(cmod_q_sc),
        al_tail(cmod_q_sc)
      );
    }
  }();
  const auto pre_jit_p = al_or(
    hjit,
    [&]() -> AlVal {
      return xa_air_m4b_any_full_runtime_ref_p(al_tail(md_raw_sc));
    }
  );
  const auto spec_hrel_p = nullptr;
  const auto kd_ctx = [&]() -> AlVal {
    if (al_truthy(spec_hrel_p)) {
      return xa_air_m4b_kd_scan_only(al_head(wcr), mod_data);
    } else if (al_truthy(o2_p)) {
      return xa_air_opt_kd_collect_seeds(al_head(wcr), mod_data);
    } else {
      return xa_air_m4b_kd_scan_only(al_head(wcr), mod_data);
    }
  }();
  const auto ptw = al_if((al_truthy(o2_p) && al_is_null(prof)), [&]() { return xa_air_pwf_ptw_par_prep(al_head(wcr), data_kinds, mod_data, fn_lbl_map0); }, [&]() { return al_list(al_head(wcr), nullptr, nullptr); });
  const auto reg_fns = al_if(al_is_null(al_nth(int64_t{2}, ptw)), [&]() { return hfuncs0; }, [&]() { return xa_append_fast(hfuncs0, al_nth(int64_t{2}, ptw)); });
  const auto fn_lbl_map1 = xa_air_reg_lifted_lams_loop(reg_fns, fn_lbl_map0, int64_t{0});
  const auto cmod0b = xa_air_emit_lam_clos(reg_fns, fn_lbl_map1, top_fn, cmod0);
  const auto fn_lbl_map = xa_be_x64_fpx_label_map(fn_lbl_map1);
  const auto data_map = xa_air_build_data_map_loop(mod_data, AlMap{});
  const auto cmodp = xa_air_preintern_data_loop(mod_data, cmod0b);
  const auto f_sp = xa_air_split_top_fn(
    al_nth(int64_t{0}, ptw),
    top_fn,
    xa_cmod_xcmfuns(cmodp),
    nullptr,
    nullptr
  );
  const auto l_sp = [&]() -> AlVal {
    if (al_is_null(al_nth(int64_t{1}, ptw))) {
      return al_cons(nullptr, nullptr);
    } else {
      return xa_air_split_top_fn(
        al_nth(int64_t{1}, ptw),
        top_fn,
        xa_cmod_xcmfuns(cmodp),
        nullptr,
        nullptr
      );
    }
  }();
  const auto u_hfns = al_if(al_is_null(al_head(l_sp)), [&]() { return al_head(f_sp); }, [&]() { return xa_append_fast(al_head(f_sp), xa_air_pwf_ptw_tag(al_head(l_sp), nullptr)); });
  const auto top_hfns = al_if(al_is_null(al_tail(l_sp)), [&]() { return al_tail(f_sp); }, [&]() { return xa_append_fast(al_tail(f_sp), xa_air_pwf_ptw_tag(al_tail(l_sp), nullptr)); });
  const auto cmodw = xa_air_m4b_worker_cmod(cmodp, prof);
  const auto id0 = xa_cmod_xcmid(cmodp);
  const auto n_u = xa_list_len(u_hfns);
  const auto nchunks = xa_air_choose_nchunks(n_u, pre_jit_p);
  const auto u_weighted = al_if(al_truthy(xa_sb_has_p(xa_air_wproof_tbl_key(), data_kinds)), [&]() { return xa_air_weight_hfns_loop(u_hfns, nullptr); }, [&]() { return xa_air_weight_hfns_orig_loop(u_hfns, xa_air_hfn_weight_map(hfuncs0, AlMap{}), nullptr); });
  const auto u_chunks = xa_air_lpt_partition(u_weighted, nchunks);
  const auto k_user = xa_list_len(u_chunks);
  const auto target = xa_air_ra_target_x64();
  const auto ptw_facts = al_if(al_is_null(al_head(l_sp)), [&]() { return nullptr; }, [&]() { return al_cons(xa_be_x64_compute_nogc_fns(al_head(l_sp)), xa_be_x64_compute_nhr_fns(al_head(l_sp))); });
  const auto wopts = al_if(al_truthy(pre_jit_p), [&]() { return al_list(pre_jit_p, prof, nullptr, target, kd_ctx, ptw_facts); }, [&]() { return al_list(pre_jit_p, prof, al_sym("raw"), target, kd_ctx, ptw_facts, spec_hrel_p); });
  if (al_truthy(pre_jit_p)) {
    const auto u_tasks = xa_air_m4b_mk_hfn_tasks(
      u_chunks,
      int64_t{0},
      id0,
      cmodw,
      data_kinds,
      fn_lbl_map,
      data_map,
      top_fn,
      wopts,
      al_sym("hfn"),
      nullptr
    );
    const auto top_task = [&]() -> AlVal {
      if (al_is_null(top_hfns)) {
        return nullptr;
      } else {
        return al_cons(al_sym("hfn"), al_list(
          (id0 + ((k_user + int64_t{1}) * int64_t{10000000})),
          top_hfns,
          cmodw,
          data_kinds,
          fn_lbl_map,
          data_map,
          top_fn,
          wopts
        ));
      }
    }();
    return xa_air_m4b_finish_unified_jit(cmodp, top_fn, u_tasks, top_task, k_user, id0, chk);
  } else {
    const auto u_tasks = xa_air_m4b_mk_hfn_tasks(
      u_chunks,
      int64_t{0},
      id0,
      cmodw,
      data_kinds,
      fn_lbl_map,
      data_map,
      top_fn,
      wopts,
      nullptr,
      nullptr
    );
    const auto has_top = (!al_is_null(top_hfns));
    const auto all_tasks = xa_air_list_to_vec(
      [&]() -> AlVal {
        if (al_truthy(has_top)) {
          return xa_append_fast(
            u_tasks,
            al_list(
              al_list(
                (id0 + ((k_user + int64_t{1}) * int64_t{10000000})),
                top_hfns,
                cmodw,
                data_kinds,
                fn_lbl_map,
                data_map,
                top_fn,
                wopts
              )
            )
          );
        } else {
          return u_tasks;
        }
      }()
    );
    const auto wr = xa_air_m4b_pmap_hfn_spec(
      all_tasks,
      chk,
      al_if(al_truthy(spec_hrel_p), [&]() { return al_cons(al_head(wcr), mod_data); }, [&]() { return nullptr; }),
      kd_ctx
    );
    const auto raw_vec = al_nth(int64_t{0}, wr);
    const auto bclo_tbl = al_nth(int64_t{1}, wr);
    const auto top_raw = al_if(al_truthy(has_top), [&]() { return al_at(raw_vec, k_user); }, [&]() { return nullptr; });
    const auto unp0 = xa_air_m4b_unpack_fused_loop(
      raw_vec,
      int64_t{0},
      k_user,
      nullptr,
      pre_jit_p,
      AlMap{},
      nullptr,
      AlMap{},
      nullptr,
      int64_t{0}
    );
    const auto unp = [&]() -> AlVal {
      if (al_is_null(top_raw)) {
        return unp0;
      } else {
        const auto t_unp = xa_air_m4b_unpack_fused_loop(
          std::vector<AlVal>{top_raw},
          int64_t{0},
          int64_t{1},
          nullptr,
          al_nth(int64_t{1}, unp0),
          AlMap{},
          nullptr,
          AlMap{},
          nullptr,
          al_nth(int64_t{4}, unp0)
        );
        const auto tj = al_nth(int64_t{1}, t_unp);
        const auto tb = al_if(al_truthy(tj), [&]() { return nullptr; }, [&]() { return xa_air_m4b_merge_bclos(al_nth(int64_t{2}, t_unp), al_nth(int64_t{2}, unp0)); });
        const auto tr = al_if(al_truthy(tj), [&]() { return nullptr; }, [&]() { return xa_append_fast(al_nth(int64_t{3}, t_unp), al_nth(int64_t{3}, unp0)); });
        return al_list(al_nth(int64_t{0}, unp0), tj, tb, tr, al_nth(int64_t{4}, t_unp));
      }
    }();
    const auto user_res_vec = al_nth(int64_t{0}, unp);
    const auto top_cres = al_if(al_is_null(top_raw), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, top_raw); });
    const auto jit_chunks = al_nth(int64_t{1}, unp);
    const auto chunk_bclos = al_if(al_truthy(jit_chunks), [&]() { return nullptr; }, [&]() { return xa_air_m4b_filter_bclos(al_nth(int64_t{2}, unp), bclo_tbl, nullptr); });
    const auto u_refs = al_nth(int64_t{3}, unp);
    const auto qs_roots = xa_air_m4b_qs_roots(al_nth(int64_t{4}, unp));
    const auto md_bclos = al_if((al_truthy(jit_chunks) || al_is_null(mod_data)), [&]() { return nullptr; }, [&]() { return al_reverse(al_tail(xa_air_rt_scan_sexp_bclos(mod_data, bclo_tbl, AlMap{}, nullptr))); });
    const auto cmod_bclos = al_if(al_truthy(jit_chunks), [&]() { return nullptr; }, [&]() { return xa_air_m4b_cmod_bclos_tbl(cmodp, bclo_tbl); });
    const auto bclo_refs0 = al_if(al_truthy(jit_chunks), [&]() { return nullptr; }, [&]() { return xa_air_m4b_merge_bclos(chunk_bclos, xa_air_m4b_merge_bclos(md_bclos, cmod_bclos)); });
    const auto uses_jit_p = al_or(jit_chunks, [&]() -> AlVal { return xa_air_m4b_any_full_runtime_ref_p(bclo_refs0); });
    if ((!al_truthy(pre_jit_p)) && al_truthy(uses_jit_p) && al_is_null(xa_cmod_sandbox_p(cmodp))) {
      const auto wopts_j = al_list(true, prof, nullptr, target, kd_ctx, ptw_facts);
      const auto u_tasks_j = xa_air_m4b_mk_hfn_tasks(
        u_chunks,
        int64_t{0},
        id0,
        cmodw,
        data_kinds,
        fn_lbl_map,
        data_map,
        top_fn,
        wopts_j,
        al_sym("hfn"),
        nullptr
      );
      const auto top_task_j = [&]() -> AlVal {
        if (al_is_null(top_hfns)) {
          return nullptr;
        } else {
          return al_cons(al_sym("hfn"), al_list(
            (id0 + ((k_user + int64_t{1}) * int64_t{10000000})),
            top_hfns,
            cmodw,
            data_kinds,
            fn_lbl_map,
            data_map,
            top_fn,
            wopts_j
          ));
        }
      }();
      return xa_air_m4b_finish_unified_jit(
        cmodp,
        top_fn,
        u_tasks_j,
        top_task_j,
        k_user,
        id0,
        nullptr
      );
    } else {
      const auto jit_note_p = xa_air_m4b_jit_note_p(uses_jit_p, cmodp);
      const auto cmod_rt0 = xa_cmod_upd(cmodp, al_sym(":id"), (id0 + ((k_user + int64_t{3}) * int64_t{10000000})));
      const auto s2 = xa_air_m4b_stage2_rt_prep_tbl(
        u_refs,
        cmod_rt0,
        uses_jit_p,
        bclo_refs0,
        qs_roots,
        jit_note_p,
        nullptr,
        true,
        bclo_tbl
      );
      const auto cmod0d = al_nth(int64_t{0}, s2);
      const auto sst2 = al_nth(int64_t{1}, s2);
      const auto bclo_refs = al_nth(int64_t{2}, s2);
      const auto jit_syms = al_nth(int64_t{3}, s2);
      const auto pos0 = al_head(sst2);
      const auto pad0 = al_if(al_truthy(xa_cmod_o2_p(cmod0d)), [&]() { return xa_align32_pad(pos0); }, [&]() { return int64_t{0}; });
      const auto pos0a = al_fx_add(pos0, pad0);
      const auto acc0a = xa_push_nops(pad0, al_nth(int64_t{2}, sst2));
      const auto fpr = xa_par_merge_chunks_opts(
        user_res_vec,
        int64_t{0},
        cmod0d,
        int64_t{4194304},
        pos0a,
        al_nth(int64_t{1}, sst2),
        acc0a,
        xa_cmod_xcmcold(cmod0d),
        xa_cmod_xcmsyms(cmod0d),
        xa_cmod_xcmsymord(cmod0d),
        xa_cmod_xcmstrs(cmod0d),
        xa_cmod_xcmstrord(cmod0d),
        xa_cmod_xcmbigs(cmod0d),
        xa_cmod_xcmbigord(cmod0d),
        xa_cmod_xcmquos(cmod0d),
        xa_cmod_xcmdata(cmod0d),
        true
      );
      const auto cmod1a = xa_cmod_upd(al_head(fpr), al_sym(":code"), nullptr);
      const auto cmod1 = al_if(al_is_null(top_cres), [&]() { return cmod1a; }, [&]() { return xa_air_merge_chunk_cmod(top_cres, cmod1a); });
      const auto sst3 = al_tail(fpr);
      const auto iq = xa_air_m4b_compile_init_program_qs(cmod1, top_fn, sst3);
      const auto ipr = al_head(iq);
      const auto modf = al_head(ipr);
      const auto sstf0 = al_tail(ipr);
      const auto sstf = al_if(al_is_null(top_cres), [&]() { return sstf0; }, [&]() { return xa_air_append_chunk_code(top_cres, int64_t{4194304}, sstf0); });
      const auto bclo_refs_f = al_if(al_truthy(uses_jit_p), [&]() { return bclo_refs; }, [&]() { return xa_air_m4b_merge_bclos(bclo_refs, xa_air_m4b_cmod_bclos_tbl(modf, bclo_tbl)); });
      const auto udata = xa_air_m4b_user_data_qs(modf, al_tail(iq));
      const auto rtdata = xa_air_m4b_rt_data_for_live_tbl(
        bclo_refs_f,
        jit_syms,
        uses_jit_p,
        sstf,
        udata,
        bclo_tbl
      );
      return xa_dwarf_finish_elf(
        modf,
        sstf,
        rtdata,
        udata,
        al_if(al_truthy(jit_note_p), [&]() { return al_cat("M4B_X64_", "JIT_V01"); }, [&]() { return nullptr; })
      );
    }
  }
}

/// The candidates of `cands` the private screen picked (plan count >= 1).
// local
[[nodiscard]] AlVal xa_air_m4b_inline_private_cands(auto names, auto cands, auto plan, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else if (al_get(plan, al_head(names)) > int64_t{0}) {
    return xa_air_m4b_inline_private_cands(
      al_tail(names),
      cands,
      plan,
      al_put(acc, al_head(names), al_get(cands, al_head(names)))
    );
  } else {
    return xa_air_m4b_inline_private_cands(al_tail(names), cands, plan, acc);
  }
}

/// The private names (plan entry >= 0) among `names`: only those may be dropped once nothing references them.
// local
[[nodiscard]] AlVal xa_air_m4b_inline_shakeable(auto names, auto plan, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else if (al_get(plan, al_head(names)) >= int64_t{0}) {
    return xa_air_m4b_inline_shakeable(al_tail(names), plan, al_put(acc, al_head(names), true));
  } else {
    return xa_air_m4b_inline_shakeable(al_tail(names), plan, acc);
  }
}

/// True when a block of `bs` from `i` on is a loop header.
// local
[[nodiscard]] AlVal xa_air_m4b_blks_loop_p(auto bs, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(bs, i)), "loop-header"))) {
    return true;
  } else {
    return xa_air_m4b_blks_loop_p(bs, al_fx_add(i, int64_t{1}), n);
  }
}

/// AIR-H instruction count of `fn`, the thin budget's size measure (blocks cost nothing there: the straight-line blocks
/// an inlined site leaves behind are merged or fall through after legalization).
// local
[[nodiscard]] AlVal xa_air_m4b_fn_insts(auto fn) {
  const auto bs = xa_air_fn_blocks(fn);
  return xa_air_opt_h_inline_count_insts_blks(bs, int64_t{0}, al_len(bs), int64_t{0});
}

/// Summed AIR-H instruction count of `fns`.
// local
[[nodiscard]] AlVal xa_air_m4b_fns_insts(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    return xa_air_m4b_fns_insts(al_tail(fns), al_fx_add(acc, xa_air_m4b_fn_insts(al_head(fns))));
  }
}

/// One thin pass over `fns`: rewrite each function whose loop-carrying status equals `loops` with the thin callees `tc`,
/// keeping a rewrite only while the summed instruction growth fits `room`. Returns `(fns room changed)`.
// local
[[nodiscard]] AlVal xa_air_m4b_thin_pass(auto fns, auto tc, auto thin, auto loops, auto room, auto changed, auto acc) {
  if (al_is_null(fns)) {
    return al_list(al_reverse(acc), room, changed);
  } else {
    const auto fn = al_head(fns);
    const auto bs = xa_air_fn_blocks(fn);
    const auto take = ((room > int64_t{0}) && al_eq(loops, xa_air_m4b_blks_loop_p(bs, int64_t{0}, al_len(bs))));
    const auto nf = al_if(al_truthy(take), [&]() { return al_head(xa_air_m4b_inline_air_fns(al_list(fn), tc, thin, nullptr)); }, [&]() { return fn; });
    const auto d = al_if(al_eq(nf, fn), [&]() { return int64_t{0}; }, [&]() { return al_fx_sub(xa_air_m4b_fn_insts(nf), xa_air_m4b_fn_insts(fn)); });
    const auto ok = ((!(al_eq(nf, fn))) && (d <= room));
    return xa_air_m4b_thin_pass(
      al_tail(fns),
      tc,
      thin,
      loops,
      al_if(al_truthy(ok), [&]() { return al_fx_sub(room, d); }, [&]() { return room; }),
      al_or(changed, [&]() -> AlVal { return ok; }),
      al_cons(al_if(al_truthy(ok), [&]() { return nf; }, [&]() { return fn; }), acc)
    );
  }
}

/// Index each function name to its declared AIR return-type list (mirrors `xa-air-opt-h-inline-build-rets-map`).
// local
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_air_m4b_inl_rets_map(auto fns, AlMap acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    return xa_air_m4b_inl_rets_map(
      al_tail(fns),
      al_put(acc, xa_air_fn_name(fn), xa_air_fn_rets(fn))
    );
  }
}

/// Post-inline fold + single-pred CFG simplification on one changed `-O2` `loop-opt` function.
// local
[[nodiscard]] AlVal xa_air_m4b_inl_fold_one(auto fn) {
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

/// Tag each function of `fns` as `(weight . (idx . fn))` for LPT-balanced parallel local inlining.
// local
[[nodiscard]] AlVal xa_air_m4b_inl_weight_idx(auto fns, int64_t idx, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    return xa_air_m4b_inl_weight_idx(
      al_tail(fns),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_cons(xa_air_hfn_weight(fn), al_cons(idx, fn)), acc)
    );
  }
}

/// Pack LPT buckets of `(idx . fn)` pairs into `pmap-vec` tasks sharing `cand-map`, `fix-m`, and `fold-p`.
// local
[[nodiscard]] AlVal xa_air_m4b_inl_mk_tasks(auto buckets, auto cand_map, auto fix_m, auto fold_p, auto acc) {
  if (al_is_null(buckets)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_m4b_inl_mk_tasks(
      al_tail(buckets),
      cand_map,
      fix_m,
      fold_p,
      al_cons(al_list(al_head(buckets), cand_map, fix_m, fold_p), acc)
    );
  }
}

/// Worker inner loop running `xa-air-opt-h-inline-fn` and optional inter-pass `-O2` fold on one LPT bucket,
/// returning only `(idx . new-fn)` entries for functions that actually changed (zero transfer for unchanged functions).
// local
[[nodiscard]] AlVal xa_air_m4b_inl_chunk_loop(auto items, auto cand_map, auto fix_m, auto fold_p, auto edits) {
  if (al_is_null(items)) {
    return edits;
  } else {
    const auto it = al_head(items);
    const auto idx = al_head(it);
    const auto fn = al_tail(it);
    const auto f1 = xa_air_opt_h_inline_fn(fn, cand_map, fix_m);
    if (al_eq(f1, fn)) {
      return xa_air_m4b_inl_chunk_loop(al_tail(items), cand_map, fix_m, fold_p, edits);
    } else {
      const auto f2 = al_if((al_truthy(fold_p) && al_truthy(xa_air_ipa_loop_opt_p(f1))), [&]() { return xa_air_m4b_inl_fold_one(f1); }, [&]() { return f1; });
      return xa_air_m4b_inl_chunk_loop(
        al_tail(items),
        cand_map,
        fix_m,
        fold_p,
        al_cons(al_cons(idx, f2), edits)
      );
    }
  }
}

/// `pmap-vec` worker for one parallel AIR-H local-inlining LPT bucket.
// local
[[nodiscard]] AlVal xa_air_m4b_inl_chunk_worker(auto task) {
  return xa_air_m4b_inl_chunk_loop(
    al_nth(int64_t{0}, task),
    al_nth(int64_t{1}, task),
    al_nth(int64_t{2}, task),
    al_nth(int64_t{3}, task),
    nullptr
  );
}

/// Insert one bucket's `(idx . new-fn)` edits into `!map` `emap`.
// local
// !unique: emap: !map, -> !map
[[nodiscard]] AlMap xa_air_m4b_inl_put_edits(auto edits, AlMap emap) {
  if (al_is_null(edits)) {
    return emap;
  } else {
    const auto e = al_head(edits);
    return xa_air_m4b_inl_put_edits(al_tail(edits), al_put(emap, al_head(e), al_tail(e)));
  }
}

/// Merge all parallel local-inlining worker edit lists in `rv[i..n)` into one `!map`.
// local
// !unique: emap: !map, -> !map
[[nodiscard]] AlMap xa_air_m4b_inl_collect_edits(auto rv, int64_t i, int64_t n, AlMap emap) {
  if (i >= n) {
    return emap;
  } else {
    return xa_air_m4b_inl_collect_edits(
      rv,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_m4b_inl_put_edits(al_at(rv, i), emap)
    );
  }
}

/// Splice changed functions from `emap` back into `fns` in exact module order, keeping `eq` identity on unchanged entries.
// local
[[nodiscard]] AlVal xa_air_m4b_inl_splice(auto fns, int64_t idx, auto emap, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto hit = al_get(emap, idx);
    return xa_air_m4b_inl_splice(
      al_tail(fns),
      al_fx_add(idx, int64_t{1}),
      emap,
      al_cons(al_if(al_is_null(hit), [&]() { return al_head(fns); }, [&]() { return hit; }), acc)
    );
  }
}

/// Parallel bit-identical round of `xa-air-opt-h-inline-local-fns` (fusing `inline-fn` and inter-pass `-O2` fold).
// local
[[nodiscard]] AlVal xa_air_m4b_inl_pass_loop(auto funcs, auto data_kinds, auto rets_map, auto cand_map, int64_t rem) {
  if ((rem <= int64_t{0}) || (al_len(cand_map) == int64_t{0})) {
    return funcs;
  } else {
    const auto devirt_fns = xa_air_opt_par_tc_devirt_fns(funcs, funcs, cand_map);
    const auto cand_map2 = al_if(al_eq(devirt_fns, funcs), [&]() { return cand_map; }, [&]() { return xa_air_opt_h_inline_update_cands(funcs, devirt_fns, data_kinds, rets_map, cand_map); });
    const auto fix_m = al_if(al_truthy(xa_air_opt_h_mv_cands_p(al_map_keys(cand_map2), cand_map2)), [&]() { return xa_air_opt_h_fn_slot_fix_build(xa_air_opt_h_filter_mv_fns(devirt_fns, nullptr)); }, [&]() { return AlMap{}; });
    const auto fold_p = (rem > int64_t{1});
    const auto bks = xa_air_lpt_partition(
      xa_air_m4b_inl_weight_idx(devirt_fns, int64_t{0}, nullptr),
      int64_t{16}
    );
    const auto rv = al_pmap(xa_air_m4b_inl_chunk_worker, xa_air_m4b_inl_mk_tasks(bks, cand_map2, fix_m, fold_p, nullptr));
    const auto emap = xa_air_m4b_inl_collect_edits(rv, int64_t{0}, al_len(rv), {});
    if (al_len(emap) == int64_t{0}) {
      return devirt_fns;
    } else {
      const auto pass1b = xa_air_m4b_inl_splice(devirt_fns, int64_t{0}, emap, nullptr);
      if (!al_truthy(fold_p)) {
        return pass1b;
      } else {
        const auto cand_next = xa_air_opt_h_inline_update_cands(devirt_fns, pass1b, data_kinds, rets_map, cand_map2);
        return xa_air_m4b_inl_pass_loop(
          pass1b,
          data_kinds,
          rets_map,
          cand_next,
          al_fx_sub(rem, int64_t{1})
        );
      }
    }
  }
}

/// Split `funcs` into `k` contiguous chunks of size `q` (+1 for the first `r`) for parallel candidate screening.
// local
[[nodiscard]] AlVal xa_air_m4b_inl_cands_tasks(auto funcs, int64_t i, int64_t k, int64_t q, int64_t r, auto data_kinds, auto rets_map, auto acc) {
  if (i >= k) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto sz = al_if((i < r), [&]() { return al_fx_add(q, int64_t{1}); }, [&]() { return q; });
    const auto pr = xa_take_drop(funcs, sz, nullptr);
    return xa_air_m4b_inl_cands_tasks(
      al_tail(pr),
      al_fx_add(i, int64_t{1}),
      k,
      q,
      r,
      data_kinds,
      rets_map,
      al_cons(al_list(al_head(pr), data_kinds, rets_map), acc)
    );
  }
}

/// `pmap-vec` worker returning only the eligible `(name . fn)` pairs for one candidate-screening slice.
// local
[[nodiscard]] AlVal xa_air_m4b_inl_cands_worker(auto task) {
  const auto cm = xa_air_opt_h_inline_build_cands_loop(
    al_nth(int64_t{0}, task),
    al_nth(int64_t{1}, task),
    al_nth(int64_t{2}, task),
    AlMap{}
  );
  return xa_air_m4b_inl_map_to_pairs(al_map_keys(cm), cm, nullptr);
}

/// Convert a small map `m` into `(key . val)` pairs for lightweight `pmap-vec` return.
// local
[[nodiscard]] AlVal xa_air_m4b_inl_map_to_pairs(auto ks, auto m, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_air_m4b_inl_map_to_pairs(
      al_tail(ks),
      m,
      al_cons(al_cons(al_head(ks), al_get(m, al_head(ks))), acc)
    );
  }
}

/// Merge worker candidate pair lists `rv[i..n)` into one `!map`.
// local
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_air_m4b_inl_merge_cands(auto rv, int64_t i, int64_t n, AlMap acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_m4b_inl_merge_cands(
      rv,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_m4b_inl_put_edits(al_at(rv, i), acc)
    );
  }
}

/// Parallel bit-identical twin of `xa-air-opt-h-inline-local-fns` for large M4b modules (`>= 64` functions).
// local
[[nodiscard]] AlVal xa_air_m4b_inline_local_par(auto funcs, auto data_kinds) {
  const auto n = xa_list_len(funcs);
  if (n < int64_t{64}) {
    return xa_air_opt_h_inline_local_fns(funcs, data_kinds);
  } else {
    const auto rets_map = xa_air_m4b_inl_rets_map(funcs, {});
    const auto cand_map = [&]() -> AlVal {
      if (n < int64_t{256}) {
        return xa_air_opt_h_inline_build_cands_loop(funcs, data_kinds, rets_map, AlMap{});
      } else {
        const auto k = int64_t{8};
        const auto q = al_fx_div(n, k);
        const auto r = al_fx_sub(n, al_fx_mul(q, k));
        const auto rv = al_pmap(xa_air_m4b_inl_cands_worker, xa_air_m4b_inl_cands_tasks(funcs, int64_t{0}, k, q, r, data_kinds, rets_map, nullptr));
        return xa_air_m4b_inl_merge_cands(rv, int64_t{0}, al_len(rv), {});
      }
    }();
    return xa_air_m4b_inl_pass_loop(
      funcs,
      data_kinds,
      rets_map,
      cand_map,
      (al_truthy(xa_air_opt_par_any_loop_opt_p(funcs)) ? int64_t{4} : int64_t{2})
    );
  }
}

/// Worker rewriting one bucket of `(idx . fn)` pairs with `xa-air-m4b-inline-air-one`, returning only changed entries.
// local
[[nodiscard]] AlVal xa_air_m4b_air_inl_chunk_loop(auto items, auto cands, auto thin, auto edits) {
  if (al_is_null(items)) {
    return edits;
  } else {
    const auto it = al_head(items);
    const auto fn = al_tail(it);
    const auto nf = xa_air_m4b_inline_air_one(fn, cands, thin);
    return xa_air_m4b_air_inl_chunk_loop(
      al_tail(items),
      cands,
      thin,
      al_if(al_eq(nf, fn), [&]() { return edits; }, [&]() { return al_cons(al_cons(al_head(it), nf), edits); })
    );
  }
}

/// `pmap-vec` worker for parallel `xa-air-m4b-inline-air-fns`.
// local
[[nodiscard]] AlVal xa_air_m4b_air_inl_worker(auto task) {
  return xa_air_m4b_air_inl_chunk_loop(
    al_nth(int64_t{0}, task),
    al_nth(int64_t{1}, task),
    al_nth(int64_t{2}, task),
    nullptr
  );
}

/// Pack LPT buckets for `xa-air-m4b-air-inl-worker`.
// local
[[nodiscard]] AlVal xa_air_m4b_air_inl_tasks(auto buckets, auto cands, auto thin, auto acc) {
  if (al_is_null(buckets)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_m4b_air_inl_tasks(
      al_tail(buckets),
      cands,
      thin,
      al_cons(al_list(al_head(buckets), cands, thin), acc)
    );
  }
}

/// Parallel bit-identical twin of `xa-air-m4b-inline-air-fns`, returning `fns` unchanged when no site matched.
// local
[[nodiscard]] AlVal xa_air_m4b_inline_air_fns_par(auto fns, auto cands, auto thin) {
  if (xa_list_len(fns) < int64_t{64}) {
    return xa_air_m4b_inline_air_fns(fns, cands, thin, nullptr);
  } else {
    const auto bks = xa_air_lpt_partition(xa_air_m4b_inl_weight_idx(fns, int64_t{0}, nullptr), int64_t{16});
    const auto rv = al_pmap(xa_air_m4b_air_inl_worker, xa_air_m4b_air_inl_tasks(bks, cands, thin, nullptr));
    const auto emap = xa_air_m4b_inl_collect_edits(rv, int64_t{0}, al_len(rv), {});
    if (al_len(emap) == int64_t{0}) {
      return fns;
    } else {
      return xa_air_m4b_inl_splice(fns, int64_t{0}, emap, nullptr);
    }
  }
}

/// Deterministic greedy thin-phase selector over precomputed per-function rewrites `emap`, preserving exact `room` order.
// local
[[nodiscard]] AlVal xa_air_m4b_thin_pick(auto fns, int64_t idx, auto emap, auto loops, int64_t room, auto changed, auto acc) {
  if (al_is_null(fns)) {
    return al_list(al_reverse(acc), room, changed);
  } else {
    const auto fn = al_head(fns);
    const auto nf = al_if((room > int64_t{0}), [&]() { return al_get(emap, idx); }, [&]() { return nullptr; });
    const auto bs = al_if(al_is_null(nf), [&]() { return nullptr; }, [&]() { return xa_air_fn_blocks(fn); });
    const auto take = ((!al_is_null(nf)) && al_eq(loops, xa_air_m4b_blks_loop_p(bs, int64_t{0}, al_len(bs))));
    const auto d = al_if(al_truthy(take), [&]() { return al_fx_sub(xa_air_m4b_fn_insts(nf), xa_air_m4b_fn_insts(fn)); }, [&]() { return int64_t{0}; });
    const auto ok = al_and(take, [&]() -> AlVal { return (d <= room); });
    return xa_air_m4b_thin_pick(
      al_tail(fns),
      al_fx_add(idx, int64_t{1}),
      emap,
      loops,
      al_if(al_truthy(ok), [&]() { return al_fx_sub(room, d); }, [&]() { return room; }),
      al_or(changed, [&]() -> AlVal { return ok; }),
      al_cons(al_if(al_truthy(ok), [&]() { return nf; }, [&]() { return fn; }), acc)
    );
  }
}

/// Thin phase: inline the thin callees `tc` (thin set `thin`) outside cold blocks, loop-carrying functions first, while the
/// summed AIR-H instruction growth stays within 6% of the module's instructions plus the runtime estimate (thin sites
/// mostly fold away: each replaces a call, and with it the boxes of its `f64` arguments and result). Returns the
/// rewritten functions, or nil when nothing changed.
// local
[[nodiscard]] AlVal xa_air_m4b_inline_thin_phase(auto fns, auto tc, auto thin, auto rt_est) {
  if (al_len(tc) == int64_t{0}) {
    return nullptr;
  } else {
    const auto room = al_fx_div(al_fx_mul(int64_t{6}, al_fx_add(xa_air_m4b_fns_insts(fns, int64_t{0}), rt_est)), int64_t{100});
    if (room <= int64_t{0}) {
      return nullptr;
    } else if (xa_list_len(fns) < int64_t{64}) {
      const auto p1 = xa_air_m4b_thin_pass(fns, tc, thin, true, room, nullptr, nullptr);
      const auto p2 = xa_air_m4b_thin_pass(
        al_nth(int64_t{0}, p1),
        tc,
        thin,
        nullptr,
        al_nth(int64_t{1}, p1),
        al_nth(int64_t{2}, p1),
        nullptr
      );
      if (al_truthy(al_nth(int64_t{2}, p2))) {
        return al_nth(int64_t{0}, p2);
      } else {
        return nullptr;
      }
    } else {
      const auto bks = xa_air_lpt_partition(xa_air_m4b_inl_weight_idx(fns, int64_t{0}, nullptr), int64_t{16});
      const auto rv = al_pmap(xa_air_m4b_air_inl_worker, xa_air_m4b_air_inl_tasks(bks, tc, thin, nullptr));
      const auto emap = xa_air_m4b_inl_collect_edits(rv, int64_t{0}, al_len(rv), {});
      if (al_len(emap) == int64_t{0}) {
        return nullptr;
      } else {
        const auto p1 = xa_air_m4b_thin_pick(fns, int64_t{0}, emap, true, room, nullptr, nullptr);
        const auto p2 = xa_air_m4b_thin_pick(
          al_nth(int64_t{0}, p1),
          int64_t{0},
          emap,
          nullptr,
          al_nth(int64_t{1}, p1),
          al_nth(int64_t{2}, p1),
          nullptr
        );
        if (al_truthy(al_nth(int64_t{2}, p2))) {
          return al_nth(int64_t{0}, p2);
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Pre-plist stages of `xa-air-opt-h-inline-m4b-fns` using parallel local inlining: everything through `mv-stamp`,
/// stopping before `xa-air-ipa-plist-mod` (which only stamps `(kind list)` facts and never changes AIR instruction count).
// local
[[nodiscard]] AlVal xa_air_m4b_opt_h_pre_plist(auto funcs, auto data_kinds) {
  const auto pre = xa_air_ipa_spec_hof(
    xa_air_sroa_clo_fns(xa_air_opt_h_known_clo_local(funcs), data_kinds),
    data_kinds
  );
  const auto loc = xa_air_m4b_inline_local_par(pre, data_kinds);
  return xa_air_opt_h_mv_stamp_fns_dk(
    xa_air_w13b_promote_mod(
      xa_air_ipa_ret_sroa(
        xa_air_opt_h_inline_leaf_loops_fns(xa_air_ipa_spec_fixnum(loc), data_kinds),
        data_kinds
      ),
      data_kinds
    ),
    data_kinds
  );
}

/// Rewrite `fns` with the private candidates `pc` (at most 3 sites per caller), drop unreferenced `shk` names, and run
/// the generic AIR-H inliner up through `mv-stamp` (deferring count-invariant `xa-air-ipa-plist-mod` to the winning branch).
// local
[[nodiscard]] AlVal xa_air_m4b_inline_apply_pre_plist(auto cmod, auto fns, auto pc, auto shk, auto kinds) {
  const auto rw = al_if((al_len(pc) == int64_t{0}), [&]() { return fns; }, [&]() { return xa_air_m4b_inline_air_fns_par(fns, pc, AlMap{}); });
  const auto shaken = xa_air_m4b_inline_shake_fns(
    rw,
    shk,
    xa_air_m4b_inline_live_fns(rw, shk, AlMap{}),
    AlMap{},
    nullptr
  );
  return al_cons(xa_cmod_upd(
    cmod,
    al_sym(":funord"),
    xa_air_m4b_inline_keep_ord(xa_cmod_xcmfunord(cmod), al_tail(shaken), nullptr)
  ), xa_air_m4b_opt_h_pre_plist(al_head(shaken), kinds));
}

/// Inline the candidates of `ct` `(cands . thin)` into `fns`: budgeted thin phase first, then private picks under the
/// exact 1% AIR-H size guard; `xa-air-ipa-plist-mod` (which only stamps `(kind list)` facts and never alters instruction
/// counts) runs once on the winning branch instead of redundantly on a rejected private-pick attempt. Returns `(cmod . fns)`.
// local
[[nodiscard]] AlVal xa_air_m4b_inline_phases(auto cmod, auto fns, auto ct, auto plan, auto kinds) {
  const auto cands = al_head(ct);
  const auto thin = al_tail(ct);
  const auto rt_est = (al_truthy(xa_air_m4b_hfuncs_jit_p(fns)) ? int64_t{18000} : int64_t{6000});
  const auto fns_t = xa_air_m4b_inline_thin_phase(
    fns,
    xa_air_m4b_inline_sub_map(al_map_keys(cands), cands, thin, AlMap{}),
    thin,
    rt_est
  );
  const auto thin_ok = (!al_is_null(fns_t));
  const auto fns1 = al_if(al_truthy(thin_ok), [&]() { return fns_t; }, [&]() { return fns; });
  const auto pc = xa_air_m4b_inline_private_cands(al_map_keys(cands), cands, plan, AlMap{});
  const auto tshk = al_if(al_truthy(thin_ok), [&]() { return xa_air_m4b_inline_shakeable(al_map_keys(thin), plan, AlMap{}); }, [&]() { return AlMap{}; });
  const auto shk = xa_air_m4b_inline_shakeable(al_map_keys(pc), plan, tshk);
  const auto base = xa_air_m4b_count_fns_insts(fns1, int64_t{0});
  const auto r = al_if((al_len(pc) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_m4b_inline_apply_pre_plist(cmod, fns1, pc, shk, kinds); });
  const auto delta = al_if(al_is_null(r), [&]() { return int64_t{0}; }, [&]() { return al_fx_sub(xa_air_m4b_count_fns_insts(al_tail(r), int64_t{0}), base); });
  const auto win = [&]() -> AlVal {
    if ((!al_is_null(r)) &&
      ((delta <= int64_t{0}) || ((delta * int64_t{100}) <= al_fx_add(base, rt_est)))) {
      return r;
    } else if (al_truthy(thin_ok)) {
      return xa_air_m4b_inline_apply_pre_plist(cmod, fns_t, AlMap{}, tshk, kinds);
    } else {
      return al_cons(cmod, xa_air_m4b_opt_h_pre_plist(fns, kinds));
    }
  }();
  return al_cons(al_head(win), xa_air_ipa_plist_mod(al_tail(win), kinds));
}

/// Single-pass `-O2` inlining driver: lowers once, applies AIR-H private inlining + 1% AIR-H size guard, and compiles once
/// (a pending deferred type check `chk` rides zero-copy at index 0 of the parallel codegen wave, else runs before sequential codegen).
[[nodiscard]] AlVal xa_air_m4b_o2_inline_single_pass(auto cmod, auto plan0, auto chk) {
  const auto top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod), int64_t{0});
  const auto pk = xa_air_m4b_o2_inline_pick(cmod, plan0, top_fn);
  const auto final_cmod = al_nth(int64_t{0}, pk);
  const auto final_fns = al_nth(int64_t{1}, pk);
  const auto data = al_nth(int64_t{2}, pk);
  if (xa_list_len(final_fns) >= int64_t{64}) {
    return xa_air_m4b_finish_hmod_par(final_cmod, top_fn, nullptr, final_fns, data, chk);
  } else {
    return xa_air_m4b_finish_hmod_chk(
      final_cmod,
      top_fn,
      nullptr,
      nullptr,
      true,
      xa_air_mk_mod("module", data, final_fns, al_list("target-independent")),
      nullptr,
      chk
    );
  }
}

/// Lower once and apply the `-O2` inline plan, returning `(cmod fns data)`; shared by the stock and checked builds so
/// both inline identically. The plan gains the raw worker of each dual-entry candidate (xa-air-m4b-inline-plan-duals).
[[nodiscard]] AlVal xa_air_m4b_o2_inline_pick(auto cmod, auto plan0, auto top_fn) {
  const auto sr = xa_air_l_scan_cmod(cmod, top_fn, nullptr);
  const auto sigs = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(sr))) {
      throw std::runtime_error(al_str(al_tail(sr)));
    } else {
      return al_nth(int64_t{0}, al_tail(sr));
    }
  }();
  const auto plan = xa_air_m4b_inline_plan_duals(al_map_keys(plan0), sigs, plan0);
  const auto defs = al_nth(int64_t{1}, al_tail(sr));
  const auto pure_clo = xa_air_l_cmod_pure_clo_p(cmod, true);
  const auto hd = xa_air_m4b_lower_defs_par(defs, sigs, top_fn, pure_clo);
  const auto fns = xa_air_l_tag_mod_locals(al_head(hd), cmod, top_fn, nullptr);
  const auto data = al_tail(hd);
  const auto kinds = xa_air_opt_h_inline_build_data_kinds(data, AlMap{});
  const auto ct = xa_air_m4b_inline_final_cands(
    xa_air_m4b_inline_air_candidates(
      fns,
      plan,
      sigs,
      kinds,
      xa_air_l_build_fn_map(fns, AlMap{}),
      AlMap{}
    ),
    plan
  );
  const auto picked = al_if((al_len(al_head(ct)) == int64_t{0}), [&]() { return al_cons(cmod, xa_air_ipa_plist_mod(xa_air_m4b_opt_h_pre_plist(fns, kinds), kinds)); }, [&]() { return xa_air_m4b_inline_phases(cmod, fns, ct, plan, kinds); });
  return al_list(al_head(picked), al_tail(picked), data);
}

/// Back end of `xa-compile-air-m4b-elf-full-prof` on an already prepared module `cmod0` (the warm compile daemon prepares
/// it with a per-request `--no-typecheck`), returning the packed ELF64; `prof` enables per-function profiler fids.
/// Uses single-pass AIR-H inlining + parallel fused codegen at `-O2` when private inline candidates exist.
// effects: (!jit !try)
[[nodiscard]] AlVal xa_compile_air_m4b_cmod_elf(auto cmod, auto prof) {
  return xa_compile_air_m4b_cmod_elf_chk(cmod, prof, nullptr);
}

/// Single-pass `-O1` optimizer driver: lowers once, applies bounded tiny leaf `def-` inlining and closed-world in-place
/// `_rmv` unboxing + `raw-mv` promotion, and compiles once (parallel LPT codegen for >= 64 functions, overlapped small path below).
[[nodiscard]] AlVal xa_air_m4b_o1_opt_single_pass(auto cmod, auto plan0, auto chk) {
  const auto top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod), int64_t{0});
  const auto pk = xa_air_m4b_o1_opt_pick(cmod, plan0, top_fn);
  const auto final_cmod = al_nth(int64_t{0}, pk);
  const auto final_fns = al_nth(int64_t{1}, pk);
  const auto data = al_nth(int64_t{2}, pk);
  if (xa_list_len(final_fns) >= int64_t{64}) {
    return xa_air_m4b_finish_hmod_par(final_cmod, top_fn, nullptr, final_fns, data, chk);
  } else {
    return xa_air_m4b_finish_hmod_chk(
      final_cmod,
      top_fn,
      nullptr,
      nullptr,
      true,
      xa_air_mk_mod("module", data, final_fns, al_list("target-independent")),
      nullptr,
      chk
    );
  }
}

/// Lower once and apply `-O1` strictly trap-free tiny leaf inlining (without shaking helpers or cloning generic local
/// wrappers) plus closed-world in-place `_rmv` `f64` slot unboxing and `raw-mv` promotion. Returns `(cmod fns data)`.
[[nodiscard]] AlVal xa_air_m4b_o1_opt_pick(auto cmod, auto plan0, auto top_fn) {
  const auto sr = xa_air_l_scan_cmod(cmod, top_fn, nullptr);
  const auto sigs = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(sr))) {
      throw std::runtime_error(al_str(al_tail(sr)));
    } else {
      return al_nth(int64_t{0}, al_tail(sr));
    }
  }();
  const auto plan = al_if((al_len(plan0) == int64_t{0}), [&]() { return plan0; }, [&]() { return xa_air_m4b_inline_plan_duals(al_map_keys(plan0), sigs, plan0); });
  const auto defs = al_nth(int64_t{1}, al_tail(sr));
  const auto pure_clo = xa_air_l_cmod_pure_clo_p(cmod, true);
  const auto hd = xa_air_m4b_lower_defs_par(defs, sigs, top_fn, pure_clo);
  const auto fns0 = xa_air_l_tag_mod_locals(al_head(hd), cmod, top_fn, nullptr);
  const auto data = al_tail(hd);
  const auto kinds = xa_air_opt_h_inline_build_data_kinds(data, AlMap{});
  const auto cands0 = [&]() -> AlVal {
    if (al_len(plan) == int64_t{0}) {
      return AlMap{};
    } else {
      return xa_air_m4b_inline_air_candidates(
        fns0,
        plan,
        sigs,
        kinds,
        xa_air_l_build_fn_map(fns0, AlMap{}),
        AlMap{}
      );
    }
  }();
  const auto cp = al_if((al_len(cands0) == int64_t{0}), [&]() { return al_cons(AlMap{}, AlMap{}); }, [&]() { return xa_air_m4b_o1_leaf_cands(al_map_keys(cands0), cands0, plan, AlMap{}, AlMap{}); });
  const auto cands = al_head(cp);
  const auto micro = al_tail(cp);
  const auto fns1 = [&]() -> AlVal {
    if (al_len(cands) == int64_t{0}) {
      return fns0;
    } else {
      const auto thin = xa_air_m4b_name_set(al_map_keys(cands), AlMap{});
      const auto room = al_fx_div(al_fx_mul(int64_t{15}, al_fx_add(xa_air_m4b_fns_insts(fns0, int64_t{0}), int64_t{200})), int64_t{1000});
      const auto p1 = xa_air_m4b_thin_pass(fns0, cands, thin, true, room, nullptr, nullptr);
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
        return xa_air_m4b_f64_clean_changed(fns0, al_nth(int64_t{0}, p2), kinds, nullptr);
      } else {
        return fns0;
      }
    }
  }();
  const auto fns1b = al_if((xa_list_len(fns1) < int64_t{64}), [&]() { return xa_air_opt_h_inline_local_fns(fns1, al_put(kinds, al_sym("keep-frames"), true)); }, [&]() { return fns1; });
  const auto fns2 = xa_air_ipa_plist_mod(xa_air_m4b_o1_unbox_rmv_fns(fns1b, kinds), kinds);
  return al_list(cmod, fns2, data);
}

/// `xa-compile-air-m4b-cmod-elf` with a pending deferred frontend type check `chk` (or `nil`), which runs as a task of
/// the parallel codegen wave, or before codegen on the sequential paths. A `--caps` build inlines like any other: the
/// frontend has already checked the whole program against its grant, and every inlinee is capability-free
/// (xa-air-m4b-inline-capfree-p); only the sandbox (whose step budget counts calls) keeps its calls.
// effects: (!jit !try)
[[nodiscard]] AlVal xa_compile_air_m4b_cmod_elf_chk(auto cmod, auto prof, auto chk) {
  const auto o2 = xa_cmod_o2_p(cmod);
  const auto can_opt = ((!al_truthy(xa_cmod_sandbox_p(cmod))) &&
    (!(al_truthy(xa_air_m4b_no_inline_p(cmod, prof)))));
  const auto n_f0 = al_fx_add(xa_list_len(xa_cmod_xcmfunord(cmod)), xa_list_len(xa_cmod_xcmtops(cmod)));
  const auto o1_small_p = al_and(
    (!al_truthy(o2)),
    [&]() -> AlVal {
      return al_and(
        can_opt,
        [&]() -> AlVal {
          return ((n_f0 < int64_t{64}) && (!al_truthy(xa_air_m4b_pre_jit_p(cmod))));
        }
      );
    }
  );
  const auto plan = [&]() -> AlVal {
    if (al_truthy(o2) && al_truthy(can_opt)) {
      return xa_air_m4b_inline_plan(cmod);
    } else if (al_truthy(o1_small_p)) {
      return xa_air_m4b_o1_inline_plan(cmod);
    } else {
      return AlMap{};
    }
  }();
  if (al_truthy(o2) && (al_len(plan) > int64_t{0})) {
    return xa_air_m4b_o2_inline_single_pass(cmod, plan, chk);
  } else if (al_truthy(o1_small_p) &&
    ((al_len(plan) > int64_t{0}) || al_truthy(xa_air_m4b_o1_has_rmv_p(cmod)))) {
    return xa_air_m4b_o1_opt_single_pass(cmod, plan, chk);
  } else {
    return xa_compile_air_m4b_cmod_elf_plan(cmod, prof, chk);
  }
}

/// Emit the M4b pipeline using LPT-balanced parallel fused chunks and single-wave RT overlap when JIT is detected; a
/// pending deferred type check `chk` rides at index 0 of the codegen wave, else runs before sequential codegen. Only
/// the sandbox selects the sequential uninlined path; a `--caps` grant changes no code generation.
// effects: (!jit !try)
[[nodiscard]] AlVal xa_compile_air_m4b_cmod_elf_plan(auto cmod0, auto prof, auto chk) {
  const auto top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), int64_t{0});
  const auto n_f0 = al_fx_add(xa_list_len(xa_cmod_xcmfunord(cmod0)), xa_list_len(xa_cmod_xcmtops(cmod0)));
  const auto sb = xa_cmod_sandbox_p(cmod0);
  const auto no_inl = xa_air_m4b_no_inline_p(cmod0, prof);
  const auto inline_p = al_and(
    xa_cmod_o2_p(cmod0),
    [&]() -> AlVal {
      return (al_is_null(no_inl) && al_is_null(sb));
    }
  );
  const auto wp_p = al_and(
    al_is_null(sb),
    [&]() -> AlVal {
      return al_and(
        (n_f0 >= int64_t{64}),
        [&]() -> AlVal {
          return al_or(
            xa_air_wproof_module_proposals_p(cmod0),
            [&]() -> AlVal {
              return al_and(
                xa_cmod_o2_p(cmod0),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(prof),
                    [&]() -> AlVal {
                      return al_and(
                        (n_f0 <= int64_t{2048}),
                        [&]() -> AlVal {
                          return xa_air_pwf_utbl_pvec_p(xa_cmod_utbl(cmod0));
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
  const auto par_fused_p = (al_is_null(sb) && (n_f0 >= int64_t{64}) && al_is_null(wp_p));
  if (al_truthy(par_fused_p)) {
    const auto sr = xa_air_l_scan_cmod(cmod0, top_fn, nullptr);
    const auto fn_lbl_map0 = xa_be_x64_fpx_label_map(xa_air_add_scan_def_lbls(sr, xa_air_build_fn_lbl_map(cmod0, top_fn)));
    if (al_truthy(xa_air_err_p(sr))) {
      throw std::runtime_error(al_str(al_tail(sr)));
    } else {
      const auto fn_sigs = al_nth(int64_t{0}, al_tail(sr));
      const auto d_sp = xa_air_split_top_defs(al_nth(int64_t{1}, al_tail(sr)), top_fn, nullptr, nullptr);
      const auto defs = al_head(d_sp);
      const auto top_defs = al_tail(d_sp);
      const auto pre_jit_p = xa_air_m4b_pre_jit_p(cmod0);
      const auto cmodp = xa_par_preintern_loop(
        xa_cmod_xcmtops(cmod0),
        xa_par_preintern_defuns(xa_cmod_xcmfunord(cmod0), cmod0)
      );
      const auto cmodw = xa_air_m4b_worker_cmod(cmodp, prof);
      const auto id0 = xa_cmod_xcmid(cmodp);
      const auto bclo_arg = al_if(al_truthy(pre_jit_p), [&]() { return nullptr; }, [&]() { return al_sym("raw"); });
      const auto target = xa_air_ra_target_x64();
      const auto pure_clo = xa_air_l_cmod_pure_clo_p(cmod0, true);
      const auto nchunks = xa_air_choose_nchunks(xa_list_len(defs), pre_jit_p);
      const auto o1_par_p = ((!al_truthy(xa_cmod_o2_p(cmod0))) &&
        al_is_null(sb) &&
        al_is_null(no_inl) &&
        (!al_truthy(pre_jit_p)));
      const auto o1_prep = al_if(al_truthy(o1_par_p), [&]() { return xa_air_m4b_o1_par_prep(cmod0, fn_sigs, defs, top_defs, top_fn, pure_clo, nchunks); }, [&]() { return nullptr; });
      const auto u_chunks = al_if(al_is_null(o1_prep), [&]() { return xa_air_lpt_partition(xa_air_weight_defs_loop(defs, nullptr), nchunks); }, [&]() { return al_nth(int64_t{0}, o1_prep); });
      const auto has_rc = al_and((!al_is_null(o1_prep)), [&]() -> AlVal { return al_nth(int64_t{1}, o1_prep); });
      const auto o1_std_ctx = [&]() -> AlVal {
        if ((!al_is_null(o1_prep)) && (al_len(al_nth(int64_t{2}, o1_prep)) > int64_t{0})) {
          return al_list(
            al_nth(int64_t{2}, o1_prep),
            al_nth(int64_t{3}, o1_prep),
            al_nth(int64_t{4}, o1_prep),
            nullptr,
            nullptr
          );
        } else {
          return nullptr;
        }
      }();
      const auto o1_rmv_ctx = [&]() -> AlVal {
        if (al_truthy(has_rc)) {
          return al_list(
            al_nth(int64_t{2}, o1_prep),
            al_nth(int64_t{3}, o1_prep),
            al_nth(int64_t{4}, o1_prep),
            true,
            al_nth(int64_t{5}, o1_prep)
          );
        } else {
          return nullptr;
        }
      }();
      const auto wopts = al_if(al_list_empty(o1_std_ctx), [&]() { return al_list(pre_jit_p, prof, inline_p, pure_clo, bclo_arg, target); }, [&]() { return al_list(pre_jit_p, prof, inline_p, pure_clo, bclo_arg, target, o1_std_ctx); });
      const auto wopts_rc = al_if(al_list_empty(o1_rmv_ctx), [&]() { return wopts; }, [&]() { return al_list(pre_jit_p, prof, inline_p, pure_clo, bclo_arg, target, o1_rmv_ctx); });
      const auto k_user = xa_list_len(u_chunks);
      if (al_truthy(pre_jit_p)) {
        const auto u_tasks = xa_air_m4b_mk_def_tasks(
          u_chunks,
          int64_t{0},
          id0,
          cmodw,
          fn_sigs,
          fn_lbl_map0,
          top_fn,
          wopts,
          al_sym("def"),
          nullptr
        );
        const auto top_task = [&]() -> AlVal {
          if (al_is_null(top_defs)) {
            return nullptr;
          } else {
            return al_cons(al_sym("def"), al_list(
              k_user,
              (id0 + ((k_user + int64_t{1}) * int64_t{10000000})),
              ((k_user + int64_t{1}) * int64_t{1000000}),
              top_defs,
              cmodw,
              fn_sigs,
              fn_lbl_map0,
              top_fn,
              wopts
            ));
          }
        }();
        return xa_air_m4b_finish_unified_jit(cmodp, top_fn, u_tasks, top_task, k_user, id0, chk);
      } else {
        const auto u_tasks = [&]() -> AlVal {
          if (al_truthy(has_rc)) {
            return al_cons(al_list(
              int64_t{0},
              (id0 + int64_t{10000000}),
              int64_t{1000000},
              al_head(u_chunks),
              cmodw,
              fn_sigs,
              fn_lbl_map0,
              top_fn,
              wopts_rc
            ), xa_air_m4b_mk_def_tasks(
              al_tail(u_chunks),
              int64_t{1},
              id0,
              cmodw,
              fn_sigs,
              fn_lbl_map0,
              top_fn,
              wopts,
              nullptr,
              nullptr
            ));
          } else {
            return xa_air_m4b_mk_def_tasks(
              u_chunks,
              int64_t{0},
              id0,
              cmodw,
              fn_sigs,
              fn_lbl_map0,
              top_fn,
              wopts,
              nullptr,
              nullptr
            );
          }
        }();
        const auto has_top = (!al_is_null(top_defs));
        const auto all_tasks = xa_air_list_to_vec(
          [&]() -> AlVal {
            if (al_truthy(has_top)) {
              return xa_append_fast(
                u_tasks,
                al_list(
                  al_list(
                    k_user,
                    (id0 + ((k_user + int64_t{1}) * int64_t{10000000})),
                    ((k_user + int64_t{1}) * int64_t{1000000}),
                    top_defs,
                    cmodw,
                    fn_sigs,
                    fn_lbl_map0,
                    top_fn,
                    wopts
                  )
                )
              );
            } else {
              return u_tasks;
            }
          }()
        );
        const auto wave = xa_air_m4b_pmap_def_bclo(all_tasks, chk);
        const auto raw_vec = al_head(wave);
        const auto bclo_tbl = al_tail(wave);
        const auto top_raw = al_if(al_truthy(has_top), [&]() { return al_at(raw_vec, k_user); }, [&]() { return nullptr; });
        const auto unp0 = xa_air_m4b_unpack_fused_loop(
          raw_vec,
          int64_t{0},
          k_user,
          nullptr,
          pre_jit_p,
          AlMap{},
          nullptr,
          AlMap{},
          nullptr,
          int64_t{0}
        );
        const auto unp = [&]() -> AlVal {
          if (al_is_null(top_raw)) {
            return unp0;
          } else {
            const auto t_unp = xa_air_m4b_unpack_fused_loop(
              std::vector<AlVal>{top_raw},
              int64_t{0},
              int64_t{1},
              nullptr,
              al_nth(int64_t{1}, unp0),
              AlMap{},
              nullptr,
              AlMap{},
              nullptr,
              al_nth(int64_t{4}, unp0)
            );
            const auto tj = al_nth(int64_t{1}, t_unp);
            const auto tb = al_if(al_truthy(tj), [&]() { return nullptr; }, [&]() { return xa_air_m4b_merge_bclos(al_nth(int64_t{2}, t_unp), al_nth(int64_t{2}, unp0)); });
            const auto tr = al_if(al_truthy(tj), [&]() { return nullptr; }, [&]() { return xa_append_fast(al_nth(int64_t{3}, t_unp), al_nth(int64_t{3}, unp0)); });
            return al_list(al_nth(int64_t{0}, unp0), tj, tb, tr, al_nth(int64_t{4}, t_unp));
          }
        }();
        const auto user_res_vec = al_nth(int64_t{0}, unp);
        const auto top_cres = al_if(al_is_null(top_raw), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, top_raw); });
        const auto jit_chunks = al_nth(int64_t{1}, unp);
        const auto chunk_bclos = al_if(al_truthy(jit_chunks), [&]() { return nullptr; }, [&]() { return xa_air_m4b_filter_bclos(al_nth(int64_t{2}, unp), bclo_tbl, nullptr); });
        const auto u_refs = al_nth(int64_t{3}, unp);
        const auto qs_roots = xa_air_m4b_qs_roots(al_nth(int64_t{4}, unp));
        const auto cmod_bclos = al_if(al_truthy(jit_chunks), [&]() { return nullptr; }, [&]() { return xa_air_m4b_cmod_bclos_tbl(cmodp, bclo_tbl); });
        const auto bclo_refs0 = al_if(al_truthy(jit_chunks), [&]() { return nullptr; }, [&]() { return xa_air_m4b_merge_bclos(chunk_bclos, cmod_bclos); });
        const auto uses_jit_p = al_or(jit_chunks, [&]() -> AlVal { return xa_air_m4b_any_full_runtime_ref_p(bclo_refs0); });
        const auto jit_note_p = xa_air_m4b_jit_note_p(uses_jit_p, cmodp);
        const auto cmod_rt0 = xa_cmod_upd(cmodp, al_sym(":id"), (id0 + ((k_user + int64_t{3}) * int64_t{10000000})));
        const auto s2 = xa_air_m4b_stage2_rt_prep_tbl(
          u_refs,
          cmod_rt0,
          uses_jit_p,
          bclo_refs0,
          qs_roots,
          jit_note_p,
          nullptr,
          true,
          bclo_tbl
        );
        const auto cmod0d = al_nth(int64_t{0}, s2);
        const auto sst2 = al_nth(int64_t{1}, s2);
        const auto bclo_refs = al_nth(int64_t{2}, s2);
        const auto jit_syms = al_nth(int64_t{3}, s2);
        const auto pos0 = al_head(sst2);
        const auto pad0 = al_if(al_truthy(xa_cmod_o2_p(cmod0d)), [&]() { return xa_align32_pad(pos0); }, [&]() { return int64_t{0}; });
        const auto pos0a = al_fx_add(pos0, pad0);
        const auto acc0a = xa_push_nops(pad0, al_nth(int64_t{2}, sst2));
        const auto fpr = xa_par_merge_chunks_opts(
          user_res_vec,
          int64_t{0},
          cmod0d,
          int64_t{4194304},
          pos0a,
          al_nth(int64_t{1}, sst2),
          acc0a,
          xa_cmod_xcmcold(cmod0d),
          xa_cmod_xcmsyms(cmod0d),
          xa_cmod_xcmsymord(cmod0d),
          xa_cmod_xcmstrs(cmod0d),
          xa_cmod_xcmstrord(cmod0d),
          xa_cmod_xcmbigs(cmod0d),
          xa_cmod_xcmbigord(cmod0d),
          xa_cmod_xcmquos(cmod0d),
          xa_cmod_xcmdata(cmod0d),
          true
        );
        const auto cmod1a = xa_cmod_upd(al_head(fpr), al_sym(":code"), nullptr);
        const auto cmod1 = al_if(al_is_null(top_cres), [&]() { return cmod1a; }, [&]() { return xa_air_merge_chunk_cmod(top_cres, cmod1a); });
        const auto sst3 = al_tail(fpr);
        const auto iq = xa_air_m4b_compile_init_program_qs(cmod1, top_fn, sst3);
        const auto ipr = al_head(iq);
        const auto modf = al_head(ipr);
        const auto sstf0 = al_tail(ipr);
        const auto sstf = al_if(al_is_null(top_cres), [&]() { return sstf0; }, [&]() { return xa_air_append_chunk_code(top_cres, int64_t{4194304}, sstf0); });
        const auto bclo_refs_f = al_if(al_truthy(uses_jit_p), [&]() { return bclo_refs; }, [&]() { return xa_air_m4b_merge_bclos(bclo_refs, xa_air_m4b_cmod_bclos_tbl(modf, bclo_tbl)); });
        const auto udata = xa_air_m4b_user_data_qs(modf, al_tail(iq));
        const auto rtdata = xa_air_m4b_rt_data_for_live_tbl(
          bclo_refs_f,
          jit_syms,
          uses_jit_p,
          sstf,
          udata,
          bclo_tbl
        );
        return xa_dwarf_finish_elf(
          modf,
          sstf,
          rtdata,
          udata,
          al_if(al_truthy(jit_note_p), [&]() { return al_cat("M4B_X64_", "JIT_V01"); }, [&]() { return nullptr; })
        );
      }
    }
  } else if (al_truthy(wp_p)) {
    return xa_air_m4b_wproof_route(cmod0, top_fn, prof, chk);
  } else {
    const auto lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, al_list("module", true, nullptr));
    const auto hmod = [&]() -> AlVal {
      if (al_truthy(xa_air_err_p(lr))) {
        throw std::runtime_error(al_str(al_tail(lr)));
      } else {
        return al_tail(lr);
      }
    }();
    return xa_air_m4b_finish_hmod_chk(cmod0, top_fn, prof, inline_p, no_inl, hmod, nullptr, chk);
  }
}

/// Optimize the shared AIR-H module, then generate its runtime, user code, and ELF data.
[[nodiscard]] AlVal xa_air_m4b_finish_hmod(auto cmod0, auto top_fn, auto prof, auto inline_p, auto no_inl, auto hmod) {
  return xa_air_m4b_finish_hmod_chk(
    cmod0,
    top_fn,
    prof,
    inline_p,
    no_inl,
    hmod,
    nullptr,
    nullptr
  );
}

/// Verify the fully optimized module before emission and request post-RA checks for every user function.
[[nodiscard]] AlVal xa_air_m4b_finish_hmod_ir(auto cmod0, auto top_fn, auto prof, auto inline_p, auto no_inl, auto hmod, auto verify_ir) {
  return xa_air_m4b_finish_hmod_chk(
    cmod0,
    top_fn,
    prof,
    inline_p,
    no_inl,
    hmod,
    verify_ir,
    nullptr
  );
}

/// Order-preserving small-module M4b backend overlapping `chk`, `bclo-tbl`, `kd-seeds`, and per-function AIR opt waves.
// local
[[nodiscard]] AlVal xa_air_m4b_finish_hmod_chk(auto cmod0, auto top_fn, auto prof, auto inline_p, auto no_inl, auto hmod, auto verify_ir, auto chk) {
  const auto fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
  const auto hfuncs0 = xa_air_mod_funcs(hmod);
  const auto mod_data = xa_air_mod_data(hmod);
  const auto data_map = xa_air_build_data_map_loop(mod_data, AlMap{});
  const auto hfuncs1 = [&]() -> AlVal {
    if (al_truthy(inline_p)) {
      return xa_air_opt_h_inline_m4b_fns(
        hfuncs0,
        xa_air_opt_h_inline_build_data_kinds(mod_data, AlMap{})
      );
    } else {
      return hfuncs0;
    }
  }();
  const auto hmod1 = al_if(al_truthy(inline_p), [&]() { return xa_air_mk_mod(xa_air_mod_name(hmod), mod_data, hfuncs1, xa_air_mod_attrs(hmod)); }, [&]() { return hmod; });
  const auto o0_p = al_eq(no_inl, al_sym("o0"));
  const auto par_small = ((!al_truthy(o0_p)) &&
    al_is_null(verify_ir) &&
    al_is_null(xa_cmod_sandbox_p(cmod0)) &&
    (xa_list_len(hfuncs1) >= int64_t{4}));
  const auto opt_res = [&]() -> AlVal {
    if (al_truthy(par_small)) {
      return xa_air_m4b_opt_hmod_par_small(
        hmod1,
        al_or(inline_p, [&]() -> AlVal { return no_inl; }),
        xa_cmod_o2_p(cmod0),
        chk
      );
    } else {
      [[maybe_unused]] const auto _c = xa_air_run_deferred_chk(chk);
      return al_cons(xa_air_opt_compile_hmod_opts(
        o0_p,
        hmod1,
        al_or(inline_p, [&]() -> AlVal { return no_inl; })
      ), nullptr);
    }
  }();
  const auto lmod0 = al_head(opt_res);
  const auto lfuncs0 = xa_air_mod_funcs(lmod0);
  const auto fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs0, fn_lbl_map0, int64_t{0});
  const auto cmod0b = xa_air_preintern_data_loop(
    mod_data,
    xa_air_emit_lam_clos(lfuncs0, fn_lbl_map, top_fn, cmod0)
  );
  const auto lmod0b = [&]() -> AlVal {
    if (al_is_null(prof)) {
      return lmod0;
    } else {
      return xa_air_mk_mod(
        xa_air_mod_name(lmod0),
        xa_air_mod_data(lmod0),
        xa_air_attach_prof_fids_loop(lfuncs0, xa_cmod_xcmfuns(cmod0b), top_fn, nullptr),
        xa_air_mod_attrs(lmod0)
      );
    }
  }();
  const auto bclo_tbl = al_if(al_is_null(al_tail(opt_res)), [&]() { return xa_air_rt_bclo_table(); }, [&]() { return al_tail(opt_res); });
  const auto bclo_refs0 = xa_air_m4b_collect_bclo_refs_tbl(lmod0b, cmod0b, bclo_tbl);
  const auto uses_jit_p = xa_air_m4b_mod_uses_jit_p(lmod0b, bclo_refs0);
  const auto lmod = al_if(((!al_truthy(uses_jit_p)) && al_is_null(xa_cmod_sandbox_p(cmod0b))), [&]() { return xa_air_opt_no_sb2_mod(lmod0b); }, [&]() { return lmod0b; });
  [[maybe_unused]] const auto _verify = al_if(al_truthy(verify_ir), [&]() { return xa_air_m4b_verify_user(lmod); }, [&]() { return true; });
  const auto jit_note_p = xa_air_m4b_jit_note_p(uses_jit_p, cmod0b);
  const auto s2 = xa_air_m4b_stage2_rt_opts_tbl(
    lmod,
    cmod0b,
    uses_jit_p,
    bclo_refs0,
    jit_note_p,
    bclo_tbl
  );
  const auto cmod0d = al_nth(int64_t{0}, s2);
  const auto sst2 = al_nth(int64_t{1}, s2);
  const auto bclo_refs = al_nth(int64_t{2}, s2);
  const auto jit_syms = al_nth(int64_t{3}, s2);
  const auto ipr = [&]() -> AlVal {
    if (al_truthy(verify_ir)) {
      return xa_air_m4b_stage3_verified(
        xa_air_mod_funcs(lmod),
        fn_lbl_map,
        data_map,
        cmod0d,
        top_fn,
        sst2
      );
    } else {
      return xa_air_m4b_stage3_compile(
        xa_air_mod_funcs(lmod),
        fn_lbl_map,
        data_map,
        cmod0d,
        top_fn,
        sst2
      );
    }
  }();
  const auto modf = al_head(ipr);
  const auto sstf = al_tail(ipr);
  const auto bclo_refs_f = al_if(al_truthy(uses_jit_p), [&]() { return bclo_refs; }, [&]() { return xa_air_m4b_merge_bclos(bclo_refs, xa_air_m4b_cmod_bclos_tbl(modf, bclo_tbl)); });
  const auto udata = xa_build_user_data_pooled(modf);
  const auto rtdata = xa_air_m4b_rt_data_for_live_tbl(
    bclo_refs_f,
    jit_syms,
    uses_jit_p,
    sstf,
    udata,
    bclo_tbl
  );
  return xa_dwarf_finish_elf(
    modf,
    sstf,
    rtdata,
    udata,
    al_if(al_truthy(jit_note_p), [&]() { return al_cat("M4B_X64_", "JIT_V01"); }, [&]() { return nullptr; })
  );
}

/// Emit checked functions and top-level initialization in the same order as the stock ELF path.
/// Compile user AIR-L functions with the verified single-threaded IR pipeline, returning `(list modf sstf user-irs pre-init)`.
// local
[[nodiscard]] AlVal xa_air_m4b_stage3_verified_irs(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto top_fn, auto sst) {
  const auto split = xa_air_split_top_fn(funcs, top_fn, xa_cmod_xcmfuns(cmod), nullptr, nullptr);
  const auto tgt = xa_air_ra_target_x64();
  const auto user = xa_obj_x64_compile_fns_td_ir(
    al_head(split),
    fn_lbl_map,
    data_map,
    cmod,
    tgt,
    nullptr,
    true,
    nullptr
  );
  const auto top = xa_obj_x64_compile_fns_td_ir(
    al_tail(split),
    fn_lbl_map,
    data_map,
    al_head(user),
    tgt,
    nullptr,
    true,
    nullptr
  );
  const auto init = xa_air_m4b_compile_init_program(
    al_head(top),
    top_fn,
    xa_air_stream_irs(al_tail(user), sst)
  );
  return al_list(
    al_head(init),
    xa_air_stream_irs(al_tail(top), al_tail(init)),
    xa_append_fast(al_tail(user), al_tail(top)),
    al_head(top)
  );
}

// local
[[nodiscard]] AlVal xa_air_m4b_stage3_verified(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto top_fn, auto sst) {
  const auto r = xa_air_m4b_stage3_verified_irs(funcs, fn_lbl_map, data_map, cmod, top_fn, sst);
  return al_cons(al_nth(int64_t{0}, r), al_nth(int64_t{1}, r));
}

/// A distinct native ELF entry prevents older compilers from silently accepting a verified build request.
// effects: (!jit !io !fs-ro !try)
[[nodiscard]] AlVal xa_compile_air_elf_verified(auto forms, auto caps_str, auto shk, auto prof, auto pure, auto o2, auto contracts, auto trace_fn, auto a64, auto dbg) {
  if (al_is_null(xa_cli_verify_ir_p())) {
    throw std::runtime_error(al_str("Missing --verify-ir for the verified ELF entry"));
  } else if (al_truthy(a64) && al_truthy(dbg)) {
    return xa_compile_air_a64_elf_dbg(
      forms,
      caps_str,
      shk,
      prof,
      pure,
      o2,
      contracts,
      trace_fn,
      dbg
    );
  } else if (al_truthy(a64)) {
    return xa_be_a64_build_elf_from_air_opts(
      forms,
      caps_str,
      shk,
      prof,
      pure,
      o2,
      contracts,
      trace_fn
    );
  } else if (al_truthy(dbg)) {
    return xa_compile_air_m4b_elf_dbg(
      forms,
      caps_str,
      shk,
      prof,
      pure,
      o2,
      contracts,
      trace_fn,
      dbg
    );
  } else {
    return xa_compile_air_m4b_elf_full_prof(
      forms,
      caps_str,
      shk,
      prof,
      pure,
      o2,
      contracts,
      trace_fn
    );
  }
}

/// Default-option M4b build (no profiling, contracts, or tracing).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_air_m4b_elf_full(auto forms, auto caps_str, auto shk, auto pure, auto o2) {
  return xa_compile_air_m4b_elf_full_prof(
    forms,
    caps_str,
    shk,
    nullptr,
    pure,
    o2,
    nullptr,
    nullptr
  );
}

/// Compile forms at `-O0` (fast dev compile: skips AIR-H/AIR-L optimization passes) into a packed M4b ELF64 binary.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_air_m4b_elf_o0(auto forms) {
  const auto cmod = xa_air_prep_cmod_opts(
    forms,
    "all",
    true,
    nullptr,
    true,
    nullptr,
    nullptr,
    nullptr,
    true
  );
  const auto top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod), int64_t{0});
  const auto lr = xa_air_l_lower_mod_cmod_opts(cmod, top_fn, al_list("module", true, nullptr));
  const auto hmod = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(lr))) {
      throw std::runtime_error(al_str(al_tail(lr)));
    } else {
      return al_tail(lr);
    }
  }();
  return xa_air_m4b_finish_hmod_chk(
    cmod,
    top_fn,
    nullptr,
    nullptr,
    al_sym("o0"),
    hmod,
    xa_cli_verify_ir_p(),
    nullptr
  );
}

/// Compile forms into a packed shaken M4b AIR-runtime ELF64 binary.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_air_m4b_elf_packed(auto forms) {
  return xa_compile_air_m4b_elf_full(forms, "all", true, true, nullptr);
}

/// Compile forms at `-O2` into a packed shaken M4b AIR-runtime ELF64 binary (the `alien -O2` build).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_air_m4b_elf_o2(auto forms) {
  return xa_compile_air_m4b_elf_full(forms, "all", true, true, true);
}

/// Compile forms into a packed shaken M4b AIR-runtime ELF64 binary with runtime `requires`/`ensures` checks enabled.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_air_m4b_elf_contracts(auto forms) {
  return xa_compile_air_m4b_elf_full_prof(
    forms,
    "all",
    true,
    nullptr,
    true,
    nullptr,
    true,
    nullptr
  );
}

/// `-O2` twin of `xa-compile-air-m4b-elf-contracts` (runtime contract checks on the `-O2` build).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_air_m4b_elf_contracts_o2(auto forms) {
  return xa_compile_air_m4b_elf_full_prof(forms, "all", true, nullptr, true, true, true, nullptr);
}

/// Compile the trusted `tools/xa_eval_ext.aln` evaluator into a packed M4b ELF64 binary with the host actor stash ops
/// (`__xa_recv_stash_take` / `__xa_recv_stash_put`) admitted; every other source keeps rejecting them.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_air_m4b_elf_eval(auto forms) {
  const auto tc_mode = [&]() -> AlVal {
    if (al_truthy(xa_cli_no_typecheck_p())) {
      return true;
    } else if (al_truthy(xa_cli_strict_types_p())) {
      return al_sym("strict");
    } else {
      return nullptr;
    }
  }();
  return xa_compile_air_m4b_cmod_elf(
    xa_air_prep_cmod_core(
      forms,
      "all",
      true,
      nullptr,
      true,
      nullptr,
      nullptr,
      nullptr,
      true,
      tc_mode,
      nullptr,
      true,
      nullptr
    ),
    nullptr
  );
}

/// Compile forms into a hex-encoded M4b AIR-runtime ELF64 binary (string <= 32 MiB, or chunk list > 32 MiB).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_air_m4b_elf(auto forms) {
  const auto packed = xa_compile_air_m4b_elf_packed(forms);
  return xa_chunks_to_hex_safe(al_tail(packed));
}

/// Portable `--compile-daemon` prefix hook (looked up by name by `rt_cli_run_comp_daemon`): M4b builds need
/// no prebuilt runtime prefix, so the cached per-daemon prefix is nil.
[[nodiscard]] AlVal xa_daemon_prefix() {
  return nullptr;
}

/// Portable `--compile-daemon` compile hook: build one packed, shaken M4b x86-64 ELF64 per request (the
/// prefix is unused).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_daemon_compile(auto forms, [[maybe_unused]] auto _pfx) {
  return xa_compile_air_m4b_elf_packed(forms);
}

/// Resolve stub `(name . kind)` pairs against the final label table `tbl` into `(name kind start-va nil)`.
// local
[[nodiscard]] AlVal xa_m4b_img_stubs(auto pairs, auto tbl, auto acc) {
  if (al_is_null(pairs)) {
    return acc;
  } else {
    const auto nm = al_head(al_head(pairs));
    const auto va = xa_lbl_get_val(nm, tbl);
    return xa_m4b_img_stubs(
      al_tail(pairs),
      tbl,
      al_if(al_is_int(va), [&]() { return al_cons(al_list(nm, al_sym("stub"), va, nullptr), acc); }, [&]() { return acc; })
    );
  }
}

/// Resolve linked runtime routine names in `[4194496, code-end-va)` against `tbl` and the whole-runtime `fpre` table.
// local
[[nodiscard]] AlVal xa_m4b_img_rts(auto rnames, auto fpre, auto tbl, auto code_end_va, auto seen, auto acc) {
  if (al_is_null(rnames)) {
    return acc;
  } else {
    const auto nm = al_head(rnames);
    const auto va = xa_lbl_get_val(nm, tbl);
    if (al_is_int(va) && (va >= int64_t{4194496}) && (va < code_end_va) && (!(al_has(seen, nm)))) {
      return xa_m4b_img_rts(
        al_tail(rnames),
        fpre,
        tbl,
        code_end_va,
        al_put(seen, nm, true),
        al_cons(al_list(nm, al_sym("rt"), va, (!(al_is_null(xa_sb_get_val(nm, fpre))))), acc)
      );
    } else {
      return xa_m4b_img_rts(al_tail(rnames), fpre, tbl, code_end_va, seen, acc);
    }
  }
}

/// Resolve user AIR-L functions against `fn-lbl-map` and `tbl` into `(lbl 'user start-va air-name)`.
// local
[[nodiscard]] AlVal xa_m4b_img_users(auto lfuncs, auto fn_lbl_map, auto tbl, auto seen, auto acc) {
  if (al_is_null(lfuncs)) {
    return acc;
  } else {
    const auto nm = xa_air_fn_name(al_head(lfuncs));
    const auto ent = al_get(fn_lbl_map, nm);
    const auto lbl = al_if(al_is_pair(ent), [&]() { return al_head(ent); }, [&]() { return nullptr; });
    const auto va = al_if(al_is_str(lbl), [&]() { return xa_lbl_get_val(lbl, tbl); }, [&]() { return nullptr; });
    if (al_is_int(va) && (!(al_has(seen, lbl)))) {
      return xa_m4b_img_users(
        al_tail(lfuncs),
        fn_lbl_map,
        tbl,
        al_put(seen, lbl, true),
        al_cons(al_list(lbl, al_sym("user"), va, nm), acc)
      );
    } else {
      return xa_m4b_img_users(al_tail(lfuncs), fn_lbl_map, tbl, seen, acc);
    }
  }
}

/// Collect all top-level tiled items (stubs, runtime routines, user functions, `xa_init_program`) for `(rt-air-v1 ...)`.
// local
[[nodiscard]] AlVal xa_m4b_img_collect_items(auto tramp_ir, auto stub_ir, auto rt_kept_map, auto lfuncs, auto fn_lbl_map, auto fpre, auto tbl, auto code_end_va) {
  const auto s0 = xa_m4b_ir_top_labels(tramp_ir, al_sym("stub"), AlMap{}, nullptr);
  const auto s1 = xa_m4b_ir_top_labels(stub_ir, al_sym("stub"), al_head(s0), al_tail(s0));
  const auto s2 = al_if(al_is_int(xa_lbl_get_val("xa_init_program", tbl)), [&]() { return al_cons(al_cons("xa_init_program", al_sym("stub")), al_tail(s1)); }, [&]() { return al_tail(s1); });
  const auto seen1 = al_put(al_head(s1), "xa_init_program", true);
  const auto a0 = xa_m4b_img_stubs(s2, tbl, nullptr);
  const auto rnames = al_if(al_is_null(rt_kept_map), [&]() { return nullptr; }, [&]() { return al_map_keys(rt_kept_map); });
  const auto a1 = xa_m4b_img_rts(rnames, fpre, tbl, code_end_va, seen1, a0);
  return xa_m4b_img_users(lfuncs, fn_lbl_map, tbl, seen1, a1);
}

/// Compile `forms` to a verified production M4b x86-64 ELF at `elf-path` and write its matching `(rt-air-v1 ...)`
/// AIR-H/AIR-L/MIR verification dump to `dump-path` for offline `alien-ir-verify --image` verification.
// effects: (!fs-rw !jit !io !try)
[[nodiscard]] AlVal xa_dump_air_m4b_image_to(auto forms, auto elf_path, auto dump_path, auto o2) {
  const auto cmod0 = xa_xao_cmod_fp_contract(xa_air_prep_cmod_opts(forms, "all", true, nullptr, true, o2, nullptr, nullptr, true));
  const auto top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), int64_t{0});
  const auto fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
  const auto lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, al_list("module", true, nullptr));
  const auto hmod = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(lr))) {
      throw std::runtime_error(al_str(al_tail(lr)));
    } else {
      return al_tail(lr);
    }
  }();
  const auto mod_data = xa_air_mod_data(hmod);
  const auto data_map = xa_air_build_data_map_loop(mod_data, AlMap{});
  const auto lmod = xa_air_opt_compile_hmod(nullptr, hmod);
  const auto lfuncs = xa_air_mod_funcs(lmod);
  const auto fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, int64_t{0});
  const auto cmod0b = xa_air_preintern_data_loop(
    mod_data,
    xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0)
  );
  [[maybe_unused]] const auto _verify = xa_air_m4b_verify_user(lmod);
  const auto bclo_refs0 = xa_air_rt_collect_bclo_refs(lmod, cmod0b);
  const auto bclo_tbl = xa_air_rt_bclo_table();
  const auto index = xa_comp_tmpl_index(xa_air_m4b_tmpl_texts());
  const auto u_refs = xa_air_rt_shake_scan_mod_fns(lfuncs, nullptr);
  const auto q_roots = xa_air_m4b_mod_init_roots(lfuncs, mod_data);
  const auto raw = xa_air_m4b_select_rt_raw_prep(
    u_refs,
    cmod0b,
    nullptr,
    bclo_refs0,
    q_roots,
    bclo_tbl,
    index,
    nullptr,
    true
  );
  const auto cli_main_p = xa_air_m4b_main_export_p(cmod0b);
  const auto tramp_ir = xa_air_m4b_trampoline_ir_mask((xa_air_m4b_tramp_mask_from_kept(cli_main_p, al_nth(int64_t{4}, raw), u_refs, bclo_refs0) | (al_truthy(o2) ? int64_t{8192} : int64_t{0})));
  const auto stub_ir = xa_air_m4b_nonjit_stubs_ir(al_nth(int64_t{4}, raw));
  const auto sst1a = xa_stream_add_ir(tramp_ir, int64_t{4194304}, xa_stream_new(xa_elf_code_off(), nullptr));
  const auto sst1 = al_if(al_is_null(stub_ir), [&]() { return sst1a; }, [&]() { return xa_stream_add_ir(stub_ir, int64_t{4194304}, sst1a); });
  const auto rpr = xa_air_par_lower_compile_rt(
    al_nth(int64_t{1}, raw),
    "x86-64",
    al_nth(int64_t{2}, raw),
    bclo_tbl,
    al_nth(int64_t{0}, raw),
    al_nth(int64_t{3}, raw),
    nullptr,
    cmod0b,
    sst1,
    index
  );
  const auto sst2a = al_nth(int64_t{1}, rpr);
  const auto sst2 = al_list(
    al_head(sst2a),
    xa_m4b_apply_zero_stub_lbls(xa_air_rt_zero_stub_alts(), al_nth(int64_t{1}, sst2a)),
    al_nth(int64_t{2}, sst2a)
  );
  const auto bclo_refs = [&]() -> AlVal {
    if (al_is_pair(al_nth(int64_t{5}, raw))) {
      return xa_air_m4b_merge_bclos(
        bclo_refs0,
        xa_air_rt_bclo_refs_from_lists(
          al_nth(int64_t{2}, rpr),
          al_head(al_nth(int64_t{5}, raw))
        )
      );
    } else {
      return xa_air_m4b_merge_bclos(
        bclo_refs0,
        xa_air_rt_bclo_refs_from_fn_lists(
          al_nth(int64_t{2}, rpr),
          al_nth(int64_t{0}, raw),
          nullptr,
          bclo_tbl
        )
      );
    }
  }();
  const auto ipr3 = xa_air_m4b_stage3_verified_irs(
    lfuncs,
    fn_lbl_map,
    data_map,
    al_nth(int64_t{0}, rpr),
    top_fn,
    sst2
  );
  const auto modf = al_nth(int64_t{0}, ipr3);
  const auto sstf = al_nth(int64_t{1}, ipr3);
  const auto user_irs = al_nth(int64_t{2}, ipr3);
  const auto pre_init = al_nth(int64_t{3}, ipr3);
  const auto init_quos = al_reverse(xa_cmod_xcmquos(pre_init));
  const auto init_args = al_list(
    xa_cmod_xcmid(pre_init),
    top_fn,
    (!al_is_null(xa_cmod_xcmtops(pre_init))),
    al_reverse(xa_cmod_xcmsymord(pre_init)),
    al_reverse(xa_cmod_xcmbigord(pre_init)),
    al_if(al_is_null(init_quos), [&]() { return nullptr; }, [&]() { return al_reverse(xa_cmod_xcmstrord(pre_init)); }),
    init_quos
  );
  const auto jtbl_m = xa_m4b_jtbls_to_map(
    xa_dump_air_mir_extract_jtbls(xa_cmod_xcmdata(modf), nullptr, nullptr, AlMap{}, nullptr),
    AlMap{}
  );
  const auto bclo_refs_f = xa_air_m4b_merge_bclos(bclo_refs, xa_air_rt_collect_bclo_refs(nullptr, modf));
  const auto udata = xa_build_user_data_pooled(modf);
  const auto rtdata = xa_air_m4b_rt_data_for_live(bclo_refs_f, nullptr, nullptr, sstf, udata);
  const auto bsssize = int64_t{0};
  const auto parts = xa_stream_finish_elf_parts(sstf, rtdata, udata, bsssize, nullptr);
  const auto elf_bytes = xa_chunks_to_bytes(al_tail(al_at_c<0>(parts)));
  [[maybe_unused]] const auto _welf = xa_obj_write_file(elf_path, elf_bytes);
  const auto tbl3 = al_at_c<1>(parts);
  const auto fpre = xa_be_x64_fpx_user_table();
  const auto raw_items = xa_m4b_img_collect_items(
    tramp_ir,
    stub_ir,
    al_nth(int64_t{4}, raw),
    lfuncs,
    fn_lbl_map,
    fpre,
    tbl3,
    al_fx_add(int64_t{4194304}, al_at_c<2>(parts))
  );
  const auto core_roots = xa_air_rt_compact_core_roots();
  const auto err_roots = xa_air_m4b_tmpl_err_roots(core_roots, nullptr);
  const auto ctx = std::vector<AlVal>{
    al_sym("rt-air-ctx"),
    elf_bytes,
    tbl3,
    al_at_c<2>(parts),
    al_at_c<3>(parts),
    al_at_c<4>(parts),
    al_at_c<5>(parts),
    bclo_refs_f,
    nullptr,
    rtdata,
    udata,
    bsssize,
    raw_items,
    core_roots,
    err_roots,
    nullptr,
    al_nth(int64_t{2}, sstf),
    user_irs,
    init_args,
  };
  const auto smir = xa_m4b_fmt_user_mir_irs(
    user_irs,
    lfuncs,
    fn_lbl_map,
    jtbl_m,
    xa_cmod_xcmdata(modf),
    al_cons("(\n", nullptr)
  );
  const auto dump = xa_cat5(
    xa_cat5(
      "(",
      xa_be_x64_mir_dump_root(),
      (al_truthy(o2) ? " \"air-m4b-o2\"" : " \"air-m4b\""),
      "\n",
      xa_air_print_mod(hmod)
    ),
    "\n",
    xa_air_print_mod(lmod),
    "\n",
    xa_cat3(smir, xa_be_x64_mir_dump_rt_air(ctx), ")\n")
  );
  (void)(al_write_file(dump_path, dump));
  return "OK";
}

/// Match `(l.and (l.shl x 3) (i 8*m))` with `0 <= 8*m <= 0x7ffffff8` and `x : i64`, returning `(list 'and-shl3 x m)` or nil.
[[nodiscard]] AlVal xa_air_opt_l_match_and_shl3(auto a0, auto a1, auto ca, auto cb, auto def_m, auto valtbl) {
  const auto vop = [&]() -> AlVal {
    if ((!al_is_null(cb)) && al_eq(xa_air_v_op_tag(a0), al_sym("var"))) {
      return a0;
    } else if ((!al_is_null(ca)) && al_eq(xa_air_v_op_tag(a1), al_sym("var"))) {
      return a1;
    } else {
      return nullptr;
    }
  }();
  const auto kv = [&]() -> AlVal {
    if ((!al_is_null(cb)) && al_eq(xa_air_v_op_tag(a0), al_sym("var"))) {
      return al_tail(cb);
    } else if ((!al_is_null(ca)) && al_eq(xa_air_v_op_tag(a1), al_sym("var"))) {
      return al_tail(ca);
    } else {
      return nullptr;
    }
  }();
  const auto d = al_if(al_is_null(vop), [&]() { return nullptr; }, [&]() { return al_get(def_m, xa_air_v_op_arg1(vop)); });
  if (al_is_pair(d) &&
    al_eq(al_head(d), al_sym("shl")) &&
    (al_nth(int64_t{2}, d) == int64_t{3}) &&
    al_is_int(kv) &&
    (!al_is_f64(kv)) &&
    (kv >= int64_t{0}) &&
    (kv <= int64_t{2147483640}) &&
    (al_mod(kv, int64_t{8}) == int64_t{0}) &&
    al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{1}, d), valtbl)), "i64")) {
    return al_list(al_sym("and-shl3"), al_nth(int64_t{1}, d), al_shr(kv, int64_t{3}));
  } else {
    return nullptr;
  }
}

/// Match `(l.eq/l.ne v 0)` where `v` was defined by `(l.and (l.shl x 3) (i 8*m))`, returning `(list x m)` or nil.
[[nodiscard]] AlVal xa_air_opt_l_match_cmp_and_shl3(auto opstr, auto a0, auto a1, auto ca, auto cb, auto def_m) {
  if (al_equal(opstr, "l.eq") || al_equal(opstr, "l.ne")) {
    const auto vop = [&]() -> AlVal {
      if ((!al_is_null(cb)) &&
        (al_tail(cb) == int64_t{0}) &&
        al_eq(xa_air_v_op_tag(a0), al_sym("var"))) {
        return a0;
      } else if ((!al_is_null(ca)) &&
        (al_tail(ca) == int64_t{0}) &&
        al_eq(xa_air_v_op_tag(a1), al_sym("var"))) {
        return a1;
      } else {
        return nullptr;
      }
    }();
    const auto d = al_if(al_is_null(vop), [&]() { return nullptr; }, [&]() { return al_get(def_m, xa_air_v_op_arg1(vop)); });
    if (al_is_pair(d) && al_eq(al_head(d), al_sym("and-shl3"))) {
      return al_list(al_nth(int64_t{1}, d), al_nth(int64_t{2}, d));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Resolves an AIR-L i64 operand to a known integer constant from `'imm-i`, intra-block `ci64-m`, or a cross-block
/// SSA `(l.add (imm-i k) (imm-i 0))` constant definition (valid everywhere in SSA scope).
[[nodiscard]] AlVal xa_air_opt_l_op_const_i64_x(auto opnd, auto ci64_m, auto valtbl, auto blocks) {
  const auto c0 = xa_air_opt_l_op_const_i64(opnd, ci64_m);
  if (!al_is_null(c0)) {
    return c0;
  } else if (al_eq(xa_air_v_op_tag(opnd), al_sym("var")) &&
    (!al_is_null(valtbl)) &&
    (!al_is_null(blocks))) {
    const auto site = xa_air_opt_licm_site(xa_air_v_op_arg1(opnd), valtbl, blocks);
    const auto dins = al_if(al_is_null(site), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, site); });
    if ((!al_is_null(dins)) && al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(dins)), "l.add")) {
      const auto da = xa_air_inst_args(dins);
      if (al_is_pair(da) &&
        al_is_pair(al_tail(da)) &&
        al_is_null(al_tail(al_tail(da))) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, da)), al_sym("imm-i")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, da)), al_sym("imm-i")) &&
        (xa_air_v_op_arg1(al_nth(int64_t{1}, da)) == int64_t{0})) {
        return al_cons(true, xa_air_v_op_arg1(al_nth(int64_t{0}, da)));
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

/// Folds trivial zero-operand `l.{add,sub,mul}.ovf` identities (never overflows) and propagates `tag0`.
[[nodiscard]] AlVal xa_air_opt_l_sr_overflow(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, auto tag0_m, auto ci64_m, auto cb1_m, auto not_b1_m, auto def_m, auto subst, auto ext1, auto tmp_id, auto acc, auto chg, auto acc_keep, auto nchg_keep, auto opstr, auto args, auto d0, auto dsts, auto ins, auto fit61_m, auto alloc_m, auto fstore1) {
  const auto a0 = al_nth(int64_t{0}, args);
  const auto a1 = al_nth(int64_t{1}, args);
  const auto ca = xa_air_opt_l_op_const_i64_x(a0, ci64_m, valtbl, blocks);
  const auto cb = xa_air_opt_l_op_const_i64_x(a1, ci64_m, valtbl, blocks);
  const auto d1 = al_if((al_is_pair(dsts) && al_is_pair(al_tail(dsts))), [&]() { return xa_air_v_dst_name(al_nth(int64_t{1}, dsts)); }, [&]() { return nullptr; });
  const auto is_mul0 = ((!al_is_null(d1)) &&
    al_equal(opstr, "l.mul.ovf") &&
    (((!al_is_null(ca)) && (al_tail(ca) == int64_t{0})) ||
      ((!al_is_null(cb)) && (al_tail(cb) == int64_t{0}))));
  const auto add0_op = [&]() -> AlVal {
    if (al_is_null(d1)) {
      return nullptr;
    } else if (al_equal(opstr, "l.add.ovf") && (!al_is_null(ca)) && (al_tail(ca) == int64_t{0})) {
      return a1;
    } else if ((al_equal(opstr, "l.add.ovf") || al_equal(opstr, "l.sub.ovf")) &&
      (!al_is_null(cb)) &&
      (al_tail(cb) == int64_t{0})) {
      return a0;
    } else {
      return nullptr;
    }
  }();
  if (al_truthy(is_mul0)) {
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      al_put(tag0_m, d0, true),
      al_put(ci64_m, d0, int64_t{0}),
      al_put(cb1_m, d1, al_sym("false")),
      not_b1_m,
      def_m,
      al_put(subst, d0, al_list(al_sym("imm-i"), int64_t{0})),
      al_list(al_put(fit61_m, d0, true), alloc_m, fstore1),
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true),
      true
    );
  } else if (!al_is_null(add0_op)) {
    const auto cr = xa_air_opt_l_copy_to_op(
      d0,
      add0_op,
      "i64",
      valtbl,
      tag0_m,
      ci64_m,
      def_m,
      fit61_m,
      subst
    );
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      al_nth(int64_t{1}, cr),
      al_nth(int64_t{2}, cr),
      al_put(cb1_m, d1, al_sym("false")),
      not_b1_m,
      al_nth(int64_t{3}, cr),
      al_nth(int64_t{0}, cr),
      al_list(al_nth(int64_t{4}, cr), alloc_m, fstore1),
      tmp_id,
      xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, true),
      true
    );
  } else {
    const auto t0_a = xa_air_opt_l_op_tag0_p(a0, tag0_m);
    const auto t0_b = xa_air_opt_l_op_tag0_p(a1, tag0_m);
    const auto is_t0 = al_if(al_equal(opstr, "l.mul.ovf"), [&]() { return al_or(t0_a, [&]() -> AlVal { return t0_b; }); }, [&]() { return al_and(t0_a, [&]() -> AlVal { return t0_b; }); });
    const auto ntag0 = al_if(al_truthy(is_t0), [&]() { return al_put(tag0_m, d0, true); }, [&]() { return tag0_m; });
    return xa_air_opt_l_sr_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      blocks,
      ntag0,
      ci64_m,
      cb1_m,
      not_b1_m,
      def_m,
      subst,
      ext1,
      tmp_id,
      acc_keep,
      nchg_keep
    );
  }
}

/// True when operand `opnd` is an immediate or a variable defined in a different block than `dst-nm` (LICM candidate).
[[nodiscard]] AlVal xa_air_opt_l_diff_blk_p(auto opnd, auto dst_nm, auto valtbl) {
  const auto tg = xa_air_v_op_tag(opnd);
  if (al_eq(tg, al_sym("imm-i"))) {
    return true;
  } else if (!(al_eq(tg, al_sym("var")))) {
    return nullptr;
  } else {
    const auto de = al_if(al_is_null(valtbl), [&]() { return nullptr; }, [&]() { return al_get(valtbl, dst_nm); });
    const auto oe = al_if(al_is_null(valtbl), [&]() { return nullptr; }, [&]() { return al_get(valtbl, xa_air_v_op_arg1(opnd)); });
    return (al_is_pair(de) &&
      al_is_pair(oe) &&
      al_is_int(al_nth(int64_t{3}, de)) &&
      al_is_int(al_nth(int64_t{3}, oe)) &&
      (!(al_nth(int64_t{3}, de) == al_nth(int64_t{3}, oe))));
  }
}

/// True when `opnd` is an `l.sar(l.select)` arm eligible for shift distribution (immediate, outer-block var, or
/// `(l.val.bits x)` where `x` lives in an outer block, so CSE + LICM hoist the distributed shifts out of loops).
[[nodiscard]] AlVal xa_air_opt_l_sar_sel_arm_p(auto opnd, auto dst_nm, auto def_m, auto valtbl) {
  if (al_truthy(xa_air_opt_l_diff_blk_p(opnd, dst_nm, valtbl))) {
    return true;
  } else if (al_eq(xa_air_v_op_tag(opnd), al_sym("var"))) {
    const auto d = al_get(def_m, xa_air_v_op_arg1(opnd));
    return al_and(
      al_is_pair(d),
      [&]() -> AlVal {
        return al_and(
          al_eq(al_head(d), al_sym("val-bits")),
          [&]() -> AlVal {
            return xa_air_opt_l_diff_blk_p(al_nth(int64_t{1}, d), dst_nm, valtbl);
          }
        );
      }
    );
  } else {
    return nullptr;
  }
}

/// Extracts the unwrapped tag0 `i64` operand `w` when `opnd` is a var defined by `(l.fix.word w)` with `w` tag0, else nil.
[[nodiscard]] AlVal xa_air_opt_l_fixword_tag0(auto opnd, auto def_m, auto tag0_m) {
  if (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")))) {
    return nullptr;
  } else {
    const auto d = al_get(def_m, xa_air_v_op_arg1(opnd));
    if (al_is_pair(d) &&
      al_eq(al_head(d), al_sym("fix-word")) &&
      al_truthy(xa_air_opt_l_op_tag0_p(al_nth(int64_t{1}, d), tag0_m))) {
      return al_nth(int64_t{1}, d);
    } else {
      return nullptr;
    }
  }
}

/// Extracts exact singleton integer `(range k k)` from a fact list when `k` fits a 61-bit fixnum, else nil.
[[nodiscard]] AlVal xa_air_opt_l_range_singleton(auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "range") &&
    al_is_pair(al_tail(al_head(fs))) &&
    al_is_pair(al_tail(al_tail(al_head(fs)))) &&
    al_truthy([&]() -> AlVal {
      const auto lo = al_nth(int64_t{1}, al_head(fs));
      const auto hi = al_nth(int64_t{2}, al_head(fs));
      return al_and(
        al_is_int(lo),
        [&]() -> AlVal {
          return al_and(
            (!al_is_f64(lo)),
            [&]() -> AlVal {
              return al_and(
                al_is_int(hi),
                [&]() -> AlVal {
                  return al_and(
                    (!al_is_f64(hi)),
                    [&]() -> AlVal {
                      return al_and((lo == hi), [&]() -> AlVal { return xa_air_l_fixnum_fits(lo); });
                    }
                  );
                }
              );
            }
          );
        }
      );
    }())) {
    return al_nth(int64_t{1}, al_head(fs));
  } else {
    return xa_air_opt_l_range_singleton(al_tail(fs));
  }
}

/// Extracts fixnum constant `k` when `opnd` is a `var` defined (possibly cross-block) by `(h.const (imm-i k))`, else nil.
[[nodiscard]] AlVal xa_air_opt_l_hconst_fix(auto opnd, auto valtbl, auto blocks) {
  if (!(al_eq(xa_air_v_op_tag(opnd), al_sym("var")) &&
    (!al_is_null(valtbl)) &&
    (!al_is_null(blocks)))) {
    return nullptr;
  } else {
    const auto site = xa_air_opt_licm_site(xa_air_v_op_arg1(opnd), valtbl, blocks);
    const auto dins = al_if(al_is_null(site), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, site); });
    if ((!al_is_null(dins)) && al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(dins)), "h.const")) {
      const auto da = xa_air_inst_args(dins);
      if (al_is_pair(da) &&
        al_eq(xa_air_v_op_tag(al_head(da)), al_sym("imm-i")) &&
        al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_head(da))))) {
        return xa_air_v_op_arg1(al_head(da));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Entry IV value B0 at the dispatch block: constant preheader fixnum word when known, else raw bits of entry operand.
[[nodiscard]] AlVal xa_air_opt_loop_b0_lp(auto lp, auto iv, auto dk, auto ms, auto fx) {
  const auto a0 = al_get(al_at_c<2>(dk), al_at_c<1>(iv));
  if (al_truthy(al_at_c<2>(iv))) {
    const auto kw = xa_air_opt_loop_pre_b0_imm(lp, iv, fx);
    if (al_is_null(kw)) {
      return xa_air_opt_loop_emit(ms, "lv_b0", "i64", "l.val.bits", al_list(a0), fx);
    } else {
      return al_cons(al_list(al_sym("imm-i"), kw), ms);
    }
  } else {
    return al_cons(a0, ms);
  }
}

/// Return the 0-based index of parameter named `pnm` in `ps`, or -1 if absent.
// local
[[nodiscard]] AlVal xa_air_opt_loop_b0_pidx(auto ps, auto pnm, int64_t idx) {
  if (al_is_null(ps)) {
    return int64_t{-1};
  } else if (al_equal(xa_air_v_param_name(al_head(ps)), pnm)) {
    return idx;
  } else {
    return xa_air_opt_loop_b0_pidx(al_tail(ps), pnm, al_fx_add(idx, int64_t{1}));
  }
}

/// Resolve constant tagged fixnum word `(* k 8)` from the loop preheader's edge argument for a tagged IV, else nil.
[[nodiscard]] AlVal xa_air_opt_loop_pre_b0_imm(auto lp, auto iv, auto fx) {
  const auto hblk = al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp));
  const auto pidx = xa_air_opt_loop_b0_pidx(xa_air_blk_params(hblk), al_at_c<1>(iv), int64_t{0});
  const auto pblk = al_vec_ref(al_at_c<0>(fx), al_at_c<4>(lp));
  const auto term = xa_air_blk_term(pblk);
  const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  const auto hnm = al_at_c<5>(lp);
  const auto eop = al_if((pidx < int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_find_edge_arg(targs, hnm, pidx); });
  if (al_is_null(eop)) {
    return nullptr;
  } else {
    const auto kv0 = xa_air_opt_l_hconst_fix(eop, al_at_c<2>(fx), al_at_c<0>(fx));
    const auto kv = [&]() -> AlVal {
      if (!al_is_null(kv0)) {
        return kv0;
      } else if (al_eq(xa_air_v_op_tag(eop), al_sym("var")) &&
        al_truthy(xa_air_opt_l_val_has_fix_p(eop, al_at_c<2>(fx), al_at_c<0>(fx)))) {
        return xa_air_opt_l_range_singleton(xa_air_v_val_facts(xa_air_v_op_arg1(eop), al_at_c<2>(fx)));
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(kv)) {
      return nullptr;
    } else {
      return (kv * int64_t{8});
    }
  }
}

/// Find the `idx`-th argument on the first `blk-ref` in `ops` targeting `hnm`, else nil.
// local
[[nodiscard]] AlVal xa_air_opt_loop_find_edge_arg(auto ops, auto hnm, int64_t idx) {
  if (al_is_null(ops)) {
    return nullptr;
  } else if (al_is_pair(al_head(ops)) &&
    al_eq(al_head(al_head(ops)), al_sym("blk-ref")) &&
    al_equal(al_nth(int64_t{1}, al_head(ops)), hnm)) {
    const auto ea = al_nth(int64_t{2}, al_head(ops));
    if (idx < xa_list_len(ea)) {
      return al_nth(idx, ea);
    } else {
      return nullptr;
    }
  } else if (al_is_pair(al_head(ops)) && al_eq(al_head(al_head(ops)), al_sym("sw-arm"))) {
    return xa_air_opt_loop_find_edge_arg(
      al_cons(al_nth(int64_t{2}, al_head(ops)), al_tail(ops)),
      hnm,
      idx
    );
  } else {
    return xa_air_opt_loop_find_edge_arg(al_tail(ops), hnm, idx);
  }
}

/// True when AIR-L instruction `ins` is strictly read-only and no-alloc/no-GC/no-call (eligible for PTW pure leaf).
// local
[[nodiscard]] AlVal xa_air_ptw_leaf_inst_ok_p(auto ins) {
  const auto op = xa_air_pwf_op(ins);
  if (al_equal(op, "l.store") || al_equal(op, "l.storex")) {
    return nullptr;
  } else if (al_truthy(xa_air_pwf_safe_inst_p(ins)) || al_truthy(xa_air_ptw_ovf_alu_p(op))) {
    return true;
  } else if (al_equal(op, "call.rt")) {
    const auto rtn = xa_air_v_callee_name(xa_air_inst_args(ins));
    return al_or(xa_air_ptw_trap_rt_p(rtn), [&]() -> AlVal { return xa_air_ptw_ro_rt_p(rtn); });
  } else {
    return nullptr;
  }
}

/// Scan AIR-L instructions `i..n-1` verifying every instruction satisfies `xa-air-ptw-leaf-inst-ok-p`.
// local
[[nodiscard]] AlVal xa_air_ptw_leaf_insts_ok_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (!(al_truthy(xa_air_ptw_leaf_inst_ok_p(xa_air_v_inst_at(insts, i))))) {
    return nullptr;
  } else {
    return xa_air_ptw_leaf_insts_ok_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// Scan AIR-L blocks `b..nb-1` verifying zero handlers, zero calls/tailcalls, and strictly read-only leaf instructions.
// local
[[nodiscard]] AlVal xa_air_ptw_leaf_blks_ok_p(auto blocks, auto b, auto nb) {
  if (b >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
    if ((!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) &&
      (al_equal(top, "jump") ||
        al_equal(top, "br") ||
        al_equal(top, "switch") ||
        al_equal(top, "ret") ||
        al_equal(top, "trap") ||
        al_equal(top, "unreachable")) &&
      al_truthy(xa_air_ptw_leaf_insts_ok_p(insts, int64_t{0}, xa_air_v_ninsts(insts)))) {
      return xa_air_ptw_leaf_blks_ok_p(blocks, al_fx_add(b, int64_t{1}), nb);
    } else {
      return nullptr;
    }
  }
}

/// Collect finalized AIR-L pure read-only `nogc` leaf functions that PTW candidates may call without losing writability.
[[nodiscard]] AlVal xa_air_ptw_collect_leafs(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    const auto at = xa_air_fn_attrs(fn);
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = (al_is_vec(blks) ? al_len(blks) : int64_t{0});
    const auto ok = al_and(
      (nb >= int64_t{1}),
      [&]() -> AlVal {
        return al_and(
          (!(al_truthy(xa_air_v_has_attr_p(at, "entry")))),
          [&]() -> AlVal {
            return al_and(
              (!(al_truthy(xa_air_v_has_attr_p(at, "acr-preempt")))),
              [&]() -> AlVal {
                return al_and(
                  (!(al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))),
                  [&]() -> AlVal {
                    return al_and(
                      (!(al_truthy(xa_air_v_has_attr_p(at, "wproof-calls")))),
                      [&]() -> AlVal {
                        return al_and(
                          (!(al_truthy(xa_air_v_has_attr_p(at, "prof-id")))),
                          [&]() -> AlVal {
                            return al_and(
                              (!(al_truthy(xa_air_v_has_attr_p(at, "prof-fid")))),
                              [&]() -> AlVal {
                                return al_and(
                                  (!(al_truthy(xa_air_v_has_attr_p(at, "trace")))),
                                  [&]() -> AlVal {
                                    return xa_air_ptw_leaf_blks_ok_p(blks, int64_t{0}, nb);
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
    return xa_air_ptw_collect_leafs(
      al_tail(fns),
      al_if(al_truthy(ok), [&]() { return al_put(acc, nm, true); }, [&]() { return acc; })
    );
  }
}

/// Record constant-fixnum or `'vary` call arguments for non-self calls in AIR-H instructions `i..n-1`.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_ca_args(auto cn, auto args, auto idx, auto cfix, auto cam) {
  if (al_is_null(args)) {
    return cam;
  } else {
    const auto a = al_head(args);
    const auto tg = xa_air_v_op_tag(a);
    const auto kv = [&]() -> AlVal {
      if (al_eq(tg, al_sym("imm-i")) && al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(a)))) {
        return al_cons(true, xa_air_v_op_arg1(a));
      } else if (al_eq(tg, al_sym("var"))) {
        return al_get(cfix, xa_air_v_op_arg1(a));
      } else {
        return nullptr;
      }
    }();
    const auto key = al_cat(cn, al_cat("#", al_str(idx)));
    const auto prev = al_get(cam, key);
    const auto nv = [&]() -> AlVal {
      if (al_eq(prev, al_sym("vary"))) {
        return al_sym("vary");
      } else if (al_is_null(kv)) {
        return al_sym("vary");
      } else if (al_is_null(prev)) {
        return kv;
      } else if (al_is_pair(prev) && (al_tail(prev) == al_tail(kv))) {
        return prev;
      } else {
        return al_sym("vary");
      }
    }();
    return xa_air_pwf_ptw_ca_args(
      cn,
      al_tail(args),
      al_fx_add(idx, int64_t{1}),
      cfix,
      al_put(cam, key, nv)
    );
  }
}

/// Mark any `imm-sym` appearing in operand list `ops` (including nested `blk-ref` / `sw-arm` operands) as escaped.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_esc_ops(auto ops, auto esc) {
  if (al_is_null(ops)) {
    return esc;
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("imm-sym"))) {
      return xa_air_pwf_ptw_esc_ops(al_tail(ops), al_put(esc, al_str(xa_air_v_op_arg1(a)), true));
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_pwf_ptw_esc_ops(xa_append_fast(al_nth(int64_t{2}, a), al_tail(ops)), esc);
    } else if (al_is_pair(a) && al_eq(al_head(a), al_sym("sw-arm"))) {
      return xa_air_pwf_ptw_esc_ops(al_cons(al_nth(int64_t{2}, a), al_tail(ops)), esc);
    } else {
      return xa_air_pwf_ptw_esc_ops(al_tail(ops), esc);
    }
  }
}

/// Scan AIR-H instructions `i..n-1` of `caller`, tracking same-block `h.const` fixnums, escaping sym refs, and call args.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_ca_insts(auto insts, auto i, auto n, auto caller, auto cfix, auto esc, auto cam) {
  if (i >= n) {
    return al_list(cfix, esc, cam);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_pwf_op(ins);
    const auto args = xa_air_inst_args(ins);
    const auto dst = xa_air_pwf_dst(ins);
    if (al_equal(op, "h.const") &&
      (!al_is_null(dst)) &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-i")) &&
      al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_head(args))))) {
      return xa_air_pwf_ptw_ca_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        caller,
        al_put(cfix, dst, al_cons(true, xa_air_v_op_arg1(al_head(args)))),
        esc,
        cam
      );
    } else if (al_equal(op, "h.clo.new")) {
      return xa_air_pwf_ptw_ca_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        caller,
        cfix,
        xa_air_pwf_ptw_esc_ops(args, esc),
        cam
      );
    } else if (al_truthy(xa_air_v_call_op_p(op))) {
      const auto cn = xa_air_v_callee_name(args);
      if (al_is_str(cn)) {
        const auto e1 = xa_air_pwf_ptw_esc_ops(
          al_tail(args),
          al_if(al_equal(cn, caller), [&]() { return al_put(esc, cn, true); }, [&]() { return esc; })
        );
        const auto c1 = xa_air_pwf_ptw_ca_args(cn, al_tail(args), int64_t{0}, cfix, cam);
        return xa_air_pwf_ptw_ca_insts(insts, al_fx_add(i, int64_t{1}), n, caller, cfix, e1, c1);
      } else {
        return xa_air_pwf_ptw_ca_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          caller,
          cfix,
          xa_air_pwf_ptw_esc_ops(args, esc),
          cam
        );
      }
    } else {
      return xa_air_pwf_ptw_ca_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        caller,
        cfix,
        xa_air_pwf_ptw_esc_ops(args, esc),
        cam
      );
    }
  }
}

/// Scan AIR-H blocks `b..nb-1` of `caller` for escaping refs and constant-fixnum call arguments (ignoring self-tailcalls).
/// Threads SSA `cfix` across blocks so constant fixnums defined in dominating blocks resolve at downstream call sites.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_ca_blks(auto blks, auto b, auto nb, auto caller, auto cfix, auto esc, auto cam) {
  if (b >= nb) {
    return al_cons(esc, cam);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto ins = xa_air_blk_insts(blk);
    const auto r = xa_air_pwf_ptw_ca_insts(ins, int64_t{0}, xa_air_v_ninsts(ins), caller, cfix, esc, cam);
    const auto term = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    const auto is_tc = (al_equal(top, "tailcall") && al_is_pair(targs));
    const auto cn = al_if(al_truthy(is_tc), [&]() { return xa_air_v_callee_name(targs); }, [&]() { return nullptr; });
    const auto esc1 = xa_air_pwf_ptw_esc_ops(
      al_if((al_truthy(is_tc) && al_is_str(cn)), [&]() { return al_tail(targs); }, [&]() { return targs; }),
      al_nth(int64_t{1}, r)
    );
    const auto cam1 = [&]() -> AlVal {
      if (al_is_str(cn) && (!(al_equal(cn, caller)))) {
        return xa_air_pwf_ptw_ca_args(
          cn,
          al_tail(targs),
          int64_t{0},
          al_nth(int64_t{0}, r),
          al_nth(int64_t{2}, r)
        );
      } else {
        return al_nth(int64_t{2}, r);
      }
    }();
    return xa_air_pwf_ptw_ca_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      caller,
      al_nth(int64_t{0}, r),
      esc1,
      cam1
    );
  }
}

/// Pre-collect all `(h.const (imm-i k))` fixnum constants across all blocks of a function (SSA names are fn-unique).
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_cfix_insts(auto insts, auto i, auto n, auto cfix) {
  if (i >= n) {
    return cfix;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto dst = xa_air_pwf_dst(ins);
    const auto args = xa_air_inst_args(ins);
    return xa_air_pwf_ptw_cfix_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      [&]() -> AlVal {
        if (al_equal(xa_air_pwf_op(ins), "h.const") &&
          (!al_is_null(dst)) &&
          al_is_pair(args) &&
          al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-i")) &&
          al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_head(args))))) {
          return al_put(cfix, dst, al_cons(true, xa_air_v_op_arg1(al_head(args))));
        } else {
          return cfix;
        }
      }()
    );
  }
}

/// Collect all `h.const` fixnum definitions across `blks[b..nb)`.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_cfix_blks(auto blks, auto b, auto nb, auto cfix) {
  if (b >= nb) {
    return cfix;
  } else {
    const auto ins = xa_air_blk_insts(al_vec_ref(blks, b));
    return xa_air_pwf_ptw_cfix_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_pwf_ptw_cfix_insts(ins, int64_t{0}, xa_air_v_ninsts(ins), cfix)
    );
  }
}

/// Scan all module `hfuncs` building `(esc-map . const-arg-map)` for sound whole-module PTW entry `(range k k)` facts.
/// Skips the redundant `cfix` pre-pass on single-block functions where forward SSA order already defines every `h.const` first.
[[nodiscard]] AlVal xa_air_pwf_ptw_scan_cargs(auto fns, auto esc, auto cam) {
  if (al_is_null(fns)) {
    return al_cons(esc, cam);
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    const auto at = xa_air_fn_attrs(fn);
    const auto bs = xa_air_fn_blocks(fn);
    const auto nb = (al_is_vec(bs) ? al_len(bs) : int64_t{0});
    const auto e0 = [&]() -> AlVal {
      if ((!(al_truthy(xa_air_v_has_attr_p(at, "mod-local")))) ||
        al_truthy(xa_air_v_has_attr_p(at, "entry")) ||
        al_truthy(xa_air_v_has_attr_p(at, "ffi-export"))) {
        return al_put(esc, nm, true);
      } else {
        return esc;
      }
    }();
    const auto cf0 = al_if((nb <= int64_t{1}), [&]() { return AlMap{}; }, [&]() { return xa_air_pwf_ptw_cfix_blks(bs, int64_t{0}, nb, AlMap{}); });
    const auto r = xa_air_pwf_ptw_ca_blks(bs, int64_t{0}, nb, nm, cf0, e0, cam);
    return xa_air_pwf_ptw_scan_cargs(al_tail(fns), al_head(r), al_tail(r));
  }
}

/// True when no instruction or terminator in `blks` calls or tailcalls `nm` (self-tailcalls are loop jumps in AIR-L).
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_no_self_call_p(auto blks, auto b, auto nb, auto nm) {
  if (b >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto ins = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
    if (al_truthy(xa_air_pwf_ptw_insts_call_p(ins, int64_t{0}, xa_air_v_ninsts(ins), nm)) ||
      (al_equal(top, "tailcall") && al_equal(xa_air_v_callee_name(targs), nm))) {
      return nullptr;
    } else {
      return xa_air_pwf_ptw_no_self_call_p(blks, al_fx_add(b, int64_t{1}), nb, nm);
    }
  }
}

/// True when any block in `blks` jumps to `b0n` (i.e., block 0 is a loop header needing a pre-entry block).
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_b0_reentered_p(auto blks, auto b, auto nb, auto b0n) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto term = xa_air_blk_term(al_vec_ref(blks, b));
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    if (al_truthy(xa_air_pwf_ptw_ops_hit_blk_p(targs, b0n))) {
      return true;
    } else {
      return xa_air_pwf_ptw_b0_reentered_p(blks, al_fx_add(b, int64_t{1}), nb, b0n);
    }
  }
}

/// Build pre-entry params `ptwc_0..`, materialized `(h.const (i k))` insts for constant-fixnum entry args, and jump args.
/// Returns `(list params insts vars changed)` so `ptwc_pre0` is non-empty and passes literal `h.const` into block 0.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_cpre_build(auto ps, auto idx, auto orig, auto cam, auto pacc, auto iacc, auto vacc, auto chg) {
  if (al_is_null(ps)) {
    return al_list(al_reverse(pacc), al_reverse(iacc), al_reverse(vacc), chg);
  } else {
    const auto p = al_head(ps);
    const auto pt = xa_air_v_param_type(p);
    const auto pf = xa_air_v_param_facts(p);
    const auto nn = al_cat("ptwc_", al_str(idx));
    const auto hit = al_if(al_equal(al_str(pt), "val"), [&]() { return al_get(cam, al_cat(orig, al_cat("#", al_str(idx)))); }, [&]() { return nullptr; });
    if (al_is_pair(hit) && al_eq(al_head(hit), true)) {
      const auto k = al_tail(hit);
      const auto cn = al_cat("ptwc_k", al_str(idx));
      const auto f1 = al_cons(al_list("range", k, k), xa_air_opt_facts_add(pf, "fix"));
      const auto ins = xa_air_mk_inst(
        al_list(al_list(cn, "val")),
        "h.const",
        al_list(al_list(al_sym("imm-i"), k)),
        f1,
        nullptr,
        nullptr
      );
      return xa_air_pwf_ptw_cpre_build(
        al_tail(ps),
        al_fx_add(idx, int64_t{1}),
        orig,
        cam,
        al_cons(al_list(nn, pt, f1), pacc),
        al_cons(ins, iacc),
        al_cons(al_list(al_sym("var"), cn), vacc),
        true
      );
    } else {
      return xa_air_pwf_ptw_cpre_build(
        al_tail(ps),
        al_fx_add(idx, int64_t{1}),
        orig,
        cam,
        al_cons(al_list(nn, pt, pf), pacc),
        iacc,
        al_cons(al_list(al_sym("var"), nn), vacc),
        chg
      );
    }
  }
}

/// Shift block IDs in `blks[i..nb)` by +1 onto `acc` (used when prepending a pre-entry block at index 0).
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_shift1(auto blks, auto i, auto nb, auto acc) {
  if (i >= nb) {
    return al_reverse(acc);
  } else {
    const auto b = al_vec_ref(blks, i);
    return xa_air_pwf_ptw_shift1(
      blks,
      al_fx_add(i, int64_t{1}),
      nb,
      al_cons(xa_air_mk_blk(
        al_fx_add(i, int64_t{1}),
        xa_air_blk_name(b),
        xa_air_blk_params(b),
        xa_air_blk_insts(b),
        xa_air_blk_term(b),
        xa_air_blk_attrs(b)
      ), acc)
    );
  }
}

/// True when any key in `ks` starts with `"ptwc_"`.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_has_ptwc_p(auto ks) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if ((al_len(al_head(ks)) >= int64_t{5}) && al_string_eq_at(al_head(ks), int64_t{0}, "ptwc_")) {
    return true;
  } else {
    return xa_air_pwf_ptw_has_ptwc_p(al_tail(ks));
  }
}

/// True when any instruction in `insts[i..n)` directly calls `nm`.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_insts_call_p(auto insts, auto i, auto n, auto nm) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = xa_air_v_inst_at(insts, i);
    return (al_equal(xa_air_pwf_op(ins), "call") &&
      al_equal(xa_air_v_callee_name(xa_air_inst_args(ins)), nm));
  }())) {
    return true;
  } else {
    return xa_air_pwf_ptw_insts_call_p(insts, al_fx_add(i, int64_t{1}), n, nm);
  }
}

/// True when any `blk-ref` in `ops` targets `b0n`.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_ops_hit_blk_p(auto ops, auto b0n) {
  if (al_is_null(ops)) {
    return nullptr;
  } else if (al_is_pair(al_head(ops)) &&
    al_eq(al_head(al_head(ops)), al_sym("blk-ref")) &&
    al_equal(al_nth(int64_t{1}, al_head(ops)), b0n)) {
    return true;
  } else if (al_is_pair(al_head(ops)) && al_eq(al_head(al_head(ops)), al_sym("sw-arm"))) {
    return xa_air_pwf_ptw_ops_hit_blk_p(
      al_cons(al_nth(int64_t{2}, al_head(ops)), al_tail(ops)),
      b0n
    );
  } else {
    return xa_air_pwf_ptw_ops_hit_blk_p(al_tail(ops), b0n);
  }
}

/// Push vector elements `i..n-1` of a static `mod-data` payload onto worklist `wl`.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_esc_push_vec(auto v, int64_t i, int64_t n, auto wl) {
  if (i >= n) {
    return wl;
  } else {
    return xa_air_pwf_ptw_esc_push_vec(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_vec_ref(v, i), wl)
    );
  }
}

/// Tail-recursive worklist scan marking any symbol/string inside a static `mod-data` payload as escaped.
/// Fails closed by returning `'overflow` if `fuel` runs out while `wl` is still non-empty (never returns a partial map).
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_esc_wl(auto wl, auto esc, int64_t fuel) {
  if (al_is_null(wl)) {
    return esc;
  } else if (fuel <= int64_t{0}) {
    return al_sym("overflow");
  } else {
    const auto v = al_head(wl);
    const auto rest = al_tail(wl);
    if (al_is_null(v)) {
      return xa_air_pwf_ptw_esc_wl(rest, esc, al_fx_sub(fuel, int64_t{1}));
    } else if (al_is_sym(v)) {
      const auto s = al_str(v);
      return xa_air_pwf_ptw_esc_wl(
        rest,
        al_put(al_put(esc, s, true), al_string_downcase(s), true),
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (al_is_str(v)) {
      return xa_air_pwf_ptw_esc_wl(rest, al_put(esc, v, true), al_fx_sub(fuel, int64_t{1}));
    } else if (al_is_pair(v)) {
      return xa_air_pwf_ptw_esc_wl(
        al_cons(al_head(v), al_cons(al_tail(v), rest)),
        esc,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (al_is_vec(v)) {
      return xa_air_pwf_ptw_esc_wl(
        xa_air_pwf_ptw_esc_push_vec(v, int64_t{0}, al_len(v), rest),
        esc,
        al_fx_sub(fuel, int64_t{1})
      );
    } else {
      return xa_air_pwf_ptw_esc_wl(rest, esc, al_fx_sub(fuel, int64_t{1}));
    }
  }
}

/// Mark any function symbol potentially referenced by module `data` entries (e.g., closures or raw/quoted tables) as escaped.
/// Returns the populated escape map, or `'overflow` (fail-closed) if any non-scalar payload exceeds the traversal fuel.
[[nodiscard]] AlVal xa_air_pwf_ptw_esc_data(auto items, auto esc) {
  if (al_is_null(items) || al_eq(esc, al_sym("overflow"))) {
    return esc;
  } else {
    const auto it = al_head(items);
    const auto kind = al_nth(int64_t{1}, it);
    const auto pay = al_nth(int64_t{2}, it);
    if (al_equal(kind, "string") ||
      al_equal(kind, "bytes") ||
      al_equal(kind, "bigint") ||
      al_equal(kind, "f64")) {
      return xa_air_pwf_ptw_esc_data(al_tail(items), esc);
    } else {
      return xa_air_pwf_ptw_esc_data(
        al_tail(items),
        xa_air_pwf_ptw_esc_wl(al_list(pay), esc, int64_t{4096})
      );
    }
  }
}

/// Annotate entry params `ps` of AIR-H function `orig` with `"fix"` + `(range k k)` from whole-module `cam`.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_tag_cparams(auto ps, auto idx, auto orig, auto cam, auto acc, auto chg) {
  if (al_is_null(ps)) {
    return al_cons(al_reverse(acc), chg);
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto pt = xa_air_v_param_type(p);
    const auto pf = xa_air_v_param_facts(p);
    const auto hit = al_if(al_equal(al_str(pt), "val"), [&]() { return al_get(cam, al_cat(orig, al_cat("#", al_str(idx)))); }, [&]() { return nullptr; });
    if (al_is_pair(hit) && al_eq(al_head(hit), true)) {
      const auto k = al_tail(hit);
      const auto f1 = xa_air_opt_facts_add(pf, "fix");
      const auto f2 = al_cons(al_list("range", k, k), f1);
      return xa_air_pwf_ptw_tag_cparams(
        al_tail(ps),
        al_fx_add(idx, int64_t{1}),
        orig,
        cam,
        al_cons(al_list(pn, pt, f2), acc),
        true
      );
    } else {
      return xa_air_pwf_ptw_tag_cparams(
        al_tail(ps),
        al_fx_add(idx, int64_t{1}),
        orig,
        cam,
        al_cons(p, acc),
        chg
      );
    }
  }
}

/// Apply sound whole-module constant-fixnum entry facts to non-escaping `mod-local` AIR-H functions in `pfns`
/// BEFORE H-to-L + Loop BCE so `xa-air-opt-loop-b0-lp` folds `lv_b0` to `(imm-i (* k 8))` on the first pass.
/// When block 0 is a loop header, prepends `ptwc_pre0` materializing `(h.const (i k))` so backedges stay un-narrowed.
[[nodiscard]] AlVal xa_air_pwf_ptw_apply_cargs(auto fns, auto esc, auto cam, auto wtbl, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    const auto wp_pin = al_and(
      (!al_is_null(wtbl)),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto we = xa_sb_get_val(nm, wtbl);
          return ((!al_is_null(we)) && al_is_str(al_at_c<1>(we)));
        }();
      }
    );
    const auto blks = al_if((al_has(esc, nm) || al_truthy(wp_pin)), [&]() { return nullptr; }, [&]() { return xa_air_fn_blocks(fn); });
    const auto nb = (al_is_vec(blks) ? al_len(blks) : int64_t{0});
    const auto ok = al_and(
      (nb >= int64_t{1}),
      [&]() -> AlVal {
        return al_and(
          (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "h-final")))),
          [&]() -> AlVal {
            return al_and(
              xa_air_pwf_ptw_no_self_call_p(blks, int64_t{0}, nb, nm),
              [&]() -> AlVal {
                return ((!(al_has(xa_air_fn_blkidx(fn), "ptwc_pre0"))) &&
                  (!al_truthy(xa_air_pwf_ptw_has_ptwc_p(al_map_keys(xa_air_fn_valtbl(fn))))));
              }
            );
          }
        );
      }
    );
    if (!al_truthy(ok)) {
      return xa_air_pwf_ptw_apply_cargs(al_tail(fns), esc, cam, wtbl, al_cons(fn, acc));
    } else {
      const auto b0 = al_at_c<0>(blks);
      const auto b0n = xa_air_blk_name(b0);
      if (!(al_truthy(xa_air_pwf_ptw_b0_reentered_p(blks, int64_t{0}, nb, b0n)))) {
        const auto pr = xa_air_pwf_ptw_tag_cparams(xa_air_blk_params(b0), int64_t{0}, nm, cam, nullptr, nullptr);
        if (!al_truthy(al_tail(pr))) {
          return xa_air_pwf_ptw_apply_cargs(al_tail(fns), esc, cam, wtbl, al_cons(fn, acc));
        } else {
          const auto nb0 = xa_air_mk_blk(
            xa_air_blk_id(b0),
            b0n,
            al_head(pr),
            xa_air_blk_insts(b0),
            xa_air_blk_term(b0),
            xa_air_blk_attrs(b0)
          );
          const auto nblks = al_vec_set(blks, int64_t{0}, nb0);
          const auto fn1 = xa_air_mk_fn(
            nm,
            al_head(pr),
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            nblks,
            AlMap{},
            nullptr,
            AlMap{},
            xa_air_fn_attrs(fn)
          );
          return xa_air_pwf_ptw_apply_cargs(
            al_tail(fns),
            esc,
            cam,
            wtbl,
            al_cons(xa_air_opt_rebuild_fn(fn1, nblks), acc)
          );
        }
      } else {
        const auto cp = xa_air_pwf_ptw_cpre_build(
          xa_air_blk_params(b0),
          int64_t{0},
          nm,
          cam,
          nullptr,
          nullptr,
          nullptr,
          nullptr
        );
        if (!(al_truthy(al_nth(int64_t{3}, cp)))) {
          return xa_air_pwf_ptw_apply_cargs(al_tail(fns), esc, cam, wtbl, al_cons(fn, acc));
        } else {
          const auto pre = xa_air_mk_blk(
            int64_t{0},
            "ptwc_pre0",
            al_nth(int64_t{0}, cp),
            xa_air_list_to_vec(al_nth(int64_t{1}, cp)),
            xa_air_mk_term(
              "jump",
              al_list(al_list(al_sym("blk-ref"), b0n, al_nth(int64_t{2}, cp))),
              nullptr,
              nullptr
            ),
            nullptr
          );
          const auto nblks = xa_air_list_to_vec(al_cons(pre, xa_air_pwf_ptw_shift1(blks, int64_t{0}, nb, nullptr)));
          const auto fn1 = xa_air_mk_fn(
            nm,
            al_nth(int64_t{0}, cp),
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            nblks,
            AlMap{},
            nullptr,
            AlMap{},
            xa_air_fn_attrs(fn)
          );
          return xa_air_pwf_ptw_apply_cargs(
            al_tail(fns),
            esc,
            cam,
            wtbl,
            al_cons(xa_air_opt_rebuild_fn(fn1, nblks), acc)
          );
        }
      }
    }
  }
}

/// Collect direct `call`/`tailcall` targets of AIR-H block instructions into list `acc`.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_h_cs_insts(auto insts, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_pwf_op(ins);
    const auto args = xa_air_inst_args(ins);
    const auto cn = [&]() -> AlVal {
      if (al_equal(op, "call") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
        return al_str(xa_air_v_op_arg1(al_head(args)));
      } else {
        return nullptr;
      }
    }();
    return xa_air_pwf_ptw_h_cs_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_is_null(cn), [&]() { return acc; }, [&]() { return al_cons(cn, acc); })
    );
  }
}

/// Collect direct `call`/`tailcall` targets across all blocks of AIR-H function `fn`.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_h_cs_blks(auto blks, auto b, auto nb, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto ins = xa_air_blk_insts(blk);
    const auto a1 = xa_air_pwf_ptw_h_cs_insts(ins, int64_t{0}, xa_air_v_ninsts(ins), acc);
    const auto term = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    const auto cn = [&]() -> AlVal {
      if (al_equal(top, "tailcall") &&
        al_is_pair(targs) &&
        al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("imm-sym"))) {
        return al_str(xa_air_v_op_arg1(al_head(targs)));
      } else {
        return nullptr;
      }
    }();
    return xa_air_pwf_ptw_h_cs_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_if(al_is_null(cn), [&]() { return a1; }, [&]() { return al_cons(cn, a1); })
    );
  }
}

/// True when AIR-H block instructions have no obvious allocation/mutation ops.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_h_ro_insts_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return true;
  } else {
    const auto op = xa_air_pwf_op(xa_air_v_inst_at(insts, i));
    if (al_equal(op, "h.alloc") ||
      al_equal(op, "l.alloc") ||
      al_equal(op, "l.store") ||
      al_equal(op, "l.storex") ||
      al_equal(op, "l.store.wb") ||
      al_equal(op, "call.ind") ||
      al_equal(op, "call.clo") ||
      al_equal(op, "h.box") ||
      al_equal(op, "h.cons") ||
      al_equal(op, "h.make-vec")) {
      return nullptr;
    } else {
      return xa_air_pwf_ptw_h_ro_insts_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// True when AIR-H function blocks have no handlers or obvious allocation/mutation ops.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_h_ro_blks_p(auto blks, auto b, auto nb) {
  if (b >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto ins = xa_air_blk_insts(blk);
    if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) ||
      (!(al_truthy(xa_air_pwf_ptw_h_ro_insts_p(ins, int64_t{0}, xa_air_v_ninsts(ins)))))) {
      return nullptr;
    } else {
      return xa_air_pwf_ptw_h_ro_blks_p(blks, al_fx_add(b, int64_t{1}), nb);
    }
  }
}

/// Index AIR-H functions by name in map `acc`.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_h_map(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    return xa_air_pwf_ptw_h_map(
      al_tail(fns),
      al_put(acc, xa_air_fn_name(al_head(fns)), al_head(fns))
    );
  }
}

/// Forward BFS adding pure read-only AIR-H callees to `sel` so PTW `ro-fns` sees them.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_fwd_bfs(auto wl, auto fmap, auto sel, auto budget) {
  if (al_is_null(wl) || (budget <= int64_t{0})) {
    return sel;
  } else {
    const auto fn = al_get(fmap, al_head(wl));
    if (al_is_null(fn)) {
      return xa_air_pwf_ptw_fwd_bfs(al_tail(wl), fmap, sel, budget);
    } else {
      const auto blks = xa_air_fn_blocks(fn);
      const auto cs = xa_air_pwf_ptw_h_cs_blks(blks, int64_t{0}, al_len(blks), nullptr);
      return xa_air_pwf_ptw_fwd_push(cs, al_tail(wl), fmap, sel, budget);
    }
  }
}

/// Enqueue unseen read-only candidate callees from `cs` into `sel` and `wl`.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_fwd_push(auto cs, auto wl, auto fmap, auto sel, auto budget) {
  if (al_is_null(cs) || (budget <= int64_t{0})) {
    return xa_air_pwf_ptw_fwd_bfs(wl, fmap, sel, budget);
  } else {
    const auto c = al_head(cs);
    const auto cfn = al_if(al_has(sel, c), [&]() { return nullptr; }, [&]() { return al_get(fmap, c); });
    const auto ok = al_and(
      (!al_is_null(cfn)),
      [&]() -> AlVal {
        return al_and(
          (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(cfn), "acr-preempt")))),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto bs = xa_air_fn_blocks(cfn);
              return al_and(
                al_is_vec(bs),
                [&]() -> AlVal {
                  return al_and(
                    (al_len(bs) > int64_t{0}),
                    [&]() -> AlVal {
                      return xa_air_pwf_ptw_h_ro_blks_p(bs, int64_t{0}, al_len(bs));
                    }
                  );
                }
              );
            }();
          }
        );
      }
    );
    if (al_truthy(ok)) {
      return xa_air_pwf_ptw_fwd_push(
        al_tail(cs),
        al_cons(c, wl),
        fmap,
        al_put(sel, c, true),
        al_fx_sub(budget, int64_t{1})
      );
    } else {
      return xa_air_pwf_ptw_fwd_push(al_tail(cs), wl, fmap, sel, budget);
    }
  }
}

/// Selective module-wide PTW pre-pass for parallel M4b `-O2` builds: pre-screens AIR-H functions in O(insts), tags
/// closed-world constant-fixnum entry args before lowering, lowers only the packed-vector FBIP closure, runs
/// `xa-air-ptw-mod-pass-safe`, promotes `sv-nomv`, and returns `(list hfuncs nil nil)` when zero twins remain.
[[nodiscard]] AlVal xa_air_pwf_ptw_par_prep(auto hfuncs, auto data_kinds, auto mod_data, auto flm0) {
  const auto sc = xa_air_pwf_ptw_scan_all(hfuncs, AlMap{}, AlMap{}, nullptr);
  const auto seeds = al_nth(int64_t{2}, sc);
  if (al_is_null(seeds)) {
    return al_list(hfuncs, nullptr, nullptr);
  } else {
    const auto all_m = al_nth(int64_t{0}, sc);
    const auto sel0 = xa_air_pwf_ptw_bfs(seeds, al_nth(int64_t{1}, sc), all_m, flm0, AlMap{});
    const auto sel = [&]() -> AlVal {
      if (al_len(sel0) == int64_t{0}) {
        return sel0;
      } else {
        return xa_air_pwf_ptw_fwd_bfs(
          al_map_keys(sel0),
          xa_air_pwf_ptw_h_map(hfuncs, AlMap{}),
          sel0,
          int64_t{64}
        );
      }
    }();
    if (al_len(sel) == int64_t{0}) {
      return al_list(hfuncs, nullptr, nullptr);
    } else {
      const auto pt = xa_air_pwf_ptw_part(hfuncs, sel, nullptr, nullptr);
      const auto esc0 = xa_air_pwf_ptw_esc_data(mod_data, AlMap{});
      const auto pfns = [&]() -> AlVal {
        if (al_eq(esc0, al_sym("overflow"))) {
          return al_head(pt);
        } else {
          const auto ca = xa_air_pwf_ptw_scan_cargs(hfuncs, esc0, AlMap{});
          return xa_air_pwf_ptw_apply_cargs(
            al_head(pt),
            al_head(ca),
            al_tail(ca),
            xa_air_wproof_tbl(data_kinds),
            nullptr
          );
        }
      }();
      const auto tg = xa_air_opt_par_tag_all(pfns, int64_t{0}, nullptr, int64_t{0});
      const auto pre = [&]() -> AlVal {
        if ((al_nth(int64_t{1}, tg) < int64_t{16}) || (al_nth(int64_t{2}, tg) < int64_t{200})) {
          return xa_air_opt_hl_fns_loop(pfns, data_kinds, nullptr, nullptr);
        } else {
          const auto n_bks = al_if((al_nth(int64_t{1}, tg) >= int64_t{128}), [&]() { return int64_t{32}; }, [&]() { return xa_air_choose_nchunks(al_nth(int64_t{1}, tg), nullptr); });
          const auto bks = xa_air_opt_par_lpt_buckets(al_nth(int64_t{0}, tg), n_bks);
          const auto ts = xa_air_opt_par_mk_tasks(bks, al_cons(data_kinds, nullptr), nullptr);
          const auto m = xa_air_opt_par_merge_res(al_pmap(xa_air_opt_hl_par_chunk, ts));
          return xa_air_opt_par_strip_idx(al_tail(m), nullptr);
        }
      }();
      const auto mid = xa_air_ptw_mod_pass_safe(pre, mod_data);
      if (al_eq(mid, pre)) {
        return al_list(hfuncs, nullptr, nullptr);
      } else {
        const auto keep = xa_air_pwf_ptw_chained(mid, xa_air_pwf_ptw_twin_set(mid, all_m, AlMap{}), AlMap{});
        if (al_len(keep) == int64_t{0}) {
          return al_list(hfuncs, nullptr, nullptr);
        } else {
          const auto mk = xa_air_pwf_ptw_filter_mark(
            mid,
            all_m,
            keep,
            xa_air_pwf_ptw_fn_map(pre, AlMap{}),
            nullptr,
            nullptr
          );
          const auto lfns1 = xa_air_ipa_svnm_promote_x64(al_head(mk));
          return al_list(al_tail(pt), lfns1, al_tail(mk));
        }
      }
    }
  }
}

/// Collect cloned `l.sar(_, 3)` index names from BCE checks `cks` whose preheader proved `>= 0` and no overflow.
// local
[[nodiscard]] AlVal xa_air_opt_l_cks_set(auto cks, auto vmap, auto fx, auto acc) {
  if (al_is_null(cks)) {
    return acc;
  } else {
    const auto ck = al_head(cks);
    const auto cn = al_nth(int64_t{1}, ck);
    const auto sp = al_nth(int64_t{3}, ck);
    const auto ok = al_and(
      al_eq(al_nth(int64_t{1}, sp), al_sym("x")),
      [&]() -> AlVal {
        return al_and(
          al_nth(int64_t{2}, sp),
          [&]() -> AlVal {
            return al_equal(xa_air_opt_loop_def_op(al_list(al_sym("var"), cn), fx), "l.ult");
          }
        );
      }
    );
    const auto ca = al_if(al_truthy(ok), [&]() { return xa_air_opt_loop_def_args(al_list(al_sym("var"), cn), fx); }, [&]() { return nullptr; });
    const auto mv = al_if((al_is_pair(ca) && al_eq(xa_air_v_op_tag(al_head(ca)), al_sym("var"))), [&]() { return al_get(vmap, xa_air_v_op_arg1(al_head(ca))); }, [&]() { return nullptr; });
    const auto iv = [&]() -> AlVal {
      if (al_is_str(mv)) {
        return mv;
      } else if (al_is_pair(mv) && al_eq(xa_air_v_op_tag(mv), al_sym("var"))) {
        return xa_air_v_op_arg1(mv);
      } else {
        return nullptr;
      }
    }();
    return xa_air_opt_l_cks_set(
      al_tail(cks),
      vmap,
      fx,
      al_if(al_is_str(iv), [&]() { return al_put(acc, iv, true); }, [&]() { return acc; })
    );
  }
}

/// Record constant multiple-of-8 `l.add`/`l.sub` offsets across cloned instructions `insts[i..n)` into `am`.
// local
[[nodiscard]] AlVal xa_air_opt_l_cks_add_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto am) {
  if (i >= n) {
    return am;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto ok = ((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "i64") &&
      al_is_pair(as) &&
      al_is_pair(al_tail(as)) &&
      al_is_null(al_tail(al_tail(as))));
    const auto pair = [&]() -> AlVal {
      if (!al_truthy(ok)) {
        return nullptr;
      } else {
        const auto a0 = al_nth(int64_t{0}, as);
        const auto a1 = al_nth(int64_t{1}, as);
        if (al_equal(op, "l.add") &&
          al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(a1), al_sym("imm-i"))) {
          return al_cons(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1));
        } else if (al_equal(op, "l.add") &&
          al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
          al_eq(xa_air_v_op_tag(a1), al_sym("var"))) {
          return al_cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0));
        } else if (al_equal(op, "l.sub") &&
          al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(a1), al_sym("imm-i"))) {
          const auto k = xa_air_v_op_arg1(a1);
          if (al_is_int(k) && (!al_is_f64(k)) && al_truthy(xa_air_l_fixnum_fits(k))) {
            return al_cons(xa_air_v_op_arg1(a0), (int64_t{0} - k));
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      }
    }();
    return xa_air_opt_l_cks_add_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      [&]() -> AlVal {
        if (al_is_pair(pair) &&
          al_is_int(al_tail(pair)) &&
          (!al_is_f64(al_tail(pair))) &&
          al_truthy(xa_air_l_fixnum_fits(al_tail(pair))) &&
          (al_mod(al_tail(pair), int64_t{8}) == int64_t{0}) &&
          (al_tail(pair) >= int64_t{-32768}) &&
          (al_tail(pair) <= int64_t{32768})) {
          return al_put(am, xa_air_v_dst_name(al_head(ds)), pair);
        } else {
          return am;
        }
      }()
    );
  }
}

/// Build block-name map and cloned `l.add`/`l.sub` offset map across `cblks`.
// local
[[nodiscard]] AlVal xa_air_opt_l_cks_maps(auto cblks, auto bm, auto am) {
  if (al_is_null(cblks)) {
    return al_cons(bm, am);
  } else {
    const auto blk = al_head(cblks);
    const auto ins = xa_air_blk_insts(blk);
    return xa_air_opt_l_cks_maps(
      al_tail(cblks),
      al_put(bm, xa_air_blk_name(blk), blk),
      xa_air_opt_l_cks_add_insts(ins, int64_t{0}, al_len(ins), am)
    );
  }
}

/// Resolve SSA variable `vn` through `am` up to `fuel` hops, returning `(root . k)` with `|8*k| <= 32768`.
// local
[[nodiscard]] AlVal xa_air_opt_l_cks_resolve(auto vn, auto am, int64_t off, int64_t fuel) {
  const auto hit = al_if((fuel > int64_t{0}), [&]() { return al_get(am, vn); }, [&]() { return nullptr; });
  if (al_is_null(hit)) {
    return al_cons(vn, al_div(off, int64_t{8}));
  } else {
    const auto ns = (off + al_tail(hit));
    if ((ns >= int64_t{-32768}) && (ns <= int64_t{32768})) {
      return xa_air_opt_l_cks_resolve(al_head(hit), am, ns, al_fx_sub(fuel, int64_t{1}));
    } else {
      return al_cons(vn, al_div(off, int64_t{8}));
    }
  }
}

/// Collect proven `(k_lo . k_hi)` intervals per `root` across `ck-set` `l.sar(_, 3)` defs in `insts[i..n)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_cks_bnds_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto ck_set, auto am, auto bm) {
  if (i >= n) {
    return bm;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto ok = (al_equal(op, "l.sar") &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "i64") &&
      al_has(ck_set, xa_air_v_dst_name(al_head(ds))) &&
      al_is_pair(as) &&
      al_is_pair(al_tail(as)) &&
      al_is_null(al_tail(al_tail(as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3}));
    if (!al_truthy(ok)) {
      return xa_air_opt_l_cks_bnds_insts(insts, al_fx_add(i, int64_t{1}), n, ck_set, am, bm);
    } else {
      const auto rk = xa_air_opt_l_cks_resolve(
        xa_air_v_op_arg1(al_nth(int64_t{0}, as)),
        am,
        int64_t{0},
        int64_t{8}
      );
      const auto rt = al_head(rk);
      const auto k = al_tail(rk);
      const auto prev = al_get(bm, rt);
      const auto nb = al_if(al_is_null(prev), [&]() { return al_cons(k, k); }, [&]() { return al_cons(al_if((k < al_head(prev)), [&]() { return k; }, [&]() { return al_head(prev); }), al_if((k > al_tail(prev)), [&]() { return k; }, [&]() { return al_tail(prev); })); });
      return xa_air_opt_l_cks_bnds_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        ck_set,
        am,
        al_put(bm, rt, nb)
      );
    }
  }
}

/// Collect proven `(k_lo . k_hi)` intervals per `root` across all blocks of `cblks`.
// local
[[nodiscard]] AlVal xa_air_opt_l_cks_bnds(auto cblks, auto ck_set, auto am, auto bm) {
  if (al_is_null(cblks)) {
    return bm;
  } else {
    const auto ins = xa_air_blk_insts(al_head(cblks));
    return xa_air_opt_l_cks_bnds(
      al_tail(cblks),
      ck_set,
      am,
      xa_air_opt_l_cks_bnds_insts(ins, int64_t{0}, al_len(ins), ck_set, am, bm)
    );
  }
}

/// Rewrite any `(l.sar (l.add root 8*k) 3)` in `insts[i..n)` whose `k` lies inside a proven `[k_lo, k_hi]` interval
/// (`k_hi - k_lo <= 4096`) of `bnds` to `(l.add v0 (- k k0))`.
/// Soundness: `d1` proved `s_lo, s_hi in [0, INT64_MAX]` with `s_hi = s_lo + 8*(k_hi - k_lo)`, so every `k in [k_lo, k_hi]`
/// satisfies `0 <= s_lo <= root + 8*k <= s_hi <= INT64_MAX` with zero signed 64-bit wraparound possible.
// local
[[nodiscard]] AlVal xa_air_opt_l_cks_rw_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto bnds, auto am, auto base_m, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }),
      base_m,
      chg
    );
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto ok = (al_equal(op, "l.sar") &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "i64") &&
      al_is_pair(as) &&
      al_is_pair(al_tail(as)) &&
      al_is_null(al_tail(al_tail(as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3}));
    if (!al_truthy(ok)) {
      return xa_air_opt_l_cks_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        bnds,
        am,
        base_m,
        al_if(al_truthy(chg), [&]() { return al_cons(ins, acc); }, [&]() { return acc; }),
        chg
      );
    } else {
      const auto dn = xa_air_v_dst_name(al_head(ds));
      const auto rk = xa_air_opt_l_cks_resolve(
        xa_air_v_op_arg1(al_nth(int64_t{0}, as)),
        am,
        int64_t{0},
        int64_t{8}
      );
      const auto rt = al_head(rk);
      const auto k = al_tail(rk);
      const auto iv = al_get(bnds, rt);
      const auto in_iv = (al_is_pair(iv) &&
        (al_head(iv) < al_tail(iv)) &&
        ((al_tail(iv) - al_head(iv)) <= int64_t{4096}) &&
        (k >= al_head(iv)) &&
        (k <= al_tail(iv)));
      if (!al_truthy(in_iv)) {
        return xa_air_opt_l_cks_rw_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          bnds,
          am,
          base_m,
          al_if(al_truthy(chg), [&]() { return al_cons(ins, acc); }, [&]() { return acc; }),
          chg
        );
      } else {
        const auto prev = al_get(base_m, rt);
        if (al_is_null(prev)) {
          return xa_air_opt_l_cks_rw_insts(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            bnds,
            am,
            al_put(base_m, rt, al_cons(dn, k)),
            al_if(al_truthy(chg), [&]() { return al_cons(ins, acc); }, [&]() { return acc; }),
            chg
          );
        } else {
          const auto diff = (k - al_tail(prev));
          const auto nins = xa_air_mk_inst(
            ds,
            "l.add",
            al_list(al_list(al_sym("var"), al_head(prev)), al_list(al_sym("imm-i"), diff)),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
          );
          return xa_air_opt_l_cks_rw_insts(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            bnds,
            am,
            base_m,
            al_cons(nins, al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); })),
            true
          );
        }
      }
    }
  }
}

/// Partition `cblks` putting block named `fh` first so `xa-air-opt-blks-pri` roots dominators at `fh` (block 0).
// local
[[nodiscard]] AlVal xa_air_opt_l_cks_fh0(auto cblks, auto fh, auto fblk, auto rest) {
  if (al_is_null(cblks)) {
    if (al_is_null(fblk)) {
      return nullptr;
    } else {
      return al_cons(fblk, al_reverse(rest));
    }
  } else if (al_equal(xa_air_blk_name(al_head(cblks)), fh)) {
    return xa_air_opt_l_cks_fh0(al_tail(cblks), fh, al_head(cblks), rest);
  } else {
    return xa_air_opt_l_cks_fh0(al_tail(cblks), fh, fblk, al_cons(al_head(cblks), rest));
  }
}

/// Build block-index map `blk-name -> i` across vector `cvec[i..n)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_cks_bidx(std::vector<AlVal> cvec, int64_t i, int64_t n, auto m) {
  if (i >= n) {
    return m;
  } else {
    return xa_air_opt_l_cks_bidx(
      cvec,
      al_fx_add(i, int64_t{1}),
      n,
      al_put(m, xa_air_blk_name(al_vec_ref(cvec, i)), i)
    );
  }
}

/// Walk `rpo` inheriting dominating `base-m` from each block's immediate dominator (`idom`), rewriting ONLY blocks
/// dominated by the loop guard's continuing arm `cg` (never pre-guard header blocks where `iv == limit`).
// local
[[nodiscard]] AlVal xa_air_opt_l_cks_rpo(auto rpo, std::vector<AlVal> cvec, auto idom, int64_t cg, auto bnds, auto am, auto obm, auto rwm) {
  if (al_is_null(rpo)) {
    return rwm;
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(cvec, b);
    const auto bn = xa_air_blk_name(blk);
    const auto ins = xa_air_blk_insts(blk);
    const auto par = al_if((b == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(b, idom); });
    const auto ibm0 = al_if(al_is_null(par), [&]() { return nullptr; }, [&]() { return al_get(obm, par); });
    const auto ibm = al_if(al_is_null(ibm0), [&]() { return AlMap{}; }, [&]() { return ibm0; });
    if (!(al_truthy(xa_air_v_dom_p(cg, b, idom)))) {
      return xa_air_opt_l_cks_rpo(al_tail(rpo), cvec, idom, cg, bnds, am, al_put(obm, b, ibm), rwm);
    } else {
      const auto r = xa_air_opt_l_cks_rw_insts(ins, int64_t{0}, al_len(ins), bnds, am, ibm, nullptr, nullptr);
      const auto rwm1 = [&]() -> AlVal {
        if (al_truthy(al_nth(int64_t{2}, r))) {
          return al_put(rwm, bn, xa_air_mk_blk(
            xa_air_blk_id(blk),
            bn,
            xa_air_blk_params(blk),
            al_nth(int64_t{0}, r),
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
          ));
        } else {
          return rwm;
        }
      }();
      return xa_air_opt_l_cks_rpo(
        al_tail(rpo),
        cvec,
        idom,
        cg,
        bnds,
        am,
        al_put(obm, b, al_nth(int64_t{1}, r)),
        rwm1
      );
    }
  }
}

/// Replace rewritten blocks in `cblks` preserving original block order.
// local
[[nodiscard]] AlVal xa_air_opt_l_cks_apply(auto cblks, auto rwm, auto acc) {
  if (al_is_null(cblks)) {
    return al_reverse(acc);
  } else {
    const auto blk = al_head(cblks);
    const auto hit = al_get(rwm, xa_air_blk_name(blk));
    return xa_air_opt_l_cks_apply(
      al_tail(cblks),
      rwm,
      al_cons(al_if(al_is_null(hit), [&]() { return blk; }, [&]() { return hit; }), acc)
    );
  }
}

/// Inside a loop-versioned fast clone `cblks`, fold `(l.sar (l.add root 8*k) 3)` onto `(l.add v0 diff)` for `k`
/// inside proven `[k_lo, k_hi]` check intervals across blocks dominated by the guard's continuing arm `cgn`.
[[nodiscard]] AlVal xa_air_opt_loop_fold_cks_sar(auto cblks, auto fh, auto cgn, auto cks, auto vmap, auto fx) {
  const auto ck_set = xa_air_opt_l_cks_set(cks, vmap, fx, AlMap{});
  if ((al_len(ck_set) < int64_t{2}) || (!al_is_str(cgn))) {
    return cblks;
  } else {
    const auto ms = xa_air_opt_l_cks_maps(cblks, AlMap{}, AlMap{});
    const auto am = al_tail(ms);
    const auto bnds = xa_air_opt_l_cks_bnds(cblks, ck_set, am, AlMap{});
    const auto ord = al_if((al_len(bnds) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_cks_fh0(cblks, fh, nullptr, nullptr); });
    if (al_is_null(ord)) {
      return cblks;
    } else {
      const auto cvec = xa_air_list_to_vec(ord);
      const auto cidx = xa_air_opt_l_cks_bidx(cvec, int64_t{0}, al_len(cvec), AlMap{});
      const auto cg = al_get(cidx, cgn);
      if (!al_is_int(cg)) {
        return cblks;
      } else {
        const auto pri = xa_air_opt_blks_pri(cvec, cidx);
        const auto rwm = xa_air_opt_l_cks_rpo(
          al_nth(int64_t{1}, pri),
          cvec,
          al_nth(int64_t{2}, pri),
          cg,
          bnds,
          am,
          AlMap{},
          AlMap{}
        );
        if (al_len(rwm) == int64_t{0}) {
          return cblks;
        } else {
          return xa_air_opt_l_cks_apply(cblks, rwm, nullptr);
        }
      }
    }
  }
}

/// True when fact list `fs` contains a `(range lo hi)` proving `|lo|, |hi| <= lim`.
// local
[[nodiscard]] AlVal xa_air_opt_l_range_within_p(auto fs, auto lim) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "range") &&
    al_is_pair(al_tail(al_head(fs))) &&
    al_is_pair(al_tail(al_tail(al_head(fs))))) {
    const auto lo = al_nth(int64_t{1}, al_head(fs));
    const auto hi = al_nth(int64_t{2}, al_head(fs));
    if (al_is_int(lo) &&
      (!al_is_f64(lo)) &&
      al_is_int(hi) &&
      (!al_is_f64(hi)) &&
      (lo >= (int64_t{0} - lim)) &&
      (hi <= lim)) {
      return true;
    } else {
      return xa_air_opt_l_range_within_p(al_tail(fs), lim);
    }
  } else {
    return xa_air_opt_l_range_within_p(al_tail(fs), lim);
  }
}

/// Record `i64` destination `dn` in `safe-m` when `ins` provably produces a value in `[-2^60, 2^60]` so `root + 8*k`
/// (`|8*k| <= 32768`) cannot overflow signed 64-bit `INT64_MAX`/`INT64_MIN`.
[[nodiscard]] AlVal xa_air_opt_l_idx_safe_track(auto op, auto args, auto dsts, auto safe_m, auto valtbl) {
  if (!(al_is_pair(dsts) &&
    al_is_null(al_tail(dsts)) &&
    al_equal(xa_air_v_dst_type(al_head(dsts)), "i64"))) {
    return safe_m;
  } else {
    const auto dn = xa_air_v_dst_name(al_head(dsts));
    if (al_equal(op, "l.zext") || al_equal(op, "l.sext")) {
      const auto s = al_if((al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type"))), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
      const auto sty = al_if(al_is_null(s), [&]() { return ""; }, [&]() { return al_str(xa_air_v_op_type(s, valtbl)); });
      if (al_equal(sty, "b1") || al_equal(sty, "i8") || al_equal(sty, "i16") || al_equal(sty, "i32")) {
        return al_put(safe_m, dn, true);
      } else {
        return safe_m;
      }
    } else if ((al_equal(op, "l.sar") || al_equal(op, "l.shr")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i"))) {
      const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
      if (al_is_int(k) && (!al_is_f64(k)) && (k >= int64_t{3}) && (k <= int64_t{63})) {
        return al_put(safe_m, dn, true);
      } else {
        return safe_m;
      }
    } else if (al_equal(op, "l.and") && al_is_pair(args) && al_is_pair(al_tail(args))) {
      const auto a0 = al_nth(int64_t{0}, args);
      const auto a1 = al_nth(int64_t{1}, args);
      const auto k = [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(a1), al_sym("imm-i"))) {
          return xa_air_v_op_arg1(a1);
        } else if (al_eq(xa_air_v_op_tag(a0), al_sym("imm-i"))) {
          return xa_air_v_op_arg1(a0);
        } else {
          return nullptr;
        }
      }();
      if (al_is_int(k) && (!al_is_f64(k)) && (k >= int64_t{0}) && (k <= int64_t{1125899906842624LL})) {
        return al_put(safe_m, dn, true);
      } else {
        return safe_m;
      }
    } else if (al_equal(op, "l.val.bits") &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
      const auto fs = xa_air_v_val_facts(xa_air_v_op_arg1(al_head(args)), valtbl);
      if (al_truthy(xa_air_opt_licm_tag_p(fs, "fix")) &&
        al_truthy(xa_air_opt_l_range_within_p(fs, int64_t{1125899906842624LL}))) {
        return al_put(safe_m, dn, true);
      } else {
        return safe_m;
      }
    } else {
      return safe_m;
    }
  }
}

/// True when `root` is provably bounded away from `INT64_MAX`/`INT64_MIN` so `root + 8*k` (`|8*k| <= 32768`) cannot wrap.
// local
[[nodiscard]] AlVal xa_air_opt_l_sar3_safe_root_p(auto vn, auto safe_m, auto valtbl) {
  return al_or(
    al_has(safe_m, vn),
    [&]() -> AlVal {
      return xa_air_opt_l_range_within_p(xa_air_v_val_facts(vn, valtbl), int64_t{1125899906842624LL});
    }
  );
}

/// Extracts `(root-var . k)` when `ins` is `(= (d i64) (l.sar (var s) (imm-i 3)))` with `s` in `add-m` (k8 mod 8 == 0)
/// or directly `(s . 0)`, enabling intra-block sibling `l.loadx`/`l.storex` index displacement folding.
[[nodiscard]] AlVal xa_air_opt_l_idx_sar3_entry(auto args, auto add_m, auto valtbl) {
  if (!(al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_null(al_tail(al_tail(args))) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
    al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), int64_t{3}))) {
    return nullptr;
  } else {
    const auto snm = xa_air_v_op_arg1(al_nth(int64_t{0}, args));
    const auto hit = al_get(add_m, snm);
    if ((!al_is_null(hit)) &&
      (!(al_eq(al_head(hit), al_sym("shl")))) &&
      (al_mod(al_tail(hit), int64_t{8}) == int64_t{0}) &&
      (al_tail(hit) >= int64_t{-32768}) &&
      (al_tail(hit) <= int64_t{32768})) {
      return al_cons(al_head(hit), al_div(al_tail(hit), int64_t{8}));
    } else if (al_truthy(xa_air_v_type_is_p(xa_air_v_val_type(snm, valtbl), "i64"))) {
      return al_cons(snm, int64_t{0});
    } else {
      return nullptr;
    }
  }
}

/// Folds a sibling `l.loadx`/`l.storex` whose index is `l.sar(l.add(root, 8*k), 3)` onto an earlier in-block
/// access on `(base, root)` at `idx0 = l.sar(l.add(root, 8*k0), 3)` with `0 <= k - k0 <= 511` and `nd` in `0..4095`.
/// Soundness: `sc == 8` is exact mod 2^64 unconditionally; `sc in {1, 2, 4}` requires `root` provably non-overflowing.
/// Returns `(rewritten-or-nil . updated-bsar-m)`.
[[nodiscard]] AlVal xa_air_opt_l_idx_fold_sar3(auto ins, auto op, auto args, auto sar3_m, auto bsar_m, auto safe_m, auto valtbl) {
  const auto is_st = al_equal(op, "l.storex");
  const auto n = xa_list_len(args);
  const auto min_n = (al_truthy(is_st) ? int64_t{5} : int64_t{4});
  const auto max_n = (al_truthy(is_st) ? int64_t{6} : int64_t{5});
  if ((n < min_n) ||
    (n > max_n) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-type")))) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")))) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("var")))) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, args)), al_sym("imm-i"))))) {
    return al_cons(nullptr, bsar_m);
  } else {
    const auto idx_nm = xa_air_v_op_arg1(al_nth(int64_t{2}, args));
    const auto sh = al_get(sar3_m, idx_nm);
    const auto sc = xa_air_v_op_arg1(al_nth(int64_t{3}, args));
    const auto d = [&]() -> AlVal {
      if (n == min_n) {
        return int64_t{0};
      } else if (al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, args)), al_sym("imm-i"))) {
        return xa_air_v_op_arg1(al_nth(int64_t{4}, args));
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(sh) ||
      al_is_null(d) ||
      (!al_is_int(sc)) ||
      al_is_f64(sc) ||
      (!al_truthy(xa_air_l_fixnum_fits(sc))) ||
      (!al_is_int(d)) ||
      al_is_f64(d) ||
      (!((sc == int64_t{1}) || (sc == int64_t{2}) || (sc == int64_t{4}) || (sc == int64_t{8}))) ||
      ((!(sc == int64_t{8})) &&
        (!(al_truthy(xa_air_opt_l_sar3_safe_root_p(al_head(sh), safe_m, valtbl)))))) {
      return al_cons(nullptr, bsar_m);
    } else {
      const auto key = al_cat(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), al_cat(" ", al_head(sh)));
      const auto prev = al_get(bsar_m, key);
      if (al_is_null(prev)) {
        return al_cons(nullptr, al_put(bsar_m, key, al_cons(idx_nm, al_tail(sh))));
      } else {
        const auto diff = (al_tail(sh) - al_tail(prev));
        if ((diff < int64_t{0}) || (diff > int64_t{511})) {
          return al_cons(nullptr, bsar_m);
        } else {
          const auto nd = (d + (diff * sc));
          if ((nd >= int64_t{0}) && (nd <= int64_t{4095})) {
            const auto nargs = [&]() -> AlVal {
              if (al_truthy(is_st)) {
                return al_list(
                  al_nth(int64_t{0}, args),
                  al_nth(int64_t{1}, args),
                  al_list(al_sym("var"), al_head(prev)),
                  al_nth(int64_t{3}, args),
                  al_list(al_sym("imm-i"), nd),
                  al_if((n == int64_t{6}), [&]() { return al_nth(int64_t{5}, args); }, [&]() { return al_nth(int64_t{4}, args); })
                );
              } else {
                return al_list(
                  al_nth(int64_t{0}, args),
                  al_nth(int64_t{1}, args),
                  al_list(al_sym("var"), al_head(prev)),
                  al_nth(int64_t{3}, args),
                  al_list(al_sym("imm-i"), nd)
                );
              }
            }();
            return al_cons(xa_air_mk_inst(
              al_if(al_truthy(is_st), [&]() { return nullptr; }, [&]() { return xa_air_inst_dsts(ins); }),
              op,
              nargs,
              xa_air_inst_facts(ins),
              xa_air_inst_src(ins),
              xa_air_inst_attrs(ins)
            ), bsar_m);
          } else {
            return al_cons(nullptr, bsar_m);
          }
        }
      }
    }
  }
}

/// True when `op` is a pure single-result integer comparison that sets CPU flags for `l.select` fusion.
// local
[[nodiscard]] AlVal xa_air_opt_l_scmp_op_p(auto op) {
  return (al_equal(op, "l.eq") ||
    al_equal(op, "l.ne") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge") ||
    al_equal(op, "l.ult") ||
    al_equal(op, "l.ule") ||
    al_equal(op, "l.ugt") ||
    al_equal(op, "l.uge"));
}

/// True when `op` is a pure non-trapping `i64` ALU op safe to hoist above a preceding comparison without changing semantics.
// local
[[nodiscard]] AlVal xa_air_opt_l_pure_alu_p(auto op) {
  return (al_equal(op, "l.sar") ||
    al_equal(op, "l.shr") ||
    al_equal(op, "l.shl") ||
    al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.val.bits") ||
    al_equal(op, "l.zext") ||
    al_equal(op, "l.sext"));
}

/// True when operand list `args` mentions SSA variable `vn`.
// local
[[nodiscard]] AlVal xa_air_opt_l_args_use_p(auto args, auto vn) {
  if (al_is_null(args)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(args)), vn)) {
    return true;
  } else {
    return xa_air_opt_l_args_use_p(al_tail(args), vn);
  }
}

/// True when `ins` is a single-result `l.select` reading boolean `cnm` as its condition.
// local
[[nodiscard]] AlVal xa_air_opt_l_sel_uses_p(auto ins, auto cnm) {
  const auto args = xa_air_inst_args(ins);
  return (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.select") &&
    al_is_pair(args) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(args)), cnm));
}

/// Sink a single-result comparison (plus its immediately preceding `l.and` when fused into `test`) across one
/// intervening pure `i64` ALU instruction (`l.sar`/`l.add`/...) so x86-64/AArch64 fuses `test/cmp` + `cmov`.
[[nodiscard]] AlVal xa_air_opt_l_sink_cmp_sel(std::vector<AlVal> insts, int64_t i, int64_t n, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }), chg);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto dsts = xa_air_inst_dsts(ins);
    const auto can_swap = al_and(
      (al_fx_add(i, int64_t{2}) < n),
      [&]() -> AlVal {
        return al_and(
          xa_air_opt_l_scmp_op_p(op),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(dsts),
              [&]() -> AlVal {
                return al_and(
                  al_is_null(al_tail(dsts)),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(xa_air_v_dst_type(al_head(dsts)), "b1"),
                      [&]() -> AlVal {
                        return [&]() -> AlVal {
                          const auto cnm = xa_air_v_dst_name(al_head(dsts));
                          const auto i1 = al_vec_ref(insts, al_fx_add(i, int64_t{1}));
                          const auto op1 = xa_air_opt_licm_opstr(xa_air_inst_op(i1));
                          const auto d1 = xa_air_inst_dsts(i1);
                          const auto i2 = al_vec_ref(insts, al_fx_add(i, int64_t{2}));
                          return al_and(
                            xa_air_opt_l_pure_alu_p(op1),
                            [&]() -> AlVal {
                              return al_and(
                                al_is_pair(d1),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_is_null(al_tail(d1)),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xa_air_opt_l_sel_uses_p(i2, cnm),
                                        [&]() -> AlVal {
                                          return ((!(al_truthy(xa_air_opt_l_args_use_p(xa_air_inst_args(i1), cnm)))) &&
                                            (!(al_truthy(xa_air_opt_l_args_use_p(xa_air_inst_args(ins), xa_air_v_dst_name(al_head(d1)))))));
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
            );
          }
        );
      }
    );
    if (!al_truthy(can_swap)) {
      return xa_air_opt_l_sink_cmp_sel(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_if(al_truthy(chg), [&]() { return al_cons(ins, acc); }, [&]() { return acc; }),
        chg
      );
    } else {
      const auto i1 = al_vec_ref(insts, al_fx_add(i, int64_t{1}));
      const auto t1 = xa_air_v_dst_name(al_head(xa_air_inst_dsts(i1)));
      const auto prev_acc = al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); });
      const auto pull_and = al_and(
        al_is_pair(prev_acc),
        [&]() -> AlVal {
          return al_and(
            (al_equal(op, "l.eq") || al_equal(op, "l.ne")),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto ip = al_head(prev_acc);
                const auto dp = xa_air_inst_dsts(ip);
                return al_and(
                  al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ip)), "l.and"),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_pair(dp),
                      [&]() -> AlVal {
                        return al_and(
                          al_is_null(al_tail(dp)),
                          [&]() -> AlVal {
                            return [&]() -> AlVal {
                              const auto vp = xa_air_v_dst_name(al_head(dp));
                              return al_and(
                                xa_air_opt_l_args_use_p(xa_air_inst_args(ins), vp),
                                [&]() -> AlVal {
                                  return ((!(al_truthy(xa_air_opt_l_args_use_p(xa_air_inst_args(i1), vp)))) &&
                                    (!(al_truthy(xa_air_opt_l_args_use_p(xa_air_inst_args(ip), t1)))));
                                }
                              );
                            }();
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
      if (al_truthy(pull_and)) {
        return xa_air_opt_l_sink_cmp_sel(
          insts,
          al_fx_add(i, int64_t{2}),
          n,
          al_cons(ins, al_cons(al_head(prev_acc), al_cons(i1, al_tail(prev_acc)))),
          true
        );
      } else {
        return xa_air_opt_l_sink_cmp_sel(
          insts,
          al_fx_add(i, int64_t{2}),
          n,
          al_cons(ins, al_cons(i1, prev_acc)),
          true
        );
      }
    }
  }
}

/// Direct AIR-L regression probe for `xa-air-opt-l-idx-fold-sar3` overflow soundness: parses `src`, runs
/// `xa-air-opt-l-idx-disp-fn`, and returns the printed AIR-L of its first function.
[[nodiscard]] AlVal xa_air_opt_l_idx_sar3_probe(auto src) {
  const auto pr = xa_air_parse_str(src);
  if (al_truthy(xa_air_err_p(pr))) {
    return al_cat("PARSE-ERR:", al_tail(pr));
  } else {
    [[maybe_unused]] const auto _x_th_1 = pr;
    [[maybe_unused]] const auto _x_th_2 = al_tail(_x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_air_mod_funcs(_x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_head(_x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_air_opt_l_idx_disp_fn(_x_th_4);
    return xa_air_print_fn(_x_th_5);
  }
}

/// Build a list of `n` zeros prepended to `tail` for `xa-air-pwf-ptw-esc-data-probe`.
// local
[[nodiscard]] AlVal xa_air_pwf_ptw_esc_mklist(int64_t n, auto tail) {
  if (n <= int64_t{0}) {
    return tail;
  } else {
    return xa_air_pwf_ptw_esc_mklist(al_fx_sub(n, int64_t{1}), al_cons(int64_t{0}, tail));
  }
}

/// Direct regression probe for `xa-air-pwf-ptw-esc-data`: returns `'overflow` on a `n`-element quoted list or
/// whether symbol `target` is marked escaped in a small quoted table.
[[nodiscard]] AlVal xa_air_pwf_ptw_esc_data_probe(auto n, auto target) {
  const auto xs = xa_air_pwf_ptw_esc_mklist(al_narrow<int64_t>(n), al_list(target));
  const auto r = xa_air_pwf_ptw_esc_data(al_list(al_list("d0", "list", xs)), AlMap{});
  if (al_eq(r, al_sym("overflow"))) {
    return al_sym("overflow");
  } else if (al_has(r, target)) {
    return al_sym("escaped");
  } else {
    return al_sym("missed");
  }
}

/// Collect deduplicated `rt_clo_*` references across `lmod` and `cmod` reusing an already-built `bclo-tbl`.
// local
[[nodiscard]] AlVal xa_air_m4b_collect_bclo_refs_tbl(auto lmod, auto cmod, auto tbl) {
  const auto r0 = al_if(al_is_null(lmod), [&]() { return al_cons(AlMap{}, nullptr); }, [&]() { return xa_air_rt_collect_fns_bclos(xa_air_mod_funcs(lmod), tbl, AlMap{}, nullptr); });
  const auto r1 = al_if(al_is_null(lmod), [&]() { return r0; }, [&]() { return xa_air_rt_scan_sexp_bclos(xa_air_mod_data(lmod), tbl, al_head(r0), al_tail(r0)); });
  const auto r2 = al_if(al_is_null(cmod), [&]() { return r1; }, [&]() { return xa_air_rt_scan_sexp_bclos(xa_cmod_xcmdata(cmod), tbl, al_head(r1), al_tail(r1)); });
  const auto r3 = al_if(al_is_null(cmod), [&]() { return r2; }, [&]() { return xa_air_rt_scan_sexp_bclos(xa_cmod_xcmquos(cmod), tbl, al_head(r2), al_tail(r2)); });
  return al_reverse(al_tail(r3));
}

/// Mark any `imm-sym` (and its checked wproof fallback partner) in operand worklist `stk` as escaped in `esc-m`.
// local
[[nodiscard]] AlVal xa_air_m4b_kds_esc_ops(auto stk, auto esc_m) {
  if (al_is_null(stk)) {
    return esc_m;
  } else {
    const auto a = al_head(stk);
    const auto r = al_tail(stk);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("imm-sym"))) {
      const auto s = al_str(xa_air_v_op_arg1(a));
      const auto pt = xa_air_wproof_partner(s);
      const auto e1 = al_put(esc_m, s, true);
      return xa_air_m4b_kds_esc_ops(
        r,
        al_if(al_is_null(pt), [&]() { return e1; }, [&]() { return al_put(e1, pt, true); })
      );
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_m4b_kds_esc_ops(xa_append_fast(xa_air_v_op_arg2(a), r), esc_m);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_m4b_kds_esc_ops(al_cons(al_nth(int64_t{2}, a), r), esc_m);
    } else {
      return xa_air_m4b_kds_esc_ops(r, esc_m);
    }
  }
}

/// Collect constant integer values defined locally in a caller block (exact mirror of `xa-air-opt-kd-caller-consts`).
// local
[[nodiscard]] AlVal xa_air_m4b_kds_consts(std::vector<AlVal> insts, int64_t i, int64_t n, auto cm) {
  if (i >= n) {
    return cm;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto dn = al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    const auto dty = al_if(al_is_null(dn), [&]() { return ""; }, [&]() { return al_str(xa_air_v_dst_type(al_head(dsts))); });
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto tag0_p = xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(ins), "tag0");
    const auto ncm = [&]() -> AlVal {
      if (al_is_null(dn)) {
        return cm;
      } else if (al_equal(op, "h.const") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-i")) &&
        al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_head(args))))) {
        const auto w = (int64_t{8} * xa_air_v_op_arg1(al_head(args)));
        return al_put(cm, dn, al_cons(w, w));
      } else if (al_equal(op, "l.add") &&
        al_equal(dty, "i64") &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-i")) &&
        al_equal(al_nth(int64_t{1}, args), sexp(al_sym("imm-i"), int64_t{0}))) {
        const auto w = xa_air_opt_kb_wrap(xa_air_v_op_arg1(al_nth(int64_t{0}, args)));
        return al_put(cm, dn, al_cons(w, w));
      } else if (al_equal(op, "l.fix.word") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-i"))) {
        const auto w0 = xa_air_opt_kb_wrap(xa_air_v_op_arg1(al_head(args)));
        const auto w = al_if(al_truthy(tag0_p), [&]() { return w0; }, [&]() { return xa_air_opt_kb_and(w0, int64_t{-8}); });
        return al_put(cm, dn, al_cons(w, w));
      } else if (al_equal(op, "l.fix.word") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
        al_has(cm, xa_air_v_op_arg1(al_head(args)))) {
        const auto r = al_get(cm, xa_air_v_op_arg1(al_head(args)));
        if (al_truthy(tag0_p)) {
          return al_put(cm, dn, r);
        } else if (al_is_pair(r) && (al_head(r) == al_tail(r))) {
          const auto w = xa_air_opt_kb_and(al_head(r), int64_t{-8});
          return al_put(cm, dn, al_cons(w, w));
        } else {
          return cm;
        }
      } else if ((al_equal(op, "l.val.bits") || al_equal(op, "h.refine")) &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
        al_has(cm, xa_air_v_op_arg1(al_head(args)))) {
        return al_put(cm, dn, al_get(cm, xa_air_v_op_arg1(al_head(args))));
      } else if (al_equal(op, "call.rt")) {
        return xa_word_kd_caller_u64_const(dn, args, cm);
      } else {
        return cm;
      }
    }();
    return xa_air_m4b_kds_consts(insts, al_fx_add(i, int64_t{1}), n, ncm);
  }
}

/// Resolve call argument operands under `cm` into interval tuples and join them into `seed-m`.
// local
[[nodiscard]] AlVal xa_air_m4b_kds_cargs(auto args, auto cm, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(args);
    const auto tg = xa_air_v_op_tag(a);
    const auto r = [&]() -> AlVal {
      if (al_eq(tg, al_sym("var"))) {
        return al_get(cm, xa_air_v_op_arg1(a));
      } else if (al_eq(tg, al_sym("imm-i"))) {
        const auto w = xa_air_opt_kb_wrap(xa_air_v_op_arg1(a));
        return al_cons(w, w);
      } else {
        return nullptr;
      }
    }();
    return xa_air_m4b_kds_cargs(al_tail(args), cm, al_cons(r, acc));
  }
}

/// Elementwise interval join of two call-site argument tuples `a` and `b`.
// local
[[nodiscard]] AlVal xa_air_m4b_kds_join(auto a, auto b, auto acc) {
  if (al_is_null(a) || al_is_null(b)) {
    return al_reverse(acc);
  } else {
    const auto x = al_head(a);
    const auto y = al_head(b);
    const auto j = al_if((al_is_null(x) || al_is_null(y)), [&]() { return nullptr; }, [&]() { return al_cons(al_if((al_head(x) < al_head(y)), [&]() { return al_head(x); }, [&]() { return al_head(y); }), al_if((al_tail(x) > al_tail(y)), [&]() { return al_tail(x); }, [&]() { return al_tail(y); })); });
    return xa_air_m4b_kds_join(al_tail(a), al_tail(b), al_cons(j, acc));
  }
}

/// Record one call-site argument interval tuple `tup` into `seed-m` under `tgt`.
// local
[[nodiscard]] AlVal xa_air_m4b_kds_add1(auto tgt, auto tup, auto seed_m) {
  if (!(al_has(seed_m, tgt))) {
    return al_put(seed_m, tgt, tup);
  } else {
    const auto old = al_get(seed_m, tgt);
    if ((!(al_eq(old, al_sym("bad")))) && (xa_list_len(old) == xa_list_len(tup))) {
      return al_put(seed_m, tgt, xa_air_m4b_kds_join(old, tup, nullptr));
    } else {
      return al_put(seed_m, tgt, al_sym("bad"));
    }
  }
}

/// Record `tup` for direct callee `tgt` and its checked wproof fallback partner when present.
// local
[[nodiscard]] AlVal xa_air_m4b_kds_add(auto tgt, auto tup, auto seed_m) {
  const auto sm1 = xa_air_m4b_kds_add1(tgt, tup, seed_m);
  const auto pt = xa_air_wproof_partner(tgt);
  if (al_is_null(pt)) {
    return sm1;
  } else {
    return xa_air_m4b_kds_add1(pt, tup, sm1);
  }
}

/// Scan caller instructions `insts[i..n)` for escapes and call-site constant seeds without running `ipa-hrel`.
// local
[[nodiscard]] AlVal xa_air_m4b_kds_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto cm, auto esc_m, auto seed_m) {
  if (i >= n) {
    return al_cons(esc_m, seed_m);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    if (al_equal(op, "call") &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
      return xa_air_m4b_kds_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        cm,
        xa_air_m4b_kds_esc_ops(al_tail(args), esc_m),
        xa_air_m4b_kds_add(
          al_str(xa_air_v_op_arg1(al_head(args))),
          xa_air_m4b_kds_cargs(al_tail(args), cm, nullptr),
          seed_m
        )
      );
    } else {
      return xa_air_m4b_kds_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        cm,
        xa_air_m4b_kds_esc_ops(args, esc_m),
        seed_m
      );
    }
  }
}

/// Scan caller blocks `blocks[b..nb)` accumulating escaped symbols and direct call-site constant seeds.
// local
[[nodiscard]] AlVal xa_air_m4b_kds_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto cm, auto esc_m, auto seed_m) {
  if (b >= nb) {
    return al_cons(esc_m, seed_m);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto cm1 = xa_air_m4b_kds_consts(insts, int64_t{0}, al_len(insts), cm);
    const auto ir = xa_air_m4b_kds_insts(insts, int64_t{0}, al_len(insts), cm1, esc_m, seed_m);
    const auto term = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    if (al_equal(top, "tailcall") &&
      al_is_pair(targs) &&
      al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("imm-sym"))) {
      return xa_air_m4b_kds_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        cm1,
        xa_air_m4b_kds_esc_ops(al_tail(targs), al_head(ir)),
        xa_air_m4b_kds_add(
          al_str(xa_air_v_op_arg1(al_head(targs))),
          xa_air_m4b_kds_cargs(al_tail(targs), cm1, nullptr),
          al_tail(ir)
        )
      );
    } else {
      return xa_air_m4b_kds_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        cm1,
        xa_air_m4b_kds_esc_ops(targs, al_head(ir)),
        al_tail(ir)
      );
    }
  }
}

/// Mark any `(sym ...)` or `(imm-sym ...)` inside module data `stk` as escaped in `esc-m`.
// local
[[nodiscard]] AlVal xa_air_m4b_kds_data(auto stk, auto esc_m) {
  if (al_is_null(stk)) {
    return esc_m;
  } else {
    const auto x = al_head(stk);
    const auto r = al_tail(stk);
    if (!al_is_pair(x)) {
      return xa_air_m4b_kds_data(r, esc_m);
    } else if ((al_eq(al_head(x), al_sym("sym")) || al_eq(al_head(x), al_sym("imm-sym"))) &&
      al_is_pair(al_tail(x))) {
      return xa_air_m4b_kds_data(r, al_put(esc_m, al_str(al_head(al_tail(x))), true));
    } else {
      return xa_air_m4b_kds_data(al_cons(al_head(x), al_cons(al_tail(x), r)), esc_m);
    }
  }
}

/// Scan all module functions `fns` accumulating `(esc-m . seed-m)` without running `ipa-hrel`.
// local
[[nodiscard]] AlVal xa_air_m4b_kds_fns(auto fns, auto esc_m, auto seed_m) {
  if (al_is_null(fns)) {
    return al_cons(esc_m, seed_m);
  } else {
    const auto blks = xa_air_fn_blocks(al_head(fns));
    const auto r = xa_air_m4b_kds_blks(blks, int64_t{0}, al_len(blks), AlMap{}, esc_m, seed_m);
    return xa_air_m4b_kds_fns(al_tail(fns), al_head(r), al_tail(r));
  }
}

/// Fast `(esc-m . seed-m)` collector mirroring `xa-air-opt-kd-collect-seeds` without `xa-air-ipa-hrel-mod`.
[[nodiscard]] AlVal xa_air_m4b_kd_scan_only(auto fns, auto data) {
  return xa_air_m4b_kds_fns(fns, xa_air_m4b_kds_data(data, AlMap{}), AlMap{});
}

/// Run fused `'def` tasks in parallel with `'bclotbl` and optional deferred type check `'tychk`, returning `(raw-vec . bclo-tbl)`.
// local
[[nodiscard]] AlVal xa_air_m4b_pmap_def_bclo(auto tasks, auto chk) {
  const auto n = al_len(tasks);
  const auto tail = al_cons(al_cons(al_sym("bclotbl"), nullptr), al_if(al_is_null(chk), [&]() { return nullptr; }, [&]() { return al_list(al_cons(al_sym("tychk"), chk)); }));
  const auto rv = al_pmap(xa_air_m4b_chk_wave_worker, xa_air_list_to_vec(xa_air_m4b_tag_tasks_loop(tasks, al_sym("def"), al_fx_sub(n, int64_t{1}), tail)));
  return al_cons(xa_air_vec_from_loop(rv, int64_t{0}, n, nullptr), al_at(rv, n));
}

/// True when `hrel = (prng . rel-m)` would stamp any function in chunk metadata list `meta` (exact `hrel-apply-one` test).
// local
[[nodiscard]] AlVal xa_air_m4b_meta_hrel_hit_p(auto meta, auto prng, auto rel_m) {
  if (al_is_null(meta) || al_eq(al_head(meta), al_sym("meta"))) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto ent = al_head(meta);
    const auto knm = xa_air_m4b_base_nm(al_nth(int64_t{0}, ent));
    const auto fp_r = xa_air_ipa_lr_stamp_ps(
      al_nth(int64_t{1}, ent),
      knm,
      int64_t{0},
      AlMap{},
      prng,
      nullptr,
      nullptr
    );
    const auto bp_r = xa_air_ipa_lr_stamp_ps(
      al_nth(int64_t{2}, ent),
      knm,
      int64_t{0},
      AlMap{},
      prng,
      nullptr,
      nullptr
    );
    const auto rseed = xa_air_ipa_lsub_seed_ps(
      knm,
      al_head(bp_r),
      int64_t{0},
      al_head(bp_r),
      rel_m,
      nullptr,
      AlMap{}
    );
    return al_or(
      al_tail(fp_r),
      [&]() -> AlVal {
        return al_or(al_tail(bp_r), [&]() -> AlVal { return (al_len(rseed) > int64_t{0}); });
      }
    );
  }())) {
    return true;
  } else {
    return xa_air_m4b_meta_hrel_hit_p(al_tail(meta), prng, rel_m);
  }
}

/// Collect chunk indices `i..n-1` whose speculative metadata in `rv` received at least one `hrel` stamp.
// local
[[nodiscard]] AlVal xa_air_m4b_find_hrel_hits(auto rv, int64_t i, int64_t n, auto prng, auto rel_m, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto res = al_at(rv, i);
    const auto meta = al_nth(int64_t{4}, res);
    return xa_air_m4b_find_hrel_hits(
      rv,
      al_fx_add(i, int64_t{1}),
      n,
      prng,
      rel_m,
      al_if(al_truthy(xa_air_m4b_meta_hrel_hit_p(meta, prng, rel_m)), [&]() { return al_cons(i, acc); }, [&]() { return acc; })
    );
  }
}

/// Rebuild one `hfn` task `tk` with updated `kd-full` and `want-meta = nil` for exact hit-chunk recompilation.
// local
[[nodiscard]] AlVal xa_air_m4b_hfn_task_with_kd(auto tk, auto kd_full) {
  const auto w = al_nth(int64_t{7}, tk);
  return al_list(
    al_nth(int64_t{0}, tk),
    al_nth(int64_t{1}, tk),
    al_nth(int64_t{2}, tk),
    al_nth(int64_t{3}, tk),
    al_nth(int64_t{4}, tk),
    al_nth(int64_t{5}, tk),
    al_nth(int64_t{6}, tk),
    al_list(
      al_nth(int64_t{0}, w),
      al_nth(int64_t{1}, w),
      al_nth(int64_t{2}, w),
      al_nth(int64_t{3}, w),
      kd_full,
      al_nth(int64_t{5}, w),
      nullptr
    )
  );
}

/// Build recompile task list for hit chunk indices `hits`.
// local
[[nodiscard]] AlVal xa_air_m4b_mk_recomp_tasks(auto hits, auto tasks, auto kd_full, auto acc) {
  if (al_is_null(hits)) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_m4b_mk_recomp_tasks(
      al_tail(hits),
      tasks,
      kd_full,
      al_cons(xa_air_m4b_hfn_task_with_kd(al_at(tasks, al_head(hits)), kd_full), acc)
    );
  }
}

/// Splice recompiled hit chunk results `rvec` back into their exact slots in `out-v`.
// local
[[nodiscard]] AlVal xa_air_m4b_splice_hits(auto hits, auto rvec, int64_t j, auto out_v) {
  if (al_is_null(hits)) {
    return out_v;
  } else {
    return xa_air_m4b_splice_hits(
      al_tail(hits),
      rvec,
      al_fx_add(j, int64_t{1}),
      al_vec_set(out_v, al_head(hits), al_at(rvec, j))
    );
  }
}

/// Run fused `'hfn` tasks overlapped with `'bclotbl`, optional `'hrel` (`hrel-arg`), and optional `'tychk`;
/// recompile only chunks whose metadata actually received an `hrel` stamp. Returns `(list raw-vec bclo-tbl)`.
// local
[[nodiscard]] AlVal xa_air_m4b_pmap_hfn_spec(auto tasks, auto chk, auto hrel_arg, auto kd_base) {
  const auto n = al_len(tasks);
  const auto t0 = al_if(al_is_null(chk), [&]() { return nullptr; }, [&]() { return al_list(al_cons(al_sym("tychk"), chk)); });
  const auto t1 = al_if(al_is_null(hrel_arg), [&]() { return t0; }, [&]() { return al_cons(al_cons(al_sym("hrel"), hrel_arg), t0); });
  const auto tail = al_cons(al_cons(al_sym("bclotbl"), nullptr), t1);
  const auto rv = al_pmap(xa_air_m4b_chk_wave_worker, xa_air_list_to_vec(xa_air_m4b_tag_tasks_loop(tasks, al_sym("hfn"), al_fx_sub(n, int64_t{1}), tail)));
  const auto raw0 = xa_air_vec_from_loop(rv, int64_t{0}, n, nullptr);
  const auto bclo_tbl = al_at(rv, n);
  const auto hrel = al_if(al_is_null(hrel_arg), [&]() { return nullptr; }, [&]() { return al_at(rv, al_fx_add(n, int64_t{1})); });
  if (al_is_null(hrel)) {
    return al_list(raw0, bclo_tbl);
  } else {
    const auto hits = xa_air_m4b_find_hrel_hits(raw0, int64_t{0}, n, al_head(hrel), al_tail(hrel), nullptr);
    if (al_is_null(hits)) {
      return al_list(raw0, bclo_tbl);
    } else {
      const auto kd_full = al_cons(al_put(al_head(kd_base), al_sym("__hrel_ipa__"), hrel), al_tail(kd_base));
      const auto rvec = al_if(al_is_null(al_tail(hits)), [&]() { return std::vector<AlVal>{xa_air_m4b_par_fused_hfunc_chunk(xa_air_m4b_hfn_task_with_kd(al_at(tasks, al_head(hits)), kd_full))}; }, [&]() { return al_pmap(xa_air_m4b_par_fused_hfunc_chunk, xa_air_m4b_mk_recomp_tasks(hits, tasks, kd_full, nullptr)); });
      return al_list(xa_air_m4b_splice_hits(hits, rvec, int64_t{0}, raw0), bclo_tbl);
    }
  }
}

/// Lower one indexed AIR-H bucket through `xa-air-opt-h-fn-dk` and `xa-air-h2l-fn-with-data`.
// local
[[nodiscard]] AlVal xa_air_m4b_par_h2l_loop(auto items, auto dk, auto acc) {
  if (al_is_null(items)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto it = al_head(items);
    return xa_air_m4b_par_h2l_loop(
      al_tail(items),
      dk,
      al_cons(al_cons(al_head(it), xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(al_tail(it), dk), dk)), acc)
    );
  }
}

/// Bucket worker entry for order-preserving parallel AIR-H to AIR-L lowering.
// local
[[nodiscard]] AlVal xa_air_m4b_par_h2l_bucket(auto task) {
  return xa_air_m4b_par_h2l_loop(al_head(task), al_tail(task), nullptr);
}

/// Fused `-O1` bucket loop running H-opt -> H2L -> KD apply -> `xa-air-m4b-opt-l-fn-pre` in one wave.
// local
[[nodiscard]] AlVal xa_air_m4b_par_hl1_loop(auto items, auto dk, auto kd_ctx, auto acc) {
  if (al_is_null(items)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto it = al_head(items);
    return xa_air_m4b_par_hl1_loop(
      al_tail(items),
      dk,
      kd_ctx,
      al_cons(al_cons(al_head(it), xa_air_m4b_opt_l_fn_pre(
        xa_air_opt_kd_apply_one(
          xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(al_tail(it), dk), dk),
          kd_ctx
        )
      )), acc)
    );
  }
}

/// Bucket worker entry for fused `-O1` order-preserving small-module lowering and pre-optimization.
// local
[[nodiscard]] AlVal xa_air_m4b_par_hl1_bucket(auto task) {
  const auto sh = al_tail(task);
  return xa_air_m4b_par_hl1_loop(al_head(task), al_head(sh), al_tail(sh), nullptr);
}

/// Apply KD seeds and `xa-air-m4b-opt-l-fn-pre` over one indexed AIR-L bucket.
// local
[[nodiscard]] AlVal xa_air_m4b_par_lpre_loop(auto items, auto kd_ctx, auto acc) {
  if (al_is_null(items)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto it = al_head(items);
    return xa_air_m4b_par_lpre_loop(
      al_tail(items),
      kd_ctx,
      al_cons(al_cons(al_head(it), xa_air_m4b_opt_l_fn_pre(xa_air_opt_kd_apply_one(al_tail(it), kd_ctx))), acc)
    );
  }
}

/// Bucket worker entry for order-preserving parallel AIR-L pre-optimization.
// local
[[nodiscard]] AlVal xa_air_m4b_par_lpre_bucket(auto task) {
  return xa_air_m4b_par_lpre_loop(al_head(task), al_tail(task), nullptr);
}

/// Apply `xa-air-m4b-opt-l-fn-post-ro` over one indexed AIR-L bucket with shared `ro-fns`.
// local
[[nodiscard]] AlVal xa_air_m4b_par_lpost_loop(auto items, auto ro_fns, auto acc) {
  if (al_is_null(items)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto it = al_head(items);
    return xa_air_m4b_par_lpost_loop(
      al_tail(items),
      ro_fns,
      al_cons(al_cons(al_head(it), xa_air_m4b_opt_l_fn_post_ro(al_tail(it), ro_fns)), acc)
    );
  }
}

/// Bucket worker entry for order-preserving parallel AIR-L post-optimization.
// local
[[nodiscard]] AlVal xa_air_m4b_par_lpost_bucket(auto task) {
  return xa_air_m4b_par_lpost_loop(al_head(task), al_tail(task), nullptr);
}

/// Apply `xa-air-opt-r2-post-fn` over one indexed `-O2` AIR-L bucket.
// local
[[nodiscard]] AlVal xa_air_m4b_par_r2post_loop(auto items, auto acc) {
  if (al_is_null(items)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto it = al_head(items);
    return xa_air_m4b_par_r2post_loop(
      al_tail(items),
      al_cons(al_cons(al_head(it), xa_air_opt_r2_post_fn(al_tail(it))), acc)
    );
  }
}

/// Bucket worker entry for order-preserving parallel `-O2` R2 post-optimization.
// local
[[nodiscard]] AlVal xa_air_m4b_par_r2post_bucket(auto task) {
  return xa_air_m4b_par_r2post_loop(al_head(task), nullptr);
}

/// Sequential `xa-air-m4b-opt-l-fn-post-ro` over `fns` (avoids worker spawn overhead for tiny `-O1` post waves).
// local
[[nodiscard]] AlVal xa_air_m4b_seq_lpost_loop(auto fns, auto ro_fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_m4b_seq_lpost_loop(
      al_tail(fns),
      ro_fns,
      al_cons(xa_air_m4b_opt_l_fn_post_ro(al_head(fns), ro_fns), acc)
    );
  }
}

/// Apply a pure bucket worker `tag` across `fns` in `k`-way LPT-balanced parallel buckets preserving exact order.
// local
[[nodiscard]] AlVal xa_air_m4b_par_map_ord(auto fns, auto tag, auto shared, int64_t max_k) {
  const auto tg = xa_air_opt_par_tag_all(fns, int64_t{0}, nullptr, int64_t{0});
  const auto n = al_nth(int64_t{1}, tg);
  const auto k = al_if((n < max_k), [&]() { return n; }, [&]() { return max_k; });
  const auto bks = xa_air_opt_par_lpt_buckets(al_nth(int64_t{0}, tg), k);
  const auto ts = xa_air_opt_par_mk_tasks(bks, shared, nullptr);
  const auto m = xa_air_opt_par_merge_res(al_pmap(xa_air_m4b_chk_wave_worker, xa_air_list_to_vec(xa_air_m4b_tag_tasks_loop(ts, tag, al_fx_sub(al_len(ts), int64_t{1}), nullptr))));
  return xa_air_opt_par_strip_idx(al_tail(m), nullptr);
}

/// Revalidate or demote W13-C `wproof` sites only on functions carrying `(wproof-calls ...)`.
// local
[[nodiscard]] AlVal xa_air_m4b_wproof_pre_ipa(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    return xa_air_m4b_wproof_pre_ipa(
      al_tail(fns),
      al_cons(al_if(al_is_null(xa_air_wproof_calls_of(fn)), [&]() { return fn; }, [&]() { return xa_air_wproof_l_check(fn); }), acc)
    );
  }
}

/// Order-preserving parallel small-module optimizer replacing sequential `xa-air-opt-compile-hmod-opts` on `< 64`-fn
/// builds (`bench/u64/u64_bench.aln` etc.): uses 1 fused wave at `-O1` (zero `ipa-hrel`, sequential `lpost`), and compact
/// `k <= 4` waves at `-O2` while preserving 100% identical function order and ELF bytes. Returns `(lmod . bclo-tbl)`.
// local
[[nodiscard]] AlVal xa_air_m4b_opt_hmod_par_small(auto hmod, auto no_inline_p, auto o2_p, auto chk) {
  const auto hmod1 = al_if(al_truthy(no_inline_p), [&]() { return hmod; }, [&]() { return xa_air_opt_h_inline_mod(hmod); });
  const auto mod_data = xa_air_mod_data(hmod1);
  const auto dk0 = xa_air_h2l_build_data_kinds(mod_data, AlMap{});
  const auto wcr = xa_air_wproof_certify_fns_opt(xa_air_mod_funcs(hmod1), dk0);
  const auto hfns = al_head(wcr);
  const auto dk = al_tail(wcr);
  const auto tg = xa_air_opt_par_tag_all(hfns, int64_t{0}, nullptr, int64_t{0});
  const auto n = al_nth(int64_t{1}, tg);
  const auto k_lim = ((n <= int64_t{32}) ? int64_t{4} : int64_t{8});
  const auto k = al_if((n < k_lim), [&]() { return n; }, [&]() { return k_lim; });
  const auto bks = xa_air_opt_par_lpt_buckets(al_nth(int64_t{0}, tg), k);
  const auto t0 = al_if(al_is_null(chk), [&]() { return nullptr; }, [&]() { return al_list(al_cons(al_sym("tychk"), chk)); });
  const auto pre_pr = [&]() -> AlVal {
    if (!al_truthy(o2_p)) {
      const auto kd1 = xa_air_m4b_kd_scan_only(hfns, mod_data);
      const auto ts = xa_air_opt_par_mk_tasks(bks, al_cons(dk, kd1), nullptr);
      const auto nt = al_len(ts);
      const auto tail = al_cons(al_cons(al_sym("bclotbl"), nullptr), t0);
      const auto rv = al_pmap(xa_air_m4b_chk_wave_worker, xa_air_list_to_vec(xa_air_m4b_tag_tasks_loop(ts, al_sym("hl1"), al_fx_sub(nt, int64_t{1}), tail)));
      return al_cons(xa_air_opt_par_strip_idx(
        al_tail(xa_air_opt_par_merge_res(xa_air_vec_from_loop(rv, int64_t{0}, nt, nullptr))),
        nullptr
      ), al_at(rv, nt));
    } else {
      const auto ts = xa_air_opt_par_mk_tasks(bks, dk, nullptr);
      const auto nt = al_len(ts);
      const auto tail = al_cons(al_cons(al_sym("kdseeds"), al_cons(hfns, mod_data)), al_cons(al_cons(al_sym("bclotbl"), nullptr), t0));
      const auto rv = al_pmap(xa_air_m4b_chk_wave_worker, xa_air_list_to_vec(xa_air_m4b_tag_tasks_loop(ts, al_sym("h2l"), al_fx_sub(nt, int64_t{1}), tail)));
      const auto h2l_fns = xa_air_opt_par_strip_idx(
        al_tail(xa_air_opt_par_merge_res(xa_air_vec_from_loop(rv, int64_t{0}, nt, nullptr))),
        nullptr
      );
      return al_cons(xa_air_m4b_par_map_ord(h2l_fns, al_sym("lpre"), al_at(rv, nt), k_lim), al_at(rv, al_fx_add(nt, int64_t{1})));
    }
  }();
  const auto pre = al_head(pre_pr);
  const auto bclo_tbl = al_tail(pre_pr);
  const auto mid = xa_air_ptw_mod_pass_safe(pre, mod_data);
  const auto f0 = xa_air_m4b_wproof_pre_ipa(mid, nullptr);
  const auto f1 = xa_air_ipa_len_range_l_mod(f0, mod_data);
  const auto f1b = xa_air_opt_l_inline_ro_loop_fns(f1);
  const auto f2 = al_if(al_truthy(o2_p), [&]() { return xa_air_ipa_svnm_promote_x64(f1b); }, [&]() { return f1b; });
  const auto ro_fns = xa_air_pwf_ro_fns(f2, AlMap{});
  const auto f2p = al_if((al_truthy(o2_p) && (xa_list_len(f2) >= int64_t{8})), [&]() { return xa_air_m4b_par_map_ord(f2, al_sym("lpost"), ro_fns, int64_t{16}); }, [&]() { return xa_air_m4b_seq_lpost_loop(f2, ro_fns, nullptr); });
  const auto f3 = xa_air_opt_l_inline_straight_mod(f2p);
  const auto f4 = [&]() -> AlVal {
    if ((!al_truthy(o2_p)) || (!al_truthy(xa_air_any_o2_non_size_p(f3)))) {
      return f3;
    } else if (xa_list_len(f3) >= int64_t{8}) {
      const auto f3a = xa_air_opt_r3_prop_len_ret_fns_data(
        xa_air_opt_r3_ipa_i32_pwf_fns_data(xa_air_opt_r3_inl_pwf_fns(f3), mod_data),
        mod_data
      );
      return xa_air_opt_r4_post_mod_data(
        xa_air_m4b_par_map_ord(f3a, al_sym("r2post"), nullptr, int64_t{16}),
        mod_data
      );
    } else {
      return xa_air_opt_r2_post_mod_data(f3, mod_data);
    }
  }();
  const auto f5 = xa_air_m4b_wproof_pre_ipa(f4, nullptr);
  const auto priv_p = xa_air_v_has_attr_p(xa_air_mod_attrs(hmod1), "privileged");
  const auto lfns = xa_air_l_fix_effects_opts(f5, priv_p);
  return al_cons(xa_air_mk_mod(xa_air_mod_name(hmod1), mod_data, lfns, xa_air_mod_attrs(hmod1)), bclo_tbl);
}

