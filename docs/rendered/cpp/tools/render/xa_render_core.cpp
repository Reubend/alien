// [Alien pure view (cpp) | 202 fns, 0 structs | 7 effectful]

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
template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;
    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);
  } else { (void)c; (void)idx; return AlVal(d); }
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
template <typename C> inline std::string al_string_join(const C& xs, const std::string& sep) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; bool first = true;
    for (const auto& s : xs) { if (!first) out += sep; first = false; out += al_str(s); }
    return out;
  } else { (void)xs; (void)sep; return {}; }
}
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline int64_t al_bytes_skip_ws(const std::string& s, int64_t i) {
  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {
    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);
    if (c == 32 || c == 9 || c == 10 || c == 13) ++i; else break;
  }
  return i;
}
inline int64_t al_bytes_scan_atom(const std::string& s, int64_t i) {
  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {
    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);
    if (c <= 32 || c == '(' || c == ')' || c == '"' || c == ';') break;
    ++i;
  }
  return i;
}
inline int64_t al_bytes_u32_at(const std::string& s, int64_t i) {
  if (i < 0 || static_cast<std::size_t>(i) + 4 > s.size()) return 0;
  const auto k = static_cast<std::size_t>(i);
  return static_cast<int64_t>(static_cast<uint32_t>(static_cast<unsigned char>(s[k])) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 1])) << 8) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 2])) << 16) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 3])) << 24));
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline AlVal al_write_stdout(const std::string&) { return nullptr; }
inline AlVal al_print_err(const AlVal&) { return nullptr; }
inline int64_t al_sys_time_ns() { return 0; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }
inline int64_t al_sys_unlink(const std::string&) { return 0; }

/// Shared type aliases for common renderer containers and pure higher-order callbacks.
using XarStrList = std::vector<std::string>;

using XarStrSet = std::unordered_map<std::string, bool>;

using XarStrMap = std::unordered_map<std::string, std::string>;

using XarParseRes = std::pair<bool, AlVal>;

template <typename A = AlVal, typename B = AlVal>
using XarMapFn = std::function<B(A)>;

template <typename A = AlVal>
using XarPred = std::function<bool(A)>;

[[nodiscard]] AlVal xar_find_non_ascii_tail(auto s, auto i, auto n);
[[nodiscard]] bool xar_t11_synth_def_p(auto form);
[[nodiscard]] AlVal xar_t11_src_view(auto form);
[[nodiscard]] AlVal xar_t11_src_view_list(auto xs, auto acc);
[[nodiscard]] AlVal xar_t11_helper_op(std::string nm);
[[nodiscard]] AlVal xar_vl(auto x);
[[nodiscard]] AlVal xar_sanitize_ident(auto raw, auto lang, auto kw);
[[nodiscard]] AlVal xar_top_slash_sym_p(auto raw, auto kw);
[[nodiscard]] AlVal xar_sanitize_ident_base(auto raw, auto lang, auto kw);
[[nodiscard]] AlVal xar_lookup_pascal(auto raw, auto stbl, auto kw);
[[nodiscard]] AlVal xar_env_kw(std::vector<AlVal> env);
[[nodiscard]] AlVal xar_env_curmod(std::vector<AlVal> env);
[[nodiscard]] AlVal xar_env_aliases(std::vector<AlVal> env);
[[nodiscard]] AlVal xar_env_unqual(std::vector<AlVal> env);
template <typename K = AlVal, typename V = AlVal>
[[nodiscard]] std::unordered_map<K, V> xar_merge_map(std::unordered_map<K, V> m, std::unordered_map<K, V> extra);
template <typename K = AlVal, typename V = AlVal>
[[nodiscard]] std::unordered_map<K, V> xar_merge_keys(std::unordered_map<K, V> m, std::unordered_map<K, V> extra, std::vector<K> ks);
[[nodiscard]] AlMap xar_stbl_kw(auto stbl, std::string lang);
[[nodiscard]] bool xar_t18c_bor_head_p(auto s);
[[nodiscard]] std::string xar_wrap_cons_chain(std::string open, std::string sep, std::string close, XarStrList heads, std::string tail_s);

/// Hygienic 3-way language dispatch (evaluates lang once): py | js/ts | rust.
// macro
[[nodiscard]] AlVal xar_lang_case(auto lang, auto py_expr, auto js_expr, auto rs_expr) {
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(sexp(al_sym("lang#"), al_unquote(lang))),
    sexp(
      al_sym("if"),
      sexp(al_sym("equal"), al_sym("lang#"), "py"),
      al_unquote(py_expr),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("equal"), al_sym("lang#"), "js"),
          sexp(al_sym("equal"), al_sym("lang#"), "ts")
        ),
        al_unquote(js_expr),
        al_unquote(rs_expr)
      )
    )
  ));
}

/// Discovered pure macro (via alien-fmt --discover-macros)
/// Two-way string-equality shorthand used across dispatch checks to avoid repeating `equal`.
// macro
[[nodiscard]] AlVal xar_str_eq2(auto x, auto a, auto b) {
  return al_quasiquote(sexp(
    al_sym("or"),
    sexp(al_sym("equal"), al_unquote(x), al_unquote(a)),
    sexp(al_sym("equal"), al_unquote(x), al_unquote(b))
  ));
}

/// Flush the pending source span [seg, i) of a byte-slicing scanner onto its reversed output list.
// macro
[[nodiscard]] AlVal xar_core_m_flush(auto s, auto seg, auto i, auto acc) {
  return al_quasiquote(sexp(
    al_sym("if"),
    sexp(al_sym("fx>"), al_unquote(i), al_unquote(seg)),
    sexp(
      al_sym("cons"),
      sexp(al_sym("sub"), al_unquote(s), al_unquote(seg), al_unquote(i)),
      al_unquote(acc)
    ),
    al_unquote(acc)
  ));
}

/// Hygienic multi-substring assertion helper (evaluates hay once).
// macro
[[nodiscard]] AlVal xar_has_all_in(auto h, const std::vector<AlVal>& needles) {
  if (al_list_empty(needles)) {
    return al_quasiquote(sexp(al_sym("not"), nullptr));
  } else if (al_list_empty(al_tail(needles))) {
    return al_quasiquote(sexp(al_sym("xar-str-contains-p"), al_unquote(h), al_unquote(al_head(needles))));
  } else {
    return al_quasiquote(sexp(
      al_sym("and"),
      sexp(al_sym("xar-str-contains-p"), al_unquote(h), al_unquote(al_head(needles))),
      sexp(al_sym("xar-has-all-in"), al_unquote(h), al_unquote_splice(al_tail(needles)))
    ));
  }
}

/// Evaluate the haystack once and assert that every listed substring appears in it.
// macro
[[nodiscard]] AlVal xar_has_all(auto hay, const std::vector<AlVal>& needles) {
  if (al_list_empty(needles)) {
    return al_quasiquote(sexp(al_sym("progn"), al_unquote(hay), sexp(al_sym("not"), nullptr)));
  } else {
    return al_quasiquote(sexp(
      al_sym("let"),
      sexp(sexp(al_sym("h#"), al_unquote(hay))),
      sexp(al_sym("xar-has-all-in"), al_sym("h#"), al_unquote_splice(needles))
    ));
  }
}

/// Self-test parse-and-report wrapper (single-eval, 0-body safe).
// macro
[[nodiscard]] AlVal xar_with_parsed(auto label, auto forms_var, auto src_expr, const std::vector<AlVal>& body) {
  const auto bforms = al_if(al_list_empty(body), [&]() { return al_list(nullptr); }, [&]() { return body; });
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(
      sexp(al_sym("lbl#"), al_unquote(label)),
      sexp(al_sym("pres#"), sexp(al_sym("xar-parse-lisp"), al_unquote(src_expr)))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("null"), sexp(al_sym("car"), al_sym("pres#"))),
      sexp(
        al_sym("xar-st-report"),
        al_sym("lbl#"),
        nullptr,
        sexp(al_sym("cdr"), al_sym("pres#"))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_unquote(forms_var), sexp(al_sym("cdr"), al_sym("pres#")))),
        al_unquote_splice(bforms)
      )
    )
  ));
}

/// Write rendered py/js to temp dir, validate with python3/node, unlink, run body.
// macro
[[nodiscard]] AlVal xar_with_py_js_check(auto td, auto stem, auto py_out, auto js_out, auto py_ok, auto py_err, auto js_ok, auto js_err, const std::vector<AlVal>& body) {
  const auto bforms = al_if(al_list_empty(body), [&]() { return al_list(nullptr); }, [&]() { return body; });
  return al_quasiquote(sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("td#"), al_unquote(td)),
      sexp(al_sym("stem#"), al_unquote(stem)),
      sexp(al_sym("pyo#"), al_unquote(py_out)),
      sexp(al_sym("jso#"), al_unquote(js_out)),
      sexp(
        al_sym("pyp#"),
        sexp(
          al_sym("xar-path-join"),
          al_sym("td#"),
          sexp(al_sym("cat"), al_sym("stem#"), ".py")
        )
      ),
      sexp(
        al_sym("jsp#"),
        sexp(
          al_sym("xar-path-join"),
          al_sym("td#"),
          sexp(al_sym("cat"), al_sym("stem#"), ".js")
        )
      )
    ),
    sexp(
      al_sym("progn"),
      sexp(al_sym("write-file"), al_sym("pyp#"), al_sym("pyo#")),
      sexp(al_sym("write-file"), al_sym("jsp#"), al_sym("jso#")),
      sexp(
        al_sym("bind"),
        sexp(al_unquote(py_ok), al_unquote(py_err)),
        sexp(al_sym("xar-validate-py"), al_sym("pyp#")),
        sexp(
          al_sym("bind"),
          sexp(al_unquote(js_ok), al_unquote(js_err)),
          sexp(al_sym("xar-validate-js"), al_sym("jsp#")),
          sexp(
            al_sym("progn"),
            sexp(al_sym("xar-safe-unlink"), al_sym("pyp#")),
            sexp(al_sym("xar-safe-unlink"), al_sym("jsp#")),
            al_unquote_splice(bforms)
          )
        )
      )
    )
  ));
}

/// Write rendered output bytes directly to stdout (fd 1) without appending an extraneous trailing newline.
// effects: !io
[[nodiscard]] AlVal xar_write_stdout(std::string s) {
  if (al_len(s) == int64_t{0}) {
    return nullptr;
  } else {
    return al_write_stdout(s);
  }
}

/// Write a diagnostic directly to stderr (fd 2), never falling back to stdout.
// effects: !io
[[nodiscard]] AlVal xar_write_stderr(std::string s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return nullptr;
  } else if (al_at(s, int64_t{-1}) == int64_t{10}) {
    return al_print_err(al_sub(s, int64_t{0}, al_fx_sub(n, int64_t{1})));
  } else {
    return al_print_err(s);
  }
}

/// Emit a prefixed `alien-render: error:` message to stderr and return CLI exit code 1.
// effects: (!io !fs)
[[nodiscard]] int64_t xar_err(std::string msg) {
  (void)(xar_write_stderr(al_cat("alien-render: error: ", msg, "\n")));
  return int64_t{1};
}

/// Tail-recursive `rev-append` prepending reversed list elements onto an existing tail without stack
/// growth.
template <typename A = AlVal>
[[nodiscard]] AlVal xar_rev_append(std::vector<A> rxs, auto tail) {
  if (al_list_empty(rxs)) {
    return tail;
  } else {
    return xar_rev_append(al_tail(rxs), al_cons(al_head(rxs), tail));
  }
}

/// Tail-recursive list concatenation built on `xar-rev-append` for pure-by-default stack safety.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xar_append_fast(std::vector<A> xs, std::vector<A> ys) {
  return xar_rev_append(al_reverse(xs), ys);
}

/// Tail-recursively apply a pure transform function to every element of a list.
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] std::vector<B> xar_map_list_loop(std::vector<A> xs, XarMapFn<A, B> f, std::vector<B> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else {
    return xar_map_list_loop(al_tail(xs), f, al_cons(f(al_head(xs)), acc));
  }
}

/// Map a pure checked function over a list preserving element order.
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] std::vector<B> xar_map_list(std::vector<A> xs, XarMapFn<A, B> f) {
  return xar_map_list_loop(xs, f, {});
}

/// Check whether a pure predicate holds for every element of a list.
template <typename A = AlVal>
[[nodiscard]] bool xar_all_p(std::vector<A> xs, XarPred<A> pred) {
  if (al_list_empty(xs)) {
    return true;
  } else if (al_truthy(pred(al_head(xs)))) {
    return xar_all_p(al_tail(xs), pred);
  } else {
    return false;
  }
}

/// Tail-recursive accumulator keeping only the list elements a pure predicate accepts.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xar_filter_loop(std::vector<A> xs, XarPred<A> pred, std::vector<A> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(xs)) {
    return xar_filter_loop(
      al_tail(xs),
      pred,
      al_if(al_truthy(pred(al_head(xs))), [&]() { return al_cons(al_head(xs), acc); }, [&]() { return acc; })
    );
  } else {
    return al_reverse(acc);
  }
}

/// Keep the elements of a list a pure predicate accepts, preserving order and tolerating a dotted tail.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xar_filter(std::vector<A> xs, XarPred<A> pred) {
  return xar_filter_loop(xs, pred, {});
}

/// Tail-recursive accumulator measuring a proper list's length, returning -1 if a dotted tail is
/// encountered.
[[nodiscard]] AlVal xar_proper_list_len_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (al_is_pair(xs)) {
    return xar_proper_list_len_loop(al_tail(xs), al_fx_add(acc, int64_t{1}));
  } else {
    return int64_t{-1};
  }
}

/// Return the length of a proper list, or -1 for improper/dotted lists.
[[nodiscard]] AlVal xar_proper_list_len(auto xs) {
  return xar_proper_list_len_loop(xs, int64_t{0});
}

/// Predicate checking that a value is nil or a nil-terminated proper list.
[[nodiscard]] AlVal xar_proper_list_p(auto xs) {
  return (xar_proper_list_len(xs) >= int64_t{0});
}

/// Tail-recursively collect the proper-list prefix of a possibly dotted list.
// local
[[nodiscard]] AlVal xar_proper_prefix_loop(auto xs, auto acc) {
  if (al_is_pair(xs)) {
    return xar_proper_prefix_loop(al_tail(xs), al_cons(al_head(xs), acc));
  } else {
    return al_reverse(acc);
  }
}

/// Return the proper-list prefix of a possibly dotted list (preserving proper lists without allocation).
[[nodiscard]] AlVal xar_proper_prefix(auto xs) {
  if (al_truthy(xar_proper_list_p(xs))) {
    return xs;
  } else {
    return xar_proper_prefix_loop(xs, nullptr);
  }
}

/// Compute non-negative elapsed milliseconds since a monotonic nanosecond timestamp.
// effects: !io
[[nodiscard]] AlVal xar_ms_since(auto t0) {
  const auto dt = (al_sys_time_ns() - t0);
  if (dt < int64_t{0}) {
    return int64_t{0};
  } else {
    return al_div(dt, int64_t{1000000});
  }
}

/// Format a nanosecond duration as rounded milliseconds with one decimal digit (e.g. `12.3`).
[[nodiscard]] AlVal xar_format_ms(auto dt_ns) {
  const auto safe_dt = al_if((dt_ns < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return dt_ns; });
  const auto tenths = al_div((safe_dt + int64_t{50000}), int64_t{100000});
  const auto whole = al_div(tenths, int64_t{10});
  const auto frac = al_mod(tenths, int64_t{10});
  return al_cat(al_str(whole), ".", al_str(frac));
}

/// Return true if a path exists on disk and is not a directory.
// effects: !fs-ro
[[nodiscard]] AlVal xar_regular_file_p(auto path) {
  const auto st = al_sys_stat(path);
  return ((!al_is_null(st)) && (!(al_truthy(al_nth(int64_t{3}, st)))));
}

/// Return true if a path exists on disk and is a regular file (S_IFREG), failing closed on stat errors (ELOOP/EACCES).
// effects: (!fs-ro !try)
[[nodiscard]] bool xar_try_regular_file_p(std::string path) {
  const auto r = al_try([=]() -> AlVal {
    return al_sys_stat(path);
  });
  if (!(al_is_vec(r) && al_eq(al_at_c<0>(r), al_sym("ok")))) {
    return false;
  } else {
    const auto st = al_at_c<1>(r);
    return ((!al_is_null(st)) &&
      (!(al_truthy(al_nth(int64_t{3}, st)))) &&
      ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768}));
  }
}

/// Unlink a temporary file only if the path is non-nil and refers to an existing regular file.
// effects: !fs
[[nodiscard]] AlVal xar_safe_unlink(auto path) {
  if ((!al_is_null(path)) && al_truthy(xar_regular_file_p(path))) {
    return al_sys_unlink(path);
  } else {
    return nullptr;
  }
}

/// Join a directory prefix and child path with `/`, avoiding duplicate slashes.
[[nodiscard]] std::string xar_path_join(std::string dir, std::string name) {
  if (al_len(dir) == int64_t{0}) {
    return name;
  } else if (al_at(dir, al_fx_sub(al_len(dir), int64_t{1})) == int64_t{47}) {
    return al_cat(dir, name);
  } else {
    return al_cat(dir, "/", name);
  }
}

/// Tail-recursively count newline bytes in a buffer using SSE2 `bytes-find-byte`.
[[nodiscard]] int64_t xar_count_lines_loop(std::string s, int64_t i, int64_t n, int64_t acc) {
  const auto hit = al_bytes_find_byte(s, i, int64_t{10});
  if (hit < int64_t{0}) {
    return acc;
  } else {
    return xar_count_lines_loop(s, al_fx_add(hit, int64_t{1}), n, al_fx_add(acc, int64_t{1}));
  }
}

/// Count logical lines in a rendered source string, counting a final unterminated line as one.
[[nodiscard]] int64_t xar_count_lines(std::string s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return int64_t{0};
  } else {
    const auto nls = xar_count_lines_loop(s, int64_t{0}, n, int64_t{0});
    if (al_at(s, al_fx_sub(n, int64_t{1})) == int64_t{10}) {
      return nls;
    } else {
      return al_fx_add(nls, int64_t{1});
    }
  }
}

/// Return true if a haystack byte string contains the given substring.
[[nodiscard]] bool xar_str_contains_p(std::string hay, std::string needle) {
  if (al_len(needle) == int64_t{0}) {
    return true;
  } else {
    return (al_string_find(hay, needle, int64_t{0}) >= int64_t{0});
  }
}

/// Build a run of spaces in 8-space chunks for deep indentation levels beyond the precomputed cache.
[[nodiscard]] std::string xar_spaces_loop(int64_t n, XarStrList acc) {
  if (n <= int64_t{0}) {
    return al_bytes_concat(acc);
  } else if (n >= int64_t{8}) {
    return xar_spaces_loop(al_fx_sub(n, int64_t{8}), al_cons("        ", acc));
  } else {
    return xar_spaces_loop(al_fx_sub(n, int64_t{1}), al_cons(" ", acc));
  }
}

/// Return 4-space indentation for Python and Rust output, fast-pathing depths 0..6 and capping at 256 levels.
[[nodiscard]] std::string xar_indent(int64_t lvl) {
  const auto clvl = ((lvl > int64_t{256}) ? int64_t{256} : lvl);
  const auto xar_case_k = clvl;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      {
        return "";
      }
      case int64_t{1}:
      {
        return "    ";
      }
      case int64_t{2}:
      {
        return "        ";
      }
      case int64_t{3}:
      {
        return "            ";
      }
      case int64_t{4}:
      {
        return "                ";
      }
      case int64_t{5}:
      {
        return "                    ";
      }
      case int64_t{6}:
      {
        return "                        ";
      }
      default: break;
    }
  }
  return xar_spaces_loop(al_fx_mul(clvl, int64_t{4}), {});
}

/// Return 2-space indentation for JS/TS output, fast-pathing depths 0..6 and capping at 256 levels.
[[nodiscard]] std::string xar_indent2(int64_t lvl) {
  const auto clvl = ((lvl > int64_t{256}) ? int64_t{256} : lvl);
  const auto xar_case_k = clvl;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      {
        return "";
      }
      case int64_t{1}:
      {
        return "  ";
      }
      case int64_t{2}:
      {
        return "    ";
      }
      case int64_t{3}:
      {
        return "      ";
      }
      case int64_t{4}:
      {
        return "        ";
      }
      case int64_t{5}:
      {
        return "          ";
      }
      case int64_t{6}:
      {
        return "            ";
      }
      default: break;
    }
  }
  return xar_spaces_loop(al_fx_mul(clvl, int64_t{2}), {});
}

/// Select 2-space indentation for JS/TS and 4-space indentation for Python/Rust.
[[nodiscard]] std::string xar_lang_indent(std::string lang, int64_t lvl) {
  if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
    return xar_indent2(lvl);
  } else {
    return xar_indent(lvl);
  }
}

/// Return one indentation step string for any supported human target language.
[[nodiscard]] std::string xar_lang_unit(std::string lang) {
  if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
    return "  ";
  } else if (al_equal(lang, "go")) {
    return "\t";
  } else {
    return "    ";
  }
}

/// Tail-recursively prepend PAD after every non-trailing newline that is not followed by another newline.
[[nodiscard]] std::string xar_indent_cont_loop(std::string s, int64_t i, int64_t n, std::string pad, int64_t seg, XarStrList acc) {
  const auto pos = al_string_find(s, "\n", i);
  if (pos < int64_t{0}) {
    return al_bytes_concat(al_reverse(xar_core_m_flush(s, seg, n, acc)));
  } else {
    const auto nxt = al_fx_add(pos, int64_t{1});
    if ((nxt >= n) || (al_at(s, nxt) == int64_t{10})) {
      return xar_indent_cont_loop(s, nxt, n, pad, nxt, al_cons(al_sub(s, seg, nxt), acc));
    } else {
      return xar_indent_cont_loop(
        s,
        nxt,
        n,
        pad,
        nxt,
        al_cons(pad, al_cons(al_sub(s, seg, nxt), acc))
      );
    }
  }
}

/// Align continuation lines (lines 2..N) of a multi-line expression string S to indent prefix PAD.
[[nodiscard]] std::string xar_indent_cont(std::string s, std::string pad) {
  if ((al_len(pad) == int64_t{0}) || (al_string_find(s, "\n", int64_t{0}) < int64_t{0})) {
    return s;
  } else {
    return xar_indent_cont_loop(s, int64_t{0}, al_len(s), pad, int64_t{0}, {});
  }
}

/// Tail-recursively prepend elements of REVS in reverse order onto TAIL.
[[nodiscard]] XarStrList xar_chain_rev_append(XarStrList revs, XarStrList tail) {
  if (al_list_empty(revs)) {
    return tail;
  } else {
    return xar_chain_rev_append(al_tail(revs), al_cons(al_head(revs), tail));
  }
}

/// Return DEPTH copies of LANG's indent unit, capped at CAP units to prevent O(N^2) space DoS.
[[nodiscard]] std::string xar_chain_pad(std::string lang, int64_t depth, int64_t cap) {
  const auto d = ((depth > cap) ? cap : depth);
  if (d <= int64_t{0}) {
    return "";
  } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
    return xar_spaces_loop(al_fx_mul(d, int64_t{2}), {});
  } else if (al_equal(lang, "cpp")) {
    return xar_spaces_loop(al_fx_mul(d, int64_t{2}), {});
  } else {
    return xar_spaces_loop(al_fx_mul(d, int64_t{4}), {});
  }
}

/// Format one inline candidate for a chained `and`/`or`/conditional frame around ACC.
// local
[[nodiscard]] std::string xar_andor_frame_inline(auto kind, std::string a, std::string b, std::string acc, std::string lang) {
  if (al_eq(kind, al_sym("bool"))) {
    return al_cat("(", a, " ", b, " ", acc, ")");
  } else if (al_eq(kind, al_sym("or-fn"))) {
    return al_cat("al_or(", a, ", ", b, acc, ")");
  } else if (al_eq(kind, al_sym("and"))) {
    return xar_lang_case(
      lang,
      al_cat("(", acc, " if ", a, " else ", b, ")"),
      al_cat("(", a, " ? ", acc, " : ", b, ")"),
      al_cat("(if ", a, " { ", acc, " } else { ", b, " })")
    );
  } else {
    return xar_lang_case(
      lang,
      al_cat("(", b, " if ", a, " else ", acc, ")"),
      al_cat("(", a, " ? ", b, " : ", acc, ")"),
      al_cat("(if ", a, " { ", b, " } else { ", acc, " })")
    );
  }
}

/// Build multiline prefix, suffix, and next indent depth for one outer `and`/`or`/conditional frame.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_andor_frame_ml(auto kind, std::string a, std::string b, std::string lang, int64_t depth) {
  const auto is_js = xar_str_eq2(lang, "js", "ts");
  const auto p0 = xar_chain_pad(lang, depth, int64_t{200});
  const auto p1 = xar_chain_pad(lang, al_fx_add(depth, int64_t{1}), int64_t{200});
  const auto p2 = xar_chain_pad(lang, al_fx_add(depth, int64_t{2}), int64_t{200});
  if (al_eq(kind, al_sym("bool"))) {
    return std::make_tuple(al_cat("(\n", p1, xar_indent_cont(a, p1), " ", b, "\n", p1), al_cat("\n", p0, ")"), al_fx_add(depth, int64_t{1}));
  } else if (al_eq(kind, al_sym("or-fn"))) {
    return std::make_tuple(al_cat("al_or(\n", p1, xar_indent_cont(a, p1), ",\n", p1, b), al_cat("\n", p0, ")"), al_fx_add(depth, int64_t{1}));
  } else if (al_eq(kind, al_sym("and"))) {
    return xar_lang_case(
      lang,
      al_values(al_cat("(\n", p1), al_cat("\n", p1, "if ", xar_indent_cont(a, p1), "\n", p1, "else ", xar_indent_cont(b, p1), "\n", p0, ")"), al_fx_add(depth, int64_t{1})),
      al_values(al_cat("(\n", p1, xar_indent_cont(a, p1), "\n", p2, "? "), al_cat("\n", p2, ": ", xar_indent_cont(b, p2), "\n", p0, ")"), al_fx_add(depth, int64_t{2})),
      al_values(al_cat("if ", xar_indent_cont(a, p1), " {\n", p1), al_cat("\n", p0, "} else {\n", p1, xar_indent_cont(b, p1), "\n", p0, "}"), al_fx_add(depth, int64_t{1}))
    );
  } else {
    return xar_lang_case(
      lang,
      al_values(al_cat("(\n", p1, xar_indent_cont(b, p1), "\n", p1, "if ", xar_indent_cont(a, p1), "\n", p1, "else "), al_cat("\n", p0, ")"), al_fx_add(depth, int64_t{1})),
      al_values(al_cat("(\n", p1, xar_indent_cont(a, p1), "\n", p2, "? ", xar_indent_cont(b, p2), "\n", p2, ": "), al_cat("\n", p0, ")"), al_fx_add(depth, int64_t{2})),
      al_values(al_cat("if ", xar_indent_cont(a, p1), " {\n", p1, xar_indent_cont(b, p1), "\n", p0, "} else {\n", p1), al_cat("\n", p0, "}"), al_if(al_truthy(is_js), [&]() { return al_fx_add(depth, int64_t{2}); }, [&]() { return al_fx_add(depth, int64_t{1}); }))
    );
  }
}

/// Assemble outer multiline `and`/`or`/conditional frames in O(N) with a single `bytes-concat`.
// local
[[nodiscard]] std::string xar_andor_chain_ml(auto frames, std::string acc, std::string lang, int64_t depth, XarStrList rev_pfxs, XarStrList sfxs) {
  if (al_is_null(frames)) {
    const auto mid = xar_indent_cont(acc, xar_chain_pad(lang, depth, int64_t{200}));
    return al_bytes_concat(xar_chain_rev_append(rev_pfxs, al_cons(mid, sfxs)));
  } else {
    const auto fr = al_head(frames);
    const auto [pfx, sfx, nxt_d] = xar_andor_frame_ml(al_at_c<0>(fr), al_at_c<1>(fr), al_at_c<2>(fr), lang, depth);
    return xar_andor_chain_ml(
      al_tail(frames),
      acc,
      lang,
      nxt_d,
      al_cons(pfx, rev_pfxs),
      al_cons(sfx, sfxs)
    );
  }
}

/// Fold inner `and`/`or`/conditional frames inline while <= 96 chars with no newline, then assemble outer frames in O(N).
[[nodiscard]] std::string xar_andor_chain(auto frames, std::string acc, std::string lang) {
  if (al_is_null(frames)) {
    return acc;
  } else {
    const auto fr = al_head(frames);
    const auto can_in = ((al_len(acc) <= int64_t{96}) && (al_string_find(acc, "\n", int64_t{0}) < int64_t{0}));
    const auto inline_ = al_if(al_truthy(can_in), [&]() { return xar_andor_frame_inline(al_at_c<0>(fr), al_at_c<1>(fr), al_at_c<2>(fr), acc, lang); }, [&]() { return ""; });
    if (al_truthy(can_in) &&
      (al_len(inline_) <= int64_t{96}) &&
      (al_string_find(inline_, "\n", int64_t{0}) < int64_t{0})) {
      return xar_andor_chain(al_tail(frames), inline_, lang);
    } else {
      return xar_andor_chain_ml(al_reverse(frames), acc, lang, int64_t{0}, {}, {});
    }
  }
}

/// Assemble outer multiline Python IIFE lambda frames in O(N) with a single `bytes-concat`, capping at 512 4-space units.
// local
[[nodiscard]] std::string xar_py_iife_chain_ml(auto frames, std::string acc, int64_t depth, XarStrList rev_pfxs, XarStrList sfxs) {
  if (al_is_null(frames)) {
    const auto mid = xar_indent_cont(acc, xar_chain_pad("py", depth, int64_t{512}));
    return al_bytes_concat(xar_chain_rev_append(rev_pfxs, al_cons(mid, sfxs)));
  } else {
    const auto fr = al_head(frames);
    const auto ps_s = al_at_c<0>(fr);
    const auto arg_s = al_at_c<1>(fr);
    const auto p0 = xar_chain_pad("py", depth, int64_t{512});
    const auto p1 = xar_chain_pad("py", al_fx_add(depth, int64_t{1}), int64_t{512});
    const auto p2 = xar_chain_pad("py", al_fx_add(depth, int64_t{2}), int64_t{512});
    const auto pfx = al_cat("(\n", p1, "lambda ", ps_s, ":\n", p2);
    const auto sfx = al_cat("\n", p0, ")(", xar_indent_cont(arg_s, p1), ")");
    return xar_py_iife_chain_ml(
      al_tail(frames),
      acc,
      al_fx_add(depth, int64_t{2}),
      al_cons(pfx, rev_pfxs),
      al_cons(sfx, sfxs)
    );
  }
}

/// Fold Python expression-mode IIFE lambda frames inline while <= 96 chars with no newline, then assemble in O(N).
[[nodiscard]] std::string xar_py_iife_chain(auto frames, std::string acc) {
  if (al_is_null(frames)) {
    return acc;
  } else {
    const auto fr = al_head(frames);
    const auto ps_s = al_at_c<0>(fr);
    const auto arg_s = al_at_c<1>(fr);
    const auto can_in = ((al_len(acc) <= int64_t{96}) && (al_string_find(acc, "\n", int64_t{0}) < int64_t{0}));
    const auto inline_ = al_if(al_truthy(can_in), [&]() { return al_cat("(lambda ", ps_s, ": ", acc, ")(", arg_s, ")"); }, [&]() { return ""; });
    if (al_truthy(can_in) &&
      (al_len(inline_) <= int64_t{96}) &&
      (al_string_find(inline_, "\n", int64_t{0}) < int64_t{0})) {
      return xar_py_iife_chain(al_tail(frames), inline_);
    } else {
      return xar_py_iife_chain_ml(al_reverse(frames), acc, int64_t{0}, {}, {});
    }
  }
}

/// Check whether a sequence of rendered items contains any newline or exceeds LIMIT columns on one line.
[[nodiscard]] bool xar_list_needs_wrap_p(XarStrList items, int64_t total, int64_t limit) {
  if (al_list_empty(items)) {
    return (total > limit);
  } else {
    const auto it = al_head(items);
    if (al_string_find(it, "\n", int64_t{0}) >= int64_t{0}) {
      return true;
    } else {
      const auto next_tot = al_fx_add(total, al_fx_add(al_len(it), (al_list_empty(al_tail(items)) ? int64_t{0} : int64_t{2})));
      if (next_tot > limit) {
        return true;
      } else {
        return xar_list_needs_wrap_p(al_tail(items), next_tot, limit);
      }
    }
  }
}

/// Render wrapped delimited items one per indented line, optionally omitting the trailing comma on the last item.
[[nodiscard]] std::string xar_fmt_delim_items_loop(XarStrList items, std::string unit, bool trail, XarStrList acc) {
  if (al_list_empty(items)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto it = xar_indent_cont(al_head(items), unit);
    const auto rem = al_tail(items);
    const auto end_s = (((!al_list_empty(rem)) || trail) ? ",\n" : "\n");
    return xar_fmt_delim_items_loop(rem, unit, trail, al_cons(al_cat(unit, it, end_s), acc));
  }
}

/// Return true when any rendered item exceeds `cap` bytes (preventing O(D^3) repeated indentation on deep trees).
// local
[[nodiscard]] bool xar_any_item_over_p(XarStrList items, int64_t cap) {
  if (al_list_empty(items)) {
    return false;
  } else if (al_len(al_head(items)) > cap) {
    return true;
  } else {
    return xar_any_item_over_p(al_tail(items), cap);
  }
}

/// Format OPEN + ITEMS + CLOSE inline when short and single-line, or wrapped across indented lines when long.
[[nodiscard]] std::string xar_fmt_delim(std::string open, std::string close, XarStrList items, std::string unit, bool trail, int64_t limit) {
  if (al_list_empty(items)) {
    return al_cat(open, close);
  } else if (al_list_empty(al_tail(items)) &&
    (al_string_find(al_head(items), "\n", int64_t{0}) < int64_t{0})) {
    return al_cat(open, al_head(items), close);
  } else if (xar_any_item_over_p(items, int64_t{8192})) {
    return al_cat(open, al_string_join(items, ", "), close);
  } else if (xar_list_needs_wrap_p(items, al_fx_add(al_len(open), al_len(close)), limit)) {
    return al_cat(open, "\n", xar_fmt_delim_items_loop(items, unit, trail, {}), close);
  } else {
    return al_cat(open, al_string_join(items, ", "), close);
  }
}

/// Scan bytes of a rendered token to reject whitespace, commas, semicolons, and bracket delimiters.
// local
[[nodiscard]] bool xar_simple_scalar_atom_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto cc = al_at(s, i);
    if ((cc == int64_t{10}) ||
      (cc == int64_t{13}) ||
      (cc == int64_t{9}) ||
      (cc == int64_t{32}) ||
      (cc == int64_t{40}) ||
      (cc == int64_t{41}) ||
      (cc == int64_t{44}) ||
      (cc == int64_t{59}) ||
      (cc == int64_t{91}) ||
      (cc == int64_t{93}) ||
      (cc == int64_t{123}) ||
      (cc == int64_t{125})) {
      return false;
    } else {
      return xar_simple_scalar_atom_loop(s, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// True when S is a short (1..24 byte), single-line scalar token free of delimiters and whitespace.
[[nodiscard]] bool xar_simple_scalar_atom_p(std::string s) {
  const auto n = al_len(s);
  return ((n > int64_t{0}) && (n <= int64_t{24}) && xar_simple_scalar_atom_loop(s, int64_t{0}, n));
}

/// True when every rendered item in ITEMS satisfies `xar-simple-scalar-atom-p`.
// local
[[nodiscard]] bool xar_all_simple_scalar_atoms_p(XarStrList items) {
  if (al_list_empty(items)) {
    return true;
  } else if (xar_simple_scalar_atom_p(al_head(items))) {
    return xar_all_simple_scalar_atoms_p(al_tail(items));
  } else {
    return false;
  }
}

/// Pack short scalar items onto indented lines up to PLIM columns per line, preserving commas and trailing-comma policy.
// local
[[nodiscard]] std::string xar_fmt_delim_packed_loop(XarStrList items, std::string unit, bool trail, int64_t plim, int64_t ulen, XarStrList cur, int64_t cur_len, XarStrList lines) {
  if (al_list_empty(items)) {
    if (al_list_empty(cur)) {
      return al_bytes_concat(al_reverse(lines));
    } else {
      const auto last_line = al_cat(unit, al_string_join(al_reverse(cur), ", "), (trail ? ",\n" : "\n"));
      return al_bytes_concat(al_reverse(al_cons(last_line, lines)));
    }
  } else {
    const auto it = al_head(items);
    const auto rem = al_tail(items);
    const auto ilen = al_len(it);
    const auto comma_len = (((!al_list_empty(rem)) || trail) ? int64_t{1} : int64_t{0});
    if (al_list_empty(cur)) {
      return xar_fmt_delim_packed_loop(
        rem,
        unit,
        trail,
        plim,
        ulen,
        al_cons(it, nullptr),
        al_fx_add(ulen, ilen),
        lines
      );
    } else {
      const auto cand_len = al_fx_add(cur_len, al_fx_add(int64_t{2}, ilen));
      if (al_fx_add(cand_len, comma_len) <= plim) {
        return xar_fmt_delim_packed_loop(
          rem,
          unit,
          trail,
          plim,
          ulen,
          al_cons(it, cur),
          cand_len,
          lines
        );
      } else {
        const auto line = al_cat(unit, al_string_join(al_reverse(cur), ", "), ",\n");
        return xar_fmt_delim_packed_loop(
          rem,
          unit,
          trail,
          plim,
          ulen,
          al_cons(it, nullptr),
          al_fx_add(ulen, ilen),
          al_cons(line, lines)
        );
      }
    }
  }
}

/// Format OPEN + ITEMS + CLOSE like `xar-fmt-delim`, packing 4+ short scalar items onto compact wrapped lines.
[[nodiscard]] std::string xar_fmt_delim_packed(std::string open, std::string close, XarStrList items, std::string unit, bool trail, int64_t limit) {
  if (al_list_empty(items)) {
    return al_cat(open, close);
  } else if (al_list_empty(al_tail(items)) &&
    (al_string_find(al_head(items), "\n", int64_t{0}) < int64_t{0})) {
    return al_cat(open, al_head(items), close);
  } else if (xar_any_item_over_p(items, int64_t{8192})) {
    return al_cat(open, al_string_join(items, ", "), close);
  } else if (!(xar_list_needs_wrap_p(items, al_fx_add(al_len(open), al_len(close)), limit))) {
    return al_cat(open, al_string_join(items, ", "), close);
  } else if ((xar_proper_list_len(items) >= int64_t{4}) && xar_all_simple_scalar_atoms_p(items)) {
    const auto plim = ((limit > int64_t{80}) ? int64_t{80} : limit);
    return al_cat(open, "\n", xar_fmt_delim_packed_loop(items, unit, trail, plim, al_len(unit), {}, int64_t{0}, {}), close);
  } else {
    return al_cat(open, "\n", xar_fmt_delim_items_loop(items, unit, trail, {}), close);
  }
}

/// Render wrapped binary-operator operands with trailing OP and no newline before `)` so Go ASI, JS/TS, Rust, Python, and Erlang all parse cleanly.
[[nodiscard]] std::string xar_fmt_bin_chain_loop(XarStrList parts, std::string op, std::string unit, bool first, XarStrList acc) {
  if (al_list_empty(parts)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto it = xar_indent_cont(al_head(parts), unit);
    const auto rem = al_tail(parts);
    const auto pfx = al_if(first, [&]() { return "("; }, [&]() { return unit; });
    const auto end_s = al_if(al_list_empty(rem), [&]() { return ")"; }, [&]() { return al_cat(" ", op, "\n"); });
    return xar_fmt_bin_chain_loop(rem, op, unit, false, al_cons(al_cat(pfx, it, end_s), acc));
  }
}

/// Format an n-ary logical operator chain inline when short, or wrapped inside parens with trailing operators when long.
[[nodiscard]] std::string xar_fmt_bin_chain(XarStrList parts, std::string op, std::string unit, int64_t limit) {
  const auto sep = al_cat(" ", op, " ");
  const auto np = xar_proper_list_len(parts);
  const auto gaps = al_if((np > int64_t{1}), [&]() { return al_fx_sub(np, int64_t{1}); }, [&]() { return int64_t{0}; });
  if (!(xar_list_needs_wrap_p(parts, al_fx_add(int64_t{2}, al_fx_mul(al_len(op), gaps)), limit))) {
    return al_cat("(", al_string_join(parts, sep), ")");
  } else {
    return xar_fmt_bin_chain_loop(parts, op, unit, true, {});
  }
}

/// Scan string S for any newline occurring at delimiter depth 0 outside quoted string literals.
[[nodiscard]] bool xar_has_depth0_nl_loop(std::string s, int64_t i, int64_t n, int64_t depth, int64_t in_str, bool esc) {
  if (i >= n) {
    return false;
  } else {
    const auto cc = al_at(s, i);
    if (!(in_str == int64_t{0})) {
      if (esc) {
        return xar_has_depth0_nl_loop(s, al_fx_add(i, int64_t{1}), n, depth, in_str, false);
      } else if (cc == int64_t{92}) {
        return xar_has_depth0_nl_loop(s, al_fx_add(i, int64_t{1}), n, depth, in_str, true);
      } else if (cc == in_str) {
        return xar_has_depth0_nl_loop(s, al_fx_add(i, int64_t{1}), n, depth, int64_t{0}, false);
      } else {
        return xar_has_depth0_nl_loop(s, al_fx_add(i, int64_t{1}), n, depth, in_str, false);
      }
    } else if ((cc == int64_t{34}) || (cc == int64_t{39})) {
      return xar_has_depth0_nl_loop(s, al_fx_add(i, int64_t{1}), n, depth, cc, false);
    } else if ((cc == int64_t{40}) || (cc == int64_t{91}) || (cc == int64_t{123})) {
      return xar_has_depth0_nl_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(depth, int64_t{1}),
        int64_t{0},
        false
      );
    } else if ((cc == int64_t{41}) || (cc == int64_t{93}) || (cc == int64_t{125})) {
      return xar_has_depth0_nl_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_if((depth > int64_t{0}), [&]() { return al_fx_sub(depth, int64_t{1}); }, [&]() { return int64_t{0}; }),
        int64_t{0},
        false
      );
    } else if ((cc == int64_t{10}) && (depth == int64_t{0})) {
      return true;
    } else {
      return xar_has_depth0_nl_loop(s, al_fx_add(i, int64_t{1}), n, depth, int64_t{0}, false);
    }
  }
}

/// Parenthesize a multi-line Python condition whenever a newline occurs at delimiter depth 0 so `if`/`elif`/`case` headers stay syntax-valid.
[[nodiscard]] std::string xar_wrap_py_cond(std::string c) {
  if (al_string_find(c, "\n", int64_t{0}) < int64_t{0}) {
    return c;
  } else if (xar_has_depth0_nl_loop(c, int64_t{0}, al_len(c), int64_t{0}, int64_t{0}, false)) {
    return al_cat("(\n    ", xar_indent_cont(c, "    "), "\n)");
  } else {
    return c;
  }
}

/// Convert a 0..15 nibble into its lowercase ASCII hexadecimal byte.
[[nodiscard]] std::string xar_hex_nibble(int64_t v) {
  if (v < int64_t{10}) {
    return al_bytes_byte(al_fx_add(int64_t{48}, v));
  } else {
    return al_bytes_byte(al_fx_add(int64_t{87}, v));
  }
}

/// Escape quotes, backslashes, and ASCII control bytes for double-quoted target string literals.
[[nodiscard]] std::string xar_escape_ctrl(int64_t cc) {
  const auto xar_case_k = cc;
  switch (al_int(xar_case_k)) {
    case int64_t{10}:
    {
      return "\\n";
    }
    case int64_t{13}:
    {
      return "\\r";
    }
    case int64_t{9}:
    {
      return "\\t";
    }
    case int64_t{34}:
    {
      return "\\\"";
    }
    case int64_t{92}:
    {
      return "\\\\";
    }
    default: {
      return al_cat("\\x", xar_hex_nibble((al_shr(cc, int64_t{4}) & int64_t{15})), xar_hex_nibble((cc & int64_t{15})));
    }
  }
}

/// Tail-recursively slice and escape a byte string into a double-quoted host string literal.
[[nodiscard]] std::string xar_escape_str_loop(std::string s, int64_t i, int64_t n, int64_t seg, XarStrList acc) {
  if (i >= n) {
    const auto acc2 = xar_core_m_flush(s, seg, i, acc);
    return al_bytes_concat(al_cons("\"", al_reverse(al_cons("\"", acc2))));
  } else {
    const auto cc = al_at(s, i);
    if ((cc == int64_t{34}) || (cc == int64_t{92}) || (cc < int64_t{32}) || (cc == int64_t{127})) {
      const auto acc2 = xar_core_m_flush(s, seg, i, acc);
      return xar_escape_str_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(i, int64_t{1}),
        al_cons(xar_escape_ctrl(cc), acc2)
      );
    } else {
      return xar_escape_str_loop(s, al_fx_add(i, int64_t{1}), n, seg, acc);
    }
  }
}

/// Render an Alien string as a double-quoted literal with standard escapes for quotes, backslashes,
/// and control bytes.
[[nodiscard]] std::string xar_escape_str(std::string s) {
  return xar_escape_str_loop(s, int64_t{0}, al_len(s), int64_t{0}, {});
}

/// ---- non-UTF-8 string bytes -------------------------------------------------------------------------------------
/// Alien strings are byte strings. Python/JS/TS/Rust source must be valid UTF-8, so every byte of the rendered text that
/// is not part of a well-formed UTF-8 sequence is written as an escape: Python/JS/TS use the surrogateescape convention
/// the views' al_* helpers already assume (byte 0xB -> U+DC<B>, `\udcXX`); Rust (str literals cannot hold raw bytes)
/// uses U+FFFD (`\u{FFFD}`), a documented lossy view. Well-formed sequences pass through untouched.
/// Verify that a byte at the given index is in bounds and within an inclusive UTF-8 byte range.
[[nodiscard]] AlVal xar_cont_p(auto s, auto i, auto n, auto lo, auto hi) {
  return ((i < n) && (al_at(s, i) >= lo) && (al_at(s, i) <= hi));
}

/// Return the valid UTF-8 sequence length (1..4) starting at the current offset, or 0 for
/// ill-formed/surrogate/overlong bytes.
[[nodiscard]] AlVal xar_utf8_seq_len(auto s, auto i, auto n) {
  const auto c = al_at(s, i);
  if (c < int64_t{128}) {
    return int64_t{1};
  } else if ((c >= int64_t{194}) && (c <= int64_t{223})) {
    if (al_truthy(xar_cont_p(s, al_fx_add(i, int64_t{1}), n, int64_t{128}, int64_t{191}))) {
      return int64_t{2};
    } else {
      return int64_t{0};
    }
  } else if (c == int64_t{224}) {
    if (al_truthy(xar_cont_p(s, al_fx_add(i, int64_t{1}), n, int64_t{160}, int64_t{191})) &&
      al_truthy(xar_cont_p(s, al_fx_add(i, int64_t{2}), n, int64_t{128}, int64_t{191}))) {
      return int64_t{3};
    } else {
      return int64_t{0};
    }
  } else if (c == int64_t{237}) {
    if (al_truthy(xar_cont_p(s, al_fx_add(i, int64_t{1}), n, int64_t{128}, int64_t{159})) &&
      al_truthy(xar_cont_p(s, al_fx_add(i, int64_t{2}), n, int64_t{128}, int64_t{191}))) {
      return int64_t{3};
    } else {
      return int64_t{0};
    }
  } else if ((c >= int64_t{225}) && (c <= int64_t{239})) {
    if (al_truthy(xar_cont_p(s, al_fx_add(i, int64_t{1}), n, int64_t{128}, int64_t{191})) &&
      al_truthy(xar_cont_p(s, al_fx_add(i, int64_t{2}), n, int64_t{128}, int64_t{191}))) {
      return int64_t{3};
    } else {
      return int64_t{0};
    }
  } else if (c == int64_t{240}) {
    if (al_truthy(xar_cont_p(s, al_fx_add(i, int64_t{1}), n, int64_t{144}, int64_t{191})) &&
      al_truthy(xar_cont_p(s, al_fx_add(i, int64_t{2}), n, int64_t{128}, int64_t{191})) &&
      al_truthy(xar_cont_p(s, al_fx_add(i, int64_t{3}), n, int64_t{128}, int64_t{191}))) {
      return int64_t{4};
    } else {
      return int64_t{0};
    }
  } else if ((c >= int64_t{241}) && (c <= int64_t{243})) {
    if (al_truthy(xar_cont_p(s, al_fx_add(i, int64_t{1}), n, int64_t{128}, int64_t{191})) &&
      al_truthy(xar_cont_p(s, al_fx_add(i, int64_t{2}), n, int64_t{128}, int64_t{191})) &&
      al_truthy(xar_cont_p(s, al_fx_add(i, int64_t{3}), n, int64_t{128}, int64_t{191}))) {
      return int64_t{4};
    } else {
      return int64_t{0};
    }
  } else if (c == int64_t{244}) {
    if (al_truthy(xar_cont_p(s, al_fx_add(i, int64_t{1}), n, int64_t{128}, int64_t{143})) &&
      al_truthy(xar_cont_p(s, al_fx_add(i, int64_t{2}), n, int64_t{128}, int64_t{191})) &&
      al_truthy(xar_cont_p(s, al_fx_add(i, int64_t{3}), n, int64_t{128}, int64_t{191}))) {
      return int64_t{4};
    } else {
      return int64_t{0};
    }
  } else {
    return int64_t{0};
  }
}

/// Format an isolated non-UTF-8 byte as `\udcXX` surrogateescape (Py/JS/TS) or `\u{FFFD}` (Rust).
[[nodiscard]] AlVal xar_bad_byte_esc(auto c, auto lang) {
  if (al_equal(lang, "rust")) {
    return "\\u{FFFD}";
  } else {
    return al_cat("\\udc", xar_hex_nibble((al_shr(c, int64_t{4}) & int64_t{15})), xar_hex_nibble((c & int64_t{15})));
  }
}

/// Format a 2- or 3-byte UTF-8 bidi control sequence as a Rust `\u{XXXX}` or Py/JS/TS `\uXXXX` escape.
// local
[[nodiscard]] std::string xar_bidi_esc(std::string s, int64_t i, int64_t bk, std::string lang) {
  const auto c0 = al_at(s, i);
  const auto c1 = al_at(s, al_fx_add(i, int64_t{1}));
  const auto cp = al_if((bk == int64_t{2}), [&]() { return (al_shl((c0 & int64_t{31}), int64_t{6}) | (c1 & int64_t{63})); }, [&]() { return ((al_shl((c0 & int64_t{15}), int64_t{12}) | al_shl((c1 & int64_t{63}), int64_t{6})) | (al_at(s, al_fx_add(i, int64_t{2})) & int64_t{63})); });
  const auto h = al_cat(xar_hex_nibble((al_shr(cp, int64_t{12}) & int64_t{15})), xar_hex_nibble((al_shr(cp, int64_t{8}) & int64_t{15})), xar_hex_nibble((al_shr(cp, int64_t{4}) & int64_t{15})), xar_hex_nibble((cp & int64_t{15})));
  if (al_equal(lang, "rust")) {
    return al_cat("\\u{", h, "}");
  } else {
    return al_cat("\\u", h);
  }
}

/// SWAR fast-path scanning 4 bytes at a time with `0x80808080` to skip pure-ASCII spans in string literals.
[[nodiscard]] AlVal xar_ascii_scan4(auto s, auto i, auto lim) {
  if (i > lim) {
    return i;
  } else if ((al_bytes_u32_at(s, i) & int64_t{2155905152LL}) == int64_t{0}) {
    return xar_ascii_scan4(s, al_fx_add(i, int64_t{4}), lim);
  } else {
    return i;
  }
}

/// Find the first non-ASCII byte (>= 128) at or after `i` by combining 4-byte SWAR scanning with a scalar tail scan.
[[nodiscard]] AlVal xar_find_non_ascii(auto s, auto i, auto n) {
  const auto i0 = xar_ascii_scan4(s, i, al_fx_sub(n, int64_t{4}));
  return xar_find_non_ascii_tail(s, i0, n);
}

/// Finish scanning for a byte >= 128 one byte at a time after `xar-ascii-scan4` stops at a high bit or the final <4 bytes.
[[nodiscard]] AlVal xar_find_non_ascii_tail(auto s, auto i, auto n) {
  if (i >= n) {
    return n;
  } else if (al_at(s, i) >= int64_t{128}) {
    return i;
  } else {
    return xar_find_non_ascii_tail(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Find the next NUL once per span; n is the sentinel when no more remain.
// local
[[nodiscard]] int64_t xar_find_nul(std::string s, int64_t i, int64_t n) {
  const auto p = al_bytes_find_byte(s, i, int64_t{0});
  if (p < int64_t{0}) {
    return n;
  } else {
    return p;
  }
}

/// Preserve valid UTF-8, escaping malformed bytes and replacing raw NULs without rescanning the suffix.
// local
[[nodiscard]] std::string xar_fix_bytes_loop(std::string s, int64_t i, int64_t n, int64_t seg, int64_t nul, std::string lang, XarStrList acc) {
  if (i >= n) {
    if (al_list_empty(acc) && (seg == int64_t{0})) {
      return s;
    } else {
      return al_bytes_concat(al_reverse(xar_core_m_flush(s, seg, n, acc)));
    }
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{0}) {
      const auto next = al_fx_add(i, int64_t{1});
      return xar_fix_bytes_loop(
        s,
        next,
        n,
        next,
        xar_find_nul(s, next, n),
        lang,
        al_cons("?", xar_core_m_flush(s, seg, i, acc))
      );
    } else if (c < int64_t{128}) {
      return xar_fix_bytes_loop(
        s,
        xar_find_non_ascii(s, al_fx_add(i, int64_t{1}), nul),
        n,
        seg,
        nul,
        lang,
        acc
      );
    } else {
      const auto bk = xar_cpp_bidi_len(s, i, n);
      if (bk > int64_t{0}) {
        return xar_fix_bytes_loop(
          s,
          al_fx_add(i, bk),
          n,
          al_fx_add(i, bk),
          nul,
          lang,
          al_cons(xar_bidi_esc(s, i, bk, lang), xar_core_m_flush(s, seg, i, acc))
        );
      } else {
        const auto k = xar_utf8_seq_len(s, i, n);
        if (k > int64_t{0}) {
          return xar_fix_bytes_loop(s, al_fx_add(i, k), n, seg, nul, lang, acc);
        } else {
          return xar_fix_bytes_loop(
            s,
            al_fx_add(i, int64_t{1}),
            n,
            al_fx_add(i, int64_t{1}),
            nul,
            lang,
            al_cons(xar_bad_byte_esc(c, lang), xar_core_m_flush(s, seg, i, acc))
          );
        }
      }
    }
  }
}

/// Sanitize rendered target source so every non-UTF-8 byte becomes a valid host escape sequence and
/// zero raw NUL bytes remain.
[[nodiscard]] std::string xar_fix_bytes(std::string s, std::string lang) {
  const auto n = al_len(s);
  const auto nul = xar_find_nul(s, int64_t{0}, n);
  const auto p = xar_find_non_ascii(s, int64_t{0}, nul);
  if (p >= n) {
    return s;
  } else {
    return xar_fix_bytes_loop(s, p, n, int64_t{0}, nul, lang, {});
  }
}

/// Tail-recursively populate a unique map-backed membership set from a list of keys.
// !unique: m: (!map a bool), -> (!map a bool)
template <typename A = AlVal>
[[nodiscard]] std::unordered_map<A, bool> xar_list_to_set_loop(std::vector<A> xs, std::unordered_map<A, bool> m) {
  if (al_list_empty(xs)) {
    return m;
  } else {
    return xar_list_to_set_loop(al_tail(xs), al_put(m, al_head(xs), true));
  }
}

/// Convert a list of keys into an O(1)-lookup map set.
template <typename A = AlVal>
[[nodiscard]] std::unordered_map<A, bool> xar_list_to_set(std::vector<A> xs) {
  return xar_list_to_set_loop(xs, AlMap{});
}

/// Tail-recursively copy vector elements from back to front into a cons list.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xar_vec_to_list_loop(std::vector<A> v, int64_t i, std::vector<A> acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    return xar_vec_to_list_loop(v, al_fx_sub(i, int64_t{1}), al_cons(al_at(v, i), acc));
  }
}

/// Convert a vector into a proper list preserving element order.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xar_vec_to_list(std::vector<A> v) {
  return xar_vec_to_list_loop(v, al_fx_sub(al_len(v), int64_t{1}), {});
}

/// Detect the 3-byte UTF-8 U+2028/U+2029 line/paragraph separators (E2 80 A8/A9) that start at byte I.
// local
[[nodiscard]] bool xar_core_m_ls_ps_p(auto s, auto i, auto n, auto cc) {
  return ((cc == int64_t{226}) &&
    (al_fx_add(i, int64_t{2}) < n) &&
    (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{128}) &&
    ((al_at(s, al_fx_add(i, int64_t{2})) == int64_t{168}) ||
      (al_at(s, al_fx_add(i, int64_t{2})) == int64_t{169})));
}

/// Collapse whitespace (including UTF-8 U+2028/U+2029), replace NUL and ill-formed UTF-8 bytes, and
/// truncate to 120 bytes for `--annotate` comments.
[[nodiscard]] AlVal xar_compact_str_loop(auto s, auto i, auto n, auto seg, auto acc, auto last_ws) {
  if ((i >= n) || (i >= int64_t{120})) {
    const auto acc2 = xar_core_m_flush(s, seg, i, acc);
    const auto out = al_if((al_is_null(acc) && (seg == int64_t{0}) && (i >= n)), [&]() { return s; }, [&]() { return al_bytes_concat(al_reverse(acc2)); });
    if (i < n) {
      return al_cat(out, "...");
    } else {
      return out;
    }
  } else {
    const auto cc = al_at(s, i);
    if (cc == int64_t{0}) {
      const auto acc2 = xar_core_m_flush(s, seg, i, acc);
      return xar_compact_str_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(i, int64_t{1}),
        al_cons("?", acc2),
        nullptr
      );
    } else if (xar_core_m_ls_ps_p(s, i, n, cc)) {
      const auto acc2 = xar_core_m_flush(s, seg, i, acc);
      return xar_compact_str_loop(
        s,
        al_fx_add(i, int64_t{3}),
        n,
        al_fx_add(i, int64_t{3}),
        al_if(al_truthy(last_ws), [&]() { return acc2; }, [&]() { return al_cons(" ", acc2); }),
        true
      );
    } else if ((cc == int64_t{10}) || (cc == int64_t{13}) || (cc == int64_t{9}) || (cc == int64_t{32})) {
      const auto acc2 = xar_core_m_flush(s, seg, i, acc);
      return xar_compact_str_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(i, int64_t{1}),
        al_if(al_truthy(last_ws), [&]() { return acc2; }, [&]() { return al_cons(" ", acc2); }),
        true
      );
    } else if (cc >= int64_t{128}) {
      const auto bk = xar_cpp_bidi_len(s, i, n);
      if (bk > int64_t{0}) {
        const auto acc2 = xar_core_m_flush(s, seg, i, acc);
        return xar_compact_str_loop(
          s,
          al_fx_add(i, bk),
          n,
          al_fx_add(i, bk),
          al_cons("?", acc2),
          nullptr
        );
      } else {
        const auto k = xar_utf8_seq_len(s, i, n);
        if (k > int64_t{0}) {
          return xar_compact_str_loop(s, al_fx_add(i, k), n, seg, acc, nullptr);
        } else {
          const auto acc2 = xar_core_m_flush(s, seg, i, acc);
          return xar_compact_str_loop(
            s,
            al_fx_add(i, int64_t{1}),
            n,
            al_fx_add(i, int64_t{1}),
            al_cons("?", acc2),
            nullptr
          );
        }
      }
    } else {
      return xar_compact_str_loop(s, al_fx_add(i, int64_t{1}), n, seg, acc, nullptr);
    }
  }
}

/// Strip line breaks (including U+2028/U+2029), NUL bytes, bidi control characters, and ill-formed UTF-8 bytes, and break `*/`
/// and `/*` inside block comments so rendered comments stay syntactically safe across all targets (including Rust nested comments).
[[nodiscard]] AlVal xar_sanitize_comment_loop(auto s, auto i, auto n, auto seg, auto is_block, auto acc) {
  if (i >= n) {
    if (al_is_null(acc) && (seg == int64_t{0})) {
      return s;
    } else {
      return al_bytes_concat(al_reverse(xar_core_m_flush(s, seg, i, acc)));
    }
  } else {
    const auto cc = al_at(s, i);
    if (cc == int64_t{0}) {
      const auto acc2 = xar_core_m_flush(s, seg, i, acc);
      return xar_sanitize_comment_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(i, int64_t{1}),
        is_block,
        al_cons("?", acc2)
      );
    } else if ((cc == int64_t{10}) || (cc == int64_t{13})) {
      const auto acc2 = xar_core_m_flush(s, seg, i, acc);
      return xar_sanitize_comment_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(i, int64_t{1}),
        is_block,
        al_cons(" ", acc2)
      );
    } else if (xar_core_m_ls_ps_p(s, i, n, cc)) {
      const auto acc2 = xar_core_m_flush(s, seg, i, acc);
      return xar_sanitize_comment_loop(
        s,
        al_fx_add(i, int64_t{3}),
        n,
        al_fx_add(i, int64_t{3}),
        is_block,
        al_cons(" ", acc2)
      );
    } else if (al_truthy(is_block) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      al_truthy([&]() -> AlVal {
        const auto d = al_at(s, al_fx_add(i, int64_t{1}));
        return (((cc == int64_t{42}) && (d == int64_t{47})) || ((cc == int64_t{47}) && (d == int64_t{42})));
      }())) {
      const auto acc2 = xar_core_m_flush(s, seg, al_fx_add(i, int64_t{1}), acc);
      return xar_sanitize_comment_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(i, int64_t{1}),
        is_block,
        al_cons(" ", acc2)
      );
    } else if (cc >= int64_t{128}) {
      const auto bk = xar_cpp_bidi_len(s, i, n);
      if (bk > int64_t{0}) {
        const auto acc2 = xar_core_m_flush(s, seg, i, acc);
        return xar_sanitize_comment_loop(
          s,
          al_fx_add(i, bk),
          n,
          al_fx_add(i, bk),
          is_block,
          al_cons("?", acc2)
        );
      } else {
        const auto k = xar_utf8_seq_len(s, i, n);
        if (k > int64_t{0}) {
          return xar_sanitize_comment_loop(s, al_fx_add(i, k), n, seg, is_block, acc);
        } else {
          const auto acc2 = xar_core_m_flush(s, seg, i, acc);
          return xar_sanitize_comment_loop(
            s,
            al_fx_add(i, int64_t{1}),
            n,
            al_fx_add(i, int64_t{1}),
            is_block,
            al_cons("?", acc2)
          );
        }
      }
    } else {
      return xar_sanitize_comment_loop(s, al_fx_add(i, int64_t{1}), n, seg, is_block, acc);
    }
  }
}

/// Make arbitrary text safe to embed inside a single-line or block comment in any target language.
[[nodiscard]] AlVal xar_sanitize_comment(auto s, auto is_block) {
  return xar_sanitize_comment_loop(s, int64_t{0}, al_len(s), int64_t{0}, is_block, nullptr);
}

/// Format a single-line source annotation comment showing the original Alien S-expression for
/// `--annotate`.
[[nodiscard]] AlVal xar_annotate_line(auto form, auto lang) {
  if (xar_t11_synth_def_p(form)) {
    return "";
  } else {
    const auto pfx = [&]() -> AlVal {
      if (al_equal(lang, "py")) {
        return "# Alien: ";
      } else if (al_equal(lang, "erl")) {
        return "% Alien: ";
      } else if (al_equal(lang, "compact")) {
        return "; Alien: ";
      } else {
        return "// Alien: ";
      }
    }();
    const auto raw = al_format_sexp(xar_t11_src_view(form));
    const auto cmp = xar_compact_str_loop(raw, int64_t{0}, al_len(raw), int64_t{0}, nullptr, nullptr);
    return al_cat(pfx, cmp, "\n");
  }
}

/// True for a shared default function the Wave-T11 desugaring synthesized (a `def-` whose name has the
/// `-default-` stem), which `--annotate` must never present as user source.
[[nodiscard]] bool xar_t11_synth_def_p(auto form) {
  return (al_is_pair(form) &&
    al_is_sym(al_head(form)) &&
    al_equal(al_str(al_head(form)), "def-") &&
    al_is_pair(al_tail(form)) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_head(al_tail(form));
      return (al_string_find(al_string_downcase(al_str(al_if(al_is_pair(h), [&]() { return al_head(h); }, [&]() { return h; }))), "-default-", int64_t{0}) >= int64_t{0});
    }()));
}

/// Source view of a prepared form for `--annotate`: drop internal markers and synthesized default
/// stubs, and spell checked numeric helper calls back as the arithmetic they stand for.
[[nodiscard]] AlVal xar_t11_src_view(auto form) {
  if (!al_is_pair(form)) {
    return form;
  } else if (al_truthy(xar_proper_list_p(form)) &&
    al_truthy(xar_impl_form_p(form)) &&
    (!al_is_null(xar_impl_default_stub_lows(form)))) {
    return xar_t11_src_view_list(
      xar_filter(
        form,
        [=](auto d) -> AlVal {
          return (!(al_truthy(xar_t11_marker_p(d)) ||
            (al_is_pair(d) && al_truthy(xar_np_def_p(d)) && al_truthy(xar_impl_member_stub_p(form, d)))));
        }
      ),
      nullptr
    );
  } else if (al_is_sym(al_head(form)) && al_truthy(xar_t11_helper_op(al_str(al_head(form))))) {
    const auto op = xar_t11_helper_op(al_str(al_head(form)));
    const auto args = xar_t11_src_view_list(al_tail(form), nullptr);
    if (al_equal(op, "from") && al_is_pair(args)) {
      return al_head(args);
    } else if (al_is_pair(args) &&
      al_is_pair(al_head(args)) &&
      al_is_sym(al_head(al_head(args))) &&
      al_equal(al_str(al_head(al_head(args))), op) &&
      al_truthy(xar_str_in_list_p(op, al_list("+", "-", "*")))) {
      return al_cons(al_head(al_head(args)), xar_append_fast(al_tail(al_head(args)), al_tail(args)));
    } else {
      return al_cons(al_sym(op), args);
    }
  } else {
    return xar_t11_src_view_list(form, nullptr);
  }
}

/// Map `xar-t11-src-view` over a proper or dotted list while dropping internal Wave-T11 markers.
// local
[[nodiscard]] AlVal xar_t11_src_view_list(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return xar_rev_append(acc, xar_t11_src_view(xs));
  } else if (al_truthy(xar_t11_marker_p(al_head(xs)))) {
    return xar_t11_src_view_list(al_tail(xs), acc);
  } else {
    return xar_t11_src_view_list(al_tail(xs), al_cons(xar_t11_src_view(al_head(xs)), acc));
  }
}

/// Source operator of a checked numeric helper name (`al-int-add` -> `+`), or `nil`.
// local
[[nodiscard]] AlVal xar_t11_helper_op(std::string nm) {
  if (al_truthy(xar_str_eq2(nm, "al-int-add", "al-num-add"))) {
    return "+";
  } else if (al_truthy(xar_str_eq2(nm, "al-int-sub", "al-num-sub"))) {
    return "-";
  } else if (al_truthy(xar_str_eq2(nm, "al-int-mul", "al-num-mul"))) {
    return "*";
  } else if (al_equal(nm, "al-num-from")) {
    return "from";
  } else if (al_equal(nm, "al-num-lt")) {
    return "<";
  } else if (al_equal(nm, "al-num-gt")) {
    return ">";
  } else if (al_equal(nm, "al-num-le")) {
    return "<=";
  } else if (al_equal(nm, "al-num-ge")) {
    return ">=";
  } else {
    return nullptr;
  }
}

/// Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
[[nodiscard]] AlVal xar_skip_shebang(auto s, auto n) {
  if ((n >= int64_t{2}) && (al_at_c<0>(s) == int64_t{35}) && (al_at_c<1>(s) == int64_t{33})) {
    const auto nl = al_bytes_find_byte(s, int64_t{2}, int64_t{10});
    if (nl < int64_t{0}) {
      return n;
    } else {
      return al_fx_add(nl, int64_t{1});
    }
  } else {
    return int64_t{0};
  }
}

/// Advance past ASCII whitespace and `;`-to-newline comments during raw-source scanning.
[[nodiscard]] AlVal xar_skip_ws(auto s, auto idx, auto n) {
  const auto p = al_bytes_skip_ws(s, idx);
  if (p >= n) {
    return n;
  } else if (al_at(s, p) == int64_t{59}) {
    const auto nl = al_bytes_find_byte(s, al_fx_add(p, int64_t{1}), int64_t{10});
    if (nl < int64_t{0}) {
      return n;
    } else {
      return xar_skip_ws(s, al_fx_add(nl, int64_t{1}), n);
    }
  } else {
    return p;
  }
}

/// Locate the first backslash before a closing quote, or return -1 when the string needs no
/// unescaping.
[[nodiscard]] AlVal xar_find_bs_before(auto s, auto idx, auto end) {
  if (idx >= end) {
    return int64_t{-1};
  } else if (al_at(s, idx) == int64_t{92}) {
    return idx;
  } else {
    return xar_find_bs_before(s, al_fx_add(idx, int64_t{1}), end);
  }
}

/// |...| raw-text token scanner for the span-preserving rewriters below: at a token start `|` the token runs to the matching
/// unescaped `|` (backslash escapes the next byte), exactly like the compiler's reader; elsewhere `|` is an ordinary atom byte.
[[nodiscard]] AlVal xar_bar_end(auto s, auto i, auto n) {
  if (i >= n) {
    return n;
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{92}) {
      return xar_bar_end(s, al_fx_add(i, int64_t{2}), n);
    } else if (c == int64_t{124}) {
      return al_fx_add(i, int64_t{1});
    } else {
      return xar_bar_end(s, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Return the end offset of an atom token, matching `|...|` escaped symbols identically to the
/// compiler reader.
[[nodiscard]] AlVal xar_atom_end(auto s, auto i, auto n, auto from) {
  if (al_at(s, i) == int64_t{124}) {
    return xar_bar_end(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return al_bytes_scan_atom(s, from);
  }
}

/// Skip a balanced S-expression body (starting with `depth >= 1` inside `(`) using native scanners.
// local
[[nodiscard]] int64_t xar_fast_skip_sexpr(std::string src, int64_t idx, int64_t n, int64_t depth) {
  const auto p = al_bytes_skip_ws(src, idx);
  if (p >= n) {
    return n;
  } else {
    const auto cc = al_at(src, p);
    if (cc == int64_t{41}) {
      if (depth <= int64_t{1}) {
        return al_fx_add(p, int64_t{1});
      } else {
        return xar_fast_skip_sexpr(src, al_fx_add(p, int64_t{1}), n, al_fx_sub(depth, int64_t{1}));
      }
    } else if (cc == int64_t{40}) {
      return xar_fast_skip_sexpr(src, al_fx_add(p, int64_t{1}), n, al_fx_add(depth, int64_t{1}));
    } else if (cc == int64_t{59}) {
      const auto nl = al_bytes_find_byte(src, al_fx_add(p, int64_t{1}), int64_t{10});
      if (nl < int64_t{0}) {
        return n;
      } else {
        return xar_fast_skip_sexpr(src, al_fx_add(nl, int64_t{1}), n, depth);
      }
    } else if (cc == int64_t{34}) {
      return xar_fast_skip_sexpr(src, xar_cs_skip_str(src, al_fx_add(p, int64_t{1}), n), n, depth);
    } else if (cc == int64_t{124}) {
      return xar_fast_skip_sexpr(src, xar_bar_end(src, al_fx_add(p, int64_t{1}), n), n, depth);
    } else if ((cc == int64_t{35}) &&
      (al_fx_add(p, int64_t{1}) < n) &&
      (al_at(src, al_fx_add(p, int64_t{1})) == int64_t{40})) {
      return xar_fast_skip_sexpr(src, al_fx_add(p, int64_t{2}), n, al_fx_add(depth, int64_t{1}));
    } else if ((cc == int64_t{39}) || (cc == int64_t{96})) {
      return xar_fast_skip_sexpr(src, al_fx_add(p, int64_t{1}), n, depth);
    } else if (cc == int64_t{44}) {
      const auto step = (((al_fx_add(p, int64_t{1}) < n) && (al_at(src, al_fx_add(p, int64_t{1})) == int64_t{64})) ? int64_t{2} : int64_t{1});
      return xar_fast_skip_sexpr(src, al_fx_add(p, step), n, depth);
    } else {
      const auto end = al_bytes_scan_atom(src, al_fx_add(p, int64_t{1}));
      return xar_fast_skip_sexpr(
        src,
        al_if((end <= p), [&]() { return al_fx_add(p, int64_t{1}); }, [&]() { return end; }),
        n,
        depth
      );
    }
  }
}

/// Reader: the compiler's own builtin parse-lisp (authoritative). The only adaptation is the renderer's AST convention for
/// vector literals: #(a b) is carried as (__xa_vec_lit a b).
/// Tail-recursively rewrite vector literals inside a cons list (preserving dotted tails) into
/// `(__xa_vec_lit ...)` forms.
[[nodiscard]] AlVal xar_vl_list(auto x, auto acc) {
  if (al_is_pair(x)) {
    return xar_vl_list(al_tail(x), al_cons(xar_vl(al_head(x)), acc));
  } else {
    return xar_rev_append(acc, xar_vl(x));
  }
}

/// Rewrite a parsed vector literal into the renderer's `(__xa_vec_lit elem ...)` AST representation.
[[nodiscard]] AlVal xar_vl_vec(auto v, auto i, auto acc) {
  if (i < int64_t{0}) {
    return al_cons(al_sym("__xa_vec_lit"), acc);
  } else {
    return xar_vl_vec(v, al_fx_sub(i, int64_t{1}), al_cons(xar_vl(al_at(v, i)), acc));
  }
}

/// Recursively adapt `parse-lisp` output by converting vector literals into `(__xa_vec_lit ...)` AST
/// nodes.
[[nodiscard]] AlVal xar_vl(auto x) {
  if (al_is_pair(x)) {
    return xar_vl_list(x, nullptr);
  } else if (al_is_vec(x)) {
    return xar_vl_vec(x, al_fx_sub(al_len(x), int64_t{1}), nullptr);
  } else {
    return x;
  }
}

/// the compiler's error messages start with a capital letter; this tool reports them lower-cased (its historical wording)
[[nodiscard]] AlVal xar_lc_first(auto msg) {
  if (al_is_str(msg) && (al_len(msg) > int64_t{0})) {
    return al_cat(al_string_downcase(al_sub(msg, int64_t{0}, int64_t{1})), al_sub(msg, int64_t{1}, al_len(msg)));
  } else {
    return msg;
  }
}

/// Zero-allocation check: does parsed AST contain any vector literal #( ... )?
[[nodiscard]] AlVal xar_has_vec_loop(auto x) {
  if (al_is_pair(x)) {
    const auto a = al_head(x);
    if (al_is_vec(a) || (al_is_pair(a) && al_truthy(xar_has_vec_loop(a)))) {
      return true;
    } else {
      return xar_has_vec_loop(al_tail(x));
    }
  } else if (al_is_vec(x)) {
    return true;
  } else {
    return nullptr;
  }
}

/// Push vector elements onto an explicit `#(expr call-depth total-depth)` worklist in O(1) stack.
// local
[[nodiscard]] AlVal xar_ast_depth_push_vec(auto v, int64_t i, int64_t d, int64_t t1, auto stk) {
  if (i < int64_t{0}) {
    return stk;
  } else {
    const auto el = al_at(v, i);
    return xar_ast_depth_push_vec(
      v,
      al_fx_sub(i, int64_t{1}),
      d,
      t1,
      al_if((al_is_pair(el) || al_is_vec(el)), [&]() { return al_cons(std::vector<AlVal>{el, d, t1}, stk); }, [&]() { return stk; })
    );
  }
}

/// Push compound child `x` onto worklist `stk` at `(d, tot)` if it is a list or vector.
// local
[[nodiscard]] AlVal xar_ast_depth_push(auto x, int64_t d, int64_t tot, auto stk) {
  if (al_is_pair(x) || al_is_vec(x)) {
    return al_cons(std::vector<AlVal>{x, d, tot}, stk);
  } else {
    return stk;
  }
}

/// Push every `(cond ...)` clause onto worklist `stk`: tests increment call depth, clause bodies stay tail-flattened.
// local
[[nodiscard]] AlVal xar_ast_depth_push_cond(auto cs, int64_t d, int64_t t1, auto stk) {
  if (!al_is_pair(cs)) {
    return xar_ast_depth_push(cs, al_fx_add(d, int64_t{1}), t1, stk);
  } else {
    const auto cl = al_head(cs);
    return xar_ast_depth_push_cond(
      al_tail(cs),
      d,
      t1,
      [&]() -> AlVal {
        if (al_is_pair(cl)) {
          return xar_ast_depth_push(
            al_head(cl),
            al_fx_add(d, int64_t{1}),
            t1,
            xar_ast_depth_push(al_tail(cl), d, t1, stk)
          );
        } else {
          return xar_ast_depth_push(cl, al_fx_add(d, int64_t{1}), t1, stk);
        }
      }()
    );
  }
}

/// Return true when non-flattened AST call depth exceeds `cap` (2048) or total nesting exceeds `tot-cap` (8192) (O(1) stack).
/// Tail-flattened `if`/`cond` bodies, `cons` tails, `quote` payloads, and `#(...)` vectors count against `tot-cap` only.
// local
[[nodiscard]] bool xar_ast_depth_exceeds_p(auto stk, int64_t cap, int64_t tot_cap) {
  if (al_is_null(stk)) {
    return false;
  } else {
    const auto item = al_head(stk);
    const auto x = al_at_c<0>(item);
    const auto d = al_at_c<1>(item);
    const auto tot = al_at_c<2>(item);
    const auto rest = al_tail(stk);
    if ((d > cap) || (tot > tot_cap)) {
      return true;
    } else if (al_is_pair(x)) {
      const auto a = al_head(x);
      const auto b = al_tail(x);
      if (al_eq(a, al_sym("if")) &&
        al_is_pair(b) &&
        al_is_pair(al_tail(b)) &&
        (al_is_null(al_tail(al_tail(b))) ||
          (al_is_pair(al_tail(al_tail(b))) && al_is_null(al_tail(al_tail(al_tail(b))))))) {
        const auto s1 = al_if(al_is_pair(al_tail(al_tail(b))), [&]() { return xar_ast_depth_push(al_head(al_tail(al_tail(b))), d, al_fx_add(tot, int64_t{1}), rest); }, [&]() { return rest; });
        const auto s2 = xar_ast_depth_push(al_head(al_tail(b)), d, al_fx_add(tot, int64_t{1}), s1);
        const auto s3 = xar_ast_depth_push(al_head(b), al_fx_add(d, int64_t{1}), al_fx_add(tot, int64_t{1}), s2);
        return xar_ast_depth_exceeds_p(s3, cap, tot_cap);
      } else if (al_eq(a, al_sym("cond")) && al_is_pair(b)) {
        return xar_ast_depth_exceeds_p(
          xar_ast_depth_push_cond(b, d, al_fx_add(tot, int64_t{1}), rest),
          cap,
          tot_cap
        );
      } else if (al_eq(a, al_sym("cons")) &&
        al_is_pair(b) &&
        al_is_pair(al_tail(b)) &&
        al_is_null(al_tail(al_tail(b)))) {
        const auto s1 = xar_ast_depth_push(al_head(al_tail(b)), d, al_fx_add(tot, int64_t{1}), rest);
        const auto s2 = xar_ast_depth_push(al_head(b), al_fx_add(d, int64_t{1}), al_fx_add(tot, int64_t{1}), s1);
        return xar_ast_depth_exceeds_p(s2, cap, tot_cap);
      } else if (al_eq(a, al_sym("quote")) && al_is_pair(b) && al_is_null(al_tail(b))) {
        return xar_ast_depth_exceeds_p(
          xar_ast_depth_push(al_head(b), d, al_fx_add(tot, int64_t{1}), rest),
          cap,
          tot_cap
        );
      } else {
        const auto s1 = xar_ast_depth_push(b, d, tot, rest);
        const auto s2 = xar_ast_depth_push(a, al_fx_add(d, int64_t{1}), al_fx_add(tot, int64_t{1}), s1);
        return xar_ast_depth_exceeds_p(s2, cap, tot_cap);
      }
    } else if (al_is_vec(x)) {
      return xar_ast_depth_exceeds_p(
        xar_ast_depth_push_vec(
          x,
          al_fx_sub(al_len(x), int64_t{1}),
          d,
          al_fx_add(tot, int64_t{1}),
          rest
        ),
        cap,
        tot_cap
      );
    } else {
      return xar_ast_depth_exceeds_p(rest, cap, tot_cap);
    }
  }
}

/// Parse Alien source via pure `try-parse-lisp`, enforcing AST nesting caps (2048 call / 8192 total), normalizing vector literals, and
/// lower-casing error text.
[[nodiscard]] XarParseRes xar_parse_lisp(std::string src) {
  const auto r = al_try_parse_lisp(src);
  if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
    const auto ast = al_at_c<1>(r);
    if (xar_ast_depth_exceeds_p(
      al_list(std::vector<AlVal>{ast, int64_t{0}, int64_t{0}}),
      int64_t{2048},
      int64_t{8192}
    )) {
      return XarParseRes{nullptr, "AST nesting depth exceeds maximum (2048)"};
    } else {
      return XarParseRes{true, [&]() -> AlVal {
        if ((al_string_find(src, "#(", int64_t{0}) < int64_t{0}) ||
          (!al_truthy(xar_has_vec_loop(ast)))) {
          return ast;
        } else {
          return xar_vl(ast);
        }
      }()};
    }
  } else {
    return XarParseRes{nullptr, xar_lc_first(al_at_c<1>(r))};
  }
}

/// Reserved Python 3 keywords (including soft keywords `match`/`case`/`type`) that cannot be emitted
/// as bare identifiers.
[[nodiscard]] AlMap xar_kw_py() {
  return xar_list_to_set(
    al_list(
      "False",
      "None",
      "True",
      "and",
      "as",
      "assert",
      "async",
      "await",
      "break",
      "class",
      "continue",
      "def",
      "del",
      "elif",
      "else",
      "except",
      "finally",
      "for",
      "from",
      "global",
      "if",
      "import",
      "in",
      "is",
      "lambda",
      "nonlocal",
      "not",
      "or",
      "pass",
      "raise",
      "return",
      "try",
      "while",
      "with",
      "yield",
      "match",
      "case",
      "type"
    )
  );
}

/// Reserved JavaScript/TypeScript keywords and strict-mode forbidden identifiers.
[[nodiscard]] AlMap xar_kw_js() {
  return xar_list_to_set(
    al_list(
      "var",
      "let",
      "const",
      "function",
      "return",
      "class",
      "new",
      "delete",
      "in",
      "of",
      "default",
      "switch",
      "case",
      "break",
      "continue",
      "try",
      "catch",
      "finally",
      "throw",
      "typeof",
      "void",
      "this",
      "super",
      "import",
      "export",
      "null",
      "true",
      "false",
      "do",
      "while",
      "for",
      "if",
      "else",
      "with",
      "yield",
      "await",
      "async",
      "enum",
      "interface",
      "package",
      "private",
      "protected",
      "public",
      "static",
      "implements",
      "debugger",
      "arguments",
      "eval",
      "extends",
      "instanceof"
    )
  );
}

/// Reserved Rust keywords (including strict and reserved-for-future keywords).
[[nodiscard]] AlMap xar_kw_rust() {
  return xar_list_to_set(
    al_list(
      "fn",
      "let",
      "mut",
      "match",
      "if",
      "else",
      "loop",
      "while",
      "for",
      "in",
      "return",
      "struct",
      "enum",
      "impl",
      "trait",
      "pub",
      "use",
      "mod",
      "type",
      "const",
      "static",
      "ref",
      "move",
      "self",
      "Self",
      "super",
      "crate",
      "where",
      "as",
      "break",
      "continue",
      "true",
      "false",
      "async",
      "await",
      "dyn",
      "box",
      "extern",
      "unsafe",
      "abstract",
      "become",
      "do",
      "final",
      "macro",
      "override",
      "priv",
      "try",
      "typeof",
      "unsized",
      "virtual",
      "yield"
    )
  );
}

/// Return the reserved-keyword map for the selected target language.
[[nodiscard]] AlMap xar_kw_map(std::string lang) {
  if (al_equal(lang, "py")) {
    return xar_kw_py();
  } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
    return xar_kw_js();
  } else {
    return xar_kw_rust();
  }
}

/// Test whether an ASCII byte is alphanumeric or an underscore.
[[nodiscard]] AlVal xar_is_alnum_or_under(auto cc) {
  return (((cc >= int64_t{97}) && (cc <= int64_t{122})) ||
    ((cc >= int64_t{65}) && (cc <= int64_t{90})) ||
    ((cc >= int64_t{48}) && (cc <= int64_t{57})) ||
    (cc == int64_t{95}));
}

/// Uppercase an ASCII lowercase letter byte while leaving other bytes unchanged.
[[nodiscard]] AlVal xar_cap_cc(auto cc) {
  if ((cc >= int64_t{97}) && (cc <= int64_t{122})) {
    return al_bytes_byte(al_fx_sub(cc, int64_t{32}));
  } else {
    return al_bytes_byte(cc);
  }
}

/// Return true for targets that use camelCase identifier sanitization (JS and TS).
[[nodiscard]] AlVal xar_is_camel(auto lang) {
  return xar_str_eq2(lang, "js", "ts");
}

/// Map Lisp punctuation (`?`, `!`, `+`, `*`, `/`, `<`, `>`, `=`, `.`, `:`) to valid snake_case or
/// camelCase identifier tokens.
[[nodiscard]] AlVal xar_san_special(auto cc, auto camel, auto has_out) {
  const auto xar_case_k = cc;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{63}:
      {
        if (al_truthy(camel)) {
          return "P";
        } else {
          return "_p";
        }
      }
      case int64_t{33}:
      {
        if (al_truthy(camel)) {
          return "Bang";
        } else {
          return "_bang";
        }
      }
      case int64_t{43}:
      {
        if (al_truthy(camel)) {
          return "Plus";
        } else {
          return "_plus_";
        }
      }
      case int64_t{42}:
      {
        if (al_truthy(camel)) {
          return "Star";
        } else {
          return "_star_";
        }
      }
      case int64_t{47}:
      {
        if (al_truthy(camel)) {
          return "Div";
        } else {
          return "_div_";
        }
      }
      case int64_t{60}:
      {
        if (al_truthy(camel)) {
          return "Lt";
        } else {
          return "_lt_";
        }
      }
      case int64_t{62}:
      {
        if (al_truthy(camel)) {
          return "Gt";
        } else {
          return "_gt_";
        }
      }
      case int64_t{61}:
      {
        if (al_truthy(camel)) {
          return "Eq";
        } else {
          return "_eq_";
        }
      }
      case int64_t{46}:
      {
        if (al_truthy(camel)) {
          return "Dot";
        } else {
          return "_dot_";
        }
      }
      case int64_t{58}:
      {
        return "_";
      }
      default: break;
    }
  }
  if (al_truthy(has_out)) {
    return "_";
  } else {
    return "_";
  }
}

/// Tail-recursively sanitize an Alien symbol into a valid snake_case or camelCase identifier, turning
/// `->` into `to`/`_to_`.
[[nodiscard]] AlVal xar_san_loop(auto s, auto i, auto n, auto seg, auto camel, auto cap_next, auto acc) {
  if (i >= n) {
    if (al_is_null(acc) && (seg == int64_t{0})) {
      return s;
    } else {
      return al_bytes_concat(al_reverse(xar_core_m_flush(s, seg, i, acc)));
    }
  } else {
    const auto cc = al_at(s, i);
    if ((cc == int64_t{45}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{62})) {
      const auto acc2 = xar_core_m_flush(s, seg, i, acc);
      const auto tok = [&]() -> AlVal {
        if (al_truthy(camel)) {
          if (al_is_null(acc2)) {
            return "to";
          } else {
            return "To";
          }
        } else {
          return "_to_";
        }
      }();
      return xar_san_loop(
        s,
        al_fx_add(i, int64_t{2}),
        n,
        al_fx_add(i, int64_t{2}),
        camel,
        camel,
        al_cons(tok, acc2)
      );
    } else if (cc == int64_t{45}) {
      const auto acc2 = xar_core_m_flush(s, seg, i, acc);
      if (al_truthy(camel)) {
        return xar_san_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(i, int64_t{1}),
          camel,
          (!al_is_null(acc2)),
          al_if(al_is_null(acc2), [&]() { return al_cons("_", acc2); }, [&]() { return acc2; })
        );
      } else {
        return xar_san_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(i, int64_t{1}),
          camel,
          nullptr,
          al_cons("_", acc2)
        );
      }
    } else if (al_truthy(xar_is_alnum_or_under(cc))) {
      if (al_truthy(cap_next) && (cc >= int64_t{97}) && (cc <= int64_t{122})) {
        const auto acc2 = xar_core_m_flush(s, seg, i, acc);
        return xar_san_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(i, int64_t{1}),
          camel,
          nullptr,
          al_cons(xar_cap_cc(cc), acc2)
        );
      } else {
        return xar_san_loop(s, al_fx_add(i, int64_t{1}), n, seg, camel, nullptr, acc);
      }
    } else {
      const auto acc2 = xar_core_m_flush(s, seg, i, acc);
      const auto tok = xar_san_special(cc, camel, (!al_is_null(acc2)));
      return xar_san_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(i, int64_t{1}),
        camel,
        nullptr,
        al_cons(tok, acc2)
      );
    }
  }
}

/// Ensure a sanitized identifier is non-empty, does not start with a digit, and does not collide with
/// a target keyword.
[[nodiscard]] AlVal xar_fix_ident_head(auto s, auto kw) {
  const auto s1 = al_if((al_len(s) == int64_t{0}), [&]() { return "_"; }, [&]() { return s; });
  const auto c0 = al_at_c<0>(s1);
  const auto s2 = al_if(((c0 >= int64_t{48}) && (c0 <= int64_t{57})), [&]() { return al_cat("_", s1); }, [&]() { return s1; });
  if (al_has(kw, s2)) {
    return al_cat(s2, "_");
  } else {
    return s2;
  }
}

/// Find the byte index of the last `/` in a symbol name, or -1 if none exists.
[[nodiscard]] AlVal xar_last_slash_loop(auto s, auto i, auto n, auto last) {
  if (i >= n) {
    return last;
  } else {
    return xar_last_slash_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_if((al_at(s, i) == int64_t{47}), [&]() { return i; }, [&]() { return last; })
    );
  }
}

/// Return the `mod/member` split index of a symbol name (its last `/`), or -1 for slash-free names and
/// the division operators `/`, `fx/` and `f64/`.
// local
[[nodiscard]] AlVal xar_core_m_sym_slash(auto raw, auto n) {
  if (al_equal(raw, "/") ||
    al_equal(raw, "fx/") ||
    al_equal(raw, "f64/") ||
    (al_bytes_find_byte(raw, int64_t{0}, int64_t{47}) < int64_t{0})) {
    return int64_t{-1};
  } else {
    return xar_last_slash_loop(raw, int64_t{0}, n, int64_t{-1});
  }
}

/// Split an optional `alias/` qualifier from head symbol HN, returning `(values prefix bare)` with `""` when unqualified.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_bare_head(std::string hn) {
  const auto n = al_len(hn);
  const auto sl = xar_core_m_sym_slash(hn, n);
  if ((sl > int64_t{0}) && (al_fx_add(sl, int64_t{1}) < n)) {
    return std::make_tuple(al_sub(hn, int64_t{0}, sl), al_sub(hn, al_fx_add(sl, int64_t{1}), n));
  } else {
    return std::make_tuple("", hn);
  }
}

/// Split a dotted module path (e.g. `a.b.c`) into its component segment strings.
[[nodiscard]] XarStrList xar_split_dot_loop(std::string s, int64_t i, int64_t n, int64_t start, XarStrList acc) {
  if (i >= n) {
    return al_reverse(al_cons(al_sub(s, start, n), acc));
  } else if (al_at(s, i) == int64_t{46}) {
    return xar_split_dot_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(i, int64_t{1}),
      al_cons(al_sub(s, start, i), acc)
    );
  } else {
    return xar_split_dot_loop(s, al_fx_add(i, int64_t{1}), n, start, acc);
  }
}

/// Sanitize each segment of a dotted module path into a target-valid identifier.
[[nodiscard]] XarStrList xar_fmt_mod_segs(XarStrList segs, std::string lang, AlMap kw, XarStrList acc) {
  if (al_list_empty(acc)) {
    return xar_map_list(
      segs,
      [=](auto seg) -> AlVal {
        return xar_sanitize_ident(seg, lang, kw);
      }
    );
  } else {
    return xar_append_fast(
      al_reverse(acc),
      xar_map_list(
        segs,
        [=](auto seg) -> AlVal {
          return xar_sanitize_ident(seg, lang, kw);
        }
      )
    );
  }
}

/// Render a dotted Alien module path using `::` in Rust and `.` in Python/JS/TS.
[[nodiscard]] std::string xar_fmt_mod_path(std::string modraw, std::string lang, AlMap kw) {
  const auto sep = (al_equal(lang, "rust") ? "::" : ".");
  const auto segs = xar_split_dot_loop(modraw, int64_t{0}, al_len(modraw), int64_t{0}, {});
  const auto fsegs = xar_fmt_mod_segs(segs, lang, kw, {});
  return al_string_join(fsegs, sep);
}

/// Infer the target language (`rust`, `py`, or `ts`) from sentinel keys present in a keyword map.
[[nodiscard]] AlVal xar_kw_lang_from_map(auto kw) {
  if (al_has(kw, "mut")) {
    return "rust";
  } else if (al_has(kw, "elif")) {
    return "py";
  } else {
    return "ts";
  }
}

/// Sanitize a raw symbol using the precomputed injective mangling override (`mg:`) when available,
/// preserving `_`.
[[nodiscard]] AlVal xar_sanitize_ident(auto raw, auto lang, auto kw) {
  if (al_equal(raw, "_")) {
    return "_";
  } else {
    const auto sc = al_get(kw, al_sym("scache"));
    const auto hit = al_if(al_is_null(sc), [&]() { return nullptr; }, [&]() { return al_get(sc, raw); });
    if (!al_is_null(hit)) {
      return hit;
    } else {
      const auto mg = al_get(kw, al_cat("mg: ", raw));
      if (!al_is_null(mg)) {
        return mg;
      } else {
        return xar_sanitize_ident_base(raw, lang, kw);
      }
    }
  }
}

/// `p/m` is a module-qualified reference only when p names a module or import alias declared by the program
/// (the keyword map built by xar-build-mangle carries "qm: <lowercase name>") and the whole symbol is not itself
/// a top-level declaration or one of its helpers ("tl: <lowercase name>", e.g. accessor `|m/s-x|` of struct `|m/s|`).
/// Any other name containing `/` (a def, let or lambda binder such as `a/b`) is an ordinary symbol: `/` is sanitized
/// like every other special char, never turned into `a.b` / `a::b`. Without a mangling table the legacy rule applies.
[[nodiscard]] AlVal xar_qual_prefix_ok(auto raw, auto pfx, auto kw) {
  return ((!(al_truthy(xar_top_slash_sym_p(raw, kw)))) &&
    ((!(al_has(kw, "qm-on"))) || al_has(kw, al_cat("qm: ", al_string_downcase(pfx)))));
}

/// Test whether a whole symbol was marked as a top-level slash-bearing declaration (or a derived
/// helper of one), so splitting it at the slash would resolve it to the wrong entity.
[[nodiscard]] AlVal xar_top_slash_sym_p(auto raw, auto kw) {
  return ((!al_is_null(kw)) && al_has(kw, al_cat("tl: ", al_string_downcase(raw))));
}

/// Base non-injective identifier sanitizer that splits declared `mod/member` paths and sanitizes bare
/// Lisp names.
[[nodiscard]] AlVal xar_sanitize_ident_base(auto raw, auto lang, auto kw) {
  if (al_equal(raw, "_")) {
    return "_";
  } else {
    const auto n = al_len(raw);
    const auto sl = xar_core_m_sym_slash(raw, n);
    if ((sl > int64_t{0}) &&
      (al_fx_add(sl, int64_t{1}) < n) &&
      al_truthy(xar_qual_prefix_ok(raw, al_sub(raw, int64_t{0}, sl), kw))) {
      const auto pfx = al_sub(raw, int64_t{0}, sl);
      const auto mem = al_sub(raw, al_fx_add(sl, int64_t{1}), n);
      const auto sep = (al_equal(lang, "rust") ? "::" : ".");
      return al_cat(xar_fmt_mod_path(pfx, al_narrow<std::string>(lang), al_narrow<AlMap>(kw)), sep, xar_sanitize_ident(mem, lang, kw));
    } else {
      const auto camel = xar_is_camel(lang);
      const auto base = xar_san_loop(raw, int64_t{0}, n, int64_t{0}, camel, nullptr, nullptr);
      const auto fixed = xar_fix_ident_head(base, kw);
      if (al_equal(lang, "rust") && al_equal(fixed, "_")) {
        return "_wild";
      } else {
        return fixed;
      }
    }
  }
}

/// Tail-recursively convert an Alien type or variant name into PascalCase, expanding `->` to `To`.
[[nodiscard]] AlVal xar_pascal_loop(auto s, auto i, auto n, auto cap_next, auto acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto cc = al_at(s, i);
    if ((cc == int64_t{45}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{62})) {
      return xar_pascal_loop(s, al_fx_add(i, int64_t{2}), n, true, al_cons("To", acc));
    } else if ((cc == int64_t{45}) || (cc == int64_t{95})) {
      return xar_pascal_loop(s, al_fx_add(i, int64_t{1}), n, true, acc);
    } else if (al_truthy(xar_is_alnum_or_under(cc))) {
      const auto ch = al_if(al_truthy(cap_next), [&]() { return xar_cap_cc(cc); }, [&]() { return al_bytes_byte(cc); });
      return xar_pascal_loop(s, al_fx_add(i, int64_t{1}), n, nullptr, al_cons(ch, acc));
    } else {
      const auto tok = xar_san_special(cc, true, (!al_is_null(acc)));
      return xar_pascal_loop(s, al_fx_add(i, int64_t{1}), n, true, al_cons(tok, acc));
    }
  }
}

/// Sanitize a raw type or variant name into a keyword-safe PascalCase identifier.
[[nodiscard]] AlVal xar_pascal_ident(auto raw, auto kw) {
  const auto base = xar_pascal_loop(raw, int64_t{0}, al_len(raw), true, nullptr);
  return xar_fix_ident_head(base, kw);
}

/// Sanitize dotted module segments and join them with `_` for flattened single-file Py/JS prefixes.
[[nodiscard]] std::string xar_mod_flat_segs_loop(XarStrList segs, std::string lang, AlMap kw, XarStrList acc) {
  if (al_list_empty(segs)) {
    return al_string_join(al_reverse(acc), "_");
  } else {
    return xar_mod_flat_segs_loop(
      al_tail(segs),
      lang,
      kw,
      al_cons(xar_sanitize_ident(al_head(segs), lang, kw), acc)
    );
  }
}

/// Convert dotted module segments into concatenated PascalCase tokens for flattened Py/JS type
/// prefixes.
[[nodiscard]] std::string xar_mod_pascal_segs_loop(XarStrList segs, AlMap kw, XarStrList acc) {
  if (al_list_empty(segs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto p = xar_pascal_loop(al_head(segs), int64_t{0}, al_len(al_head(segs)), true, nullptr);
    return xar_mod_pascal_segs_loop(al_tail(segs), kw, al_cons(xar_fix_ident_head(p, kw), acc));
  }
}

/// Build the flattened `mod_sub` value prefix used when lowering inline modules into top-level Py/JS
/// code.
[[nodiscard]] std::string xar_mod_flat_pfx(std::string mlow, std::string lang, AlMap kw) {
  const auto segs = xar_split_dot_loop(mlow, int64_t{0}, al_len(mlow), int64_t{0}, {});
  return xar_mod_flat_segs_loop(segs, lang, kw, {});
}

/// Build the flattened PascalCase type prefix used when lowering inline module types into Py/JS.
[[nodiscard]] std::string xar_mod_pascal_pfx(std::string mlow, AlMap kw) {
  const auto segs = xar_split_dot_loop(mlow, int64_t{0}, al_len(mlow), int64_t{0}, {});
  return xar_mod_pascal_segs_loop(segs, kw, {});
}

/// Check whether a lowercased module name was declared inline in the current file's symbol table.
[[nodiscard]] AlVal xar_inline_mod_p(auto mlow, auto stbl) {
  return ((!al_is_null(stbl)) && (!al_is_null(mlow)) && al_has(stbl, al_cat("__inline_mod_", mlow)));
}

/// Check whether a lowercased alias name collides with the root namespace segment of any inline module.
[[nodiscard]] AlVal xar_inline_mod_root_p(auto alow, auto stbl) {
  return ((!al_is_null(stbl)) &&
    (!al_is_null(alow)) &&
    al_has(stbl, al_cat("__inline_mod_root_", alow)));
}

/// Resolve a TypeScript qualified `alias/member` reference to its effective prefix (`alias` rename for
/// disambiguated external ES imports, or full `a.b` namespace path when an inline alias collides with
/// an inline module root).
[[nodiscard]] std::tuple<AlVal, AlVal> xar_ts_resolve_alias_pfx(auto raw, auto env, auto stbl) {
  if (al_is_null(env) || al_is_null(stbl)) {
    return std::make_tuple(nullptr, nullptr);
  } else {
    const auto n = al_len(raw);
    const auto sl = xar_core_m_sym_slash(raw, n);
    if ((sl > int64_t{0}) &&
      (al_fx_add(sl, int64_t{1}) < n) &&
      (!(al_truthy(xar_top_slash_sym_p(raw, xar_env_kw(al_narrow<std::vector<AlVal>>(env))))))) {
      const auto pfx = al_string_downcase(al_sub(raw, int64_t{0}, sl));
      const auto mem = al_sub(raw, al_fx_add(sl, int64_t{1}), n);
      const auto al = xar_env_aliases(al_narrow<std::vector<AlVal>>(env));
      const auto ts_al = al_if(al_is_null(al), [&]() { return nullptr; }, [&]() { return al_get(al, al_cat("__ts_alias_", pfx)); });
      if (!al_is_null(ts_al)) {
        return std::make_tuple(ts_al, mem);
      } else {
        const auto tm = al_if(al_is_null(al), [&]() { return nullptr; }, [&]() { return al_get(al, pfx); });
        if ((!al_is_null(tm)) &&
          al_truthy(xar_inline_mod_p(tm, stbl)) &&
          al_truthy(xar_inline_mod_root_p(pfx, stbl))) {
          return std::make_tuple(xar_fmt_mod_path(tm, "ts", xar_env_kw(al_narrow<std::vector<AlVal>>(env))), mem);
        } else {
          return std::make_tuple(nullptr, nullptr);
        }
      }
    } else {
      return std::make_tuple(nullptr, nullptr);
    }
  }
}

/// Check whether an inline module defines a given value/function/accessor symbol.
[[nodiscard]] AlVal xar_mod_has_def_p(auto mlow, auto syml, auto stbl) {
  return al_and(
    (!al_is_null(stbl)),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(mlow)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto md = al_get(stbl, al_cat("__mod_defs_", mlow));
            return ((!al_is_null(md)) && al_has(md, syml));
          }();
        }
      );
    }
  );
}

/// Check whether an inline module declares a given struct, type alias, or algebraic data type/variant.
[[nodiscard]] AlVal xar_mod_has_type_p(auto mlow, auto syml, auto stbl) {
  return ((!al_is_null(stbl)) &&
    (!al_is_null(mlow)) &&
    al_has(stbl, al_cat("__mod_type_", mlow, "/", syml)));
}

/// Return true when a raw type/variant name was declared directly at top level (never a module member).
[[nodiscard]] AlVal xar_top_type_p(auto raw, auto stbl) {
  return ((!al_is_null(stbl)) && al_has(stbl, al_cat("__top_type_", al_string_downcase(raw))));
}

/// Resolve a qualified, module-local, or unqualified-imported symbol to its owning inline module and
/// bare member name.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_resolve_mod_sym(auto raw, auto is_type, auto env, auto stbl) {
  if (al_is_null(stbl)) {
    return std::make_tuple(nullptr, nullptr);
  } else {
    const auto low = al_string_downcase(raw);
    const auto cm = xar_env_curmod(al_narrow<std::vector<AlVal>>(env));
    if (al_truthy(is_type) && al_truthy(xar_mod_has_type_p(cm, low, stbl))) {
      return std::make_tuple(cm, raw);
    } else {
      const auto n = al_len(raw);
      const auto sl = xar_core_m_sym_slash(raw, n);
      if ((sl > int64_t{0}) && (al_fx_add(sl, int64_t{1}) < n)) {
        const auto pfx = al_string_downcase(al_sub(raw, int64_t{0}, sl));
        const auto mem = al_sub(raw, al_fx_add(sl, int64_t{1}), n);
        const auto al = xar_env_aliases(al_narrow<std::vector<AlVal>>(env));
        const auto tm = al_if(al_is_null(al), [&]() { return pfx; }, [&]() { return al_map_get_or(al, pfx, pfx); });
        if (al_truthy(xar_inline_mod_p(tm, stbl)) &&
          (!(al_truthy(xar_top_slash_sym_p(raw, xar_env_kw(al_narrow<std::vector<AlVal>>(env)))))) &&
          (!(al_truthy(is_type) &&
            (!(al_truthy(xar_mod_has_type_p(tm, al_string_downcase(mem), stbl)))) &&
            al_truthy(xar_top_type_p(raw, stbl))))) {
          return std::make_tuple(tm, mem);
        } else {
          return std::make_tuple(nullptr, nullptr);
        }
      } else {
        const auto hit_cm = al_if(al_truthy(is_type), [&]() { return xar_mod_has_type_p(cm, low, stbl); }, [&]() { return xar_mod_has_def_p(cm, low, stbl); });
        if (al_truthy(hit_cm)) {
          return std::make_tuple(cm, raw);
        } else {
          const auto uq = xar_env_unqual(al_narrow<std::vector<AlVal>>(env));
          const auto tm = al_if(al_is_null(uq), [&]() { return nullptr; }, [&]() { return al_get(uq, low); });
          if (al_truthy(xar_inline_mod_p(tm, stbl))) {
            return std::make_tuple(tm, raw);
          } else {
            return std::make_tuple(nullptr, nullptr);
          }
        }
      }
    }
  }
}

/// Return the collision-resolved `__pascal_<key>` base recorded by the pre-scan, or NAME's plain
/// PascalCase spelling when the symbol table has no entry.
// local
[[nodiscard]] AlVal xar_core_m_pascal_base(auto stbl, auto key, auto name) {
  const auto hit = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__pascal_", key)); });
  if (al_is_null(hit)) {
    return xar_pascal_loop(name, int64_t{0}, al_len(name), true, nullptr);
  } else {
    return hit;
  }
}

/// Look up the PascalCase base the enclosing inline module declared for a type name, or nil outside a
/// module or when the module declares no such type.
// local
[[nodiscard]] AlVal xar_core_m_curmod_pascal(auto raw, auto env, auto stbl) {
  const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_curmod(al_narrow<std::vector<AlVal>>(env)); });
  if ((!al_is_null(cm)) && (!al_is_null(stbl))) {
    return al_get(stbl, al_cat("__pascal_", cm, "/", al_string_downcase(raw)));
  } else {
    return nullptr;
  }
}

/// Resolve a type/variant name to its collision-free PascalCase identifier, prefixing inline-module
/// types in Py/JS and honoring module-local declaration casing and colliding TS namespace aliases.
[[nodiscard]] AlVal xar_lookup_pascal_in(auto raw, auto env, auto stbl, auto kw, auto lang) {
  if (al_truthy(xar_str_eq2(lang, "py", "js"))) {
    const auto [tmod, mem] = xar_resolve_mod_sym(raw, true, env, stbl);
    if (!al_is_null(tmod)) {
      const auto mbase = xar_core_m_pascal_base(stbl, al_cat(tmod, "/", al_string_downcase(mem)), mem);
      return xar_fix_ident_head(
        al_cat(xar_mod_pascal_pfx(tmod, al_narrow<AlMap>(kw)), "__", mbase),
        kw
      );
    } else {
      return xar_lookup_pascal(raw, stbl, kw);
    }
  } else if (al_equal(lang, "ts")) {
    const auto hit_cm = xar_core_m_curmod_pascal(raw, env, stbl);
    if (!al_is_null(hit_cm)) {
      return xar_fix_ident_head(hit_cm, kw);
    } else if (al_truthy(xar_top_type_p(raw, stbl))) {
      return xar_lookup_pascal(raw, stbl, kw);
    } else {
      const auto [tpfx, mem] = xar_ts_resolve_alias_pfx(raw, env, stbl);
      if (!al_is_null(tpfx)) {
        const auto al = xar_env_aliases(al_narrow<std::vector<AlVal>>(env));
        const auto sl = xar_last_slash_loop(raw, int64_t{0}, al_len(raw), int64_t{-1});
        const auto pfx_low = al_string_downcase(al_sub(raw, int64_t{0}, sl));
        const auto tm = al_if(al_is_null(al), [&]() { return nullptr; }, [&]() { return al_get(al, pfx_low); });
        const auto qlow = al_if(al_is_null(tm), [&]() { return al_string_downcase(mem); }, [&]() { return al_cat(tm, "/", al_string_downcase(mem)); });
        const auto mbase = xar_core_m_pascal_base(stbl, qlow, mem);
        return al_cat(tpfx, ".", xar_fix_ident_head(mbase, kw));
      } else {
        return xar_lookup_pascal(raw, stbl, kw);
      }
    }
  } else {
    const auto hit_cm = xar_core_m_curmod_pascal(raw, env, stbl);
    if (!al_is_null(hit_cm)) {
      return xar_fix_ident_head(hit_cm, kw);
    } else {
      return xar_lookup_pascal(raw, stbl, kw);
    }
  }
}

/// Look up a type or variant's collision-resolved PascalCase name in the symbol table, supporting
/// `mod/Type` paths only when the prefix is a declared module/alias and the name is not a top-level bare type.
[[nodiscard]] AlVal xar_lookup_pascal(auto raw, auto stbl, auto kw) {
  const auto n = al_len(raw);
  const auto sl = xar_core_m_sym_slash(raw, n);
  if ((sl > int64_t{0}) &&
    (al_fx_add(sl, int64_t{1}) < n) &&
    al_truthy(xar_qual_prefix_ok(raw, al_sub(raw, int64_t{0}, sl), kw)) &&
    (!(al_truthy(xar_top_type_p(raw, stbl))))) {
    const auto pfx = al_sub(raw, int64_t{0}, sl);
    const auto mem = al_sub(raw, al_fx_add(sl, int64_t{1}), n);
    const auto lang = xar_kw_lang_from_map(kw);
    const auto sep = (al_equal(lang, "rust") ? "::" : ".");
    const auto mbase = xar_core_m_pascal_base(stbl, al_string_downcase(raw), mem);
    return al_cat(xar_fmt_mod_path(pfx, lang, al_narrow<AlMap>(kw)), sep, xar_fix_ident_head(mbase, kw));
  } else {
    return xar_fix_ident_head(xar_core_m_pascal_base(stbl, al_string_downcase(raw), raw), kw);
  }
}

/// Scope env: (vec rmap used kw curmod aliases unqual)
/// Create a fresh scope environment initialized with the target language's plain keyword map.
[[nodiscard]] AlVal xar_env_empty(auto lang) {
  return std::vector<AlVal>{
    AlMap{},
    AlMap{},
    xar_kw_map(al_narrow<std::string>(lang)),
    nullptr,
    AlMap{},
    AlMap{},
  };
}

/// Create a fresh scope environment initialized with the program's injective-mangled keyword map from
/// the symbol table.
[[nodiscard]] AlVal xar_env_empty_s(auto lang, auto stbl) {
  return std::vector<AlVal>{
    AlMap{},
    AlMap{},
    xar_stbl_kw(stbl, al_narrow<std::string>(lang)),
    nullptr,
    AlMap{},
    AlMap{},
  };
}

/// Read the raw-symbol-to-rendered-identifier rename map from a scope environment vector.
[[nodiscard]] AlVal xar_env_rmap(std::vector<AlVal> env) {
  return al_at_c<0>(env);
}

/// Read the set of rendered identifiers already bound in the current lexical scope.
[[nodiscard]] AlVal xar_env_used(std::vector<AlVal> env) {
  return al_at_c<1>(env);
}

/// Read the keyword and injective-mangling table from a scope environment vector.
[[nodiscard]] AlVal xar_env_kw(std::vector<AlVal> env) {
  return al_at_c<2>(env);
}

/// Read the enclosing inline module name (or nil at top level) from a scope environment.
[[nodiscard]] AlVal xar_env_curmod(std::vector<AlVal> env) {
  return al_vec_get_or(env, int64_t{3}, nullptr);
}

/// Read the import-alias map (`alias -> module`) from a scope environment.
[[nodiscard]] AlVal xar_env_aliases(std::vector<AlVal> env) {
  return al_vec_get_or(env, int64_t{4}, nullptr);
}

/// Read the unqualified-import map (`member -> module`) from a scope environment.
[[nodiscard]] AlVal xar_env_unqual(std::vector<AlVal> env) {
  return al_vec_get_or(env, int64_t{5}, nullptr);
}

/// Return a copy of the scope environment updated with a new module context, import aliases, and
/// unqualified imports.
[[nodiscard]] std::vector<AlVal> xar_env_with_mod(std::vector<AlVal> env, auto curmod, auto aliases, auto unqual) {
  return std::vector<AlVal>{
    xar_env_rmap(env),
    xar_env_used(env),
    xar_env_kw(env),
    curmod,
    aliases,
    unqual,
  };
}

/// Return a copy of the scope environment with an updated set of used rendered names.
[[nodiscard]] std::vector<AlVal> xar_env_with_used(std::vector<AlVal> env, auto used) {
  return std::vector<AlVal>{
    xar_env_rmap(env),
    used,
    xar_env_kw(env),
    xar_env_curmod(env),
    xar_env_aliases(env),
    xar_env_unqual(env),
  };
}

/// Merge a list of rendered identifier names into a `used` set to prevent inner shadow collisions.
[[nodiscard]] XarStrSet xar_merge_used_loop(XarStrList ks, XarStrSet dst) {
  if (al_list_empty(ks)) {
    return dst;
  } else {
    return xar_merge_used_loop(al_tail(ks), al_put(dst, al_head(ks), true));
  }
}

/// Pick the lowest unused `base_N` suffix that collides with neither local bindings nor program-wide
/// mangled names.
[[nodiscard]] AlVal xar_env_fresh_loop(auto base, auto k, auto used, auto kw) {
  const auto cand = al_cat(base, "_", al_str(k));
  if (al_has(used, cand) || al_has(kw, al_cat("out: ", cand))) {
    return xar_env_fresh_loop(base, al_fx_add(k, int64_t{1}), used, kw);
  } else {
    return cand;
  }
}

/// Allocate a lexical binder in the scope environment, deduplicating shadows and renaming away from
/// renderer-internal names.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_env_alloc(auto raw_sym, auto env, auto lang, auto dedup_always) {
  const auto raw = al_if(al_is_sym(raw_sym), [&]() { return al_str(raw_sym); }, [&]() { return "_v"; });
  const auto kw = xar_env_kw(al_narrow<std::vector<AlVal>>(env));
  const auto base = xar_sanitize_ident(raw, lang, kw);
  const auto rmap = xar_env_rmap(al_narrow<std::vector<AlVal>>(env));
  const auto used = xar_env_used(al_narrow<std::vector<AlVal>>(env));
  const auto need_fresh = al_or(
    al_and(
      al_or(xar_is_camel(lang), [&]() -> AlVal { return dedup_always; }),
      [&]() -> AlVal {
        return al_has(used, base);
      }
    ),
    [&]() -> AlVal {
      return al_or(
        al_and(dedup_always, [&]() -> AlVal { return al_has(used, base); }),
        [&]() -> AlVal {
          return al_has(kw, al_cat("int: ", base));
        }
      );
    }
  );
  const auto chosen = al_if(al_truthy(need_fresh), [&]() { return xar_env_fresh_loop(base, int64_t{2}, used, kw); }, [&]() { return base; });
  const auto nrmap = al_put(rmap, raw, chosen);
  const auto nused = al_put(al_put(used, chosen, true), al_cat("__xar_loc_", raw), true);
  return std::make_tuple(chosen, std::vector<AlVal>{
    nrmap,
    nused,
    kw,
    xar_env_curmod(al_narrow<std::vector<AlVal>>(env)),
    xar_env_aliases(al_narrow<std::vector<AlVal>>(env)),
    xar_env_unqual(al_narrow<std::vector<AlVal>>(env)),
  });
}

/// Collect the `__xar_loc_*` shadow markers from a `used` map so a rebuilt body scope keeps knowing
/// which raw names a binder masks.
[[nodiscard]] AlVal xar_env_loc_marks_loop(auto ks, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else if ((al_len(al_head(ks)) >= int64_t{10}) &&
    al_equal(al_sub(al_head(ks), int64_t{0}, int64_t{10}), "__xar_loc_")) {
    return xar_env_loc_marks_loop(al_tail(ks), al_cons(al_head(ks), acc));
  } else {
    return xar_env_loc_marks_loop(al_tail(ks), acc);
  }
}

/// Return the `__xar_loc_*` marker keys of a `used` map.
[[nodiscard]] AlVal xar_env_loc_marks(auto used) {
  if (al_is_null(used)) {
    return nullptr;
  } else {
    return xar_env_loc_marks_loop(al_map_keys(used), nullptr);
  }
}

/// Allocate a binder like `xar-env-alloc`, keeping wildcard `_` unrenamed unless deduplication is
/// forced.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_env_alloc_wild(auto raw_sym, auto env, auto lang, auto dedup_always) {
  const auto raw = al_if(al_is_sym(raw_sym), [&]() { return al_str(raw_sym); }, [&]() { return "_"; });
  if (al_equal(raw, "_") && (!al_truthy(dedup_always))) {
    return std::make_tuple("_", env);
  } else {
    return xar_env_alloc(raw_sym, env, lang, dedup_always);
  }
}

/// Resolve a symbol reference through lexical renames and module scoping, optionally qualifying a
/// bare Rust trait method with an unambiguous bound in scope.
[[nodiscard]] AlVal xar_env_lookup_in_opt(auto raw, auto env, auto stbl, auto lang, bool qual_bound) {
  const auto hit = al_get(xar_env_rmap(al_narrow<std::vector<AlVal>>(env)), raw);
  if (al_truthy(hit) && (!(al_equal(lang, "rust") && al_equal(hit, "_")))) {
    return hit;
  } else if (al_truthy(xar_str_eq2(lang, "py", "js"))) {
    const auto [tmod, mem] = xar_resolve_mod_sym(raw, nullptr, env, stbl);
    if (!al_is_null(tmod)) {
      const auto kw = xar_env_kw(al_narrow<std::vector<AlVal>>(env));
      return xar_fix_ident_head(
        al_cat(xar_mod_flat_pfx(tmod, al_narrow<std::string>(lang), kw), "__", xar_sanitize_ident(mem, lang, kw)),
        kw
      );
    } else {
      return xar_sanitize_ident(raw, lang, xar_env_kw(al_narrow<std::vector<AlVal>>(env)));
    }
  } else if (al_equal(lang, "ts")) {
    const auto [tpfx, mem] = xar_ts_resolve_alias_pfx(raw, env, stbl);
    if (!al_is_null(tpfx)) {
      const auto kw = xar_env_kw(al_narrow<std::vector<AlVal>>(env));
      return al_cat(tpfx, ".", xar_sanitize_ident(mem, "ts", kw));
    } else {
      const auto kw = xar_env_kw(al_narrow<std::vector<AlVal>>(env));
      const auto low = al_string_downcase(raw);
      const auto cm = xar_env_curmod(al_narrow<std::vector<AlVal>>(env));
      const auto uq = xar_env_unqual(al_narrow<std::vector<AlVal>>(env));
      const auto has_tr = ((!al_is_null(stbl)) && al_has(stbl, "__has_traits"));
      const auto tm = al_if((al_is_null(uq) || (!al_truthy(has_tr))), [&]() { return nullptr; }, [&]() { return al_get(uq, low); });
      const auto cm_tkey = al_if((al_truthy(has_tr) && (!al_is_null(cm))), [&]() { return xar_method_trait(al_cat(cm, "/", low), stbl); }, [&]() { return nullptr; });
      const auto cm_ext_fwd = al_and(
        (!al_is_null(cm_tkey)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto recs = xar_trait_impl_recs(cm_tkey, stbl);
            return ((!al_is_null(recs)) && (!(al_equal(xar_impl_rec_mod(xar_list_last(recs)), cm))));
          }();
        }
      );
      if ((!al_is_null(tm)) && al_truthy(xar_inline_mod_p(tm, stbl))) {
        return al_cat(xar_fmt_mod_path(tm, "ts", kw), ".", xar_sanitize_ident(raw, "ts", kw));
      } else if (al_truthy(cm_ext_fwd)) {
        return al_cat(xar_fmt_mod_path(cm, "ts", kw), ".", xar_sanitize_ident(raw, "ts", kw));
      } else {
        return xar_sanitize_ident(raw, lang, kw);
      }
    }
  } else if (al_equal(lang, "rust")) {
    const auto kw = xar_env_kw(al_narrow<std::vector<AlVal>>(env));
    const auto id = xar_sanitize_ident(raw, lang, kw);
    const auto tv = al_if(qual_bound, [&]() { return xar_cur_bound_tv_in(raw, env, stbl); }, [&]() { return nullptr; });
    const auto cm = xar_env_curmod(al_narrow<std::vector<AlVal>>(env));
    if (!al_is_null(tv)) {
      return al_cat(tv, "::", xar_sanitize_ident(xar_key_base(raw), lang, kw));
    } else if (al_equal(id, "_")) {
      return "_wild";
    } else if ((!al_is_null(cm)) &&
      (!al_is_null(stbl)) &&
      al_has(stbl, "__has_traits") &&
      (al_bytes_find_byte(raw, int64_t{0}, int64_t{47}) < int64_t{0}) &&
      (!(al_truthy(xar_mod_has_def_p(cm, al_string_downcase(raw), stbl)))) &&
      al_truthy([&]() -> AlVal {
        const auto [tl, mlow] = xar_method_trait_in(raw, env, stbl);
        return al_and(
          (!al_is_null(tl)),
          [&]() -> AlVal {
            return al_and(
              al_is_null(xar_trait_key_mod(tl, stbl)),
              [&]() -> AlVal {
                return xar_trait_owns_method_p(tl, mlow, stbl);
              }
            );
          }
        );
      }())) {
      return al_cat("crate::", id);
    } else {
      return id;
    }
  } else {
    return xar_sanitize_ident(raw, lang, xar_env_kw(al_narrow<std::vector<AlVal>>(env)));
  }
}

/// Resolve a symbol reference through lexical renames first, then inline-module flattening (Py/JS) or
/// colliding TS namespace alias expansion, then base sanitization.
[[nodiscard]] AlVal xar_env_lookup_in(auto raw, auto env, auto stbl, auto lang) {
  return xar_env_lookup_in_opt(raw, env, stbl, lang, true);
}

/// Look up a symbol's rendered identifier in the current lexical environment without inline-module
/// resolution.
[[nodiscard]] AlVal xar_env_lookup(auto sym, auto env, auto lang) {
  return xar_env_lookup_in(al_str(sym), env, nullptr, lang);
}

/// Look up a raw symbol string's rendered identifier in the current lexical environment.
[[nodiscard]] AlVal xar_env_lookup_str(auto raw, auto env, auto lang) {
  return xar_env_lookup_in(raw, env, nullptr, lang);
}

/// Exclude the reader's two distinguished constants from identifier mangling.
// local
[[nodiscard]] bool xar_mangle_symbol_p(auto x) {
  return (al_is_sym(x) && (!al_is_null(x)) && (!(al_eq(x, true))));
}

/// Walk list spines directly, saving a continuation only for a compound child with remaining siblings.
// local
// !unique: seen: (!map any bool)
[[nodiscard]] XarStrList xar_collect_syms(auto x, std::vector<AlVal> stk, std::unordered_map<AlVal, bool> seen, XarStrList acc) {
  if (al_is_pair(x)) {
    const auto head = al_head(x);
    const auto tail = al_tail(x);
    if (al_is_pair(head) || al_is_vec(head)) {
      return xar_collect_syms(
        head,
        al_if(al_is_null(tail), [&]() { return stk; }, [&]() { return al_cons(tail, stk); }),
        seen,
        acc
      );
    } else if (xar_mangle_symbol_p(head) && (!(al_has(seen, head)))) {
      return xar_collect_syms(tail, stk, al_put(seen, head, true), al_cons(al_str(head), acc));
    } else {
      return xar_collect_syms(tail, stk, seen, acc);
    }
  } else if (al_is_vec(x)) {
    return xar_collect_syms(xar_vec_to_list(x), stk, seen, acc);
  } else {
    const auto found = (xar_mangle_symbol_p(x) && (!(al_has(seen, x))));
    if (al_list_empty(stk)) {
      return al_reverse(al_if(al_truthy(found), [&]() { return al_cons(al_str(x), acc); }, [&]() { return acc; }));
    } else if (al_truthy(found)) {
      return xar_collect_syms(
        al_head(stk),
        al_tail(stk),
        al_put(seen, x, true),
        al_cons(al_str(x), acc)
      );
    } else {
      return xar_collect_syms(al_head(stk), al_tail(stk), seen, acc);
    }
  }
}

/// Find the lowest `base_N` candidate unused by both already-assigned names and every symbol's base
/// form.
[[nodiscard]] std::string xar_mangle_fresh(std::string base, int64_t k, AlMap taken, XarStrSet bases) {
  const auto cand = al_cat(base, "_", al_str(k));
  if (al_has(taken, cand) || al_has(bases, cand)) {
    return xar_mangle_fresh(base, al_fx_add(k, int64_t{1}), taken, bases);
  } else {
    return cand;
  }
}

/// Seed the taken-name table with all `al_*` runtime helper names so user identifiers never shadow
/// emitted helpers.
[[nodiscard]] AlMap xar_mangle_reserved([[maybe_unused]] std::string lang) {
  return xar_list_to_set(xar_helper_names());
}

/// Identifiers the renderer itself emits (quote/cons helpers, prelude names, host-language builtins it calls). A user
/// name that sanitizes onto one of them is renamed (`sym` -> `sym_2`), so user code can never capture or forge a helper;
/// the builtin that legitimately owns the name (not defined by the program) keeps it.
[[nodiscard]] XarStrSet xar_internal_names() {
  return xar_list_to_set(
    al_list(
      "sym",
      "cons",
      "head",
      "tail",
      "concat",
      "apply",
      "isStruct",
      "raise_err",
      "catch_return",
      "return_val",
      "string_to_symbol",
      "map_put",
      "map_del",
      "force",
      "par_let",
      "parLet",
      "print",
      "str",
      "int",
      "list",
      "sum",
      "max",
      "min",
      "abs",
      "len",
      "isinstance",
      "float",
      "bool",
      "range",
      "dict",
      "set",
      "tuple",
      "String",
      "Number",
      "BigInt",
      "Math",
      "Array",
      "Map",
      "Error",
      "Object",
      "TextEncoder",
      "TextDecoder",
      "Float32Array",
      "Float64Array",
      "Int32Array",
      "Uint8Array",
      "Infinity",
      "NaN",
      "undefined",
      "vec",
      "Vec",
      "Some",
      "None",
      "Ok",
      "Err",
      "Box",
      "Val",
      "Option",
      "Result",
      "String",
      "f64",
      "i64",
      "AlienTruthy",
      "is_alien_truthy",
      "alien_truthy_always"
    )
  );
}

/// Record every final program-wide mangled identifier under `out: <name>` so local fresh-name
/// allocation avoids them.
[[nodiscard]] AlMap xar_mangle_marks(XarStrList ks, AlMap kw) {
  if (al_list_empty(ks)) {
    return kw;
  } else {
    return xar_mangle_marks(al_tail(ks), al_put(kw, al_cat("out: ", al_head(ks)), true));
  }
}

/// Names of top-level defs (raw), anywhere in the program including module bodies.
[[nodiscard]] AlVal xar_user_defs_loop(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto f = al_head(stk);
    const auto rest = al_tail(stk);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)))) {
      return xar_user_defs_loop(rest, acc);
    } else if ((al_eq(al_head(f), al_sym("def")) ||
        al_eq(al_head(f), al_sym("defun")) ||
        al_eq(al_head(f), al_sym("def-")) ||
        al_eq(al_head(f), al_sym("defun-local"))) &&
      al_is_pair(al_tail(f)) &&
      al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) {
      const auto [_fsym, fraw, _tps] = xar_split_fn_hdr(al_head(al_tail(f)));
      return xar_user_defs_loop(rest, al_put(acc, fraw, true));
    } else if (al_eq(al_head(f), al_sym("defmacro")) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(al_tail(f)))) {
      return xar_user_defs_loop(rest, al_put(acc, al_str(al_head(al_tail(f))), true));
    } else if (al_eq(al_head(f), al_sym("module")) && al_is_pair(al_tail(f))) {
      return xar_user_defs_loop(xar_append_fast(al_tail(al_tail(f)), rest), acc);
    } else {
      return xar_user_defs_loop(rest, acc);
    }
  }
}

/// Declared module names and import aliases (lowercase), for the `p/m` qualification rule.
[[nodiscard]] AlVal xar_qual_mods_loop(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto f = al_head(stk);
    const auto rest = al_tail(stk);
    if (!(al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(al_tail(f))))) {
      return xar_qual_mods_loop(rest, acc);
    } else if (al_eq(al_head(f), al_sym("module"))) {
      return xar_qual_mods_loop(
        xar_append_fast(al_tail(al_tail(f)), rest),
        al_put(acc, al_cat("qm: ", al_string_downcase(al_str(al_head(al_tail(f))))), true)
      );
    } else if (al_eq(al_head(f), al_sym("import"))) {
      const auto [has_al, alias, _ho, _on] = xar_parse_import_opts(al_tail(al_tail(f)), nullptr, nullptr, nullptr, nullptr);
      const auto a1 = al_put(acc, al_cat("qm: ", al_string_downcase(al_str(al_head(al_tail(f))))), true);
      return xar_qual_mods_loop(
        rest,
        al_if((al_truthy(has_al) && al_is_sym(alias)), [&]() { return al_put(a1, al_cat("qm: ", al_string_downcase(al_str(alias))), true); }, [&]() { return a1; })
      );
    } else {
      return xar_qual_mods_loop(rest, acc);
    }
  }
}

/// Insert a list of keys into a map under a shared string prefix (e.g. `int: ` for internal names).
[[nodiscard]] AlMap xar_mangle_marks_pfx(XarStrList ks, std::string pfx, AlMap kw) {
  if (al_list_empty(ks)) {
    return kw;
  } else {
    return xar_mangle_marks_pfx(al_tail(ks), pfx, al_put(kw, al_cat(pfx, al_head(ks)), true));
  }
}

/// Precompute sanitized target-language base identifiers in one pass, returning both the occupied base set and raw-to-base map for collision avoidance.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_mangle_bases_and_map(XarStrList names, std::string lang, AlMap kw, XarStrSet bases, XarStrMap bmap) {
  if (al_list_empty(names)) {
    return std::make_tuple(bases, bmap);
  } else {
    const auto raw = al_head(names);
    const auto b = xar_sanitize_ident_base(raw, lang, kw);
    return xar_mangle_bases_and_map(
      al_tail(names),
      lang,
      kw,
      al_put(bases, b, true),
      al_put(bmap, raw, b)
    );
  }
}

/// Assign injective `mg:` renames across all program symbols while allowing non-redefined builtins to
/// keep internal host names.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_mangle_assign2(XarStrList names, std::string lang, AlMap kw, XarStrSet bases, XarStrMap bmap, AlMap taken, XarStrMap ov, XarStrMap scache, XarStrSet udefs, XarStrSet inames) {
  if (al_list_empty(names)) {
    return std::make_tuple(taken, ov, scache);
  } else {
    const auto raw = al_head(names);
    const auto b = al_get(bmap, raw);
    const auto owner_ok = (al_equal(al_get(taken, b), al_sym("internal")) && al_is_null(al_get(udefs, raw)));
    const auto cacheable = (al_bytes_find_byte(raw, int64_t{0}, int64_t{47}) < int64_t{0});
    if (al_equal(raw, "_") || (!(al_has(taken, b))) || al_truthy(owner_ok)) {
      return xar_mangle_assign2(
        al_tail(names),
        lang,
        kw,
        bases,
        bmap,
        al_put(taken, b, raw),
        ov,
        al_if(al_truthy(cacheable), [&]() { return al_put(scache, raw, b); }, [&]() { return scache; }),
        udefs,
        inames
      );
    } else {
      const auto cand = xar_mangle_fresh(b, int64_t{2}, taken, bases);
      return xar_mangle_assign2(
        al_tail(names),
        lang,
        kw,
        bases,
        bmap,
        al_put(taken, cand, raw),
        al_put(ov, al_cat("mg: ", raw), cand),
        al_if(al_truthy(cacheable), [&]() { return al_put(scache, raw, cand); }, [&]() { return scache; }),
        udefs,
        inames
      );
    }
  }
}

/// Tag renderer-internal and host-builtin names in the taken map so user defs colliding with them get
/// renamed.
[[nodiscard]] AlMap xar_mark_internal(XarStrList ks, AlMap taken) {
  if (al_list_empty(ks)) {
    return taken;
  } else {
    return xar_mark_internal(al_tail(ks), al_put(taken, al_head(ks), al_sym("internal")));
  }
}

/// Record one `tl:` mark for a slash-bearing top-level name, unless the module its prefix names
/// defines that exact member itself, so genuine `module/member` references keep splitting.
[[nodiscard]] AlVal xar_top_slash_mark_one(auto nm, auto stbl, auto kw) {
  const auto low = al_string_downcase(nm);
  const auto n = al_len(low);
  const auto sl = xar_last_slash_loop(low, int64_t{0}, n, int64_t{-1});
  if ((sl > int64_t{0}) &&
    (al_fx_add(sl, int64_t{1}) < n) &&
    (!(al_truthy(xar_mod_has_def_p(
      al_sub(low, int64_t{0}, sl),
      al_sub(low, al_fx_add(sl, int64_t{1}), n),
      stbl
    )))) &&
    (!(al_truthy(xar_mod_has_type_p(
      al_sub(low, int64_t{0}, sl),
      al_sub(low, al_fx_add(sl, int64_t{1}), n),
      stbl
    ))))) {
    return al_put(kw, al_cat("tl: ", low), true);
  } else {
    return kw;
  }
}

/// Mark a top-level struct's field accessors and updaters (`X-field`, `X-with-field`) so they stay
/// whole names when the struct's own name contains a slash.
[[nodiscard]] AlVal xar_top_slash_field_marks(auto base, auto fields, auto stbl, auto kw) {
  if (al_is_null(fields)) {
    return kw;
  } else {
    const auto f = al_string_downcase(al_str(al_head(fields)));
    return xar_top_slash_field_marks(
      base,
      al_tail(fields),
      stbl,
      xar_top_slash_mark_one(
        al_cat(base, "-with-", f),
        stbl,
        xar_top_slash_mark_one(al_cat(base, "-", f), stbl, kw)
      )
    );
  }
}

/// Walk the symbol table and mark every slash-bearing top-level declaration plus its derived
/// `make-`/`-p`/field helpers, so `|m/s-x|` reads as an accessor of top-level `|m/s|`, not module `m`.
[[nodiscard]] AlVal xar_top_slash_marks_loop(auto ks, auto stbl, auto kw) {
  if (al_is_null(ks)) {
    return kw;
  } else {
    const auto k = al_head(ks);
    if ((al_len(k) > int64_t{11}) &&
      al_equal(al_sub(k, int64_t{0}, int64_t{11}), "__top_type_") &&
      (xar_last_slash_loop(k, int64_t{11}, al_len(k), int64_t{-1}) > int64_t{0})) {
      const auto base = al_sub(k, int64_t{11}, al_len(k));
      const auto kw1 = xar_top_slash_mark_one(base, stbl, kw);
      const auto kw2 = xar_top_slash_mark_one(al_cat("make-", base), stbl, kw1);
      const auto kw3 = xar_top_slash_mark_one(al_cat(base, "-p"), stbl, kw2);
      return xar_top_slash_marks_loop(
        al_tail(ks),
        stbl,
        xar_top_slash_field_marks(base, al_get(stbl, base), stbl, kw3)
      );
    } else {
      return xar_top_slash_marks_loop(al_tail(ks), stbl, kw);
    }
  }
}

/// Seed a keyword table with the program's top-level slash-name marks before any identifier is
/// sanitized, so mangling and rendering agree on which names are module-qualified.
[[nodiscard]] AlVal xar_top_slash_marks(auto stbl, auto kw) {
  if (al_is_null(stbl)) {
    return kw;
  } else {
    return xar_top_slash_marks_loop(al_map_keys(stbl), stbl, kw);
  }
}

/// Collect the raw `make-<struct>` constructor names the Rust backend synthesizes. They never appear as symbols in
/// the source, so without them the mangling table is not injective over the names actually emitted: `(struct a-b ...)`
/// beside `(struct a_b ...)`, or `(struct point ...)` beside a user `make_point` def, would collide on one `pub fn`.
[[nodiscard]] AlVal xar_synth_ctor_names(auto stk, auto seen, auto acc) {
  if (al_is_null(stk)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(stk);
    const auto rest = al_tail(stk);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)))) {
      return xar_synth_ctor_names(rest, seen, acc);
    } else if (al_eq(al_head(f), al_sym("module")) && al_is_pair(al_tail(f))) {
      return xar_synth_ctor_names(xar_append_fast(al_tail(al_tail(f)), rest), seen, acc);
    } else if ((al_eq(al_head(f), al_sym("struct")) || al_eq(al_head(f), al_sym("defstruct"))) &&
      al_is_pair(al_tail(f))) {
      const auto [_ssym, sraw, _tps] = xar_split_type_hdr(al_head(al_tail(f)));
      const auto nm = al_cat("make-", sraw);
      if ((al_len(sraw) == int64_t{0}) || al_has(seen, nm)) {
        return xar_synth_ctor_names(rest, seen, acc);
      } else {
        return xar_synth_ctor_names(rest, al_put(seen, nm, true), al_cons(nm, acc));
      }
    } else {
      return xar_synth_ctor_names(rest, seen, acc);
    }
  }
}

/// Build the seen-set of already-collected program symbols so a synthesized constructor name is never mangled twice.
[[nodiscard]] XarStrSet xar_name_set(XarStrList names, XarStrSet acc) {
  if (al_list_empty(names)) {
    return acc;
  } else {
    return xar_name_set(al_tail(names), al_put(acc, al_head(names), true));
  }
}

/// Build the per-target keyword + injective-mangling table (`qm:`, `tl:`, `int:`, `mg:`, `out:`) for
/// an entire parsed program.
[[nodiscard]] AlMap xar_build_mangle(auto forms, std::string lang, auto stbl) {
  const auto kw00 = al_put(xar_kw_map(lang), "qm-on", true);
  const auto kw0 = xar_top_slash_marks(stbl, xar_merge_map(kw00, xar_qual_mods_loop(forms, AlMap{})));
  const auto names0 = xar_collect_syms(forms, {}, {}, {});
  const auto names = al_if(al_equal(lang, "rust"), [&]() { return xar_append_fast(names0, xar_synth_ctor_names(forms, xar_name_set(names0, {}), nullptr)); }, [&]() { return names0; });
  const auto udefs = xar_user_defs_loop(forms, AlMap{});
  const auto inames = xar_internal_names();
  const auto taken0 = xar_mark_internal(al_map_keys(inames), xar_mangle_reserved(lang));
  const auto kw1 = xar_mangle_marks_pfx(al_map_keys(inames), "int: ", kw0);
  const auto [bases, bmap] = xar_mangle_bases_and_map(names, lang, kw0, {}, {});
  const auto [taken, ov, scache] = xar_mangle_assign2(names, lang, kw0, bases, bmap, taken0, {}, {}, udefs, inames);
  return al_put(xar_mangle_marks(al_map_keys(taken), xar_merge_map(kw1, ov)), al_sym("scache"), scache);
}

/// Return a map containing all entries of the base map overlaid with entries from an extra map.
template <typename K, typename V>
[[nodiscard]] std::unordered_map<K, V> xar_merge_map(std::unordered_map<K, V> m, std::unordered_map<K, V> extra) {
  return xar_merge_keys(m, extra, al_map_keys(extra));
}

/// Tail-recursively copy a key list from an overlay map into a target map.
template <typename K, typename V>
[[nodiscard]] std::unordered_map<K, V> xar_merge_keys(std::unordered_map<K, V> m, std::unordered_map<K, V> extra, std::vector<K> ks) {
  if (al_list_empty(ks)) {
    return m;
  } else {
    return xar_merge_keys(al_put(m, al_head(ks), al_get(extra, al_head(ks))), extra, al_tail(ks));
  }
}

/// Keyword map for LANG that carries the program's mangling table (falls back to plain).
[[nodiscard]] AlMap xar_stbl_kw(auto stbl, std::string lang) {
  const auto k = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__kw_", lang)); });
  if (al_is_null(k)) {
    return xar_kw_map(lang);
  } else {
    return k;
  }
}

/// Type / variant names go through PascalCase, which is not injective either
/// (`foo-bar` and `foo_bar` -> FooBar).  Disambiguate with a numeric suffix.
/// Check whether a symbol-table key is a recorded PascalCase type or variant entry (`__pascal_*`).
[[nodiscard]] bool xar_pascal_key_p(std::string k) {
  return ((al_len(k) > int64_t{9}) && al_equal(al_sub(k, int64_t{0}, int64_t{9}), "__pascal_"));
}

/// Extract the unqualified lowercased type/variant name from a `__pascal_*` symbol-table key,
/// preserving slashes inside top-level bare symbols while stripping inline module prefixes.
[[nodiscard]] std::string xar_pascal_ulow(std::string k, AlMap stbl) {
  const auto low = al_sub(k, int64_t{9}, al_len(k));
  if (al_has(stbl, al_cat("__top_type_", low))) {
    return low;
  } else {
    const auto sl = al_bytes_find_byte(low, int64_t{0}, int64_t{47});
    if ((sl > int64_t{0}) &&
      (al_fx_add(sl, int64_t{1}) < al_len(low)) &&
      al_truthy(xar_inline_mod_p(al_sub(low, int64_t{0}, sl), stbl))) {
      return al_sub(low, al_fx_add(sl, int64_t{1}), al_len(low));
    } else {
      return low;
    }
  }
}

/// Collect unique unqualified PascalCase keys and their base rendered names to detect case-folding
/// collisions.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_pascal_collect(XarStrList ks, AlMap stbl, AlMap bases, XarStrList order) {
  if (al_list_empty(ks)) {
    return std::make_tuple(bases, al_reverse(order));
  } else {
    const auto k = al_head(ks);
    if (xar_pascal_key_p(k) && (!(al_has(bases, al_cat("low: ", xar_pascal_ulow(k, stbl)))))) {
      const auto ul = xar_pascal_ulow(k, stbl);
      return xar_pascal_collect(
        al_tail(ks),
        stbl,
        al_put(al_put(bases, al_cat("low: ", ul), al_get(stbl, k)), al_cat("all: ", al_get(stbl, k)), true),
        al_cons(ul, order)
      );
    } else {
      return xar_pascal_collect(al_tail(ks), stbl, bases, order);
    }
  }
}

/// Pick the first unused numeric suffix (`Name2`, `Name3`, ...) that avoids both assigned and base
/// PascalCase names.
[[nodiscard]] std::string xar_pascal_fresh(std::string b, int64_t k, XarStrSet taken, AlMap all) {
  const auto cand = al_cat(b, al_str(k));
  if (al_has(taken, cand) || al_has(all, al_cat("all: ", cand))) {
    return xar_pascal_fresh(b, al_fx_add(k, int64_t{1}), taken, all);
  } else {
    return cand;
  }
}

/// Assign disambiguated PascalCase names for any distinct Alien types/variants that collapse to the
/// same PascalCase spelling.
[[nodiscard]] XarStrMap xar_pascal_assign(XarStrList lows, AlMap bases, XarStrSet taken, XarStrMap final_) {
  if (al_list_empty(lows)) {
    return final_;
  } else {
    const auto low = al_head(lows);
    const auto b = al_get(bases, al_cat("low: ", low));
    if (al_has(taken, b)) {
      const auto cand = xar_pascal_fresh(b, int64_t{2}, taken, bases);
      return xar_pascal_assign(
        al_tail(lows),
        bases,
        al_put(taken, cand, true),
        al_put(final_, low, cand)
      );
    } else {
      return xar_pascal_assign(al_tail(lows), bases, al_put(taken, b, true), final_);
    }
  }
}

/// Rewrite colliding `__pascal_*` entries in the symbol table with their disambiguated names.
[[nodiscard]] AlMap xar_pascal_apply(XarStrList ks, AlMap stbl, XarStrMap final_) {
  if (al_list_empty(ks)) {
    return stbl;
  } else {
    const auto k = al_head(ks);
    const auto hit = al_if(xar_pascal_key_p(k), [&]() { return al_get(final_, xar_pascal_ulow(k, stbl)); }, [&]() { return nullptr; });
    return xar_pascal_apply(
      al_tail(ks),
      al_if(al_is_null(hit), [&]() { return stbl; }, [&]() { return al_put(stbl, k, hit); }),
      final_
    );
  }
}

/// Make PascalCase type and variant rendering injective across the whole file so distinct types never
/// share a class/enum name.
[[nodiscard]] AlVal xar_fix_pascal_collisions(auto stbl) {
  const auto ks = al_map_keys(stbl);
  const auto [bases, lows] = xar_pascal_collect(ks, al_narrow<AlMap>(stbl), {}, {});
  const auto final_ = xar_pascal_assign(lows, bases, {}, {});
  return xar_pascal_apply(ks, al_narrow<AlMap>(stbl), final_);
}

/// Strip a leading `!` uniqueness sigil from a type-name string, returning `(values had-bang
/// base-name)`.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_strip_bang(auto s) {
  if ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{33})) {
    return std::make_tuple(true, al_sub(s, int64_t{1}, al_len(s)));
  } else if (xar_t18c_bor_head_p(s)) {
    return std::make_tuple(nullptr, al_sub(s, int64_t{1}, al_len(s)));
  } else {
    return std::make_tuple(nullptr, s);
  }
}

/// True for any `&`-prefixed borrow head (`&vec`, `&strbuf`, `&Buf`, ...), excluding `&rest` and `&open`.
[[nodiscard]] bool xar_t18c_bor_head_p(auto s) {
  return (al_is_str(s) &&
    (al_len(s) > int64_t{1}) &&
    (al_at_c<0>(s) == int64_t{38}) &&
    (!(al_equal(s, "&rest"))) &&
    (!(al_equal(s, "&open"))));
}

/// Scan `s[i..last)` tracking double-quoted strings and `(open, close)` nesting depth to verify `s[0]` matches `s[last]`.
[[nodiscard]] bool xar_balanced_wrap_loop(auto s, int64_t i, int64_t last, int64_t depth, int64_t open, int64_t close, auto in_str, auto esc) {
  if (i >= last) {
    return (depth == int64_t{1});
  } else {
    const auto c = al_at(s, i);
    if (al_truthy(in_str)) {
      if (al_truthy(esc)) {
        return xar_balanced_wrap_loop(
          s,
          al_fx_add(i, int64_t{1}),
          last,
          depth,
          open,
          close,
          true,
          nullptr
        );
      } else if (c == int64_t{92}) {
        return xar_balanced_wrap_loop(
          s,
          al_fx_add(i, int64_t{1}),
          last,
          depth,
          open,
          close,
          true,
          true
        );
      } else if (c == int64_t{34}) {
        return xar_balanced_wrap_loop(
          s,
          al_fx_add(i, int64_t{1}),
          last,
          depth,
          open,
          close,
          nullptr,
          nullptr
        );
      } else {
        return xar_balanced_wrap_loop(
          s,
          al_fx_add(i, int64_t{1}),
          last,
          depth,
          open,
          close,
          true,
          nullptr
        );
      }
    } else if (c == int64_t{34}) {
      return xar_balanced_wrap_loop(
        s,
        al_fx_add(i, int64_t{1}),
        last,
        depth,
        open,
        close,
        true,
        nullptr
      );
    } else if (c == open) {
      return xar_balanced_wrap_loop(
        s,
        al_fx_add(i, int64_t{1}),
        last,
        al_fx_add(depth, int64_t{1}),
        open,
        close,
        nullptr,
        nullptr
      );
    } else if (c == close) {
      const auto nd = al_fx_sub(depth, int64_t{1});
      if (nd <= int64_t{0}) {
        return false;
      } else {
        return xar_balanced_wrap_loop(
          s,
          al_fx_add(i, int64_t{1}),
          last,
          nd,
          open,
          close,
          nullptr,
          nullptr
        );
      }
    } else {
      return xar_balanced_wrap_loop(
        s,
        al_fx_add(i, int64_t{1}),
        last,
        depth,
        open,
        close,
        nullptr,
        nullptr
      );
    }
  }
}

/// True only when `s` is wrapped in one balanced `(open, close)` delimiter pair spanning `s[0]` to `s[n-1]`.
[[nodiscard]] bool xar_balanced_wrap_p(auto s, int64_t open, int64_t close) {
  const auto n = al_len(s);
  return ((n >= int64_t{2}) &&
    (al_at_c<0>(s) == open) &&
    (al_at(s, al_fx_sub(n, int64_t{1})) == close) &&
    xar_balanced_wrap_loop(
      s,
      int64_t{1},
      al_fx_sub(n, int64_t{1}),
      int64_t{1},
      open,
      close,
      nullptr,
      nullptr
    ));
}

/// Split a quoted list into leading elements, improper-tail flag, and tail datum (stopping before `__xa_vec_lit`).
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_quote_split_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return std::make_tuple(al_reverse(acc), nullptr, nullptr);
  } else if (al_is_pair(xs) &&
    (!(al_is_sym(al_head(xs)) && al_eq(al_head(xs), al_sym("__xa_vec_lit"))))) {
    return xar_quote_split_list(al_tail(xs), al_cons(al_head(xs), acc));
  } else {
    return std::make_tuple(al_reverse(acc), true, xs);
  }
}

/// Push `n` copies of `item` onto `ops` in O(n) tail-recursively.
// local
[[nodiscard]] AlVal xar_push_repeat(int64_t n, auto item, auto ops) {
  if (n <= int64_t{0}) {
    return ops;
  } else {
    return xar_push_repeat(al_fx_sub(n, int64_t{1}), item, al_cons(item, ops));
  }
}

/// Push comma-separated `('val . e)` stream ops onto `tail-ops` from reversed elements `relems`.
// local
[[nodiscard]] AlVal xar_quote_push_seq(auto relems, std::string sep, auto tail_ops, bool first) {
  if (al_is_null(relems)) {
    return tail_ops;
  } else {
    const auto op1 = al_cons(al_sym("val"), al_head(relems));
    const auto ops1 = al_if(first, [&]() { return al_cons(op1, tail_ops); }, [&]() { return al_cons(op1, al_cons(al_cons(al_sym("lit"), sep), tail_ops)); });
    return xar_quote_push_seq(al_tail(relems), sep, ops1, false);
  }
}

/// Push nested `dot-open e dot-sep ... tail dot-close...` stream ops onto `tail-ops` from reversed elements `relems`.
// local
[[nodiscard]] AlVal xar_quote_push_cons_ops(auto relems, std::string dopen, std::string dsep, auto tail_ops) {
  if (al_is_null(relems)) {
    return tail_ops;
  } else {
    return xar_quote_push_cons_ops(
      al_tail(relems),
      dopen,
      dsep,
      al_cons(al_cons(al_sym("lit"), dopen), al_cons(al_cons(al_sym("val"), al_head(relems)), al_cons(al_cons(al_sym("lit"), dsep), tail_ops)))
    );
  }
}

/// Flat O(N) explicit-stack quote fragment streamer used beyond nesting depth 16 to avoid O(D^3) indentation blowup.
/// cfg = #(open close vopen vclose empty-list dot-mode dot-open dot-sep dot-close)
// local
[[nodiscard]] std::string xar_quote_stream_loop(auto ops, auto atom_fn, auto cfg, XarStrList rev_frags) {
  if (al_is_null(ops)) {
    return al_bytes_concat(al_reverse(rev_frags));
  } else {
    const auto op = al_head(ops);
    const auto rem = al_tail(ops);
    const auto tag = al_head(op);
    const auto val = al_tail(op);
    if (al_eq(tag, al_sym("lit"))) {
      return xar_quote_stream_loop(rem, atom_fn, cfg, al_cons(val, rev_frags));
    } else if (al_is_vec(val)) {
      return xar_quote_stream_loop(
        al_cons(al_cons(al_sym("lst"), al_cons(true, xar_vec_to_list(val))), rem),
        atom_fn,
        cfg,
        rev_frags
      );
    } else if (al_eq(tag, al_sym("val")) && al_is_pair(val)) {
      const auto is_vec = (al_is_sym(al_head(val)) && al_eq(al_head(val), al_sym("__xa_vec_lit")));
      return xar_quote_stream_loop(
        al_cons(al_cons(al_sym("lst"), al_cons(is_vec, al_if(al_truthy(is_vec), [&]() { return al_tail(val); }, [&]() { return val; }))), rem),
        atom_fn,
        cfg,
        rev_frags
      );
    } else if (al_eq(tag, al_sym("val"))) {
      return xar_quote_stream_loop(rem, atom_fn, cfg, al_cons(atom_fn(val), rev_frags));
    } else {
      const auto is_vec = al_head(val);
      const auto xs = al_tail(val);
      const auto [elems, imp, tail] = xar_quote_split_list(xs, nullptr);
      if ((!al_truthy(imp)) && al_is_null(elems)) {
        const auto s = al_if(al_truthy(is_vec), [&]() { return al_cat(al_at_c<2>(cfg), al_at_c<3>(cfg)); }, [&]() { return al_at_c<4>(cfg); });
        return xar_quote_stream_loop(rem, atom_fn, cfg, al_cons(s, rev_frags));
      } else if (!al_truthy(imp)) {
        const auto opn = al_if(al_truthy(is_vec), [&]() { return al_at_c<2>(cfg); }, [&]() { return al_at_c<0>(cfg); });
        const auto cls = al_if(al_truthy(is_vec), [&]() { return al_at_c<3>(cfg); }, [&]() { return al_at_c<1>(cfg); });
        const auto ops1 = xar_quote_push_seq(
          al_reverse(elems),
          ", ",
          al_cons(al_cons(al_sym("lit"), cls), rem),
          true
        );
        return xar_quote_stream_loop(
          al_cons(al_cons(al_sym("lit"), opn), ops1),
          atom_fn,
          cfg,
          rev_frags
        );
      } else if (al_eq(al_at_c<5>(cfg), al_sym("erl-bar"))) {
        const auto ops0 = al_if(al_truthy(is_vec), [&]() { return al_cons(al_cons(al_sym("lit"), "}"), rem); }, [&]() { return rem; });
        const auto ops1 = al_cons(al_cons(al_sym("lit"), al_at_c<8>(cfg)), ops0);
        const auto ops2 = al_cons(al_cons(al_sym("lit"), al_at_c<7>(cfg)), al_cons(al_cons(al_sym("val"), tail), ops1));
        const auto ops3 = xar_quote_push_seq(al_reverse(elems), ", ", ops2, true);
        const auto ops4 = al_cons(al_cons(al_sym("lit"), al_at_c<6>(cfg)), ops3);
        const auto ops5 = al_if(al_truthy(is_vec), [&]() { return al_cons(al_cons(al_sym("lit"), "{al_vec, "), ops4); }, [&]() { return ops4; });
        return xar_quote_stream_loop(ops5, atom_fn, cfg, rev_frags);
      } else {
        const auto n = xar_proper_list_len(elems);
        const auto ops1 = xar_push_repeat(n, al_cons(al_sym("lit"), al_at_c<8>(cfg)), rem);
        const auto ops2 = al_cons(al_cons(al_sym("val"), tail), ops1);
        const auto ops3 = xar_quote_push_cons_ops(al_reverse(elems), al_at_c<6>(cfg), al_at_c<7>(cfg), ops2);
        return xar_quote_stream_loop(ops3, atom_fn, cfg, rev_frags);
      }
    }
  }
}

/// Fold reversed leading elements of a dotted quoted list onto `tail-s` according to `cfg`.
// local
[[nodiscard]] std::string xar_quote_fold_dot(auto cfg, bool is_vec, XarStrList racc, std::string tail_s) {
  if (al_eq(al_at_c<5>(cfg), al_sym("erl-bar"))) {
    const auto inner = al_cat(al_at_c<6>(cfg), al_string_join(al_reverse(racc), ", "), al_at_c<7>(cfg), tail_s, al_at_c<8>(cfg));
    if (is_vec) {
      return al_cat("{al_vec, ", inner, "}");
    } else {
      return inner;
    }
  } else {
    return xar_wrap_cons_chain(
      al_at_c<6>(cfg),
      al_at_c<7>(cfg),
      al_at_c<8>(cfg),
      al_reverse(racc),
      tail_s
    );
  }
}

/// Explicit-stack iterative quote renderer: preserves exact `fmt-list-fn` formatting for depth < 16 and switches to O(N) streaming at depth >= 16.
// local
[[nodiscard]] std::string xar_render_quote_loop(AlSym mode, auto cur, auto stk, int64_t depth, auto atom_fn, auto fmt_list_fn, auto cfg) {
  if (al_eq(mode, al_sym("enter"))) {
    if (depth >= int64_t{16}) {
      return xar_render_quote_loop(
        al_sym("ret"),
        xar_quote_stream_loop(al_list(al_cons(al_sym("val"), cur)), atom_fn, cfg, {}),
        stk,
        depth,
        atom_fn,
        fmt_list_fn,
        cfg
      );
    } else if (al_is_vec(cur)) {
      const auto elems = xar_vec_to_list(cur);
      if (al_list_empty(elems)) {
        return xar_render_quote_loop(
          al_sym("ret"),
          fmt_list_fn(nullptr, true),
          stk,
          depth,
          atom_fn,
          fmt_list_fn,
          cfg
        );
      } else {
        return xar_render_quote_loop(
          al_sym("enter"),
          al_head(elems),
          al_cons(std::vector<AlVal>{al_sym("qlist"), true, nullptr, al_tail(elems), nullptr, nullptr}, stk),
          al_fx_add(depth, int64_t{1}),
          atom_fn,
          fmt_list_fn,
          cfg
        );
      }
    } else if (al_is_pair(cur)) {
      const auto is_vec = (al_is_sym(al_head(cur)) && al_eq(al_head(cur), al_sym("__xa_vec_lit")));
      const auto xs = al_if(al_truthy(is_vec), [&]() { return al_tail(cur); }, [&]() { return cur; });
      const auto [elems, imp, tail] = xar_quote_split_list(xs, nullptr);
      if ((!al_truthy(imp)) && al_is_null(elems)) {
        return xar_render_quote_loop(
          al_sym("ret"),
          fmt_list_fn(nullptr, is_vec),
          stk,
          depth,
          atom_fn,
          fmt_list_fn,
          cfg
        );
      } else if (al_is_null(elems)) {
        return xar_render_quote_loop(al_sym("enter"), tail, stk, depth, atom_fn, fmt_list_fn, cfg);
      } else {
        return xar_render_quote_loop(
          al_sym("enter"),
          al_head(elems),
          al_cons(std::vector<AlVal>{al_sym("qlist"), is_vec, imp, al_tail(elems), tail, nullptr}, stk),
          al_fx_add(depth, int64_t{1}),
          atom_fn,
          fmt_list_fn,
          cfg
        );
      }
    } else {
      return xar_render_quote_loop(
        al_sym("ret"),
        atom_fn(cur),
        stk,
        depth,
        atom_fn,
        fmt_list_fn,
        cfg
      );
    }
  } else if (al_is_null(stk)) {
    return al_narrow<std::string>(cur);
  } else {
    const auto fr = al_head(stk);
    const auto rest = al_tail(stk);
    const auto tag = al_at_c<0>(fr);
    if (al_eq(tag, al_sym("qtail"))) {
      return xar_render_quote_loop(
        al_sym("ret"),
        xar_quote_fold_dot(
          cfg,
          al_truthy(al_at_c<1>(fr)),
          al_at_c<2>(fr),
          al_narrow<std::string>(cur)
        ),
        rest,
        al_fx_sub(depth, int64_t{1}),
        atom_fn,
        fmt_list_fn,
        cfg
      );
    } else {
      const auto is_vec = al_at_c<1>(fr);
      const auto imp = al_at_c<2>(fr);
      const auto rem = al_at_c<3>(fr);
      const auto tail = al_at_c<4>(fr);
      const auto nacc = al_cons(cur, al_at_c<5>(fr));
      if (!al_is_null(rem)) {
        return xar_render_quote_loop(
          al_sym("enter"),
          al_head(rem),
          al_cons(std::vector<AlVal>{al_sym("qlist"), is_vec, imp, al_tail(rem), tail, nacc}, rest),
          depth,
          atom_fn,
          fmt_list_fn,
          cfg
        );
      } else if (al_truthy(imp)) {
        return xar_render_quote_loop(
          al_sym("enter"),
          tail,
          al_cons(std::vector<AlVal>{al_sym("qtail"), is_vec, nacc}, rest),
          depth,
          atom_fn,
          fmt_list_fn,
          cfg
        );
      } else {
        return xar_render_quote_loop(
          al_sym("ret"),
          fmt_list_fn(al_reverse(nacc), is_vec),
          rest,
          al_fx_sub(depth, int64_t{1}),
          atom_fn,
          fmt_list_fn,
          cfg
        );
      }
    }
  }
}

/// Entry point for O(N) stack-safe quoted-datum rendering across all target languages.
[[nodiscard]] std::string xar_render_quote_iter(auto q, auto atom_fn, auto fmt_list_fn, auto cfg) {
  return xar_render_quote_loop(
    al_sym("enter"),
    q,
    nullptr,
    int64_t{0},
    atom_fn,
    fmt_list_fn,
    cfg
  );
}

/// Peel nested 1-element `#(...)` / `(__xa_vec_lit x)` wrappers iteratively in O(1) stack.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_peel_singleton_vec(auto expr, int64_t count) {
  if (al_is_vec(expr) && (al_len(expr) == int64_t{1})) {
    return xar_peel_singleton_vec(al_at_c<0>(expr), al_fx_add(count, int64_t{1}));
  } else if (al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    al_eq(al_head(expr), al_sym("__xa_vec_lit")) &&
    al_is_pair(al_tail(expr)) &&
    al_is_null(al_tail(al_tail(expr)))) {
    return xar_peel_singleton_vec(al_head(al_tail(expr)), al_fx_add(count, int64_t{1}));
  } else {
    return std::make_tuple(count, expr);
  }
}

/// Wrap `inner` with `count` nested copies of `open` and `close` in one O(N) `bytes-concat`.
[[nodiscard]] std::string xar_repeat_wrap(std::string open, std::string close, int64_t count, std::string inner) {
  const auto sfxs = xar_push_repeat(count, close, nullptr);
  const auto parts = xar_push_repeat(count, open, al_cons(inner, sfxs));
  return al_bytes_concat(parts);
}

/// Peel a right-nested unshadowed `(cons h1 (cons h2 ... tail))` chain iteratively in O(1) stack.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_peel_cons_chain(auto expr, auto env, auto heads_rev, int64_t count) {
  if (al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    al_equal(al_str(al_head(expr)), "cons") &&
    al_is_null(al_get(xar_env_rmap(al_narrow<std::vector<AlVal>>(env)), "cons")) &&
    (xar_proper_list_len(al_tail(expr)) == int64_t{2})) {
    return xar_peel_cons_chain(
      al_head(al_tail(al_tail(expr))),
      env,
      al_cons(al_head(al_tail(expr)), heads_rev),
      al_fx_add(count, int64_t{1})
    );
  } else {
    return std::make_tuple(count, al_reverse(heads_rev), expr);
  }
}

/// Assemble `open h1 sep open h2 sep ... tail-s close...` in O(N) with a single `bytes-concat`.
// local
[[nodiscard]] std::string xar_wrap_cons_loop(std::string open, std::string sep, std::string close, XarStrList hs, XarStrList rev_pfxs, XarStrList sfxs, std::string tail_s) {
  if (al_list_empty(hs)) {
    return al_bytes_concat(xar_chain_rev_append(rev_pfxs, al_cons(tail_s, sfxs)));
  } else {
    return xar_wrap_cons_loop(
      open,
      sep,
      close,
      al_tail(hs),
      al_cons(sep, al_cons(al_head(hs), al_cons(open, rev_pfxs))),
      al_cons(close, sfxs),
      tail_s
    );
  }
}

/// Render a peeled right-nested `cons` chain as one O(N) `bytes-concat`.
[[nodiscard]] std::string xar_wrap_cons_chain(std::string open, std::string sep, std::string close, XarStrList heads, std::string tail_s) {
  return xar_wrap_cons_loop(open, sep, close, heads, {}, {}, tail_s);
}

/// Check whether an unshadowed `and`/`or` expression nests the same head `limit` or more levels deep.
// local
[[nodiscard]] bool xar_andor_deep_loop(std::string hn, auto xs, int64_t limit) {
  if (limit <= int64_t{0}) {
    return true;
  } else if (!al_is_pair(xs)) {
    return false;
  } else {
    const auto last_e = xar_list_last(xs);
    const auto first_e = al_head(xs);
    if (al_is_pair(last_e) &&
      al_is_sym(al_head(last_e)) &&
      al_equal(al_str(al_head(last_e)), hn) &&
      al_is_pair(al_tail(last_e))) {
      return xar_andor_deep_loop(hn, al_tail(last_e), al_fx_sub(limit, int64_t{1}));
    } else if (al_is_pair(first_e) &&
      al_is_sym(al_head(first_e)) &&
      al_equal(al_str(al_head(first_e)), hn) &&
      al_is_pair(al_tail(first_e))) {
      return xar_andor_deep_loop(hn, al_tail(first_e), al_fx_sub(limit, int64_t{1}));
    } else {
      return false;
    }
  }
}

/// Iteratively flatten associative nested `(hn ...)` operands via an explicit worklist in O(N) time and O(1) stack.
// local
[[nodiscard]] AlVal xar_flatten_andor_wl(std::string hn, auto wl, auto acc) {
  if (al_is_null(wl)) {
    return al_reverse(acc);
  } else {
    const auto cur = al_head(wl);
    const auto rem = al_tail(wl);
    if (al_is_pair(cur) &&
      al_is_sym(al_head(cur)) &&
      al_equal(al_str(al_head(cur)), hn) &&
      al_is_pair(al_tail(cur)) &&
      al_truthy(xar_proper_list_p(al_tail(cur)))) {
      return xar_flatten_andor_wl(hn, xar_append_fast(al_tail(cur), rem), acc);
    } else {
      return xar_flatten_andor_wl(hn, rem, al_cons(cur, acc));
    }
  }
}

/// Flatten deeply nested unshadowed `(and ...)` / `(or ...)` trees (depth >= 8) to prevent O(D^3) indentation DoS.
[[nodiscard]] AlVal xar_flatten_andor_args(std::string hn, auto args, auto env) {
  if (al_is_null(al_get(xar_env_rmap(al_narrow<std::vector<AlVal>>(env)), hn)) &&
    xar_andor_deep_loop(hn, args, int64_t{8})) {
    return xar_flatten_andor_wl(hn, args, nullptr);
  } else {
    return args;
  }
}

