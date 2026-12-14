// [Alien pure view (cpp) | 190 fns, 0 structs | 2 effectful]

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
template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;
    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);
  } else { (void)c; (void)idx; return AlVal(d); }
}
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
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
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::string al_read_file(const std::string&) { return {}; }

[[nodiscard]] AlVal xao_compile_pat(auto sexp_2, auto vars);
[[nodiscard]] AlVal xao_ls_eval(auto pat, auto env);
[[nodiscard]] AlVal xao_ls_unsupported(auto pat);
[[nodiscard]] AlVal xao_match_sexp(auto pat, auto expr, auto env);
[[nodiscard]] AlVal xao_subst_sexp(auto pat, auto env);
[[nodiscard]] AlVal xao_int_lit_p(auto expr);
[[nodiscard]] AlVal xao_int_result_p(auto expr, auto shadow, auto int_vars);
[[nodiscard]] AlVal xao_total_fix_p(auto expr, auto shadow, auto int_vars);
[[nodiscard]] AlVal xao_total_int_p(auto expr, auto shadow, auto int_vars);
[[nodiscard]] AlVal xao_total_expr_ctx_p(auto expr, auto shadow, auto int_vars, auto tctx);
[[nodiscard]] AlVal xao_pat_uses_shadow_p(auto pat, auto shadow);
[[nodiscard]] AlVal xao_subst_ty_vars(auto ty, auto subst, int64_t depth);
[[nodiscard]] bool xao_all_i64_tys_p(std::vector<AlVal> ftys, auto al);
[[nodiscard]] AlVal xao_type_taint_kind(auto ty, auto al, auto visiting, int64_t depth);
[[nodiscard]] AlVal xao_pat_walk(auto pat, auto exp_ty, auto exp_al, bool is_top, auto scrut_k, auto ctors, auto aliases, auto acc);
[[nodiscard]] bool xao_expr_has_nonfix_typed_p(auto e, XaoSymAnyMap int_vars);
[[nodiscard]] AlVal xao_scrutinee_pvar_kind_ctx(auto e, bool may_be_non_int, auto shadow, XaoSymAnyMap int_vars, auto tctx);
[[nodiscard]] bool xao_expr_may_be_non_int_ctx_p(auto e, auto shadow, XaoSymAnyMap int_vars, auto tctx);
[[nodiscard]] AlVal xao_verify_root_step_k_ctx(auto sub_from, auto sub_to, auto rule_name, auto dir, auto law_map, auto impure_fns, auto shadow, auto int_vars, auto k, auto tctx);
[[nodiscard]] AlVal xao_bind_update_intvars_ctx(auto b, auto shadow, auto iv, auto tctx);
[[nodiscard]] std::tuple<AlVal, AlVal> xao_let_update_envs_ctx(auto binds, auto shadow, auto iv, auto bsh, auto biv, auto tctx);
[[nodiscard]] std::tuple<AlVal, AlVal> xao_letstar_final_envs_ctx(auto binds, auto shadow, auto iv, auto muts, auto tctx);
[[nodiscard]] AlVal xao_binds_rhs_setq_syms(auto binds, auto acc);
[[nodiscard]] AlVal xao_verify_one_step_ctx_eff(auto from, auto to, auto rule_name, auto dir, auto law_map, auto impure_fns, auto shadow, auto int_vars, auto tctx);
[[nodiscard]] AlVal xao_verify_chain_loop_k_ctx(auto cur, auto target, auto steps, auto law_map, auto impure_fns, auto shadow, auto int_vars, auto k, auto tctx);
[[nodiscard]] bool xao_litget_verify_list(auto os, auto ns, auto shadow, auto int_vars, auto impure_fns);

/// Recursively compile each argument pattern of an operator application pattern.
[[nodiscard]] AlVal xao_compile_pat_args(auto args, auto vars, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    return xao_compile_pat_args(
      al_tail(args),
      vars,
      al_cons(xao_compile_pat(al_head(args), vars), acc)
    );
  }
}

/// Compile an S-expression rewrite pattern into tagged pvar, plit, and papp nodes.
[[nodiscard]] AlVal xao_compile_pat(auto sexp_2, auto vars) {
  if (al_is_sym(sexp_2) && al_truthy(al_member(sexp_2, vars))) {
    return al_cons(al_sym("pvar"), sexp_2);
  } else if (!al_is_pair(sexp_2)) {
    return al_cons(al_sym("plit"), sexp_2);
  } else if (al_is_sym(al_head(sexp_2)) && al_eq(al_head(sexp_2), al_sym("quote"))) {
    return al_cons(al_sym("plit"), sexp_2);
  } else if (al_is_sym(al_head(sexp_2)) && al_truthy(xao_proper_list_p(sexp_2))) {
    return al_list(
      al_sym("papp"),
      al_head(sexp_2),
      xao_compile_pat_args(al_tail(sexp_2), vars, nullptr)
    );
  } else {
    return al_cons(al_sym("plit"), sexp_2);
  }
}

/// Collect pattern variables in left-to-right pre-order to detect reordering, duplication, or drops.
[[nodiscard]] AlVal xao_pat_var_seq_loop(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(stk);
    const auto rem = al_tail(stk);
    const auto tag = al_head(p);
    if (al_eq(tag, al_sym("pvar"))) {
      return xao_pat_var_seq_loop(rem, al_cons(al_tail(p), acc));
    } else if (al_eq(tag, al_sym("papp"))) {
      return xao_pat_var_seq_loop(xao_append_fast(al_nth(int64_t{2}, p), rem), acc);
    } else {
      return xao_pat_var_seq_loop(rem, acc);
    }
  }
}

/// Return the ordered sequence of pattern variable occurrences in a compiled pattern.
[[nodiscard]] AlVal xao_pat_var_seq(auto pat) {
  return xao_pat_var_seq_loop(al_list(pat), nullptr);
}

/// Count total nodes in a compiled pattern using an explicit stack.
[[nodiscard]] AlVal xao_pat_size_loop(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto p = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_eq(al_head(p), al_sym("papp"))) {
      return xao_pat_size_loop(
        xao_append_fast(al_nth(int64_t{2}, p), rem),
        al_fx_add(acc, int64_t{1})
      );
    } else {
      return xao_pat_size_loop(rem, al_fx_add(acc, int64_t{1}));
    }
  }
}

/// Return the AST node size of a compiled pattern for tiered rewrite scheduling.
[[nodiscard]] AlVal xao_pat_size(auto pat) {
  return xao_pat_size_loop(al_list(pat), int64_t{0});
}

/// Deduplicate a list of symbols while preserving first-occurrence order.
[[nodiscard]] XaoSymList xao_uniq_syms_loop(XaoSymList xs, XaoSymList acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xao_uniq_syms_loop(al_tail(xs), xao_add_uniq_sym(al_head(xs), acc));
  }
}

/// Check that every required element appears in a list of available elements.
template <typename A = AlVal>
[[nodiscard]] bool xao_all_in_list_p(std::vector<A> need, std::vector<A> have) {
  if (al_list_empty(need)) {
    return true;
  } else if (al_truthy(al_member(al_head(need), have))) {
    return xao_all_in_list_p(al_tail(need), have);
  } else {
    return false;
  }
}

/// Construct a compiled 11-slot rewrite law vector with explicit purity and type/totality guards.
[[nodiscard]] std::vector<AlVal> xao_make_law_ex(AlSym name, bool is_bidi, XaoSymList vars, auto lhs_sexp, auto rhs_sexp, XaoSymList fpure, XaoSymList bpure, XaoReqList fwd_reqs, XaoReqList bwd_reqs) {
  const auto plhs = xao_compile_pat(lhs_sexp, vars);
  const auto prhs = xao_compile_pat(rhs_sexp, vars);
  const auto lseq = xao_pat_var_seq(plhs);
  const auto rseq = xao_pat_var_seq(prhs);
  const auto luniq = xao_uniq_syms_loop(lseq, nullptr);
  const auto runiq = xao_uniq_syms_loop(rseq, nullptr);
  const auto allv = xao_uniq_syms_loop(xao_append_fast(luniq, runiq), nullptr);
  const auto lsz = xao_pat_size(plhs);
  const auto rsz = xao_pat_size(prhs);
  return std::vector<AlVal>{
    name,
    is_bidi,
    allv,
    plhs,
    prhs,
    fpure,
    bpure,
    lsz,
    rsz,
    fwd_reqs,
    bwd_reqs,
  };
}

/// Build (var . total) guard requirements for every variable in `vars`.
[[nodiscard]] XaoReqList xao_total_reqs_for_vars(XaoSymList vars, XaoReqList acc) {
  if (al_is_null(vars)) {
    return al_reverse(acc);
  } else {
    return xao_total_reqs_for_vars(
      al_tail(vars),
      al_cons(al_cons(al_head(vars), al_sym("total")), acc)
    );
  }
}

/// Construct a custom rewrite law vector, requiring purity and totality for any variable reordered, dropped, or duplicated.
[[nodiscard]] std::vector<AlVal> xao_make_law(AlSym name, bool is_bidi, XaoSymList vars, auto lhs_sexp, auto rhs_sexp) {
  const auto plhs = xao_compile_pat(lhs_sexp, vars);
  const auto prhs = xao_compile_pat(rhs_sexp, vars);
  const auto lseq = xao_pat_var_seq(plhs);
  const auto rseq = xao_pat_var_seq(prhs);
  const auto luniq = xao_uniq_syms_loop(lseq, nullptr);
  const auto runiq = xao_uniq_syms_loop(rseq, nullptr);
  const auto allv = xao_uniq_syms_loop(xao_append_fast(luniq, runiq), nullptr);
  const auto same_seq = al_equal(lseq, rseq);
  const auto fpure = al_if(al_truthy(same_seq), [&]() { return nullptr; }, [&]() { return allv; });
  const auto bpure = al_if(al_truthy(same_seq), [&]() { return nullptr; }, [&]() { return allv; });
  const auto treqs = al_if(al_truthy(same_seq), [&]() { return nullptr; }, [&]() { return xao_total_reqs_for_vars(allv, nullptr); });
  const auto lsz = xao_pat_size(plhs);
  const auto rsz = xao_pat_size(prhs);
  return std::vector<AlVal>{
    name,
    is_bidi,
    allv,
    plhs,
    prhs,
    fpure,
    bpure,
    lsz,
    rsz,
    treqs,
    treqs,
  };
}

/// Return the symbol name of a compiled rewrite law.
[[nodiscard]] AlSym xao_law_name(std::vector<AlVal> law) {
  return al_at_c<0>(law);
}

/// Return true if a compiled rewrite law is bidirectional.
[[nodiscard]] bool xao_law_bidi(std::vector<AlVal> law) {
  return al_truthy(al_at_c<1>(law));
}

/// Return the deduplicated pattern variable list of a compiled law.
[[nodiscard]] XaoSymList xao_law_vars(std::vector<AlVal> law) {
  return al_at_c<2>(law);
}

/// Return the compiled LHS pattern of a rewrite law.
[[nodiscard]] AlVal xao_law_lhs(std::vector<AlVal> law) {
  return al_at_c<3>(law);
}

/// Return the compiled RHS pattern of a rewrite law.
[[nodiscard]] AlVal xao_law_rhs(std::vector<AlVal> law) {
  return al_at_c<4>(law);
}

/// Return the list of pattern variables that must be pure for forward (LHS->RHS) application.
[[nodiscard]] XaoSymList xao_law_fwd_pure(std::vector<AlVal> law) {
  return al_at_c<5>(law);
}

/// Return the list of pattern variables that must be pure for backward (RHS->LHS) application.
[[nodiscard]] XaoSymList xao_law_bwd_pure(std::vector<AlVal> law) {
  return al_at_c<6>(law);
}

/// Return the compiled LHS pattern node size.
[[nodiscard]] int64_t xao_law_lhs_sz(std::vector<AlVal> law) {
  return al_at_c<7>(law);
}

/// Return the compiled RHS pattern node size.
[[nodiscard]] int64_t xao_law_rhs_sz(std::vector<AlVal> law) {
  return al_at_c<8>(law);
}

/// Return type/totality guard requirements for forward (LHS->RHS) law application.
[[nodiscard]] XaoReqList xao_law_fwd_reqs(std::vector<AlVal> law) {
  if (al_len(law) >= int64_t{11}) {
    return al_at_c<9>(law);
  } else {
    return {};
  }
}

/// Return type/totality guard requirements for backward (RHS->LHS) law application.
[[nodiscard]] XaoReqList xao_law_bwd_reqs(std::vector<AlVal> law) {
  return al_vec_get_or(law, int64_t{10}, nullptr);
}

/// Reject unsafe rewrite directions with bare-variable LHS or unbound RHS variables.
[[nodiscard]] bool xao_dir_safe_p(auto pat, auto repl) {
  if (al_eq(al_head(pat), al_sym("pvar"))) {
    return false;
  } else {
    const auto lv = xao_pat_var_seq(pat);
    const auto rv = xao_pat_var_seq(repl);
    return xao_all_in_list_p(rv, lv);
  }
}

/// Insert compiled laws into a linear HAMT map keyed by law name.
[[nodiscard]] XaoUniqLawMap xao_build_law_map_loop(std::vector<std::vector<AlVal>> laws, XaoUniqLawMap m) {
  if (al_list_empty(laws)) {
    return m;
  } else {
    const auto law = al_head(laws);
    return xao_build_law_map_loop(al_tail(laws), al_put(m, xao_law_name(law), law));
  }
}

/// Build a name-indexed lookup map of compiled rewrite laws for the proof verifier and cert emitter.
[[nodiscard]] XaoLawMap xao_build_law_map(std::vector<std::vector<AlVal>> laws) {
  return xao_build_law_map_loop(laws, AlMap{});
}

/// Parse and structurally validate one custom (law ...) or (bidi-law ...) S-expression.
[[nodiscard]] AlVal xao_parse_law_form(auto form) {
  if (!(al_is_pair(form) && al_truthy(xao_list_len_eq(form, int64_t{5})))) {
    return al_cons(nullptr, al_cat("invalid law form (expected 5 elements): ", al_format_sexp(form)));
  } else {
    const auto hd = al_nth(int64_t{0}, form);
    const auto name = al_nth(int64_t{1}, form);
    const auto vars = al_nth(int64_t{2}, form);
    const auto lhs = al_nth(int64_t{3}, form);
    const auto rhs = al_nth(int64_t{4}, form);
    if (!(al_eq(hd, al_sym("law")) || al_eq(hd, al_sym("bidi-law")))) {
      return al_cons(nullptr, al_cat("expected law or bidi-law, got: ", al_format_sexp(hd)));
    } else if (!al_is_sym(name)) {
      return al_cons(nullptr, al_cat("law name must be symbol: ", al_format_sexp(name)));
    } else if (!(al_truthy(xao_proper_list_p(vars)) && al_truthy(xao_all_symbols_p(vars)))) {
      return al_cons(nullptr, al_cat("law vars must be symbol list: ", al_format_sexp(vars)));
    } else {
      const auto is_bidi = al_eq(hd, al_sym("bidi-law"));
      const auto law = xao_make_law(name, al_truthy(is_bidi), vars, lhs, rhs);
      if (!(xao_dir_safe_p(xao_law_lhs(law), xao_law_rhs(law)))) {
        return al_cons(nullptr, al_cat("unsafe law LHS->RHS (bare var or unbound RHS var): ", al_str(name)));
      } else if (al_truthy(is_bidi) && (!(xao_dir_safe_p(xao_law_rhs(law), xao_law_lhs(law))))) {
        return al_cons(nullptr, al_cat("unsafe bidi-law RHS->LHS: ", al_str(name)));
      } else {
        return al_cons(true, law);
      }
    }
  }
}

/// Randomised differential sanity check for USER-SUPPLIED laws.  Both sides are evaluated
/// with the runtime's integer semantics: + - * are unbounded integers, fx+ fx- fx* wrap to the signed 61-bit
/// fixnum range exactly like the native fx ops, fxand/fxor/fxxor act on 61-bit values.  Variables are sampled
/// from 0, +-1, small values, powers of two up to 2^62 (and +-1 around them), values around the fixnum limits and
/// pseudo-random 61-bit integers.  A law whose sides are evaluable and ever differ is rejected.  Laws using any
/// operator or literal we cannot evaluate here are not checked (trusted; a per-law note is printed on stderr).
/// This is a sanity filter, NOT a proof.
/// Compute 2^k as an exact integer for 61-bit fixnum wraparound and differential law sampling.
[[nodiscard]] AlVal xao_ls_pow2(auto k) {
  if (k <= int64_t{0}) {
    return int64_t{1};
  } else if (k < int64_t{60}) {
    return al_shl(int64_t{1}, k);
  } else if (k == int64_t{60}) {
    return int64_t{1152921504606846976LL};
  } else if (k == int64_t{61}) {
    return int64_t{2305843009213693952LL};
  } else if (k == int64_t{62}) {
    return int64_t{4611686018427387904LL};
  } else {
    return (int64_t{2} * xao_ls_pow2(al_fx_sub(k, int64_t{1})));
  }
}

/// Wrap an unbounded integer into Alien's signed 61-bit fixnum range for differential law testing.
[[nodiscard]] AlVal xao_ls_fix_wrap(auto v) {
  return (al_mod((v + int64_t{1152921504606846976LL}), int64_t{2305843009213693952LL}) - int64_t{1152921504606846976LL});
}

/// Return true if an operator is a 61-bit wrapping/bitwise fixnum op handled by the law sanity checker.
[[nodiscard]] AlVal xao_ls_fix_op_p(auto op) {
  return (al_eq(op, al_sym("fx+")) ||
    al_eq(op, al_sym("fx-")) ||
    al_eq(op, al_sym("fx*")) ||
    al_eq(op, al_sym("fxand")) ||
    al_eq(op, al_sym("fxor")) ||
    al_eq(op, al_sym("fxxor")));
}

/// Evaluate all argument patterns under a sampled integer environment, short-circuiting if unevaluable.
[[nodiscard]] AlVal xao_ls_eval_args(auto args, auto env, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto r = xao_ls_eval(al_head(args), env);
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xao_ls_eval_args(al_tail(args), env, al_cons(al_tail(r), acc));
    }
  }
}

/// Fold variadic unbounded +, -, or * across evaluated integer arguments in the law sanity checker.
[[nodiscard]] AlVal xao_ls_fold(auto op, auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (al_eq(op, al_sym("+"))) {
    return xao_ls_fold(op, al_tail(xs), (acc + al_head(xs)));
  } else if (al_eq(op, al_sym("-"))) {
    return xao_ls_fold(op, al_tail(xs), (acc - al_head(xs)));
  } else if (al_eq(op, al_sym("*"))) {
    return xao_ls_fold(op, al_tail(xs), (acc * al_head(xs)));
  } else {
    return acc;
  }
}

/// Apply exact integer or 61-bit wrapping fixnum semantics during differential custom-law testing.
[[nodiscard]] AlVal xao_ls_apply(auto op, auto vs) {
  if (al_is_null(vs)) {
    return nullptr;
  } else if ((al_eq(op, al_sym("+")) || al_eq(op, al_sym("-")) || al_eq(op, al_sym("*"))) &&
    al_is_null(al_tail(vs))) {
    if (al_eq(op, al_sym("-"))) {
      return al_cons(true, (int64_t{0} - al_head(vs)));
    } else {
      return al_cons(true, al_head(vs));
    }
  } else if (al_eq(op, al_sym("+")) || al_eq(op, al_sym("-")) || al_eq(op, al_sym("*"))) {
    return al_cons(true, xao_ls_fold(op, al_tail(vs), al_head(vs)));
  } else if (al_truthy(xao_ls_fix_op_p(op))) {
    if (al_is_pair(al_tail(vs)) && al_is_null(al_tail(al_tail(vs)))) {
      const auto a = xao_ls_fix_wrap(al_head(vs));
      const auto b = xao_ls_fix_wrap(al_head(al_tail(vs)));
      return al_cons(true, [&]() -> AlVal {
        if (al_eq(op, al_sym("fx+"))) {
          return xao_ls_fix_wrap((a + b));
        } else if (al_eq(op, al_sym("fx-"))) {
          return xao_ls_fix_wrap((a - b));
        } else if (al_eq(op, al_sym("fx*"))) {
          return xao_ls_fix_wrap((a * b));
        } else if (al_eq(op, al_sym("fxand"))) {
          return (a & b);
        } else if (al_eq(op, al_sym("fxor"))) {
          return (a | b);
        } else {
          return (a ^ b);
        }
      }());
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// pat: compiled pattern; returns (cons t int) or nil when not evaluable
[[nodiscard]] AlVal xao_ls_eval(auto pat, auto env) {
  const auto tag = al_head(pat);
  if (al_eq(tag, al_sym("pvar"))) {
    const auto v = al_get(env, al_tail(pat));
    if (al_is_null(v)) {
      return nullptr;
    } else {
      return al_cons(true, al_head(v));
    }
  } else if (al_eq(tag, al_sym("plit"))) {
    if (al_truthy(xao_int_lit_p(al_tail(pat)))) {
      return al_cons(true, al_tail(pat));
    } else {
      return nullptr;
    }
  } else if (al_eq(tag, al_sym("papp"))) {
    const auto vs = xao_ls_eval_args(al_nth(int64_t{2}, pat), env, nullptr);
    if (al_is_null(vs) && (!(al_is_null(al_nth(int64_t{2}, pat))))) {
      return nullptr;
    } else {
      return xao_ls_apply(al_nth(int64_t{1}, pat), vs);
    }
  } else {
    return nullptr;
  }
}

/// first thing in pat the evaluator cannot handle (operator name / literal text), or nil
[[nodiscard]] AlVal xao_ls_unsupported_args(auto args) {
  if (al_is_null(args)) {
    return nullptr;
  } else {
    const auto r = xao_ls_unsupported(al_head(args));
    if (al_truthy(r)) {
      return r;
    } else {
      return xao_ls_unsupported_args(al_tail(args));
    }
  }
}

/// Return the first operator or non-integer literal in a pattern that the differential law checker cannot evaluate.
[[nodiscard]] AlVal xao_ls_unsupported(auto pat) {
  const auto tag = al_head(pat);
  if (al_eq(tag, al_sym("pvar"))) {
    return nullptr;
  } else if (al_eq(tag, al_sym("plit"))) {
    if (al_truthy(xao_int_lit_p(al_tail(pat)))) {
      return nullptr;
    } else {
      return al_format_sexp(al_tail(pat));
    }
  } else if (al_eq(tag, al_sym("papp"))) {
    const auto op = al_nth(int64_t{1}, pat);
    if (al_eq(op, al_sym("+")) ||
      al_eq(op, al_sym("-")) ||
      al_eq(op, al_sym("*")) ||
      al_truthy(xao_ls_fix_op_p(op))) {
      return xao_ls_unsupported_args(al_nth(int64_t{2}, pat));
    } else {
      return al_str(op);
    }
  } else {
    return "?";
  }
}

/// value pool for sampling: index -> integer
[[nodiscard]] AlVal xao_ls_special(auto k) {
  const auto m = al_mod(k, int64_t{12});
  if (m == int64_t{0}) {
    return int64_t{0};
  } else if (m == int64_t{1}) {
    return int64_t{1};
  } else if (m == int64_t{2}) {
    return int64_t{-1};
  } else if (m == int64_t{3}) {
    return int64_t{1152921504606846975LL};
  } else if (m == int64_t{4}) {
    return int64_t{-1152921504606846976LL};
  } else if (m == int64_t{5}) {
    return int64_t{1152921504606846974LL};
  } else if (m == int64_t{6}) {
    return int64_t{-1152921504606846975LL};
  } else if (m == int64_t{7}) {
    return int64_t{2305843009213693952LL};
  } else if (m == int64_t{8}) {
    return int64_t{4611686018427387904LL};
  } else if (m == int64_t{9}) {
    return int64_t{2};
  } else if (m == int64_t{10}) {
    return int64_t{-2};
  } else {
    return int64_t{1073741824};
  }
}

/// Sample a single integer test value spanning small ints, fixnum boundaries, powers of two, and random 61-bit values.
[[nodiscard]] AlVal xao_ls_sample(auto s2, auto s3) {
  const auto kind = al_mod(al_div(s2, int64_t{16}), int64_t{5});
  const auto sel = al_mod(al_div(s2, int64_t{4096}), int64_t{4096});
  if (kind == int64_t{0}) {
    return (al_mod(sel, int64_t{41}) - int64_t{20});
  } else if (kind == int64_t{1}) {
    return xao_ls_special(sel);
  } else if (kind == int64_t{2}) {
    const auto p = xao_ls_pow2(al_mod(sel, int64_t{63}));
    const auto d = (al_mod(al_div(sel, int64_t{64}), int64_t{3}) - int64_t{1});
    const auto v = (p + d);
    if (al_mod(al_div(sel, int64_t{256}), int64_t{2}) == int64_t{0}) {
      return v;
    } else {
      return (int64_t{0} - v);
    }
  } else if (kind == int64_t{3}) {
    return xao_ls_fix_wrap(((s3 * int64_t{1073741824}) + s2));
  } else {
    return (al_mod(sel, int64_t{9}) - int64_t{4});
  }
}

/// Generate a deterministic pseudo-random integer assignment for all pattern variables of a custom law.
[[nodiscard]] AlVal xao_ls_assign(auto vars, auto seed, auto env) {
  if (al_is_null(vars)) {
    return env;
  } else {
    const auto s2 = al_mod(((seed * int64_t{1103515245}) + int64_t{12345}), int64_t{2147483648LL});
    const auto s3 = al_mod(((s2 * int64_t{1103515245}) + int64_t{12345}), int64_t{2147483648LL});
    const auto v = xao_ls_sample(s2, s3);
    return xao_ls_assign(al_tail(vars), s3, al_put(env, al_head(vars), al_list(v)));
  }
}

/// Run one differential trial comparing LHS and RHS values of a custom law (1=eq, -1=differ, 0=unevaluable).
[[nodiscard]] AlVal xao_ls_trial(auto law, auto i) {
  const auto env = xao_ls_assign(
    xao_law_vars(al_narrow<std::vector<AlVal>>(law)),
    (int64_t{977} + (i * int64_t{7919})),
    AlMap{}
  );
  const auto l = xao_ls_eval(xao_law_lhs(al_narrow<std::vector<AlVal>>(law)), env);
  const auto r = xao_ls_eval(xao_law_rhs(al_narrow<std::vector<AlVal>>(law)), env);
  if (al_is_null(l) || al_is_null(r)) {
    return int64_t{0};
  } else if (al_tail(l) == al_tail(r)) {
    return int64_t{1};
  } else {
    return int64_t{-1};
  }
}

/// returns nil when ok / not checkable, else an error string
[[nodiscard]] AlVal xao_law_sanity_loop(auto law, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto r = xao_ls_trial(law, i);
    if (r == int64_t{-1}) {
      return al_cat("custom law ", al_str(xao_law_name(al_narrow<std::vector<AlVal>>(law))), " rejected: its two sides differ on an integer assignment (randomised differential check)");
    } else if (r == int64_t{0}) {
      return nullptr;
    } else {
      return xao_law_sanity_loop(law, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Run 512 randomized differential integer trials to reject blatantly unsound custom rewrite laws.
[[nodiscard]] AlVal xao_law_sanity(auto law) {
  return xao_law_sanity_loop(law, int64_t{0}, int64_t{512});
}

/// stderr note for a law the check cannot evaluate (it stays trusted)
// effects: (!io !fs)
[[nodiscard]] AlVal xao_law_unchecked_note(auto law) {
  const auto u = [&]() -> AlVal {
    const auto a = xao_ls_unsupported(xao_law_lhs(al_narrow<std::vector<AlVal>>(law)));
    if (al_truthy(a)) {
      return a;
    } else {
      return xao_ls_unsupported(xao_law_rhs(al_narrow<std::vector<AlVal>>(law)));
    }
  }();
  if (al_is_null(u)) {
    return nullptr;
  } else {
    return xao_write_stderr(al_cat("custom law ", al_str(xao_law_name(al_narrow<std::vector<AlVal>>(law))), ": not checked (uses unsupported operator ", u, "); trusted\n"));
  }
}

/// Parse custom law forms, rejecting built-in name collisions, reserved space-led names (the Wave-T15 literal-get
/// sentinel) and laws failing the differential sanity check.
[[nodiscard]] std::pair<bool, AlVal> xao_parse_law_forms_loop(std::vector<AlVal> forms, XaoSymSet bmap, std::vector<std::vector<AlVal>> acc) {
  if (al_list_empty(forms)) {
    return std::pair<bool, AlVal>{true, al_reverse(acc)};
  } else {
    return xao_let_ok(
      law(xao_parse_law_form(al_head(forms)))(),
      [&]() -> AlVal {
        const auto lname = xao_law_name(law);
        if (al_eq(lname, al_sym("const-fold")) ||
          al_has(bmap, lname) ||
          al_truthy(xao_t15_space_name_p(al_str(lname)))) {
          return al_cons(nullptr, al_cat("custom law name collides with built-in law: ", al_str(lname)));
        } else {
          const auto bad = xao_law_sanity(law);
          if (al_is_null(bad)) {
            return xao_parse_law_forms_loop(al_tail(forms), bmap, al_cons(law, acc));
          } else {
            return al_cons(nullptr, bad);
          }
        }
      }()
    );
  }
}

/// Parse and sanity-check a list of custom law forms against the built-in law name table, rejecting improper/dotted lists.
[[nodiscard]] std::pair<bool, AlVal> xao_parse_law_forms(std::vector<AlVal> forms) {
  const auto bad = xao_improper_code(forms);
  if (!al_is_null(bad)) {
    return std::pair<bool, AlVal>{nullptr, al_cat("invalid law form (improper/dotted list not allowed): ", al_format_sexp(bad))};
  } else {
    return xao_parse_law_forms_loop(forms, xao_builtin_law_names_map(), {});
  }
}

/// Read, parse, and sanity-check a custom --laws file.
// effects: (!fs-ro !try)
[[nodiscard]] std::pair<bool, AlVal> xao_load_laws_file(std::string path) {
  if (!al_truthy(xao_mod_file_p(path))) {
    return std::pair<bool, AlVal>{nullptr, al_cat("laws file not found: ", path)};
  } else {
    const auto rd = al_try([=]() -> AlVal {
      return al_read_file(path);
    });
    if (!(al_eq(al_at_c<0>(rd), al_sym("ok")))) {
      return std::pair<bool, AlVal>{nullptr, al_cat("cannot read file: ", path)};
    } else {
      const auto pres = xao_parse_lisp(al_at_c<1>(rd));
      if (al_is_null(al_head(pres))) {
        return std::pair<bool, AlVal>{nullptr, al_cat("failed to parse laws file ", path, ": ", al_tail(pres))};
      } else {
        return xao_parse_law_forms(al_tail(pres));
      }
    }
  }
}

/// Emit the name-only view from the same declarations without expanding the law forms.
// macro
[[nodiscard]] AlVal xao_law_suite_names(const std::vector<AlVal>& laws) {
  if (al_list_empty(laws)) {
    return nullptr;
  } else {
    return al_quasiquote(sexp(
      al_sym("cons"),
      sexp(al_sym("quote"), al_unquote(al_head(al_tail(al_head(laws))))),
      sexp(al_sym("xao-law-suite-names"), al_unquote_splice(al_tail(laws)))
    ));
  }
}

/// Preserve the original law construction while deriving the name list from the same declarations.
// macro
[[nodiscard]] AlVal xao_builtin_law_suite(auto bindings, const std::vector<AlVal>& laws) {
  return al_quasiquote(sexp(
    al_sym("progn"),
    sexp(
      al_sym("def"),
      al_sym("xao-builtin-law-names"),
      nullptr,
      sexp(al_sym("xao-law-suite-names"), al_unquote_splice(laws))
    ),
    sexp(
      al_sym("def"),
      al_sym("xao-builtin-laws"),
      nullptr,
      sexp(al_sym("let"), al_unquote(bindings), sexp(al_sym("list"), al_unquote_splice(laws)))
    )
  ));
}

[[maybe_unused]] static const int xar_init_47 = []() -> int {
  (void)(xao_builtin_law_suite(
    (rx_fix(al_list(al_cons(al_sym("x"), al_sym("fix")))))(rx_tint(al_list(al_cons(al_sym("x"), al_sym("total-int")))), rx_tfix(al_list(al_cons(al_sym("x"), al_sym("total-fix")))), rxy_fix_int(al_list(al_cons(al_sym("x"), al_sym("fix")), al_cons(al_sym("y"), al_sym("total-int")))), rxy_tint(
      al_list(
        al_cons(al_sym("x"), al_sym("total-int")),
        al_cons(al_sym("y"), al_sym("total-int"))
      )
    ), rxy_fix(al_list(al_cons(al_sym("x"), al_sym("fix")), al_cons(al_sym("y"), al_sym("total-fix")))), rxy_tfix(
      al_list(
        al_cons(al_sym("x"), al_sym("total-fix")),
        al_cons(al_sym("y"), al_sym("total-fix"))
      )
    ), rxyz_tint(
      al_list(
        al_cons(al_sym("x"), al_sym("total-int")),
        al_cons(al_sym("y"), al_sym("total-int")),
        al_cons(al_sym("z"), al_sym("total-int"))
      )
    ), rxyz_tfix(
      al_list(
        al_cons(al_sym("x"), al_sym("total-fix")),
        al_cons(al_sym("y"), al_sym("total-fix")),
        al_cons(al_sym("z"), al_sym("total-fix"))
      )
    ), rc_total(al_list(al_cons(al_sym("c"), al_sym("total")))), rxs_total(al_list(al_cons(al_sym("xs"), al_sym("total")))), rab_total(al_list(al_cons(al_sym("a"), al_sym("total")), al_cons(al_sym("b"), al_sym("total"))))),
    xao_def_law(add_zero_r, nullptr, x(), (x + int64_t{0}), x, nullptr, nullptr, rx_fix),
    xao_def_law(add_zero_l, nullptr, x(), (int64_t{0} + x), x, nullptr, nullptr, rx_fix),
    xao_def_law(sub_zero_r, nullptr, x(), (x - int64_t{0}), x, nullptr, nullptr, rx_fix),
    xao_def_law(sub_self, nullptr, x(), (x - x), int64_t{0}, x(), nullptr, rx_tint),
    xao_def_law(mul_one_r, nullptr, x(), (x * int64_t{1}), x, nullptr, nullptr, rx_fix),
    xao_def_law(mul_one_l, nullptr, x(), (int64_t{1} * x), x, nullptr, nullptr, rx_fix),
    xao_def_law(
      mul_zero_r,
      nullptr,
      x(),
      (x * int64_t{0}),
      int64_t{0},
      x(),
      nullptr,
      rx_tint
    ),
    xao_def_law(
      mul_zero_l,
      nullptr,
      x(),
      (int64_t{0} * x),
      int64_t{0},
      x(),
      nullptr,
      rx_tint
    ),
    xao_def_law(add_sub_cancel, nullptr, x(y), ((x - y) + y), x, y(), nullptr, rxy_fix_int),
    xao_def_law(sub_add_cancel, nullptr, x(y), ((x + y) - y), x, y(), nullptr, rxy_fix_int),
    xao_def_law(
      fxadd_zero_r,
      nullptr,
      x(),
      al_fx_add(x, int64_t{0}),
      x,
      nullptr,
      nullptr,
      rx_fix
    ),
    xao_def_law(
      fxadd_zero_l,
      nullptr,
      x(),
      al_fx_add(int64_t{0}, x),
      x,
      nullptr,
      nullptr,
      rx_fix
    ),
    xao_def_law(
      fxsub_zero_r,
      nullptr,
      x(),
      al_fx_sub(x, int64_t{0}),
      x,
      nullptr,
      nullptr,
      rx_fix
    ),
    xao_def_law(
      fxsub_self,
      nullptr,
      x(),
      al_fx_sub(x, x),
      int64_t{0},
      x(),
      nullptr,
      rx_tfix
    ),
    xao_def_law(
      fxadd_sub_cancel,
      nullptr,
      x(y),
      al_fx_add(al_fx_sub(x, y), y),
      x,
      y(),
      nullptr,
      rxy_fix
    ),
    xao_def_law(
      fxsub_add_cancel,
      nullptr,
      x(y),
      al_fx_sub(al_fx_add(x, y), y),
      x,
      y(),
      nullptr,
      rxy_fix
    ),
    xao_def_law(
      fxmul_one_r,
      nullptr,
      x(),
      al_fx_mul(x, int64_t{1}),
      x,
      nullptr,
      nullptr,
      rx_fix
    ),
    xao_def_law(
      fxmul_one_l,
      nullptr,
      x(),
      al_fx_mul(int64_t{1}, x),
      x,
      nullptr,
      nullptr,
      rx_fix
    ),
    xao_def_law(
      fxmul_zero_r,
      nullptr,
      x(),
      al_fx_mul(x, int64_t{0}),
      int64_t{0},
      x(),
      nullptr,
      rx_tfix
    ),
    xao_def_law(
      fxmul_zero_l,
      nullptr,
      x(),
      al_fx_mul(int64_t{0}, x),
      int64_t{0},
      x(),
      nullptr,
      rx_tfix
    ),
    xao_def_law(fxmul_2_r, nullptr, x(), al_fx_mul(x, int64_t{2}), al_shl(x, int64_t{1})),
    xao_def_law(fxmul_4_r, nullptr, x(), al_fx_mul(x, int64_t{4}), al_shl(x, int64_t{2})),
    xao_def_law(fxmul_8_r, nullptr, x(), al_fx_mul(x, int64_t{8}), al_shl(x, int64_t{3})),
    xao_def_law(fxmul_2_l, nullptr, x(), al_fx_mul(int64_t{2}, x), al_shl(x, int64_t{1})),
    xao_def_law(fxmul_4_l, nullptr, x(), al_fx_mul(int64_t{4}, x), al_shl(x, int64_t{2})),
    xao_def_law(fxmul_8_l, nullptr, x(), al_fx_mul(int64_t{8}, x), al_shl(x, int64_t{3})),
    xao_def_law(
      fxand_zero_r,
      nullptr,
      x(),
      (x & int64_t{0}),
      int64_t{0},
      x(),
      nullptr,
      rx_tfix
    ),
    xao_def_law(
      fxand_zero_l,
      nullptr,
      x(),
      (int64_t{0} & x),
      int64_t{0},
      x(),
      nullptr,
      rx_tfix
    ),
    xao_def_law(fxor_zero_r, nullptr, x(), (x | int64_t{0}), x, nullptr, nullptr, rx_fix),
    xao_def_law(fxor_zero_l, nullptr, x(), (int64_t{0} | x), x, nullptr, nullptr, rx_fix),
    xao_def_law(fxxor_zero_r, nullptr, x(), (x ^ int64_t{0}), x, nullptr, nullptr, rx_fix),
    xao_def_law(fxxor_zero_l, nullptr, x(), (int64_t{0} ^ x), x, nullptr, nullptr, rx_fix),
    xao_def_law(fxxor_self, nullptr, x(), (x ^ x), int64_t{0}, x(), nullptr, rx_tfix),
    xao_def_law(
      fxshl_zero,
      nullptr,
      x(),
      al_shl(x, int64_t{0}),
      x,
      nullptr,
      nullptr,
      rx_fix
    ),
    xao_def_law(
      fxshr_zero,
      nullptr,
      x(),
      al_shr(x, int64_t{0}),
      x,
      nullptr,
      nullptr,
      rx_fix
    ),
    xao_def_law(add_comm, true, x(y), (x + y), (y + x), x(y), x(y), rxy_tint, rxy_tint),
    xao_def_law(
      add_assoc,
      true,
      x(y, z),
      ((x + y) + z),
      (x + (y + z)),
      x(y, z),
      x(y, z),
      rxyz_tint,
      rxyz_tint
    ),
    xao_def_law(mul_comm, true, x(y), (x * y), (y * x), x(y), x(y), rxy_tint, rxy_tint),
    xao_def_law(
      mul_distrib,
      true,
      x(y, z),
      (x * (y + z)),
      ((x * y) + (x * z)),
      x(y, z),
      x(y, z),
      rxyz_tint,
      rxyz_tint
    ),
    xao_def_law(
      fxadd_comm,
      true,
      x(y),
      al_fx_add(x, y),
      al_fx_add(y, x),
      x(y),
      x(y),
      rxy_tfix,
      rxy_tfix
    ),
    xao_def_law(
      fxadd_assoc,
      true,
      x(y, z),
      al_fx_add(al_fx_add(x, y), z),
      al_fx_add(x, al_fx_add(y, z)),
      x(y, z),
      x(y, z),
      rxyz_tfix,
      rxyz_tfix
    ),
    xao_def_law(
      fxmul_comm,
      true,
      x(y),
      al_fx_mul(x, y),
      al_fx_mul(y, x),
      x(y),
      x(y),
      rxy_tfix,
      rxy_tfix
    ),
    xao_def_law(
      fxmul_distrib,
      true,
      x(y, z),
      al_fx_mul(x, al_fx_add(y, z)),
      al_fx_add(al_fx_mul(x, y), al_fx_mul(x, z)),
      x(y, z),
      x(y, z),
      rxyz_tfix,
      rxyz_tfix
    ),
    xao_def_law(
      if_true,
      nullptr,
      a(b),
      al_if(true, [&]() { return a; }, [&]() { return b; }),
      a
    ),
    xao_def_law(
      if_false,
      nullptr,
      a(b),
      al_if(false, [&]() { return a; }, [&]() { return b; }),
      b
    ),
    xao_def_law(
      if_same,
      nullptr,
      c(a),
      al_if(al_truthy(c), [&]() { return a; }, [&]() { return a; }),
      a,
      c(a),
      nullptr,
      rc_total
    ),
    xao_def_law(and_true, nullptr, x(), al_and(true, [&]() -> AlVal { return x; }), x),
    xao_def_law(
      and_false,
      nullptr,
      x(),
      al_and(nullptr, [&]() -> AlVal { return x; }),
      nullptr
    ),
    xao_def_law(or_false, nullptr, x(), al_or(nullptr, [&]() -> AlVal { return x; }), x),
    xao_def_law(or_true, nullptr, x(), al_or(true, [&]() -> AlVal { return x; }), true),
    xao_def_law(
      append_nil_l,
      nullptr,
      xs(),
      al_append(nullptr, xs),
      xs,
      nullptr,
      nullptr,
      rxs_total
    ),
    xao_def_law(car_cons, nullptr, a(b), al_head(al_cons(a, b)), a, b(), nullptr, rab_total),
    xao_def_law(cdr_cons, nullptr, a(b), al_tail(al_cons(a, b)), b, a(), nullptr, rab_total)
  ));
  return 0;
}();

/// Return true if an operator supports constant folding in the e-graph and proof verifier: fixnum ops only, since the
/// compiler types generic + - * results as `any` and a folded i64 literal could expose a static type error.
[[nodiscard]] AlVal xao_const_fold_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("fx+"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx-"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx*"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Folding to a boxed literal can change identity through constant pooling.
[[nodiscard]] AlVal xao_fold_fixnum_result(auto r) {
  if (al_truthy(xao_fixnum_fits(r))) {
    return al_cons(true, r);
  } else {
    return al_cons(nullptr, nullptr);
  }
}

/// Evaluate a binary fixnum-op constant fold when both operands are integers and the result fits in a tagged fixnum
/// (generic + - * never fold: see xao-const-fold-op-p).
[[nodiscard]] AlVal xao_eval_const_fold(auto op, auto a, auto b) {
  if (!(al_truthy(xao_int_lit_p(a)) && al_truthy(xao_int_lit_p(b)))) {
    return al_cons(nullptr, nullptr);
  } else {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("fx+"))) {
      return xao_fold_fx_bin(_plus_, a, b);
    } else if (al_equal(xar_case_k, al_sym("fx-"))) {
      return xao_fold_fx_bin(v_, a, b);
    } else if (al_equal(xar_case_k, al_sym("fx*"))) {
      return xao_fold_fx_bin(_star_, a, b);
    } else {
      return al_cons(nullptr, nullptr);
    }
  }
}

/// Generic + - * fold for the root exception and proof emission only (the compiler types generic arithmetic as `any`,
/// so a folded fixnum literal is safe only where the declared return type is i64).
[[nodiscard]] AlVal xao_eval_generic_fold(auto op, auto a, auto b) {
  if (!(al_truthy(xao_int_lit_p(a)) && al_truthy(xao_int_lit_p(b)))) {
    return al_cons(nullptr, nullptr);
  } else {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("+"))) {
      return xao_fold_fixnum_result((a + b));
    } else if (al_equal(xar_case_k, al_sym("-"))) {
      return xao_fold_fixnum_result((a - b));
    } else if (al_equal(xar_case_k, al_sym("*"))) {
      return xao_fold_fixnum_result((a * b));
    } else {
      return al_cons(nullptr, nullptr);
    }
  }
}

/// Match a list of compiled patterns pointwise against a list of S-expression arguments.
[[nodiscard]] AlVal xao_match_sexp_list(auto pats, auto exprs, auto env) {
  if (al_is_null(pats) && al_is_null(exprs)) {
    return al_cons(true, env);
  } else if (al_is_null(pats) || al_is_null(exprs)) {
    return nullptr;
  } else {
    const auto r1 = xao_match_sexp(al_head(pats), al_head(exprs), env);
    if (al_is_null(r1)) {
      return nullptr;
    } else {
      return xao_match_sexp_list(al_tail(pats), al_tail(exprs), al_tail(r1));
    }
  }
}

/// Match a compiled law pattern against a concrete S-expression for zero-trust proof step verification.
[[nodiscard]] AlVal xao_match_sexp(auto pat, auto expr, auto env) {
  const auto tag = al_head(pat);
  if (al_eq(tag, al_sym("pvar"))) {
    const auto v = al_tail(pat);
    if (al_has(env, v)) {
      if (al_equal(al_get(env, v), expr)) {
        return al_cons(true, env);
      } else {
        return nullptr;
      }
    } else {
      return al_cons(true, al_put(env, v, expr));
    }
  } else if (al_eq(tag, al_sym("plit"))) {
    if (al_equal(al_tail(pat), expr)) {
      return al_cons(true, env);
    } else {
      return nullptr;
    }
  } else if (al_eq(tag, al_sym("papp"))) {
    if (al_is_pair(expr) &&
      al_is_sym(al_head(expr)) &&
      al_eq(al_head(expr), al_nth(int64_t{1}, pat)) &&
      al_truthy(xao_proper_list_p(al_tail(expr)))) {
      return xao_match_sexp_list(al_nth(int64_t{2}, pat), al_tail(expr), env);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Instantiate a list of compiled argument patterns under a matched substitution environment.
[[nodiscard]] AlVal xao_subst_sexp_list(auto pats, auto env, auto acc) {
  if (al_is_null(pats)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xao_let_ok(
      (v(xao_subst_sexp(al_head(pats), env)))(),
      xao_subst_sexp_list(al_tail(pats), env, al_cons(v, acc))
    );
  }
}

/// Instantiate a compiled RHS pattern under a matched substitution environment to check a proof step.
[[nodiscard]] AlVal xao_subst_sexp(auto pat, auto env) {
  const auto tag = al_head(pat);
  if (al_eq(tag, al_sym("pvar"))) {
    const auto v = al_tail(pat);
    if (al_has(env, v)) {
      return al_cons(true, al_get(env, v));
    } else {
      return al_cons(nullptr, nullptr);
    }
  } else if (al_eq(tag, al_sym("plit"))) {
    return al_cons(true, al_tail(pat));
  } else if (al_eq(tag, al_sym("papp"))) {
    return xao_let_ok(
      (args(xao_subst_sexp_list(al_nth(int64_t{2}, pat), env, nullptr)))(),
      al_cons(true, al_cons(al_nth(int64_t{1}, pat), args))
    );
  } else {
    return al_cons(nullptr, nullptr);
  }
}

/// Return true if an expression is an exact integer literal (excluding f64 floats).
[[nodiscard]] AlVal xao_int_lit_p(auto expr) {
  return (al_is_int(expr) && (!al_is_f64(expr)));
}

/// Return true if a variable is statically known to hold a 61-bit fixnum.
[[nodiscard]] bool xao_var_is_fix_p(AlSym s, XaoSymAnyMap int_vars) {
  const auto k = al_map_get_or(int_vars, s, nullptr);
  return (al_eq(k, al_sym("fix")) || al_eq(k, true));
}

/// Return true if a variable is statically known to hold an exact integer (fixnum, BigInt, or a declared `int`).
[[nodiscard]] bool xao_var_is_int_p(AlSym s, XaoSymAnyMap int_vars) {
  const auto k = al_map_get_or(int_vars, s, nullptr);
  return (al_eq(k, al_sym("int")) ||
    al_eq(k, al_sym("fix")) ||
    al_eq(k, al_sym("exact-int")) ||
    al_eq(k, true));
}

/// Return true if a symbol carries a fail-closed `int`/`num` fact: a binder of declared static type `int` or `num`,
/// or the name of a callee or field accessor whose declared result type is one of them. An exact integer carries no
/// fix61 range and a `num` may be a float, so no fixnum-only rewrite may observe either.
[[nodiscard]] bool xao_var_is_nonfix_typed_p(AlSym s, XaoSymAnyMap int_vars) {
  const auto k = al_map_get_or(int_vars, s, nullptr);
  return (al_eq(k, al_sym("exact-int")) ||
    al_eq(k, al_sym("num")) ||
    al_eq(k, al_sym("ret-exact-int")) ||
    al_eq(k, al_sym("ret-num")));
}

/// Return true if a symbol carries a `num` fact, as a binder of declared type `num` or as the name of a callee or
/// field accessor whose declared result type is `num`.
[[nodiscard]] bool xao_var_is_num_typed_p(AlSym s, XaoSymAnyMap int_vars) {
  const auto k = al_map_get_or(int_vars, s, nullptr);
  return (al_eq(k, al_sym("num")) || al_eq(k, al_sym("ret-num")));
}

/// Return true if a variable is statically known to hold a proper list.
[[nodiscard]] bool xao_var_is_list_p(AlSym s, XaoSymAnyMap int_vars) {
  return al_truthy(xao_ivk_list_p(al_map_get_or(int_vars, s, nullptr)));
}

/// Return the final element of a non-empty proper list.
template <typename A = AlVal>
[[nodiscard]] A xao_last_elem(std::vector<A> xs) {
  if (al_list_empty(al_tail(xs))) {
    return al_head(xs);
  } else {
    return xao_last_elem(al_tail(xs));
  }
}

/// Return true if an operator is one of the 61-bit fixnum arithmetic or bitwise ops.
[[nodiscard]] AlVal xao_fix_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("fx+"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx-"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx*"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxand"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxor"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxxor"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxshl"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxshr"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Return true if a unary operator always returns an integer when it does not trap.
[[nodiscard]] AlVal xao_int_ret1_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("len"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("length"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("string-length"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-len"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("map-len"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("char-code"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Verify that every argument expression produces an exact integer result.
[[nodiscard]] AlVal xao_int_expr_list_p(auto args, auto shadow, auto int_vars) {
  if (al_is_null(args)) {
    return true;
  } else if (al_truthy(xao_int_result_p(al_head(args), shadow, int_vars))) {
    return xao_int_expr_list_p(al_tail(args), shadow, int_vars);
  } else {
    return nullptr;
  }
}

/// Conservatively prove that an expression evaluates to an exact integer whenever it does not trap.
[[nodiscard]] AlVal xao_int_result_p(auto expr, auto shadow, auto int_vars) {
  if (al_truthy(xao_int_lit_p(expr))) {
    return true;
  } else if (al_is_sym(expr)) {
    return xao_var_is_int_p(al_narrow<AlSym>(expr), al_narrow<XaoSymAnyMap>(int_vars));
  } else if (al_is_pair(expr) && al_is_sym(al_head(expr)) && al_truthy(xao_proper_list_p(expr))) {
    const auto op = al_head(expr);
    const auto alen = xao_proper_list_len(al_tail(expr));
    if (al_has(shadow, op)) {
      return nullptr;
    } else if (al_truthy(xao_fix_op_p(op))) {
      return ((alen == int64_t{2}) || (al_eq(op, al_sym("fx-")) && (alen == int64_t{1})));
    } else if (al_truthy(xao_int_ret1_op_p(op))) {
      return (alen == int64_t{1});
    } else if (al_eq(op, al_sym("+")) || al_eq(op, al_sym("-")) || al_eq(op, al_sym("*"))) {
      return al_and(
        ((alen == int64_t{2}) || (al_eq(op, al_sym("-")) && (alen == int64_t{1}))),
        [&]() -> AlVal {
          return xao_int_expr_list_p(al_tail(expr), shadow, int_vars);
        }
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Conservatively prove that an expression evaluates to a 61-bit fixnum (safe for eq identity preservation).
[[nodiscard]] AlVal xao_fix_result_p(auto expr, auto shadow, auto int_vars) {
  if (al_truthy(xao_int_lit_p(expr))) {
    return xao_fixnum_fits(expr);
  } else if (al_is_sym(expr)) {
    return xao_var_is_fix_p(al_narrow<AlSym>(expr), al_narrow<XaoSymAnyMap>(int_vars));
  } else if (al_is_pair(expr) && al_is_sym(al_head(expr)) && al_truthy(xao_proper_list_p(expr))) {
    const auto op = al_head(expr);
    const auto alen = xao_proper_list_len(al_tail(expr));
    return al_and(
      (!(al_has(shadow, op))),
      [&]() -> AlVal {
        return al_and(
          xao_fix_op_p(op),
          [&]() -> AlVal {
            return ((alen == int64_t{2}) || (al_eq(op, al_sym("fx-")) && (alen == int64_t{1})));
          }
        );
      }
    );
  } else {
    return nullptr;
  }
}

/// Verify that every expression in a list is both total (trap-free) and produces a 61-bit fixnum.
[[nodiscard]] AlVal xao_total_fix_list_p(auto args, auto shadow, auto int_vars) {
  if (al_is_null(args)) {
    return true;
  } else if (al_truthy(xao_total_fix_p(al_head(args), shadow, int_vars))) {
    return xao_total_fix_list_p(al_tail(args), shadow, int_vars);
  } else {
    return nullptr;
  }
}

/// Prove that an expression evaluates without trapping to a 61-bit fixnum.
[[nodiscard]] AlVal xao_total_fix_p(auto expr, auto shadow, auto int_vars) {
  if (al_truthy(xao_int_lit_p(expr))) {
    return xao_fixnum_fits(expr);
  } else if (al_is_sym(expr)) {
    return xao_var_is_fix_p(al_narrow<AlSym>(expr), al_narrow<XaoSymAnyMap>(int_vars));
  } else if (al_is_pair(expr) && al_is_sym(al_head(expr)) && al_truthy(xao_proper_list_p(expr))) {
    const auto op = al_head(expr);
    const auto args = al_tail(expr);
    if (al_has(shadow, op) || (!al_truthy(xao_fix_op_p(op)))) {
      return nullptr;
    } else {
      const auto alen = xao_proper_list_len(args);
      return al_and(
        ((alen == int64_t{2}) || (al_eq(op, al_sym("fx-")) && (alen == int64_t{1}))),
        [&]() -> AlVal {
          return xao_total_fix_list_p(args, shadow, int_vars);
        }
      );
    }
  } else {
    return nullptr;
  }
}

/// Verify that every expression in a list is both total (trap-free) and produces an exact integer.
[[nodiscard]] AlVal xao_total_int_list_p(auto args, auto shadow, auto int_vars) {
  if (al_is_null(args)) {
    return true;
  } else if (al_truthy(xao_total_int_p(al_head(args), shadow, int_vars))) {
    return xao_total_int_list_p(al_tail(args), shadow, int_vars);
  } else {
    return nullptr;
  }
}

/// Prove that an expression evaluates without trapping to an exact integer.
[[nodiscard]] AlVal xao_total_int_p(auto expr, auto shadow, auto int_vars) {
  if (al_truthy(xao_int_lit_p(expr))) {
    return true;
  } else if (al_is_sym(expr)) {
    return xao_var_is_int_p(al_narrow<AlSym>(expr), al_narrow<XaoSymAnyMap>(int_vars));
  } else if (al_is_pair(expr) && al_is_sym(al_head(expr)) && al_truthy(xao_proper_list_p(expr))) {
    const auto op = al_head(expr);
    const auto args = al_tail(expr);
    if (al_has(shadow, op)) {
      return nullptr;
    } else if (al_eq(op, al_sym("+")) || al_eq(op, al_sym("-")) || al_eq(op, al_sym("*"))) {
      const auto alen = xao_proper_list_len(args);
      return al_and(
        ((alen == int64_t{2}) || (al_eq(op, al_sym("-")) && (alen == int64_t{1}))),
        [&]() -> AlVal {
          return xao_total_int_list_p(args, shadow, int_vars);
        }
      );
    } else if (al_truthy(xao_fix_op_p(op))) {
      const auto alen = xao_proper_list_len(args);
      return al_and(
        ((alen == int64_t{2}) || (al_eq(op, al_sym("fx-")) && (alen == int64_t{1}))),
        [&]() -> AlVal {
          return xao_total_fix_list_p(args, shadow, int_vars);
        }
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Conservatively prove that an expression produces a proper list whenever it does not trap.
[[nodiscard]] AlVal xao_list_result_p(auto expr, auto shadow, auto int_vars) {
  if (al_is_null(expr)) {
    return (!(al_has(shadow, al_sym("__xa_nil_sym"))));
  } else if (al_is_sym(expr)) {
    return xao_var_is_list_p(al_narrow<AlSym>(expr), al_narrow<XaoSymAnyMap>(int_vars));
  } else if (al_is_pair(expr) && al_is_sym(al_head(expr)) && al_truthy(xao_proper_list_p(expr))) {
    const auto op = al_head(expr);
    if (al_eq(op, al_sym("quote"))) {
      return al_and(
        xao_list_len_eq(expr, int64_t{2}),
        [&]() -> AlVal {
          return xao_proper_list_p(al_head(al_tail(expr)));
        }
      );
    } else if (al_has(shadow, op)) {
      return nullptr;
    } else if (al_eq(op, al_sym("list"))) {
      return true;
    } else if (al_eq(op, al_sym("reverse"))) {
      return xao_list_len_eq(al_tail(expr), int64_t{1});
    } else if (al_eq(op, al_sym("cons"))) {
      return al_and(
        xao_list_len_eq(al_tail(expr), int64_t{2}),
        [&]() -> AlVal {
          return xao_list_result_p(al_nth(int64_t{2}, expr), shadow, int_vars);
        }
      );
    } else if (al_eq(op, al_sym("append"))) {
      const auto args = al_tail(expr);
      if (al_is_null(args)) {
        return true;
      } else {
        return xao_list_result_p(xao_last_elem(args), shadow, int_vars);
      }
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Return true if a unary type/boolean predicate never traps on any Alien value.
[[nodiscard]] AlVal xao_total_pred1_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("not"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("null"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("pairp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("numberp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("stringp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("symbolp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("mapp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("pidp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f64p"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f64-vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vecp"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Return true if an operator is a binary exact-integer comparison (<, >, <=, >=, =).
[[nodiscard]] AlVal xao_total_cmp_int_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("<"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym(">"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("<="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym(">="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("="))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Return true if an operator is a binary fixnum comparison (fx<, fx>, fx<=, fx>=, fx=).
[[nodiscard]] AlVal xao_total_cmp_fix_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("fx<"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx>"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx<="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx>="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx="))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Verify that every expression in a list is guaranteed not to trap under type/effect context `tctx`.
[[nodiscard]] AlVal xao_total_expr_list_ctx_p(auto args, auto shadow, auto int_vars, auto tctx) {
  if (al_is_null(args)) {
    return true;
  } else if (al_truthy(xao_total_expr_ctx_p(al_head(args), shadow, int_vars, tctx))) {
    return xao_total_expr_list_ctx_p(al_tail(args), shadow, int_vars, tctx);
  } else {
    return nullptr;
  }
}

/// Conservatively prove that an expression terminates without trapping and references only in-scope variables under `tctx`.
[[nodiscard]] AlVal xao_total_expr_ctx_p(auto expr, auto shadow, auto int_vars, auto tctx) {
  if (!al_is_pair(expr)) {
    if (al_is_sym(expr) && (!(al_eq(expr, true))) && (!al_is_null(expr))) {
      const auto ivk = al_map_get_or(int_vars, expr, nullptr);
      return (al_eq(al_map_get_or(shadow, expr, nullptr), true) ||
        ((!al_is_null(ivk)) && (!al_truthy(xao_ivk_non_int_p(ivk)))));
    } else {
      return true;
    }
  } else if (!(al_is_sym(al_head(expr)) && al_truthy(xao_proper_list_p(expr)))) {
    return nullptr;
  } else {
    const auto op = al_head(expr);
    const auto args = al_tail(expr);
    if (al_eq(op, al_sym("quote"))) {
      return xao_list_len_eq(args, int64_t{1});
    } else if (al_eq(op, al_sym("if"))) {
      const auto alen = xao_proper_list_len(args);
      return al_and(
        ((alen == int64_t{2}) || (alen == int64_t{3})),
        [&]() -> AlVal {
          return xao_total_expr_list_ctx_p(args, shadow, int_vars, tctx);
        }
      );
    } else if (al_eq(op, al_sym("and")) || al_eq(op, al_sym("or")) || al_eq(op, al_sym("progn"))) {
      return xao_total_expr_list_ctx_p(args, shadow, int_vars, tctx);
    } else if (al_has(shadow, op)) {
      return nullptr;
    } else {
      const auto alen = xao_proper_list_len(args);
      if (al_truthy(xao_total_pred1_op_p(op))) {
        return al_and(
          (alen == int64_t{1}),
          [&]() -> AlVal {
            return xao_total_expr_list_ctx_p(args, shadow, int_vars, tctx);
          }
        );
      } else if (al_eq(op, al_sym("eq")) || al_eq(op, al_sym("cons")) || al_eq(op, al_sym("append"))) {
        return al_and(
          (alen == int64_t{2}),
          [&]() -> AlVal {
            return xao_total_expr_list_ctx_p(args, shadow, int_vars, tctx);
          }
        );
      } else if (al_eq(op, al_sym("reverse"))) {
        return al_and(
          (alen == int64_t{1}),
          [&]() -> AlVal {
            return xao_total_expr_list_ctx_p(args, shadow, int_vars, tctx);
          }
        );
      } else if (al_eq(op, al_sym("list")) || al_eq(op, al_sym("vec"))) {
        return xao_total_expr_list_ctx_p(args, shadow, int_vars, tctx);
      } else if (al_eq(op, al_sym("+")) || al_eq(op, al_sym("-")) || al_eq(op, al_sym("*"))) {
        return al_and(
          ((alen == int64_t{2}) || (al_eq(op, al_sym("-")) && (alen == int64_t{1}))),
          [&]() -> AlVal {
            return xao_total_int_list_p(args, shadow, int_vars);
          }
        );
      } else if (al_truthy(xao_total_cmp_int_op_p(op))) {
        return al_and(
          (alen == int64_t{2}),
          [&]() -> AlVal {
            return xao_total_int_list_p(args, shadow, int_vars);
          }
        );
      } else if (al_truthy(xao_fix_op_p(op))) {
        return al_and(
          ((alen == int64_t{2}) || (al_eq(op, al_sym("fx-")) && (alen == int64_t{1}))),
          [&]() -> AlVal {
            return xao_total_fix_list_p(args, shadow, int_vars);
          }
        );
      } else if (al_truthy(xao_total_cmp_fix_op_p(op))) {
        return al_and(
          (alen == int64_t{2}),
          [&]() -> AlVal {
            return xao_total_fix_list_p(args, shadow, int_vars);
          }
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Conservatively prove that an expression terminates without trapping and references only in-scope variables (default empty type context).
[[nodiscard]] AlVal xao_total_expr_p(auto expr, auto shadow, auto int_vars) {
  return xao_total_expr_ctx_p(expr, shadow, int_vars, nullptr);
}

/// Dispatch a law's type/totality guard kind under type/effect context `tctx`.
[[nodiscard]] AlVal xao_expr_satisfies_req_ctx_p(auto e, auto kind, auto shadow, auto int_vars, auto tctx) {
  if (al_eq(kind, al_sym("int"))) {
    return xao_int_result_p(e, shadow, int_vars);
  } else if (al_eq(kind, al_sym("fix"))) {
    return xao_fix_result_p(e, shadow, int_vars);
  } else if (al_eq(kind, al_sym("total-int"))) {
    return xao_total_int_p(e, shadow, int_vars);
  } else if (al_eq(kind, al_sym("total-fix"))) {
    return xao_total_fix_p(e, shadow, int_vars);
  } else if (al_eq(kind, al_sym("list"))) {
    return xao_list_result_p(e, shadow, int_vars);
  } else if (al_eq(kind, al_sym("total"))) {
    return xao_total_expr_ctx_p(e, shadow, int_vars, tctx);
  } else {
    return nullptr;
  }
}

/// Dispatch a law's type/totality guard kind (int, fix, total-int, total-fix, list, total) on an expression.
[[nodiscard]] AlVal xao_expr_satisfies_req_p(auto e, auto kind, auto shadow, auto int_vars) {
  return xao_expr_satisfies_req_ctx_p(e, kind, shadow, int_vars, nullptr);
}

/// Return true if any pattern in a list references a lexically shadowed operator or literal symbol.
[[nodiscard]] AlVal xao_pat_uses_shadow_list_p(auto pats, auto shadow) {
  if (al_is_null(pats)) {
    return nullptr;
  } else if (al_truthy(xao_pat_uses_shadow_p(al_head(pats), shadow))) {
    return true;
  } else {
    return xao_pat_uses_shadow_list_p(al_tail(pats), shadow);
  }
}

/// Check whether a compiled law pattern mentions any shadowed operator, t, or nil binding.
[[nodiscard]] AlVal xao_pat_uses_shadow_p(auto pat, auto shadow) {
  if (al_is_null(shadow) || (al_len(shadow) == int64_t{0})) {
    return nullptr;
  } else {
    const auto tag = al_head(pat);
    if (al_eq(tag, al_sym("papp"))) {
      return al_or(
        al_has(shadow, al_nth(int64_t{1}, pat)),
        [&]() -> AlVal {
          return xao_pat_uses_shadow_list_p(al_nth(int64_t{2}, pat), shadow);
        }
      );
    } else if (al_eq(tag, al_sym("plit"))) {
      const auto v = al_tail(pat);
      if (al_is_null(v)) {
        return al_has(shadow, al_sym("__xa_nil_sym"));
      } else if (al_is_sym(v)) {
        return al_has(shadow, v);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Verify that every matched variable requiring purity bound a pure expression under type/effect context `tctx`.
[[nodiscard]] AlVal xao_check_env_pure_ctx(auto pvars, auto env, auto impure_fns, auto shadow, auto tctx) {
  if (al_is_null(pvars)) {
    return true;
  } else {
    const auto v = al_head(pvars);
    if (!(al_has(env, v))) {
      return nullptr;
    } else if (al_truthy(xao_pure_expr_sh_ctx_p(al_get(env, v), shadow, impure_fns, tctx))) {
      return xao_check_env_pure_ctx(al_tail(pvars), env, impure_fns, shadow, tctx);
    } else {
      return nullptr;
    }
  }
}

/// Verify that every matched variable requiring purity bound a pure expression.
[[nodiscard]] AlVal xao_check_env_pure(auto pvars, auto env, auto impure_fns, auto shadow) {
  return xao_check_env_pure_ctx(pvars, env, impure_fns, shadow, nullptr);
}

/// Verify that every matched variable satisfies its law's type and totality guard requirements under `tctx`.
[[nodiscard]] AlVal xao_check_env_reqs_ctx(auto reqs, auto env, auto shadow, auto int_vars, auto tctx) {
  if (al_is_null(reqs)) {
    return true;
  } else {
    const auto rq = al_head(reqs);
    const auto v = al_head(rq);
    const auto kind = al_tail(rq);
    if (!(al_has(env, v))) {
      return nullptr;
    } else if (al_truthy(xao_expr_satisfies_req_ctx_p(al_get(env, v), kind, shadow, int_vars, tctx))) {
      return xao_check_env_reqs_ctx(al_tail(reqs), env, shadow, int_vars, tctx);
    } else {
      return nullptr;
    }
  }
}

/// Verify that every matched variable satisfies its law's type and totality guard requirements.
[[nodiscard]] AlVal xao_check_env_reqs(auto reqs, auto env, auto shadow, auto int_vars) {
  return xao_check_env_reqs_ctx(reqs, env, shadow, int_vars, nullptr);
}

/// Built-in laws whose result is statically narrower than the redex: the compiler types and/or forms, car/cdr of a
/// cons, (append nil x) and generic + - * results as `any`, while the result is a typed variable or literal, so the
/// rewrite could expose a static type error in typed or dead code.
[[nodiscard]] bool xao_type_narrowing_law_p(auto rname) {
  return (al_eq(rname, al_sym("and-true")) ||
    al_eq(rname, al_sym("and-false")) ||
    al_eq(rname, al_sym("or-false")) ||
    al_eq(rname, al_sym("or-true")) ||
    al_eq(rname, al_sym("append-nil-l")) ||
    al_eq(rname, al_sym("car-cons")) ||
    al_eq(rname, al_sym("cdr-cons")) ||
    al_eq(rname, al_sym("add-zero-r")) ||
    al_eq(rname, al_sym("add-zero-l")) ||
    al_eq(rname, al_sym("sub-zero-r")) ||
    al_eq(rname, al_sym("sub-self")) ||
    al_eq(rname, al_sym("mul-one-r")) ||
    al_eq(rname, al_sym("mul-one-l")) ||
    al_eq(rname, al_sym("mul-zero-r")) ||
    al_eq(rname, al_sym("mul-zero-l")) ||
    al_eq(rname, al_sym("add-sub-cancel")) ||
    al_eq(rname, al_sym("sub-add-cancel")));
}

/// Static class the compiler certainly gives an if branch: fixnum literals, fixnum-kind variables (i64/int/fixnum
/// parameters, fixnum lets) and fixnum/length ops are i64, other literals have their own class; nil means unknown.
[[nodiscard]] AlVal xao_branch_class(auto e, auto shadow, XaoSymAnyMap int_vars) {
  if (al_truthy(xao_int_lit_p(e))) {
    if (al_truthy(xao_fixnum_fits(e))) {
      return al_sym("i64");
    } else {
      return al_sym("bigint");
    }
  } else if (al_is_sym(e)) {
    if (al_eq(al_map_get_or(int_vars, e, nullptr), al_sym("fix"))) {
      return al_sym("i64");
    } else {
      return nullptr;
    }
  } else if (al_is_int(e)) {
    return al_sym("f64");
  } else if (al_is_str(e)) {
    return al_sym("str");
  } else if (al_truthy(xao_fl_form_p(e))) {
    return al_sym("f64");
  } else if (!(al_is_pair(e) && al_is_sym(al_head(e)) && al_truthy(xao_proper_list_p(e)))) {
    return nullptr;
  } else if (al_eq(al_head(e), al_sym("quote"))) {
    if (al_truthy(xao_list_len_eq(e, int64_t{2})) &&
      al_is_sym(al_head(al_tail(e))) &&
      (!al_is_null(al_head(al_tail(e))))) {
      return al_sym("sym");
    } else {
      return nullptr;
    }
  } else if (al_has(shadow, al_head(e))) {
    return nullptr;
  } else if (al_truthy(xao_fix_op_p(al_head(e)))) {
    if (al_truthy(xao_list_len_eq(e, int64_t{3})) ||
      (al_eq(al_head(e), al_sym("fx-")) && al_truthy(xao_list_len_eq(e, int64_t{2})))) {
      return al_sym("i64");
    } else {
      return nullptr;
    }
  } else if (al_truthy(xao_int_ret1_op_p(al_head(e)))) {
    if (al_truthy(xao_list_len_eq(e, int64_t{2}))) {
      return al_sym("i64");
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// An if-true/if-false rewrite keeps the static type only when both branches are equal or share a certain class
/// (the compiler types (if t a b) as the join of both branches, `any` when they differ).
[[nodiscard]] bool xao_if_branches_same_class_p(auto a, auto b, auto shadow, XaoSymAnyMap int_vars) {
  return (al_equal(a, b) ||
    al_truthy([&]() -> AlVal {
      const auto ca = xao_branch_class(a, shadow, int_vars);
      return ((!al_is_null(ca)) && al_eq(ca, xao_branch_class(b, shadow, int_vars)));
    }()));
}

/// Literal, quoted symbol or fixnum variable: statically valid and bound, so dropping it never hides an unbound name
/// or a bad call that made the original fail to compile.
[[nodiscard]] bool xao_trivial_term_p(auto e, auto shadow, XaoSymAnyMap int_vars) {
  return ((!(al_is_null(xao_branch_class(e, shadow, int_vars)))) &&
    ((!al_is_pair(e)) || al_truthy(xao_fl_form_p(e)) || al_eq(al_head(e), al_sym("quote"))));
}

/// if-true/if-false: the kept and dropped branches must share a certain class (the compiler joins them) and the dropped
/// branch must be trivial, or both branches equal.
[[nodiscard]] bool xao_if_drop_ok_p(auto kept, auto dropped, auto shadow, XaoSymAnyMap int_vars) {
  return (al_equal(kept, dropped) ||
    (xao_trivial_term_p(dropped, shadow, int_vars) &&
      xao_if_branches_same_class_p(kept, dropped, shadow, int_vars)));
}

/// Root exception: at the root of a def body declaring a plain return type of class k, a narrowing rewrite whose result
/// certainly has class k passes the return check, and callers only see the declaration; car/cdr-cons drop trivially.
[[nodiscard]] bool xao_root_narrow_ok_p(auto rname, auto env, auto res, auto shadow, XaoSymAnyMap int_vars, auto k) {
  return ((!al_is_null(k)) &&
    al_eq(xao_branch_class(res, shadow, int_vars), k) &&
    al_truthy([&]() -> AlVal {
      if (al_eq(rname, al_sym("car-cons"))) {
        return (al_has(env, al_sym("b")) && xao_trivial_term_p(al_get(env, al_sym("b")), shadow, int_vars));
      } else if (al_eq(rname, al_sym("cdr-cons"))) {
        return (al_has(env, al_sym("a")) && xao_trivial_term_p(al_get(env, al_sym("a")), shadow, int_vars));
      } else {
        return true;
      }
    }()));
}

/// Return true if a built-in rewrite law is an i64/integer-specific algebraic rule.
[[nodiscard]] bool xao_i64_law_p(auto rname) {
  return (al_eq(rname, al_sym("fxmul-2-r")) ||
    al_eq(rname, al_sym("fxmul-4-r")) ||
    al_eq(rname, al_sym("fxmul-8-r")) ||
    al_eq(rname, al_sym("fxmul-2-l")) ||
    al_eq(rname, al_sym("fxmul-4-l")) ||
    al_eq(rname, al_sym("fxmul-8-l")) ||
    al_eq(rname, al_sym("fxadd-zero-r")) ||
    al_eq(rname, al_sym("fxadd-zero-l")) ||
    al_eq(rname, al_sym("fxsub-zero-r")) ||
    al_eq(rname, al_sym("fxsub-self")) ||
    al_eq(rname, al_sym("fxadd-sub-cancel")) ||
    al_eq(rname, al_sym("fxsub-add-cancel")) ||
    al_eq(rname, al_sym("fxmul-one-r")) ||
    al_eq(rname, al_sym("fxmul-one-l")) ||
    al_eq(rname, al_sym("fxmul-zero-r")) ||
    al_eq(rname, al_sym("fxmul-zero-l")) ||
    al_eq(rname, al_sym("fxand-zero-r")) ||
    al_eq(rname, al_sym("fxand-zero-l")) ||
    al_eq(rname, al_sym("fxor-zero-r")) ||
    al_eq(rname, al_sym("fxor-zero-l")) ||
    al_eq(rname, al_sym("fxxor-zero-r")) ||
    al_eq(rname, al_sym("fxxor-zero-l")) ||
    al_eq(rname, al_sym("fxxor-self")) ||
    al_eq(rname, al_sym("fxshl-zero")) ||
    al_eq(rname, al_sym("fxshr-zero")) ||
    al_eq(rname, al_sym("fxadd-comm")) ||
    al_eq(rname, al_sym("fxadd-assoc")) ||
    al_eq(rname, al_sym("fxmul-comm")) ||
    al_eq(rname, al_sym("fxmul-distrib")) ||
    al_eq(rname, al_sym("add-zero-r")) ||
    al_eq(rname, al_sym("add-zero-l")) ||
    al_eq(rname, al_sym("sub-zero-r")) ||
    al_eq(rname, al_sym("sub-self")) ||
    al_eq(rname, al_sym("mul-one-r")) ||
    al_eq(rname, al_sym("mul-one-l")) ||
    al_eq(rname, al_sym("mul-zero-r")) ||
    al_eq(rname, al_sym("mul-zero-l")) ||
    al_eq(rname, al_sym("add-sub-cancel")) ||
    al_eq(rname, al_sym("sub-add-cancel")) ||
    al_eq(rname, al_sym("add-comm")) ||
    al_eq(rname, al_sym("add-assoc")) ||
    al_eq(rname, al_sym("mul-comm")) ||
    al_eq(rname, al_sym("mul-distrib")));
}

/// Built-in laws that stay sound on a value whose declared static type is exact `int`: the exact ring rewrites over
/// Z and the structural, type-agnostic ones. Every other rewrite, the fixnum-only `fx` family and all custom laws
/// included, fails closed on an `int` or `num` operand instead of assuming 61-bit wrap-or-trap semantics.
[[nodiscard]] bool xao_exact_int_safe_law_p(auto rname) {
  return (al_eq(rname, al_sym("add-comm")) ||
    al_eq(rname, al_sym("add-assoc")) ||
    al_eq(rname, al_sym("mul-comm")) ||
    al_eq(rname, al_sym("mul-distrib")) ||
    al_eq(rname, al_sym("add-zero-r")) ||
    al_eq(rname, al_sym("add-zero-l")) ||
    al_eq(rname, al_sym("sub-zero-r")) ||
    al_eq(rname, al_sym("sub-self")) ||
    al_eq(rname, al_sym("mul-one-r")) ||
    al_eq(rname, al_sym("mul-one-l")) ||
    al_eq(rname, al_sym("mul-zero-r")) ||
    al_eq(rname, al_sym("mul-zero-l")) ||
    al_eq(rname, al_sym("add-sub-cancel")) ||
    al_eq(rname, al_sym("sub-add-cancel")) ||
    al_eq(rname, al_sym("if-true")) ||
    al_eq(rname, al_sym("if-false")) ||
    al_eq(rname, al_sym("if-same")) ||
    al_eq(rname, al_sym("and-true")) ||
    al_eq(rname, al_sym("and-false")) ||
    al_eq(rname, al_sym("or-false")) ||
    al_eq(rname, al_sym("or-true")) ||
    al_eq(rname, al_sym("append-nil-l")) ||
    al_eq(rname, al_sym("car-cons")) ||
    al_eq(rname, al_sym("cdr-cons")));
}

/// Unwrap nested `#(ty-in inner-ty inner-al)` scope wrappers so a substituted type argument resolves in its defining alias map.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xao_unwrap_ty_env(auto ty, auto al) {
  if (al_is_vec(ty) && (al_len(ty) == int64_t{3}) && al_eq(al_at_c<0>(ty), al_sym("ty-in"))) {
    return xao_unwrap_ty_env(al_at_c<1>(ty), al_at_c<2>(ty));
  } else {
    return std::make_tuple(ty, al);
  }
}

/// Bind every type parameter of a generic ADT/struct declaration to an opaque `#(ty-unknown)` sentinel so
/// declaration type parameters shadow same-named aliases and never trust unchecked generic type arguments.
// local
[[nodiscard]] AlVal xao_bind_ty_unknown(auto tparams, auto acc) {
  if (al_is_null(tparams)) {
    return acc;
  } else {
    return xao_bind_ty_unknown(
      al_tail(tparams),
      al_put(acc, al_head(tparams), std::vector<AlVal>{al_sym("ty-unknown")})
    );
  }
}

/// Bind generic type parameter names to `(vec 'ty-in arg-ty arg-al)` entries for positional instantiation.
// local
[[nodiscard]] AlVal xao_bind_ty_subst(auto tparams, auto args, auto arg_al, auto acc) {
  if (al_is_null(tparams) || al_is_null(args)) {
    return acc;
  } else {
    return xao_bind_ty_subst(
      al_tail(tparams),
      al_tail(args),
      arg_al,
      al_put(acc, al_head(tparams), std::vector<AlVal>{al_sym("ty-in"), al_head(args), arg_al})
    );
  }
}

/// Map `xao-subst-ty-vars` over a list of type argument expressions.
// local
[[nodiscard]] AlVal xao_subst_ty_list(auto xs, auto subst, int64_t depth, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xao_subst_ty_list(
      al_tail(xs),
      subst,
      depth,
      al_cons(xao_subst_ty_vars(al_head(xs), subst, depth), acc)
    );
  }
}

/// Substitute generic type parameters in a field or alias body type expression, preserving each argument's defining alias scope.
// local
[[nodiscard]] AlVal xao_subst_ty_vars(auto ty, auto subst, int64_t depth) {
  if (al_is_null(subst) || (depth >= int64_t{24})) {
    return ty;
  } else if (al_is_vec(ty) &&
    (al_len(ty) >= int64_t{1}) &&
    (al_eq(al_at_c<0>(ty), al_sym("ty-in")) || al_eq(al_at_c<0>(ty), al_sym("ty-unknown")))) {
    return ty;
  } else {
    const auto base = xao_decl_type_base(ty, int64_t{0});
    if (al_truthy(xao_non_nil_sym_p(base))) {
      const auto s = al_string_downcase(al_str(base));
      if (al_has(subst, s)) {
        return al_get(subst, s);
      } else {
        return base;
      }
    } else if (al_is_pair(base) && al_truthy(xao_proper_list_p(base))) {
      if (al_eq(al_head(base), al_sym("quote"))) {
        return base;
      } else {
        return al_cons(al_head(base), xao_subst_ty_list(al_tail(base), subst, al_fx_add(depth, int64_t{1}), nullptr));
      }
    } else {
      return base;
    }
  }
}

/// Resolve a type expression through `#(ty-in ...)` wrappers, Wave-T12 refinements, and `(type ...)` aliases (plain and generic)
/// until reaching a non-alias head, returning `(values resolved-ty resolved-al)` or `(values nil al)` on cycle/overflow.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xao_resolve_type_head(auto ty, auto al, auto visiting, int64_t depth) {
  const auto [ty1, al1] = xao_unwrap_ty_env(ty, al);
  const auto base = xao_decl_type_base(ty1, int64_t{0});
  if (depth >= int64_t{24}) {
    return std::make_tuple(nullptr, al1);
  } else if (al_truthy(xao_non_nil_sym_p(base))) {
    const auto s = al_string_downcase(al_str(base));
    if ((!al_is_null(al1)) && (!(al_has(visiting, s))) && al_has(al1, s)) {
      const auto entry = al_get(al1, s);
      if (al_is_vec(entry) &&
        al_eq(al_at_c<0>(entry), al_sym("alias")) &&
        al_is_null(al_at_c<1>(entry))) {
        const auto eal = al_if(((al_len(entry) > int64_t{3}) && (!al_is_null(al_at_c<3>(entry)))), [&]() { return al_at_c<3>(entry); }, [&]() { return al1; });
        return xao_resolve_type_head(
          al_at_c<2>(entry),
          eal,
          al_put(visiting, s, true),
          al_fx_add(depth, int64_t{1})
        );
      } else {
        return std::make_tuple(base, al1);
      }
    } else {
      return std::make_tuple(base, al1);
    }
  } else if (al_is_pair(base) &&
    al_truthy(xao_proper_list_p(base)) &&
    al_truthy(xao_non_nil_sym_p(al_head(base)))) {
    const auto hs = al_string_downcase(al_str(al_head(base)));
    const auto args = al_tail(base);
    if ((!al_is_null(al1)) && (!(al_has(visiting, hs))) && al_has(al1, hs)) {
      const auto entry = al_get(al1, hs);
      if (al_is_vec(entry) &&
        al_eq(al_at_c<0>(entry), al_sym("alias")) &&
        (!al_is_null(al_at_c<1>(entry))) &&
        (xao_proper_list_len(args) == xao_proper_list_len(al_at_c<1>(entry)))) {
        const auto subst = xao_bind_ty_subst(al_at_c<1>(entry), args, al1, AlMap{});
        const auto eal = al_if(((al_len(entry) > int64_t{3}) && (!al_is_null(al_at_c<3>(entry)))), [&]() { return al_at_c<3>(entry); }, [&]() { return al1; });
        const auto inst = xao_subst_ty_vars(al_at_c<2>(entry), subst, int64_t{0});
        return xao_resolve_type_head(
          inst,
          eal,
          al_put(visiting, hs, true),
          al_fx_add(depth, int64_t{1})
        );
      } else {
        return std::make_tuple(base, al1);
      }
    } else {
      return std::make_tuple(base, al1);
    }
  } else {
    return std::make_tuple(base, al1);
  }
}

/// Return true if `ty` resolves through refinements and `(type ...)` aliases to the fixnum type `i64`/`fixnum`.
// local
[[nodiscard]] bool xao_type_is_i64_p(auto ty, auto al) {
  const auto [rty, _ral] = xao_resolve_type_head(ty, al, AlMap{}, int64_t{0});
  return al_truthy(xao_i64_type_p(rty));
}

/// True when 1..6 field types all resolve to `i64`: the compiler stores such a monomorphic struct's fields as raw 64-bit
/// integers, so a field read may exceed the fix61 range and must be treated as an exact `int`.
[[nodiscard]] bool xao_raw_i64_ftys_p(std::vector<AlVal> ftys, auto al) {
  const auto n = xao_proper_list_len(ftys);
  return ((n >= int64_t{1}) && (n <= int64_t{6}) && xao_all_i64_tys_p(ftys, al));
}

/// True when every type in the list resolves to `i64`.
// local
[[nodiscard]] bool xao_all_i64_tys_p(std::vector<AlVal> ftys, auto al) {
  if (al_list_empty(ftys)) {
    return true;
  } else if (xao_type_is_i64_p(al_head(ftys), al)) {
    return xao_all_i64_tys_p(al_tail(ftys), al);
  } else {
    return false;
  }
}

/// One `int` type per field, the binder typing of a raw all-`i64` struct.
// local
[[nodiscard]] std::vector<AlVal> xao_int_ftys(std::vector<AlVal> ftys, auto acc) {
  if (al_list_empty(ftys)) {
    return al_narrow<std::vector<AlVal>>(acc);
  } else {
    return xao_int_ftys(al_tail(ftys), al_cons(al_sym("int"), acc));
  }
}

/// Recognize built-in non-exact-int, non-num primitive and container type names that cannot hold a BigInt directly.
// local
[[nodiscard]] bool xao_known_non_num_prim_p(std::string s) {
  return (al_equal(s, "str") ||
    al_equal(s, "string") ||
    al_equal(s, "bool") ||
    al_equal(s, "boolean") ||
    al_equal(s, "sym") ||
    al_equal(s, "symbol") ||
    al_equal(s, "f64") ||
    al_equal(s, "float") ||
    al_equal(s, "pid") ||
    al_equal(s, "slice") ||
    al_equal(s, "nil") ||
    al_equal(s, "fn") ||
    al_equal(s, "function") ||
    al_equal(s, "vec") ||
    al_equal(s, "!vec") ||
    al_equal(s, "list") ||
    al_equal(s, "pvec") ||
    al_equal(s, "map") ||
    al_equal(s, "!map") ||
    al_equal(s, "pair") ||
    al_equal(s, "tuple") ||
    al_equal(s, "future") ||
    al_truthy(xao_typed_vec_ctor_p(s)) ||
    al_truthy(xao_uniq_typed_vec_ctor_p(s)));
}

/// Scan members of an `(or ...)` union type for `int`/`num`/unknown taint, returning `'num`, `'exact-int`, or nil.
// local
[[nodiscard]] AlVal xao_union_taint_loop(auto ms, auto al, auto visiting, int64_t depth, bool has_exact, bool has_other) {
  if (al_is_null(ms)) {
    if (!has_exact) {
      return nullptr;
    } else if (has_other) {
      return al_sym("num");
    } else {
      return al_sym("exact-int");
    }
  } else {
    const auto m = al_head(ms);
    const auto tk = xao_type_taint_kind(m, al, visiting, depth);
    if (al_eq(tk, al_sym("num"))) {
      return al_sym("num");
    } else if (al_eq(tk, al_sym("exact-int"))) {
      return xao_union_taint_loop(al_tail(ms), al, visiting, depth, true, has_other);
    } else {
      return xao_union_taint_loop(
        al_tail(ms),
        al,
        visiting,
        depth,
        has_exact,
        (has_other || (!(xao_type_is_i64_p(m, al))))
      );
    }
  }
}

/// Classify a type expression for fail-closed match-binder taint: `'exact-int` for `int`/`integer`, `'num` for `num`/`number`,
/// `any`, uninstantiated type params, or unknown/cyclic types, and nil only for proven fixnum or non-numeric types.
// local
[[nodiscard]] AlVal xao_type_taint_kind(auto ty, auto al, auto visiting, int64_t depth) {
  const auto [ty1, al1] = xao_unwrap_ty_env(ty, al);
  const auto base = xao_decl_type_base(ty1, int64_t{0});
  if (al_is_null(base)) {
    return nullptr;
  } else if (depth >= int64_t{24}) {
    return al_sym("num");
  } else if (al_truthy(xao_non_nil_sym_p(base))) {
    const auto s = al_string_downcase(al_str(base));
    if (al_truthy(xao_exact_int_type_p(base))) {
      return al_sym("exact-int");
    } else if (al_truthy(xao_num_type_p(base))) {
      return al_sym("num");
    } else if (al_truthy(xao_i64_type_p(base))) {
      return nullptr;
    } else if (al_equal(s, "any") || al_equal(s, "val")) {
      return al_sym("num");
    } else if (xao_known_non_num_prim_p(s)) {
      return nullptr;
    } else if ((!al_is_null(al1)) && al_has(al1, s)) {
      if (al_has(visiting, s)) {
        return al_sym("num");
      } else {
        const auto entry = al_get(al1, s);
        if (al_is_vec(entry) &&
          al_eq(al_at_c<0>(entry), al_sym("alias")) &&
          al_is_null(al_at_c<1>(entry))) {
          const auto eal = al_if(((al_len(entry) > int64_t{3}) && (!al_is_null(al_at_c<3>(entry)))), [&]() { return al_at_c<3>(entry); }, [&]() { return al1; });
          return xao_type_taint_kind(
            al_at_c<2>(entry),
            eal,
            al_put(visiting, s, true),
            al_fx_add(depth, int64_t{1})
          );
        } else if (al_is_vec(entry) && al_eq(al_at_c<0>(entry), al_sym("nominal"))) {
          return nullptr;
        } else {
          return al_sym("num");
        }
      }
    } else {
      return al_sym("num");
    }
  } else if (al_is_pair(base) &&
    al_truthy(xao_proper_list_p(base)) &&
    al_truthy(xao_non_nil_sym_p(al_head(base)))) {
    const auto hs = al_string_downcase(al_str(al_head(base)));
    const auto args = al_tail(base);
    if (al_equal(hs, "quote")) {
      return nullptr;
    } else if (al_equal(hs, "?")) {
      if (al_truthy(xao_list_len_eq(args, int64_t{1})) &&
        al_is_null(xao_type_taint_kind(al_head(args), al1, visiting, al_fx_add(depth, int64_t{1})))) {
        return nullptr;
      } else {
        return al_sym("num");
      }
    } else if (al_equal(hs, "or")) {
      if (al_is_null(args)) {
        return al_sym("num");
      } else {
        return xao_union_taint_loop(args, al1, visiting, al_fx_add(depth, int64_t{1}), false, false);
      }
    } else if (xao_known_non_num_prim_p(hs)) {
      return nullptr;
    } else if ((!al_is_null(al1)) && al_has(al1, hs)) {
      if (al_has(visiting, hs)) {
        return al_sym("num");
      } else {
        const auto entry = al_get(al1, hs);
        if (al_is_vec(entry) &&
          al_eq(al_at_c<0>(entry), al_sym("alias")) &&
          (!al_is_null(al_at_c<1>(entry))) &&
          (xao_proper_list_len(args) == xao_proper_list_len(al_at_c<1>(entry)))) {
          const auto subst = xao_bind_ty_subst(al_at_c<1>(entry), args, al1, AlMap{});
          const auto eal = al_if(((al_len(entry) > int64_t{3}) && (!al_is_null(al_at_c<3>(entry)))), [&]() { return al_at_c<3>(entry); }, [&]() { return al1; });
          const auto inst = xao_subst_ty_vars(al_at_c<2>(entry), subst, int64_t{0});
          return xao_type_taint_kind(inst, eal, al_put(visiting, hs, true), al_fx_add(depth, int64_t{1}));
        } else if (al_is_vec(entry) && al_eq(al_at_c<0>(entry), al_sym("nominal"))) {
          return nullptr;
        } else {
          return al_sym("num");
        }
      }
    } else {
      return al_sym("num");
    }
  } else {
    return al_sym("num");
  }
}

/// Infer the declared static type and its alias scope for a match scrutinee expression when known, else `(values nil aliases)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xao_expr_static_type(auto e, auto shadow, XaoSymAnyMap iv, auto aliases) {
  if (al_truthy(xao_int_lit_p(e))) {
    return std::make_tuple((al_truthy(xao_fixnum_fits(e)) ? al_sym("i64") : al_sym("int")), aliases);
  } else if (al_is_sym(e)) {
    const auto k = al_map_get_or(iv, e, nullptr);
    if (al_eq(k, al_sym("fix")) || al_eq(k, true)) {
      return std::make_tuple(al_sym("i64"), aliases);
    } else if (al_eq(k, al_sym("exact-int"))) {
      return std::make_tuple(al_sym("int"), aliases);
    } else if (al_eq(k, al_sym("num"))) {
      return std::make_tuple(al_sym("num"), aliases);
    } else {
      const auto te = xao_ivk_type_env(k);
      if (!al_is_null(te)) {
        return std::make_tuple(al_head(te), al_tail(te));
      } else {
        return std::make_tuple(nullptr, aliases);
      }
    }
  } else if (al_truthy(xao_fix_result_p(e, shadow, iv)) && (!(xao_expr_has_nonfix_typed_p(e, iv)))) {
    return std::make_tuple(al_sym("i64"), aliases);
  } else {
    return std::make_tuple(nullptr, aliases);
  }
}

/// Join two match-binder type-env entries for the same variable (across `or`-pattern alternatives or repeated binders),
/// always preferring the stricter fail-closed taint.
// local
[[nodiscard]] AlVal xao_pat_join_iv_entry(auto old, auto new_) {
  if (al_is_null(old)) {
    return new_;
  } else if (al_eq(old, al_sym("num")) || al_eq(new_, al_sym("num"))) {
    return al_sym("num");
  } else if (al_eq(old, al_sym("exact-int")) || al_eq(new_, al_sym("exact-int"))) {
    if ((al_eq(old, al_sym("exact-int")) &&
        (al_eq(new_, al_sym("exact-int")) || al_eq(new_, al_sym("clear")))) ||
      (al_eq(new_, al_sym("exact-int")) &&
        (al_eq(old, al_sym("exact-int")) || al_eq(old, al_sym("clear"))))) {
      return al_sym("exact-int");
    } else {
      return al_sym("num");
    }
  } else if (al_equal(old, new_)) {
    return old;
  } else {
    return al_sym("non-int");
  }
}

/// Record a joined type-env entry for a pattern variable symbol in `acc`.
// local
[[nodiscard]] AlVal xao_pat_acc_put(auto acc, AlSym v, auto ent) {
  return al_put(acc, v, xao_pat_join_iv_entry(al_map_get_or(acc, v, nullptr), ent));
}

/// Fail-closed helper marking every variable bound inside `pat` as `'num`.
// local
[[nodiscard]] AlVal xao_pat_taint_vars_loop(auto vs, auto acc) {
  if (al_is_null(vs)) {
    return acc;
  } else {
    const auto v = al_head(vs);
    return xao_pat_taint_vars_loop(
      al_tail(vs),
      al_if(al_is_sym(v), [&]() { return xao_pat_acc_put(acc, v, al_sym("num")); }, [&]() { return acc; })
    );
  }
}

/// Mark every variable occurring in a subpattern as `'num` when constructor or arity resolution fails.
// local
[[nodiscard]] AlVal xao_pat_taint_all_vars(auto pat, auto acc) {
  return xao_pat_taint_vars_loop(xao_collect_match_subpat_vars(pat, nullptr), acc);
}

/// Mark every variable occurring in a list of subpatterns as `'num`.
// local
[[nodiscard]] AlVal xao_pat_taint_all_list(auto pats, auto acc) {
  if (al_is_null(pats)) {
    return acc;
  } else {
    return xao_pat_taint_all_list(al_tail(pats), xao_pat_taint_all_vars(al_head(pats), acc));
  }
}

/// Compute the type-env entry for a bare pattern variable `v` given its expected type, top-level flag, and scrutinee kind.
// local
[[nodiscard]] AlVal xao_pat_var_entry(auto exp_ty, auto exp_al, bool is_top, auto scrut_k) {
  if (is_top) {
    if (al_eq(scrut_k, al_sym("num")) || al_eq(scrut_k, al_sym("exact-int"))) {
      if (al_is_null(exp_ty)) {
        return scrut_k;
      } else {
        const auto tk = xao_type_taint_kind(exp_ty, exp_al, AlMap{}, int64_t{0});
        if (al_eq(tk, al_sym("num"))) {
          return al_sym("num");
        } else {
          return scrut_k;
        }
      }
    } else if (!al_is_null(exp_ty)) {
      const auto tk = xao_type_taint_kind(exp_ty, exp_al, AlMap{}, int64_t{0});
      if (!al_is_null(tk)) {
        return tk;
      } else if (xao_type_is_i64_p(exp_ty, exp_al)) {
        if (al_is_null(scrut_k)) {
          return al_sym("clear");
        } else {
          return al_sym("non-int");
        }
      } else {
        return xao_mk_non_int_iv(exp_ty, exp_al);
      }
    } else {
      if (al_is_null(scrut_k)) {
        return al_sym("clear");
      } else {
        return scrut_k;
      }
    }
  } else if (al_is_null(exp_ty)) {
    return al_sym("num");
  } else {
    const auto tk = xao_type_taint_kind(exp_ty, exp_al, AlMap{}, int64_t{0});
    if (!al_is_null(tk)) {
      return tk;
    } else if (xao_type_is_i64_p(exp_ty, exp_al)) {
      return al_sym("non-int");
    } else {
      return xao_mk_non_int_iv(exp_ty, exp_al);
    }
  }
}

/// Walk every alternative of an `or`-pattern under the same expected type and join variable entries across branches.
// local
[[nodiscard]] AlVal xao_pat_walk_or(auto alts, auto exp_ty, auto exp_al, bool is_top, auto scrut_k, auto ctors, auto aliases, auto acc) {
  if (al_is_null(alts)) {
    return acc;
  } else {
    return xao_pat_walk_or(
      al_tail(alts),
      exp_ty,
      exp_al,
      is_top,
      scrut_k,
      ctors,
      aliases,
      xao_pat_walk(al_head(alts), exp_ty, exp_al, is_top, scrut_k, ctors, aliases, acc)
    );
  }
}

/// Walk a list of subpatterns that all share one expected element type (for `list` and homogeneous `vec` patterns).
// local
[[nodiscard]] AlVal xao_pat_walk_homog(auto pats, auto elem_ty, auto elem_al, auto ctors, auto aliases, auto acc) {
  if (al_is_null(pats)) {
    return acc;
  } else {
    return xao_pat_walk_homog(
      al_tail(pats),
      elem_ty,
      elem_al,
      ctors,
      aliases,
      xao_pat_walk(al_head(pats), elem_ty, elem_al, false, nullptr, ctors, aliases, acc)
    );
  }
}

/// Walk positional subpatterns against parallel field/tuple type expressions under `subst` and `field-al`.
// local
[[nodiscard]] AlVal xao_pat_walk_fields(auto pats, auto ftys, auto subst, auto field_al, auto ctors, auto aliases, auto acc) {
  if (al_is_null(pats)) {
    return acc;
  } else {
    const auto fty = al_if(al_is_null(subst), [&]() { return al_head(ftys); }, [&]() { return xao_subst_ty_vars(al_head(ftys), subst, int64_t{0}); });
    return xao_pat_walk_fields(
      al_tail(pats),
      al_tail(ftys),
      subst,
      field_al,
      ctors,
      aliases,
      xao_pat_walk(al_head(pats), fty, field_al, false, nullptr, ctors, aliases, acc)
    );
  }
}

/// Walk a struct or ADT variant constructor pattern `(Ctor p1 ... pn)`: only concrete field types checked by the
/// constructor at runtime can be fixnum-safe; declaration type parameters shadow aliases and map to `#(ty-unknown)`,
/// and a raw all-`i64` struct binds every field as an exact `int` (its 64-bit slots exceed fix61).
// local
[[nodiscard]] AlVal xao_pat_walk_ctor(std::string hn, auto args, auto ctors, auto aliases, auto acc) {
  const auto ci = al_if(al_is_null(ctors), [&]() { return nullptr; }, [&]() { return al_map_get_or(ctors, hn, nullptr); });
  if (al_is_null(ci) ||
    al_eq(ci, al_sym("ambiguous")) ||
    (!al_is_vec(ci)) ||
    (!(xao_proper_list_len(args) == xao_proper_list_len(al_at_c<2>(ci))))) {
    return xao_pat_taint_all_list(args, acc);
  } else {
    const auto tparams = al_at_c<1>(ci);
    const auto def_al = al_at_c<3>(ci);
    const auto ftys0 = al_at_c<2>(ci);
    const auto ftys = al_if((al_eq(al_at_c<4>(ci), true) && al_is_null(tparams) && xao_raw_i64_ftys_p(ftys0, def_al)), [&]() { return xao_int_ftys(ftys0, nullptr); }, [&]() { return ftys0; });
    const auto subst = al_if(al_is_null(tparams), [&]() { return nullptr; }, [&]() { return xao_bind_ty_unknown(tparams, AlMap{}); });
    return xao_pat_walk_fields(args, ftys, subst, def_al, ctors, aliases, acc);
  }
}

/// Walk a `match` or `recv-match` pattern propagating runtime-checked field types top-down and collecting per-binder entries.
/// List/pair/vec elements are not range-checked at runtime, so `cons`/`list`/`vec` subpatterns walk with unknown element type.
// local
[[nodiscard]] AlVal xao_pat_walk(auto pat, auto exp_ty, auto exp_al, bool is_top, auto scrut_k, auto ctors, auto aliases, auto acc) {
  if (al_is_null(pat) ||
    al_eq(pat, true) ||
    al_is_int(pat) ||
    al_is_str(pat) ||
    al_truthy(xao_fl_form_p(pat))) {
    return acc;
  } else if (al_is_sym(pat)) {
    const auto low = al_string_downcase(al_str(pat));
    if (al_equal(low, "_") || (is_top && al_equal(low, "else"))) {
      return acc;
    } else if ((!al_is_null(ctors)) &&
      al_has(ctors, low) &&
      al_truthy([&]() -> AlVal {
        const auto ci = al_get(ctors, low);
        return (al_is_vec(ci) && al_is_null(al_at_c<4>(ci)) && al_is_null(al_at_c<2>(ci)));
      }())) {
      return acc;
    } else {
      return xao_pat_acc_put(
        acc,
        al_narrow<AlSym>(pat),
        xao_pat_var_entry(exp_ty, exp_al, is_top, scrut_k)
      );
    }
  } else if (!(al_is_pair(pat) && al_truthy(xao_proper_list_p(pat)) && al_is_sym(al_head(pat)))) {
    return xao_pat_taint_all_vars(pat, acc);
  } else {
    const auto hn = al_string_downcase(al_str(al_head(pat)));
    const auto args = al_tail(pat);
    if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
      return acc;
    } else if (al_equal(hn, ":")) {
      return xao_t18_pat_walk_ty(args, ctors, aliases, acc);
    } else if (al_equal(hn, "record")) {
      return xao_t18_pat_walk_rec(args, ctors, aliases, acc);
    } else if (al_equal(hn, "or")) {
      return xao_pat_walk_or(args, exp_ty, exp_al, is_top, scrut_k, ctors, aliases, acc);
    } else if (al_equal(hn, "cons")) {
      if (!(al_truthy(xao_list_len_eq(args, int64_t{2})))) {
        return xao_pat_taint_all_list(args, acc);
      } else {
        return xao_pat_walk_homog(args, nullptr, nullptr, ctors, aliases, acc);
      }
    } else if (al_equal(hn, "list") || al_equal(hn, "vec")) {
      return xao_pat_walk_homog(args, nullptr, nullptr, ctors, aliases, acc);
    } else {
      return xao_pat_walk_ctor(hn, args, ctors, aliases, acc);
    }
  }
}

/// Apply per-variable match-binder entries from `acc` onto `iv` (`'clear` drops any outer fact).
// local
[[nodiscard]] XaoSymAnyMap xao_apply_pat_entries(std::vector<AlVal> ks, auto acc, XaoSymAnyMap iv) {
  if (al_list_empty(ks)) {
    return iv;
  } else {
    const auto v = al_head(ks);
    const auto ent = al_get(acc, v);
    return xao_apply_pat_entries(
      al_tail(ks),
      acc,
      al_if(al_eq(ent, al_sym("clear")), [&]() { return al_del(iv, v); }, [&]() { return al_put(iv, v, ent); })
    );
  }
}

/// Update `iv` for one `match` or `recv-match` clause pattern using declared ADT/struct field types and fail-closed taint.
[[nodiscard]] XaoSymAnyMap xao_match_clause_iv(auto pat, auto scrut, auto scrut_k, auto shadow, XaoSymAnyMap iv, auto tctx) {
  const auto aliases = xao_tctx_caller_aliases(tctx);
  const auto ctors = xao_tctx_ctors(tctx);
  const auto [scrut_ty, scrut_al] = [&]() -> std::tuple<AlVal, AlVal> {
    if (al_is_null(scrut)) {
      return std::make_tuple(nullptr, aliases);
    } else {
      return xao_expr_static_type(scrut, shadow, iv, aliases);
    }
  }();
  const auto acc = xao_pat_walk(pat, scrut_ty, scrut_al, true, scrut_k, ctors, aliases, AlMap{});
  return xao_apply_pat_entries(al_map_keys(acc), acc, iv);
}

/// Push a list of expressions paired with a shared type environment `iv` onto the context-aware taint worklist.
// local
[[nodiscard]] AlVal xao_taint_push_list(auto xs, auto iv, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else {
    return xao_taint_push_list(al_tail(xs), iv, al_cons(al_cons(al_head(xs), iv), stk));
  }
}

/// Push vector elements paired with `iv` onto the context-aware taint worklist.
// local
[[nodiscard]] AlVal xao_taint_push_vec(auto v, int64_t idx, auto iv, auto stk) {
  if (idx < int64_t{0}) {
    return stk;
  } else {
    return xao_taint_push_vec(
      v,
      al_fx_sub(idx, int64_t{1}),
      iv,
      al_cons(al_cons(al_at(v, idx), iv), stk)
    );
  }
}

/// Push `let`/`par-let` binding RHSes paired with outer `iv` onto the context-aware taint worklist.
// local
[[nodiscard]] AlVal xao_taint_push_bind_rhses(auto bnds, auto iv, auto stk) {
  if (al_is_null(bnds)) {
    return stk;
  } else {
    const auto b = al_head(bnds);
    return xao_taint_push_bind_rhses(
      al_tail(bnds),
      iv,
      al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_cons(al_cons(al_head(al_tail(b)), iv), stk); }, [&]() { return stk; })
    );
  }
}

/// Push `match` or `recv-match` clause guards and bodies with each clause's pattern-bound `civ` onto the taint worklist.
// local
[[nodiscard]] AlVal xao_taint_push_match_clauses(auto clauses, auto scrut, auto scrut_k, bool recv, auto shadow, auto iv0, auto tctx, auto stk) {
  if (al_is_null(clauses)) {
    return stk;
  } else {
    const auto cl = al_head(clauses);
    if (!(al_is_pair(cl) && al_truthy(xao_proper_list_p(cl)) && al_is_pair(al_tail(cl)))) {
      return xao_taint_push_match_clauses(
        al_tail(clauses),
        scrut,
        scrut_k,
        recv,
        shadow,
        iv0,
        tctx,
        al_cons(al_cons(cl, iv0), stk)
      );
    } else if (recv &&
      al_is_pair(al_head(cl)) &&
      al_is_sym(al_head(al_head(cl))) &&
      al_equal(al_string_downcase(al_str(al_head(al_head(cl)))), ":after")) {
      const auto a0 = al_head(cl);
      const auto s1 = xao_taint_push_list(al_tail(cl), iv0, stk);
      const auto s2 = al_if(al_is_pair(al_tail(a0)), [&]() { return al_cons(al_cons(al_head(al_tail(a0)), iv0), s1); }, [&]() { return s1; });
      return xao_taint_push_match_clauses(
        al_tail(clauses),
        scrut,
        scrut_k,
        recv,
        shadow,
        iv0,
        tctx,
        s2
      );
    } else {
      const auto [pat, has_g, guard, body, _wkw] = xao_split_match_clause(cl);
      const auto civ = xao_match_clause_iv(pat, scrut, scrut_k, shadow, al_narrow<XaoSymAnyMap>(iv0), tctx);
      const auto civ1 = al_if(al_truthy(has_g), [&]() { return xao_intvars_del_mut_syms(xao_collect_setq_vars(guard, nullptr), civ); }, [&]() { return civ; });
      const auto s0 = xao_t18_taint_push_pat_dflts(pat, iv0, stk);
      const auto s1 = xao_taint_push_list(body, civ1, s0);
      const auto s2 = al_if(al_truthy(has_g), [&]() { return al_cons(al_cons(guard, civ), s1); }, [&]() { return s1; });
      return xao_taint_push_match_clauses(
        al_tail(clauses),
        scrut,
        scrut_k,
        recv,
        shadow,
        iv0,
        tctx,
        s2
      );
    }
  }
}

/// Step `let*` bindings sequentially for the context-aware taint scan, pushing each RHS under its prefix `iv` and body under the final `iv`.
// local
[[nodiscard]] AlVal xao_taint_push_letstar(auto bnds, auto body, auto sh, auto iv, auto muts, auto tctx, auto stk) {
  if (al_is_null(bnds)) {
    return xao_taint_push_list(body, iv, stk);
  } else {
    const auto b = al_head(bnds);
    const auto vs = xao_bind_var_sym(b);
    const auto sh1 = al_if(al_is_null(vs), [&]() { return sh; }, [&]() { return al_put(sh, vs, true); });
    const auto s1 = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_cons(al_cons(al_head(al_tail(b)), iv), stk); }, [&]() { return stk; });
    const auto iv0 = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return xao_intvars_del_mut_syms(xao_collect_setq_vars(al_head(al_tail(b)), nullptr), iv); }, [&]() { return iv; });
    const auto iv1 = xao_intvars_del_mut_syms(muts, xao_bind_update_intvars_ctx(b, sh, iv0, tctx));
    return xao_taint_push_letstar(al_tail(bnds), body, sh1, iv1, muts, tctx, s1);
  }
}

/// Context- and scope-aware scan for any `int` or `num` value inside an expression, tracking match pattern binders and
/// inner `let`/`let*` rebindings so `(fx* (match b ((Wrap v) v)) 8)` fails closed while shadowed fixnum lets stay untainted.
// local
[[nodiscard]] bool xao_expr_has_kind_ctx_loop(std::vector<AlVal> stk, auto shadow, auto tctx, bool num_only) {
  if (al_list_empty(stk)) {
    return false;
  } else {
    const auto it = al_head(stk);
    const auto e = al_head(it);
    const auto iv = al_tail(it);
    const auto rem = al_tail(stk);
    if (al_is_pair(e) && al_truthy(xao_proper_list_p(e)) && al_is_sym(al_head(e))) {
      const auto hd = al_head(e);
      if (al_eq(hd, al_sym("match")) &&
        (xao_proper_list_len(e) >= int64_t{2}) &&
        al_truthy(xao_valid_match_clauses_p(al_tail(al_tail(e))))) {
        const auto scrut = al_head(al_tail(e));
        const auto scrut_k = xao_scrutinee_pvar_kind_ctx(
          scrut,
          xao_expr_may_be_non_int_ctx_p(scrut, shadow, iv, tctx),
          shadow,
          iv,
          tctx
        );
        const auto iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(scrut, nullptr), iv);
        const auto s1 = xao_taint_push_match_clauses(
          al_tail(al_tail(e)),
          scrut,
          scrut_k,
          false,
          shadow,
          iv0,
          tctx,
          rem
        );
        return xao_expr_has_kind_ctx_loop(al_cons(al_cons(scrut, iv), s1), shadow, tctx, num_only);
      } else if (al_eq(hd, al_sym("recv-match")) && (xao_proper_list_len(e) >= int64_t{1})) {
        return xao_expr_has_kind_ctx_loop(
          xao_taint_push_match_clauses(
            al_tail(e),
            nullptr,
            al_sym("num"),
            true,
            shadow,
            iv,
            tctx,
            rem
          ),
          shadow,
          tctx,
          num_only
        );
      } else if (al_eq(hd, al_sym("if-some")) || al_eq(hd, al_sym("when-some"))) {
        return xao_expr_has_kind_ctx_loop(
          xao_t18_taint_push_some(e, shadow, iv, tctx, rem),
          shadow,
          tctx,
          num_only
        );
      } else if (al_eq(hd, al_sym("if-match")) || al_eq(hd, al_sym("when-match"))) {
        return xao_expr_has_kind_ctx_loop(
          xao_t18_taint_push_ifmatch(e, shadow, iv, tctx, rem),
          shadow,
          tctx,
          num_only
        );
      } else if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let"))) &&
        (xao_proper_list_len(e) >= int64_t{3}) &&
        al_truthy(xao_proper_list_p(al_head(al_tail(e)))) &&
        al_truthy(xao_valid_let_binds_with_p(al_head(al_tail(e)), nullptr, tctx))) {
        const auto bnds = al_head(al_tail(e));
        const auto body = al_tail(al_tail(e));
        const auto muts = xao_collect_setq_vars_list(body, xao_binds_rhs_setq_syms(bnds, nullptr));
        const auto iv0 = xao_intvars_del_mut_syms(muts, iv);
        const auto [_bsh, biv0] = xao_let_update_envs_ctx(bnds, shadow, iv0, shadow, iv0, tctx);
        const auto biv = xao_intvars_del_mut_syms(muts, biv0);
        const auto s1 = xao_taint_push_list(body, biv, rem);
        const auto s2 = xao_taint_push_bind_rhses(bnds, iv0, s1);
        return xao_expr_has_kind_ctx_loop(s2, shadow, tctx, num_only);
      } else if (al_eq(hd, al_sym("let*")) &&
        (xao_proper_list_len(e) >= int64_t{3}) &&
        al_truthy(xao_proper_list_p(al_head(al_tail(e)))) &&
        al_truthy(xao_valid_let_binds_with_p(al_head(al_tail(e)), nullptr, tctx))) {
        const auto bnds = al_head(al_tail(e));
        const auto body = al_tail(al_tail(e));
        const auto muts = xao_collect_setq_vars_list(body, xao_binds_rhs_setq_syms(bnds, nullptr));
        const auto iv0 = xao_intvars_del_mut_syms(muts, iv);
        return xao_expr_has_kind_ctx_loop(
          xao_taint_push_letstar(bnds, body, shadow, iv0, muts, tctx, rem),
          shadow,
          tctx,
          num_only
        );
      } else {
        return xao_expr_has_kind_ctx_loop(
          al_cons(al_cons(al_head(e), iv), al_cons(al_cons(al_tail(e), iv), rem)),
          shadow,
          tctx,
          num_only
        );
      }
    } else if (al_is_pair(e)) {
      return xao_expr_has_kind_ctx_loop(
        al_cons(al_cons(al_head(e), iv), al_cons(al_cons(al_tail(e), iv), rem)),
        shadow,
        tctx,
        num_only
      );
    } else if (al_is_vec(e)) {
      return xao_expr_has_kind_ctx_loop(
        xao_taint_push_vec(e, al_fx_sub(al_len(e), int64_t{1}), iv, rem),
        shadow,
        tctx,
        num_only
      );
    } else if (al_is_sym(e) &&
      (!al_is_null(e)) &&
      al_truthy((num_only ? xao_var_is_num_typed_p(e, iv) : xao_var_is_nonfix_typed_p(e, iv)))) {
      return true;
    } else {
      return xao_expr_has_kind_ctx_loop(rem, shadow, tctx, num_only);
    }
  }
}

/// Return true if an expression mentions any `int`/`num` value (including through nested match binders) under `shadow` and `tctx`.
[[nodiscard]] bool xao_expr_has_nonfix_typed_ctx_p(auto e, auto shadow, XaoSymAnyMap int_vars, auto tctx) {
  return xao_expr_has_kind_ctx_loop(
    std::vector<AlVal>{al_cons(e, int_vars)},
    shadow,
    tctx,
    false
  );
}

/// Return true if an expression mentions any `num` value (including through nested match binders) under `shadow` and `tctx`.
[[nodiscard]] bool xao_expr_has_num_typed_ctx_p(auto e, auto shadow, XaoSymAnyMap int_vars, auto tctx) {
  return xao_expr_has_kind_ctx_loop(std::vector<AlVal>{al_cons(e, int_vars)}, shadow, tctx, true);
}

/// Return true if an expression mentions any value of declared static type `int`/`integer` or `num`/`number`.
[[nodiscard]] bool xao_expr_has_nonfix_typed_p(auto e, XaoSymAnyMap int_vars) {
  return xao_expr_has_nonfix_typed_ctx_p(e, AlMap{}, int_vars, nullptr);
}

/// Return true if an expression mentions any value of declared static type `num`/`number`.
[[nodiscard]] bool xao_expr_has_num_typed_p(auto e, XaoSymAnyMap int_vars) {
  return xao_expr_has_num_typed_ctx_p(e, AlMap{}, int_vars, nullptr);
}

/// Context-aware taint kind an expression forces on a binder capturing its value, including nested match expressions.
[[nodiscard]] AlVal xao_expr_taint_kind_ctx(auto e, auto shadow, XaoSymAnyMap int_vars, auto tctx) {
  if (!(xao_expr_has_nonfix_typed_ctx_p(e, shadow, int_vars, tctx))) {
    return nullptr;
  } else if ((!(xao_expr_has_num_typed_ctx_p(e, shadow, int_vars, tctx))) &&
    al_truthy(xao_int_result_p(e, shadow, int_vars))) {
    return al_sym("exact-int");
  } else {
    return al_sym("num");
  }
}

/// Strictest fail-closed kind an expression forces on a binder that captures its value, so the `int`/`num` facts
/// of the operands survive every binding form instead of decaying into a plain integer or non-int fact: nil when no
/// `int` or `num` value is involved, `'exact-int` when no `num` value is involved and the expression provably
/// produces an exact integer, and `'num` otherwise.
[[nodiscard]] AlVal xao_expr_taint_kind(auto e, auto shadow, XaoSymAnyMap int_vars) {
  return xao_expr_taint_kind_ctx(e, shadow, int_vars, nullptr);
}

/// Context-aware scrutinee kind forcing `int`/`num` taint (including from nested match expressions) before `'non-int`.
[[nodiscard]] AlVal xao_scrutinee_pvar_kind_ctx(auto e, bool may_be_non_int, auto shadow, XaoSymAnyMap int_vars, auto tctx) {
  const auto tk = xao_expr_taint_kind_ctx(e, shadow, int_vars, tctx);
  if (!al_is_null(tk)) {
    return tk;
  } else if (may_be_non_int) {
    return al_sym("non-int");
  } else {
    return nullptr;
  }
}

/// Kind a scrutinee forces on every variable its match patterns bind: its `int`/`num` taint first (the strictest
/// fact), then `'non-int` when the scrutinee may be a non-integer, else no fact at all.
[[nodiscard]] AlVal xao_scrutinee_pvar_kind(auto e, bool may_be_non_int, auto shadow, XaoSymAnyMap int_vars) {
  return xao_scrutinee_pvar_kind_ctx(e, may_be_non_int, shadow, int_vars, nullptr);
}

/// Record one type-environment kind for a list of binder symbols.
[[nodiscard]] XaoSymAnyMap xao_intvars_put_syms(std::vector<AlVal> syms, auto k, XaoSymAnyMap iv) {
  if (al_list_empty(syms)) {
    return iv;
  } else {
    const auto s = al_head(syms);
    if (al_is_sym(s)) {
      return xao_intvars_put_syms(al_tail(syms), k, al_put(iv, s, k));
    } else {
      return xao_intvars_put_syms(al_tail(syms), k, iv);
    }
  }
}

/// Bind match pattern variables with the kind their scrutinee forces: no fact, `'non-int`, or the scrutinee's
/// fail-closed `int`/`num` taint, which a pattern variable must inherit so a fixnum rewrite cannot observe it.
[[nodiscard]] XaoSymAnyMap xao_intvars_bind_pat_vars(std::vector<AlVal> pvars, auto k, XaoSymAnyMap iv) {
  if (al_is_null(k)) {
    return xao_intvars_del_syms(pvars, iv);
  } else if (al_eq(k, al_sym("non-int"))) {
    return xao_intvars_mark_non_int_syms(pvars, iv);
  } else {
    return xao_intvars_put_syms(pvars, k, iv);
  }
}

/// Return true if any law-matched substitution entry mentions an `int`- or `num`-typed value under `shadow` and `tctx`.
[[nodiscard]] bool xao_env_has_nonfix_typed_ctx_p(auto ks, auto env, auto shadow, XaoSymAnyMap int_vars, auto tctx) {
  if (al_is_null(ks)) {
    return false;
  } else if (xao_expr_has_nonfix_typed_ctx_p(al_get(env, al_head(ks)), shadow, int_vars, tctx)) {
    return true;
  } else {
    return xao_env_has_nonfix_typed_ctx_p(al_tail(ks), env, shadow, int_vars, tctx);
  }
}

/// Return true if any law-matched substitution entry mentions an `int`- or `num`-typed value.
[[nodiscard]] bool xao_env_has_nonfix_typed_p(auto ks, auto env, XaoSymAnyMap int_vars) {
  return xao_env_has_nonfix_typed_ctx_p(ks, env, AlMap{}, int_vars, nullptr);
}

/// Context-aware T11 guard blocking non-exact-int-safe laws when any matched operand mentions an `int` or `num` value.
[[nodiscard]] bool xao_law_exact_int_blocked_ctx_p(auto rname, auto ks, auto env, auto shadow, XaoSymAnyMap int_vars, auto tctx) {
  return ((!xao_exact_int_safe_law_p(rname)) &&
    xao_env_has_nonfix_typed_ctx_p(ks, env, shadow, int_vars, tctx));
}

/// Fail-closed T11 guard: a rewrite that is not certified sound over exact integers may not fire when any matched
/// operand mentions an `int` or `num` value, since neither carries the fix61 range those rewrites reason with.
[[nodiscard]] bool xao_law_exact_int_blocked_p(auto rname, auto ks, auto env, XaoSymAnyMap int_vars) {
  return xao_law_exact_int_blocked_ctx_p(rname, ks, env, AlMap{}, int_vars, nullptr);
}

/// Push a list of expressions paired with a shared `(sh, iv)` environment onto the non-int analysis worklist.
[[nodiscard]] AlVal xao_push_ni_exprs(auto xs, auto sh, auto iv, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else {
    return xao_push_ni_exprs(
      al_tail(xs),
      sh,
      iv,
      al_cons(std::vector<AlVal>{al_head(xs), sh, iv}, stk)
    );
  }
}

/// Push result-position cond clause tails onto the non-int worklist and report whether a catch-all clause was seen.
[[nodiscard]] AlVal xao_push_ni_cond(auto clauses, auto sh, auto iv, auto stk, auto has_ca) {
  if (al_is_null(clauses)) {
    return al_cons(has_ca, stk);
  } else {
    const auto cl = al_head(clauses);
    if (!(al_is_pair(cl) && al_truthy(xao_proper_list_p(cl)))) {
      return al_cons(nullptr, nullptr);
    } else {
      const auto tst = al_head(cl);
      const auto ca = al_or(
        has_ca,
        [&]() -> AlVal {
          return al_and(
            al_is_sym(tst),
            [&]() -> AlVal {
              return al_and((!(al_has(sh, tst))), [&]() -> AlVal { return xao_cond_marker_p(tst); });
            }
          );
        }
      );
      return xao_push_ni_cond(
        al_tail(clauses),
        sh,
        iv,
        al_cons(std::vector<AlVal>{xao_last_elem(cl), sh, iv}, stk),
        ca
      );
    }
  }
}

/// Push result-position case clause tails onto the non-int worklist and report whether an else/t catch-all clause was seen.
[[nodiscard]] AlVal xao_push_ni_case(auto clauses, auto sh, auto iv, auto stk, auto has_ca) {
  if (al_is_null(clauses)) {
    return al_cons(has_ca, stk);
  } else {
    const auto cl = al_head(clauses);
    if (!(al_is_pair(cl) && al_truthy(xao_proper_list_p(cl)) && al_is_pair(al_tail(cl)))) {
      return al_cons(nullptr, nullptr);
    } else {
      const auto ca = al_or(
        has_ca,
        [&]() -> AlVal {
          return (al_eq(al_head(cl), al_sym("else")) || al_eq(al_head(cl), true));
        }
      );
      return xao_push_ni_case(
        al_tail(clauses),
        sh,
        iv,
        al_cons(std::vector<AlVal>{xao_last_elem(al_tail(cl)), sh, iv}, stk),
        ca
      );
    }
  }
}

/// Push result-position match clause tails onto the non-int worklist, binding pattern vars with field-aware taint and types.
[[nodiscard]] AlVal xao_push_ni_match(auto clauses, auto scrut, auto sh, auto iv, auto scrut_k, auto tctx, auto stk) {
  if (al_is_null(clauses)) {
    return al_cons(true, stk);
  } else {
    const auto cl = al_head(clauses);
    if (!(al_is_pair(cl) && al_truthy(xao_proper_list_p(cl)) && al_is_pair(al_tail(cl)))) {
      return al_cons(nullptr, nullptr);
    } else {
      const auto [pat, _hg, _g, body, _wkw] = xao_split_match_clause(cl);
      if (al_is_null(body)) {
        return al_cons(nullptr, nullptr);
      } else {
        const auto pvars = xao_collect_match_pat_vars(pat, nullptr);
        const auto csh = xao_shadow_add_syms(pvars, sh);
        const auto civ = xao_match_clause_iv(pat, scrut, scrut_k, sh, al_narrow<XaoSymAnyMap>(iv), tctx);
        return xao_push_ni_match(
          al_tail(clauses),
          scrut,
          sh,
          iv,
          scrut_k,
          tctx,
          al_cons(std::vector<AlVal>{xao_last_elem(body), csh, civ}, stk)
        );
      }
    }
  }
}

/// Propagate positional `'non-int` facts from `(values e1 ...)` into `bind`/`mv-let` binders, with declared `int`
/// and `num` binders taking their fail-closed kind and untyped binders inheriting their value's `int`/`num` taint.
[[nodiscard]] AlVal xao_bind_mv_values_loop(auto vars, auto vals, auto shadow, auto eval_iv, auto target_iv, auto tctx) {
  if (al_is_null(vars)) {
    return target_iv;
  } else {
    const auto v = al_head(vars);
    const auto ps = xao_param_sym(v);
    const auto pt = xao_param_type(v);
    const auto al = xao_tctx_caller_aliases(tctx);
    const auto dk = xao_declared_type_kind_al(pt, al);
    const auto has_val = al_is_pair(vals);
    const auto tk = al_if(al_truthy(has_val), [&]() { return xao_expr_taint_kind_ctx(al_head(vals), shadow, al_narrow<XaoSymAnyMap>(eval_iv), tctx); }, [&]() { return nullptr; });
    const auto nvals = al_if(al_truthy(has_val), [&]() { return al_tail(vals); }, [&]() { return nullptr; });
    if (al_is_null(ps)) {
      return xao_bind_mv_values_loop(al_tail(vars), nvals, shadow, eval_iv, target_iv, tctx);
    } else {
      const auto iv1 = [&]() -> AlVal {
        if (!al_is_null(dk)) {
          return al_put(target_iv, ps, dk);
        } else if (!al_is_null(tk)) {
          return al_put(target_iv, ps, tk);
        } else if (al_truthy(xao_non_int_type_p(pt))) {
          return al_put(target_iv, ps, xao_mk_non_int_iv(pt, al));
        } else if (!al_truthy(has_val)) {
          return al_put(target_iv, ps, al_sym("non-int"));
        } else if (al_is_sym(al_head(vals)) &&
          al_truthy(xao_ivk_non_int_p(al_map_get_or(eval_iv, al_head(vals), nullptr)))) {
          return al_put(target_iv, ps, al_get(eval_iv, al_head(vals)));
        } else if (xao_expr_may_be_non_int_ctx_p(
          al_head(vals),
          shadow,
          al_narrow<XaoSymAnyMap>(eval_iv),
          tctx
        )) {
          return al_put(target_iv, ps, al_sym("non-int"));
        } else {
          return al_del(target_iv, ps);
        }
      }();
      return xao_bind_mv_values_loop(al_tail(vars), nvals, shadow, eval_iv, iv1, tctx);
    }
  }
}

/// Propagate non-int status and the `int`/`num` taint of a single-expression `bind`/`mv-let` RHS into its binders,
/// with declared `int` and `num` binders keeping their own fail-closed kind.
[[nodiscard]] AlVal xao_bind_mv_single_loop(auto vars, bool rhs_ni, auto rhs_tk, auto target_iv, auto aliases) {
  if (al_is_null(vars)) {
    return target_iv;
  } else {
    const auto v = al_head(vars);
    const auto ps = xao_param_sym(v);
    const auto pt = xao_param_type(v);
    const auto dk = xao_declared_type_kind_al(pt, aliases);
    if (al_is_null(ps)) {
      return xao_bind_mv_single_loop(al_tail(vars), rhs_ni, rhs_tk, target_iv, aliases);
    } else {
      const auto iv1 = [&]() -> AlVal {
        if (!al_is_null(dk)) {
          return al_put(target_iv, ps, dk);
        } else if (!al_is_null(rhs_tk)) {
          return al_put(target_iv, ps, rhs_tk);
        } else if (al_truthy(xao_non_int_type_p(pt))) {
          return al_put(target_iv, ps, xao_mk_non_int_iv(pt, aliases));
        } else if (rhs_ni) {
          return al_put(target_iv, ps, al_sym("non-int"));
        } else {
          return al_del(target_iv, ps);
        }
      }();
      return xao_bind_mv_single_loop(al_tail(vars), rhs_ni, rhs_tk, iv1, aliases);
    }
  }
}

/// Update `target-iv` for `bind`/`mv-let` binders, propagating union/pid/non-int status precisely from `(values ...)` or single-expr RHS.
[[nodiscard]] AlVal xao_bind_update_mv_intvars(auto vars, auto rhs, auto shadow, auto eval_iv, auto target_iv, auto tctx) {
  if (al_is_pair(rhs) &&
    al_truthy(xao_proper_list_p(rhs)) &&
    al_eq(al_head(rhs), al_sym("values")) &&
    (!(al_has(shadow, al_sym("values"))))) {
    return xao_bind_mv_values_loop(vars, al_tail(rhs), shadow, eval_iv, target_iv, tctx);
  } else {
    return xao_bind_mv_single_loop(
      vars,
      xao_expr_may_be_non_int_ctx_p(rhs, shadow, al_narrow<XaoSymAnyMap>(eval_iv), tctx),
      xao_expr_taint_kind_ctx(rhs, shadow, al_narrow<XaoSymAnyMap>(eval_iv), tctx),
      target_iv,
      xao_tctx_caller_aliases(tctx)
    );
  }
}

/// Conservative tail-recursive worklist checking whether an expression may evaluate to a non-integer value under type/effect context `tctx`.
[[nodiscard]] bool xao_expr_may_be_non_int_loop_ctx(auto stk, auto tctx) {
  if (al_is_null(stk)) {
    return false;
  } else {
    const auto item = al_head(stk);
    const auto e = al_at_c<0>(item);
    const auto sh = al_at_c<1>(item);
    const auto iv = al_at_c<2>(item);
    const auto rem = al_tail(stk);
    if (al_truthy(xao_int_lit_p(e))) {
      return xao_expr_may_be_non_int_loop_ctx(rem, tctx);
    } else if (al_is_null(e) ||
      al_eq(e, true) ||
      al_is_str(e) ||
      al_is_f64(e) ||
      al_truthy(xao_fl_form_p(e))) {
      return true;
    } else if (al_is_sym(e)) {
      const auto k = al_map_get_or(iv, e, nullptr);
      if (al_truthy(xao_ivk_non_int_p(k)) || al_truthy(xao_ivk_list_p(k)) || al_eq(k, al_sym("num"))) {
        return true;
      } else {
        return xao_expr_may_be_non_int_loop_ctx(rem, tctx);
      }
    } else if (!(al_is_pair(e) && al_truthy(xao_proper_list_p(e)) && al_is_sym(al_head(e)))) {
      return true;
    } else {
      const auto hd = al_head(e);
      const auto args = al_tail(e);
      if (al_truthy(xao_int_result_p(e, sh, iv))) {
        return xao_expr_may_be_non_int_loop_ctx(rem, tctx);
      } else if (al_has(sh, hd)) {
        return true;
      } else if (al_eq(hd, al_sym("if"))) {
        if (al_truthy(xao_list_len_eq(args, int64_t{3}))) {
          return xao_expr_may_be_non_int_loop_ctx(
            al_cons(std::vector<AlVal>{al_head(al_tail(args)), sh, iv}, al_cons(std::vector<AlVal>{al_nth(int64_t{2}, args), sh, iv}, rem)),
            tctx
          );
        } else {
          return true;
        }
      } else if (al_eq(hd, al_sym("progn")) ||
        al_eq(hd, al_sym("with-arena")) ||
        al_eq(hd, al_sym("catch-return"))) {
        if (al_is_pair(args)) {
          return xao_expr_may_be_non_int_loop_ctx(
            al_cons(std::vector<AlVal>{xao_last_elem(args), sh, iv}, rem),
            tctx
          );
        } else {
          return true;
        }
      } else if (al_eq(hd, al_sym("or"))) {
        if (al_is_pair(args)) {
          return xao_expr_may_be_non_int_loop_ctx(xao_push_ni_exprs(args, sh, iv, rem), tctx);
        } else {
          return true;
        }
      } else if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let"))) &&
        (xao_proper_list_len(e) >= int64_t{3}) &&
        al_truthy(xao_proper_list_p(al_head(al_tail(e)))) &&
        al_truthy(xao_valid_let_binds_with_p(al_head(al_tail(e)), nullptr, tctx))) {
        const auto bnds = al_head(al_tail(e));
        const auto body = al_tail(al_tail(e));
        const auto muts = xao_collect_setq_vars_list(body, xao_binds_rhs_setq_syms(bnds, nullptr));
        const auto iv0 = xao_intvars_del_mut_syms(muts, iv);
        const auto [bsh, biv0] = xao_let_update_envs_ctx(bnds, sh, iv0, sh, iv0, tctx);
        const auto biv = xao_intvars_del_mut_syms(muts, biv0);
        return xao_expr_may_be_non_int_loop_ctx(
          al_cons(std::vector<AlVal>{xao_last_elem(body), bsh, biv}, rem),
          tctx
        );
      } else if (al_eq(hd, al_sym("let*")) &&
        (xao_proper_list_len(e) >= int64_t{3}) &&
        al_truthy(xao_proper_list_p(al_head(al_tail(e)))) &&
        al_truthy(xao_valid_let_binds_with_p(al_head(al_tail(e)), nullptr, tctx))) {
        const auto bnds = al_head(al_tail(e));
        const auto body = al_tail(al_tail(e));
        const auto muts = xao_collect_setq_vars_list(body, xao_binds_rhs_setq_syms(bnds, nullptr));
        const auto iv0 = xao_intvars_del_mut_syms(muts, iv);
        const auto [bsh, biv] = xao_letstar_final_envs_ctx(bnds, sh, iv0, muts, tctx);
        return xao_expr_may_be_non_int_loop_ctx(
          al_cons(std::vector<AlVal>{xao_last_elem(body), bsh, biv}, rem),
          tctx
        );
      } else if ((al_eq(hd, al_sym("bind")) || al_eq(hd, al_sym("mv-let"))) &&
        (xao_proper_list_len(e) >= int64_t{4}) &&
        al_truthy(xao_proper_list_p(al_head(al_tail(e)))) &&
        al_truthy(xao_valid_typed_binders_with_p(al_head(al_tail(e)), tctx))) {
        const auto vars = al_head(al_tail(e));
        const auto rhs = al_nth(int64_t{2}, e);
        const auto body = al_tail(al_tail(al_tail(e)));
        const auto bsh = xao_shadow_add_params(vars, sh);
        const auto iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(rhs, nullptr), iv);
        const auto biv = xao_bind_update_mv_intvars(vars, rhs, sh, iv, iv0, tctx);
        return xao_expr_may_be_non_int_loop_ctx(
          al_cons(std::vector<AlVal>{xao_last_elem(body), bsh, biv}, rem),
          tctx
        );
      } else if (al_eq(hd, al_sym("cond"))) {
        const auto r = xao_push_ni_cond(args, sh, iv, rem, nullptr);
        if (al_truthy(al_head(r))) {
          return xao_expr_may_be_non_int_loop_ctx(al_tail(r), tctx);
        } else {
          return true;
        }
      } else if (al_eq(hd, al_sym("case")) && al_is_pair(args)) {
        const auto iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(al_head(args), nullptr), iv);
        const auto r = xao_push_ni_case(al_tail(args), sh, iv0, rem, nullptr);
        if (al_truthy(al_head(r))) {
          return xao_expr_may_be_non_int_loop_ctx(al_tail(r), tctx);
        } else {
          return true;
        }
      } else if (al_eq(hd, al_sym("match")) && al_is_pair(args) && al_is_pair(al_tail(args))) {
        const auto scrut = al_head(args);
        const auto scrut_k = xao_scrutinee_pvar_kind_ctx(
          scrut,
          xao_expr_may_be_non_int_ctx_p(scrut, sh, iv, tctx),
          sh,
          iv,
          tctx
        );
        const auto iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(scrut, nullptr), iv);
        const auto r = xao_push_ni_match(al_tail(args), scrut, sh, iv0, scrut_k, tctx, rem);
        if (al_truthy(al_head(r))) {
          return xao_expr_may_be_non_int_loop_ctx(al_tail(r), tctx);
        } else {
          return true;
        }
      } else if (al_eq(hd, al_sym("if-some")) || al_eq(hd, al_sym("when-some"))) {
        const auto r = xao_t18_ni_push_some(e, sh, iv, tctx, rem);
        if (al_truthy(al_head(r))) {
          return xao_expr_may_be_non_int_loop_ctx(al_tail(r), tctx);
        } else {
          return true;
        }
      } else if (al_eq(hd, al_sym("if-match")) || al_eq(hd, al_sym("when-match"))) {
        const auto r = xao_t18_ni_push_ifmatch(e, sh, iv, tctx, rem);
        if (al_truthy(al_head(r))) {
          return xao_expr_may_be_non_int_loop_ctx(al_tail(r), tctx);
        } else {
          return true;
        }
      } else {
        return true;
      }
    }
  }
}

/// Return true if an expression may evaluate to a non-i64 value under type/effect context `tctx`.
[[nodiscard]] bool xao_expr_may_be_non_int_ctx_p(auto e, auto shadow, XaoSymAnyMap int_vars, auto tctx) {
  return xao_expr_may_be_non_int_loop_ctx(al_list(std::vector<AlVal>{e, shadow, int_vars}), tctx);
}

/// Return true if an expression may evaluate to a non-i64 value (default empty type context).
[[nodiscard]] bool xao_expr_may_be_non_int_p(auto e, auto shadow, XaoSymAnyMap int_vars) {
  return xao_expr_may_be_non_int_loop_ctx(
    al_list(std::vector<AlVal>{e, shadow, int_vars}),
    nullptr
  );
}

/// Return true if any law-matched substitution entry maps to a potentially non-i64 expression under `shadow`, `int-vars`, and `tctx`.
[[nodiscard]] bool xao_env_has_non_int_ctx_p(auto ks, auto env, auto shadow, XaoSymAnyMap int_vars, auto tctx) {
  if (al_is_null(ks)) {
    return false;
  } else if (xao_expr_may_be_non_int_ctx_p(al_get(env, al_head(ks)), shadow, int_vars, tctx)) {
    return true;
  } else {
    return xao_env_has_non_int_ctx_p(al_tail(ks), env, shadow, int_vars, tctx);
  }
}

/// Return true if any law-matched substitution entry maps to a potentially non-i64 expression under `shadow` and `int-vars`.
[[nodiscard]] bool xao_env_has_non_int_p(auto ks, auto env, auto shadow, XaoSymAnyMap int_vars) {
  return xao_env_has_non_int_ctx_p(ks, env, shadow, int_vars, nullptr);
}

/// Static-type guard for one law instance under type/effect context `tctx`. The T11 exact-int gate runs first: an
/// `int` or `num` operand carries no fix61 range, so every rewrite outside the exact-integer-safe set fails closed.
[[nodiscard]] bool xao_law_type_ok_k_ctx_p(auto rname, auto env, auto res, auto shadow, XaoSymAnyMap int_vars, auto k, auto tctx) {
  if (xao_law_exact_int_blocked_ctx_p(rname, al_map_keys(env), env, shadow, int_vars, tctx)) {
    return false;
  } else if (xao_i64_law_p(rname) &&
    xao_env_has_non_int_ctx_p(al_map_keys(env), env, shadow, int_vars, tctx)) {
    return false;
  } else if (al_eq(k, al_sym("untyped"))) {
    return true;
  } else if (xao_type_narrowing_law_p(rname)) {
    return xao_root_narrow_ok_p(rname, env, res, shadow, int_vars, k);
  } else if (al_eq(rname, al_sym("if-true"))) {
    return (al_has(env, al_sym("a")) &&
      al_has(env, al_sym("b")) &&
      xao_if_drop_ok_p(al_get(env, al_sym("a")), al_get(env, al_sym("b")), shadow, int_vars));
  } else if (al_eq(rname, al_sym("if-false"))) {
    return (al_has(env, al_sym("a")) &&
      al_has(env, al_sym("b")) &&
      xao_if_drop_ok_p(al_get(env, al_sym("b")), al_get(env, al_sym("a")), shadow, int_vars));
  } else {
    return true;
  }
}

/// Static-type guard for one law instance (default empty type context).
[[nodiscard]] bool xao_law_type_ok_k_p(auto rname, auto env, auto res, auto shadow, XaoSymAnyMap int_vars, auto k) {
  return xao_law_type_ok_k_ctx_p(rname, env, res, shadow, int_vars, k, nullptr);
}

/// Independently verify a single root-level rewrite step (const-fold or forward/backward law) with full guards.
[[nodiscard]] AlVal xao_verify_root_step(auto sub_from, auto sub_to, auto rule_name, auto dir, auto law_map, auto impure_fns, auto shadow, auto int_vars) {
  return xao_verify_root_step_k_ctx(
    sub_from,
    sub_to,
    rule_name,
    dir,
    law_map,
    impure_fns,
    shadow,
    int_vars,
    nullptr,
    nullptr
  );
}

/// Root step verifier under type mode `k` and effect/alias context `tctx`.
[[nodiscard]] AlVal xao_verify_root_step_k_ctx(auto sub_from, auto sub_to, auto rule_name, auto dir, auto law_map, auto impure_fns, auto shadow, auto int_vars, auto k, auto tctx) {
  if (al_eq(rule_name, al_sym("const-fold"))) {
    if (al_eq(dir, al_sym("fwd")) &&
      al_is_pair(sub_from) &&
      al_truthy(xao_list_len_eq(sub_from, int64_t{3})) &&
      al_is_sym(al_head(sub_from)) &&
      (!(al_has(shadow, al_head(sub_from))))) {
      const auto ev0 = xao_eval_const_fold(
        al_nth(int64_t{0}, sub_from),
        al_nth(int64_t{1}, sub_from),
        al_nth(int64_t{2}, sub_from)
      );
      const auto ev = [&]() -> AlVal {
        if (al_truthy(al_head(ev0)) || (!(al_eq(k, al_sym("i64")) || al_eq(k, al_sym("untyped"))))) {
          return ev0;
        } else {
          return xao_eval_generic_fold(
            al_nth(int64_t{0}, sub_from),
            al_nth(int64_t{1}, sub_from),
            al_nth(int64_t{2}, sub_from)
          );
        }
      }();
      return al_and(
        al_head(ev),
        [&]() -> AlVal {
          return (al_is_int(sub_to) && al_equal(al_tail(ev), sub_to));
        }
      );
    } else {
      return nullptr;
    }
  } else if (!(al_has(law_map, rule_name))) {
    return nullptr;
  } else {
    const auto law = al_get(law_map, rule_name);
    if (al_truthy(xao_pat_uses_shadow_p(xao_law_lhs(law), shadow)) ||
      al_truthy(xao_pat_uses_shadow_p(xao_law_rhs(law), shadow))) {
      return nullptr;
    } else if (al_eq(dir, al_sym("fwd"))) {
      const auto m = xao_match_sexp(xao_law_lhs(law), sub_from, AlMap{});
      if (al_is_null(m)) {
        return nullptr;
      } else {
        const auto env = al_tail(m);
        if (!(al_truthy(xao_check_env_pure_ctx(xao_law_fwd_pure(law), env, impure_fns, shadow, tctx)) &&
          al_truthy(xao_check_env_reqs_ctx(xao_law_fwd_reqs(law), env, shadow, int_vars, tctx)) &&
          xao_law_type_ok_k_ctx_p(
            rule_name,
            env,
            sub_to,
            shadow,
            al_narrow<XaoSymAnyMap>(int_vars),
            k,
            tctx
          ))) {
          return nullptr;
        } else {
          const auto inst = xao_subst_sexp(xao_law_rhs(law), env);
          return al_and(al_head(inst), [&]() -> AlVal { return al_equal(al_tail(inst), sub_to); });
        }
      }
    } else if (al_eq(dir, al_sym("bwd")) && xao_law_bidi(law)) {
      const auto m = xao_match_sexp(xao_law_rhs(law), sub_from, AlMap{});
      if (al_is_null(m)) {
        return nullptr;
      } else {
        const auto env = al_tail(m);
        if (!(al_truthy(xao_check_env_pure_ctx(xao_law_bwd_pure(law), env, impure_fns, shadow, tctx)) &&
          al_truthy(xao_check_env_reqs_ctx(xao_law_bwd_reqs(law), env, shadow, int_vars, tctx)) &&
          xao_law_type_ok_k_ctx_p(
            rule_name,
            env,
            sub_to,
            shadow,
            al_narrow<XaoSymAnyMap>(int_vars),
            k,
            tctx
          ))) {
          return nullptr;
        } else {
          const auto inst = xao_subst_sexp(xao_law_lhs(law), env);
          return al_and(al_head(inst), [&]() -> AlVal { return al_equal(al_tail(inst), sub_to); });
        }
      }
    } else {
      return nullptr;
    }
  }
}

/// Root step verifier under type mode k (see xao-law-type-ok-k-p) without extra effect/alias context.
[[nodiscard]] AlVal xao_verify_root_step_k(auto sub_from, auto sub_to, auto rule_name, auto dir, auto law_map, auto impure_fns, auto shadow, auto int_vars, auto k) {
  return xao_verify_root_step_k_ctx(
    sub_from,
    sub_to,
    rule_name,
    dir,
    law_map,
    impure_fns,
    shadow,
    int_vars,
    k,
    nullptr
  );
}

/// Find exact single differing pair in two equal-length lists; returns (nil) if 0 or >1 diffs,
/// or (cons t (cons a b)) if exactly 1 diff.
[[nodiscard]] AlVal xao_find_single_diff_loop(auto xs, auto ys, auto found) {
  if (al_is_null(xs) && al_is_null(ys)) {
    if (al_is_null(found)) {
      return nullptr;
    } else {
      return al_cons(true, found);
    }
  } else if ((!al_is_pair(xs)) || (!al_is_pair(ys))) {
    return nullptr;
  } else if (al_equal(al_head(xs), al_head(ys))) {
    return xao_find_single_diff_loop(al_tail(xs), al_tail(ys), found);
  } else if (!al_is_null(found)) {
    return nullptr;
  } else {
    return xao_find_single_diff_loop(al_tail(xs), al_tail(ys), al_cons(al_head(xs), al_head(ys)));
  }
}

/// Find the unique differing binding RHS between two structurally identical let binding lists.
[[nodiscard]] AlVal xao_find_single_bind_diff(auto b1, auto b2, auto found) {
  if (al_is_null(b1) && al_is_null(b2)) {
    if (al_is_null(found)) {
      return nullptr;
    } else {
      return al_cons(true, found);
    }
  } else if ((!al_is_pair(b1)) || (!al_is_pair(b2))) {
    return nullptr;
  } else {
    const auto p1 = al_head(b1);
    const auto p2 = al_head(b2);
    if (!(al_is_pair(p1) &&
      al_is_pair(p2) &&
      al_truthy(xao_list_len_eq(p1, int64_t{2})) &&
      al_truthy(xao_list_len_eq(p2, int64_t{2})) &&
      al_equal(al_head(p1), al_head(p2)))) {
      return nullptr;
    } else if (al_equal(al_head(al_tail(p1)), al_head(al_tail(p2)))) {
      return xao_find_single_bind_diff(al_tail(b1), al_tail(b2), found);
    } else if (!al_is_null(found)) {
      return nullptr;
    } else {
      return xao_find_single_bind_diff(
        al_tail(b1),
        al_tail(b2),
        al_cons(al_head(al_tail(p1)), al_head(al_tail(p2)))
      );
    }
  }
}

/// Infer fix/int/list/non-int type knowledge for a binding under `tctx`, respecting declared non-int annotations and RHS non-int propagation.
/// A declared `int` or `num` binder keeps its fail-closed kind, and an untyped binder inherits the `int`/`num` taint
/// of its RHS, so neither can be refined into a fixnum fact by the shape of the right-hand side.
[[nodiscard]] AlVal xao_bind_update_intvars_into_ctx(auto b, auto shadow, auto eval_iv, auto target_iv, auto tctx) {
  const auto vs = xao_bind_var_sym(b);
  if (al_is_null(vs)) {
    return target_iv;
  } else {
    const auto has_rhs = al_and(al_is_pair(b), [&]() -> AlVal { return xao_list_len_eq(b, int64_t{2}); });
    const auto bt = xao_bind_var_type(b);
    const auto al = xao_tctx_caller_aliases(tctx);
    const auto dk = xao_declared_type_kind_al(bt, al);
    const auto tk = [&]() -> AlVal {
      if (al_truthy(has_rhs)) {
        return xao_expr_taint_kind_ctx(
          al_head(al_tail(b)),
          shadow,
          al_narrow<XaoSymAnyMap>(eval_iv),
          tctx
        );
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(dk)) {
      return al_put(target_iv, vs, dk);
    } else if (al_truthy(xao_non_int_type_p(bt))) {
      if (al_truthy(has_rhs) &&
        al_truthy(xao_list_type_p(bt)) &&
        al_truthy(xao_list_result_p(al_head(al_tail(b)), shadow, eval_iv))) {
        return al_put(target_iv, vs, xao_mk_list_iv(bt, al));
      } else {
        return al_put(target_iv, vs, xao_mk_non_int_iv(bt, al));
      }
    } else if (!al_is_null(tk)) {
      return al_put(target_iv, vs, tk);
    } else if (al_truthy(has_rhs) && al_truthy(xao_fix_result_p(al_head(al_tail(b)), shadow, eval_iv))) {
      return al_put(target_iv, vs, al_sym("fix"));
    } else if (al_truthy(has_rhs) && al_truthy(xao_int_result_p(al_head(al_tail(b)), shadow, eval_iv))) {
      return al_put(target_iv, vs, al_sym("int"));
    } else if (al_truthy(has_rhs) && al_truthy(xao_list_result_p(al_head(al_tail(b)), shadow, eval_iv))) {
      if (al_is_sym(al_head(al_tail(b))) &&
        al_truthy(xao_ivk_list_p(al_map_get_or(eval_iv, al_head(al_tail(b)), nullptr)))) {
        return al_put(target_iv, vs, al_get(eval_iv, al_head(al_tail(b))));
      } else {
        return al_put(target_iv, vs, al_sym("list"));
      }
    } else if (al_truthy(has_rhs) &&
      al_is_sym(al_head(al_tail(b))) &&
      al_truthy(xao_ivk_non_int_p(al_map_get_or(eval_iv, al_head(al_tail(b)), nullptr)))) {
      return al_put(target_iv, vs, al_get(eval_iv, al_head(al_tail(b))));
    } else if (al_truthy(has_rhs) &&
      xao_expr_may_be_non_int_ctx_p(
        al_head(al_tail(b)),
        shadow,
        al_narrow<XaoSymAnyMap>(eval_iv),
        tctx
      )) {
      return al_put(target_iv, vs, al_sym("non-int"));
    } else {
      return al_del(target_iv, vs);
    }
  }
}

/// Infer fix/int/list/non-int type knowledge for a binding without extra effect/alias context.
[[nodiscard]] AlVal xao_bind_update_intvars_into(auto b, auto shadow, auto eval_iv, auto target_iv) {
  return xao_bind_update_intvars_into_ctx(b, shadow, eval_iv, target_iv, nullptr);
}

/// Update an integer/list type environment in place from one let* binding under `tctx`.
[[nodiscard]] AlVal xao_bind_update_intvars_ctx(auto b, auto shadow, auto iv, auto tctx) {
  return xao_bind_update_intvars_into_ctx(b, shadow, iv, iv, tctx);
}

/// Update an integer/list type environment in place from one let* binding.
[[nodiscard]] AlVal xao_bind_update_intvars(auto b, auto shadow, auto iv) {
  return xao_bind_update_intvars_into_ctx(b, shadow, iv, iv, nullptr);
}

/// Extend shadow and type environments for a parallel let/par-let body under `tctx`.
[[nodiscard]] std::tuple<AlVal, AlVal> xao_let_update_envs_ctx(auto binds, auto shadow, auto iv, auto bsh, auto biv, auto tctx) {
  if (al_is_null(binds)) {
    return std::make_tuple(bsh, biv);
  } else {
    const auto b = al_head(binds);
    const auto vs = xao_bind_var_sym(b);
    if (al_is_null(vs)) {
      return xao_let_update_envs_ctx(al_tail(binds), shadow, iv, bsh, biv, tctx);
    } else {
      return xao_let_update_envs_ctx(
        al_tail(binds),
        shadow,
        iv,
        al_put(bsh, vs, true),
        xao_bind_update_intvars_into_ctx(b, shadow, iv, biv, tctx),
        tctx
      );
    }
  }
}

/// Extend shadow and type environments for a parallel let/par-let body using the outer evaluation scope.
[[nodiscard]] AlVal xao_let_update_envs(auto binds, auto shadow, auto iv, auto bsh, auto biv) {
  return xao_let_update_envs_ctx(binds, shadow, iv, bsh, biv, nullptr);
}

/// Advance shadow and type environments through sequential let* bindings up to a target binding.
[[nodiscard]] std::tuple<AlVal, AlVal> xao_letstar_step_envs(auto binds, auto target_b, auto shadow, auto iv) {
  if (al_is_null(binds)) {
    return std::make_tuple(shadow, iv);
  } else {
    const auto b = al_head(binds);
    const auto vs = xao_bind_var_sym(b);
    if (al_equal(b, target_b)) {
      return std::make_tuple(shadow, iv);
    } else {
      const auto sh1 = al_if(al_is_null(vs), [&]() { return shadow; }, [&]() { return al_put(shadow, vs, true); });
      const auto iv1 = xao_bind_update_intvars(b, shadow, iv);
      return xao_letstar_step_envs(al_tail(binds), target_b, sh1, iv1);
    }
  }
}

/// Find the single differing expression in two lists while invalidating type facts for preceding setq mutations.
[[nodiscard]] AlVal xao_find_single_diff_prefix(auto xs, auto ys, auto iv, auto found) {
  if (al_is_null(xs) && al_is_null(ys)) {
    if (al_is_null(found)) {
      return nullptr;
    } else {
      return al_cons(true, found);
    }
  } else if ((!al_is_pair(xs)) || (!al_is_pair(ys))) {
    return nullptr;
  } else if (al_equal(al_head(xs), al_head(ys))) {
    const auto iv1 = al_if(al_is_null(found), [&]() { return xao_intvars_del_mut_syms(xao_collect_setq_vars(al_head(xs), nullptr), iv); }, [&]() { return iv; });
    return xao_find_single_diff_prefix(al_tail(xs), al_tail(ys), iv1, found);
  } else if (!al_is_null(found)) {
    return nullptr;
  } else {
    return xao_find_single_diff_prefix(
      al_tail(xs),
      al_tail(ys),
      iv,
      std::vector<AlVal>{al_head(xs), al_head(ys), iv}
    );
  }
}

/// Find the single differing binding RHS while invalidating type facts for earlier binding setqs.
[[nodiscard]] AlVal xao_find_single_bind_diff_iv(auto b1, auto b2, auto iv, auto found) {
  if (al_is_null(b1) && al_is_null(b2)) {
    if (al_is_null(found)) {
      return nullptr;
    } else {
      return al_cons(true, found);
    }
  } else if ((!al_is_pair(b1)) || (!al_is_pair(b2))) {
    return nullptr;
  } else {
    const auto p1 = al_head(b1);
    const auto p2 = al_head(b2);
    if (!(al_is_pair(p1) &&
      al_is_pair(p2) &&
      al_truthy(xao_list_len_eq(p1, int64_t{2})) &&
      al_truthy(xao_list_len_eq(p2, int64_t{2})) &&
      al_equal(al_head(p1), al_head(p2)))) {
      return nullptr;
    } else if (al_equal(al_head(al_tail(p1)), al_head(al_tail(p2)))) {
      const auto iv1 = al_if(al_is_null(found), [&]() { return xao_intvars_del_mut_syms(xao_collect_setq_vars(al_head(al_tail(p1)), nullptr), iv); }, [&]() { return iv; });
      return xao_find_single_bind_diff_iv(al_tail(b1), al_tail(b2), iv1, found);
    } else if (!al_is_null(found)) {
      return nullptr;
    } else {
      return xao_find_single_bind_diff_iv(
        al_tail(b1),
        al_tail(b2),
        iv,
        std::vector<AlVal>{al_head(al_tail(p1)), al_head(al_tail(p2)), iv}
      );
    }
  }
}

/// Find the single differing let* binding RHS while tracking sequential shadowing, setq invalidation, and `tctx`.
[[nodiscard]] AlVal xao_find_letstar_bind_diff_ctx(auto b1, auto b2, auto shadow, auto iv, auto muts, auto found, auto tctx) {
  if (al_is_null(b1) && al_is_null(b2)) {
    if (al_is_null(found)) {
      return nullptr;
    } else {
      return al_cons(true, found);
    }
  } else if ((!al_is_pair(b1)) || (!al_is_pair(b2))) {
    return nullptr;
  } else {
    const auto p1 = al_head(b1);
    const auto p2 = al_head(b2);
    if (!(al_is_pair(p1) &&
      al_is_pair(p2) &&
      al_truthy(xao_list_len_eq(p1, int64_t{2})) &&
      al_truthy(xao_list_len_eq(p2, int64_t{2})) &&
      al_equal(al_head(p1), al_head(p2)))) {
      return nullptr;
    } else if (al_equal(al_head(al_tail(p1)), al_head(al_tail(p2)))) {
      const auto vs = xao_bind_var_sym(p1);
      const auto sh1 = al_if(al_is_null(vs), [&]() { return shadow; }, [&]() { return al_put(shadow, vs, true); });
      const auto iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(al_head(al_tail(p1)), nullptr), iv);
      const auto iv1 = xao_intvars_del_mut_syms(muts, xao_bind_update_intvars_ctx(p1, shadow, iv0, tctx));
      return xao_find_letstar_bind_diff_ctx(al_tail(b1), al_tail(b2), sh1, iv1, muts, found, tctx);
    } else if (!al_is_null(found)) {
      return nullptr;
    } else {
      const auto rec = std::vector<AlVal>{al_head(al_tail(p1)), al_head(al_tail(p2)), shadow, iv};
      return xao_find_letstar_bind_diff_ctx(al_tail(b1), al_tail(b2), shadow, iv, muts, rec, tctx);
    }
  }
}

/// Find the single differing let* binding RHS without extra effect/alias context.
[[nodiscard]] AlVal xao_find_letstar_bind_diff(auto b1, auto b2, auto shadow, auto iv, auto muts, auto found) {
  return xao_find_letstar_bind_diff_ctx(b1, b2, shadow, iv, muts, found, nullptr);
}

/// Compute the shadow and type environments active in a let* body after all sequential bindings under `tctx`.
[[nodiscard]] std::tuple<AlVal, AlVal> xao_letstar_final_envs_ctx(auto binds, auto shadow, auto iv, auto muts, auto tctx) {
  if (al_is_null(binds)) {
    return std::make_tuple(shadow, iv);
  } else {
    const auto b = al_head(binds);
    const auto vs = xao_bind_var_sym(b);
    const auto sh1 = al_if(al_is_null(vs), [&]() { return shadow; }, [&]() { return al_put(shadow, vs, true); });
    const auto iv0 = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return xao_intvars_del_mut_syms(xao_collect_setq_vars(al_head(al_tail(b)), nullptr), iv); }, [&]() { return iv; });
    const auto iv1 = xao_intvars_del_mut_syms(muts, xao_bind_update_intvars_ctx(b, shadow, iv0, tctx));
    return xao_letstar_final_envs_ctx(al_tail(binds), sh1, iv1, muts, tctx);
  }
}

/// Compute the shadow and type environments active in a let* body after all sequential bindings.
[[nodiscard]] AlVal xao_letstar_final_envs(auto binds, auto shadow, auto iv, auto muts) {
  return xao_letstar_final_envs_ctx(binds, shadow, iv, muts, nullptr);
}

/// Collect all variables mutated by setq inside the RHS expressions of a binding list.
[[nodiscard]] AlVal xao_binds_rhs_setq_syms(auto binds, auto acc) {
  if (al_is_null(binds)) {
    return acc;
  } else {
    const auto b = al_head(binds);
    if (al_is_pair(b) && al_is_pair(al_tail(b))) {
      return xao_binds_rhs_setq_syms(al_tail(binds), xao_collect_setq_vars(al_head(al_tail(b)), acc));
    } else {
      return xao_binds_rhs_setq_syms(al_tail(binds), acc);
    }
  }
}

/// Congruence step under let/par-let: either the bindings are unchanged and one body form differs (verified
/// under the parallel-binding envs) or the body is unchanged and exactly one binding RHS differs.
[[nodiscard]] AlVal xao_vstep_let(auto from, auto to, auto rule_name, auto dir, auto law_map, auto impure_fns, auto shadow, auto int_vars, auto tctx) {
  const auto b1 = al_head(al_tail(from));
  const auto b2 = al_head(al_tail(to));
  const auto body1 = al_tail(al_tail(from));
  const auto body2 = al_tail(al_tail(to));
  if (al_equal(b1, b2)) {
    if (!(al_truthy(xao_proper_list_p(b1)) &&
      al_truthy(xao_valid_let_binds_with_p(b1, nullptr, tctx)))) {
      return nullptr;
    } else {
      const auto muts = xao_collect_setq_vars_list(body1, xao_binds_rhs_setq_syms(b1, nullptr));
      const auto iv0 = xao_intvars_del_mut_syms(muts, int_vars);
      const auto [bsh, biv0] = xao_let_update_envs_ctx(b1, shadow, iv0, shadow, iv0, tctx);
      const auto biv = xao_intvars_del_mut_syms(muts, biv0);
      const auto d = xao_find_single_diff_prefix(body1, body2, biv, nullptr);
      return al_and(
        (!al_is_null(d)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto rec = al_tail(d);
            return xao_verify_one_step_ctx_eff(
              al_at_c<0>(rec),
              al_at_c<1>(rec),
              rule_name,
              dir,
              law_map,
              impure_fns,
              bsh,
              al_at_c<2>(rec),
              tctx
            );
          }();
        }
      );
    }
  } else if (al_equal(body1, body2)) {
    if (!(al_truthy(xao_proper_list_p(b1)) &&
      al_truthy(xao_valid_let_binds_with_p(b1, nullptr, tctx)))) {
      return nullptr;
    } else {
      const auto muts = xao_collect_setq_vars_list(body1, xao_binds_rhs_setq_syms(b1, nullptr));
      const auto iv0 = xao_intvars_del_mut_syms(muts, int_vars);
      const auto d = xao_find_single_bind_diff_iv(b1, b2, iv0, nullptr);
      return al_and(
        (!al_is_null(d)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto rec = al_tail(d);
            return xao_verify_one_step_ctx_eff(
              al_at_c<0>(rec),
              al_at_c<1>(rec),
              rule_name,
              dir,
              law_map,
              impure_fns,
              shadow,
              al_at_c<2>(rec),
              tctx
            );
          }();
        }
      );
    }
  } else {
    return nullptr;
  }
}

/// Congruence step under let*: one body form differs under the final sequential envs, or exactly one
/// binding RHS differs under the envs of the bindings before it.
[[nodiscard]] AlVal xao_vstep_letstar(auto from, auto to, auto rule_name, auto dir, auto law_map, auto impure_fns, auto shadow, auto int_vars, auto tctx) {
  const auto b1 = al_head(al_tail(from));
  const auto b2 = al_head(al_tail(to));
  const auto body1 = al_tail(al_tail(from));
  const auto body2 = al_tail(al_tail(to));
  if (al_equal(b1, b2)) {
    if (!(al_truthy(xao_proper_list_p(b1)) &&
      al_truthy(xao_valid_let_binds_with_p(b1, nullptr, tctx)))) {
      return nullptr;
    } else {
      const auto muts = xao_collect_setq_vars_list(body1, xao_binds_rhs_setq_syms(b1, nullptr));
      const auto iv0 = xao_intvars_del_mut_syms(muts, int_vars);
      const auto [bsh, biv] = xao_letstar_final_envs_ctx(b1, shadow, iv0, muts, tctx);
      const auto d = xao_find_single_diff_prefix(body1, body2, biv, nullptr);
      return al_and(
        (!al_is_null(d)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto rec = al_tail(d);
            return xao_verify_one_step_ctx_eff(
              al_at_c<0>(rec),
              al_at_c<1>(rec),
              rule_name,
              dir,
              law_map,
              impure_fns,
              bsh,
              al_at_c<2>(rec),
              tctx
            );
          }();
        }
      );
    }
  } else if (al_equal(body1, body2)) {
    if (!(al_truthy(xao_proper_list_p(b1)) &&
      al_truthy(xao_valid_let_binds_with_p(b1, nullptr, tctx)))) {
      return nullptr;
    } else {
      const auto muts = xao_collect_setq_vars_list(body1, xao_binds_rhs_setq_syms(b1, nullptr));
      const auto iv0 = xao_intvars_del_mut_syms(muts, int_vars);
      const auto d = xao_find_letstar_bind_diff_ctx(b1, b2, shadow, iv0, muts, nullptr, tctx);
      return al_and(
        (!al_is_null(d)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto rec = al_tail(d);
            return xao_verify_one_step_ctx_eff(
              al_at_c<0>(rec),
              al_at_c<1>(rec),
              rule_name,
              dir,
              law_map,
              impure_fns,
              al_at_c<2>(rec),
              al_at_c<3>(rec),
              tctx
            );
          }();
        }
      );
    }
  } else {
    return nullptr;
  }
}

/// Congruence step under lambda: params and return prefix must match, and one body form differs under the
/// param-shadowed envs.
[[nodiscard]] AlVal xao_vstep_lambda(auto from, auto to, auto rule_name, auto dir, auto law_map, auto impure_fns, auto shadow, auto int_vars, auto tctx) {
  if (!((xao_proper_list_len(from) >= int64_t{3}) &&
    al_truthy(xao_list_len_eq(from, xao_proper_list_len(to))))) {
    return nullptr;
  } else {
    const auto [ok1, ps1, rpre1, body1] = xao_split_lambda_parts_with(from, tctx);
    const auto [ok2, ps2, rpre2, body2] = xao_split_lambda_parts_with(to, tctx);
    if (!(al_truthy(ok1) && al_truthy(ok2) && al_equal(ps1, ps2) && al_equal(rpre1, rpre2))) {
      return nullptr;
    } else {
      const auto psh = xao_shadow_add_params(ps1, shadow);
      const auto muts = xao_collect_setq_vars_list(body1, nullptr);
      const auto piv = xao_intvars_del_mut_syms(
        muts,
        xao_intvars_update_binder_params_al(ps1, int_vars, xao_tctx_caller_aliases(tctx))
      );
      const auto d = xao_find_single_diff_prefix(body1, body2, piv, nullptr);
      return al_and(
        (!al_is_null(d)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto rec = al_tail(d);
            return xao_verify_one_step_ctx_eff(
              al_at_c<0>(rec),
              al_at_c<1>(rec),
              rule_name,
              dir,
              law_map,
              impure_fns,
              psh,
              al_at_c<2>(rec),
              tctx
            );
          }();
        }
      );
    }
  }
}

/// Congruence step under mv-let/bind: identical valid binders, then either the RHS differs or one body form
/// differs under the binder-shadowed envs.
[[nodiscard]] AlVal xao_vstep_mv_bind(auto from, auto to, auto rule_name, auto dir, auto law_map, auto impure_fns, auto shadow, auto int_vars, auto tctx) {
  if (!((xao_proper_list_len(from) >= int64_t{4}) &&
    al_truthy(xao_list_len_eq(from, xao_proper_list_len(to))) &&
    al_equal(al_head(al_tail(from)), al_head(al_tail(to))) &&
    al_truthy(xao_proper_list_p(al_head(al_tail(from)))) &&
    al_truthy(xao_valid_typed_binders_with_p(al_head(al_tail(from)), tctx)))) {
    return nullptr;
  } else {
    const auto rhs1 = al_nth(int64_t{2}, from);
    const auto rhs2 = al_nth(int64_t{2}, to);
    const auto body1 = al_tail(al_tail(al_tail(from)));
    const auto body2 = al_tail(al_tail(al_tail(to)));
    if (al_equal(body1, body2)) {
      return xao_verify_one_step_ctx_eff(
        rhs1,
        rhs2,
        rule_name,
        dir,
        law_map,
        impure_fns,
        shadow,
        int_vars,
        tctx
      );
    } else if (al_equal(rhs1, rhs2)) {
      const auto bsh = xao_shadow_add_params(al_head(al_tail(from)), shadow);
      const auto iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(rhs1, nullptr), int_vars);
      const auto biv = xao_bind_update_mv_intvars(al_head(al_tail(from)), rhs1, shadow, int_vars, iv0, tctx);
      const auto d = xao_find_single_diff_prefix(body1, body2, biv, nullptr);
      return al_and(
        (!al_is_null(d)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto rec = al_tail(d);
            return xao_verify_one_step_ctx_eff(
              al_at_c<0>(rec),
              al_at_c<1>(rec),
              rule_name,
              dir,
              law_map,
              impure_fns,
              bsh,
              al_at_c<2>(rec),
              tctx
            );
          }();
        }
      );
    } else {
      return nullptr;
    }
  }
}

/// Congruence step under case: either the scrutinee differs, or one clause with the same keys differs in
/// exactly one body form.
[[nodiscard]] AlVal xao_vstep_case(auto from, auto to, auto rule_name, auto dir, auto law_map, auto impure_fns, auto shadow, auto int_vars, auto tctx) {
  const auto s1 = al_head(al_tail(from));
  const auto s2 = al_head(al_tail(to));
  const auto cs1 = al_tail(al_tail(from));
  const auto cs2 = al_tail(al_tail(to));
  if (al_equal(cs1, cs2)) {
    return xao_verify_one_step_ctx_eff(
      s1,
      s2,
      rule_name,
      dir,
      law_map,
      impure_fns,
      shadow,
      int_vars,
      tctx
    );
  } else if (al_equal(s1, s2)) {
    const auto d = xao_find_single_diff_loop(cs1, cs2, nullptr);
    if (al_is_null(d)) {
      return nullptr;
    } else {
      const auto c1 = al_head(al_tail(d));
      const auto c2 = al_tail(al_tail(d));
      if (!(al_is_pair(c1) &&
        al_is_pair(c2) &&
        al_truthy(xao_proper_list_p(c1)) &&
        al_truthy(xao_proper_list_p(c2)) &&
        al_is_pair(al_tail(c1)) &&
        al_is_pair(al_tail(c2)) &&
        al_equal(al_head(c1), al_head(c2)))) {
        return nullptr;
      } else {
        const auto iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(s1, nullptr), int_vars);
        const auto db = xao_find_single_diff_prefix(al_tail(c1), al_tail(c2), iv0, nullptr);
        return al_and(
          (!al_is_null(db)),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto rec = al_tail(db);
              return xao_verify_one_step_ctx_eff(
                al_at_c<0>(rec),
                al_at_c<1>(rec),
                rule_name,
                dir,
                law_map,
                impure_fns,
                shadow,
                al_at_c<2>(rec),
                tctx
              );
            }();
          }
        );
      }
    }
  } else {
    return nullptr;
  }
}

/// Congruence step under match/recv-match: the scrutinee differs, an :after clause differs in its timeout or
/// body, or one same-pattern clause body differs under its pattern-bound envs (a :when guard never changes).
[[nodiscard]] AlVal xao_vstep_match(auto hd, auto from, auto to, auto rule_name, auto dir, auto law_map, auto impure_fns, auto shadow, auto int_vars, auto tctx) {
  const auto is_m = al_eq(hd, al_sym("match"));
  const auto s1 = al_if(al_truthy(is_m), [&]() { return al_head(al_tail(from)); }, [&]() { return nullptr; });
  const auto s2 = al_if(al_truthy(is_m), [&]() { return al_head(al_tail(to)); }, [&]() { return nullptr; });
  const auto cs1 = al_if(al_truthy(is_m), [&]() { return al_tail(al_tail(from)); }, [&]() { return al_tail(from); });
  const auto cs2 = al_if(al_truthy(is_m), [&]() { return al_tail(al_tail(to)); }, [&]() { return al_tail(to); });
  if (al_truthy(is_m) && al_equal(cs1, cs2)) {
    return xao_verify_one_step_ctx_eff(
      s1,
      s2,
      rule_name,
      dir,
      law_map,
      impure_fns,
      shadow,
      int_vars,
      tctx
    );
  } else if ((!al_truthy(is_m)) || al_equal(s1, s2)) {
    const auto d = xao_find_single_diff_loop(cs1, cs2, nullptr);
    if (al_is_null(d)) {
      return nullptr;
    } else {
      const auto c1 = al_head(al_tail(d));
      const auto c2 = al_tail(al_tail(d));
      if (!(al_is_pair(c1) &&
        al_is_pair(c2) &&
        al_truthy(xao_proper_list_p(c1)) &&
        al_truthy(xao_proper_list_p(c2)) &&
        al_is_pair(al_tail(c1)) &&
        al_is_pair(al_tail(c2)))) {
        return nullptr;
      } else if ((!al_truthy(is_m)) &&
        al_is_pair(al_head(c1)) &&
        al_is_pair(al_head(c2)) &&
        al_is_sym(al_head(al_head(c1))) &&
        al_equal(al_string_downcase(al_str(al_head(al_head(c1)))), ":after") &&
        al_equal(al_head(al_head(c1)), al_head(al_head(c2)))) {
        const auto a1 = al_head(c1);
        const auto a2 = al_head(c2);
        if (al_equal(al_tail(c1), al_tail(c2)) &&
          al_is_pair(al_tail(a1)) &&
          al_is_pair(al_tail(a2)) &&
          al_equal(al_tail(al_tail(a1)), al_tail(al_tail(a2)))) {
          return xao_verify_one_step_ctx_eff(
            al_head(al_tail(a1)),
            al_head(al_tail(a2)),
            rule_name,
            dir,
            law_map,
            impure_fns,
            shadow,
            int_vars,
            tctx
          );
        } else if (al_equal(a1, a2)) {
          const auto iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars_list(al_tail(a1), nullptr), int_vars);
          const auto db = xao_find_single_diff_prefix(al_tail(c1), al_tail(c2), iv0, nullptr);
          return al_and(
            (!al_is_null(db)),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto rec = al_tail(db);
                return xao_verify_one_step_ctx_eff(
                  al_at_c<0>(rec),
                  al_at_c<1>(rec),
                  rule_name,
                  dir,
                  law_map,
                  impure_fns,
                  shadow,
                  al_at_c<2>(rec),
                  tctx
                );
              }();
            }
          );
        } else {
          return nullptr;
        }
      } else if (!(al_equal(al_head(c1), al_head(c2)))) {
        return al_and(
          al_equal(al_tail(c1), al_tail(c2)),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto iv0 = al_if(al_truthy(is_m), [&]() { return xao_intvars_del_mut_syms(xao_collect_setq_vars(s1, nullptr), int_vars); }, [&]() { return int_vars; });
              return xao_t18_vstep_pat(
                al_head(c1),
                al_head(c2),
                rule_name,
                dir,
                law_map,
                impure_fns,
                shadow,
                iv0,
                tctx
              );
            }();
          }
        );
      } else {
        const auto pvars = xao_collect_match_pat_vars(al_head(c1), nullptr);
        const auto csh = xao_shadow_add_syms(pvars, shadow);
        const auto scrut_ni = ((!al_truthy(is_m)) ||
          xao_expr_may_be_non_int_ctx_p(s1, shadow, al_narrow<XaoSymAnyMap>(int_vars), tctx));
        const auto iv0 = al_if(al_truthy(is_m), [&]() { return xao_intvars_del_mut_syms(xao_collect_setq_vars(s1, nullptr), int_vars); }, [&]() { return int_vars; });
        const auto scrut_k = [&]() -> AlVal {
          if (al_truthy(is_m)) {
            return xao_scrutinee_pvar_kind_ctx(
              s1,
              al_truthy(scrut_ni),
              shadow,
              al_narrow<XaoSymAnyMap>(int_vars),
              tctx
            );
          } else {
            return al_sym("num");
          }
        }();
        const auto civ = xao_match_clause_iv(
          al_head(c1),
          al_if(al_truthy(is_m), [&]() { return s1; }, [&]() { return nullptr; }),
          scrut_k,
          shadow,
          iv0,
          tctx
        );
        const auto db = xao_find_single_diff_prefix(al_tail(c1), al_tail(c2), civ, nullptr);
        return al_and(
          (!al_is_null(db)),
          [&]() -> AlVal {
            return al_and(
              (!(al_is_pair(al_at_c<0>(al_tail(db))) &&
                al_is_sym(al_head(al_at_c<0>(al_tail(db)))) &&
                al_equal(al_string_downcase(al_str(al_head(al_at_c<0>(al_tail(db))))), ":when"))),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto rec = al_tail(db);
                  return xao_verify_one_step_ctx_eff(
                    al_at_c<0>(rec),
                    al_at_c<1>(rec),
                    rule_name,
                    dir,
                    law_map,
                    impure_fns,
                    csh,
                    al_at_c<2>(rec),
                    tctx
                  );
                }();
              }
            );
          }
        );
      }
    }
  } else {
    return nullptr;
  }
}

/// Congruence step under cond: exactly one same-length clause differs in one position, never in an else/t
/// test.
[[nodiscard]] AlVal xao_vstep_cond(auto from, auto to, auto rule_name, auto dir, auto law_map, auto impure_fns, auto shadow, auto int_vars, auto tctx) {
  const auto d = xao_find_single_diff_prefix(al_tail(from), al_tail(to), int_vars, nullptr);
  if (al_is_null(d)) {
    return nullptr;
  } else {
    const auto drec = al_tail(d);
    const auto c1 = al_at_c<0>(drec);
    const auto c2 = al_at_c<1>(drec);
    const auto iv0 = al_at_c<2>(drec);
    if (!(al_is_pair(c1) &&
      al_is_pair(c2) &&
      al_truthy(xao_proper_list_p(c1)) &&
      al_truthy(xao_proper_list_p(c2)) &&
      al_truthy(xao_list_len_eq(c1, xao_proper_list_len(c2))))) {
      return nullptr;
    } else {
      const auto dc = xao_find_single_diff_prefix(c1, c2, iv0, nullptr);
      if (al_is_null(dc)) {
        return nullptr;
      } else {
        const auto crec = al_tail(dc);
        if (al_equal(al_at_c<0>(crec), al_head(c1)) &&
          (al_eq(al_head(c1), al_sym("else")) || al_eq(al_head(c1), true))) {
          return nullptr;
        } else {
          return xao_verify_one_step_ctx_eff(
            al_at_c<0>(crec),
            al_at_c<1>(crec),
            rule_name,
            dir,
            law_map,
            impure_fns,
            shadow,
            al_at_c<2>(crec),
            tctx
          );
        }
      }
    }
  }
}

/// Zero-trust congruence step verifier locating the single rewritten subterm across scoping, control forms, and effect/alias context `tctx`.
[[nodiscard]] AlVal xao_verify_one_step_ctx_eff(auto from, auto to, auto rule_name, auto dir, auto law_map, auto impure_fns, auto shadow, auto int_vars, auto tctx) {
  if (al_equal(from, to)) {
    return nullptr;
  } else if (al_truthy(xao_verify_root_step_k_ctx(
    from,
    to,
    rule_name,
    dir,
    law_map,
    impure_fns,
    shadow,
    int_vars,
    nullptr,
    tctx
  ))) {
    return true;
  } else if (!(al_is_pair(from) &&
    al_is_pair(to) &&
    al_truthy(xao_proper_list_p(from)) &&
    al_truthy(xao_proper_list_p(to)) &&
    al_is_sym(al_head(from)) &&
    al_eq(al_head(from), al_head(to)))) {
    return nullptr;
  } else {
    const auto hd = al_head(from);
    if (al_eq(hd, al_sym("quote"))) {
      return nullptr;
    } else if (al_eq(hd, al_sym("defvar"))) {
      return nullptr;
    } else if (al_eq(hd, al_sym("->>"))) {
      return nullptr;
    } else if (al_eq(hd, al_sym("future")) &&
      al_truthy(xao_list_len_eq(from, int64_t{2})) &&
      al_truthy(xao_list_len_eq(to, int64_t{2}))) {
      return xao_verify_one_step_ctx_eff(
        al_head(al_tail(from)),
        al_head(al_tail(to)),
        rule_name,
        dir,
        law_map,
        impure_fns,
        shadow,
        int_vars,
        tctx
      );
    } else if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let"))) &&
      (xao_proper_list_len(from) >= int64_t{3}) &&
      al_truthy(xao_list_len_eq(from, xao_proper_list_len(to)))) {
      return xao_vstep_let(from, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx);
    } else if (al_eq(hd, al_sym("let*")) &&
      (xao_proper_list_len(from) >= int64_t{3}) &&
      al_truthy(xao_list_len_eq(from, xao_proper_list_len(to)))) {
      return xao_vstep_letstar(from, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx);
    } else if (al_eq(hd, al_sym("lambda"))) {
      return xao_vstep_lambda(from, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx);
    } else if (al_eq(hd, al_sym("mv-let")) || al_eq(hd, al_sym("bind"))) {
      return xao_vstep_mv_bind(from, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx);
    } else if (al_eq(hd, al_sym("case")) &&
      (xao_proper_list_len(from) >= int64_t{2}) &&
      al_truthy(xao_list_len_eq(from, xao_proper_list_len(to)))) {
      return xao_vstep_case(from, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx);
    } else if ((al_eq(hd, al_sym("match")) || al_eq(hd, al_sym("recv-match"))) &&
      (xao_proper_list_len(from) >= (al_eq(hd, al_sym("match")) ? int64_t{2} : int64_t{1})) &&
      al_truthy(xao_list_len_eq(from, xao_proper_list_len(to)))) {
      return xao_vstep_match(
        hd,
        from,
        to,
        rule_name,
        dir,
        law_map,
        impure_fns,
        shadow,
        int_vars,
        tctx
      );
    } else if (al_eq(hd, al_sym("if-some")) || al_eq(hd, al_sym("when-some"))) {
      return xao_t18_vstep_some(
        hd,
        from,
        to,
        rule_name,
        dir,
        law_map,
        impure_fns,
        shadow,
        int_vars,
        tctx
      );
    } else if (al_eq(hd, al_sym("if-match")) || al_eq(hd, al_sym("when-match"))) {
      return xao_t18_vstep_ifmatch(
        hd,
        from,
        to,
        rule_name,
        dir,
        law_map,
        impure_fns,
        shadow,
        int_vars,
        tctx
      );
    } else if (al_eq(hd, al_sym("cond")) && al_truthy(xao_list_len_eq(from, xao_proper_list_len(to)))) {
      return xao_vstep_cond(from, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx);
    } else if (al_eq(hd, al_sym("while"))) {
      const auto iv_w = xao_intvars_del_mut_syms(xao_collect_setq_vars_list(al_tail(from), nullptr), int_vars);
      const auto d = xao_find_single_diff_loop(al_tail(from), al_tail(to), nullptr);
      return al_and(
        (!al_is_null(d)),
        [&]() -> AlVal {
          return xao_verify_one_step_ctx_eff(
            al_head(al_tail(d)),
            al_tail(al_tail(d)),
            rule_name,
            dir,
            law_map,
            impure_fns,
            shadow,
            iv_w,
            tctx
          );
        }
      );
    } else if (al_eq(hd, al_sym("setq")) &&
      al_truthy(xao_list_len_eq(from, int64_t{3})) &&
      al_truthy(xao_list_len_eq(to, int64_t{3})) &&
      al_equal(al_head(al_tail(from)), al_head(al_tail(to)))) {
      return xao_verify_one_step_ctx_eff(
        al_nth(int64_t{2}, from),
        al_nth(int64_t{2}, to),
        rule_name,
        dir,
        law_map,
        impure_fns,
        shadow,
        int_vars,
        tctx
      );
    } else {
      const auto d = xao_find_single_diff_prefix(al_tail(from), al_tail(to), int_vars, nullptr);
      return al_and(
        (!al_is_null(d)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto rec = al_tail(d);
            return xao_verify_one_step_ctx_eff(
              al_at_c<0>(rec),
              al_at_c<1>(rec),
              rule_name,
              dir,
              law_map,
              impure_fns,
              shadow,
              al_at_c<2>(rec),
              tctx
            );
          }();
        }
      );
    }
  }
}

/// Zero-trust congruence step verifier without extra effect/alias context.
[[nodiscard]] AlVal xao_verify_one_step_ctx(auto from, auto to, auto rule_name, auto dir, auto law_map, auto impure_fns, auto shadow, auto int_vars) {
  return xao_verify_one_step_ctx_eff(
    from,
    to,
    rule_name,
    dir,
    law_map,
    impure_fns,
    shadow,
    int_vars,
    nullptr
  );
}

/// Verify a single equational rewrite step under empty lexical shadow and type environments.
[[nodiscard]] AlVal xao_verify_one_step(auto from, auto to, auto rule_name, auto dir, auto law_map, auto impure_fns) {
  return xao_verify_one_step_ctx_eff(
    from,
    to,
    rule_name,
    dir,
    law_map,
    impure_fns,
    AlMap{},
    AlMap{},
    nullptr
  );
}

/// Replay and verify a sequential chain of proof steps from source expression to target expression.
[[nodiscard]] AlVal xao_verify_chain_loop(auto cur, auto target, auto steps, auto law_map, auto impure_fns, auto shadow, auto int_vars) {
  return xao_verify_chain_loop_k_ctx(
    cur,
    target,
    steps,
    law_map,
    impure_fns,
    shadow,
    int_vars,
    nullptr,
    nullptr
  );
}

/// Chain verifier for a def body root of declared class `k` under effect/alias context `tctx`.
[[nodiscard]] AlVal xao_verify_chain_loop_k_ctx(auto cur, auto target, auto steps, auto law_map, auto impure_fns, auto shadow, auto int_vars, auto k, auto tctx) {
  if (al_is_null(steps)) {
    return al_equal(cur, target);
  } else {
    const auto st = al_head(steps);
    const auto sfrom = al_nth(int64_t{0}, st);
    const auto sto = al_nth(int64_t{1}, st);
    const auto srule = al_nth(int64_t{2}, st);
    const auto sdir = al_nth(int64_t{3}, st);
    if (!(al_equal(cur, sfrom))) {
      return nullptr;
    } else if (!(al_truthy(xao_verify_one_step_ctx_eff(
        sfrom,
        sto,
        srule,
        sdir,
        law_map,
        impure_fns,
        shadow,
        int_vars,
        tctx
      )) ||
      ((!al_is_null(k)) &&
        al_truthy(xao_verify_root_step_k_ctx(
          sfrom,
          sto,
          srule,
          sdir,
          law_map,
          impure_fns,
          shadow,
          int_vars,
          k,
          tctx
        ))))) {
      return nullptr;
    } else {
      return xao_verify_chain_loop_k_ctx(
        sto,
        target,
        al_tail(steps),
        law_map,
        impure_fns,
        shadow,
        int_vars,
        k,
        tctx
      );
    }
  }
}

/// Chain verifier for a def body root of declared class k without extra effect/alias context.
[[nodiscard]] AlVal xao_verify_chain_loop_k(auto cur, auto target, auto steps, auto law_map, auto impure_fns, auto shadow, auto int_vars, auto k) {
  return xao_verify_chain_loop_k_ctx(
    cur,
    target,
    steps,
    law_map,
    impure_fns,
    shadow,
    int_vars,
    k,
    nullptr
  );
}

/// Independently verify an entire e-graph proof certificate under a lexical shadow and type context.
[[nodiscard]] AlVal xao_verify_rewrite_ctx(auto orig_expr, auto opt_expr, auto proof_steps, auto laws, auto impure_fns, auto shadow, auto int_vars) {
  if (al_is_null(proof_steps)) {
    return al_equal(orig_expr, opt_expr);
  } else {
    const auto law_map = xao_build_law_map(al_narrow<std::vector<std::vector<AlVal>>>(laws));
    return xao_verify_chain_loop(
      orig_expr,
      opt_expr,
      proof_steps,
      law_map,
      impure_fns,
      shadow,
      int_vars
    );
  }
}

/// Independently verify an equational proof certificate with an interprocedural impure-function map.
[[nodiscard]] AlVal xao_verify_rewrite_with(auto orig_expr, auto opt_expr, auto proof_steps, auto laws, auto impure_fns) {
  return xao_verify_rewrite_ctx(
    orig_expr,
    opt_expr,
    proof_steps,
    laws,
    impure_fns,
    AlMap{},
    AlMap{}
  );
}

/// Independently verify an equational proof certificate under default empty environments.
[[nodiscard]] AlVal xao_verify_rewrite(auto orig_expr, auto opt_expr, auto proof_steps, auto laws) {
  return xao_verify_rewrite_ctx(
    orig_expr,
    opt_expr,
    proof_steps,
    laws,
    nullptr,
    AlMap{},
    AlMap{}
  );
}

/// Independently re-check a literal-get rewrite of one expression (`o` rewritten to `n`) by a parallel walk: equal
/// subtrees pass, a node the law fires on must map to the rewrite of its selected value, opaque forms must be
/// untouched, and every other node must keep its head and arity with each subform re-checked under the binders it
/// sees. Any mismatch rejects the whole rewrite of the def.
[[nodiscard]] bool xao_litget_verify(auto o, auto n, auto shadow, auto int_vars, auto impure_fns) {
  if (al_equal(o, n)) {
    return true;
  } else if (!(al_is_pair(o) && al_truthy(xao_proper_list_p(o)))) {
    return false;
  } else if (al_truthy(xao_t15_lg_opaque_head_p(al_head(o)))) {
    return false;
  } else {
    const auto v = al_if(al_is_sym(al_head(o)), [&]() { return xao_t15_litget_step(o, shadow, int_vars, impure_fns); }, [&]() { return al_sym("none"); });
    if (!(al_eq(v, al_sym("none")))) {
      return xao_litget_verify(v, n, shadow, int_vars, impure_fns);
    } else {
      return (al_is_pair(n) &&
        al_truthy(xao_proper_list_p(n)) &&
        al_equal(al_head(o), al_head(n)) &&
        (xao_proper_list_len(o) == xao_proper_list_len(n)) &&
        xao_litget_verify_list(
          al_tail(o),
          al_tail(n),
          xao_t15_form_shadow(o, shadow),
          xao_t15_form_iv(o, int_vars),
          impure_fns
        ));
    }
  }
}

/// Pairwise xao-litget-verify over two equal-length lists of forms.
[[nodiscard]] bool xao_litget_verify_list(auto os, auto ns, auto shadow, auto int_vars, auto impure_fns) {
  if (al_is_null(os) && al_is_null(ns)) {
    return true;
  } else if (!(al_is_pair(os) && al_is_pair(ns))) {
    return false;
  } else if (xao_litget_verify(al_head(os), al_head(ns), shadow, int_vars, impure_fns)) {
    return xao_litget_verify_list(al_tail(os), al_tail(ns), shadow, int_vars, impure_fns);
  } else {
    return false;
  }
}

