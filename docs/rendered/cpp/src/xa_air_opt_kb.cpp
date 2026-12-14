// [Alien pure view (cpp) | 265 fns, 0 structs | 0 effectful]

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
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_format_sexp(const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_air_opt_kb_cover_loop(auto n, auto acc);
[[nodiscard]] AlVal xa_air_opt_kb_tz_loop(auto w, int64_t k);
[[nodiscard]] AlVal xa_air_opt_kb_def_of(auto op, auto valtbl, auto blocks);
[[nodiscard]] int64_t xa_air_opt_kb_near_def(std::vector<AlVal> insts, int64_t i, auto name, int64_t k);
[[nodiscard]] AlVal xa_air_opt_kb_near_args(std::vector<AlVal> insts, int64_t j, auto args, auto valtbl, int64_t depth, auto av_m);
[[nodiscard]] AlVal xa_air_opt_kb_st_xs(auto chain, auto xs, auto ranged, auto acc);
[[nodiscard]] AlVal xa_air_opt_kb_st_src2();
[[nodiscard]] AlVal xa_air_opt_kb_st_src3();
[[nodiscard]] AlVal xa_air_opt_kb_st_src4();
[[nodiscard]] AlVal xa_air_opt_kb_st_long_links(int64_t i, int64_t n, auto acc);
[[nodiscard]] int64_t xa_air_opt_kb_st_count_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto op, int64_t acc);
[[nodiscard]] AlVal xa_air_opt_kb_st_kb_fns(auto fns, auto acc);
[[nodiscard]] AlVal xa_air_opt_kb_st_blks_read_p(std::vector<AlVal> blocks, int64_t b, auto bname, auto vname);
[[nodiscard]] AlVal xa_air_opt_kb_st_insts_read_p(std::vector<AlVal> insts, int64_t i, auto vname);
[[nodiscard]] AlVal xa_air_opt_kb_st_has_var_p(auto args, auto vname);
[[nodiscard]] AlVal xa_air_opt_kb_selftest_core();
[[nodiscard]] AlVal xa_air_opt_ci64_selftest();
[[nodiscard]] AlVal xa_air_opt_us_find_lt(std::vector<AlVal> insts, int64_t i, auto cn, auto e64);
[[nodiscard]] AlVal xa_air_opt_us_has_abn_p(std::vector<AlVal> insts, int64_t i, int64_t n);
[[nodiscard]] AlVal xa_air_opt_us_params_facts_p(auto ps);
[[nodiscard]] AlVal xa_air_opt_us_ren_params(auto ps, auto pfx, auto vren);
[[nodiscard]] AlVal xa_air_opt_us_ren_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto pfx, auto vren);
[[nodiscard]] AlVal xa_air_opt_us_ren_dsts(auto ds, auto pfx, auto vren);
[[nodiscard]] AlVal xa_air_opt_us_clone_ops(auto ops, auto vren, auto bren, auto acc);
[[nodiscard]] AlVal xa_air_opt_kb_f64_st_mul_insts_p(std::vector<AlVal> insts, int64_t i, auto m, auto fname, auto bits);
[[nodiscard]] AlVal xa_air_opt_kb_f64_selftest();
[[nodiscard]] AlVal xa_air_opt_kb_f64_st_fns(auto fns, auto acc);
[[nodiscard]] AlVal xa_air_opt_kb_sp_refs1(auto xs, auto acc);
[[nodiscard]] AlVal xa_air_opt_kb_sp_inst_refs(auto insts, auto acc);
[[nodiscard]] AlVal xa_air_cs_build_ub_is(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto ub_m);
[[nodiscard]] AlVal xa_air_cs_be_ops(auto ops, int64_t u, auto blkidx, auto idom, auto acc);
[[nodiscard]] AlVal xa_air_cs_loop_bfs(auto wl, int64_t h, auto preds_m, auto seen);
[[nodiscard]] AlVal xa_air_cs_inc_depth(auto ks, auto dm);
[[nodiscard]] AlVal xa_air_cs_blk_aexit_p(std::vector<AlVal> iv, int64_t i, int64_t n);
[[nodiscard]] AlVal xa_air_cs_scan_blk(std::vector<AlVal> iv, int64_t i, int64_t b, int64_t db, std::vector<AlVal> blocks, auto valtbl, auto nomv, auto has_aexit, auto idom, auto rpo_pos, auto dm, auto frefs, auto ub_m, auto sunk_m, auto kept, auto bchg);

/// Modulus 2^64 of AIR-L integer arithmetic.
[[nodiscard]] AlVal xa_air_opt_kb_two64() {
  return al_big_int("18446744073709551616");
}

/// Bound 2^63 of the signed word range [-2^63, 2^63).
[[nodiscard]] AlVal xa_air_opt_kb_two63() {
  return al_big_int("9223372036854775808");
}

/// Exact 2^k for 0 <= k <= 64: a fixnum shift up to 2^59, doubling beyond it.
[[nodiscard]] AlVal xa_air_opt_kb_pow2(int64_t k) {
  if (k <= int64_t{59}) {
    return al_shl(int64_t{1}, k);
  } else {
    return (int64_t{576460752303423488LL} * xa_air_opt_pow2_val(al_fx_sub(k, int64_t{59}), int64_t{1}));
  }
}

/// Signed two's complement view of an exact integer reduced modulo 2^64.
[[nodiscard]] AlVal xa_air_opt_kb_wrap(auto n) {
  if (al_truthy(xa_air_l_fixnum_fits(n))) {
    return n;
  } else {
    const auto r = al_mod(n, xa_air_opt_kb_two64());
    if (r >= xa_air_opt_kb_two63()) {
      return (r - xa_air_opt_kb_two64());
    } else {
      return r;
    }
  }
}

/// Unsigned view [0, 2^64) of a signed word.
[[nodiscard]] AlVal xa_air_opt_kb_u64(auto w) {
  if (w < int64_t{0}) {
    return (w + xa_air_opt_kb_two64());
  } else {
    return w;
  }
}

/// True for an exact integer inside the signed word range.
[[nodiscard]] AlVal xa_air_opt_kb_word_p(auto n) {
  return ((n >= int64_t{-9223372036854775807LL-1}) && (n < xa_air_opt_kb_two63()));
}

/// Bitwise AND (and-p) or OR of two signed words, combining the 32-bit halves of their unsigned views.
[[nodiscard]] AlVal xa_air_opt_kb_bits_slow(auto a, auto b, auto and_p) {
  const auto h = int64_t{4294967296LL};
  const auto ua = xa_air_opt_kb_u64(a);
  const auto ub = xa_air_opt_kb_u64(b);
  const auto ah = al_div(ua, h);
  const auto al = al_mod(ua, h);
  const auto bh = al_div(ub, h);
  const auto bl = al_mod(ub, h);
  return xa_air_opt_kb_wrap(((al_if(al_truthy(and_p), [&]() { return (ah & bh); }, [&]() { return (ah | bh); }) * h) + al_if(al_truthy(and_p), [&]() { return (al & bl); }, [&]() { return (al | bl); })));
}

/// Bitwise AND of two signed words; two fixnums AND directly, their 64-bit forms being sign extensions.
[[nodiscard]] AlVal xa_air_opt_kb_and(auto a, auto b) {
  if (al_truthy(xa_air_l_fixnum_fits(a)) && al_truthy(xa_air_l_fixnum_fits(b))) {
    return (a & b);
  } else {
    return xa_air_opt_kb_bits_slow(a, b, true);
  }
}

/// Bitwise OR of two signed words.
[[nodiscard]] AlVal xa_air_opt_kb_or(auto a, auto b) {
  if (al_truthy(xa_air_l_fixnum_fits(a)) && al_truthy(xa_air_l_fixnum_fits(b))) {
    return (a | b);
  } else {
    return xa_air_opt_kb_bits_slow(a, b, nullptr);
  }
}

/// Bitwise NOT of a signed word.
[[nodiscard]] AlVal xa_air_opt_kb_not(auto w) {
  return (int64_t{-1} - w);
}

/// True when no bit set in word a is outside mask m.
[[nodiscard]] AlVal xa_air_opt_kb_sub_p(auto a, auto m) {
  return (xa_air_opt_kb_and(a, xa_air_opt_kb_not(m)) == int64_t{0});
}

/// Word shifted left by k in 0..63, modulo 2^64.
[[nodiscard]] AlVal xa_air_opt_kb_shl(auto w, int64_t k) {
  if (k == int64_t{0}) {
    return w;
  } else {
    return xa_air_opt_kb_wrap((w * xa_air_opt_kb_pow2(k)));
  }
}

/// Arithmetic right shift by k in 0..63: fixnum shift fast path avoids BigInt division on 61-bit words.
[[nodiscard]] AlVal xa_air_opt_kb_sar(auto w, int64_t k) {
  if (k == int64_t{0}) {
    return w;
  } else if (al_truthy(xa_air_l_fixnum_fits(w))) {
    return al_shr(w, ((k > int64_t{60}) ? int64_t{60} : k));
  } else {
    return al_div(w, xa_air_opt_kb_pow2(k));
  }
}

/// Logical right shift by k in 0..63 of the unsigned view, avoiding BigInt divmod whenever the result fits a fixnum.
[[nodiscard]] AlVal xa_air_opt_kb_shr(auto w, int64_t k) {
  if (k == int64_t{0}) {
    return w;
  } else if (al_truthy(xa_air_l_fixnum_fits(w)) && (w >= int64_t{0})) {
    if (k >= int64_t{60}) {
      return int64_t{0};
    } else {
      return al_shr(w, k);
    }
  } else if (al_truthy(xa_air_l_fixnum_fits(w)) && (k >= int64_t{5})) {
    return al_fx_add(al_shl(int64_t{1}, al_fx_sub(int64_t{64}, k)), al_shr(w, k));
  } else {
    return al_div(xa_air_opt_kb_u64(w), xa_air_opt_kb_pow2(k));
  }
}

/// Smallest all-ones mask 2^j - 1 that is at least the non-negative integer n.
[[nodiscard]] AlVal xa_air_opt_kb_cover(auto n) {
  return xa_air_opt_kb_cover_loop(n, int64_t{0});
}

/// Doubling loop of xa-air-opt-kb-cover.
[[nodiscard]] AlVal xa_air_opt_kb_cover_loop(auto n, auto acc) {
  if (n <= acc) {
    return acc;
  } else {
    return xa_air_opt_kb_cover_loop(n, ((acc * int64_t{2}) + int64_t{1}));
  }
}

/// Fixnum trailing-zero counter avoiding BigInt mod/div on 61-bit words.
// local
[[nodiscard]] int64_t xa_air_opt_kb_tz_fx(int64_t w, int64_t k) {
  if (!((w & int64_t{1}) == int64_t{0})) {
    return k;
  } else {
    return xa_air_opt_kb_tz_fx(al_shr(w, int64_t{1}), al_fx_add(k, int64_t{1}));
  }
}

/// Number of trailing zero bits of a signed word (64 for zero).
[[nodiscard]] AlVal xa_air_opt_kb_tz(auto w) {
  if (w == int64_t{0}) {
    return int64_t{64};
  } else if (al_truthy(xa_air_l_fixnum_fits(w))) {
    return xa_air_opt_kb_tz_fx(al_narrow<int64_t>(w), int64_t{0});
  } else {
    return xa_air_opt_kb_tz_loop(w, int64_t{0});
  }
}

/// Halving loop of xa-air-opt-kb-tz (floor division keeps negative words exact).
[[nodiscard]] AlVal xa_air_opt_kb_tz_loop(auto w, int64_t k) {
  if (al_mod(w, int64_t{2}) == int64_t{1}) {
    return k;
  } else {
    return xa_air_opt_kb_tz_loop(al_div(w, int64_t{2}), al_fx_add(k, int64_t{1}));
  }
}

/// Mask of the bit positions at and above k: the possible ones of a word with k known trailing zeros.
[[nodiscard]] AlVal xa_air_opt_kb_high_mask(int64_t k) {
  if (k >= int64_t{64}) {
    return int64_t{0};
  } else {
    return (int64_t{0} - xa_air_opt_kb_pow2(k));
  }
}

/// Shift count k mod 64 of a word immediate, as AIR defines every shift count.
[[nodiscard]] int64_t xa_air_opt_kb_shcount(auto c) {
  return al_mod(c, int64_t{64});
}

/// True when a word fits a sign-extended 32-bit immediate (one x86-64 `and r, imm32`).
[[nodiscard]] AlVal xa_air_opt_kb_imm32_p(auto w) {
  return ((w >= int64_t{-2147483648}) && (w <= int64_t{2147483647}));
}

/// Source of an abstract value: an `i64` SSA name, the symbol `k`, or nil (also for the unknown value nil).
[[nodiscard]] AlVal xa_air_opt_kb_src(auto av) {
  if (al_is_pair(av)) {
    return al_head(av);
  } else {
    return nullptr;
  }
}

/// Source shift of an abstract value.
[[nodiscard]] AlVal xa_air_opt_kb_s(auto av) {
  if (al_is_pair(av)) {
    return al_nth(int64_t{1}, av);
  } else {
    return int64_t{0};
  }
}

/// Possible-ones mask of an abstract value (every bit for the unknown value).
[[nodiscard]] AlVal xa_air_opt_kb_m(auto av) {
  if (al_is_pair(av)) {
    return al_nth(int64_t{2}, av);
  } else {
    return int64_t{-1};
  }
}

/// Signed lower bound of an abstract value, or nil when unbounded.
[[nodiscard]] AlVal xa_air_opt_kb_lo(auto av) {
  if (al_is_pair(av)) {
    return al_nth(int64_t{3}, av);
  } else {
    return nullptr;
  }
}

/// Signed upper bound of an abstract value, or nil when unbounded.
[[nodiscard]] AlVal xa_air_opt_kb_hi(auto av) {
  if (al_is_pair(av)) {
    return al_head(al_tail(al_tail(al_tail(al_tail(av)))));
  } else {
    return nullptr;
  }
}

/// The word of a constant abstract value, else nil.
[[nodiscard]] AlVal xa_air_opt_kb_const(auto av) {
  if (al_is_pair(av) && al_eq(al_head(av), al_sym("k"))) {
    return al_nth(int64_t{2}, av);
  } else {
    return nullptr;
  }
}

/// Constant abstract value of word c.
[[nodiscard]] AlVal xa_air_opt_kb_k(auto c) {
  return al_list(al_sym("k"), int64_t{0}, c, c, c);
}

/// Normalized abstract value: a non-negative mask bounds the range to [0, m], a bounded non-negative range narrows
/// the mask, low-zero mask bits align non-negative bounds to multiples of `2^k`, a one-point range or zero mask becomes
/// a constant, a trivial value becomes nil (unknown), and an empty range gives up to nil.
[[nodiscard]] AlVal xa_air_opt_kb_mk(auto src, int64_t s, auto m, auto lo, auto hi) {
  if (al_eq(src, al_sym("k"))) {
    return xa_air_opt_kb_k(m);
  } else if (m == int64_t{0}) {
    return xa_air_opt_kb_k(int64_t{0});
  } else {
    const auto pos = (m >= int64_t{0});
    const auto step = al_if((al_mod(m, int64_t{2}) == int64_t{0}), [&]() { return xa_air_opt_kb_low_step(m, int64_t{1}); }, [&]() { return int64_t{1}; });
    const auto lo0 = al_if((al_truthy(pos) && (al_is_null(lo) || (lo < int64_t{0}))), [&]() { return int64_t{0}; }, [&]() { return lo; });
    const auto hi0 = al_if((al_truthy(pos) && (al_is_null(hi) || (hi > m))), [&]() { return m; }, [&]() { return hi; });
    const auto lo1 = al_if((step > int64_t{1}), [&]() { return xa_air_opt_kb_align_lo(lo0, step); }, [&]() { return lo0; });
    const auto hi1 = al_if((step > int64_t{1}), [&]() { return xa_air_opt_kb_align_hi(hi0, step); }, [&]() { return hi0; });
    const auto both = ((!al_is_null(lo1)) && (!al_is_null(hi1)));
    if ((!al_is_null(lo1)) && (lo1 > int64_t{9223372036854775807LL})) {
      return nullptr;
    } else if (al_truthy(both) && (lo1 > hi1)) {
      return nullptr;
    } else if (al_truthy(both) && (lo1 == hi1)) {
      return xa_air_opt_kb_k(lo1);
    } else if (al_truthy(both) && (lo1 >= int64_t{0})) {
      return al_list(src, s, xa_air_opt_kb_and(m, xa_air_opt_kb_cover(hi1)), lo1, hi1);
    } else if (al_is_null(src) && (m == int64_t{-1}) && al_is_null(lo1) && al_is_null(hi1)) {
      return nullptr;
    } else {
      return al_list(src, s, m, lo1, hi1);
    }
  }
}

/// Bitfield view of the `i64` SSA value x whose abstract value is av: x itself stands in for a missing source.
[[nodiscard]] AlVal xa_air_opt_kb_bf(auto x, auto av) {
  if (al_is_null(xa_air_opt_kb_src(av))) {
    return al_list(x, int64_t{0}, xa_air_opt_kb_m(av), xa_air_opt_kb_lo(av), xa_air_opt_kb_hi(av));
  } else {
    return av;
  }
}

/// Smaller of two optional lower bounds (an unbounded one absorbs).
[[nodiscard]] AlVal xa_air_opt_kb_lo2(auto a, auto b) {
  if (al_is_null(a) || al_is_null(b)) {
    return nullptr;
  } else if (a < b) {
    return a;
  } else {
    return b;
  }
}

/// Larger of two optional upper bounds (an unbounded one absorbs).
[[nodiscard]] AlVal xa_air_opt_kb_hi2(auto a, auto b) {
  if (al_is_null(a) || al_is_null(b)) {
    return nullptr;
  } else if (a > b) {
    return a;
  } else {
    return b;
  }
}

/// Least upper bound of two abstract values at a join. A bitfield is an exact equation, so its SSA source, shift and
/// mask survive only when both sides agree on all three; otherwise the value becomes its own source and the possible
/// ones unite.
[[nodiscard]] AlVal xa_air_opt_kb_join(auto a, auto b) {
  if (al_is_null(a) || al_is_null(b)) {
    return nullptr;
  } else {
    const auto sa = al_head(a);
    const auto same = (al_is_str(sa) &&
      al_equal(sa, al_head(b)) &&
      (al_nth(int64_t{1}, a) == al_nth(int64_t{1}, b)) &&
      (al_nth(int64_t{2}, a) == al_nth(int64_t{2}, b)));
    return xa_air_opt_kb_mk(
      al_if(al_truthy(same), [&]() { return sa; }, [&]() { return nullptr; }),
      al_if(al_truthy(same), [&]() { return al_nth(int64_t{1}, a); }, [&]() { return int64_t{0}; }),
      xa_air_opt_kb_or(al_nth(int64_t{2}, a), al_nth(int64_t{2}, b)),
      xa_air_opt_kb_lo2(al_nth(int64_t{3}, a), al_nth(int64_t{3}, b)),
      xa_air_opt_kb_hi2(xa_air_opt_kb_hi(a), xa_air_opt_kb_hi(b))
    );
  }
}

/// Abstract value of an operand: `imm-i` and `imm-nil` immediates are constant words, SSA vars read av-m.
[[nodiscard]] AlVal xa_air_opt_kb_opnd(auto op, auto av_m) {
  const auto tag = xa_air_v_op_tag(op);
  if (al_eq(tag, al_sym("var"))) {
    return al_get(av_m, xa_air_v_op_arg1(op));
  } else if (al_eq(tag, al_sym("imm-i"))) {
    const auto c = xa_air_v_op_arg1(op);
    if (al_is_int(c) && (!al_is_f64(c))) {
      return xa_air_opt_kb_k(xa_air_opt_kb_wrap(c));
    } else {
      return nullptr;
    }
  } else if (al_eq(tag, al_sym("imm-nil"))) {
    return xa_air_opt_kb_k(int64_t{7});
  } else {
    return nullptr;
  }
}

/// Bitfield view of an `i64` operand (an SSA var with no source is its own source), or nil for other operands.
[[nodiscard]] AlVal xa_air_opt_kb_opnd_bf(auto op, auto av_m) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
    return xa_air_opt_kb_bf(xa_air_v_op_arg1(op), al_get(av_m, xa_air_v_op_arg1(op)));
  } else {
    return xa_air_opt_kb_opnd(op, av_m);
  }
}

/// Abstract value of the raw bits of an operand: its tracked value, else tag bits zero for a `fix` fact.
[[nodiscard]] AlVal xa_air_opt_kb_word(auto op, auto av_m, auto valtbl) {
  if (!(al_eq(xa_air_v_op_tag(op), al_sym("var")))) {
    return xa_air_opt_kb_opnd(op, av_m);
  } else {
    const auto av = al_get(av_m, xa_air_v_op_arg1(op));
    if (!al_is_null(av)) {
      return av;
    } else if (al_truthy(xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(op), valtbl), "fix"))) {
      return al_list(nullptr, int64_t{0}, int64_t{-8}, nullptr, nullptr);
    } else {
      return nullptr;
    }
  }
}

/// `f & c` for a bitfield f and word c: exact on the mask. A non-negative c bounds the result to [0, c] (and to f's
/// bound when f is non-negative); a negative c only clears non-sign bits, so the result is in [f - ~c, f].
[[nodiscard]] AlVal xa_air_opt_kb_and_c(auto f, auto c) {
  if (al_eq(al_head(f), al_sym("k"))) {
    return xa_air_opt_kb_k(xa_air_opt_kb_and(al_nth(int64_t{2}, f), c));
  } else if (al_equal(xa_air_opt_kb_and(al_nth(int64_t{2}, f), c), al_nth(int64_t{2}, f))) {
    return f;
  } else {
    const auto lo = al_nth(int64_t{3}, f);
    const auto hi = xa_air_opt_kb_hi(f);
    return xa_air_opt_kb_mk(
      al_head(f),
      al_nth(int64_t{1}, f),
      xa_air_opt_kb_and(al_nth(int64_t{2}, f), c),
      [&]() -> AlVal {
        if (c >= int64_t{0}) {
          return int64_t{0};
        } else if (al_is_null(lo)) {
          return nullptr;
        } else {
          return (lo - xa_air_opt_kb_and(al_nth(int64_t{2}, f), xa_air_opt_kb_not(c)));
        }
      }(),
      [&]() -> AlVal {
        if (c < int64_t{0}) {
          return hi;
        } else if ((!al_is_null(lo)) && (lo >= int64_t{0}) && (!al_is_null(hi)) && (hi < c)) {
          return hi;
        } else {
          return c;
        }
      }()
    );
  }
}

/// `a & b` of two non-constant words: masks intersect and a non-negative operand bounds the result by its bound.
[[nodiscard]] AlVal xa_air_opt_kb_and_vv(auto a, auto b) {
  const auto la = al_nth(int64_t{3}, a);
  const auto lb = al_nth(int64_t{3}, b);
  const auto ha = al_if(((!al_is_null(la)) && (la >= int64_t{0})), [&]() { return xa_air_opt_kb_hi(a); }, [&]() { return nullptr; });
  const auto hb = al_if(((!al_is_null(lb)) && (lb >= int64_t{0})), [&]() { return xa_air_opt_kb_hi(b); }, [&]() { return nullptr; });
  return xa_air_opt_kb_mk(
    nullptr,
    int64_t{0},
    xa_air_opt_kb_and(al_nth(int64_t{2}, a), al_nth(int64_t{2}, b)),
    nullptr,
    [&]() -> AlVal {
      if (al_is_null(ha)) {
        return hb;
      } else if (al_is_null(hb)) {
        return ha;
      } else if (ha < hb) {
        return ha;
      } else {
        return hb;
      }
    }()
  );
}

/// `f << k` for k in 0..63, modulo 2^64: the source shift drops by k and the mask moves up; the range scales only
/// when neither scaled bound leaves the word range.
[[nodiscard]] AlVal xa_air_opt_kb_shl_c(auto f, int64_t k) {
  if (k == int64_t{0}) {
    return f;
  } else if (al_eq(al_head(f), al_sym("k"))) {
    return xa_air_opt_kb_k(xa_air_opt_kb_shl(al_nth(int64_t{2}, f), k));
  } else if (al_fx_sub(al_nth(int64_t{1}, f), k) < int64_t{-63}) {
    return xa_air_opt_kb_k(int64_t{0});
  } else {
    const auto p = xa_air_opt_kb_pow2(k);
    const auto lo = al_nth(int64_t{3}, f);
    const auto hi = xa_air_opt_kb_hi(f);
    const auto ok = al_and(
      (!al_is_null(lo)),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(hi)),
          [&]() -> AlVal {
            return al_and(
              xa_air_opt_kb_word_p((lo * p)),
              [&]() -> AlVal {
                return xa_air_opt_kb_word_p((hi * p));
              }
            );
          }
        );
      }
    );
    return xa_air_opt_kb_mk(
      al_head(f),
      al_fx_sub(al_nth(int64_t{1}, f), k),
      xa_air_opt_kb_shl(al_nth(int64_t{2}, f), k),
      al_if(al_truthy(ok), [&]() { return (lo * p); }, [&]() { return nullptr; }),
      al_if(al_truthy(ok), [&]() { return (hi * p); }, [&]() { return nullptr; })
    );
  }
}

/// `f >>a k` for k in 0..63: exact while bit 63 of f is known, that is when the mask leaves it clear or the source is
/// read at a non-negative shift (bit 63 is then the source's own sign); otherwise V becomes its own source with the
/// arithmetically shifted mask. Bounds shift as floor divisions.
[[nodiscard]] AlVal xa_air_opt_kb_sar_c(auto f, int64_t k) {
  if (k == int64_t{0}) {
    return f;
  } else if (al_eq(al_head(f), al_sym("k"))) {
    return xa_air_opt_kb_k(xa_air_opt_kb_sar(al_nth(int64_t{2}, f), k));
  } else {
    const auto m = al_nth(int64_t{2}, f);
    const auto lo = al_nth(int64_t{3}, f);
    const auto hi = xa_air_opt_kb_hi(f);
    const auto exact = ((m >= int64_t{0}) || (al_nth(int64_t{1}, f) >= int64_t{0}));
    const auto s = al_fx_add(al_nth(int64_t{1}, f), k);
    return xa_air_opt_kb_mk(
      al_if(al_truthy(exact), [&]() { return al_head(f); }, [&]() { return nullptr; }),
      [&]() -> AlVal {
        if (al_truthy(exact)) {
          if (s > int64_t{63}) {
            return int64_t{63};
          } else {
            return s;
          }
        } else {
          return int64_t{0};
        }
      }(),
      xa_air_opt_kb_sar(m, k),
      xa_air_opt_kb_sar(
        al_if(al_is_null(lo), [&]() { return int64_t{-9223372036854775807LL-1}; }, [&]() { return lo; }),
        k
      ),
      xa_air_opt_kb_sar(
        al_if(al_is_null(hi), [&]() { return int64_t{9223372036854775807LL}; }, [&]() { return hi; }),
        k
      )
    );
  }
}

/// `f >>l k` for k in 0..63: always exact, the shifted mask having its top k bits clear; a non-negative f keeps its
/// shifted bounds.
[[nodiscard]] AlVal xa_air_opt_kb_shr_c(auto f, int64_t k) {
  if (k == int64_t{0}) {
    return f;
  } else if (al_eq(al_head(f), al_sym("k"))) {
    return xa_air_opt_kb_k(xa_air_opt_kb_shr(al_nth(int64_t{2}, f), k));
  } else {
    const auto lo = al_nth(int64_t{3}, f);
    const auto hi = xa_air_opt_kb_hi(f);
    const auto nonneg = ((!al_is_null(lo)) && (lo >= int64_t{0}));
    const auto s = al_fx_add(al_nth(int64_t{1}, f), k);
    return xa_air_opt_kb_mk(
      al_head(f),
      al_if((s > int64_t{63}), [&]() { return int64_t{63}; }, [&]() { return s; }),
      xa_air_opt_kb_shr(al_nth(int64_t{2}, f), k),
      al_if(al_truthy(nonneg), [&]() { return xa_air_opt_kb_shr(lo, k); }, [&]() { return int64_t{0}; }),
      al_if((al_truthy(nonneg) && (!al_is_null(hi))), [&]() { return xa_air_opt_kb_shr(hi, k); }, [&]() { return nullptr; })
    );
  }
}

/// Shift of f by an unknown count: a right shift keeps a non-negative word within [0, f's bound]; else unknown.
[[nodiscard]] AlVal xa_air_opt_kb_shift_var(auto opstr, auto f) {
  if ((!(al_equal(opstr, "l.shl"))) &&
    (!(al_is_null(al_nth(int64_t{3}, f)))) &&
    (al_nth(int64_t{3}, f) >= int64_t{0})) {
    return xa_air_opt_kb_mk(nullptr, int64_t{0}, int64_t{-1}, int64_t{0}, xa_air_opt_kb_hi(f));
  } else {
    return nullptr;
  }
}

/// Interval of a + b (sub-p: a - b) when every bound is finite and neither end leaves the word range, as
/// `(lo . hi)`; nil when the operation may wrap.
[[nodiscard]] AlVal xa_air_opt_kb_rng_addsub(auto a, auto b, auto sub_p) {
  const auto la = al_nth(int64_t{3}, a);
  const auto ha = xa_air_opt_kb_hi(a);
  const auto lb = al_nth(int64_t{3}, b);
  const auto hb = xa_air_opt_kb_hi(b);
  if (al_is_null(la) || al_is_null(ha) || al_is_null(lb) || al_is_null(hb)) {
    return nullptr;
  } else {
    const auto lo = al_if(al_truthy(sub_p), [&]() { return (la - hb); }, [&]() { return (la + lb); });
    const auto hi = al_if(al_truthy(sub_p), [&]() { return (ha - lb); }, [&]() { return (ha + hb); });
    if (al_truthy(xa_air_opt_kb_word_p(lo)) && al_truthy(xa_air_opt_kb_word_p(hi))) {
      return al_cons(lo, hi);
    } else {
      return nullptr;
    }
  }
}

/// Interval of a * b from its four corner products when all are words (so no product in the box wraps), else nil.
[[nodiscard]] AlVal xa_air_opt_kb_rng_mul(auto a, auto b) {
  const auto la = al_nth(int64_t{3}, a);
  const auto ha = xa_air_opt_kb_hi(a);
  const auto lb = al_nth(int64_t{3}, b);
  const auto hb = xa_air_opt_kb_hi(b);
  if (al_is_null(la) || al_is_null(ha) || al_is_null(lb) || al_is_null(hb)) {
    return nullptr;
  } else {
    const auto p1 = (la * lb);
    const auto p2 = (la * hb);
    const auto p3 = (ha * lb);
    const auto p4 = (ha * hb);
    const auto lo = xa_air_opt_kb_lo2(xa_air_opt_kb_lo2(p1, p2), xa_air_opt_kb_lo2(p3, p4));
    const auto hi = xa_air_opt_kb_hi2(xa_air_opt_kb_hi2(p1, p2), xa_air_opt_kb_hi2(p3, p4));
    if (al_truthy(xa_air_opt_kb_word_p(lo)) && al_truthy(xa_air_opt_kb_word_p(hi))) {
      return al_cons(lo, hi);
    } else {
      return nullptr;
    }
  }
}

/// `a op b` for l.add / l.sub / l.mul: constants fold modulo 2^64; otherwise V is its own source with the known
/// trailing zero bits (the fewer of the two for add/sub, their sum for mul) and the exact interval when no wrap
/// is possible.
[[nodiscard]] AlVal xa_air_opt_kb_arith(auto opstr, auto a, auto b) {
  const auto ca = xa_air_opt_kb_const(a);
  const auto cb = xa_air_opt_kb_const(b);
  const auto mul_p = al_equal(opstr, "l.mul");
  const auto sub_p = al_equal(opstr, "l.sub");
  if ((!al_is_null(ca)) && (!al_is_null(cb))) {
    return xa_air_opt_kb_k(
      xa_air_opt_kb_wrap(
        [&]() -> AlVal {
          if (al_truthy(mul_p)) {
            return (ca * cb);
          } else if (al_truthy(sub_p)) {
            return (ca - cb);
          } else {
            return (ca + cb);
          }
        }()
      )
    );
  } else {
    const auto ta = xa_air_opt_kb_tz(al_nth(int64_t{2}, a));
    const auto tb = xa_air_opt_kb_tz(al_nth(int64_t{2}, b));
    const auto tz = [&]() -> AlVal {
      if (al_truthy(mul_p)) {
        return al_fx_add(ta, tb);
      } else if (ta < tb) {
        return ta;
      } else {
        return tb;
      }
    }();
    const auto r = al_if(al_truthy(mul_p), [&]() { return xa_air_opt_kb_rng_mul(a, b); }, [&]() { return xa_air_opt_kb_rng_addsub(a, b, sub_p); });
    return xa_air_opt_kb_mk(
      nullptr,
      int64_t{0},
      xa_air_opt_kb_high_mask(tz),
      al_if(al_is_null(r), [&]() { return nullptr; }, [&]() { return al_head(r); }),
      al_if(al_is_null(r), [&]() { return nullptr; }, [&]() { return al_tail(r); })
    );
  }
}

/// `a | b` (or-p) or `a ^ b`: constants fold; otherwise the masks unite, and an OR of two non-negative words is at
/// least the larger lower bound.
[[nodiscard]] AlVal xa_air_opt_kb_orxor(auto or_p, auto a, auto b) {
  const auto ca = xa_air_opt_kb_const(a);
  const auto cb = xa_air_opt_kb_const(b);
  const auto la = al_nth(int64_t{3}, a);
  const auto lb = al_nth(int64_t{3}, b);
  if ((!al_is_null(ca)) && (!al_is_null(cb))) {
    return xa_air_opt_kb_k(al_if(al_truthy(or_p), [&]() { return xa_air_opt_kb_or(ca, cb); }, [&]() { return xa_air_opt_kb_wrap((xa_air_opt_kb_or(ca, cb) - xa_air_opt_kb_and(ca, cb))); }));
  } else {
    return xa_air_opt_kb_mk(
      nullptr,
      int64_t{0},
      xa_air_opt_kb_or(al_nth(int64_t{2}, a), al_nth(int64_t{2}, b)),
      [&]() -> AlVal {
        if (al_truthy(or_p) &&
          (!al_is_null(la)) &&
          (!al_is_null(lb)) &&
          (la >= int64_t{0}) &&
          (lb >= int64_t{0})) {
          if (la > lb) {
            return la;
          } else {
            return lb;
          }
        } else {
          return nullptr;
        }
      }(),
      nullptr
    );
  }
}

/// Abstract result of a two-operand integer op over operands o0 and o1 (nil when not modelled).
[[nodiscard]] AlVal xa_air_opt_kb_binop(auto opstr, auto o0, auto o1, auto av_m) {
  const auto a = xa_air_opt_kb_opnd_bf(o0, av_m);
  const auto b = xa_air_opt_kb_opnd_bf(o1, av_m);
  const auto ca = xa_air_opt_kb_const(a);
  const auto cb = xa_air_opt_kb_const(b);
  if (al_is_null(a) || al_is_null(b)) {
    return nullptr;
  } else if (al_equal(opstr, "l.and")) {
    if (!al_is_null(cb)) {
      return xa_air_opt_kb_and_c(a, cb);
    } else if (!al_is_null(ca)) {
      return xa_air_opt_kb_and_c(b, ca);
    } else {
      return xa_air_opt_kb_and_vv(a, b);
    }
  } else if (al_equal(opstr, "l.shl")) {
    if (al_is_null(cb)) {
      return nullptr;
    } else {
      return xa_air_opt_kb_shl_c(a, xa_air_opt_kb_shcount(cb));
    }
  } else if (al_equal(opstr, "l.sar")) {
    if (al_is_null(cb)) {
      return xa_air_opt_kb_shift_var(opstr, a);
    } else {
      return xa_air_opt_kb_sar_c(a, xa_air_opt_kb_shcount(cb));
    }
  } else if (al_equal(opstr, "l.shr")) {
    if (al_is_null(cb)) {
      return xa_air_opt_kb_shift_var(opstr, a);
    } else {
      return xa_air_opt_kb_shr_c(a, xa_air_opt_kb_shcount(cb));
    }
  } else if (al_equal(opstr, "l.or")) {
    return xa_air_opt_kb_orxor(true, a, b);
  } else if (al_equal(opstr, "l.xor")) {
    return xa_air_opt_kb_orxor(nullptr, a, b);
  } else if (al_equal(opstr, "l.add") || al_equal(opstr, "l.sub") || al_equal(opstr, "l.mul")) {
    return xa_air_opt_kb_arith(opstr, a, b);
  } else {
    return nullptr;
  }
}

/// Width in bits of a narrow integer type (b1 i8 i16 i32), else 0.
[[nodiscard]] int64_t xa_air_opt_kb_width(auto ty) {
  const auto s = al_if(al_is_null(ty), [&]() { return ""; }, [&]() { return al_str(ty); });
  if (al_equal(s, "b1")) {
    return int64_t{1};
  } else if (al_equal(s, "i8")) {
    return int64_t{8};
  } else if (al_equal(s, "i16")) {
    return int64_t{16};
  } else if (al_equal(s, "i32")) {
    return int64_t{32};
  } else {
    return int64_t{0};
  }
}

/// `(l.zext (type i64) x)` is in [0, 2^w - 1] and `(l.sext (type i64) x)` in [-2^(w-1), 2^(w-1) - 1] for the
/// width w of x's type.
[[nodiscard]] AlVal xa_air_opt_kb_ext(auto zext_p, auto args, auto valtbl) {
  const auto w = xa_air_opt_kb_width(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl));
  if (w == int64_t{0}) {
    return nullptr;
  } else if (al_truthy(zext_p)) {
    return xa_air_opt_kb_mk(
      nullptr,
      int64_t{0},
      (xa_air_opt_kb_pow2(w) - int64_t{1}),
      int64_t{0},
      (xa_air_opt_kb_pow2(w) - int64_t{1})
    );
  } else {
    return xa_air_opt_kb_mk(
      nullptr,
      int64_t{0},
      int64_t{-1},
      (int64_t{0} - xa_air_opt_kb_pow2(al_fx_sub(w, int64_t{1}))),
      (xa_air_opt_kb_pow2(al_fx_sub(w, int64_t{1})) - int64_t{1})
    );
  }
}

/// `(l.load (type i64) s (i 6))` reads the length word of string s: a constant for an `h.const` string whose byte
/// length slen-m records. `(l.load (type i64) v (i 3))` on a proven packed vector is non-negative (`[0, 2^50]`).
[[nodiscard]] AlVal xa_air_opt_kb_load(auto args, auto slen_m, auto valtbl) {
  const auto ty = al_head(args);
  const auto base = al_nth(int64_t{1}, args);
  const auto off = al_nth(int64_t{2}, args);
  if (al_eq(xa_air_v_op_tag(ty), al_sym("imm-type")) &&
    al_equal(al_str(xa_air_v_op_arg1(ty)), "i64") &&
    al_eq(xa_air_v_op_tag(base), al_sym("var")) &&
    al_equal(off, sexp(al_sym("imm-i"), int64_t{6}))) {
    const auto n = al_get(slen_m, xa_air_v_op_arg1(base));
    if (al_is_null(n)) {
      return nullptr;
    } else {
      return xa_air_opt_kb_k(n);
    }
  } else if (al_eq(xa_air_v_op_tag(ty), al_sym("imm-type")) &&
    al_equal(al_str(xa_air_v_op_arg1(ty)), "i64") &&
    al_eq(xa_air_v_op_tag(base), al_sym("var")) &&
    al_equal(off, sexp(al_sym("imm-i"), int64_t{3})) &&
    al_truthy(xa_air_opt_licm_pvec_kind_p(xa_air_v_val_facts(xa_air_v_op_arg1(base), valtbl)))) {
    return xa_air_opt_kb_mk(
      nullptr,
      int64_t{0},
      int64_t{2251799813685247LL},
      int64_t{0},
      int64_t{1125899906842624LL}
    );
  } else {
    return nullptr;
  }
}

/// Abstract value of a `val` constant's word: a fixnum n is n << 3 and nil is 7.
[[nodiscard]] AlVal xa_air_opt_kb_hconst(auto args) {
  const auto a0 = al_head(args);
  if (al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
    al_is_int(xa_air_v_op_arg1(a0)) &&
    (!al_is_f64(xa_air_v_op_arg1(a0))) &&
    al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(a0)))) {
    return xa_air_opt_kb_k(xa_air_opt_kb_wrap((int64_t{8} * xa_air_v_op_arg1(a0))));
  } else if (al_eq(xa_air_v_op_tag(a0), al_sym("imm-nil"))) {
    return xa_air_opt_kb_k(int64_t{7});
  } else {
    return nullptr;
  }
}

/// Abstract value of the single destination of instruction op/args (nil when unknown): integer ops, the free
/// re-tags `l.val.bits` (same bits) and `l.fix.word` (bits AND -8), `h.refine`, `l.select` and constants.
[[nodiscard]] AlVal xa_air_opt_kb_xfer(auto opstr, auto args, auto av_m, auto fold_m, auto slen_m, auto valtbl) {
  if (al_is_pair(args) && al_is_pair(al_tail(args)) && al_truthy(xa_air_opt_l_bin_op_p(opstr))) {
    return xa_air_opt_kb_binop(opstr, al_head(args), al_nth(int64_t{1}, args), av_m);
  } else if (al_equal(opstr, "l.val.bits")) {
    return xa_air_opt_kb_word(al_head(args), av_m, valtbl);
  } else if (al_equal(opstr, "l.fix.word")) {
    const auto f = xa_air_opt_kb_opnd_bf(al_head(args), av_m);
    if (al_is_null(f)) {
      return nullptr;
    } else {
      return xa_air_opt_kb_and_c(f, int64_t{-8});
    }
  } else if (al_equal(opstr, "h.refine")) {
    return xa_air_opt_kb_word(al_head(args), av_m, valtbl);
  } else if (al_equal(opstr, "h.const")) {
    return xa_air_opt_kb_hconst(args);
  } else if (al_equal(opstr, "l.zext")) {
    return xa_air_opt_kb_ext(true, args, valtbl);
  } else if (al_equal(opstr, "l.sext")) {
    return xa_air_opt_kb_ext(nullptr, args, valtbl);
  } else if (al_equal(opstr, "l.load")) {
    return xa_air_opt_kb_load(args, slen_m, valtbl);
  } else if (al_equal(opstr, "call.rt") && al_is_pair(args)) {
    const auto rtn = xa_air_v_callee_name(args);
    if (al_equal(rtn, "rt_b_i32_vec_ref")) {
      return xa_air_opt_kb_mk(
        nullptr,
        int64_t{0},
        int64_t{-8},
        int64_t{-17179869184LL},
        int64_t{17179869176LL}
      );
    } else if (al_equal(rtn, "rt_b_u8_vec_ref")) {
      return xa_air_opt_kb_mk(nullptr, int64_t{0}, int64_t{2040}, int64_t{0}, int64_t{2040});
    } else {
      return nullptr;
    }
  } else if (al_equal(opstr, "l.select") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_pair(al_tail(al_tail(args)))) {
    const auto cv = al_if(al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")), [&]() { return al_get(fold_m, xa_air_v_op_arg1(al_head(args))); }, [&]() { return nullptr; });
    if (al_eq(cv, al_sym("true"))) {
      return xa_air_opt_kb_word(al_nth(int64_t{1}, args), av_m, valtbl);
    } else if (al_eq(cv, al_sym("false"))) {
      return xa_air_opt_kb_word(al_nth(int64_t{2}, args), av_m, valtbl);
    } else {
      return xa_air_opt_kb_join(
        xa_air_opt_kb_word(al_nth(int64_t{1}, args), av_m, valtbl),
        xa_air_opt_kb_word(al_nth(int64_t{2}, args), av_m, valtbl)
      );
    }
  } else {
    return nullptr;
  }
}

/// Signed `a < b` (or-eq: `a <= b`) decided by the bounds: 'true, 'false or nil.
[[nodiscard]] AlVal xa_air_opt_kb_cmp_lt(auto a, auto b, auto or_eq_) {
  const auto la = xa_air_opt_kb_lo(a);
  const auto ha = xa_air_opt_kb_hi(a);
  const auto lb = xa_air_opt_kb_lo(b);
  const auto hb = xa_air_opt_kb_hi(b);
  if ((!al_is_null(ha)) &&
    (!al_is_null(lb)) &&
    al_truthy((al_truthy(or_eq_) ? (ha <= lb) : (ha < lb)))) {
    return al_sym("true");
  } else if ((!al_is_null(la)) &&
    (!al_is_null(hb)) &&
    al_truthy((al_truthy(or_eq_) ? (la > hb) : (la >= hb)))) {
    return al_sym("false");
  } else {
    return nullptr;
  }
}

/// Unsigned `a <u b` (or-eq: `<=u`): the signed test when both words are non-negative, and by sign when exactly one
/// is known negative, a negative word being at least 2^63 unsigned.
[[nodiscard]] AlVal xa_air_opt_kb_cmp_ult(auto a, auto b, auto or_eq_) {
  const auto la = xa_air_opt_kb_lo(a);
  const auto ha = xa_air_opt_kb_hi(a);
  const auto lb = xa_air_opt_kb_lo(b);
  const auto hb = xa_air_opt_kb_hi(b);
  if ((!al_is_null(la)) && (la >= int64_t{0}) && (!al_is_null(lb)) && (lb >= int64_t{0})) {
    return xa_air_opt_kb_cmp_lt(a, b, or_eq_);
  } else if ((!al_is_null(ha)) && (ha < int64_t{0}) && (!al_is_null(lb)) && (lb >= int64_t{0})) {
    return al_sym("false");
  } else if ((!al_is_null(la)) && (la >= int64_t{0}) && (!al_is_null(hb)) && (hb < int64_t{0})) {
    return al_sym("true");
  } else {
    return nullptr;
  }
}

/// `a == b`: false for disjoint ranges or a constant with a bit the other side never sets, true for equal constants.
[[nodiscard]] AlVal xa_air_opt_kb_cmp_eq(auto a, auto b) {
  const auto ca = xa_air_opt_kb_const(a);
  const auto cb = xa_air_opt_kb_const(b);
  const auto la = xa_air_opt_kb_lo(a);
  const auto ha = xa_air_opt_kb_hi(a);
  const auto lb = xa_air_opt_kb_lo(b);
  const auto hb = xa_air_opt_kb_hi(b);
  if ((!al_is_null(ca)) && (!al_is_null(cb))) {
    if (ca == cb) {
      return al_sym("true");
    } else {
      return al_sym("false");
    }
  } else if ((!al_is_null(ha)) && (!al_is_null(lb)) && (ha < lb)) {
    return al_sym("false");
  } else if ((!al_is_null(hb)) && (!al_is_null(la)) && (hb < la)) {
    return al_sym("false");
  } else if ((!al_is_null(ca)) && (!(al_truthy(xa_air_opt_kb_sub_p(ca, xa_air_opt_kb_m(b)))))) {
    return al_sym("false");
  } else if ((!al_is_null(cb)) && (!(al_truthy(xa_air_opt_kb_sub_p(cb, xa_air_opt_kb_m(a)))))) {
    return al_sym("false");
  } else {
    return nullptr;
  }
}

/// Static truth ('true or 'false) of the integer comparison `a opstr b` from its operands' values, else nil.
[[nodiscard]] AlVal xa_air_opt_kb_cmp(auto opstr, auto a, auto b) {
  if (al_is_null(a) || al_is_null(b)) {
    return nullptr;
  } else if (al_equal(opstr, "l.lt")) {
    return xa_air_opt_kb_cmp_lt(a, b, nullptr);
  } else if (al_equal(opstr, "l.le")) {
    return xa_air_opt_kb_cmp_lt(a, b, true);
  } else if (al_equal(opstr, "l.gt")) {
    return xa_air_opt_kb_cmp_lt(b, a, nullptr);
  } else if (al_equal(opstr, "l.ge")) {
    return xa_air_opt_kb_cmp_lt(b, a, true);
  } else if (al_equal(opstr, "l.ult")) {
    return xa_air_opt_kb_cmp_ult(a, b, nullptr);
  } else if (al_equal(opstr, "l.ule")) {
    return xa_air_opt_kb_cmp_ult(a, b, true);
  } else if (al_equal(opstr, "l.ugt")) {
    return xa_air_opt_kb_cmp_ult(b, a, nullptr);
  } else if (al_equal(opstr, "l.uge")) {
    return xa_air_opt_kb_cmp_ult(b, a, true);
  } else if (al_equal(opstr, "l.eq")) {
    return xa_air_opt_kb_cmp_eq(a, b);
  } else if (al_equal(opstr, "l.ne")) {
    const auto r = xa_air_opt_kb_cmp_eq(a, b);
    if (al_eq(r, al_sym("true"))) {
      return al_sym("false");
    } else if (al_eq(r, al_sym("false"))) {
      return al_sym("true");
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Integer attribute `key` of an instruction attribute list, else nil.
[[nodiscard]] AlVal xa_air_opt_kb_attr_int(auto attrs, auto key) {
  if (!al_is_pair(attrs)) {
    return nullptr;
  } else if (al_is_pair(al_head(attrs)) &&
    al_equal(al_str(al_head(al_head(attrs))), key) &&
    al_is_pair(al_tail(al_head(attrs))) &&
    al_is_int(al_nth(int64_t{1}, al_head(attrs))) &&
    (!(al_is_f64(al_nth(int64_t{1}, al_head(attrs)))))) {
    return al_nth(int64_t{1}, al_head(attrs));
  } else {
    return xa_air_opt_kb_attr_int(al_tail(attrs), key);
  }
}

/// Marks the targets of the `blk-ref` / `sw-arm` operands of an `h.case` or `h.catch.enter` in spec-m: they are
/// entered without visible edge arguments, so their parameters stay unknown.
[[nodiscard]] AlVal xa_air_opt_kb_mark_refs(auto args, auto blkidx, auto spec_m) {
  if (al_is_null(args)) {
    return spec_m;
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
    const auto bid = al_if((al_is_pair(bref) && al_eq(al_head(bref), al_sym("blk-ref"))), [&]() { return al_get(blkidx, xa_air_v_op_arg1(bref)); }, [&]() { return nullptr; });
    return xa_air_opt_kb_mark_refs(
      al_tail(args),
      blkidx,
      al_if(al_is_null(bid), [&]() { return spec_m; }, [&]() { return al_put(spec_m, bid, true); })
    );
  }
}

/// True for the integer ops whose result the rewriter may replace: and/or/xor/add/sub/mul, shifts, extensions and
/// loads.
[[nodiscard]] AlVal xa_air_opt_kb_int_op_p(auto opstr) {
  return al_or(
    xa_air_opt_l_bin_op_p(opstr),
    [&]() -> AlVal {
      return (al_equal(opstr, "l.load") || al_equal(opstr, "l.zext") || al_equal(opstr, "l.sext"));
    }
  );
}

/// True for an AIR operand that is the immediate `(imm-i c)`.
[[nodiscard]] AlVal xa_air_opt_kb_imm_p(auto op, auto c) {
  return (al_eq(xa_air_v_op_tag(op), al_sym("imm-i")) && al_equal(xa_air_v_op_arg1(op), c));
}

/// True when ins already is the strength-reduction constant form `(l.add (imm-i c) (imm-i 0))`.
[[nodiscard]] AlVal xa_air_opt_kb_const_form_p(auto ins, auto c) {
  const auto args = xa_air_inst_args(ins);
  return al_and(
    al_equal(al_str(xa_air_inst_op(ins)), "l.add"),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(args),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(args)),
            [&]() -> AlVal {
              return al_and(
                xa_air_opt_kb_imm_p(al_head(args), c),
                [&]() -> AlVal {
                  return xa_air_opt_kb_imm_p(al_nth(int64_t{1}, args), int64_t{0});
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Operand that a chain link reads, as an SSA name: the non-constant operand of an `l.and` with a constant, the
/// shifted operand of a shift by a constant count, or the operand of a free re-tag; nil for any other instruction.
[[nodiscard]] AlVal xa_air_opt_kb_link_src(auto ins, auto av_m) {
  const auto op = xa_air_inst_op(ins);
  const auto opstr = al_if(al_is_str(op), [&]() { return op; }, [&]() { return al_str(op); });
  const auto args = xa_air_inst_args(ins);
  const auto a = al_head(args);
  const auto b = al_if(al_is_pair(args), [&]() { return al_head(al_tail(args)); }, [&]() { return nullptr; });
  const auto va = al_if(al_eq(xa_air_v_op_tag(a), al_sym("var")), [&]() { return xa_air_v_op_arg1(a); }, [&]() { return nullptr; });
  const auto vb = al_if(al_eq(xa_air_v_op_tag(b), al_sym("var")), [&]() { return xa_air_v_op_arg1(b); }, [&]() { return nullptr; });
  if (al_equal(opstr, "l.val.bits") || al_equal(opstr, "l.fix.word")) {
    return va;
  } else if (al_is_null(b)) {
    return nullptr;
  } else if (al_equal(opstr, "l.and")) {
    if ((!al_is_null(va)) && (!(al_is_null(xa_air_opt_kb_const(xa_air_opt_kb_opnd(b, av_m)))))) {
      return va;
    } else if ((!al_is_null(vb)) && (!(al_is_null(xa_air_opt_kb_const(xa_air_opt_kb_opnd(a, av_m)))))) {
      return vb;
    } else {
      return nullptr;
    }
  } else if (al_equal(opstr, "l.shl") || al_equal(opstr, "l.sar") || al_equal(opstr, "l.shr")) {
    if ((!al_is_null(va)) && (!(al_is_null(xa_air_opt_kb_const(xa_air_opt_kb_opnd(b, av_m)))))) {
      return va;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when instruction ins, whose result has abstract value av, may be rewritten: a constant integer result not
/// yet in constant form, or a link reading a source at least two links back or masking nothing.
[[nodiscard]] AlVal xa_air_opt_kb_cand_p(auto ins, auto opstr, auto av, auto av_m) {
  const auto c = xa_air_opt_kb_const(av);
  if (!al_truthy(xa_air_opt_kb_int_op_p(opstr))) {
    return nullptr;
  } else if (!al_is_null(c)) {
    return al_and(
      xa_air_l_fixnum_fits(c),
      [&]() -> AlVal {
        return (!(al_truthy(xa_air_opt_kb_const_form_p(ins, c))));
      }
    );
  } else {
    const auto x = xa_air_opt_kb_link_src(ins, av_m);
    const auto src = xa_air_opt_kb_src(av);
    return al_and(
      (!al_is_null(x)),
      [&]() -> AlVal {
        return al_and(
          al_is_str(src),
          [&]() -> AlVal {
            return al_or(
              (!(al_equal(src, x))),
              [&]() -> AlVal {
                return al_and(
                  al_equal(opstr, "l.and"),
                  [&]() -> AlVal {
                    return xa_air_opt_kb_sub_p(xa_air_opt_kb_m(al_get(av_m, x)), al_nth(int64_t{2}, av));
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

/// Walk step for an `l.*` instruction with one destination: a decided comparison enters fold-m, and an `i64` or
/// `val` result with a known abstract value enters av-m. Returns the new (av-m fold-m slen-m spec-m cand), or nil.
[[nodiscard]] AlVal xa_air_opt_kb_step_l(auto ins, auto opstr, auto valtbl, auto av_m, auto fold_m, auto slen_m, auto spec_m, auto cand) {
  const auto dsts = xa_air_inst_dsts(ins);
  const auto args = xa_air_inst_args(ins);
  if (al_is_null(dsts) || (!al_is_null(al_tail(dsts)))) {
    return nullptr;
  } else {
    const auto dn = xa_air_v_dst_name(al_head(dsts));
    const auto dty = al_str(xa_air_v_dst_type(al_head(dsts)));
    if (al_equal(dty, "b1")) {
      if (al_is_pair(args) && al_is_pair(al_tail(args)) && al_truthy(xa_air_opt_l_cmp_op_p(opstr))) {
        const auto tv = xa_air_opt_kb_cmp(
          opstr,
          xa_air_opt_kb_word(al_head(args), av_m, valtbl),
          xa_air_opt_kb_word(al_nth(int64_t{1}, args), av_m, valtbl)
        );
        if (al_is_null(tv)) {
          return nullptr;
        } else {
          return al_list(av_m, al_put(fold_m, dn, tv), slen_m, spec_m, true);
        }
      } else {
        return nullptr;
      }
    } else if (al_equal(dty, "i64") || al_equal(dty, "val")) {
      if (al_truthy(xa_air_opt_r2_hoisted_var_p(dn))) {
        return nullptr;
      } else {
        const auto av = xa_air_opt_kb_xfer(opstr, args, av_m, fold_m, slen_m, valtbl);
        if (al_is_null(av)) {
          return nullptr;
        } else {
          return al_list(
            al_put(av_m, dn, av),
            fold_m,
            slen_m,
            spec_m,
            al_or(cand, [&]() -> AlVal { return xa_air_opt_kb_cand_p(ins, opstr, av, av_m); })
          );
        }
      }
    } else {
      return nullptr;
    }
  }
}

/// Walk step for an `h.*` instruction: `h.case` / `h.catch.enter` targets enter spec-m, an `h.const` string its
/// length into slen-m, and `h.const` / `h.refine` words into av-m. Returns the new state list, or nil.
[[nodiscard]] AlVal xa_air_opt_kb_step_h(auto ins, auto opstr, auto blkidx, auto valtbl, auto av_m, auto fold_m, auto slen_m, auto spec_m, auto cand) {
  if (al_equal(opstr, "h.case") || al_equal(opstr, "h.catch.enter")) {
    return al_list(
      av_m,
      fold_m,
      slen_m,
      xa_air_opt_kb_mark_refs(xa_air_inst_args(ins), blkidx, spec_m),
      cand
    );
  } else if (!(al_equal(opstr, "h.const") || al_equal(opstr, "h.refine"))) {
    return nullptr;
  } else {
    const auto dsts = xa_air_inst_dsts(ins);
    const auto dn = al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    const auto sl = al_if(((!al_is_null(dn)) && al_equal(opstr, "h.const")), [&]() { return xa_air_opt_kb_attr_int(xa_air_inst_attrs(ins), "slen"); }, [&]() { return nullptr; });
    const auto av = al_if(al_is_null(dn), [&]() { return nullptr; }, [&]() { return xa_air_opt_kb_xfer(opstr, xa_air_inst_args(ins), av_m, fold_m, slen_m, valtbl); });
    if (al_is_null(sl) && al_is_null(av)) {
      return nullptr;
    } else {
      return al_list(
        al_if(al_is_null(av), [&]() { return av_m; }, [&]() { return al_put(av_m, dn, av); }),
        fold_m,
        al_if(al_is_null(sl), [&]() { return slen_m; }, [&]() { return al_put(slen_m, dn, sl); }),
        spec_m,
        cand
      );
    }
  }
}

/// Abstract interpretation of insts[i..n), threading (av-m fold-m slen-m spec-m cand); cand records that some
/// rewrite may apply. Returns that list.
[[nodiscard]] AlVal xa_air_opt_kb_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto blkidx, auto valtbl, auto av_m, auto fold_m, auto slen_m, auto spec_m, auto cand) {
  if (i >= n) {
    return al_list(av_m, fold_m, slen_m, spec_m, cand);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_inst_op(ins);
    const auto opstr = al_if(al_is_str(op), [&]() { return op; }, [&]() { return al_str(op); });
    const auto c0 = al_if((al_len(opstr) >= int64_t{4}), [&]() { return al_at_c<0>(opstr); }, [&]() { return int64_t{0}; });
    const auto r = [&]() -> AlVal {
      if (c0 == int64_t{108}) {
        return xa_air_opt_kb_step_l(ins, opstr, valtbl, av_m, fold_m, slen_m, spec_m, cand);
      } else if (c0 == int64_t{104}) {
        return xa_air_opt_kb_step_h(ins, opstr, blkidx, valtbl, av_m, fold_m, slen_m, spec_m, cand);
      } else if ((c0 == int64_t{99}) && al_equal(opstr, "call.rt")) {
        return xa_air_opt_kb_step_l(ins, opstr, valtbl, av_m, fold_m, slen_m, spec_m, cand);
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(r)) {
      return xa_air_opt_kb_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        blkidx,
        valtbl,
        av_m,
        fold_m,
        slen_m,
        spec_m,
        cand
      );
    } else {
      return xa_air_opt_kb_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        blkidx,
        valtbl,
        al_head(r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r),
        al_head(al_tail(al_tail(al_tail(al_tail(r)))))
      );
    }
  }
}

/// Abstract values of a list of edge arguments, or the symbol `top` when none is known.
[[nodiscard]] AlVal xa_air_opt_kb_arg_avs(auto args, auto av_m, auto valtbl, auto acc, auto any) {
  if (al_is_null(args)) {
    if (al_truthy(any)) {
      return al_reverse(acc);
    } else {
      return al_sym("top");
    }
  } else {
    const auto av = xa_air_opt_kb_word(al_head(args), av_m, valtbl);
    return xa_air_opt_kb_arg_avs(
      al_tail(args),
      av_m,
      valtbl,
      al_cons(av, acc),
      al_or(any, [&]() -> AlVal { return (!al_is_null(av)); })
    );
  }
}

/// Records one forward edge `bref` (a `blk-ref`) leaving the block of RPO rank r: the target's pend-m entry gains the
/// edge's argument values. Back edges (to a rank at or before r) add nothing; their targets' parameters are unknown.
[[nodiscard]] AlVal xa_air_opt_kb_edge(auto bref, auto r, auto rn, auto blkidx, auto av_m, auto valtbl, auto pend_m) {
  const auto s = al_if((al_is_pair(bref) && al_eq(al_head(bref), al_sym("blk-ref"))), [&]() { return al_get(blkidx, xa_air_v_op_arg1(bref)); }, [&]() { return nullptr; });
  if (al_is_null(s)) {
    return pend_m;
  } else {
    const auto rs = xa_air_opt_rn_get(rn, s);
    if (al_is_null(rs) || (rs <= r)) {
      return pend_m;
    } else {
      const auto args = xa_air_v_op_arg2(bref);
      return al_put(pend_m, s, al_cons(al_if(al_is_null(args), [&]() { return nullptr; }, [&]() { return xa_air_opt_kb_arg_avs(args, av_m, valtbl, nullptr, nullptr); }), al_get(pend_m, s)));
    }
  }
}

/// Records every `blk-ref` and `sw-arm` target among terminator operands as a live edge.
[[nodiscard]] AlVal xa_air_opt_kb_edges_all(auto args, auto r, auto rn, auto blkidx, auto av_m, auto valtbl, auto pend_m) {
  if (al_is_null(args)) {
    return pend_m;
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
    return xa_air_opt_kb_edges_all(
      al_tail(args),
      r,
      rn,
      blkidx,
      av_m,
      valtbl,
      al_if(al_is_null(bref), [&]() { return pend_m; }, [&]() { return xa_air_opt_kb_edge(bref, r, rn, blkidx, av_m, valtbl, pend_m); })
    );
  }
}

/// Records the live out-edges of a terminator: a `br` on a decided condition keeps only its taken edge.
[[nodiscard]] AlVal xa_air_opt_kb_edges(auto term, auto r, auto rn, auto blkidx, auto av_m, auto fold_m, auto valtbl, auto pend_m) {
  const auto args = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  const auto cv = [&]() -> AlVal {
    if ((!al_is_null(term)) &&
      al_equal(al_str(xa_air_term_op(term)), "br") &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
      return al_get(fold_m, xa_air_v_op_arg1(al_head(args)));
    } else {
      return nullptr;
    }
  }();
  if (al_eq(cv, al_sym("true"))) {
    return xa_air_opt_kb_edge(al_nth(int64_t{1}, args), r, rn, blkidx, av_m, valtbl, pend_m);
  } else if (al_eq(cv, al_sym("false"))) {
    return xa_air_opt_kb_edge(al_nth(int64_t{2}, args), r, rn, blkidx, av_m, valtbl, pend_m);
  } else {
    return xa_air_opt_kb_edges_all(args, r, rn, blkidx, av_m, valtbl, pend_m);
  }
}

/// True when some edge record is `top` (every argument unknown).
[[nodiscard]] AlVal xa_air_opt_kb_any_top_p(auto edges) {
  if (al_is_null(edges)) {
    return nullptr;
  } else if (al_eq(al_head(edges), al_sym("top"))) {
    return true;
  } else {
    return xa_air_opt_kb_any_top_p(al_tail(edges));
  }
}

/// Join of the head elements of the edge argument lists (nil when there is no edge).
[[nodiscard]] AlVal xa_air_opt_kb_join_heads(auto edges, auto acc) {
  if (al_is_null(edges)) {
    return acc;
  } else if (al_is_null(acc)) {
    return nullptr;
  } else {
    return xa_air_opt_kb_join_heads(
      al_tail(edges),
      xa_air_opt_kb_join(acc, al_head(al_head(edges)))
    );
  }
}

/// Each edge argument list without its head element.
[[nodiscard]] AlVal xa_air_opt_kb_tails(auto edges, auto acc) {
  if (al_is_null(edges)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_kb_tails(al_tail(edges), al_cons(al_tail(al_head(edges)), acc));
  }
}

/// Extract `(lo . hi)` from a `(range lo hi)` fact on a parameter, or nil.
[[nodiscard]] AlVal xa_air_opt_kb_param_rng(auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "range") &&
    al_is_pair(al_tail(al_head(fs))) &&
    al_is_pair(al_tail(al_tail(al_head(fs)))) &&
    al_is_int(al_nth(int64_t{1}, al_head(fs))) &&
    (!(al_is_f64(al_nth(int64_t{1}, al_head(fs))))) &&
    al_is_int(al_nth(int64_t{2}, al_head(fs))) &&
    (!(al_is_f64(al_nth(int64_t{2}, al_head(fs))))) &&
    (al_nth(int64_t{1}, al_head(fs)) <= al_nth(int64_t{2}, al_head(fs)))) {
    return al_cons(al_nth(int64_t{1}, al_head(fs)), al_nth(int64_t{2}, al_head(fs)));
  } else {
    return xa_air_opt_kb_param_rng(al_tail(fs));
  }
}

/// Abstract values of a block's parameters: the join of the live incoming edges' arguments, or for blocks with
/// unknown inputs (edges nil) the declared facts (`fix` on a `val` clears the tag bits; `range` narrows [lo, hi]).
[[nodiscard]] AlVal xa_air_opt_kb_params(auto params, auto edges, auto av_m) {
  if (al_is_null(params)) {
    return av_m;
  } else {
    const auto p = al_head(params);
    const auto j = al_if(al_is_null(edges), [&]() { return nullptr; }, [&]() { return xa_air_opt_kb_join_heads(al_tail(edges), al_head(al_head(edges))); });
    const auto fs = xa_air_v_param_facts(p);
    const auto av = [&]() -> AlVal {
      if (!al_is_null(j)) {
        return j;
      } else if (al_equal(al_str(xa_air_v_param_type(p)), "val") &&
        al_truthy(xa_air_v_has_fact_p(fs, "fix"))) {
        const auto rg = xa_air_opt_kb_param_rng(fs);
        if ((!al_is_null(rg)) &&
          ((al_head(rg) * int64_t{8}) >= int64_t{-9223372036854775807LL-1}) &&
          ((al_tail(rg) * int64_t{8}) <= int64_t{9223372036854775807LL})) {
          const auto lo8 = (al_head(rg) * int64_t{8});
          const auto hi8 = (al_tail(rg) * int64_t{8});
          return xa_air_opt_kb_mk(
            nullptr,
            int64_t{0},
            ((lo8 >= int64_t{0}) ? int64_t{9223372036854775800LL} : int64_t{-8}),
            lo8,
            hi8
          );
        } else {
          return al_list(nullptr, int64_t{0}, int64_t{-8}, nullptr, nullptr);
        }
      } else {
        return nullptr;
      }
    }();
    return xa_air_opt_kb_params(
      al_tail(params),
      al_if(al_is_null(edges), [&]() { return nullptr; }, [&]() { return xa_air_opt_kb_tails(edges, nullptr); }),
      al_if(al_is_null(av), [&]() { return av_m; }, [&]() { return al_put(av_m, xa_air_v_param_name(p), av); })
    );
  }
}

/// Marks every target of a terminator operand (`blk-ref` or `sw-arm`) at or before RPO rank r as a back-edge
/// target in back-m.
[[nodiscard]] AlVal xa_air_opt_kb_back_args(auto args, auto r, auto rn, auto blkidx, auto back_m) {
  if (al_is_null(args)) {
    return back_m;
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
    const auto rs = al_if(al_is_null(s), [&]() { return nullptr; }, [&]() { return xa_air_opt_rn_get(rn, s); });
    return xa_air_opt_kb_back_args(
      al_tail(args),
      r,
      rn,
      blkidx,
      al_if(((!al_is_null(rs)) && (rs <= r)), [&]() { return al_put(back_m, s, true); }, [&]() { return back_m; })
    );
  }
}

/// spec-m extended by every block a non-terminator instruction of insts[i..n) targets (`h.case` arms, catch handlers).
[[nodiscard]] AlVal xa_air_opt_kb_spec_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto blkidx, auto spec_m) {
  if (i >= n) {
    return spec_m;
  } else {
    return xa_air_opt_kb_spec_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      blkidx,
      xa_air_opt_kb_mark_refs(xa_air_inst_args(al_vec_ref(insts, i)), blkidx, spec_m)
    );
  }
}

/// Pre-scan of the reachable blocks rpo for instruction-level block targets: such a block is entered with unknown
/// values from wherever its `h.case` or `h.catch.enter` sits, before or after it in RPO.
[[nodiscard]] AlVal xa_air_opt_kb_spec_scan(auto rpo, auto blocks, auto blkidx, auto spec_m) {
  if (al_is_null(rpo)) {
    return spec_m;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, al_head(rpo)));
    return xa_air_opt_kb_spec_scan(
      al_tail(rpo),
      blocks,
      blkidx,
      xa_air_opt_kb_spec_insts(insts, int64_t{0}, al_len(insts), blkidx, spec_m)
    );
  }
}

/// Back-edge targets (loop headers) of the reachable blocks rpo.
[[nodiscard]] AlVal xa_air_opt_kb_back(auto rpo, auto blocks, auto rn, auto blkidx, auto back_m) {
  if (al_is_null(rpo)) {
    return back_m;
  } else {
    const auto b = al_head(rpo);
    const auto term = xa_air_blk_term(al_vec_ref(blocks, b));
    return xa_air_opt_kb_back(
      al_tail(rpo),
      blocks,
      rn,
      blkidx,
      [&]() -> AlVal {
        if (al_is_null(term)) {
          return back_m;
        } else {
          return xa_air_opt_kb_back_args(
            xa_air_term_args(term),
            xa_air_opt_rn_get(rn, b),
            rn,
            blkidx,
            back_m
          );
        }
      }()
    );
  }
}

/// Forward walk over the blocks rpo. A block is live when it is the entry, a handler, a special target (pre-scanned
/// into spec-m), a back-edge target (its back edge may come from a live block visited later) or has a live forward
/// incoming edge; other blocks are dead and skipped. Returns (av-m fold-m live-m cand).
[[nodiscard]] AlVal xa_air_opt_kb_walk(auto rpo, auto blocks, auto blkidx, auto rn, auto valtbl, auto av_m, auto fold_m, auto slen_m, auto spec_m, auto pend_m, auto back_m, auto live_m, auto cand) {
  if (al_is_null(rpo)) {
    return al_list(av_m, fold_m, live_m, cand);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto edges = al_get(pend_m, b);
    const auto special = al_or(
      (b == int64_t{0}),
      [&]() -> AlVal {
        return al_or(
          al_has(spec_m, b),
          [&]() -> AlVal {
            return xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler");
          }
        );
      }
    );
    if ((!al_truthy(special)) && al_is_null(edges) && (!(al_has(back_m, b)))) {
      return xa_air_opt_kb_walk(
        al_tail(rpo),
        blocks,
        blkidx,
        rn,
        valtbl,
        av_m,
        fold_m,
        slen_m,
        spec_m,
        pend_m,
        back_m,
        live_m,
        cand
      );
    } else {
      const auto params = xa_air_blk_params(blk);
      const auto unknown = al_or(
        special,
        [&]() -> AlVal {
          return al_or(al_has(back_m, b), [&]() -> AlVal { return xa_air_opt_kb_any_top_p(edges); });
        }
      );
      const auto av1 = [&]() -> AlVal {
        if (al_is_null(params)) {
          return av_m;
        } else {
          return xa_air_opt_kb_params(
            params,
            al_if(al_truthy(unknown), [&]() { return nullptr; }, [&]() { return edges; }),
            av_m
          );
        }
      }();
      const auto insts = xa_air_blk_insts(blk);
      const auto ir = xa_air_opt_kb_insts(
        insts,
        int64_t{0},
        al_len(insts),
        blkidx,
        valtbl,
        av1,
        fold_m,
        slen_m,
        spec_m,
        cand
      );
      const auto av2 = al_head(ir);
      const auto fold2 = al_nth(int64_t{1}, ir);
      const auto pend2 = xa_air_opt_kb_edges(
        xa_air_blk_term(blk),
        xa_air_opt_rn_get(rn, b),
        rn,
        blkidx,
        av2,
        fold2,
        valtbl,
        pend_m
      );
      return xa_air_opt_kb_walk(
        al_tail(rpo),
        blocks,
        blkidx,
        rn,
        valtbl,
        av2,
        fold2,
        al_nth(int64_t{2}, ir),
        al_nth(int64_t{3}, ir),
        pend2,
        back_m,
        al_put(live_m, b, true),
        al_head(al_tail(al_tail(al_tail(al_tail(ir)))))
      );
    }
  }
}

/// Adds the operand uses of insts[i..n) to uses; a decided comparison's operands are not counted.
[[nodiscard]] AlVal xa_air_opt_kb_count_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto fold_m, auto uses) {
  if (i >= n) {
    return uses;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto folded = (al_is_pair(dsts) &&
      al_is_null(al_tail(dsts)) &&
      al_has(fold_m, xa_air_v_dst_name(al_head(dsts))));
    return xa_air_opt_kb_count_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      fold_m,
      al_if(al_truthy(folded), [&]() { return uses; }, [&]() { return xa_air_opt_count_uses_ops(xa_air_inst_args(ins), uses); })
    );
  }
}

/// Use counts over the live blocks of rpo, terminators included.
[[nodiscard]] AlVal xa_air_opt_kb_count(auto rpo, auto blocks, auto live_m, auto fold_m, auto uses) {
  if (al_is_null(rpo)) {
    return uses;
  } else {
    const auto b = al_head(rpo);
    if (!(al_has(live_m, b))) {
      return xa_air_opt_kb_count(al_tail(rpo), blocks, live_m, fold_m, uses);
    } else {
      const auto blk = al_vec_ref(blocks, b);
      const auto insts = xa_air_blk_insts(blk);
      const auto term = xa_air_blk_term(blk);
      const auto u1 = xa_air_opt_kb_count_insts(insts, int64_t{0}, al_len(insts), fold_m, uses);
      return xa_air_opt_kb_count(
        al_tail(rpo),
        blocks,
        live_m,
        fold_m,
        al_if(al_is_null(term), [&]() { return u1; }, [&]() { return xa_air_opt_count_uses_ops(xa_air_term_args(term), u1); })
      );
    }
  }
}

/// Backward sweep over insts[i] down to index 0: an effect-free instruction whose results are all unused releases
/// its operand uses (decided comparisons never counted theirs).
[[nodiscard]] AlVal xa_air_opt_kb_sweep_insts(std::vector<AlVal> insts, int64_t i, auto fold_m, auto uses) {
  if (i < int64_t{0}) {
    return uses;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto folded = (al_is_pair(dsts) &&
      al_is_null(al_tail(dsts)) &&
      al_has(fold_m, xa_air_v_dst_name(al_head(dsts))));
    return xa_air_opt_kb_sweep_insts(
      insts,
      al_fx_sub(i, int64_t{1}),
      fold_m,
      al_if(((!al_truthy(folded)) && al_truthy(xa_air_opt_dce_droppable_p(ins, uses))), [&]() { return xa_air_opt_dec_uses_ops(xa_air_inst_args(ins), uses); }, [&]() { return uses; })
    );
  }
}

/// Releases the operand uses of dead instructions over the live blocks in reverse RPO (rev-rpo), so that a use count
/// reflects only code that survives dead-code elimination.
[[nodiscard]] AlVal xa_air_opt_kb_sweep(auto rev_rpo, auto blocks, auto live_m, auto fold_m, auto uses) {
  if (al_is_null(rev_rpo)) {
    return uses;
  } else {
    const auto b = al_head(rev_rpo);
    return xa_air_opt_kb_sweep(
      al_tail(rev_rpo),
      blocks,
      live_m,
      fold_m,
      [&]() -> AlVal {
        if (al_has(live_m, b)) {
          const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
          return xa_air_opt_kb_sweep_insts(insts, al_fx_sub(al_len(insts), int64_t{1}), fold_m, uses);
        } else {
          return uses;
        }
      }()
    );
  }
}

/// Machine instructions a chain link costs: re-tags are free, except an `l.fix.word` the backend must mask.
[[nodiscard]] int64_t xa_air_opt_kb_link_cost(auto ins, auto av_m) {
  const auto op = xa_air_inst_op(ins);
  const auto opstr = al_if(al_is_str(op), [&]() { return op; }, [&]() { return al_str(op); });
  if (al_equal(opstr, "l.val.bits")) {
    return int64_t{0};
  } else if (al_equal(opstr, "l.fix.word")) {
    if (al_truthy(xa_air_opt_tags_has_p(xa_air_inst_attrs(ins), "tag0")) ||
      al_truthy(xa_air_opt_kb_sub_p(
        xa_air_opt_kb_m(xa_air_opt_kb_opnd(al_head(xa_air_inst_args(ins)), av_m)),
        int64_t{-8}
      ))) {
      return int64_t{0};
    } else {
      return int64_t{1};
    }
  } else {
    return int64_t{1};
  }
}

/// Instructions that die when chain value vn is recomputed from src, added to acc: the links toward src (starting at
/// vn's own operand) that share the source and whose only use is the next link. ctx = (av-m fold-m uses blocks
/// valtbl).
[[nodiscard]] int64_t xa_air_opt_kb_old_cost(auto vn, auto src, auto ctx, int64_t acc) {
  const auto av_m = al_head(ctx);
  const auto blocks = al_nth(int64_t{3}, ctx);
  const auto valtbl = al_head(al_tail(al_tail(al_tail(al_tail(ctx)))));
  const auto ins = xa_air_opt_l_kgf_def(vn, valtbl, blocks);
  const auto x = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_opt_kb_link_src(ins, av_m); });
  const auto xi = [&]() -> AlVal {
    if (al_is_null(x) ||
      al_equal(x, src) ||
      (!(al_equal(al_get(al_nth(int64_t{2}, ctx), x), int64_t{1})))) {
      return nullptr;
    } else {
      return xa_air_opt_l_kgf_def(x, valtbl, blocks);
    }
  }();
  if (al_is_null(xi) ||
    al_is_null(xa_air_opt_kb_link_src(xi, av_m)) ||
    (!(al_equal(xa_air_opt_kb_src(al_get(av_m, x)), src)))) {
    return acc;
  } else {
    return xa_air_opt_kb_old_cost(x, src, ctx, al_fx_add(acc, xa_air_opt_kb_link_cost(xi, av_m)));
  }
}

/// Cheapest canonical form of chain value av = (src s m ...) as (cost op shift mask), or nil when none applies: op
/// 'copy (src itself), 'and (`src & m`), 'sar / 'shr / 'shl (the shift alone already equals the value), 'sar-and /
/// 'shl-and (shift, then mask). A mask outside the sign-extended imm32 range costs one more instruction, and one
/// outside the fixnum range is never emitted. A tagged value (tag bits known zero) must end in an instruction the
/// MIR verifier's R1 rule accepts as a fixnum witness: a mask with clear tag bits, a left shift by 3 or more, or a
/// copy of the source when src-bits says it is the word of a `val` (never a bare right shift or short left shift).
[[nodiscard]] AlVal xa_air_opt_kb_plan(auto av, auto av_m, auto src_bits) {
  const auto src = al_head(av);
  const auto s = al_nth(int64_t{1}, av);
  const auto m = al_nth(int64_t{2}, av);
  const auto poss = xa_air_opt_kb_m(al_get(av_m, src));
  const auto tagged = xa_air_opt_kb_sub_p(m, int64_t{-8});
  const auto mc = [&]() -> AlVal {
    if (al_truthy(xa_air_opt_kb_imm32_p(m))) {
      return int64_t{1};
    } else if (al_truthy(xa_air_l_fixnum_fits(m))) {
      return int64_t{2};
    } else {
      return int64_t{0};
    }
  }();
  if (s == int64_t{0}) {
    if (al_truthy(xa_air_opt_kb_sub_p(poss, m)) && ((!al_truthy(tagged)) || al_truthy(src_bits))) {
      return al_list(int64_t{0}, al_sym("copy"), int64_t{0}, m);
    } else if (mc == int64_t{0}) {
      return nullptr;
    } else {
      return al_list(mc, al_sym("and"), int64_t{0}, m);
    }
  } else if (s > int64_t{0}) {
    if ((!al_truthy(tagged)) && al_truthy(xa_air_opt_kb_sub_p(xa_air_opt_kb_sar(poss, s), m))) {
      return al_list(int64_t{1}, al_sym("sar"), s, m);
    } else if ((!al_truthy(tagged)) &&
      al_truthy(xa_air_opt_kb_sub_p(xa_air_opt_kb_shr(poss, s), m)) &&
      (xa_air_opt_kb_shr(m, al_fx_sub(int64_t{64}, s)) == int64_t{0})) {
      return al_list(int64_t{1}, al_sym("shr"), s, m);
    } else if (mc == int64_t{0}) {
      return nullptr;
    } else {
      return al_list(al_fx_add(int64_t{1}, mc), al_sym("sar-and"), s, m);
    }
  } else if (al_truthy(xa_air_opt_kb_sub_p(xa_air_opt_kb_shl(poss, al_fx_sub(int64_t{0}, s)), m)) &&
    ((!al_truthy(tagged)) || (s <= int64_t{-3}))) {
    return al_list(int64_t{1}, al_sym("shl"), al_fx_sub(int64_t{0}, s), m);
  } else if (mc == int64_t{0}) {
    return nullptr;
  } else {
    return al_list(al_fx_add(int64_t{1}, mc), al_sym("shl-and"), al_fx_sub(int64_t{0}, s), m);
  }
}

/// Prepends the instructions of plan pl (from source src into ins's destination) to the reversed list acc, with a
/// fresh temporary for the shift of a two-step plan; returns (acc . tmp).
[[nodiscard]] AlVal xa_air_opt_kb_emit(auto pl, auto src, auto ins, auto valtbl, auto tmp, auto acc) {
  const auto dsts = xa_air_inst_dsts(ins);
  const auto facts = xa_air_inst_facts(ins);
  const auto isrc = xa_air_inst_src(ins);
  const auto kind = al_nth(int64_t{1}, pl);
  const auto sv = al_list(al_sym("var"), src);
  const auto sh = al_list(al_sym("imm-i"), al_nth(int64_t{2}, pl));
  const auto mk = al_list(al_sym("imm-i"), al_nth(int64_t{3}, pl));
  if (al_eq(kind, al_sym("copy"))) {
    return al_cons(al_cons(xa_air_mk_inst(
      dsts,
      "l.add",
      al_list(sv, al_list(al_sym("imm-i"), int64_t{0})),
      facts,
      isrc,
      nullptr
    ), acc), tmp);
  } else if (al_eq(kind, al_sym("and"))) {
    return al_cons(al_cons(xa_air_mk_inst(dsts, "l.and", al_list(sv, mk), facts, isrc, nullptr), acc), tmp);
  } else if (al_eq(kind, al_sym("sar"))) {
    return al_cons(al_cons(xa_air_mk_inst(dsts, "l.sar", al_list(sv, sh), facts, isrc, nullptr), acc), tmp);
  } else if (al_eq(kind, al_sym("shr"))) {
    return al_cons(al_cons(xa_air_mk_inst(dsts, "l.shr", al_list(sv, sh), facts, isrc, nullptr), acc), tmp);
  } else if (al_eq(kind, al_sym("shl"))) {
    return al_cons(al_cons(xa_air_mk_inst(dsts, "l.shl", al_list(sv, sh), facts, isrc, nullptr), acc), tmp);
  } else {
    const auto fr = xa_air_opt_fresh_var("kb_", tmp, valtbl);
    const auto t1 = xa_air_mk_inst(
      al_list(al_list(al_head(fr), "i64")),
      (al_eq(kind, al_sym("sar-and")) ? "l.sar" : "l.shl"),
      al_list(sv, sh),
      nullptr,
      isrc,
      nullptr
    );
    const auto t2 = xa_air_mk_inst(
      dsts,
      "l.and",
      al_list(al_list(al_sym("var"), al_head(fr)), mk),
      facts,
      isrc,
      nullptr
    );
    return al_cons(al_cons(t2, al_cons(t1, acc)), al_tail(fr));
  }
}

/// Rewrites one `i64` result dn of ins with abstract value av: a constant becomes the constant form, and a chain
/// value whose plan is cheaper than the links that die is recomputed from its source. Returns (acc . tmp), or nil
/// when ins stays.
[[nodiscard]] AlVal xa_air_opt_kb_rw_int(auto ins, auto dn, auto av, auto ctx, auto tmp, auto acc) {
  const auto av_m = al_head(ctx);
  const auto c = xa_air_opt_kb_const(av);
  const auto src = xa_air_opt_kb_src(av);
  if (!(al_has(al_nth(int64_t{2}, ctx), dn))) {
    return nullptr;
  } else if (!al_is_null(c)) {
    if ((!al_truthy(xa_air_l_fixnum_fits(c))) || al_truthy(xa_air_opt_kb_const_form_p(ins, c))) {
      return nullptr;
    } else {
      return al_cons(al_cons(xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        "l.add",
        al_list(al_list(al_sym("imm-i"), c), al_list(al_sym("imm-i"), int64_t{0})),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        nullptr
      ), acc), tmp);
    }
  } else if ((!al_is_str(src)) || al_equal(src, dn) || al_is_null(xa_air_opt_kb_link_src(ins, av_m))) {
    return nullptr;
  } else {
    const auto valtbl = al_head(al_tail(al_tail(al_tail(al_tail(ctx)))));
    const auto d = xa_air_opt_kb_def_of(al_list(al_sym("var"), src), valtbl, al_nth(int64_t{3}, ctx));
    const auto pl = xa_air_opt_kb_plan(av, av_m, (al_is_pair(d) && al_equal(al_head(d), "l.val.bits")));
    if ((!al_is_null(pl)) && (al_head(pl) < xa_air_opt_kb_old_cost(dn, src, ctx, int64_t{1}))) {
      return xa_air_opt_kb_emit(pl, src, ins, valtbl, tmp, acc);
    } else {
      return nullptr;
    }
  }
}

/// Rewrites insts[i..n) under ctx = (av-m fold-m uses blocks valtbl): decided comparisons become b1 constants, then
/// constant and chain results as above. Returns (insts-or-nil . tmp), nil when unchanged.
[[nodiscard]] AlVal xa_air_opt_kb_rw_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto ctx, auto tmp, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return nullptr; }), tmp);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto dn = al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    const auto op = xa_air_inst_op(ins);
    const auto opstr = al_if(al_is_str(op), [&]() { return op; }, [&]() { return al_str(op); });
    const auto tv = al_if(al_is_null(dn), [&]() { return nullptr; }, [&]() { return al_get(al_nth(int64_t{1}, ctx), dn); });
    const auto r = [&]() -> AlVal {
      if (al_is_null(dn)) {
        return nullptr;
      } else if (!al_is_null(tv)) {
        return al_cons(al_cons(xa_air_opt_l_b1_fold_inst(
          dsts,
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins),
          al_eq(tv, al_sym("true"))
        ), acc), tmp);
      } else if (al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "i64") &&
        al_truthy(xa_air_opt_kb_int_op_p(opstr))) {
        const auto av = al_get(al_head(ctx), dn);
        if (al_is_null(av)) {
          return nullptr;
        } else {
          return xa_air_opt_kb_rw_int(ins, dn, av, ctx, tmp, acc);
        }
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(r)) {
      return xa_air_opt_kb_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        ctx,
        tmp,
        al_cons(ins, acc),
        chg
      );
    } else {
      return xa_air_opt_kb_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        ctx,
        al_tail(r),
        al_head(r),
        true
      );
    }
  }
}

/// Rewrites the live blocks of rpo, turning each `br` on a decided condition into a jump to its taken target, so the
/// CFG keeps exactly the edges the walk found live and every value a rewrite reads still dominates its use. Returns
/// (changed-block-map tmp folded), the map from block index to new block and whether a terminator folded.
[[nodiscard]] AlVal xa_air_opt_kb_rw_blks(auto rpo, auto blocks, auto live_m, auto ctx, auto tmp, auto blks_m, auto folded) {
  if (al_is_null(rpo)) {
    return al_list(blks_m, tmp, folded);
  } else {
    const auto b = al_head(rpo);
    if (!(al_has(live_m, b))) {
      return xa_air_opt_kb_rw_blks(al_tail(rpo), blocks, live_m, ctx, tmp, blks_m, folded);
    } else {
      const auto blk = al_vec_ref(blocks, b);
      const auto insts = xa_air_blk_insts(blk);
      const auto r = xa_air_opt_kb_rw_insts(insts, int64_t{0}, al_len(insts), ctx, tmp, nullptr, nullptr);
      const auto term = xa_air_blk_term(blk);
      const auto nterm = xa_air_opt_cfold_term(term, al_nth(int64_t{1}, ctx));
      const auto tchg = (!(al_eq(nterm, term)));
      return xa_air_opt_kb_rw_blks(
        al_tail(rpo),
        blocks,
        live_m,
        ctx,
        al_tail(r),
        [&]() -> AlVal {
          if (al_is_null(al_head(r)) && (!al_truthy(tchg))) {
            return blks_m;
          } else {
            return al_put(blks_m, b, xa_air_mk_blk(
              xa_air_blk_id(blk),
              xa_air_blk_name(blk),
              xa_air_blk_params(blk),
              al_if(al_is_null(al_head(r)), [&]() { return insts; }, [&]() { return al_head(r); }),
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

/// True for an and or shift whose second operand (for an `l.and`, either operand) is an `imm-i`: a chain link shape.
[[nodiscard]] AlVal xa_air_opt_kb_link_shape_p(auto opstr, auto args) {
  return (al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    ((al_equal(opstr, "l.and") &&
        (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-i")) ||
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")))) ||
      ((al_equal(opstr, "l.sar") || al_equal(opstr, "l.shr") || al_equal(opstr, "l.shl")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")))));
}

/// Defining op and instruction of SSA operand op, as (opstr . ins), or nil for params, immediates and unknown names.
[[nodiscard]] AlVal xa_air_opt_kb_def_of(auto op, auto valtbl, auto blocks) {
  if (!(al_eq(xa_air_v_op_tag(op), al_sym("var")))) {
    return nullptr;
  } else {
    const auto ins = xa_air_opt_l_kgf_def(xa_air_v_op_arg1(op), valtbl, blocks);
    if (al_is_null(ins)) {
      return nullptr;
    } else {
      return al_cons(xa_air_opt_l_kgf_op(ins), ins);
    }
  }
}

/// Instruction among the three before insts[i] that defines SSA operand op, as (index . ins), or nil.
[[nodiscard]] AlVal xa_air_opt_kb_near_ins(std::vector<AlVal> insts, int64_t i, auto op) {
  const auto j = al_if(al_eq(xa_air_v_op_tag(op), al_sym("var")), [&]() { return xa_air_opt_kb_near_def(insts, i, xa_air_v_op_arg1(op), int64_t{3}); }, [&]() { return int64_t{-1}; });
  if (j < int64_t{0}) {
    return nullptr;
  } else {
    return al_cons(j, al_vec_ref(insts, j));
  }
}

/// Opcode string of instruction ins.
[[nodiscard]] AlVal xa_air_opt_kb_op_of(auto ins) {
  const auto op = xa_air_inst_op(ins);
  if (al_is_str(op)) {
    return op;
  } else {
    return al_str(op);
  }
}

/// True when the link insts[i] reads a value computed just before it by another link, directly or through an
/// `l.val.bits` of an `l.fix.word` (each definition within three instructions of its use, as the lowering emits
/// chains). Chains spread further apart are still folded when another reason brings the function to the walk.
[[nodiscard]] AlVal xa_air_opt_kb_chain_p(std::vector<AlVal> insts, int64_t i, auto args) {
  const auto x = al_if(al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")), [&]() { return al_head(args); }, [&]() { return al_nth(int64_t{1}, args); });
  const auto d = xa_air_opt_kb_near_ins(insts, i, x);
  const auto op = al_if(al_is_null(d), [&]() { return ""; }, [&]() { return xa_air_opt_kb_op_of(al_tail(d)); });
  const auto d2 = al_if(al_equal(op, "l.val.bits"), [&]() { return xa_air_opt_kb_near_ins(insts, al_head(d), al_head(xa_air_inst_args(al_tail(d)))); }, [&]() { return nullptr; });
  const auto d3 = al_if((al_is_pair(d2) && al_equal(xa_air_opt_kb_op_of(al_tail(d2)), "l.fix.word")), [&]() { return xa_air_opt_kb_near_ins(insts, al_head(d2), al_head(xa_air_inst_args(al_tail(d2)))); }, [&]() { return d; });
  return al_and(
    al_is_pair(d3),
    [&]() -> AlVal {
      return al_or(
        xa_air_opt_kb_link_shape_p(
          xa_air_opt_kb_op_of(al_tail(d3)),
          xa_air_inst_args(al_tail(d3))
        ),
        [&]() -> AlVal {
          return al_equal(xa_air_opt_kb_op_of(al_tail(d3)), "l.mul");
        }
      );
    }
  );
}

/// True for `(l.load (type i64) v (i 6))` reading the length word of an `h.const` string with a recorded length.
[[nodiscard]] AlVal xa_air_opt_kb_const_len_load_p(auto args, auto valtbl, auto blocks) {
  return al_and(
    al_is_pair(args),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(args)),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(al_tail(args))),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_nth(int64_t{2}, args), sexp(al_sym("imm-i"), int64_t{6})),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto d = xa_air_opt_kb_def_of(al_nth(int64_t{1}, args), valtbl, blocks);
                    return (al_is_pair(d) &&
                      al_equal(al_head(d), "h.const") &&
                      (!(al_is_null(xa_air_opt_kb_attr_int(xa_air_inst_attrs(al_tail(d)), "slen")))));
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

/// Opcodes whose result range can decide a comparison by themselves (masks, shifts, extensions, arithmetic).
[[nodiscard]] AlVal xa_air_opt_kb_range_op_p(auto opstr) {
  return (al_equal(opstr, "l.and") ||
    al_equal(opstr, "l.shr") ||
    al_equal(opstr, "l.sar") ||
    al_equal(opstr, "l.shl") ||
    al_equal(opstr, "l.zext") ||
    al_equal(opstr, "l.add") ||
    al_equal(opstr, "l.sub") ||
    al_equal(opstr, "l.mul") ||
    al_equal(opstr, "l.or") ||
    al_equal(opstr, "l.xor"));
}

/// Index of the instruction among the k before insts[i] whose single destination is name, or -1.
[[nodiscard]] int64_t xa_air_opt_kb_near_def(std::vector<AlVal> insts, int64_t i, auto name, int64_t k) {
  if ((k <= int64_t{0}) || (i <= int64_t{0})) {
    return int64_t{-1};
  } else if (al_truthy([&]() -> AlVal {
    const auto ds = xa_air_inst_dsts(al_vec_ref(insts, al_fx_sub(i, int64_t{1})));
    return (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_equal(xa_air_v_dst_name(al_head(ds)), name));
  }())) {
    return al_fx_sub(i, int64_t{1});
  } else {
    return xa_air_opt_kb_near_def(insts, al_fx_sub(i, int64_t{1}), name, al_fx_sub(k, int64_t{1}));
  }
}

/// Abstract value of operand v at insts[i] from the definitions just before it (each within three instructions of its
/// use, at most depth deep): range ops and the `l.fix.word` / `l.val.bits` re-tags of the lowering, every other input
/// unknown. The scan's cheap view of a value the walk computes at least as precisely.
[[nodiscard]] AlVal xa_air_opt_kb_near_av(std::vector<AlVal> insts, int64_t i, auto v, auto valtbl, int64_t depth) {
  const auto j = al_if(((depth > int64_t{0}) && al_eq(xa_air_v_op_tag(v), al_sym("var"))), [&]() { return xa_air_opt_kb_near_def(insts, i, xa_air_v_op_arg1(v), int64_t{3}); }, [&]() { return int64_t{-1}; });
  const auto d = al_if((j < int64_t{0}), [&]() { return nullptr; }, [&]() { return al_vec_ref(insts, j); });
  const auto op0 = al_if(al_is_null(d), [&]() { return ""; }, [&]() { return xa_air_inst_op(d); });
  const auto op = al_if(al_is_str(op0), [&]() { return op0; }, [&]() { return al_str(op0); });
  if (!(al_eq(xa_air_v_op_tag(v), al_sym("var")))) {
    return xa_air_opt_kb_opnd(v, AlMap{});
  } else if (al_equal(op, "call.rt")) {
    return xa_air_opt_kb_xfer(op, xa_air_inst_args(d), AlMap{}, AlMap{}, AlMap{}, valtbl);
  } else if (al_is_null(d) ||
    (!(al_truthy(xa_air_opt_kb_range_op_p(op)) ||
      al_equal(op, "l.fix.word") ||
      al_equal(op, "l.val.bits")))) {
    return nullptr;
  } else {
    const auto args = xa_air_inst_args(d);
    return xa_air_opt_kb_xfer(
      op,
      args,
      xa_air_opt_kb_near_args(insts, j, args, valtbl, al_fx_sub(depth, int64_t{1}), AlMap{}),
      AlMap{},
      AlMap{},
      valtbl
    );
  }
}

/// av-m holding the near abstract value (xa-air-opt-kb-near-av) at insts[j] of every SSA operand among args.
[[nodiscard]] AlVal xa_air_opt_kb_near_args(std::vector<AlVal> insts, int64_t j, auto args, auto valtbl, int64_t depth, auto av_m) {
  if (al_is_null(args)) {
    return av_m;
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
    const auto av = xa_air_opt_kb_near_av(insts, j, al_head(args), valtbl, depth);
    return xa_air_opt_kb_near_args(
      insts,
      j,
      al_tail(args),
      valtbl,
      depth,
      al_if(al_is_null(av), [&]() { return av_m; }, [&]() { return al_put(av_m, xa_air_v_op_arg1(al_head(args)), av); })
    );
  } else {
    return xa_air_opt_kb_near_args(insts, j, al_tail(args), valtbl, depth, av_m);
  }
}

/// True when operand v of insts[i] is a tag extraction `(l.and w (i m))` with 0 <= m <= 7 computed just before it:
/// its test depends on w's tag bits, which the cheap scan never knows, so no abstract value is built for it.
[[nodiscard]] AlVal xa_air_opt_kb_tag_test_p(std::vector<AlVal> insts, int64_t i, auto v) {
  const auto d = xa_air_opt_kb_near_ins(insts, i, v);
  const auto args = al_if(al_is_null(d), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(al_tail(d)); });
  const auto b = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
  return (al_is_pair(d) &&
    al_equal(xa_air_opt_kb_op_of(al_tail(d)), "l.and") &&
    al_eq(xa_air_v_op_tag(b), al_sym("imm-i")) &&
    al_is_int(xa_air_v_op_arg1(b)) &&
    (!al_is_f64(xa_air_v_op_arg1(b))) &&
    (xa_air_v_op_arg1(b) >= int64_t{0}) &&
    (xa_air_v_op_arg1(b) <= int64_t{7}));
}

/// Single-step abstract value of SSA operand v from its global defining instruction in valtbl/blocks (used when the
/// local near-def window misses a cross-block definition such as a masked slice index checked in a later block).
[[nodiscard]] AlVal xa_air_opt_kb_def_av(auto v, auto valtbl, auto blocks) {
  const auto d = xa_air_opt_kb_def_of(v, valtbl, blocks);
  if (al_is_null(d)) {
    return nullptr;
  } else {
    const auto op = al_head(d);
    const auto args = xa_air_inst_args(al_tail(d));
    if (al_equal(op, "l.and") ||
      al_equal(op, "l.shr") ||
      al_equal(op, "l.sar") ||
      al_equal(op, "l.shl") ||
      al_equal(op, "l.mul") ||
      al_equal(op, "l.zext") ||
      al_equal(op, "l.sext") ||
      al_equal(op, "call.rt")) {
      return xa_air_opt_kb_xfer(op, args, AlMap{}, AlMap{}, AlMap{}, valtbl);
    } else {
      return nullptr;
    }
  }
}

/// True for an integer comparison insts[i] against an immediate that the near abstract value of its other operand
/// (a mask, shift, extension or arithmetic result computed just before it, or its cross-block defining instruction)
/// already decides, so the walk will fold it.
[[nodiscard]] AlVal xa_air_opt_kb_cmp_decided_p(auto opstr, std::vector<AlVal> insts, int64_t i, auto valtbl, auto blocks) {
  const auto args = xa_air_inst_args(al_vec_ref(insts, i));
  return al_and(
    al_is_pair(args),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(args)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto a = al_head(args);
            const auto b = al_nth(int64_t{1}, args);
            const auto imm_b = al_eq(xa_air_v_op_tag(b), al_sym("imm-i"));
            const auto v = [&]() -> AlVal {
              if (al_truthy(imm_b)) {
                return a;
              } else if (al_eq(xa_air_v_op_tag(a), al_sym("imm-i"))) {
                return b;
              } else {
                return nullptr;
              }
            }();
            const auto av0 = al_if((al_is_null(v) || al_truthy(xa_air_opt_kb_tag_test_p(insts, i, v))), [&]() { return nullptr; }, [&]() { return xa_air_opt_kb_near_av(insts, i, v, valtbl, int64_t{6}); });
            const auto av = al_if(((!al_is_null(av0)) || al_is_null(v)), [&]() { return av0; }, [&]() { return xa_air_opt_kb_def_av(v, valtbl, blocks); });
            const auto k = [&]() -> AlVal {
              if (al_is_null(av)) {
                return nullptr;
              } else {
                return xa_air_opt_kb_opnd(
                  al_if(al_truthy(imm_b), [&]() { return b; }, [&]() { return a; }),
                  AlMap{}
                );
              }
            }();
            return ((!al_is_null(av)) &&
              (!(al_is_null(al_if(al_truthy(imm_b), [&]() { return xa_air_opt_kb_cmp(opstr, av, k); }, [&]() { return xa_air_opt_kb_cmp(opstr, k, av); })))));
          }();
        }
      );
    }
  );
}

/// True for the integer comparison opcodes xa-air-opt-kb-cmp decides (c2 is the opcode's third character).
[[nodiscard]] AlVal xa_air_opt_kb_cmp_op_p(auto opstr, int64_t c2) {
  return ((al_len(opstr) <= int64_t{5}) &&
    (al_at_c<0>(opstr) == int64_t{108}) &&
    ((c2 == int64_t{108}) ||
      (c2 == int64_t{103}) ||
      (c2 == int64_t{101}) ||
      (c2 == int64_t{110}) ||
      (c2 == int64_t{117})) &&
    (al_equal(opstr, "l.lt") ||
      al_equal(opstr, "l.le") ||
      al_equal(opstr, "l.gt") ||
      al_equal(opstr, "l.ge") ||
      al_equal(opstr, "l.eq") ||
      al_equal(opstr, "l.ne") ||
      al_equal(opstr, "l.ult") ||
      al_equal(opstr, "l.ule") ||
      al_equal(opstr, "l.ugt") ||
      al_equal(opstr, "l.uge")));
}

/// Scan of insts[i..n) accumulating flag bits: 1 for a reason to analyze (the length load of a constant string, so a
/// bounds check may fold; a link fed by another link, so a chain may fold; or a comparison its operands' local values
/// decide), 2 for an `h.case` or `h.catch.enter`, whose targets the RPO must follow.
[[nodiscard]] int64_t xa_air_opt_kb_scan_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto blocks, int64_t flags) {
  if (i >= n) {
    return flags;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_inst_op(ins);
    const auto opstr = al_if(al_is_str(op), [&]() { return op; }, [&]() { return al_str(op); });
    const auto c2 = al_if((al_len(opstr) >= int64_t{4}), [&]() { return al_at_c<2>(opstr); }, [&]() { return int64_t{0}; });
    if ((c2 == int64_t{99}) &&
      (((al_len(opstr) == int64_t{6}) && al_equal(opstr, "h.case")) ||
        al_equal(opstr, "h.catch.enter"))) {
      return xa_air_opt_kb_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        (flags | int64_t{2})
      );
    } else if (((flags & int64_t{1}) == int64_t{0}) &&
      (((c2 == int64_t{108}) &&
          al_equal(opstr, "l.load") &&
          al_truthy(xa_air_opt_kb_const_len_load_p(xa_air_inst_args(ins), valtbl, blocks))) ||
        (((c2 == int64_t{97}) || (c2 == int64_t{115})) &&
          al_truthy(xa_air_opt_kb_link_shape_p(opstr, xa_air_inst_args(ins))) &&
          al_truthy(xa_air_opt_kb_chain_p(insts, i, xa_air_inst_args(ins)))) ||
        al_truthy(xa_air_opt_r2_kb_mul_trig_p(opstr, c2, ins, valtbl, blocks)) ||
        (al_truthy(xa_air_opt_kb_cmp_op_p(opstr, c2)) &&
          al_truthy(xa_air_opt_kb_cmp_decided_p(opstr, insts, i, valtbl, blocks))))) {
      return xa_air_opt_kb_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        blocks,
        (flags | int64_t{1})
      );
    } else {
      return xa_air_opt_kb_scan_insts(insts, al_fx_add(i, int64_t{1}), n, valtbl, blocks, flags);
    }
  }
}

/// xa-air-opt-kb-scan-insts over blocks[b..nb).
[[nodiscard]] int64_t xa_air_opt_kb_scan(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto valtbl, int64_t flags) {
  if (b >= nb) {
    return flags;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_opt_kb_scan(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      valtbl,
      xa_air_opt_kb_scan_insts(insts, int64_t{0}, al_len(insts), valtbl, blocks, flags)
    );
  }
}

/// Counts uses and rewrites the live blocks of a walked function (wr = (av-m fold-m live-m cand)); returns the rebuilt
/// function, or fn itself when nothing changes. When a branch folded, the blocks it orphaned are pruned at once
/// (xa-air-opt-l-cfg-dce), so the result passes the AIR verifier with no catch handler left untargeted.
[[nodiscard]] AlVal xa_air_opt_kb_apply(auto fn, auto blocks, auto blkidx, auto valtbl, auto rpo, auto wr) {
  const auto live_m = al_nth(int64_t{2}, wr);
  const auto fold_m = al_nth(int64_t{1}, wr);
  const auto u0 = xa_air_opt_kb_count(rpo, blocks, live_m, fold_m, AlMap{});
  const auto uses = xa_air_opt_kb_sweep(al_reverse(rpo), blocks, live_m, fold_m, u0);
  const auto rw = xa_air_opt_kb_rw_blks(
    rpo,
    blocks,
    live_m,
    al_list(al_head(wr), fold_m, uses, blocks, valtbl),
    int64_t{0},
    AlMap{},
    nullptr
  );
  if (al_len(al_head(rw)) == int64_t{0}) {
    return fn;
  } else if (al_truthy(al_nth(int64_t{2}, rw))) {
    return xa_air_opt_l_cfg_dce(
      xa_air_opt_rebuild_fn_bi(
        fn,
        xa_air_opt_h_merge_blks(blocks, int64_t{0}, al_len(blocks), al_head(rw), nullptr),
        blkidx
      )
    );
  } else {
    return xa_air_opt_rebuild_fn_bi(
      fn,
      xa_air_opt_h_merge_blks(blocks, int64_t{0}, al_len(blocks), al_head(rw), nullptr),
      blkidx
    );
  }
}

/// AIR-L known-bits pass over one function (see the module header): folds the comparisons, constants and and/shift
/// chains its analysis decides and returns the rebuilt function, or fn itself when nothing changes. Functions with
/// neither a constant string nor a link chain are skipped, and the rewrite phase runs only when the walk saw a
/// candidate.
[[nodiscard]] AlVal xa_air_opt_kb_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto valtbl = xa_air_fn_valtbl(fn);
  const auto flags = al_if((nb == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return xa_air_opt_kb_scan(blocks, int64_t{0}, nb, valtbl, int64_t{0}); });
  if ((flags & int64_t{1}) == int64_t{0}) {
    return fn;
  } else {
    const auto blkidx = xa_air_fn_blkidx(fn);
    const auto rr = xa_air_opt_blks_rpo_opt(
      blocks,
      blkidx,
      al_or(
        ((flags & int64_t{2}) == int64_t{2}),
        [&]() -> AlVal {
          return xa_air_opt_has_handler_p(blocks, int64_t{0}, nb);
        }
      )
    );
    const auto rpo = al_head(rr);
    const auto rn = al_tail(rr);
    const auto back_m = xa_air_opt_kb_back(rpo, blocks, rn, blkidx, AlMap{});
    const auto spec_m = al_if(((flags & int64_t{2}) == int64_t{2}), [&]() { return xa_air_opt_kb_spec_scan(rpo, blocks, blkidx, AlMap{}); }, [&]() { return AlMap{}; });
    const auto wr = xa_air_opt_kb_walk(
      rpo,
      blocks,
      blkidx,
      rn,
      valtbl,
      AlMap{},
      AlMap{},
      AlMap{},
      spec_m,
      AlMap{},
      back_m,
      AlMap{},
      nullptr
    );
    if (al_is_null(al_nth(int64_t{3}, wr))) {
      return fn;
    } else {
      return xa_air_opt_kb_apply(fn, blocks, blkidx, valtbl, rpo, wr);
    }
  }
}

/// Self-test assertion: nil on pass, the check name on failure.
[[nodiscard]] AlVal xa_air_opt_kb_st_check(auto ok, auto name) {
  if (al_truthy(ok)) {
    return nullptr;
  } else {
    return name;
  }
}

/// Concrete AIR-L result of `op` ('and 'shl 'sar 'shr) with immediate k on word x, computed directly from the
/// definitions (mod 2^64 product, floor quotients, bitwise AND) as the reference for the abstract transfers.
[[nodiscard]] AlVal xa_air_opt_kb_st_conc(auto op, auto k, auto x) {
  if (al_eq(op, al_sym("and"))) {
    return xa_air_opt_kb_and(x, xa_air_opt_kb_wrap(k));
  } else if (al_eq(op, al_sym("shl"))) {
    return xa_air_opt_kb_wrap((x * xa_air_opt_kb_pow2(al_mod(k, int64_t{64}))));
  } else if (al_eq(op, al_sym("sar"))) {
    return al_div(x, xa_air_opt_kb_pow2(al_mod(k, int64_t{64})));
  } else {
    return al_div(xa_air_opt_kb_u64(x), xa_air_opt_kb_pow2(al_mod(k, int64_t{64})));
  }
}

/// Abstract transfer of `op` with immediate k over abstract value f (a bitfield).
[[nodiscard]] AlVal xa_air_opt_kb_st_abs(auto op, auto k, auto f) {
  if (al_eq(op, al_sym("and"))) {
    return xa_air_opt_kb_and_c(f, xa_air_opt_kb_wrap(k));
  } else if (al_eq(op, al_sym("shl"))) {
    return xa_air_opt_kb_shl_c(f, xa_air_opt_kb_shcount(k));
  } else if (al_eq(op, al_sym("sar"))) {
    return xa_air_opt_kb_sar_c(f, xa_air_opt_kb_shcount(k));
  } else {
    return xa_air_opt_kb_shr_c(f, xa_air_opt_kb_shcount(k));
  }
}

/// Folds a chain of (op . k) steps over the concrete word x and over its abstract value av; returns
/// (concrete . abstract), the abstract side nil once it is unknown (nil, or self-sourced: the result is checked by
/// mask and bounds only).
[[nodiscard]] AlVal xa_air_opt_kb_st_run(auto steps, auto x, auto av) {
  if (al_is_null(steps)) {
    return al_cons(x, av);
  } else {
    const auto st = al_head(steps);
    const auto cx = xa_air_opt_kb_st_conc(al_head(st), al_tail(st), x);
    const auto f = [&]() -> AlVal {
      if (al_is_null(av)) {
        return nullptr;
      } else if (al_is_null(al_head(av))) {
        return xa_air_opt_kb_bf("self", av);
      } else {
        return av;
      }
    }();
    const auto ax = al_if(al_is_null(f), [&]() { return nullptr; }, [&]() { return xa_air_opt_kb_st_abs(al_head(st), al_tail(st), f); });
    return xa_air_opt_kb_st_run(
      al_tail(steps),
      cx,
      al_if((al_is_pair(ax) && al_equal(al_head(ax), "self")), [&]() { return al_cons(nullptr, al_tail(ax)); }, [&]() { return ax; })
    );
  }
}

/// True when concrete word v is a member of abstract value av for source word x (named "x"): inside the bounds, no
/// bit outside the mask, and equal to the canonical shift-and-mask of x for a source "x" (or to the constant).
[[nodiscard]] AlVal xa_air_opt_kb_st_member_p(auto v, auto av, auto x) {
  const auto lo = xa_air_opt_kb_lo(av);
  const auto hi = xa_air_opt_kb_hi(av);
  const auto src = xa_air_opt_kb_src(av);
  const auto s = xa_air_opt_kb_s(av);
  const auto m = xa_air_opt_kb_m(av);
  return al_and(
    (al_is_null(lo) || (v >= lo)),
    [&]() -> AlVal {
      return al_and(
        (al_is_null(hi) || (v <= hi)),
        [&]() -> AlVal {
          return al_and(
            xa_air_opt_kb_sub_p(v, m),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                if (al_eq(src, al_sym("k"))) {
                  return (v == m);
                } else if (al_equal(src, "x")) {
                  return (v == xa_air_opt_kb_and(
                    al_if((s >= int64_t{0}), [&]() { return xa_air_opt_kb_sar(x, s); }, [&]() { return xa_air_opt_kb_shl(x, al_fx_sub(int64_t{0}, s)); }),
                    m
                  ));
                } else {
                  return true;
                }
              }();
            }
          );
        }
      );
    }
  );
}

/// Checks every chain over every word of xs against its abstract fold (see xa-air-opt-kb-st-xs); returns the
/// accumulated failing check names.
[[nodiscard]] AlVal xa_air_opt_kb_st_chains(auto chains, auto xs, auto ranged, auto acc) {
  if (al_is_null(chains)) {
    return acc;
  } else {
    return xa_air_opt_kb_st_chains(
      al_tail(chains),
      xs,
      ranged,
      xa_air_opt_kb_st_xs(al_head(chains), xs, ranged, acc)
    );
  }
}

/// Checks one chain over the words xs (when ranged, the start value also bounds x to [0, 4095]).
[[nodiscard]] AlVal xa_air_opt_kb_st_xs(auto chain, auto xs, auto ranged, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto x = al_head(xs);
    const auto use = ((!al_truthy(ranged)) || ((x >= int64_t{0}) && (x <= int64_t{4095})));
    const auto av0 = al_if(al_truthy(ranged), [&]() { return al_list("x", int64_t{0}, int64_t{4095}, int64_t{0}, int64_t{4095}); }, [&]() { return al_list("x", int64_t{0}, int64_t{-1}, nullptr, nullptr); });
    const auto r = al_if(al_truthy(use), [&]() { return xa_air_opt_kb_st_run(chain, x, av0); }, [&]() { return nullptr; });
    const auto ok = al_or(
      (!al_truthy(use)),
      [&]() -> AlVal {
        return al_or(
          al_is_null(al_tail(r)),
          [&]() -> AlVal {
            return xa_air_opt_kb_st_member_p(al_head(r), al_tail(r), x);
          }
        );
      }
    );
    return xa_air_opt_kb_st_xs(
      chain,
      al_tail(xs),
      ranged,
      al_if(al_truthy(ok), [&]() { return acc; }, [&]() { return al_cons(al_cat("kb-transfer ", al_format_sexp(chain), " x=", al_str(x)), acc); })
    );
  }
}

/// Chains of and/shift steps (constant masks and counts, counts reduced mod 64) used by the transfer self-test.
[[nodiscard]] AlVal xa_air_opt_kb_st_chain_list() {
  return al_list(
    al_list(
      al_cons(al_sym("and"), int64_t{32760}),
      al_cons(al_sym("sar"), int64_t{3}),
      al_cons(al_sym("sar"), int64_t{6}),
      al_cons(al_sym("shl"), int64_t{3}),
      al_cons(al_sym("and"), int64_t{120}),
      al_cons(al_sym("sar"), int64_t{3})
    ),
    al_list(
      al_cons(al_sym("sar"), int64_t{3}),
      al_cons(al_sym("sar"), int64_t{12}),
      al_cons(al_sym("shl"), int64_t{3}),
      al_cons(al_sym("and"), int64_t{504})
    ),
    al_list(
      al_cons(al_sym("and"), int64_t{2040}),
      al_cons(al_sym("shl"), int64_t{4}),
      al_cons(al_sym("shl"), int64_t{1}),
      al_cons(al_sym("sar"), int64_t{3})
    ),
    al_list(al_cons(al_sym("shl"), int64_t{61}), al_cons(al_sym("sar"), int64_t{61})),
    al_list(al_cons(al_sym("shl"), int64_t{60}), al_cons(al_sym("sar"), int64_t{63})),
    al_list(al_cons(al_sym("shl"), int64_t{3}), al_cons(al_sym("sar"), int64_t{3})),
    al_list(al_cons(al_sym("sar"), int64_t{3}), al_cons(al_sym("shl"), int64_t{3})),
    al_list(
      al_cons(al_sym("and"), int64_t{-8}),
      al_cons(al_sym("sar"), int64_t{3}),
      al_cons(al_sym("shl"), int64_t{64})
    ),
    al_list(al_cons(al_sym("shr"), int64_t{1}), al_cons(al_sym("sar"), int64_t{62})),
    al_list(
      al_cons(al_sym("sar"), int64_t{63}),
      al_cons(al_sym("shr"), int64_t{60}),
      al_cons(al_sym("and"), int64_t{15})
    ),
    al_list(
      al_cons(al_sym("and"), int64_t{-9223372036854775807LL-1}),
      al_cons(al_sym("sar"), int64_t{59}),
      al_cons(al_sym("shl"), int64_t{2})
    ),
    al_list(
      al_cons(al_sym("shl"), int64_t{32}),
      al_cons(al_sym("sar"), int64_t{32}),
      al_cons(al_sym("and"), int64_t{4294967295LL})
    ),
    al_list(
      al_cons(al_sym("shr"), int64_t{4}),
      al_cons(al_sym("shl"), int64_t{8}),
      al_cons(al_sym("sar"), int64_t{2}),
      al_cons(al_sym("shr"), int64_t{1})
    ),
    al_list(
      al_cons(al_sym("and"), int64_t{1152921504606846975LL}),
      al_cons(al_sym("shl"), int64_t{3}),
      al_cons(al_sym("sar"), int64_t{1})
    ),
    al_list(
      al_cons(al_sym("sar"), int64_t{127}),
      al_cons(al_sym("shl"), int64_t{-1}),
      al_cons(al_sym("shr"), int64_t{65})
    ),
    al_list(
      al_cons(al_sym("and"), int64_t{255}),
      al_cons(al_sym("shl"), int64_t{56}),
      al_cons(al_sym("sar"), int64_t{56})
    ),
    al_list(
      al_cons(al_sym("and"), int64_t{4095}),
      al_cons(al_sym("shr"), int64_t{5}),
      al_cons(al_sym("shl"), int64_t{58}),
      al_cons(al_sym("sar"), int64_t{60})
    )
  );
}

/// Words, including sign and fixnum boundaries, fed to every self-test chain.
[[nodiscard]] AlVal xa_air_opt_kb_st_words() {
  return al_list(
    int64_t{0},
    int64_t{1},
    int64_t{-1},
    int64_t{7},
    int64_t{8},
    int64_t{-8},
    int64_t{9},
    int64_t{255},
    int64_t{256},
    int64_t{4095},
    int64_t{4096},
    int64_t{-4096},
    int64_t{2147483647},
    int64_t{-2147483648},
    int64_t{576460752303423488LL},
    int64_t{1152921504606846975LL},
    int64_t{-1152921504606846976LL},
    int64_t{4611686018427387904LL},
    int64_t{-9223372036854775807LL-1},
    int64_t{9223372036854775807LL},
    int64_t{81985529216486895LL},
    int64_t{-81985529216486895LL},
    int64_t{3000},
    int64_t{1234}
  );
}

/// AIR-L fixtures: a masked read of a 16-byte constant table (folds), the same read able to reach the length
/// (stays), a tagged `(fxshr (fxand x 4095) 6)` chain (two instructions), and a raw `(x << 61) >>a 61` sign
/// extension (no exact form, left unchanged).
[[nodiscard]] AlVal xa_air_opt_kb_st_src() {
  return al_cat("(air-module kb_st (data kbs string \"0123456789abcdef\")\n", "  (func kb_bce ((x val (fix))) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val (fix)))\n", "      (= (s val) (h.const (data kbs)) (facts (kind string)) (attr slen 16))\n", "      (= (w i64) (l.val.bits x))\n", "      (= (m i64) (l.and w (i 120)))\n", "      (= (mv val) (l.fix.word m) (attr tag0 t))\n", "      (= (i i64) (l.sar m (i 3)))\n", "      (= (n i64) (l.load (type i64) s (i 6)))\n", "      (= (c b1) (l.ult i n))\n", "      (br c ok slow))\n", "    (block ok ()\n", "      (= (b i8) (l.loadx (type i8) s i (i 1) (i 14)))\n", "      (= (z i64) (l.zext (type i64) b))\n", "      (= (t3 i64) (l.shl z (i 3)))\n", "      (= (r val) (l.fix.word t3) (attr tag0 t))\n", "      (jump done r))\n", "    (block slow ()\n", "      (attrs cold)\n", "      (= (q val) (call.rt (sym rt_b_char_code_at) s mv))\n", "      (jump done q))\n", "    (block done ((v val))\n", "      (ret v)))\n", xa_air_opt_kb_st_src2());
}

/// Second half of the fixture module: the reachable-length read, the tagged chain and the raw sign extension.
[[nodiscard]] AlVal xa_air_opt_kb_st_src2() {
  return al_cat("  (func kb_edge ((x val (fix))) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val (fix)))\n", "      (= (s val) (h.const (data kbs)) (facts (kind string)) (attr slen 16))\n", "      (= (w i64) (l.val.bits x))\n", "      (= (m i64) (l.and w (i 128)))\n", "      (= (mv val) (l.fix.word m) (attr tag0 t))\n", "      (= (i i64) (l.sar m (i 3)))\n", "      (= (n i64) (l.load (type i64) s (i 6)))\n", "      (= (c b1) (l.ult i n))\n", "      (br c ok slow))\n", "    (block ok ()\n", "      (= (b i8) (l.loadx (type i8) s i (i 1) (i 14)))\n", "      (= (z i64) (l.zext (type i64) b))\n", "      (= (t3 i64) (l.shl z (i 3)))\n", "      (= (r val) (l.fix.word t3) (attr tag0 t))\n", "      (jump done r))\n", "    (block slow ()\n", "      (attrs cold)\n", "      (= (q val) (call.rt (sym rt_b_char_code_at) s mv))\n", "      (jump done q))\n", "    (block done ((v val))\n", "      (ret v)))\n", "  (func kb_chain ((x val (fix))) -> (val)\n", "    (block entry ((x val (fix)))\n", "      (= (w i64) (l.val.bits x))\n", "      (= (a i64) (l.and w (i 32760)))\n", "      (= (u i64) (l.sar a (i 3)))\n", "      (= (s6 i64) (l.sar u (i 6)))\n", "      (= (t3 i64) (l.shl s6 (i 3)))\n", "      (= (r val) (l.fix.word t3) (attr tag0 t))\n", "      (ret r)))\n", "  (func kb_sext ((x i64)) -> (i64)\n", "    (block entry ((x i64))\n", "      (= (h i64) (l.shl x (i 61)))\n", "      (= (g i64) (l.sar h (i 61)))\n", "      (= (k i64) (l.and g (i 255)))\n", "      (ret k)))\n", xa_air_opt_kb_st_src3());
}

/// Review fixtures: joins of different masks of one source (a select and a block parameter), a block whose only live
/// entry is a back edge, an `h.case` target ahead of its `h.case`, a folded branch whose dead arm still reaches a
/// join, and a right shift feeding an untagged `l.fix.word`.
[[nodiscard]] AlVal xa_air_opt_kb_st_src3() {
  return al_cat("  (func kb_sel ((x i64) (cond b1)) -> (i64)\n", "    (block entry ((x i64) (cond b1))\n", "      (= (a i64) (l.and x (i 15)))\n", "      (= (b i64) (l.and x (i 240)))\n", "      (= (p i64) (l.select cond a b))\n", "      (= (s1 i64) (l.sar p (i 2)))\n", "      (= (s2 i64) (l.sar s1 (i 2)))\n", "      (= (r i64) (l.and s2 (i 15)))\n", "      (ret r)))\n", "  (func kb_join ((x i64) (cond b1)) -> (i64)\n", "    (block entry ((x i64) (cond b1))\n", "      (br cond lt rt))\n", "    (block lt ()\n", "      (= (a i64) (l.and x (i 15)))\n", "      (jump jn a))\n", "    (block rt ()\n", "      (= (b i64) (l.and x (i 240)))\n", "      (jump jn b))\n", "    (block jn ((p i64))\n", "      (= (s1 i64) (l.sar p (i 2)))\n", "      (= (s2 i64) (l.sar s1 (i 2)))\n", "      (= (r i64) (l.and s2 (i 15)))\n", "      (ret r)))\n", "  (func kb_irr ((x i64) (flag b1) (flag2 b1)) -> (i64)\n", "    (attrs (effects div))\n", "    (block entry ((x i64) (flag b1) (flag2 b1))\n", "      (= (m i64) (l.and x (i 15)))\n", "      (= (c b1) (l.gt m (i 15)))\n", "      (br c (bb1 (i 0)) bb2))\n", "    (block bb1 ((v i64))\n", "      (br flag2 bb2 (join v)))\n", "    (block bb2 ()\n", "      (br flag (join (i 0)) (bb1 (i 999))))\n", "    (block join ((p i64))\n", "      (= (is0 b1) (l.eq p (i 0)))\n", "      (= (res i64) (l.select is0 (i 111) (i 222)))\n", "      (ret res)))\n", xa_air_opt_kb_st_src4());
}

/// Remaining review fixtures, then the 105-link chain whose mask leaves the fixnum range and the module end.
[[nodiscard]] AlVal xa_air_opt_kb_st_src4() {
  return al_cat("  (func kb_hcase ((x i64) (y val) (flag b1)) -> (i64)\n", "    (attrs (effects trap div))\n", "    (block entry ((x i64) (y val) (flag b1))\n", "      (= (m i64) (l.and x (i 15)))\n", "      (= (c b1) (l.gt m (i 15)))\n", "      (br c dead_b (arm_blk (i 0))))\n", "    (block dead_b ()\n", "      (ret (i 0)))\n", "    (block arm_blk ((v i64))\n", "      (= (is0 b1) (l.eq v (i 0)))\n", "      (= (res i64) (l.select is0 (i 111) (i 222)))\n", "      (br flag case_blk (done res)))\n", "    (block case_blk ()\n", "      (= (rc val) (h.case y ((1 (arm_blk (i 999)))) (default (arm_blk (i 888)))))\n", "      (ret (i 777)))\n", "    (block done ((rv i64))\n", "      (ret rv)))\n", "  (func kb_dom ((x i64) (flag b1)) -> (i64)\n", "    (block entry ((x i64) (flag b1))\n", "      (= (m i64) (l.and x (i 15)))\n", "      (= (c b1) (l.gt m (i 15)))\n", "      (br flag s1 s2))\n", "    (block s1 ()\n", "      (= (u1 i64) (l.add x (i 3)))\n", "      (jump mid u1))\n", "    (block s2 ()\n", "      (= (u2 i64) (l.add x (i 5)))\n", "      (jump mid u2))\n", "    (block mid ((u i64))\n", "      (br c dead_arm live_arm))\n", "    (block dead_arm ()\n", "      (jump join u))\n", "    (block live_arm ()\n", "      (= (loc i64) (l.add u (i 1)))\n", "      (= (a i64) (l.and loc (i 255)))\n", "      (jump join a))\n", "    (block join ((p i64))\n", "      (= (q1 i64) (l.sar p (i 1)))\n", "      (= (q2 i64) (l.sar q1 (i 1)))\n", "      (= (r i64) (l.shl q2 (i 1)))\n", "      (ret r)))\n", "  (func kb_fixw ((x i64)) -> (val)\n", "    (block entry ((x i64))\n", "      (= (s1 i64) (l.shl x (i 6)))\n", "      (= (s2 i64) (l.sar s1 (i 3)))\n", "      (= (v val) (l.fix.word s2))\n", "      (ret v)))\n", "  (func kb_long ((x i64)) -> (i64)\n", "    (block entry ((x i64))\n", "      (= (a0 i64) (l.and x (i -9223372036854775808)))\n", xa_air_opt_kb_st_long_links(int64_t{1}, int64_t{105}, ""), "      (ret a104)))\n", ")\n");
}

/// Text of the chain links a<i>..a<n-1>, each masking its predecessor by -2^63, appended to acc.
[[nodiscard]] AlVal xa_air_opt_kb_st_long_links(int64_t i, int64_t n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_opt_kb_st_long_links(
      al_fx_add(i, int64_t{1}),
      n,
      al_cat(acc, "      (= (a", al_str(i), " i64) (l.and a", al_str(al_fx_sub(i, int64_t{1})), " (i -9223372036854775808)))\n")
    );
  }
}

/// Number of instructions with opcode op in a function's blocks b..nb-1.
[[nodiscard]] int64_t xa_air_opt_kb_st_count_op(auto blocks, int64_t b, int64_t nb, auto op, int64_t acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_opt_kb_st_count_op(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      op,
      al_fx_add(acc, xa_air_opt_kb_st_count_insts(insts, int64_t{0}, al_len(insts), op, int64_t{0}))
    );
  }
}

/// Number of instructions with opcode op in insts[i..n).
[[nodiscard]] int64_t xa_air_opt_kb_st_count_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto op, int64_t acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_opt_kb_st_count_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      op,
      al_if(al_equal(al_str(xa_air_inst_op(al_vec_ref(insts, i))), op), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Number of `op` instructions in function fname of module m (-1 when it is missing).
[[nodiscard]] int64_t xa_air_opt_kb_st_ops(auto m, auto fname, auto op) {
  const auto fn = xa_air_opt_licm_st_find_fn(m, fname);
  if (al_is_null(fn)) {
    return int64_t{-1};
  } else {
    const auto bs = xa_air_fn_blocks(fn);
    return xa_air_opt_kb_st_count_op(bs, int64_t{0}, al_len(bs), op, int64_t{0});
  }
}

/// Module m with xa-air-opt-kb-fn applied to every function, as the first AIR-L pass leaves it.
[[nodiscard]] AlVal xa_air_opt_kb_st_kb_mod(auto m) {
  return xa_air_mk_mod(
    xa_air_mod_name(m),
    xa_air_mod_data(m),
    xa_air_opt_kb_st_kb_fns(xa_air_mod_funcs(m), nullptr),
    xa_air_mod_attrs(m)
  );
}

/// xa-air-opt-kb-fn over a function list.
[[nodiscard]] AlVal xa_air_opt_kb_st_kb_fns(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_kb_st_kb_fns(al_tail(fns), al_cons(xa_air_opt_kb_fn(al_head(fns)), acc));
  }
}

/// Defining instruction of SSA value dn in function fname of module m, or nil.
[[nodiscard]] AlVal xa_air_opt_kb_st_def(auto m, auto fname, auto dn) {
  const auto fn = xa_air_opt_licm_st_find_fn(m, fname);
  if (al_is_null(fn)) {
    return nullptr;
  } else {
    return xa_air_opt_l_kgf_def(dn, xa_air_fn_valtbl(fn), xa_air_fn_blocks(fn));
  }
}

/// True when the instruction defining dn in function fname reads only immediates (a comparison folded to a constant).
[[nodiscard]] AlVal xa_air_opt_kb_st_folded_p(auto m, auto fname, auto dn) {
  const auto ins = xa_air_opt_kb_st_def(m, fname, dn);
  const auto args = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
  return (al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    (!(al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")))) &&
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")))));
}

/// True when an instruction of the block named bname in function fname reads SSA value vname.
[[nodiscard]] AlVal xa_air_opt_kb_st_blk_reads_p(auto m, auto fname, auto bname, auto vname) {
  const auto fn = xa_air_opt_licm_st_find_fn(m, fname);
  return al_and(
    (!al_is_null(fn)),
    [&]() -> AlVal {
      return xa_air_opt_kb_st_blks_read_p(xa_air_fn_blocks(fn), int64_t{0}, bname, vname);
    }
  );
}

/// xa-air-opt-kb-st-blk-reads-p over blocks[b..].
[[nodiscard]] AlVal xa_air_opt_kb_st_blks_read_p(std::vector<AlVal> blocks, int64_t b, auto bname, auto vname) {
  if (b >= al_len(blocks)) {
    return nullptr;
  } else if (al_equal(xa_air_blk_name(al_vec_ref(blocks, b)), bname)) {
    return xa_air_opt_kb_st_insts_read_p(
      xa_air_blk_insts(al_vec_ref(blocks, b)),
      int64_t{0},
      vname
    );
  } else {
    return xa_air_opt_kb_st_blks_read_p(blocks, al_fx_add(b, int64_t{1}), bname, vname);
  }
}

/// True when some instruction of insts[i..] has the operand `(var vname)`.
[[nodiscard]] AlVal xa_air_opt_kb_st_insts_read_p(std::vector<AlVal> insts, int64_t i, auto vname) {
  if (i >= al_len(insts)) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_kb_st_has_var_p(xa_air_inst_args(al_vec_ref(insts, i)), vname))) {
    return true;
  } else {
    return xa_air_opt_kb_st_insts_read_p(insts, al_fx_add(i, int64_t{1}), vname);
  }
}

/// True when the operand list args holds `(var vname)`.
[[nodiscard]] AlVal xa_air_opt_kb_st_has_var_p(auto args, auto vname) {
  if (al_is_null(args)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(args)), vname)) {
    return true;
  } else {
    return xa_air_opt_kb_st_has_var_p(al_tail(args), vname);
  }
}

/// Checks from the soundness review on the fixture module m0, its kb-only rewrite mk and its full AIR-L
/// optimization m: joins of different masks keep their select or branch, back-edge and `h.case` targets are not
/// folded, the kb-only module verifies (SSA dominance, no orphaned handler), no `tag0` is invented, an out-of-range
/// mask is never emitted, and tagged plans keep an R1 fixnum witness.
[[nodiscard]] AlVal xa_air_opt_kb_st_review_checks(auto m0, auto mk, auto m) {
  const auto long0 = xa_air_opt_licm_st_find_fn(m0, "kb_long");
  const auto fw = xa_air_opt_kb_st_def(mk, "kb_fixw", "v");
  const auto am = al_put(AlMap{}, "w", al_list(nullptr, int64_t{0}, int64_t{-8}, nullptr, nullptr));
  const auto am6 = al_put(AlMap{}, "w", al_list(nullptr, int64_t{0}, int64_t{-512}, nullptr, nullptr));
  return al_list(
    xa_air_opt_kb_st_check(
      (!al_is_null(al_head(xa_air_verify_mod(mk)))),
      "kb-verify-after-kb"
    ),
    xa_air_opt_kb_st_check(
      (xa_air_opt_kb_st_ops(m, "kb_sel", "l.select") >= int64_t{1}),
      "kb-select-join-kept"
    ),
    xa_air_opt_kb_st_check(
      (!(al_truthy(xa_air_opt_kb_st_blk_reads_p(mk, "kb_join", "jn", "x")))),
      "kb-param-join-kept"
    ),
    xa_air_opt_kb_st_check(
      (!(al_truthy(xa_air_opt_kb_st_folded_p(mk, "kb_irr", "is0")))),
      "kb-back-edge-target-live"
    ),
    xa_air_opt_kb_st_check(
      (!(al_truthy(xa_air_opt_kb_st_folded_p(mk, "kb_hcase", "is0")))),
      "kb-hcase-target-prescan"
    ),
    xa_air_opt_kb_st_check(
      ((!al_is_null(fw)) && (!(al_truthy(xa_air_opt_tags_has_p(xa_air_inst_attrs(fw), "tag0"))))),
      "kb-no-invented-tag0"
    ),
    xa_air_opt_kb_st_check(
      ((!al_is_null(long0)) && al_eq(xa_air_opt_kb_fn(long0), long0)),
      "kb-no-nonfixnum-mask"
    ),
    xa_air_opt_kb_st_check(
      al_eq(al_nth(int64_t{1}, xa_air_opt_kb_plan(
        al_list("w", int64_t{3}, int64_t{-64}, nullptr, nullptr),
        am6,
        nullptr
      )), al_sym("sar-and")),
      "kb-tagged-sar-keeps-mask"
    ),
    xa_air_opt_kb_st_check(
      al_eq(al_nth(int64_t{1}, xa_air_opt_kb_plan(
        al_list("w", int64_t{-2}, int64_t{-32}, nullptr, nullptr),
        am,
        nullptr
      )), al_sym("shl-and")),
      "kb-tagged-short-shl-keeps-mask"
    ),
    xa_air_opt_kb_st_check(
      al_eq(al_nth(int64_t{1}, xa_air_opt_kb_plan(al_list("w", int64_t{0}, int64_t{-8}, nullptr, nullptr), am, nullptr)), al_sym("and")),
      "kb-tagged-copy-needs-val-bits"
    ),
    xa_air_opt_kb_st_check(
      al_eq(al_nth(int64_t{1}, xa_air_opt_kb_plan(al_list("w", int64_t{0}, int64_t{-8}, nullptr, nullptr), am, true)), al_sym("copy")),
      "kb-tagged-copy-of-val-bits"
    ),
    xa_air_opt_kb_st_check(
      al_eq(al_nth(int64_t{1}, xa_air_opt_kb_plan(
        al_list("w", int64_t{-3}, int64_t{-64}, nullptr, nullptr),
        am,
        nullptr
      )), al_sym("shl")),
      "kb-tagged-shl3-witness"
    ),
    xa_air_opt_kb_st_check(
      al_is_null(xa_air_opt_kb_plan(
        al_list("w", int64_t{1}, int64_t{-9223372036854775807LL-1}, nullptr, nullptr),
        am,
        nullptr
      )),
      "kb-plan-rejects-nonfixnum"
    )
  );
}

/// Known-bits self-test: abstract transfers agree with concrete words on every chain, the fixture module optimizes
/// to the expected shapes, and both the fixture and the optimized module pass the AIR verifier; also runs the f64 and
/// non-imm32 constant CSE self-tests. Returns the failing check names.
[[nodiscard]] AlVal xa_air_opt_kb_selftest() {
  return al_append(xa_air_opt_kb_selftest_core(), al_append(xa_air_opt_kb_f64_selftest(), xa_air_opt_ci64_selftest()));
}

/// Known-bits fixture checks of xa-air-opt-kb-selftest (transfer agreement, fixture rewrites, review checks).
[[nodiscard]] AlVal xa_air_opt_kb_selftest_core() {
  const auto tr = xa_air_opt_kb_st_chains(
    xa_air_opt_kb_st_chain_list(),
    xa_air_opt_kb_st_words(),
    nullptr,
    xa_air_opt_kb_st_chains(
      xa_air_opt_kb_st_chain_list(),
      xa_air_opt_kb_st_words(),
      true,
      nullptr
    )
  );
  const auto pr = xa_air_parse_str(xa_air_opt_kb_st_src());
  if (al_truthy(xa_air_err_p(pr))) {
    return al_cons("kb-parse", tr);
  } else {
    const auto m0 = al_tail(pr);
    const auto or1 = xa_air_opt_l_mod(m0);
    const auto m = al_if(al_truthy(xa_air_err_p(or1)), [&]() { return nullptr; }, [&]() { return al_tail(or1); });
    const auto mk = xa_air_opt_kb_st_kb_mod(m0);
    const auto sext0 = xa_air_opt_licm_st_find_fn(m0, "kb_sext");
    if (al_is_null(m)) {
      return al_cons("kb-opt", tr);
    } else {
      return xa_air_opt_licm_st_fails(
        al_append(al_append(tr, al_list(
          xa_air_opt_kb_st_check(
            (!al_is_null(al_head(xa_air_verify_mod(m0)))),
            "kb-fixture-verify"
          ),
          xa_air_opt_kb_st_check((!al_is_null(al_head(xa_air_verify_mod(m)))), "kb-out-verify"),
          xa_air_opt_kb_st_check(
            (xa_air_opt_kb_st_ops(m, "kb_bce", "l.ult") == int64_t{0}),
            "kb-bce-folds"
          ),
          xa_air_opt_kb_st_check(
            (xa_air_opt_kb_st_ops(m, "kb_bce", "call.rt") == int64_t{0}),
            "kb-bce-cold-gone"
          ),
          xa_air_opt_kb_st_check(
            (xa_air_opt_kb_st_ops(m, "kb_edge", "l.ult") == int64_t{1}),
            "kb-edge-check-stays"
          ),
          xa_air_opt_kb_st_check(
            (xa_air_opt_kb_st_ops(m, "kb_edge", "call.rt") == int64_t{1}),
            "kb-edge-cold-stays"
          ),
          xa_air_opt_kb_st_check(
            ((xa_air_opt_kb_st_ops(m, "kb_chain", "l.sar") == int64_t{1}) &&
              (xa_air_opt_kb_st_ops(m, "kb_chain", "l.and") == int64_t{1}) &&
              (xa_air_opt_kb_st_ops(m, "kb_chain", "l.shl") == int64_t{0})),
            "kb-chain-two-ops"
          ),
          xa_air_opt_kb_st_check(
            ((!al_is_null(sext0)) && al_eq(xa_air_opt_kb_fn(sext0), sext0)),
            "kb-sext-unchanged"
          )
        )), xa_air_opt_kb_st_review_checks(m0, mk, m)),
        nullptr
      );
    }
  }
}

/// Bitwise XOR of two signed 64-bit integers using BigInt-safe 64-bit two's-complement wrap.
[[nodiscard]] AlVal xa_air_opt_l_xor64(auto a, auto b) {
  if (al_truthy(xa_air_l_fixnum_fits(a)) && al_truthy(xa_air_l_fixnum_fits(b))) {
    return (a ^ b);
  } else {
    return xa_air_opt_kb_wrap((xa_air_opt_kb_or(a, b) - xa_air_opt_kb_and(a, b)));
  }
}

/// Evaluates 64-bit bitwise/shift constant folds for operands outside 61-bit fixnums (or shifts > 60).
[[nodiscard]] AlVal xa_air_opt_l_eval_bin64(auto opstr, auto a, auto b) {
  if (!(al_truthy(xa_air_opt_kb_word_p(a)) && al_truthy(xa_air_opt_kb_word_p(b)))) {
    return nullptr;
  } else if (al_equal(opstr, "l.and")) {
    return al_cons(true, xa_air_opt_kb_and(a, b));
  } else if (al_equal(opstr, "l.or")) {
    return al_cons(true, xa_air_opt_kb_or(a, b));
  } else if (al_equal(opstr, "l.xor")) {
    return al_cons(true, xa_air_opt_l_xor64(a, b));
  } else if (al_equal(opstr, "l.shl")) {
    return al_cons(true, xa_air_opt_kb_shl(a, xa_air_opt_kb_shcount(b)));
  } else if (al_equal(opstr, "l.shr")) {
    return al_cons(true, xa_air_opt_kb_shr(a, xa_air_opt_kb_shcount(b)));
  } else if (al_equal(opstr, "l.sar")) {
    return al_cons(true, xa_air_opt_kb_sar(a, xa_air_opt_kb_shcount(b)));
  } else {
    return xa_air_opt_r2_eval_bin64_arith(opstr, a, b);
  }
}

/// Records extra defining shapes (`not`, `shl1`, `shr`, `sar`, `or`, `or-imm`, `and-imm`, `xor-imm`) into `def-m`.
[[nodiscard]] AlVal xa_air_opt_l_sr_record_bit_def(auto def_m, auto d0, auto opstr, auto a0, auto a1, auto ca, auto cb, auto valtbl) {
  if (al_equal(opstr, "l.shl") &&
    (!al_is_null(ca)) &&
    (al_tail(ca) == int64_t{1}) &&
    al_eq(xa_air_v_op_tag(a1), al_sym("var"))) {
    return al_put(def_m, d0, al_list(al_sym("shl1"), a1));
  } else if ((al_equal(opstr, "l.shl") || al_equal(opstr, "l.shr") || al_equal(opstr, "l.sar")) &&
    (!al_is_null(cb)) &&
    al_truthy(xa_air_opt_kb_word_p(al_tail(cb))) &&
    al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
    al_equal(al_str(xa_air_v_op_type(a0, valtbl)), "i64")) {
    return al_put(def_m, d0, al_list(
      [&]() -> AlVal {
        if (al_equal(opstr, "l.shl")) {
          return al_sym("shl");
        } else if (al_equal(opstr, "l.shr")) {
          return al_sym("shr");
        } else {
          return al_sym("sar");
        }
      }(),
      a0,
      xa_air_opt_kb_shcount(al_tail(cb))
    ));
  } else if (al_equal(opstr, "l.xor") &&
    al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
    (!al_is_null(cb)) &&
    (al_tail(cb) == int64_t{-1})) {
    return al_put(def_m, d0, al_list(al_sym("not"), a0));
  } else if (al_equal(opstr, "l.xor") &&
    al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
    (!al_is_null(ca)) &&
    (al_tail(ca) == int64_t{-1})) {
    return al_put(def_m, d0, al_list(al_sym("not"), a1));
  } else if ((al_equal(opstr, "l.or") || al_equal(opstr, "l.and") || al_equal(opstr, "l.xor")) &&
    al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
    (!al_is_null(cb)) &&
    al_truthy(xa_air_opt_kb_word_p(al_tail(cb))) &&
    al_equal(al_str(xa_air_v_op_type(a0, valtbl)), "i64")) {
    return al_put(def_m, d0, al_list(
      [&]() -> AlVal {
        if (al_equal(opstr, "l.or")) {
          return al_sym("or-imm");
        } else if (al_equal(opstr, "l.and")) {
          return al_sym("and-imm");
        } else {
          return al_sym("xor-imm");
        }
      }(),
      a0,
      al_tail(cb)
    ));
  } else if ((al_equal(opstr, "l.or") || al_equal(opstr, "l.and") || al_equal(opstr, "l.xor")) &&
    al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
    (!al_is_null(ca)) &&
    al_truthy(xa_air_opt_kb_word_p(al_tail(ca))) &&
    al_equal(al_str(xa_air_v_op_type(a1, valtbl)), "i64")) {
    return al_put(def_m, d0, al_list(
      [&]() -> AlVal {
        if (al_equal(opstr, "l.or")) {
          return al_sym("or-imm");
        } else if (al_equal(opstr, "l.and")) {
          return al_sym("and-imm");
        } else {
          return al_sym("xor-imm");
        }
      }(),
      a1,
      al_tail(ca)
    ));
  } else if (al_equal(opstr, "l.or") &&
    al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
    al_equal(al_str(xa_air_v_op_type(a0, valtbl)), "i64") &&
    al_equal(al_str(xa_air_v_op_type(a1, valtbl)), "i64")) {
    return al_put(def_m, d0, al_list(al_sym("or"), a0, a1));
  } else {
    return xa_air_opt_r2_rec_mul_def(def_m, d0, opstr, a0, a1, ca, cb, valtbl);
  }
}

/// Matches associative constant folds for `l.or`/`l.and`/`l.xor`, chained constant shifts, and `(a | b) & mask`
/// where `b` has no bits in `mask`. Returns `(kind opnd val)` with kind in `'const`, `'copy`, or `'bin`, else nil.
[[nodiscard]] AlVal xa_air_opt_l_match_bit_reassoc(auto opstr, auto a0, auto a1, auto ca, auto cb, auto def_m, auto tag0_m) {
  const auto var_first = al_and(
    al_eq(xa_air_v_op_tag(a0), al_sym("var")),
    [&]() -> AlVal {
      return al_and((!al_is_null(cb)), [&]() -> AlVal { return xa_air_opt_kb_word_p(al_tail(cb)); });
    }
  );
  const auto var_second = al_and(
    (!al_truthy(var_first)),
    [&]() -> AlVal {
      return al_and(
        al_eq(xa_air_v_op_tag(a1), al_sym("var")),
        [&]() -> AlVal {
          return al_and((!al_is_null(ca)), [&]() -> AlVal { return xa_air_opt_kb_word_p(al_tail(ca)); });
        }
      );
    }
  );
  const auto vop = [&]() -> AlVal {
    if (al_truthy(var_first)) {
      return a0;
    } else if (al_truthy(var_second)) {
      return a1;
    } else {
      return nullptr;
    }
  }();
  const auto k2 = [&]() -> AlVal {
    if (al_truthy(var_first)) {
      return al_tail(cb);
    } else if (al_truthy(var_second)) {
      return al_tail(ca);
    } else {
      return nullptr;
    }
  }();
  const auto dv = al_if(al_is_null(vop), [&]() { return nullptr; }, [&]() { return al_get(def_m, xa_air_v_op_arg1(vop)); });
  if (al_is_null(dv)) {
    return nullptr;
  } else if (al_equal(opstr, "l.or") && al_eq(al_head(dv), al_sym("or-imm"))) {
    const auto c = xa_air_opt_kb_or(al_nth(int64_t{2}, dv), k2);
    if (c == int64_t{-1}) {
      return al_list(al_sym("const"), nullptr, int64_t{-1});
    } else if (c == int64_t{0}) {
      return al_list(al_sym("copy"), al_nth(int64_t{1}, dv), int64_t{0});
    } else {
      return al_list(al_sym("bin"), al_nth(int64_t{1}, dv), c);
    }
  } else if (al_equal(opstr, "l.and") && al_eq(al_head(dv), al_sym("and-imm"))) {
    const auto c = xa_air_opt_kb_and(al_nth(int64_t{2}, dv), k2);
    if (c == int64_t{0}) {
      return al_list(al_sym("const"), nullptr, int64_t{0});
    } else if (c == int64_t{-1}) {
      return al_list(al_sym("copy"), al_nth(int64_t{1}, dv), int64_t{0});
    } else {
      return al_list(al_sym("bin"), al_nth(int64_t{1}, dv), c);
    }
  } else if (al_equal(opstr, "l.xor") && al_eq(al_head(dv), al_sym("xor-imm"))) {
    const auto c = xa_air_opt_l_xor64(al_nth(int64_t{2}, dv), k2);
    if (c == int64_t{0}) {
      return al_list(al_sym("copy"), al_nth(int64_t{1}, dv), int64_t{0});
    } else {
      return al_list(al_sym("bin"), al_nth(int64_t{1}, dv), c);
    }
  } else if (al_equal(opstr, "l.and") &&
    al_eq(al_head(dv), al_sym("or-imm")) &&
    (xa_air_opt_kb_and(al_nth(int64_t{2}, dv), k2) == int64_t{0})) {
    return al_list(al_sym("bin"), al_nth(int64_t{1}, dv), k2);
  } else if (al_equal(opstr, "l.and") &&
    al_eq(al_head(dv), al_sym("or")) &&
    (k2 >= int64_t{0}) &&
    (k2 <= int64_t{7})) {
    if (al_truthy(xa_air_opt_l_op_tag0_p(al_nth(int64_t{2}, dv), tag0_m))) {
      return al_list(al_sym("bin"), al_nth(int64_t{1}, dv), k2);
    } else if (al_truthy(xa_air_opt_l_op_tag0_p(al_nth(int64_t{1}, dv), tag0_m))) {
      return al_list(al_sym("bin"), al_nth(int64_t{2}, dv), k2);
    } else {
      return nullptr;
    }
  } else if (al_truthy(var_first) && al_equal(opstr, "l.shr") && al_eq(al_head(dv), al_sym("shr"))) {
    const auto s = al_fx_add(al_nth(int64_t{2}, dv), xa_air_opt_kb_shcount(k2));
    if (s >= int64_t{64}) {
      return al_list(al_sym("const"), nullptr, int64_t{0});
    } else {
      return al_list(al_sym("bin"), al_nth(int64_t{1}, dv), s);
    }
  } else if (al_truthy(var_first) && al_equal(opstr, "l.shl") && al_eq(al_head(dv), al_sym("shl"))) {
    const auto s = al_fx_add(al_nth(int64_t{2}, dv), xa_air_opt_kb_shcount(k2));
    if (s >= int64_t{64}) {
      return al_list(al_sym("const"), nullptr, int64_t{0});
    } else {
      return al_list(al_sym("bin"), al_nth(int64_t{1}, dv), s);
    }
  } else if (al_truthy(var_first) && al_equal(opstr, "l.sar") && al_eq(al_head(dv), al_sym("sar"))) {
    const auto s = al_fx_add(al_nth(int64_t{2}, dv), xa_air_opt_kb_shcount(k2));
    return al_list(
      al_sym("bin"),
      al_nth(int64_t{1}, dv),
      al_if((s >= int64_t{64}), [&]() { return int64_t{63}; }, [&]() { return s; })
    );
  } else {
    return nullptr;
  }
}

/// Checks whether `s-op` computes `(l.shl 1 (l.ctz (l.not w-name)))` in `def-m`.
// local
[[nodiscard]] AlVal xa_air_opt_l_ctz_set0_p(auto s_op, auto w_name, auto def_m) {
  if (!(al_eq(xa_air_v_op_tag(s_op), al_sym("var")))) {
    return nullptr;
  } else {
    const auto ds = al_get(def_m, xa_air_v_op_arg1(s_op));
    if (al_is_pair(ds) &&
      al_eq(al_head(ds), al_sym("shl1")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ds)), al_sym("var"))) {
      const auto dc = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{1}, ds)));
      if (al_is_pair(dc) &&
        al_eq(al_head(dc), al_sym("ctz")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, dc)), al_sym("var"))) {
        const auto dn = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{1}, dc)));
        return (al_is_pair(dn) &&
          al_eq(al_head(dn), al_sym("not")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, dn)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, dn)), w_name));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Checks whether `m-op` computes `(l.not (l.shl 1 (l.ctz w-name)))` in `def-m`.
// local
[[nodiscard]] AlVal xa_air_opt_l_ctz_clr1_p(auto m_op, auto w_name, auto def_m) {
  if (!(al_eq(xa_air_v_op_tag(m_op), al_sym("var")))) {
    return nullptr;
  } else {
    const auto dm = al_get(def_m, xa_air_v_op_arg1(m_op));
    if (al_is_pair(dm) &&
      al_eq(al_head(dm), al_sym("not")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, dm)), al_sym("var"))) {
      const auto ds = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{1}, dm)));
      if (al_is_pair(ds) &&
        al_eq(al_head(ds), al_sym("shl1")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ds)), al_sym("var"))) {
        const auto dc = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{1}, ds)));
        return (al_is_pair(dc) &&
          al_eq(al_head(dc), al_sym("ctz")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, dc)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, dc)), w_name));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Matches exact 64-bit bit-twiddling identities:
///   `w | (1 << ctz(~w))` -> `('set-low0 . w)` (`w | (w + 1)`),
///   `w & ~(1 << ctz(w))` -> `('clr-low1 . w)` (`w & (w - 1)`).
[[nodiscard]] AlVal xa_air_opt_l_match_ctz_bit(auto opstr, auto a0, auto a1, auto def_m, auto valtbl) {
  if (!(al_eq(xa_air_v_op_tag(a0), al_sym("var")) && al_eq(xa_air_v_op_tag(a1), al_sym("var")))) {
    return nullptr;
  } else {
    const auto v0 = xa_air_v_op_arg1(a0);
    const auto v1 = xa_air_v_op_arg1(a1);
    if (al_equal(opstr, "l.or")) {
      if (al_equal(al_str(xa_air_v_op_type(a0, valtbl)), "i64") &&
        al_truthy(xa_air_opt_l_ctz_set0_p(a1, v0, def_m))) {
        return al_cons(al_sym("set-low0"), a0);
      } else if (al_equal(al_str(xa_air_v_op_type(a1, valtbl)), "i64") &&
        al_truthy(xa_air_opt_l_ctz_set0_p(a0, v1, def_m))) {
        return al_cons(al_sym("set-low0"), a1);
      } else {
        return nullptr;
      }
    } else if (al_equal(opstr, "l.and")) {
      if (al_equal(al_str(xa_air_v_op_type(a0, valtbl)), "i64") &&
        al_truthy(xa_air_opt_l_ctz_clr1_p(a1, v0, def_m))) {
        return al_cons(al_sym("clr-low1"), a0);
      } else if (al_equal(al_str(xa_air_v_op_type(a1, valtbl)), "i64") &&
        al_truthy(xa_air_opt_l_ctz_clr1_p(a0, v1, def_m))) {
        return al_cons(al_sym("clr-low1"), a1);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// True when `op` is a pure `i64` arithmetic/bitwise/compare op whose non-imm32 `imm-i` operands can be CSE'd.
// local
[[nodiscard]] AlVal xa_air_opt_ci64_op_p(auto op) {
  return al_or(
    al_equal(op, "l.and"),
    [&]() -> AlVal {
      return al_or(
        al_equal(op, "l.or"),
        [&]() -> AlVal {
          return al_or(
            al_equal(op, "l.xor"),
            [&]() -> AlVal {
              return al_or(
                al_equal(op, "l.add"),
                [&]() -> AlVal {
                  return al_or(
                    al_equal(op, "l.sub"),
                    [&]() -> AlVal {
                      return al_or(al_equal(op, "l.mul"), [&]() -> AlVal { return xa_air_opt_l_cmp_op_p(op); });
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

/// True when `opnd` is a signed 64-bit `imm-i` outside signed 32-bit range (requiring `movabs`/`mov r32` load).
// local
[[nodiscard]] AlVal xa_air_opt_ci64_big_imm_p(auto opnd) {
  return al_and(
    al_eq(xa_air_v_op_tag(opnd), al_sym("imm-i")),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto k = xa_air_v_op_arg1(opnd);
        return al_and(
          xa_air_opt_kb_word_p(k),
          [&]() -> AlVal {
            return ((k < int64_t{-2147483648}) || (k > int64_t{2147483647}));
          }
        );
      }();
    }
  );
}

/// xa-air-opt-ci64-big-imm-p except the free `l.and` mask 0xffffffff (x86-64 `mov r32, r32`): sharing adds spills.
// local
[[nodiscard]] AlVal xa_air_opt_ci64_imm_p(auto opnd, auto op) {
  return al_and(
    xa_air_opt_ci64_big_imm_p(opnd),
    [&]() -> AlVal {
      return (!(al_equal(op, "l.and") && (xa_air_v_op_arg1(opnd) == int64_t{4294967295LL})));
    }
  );
}

/// True when instruction `ins` is an eligible `i64` binop/cmp (excluding constant-form `l.add imm 0`).
// local
[[nodiscard]] AlVal xa_air_opt_ci64_inst_ok_p(auto ins, auto valtbl) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto dsts = xa_air_inst_dsts(ins);
  const auto args = xa_air_inst_args(ins);
  return al_and(
    al_is_pair(dsts),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_tail(dsts)),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(args),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_tail(args)),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(al_tail(al_tail(args))),
                    [&]() -> AlVal {
                      return al_and(
                        xa_air_opt_ci64_op_p(op),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_equal(op, "l.add") &&
                              al_equal(al_nth(int64_t{1}, args), sexp(al_sym("imm-i"), int64_t{0})))),
                            [&]() -> AlVal {
                              return al_or(
                                al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "i64"),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "b1"),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xa_air_opt_l_dp_i64_op_p(al_head(args), valtbl),
                                        [&]() -> AlVal {
                                          return xa_air_opt_l_dp_i64_op_p(al_nth(int64_t{1}, args), valtbl);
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

/// Counts non-imm32 `imm-i` occurrences across eligible instructions of a block into `(cnt-m . ord-rev)`.
// local
[[nodiscard]] AlVal xa_air_opt_ci64_count(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto cnt_m, auto ord_rev) {
  if (i >= n) {
    return al_cons(cnt_m, al_reverse(ord_rev));
  } else {
    const auto ins = al_vec_ref(insts, i);
    if (!(al_truthy(xa_air_opt_ci64_inst_ok_p(ins, valtbl)))) {
      return xa_air_opt_ci64_count(insts, al_fx_add(i, int64_t{1}), n, valtbl, cnt_m, ord_rev);
    } else {
      const auto args = xa_air_inst_args(ins);
      const auto a0 = al_head(args);
      const auto a1 = al_nth(int64_t{1}, args);
      const auto r1 = [&]() -> AlVal {
        if (al_truthy(xa_air_opt_ci64_imm_p(a0, al_str(xa_air_inst_op(ins))))) {
          const auto k = xa_air_v_op_arg1(a0);
          const auto c = al_get(cnt_m, k);
          return al_cons(al_put(cnt_m, k, al_fx_add(al_if(al_is_null(c), [&]() { return int64_t{0}; }, [&]() { return c; }), int64_t{1})), al_if(al_is_null(c), [&]() { return al_cons(k, ord_rev); }, [&]() { return ord_rev; }));
        } else {
          return al_cons(cnt_m, ord_rev);
        }
      }();
      const auto r2 = [&]() -> AlVal {
        if (al_truthy(xa_air_opt_ci64_imm_p(a1, al_str(xa_air_inst_op(ins))))) {
          const auto k = xa_air_v_op_arg1(a1);
          const auto c = al_get(al_head(r1), k);
          return al_cons(al_put(al_head(r1), k, al_fx_add(al_if(al_is_null(c), [&]() { return int64_t{0}; }, [&]() { return c; }), int64_t{1})), al_if(al_is_null(c), [&]() { return al_cons(k, al_tail(r1)); }, [&]() { return al_tail(r1); }));
        } else {
          return r1;
        }
      }();
      return xa_air_opt_ci64_count(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        al_head(r2),
        al_tail(r2)
      );
    }
  }
}

/// Selects up to `lim` non-imm32 constants occurring >= 2 times in a block, mapping `k -> fresh-var`.
// local
[[nodiscard]] AlVal xa_air_opt_ci64_pick(auto ks, auto cnt_m, auto valtbl, auto id, int64_t lim, auto km) {
  if (al_is_null(ks) || (lim <= int64_t{0})) {
    return al_cons(km, id);
  } else {
    const auto k = al_head(ks);
    const auto c = al_get(cnt_m, k);
    if ((!al_is_null(c)) && (c >= int64_t{2})) {
      const auto fr = xa_air_opt_fresh_var("_c64_", id, valtbl);
      return xa_air_opt_ci64_pick(
        al_tail(ks),
        cnt_m,
        valtbl,
        al_tail(fr),
        al_fx_sub(lim, int64_t{1}),
        al_put(km, k, al_head(fr))
      );
    } else {
      return xa_air_opt_ci64_pick(al_tail(ks), cnt_m, valtbl, id, lim, km);
    }
  }
}

/// Rewrites the instructions `insts[i..n)` onto `acc` (reversed), materializing each chosen constant right before its
/// first use.
// local
[[nodiscard]] AlVal xa_air_opt_ci64_rw_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto km, auto emitted, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    if (!(al_truthy(xa_air_opt_ci64_inst_ok_p(ins, valtbl)))) {
      return xa_air_opt_ci64_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        km,
        emitted,
        al_cons(ins, acc)
      );
    } else {
      const auto args = xa_air_inst_args(ins);
      const auto a0 = al_head(args);
      const auto a1 = al_nth(int64_t{1}, args);
      const auto v0 = al_if(al_truthy(xa_air_opt_ci64_imm_p(a0, al_str(xa_air_inst_op(ins)))), [&]() { return al_get(km, xa_air_v_op_arg1(a0)); }, [&]() { return nullptr; });
      const auto v1 = al_if(al_truthy(xa_air_opt_ci64_imm_p(a1, al_str(xa_air_inst_op(ins)))), [&]() { return al_get(km, xa_air_v_op_arg1(a1)); }, [&]() { return nullptr; });
      const auto acc0 = [&]() -> AlVal {
        if ((!al_is_null(v0)) && (!(al_has(emitted, v0)))) {
          return al_cons(xa_air_mk_inst(
            al_list(al_list(v0, "i64")),
            "l.add",
            al_list(a0, sexp(al_sym("imm-i"), int64_t{0})),
            nullptr,
            xa_air_inst_src(ins),
            nullptr
          ), acc);
        } else {
          return acc;
        }
      }();
      const auto em0 = al_if((!al_is_null(v0)), [&]() { return al_put(emitted, v0, true); }, [&]() { return emitted; });
      const auto acc1 = [&]() -> AlVal {
        if ((!al_is_null(v1)) && (!(al_has(em0, v1)))) {
          return al_cons(xa_air_mk_inst(
            al_list(al_list(v1, "i64")),
            "l.add",
            al_list(a1, sexp(al_sym("imm-i"), int64_t{0})),
            nullptr,
            xa_air_inst_src(ins),
            nullptr
          ), acc0);
        } else {
          return acc0;
        }
      }();
      const auto em1 = al_if((!al_is_null(v1)), [&]() { return al_put(em0, v1, true); }, [&]() { return em0; });
      const auto nins = [&]() -> AlVal {
        if (al_is_null(v0) && al_is_null(v1)) {
          return ins;
        } else {
          return xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            xa_air_inst_op(ins),
            al_list(
              al_if(al_is_null(v0), [&]() { return a0; }, [&]() { return al_list(al_sym("var"), v0); }),
              al_if(al_is_null(v1), [&]() { return a1; }, [&]() { return al_list(al_sym("var"), v1); })
            ),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
          );
        }
      }();
      return xa_air_opt_ci64_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        km,
        em1,
        al_cons(nins, acc1)
      );
    }
  }
}

/// True when `ins` ends a constant-sharing run: a call, an allocation, a barrier store or a region/safepoint AIR-H op
/// (xa-air-l-r1w-call-ins-p, except the code-free `h.const` and `h.refine`). A shared constant live across one would
/// take a callee-saved register or a spill and reload, which cost more than a second `movabs`, and alien-ir-verify
/// treats a raw spill slot left unscanned across a GC call as stale, so an `l.and` by a constant reloaded there no
/// longer proves the `tag0` of the fixnum it builds (R1 at a later GC root count).
// local
[[nodiscard]] AlVal xa_air_opt_ci64_barrier_p(auto ins) {
  const auto o = al_str(xa_air_inst_op(ins));
  return al_and(
    (!(al_equal(o, "h.const"))),
    [&]() -> AlVal {
      return al_and(
        (!(al_equal(o, "h.refine"))),
        [&]() -> AlVal {
          return xa_air_l_r1w_call_ins_p(ins);
        }
      );
    }
  );
}

/// Index of the first instruction of `insts[i..n)` that ends a constant-sharing run (xa-air-opt-ci64-barrier-p), or `n`.
// local
[[nodiscard]] int64_t xa_air_opt_ci64_run_end(std::vector<AlVal> insts, int64_t i, int64_t n) {
  if (i >= n) {
    return n;
  } else if (al_truthy(xa_air_opt_ci64_barrier_p(al_vec_ref(insts, i)))) {
    return i;
  } else {
    return xa_air_opt_ci64_run_end(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// Rewrites `insts[i..n)` onto `acc` (reversed) one barrier-free run at a time, each run sharing only its own repeated
/// constants (at most 2, xa-air-opt-ci64-pick) and each barrier copied unchanged: `(acc id changed)`.
// local
[[nodiscard]] AlVal xa_air_opt_ci64_runs(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto id, auto acc, auto chg) {
  if (i >= n) {
    return al_list(acc, id, chg);
  } else {
    const auto e = xa_air_opt_ci64_run_end(insts, i, n);
    const auto cr = xa_air_opt_ci64_count(insts, i, e, valtbl, AlMap{}, nullptr);
    const auto pr = xa_air_opt_ci64_pick(al_tail(cr), al_head(cr), valtbl, id, int64_t{2}, AlMap{});
    const auto km = al_head(pr);
    const auto acc1 = xa_air_opt_ci64_rw_insts(insts, i, e, valtbl, km, AlMap{}, acc);
    return xa_air_opt_ci64_runs(
      insts,
      al_fx_add(e, int64_t{1}),
      n,
      valtbl,
      al_tail(pr),
      al_if((e < n), [&]() { return al_cons(al_vec_ref(insts, e), acc1); }, [&]() { return acc1; }),
      al_or(chg, [&]() -> AlVal { return (al_len(km) > int64_t{0}); })
    );
  }
}

/// True when some constant of `ks` occurs at least twice in `cnt-m` (xa-air-opt-ci64-count), so a run may share it.
// local
[[nodiscard]] AlVal xa_air_opt_ci64_rep_p(auto ks, auto cnt_m) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_get(cnt_m, al_head(ks)) >= int64_t{2}) {
    return true;
  } else {
    return xa_air_opt_ci64_rep_p(al_tail(ks), cnt_m);
  }
}

/// Zero-alloc pre-check: true when `insts` contains at least 2 non-imm32 `imm-i` operands (needed for intra-block CSE).
// local
[[nodiscard]] bool xa_air_opt_ci64_has2_p(std::vector<AlVal> insts, int64_t i, int64_t n, int64_t seen) {
  if (seen >= int64_t{2}) {
    return true;
  } else if (i >= n) {
    return false;
  } else {
    const auto args = xa_air_inst_args(al_vec_ref(insts, i));
    const auto s1 = al_if((al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_null(al_tail(al_tail(args)))), [&]() { return al_fx_add(seen, al_fx_add((al_truthy(xa_air_opt_ci64_big_imm_p(al_head(args))) ? int64_t{1} : int64_t{0}), (al_truthy(xa_air_opt_ci64_big_imm_p(al_head(al_tail(args)))) ? int64_t{1} : int64_t{0}))); }, [&]() { return seen; });
    return xa_air_opt_ci64_has2_p(insts, al_fx_add(i, int64_t{1}), n, s1);
  }
}

/// Copies unchanged blocks `0..end-1` in reverse onto `acc` on the first edited block in `xa-air-opt-ci64-blks`.
// local
[[nodiscard]] AlVal xa_air_opt_ci64_blk_pfx(std::vector<AlVal> blocks, int64_t i, int64_t end, auto acc) {
  if (i >= end) {
    return acc;
  } else {
    return xa_air_opt_ci64_blk_pfx(
      blocks,
      al_fx_add(i, int64_t{1}),
      end,
      al_cons(al_vec_ref(blocks, i), acc)
    );
  }
}

/// Walks blocks `b..nb-1` materializing the non-imm32 `imm-i` constants repeated within one barrier-free run of a
/// block (xa-air-opt-ci64-runs), skipping map/list allocations on blocks without at least two big immediates.
// local
[[nodiscard]] AlVal xa_air_opt_ci64_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto valtbl, auto id, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blocks; }), chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = al_len(insts);
    const auto r = [&]() -> AlVal {
      if ((ni < int64_t{2}) || (!(xa_air_opt_ci64_has2_p(insts, int64_t{0}, ni, int64_t{0})))) {
        return nullptr;
      } else {
        const auto cr = xa_air_opt_ci64_count(insts, int64_t{0}, ni, valtbl, AlMap{}, nullptr);
        if (al_truthy(xa_air_opt_ci64_rep_p(al_tail(cr), al_head(cr)))) {
          return xa_air_opt_ci64_runs(insts, int64_t{0}, ni, valtbl, id, nullptr, nullptr);
        } else {
          return nullptr;
        }
      }
    }();
    if (al_is_null(r) || (!(al_truthy(al_nth(int64_t{2}, r))))) {
      return xa_air_opt_ci64_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        valtbl,
        al_if(al_is_null(r), [&]() { return id; }, [&]() { return al_nth(int64_t{1}, r); }),
        al_if(al_truthy(chg), [&]() { return al_cons(blk, acc); }, [&]() { return acc; }),
        chg
      );
    } else {
      const auto pfx = al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_ci64_blk_pfx(blocks, int64_t{0}, b, nullptr); });
      return xa_air_opt_ci64_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        valtbl,
        al_nth(int64_t{1}, r),
        al_cons(xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          xa_air_list_to_vec(al_reverse(al_nth(int64_t{0}, r))),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        ), pfx),
        true
      );
    }
  }
}

/// Intra-block CSE for non-imm32 64-bit `imm-i` constants repeated between two calls or safepoints (max 2 per run,
/// xa-air-opt-ci64-barrier-p), avoiding repeated `movabs` without keeping a constant live across a call.
[[nodiscard]] AlVal xa_air_opt_l_cse_imm64_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  if (nb == int64_t{0}) {
    return fn;
  } else {
    const auto r = xa_air_opt_ci64_blks(
      blocks,
      int64_t{0},
      nb,
      xa_air_fn_valtbl(fn),
      int64_t{0},
      nullptr,
      nullptr
    );
    if (al_is_null(al_tail(r))) {
      return fn;
    } else {
      return xa_air_opt_rebuild_fn_bi(fn, al_head(r), xa_air_fn_blkidx(fn));
    }
  }
}

/// AIR-L fixture of xa-air-opt-l-cse-imm64-fn: `ci_run` masks two words by 0x7FFFFFFF8 with no call between (one shared
/// constant), `ci_call` masks before and after a call, `ci_zx` masks by 0xffffffff (each use keeps its immediate).
[[nodiscard]] AlVal xa_air_opt_ci64_st_src() {
  return al_cat("(air-module ci64_st\n", "  (func ci_run ((x val (fix)) (y val (fix))) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val (fix)) (y val (fix)))\n", "      (= (w i64) (l.val.bits x))\n", "      (= (u i64) (l.val.bits y))\n", "      (= (a i64) (l.and w (i 34359738360)))\n", "      (= (b i64) (l.and u (i 34359738360)))\n", "      (= (c i64) (l.or a b))\n", "      (= (r val) (l.fix.word c) (attr tag0 t))\n", "      (ret r)))\n", "  (func ci_call ((x val (fix))) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val (fix)))\n", "      (= (w i64) (l.val.bits x))\n", "      (= (a i64) (l.and w (i 34359738360)))\n", "      (= (q val) (call (sym ci_run) x x))\n", "      (= (k i64) (l.val.bits q))\n", "      (= (b i64) (l.and k (i 34359738360)))\n", "      (= (c i64) (l.or a b))\n", "      (= (r val) (l.fix.word c) (attr tag0 t))\n", "      (ret r)))\n", "  (func ci_zx ((x i64) (y i64)) -> (i64) (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x i64) (y i64)) (= (a i64) (l.and x (i 4294967295))) (= (b i64) (l.and y (i 4294967295)))\n", "      (= (c i64) (l.or a b)) (ret c))))\n");
}

/// xa-air-opt-l-cse-imm64-fn over a function list.
[[nodiscard]] AlVal xa_air_opt_ci64_st_fns(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_ci64_st_fns(
      al_tail(fns),
      al_cons(xa_air_opt_l_cse_imm64_fn(al_head(fns)), acc)
    );
  }
}

/// Non-imm32 constant CSE self-test: the call-free pair shares one materialized constant, the pair split by a call
/// and the 0xffffffff masks share none, and the rewritten module verifies. Returns the failing check names.
[[nodiscard]] AlVal xa_air_opt_ci64_selftest() {
  const auto pr = xa_air_parse_str(xa_air_opt_ci64_st_src());
  if (al_truthy(xa_air_err_p(pr))) {
    return al_list("ci64-parse");
  } else {
    const auto m0 = al_tail(pr);
    const auto m = xa_air_mk_mod(
      xa_air_mod_name(m0),
      xa_air_mod_data(m0),
      xa_air_opt_ci64_st_fns(xa_air_mod_funcs(m0), nullptr),
      xa_air_mod_attrs(m0)
    );
    return xa_air_opt_licm_st_fails(
      al_list(
        xa_air_opt_kb_st_check((!al_is_null(al_head(xa_air_verify_mod(m)))), "ci64-out-verify"),
        xa_air_opt_kb_st_check(
          (xa_air_opt_kb_st_ops(m, "ci_run", "l.add") == int64_t{1}),
          "ci64-call-free-pair-shared"
        ),
        xa_air_opt_kb_st_check(
          (xa_air_opt_kb_st_ops(m, "ci_call", "l.add") == int64_t{0}),
          "ci64-no-constant-across-call"
        ),
        xa_air_opt_kb_st_check(
          (xa_air_opt_kb_st_ops(m, "ci_zx", "l.add") == int64_t{0}),
          "ci64-zext32-mask-not-shared"
        )
      ),
      nullptr
    );
  }
}

/// Collects entry-block `i64` parameter names into a map.
// local
[[nodiscard]] AlVal xa_air_opt_us_entry_i64(auto params, auto m) {
  if (al_is_null(params)) {
    return m;
  } else {
    const auto p = al_head(params);
    return xa_air_opt_us_entry_i64(
      al_tail(params),
      al_if(al_truthy(xa_air_v_type_is_p(xa_air_v_param_type(p), "i64")), [&]() { return al_put(m, xa_air_v_param_name(p), true); }, [&]() { return m; })
    );
  }
}

/// Returns `(v . k)` when block `blk` tests `(l.lt (var v) (imm-i k))` (`v` in `e64`, `1 <= k <= 4096`) in its `br`, else nil.
// local
[[nodiscard]] AlVal xa_air_opt_us_blk_guard(auto blk, auto e64) {
  const auto tm = xa_air_blk_term(blk);
  if (!((!al_is_null(tm)) &&
    al_equal(al_str(xa_air_term_op(tm)), "br") &&
    al_is_pair(xa_air_term_args(tm)) &&
    al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(tm))), al_sym("var")))) {
    return nullptr;
  } else {
    const auto cn = xa_air_v_op_arg1(al_head(xa_air_term_args(tm)));
    const auto insts = xa_air_blk_insts(blk);
    return xa_air_opt_us_find_lt(insts, al_fx_sub(al_len(insts), int64_t{1}), cn, e64);
  }
}

/// Scans block `insts` backwards for `(= (cn b1) (l.lt (var v) (imm-i k)))` with `v` in `e64` and `1 <= k <= 4096`.
// local
[[nodiscard]] AlVal xa_air_opt_us_find_lt(std::vector<AlVal> insts, int64_t i, auto cn, auto e64) {
  if (i < int64_t{0}) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    if (al_is_pair(ds) && al_is_null(al_tail(ds)) && al_equal(xa_air_v_dst_name(al_head(ds)), cn)) {
      const auto args = xa_air_inst_args(ins);
      if (al_equal(al_str(xa_air_inst_op(ins)), "l.lt") &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
        al_has(e64, xa_air_v_op_arg1(al_head(args))) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i"))) {
        const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
        if (al_is_int(k) && (!al_is_f64(k)) && (k >= int64_t{1}) && (k <= int64_t{4096})) {
          return al_cons(xa_air_v_op_arg1(al_head(args)), k);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else {
      return xa_air_opt_us_find_lt(insts, al_fx_sub(i, int64_t{1}), cn, e64);
    }
  }
}

/// Scans blocks `b..nb-1` validating no `handler`/`switch`/`h.case`/`h.catch.enter` and grouping `(v . k)` guard sites.
// local
[[nodiscard]] AlVal xa_air_opt_us_scan(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto e64, auto grp, auto ord) {
  if (b >= nb) {
    return al_cons(grp, al_reverse(ord));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto attrs = xa_air_blk_attrs(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    if (al_truthy(xa_air_opt_tags_has_p(attrs, "handler")) ||
      al_equal(top, "switch") ||
      al_truthy(xa_air_opt_us_has_abn_p(
        xa_air_blk_insts(blk),
        int64_t{0},
        al_len(xa_air_blk_insts(blk))
      ))) {
      return nullptr;
    } else {
      const auto g = al_if(((b == int64_t{0}) || al_truthy(xa_air_opt_tags_has_p(attrs, "cold"))), [&]() { return nullptr; }, [&]() { return xa_air_opt_us_blk_guard(blk, e64); });
      if (al_is_null(g)) {
        return xa_air_opt_us_scan(blocks, al_fx_add(b, int64_t{1}), nb, e64, grp, ord);
      } else {
        const auto key = al_cat(al_head(g), ":", al_str(al_tail(g)));
        const auto prev = al_get(grp, key);
        return xa_air_opt_us_scan(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          e64,
          al_put(grp, key, al_if(al_is_null(prev), [&]() { return al_list(al_head(g), al_tail(g), al_list(b)); }, [&]() { return al_list(al_head(g), al_tail(g), al_cons(b, al_nth(int64_t{2}, prev))); })),
          al_if(al_is_null(prev), [&]() { return al_cons(key, ord); }, [&]() { return ord; })
        );
      }
    }
  }
}

/// True when any instruction in `insts[i..n)` is `h.case`/`h.catch.enter`, volatile/fence I/O, or carries facts.
// local
[[nodiscard]] AlVal xa_air_opt_us_has_abn_p(std::vector<AlVal> insts, int64_t i, int64_t n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    if (al_equal(op, "h.case") ||
      al_equal(op, "h.catch.enter") ||
      al_equal(op, "l.load.vol") ||
      al_equal(op, "l.store.vol") ||
      al_equal(op, "l.fence") ||
      (!al_is_null(xa_air_inst_facts(ins)))) {
      return true;
    } else {
      return xa_air_opt_us_has_abn_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// First candidate `(v k bids)` from `ks` appearing in >= 2 non-cold blocks, else nil.
// local
[[nodiscard]] AlVal xa_air_opt_us_pick(auto ks, auto grp) {
  if (al_is_null(ks)) {
    return nullptr;
  } else {
    const auto ent = al_get(grp, al_head(ks));
    if ((!al_is_null(ent)) && al_is_pair(al_tail(al_nth(int64_t{2}, ent)))) {
      return ent;
    } else {
      return xa_air_opt_us_pick(al_tail(ks), grp);
    }
  }
}

/// Lowest common dominator of two blocks `a` and `b` using `idom` and `rpo-pos`.
// local
[[nodiscard]] int64_t xa_air_opt_us_lca2(int64_t a, int64_t b, auto idom, auto rpo_pos, int64_t fuel) {
  if (a == b) {
    return a;
  } else if (fuel <= int64_t{0}) {
    return int64_t{0};
  } else {
    const auto ra = xa_air_opt_rn_get(rpo_pos, a);
    const auto rb = xa_air_opt_rn_get(rpo_pos, b);
    if (al_is_null(ra) || al_is_null(rb)) {
      return int64_t{0};
    } else if (ra > rb) {
      const auto pa = al_get(idom, a);
      if (al_is_null(pa) || (pa == a)) {
        return int64_t{0};
      } else {
        return xa_air_opt_us_lca2(pa, b, idom, rpo_pos, al_fx_sub(fuel, int64_t{1}));
      }
    } else {
      const auto pb = al_get(idom, b);
      if (al_is_null(pb) || (pb == b)) {
        return int64_t{0};
      } else {
        return xa_air_opt_us_lca2(a, pb, idom, rpo_pos, al_fx_sub(fuel, int64_t{1}));
      }
    }
  }
}

/// Lowest common dominator of block list `bs`.
// local
[[nodiscard]] int64_t xa_air_opt_us_lca(auto bs, auto cur, auto idom, auto rpo_pos, int64_t fuel) {
  if (al_is_null(bs)) {
    return al_narrow<int64_t>(cur);
  } else {
    return xa_air_opt_us_lca(
      al_tail(bs),
      xa_air_opt_us_lca2(al_narrow<int64_t>(cur), al_head(bs), idom, rpo_pos, fuel),
      idom,
      rpo_pos,
      fuel
    );
  }
}

/// Collects all blocks `b..nb-1` dominated by `s` into map `reg-m`, verifying block params carry no facts.
// local
[[nodiscard]] AlVal xa_air_opt_us_dom_set(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t s, auto idom, auto reg_m) {
  if (b >= nb) {
    return reg_m;
  } else if (al_truthy(xa_air_v_dom_p(s, b, idom))) {
    if (al_truthy(xa_air_opt_us_params_facts_p(xa_air_blk_params(al_vec_ref(blocks, b))))) {
      return nullptr;
    } else {
      return xa_air_opt_us_dom_set(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        s,
        idom,
        al_put(reg_m, b, true)
      );
    }
  } else {
    return xa_air_opt_us_dom_set(blocks, al_fx_add(b, int64_t{1}), nb, s, idom, reg_m);
  }
}

/// True when any block parameter carries refinement facts.
// local
[[nodiscard]] AlVal xa_air_opt_us_params_facts_p(auto ps) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (!al_is_null(xa_air_v_param_facts(al_head(ps)))) {
    return true;
  } else {
    return xa_air_opt_us_params_facts_p(al_tail(ps));
  }
}

/// True when no string in `ks` begins with `pfx`.
// local
[[nodiscard]] AlVal xa_air_opt_us_pfx_free_p(auto ks, auto pfx) {
  if (al_is_null(ks)) {
    return true;
  } else if ((al_len(al_head(ks)) >= al_len(pfx)) &&
    al_equal(al_sub(al_head(ks), int64_t{0}, al_len(pfx)), pfx)) {
    return nullptr;
  } else {
    return xa_air_opt_us_pfx_free_p(al_tail(ks), pfx);
  }
}

/// Picks prefix `"us<k>#"` unused as a prefix by any block name in `blkidx` or SSA var in `valtbl`.
// local
[[nodiscard]] AlVal xa_air_opt_us_pick_pfx(int64_t k, auto blkidx, auto valtbl) {
  const auto pfx = al_cat("us", al_str(k), "#");
  if (al_truthy(xa_air_opt_us_pfx_free_p(al_map_keys(blkidx), pfx)) &&
    al_truthy(xa_air_opt_us_pfx_free_p(al_map_keys(valtbl), pfx))) {
    return pfx;
  } else {
    return xa_air_opt_us_pick_pfx(al_fx_add(k, int64_t{1}), blkidx, valtbl);
  }
}

/// Builds `(bren-m . vren-m)` renaming maps for every block and SSA definition inside `reg-m`.
// local
[[nodiscard]] AlVal xa_air_opt_us_ren_maps(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto reg_m, auto pfx, auto bren, auto vren) {
  if (b >= nb) {
    return al_cons(bren, vren);
  } else if (!(al_has(reg_m, b))) {
    return xa_air_opt_us_ren_maps(blocks, al_fx_add(b, int64_t{1}), nb, reg_m, pfx, bren, vren);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto bren1 = al_put(bren, xa_air_blk_name(blk), al_cat(pfx, xa_air_blk_name(blk)));
    const auto vren1 = xa_air_opt_us_ren_params(xa_air_blk_params(blk), pfx, vren);
    const auto insts = xa_air_blk_insts(blk);
    const auto vren2 = xa_air_opt_us_ren_insts(insts, int64_t{0}, al_len(insts), pfx, vren1);
    return xa_air_opt_us_ren_maps(blocks, al_fx_add(b, int64_t{1}), nb, reg_m, pfx, bren1, vren2);
  }
}

/// Adds param-name renamings `pn -> (var (cat pfx pn))` to `vren`.
// local
[[nodiscard]] AlVal xa_air_opt_us_ren_params(auto ps, auto pfx, auto vren) {
  if (al_is_null(ps)) {
    return vren;
  } else {
    const auto pn = xa_air_v_param_name(al_head(ps));
    return xa_air_opt_us_ren_params(
      al_tail(ps),
      pfx,
      al_put(vren, pn, al_list(al_sym("var"), al_cat(pfx, pn)))
    );
  }
}

/// Adds instruction-dst renamings `dn -> (var (cat pfx dn))` to `vren`.
// local
[[nodiscard]] AlVal xa_air_opt_us_ren_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto pfx, auto vren) {
  if (i >= n) {
    return vren;
  } else {
    return xa_air_opt_us_ren_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      pfx,
      xa_air_opt_us_ren_dsts(xa_air_inst_dsts(al_vec_ref(insts, i)), pfx, vren)
    );
  }
}

/// Adds one instruction's destination names to `vren`.
// local
[[nodiscard]] AlVal xa_air_opt_us_ren_dsts(auto ds, auto pfx, auto vren) {
  if (al_is_null(ds)) {
    return vren;
  } else {
    const auto dn = xa_air_v_dst_name(al_head(ds));
    return xa_air_opt_us_ren_dsts(
      al_tail(ds),
      pfx,
      al_put(vren, dn, al_list(al_sym("var"), al_cat(pfx, dn)))
    );
  }
}

/// Renames `(name type ...)` param or dst tuples with `pfx`.
// local
[[nodiscard]] AlVal xa_air_opt_us_pfx_defs(auto ds, auto pfx, auto acc) {
  if (al_is_null(ds)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_us_pfx_defs(
      al_tail(ds),
      pfx,
      al_cons(al_cons(al_cat(pfx, al_head(al_head(ds))), al_tail(al_head(ds))), acc)
    );
  }
}

/// Clones an operand tree renaming vars via `vren` and `blk-ref` targets via `bren`.
// local
[[nodiscard]] AlVal xa_air_opt_us_clone_op(auto o, auto vren, auto bren) {
  if (!al_is_pair(o)) {
    return o;
  } else {
    const auto tg = al_head(o);
    if (al_eq(tg, al_sym("var"))) {
      const auto h = al_get(vren, al_nth(int64_t{1}, o));
      if (al_is_null(h)) {
        return o;
      } else {
        return h;
      }
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      const auto nh = al_get(bren, al_nth(int64_t{1}, o));
      return al_list(
        al_sym("blk-ref"),
        al_if(al_is_null(nh), [&]() { return al_nth(int64_t{1}, o); }, [&]() { return nh; }),
        xa_air_opt_us_clone_ops(al_nth(int64_t{2}, o), vren, bren, nullptr)
      );
    } else {
      return o;
    }
  }
}

/// Clones an operand list via `xa-air-opt-us-clone-op`.
// local
[[nodiscard]] AlVal xa_air_opt_us_clone_ops(auto ops, auto vren, auto bren, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_us_clone_ops(
      al_tail(ops),
      vren,
      bren,
      al_cons(xa_air_opt_us_clone_op(al_head(ops), vren, bren), acc)
    );
  }
}

/// Clones one block's instruction vector with renamed dsts and operands.
// local
[[nodiscard]] AlVal xa_air_opt_us_clone_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto pfx, auto vren, auto bren, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(insts, i);
    return xa_air_opt_us_clone_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      pfx,
      vren,
      bren,
      al_cons(xa_air_mk_inst(
        xa_air_opt_us_pfx_defs(xa_air_inst_dsts(ins), pfx, nullptr),
        xa_air_inst_op(ins),
        xa_air_opt_us_clone_ops(xa_air_inst_args(ins), vren, bren, nullptr),
        nullptr,
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      ), acc)
    );
  }
}

/// Rewrites outside-region blocks to redirect `sname -> gname`, and builds cold clones of `reg-m`.
// local
[[nodiscard]] AlVal xa_air_opt_us_assemble(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto reg_m, auto sname, auto gname, auto pfx, auto bren, auto vren, auto hot_acc, auto cold_acc) {
  if (b >= nb) {
    return al_cons(al_reverse(hot_acc), al_reverse(cold_acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    if (!(al_has(reg_m, b))) {
      const auto tm = xa_air_blk_term(blk);
      const auto ntm = [&]() -> AlVal {
        if (al_is_null(tm)) {
          return nullptr;
        } else {
          return xa_air_mk_term(
            xa_air_term_op(tm),
            xa_air_opt_us_clone_ops(
              xa_air_term_args(tm),
              AlMap{},
              al_put(AlMap{}, sname, gname),
              nullptr
            ),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
          );
        }
      }();
      const auto nblk = xa_air_mk_blk(
        b,
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_blk_insts(blk),
        ntm,
        xa_air_blk_attrs(blk)
      );
      return xa_air_opt_us_assemble(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        reg_m,
        sname,
        gname,
        pfx,
        bren,
        vren,
        al_cons(nblk, hot_acc),
        cold_acc
      );
    } else {
      const auto tm = xa_air_blk_term(blk);
      const auto ctm = [&]() -> AlVal {
        if (al_is_null(tm)) {
          return nullptr;
        } else {
          return xa_air_mk_term(
            xa_air_term_op(tm),
            xa_air_opt_us_clone_ops(xa_air_term_args(tm), vren, bren, nullptr),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
          );
        }
      }();
      const auto attrs = xa_air_blk_attrs(blk);
      const auto cattrs = al_if(al_truthy(xa_air_opt_tags_has_p(attrs, "cold")), [&]() { return attrs; }, [&]() { return al_cons("cold", attrs); });
      const auto cblk = xa_air_mk_blk(
        int64_t{-1},
        al_get(bren, xa_air_blk_name(blk)),
        xa_air_opt_us_pfx_defs(xa_air_blk_params(blk), pfx, nullptr),
        xa_air_opt_us_clone_insts(
          xa_air_blk_insts(blk),
          int64_t{0},
          al_len(xa_air_blk_insts(blk)),
          pfx,
          vren,
          bren,
          nullptr
        ),
        ctm,
        cattrs
      );
      return xa_air_opt_us_assemble(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        reg_m,
        sname,
        gname,
        pfx,
        bren,
        vren,
        al_cons(blk, hot_acc),
        al_cons(cblk, cold_acc)
      );
    }
  }
}

/// Unswitches repeated entry-parameter length guards `(l.lt v K)` in `no-tc` raw functions by placing a single
/// dominating guard at the lowest common dominator `S` and cloning `S`'s dominated subtree as cold (`v < K`).
[[nodiscard]] AlVal xa_air_opt_l_unswitch_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  if ((nb < int64_t{4}) ||
    (nb > int64_t{128}) ||
    (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "no-tc"))))) {
    return fn;
  } else {
    const auto e64 = xa_air_opt_us_entry_i64(xa_air_blk_params(al_at_c<0>(blocks)), AlMap{});
    const auto sc = al_if((al_len(e64) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_opt_us_scan(blocks, int64_t{0}, nb, e64, AlMap{}, nullptr); });
    const auto cand = al_if(al_is_null(sc), [&]() { return nullptr; }, [&]() { return xa_air_opt_us_pick(al_tail(sc), al_head(sc)); });
    if (al_is_null(cand)) {
      return fn;
    } else {
      const auto v = al_nth(int64_t{0}, cand);
      const auto k = al_nth(int64_t{1}, cand);
      const auto bids = al_nth(int64_t{2}, cand);
      const auto blkidx = xa_air_fn_blkidx(fn);
      const auto pri = xa_air_opt_blks_pri(blocks, blkidx);
      const auto rpo = al_nth(int64_t{1}, pri);
      const auto idom = al_nth(int64_t{2}, pri);
      const auto rpo_pos = xa_air_opt_build_rpo_num(rpo, int64_t{0}, AlMap{});
      const auto s = xa_air_opt_us_lca(
        al_tail(bids),
        al_head(bids),
        idom,
        rpo_pos,
        al_fx_add(nb, int64_t{2})
      );
      const auto reg_m = al_if((s <= int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_opt_us_dom_set(blocks, int64_t{0}, nb, s, idom, AlMap{}); });
      if (al_is_null(reg_m) || (al_len(reg_m) > int64_t{80})) {
        return fn;
      } else {
        const auto pfx = xa_air_opt_us_pick_pfx(int64_t{0}, blkidx, xa_air_fn_valtbl(fn));
        const auto sblk = al_vec_ref(blocks, s);
        const auto sname = xa_air_blk_name(sblk);
        const auto gname = al_cat(pfx, "guard");
        const auto cnm = al_cat(pfx, "c");
        const auto gparams = xa_air_opt_us_pfx_defs(xa_air_blk_params(sblk), al_cat(pfx, "p_"), nullptr);
        const auto gargs = xa_air_opt_licm_param_vars(gparams, nullptr);
        const auto rm = xa_air_opt_us_ren_maps(blocks, int64_t{0}, nb, reg_m, pfx, AlMap{}, AlMap{});
        const auto bren = al_head(rm);
        const auto vren = al_tail(rm);
        const auto gblk = xa_air_mk_blk(
          int64_t{-1},
          gname,
          gparams,
          std::vector<AlVal>{
            xa_air_mk_inst(
              al_list(al_list(cnm, "b1")),
              "l.lt",
              al_list(al_list(al_sym("var"), v), al_list(al_sym("imm-i"), k)),
              nullptr,
              nullptr,
              nullptr
            ),
          },
          xa_air_mk_term(
            "br",
            al_list(
              al_list(al_sym("var"), cnm),
              al_list(al_sym("blk-ref"), al_get(bren, sname), gargs),
              al_list(al_sym("blk-ref"), sname, gargs)
            ),
            nullptr,
            nullptr
          ),
          nullptr
        );
        const auto ab = xa_air_opt_us_assemble(
          blocks,
          int64_t{0},
          nb,
          reg_m,
          sname,
          gname,
          pfx,
          bren,
          vren,
          nullptr,
          nullptr
        );
        const auto all_blks = xa_air_list_to_vec(xa_append_fast(al_head(ab), al_cons(gblk, al_tail(ab))));
        return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, all_blks));
      }
    }
  }
}

/// Bit pattern of the binary64 constant 2.0, the multiplier that `l.fmul x 2.0` -> `l.fadd x x` removes.
[[nodiscard]] AlVal xa_air_opt_kb_f64_two_bits() {
  return int64_t{4611686018427387904LL};
}

/// 2^52, the weight of the lowest biased-exponent bit of a binary64 pattern.
[[nodiscard]] AlVal xa_air_opt_kb_f64_p52() {
  return int64_t{4503599627370496LL};
}

/// Fields `(neg e m)` of a signed 64-bit binary64 pattern: the sign flag, the biased exponent 0..2047 and the 52
/// significand bits.
[[nodiscard]] AlVal xa_air_opt_kb_f64_fields(auto b) {
  const auto neg = (b < int64_t{0});
  const auto mag = al_if(al_truthy(neg), [&]() { return (b + xa_air_opt_kb_two63()); }, [&]() { return b; });
  const auto e = al_div(mag, xa_air_opt_kb_f64_p52());
  return al_list(neg, e, (mag - (e * xa_air_opt_kb_f64_p52())));
}

/// Exact binary64 value of a signed 64-bit pattern, or nil for a NaN pattern. Only power-of-two scaling of an integer
/// below 2^53 is used (xa-be-a64-f64-ldexp), and every intermediate value is representable, so no step rounds.
[[nodiscard]] AlVal xa_air_opt_kb_f64_of_bits(auto b) {
  const auto fl = xa_air_opt_kb_f64_fields(b);
  const auto e = al_nth(int64_t{1}, fl);
  const auto m = al_nth(int64_t{2}, fl);
  if ((e == int64_t{2047}) && (!(m == int64_t{0}))) {
    return nullptr;
  } else {
    const auto v = [&]() -> AlVal {
      if (e == int64_t{2047}) {
        return al_f64("inf");
      } else if (e == int64_t{0}) {
        return xa_be_a64_f64_ldexp(al_f64(m), int64_t{-1074});
      } else {
        return xa_be_a64_f64_ldexp(al_f64((m + xa_air_opt_kb_f64_p52())), (e - int64_t{1075}));
      }
    }();
    if (al_truthy(al_nth(int64_t{0}, fl))) {
      return (v * al_f64(int64_t{-1}));
    } else {
      return v;
    }
  }
}

/// Pattern of 1/c for a constant pattern c = +-2^k with -1022 <= k <= 1022 (zero significand, biased exponent e in
/// 1..2045, so 1/c = +-2^-k has biased exponent 2046 - e and is normal too), or nil for any other pattern.
[[nodiscard]] AlVal xa_air_opt_kb_f64_recip_pow2(auto b) {
  const auto fl = xa_air_opt_kb_f64_fields(b);
  const auto e = al_nth(int64_t{1}, fl);
  if ((!(al_nth(int64_t{2}, fl) == int64_t{0})) || (e < int64_t{1}) || (e > int64_t{2045})) {
    return nullptr;
  } else {
    const auto r = ((int64_t{2046} - e) * xa_air_opt_kb_f64_p52());
    if (al_truthy(al_nth(int64_t{0}, fl))) {
      return (r - xa_air_opt_kb_two63());
    } else {
      return r;
    }
  }
}

/// Pattern of a folded result, or nil when it is a NaN (whose sign is target-specific).
[[nodiscard]] AlVal xa_air_opt_kb_f64_result(auto r) {
  if (r == r) {
    return xa_be_a64_f64_to_bits(r);
  } else {
    return nullptr;
  }
}

/// Folds `l.fadd`/`l.fsub`/`l.fmul`/`l.fdiv` over two constant patterns with the compiler's IEEE-754 arithmetic, or
/// nil when an operand or the result is a NaN.
[[nodiscard]] AlVal xa_air_opt_kb_f64_bin(auto opstr, auto ba, auto bb) {
  const auto x = xa_air_opt_kb_f64_of_bits(ba);
  const auto y = xa_air_opt_kb_f64_of_bits(bb);
  if (al_is_null(x) || al_is_null(y)) {
    return nullptr;
  } else if (al_equal(opstr, "l.fadd")) {
    return xa_air_opt_kb_f64_result((x + y));
  } else if (al_equal(opstr, "l.fsub")) {
    return xa_air_opt_kb_f64_result((x - y));
  } else if (al_equal(opstr, "l.fmul")) {
    return xa_air_opt_kb_f64_result((x * y));
  } else {
    return xa_air_opt_kb_f64_result((x / y));
  }
}

/// Folds `l.fsqrt` of a constant pattern (correctly rounded on every host; sqrt(-0) = -0), or nil for a NaN operand or
/// a negative one (NaN result).
[[nodiscard]] AlVal xa_air_opt_kb_f64_sqrt(auto ba) {
  const auto x = xa_air_opt_kb_f64_of_bits(ba);
  if (al_is_null(x)) {
    return nullptr;
  } else {
    return xa_air_opt_kb_f64_result(f64sqrt(x));
  }
}

/// Truth ('true or 'false) of `l.fcmp pred` over two non-NaN constant patterns, or nil for a NaN operand or an unknown
/// predicate. With no NaN, every ordered and unordered predicate reduces to the plain comparison (x <= y is not y < x).
[[nodiscard]] AlVal xa_air_opt_kb_f64_cmp(auto pred, auto ba, auto bb) {
  const auto x = xa_air_opt_kb_f64_of_bits(ba);
  const auto y = xa_air_opt_kb_f64_of_bits(bb);
  if (al_is_null(x) || al_is_null(y)) {
    return nullptr;
  } else if (al_equal(pred, "olt") || al_equal(pred, "lt")) {
    if (x < y) {
      return al_sym("true");
    } else {
      return al_sym("false");
    }
  } else if (al_equal(pred, "ogt") || al_equal(pred, "gt")) {
    if (y < x) {
      return al_sym("true");
    } else {
      return al_sym("false");
    }
  } else if (al_equal(pred, "ole") || al_equal(pred, "le")) {
    if (y < x) {
      return al_sym("false");
    } else {
      return al_sym("true");
    }
  } else if (al_equal(pred, "oge") || al_equal(pred, "ge")) {
    if (x < y) {
      return al_sym("false");
    } else {
      return al_sym("true");
    }
  } else if (al_equal(pred, "oeq") || al_equal(pred, "eq") || al_equal(pred, "ueq")) {
    if (x == y) {
      return al_sym("true");
    } else {
      return al_sym("false");
    }
  } else if (al_equal(pred, "one") || al_equal(pred, "une") || al_equal(pred, "ne")) {
    if (x == y) {
      return al_sym("false");
    } else {
      return al_sym("true");
    }
  } else {
    return nullptr;
  }
}

/// Constant pattern of an operand under the constant map cm (an `f64` SSA name -> its pattern), or nil.
[[nodiscard]] AlVal xa_air_opt_kb_f64_opnd(auto op, auto cm) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
    return al_get(cm, xa_air_v_op_arg1(op));
  } else {
    return nullptr;
  }
}

/// Pattern an instruction defines when it is an `f64` constant `(l.bitcast (type f64) (i BITS))`, or nil.
[[nodiscard]] AlVal xa_air_opt_kb_f64_const_of(auto ins, auto opstr) {
  const auto args = xa_air_inst_args(ins);
  const auto ds = xa_air_inst_dsts(ins);
  if (al_equal(opstr, "l.bitcast") &&
    al_is_pair(ds) &&
    al_is_null(al_tail(ds)) &&
    al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "f64") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_null(al_tail(al_tail(args))) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_head(args))), "f64") &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
    al_is_int(xa_air_v_op_arg1(al_nth(int64_t{1}, args))) &&
    (!(al_is_f64(xa_air_v_op_arg1(al_nth(int64_t{1}, args))))) &&
    al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(al_nth(int64_t{1}, args))))) {
    return xa_air_v_op_arg1(al_nth(int64_t{1}, args));
  } else {
    return nullptr;
  }
}

/// True for the float ops this section rewrites.
[[nodiscard]] AlVal xa_air_opt_kb_f64_op_p(auto opstr) {
  return (al_equal(opstr, "l.fdiv") ||
    al_equal(opstr, "l.fmul") ||
    al_equal(opstr, "l.fadd") ||
    al_equal(opstr, "l.fsub") ||
    al_equal(opstr, "l.fsqrt") ||
    al_equal(opstr, "l.fcmp"));
}

/// Scan of insts[i..n) adding every `f64` constant to cm and setting the flag once a rewritable float op appears;
/// returns `(cm . flag)`.
[[nodiscard]] AlVal xa_air_opt_kb_f64_scan_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto cm, auto flag) {
  if (i >= n) {
    return al_cons(cm, flag);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_inst_op(ins);
    const auto opstr = al_if(al_is_str(op), [&]() { return op; }, [&]() { return al_str(op); });
    const auto c = al_if(((al_len(opstr) < int64_t{4}) || (!(al_at_c<2>(opstr) == int64_t{98}))), [&]() { return nullptr; }, [&]() { return xa_air_opt_kb_f64_const_of(ins, opstr); });
    return xa_air_opt_kb_f64_scan_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_is_null(c), [&]() { return cm; }, [&]() { return al_put(cm, xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins))), c); }),
      al_or(
        flag,
        [&]() -> AlVal {
          return al_and(
            (al_len(opstr) >= int64_t{5}),
            [&]() -> AlVal {
              return al_and(
                (al_at_c<2>(opstr) == int64_t{102}),
                [&]() -> AlVal {
                  return xa_air_opt_kb_f64_op_p(opstr);
                }
              );
            }
          );
        }
      )
    );
  }
}

/// xa-air-opt-kb-f64-scan-insts over blocks[b..nb).
[[nodiscard]] AlVal xa_air_opt_kb_f64_scan(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto cm, auto flag) {
  if (b >= nb) {
    return al_cons(cm, flag);
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto r = xa_air_opt_kb_f64_scan_insts(insts, int64_t{0}, al_len(insts), cm, flag);
    return xa_air_opt_kb_f64_scan(blocks, al_fx_add(b, int64_t{1}), nb, al_head(r), al_tail(r));
  }
}

/// `f64` constant instruction defining dsts as the pattern bits, keeping the replaced instruction's source.
[[nodiscard]] AlVal xa_air_opt_kb_f64_const_inst(auto dsts, auto bits, auto isrc) {
  return xa_air_mk_inst(
    dsts,
    "l.bitcast",
    al_list(al_list(al_sym("imm-type"), "f64"), al_list(al_sym("imm-i"), bits)),
    nullptr,
    isrc,
    nullptr
  );
}

/// Rewrite of one binary `f64` op (dst d, operands a and b): a folded constant (outside loops, lp nil), `x / 2^k` as
/// `x * 2^-k` (with a fresh constant from tmp) or `x * 2.0` as `x + x`. Returns `(acc cm tmp)` with the replacement
/// prepended to the reversed list acc, or nil when the instruction stays.
[[nodiscard]] AlVal xa_air_opt_kb_f64_rw_bin(auto ins, auto opstr, auto d, auto a, auto b, auto cm, auto valtbl, auto tmp, auto acc, auto lp) {
  const auto ca = xa_air_opt_kb_f64_opnd(a, cm);
  const auto cb = xa_air_opt_kb_f64_opnd(b, cm);
  const auto dsts = xa_air_inst_dsts(ins);
  const auto isrc = xa_air_inst_src(ins);
  const auto fv = al_if((al_truthy(lp) || al_is_null(ca) || al_is_null(cb)), [&]() { return nullptr; }, [&]() { return xa_air_opt_kb_f64_bin(opstr, ca, cb); });
  const auto rb = al_if(((!al_is_null(fv)) || al_is_null(cb) || (!(al_equal(opstr, "l.fdiv")))), [&]() { return nullptr; }, [&]() { return xa_air_opt_kb_f64_recip_pow2(cb); });
  if (!al_is_null(fv)) {
    return al_list(
      al_cons(xa_air_opt_kb_f64_const_inst(dsts, fv, isrc), acc),
      al_put(cm, d, fv),
      tmp
    );
  } else if (!al_is_null(rb)) {
    const auto fr = xa_air_opt_fresh_var("kf_", tmp, valtbl);
    return al_list(
      al_cons(xa_air_mk_inst(
        dsts,
        "l.fmul",
        al_list(a, al_list(al_sym("var"), al_head(fr))),
        xa_air_inst_facts(ins),
        isrc,
        xa_air_inst_attrs(ins)
      ), al_cons(xa_air_opt_kb_f64_const_inst(al_list(al_list(al_head(fr), "f64")), rb, isrc), acc)),
      cm,
      al_tail(fr)
    );
  } else if (!(al_equal(opstr, "l.fmul"))) {
    return nullptr;
  } else if ((!al_is_null(cb)) && (cb == xa_air_opt_kb_f64_two_bits())) {
    return al_list(
      al_cons(xa_air_mk_inst(
        dsts,
        "l.fadd",
        al_list(a, a),
        xa_air_inst_facts(ins),
        isrc,
        xa_air_inst_attrs(ins)
      ), acc),
      cm,
      tmp
    );
  } else if ((!al_is_null(ca)) && (ca == xa_air_opt_kb_f64_two_bits())) {
    return al_list(
      al_cons(xa_air_mk_inst(
        dsts,
        "l.fadd",
        al_list(b, b),
        xa_air_inst_facts(ins),
        isrc,
        xa_air_inst_attrs(ins)
      ), acc),
      cm,
      tmp
    );
  } else {
    return nullptr;
  }
}

/// Rewrite of one instruction (see xa-air-opt-kb-f64-rw-bin; `l.fsqrt` folds outside loops, `l.fcmp` anywhere).
/// Returns `(acc cm tmp)` or nil when the instruction stays.
[[nodiscard]] AlVal xa_air_opt_kb_f64_rw(auto ins, auto cm, auto valtbl, auto tmp, auto acc, auto lp) {
  const auto ds = xa_air_inst_dsts(ins);
  const auto dn = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
  const auto dty = al_if(al_is_null(dn), [&]() { return ""; }, [&]() { return al_str(xa_air_v_dst_type(al_head(ds))); });
  const auto op = xa_air_inst_op(ins);
  const auto opstr = al_if(al_is_str(op), [&]() { return op; }, [&]() { return al_str(op); });
  const auto args = xa_air_inst_args(ins);
  const auto na = xa_list_len(args);
  if (al_is_null(dn) ||
    (al_len(opstr) < int64_t{6}) ||
    (!(al_at_c<2>(opstr) == int64_t{102})) ||
    (!al_truthy(xa_air_opt_kb_f64_op_p(opstr)))) {
    return nullptr;
  } else if (al_equal(opstr, "l.fcmp")) {
    const auto tv = [&]() -> AlVal {
      if (al_equal(dty, "b1") &&
        (na == int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
        (!(al_is_null(xa_air_opt_kb_f64_opnd(al_nth(int64_t{1}, args), cm)))) &&
        (!(al_is_null(xa_air_opt_kb_f64_opnd(al_nth(int64_t{2}, args), cm))))) {
        return xa_air_opt_kb_f64_cmp(
          al_str(xa_air_v_op_arg1(al_head(args))),
          xa_air_opt_kb_f64_opnd(al_nth(int64_t{1}, args), cm),
          xa_air_opt_kb_f64_opnd(al_nth(int64_t{2}, args), cm)
        );
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(tv)) {
      return nullptr;
    } else {
      return al_list(
        al_cons(xa_air_opt_l_b1_fold_inst(
          ds,
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins),
          al_eq(tv, al_sym("true"))
        ), acc),
        cm,
        tmp
      );
    }
  } else if (!(al_equal(dty, "f64"))) {
    return nullptr;
  } else if (al_equal(opstr, "l.fsqrt")) {
    const auto ca = al_if(((na == int64_t{1}) && (!al_truthy(lp))), [&]() { return xa_air_opt_kb_f64_opnd(al_head(args), cm); }, [&]() { return nullptr; });
    const auto fv = al_if(al_is_null(ca), [&]() { return nullptr; }, [&]() { return xa_air_opt_kb_f64_sqrt(ca); });
    if (al_is_null(fv)) {
      return nullptr;
    } else {
      return al_list(
        al_cons(xa_air_opt_kb_f64_const_inst(ds, fv, xa_air_inst_src(ins)), acc),
        al_put(cm, dn, fv),
        tmp
      );
    }
  } else if (na == int64_t{2}) {
    return xa_air_opt_kb_f64_rw_bin(
      ins,
      opstr,
      dn,
      al_head(args),
      al_nth(int64_t{1}, args),
      cm,
      valtbl,
      tmp,
      acc,
      lp
    );
  } else {
    return nullptr;
  }
}

/// Rewrites insts[i..n) under cm (lp: the block lies on a cycle); returns `(insts-or-nil cm tmp)`, the new vector
/// being nil when nothing changed.
[[nodiscard]] AlVal xa_air_opt_kb_f64_rw_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto cm, auto valtbl, auto tmp, auto acc, auto chg, auto lp) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return nullptr; }),
      cm,
      tmp
    );
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto r = xa_air_opt_kb_f64_rw(ins, cm, valtbl, tmp, acc, lp);
    if (al_is_null(r)) {
      return xa_air_opt_kb_f64_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        cm,
        valtbl,
        tmp,
        al_cons(ins, acc),
        chg,
        lp
      );
    } else {
      return xa_air_opt_kb_f64_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_nth(int64_t{1}, r),
        valtbl,
        al_nth(int64_t{2}, r),
        al_head(r),
        true,
        lp
      );
    }
  }
}

/// True when insts[i..n) hold an `f64` arithmetic op or square root whose operands are all constants under cm (a
/// fold candidate).
[[nodiscard]] AlVal xa_air_opt_kb_f64_cc_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto cm) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto opstr = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    if (al_truthy(xa_air_opt_kb_f64_op_p(opstr)) &&
      (!(al_equal(opstr, "l.fcmp"))) &&
      al_is_pair(args) &&
      (!(al_is_null(xa_air_opt_kb_f64_opnd(al_head(args), cm)))) &&
      (al_is_null(al_tail(args)) ||
        (!(al_is_null(xa_air_opt_kb_f64_opnd(al_nth(int64_t{1}, args), cm)))))) {
      return true;
    } else {
      return xa_air_opt_kb_f64_cc_p(insts, al_fx_add(i, int64_t{1}), n, cm);
    }
  }
}

/// Rewrites the reachable blocks in reverse post-order, so a constant folded in a dominator feeds its users; returns
/// the block index -> rewritten block map. Arithmetic folds only in blocks off every cycle: inside a loop, LICM already
/// computes an invariant constant expression once in the preheader, while a folded constant becomes an optional move
/// that LICM's register-pressure budget may keep in the loop, rematerialized on every iteration.
[[nodiscard]] AlVal xa_air_opt_kb_f64_rw_blks(auto rpo, std::vector<AlVal> blocks, auto blkidx, auto cm, auto valtbl, auto tmp, auto blks_m) {
  if (al_is_null(rpo)) {
    return blks_m;
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto lp = al_and(
      xa_air_opt_kb_f64_cc_p(insts, int64_t{0}, al_len(insts), cm),
      [&]() -> AlVal {
        return xa_air_opt_licm_sink_cyc_p(
          xa_air_opt_blk_succs_opt(blk, blkidx, nullptr),
          b,
          int64_t{-1},
          AlMap{},
          blocks,
          blkidx
        );
      }
    );
    const auto r = xa_air_opt_kb_f64_rw_insts(
      insts,
      int64_t{0},
      al_len(insts),
      cm,
      valtbl,
      tmp,
      nullptr,
      nullptr,
      lp
    );
    return xa_air_opt_kb_f64_rw_blks(
      al_tail(rpo),
      blocks,
      blkidx,
      al_nth(int64_t{1}, r),
      valtbl,
      al_nth(int64_t{2}, r),
      [&]() -> AlVal {
        if (al_is_null(al_head(r))) {
          return blks_m;
        } else {
          return al_put(blks_m, al_head(rpo), xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            al_head(r),
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
          ));
        }
      }()
    );
  }
}

/// Exact f64 constant folding and strength reduction over one `loop-opt` function (see the section header): returns
/// the rebuilt function, or fn itself when it has no `f64` constant feeding a rewritable float op.
[[nodiscard]] AlVal xa_air_opt_kb_f64_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  const auto sc = [&]() -> AlVal {
    if ((nb == int64_t{0}) ||
      (!(al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt"))))) {
      return nullptr;
    } else {
      return xa_air_opt_kb_f64_scan(blocks, int64_t{0}, nb, AlMap{}, nullptr);
    }
  }();
  if (al_is_null(sc) || al_is_null(al_tail(sc)) || (al_len(al_head(sc)) == int64_t{0})) {
    return fn;
  } else {
    const auto blkidx = xa_air_fn_blkidx(fn);
    const auto rpo = al_head(xa_air_opt_blks_rpo_opt(
      blocks,
      blkidx,
      xa_air_opt_has_handler_p(blocks, int64_t{0}, nb)
    ));
    const auto bm = xa_air_opt_kb_f64_rw_blks(
      rpo,
      blocks,
      blkidx,
      al_head(sc),
      xa_air_fn_valtbl(fn),
      int64_t{0},
      AlMap{}
    );
    if (al_len(bm) == int64_t{0}) {
      return fn;
    } else {
      return xa_air_opt_rebuild_fn_bi(
        fn,
        xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, bm, nullptr),
        blkidx
      );
    }
  }
}

/// Non-NaN bit patterns the f64 self-test round-trips: both zeros, the smallest and largest positive subnormals,
/// the smallest normal, +-1.0, 0.1, 1e-300, 2^1023, +-DBL_MAX, both infinities and the smallest negative subnormal.
[[nodiscard]] AlVal xa_air_opt_kb_f64_st_pats() {
  return al_list(
    int64_t{0},
    int64_t{-9223372036854775807LL-1},
    int64_t{1},
    int64_t{4503599627370495LL},
    int64_t{4503599627370496LL},
    int64_t{4607182418800017408LL},
    int64_t{-4616189618054758400LL},
    int64_t{4591870180066957722LL},
    int64_t{118622047889322841LL},
    int64_t{9214364837600034816LL},
    int64_t{9218868437227405311LL},
    int64_t{-4503599627370497LL},
    int64_t{9218868437227405312LL},
    int64_t{-4503599627370496LL},
    int64_t{-9223372036854775807LL}
  );
}

/// NaN bit patterns (quiet, signaling, negative quiet, all ones): none may decode or fold.
[[nodiscard]] AlVal xa_air_opt_kb_f64_st_nans() {
  return al_list(
    int64_t{9221120237041090560LL},
    int64_t{9218868437227405313LL},
    int64_t{-2251799813685248LL},
    int64_t{-1}
  );
}

/// Failing pattern of a list whose decode and re-encode is not the identity, or nil.
[[nodiscard]] AlVal xa_air_opt_kb_f64_st_rt(auto ps) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto v = xa_air_opt_kb_f64_of_bits(al_head(ps));
    return ((!al_is_null(v)) && (xa_be_a64_f64_to_bits(v) == al_head(ps)));
  }())) {
    return xa_air_opt_kb_f64_st_rt(al_tail(ps));
  } else {
    return al_head(ps);
  }
}

/// True when no pattern of the list decodes (all are NaNs).
[[nodiscard]] AlVal xa_air_opt_kb_f64_st_nan_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_null(xa_air_opt_kb_f64_of_bits(al_head(ps)))) {
    return xa_air_opt_kb_f64_st_nan_p(al_tail(ps));
  } else {
    return nullptr;
  }
}

/// Pattern of +-2^k for -1074 <= k <= 1023 (negative when neg).
[[nodiscard]] AlVal xa_air_opt_kb_f64_st_pow2(int64_t k, auto neg) {
  const auto m = al_if((k >= int64_t{-1022}), [&]() { return (al_fx_add(k, int64_t{1023}) * xa_air_opt_kb_f64_p52()); }, [&]() { return xa_air_opt_kb_pow2(al_fx_add(k, int64_t{1074})); });
  if (al_truthy(neg)) {
    return (m - xa_air_opt_kb_two63());
  } else {
    return m;
  }
}

/// True when, for every x pattern, x / c and x * c' have equal bits, x * 2 equals x + x, and c' is 1/c for c = +-2^k.
[[nodiscard]] AlVal xa_air_opt_kb_f64_st_ident_p(auto xs, auto c, auto rc) {
  if (al_is_null(xs)) {
    return true;
  } else {
    const auto x = xa_air_opt_kb_f64_of_bits(al_head(xs));
    const auto cv = xa_air_opt_kb_f64_of_bits(c);
    const auto rv = xa_air_opt_kb_f64_of_bits(rc);
    return al_and(
      (xa_be_a64_f64_to_bits((x / cv)) == xa_be_a64_f64_to_bits((x * rv))),
      [&]() -> AlVal {
        return al_and(
          (xa_be_a64_f64_to_bits((x * al_f64(int64_t{2}))) == xa_be_a64_f64_to_bits((x + x))),
          [&]() -> AlVal {
            return xa_air_opt_kb_f64_st_ident_p(al_tail(xs), c, rc);
          }
        );
      }
    );
  }
}

/// True when every exponent k of ks (and -k) has a reciprocal pattern 2^-k that also satisfies the identities.
[[nodiscard]] AlVal xa_air_opt_kb_f64_st_recip_p(auto ks, auto neg) {
  if (al_is_null(ks)) {
    return true;
  } else {
    const auto c = xa_air_opt_kb_f64_st_pow2(al_head(ks), neg);
    const auto rc = xa_air_opt_kb_f64_recip_pow2(c);
    return al_and(
      (!al_is_null(rc)),
      [&]() -> AlVal {
        return al_and(
          (rc == xa_air_opt_kb_f64_st_pow2(al_fx_sub(int64_t{0}, al_head(ks)), neg)),
          [&]() -> AlVal {
            return al_and(
              xa_air_opt_kb_f64_st_ident_p(xa_air_opt_kb_f64_st_pats(), c, rc),
              [&]() -> AlVal {
                return xa_air_opt_kb_f64_st_recip_p(al_tail(ks), neg);
              }
            );
          }
        );
      }
    );
  }
}

/// Fixture functions of the f64 folding self-test: reducible and irreducible divisions, doubling, constant folds
/// (finite, subnormal, overflowing, signed-zero) and NaN-producing operations that must stay, and a folded compare.
[[nodiscard]] AlVal xa_air_opt_kb_f64_st_src() {
  return al_cat("(air-module kbf_st\n", "  (func kbf_div ((x f64)) -> (f64)\n", "    (attrs loop-opt)\n", "    (block entry ((x f64))\n", "      (= (c2 f64) (l.bitcast (type f64) (i 4611686018427387904)))\n", "      (= (q1 f64) (l.fdiv x c2))\n", "      (= (cq f64) (l.bitcast (type f64) (i -4625196817309499392)))\n", "      (= (q2 f64) (l.fdiv q1 cq))\n", "      (= (c3 f64) (l.bitcast (type f64) (i 4613937818241073152)))\n", "      (= (q3 f64) (l.fdiv q2 c3))\n", "      (= (cb f64) (l.bitcast (type f64) (i 9214364837600034816)))\n", "      (= (q4 f64) (l.fdiv q3 cb))\n", "      (= (cs f64) (l.bitcast (type f64) (i 2251799813685248)))\n", "      (= (q5 f64) (l.fdiv q4 cs))\n", "      (= (cz f64) (l.bitcast (type f64) (i -9223372036854775808)))\n", "      (= (q6 f64) (l.fdiv q5 cz))\n", "      (= (q7 f64) (l.fdiv c2 q6))\n", "      (ret q7)))\n", "  (func kbf_mul ((x f64)) -> (f64)\n", "    (attrs loop-opt)\n", "    (block entry ((x f64))\n", "      (= (c2 f64) (l.bitcast (type f64) (i 4611686018427387904)))\n", "      (= (m1 f64) (l.fmul x c2))\n", "      (= (m2 f64) (l.fmul c2 m1))\n", "      (= (c3 f64) (l.bitcast (type f64) (i 4613937818241073152)))\n", "      (= (m3 f64) (l.fmul m2 c3))\n", "      (ret m3)))\n", "  (func kbf_fold () -> (f64)\n", "    (attrs loop-opt)\n", "    (block entry ()\n", "      (= (a f64) (l.bitcast (type f64) (i 4609434218613702656)))\n", "      (= (b f64) (l.bitcast (type f64) (i 4611686018427387904)))\n", "      (= (c f64) (l.bitcast (type f64) (i 4613937818241073152)))\n", "      (= (p f64) (l.fmul b c))\n", "      (= (s f64) (l.fadd a p))\n", "      (= (o1 f64) (l.bitcast (type f64) (i 4591870180066957722)))\n", "      (= (o2 f64) (l.bitcast (type f64) (i 4596373779694328218)))\n", "      (= (o3 f64) (l.fadd o1 o2))\n", "      (= (g f64) (l.bitcast (type f64) (i 4612248968380809216)))\n", "      (= (sq f64) (l.fsqrt g))\n", "      (= (d f64) (l.fdiv s sq))\n", "      (= (e f64) (l.fsub d o3))\n", "      (ret e)))\n", "  (func kbf_edge () -> (f64)\n", "    (attrs loop-opt)\n", "    (block entry ()\n", "      (= (mn f64) (l.bitcast (type f64) (i 4503599627370496)))\n", "      (= (c4 f64) (l.bitcast (type f64) (i 4616189618054758400)))\n", "      (= (sn f64) (l.fdiv mn c4))\n", "      (= (h f64) (l.bitcast (type f64) (i 9094988921128908188)))\n", "      (= (ov f64) (l.fmul h h))\n", "      (= (nz f64) (l.bitcast (type f64) (i -9223372036854775808)))\n", "      (= (zz f64) (l.fadd nz nz))\n", "      (= (z f64) (l.bitcast (type f64) (i 0)))\n", "      (= (nn f64) (l.fdiv z z))\n", "      (= (iv f64) (l.bitcast (type f64) (i 9218868437227405312)))\n", "      (= (ni f64) (l.fsub iv iv))\n", "      (= (m1 f64) (l.bitcast (type f64) (i -4616189618054758400)))\n", "      (= (sr f64) (l.fsqrt m1))\n", "      (= (qn f64) (l.bitcast (type f64) (i 9221120237041090561)))\n", "      (= (pn f64) (l.fadd qn z))\n", "      (= (t1 f64) (l.fadd sn ov))\n", "      (= (t2 f64) (l.fadd t1 zz))\n", "      (= (t3 f64) (l.fadd t2 nn))\n", "      (= (t4 f64) (l.fadd t3 ni))\n", "      (= (t5 f64) (l.fadd t4 sr))\n", "      (= (t6 f64) (l.fadd t5 pn))\n", "      (ret t6)))\n", "  (func kbf_cmp () -> (i64)\n", "    (attrs loop-opt)\n", "    (block entry ()\n", "      (= (a f64) (l.bitcast (type f64) (i 4609434218613702656)))\n", "      (= (b f64) (l.bitcast (type f64) (i 4611686018427387904)))\n", "      (= (k1 b1) (l.fcmp (sym olt) a b))\n", "      (= (k2 b1) (l.fcmp (sym oge) a b))\n", "      (= (one i64) (l.add (i 1) (i 0)))\n", "      (= (two i64) (l.add (i 2) (i 0)))\n", "      (br k1 yes no))\n", "    (block yes () (ret one))\n", "    (block no () (ret two))))\n");
}

/// Number of instructions of function fname in module m whose op is op, after xa-air-opt-kb-f64-fn.
[[nodiscard]] int64_t xa_air_opt_kb_f64_st_ops(auto m, auto fname, auto op) {
  const auto fn = xa_air_opt_licm_st_find_fn(m, fname);
  if (al_is_null(fn)) {
    return int64_t{-1};
  } else {
    const auto bs = xa_air_fn_blocks(fn);
    return xa_air_opt_kb_st_count_op(bs, int64_t{0}, al_len(bs), op, int64_t{0});
  }
}

/// Constant pattern now defining dn in function fname of module m, or nil when dn is not an `f64` constant.
[[nodiscard]] AlVal xa_air_opt_kb_f64_st_bits(auto m, auto fname, auto dn) {
  const auto ins = xa_air_opt_kb_st_def(m, fname, dn);
  if (al_is_null(ins)) {
    return nullptr;
  } else {
    return xa_air_opt_kb_f64_const_of(ins, al_str(xa_air_inst_op(ins)));
  }
}

/// True when an instruction of function fname multiplies by an `f64` constant of pattern bits.
[[nodiscard]] AlVal xa_air_opt_kb_f64_st_mul_by_p(auto m, auto fname, auto bits) {
  const auto fn = xa_air_opt_licm_st_find_fn(m, fname);
  return al_and(
    (!al_is_null(fn)),
    [&]() -> AlVal {
      return xa_air_opt_kb_f64_st_mul_insts_p(
        xa_air_blk_insts(al_at_c<0>(xa_air_fn_blocks(fn))),
        int64_t{0},
        m,
        fname,
        bits
      );
    }
  );
}

/// xa-air-opt-kb-f64-st-mul-by-p over insts[i..].
[[nodiscard]] AlVal xa_air_opt_kb_f64_st_mul_insts_p(std::vector<AlVal> insts, int64_t i, auto m, auto fname, auto bits) {
  if (i >= al_len(insts)) {
    return nullptr;
  } else if (al_equal(al_str(xa_air_inst_op(al_vec_ref(insts, i))), "l.fmul") &&
    al_truthy([&]() -> AlVal {
      const auto a1 = al_nth(int64_t{1}, xa_air_inst_args(al_vec_ref(insts, i)));
      return (al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
        al_equal(xa_air_opt_kb_f64_st_bits(m, fname, xa_air_v_op_arg1(a1)), bits));
    }())) {
    return true;
  } else {
    return xa_air_opt_kb_f64_st_mul_insts_p(insts, al_fx_add(i, int64_t{1}), m, fname, bits);
  }
}

/// f64 folding self-test: exact pattern decoding, the reciprocal rule and its identities on the host's own IEEE-754
/// arithmetic (signed zeros, subnormals, DBL_MAX and infinities included), and the fixture's rewrites. Returns the
/// failing check names.
[[nodiscard]] AlVal xa_air_opt_kb_f64_selftest() {
  const auto pr = xa_air_parse_str(xa_air_opt_kb_f64_st_src());
  const auto m0 = al_if(al_truthy(xa_air_err_p(pr)), [&]() { return nullptr; }, [&]() { return al_tail(pr); });
  const auto m = [&]() -> AlVal {
    if (al_is_null(m0)) {
      return nullptr;
    } else {
      return xa_air_mk_mod(
        xa_air_mod_name(m0),
        xa_air_mod_data(m0),
        xa_air_opt_kb_f64_st_fns(xa_air_mod_funcs(m0), nullptr),
        xa_air_mod_attrs(m0)
      );
    }
  }();
  const auto ks = al_list(int64_t{1}, int64_t{2}, int64_t{3}, int64_t{100}, int64_t{1022}, int64_t{0});
  if (al_is_null(m)) {
    return al_list("kbf-parse");
  } else {
    return xa_air_opt_licm_st_fails(
      al_list(
        xa_air_opt_kb_st_check(
          al_is_null(xa_air_opt_kb_f64_st_rt(xa_air_opt_kb_f64_st_pats())),
          "kbf-roundtrip"
        ),
        xa_air_opt_kb_st_check(
          xa_air_opt_kb_f64_st_nan_p(xa_air_opt_kb_f64_st_nans()),
          "kbf-nan-no-decode"
        ),
        xa_air_opt_kb_st_check(
          al_and(
            xa_air_opt_kb_f64_st_recip_p(ks, nullptr),
            [&]() -> AlVal {
              return al_and(
                xa_air_opt_kb_f64_st_recip_p(ks, true),
                [&]() -> AlVal {
                  return al_and(
                    xa_air_opt_kb_f64_st_recip_p(
                      al_list(int64_t{-1}, int64_t{-3}, int64_t{-100}, int64_t{-1022}),
                      nullptr
                    ),
                    [&]() -> AlVal {
                      return xa_air_opt_kb_f64_st_recip_p(
                        al_list(int64_t{-1}, int64_t{-3}, int64_t{-100}, int64_t{-1022}),
                        true
                      );
                    }
                  );
                }
              );
            }
          ),
          "kbf-recip-identities"
        ),
        xa_air_opt_kb_st_check(
          (al_is_null(xa_air_opt_kb_f64_recip_pow2(int64_t{9214364837600034816LL})) &&
            al_is_null(xa_air_opt_kb_f64_recip_pow2(int64_t{2251799813685248LL})) &&
            al_is_null(xa_air_opt_kb_f64_recip_pow2(int64_t{4613937818241073152LL})) &&
            al_is_null(xa_air_opt_kb_f64_recip_pow2(int64_t{-9223372036854775807LL-1})) &&
            al_is_null(xa_air_opt_kb_f64_recip_pow2(int64_t{9218868437227405312LL}))),
          "kbf-recip-rejects"
        ),
        xa_air_opt_kb_st_check(
          (!al_is_null(al_head(xa_air_verify_mod(m0)))),
          "kbf-fixture-verify"
        ),
        xa_air_opt_kb_st_check((!al_is_null(al_head(xa_air_verify_mod(m)))), "kbf-out-verify"),
        xa_air_opt_kb_st_check(
          al_and(
            (xa_air_opt_kb_f64_st_ops(m, "kbf_div", "l.fdiv") == int64_t{5}),
            [&]() -> AlVal {
              return al_and(
                (xa_air_opt_kb_f64_st_ops(m, "kbf_div", "l.fmul") == int64_t{2}),
                [&]() -> AlVal {
                  return al_and(
                    xa_air_opt_kb_f64_st_mul_by_p(m, "kbf_div", int64_t{4602678819172646912LL}),
                    [&]() -> AlVal {
                      return xa_air_opt_kb_f64_st_mul_by_p(m, "kbf_div", int64_t{-4607182418800017408LL});
                    }
                  );
                }
              );
            }
          ),
          "kbf-div-pow2"
        ),
        xa_air_opt_kb_st_check(
          ((xa_air_opt_kb_f64_st_ops(m, "kbf_mul", "l.fadd") == int64_t{2}) &&
            (xa_air_opt_kb_f64_st_ops(m, "kbf_mul", "l.fmul") == int64_t{1})),
          "kbf-mul2-add"
        ),
        xa_air_opt_kb_st_check(
          (al_equal(xa_air_opt_kb_f64_st_bits(m, "kbf_fold", "s"), int64_t{4620130267728707584LL}) &&
            al_equal(xa_air_opt_kb_f64_st_bits(m, "kbf_fold", "o3"), int64_t{4599075939470750516LL}) &&
            al_equal(xa_air_opt_kb_f64_st_bits(m, "kbf_fold", "sq"), int64_t{4609434218613702656LL}) &&
            al_equal(xa_air_opt_kb_f64_st_bits(m, "kbf_fold", "e"), int64_t{4616977747989548237LL})),
          "kbf-fold-chain"
        ),
        xa_air_opt_kb_st_check(
          (al_equal(xa_air_opt_kb_f64_st_bits(m, "kbf_edge", "sn"), int64_t{1125899906842624LL}) &&
            al_equal(xa_air_opt_kb_f64_st_bits(m, "kbf_edge", "ov"), int64_t{9218868437227405312LL}) &&
            al_equal(xa_air_opt_kb_f64_st_bits(m, "kbf_edge", "zz"), int64_t{-9223372036854775807LL-1}) &&
            al_is_null(xa_air_opt_kb_f64_st_bits(m, "kbf_edge", "nn")) &&
            al_is_null(xa_air_opt_kb_f64_st_bits(m, "kbf_edge", "ni")) &&
            al_is_null(xa_air_opt_kb_f64_st_bits(m, "kbf_edge", "sr")) &&
            al_is_null(xa_air_opt_kb_f64_st_bits(m, "kbf_edge", "pn"))),
          "kbf-fold-edges"
        ),
        xa_air_opt_kb_st_check(
          al_and(
            xa_air_opt_kb_st_folded_p(m, "kbf_cmp", "k1"),
            [&]() -> AlVal {
              return xa_air_opt_kb_st_folded_p(m, "kbf_cmp", "k2");
            }
          ),
          "kbf-fcmp-fold"
        )
      ),
      nullptr
    );
  }
}

/// xa-air-opt-kb-f64-fn over a function list.
[[nodiscard]] AlVal xa_air_opt_kb_f64_st_fns(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_kb_f64_st_fns(al_tail(fns), al_cons(xa_air_opt_kb_f64_fn(al_head(fns)), acc));
  }
}

/// Key of the struct shape proof list of SSA value `v` in the known-struct map.
[[nodiscard]] AlVal xa_air_opt_kb_sp_key(auto v) {
  return al_cat(v, " sp");
}

/// Known-struct map (FBIP slot 2) of lowering state `st`, or nil.
[[nodiscard]] AlVal xa_air_opt_kb_sp_km(auto st) {
  return xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), int64_t{2});
}

/// Store `val` under key `k` of the known-struct map of `st`.
[[nodiscard]] AlVal xa_air_opt_kb_sp_put(auto k, auto val, auto st) {
  return xa_air_l_st_set_fbip_at(st, int64_t{2}, xa_sb_put(k, val, xa_air_opt_kb_sp_km(st)));
}

/// First `n` elements of list `xs` (prepended to `acc` in reverse, then restored).
[[nodiscard]] AlVal xa_air_opt_kb_sp_take(auto xs, int64_t n, auto acc) {
  if ((!al_is_pair(xs)) || (n <= int64_t{0})) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_kb_sp_take(al_tail(xs), al_fx_sub(n, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Record proof `(kind nf tag c f)` for SSA value `v`, keeping its 8 newest proofs.
[[nodiscard]] AlVal xa_air_opt_kb_sp_add(auto v, auto kind, auto nf, auto tag, auto c, auto f, auto st) {
  if ((!al_is_str(v)) || (!al_is_int(nf)) || (!al_is_str(tag))) {
    return st;
  } else {
    const auto old = xa_sb_get_val(xa_air_opt_kb_sp_key(v), xa_air_opt_kb_sp_km(st));
    return xa_air_opt_kb_sp_put(
      xa_air_opt_kb_sp_key(v),
      al_cons(al_list(kind, nf, tag, c, f), xa_air_opt_kb_sp_take(old, int64_t{7}, nullptr)),
      st
    );
  }
}

/// True when the string `s` is a member of list `xs`.
[[nodiscard]] AlVal xa_air_opt_kb_sp_mem_p(auto s, auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_equal(al_head(xs), s)) {
    return true;
  } else {
    return xa_air_opt_kb_sp_mem_p(s, al_tail(xs));
  }
}

/// Block names the `blk-ref` operands of `args` name, directly or one level down (`sw-arm`), prepended to `acc`.
[[nodiscard]] AlVal xa_air_opt_kb_sp_refs(auto args, auto acc) {
  if (!al_is_pair(args)) {
    return acc;
  } else {
    const auto a = al_head(args);
    return xa_air_opt_kb_sp_refs(
      al_tail(args),
      [&]() -> AlVal {
        if (!al_is_pair(a)) {
          return acc;
        } else if (al_eq(al_head(a), al_sym("blk-ref"))) {
          if (al_is_str(al_nth(int64_t{1}, a))) {
            return al_cons(al_nth(int64_t{1}, a), acc);
          } else {
            return acc;
          }
        } else {
          return xa_air_opt_kb_sp_refs1(a, acc);
        }
      }()
    );
  }
}

/// Block names of the `blk-ref` elements of the operand list `xs`, prepended to `acc`.
[[nodiscard]] AlVal xa_air_opt_kb_sp_refs1(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else if (al_is_pair(al_head(xs)) &&
    al_eq(al_head(al_head(xs)), al_sym("blk-ref")) &&
    al_is_str(al_nth(int64_t{1}, al_head(xs)))) {
    return xa_air_opt_kb_sp_refs1(al_tail(xs), al_cons(al_nth(int64_t{1}, al_head(xs)), acc));
  } else {
    return xa_air_opt_kb_sp_refs1(al_tail(xs), acc);
  }
}

/// Successor names of a finished block `(name params insts term attrs)`: its terminator's and instructions' block refs.
[[nodiscard]] AlVal xa_air_opt_kb_sp_succs(auto fblk) {
  const auto term = al_nth(int64_t{3}, fblk);
  return xa_air_opt_kb_sp_inst_refs(
    al_nth(int64_t{2}, fblk),
    al_if((!al_is_null(term)), [&]() { return xa_air_opt_kb_sp_refs(xa_air_term_args(term), nullptr); }, [&]() { return nullptr; })
  );
}

/// Block refs of every instruction operand list in `insts`, prepended to `acc`.
[[nodiscard]] AlVal xa_air_opt_kb_sp_inst_refs(auto insts, auto acc) {
  if (!al_is_pair(insts)) {
    return acc;
  } else {
    return xa_air_opt_kb_sp_inst_refs(
      al_tail(insts),
      xa_air_opt_kb_sp_refs(xa_air_inst_args(al_head(insts)), acc)
    );
  }
}

/// Add block `name` as a predecessor of every name in `ss` in map `pm`.
[[nodiscard]] AlVal xa_air_opt_kb_sp_add_preds(auto ss, auto name, auto pm) {
  if (!al_is_pair(ss)) {
    return pm;
  } else {
    return xa_air_opt_kb_sp_add_preds(
      al_tail(ss),
      name,
      al_put(pm, al_head(ss), al_cons(name, al_get(pm, al_head(ss))))
    );
  }
}

/// Fold finished blocks `fbs` into `(pm . hm)`: predecessor map and handler-block set.
[[nodiscard]] AlVal xa_air_opt_kb_sp_cfg_add(auto fbs, auto pm, auto hm) {
  if (!al_is_pair(fbs)) {
    return al_cons(pm, hm);
  } else {
    const auto fb = al_head(fbs);
    return xa_air_opt_kb_sp_cfg_add(
      al_tail(fbs),
      xa_air_opt_kb_sp_add_preds(xa_air_opt_kb_sp_succs(fb), al_head(fb), pm),
      al_if(al_truthy(xa_air_opt_kb_sp_mem_p("handler", al_nth(int64_t{4}, fb))), [&]() { return al_put(hm, al_head(fb), true); }, [&]() { return hm; })
    );
  }
}

/// Blocks of the finished-block list `fbs` in front of the cell `head`, and whether `head` was reached: `(hit . new)`.
[[nodiscard]] AlVal xa_air_opt_kb_sp_new_blks(auto fbs, auto head, auto acc) {
  if (al_eq(fbs, head)) {
    return al_cons(true, acc);
  } else if (!al_is_pair(fbs)) {
    return al_cons(nullptr, acc);
  } else {
    return xa_air_opt_kb_sp_new_blks(al_tail(fbs), head, al_cons(al_head(fbs), acc));
  }
}

/// CFG summary `(head pm hm)` of the finished blocks of `st`, extended from the cached one: `(cfg . st)`.
[[nodiscard]] AlVal xa_air_opt_kb_sp_cfg(auto st) {
  const auto fbs = xa_air_l_st_fblks(st);
  const auto c = xa_sb_get_val(" sp-cfg", xa_air_opt_kb_sp_km(st));
  if (al_is_pair(c) && al_eq(al_head(c), fbs)) {
    return al_cons(c, st);
  } else {
    const auto nw = xa_air_opt_kb_sp_new_blks(
      fbs,
      al_if(al_is_pair(c), [&]() { return al_head(c); }, [&]() { return nullptr; }),
      nullptr
    );
    const auto keep = al_and(al_is_pair(c), [&]() -> AlVal { return al_head(nw); });
    const auto r = xa_air_opt_kb_sp_cfg_add(
      al_tail(nw),
      al_if(al_truthy(keep), [&]() { return al_nth(int64_t{1}, c); }, [&]() { return AlMap{}; }),
      al_if(al_truthy(keep), [&]() { return al_nth(int64_t{2}, c); }, [&]() { return AlMap{}; })
    );
    const auto nc = al_list(fbs, al_head(r), al_tail(r));
    return al_cons(nc, xa_air_opt_kb_sp_put(" sp-cfg", nc, st));
  }
}

/// Push the names `ps` onto worklist `wl`, skipping `skip`.
[[nodiscard]] AlVal xa_air_opt_kb_sp_push(auto ps, auto skip, auto wl) {
  if (!al_is_pair(ps)) {
    return wl;
  } else if (al_equal(al_head(ps), skip)) {
    return xa_air_opt_kb_sp_push(al_tail(ps), skip, wl);
  } else {
    return xa_air_opt_kb_sp_push(al_tail(ps), skip, al_cons(al_head(ps), wl));
  }
}

/// Backward walk from worklist `wl`: true when every path from `entry` into it crosses the edge `c -> f` (any edge
/// into `f` when `c` is nil); fails on `entry`, a handler, a block without predecessors or exhausted fuel.
[[nodiscard]] AlVal xa_air_opt_kb_sp_walk(auto wl, auto vis, auto c, auto f, auto pm, auto hm, int64_t fuel) {
  if (!al_is_pair(wl)) {
    return true;
  } else if (fuel <= int64_t{0}) {
    return nullptr;
  } else {
    const auto x = al_head(wl);
    if (al_has(vis, x)) {
      return xa_air_opt_kb_sp_walk(al_tail(wl), vis, c, f, pm, hm, fuel);
    } else if (al_has(hm, x)) {
      return nullptr;
    } else if (al_equal(x, f)) {
      return xa_air_opt_kb_sp_walk(
        al_if(al_is_null(c), [&]() { return al_tail(wl); }, [&]() { return xa_air_opt_kb_sp_push(al_get(pm, x), c, al_tail(wl)); }),
        al_put(vis, x, true),
        c,
        f,
        pm,
        hm,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (al_equal(x, "entry")) {
      return nullptr;
    } else if (!(al_is_pair(al_get(pm, x)))) {
      return nullptr;
    } else {
      return xa_air_opt_kb_sp_walk(
        xa_air_opt_kb_sp_push(al_get(pm, x), nullptr, al_tail(wl)),
        al_put(vis, x, true),
        c,
        f,
        pm,
        hm,
        al_fx_sub(fuel, int64_t{1})
      );
    }
  }
}

/// Whether proof scope `c`/`f` covers the open block of `st`: `(bool . st)`.
[[nodiscard]] AlVal xa_air_opt_kb_sp_dom_p(auto c, auto f, auto st) {
  const auto b = xa_air_l_st_bname(st);
  if (al_eq(c, al_sym("all"))) {
    return al_cons(true, st);
  } else if ((!al_is_str(b)) ||
    (!al_is_str(f)) ||
    al_truthy(xa_air_opt_kb_sp_mem_p("handler", xa_air_l_st_battrs(st)))) {
    return al_cons(nullptr, st);
  } else if (al_is_null(c) && al_equal(b, f)) {
    return al_cons(true, st);
  } else {
    const auto cr = xa_air_opt_kb_sp_cfg(st);
    return al_cons(xa_air_opt_kb_sp_walk(
      al_list(b),
      AlMap{},
      c,
      f,
      al_nth(int64_t{1}, al_head(cr)),
      al_nth(int64_t{2}, al_head(cr)),
      int64_t{256}
    ), al_tail(cr));
  }
}

/// First proof in `ps` of kind `kind` (and shape `nf`/`tag` unless `nf` is nil) covering the open block: `(p . st)`.
[[nodiscard]] AlVal xa_air_opt_kb_sp_find_loop(auto ps, auto kind, auto nf, auto tag, auto st) {
  if (!al_is_pair(ps)) {
    return al_cons(nullptr, st);
  } else {
    const auto p = al_head(ps);
    if (al_eq(al_head(p), kind) &&
      (al_is_null(nf) ||
        (al_equal(al_nth(int64_t{1}, p), nf) && al_equal(al_nth(int64_t{2}, p), tag)))) {
      const auto dr = xa_air_opt_kb_sp_dom_p(al_nth(int64_t{3}, p), al_nth(int64_t{4}, p), st);
      if (al_truthy(al_head(dr))) {
        return al_cons(p, al_tail(dr));
      } else {
        return xa_air_opt_kb_sp_find_loop(al_tail(ps), kind, nf, tag, al_tail(dr));
      }
    } else {
      return xa_air_opt_kb_sp_find_loop(al_tail(ps), kind, nf, tag, st);
    }
  }
}

/// First proof of SSA value `v` of kind `kind` covering the open block, as `(proof-or-nil . st)`.
[[nodiscard]] AlVal xa_air_opt_kb_sp_find(auto v, auto kind, auto nf, auto tag, auto st) {
  if (al_is_str(v)) {
    return xa_air_opt_kb_sp_find_loop(
      xa_sb_get_val(xa_air_opt_kb_sp_key(v), xa_air_opt_kb_sp_km(st)),
      kind,
      nf,
      tag,
      st
    );
  } else {
    return al_cons(nullptr, st);
  }
}

/// `(nf . tag)` of a nullable exact boxed struct guard descriptor `(opt (struct nf tag))`, else nil.
[[nodiscard]] AlVal xa_air_opt_kb_sp_opt_struct(auto gk) {
  if (al_is_pair(gk) && al_eq(al_head(gk), al_sym("opt"))) {
    const auto d = xa_air_l_gk_opt_inner(gk);
    if (al_is_pair(d) &&
      al_eq(al_head(d), al_sym("struct")) &&
      al_is_int(al_nth(int64_t{1}, d)) &&
      al_is_str(al_nth(int64_t{2}, d))) {
      return al_cons(al_nth(int64_t{1}, d), al_nth(int64_t{2}, d));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// `xa-air-l-finish-args` for a planned call: a covering `st` proof proves an -O2 accessor's argument (a temporary
/// `xa-air-l-sacc-key` entry), and an `sp-call` frame records the proofs the returning call yields.
[[nodiscard]] AlVal xa_air_opt_kb_sp_call(auto ctag, auto cdata, auto vnames, auto env, auto kstk, auto st) {
  const auto cf = al_eq(ctag, al_sym("call-fn"));
  const auto sacc = al_if(al_truthy(cf), [&]() { return xa_air_l_nth_or_nil(cdata, int64_t{8}); }, [&]() { return nullptr; });
  const auto obj = [&]() -> AlVal {
    if (al_is_pair(sacc) &&
      al_is_pair(vnames) &&
      al_is_null(al_tail(vnames)) &&
      al_is_str(al_head(vnames))) {
      return al_head(vnames);
    } else {
      return nullptr;
    }
  }();
  const auto rgs = al_if(al_truthy(cf), [&]() { return xa_air_l_nth_or_nil(cdata, int64_t{5}); }, [&]() { return nullptr; });
  const auto og = al_if((al_is_pair(rgs) && al_is_null(al_tail(rgs))), [&]() { return xa_air_opt_kb_sp_opt_struct(al_head(rgs)); }, [&]() { return nullptr; });
  if (al_is_null(obj) && al_is_null(og)) {
    return xa_air_l_finish_args(ctag, cdata, vnames, env, kstk, st);
  } else {
    const auto nf = al_if(al_is_null(obj), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, sacc); });
    const auto tag = al_if(al_is_null(obj), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, sacc); });
    const auto pr = al_if((al_is_null(obj) || al_truthy(xa_air_l_sacc_proven_p(obj, nf, tag, st))), [&]() { return al_cons(nullptr, st); }, [&]() { return xa_air_opt_kb_sp_find(obj, al_sym("st"), nf, tag, st); });
    const auto tmp = (!al_is_null(al_head(pr)));
    const auto k = al_if(al_is_null(obj), [&]() { return nullptr; }, [&]() { return xa_air_l_sacc_key(obj); });
    const auto prev = al_if(al_truthy(tmp), [&]() { return xa_sb_get_val(k, xa_air_opt_kb_sp_km(st)); }, [&]() { return nullptr; });
    const auto st1 = al_if(al_truthy(tmp), [&]() { return xa_air_opt_kb_sp_put(k, al_cons(nf, tag), al_tail(pr)); }, [&]() { return al_tail(pr); });
    return xa_air_l_finish_args(
      ctag,
      cdata,
      vnames,
      env,
      al_cons(al_list(al_sym("sp-call"), obj, nf, tag, tmp, og, prev), kstk),
      st1
    );
  }
}

/// Resume after a call planned by xa-air-opt-kb-sp-call: drop its temporary accessor proof, then record that the
/// accessor's argument is its struct where the call returned and that a `(? S)` guarded result is nil or an `S`.
[[nodiscard]] AlVal xa_air_opt_kb_sp_call_done(auto vres, auto fr, auto rem, auto st) {
  const auto obj = al_nth(int64_t{1}, fr);
  const auto og = al_nth(int64_t{5}, fr);
  const auto st1 = al_if(al_truthy(al_nth(int64_t{4}, fr)), [&]() { return xa_air_opt_kb_sp_put(xa_air_l_sacc_key(obj), al_nth(int64_t{6}, fr), st); }, [&]() { return st; });
  const auto b = xa_air_l_st_bname(st1);
  const auto ok = (al_eq(al_head(vres), al_sym("ok")) && al_is_str(b));
  const auto st2 = [&]() -> AlVal {
    if (al_truthy(ok) && al_is_str(obj)) {
      return xa_air_opt_kb_sp_add(
        obj,
        al_sym("st"),
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        nullptr,
        b,
        st1
      );
    } else {
      return st1;
    }
  }();
  const auto st3 = [&]() -> AlVal {
    if (al_truthy(ok) && al_is_pair(og)) {
      return xa_air_opt_kb_sp_add(
        al_nth(int64_t{1}, vres),
        al_sym("ost"),
        al_head(og),
        al_tail(og),
        al_sym("all"),
        nullptr,
        st2
      );
    } else {
      return st2;
    }
  }();
  return xa_air_l_cont(vres, rem, st3);
}

/// Before the branch on `(h.null? v)` closes the open block: a covering `ost` proof of `v` becomes an `st` proof on
/// the edge to the non-nil target `nn-b` (none when both targets coincide).
[[nodiscard]] AlVal xa_air_opt_kb_sp_narrow(auto v, auto nn_b, auto nil_b, auto st) {
  if ((!al_is_str(v)) ||
    al_equal(nn_b, nil_b) ||
    (!al_is_str(xa_air_l_st_bname(st))) ||
    al_is_null(xa_sb_get_val(xa_air_opt_kb_sp_key(v), xa_air_opt_kb_sp_km(st)))) {
    return st;
  } else {
    const auto pr = xa_air_opt_kb_sp_find(v, al_sym("ost"), nullptr, nullptr, st);
    if (al_is_null(al_head(pr))) {
      return al_tail(pr);
    } else {
      return xa_air_opt_kb_sp_add(
        v,
        al_sym("st"),
        al_nth(int64_t{1}, al_head(pr)),
        al_nth(int64_t{2}, al_head(pr)),
        xa_air_l_st_bname(st),
        nn_b,
        al_tail(pr)
      );
    }
  }
}

/// `(nf . tag)` when `e` is the synthesized boxed struct shape test `(and (__xa_plain_vec_p p) (__xa_b_fx=
/// (__xa_b_vec-len p) K) (__xa_b_eq (__xa_b_vec-ref p 0) (quote TAG)))` of symbol `p` (nf = K - 1), else nil.
[[nodiscard]] AlVal xa_air_opt_kb_sp_shape(auto e, auto p) {
  if (al_truthy(xa_air_proper_list_p(e)) &&
    (xa_list_len(e) == int64_t{4}) &&
    al_eq(al_head(e), al_sym("and"))) {
    const auto a = al_nth(int64_t{1}, e);
    const auto b = al_nth(int64_t{2}, e);
    const auto c = al_nth(int64_t{3}, e);
    if (al_equal(a, al_list(al_sym("__xa_plain_vec_p"), p)) &&
      al_truthy(xa_air_proper_list_p(b)) &&
      (xa_list_len(b) == int64_t{3}) &&
      al_eq(al_head(b), al_sym("__xa_b_fx=")) &&
      al_equal(al_nth(int64_t{1}, b), al_list(al_sym("__xa_b_vec-len"), p)) &&
      al_is_int(al_nth(int64_t{2}, b)) &&
      (!(al_is_f64(al_nth(int64_t{2}, b)))) &&
      (al_nth(int64_t{2}, b) >= int64_t{1}) &&
      al_truthy(xa_air_proper_list_p(c)) &&
      (xa_list_len(c) == int64_t{3}) &&
      al_eq(al_head(c), al_sym("__xa_b_eq")) &&
      al_equal(al_nth(int64_t{1}, c), al_list(al_sym("__xa_b_vec-ref"), p, int64_t{0})) &&
      al_truthy(xa_air_proper_list_p(al_nth(int64_t{2}, c))) &&
      (xa_list_len(al_nth(int64_t{2}, c)) == int64_t{2}) &&
      al_eq(al_head(al_nth(int64_t{2}, c)), al_sym("quote")) &&
      al_is_sym(al_nth(int64_t{1}, al_nth(int64_t{2}, c))) &&
      (!(al_is_null(al_nth(int64_t{1}, al_nth(int64_t{2}, c)))))) {
      return al_cons(al_fx_sub(al_nth(int64_t{2}, b), int64_t{1}), al_str(al_nth(int64_t{1}, al_nth(int64_t{2}, c))));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Record the shape proof an `if` test `tst` gives its then block `thn-b`: `(or (__xa_b_null p) SHAPE)` proves the
/// value of symbol `p` nil or the struct (`ost`), `SHAPE` alone proves the struct (`st`).
[[nodiscard]] AlVal xa_air_opt_kb_sp_guard(auto tst, auto env, auto thn_b, auto st) {
  const auto orp = al_and(
    xa_air_proper_list_p(tst),
    [&]() -> AlVal {
      return al_and(
        (xa_list_len(tst) == int64_t{3}),
        [&]() -> AlVal {
          return al_and(
            al_eq(al_head(tst), al_sym("or")),
            [&]() -> AlVal {
              return al_and(
                xa_air_proper_list_p(al_nth(int64_t{1}, tst)),
                [&]() -> AlVal {
                  return ((xa_list_len(al_nth(int64_t{1}, tst)) == int64_t{2}) &&
                    al_eq(al_head(al_nth(int64_t{1}, tst)), al_sym("__xa_b_null")));
                }
              );
            }
          );
        }
      );
    }
  );
  const auto p = [&]() -> AlVal {
    if (al_truthy(orp)) {
      return al_nth(int64_t{1}, al_nth(int64_t{1}, tst));
    } else if (al_truthy(xa_air_proper_list_p(tst)) &&
      (xa_list_len(tst) == int64_t{4}) &&
      al_is_pair(al_nth(int64_t{1}, tst))) {
      return al_nth(int64_t{1}, al_nth(int64_t{1}, tst));
    } else {
      return nullptr;
    }
  }();
  const auto s = [&]() -> AlVal {
    if (al_is_sym(p) && (!al_is_null(p)) && (!(al_eq(p, true)))) {
      return xa_air_opt_kb_sp_shape(
        al_if(al_truthy(orp), [&]() { return al_nth(int64_t{2}, tst); }, [&]() { return tst; }),
        p
      );
    } else {
      return nullptr;
    }
  }();
  const auto v = al_if(al_is_null(s), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_str(p), env); });
  if (al_is_str(v)) {
    return xa_air_opt_kb_sp_add(
      v,
      (al_truthy(orp) ? al_sym("ost") : al_sym("st")),
      al_head(s),
      al_tail(s),
      nullptr,
      thn_b,
      st
    );
  } else {
    return st;
  }
}

/// True when `op` is a 100% pure, non-memory, non-trapping AIR-L op safe to sink down the dominator tree.
// local
[[nodiscard]] AlVal xa_air_cs_pure_op_p(auto op) {
  const auto n = al_len(op);
  if (n < int64_t{4}) {
    return nullptr;
  } else {
    const auto c0 = al_at_c<0>(op);
    const auto c2 = al_at_c<2>(op);
    if (c0 == int64_t{104}) {
      return al_equal(op, "h.const");
    } else if (!((c0 == int64_t{108}) && (al_at_c<1>(op) == int64_t{46}))) {
      return nullptr;
    } else if (c2 == int64_t{97}) {
      return (al_equal(op, "l.add") || al_equal(op, "l.and"));
    } else if (c2 == int64_t{101}) {
      return al_equal(op, "l.eq");
    } else if (c2 == int64_t{102}) {
      return al_equal(op, "l.fix.word");
    } else if (c2 == int64_t{103}) {
      return (al_equal(op, "l.gt") || al_equal(op, "l.ge"));
    } else if (c2 == int64_t{108}) {
      return (al_equal(op, "l.lt") || al_equal(op, "l.le"));
    } else if (c2 == int64_t{110}) {
      return (al_equal(op, "l.ne") || al_equal(op, "l.neg") || al_equal(op, "l.not"));
    } else if (c2 == int64_t{111}) {
      return al_equal(op, "l.or");
    } else if (c2 == int64_t{115}) {
      return (al_equal(op, "l.shl") ||
        al_equal(op, "l.sar") ||
        al_equal(op, "l.shr") ||
        al_equal(op, "l.sub") ||
        al_equal(op, "l.sext"));
    } else if (c2 == int64_t{116}) {
      return al_equal(op, "l.trunc");
    } else if (c2 == int64_t{117}) {
      return (al_equal(op, "l.ult") ||
        al_equal(op, "l.ule") ||
        al_equal(op, "l.ugt") ||
        al_equal(op, "l.uge"));
    } else if (c2 == int64_t{118}) {
      return al_equal(op, "l.val.bits");
    } else if (c2 == int64_t{120}) {
      return al_equal(op, "l.xor");
    } else if (c2 == int64_t{122}) {
      return al_equal(op, "l.zext");
    } else {
      return nullptr;
    }
  }
}

/// Count `'var` operands in `ops`.
// local
[[nodiscard]] AlVal xa_air_cs_var_cnt(auto ops, int64_t acc) {
  if (al_is_null(ops)) {
    return acc;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("var"))) {
    return xa_air_cs_var_cnt(al_tail(ops), al_fx_add(acc, int64_t{1}));
  } else {
    return xa_air_cs_var_cnt(al_tail(ops), acc);
  }
}

/// Update `ub-m` (`var -> (map blk-id -> count)`) adding `delta` (`+1` or `-1`) at block `b` for each `'var` in `ops`.
// local
[[nodiscard]] AlVal xa_air_cs_add_ops(auto ops, int64_t b, int64_t delta, auto ub_m) {
  if (al_is_null(ops)) {
    return ub_m;
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("var"))) {
      const auto vn = xa_air_v_op_arg1(op);
      const auto bm0 = al_get(ub_m, vn);
      const auto bm = al_if(al_is_null(bm0), [&]() { return AlMap{}; }, [&]() { return bm0; });
      const auto c0 = [&]() -> AlVal {
        const auto v = al_get(bm, b);
        if (al_is_null(v)) {
          return int64_t{0};
        } else {
          return v;
        }
      }();
      const auto c1 = al_fx_add(c0, delta);
      const auto bm1 = al_if((c1 <= int64_t{0}), [&]() { return al_del(bm, b); }, [&]() { return al_put(bm, b, c1); });
      return xa_air_cs_add_ops(al_tail(ops), b, delta, al_put(ub_m, vn, bm1));
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_cs_add_ops(xa_append_fast(al_nth(int64_t{2}, op), al_tail(ops)), b, delta, ub_m);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_cs_add_ops(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), b, delta, ub_m);
    } else {
      return xa_air_cs_add_ops(al_tail(ops), b, delta, ub_m);
    }
  }
}

/// Build initial `ub-m` across all blocks in `rpo`.
// local
[[nodiscard]] AlVal xa_air_cs_build_ub(auto rpo, std::vector<AlVal> blocks, auto ub_m) {
  if (al_is_null(rpo)) {
    return ub_m;
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto m1 = xa_air_cs_build_ub_is(iv, int64_t{0}, al_len(iv), b, ub_m);
    const auto tm = xa_air_blk_term(blk);
    const auto m2 = al_if(al_is_null(tm), [&]() { return m1; }, [&]() { return xa_air_cs_add_ops(xa_air_term_args(tm), b, int64_t{1}, m1); });
    return xa_air_cs_build_ub(al_tail(rpo), blocks, m2);
  }
}

/// Records per-block operand use counts from instruction vector `iv` into `ub-m`.
// local
[[nodiscard]] AlVal xa_air_cs_build_ub_is(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto ub_m) {
  if (i >= n) {
    return ub_m;
  } else {
    return xa_air_cs_build_ub_is(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      xa_air_cs_add_ops(xa_air_inst_args(al_vec_ref(iv, i)), b, int64_t{1}, ub_m)
    );
  }
}

/// Collect natural-loop back-edge sources grouped by header block ID `h -> (list u ...)`.
// local
[[nodiscard]] AlVal xa_air_cs_back_edges(auto rpo, std::vector<AlVal> blocks, auto blkidx, auto idom, auto acc) {
  if (al_is_null(rpo)) {
    return acc;
  } else {
    const auto u = al_head(rpo);
    const auto tm = xa_air_blk_term(al_vec_ref(blocks, u));
    const auto acc1 = al_if(al_is_null(tm), [&]() { return acc; }, [&]() { return xa_air_cs_be_ops(xa_air_term_args(tm), u, blkidx, idom, acc); });
    return xa_air_cs_back_edges(al_tail(rpo), blocks, blkidx, idom, acc1);
  }
}

/// Collects retreating back-edges `b -> h` from terminator operands `ops` using dominator relation `idom`.
// local
[[nodiscard]] AlVal xa_air_cs_be_ops(auto ops, int64_t u, auto blkidx, auto idom, auto acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("blk-ref"))) {
      const auto h = al_get(blkidx, al_str(xa_air_v_op_arg1(op)));
      return xa_air_cs_be_ops(
        al_tail(ops),
        u,
        blkidx,
        idom,
        al_if(((!al_is_null(h)) && al_truthy(xa_air_v_dom_p(h, u, idom))), [&]() { return al_put(acc, h, al_cons(u, al_get(acc, h))); }, [&]() { return acc; })
      );
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_cs_be_ops(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), u, blkidx, idom, acc);
    } else {
      return xa_air_cs_be_ops(al_tail(ops), u, blkidx, idom, acc);
    }
  }
}

/// Compute exact natural-loop nesting depth per block ID from header -> back-edge-srcs map `be-m`.
// local
[[nodiscard]] AlVal xa_air_cs_loop_depths(auto hdrs, auto be_m, auto preds_m, auto dm) {
  if (al_is_null(hdrs)) {
    return dm;
  } else {
    const auto h = al_head(hdrs);
    const auto body = xa_air_cs_loop_bfs(al_get(be_m, h), h, preds_m, al_put(AlMap{}, h, true));
    return xa_air_cs_loop_depths(
      al_tail(hdrs),
      be_m,
      preds_m,
      xa_air_cs_inc_depth(al_map_keys(body), dm)
    );
  }
}

/// Computes the natural-loop block set of header `h` by reverse BFS from its back-edge sources.
// local
[[nodiscard]] AlVal xa_air_cs_loop_bfs(auto wl, int64_t h, auto preds_m, auto seen) {
  if (al_is_null(wl)) {
    return seen;
  } else {
    const auto x = al_head(wl);
    if (al_has(seen, x)) {
      return xa_air_cs_loop_bfs(al_tail(wl), h, preds_m, seen);
    } else {
      return xa_air_cs_loop_bfs(
        xa_append_fast(al_get(preds_m, x), al_tail(wl)),
        h,
        preds_m,
        al_put(seen, x, true)
      );
    }
  }
}

/// Increments loop nesting depth in `dm` for every block in one natural loop body.
// local
[[nodiscard]] AlVal xa_air_cs_inc_depth(auto ks, auto dm) {
  if (al_is_null(ks)) {
    return dm;
  } else {
    const auto k = al_head(ks);
    return xa_air_cs_inc_depth(
      al_tail(ks),
      al_put(dm, k, al_fx_add([&]() -> AlVal {
        const auto v = al_get(dm, k);
        if (al_is_null(v)) {
          return int64_t{0};
        } else {
          return v;
        }
      }(), int64_t{1}))
    );
  }
}

/// Dominator-tree LCA of block IDs `a` and `b` using `idom` and `rpo-pos`.
// local
[[nodiscard]] AlVal xa_air_cs_lca2(int64_t a, int64_t b, auto idom, auto rpo_pos) {
  if (a == b) {
    return a;
  } else if (al_get(rpo_pos, a) > al_get(rpo_pos, b)) {
    return xa_air_cs_lca2(al_narrow<int64_t>(al_get(idom, a)), b, idom, rpo_pos);
  } else {
    return xa_air_cs_lca2(a, al_narrow<int64_t>(al_get(idom, b)), idom, rpo_pos);
  }
}

/// Computes the dominator-tree LCA of a non-empty list of user block ids.
// local
[[nodiscard]] AlVal xa_air_cs_lca_list(auto bs, auto cur, auto idom, auto rpo_pos) {
  if (al_is_null(bs)) {
    return cur;
  } else {
    return xa_air_cs_lca_list(
      al_tail(bs),
      xa_air_cs_lca2(al_narrow<int64_t>(cur), al_head(bs), idom, rpo_pos),
      idom,
      rpo_pos
    );
  }
}

/// Sink pure instructions in reverse-RPO + reverse-inst order down to their dominator-tree LCA target `T`.
/// True when `iv` contains a `call.rt` to `rt_fbip_*_vec_set` (never sink into PTW vector-set fallback blocks before PTW runs!).
// local
[[nodiscard]] AlVal xa_air_cs_has_fbip_p(std::vector<AlVal> iv, int64_t i, int64_t n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (al_equal(op, "call.rt") &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
      al_truthy([&]() -> AlVal {
        const auto rn = al_str(xa_air_v_op_arg1(al_head(as)));
        return (al_equal(rn, "rt_fbip_i32_vec_set") ||
          al_equal(rn, "rt_fbip_i64_vec_set") ||
          al_equal(rn, "rt_fbip_u8_vec_set") ||
          al_equal(rn, "rt_fbip_f64_vec_set") ||
          al_equal(rn, "rt_fbip_f32_vec_set") ||
          al_equal(rn, "rt_fbip_vec_set"));
      }())) {
      return true;
    } else {
      return xa_air_cs_has_fbip_p(iv, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// True when `attrs` contains only ordinary fixnum/tag0 annotations (excludes CT/secret or special attributes).
// local
[[nodiscard]] AlVal xa_air_cs_attrs_ok_p(auto attrs) {
  if (al_is_null(attrs)) {
    return true;
  } else if (al_is_pair(al_head(attrs)) &&
    al_truthy([&]() -> AlVal {
      const auto k = al_str(al_head(al_head(attrs)));
      return (al_equal(k, "k0") || al_equal(k, "k1") || al_equal(k, "tag0"));
    }())) {
    return xa_air_cs_attrs_ok_p(al_tail(attrs));
  } else {
    return nullptr;
  }
}

/// True when any block in `blocks[b..nb)` contains `h.arena.exit` (prevents sinking any load across an arena exit).
// local
[[nodiscard]] AlVal xa_air_cs_has_aexit_p(std::vector<AlVal> blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blocks, b));
    if (al_truthy(xa_air_cs_blk_aexit_p(iv, int64_t{0}, al_len(iv)))) {
      return true;
    } else {
      return xa_air_cs_has_aexit_p(blocks, al_fx_add(b, int64_t{1}), nb);
    }
  }
}

/// Scans one block's instructions for `h.arena.exit`.
// local
[[nodiscard]] AlVal xa_air_cs_blk_aexit_p(std::vector<AlVal> iv, int64_t i, int64_t n) {
  if (i >= n) {
    return nullptr;
  } else if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(iv, i))), "h.arena.exit")) {
    return true;
  } else {
    return xa_air_cs_blk_aexit_p(iv, al_fx_add(i, int64_t{1}), n);
  }
}

/// Walks blocks in reverse RPO, sinking eligible pure instructions toward their user-block LCA.
// local
[[nodiscard]] AlVal xa_air_cs_rrpo(auto rrpo, std::vector<AlVal> blocks, auto valtbl, auto nomv, auto has_aexit, auto idom, auto rpo_pos, auto dm, auto frefs, auto ub_m, auto sunk_m, auto keep_m, auto chg) {
  if (al_is_null(rrpo)) {
    return al_list(sunk_m, keep_m, chg);
  } else {
    const auto b = al_head(rrpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto db = [&]() -> AlVal {
      const auto v = al_get(dm, b);
      if (al_is_null(v)) {
        return int64_t{0};
      } else {
        return v;
      }
    }();
    const auto r = xa_air_cs_scan_blk(
      iv,
      al_fx_sub(al_len(iv), int64_t{1}),
      b,
      db,
      blocks,
      valtbl,
      nomv,
      has_aexit,
      idom,
      rpo_pos,
      dm,
      frefs,
      ub_m,
      sunk_m,
      nullptr,
      nullptr
    );
    return xa_air_cs_rrpo(
      al_tail(rrpo),
      blocks,
      valtbl,
      nomv,
      has_aexit,
      idom,
      rpo_pos,
      dm,
      frefs,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_if(al_truthy(al_nth(int64_t{3}, r)), [&]() { return al_put(keep_m, b, al_nth(int64_t{2}, r)); }, [&]() { return keep_m; }),
      al_or(chg, [&]() -> AlVal { return al_nth(int64_t{3}, r); })
    );
  }
}

/// Scans block `b` backward and sinks pure single-result instructions into dominated colder/lower-depth blocks.
// local
[[nodiscard]] AlVal xa_air_cs_scan_blk(std::vector<AlVal> iv, int64_t i, int64_t b, int64_t db, std::vector<AlVal> blocks, auto valtbl, auto nomv, auto has_aexit, auto idom, auto rpo_pos, auto dm, auto frefs, auto ub_m, auto sunk_m, auto kept, auto bchg) {
  if (i < int64_t{0}) {
    return al_list(ub_m, sunk_m, kept, bchg);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto imm_str_len = al_and(
      (!al_truthy(has_aexit)),
      [&]() -> AlVal {
        return al_and(
          al_equal(op, "l.load"),
          [&]() -> AlVal {
            return al_and(
              (xa_list_len(as) == int64_t{3}),
              [&]() -> AlVal {
                return al_and(
                  al_equal(al_nth(int64_t{2}, as), sexp(al_sym("imm-i"), int64_t{6})),
                  [&]() -> AlVal {
                    return xa_air_opt_licm_vec_len_args_p(as, valtbl);
                  }
                );
              }
            );
          }
        );
      }
    );
    const auto one = al_and(
      al_is_pair(dsts),
      [&]() -> AlVal {
        return al_and(
          al_is_null(al_tail(dsts)),
          [&]() -> AlVal {
            return al_and(
              al_is_null(xa_air_inst_facts(ins)),
              [&]() -> AlVal {
                return al_and(
                  xa_air_cs_attrs_ok_p(xa_air_inst_attrs(ins)),
                  [&]() -> AlVal {
                    return al_or(xa_air_cs_pure_op_p(op), [&]() -> AlVal { return imm_str_len; });
                  }
                );
              }
            );
          }
        );
      }
    );
    const auto d0 = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    const auto dty = al_if(al_truthy(one), [&]() { return al_str(xa_air_v_dst_type(al_head(dsts))); }, [&]() { return ""; });
    const auto bm = al_if((al_truthy(one) && (!(al_has(frefs, d0)))), [&]() { return al_get(ub_m, d0); }, [&]() { return nullptr; });
    const auto uks = al_if(((!al_is_null(bm)) && (al_len(bm) > int64_t{0})), [&]() { return al_map_keys(bm); }, [&]() { return nullptr; });
    const auto tgt = al_if(al_is_pair(uks), [&]() { return xa_air_cs_lca_list(al_tail(uks), al_head(uks), idom, rpo_pos); }, [&]() { return nullptr; });
    const auto dt = [&]() -> AlVal {
      if (al_is_null(tgt)) {
        return int64_t{9999};
      } else {
        const auto v = al_get(dm, tgt);
        if (al_is_null(v)) {
          return int64_t{0};
        } else {
          return v;
        }
      }
    }();
    const auto tblk = al_if(al_is_null(tgt), [&]() { return nullptr; }, [&]() { return al_vec_ref(blocks, tgt); });
    const auto tattrs = al_if(al_is_null(tblk), [&]() { return nullptr; }, [&]() { return xa_air_blk_attrs(tblk); });
    const auto ok = al_and(
      (!al_is_null(tgt)),
      [&]() -> AlVal {
        return al_and(
          (!(tgt == b)),
          [&]() -> AlVal {
            return al_and(
              (dt <= db),
              [&]() -> AlVal {
                return al_and(
                  xa_air_v_dom_p(b, tgt, idom),
                  [&]() -> AlVal {
                    return al_and(
                      al_or(nomv, [&]() -> AlVal { return ((dt < db) || (!(al_equal(dty, "val")))); }),
                      [&]() -> AlVal {
                        return al_and(
                          (!(al_truthy(xa_air_v_has_attr_p(tattrs, "handler")))),
                          [&]() -> AlVal {
                            return al_and(
                              (!(al_truthy(xa_air_r1_blk_pinned_uses_p(blocks, tgt, d0)))),
                              [&]() -> AlVal {
                                return al_and(
                                  (!(al_truthy(xa_air_cs_has_fbip_p(xa_air_blk_insts(tblk), int64_t{0}, al_len(xa_air_blk_insts(tblk)))))),
                                  [&]() -> AlVal {
                                    return al_or(
                                      (dt < db),
                                      [&]() -> AlVal {
                                        return al_or(
                                          xa_air_v_has_attr_p(tattrs, "cold"),
                                          [&]() -> AlVal {
                                            return xa_air_v_has_attr_p(tattrs, "pwf-cold");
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
    if (al_truthy(ok)) {
      const auto ub1 = xa_air_cs_add_ops(as, tgt, int64_t{1}, xa_air_cs_add_ops(as, b, int64_t{-1}, ub_m));
      const auto sm1 = al_put(sunk_m, tgt, al_cons(ins, al_get(sunk_m, tgt)));
      return xa_air_cs_scan_blk(
        iv,
        al_fx_sub(i, int64_t{1}),
        b,
        db,
        blocks,
        valtbl,
        nomv,
        has_aexit,
        idom,
        rpo_pos,
        dm,
        frefs,
        ub1,
        sm1,
        kept,
        true
      );
    } else {
      return xa_air_cs_scan_blk(
        iv,
        al_fx_sub(i, int64_t{1}),
        b,
        db,
        blocks,
        valtbl,
        nomv,
        has_aexit,
        idom,
        rpo_pos,
        dm,
        frefs,
        ub_m,
        sunk_m,
        al_cons(ins, kept),
        bchg
      );
    }
  }
}

/// Rebuilds the block vector by removing sunk instructions from source blocks and inserting them after target pinned prefixes.
// local
[[nodiscard]] AlVal xa_air_cs_rebuild_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto sunk_m, auto keep_m, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto sk = al_get(sunk_m, b);
    const auto has_k = al_has(keep_m, b);
    return xa_air_cs_rebuild_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      sunk_m,
      keep_m,
      al_cons([&]() -> AlVal {
        if (al_is_null(sk) && (!al_truthy(has_k))) {
          return blk;
        } else {
          const auto body = [&]() -> AlVal {
            if (al_truthy(has_k)) {
              return al_get(keep_m, b);
            } else {
              return al_reverse(xa_air_opt_gvn_prefix(
                xa_air_blk_insts(blk),
                int64_t{0},
                al_len(xa_air_blk_insts(blk)),
                nullptr
              ));
            }
          }();
          const auto nins = xa_air_list_to_vec(al_if(al_is_null(sk), [&]() { return body; }, [&]() { return xa_air_r1_prepend_list(sk, body); }));
          return xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            nins,
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
          );
        }
      }(), acc)
    );
  }
}

/// `-O2` general pure cold/exit code sinking pass: sinks pure non-memory ops to dominator-tree LCA (`depth[T] <= depth[B]`).
[[nodiscard]] AlVal xa_air_opt_l_cold_sink_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  if ((nb <= int64_t{2}) ||
    (!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb)) ||
    al_truthy(xa_air_cs_has_aexit_p(blocks, int64_t{0}, nb))) {
    return fn;
  } else {
    const auto blkidx = xa_air_fn_blkidx(fn);
    const auto pri = xa_air_opt_blks_pri(blocks, blkidx);
    const auto preds_m = al_nth(int64_t{0}, pri);
    const auto rpo = al_nth(int64_t{1}, pri);
    const auto idom = al_nth(int64_t{2}, pri);
    if ((!(xa_list_len(rpo) == nb)) || al_truthy(xa_air_opt_rpo_has_hcase_p(rpo, blocks))) {
      return fn;
    } else {
      const auto rpo_pos = xa_air_opt_build_rpo_num(rpo, int64_t{0}, AlMap{});
      const auto be_m = xa_air_cs_back_edges(rpo, blocks, blkidx, idom, AlMap{});
      const auto dm = xa_air_cs_loop_depths(al_map_keys(be_m), be_m, preds_m, AlMap{});
      const auto frefs = xa_air_uiv_fact_refs(
        fn,
        blocks,
        int64_t{0},
        nb,
        xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), AlMap{})
      );
      const auto ub_m = xa_air_cs_build_ub(rpo, blocks, AlMap{});
      const auto nomv = xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "sv-nomv");
      const auto has_aexit = xa_air_cs_has_aexit_p(blocks, int64_t{0}, nb);
      const auto r = xa_air_cs_rrpo(
        al_reverse(rpo),
        blocks,
        xa_air_fn_valtbl(fn),
        nomv,
        has_aexit,
        idom,
        rpo_pos,
        dm,
        frefs,
        ub_m,
        AlMap{},
        AlMap{},
        nullptr
      );
      if (!(al_truthy(al_nth(int64_t{2}, r)))) {
        return fn;
      } else {
        return xa_air_opt_rebuild_fn_bi(
          fn,
          xa_air_cs_rebuild_blks(
            blocks,
            int64_t{0},
            nb,
            al_nth(int64_t{0}, r),
            al_nth(int64_t{1}, r),
            nullptr
          ),
          blkidx
        );
      }
    }
  }
}

