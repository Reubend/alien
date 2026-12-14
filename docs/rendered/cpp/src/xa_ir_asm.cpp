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
template <typename T> inline bool al_is_sym(const T& x) {
  if constexpr (requires { x.is_sym(); }) return x.is_sym();
  else if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_sym(*x);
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
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
template <typename C> inline auto al_vec_from_list(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;
  else { (void)xs; return std::vector<AlVal>{}; }
}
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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }

/// List of string chunks, label names, or mnemonics used across IR and assembler passes.
using XaIrStrList = std::vector<std::string>;

/// List of fixnum integers used for register indices, opcodes, and packed byte chunks.
using XaIrIntList = std::vector<int64_t>;

/// Pair of strings for two-part assembler and label records.
using XaIrStrPair = std::pair<std::string, std::string>;

/// Pair of fixnum integers for offset/size and code/data records.
using XaIrIntPair = std::pair<int64_t, int64_t>;

/// String-to-integer map alias for assembler label and symbol tables.
using XaIrIdMap = std::unordered_map<std::string, int64_t>;

/// String membership set alias for assembler label and routine tables.
using XaIrStrSet = std::unordered_map<std::string, bool>;

[[nodiscard]] int64_t xa_op_id_m2(std::string op);
[[nodiscard]] int64_t xa_op_id_v2(std::string op);
[[nodiscard]] int64_t xa_frame_slots_check(int64_t nslots);
[[nodiscard]] AlVal xa_rt_crc32c_detect_onto(auto acc);
[[nodiscard]] AlVal xa_peep_fold_movmov(auto prev, auto ins, auto acc);
[[nodiscard]] AlVal xa_peep_fold_pp(auto src, auto dst, auto acc);
[[nodiscard]] AlVal xa_peep_fwd_storeload2(auto ins, auto acc);
[[nodiscard]] AlVal xa_peep_eflags_safe_next_p(auto ins);
[[nodiscard]] AlVal xa_peep_next_real_ins(auto xs);
[[nodiscard]] AlVal xa_peep_o2_emit(auto ins, auto acc, auto rem);
[[nodiscard]] AlVal xa_peep_o2_emit_lbl(auto ins, auto acc, auto rem);
[[nodiscard]] AlVal xa_peep_o2_emit_copy3(auto prev, auto ins, auto acc, auto rem);
[[nodiscard]] AlVal xa_peep_o2_fold_movmov(auto prev, auto ins, auto acc, auto rem);
[[nodiscard]] AlVal xa_peep_o2_fold_pp(auto src, auto dst, auto acc, auto rem);
[[nodiscard]] AlVal xa_gcd_fwd(auto xs, auto i, auto gen, auto kill, auto evs, auto st);
[[nodiscard]] AlVal xa_gas_movsx_rr(auto wty, auto rd, auto rs);
[[nodiscard]] AlVal xa_gas_rm(auto pfx, auto dst, auto base, auto disp);
[[nodiscard]] AlVal xa_gas_learm(auto dst, auto base, auto disp);
[[nodiscard]] AlVal xa_gas_mr(auto pfx, auto base, auto disp, auto rname);
[[nodiscard]] AlVal xa_gas_rx_disp(auto pfx, auto rname, auto mid, auto base, auto idx, auto sc, auto disp);
[[nodiscard]] AlVal xa_gas_xidx(auto pfx, auto ptr, auto ins);
[[nodiscard]] AlVal xa_gas_vsib(auto ins);
[[nodiscard]] AlVal xa_gas_xr_disp(auto pfx, auto base, auto idx, auto sc, auto disp, auto rname);
[[nodiscard]] AlVal xa_gas_movzxrm(auto dst, auto base, auto disp);
[[nodiscard]] AlVal xa_gas_xm(auto pfx, auto ptr, auto xmm, auto base, auto disp);
[[nodiscard]] AlVal xa_gas_movdquxm(auto xmm, auto base, auto disp);
[[nodiscard]] AlVal xa_gas_movsdxm(auto xmm, auto base, auto disp);
[[nodiscard]] AlVal xa_gas_xx(auto pfx, auto xdst, auto xsrc);
[[nodiscard]] AlVal xa_gas_ym(auto pfx, auto ptr, auto ymm, auto base, auto disp);
[[nodiscard]] AlVal xa_gas_yyy(auto pfx, auto ydst, auto ysrc1, auto ysrc2);
[[nodiscard]] AlVal xa_gas_xxx(auto pfx, auto dst, auto src1, auto src2);
[[nodiscard]] AlVal xa_gas_packed_fma(auto pfx, auto ins);
[[nodiscard]] AlVal xa_gas_fpx(auto op, auto ins);
[[nodiscard]] std::string xa_gas_alu_line(std::string pfx, std::string lhs, std::string rhs);

/// Concatenate three strings using Stage-0-safe fixed-arity cat.
[[nodiscard]] std::string xa_cat3(std::string s1, std::string s2, std::string s3) {
  return al_cat(s1, s2, s3);
}

/// Concatenate four strings without variadic cat overhead in Stage-0.
[[nodiscard]] std::string xa_cat4(std::string s1, std::string s2, std::string s3, std::string s4) {
  return al_cat(s1, al_cat(s2, s3, s4));
}

/// Concatenate five strings via nested fixed-arity cat calls for Stage-0 compatibility.
[[nodiscard]] std::string xa_cat5(std::string s1, std::string s2, std::string s3, std::string s4, std::string s5) {
  return al_cat(s1, xa_cat4(s2, s3, s4, s5));
}

/// Pairwise-merge adjacent strings in one O(n) pass so tree-joining avoids quadratic copying.
[[nodiscard]] XaIrStrList xa_join_pass(XaIrStrList xs, XaIrStrList acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else if (al_list_empty(al_tail(xs))) {
    return al_reverse(al_cons(al_head(xs), acc));
  } else {
    const auto merged = al_cat(al_head(xs), al_nth(int64_t{1}, xs));
    return xa_join_pass(al_tail(al_tail(xs)), al_cons(merged, acc));
  }
}

/// Concatenate a list of string chunks in O(n log n) via repeated pairwise merges.
[[nodiscard]] std::string xa_join_chunks(XaIrStrList xs) {
  if (al_list_empty(xs)) {
    return "";
  } else if (al_list_empty(al_tail(xs))) {
    return al_head(xs);
  } else {
    return xa_join_chunks(xa_join_pass(xs, {}));
  }
}

/// Reverse an accumulated string-chunk list and join it via balanced pairwise concatenation.
[[nodiscard]] std::string xa_join_rev(XaIrStrList revxs) {
  return xa_join_chunks(al_reverse(revxs));
}

/// Prepend two cells at a time so the native compiler can combine their allocation checks.
// local
[[nodiscard]] AlVal xa_rev_prepend_pairs(auto xs, auto acc) {
  if (al_is_pair(xs)) {
    const auto rest = al_tail(xs);
    if (al_is_pair(rest)) {
      return xa_rev_prepend_pairs(al_tail(rest), al_cons(al_head(rest), al_cons(al_head(xs), acc)));
    } else if (al_is_null(rest)) {
      return al_cons(al_head(xs), acc);
    } else {
      throw std::runtime_error(al_str("Expected a proper list"));
    }
  } else if (al_is_null(xs)) {
    return acc;
  } else {
    throw std::runtime_error(al_str("Expected a proper list"));
  }
}

/// Reverse-prepend without copying the destination tail. An empty tail needs only the native reverse.
[[nodiscard]] AlVal xa_rev_prepend(std::vector<AlVal> xs, auto acc) {
  if (al_is_null(acc)) {
    return al_reverse(xs);
  } else {
    return xa_rev_prepend_pairs(xs, acc);
  }
}

/// Append two lists, copying only the first rather than building and then copying its reversal.
[[nodiscard]] std::vector<AlVal> xa_append_fast(std::vector<AlVal> xs, std::vector<AlVal> ys) {
  return al_append(xs, ys);
}

/// Count a proper compiler list using the native unrolled list traversal.
[[nodiscard]] int64_t xa_list_len(std::vector<AlVal> xs) {
  return al_len(xs);
}

/// Abort compilation with an explicit diagnostic when an unknown x86-64 IR mnemonic is encountered.
[[nodiscard]] int64_t xa_op_id_bad(std::string op) {
  throw std::runtime_error(al_str(al_cat("Unknown IR opcode: ", op)));
}

/// Fail closed on an x86-64 MIR opcode that no sizer, encoder or GAS printer arm names (an unassigned id from 227 up, a
/// negative id): their catch-all arms used to size it as 3 bytes, encode it as the 0xF7 unary `idiv` and print `imul`.
[[nodiscard]] AlVal xa_x64_mir_unknown_err(auto op) {
  throw std::runtime_error(al_str(al_cat("Unknown x86-64 MIR opcode: ", al_str(op))));
}

/// Map 'a'-prefixed x86-64 IR mnemonics (add/and/adc/ascii/align/SSE add) to dense integer opcode IDs.
[[nodiscard]] int64_t xa_op_id_a(std::string op) {
  if (al_equal(op, "add-ri")) {
    return int64_t{11};
  } else if (al_equal(op, "add32-ri")) {
    return int64_t{266};
  } else if (al_equal(op, "add-rr")) {
    return int64_t{23};
  } else if (al_equal(op, "and-ri")) {
    return int64_t{31};
  } else if (al_equal(op, "and-rr")) {
    return int64_t{26};
  } else if (al_equal(op, "adc-rr")) {
    return int64_t{29};
  } else if (al_equal(op, "ascii")) {
    return int64_t{48};
  } else if (al_equal(op, "align8")) {
    return int64_t{50};
  } else if (al_equal(op, "align16")) {
    return int64_t{51};
  } else if (al_equal(op, "align32")) {
    return int64_t{191};
  } else if (al_equal(op, "align64")) {
    return int64_t{267};
  } else if (al_equal(op, "addsd-xx")) {
    return int64_t{86};
  } else if (al_equal(op, "addpd-xx")) {
    return int64_t{99};
  } else if (al_equal(op, "addss-xx")) {
    return int64_t{118};
  } else if (al_equal(op, "addps-xx")) {
    return int64_t{169};
  } else {
    return xa_op_id_bad(op);
  }
}

/// Map 'c'-prefixed x86-64 IR mnemonics (cmp/call/cpuid/cqo/cmovcc/FP conversions) to opcode IDs.
[[nodiscard]] int64_t xa_op_id_c(std::string op) {
  if (al_equal(op, "cmp-ri")) {
    return int64_t{10};
  } else if (al_equal(op, "cmp-rr")) {
    return int64_t{22};
  } else if (al_equal(op, "call")) {
    return int64_t{9};
  } else if (al_equal(op, "call-r")) {
    return int64_t{59};
  } else if (al_equal(op, "cpuid")) {
    return int64_t{103};
  } else if (al_equal(op, "cqo")) {
    return int64_t{52};
  } else if (al_equal(op, "cmovcc")) {
    return int64_t{76};
  } else if (al_equal(op, "cvtsi2sd-xr")) {
    return int64_t{92};
  } else if (al_equal(op, "cvttsd2si-rx")) {
    return int64_t{93};
  } else if (al_equal(op, "cvtss2sd-xx")) {
    return int64_t{116};
  } else if (al_equal(op, "cvtsd2ss-xx")) {
    return int64_t{117};
  } else if (al_equal(op, "cmpps-xxi")) {
    return int64_t{223};
  } else {
    return xa_op_id_bad(op);
  }
}

/// Map the primary 'm'-prefixed x86-64 IR mov/movzx mnemonics to dense integer opcode IDs.
[[nodiscard]] int64_t xa_op_id_m(std::string op) {
  if (al_equal(op, "mov-rr")) {
    return int64_t{1};
  } else if (al_equal(op, "mov-rm")) {
    return int64_t{2};
  } else if (al_equal(op, "mov-mr")) {
    return int64_t{3};
  } else if (al_equal(op, "mov-ri")) {
    return int64_t{4};
  } else if (al_equal(op, "mov-rrip")) {
    return int64_t{16};
  } else if (al_equal(op, "mov-ripr")) {
    return int64_t{17};
  } else if (al_equal(op, "mov-mr8")) {
    return int64_t{39};
  } else if (al_equal(op, "movzx-rm8")) {
    return int64_t{38};
  } else if (al_equal(op, "movzx-rx8")) {
    return int64_t{40};
  } else if (al_equal(op, "mov-xr8")) {
    return int64_t{41};
  } else if (al_equal(op, "mov-rx32")) {
    return int64_t{42};
  } else {
    return xa_op_id_m2(op);
  }
}

/// Map extended 'm'-prefixed IR mnemonics (indexed/32-bit/16-bit/TLS/SSE/mul) to opcode IDs.
[[nodiscard]] int64_t xa_op_id_m2(std::string op) {
  if (al_equal(op, "mov-xr32")) {
    return int64_t{43};
  } else if (al_equal(op, "mov-rx64")) {
    return int64_t{44};
  } else if (al_equal(op, "mov-xr64")) {
    return int64_t{45};
  } else if (al_equal(op, "mov-rr32")) {
    return int64_t{56};
  } else if (al_equal(op, "mov-rgs")) {
    return int64_t{70};
  } else if (al_equal(op, "mov-gsr")) {
    return int64_t{71};
  } else if (al_equal(op, "mul-r")) {
    return int64_t{63};
  } else if (al_equal(op, "movq-xr")) {
    return int64_t{79};
  } else if (al_equal(op, "movq-rx")) {
    return int64_t{80};
  } else if (al_equal(op, "movdqu-xm")) {
    return int64_t{81};
  } else if (al_equal(op, "mulsd-xx")) {
    return int64_t{88};
  } else if (al_equal(op, "minsd-xx")) {
    return int64_t{184};
  } else if (al_equal(op, "maxsd-xx")) {
    return int64_t{185};
  } else if (al_equal(op, "minps-xx")) {
    return int64_t{200};
  } else if (al_equal(op, "minpd-xx")) {
    return int64_t{201};
  } else if (al_equal(op, "maxps-xx")) {
    return int64_t{202};
  } else if (al_equal(op, "maxpd-xx")) {
    return int64_t{203};
  } else if (al_equal(op, "mulpd-xx")) {
    return int64_t{100};
  } else if (al_equal(op, "movsd-xx")) {
    return int64_t{94};
  } else if (al_equal(op, "movsd-xm")) {
    return int64_t{95};
  } else if (al_equal(op, "movsd-mx")) {
    return int64_t{96};
  } else if (al_equal(op, "movupd-xm")) {
    return int64_t{97};
  } else if (al_equal(op, "movupd-mx")) {
    return int64_t{98};
  } else if (al_equal(op, "movss-xm")) {
    return int64_t{114};
  } else if (al_equal(op, "movss-mx")) {
    return int64_t{115};
  } else if (al_equal(op, "mulss-xx")) {
    return int64_t{119};
  } else if (al_equal(op, "mulps-xx")) {
    return int64_t{170};
  } else if (al_equal(op, "movsxd-rx32")) {
    return int64_t{120};
  } else if (al_equal(op, "mov-rm32")) {
    return int64_t{135};
  } else if (al_equal(op, "movsxd-rm32")) {
    return int64_t{261};
  } else if (al_equal(op, "bt-rr")) {
    return int64_t{263};
  } else if (al_equal(op, "mov-mr32")) {
    return int64_t{136};
  } else if (al_equal(op, "movzx-rb")) {
    return int64_t{141};
  } else if (al_equal(op, "mov-mi64")) {
    return int64_t{142};
  } else if (al_equal(op, "movsx-rm16")) {
    return int64_t{143};
  } else if (al_equal(op, "movzx-rm16")) {
    return int64_t{245};
  } else if (al_equal(op, "movzx-rx16")) {
    return int64_t{246};
  } else if (al_equal(op, "mov-rx32-1")) {
    return int64_t{247};
  } else if (al_equal(op, "mov-xr32-1")) {
    return int64_t{248};
  } else if (al_equal(op, "mov-mr16")) {
    return int64_t{144};
  } else if (al_equal(op, "movsx-rr")) {
    return int64_t{145};
  } else if (al_equal(op, "mov-gsi64")) {
    return int64_t{150};
  } else if (al_equal(op, "movdqu-mx")) {
    return int64_t{151};
  } else if (al_equal(op, "movdqa-xx")) {
    return int64_t{152};
  } else if (al_equal(op, "movdqu-xrip")) {
    return int64_t{180};
  } else {
    return xa_op_id_bad(op);
  }
}

/// Map 'p'-prefixed IR mnemonics (push/pop/popcnt/pause/SSE/SSSE3 packed ops) to dense opcode IDs.
[[nodiscard]] int64_t xa_op_id_p(std::string op) {
  if (al_equal(op, "push")) {
    return int64_t{18};
  } else if (al_equal(op, "pop")) {
    return int64_t{19};
  } else if (al_equal(op, "push-i")) {
    return int64_t{20};
  } else if (al_equal(op, "popcnt-rr")) {
    return int64_t{69};
  } else if (al_equal(op, "pause")) {
    return int64_t{75};
  } else if (al_equal(op, "pcmpeqb-xx")) {
    return int64_t{82};
  } else if (al_equal(op, "por-xx")) {
    return int64_t{83};
  } else if (al_equal(op, "pmovmskb-rx")) {
    return int64_t{84};
  } else if (al_equal(op, "punpcklqdq-xx")) {
    return int64_t{85};
  } else if (al_equal(op, "punpckhqdq-xx")) {
    return int64_t{153};
  } else if (al_equal(op, "paddd-xx")) {
    return int64_t{154};
  } else if (al_equal(op, "paddb-xx")) {
    return int64_t{179};
  } else if (al_equal(op, "pcmpgtb-xx")) {
    return int64_t{181};
  } else if (al_equal(op, "paddq-xx")) {
    return int64_t{192};
  } else if (al_equal(op, "psubq-xx")) {
    return int64_t{193};
  } else if (al_equal(op, "pand-xx")) {
    return int64_t{195};
  } else if (al_equal(op, "psubd-xx")) {
    return int64_t{199};
  } else if (al_equal(op, "pcmpgtd-xx")) {
    return int64_t{204};
  } else if (al_equal(op, "pmuludq-xx")) {
    return int64_t{205};
  } else if (al_equal(op, "punpckldq-xx")) {
    return int64_t{206};
  } else if (al_equal(op, "pshufd-xxi")) {
    return int64_t{155};
  } else if (al_equal(op, "pshufb-xx")) {
    return int64_t{156};
  } else if (al_equal(op, "palignr-xxi")) {
    return int64_t{157};
  } else if (al_equal(op, "pxor-xx")) {
    return int64_t{168};
  } else if (al_equal(op, "pmaddwd-xx")) {
    return int64_t{217};
  } else if (al_equal(op, "punpcklbw-xx")) {
    return int64_t{218};
  } else if (al_equal(op, "punpckhbw-xx")) {
    return int64_t{219};
  } else if (al_equal(op, "psraw-xi")) {
    return int64_t{220};
  } else if (al_equal(op, "packssdw-xx")) {
    return int64_t{222};
  } else if (al_equal(op, "pandn-xx")) {
    return int64_t{224};
  } else {
    return xa_op_id_bad(op);
  }
}

/// Map 's'-prefixed IR mnemonics (sub/sbb/shifts/syscall/SSE scalar/setcc/SHA-NI) to opcode IDs.
[[nodiscard]] int64_t xa_op_id_s(std::string op) {
  if (al_equal(op, "sub-ri")) {
    return int64_t{12};
  } else if (al_equal(op, "sub-rr")) {
    return int64_t{24};
  } else if (al_equal(op, "sbb-rr")) {
    return int64_t{30};
  } else if (al_equal(op, "shl-ri")) {
    return int64_t{34};
  } else if (al_equal(op, "shr-ri")) {
    return int64_t{35};
  } else if (al_equal(op, "sar-ri")) {
    return int64_t{36};
  } else if (al_equal(op, "syscall")) {
    return int64_t{53};
  } else if (al_equal(op, "shl-rcl")) {
    return int64_t{57};
  } else if (al_equal(op, "shr-rcl")) {
    return int64_t{58};
  } else if (al_equal(op, "sar-rcl")) {
    return int64_t{67};
  } else if (al_equal(op, "subsd-xx")) {
    return int64_t{87};
  } else if (al_equal(op, "subpd-xx")) {
    return int64_t{194};
  } else if (al_equal(op, "subps-xx")) {
    return int64_t{198};
  } else if (al_equal(op, "sqrtsd-xx")) {
    return int64_t{90};
  } else if (al_equal(op, "sqrtpd-xx")) {
    return int64_t{209};
  } else if (al_equal(op, "setcc")) {
    return int64_t{140};
  } else if (al_equal(op, "sha256rnds2-xx")) {
    return int64_t{158};
  } else if (al_equal(op, "sha256msg1-xx")) {
    return int64_t{159};
  } else if (al_equal(op, "sha256msg2-xx")) {
    return int64_t{160};
  } else if (al_equal(op, "sha1rnds4-xxi")) {
    return int64_t{239};
  } else if (al_equal(op, "sha1nexte-xx")) {
    return int64_t{240};
  } else if (al_equal(op, "sha1msg1-xx")) {
    return int64_t{241};
  } else if (al_equal(op, "sha1msg2-xx")) {
    return int64_t{242};
  } else if (al_equal(op, "shufps-xxi")) {
    return int64_t{221};
  } else {
    return xa_op_id_bad(op);
  }
}

/// Map primary AVX/AVX2/FMA 'v'-prefixed f64 and vzeroupper IR mnemonics to opcode IDs.
[[nodiscard]] int64_t xa_op_id_v(std::string op) {
  if (al_equal(op, "vzeroupper")) {
    return int64_t{105};
  } else if (al_equal(op, "vmovupd-ym")) {
    return int64_t{106};
  } else if (al_equal(op, "vmovupd-my")) {
    return int64_t{107};
  } else if (al_equal(op, "vaddpd-yyy")) {
    return int64_t{108};
  } else if (al_equal(op, "vmulpd-yyy")) {
    return int64_t{109};
  } else if (al_equal(op, "vfmadd231pd-yyy")) {
    return int64_t{110};
  } else if (al_equal(op, "vfmadd231sd-xxx")) {
    return int64_t{161};
  } else if (al_equal(op, "vbroadcastsd-ym")) {
    return int64_t{111};
  } else if (al_equal(op, "vextractf128-xyi")) {
    return int64_t{112};
  } else if (al_equal(op, "vpxor-yyy")) {
    return int64_t{113};
  } else if (al_equal(op, "vsubpd-yyy")) {
    return int64_t{212};
  } else if (al_equal(op, "vdivpd-yyy")) {
    return int64_t{213};
  } else if (al_equal(op, "vsqrtpd-yy")) {
    return int64_t{214};
  } else if (al_equal(op, "vfnmadd231sd-xxx")) {
    return int64_t{215};
  } else if (al_equal(op, "vfnmadd231ss-xxx")) {
    return int64_t{216};
  } else if (al_equal(op, "vcvtph2ps-xx")) {
    return int64_t{225};
  } else if (al_equal(op, "vcvtps2ph-xxi")) {
    return int64_t{226};
  } else {
    return xa_op_id_v2(op);
  }
}

/// Map secondary AVX/AVX2/FMA 'v'-prefixed f32 and packed-integer IR mnemonics to opcode IDs.
[[nodiscard]] int64_t xa_op_id_v2(std::string op) {
  if (al_equal(op, "vmovups-ym")) {
    return int64_t{121};
  } else if (al_equal(op, "vmovups-my")) {
    return int64_t{122};
  } else if (al_equal(op, "vaddps-yyy")) {
    return int64_t{123};
  } else if (al_equal(op, "vmulps-yyy")) {
    return int64_t{124};
  } else if (al_equal(op, "vfmadd231ps-yyy")) {
    return int64_t{125};
  } else if (al_equal(op, "vfmadd231ss-xxx")) {
    return int64_t{162};
  } else if (al_equal(op, "vbroadcastss-ym")) {
    return int64_t{126};
  } else if (al_equal(op, "vmovdqu-ym")) {
    return int64_t{127};
  } else if (al_equal(op, "vmovdqu-my")) {
    return int64_t{128};
  } else if (al_equal(op, "vpaddd-yyy")) {
    return int64_t{129};
  } else if (al_equal(op, "vpmulld-yyy")) {
    return int64_t{130};
  } else if (al_equal(op, "vpcmpeqb-yyy")) {
    return int64_t{131};
  } else if (al_equal(op, "vpmovmskb-ry")) {
    return int64_t{132};
  } else if (al_equal(op, "vpbroadcastb-yx")) {
    return int64_t{133};
  } else if (al_equal(op, "vcvtps2pd-ym")) {
    return int64_t{134};
  } else if (al_equal(op, "vmovapd-yy")) {
    return int64_t{164};
  } else if (al_equal(op, "vbroadcastsd-yx")) {
    return int64_t{165};
  } else if (al_equal(op, "vbroadcastss-yx")) {
    return int64_t{166};
  } else if (al_equal(op, "vcvtps2pd-yx")) {
    return int64_t{167};
  } else if (al_equal(op, "vpmovsxdq-ym")) {
    return int64_t{171};
  } else if (al_equal(op, "vpaddq-yyy")) {
    return int64_t{172};
  } else if (al_equal(op, "vpmovsxdq-yx")) {
    return int64_t{173};
  } else if (al_equal(op, "vpor-yyy")) {
    return int64_t{174};
  } else if (al_equal(op, "vfmadd213pd-yyy")) {
    return int64_t{175};
  } else if (al_equal(op, "vfmadd213ps-yyy")) {
    return int64_t{176};
  } else if (al_equal(op, "vpsubq-yyy")) {
    return int64_t{249};
  } else if (al_equal(op, "vpand-yyy")) {
    return int64_t{250};
  } else if (al_equal(op, "vpmuludq-yyy")) {
    return int64_t{251};
  } else if (al_equal(op, "vpunpcklqdq-yyy")) {
    return int64_t{252};
  } else if (al_equal(op, "vpsrlq-yyi")) {
    return int64_t{253};
  } else if (al_equal(op, "vpsllq-yyi")) {
    return int64_t{254};
  } else if (al_equal(op, "vpshufd-yyi")) {
    return int64_t{255};
  } else if (al_equal(op, "vpbroadcastq-yx")) {
    return int64_t{256};
  } else if (al_equal(op, "vinserti128-yyxi")) {
    return int64_t{257};
  } else if (al_equal(op, "vextracti128-xyi")) {
    return int64_t{258};
  } else if (al_equal(op, "vmovq-xr")) {
    return int64_t{259};
  } else if (al_equal(op, "vmovq-rx")) {
    return int64_t{260};
  } else if (al_equal(op, "vpmullq-yyy")) {
    return int64_t{264};
  } else if (al_equal(op, "vprolq-yyi")) {
    return int64_t{265};
  } else if (al_equal(op, "vpcmpgtb-yyy")) {
    return int64_t{268};
  } else if (al_equal(op, "vpcmpgtd-yyy")) {
    return int64_t{269};
  } else if (al_equal(op, "vcmppd-yyyi")) {
    return int64_t{270};
  } else if (al_equal(op, "vmovmskps-ry")) {
    return int64_t{271};
  } else if (al_equal(op, "vmovmskpd-ry")) {
    return int64_t{272};
  } else {
    return xa_op_id_bad(op);
  }
}

/// Dispatch an IR mnemonic string (or passthrough integer ID) by first byte to its numeric opcode.
[[nodiscard]] int64_t xa_op_id(auto op) {
  if (al_is_int(op)) {
    return al_narrow<int64_t>(op);
  } else if (al_len(op) == int64_t{0}) {
    throw std::runtime_error(al_str("Empty IR opcode"));
  } else {
    const auto xar_case_k = al_at_c<0>(op);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{97}:
        {
          return xa_op_id_a(al_narrow<std::string>(op));
        }
        case int64_t{98}:
        {
          if (al_equal(op, "bsf-rr")) {
            return int64_t{78};
          } else if (al_equal(op, "bsr-rr")) {
            return int64_t{139};
          } else if (al_equal(op, "bswap32")) {
            return int64_t{138};
          } else if (al_equal(op, "bswap64")) {
            return int64_t{207};
          } else {
            return xa_op_id_bad(al_narrow<std::string>(op));
          }
        }
        case int64_t{99}:
        {
          return xa_op_id_c(al_narrow<std::string>(op));
        }
        case int64_t{100}:
        {
          if (al_equal(op, "div-r")) {
            return int64_t{65};
          } else if (al_equal(op, "div-r32")) {
            return int64_t{238};
          } else if (al_equal(op, "divsd-xx")) {
            return int64_t{89};
          } else if (al_equal(op, "divpd-xx")) {
            return int64_t{208};
          } else {
            return xa_op_id_bad(al_narrow<std::string>(op));
          }
        }
        case int64_t{102}:
        {
          if (al_equal(op, "fence")) {
            return int64_t{186};
          } else {
            return xa_op_id_bad(al_narrow<std::string>(op));
          }
        }
        case int64_t{104}:
        {
          if (al_equal(op, "hlt")) {
            return int64_t{237};
          } else {
            return xa_op_id_bad(al_narrow<std::string>(op));
          }
        }
        case int64_t{105}:
        {
          if (al_equal(op, "imul-rr")) {
            return int64_t{37};
          } else if (al_equal(op, "imul-r")) {
            return int64_t{64};
          } else if (al_equal(op, "idiv-r")) {
            return int64_t{66};
          } else if (al_equal(op, "imul-rri")) {
            return int64_t{77};
          } else if (al_equal(op, "in-al-dx")) {
            return int64_t{227};
          } else if (al_equal(op, "in-ax-dx")) {
            return int64_t{228};
          } else if (al_equal(op, "in-eax-dx")) {
            return int64_t{229};
          } else {
            return xa_op_id_bad(al_narrow<std::string>(op));
          }
        }
        case int64_t{106}:
        {
          if (al_equal(op, "jcc")) {
            return int64_t{5};
          } else if (al_equal(op, "jcc-s")) {
            return int64_t{6};
          } else if (al_equal(op, "jmp")) {
            return int64_t{7};
          } else if (al_equal(op, "jmp-s")) {
            return int64_t{8};
          } else if (al_equal(op, "jmp-r")) {
            return int64_t{60};
          } else {
            return xa_op_id_bad(al_narrow<std::string>(op));
          }
        }
        case int64_t{108}:
        {
          if (al_equal(op, "label")) {
            return int64_t{0};
          } else if (al_equal(op, "lea-rm")) {
            return int64_t{14};
          } else if (al_equal(op, "lea-rip")) {
            return int64_t{15};
          } else if (al_equal(op, "lea-sib")) {
            return int64_t{148};
          } else if (al_equal(op, "lock-xadd-mr")) {
            return int64_t{72};
          } else if (al_equal(op, "lock-xchg-mr")) {
            return int64_t{73};
          } else if (al_equal(op, "lock-cmpxchg-mr")) {
            return int64_t{74};
          } else {
            return xa_op_id_bad(al_narrow<std::string>(op));
          }
        }
        case int64_t{109}:
        {
          return xa_op_id_m(al_narrow<std::string>(op));
        }
        case int64_t{110}:
        {
          if (al_equal(op, "neg-r")) {
            return int64_t{61};
          } else if (al_equal(op, "not-r")) {
            return int64_t{62};
          } else {
            return xa_op_id_bad(al_narrow<std::string>(op));
          }
        }
        case int64_t{111}:
        {
          if (al_equal(op, "or-rr")) {
            return int64_t{25};
          } else if (al_equal(op, "or-ri")) {
            return int64_t{32};
          } else if (al_equal(op, "out-dx-al")) {
            return int64_t{230};
          } else if (al_equal(op, "out-dx-ax")) {
            return int64_t{231};
          } else if (al_equal(op, "out-dx-eax")) {
            return int64_t{232};
          } else {
            return xa_op_id_bad(al_narrow<std::string>(op));
          }
        }
        case int64_t{112}:
        {
          return xa_op_id_p(al_narrow<std::string>(op));
        }
        case int64_t{113}:
        {
          if (al_equal(op, "quad-data")) {
            return int64_t{46};
          } else if (al_equal(op, "quad-label")) {
            return int64_t{47};
          } else {
            return xa_op_id_bad(al_narrow<std::string>(op));
          }
        }
        case int64_t{114}:
        {
          if (al_equal(op, "ret")) {
            return int64_t{21};
          } else if (al_equal(op, "rep-movsb")) {
            return int64_t{54};
          } else if (al_equal(op, "rep-movsq")) {
            return int64_t{55};
          } else if (al_equal(op, "rep-stosb")) {
            return int64_t{243};
          } else if (al_equal(op, "rep-stosq")) {
            return int64_t{244};
          } else if (al_equal(op, "rdtsc")) {
            return int64_t{68};
          } else if (al_equal(op, "ror-ri32")) {
            return int64_t{137};
          } else if (al_equal(op, "ror-ri64")) {
            return int64_t{183};
          } else if (al_equal(op, "rdgsbase")) {
            return int64_t{177};
          } else if (al_equal(op, "rdmsr")) {
            return int64_t{233};
          } else if (al_equal(op, "rdrand-r")) {
            return int64_t{235};
          } else if (al_equal(op, "rdseed-r")) {
            return int64_t{236};
          } else if (al_equal(op, "roundsd-xxi")) {
            return int64_t{262};
          } else {
            return xa_op_id_bad(al_narrow<std::string>(op));
          }
        }
        case int64_t{115}:
        {
          return xa_op_id_s(al_narrow<std::string>(op));
        }
        case int64_t{116}:
        {
          if (al_equal(op, "test-ri")) {
            return int64_t{13};
          } else if (al_equal(op, "test-rr")) {
            return int64_t{28};
          } else {
            return xa_op_id_bad(al_narrow<std::string>(op));
          }
        }
        case int64_t{117}:
        {
          if (al_equal(op, "ucomisd-xx")) {
            return int64_t{91};
          } else if (al_equal(op, "unpcklpd-xx")) {
            return int64_t{101};
          } else if (al_equal(op, "unpckhpd-xx")) {
            return int64_t{102};
          } else {
            return xa_op_id_bad(al_narrow<std::string>(op));
          }
        }
        case int64_t{118}:
        {
          return xa_op_id_v(al_narrow<std::string>(op));
        }
        case int64_t{119}:
        {
          if (al_equal(op, "wrgsbase")) {
            return int64_t{178};
          } else if (al_equal(op, "wrmsr")) {
            return int64_t{234};
          } else {
            return xa_op_id_bad(al_narrow<std::string>(op));
          }
        }
        case int64_t{120}:
        {
          if (al_equal(op, "xor-rr")) {
            return int64_t{27};
          } else if (al_equal(op, "xor-rr32")) {
            return int64_t{163};
          } else if (al_equal(op, "xor-ri")) {
            return int64_t{33};
          } else if (al_equal(op, "xgetbv")) {
            return int64_t{104};
          } else {
            return xa_op_id_bad(al_narrow<std::string>(op));
          }
        }
        case int64_t{122}:
        {
          if (al_equal(op, "zero-bytes")) {
            return int64_t{49};
          } else {
            return xa_op_id_bad(al_narrow<std::string>(op));
          }
        }
        default: break;
      }
    }
    return xa_op_id_bad(al_narrow<std::string>(op));
  }
}

/// Tail-recursively convert any string-head IR instructions into dense numeric-opcode form.
[[nodiscard]] AlVal xa_norm_insts_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_is_int(op)) {
      return xa_norm_insts_loop(al_tail(xs), al_cons(ins, acc));
    } else {
      const auto nins = al_cons(xa_op_id(op), al_tail(ins));
      return xa_norm_insts_loop(al_tail(xs), al_cons(nins, acc));
    }
  }
}

/// Fast-path scan checking whether an instruction list still contains string mnemonics needing normalization.
[[nodiscard]] AlVal xa_has_str_op_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_is_null(al_is_int(al_head(al_head(xs))))) {
    return true;
  } else {
    return xa_has_str_op_p(al_tail(xs));
  }
}

/// Normalize an IR stream to numeric opcodes only if any string mnemonics are present.
[[nodiscard]] AlVal xa_norm_insts(auto xs) {
  if (al_is_null(xa_has_str_op_p(xs))) {
    return xs;
  } else {
    return xa_norm_insts_loop(xs, nullptr);
  }
}

/// Prepend a zero-operand x86-64 IR instruction onto a reverse instruction accumulator.
[[nodiscard]] AlVal xa_op0(auto op, auto acc) {
  return al_cons(al_list(xa_op_id(op)), acc);
}

/// Prepend a one-operand x86-64 IR instruction onto a reverse instruction accumulator.
[[nodiscard]] AlVal xa_op1(auto op, auto x, auto acc) {
  return al_cons(al_list(xa_op_id(op), x), acc);
}

/// Prepend a two-operand x86-64 IR instruction onto a reverse instruction accumulator.
[[nodiscard]] AlVal xa_op2(auto op, auto x, auto y, auto acc) {
  return al_cons(al_list(xa_op_id(op), x, y), acc);
}

/// Prepend a three-operand x86-64 IR instruction onto a reverse instruction accumulator.
[[nodiscard]] AlVal xa_op3(auto op, auto x, auto y, auto z, auto acc) {
  return al_cons(al_list(xa_op_id(op), x, y, z), acc);
}

/// Detect symbols with the 'xa-' prefix so xa-asm/xa-emit pass helper calls through unchanged.
[[nodiscard]] AlVal xa_asm_is_xa_sym_p(auto s) {
  if (al_is_null(al_is_sym(s))) {
    return nullptr;
  } else {
    const auto st = al_string_downcase(al_str(s));
    return ((al_len(st) >= int64_t{3}) && al_equal(al_sub(st, int64_t{0}, int64_t{3}), "xa-"));
  }
}

/// Reject nested xa-asm/xa-emit/xa-cmod-upd/xa-fnctx-upd macros inside instruction pipelines.
[[nodiscard]] AlVal xa_asm_forbid_nested_p(auto s) {
  if (al_is_null(al_is_sym(s))) {
    return nullptr;
  } else {
    const auto st = al_string_downcase(al_str(s));
    return (al_equal(st, "xa-asm") ||
      al_equal(st, "xa-emit") ||
      al_equal(st, "xa-cmod-upd") ||
      al_equal(st, "xa-fnctx-upd"));
  }
}

/// Verify an S-expression operand list is nil-terminated before macro-expanding IR steps.
[[nodiscard]] AlVal xa_asm_proper_list_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    return xa_asm_proper_list_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Lower one xa-asm step into a threaded xa-op0..3 call or pass through a valid xa-* helper.
[[nodiscard]] AlVal xa_asm_step(auto op) {
  if (al_is_sym(op) && (!al_is_null(op)) && (!(al_eq(op, true)))) {
    if (al_truthy(xa_asm_forbid_nested_p(op))) {
      throw std::runtime_error(al_str(al_cat("xa-asm: nested macro step not allowed: ", al_str(op))));
    } else {
      return op;
    }
  } else if (al_is_pair(op) && al_truthy(xa_asm_is_xa_sym_p(al_head(op)))) {
    if (al_truthy(xa_asm_forbid_nested_p(al_head(op)))) {
      throw std::runtime_error(al_str(al_cat("xa-asm: nested macro step not allowed: ", al_str(al_head(op)))));
    } else {
      return op;
    }
  } else if (al_is_pair(op) && al_is_sym(al_head(op)) && al_truthy(xa_asm_proper_list_p(al_tail(op)))) {
    const auto mn = al_string_downcase(al_str(al_head(op)));
    const auto id = xa_op_id(mn);
    const auto args = al_tail(op);
    const auto n = xa_list_len(args);
    if (al_equal(n, int64_t{0})) {
      return al_list(al_sym("xa-op0"), id);
    } else if (al_equal(n, int64_t{1})) {
      return al_list(al_sym("xa-op1"), id, al_nth(int64_t{0}, args));
    } else if (al_equal(n, int64_t{2})) {
      return al_list(al_sym("xa-op2"), id, al_nth(int64_t{0}, args), al_nth(int64_t{1}, args));
    } else if (al_equal(n, int64_t{3})) {
      return al_list(
        al_sym("xa-op3"),
        id,
        al_nth(int64_t{0}, args),
        al_nth(int64_t{1}, args),
        al_nth(int64_t{2}, args)
      );
    } else {
      throw std::runtime_error(al_str(al_cat("xa-asm: invalid operand count for ", mn)));
    }
  } else {
    throw std::runtime_error(al_str("xa-asm: invalid instruction form"));
  }
}

/// Tail-recursively expand every step in an xa-asm body into a list of ->> pipeline forms.
[[nodiscard]] AlVal xa_asm_steps_loop(auto ops, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    return xa_asm_steps_loop(al_tail(ops), al_cons(xa_asm_step(al_head(ops)), acc));
  }
}

/// Compile-time macro threading x86-64 IR instructions onto a reverse accumulator via ->>.
// macro
[[nodiscard]] AlVal xa_asm(auto acc, const std::vector<AlVal>& ops) {
  return al_cons(al_sym("->>"), al_cons(acc, xa_asm_steps_loop(ops, nullptr)));
}

/// Lower one xa-emit step into an xa-cmod-emit call or pass through a valid xa-* module helper.
[[nodiscard]] AlVal xa_emit_step(auto op) {
  if (al_is_sym(op) && (!al_is_null(op)) && (!(al_eq(op, true)))) {
    if (al_truthy(xa_asm_forbid_nested_p(op))) {
      throw std::runtime_error(al_str(al_cat("xa-emit: nested macro step not allowed: ", al_str(op))));
    } else {
      return op;
    }
  } else if (al_is_pair(op) && al_truthy(xa_asm_is_xa_sym_p(al_head(op)))) {
    if (al_truthy(xa_asm_forbid_nested_p(al_head(op)))) {
      throw std::runtime_error(al_str(al_cat("xa-emit: nested macro step not allowed: ", al_str(al_head(op)))));
    } else {
      return op;
    }
  } else if (al_is_pair(op) && al_is_sym(al_head(op)) && al_truthy(xa_asm_proper_list_p(al_tail(op)))) {
    const auto mn = al_string_downcase(al_str(al_head(op)));
    const auto id = xa_op_id(mn);
    const auto args = al_tail(op);
    const auto n = xa_list_len(args);
    if (n > int64_t{4}) {
      throw std::runtime_error(al_str(al_cat("xa-emit: invalid operand count for ", mn)));
    } else {
      return al_list(al_sym("xa-cmod-emit"), al_cons(al_sym("list"), al_cons(id, args)));
    }
  } else {
    throw std::runtime_error(al_str("xa-emit: invalid instruction form"));
  }
}

/// Tail-recursively expand every step in an xa-emit body into a list of ->> pipeline forms.
[[nodiscard]] AlVal xa_emit_steps_loop(auto ops, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    return xa_emit_steps_loop(al_tail(ops), al_cons(xa_emit_step(al_head(ops)), acc));
  }
}

/// Compile-time macro threading x86-64 IR instructions directly onto a compiler module state via ->>.
// macro
[[nodiscard]] AlVal xa_emit(auto mod, const std::vector<AlVal>& ops) {
  return al_cons(al_sym("->>"), al_cons(mod, xa_emit_steps_loop(ops, nullptr)));
}

/// Linear membership test over small keyword, register, and label lists.
template <typename A = AlVal>
[[nodiscard]] bool xa_sys_memq(A x, std::vector<A> xs) {
  if (al_list_empty(xs)) {
    return false;
  } else if (al_equal(al_head(xs), x)) {
    return true;
  } else {
    return xa_sys_memq(x, al_tail(xs));
  }
}

/// Emit cnt pushes of rax (= tag 7 nil) to zero-initialize large GC root frames.
[[nodiscard]] AlVal xa_rt_pro_loop(auto cnt, auto acc) {
  if (cnt <= int64_t{0}) {
    return acc;
  } else {
    const auto buf = xa_asm(acc, push(int64_t{0}));
    return xa_rt_pro_loop((cnt - int64_t{1}), buf);
  }
}

/// Emit cnt compact push-imm 7 instructions to initialize small GC root slots to nil.
[[nodiscard]] AlVal xa_rt_pro_push7_loop(auto cnt, auto acc) {
  if (cnt <= int64_t{0}) {
    return acc;
  } else {
    const auto buf = xa_asm(acc, push_i(int64_t{7}));
    return xa_rt_pro_push7_loop((cnt - int64_t{1}), buf);
  }
}

/// Initialize extra GC-traced stack frame slots with tagged nil (7) using inline pushes or rax.
[[nodiscard]] AlVal xa_rt_pro_slots(auto extra, auto acc) {
  if (extra <= int64_t{0}) {
    return acc;
  } else if (extra <= int64_t{4}) {
    return xa_rt_pro_push7_loop(extra, acc);
  } else {
    const auto buf = xa_asm(acc, mov_ri(int64_t{0}, int64_t{7}));
    return xa_rt_pro_loop(extra, buf);
  }
}

/// Emit the standard Alien runtime GC-scannable frame prologue: push rbp, nslots tag, rbx/r14/r15, nil slots, and raw scratch.
/// A frame needing more GC slots than the walkers scan fails the compile (`xa-frame-slots-check`).
[[nodiscard]] AlVal xa_rt_pro_with(auto nslots, auto rawb, auto acc) {
  [[maybe_unused]] const auto _n = xa_frame_slots_check(al_narrow<int64_t>(nslots));
  const auto buf = xa_asm(acc, push(int64_t{5}));
  const auto buf_2 = xa_asm(buf, mov_rr(int64_t{5}, int64_t{4}));
  const auto buf_3 = xa_asm(buf_2, push_i(nslots));
  const auto buf_4 = xa_asm(buf_3, push(int64_t{3}));
  const auto buf_5 = xa_asm(buf_4, push(int64_t{14}));
  const auto buf_6 = xa_asm(buf_5, push(int64_t{15}));
  const auto extra = (nslots - int64_t{3});
  const auto buf_7 = xa_rt_pro_slots(extra, buf_6);
  if (rawb > int64_t{0}) {
    return xa_asm(buf_7, sub_ri(int64_t{4}, rawb));
  } else {
    return buf_7;
  }
}

/// Emit the standard Alien runtime frame epilogue restoring r15/r14/rbx/rsp/rbp and returning.
[[nodiscard]] AlVal xa_rt_epi_onto(auto acc) {
  return xa_asm(
    acc,
    mov_rm(int64_t{15}, int64_t{5}, int64_t{-32}),
    mov_rm(int64_t{14}, int64_t{5}, int64_t{-24}),
    mov_rm(int64_t{3}, int64_t{5}, int64_t{-16}),
    mov_rr(int64_t{4}, int64_t{5}),
    pop(int64_t{5}),
    ret()
  );
}

/// Emit a NUL-terminated 8-byte-aligned C string literal into .data under label lbl (shared by the
/// portable-runtime and AIR XAO data emitters).
[[nodiscard]] AlVal xa_rt_data_cstr(auto lbl, auto text, auto acc) {
  return xa_asm(acc, label(lbl), ascii(text), zero_bytes(int64_t{1}), align8());
}

/// Emit a byte-addressed C string without padding; callers must align any following tagged objects.
[[nodiscard]] AlVal xa_rt_data_packed_cstr(auto lbl, auto text, auto acc) {
  return xa_asm(acc, label(lbl), ascii(text), zero_bytes(int64_t{1}));
}

/// Emit a labeled 64-bit integer scalar word into .data.
[[nodiscard]] AlVal xa_rt_data_q(auto lbl, auto val, auto acc) {
  const auto buf = xa_asm(acc, label(lbl));
  return xa_asm(buf, quad_data(val));
}

/// Convert a 0-based local frame slot index to its negative rbp byte offset below the saved prologue registers
/// (shared by the buffer-based init/quote emitters).
[[nodiscard]] int64_t xa_slot_off(int64_t slot) {
  const auto s8 = (slot * int64_t{8});
  return (int64_t{-40} - s8);
}

/// Largest GC slot count a counted frame may declare in its `[fp-8]` header: the runtime GC stack walkers scan a frame
/// only while that header is below 65536, so the slots of a larger frame would never be traced or updated.
[[nodiscard]] int64_t xa_frame_max_slots() {
  return int64_t{65535};
}

/// Return `nslots` when a counted frame of that many GC slots stays within `xa-frame-max-slots`; otherwise fail the
/// compile, since the GC would silently skip the whole frame and leave its objects stale after the first collection.
[[nodiscard]] int64_t xa_frame_slots_check(int64_t nslots) {
  if (nslots > xa_frame_max_slots()) {
    throw std::runtime_error(al_str(al_cat("Frame error: a counted GC frame needs ", al_cat(al_str(nslots), " slots, above the 65535 the GC stack walkers scan (nest quoted literals less deeply or split the function)"))));
  } else {
    return nslots;
  }
}

/// Highest init-frame GC slot a quoted `#(...)` literal may stage its elements in for one `rt_b_vec` call (16 KiB of
/// slots, half the 4096-slot sandbox frame cap). A literal whose `n` staging slots would end past it is built in place in
/// a heap vector instead (one slot), which keeps every startup init frame small and far below `xa-frame-max-slots`
/// however wide its quoted vectors are.
[[nodiscard]] int64_t xa_init_qvec_slot_budget() {
  return int64_t{2048};
}

/// True when a quoted vector literal of `n` elements whose staging slots start at init-frame slot `slot` evaluates its
/// elements into consecutive GC slots for `rt_b_vec`; nil selects the in-place build (`rt_w2p_alloc_vec_nil`, then one
/// `rt_rem_slot` barrier store per element). Every x86-64 and AArch64 quote emitter and slot counter uses this test.
[[nodiscard]] bool xa_init_qvec_staged_p(int64_t slot, int64_t n) {
  return (al_fx_add(slot, n) <= xa_init_qvec_slot_budget());
}

/// Emits one static 40-byte first-class builtin closure descriptor (header 10272, entry label, arity, nenv=0, self=nil),
/// self-aligned to 8 bytes: its tagged value is address + 4, so an odd start after an unaligned record reads as tag 5.
[[nodiscard]] AlVal xa_rt_data_bclo(auto clbl, auto flbl, auto arity, auto acc) {
  return xa_asm(
    acc,
    align8(),
    label(clbl),
    quad_data(int64_t{10272}),
    quad_label(flbl),
    quad_data(arity),
    quad_data(int64_t{0}),
    quad_data(int64_t{7})
  );
}

/// Pack an even-length list of 32-bit unsigned constants into little-endian 64-bit .data quad words.
[[nodiscard]] AlVal xa_rt_act_emit_u32s_onto(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto w0 = al_head(xs);
    const auto w1 = al_nth(int64_t{1}, xs);
    const auto q = ((w1 * int64_t{4294967296LL}) + w0);
    return xa_rt_act_emit_u32s_onto(al_tail(al_tail(xs)), xa_asm(acc, quad_data(q)));
  }
}

/// Return the 64 FIPS 180-4 SHA-256 round constants K[0..63].
[[nodiscard]] AlVal xa_rt_act_sha_k_list() {
  return sexp(
    int64_t{1116352408},
    int64_t{1899447441},
    int64_t{3049323471LL},
    int64_t{3921009573LL},
    int64_t{961987163},
    int64_t{1508970993},
    int64_t{2453635748LL},
    int64_t{2870763221LL},
    int64_t{3624381080LL},
    int64_t{310598401},
    int64_t{607225278},
    int64_t{1426881987},
    int64_t{1925078388},
    int64_t{2162078206LL},
    int64_t{2614888103LL},
    int64_t{3248222580LL},
    int64_t{3835390401LL},
    int64_t{4022224774LL},
    int64_t{264347078},
    int64_t{604807628},
    int64_t{770255983},
    int64_t{1249150122},
    int64_t{1555081692},
    int64_t{1996064986},
    int64_t{2554220882LL},
    int64_t{2821834349LL},
    int64_t{2952996808LL},
    int64_t{3210313671LL},
    int64_t{3336571891LL},
    int64_t{3584528711LL},
    int64_t{113926993},
    int64_t{338241895},
    int64_t{666307205},
    int64_t{773529912},
    int64_t{1294757372},
    int64_t{1396182291},
    int64_t{1695183700},
    int64_t{1986661051},
    int64_t{2177026350LL},
    int64_t{2456956037LL},
    int64_t{2730485921LL},
    int64_t{2820302411LL},
    int64_t{3259730800LL},
    int64_t{3345764771LL},
    int64_t{3516065817LL},
    int64_t{3600352804LL},
    int64_t{4094571909LL},
    int64_t{275423344},
    int64_t{430227734},
    int64_t{506948616},
    int64_t{659060556},
    int64_t{883997877},
    int64_t{958139571},
    int64_t{1322822218},
    int64_t{1537002063},
    int64_t{1747873779},
    int64_t{1955562222},
    int64_t{2024104815},
    int64_t{2227730452LL},
    int64_t{2361852424LL},
    int64_t{2428436474LL},
    int64_t{2756734187LL},
    int64_t{3204031479LL},
    int64_t{3329325298LL}
  );
}

/// Emit one 4-round Intel SHA-NI group g (0..15) with interleaved message schedule expansion.
/// Expects rsi=block64, r8=&K32[0], xmm1=STATE0[A,B,E,F], xmm2=STATE1[C,D,G,H], xmm8=SHUF_MASK,
/// xmm3..xmm6 preloaded & byte-swapped with W[0..15], and xmm11..xmm14 preloaded with K[0..3].
/// Places `pshufd xmm0, xmm0, 14` immediately after the first `sha256rnds2` to hide its latency behind msg2.
[[nodiscard]] AlVal xa_rt_act_emit_shani_group_onto(auto g, auto acc) {
  const auto m0 = (int64_t{3} + (g & int64_t{3}));
  const auto m1 = (int64_t{3} + ((g + int64_t{1}) & int64_t{3}));
  const auto m3 = (int64_t{3} + ((g + int64_t{3}) & int64_t{3}));
  const auto koff = (g * int64_t{16});
  const auto a2 = [&]() -> AlVal {
    if (g < int64_t{4}) {
      return xa_asm(
        acc,
        movdqa_xx(int64_t{0}, (int64_t{11} + g)),
        paddd_xx(int64_t{0}, m0),
        sha256rnds2_xx(int64_t{2}, int64_t{1}),
        pshufd_xxi(int64_t{0}, int64_t{0}, int64_t{14})
      );
    } else {
      return xa_asm(
        acc,
        movdqu_xm(int64_t{0}, int64_t{8}, koff),
        paddd_xx(int64_t{0}, m0),
        sha256rnds2_xx(int64_t{2}, int64_t{1}),
        pshufd_xxi(int64_t{0}, int64_t{0}, int64_t{14})
      );
    }
  }();
  const auto a3 = [&]() -> AlVal {
    if ((g >= int64_t{3}) && (g <= int64_t{14})) {
      return xa_asm(
        a2,
        movdqa_xx(int64_t{7}, m0),
        palignr_xxi(int64_t{7}, m3, int64_t{4}),
        paddd_xx(m1, int64_t{7}),
        sha256msg2_xx(m1, m0)
      );
    } else {
      return a2;
    }
  }();
  const auto a4 = al_if(((g >= int64_t{1}) && (g <= int64_t{12})), [&]() { return xa_asm(a3, sha256msg1_xx(m3, m0)); }, [&]() { return a3; });
  return xa_asm(a4, sha256rnds2_xx(int64_t{1}, int64_t{2}));
}

/// Tail-recursively emit all 16 4-round SHA-NI groups (rounds 0..63).
[[nodiscard]] AlVal xa_rt_act_emit_shani_groups_loop(auto g, auto acc) {
  if (g >= int64_t{16}) {
    return acc;
  } else {
    return xa_rt_act_emit_shani_groups_loop(
      (g + int64_t{1}),
      xa_rt_act_emit_shani_group_onto(g, acc)
    );
  }
}

/// Emit the shared 64-round SHA-NI block compression core: preloads all 4 message words W[0..15] up front,
/// saves initial STATE0/STATE1 in xmm9/xmm10, runs 16 4-round groups using preloaded K[0..3] in xmm11..xmm14,
/// and accumulates back into xmm1/xmm2. Preserves GPRs, xmm8, and xmm11..xmm14; clobbers xmm0, xmm3..7, xmm9..10.
[[nodiscard]] AlVal xa_rt_act_emit_shani_64rounds_onto(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = xa_asm(
    acc,
    movdqu_xm(int64_t{3}, int64_t{6}, int64_t{0}),
    movdqu_xm(int64_t{4}, int64_t{6}, int64_t{16}),
    movdqu_xm(int64_t{5}, int64_t{6}, int64_t{32}),
    movdqu_xm(int64_t{6}, int64_t{6}, int64_t{48}),
    pshufb_xx(int64_t{3}, int64_t{8}),
    pshufb_xx(int64_t{4}, int64_t{8}),
    pshufb_xx(int64_t{5}, int64_t{8}),
    pshufb_xx(int64_t{6}, int64_t{8}),
    movdqa_xx(int64_t{9}, int64_t{1}),
    movdqa_xx(int64_t{10}, int64_t{2})
  );
  [[maybe_unused]] const auto _x_th_2 = xa_rt_act_emit_shani_groups_loop(int64_t{0}, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_op2("paddd-xx", int64_t{1}, int64_t{9}, _x_th_2);
  return xa_op2("paddd-xx", int64_t{2}, int64_t{10}, _x_th_3);
}

/// Return the 6-byte encoding of SSE4.2 `crc32 rax, qword ptr [rsi]` (F2 48 0F 38 F1 06).
[[nodiscard]] AlVal xa_rt_crc32c_q_bytes() {
  return al_bytes_concat(al_list(
    al_bytes_byte(int64_t{242}),
    al_bytes_byte(int64_t{72}),
    al_bytes_byte(int64_t{15}),
    al_bytes_byte(int64_t{56}),
    al_bytes_byte(int64_t{241}),
    al_bytes_byte(int64_t{6})
  ));
}

/// Return the 5-byte encoding of SSE4.2 `crc32 eax, byte ptr [rsi]` (F2 0F 38 F0 06).
[[nodiscard]] AlVal xa_rt_crc32c_b_bytes() {
  return al_bytes_concat(al_list(
    al_bytes_byte(int64_t{242}),
    al_bytes_byte(int64_t{15}),
    al_bytes_byte(int64_t{56}),
    al_bytes_byte(int64_t{240}),
    al_bytes_byte(int64_t{6})
  ));
}

/// Emit the x86-64 SSE4.2 (+ optional PCLMULQDQ / AVX2+VPCLMULQDQ) CRC32C leaf `rt_crc32c_hw(rdi=seed_u32, rsi=ptr, rdx=len) -> rax=crc_u32`.
/// Frameless SysV nogc leaf; callers gate on `(rt_has_sse42 & 1) != 0` (`1`=SSE4.2, `3`=SSE4.2+PCLMUL, `7`=+VPCLMUL, `2`=SW).
/// Negative len runs `m4b_detect_sse42` and returns the flag stored.
[[nodiscard]] AlVal xa_rt_crc32c_hw_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("rt_crc32c_hw"),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("l", ".Lrt_crc32c_hw_probe"),
    mov_rr32(int64_t{0}, int64_t{7}),
    not_r(int64_t{0}),
    mov_rr32(int64_t{0}, int64_t{0})
  );
  const auto a1 = xa_rt_crc32c_fast_onto(a0);
  return xa_asm(
    a1,
    label(".Lrt_crc32c_hw_1w"),
    cmp_ri(int64_t{2}, int64_t{8}),
    jcc("b", ".Lrt_crc32c_hw_tail"),
    label(".Lrt_crc32c_hw_q"),
    ascii(xa_rt_crc32c_q_bytes()),
    add_ri(int64_t{6}, int64_t{8}),
    sub_ri(int64_t{2}, int64_t{8}),
    cmp_ri(int64_t{2}, int64_t{8}),
    jcc("ae", ".Lrt_crc32c_hw_q"),
    label(".Lrt_crc32c_hw_tail"),
    cmp_ri(int64_t{2}, int64_t{0}),
    jcc("e", ".Lrt_crc32c_hw_done"),
    label(".Lrt_crc32c_hw_b"),
    ascii(xa_rt_crc32c_b_bytes()),
    add_ri(int64_t{6}, int64_t{1}),
    sub_ri(int64_t{2}, int64_t{1}),
    jcc("ne", ".Lrt_crc32c_hw_b"),
    label(".Lrt_crc32c_hw_done"),
    not_r(int64_t{0}),
    mov_rr32(int64_t{0}, int64_t{0}),
    ret(),
    label(".Lrt_crc32c_hw_probe"),
    call("m4b_detect_sse42"),
    mov_rrip(int64_t{0}, "rt_has_sse42"),
    ret(),
    xa_rt_crc32c_detect_onto
  );
}

/// Emit `m4b_detect_sse42()`, called by `m4b_detect_cpu_features`: sets `rt_has_sse42` to 1 when CPUID.1:ECX bit 20
/// (SSE4.2) is set and `ALIEN_NO_SSE42=1` is absent from the environment, else to 2 (portable CRC32C loop). Keeps rbx.
[[nodiscard]] AlVal xa_rt_crc32c_detect_onto(auto acc) {
  return xa_asm(
    acc,
    label("m4b_detect_sse42"),
    push(int64_t{3}),
    mov_ri(int64_t{0}, int64_t{1}),
    xor_rr(int64_t{1}, int64_t{1}),
    cpuid(),
    pop(int64_t{3}),
    mov_ri(int64_t{0}, int64_t{2}),
    test_ri(int64_t{1}, int64_t{1048576}),
    jcc("e", ".Lrt_sse42_store"),
    mov_rrip(int64_t{8}, "rt_cli_envp"),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("e", ".Lrt_sse42_set"),
    label(".Lrt_sse42_env_lp"),
    mov_rm(int64_t{9}, int64_t{8}, int64_t{0}),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", ".Lrt_sse42_set"),
    add_ri(int64_t{8}, int64_t{8}),
    lea_rip(int64_t{10}, ".Lrt_sse42_env_key"),
    mov_ri(int64_t{11}, int64_t{15}),
    label(".Lrt_sse42_env_cmp"),
    cmp_ri(int64_t{11}, int64_t{0}),
    jcc("e", ".Lrt_sse42_env_hit"),
    movzx_rm8(int64_t{0}, int64_t{9}, int64_t{0}),
    movzx_rm8(int64_t{2}, int64_t{10}, int64_t{0}),
    cmp_rr(int64_t{0}, int64_t{2}),
    jcc("ne", ".Lrt_sse42_env_lp"),
    add_ri(int64_t{9}, int64_t{1}),
    add_ri(int64_t{10}, int64_t{1}),
    sub_ri(int64_t{11}, int64_t{1}),
    jmp(".Lrt_sse42_env_cmp"),
    label(".Lrt_sse42_env_hit"),
    movzx_rm8(int64_t{0}, int64_t{9}, int64_t{0}),
    cmp_ri(int64_t{0}, int64_t{49}),
    jcc("ne", ".Lrt_sse42_env_lp"),
    movzx_rm8(int64_t{0}, int64_t{9}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lrt_sse42_no"),
    jmp(".Lrt_sse42_env_lp"),
    label(".Lrt_sse42_no"),
    mov_ri(int64_t{0}, int64_t{2}),
    jmp(".Lrt_sse42_store"),
    label(".Lrt_sse42_set"),
    mov_ri(int64_t{0}, int64_t{1}),
    test_ri(int64_t{1}, int64_t{2}),
    jcc("e", ".Lrt_sse42_store"),
    mov_ri(int64_t{0}, int64_t{3}),
    mov_rr(int64_t{10}, int64_t{1}),
    and_ri(int64_t{10}, int64_t{402653184}),
    cmp_ri(int64_t{10}, int64_t{402653184}),
    jcc("ne", ".Lrt_sse42_store"),
    mov_rrip(int64_t{8}, "rt_has_sse42"),
    test_ri(int64_t{8}, int64_t{8}),
    jcc("ne", ".Lrt_sse42_cap3_sticky"),
    mov_rrip(int64_t{8}, "rt_cli_envp"),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("e", ".Lrt_sse42_vpchk"),
    label(".Lrt_sse42_noavx_lp"),
    mov_rm(int64_t{9}, int64_t{8}, int64_t{0}),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", ".Lrt_sse42_vpchk"),
    add_ri(int64_t{8}, int64_t{8}),
    lea_rip(int64_t{10}, ".Lrt_sse42_noavx_key"),
    mov_ri(int64_t{11}, int64_t{14}),
    label(".Lrt_sse42_noavx_cmp"),
    cmp_ri(int64_t{11}, int64_t{0}),
    jcc("e", ".Lrt_sse42_noavx_hit"),
    movzx_rm8(int64_t{0}, int64_t{9}, int64_t{0}),
    movzx_rm8(int64_t{2}, int64_t{10}, int64_t{0}),
    cmp_rr(int64_t{0}, int64_t{2}),
    jcc("ne", ".Lrt_sse42_noavx_lp"),
    add_ri(int64_t{9}, int64_t{1}),
    add_ri(int64_t{10}, int64_t{1}),
    sub_ri(int64_t{11}, int64_t{1}),
    jmp(".Lrt_sse42_noavx_cmp"),
    label(".Lrt_sse42_noavx_hit"),
    movzx_rm8(int64_t{0}, int64_t{9}, int64_t{0}),
    cmp_ri(int64_t{0}, int64_t{49}),
    jcc("ne", ".Lrt_sse42_noavx_lp"),
    movzx_rm8(int64_t{0}, int64_t{9}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lrt_sse42_cap3"),
    jmp(".Lrt_sse42_noavx_lp"),
    label(".Lrt_sse42_cap3"),
    mov_ri(int64_t{0}, int64_t{3}),
    jmp(".Lrt_sse42_store"),
    label(".Lrt_sse42_vpchk"),
    push(int64_t{3}),
    mov_ri(int64_t{0}, int64_t{0}),
    cpuid(),
    cmp_ri(int64_t{0}, int64_t{7}),
    jcc("b", ".Lrt_sse42_novp"),
    xor_rr(int64_t{1}, int64_t{1}),
    xgetbv(),
    and_ri(int64_t{0}, int64_t{6}),
    cmp_ri(int64_t{0}, int64_t{6}),
    jcc("ne", ".Lrt_sse42_novp"),
    mov_ri(int64_t{0}, int64_t{7}),
    xor_rr(int64_t{1}, int64_t{1}),
    cpuid(),
    test_ri(int64_t{3}, int64_t{32}),
    jcc("e", ".Lrt_sse42_novp"),
    test_ri(int64_t{1}, int64_t{1024}),
    jcc("e", ".Lrt_sse42_novp"),
    pop(int64_t{3}),
    mov_ri(int64_t{0}, int64_t{7}),
    jmp(".Lrt_sse42_store"),
    label(".Lrt_sse42_novp"),
    pop(int64_t{3}),
    mov_ri(int64_t{0}, int64_t{3}),
    jmp(".Lrt_sse42_store"),
    label(".Lrt_sse42_cap3_sticky"),
    mov_ri(int64_t{0}, int64_t{11}),
    label(".Lrt_sse42_store"),
    mov_ripr("rt_has_sse42", int64_t{0}),
    ret(),
    label(".Lrt_sse42_env_key"),
    ascii("ALIEN_NO_SSE42="),
    label(".Lrt_sse42_noavx_key"),
    ascii("ALIEN_NO_AVX2=")
  );
}

/// Emit `rt_x64_detect_avx2_fma()` and `rt_x64_detect_avx512vl_dq()`: probe CPUID + OSXSAVE + XGETBV(0) + F16C + AVX2
/// and AVX-512F+DQ+VL for C-hosted `--out-obj`/`--lib`/ACR/Win64 binaries. Preserves rbx, rsi, rdi (SysV & Win64 safe).
[[nodiscard]] AlVal xa_rt_x64_detect_avx2_onto(auto acc) {
  return xa_asm(
    acc,
    label("rt_x64_detect_avx2_fma"),
    push(int64_t{3}),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_ripr("rt_has_avx512vl_dq", int64_t{0}),
    cpuid(),
    mov_rr(int64_t{8}, int64_t{0}),
    cmp_ri(int64_t{8}, int64_t{1}),
    jcc("b", ".Lrt_det_avx2_done"),
    mov_ri(int64_t{0}, int64_t{1}),
    cpuid(),
    mov_rr(int64_t{9}, int64_t{1}),
    mov_rr(int64_t{10}, int64_t{9}),
    and_ri(int64_t{10}, int64_t{939524096}),
    cmp_ri(int64_t{10}, int64_t{939524096}),
    jcc("ne", ".Lrt_det_chk_avx2"),
    xor_rr(int64_t{1}, int64_t{1}),
    xgetbv(),
    and_ri(int64_t{0}, int64_t{6}),
    cmp_ri(int64_t{0}, int64_t{6}),
    jcc("ne", ".Lrt_det_avx2_done"),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_ripr("rt_has_f16c", int64_t{0}),
    label(".Lrt_det_chk_avx2"),
    cmp_ri(int64_t{8}, int64_t{7}),
    jcc("b", ".Lrt_det_avx2_done"),
    mov_rr(int64_t{10}, int64_t{9}),
    and_ri(int64_t{10}, int64_t{402657280}),
    cmp_ri(int64_t{10}, int64_t{402657280}),
    jcc("ne", ".Lrt_det_avx2_done"),
    xor_rr(int64_t{1}, int64_t{1}),
    xgetbv(),
    and_ri(int64_t{0}, int64_t{6}),
    cmp_ri(int64_t{0}, int64_t{6}),
    jcc("ne", ".Lrt_det_avx2_done"),
    mov_ri(int64_t{0}, int64_t{7}),
    xor_rr(int64_t{1}, int64_t{1}),
    cpuid(),
    test_ri(int64_t{3}, int64_t{32}),
    jcc("e", ".Lrt_det_avx2_done"),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_ripr("rt_has_avx2_fma", int64_t{0}),
    label(".Lrt_det_avx2_done"),
    pop(int64_t{3}),
    ret(),
    label("rt_x64_detect_avx512vl_dq"),
    push(int64_t{3}),
    mov_rrip(int64_t{0}, "rt_has_avx2_fma"),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lrt_det_a512_done"),
    mov_ri(int64_t{0}, int64_t{7}),
    xor_rr(int64_t{1}, int64_t{1}),
    cpuid(),
    shr_ri(int64_t{3}, int64_t{16}),
    and_ri(int64_t{3}, int64_t{32771}),
    cmp_ri(int64_t{3}, int64_t{32771}),
    jcc("ne", ".Lrt_det_a512_done"),
    xor_rr(int64_t{1}, int64_t{1}),
    xgetbv(),
    and_ri(int64_t{0}, int64_t{230}),
    cmp_ri(int64_t{0}, int64_t{230}),
    jcc("ne", ".Lrt_det_a512_done"),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_ripr("rt_has_avx512vl_dq", int64_t{0}),
    label(".Lrt_det_a512_done"),
    pop(int64_t{3}),
    ret()
  );
}

/// Compare two equal-length strings right-to-left so label suffixes (e.g. .L123) diverge immediately.
[[nodiscard]] int64_t xa_str_cmp_rev(std::string s1, std::string s2, int64_t idx) {
  if (idx < int64_t{0}) {
    return int64_t{0};
  } else {
    const auto c1 = al_at(s1, idx);
    const auto c2 = al_at(s2, idx);
    if (c1 < c2) {
      return int64_t{-1};
    } else if (c1 > c2) {
      return int64_t{1};
    } else {
      return xa_str_cmp_rev(s1, s2, al_fx_sub(idx, int64_t{1}));
    }
  }
}

/// Fast length-first, reverse-byte string comparator providing a total order for AVL symbol trees.
[[nodiscard]] int64_t xa_str_cmp(std::string s1, std::string s2) {
  if (al_equal(s1, s2)) {
    return int64_t{0};
  } else {
    const auto l1 = al_len(s1);
    const auto l2 = al_len(s2);
    if (l1 < l2) {
      return int64_t{-1};
    } else if (l1 > l2) {
      return int64_t{1};
    } else {
      return xa_str_cmp_rev(s1, s2, al_fx_sub(l1, int64_t{1}));
    }
  }
}

/// Return the greater of two numbers (used for AVL subtree height maintenance).
[[nodiscard]] AlVal xa_max2(auto x, auto y) {
  if (x > y) {
    return x;
  } else {
    return y;
  }
}

/// Insert or update a key-value entry in an immutable Stage-0 AVL map.
[[nodiscard]] AlVal xa_avl_put(auto k, auto v, auto tr) {
  return al_put(al_if(al_is_null(tr), [&]() { return AlMap{}; }, [&]() { return tr; }), k, v);
}

/// Look up a string key in an AVL tree, returning (t . val) if present or nil if absent.
[[nodiscard]] AlVal xa_avl_get(auto k, auto tr) {
  if (al_is_null(tr)) {
    return nullptr;
  } else {
    const auto v = al_get(tr, k);
    if (al_is_null(v)) {
      if (al_has(tr, k)) {
        return al_cons(true, nullptr);
      } else {
        return nullptr;
      }
    } else {
      return al_cons(true, v);
    }
  }
}

/// Look up a key in a hash-map symbol table, returning (t . val) to disambiguate stored nil from absent.
[[nodiscard]] AlVal xa_sb_get(auto s, auto sb) {
  if (al_is_null(sb)) {
    return nullptr;
  } else {
    const auto v = al_get(sb, s);
    if (al_is_null(v)) {
      if (al_has(sb, s)) {
        return al_cons(true, nullptr);
      } else {
        return nullptr;
      }
    } else {
      return al_cons(true, v);
    }
  }
}

/// Insert or update a key in a hash-map symbol table, lazily allocating the map when nil.
[[nodiscard]] AlVal xa_sb_put(auto s, auto v, auto sb) {
  return al_put(al_if(al_is_null(sb), [&]() { return AlMap{}; }, [&]() { return sb; }), s, v);
}

/// Non-consing lookup: returns the stored value directly (nil if absent).
/// ONLY use on maps whose stored values are never nil (else absent vs nil is ambiguous).
[[nodiscard]] AlVal xa_sb_get_val(auto s, auto sb) {
  if (al_is_null(sb)) {
    return nullptr;
  } else {
    return al_get(sb, s);
  }
}

/// Non-consing membership test.
[[nodiscard]] AlVal xa_sb_has_p(auto s, auto sb) {
  if (al_is_null(sb)) {
    return nullptr;
  } else {
    return al_has(sb, s);
  }
}

/// Record a label's address/entry in the assembler label map, lazily creating the map if nil.
[[nodiscard]] AlVal xa_lbl_put(auto lbl, auto v, auto ltbl) {
  return al_put(al_if(al_is_null(ltbl), [&]() { return AlMap{}; }, [&]() { return ltbl; }), lbl, v);
}

/// Map x86-64 GPR number 0..15 to its 64-bit Intel/GAS register name (rax..r15).
[[nodiscard]] std::string xa_reg_name(int64_t r) {
  const auto xar_case_k = r;
  switch (al_int(xar_case_k)) {
    case int64_t{0}:
    {
      return "rax";
    }
    case int64_t{1}:
    {
      return "rcx";
    }
    case int64_t{2}:
    {
      return "rdx";
    }
    case int64_t{3}:
    {
      return "rbx";
    }
    case int64_t{4}:
    {
      return "rsp";
    }
    case int64_t{5}:
    {
      return "rbp";
    }
    case int64_t{6}:
    {
      return "rsi";
    }
    case int64_t{7}:
    {
      return "rdi";
    }
    case int64_t{8}:
    {
      return "r8";
    }
    case int64_t{9}:
    {
      return "r9";
    }
    case int64_t{10}:
    {
      return "r10";
    }
    case int64_t{11}:
    {
      return "r11";
    }
    case int64_t{12}:
    {
      return "r12";
    }
    case int64_t{13}:
    {
      return "r13";
    }
    case int64_t{14}:
    {
      return "r14";
    }
    default: {
      return "r15";
    }
  }
}

/// Map x86-64 GPR number 0..15 to its low 8-bit register name (al..r15b).
[[nodiscard]] std::string xa_reg8_name(int64_t r) {
  const auto xar_case_k = r;
  switch (al_int(xar_case_k)) {
    case int64_t{0}:
    {
      return "al";
    }
    case int64_t{1}:
    {
      return "cl";
    }
    case int64_t{2}:
    {
      return "dl";
    }
    case int64_t{3}:
    {
      return "bl";
    }
    case int64_t{4}:
    {
      return "spl";
    }
    case int64_t{5}:
    {
      return "bpl";
    }
    case int64_t{6}:
    {
      return "sil";
    }
    case int64_t{7}:
    {
      return "dil";
    }
    case int64_t{8}:
    {
      return "r8b";
    }
    case int64_t{9}:
    {
      return "r9b";
    }
    case int64_t{10}:
    {
      return "r10b";
    }
    case int64_t{11}:
    {
      return "r11b";
    }
    case int64_t{12}:
    {
      return "r12b";
    }
    case int64_t{13}:
    {
      return "r13b";
    }
    case int64_t{14}:
    {
      return "r14b";
    }
    default: {
      return "r15b";
    }
  }
}

/// Map x86-64 GPR number 0..15 to its 32-bit register name (eax..r15d).
[[nodiscard]] std::string xa_reg32_name(int64_t r) {
  const auto xar_case_k = r;
  switch (al_int(xar_case_k)) {
    case int64_t{0}:
    {
      return "eax";
    }
    case int64_t{1}:
    {
      return "ecx";
    }
    case int64_t{2}:
    {
      return "edx";
    }
    case int64_t{3}:
    {
      return "ebx";
    }
    case int64_t{4}:
    {
      return "esp";
    }
    case int64_t{5}:
    {
      return "ebp";
    }
    case int64_t{6}:
    {
      return "esi";
    }
    case int64_t{7}:
    {
      return "edi";
    }
    case int64_t{8}:
    {
      return "r8d";
    }
    case int64_t{9}:
    {
      return "r9d";
    }
    case int64_t{10}:
    {
      return "r10d";
    }
    case int64_t{11}:
    {
      return "r11d";
    }
    case int64_t{12}:
    {
      return "r12d";
    }
    case int64_t{13}:
    {
      return "r13d";
    }
    case int64_t{14}:
    {
      return "r14d";
    }
    default: {
      return "r15d";
    }
  }
}

/// Map x86-64 GPR number 0..15 to its 16-bit register name (ax..r15w).
[[nodiscard]] std::string xa_reg16_name(int64_t r) {
  const auto xar_case_k = r;
  switch (al_int(xar_case_k)) {
    case int64_t{0}:
    {
      return "ax";
    }
    case int64_t{1}:
    {
      return "cx";
    }
    case int64_t{2}:
    {
      return "dx";
    }
    case int64_t{3}:
    {
      return "bx";
    }
    case int64_t{4}:
    {
      return "sp";
    }
    case int64_t{5}:
    {
      return "bp";
    }
    case int64_t{6}:
    {
      return "si";
    }
    case int64_t{7}:
    {
      return "di";
    }
    case int64_t{8}:
    {
      return "r8w";
    }
    case int64_t{9}:
    {
      return "r9w";
    }
    case int64_t{10}:
    {
      return "r10w";
    }
    case int64_t{11}:
    {
      return "r11w";
    }
    case int64_t{12}:
    {
      return "r12w";
    }
    case int64_t{13}:
    {
      return "r13w";
    }
    case int64_t{14}:
    {
      return "r14w";
    }
    default: {
      return "r15w";
    }
  }
}

/// Format an XMM vector register index as its Intel/GAS name (xmm0..xmm15).
[[nodiscard]] std::string xa_xmm_name(int64_t r) {
  return al_cat("xmm", al_str(r));
}

/// Format a YMM AVX register index as its Intel/GAS name (ymm0..ymm15).
[[nodiscard]] std::string xa_ymm_name(int64_t r) {
  return al_cat("ymm", al_str(r));
}

/// Map a canonical x86-64 condition-code mnemonic (o/no/b/ae/e/ne/be/a/s/ns/l/ge/le/g) to its 4-bit opcode nibble 0..15; fail closed on any other string.
[[nodiscard]] int64_t xa_cc_code(std::string cc) {
  if (al_len(cc) == int64_t{0}) {
    throw std::runtime_error(al_str("xa-cc-code: empty condition code"));
  } else {
    const auto xar_case_k = al_at_c<0>(cc);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{110}:
        {
          if (al_equal(cc, "ne")) {
            return int64_t{5};
          } else if (al_equal(cc, "no")) {
            return int64_t{1};
          } else if (al_equal(cc, "ns")) {
            return int64_t{9};
          } else {
            throw std::runtime_error(al_str(al_cat("xa-cc-code: unknown condition code: ", cc)));
          }
        }
        case int64_t{101}:
        {
          if (al_equal(cc, "e")) {
            return int64_t{4};
          } else {
            throw std::runtime_error(al_str(al_cat("xa-cc-code: unknown condition code: ", cc)));
          }
        }
        case int64_t{108}:
        {
          if (al_equal(cc, "l")) {
            return int64_t{12};
          } else if (al_equal(cc, "le")) {
            return int64_t{14};
          } else {
            throw std::runtime_error(al_str(al_cat("xa-cc-code: unknown condition code: ", cc)));
          }
        }
        case int64_t{103}:
        {
          if (al_equal(cc, "g")) {
            return int64_t{15};
          } else if (al_equal(cc, "ge")) {
            return int64_t{13};
          } else {
            throw std::runtime_error(al_str(al_cat("xa-cc-code: unknown condition code: ", cc)));
          }
        }
        case int64_t{97}:
        {
          if (al_equal(cc, "a")) {
            return int64_t{7};
          } else if (al_equal(cc, "ae")) {
            return int64_t{3};
          } else {
            throw std::runtime_error(al_str(al_cat("xa-cc-code: unknown condition code: ", cc)));
          }
        }
        case int64_t{98}:
        {
          if (al_equal(cc, "b")) {
            return int64_t{2};
          } else if (al_equal(cc, "be")) {
            return int64_t{6};
          } else {
            throw std::runtime_error(al_str(al_cat("xa-cc-code: unknown condition code: ", cc)));
          }
        }
        case int64_t{111}:
        {
          if (al_equal(cc, "o")) {
            return int64_t{0};
          } else {
            throw std::runtime_error(al_str(al_cat("xa-cc-code: unknown condition code: ", cc)));
          }
        }
        case int64_t{115}:
        {
          if (al_equal(cc, "s")) {
            return int64_t{8};
          } else {
            throw std::runtime_error(al_str(al_cat("xa-cc-code: unknown condition code: ", cc)));
          }
        }
        default: break;
      }
    }
    throw std::runtime_error(al_str(al_cat("xa-cc-code: unknown condition code: ", cc)));
  }
}

/// Format the low 8 bits of an integer as a two-character lowercase hex string via table slice.
[[nodiscard]] std::string xa_hex_byte(int64_t b) {
  const auto u = (b & int64_t{255});
  const auto off = al_shl(u, int64_t{1});
  return al_sub("000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f202122232425262728292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f404142434445464748494a4b4c4d4e4f505152535455565758595a5b5c5d5e5f606162636465666768696a6b6c6d6e6f707172737475767778797a7b7c7d7e7f808182838485868788898a8b8c8d8e8f909192939495969798999a9b9c9d9e9fa0a1a2a3a4a5a6a7a8a9aaabacadaeafb0b1b2b3b4b5b6b7b8b9babbbcbdbebfc0c1c2c3c4c5c6c7c8c9cacbcccdcecfd0d1d2d3d4d5d6d7d8d9dadbdcdddedfe0e1e2e3e4e5e6e7e8e9eaebecedeeeff0f1f2f3f4f5f6f7f8f9fafbfcfdfeff", off, al_fx_add(off, int64_t{2}));
}

/// Build a hex string of cnt zero bytes using 8-byte chunks for fast padding.
[[nodiscard]] std::string xa_hex_zeros_loop(int64_t cnt, XaIrStrList acc) {
  if (cnt <= int64_t{0}) {
    return xa_join_rev(acc);
  } else if (cnt >= int64_t{8}) {
    return xa_hex_zeros_loop(al_fx_sub(cnt, int64_t{8}), al_cons("0000000000000000", acc));
  } else {
    return xa_hex_zeros_loop(al_fx_sub(cnt, int64_t{1}), al_cons("00", acc));
  }
}

/// Tail-recursively hex-encode bytes of an ASCII/raw string slice into a chunk accumulator.
[[nodiscard]] std::string xa_hex_str_loop(std::string s, int64_t idx, int64_t lim, XaIrStrList acc) {
  if (idx >= lim) {
    return xa_join_rev(acc);
  } else {
    const auto cc = al_at(s, idx);
    return xa_hex_str_loop(s, al_fx_add(idx, int64_t{1}), lim, al_cons(xa_hex_byte(cc), acc));
  }
}

/// Encode a raw byte string into lowercase hex for ELF hex output.
[[nodiscard]] std::string xa_hex_ascii(std::string s) {
  return xa_hex_str_loop(s, int64_t{0}, al_len(s), {});
}

/// Pack 1 machine-code byte into a tagged fixnum chunk (byte count 1 in bits 56..63).
[[nodiscard]] int64_t xa_pk1(int64_t b0) {
  return (int64_t{72057594037927936LL} | (b0 & int64_t{255}));
}

/// Pack 2 machine-code bytes little-endian into a single fixnum chunk (length 2 in high byte).
[[nodiscard]] int64_t xa_pk2(int64_t b0, int64_t b1) {
  return (int64_t{144115188075855872LL} | ((b0 & int64_t{255}) | al_shl((b1 & int64_t{255}), int64_t{8})));
}

/// Pack 3 machine-code bytes little-endian into a single fixnum chunk (length 3 in high byte).
[[nodiscard]] int64_t xa_pk3(int64_t b0, int64_t b1, int64_t b2) {
  return (int64_t{216172782113783808LL} | ((b0 & int64_t{255}) | (al_shl((b1 & int64_t{255}), int64_t{8}) | al_shl((b2 & int64_t{255}), int64_t{16}))));
}

/// Pack 4 machine-code bytes little-endian into a single fixnum chunk (length 4 in high byte).
[[nodiscard]] int64_t xa_pk4(int64_t b0, int64_t b1, int64_t b2, int64_t b3) {
  return (int64_t{288230376151711744LL} | ((b0 & int64_t{255}) | (al_shl((b1 & int64_t{255}), int64_t{8}) | (al_shl((b2 & int64_t{255}), int64_t{16}) | al_shl((b3 & int64_t{255}), int64_t{24})))));
}

/// Pack 5 machine-code bytes little-endian into a single fixnum chunk (length 5 in high byte).
[[nodiscard]] int64_t xa_pk5(int64_t b0, int64_t b1, int64_t b2, int64_t b3, int64_t b4) {
  return (int64_t{360287970189639680LL} | ((b0 & int64_t{255}) | (al_shl((b1 & int64_t{255}), int64_t{8}) | (al_shl((b2 & int64_t{255}), int64_t{16}) | (al_shl((b3 & int64_t{255}), int64_t{24}) | al_shl((b4 & int64_t{255}), int64_t{32}))))));
}

/// Pack 6 machine-code bytes little-endian into a single fixnum chunk (length 6 in high byte).
[[nodiscard]] int64_t xa_pk6(int64_t b0, int64_t b1, int64_t b2, int64_t b3, int64_t b4, int64_t b5) {
  return (int64_t{432345564227567616LL} | ((b0 & int64_t{255}) | (al_shl((b1 & int64_t{255}), int64_t{8}) | (al_shl((b2 & int64_t{255}), int64_t{16}) | (al_shl((b3 & int64_t{255}), int64_t{24}) | (al_shl((b4 & int64_t{255}), int64_t{32}) | al_shl((b5 & int64_t{255}), int64_t{40})))))));
}

/// Pack a little-endian 32-bit word into a 4-byte fixnum chunk (length 4 in bits 56..63).
[[nodiscard]] int64_t xa_pk_u32(int64_t n) {
  return (int64_t{288230376151711744LL} | (n & int64_t{4294967295LL}));
}

/// Pack 1 prefix/opcode byte followed by a little-endian 32-bit word into a 5-byte fixnum chunk.
[[nodiscard]] int64_t xa_pk1_u32(int64_t b0, int64_t n) {
  return (int64_t{360287970189639680LL} | ((b0 & int64_t{255}) | al_shl((n & int64_t{4294967295LL}), int64_t{8})));
}

/// Pack 2 prefix/opcode bytes followed by a little-endian 32-bit word into a 6-byte fixnum chunk.
[[nodiscard]] int64_t xa_pk2_u32(int64_t b0, int64_t b1, int64_t n) {
  return (int64_t{432345564227567616LL} | ((b0 & int64_t{255}) | (al_shl((b1 & int64_t{255}), int64_t{8}) | al_shl((n & int64_t{4294967295LL}), int64_t{16}))));
}

/// Pack 3 prefix/opcode/ModRM bytes followed by a little-endian 32-bit word into a 7-byte fixnum chunk.
[[nodiscard]] int64_t xa_pk3_u32(int64_t b0, int64_t b1, int64_t b2, int64_t n) {
  return (int64_t{504403158265495552LL} | ((b0 & int64_t{255}) | (al_shl((b1 & int64_t{255}), int64_t{8}) | (al_shl((b2 & int64_t{255}), int64_t{16}) | al_shl((n & int64_t{4294967295LL}), int64_t{24})))));
}

/// Emit a 64-bit little-endian integer as two 4-byte packed chunks onto the raw byte stream.
[[nodiscard]] AlVal xa_push_u64_raw(auto n, auto acc) {
  if ((n >= int64_t{0}) && (n <= int64_t{1152921504606846975LL})) {
    const auto lo = (n & int64_t{4294967295LL});
    const auto hi = al_shr(n, int64_t{32});
    return al_cons(xa_pk_u32(hi), al_cons(xa_pk_u32(lo), acc));
  } else {
    const auto lo = al_mod(n, int64_t{4294967296LL});
    const auto diff = (n - lo);
    const auto q = al_div(diff, int64_t{4294967296LL});
    const auto hi = al_mod(q, int64_t{4294967296LL});
    const auto a1 = al_cons(xa_pk_u32(lo), acc);
    return al_cons(xa_pk_u32(hi), a1);
  }
}

/// Emit cnt bytes of NOP alignment padding as few instructions using Intel/AMD/GAS canonical 1..10-byte forms
/// (66 90 for 2B, 0F 1F /0 for 3..10B) pre-packed into fixnum chunks so fall-through paths decode fast.
[[nodiscard]] AlVal xa_push_nops_raw(auto cnt, auto acc) {
  if (cnt <= int64_t{0}) {
    return acc;
  } else if (cnt >= int64_t{10}) {
    return xa_push_nops_raw(
      al_fx_sub(cnt, int64_t{10}),
      al_cons(int64_t{288230376151711744LL}, al_cons(int64_t{432346131684339302LL}, acc))
    );
  } else {
    const auto xar_case_k = cnt;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{9}:
        {
          return al_cons(int64_t{288230376151711744LL}, al_cons(int64_t{360287972406267750LL}, acc));
        }
        case int64_t{8}:
        {
          return al_cons(int64_t{288230376151711744LL}, al_cons(int64_t{288230376160370447LL}, acc));
        }
        case int64_t{7}:
        {
          return al_cons(int64_t{504403158273892111LL}, acc);
        }
        case int64_t{6}:
        {
          return al_cons(int64_t{432345565370453862LL}, acc);
        }
        case int64_t{5}:
        {
          return al_cons(int64_t{360287970194104079LL}, acc);
        }
        case int64_t{4}:
        {
          return al_cons(int64_t{288230376155913999LL}, acc);
        }
        case int64_t{3}:
        {
          return al_cons(int64_t{216172782113791759LL}, acc);
        }
        case int64_t{2}:
        {
          return al_cons(int64_t{144115188075892838LL}, acc);
        }
        default: break;
      }
    }
    return al_cons(int64_t{72057594037928080LL}, acc);
  }
}

/// Test whether an integer fits in unsigned 32-bit range [0, 2^32 - 1] (enables shorter mov r32, imm32).
[[nodiscard]] AlVal xa_u32_fits(auto n) {
  return ((n >= int64_t{0}) && (n <= int64_t{4294967295LL}));
}

/// Test whether an integer fits in signed 32-bit range [-2^31, 2^31 - 1].
[[nodiscard]] AlVal xa_i32_fits(auto n) {
  return ((n >= int64_t{-2147483648}) && (n <= int64_t{2147483647}));
}

/// Assert that a displacement, immediate, or branch offset fits in signed 32-bit range.
[[nodiscard]] AlVal xa_chk_i32(auto n, auto ctx) {
  if (al_truthy(xa_i32_fits(n))) {
    return n;
  } else {
    throw std::runtime_error(al_str(al_cat("32-bit immediate/disp/rel out of range: ", ctx)));
  }
}

/// Test whether a displacement, immediate, or short-branch offset fits in signed 8-bit [-128, 127].
[[nodiscard]] bool xa_i8_fits(int64_t n) {
  return ((n >= int64_t{-128}) && (n <= int64_t{127}));
}

/// Return 1 if register index is extended (r8..r15 / xmm8..xmm15), else 0 for REX/VEX encoding.
[[nodiscard]] int64_t xa_reg_hi(int64_t r) {
  if (r >= int64_t{8}) {
    return int64_t{1};
  } else {
    return int64_t{0};
  }
}

/// Extract the low 3-bit hardware register encoding field (0..7).
[[nodiscard]] int64_t xa_reg_lo(int64_t r) {
  return (r & int64_t{7});
}

/// Compose an x86-64 REX prefix byte (0x40 | W<<3 | R<<2 | X<<1 | B).
[[nodiscard]] int64_t xa_rex(int64_t w, int64_t r, int64_t x, int64_t b) {
  return (int64_t{64} | (al_shl(w, int64_t{3}) | (al_shl(r, int64_t{2}) | (al_shl(x, int64_t{1}) | b))));
}

/// Encodes a 64-bit x86-64 REX.W (`0x48`) prefix byte with `R` and `B` high-register bits and `X=0`.
[[nodiscard]] int64_t xa_rex_w1(int64_t rhi, int64_t bhi) {
  return (int64_t{72} | (al_shl(rhi, int64_t{2}) | bhi));
}

/// Encodes a 64-bit REX.W (`0x48`) prefix byte with only the `B` register-extension bit set.
[[nodiscard]] int64_t xa_rex_b(int64_t bhi) {
  return (int64_t{72} | bhi);
}

/// Compose an x86-64 ModR/M byte (mod<<6 | reg<<3 | rm).
[[nodiscard]] int64_t xa_modrm(int64_t m, int64_t reg, int64_t rm) {
  return (al_shl(m, int64_t{6}) | (al_shl(reg, int64_t{3}) | rm));
}

/// O1 streaming peephole emitter: folds push/pop, jmp-to-next-label, redundant movs, and dead imm loads.
/// It has no lookahead, so only flag-preserving shifts by 0 are dropped here (never `add/sub/or/xor r, 0`).
[[nodiscard]] AlVal xa_peep_emit(auto ins, auto acc) {
  const auto op2 = al_head(ins);
  if (al_is_null(acc)) {
    const auto xar_case_k = op2;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{1}:
        case int64_t{94}:
        {
          if (al_head(al_tail(ins)) == al_head(al_tail(al_tail(ins)))) {
            return acc;
          } else {
            return al_cons(ins, acc);
          }
        }
        case int64_t{34}:
        case int64_t{35}:
        case int64_t{36}:
        {
          if (al_equal(al_head(al_tail(al_tail(ins))), int64_t{0})) {
            return acc;
          } else {
            return al_cons(ins, acc);
          }
        }
        default: break;
      }
    }
    return al_cons(ins, acc);
  } else {
    const auto prev = al_head(acc);
    const auto op1 = al_head(prev);
    const auto xar_case_k = op2;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          if (((op1 == int64_t{7}) || (op1 == int64_t{8})) &&
            al_equal(al_head(al_tail(prev)), al_head(al_tail(ins)))) {
            return al_cons(ins, al_tail(acc));
          } else {
            return al_cons(ins, acc);
          }
        }
        case int64_t{1}:
        {
          if (al_head(al_tail(ins)) == al_head(al_tail(al_tail(ins)))) {
            return acc;
          } else if (op1 == int64_t{1}) {
            return xa_peep_fold_movmov(prev, ins, acc);
          } else if ((op1 == int64_t{4}) && (al_head(al_tail(prev)) == al_head(al_tail(ins)))) {
            return xa_peep_emit(ins, al_tail(acc));
          } else {
            return al_cons(ins, acc);
          }
        }
        case int64_t{2}:
        {
          if ((op1 == int64_t{3}) &&
            (al_head(al_tail(prev)) == int64_t{5}) &&
            (al_head(al_tail(al_tail(ins))) == int64_t{5}) &&
            (al_head(al_tail(al_tail(prev))) == al_head(al_tail(al_tail(al_tail(ins)))))) {
            return xa_peep_fold_pp(al_head(al_tail(al_tail(al_tail(prev)))), al_head(al_tail(ins)), acc);
          } else if ((op1 == int64_t{2}) &&
            (al_head(al_tail(prev)) == al_head(al_tail(ins))) &&
            (al_head(al_tail(al_tail(prev))) == al_head(al_tail(al_tail(ins)))) &&
            (al_head(al_tail(al_tail(al_tail(prev)))) == al_head(al_tail(al_tail(al_tail(ins))))) &&
            (!(al_head(al_tail(prev)) == al_head(al_tail(al_tail(prev)))))) {
            return acc;
          } else {
            if (al_head(al_tail(al_tail(ins))) == int64_t{5}) {
              const auto fw = xa_peep_fwd_storeload2(ins, acc);
              if (al_is_null(fw)) {
                return al_cons(ins, acc);
              } else {
                return fw;
              }
            } else {
              return al_cons(ins, acc);
            }
          }
        }
        case int64_t{4}:
        {
          if (((op1 == int64_t{4}) || (op1 == int64_t{1})) &&
            (al_head(al_tail(prev)) == al_head(al_tail(ins)))) {
            return xa_peep_emit(ins, al_tail(acc));
          } else {
            return al_cons(ins, acc);
          }
        }
        case int64_t{34}:
        case int64_t{35}:
        case int64_t{36}:
        {
          if (al_equal(al_head(al_tail(al_tail(ins))), int64_t{0})) {
            return acc;
          } else {
            return al_cons(ins, acc);
          }
        }
        case int64_t{19}:
        {
          if (op1 == int64_t{18}) {
            return xa_peep_fold_pp(al_head(al_tail(prev)), al_head(al_tail(ins)), al_tail(acc));
          } else {
            return al_cons(ins, acc);
          }
        }
        case int64_t{79}:
        {
          if ((op1 == int64_t{79}) &&
            (al_head(al_tail(prev)) == al_head(al_tail(ins))) &&
            (al_head(al_tail(al_tail(prev))) == al_head(al_tail(al_tail(ins))))) {
            return acc;
          } else {
            return al_cons(ins, acc);
          }
        }
        case int64_t{80}:
        {
          if (((op1 == int64_t{79}) &&
              (al_head(al_tail(prev)) == al_head(al_tail(al_tail(ins)))) &&
              (al_head(al_tail(al_tail(prev))) == al_head(al_tail(ins)))) ||
            ((op1 == int64_t{80}) &&
              (al_head(al_tail(prev)) == al_head(al_tail(ins))) &&
              (al_head(al_tail(al_tail(prev))) == al_head(al_tail(al_tail(ins)))))) {
            return acc;
          } else {
            return al_cons(ins, acc);
          }
        }
        case int64_t{94}:
        {
          if (al_head(al_tail(ins)) == al_head(al_tail(al_tail(ins)))) {
            return acc;
          } else if ((op1 == int64_t{94}) &&
            (((al_head(al_tail(prev)) == al_head(al_tail(al_tail(ins)))) &&
                (al_head(al_tail(al_tail(prev))) == al_head(al_tail(ins)))) ||
              ((al_head(al_tail(prev)) == al_head(al_tail(ins))) &&
                (al_head(al_tail(al_tail(prev))) == al_head(al_tail(al_tail(ins))))))) {
            return acc;
          } else {
            return al_cons(ins, acc);
          }
        }
        default: break;
      }
    }
    return al_cons(ins, acc);
  }
}

/// O1 peephole rule canceling back-to-back inverse or overwritten mov-rr pairs.
[[nodiscard]] AlVal xa_peep_fold_movmov(auto prev, auto ins, auto acc) {
  const auto p1 = al_head(al_tail(prev));
  const auto p2 = al_head(al_tail(al_tail(prev)));
  const auto i1 = al_head(al_tail(ins));
  const auto i2 = al_head(al_tail(al_tail(ins)));
  if ((p1 == i2) && (p2 == i1)) {
    return acc;
  } else if (p1 == i1) {
    if (p2 == i2) {
      return acc;
    } else if (!(i2 == i1)) {
      return xa_peep_emit(ins, al_tail(acc));
    } else {
      return al_cons(ins, acc);
    }
  } else {
    return al_cons(ins, acc);
  }
}

/// Fold push src; pop dst into nothing (same reg) or mov-rr dst, src during O1 peephole.
[[nodiscard]] AlVal xa_peep_fold_pp(auto src, auto dst, auto acc) {
  if (src == dst) {
    return acc;
  } else {
    return xa_peep_emit(al_list(int64_t{1}, dst, src), acc);
  }
}

/// Detect flag-preserving no-op IR instructions (self-moves, shifts by 0) to drop anywhere. `add/sub/or/xor r, 0`
/// are NOT listed: they rewrite ZF/SF/PF/CF/OF, so they may only be elided when the next real instruction kills EFLAGS.
[[nodiscard]] AlVal xa_peep_nop_p(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      case int64_t{94}:
      {
        return (al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins));
      }
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      {
        return al_equal(al_nth(int64_t{2}, ins), int64_t{0});
      }
      default: break;
    }
  }
  return nullptr;
}

/// Tail-recursively drive the O1 peephole pass over an IR stream; returns `'xa-need-norm` if symbolic opcodes appear.
[[nodiscard]] AlVal xa_peep_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto i1 = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto op = al_head(i1);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        case int64_t{1}:
        case int64_t{2}:
        case int64_t{4}:
        case int64_t{19}:
        case int64_t{79}:
        case int64_t{80}:
        case int64_t{94}:
        {
          return xa_peep_loop(r1, xa_peep_emit(i1, acc));
        }
        case int64_t{34}:
        case int64_t{35}:
        case int64_t{36}:
        {
          if (al_equal(al_nth(int64_t{2}, i1), int64_t{0})) {
            return xa_peep_loop(r1, acc);
          } else {
            return xa_peep_loop(r1, al_cons(i1, acc));
          }
        }
        case int64_t{11}:
        case int64_t{12}:
        case int64_t{32}:
        case int64_t{33}:
        {
          if (al_equal(al_nth(int64_t{2}, i1), int64_t{0}) &&
            al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(r1)))) {
            return xa_peep_loop(r1, acc);
          } else {
            return xa_peep_loop(r1, al_cons(i1, acc));
          }
        }
        default: break;
      }
    }
    if (al_is_int(op)) {
      return xa_peep_loop(r1, al_cons(i1, acc));
    } else {
      return al_sym("xa-need-norm");
    }
  }
}

/// Run the O1 peephole optimizer over an instruction list, normalizing symbolic opcodes lazily on demand (`-g`
/// statement labels are kept out of its way by `xa-dws-peep`).
[[nodiscard]] AlVal xa_peephole(auto insts) {
  if (al_truthy(xa_dws_ir_marked_p(insts))) {
    return xa_dws_peep(insts, nullptr);
  } else {
    const auto res = xa_peep_loop(insts, nullptr);
    if (al_eq(res, al_sym("xa-need-norm"))) {
      return xa_peep_loop(xa_norm_insts_loop(insts, nullptr), nullptr);
    } else {
      return res;
    }
  }
}

/// Test whether an instruction is a direct jmp or jcc targeting a specific label.
[[nodiscard]] AlVal xa_o2_branch_to_p(auto ins, auto lbl) {
  const auto op = al_head(ins);
  if ((op == int64_t{7}) || (op == int64_t{8})) {
    return al_equal(al_nth(int64_t{1}, ins), lbl);
  } else if ((op == int64_t{5}) || (op == int64_t{6})) {
    return al_equal(al_nth(int64_t{2}, ins), lbl);
  } else {
    return nullptr;
  }
}

/// Test whether an instruction unconditionally overwrites a register without reading it first.
[[nodiscard]] AlVal xa_o2_overwrites_reg_p(auto ins, auto reg) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{4}:
      case int64_t{16}:
      {
        return (al_nth(int64_t{1}, ins) == reg);
      }
      case int64_t{1}:
      case int64_t{2}:
      case int64_t{14}:
      {
        return ((al_nth(int64_t{1}, ins) == reg) && (!(al_nth(int64_t{2}, ins) == reg)));
      }
      default: break;
    }
  }
  return nullptr;
}

/// Advance past consecutive numeric label definitions to inspect the first real instruction at that address.
[[nodiscard]] AlVal xa_o2_skip_labels(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(xs)), int64_t{0})) {
    return xa_o2_skip_labels(al_tail(xs));
  } else {
    return xs;
  }
}

/// Promote a small jump-threading alist to a hash map when more than 8 labels are recorded.
[[nodiscard]] AlVal xa_o2_fwd_alist_to_map(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto e = al_head(xs);
    return xa_o2_fwd_alist_to_map(al_tail(xs), al_put(m, al_head(e), al_tail(e)));
  }
}

/// Insert a label -> forward-target entry into the O2 jump-threading table (alist for <=8 entries, hash map above).
[[nodiscard]] AlVal xa_o2_fwd_put(auto lbl, auto val, auto tbl, auto cnt) {
  if (cnt < int64_t{8}) {
    return al_cons(al_cons(lbl, val), tbl);
  } else if (cnt == int64_t{8}) {
    return al_put(xa_o2_fwd_alist_to_map(al_reverse(tbl), AlMap{}), lbl, val);
  } else {
    return al_put(tbl, lbl, val);
  }
}

/// Build the O2 jump-threading table mapping labels that land directly on jmp or ret to their targets;
/// returns `'xa-need-norm` if any symbolic (non-numeric) opcode is encountered.
[[nodiscard]] AlVal xa_o2_build_fwd_loop(auto xs, auto tbl, auto cnt) {
  if (al_is_null(xs)) {
    return tbl;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_eq(op, int64_t{0})) {
      const auto nxt = xa_o2_skip_labels(al_tail(xs));
      if (al_is_null(nxt)) {
        return xa_o2_build_fwd_loop(al_tail(xs), tbl, cnt);
      } else {
        const auto lbl = al_nth(int64_t{1}, ins);
        const auto ni = al_head(nxt);
        const auto nop = al_head(ni);
        if (!al_is_int(nop)) {
          return al_sym("xa-need-norm");
        } else if ((nop == int64_t{7}) || (nop == int64_t{8})) {
          const auto dst = al_nth(int64_t{1}, ni);
          if (!(al_equal(lbl, dst))) {
            return xa_o2_build_fwd_loop(
              al_tail(xs),
              xa_o2_fwd_put(lbl, al_cons(int64_t{1}, dst), tbl, cnt),
              al_fx_add(cnt, int64_t{1})
            );
          } else {
            return xa_o2_build_fwd_loop(al_tail(xs), tbl, cnt);
          }
        } else if (nop == int64_t{21}) {
          return xa_o2_build_fwd_loop(
            al_tail(xs),
            xa_o2_fwd_put(lbl, al_cons(int64_t{2}, true), tbl, cnt),
            al_fx_add(cnt, int64_t{1})
          );
        } else {
          return xa_o2_build_fwd_loop(al_tail(xs), tbl, cnt);
        }
      }
    } else if (al_is_int(op)) {
      return xa_o2_build_fwd_loop(al_tail(xs), tbl, cnt);
    } else {
      return al_sym("xa-need-norm");
    }
  }
}

/// Chase up to hops entries in the O2 jump-threading table, collapsing jump chains and jmp-to-ret.
[[nodiscard]] AlVal xa_o2_resolve_lbl(auto lbl, auto ftbl, auto hops, auto isjmp) {
  if (hops <= int64_t{0}) {
    return al_cons(int64_t{1}, lbl);
  } else {
    const auto ent = xa_lbl_get_val(lbl, ftbl);
    if (al_is_null(ent)) {
      return al_cons(int64_t{1}, lbl);
    } else if (al_head(ent) == int64_t{2}) {
      if (al_truthy(isjmp)) {
        return al_cons(int64_t{2}, true);
      } else {
        return al_cons(int64_t{1}, lbl);
      }
    } else {
      const auto dst = al_tail(ent);
      if (al_equal(dst, lbl)) {
        return al_cons(int64_t{1}, lbl);
      } else {
        return xa_o2_resolve_lbl(dst, ftbl, al_fx_sub(hops, int64_t{1}), isjmp);
      }
    }
  }
}

/// Rewrite jmp/jcc targets through the O2 jump-threading table (converting jmp-to-ret into ret).
[[nodiscard]] AlVal xa_o2_thread_inst(auto ins, auto ftbl) {
  if (al_is_null(ftbl)) {
    return ins;
  } else {
    const auto op = al_head(ins);
    if ((op == int64_t{7}) || (op == int64_t{8})) {
      const auto lbl = al_nth(int64_t{1}, ins);
      const auto res = xa_o2_resolve_lbl(lbl, ftbl, int64_t{4}, true);
      if (al_head(res) == int64_t{2}) {
        return al_list(int64_t{21});
      } else if (!(al_equal(al_tail(res), lbl))) {
        return al_list(int64_t{7}, al_tail(res));
      } else {
        return ins;
      }
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      const auto lbl = al_nth(int64_t{2}, ins);
      const auto res = xa_o2_resolve_lbl(lbl, ftbl, int64_t{4}, nullptr);
      if (!(al_equal(al_tail(res), lbl))) {
        return al_list(int64_t{5}, al_nth(int64_t{1}, ins), al_tail(res));
      } else {
        return ins;
      }
    } else {
      return ins;
    }
  }
}

/// Register-only instruction (no store, call, branch, label or implicit register) that a stack-slot reload may be
/// forwarded across: returns its destination register, -1 if it writes only flags, or nil if it is not such an op.
[[nodiscard]] AlVal xa_peep_fwd_dst(auto x) {
  const auto xar_case_k = al_head(x);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      case int64_t{2}:
      case int64_t{4}:
      case int64_t{14}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{37}:
      case int64_t{77}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{38}:
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{187}:
      case int64_t{163}:
      case int64_t{245}:
      case int64_t{246}:
      case int64_t{247}:
      case int64_t{261}:
      case int64_t{266}:
      {
        return al_nth(int64_t{1}, x);
      }
      case int64_t{10}:
      case int64_t{13}:
      case int64_t{22}:
      case int64_t{28}:
      case int64_t{263}:
      {
        return int64_t{-1};
      }
      default: break;
    }
  }
  return nullptr;
}

/// Walk back over at most `k` already-emitted instructions looking for a store `mov [rbp+off], S` or prior load
/// `mov R, [rbp+off]` that a reload of [rbp+off] can be forwarded from; `wmask` accumulates registers written on the
/// way. Only register-only ops, conditional branches (fall-through path), and 8-byte stores (`mov-mr`/`mov-mi64`) to
/// OTHER, non-overlapping rbp slots may intervene; anything writing rbp is a blocker. Returns source reg, or nil.
[[nodiscard]] AlVal xa_peep_fwd_find(auto xs, auto off, auto k, auto wmask) {
  if (al_is_null(xs) || (k <= int64_t{0})) {
    return nullptr;
  } else {
    const auto x = al_head(xs);
    const auto op = al_head(x);
    if (op == int64_t{3}) {
      if (!(al_nth(int64_t{1}, x) == int64_t{5})) {
        return nullptr;
      } else if (al_nth(int64_t{2}, x) == off) {
        const auto sr = al_nth(int64_t{3}, x);
        if ((sr == int64_t{5}) ||
          (sr == int64_t{4}) ||
          (!((wmask & al_shl(int64_t{1}, sr)) == int64_t{0}))) {
          return nullptr;
        } else {
          return sr;
        }
      } else if ((al_fx_sub(al_nth(int64_t{2}, x), off) >= int64_t{8}) ||
        (al_fx_sub(off, al_nth(int64_t{2}, x)) >= int64_t{8})) {
        return xa_peep_fwd_find(al_tail(xs), off, al_fx_sub(k, int64_t{1}), wmask);
      } else {
        return nullptr;
      }
    } else if (op == int64_t{142}) {
      if ((al_nth(int64_t{1}, x) == int64_t{5}) &&
        ((al_fx_sub(al_nth(int64_t{2}, x), off) >= int64_t{8}) ||
          (al_fx_sub(off, al_nth(int64_t{2}, x)) >= int64_t{8}))) {
        return xa_peep_fwd_find(al_tail(xs), off, al_fx_sub(k, int64_t{1}), wmask);
      } else {
        return nullptr;
      }
    } else if (op == int64_t{2}) {
      const auto xd = al_nth(int64_t{1}, x);
      if (xd == int64_t{5}) {
        return nullptr;
      } else if ((al_nth(int64_t{2}, x) == int64_t{5}) &&
        (al_nth(int64_t{3}, x) == off) &&
        (!(xd == int64_t{4})) &&
        ((wmask & al_shl(int64_t{1}, xd)) == int64_t{0})) {
        return xd;
      } else {
        return xa_peep_fwd_find(
          al_tail(xs),
          off,
          al_fx_sub(k, int64_t{1}),
          (wmask | al_shl(int64_t{1}, xd))
        );
      }
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      return xa_peep_fwd_find(al_tail(xs), off, al_fx_sub(k, int64_t{1}), wmask);
    } else {
      const auto xd = xa_peep_fwd_dst(x);
      if (al_is_null(xd)) {
        return nullptr;
      } else if (xd == int64_t{-1}) {
        return xa_peep_fwd_find(al_tail(xs), off, al_fx_sub(k, int64_t{1}), wmask);
      } else if (xd == int64_t{5}) {
        return nullptr;
      } else {
        return xa_peep_fwd_find(
          al_tail(xs),
          off,
          al_fx_sub(k, int64_t{1}),
          (wmask | al_shl(int64_t{1}, xd))
        );
      }
    }
  }
}

/// Store/load-to-load forwarding: `mov [rbp+off], S` or `mov S, [rbp+off]` followed by `mov D, [rbp+off]` becomes
/// `mov D, S` (or drops the reload when D = S) when intervening instructions leave S and the slot intact (no GC).
/// Returns the new accumulator, or nil when the pattern does not apply.
[[nodiscard]] AlVal xa_peep_fwd_storeload2(auto ins, auto acc) {
  if (al_is_null(acc) || (!(al_head(al_tail(al_tail(ins))) == int64_t{5}))) {
    return nullptr;
  } else {
    const auto sr = xa_peep_fwd_find(acc, al_head(al_tail(al_tail(al_tail(ins)))), int64_t{8}, int64_t{0});
    if (al_is_null(sr)) {
      return nullptr;
    } else if (sr == al_head(al_tail(ins))) {
      return acc;
    } else {
      return al_cons(al_list(int64_t{1}, al_head(al_tail(ins)), sr), acc);
    }
  }
}

/// O2 peephole rule folding dead lea overwrites and combining lea + mov-rm/lea displacements within i32.
[[nodiscard]] AlVal xa_peep_o2_fold_lea(auto prev, auto ins, auto op2, auto acc, auto rem) {
  if (al_nth(int64_t{1}, prev) == al_nth(int64_t{1}, ins)) {
    if (op2 == int64_t{4}) {
      return xa_peep_o2_emit(ins, al_tail(acc), rem);
    } else if ((op2 == int64_t{1}) && (!(al_nth(int64_t{2}, ins) == al_nth(int64_t{1}, ins)))) {
      return xa_peep_o2_emit(ins, al_tail(acc), rem);
    } else if (((op2 == int64_t{2}) || (op2 == int64_t{14})) &&
      (al_nth(int64_t{1}, prev) == al_nth(int64_t{2}, ins))) {
      const auto sum = (al_nth(int64_t{3}, prev) + al_nth(int64_t{3}, ins));
      if (al_truthy(xa_i32_fits(sum))) {
        return xa_peep_o2_emit(
          al_list(op2, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, prev), sum),
          al_tail(acc),
          rem
        );
      } else {
        return al_cons(ins, acc);
      }
    } else {
      return al_cons(ins, acc);
    }
  } else {
    return al_cons(ins, acc);
  }
}

/// Test whether an instruction writes a register or imposes a barrier to cross-instruction peephole copy tracking.
[[nodiscard]] AlVal xa_peep_op_modifies_reg_p(auto ins, auto reg) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{3}:
      case int64_t{10}:
      case int64_t{13}:
      case int64_t{17}:
      case int64_t{22}:
      case int64_t{28}:
      case int64_t{263}:
      case int64_t{39}:
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{190}:
      case int64_t{248}:
      case int64_t{71}:
      case int64_t{75}:
      case int64_t{136}:
      case int64_t{142}:
      case int64_t{144}:
      case int64_t{150}:
      case int64_t{79}:
      case int64_t{81}:
      case int64_t{82}:
      case int64_t{83}:
      case int64_t{85}:
      case int64_t{86}:
      case int64_t{87}:
      case int64_t{88}:
      case int64_t{89}:
      case int64_t{90}:
      case int64_t{91}:
      case int64_t{92}:
      case int64_t{94}:
      case int64_t{95}:
      case int64_t{96}:
      case int64_t{97}:
      case int64_t{98}:
      case int64_t{99}:
      case int64_t{100}:
      case int64_t{101}:
      case int64_t{102}:
      case int64_t{105}:
      case int64_t{106}:
      case int64_t{107}:
      case int64_t{108}:
      case int64_t{109}:
      case int64_t{110}:
      case int64_t{111}:
      case int64_t{112}:
      case int64_t{113}:
      case int64_t{114}:
      case int64_t{115}:
      case int64_t{116}:
      case int64_t{117}:
      case int64_t{118}:
      case int64_t{119}:
      case int64_t{121}:
      case int64_t{122}:
      case int64_t{123}:
      case int64_t{124}:
      case int64_t{125}:
      case int64_t{126}:
      case int64_t{127}:
      case int64_t{128}:
      case int64_t{129}:
      case int64_t{130}:
      case int64_t{131}:
      case int64_t{133}:
      case int64_t{134}:
      case int64_t{161}:
      case int64_t{162}:
      case int64_t{164}:
      case int64_t{165}:
      case int64_t{166}:
      case int64_t{167}:
      case int64_t{168}:
      case int64_t{169}:
      case int64_t{170}:
      case int64_t{171}:
      case int64_t{172}:
      case int64_t{173}:
      case int64_t{174}:
      case int64_t{175}:
      case int64_t{176}:
      case int64_t{178}:
      case int64_t{179}:
      case int64_t{180}:
      case int64_t{181}:
      case int64_t{184}:
      case int64_t{185}:
      case int64_t{192}:
      case int64_t{193}:
      case int64_t{194}:
      case int64_t{195}:
      case int64_t{196}:
      case int64_t{197}:
      case int64_t{198}:
      case int64_t{199}:
      case int64_t{200}:
      case int64_t{201}:
      case int64_t{202}:
      case int64_t{203}:
      case int64_t{204}:
      case int64_t{205}:
      case int64_t{206}:
      case int64_t{208}:
      case int64_t{209}:
      case int64_t{210}:
      case int64_t{211}:
      case int64_t{212}:
      case int64_t{213}:
      case int64_t{214}:
      case int64_t{215}:
      case int64_t{216}:
      case int64_t{217}:
      case int64_t{218}:
      case int64_t{219}:
      case int64_t{220}:
      case int64_t{221}:
      case int64_t{222}:
      case int64_t{223}:
      case int64_t{224}:
      case int64_t{225}:
      case int64_t{226}:
      case int64_t{249}:
      case int64_t{250}:
      case int64_t{251}:
      case int64_t{252}:
      case int64_t{253}:
      case int64_t{254}:
      case int64_t{255}:
      case int64_t{256}:
      case int64_t{257}:
      case int64_t{258}:
      case int64_t{259}:
      case int64_t{262}:
      case int64_t{264}:
      case int64_t{265}:
      case int64_t{268}:
      case int64_t{269}:
      case int64_t{270}:
      {
        return nullptr;
      }
      case int64_t{1}:
      case int64_t{2}:
      case int64_t{4}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{14}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{29}:
      case int64_t{30}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{37}:
      case int64_t{38}:
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{187}:
      case int64_t{245}:
      case int64_t{246}:
      case int64_t{247}:
      case int64_t{56}:
      case int64_t{57}:
      case int64_t{58}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{67}:
      case int64_t{69}:
      case int64_t{70}:
      case int64_t{77}:
      case int64_t{78}:
      case int64_t{189}:
      case int64_t{80}:
      case int64_t{84}:
      case int64_t{93}:
      case int64_t{120}:
      case int64_t{132}:
      case int64_t{135}:
      case int64_t{137}:
      case int64_t{183}:
      case int64_t{138}:
      case int64_t{207}:
      case int64_t{139}:
      case int64_t{141}:
      case int64_t{143}:
      case int64_t{148}:
      case int64_t{163}:
      case int64_t{177}:
      case int64_t{260}:
      case int64_t{261}:
      case int64_t{266}:
      case int64_t{271}:
      case int64_t{272}:
      {
        return (al_nth(int64_t{1}, ins) == reg);
      }
      case int64_t{76}:
      case int64_t{140}:
      case int64_t{145}:
      {
        return (al_nth(int64_t{2}, ins) == reg);
      }
      default: break;
    }
  }
  return true;
}

/// Test whether a single lookahead instruction is guaranteed to clobber EFLAGS without reading them.
[[nodiscard]] AlVal xa_peep_eflags_safe_next_p(auto ins) {
  if (al_is_null(al_is_pair(ins))) {
    return nullptr;
  } else {
    const auto xar_case_k = al_head(ins);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{9}:
        case int64_t{10}:
        case int64_t{11}:
        case int64_t{12}:
        case int64_t{13}:
        case int64_t{21}:
        case int64_t{22}:
        case int64_t{23}:
        case int64_t{24}:
        case int64_t{25}:
        case int64_t{26}:
        case int64_t{27}:
        case int64_t{28}:
        case int64_t{31}:
        case int64_t{32}:
        case int64_t{33}:
        case int64_t{59}:
        case int64_t{163}:
        case int64_t{266}:
        {
          return true;
        }
        default: break;
      }
    }
    return nullptr;
  }
}

/// Test whether EFLAGS is provably dead across at most `depth` straight-line non-flag-reading instructions before
/// reaching an instruction that unconditionally kills EFLAGS without reading them.
[[nodiscard]] AlVal xa_peep_eflags_dead_p(auto xs, auto depth) {
  if (al_is_null(xs) || (depth <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_truthy(xa_peep_nop_p(ins))) {
      return xa_peep_eflags_dead_p(al_tail(xs), depth);
    } else if ((op == int64_t{50}) || (op == int64_t{51}) || (op == int64_t{191}) || (op == int64_t{267})) {
      return xa_peep_eflags_dead_p(al_tail(xs), depth);
    } else if (al_truthy(xa_peep_eflags_safe_next_p(ins))) {
      return true;
    } else {
      const auto xar_case_k = op;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{1}:
          case int64_t{2}:
          case int64_t{3}:
          case int64_t{4}:
          case int64_t{14}:
          case int64_t{15}:
          case int64_t{16}:
          case int64_t{17}:
          case int64_t{18}:
          case int64_t{19}:
          case int64_t{34}:
          case int64_t{35}:
          case int64_t{36}:
          case int64_t{38}:
          case int64_t{39}:
          case int64_t{40}:
          case int64_t{41}:
          case int64_t{42}:
          case int64_t{43}:
          case int64_t{44}:
          case int64_t{187}:
          case int64_t{45}:
          case int64_t{188}:
          case int64_t{196}:
          case int64_t{197}:
          case int64_t{210}:
          case int64_t{211}:
          case int64_t{245}:
          case int64_t{246}:
          case int64_t{247}:
          case int64_t{248}:
          case int64_t{56}:
          case int64_t{70}:
          case int64_t{71}:
          case int64_t{135}:
          case int64_t{136}:
          case int64_t{142}:
          case int64_t{150}:
          case int64_t{261}:
          {
            return xa_peep_eflags_dead_p(al_tail(xs), al_fx_sub(depth, int64_t{1}));
          }
          default: break;
        }
      }
      return nullptr;
    }
  }
}

/// Scan lookahead instruction stream skipping nops and align directives to find the next real instruction.
[[nodiscard]] AlVal xa_peep_next_real_ins(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy(xa_peep_nop_p(al_head(xs)))) {
    return xa_peep_next_real_ins(al_tail(xs));
  } else if (al_truthy([&]() -> AlVal {
    const auto op = al_head(al_head(xs));
    return (al_eq(op, int64_t{50}) ||
      al_eq(op, int64_t{51}) ||
      al_eq(op, int64_t{191}) ||
      al_eq(op, int64_t{267}));
  }())) {
    return xa_peep_next_real_ins(al_tail(xs));
  } else {
    return al_head(xs);
  }
}

/// Drop a dead pure register producer `prev2` sitting immediately behind a non-reading `mov-mr`/`mov-mi64` store
/// `prev` when `ins` unconditionally overwrites `prev2`'s destination register without reading it.
[[nodiscard]] AlVal xa_peep_o2_dead_before_store(auto prev, auto ins, auto acc, auto rem) {
  if (al_is_null(al_tail(acc))) {
    return nullptr;
  } else {
    const auto prev2 = al_head(al_tail(acc));
    const auto op2a = al_head(prev2);
    if ((op2a == int64_t{1}) ||
      (op2a == int64_t{4}) ||
      (op2a == int64_t{14}) ||
      ((op2a == int64_t{2}) && (al_head(al_tail(al_tail(prev2))) == int64_t{5}))) {
      const auto ra = al_head(al_tail(prev2));
      const auto op1 = al_head(prev);
      if (al_truthy(xa_o2_overwrites_reg_p(ins, ra)) &&
        (!(al_head(al_tail(prev)) == ra)) &&
        ((op1 == int64_t{142}) || (!(al_head(al_tail(al_tail(al_tail(prev)))) == ra)))) {
        return xa_peep_o2_emit(ins, al_cons(prev, al_tail(al_tail(acc))), rem);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Process mov-rr against immediate previous instruction in O2 peephole pass.
// local
[[nodiscard]] AlVal xa_peep_o2_emit_mov(auto prev, auto op1, auto ins, auto acc, auto rem) {
  if (op1 == int64_t{1}) {
    return xa_peep_o2_fold_movmov(prev, ins, acc, rem);
  } else if (op1 == int64_t{14}) {
    return xa_peep_o2_fold_lea(prev, ins, int64_t{1}, acc, rem);
  } else if ((op1 == int64_t{4}) &&
    (al_head(al_tail(prev)) == al_head(al_tail(ins))) &&
    (!(al_head(al_tail(al_tail(ins))) == al_head(al_tail(ins))))) {
    return xa_peep_o2_emit(ins, al_tail(acc), rem);
  } else if ((op1 == int64_t{2}) &&
    (al_head(al_tail(al_tail(prev))) == int64_t{5}) &&
    (al_head(al_tail(prev)) == al_head(al_tail(ins))) &&
    (!(al_head(al_tail(al_tail(ins))) == al_head(al_tail(ins))))) {
    return xa_peep_o2_emit(ins, al_tail(acc), rem);
  } else if ((op1 == int64_t{3}) || (op1 == int64_t{142})) {
    const auto ds = xa_peep_o2_dead_before_store(prev, ins, acc, rem);
    if (al_is_null(ds)) {
      return al_cons(ins, acc);
    } else {
      return ds;
    }
  } else {
    return al_cons(ins, acc);
  }
}

/// Fold `mov r, 0` into the shorter zero-latency `xor r64, r64` (`27`) when EFLAGS is provably dead and
/// the next instruction does not immediately overwrite or copy-fold `r`.
[[nodiscard]] AlVal xa_peep_o2_zero_ri(auto ins, auto acc, auto rem) {
  if (al_equal(al_head(al_tail(al_tail(ins))), int64_t{0}) &&
    (!(al_is_pair(rem) &&
      (al_truthy(xa_o2_overwrites_reg_p(al_head(rem), al_head(al_tail(ins)))) ||
        ((al_head(al_head(rem)) == int64_t{1}) &&
          (al_nth(int64_t{2}, al_head(rem)) == al_head(al_tail(ins))))))) &&
    al_truthy(xa_peep_eflags_dead_p(rem, int64_t{3}))) {
    return al_cons(al_list(int64_t{27}, al_head(al_tail(ins)), al_head(al_tail(ins))), acc);
  } else {
    return al_cons(ins, acc);
  }
}

/// Handles a mov-rr step against the previous instruction, dropping swaps and redundant moves.
// local
[[nodiscard]] AlVal xa_peep_o2_emit_op1(auto prev, auto op1, auto ins, auto acc, auto rem) {
  if (al_head(al_tail(ins)) == al_head(al_tail(al_tail(ins)))) {
    return acc;
  } else if ((!al_is_null(al_tail(acc))) && (al_head(al_head(al_tail(acc))) == int64_t{1})) {
    const auto prev2 = al_head(al_tail(acc));
    const auto ra = al_head(al_tail(prev2));
    const auto rb = al_head(al_tail(al_tail(prev2)));
    const auto i1 = al_head(al_tail(ins));
    const auto i2 = al_head(al_tail(al_tail(ins)));
    if ((((i1 == rb) && (i2 == ra)) || ((i1 == ra) && (i2 == rb))) &&
      al_is_null(xa_peep_op_modifies_reg_p(prev, ra)) &&
      al_is_null(xa_peep_op_modifies_reg_p(prev, rb))) {
      return acc;
    } else {
      return xa_peep_o2_emit_mov(prev, op1, ins, acc, rem);
    }
  } else {
    return xa_peep_o2_emit_mov(prev, op1, ins, acc, rem);
  }
}

/// Handles a mov-mi step, folding it into a preceding mov, lea, store or load when safe.
// local
[[nodiscard]] AlVal xa_peep_o2_emit_op2(auto prev, auto op1, auto ins, auto acc, auto rem) {
  if (op1 == int64_t{1}) {
    if ((al_head(al_tail(prev)) == al_head(al_tail(ins))) &&
      (al_head(al_tail(prev)) == al_head(al_tail(al_tail(ins))))) {
      return xa_peep_o2_emit(
        al_list(
          int64_t{2},
          al_head(al_tail(ins)),
          al_head(al_tail(al_tail(prev))),
          al_head(al_tail(al_tail(al_tail(ins))))
        ),
        al_tail(acc),
        rem
      );
    } else {
      return xa_peep_o2_emit_copy3(prev, ins, acc, rem);
    }
  } else if (op1 == int64_t{14}) {
    return xa_peep_o2_fold_lea(prev, ins, int64_t{2}, acc, rem);
  } else if ((op1 == int64_t{3}) &&
    (al_head(al_tail(prev)) == int64_t{5}) &&
    (al_head(al_tail(al_tail(ins))) == int64_t{5}) &&
    (al_head(al_tail(al_tail(prev))) == al_head(al_tail(al_tail(al_tail(ins)))))) {
    return xa_peep_o2_fold_pp(
      al_head(al_tail(al_tail(al_tail(prev)))),
      al_head(al_tail(ins)),
      acc,
      rem
    );
  } else if ((op1 == int64_t{2}) &&
    (al_head(al_tail(al_tail(ins))) == int64_t{5}) &&
    (al_head(al_tail(prev)) == al_head(al_tail(ins))) &&
    (al_head(al_tail(al_tail(prev))) == al_head(al_tail(al_tail(ins)))) &&
    (al_head(al_tail(al_tail(al_tail(prev)))) == al_head(al_tail(al_tail(al_tail(ins))))) &&
    (!(al_head(al_tail(prev)) == al_head(al_tail(al_tail(prev)))))) {
    return acc;
  } else {
    const auto ds = al_if(((op1 == int64_t{3}) || (op1 == int64_t{142})), [&]() { return xa_peep_o2_dead_before_store(prev, ins, acc, rem); }, [&]() { return nullptr; });
    if (!al_is_null(ds)) {
      return ds;
    } else if (al_head(al_tail(al_tail(ins))) == int64_t{5}) {
      const auto fw = xa_peep_fwd_storeload2(ins, acc);
      if (al_is_null(fw)) {
        return al_cons(ins, acc);
      } else {
        return fw;
      }
    } else {
      return al_cons(ins, acc);
    }
  }
}

/// Handles a store step, folding it against a preceding mov, load or store.
// local
[[nodiscard]] AlVal xa_peep_o2_emit_op3(auto prev, auto op1, auto ins, auto acc, auto rem) {
  if ((op1 == int64_t{1}) &&
    (al_head(al_tail(al_tail(al_tail(ins)))) == al_head(al_tail(prev))) &&
    (!(al_head(al_tail(prev)) == al_head(al_tail(al_tail(prev)))))) {
    return al_cons(al_list(
      int64_t{3},
      al_head(al_tail(ins)),
      al_head(al_tail(al_tail(ins))),
      al_head(al_tail(al_tail(prev)))
    ), acc);
  } else if ((op1 == int64_t{2}) &&
    (al_head(al_tail(al_tail(prev))) == int64_t{5}) &&
    (al_head(al_tail(ins)) == int64_t{5}) &&
    (al_head(al_tail(prev)) == al_head(al_tail(al_tail(al_tail(ins))))) &&
    (al_head(al_tail(al_tail(al_tail(prev)))) == al_head(al_tail(al_tail(ins)))) &&
    (!(al_head(al_tail(prev)) == int64_t{5}))) {
    return acc;
  } else if ((op1 == int64_t{3}) &&
    (al_head(al_tail(prev)) == int64_t{5}) &&
    (al_head(al_tail(ins)) == int64_t{5}) &&
    (al_head(al_tail(al_tail(prev))) == al_head(al_tail(al_tail(ins))))) {
    return xa_peep_o2_emit(ins, al_tail(acc), rem);
  } else {
    return al_cons(ins, acc);
  }
}

/// Handles a mov-ri step, folding it into a preceding lea, mov or store when safe.
// local
[[nodiscard]] AlVal xa_peep_o2_emit_op4(auto prev, auto op1, auto ins, auto acc, auto rem) {
  if (op1 == int64_t{14}) {
    return xa_peep_o2_fold_lea(prev, ins, int64_t{4}, acc, rem);
  } else if ((op1 == int64_t{4}) && (al_head(al_tail(prev)) == al_head(al_tail(ins)))) {
    return xa_peep_o2_emit(ins, al_tail(acc), rem);
  } else if (op1 == int64_t{1}) {
    if (al_head(al_tail(prev)) == al_head(al_tail(ins))) {
      return xa_peep_o2_emit(ins, al_tail(acc), rem);
    } else {
      return xa_peep_o2_emit_copy3(prev, ins, acc, rem);
    }
  } else if ((op1 == int64_t{2}) &&
    (al_head(al_tail(al_tail(prev))) == int64_t{5}) &&
    (al_head(al_tail(prev)) == al_head(al_tail(ins)))) {
    return xa_peep_o2_emit(ins, al_tail(acc), rem);
  } else if ((op1 == int64_t{3}) || (op1 == int64_t{142})) {
    const auto ds = xa_peep_o2_dead_before_store(prev, ins, acc, rem);
    if (!al_is_null(ds)) {
      return ds;
    } else {
      return xa_peep_o2_zero_ri(ins, acc, rem);
    }
  } else {
    return xa_peep_o2_zero_ri(ins, acc, rem);
  }
}

/// Folds consecutive add/sub immediate steps with a zero or fitting sum.
// local
[[nodiscard]] AlVal xa_peep_o2_emit_alu_ri(auto op2, auto prev, auto op1, auto ins, auto acc, auto rem) {
  const auto xar_case_k = op2;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{11}:
      {
        if (al_equal(al_head(al_tail(al_tail(ins))), int64_t{0}) &&
          al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(rem)))) {
          return acc;
        } else if ((op1 == int64_t{11}) &&
          (al_head(al_tail(prev)) == al_head(al_tail(ins))) &&
          al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(rem)))) {
          const auto sum = (al_head(al_tail(al_tail(prev))) + al_head(al_tail(al_tail(ins))));
          if (al_equal(sum, int64_t{0})) {
            return al_tail(acc);
          } else if (al_truthy(xa_i32_fits(sum))) {
            return xa_peep_o2_emit(al_list(int64_t{11}, al_head(al_tail(ins)), sum), al_tail(acc), rem);
          } else {
            return al_cons(ins, acc);
          }
        } else {
          return al_cons(ins, acc);
        }
      }
      case int64_t{12}:
      {
        if (al_equal(al_head(al_tail(al_tail(ins))), int64_t{0}) &&
          al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(rem)))) {
          return acc;
        } else if ((op1 == int64_t{12}) &&
          (al_head(al_tail(prev)) == al_head(al_tail(ins))) &&
          al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(rem)))) {
          const auto sum = (al_head(al_tail(al_tail(prev))) + al_head(al_tail(al_tail(ins))));
          if (al_equal(sum, int64_t{0})) {
            return al_tail(acc);
          } else if (al_truthy(xa_i32_fits(sum))) {
            return xa_peep_o2_emit(al_list(int64_t{12}, al_head(al_tail(ins)), sum), al_tail(acc), rem);
          } else {
            return al_cons(ins, acc);
          }
        } else {
          return al_cons(ins, acc);
        }
      }
      default: break;
    }
  }
  return nullptr;
}

/// Folds consecutive shift steps whose combined count stays below 64.
// local
[[nodiscard]] AlVal xa_peep_o2_emit_shift(auto op2, auto prev, auto op1, auto ins, auto acc, auto rem) {
  const auto xar_case_k = op2;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{34}:
      {
        if (al_equal(al_head(al_tail(al_tail(ins))), int64_t{0})) {
          return acc;
        } else if ((op1 == int64_t{34}) &&
          (al_head(al_tail(prev)) == al_head(al_tail(ins))) &&
          al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(rem)))) {
          const auto k1 = al_head(al_tail(al_tail(prev)));
          const auto k2 = al_head(al_tail(al_tail(ins)));
          const auto sum = (k1 + k2);
          if ((k1 > int64_t{0}) &&
            (k1 < int64_t{64}) &&
            (k2 > int64_t{0}) &&
            (k2 < int64_t{64}) &&
            (sum < int64_t{64})) {
            return xa_peep_o2_emit(al_list(int64_t{34}, al_head(al_tail(ins)), sum), al_tail(acc), rem);
          } else {
            return al_cons(ins, acc);
          }
        } else {
          return al_cons(ins, acc);
        }
      }
      case int64_t{36}:
      {
        if (al_equal(al_head(al_tail(al_tail(ins))), int64_t{0})) {
          return acc;
        } else if ((op1 == int64_t{36}) &&
          (al_head(al_tail(prev)) == al_head(al_tail(ins))) &&
          al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(rem)))) {
          const auto k1 = al_head(al_tail(al_tail(prev)));
          const auto k2 = al_head(al_tail(al_tail(ins)));
          const auto sum = (k1 + k2);
          if ((k1 > int64_t{0}) &&
            (k1 < int64_t{64}) &&
            (k2 > int64_t{0}) &&
            (k2 < int64_t{64}) &&
            (sum < int64_t{64})) {
            return xa_peep_o2_emit(al_list(int64_t{36}, al_head(al_tail(ins)), sum), al_tail(acc), rem);
          } else {
            return al_cons(ins, acc);
          }
        } else {
          return al_cons(ins, acc);
        }
      }
      default: break;
    }
  }
  return nullptr;
}

/// Handles the remaining SIMD and exchange steps that only fold against an identical predecessor.
// local
[[nodiscard]] AlVal xa_peep_o2_emit_misc(auto op2, auto prev, auto op1, auto ins, auto acc, [[maybe_unused]] auto rem) {
  const auto xar_case_k = op2;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{79}:
      {
        if ((op1 == int64_t{79}) &&
          (al_head(al_tail(prev)) == al_head(al_tail(ins))) &&
          (al_head(al_tail(al_tail(prev))) == al_head(al_tail(al_tail(ins))))) {
          return acc;
        } else {
          return al_cons(ins, acc);
        }
      }
      case int64_t{80}:
      {
        if (((op1 == int64_t{79}) &&
            (al_head(al_tail(prev)) == al_head(al_tail(al_tail(ins)))) &&
            (al_head(al_tail(al_tail(prev))) == al_head(al_tail(ins)))) ||
          ((op1 == int64_t{80}) &&
            (al_head(al_tail(prev)) == al_head(al_tail(ins))) &&
            (al_head(al_tail(al_tail(prev))) == al_head(al_tail(al_tail(ins)))))) {
          return acc;
        } else {
          return al_cons(ins, acc);
        }
      }
      case int64_t{94}:
      {
        if ((op1 == int64_t{94}) &&
          (((al_head(al_tail(prev)) == al_head(al_tail(al_tail(ins)))) &&
              (al_head(al_tail(al_tail(prev))) == al_head(al_tail(ins)))) ||
            ((al_head(al_tail(prev)) == al_head(al_tail(ins))) &&
              (al_head(al_tail(al_tail(prev))) == al_head(al_tail(al_tail(ins))))))) {
          return acc;
        } else {
          return al_cons(ins, acc);
        }
      }
      default: break;
    }
  }
  return al_cons(ins, acc);
}

/// Primary O2 streaming peephole emitter adding label branch-fallthrough elimination, base forwarding, and lea folding.
/// EFLAGS-visible rewrites (zero-imm ALU elision, add/sub/shl/sar folds) lazily inspect `rem` for a flag-killing next instruction.
[[nodiscard]] AlVal xa_peep_o2_emit(auto ins, auto acc, auto rem) {
  const auto op2 = al_head(ins);
  if (al_is_null(acc)) {
    if (op2 == int64_t{4}) {
      return xa_peep_o2_zero_ri(ins, acc, rem);
    } else if (((op2 == int64_t{11}) ||
        (op2 == int64_t{12}) ||
        (op2 == int64_t{32}) ||
        (op2 == int64_t{33})) &&
      al_equal(al_head(al_tail(al_tail(ins))), int64_t{0}) &&
      al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(rem)))) {
      return acc;
    } else {
      return al_cons(ins, acc);
    }
  } else {
    const auto prev = al_head(acc);
    const auto op1 = al_head(prev);
    const auto xar_case_k = op2;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          return xa_peep_o2_emit_lbl(ins, acc, rem);
        }
        case int64_t{1}:
        {
          return xa_peep_o2_emit_op1(prev, op1, ins, acc, rem);
        }
        case int64_t{2}:
        {
          return xa_peep_o2_emit_op2(prev, op1, ins, acc, rem);
        }
        case int64_t{3}:
        {
          return xa_peep_o2_emit_op3(prev, op1, ins, acc, rem);
        }
        case int64_t{4}:
        {
          return xa_peep_o2_emit_op4(prev, op1, ins, acc, rem);
        }
        case int64_t{11}:
        case int64_t{12}:
        {
          return xa_peep_o2_emit_alu_ri(op2, prev, op1, ins, acc, rem);
        }
        case int64_t{14}:
        {
          if (op1 == int64_t{1}) {
            if ((al_head(al_tail(prev)) == al_head(al_tail(ins))) &&
              (al_head(al_tail(prev)) == al_head(al_tail(al_tail(ins))))) {
              return xa_peep_o2_emit(
                al_list(
                  int64_t{14},
                  al_head(al_tail(ins)),
                  al_head(al_tail(al_tail(prev))),
                  al_head(al_tail(al_tail(al_tail(ins))))
                ),
                al_tail(acc),
                rem
              );
            } else {
              return xa_peep_o2_emit_copy3(prev, ins, acc, rem);
            }
          } else if (op1 == int64_t{14}) {
            return xa_peep_o2_fold_lea(prev, ins, int64_t{14}, acc, rem);
          } else if ((op1 == int64_t{3}) || (op1 == int64_t{142})) {
            const auto ds = xa_peep_o2_dead_before_store(prev, ins, acc, rem);
            if (al_is_null(ds)) {
              return al_cons(ins, acc);
            } else {
              return ds;
            }
          } else {
            return al_cons(ins, acc);
          }
        }
        case int64_t{16}:
        {
          if (op1 == int64_t{1}) {
            return xa_peep_o2_emit_copy3(prev, ins, acc, rem);
          } else if ((op1 == int64_t{3}) || (op1 == int64_t{142})) {
            const auto ds = xa_peep_o2_dead_before_store(prev, ins, acc, rem);
            if (al_is_null(ds)) {
              return al_cons(ins, acc);
            } else {
              return ds;
            }
          } else {
            return al_cons(ins, acc);
          }
        }
        case int64_t{19}:
        {
          if (op1 == int64_t{18}) {
            return xa_peep_o2_fold_pp(al_head(al_tail(prev)), al_head(al_tail(ins)), al_tail(acc), rem);
          } else {
            return al_cons(ins, acc);
          }
        }
        case int64_t{31}:
        {
          if ((op1 == int64_t{31}) && (al_head(al_tail(prev)) == al_head(al_tail(ins)))) {
            const auto k = (al_head(al_tail(al_tail(prev))) & al_head(al_tail(al_tail(ins))));
            return xa_peep_o2_emit(al_list(int64_t{31}, al_head(al_tail(ins)), k), al_tail(acc), rem);
          } else {
            return al_cons(ins, acc);
          }
        }
        case int64_t{34}:
        case int64_t{36}:
        {
          return xa_peep_o2_emit_shift(op2, prev, op1, ins, acc, rem);
        }
        case int64_t{35}:
        {
          if (al_equal(al_head(al_tail(al_tail(ins))), int64_t{0})) {
            return acc;
          } else {
            return al_cons(ins, acc);
          }
        }
        case int64_t{32}:
        case int64_t{33}:
        {
          if (al_equal(al_head(al_tail(al_tail(ins))), int64_t{0}) &&
            al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(rem)))) {
            return acc;
          } else {
            return al_cons(ins, acc);
          }
        }
        default: break;
      }
    }
    return xa_peep_o2_emit_misc(op2, prev, op1, ins, acc, rem);
  }
}

/// Drop redundant jumps/conditional branches immediately preceding their target label (even across align16).
[[nodiscard]] AlVal xa_peep_o2_emit_lbl(auto ins, auto acc, auto rem) {
  const auto lbl = al_nth(int64_t{1}, ins);
  const auto prev = al_head(acc);
  if (al_truthy(xa_o2_branch_to_p(prev, lbl))) {
    return xa_peep_o2_emit(ins, al_tail(acc), rem);
  } else if (((al_head(prev) == int64_t{51}) ||
      (al_head(prev) == int64_t{191}) ||
      (al_head(prev) == int64_t{267})) &&
    (!al_is_null(al_tail(acc))) &&
    al_truthy(xa_o2_branch_to_p(al_head(al_tail(acc)), lbl))) {
    return xa_peep_o2_emit(ins, al_cons(prev, al_tail(al_tail(acc))), rem);
  } else {
    return al_cons(ins, acc);
  }
}

/// Identify single-destination producer ops (mov/lea/mov-rrip) eligible for O2 3-instruction copy retargeting.
[[nodiscard]] AlVal xa_peep_o2_copy3_src_p(auto op) {
  return ((op == int64_t{1}) ||
    (op == int64_t{2}) ||
    (op == int64_t{14}) ||
    (op == int64_t{4}) ||
    (op == int64_t{16}));
}

/// Retarget a producer instruction directly to the final destination register in O2 copy3 folding.
[[nodiscard]] AlVal xa_peep_o2_copy3_rewrite(auto prev2, auto rc) {
  const auto op2a = al_head(prev2);
  if ((op2a == int64_t{2}) || (op2a == int64_t{14})) {
    return al_list(op2a, rc, al_nth(int64_t{2}, prev2), al_nth(int64_t{3}, prev2));
  } else {
    return al_list(op2a, rc, al_nth(int64_t{2}, prev2));
  }
}

/// Identify register-immediate ALU/shift opcodes eligible for O2 `mov rA,rB; op rA,imm; mov rB,rA; kill rA` folding.
[[nodiscard]] AlVal xa_peep_o2_alu_ri_p(auto op) {
  return ((op == int64_t{11}) ||
    (op == int64_t{12}) ||
    (op == int64_t{31}) ||
    (op == int64_t{32}) ||
    (op == int64_t{33}) ||
    (op == int64_t{34}) ||
    (op == int64_t{35}) ||
    (op == int64_t{36}));
}

/// O2 3/4-instruction window collapsing `prod rB; mov rC, rB; kill rB` into `prod rC`, and collapsing
/// `mov rA, rB; alu-ri rA, imm; mov rB, rA; kill rA` directly into `alu-ri rB, imm` (exact same EFLAGS).
[[nodiscard]] AlVal xa_peep_o2_emit_copy3(auto prev, auto ins, auto acc, auto rem) {
  if ((!al_is_null(al_tail(acc))) && (al_head(prev) == int64_t{1})) {
    const auto prev2 = al_head(al_tail(acc));
    const auto op2a = al_head(prev2);
    if (al_truthy(xa_peep_o2_copy3_src_p(op2a)) &&
      (al_head(al_tail(al_tail(prev))) == al_head(al_tail(prev2))) &&
      (!(al_head(al_tail(prev)) == al_head(al_tail(al_tail(prev))))) &&
      al_truthy(xa_o2_overwrites_reg_p(ins, al_head(al_tail(prev2))))) {
      const auto rc = al_head(al_tail(prev));
      if ((op2a == int64_t{1}) && (rc == al_head(al_tail(al_tail(prev2))))) {
        return xa_peep_o2_emit(ins, al_tail(al_tail(acc)), rem);
      } else {
        return xa_peep_o2_emit(
          ins,
          al_cons(xa_peep_o2_copy3_rewrite(prev2, rc), al_tail(al_tail(acc))),
          rem
        );
      }
    } else if (al_truthy(xa_peep_o2_alu_ri_p(op2a)) &&
      (al_head(al_tail(al_tail(prev))) == al_head(al_tail(prev2))) &&
      (!(al_head(al_tail(prev)) == al_head(al_tail(al_tail(prev))))) &&
      (!al_is_null(al_tail(al_tail(acc)))) &&
      al_truthy(xa_o2_overwrites_reg_p(ins, al_head(al_tail(prev2))))) {
      const auto prev3 = al_head(al_tail(al_tail(acc)));
      if ((al_head(prev3) == int64_t{1}) &&
        (al_nth(int64_t{1}, prev3) == al_head(al_tail(prev2))) &&
        (al_nth(int64_t{2}, prev3) == al_head(al_tail(prev)))) {
        return xa_peep_o2_emit(
          ins,
          al_cons(al_list(op2a, al_head(al_tail(prev)), al_head(al_tail(al_tail(prev2)))), al_tail(al_tail(al_tail(acc)))),
          rem
        );
      } else {
        return al_cons(ins, acc);
      }
    } else {
      return al_cons(ins, acc);
    }
  } else {
    return al_cons(ins, acc);
  }
}

/// O2 peephole rule canceling redundant/inverse mov-rr pairs or delegating to 3-instruction copy folding.
[[nodiscard]] AlVal xa_peep_o2_fold_movmov(auto prev, auto ins, auto acc, auto rem) {
  const auto p1 = al_head(al_tail(prev));
  const auto p2 = al_head(al_tail(al_tail(prev)));
  const auto i1 = al_head(al_tail(ins));
  const auto i2 = al_head(al_tail(al_tail(ins)));
  if ((p1 == i2) && (p2 == i1)) {
    return acc;
  } else if (p1 == i1) {
    if (p2 == i2) {
      return acc;
    } else if (!(i2 == i1)) {
      return xa_peep_o2_emit(ins, al_tail(acc), rem);
    } else {
      return al_cons(ins, acc);
    }
  } else {
    return xa_peep_o2_emit_copy3(prev, ins, acc, rem);
  }
}

/// Fold push src; pop dst into nothing or mov-rr dst, src during O2 peephole.
[[nodiscard]] AlVal xa_peep_o2_fold_pp(auto src, auto dst, auto acc, auto rem) {
  if (src == dst) {
    return acc;
  } else {
    return xa_peep_o2_emit(al_list(int64_t{1}, dst, src), acc, rem);
  }
}

/// Combine dead-code elimination, jump threading and folding. Return (insts . t) on change, else nil.
// local
[[nodiscard]] AlVal xa_peep_o2_loop(auto xs, auto acc, auto ftbl, auto dead, auto chg) {
  if (al_is_null(xs)) {
    if (al_truthy(chg)) {
      return al_cons(al_reverse(acc), true);
    } else {
      return nullptr;
    }
  } else {
    const auto orig = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto op0 = al_head(orig);
    if (al_truthy(dead)) {
      if (op0 == int64_t{0}) {
        const auto a1 = xa_peep_o2_emit(orig, acc, r1);
        return xa_peep_o2_loop(
          r1,
          a1,
          ftbl,
          nullptr,
          al_or(
            chg,
            [&]() -> AlVal {
              return (!(al_is_pair(a1) && al_eq(al_head(a1), orig) && al_eq(al_tail(a1), acc)));
            }
          )
        );
      } else if (((op0 >= int64_t{46}) && (op0 <= int64_t{51})) ||
        (op0 == int64_t{191}) ||
        (op0 == int64_t{267})) {
        return xa_peep_o2_loop(r1, al_cons(orig, acc), ftbl, true, chg);
      } else {
        return xa_peep_o2_loop(r1, acc, ftbl, true, true);
      }
    } else {
      const auto xar_case_k = op0;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{0}:
          case int64_t{2}:
          case int64_t{3}:
          case int64_t{4}:
          case int64_t{11}:
          case int64_t{12}:
          case int64_t{16}:
          case int64_t{19}:
          case int64_t{31}:
          case int64_t{32}:
          case int64_t{33}:
          {
            const auto a1 = xa_peep_o2_emit(orig, acc, r1);
            return xa_peep_o2_loop(
              r1,
              a1,
              ftbl,
              nullptr,
              al_or(
                chg,
                [&]() -> AlVal {
                  return (!(al_is_pair(a1) && al_eq(al_head(a1), orig) && al_eq(al_tail(a1), acc)));
                }
              )
            );
          }
          case int64_t{1}:
          {
            if (al_head(al_tail(orig)) == al_head(al_tail(al_tail(orig)))) {
              return xa_peep_o2_loop(r1, acc, ftbl, nullptr, true);
            } else {
              const auto a1 = xa_peep_o2_emit(orig, acc, r1);
              return xa_peep_o2_loop(
                r1,
                a1,
                ftbl,
                nullptr,
                al_or(
                  chg,
                  [&]() -> AlVal {
                    return (!(al_is_pair(a1) && al_eq(al_head(a1), orig) && al_eq(al_tail(a1), acc)));
                  }
                )
              );
            }
          }
          case int64_t{14}:
          {
            const auto i0 = al_if((al_head(al_tail(al_tail(al_tail(orig)))) == int64_t{0}), [&]() { return al_list(int64_t{1}, al_head(al_tail(orig)), al_head(al_tail(al_tail(orig)))); }, [&]() { return orig; });
            if ((al_head(i0) == int64_t{1}) && (al_head(al_tail(i0)) == al_head(al_tail(al_tail(i0))))) {
              return xa_peep_o2_loop(r1, acc, ftbl, nullptr, true);
            } else {
              const auto a1 = xa_peep_o2_emit(i0, acc, r1);
              return xa_peep_o2_loop(
                r1,
                a1,
                ftbl,
                nullptr,
                al_or(
                  chg,
                  [&]() -> AlVal {
                    return (!(al_eq(i0, orig) && al_is_pair(a1) && al_eq(al_head(a1), orig) && al_eq(al_tail(a1), acc)));
                  }
                )
              );
            }
          }
          case int64_t{34}:
          case int64_t{36}:
          {
            if (al_equal(al_head(al_tail(al_tail(orig))), int64_t{0})) {
              return xa_peep_o2_loop(r1, acc, ftbl, nullptr, true);
            } else {
              const auto a1 = xa_peep_o2_emit(orig, acc, r1);
              return xa_peep_o2_loop(
                r1,
                a1,
                ftbl,
                nullptr,
                al_or(
                  chg,
                  [&]() -> AlVal {
                    return (!(al_is_pair(a1) && al_eq(al_head(a1), orig) && al_eq(al_tail(a1), acc)));
                  }
                )
              );
            }
          }
          case int64_t{35}:
          {
            if (al_equal(al_head(al_tail(al_tail(orig))), int64_t{0})) {
              return xa_peep_o2_loop(r1, acc, ftbl, nullptr, true);
            } else {
              return xa_peep_o2_loop(r1, al_cons(orig, acc), ftbl, nullptr, chg);
            }
          }
          case int64_t{7}:
          case int64_t{8}:
          {
            const auto ti = al_if(al_is_null(ftbl), [&]() { return orig; }, [&]() { return xa_o2_thread_inst(orig, ftbl); });
            const auto nchg = al_or(chg, [&]() -> AlVal { return (!(al_eq(ti, orig))); });
            return xa_peep_o2_loop(r1, al_cons(ti, acc), ftbl, true, nchg);
          }
          case int64_t{5}:
          case int64_t{6}:
          {
            const auto ti = al_if(al_is_null(ftbl), [&]() { return orig; }, [&]() { return xa_o2_thread_inst(orig, ftbl); });
            const auto nchg = al_or(chg, [&]() -> AlVal { return (!(al_eq(ti, orig))); });
            return xa_peep_o2_loop(r1, al_cons(ti, acc), ftbl, nullptr, nchg);
          }
          case int64_t{21}:
          {
            return xa_peep_o2_loop(r1, al_cons(orig, acc), ftbl, true, chg);
          }
          default: break;
        }
      }
      const auto xar_case_k_2 = op0;
      if (al_is_int(xar_case_k_2)) {
        switch (al_int(xar_case_k_2)) {
          case int64_t{60}:
          {
            return xa_peep_o2_loop(r1, al_cons(orig, acc), ftbl, true, chg);
          }
          case int64_t{79}:
          case int64_t{80}:
          {
            const auto a1 = xa_peep_o2_emit(orig, acc, r1);
            return xa_peep_o2_loop(
              r1,
              a1,
              ftbl,
              nullptr,
              al_or(
                chg,
                [&]() -> AlVal {
                  return (!(al_is_pair(a1) && al_eq(al_head(a1), orig) && al_eq(al_tail(a1), acc)));
                }
              )
            );
          }
          case int64_t{94}:
          {
            if (al_head(al_tail(orig)) == al_head(al_tail(al_tail(orig)))) {
              return xa_peep_o2_loop(r1, acc, ftbl, nullptr, true);
            } else {
              const auto a1 = xa_peep_o2_emit(orig, acc, r1);
              return xa_peep_o2_loop(
                r1,
                a1,
                ftbl,
                nullptr,
                al_or(
                  chg,
                  [&]() -> AlVal {
                    return (!(al_is_pair(a1) && al_eq(al_head(a1), orig) && al_eq(al_tail(a1), acc)));
                  }
                )
              );
            }
          }
          default: break;
        }
      }
      return xa_peep_o2_loop(r1, al_cons(orig, acc), ftbl, nullptr, chg);
    }
  }
}

/// Reuse the original forward list if no rewrite changed any instruction or its position.
// local
[[nodiscard]] AlVal xa_peep_o2_run(auto insts, auto ftbl) {
  const auto res = xa_peep_o2_loop(insts, nullptr, ftbl, nullptr, nullptr);
  if (al_is_null(res)) {
    return al_cons(insts, nullptr);
  } else {
    return res;
  }
}

/// Runs one `-O2` IR peephole/jump-threading/DCE pass and returns `(insts . changed-p)` so `xa-peephole-o2` skips redundant passes.
[[nodiscard]] AlVal xa_peep_o2_pass_chg(auto insts) {
  const auto ftbl = xa_o2_build_fwd_loop(insts, nullptr, int64_t{0});
  if (al_eq(ftbl, al_sym("xa-need-norm"))) {
    const auto n = xa_norm_insts_loop(insts, nullptr);
    return xa_peep_o2_run(n, xa_o2_build_fwd_loop(n, nullptr, int64_t{0}));
  } else {
    return xa_peep_o2_run(insts, ftbl);
  }
}

/// Build the jump-threading table and execute one full O2 optimization pass over an IR stream.
[[nodiscard]] AlVal xa_peep_o2_pass(auto insts) {
  return al_head(xa_peep_o2_pass_chg(insts));
}

/// Run two consecutive O2 peephole/threading/DCE passes so secondary simplifications converge (`-g` statement labels
/// are kept out of their way by `xa-dws-peep`).
[[nodiscard]] AlVal xa_peephole_o2(auto insts) {
  if (al_truthy(xa_dws_ir_marked_p(insts))) {
    return xa_dws_peep(insts, true);
  } else {
    const auto p1 = xa_peep_o2_pass_chg(insts);
    if (al_truthy(al_tail(p1))) {
      return xa_peep_o2_pass(al_head(p1));
    } else {
      return al_head(p1);
    }
  }
}

/// Bitmask with bits 0..k-1 set: the GC slots a running count of k scans.
[[nodiscard]] AlVal xa_gcd_lowmask(auto k) {
  if (k <= int64_t{0}) {
    return int64_t{0};
  } else {
    return al_fx_sub(al_shl(int64_t{1}, k), int64_t{1});
  }
}

/// Count of slots needed to cover a slot mask: one plus the index of its highest set bit (0 when empty).
[[nodiscard]] AlVal xa_gcd_hibit(auto m, auto i) {
  if (m == int64_t{0}) {
    return i;
  } else {
    return xa_gcd_hibit(al_shr(m, int64_t{1}), al_fx_add(i, int64_t{1}));
  }
}

/// Memory operand of an IR instruction as (base disp width kind): kind 0 load, 1 validating 8-byte store,
/// 2 other store, 3 read-modify-write, 4 lea, 5 indexed (disp/width unknown); nil when it has none.
[[nodiscard]] AlVal xa_gcd_memop(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{2}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{38}:
      case int64_t{261}:
      {
        return al_list(
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{2}:
                {
                  return int64_t{8};
                }
                case int64_t{135}:
                case int64_t{261}:
                {
                  return int64_t{4};
                }
                case int64_t{143}:
                case int64_t{245}:
                {
                  return int64_t{2};
                }
                default: break;
              }
            }
            return int64_t{1};
          }(),
          int64_t{0}
        );
      }
      case int64_t{81}:
      case int64_t{95}:
      case int64_t{97}:
      case int64_t{106}:
      case int64_t{111}:
      case int64_t{114}:
      case int64_t{121}:
      case int64_t{126}:
      case int64_t{127}:
      case int64_t{134}:
      case int64_t{171}:
      {
        return al_list(
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{106}:
                case int64_t{121}:
                case int64_t{127}:
                {
                  return int64_t{32};
                }
                case int64_t{81}:
                case int64_t{97}:
                case int64_t{134}:
                case int64_t{171}:
                {
                  return int64_t{16};
                }
                case int64_t{114}:
                case int64_t{126}:
                {
                  return int64_t{4};
                }
                default: break;
              }
            }
            return int64_t{8};
          }(),
          int64_t{0}
        );
      }
      case int64_t{3}:
      {
        return al_list(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), int64_t{8}, int64_t{1});
      }
      case int64_t{142}:
      {
        return al_list(
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          int64_t{8},
          [&]() -> AlVal {
            if (al_equal(al_nth(int64_t{3}, ins), int64_t{7}) ||
              ((al_nth(int64_t{3}, ins) & int64_t{7}) == int64_t{0})) {
              return int64_t{1};
            } else {
              return int64_t{2};
            }
          }()
        );
      }
      case int64_t{39}:
      case int64_t{136}:
      case int64_t{144}:
      case int64_t{96}:
      case int64_t{98}:
      case int64_t{107}:
      case int64_t{115}:
      case int64_t{122}:
      case int64_t{128}:
      case int64_t{151}:
      {
        return al_list(
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{39}:
                {
                  return int64_t{1};
                }
                case int64_t{144}:
                {
                  return int64_t{2};
                }
                case int64_t{136}:
                case int64_t{115}:
                {
                  return int64_t{4};
                }
                case int64_t{96}:
                {
                  return int64_t{8};
                }
                case int64_t{98}:
                case int64_t{151}:
                {
                  return int64_t{16};
                }
                default: break;
              }
            }
            return int64_t{32};
          }(),
          int64_t{2}
        );
      }
      case int64_t{72}:
      case int64_t{73}:
      case int64_t{74}:
      {
        return al_list(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), int64_t{8}, int64_t{3});
      }
      case int64_t{14}:
      {
        return al_list(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins), int64_t{0}, int64_t{4});
      }
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{187}:
      case int64_t{196}:
      case int64_t{197}:
      case int64_t{210}:
      case int64_t{120}:
      case int64_t{148}:
      case int64_t{246}:
      case int64_t{247}:
      {
        return al_list(al_nth(int64_t{2}, ins), nullptr, nullptr, int64_t{5});
      }
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{190}:
      case int64_t{211}:
      case int64_t{248}:
      {
        return al_list(al_nth(int64_t{1}, ins), nullptr, nullptr, int64_t{5});
      }
      default: break;
    }
  }
  return nullptr;
}

/// Register operand positions (excluding memory bases) of a known IR opcode, or 'unk for an opcode the pass does not model.
[[nodiscard]] AlVal xa_gcd_regpos(auto op) {
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      case int64_t{5}:
      case int64_t{6}:
      case int64_t{7}:
      case int64_t{8}:
      case int64_t{9}:
      case int64_t{20}:
      case int64_t{21}:
      case int64_t{46}:
      case int64_t{47}:
      case int64_t{48}:
      case int64_t{49}:
      case int64_t{50}:
      case int64_t{51}:
      case int64_t{191}:
      case int64_t{267}:
      case int64_t{52}:
      case int64_t{53}:
      case int64_t{54}:
      case int64_t{55}:
      case int64_t{68}:
      case int64_t{75}:
      case int64_t{103}:
      case int64_t{104}:
      case int64_t{105}:
      case int64_t{142}:
      case int64_t{150}:
      case int64_t{186}:
      case int64_t{227}:
      case int64_t{228}:
      case int64_t{229}:
      case int64_t{230}:
      case int64_t{231}:
      case int64_t{232}:
      case int64_t{233}:
      case int64_t{234}:
      case int64_t{237}:
      case int64_t{243}:
      case int64_t{244}:
      {
        return nullptr;
      }
      case int64_t{1}:
      case int64_t{22}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{28}:
      case int64_t{29}:
      case int64_t{30}:
      case int64_t{37}:
      case int64_t{56}:
      case int64_t{69}:
      case int64_t{77}:
      case int64_t{78}:
      case int64_t{189}:
      case int64_t{139}:
      case int64_t{163}:
      case int64_t{263}:
      {
        return sexp(int64_t{1}, int64_t{2});
      }
      case int64_t{4}:
      case int64_t{10}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{13}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{18}:
      case int64_t{19}:
      case int64_t{57}:
      case int64_t{58}:
      case int64_t{59}:
      case int64_t{60}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{63}:
      case int64_t{64}:
      case int64_t{65}:
      case int64_t{66}:
      case int64_t{238}:
      case int64_t{67}:
      case int64_t{70}:
      case int64_t{80}:
      case int64_t{84}:
      case int64_t{93}:
      case int64_t{132}:
      case int64_t{137}:
      case int64_t{183}:
      case int64_t{138}:
      case int64_t{207}:
      case int64_t{141}:
      case int64_t{177}:
      case int64_t{178}:
      case int64_t{235}:
      case int64_t{236}:
      case int64_t{260}:
      case int64_t{266}:
      case int64_t{271}:
      case int64_t{272}:
      {
        return sexp(int64_t{1});
      }
      case int64_t{2}:
      case int64_t{14}:
      case int64_t{38}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{261}:
      {
        return sexp(int64_t{1});
      }
      case int64_t{3}:
      case int64_t{39}:
      case int64_t{136}:
      case int64_t{144}:
      case int64_t{72}:
      case int64_t{73}:
      case int64_t{74}:
      {
        return sexp(int64_t{3});
      }
      case int64_t{17}:
      case int64_t{71}:
      case int64_t{79}:
      case int64_t{92}:
      case int64_t{140}:
      case int64_t{259}:
      {
        return sexp(int64_t{2});
      }
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{187}:
      case int64_t{120}:
      case int64_t{148}:
      case int64_t{246}:
      case int64_t{247}:
      {
        return sexp(int64_t{1}, int64_t{3});
      }
      case int64_t{196}:
      case int64_t{197}:
      case int64_t{210}:
      {
        return sexp(int64_t{3});
      }
      case int64_t{211}:
      {
        return sexp(int64_t{2});
      }
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{190}:
      case int64_t{248}:
      {
        return sexp(int64_t{2}, int64_t{3});
      }
      case int64_t{76}:
      case int64_t{145}:
      {
        return sexp(int64_t{2}, int64_t{3});
      }
      case int64_t{81}:
      case int64_t{82}:
      case int64_t{83}:
      case int64_t{85}:
      case int64_t{86}:
      case int64_t{87}:
      case int64_t{88}:
      case int64_t{89}:
      case int64_t{90}:
      case int64_t{91}:
      case int64_t{94}:
      case int64_t{95}:
      case int64_t{96}:
      case int64_t{97}:
      case int64_t{98}:
      case int64_t{99}:
      case int64_t{100}:
      case int64_t{101}:
      case int64_t{102}:
      case int64_t{106}:
      case int64_t{107}:
      case int64_t{108}:
      case int64_t{109}:
      case int64_t{110}:
      case int64_t{111}:
      case int64_t{112}:
      case int64_t{113}:
      case int64_t{114}:
      case int64_t{115}:
      case int64_t{116}:
      case int64_t{117}:
      case int64_t{118}:
      case int64_t{119}:
      case int64_t{121}:
      case int64_t{122}:
      case int64_t{123}:
      case int64_t{124}:
      case int64_t{125}:
      case int64_t{126}:
      case int64_t{127}:
      case int64_t{128}:
      case int64_t{129}:
      case int64_t{130}:
      case int64_t{131}:
      case int64_t{133}:
      case int64_t{134}:
      case int64_t{151}:
      case int64_t{152}:
      case int64_t{153}:
      case int64_t{154}:
      case int64_t{155}:
      case int64_t{156}:
      case int64_t{157}:
      case int64_t{158}:
      case int64_t{159}:
      case int64_t{160}:
      case int64_t{161}:
      case int64_t{162}:
      case int64_t{164}:
      case int64_t{165}:
      case int64_t{166}:
      case int64_t{167}:
      case int64_t{168}:
      case int64_t{169}:
      case int64_t{170}:
      case int64_t{171}:
      case int64_t{172}:
      case int64_t{173}:
      case int64_t{174}:
      case int64_t{175}:
      case int64_t{176}:
      case int64_t{179}:
      case int64_t{180}:
      case int64_t{181}:
      case int64_t{184}:
      case int64_t{185}:
      case int64_t{192}:
      case int64_t{193}:
      case int64_t{194}:
      case int64_t{195}:
      case int64_t{198}:
      case int64_t{199}:
      case int64_t{200}:
      case int64_t{201}:
      case int64_t{202}:
      case int64_t{203}:
      case int64_t{204}:
      case int64_t{205}:
      case int64_t{206}:
      case int64_t{208}:
      case int64_t{209}:
      case int64_t{212}:
      case int64_t{213}:
      case int64_t{214}:
      case int64_t{215}:
      case int64_t{216}:
      case int64_t{217}:
      case int64_t{218}:
      case int64_t{219}:
      case int64_t{220}:
      case int64_t{221}:
      case int64_t{222}:
      case int64_t{223}:
      case int64_t{224}:
      case int64_t{225}:
      case int64_t{226}:
      case int64_t{239}:
      case int64_t{240}:
      case int64_t{241}:
      case int64_t{242}:
      case int64_t{249}:
      case int64_t{250}:
      case int64_t{251}:
      case int64_t{252}:
      case int64_t{253}:
      case int64_t{254}:
      case int64_t{255}:
      case int64_t{256}:
      case int64_t{257}:
      case int64_t{258}:
      case int64_t{262}:
      case int64_t{264}:
      case int64_t{265}:
      case int64_t{268}:
      case int64_t{269}:
      case int64_t{270}:
      {
        return nullptr;
      }
      default: break;
    }
  }
  return al_sym("unk");
}

/// True when register r occupies one of the given operand positions of ins.
[[nodiscard]] AlVal xa_gcd_reg_at_p(auto ins, auto poss, auto r) {
  if (al_is_null(poss)) {
    return nullptr;
  } else if (al_equal(al_nth(al_head(poss), ins), r)) {
    return true;
  } else {
    return xa_gcd_reg_at_p(ins, al_tail(poss), r);
  }
}

/// Slot mask of the rbp-relative byte range [lo, lo+w) inside the GC area of an n-slot frame, or -1 when the range
/// touches the count header or straddles the GC area boundary (0 when it lies wholly outside the area).
[[nodiscard]] AlVal xa_gcd_range_mask(auto lo, auto w, auto n) {
  const auto hi = al_fx_add(lo, al_fx_sub(al_if((w < int64_t{1}), [&]() { return int64_t{1}; }, [&]() { return w; }), int64_t{1}));
  const auto gclo = al_fx_sub(int64_t{-8}, al_fx_mul(int64_t{8}, n));
  if (lo >= int64_t{0}) {
    return int64_t{0};
  } else if (hi < gclo) {
    return int64_t{0};
  } else if (hi >= int64_t{-8}) {
    return int64_t{-1};
  } else if (lo < gclo) {
    return int64_t{-1};
  } else {
    const auto ihi = al_shr(al_fx_sub(int64_t{-9}, lo), int64_t{3});
    const auto ilo = al_shr(al_fx_sub(int64_t{-9}, hi), int64_t{3});
    return (xa_gcd_lowmask(al_fx_add(ihi, int64_t{1})) & (xa_gcd_lowmask(ilo) ^ int64_t{-1}));
  }
}

/// True when ins may sit between a slot-address lea and the call that consumes it: a simple move/lea/store that
/// neither reads nor overwrites any pending staged-pointer register.
[[nodiscard]] AlVal xa_gcd_window_ok_p(auto ins, auto regs) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{4}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{70}:
      {
        return (!(xa_sys_memq(al_nth(int64_t{1}, ins), regs)));
      }
      case int64_t{1}:
      {
        return ((!(xa_sys_memq(al_nth(int64_t{1}, ins), regs))) &&
          (!(xa_sys_memq(al_nth(int64_t{2}, ins), regs))));
      }
      case int64_t{2}:
      case int64_t{14}:
      {
        return ((!(xa_sys_memq(al_nth(int64_t{1}, ins), regs))) &&
          (!(xa_sys_memq(al_nth(int64_t{2}, ins), regs))));
      }
      case int64_t{3}:
      {
        return ((!(xa_sys_memq(al_nth(int64_t{1}, ins), regs))) &&
          (!(xa_sys_memq(al_nth(int64_t{3}, ins), regs))));
      }
      case int64_t{142}:
      {
        return (!(xa_sys_memq(al_nth(int64_t{1}, ins), regs)));
      }
      default: break;
    }
  }
  return nullptr;
}

/// Caller-saved registers that may carry a staged-argument slot pointer into the call that consumes it.
[[nodiscard]] AlVal xa_gcd_scratch_reg_p(auto r) {
  return xa_sys_memq(
    r,
    sexp(
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{6},
      int64_t{7},
      int64_t{8},
      int64_t{9},
      int64_t{10},
      int64_t{11}
    )
  );
}

/// Jump tables emitted to the data section, as label -> list of target labels (data entries in forward order).
[[nodiscard]] AlVal xa_gcd_jtables(auto ds, auto cur, auto acc) {
  if (al_is_null(ds)) {
    return acc;
  } else if (al_head(al_head(ds)) == int64_t{0}) {
    return xa_gcd_jtables(al_tail(ds), al_nth(int64_t{1}, al_head(ds)), acc);
  } else if ((al_head(al_head(ds)) == int64_t{47}) && (!al_is_null(cur))) {
    return xa_gcd_jtables(
      al_tail(ds),
      cur,
      al_put(acc, cur, al_cons(al_nth(int64_t{1}, al_head(ds)), al_if(al_has(acc, cur), [&]() { return al_get(acc, cur); }, [&]() { return nullptr; })))
    );
  } else {
    return xa_gcd_jtables(al_tail(ds), nullptr, acc);
  }
}

/// Data entries a function added to the module data accumulator: the prefix of CUR before OLD, in forward order.
[[nodiscard]] AlVal xa_gcd_new_data(auto cur, auto old, auto acc) {
  if (al_is_null(cur) || al_eq(cur, old)) {
    return acc;
  } else {
    return xa_gcd_new_data(al_tail(cur), old, al_cons(al_head(cur), acc));
  }
}

/// Label pre-pass over the instruction chunks: (ids leas jmpr-p count), IDS numbering the function's labels 0, 1,
/// ... in order (map label -> id), LEAS the labels materialized by lea-rip, JMPR-P whether it has an indirect jump,
/// COUNT the number of label definitions (more than the size of IDS only if a label is defined twice).
[[nodiscard]] AlVal xa_gcd_label_ids(auto xs, auto chunks, auto k, auto ids, auto leas, auto jr) {
  if (al_is_null(xs)) {
    if (al_is_null(chunks)) {
      return al_list(ids, leas, jr, k);
    } else {
      return xa_gcd_label_ids(al_head(chunks), al_tail(chunks), k, ids, leas, jr);
    }
  } else if (al_eq(al_head(al_head(xs)), int64_t{0})) {
    return xa_gcd_label_ids(
      al_tail(xs),
      chunks,
      al_fx_add(k, int64_t{1}),
      al_put(ids, al_head(al_tail(al_head(xs))), k),
      leas,
      jr
    );
  } else if (al_eq(al_head(al_head(xs)), int64_t{15})) {
    return xa_gcd_label_ids(
      al_tail(xs),
      chunks,
      k,
      ids,
      al_cons(al_head(al_tail(al_tail(al_head(xs)))), leas),
      jr
    );
  } else if (al_eq(al_head(al_head(xs)), int64_t{60})) {
    return xa_gcd_label_ids(al_tail(xs), chunks, k, ids, leas, true);
  } else {
    return xa_gcd_label_ids(al_tail(xs), chunks, k, ids, leas, jr);
  }
}

/// Ids of the labels of a list that the function defines (address-taken code labels = possible landing pads).
[[nodiscard]] AlVal xa_gcd_local_ids(auto ls, auto ids, auto acc) {
  if (al_is_null(ls)) {
    return acc;
  } else if (al_has(ids, al_head(ls)) && (!(xa_sys_memq(al_get(ids, al_head(ls)), acc)))) {
    return xa_gcd_local_ids(al_tail(ls), ids, al_cons(al_get(ids, al_head(ls)), acc));
  } else {
    return xa_gcd_local_ids(al_tail(ls), ids, acc);
  }
}

/// True when ins may disturb a jump-table dispatch register rb between its table load and the jmp-r: control flow,
/// an opcode the pass does not model, or any use of rb as a register operand or memory base.
[[nodiscard]] AlVal xa_gcd_jt_touch_p(auto ins, auto rb) {
  const auto op = al_head(ins);
  const auto rp = xa_gcd_regpos(op);
  const auto mo = xa_gcd_memop(ins);
  return al_or(
    xa_sys_memq(
      op,
      sexp(
        int64_t{0},
        int64_t{5},
        int64_t{6},
        int64_t{7},
        int64_t{8},
        int64_t{9},
        int64_t{21},
        int64_t{46},
        int64_t{47},
        int64_t{48},
        int64_t{49},
        int64_t{59},
        int64_t{60}
      )
    ),
    [&]() -> AlVal {
      return al_or(
        al_eq(rp, al_sym("unk")),
        [&]() -> AlVal {
          return al_or(
            xa_gcd_reg_at_p(ins, rp, rb),
            [&]() -> AlVal {
              return ((!al_is_null(mo)) && al_equal(al_head(mo), rb));
            }
          );
        }
      );
    }
  );
}

/// True when the instructions after a table load, up to K of them, reach the jmp-r JINS itself without disturbing rb.
[[nodiscard]] AlVal xa_gcd_jt_gap_ok_p(auto xs, auto jins, auto rb, auto k) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_eq(al_head(xs), jins)) {
    return true;
  } else if ((k <= int64_t{0}) || al_truthy(xa_gcd_jt_touch_p(al_head(xs), rb))) {
    return nullptr;
  } else {
    return xa_gcd_jt_gap_ok_p(al_tail(xs), jins, rb, al_fx_sub(k, int64_t{1}));
  }
}

/// True when TAIL (the instruction list from a lea-rip of a jump table) is exactly a dispatch through it ending at the
/// jmp-r JINS: lea-rip rA, table; mov rB, [rA + idx*8]; up to two instructions that leave rB alone; jmp-r rB.
[[nodiscard]] AlVal xa_gcd_jt_match_p(auto tail, auto jins) {
  const auto lea = al_head(tail);
  const auto ld = al_if(al_is_pair(al_tail(tail)), [&]() { return al_head(al_tail(tail)); }, [&]() { return nullptr; });
  return al_and(
    al_is_pair(ld),
    [&]() -> AlVal {
      return al_and(
        al_eq(al_head(lea), int64_t{15}),
        [&]() -> AlVal {
          return al_and(
            al_eq(al_head(ld), int64_t{44}),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_nth(int64_t{2}, ld), al_nth(int64_t{1}, lea)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_nth(int64_t{1}, ld), al_nth(int64_t{1}, jins)),
                    [&]() -> AlVal {
                      return xa_gcd_jt_gap_ok_p(al_tail(al_tail(tail)), jins, al_nth(int64_t{1}, jins), int64_t{2});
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

/// Ids of a jump table's targets, or 'all when a target is not a label of this function.
[[nodiscard]] AlVal xa_gcd_table_ids(auto ls, auto ids, auto acc) {
  if (al_is_null(ls)) {
    return acc;
  } else if (al_has(ids, al_head(ls))) {
    return xa_gcd_table_ids(al_tail(ls), ids, al_cons(al_get(ids, al_head(ls)), acc));
  } else {
    return al_sym("all");
  }
}

/// Flush the pending GC slot effects as an event.
[[nodiscard]] AlVal xa_gcd_flush(auto gen, auto kill, auto evs) {
  if ((gen == int64_t{0}) && (kill == int64_t{0})) {
    return evs;
  } else {
    return al_cons(std::vector<AlVal>{int64_t{0}, gen, kill}, evs);
  }
}

/// Effect of an rbp-based memory operand (base disp width kind) or 'bail: (gen kill st).
[[nodiscard]] AlVal xa_gcd_fwd_rbp(auto ins, auto i, auto mo, auto gen, auto kill, auto st) {
  const auto m = xa_gcd_range_mask(al_nth(int64_t{1}, mo), al_nth(int64_t{2}, mo), al_at_c<2>(st));
  const auto knd = al_nth(int64_t{3}, mo);
  const auto pregs = al_at_c<5>(st);
  if (al_truthy(al_at_c<4>(st))) {
    return al_sym("bail");
  } else if (knd == int64_t{5}) {
    return al_sym("bail");
  } else if (m < int64_t{0}) {
    return al_sym("bail");
  } else if (m == int64_t{0}) {
    return al_list(gen, kill, st);
  } else if ((!al_is_null(pregs)) && (!(knd == int64_t{4}))) {
    return al_sym("bail");
  } else if (knd == int64_t{0}) {
    return al_list((gen | (m & (kill ^ int64_t{-1}))), kill, st);
  } else if ((knd == int64_t{1}) &&
    ((al_nth(int64_t{1}, mo) & int64_t{7}) == int64_t{0}) &&
    (m == (m & al_fx_sub(int64_t{0}, m)))) {
    return al_list(gen, (kill | m), st);
  } else if ((knd == int64_t{4}) &&
    al_truthy(xa_gcd_scratch_reg_p(al_nth(int64_t{1}, ins))) &&
    (!(xa_sys_memq(al_nth(int64_t{1}, ins), pregs)))) {
    return al_list(
      gen,
      kill,
      al_put(al_put(al_if(al_is_null(pregs), [&]() { return al_put(st, int64_t{11}, i); }, [&]() { return st; }), int64_t{5}, al_cons(al_nth(int64_t{1}, ins), pregs)), int64_t{6}, (al_at_c<6>(st) | xa_gcd_lowmask(xa_gcd_hibit(m, int64_t{0}))))
    );
  } else {
    return al_sym("bail");
  }
}

/// Effect of any other instruction (register operands, memory operands, lea-rip) or 'bail: (gen kill st).
[[nodiscard]] AlVal xa_gcd_fwd_mem(auto ins, auto i, auto gen, auto kill, auto st) {
  const auto rp = xa_gcd_regpos(al_head(ins));
  const auto pregs = al_at_c<5>(st);
  if (al_eq(rp, al_sym("unk"))) {
    return al_sym("bail");
  } else if (al_truthy(xa_gcd_reg_at_p(ins, rp, int64_t{5}))) {
    return al_sym("bail");
  } else if ((!al_is_null(pregs)) && (!(al_truthy(xa_gcd_window_ok_p(ins, pregs))))) {
    return al_sym("bail");
  } else if (al_eq(al_head(ins), int64_t{15})) {
    return al_list(gen, kill, al_put(st, int64_t{7}, al_nth(int64_t{2}, ins)));
  } else {
    const auto mo = xa_gcd_memop(ins);
    if (al_is_null(mo)) {
      return al_list(gen, kill, st);
    } else if (al_eq(al_head(mo), int64_t{4})) {
      if ((al_nth(int64_t{3}, mo) == int64_t{4}) && al_truthy(al_at_c<4>(st))) {
        return al_list(gen, kill, st);
      } else {
        return al_sym("bail");
      }
    } else if (al_eq(al_head(mo), int64_t{5})) {
      return xa_gcd_fwd_rbp(ins, i, mo, gen, kill, st);
    } else {
      return al_list(gen, kill, st);
    }
  }
}

/// Generic forward step through xa-gcd-fwd-mem.
[[nodiscard]] AlVal xa_gcd_fwd_gen(auto xs, auto i, auto gen, auto kill, auto evs, auto st) {
  const auto r = xa_gcd_fwd_mem(al_head(xs), i, gen, kill, st);
  if (al_eq(r, al_sym("bail"))) {
    return al_sym("bail");
  } else if (al_eq(al_head(al_head(xs)), int64_t{15})) {
    return xa_gcd_fwd(
      al_tail(xs),
      al_fx_add(i, int64_t{1}),
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      evs,
      al_put(al_nth(int64_t{2}, r), int64_t{8}, xs)
    );
  } else {
    return xa_gcd_fwd(
      al_tail(xs),
      al_fx_add(i, int64_t{1}),
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      evs,
      al_nth(int64_t{2}, r)
    );
  }
}

/// Close a block at an exit: flush, emit the exit event and leave frame-dead mode (no staged pointer may be pending).
[[nodiscard]] AlVal xa_gcd_fwd_exit(auto xs, auto i, auto gen, auto kill, auto evs, auto st) {
  if (!al_is_null(al_at_c<5>(st))) {
    return al_sym("bail");
  } else {
    return xa_gcd_fwd(
      al_tail(xs),
      al_fx_add(i, int64_t{1}),
      int64_t{0},
      int64_t{0},
      al_cons(std::vector<AlVal>{int64_t{4}}, xa_gcd_flush(gen, kill, evs)),
      al_if(al_truthy(al_at_c<4>(st)), [&]() { return al_put(st, int64_t{4}, nullptr); }, [&]() { return st; })
    );
  }
}

/// Forward validation pass over the instruction chunks: checks every rbp use, records GC slot effects, labels,
/// branches, calls and exits as reversed events. Returns (events . instruction-count) or 'bail. Code after the
/// epilogue's mov rsp, rbp may only pop rbp, use non-rbp operands and leave the function.
[[nodiscard]] AlVal xa_gcd_fwd(auto xs, auto i, auto gen, auto kill, auto evs, auto st) {
  if (al_is_null(xs)) {
    const auto more = al_at_c<9>(st);
    if (!al_is_null(more)) {
      return xa_gcd_fwd(al_head(more), i, gen, kill, evs, al_put(st, int64_t{9}, al_tail(more)));
    } else if ((!al_is_null(al_at_c<5>(st))) || al_truthy(al_at_c<4>(st))) {
      return al_sym("bail");
    } else {
      return al_cons(xa_gcd_flush(gen, kill, evs), i);
    }
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{10}:
        case int64_t{11}:
        case int64_t{12}:
        case int64_t{13}:
        case int64_t{31}:
        case int64_t{32}:
        case int64_t{33}:
        case int64_t{34}:
        case int64_t{35}:
        case int64_t{36}:
        case int64_t{4}:
        case int64_t{61}:
        case int64_t{62}:
        case int64_t{63}:
        case int64_t{64}:
        case int64_t{65}:
        case int64_t{66}:
        case int64_t{238}:
        case int64_t{57}:
        case int64_t{58}:
        case int64_t{67}:
        case int64_t{18}:
        case int64_t{20}:
        case int64_t{70}:
        case int64_t{137}:
        case int64_t{183}:
        case int64_t{138}:
        case int64_t{207}:
        case int64_t{266}:
        {
          if (al_eq(al_head(al_tail(ins)), int64_t{5}) || (!al_is_null(al_at_c<5>(st)))) {
            return xa_gcd_fwd_gen(xs, i, gen, kill, evs, st);
          } else {
            return xa_gcd_fwd(al_tail(xs), al_fx_add(i, int64_t{1}), gen, kill, evs, st);
          }
        }
        case int64_t{22}:
        case int64_t{23}:
        case int64_t{24}:
        case int64_t{25}:
        case int64_t{26}:
        case int64_t{27}:
        case int64_t{28}:
        case int64_t{29}:
        case int64_t{30}:
        case int64_t{37}:
        case int64_t{56}:
        case int64_t{69}:
        case int64_t{77}:
        case int64_t{78}:
        case int64_t{189}:
        case int64_t{139}:
        case int64_t{163}:
        case int64_t{263}:
        {
          if (al_eq(al_head(al_tail(ins)), int64_t{5}) ||
            al_eq(al_head(al_tail(al_tail(ins))), int64_t{5}) ||
            (!al_is_null(al_at_c<5>(st)))) {
            return xa_gcd_fwd_gen(xs, i, gen, kill, evs, st);
          } else {
            return xa_gcd_fwd(al_tail(xs), al_fx_add(i, int64_t{1}), gen, kill, evs, st);
          }
        }
        case int64_t{2}:
        {
          const auto b = al_head(al_tail(al_tail(ins)));
          if (al_eq(b, int64_t{5}) &&
            al_is_null(al_at_c<5>(st)) &&
            (!al_truthy(al_at_c<4>(st))) &&
            (!(al_eq(al_head(al_tail(ins)), int64_t{5})))) {
            const auto m = xa_gcd_range_mask(al_nth(int64_t{3}, ins), int64_t{8}, al_at_c<2>(st));
            if (m == int64_t{0}) {
              return xa_gcd_fwd(al_tail(xs), al_fx_add(i, int64_t{1}), gen, kill, evs, st);
            } else if (m > int64_t{0}) {
              return xa_gcd_fwd(
                al_tail(xs),
                al_fx_add(i, int64_t{1}),
                (gen | (m & (kill ^ int64_t{-1}))),
                kill,
                evs,
                st
              );
            } else {
              return al_sym("bail");
            }
          } else if (al_eq(b, int64_t{5}) ||
            al_eq(b, int64_t{4}) ||
            al_eq(al_head(al_tail(ins)), int64_t{5}) ||
            (!al_is_null(al_at_c<5>(st)))) {
            return xa_gcd_fwd_gen(xs, i, gen, kill, evs, st);
          } else {
            return xa_gcd_fwd(al_tail(xs), al_fx_add(i, int64_t{1}), gen, kill, evs, st);
          }
        }
        case int64_t{3}:
        {
          const auto b = al_head(al_tail(ins));
          if (al_eq(b, int64_t{5}) &&
            al_is_null(al_at_c<5>(st)) &&
            (!al_truthy(al_at_c<4>(st))) &&
            (!(al_eq(al_nth(int64_t{3}, ins), int64_t{5})))) {
            const auto m = xa_gcd_range_mask(al_nth(int64_t{2}, ins), int64_t{8}, al_at_c<2>(st));
            if (m == int64_t{0}) {
              return xa_gcd_fwd(al_tail(xs), al_fx_add(i, int64_t{1}), gen, kill, evs, st);
            } else if ((m > int64_t{0}) && ((al_nth(int64_t{2}, ins) & int64_t{7}) == int64_t{0})) {
              return xa_gcd_fwd(al_tail(xs), al_fx_add(i, int64_t{1}), gen, (kill | m), evs, st);
            } else {
              return al_sym("bail");
            }
          } else if (al_eq(b, int64_t{5}) ||
            al_eq(b, int64_t{4}) ||
            al_eq(al_nth(int64_t{3}, ins), int64_t{5}) ||
            (!al_is_null(al_at_c<5>(st)))) {
            return xa_gcd_fwd_gen(xs, i, gen, kill, evs, st);
          } else {
            return xa_gcd_fwd(al_tail(xs), al_fx_add(i, int64_t{1}), gen, kill, evs, st);
          }
        }
        case int64_t{0}:
        {
          if (al_truthy(al_at_c<4>(st)) || (!al_is_null(al_at_c<5>(st)))) {
            return al_sym("bail");
          } else {
            return xa_gcd_fwd(
              al_tail(xs),
              al_fx_add(i, int64_t{1}),
              int64_t{0},
              int64_t{0},
              al_cons(std::vector<AlVal>{int64_t{1}, al_get(al_at_c<0>(st), al_head(al_tail(ins))), i}, xa_gcd_flush(gen, kill, evs)),
              st
            );
          }
        }
        case int64_t{5}:
        case int64_t{6}:
        {
          const auto id = al_get(al_at_c<0>(st), al_nth(int64_t{2}, ins));
          if (al_truthy(al_at_c<4>(st)) || (!al_is_null(al_at_c<5>(st)))) {
            return al_sym("bail");
          } else if (!al_is_null(id)) {
            return xa_gcd_fwd(
              al_tail(xs),
              al_fx_add(i, int64_t{1}),
              int64_t{0},
              int64_t{0},
              al_cons(std::vector<AlVal>{int64_t{2}, id, i}, xa_gcd_flush(gen, kill, evs)),
              st
            );
          } else if (al_truthy(al_at_c<1>(st))) {
            return xa_gcd_fwd(
              al_tail(xs),
              al_fx_add(i, int64_t{1}),
              int64_t{0},
              int64_t{0},
              al_cons(std::vector<AlVal>{int64_t{7}, i, int64_t{0}}, xa_gcd_flush(gen, kill, evs)),
              st
            );
          } else {
            return xa_gcd_fwd(
              al_tail(xs),
              al_fx_add(i, int64_t{1}),
              int64_t{0},
              int64_t{0},
              al_cons(std::vector<AlVal>{int64_t{8}}, xa_gcd_flush(gen, kill, evs)),
              st
            );
          }
        }
        case int64_t{7}:
        case int64_t{8}:
        {
          const auto id = al_get(al_at_c<0>(st), al_head(al_tail(ins)));
          if (!al_is_null(al_at_c<5>(st))) {
            return al_sym("bail");
          } else if (!al_is_null(id)) {
            if (al_truthy(al_at_c<4>(st))) {
              return al_sym("bail");
            } else {
              return xa_gcd_fwd(
                al_tail(xs),
                al_fx_add(i, int64_t{1}),
                int64_t{0},
                int64_t{0},
                al_cons(std::vector<AlVal>{int64_t{3}, id, i}, xa_gcd_flush(gen, kill, evs)),
                st
              );
            }
          } else if (al_truthy(al_at_c<1>(st)) && (!al_truthy(al_at_c<4>(st)))) {
            return xa_gcd_fwd(
              al_tail(xs),
              al_fx_add(i, int64_t{1}),
              int64_t{0},
              int64_t{0},
              al_cons(std::vector<AlVal>{int64_t{4}}, al_cons(std::vector<AlVal>{int64_t{7}, i, int64_t{1}}, xa_gcd_flush(gen, kill, evs))),
              st
            );
          } else {
            return xa_gcd_fwd_exit(xs, i, gen, kill, evs, st);
          }
        }
        case int64_t{60}:
        {
          if ((!al_is_null(al_at_c<5>(st))) || al_eq(al_head(al_tail(ins)), int64_t{5})) {
            return al_sym("bail");
          } else if (al_truthy(al_at_c<4>(st))) {
            return xa_gcd_fwd_exit(xs, i, gen, kill, evs, st);
          } else {
            const auto tl = al_at_c<7>(st);
            const auto jt = al_at_c<10>(st);
            const auto tids = [&]() -> AlVal {
              if ((!al_is_null(tl)) &&
                al_is_pair(al_at_c<8>(st)) &&
                al_has(jt, tl) &&
                al_truthy(xa_gcd_jt_match_p(al_at_c<8>(st), ins))) {
                return xa_gcd_table_ids(al_get(jt, tl), al_at_c<0>(st), nullptr);
              } else {
                return al_sym("all");
              }
            }();
            return xa_gcd_fwd(
              al_tail(xs),
              al_fx_add(i, int64_t{1}),
              int64_t{0},
              int64_t{0},
              al_cons(std::vector<AlVal>{int64_t{5}, tids, i}, xa_gcd_flush(gen, kill, evs)),
              st
            );
          }
        }
        case int64_t{9}:
        case int64_t{59}:
        {
          if (al_truthy(al_at_c<4>(st))) {
            return al_sym("bail");
          } else if (al_eq(op, int64_t{59}) && al_eq(al_head(al_tail(ins)), int64_t{5})) {
            return al_sym("bail");
          } else {
            const auto sp = ((al_eq(op, int64_t{9}) && al_has(al_at_c<3>(st), al_head(al_tail(ins)))) ? int64_t{2} : int64_t{1});
            return xa_gcd_fwd(
              al_tail(xs),
              al_fx_add(i, int64_t{1}),
              int64_t{0},
              int64_t{0},
              al_cons(std::vector<AlVal>{
                int64_t{6},
                i,
                al_at_c<6>(st),
                sp,
                al_if(al_is_null(al_at_c<5>(st)), [&]() { return i; }, [&]() { return al_at_c<11>(st); }),
              }, xa_gcd_flush(gen, kill, evs)),
              al_if(al_is_null(al_at_c<5>(st)), [&]() { return st; }, [&]() { return al_put(al_put(st, int64_t{5}, nullptr), int64_t{6}, int64_t{0}); })
            );
          }
        }
        case int64_t{21}:
        {
          if (al_truthy(al_at_c<4>(st))) {
            return xa_gcd_fwd_exit(xs, i, gen, kill, evs, st);
          } else {
            return al_sym("bail");
          }
        }
        case int64_t{46}:
        case int64_t{47}:
        case int64_t{48}:
        case int64_t{49}:
        {
          if (al_truthy(al_at_c<4>(st))) {
            return al_sym("bail");
          } else {
            return xa_gcd_fwd_exit(xs, i, gen, kill, evs, st);
          }
        }
        case int64_t{1}:
        {
          if (al_eq(al_head(al_tail(ins)), int64_t{4}) &&
            al_eq(al_head(al_tail(al_tail(ins))), int64_t{5})) {
            if (al_truthy(al_at_c<4>(st)) || (!al_is_null(al_at_c<5>(st)))) {
              return al_sym("bail");
            } else {
              return xa_gcd_fwd(
                al_tail(xs),
                al_fx_add(i, int64_t{1}),
                int64_t{0},
                int64_t{0},
                al_cons(std::vector<AlVal>{int64_t{4}}, xa_gcd_flush(gen, kill, evs)),
                al_put(st, int64_t{4}, true)
              );
            }
          } else if (al_eq(al_head(al_tail(ins)), int64_t{5}) ||
            al_eq(al_head(al_tail(al_tail(ins))), int64_t{5}) ||
            (!al_is_null(al_at_c<5>(st)))) {
            return xa_gcd_fwd_gen(xs, i, gen, kill, evs, st);
          } else {
            return xa_gcd_fwd(al_tail(xs), al_fx_add(i, int64_t{1}), gen, kill, evs, st);
          }
        }
        case int64_t{19}:
        {
          if (al_eq(al_head(al_tail(ins)), int64_t{5})) {
            if (al_truthy(al_at_c<4>(st))) {
              return xa_gcd_fwd(al_tail(xs), al_fx_add(i, int64_t{1}), gen, kill, evs, st);
            } else {
              return al_sym("bail");
            }
          } else {
            return xa_gcd_fwd_gen(xs, i, gen, kill, evs, st);
          }
        }
        default: break;
      }
    }
    return xa_gcd_fwd_gen(xs, i, gen, kill, evs, st);
  }
}

/// Live-in of label id t while walking backward: this pass's value when the label was already visited and is
/// near (CUR lists the visited labels k, k+1, ... in order), else -1 - (the previous pass's value), flagging staleness.
[[nodiscard]] AlVal xa_gcd_lv(auto t1, auto k, auto cur, auto old) {
  const auto d = al_fx_sub(t1, k);
  if ((d >= int64_t{0}) && (d < int64_t{48})) {
    return al_nth(d, cur);
  } else {
    return al_fx_sub(int64_t{-1}, al_vec_ref(old, t1));
  }
}

/// Union of the live-ins of a list of label ids as (mask . stale-p).
[[nodiscard]] AlVal xa_gcd_lv_union(auto ts, auto k, auto cur, auto old, auto acc, auto stale) {
  if (al_is_null(ts)) {
    return al_cons(acc, stale);
  } else {
    const auto v = xa_gcd_lv(al_head(ts), k, cur, old);
    if (v < int64_t{0}) {
      return xa_gcd_lv_union(al_tail(ts), k, cur, old, (acc | al_fx_sub(int64_t{-1}, v)), true);
    } else {
      return xa_gcd_lv_union(al_tail(ts), k, cur, old, (acc | v), stale);
    }
  }
}

/// List of label ids 0..n-1.
[[nodiscard]] AlVal xa_gcd_iota(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_gcd_iota(al_fx_sub(n, int64_t{1}), al_cons(al_fx_sub(n, int64_t{1}), acc));
  }
}

/// Backward state vector: 0 old (previous pass values), 1 handler ids, 2 n labels, 3 changed-p, 4 stale-p.
/// One backward liveness pass over the reversed events. LIVE is the GC slot set live at the current point, K the id
/// of the nearest following label (its block region), CUR this pass's label values. Records every GC safepoint as
/// (vec idx live-after region ins) in program order, INS the index its count store goes before. Returns (vec cur entry-live records changed-p stale-p).
[[nodiscard]] AlVal xa_gcd_bwd(auto evs, auto live, auto k, auto cur, auto recs, auto bs) {
  if (al_is_null(evs)) {
    return std::vector<AlVal>{cur, live, recs, al_at_c<3>(bs), al_at_c<4>(bs)};
  } else {
    const auto e = al_head(evs);
    const auto tag = al_at_c<0>(e);
    const auto xar_case_k = tag;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          return xa_gcd_bwd(
            al_tail(evs),
            (al_at_c<1>(e) | (live & (al_at_c<2>(e) ^ int64_t{-1}))),
            k,
            cur,
            recs,
            bs
          );
        }
        case int64_t{1}:
        {
          const auto id = al_at_c<1>(e);
          return xa_gcd_bwd(
            al_tail(evs),
            live,
            id,
            al_cons(live, cur),
            recs,
            al_if((al_truthy(al_at_c<3>(bs)) || (live == al_vec_ref(al_at_c<0>(bs), id))), [&]() { return bs; }, [&]() { return al_put(bs, int64_t{3}, true); })
          );
        }
        case int64_t{2}:
        case int64_t{3}:
        {
          const auto v = xa_gcd_lv(al_at_c<1>(e), k, cur, al_at_c<0>(bs));
          return xa_gcd_bwd(
            al_tail(evs),
            (al_if((tag == int64_t{2}), [&]() { return live; }, [&]() { return int64_t{0}; }) | al_if((v < int64_t{0}), [&]() { return al_fx_sub(int64_t{-1}, v); }, [&]() { return v; })),
            k,
            cur,
            recs,
            al_if(((v < int64_t{0}) && (!al_truthy(al_at_c<4>(bs)))), [&]() { return al_put(bs, int64_t{4}, true); }, [&]() { return bs; })
          );
        }
        case int64_t{4}:
        {
          return xa_gcd_bwd(al_tail(evs), int64_t{0}, k, cur, recs, bs);
        }
        case int64_t{5}:
        {
          const auto u = xa_gcd_lv_union(
            al_if(al_eq(al_at_c<1>(e), al_sym("all")), [&]() { return xa_gcd_iota(al_at_c<2>(bs), nullptr); }, [&]() { return al_at_c<1>(e); }),
            k,
            cur,
            al_at_c<0>(bs),
            int64_t{0},
            nullptr
          );
          return xa_gcd_bwd(
            al_tail(evs),
            al_head(u),
            k,
            cur,
            recs,
            al_if((al_truthy(al_tail(u)) && (!al_truthy(al_at_c<4>(bs)))), [&]() { return al_put(bs, int64_t{4}, true); }, [&]() { return bs; })
          );
        }
        case int64_t{6}:
        {
          const auto hu = al_if(al_is_null(al_at_c<1>(bs)), [&]() { return al_cons(int64_t{0}, nullptr); }, [&]() { return xa_gcd_lv_union(al_at_c<1>(bs), k, cur, al_at_c<0>(bs), int64_t{0}, nullptr); });
          const auto la = ((live | al_at_c<2>(e)) | al_head(hu));
          const auto bs1 = al_if((al_truthy(al_tail(hu)) && (!al_truthy(al_at_c<4>(bs)))), [&]() { return al_put(bs, int64_t{4}, true); }, [&]() { return bs; });
          return xa_gcd_bwd(
            al_tail(evs),
            la,
            k,
            cur,
            al_if(al_eq(al_at_c<3>(e), int64_t{1}), [&]() { return al_cons(std::vector<AlVal>{al_at_c<1>(e), la, k, al_at_c<4>(e)}, recs); }, [&]() { return recs; }),
            bs1
          );
        }
        case int64_t{7}:
        {
          const auto hu = xa_gcd_lv_union(al_at_c<1>(bs), k, cur, al_at_c<0>(bs), int64_t{0}, nullptr);
          const auto la = (al_if(al_eq(al_at_c<2>(e), int64_t{0}), [&]() { return live; }, [&]() { return int64_t{0}; }) | al_head(hu));
          const auto bs1 = al_if((al_truthy(al_tail(hu)) && (!al_truthy(al_at_c<4>(bs)))), [&]() { return al_put(bs, int64_t{4}, true); }, [&]() { return bs; });
          return xa_gcd_bwd(
            al_tail(evs),
            la,
            k,
            cur,
            al_cons(std::vector<AlVal>{al_at_c<1>(e), la, k, al_at_c<1>(e)}, recs),
            bs1
          );
        }
        default: break;
      }
    }
    return xa_gcd_bwd(al_tail(evs), live, k, cur, recs, bs);
  }
}

/// Iterate backward passes to a fixed point; returns (entry-live . records) or nil after 40 passes.
[[nodiscard]] AlVal xa_gcd_solve(auto evs, auto nl, auto hids, auto old, auto n) {
  if (n > int64_t{40}) {
    return nullptr;
  } else {
    const auto r = xa_gcd_bwd(
      evs,
      int64_t{0},
      nl,
      nullptr,
      nullptr,
      std::vector<AlVal>{old, hids, nl, nullptr, nullptr}
    );
    if (al_truthy(al_at_c<3>(r)) && al_truthy(al_at_c<4>(r))) {
      return xa_gcd_solve(evs, nl, hids, al_vec_from_list(al_at_c<0>(r)), al_fx_add(n, int64_t{1}));
    } else {
      return al_cons(al_at_c<1>(r), al_at_c<2>(r));
    }
  }
}

/// List of k zeros.
[[nodiscard]] AlVal xa_gcd_zeros(auto k, auto acc) {
  if (k <= int64_t{0}) {
    return acc;
  } else {
    return xa_gcd_zeros(al_fx_sub(k, int64_t{1}), al_cons(int64_t{0}, acc));
  }
}

/// Mask of GC slots unconditionally written (and never read before written) in the entry straight-line prefix
/// before the first label, branch, exit, or safepoint. `evs` is in reverse program order, so the entry prefix
/// is the final contiguous run of tag-0 `(vec 0 gen kill)` events.
[[nodiscard]] AlVal xa_gcd_entry_kill(auto evs, auto gen, auto kill) {
  if (al_is_null(evs)) {
    return (kill & (gen ^ int64_t{-1}));
  } else {
    const auto e = al_head(evs);
    if (al_at_c<0>(e) == int64_t{0}) {
      return xa_gcd_entry_kill(
        al_tail(evs),
        (al_at_c<1>(e) | (gen & (al_at_c<2>(e) ^ int64_t{-1}))),
        (kill | al_at_c<2>(e))
      );
    } else {
      return xa_gcd_entry_kill(al_tail(evs), int64_t{0}, int64_t{0});
    }
  }
}

/// Decide the count stores over the GC safepoint records in program order. BASE here is the count floor F: the
/// count in [rbp-8] never drops below it and slots below it stay valid (filled by the prologue or entry prefix, always
/// scanned). The count known to be in [rbp-8] is F at every block region start (label) and the stored need after each
/// store; a safepoint whose live slots reach past it stores its need (F or one past its highest live slot) after
/// nil-filling every dead slot between `l1` and `nd` (slots < `l1` were already scanned at every earlier safepoint in
/// this straight-line region, while slots >= `l1` may hold stale pointers from an earlier GC and must be nil-filled).
[[nodiscard]] AlVal xa_gcd_decide(auto recs, auto l, auto rg, auto base, auto acc) {
  if (al_is_null(recs)) {
    return al_reverse(acc);
  } else {
    const auto rc = al_head(recs);
    const auto l1 = al_if(al_eq(al_at_c<2>(rc), rg), [&]() { return l; }, [&]() { return base; });
    const auto le = al_at_c<1>(rc);
    const auto h = xa_gcd_hibit(le, int64_t{0});
    const auto nd = al_if((h > base), [&]() { return h; }, [&]() { return base; });
    if (l1 >= nd) {
      return xa_gcd_decide(al_tail(recs), l1, al_at_c<2>(rc), base, acc);
    } else {
      return xa_gcd_decide(
        al_tail(recs),
        nd,
        al_at_c<2>(rc),
        base,
        al_cons(al_list(
          al_at_c<3>(rc),
          (xa_gcd_lowmask(nd) & ((le | xa_gcd_lowmask(l1)) ^ int64_t{-1})),
          nd
        ), acc)
      );
    }
  }
}

/// Prepend nil stores for every slot in mask m (slot i lives at [rbp-16-8i]) onto a reversed accumulator.
[[nodiscard]] AlVal xa_gcd_emit_fills(auto m, auto i, auto acc) {
  if (m == int64_t{0}) {
    return acc;
  } else if ((m & int64_t{1}) == int64_t{1}) {
    return xa_gcd_emit_fills(
      al_shr(m, int64_t{1}),
      al_fx_add(i, int64_t{1}),
      al_cons(al_list(
        int64_t{142},
        int64_t{5},
        al_fx_sub(int64_t{-16}, al_fx_mul(int64_t{8}, i)),
        int64_t{7}
      ), acc)
    );
  } else {
    return xa_gcd_emit_fills(al_shr(m, int64_t{1}), al_fx_add(i, int64_t{1}), acc);
  }
}

/// Instruction indices of the labels, in id order (label events arrive in reverse program order, highest id first).
[[nodiscard]] AlVal xa_gcd_label_pos(auto evs, auto acc) {
  if (al_is_null(evs)) {
    return acc;
  } else if (al_eq(al_at_c<0>(al_head(evs)), int64_t{1})) {
    return xa_gcd_label_pos(al_tail(evs), al_cons(al_at_c<2>(al_head(evs)), acc));
  } else {
    return xa_gcd_label_pos(al_tail(evs), acc);
  }
}

/// Smallest index among label ids TS whose position is at or before instruction i, or -1.
[[nodiscard]] AlVal xa_gcd_min_back(auto ts, auto pos, auto i, auto acc) {
  if (al_is_null(ts)) {
    return acc;
  } else {
    const auto q = al_vec_ref(pos, al_head(ts));
    return xa_gcd_min_back(
      al_tail(ts),
      pos,
      i,
      al_if(((q <= i) && ((acc < int64_t{0}) || (q < acc))), [&]() { return q; }, [&]() { return acc; })
    );
  }
}

/// Back-edge intervals (start . end) of the event CFG: a local jump, jump-table jump (any label for 'all) or, with
/// landing pads HIDS, a safepoint that may reach a label at or before it closes a possible cycle [start, end].
[[nodiscard]] AlVal xa_gcd_back_edges(auto evs, auto pos, auto hids, auto all, auto acc) {
  if (al_is_null(evs)) {
    return acc;
  } else {
    const auto e = al_head(evs);
    const auto tag = al_at_c<0>(e);
    const auto b = [&]() -> AlVal {
      const auto xar_case_k = tag;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{2}:
          case int64_t{3}:
          {
            if (al_vec_ref(pos, al_at_c<1>(e)) <= al_at_c<2>(e)) {
              return al_vec_ref(pos, al_at_c<1>(e));
            } else {
              return int64_t{-1};
            }
          }
          case int64_t{5}:
          {
            return xa_gcd_min_back(
              al_if(al_eq(al_at_c<1>(e), al_sym("all")), [&]() { return all; }, [&]() { return al_at_c<1>(e); }),
              pos,
              al_at_c<2>(e),
              int64_t{-1}
            );
          }
          case int64_t{6}:
          case int64_t{7}:
          {
            if (al_is_null(hids)) {
              return int64_t{-1};
            } else {
              return xa_gcd_min_back(hids, pos, al_at_c<1>(e), int64_t{-1});
            }
          }
          default: break;
        }
      }
      return int64_t{-1};
    }();
    return xa_gcd_back_edges(
      al_tail(evs),
      pos,
      hids,
      all,
      al_if((b < int64_t{0}), [&]() { return acc; }, [&]() { return al_cons(al_cons(b, al_if((tag >= int64_t{6}), [&]() { return al_at_c<1>(e); }, [&]() { return al_at_c<2>(e); })), acc); })
    );
  }
}

/// True when position q starts a back-edge interval closed from hot code (before COLD): a loop head label. Jumps
/// from the out-of-line slow paths back into the body are returns from rare paths, not loops.
[[nodiscard]] AlVal xa_gcd_loop_head_p(auto q, auto ivs, auto cold) {
  if (al_is_null(ivs)) {
    return nullptr;
  } else if ((al_head(al_head(ivs)) == q) && (al_tail(al_head(ivs)) < cold)) {
    return true;
  } else {
    return xa_gcd_loop_head_p(q, al_tail(ivs), cold);
  }
}

/// Largest count needed by a hot GC safepoint record (before instruction COLD) in a loop head's block region (the
/// label opening its region is a back-edge target, so it runs on every iteration that passes the head), at least M.
/// Those needs become the count floor set once by the prologue instead of count stores repeated per iteration;
/// safepoints elsewhere in a loop (one arm of a dispatch, slow paths) keep count stores on their own paths.
[[nodiscard]] AlVal xa_gcd_loop_floor(auto recs, auto cold, auto ivs, auto pos, auto m) {
  if (al_is_null(recs)) {
    return m;
  } else {
    const auto rc = al_head(recs);
    const auto h = xa_gcd_hibit(al_at_c<1>(rc), int64_t{0});
    const auto k = al_at_c<2>(rc);
    return xa_gcd_loop_floor(
      al_tail(recs),
      cold,
      ivs,
      pos,
      [&]() -> AlVal {
        if ((h > m) &&
          (al_at_c<0>(rc) < cold) &&
          (k > int64_t{0}) &&
          al_truthy(xa_gcd_loop_head_p(al_vec_ref(pos, al_fx_sub(k, int64_t{1})), ivs, cold))) {
          return h;
        } else {
          return m;
        }
      }()
    );
  }
}

/// True when some GC safepoint record needs more than M slots.
[[nodiscard]] AlVal xa_gcd_needs_above_p(auto recs, auto m) {
  if (al_is_null(recs)) {
    return nullptr;
  } else if (xa_gcd_hibit(al_at_c<1>(al_head(recs)), int64_t{0}) > m) {
    return true;
  } else {
    return xa_gcd_needs_above_p(al_tail(recs), m);
  }
}

/// Push the instruction chunks onto the reversed accumulator ACC (the caller's code buffer), each planned
/// safepoint preceded by its nil fills and its count store.
[[nodiscard]] AlVal xa_gcd_rewrite(auto xs, auto chunks, auto i, auto plan, auto acc) {
  if (al_is_null(xs)) {
    if (al_is_null(chunks)) {
      return acc;
    } else {
      return xa_gcd_rewrite(al_head(chunks), al_tail(chunks), i, plan, acc);
    }
  } else if (al_is_null(plan)) {
    return xa_gcd_rewrite(
      nullptr,
      chunks,
      i,
      plan,
      xa_rev_prepend(al_narrow<std::vector<AlVal>>(xs), acc)
    );
  } else if (i == al_head(al_head(plan))) {
    const auto p = al_head(plan);
    return xa_gcd_rewrite(
      al_tail(xs),
      chunks,
      al_fx_add(i, int64_t{1}),
      al_tail(plan),
      al_cons(al_head(xs), al_cons(al_list(int64_t{142}, int64_t{5}, int64_t{-8}, al_nth(int64_t{2}, p)), xa_gcd_emit_fills(al_nth(int64_t{1}, p), int64_t{0}, acc)))
    );
  } else {
    return xa_gcd_rewrite(
      al_tail(xs),
      chunks,
      al_fx_add(i, int64_t{1}),
      plan,
      al_cons(al_head(xs), acc)
    );
  }
}

/// Entry point. CHUNKS: a counted function's instructions after its prologue, as a list of forward instruction lists
/// (numeric opcodes; anything else makes the pass decline); NS: its GC slot count (slot i at [rbp-16-8i]); BASE:
/// slots 0..BASE-1 the prologue always fills (saved callee roots); DNEW/DOLD: the module data accumulator after and
/// before the function was compiled (its jump tables are the data entries in between, read only when it has an
/// indirect jump); NOGC: call targets that can neither collect nor unwind (map label -> t, nil = none); COLD: index of the first
/// instruction of the out-of-line cold code (slow paths), or a huge number. Returns (initmask plan count) for
/// xa-gcd-rewrite, or nil when the pass does not apply (keep the full nil-filling prologue). COUNT, the count the
/// prologue pushes, is the floor F: the largest need of the hot-code safepoints that may repeat inside a loop (BASE
/// when none). INITMASK = every non-base slot below F plus the slots read before written; PLAN = the count stores
/// raising the count above F where needed. nil when F = NS (that is the full prologue). In a function that
/// materializes the address of one of its own labels (a catch landing pad), every call and external jump may also
/// enter every such label.
/// Extended entry point returning `(initmask plan count ekill)` or nil when the pass declines (`ekill` is the entry
/// straight-line unconditionally-written slot mask, valid only for suppressing prologue nil-fills below the floor).
[[nodiscard]] AlVal xa_gcd_run_ex(auto chunks, auto ns, auto base, auto dnew, auto dold, auto nogc, auto cold) {
  if ((ns <= base) || (ns > int64_t{50}) || al_is_null(chunks)) {
    return nullptr;
  } else {
    const auto lp = xa_gcd_label_ids(
      al_head(chunks),
      al_tail(chunks),
      int64_t{0},
      AlMap{},
      nullptr,
      nullptr
    );
    const auto ids = al_head(lp);
    const auto hids = xa_gcd_local_ids(al_nth(int64_t{1}, lp), ids, nullptr);
    const auto jt = al_if(al_truthy(al_nth(int64_t{2}, lp)), [&]() { return xa_gcd_jtables(xa_gcd_new_data(dnew, dold, nullptr), nullptr, AlMap{}); }, [&]() { return AlMap{}; });
    const auto st0 = std::vector<AlVal>{
      ids,
      (!al_is_null(hids)),
      ns,
      al_if(al_is_null(nogc), [&]() { return AlMap{}; }, [&]() { return nogc; }),
      nullptr,
      nullptr,
      int64_t{0},
      nullptr,
      nullptr,
      al_tail(chunks),
      jt,
      int64_t{0},
    };
    const auto fw = xa_gcd_fwd(al_head(chunks), int64_t{0}, int64_t{0}, int64_t{0}, nullptr, st0);
    if (al_eq(fw, al_sym("bail")) || (!(al_nth(int64_t{3}, lp) == al_len(ids)))) {
      return nullptr;
    } else {
      const auto nl = al_len(ids);
      const auto sol = xa_gcd_solve(
        al_head(fw),
        nl,
        hids,
        al_vec_from_list(xa_gcd_zeros(nl, nullptr)),
        int64_t{0}
      );
      if (al_is_null(sol)) {
        return nullptr;
      } else {
        const auto fl = [&]() -> AlVal {
          if (!(al_truthy(xa_gcd_needs_above_p(al_tail(sol), base)))) {
            return base;
          } else {
            const auto pos = al_vec_from_list(xa_gcd_label_pos(al_head(fw), nullptr));
            return xa_gcd_loop_floor(
              al_tail(sol),
              cold,
              xa_gcd_back_edges(al_head(fw), pos, hids, xa_gcd_iota(nl, nullptr), nullptr),
              pos,
              base
            );
          }
        }();
        const auto ekill = al_if((fl <= base), [&]() { return int64_t{0}; }, [&]() { return xa_gcd_entry_kill(al_head(fw), int64_t{0}, int64_t{0}); });
        const auto initm = (((xa_gcd_lowmask(fl) & (ekill ^ int64_t{-1})) | al_head(sol)) & (xa_gcd_lowmask(base) ^ int64_t{-1}));
        const auto fullm = (xa_gcd_lowmask(ns) & (xa_gcd_lowmask(base) ^ int64_t{-1}));
        if ((fl >= ns) && (initm == fullm)) {
          return nullptr;
        } else {
          return al_list(
            initm,
            al_if((fl >= ns), [&]() { return nullptr; }, [&]() { return xa_gcd_decide(al_tail(sol), fl, int64_t{-1}, fl, nullptr); }),
            fl,
            ekill
          );
        }
      }
    }
  }
}

/// Public 3-tuple entry point returning `(initmask plan count)` or nil (see `xa-gcd-run-ex`).
[[nodiscard]] AlVal xa_gcd_run(auto chunks, auto ns, auto base, auto dnew, auto dold, auto nogc, auto cold) {
  const auto r = xa_gcd_run_ex(chunks, ns, base, dnew, dold, nogc, cold);
  if (al_is_null(r)) {
    return nullptr;
  } else {
    return al_list(al_nth(int64_t{0}, r), al_nth(int64_t{1}, r), al_nth(int64_t{2}, r));
  }
}

/// Format a [base +/- disp] memory operand in Intel-syntax GAS assembly.
[[nodiscard]] std::string xa_gas_mem(int64_t base, int64_t disp) {
  const auto bn = xa_reg_name(base);
  if (al_equal(disp, int64_t{0})) {
    return xa_cat3("[", bn, "]");
  } else if (disp > int64_t{0}) {
    return xa_cat5("[", bn, " + ", al_str(disp), "]");
  } else {
    const auto negd = (int64_t{0} - disp);
    return xa_cat5("[", bn, " - ", al_str(negd), "]");
  }
}

/// Format a scaled SIB [base + idx*scale +/- disp] memory operand in Intel-syntax GAS assembly.
[[nodiscard]] std::string xa_gas_idxmem_disp(int64_t base, int64_t idx, int64_t scale, int64_t disp) {
  const auto bn = xa_reg_name(base);
  const auto iname = xa_reg_name(idx);
  const auto idxpart = al_if(al_equal(scale, int64_t{1}), [&]() { return iname; }, [&]() { return al_cat(iname, al_cat("*", al_str(scale))); });
  const auto dpart = [&]() -> AlVal {
    if (al_equal(disp, int64_t{0})) {
      return "";
    } else if (disp > int64_t{0}) {
      return al_cat(" + ", al_str(disp));
    } else {
      return al_cat(" - ", al_str((int64_t{0} - disp)));
    }
  }();
  return al_cat("[", al_cat(bn, al_cat(" + ", al_cat(idxpart, al_cat(dpart, "]")))));
}

/// Format a raw string's bytes as a comma-separated decimal list for GAS .byte directives.
[[nodiscard]] std::string xa_gas_bytes_loop(std::string s, int64_t idx, int64_t lim, XaIrStrList acc) {
  if (idx >= lim) {
    return xa_join_rev(acc);
  } else {
    const auto cc = al_at(s, idx);
    const auto piece = al_str(cc);
    if (al_list_empty(acc)) {
      return xa_gas_bytes_loop(s, al_fx_add(idx, int64_t{1}), lim, XaIrStrList{piece});
    } else {
      return xa_gas_bytes_loop(
        s,
        al_fx_add(idx, int64_t{1}),
        lim,
        al_cons(piece, al_cons(", ", acc))
      );
    }
  }
}

/// Map numeric ALU/shift/compare IR opcodes to their GAS Intel mnemonic strings.
[[nodiscard]] std::string xa_gas_alu_op(int64_t op) {
  const auto xar_case_k = op;
  switch (al_int(xar_case_k)) {
    case int64_t{23}:
    case int64_t{11}:
    {
      return "add";
    }
    case int64_t{24}:
    case int64_t{12}:
    {
      return "sub";
    }
    case int64_t{26}:
    case int64_t{31}:
    {
      return "and";
    }
    case int64_t{25}:
    case int64_t{32}:
    {
      return "or";
    }
    case int64_t{27}:
    case int64_t{33}:
    {
      return "xor";
    }
    case int64_t{29}:
    {
      return "adc";
    }
    case int64_t{30}:
    {
      return "sbb";
    }
    case int64_t{22}:
    case int64_t{10}:
    {
      return "cmp";
    }
    case int64_t{28}:
    case int64_t{13}:
    {
      return "test";
    }
    case int64_t{34}:
    {
      return "shl";
    }
    case int64_t{35}:
    {
      return "shr";
    }
    case int64_t{36}:
    {
      return "sar";
    }
    default: {
      return "imul";
    }
  }
}

/// Render a raw byte string as a GAS .byte directive line (or empty string if length 0).
[[nodiscard]] std::string xa_gas_ascii(std::string s) {
  if (al_len(s) == int64_t{0}) {
    return "";
  } else {
    const auto body = xa_gas_bytes_loop(s, int64_t{0}, al_len(s), {});
    return xa_cat3("  .byte ", body, "\n");
  }
}

/// Format a label ID as a GAS symbol name, prefixing numeric local labels with '.L'.
[[nodiscard]] AlVal xa_gas_lbl(auto lbl) {
  if (al_is_int(lbl)) {
    return al_cat(".L", al_str(lbl));
  } else {
    return lbl;
  }
}

/// Renders GAS lines for low opcodes (labels, moves, branches and ALU immediates).
// local
[[nodiscard]] AlVal xa_gas_inst_low(auto op, auto ins) {
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      {
        return al_cat(xa_gas_lbl(al_nth(int64_t{1}, ins)), ":\n");
      }
      case int64_t{1}:
      {
        return xa_cat5(
          "  mov ",
          xa_reg_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_reg_name(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{2}:
      {
        return xa_gas_rm(
          "  mov ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{3}:
      {
        return xa_gas_mr(
          "  mov qword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          xa_reg_name(al_nth(int64_t{3}, ins))
        );
      }
      case int64_t{4}:
      {
        return xa_cat5(
          "  mov ",
          xa_reg_name(al_nth(int64_t{1}, ins)),
          ", ",
          al_str(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{5}:
      case int64_t{6}:
      {
        return xa_cat5("  j", al_nth(int64_t{1}, ins), " ", xa_gas_lbl(al_nth(int64_t{2}, ins)), "\n");
      }
      case int64_t{7}:
      case int64_t{8}:
      {
        return xa_cat3("  jmp ", xa_gas_lbl(al_nth(int64_t{1}, ins)), "\n");
      }
      case int64_t{9}:
      {
        return xa_cat3("  call ", xa_gas_lbl(al_nth(int64_t{1}, ins)), "\n");
      }
      case int64_t{10}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{13}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      {
        return xa_gas_alu_line(
          al_cat("  ", xa_gas_alu_op(al_narrow<int64_t>(op))),
          xa_reg_name(al_nth(int64_t{1}, ins)),
          al_str(al_nth(int64_t{2}, ins))
        );
      }
      case int64_t{14}:
      {
        return xa_gas_learm(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins));
      }
      case int64_t{15}:
      {
        return xa_cat5(
          "  lea ",
          xa_reg_name(al_nth(int64_t{1}, ins)),
          ", [rip + ",
          xa_gas_lbl(al_nth(int64_t{2}, ins)),
          "]\n"
        );
      }
      case int64_t{16}:
      {
        return xa_cat5(
          "  mov ",
          xa_reg_name(al_nth(int64_t{1}, ins)),
          ", qword ptr [rip + ",
          xa_gas_lbl(al_nth(int64_t{2}, ins)),
          "]\n"
        );
      }
      case int64_t{17}:
      {
        return xa_cat5(
          "  mov qword ptr [rip + ",
          xa_gas_lbl(al_nth(int64_t{1}, ins)),
          "], ",
          xa_reg_name(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{18}:
      {
        return xa_cat3("  push ", xa_reg_name(al_nth(int64_t{1}, ins)), "\n");
      }
      case int64_t{19}:
      {
        return xa_cat3("  pop ", xa_reg_name(al_nth(int64_t{1}, ins)), "\n");
      }
      case int64_t{20}:
      {
        return xa_cat3("  push ", al_str(al_nth(int64_t{1}, ins)), "\n");
      }
      case int64_t{21}:
      {
        return "  ret\n";
      }
      case int64_t{38}:
      {
        return xa_gas_movzxrm(
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{39}:
      {
        return xa_gas_mr(
          "  mov byte ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          xa_reg8_name(al_nth(int64_t{3}, ins))
        );
      }
      case int64_t{40}:
      {
        return xa_gas_rx_disp(
          "  movzx ",
          xa_reg_name(al_nth(int64_t{1}, ins)),
          ", byte ptr ",
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          int64_t{1},
          xa_idx_disp(ins)
        );
      }
      case int64_t{41}:
      {
        return xa_gas_xr_disp(
          "  mov byte ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          int64_t{1},
          xa_idx_disp(ins),
          xa_reg8_name(al_nth(int64_t{3}, ins))
        );
      }
      case int64_t{42}:
      {
        return xa_gas_rx_disp(
          "  mov ",
          xa_reg32_name(al_nth(int64_t{1}, ins)),
          ", dword ptr ",
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          int64_t{4},
          xa_idx_disp(ins)
        );
      }
      case int64_t{43}:
      {
        return xa_gas_xr_disp(
          "  mov dword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          int64_t{4},
          xa_idx_disp(ins),
          xa_reg32_name(al_nth(int64_t{3}, ins))
        );
      }
      case int64_t{44}:
      {
        return xa_gas_rx_disp(
          "  mov ",
          xa_reg_name(al_nth(int64_t{1}, ins)),
          ", qword ptr ",
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          int64_t{8},
          xa_idx_disp(ins)
        );
      }
      case int64_t{45}:
      {
        return xa_gas_xr_disp(
          "  mov qword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          int64_t{8},
          xa_idx_disp(ins),
          xa_reg_name(al_nth(int64_t{3}, ins))
        );
      }
      case int64_t{46}:
      {
        return xa_cat3("  .quad ", al_str(al_nth(int64_t{1}, ins)), "\n");
      }
      case int64_t{47}:
      {
        return xa_cat3("  .quad ", xa_gas_lbl(al_nth(int64_t{1}, ins)), "\n");
      }
      case int64_t{48}:
      {
        return xa_gas_ascii(al_nth(int64_t{1}, ins));
      }
      case int64_t{49}:
      {
        return xa_cat3("  .zero ", al_str(al_nth(int64_t{1}, ins)), "\n");
      }
      case int64_t{50}:
      {
        return "  .p2align 3\n";
      }
      case int64_t{51}:
      {
        return "  .p2align 4\n";
      }
      case int64_t{52}:
      {
        return "  cqo\n";
      }
      case int64_t{53}:
      {
        return "  syscall\n";
      }
      case int64_t{54}:
      {
        return "  rep movsb\n";
      }
      case int64_t{55}:
      {
        return "  rep movsq\n";
      }
      case int64_t{56}:
      {
        return xa_cat5(
          "  mov ",
          xa_reg32_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_reg32_name(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{57}:
      {
        return xa_cat3("  shl ", xa_reg_name(al_nth(int64_t{1}, ins)), ", cl\n");
      }
      case int64_t{58}:
      {
        return xa_cat3("  shr ", xa_reg_name(al_nth(int64_t{1}, ins)), ", cl\n");
      }
      case int64_t{59}:
      {
        return xa_cat3("  call ", xa_reg_name(al_nth(int64_t{1}, ins)), "\n");
      }
      case int64_t{60}:
      {
        return xa_cat3("  jmp ", xa_reg_name(al_nth(int64_t{1}, ins)), "\n");
      }
      case int64_t{61}:
      {
        return xa_cat3("  neg ", xa_reg_name(al_nth(int64_t{1}, ins)), "\n");
      }
      case int64_t{62}:
      {
        return xa_cat3("  not ", xa_reg_name(al_nth(int64_t{1}, ins)), "\n");
      }
      case int64_t{63}:
      {
        return xa_cat3("  mul ", xa_reg_name(al_nth(int64_t{1}, ins)), "\n");
      }
      case int64_t{64}:
      {
        return xa_cat3("  imul ", xa_reg_name(al_nth(int64_t{1}, ins)), "\n");
      }
      case int64_t{65}:
      {
        return xa_cat3("  div ", xa_reg_name(al_nth(int64_t{1}, ins)), "\n");
      }
      case int64_t{66}:
      {
        return xa_cat3("  idiv ", xa_reg_name(al_nth(int64_t{1}, ins)), "\n");
      }
      case int64_t{67}:
      {
        return xa_cat3("  sar ", xa_reg_name(al_nth(int64_t{1}, ins)), ", cl\n");
      }
      case int64_t{68}:
      {
        return "  rdtsc\n";
      }
      case int64_t{69}:
      {
        return xa_cat5(
          "  popcnt ",
          xa_reg_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_reg_name(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{22}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{28}:
      case int64_t{29}:
      case int64_t{30}:
      case int64_t{37}:
      {
        return xa_gas_alu_line(
          al_cat("  ", xa_gas_alu_op(al_narrow<int64_t>(op))),
          xa_reg_name(al_nth(int64_t{1}, ins)),
          xa_reg_name(al_nth(int64_t{2}, ins))
        );
      }
      default: break;
    }
  }
  return xa_x64_mir_unknown_err(op);
}

/// Renders GAS lines for mid opcodes (shifts, calls, 32-bit ops and SSE2 scalar ops).
// local
[[nodiscard]] AlVal xa_gas_inst_mid(auto op, auto ins) {
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{70}:
      {
        return xa_cat5(
          "  mov ",
          xa_reg_name(al_nth(int64_t{1}, ins)),
          ", qword ptr gs:[",
          al_str(al_nth(int64_t{2}, ins)),
          "]\n"
        );
      }
      case int64_t{71}:
      {
        return xa_cat5(
          "  mov qword ptr gs:[",
          al_str(al_nth(int64_t{1}, ins)),
          "], ",
          xa_reg_name(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{72}:
      {
        return xa_gas_mr(
          "  lock xadd qword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          xa_reg_name(al_nth(int64_t{3}, ins))
        );
      }
      case int64_t{73}:
      {
        return xa_gas_mr(
          "  lock xchg qword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          xa_reg_name(al_nth(int64_t{3}, ins))
        );
      }
      case int64_t{74}:
      {
        return xa_gas_mr(
          "  lock cmpxchg qword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          xa_reg_name(al_nth(int64_t{3}, ins))
        );
      }
      case int64_t{75}:
      {
        return "  pause\n";
      }
      case int64_t{76}:
      {
        return xa_cat5(
          "  cmov",
          al_nth(int64_t{1}, ins),
          " ",
          xa_reg_name(al_nth(int64_t{2}, ins)),
          xa_cat3(", ", xa_reg_name(al_nth(int64_t{3}, ins)), "\n")
        );
      }
      case int64_t{77}:
      {
        return xa_cat5(
          "  imul ",
          xa_reg_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_reg_name(al_nth(int64_t{2}, ins)),
          xa_cat3(", ", al_str(al_nth(int64_t{3}, ins)), "\n")
        );
      }
      case int64_t{78}:
      {
        return xa_cat5(
          "  bsf ",
          xa_reg_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_reg_name(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{79}:
      {
        return xa_cat5(
          "  movq ",
          xa_xmm_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_reg_name(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{80}:
      {
        return xa_cat5(
          "  movq ",
          xa_reg_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_xmm_name(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{81}:
      {
        return xa_gas_movdquxm(
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{82}:
      {
        return xa_gas_xx("  pcmpeqb ", al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
      }
      case int64_t{83}:
      {
        return xa_gas_xx("  por ", al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
      }
      case int64_t{84}:
      {
        return xa_cat5(
          "  pmovmskb ",
          xa_reg32_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_xmm_name(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{85}:
      {
        return xa_gas_xx("  punpcklqdq ", al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
      }
      case int64_t{86}:
      {
        return xa_gas_xx("  addsd ", al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
      }
      case int64_t{87}:
      {
        return xa_gas_xx("  subsd ", al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
      }
      case int64_t{88}:
      {
        return xa_gas_xx("  mulsd ", al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
      }
      case int64_t{89}:
      {
        return xa_gas_xx("  divsd ", al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
      }
      case int64_t{90}:
      {
        return xa_gas_xx("  sqrtsd ", al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
      }
      case int64_t{91}:
      {
        return xa_gas_xx("  ucomisd ", al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
      }
      case int64_t{92}:
      {
        return xa_cat5(
          "  cvtsi2sd ",
          xa_xmm_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_reg_name(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{93}:
      {
        return xa_cat5(
          "  cvttsd2si ",
          xa_reg_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_xmm_name(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{94}:
      {
        return xa_gas_xx("  movsd ", al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
      }
      case int64_t{95}:
      {
        return xa_gas_movsdxm(
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{96}:
      {
        return xa_gas_mr(
          "  movsd qword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          xa_xmm_name(al_nth(int64_t{3}, ins))
        );
      }
      case int64_t{97}:
      {
        return xa_gas_xm(
          "  movupd ",
          "xmmword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{98}:
      {
        return xa_gas_mr(
          "  movupd xmmword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          xa_xmm_name(al_nth(int64_t{3}, ins))
        );
      }
      case int64_t{99}:
      {
        return xa_gas_xx("  addpd ", al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
      }
      case int64_t{100}:
      {
        return xa_gas_xx("  mulpd ", al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
      }
      case int64_t{101}:
      {
        return xa_gas_xx("  unpcklpd ", al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
      }
      case int64_t{102}:
      {
        return xa_gas_xx("  unpckhpd ", al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
      }
      case int64_t{103}:
      {
        return "  cpuid\n";
      }
      case int64_t{104}:
      {
        return "  xgetbv\n";
      }
      case int64_t{105}:
      {
        return "  vzeroupper\n";
      }
      case int64_t{106}:
      {
        return xa_gas_ym(
          "  vmovupd ",
          "ymmword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{107}:
      {
        return xa_gas_mr(
          "  vmovupd ymmword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          xa_ymm_name(al_nth(int64_t{3}, ins))
        );
      }
      case int64_t{108}:
      {
        return xa_gas_yyy(
          "  vaddpd ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{109}:
      {
        return xa_gas_yyy(
          "  vmulpd ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{110}:
      {
        return xa_gas_packed_fma("  vfmadd231pd ", ins);
      }
      case int64_t{111}:
      {
        return xa_gas_ym(
          "  vbroadcastsd ",
          "qword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{112}:
      {
        return xa_cat5(
          "  vextractf128 ",
          xa_xmm_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_ymm_name(al_nth(int64_t{2}, ins)),
          xa_cat3(", ", al_str(al_nth(int64_t{3}, ins)), "\n")
        );
      }
      case int64_t{113}:
      {
        return xa_gas_yyy(
          "  vpxor ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{114}:
      {
        return xa_gas_xm(
          "  movss ",
          "dword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{115}:
      {
        return xa_gas_mr(
          "  movss dword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          xa_xmm_name(al_nth(int64_t{3}, ins))
        );
      }
      case int64_t{116}:
      {
        return xa_gas_xx("  cvtss2sd ", al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
      }
      case int64_t{117}:
      {
        return xa_gas_xx("  cvtsd2ss ", al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
      }
      case int64_t{118}:
      {
        return xa_gas_xx("  addss ", al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
      }
      case int64_t{119}:
      {
        return xa_gas_xx("  mulss ", al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
      }
      default: break;
    }
  }
  return xa_x64_mir_unknown_err(op);
}

/// Renders GAS lines for high opcodes (AVX, packed, SHA-NI, GS-base and setcc ops).
// local
[[nodiscard]] AlVal xa_gas_inst_high(auto op, auto ins) {
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{135}:
      {
        return xa_cat5(
          "  mov ",
          xa_reg32_name(al_nth(int64_t{1}, ins)),
          ", dword ptr ",
          xa_gas_mem(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins)),
          "\n"
        );
      }
      case int64_t{261}:
      {
        return xa_cat5(
          "  movsxd ",
          xa_reg_name(al_nth(int64_t{1}, ins)),
          ", dword ptr ",
          xa_gas_mem(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins)),
          "\n"
        );
      }
      case int64_t{263}:
      {
        return xa_cat5(
          "  bt ",
          xa_reg_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_reg_name(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{266}:
      {
        return xa_cat5(
          "  add ",
          xa_reg32_name(al_nth(int64_t{1}, ins)),
          ", ",
          al_str(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{136}:
      {
        return xa_cat5(
          "  mov dword ptr ",
          xa_gas_mem(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)),
          ", ",
          xa_reg32_name(al_nth(int64_t{3}, ins)),
          "\n"
        );
      }
      case int64_t{137}:
      {
        return xa_cat5(
          "  ror ",
          xa_reg32_name(al_nth(int64_t{1}, ins)),
          ", ",
          al_str(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{183}:
      {
        return xa_cat5(
          "  ror ",
          xa_reg_name(al_nth(int64_t{1}, ins)),
          ", ",
          al_str(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{187}:
      {
        return xa_gas_rx_disp(
          "  mov ",
          xa_reg_name(al_nth(int64_t{1}, ins)),
          ", qword ptr ",
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          int64_t{1},
          xa_idx_disp(ins)
        );
      }
      case int64_t{188}:
      {
        return xa_gas_xr_disp(
          "  mov qword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          int64_t{1},
          xa_idx_disp(ins),
          xa_reg_name(al_nth(int64_t{3}, ins))
        );
      }
      case int64_t{196}:
      {
        return xa_gas_xidx("  movsd ", "qword ptr ", ins);
      }
      case int64_t{197}:
      {
        return xa_gas_xidx("  movss ", "dword ptr ", ins);
      }
      case int64_t{210}:
      case int64_t{211}:
      {
        return xa_gas_vsib(ins);
      }
      case int64_t{215}:
      case int64_t{216}:
      case int64_t{217}:
      case int64_t{218}:
      case int64_t{219}:
      case int64_t{220}:
      case int64_t{221}:
      case int64_t{222}:
      case int64_t{223}:
      case int64_t{224}:
      case int64_t{225}:
      case int64_t{226}:
      {
        return xa_gas_fpx(op, ins);
      }
      case int64_t{227}:
      {
        return "  in al, dx\n";
      }
      case int64_t{228}:
      {
        return "  in ax, dx\n";
      }
      case int64_t{229}:
      {
        return "  in eax, dx\n";
      }
      case int64_t{230}:
      {
        return "  out dx, al\n";
      }
      case int64_t{231}:
      {
        return "  out dx, ax\n";
      }
      case int64_t{232}:
      {
        return "  out dx, eax\n";
      }
      case int64_t{233}:
      {
        return "  rdmsr\n";
      }
      case int64_t{234}:
      {
        return "  wrmsr\n";
      }
      case int64_t{235}:
      {
        return xa_cat3("  rdrand ", xa_reg_name(al_nth(int64_t{1}, ins)), "\n");
      }
      case int64_t{236}:
      {
        return xa_cat3("  rdseed ", xa_reg_name(al_nth(int64_t{1}, ins)), "\n");
      }
      case int64_t{237}:
      {
        return "  hlt\n";
      }
      case int64_t{191}:
      {
        if (al_is_pair(al_tail(ins))) {
          return al_cat("  .skip ", al_str(al_nth(int64_t{1}, ins)), ", 0x90\n");
        } else {
          return "  .p2align 5\n";
        }
      }
      case int64_t{267}:
      {
        if (al_is_pair(al_tail(ins))) {
          return al_cat("  .skip ", al_str(al_nth(int64_t{1}, ins)), ", 0x90\n");
        } else {
          return "  .p2align 6\n";
        }
      }
      case int64_t{189}:
      {
        return xa_cat5(
          "  tzcnt ",
          xa_reg_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_reg_name(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{190}:
      {
        return xa_gas_xr_disp(
          al_cat("  ", xa_gas_alu_op(al_nth(int64_t{5}, ins)), " qword ptr "),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          int64_t{1},
          al_nth(int64_t{4}, ins),
          xa_reg_name(al_nth(int64_t{3}, ins))
        );
      }
      case int64_t{138}:
      {
        return xa_cat3("  bswap ", xa_reg32_name(al_nth(int64_t{1}, ins)), "\n");
      }
      case int64_t{207}:
      {
        return xa_cat3("  bswap ", xa_reg_name(al_nth(int64_t{1}, ins)), "\n");
      }
      case int64_t{139}:
      {
        return xa_cat5(
          "  bsr ",
          xa_reg_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_reg_name(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{120}:
      {
        return xa_gas_rx_disp(
          "  movsxd ",
          xa_reg_name(al_nth(int64_t{1}, ins)),
          ", dword ptr ",
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          int64_t{4},
          xa_idx_disp(ins)
        );
      }
      case int64_t{121}:
      {
        return xa_gas_ym(
          "  vmovups ",
          "ymmword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{134}:
      {
        return xa_gas_ym(
          "  vcvtps2pd ",
          "xmmword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{122}:
      {
        return xa_gas_mr(
          "  vmovups ymmword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          xa_ymm_name(al_nth(int64_t{3}, ins))
        );
      }
      case int64_t{123}:
      {
        return xa_gas_yyy(
          "  vaddps ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{124}:
      {
        return xa_gas_yyy(
          "  vmulps ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{125}:
      {
        return xa_gas_packed_fma("  vfmadd231ps ", ins);
      }
      case int64_t{126}:
      {
        return xa_gas_ym(
          "  vbroadcastss ",
          "dword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{127}:
      {
        return xa_gas_ym(
          "  vmovdqu ",
          "ymmword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{128}:
      {
        return xa_gas_mr(
          "  vmovdqu ymmword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          xa_ymm_name(al_nth(int64_t{3}, ins))
        );
      }
      case int64_t{129}:
      {
        return xa_gas_yyy(
          "  vpaddd ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{130}:
      {
        return xa_gas_yyy(
          "  vpmulld ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{131}:
      {
        return xa_gas_yyy(
          "  vpcmpeqb ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{132}:
      {
        return xa_cat5(
          "  vpmovmskb ",
          xa_reg32_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_ymm_name(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{133}:
      {
        return xa_cat5(
          "  vpbroadcastb ",
          xa_ymm_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_xmm_name(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{140}:
      {
        return xa_cat5(
          "  set",
          al_nth(int64_t{1}, ins),
          " ",
          xa_reg8_name(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{141}:
      {
        return xa_cat5(
          "  movzx ",
          xa_reg32_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_reg8_name(al_nth(int64_t{1}, ins)),
          "\n"
        );
      }
      case int64_t{142}:
      {
        return xa_gas_mr(
          "  mov qword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_str(al_nth(int64_t{3}, ins))
        );
      }
      case int64_t{143}:
      {
        return xa_cat5(
          "  movsx ",
          xa_reg_name(al_nth(int64_t{1}, ins)),
          ", word ptr ",
          xa_gas_mem(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins)),
          "\n"
        );
      }
      case int64_t{144}:
      {
        return xa_gas_mr(
          "  mov word ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          xa_reg16_name(al_nth(int64_t{3}, ins))
        );
      }
      case int64_t{145}:
      {
        return xa_gas_movsx_rr(
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{148}:
      {
        return xa_cat5(
          "  lea ",
          xa_reg_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_gas_idxmem_disp(
            al_nth(int64_t{2}, ins),
            al_nth(int64_t{3}, ins),
            al_shl(int64_t{1}, al_nth(int64_t{4}, ins)),
            al_nth(int64_t{5}, ins)
          ),
          "\n"
        );
      }
      case int64_t{150}:
      {
        return xa_cat5(
          "  mov qword ptr gs:[",
          al_str(al_nth(int64_t{1}, ins)),
          "], ",
          al_str(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{151}:
      {
        return xa_gas_mr(
          "  movdqu xmmword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          xa_xmm_name(al_nth(int64_t{3}, ins))
        );
      }
      case int64_t{152}:
      case int64_t{153}:
      case int64_t{154}:
      case int64_t{156}:
      case int64_t{159}:
      case int64_t{160}:
      case int64_t{168}:
      case int64_t{169}:
      case int64_t{170}:
      case int64_t{179}:
      case int64_t{181}:
      case int64_t{184}:
      case int64_t{185}:
      case int64_t{192}:
      case int64_t{193}:
      case int64_t{194}:
      case int64_t{195}:
      case int64_t{198}:
      case int64_t{199}:
      case int64_t{200}:
      case int64_t{201}:
      case int64_t{202}:
      case int64_t{203}:
      case int64_t{204}:
      case int64_t{205}:
      case int64_t{206}:
      case int64_t{208}:
      case int64_t{209}:
      case int64_t{240}:
      case int64_t{241}:
      case int64_t{242}:
      {
        return xa_gas_xx(
          [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{152}:
                {
                  return "  movdqa ";
                }
                case int64_t{153}:
                {
                  return "  punpckhqdq ";
                }
                case int64_t{154}:
                {
                  return "  paddd ";
                }
                case int64_t{156}:
                {
                  return "  pshufb ";
                }
                case int64_t{159}:
                {
                  return "  sha256msg1 ";
                }
                case int64_t{160}:
                {
                  return "  sha256msg2 ";
                }
                case int64_t{168}:
                {
                  return "  pxor ";
                }
                case int64_t{169}:
                {
                  return "  addps ";
                }
                case int64_t{170}:
                {
                  return "  mulps ";
                }
                case int64_t{179}:
                {
                  return "  paddb ";
                }
                case int64_t{181}:
                {
                  return "  pcmpgtb ";
                }
                case int64_t{184}:
                {
                  return "  minsd ";
                }
                case int64_t{185}:
                {
                  return "  maxsd ";
                }
                case int64_t{192}:
                {
                  return "  paddq ";
                }
                case int64_t{193}:
                {
                  return "  psubq ";
                }
                case int64_t{194}:
                {
                  return "  subpd ";
                }
                case int64_t{195}:
                {
                  return "  pand ";
                }
                case int64_t{198}:
                {
                  return "  subps ";
                }
                case int64_t{199}:
                {
                  return "  psubd ";
                }
                case int64_t{200}:
                {
                  return "  minps ";
                }
                case int64_t{201}:
                {
                  return "  minpd ";
                }
                case int64_t{202}:
                {
                  return "  maxps ";
                }
                case int64_t{203}:
                {
                  return "  maxpd ";
                }
                case int64_t{204}:
                {
                  return "  pcmpgtd ";
                }
                case int64_t{205}:
                {
                  return "  pmuludq ";
                }
                case int64_t{206}:
                {
                  return "  punpckldq ";
                }
                case int64_t{208}:
                {
                  return "  divpd ";
                }
                case int64_t{209}:
                {
                  return "  sqrtpd ";
                }
                case int64_t{240}:
                {
                  return "  sha1nexte ";
                }
                case int64_t{241}:
                {
                  return "  sha1msg1 ";
                }
                default: break;
              }
            }
            return "  sha1msg2 ";
          }(),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins)
        );
      }
      case int64_t{155}:
      {
        return xa_cat5(
          "  pshufd ",
          xa_xmm_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_xmm_name(al_nth(int64_t{2}, ins)),
          xa_cat3(", ", al_str(al_nth(int64_t{3}, ins)), "\n")
        );
      }
      case int64_t{157}:
      {
        return xa_cat5(
          "  palignr ",
          xa_xmm_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_xmm_name(al_nth(int64_t{2}, ins)),
          xa_cat3(", ", al_str(al_nth(int64_t{3}, ins)), "\n")
        );
      }
      case int64_t{262}:
      {
        return xa_cat5(
          "  roundsd ",
          xa_xmm_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_xmm_name(al_nth(int64_t{2}, ins)),
          xa_cat3(", ", al_str(al_nth(int64_t{3}, ins)), "\n")
        );
      }
      case int64_t{158}:
      {
        return xa_cat5(
          "  sha256rnds2 ",
          xa_xmm_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_xmm_name(al_nth(int64_t{2}, ins)),
          ", xmm0\n"
        );
      }
      case int64_t{239}:
      {
        return xa_cat5(
          "  sha1rnds4 ",
          xa_xmm_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_xmm_name(al_nth(int64_t{2}, ins)),
          xa_cat3(", ", al_str(al_nth(int64_t{3}, ins)), "\n")
        );
      }
      case int64_t{243}:
      {
        return "  rep stosb\n";
      }
      case int64_t{244}:
      {
        return "  rep stosq\n";
      }
      case int64_t{245}:
      {
        return xa_cat5(
          "  movzx ",
          xa_reg_name(al_nth(int64_t{1}, ins)),
          ", word ptr ",
          xa_gas_mem(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins)),
          "\n"
        );
      }
      case int64_t{246}:
      {
        return xa_gas_rx_disp(
          "  movzx ",
          xa_reg_name(al_nth(int64_t{1}, ins)),
          ", word ptr ",
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          int64_t{1},
          xa_idx_disp(ins)
        );
      }
      case int64_t{247}:
      {
        return xa_gas_rx_disp(
          "  mov ",
          xa_reg32_name(al_nth(int64_t{1}, ins)),
          ", dword ptr ",
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          int64_t{1},
          xa_idx_disp(ins)
        );
      }
      case int64_t{248}:
      {
        return xa_gas_xr_disp(
          "  mov dword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          int64_t{1},
          xa_idx_disp(ins),
          xa_reg32_name(al_nth(int64_t{3}, ins))
        );
      }
      case int64_t{161}:
      {
        return xa_gas_xxx(
          "  vfmadd231sd ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{162}:
      {
        return xa_gas_xxx(
          "  vfmadd231ss ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{163}:
      {
        return xa_cat5(
          "  xor ",
          xa_reg32_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_reg32_name(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{164}:
      {
        return xa_cat5(
          "  vmovapd ",
          xa_ymm_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_ymm_name(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{165}:
      {
        return xa_cat5(
          "  vbroadcastsd ",
          xa_ymm_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_xmm_name(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{166}:
      {
        return xa_cat5(
          "  vbroadcastss ",
          xa_ymm_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_xmm_name(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{167}:
      {
        return xa_cat5(
          "  vcvtps2pd ",
          xa_ymm_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_xmm_name(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{171}:
      {
        return xa_gas_ym(
          "  vpmovsxdq ",
          "xmmword ptr ",
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{173}:
      {
        return xa_cat5(
          "  vpmovsxdq ",
          xa_ymm_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_xmm_name(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{172}:
      case int64_t{174}:
      case int64_t{175}:
      case int64_t{176}:
      case int64_t{212}:
      case int64_t{213}:
      {
        return xa_gas_yyy(
          [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{172}:
                {
                  return "  vpaddq ";
                }
                case int64_t{174}:
                {
                  return "  vpor ";
                }
                case int64_t{175}:
                {
                  return "  vfmadd213pd ";
                }
                case int64_t{176}:
                {
                  return "  vfmadd213ps ";
                }
                case int64_t{212}:
                {
                  return "  vsubpd ";
                }
                default: break;
              }
            }
            return "  vdivpd ";
          }(),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        );
      }
      case int64_t{177}:
      {
        return xa_cat3("  rdgsbase ", xa_reg_name(al_nth(int64_t{1}, ins)), "\n");
      }
      case int64_t{178}:
      {
        return xa_cat3("  wrgsbase ", xa_reg_name(al_nth(int64_t{1}, ins)), "\n");
      }
      case int64_t{180}:
      {
        return xa_cat5(
          "  movdqu ",
          xa_xmm_name(al_nth(int64_t{1}, ins)),
          ", xmmword ptr [rip + ",
          xa_gas_lbl(al_nth(int64_t{2}, ins)),
          "]\n"
        );
      }
      case int64_t{214}:
      {
        return xa_cat5(
          "  vsqrtpd ",
          xa_ymm_name(al_nth(int64_t{1}, ins)),
          ", ",
          xa_ymm_name(al_nth(int64_t{2}, ins)),
          "\n"
        );
      }
      case int64_t{238}:
      {
        return xa_cat3("  div ", xa_reg32_name(al_nth(int64_t{1}, ins)), "\n");
      }
      case int64_t{186}:
      {
        const auto xar_case_k_2 = al_nth(int64_t{1}, ins);
        if (al_is_int(xar_case_k_2)) {
          switch (al_int(xar_case_k_2)) {
            case int64_t{0}:
            {
              return "  lfence\n";
            }
            case int64_t{1}:
            {
              return "  sfence\n";
            }
            case int64_t{2}:
            {
              return "  mfence\n";
            }
            default: break;
          }
        }
        throw std::runtime_error(al_str(al_cat("xa-gas-inst: invalid fence kind: ", al_str(al_nth(int64_t{1}, ins)))));
      }
      case int64_t{182}:
      {
        throw std::runtime_error(al_str("xa-gas-inst: op 182 is the Win64 page-probe pseudo-op, valid only in a Win64 object"));
      }
      default: break;
    }
  }
  return xa_x64_mir_unknown_err(op);
}

/// Render one normalized x86-64 IR instruction as an Intel-syntax GAS assembly line.
[[nodiscard]] AlVal xa_gas_inst(auto ins) {
  const auto op = al_head(ins);
  if (op < int64_t{70}) {
    return xa_gas_inst_low(op, ins);
  } else if (op < int64_t{120}) {
    return xa_gas_inst_mid(op, ins);
  } else if (((op >= int64_t{249}) && (op <= int64_t{260})) ||
    (op == int64_t{264}) ||
    (op == int64_t{265}) ||
    ((op >= int64_t{268}) && (op <= int64_t{272}))) {
    return xa_gas_avx2_int(op, ins);
  } else {
    return xa_gas_inst_high(op, ins);
  }
}

/// Render a register-to-register sign-extension (8/16/32 -> 64) in Intel-syntax GAS.
[[nodiscard]] AlVal xa_gas_movsx_rr(auto wty, auto rd, auto rs) {
  const auto dn = xa_reg_name(al_narrow<int64_t>(rd));
  const auto xar_case_k = wty;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{32}:
      {
        return xa_cat5("  movsxd ", dn, ", ", xa_reg32_name(al_narrow<int64_t>(rs)), "\n");
      }
      case int64_t{16}:
      {
        return xa_cat5("  movsx ", dn, ", ", xa_reg16_name(al_narrow<int64_t>(rs)), "\n");
      }
      default: break;
    }
  }
  return xa_cat5("  movsx ", dn, ", ", xa_reg8_name(al_narrow<int64_t>(rs)), "\n");
}

/// Render a 64-bit memory-to-register load instruction line in Intel-syntax GAS.
[[nodiscard]] AlVal xa_gas_rm(auto pfx, auto dst, auto base, auto disp) {
  const auto m = xa_gas_mem(al_narrow<int64_t>(base), al_narrow<int64_t>(disp));
  return xa_cat5(
    al_narrow<std::string>(pfx),
    xa_reg_name(al_narrow<int64_t>(dst)),
    ", qword ptr ",
    m,
    "\n"
  );
}

/// Render a base+disp lea instruction line in Intel-syntax GAS.
[[nodiscard]] AlVal xa_gas_learm(auto dst, auto base, auto disp) {
  const auto m = xa_gas_mem(al_narrow<int64_t>(base), al_narrow<int64_t>(disp));
  return xa_cat5("  lea ", xa_reg_name(al_narrow<int64_t>(dst)), ", ", m, "\n");
}

/// Render a register/immediate-to-memory store instruction line in Intel-syntax GAS.
[[nodiscard]] AlVal xa_gas_mr(auto pfx, auto base, auto disp, auto rname) {
  const auto m = xa_gas_mem(al_narrow<int64_t>(base), al_narrow<int64_t>(disp));
  return xa_cat5(al_narrow<std::string>(pfx), m, ", ", al_narrow<std::string>(rname), "\n");
}

/// Render an indexed SIB memory-to-register load with optional displacement in GAS.
[[nodiscard]] AlVal xa_gas_rx_disp(auto pfx, auto rname, auto mid, auto base, auto idx, auto sc, auto disp) {
  const auto m = xa_gas_idxmem_disp(
    al_narrow<int64_t>(base),
    al_narrow<int64_t>(idx),
    al_narrow<int64_t>(sc),
    al_narrow<int64_t>(disp)
  );
  return xa_cat5(
    al_narrow<std::string>(pfx),
    al_narrow<std::string>(rname),
    al_narrow<std::string>(mid),
    m,
    "\n"
  );
}

/// Render a scalar SSE SIB load `(196|197 xmm base idx disp sc)` as `movsd/movss xmmN, ptr [base + idx*2^sc + disp]`.
[[nodiscard]] AlVal xa_gas_xidx(auto pfx, auto ptr, auto ins) {
  const auto m = xa_gas_idxmem_disp(
    al_nth(int64_t{2}, ins),
    al_nth(int64_t{3}, ins),
    al_shl(int64_t{1}, al_nth(int64_t{5}, ins)),
    al_nth(int64_t{4}, ins)
  );
  return xa_cat5(
    al_narrow<std::string>(pfx),
    xa_xmm_name(al_nth(int64_t{1}, ins)),
    al_cat(", ", ptr),
    m,
    "\n"
  );
}

/// Render a SIB vector move, load `(210 x base idx disp sc kind)` or store `(211 base idx x disp sc kind)`, as
/// movupd / movdqu (xmmword, kinds 0 / 1) or vmovupd / vmovdqu (ymmword, kinds 2 / 3).
[[nodiscard]] AlVal xa_gas_vsib(auto ins) {
  const auto st_p = (al_head(ins) == int64_t{211});
  const auto k = al_nth(int64_t{6}, ins);
  const auto r = al_if(al_truthy(st_p), [&]() { return al_nth(int64_t{3}, ins); }, [&]() { return al_nth(int64_t{1}, ins); });
  const auto rn = al_if((k >= int64_t{2}), [&]() { return xa_ymm_name(r); }, [&]() { return xa_xmm_name(r); });
  const auto m = al_cat(((k >= int64_t{2}) ? "ymmword ptr " : "xmmword ptr "), xa_gas_idxmem_disp(
    al_if(al_truthy(st_p), [&]() { return al_nth(int64_t{1}, ins); }, [&]() { return al_nth(int64_t{2}, ins); }),
    al_if(al_truthy(st_p), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_nth(int64_t{3}, ins); }),
    al_shl(int64_t{1}, al_nth(int64_t{5}, ins)),
    al_nth(int64_t{4}, ins)
  ));
  const auto mn = [&]() -> AlVal {
    const auto xar_case_k = k;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          return "  movupd ";
        }
        case int64_t{1}:
        {
          return "  movdqu ";
        }
        case int64_t{2}:
        {
          return "  vmovupd ";
        }
        default: break;
      }
    }
    return "  vmovdqu ";
  }();
  if (al_truthy(st_p)) {
    return xa_cat5(mn, m, ", ", rn, "\n");
  } else {
    return xa_cat5(mn, rn, ", ", m, "\n");
  }
}

/// Render an indexed SIB register-to-memory store with optional displacement in GAS.
[[nodiscard]] AlVal xa_gas_xr_disp(auto pfx, auto base, auto idx, auto sc, auto disp, auto rname) {
  const auto m = xa_gas_idxmem_disp(
    al_narrow<int64_t>(base),
    al_narrow<int64_t>(idx),
    al_narrow<int64_t>(sc),
    al_narrow<int64_t>(disp)
  );
  return xa_cat5(al_narrow<std::string>(pfx), m, ", ", al_narrow<std::string>(rname), "\n");
}

/// Render a zero-extending byte memory load (movzx r64, byte ptr [base+disp]) in GAS.
[[nodiscard]] AlVal xa_gas_movzxrm(auto dst, auto base, auto disp) {
  const auto m = xa_gas_mem(al_narrow<int64_t>(base), al_narrow<int64_t>(disp));
  return xa_cat5("  movzx ", xa_reg_name(al_narrow<int64_t>(dst)), ", byte ptr ", m, "\n");
}

/// Render an XMM memory-load instruction line with explicit pointer width in GAS.
[[nodiscard]] AlVal xa_gas_xm(auto pfx, auto ptr, auto xmm, auto base, auto disp) {
  const auto m = xa_gas_mem(al_narrow<int64_t>(base), al_narrow<int64_t>(disp));
  return xa_cat5(
    al_narrow<std::string>(pfx),
    xa_xmm_name(al_narrow<int64_t>(xmm)),
    al_cat(", ", ptr),
    m,
    "\n"
  );
}

/// Render an unaligned 128-bit movdqu XMM load in Intel-syntax GAS.
[[nodiscard]] AlVal xa_gas_movdquxm(auto xmm, auto base, auto disp) {
  return xa_gas_xm("  movdqu ", "xmmword ptr ", xmm, base, disp);
}

/// Render a scalar 64-bit movsd XMM load in Intel-syntax GAS.
[[nodiscard]] AlVal xa_gas_movsdxm(auto xmm, auto base, auto disp) {
  return xa_gas_xm("  movsd ", "qword ptr ", xmm, base, disp);
}

/// Render a two-operand XMM-to-XMM SSE instruction line in Intel-syntax GAS.
[[nodiscard]] AlVal xa_gas_xx(auto pfx, auto xdst, auto xsrc) {
  return xa_cat5(
    al_narrow<std::string>(pfx),
    xa_xmm_name(al_narrow<int64_t>(xdst)),
    ", ",
    xa_xmm_name(al_narrow<int64_t>(xsrc)),
    "\n"
  );
}

/// Render a YMM memory-load/broadcast AVX instruction line in Intel-syntax GAS.
[[nodiscard]] AlVal xa_gas_ym(auto pfx, auto ptr, auto ymm, auto base, auto disp) {
  const auto m = xa_gas_mem(al_narrow<int64_t>(base), al_narrow<int64_t>(disp));
  return xa_cat5(
    al_narrow<std::string>(pfx),
    xa_ymm_name(al_narrow<int64_t>(ymm)),
    al_cat(", ", ptr),
    m,
    "\n"
  );
}

/// Render a three-operand YMM AVX/AVX2/FMA instruction line in Intel-syntax GAS.
[[nodiscard]] AlVal xa_gas_yyy(auto pfx, auto ydst, auto ysrc1, auto ysrc2) {
  return xa_cat5(
    al_narrow<std::string>(pfx),
    xa_ymm_name(al_narrow<int64_t>(ydst)),
    ", ",
    xa_ymm_name(al_narrow<int64_t>(ysrc1)),
    xa_cat3(", ", xa_ymm_name(al_narrow<int64_t>(ysrc2)), "\n")
  );
}

/// Render a scalar three-operand VEX instruction with XMM operands in Intel syntax.
[[nodiscard]] AlVal xa_gas_xxx(auto pfx, auto dst, auto src1, auto src2) {
  return xa_cat5(
    al_narrow<std::string>(pfx),
    xa_xmm_name(al_narrow<int64_t>(dst)),
    ", ",
    xa_xmm_name(al_narrow<int64_t>(src1)),
    xa_cat3(", ", xa_xmm_name(al_narrow<int64_t>(src2)), "\n")
  );
}

/// Packed FMA defaults to YMM for legacy runtime kernels; an explicit zero selects XMM.
// local
[[nodiscard]] AlVal xa_gas_packed_fma(auto pfx, auto ins) {
  const auto d = al_nth(int64_t{1}, ins);
  const auto a = al_nth(int64_t{2}, ins);
  const auto b = al_nth(int64_t{3}, ins);
  if (al_equal(al_nth(int64_t{4}, ins), int64_t{0})) {
    return xa_gas_xxx(pfx, d, a, b);
  } else {
    return xa_gas_yyy(pfx, d, a, b);
  }
}

/// Render the SIMD forms used by signed dot, scalar negated FMA and F16C conversion.
[[nodiscard]] AlVal xa_gas_fpx(auto op, auto ins) {
  const auto d = al_nth(int64_t{1}, ins);
  const auto s = al_nth(int64_t{2}, ins);
  const auto u = al_nth(int64_t{3}, ins);
  const auto pfx = al_nth(al_fx_sub(op, int64_t{215}), sexp(
    "  vfnmadd231sd ",
    "  vfnmadd231ss ",
    "  pmaddwd ",
    "  punpcklbw ",
    "  punpckhbw ",
    "  psraw ",
    "  shufps ",
    "  packssdw ",
    "  cmpps ",
    "  pandn ",
    "  vcvtph2ps ",
    "  vcvtps2ph "
  ));
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{215}:
      case int64_t{216}:
      {
        return xa_gas_xxx(pfx, d, s, u);
      }
      case int64_t{220}:
      {
        return xa_cat5(pfx, xa_xmm_name(d), ", ", al_str(s), "\n");
      }
      case int64_t{221}:
      case int64_t{223}:
      case int64_t{226}:
      {
        if ((op == int64_t{226}) && (!(al_equal(u, int64_t{0})))) {
          throw std::runtime_error(al_str("vcvtps2ph requires the RNE immediate 0"));
        } else {
          return al_cat(pfx, xa_xmm_name(d), ", ", xa_xmm_name(s), ", ", al_str(u), "\n");
        }
      }
      default: break;
    }
  }
  return xa_gas_xx(pfx, d, s);
}

/// Format a generic two-operand Intel-syntax GAS ALU instruction line.
[[nodiscard]] std::string xa_gas_alu_line(std::string pfx, std::string lhs, std::string rhs) {
  const auto head = al_cat(pfx, " ");
  const auto tail = al_cat(", ", rhs);
  return xa_cat4(head, lhs, tail, "\n");
}

/// Tail-recursively render an entire normalized IR list into Intel-syntax GAS text.
[[nodiscard]] std::string xa_emit_gas_loop(std::vector<AlVal> insts, XaIrStrList acc) {
  if (al_list_empty(insts)) {
    return xa_join_rev(acc);
  } else {
    return xa_emit_gas_loop(al_tail(insts), al_cons(xa_gas_inst(al_head(insts)), acc));
  }
}

/// Emit a complete Linux x86-64 .s assembly file (.text, .data, .bss) for optional GAS cross-checks.
[[nodiscard]] std::string xa_emit_gas(std::vector<AlVal> codeinsts, std::vector<AlVal> datainsts, int64_t bsssize) {
  const auto hdr = ".intel_syntax noprefix\n.text\n.global _start\n";
  const auto ctxt = xa_emit_gas_loop(xa_x64_compact_tc_stores(xa_norm_insts(codeinsts)), {});
  const auto dhdr = "\n.data\n.p2align 3\n";
  const auto dtxt = xa_emit_gas_loop(xa_norm_insts(datainsts), {});
  const auto btxt = xa_cat3("\n.bss\n.p2align 3\nxa_bss_base:\n  .zero ", al_str(bsssize), "\n");
  return xa_cat5(hdr, ctxt, dhdr, dtxt, btxt);
}

/// Size & raw byte encoding for 32-bit `add r32, imm` (`op 266`, sets 32-bit OF/ZF and zero-extends dst).
[[nodiscard]] int64_t xa_add32ri_size(int64_t dst, int64_t imm) {
  const auto hi = xa_reg_hi(dst);
  if (xa_i8_fits(imm)) {
    return al_fx_add(int64_t{3}, hi);
  } else if (dst == int64_t{0}) {
    return int64_t{5};
  } else {
    return al_fx_add(int64_t{6}, hi);
  }
}

[[nodiscard]] AlVal xa_enc_add32ri_raw(auto dst, auto imm, auto acc) {
  const auto d = [&]() -> AlVal {
    if (al_is_int(dst) && (dst >= int64_t{0}) && (dst <= int64_t{15})) {
      return dst;
    } else {
      throw std::runtime_error(al_str("add32-ri: reg out of range"));
    }
  }();
  const auto hi = xa_reg_hi(d);
  const auto mrm = xa_modrm(int64_t{3}, int64_t{0}, xa_reg_lo(d));
  if (xa_i8_fits(al_narrow<int64_t>(imm))) {
    if (hi == int64_t{0}) {
      return al_cons(xa_pk3(int64_t{131}, mrm, al_narrow<int64_t>(imm)), acc);
    } else {
      return al_cons(xa_pk4(int64_t{65}, int64_t{131}, mrm, al_narrow<int64_t>(imm)), acc);
    }
  } else if (d == int64_t{0}) {
    return al_cons(xa_pk1_u32(int64_t{5}, xa_chk_i32(imm, "add32-ri")), acc);
  } else if (hi == int64_t{0}) {
    return al_cons(xa_pk2_u32(int64_t{129}, mrm, xa_chk_i32(imm, "add32-ri")), acc);
  } else {
    return al_cons(xa_pk3_u32(int64_t{65}, int64_t{129}, mrm, xa_chk_i32(imm, "add32-ri")), acc);
  }
}

