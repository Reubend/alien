// [Alien pure view (cpp) | 254 fns, 0 structs | 32 effectful]
// effects: sys-exec=2, xa-jit-call=1, io=5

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
inline std::string al_format_sexp(const AlVal&) { return {}; }
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }
inline std::vector<std::string> al_sys_argv() { return {}; }
inline int64_t al_sys_unlink(const std::string&) { return 0; }
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_trm_trait_method_names_loop(auto ms, auto acc);
[[nodiscard]] AlVal xa_trm_keep_impls(auto mod);
[[nodiscard]] AlVal xa_xif_name_in_p(auto hn, auto names);
[[nodiscard]] AlVal xa_xif_union_type_arg_p(auto p0, auto ment_res);
[[nodiscard]] AlVal xa_xif_canon_vlin_raw1(auto ty);
[[nodiscard]] AlVal xa_xif_null_body(auto isgen, auto params, auto body);
[[nodiscard]] AlVal xa_xif_null_lit_p(auto b);
[[nodiscard]] AlVal xa_xif_def_shape_ok_p(auto f);
[[nodiscard]] AlVal xa_xif_strip_def(auto f);
[[nodiscard]] AlVal xa_xao_iface_core(auto forms0, auto ifm, auto pins, auto partial, auto xme_p);
[[nodiscard]] AlVal xa_xif_pick_item_metas(auto items, auto acc);
[[nodiscard]] AlVal xa_xif_dbase_pin_item_p(auto it);
[[nodiscard]] AlVal xa_xif_pick_dbase_pins(auto items, auto acc);
[[nodiscard]] AlVal xa_xif_record_xnull(auto name, auto sname, auto rawparams, auto body, auto mod);
[[nodiscard]] AlVal xa_xif_record_rest(auto name, auto ridx, auto mod);
[[nodiscard]] AlVal xa_xif_put_extft(auto name, auto ptypes, auto rtype, auto hastyp, auto mod);
[[nodiscard]] AlVal xa_xif_stub_raw_types(auto stub);
[[nodiscard]] AlVal xa_xif_param_raw_types(auto ps, auto acc);
[[nodiscard]] AlVal xa_xif_scan_unit(auto forms, auto objid, auto items, auto ifm, auto privmap, auto mod);
[[nodiscard]] AlVal xa_ir_enc_tile_loop(auto insts, auto pos, auto lbls, auto acc);
[[nodiscard]] AlVal xa_xif_sha_hex_loop(auto hs, auto acc);
[[nodiscard]] AlVal xa_xif_abi_item_p(auto it);
[[nodiscard]] AlVal xa_xif_abi_any_p(auto items);
[[nodiscard]] AlVal xa_xif_abi_st_set(auto m, auto k, auto f);
[[nodiscard]] AlVal xa_xif_abi_st_set_loop(auto fs, auto k, auto f, auto acc);
[[nodiscard]] AlVal xa_xif_abi_st_fails(auto cs, auto acc);
[[nodiscard]] AlVal xa_xao_mod_export_syms(auto xs, auto acc);

/// Emit the stdlib runtime-bridge hook trampolines (`xfn___xa_*` -> `xfn:xa-std-*`) for an x86-64 AIR XAO unit
/// when forced (the `std_` module) or when the unit itself defines `xa-std-parse-lisp`.
[[nodiscard]] AlVal xa_xao_opt_hooks_air_x64(auto local_set, auto force) {
  if (!(al_truthy(force) || (!(al_is_null(xa_sb_get("xa-std-parse-lisp", local_set)))))) {
    return nullptr;
  } else {
    return al_reverse(xa_asm(
      nullptr,
      label("xfn___xa_parse_lisp"),
      jmp("xfn:xa-std-parse-lisp"),
      label("xfn___xa_format_sexp"),
      jmp("xfn:xa-std-format-sexp"),
      label("xfn___xa_format_program"),
      jmp("xfn:xa-std-format-program"),
      label("xfn___xa_sort_keys"),
      jmp("xfn:xa-std-sort-keys"),
      label("xfn___xa_f64_parse"),
      jmp("xfn:xa-std-f64-parse")
    ));
  }
}

/// Read `-O2` or `--O2` after the compiler's `--` delimiter (nil in Stage-0 where sys-argv is unavailable).
[[nodiscard]] AlVal xa_cli_o2_loop(auto av) {
  if (al_is_null(av)) {
    return nullptr;
  } else if (al_equal(al_head(av), "-O2") || al_equal(al_head(av), "--O2")) {
    return true;
  } else {
    return xa_cli_o2_loop(al_tail(av));
  }
}

/// True when `-O2` or `--O2` was passed after `--` to the native compiler process.
// effects: (!io !try)
[[nodiscard]] AlVal xa_cli_o2_p() {
  const auto r = al_try([=]() -> AlVal {
    return al_sys_argv();
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_pair(al_at_c<1>(r))) {
    return xa_cli_o2_loop(xa_obj_cli_after_dd(al_tail(al_at_c<1>(r))));
  } else {
    return nullptr;
  }
}

/// Scan post-`--` driver flags for `--acr` (preemptive) or `--acr-coop` (cooperative), returning `'acr`, `'acr-coop`, or `nil`.
[[nodiscard]] AlVal xa_cli_acr_loop(auto av, auto mode) {
  if (al_is_null(av)) {
    return mode;
  } else if (al_equal(al_head(av), "--acr-coop")) {
    return xa_cli_acr_loop(al_tail(av), al_sym("acr-coop"));
  } else if (al_equal(al_head(av), "--acr")) {
    return xa_cli_acr_loop(
      al_tail(av),
      al_if(al_eq(mode, al_sym("acr-coop")), [&]() { return mode; }, [&]() { return al_sym("acr"); })
    );
  } else {
    return xa_cli_acr_loop(al_tail(av), mode);
  }
}

/// Read the opt-in ACR mode (`'acr`, `'acr-coop`, or `nil`) after `--` (nil in Stage-0 where sys-argv is unavailable).
// effects: (!io !try)
[[nodiscard]] AlVal xa_cli_acr_mode() {
  const auto r = al_try([=]() -> AlVal {
    return al_sys_argv();
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_pair(al_at_c<1>(r))) {
    return xa_cli_acr_loop(xa_obj_cli_after_dd(al_tail(al_at_c<1>(r))), nullptr);
  } else {
    return nullptr;
  }
}

/// Build `n` synthetic `val` parameter specs `((p0 val) ...)` and populate `valtbl`/`valord` for an external AIR stub.
[[nodiscard]] AlVal xa_xao_acr_stub_params(auto i, auto n, auto ps, auto vt, auto vo) {
  if (i >= n) {
    return al_list(al_reverse(ps), vt, al_reverse(vo));
  } else {
    const auto pnm = al_cat("xp", al_str(i));
    return xa_xao_acr_stub_params(
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_list(pnm, "val"), ps),
      al_put(vt, pnm, al_list("val", "param")),
      al_cons(pnm, vo)
    );
  }
}

/// Build `n` `"val"` return type names and matching `(imm-nil)` return operands for an external AIR stub.
[[nodiscard]] AlVal xa_xao_acr_stub_rets(auto n, auto tys, auto ops) {
  if (n <= int64_t{0}) {
    return al_cons(tys, ops);
  } else {
    return xa_xao_acr_stub_rets(
      al_fx_sub(n, int64_t{1}),
      al_cons("val", tys),
      al_cons(al_list(al_sym("imm-nil")), ops)
    );
  }
}

/// Construct one synthetic 1-block `air-fn` stub matching an `ext-sigs` entry `(arity retcnt capmask)` so
/// `xa-acr-audit-and-rewrite-mod` can verify sibling calls/closures and validate cross-unit ACR hook stubs.
[[nodiscard]] AlVal xa_xao_acr_stub_fn(auto nm, auto sig) {
  const auto ar = al_nth(int64_t{0}, sig);
  const auto rc = al_nth(int64_t{1}, sig);
  const auto cmask = al_nth(int64_t{2}, sig);
  const auto pr = xa_xao_acr_stub_params(int64_t{0}, ar, nullptr, AlMap{}, nullptr);
  const auto nret = [&]() -> AlVal {
    if (rc < int64_t{0}) {
      return int64_t{8};
    } else if (rc > int64_t{1}) {
      return rc;
    } else {
      return int64_t{1};
    }
  }();
  const auto rr = xa_xao_acr_stub_rets(nret, nullptr, nullptr);
  const auto attrs = al_if((rc < int64_t{0}), [&]() { return al_list("var-results"); }, [&]() { return nullptr; });
  const auto blk = xa_air_mk_blk(
    int64_t{0},
    "entry",
    al_nth(int64_t{0}, pr),
    std::vector<AlVal>{},
    xa_air_mk_term("ret", al_tail(rr), nullptr, nullptr),
    nullptr
  );
  return xa_air_mk_fn(
    nm,
    al_nth(int64_t{0}, pr),
    al_head(rr),
    int64_t{0},
    cmask,
    std::vector<AlVal>{blk},
    al_nth(int64_t{1}, pr),
    al_nth(int64_t{2}, pr),
    al_put(AlMap{}, "entry", int64_t{0}),
    attrs
  );
}

/// Convert every entry of `ext-sigs` into a temporary trailing stub `air-fn` for ACR auditing/verification.
[[nodiscard]] AlVal xa_xao_acr_ext_stubs(auto ks, auto ext_sigs, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    const auto k = al_head(ks);
    return xa_xao_acr_ext_stubs(
      al_tail(ks),
      ext_sigs,
      al_cons(xa_xao_acr_stub_fn(k, al_get(ext_sigs, k)), acc)
    );
  }
}

/// Keep the first `n` elements of `xs` in order.
[[nodiscard]] AlVal xa_xao_take_n(auto xs, auto n, auto acc) {
  if ((n <= int64_t{0}) || al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_xao_take_n(al_tail(xs), al_fx_sub(n, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Run ACR auditing, actor/hook rewriting, FFI pointer rematerialization, and preemption-poll insertion on an XAO AIR-L
/// module, using temporary stubs for `ext-sigs` during `xa-acr-audit-and-rewrite-mod` and restoring conservative external
/// call effects afterwards.
[[nodiscard]] AlVal xa_xao_acr_rewrite_lmod(auto lmod, auto cmod0b, auto ext_sigs, auto preempt_p) {
  if (al_truthy(xa_air_rt_mod_uses_jit_p(lmod))) {
    throw std::runtime_error(al_str("acr-compile: JIT-host compilation is not supported by the ACR runtime"));
  } else {
    const auto real_fns = xa_air_mod_funcs(lmod);
    const auto n_real = xa_list_len(real_fns);
    const auto stubs = al_if(al_is_null(ext_sigs), [&]() { return nullptr; }, [&]() { return xa_xao_acr_ext_stubs(al_map_keys(ext_sigs), ext_sigs, nullptr); });
    const auto lmod_ext = [&]() -> AlVal {
      if (al_is_null(stubs)) {
        return lmod;
      } else {
        return xa_air_mk_mod(
          xa_air_mod_name(lmod),
          xa_air_mod_data(lmod),
          xa_append_fast(real_fns, stubs),
          xa_air_mod_attrs(lmod)
        );
      }
    }();
    const auto bclo0 = xa_air_rt_collect_bclo_refs(lmod, cmod0b);
    const auto pr = xa_acr_audit_and_rewrite_mod(lmod_ext, cmod0b, bclo0, preempt_p);
    const auto lmod1 = al_nth(int64_t{0}, pr);
    if (al_is_null(stubs)) {
      return lmod1;
    } else {
      const auto kept = xa_xao_take_n(xa_air_mod_funcs(lmod1), n_real, nullptr);
      const auto fixed = xa_air_l_fix_effects_opts(kept, nullptr);
      return xa_air_mk_mod(
        xa_air_mod_name(lmod1),
        xa_air_mod_data(lmod1),
        fixed,
        xa_air_mod_attrs(lmod1)
      );
    }
  }
}

/// Conservative stack-frame byte bound for one normalized x86-64 function IR list (matching `xa-acr-c-frame-bytes`).
[[nodiscard]] AlVal xa_xao_acr_frame_bytes(auto ir_list, auto acc) {
  if (al_is_null(ir_list)) {
    return acc;
  } else {
    const auto ins = al_head(ir_list);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return int64_t{-1}; });
    const auto add = [&]() -> AlVal {
      if (al_equal(op, int64_t{18}) || al_equal(op, int64_t{20})) {
        return int64_t{8};
      } else if (al_equal(op, int64_t{12})) {
        const auto k = al_nth(int64_t{2}, ins);
        if (al_equal(al_nth(int64_t{1}, ins), int64_t{4}) && al_is_int(k) && (k > int64_t{0})) {
          return k;
        } else {
          return int64_t{0};
        }
      } else if (al_equal(op, int64_t{11})) {
        const auto k = al_nth(int64_t{2}, ins);
        if (al_equal(al_nth(int64_t{1}, ins), int64_t{4}) && al_is_int(k) && (k < int64_t{0})) {
          return (int64_t{0} - k);
        } else {
          return int64_t{0};
        }
      } else if (al_equal(op, int64_t{14})) {
        const auto k = al_nth(int64_t{3}, ins);
        if (al_equal(al_nth(int64_t{1}, ins), int64_t{4}) &&
          al_equal(al_nth(int64_t{2}, ins), int64_t{4}) &&
          al_is_int(k) &&
          (k < int64_t{0})) {
          return (int64_t{0} - k);
        } else {
          return int64_t{0};
        }
      } else if (al_equal(op, int64_t{31})) {
        if (al_equal(al_nth(int64_t{1}, ins), int64_t{4})) {
          return int64_t{16};
        } else {
          return int64_t{0};
        }
      } else {
        return int64_t{0};
      }
    }();
    return xa_xao_acr_frame_bytes(al_tail(ir_list), (acc + add));
  }
}

/// Prefix `.Lacr_p_` / `.Lacr_pr_` inline poll labels with `objid` so they stay unit-local and never collide on COMDAT.
[[nodiscard]] AlVal xa_xao_acr_loc_lbl(auto s, auto objid) {
  if (!al_is_str(s)) {
    return s;
  } else if ((al_len(s) >= int64_t{8}) && al_equal(al_sub(s, int64_t{0}, int64_t{8}), ".Lacr_p_")) {
    return al_cat(objid, al_cat("xap_", al_sub(s, int64_t{8}, al_len(s))));
  } else if ((al_len(s) >= int64_t{9}) && al_equal(al_sub(s, int64_t{0}, int64_t{9}), ".Lacr_pr_")) {
    return al_cat(objid, al_cat("xapr_", al_sub(s, int64_t{9}, al_len(s))));
  } else {
    return s;
  }
}

/// Rewrite `.Lacr_p_*` / `.Lacr_pr_*` labels inside one compiled x86-64 function IR list to unit-local `objid`-prefixed names.
[[nodiscard]] AlVal xa_xao_acr_loc_ir(auto xs, auto objid, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return int64_t{-1}; });
    const auto nins = [&]() -> AlVal {
      if (al_equal(op, int64_t{0}) || al_equal(op, int64_t{7}) || al_equal(op, int64_t{8})) {
        return al_list(op, xa_xao_acr_loc_lbl(al_nth(int64_t{1}, ins), objid));
      } else if (al_equal(op, int64_t{5}) || al_equal(op, int64_t{6})) {
        return al_list(op, al_nth(int64_t{1}, ins), xa_xao_acr_loc_lbl(al_nth(int64_t{2}, ins), objid));
      } else {
        return ins;
      }
    }();
    return xa_xao_acr_loc_ir(al_tail(xs), objid, al_cons(nins, acc));
  }
}

/// Peephole, optionally inline ACR preemption polls + verify post-RA CFG + localize poll labels, and track max frame bytes.
/// Returns `(cons flat-rev-acc max-frame)`.
[[nodiscard]] AlVal xa_air_xao_x64_flatten_irs_acr(auto irs, auto fns, auto mod, auto objid, auto preempt_p, auto jtbl_map, auto acc, auto mf) {
  if (al_is_null(irs)) {
    return al_cons(acc, mf);
  } else {
    const auto opt0 = xa_peephole_for_mod(al_head(irs), mod);
    const auto fname = al_if(al_is_pair(fns), [&]() { return xa_air_fn_name(al_head(fns)); }, [&]() { return "xao_fn"; });
    const auto opt1 = al_if(al_truthy(preempt_p), [&]() { return xa_acr_inline_poll_x64(opt0, fname, nullptr); }, [&]() { return opt0; });
    [[maybe_unused]] const auto _ver = [&]() -> AlVal {
      if (al_truthy(preempt_p)) {
        const auto vr = xa_acr_verify_post_ra_cfg_norm_pfx(fname, opt1, jtbl_map, nullptr, objid);
        if (al_is_pair(vr) && al_truthy(al_head(vr))) {
          return true;
        } else {
          throw std::runtime_error(al_str(al_cat("acr-compile: post-RA CFG verification failed in ", fname)));
        }
      } else {
        return true;
      }
    }();
    const auto opt = al_if(al_truthy(preempt_p), [&]() { return xa_xao_acr_loc_ir(opt1, objid, nullptr); }, [&]() { return opt1; });
    const auto fb = xa_xao_acr_frame_bytes(opt, int64_t{8});
    const auto mf2 = al_if((fb > mf), [&]() { return fb; }, [&]() { return mf; });
    return xa_air_xao_x64_flatten_irs_acr(
      al_tail(irs),
      al_if(al_is_pair(fns), [&]() { return al_tail(fns); }, [&]() { return nullptr; }),
      mod,
      objid,
      preempt_p,
      jtbl_map,
      xa_rev_prepend(opt, acc),
      mf2
    );
  }
}

/// Emit a startup `acr_max_frame = max(acr_max_frame, unit-mf)` guard when an ACR unit claims more than 4096 bytes.
[[nodiscard]] AlVal xa_xao_acr_bump_mf_ir(auto objid, auto unit_mf, auto buf) {
  if (unit_mf <= int64_t{4096}) {
    return buf;
  } else {
    const auto ok_lbl = al_cat(objid, "xmf_ok");
    return xa_asm(
      buf,
      mov_rrip(int64_t{0}, "acr_max_frame"),
      mov_ri(int64_t{1}, unit_mf),
      cmp_rr(int64_t{0}, int64_t{1}),
      jcc("ge", ok_lbl),
      mov_ripr("acr_max_frame", int64_t{1}),
      label(ok_lbl)
    );
  }
}

/// Peephole each per-function x86-64 IR list and prepend it (reversed) onto one flat XAO text accumulator.
[[nodiscard]] AlVal xa_air_xao_x64_flatten_irs(auto irs, auto mod, auto acc) {
  if (al_is_null(irs)) {
    return acc;
  } else {
    const auto opt = xa_peephole_for_mod(al_head(irs), mod);
    return xa_air_xao_x64_flatten_irs(al_tail(irs), mod, xa_rev_prepend(opt, acc));
  }
}

/// Emit pre-interned `(weight qid . datum)` quotes in order as straight-line `xq_*` slot stores onto a reverse IR
/// accumulator, using M4b's buffer-based quote emitter for AIR XAO7 init.
[[nodiscard]] AlVal xa_air_xao_x64_quotes_buf(auto wquos, auto qenv, auto acc) {
  if (al_is_null(wquos)) {
    return acc;
  } else {
    const auto ent = al_tail(al_head(wquos));
    const auto qlbl = xa_init_qenv_lbl("xq_", al_head(ent), al_at_c<3>(qenv));
    const auto a1 = xa_init_emit_qval_buf(al_tail(ent), int64_t{0}, qenv, acc);
    return xa_air_xao_x64_quotes_buf(al_tail(wquos), qenv, xa_asm(a1, mov_ripr(qlbl, int64_t{0})));
  }
}

/// Build an XAO unit's `initlbl` routine (symbol/bignum interning, optional ACR `acr_max_frame` bump, and quoted data)
/// and, when top-level forms exist, a separate `xa_top_<objpfx>` routine calling the synthetic top-level function.
[[nodiscard]] AlVal xa_air_xao_x64_init_ir_acr(auto initlbl, auto allowskip, auto cmod, auto top_fn, auto fn_lbl_map, auto acr_mf) {
  const auto qmod0 = xa_cmod_upd(cmod, al_sym(":code"), nullptr, al_sym(":cold"), nullptr);
  const auto pi = xa_init_preintern_quotes(
    al_reverse(xa_cmod_xcmquos(qmod0)),
    int64_t{0},
    int64_t{0},
    int64_t{0},
    nullptr,
    qmod0
  );
  const auto smod2 = al_nth(int64_t{3}, pi);
  const auto objpfx = xa_cmod_xcmobjpfx(smod2);
  const auto qenv = std::vector<AlVal>{
    xa_cmod_xcmsyms(smod2),
    xa_cmod_xcmstrs(smod2),
    xa_cmod_xcmbigs(smod2),
    objpfx,
  };
  const auto nslots0 = (int64_t{3} + al_nth(int64_t{0}, pi));
  const auto nslots = al_if(((nslots0 & int64_t{1}) == int64_t{0}), [&]() { return al_fx_add(nslots0, int64_t{1}); }, [&]() { return nslots0; });
  const auto buf = xa_asm(nullptr, label(initlbl));
  const auto buf_2 = xa_rt_pro_with(nslots, int64_t{0}, buf);
  const auto buf_3 = al_if((acr_mf > int64_t{4096}), [&]() { return xa_xao_acr_bump_mf_ir(objpfx, acr_mf, buf_2); }, [&]() { return buf_2; });
  const auto buf_4 = xa_init_syms_buf(al_reverse(xa_cmod_xcmsymord(smod2)), objpfx, buf_3);
  const auto buf_5 = xa_init_bigs_buf(al_reverse(xa_cmod_xcmbigord(smod2)), objpfx, buf_4);
  const auto buf_6 = xa_air_xao_x64_quotes_buf(al_nth(int64_t{2}, pi), qenv, buf_5);
  const auto has_top = al_or(
    (!al_is_null(xa_cmod_xcmtops(smod2))),
    [&]() -> AlVal {
      return xa_sb_has_p(top_fn, fn_lbl_map);
    }
  );
  const auto topcode = al_if(al_truthy(has_top), [&]() { return xa_asm(nullptr, call(xa_be_x64_fn_lbl(top_fn, fn_lbl_map))); }, [&]() { return nullptr; });
  const auto split_p = al_and(allowskip, [&]() -> AlVal { return al_is_null(xa_cmod_sandbox_p(smod2)); });
  const auto tpr = [&]() -> AlVal {
    if (!al_truthy(split_p)) {
      return xa_emit_init_topcode(topcode, allowskip, smod2, buf_6);
    } else if (al_is_null(topcode)) {
      return al_cons(buf_6, smod2);
    } else {
      return xa_emit_init_topcode(
        topcode,
        true,
        smod2,
        xa_rt_pro_with(
          nslots,
          int64_t{0},
          xa_asm(xa_rt_epi_onto(buf_6), label(al_cat("xa_top_", objpfx)))
        )
      );
    }
  }();
  const auto smod2b = al_tail(tpr);
  const auto buf_7 = xa_rt_epi_onto(al_head(tpr));
  const auto opt = xa_peephole_for_mod(al_reverse(buf_7), smod2b);
  const auto smod3 = xa_cmod_upd(smod2b, al_sym(":code"), nullptr);
  return al_cons(smod3, opt);
}

/// Standard non-ACR wrapper for `xa-air-xao-x64-init-ir-acr`.
[[nodiscard]] AlVal xa_air_xao_x64_init_ir_as(auto initlbl, auto allowskip, auto cmod, auto top_fn, auto fn_lbl_map) {
  return xa_air_xao_x64_init_ir_acr(initlbl, allowskip, cmod, top_fn, fn_lbl_map, int64_t{0});
}

/// Parallel XAO codegen worker: compile one slice of AIR-L functions to x86-64 IR lists on a code-reset copy of
/// the pre-interned module with a disjoint label-id base; returns the `xa-be-x64-compile-mod-loop-opts` result.
[[nodiscard]] AlVal xa_air_xao_x64_par_chunk(auto task) {
  const auto base_id = al_nth(int64_t{0}, task);
  const auto chunk_funcs = al_nth(int64_t{1}, task);
  const auto cmod = al_nth(int64_t{2}, task);
  const auto fn_lbl_map = al_nth(int64_t{3}, task);
  const auto data_map = al_nth(int64_t{4}, task);
  const auto m0 = xa_cmod_upd(
    cmod,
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
  return xa_be_x64_compile_mod_loop_opts(
    chunk_funcs,
    fn_lbl_map,
    data_map,
    m0,
    nullptr,
    nullptr,
    nullptr
  );
}

/// Merge parallel XAO worker results in chunk order: concatenate IR lists and fold each worker's new
/// symbol/string/bignum/quote/data interns back into the master module; propagates the first worker error.
[[nodiscard]] AlVal xa_air_xao_x64_par_merge(auto res_vec, auto idx, auto nchunks, auto cmod, auto new_id, auto irs_rev, auto syms, auto symord, auto strs, auto strord, auto bigs, auto bigord, auto quos, auto data) {
  if (idx >= nchunks) {
    return xa_air_ok(
      al_list(
        al_reverse(irs_rev),
        xa_cmod_upd(
          cmod,
          al_sym(":code"),
          nullptr,
          al_sym(":cold"),
          nullptr,
          al_sym(":id"),
          new_id,
          al_sym(":syms"),
          syms,
          al_sym(":symord"),
          symord,
          al_sym(":strs"),
          strs,
          al_sym(":strord"),
          strord,
          al_sym(":bigs"),
          bigs,
          al_sym(":bigord"),
          bigord,
          al_sym(":quos"),
          quos,
          al_sym(":data"),
          data
        )
      )
    );
  } else {
    const auto cr = al_at(res_vec, idx);
    if (al_truthy(xa_air_err_p(cr))) {
      return cr;
    } else {
      const auto pl = al_tail(cr);
      const auto cirs = al_nth(int64_t{0}, pl);
      const auto cm = al_nth(int64_t{1}, pl);
      const auto csymord = xa_cmod_xcmsymord(cm);
      const auto cstrord = xa_cmod_xcmstrord(cm);
      const auto cbigord = xa_cmod_xcmbigord(cm);
      return xa_air_xao_x64_par_merge(
        res_vec,
        al_fx_add(idx, int64_t{1}),
        nchunks,
        cmod,
        new_id,
        xa_rev_prepend(cirs, irs_rev),
        xa_par_merge_intern_map(csymord, syms),
        xa_append_fast(csymord, symord),
        xa_par_merge_intern_map(cstrord, strs),
        xa_append_fast(cstrord, strord),
        xa_par_merge_intern_map(cbigord, bigs),
        xa_append_fast(cbigord, bigord),
        xa_append_fast(xa_cmod_xcmquos(cm), quos),
        xa_append_fast(xa_cmod_xcmdata(cm), data)
      );
    }
  }
}

/// Compile XAO functions sequentially for checked builds or below 32 functions, otherwise use pre-interned workers.
[[nodiscard]] AlVal xa_air_xao_x64_compile_par(auto funcs, auto mod_data, auto fn_lbl_map, auto data_map, auto cmod, auto check_p) {
  const auto nfuncs = xa_list_len(funcs);
  if (al_truthy(check_p) || (nfuncs < int64_t{32})) {
    return xa_be_x64_compile_mod_loop_opts(
      funcs,
      fn_lbl_map,
      data_map,
      cmod,
      nullptr,
      check_p,
      nullptr
    );
  } else {
    const auto cmodp = al_if(al_is_null(mod_data), [&]() { return cmod; }, [&]() { return xa_air_preintern_data_loop(mod_data, cmod); });
    const auto nworkers = int64_t{8};
    const auto q = al_div(nfuncs, nworkers);
    const auto r = al_mod(nfuncs, nworkers);
    const auto id0 = xa_cmod_xcmid(cmodp);
    const auto tasks = xa_air_split_chunks_loop(
      funcs,
      int64_t{0},
      nworkers,
      q,
      r,
      id0,
      int64_t{10000000},
      cmodp,
      fn_lbl_map,
      data_map,
      nullptr,
      nullptr,
      nullptr
    );
    const auto res_vec = al_pmap(xa_air_xao_x64_par_chunk, tasks);
    const auto new_id = (id0 + ((nworkers + int64_t{1}) * int64_t{10000000}));
    return xa_air_xao_x64_par_merge(
      res_vec,
      int64_t{0},
      nworkers,
      cmodp,
      new_id,
      nullptr,
      xa_cmod_xcmsyms(cmodp),
      xa_cmod_xcmsymord(cmodp),
      xa_cmod_xcmstrs(cmodp),
      xa_cmod_xcmstrord(cmodp),
      xa_cmod_xcmbigs(cmodp),
      xa_cmod_xcmbigord(cmodp),
      xa_cmod_xcmquos(cmodp),
      xa_cmod_xcmdata(cmodp)
    );
  }
}

/// Compile one x86-64 incremental module through the AIR pipeline (shared XAO frontend, optional -O2 / ACR passes,
/// AIR lowering/opt, AIR x86-64 codegen for the portable or ACR runtime) into `XAO1` text or `XAO7` binary.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_xao_air_x64_core_fmt(auto forms0, auto objid, auto extalist, auto forcehooks, auto ifitems, auto xao7_p, auto xme_p) {
  const auto ifm = xa_xif_pick_item_metas(ifitems, nullptr);
  const auto unit = xa_nt_unit(forms0, xme_p);
  const auto mforms = xa_expand_program_if(al_head(unit), ifm);
  const auto privmap = xa_mod_unit_privmap(al_head(unit), ifm, al_tail(unit));
  [[maybe_unused]] const auto _pchk = xa_check_pure_syntax(mforms);
  const auto no_tc = xa_cli_no_typecheck_p();
  const auto strict_tc = al_if(al_equal(objid, "std_"), [&]() { return nullptr; }, [&]() { return xa_cli_strict_types_p(); });
  const auto o2 = xa_cli_o2_p();
  const auto acr_mode = xa_cli_acr_mode();
  const auto preempt_p = al_eq(acr_mode, al_sym("acr"));
  const auto mod0a = xa_cmod_new();
  const auto cflags = al_if((al_truthy(no_tc) || al_truthy(strict_tc)), [&]() { return xa_cflags_with_tc(nullptr, no_tc, strict_tc); }, [&]() { return nullptr; });
  const auto mod0b = al_if((al_truthy(o2) || al_truthy(no_tc) || al_truthy(strict_tc)), [&]() { return xa_cmod_upd(mod0a, al_sym(":o2"), al_list(o2, nullptr, nullptr, cflags)); }, [&]() { return mod0a; });
  const auto mod0c = al_if(al_truthy(preempt_p), [&]() { return xa_cmod_with_acr_preempt(mod0b); }, [&]() { return mod0b; });
  const auto mod0 = xa_xao_cmod_fp_contract(xa_cmod_upd(mod0c, al_sym(":objpfx"), objid));
  const auto mod0e = xa_xao_seed_externs(extalist, mod0);
  const auto mod1a = xa_xif_scan_unit(mforms, objid, xa_tgx_ext_items(ifitems), ifm, privmap, mod0e);
  [[maybe_unused]] const auto _ffi = xa_ffi_validate_mod(mod1a);
  const auto gen_refs = xa_xao_gen_std_refs(xa_cmod_xcmfuns(mod1a));
  const auto mod1 = xa_rstl_lower_cmod(xa_xao_seed_gen_refs(gen_refs, mod1a));
  const auto mod1u = xa_check_unique_mod(xa_check_fn_caps_mod(mod1, nullptr));
  const auto mod1s0 = xa_shake_mod(xa_trm_keep_impls(mod1u), nullptr);
  const auto mod1s = al_if(al_eq(xa_cmod_xcmfunord(mod1s0), xa_cmod_xcmfunord(mod1u)), [&]() { return mod1s0; }, [&]() { return xa_check_fn_caps_mod(mod1s0, nullptr); });
  const auto mod1f = xa_infer_fixparams(mod1s);
  const auto mres0 = al_if(al_truthy(o2), [&]() { return xa_o2_mres_build(xa_cmod_xcmfunord(mod1f), xa_cmod_xcmfuns(mod1f), nullptr); }, [&]() { return nullptr; });
  const auto mod1ty0 = al_if(al_truthy(o2), [&]() { return xa_air_prep_cmod_canon_tail(mod1f, mres0, true); }, [&]() { return xa_infer_types_mod(mod1f); });
  const auto mod1ty = xa_xao_eta_wrap_effpoly_mod(mod1ty0);
  const auto local_set = xa_build_name_set(xa_cmod_xcmfunord(mod1ty), nullptr);
  const auto extalist1 = xa_xao_gen_ref_externs(gen_refs, local_set, extalist);
  const auto alias_metas = xa_append_fast(ifm, xa_ta_own_metas(mforms, ifm));
  const auto mv_ret_map = xa_xao_a64_mv_ret_map(xa_tgx_ext_items(ifitems), alias_metas, AlMap{});
  const auto ext_sigs = xa_xao_a64_ext_sigs_loop(extalist1, local_set, mv_ret_map, AlMap{});
  const auto fn_lbl_map_ext = xa_xao_a64_ext_lbls_loop(extalist1, local_set, AlMap{});
  const auto top_fn = xa_air_pick_top_fn_pfx(
    xa_cmod_xcmfuns(mod1ty),
    fn_lbl_map_ext,
    al_cat("xa_top_", objid),
    int64_t{0}
  );
  const auto lr = xa_air_l_lower_mod_cmod_opts(
    mod1ty,
    top_fn,
    al_list(al_cat("xao_", objid), true, ext_sigs)
  );
  const auto hmod = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(lr))) {
      throw std::runtime_error(al_str(al_tail(lr)));
    } else {
      return al_tail(lr);
    }
  }();
  const auto mod_data = xa_air_mod_data(hmod);
  const auto fn_lbl_map_loc = xa_air_build_fn_lbl_map(mod1ty, top_fn);
  const auto fn_lbl_map0 = xa_xao_a64_overlay_map(al_map_keys(fn_lbl_map_loc), fn_lbl_map_loc, fn_lbl_map_ext);
  const auto data_map = xa_air_build_data_map_loop(mod_data, AlMap{});
  const auto lmod0 = xa_air_opt_compile_hmod(nullptr, hmod);
  const auto lmod = al_if(al_truthy(acr_mode), [&]() { return xa_xao_acr_rewrite_lmod(lmod0, mod1ty, ext_sigs, preempt_p); }, [&]() { return lmod0; });
  const auto verify_ir = xa_cli_verify_ir_p();
  [[maybe_unused]] const auto _verify = al_if(al_truthy(verify_ir), [&]() { return xa_air_m4b_require_verified(xa_air_verify_mod_ext_opts(lmod, nullptr, ext_sigs)); }, [&]() { return true; });
  const auto lfuncs = xa_air_mod_funcs(lmod);
  const auto fn_lbl_map1 = xa_air_reg_lifted_lams_pfx_loop(lfuncs, fn_lbl_map0, objid, int64_t{0});
  const auto fn_lbl_map = al_if(al_truthy(acr_mode), [&]() { return xa_acr_all_bclo_fn_lbls(fn_lbl_map1); }, [&]() { return fn_lbl_map1; });
  const auto cmod0b = xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, mod1ty);
  const auto f_sp = xa_air_split_top_fn(lfuncs, top_fn, xa_cmod_xcmfuns(cmod0b), nullptr, nullptr);
  const auto u_res = xa_air_xao_x64_compile_par(
    al_head(f_sp),
    mod_data,
    fn_lbl_map,
    data_map,
    cmod0b,
    verify_ir
  );
  const auto u_pl = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(u_res))) {
      throw std::runtime_error(al_str(al_tail(u_res)));
    } else {
      return al_tail(u_res);
    }
  }();
  const auto u_irs = al_nth(int64_t{0}, u_pl);
  const auto cmod0c1 = xa_cmod_upd(al_nth(int64_t{1}, u_pl), al_sym(":code"), nullptr);
  const auto t_res = [&]() -> AlVal {
    if (al_is_null(al_tail(f_sp))) {
      return xa_air_ok(al_list(nullptr, cmod0c1));
    } else {
      return xa_air_xao_x64_compile_par(
        al_tail(f_sp),
        mod_data,
        fn_lbl_map,
        data_map,
        cmod0c1,
        verify_ir
      );
    }
  }();
  const auto t_pl = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(t_res))) {
      throw std::runtime_error(al_str(al_tail(t_res)));
    } else {
      return al_tail(t_res);
    }
  }();
  const auto t_irs = al_nth(int64_t{0}, t_pl);
  const auto cmod0c = xa_cmod_upd(al_nth(int64_t{1}, t_pl), al_sym(":code"), nullptr);
  const auto jtbl_map = [&]() -> AlVal {
    if (al_truthy(preempt_p)) {
      return xa_acr_extract_jtbls_pfx(
        xa_cmod_xcmdata(cmod0c),
        nullptr,
        nullptr,
        AlMap{},
        al_cat(objid, "xjtbl_")
      );
    } else {
      return nullptr;
    }
  }();
  const auto u_flat = [&]() -> AlVal {
    if (al_truthy(acr_mode)) {
      return xa_air_xao_x64_flatten_irs_acr(
        u_irs,
        al_head(f_sp),
        cmod0c,
        objid,
        preempt_p,
        jtbl_map,
        nullptr,
        int64_t{0}
      );
    } else {
      return al_cons(xa_air_xao_x64_flatten_irs(u_irs, cmod0c, nullptr), int64_t{0});
    }
  }();
  const auto bt_end_lbl = al_cat(objid, "xbt_end");
  const auto t_flat = [&]() -> AlVal {
    if (al_truthy(acr_mode)) {
      return xa_air_xao_x64_flatten_irs_acr(
        t_irs,
        al_tail(f_sp),
        cmod0c,
        objid,
        preempt_p,
        jtbl_map,
        xa_asm(al_head(u_flat), label(bt_end_lbl)),
        al_tail(u_flat)
      );
    } else {
      return al_cons(xa_air_xao_x64_flatten_irs(t_irs, cmod0c, xa_asm(al_head(u_flat), label(bt_end_lbl))), int64_t{0});
    }
  }();
  const auto hook_ir = xa_xao_opt_hooks_air_x64(local_set, forcehooks);
  const auto initlbl = al_cat("xa_init_", objid);
  const auto ipr = xa_air_xao_x64_init_ir_acr(
    initlbl,
    true,
    cmod0c,
    top_fn,
    fn_lbl_map,
    al_if(al_truthy(acr_mode), [&]() { return al_tail(t_flat); }, [&]() { return int64_t{0}; })
  );
  const auto mod5 = al_head(ipr);
  const auto init_ir = al_tail(ipr);
  const auto code_forms = al_reverse(xa_rev_prepend(init_ir, xa_rev_prepend(hook_ir, al_head(t_flat))));
  const auto tres0 = al_if(al_truthy(xao7_p), [&]() { return xa_xao_enc_text_bin(code_forms); }, [&]() { return xa_xao_enc_text(code_forms); });
  const auto ute_pr = xa_xao_extract_user_text_end(al_nth(int64_t{2}, tres0), bt_end_lbl, nullptr);
  const auto user_text_end = al_head(ute_pr);
  const auto tres = al_list(
    al_nth(int64_t{0}, tres0),
    al_nth(int64_t{1}, tres0),
    al_tail(ute_pr),
    al_nth(int64_t{3}, tres0)
  );
  const auto g2 = xa_emit_data_bigslots(al_reverse(xa_cmod_xcmbigord(mod5)), mod5, nullptr);
  const auto g3 = xa_emit_data_quoslots(al_reverse(xa_cmod_xcmquos(mod5)), mod5, g2);
  const auto g4 = xa_emit_data_symslots(al_reverse(xa_cmod_xcmsymord(mod5)), mod5, g3);
  const auto gres = al_if(al_truthy(xao7_p), [&]() { return xa_xao_enc_data_bin(al_reverse(g4)); }, [&]() { return xa_xao_enc_data(al_reverse(g4)); });
  const auto m1 = xa_emit_data_globs(al_reverse(xa_cmod_xcmglobord(mod5)), mod5, nullptr);
  const auto mres = al_if(al_truthy(xao7_p), [&]() { return xa_xao_enc_data_bin(al_reverse(m1)); }, [&]() { return xa_xao_enc_data(al_reverse(m1)); });
  const auto c1 = xa_emit_data_symstrs(al_reverse(xa_cmod_xcmsymord(mod5)), mod5, nullptr);
  const auto c2 = xa_emit_data_bigstrs(al_reverse(xa_cmod_xcmbigord(mod5)), mod5, c1);
  const auto c3 = xa_emit_data_strs(al_reverse(xa_cmod_xcmstrord(mod5)), mod5, c2);
  const auto c4 = xa_rev_prepend(al_reverse(xa_cmod_xcmdata(mod5)), c3);
  const auto c5 = xa_emit_data_fnclos(xa_cmod_xcmfunord(mod5), mod5, c4);
  const auto cres = al_if(al_truthy(xao7_p), [&]() { return xa_xao_enc_data_bin(al_reverse(c5)); }, [&]() { return xa_xao_enc_data(al_reverse(c5)); });
  const auto expnames = xa_export_names_for(mod5);
  return xa_xao_abi_desc_emit(
    mod5,
    lmod,
    xao7_p,
    [&]() -> AlVal {
      if (al_truthy(xao7_p)) {
        return xa_xao7_format(
          objid,
          initlbl,
          nullptr,
          tres,
          gres,
          mres,
          cres,
          expnames,
          mod5,
          nullptr,
          user_text_end
        );
      } else {
        return xa_xao_format(objid, initlbl, tres, gres, mres, cres, expnames, mod5, user_text_end);
      }
    }()
  );
}

/// Compile one x86-64 AIR module into text-format `XAO1`.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_xao_air_x64_core(auto forms0, auto objid, auto extalist, auto forcehooks, auto ifitems) {
  return xa_compile_xao_air_x64_core_fmt(
    forms0,
    objid,
    extalist,
    forcehooks,
    ifitems,
    nullptr,
    nullptr
  );
}

/// Compile one x86-64 AIR module into binary `XAO7`.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_xao7_air_x64_core(auto forms0, auto objid, auto extalist, auto forcehooks, auto ifitems) {
  return xa_compile_xao_air_x64_core_fmt(
    forms0,
    objid,
    extalist,
    forcehooks,
    ifitems,
    true,
    nullptr
  );
}

/// Compile the full (unshaken) portable runtime with the M4b trampolines, JIT compat bridges, and JIT symtab into
/// a linkable x86-64 `_runtime` `XAO1`/`XAO7` object (plus an `xa_init__rt_` routine if it interns literals).
[[nodiscard]] AlVal xa_compile_rt_xao_air_x64_fmt(auto xao7_p) {
  const auto rt_pr = xa_air_rt_full_mod_and_lbl_map("x86-64");
  const auto rt_mod = al_head(rt_pr);
  const auto rt_fn_lbl_map = al_tail(rt_pr);
  const auto fpre = xa_be_x64_fpx_preconds(rt_mod);
  const auto proof_labels = al_put(rt_fn_lbl_map, al_sym("xa-fpx-runtime-preconditions"), fpre);
  const auto cmod0 = xa_cmod_upd(xa_cmod_new(), al_sym(":objpfx"), "_rt_");
  const auto rt_dm = xa_be_x64_build_data_map_loop(xa_air_mod_data(rt_mod), AlMap{});
  const auto rt_res = xa_air_xao_x64_compile_par(
    xa_air_mod_funcs(rt_mod),
    xa_air_mod_data(rt_mod),
    proof_labels,
    rt_dm,
    cmod0,
    nullptr
  );
  const auto rt_pl = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(rt_res))) {
      throw std::runtime_error(al_str(al_tail(rt_res)));
    } else {
      return al_tail(rt_res);
    }
  }();
  const auto rt_irs = al_nth(int64_t{0}, rt_pl);
  const auto cmod1 = xa_cmod_upd(al_nth(int64_t{1}, rt_pl), al_sym(":code"), nullptr);
  const auto need_init = ((!al_is_null(xa_cmod_xcmquos(cmod1))) ||
    (!al_is_null(xa_cmod_xcmsymord(cmod1))) ||
    (!al_is_null(xa_cmod_xcmbigord(cmod1))));
  const auto ipr = al_if(al_truthy(need_init), [&]() { return xa_air_xao_x64_init_ir_as("xa_init__rt_", nullptr, cmod1, "", AlMap{}); }, [&]() { return al_cons(cmod1, nullptr); });
  const auto cmod2 = al_head(ipr);
  const auto init_ir = al_tail(ipr);
  const auto tramp_code = xa_append_fast(xa_air_m4b_trampoline_ir(), xa_air_m4b_jit_compat_ir());
  const auto rt_code0 = xa_air_xao_x64_flatten_irs(rt_irs, cmod2, xa_rev_prepend(tramp_code, nullptr));
  const auto rt_code = al_reverse(al_if(al_truthy(need_init), [&]() { return xa_rev_prepend(init_ir, rt_code0); }, [&]() { return rt_code0; }));
  const auto bclo_refs = al_map_keys(xa_air_rt_bclo_table());
  const auto g2 = xa_emit_data_bigslots(al_reverse(xa_cmod_xcmbigord(cmod2)), cmod2, nullptr);
  const auto g3 = xa_emit_data_quoslots(al_reverse(xa_cmod_xcmquos(cmod2)), cmod2, g2);
  const auto g4 = xa_emit_data_symslots(al_reverse(xa_cmod_xcmsymord(cmod2)), cmod2, g3);
  const auto ec1 = xa_emit_data_symstrs(al_reverse(xa_cmod_xcmsymord(cmod2)), cmod2, nullptr);
  const auto ec2 = xa_emit_data_bigstrs(al_reverse(xa_cmod_xcmbigord(cmod2)), cmod2, ec1);
  const auto ec3 = xa_emit_data_strs(al_reverse(xa_cmod_xcmstrord(cmod2)), cmod2, ec2);
  const auto extra_c = al_reverse(xa_rev_prepend(al_reverse(xa_cmod_xcmdata(cmod2)), ec3));
  const auto rt_data0 = xa_append_fast(xa_air_m4b_rt_data_opts(bclo_refs, nullptr), extra_c);
  const auto def_lbls = xa_air_m4b_collect_data_lbls(
    rt_code,
    xa_air_m4b_collect_data_lbls(rt_data0, xa_lbl_put("xa_bss_base", true, nullptr))
  );
  const auto jit_syms = xa_air_rt_filter_defined_syms(
    xa_air_rt_jit_syms_x64(rt_fn_lbl_map, fpre),
    def_lbls,
    nullptr
  );
  const auto rt_data = xa_append_fast(xa_air_m4b_rt_data_opts(bclo_refs, jit_syms), extra_c);
  const auto tres = al_if(al_truthy(xao7_p), [&]() { return xa_xao_enc_text_bin(rt_code); }, [&]() { return xa_xao_enc_text(rt_code); });
  const auto gres = [&]() -> AlVal {
    if (al_is_null(g4)) {
      return al_list(int64_t{0}, "", nullptr, nullptr);
    } else if (al_truthy(xao7_p)) {
      return xa_xao_enc_data_bin(al_reverse(g4));
    } else {
      return xa_xao_enc_data(al_reverse(g4));
    }
  }();
  const auto mres = al_list(int64_t{0}, "", nullptr, nullptr);
  const auto cres = al_if(al_truthy(xao7_p), [&]() { return xa_xao_enc_data_bin(rt_data); }, [&]() { return xa_xao_enc_data(rt_data); });
  if (al_truthy(xao7_p)) {
    return xa_xao7_format(
      "_runtime",
      al_if(al_truthy(need_init), [&]() { return "xa_init__rt_"; }, [&]() { return nullptr; }),
      true,
      tres,
      gres,
      mres,
      cres,
      nullptr,
      xa_cmod_new(),
      nullptr,
      int64_t{0}
    );
  } else {
    return xa_xao_format(
      "_runtime",
      (al_truthy(need_init) ? "xa_init__rt_" : "NONE"),
      tres,
      gres,
      mres,
      cres,
      nullptr,
      xa_cmod_new(),
      int64_t{0}
    );
  }
}

/// Compile the x86-64 portable runtime into a `_runtime` `XAO1` text object.
[[nodiscard]] AlVal xa_compile_rt_xao_air_x64() {
  return xa_compile_rt_xao_air_x64_fmt(nullptr);
}

/// Compile the x86-64 portable runtime into a `_runtime` `XAO7` binary object.
[[nodiscard]] AlVal xa_compile_rt_xao7_air_x64() {
  return xa_compile_rt_xao_air_x64_fmt(true);
}

/// Build the bundled Linux x86-64 ACR optional runtime manifest (core scheduler, dirty I/O, epoll/uring reactor, par).
[[nodiscard]] AlVal xa_xao_acr_rt_manifest() {
  const auto all_forms = xa_append_fast(
    xa_acr_rt_forms(),
    xa_append_fast(
      xa_acr_dio_forms(),
      xa_append_fast(xa_acr_reactor_forms(), xa_acr_par_forms())
    )
  );
  const auto all_sigs = xa_append_fast(
    xa_acr_rt_expected_sigs(),
    xa_append_fast(
      xa_acr_dio_expected_sigs(),
      xa_append_fast(xa_acr_reactor_expected_sigs(), xa_acr_par_expected_sigs())
    )
  );
  const auto all_asm = xa_append_fast(xa_acr_rt_asm_ir(), xa_acr_reactor_x64_asm_ir());
  const auto all_roots = xa_append_fast(xa_acr_rt_asm_roots(), xa_acr_reactor_asm_roots(true));
  const auto all_data = xa_append_fast(
    xa_acr_rt_data_ir(),
    xa_append_fast(
      xa_acr_dio_data_ir(),
      xa_append_fast(
        xa_acr_reactor_data_ir(),
        xa_append_fast(xa_acr_par_data_ir(), xa_acr_uring_data_ir())
      )
    )
  );
  const auto all_dlbls = xa_append_fast(
    xa_acr_rt_data_labels(),
    xa_append_fast(
      xa_acr_dio_data_labels(),
      xa_append_fast(
        xa_acr_reactor_data_labels(),
        xa_append_fast(xa_acr_par_data_labels(), xa_acr_uring_data_labels())
      )
    )
  );
  const auto all_relocs = xa_append_fast(
    xa_acr_rt_reloc_targets(),
    xa_append_fast(
      xa_acr_dio_reloc_targets(),
      xa_append_fast(xa_acr_reactor_reloc_targets(), xa_acr_par_reloc_targets())
    )
  );
  return xa_acr_mk_manifest(
    "xa_acr_xao_runtime",
    all_forms,
    all_sigs,
    nullptr,
    all_asm,
    all_roots,
    all_data,
    all_dlbls,
    all_relocs
  );
}

/// Route `rt_gc_entry`'s call from stock `rt_gc_run` to ACR's pooled `rt_acr_gc_run` (fails closed if missing).
[[nodiscard]] AlVal xa_xao_acr_gc_gate(auto ir, auto seen, auto acc) {
  if (al_is_null(ir)) {
    if (al_truthy(seen)) {
      return al_reverse(acc);
    } else {
      throw std::runtime_error(al_str("acr-xao: rt_gc_entry call to rt_gc_run missing"));
    }
  } else if (al_equal(al_head(ir), al_list(int64_t{9}, "rt_gc_run")) ||
    al_equal(al_head(ir), al_list("call", "rt_gc_run"))) {
    return xa_xao_acr_gc_gate(
      al_tail(ir),
      true,
      al_cons(al_list(al_head(al_head(ir)), "rt_acr_gc_run"), acc)
    );
  } else {
    return xa_xao_acr_gc_gate(al_tail(ir), seen, al_cons(al_head(ir), acc));
  }
}

/// Patch the quad after `(label "acr_max_frame")` in normalized ACR `.data` to `mf` (fails closed if absent).
[[nodiscard]] AlVal xa_xao_acr_patch_max_frame(auto xs, auto mf, auto acc) {
  if (al_is_null(xs)) {
    throw std::runtime_error(al_str("acr-xao: acr_max_frame missing from ACR runtime .data"));
  } else if (al_is_pair(al_head(xs)) &&
    al_equal(al_head(al_head(xs)), int64_t{0}) &&
    al_equal(al_nth(int64_t{1}, al_head(xs)), "acr_max_frame")) {
    if (al_is_pair(al_tail(xs)) &&
      al_is_pair(al_head(al_tail(xs))) &&
      al_equal(al_head(al_head(al_tail(xs))), int64_t{46})) {
      return xa_append_fast(
        al_reverse(acc),
        al_cons(al_head(xs), al_cons(al_list(int64_t{46}, mf), al_tail(al_tail(xs))))
      );
    } else {
      throw std::runtime_error(al_str("acr-xao: acr_max_frame is not followed by a quad"));
    }
  } else {
    return xa_xao_acr_patch_max_frame(al_tail(xs), mf, al_cons(al_head(xs), acc));
  }
}

/// Validate, lower, and verify the unshaken optional ACR runtime routines for `_runtime_acr` XAO compilation.
[[nodiscard]] AlVal xa_xao_acr_lower_rt() {
  const auto man = xa_xao_acr_rt_manifest();
  const auto manifest = xa_acr_prepare_manifest(man);
  const auto stock_raw = al_tail(manifest);
  const auto vr = al_head(manifest);
  if (!al_truthy(xa_acr_ok_p(vr))) {
    throw std::runtime_error(al_str(al_tail(vr)));
  } else {
    const auto vv = al_tail(vr);
    const auto opt_data = al_nth(int64_t{0}, vv);
    const auto opt_rforms = al_nth(int64_t{1}, vv);
    const auto opt_sigs = al_nth(int64_t{2}, vv);
    const auto opt_lbls = al_nth(int64_t{3}, vv);
    const auto asm_norm = al_nth(int64_t{4}, vv);
    const auto data_norm = xa_xao_acr_patch_max_frame(al_nth(int64_t{5}, vv), int64_t{4096}, nullptr);
    const auto merged_sigs = xa_acr_merge_map(opt_sigs, al_nth(int64_t{2}, stock_raw));
    const auto merged_lbls = xa_acr_merge_map(opt_lbls, al_nth(int64_t{3}, stock_raw));
    const auto opt_fns0 = xa_air_rt_lower_routines(opt_rforms, "x86-64", merged_sigs);
    const auto opt_fns = xa_air_l_fix_effects_opts(opt_fns0, true);
    [[maybe_unused]] const auto _asm_ok = xa_acr_check_asm_calls(opt_fns, xa_acr_man_asm_roots(man));
    const auto opt_lmod = xa_air_mk_mod(xa_acr_man_name(man), opt_data, opt_fns, al_list("privileged"));
    const auto ver = xa_acr_verify_mod_par(opt_lmod, true);
    if (al_is_null(al_nth(int64_t{0}, ver))) {
      throw std::runtime_error(al_str(al_cat("acr-xao: optional AIR verification failed: ", xa_be_x64_join_errs(al_nth(int64_t{1}, ver)))));
    } else {
      return al_list(opt_fns, opt_data, merged_lbls, asm_norm, data_norm);
    }
  }
}

/// Compile the full portable runtime plus the full ACR green-actor runtime (scheduler, dirty I/O, reactor, par,
/// handwritten switch/poll ASM, `rt_acr_gc_run` gate, and ACR `.data`) into a linkable x86-64 `_runtime` `XAO1`/`XAO7`.
[[nodiscard]] AlVal xa_compile_rt_acr_xao_air_x64_fmt(auto xao7_p) {
  const auto rt_pr = xa_air_rt_full_mod_and_lbl_map("x86-64");
  const auto rt_mod = al_head(rt_pr);
  const auto rt_fn_lbl_map = al_tail(rt_pr);
  const auto fpre = xa_be_x64_fpx_preconds(rt_mod);
  const auto proof_labels = al_put(rt_fn_lbl_map, al_sym("xa-fpx-runtime-preconditions"), fpre);
  const auto acr_rt = xa_xao_acr_lower_rt();
  const auto opt_fns = al_nth(int64_t{0}, acr_rt);
  const auto opt_data = al_nth(int64_t{1}, acr_rt);
  const auto merged_lbls = al_nth(int64_t{2}, acr_rt);
  const auto asm_norm = al_nth(int64_t{3}, acr_rt);
  const auto acr_data = al_cons(al_list(xa_op_id("align8")), al_nth(int64_t{4}, acr_rt));
  const auto cmod0 = xa_cmod_upd(xa_cmod_new(), al_sym(":objpfx"), "_rt_");
  const auto rt_dm = xa_be_x64_build_data_map_loop(xa_air_mod_data(rt_mod), AlMap{});
  const auto rt_res = xa_air_xao_x64_compile_par(
    xa_air_mod_funcs(rt_mod),
    xa_air_mod_data(rt_mod),
    proof_labels,
    rt_dm,
    cmod0,
    nullptr
  );
  const auto rt_pl = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(rt_res))) {
      throw std::runtime_error(al_str(al_tail(rt_res)));
    } else {
      return al_tail(rt_res);
    }
  }();
  const auto rt_irs = al_nth(int64_t{0}, rt_pl);
  const auto cmod1a = xa_cmod_upd(al_nth(int64_t{1}, rt_pl), al_sym(":code"), nullptr);
  const auto opt_dm = xa_be_x64_build_data_map_loop(opt_data, AlMap{});
  const auto opt_res = xa_air_xao_x64_compile_par(opt_fns, opt_data, merged_lbls, opt_dm, cmod1a, nullptr);
  const auto opt_pl = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(opt_res))) {
      throw std::runtime_error(al_str(al_tail(opt_res)));
    } else {
      return al_tail(opt_res);
    }
  }();
  const auto opt_irs = al_nth(int64_t{0}, opt_pl);
  const auto cmod1 = xa_cmod_upd(al_nth(int64_t{1}, opt_pl), al_sym(":code"), nullptr);
  const auto need_init = ((!al_is_null(xa_cmod_xcmquos(cmod1))) ||
    (!al_is_null(xa_cmod_xcmsymord(cmod1))) ||
    (!al_is_null(xa_cmod_xcmbigord(cmod1))));
  const auto ipr = al_if(al_truthy(need_init), [&]() { return xa_air_xao_x64_init_ir_as("xa_init__rt_", nullptr, cmod1, "", AlMap{}); }, [&]() { return al_cons(cmod1, nullptr); });
  const auto cmod2 = al_head(ipr);
  const auto init_ir = al_tail(ipr);
  const auto tramp_code = xa_append_fast(
    xa_xao_acr_gc_gate(xa_air_m4b_trampoline_ir(), nullptr, nullptr),
    xa_air_m4b_jit_compat_ir()
  );
  const auto rt_code0 = xa_air_xao_x64_flatten_irs(
    opt_irs,
    cmod2,
    xa_air_xao_x64_flatten_irs(
      rt_irs,
      cmod2,
      xa_rev_prepend(asm_norm, xa_rev_prepend(tramp_code, nullptr))
    )
  );
  const auto rt_code = al_reverse(al_if(al_truthy(need_init), [&]() { return xa_rev_prepend(init_ir, rt_code0); }, [&]() { return rt_code0; }));
  const auto bclo_refs = al_map_keys(xa_air_rt_bclo_table());
  const auto g2 = xa_emit_data_bigslots(al_reverse(xa_cmod_xcmbigord(cmod2)), cmod2, nullptr);
  const auto g3 = xa_emit_data_quoslots(al_reverse(xa_cmod_xcmquos(cmod2)), cmod2, g2);
  const auto g4 = xa_emit_data_symslots(al_reverse(xa_cmod_xcmsymord(cmod2)), cmod2, g3);
  const auto ec1 = xa_emit_data_symstrs(al_reverse(xa_cmod_xcmsymord(cmod2)), cmod2, nullptr);
  const auto ec2 = xa_emit_data_bigstrs(al_reverse(xa_cmod_xcmbigord(cmod2)), cmod2, ec1);
  const auto ec3 = xa_emit_data_strs(al_reverse(xa_cmod_xcmstrord(cmod2)), cmod2, ec2);
  const auto extra_c = xa_append_fast(
    al_reverse(xa_rev_prepend(al_reverse(xa_cmod_xcmdata(cmod2)), ec3)),
    acr_data
  );
  const auto rt_data0 = xa_append_fast(xa_air_m4b_rt_data_opts(bclo_refs, nullptr), extra_c);
  const auto def_lbls = xa_air_m4b_collect_data_lbls(
    rt_code,
    xa_air_m4b_collect_data_lbls(rt_data0, xa_lbl_put("xa_bss_base", true, nullptr))
  );
  const auto jit_syms = xa_air_rt_filter_defined_syms(
    xa_air_rt_jit_syms_x64(rt_fn_lbl_map, fpre),
    def_lbls,
    nullptr
  );
  const auto rt_data = xa_append_fast(xa_air_m4b_rt_data_opts(bclo_refs, jit_syms), extra_c);
  const auto tres = al_if(al_truthy(xao7_p), [&]() { return xa_xao_enc_text_bin(rt_code); }, [&]() { return xa_xao_enc_text(rt_code); });
  const auto gres = [&]() -> AlVal {
    if (al_is_null(g4)) {
      return al_list(int64_t{0}, "", nullptr, nullptr);
    } else if (al_truthy(xao7_p)) {
      return xa_xao_enc_data_bin(al_reverse(g4));
    } else {
      return xa_xao_enc_data(al_reverse(g4));
    }
  }();
  const auto mres = al_list(int64_t{0}, "", nullptr, nullptr);
  const auto cres = al_if(al_truthy(xao7_p), [&]() { return xa_xao_enc_data_bin(rt_data); }, [&]() { return xa_xao_enc_data(rt_data); });
  if (al_truthy(xao7_p)) {
    return xa_xao7_format(
      "_runtime",
      al_if(al_truthy(need_init), [&]() { return "xa_init__rt_"; }, [&]() { return nullptr; }),
      true,
      tres,
      gres,
      mres,
      cres,
      nullptr,
      xa_cmod_new(),
      nullptr,
      int64_t{0}
    );
  } else {
    return xa_xao_format(
      "_runtime",
      (al_truthy(need_init) ? "xa_init__rt_" : "NONE"),
      tres,
      gres,
      mres,
      cres,
      nullptr,
      xa_cmod_new(),
      int64_t{0}
    );
  }
}

/// Compile the x86-64 ACR runtime into a `_runtime` `XAO1` text object.
[[nodiscard]] AlVal xa_compile_rt_acr_xao_air_x64() {
  return xa_compile_rt_acr_xao_air_x64_fmt(nullptr);
}

/// Compile the x86-64 ACR runtime into a `_runtime` `XAO7` binary object.
[[nodiscard]] AlVal xa_compile_rt_acr_xao7_air_x64() {
  return xa_compile_rt_acr_xao_air_x64_fmt(true);
}

/// Compile the embedded standard library into an x86-64 AIR `std_` `XAO1` object with stdlib hooks enabled.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_stdlib_xao_air_x64() {
  return xa_compile_xao_air_x64_core(xa_std_embedded_forms(), "std_", nullptr, true, nullptr);
}

/// Compile the embedded standard library into an x86-64 AIR `std_` `XAO7` object with stdlib hooks enabled.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_stdlib_xao7_air_x64() {
  return xa_compile_xao7_air_x64_core(xa_std_embedded_forms(), "std_", nullptr, true, nullptr);
}

/// Public entrypoint compiling user forms and validated `(externs-alist [interface-items])` into x86-64 AIR `XAO1`.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_xao_air_x64(auto forms, auto objid, auto extforms) {
  const auto u = xa_xao_unpack_extforms(extforms);
  return xa_compile_xao_air_x64_core(forms, objid, al_head(u), nullptr, al_tail(u));
}

/// Public entrypoint compiling user forms and validated `(externs-alist [interface-items])` into x86-64 AIR `XAO7`.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_xao7_air_x64(auto forms, auto objid, auto extforms) {
  const auto u = xa_xao_unpack_extforms(extforms);
  return xa_compile_xao7_air_x64_core(forms, objid, al_head(u), nullptr, al_tail(u));
}

/// Extract the bare type-parameter symbol of a generic header entry: the entry itself for a plain parameter or an
/// `!e` effect variable, and `a` for a constrained pair `(a Ord ...)` whose tail names the traits it implements.
[[nodiscard]] AlVal xa_trm_hdr_tp(auto p) {
  if (al_is_pair(p) && al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))) {
    return al_head(p);
  } else {
    return p;
  }
}

/// Drop the trait constraints from a generic header tail, keeping the bare type and effect parameters in order.
[[nodiscard]] AlVal xa_trm_hdr_bare_tail(auto ps, auto acc) {
  if (al_is_null(al_is_pair(ps)) || al_truthy(xa_trmp_kw_p(al_head(ps)))) {
    return al_reverse(acc);
  } else {
    return xa_trm_hdr_bare_tail(al_tail(ps), al_cons(xa_trm_hdr_tp(al_head(ps)), acc));
  }
}

/// Rebuild a `def` header without its trait constraints, so a walker that only needs `(name a b !e)` reads the
/// same shape whether or not the source constrained the parameters.
[[nodiscard]] AlVal xa_trm_hdr_bare(auto hdr) {
  if (al_is_pair(hdr) && al_is_sym(al_head(hdr)) && al_truthy(xa_proper_list_p(hdr))) {
    return al_cons(al_head(hdr), xa_trm_hdr_bare_tail(al_tail(hdr), nullptr));
  } else {
    return hdr;
  }
}

/// Test whether a top-level form head names a function definition that can appear as an impl method.
[[nodiscard]] AlVal xa_trm_def_head_p(auto hn) {
  return (al_equal(hn, "def") ||
    al_equal(hn, "defun") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun-local"));
}

/// Test whether a top-level form is a `(trait ...)` declaration.
[[nodiscard]] AlVal xa_trm_trait_form_p(auto f) {
  return (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_equal(al_string_downcase(al_str(al_head(f))), "trait"));
}

/// Test whether a top-level form is an `(impl ...)` block.
[[nodiscard]] AlVal xa_trm_impl_form_p(auto f) {
  return (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_equal(al_string_downcase(al_str(al_head(f))), "impl"));
}

/// Test whether an `(impl ...)` block is the Wave-T11 parameterized spelling `(impl ((a Ord)) (Ord (list a)) ...)`,
/// whose first form is a constraint list rather than the `(Trait Type)` header: a constraint list's first entry is
/// itself a pair `(a Ord)`, while an unparameterized header `(Ord i64)` starts with the bare trait symbol.
[[nodiscard]] AlVal xa_trm_impl_constrained_p(auto f) {
  return al_and(al_is_pair(f), [&]() -> AlVal { return xa_trmp_pimpl_form_p(f); });
}

/// The `(Trait Type)` header form of an `(impl ...)` block, skipping a Wave-T11 leading constraint list, or nil
/// when the block carries none.
[[nodiscard]] AlVal xa_trm_impl_hdr_form(auto f) {
  if (al_truthy(xa_trm_impl_constrained_p(f))) {
    if (al_is_pair(al_tail(al_tail(f)))) {
      return al_nth(int64_t{2}, f);
    } else {
      return nullptr;
    }
  } else if (al_is_pair(al_tail(f))) {
    return al_nth(int64_t{1}, f);
  } else {
    return nullptr;
  }
}

/// The method forms of an `(impl ...)` block, skipping its header and any Wave-T11 leading constraint list, so a
/// parameterized impl lowers exactly the same methods an unparameterized one does.
[[nodiscard]] AlVal xa_trm_impl_method_forms(auto f) {
  if (al_truthy(xa_trm_impl_constrained_p(f))) {
    if (al_is_pair(al_tail(al_tail(f)))) {
      return al_tail(al_tail(al_tail(f)));
    } else {
      return nullptr;
    }
  } else if (al_is_pair(al_tail(f))) {
    return al_tail(al_tail(f));
  } else {
    return nullptr;
  }
}

/// Test whether a trait body entry is the Wave-T11 `:super` keyword introducing a supertrait specification.
[[nodiscard]] AlVal xa_trm_super_kw_p(auto x) {
  return (al_is_sym(x) && (!al_is_null(x)) && al_equal(al_string_downcase(al_str(x)), ":super"));
}

/// Trait body entries with every `:super <spec>` pair removed, so method collection never reads a supertrait
/// specification as a method signature.
[[nodiscard]] AlVal xa_trm_trait_members(auto ms, auto acc) {
  if (al_is_null(al_is_pair(ms))) {
    return al_reverse(acc);
  } else if (al_truthy(xa_trm_super_kw_p(al_head(ms)))) {
    return xa_trm_trait_members(
      al_if(al_is_pair(al_tail(ms)), [&]() { return al_tail(al_tail(ms)); }, [&]() { return nullptr; }),
      acc
    );
  } else {
    return xa_trm_trait_members(al_tail(ms), al_cons(al_head(ms), acc));
  }
}

/// Supertrait names declared by the `:super <spec>` entries of a trait body (`(Eq a)` contributes `eq`), which a
/// sibling unit using the trait needs the interface of just as much as the trait's own name.
[[nodiscard]] AlVal xa_trm_trait_super_names(auto ms, auto acc) {
  if (al_is_null(al_is_pair(ms))) {
    return acc;
  } else if (al_truthy(xa_trm_super_kw_p(al_head(ms)))) {
    const auto sp = al_if(al_is_pair(al_tail(ms)), [&]() { return al_nth(int64_t{1}, ms); }, [&]() { return nullptr; });
    return xa_trm_trait_super_names(
      al_if(al_is_pair(al_tail(ms)), [&]() { return al_tail(al_tail(ms)); }, [&]() { return nullptr; }),
      xa_trmp_super_spec_names(sp, acc)
    );
  } else {
    return xa_trm_trait_super_names(al_tail(ms), acc);
  }
}

/// The method name one trait body entry introduces: a bare signature `(cmp ((x a)) -> i64)` or generic
/// `((cmp b) ...)` names it directly, and a Wave-T11 default method `(def lt ((x a)) -> bool ...)` names it
/// through its definition header, never through the `def` keyword itself. A trait body may not use the private
/// `def-` or `defun-local` heads (`xa-tr-trait-def-head-p`), so such an entry is not read as a default method
/// here either: the trait validator rejects the whole declaration.
[[nodiscard]] AlVal xa_trm_trait_member_name(auto m) {
  if (al_is_null(al_is_pair(m))) {
    return nullptr;
  } else if (al_is_null(al_is_sym(al_head(m)))) {
    if (al_is_pair(al_head(m)) &&
      al_is_sym(al_head(al_head(m))) &&
      (!al_is_null(al_head(al_head(m))))) {
      return al_head(al_head(m));
    } else {
      return nullptr;
    }
  } else if (al_is_null(al_head(m))) {
    return nullptr;
  } else if (al_truthy(xa_trmp_assoc_entry_p(m))) {
    if (al_is_pair(al_tail(m)) && al_is_sym(al_nth(int64_t{1}, m))) {
      return al_nth(int64_t{1}, m);
    } else {
      return nullptr;
    }
  } else if (al_truthy(xa_tr_trait_def_head_p(al_string_downcase(al_str(al_head(m))))) &&
    al_is_pair(al_tail(m))) {
    const auto h = al_nth(int64_t{1}, m);
    if (al_is_sym(h) && (!al_is_null(h))) {
      return h;
    } else if (al_is_pair(h) && al_is_sym(al_head(h)) && (!al_is_null(al_head(h)))) {
      return al_head(h);
    } else {
      return nullptr;
    }
  } else {
    return al_head(m);
  }
}

/// Build the lowered global name `__xat_impl_<trait>_<type>_<method>` of one impl method: exactly the name Pass A
/// gives the helper (`xa-tr-impl-name`, z-encoded components), so the interface stub a sibling unit links against
/// is the very symbol the unit defines and the `__xa_impl_meta` record names.
[[nodiscard]] AlVal xa_trm_impl_fn_name(auto trait, auto type, auto method) {
  return xa_tr_impl_name(trait, type, method);
}

/// Test whether a name is a lowered impl method, the form tree shaking has to keep reachable from constrained
/// generics and trait calls even when only a dispatch site names it.
[[nodiscard]] AlVal xa_trm_impl_fn_p(auto nm) {
  return (al_is_str(nm) &&
    (al_len(nm) >= int64_t{11}) &&
    al_equal(al_sub(nm, int64_t{0}, int64_t{11}), "__xat_impl_"));
}

/// Lowercased `(trait . type)` names of an `(impl (Ord i64) ...)` header, or nil when the header is malformed;
/// a parameterized impl type `(list a)` contributes its head name, exactly as the lowering contract spells it,
/// and a Wave-T11 leading constraint list `((a Ord))` is skipped before the header is read.
[[nodiscard]] AlVal xa_trm_impl_head(auto f) {
  const auto h = xa_trm_impl_hdr_form(f);
  if (al_is_pair(h) && al_is_pair(al_tail(h))) {
    const auto tr = al_head(h);
    const auto ty0 = al_nth(int64_t{1}, h);
    const auto ty = al_if(al_is_pair(ty0), [&]() { return al_head(ty0); }, [&]() { return ty0; });
    if (al_is_sym(tr) && (!al_is_null(tr)) && al_is_sym(ty) && (!al_is_null(ty))) {
      return al_cons(al_string_downcase(al_str(tr)), al_string_downcase(al_str(ty)));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Rewrite one impl method into a top-level definition of its lowered name, keeping the original definition head
/// (so a `def-` method stays module-private), the generic header tail, parameter list, return type, effects and
/// body; a malformed method yields nil so the unit's own compile diagnoses it.
[[nodiscard]] AlVal xa_trm_lower_method(auto m, auto trait, auto type) {
  if (al_is_pair(m) &&
    al_is_sym(al_head(m)) &&
    al_truthy(xa_proper_list_p(m)) &&
    al_is_pair(al_tail(m)) &&
    al_is_pair(al_tail(al_tail(m))) &&
    al_truthy(xa_trm_def_head_p(al_string_downcase(al_str(al_head(m)))))) {
    const auto hdr = al_nth(int64_t{1}, m);
    const auto nm = xa_def_hdr_name(hdr);
    if (al_is_null(nm)) {
      return nullptr;
    } else {
      const auto lname = al_sym(xa_trm_impl_fn_name(trait, type, al_string_downcase(al_str(nm))));
      const auto nhdr = al_if(al_is_pair(hdr), [&]() { return al_cons(lname, al_tail(hdr)); }, [&]() { return lname; });
      return al_cons(al_head(m), al_cons(nhdr, al_tail(al_tail(m))));
    }
  } else {
    return nullptr;
  }
}

/// Lower every method of one `(impl ...)` block.
[[nodiscard]] AlVal xa_trm_lower_impl_methods(auto ms, auto trait, auto type, auto acc) {
  if (al_is_null(al_is_pair(ms))) {
    return al_reverse(acc);
  } else {
    const auto lw = xa_trm_lower_method(al_head(ms), trait, type);
    return xa_trm_lower_impl_methods(
      al_tail(ms),
      trait,
      type,
      al_if(al_is_null(lw), [&]() { return acc; }, [&]() { return al_cons(lw, acc); })
    );
  }
}

/// Lower every `(impl ...)` block of a top-level form list to its `def` methods, in source order.
[[nodiscard]] AlVal xa_trm_lower_impls(auto forms, auto acc) {
  if (al_is_null(al_is_pair(forms))) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    return xa_trm_lower_impls(
      al_tail(forms),
      [&]() -> AlVal {
        if (al_is_null(xa_trm_impl_form_p(f))) {
          return acc;
        } else if (al_truthy(xa_trmp_iface_mp_impl_p(f))) {
          return xa_rev_prepend(xa_trmp_iface_lower_impl(f), acc);
        } else {
          const auto hd = xa_trm_impl_head(f);
          if (al_is_null(hd)) {
            return acc;
          } else {
            return xa_rev_prepend(
              xa_trm_lower_impl_methods(
                xa_trm_impl_method_forms(f),
                al_head(hd),
                al_tail(hd),
                nullptr
              ),
              acc
            );
          }
        }
      }()
    );
  }
}

/// Collect the method names a `(trait ...)` declaration introduces, so they become interface triggers. Wave-T11
/// `:super <spec>` entries contribute no method, and a default `(def lt ...)` method contributes `lt`.
[[nodiscard]] AlVal xa_trm_trait_method_names(auto ms, auto acc) {
  const auto mems = xa_trm_trait_members(ms, nullptr);
  return xa_trm_trait_method_names_loop(mems, acc);
}

/// Fold the method names of already `:super`-filtered trait body entries onto `acc`.
[[nodiscard]] AlVal xa_trm_trait_method_names_loop(auto ms, auto acc) {
  if (al_is_null(al_is_pair(ms))) {
    return acc;
  } else {
    const auto nm = xa_trm_trait_member_name(al_head(ms));
    return xa_trm_trait_method_names_loop(
      al_tail(ms),
      al_if(al_is_null(nm), [&]() { return acc; }, [&]() { return al_cons(al_string_downcase(al_str(nm)), acc); })
    );
  }
}

/// Collect XIF1 trigger names from every `(trait ...)` and `(impl ...)` form of a unit: the trait name, each
/// Wave-T11 `:super` supertrait name, each trait method name (default methods included) and each impl's trait
/// and type name, so a sibling unit that mentions any of them pulls this module's interface and its lowered
/// impl signatures.
[[nodiscard]] AlVal xa_trm_form_triggers(auto forms, auto acc) {
  if (al_is_null(al_is_pair(forms))) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (al_truthy(xa_trm_trait_form_p(f))) {
      const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return al_nth(int64_t{1}, f); }, [&]() { return nullptr; });
      const auto tn = [&]() -> AlVal {
        if (al_is_sym(hdr) && (!al_is_null(hdr))) {
          return hdr;
        } else if (al_is_pair(hdr) && al_is_sym(al_head(hdr)) && (!al_is_null(al_head(hdr)))) {
          return al_head(hdr);
        } else {
          return nullptr;
        }
      }();
      const auto acc1 = al_if(al_is_null(tn), [&]() { return acc; }, [&]() { return al_cons(al_string_downcase(al_str(tn)), acc); });
      const auto acc2 = xa_trm_trait_super_names(al_tail(al_tail(f)), acc1);
      return xa_trm_form_triggers(
        al_tail(forms),
        xa_trm_trait_method_names(al_tail(al_tail(f)), acc2)
      );
    } else if (al_truthy(xa_trm_impl_form_p(f))) {
      const auto hd = xa_trm_impl_head(f);
      return xa_trm_form_triggers(
        al_tail(forms),
        xa_trmp_iface_impl_trigs(
          f,
          al_if(al_is_null(hd), [&]() { return acc; }, [&]() { return al_cons(al_head(hd), al_cons(al_tail(hd), acc)); })
        )
      );
    } else {
      return xa_trm_form_triggers(al_tail(forms), acc);
    }
  }
}

/// Keep only the lowered impl methods of a name list, the tree-shaking roots a trait call or constrained generic
/// can reach through a dispatch site no reachability scan can name.
[[nodiscard]] AlVal xa_trm_impl_roots(auto names, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    return xa_trm_impl_roots(
      al_tail(names),
      al_if(al_truthy(xa_trm_impl_fn_p(al_head(names))), [&]() { return al_cons(al_head(names), acc); }, [&]() { return acc; })
    );
  }
}

/// Extend a module's explicit `(export ...)` roots with its lowered impl methods, so `--shake` with an export list
/// never drops an impl a constrained generic or trait call still selects. A module without an explicit export list
/// is left alone: its roots are computed from the public (or user) functions, which already cover the impls.
[[nodiscard]] AlVal xa_trm_keep_impls(auto mod) {
  const auto exps = xa_cmod_xcmexports(mod);
  if (al_is_null(exps)) {
    return mod;
  } else {
    const auto impls = xa_trm_impl_roots(xa_cmod_xcmfunord(mod), nullptr);
    if (al_is_null(impls)) {
      return mod;
    } else {
      return xa_cmod_with_v(
        mod,
        al_put(al_tail(al_tail(al_tail(mod))), int64_t{16}, xa_append_fast(exps, impls))
      );
    }
  }
}

/// Public shake roots of a module plus every lowered impl method it defines, private (`def-`) impls included.
[[nodiscard]] AlVal xa_trm_pub_impl_roots(auto mod) {
  return xa_append_fast(
    xa_shake_collect_pub(xa_cmod_xcmfunord(mod), xa_cmod_xcmlocals(mod), nullptr),
    xa_trm_impl_roots(xa_cmod_xcmfunord(mod), nullptr)
  );
}

/// Check whether a form's head symbol (case-insensitively) matches one of the names in `names`.
[[nodiscard]] AlVal xa_xif_head_in_p(auto f, auto names) {
  if (al_is_pair(f) && al_is_sym(al_head(f))) {
    const auto hn = al_string_downcase(al_str(al_head(f)));
    return xa_xif_name_in_p(hn, names);
  } else {
    return nullptr;
  }
}

/// Linear membership test for a lowercased string in a list of head names.
[[nodiscard]] AlVal xa_xif_name_in_p(auto hn, auto names) {
  if (al_is_null(names)) {
    return nullptr;
  } else if (al_equal(hn, al_head(names))) {
    return true;
  } else {
    return xa_xif_name_in_p(hn, al_tail(names));
  }
}

/// Filter a list of top-level forms down to those whose head symbol appears in `names`.
[[nodiscard]] AlVal xa_xif_pick(auto forms, auto names, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    return xa_xif_pick(
      al_tail(forms),
      names,
      al_if(al_truthy(xa_xif_head_in_p(al_head(forms), names)), [&]() { return al_cons(al_head(forms), acc); }, [&]() { return acc; })
    );
  }
}

/// Strip refinement predicates from typed parameter specs, keeping only `(param type)` or bare param names for XIF stubs.
[[nodiscard]] AlVal xa_xif_strip_params(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xa_xif_strip_params(
      al_tail(ps),
      al_cons(al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return al_list(al_head(p), al_nth(int64_t{1}, p)); }, [&]() { return p; }), acc)
    );
  }
}

/// Test whether a parameter-list entry is the `&rest` marker, which names no parameter of its own: the spec after
/// it (bare `xs` or typed `(xs (list T))`) is the one bound parameter the tail contributes.
[[nodiscard]] AlVal xa_xif_rest_marker_p(auto p) {
  return (al_is_sym(p) && (!al_is_null(p)) && al_equal(al_string_downcase(al_str(p)), "&rest"));
}

/// Count the parameters an XIF1 `S` line declares, skipping `&rest` markers so a typed `&rest (xs (list T))` tail
/// is counted once, as the definition itself binds it.
[[nodiscard]] AlVal xa_xif_param_count(auto ps, auto n) {
  if (al_is_null(al_is_pair(ps))) {
    return n;
  } else if (al_truthy(xa_xif_rest_marker_p(al_head(ps)))) {
    return xa_xif_param_count(al_tail(ps), n);
  } else {
    return xa_xif_param_count(al_tail(ps), (n + int64_t{1}));
  }
}

/// Test syntactically whether any parameter in `ps` carries a type annotation `(param type ...)`.
[[nodiscard]] AlVal xa_xif_params_typed_p(auto ps) {
  if (al_is_null(al_is_pair(ps))) {
    return nullptr;
  } else if (al_is_pair(al_head(ps))) {
    return true;
  } else {
    return xa_xif_params_typed_p(al_tail(ps));
  }
}

/// True for the head of a Wave-T9B/T21 length-indexed packed vector type (`(f64-vec N)` .. `(u8-vec N)`), including
/// its `!`-unique and `&`-borrowed spellings. The plain `(vec T N)` form is headed by `vec`.
[[nodiscard]] AlVal xa_xif_lenvec_head_p(auto hs) {
  return (al_equal(hs, "f64-vec") ||
    al_equal(hs, "i64-vec") ||
    al_equal(hs, "f32-vec") ||
    al_equal(hs, "i32-vec") ||
    al_equal(hs, "u8-vec") ||
    al_equal(hs, "!f64-vec") ||
    al_equal(hs, "!i64-vec") ||
    al_equal(hs, "!f32-vec") ||
    al_equal(hs, "!i32-vec") ||
    al_equal(hs, "!u8-vec") ||
    al_equal(hs, "&f64-vec") ||
    al_equal(hs, "&i64-vec") ||
    al_equal(hs, "&f32-vec") ||
    al_equal(hs, "&i32-vec") ||
    al_equal(hs, "&u8-vec"));
}

/// True for a fixed literal or compound linear length index inside a type application, never a refinement predicate,
/// so `-> (f64-vec 16)` and `-> (f64-vec (+ N 1))` survive an XIF1 round trip with their length intact.
[[nodiscard]] AlVal xa_xif_len_index_p(auto x) {
  return al_or(
    (al_is_int(x) && al_is_null(al_is_f64(x)) && (x >= int64_t{0})),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(x),
        [&]() -> AlVal {
          return al_and(
            xa_proper_list_p(x),
            [&]() -> AlVal {
              return al_and(
                al_is_sym(al_head(x)),
                [&]() -> AlVal {
                  return al_and(
                    (!al_is_null(al_head(x))),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto op = al_str(al_head(x));
                        return ((al_equal(op, "+") || al_equal(op, "-") || al_equal(op, "*")) &&
                          al_is_pair(al_tail(x)) &&
                          al_is_pair(al_tail(al_tail(x))));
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

/// True when a 2-element return annotation is a packed length-indexed vector `(f64-vec len)` rather than a refinement.
[[nodiscard]] AlVal xa_xif_lenvec_ret_p(auto rawret) {
  return al_and(
    al_is_pair(rawret),
    [&]() -> AlVal {
      return al_and(
        xa_proper_list_p(rawret),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(rawret)),
            [&]() -> AlVal {
              return al_and(
                al_is_null(al_tail(al_tail(rawret))),
                [&]() -> AlVal {
                  return al_and(
                    al_is_sym(al_head(rawret)),
                    [&]() -> AlVal {
                      return al_and(
                        (!al_is_null(al_head(rawret))),
                        [&]() -> AlVal {
                          return al_and(
                            xa_xif_lenvec_head_p(al_string_downcase(al_str(al_head(rawret)))),
                            [&]() -> AlVal {
                              return al_or(
                                (!(al_is_pair(al_nth(int64_t{1}, rawret)))),
                                [&]() -> AlVal {
                                  return xa_xif_len_index_p(al_nth(int64_t{1}, rawret));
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

/// Syntactically strip a `(Type (pred ...))` return refinement without validating unknown sibling type names.
/// `(or ...)` joins the compound type heads that are never a refinement, so a union return type survives the
/// round trip; `(pid M)` needs no entry because its module argument is a bare symbol, and adding one would stop
/// a genuine `(pid (not (null result)))` refinement from being stripped. A nested union argument
/// (`(list (or i64 str))`, `(pid (or i64 str))`) is a type too: `or` heads both a union and a refinement
/// predicate, and only the predicate mentions `result`. A length-indexed `(f64-vec 16)` or `(f64-vec (+ N 1))` is a
/// type as well: its argument is a length index, so it is never read as a refinement, while a genuine refinement on
/// such a return (`((f64-vec (+ N 1)) (pred result))`) still strips to `(f64-vec (+ N 1))`.
[[nodiscard]] AlVal xa_xif_strip_ret_ref(auto rawret, auto fntpset) {
  if (al_is_pair(rawret) &&
    al_truthy(xa_proper_list_p(rawret)) &&
    al_is_pair(al_tail(rawret)) &&
    al_is_null(al_tail(al_tail(rawret))) &&
    al_is_pair(al_nth(int64_t{1}, rawret)) &&
    al_is_null(xa_xif_lenvec_ret_p(rawret))) {
    const auto t0 = al_head(rawret);
    const auto p0 = al_nth(int64_t{1}, rawret);
    const auto res_is_tp = ((!al_is_null(fntpset)) && (!(al_is_null(xa_sb_has_p("result", fntpset)))));
    const auto ment_res = al_and(al_is_null(res_is_tp), [&]() -> AlVal { return xa_ret_mentions_result_p(p0); });
    if (al_is_sym(t0) &&
      (al_equal(al_string_downcase(al_str(t0)), "values") ||
        al_equal(al_string_downcase(al_str(t0)), "fn") ||
        al_equal(al_string_downcase(al_str(t0)), "struct") ||
        al_equal(al_string_downcase(al_str(t0)), "?") ||
        al_equal(al_string_downcase(al_str(t0)), "or") ||
        al_equal(al_string_downcase(al_str(t0)), "tuple") ||
        al_equal(al_string_downcase(al_str(t0)), "future") ||
        al_equal(al_string_downcase(al_str(t0)), "record") ||
        al_equal(al_string_downcase(al_str(t0)), "!record"))) {
      return rawret;
    } else if (al_truthy(xa_xif_union_type_arg_p(p0, ment_res))) {
      return rawret;
    } else if (al_truthy(ment_res) || al_truthy(xa_ret_pred_head_p(p0))) {
      return t0;
    } else {
      return rawret;
    }
  } else {
    return rawret;
  }
}

/// True when the second item of a 2-element return spec is a closed union type argument rather than a
/// refinement predicate, so `-> (list (or i64 str))` keeps its element type through an XIF1 stub.
[[nodiscard]] AlVal xa_xif_union_type_arg_p(auto p0, auto ment_res) {
  return (al_is_null(ment_res) &&
    al_is_pair(p0) &&
    al_is_sym(al_head(p0)) &&
    al_equal(al_string_downcase(al_str(al_head(p0))), "or"));
}

/// Build an AVL set of lowercase type-parameter names from a generic function header tail, skipping `!e` effect
/// vars and reading the bare parameter out of a Wave-T9C constrained pair `(a Ord ...)`.
[[nodiscard]] AlVal xa_xif_hdr_tpset(auto ps, auto acc) {
  if (al_is_null(al_is_pair(ps)) || al_truthy(xa_trmp_kw_p(al_head(ps)))) {
    return acc;
  } else {
    const auto p = xa_trm_hdr_tp(al_head(ps));
    if (al_is_sym(p) && al_is_null(xa_sym_bang_p(p))) {
      return xa_xif_hdr_tpset(al_tail(ps), xa_avl_put(al_string_downcase(al_str(p)), true, acc));
    } else {
      return xa_xif_hdr_tpset(al_tail(ps), acc);
    }
  }
}

/// Test whether a generic function header tail declares any `!e` effect variable (a constrained `(a Ord)` pair
/// never is one: effect parameters carry no trait constraints).
[[nodiscard]] AlVal xa_xif_hdr_has_effvar_p(auto ps) {
  if (al_is_null(al_is_pair(ps))) {
    return nullptr;
  } else if (al_truthy(xa_sym_bang_p(xa_trm_hdr_tp(al_head(ps))))) {
    return true;
  } else {
    return xa_xif_hdr_has_effvar_p(al_tail(ps));
  }
}

/// Test whether a raw type worklist contains any effect-annotated `(fn (arg...) ret !caps)` form.
[[nodiscard]] AlVal xa_xif_raw_has_fn_eff_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_pair(x) &&
      al_is_sym(al_head(x)) &&
      al_equal(al_string_downcase(al_str(al_head(x))), "fn") &&
      al_is_pair(al_tail(x)) &&
      al_is_pair(al_tail(al_tail(x))) &&
      al_is_pair(al_tail(al_tail(al_tail(x)))) &&
      al_truthy([&]() -> AlVal {
        const auto ef = al_nth(int64_t{3}, x);
        return al_or(
          xa_sym_bang_p(ef),
          [&]() -> AlVal {
            return al_and(al_is_pair(ef), [&]() -> AlVal { return xa_sym_bang_p(al_head(ef)); });
          }
        );
      }())) {
      return true;
    } else if (al_is_pair(x)) {
      return xa_xif_raw_has_fn_eff_p(al_cons(al_head(x), al_cons(al_tail(x), rem)));
    } else {
      return xa_xif_raw_has_fn_eff_p(rem);
    }
  }
}

/// Map backslash, LF, and CR to single-line XIF1 escapes so S-expression payloads never break line framing.
[[nodiscard]] AlVal xa_xif_esc_line_rep(auto c) {
  if (al_equal(c, int64_t{92})) {
    return "\\\\";
  } else if (al_equal(c, int64_t{10})) {
    return "\\n";
  } else if (al_equal(c, int64_t{13})) {
    return "\\r";
  } else {
    return nullptr;
  }
}

/// Iteratively escape backslash, LF, and CR bytes in a formatted XIF1 line payload.
[[nodiscard]] AlVal xa_xif_esc_line_loop(auto s, auto i, auto n, auto start, auto acc) {
  if (i >= n) {
    return xa_join_rev(al_cons(al_sub(s, start, n), acc));
  } else {
    const auto r = xa_xif_esc_line_rep(al_at(s, i));
    if (al_is_null(r)) {
      return xa_xif_esc_line_loop(s, (i + int64_t{1}), n, start, acc);
    } else {
      return xa_xif_esc_line_loop(
        s,
        (i + int64_t{1}),
        n,
        (i + int64_t{1}),
        al_cons(r, al_cons(al_sub(s, start, i), acc))
      );
    }
  }
}

/// Escape backslash, LF, and CR in an XIF1 `M` or `S` S-expression payload to preserve single-line framing.
[[nodiscard]] AlVal xa_xif_esc_line(auto s) {
  return xa_xif_esc_line_loop(s, int64_t{0}, al_len(s), int64_t{0}, nullptr);
}

/// Return the last element of a non-empty list, or `nil` if empty.
[[nodiscard]] AlVal xa_xif_last_form(auto xs) {
  if (al_is_null(al_is_pair(xs))) {
    return nullptr;
  } else if (al_is_null(al_tail(xs))) {
    return al_head(xs);
  } else {
    return xa_xif_last_form(al_tail(xs));
  }
}

/// Build a list of `n` `'any` type symbols for synthesizing an untyped `(values any ...)` XIF1 return stub.
[[nodiscard]] AlVal xa_xif_mk_anys(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_xif_mk_anys((n - int64_t{1}), al_cons(al_sym("any"), acc));
  }
}

/// Explicit-stack tail-recursive walker inferring a static multi-value return count (> 1) from tail expressions, or 1.
[[nodiscard]] AlVal xa_xif_body_mv_count_stk(auto stk) {
  if (al_is_null(stk)) {
    return int64_t{1};
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_pair(e) && al_is_sym(al_head(e))) {
      const auto hn = al_string_downcase(al_str(al_head(e)));
      const auto args = al_tail(e);
      if (al_equal(hn, "values")) {
        const auto n = xa_list_len(args);
        if (n > int64_t{1}) {
          return n;
        } else {
          return xa_xif_body_mv_count_stk(rem);
        }
      } else if (al_equal(hn, "progn") || al_equal(hn, "with-arena")) {
        const auto laste = xa_xif_last_form(args);
        return xa_xif_body_mv_count_stk(al_if(al_is_null(laste), [&]() { return rem; }, [&]() { return al_cons(laste, rem); }));
      } else if (al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) {
        const auto laste = al_if(al_is_pair(al_tail(args)), [&]() { return xa_xif_last_form(al_tail(args)); }, [&]() { return nullptr; });
        return xa_xif_body_mv_count_stk(al_if(al_is_null(laste), [&]() { return rem; }, [&]() { return al_cons(laste, rem); }));
      } else if (al_equal(hn, "bind") || al_equal(hn, "mv-let")) {
        const auto laste = al_if((al_is_pair(al_tail(args)) && al_is_pair(al_tail(al_tail(args)))), [&]() { return xa_xif_last_form(al_tail(al_tail(args))); }, [&]() { return nullptr; });
        return xa_xif_body_mv_count_stk(al_if(al_is_null(laste), [&]() { return rem; }, [&]() { return al_cons(laste, rem); }));
      } else if (al_equal(hn, "if")) {
        const auto s1 = al_if(al_is_pair(al_tail(al_tail(args))), [&]() { return al_cons(al_nth(int64_t{2}, args), rem); }, [&]() { return rem; });
        const auto s2 = al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_nth(int64_t{1}, args), s1); }, [&]() { return s1; });
        return xa_xif_body_mv_count_stk(s2);
      } else {
        return xa_xif_body_mv_count_stk(rem);
      }
    } else {
      return xa_xif_body_mv_count_stk(rem);
    }
  }
}

/// Infer a static multi-value return count (> 1) from an untyped function body's tail expression, or 1 if scalar/unknown.
[[nodiscard]] AlVal xa_xif_body_mv_count(auto body) {
  const auto e = xa_xif_last_form(body);
  if (al_is_null(e)) {
    return int64_t{1};
  } else {
    return xa_xif_body_mv_count_stk(al_list(e));
  }
}

/// Canonicalizes one compound linear length AST via `xa-vlin-parse` and `xa-vlin-fmt-user` into grammar-valid user AST.
[[nodiscard]] AlVal xa_xif_canon_vlin_slot(auto expr) {
  const auto slot = xa_vlin_parse(expr);
  const auto txt = xa_vlin_fmt_user(slot);
  const auto fs = xa_std_parse_lisp(txt);
  if (al_is_pair(fs)) {
    return al_head(fs);
  } else {
    return expr;
  }
}

/// Canonicalizes compound linear lengths across a list of raw type expressions, keeping non-tail recursion mutual.
[[nodiscard]] AlVal xa_xif_canon_vlin_list(auto xs, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return al_reverse(acc);
  } else {
    return xa_xif_canon_vlin_list(al_tail(xs), al_cons(xa_xif_canon_vlin_raw1(al_head(xs)), acc));
  }
}

/// Canonicalizes compound linear lengths in structural record items, rejecting direct compound field lengths with C9.
[[nodiscard]] AlVal xa_xif_canon_vlin_rec(auto items, auto acc) {
  if (al_is_null(al_is_pair(items))) {
    return al_reverse(acc);
  } else if (al_is_sym(al_head(items)) &&
    (!al_is_null(al_head(items))) &&
    al_equal(al_string_downcase(al_str(al_head(items))), "&open")) {
    return xa_append_fast(al_reverse(acc), items);
  } else {
    const auto it = al_head(items);
    if (al_is_null(al_and(
      al_is_pair(it),
      [&]() -> AlVal {
        return al_and(xa_proper_list_p(it), [&]() -> AlVal { return al_is_pair(al_tail(it)); });
      }
    ))) {
      return xa_xif_canon_vlin_rec(al_tail(items), al_cons(it, acc));
    } else if (al_is_pair(al_tail(al_tail(it)))) {
      const auto fty = al_nth(int64_t{2}, it);
      const auto bad = xa_xao_t21_direct_vlin_len(fty);
      if (!al_is_null(bad)) {
        throw std::runtime_error(al_str(al_cat("Type error: record field length ", al_cat(xa_std_format_sexp(bad), " must be a length variable or a literal"))));
      } else {
        return xa_xif_canon_vlin_rec(
          al_tail(items),
          al_cons(al_list(al_nth(int64_t{0}, it), al_nth(int64_t{1}, it), xa_xif_canon_vlin_raw1(fty)), acc)
        );
      }
    } else {
      const auto fty = al_nth(int64_t{1}, it);
      const auto bad = xa_xao_t21_direct_vlin_len(fty);
      if (!al_is_null(bad)) {
        throw std::runtime_error(al_str(al_cat("Type error: record field length ", al_cat(xa_std_format_sexp(bad), " must be a length variable or a literal"))));
      } else {
        return xa_xif_canon_vlin_rec(
          al_tail(items),
          al_cons(al_list(al_nth(int64_t{0}, it), xa_xif_canon_vlin_raw1(fty)), acc)
        );
      }
    }
  }
}

/// Canonicalizes compound linear lengths inside associated-type RHS items of a `(dyn (Trait ...))` spec.
[[nodiscard]] AlVal xa_xif_canon_vlin_dyn(auto items, auto acc) {
  if (al_is_null(al_is_pair(items))) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(items)) &&
    al_truthy(xa_proper_list_p(al_head(items))) &&
    al_equal(xa_list_len(al_head(items)), int64_t{3}) &&
    al_is_sym(al_head(al_head(items))) &&
    al_equal(al_str(al_head(al_head(items))), "=")) {
    return xa_xif_canon_vlin_dyn(
      al_tail(items),
      al_cons(al_list(
        al_nth(int64_t{0}, al_head(items)),
        al_nth(int64_t{1}, al_head(items)),
        xa_xif_canon_vlin_raw1(al_nth(int64_t{2}, al_head(items)))
      ), acc)
    );
  } else {
    return xa_xif_canon_vlin_dyn(al_tail(items), al_cons(al_head(items), acc));
  }
}

/// Canonicalizes compound linear lengths inside a raw type expression into user-facing grammar-valid AST.
[[nodiscard]] AlVal xa_xif_canon_vlin_raw(auto ty) {
  if (al_is_null(al_and(
    al_is_pair(ty),
    [&]() -> AlVal {
      return al_and(
        xa_proper_list_p(ty),
        [&]() -> AlVal {
          return (al_is_sym(al_head(ty)) && (!al_is_null(al_head(ty))));
        }
      );
    }
  ))) {
    return ty;
  } else {
    const auto hs = al_string_downcase(al_str(al_head(ty)));
    if (al_equal(hs, "quote")) {
      return ty;
    } else if (al_truthy(xa_xao_t21_vec_head_p(hs)) && al_equal(xa_list_len(ty), int64_t{3})) {
      const auto et = xa_xif_canon_vlin_raw1(al_nth(int64_t{1}, ty));
      const auto l0 = al_nth(int64_t{2}, ty);
      return al_list(
        al_head(ty),
        et,
        al_if(al_is_pair(l0), [&]() { return xa_xif_canon_vlin_slot(l0); }, [&]() { return l0; })
      );
    } else if (al_truthy(xa_xao_t21_lenvec_head_p(hs)) && al_equal(xa_list_len(ty), int64_t{2})) {
      const auto l0 = al_nth(int64_t{1}, ty);
      return al_list(
        al_head(ty),
        al_if(al_is_pair(l0), [&]() { return xa_xif_canon_vlin_slot(l0); }, [&]() { return l0; })
      );
    } else if (al_truthy(xa_xao_t21_rec_head_p(hs))) {
      return al_cons(al_head(ty), xa_xif_canon_vlin_rec(al_tail(ty), nullptr));
    } else if (al_equal(hs, "fn") && al_is_pair(al_tail(ty)) && al_is_pair(al_tail(al_tail(ty)))) {
      const auto ps = al_if(al_truthy(xa_proper_list_p(al_nth(int64_t{1}, ty))), [&]() { return xa_xif_canon_vlin_list(al_nth(int64_t{1}, ty), nullptr); }, [&]() { return al_nth(int64_t{1}, ty); });
      const auto rt = xa_xif_canon_vlin_raw1(al_nth(int64_t{2}, ty));
      return al_cons(al_head(ty), al_cons(ps, al_cons(rt, al_tail(al_tail(al_tail(ty))))));
    } else if (al_equal(hs, "dyn") && al_is_pair(al_tail(ty)) && al_is_pair(al_nth(int64_t{1}, ty))) {
      return al_list(
        al_head(ty),
        al_cons(al_head(al_nth(int64_t{1}, ty)), xa_xif_canon_vlin_dyn(al_tail(al_nth(int64_t{1}, ty)), nullptr))
      );
    } else {
      return al_cons(al_head(ty), xa_xif_canon_vlin_list(al_tail(ty), nullptr));
    }
  }
}

/// Mutual-recursion indirection for `xa-xif-canon-vlin-raw` to preserve Stage-0 zero direct non-tail recursion.
[[nodiscard]] AlVal xa_xif_canon_vlin_raw1(auto ty) {
  return xa_xif_canon_vlin_raw(ty);
}

/// Canonicalizes compound linear lengths in the type annotations of a stub parameter list.
[[nodiscard]] AlVal xa_xif_canon_vlin_params(auto ps, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(ps)) &&
    al_is_pair(al_tail(al_head(ps))) &&
    (!(al_is_str(al_nth(int64_t{1}, al_head(ps)))))) {
    return xa_xif_canon_vlin_params(
      al_tail(ps),
      al_cons(al_cons(al_head(al_head(ps)), al_cons(xa_xif_canon_vlin_raw(al_nth(int64_t{1}, al_head(ps))), al_tail(al_tail(al_head(ps))))), acc)
    );
  } else {
    return xa_xif_canon_vlin_params(al_tail(ps), al_cons(al_head(ps), acc));
  }
}

/// Canonicalizes raw variant field types `(vname ft1 ...)` of a `__xa_data_meta` `rawvars` list.
[[nodiscard]] AlVal xa_xif_canon_vlin_rawvars(auto rvs, auto acc) {
  if (al_is_null(al_is_pair(rvs))) {
    return al_reverse(acc);
  } else {
    const auto v = al_head(rvs);
    return xa_xif_canon_vlin_rawvars(
      al_tail(rvs),
      al_cons(al_if((al_is_pair(v) && al_is_pair(al_tail(v))), [&]() { return al_cons(al_head(v), xa_xif_canon_vlin_list(al_tail(v), nullptr)); }, [&]() { return v; }), acc)
    );
  }
}

/// Canonicalizes compound linear lengths in published `__xa_type_meta`, `__xa_struct_meta`, `__xa_data_meta` and `__xa_newtype_meta` records.
[[nodiscard]] AlVal xa_xif_canon_vlin_metas(auto ms, auto acc) {
  if (al_is_null(al_is_pair(ms))) {
    return al_reverse(acc);
  } else {
    const auto m = al_head(ms);
    const auto mh = al_if((al_is_pair(m) && al_is_sym(al_head(m))), [&]() { return al_string_downcase(al_str(al_head(m))); }, [&]() { return ""; });
    const auto ml = al_if(al_is_pair(m), [&]() { return xa_list_len(m); }, [&]() { return int64_t{0}; });
    const auto nm = [&]() -> AlVal {
      if (al_equal(mh, "__xa_type_meta") && (ml >= int64_t{5})) {
        const auto b1 = xa_xif_canon_vlin_raw(al_nth(int64_t{4}, m));
        if (al_equal(ml, int64_t{6})) {
          const auto mk = al_nth(int64_t{5}, m);
          const auto mk1 = [&]() -> AlVal {
            if (al_is_pair(mk) &&
              al_is_sym(al_head(mk)) &&
              al_equal(al_string_downcase(al_str(al_head(mk))), "ctr") &&
              al_is_pair(al_tail(mk))) {
              return al_list(al_head(mk), xa_xif_canon_vlin_raw(al_nth(int64_t{1}, mk)));
            } else {
              return mk;
            }
          }();
          return al_list(
            al_nth(int64_t{0}, m),
            al_nth(int64_t{1}, m),
            al_nth(int64_t{2}, m),
            al_nth(int64_t{3}, m),
            b1,
            mk1
          );
        } else {
          return al_list(
            al_nth(int64_t{0}, m),
            al_nth(int64_t{1}, m),
            al_nth(int64_t{2}, m),
            al_nth(int64_t{3}, m),
            b1
          );
        }
      } else if (al_equal(mh, "__xa_struct_meta") && al_equal(ml, int64_t{7})) {
        return al_list(
          al_nth(int64_t{0}, m),
          al_nth(int64_t{1}, m),
          al_nth(int64_t{2}, m),
          al_nth(int64_t{3}, m),
          al_nth(int64_t{4}, m),
          xa_xif_canon_vlin_list(al_nth(int64_t{5}, m), nullptr),
          al_nth(int64_t{6}, m)
        );
      } else if (al_equal(mh, "__xa_data_meta") && al_equal(ml, int64_t{7})) {
        return al_list(
          al_nth(int64_t{0}, m),
          al_nth(int64_t{1}, m),
          al_nth(int64_t{2}, m),
          al_nth(int64_t{3}, m),
          al_nth(int64_t{4}, m),
          al_nth(int64_t{5}, m),
          xa_xif_canon_vlin_rawvars(al_nth(int64_t{6}, m), nullptr)
        );
      } else if (al_equal(mh, "__xa_newtype_meta") && al_equal(ml, int64_t{7})) {
        return al_list(
          al_nth(int64_t{0}, m),
          al_nth(int64_t{1}, m),
          al_nth(int64_t{2}, m),
          al_nth(int64_t{3}, m),
          xa_xif_canon_vlin_raw(al_nth(int64_t{4}, m)),
          al_nth(int64_t{5}, m),
          al_nth(int64_t{6}, m)
        );
      } else {
        return m;
      }
    }();
    return xa_xif_canon_vlin_metas(al_tail(ms), al_cons(nm, acc));
  }
}

/// Checks whether any published metadata record in `ms` carries a Pillar C compound length or `#L:` descriptor.
[[nodiscard]] AlVal xa_xif_metas_need_t21_p(auto ms) {
  if (al_is_null(al_is_pair(ms))) {
    return nullptr;
  } else if (al_truthy(xa_xao_t21_meta_needs_p(al_head(ms)))) {
    return true;
  } else {
    return xa_xif_metas_need_t21_p(al_tail(ms));
  }
}

/// Format a typed, generic, unique-annotated, effect-polymorphic, untyped-MV, variadic, or generated function definition as `(cons S-line stub-ast)`
/// without validating types against incomplete single-file `stypes`, canonicalizing compound linear lengths into user-facing text.
[[nodiscard]] AlVal xa_xif_sig_line_pair(auto f0, [[maybe_unused]] auto stypes, auto isgen) {
  const auto f = xa_nte_user_spell(f0);
  const auto hdr = al_nth(int64_t{1}, f);
  const auto isgenfn = al_is_pair(hdr);
  const auto hdn = xa_def_hdr_name(hdr);
  const auto sthdr = xa_trm_hdr_bare(hdr);
  const auto fname = al_if(al_is_sym(hdn), [&]() { return al_string_downcase(al_str(hdn)); }, [&]() { return al_string_downcase(al_str(hdr)); });
  const auto fntpset = al_if(al_truthy(isgenfn), [&]() { return xa_xif_hdr_tpset(al_tail(hdr), nullptr); }, [&]() { return nullptr; });
  const auto params = al_nth(int64_t{2}, f);
  const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(f))));
  const auto hasret = al_head(sig);
  const auto rawret = al_if(al_truthy(hasret), [&]() { return xa_xif_canon_vlin_raw(xa_rec_sort_raw(xa_xif_strip_ret_ref(al_nth(int64_t{1}, sig), fntpset))); }, [&]() { return nullptr; });
  const auto hascap = al_nth(int64_t{2}, sig);
  const auto rawcap = al_nth(int64_t{3}, sig);
  const auto mv_cnt = al_if(al_truthy(hasret), [&]() { return int64_t{1}; }, [&]() { return xa_xif_body_mv_count(al_nth(int64_t{4}, sig)); });
  if (al_truthy(isgen) ||
    al_truthy(isgenfn) ||
    al_truthy(hasret) ||
    al_truthy(xa_xif_params_typed_p(params)) ||
    (xa_rest_marker_idx(params, int64_t{0}) >= int64_t{0})) {
    const auto sp = xa_xif_canon_vlin_params(
      xa_rec_sort_raw_params(xa_xif_strip_params(params, nullptr), nullptr),
      nullptr
    );
    const auto pts = xa_xif_param_raw_types(sp, nullptr);
    const auto rawtypes = al_if(al_truthy(hasret), [&]() { return al_cons(rawret, pts); }, [&]() { return pts; });
    const auto keep_cap = al_and(
      hascap,
      [&]() -> AlVal {
        return al_or(
          al_and(isgenfn, [&]() -> AlVal { return xa_xif_hdr_has_effvar_p(al_tail(hdr)); }),
          [&]() -> AlVal {
            return al_or(xa_xif_raw_has_fn_eff_p(rawtypes), [&]() -> AlVal { return xa_trm_impl_fn_p(fname); });
          }
        );
      }
    );
    const auto stub = [&]() -> AlVal {
      if (al_truthy(hasret) && al_truthy(keep_cap)) {
        return al_list(al_sym("def"), sthdr, sp, al_sym("->"), rawret, rawcap, nullptr);
      } else if (al_truthy(hasret)) {
        return al_list(
          al_sym("def"),
          sthdr,
          sp,
          al_sym("->"),
          rawret,
          xa_xif_null_body(isgen, params, al_nth(int64_t{4}, sig))
        );
      } else if ((mv_cnt > int64_t{1}) && al_truthy(keep_cap)) {
        return al_list(
          al_sym("def"),
          sthdr,
          sp,
          al_sym("->"),
          al_cons(al_sym("values"), xa_xif_mk_anys(mv_cnt, nullptr)),
          rawcap,
          nullptr
        );
      } else if (mv_cnt > int64_t{1}) {
        return al_list(
          al_sym("def"),
          sthdr,
          sp,
          al_sym("->"),
          al_cons(al_sym("values"), xa_xif_mk_anys(mv_cnt, nullptr)),
          nullptr
        );
      } else if (al_truthy(keep_cap)) {
        return al_list(al_sym("def"), sthdr, sp, rawcap, nullptr);
      } else {
        return al_list(al_sym("def"), sthdr, sp, nullptr);
      }
    }();
    return al_cons(xa_cat5(
      "S ",
      xa_xao_esc(fname),
      " ",
      al_str(xa_xif_param_count(params, int64_t{0})),
      al_cat(" ", xa_xif_esc_line(xa_std_format_sexp(stub)), "\n")
    ), stub);
  } else if (mv_cnt > int64_t{1}) {
    const auto sp = xa_xif_strip_params(params, nullptr);
    const auto stub = al_list(
      al_sym("def"),
      sthdr,
      sp,
      al_sym("->"),
      al_cons(al_sym("values"), xa_xif_mk_anys(mv_cnt, nullptr)),
      nullptr
    );
    return al_cons(xa_cat5(
      "S ",
      xa_xao_esc(fname),
      " ",
      al_str(xa_xif_param_count(params, int64_t{0})),
      al_cat(" ", xa_xif_esc_line(xa_std_format_sexp(stub)), "\n")
    ), stub);
  } else {
    return nullptr;
  }
}

/// Stub body of a generated definition: a nullary ADT constructor (no parameters, the single generated tag-only body
/// `(__xa_vec_lit k)`) keeps that body, the proof a sibling's checker needs before it types `(C)` at an expected
/// instance (`xa-xif-record-xnull`). A user definition never reaches here with `isgen`, so its stub body stays nil.
[[nodiscard]] AlVal xa_xif_null_body(auto isgen, auto params, auto body) {
  if (al_truthy(isgen) &&
    al_is_null(params) &&
    al_is_pair(body) &&
    al_is_null(al_tail(body)) &&
    al_truthy(xa_xif_null_lit_p(al_head(body)))) {
    return al_head(body);
  } else {
    return nullptr;
  }
}

/// True for a tag-only vector literal `(__xa_vec_lit k)` with an integer tag `k`.
[[nodiscard]] AlVal xa_xif_null_lit_p(auto b) {
  return (al_is_pair(b) &&
    al_is_sym(al_head(b)) &&
    al_equal(al_str(al_head(b)), "__xa_vec_lit") &&
    al_is_pair(al_tail(b)) &&
    al_is_null(al_tail(al_tail(b))) &&
    al_is_int(al_nth(int64_t{1}, b)) &&
    (!(al_is_f64(al_nth(int64_t{1}, b)))));
}

/// Format one function definition as an `S <name> <arity> <stub>` XIF1 line, or nil if untyped scalar.
[[nodiscard]] AlVal xa_xif_sig_line(auto f, auto stypes, auto isgen) {
  const auto pr = xa_xif_sig_line_pair(f, stypes, isgen);
  if (al_is_null(pr)) {
    return nullptr;
  } else {
    return al_head(pr);
  }
}

/// Emit deduplicated `S` signature lines while tracking whether any emitted stub uses a Pillar C compound length.
[[nodiscard]] AlVal xa_xif_sig_lines_t21(auto defs, auto stypes, auto isgen, auto seen, auto acc, auto t21p) {
  if (al_is_null(defs)) {
    return al_list(acc, seen, t21p);
  } else if (al_is_null(xa_xif_def_shape_ok_p(al_head(defs)))) {
    return xa_xif_sig_lines_t21(al_tail(defs), stypes, isgen, seen, acc, t21p);
  } else {
    const auto f = al_head(defs);
    const auto nm = al_string_downcase(al_str(xa_def_hdr_name(al_nth(int64_t{1}, f))));
    if (al_truthy(xa_sb_get(nm, seen))) {
      return xa_xif_sig_lines_t21(al_tail(defs), stypes, isgen, seen, acc, t21p);
    } else {
      const auto pr = xa_xif_sig_line_pair(f, stypes, isgen);
      const auto seen1 = xa_sb_put(nm, true, seen);
      if (al_is_null(pr)) {
        return xa_xif_sig_lines_t21(al_tail(defs), stypes, isgen, seen1, acc, t21p);
      } else {
        return xa_xif_sig_lines_t21(
          al_tail(defs),
          stypes,
          isgen,
          seen1,
          al_cons(al_head(pr), acc),
          al_or(t21p, [&]() -> AlVal { return xa_xao_t21_stub_needs_p(al_tail(pr)); })
        );
      }
    }
  }
}

/// Emit deduplicated `S` signature lines for a list of function definitions into an XIF1 accumulator.
[[nodiscard]] AlVal xa_xif_sig_lines(auto defs, auto stypes, auto isgen, auto seen, auto acc) {
  const auto r = xa_xif_sig_lines_t21(defs, stypes, isgen, seen, acc, nullptr);
  return al_cons(al_nth(int64_t{0}, r), al_nth(int64_t{1}, r));
}

/// Tests that a `def`/`defun` form is a proper list with a header, a proper parameter list (`()` included), and a body
/// tail, the only shape `xa-xif-sig-line` can stub without walking a dotted list or a bare-symbol parameter list.
[[nodiscard]] AlVal xa_xif_def_shape_ok_p(auto f) {
  return al_and(
    xa_proper_list_p(f),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(f)),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(al_tail(f))),
            [&]() -> AlVal {
              return xa_proper_list_p(al_nth(int64_t{2}, f));
            }
          );
        }
      );
    }
  );
}

/// Collect all lowercase constructor names from an expanded `__xa_data_meta` variant descriptor list.
[[nodiscard]] AlVal xa_xif_variant_names(auto vmeta, auto acc) {
  if (al_is_null(vmeta)) {
    return acc;
  } else {
    return xa_xif_variant_names(
      al_tail(vmeta),
      al_cons(al_string_downcase(al_str(al_head(al_head(vmeta)))), acc)
    );
  }
}

/// Collect type and variant trigger names from `__xa_struct_meta`/`__xa_data_meta` forms for XIF1 `T` lines.
[[nodiscard]] AlVal xa_xif_meta_triggers(auto metas, auto acc) {
  if (al_is_null(metas)) {
    return acc;
  } else {
    const auto m = al_head(metas);
    if (al_equal(al_head(m), al_sym("__xa_mod_meta")) ||
      al_equal(al_head(m), al_sym("__xa_data_base"))) {
      return xa_xif_meta_triggers(al_tail(metas), acc);
    } else if (al_equal(al_head(m), al_sym("__xa_data_meta"))) {
      return xa_xif_meta_triggers(
        al_tail(metas),
        xa_xif_variant_names(
          al_nth(int64_t{3}, m),
          al_cons(al_string_downcase(al_str(al_nth(int64_t{1}, m))), acc)
        )
      );
    } else {
      return xa_xif_meta_triggers(
        al_tail(metas),
        al_cons(al_string_downcase(al_str(al_nth(int64_t{1}, m))), acc)
      );
    }
  }
}

/// Collect generated function names (constructors, accessors, predicates) as XIF1 `T` trigger names.
[[nodiscard]] AlVal xa_xif_def_triggers(auto defs, auto acc) {
  if (al_is_null(defs)) {
    return acc;
  } else {
    return xa_xif_def_triggers(
      al_tail(defs),
      al_cons(al_string_downcase(al_str(xa_def_hdr_name(al_nth(int64_t{1}, al_head(defs))))), acc)
    );
  }
}

/// Collect `mod:<name>` triggers for top-level `(module <name> ...)` blocks and preserved `__xa_mod_meta` records.
[[nodiscard]] AlVal xa_xif_mod_triggers(auto forms, auto seen, auto acc) {
  if (al_is_null(forms)) {
    return al_cons(seen, acc);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_truthy([&]() -> AlVal {
        const auto hn = al_string_downcase(al_str(al_head(f)));
        return (al_equal(hn, "module") || al_equal(hn, "__xa_mod_meta"));
      }()) &&
      al_is_pair(al_tail(f))) {
      const auto mp = al_string_downcase(al_str(al_nth(int64_t{1}, f)));
      if (al_is_null(xa_avl_get(mp, seen))) {
        return xa_xif_mod_triggers(
          al_tail(forms),
          xa_avl_put(mp, true, seen),
          al_cons(al_cat("mod:", mp), acc)
        );
      } else {
        return xa_xif_mod_triggers(al_tail(forms), seen, acc);
      }
    } else {
      return xa_xif_mod_triggers(al_tail(forms), seen, acc);
    }
  }
}

/// Derive `mod:<prefix>` triggers from slash-qualified symbol names when definitions were pre-flattened.
[[nodiscard]] AlVal xa_xif_slash_mod_triggers(auto names, auto seen, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto nm = al_head(names);
    const auto sl = al_string_find(nm, "/", int64_t{0});
    if ((sl > int64_t{0}) && al_is_null(xa_avl_get(al_sub(nm, int64_t{0}, sl), seen))) {
      const auto mp = al_sub(nm, int64_t{0}, sl);
      return xa_xif_slash_mod_triggers(
        al_tail(names),
        xa_avl_put(mp, true, seen),
        al_cons(al_cat("mod:", mp), acc)
      );
    } else {
      return xa_xif_slash_mod_triggers(al_tail(names), seen, acc);
    }
  }
}

/// Format expanded struct/data metadata forms as `M <meta>` XIF1 lines.
[[nodiscard]] AlVal xa_xif_meta_lines(auto metas, auto acc) {
  if (al_is_null(metas)) {
    return acc;
  } else {
    return xa_xif_meta_lines(
      al_tail(metas),
      al_cons(al_cat("M ", xa_xif_esc_line(xa_std_format_sexp(al_head(metas))), "\n"), acc)
    );
  }
}

/// Prepend space-separated escaped trigger names onto an accumulator for building the XIF1 `T` line.
[[nodiscard]] XaCompStrList xa_xif_join_names(XaCompStrList ns, XaCompStrList acc) {
  if (al_is_null(ns)) {
    return acc;
  } else {
    return xa_xif_join_names(al_tail(ns), al_cons(al_cat(" ", xa_xao_esc(al_head(ns))), acc));
  }
}

/// Strip function bodies across top-level forms and nested `module` blocks to accelerate module expansion during XIF extraction;
/// a dotted form list keeps its tail so the module expander reports the malformed `module` form itself.
[[nodiscard]] AlVal xa_xif_strip_forms(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(forms))) {
    return xa_rev_prepend(acc, forms);
  } else {
    return xa_xif_strip_forms(al_tail(forms), al_cons(xa_xif_strip_def(al_head(forms)), acc));
  }
}

/// Replace a `def`/`defun` body with `nil` while preserving its parameter list, return-type arrow, and capability clause for fast XIF extraction.
[[nodiscard]] AlVal xa_xif_strip_def(auto f) {
  if (al_is_pair(f) && al_is_sym(al_head(f))) {
    const auto hn = al_string_downcase(al_str(al_head(f)));
    if (al_equal(hn, "def") || al_equal(hn, "defun")) {
      if (al_is_pair(al_tail(f)) &&
        al_is_pair(al_tail(al_tail(f))) &&
        al_is_pair(al_tail(al_tail(al_tail(f))))) {
        const auto tail = al_tail(al_tail(al_tail(f)));
        const auto sig = xa_split_defun_sig(tail);
        if (al_truthy(al_head(sig)) && al_truthy(al_nth(int64_t{2}, sig))) {
          return al_list(
            al_head(f),
            al_nth(int64_t{1}, f),
            al_nth(int64_t{2}, f),
            al_sym("->"),
            al_nth(int64_t{1}, sig),
            al_nth(int64_t{3}, sig),
            nullptr
          );
        } else if (al_truthy(al_head(sig))) {
          return al_list(
            al_head(f),
            al_nth(int64_t{1}, f),
            al_nth(int64_t{2}, f),
            al_sym("->"),
            al_nth(int64_t{1}, sig),
            nullptr
          );
        } else if (al_truthy(al_nth(int64_t{2}, sig))) {
          return al_list(
            al_head(f),
            al_nth(int64_t{1}, f),
            al_nth(int64_t{2}, f),
            al_nth(int64_t{3}, sig),
            nullptr
          );
        } else {
          return al_list(al_head(f), al_nth(int64_t{1}, f), al_nth(int64_t{2}, f), nullptr);
        }
      } else {
        return f;
      }
    } else if (al_equal(hn, "module") && al_is_pair(al_tail(f))) {
      return al_cons(al_head(f), al_cons(al_nth(int64_t{1}, f), xa_xif_strip_forms(al_tail(al_tail(f)), nullptr)));
    } else if (al_equal(hn, "impl") && al_is_pair(al_tail(f))) {
      return al_cons(al_head(f), al_cons(al_nth(int64_t{1}, f), xa_xif_strip_forms(al_tail(al_tail(f)), nullptr)));
    } else {
      return f;
    }
  } else {
    return f;
  }
}

/// Derive a module's `XIF1` cross-module interface (triggers, struct/data/type metas, and typed/unique signature stubs) for incremental XAO linking.
// effects: (!jit !try)
[[nodiscard]] AlVal xa_xao_iface(auto forms0) {
  return xa_xao_iface_core(forms0, nullptr, nullptr, true, nullptr);
}

/// Interface phase 2: re-derive the interface with the sibling `(xif-meta ...)` items (`extforms` = `(items)`) the
/// unit's own compile will see, so its struct/data metas use cross-unit aliases, type names and the linker's ADT
/// tag-base pins exactly as compiled. Pins alone (no sibling metas) repeat the isolated, provisional derivation.
// effects: (!jit !try)
[[nodiscard]] AlVal xa_xao_iface_with(auto forms0, auto extforms) {
  [[maybe_unused]] const auto _shape = [&]() -> AlVal {
    if (al_is_null(extforms) || (al_is_pair(extforms) && al_is_null(al_tail(extforms)))) {
      return true;
    } else {
      throw std::runtime_error(al_str("Malformed XAO extforms"));
    }
  }();
  const auto raw_items = al_if(al_is_pair(extforms), [&]() { return al_head(extforms); }, [&]() { return nullptr; });
  [[maybe_unused]] const auto _ok = xa_xao_chk_ifitems(raw_items);
  const auto items = xa_nte_items(raw_items);
  [[maybe_unused]] const auto _t18 = xa_tref_chk_items_t18(items, nullptr, nullptr);
  const auto ifm = xa_xif_pick_item_metas(items, nullptr);
  return xa_xao_iface_core(
    forms0,
    ifm,
    xa_xif_pick_dbase_pins(items, nullptr),
    al_is_null(ifm),
    nullptr
  );
}

/// Module-expands a module-using unit's body-stripped forms for its interface, after the whole-program frontend scan
/// (`xa-fe-scan-forms-opts`) so a malformed form such as `(def f x -> i64 1)` inside a module gets the whole-program
/// diagnostic instead of reaching (and crashing) the module rewriter, which trusts the shapes that scan enforces.
[[nodiscard]] AlVal xa_xif_expand_mod_forms(auto forms0, auto ifm, auto partial) {
  [[maybe_unused]] const auto _fe = xa_fe_scan_forms_opts(forms0, nullptr);
  return xa_expand_modules_if_opt(xa_xif_strip_forms(forms0, nullptr), ifm, partial);
}

/// Collects all lowercased symbol names appearing inside a raw type expression tree into an AVL set.
[[nodiscard]] AlVal xa_xif_collect_type_syms(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      return xa_xif_collect_type_syms(
        rem,
        al_if(al_is_null(x), [&]() { return acc; }, [&]() { return xa_avl_put(al_string_downcase(al_str(x)), true, acc); })
      );
    } else if (al_is_pair(x)) {
      return xa_xif_collect_type_syms(al_cons(al_head(x), al_cons(al_tail(x), rem)), acc);
    } else {
      return xa_xif_collect_type_syms(rem, acc);
    }
  }
}

/// Collects all type symbol names referenced in parameter or return annotations of exported `udefs` so opaque private structs/ADTs stay typecheckable.
[[nodiscard]] AlVal xa_xif_udefs_sig_types(auto defs, auto acc) {
  if (al_is_null(defs)) {
    return acc;
  } else {
    const auto f = al_head(defs);
    if (al_truthy(xa_xif_def_shape_ok_p(f))) {
      return xa_xif_udefs_sig_types(
        al_tail(defs),
        xa_xif_collect_type_syms(xa_xif_stub_raw_types(f), acc)
      );
    } else {
      return xa_xif_udefs_sig_types(al_tail(defs), acc);
    }
  }
}

/// Expand a macro-containing unit for interface derivation, deferring unknown sibling imports during Phase-1 (`partial`)
/// so module-private `defmacro`s expand cleanly before sibling module metadata arrives.
// effects: !jit
[[nodiscard]] AlVal xa_xif_expand_mac_forms(auto forms0, auto ifm, auto partial) {
  if (al_is_null(partial)) {
    return xa_expand_program_if(forms0, ifm);
  } else {
    const auto forms1 = xa_nt_desugar_forms(forms0);
    const auto forms = xa_norm_vec_lits(forms1);
    [[maybe_unused]] const auto _chk = xa_check_no_internal_syms_only_opts(forms, nullptr);
    [[maybe_unused]] const auto _chkx = xa_umac_chk_no_xam_defs(forms);
    [[maybe_unused]] const auto _nchk = xa_mod_chk_nested_modimp(forms);
    const auto hasm = xa_mod_has_forms_p(forms);
    const auto mres = [&]() -> AlVal {
      if (al_truthy(hasm)) {
        return xa_expand_modules_with_mods_ext(
          forms,
          xa_mod_ifm_types(ifm, nullptr),
          xa_mod_ifm_mods(ifm, nullptr),
          ifm,
          true
        );
      } else {
        return al_cons(forms, nullptr);
      }
    }();
    const auto mforms = al_head(mres);
    const auto imp_unqual = al_tail(mres);
    [[maybe_unused]] const auto _pchk = al_if(al_truthy(hasm), [&]() { return xa_mod_enforce_privs(mforms); }, [&]() { return nullptr; });
    [[maybe_unused]] const auto _clash = xa_umac_chk_fn_macro_clash(mforms, xa_umac_top_macro_names(mforms, nullptr));
    [[maybe_unused]] const auto _tmc = xa_tr_chk_macro_collide(mforms, ifm);
    const auto start_id = (xa_umac_max_mg_loop(al_list(mforms), int64_t{0}) + int64_t{1});
    const auto res = xa_umac_run_pass_core(
      mforms,
      start_id,
      int64_t{0},
      nullptr,
      nullptr,
      xa_umac_total_fuel(),
      ifm,
      nullptr,
      imp_unqual
    );
    if (al_truthy(al_head(res))) {
      const auto out0 = al_nth(int64_t{0}, al_tail(res));
      const auto hset = al_nth(int64_t{1}, al_tail(res));
      const auto out1 = al_if(al_truthy(hasm), [&]() { return xa_mod_enforce_privs(xa_mh_strip(out0)); }, [&]() { return out0; });
      [[maybe_unused]] const auto _chk2 = xa_check_no_internal_ops_opts(out1, nullptr);
      return xa_nt_desugar_forms(xa_umac_prune_dead_helpers(out1, hset));
    } else {
      throw std::runtime_error(al_str(al_cat("Macro expansion error: ", al_tail(res))));
    }
  }
}

/// Shared interface derivation; `ifm` (sibling metas, or nil in isolation) seeds alias expansion and the struct table,
/// and `pins` (linker `__xa_data_base` forms) fix the tag bases of the unit's own `data` declarations.
// effects: (!jit !try)
[[nodiscard]] AlVal xa_xao_iface_core(auto forms0, auto ifm, auto pins, auto partial, auto xme_p) {
  const auto tp0 = al_if(al_truthy(xme_p), [&]() { return xa_mod_xao_xme_meta(forms0); }, [&]() { return al_list(forms0, nullptr, nullptr); });
  const auto forms0b = xa_nt_desugar_forms(al_nth(int64_t{0}, tp0));
  [[maybe_unused]] const auto _pgchk = xa_umac_chk_progn_defmacro_loop(xa_umac_tag_forms(forms0b, nullptr, nullptr));
  const auto has_mac = xa_umac_has_defmacro_p(forms0b);
  const auto has_mod = al_if(al_truthy(has_mac), [&]() { return nullptr; }, [&]() { return xa_mod_has_forms_p(forms0b); });
  const auto mforms0 = [&]() -> AlVal {
    if (al_truthy(has_mac)) {
      return xa_xif_expand_mac_forms(forms0b, ifm, partial);
    } else if (al_truthy(has_mod)) {
      return xa_xif_expand_mod_forms(forms0b, ifm, partial);
    } else {
      return forms0b;
    }
  }();
  const auto uif = al_if(al_truthy(xa_mod_has_forms_p(forms0b)), [&]() { return xa_mod_unit_iface(forms0b, ifm); }, [&]() { return al_cons(nullptr, nullptr); });
  const auto xme_mods = al_nth(int64_t{2}, tp0);
  const auto mod_metas = al_if(al_is_null(xme_mods), [&]() { return al_head(uif); }, [&]() { return xa_append_fast(al_head(uif), xme_mods); });
  const auto xme_priv = al_nth(int64_t{1}, tp0);
  const auto privmap = al_if(al_is_null(xme_priv), [&]() { return al_tail(uif); }, [&]() { return xa_mod_priv_union(xa_avl_keys_stk(al_list(xme_priv), nullptr), xme_priv, al_tail(uif)); });
  const auto tares = xa_ta_xif_expand_if(mforms0, ifm);
  const auto mforms = al_head(tares);
  const auto tmetas = al_tail(tares);
  const auto sd0 = xa_xif_pick(mforms, al_list("struct", "defstruct", "data"), nullptr);
  const auto sd = al_if(al_truthy(has_mac), [&]() { return sd0; }, [&]() { return xa_norm_vec_lits(sd0); });
  const auto init = al_if(al_truthy(partial), [&]() { return xa_avl_put("__xif_partial_fields", true, nullptr); }, [&]() { return nullptr; });
  const auto seed = xa_mac_seed_metas(xa_append_fast(ifm, pins), init, nullptr);
  const auto alltp = al_tail(xa_avl_get("__all_tparams", seed));
  const auto stbl = xa_nt_collect_all(sd, seed, alltp);
  const auto exp_ = xa_mac_expand_top_loop(sd, stbl, al_cons(int64_t{1}, nullptr), nullptr);
  const auto sdmetas = xa_xif_pick(
    exp_,
    al_list("__xa_struct_meta", "__xa_data_meta", "__xa_newtype_meta"),
    nullptr
  );
  const auto mod1 = xa_scan_pre_metas(sdmetas, xa_cmod_new());
  const auto tt = xa_cmod_typtbl(mod1);
  const auto stypes = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  const auto gdefs0 = xa_xif_pick(exp_, al_list("defun"), nullptr);
  [[maybe_unused]] const auto _rsv = xa_xao_chk_reserved_defs(xa_append_fast(mforms, gdefs0));
  const auto gpub = xa_mod_filter_pub_defs(gdefs0, privmap, nullptr, nullptr);
  const auto gdefs = al_head(gpub);
  const auto gpub_set = al_tail(gpub);
  const auto gpub_keys = al_if(al_is_null(privmap), [&]() { return nullptr; }, [&]() { return xa_avl_keys_stk(al_list(gpub_set), nullptr); });
  const auto udefs0 = xa_xif_pick(mforms, al_list("def", "defun"), nullptr);
  const auto impl_defs0 = xa_xif_pick(
    xa_trxu_iface_inh(
      mforms,
      ifm,
      xa_trmp_iface_add_inherited(mforms, xa_trm_lower_impls(mforms, nullptr))
    ),
    al_list("def", "defun"),
    nullptr
  );
  const auto impl_defs = al_if(al_is_null(privmap), [&]() { return impl_defs0; }, [&]() { return al_head(xa_mod_filter_pub_defs(impl_defs0, privmap, nullptr, nullptr)); });
  const auto udefs = al_if(al_is_null(impl_defs), [&]() { return udefs0; }, [&]() { return xa_append_fast(udefs0, impl_defs); });
  const auto tgen0 = xa_tgx_iface_records(forms0b, ifm, pins, privmap, partial);
  const auto tgen = xa_trxu_pub_recs(tgen0, privmap, xa_xif_udefs_sig_types(udefs, nullptr), nullptr);
  const auto sig_types = al_if(al_is_null(privmap), [&]() { return nullptr; }, [&]() { return xa_xif_collect_type_syms(al_list(tgen), xa_xif_udefs_sig_types(udefs, nullptr)); });
  const auto pub_metas = xa_xif_canon_vlin_metas(
    xa_mod_filter_pub_metas(
      xa_append_fast(tmetas, sdmetas),
      privmap,
      gpub_set,
      gpub_keys,
      sig_types,
      nullptr
    ),
    nullptr
  );
  const auto trmetas = xa_xif_pub_trait_metas(
    xa_trxu_metas_inh(xa_tr_metas(mforms), mforms, ifm, nullptr),
    privmap,
    sig_types,
    nullptr
  );
  const auto metas0 = xa_append_fast(mod_metas, xa_append_fast(pub_metas, xa_append_fast(trmetas, tgen)));
  const auto atset = xa_trat_iface_names(xa_append_fast(mforms, ifm), nullptr);
  const auto r1 = xa_xif_sig_lines_t21(
    al_reverse(xa_trdyn_canon(xa_trat_iface_strip(udefs, atset, nullptr))),
    stypes,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto r2 = xa_xif_sig_lines_t21(
    al_reverse(xa_trdyn_canon(xa_trat_iface_strip(gdefs, atset, nullptr))),
    stypes,
    true,
    al_nth(int64_t{1}, r1),
    al_nth(int64_t{0}, r1),
    al_nth(int64_t{2}, r1)
  );
  const auto dynp = xa_trdyn_forms_use_p(al_list(udefs, gdefs));
  const auto feat0 = [&]() -> AlVal {
    if (al_truthy(xa_trmp_has_meta2_p(trmetas)) ||
      al_truthy(xa_rec_forms_use_p(al_list(udefs, gdefs, metas0))) ||
      al_truthy(dynp)) {
      if (al_truthy(dynp) || al_truthy(xa_tref_xif_t18_p(trmetas))) {
        return al_list(
          al_list(al_sym("__xa_xif_feat"), "t15"),
          al_list(al_sym("__xa_xif_feat"), "t18")
        );
      } else {
        return al_list(al_list(al_sym("__xa_xif_feat"), "t15"));
      }
    } else {
      return nullptr;
    }
  }();
  const auto t21p = al_or(
    al_nth(int64_t{2}, r2),
    [&]() -> AlVal {
      return al_or(
        xa_xif_metas_need_t21_p(metas0),
        [&]() -> AlVal {
          return xa_nte_iface_t21_p(
            pub_metas,
            al_list(udefs, gdefs),
            xa_nte_meta_names(xa_append_fast(sdmetas, ifm), nullptr)
          );
        }
      );
    }
  );
  const auto feat = al_if(al_truthy(t21p), [&]() { return xa_append_fast(feat0, al_list(al_list(al_sym("__xa_xif_feat"), "t21"))); }, [&]() { return feat0; });
  const auto metas = xa_append_fast(
    mod_metas,
    xa_append_fast(pub_metas, xa_append_fast(xa_append_fast(feat, trmetas), tgen))
  );
  const auto trigs0 = xa_tgx_trigger_names(
    tgen,
    xa_trm_form_triggers(
      mforms,
      xa_xif_def_triggers(gdefs, xa_xif_meta_triggers(pub_metas, nullptr))
    )
  );
  const auto mtrig = xa_xif_mod_triggers(
    al_if(al_is_null(xme_mods), [&]() { return forms0b; }, [&]() { return xa_append_fast(forms0b, xme_mods); }),
    nullptr,
    trigs0
  );
  const auto trigs = xa_xif_slash_mod_triggers(trigs0, al_head(mtrig), al_tail(mtrig));
  const auto tline = xa_join_rev(al_cons("\n", xa_xif_join_names(trigs, al_list("T"))));
  const auto mlines = xa_xif_meta_lines(metas, nullptr);
  return xa_join_rev(
    xa_rev_prepend(
      al_reverse(al_nth(int64_t{0}, r2)),
      xa_rev_prepend(al_reverse(mlines), al_list(tline, "XIF1\n"))
    )
  );
}

/// Interface items handed to xa-compile-xao: (xif-meta <meta>) / (xif-sig "<name>" <arity> <stub>)
/// Check whether a parsed XIF interface item tuple has head tag `kind` (`xif-meta` or `xif-sig`).
[[nodiscard]] AlVal xa_xif_item_kind_p(auto it, auto kind) {
  return (al_is_pair(it) &&
    al_is_sym(al_head(it)) &&
    al_equal(al_string_downcase(al_str(al_head(it))), kind));
}

/// Extract the list of raw `__xa_struct_meta`/`__xa_data_meta`/`__xa_type_meta` forms from XIF interface items (the
/// linker's `__xa_data_base` tag pins are left to `xa-xif-pick-dbase-pins`, Wave-T14 templates to `xa-tgx-pick-items`,
/// and W13-C `abi-entry` records, which are no meta forms, to `xa-xif-abi-entry-stale-items`).
[[nodiscard]] AlVal xa_xif_pick_item_metas(auto items, auto acc) {
  if (al_is_null(items)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(items);
    return xa_xif_pick_item_metas(
      al_tail(items),
      [&]() -> AlVal {
        if (al_truthy(xa_xif_item_kind_p(it, "xif-meta")) &&
          (!al_truthy(xa_xif_dbase_pin_item_p(it))) &&
          (!(al_truthy(xa_tgx_meta_p(al_nth(int64_t{1}, it))))) &&
          (!al_truthy(xa_xif_abi_item_p(it)))) {
          return al_cons(al_nth(int64_t{1}, it), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Check whether an interface item is a linker `(xif-meta (__xa_data_base ...))` ADT tag-base pin.
[[nodiscard]] AlVal xa_xif_dbase_pin_item_p(auto it) {
  const auto m = al_nth(int64_t{1}, it);
  return (al_is_pair(m) &&
    al_is_sym(al_head(m)) &&
    al_equal(al_string_downcase(al_str(al_head(m))), "__xa_data_base"));
}

/// Extract the `(__xa_data_base "name" base)` pins the linker computed so this unit's own `data` declarations take the
/// same tag bases as in a whole-program build of the manifest.
[[nodiscard]] AlVal xa_xif_pick_dbase_pins(auto items, auto acc) {
  if (al_is_null(items)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(items);
    return xa_xif_pick_dbase_pins(
      al_tail(items),
      al_if((al_truthy(xa_xif_item_kind_p(it, "xif-meta")) && al_truthy(xa_xif_dbase_pin_item_p(it))), [&]() { return al_cons(al_nth(int64_t{1}, it), acc); }, [&]() { return acc; })
    );
  }
}

/// Record an external function's unique-parameter bitmask under `?xu <name>` in the module's globals map.
[[nodiscard]] AlVal xa_xif_record_xu(auto name, auto pu, auto mod) {
  const auto umask = xa_xao_pu_mask(pu, int64_t{0}, int64_t{0});
  if (umask > int64_t{0}) {
    const auto k = al_cat(" ?xu ", al_string_downcase(name));
    const auto nglobs = xa_sb_put(k, umask, xa_cmod_xcmglobs(mod));
    return xa_cmod_upd(mod, al_sym(":globs"), nglobs);
  } else {
    return mod;
  }
}

/// Check whether any raw type expression in worklist `stk` uses a parameterized container or generic type.
/// A Wave-T9B length-indexed vector (`(f64-vec 16)` .. `(u8-vec 16)`, and their `!`-unique spellings) counts:
/// its fixed length is part of the signature a sibling unit must see, so the raw form has to be recorded.
/// `(vec T N)` needs no entry of its own, as `vec` is already a parameterized head. A Wave-T18 `&` borrow type counts
/// too, so an importer learns the borrow slot from the raw signature.
[[nodiscard]] AlVal xa_xif_raw_has_param_p(auto stk, auto stypes) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_truthy(xa_bor_type_p(x))) {
      return true;
    } else if (al_is_pair(x) && al_is_sym(al_head(x)) && al_is_pair(al_tail(x))) {
      const auto hs = al_string_downcase(al_str(al_head(x)));
      if (al_equal(hs, "vec") ||
        al_equal(hs, "!vec") ||
        al_equal(hs, "list") ||
        al_equal(hs, "pvec") ||
        al_equal(hs, "map") ||
        al_equal(hs, "!map") ||
        al_equal(hs, "pair") ||
        al_equal(hs, "slice") ||
        al_equal(hs, "fn") ||
        al_equal(hs, "?") ||
        al_equal(hs, "tuple") ||
        al_equal(hs, "future") ||
        al_equal(hs, "values")) {
        return true;
      } else if (al_truthy(xa_xif_lenvec_head_p(hs))) {
        return true;
      } else if (al_equal(hs, "struct")) {
        return xa_xif_raw_has_param_p(rem, stypes);
      } else {
        const auto tm = al_if(al_is_null(stypes), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat(" ?typmeta:", hs), stypes); });
        if ((!al_is_null(tm)) && (al_nth(int64_t{0}, tm) > int64_t{0})) {
          return true;
        } else {
          return xa_xif_raw_has_param_p(xa_rev_prepend(al_tail(x), rem), stypes);
        }
      }
    } else if (al_is_pair(x)) {
      return xa_xif_raw_has_param_p(al_cons(al_head(x), al_cons(al_tail(x), rem)), stypes);
    } else {
      return xa_xif_raw_has_param_p(rem, stypes);
    }
  }
}

/// Record a cross-module function's raw parameterized signature under ` ?gfn:<fname>` and optional ` ?gfntp:<fname>` (enabling ` ?has_gen` when needed).
[[nodiscard]] AlVal xa_xif_record_gfn(auto fname, auto rawptypes, auto rawret, auto hasret, auto fntps, auto need_gen, auto mod) {
  const auto tt = xa_cmod_typtbl(mod);
  const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
  const auto st0 = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  const auto st1 = [&]() -> AlVal {
    if ((al_truthy(need_gen) || (!al_is_null(fntps))) &&
      (al_is_null(st0) || al_is_null(xa_sb_get(" ?has_gen", st0)))) {
      return xa_sb_put(" ?has_gen", true, st0);
    } else {
      return st0;
    }
  }();
  if (al_is_null(st1) || al_is_null(xa_sb_get(" ?has_gen", st1))) {
    return mod;
  } else {
    const auto st2 = xa_sb_put(
      al_cat(" ?gfn:", fname),
      al_cons(rawptypes, al_if(al_truthy(hasret), [&]() { return rawret; }, [&]() { return nullptr; })),
      st1
    );
    const auto st3 = al_if(al_is_null(fntps), [&]() { return st2; }, [&]() { return xa_sb_put(al_cat(" ?gfntp:", fname), fntps, st2); });
    return xa_cmod_set_typtbl(mod, al_list(ft, st3));
  }
}

/// Check whether a raw type expression in a sibling XIF stub references only types known to `stypes` or `fntpset`
/// (strictly: an unknown bare name is not assumed to be a struct).
[[nodiscard]] AlVal xa_xif_type_known_p(auto rawt, auto stypes, auto fntpset) {
  return xa_is_type_expr_loop(al_list(al_cons(rawt, nullptr)), stypes, true, fntpset, true, true);
}

/// Fails closed when a sibling XIF stub type is unknown to this unit (its own and every pulled sibling's
/// struct/data/alias metas are in `stypes` by now), instead of silently erasing it to `any` or misreading
/// an alias name as a struct.
[[nodiscard]] AlVal xa_xif_chk_known_type(auto rawt, auto stypes, auto fntpset, auto name) {
  if (al_truthy(xa_xif_type_known_p(rawt, stypes, fntpset))) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("Link error: interface of ", al_cat(name, al_cat(" references unknown type ", xa_std_format_sexp(rawt))))));
  }
}

/// Checks every typed parameter of a sibling XIF stub with `xa-xif-chk-known-type`; a string-spelled type
/// (`(v "!vec")`) is kept only for the uniqueness mask and drops to an untyped parameter, as before.
[[nodiscard]] AlVal xa_xif_sanitize_params(auto ps, auto stypes, auto fntpset, auto name, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    if (al_is_null((al_is_pair(p) && al_is_pair(al_tail(p))))) {
      return xa_xif_sanitize_params(al_tail(ps), stypes, fntpset, name, al_cons(p, acc));
    } else if (al_is_str(al_nth(int64_t{1}, p))) {
      return xa_xif_sanitize_params(al_tail(ps), stypes, fntpset, name, al_cons(al_head(p), acc));
    } else {
      [[maybe_unused]] const auto _ok = xa_xif_chk_known_type(al_nth(int64_t{1}, p), stypes, fntpset, name);
      return xa_xif_sanitize_params(al_tail(ps), stypes, fntpset, name, al_cons(p, acc));
    }
  }
}

/// Register a sibling module's `xif-sig` stub (expanding any seeded `__xa_type_meta` aliases first) into the current module.
[[nodiscard]] AlVal xa_xif_apply_sig_if(auto name, auto stub0, auto ifm, auto mod) {
  const auto stub = [&]() -> AlVal {
    if (al_is_null(ifm)) {
      return stub0;
    } else {
      const auto ex = xa_expand_type_aliases_if(al_list(stub0), ifm);
      if (al_is_pair(ex)) {
        return al_head(ex);
      } else {
        return stub0;
      }
    }
  }();
  const auto tt0 = xa_cmod_typtbl(mod);
  const auto stypes = al_if(al_is_null(tt0), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt0)); });
  const auto hdr = al_if(al_is_pair(al_tail(stub)), [&]() { return al_nth(int64_t{1}, stub); }, [&]() { return nullptr; });
  const auto isgenfn = al_is_pair(hdr);
  const auto hinfo = al_if(al_truthy(isgenfn), [&]() { return xa_parse_fn_hdr(hdr, "Function error"); }, [&]() { return nullptr; });
  const auto fntps = al_if(al_truthy(isgenfn), [&]() { return al_nth(int64_t{2}, hinfo); }, [&]() { return nullptr; });
  const auto fneff = al_if(al_truthy(isgenfn), [&]() { return al_nth(int64_t{3}, hinfo); }, [&]() { return nullptr; });
  const auto fntpset = al_if(al_is_null(fntps), [&]() { return nullptr; }, [&]() { return xa_str_list_to_avl(fntps, nullptr); });
  const auto effset = al_if(al_is_null(fneff), [&]() { return nullptr; }, [&]() { return xa_str_list_to_avl(fneff, nullptr); });
  const auto rawparams = al_nth(int64_t{2}, stub);
  const auto pu0 = xa_parse_param_uniques(rawparams, nullptr, nullptr);
  const auto pu = al_cons(xa_bor_cap60(al_head(pu0), int64_t{0}, nullptr), al_tail(pu0));
  const auto params = xa_xif_sanitize_params(rawparams, stypes, fntpset, name, nullptr);
  const auto pr = xa_parse_typed_params_tp(
    params,
    stypes,
    fntpset,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(stub))));
  const auto rawret0 = [&]() -> AlVal {
    if (al_truthy(al_head(sig))) {
      if (al_truthy(xa_xif_lenvec_ret_p(al_nth(int64_t{1}, sig)))) {
        return al_nth(int64_t{1}, sig);
      } else {
        return al_head(xa_split_ret_refinement_tp(al_nth(int64_t{1}, sig), stypes, true, fntpset));
      }
    } else {
      return nullptr;
    }
  }();
  const auto ret_ok = al_and(
    al_head(sig),
    [&]() -> AlVal {
      return al_and(
        (!al_is_str(rawret0)),
        [&]() -> AlVal {
          return xa_xif_chk_known_type(rawret0, stypes, fntpset, name);
        }
      );
    }
  );
  const auto rawret = al_if(al_truthy(ret_ok), [&]() { return rawret0; }, [&]() { return nullptr; });
  const auto rtype = al_if(al_truthy(ret_ok), [&]() { return xa_norm_type_val_in(rawret, stypes, true, fntpset, true); }, [&]() { return int64_t{0}; });
  const auto runiq = al_if((al_truthy(al_head(sig)) && al_truthy(xa_type_is_unique_p(rawret0))), [&]() { return xa_type_unique_base(rawret0); }, [&]() { return nullptr; });
  const auto sname = [&]() -> AlVal {
    if (al_truthy(isgenfn)) {
      return al_str(al_head(hdr));
    } else if (al_is_sym(hdr)) {
      return al_str(hdr);
    } else {
      return name;
    }
  }();
  const auto rawptypes = al_nth(int64_t{4}, pr);
  [[maybe_unused]] const auto _effok = xa_validate_fn_type_effs(
    al_if(al_truthy(ret_ok), [&]() { return al_cons(rawret, rawptypes); }, [&]() { return rawptypes; }),
    effset
  );
  const auto cres = al_if(al_truthy(al_nth(int64_t{2}, sig)), [&]() { return xa_parse_fn_cap_spec_in(al_nth(int64_t{3}, sig), effset); }, [&]() { return nullptr; });
  const auto fneffdecl = al_if(al_is_null(cres), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, cres); });
  const auto need_gen = al_or(
    isgenfn,
    [&]() -> AlVal {
      return al_or(
        (!al_is_null(fneff)),
        [&]() -> AlVal {
          return al_or(
            (!al_is_null(fneffdecl)),
            [&]() -> AlVal {
              return xa_xif_raw_has_param_p(
                al_if(al_truthy(ret_ok), [&]() { return al_cons(rawret, rawptypes); }, [&]() { return rawptypes; }),
                stypes
              );
            }
          );
        }
      );
    }
  );
  const auto mod1 = xa_bor_record_xb(
    name,
    al_head(pu),
    xa_xif_record_xu(
      name,
      al_head(pu),
      xa_scan_record_fnmeta(sname, al_cons(al_tail(pu), al_head(pu)), runiq, nullptr, mod)
    )
  );
  const auto mod2 = xa_xif_put_extft(name, al_nth(int64_t{1}, pr), rtype, al_nth(int64_t{2}, pr), mod1);
  const auto mod3 = al_if(al_equal(sname, name), [&]() { return mod2; }, [&]() { return xa_xif_put_extft(sname, al_nth(int64_t{1}, pr), rtype, al_nth(int64_t{2}, pr), mod2); });
  const auto mod4 = xa_xif_record_gfn(name, rawptypes, rawret, ret_ok, fntps, need_gen, mod3);
  const auto mod5 = al_if(al_equal(sname, name), [&]() { return mod4; }, [&]() { return xa_xif_record_gfn(sname, rawptypes, rawret, ret_ok, fntps, need_gen, mod4); });
  const auto mod6 = xa_scan_record_fneff(name, fneff, fneffdecl, mod5);
  const auto ridx = xa_rest_marker_idx(rawparams, int64_t{0});
  const auto mod6b = xa_xif_record_xnull(name, sname, rawparams, al_nth(int64_t{4}, sig), mod6);
  const auto mod7 = al_if((ridx < int64_t{0}), [&]() { return mod6b; }, [&]() { return xa_xif_record_rest(name, ridx, mod6b); });
  if (al_equal(sname, name)) {
    return mod7;
  } else {
    const auto mod8 = xa_scan_record_fneff(sname, fneff, fneffdecl, mod7);
    if (ridx < int64_t{0}) {
      return mod8;
    } else {
      return xa_xif_record_rest(sname, ridx, mod8);
    }
  }
}

/// Records a sibling's generated nullary constructor, proven by its stub's tag-only body (`xa-xif-null-body`), under
/// `" ?xnull:<name>"` = tag, which `xa-trdyn-null-ok-p` reads for a `(C)` call no local definition answers.
[[nodiscard]] AlVal xa_xif_record_xnull(auto name, auto sname, auto rawparams, auto body, auto mod) {
  if (al_is_null(rawparams) &&
    al_is_pair(body) &&
    al_is_null(al_tail(body)) &&
    al_truthy(xa_xif_null_lit_p(al_head(body)))) {
    const auto tt = xa_cmod_typtbl(mod);
    const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
    const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
    const auto k = al_nth(int64_t{1}, al_head(body));
    const auto st1 = xa_sb_put(al_cat(" ?xnull:", al_string_downcase(name)), k, st);
    return xa_cmod_set_typtbl(
      mod,
      al_list(ft, xa_sb_put(al_cat(" ?xnull:", al_string_downcase(sname)), k, st1))
    );
  } else {
    return mod;
  }
}

/// Record an imported sibling's `&rest` arity under `" ?rest:<name>"` and queue the name in `" ?rest_ext"`,
/// the list `xa-rstl-lower-cmod` reads so a cross-unit variadic call packs exactly like a same-file one.
[[nodiscard]] AlVal xa_xif_record_rest(auto name, auto ridx, auto mod) {
  const auto tt = xa_cmod_typtbl(mod);
  const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
  const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  const auto st1 = xa_sb_put(al_cat(" ?rest:", name), ridx, st);
  return xa_cmod_set_typtbl(
    mod,
    al_list(
      ft,
      xa_sb_put(" ?rest_ext", al_cons(name, xa_sb_get_val(" ?rest_ext", st1)), st1)
    )
  );
}

/// Append an external function's `(ptypes . rtype)` signature to the `?extft` entry of the module's type table.
[[nodiscard]] AlVal xa_xif_put_extft(auto name, auto ptypes, auto rtype, auto hastyp, auto mod) {
  if (al_truthy(hastyp) || (!(al_equal(rtype, int64_t{0})))) {
    const auto tt = xa_cmod_typtbl(mod);
    const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
    const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
    const auto old = [&]() -> AlVal {
      const auto h = xa_sb_get(" ?extft", st);
      if (al_is_null(h)) {
        return nullptr;
      } else {
        return al_tail(h);
      }
    }();
    return xa_cmod_set_typtbl(
      mod,
      al_list(
        ft,
        xa_sb_put(" ?extft", al_cons(al_cons(name, al_cons(ptypes, rtype)), old), st)
      )
    );
  } else {
    return mod;
  }
}

/// Tail-recursive worker applying all `xif-sig` items with seeded sibling `ifm` type-alias metadata, and marking every
/// `xif-ustd` name (a sibling's user definition of a stdlib function) ` ?user_std:` like a same-unit override (U4).
[[nodiscard]] AlVal xa_xif_apply_sigs_loop(auto items, auto ifm, auto mod) {
  if (al_is_null(items)) {
    return mod;
  } else {
    const auto it = al_head(items);
    if (al_truthy(xa_xif_item_kind_p(it, "xif-sig"))) {
      const auto fx = xa_trdyn_stub_fix(al_nth(int64_t{3}, it), ifm, mod);
      return xa_xif_apply_sigs_loop(
        al_tail(items),
        ifm,
        xa_xif_apply_sig_if(al_nth(int64_t{1}, it), al_head(fx), ifm, al_tail(fx))
      );
    } else if (al_truthy(xa_xif_item_kind_p(it, "xif-ustd"))) {
      return xa_xif_apply_sigs_loop(
        al_tail(items),
        ifm,
        xa_scan_pre_mark_user_std(al_nth(int64_t{1}, it), mod)
      );
    } else {
      return xa_xif_apply_sigs_loop(al_tail(items), ifm, mod);
    }
  }
}

/// Raw parameter and return type expressions of an (alias-expanded) `xif-sig` stub, skipping string-spelled types.
[[nodiscard]] AlVal xa_xif_stub_raw_types(auto stub) {
  const auto ps = al_if(al_is_pair(al_tail(al_tail(stub))), [&]() { return al_nth(int64_t{2}, stub); }, [&]() { return nullptr; });
  const auto sig = xa_split_defun_sig(al_if(al_is_pair(al_tail(al_tail(stub))), [&]() { return al_tail(al_tail(al_tail(stub))); }, [&]() { return nullptr; }));
  const auto pts = xa_xif_param_raw_types(ps, nullptr);
  if (al_truthy(al_head(sig)) && (!(al_is_str(al_nth(int64_t{1}, sig))))) {
    return al_cons(al_nth(int64_t{1}, sig), pts);
  } else {
    return pts;
  }
}

/// Collects the declared raw types of a stub parameter list (non-string annotations only).
[[nodiscard]] AlVal xa_xif_param_raw_types(auto ps, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return acc;
  } else if (al_is_pair(al_head(ps)) &&
    al_is_pair(al_tail(al_head(ps))) &&
    (!(al_is_str(al_nth(int64_t{1}, al_head(ps)))))) {
    return xa_xif_param_raw_types(al_tail(ps), al_cons(al_nth(int64_t{1}, al_head(ps)), acc));
  } else {
    return xa_xif_param_raw_types(al_tail(ps), acc);
  }
}

/// Tests whether any sibling `xif-sig` stub is generic or uses a parameterized type known from the sibling metas, i.e.
/// whether applying the stubs will turn on Wave-2 (`" ?has_gen"`).
[[nodiscard]] AlVal xa_xif_sigs_need_gen_p(auto items, auto ifm, auto stypes) {
  if (al_is_null(items)) {
    return nullptr;
  } else {
    const auto it = al_head(items);
    if (al_truthy(xa_xif_item_kind_p(it, "xif-sig"))) {
      const auto stub0 = al_nth(int64_t{3}, it);
      const auto stub = [&]() -> AlVal {
        if (al_is_null(ifm)) {
          return stub0;
        } else {
          const auto ex = xa_expand_type_aliases_if(al_list(stub0), ifm);
          if (al_is_pair(ex)) {
            return al_head(ex);
          } else {
            return stub0;
          }
        }
      }();
      const auto hdr = al_if(al_is_pair(al_tail(stub)), [&]() { return al_nth(int64_t{1}, stub); }, [&]() { return nullptr; });
      if (al_is_pair(hdr) || al_truthy(xa_xif_raw_has_param_p(xa_xif_stub_raw_types(stub), stypes))) {
        return true;
      } else {
        return xa_xif_sigs_need_gen_p(al_tail(items), ifm, stypes);
      }
    } else {
      return xa_xif_sigs_need_gen_p(al_tail(items), ifm, stypes);
    }
  }
}

/// Stubs are applied after the unit's own scan, but a generic/parameterized sibling stub must turn on `" ?has_gen"`
/// BEFORE it, so own functions record their raw `" ?gfn:"` signatures (and explicit `-> any` stays `any`).
[[nodiscard]] AlVal xa_xif_pre_mark_gen(auto items, auto ifm, auto mod) {
  const auto tt = xa_cmod_typtbl(mod);
  const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  if ((!al_is_null(st)) && al_truthy(xa_sb_has_p(" ?has_gen", st))) {
    return mod;
  } else if (al_truthy(xa_xif_sigs_need_gen_p(items, ifm, st))) {
    return xa_scan_pre_mark_gen(mod);
  } else {
    return mod;
  }
}

/// Expand built-in macros (`struct`/`data`/type aliases) against sibling metas and the linker's ADT tag-base pins,
/// localize module-private generated struct/data helpers, enforce reserved stdlib names on expanded defs (unless
/// compiling `std_`), resolve caller and sibling aliases for Wave-2 pre-marking, and scan.
[[nodiscard]] AlVal xa_xif_scan_unit(auto forms, auto objid, auto items, auto ifm, auto privmap, auto mod) {
  [[maybe_unused]] const auto _pchk = xa_check_pure_syntax(forms);
  [[maybe_unused]] const auto _nchk = xa_mod_chk_nested_modimp(forms);
  const auto mforms = al_if(al_truthy(xa_mod_has_forms_p(forms)), [&]() { return xa_expand_modules_if(forms, ifm); }, [&]() { return forms; });
  const auto xr = xa_expand_macros_seeded_x(
    mforms,
    xa_append_fast(ifm, xa_xif_pick_dbase_pins(items, nullptr)),
    xa_tgx_pick_items(items, nullptr),
    privmap,
    true,
    items
  );
  const auto linked = al_tail(xr);
  const auto xforms = xa_tgx_globalize(
    xa_mod_localize_priv_defs(al_head(xr), privmap, nullptr),
    xa_tgx_union(al_nth(int64_t{1}, linked), nullptr),
    nullptr
  );
  [[maybe_unused]] const auto _rsv = al_if(al_equal(objid, "std_"), [&]() { return true; }, [&]() { return xa_xao_chk_reserved_defs(xforms); });
  const auto alias_metas = xa_append_fast(ifm, xa_ta_own_metas(mforms, ifm));
  const auto items_2 = xa_nte_rw_items(items, ifm);
  [[maybe_unused]] const auto _x_th_1 = mod;
  [[maybe_unused]] const auto _x_th_2 = xa_scan_pre_metas(ifm, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_xif_pre_mark_gen(items_2, alias_metas, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_scan_pre_metas(xforms, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_scan_top_raw(xforms, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_xif_apply_sigs_loop(items_2, alias_metas, _x_th_5);
  return xa_tgx_mark_mod(linked, _x_th_6);
}

/// Check whether an ASCII byte is horizontal whitespace (space, tab, or CR) for manifest parsing.
[[nodiscard]] bool xa_uxd_ws_p(int64_t ch) {
  return (al_equal(ch, int64_t{32}) || al_equal(ch, int64_t{9}) || al_equal(ch, int64_t{13}));
}

/// Advance an index past leading horizontal whitespace in a daemon manifest line.
[[nodiscard]] int64_t xa_uxd_skip_ws_l(std::string s, int64_t i, int64_t end) {
  if (i >= end) {
    return i;
  } else if (xa_uxd_ws_p(al_at(s, i))) {
    return xa_uxd_skip_ws_l(s, (i + int64_t{1}), end);
  } else {
    return i;
  }
}

/// Trim trailing horizontal whitespace from a daemon manifest line.
[[nodiscard]] int64_t xa_uxd_trim_ws_r(std::string s, int64_t l0, int64_t i) {
  if (i <= l0) {
    return i;
  } else if (xa_uxd_ws_p(al_at(s, (i - int64_t{1})))) {
    return xa_uxd_trim_ws_r(s, l0, (i - int64_t{1}));
  } else {
    return i;
  }
}

/// Join a base directory and relative file path for daemon manifest resolution.
[[nodiscard]] std::string xa_uxd_join_path(std::string dir, std::string rel) {
  if (al_equal(dir, ".")) {
    return rel;
  } else if (al_equal(dir, "/")) {
    return al_cat("/", rel);
  } else {
    return al_cat(dir, al_cat("/", rel));
  }
}

/// Check via `sys-stat` whether a path exists and is a regular file (rejects directories, FIFOs, sockets, and devices).
// effects: !fs-ro
[[nodiscard]] AlVal xa_uxd_regfile_p(auto p) {
  const auto st = al_sys_stat(p);
  return (al_is_pair(st) && ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768}));
}

/// Parse a newline-delimited manifest file (ignoring comments/blanks) and parse all referenced `.aln` source files.
// effects: !fs-ro
[[nodiscard]] AlVal xa_uxd_man_loop(auto text, auto pos, auto n, auto mdir, auto acc) {
  if (pos >= n) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto nl = al_string_find(text, "\n", pos);
    const auto raw_end = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return nl; });
    const auto nxt = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return (nl + int64_t{1}); });
    const auto l0 = xa_uxd_skip_ws_l(al_narrow<std::string>(text), al_narrow<int64_t>(pos), raw_end);
    const auto l1 = xa_uxd_trim_ws_r(al_narrow<std::string>(text), l0, raw_end);
    if ((l0 >= l1) || al_equal(al_at(text, l0), int64_t{35})) {
      return xa_uxd_man_loop(text, nxt, n, mdir, acc);
    } else {
      const auto entry = al_sub(text, l0, l1);
      const auto fpath = al_if(al_equal(al_at_c<0>(entry), int64_t{47}), [&]() { return entry; }, [&]() { return xa_uxd_join_path(al_narrow<std::string>(mdir), entry); });
      if (al_is_null(xa_uxd_regfile_p(fpath))) {
        return al_cons(nullptr, al_cat("manifest entry not found: ", entry));
      } else {
        const auto pforms = xa_std_parse_lisp(al_read_file(fpath));
        return xa_uxd_man_loop(text, nxt, n, mdir, xa_rev_prepend(pforms, acc));
      }
    }
  }
}

/// Load and parse all source files listed in a compiler-daemon manifest file.
// effects: !fs-ro
[[nodiscard]] AlVal xa_uxd_read_manifest(auto mpath, auto cwd) {
  if (al_is_null(xa_uxd_regfile_p(mpath))) {
    return al_cons(nullptr, al_cat("manifest file not found: ", mpath));
  } else {
    const auto text = al_read_file(mpath);
    return xa_uxd_man_loop(text, int64_t{0}, al_len(text), cwd, nullptr);
  }
}

/// Replace CR/LF bytes with spaces so daemon protocol replies remain single-line framed.
[[nodiscard]] std::string xa_uxd_one_line_loop(std::string s, int64_t i, int64_t n, XaCompStrList acc) {
  if (i >= n) {
    return xa_join_rev(acc);
  } else {
    const auto c = al_at(s, i);
    const auto p = al_if((al_equal(c, int64_t{10}) || al_equal(c, int64_t{13})), [&]() { return " "; }, [&]() { return al_sub(s, i, (i + int64_t{1})); });
    return xa_uxd_one_line_loop(s, (i + int64_t{1}), n, al_cons(p, acc));
  }
}

/// Sanitize an arbitrary message string into a single-line daemon response.
[[nodiscard]] std::string xa_uxd_one_line(std::string s) {
  return xa_uxd_one_line_loop(s, int64_t{0}, al_len(s), nullptr);
}

/// Write a bounded-timeout reply to a client Unix socket fd and close it.
// effects: !net
[[nodiscard]] AlVal xa_uxd_reply_close(auto cfd, auto msg) {
  (void)(unix_write_bounded(cfd, msg, int64_t{2000}));
  return unix_close(cfd);
}

/// Verify a single capability token requested for daemon eval is empty or `none`.
[[nodiscard]] bool xa_uxd_eval_cap_safe_p(std::string c) {
  return (al_equal(c, "") || al_equal(c, "none"));
}

/// Verify every comma-separated capability token in a daemon eval request is safe (`none`).
[[nodiscard]] bool xa_uxd_eval_caps_list_ok_p(XaCompStrList xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (xa_uxd_eval_cap_safe_p(al_head(xs))) {
    return xa_uxd_eval_caps_list_ok_p(al_tail(xs));
  } else {
    return false;
  }
}

/// Reject any daemon `(eval ...)` request asking for capabilities beyond `none`.
[[nodiscard]] AlVal xa_uxd_eval_caps_ok_p(auto caps) {
  if (al_is_null(caps)) {
    return true;
  } else if (al_is_str(caps)) {
    if (al_equal(caps, "") || al_equal(caps, "none")) {
      return true;
    } else {
      return xa_uxd_eval_caps_list_ok_p(xa_split_comma(caps));
    }
  } else {
    return nullptr;
  }
}

/// Check that a daemon compile request path is a non-empty absolute path starting with `/`.
[[nodiscard]] AlVal xa_uxd_absolute_path_p(auto path) {
  return (al_is_str(path) && (al_len(path) > int64_t{0}) && al_equal(al_at_c<0>(path), int64_t{47}));
}

/// Validate a 13- or 14-element `compile-v2` daemon request (compiler binary fingerprint and absolute paths) and
/// read/parse its source or manifest.
// effects: !fs
[[nodiscard]] AlVal xa_uxd_read_compile_req(auto req, auto fingerprint) {
  const auto rlen = xa_list_len(req);
  if (((!(al_equal(rlen, int64_t{13}))) && (!(al_equal(rlen, int64_t{14})))) ||
    (!(al_equal(al_nth(int64_t{11}, req), fingerprint)))) {
    return al_cons(nullptr, "bad compile request or compiler identity mismatch");
  } else {
    const auto src_path = al_nth(int64_t{1}, req);
    const auto out_path = al_nth(int64_t{2}, req);
    const auto is_man = al_nth(int64_t{9}, req);
    if (al_is_null(xa_uxd_absolute_path_p(src_path)) ||
      al_is_null(xa_uxd_absolute_path_p(out_path)) ||
      al_is_null(xa_uxd_absolute_path_p(al_nth(int64_t{12}, req)))) {
      return al_cons(nullptr, "bad compile paths");
    } else if (al_truthy([&]() -> AlVal {
      const auto st = sys_lstat(out_path);
      return (al_is_pair(st) && (!((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768})));
    }())) {
      return al_cons(nullptr, "refusing symlink or non-regular output path");
    } else if (al_truthy(is_man)) {
      return xa_uxd_read_manifest(src_path, al_nth(int64_t{12}, req));
    } else if (al_is_null(xa_uxd_regfile_p(src_path))) {
      return al_cons(nullptr, "file not found");
    } else {
      return al_cons(true, xa_std_parse_lisp(al_read_file(src_path)));
    }
  }
}

/// Compile the `(forms . privmap)` of `xa-expand-user-macros-try` for a daemon `compile-v2` request through the AIR
/// x86-64 pipeline (request caps, shake, -O2, contracts, trace, and `--no-typecheck`/`--strict-types`, as the cold
/// `alien` build) and write the ELF.
// effects: (!jit !try !fs)
[[nodiscard]] AlVal xa_uxd_handle_compile_air(auto fpm, auto req) {
  const auto caps = al_nth(int64_t{3}, req);
  const auto trace_fn = al_nth(int64_t{8}, req);
  const auto tfn = al_if((al_is_str(trace_fn) && (al_len(trace_fn) > int64_t{0})), [&]() { return trace_fn; }, [&]() { return nullptr; });
  const auto tc_raw = xa_nth_safe(int64_t{13}, req);
  const auto tc_mode = [&]() -> AlVal {
    if (al_eq(tc_raw, al_sym("strict"))) {
      return al_sym("strict");
    } else if (!al_is_null(tc_raw)) {
      return true;
    } else {
      return nullptr;
    }
  }();
  const auto cmod = xa_air_prep_cmod_tc(
    al_head(fpm),
    al_if(al_is_null(caps), [&]() { return "all"; }, [&]() { return caps; }),
    al_nth(int64_t{4}, req),
    al_nth(int64_t{10}, req),
    al_nth(int64_t{5}, req),
    al_nth(int64_t{6}, req),
    al_nth(int64_t{7}, req),
    tfn,
    true,
    tc_mode,
    al_if(al_is_null(al_tail(fpm)), [&]() { return true; }, [&]() { return al_tail(fpm); })
  );
  const auto packed = xa_compile_air_m4b_cmod_elf(cmod, al_nth(int64_t{10}, req));
  (void)(xa_write_elf_raw(al_nth(int64_t{2}, req), packed));
  return al_cat("OK ", al_cat(al_str(al_head(packed)), "\n"));
}

/// Error payload of a failed `xa-try` (or an error message) as text.
[[nodiscard]] AlVal xa_uxd_err_text(auto v) {
  if (al_is_str(v)) {
    return v;
  } else {
    return al_format_sexp(v);
  }
}

/// Single-line `ERR <msg>` daemon reply for an error payload.
[[nodiscard]] AlVal xa_uxd_err_line(auto v) {
  return al_cat("ERR ", al_cat(xa_uxd_one_line(xa_uxd_err_text(v)), "\n"));
}

/// Compile a prepared request inside `xa-try` and return its `OK <bytes>` / `ERR <msg>` reply line.
// effects: (!jit !try !fs)
[[nodiscard]] AlVal xa_uxd_compile_air_reply(auto req, auto fpm) {
  const auto res = al_try([=]() -> AlVal {
    return xa_uxd_handle_compile_air(fpm, req);
  });
  if (al_equal(al_at_c<0>(res), al_sym("ok"))) {
    return al_at_c<1>(res);
  } else {
    return xa_uxd_err_line(al_at_c<1>(res));
  }
}

/// Parse and clamp a 7- or 8-element daemon `(eval ...)` request (checking capability safety, mem/step caps, and optional typecheck mode `nil`/`t`/`strict`).
[[nodiscard]] AlVal xa_uxd_eval_parse(auto req) {
  const auto rlen = xa_list_len(req);
  if ((!(al_equal(rlen, int64_t{7}))) && (!(al_equal(rlen, int64_t{8})))) {
    return al_cons(nullptr, "bad eval request");
  } else {
    const auto forms_raw = al_nth(int64_t{1}, req);
    const auto fn_name = al_nth(int64_t{2}, req);
    const auto args_raw = al_nth(int64_t{3}, req);
    const auto caps = al_nth(int64_t{4}, req);
    const auto mb_raw = al_nth(int64_t{5}, req);
    const auto ms_raw = al_nth(int64_t{6}, req);
    const auto tc_raw = xa_nth_safe(int64_t{7}, req);
    const auto tc_mode = [&]() -> AlVal {
      if (al_eq(tc_raw, al_sym("strict"))) {
        return al_sym("strict");
      } else if (!al_is_null(tc_raw)) {
        return true;
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(al_is_str(fn_name))) {
      return al_cons(nullptr, "bad eval fn name");
    } else if (al_is_null(xa_uxd_eval_caps_ok_p(caps))) {
      return al_cons(nullptr, "eval daemon forbids requested capability");
    } else {
      const auto max_bytes = [&]() -> AlVal {
        if (al_is_int(mb_raw) && (mb_raw > int64_t{0})) {
          if (mb_raw > int64_t{67108864}) {
            return int64_t{67108864};
          } else {
            return mb_raw;
          }
        } else {
          return int64_t{1048576};
        }
      }();
      const auto max_steps = [&]() -> AlVal {
        if (al_is_int(ms_raw) && (ms_raw > int64_t{0})) {
          if (ms_raw > int64_t{10000000}) {
            return int64_t{10000000};
          } else {
            return ms_raw;
          }
        } else {
          return int64_t{1000000};
        }
      }();
      const auto forms = al_if(al_is_str(forms_raw), [&]() { return xa_std_parse_lisp(forms_raw); }, [&]() { return forms_raw; });
      const auto args = [&]() -> AlVal {
        if (al_is_str(args_raw)) {
          if (al_equal(args_raw, "") || al_equal(args_raw, "()")) {
            return nullptr;
          } else {
            const auto ap = xa_std_parse_lisp(args_raw);
            if (al_is_null(ap)) {
              return nullptr;
            } else {
              return al_head(ap);
            }
          }
        } else {
          return args_raw;
        }
      }();
      return al_cons(true, al_list(
        forms,
        fn_name,
        args,
        al_if(al_is_null(caps), [&]() { return "none"; }, [&]() { return caps; }),
        max_bytes,
        max_steps,
        tc_mode
      ));
    }
  }
}

/// Worker-side evaluator running a single parsed `(eval ...)` request inside `xa-jit-sandbox` and formatting `OK`/`ERR`.
// effects: !jit
[[nodiscard]] AlVal xa_uxd_run_eval(auto line) {
  const auto parsed = xa_std_parse_lisp(line);
  if (al_is_null(al_is_pair(al_head(parsed))) ||
    al_truthy(al_tail(parsed)) ||
    (!(al_eq(al_head(al_head(parsed)), al_sym("eval"))))) {
    return "ERR bad eval request";
  } else {
    const auto p = xa_uxd_eval_parse(al_head(parsed));
    if (al_is_null(al_head(p))) {
      return al_cat("ERR ", al_tail(p));
    } else {
      const auto spec = al_tail(p);
      const auto res = xa_jit_sandbox(
        al_nth(int64_t{0}, spec),
        al_nth(int64_t{1}, spec),
        al_nth(int64_t{2}, spec),
        al_nth(int64_t{3}, spec),
        al_nth(int64_t{4}, spec),
        al_nth(int64_t{5}, spec)
      );
      if (al_equal(al_at_c<0>(res), al_sym("ok"))) {
        return al_cat("OK ", xa_uxd_one_line(al_format_sexp(al_at_c<1>(res))));
      } else {
        const auto value = al_at_c<1>(res);
        return al_cat("ERR ", xa_uxd_one_line((al_is_str(value) ? al_str(value) : al_str(al_format_sexp(value)))));
      }
    }
  }
}

/// Entry point invoked in an isolated `prlimit`/`timeout` subprocess (`--call xa-uxd-eval-worker`) to run one eval line from stdin.
// effects: (!io !jit)
[[nodiscard]] AlVal xa_uxd_eval_worker() {
  return xa_uxd_run_eval(read_line());
}

/// Inspect a raw daemon `(eval ...)` wire line via pure `xa-std-parse-lisp-try` to decode its optional 8th element (`nil`, `t`, or `strict`).
[[nodiscard]] AlVal xa_uxd_eval_tc_mode(std::string line) {
  const auto pres = al_try_parse_lisp(line);
  if (!(al_eq(al_at_c<0>(pres), al_sym("ok")))) {
    return nullptr;
  } else {
    const auto parsed = al_at_c<1>(pres);
    if (al_is_pair(al_head(parsed)) &&
      al_is_null(al_tail(parsed)) &&
      al_eq(al_head(al_head(parsed)), al_sym("eval"))) {
      const auto v = xa_nth_safe(int64_t{7}, al_head(parsed));
      if (al_eq(v, al_sym("strict"))) {
        return al_sym("strict");
      } else if (!al_is_null(v)) {
        return true;
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Spawn a CPU/AS/time-bounded child compiler subprocess to execute a daemon `(eval ...)` request safely.
// effects: (!exec !net)
[[nodiscard]] AlVal xa_uxd_handle_eval(auto cfd, std::string line) {
  const auto tcm = xa_uxd_eval_tc_mode(line);
  const auto cmd = [&]() -> AlVal {
    if (al_eq(tcm, al_sym("strict"))) {
      return "exec /usr/bin/timeout --kill-after=1s 5s /usr/bin/prlimit --cpu=3:3 --as=536870912:536870912 --core=0:0 -- \"/proc/$PPID/exe\" --raw --strict-types --call xa-uxd-eval-worker";
    } else if (!al_is_null(tcm)) {
      return "exec /usr/bin/timeout --kill-after=1s 5s /usr/bin/prlimit --cpu=3:3 --as=536870912:536870912 --core=0:0 -- \"/proc/$PPID/exe\" --raw --no-typecheck --call xa-uxd-eval-worker";
    } else {
      return "exec /usr/bin/timeout --kill-after=1s 5s /usr/bin/prlimit --cpu=3:3 --as=536870912:536870912 --core=0:0 -- \"/proc/$PPID/exe\" --raw --call xa-uxd-eval-worker";
    }
  }();
  const auto res = al_sys_exec(al_list("/bin/sh", "-c", cmd), al_cat(line, "\n"));
  const auto out = al_head(al_tail(res));
  if (al_equal(al_head(res), int64_t{0}) &&
    (al_len(out) > int64_t{0}) &&
    (al_len(out) <= int64_t{262144})) {
    return xa_uxd_reply_close(cfd, al_cat(xa_uxd_one_line(out), "\n"));
  } else {
    return xa_uxd_reply_close(cfd, "ERR eval worker failed or exceeded a resource limit\n");
  }
}

/// Parse one `(compile-v2 ...)` wire line (pure `xa-std-parse-lisp-try`), validate it under `xa-try`, read its sources
/// and expand user macros: `(t req forms . privmap)` or `(nil . err-msg)`.
// effects: (!try !fs !jit)
[[nodiscard]] AlVal xa_uxd_prep_compile(std::string line, auto fingerprint) {
  const auto pres = al_try_parse_lisp(line);
  if (!(al_eq(al_at_c<0>(pres), al_sym("ok")))) {
    return al_cons(nullptr, "parse error");
  } else {
    const auto parsed = al_at_c<1>(pres);
    if (!(al_is_pair(al_head(parsed)) &&
      al_is_null(al_tail(parsed)) &&
      al_eq(al_head(al_head(parsed)), al_sym("compile-v2")))) {
      return al_cons(nullptr, "bad compile request");
    } else {
      const auto req = al_head(parsed);
      const auto rres = al_try([=]() -> AlVal {
        return xa_uxd_read_compile_req(req, fingerprint);
      });
      if (!(al_equal(al_at_c<0>(rres), al_sym("ok")))) {
        return al_cons(nullptr, xa_uxd_err_text(al_at_c<1>(rres)));
      } else if (al_is_null(al_head(al_at_c<1>(rres)))) {
        return al_cons(nullptr, al_tail(al_at_c<1>(rres)));
      } else {
        const auto ures = xa_expand_user_macros_try(al_tail(al_at_c<1>(rres)));
        if (al_is_null(al_head(ures))) {
          return ures;
        } else {
          return al_cons(true, al_cons(req, al_tail(ures)));
        }
      }
    }
  }
}

/// Handle the control commands of one request line (`(ping)`, `(identity)`, `(eval ...)`, oversized and unknown
/// requests reply and return t; `(quit)` replies and returns nil); a `(compile-v2 ...)` line returns 'compile.
// effects: (!exec !net)
[[nodiscard]] AlVal xa_uxd_dispatch_control(auto cfd, auto line, auto fingerprint) {
  if (al_equal(line, "(ping)")) {
    (void)(xa_uxd_reply_close(cfd, "PONG\n"));
    return true;
  } else if (al_equal(line, "(identity)")) {
    (void)(xa_uxd_reply_close(cfd, al_cat("PONG ", al_cat(fingerprint, "\n"))));
    return true;
  } else if (al_equal(line, "(quit)")) {
    (void)(xa_uxd_reply_close(cfd, "BYE\n"));
    return nullptr;
  } else if (al_len(line) > int64_t{65535}) {
    (void)(xa_uxd_reply_close(cfd, "ERR daemon request too large\n"));
    return true;
  } else if (al_string_eq_at(line, int64_t{0}, "(eval ")) {
    (void)(xa_uxd_handle_eval(cfd, al_narrow<std::string>(line)));
    return true;
  } else if (al_string_eq_at(line, int64_t{0}, "(compile-v2 ")) {
    return al_sym("compile");
  } else {
    (void)(xa_uxd_reply_close(cfd, "ERR unknown command\n"));
    return true;
  }
}

/// Route one daemon request: control and eval commands plus compiles; returns nil after `(quit)`.
// effects: (!exec !net !try !fs !jit)
[[nodiscard]] AlVal xa_uxd_dispatch_air(auto cfd, auto line, auto fingerprint) {
  const auto ctl = xa_uxd_dispatch_control(cfd, line, fingerprint);
  if (!(al_eq(ctl, al_sym("compile")))) {
    return ctl;
  } else {
    const auto pr = xa_uxd_prep_compile(al_narrow<std::string>(line), fingerprint);
    (void)(xa_uxd_reply_close(
      cfd,
      al_if(al_truthy(al_head(pr)), [&]() { return xa_uxd_compile_air_reply(al_head(al_tail(pr)), al_tail(al_tail(pr))); }, [&]() { return xa_uxd_err_line(al_tail(pr)); })
    ));
    return true;
  }
}

/// Close the daemon's listening socket and unlink its path (after `(quit)` or an accept failure), returning 0.
// effects: (!net !fs)
[[nodiscard]] AlVal xa_uxd_shutdown(auto lfd, auto sock_path) {
  (void)(unix_close(lfd));
  [[maybe_unused]] const auto _2 = al_sys_unlink(sock_path);
  return int64_t{0};
}

/// Accept loop of the warm compile daemon: serve one bounded request line per connection until `(quit)`.
// effects: (!exec !net !try !fs !jit)
[[nodiscard]] AlVal xa_uxd_loop_air(auto lfd, auto sock_path, auto fingerprint) {
  const auto cfd = unix_accept(lfd);
  if (al_is_null(cfd)) {
    return xa_uxd_shutdown(lfd, sock_path);
  } else {
    const auto line = unix_read_line_bounded(cfd, int64_t{65535}, int64_t{2000});
    if (al_is_null(line) || al_equal(al_len(line), int64_t{0})) {
      (void)(unix_close(cfd));
      return xa_uxd_loop_air(lfd, sock_path, fingerprint);
    } else if (al_truthy(xa_uxd_dispatch_air(cfd, line, fingerprint))) {
      return xa_uxd_loop_air(lfd, sock_path, fingerprint);
    } else {
      return xa_uxd_shutdown(lfd, sock_path);
    }
  }
}

/// Fingerprint this daemon's own executable (`stat` of `/proc/$PPID/exe` from a child shell) as `dev:ino:size:mtime`.
// effects: !exec
[[nodiscard]] AlVal xa_uxd_self_fingerprint() {
  const auto identity = al_sys_exec(al_list("/bin/sh", "-c", "exec /usr/bin/stat -Lc '%d:%i:%s:%Y' -- \"/proc/$PPID/exe\""), "");
  if (!(al_equal(al_head(identity), int64_t{0}))) {
    throw std::runtime_error(al_str("could not fingerprint running compiler"));
  } else {
    const auto fp = al_head(al_tail(identity));
    return al_sub(fp, int64_t{0}, (al_len(fp) - int64_t{1}));
  }
}

/// Warm compiler daemon (`alien --daemon-start`): listens on `sock-path` and serves AIR x86-64 compiles, evals and
/// control requests.
// effects: (!exec !net !try !fs !jit)
[[nodiscard]] AlVal xa_unix_daemon_serve_air(auto sock_path) {
  const auto fingerprint = xa_uxd_self_fingerprint();
  const auto lfd = unix_listen(sock_path);
  if (al_is_null(lfd)) {
    throw std::runtime_error(al_str(al_cat("unix-listen failed: ", sock_path)));
  } else {
    return xa_uxd_loop_air(lfd, sock_path, fingerprint);
  }
}

/// Format a non-negative integer as a Lean 4 `Nat` literal (defaulting invalid values to `999` to fail closed).
[[nodiscard]] AlVal xa_lean_nat(auto n) {
  if (al_is_int(n) && (n >= int64_t{0})) {
    return al_str(n);
  } else {
    return "999";
  }
}

/// Format a signed integer as a Lean 4 `Int` literal (parenthesizing negatives; invalid values emit out-of-range sentinel).
[[nodiscard]] AlVal xa_lean_int(auto n) {
  if (al_is_null(al_is_int(n))) {
    return "18446744073709551616";
  } else if (n < int64_t{0}) {
    return xa_cat3("(", al_str(n), ")");
  } else {
    return al_str(n);
  }
}

/// Emit a `.invalidOp` Lean 4 `RawEncCheck` record so unrecognized/unresolved IR opcodes fail verification closed.
[[nodiscard]] AlVal xa_lean_push_invalid(auto op, auto acc) {
  return al_cons(al_cat(".invalidOp ", xa_lean_nat(op)), acc);
}

/// Emit a `.branchRel` Lean 4 `RawEncCheck` with the resolved 32-bit PC-relative displacement.
[[nodiscard]] AlVal xa_lean_push_br(auto op, auto lbl, auto nextva, auto tbl, auto acc) {
  const auto dst = xa_sb_get_val(lbl, tbl);
  if (al_is_null(dst)) {
    return xa_lean_push_invalid(op, acc);
  } else {
    const auto rel = (dst - nextva);
    return al_cons(xa_cat4(".branchRel ", xa_lean_nat(op), " ", xa_lean_int(rel)), acc);
  }
}

/// Emit a `.branchRel8` Lean 4 `RawEncCheck` with the resolved 8-bit short-branch displacement.
[[nodiscard]] AlVal xa_lean_push_br8(auto op, auto lbl, auto nextva, auto tbl, auto acc) {
  const auto dst = xa_sb_get_val(lbl, tbl);
  if (al_is_null(dst)) {
    return xa_lean_push_invalid(op, acc);
  } else {
    const auto rel = (dst - nextva);
    return al_cons(xa_cat4(".branchRel8 ", xa_lean_nat(op), " ", xa_lean_int(rel)), acc);
  }
}

/// Emit a `.regReg` Lean 4 `RawEncCheck` recording opcode and register operand indices.
[[nodiscard]] AlVal xa_lean_push_regreg(auto op, auto dst, auto src, auto acc) {
  return al_cons(xa_cat5(
    ".regReg ",
    xa_lean_nat(op),
    " ",
    xa_lean_nat(dst),
    al_cat(" ", xa_lean_nat(src))
  ), acc);
}

/// Emit a `.regMem` Lean 4 `RawEncCheck` recording opcode, register, base register, and displacement.
[[nodiscard]] AlVal xa_lean_push_regmem(auto op, auto reg, auto base, auto disp, auto acc) {
  const auto p1 = xa_cat5(".regMem ", xa_lean_nat(op), " ", xa_lean_nat(reg), " ");
  return al_cons(xa_cat4(p1, xa_lean_nat(base), " ", xa_lean_int(disp)), acc);
}

/// Emit a `.memImm32` Lean 4 `RawEncCheck` for a `mov qword [base+disp], imm32` store (opcode 142 `mov-mi64`, e.g. the
/// `-O2` GC slot-count stores and nil fills of `xa-gcd-rewrite`), recording base register, displacement, and immediate.
[[nodiscard]] AlVal xa_lean_push_memimm(auto op, auto base, auto disp, auto imm, auto acc) {
  const auto p1 = xa_cat5(".memImm32 ", xa_lean_nat(op), " ", xa_lean_nat(base), " ");
  return al_cons(xa_cat4(p1, xa_lean_int(disp), " ", xa_lean_int(imm)), acc);
}

/// Emit a `.sibOp` Lean 4 `RawEncCheck` recording opcode, register, base, index, scale, and displacement.
[[nodiscard]] AlVal xa_lean_push_sib(auto op, auto reg, auto base, auto idx, auto scale, auto disp, auto acc) {
  const auto p1 = xa_cat5(".sibOp ", xa_lean_nat(op), " ", xa_lean_nat(reg), " ");
  const auto p2 = xa_cat5(xa_lean_nat(base), " ", xa_lean_nat(idx), " ", xa_lean_nat(scale));
  return al_cons(xa_cat4(p1, p2, " ", xa_lean_int(disp)), acc);
}

/// Emit a `.vexOp` Lean 4 `RawEncCheck` recording a 3-register AVX/VEX opcode and operand register indices.
[[nodiscard]] AlVal xa_lean_push_vex(auto op, auto dst, auto src1, auto src2, auto acc) {
  const auto p1 = xa_cat5(".vexOp ", xa_lean_nat(op), " ", xa_lean_nat(dst), " ");
  return al_cons(xa_cat4(p1, xa_lean_nat(src1), " ", xa_lean_nat(src2)), acc);
}

/// Emit a `.vexImm` Lean 4 `RawEncCheck` recording a VEX opcode with an 8-bit immediate.
[[nodiscard]] AlVal xa_lean_push_veximm(auto op, auto dst, auto src, auto imm8, auto acc) {
  const auto p1 = xa_cat5(".vexImm ", xa_lean_nat(op), " ", xa_lean_nat(dst), " ");
  return al_cons(xa_cat4(p1, xa_lean_nat(src), " ", xa_lean_nat(imm8)), acc);
}

/// Emit a `.aluImm32` Lean 4 `RawEncCheck` recording an ALU/TLS immediate instruction.
[[nodiscard]] AlVal xa_lean_push_aluimm(auto op, auto dst, auto imm, auto acc) {
  const auto p1 = xa_cat5(".aluImm32 ", xa_lean_nat(op), " ", xa_lean_nat(dst), " ");
  return al_cons(al_cat(p1, xa_lean_int(imm)), acc);
}

/// Emit a `.shiftImm` Lean 4 `RawEncCheck` recording a shift-by-immediate instruction.
[[nodiscard]] AlVal xa_lean_push_shiftimm(auto op, auto dst, auto imm, auto acc) {
  const auto p1 = xa_cat5(".shiftImm ", xa_lean_nat(op), " ", xa_lean_nat(dst), " ");
  return al_cons(al_cat(p1, xa_lean_int(imm)), acc);
}

/// Emit a `.movImm64` Lean 4 `RawEncCheck` recording a 64-bit immediate move.
[[nodiscard]] AlVal xa_lean_push_movimm(auto dst, auto imm, auto acc) {
  return al_cons(xa_cat4(".movImm64 ", xa_lean_nat(dst), " ", xa_lean_int(imm)), acc);
}

/// Translate one x86-64 IR instruction at virtual address `va` into Lean 4 `RawEncCheck` encoding-bounds obligations
/// (`setcc r8` / `movzx r32, r8` / `bswap r32` as one-register `.regReg`; `lea` with base+index*2^scale+disp32 as `.sibOp`;
/// `vmovapd ymm, ymm` as a two-register `.vexOp`; `mov qword gs:[disp32], imm32` as a base-0 `.memImm32`).
[[nodiscard]] AlVal xa_lean_inst_checks(auto ins, auto va, auto tbl, auto acc) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      case int64_t{21}:
      case int64_t{46}:
      case int64_t{48}:
      case int64_t{49}:
      case int64_t{50}:
      case int64_t{51}:
      case int64_t{52}:
      case int64_t{53}:
      case int64_t{54}:
      case int64_t{55}:
      case int64_t{68}:
      case int64_t{75}:
      case int64_t{103}:
      case int64_t{104}:
      case int64_t{105}:
      case int64_t{243}:
      case int64_t{244}:
      {
        return acc;
      }
      case int64_t{191}:
      {
        if (al_is_null(al_tail(ins)) ||
          (al_is_null(al_tail(al_tail(ins))) &&
            al_is_int(al_nth(int64_t{1}, ins)) &&
            (!(al_is_f64(al_nth(int64_t{1}, ins)))) &&
            (al_nth(int64_t{1}, ins) >= int64_t{0}) &&
            (al_nth(int64_t{1}, ins) <= int64_t{31}))) {
          return acc;
        } else {
          return xa_lean_push_invalid(int64_t{191}, acc);
        }
      }
      case int64_t{47}:
      {
        if (!(al_truthy(xa_sb_has_p(al_nth(int64_t{1}, ins), tbl)))) {
          return xa_lean_push_invalid(int64_t{47}, acc);
        } else {
          return acc;
        }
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
      case int64_t{78}:
      case int64_t{189}:
      case int64_t{139}:
      case int64_t{79}:
      case int64_t{80}:
      case int64_t{82}:
      case int64_t{83}:
      case int64_t{84}:
      case int64_t{85}:
      case int64_t{86}:
      case int64_t{87}:
      case int64_t{88}:
      case int64_t{89}:
      case int64_t{90}:
      case int64_t{91}:
      case int64_t{92}:
      case int64_t{93}:
      case int64_t{94}:
      case int64_t{99}:
      case int64_t{100}:
      case int64_t{101}:
      case int64_t{102}:
      case int64_t{116}:
      case int64_t{117}:
      case int64_t{118}:
      case int64_t{119}:
      case int64_t{132}:
      case int64_t{133}:
      case int64_t{152}:
      case int64_t{153}:
      case int64_t{154}:
      case int64_t{156}:
      case int64_t{158}:
      case int64_t{159}:
      case int64_t{160}:
      case int64_t{163}:
      case int64_t{168}:
      case int64_t{184}:
      case int64_t{185}:
      {
        return xa_lean_push_regreg(op, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{2}:
      case int64_t{14}:
      case int64_t{38}:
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
      case int64_t{135}:
      case int64_t{143}:
      {
        return xa_lean_push_regmem(
          op,
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{3}:
      case int64_t{39}:
      case int64_t{72}:
      case int64_t{73}:
      case int64_t{74}:
      case int64_t{96}:
      case int64_t{98}:
      case int64_t{107}:
      case int64_t{115}:
      case int64_t{122}:
      case int64_t{128}:
      case int64_t{136}:
      case int64_t{144}:
      case int64_t{151}:
      {
        return xa_lean_push_regmem(
          op,
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{4}:
      {
        return xa_lean_push_movimm(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{142}:
      {
        return xa_lean_push_memimm(
          int64_t{142},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{5}:
      {
        return xa_lean_push_br(int64_t{5}, al_nth(int64_t{2}, ins), (va + int64_t{6}), tbl, acc);
      }
      case int64_t{6}:
      {
        return xa_lean_push_br8(int64_t{6}, al_nth(int64_t{2}, ins), (va + int64_t{2}), tbl, acc);
      }
      case int64_t{7}:
      {
        return xa_lean_push_br(int64_t{7}, al_nth(int64_t{1}, ins), (va + int64_t{5}), tbl, acc);
      }
      case int64_t{8}:
      {
        return xa_lean_push_br8(int64_t{8}, al_nth(int64_t{1}, ins), (va + int64_t{2}), tbl, acc);
      }
      case int64_t{9}:
      {
        return xa_lean_push_br(int64_t{9}, al_nth(int64_t{1}, ins), (va + int64_t{5}), tbl, acc);
      }
      case int64_t{10}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{13}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{70}:
      {
        return xa_lean_push_aluimm(op, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{15}:
      case int64_t{16}:
      {
        const auto a1 = xa_lean_push_regreg(op, al_nth(int64_t{1}, ins), al_nth(int64_t{1}, ins), acc);
        return xa_lean_push_br(op, al_nth(int64_t{2}, ins), (va + int64_t{7}), tbl, a1);
      }
      case int64_t{17}:
      {
        const auto a1 = xa_lean_push_regreg(int64_t{17}, al_nth(int64_t{2}, ins), al_nth(int64_t{2}, ins), acc);
        return xa_lean_push_br(int64_t{17}, al_nth(int64_t{1}, ins), (va + int64_t{7}), tbl, a1);
      }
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
      case int64_t{138}:
      case int64_t{207}:
      {
        return xa_lean_push_regreg(op, al_nth(int64_t{1}, ins), al_nth(int64_t{1}, ins), acc);
      }
      case int64_t{20}:
      {
        return xa_lean_push_aluimm(int64_t{20}, int64_t{0}, al_nth(int64_t{1}, ins), acc);
      }
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{137}:
      case int64_t{183}:
      {
        return xa_lean_push_shiftimm(op, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{40}:
      {
        return xa_lean_push_sib(
          int64_t{40},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          int64_t{0},
          xa_idx_disp(ins),
          acc
        );
      }
      case int64_t{41}:
      {
        return xa_lean_push_sib(
          int64_t{41},
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          int64_t{0},
          xa_idx_disp(ins),
          acc
        );
      }
      case int64_t{42}:
      {
        return xa_lean_push_sib(
          int64_t{42},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          int64_t{2},
          xa_idx_disp(ins),
          acc
        );
      }
      case int64_t{120}:
      {
        return xa_lean_push_sib(
          int64_t{120},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          int64_t{2},
          xa_idx_disp(ins),
          acc
        );
      }
      case int64_t{43}:
      {
        return xa_lean_push_sib(
          int64_t{43},
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          int64_t{2},
          xa_idx_disp(ins),
          acc
        );
      }
      case int64_t{44}:
      {
        return xa_lean_push_sib(
          int64_t{44},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          int64_t{3},
          xa_idx_disp(ins),
          acc
        );
      }
      case int64_t{45}:
      {
        return xa_lean_push_sib(
          int64_t{45},
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          int64_t{3},
          xa_idx_disp(ins),
          acc
        );
      }
      case int64_t{187}:
      {
        return xa_lean_push_sib(
          int64_t{187},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          int64_t{0},
          xa_idx_disp(ins),
          acc
        );
      }
      case int64_t{188}:
      {
        return xa_lean_push_sib(
          int64_t{188},
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          int64_t{0},
          xa_idx_disp(ins),
          acc
        );
      }
      case int64_t{196}:
      case int64_t{197}:
      {
        return xa_lean_push_sib(
          op,
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{5}, ins),
          al_nth(int64_t{4}, ins),
          acc
        );
      }
      case int64_t{210}:
      case int64_t{211}:
      {
        if (!(al_is_int(al_nth(int64_t{6}, ins)) &&
          (!(al_is_f64(al_nth(int64_t{6}, ins)))) &&
          (al_nth(int64_t{6}, ins) >= int64_t{0}) &&
          (al_nth(int64_t{6}, ins) <= int64_t{3}))) {
          return xa_lean_push_invalid(op, acc);
        } else if (op == int64_t{210}) {
          return xa_lean_push_sib(
            int64_t{210},
            al_nth(int64_t{1}, ins),
            al_nth(int64_t{2}, ins),
            al_nth(int64_t{3}, ins),
            al_nth(int64_t{5}, ins),
            al_nth(int64_t{4}, ins),
            acc
          );
        } else {
          return xa_lean_push_sib(
            int64_t{211},
            al_nth(int64_t{3}, ins),
            al_nth(int64_t{1}, ins),
            al_nth(int64_t{2}, ins),
            al_nth(int64_t{5}, ins),
            al_nth(int64_t{4}, ins),
            acc
          );
        }
      }
      case int64_t{190}:
      {
        if (al_truthy(xa_be_x64_rmw_alu_p(al_nth(int64_t{5}, ins)))) {
          return xa_lean_push_sib(
            int64_t{190},
            al_nth(int64_t{3}, ins),
            al_nth(int64_t{1}, ins),
            al_nth(int64_t{2}, ins),
            int64_t{0},
            al_nth(int64_t{4}, ins),
            acc
          );
        } else {
          return xa_lean_push_invalid(int64_t{190}, acc);
        }
      }
      case int64_t{71}:
      {
        return xa_lean_push_aluimm(int64_t{71}, al_nth(int64_t{2}, ins), al_nth(int64_t{1}, ins), acc);
      }
      case int64_t{76}:
      case int64_t{145}:
      {
        return xa_lean_push_regreg(op, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins), acc);
      }
      case int64_t{148}:
      {
        return xa_lean_push_sib(
          int64_t{148},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          al_nth(int64_t{4}, ins),
          al_nth(int64_t{5}, ins),
          acc
        );
      }
      case int64_t{77}:
      {
        const auto a1 = xa_lean_push_regreg(int64_t{77}, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), acc);
        return xa_lean_push_aluimm(int64_t{77}, al_nth(int64_t{1}, ins), al_nth(int64_t{3}, ins), a1);
      }
      case int64_t{108}:
      case int64_t{109}:
      case int64_t{110}:
      case int64_t{113}:
      case int64_t{123}:
      case int64_t{124}:
      case int64_t{125}:
      case int64_t{129}:
      case int64_t{130}:
      case int64_t{131}:
      case int64_t{161}:
      case int64_t{162}:
      case int64_t{212}:
      case int64_t{213}:
      {
        return xa_lean_push_vex(
          op,
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{112}:
      case int64_t{155}:
      case int64_t{157}:
      case int64_t{262}:
      {
        return xa_lean_push_veximm(
          op,
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          acc
        );
      }
      case int64_t{164}:
      case int64_t{214}:
      {
        return xa_lean_push_vex(
          op,
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      case int64_t{140}:
      {
        return xa_lean_push_regreg(int64_t{140}, al_nth(int64_t{2}, ins), al_nth(int64_t{2}, ins), acc);
      }
      case int64_t{141}:
      {
        return xa_lean_push_regreg(int64_t{141}, al_nth(int64_t{1}, ins), al_nth(int64_t{1}, ins), acc);
      }
      case int64_t{150}:
      {
        return xa_lean_push_memimm(
          int64_t{150},
          int64_t{0},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          acc
        );
      }
      default: break;
    }
  }
  return xa_lean_push_invalid(op, acc);
}

/// Walk relaxed IR instructions tracking byte offsets to accumulate Lean 4 `RawEncCheck` items.
[[nodiscard]] AlVal xa_lean_collect_ir_raw(auto insts, auto pos, auto vbase, auto tbl, auto acc) {
  if (al_is_null(insts)) {
    return acc;
  } else {
    const auto ins = al_head(insts);
    const auto sz = xa_inst_size(ins, pos);
    const auto va = al_fx_add(vbase, pos);
    const auto nacc = xa_lean_inst_checks(ins, va, tbl, acc);
    return xa_lean_collect_ir_raw(al_tail(insts), al_fx_add(pos, sz), vbase, tbl, nacc);
  }
}

/// Collect Lean 4 `RawEncCheck` items for VEX/SIMD, SHA-NI, SIB, and extended runtime instructions emitted by the shared runtime.
[[nodiscard]] AlVal xa_lean_collect_rt_vex_loop(auto insts, auto pos, auto vbase, auto tbl, auto acc) {
  if (al_is_null(insts)) {
    return acc;
  } else {
    const auto ins = al_head(insts);
    const auto sz = xa_inst_size(ins, pos);
    const auto op = al_head(ins);
    if (((op >= int64_t{106}) && (op <= int64_t{135})) ||
      (op == int64_t{142}) ||
      ((op >= int64_t{151}) && (op <= int64_t{163})) ||
      ((op >= int64_t{40}) && (op <= int64_t{45})) ||
      (op == int64_t{187}) ||
      (op == int64_t{188}) ||
      (op == int64_t{190}) ||
      (op == int64_t{196}) ||
      (op == int64_t{197}) ||
      (op == int64_t{210}) ||
      (op == int64_t{211})) {
      const auto va = al_fx_add(vbase, pos);
      const auto nacc = xa_lean_inst_checks(ins, va, tbl, acc);
      return xa_lean_collect_rt_vex_loop(al_tail(insts), al_fx_add(pos, sz), vbase, tbl, nacc);
    } else {
      return xa_lean_collect_rt_vex_loop(al_tail(insts), al_fx_add(pos, sz), vbase, tbl, acc);
    }
  }
}

/// Format a non-empty list of Lean 4 check terms as an indented `[ ... ]` list literal.
[[nodiscard]] AlVal xa_lean_fmt_items_loop(auto items, auto first, auto acc) {
  if (al_is_null(items)) {
    return xa_join_rev(al_cons("  ]\n", acc));
  } else {
    const auto pfx = (al_truthy(first) ? "  [ " : "  , ");
    return xa_lean_fmt_items_loop(
      al_tail(items),
      nullptr,
      al_cons(xa_cat3(pfx, al_head(items), "\n"), acc)
    );
  }
}

/// Format a list of Lean 4 `RawEncCheck` terms (or `[]` when empty).
[[nodiscard]] AlVal xa_lean_fmt_checks(auto items) {
  if (al_is_null(items)) {
    return "  []\n";
  } else {
    return xa_lean_fmt_items_loop(items, true, nullptr);
  }
}

/// Wrap collected `RawEncCheck` items into a complete Lean 4 file proving `verifyRawIRStream` and `allRawEncBoundsOK`.
[[nodiscard]] AlVal xa_lean_format_live_ir(auto items) {
  const auto hdr = "import alien_compiler_proofs\nopen AlienCompilerProofs\n\nnamespace AlienLiveIR\n\nset_option maxRecDepth 65536\nset_option maxHeartbeats 4000000\n\ndef liveIRChecks : List RawEncCheck :=\n";
  const auto body = xa_lean_fmt_checks(items);
  const auto ftr = "\ntheorem live_ir_encoding_valid :\n    verifyRawIRStream liveIRChecks = true /\\\n    allRawEncBoundsOK liveIRChecks := by\n  have h : verifyRawIRStream liveIRChecks = true := by decide\n  exact And.intro h (verifyRawIRStream_sound liveIRChecks h)\n\n#print axioms live_ir_encoding_valid\n\nend AlienLiveIR\n";
  return xa_cat3(hdr, body, ftr);
}

/// Escape backslashes, quotes, and control characters when serializing IR string operands to S-expressions.
[[nodiscard]] AlVal xa_ir_sexp_esc_loop(auto s, auto i, auto start, auto n, auto acc) {
  if (i >= n) {
    if (al_is_null(acc)) {
      return xa_cat3("\"", s, "\"");
    } else {
      const auto tail = al_if((start < n), [&]() { return al_cons(al_sub(s, start, n), acc); }, [&]() { return acc; });
      return xa_join_rev(al_cons("\"", tail));
    }
  } else {
    const auto c = al_at(s, i);
    const auto esc = [&]() -> AlVal {
      const auto xar_case_k = c;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{92}:
          {
            return "\\\\";
          }
          case int64_t{34}:
          {
            return "\\\"";
          }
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
          default: break;
        }
      }
      return nullptr;
    }();
    if (al_is_null(esc)) {
      return xa_ir_sexp_esc_loop(s, al_fx_add(i, int64_t{1}), start, n, acc);
    } else {
      const auto a1 = al_if(al_is_null(acc), [&]() { return al_cons("\"", acc); }, [&]() { return acc; });
      const auto a2 = al_if((start < i), [&]() { return al_cons(al_sub(s, start, i), a1); }, [&]() { return a1; });
      return xa_ir_sexp_esc_loop(
        s,
        al_fx_add(i, int64_t{1}),
        al_fx_add(i, int64_t{1}),
        n,
        al_cons(esc, a2)
      );
    }
  }
}

/// Serialize a string as a double-quoted escaped S-expression literal.
[[nodiscard]] AlVal xa_ir_sexp_esc(auto s) {
  return xa_ir_sexp_esc_loop(s, int64_t{0}, int64_t{0}, al_len(s), nullptr);
}

/// Format a single IR instruction argument (number, string, bool, or symbol) as S-expression text.
[[nodiscard]] AlVal xa_ir_sexp_arg(auto v) {
  if (al_is_int(v)) {
    return al_str(v);
  } else if (al_is_str(v)) {
    return xa_ir_sexp_esc(v);
  } else if (al_is_null(v)) {
    return "nil";
  } else if (al_eq(v, true)) {
    return "t";
  } else if (al_is_sym(v)) {
    return al_str(v);
  } else {
    return xa_ir_sexp_esc(al_str(v));
  }
}

/// Format remaining operands of an instruction with 4+ arguments into an S-expression line.
[[nodiscard]] AlVal xa_ir_sexp_args_loop(auto args, auto acc) {
  if (al_is_null(args)) {
    return xa_join_rev(al_cons(")\n", acc));
  } else {
    return xa_ir_sexp_args_loop(
      al_tail(args),
      al_cons(xa_ir_sexp_arg(al_head(args)), al_cons(" ", acc))
    );
  }
}

/// Format one IR instruction tuple as a single-line S-expression (summarizing opcode 48 ASCII blobs by byte length).
[[nodiscard]] AlVal xa_ir_sexp_inst(auto ins) {
  const auto op = al_head(ins);
  if (op == int64_t{48}) {
    const auto arg = al_nth(int64_t{1}, ins);
    const auto n = [&]() -> AlVal {
      if (al_is_str(arg)) {
        return al_len(arg);
      } else if (al_is_int(arg)) {
        return arg;
      } else {
        return int64_t{0};
      }
    }();
    return xa_cat3("(48 ", al_str(n), ")\n");
  } else {
    const auto args = al_tail(ins);
    if (al_is_null(args)) {
      return xa_cat3("(", al_str(op), ")\n");
    } else {
      const auto a0 = xa_ir_sexp_arg(al_head(args));
      const auto r1 = al_tail(args);
      if (al_is_null(r1)) {
        return xa_cat5("(", al_str(op), " ", a0, ")\n");
      } else {
        const auto a1 = xa_ir_sexp_arg(al_head(r1));
        const auto r2 = al_tail(r1);
        if (al_is_null(r2)) {
          return xa_cat4(xa_cat4("(", al_str(op), " ", a0), " ", a1, ")\n");
        } else {
          const auto a2 = xa_ir_sexp_arg(al_head(r2));
          const auto r3 = al_tail(r2);
          if (al_is_null(r3)) {
            return xa_cat4(xa_cat4("(", al_str(op), " ", a0), xa_cat3(" ", a1, " "), a2, ")\n");
          } else {
            return xa_ir_sexp_args_loop(args, al_cons(al_str(op), al_cons("(", nullptr)));
          }
        }
      }
    }
  }
}

/// Serialize a list of IR instructions into an S-expression list body.
[[nodiscard]] AlVal xa_ir_sexp_list_loop(auto insts, auto acc) {
  if (al_is_null(insts)) {
    return xa_join_rev(al_cons(")", acc));
  } else {
    return xa_ir_sexp_list_loop(al_tail(insts), al_cons(xa_ir_sexp_inst(al_head(insts)), acc));
  }
}

/// Serialize an IR instruction sequence as a parenthesized S-expression list.
[[nodiscard]] AlVal xa_ir_sexp_list(auto insts) {
  if (al_is_null(insts)) {
    return "()";
  } else {
    return xa_ir_sexp_list_loop(insts, al_cons("(\n", nullptr));
  }
}

/// Assemble a raw code-IR instruction list directly into a minimal packed ELF64 binary (used by encoder/oracle tests).
[[nodiscard]] AlVal xa_assemble_raw_ir_elf(auto codeinsts) {
  return xa_emit_elf_packed(codeinsts, nullptr, int64_t{0});
}

/// Emit GNU assembler (`.s`) text for a raw code-IR instruction list to `out-path`.
// effects: !fs-rw
[[nodiscard]] AlVal xa_emit_raw_ir_gas_to(auto codeinsts, auto out_path) {
  const auto txt = xa_emit_gas(codeinsts, nullptr, int64_t{0});
  (void)(al_write_file(out_path, txt));
  return "OK";
}

/// Return the byte length represented by one encoded assembler chunk (string, negative zero-fill, or packed word).
[[nodiscard]] AlVal xa_enc_chunk_len(auto ch) {
  if (al_is_str(ch)) {
    return al_len(ch);
  } else if (ch < int64_t{0}) {
    return (int64_t{0} - ch);
  } else {
    return al_shr(ch, int64_t{56});
  }
}

/// Sum the encoded byte lengths of all chunks produced for a single IR instruction.
[[nodiscard]] AlVal xa_enc_chunks_len(auto chs, auto acc) {
  if (al_is_null(chs)) {
    return acc;
  } else {
    return xa_enc_chunks_len(al_tail(chs), (acc + xa_enc_chunk_len(al_head(chs))));
  }
}

/// Verify every instruction's `xa-inst-size` prediction matches its actual `xa-enc-inst-raw` byte length and final `codeend`.
[[nodiscard]] AlVal xa_check_enc_sizes_loop(auto insts, auto pos, auto codeend, auto tbl, auto idx) {
  if (al_is_null(insts)) {
    if (!(al_equal(pos, codeend))) {
      throw std::runtime_error(al_str(xa_cat4("enc-size total mismatch: pos=", al_str(pos), " codeend=", al_str(codeend))));
    } else {
      return al_cat("OK:", al_str(idx));
    }
  } else {
    const auto ins = al_head(insts);
    const auto sz = xa_inst_size(ins, pos);
    const auto va = (int64_t{4194304} + pos);
    const auto chs = xa_enc_inst_raw(ins, va, tbl, nullptr);
    const auto actual = xa_enc_chunks_len(chs, int64_t{0});
    if (!(al_equal(actual, sz))) {
      throw std::runtime_error(al_str(xa_cat5(
  xa_cat4("enc-size mismatch at idx=", al_str(idx), " op=", al_str(al_head(ins))),
  " expected=",
  al_str(sz),
  " actual=",
  al_str(actual)
)));
    } else {
      return xa_check_enc_sizes_loop(al_tail(insts), (pos + sz), codeend, tbl, (idx + int64_t{1}));
    }
  }
}

/// Self-check that relaxation size predictions match exact emitted machine-code sizes for an IR sequence.
[[nodiscard]] AlVal xa_check_enc_sizes(auto codeinsts) {
  const auto ninsts = xa_norm_insts(codeinsts);
  const auto codeoff = xa_elf_code_off();
  const auto rel = xa_relax_code_chunk(ninsts, codeoff, int64_t{4194304}, nullptr);
  const auto codeend = al_head(rel);
  const auto tbl1 = al_nth(int64_t{1}, rel);
  const auto rcode = al_nth(int64_t{2}, rel);
  return xa_check_enc_sizes_loop(rcode, codeoff, codeend, tbl1, int64_t{0});
}

/// Hex texts of the x86-64 encodings of code-IR instructions `insts` laid out from address 0 (label alist `lbls`), one
/// per instruction: the encoder side of the linker length-decoder tiling self-test (tests/compiler/w13c_abi_entry_test).
[[nodiscard]] AlVal xa_ir_enc_tile_hex(auto insts, auto lbls) {
  return xa_ir_enc_tile_loop(insts, int64_t{0}, lbls, nullptr);
}

/// Encoding loop of xa-ir-enc-tile-hex at address `pos`.
[[nodiscard]] AlVal xa_ir_enc_tile_loop(auto insts, auto pos, auto lbls, auto acc) {
  if (al_is_null(insts)) {
    return al_reverse(acc);
  } else {
    const auto chs = al_reverse(xa_enc_inst_raw(al_head(insts), pos, lbls, nullptr));
    return xa_ir_enc_tile_loop(
      al_tail(insts),
      al_fx_add(pos, xa_enc_chunks_len(chs, int64_t{0})),
      lbls,
      al_cons(xa_chunks_to_hex_safe(chs), acc)
    );
  }
}

/// SHA-256 round constants.
[[nodiscard]] AlVal xa_xif_sha_k() {
  return std::vector<AlVal>{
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
    int64_t{3329325298LL},
  };
}

/// 32-bit right rotation of `x` by `n`.
[[nodiscard]] AlVal xa_xif_rotr(auto x, auto n) {
  return (al_shr(x, n) | al_shl((x & al_fx_sub(al_shl(int64_t{1}, n), int64_t{1})), al_fx_sub(int64_t{32}, n)));
}

/// Message bytes of string `s` (positions `i..`) consed in reverse onto `acc`.
[[nodiscard]] AlVal xa_xif_sha_bytes(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_xif_sha_bytes(s, al_fx_add(i, int64_t{1}), n, al_cons(al_at(s, i), acc));
  }
}

/// `k` zero bytes consed onto `acc`.
[[nodiscard]] AlVal xa_xif_sha_zeros(auto k, auto acc) {
  if (k <= int64_t{0}) {
    return acc;
  } else {
    return xa_xif_sha_zeros(al_fx_sub(k, int64_t{1}), al_cons(int64_t{0}, acc));
  }
}

/// Big-endian bytes of the 64-bit bit length `bits`, the last `k` of them consed onto `acc` (low byte first).
[[nodiscard]] AlVal xa_xif_sha_len(auto bits, auto k, auto acc) {
  if (k <= int64_t{0}) {
    return acc;
  } else {
    return xa_xif_sha_len(
      al_shr(bits, int64_t{8}),
      al_fx_sub(k, int64_t{1}),
      al_cons((bits & int64_t{255}), acc)
    );
  }
}

/// Padded message of `s` as a byte vector (a multiple of 64 bytes).
[[nodiscard]] AlVal xa_xif_sha_pad(auto s) {
  const auto n = al_len(s);
  const auto r0 = al_cons(int64_t{128}, xa_xif_sha_bytes(s, int64_t{0}, n, nullptr));
  const auto z = (al_fx_sub(int64_t{56}, al_mod(al_fx_add(n, int64_t{1}), int64_t{64})) & int64_t{63});
  const auto r1 = xa_xif_sha_zeros(z, r0);
  return xa_air_list_to_vec(xa_rev_prepend(r1, xa_xif_sha_len(al_fx_mul(n, int64_t{8}), int64_t{8}, nullptr)));
}

/// Message schedule word `t` of the block at byte offset `off`, from the reversed list `ws` of words `0..t-1`.
[[nodiscard]] AlVal xa_xif_sha_w(auto m, auto off, auto t, auto ws) {
  if (t < int64_t{16}) {
    return (al_shl(al_vec_ref(m, al_fx_add(off, al_fx_mul(int64_t{4}, t))), int64_t{24}) | (al_shl(al_vec_ref(m, al_fx_add(off, al_fx_add(al_fx_mul(int64_t{4}, t), int64_t{1}))), int64_t{16}) | (al_shl(al_vec_ref(m, al_fx_add(off, al_fx_add(al_fx_mul(int64_t{4}, t), int64_t{2}))), int64_t{8}) | al_vec_ref(m, al_fx_add(off, al_fx_add(al_fx_mul(int64_t{4}, t), int64_t{3}))))));
  } else {
    const auto w2 = al_nth(int64_t{1}, ws);
    const auto w7 = al_nth(int64_t{6}, ws);
    const auto w15 = al_nth(int64_t{14}, ws);
    const auto w16 = al_nth(int64_t{15}, ws);
    const auto s0 = (xa_xif_rotr(w15, int64_t{7}) ^ (xa_xif_rotr(w15, int64_t{18}) ^ al_shr(w15, int64_t{3})));
    const auto s1 = (xa_xif_rotr(w2, int64_t{17}) ^ (xa_xif_rotr(w2, int64_t{19}) ^ al_shr(w2, int64_t{10})));
    return (al_fx_add(al_fx_add(w16, s0), al_fx_add(w7, s1)) & int64_t{4294967295LL});
  }
}

/// The 64 schedule words of the block at `off`, in reverse order.
[[nodiscard]] AlVal xa_xif_sha_sched(auto m, auto off, auto t, auto ws) {
  if (t >= int64_t{64}) {
    return ws;
  } else {
    return xa_xif_sha_sched(
      m,
      off,
      al_fx_add(t, int64_t{1}),
      al_cons(xa_xif_sha_w(m, off, t, ws), ws)
    );
  }
}

/// Compression rounds `t..63` over the working state `st` (`(a b c d e f g h)`) with schedule vector `w`.
[[nodiscard]] AlVal xa_xif_sha_rounds(auto st, auto w, auto t, auto k) {
  if (t >= int64_t{64}) {
    return st;
  } else {
    const auto a = al_nth(int64_t{0}, st);
    const auto b = al_nth(int64_t{1}, st);
    const auto c = al_nth(int64_t{2}, st);
    const auto d = al_nth(int64_t{3}, st);
    const auto e = al_nth(int64_t{4}, st);
    const auto f = al_nth(int64_t{5}, st);
    const auto g = al_nth(int64_t{6}, st);
    const auto h = al_nth(int64_t{7}, st);
    const auto s1 = (xa_xif_rotr(e, int64_t{6}) ^ (xa_xif_rotr(e, int64_t{11}) ^ xa_xif_rotr(e, int64_t{25})));
    const auto ch = ((e & f) ^ ((e ^ int64_t{4294967295LL}) & g));
    const auto t1 = (al_fx_add(al_fx_add(h, s1), al_fx_add(ch, al_fx_add(al_vec_ref(k, t), al_vec_ref(w, t)))) & int64_t{4294967295LL});
    const auto s0 = (xa_xif_rotr(a, int64_t{2}) ^ (xa_xif_rotr(a, int64_t{13}) ^ xa_xif_rotr(a, int64_t{22})));
    const auto mj = ((a & b) ^ ((a & c) ^ (b & c)));
    const auto t2 = (al_fx_add(s0, mj) & int64_t{4294967295LL});
    return xa_xif_sha_rounds(
      al_list(
        (al_fx_add(t1, t2) & int64_t{4294967295LL}),
        a,
        b,
        c,
        (al_fx_add(d, t1) & int64_t{4294967295LL}),
        e,
        f,
        g
      ),
      w,
      al_fx_add(t, int64_t{1}),
      k
    );
  }
}

/// Pairwise 32-bit sums of state lists `xs` and `ys`.
[[nodiscard]] AlVal xa_xif_sha_add(auto xs, auto ys, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_xif_sha_add(
      al_tail(xs),
      al_tail(ys),
      al_cons((al_fx_add(al_head(xs), al_head(ys)) & int64_t{4294967295LL}), acc)
    );
  }
}

/// Hash state after the blocks of padded message `m` from byte offset `off`.
[[nodiscard]] AlVal xa_xif_sha_blocks(auto m, auto off, auto hs, auto k) {
  if (off >= al_len(m)) {
    return hs;
  } else {
    const auto w = xa_air_list_to_vec(al_reverse(xa_xif_sha_sched(m, off, int64_t{0}, nullptr)));
    return xa_xif_sha_blocks(
      m,
      al_fx_add(off, int64_t{64}),
      xa_xif_sha_add(hs, xa_xif_sha_rounds(hs, w, int64_t{0}, k), nullptr),
      k
    );
  }
}

/// Eight lowercase hex digits of the 32-bit word `x`, consed onto `acc` for xa-join-rev.
[[nodiscard]] AlVal xa_xif_sha_hex8(auto x, auto i, auto acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    return xa_xif_sha_hex8(
      x,
      al_fx_sub(i, int64_t{1}),
      al_cons(al_sub("0123456789abcdef", (al_shr(x, al_fx_mul(int64_t{4}, i)) & int64_t{15}), al_fx_add((al_shr(x, al_fx_mul(int64_t{4}, i)) & int64_t{15}), int64_t{1})), acc)
    );
  }
}

/// Lowercase hex SHA-256 digest of the byte string `s`.
[[nodiscard]] AlVal xa_xif_sha256_hex(auto s) {
  const auto hs = xa_xif_sha_blocks(
    xa_xif_sha_pad(s),
    int64_t{0},
    al_list(
      int64_t{1779033703},
      int64_t{3144134277LL},
      int64_t{1013904242},
      int64_t{2773480762LL},
      int64_t{1359893119},
      int64_t{2600822924LL},
      int64_t{528734635},
      int64_t{1541459225}
    ),
    xa_xif_sha_k()
  );
  return xa_join_rev(xa_xif_sha_hex_loop(hs, nullptr));
}

/// Hex digits of every state word of `hs`, consed in order for xa-join-rev.
[[nodiscard]] AlVal xa_xif_sha_hex_loop(auto hs, auto acc) {
  if (al_is_null(hs)) {
    return acc;
  } else {
    return xa_xif_sha_hex_loop(al_tail(hs), xa_xif_sha_hex8(al_head(hs), int64_t{7}, acc));
  }
}

/// True for one record field `(key ...)` whose key is `k`.
[[nodiscard]] AlVal xa_xif_abi_field_p(auto f, auto k) {
  return (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_equal(al_string_downcase(al_str(al_head(f))), k));
}

/// Field `(k ...)` of `abi-entry` record `m`, else nil.
[[nodiscard]] AlVal xa_xif_abi_field(auto m, auto k) {
  if (!al_is_pair(m)) {
    return nullptr;
  } else if (al_truthy(xa_xif_abi_field_p(al_head(m), k))) {
    return al_head(m);
  } else {
    return xa_xif_abi_field(al_tail(m), k);
  }
}

/// True for an `(abi-entry ...)` record form.
[[nodiscard]] AlVal xa_xif_abi_entry_p(auto m) {
  return (al_is_pair(m) &&
    al_is_sym(al_head(m)) &&
    al_equal(al_string_downcase(al_str(al_head(m))), "abi-entry"));
}

/// Record fields of `m` (after the head and the two names) without the `obj` field.
[[nodiscard]] AlVal xa_xif_abi_no_obj(auto fs, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_xif_abi_field_p(al_head(fs), "obj"))) {
    return xa_xif_abi_no_obj(al_tail(fs), acc);
  } else {
    return xa_xif_abi_no_obj(al_tail(fs), al_cons(al_head(fs), acc));
  }
}

/// `<h16>` of `abi-entry` record `m`: the first 16 hex digits of the SHA-256 of its canonical text without the
/// worker symbol and the `obj` field.
[[nodiscard]] AlVal xa_xif_abi_entry_h16(auto m) {
  return al_sub(xa_xif_sha256_hex(xa_std_format_sexp(al_cons(al_sym("abi-entry"), al_cons(al_nth(int64_t{1}, m), xa_xif_abi_no_obj(al_tail(al_tail(al_tail(m))), nullptr))))), int64_t{0}, int64_t{16});
}

/// Hidden global alias `__air_w_<h16>_<name>` of `abi-entry` record `m`.
[[nodiscard]] AlVal xa_xif_abi_entry_wsym(auto m) {
  return al_cat("__air_w_", al_cat(xa_xif_abi_entry_h16(m), al_cat("_", al_nth(int64_t{1}, m))));
}

/// Record of a finalized worker of `name` in provider module `prov`: its kind, ordered parameter and result reps,
/// dropped guards `(I FACT)`, the importer-visible target triple and semantic options, and the provider object hash.
[[nodiscard]] AlVal xa_xif_abi_entry_mk(auto name, auto prov, auto kind, auto params, auto rets, auto dropped, auto target, auto opts, auto obj) {
  const auto m0 = al_list(
    al_sym("abi-entry"),
    name,
    "",
    al_list(al_sym("abi"), int64_t{1}),
    al_list(al_sym("provider"), prov),
    al_list(al_sym("target"), target),
    al_list(al_sym("opts"), opts),
    al_list(al_sym("obj"), obj),
    al_list(al_sym("worker-kind"), al_sym(kind)),
    al_cons(al_sym("params"), params),
    al_cons(al_sym("rets"), rets),
    al_cons(al_sym("dropped-guards"), dropped)
  );
  return al_cons(al_sym("abi-entry"), al_cons(name, al_cons(xa_xif_abi_entry_wsym(m0), al_tail(al_tail(al_tail(m0))))));
}

/// XIF1 metadata line of record `m`.
[[nodiscard]] AlVal xa_xif_abi_entry_line(auto m) {
  return al_cat("M ", al_cat(xa_xif_esc_line(xa_std_format_sexp(m)), "\n"));
}

/// True when every element of `xs` is a rep symbol (`val`, `i64`, `f64`).
[[nodiscard]] AlVal xa_xif_abi_reps_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_is_sym(al_head(xs)) &&
    al_truthy([&]() -> AlVal {
      const auto r = al_str(al_head(xs));
      return (al_equal(r, "val") || al_equal(r, "i64") || al_equal(r, "f64"));
    }())) {
    return xa_xif_abi_reps_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// True when every element of `xs` is a dropped guard `(I FACT)` with a non-negative index.
[[nodiscard]] AlVal xa_xif_abi_guards_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_is_pair(al_head(xs)) &&
    al_is_int(al_head(al_head(xs))) &&
    (al_head(al_head(xs)) >= int64_t{0}) &&
    al_is_pair(al_tail(al_head(xs)))) {
    return xa_xif_abi_guards_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Count `(ngpr . nfp)` representations in rep list `rs`.
[[nodiscard]] AlVal xa_xif_abi_cnt_reps(auto rs, auto ng, auto nf) {
  if (al_is_null(rs)) {
    return al_cons(ng, nf);
  } else if (al_equal(al_str(al_head(rs)), "f64")) {
    return xa_xif_abi_cnt_reps(al_tail(rs), ng, al_fx_add(nf, int64_t{1}));
  } else {
    return xa_xif_abi_cnt_reps(al_tail(rs), al_fx_add(ng, int64_t{1}), nf);
  }
}

/// True when `(k, tgt, ps, rs)` satisfies target-aware worker-kind representation consistency.
[[nodiscard]] AlVal xa_xif_abi_worker_kind_ok_p(auto k, auto tgt, auto ps, auto rs) {
  const auto nrs = xa_list_len(rs);
  const auto nps = xa_list_len(ps);
  const auto rc = xa_xif_abi_cnt_reps(rs, int64_t{0}, int64_t{0});
  const auto ng = al_head(rc);
  const auto nf = al_tail(rc);
  const auto win64 = ((al_string_find(tgt, "windows", int64_t{0}) >= int64_t{0}) || al_equal(tgt, "win64"));
  const auto x64 = al_or(
    win64,
    [&]() -> AlVal {
      return ((al_string_find(tgt, "x86_64", int64_t{0}) >= int64_t{0}) ||
        (al_string_find(tgt, "x86-64", int64_t{0}) >= int64_t{0}));
    }
  );
  const auto mv_ok = ((nrs >= int64_t{2}) &&
    (nrs <= int64_t{8}) &&
    ((!al_truthy(x64)) || (ng <= int64_t{4})) &&
    ((!al_truthy(win64)) || (nf <= int64_t{6})));
  const auto v2_ok = ((!al_truthy(win64)) &&
    (nps <= int64_t{32}) &&
    (al_tail(xa_xif_abi_cnt_reps(ps, int64_t{0}, int64_t{0})) > int64_t{0}));
  if (al_equal(k, "raw-f64") || al_equal(k, "raw-f64+unchecked")) {
    return ((nrs == int64_t{1}) &&
      ((al_tail(xa_xif_abi_cnt_reps(ps, int64_t{0}, int64_t{0})) > int64_t{0}) ||
        (nf > int64_t{0})));
  } else if (al_equal(k, "unchecked")) {
    return (nrs == int64_t{1});
  } else if (al_equal(k, "raw-f64-v2") || al_equal(k, "raw-f64-v2+unchecked")) {
    return al_and((nrs == int64_t{1}), [&]() -> AlVal { return v2_ok; });
  } else if (al_equal(k, "raw-mv") || al_equal(k, "raw-mv+unchecked")) {
    return mv_ok;
  } else if (al_equal(k, "raw-f64-v2+raw-mv") || al_equal(k, "raw-f64-v2+raw-mv+unchecked")) {
    return al_and(mv_ok, [&]() -> AlVal { return v2_ok; });
  } else {
    return nullptr;
  }
}

/// True for a well-formed, current `abi-entry` record: ABI version 1, string names, a provider module, a 64-digit
/// `obj`, a known worker kind with target-consistent reps, dropped guards, and a worker symbol equal to the recomputed alias.
[[nodiscard]] AlVal xa_xif_abi_entry_valid_p(auto m) {
  const auto ab = xa_xif_abi_field(m, "abi");
  const auto pv = xa_xif_abi_field(m, "provider");
  const auto tg = xa_xif_abi_field(m, "target");
  const auto op = xa_xif_abi_field(m, "opts");
  const auto ob = xa_xif_abi_field(m, "obj");
  const auto wk = xa_xif_abi_field(m, "worker-kind");
  const auto ps = xa_xif_abi_field(m, "params");
  const auto rs = xa_xif_abi_field(m, "rets");
  const auto dg = xa_xif_abi_field(m, "dropped-guards");
  return al_and(
    xa_xif_abi_entry_p(m),
    [&]() -> AlVal {
      return al_and(
        xa_proper_list_p(m),
        [&]() -> AlVal {
          return al_and(
            al_is_str(al_nth(int64_t{1}, m)),
            [&]() -> AlVal {
              return al_and(
                al_is_str(al_nth(int64_t{2}, m)),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(ab),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(al_nth(int64_t{1}, ab), int64_t{1}),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_pair(pv),
                            [&]() -> AlVal {
                              return al_and(
                                al_is_str(al_nth(int64_t{1}, pv)),
                                [&]() -> AlVal {
                                  return al_and(
                                    (al_len(al_nth(int64_t{1}, pv)) > int64_t{0}),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_is_pair(tg),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_is_str(al_nth(int64_t{1}, tg)),
                                            [&]() -> AlVal {
                                              return al_and(
                                                al_is_pair(op),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    al_is_str(al_nth(int64_t{1}, op)),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        al_is_pair(ob),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            al_is_str(al_nth(int64_t{1}, ob)),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                (al_len(al_nth(int64_t{1}, ob)) == int64_t{64}),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    al_is_pair(ps),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        xa_xif_abi_reps_p(al_tail(ps)),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            al_is_pair(rs),
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                xa_xif_abi_reps_p(al_tail(rs)),
                                                                                [&]() -> AlVal {
                                                                                  return al_and(
                                                                                    al_is_pair(dg),
                                                                                    [&]() -> AlVal {
                                                                                      return al_and(
                                                                                        xa_xif_abi_guards_p(al_tail(dg)),
                                                                                        [&]() -> AlVal {
                                                                                          return al_and(
                                                                                            al_is_pair(wk),
                                                                                            [&]() -> AlVal {
                                                                                              return al_and(
                                                                                                al_is_pair(al_tail(wk)),
                                                                                                [&]() -> AlVal {
                                                                                                  return al_and(
                                                                                                    al_is_null(al_tail(al_tail(wk))),
                                                                                                    [&]() -> AlVal {
                                                                                                      return al_and(
                                                                                                        al_is_sym(al_nth(int64_t{1}, wk)),
                                                                                                        [&]() -> AlVal {
                                                                                                          return al_and(
                                                                                                            xa_xif_abi_worker_kind_ok_p(
                                                                                                              al_str(al_nth(int64_t{1}, wk)),
                                                                                                              al_nth(int64_t{1}, tg),
                                                                                                              al_tail(ps),
                                                                                                              al_tail(rs)
                                                                                                            ),
                                                                                                            [&]() -> AlVal {
                                                                                                              return al_equal(al_nth(int64_t{2}, m), xa_xif_abi_entry_wsym(m));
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

/// True for an interface item `(xif-meta (abi-entry ...))`.
[[nodiscard]] AlVal xa_xif_abi_item_p(auto it) {
  return al_and(
    xa_xif_item_kind_p(it, "xif-meta"),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(it)),
        [&]() -> AlVal {
          return xa_xif_abi_entry_p(al_nth(int64_t{1}, it));
        }
      );
    }
  );
}

/// Items `items` without every stale `abi-entry` record (malformed, another ABI version, or a worker symbol that no
/// longer matches the record), consed in order onto `acc`.
[[nodiscard]] AlVal xa_xif_abi_entry_stale_loop(auto items, auto acc) {
  if (al_is_null(items)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_xif_abi_item_p(al_head(items))) &&
    (!(al_truthy(xa_xif_abi_entry_valid_p(al_nth(int64_t{1}, al_head(items))))))) {
    return xa_xif_abi_entry_stale_loop(al_tail(items), acc);
  } else {
    return xa_xif_abi_entry_stale_loop(al_tail(items), al_cons(al_head(items), acc));
  }
}

/// Interface items of an XAO unit without its stale XIF1 `abi-entry` records, so a rebuilt importer never depends on a
/// stale record and calls the checked entry; items without any record come back unchanged (`eq`).
[[nodiscard]] AlVal xa_xif_abi_entry_stale_items(auto items) {
  if (al_truthy(xa_xif_abi_any_p(items))) {
    return xa_xif_abi_entry_stale_loop(items, nullptr);
  } else {
    return items;
  }
}

/// True when some item of `items` is an `abi-entry` record.
[[nodiscard]] AlVal xa_xif_abi_any_p(auto items) {
  if (al_is_null(items)) {
    return nullptr;
  } else if (al_truthy(xa_xif_abi_item_p(al_head(items)))) {
    return true;
  } else {
    return xa_xif_abi_any_p(al_tail(items));
  }
}

/// XIF1 `abi-entry` self-test: SHA-256 known answers (empty, `abc`, the 56-byte two-block vector, 64 `a`s), a built
/// record validates and its alias carries the recomputed `<h16>` (independent of `obj`, dependent on the provider), tampered or foreign-version records are invalid,
/// and the stale filter drops exactly the invalid records. Returns the failing labels (nil when all pass).
[[nodiscard]] AlVal xa_xif_abi_entry_selftest() {
  const auto obj = "0000000000000000000000000000000000000000000000000000000000000000";
  const auto r = xa_xif_abi_entry_mk(
    "rows",
    "m1",
    "unchecked",
    al_list(al_sym("val"), al_sym("val"), al_sym("val")),
    al_list(al_sym("val")),
    al_list(
      al_list(
        int64_t{0},
        al_list(al_sym("len-lin"), int64_t{1}, al_list(int64_t{1}, int64_t{1}))
      )
    ),
    "x86_64-linux",
    "o2",
    obj
  );
  const auto r2 = xa_xif_abi_entry_mk(
    "rows",
    "m2",
    "unchecked",
    al_list(al_sym("val"), al_sym("val"), al_sym("val")),
    al_list(al_sym("val")),
    al_list(
      al_list(
        int64_t{0},
        al_list(al_sym("len-lin"), int64_t{1}, al_list(int64_t{1}, int64_t{1}))
      )
    ),
    "x86_64-linux",
    "o2",
    obj
  );
  const auto bad_name = al_cons(al_sym("abi-entry"), al_cons("other", al_tail(al_tail(r))));
  const auto bad_abi = xa_xif_abi_st_set(r, "abi", al_list(al_sym("abi"), int64_t{2}));
  const auto bad_w64_v2 = xa_xif_abi_entry_mk(
    "k",
    "m1",
    "raw-f64-v2",
    al_list(al_sym("f64"), al_sym("f64")),
    al_list(al_sym("f64")),
    nullptr,
    "x86_64-pc-windows-msvc",
    "o2",
    obj
  );
  const auto bad_x64_mv = xa_xif_abi_entry_mk(
    "k",
    "m1",
    "raw-mv",
    al_list(al_sym("i64")),
    al_list(al_sym("i64"), al_sym("i64"), al_sym("i64"), al_sym("i64"), al_sym("i64")),
    nullptr,
    "x86_64-linux",
    "o2",
    obj
  );
  const auto bad_w64_mvf = xa_xif_abi_entry_mk(
    "k",
    "m1",
    "raw-mv",
    al_list(al_sym("f64")),
    al_list(
      al_sym("f64"),
      al_sym("f64"),
      al_sym("f64"),
      al_sym("f64"),
      al_sym("f64"),
      al_sym("f64"),
      al_sym("f64")
    ),
    nullptr,
    "x86_64-pc-windows-msvc",
    "o2",
    obj
  );
  const auto wk_str0 = xa_xif_abi_st_set(r, "worker-kind", al_list(al_sym("worker-kind"), "unchecked"));
  const auto wk_str = al_cons(al_sym("abi-entry"), al_cons("rows", al_cons(xa_xif_abi_entry_wsym(wk_str0), al_tail(al_tail(al_tail(wk_str0))))));
  const auto wk_ext0 = xa_xif_abi_st_set(
    r,
    "worker-kind",
    al_list(al_sym("worker-kind"), al_sym("unchecked"), al_sym("extra"))
  );
  const auto wk_ext = al_cons(al_sym("abi-entry"), al_cons("rows", al_cons(xa_xif_abi_entry_wsym(wk_ext0), al_tail(al_tail(al_tail(wk_ext0))))));
  const auto items = al_list(
    al_list(al_sym("xif-meta"), r),
    al_list(al_sym("xif-sig"), "f", int64_t{1}, nullptr),
    al_list(al_sym("xif-meta"), bad_name),
    al_list(al_sym("xif-meta"), bad_abi)
  );
  const auto cs = al_list(
    al_cons("sha-empty", al_equal(xa_xif_sha256_hex(""), "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855")),
    al_cons("sha-abc", al_equal(xa_xif_sha256_hex("abc"), "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad")),
    al_cons("sha-2blk", al_equal(xa_xif_sha256_hex("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq"), "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1")),
    al_cons("sha-64a", al_equal(xa_xif_sha256_hex("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"), "ffe054fe7ae0cb6dc65c3af9b61d5209f439851db43d0ba5997337df154668eb")),
    al_cons("valid", xa_xif_abi_entry_valid_p(r)),
    al_cons("alias", al_equal(al_nth(int64_t{2}, r), al_cat("__air_w_", al_cat(xa_xif_abi_entry_h16(r), "_rows")))),
    al_cons("obj-free-h16", al_equal(xa_xif_abi_entry_h16(r), xa_xif_abi_entry_h16(
      xa_xif_abi_st_set(
        r,
        "obj",
        al_list(
          al_sym("obj"),
          "1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f"
        )
      )
    ))),
    al_cons("provider-h16", al_and(
      xa_xif_abi_entry_valid_p(r2),
      [&]() -> AlVal {
        return (!(al_equal(al_nth(int64_t{2}, r), al_nth(int64_t{2}, r2))));
      }
    )),
    al_cons("no-provider", (!(al_truthy(xa_xif_abi_entry_valid_p(xa_xif_abi_st_set(r, "provider", al_list(al_sym("provider"), ""))))))),
    al_cons("tampered", (!al_truthy(xa_xif_abi_entry_valid_p(bad_name)))),
    al_cons("version", (!al_truthy(xa_xif_abi_entry_valid_p(bad_abi)))),
    al_cons("win64-v2", (!al_truthy(xa_xif_abi_entry_valid_p(bad_w64_v2)))),
    al_cons("x64-mv5g", (!al_truthy(xa_xif_abi_entry_valid_p(bad_x64_mv)))),
    al_cons("win64-mv7f", (!al_truthy(xa_xif_abi_entry_valid_p(bad_w64_mvf)))),
    al_cons("wk-str", (!al_truthy(xa_xif_abi_entry_valid_p(wk_str)))),
    al_cons("wk-extra", (!al_truthy(xa_xif_abi_entry_valid_p(wk_ext)))),
    al_cons("stale", al_equal(xa_xif_abi_entry_stale_items(items), al_list(al_head(items), al_nth(int64_t{1}, items)))),
    al_cons("no-records-eq", [&]() -> AlVal {
      const auto xs = al_list(al_list(al_sym("xif-sig"), "f", int64_t{1}, nullptr));
      return al_eq(xa_xif_abi_entry_stale_items(xs), xs);
    }())
  );
  return xa_xif_abi_st_fails(cs, nullptr);
}

/// Record `m` with its field `k` replaced by `f`.
[[nodiscard]] AlVal xa_xif_abi_st_set(auto m, auto k, auto f) {
  return al_cons(al_head(m), al_cons(al_nth(int64_t{1}, m), al_cons(al_nth(int64_t{2}, m), xa_xif_abi_st_set_loop(al_tail(al_tail(al_tail(m))), k, f, nullptr))));
}

/// Field replacement loop of xa-xif-abi-st-set.
[[nodiscard]] AlVal xa_xif_abi_st_set_loop(auto fs, auto k, auto f, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_xif_abi_field_p(al_head(fs), k))) {
    return xa_xif_abi_st_set_loop(al_tail(fs), k, f, al_cons(f, acc));
  } else {
    return xa_xif_abi_st_set_loop(al_tail(fs), k, f, al_cons(al_head(fs), acc));
  }
}

/// Labels of the failing `(label . ok)` cases of `cs`.
[[nodiscard]] AlVal xa_xif_abi_st_fails(auto cs, auto acc) {
  if (al_is_null(cs)) {
    return al_reverse(acc);
  } else if (al_truthy(al_tail(al_head(cs)))) {
    return xa_xif_abi_st_fails(al_tail(cs), acc);
  } else {
    return xa_xif_abi_st_fails(al_tail(cs), al_cons(al_head(al_head(cs)), acc));
  }
}

/// Parse a non-negative decimal integer string into a fixnum (defaults to 0 on empty/non-digit input).
[[nodiscard]] AlVal xa_xao_parse_uid_loop(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto c = al_at(s, i);
    if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      return xa_xao_parse_uid_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        ((acc * int64_t{10}) + (c - int64_t{48}))
      );
    } else {
      return int64_t{0};
    }
  }
}

/// Convert a unit-index string argument into its non-negative integer unit id.
[[nodiscard]] AlVal xa_xao_parse_uid(auto s) {
  if (al_is_str(s) && (al_len(s) > int64_t{0})) {
    return xa_xao_parse_uid_loop(s, int64_t{0}, al_len(s), int64_t{0});
  } else {
    return int64_t{0};
  }
}

/// Tail-recursively walk a worklist of form lists to test whether any `(import ...)` declaration appears.
[[nodiscard]] AlVal xa_xao_unit_has_import_stk(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_null(al_is_pair(al_head(stk)))) {
    return xa_xao_unit_has_import_stk(al_tail(stk));
  } else {
    const auto f = al_head(al_head(stk));
    const auto rest = al_tail(al_head(stk));
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "import")) {
      return true;
    } else if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "module") &&
      al_is_pair(al_tail(f))) {
      return xa_xao_unit_has_import_stk(al_cons(al_tail(al_tail(f)), al_cons(rest, al_tail(stk))));
    } else {
      return xa_xao_unit_has_import_stk(al_cons(rest, al_tail(stk)));
    }
  }
}

/// Check whether a unit's top-level or module-body forms contain any `(import ...)` declaration.
[[nodiscard]] AlVal xa_xao_unit_has_import_p(auto forms) {
  return xa_xao_unit_has_import_stk(al_list(forms));
}

/// Collect lowercase export names from `(export ...)` forms inside a module body into an AVL set.
[[nodiscard]] AlVal xa_xao_mod_export_set(auto body, auto acc) {
  if (al_is_null(al_is_pair(body))) {
    return acc;
  } else {
    const auto f = al_head(body);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "export")) {
      return xa_xao_mod_export_set(al_tail(body), xa_xao_mod_export_syms(al_tail(f), acc));
    } else {
      return xa_xao_mod_export_set(al_tail(body), acc);
    }
  }
}

/// Insert each symbol in an `(export ...)` tail into `acc`.
[[nodiscard]] AlVal xa_xao_mod_export_syms(auto xs, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return acc;
  } else {
    const auto x = al_head(xs);
    return xa_xao_mod_export_syms(
      al_tail(xs),
      al_if((al_is_sym(x) && (!al_is_null(x))), [&]() { return xa_avl_put(al_string_downcase(al_str(x)), true, acc); }, [&]() { return acc; })
    );
  }
}

/// Return true if any `defmacro` inside a module body is exported, malformed, reserved, nested, or macro-generating.
[[nodiscard]] AlVal xa_xao_mod_body_exp_mac_p(auto body, auto exps) {
  if (al_is_null(al_is_pair(body))) {
    return nullptr;
  } else {
    const auto f = al_head(body);
    if (al_truthy(xa_umac_form_is_defmacro_p(f))) {
      if (al_is_null(xa_proper_list_p(f)) ||
        (xa_list_len(f) < int64_t{4}) ||
        al_is_null(al_is_sym(al_nth(int64_t{1}, f)))) {
        return true;
      } else {
        const auto mnm = al_string_downcase(al_str(al_nth(int64_t{1}, f)));
        const auto all_s = xa_umac_all_syms_loop(al_list(al_tail(al_tail(al_tail(f)))), nullptr);
        if (al_truthy(xa_umac_reserved_p(mnm)) ||
          (!(al_is_null(xa_avl_get(mnm, exps)))) ||
          al_truthy(xa_xao_sym_in_list_p("defmacro", all_s))) {
          return true;
        } else {
          return xa_xao_mod_body_exp_mac_p(al_tail(body), exps);
        }
      }
    } else if (al_truthy(xa_umac_has_defmacro_p(al_list(f)))) {
      return true;
    } else {
      return xa_xao_mod_body_exp_mac_p(al_tail(body), exps);
    }
  }
}

/// Return true if `forms` contains any top-level, exported-module, nested, malformed, or macro-generating `defmacro`.
[[nodiscard]] AlVal xa_xao_unit_has_exp_mac_p(auto forms) {
  if (al_is_null(al_is_pair(forms))) {
    return nullptr;
  } else {
    const auto f = al_head(forms);
    if (al_truthy(xa_umac_form_is_defmacro_p(f))) {
      return true;
    } else if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "module") &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_nth(int64_t{1}, f))) {
      const auto body = al_tail(al_tail(f));
      if (al_truthy(xa_xao_mod_body_exp_mac_p(body, xa_xao_mod_export_set(body, nullptr)))) {
        return true;
      } else {
        return xa_xao_unit_has_exp_mac_p(al_tail(forms));
      }
    } else if (al_truthy(xa_umac_has_defmacro_p(al_list(f)))) {
      return true;
    } else {
      return xa_xao_unit_has_exp_mac_p(al_tail(forms));
    }
  }
}

/// True only for non-overridable syntax/special forms that cannot be shadowed by top-level user definitions.
[[nodiscard]] AlVal xa_xao_special_form_p(auto nm) {
  return al_or(
    xa_str_in(
      nm,
      "t",
      "nil",
      "quote",
      "quasiquote",
      "unquote",
      "unquote-splicing",
      "if",
      "cond",
      "let",
      "let*",
      "progn"
    ),
    [&]() -> AlVal {
      return xa_str_in(nm, "begin", "and", "or", "not", "lambda", "case", "match", "bind", "values");
    }
  );
}

/// Collect top-level (non-module) public def/struct/data/type/defmacro names defined in a unit into a list of lowercase
/// strings; macro names let a sibling's macro-time use of this unit's macro force the full prelude.
[[nodiscard]] AlVal xa_xao_collect_pub_defs(auto forms, auto acc) {
  if (al_is_null(al_is_pair(forms))) {
    if (al_is_null(acc)) {
      return nullptr;
    } else {
      return xa_avl_keys_stk(al_list(acc), nullptr);
    }
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_truthy(xa_proper_list_p(f)) &&
      al_is_sym(al_head(f)) &&
      al_is_pair(al_tail(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if ((al_equal(hn, "def") || al_equal(hn, "defun")) &&
        (!(al_is_null(xa_def_hdr_name(al_nth(int64_t{1}, f)))))) {
        return xa_xao_collect_pub_defs(
          al_tail(forms),
          xa_avl_put(
            al_string_downcase(al_str(xa_def_hdr_name(al_nth(int64_t{1}, f)))),
            true,
            acc
          )
        );
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct")) &&
        (al_is_sym(al_nth(int64_t{1}, f)) ||
          (al_is_pair(al_nth(int64_t{1}, f)) && al_is_sym(al_head(al_nth(int64_t{1}, f)))))) {
        const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Struct error");
        const auto sn = al_nth(int64_t{0}, hinfo);
        const auto fields = xa_mac_struct_fields_in_with(
          f,
          nullptr,
          xa_str_list_to_avl(al_nth(int64_t{2}, hinfo), nullptr)
        );
        [[maybe_unused]] const auto _x_th_1 = xa_avl_put(
          al_cat("@t:", sn),
          true,
          xa_avl_put(
            sn,
            true,
            xa_avl_put(al_cat("make-", sn), true, xa_avl_put(al_cat(sn, "-p"), true, acc))
          )
        );
        [[maybe_unused]] const auto _x_th_2 = xa_umac_add_struct_ops(sn, fields, true, _x_th_1);
        return xa_xao_collect_pub_defs(al_tail(forms), _x_th_2);
      } else if (al_equal(hn, "data") &&
        (xa_list_len(f) >= int64_t{3}) &&
        (al_is_sym(al_nth(int64_t{1}, f)) ||
          (al_is_pair(al_nth(int64_t{1}, f)) && al_is_sym(al_head(al_nth(int64_t{1}, f)))))) {
        const auto tn = al_nth(int64_t{0}, xa_parse_type_hdr(al_nth(int64_t{1}, f), "Data error"));
        [[maybe_unused]] const auto _x_th_1 = xa_avl_put(
          al_cat("@t:", tn),
          true,
          xa_avl_put(tn, true, xa_avl_put(al_cat(tn, "-p"), true, acc))
        );
        [[maybe_unused]] const auto _x_th_2 = xa_umac_add_data_ops(al_tail(al_tail(f)), true, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_xao_add_data_type_tags(al_tail(al_tail(f)), _x_th_2);
        return xa_xao_collect_pub_defs(al_tail(forms), _x_th_3);
      } else if (al_equal(hn, "type") &&
        al_equal(xa_list_len(f), int64_t{3}) &&
        (al_is_sym(al_nth(int64_t{1}, f)) ||
          (al_is_pair(al_nth(int64_t{1}, f)) && al_is_sym(al_head(al_nth(int64_t{1}, f)))))) {
        const auto tn = al_nth(int64_t{0}, xa_parse_type_hdr(al_nth(int64_t{1}, f), "Type error"));
        return xa_xao_collect_pub_defs(
          al_tail(forms),
          xa_avl_put(al_cat("@t:", tn), true, xa_avl_put(tn, true, acc))
        );
      } else if (al_equal(hn, "defmacro") && al_is_sym(al_nth(int64_t{1}, f))) {
        return xa_xao_collect_pub_defs(
          al_tail(forms),
          xa_avl_put(al_string_downcase(al_str(al_nth(int64_t{1}, f))), true, acc)
        );
      } else {
        return xa_xao_collect_pub_defs(al_tail(forms), acc);
      }
    } else {
      return xa_xao_collect_pub_defs(al_tail(forms), acc);
    }
  }
}

/// Record every non-local, non-special-form evaluated value/type reference from `todo` into AVL set `acc`.
[[nodiscard]] AlVal xa_xao_collect_todo_ext_refs(auto todo, auto hmap, auto tmap, auto mmap, auto acc) {
  if (al_is_null(todo)) {
    return acc;
  } else {
    const auto it = al_head(todo);
    const auto nm = al_tail(it);
    const auto skip = [&]() -> AlVal {
      if (al_truthy(al_head(it))) {
        return al_or(
          (!(al_is_null(xa_avl_get(nm, tmap)))),
          [&]() -> AlVal {
            return xa_str_in(
              nm,
              "i64",
              "f64",
              "bool",
              "str",
              "sym",
              "any",
              "vec",
              "list",
              "map",
              "pair",
              "pvec",
              "slice",
              "fn"
            );
          }
        );
      } else {
        return al_or(
          (!(al_is_null(xa_avl_get(nm, hmap)))),
          [&]() -> AlVal {
            return al_or(
              (!(al_is_null(xa_avl_get(nm, mmap)))),
              [&]() -> AlVal {
                return xa_xao_special_form_p(nm);
              }
            );
          }
        );
      }
    }();
    return xa_xao_collect_todo_ext_refs(
      al_tail(todo),
      hmap,
      tmap,
      mmap,
      al_if(al_truthy(skip), [&]() { return acc; }, [&]() { return xa_avl_put(nm, true, acc); })
    );
  }
}

/// Record all non-local evaluated and ADT/type-pattern references across a macro unit's reachable local helpers.
[[nodiscard]] AlVal xa_xao_collect_helpers_ext_refs(auto helpers, auto hmap, auto tmap, auto mmap, auto acc) {
  if (al_is_null(helpers)) {
    if (al_is_null(acc)) {
      return nullptr;
    } else {
      return xa_avl_keys_stk(al_list(acc), nullptr);
    }
  } else {
    const auto hf = al_tail(al_head(helpers));
    const auto hhd = al_if((al_is_pair(hf) && al_is_sym(al_head(hf))), [&]() { return al_string_downcase(al_str(al_head(hf))); }, [&]() { return ""; });
    const auto is_def = (al_equal(hhd, "def") ||
      al_equal(hhd, "defun") ||
      al_equal(hhd, "def-") ||
      al_equal(hhd, "defun-local"));
    const auto hbody = al_if(al_truthy(is_def), [&]() { return al_nth(int64_t{4}, xa_split_defun_sig(al_tail(al_tail(al_tail(hf))))); }, [&]() { return nullptr; });
    const auto hlex = al_if(al_truthy(is_def), [&]() { return xa_umac_bind_ps_avl(al_nth(int64_t{2}, hf), nullptr); }, [&]() { return nullptr; });
    const auto hsyms0 = [&]() -> AlVal {
      if (al_truthy(is_def)) {
        return xa_umac_tag_val_syms(
          xa_umac_scan_eval_syms(xa_umac_push_lex_list(hbody, hlex, nullptr), nullptr),
          nullptr
        );
      } else {
        return nullptr;
      }
    }();
    const auto hsyms = xa_rev_prepend(xa_xao_tagged_extra_syms(hf, hmap), hsyms0);
    const auto acc1 = xa_xao_collect_todo_ext_refs(hsyms, hmap, tmap, mmap, acc);
    const auto acc2 = [&]() -> AlVal {
      if (al_truthy(is_def)) {
        return xa_xao_put_type_ext_syms(
          xa_umac_all_syms_loop(al_list(hbody), nullptr),
          hmap,
          tmap,
          acc1
        );
      } else {
        return acc1;
      }
    }();
    return xa_xao_collect_helpers_ext_refs(al_tail(helpers), hmap, tmap, mmap, acc2);
  }
}

/// Extract one unit's cached prelude slice `(xao-unit-pre types mods has-exp-mac self-items need-full-pre pub-defs ext-refs)`
/// for incremental per-unit prelude assembly in `alien-link`.
// effects: !jit
[[nodiscard]] AlVal xa_xao_unit_prelude_slice(auto uforms, auto uid_str) {
  const auto u0 = xa_norm_vec_lits(uforms);
  [[maybe_unused]] const auto _chk1 = xa_check_no_internal_syms_only(u0);
  [[maybe_unused]] const auto _chk2 = xa_mod_chk_nested_modimp(u0);
  [[maybe_unused]] const auto _chk3 = xa_umac_chk_no_xam_pre_only(u0);
  const auto types_avl = xa_mod_prescan_types(u0, nullptr);
  const auto types = [&]() -> AlVal {
    if (al_is_null(types_avl)) {
      return nullptr;
    } else {
      return xa_xao_pre_type_entries(
        xa_avl_keys_stk(al_list(types_avl), nullptr),
        types_avl,
        nullptr
      );
    }
  }();
  const auto hasm = xa_mod_has_forms_p(u0);
  const auto mods = al_if(al_truthy(hasm), [&]() { return xa_xao_mod_metas_to_entries(al_head(xa_mod_unit_iface(u0, nullptr)), nullptr); }, [&]() { return nullptr; });
  const auto pub_defs = xa_xao_collect_pub_defs(u0, nullptr);
  if (al_is_null(xa_umac_has_defmacro_p(u0))) {
    return al_list(
      al_list(
        al_sym("xao-unit-pre"),
        types,
        mods,
        nullptr,
        nullptr,
        nullptr,
        pub_defs,
        nullptr
      )
    );
  } else if (al_is_null(xa_xao_unit_has_exp_mac_p(u0))) {
    const auto pr = xa_xao_priv_mac_ext_refs(u0, types_avl);
    return al_list(
      al_list(
        al_sym("xao-unit-pre"),
        types,
        mods,
        nullptr,
        nullptr,
        al_tail(pr),
        pub_defs,
        al_head(pr)
      )
    );
  } else if (al_truthy(xa_xao_unit_has_import_p(u0))) {
    return al_list(al_list(al_sym("xao-unit-pre"), types, mods, true, nullptr, true, pub_defs, nullptr));
  } else {
    const auto uid = xa_xao_parse_uid(uid_str);
    const auto p1 = xa_xao_pass1_units(al_list(u0), uid, nullptr, nullptr, types_avl, nullptr);
    const auto p2 = xa_xao_pass2_units(
      al_tail(p1),
      al_head(p1),
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      al_cons(nullptr, nullptr),
      nullptr
    );
    const auto tmacs0 = al_nth(int64_t{0}, p2);
    const auto hmap = al_nth(int64_t{1}, p2);
    const auto tmap = al_nth(int64_t{2}, p2);
    const auto pub_raw = al_tail(al_nth(int64_t{3}, p2));
    if (al_is_null(tmacs0)) {
      const auto pmr = al_if(al_truthy(hasm), [&]() { return xa_xao_priv_mac_ext_refs(u0, types_avl); }, [&]() { return al_cons(nullptr, nullptr); });
      return al_list(
        al_list(
          al_sym("xao-unit-pre"),
          types,
          mods,
          nullptr,
          nullptr,
          al_tail(pmr),
          pub_defs,
          al_head(pmr)
        )
      );
    } else if (!(al_is_null(xa_xao_macgen_set(tmacs0, nullptr)))) {
      return al_list(al_list(al_sym("xao-unit-pre"), types, mods, true, nullptr, true, pub_defs, nullptr));
    } else {
      const auto pmr = al_if(al_truthy(hasm), [&]() { return xa_xao_priv_mac_ext_refs(u0, types_avl); }, [&]() { return al_cons(nullptr, nullptr); });
      const auto mmap0 = xa_xao_index_mac_map(tmacs0, nullptr);
      const auto todo0 = xa_xao_seed_mac_syms(tmacs0, hmap, tmap, nullptr);
      const auto rr0 = xa_xao_reach_all_ext(
        todo0,
        hmap,
        tmap,
        mmap0,
        al_cons(nullptr, nullptr),
        al_cons(nullptr, nullptr),
        nullptr,
        nullptr,
        nullptr,
        al_head(p1)
      );
      const auto helpers0 = al_head(rr0);
      const auto ext0 = xa_xao_collect_mac_type_ext_refs(tmacs0, hmap, tmap, al_tail(rr0));
      const auto ext_refs = xa_append_fast(
        xa_xao_collect_helpers_ext_refs(helpers0, hmap, tmap, mmap0, ext0),
        al_head(pmr)
      );
      const auto pal = xa_xao_collect_pub_aliases(helpers0, pub_raw, nullptr, nullptr);
      const auto items = xa_xao_wrap_pre_items(xa_append_fast(helpers0, tmacs0), nullptr);
      if (al_truthy(al_tail(pmr))) {
        return al_list(al_list(al_sym("xao-unit-pre"), types, mods, true, nullptr, true, pub_defs, nullptr));
      } else {
        return al_list(
          al_list(
            al_sym("xao-unit-pre"),
            types,
            mods,
            true,
            xa_append_fast(items, al_tail(pal)),
            nullptr,
            pub_defs,
            ext_refs
          )
        );
      }
    }
  }
}

