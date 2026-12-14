// [Alien pure view (cpp) | 251 fns, 0 structs | 55 effectful]
// effects: sys-exec=7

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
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
inline AlVal al_print(const AlVal&) { return nullptr; }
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
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_print_err(const AlVal&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }
inline int64_t al_sys_unlink(const std::string&) { return 0; }

/// List of string tokens, paths, or lines.
using XacStrList = std::vector<std::string>;

/// CLI options map keyed by option name.
using XacOpts = std::unordered_map<std::string, AlVal>;

/// String set represented as a map from key to boolean presence.
using XacStrSet = std::unordered_map<std::string, bool>;

/// Symbol set represented as a map from symbol to boolean presence.
using XacSymSet = std::unordered_map<AlSym, bool>;

/// String-to-integer map (e.g., declared type arity table).
using XacStrIntMap = std::unordered_map<std::string, int64_t>;

/// String-to-string map.
using XacStrMap = std::unordered_map<std::string, std::string>;

/// Per-module exported type sets indexed by lowercased module name.
using XacModTypeMap = std::unordered_map<std::string, XacStrSet>;

/// Duplicate-definition tracker mapping symbol name to (first-path . public-path-or-nil).
using XacDupSeenMap = std::unordered_map<std::string, std::pair<std::string, AlVal>>;

/// Pair of strings (e.g., (tmpdir . filepath) or (path . source)).
using XacStrPair = std::pair<std::string, std::string>;

/// Standard (ok-flag . value-or-error) result pair.
template <typename A = AlVal>
using XacResult = std::pair<bool, A>;

/// Tagged (tag . payload) result pair (e.g., 'ok/'err/'sec/'direct/'bundled/'expanded).
template <typename A = AlVal>
using XacTagged = std::pair<AlSym, A>;

[[nodiscard]] std::string xac_format_ms(int64_t dt_ns);
[[nodiscard]] AlVal xac_which_first(XacStrList names);
[[nodiscard]] AlVal xac_rm_temp_dir(AlVal dir);
[[nodiscard]] int64_t xac_print_help_wasm();
[[nodiscard]] int64_t xac_print_help_run();
[[nodiscard]] XacResult<AlVal> xac_parse_args_loop(XacStrList args, XacOpts opts);
[[nodiscard]] std::vector<AlVal> xac_warn_push_qlist(AlVal xs, int64_t qq, std::vector<AlVal> stk);

/// Short-circuiting Result binder: (cons t val) binds val, (cons nil err) returns early.
// macro
[[nodiscard]] AlVal xac_let_ok(auto bnds, const std::vector<AlVal>& body) {
  if (al_is_null(bnds)) {
    if (al_list_empty(al_tail(body))) {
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
          sexp(al_sym("xac-let-ok"), al_unquote(al_tail(bnds)), al_unquote_splice(body))
        )
      )
    ));
  }
}

/// Result binder with custom error handler (err-var err-expr) on (cons nil err).
// macro
[[nodiscard]] AlVal xac_let_ok_with(auto err_spec, auto bnds, const std::vector<AlVal>& body) {
  if (al_is_null(bnds)) {
    if (al_list_empty(al_tail(body))) {
      return al_head(body);
    } else {
      return al_quasiquote(sexp(al_sym("progn"), al_unquote_splice(body)));
    }
  } else {
    const auto b = al_head(bnds);
    const auto evar = al_head(err_spec);
    const auto ebody = al_head(al_tail(err_spec));
    return al_quasiquote(sexp(
      al_sym("let"),
      sexp(sexp(al_sym("res#"), al_unquote(al_nth(int64_t{1}, b)))),
      sexp(
        al_sym("if"),
        sexp(al_sym("null"), sexp(al_sym("car"), al_sym("res#"))),
        sexp(
          al_sym("let"),
          sexp(sexp(al_unquote(evar), sexp(al_sym("cdr"), al_sym("res#")))),
          al_unquote(ebody)
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_unquote(al_head(b)), sexp(al_sym("cdr"), al_sym("res#")))),
          sexp(
            al_sym("xac-let-ok-with"),
            al_unquote(err_spec),
            al_unquote(al_tail(bnds)),
            al_unquote_splice(body)
          )
        )
      )
    ));
  }
}

/// Tagged-error binder with custom error handler (err-var err-expr) on ('err . msg).
// macro
[[nodiscard]] AlVal xac_let_err_with(auto err_spec, auto bnds, const std::vector<AlVal>& body) {
  if (al_is_null(bnds)) {
    if (al_list_empty(al_tail(body))) {
      return al_head(body);
    } else {
      return al_quasiquote(sexp(al_sym("progn"), al_unquote_splice(body)));
    }
  } else {
    const auto b = al_head(bnds);
    const auto evar = al_head(err_spec);
    const auto ebody = al_head(al_tail(err_spec));
    return al_quasiquote(sexp(
      al_sym("let"),
      sexp(sexp(al_sym("res#"), al_unquote(al_nth(int64_t{1}, b)))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("eq"),
          sexp(al_sym("car"), al_sym("res#")),
          sexp(al_sym("quote"), al_sym("err"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_unquote(evar), sexp(al_sym("cdr"), al_sym("res#")))),
          al_unquote(ebody)
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_unquote(al_head(b)), sexp(al_sym("cdr"), al_sym("res#")))),
          sexp(
            al_sym("xac-let-err-with"),
            al_unquote(err_spec),
            al_unquote(al_tail(bnds)),
            al_unquote_splice(body)
          )
        )
      )
    ));
  }
}

/// Tagged-pair binder for ('err . msg) | (pair-tag . (pair . val)) | (_ . val).
// macro
[[nodiscard]] AlVal xac_let_tagged(auto err_spec, auto pair_tag, auto val_var, auto pair_var, auto expr, const std::vector<AlVal>& body) {
  const auto evar = al_head(err_spec);
  const auto ebody = al_head(al_tail(err_spec));
  const auto bforms = al_if(al_list_empty(body), [&]() { return al_list(nullptr); }, [&]() { return body; });
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(sexp(al_sym("res#"), al_unquote(expr))),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("eq"),
        sexp(al_sym("car"), al_sym("res#")),
        sexp(al_sym("quote"), al_sym("err"))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_unquote(evar), sexp(al_sym("cdr"), al_sym("res#")))),
        al_unquote(ebody)
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ptag#"), al_unquote(pair_tag)),
          sexp(
            al_sym("hit#"),
            sexp(al_sym("eq"), sexp(al_sym("car"), al_sym("res#")), al_sym("ptag#"))
          ),
          sexp(
            al_unquote(val_var),
            sexp(
              al_sym("if"),
              al_sym("hit#"),
              sexp(al_sym("cdr"), sexp(al_sym("cdr"), al_sym("res#"))),
              sexp(al_sym("cdr"), al_sym("res#"))
            )
          ),
          sexp(
            al_unquote(pair_var),
            sexp(al_sym("if"), al_sym("hit#"), sexp(al_sym("cdr"), al_sym("res#")), nullptr)
          )
        ),
        al_unquote_splice(bforms)
      )
    )
  ));
}

/// Write non-empty text to stdout without duplicating a trailing newline.
// effects: !io
[[nodiscard]] AlVal xac_write_stdout(std::string s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return nullptr;
  } else if (al_at(s, int64_t{-1}) == int64_t{10}) {
    return al_print(al_sub(s, int64_t{0}, al_fx_sub(n, int64_t{1})));
  } else {
    return al_print(s);
  }
}

/// print-err writes to fd 2 without truncating/seeking (unlike write-file on
/// /dev/stderr) and appends one newline; drop a trailing newline so the text
/// is emitted exactly once.
// effects: !io
[[nodiscard]] AlVal xac_print_err_raw(std::string s, int64_t n) {
  if (al_at(s, int64_t{-1}) == int64_t{10}) {
    return al_print_err(al_sub(s, int64_t{0}, al_fx_sub(n, int64_t{1})));
  } else {
    return al_print_err(s);
  }
}

/// Write text to stderr when /dev/stderr is present, falling back to stdout otherwise.
// effects: (!io !fs)
[[nodiscard]] AlVal xac_write_stderr(std::string s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return nullptr;
  } else if (!al_is_null(al_sys_stat("/dev/stderr"))) {
    return xac_print_err_raw(s, n);
  } else {
    return xac_write_stdout(s);
  }
}

/// Print a formatted xa_cli error line to stderr and return exit code 1.
// effects: (!io !fs)
[[nodiscard]] int64_t xac_err(std::string msg) {
  (void)(xac_write_stderr(al_cat("xa_cli: error: ", msg, "\n")));
  return int64_t{1};
}

/// Convert negative signal exit codes from sys-exec into standard POSIX 128+sig status codes.
[[nodiscard]] int64_t xac_norm_rc(int64_t rc) {
  if (rc < int64_t{0}) {
    return al_fx_add(int64_t{128}, al_fx_sub(int64_t{0}, rc));
  } else {
    return rc;
  }
}

/// Relay captured child stdout and stderr verbatim to the CLI's own streams.
// effects: (!io !fs)
[[nodiscard]] AlVal xac_forward_io(std::string out, std::string err) {
  (void)(xac_write_stdout(out));
  (void)(xac_write_stderr(err));
  return nullptr;
}

/// Encode a 4-bit nibble (0..15) as a lowercase hexadecimal ASCII byte.
[[nodiscard]] std::string xac_hex_nibble(int64_t v) {
  if (v < int64_t{10}) {
    return al_bytes_byte(al_fx_add(int64_t{48}, v));
  } else {
    return al_bytes_byte(al_fx_add(int64_t{87}, v));
  }
}

/// Escape a single special or invalid byte into its JSON string escape sequence.
[[nodiscard]] std::string xac_json_esc_char(int64_t cc) {
  if (cc == int64_t{92}) {
    return "\\\\";
  } else if (cc == int64_t{34}) {
    return "\\\"";
  } else if (cc == int64_t{10}) {
    return "\\n";
  } else if (cc == int64_t{13}) {
    return "\\r";
  } else if (cc == int64_t{9}) {
    return "\\t";
  } else {
    return al_cat("\\u00", xac_hex_nibble((al_shr(cc, int64_t{4}) & int64_t{15})), xac_hex_nibble((cc & int64_t{15})));
  }
}

/// Check whether the byte at index i is in bounds and within the UTF-8 continuation range [lo, hi].
[[nodiscard]] bool xac_cont_at_p(std::string s, int64_t i, int64_t n, int64_t lo, int64_t hi) {
  return ((i < n) && (al_at(s, i) >= lo) && (al_at(s, i) <= hi));
}

/// Length (2..4) of the strictly valid UTF-8 sequence starting at i whose lead
/// byte is >= 128, or 0 when the bytes there are not valid UTF-8 (overlong,
/// surrogate, > U+10FFFF, truncated, lone continuation).
[[nodiscard]] int64_t xac_utf8_len(std::string s, int64_t i, int64_t n) {
  const auto c = al_at(s, i);
  if ((c >= int64_t{194}) && (c <= int64_t{223})) {
    if (xac_cont_at_p(s, al_fx_add(i, int64_t{1}), n, int64_t{128}, int64_t{191})) {
      return int64_t{2};
    } else {
      return int64_t{0};
    }
  } else if (c == int64_t{224}) {
    if (xac_cont_at_p(s, al_fx_add(i, int64_t{1}), n, int64_t{160}, int64_t{191}) &&
      xac_cont_at_p(s, al_fx_add(i, int64_t{2}), n, int64_t{128}, int64_t{191})) {
      return int64_t{3};
    } else {
      return int64_t{0};
    }
  } else if (c == int64_t{237}) {
    if (xac_cont_at_p(s, al_fx_add(i, int64_t{1}), n, int64_t{128}, int64_t{159}) &&
      xac_cont_at_p(s, al_fx_add(i, int64_t{2}), n, int64_t{128}, int64_t{191})) {
      return int64_t{3};
    } else {
      return int64_t{0};
    }
  } else if ((c >= int64_t{225}) && (c <= int64_t{239})) {
    if (xac_cont_at_p(s, al_fx_add(i, int64_t{1}), n, int64_t{128}, int64_t{191}) &&
      xac_cont_at_p(s, al_fx_add(i, int64_t{2}), n, int64_t{128}, int64_t{191})) {
      return int64_t{3};
    } else {
      return int64_t{0};
    }
  } else if (c == int64_t{240}) {
    if (xac_cont_at_p(s, al_fx_add(i, int64_t{1}), n, int64_t{144}, int64_t{191}) &&
      xac_cont_at_p(s, al_fx_add(i, int64_t{2}), n, int64_t{128}, int64_t{191}) &&
      xac_cont_at_p(s, al_fx_add(i, int64_t{3}), n, int64_t{128}, int64_t{191})) {
      return int64_t{4};
    } else {
      return int64_t{0};
    }
  } else if (c == int64_t{244}) {
    if (xac_cont_at_p(s, al_fx_add(i, int64_t{1}), n, int64_t{128}, int64_t{143}) &&
      xac_cont_at_p(s, al_fx_add(i, int64_t{2}), n, int64_t{128}, int64_t{191}) &&
      xac_cont_at_p(s, al_fx_add(i, int64_t{3}), n, int64_t{128}, int64_t{191})) {
      return int64_t{4};
    } else {
      return int64_t{0};
    }
  } else if ((c >= int64_t{241}) && (c <= int64_t{243})) {
    if (xac_cont_at_p(s, al_fx_add(i, int64_t{1}), n, int64_t{128}, int64_t{191}) &&
      xac_cont_at_p(s, al_fx_add(i, int64_t{2}), n, int64_t{128}, int64_t{191}) &&
      xac_cont_at_p(s, al_fx_add(i, int64_t{3}), n, int64_t{128}, int64_t{191})) {
      return int64_t{4};
    } else {
      return int64_t{0};
    }
  } else {
    return int64_t{0};
  }
}

/// Valid UTF-8 passes through unchanged; every byte of an invalid sequence
/// becomes \u00XX; quote, backslash and controls are escaped.
[[nodiscard]] std::string xac_json_esc_loop(std::string s, int64_t i, int64_t n, int64_t seg, XacStrList acc) {
  if (i >= n) {
    const auto acc2 = al_if((i > seg), [&]() { return al_cons(al_sub(s, seg, i), acc); }, [&]() { return acc; });
    return al_bytes_concat(al_reverse(acc2));
  } else {
    const auto cc = al_at(s, i);
    if (cc < int64_t{128}) {
      if ((cc == int64_t{34}) || (cc == int64_t{92}) || (cc < int64_t{32})) {
        const auto acc2 = al_if((i > seg), [&]() { return al_cons(al_sub(s, seg, i), acc); }, [&]() { return acc; });
        return xac_json_esc_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(i, int64_t{1}),
          al_cons(xac_json_esc_char(cc), acc2)
        );
      } else {
        return xac_json_esc_loop(s, al_fx_add(i, int64_t{1}), n, seg, acc);
      }
    } else {
      const auto ul = xac_utf8_len(s, i, n);
      if (ul > int64_t{0}) {
        return xac_json_esc_loop(s, al_fx_add(i, ul), n, seg, acc);
      } else {
        const auto acc2 = al_if((i > seg), [&]() { return al_cons(al_sub(s, seg, i), acc); }, [&]() { return acc; });
        return xac_json_esc_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(i, int64_t{1}),
          al_cons(xac_json_esc_char(cc), acc2)
        );
      }
    }
  }
}

/// Escape an arbitrary byte string for safe inclusion inside a JSON string literal.
[[nodiscard]] std::string xac_json_esc(AlVal s) {
  if (al_is_null(s)) {
    return "";
  } else {
    const auto n = al_len(s);
    if (n == int64_t{0}) {
      return "";
    } else {
      return xac_json_esc_loop(s, int64_t{0}, n, int64_t{0}, {});
    }
  }
}

/// Wrap a JSON-escaped string in double quotes.
[[nodiscard]] std::string xac_json_str(AlVal s) {
  return al_cat("\"", xac_json_esc(s), "\"");
}

/// Identify unsafe ASCII control bytes (NUL..US except tab/LF/CR, plus DEL) rejected in IPC/CLI inputs.
[[nodiscard]] bool xac_bad_ctrl_byte_p(int64_t cc) {
  return ((cc == int64_t{127}) ||
    ((cc < int64_t{32}) &&
      (!((cc == int64_t{9}) || (cc == int64_t{10}) || (cc == int64_t{13})))));
}

/// Tail-recursively scan a string for disallowed ASCII control bytes.
[[nodiscard]] bool xac_has_bad_ctrl_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else if (xac_bad_ctrl_byte_p(al_at(s, i))) {
    return true;
  } else {
    return xac_has_bad_ctrl_loop(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Return true if a string contains any unsafe control byte that could corrupt IPC or generated code.
[[nodiscard]] bool xac_has_bad_ctrl_p(AlVal s) {
  if (al_is_null(s)) {
    return false;
  } else {
    return xac_has_bad_ctrl_loop(s, int64_t{0}, al_len(s));
  }
}

/// Identify any ASCII control byte (NUL..US including tab/LF/CR, plus DEL) forbidden in filesystem paths.
[[nodiscard]] bool xac_bad_path_ctrl_byte_p(int64_t cc) {
  return ((cc < int64_t{32}) || (cc == int64_t{127}));
}

/// Tail-recursively scan a path string for disallowed ASCII control bytes (including tab/LF/CR).
[[nodiscard]] bool xac_has_bad_path_ctrl_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else if (xac_bad_path_ctrl_byte_p(al_at(s, i))) {
    return true;
  } else {
    return xac_has_bad_path_ctrl_loop(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Return true if a filesystem path contains any ASCII control byte (NUL..US or DEL).
[[nodiscard]] bool xac_has_bad_path_ctrl_p(AlVal s) {
  if (al_is_null(s)) {
    return false;
  } else {
    return xac_has_bad_path_ctrl_loop(s, int64_t{0}, al_len(s));
  }
}

/// Map a special byte to its Alien string literal escape sequence, dropping raw control bytes.
[[nodiscard]] std::string xac_lisp_esc_char(int64_t cc) {
  if (cc == int64_t{92}) {
    return "\\\\";
  } else if (cc == int64_t{34}) {
    return "\\\"";
  } else if (cc == int64_t{10}) {
    return "\\n";
  } else if (cc == int64_t{13}) {
    return "\\r";
  } else if (cc == int64_t{9}) {
    return "\\t";
  } else {
    return "";
  }
}

/// Tail-recursively accumulate escaped chunks for an Alien string literal.
[[nodiscard]] std::string xac_lisp_esc_loop(std::string s, int64_t i, int64_t n, int64_t seg, XacStrList acc) {
  if (i >= n) {
    const auto acc2 = al_if((i > seg), [&]() { return al_cons(al_sub(s, seg, i), acc); }, [&]() { return acc; });
    return al_bytes_concat(al_reverse(acc2));
  } else {
    const auto cc = al_at(s, i);
    if ((cc == int64_t{34}) || (cc == int64_t{92}) || (cc < int64_t{32}) || (cc == int64_t{127})) {
      const auto acc2 = al_if((i > seg), [&]() { return al_cons(al_sub(s, seg, i), acc); }, [&]() { return acc; });
      const auto rep = xac_lisp_esc_char(cc);
      const auto acc3 = al_if((al_len(rep) > int64_t{0}), [&]() { return al_cons(rep, acc2); }, [&]() { return acc2; });
      return xac_lisp_esc_loop(s, al_fx_add(i, int64_t{1}), n, al_fx_add(i, int64_t{1}), acc3);
    } else {
      return xac_lisp_esc_loop(s, al_fx_add(i, int64_t{1}), n, seg, acc);
    }
  }
}

/// Escape quotes, backslashes, and control bytes for embedding a string inside generated Alien source.
[[nodiscard]] std::string xac_lisp_esc(AlVal s) {
  if (al_is_null(s)) {
    return "";
  } else {
    const auto n = al_len(s);
    if (n == int64_t{0}) {
      return "";
    } else {
      return xac_lisp_esc_loop(s, int64_t{0}, n, int64_t{0}, {});
    }
  }
}

/// Format a string as a double-quoted Alien string literal.
[[nodiscard]] std::string xac_lisp_str(AlVal s) {
  return al_cat("\"", xac_lisp_esc(s), "\"");
}

/// Tail-recursively escape embedded single quotes for POSIX single-quoted shell strings.
[[nodiscard]] std::string xac_sh_quote_loop(std::string s, int64_t i, int64_t n, int64_t seg, XacStrList acc) {
  if (i >= n) {
    const auto acc2 = al_if((i > seg), [&]() { return al_cons(al_sub(s, seg, i), acc); }, [&]() { return acc; });
    return al_bytes_concat(al_reverse(acc2));
  } else if (al_at(s, i) == int64_t{39}) {
    const auto acc2 = al_if((i > seg), [&]() { return al_cons(al_sub(s, seg, i), acc); }, [&]() { return acc; });
    return xac_sh_quote_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(i, int64_t{1}),
      al_cons("'\\''", acc2)
    );
  } else {
    return xac_sh_quote_loop(s, al_fx_add(i, int64_t{1}), n, seg, acc);
  }
}

/// Safely wrap a string in POSIX single quotes for shell commands and git textconv config.
[[nodiscard]] std::string xac_sh_quote(AlVal s) {
  if (al_is_null(s)) {
    return "''";
  } else {
    return al_cat("'", xac_sh_quote_loop(s, int64_t{0}, al_len(s), int64_t{0}, {}), "'");
  }
}

/// Test list membership by structural equality.
template <typename A = AlVal>
[[nodiscard]] bool xac_list_contains_p(std::vector<A> xs, A target) {
  if (al_list_empty(xs)) {
    return false;
  } else if (al_equal(al_head(xs), target)) {
    return true;
  } else {
    return xac_list_contains_p(al_tail(xs), target);
  }
}

/// Check whether a byte code is ASCII whitespace (space, tab, LF, CR).
[[nodiscard]] bool xac_ws_byte_p(int64_t cc) {
  return ((cc == int64_t{32}) || (cc == int64_t{9}) || (cc == int64_t{10}) || (cc == int64_t{13}));
}

/// Advance past leading ASCII whitespace to find the first non-blank index.
[[nodiscard]] int64_t xac_trim_left(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return i;
  } else if (xac_ws_byte_p(al_at(s, i))) {
    return xac_trim_left(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Retreat past trailing ASCII whitespace to find the trimmed exclusive end index.
[[nodiscard]] int64_t xac_trim_right(std::string s, int64_t lo, int64_t hi) {
  if (hi <= lo) {
    return lo;
  } else if (xac_ws_byte_p(al_at(s, al_fx_sub(hi, int64_t{1})))) {
    return xac_trim_right(s, lo, al_fx_sub(hi, int64_t{1}));
  } else {
    return hi;
  }
}

/// Strip leading and trailing ASCII whitespace, returning empty string for nil.
[[nodiscard]] std::string xac_trim(AlVal s) {
  if (al_is_null(s)) {
    return "";
  } else {
    const auto n = al_len(s);
    const auto lo = xac_trim_left(s, int64_t{0}, n);
    const auto hi = xac_trim_right(s, lo, n);
    return al_sub(s, lo, hi);
  }
}

/// Check whether a string begins with the given prefix.
[[nodiscard]] bool xac_starts_with_p(AlVal s, AlVal pfx) {
  if (al_is_null(s) || al_is_null(pfx)) {
    return false;
  } else {
    const auto sn = al_len(s);
    const auto pn = al_len(pfx);
    return ((sn >= pn) && al_equal(al_sub(s, int64_t{0}, pn), pfx));
  }
}

/// Compare needle bytes against haystack starting at pos.
[[nodiscard]] bool xac_match_at_loop(std::string hay, int64_t pos, std::string needle, int64_t j, int64_t nlen) {
  if (j >= nlen) {
    return true;
  } else if (al_at(hay, al_fx_add(pos, j)) == al_at(needle, j)) {
    return xac_match_at_loop(hay, pos, needle, al_fx_add(j, int64_t{1}), nlen);
  } else {
    return false;
  }
}

/// Linearly scan haystack positions for the first occurrence of needle.
[[nodiscard]] int64_t xac_str_find_loop(std::string hay, int64_t pos, int64_t maxpos, std::string needle, int64_t nlen) {
  if (pos > maxpos) {
    return int64_t{-1};
  } else if (xac_match_at_loop(hay, pos, needle, int64_t{0}, nlen)) {
    return pos;
  } else {
    return xac_str_find_loop(hay, al_fx_add(pos, int64_t{1}), maxpos, needle, nlen);
  }
}

/// Find the first index of needle in hay at or after start, returning -1 if absent.
[[nodiscard]] int64_t xac_str_find_from(AlVal hay, AlVal needle, int64_t start) {
  if (al_is_null(hay) || al_is_null(needle)) {
    return int64_t{-1};
  } else {
    const auto hlen = al_len(hay);
    const auto nlen = al_len(needle);
    if (nlen == int64_t{0}) {
      return start;
    } else if ((start < int64_t{0}) || (al_fx_add(start, nlen) > hlen)) {
      return int64_t{-1};
    } else {
      return xac_str_find_loop(hay, start, al_fx_sub(hlen, nlen), needle, nlen);
    }
  }
}

/// Return true if needle occurs anywhere in hay.
[[nodiscard]] bool xac_str_contains_p(AlVal hay, AlVal needle) {
  return (xac_str_find_from(hay, needle, int64_t{0}) >= int64_t{0});
}

/// Scan forward to the next LF or CR line break, or end of string.
[[nodiscard]] int64_t xac_find_nl(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return n;
  } else {
    const auto cc = al_at(s, i);
    if ((cc == int64_t{10}) || (cc == int64_t{13})) {
      return i;
    } else {
      return xac_find_nl(s, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Advance past leading whitespace and blank lines before extracting an error summary.
[[nodiscard]] int64_t xac_skip_ws_nl(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return i;
  } else if (xac_ws_byte_p(al_at(s, i))) {
    return xac_skip_ws_nl(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Extract the headline diagnostic line before any Backtrace section, stripping a leading LispError prefix.
[[nodiscard]] std::string xac_first_err_line(AlVal s) {
  if (al_is_null(s)) {
    return "";
  } else {
    const auto n = al_len(s);
    const auto st = xac_skip_ws_nl(s, int64_t{0}, n);
    const auto s1 = al_sub(s, st, n);
    const auto bt = xac_str_find_from(s1, "\nBacktrace:", int64_t{0});
    const auto s2 = al_if((bt >= int64_t{0}), [&]() { return al_sub(s1, int64_t{0}, bt); }, [&]() { return s1; });
    const auto nl = xac_find_nl(s2, int64_t{0}, al_len(s2));
    const auto line = al_sub(s2, int64_t{0}, nl);
    const auto ln = al_len(line);
    if ((ln >= int64_t{11}) && al_equal(al_sub(line, int64_t{0}, int64_t{11}), "LispError: ")) {
      return al_sub(line, int64_t{11}, ln);
    } else {
      return line;
    }
  }
}

/// Map a compiler or runtime error message to a structured JSON diagnostic error kind.
[[nodiscard]] std::string xac_classify_err(std::string msg) {
  if (xac_str_contains_p(msg, "Security error")) {
    return "security_error";
  } else if (xac_str_contains_p(msg, "Module error")) {
    return "module_error";
  } else if (xac_str_contains_p(msg, "Type error") ||
    xac_str_contains_p(msg, "Strict type error") ||
    xac_str_contains_p(msg, "type error")) {
    return "type_error";
  } else if (xac_str_contains_p(msg, "Capability error")) {
    return "capability_error";
  } else if (xac_str_contains_p(msg, "Pure error") || xac_str_contains_p(msg, "Pure mode forbids")) {
    return "pure_error";
  } else if (xac_str_contains_p(msg, "Contract violation")) {
    return "contract_violation";
  } else if (xac_str_contains_p(msg, "Non-exhaustive match") || xac_str_contains_p(msg, "Match error")) {
    return "match_error";
  } else if (xac_str_contains_p(msg, "parse error") || xac_str_contains_p(msg, "Parse error")) {
    return "parse_error";
  } else if (xac_str_contains_p(msg, "Unbound variable") ||
    xac_str_contains_p(msg, "Unbound function") ||
    xac_str_contains_p(msg, "Undefined function")) {
    return "name_error";
  } else {
    return "runtime_error";
  }
}

/// Scan forward to the delimiter ending a function name inside an error diagnostic.
[[nodiscard]] int64_t xac_fn_end_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return i;
  } else {
    const auto cc = al_at(s, i);
    if ((cc == int64_t{58}) ||
      (cc == int64_t{32}) ||
      (cc == int64_t{9}) ||
      (cc == int64_t{10}) ||
      (cc == int64_t{13}) ||
      (cc == int64_t{41}) ||
      (cc == int64_t{44})) {
      return i;
    } else {
      return xac_fn_end_loop(s, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Parse the failing function name following 'in ' in a compiler or runtime error headline.
[[nodiscard]] std::string xac_extract_err_fn(AlVal msg) {
  if (al_is_null(msg)) {
    return "";
  } else {
    const auto p0 = xac_str_find_from(msg, " in ", int64_t{0});
    const auto start = [&]() -> AlVal {
      if (p0 >= int64_t{0}) {
        return al_fx_add(p0, int64_t{4});
      } else if (xac_starts_with_p(msg, "in ")) {
        return int64_t{3};
      } else {
        return int64_t{-1};
      }
    }();
    if (start < int64_t{0}) {
      return "";
    } else {
      const auto end = xac_fn_end_loop(msg, start, al_len(msg));
      if (end > start) {
        return al_sub(msg, start, end);
      } else {
        return "";
      }
    }
  }
}

/// Print a single-line JSON error envelope with stage, kind, function name, exit code, and elapsed ms.
// effects: !io
[[nodiscard]] int64_t xac_emit_json_err_fn(std::string stage, std::string msg, std::string default_fn, int64_t rc, int64_t t0) {
  const auto core = xac_first_err_line(msg);
  const auto kind = al_if(al_equal(stage, "cli"), [&]() { return "cli_error"; }, [&]() { return xac_classify_err(core); });
  const auto efn = xac_extract_err_fn(core);
  const auto fn = al_if((al_len(efn) > int64_t{0}), [&]() { return efn; }, [&]() { return default_fn; });
  const auto ms = xac_format_ms((al_sys_time_ns() - t0));
  (void)(al_print(al_bytes_concat(al_list(
    "{\"ok\":false,\"stage\":",
    xac_json_str(stage),
    ",\"kind\":",
    xac_json_str(kind),
    ",\"fn\":",
    xac_json_str(fn),
    ",\"error\":",
    xac_json_str(core),
    ",\"rc\":",
    al_str(rc),
    ",\"ms\":",
    ms,
    "}"
  ))));
  return rc;
}

/// Emit a JSON error envelope without a default function name.
// effects: !io
[[nodiscard]] int64_t xac_emit_json_err(std::string stage, std::string msg, int64_t rc, int64_t t0) {
  return xac_emit_json_err_fn(stage, msg, "", rc, t0);
}

/// Report a CLI error as structured JSON when --json is set, or as a stderr message otherwise.
// effects: (!io !fs)
[[nodiscard]] int64_t xac_err_opts(XacOpts opts, std::string stage, std::string msg, int64_t rc, int64_t t0) {
  if (al_truthy(al_get(opts, "json"))) {
    return xac_emit_json_err(stage, msg, rc, t0);
  } else {
    (void)(xac_write_stderr(al_cat("xa_cli: error: ", msg, "\n")));
    return rc;
  }
}

/// Choose the best available failure message, preferring non-empty stderr, then stdout, then a fallback.
[[nodiscard]] std::string xac_pick_err_msg(std::string out, std::string err, std::string fallback) {
  const auto te = xac_trim(err);
  if (al_len(te) > int64_t{0}) {
    return err;
  } else {
    const auto to = xac_trim(out);
    if (al_len(to) > int64_t{0}) {
      return out;
    } else {
      return fallback;
    }
  }
}

/// Scan newline-separated output for the first line matching a Lean diagnostic needle (`: error:`, `: warning:`, `sorryAx`).
[[nodiscard]] AlVal xac_find_line_with(std::string s, int64_t pos, int64_t n, std::string needle) {
  if (pos >= n) {
    return nullptr;
  } else {
    const auto nl = xac_find_nl(s, pos, n);
    const auto line = xac_trim(al_sub(s, pos, nl));
    const auto nxt = al_if((nl < n), [&]() { return al_fx_add(nl, int64_t{1}); }, [&]() { return n; });
    if ((al_len(line) > int64_t{0}) && xac_str_contains_p(line, needle)) {
      return line;
    } else {
      return xac_find_line_with(s, nxt, n, needle);
    }
  }
}

/// Pick the actual Lean 4 error/warning diagnostic line ahead of informational `#print axioms` stdout lines.
[[nodiscard]] std::string xac_pick_lean_err_msg(std::string out, std::string err, std::string fallback) {
  const auto full = al_cat(err, "\n", out);
  return al_or(
    xac_find_line_with(full, int64_t{0}, al_len(full), ": error:"),
    [&]() -> AlVal {
      return al_or(
        xac_find_line_with(full, int64_t{0}, al_len(full), "error:"),
        [&]() -> AlVal {
          return al_or(
            xac_find_line_with(full, int64_t{0}, al_len(full), "sorryAx"),
            [&]() -> AlVal {
              return al_or(
                xac_find_line_with(full, int64_t{0}, al_len(full), ": warning:"),
                [&]() -> AlVal {
                  return xac_pick_err_msg(out, err, fallback);
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Format a nanosecond duration as milliseconds rounded to one decimal place.
[[nodiscard]] std::string xac_format_ms(int64_t dt_ns) {
  const auto safe_dt = ((dt_ns < int64_t{0}) ? int64_t{0} : dt_ns);
  const auto tenths = al_div((safe_dt + int64_t{50000}), int64_t{100000});
  const auto whole = al_div(tenths, int64_t{10});
  const auto frac = al_mod(tenths, int64_t{10});
  return al_cat(al_str(whole), ".", al_str(frac));
}

/// Tail-recursively parse unsigned base-10 ASCII digits in signed 61-bit fixnum range, returning nil on non-digits or overflow.
[[nodiscard]] AlVal xac_parse_uint_loop(std::string s, int64_t i, int64_t n, int64_t acc) {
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
        return xac_parse_uint_loop(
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

/// Parse a non-empty unsigned decimal integer string for numeric CLI flags and PIDs.
[[nodiscard]] AlVal xac_parse_uint(AlVal s) {
  if (al_is_null(s) || (!al_is_str(s))) {
    return nullptr;
  } else {
    const auto n = al_len(s);
    if (n == int64_t{0}) {
      return nullptr;
    } else {
      return xac_parse_uint_loop(s, int64_t{0}, n, int64_t{0});
    }
  }
}

/// Scan backward to find the last '/' separator in a path, or -1 if none.
[[nodiscard]] int64_t xac_last_slash(std::string s, int64_t i) {
  if (i < int64_t{0}) {
    return int64_t{-1};
  } else if (al_at(s, i) == int64_t{47}) {
    return i;
  } else {
    return xac_last_slash(s, al_fx_sub(i, int64_t{1}));
  }
}

/// Return the parent directory portion of a POSIX path.
[[nodiscard]] std::string xac_dirname(std::string path) {
  const auto n = al_len(path);
  const auto idx = xac_last_slash(path, al_fx_sub(n, int64_t{1}));
  if (idx < int64_t{0}) {
    return ".";
  } else if (idx == int64_t{0}) {
    return "/";
  } else {
    return al_sub(path, int64_t{0}, idx);
  }
}

/// Join a directory and filename with a single slash separator.
[[nodiscard]] std::string xac_path_join(std::string dir, std::string name) {
  const auto n = al_len(dir);
  if (n == int64_t{0}) {
    return name;
  } else if (al_at(dir, int64_t{-1}) == int64_t{47}) {
    return al_cat(dir, name);
  } else {
    return al_cat(dir, "/", name);
  }
}

/// Test whether a CLI token starts with '-', indicating an option flag.
[[nodiscard]] bool xac_starts_with_dash(std::string s) {
  return ((al_len(s) > int64_t{0}) && (al_at_c<0>(s) == int64_t{45}));
}

/// Probe sys-stat under xa-try, returning nil on I/O errors (e.g. EACCES, ELOOP) so CLI file checks emit diagnostics.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_try_stat(std::string path) {
  const auto r = al_try([=]() -> AlVal {
    return al_sys_stat(path);
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
    return al_at_c<1>(r);
  } else {
    return nullptr;
  }
}

/// Probe sys-lstat under xa-try, returning nil on I/O errors (e.g. EACCES, ELOOP) so symlink/path checks fail closed.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_try_lstat(std::string path) {
  const auto r = al_try([=]() -> AlVal {
    return sys_lstat(path);
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
    return al_at_c<1>(r);
  } else {
    return nullptr;
  }
}

/// Read a file under xa-try, returning `(cons t bytes)` or `(cons nil err-msg)` so CLI/JSON modes never backtrace on EACCES.
// effects: (!fs-ro !try)
[[nodiscard]] XacResult<AlVal> xac_try_read_file(std::string path) {
  const auto r = al_try([=]() -> AlVal {
    return al_read_file(path);
  });
  if (al_is_vec(r) && al_eq(al_at_c<0>(r), al_sym("ok"))) {
    return al_cons(true, al_at_c<1>(r));
  } else {
    return al_cons(nullptr, al_cat("cannot read file: ", path));
  }
}

/// Check via sys-stat that a path exists and is a regular file (S_IFREG).
// effects: (!fs-ro !try)
[[nodiscard]] bool xac_regular_file_p(std::string path) {
  const auto st = xac_try_stat(path);
  return ((!al_is_null(st)) &&
    (!(al_truthy(al_nth(int64_t{3}, st)))) &&
    ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768}));
}

/// Check via sys-stat that a non-directory path has at least one execute permission bit.
// effects: (!fs-ro !try)
[[nodiscard]] bool xac_executable_p(std::string path) {
  const auto st = xac_try_stat(path);
  return ((!al_is_null(st)) &&
    (!(al_truthy(al_nth(int64_t{3}, st)))) &&
    (!((al_nth(int64_t{2}, st) & int64_t{73}) == int64_t{0})));
}

/// Return a file's byte length from sys-stat, or 0 if stat fails.
// effects: (!fs-ro !try)
[[nodiscard]] int64_t xac_file_size(std::string path) {
  return al_list_head_or(xac_try_stat(path), int64_t{0});
}

/// Check whether a path is non-empty and starts with '/'.
[[nodiscard]] bool xac_abs_path_p(AlVal p) {
  return ((!al_is_null(p)) && (al_len(p) > int64_t{0}) && (al_at_c<0>(p) == int64_t{47}));
}

/// Check via a precomputed sys-stat tuple whether a path is a regular file (S_IFREG).
// local
[[nodiscard]] bool xac_stat_regular_p(AlVal st) {
  return ((!al_is_null(st)) &&
    (!(al_truthy(al_nth(int64_t{3}, st)))) &&
    ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768}));
}

/// Check via a precomputed sys-stat tuple whether a path is an executable regular file (S_IFREG + x-bit).
// local
[[nodiscard]] bool xac_stat_regular_exec_p(AlVal st) {
  return ((!al_is_null(st)) &&
    (!(al_truthy(al_nth(int64_t{3}, st)))) &&
    al_truthy([&]() -> AlVal {
      const auto mode = al_nth(int64_t{2}, st);
      return (((mode & int64_t{61440}) == int64_t{32768}) && (!((mode & int64_t{73}) == int64_t{0})));
    }()));
}

/// Check via a single sys-stat that a path exists, is a regular file (S_IFREG), and has an execute bit.
// effects: (!fs-ro !try)
[[nodiscard]] bool xac_regular_exec_p(std::string path) {
  return xac_stat_regular_exec_p(xac_try_stat(path));
}

/// Return (path . stat-tuple) for the first absolute, regular, executable path from a candidate list, or nil.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_probe_exec_st(XacStrList paths) {
  if (al_list_empty(paths)) {
    return nullptr;
  } else {
    const auto p = al_head(paths);
    if (xac_abs_path_p(p)) {
      const auto st = xac_try_stat(p);
      if (xac_stat_regular_exec_p(st)) {
        return al_cons(p, st);
      } else {
        return xac_probe_exec_st(al_tail(paths));
      }
    } else {
      return xac_probe_exec_st(al_tail(paths));
    }
  }
}

/// Return the first absolute, regular, executable path from a candidate list.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_probe_exec(XacStrList paths) {
  const auto hit = xac_probe_exec_st(paths);
  if (al_is_null(hit)) {
    return nullptr;
  } else {
    return al_head(hit);
  }
}

/// Security: only absolute $PATH entries without "."/".." segments are searched (never `command -v`, which in bash's
/// POSIX mode turns an empty or "." entry into "$PWD/./tool"), so a CWD-relative or repo-planted tool is never run.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_which(std::string name) {
  const auto ex = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "set -f; unset -f printf test 2>/dev/null; case \"$1\" in ''|*/*) exit 1;; esac; IFS=:; for _d in $PATH; do case \"$_d\" in /*) ;; *) continue;; esac; case \"$_d/\" in */./*|*/../*) continue;; esac; _p=\"$_d/$1\"; if [ -f \"$_p\" ] && [ -x \"$_p\" ]; then printf %s \"$_p\"; exit 0; fi; done; exit 1",
    "_",
    name
  ), "");
  const auto rc = al_nth(int64_t{0}, ex);
  const auto out = xac_trim(al_nth(int64_t{1}, ex));
  if ((rc == int64_t{0}) && xac_abs_path_p(out) && xac_executable_p(out)) {
    return out;
  } else {
    return nullptr;
  }
}

/// POSIX shell trust predicates for tool discovery (the lib/sh.aln policy): same-named shell functions are unset
/// and external tools run with PATH pinned; upg_ok/chk/anc_ok vet ownership and writability of every ancestor up to /,
/// chk_hit vets a hit and its readlink -f target, and path_hit prints the first vetted absolute-$PATH match.
[[nodiscard]] std::string xac_sh_trust_fns() {
  return "set -f; unset -f ls id getent readlink printf test 2>/dev/null; upg_ok() { u=$(PATH=/usr/bin:/bin id -un 2>/dev/null) || return 1; [ \"$1\" = \"$u\" ] || return 1; ent=$(PATH=/usr/bin:/bin getent group \"$1\" 2>/dev/null) || return 1; mem=\"${ent##*:}\"; [ -z \"$mem\" ] || [ \"$mem\" = \"$u\" ]; }; chk() { [ -O \"$1\" ] || return 1; m=$(PATH=/usr/bin:/bin ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ?\?\?\?\?\?\?\?w*) return 1;; ?\?\?\?\?w*) set -- \"$1\" $m; upg_ok \"$5\" || return 1;; esac; return 0; }; anc_ok() { d=\"$1\"; while :; do m=$(PATH=/usr/bin:/bin ls -ldL -- \"$d\" 2>/dev/null) || return 1; case \"$m\" in ?\?\?\?\?\?\?\?w[tT]*) ;; ?\?\?\?\?\?\?\?w*) return 1;; ?\?\?\?\?w*) set -- \"$d\" $m; upg_ok \"$5\" || return 1; d=\"$1\";; esac; [ \"$d\" = / ] && return 0; n=\"${d%/*}\"; [ -n \"$n\" ] || n=/; d=\"$n\"; done; }; no_ww() { m=$(PATH=/usr/bin:/bin ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ?\?\?\?\?\?\?\?w*) return 1;; esac; return 0; }; under_home() { case \"$HOME\" in /*) ;; *) return 1;; esac; h=\"$HOME\"; while [ \"${#h}\" -gt 1 ]; do case \"$h\" in */) h=\"${h%/}\";; *) break;; esac; done; [ \"$h\" != \"/\" ] || return 1; case \"$1\" in \"$h\"|\"$h\"/*) return 0;; esac; rh=$(PATH=/usr/bin:/bin readlink -f -- \"$h\" 2>/dev/null || true); rp=$(PATH=/usr/bin:/bin readlink -f -- \"$1\" 2>/dev/null || true); if [ -n \"$rh\" ] && [ \"$rh\" != \"/\" ] && [ -n \"$rp\" ]; then case \"$rp\" in \"$rh\"|\"$rh\"/*) return 0;; esac; fi; return 1; }; chk_hit() { [ -f \"$1\" ] && [ -x \"$1\" ] || return 1; hd=\"${1%/*}\"; [ -n \"$hd\" ] || hd=\"/\"; no_ww \"$hd\" && no_ww \"$1\" && anc_ok \"$hd\" || return 1; rp=$(PATH=/usr/bin:/bin readlink -f -- \"$1\" 2>/dev/null) || return 1; [ -n \"$rp\" ] || return 1; rhd=\"${rp%/*}\"; [ -n \"$rhd\" ] || rhd=\"/\"; no_ww \"$rhd\" && no_ww \"$rp\" && anc_ok \"$rhd\" || return 1; if under_home \"$1\"; then chk \"$hd\" && chk \"$1\" || return 1; fi; if under_home \"$rp\"; then chk \"$rhd\" && chk \"$rp\" || return 1; fi; return 0; }; path_hit() ( _ifs=\"$IFS\"; IFS=:; set -f; for _d in $PATH; do IFS=\"$_ifs\"; case \"$_d\" in /*) ;; *) continue;; esac; case \"$_d/\" in */./*|*/../*) continue;; esac; _p=\"$_d/$1\"; if [ -f \"$_p\" ] && [ -x \"$_p\" ] && chk_hit \"$_p\"; then printf '%s' \"$_p\"; exit 0; fi; done; exit 1 )";
}

/// Strip trailing '/' characters from a non-root path so lstat inspects the link itself.
[[nodiscard]] std::string xac_strip_trailing_slashes_loop(std::string p, int64_t hi) {
  if ((hi > int64_t{1}) && (al_at(p, al_fx_sub(hi, int64_t{1})) == int64_t{47})) {
    return xac_strip_trailing_slashes_loop(p, al_fx_sub(hi, int64_t{1}));
  } else {
    return al_sub(p, int64_t{0}, hi);
  }
}

/// Return path with any redundant trailing slashes removed while preserving root "/".
[[nodiscard]] std::string xac_strip_trailing_slashes(std::string p) {
  const auto n = al_len(p);
  if (n <= int64_t{1}) {
    return p;
  } else {
    return xac_strip_trailing_slashes_loop(p, n);
  }
}

/// Check via sys-lstat whether a path entry itself is a symbolic link (S_IFLNK = 0120000).
// effects: (!fs-ro !try)
[[nodiscard]] bool xac_lstat_symlink_p(std::string p) {
  const auto st = xac_try_lstat(p);
  return ((!al_is_null(st)) && ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{40960}));
}

/// Check via sys-lstat whether a path entry itself is a non-symlink regular file (S_IFREG = 0100000).
// effects: (!fs-ro !try)
[[nodiscard]] bool xac_lstat_regular_p(std::string p) {
  const auto st = xac_try_lstat(p);
  return ((!al_is_null(st)) && ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768}));
}

/// Tail-recursively split a path string on '/' into non-empty path segments.
[[nodiscard]] XacStrList xac_split_path_segs_loop(std::string s, int64_t i, int64_t n, int64_t start, XacStrList acc) {
  if (i >= n) {
    return al_reverse(al_if((i > start), [&]() { return al_cons(al_sub(s, start, i), acc); }, [&]() { return acc; }));
  } else if (al_at(s, i) == int64_t{47}) {
    const auto acc2 = al_if((i > start), [&]() { return al_cons(al_sub(s, start, i), acc); }, [&]() { return acc; });
    return xac_split_path_segs_loop(s, al_fx_add(i, int64_t{1}), n, al_fx_add(i, int64_t{1}), acc2);
  } else {
    return xac_split_path_segs_loop(s, al_fx_add(i, int64_t{1}), n, start, acc);
  }
}

/// Split a POSIX path into its non-empty '/' delimited segments.
[[nodiscard]] XacStrList xac_split_path_segs(std::string s) {
  return xac_split_path_segs_loop(s, int64_t{0}, al_len(s), int64_t{0}, {});
}

/// Pop the last component of a canonical absolute path, clamping at root "/".
[[nodiscard]] std::string xac_path_parent(std::string cur) {
  const auto n = al_len(cur);
  if (n <= int64_t{1}) {
    return "/";
  } else {
    const auto idx = xac_last_slash(cur, al_fx_sub(n, int64_t{1}));
    if (idx <= int64_t{0}) {
      return "/";
    } else {
      return al_sub(cur, int64_t{0}, idx);
    }
  }
}

/// Walk canonical path segments via sys-lstat and sys-readlink (capped at 40 hops), matching readlink -f or -m.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_realpath_loop(std::string cur, XacStrList segs, int64_t hops, bool allow_missing, bool trail) {
  if (hops > int64_t{40}) {
    return nullptr;
  } else if (al_list_empty(segs)) {
    if ((!allow_missing) && trail && (!(al_equal(cur, "/")))) {
      const auto st = xac_try_lstat(cur);
      if ((!al_is_null(st)) && al_is_null(al_nth(int64_t{3}, st))) {
        return nullptr;
      } else {
        return cur;
      }
    } else {
      return cur;
    }
  } else {
    const auto seg = al_head(segs);
    const auto rem = al_tail(segs);
    if (al_equal(seg, "") || al_equal(seg, ".")) {
      return xac_realpath_loop(cur, rem, hops, allow_missing, trail);
    } else if (al_equal(seg, "..")) {
      return xac_realpath_loop(xac_path_parent(cur), rem, hops, allow_missing, trail);
    } else {
      const auto next_p = al_if(al_equal(cur, "/"), [&]() { return al_cat("/", seg); }, [&]() { return al_cat(cur, "/", seg); });
      const auto st = xac_try_lstat(next_p);
      if ((!al_is_null(st)) && ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{40960})) {
        const auto target = sys_readlink(next_p);
        if (al_is_null(target) || (al_len(target) == int64_t{0}) || xac_has_bad_ctrl_p(target)) {
          return nullptr;
        } else {
          const auto ttrail = ((al_len(target) > int64_t{1}) && (al_at(target, int64_t{-1}) == int64_t{47}));
          const auto tsegs = xac_split_path_segs(target);
          const auto ntrail = al_if(al_list_empty(rem), [&]() { return al_or(trail, [&]() -> AlVal { return ttrail; }); }, [&]() { return trail; });
          const auto base = al_if(xac_abs_path_p(target), [&]() { return "/"; }, [&]() { return cur; });
          return xac_realpath_loop(
            base,
            al_append(tsegs, rem),
            al_fx_add(hops, int64_t{1}),
            allow_missing,
            al_truthy(ntrail)
          );
        }
      } else if (allow_missing) {
        return xac_realpath_loop(next_p, rem, hops, true, trail);
      } else if (al_list_empty(rem)) {
        return xac_realpath_loop(next_p, {}, hops, false, trail);
      } else if ((!al_is_null(st)) && (!(al_is_null(al_nth(int64_t{3}, st))))) {
        return xac_realpath_loop(next_p, rem, hops, false, trail);
      } else {
        return nullptr;
      }
    }
  }
}

/// Canonicalize path using native syscalls without forking; allow-missing selects readlink -m vs -f rules.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_realpath_core(AlVal path, bool allow_missing) {
  if (al_is_null(path) || (al_len(path) == int64_t{0}) || xac_has_bad_ctrl_p(path)) {
    return nullptr;
  } else {
    const auto trail = ((al_len(path) > int64_t{1}) && (al_at(path, int64_t{-1}) == int64_t{47}));
    const auto abs_p = [&]() -> AlVal {
      if (xac_abs_path_p(path)) {
        return path;
      } else {
        const auto cwd = xac_current_dir();
        if (al_is_null(cwd)) {
          return nullptr;
        } else {
          return xac_path_join(cwd, path);
        }
      }
    }();
    if (al_is_null(abs_p)) {
      return nullptr;
    } else {
      return xac_realpath_loop(
        "/",
        xac_split_path_segs(abs_p),
        int64_t{0},
        allow_missing,
        al_truthy(trail)
      );
    }
  }
}

/// Canonical absolute path of PATH (symlinks resolved, matching readlink -f) or nil.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_realpath(AlVal path) {
  return xac_realpath_core(path, false);
}

/// Canonical absolute path of PATH allowing missing components (matching readlink -m) or nil.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_realpath_missing(AlVal path) {
  return xac_realpath_core(path, true);
}

/// Directory of the running binary, read from /proc/self/exe without forking (Linux, never argv[0]/CWD); without
/// /proc (macOS) an absolute argv[0], or a relative one containing '/' (`build/alien`) canonicalized against the CWD.
// effects: (!fs-ro !try)
[[nodiscard]] std::string xac_real_self_dir(std::string argv0) {
  const auto out = sys_readlink("/proc/self/exe");
  if ((!al_is_null(out)) && (al_len(out) > int64_t{1}) && xac_abs_path_p(out)) {
    return xac_dirname(out);
  } else if (xac_abs_path_p(argv0)) {
    return xac_dirname(argv0);
  } else if ((al_len(argv0) > int64_t{0}) && (al_string_find(argv0, "/", int64_t{0}) >= int64_t{0})) {
    const auto rp = xac_realpath(argv0);
    if (al_is_str(rp) && xac_abs_path_p(rp)) {
      return xac_dirname(rp);
    } else {
      return "";
    }
  } else {
    return "";
  }
}

/// Zero-fork macOS host probe for the BSD userland and Apple OS symlink rules: no /proc and the SystemVersion.plist
/// every macOS install ships is a regular file, so every Linux code path stays unchanged.
// effects: (!fs-ro !try)
[[nodiscard]] bool xac_host_is_macos_p() {
  return (al_is_null(xac_try_lstat("/proc/self")) &&
    xac_regular_file_p("/System/Library/CoreServices/SystemVersion.plist"));
}

/// Physical directory ("/private/tmp" or "/private/var") behind the two root-owned Apple OS symlinks /tmp and /var
/// on a macOS host, or nil for every other path, link target or host (which the symlink guards keep refusing).
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_apple_os_symlink_target(std::string p) {
  if ((al_equal(p, "/tmp") || al_equal(p, "/var")) && xac_host_is_macos_p()) {
    const auto r = al_try([=]() -> AlVal {
      return sys_readlink(p);
    });
    const auto tg = al_if(al_eq(al_at_c<0>(r), al_sym("ok")), [&]() { return al_at_c<1>(r); }, [&]() { return nullptr; });
    const auto phys = al_cat("/private", p);
    if (al_is_str(tg) &&
      (al_equal(tg, al_cat("private", p)) || al_equal(tg, phys)) &&
      (!xac_lstat_symlink_p("/private")) &&
      (!xac_lstat_symlink_p(phys)) &&
      al_truthy(xac_dir_p(phys))) {
      return phys;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// POSIX shell prelude for macOS-reachable scripts (GNU coreutils on Linux, BSD userland on macOS): `st FMT ARGS`
/// runs GNU `stat -c FMT` or the BSD `stat -f` translation (%a %h %Y %Z %s %f %A), `cm_d` applies a directory mode
/// clearing setgid (GNU 5-digit form), `mv_t` replaces a non-directory (`mv -fT` / `mv -fh`), `cp_mode` copies a
/// mode (`chmod --reference`), `os_lnk` admits only the Apple /tmp and /var root symlinks, `sha256_` hashes stdin.
[[nodiscard]] std::string xac_sh_portable_fns() {
  return "xp_bsd() { [ ! -e /proc/self ] && [ -f /System/Library/CoreServices/SystemVersion.plist ]; }; st() { _sf=$1; shift; if ! xp_bsd; then stat -c \"$_sf\" \"$@\"; return; fi; _so=; _sa=0; while [ -n \"$_sf\" ]; do case $_sf in %a*) _so=\"$_so@%Mp%Lp\"; _sa=1;; %h*) _so=\"$_so%l\";; %Y*) _so=\"$_so%m\";; %Z*) _so=\"$_so%c\";; %s*) _so=\"$_so%z\";; %f*) _so=\"$_so%Xp\";; %A*) _so=\"$_so%Sp\";; %?*) _so=\"$_so${_sf%\"${_sf#?\?}\"}\";; *) _so=\"$_so${_sf%\"${_sf#?}\"}\"; _sf=${_sf#?}; continue;; esac; _sf=${_sf#?\?}; done; if [ \"$_sa\" = 0 ]; then stat -f \"$_so\" \"$@\"; return; fi; _sr=$(stat -f \"$_so\" \"$@\") || return 1; printf '%s\\n' \"$_sr\" | sed 's/@0*\\([0-7]\\)/\\1/g'; }; cm_d() { chmod -- \"0$1\" \"$2\" 2>/dev/null || chmod -- \"$1\" \"$2\"; }; mv_t() { if xp_bsd; then if [ -d \"$2\" ] && [ ! -L \"$2\" ]; then return 1; fi; mv -fh -- \"$1\" \"$2\"; else mv -fT -- \"$1\" \"$2\"; fi; }; cp_mode() { if xp_bsd; then _cm=$(stat -f %Mp%Lp -- \"$1\") && chmod -- \"$_cm\" \"$2\"; else chmod --reference=\"$1\" -- \"$2\"; fi; }; os_lnk() { case $1 in /tmp|/var) ;; *) return 1;; esac; xp_bsd || return 1; _ot=$(readlink -- \"$1\" 2>/dev/null) || return 1; case $_ot in \"private$1\"|\"/private$1\") ;; *) return 1;; esac; [ ! -L /private ] && [ -d \"/private$1\" ] && [ ! -L \"/private$1\" ]; }; sha256_() { if xp_bsd; then shasum -a 256; else sha256sum; fi; }; ";
}

/// Join a candidate binary name onto dir only when dir is an absolute path.
[[nodiscard]] std::string xac_abs_join(std::string dir, std::string name) {
  if (xac_abs_path_p(dir)) {
    return xac_path_join(dir, name);
  } else {
    return "";
  }
}

/// Tail-recursively join candidate tool binary names onto an absolute directory path.
[[nodiscard]] XacStrList xac_join_all_loop(std::string dir, XacStrList names, XacStrList acc) {
  if (al_list_empty(names)) {
    return al_reverse(acc);
  } else {
    return xac_join_all_loop(dir, al_tail(names), al_cons(xac_abs_join(dir, al_head(names)), acc));
  }
}

/// NOTE: the "self-dir" parameter threaded through the CLI is really argv[0]; the
/// real directory of the running binary is computed lazily via /proc/$PPID/exe.
/// Map candidate tool binary names onto an absolute directory path for sibling probing.
[[nodiscard]] XacStrList xac_join_all(std::string dir, XacStrList names) {
  return xac_join_all_loop(dir, names, {});
}

/// The real executable (kernel view, symlinks resolved) is always consulted first;
/// argv0 is only a fallback when /proc is unavailable.  Never trust a dir next to a symlink.
/// Returns (path . stat-tuple-or-nil), or nil if no tool is found.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_find_tool_st(std::string argv0, XacStrList names) {
  const auto d = xac_real_self_dir(argv0);
  const auto hit = xac_probe_exec_st(xac_join_all(d, names));
  if (!al_is_null(hit)) {
    return hit;
  } else {
    const auto w = xac_which_first(names);
    if (al_is_null(w)) {
      return nullptr;
    } else {
      return al_cons(w, nullptr);
    }
  }
}

/// Resolve a sibling tool next to the running binary or via trusted PATH lookup.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_find_tool(std::string argv0, XacStrList names) {
  const auto hit = xac_find_tool_st(argv0, names);
  if (al_is_null(hit)) {
    return nullptr;
  } else {
    return al_head(hit);
  }
}

/// Resolve the first candidate tool name available via trusted absolute PATH lookup.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_which_first(XacStrList names) {
  if (al_list_empty(names)) {
    return nullptr;
  } else {
    const auto hit = xac_which(al_head(names));
    if (!al_is_null(hit)) {
      return hit;
    } else {
      return xac_which_first(al_tail(names));
    }
  }
}

/// Read $TMPDIR without forking via /proc/self/environ, defaulting to /tmp when unset or empty.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::string xac_tmp_base() {
  const auto td = xac_getenv("TMPDIR");
  if (al_is_str(td) && (al_len(td) > int64_t{0})) {
    return td;
  } else {
    return "/tmp";
  }
}

/// Create a mode-0700 private temporary directory under $TMPDIR or /tmp using a single mktemp exec when possible.
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<std::string> xac_mktemp_dir(std::string pfx) {
  const auto template_ = xac_path_join(xac_tmp_base(), al_cat(pfx, ".XXXXXX"));
  const auto ex = al_sys_exec(al_list("mktemp", "-d", "--", template_), "");
  const auto rc = al_nth(int64_t{0}, ex);
  const auto out = xac_trim(al_nth(int64_t{1}, ex));
  if ((rc == int64_t{0}) && (al_len(out) > int64_t{0})) {
    const auto st = xac_try_lstat(out);
    if ((!al_is_null(st)) && ((al_nth(int64_t{2}, st) & int64_t{4095}) == int64_t{448})) {
      return al_cons(true, out);
    } else {
      const auto ch0 = al_sys_exec(al_list("chmod", "--", "00700", out), "");
      const auto ch = al_if((al_nth(int64_t{0}, ch0) == int64_t{0}), [&]() { return ch0; }, [&]() { return al_sys_exec(al_list("chmod", "--", "0700", out), ""); });
      if (al_nth(int64_t{0}, ch) == int64_t{0}) {
        return al_cons(true, out);
      } else {
        (void)(xac_rm_temp_dir(out));
        return al_cons(nullptr, "failed to create private temporary directory");
      }
    }
  } else {
    return al_cons(nullptr, "failed to create private temporary directory");
  }
}

/// Recursively delete a temporary directory created by the CLI.
// effects: !exec
[[nodiscard]] AlVal xac_rm_temp_dir(AlVal dir) {
  if ((!al_is_null(dir)) && (al_len(dir) > int64_t{0})) {
    (void)(al_sys_exec(al_list("/bin/rm", "-rf", "--", dir), ""));
    return nullptr;
  } else {
    return nullptr;
  }
}

/// Return true when every byte of s is an ASCII hex digit or '-'.
// local
[[nodiscard]] bool xac_uuid_chars_p(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto c = al_at(s, i);
    if (((c >= int64_t{48}) && (c <= int64_t{57})) ||
      ((c >= int64_t{97}) && (c <= int64_t{102})) ||
      ((c >= int64_t{65}) && (c <= int64_t{70})) ||
      (c == int64_t{45})) {
      return xac_uuid_chars_p(s, al_fx_add(i, int64_t{1}), n);
    } else {
      return false;
    }
  }
}

/// Read a 36-byte kernel CSPRNG UUID from /proc/sys/kernel/random/uuid without forking, or nil if unavailable.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_read_proc_uuid() {
  const auto r = al_try([=]() -> AlVal {
    return al_read_file("/proc/sys/kernel/random/uuid");
  });
  if (!(al_eq(al_at_c<0>(r), al_sym("ok")))) {
    return nullptr;
  } else {
    const auto s = xac_trim(al_at_c<1>(r));
    const auto n = al_len(s);
    if ((n >= int64_t{36}) && (n <= int64_t{64}) && xac_uuid_chars_p(s, int64_t{0}, n)) {
      return s;
    } else {
      return nullptr;
    }
  }
}

/// Read the effective UID from procfs, or return nil if it cannot be established without a fork.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_proc_euid() {
  const auto r = al_try([=]() -> AlVal {
    return al_read_file("/proc/self/status");
  });
  if (!(al_eq(al_at_c<0>(r), al_sym("ok")))) {
    return nullptr;
  } else {
    const auto txt = al_at_c<1>(r);
    const auto n = al_len(txt);
    const auto pos = al_string_find(txt, "\nUid:\t", int64_t{0});
    if (pos < int64_t{0}) {
      return nullptr;
    } else {
      const auto p0 = al_fx_add(pos, int64_t{6});
      const auto t1 = al_bytes_find_byte(txt, p0, int64_t{9});
      if ((t1 < int64_t{0}) || (al_fx_add(t1, int64_t{1}) >= n)) {
        return nullptr;
      } else {
        const auto p1 = al_fx_add(t1, int64_t{1});
        const auto t2 = al_bytes_find_byte(txt, p1, int64_t{9});
        const auto euid = al_if((t2 > p1), [&]() { return al_sub(txt, p1, t2); }, [&]() { return ""; });
        if ((al_len(euid) > int64_t{0}) && al_truthy(xac_all_digits_p(euid))) {
          return euid;
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Restrict the pre-created staging-file path to callers proven not to be root.
// local
// effects: (!fs-ro !try)
[[nodiscard]] bool xac_proc_euid_nonzero_p() {
  const auto euid = xac_proc_euid();
  return (al_truthy(euid) && (!(al_equal(euid, "0"))));
}

/// Check whether Linux kernel fs.protected_symlinks is enabled ("1") via /proc without forking.
// local
// effects: (!fs-ro !try)
[[nodiscard]] bool xac_protected_symlinks_p() {
  const auto r = al_try([=]() -> AlVal {
    return al_read_file("/proc/sys/fs/protected_symlinks");
  });
  return (al_eq(al_at_c<0>(r), al_sym("ok")) && al_equal(xac_trim(al_at_c<1>(r)), "1"));
}

/// Verify dir is safe for a pre-created mode-0600 CSPRNG staging file without a staging subdirectory:
/// standard root-owned sticky temp dirs (/tmp, /var/tmp, /dev/shm) verified via lstat (non-symlink + sticky bit)
/// under a non-root EUID with kernel protected_symlinks enabled, or a non-group/world-writable dir under a non-root EUID.
// local
// effects: (!fs-ro !try)
[[nodiscard]] bool xac_staging_dir_safe_for_file_p(std::string dir) {
  if (al_equal(dir, "/tmp") || al_equal(dir, "/var/tmp") || al_equal(dir, "/dev/shm")) {
    const auto st = xac_try_lstat(dir);
    return ((!al_is_null(st)) &&
      (!(al_is_null(al_nth(int64_t{3}, st)))) &&
      al_truthy([&]() -> AlVal {
        const auto mode = al_nth(int64_t{2}, st);
        return (((mode & int64_t{61440}) == int64_t{16384}) &&
          (!((mode & int64_t{512}) == int64_t{0})) &&
          xac_proc_euid_nonzero_p() &&
          xac_protected_symlinks_p());
      }()));
  } else {
    const auto st = xac_try_stat(dir);
    return ((!al_is_null(st)) &&
      (!(al_is_null(al_nth(int64_t{3}, st)))) &&
      al_truthy([&]() -> AlVal {
        const auto mode = al_nth(int64_t{2}, st);
        return (((mode & int64_t{61440}) == int64_t{16384}) &&
          ((mode & int64_t{18}) == int64_t{0}) &&
          xac_proc_euid_nonzero_p());
      }()));
  }
}

/// Write a private mode-0600 staging file with a kernel CSPRNG name, or return nil for directory staging.
// local
// effects: (!fs !try)
[[nodiscard]] AlVal xac_alloc_staging_file(std::string dir, std::string body) {
  if ((al_len(dir) == int64_t{0}) || (!xac_staging_dir_safe_for_file_p(dir))) {
    return nullptr;
  } else {
    const auto uuid = xac_read_proc_uuid();
    if (al_is_null(uuid)) {
      return nullptr;
    } else {
      const auto path = xac_path_join(dir, al_cat(".alien-build.", uuid));
      if (!al_is_null(xac_try_lstat(path))) {
        return nullptr;
      } else {
        const auto w = al_try([=]() -> AlVal {
          return bytes_write_file(body, path, int64_t{384});
        });
        if (!(al_eq(al_at_c<0>(w), al_sym("ok")))) {
          const auto st_fail = xac_try_lstat(path);
          if ((!al_is_null(st_fail)) &&
            al_is_null(al_nth(int64_t{3}, st_fail)) &&
            ((al_nth(int64_t{2}, st_fail) & int64_t{61440}) == int64_t{32768})) {
            (void)(al_try([=]() -> AlVal {
              return al_sys_unlink(path);
            }));
            return nullptr;
          } else {
            return nullptr;
          }
        } else {
          const auto st = xac_try_lstat(path);
          if ((!al_is_null(st)) &&
            al_is_null(al_nth(int64_t{3}, st)) &&
            ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768}) &&
            (al_nth(int64_t{0}, st) == al_len(body)) &&
            ((al_nth(int64_t{2}, st) & int64_t{511}) == int64_t{384})) {
            return al_cons(al_sym("file"), path);
          } else {
            if ((!al_is_null(st)) &&
              al_is_null(al_nth(int64_t{3}, st)) &&
              ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768})) {
              (void)(al_try([=]() -> AlVal {
                return al_sys_unlink(path);
              }));
              (void)(nullptr);
            }
            return nullptr;
          }
        }
      }
    }
  }
}

/// An explicit tool path without a slash is taken relative to the CWD ("./name"): the
/// runtime never execs a bare name from the CWD, so make the intent explicit.
[[nodiscard]] AlVal xac_explicit_path(AlVal p) {
  if (al_is_null(p) ||
    (al_len(p) == int64_t{0}) ||
    (xac_last_slash(p, al_fx_sub(al_len(p), int64_t{1})) >= int64_t{0})) {
    return p;
  } else {
    return al_cat("./", p);
  }
}

/// Verify via kernel eaccess (test -x) that the current user can execute path, respecting noexec mounts and POSIX ACLs.
// effects: (!fs-ro !exec !try)
[[nodiscard]] bool xac_exec_ok_p(std::string path) {
  const auto st = xac_try_stat(path);
  if (al_is_null(st) ||
    al_truthy(al_nth(int64_t{3}, st)) ||
    (!((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768})) ||
    ((al_nth(int64_t{2}, st) & int64_t{73}) == int64_t{0})) {
    return false;
  } else {
    const auto rc = al_nth(int64_t{0}, al_sys_exec(al_list("test", "-x", path), ""));
    if (rc == int64_t{127}) {
      return (al_nth(int64_t{0}, al_sys_exec(al_list("/bin/sh", "-c", "[ -x \"$1\" ]", "_", path), "")) == int64_t{0});
    } else {
      return (rc == int64_t{0});
    }
  }
}

/// Resolve a helper tool binary from an explicit CLI override, sibling executable dir, or trusted PATH.
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<std::string> xac_resolve_tool(XacOpts opts, std::string key, std::string self_dir, XacStrList names, std::string label, std::string flag) {
  const auto explicit_ = xac_explicit_path(al_get(opts, key));
  if (!al_is_null(explicit_)) {
    if (al_len(explicit_) == int64_t{0}) {
      return al_cons(nullptr, al_cat(label, " binary path cannot be empty"));
    } else {
      const auto st = xac_try_stat(explicit_);
      if (!xac_stat_regular_p(st)) {
        return al_cons(nullptr, al_cat(label, " binary not found: ", explicit_));
      } else if (!(xac_stat_regular_exec_p(st) && xac_exec_ok_p(explicit_))) {
        return al_cons(nullptr, al_cat(label, " binary is not executable: ", explicit_));
      } else {
        return al_cons(true, explicit_);
      }
    }
  } else {
    const auto hit = xac_find_tool(self_dir, names);
    if (!al_is_null(hit)) {
      return al_cons(true, hit);
    } else {
      return al_cons(nullptr, al_cat("no native ", al_head(names), " found (pass ", flag, " <path> or run 'make all')"));
    }
  }
}

/// Resolve the native Alien compiler binary along with its cached stat tuple (when probed), avoiding redundant stats.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<AlVal> xac_resolve_compiler_st(XacOpts opts, std::string self_dir) {
  const auto explicit_ = xac_explicit_path(al_get(opts, "compiler"));
  if (!al_is_null(explicit_)) {
    if (al_len(explicit_) == int64_t{0}) {
      return al_cons(nullptr, "compiler binary path cannot be empty");
    } else {
      const auto st = xac_try_stat(explicit_);
      if (!xac_stat_regular_p(st)) {
        return al_cons(nullptr, al_cat("compiler binary not found: ", explicit_));
      } else if (!(xac_stat_regular_exec_p(st) && xac_exec_ok_p(explicit_))) {
        return al_cons(nullptr, al_cat("compiler binary is not executable: ", explicit_));
      } else {
        return al_cons(true, al_cons(explicit_, st));
      }
    }
  } else {
    const auto hit = xac_find_tool_st(self_dir, XacStrList{"alien-compiler", "xa_stage2"});
    if (!al_is_null(hit)) {
      return al_cons(true, hit);
    } else {
      return al_cons(nullptr, "no native compiler found (pass --compiler <path> or run 'make all')");
    }
  }
}

/// Resolve the native Alien compiler binary (alien-compiler or xa_stage2) from --compiler, sibling dir, or PATH.
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<std::string> xac_resolve_compiler(XacOpts opts, std::string self_dir) {
  const auto r = xac_resolve_compiler_st(opts, self_dir);
  if (al_truthy(al_head(r))) {
    return al_cons(true, al_head(al_tail(r)));
  } else {
    return r;
  }
}

/// Resolve the native incremental XAO linker binary (alien-link or xa_xao_linker).
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<std::string> xac_resolve_xao_linker(XacOpts opts, std::string self_dir) {
  return xac_resolve_tool(
    opts,
    "xao-linker",
    self_dir,
    XacStrList{"alien-link", "xa_xao_linker"},
    "xao linker",
    "--xao-linker"
  );
}

/// Resolve the native E-Graph optimizer binary (alien-opt).
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<std::string> xac_resolve_opt_bin(XacOpts opts, std::string self_dir) {
  return xac_resolve_tool(
    opts,
    "opt-bin",
    self_dir,
    XacStrList{"alien-opt"},
    "optimizer",
    "--opt-bin"
  );
}

/// Resolve the native Lean 4 extractor binary (alien-lean).
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<std::string> xac_resolve_lean_bin(XacOpts opts, std::string self_dir) {
  return xac_resolve_tool(
    opts,
    "lean-bin",
    self_dir,
    XacStrList{"alien-lean"},
    "lean extractor",
    "--lean-bin"
  );
}

/// Resolve the native zero-dependency certifying verifier binary (alien-verify).
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<std::string> xac_resolve_verify_bin(XacOpts opts, std::string self_dir) {
  return xac_resolve_tool(
    opts,
    "verify-bin",
    self_dir,
    XacStrList{"alien-verify"},
    "native verifier",
    "--verify-bin"
  );
}

/// Resolve the native Alien source renderer binary (alien-render).
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<std::string> xac_resolve_render_bin(XacOpts opts, std::string self_dir) {
  return xac_resolve_tool(
    opts,
    "render-bin",
    self_dir,
    XacStrList{"alien-render"},
    "render",
    "--render-bin"
  );
}

/// Resolve the native Alien formatter binary (alien-fmt).
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<std::string> xac_resolve_fmt_bin(XacOpts opts, std::string self_dir) {
  return xac_resolve_tool(
    opts,
    "fmt-bin",
    self_dir,
    XacStrList{"alien-fmt"},
    "formatter",
    "--fmt-bin"
  );
}

/// Resolve the native AIR/MIR verifier binary (alien-ir-verify).
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<std::string> xac_resolve_ir_verify_bin(XacOpts opts, std::string self_dir) {
  return xac_resolve_tool(
    opts,
    "ir-verify-bin",
    self_dir,
    XacStrList{"alien-ir-verify"},
    "ir verifier",
    "--ir-verify-bin"
  );
}

/// Reverse-append a reversed prefix list onto a tail list in O(n) tail-recursive steps.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xac_rev_append(std::vector<A> rxs, std::vector<A> tail) {
  if (al_list_empty(rxs)) {
    return tail;
  } else {
    return xac_rev_append(al_tail(rxs), al_cons(al_head(rxs), tail));
  }
}

/// Unlink a path only if it exists as a regular file.
// effects: (!fs !try)
[[nodiscard]] AlVal xac_safe_unlink(AlVal path) {
  if ((!al_is_null(path)) && xac_regular_file_p(path)) {
    return al_sys_unlink(path);
  } else {
    return nullptr;
  }
}

/// Print complete CLI usage, mode flags, backend options, and execution flags.
// effects: !io
[[nodiscard]] int64_t xac_print_help() {
  (void)(al_print(" .-- --.   Alien -- Agent Language: Immutable, Effect-safe, Native"));
  (void)(al_print("(  \\ /  )  Pure-by-Default Native x86-64 / AArch64 / ELF64 Compiler CLI"));
  (void)(al_print(" \\     /"));
  (void)(al_print("  `- -'"));
  (void)(al_print(""));
  (void)(al_print("Usage: alien [options]"));
  (void)(al_print(""));
  (void)(al_print("Modes:"));
  (void)(al_print(al_cat("  --assemble [dir]          Assemble ", al_str(al_len(xac_compiler_modules())), " compiler .aln modules -> <dir>/xa_compiler_all.aln")));
  (void)(al_print("  --file <path>             Input .aln source file to compile or extract"));
  (void)(al_print("  --aln-manifest <path>     Manifest file listing .aln sources to compile"));
  (void)(al_print("  --check-only              Run every compile check (types, uniqueness, caps), discard the artifact, never run"));
  (void)(al_print("  --jit-aln <path>          Run in-process W^X JIT directly via native compiler"));
  (void)(al_print("  --no-macro-cache          Bypass the private macro expansion cache"));
  (void)(al_print("  --sandbox                 Run --jit-aln in Tier 1 hardened in-process sandbox"));
  (void)(al_print("  --safe-jit                Run --jit-aln in Tier 2 OS-isolated seccomp-bpf sandbox (--caps none)"));
  (void)(al_print("  --compile-daemon          Invoke native compiler --compile-daemon"));
  (void)(al_print("  --daemon-input <file>     Batch stdin file for --compile-daemon"));
  (void)(al_print("  --daemon-start            Start persistent background compile daemon in --daemon-dir"));
  (void)(al_print("  --daemon-stop             Stop persistent background compile daemon"));
  (void)(al_print("  --daemon-status           Report persistent compile daemon status"));
  (void)(al_print("  --daemon-dir <dir>        Daemon socket/PID directory (default: private per-user 0700 dir)"));
  (void)(al_print("  --eval-fast <code-str>    Evaluate Lisp snippet in warm daemon sandbox (with --run <fn>)"));
  (void)(al_print("  --reader-self-test        Check the source readers against the compiler reader (tests/reader_corpus.aln)"));
  (void)(al_print("  --verify                  Verify pure compilation + Lean 4 extraction + Lean 4 kernel"));
  (void)(al_print("  --verify-native           Verify pure compilation + zero-dep native certifying verifier (alien-verify)"));
  (void)(al_print("  --native                  Use native verifier backend with --verify (alias for --verify-native)"));
  (void)(al_print("  --lean                    Extract pure Alien --file to Lean 4 via alien-lean"));
  (void)(al_print("  --render <py|js|ts|rust|go|erl|cpp|compact>"));
  (void)(al_print("                            Render Alien --file to human-readable or compact Alien syntax via alien-render"));
  (void)(al_print("  --fmt                     Format/flatten Alien --file (let->let*, ->>, cond, and/or) via alien-fmt"));
  (void)(al_print("  --fmt-in-place, -i        Format --file in place (implies --fmt; requires regular file)"));
  (void)(al_print("  --fmt-check               Check if --file needs formatting (implies --fmt; exits non-zero on diff)"));
  (void)(al_print("  --expand-macros           Expand pure defmacro forms in --file via native sandbox (stdout or --out <path>)"));
  (void)(al_print("  --macroexpand             Alias for --expand-macros"));
  (void)(al_print("  --emit-air                Emit verified AIR-H IR for --file (stdout or --out <path>)"));
  (void)(al_print("  --emit-air-l              Emit verified AIR-L IR for --file (stdout or --out <path>)"));
  (void)(al_print("  --setup-git-diff <py|js|ts|rust|go|erl>"));
  (void)(al_print("                            Configure git diff.alien.textconv + .gitattributes for Alien files"));
  (void)(al_print(""));
  (void)(al_print("Target & Output:"));
  (void)(al_print("  --acr                     Opt-in ACR M:N preemptive green-actor runtime (zero stock overhead)"));
  (void)(al_print("  --runtime <stock|acr>     Actor runtime: stock (default) or acr (alias for --acr)"));
  (void)(al_print("  --acr-coop                Cooperative ACR mode without preemption checkpoints (with --acr)"));
  (void)(al_print("  --acr-rt-qos              Opt-in soft-real-time QoS build: stamps lib/acr_qos.aln enabled (with --acr)"));
  (void)(al_print("  --acr-workers <N>         ACR worker thread count 1..256 (sets ALIEN_ACR_WORKERS=<N>)"));
  (void)(al_print("  --no-actor-fastpath       Disable automatic stock delegation for actor-free programs under --acr"));
  (void)(al_print("  --target <triple>         Target OS/arch (default: x86-64-linux; aarch64-apple-darwin on a macOS arm64 host)"));
  (void)(al_print("                            Supported: x86-64-linux (x86_64-linux, x86-64), aarch64-linux (arm64-linux, aarch64),"));
  (void)(al_print("                            aarch64-apple-darwin (arm64-apple-darwin, arm64-macos, arm64-apple-macos),"));
  (void)(al_print("                            aarch64-apple-ios (arm64-ios), aarch64-apple-ios-sim (arm64-ios-sim),"));
  (void)(al_print("                            aarch64-linux-android (arm64-android, android-arm64),"));
  (void)(al_print("                            x86-64-linux-android (x86_64-linux-android, android-x64),"));
  (void)(al_print("                            x86-64-pc-windows-msvc (x86_64-pc-windows-msvc, x86-64-windows, win64),"));
  (void)(al_print("                            wasm32-unknown-unknown (wasm32, wasm32-web), wasm32-wasi (wasm32-wasip1),"));
  (void)(al_print("                            x86-64-none (x86_64-none, x86_64-unknown-none, x86-64-unknown-none, x86_64-none-elf),"));
  (void)(al_print("                            aarch64-none (arm64-none, aarch64-unknown-none, aarch64-none-elf)"));
  (void)(al_print("  --a64-lse                 Force ARMv8.1-A LSE atomics on any AArch64 target (auto-ON on macOS, iOS-sim, iOS >= 16)"));
  (void)(al_print("  --no-a64-lse              Force ARMv8.0 LL/SC atomics on any AArch64 target (overrides auto-LSE and ALIEN_A64_LSE)"));
  (void)(al_print("  --a64-dotprod             Emit ARMv8.2-A +dotprod sdot on AArch64 (OFF by default on every AArch64 target)"));
  (void)(al_print("  --no-a64-dotprod          Force ARMv8.0 baseline NEON for v.sdot on AArch64 (default on every AArch64 target)"));
  (void)(al_print("  --bin, --out-elf <path>   Output ELF64 path (x86-64-linux/aarch64-linux; a clang-linked Mach-O on a macOS host;"));
  (void)(al_print("                            default: temp file cleaned up after run)"));
  (void)(al_print("  --out-obj <path>          Emit a relocatable object: ELF64 .o (Linux/Android), Mach-O .o (Apple),"));
  (void)(al_print("                            COFF .obj (Windows) or a .wasm module (wasm32); zero external tools"));
  (void)(al_print("  --lib                     Library mode (valid with --out-obj/--link-*; required on iOS targets, implied there)"));
  (void)(al_print("  --lib-prefix <ident>      ASCII C identifier prefix for the 5 library lifecycle exports"));
  (void)(al_print("  --lib-tc=gs|r15           x86-64-linux --lib TC base register: gs (default) or r15 (closed bundle, no %gs/arch_prctl)"));
  (void)(al_print("  --freestanding            native --lib --out-obj (x86-64/aarch64-linux): zero-GC, zero-libc, 0-undef leaf .o"));
  (void)(al_print("  --strict-c-abi            Reject narrow 61-bit i64/fixnum Alien params for C i64/int64_t export-c/callback entries"));
  (void)(al_print("  --win64-leaf-tier2        x86-64-pc-windows-msvc --lib: allow Tier-2 bailout leaf exports (live-qualified baseline)"));
  (void)(xac_print_help_wasm());
  (void)(al_print("  --emit-header <path>      Emit deterministic C99/C++ header for exported C-ABI symbols"));
  (void)(al_print("  --emit-modulemap <path>   Emit a Clang/Swift module.modulemap for the --emit-header header"));
  (void)(al_print("  --android-api <N>         Android API level 21..99 for NDK linking (default: 26)"));
  (void)(al_print("  --minos <ver>             Apple LC_BUILD_VERSION minos (major.minor[.patch], Apple targets only)"));
  (void)(al_print("  --sdk-version <ver>       Apple LC_BUILD_VERSION sdk (major.minor[.patch], Apple targets only)"));
  (void)(al_print("  --link-exe <path>         Emit temp .o and link native executable via host cc"));
  (void)(al_print("  --link-shared <path>      Emit temp .o (--lib) and link shared library (.so/.dylib) via host cc"));
  (void)(al_print("                            Android: <arch>-linux-android<N>-clang (NDK); Windows: lld-link or link.exe"));
  (void)(al_print("                            with kernel32.lib ws2_32.lib bcrypt.lib; wasm32 has no link step (.wasm is final)"));
  (void)(al_print("  --link-staticlib <path>   Emit temp .o (--lib) and archive static library (.a/.lib) via host ar"));
  (void)(al_print("                            Apple: llvm-ar rcsD --format=darwin ($LLVM_AR or PATH; host ar only on macOS)"));
  (void)(al_print("  --soname <name>           ELF DT_SONAME for --link-shared (Android: default output name, -z noexecstack -z text)"));
  (void)(al_print("  --link-lib <name>         Repeatable library name (-l<name>) for --link-exe/--link-shared"));
  (void)(al_print("  --link-dir <dir>          Repeatable library search dir (-L<dir>) for --link-exe/--link-shared"));
  (void)(al_print("  --check-contracts         Enable runtime requires/ensures contract checks"));
  (void)(al_print("  --verify-ir               Verify user AIR and backend invariants for ELF, native object, XAO, and Wasm32 builds"));
  (void)(al_print("  --no-typecheck            Skip offline static type checking for fast scripting/JIT iteration"));
  (void)(al_print("                            (preserves runtime type/memory safety guards and capability checks)"));
  (void)(al_print("  --strict-types            Require explicit type annotations on all top-level defs and reject implicit any"));
  (void)(al_print("  --caps <list>             Restrict static capabilities: none, all, or a comma list of io, fs-ro, fs-rw, fs, net, exec, actors, jit, try, ffi"));
  (void)(al_print("                            Valid names: io, fs-ro, fs-rw, fs, net, exec, actors, jit, try, ffi (unknown names are an error)"));
  (void)(al_print("  --                        End of options; arguments after -- are rejected (use --args for function arguments)"));
  (void)(al_print("  --fast                    Use warm background compile daemon when eligible (x86-64; falls back to cold)"));
  (void)(al_print("  --json                    Emit machine-readable single-line JSON output and diagnostics"));
  (void)(al_print("  --dry-run                 Preview --setup-git-diff changes without writing config or files"));
  (void)(al_print("  --opt                     Run proof-carrying E-Graph AST optimizer (alien-opt) before compile"));
  (void)(al_print("  --opt-laws <path>         Custom agent rewrite laws file for --opt"));
  (void)(al_print("  --opt-stats               Pass --stats to alien-opt and print OPT summary before compile"));
  (void)(al_print("  --opt-bin <path>          Path to native alien-opt binary"));
  (void)(al_print("  --out, --lean-out, --render-out <path>"));
  (void)(al_print("                            Output path for --lean, --render, --expand-macros, --emit-air* (default: stdout)"));
  (void)(al_print("  --module, --lean-module <Name>"));
  (void)(al_print("                            Lean 4 namespace name for --lean (default: AlienExtracted)"));
  (void)(al_print("  --stats                   Print stats summary in --lean or --render mode"));
  (void)(al_print("  --lean-bin <path>         Path to native alien-lean binary"));
  (void)(al_print("  --verify-bin <path>       Path to native alien-verify binary"));
  (void)(al_print("  --annotate                Include original Alien signature comments in --render output"));
  (void)(al_print("  --render-bin <path>       Path to native alien-render binary"));
  (void)(al_print("  --fmt-bin <path>          Path to native alien-fmt binary"));
  (void)(al_print("  --no-letstar              Disable nested let -> let* in --fmt mode"));
  (void)(al_print("  --no-thread               Disable linear let* -> ->> in --fmt mode"));
  (void)(al_print("  --no-cond                 Disable else-if -> cond in --fmt mode"));
  (void)(al_print("  --no-and                  Disable then-guard/and/or flattening in --fmt mode"));
  (void)(al_print("  --shake                   Dead-code elimination (tree-shaken ELF64; the default)"));
  (void)(al_print("  --no-shake                Disable dead-code elimination"));
  (void)(al_print("  -O1, --O1                 Default fast optimization tier (~45 ms cold compile)"));
  (void)(al_print("  -O2, --O2                 Release optimization tier (leaf loops, peel inline, escape, FBIP, O2 peephole)"));
  (void)(al_print("  -g, --debug-info          Add DWARF debug info, unwind tables and symbols (x86-64/AArch64 Linux, Apple Mach-O, wasm32); docs/DEBUG-INFO.md"));
  (void)(al_print("  --debug-prefix-map O=N    With -g, write source paths under O as under N (repeatable; O may be relative)"));
  (void)(al_print("  --diag-format=FMT         Diagnostic format: rich (source snippets + carets, default) or plain (also ALIEN_DIAG_PLAIN=1)"));
  (void)(al_print("  --warn=KIND               Opt-in static warnings: unused, shadow, unreachable, non-exhaustive, implicit-any, or all (off by default; comma-list or repeatable)"));
  (void)(al_print("  -Werror, --warn-error     Treat any emitted compiler warning as a fatal compile error"));
  (void)(al_print("  --profile                 Compile instrumented ELF64 and pass --profile on run"));
  (void)(al_print("  --profile-json            Compile instrumented ELF64 and pass --profile-json on run"));
  (void)(al_print("  --trace <fn>              Trace function calls (or \"*\") during compiled execution"));
  (void)(al_print("  --max-bytes <N>           Sandbox heap limit in bytes (--eval-fast: 1048576, --sandbox/--safe-jit: 4194304)"));
  (void)(al_print("  --max-steps <N>           Sandbox step limit (default: 1000000)"));
  (void)(al_print("  --timeout-ms <N>          Wall-clock timeout in ms for --safe-jit (default: 5000)"));
  (void)(al_print("  --xao-cache <dir>         Incremental .xao object cache via native alien-link (xa_xao_linker)"));
  (void)(al_print("  --auto-xao                Auto incremental .xao cache in <entry_dir>/.alien_xao_cache"));
  (void)(al_print("  --mod-cache [dir]         All-target content-addressed module frontend cache (or ALIEN_MOD_CACHE)"));
  (void)(al_print("  --lib-dir <dir>           Additional trusted search root for (import ...) modules"));
  (void)(al_print("  --xao-linker <path>       Path to native alien-link (xa_xao_linker) binary"));
  (void)(al_print("  --workers <N>             Parallel compile workers for --xao-cache"));
  (void)(al_print("  --compiler, --native-compiler <path>"));
  (void)(al_print("                            Native stage-2 compiler binary (auto-probes alien-compiler, xa_stage2)"));
  (void)(xac_print_help_freestanding());
  (void)(xac_print_help_run());
  (void)(al_print("  --help, -h                Show this help message"));
  return int64_t{0};
}

/// Print the opt-in freestanding wasm32 flags of the Target & Output help section (all off by default).
// effects: !io
[[nodiscard]] int64_t xac_print_help_wasm() {
  (void)(al_print("  --wasm-no-eh              wasm32: emit no exception handling (no tag section, try or throw; errors trap)"));
  (void)(al_print("                            a host exception thrown out of an extern-c import needs alien_wasm_reset()"));
  (void)(al_print("                            from top level before the instance is reused"));
  (void)(al_print("  --wasm-no-simd            wasm32: emit no v128 (runtime copies lowered to i64; loops stay scalar)"));
  (void)(al_print("  --wasm-no-tail-call       wasm32: emit call + return instead of return_call / return_call_indirect"));
  (void)(al_print("                            (self tail loops stay in constant stack; other tail-call chains use the host stack)"));
  (void)(al_print("  --wasm-compact            wasm32: 192 KiB shadow stack, 4 KiB output buffer, 64 KiB FFI arena and nursery"));
  (void)(al_print("  --wasm-strip              wasm32: omit the custom name section"));
  (void)(al_print("  --wasm-min-pages <N>      wasm32: initial memory floor in 64 KiB pages, 1..65536 (default: min(128, max-pages))"));
  (void)(al_print("  --wasm-max-pages <N>      wasm32: linear memory maximum in 64 KiB pages, 1..65536 (default: 4096)"));
  (void)(al_print("  --wasm-stack-size <KiB>   wasm32: shadow root stack size in KiB, 128..16384 (default: 1024; 192 compact)"));
  (void)(al_print("  --wasm-import-memory      wasm32-web: import non-shared env.memory (min/max pages) and omit section 5"));
  (void)(al_print("  --wasm-embedded           wasm32: --wasm-no-eh --wasm-no-simd --wasm-no-tail-call --wasm-compact --wasm-strip"));
  (void)(al_print("                            --wasm-min-pages 1 (no exception-handling, SIMD or tail-call proposal needed)"));
  return int64_t{0};
}

/// Print the Execution help section (run-time flags forwarded to --run / --call / --jit-aln).
// effects: !io
[[nodiscard]] int64_t xac_print_help_run() {
  (void)(al_print(""));
  (void)(al_print("Execution (--run / --call / --jit-aln):"));
  (void)(al_print("  --run, --call <fn>        Exported function to invoke on compiled binary or JIT"));
  (void)(al_print("  --args <sexp>             S-expression argument list for --run/--call"));
  (void)(al_print("  --file-arg <path>         Pass file contents as string arg to --run/--call"));
  (void)(al_print("  --aln-file-arg <path>     Pass parsed Alien forms from file as arg to --run/--call"));
  (void)(al_print("  --raw                     Print raw string return value"));
  (void)(al_print("  --format-program          Format returned Lisp forms as program"));
  (void)(al_print("  --bench <N>               Run benchmark loop N iterations"));
  (void)(al_print("  --gc-stats                Print GC statistics"));
  (void)(al_print("  --gc-size <bytes>         Override the GC nursery size (1..4294967296 bytes; clamped to 64 KiB..1 GiB)"));
  (void)(al_print("  --gc-max-heap <bytes>     Hard old-gen heap cap for native ELFs (1..4294967296 bytes; env ALIEN_MAX_HEAP)"));
  return int64_t{0};
}

/// Construct the initial (empty) CLI options map.
[[nodiscard]] XacOpts xac_default_opts() {
  return {};
}

/// Consume a required string flag argument and continue parsing CLI options.
[[nodiscard]] XacResult<AlVal> xac_take_str(std::string flag, XacStrList rest, XacOpts opts, std::string key) {
  if (al_list_empty(rest)) {
    return al_cons(nullptr, al_cat("missing value for ", flag));
  } else {
    return xac_parse_args_loop(al_tail(rest), al_put(opts, key, al_head(rest)));
  }
}

/// Validates one proper argument list, preserving its spelling and treating whitespace or comments as no arguments.
[[nodiscard]] XacResult<AlVal> xac_validate_args(AlVal raw) {
  if (al_is_null(raw)) {
    return al_cons(true, nullptr);
  } else {
    const auto parsed = xac_parse_lisp(raw);
    const auto forms = al_tail(parsed);
    if (al_is_null(al_head(parsed))) {
      return al_cons(nullptr, al_cat("invalid --args: ", forms));
    } else if (al_is_null(forms)) {
      return al_cons(true, nullptr);
    } else if (al_is_pair(forms) &&
      al_is_null(al_tail(forms)) &&
      (xac_proper_list_len_loop(al_head(forms), int64_t{0}) >= int64_t{0})) {
      return al_cons(true, raw);
    } else {
      return al_cons(nullptr, "invalid --args: expected exactly one proper list");
    }
  }
}

/// Consume and validate a non-negative decimal integer flag argument and continue parsing.
[[nodiscard]] XacResult<AlVal> xac_take_uint(std::string flag, XacStrList rest, XacOpts opts, std::string key) {
  if (al_list_empty(rest)) {
    return al_cons(nullptr, al_cat("missing integer value for ", flag));
  } else {
    const auto raw = al_head(rest);
    const auto val = xac_parse_uint(raw);
    if (al_is_null(val)) {
      if (al_equal(key, "max-bytes") || al_equal(key, "max-steps") || al_equal(key, "timeout-ms")) {
        return al_cons(nullptr, al_cat(flag, " must be a positive decimal integer (in 61-bit range): ", raw));
      } else {
        return al_cons(nullptr, al_cat("invalid non-negative integer for ", flag, ": ", raw));
      }
    } else {
      return xac_parse_args_loop(al_tail(rest), al_put(opts, key, raw));
    }
  }
}

/// Consume a positive byte count up to 4294967296 into option `key` (shared by `--gc-size` and `--gc-max-heap`).
[[nodiscard]] XacResult<AlVal> xac_take_gc_bytes(std::string flag, XacStrList rest, XacOpts opts, std::string key) {
  if (al_list_empty(rest)) {
    return al_cons(nullptr, al_cat("missing integer value for ", flag));
  } else {
    const auto raw = al_head(rest);
    const auto val = xac_parse_uint(raw);
    if (al_is_null(val) || (val < int64_t{1}) || (val > int64_t{4294967296LL})) {
      return al_cons(nullptr, al_cat("invalid ", flag, " (expected a byte count from 1 to 4294967296): ", raw));
    } else {
      return xac_parse_args_loop(al_tail(rest), al_put(opts, key, raw));
    }
  }
}

/// Consume --gc-size: a positive byte count up to 4294967296, forwarded unchanged to every build and run mode, each
/// of which clamps it to the runtime's 64 KiB..1 GiB nursery range. 0 is rejected (it used to mean the default heap for
/// --file / --jit-aln runs but a 64 KiB nursery for --out-obj objects).
[[nodiscard]] XacResult<AlVal> xac_take_gc_size(std::string flag, XacStrList rest, XacOpts opts) {
  return xac_take_gc_bytes(flag, rest, opts, "gc-size");
}

/// Record the hidden `--fp-contract=fast|off` float-contraction mode (forwarded to the compiler, inert until W13-D).
[[nodiscard]] XacResult<AlVal> xac_set_fp_contract(std::string val, XacStrList rest, XacOpts opts) {
  if (al_equal(val, "fast") || al_equal(val, "off")) {
    return xac_parse_args_loop(rest, al_put(opts, "fp-contract", val));
  } else {
    return al_cons(nullptr, al_cat("invalid --fp-contract value: ", val, " (expected fast or off)"));
  }
}

/// Validate and store `--diag-format=rich|plain` into opts.
[[nodiscard]] XacResult<AlVal> xac_set_diag_format(std::string val, XacStrList rest, XacOpts opts) {
  if (al_equal(val, "rich") || al_equal(val, "plain")) {
    return xac_parse_args_loop(rest, al_put(opts, "diag-format", val));
  } else {
    return al_cons(nullptr, al_cat("invalid --diag-format value: ", val, " (expected rich or plain)"));
  }
}

/// Consume and validate `--diag-format <rich|plain>`.
[[nodiscard]] XacResult<AlVal> xac_take_diag_format(XacStrList rest, XacOpts opts) {
  if (al_list_empty(rest)) {
    return al_cons(nullptr, "missing value for --diag-format");
  } else {
    return xac_set_diag_format(al_head(rest), al_tail(rest), opts);
  }
}

/// Validate and store a --runtime value ("stock" or "acr") into opts.
[[nodiscard]] XacResult<AlVal> xac_set_runtime(std::string val, XacStrList rest, XacOpts opts) {
  if (al_equal(val, "acr")) {
    return xac_parse_args_loop(rest, al_put(al_put(opts, "acr", true), "runtime-set", true));
  } else if (al_equal(val, "stock")) {
    return xac_parse_args_loop(rest, al_put(al_put(opts, "acr", nullptr), "runtime-set", true));
  } else {
    return al_cons(nullptr, al_cat("invalid --runtime value: ", val, " (expected stock or acr)"));
  }
}

/// Consume and validate the --runtime <stock|acr> flag.
[[nodiscard]] XacResult<AlVal> xac_take_runtime(XacStrList rest, XacOpts opts) {
  if (al_list_empty(rest)) {
    return al_cons(nullptr, "missing value for --runtime (expected stock or acr)");
  } else {
    return xac_set_runtime(al_head(rest), al_tail(rest), opts);
  }
}

/// Validate and store an --acr-workers integer in 1..256 into opts.
[[nodiscard]] XacResult<AlVal> xac_set_acr_workers(std::string raw, XacStrList rest, XacOpts opts) {
  const auto val = xac_parse_uint(raw);
  if (al_is_null(val) || (val < int64_t{1}) || (val > int64_t{256})) {
    return al_cons(nullptr, al_cat("invalid --acr-workers value: ", raw, " (expected integer 1..256)"));
  } else {
    return xac_parse_args_loop(rest, al_put(opts, "acr-workers", al_str(val)));
  }
}

/// Consume and validate the --acr-workers <1..256> flag.
[[nodiscard]] XacResult<AlVal> xac_take_acr_workers(XacStrList rest, XacOpts opts) {
  if (al_list_empty(rest)) {
    return al_cons(nullptr, "missing integer value for --acr-workers (expected 1..256)");
  } else {
    return xac_set_acr_workers(al_head(rest), al_tail(rest), opts);
  }
}

/// Return the canonical target triple selected in opts (defaulting to x86-64-linux).
[[nodiscard]] std::string xac_target_name(XacOpts opts) {
  return al_narrow<std::string>(al_map_get_or(opts, "target", "x86-64-linux"));
}

/// Check whether the parsed CLI options target aarch64-linux.
[[nodiscard]] bool xac_a64_target_p(XacOpts opts) {
  return al_equal(al_get(opts, "target"), "aarch64-linux");
}

/// Check whether the parsed CLI options target any AArch64 platform (Linux, Android, Darwin, iOS, or iOS Simulator).
[[nodiscard]] bool xac_any_a64_target_p(XacOpts opts) {
  return xac_starts_with_p(xac_target_name(opts), "aarch64-");
}

/// Check whether the parsed CLI options target aarch64-apple-darwin.
[[nodiscard]] bool xac_darwin_target_p(XacOpts opts) {
  return al_equal(al_get(opts, "target"), "aarch64-apple-darwin");
}

/// Check whether the parsed CLI options target iOS or iOS Simulator.
[[nodiscard]] bool xac_ios_target_p(XacOpts opts) {
  return (al_equal(al_get(opts, "target"), "aarch64-apple-ios") ||
    al_equal(al_get(opts, "target"), "aarch64-apple-ios-sim"));
}

/// Check whether the parsed CLI options target any Apple Silicon platform (Darwin, iOS, or iOS Simulator).
[[nodiscard]] bool xac_apple_target_p(XacOpts opts) {
  return (xac_darwin_target_p(opts) || xac_ios_target_p(opts));
}

/// Check whether the parsed CLI options explicitly select a non-x86-64-linux target.
[[nodiscard]] bool xac_non_x64_target_p(XacOpts opts) {
  const auto tgt = al_get(opts, "target");
  return ((!al_is_null(tgt)) && (!(al_equal(tgt, "x86-64-linux"))));
}

/// Check whether any object-emission or host-linking output flag is active (including the native macOS temporary
/// link `darwin-tmp-link`).
[[nodiscard]] bool xac_obj_mode_p(XacOpts opts) {
  return ((!(al_is_null(al_get(opts, "out-obj")))) ||
    al_truthy(al_get(opts, "darwin-tmp-link")) ||
    (!(al_is_null(al_get(opts, "link-exe")))) ||
    (!(al_is_null(al_get(opts, "link-shared")))) ||
    (!(al_is_null(al_get(opts, "link-staticlib")))));
}

/// Check whether library mode is active (explicit --lib, iOS target, or --link-shared/--link-staticlib).
[[nodiscard]] bool xac_effective_lib_p(XacOpts opts) {
  return ((!(al_is_null(al_get(opts, "lib")))) ||
    xac_ios_target_p(opts) ||
    (!(al_is_null(al_get(opts, "link-shared")))) ||
    (!(al_is_null(al_get(opts, "link-staticlib")))));
}

/// Normalize target aliases to canonical triples before invoking the compiler.
[[nodiscard]] AlVal xac_target_table() {
  return al_list(
    al_list("x86-64-linux", "x86_64-linux", "x86-64"),
    al_list("aarch64-linux", "arm64-linux", "aarch64"),
    al_list(
      "aarch64-apple-darwin",
      "arm64-apple-darwin",
      "arm64-macos",
      "arm64-apple-macos",
      "aarch64-darwin"
    ),
    al_list("aarch64-apple-ios", "arm64-ios"),
    al_list("aarch64-apple-ios-sim", "arm64-ios-sim"),
    al_list("aarch64-linux-android", "aarch64-android", "arm64-android", "android-arm64"),
    al_list("x86-64-linux-android", "x86_64-linux-android", "android-x64"),
    al_list("x86-64-pc-windows-msvc", "x86_64-pc-windows-msvc", "x86-64-windows", "win64"),
    al_list("wasm32-unknown-unknown", "wasm32", "wasm32-web"),
    al_list("wasm32-wasi", "wasm32-wasip1"),
    al_list(
      "x86-64-none",
      "x86_64-none",
      "x86_64-unknown-none",
      "x86-64-unknown-none",
      "x86_64-none-elf"
    ),
    al_list("aarch64-none", "arm64-none", "aarch64-unknown-none", "aarch64-none-elf")
  );
}

/// Scan the target table for a row whose canonical name or alias equals tgt, returning the canonical triple or nil.
[[nodiscard]] AlVal xac_normalize_target_loop(AlVal rows, std::string tgt) {
  if (al_is_null(rows)) {
    return nullptr;
  } else if (xac_list_contains_p(al_head(rows), tgt)) {
    return al_head(al_head(rows));
  } else {
    return xac_normalize_target_loop(al_tail(rows), tgt);
  }
}

/// Normalize a --target triple or accepted alias to its canonical triple, or nil if unsupported.
[[nodiscard]] AlVal xac_normalize_target(std::string tgt) {
  return xac_normalize_target_loop(xac_target_table(), tgt);
}

/// Human-readable list of the 12 canonical --target triples for diagnostics.
[[nodiscard]] std::string xac_target_expected_msg() {
  return "expected x86-64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim, aarch64-linux-android, x86-64-linux-android, x86-64-pc-windows-msvc, wasm32-unknown-unknown, wasm32-wasi, x86-64-none, or aarch64-none";
}

/// Consume and normalize the --target flag against all supported canonical triples and aliases, rejecting duplicates.
[[nodiscard]] XacResult<AlVal> xac_take_target(XacStrList rest, XacOpts opts) {
  if (al_truthy(al_get(opts, "target-set"))) {
    return al_cons(nullptr, "duplicate --target flag");
  } else if (al_list_empty(rest)) {
    return al_cons(nullptr, al_cat("missing value for --target (", xac_target_expected_msg(), ")"));
  } else {
    const auto tgt = al_head(rest);
    const auto canon = xac_normalize_target(tgt);
    if (al_is_null(canon)) {
      return al_cons(nullptr, al_cat("invalid --target value: ", tgt, " (", xac_target_expected_msg(), ")"));
    } else {
      return xac_parse_args_loop(
        al_tail(rest),
        al_put(al_put(opts, "target", canon), "target-set", true)
      );
    }
  }
}

/// Consume and validate --android-api <N> (Android API level 21..99; 64-bit NDK targets start at API 21).
[[nodiscard]] XacResult<AlVal> xac_take_android_api(XacStrList rest, XacOpts opts) {
  if (al_list_empty(rest)) {
    return al_cons(nullptr, "missing value for --android-api (expected an integer API level 21..99)");
  } else {
    const auto n = xac_parse_uint(al_head(rest));
    if ((!al_is_null(n)) &&
      (n >= int64_t{21}) &&
      (n <= int64_t{99}) &&
      (al_len(al_head(rest)) <= int64_t{2})) {
      return xac_parse_args_loop(al_tail(rest), al_put(opts, "android-api", al_head(rest)));
    } else {
      return al_cons(nullptr, al_cat("invalid --android-api value: ", al_head(rest), " (expected an integer API level 21..99)"));
    }
  }
}

/// Return the selected Android API level string (default 26, Android 8.0).
[[nodiscard]] std::string xac_android_api(XacOpts opts) {
  return al_narrow<std::string>(al_map_get_or(opts, "android-api", "26"));
}

/// Check whether the parsed CLI options target Android (aarch64-linux-android or x86-64-linux-android).
[[nodiscard]] bool xac_android_target_p(XacOpts opts) {
  return (al_equal(al_get(opts, "target"), "aarch64-linux-android") ||
    al_equal(al_get(opts, "target"), "x86-64-linux-android"));
}

/// Check whether the parsed CLI options target Windows x64 (x86-64-pc-windows-msvc).
[[nodiscard]] bool xac_windows_target_p(XacOpts opts) {
  return al_equal(al_get(opts, "target"), "x86-64-pc-windows-msvc");
}

/// Check whether the parsed CLI options target WebAssembly (wasm32-unknown-unknown or wasm32-wasi).
[[nodiscard]] bool xac_wasm_target_p(XacOpts opts) {
  return (al_equal(al_get(opts, "target"), "wasm32-unknown-unknown") ||
    al_equal(al_get(opts, "target"), "wasm32-wasi"));
}

/// Check whether the parsed CLI options target a freestanding bare-metal platform (x86-64-none or aarch64-none).
[[nodiscard]] bool xac_freestanding_target_p(XacOpts opts) {
  return (al_equal(al_get(opts, "target"), "x86-64-none") ||
    al_equal(al_get(opts, "target"), "aarch64-none"));
}

/// Check whether any opt-in wasm32 flag (--wasm-no-eh/-no-simd/-no-tail-call/-compact/-strip/-embedded/
/// -import-memory/-min-pages/-max-pages/-stack-size) is set.
[[nodiscard]] bool xac_wasm_flags_p(XacOpts opts) {
  return (al_truthy(al_get(opts, "wasm-no-eh")) ||
    al_truthy(al_get(opts, "wasm-no-simd")) ||
    al_truthy(al_get(opts, "wasm-no-tail-call")) ||
    al_truthy(al_get(opts, "wasm-compact")) ||
    al_truthy(al_get(opts, "wasm-strip")) ||
    al_truthy(al_get(opts, "wasm-embedded")) ||
    al_truthy(al_get(opts, "wasm-import-memory")) ||
    (!(al_is_null(al_get(opts, "wasm-min-pages")))) ||
    (!(al_is_null(al_get(opts, "wasm-max-pages")))) ||
    (!(al_is_null(al_get(opts, "wasm-stack-size")))));
}

/// Canonical `alien-link --target` triple for the 6 XAO-capable targets (Linux, Apple Silicon, Win64), or nil.
[[nodiscard]] AlVal xac_xao_link_target(XacOpts opts) {
  const auto tgt = xac_target_name(opts);
  if (al_equal(tgt, "x86-64-linux")) {
    return "x86_64-linux";
  } else if (al_equal(tgt, "aarch64-linux")) {
    return "aarch64-linux";
  } else if (al_equal(tgt, "aarch64-apple-darwin")) {
    return "aarch64-apple-darwin";
  } else if (al_equal(tgt, "aarch64-apple-ios")) {
    return "aarch64-apple-ios";
  } else if (al_equal(tgt, "aarch64-apple-ios-sim")) {
    return "aarch64-apple-ios-sim";
  } else if (al_equal(tgt, "x86-64-pc-windows-msvc")) {
    return "x86_64-pc-windows-msvc";
  } else {
    return nullptr;
  }
}

/// True when the selected target is supported by `alien-link` (`--xao-cache` / `--auto-xao`).
[[nodiscard]] bool xac_xao_target_p(XacOpts opts) {
  return (!al_is_null(xac_xao_link_target(opts)));
}

/// Check whether the selected target can build a static --out-elf executable directly (Linux glibc-free ELF only).
[[nodiscard]] bool xac_elf_exe_target_p(XacOpts opts) {
  const auto tgt = xac_target_name(opts);
  return (al_equal(tgt, "x86-64-linux") || al_equal(tgt, "aarch64-linux"));
}

/// Return the object-only artifact hint used when a target cannot emit --out-elf executables.
[[nodiscard]] std::string xac_obj_only_hint(XacOpts opts) {
  if (xac_wasm_target_p(opts)) {
    return "use --out-obj <path.wasm>";
  } else if (xac_windows_target_p(opts)) {
    return "use --out-obj <path.obj>, --link-exe, --link-shared, or --link-staticlib";
  } else if (xac_android_target_p(opts)) {
    return "use --out-obj <path.o>, --link-shared, --link-exe, or --link-staticlib";
  } else {
    return "use --out-obj <path.o>";
  }
}

/// Return true if byte cc is an ASCII letter or underscore ([A-Za-z_]).
[[nodiscard]] bool xac_c_ident_head_p(int64_t cc) {
  return (((cc >= int64_t{65}) && (cc <= int64_t{90})) ||
    ((cc >= int64_t{97}) && (cc <= int64_t{122})) ||
    (cc == int64_t{95}));
}

/// Return true if byte cc is an ASCII alphanumeric or underscore ([A-Za-z0-9_]).
[[nodiscard]] bool xac_c_ident_body_p(int64_t cc) {
  return (xac_c_ident_head_p(cc) || ((cc >= int64_t{48}) && (cc <= int64_t{57})));
}

/// Tail-recursively verify all remaining bytes in a C identifier satisfy [A-Za-z0-9_].
[[nodiscard]] bool xac_c_ident_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if (xac_c_ident_body_p(al_at(s, i))) {
    return xac_c_ident_loop(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return false;
  }
}

/// Return true iff s matches the strict ASCII C identifier grammar ^[A-Za-z_][A-Za-z0-9_]*$.
[[nodiscard]] bool xac_c_ident_p(std::string s) {
  const auto n = al_len(s);
  return ((n > int64_t{0}) &&
    xac_c_ident_head_p(al_at_c<0>(s)) &&
    xac_c_ident_loop(s, int64_t{1}, n));
}

/// Consume and validate --lib-prefix <ident> against ^[A-Za-z_][A-Za-z0-9_]*$.
[[nodiscard]] XacResult<AlVal> xac_take_lib_prefix(XacStrList rest, XacOpts opts) {
  if (al_list_empty(rest)) {
    return al_cons(nullptr, "missing value for --lib-prefix");
  } else {
    const auto pfx = al_head(rest);
    if (xac_c_ident_p(pfx)) {
      return xac_parse_args_loop(al_tail(rest), al_put(opts, "lib-prefix", pfx));
    } else {
      return al_cons(nullptr, al_cat("invalid --lib-prefix value: ", pfx, " (must match ^[A-Za-z_][A-Za-z0-9_]*$)"));
    }
  }
}

/// Validate and record --lib-tc value (`gs` or `r15`).
[[nodiscard]] XacResult<AlVal> xac_set_lib_tc(std::string v, XacStrList rest, XacOpts opts) {
  if (al_equal(v, "gs") || al_equal(v, "r15")) {
    return xac_parse_args_loop(rest, al_put(opts, "lib-tc", v));
  } else {
    return al_cons(nullptr, al_cat("invalid --lib-tc value: ", v, " (expected gs or r15)"));
  }
}

/// Consume and validate space-separated --lib-tc gs|r15.
[[nodiscard]] XacResult<AlVal> xac_take_lib_tc(XacStrList rest, XacOpts opts) {
  if (al_list_empty(rest)) {
    return al_cons(nullptr, "missing value for --lib-tc (expected gs or r15)");
  } else {
    return xac_set_lib_tc(al_head(rest), al_tail(rest), opts);
  }
}

/// Split a dot-separated Apple version string into raw component strings without empty-segment loss.
[[nodiscard]] XacStrList xac_split_dots_loop(std::string s, int64_t i, int64_t n, int64_t start, XacStrList acc) {
  if (i >= n) {
    return al_reverse(al_cons(al_sub(s, start, n), acc));
  } else if (al_at(s, i) == int64_t{46}) {
    return xac_split_dots_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(i, int64_t{1}),
      al_cons(al_sub(s, start, i), acc)
    );
  } else {
    return xac_split_dots_loop(s, al_fx_add(i, int64_t{1}), n, start, acc);
  }
}

/// Parse a numeric Apple version component and check that it lies within [0, maxv].
[[nodiscard]] bool xac_apple_ver_part_ok_p(std::string part, int64_t maxv) {
  const auto v = xac_parse_uint(part);
  return ((!al_is_null(v)) && (v >= int64_t{0}) && (v <= maxv));
}

/// Validate an Apple version string major.minor[.patch] against Mach-O LC_BUILD_VERSION ranges.
[[nodiscard]] bool xac_valid_apple_ver_p(std::string s) {
  if ((al_len(s) == int64_t{0}) || xac_has_bad_path_ctrl_p(s)) {
    return false;
  } else {
    const auto parts = xac_split_dots_loop(s, int64_t{0}, al_len(s), int64_t{0}, {});
    const auto cnt = al_len(parts);
    if (cnt == int64_t{2}) {
      return (xac_apple_ver_part_ok_p(al_nth(int64_t{0}, parts), int64_t{65535}) &&
        xac_apple_ver_part_ok_p(al_nth(int64_t{1}, parts), int64_t{255}));
    } else if (cnt == int64_t{3}) {
      return (xac_apple_ver_part_ok_p(al_nth(int64_t{0}, parts), int64_t{65535}) &&
        xac_apple_ver_part_ok_p(al_nth(int64_t{1}, parts), int64_t{255}) &&
        xac_apple_ver_part_ok_p(al_nth(int64_t{2}, parts), int64_t{255}));
    } else {
      return false;
    }
  }
}

/// Consume and validate --minos or --sdk-version as major.minor[.patch].
[[nodiscard]] XacResult<AlVal> xac_take_apple_ver(std::string flag, XacStrList rest, XacOpts opts, std::string key) {
  if (al_list_empty(rest)) {
    return al_cons(nullptr, al_cat("missing value for ", flag, " (expected major.minor[.patch])"));
  } else {
    const auto ver = al_head(rest);
    if (xac_valid_apple_ver_p(ver)) {
      return xac_parse_args_loop(al_tail(rest), al_put(opts, key, ver));
    } else {
      return al_cons(nullptr, al_cat("invalid ", flag, " value: ", ver, " (expected numeric major.minor[.patch])"));
    }
  }
}

/// Consume and validate repeatable --link-lib / --link-dir arguments, rejecting empty, control-char, or flag-injecting prefixes.
[[nodiscard]] XacResult<AlVal> xac_take_link_arg(std::string flag, XacStrList rest, XacOpts opts, std::string key) {
  if (al_list_empty(rest)) {
    return al_cons(nullptr, al_cat("missing value for ", flag));
  } else {
    const auto val = al_head(rest);
    const auto c0 = al_if((al_len(val) > int64_t{0}), [&]() { return al_at_c<0>(val); }, [&]() { return int64_t{-1}; });
    if ((al_len(val) == int64_t{0}) || xac_has_bad_path_ctrl_p(val)) {
      return al_cons(nullptr, al_cat("invalid ", flag, " value (empty or contains control characters)"));
    } else if (c0 == int64_t{45}) {
      return al_cons(nullptr, al_cat("invalid ", flag, " value: ", val, " (leading '-' is forbidden)"));
    } else if (al_equal(flag, "--link-lib") &&
      ((c0 == int64_t{47}) || (c0 == int64_t{92}) || (c0 == int64_t{64}))) {
      return al_cons(nullptr, al_cat("invalid --link-lib value: ", val, " (leading '/', '\\', or '@' is forbidden)"));
    } else {
      const auto prev = al_map_get_or(opts, key, nullptr);
      return xac_parse_args_loop(al_tail(rest), al_put(opts, key, al_cons(val, prev)));
    }
  }
}

/// Validate a --render target language alias (py, js, ts, rust, go, erl, cpp/c++/cxx, compact/alien).
[[nodiscard]] bool xac_valid_render_lang_p(std::string raw) {
  const auto low = al_string_downcase(raw);
  return (al_equal(low, "py") ||
    al_equal(low, "python") ||
    al_equal(low, "js") ||
    al_equal(low, "javascript") ||
    al_equal(low, "ts") ||
    al_equal(low, "typescript") ||
    al_equal(low, "rust") ||
    al_equal(low, "rs") ||
    al_equal(low, "go") ||
    al_equal(low, "golang") ||
    al_equal(low, "erl") ||
    al_equal(low, "erlang") ||
    al_equal(low, "cpp") ||
    al_equal(low, "c++") ||
    al_equal(low, "cxx") ||
    al_equal(low, "compact") ||
    al_equal(low, "alien"));
}

/// Consume and validate the --render language option.
[[nodiscard]] XacResult<AlVal> xac_take_render(XacStrList rest, XacOpts opts) {
  if (al_list_empty(rest)) {
    return al_cons(nullptr, "missing value for --render (expected py, js, ts, rust, go, erl, cpp, or compact)");
  } else {
    const auto lang = al_head(rest);
    if (xac_valid_render_lang_p(lang)) {
      return xac_parse_args_loop(al_tail(rest), al_put(opts, "render", lang));
    } else {
      return al_cons(nullptr, al_cat("invalid --render value: ", lang, " (expected py, js, ts, rust, go, erl, cpp, or compact)"));
    }
  }
}

/// Normalize a --setup-git-diff language alias to its canonical short name (py, js, ts, rust, go, erl).
[[nodiscard]] AlVal xac_normalize_git_diff_lang(std::string raw) {
  const auto low = al_string_downcase(raw);
  if (al_equal(low, "py") || al_equal(low, "python")) {
    return "py";
  } else if (al_equal(low, "js") || al_equal(low, "javascript")) {
    return "js";
  } else if (al_equal(low, "ts") || al_equal(low, "typescript")) {
    return "ts";
  } else if (al_equal(low, "rust") || al_equal(low, "rs")) {
    return "rust";
  } else if (al_equal(low, "go") || al_equal(low, "golang")) {
    return "go";
  } else if (al_equal(low, "erl") || al_equal(low, "erlang")) {
    return "erl";
  } else {
    return nullptr;
  }
}

/// Consume and validate the --setup-git-diff language option.
[[nodiscard]] XacResult<AlVal> xac_take_git_diff(XacStrList rest, XacOpts opts) {
  if (al_list_empty(rest)) {
    return al_cons(nullptr, "missing value for --setup-git-diff (expected py, js, ts, rust, go, or erl)");
  } else {
    const auto raw = al_head(rest);
    const auto norm = xac_normalize_git_diff_lang(raw);
    if (al_is_null(norm)) {
      return al_cons(nullptr, al_cat("invalid --setup-git-diff value: ", raw, " (expected py, js, ts, rust, go, or erl)"));
    } else {
      return xac_parse_args_loop(al_tail(rest), al_put(opts, "setup-git-diff", norm));
    }
  }
}

/// Check whether a single capability token is one of the 10 supported static capability names.
[[nodiscard]] bool xac_caps_flag_name_ok_p(std::string s) {
  return (al_equal(s, "io") ||
    al_equal(s, "fs-ro") ||
    al_equal(s, "fs-rw") ||
    al_equal(s, "fs") ||
    al_equal(s, "net") ||
    al_equal(s, "exec") ||
    al_equal(s, "actors") ||
    al_equal(s, "jit") ||
    al_equal(s, "try") ||
    al_equal(s, "ffi"));
}

/// Validate each comma-separated capability name in a --caps list.
[[nodiscard]] bool xac_caps_parts_valid_loop(std::string s, int64_t n, int64_t start, int64_t i) {
  if (i >= n) {
    return xac_caps_flag_name_ok_p(al_sub(s, start, n));
  } else if (al_at(s, i) == int64_t{44}) {
    return (xac_caps_flag_name_ok_p(al_sub(s, start, i)) &&
      xac_caps_parts_valid_loop(s, n, al_fx_add(i, int64_t{1}), al_fx_add(i, int64_t{1})));
  } else {
    return xac_caps_parts_valid_loop(s, n, start, al_fx_add(i, int64_t{1}));
  }
}

/// "none" / "all" / "*" / "" stand alone; otherwise every comma-separated name must be a known capability.
[[nodiscard]] bool xac_caps_valid_p(std::string s) {
  return (al_equal(s, "") ||
    al_equal(s, "none") ||
    al_equal(s, "all") ||
    al_equal(s, "*") ||
    xac_caps_parts_valid_loop(s, al_len(s), int64_t{0}, int64_t{0}));
}

/// Consume, lowercase, and validate the --caps static capability specification.
[[nodiscard]] XacResult<AlVal> xac_take_caps(XacStrList rest, XacOpts opts) {
  if (al_list_empty(rest)) {
    return al_cons(nullptr, "missing value for --caps");
  } else {
    const auto v = al_string_downcase(al_head(rest));
    if (xac_caps_valid_p(v)) {
      return xac_parse_args_loop(al_tail(rest), al_put(opts, "caps", v));
    } else {
      return al_cons(nullptr, al_cat("invalid --caps value: ", al_head(rest), " (valid: none, all, or a comma-separated list of io, fs-ro, fs-rw, fs, net, exec, actors, jit, try, ffi)"));
    }
  }
}

/// Consume the --assemble flag and its optional directory argument (defaulting to '.').
[[nodiscard]] XacResult<AlVal> xac_take_assemble(XacStrList rest, XacOpts opts) {
  if ((!al_list_empty(rest)) && (!xac_starts_with_dash(al_head(rest)))) {
    return xac_parse_args_loop(al_tail(rest), al_put(opts, "assemble", al_head(rest)));
  } else {
    return xac_parse_args_loop(rest, al_put(opts, "assemble", "."));
  }
}

/// Consume the --mod-cache flag and its optional directory argument ("" means auto-default dir).
[[nodiscard]] XacResult<AlVal> xac_take_mod_cache(XacStrList rest, XacOpts opts) {
  if ((!al_list_empty(rest)) && (!xac_starts_with_dash(al_head(rest)))) {
    return xac_parse_args_loop(al_tail(rest), al_put(opts, "mod-cache", al_head(rest)));
  } else {
    return xac_parse_args_loop(rest, al_put(opts, "mod-cache", ""));
  }
}

/// Map simple single-key boolean CLI flags to their options map key, or nil when not a simple boolean flag.
// local
[[nodiscard]] AlVal xac_bool_flag_key(std::string a) {
  if (al_equal(a, "--help") || al_equal(a, "-h")) {
    return "help";
  } else if (al_equal(a, "--no-macro-cache")) {
    return "no-macro-cache";
  } else if (al_equal(a, "--reader-self-test")) {
    return "reader-self-test";
  } else if (al_equal(a, "--sandbox")) {
    return "sandbox";
  } else if (al_equal(a, "--safe-jit")) {
    return "safe-jit";
  } else if (al_equal(a, "--compile-daemon")) {
    return "compile-daemon";
  } else if (al_equal(a, "--daemon-start")) {
    return "daemon-start";
  } else if (al_equal(a, "--daemon-stop")) {
    return "daemon-stop";
  } else if (al_equal(a, "--daemon-status")) {
    return "daemon-status";
  } else if (al_equal(a, "--fast")) {
    return "fast";
  } else if (al_equal(a, "--verify")) {
    return "verify";
  } else if (al_equal(a, "--verify-native")) {
    return "verify-native";
  } else if (al_equal(a, "--expand-macros") || al_equal(a, "--macroexpand")) {
    return "expand-macros";
  } else if (al_equal(a, "--emit-air")) {
    return "emit-air";
  } else if (al_equal(a, "--emit-air-l")) {
    return "emit-air-l";
  } else if (al_equal(a, "--native")) {
    return "native";
  } else if (al_equal(a, "--json")) {
    return "json";
  } else if (al_equal(a, "--dry-run")) {
    return "dry-run";
  } else if (al_equal(a, "--check-only")) {
    return "check-only";
  } else if (al_equal(a, "--check-contracts")) {
    return "check-contracts";
  } else if (al_equal(a, "--verify-ir")) {
    return "verify-ir";
  } else if (al_equal(a, "--no-typecheck")) {
    return "no-typecheck";
  } else if (al_equal(a, "--strict-types")) {
    return "strict-types";
  } else if (al_equal(a, "--strict-c-abi")) {
    return "strict-c-abi";
  } else if (al_equal(a, "--win64-leaf-tier2")) {
    return "win64-leaf-tier2";
  } else if (al_equal(a, "--acr-coop")) {
    return "acr-coop";
  } else if (al_equal(a, "--acr-rt-qos")) {
    return "acr-rt-qos";
  } else if (al_equal(a, "--no-actor-fastpath")) {
    return "no-actor-fastpath";
  } else if (al_equal(a, "--lib")) {
    return "lib";
  } else if (al_equal(a, "--freestanding")) {
    return "freestanding";
  } else if (al_equal(a, "--wasm-no-eh")) {
    return "wasm-no-eh";
  } else if (al_equal(a, "--wasm-no-simd")) {
    return "wasm-no-simd";
  } else if (al_equal(a, "--wasm-no-tail-call")) {
    return "wasm-no-tail-call";
  } else if (al_equal(a, "--wasm-compact")) {
    return "wasm-compact";
  } else if (al_equal(a, "--wasm-strip")) {
    return "wasm-strip";
  } else if (al_equal(a, "--wasm-import-memory")) {
    return "wasm-import-memory";
  } else if (al_equal(a, "--wasm-embedded")) {
    return "wasm-embedded";
  } else if (al_equal(a, "--auto-xao")) {
    return "auto-xao";
  } else if (al_equal(a, "--raw")) {
    return "raw";
  } else if (al_equal(a, "--format-program")) {
    return "format-program";
  } else if (al_equal(a, "--gc-stats")) {
    return "gc-stats";
  } else if (al_equal(a, "--opt")) {
    return "opt";
  } else if (al_equal(a, "--opt-stats")) {
    return "opt-stats";
  } else if (al_equal(a, "--lean")) {
    return "lean";
  } else if (al_equal(a, "--annotate")) {
    return "annotate";
  } else if (al_equal(a, "--fmt")) {
    return "fmt";
  } else if (al_equal(a, "--no-letstar")) {
    return "no-letstar";
  } else if (al_equal(a, "--no-thread")) {
    return "no-thread";
  } else if (al_equal(a, "--no-cond")) {
    return "no-cond";
  } else if (al_equal(a, "--no-and")) {
    return "no-and";
  } else if (al_equal(a, "--stats")) {
    return "stats";
  } else if (al_equal(a, "--profile")) {
    return "profile";
  } else if (al_equal(a, "-g") || al_equal(a, "--debug-info")) {
    return "debug-info";
  } else if (al_equal(a, "-Werror") || al_equal(a, "--warn-error")) {
    return "warn-error";
  } else if (al_equal(a, "--alien-s")) {
    return "alien-s";
  } else if (al_equal(a, "--allow-priv-isa")) {
    return "allow-priv-isa";
  } else if (al_equal(a, "--allow-fp-simd")) {
    return "allow-fp-simd";
  } else if (al_equal(a, "--standalone-leaves")) {
    return "standalone-leaves";
  } else if (al_equal(a, "--emit-prelude")) {
    return "emit-prelude";
  } else if (al_equal(a, "--import-prelude")) {
    return "import-prelude";
  } else if (al_equal(a, "--model-unchecked-as-checked")) {
    return "model-unchecked-as-checked";
  } else if (al_equal(a, "--check")) {
    return "check";
  } else if (al_equal(a, "--verify-lean")) {
    return "verify-lean";
  } else {
    return nullptr;
  }
}

/// Map simple string-valued CLI flags to their options map key, or nil when not a simple string flag.
// local
[[nodiscard]] AlVal xac_str_flag_key(std::string a) {
  if (al_equal(a, "--file")) {
    return "file";
  } else if (al_equal(a, "--aln-manifest")) {
    return "manifest";
  } else if (al_equal(a, "--jit-aln")) {
    return "jit-aln";
  } else if (al_equal(a, "--daemon-input")) {
    return "daemon-input";
  } else if (al_equal(a, "--daemon-dir")) {
    return "daemon-dir";
  } else if (al_equal(a, "--eval-fast")) {
    return "eval-fast";
  } else if (al_equal(a, "--verify-bin")) {
    return "verify-bin";
  } else if (al_equal(a, "--trace")) {
    return "trace";
  } else if (al_equal(a, "--bin") || al_equal(a, "--out-elf")) {
    return "bin";
  } else if (al_equal(a, "--out-obj")) {
    return "out-obj";
  } else if (al_equal(a, "--emit-header")) {
    return "emit-header";
  } else if (al_equal(a, "--emit-modulemap")) {
    return "emit-modulemap";
  } else if (al_equal(a, "--link-exe")) {
    return "link-exe";
  } else if (al_equal(a, "--link-shared")) {
    return "link-shared";
  } else if (al_equal(a, "--link-staticlib")) {
    return "link-staticlib";
  } else if (al_equal(a, "--soname")) {
    return "soname";
  } else if (al_equal(a, "--native-compiler") || al_equal(a, "--compiler")) {
    return "compiler";
  } else if (al_equal(a, "--xao-cache")) {
    return "xao-cache";
  } else if (al_equal(a, "--lib-dir")) {
    return "lib-dir";
  } else if (al_equal(a, "--xao-linker")) {
    return "xao-linker";
  } else if (al_equal(a, "--run") || al_equal(a, "--call")) {
    return "run";
  } else if (al_equal(a, "--args")) {
    return "args";
  } else if (al_equal(a, "--file-arg")) {
    return "file-arg";
  } else if (al_equal(a, "--aln-file-arg")) {
    return "aln-file-arg";
  } else if (al_equal(a, "--opt-laws")) {
    return "opt-laws";
  } else if (al_equal(a, "--opt-bin")) {
    return "opt-bin";
  } else if (al_equal(a, "--lean-module") || al_equal(a, "--module")) {
    return "lean-module";
  } else if (al_equal(a, "--lean-bin")) {
    return "lean-bin";
  } else if (al_equal(a, "--render-bin")) {
    return "render-bin";
  } else if (al_equal(a, "--fmt-bin")) {
    return "fmt-bin";
  } else if (al_equal(a, "--out-bin")) {
    return "out-bin";
  } else if (al_equal(a, "--emit-symmap")) {
    return "emit-symmap";
  } else if (al_equal(a, "--emit-mir")) {
    return "emit-mir";
  } else if (al_equal(a, "--base-addr")) {
    return "base-addr";
  } else if (al_equal(a, "--phys-addr")) {
    return "phys-addr";
  } else if (al_equal(a, "--entry")) {
    return "entry";
  } else if (al_equal(a, "--section")) {
    return "section";
  } else if (al_equal(a, "--sym-prefix")) {
    return "sym-prefix";
  } else if (al_equal(a, "--leaf-align")) {
    return "leaf-align";
  } else if (al_equal(a, "--trap-mode")) {
    return "trap-mode";
  } else if (al_equal(a, "--ir-verify-bin")) {
    return "ir-verify-bin";
  } else if (al_equal(a, "--roots")) {
    return "roots";
  } else if (al_equal(a, "--prelude-module")) {
    return "prelude-module";
  } else if (al_equal(a, "--mmio-model")) {
    return "mmio-model";
  } else if (al_equal(a, "--isa-oracle")) {
    return "isa-oracle";
  } else if (al_equal(a, "--lean-exe")) {
    return "lean-exe";
  } else {
    return nullptr;
  }
}

/// Consume and validate --wasm-min-pages / --wasm-max-pages as an integer in 1..65536.
[[nodiscard]] XacResult<AlVal> xac_take_wasm_pages(std::string flag, XacStrList rest, XacOpts opts, std::string key) {
  if (al_list_empty(rest)) {
    return al_cons(nullptr, al_cat("missing value for ", flag, " (expected integer 1..65536)"));
  } else {
    const auto raw = al_head(rest);
    const auto n = xac_parse_uint(raw);
    if ((!al_is_null(n)) && (n >= int64_t{1}) && (n <= int64_t{65536})) {
      return xac_parse_args_loop(al_tail(rest), al_put(opts, key, al_str(n)));
    } else {
      return al_cons(nullptr, al_cat(flag, " expects a page count from 1 to 65536, got: ", raw));
    }
  }
}

/// Consume and validate --wasm-stack-size as a KiB integer in 128..16384.
[[nodiscard]] XacResult<AlVal> xac_take_wasm_stack(std::string flag, XacStrList rest, XacOpts opts) {
  if (al_list_empty(rest)) {
    return al_cons(nullptr, al_cat("missing value for ", flag, " (expected integer KiB 128..16384)"));
  } else {
    const auto raw = al_head(rest);
    const auto n = xac_parse_uint(raw);
    if ((!al_is_null(n)) && (n >= int64_t{128}) && (n <= int64_t{16384})) {
      return xac_parse_args_loop(al_tail(rest), al_put(opts, "wasm-stack-size", al_str(n)));
    } else {
      return al_cons(nullptr, al_cat(flag, " expects a KiB stack size from 128 to 16384, got: ", raw));
    }
  }
}

/// Map one --warn category token to its bitmask (0 on unknown).
// local
[[nodiscard]] int64_t xac_warn_cat_bit(std::string val) {
  if (al_equal(val, "unused")) {
    return int64_t{1};
  } else if (al_equal(val, "shadow")) {
    return int64_t{2};
  } else if (al_equal(val, "unreachable")) {
    return int64_t{4};
  } else if (al_equal(val, "non-exhaustive")) {
    return int64_t{8};
  } else if (al_equal(val, "implicit-any")) {
    return int64_t{16};
  } else if (al_equal(val, "all")) {
    return int64_t{15};
  } else {
    return int64_t{0};
  }
}

/// Merge a comma-separated --warn list into `cur`, returning `(cons t mask)` or `(cons nil err)`.
// local
[[nodiscard]] XacResult<AlVal> xac_warn_parse_list(std::string val, int64_t i, int64_t n, int64_t cur) {
  const auto cm = al_string_find(val, ",", i);
  const auto end = al_if((cm < int64_t{0}), [&]() { return n; }, [&]() { return cm; });
  const auto tok = al_sub(val, i, end);
  const auto bit = xac_warn_cat_bit(tok);
  if (bit == int64_t{0}) {
    return al_cons(nullptr, al_cat("unknown --warn category (expected unused, shadow, unreachable, non-exhaustive, implicit-any, or all): ", tok));
  } else if (cm < int64_t{0}) {
    return al_cons(true, (cur | bit));
  } else {
    return xac_warn_parse_list(val, al_fx_add(cm, int64_t{1}), n, (cur | bit));
  }
}

/// Validate and merge one or more comma-separated --warn categories into the options warn-mask bitset.
// local
[[nodiscard]] XacResult<AlVal> xac_set_warn(std::string val, XacStrList rest, XacOpts opts) {
  const auto cur = al_map_get_or(opts, "warn-mask", int64_t{0});
  const auto r = xac_warn_parse_list(val, int64_t{0}, al_len(val), cur);
  if (al_truthy(al_head(r))) {
    return xac_parse_args_loop(rest, al_put(opts, "warn-mask", al_tail(r)));
  } else {
    return r;
  }
}

/// Consume the argument following --warn and merge it into the options warn-mask bitset.
// local
[[nodiscard]] XacResult<AlVal> xac_take_warn(XacStrList rest, XacOpts opts) {
  if (al_list_empty(rest)) {
    return al_cons(nullptr, "missing value for --warn (expected unused, shadow, unreachable, non-exhaustive, implicit-any, or all)");
  } else {
    return xac_set_warn(al_head(rest), al_tail(rest), opts);
  }
}

/// Map unsigned-integer CLI flags to their options map key, or nil when not a simple uint flag.
// local
[[nodiscard]] AlVal xac_uint_flag_key(std::string a) {
  if (al_equal(a, "--timeout-ms")) {
    return "timeout-ms";
  } else if (al_equal(a, "--max-bytes")) {
    return "max-bytes";
  } else if (al_equal(a, "--max-steps")) {
    return "max-steps";
  } else if (al_equal(a, "--workers")) {
    return "workers";
  } else if (al_equal(a, "--bench")) {
    return "bench";
  } else {
    return nullptr;
  }
}

/// Parse all CLI argv tokens into a HAMT options map, rejecting unknown flags and post-'--' args.
[[nodiscard]] XacResult<AlVal> xac_parse_args_loop(XacStrList args, XacOpts opts) {
  if (al_list_empty(args)) {
    return al_cons(true, opts);
  } else {
    const auto a = al_head(args);
    const auto rest = al_tail(args);
    const auto bk = xac_bool_flag_key(a);
    const auto sk = al_if(al_is_null(bk), [&]() { return xac_str_flag_key(a); }, [&]() { return nullptr; });
    const auto uk = al_if((al_is_null(bk) && al_is_null(sk)), [&]() { return xac_uint_flag_key(a); }, [&]() { return nullptr; });
    if (!al_is_null(bk)) {
      return xac_parse_args_loop(rest, al_put(opts, bk, true));
    } else if (!al_is_null(sk)) {
      return xac_take_str(a, rest, opts, sk);
    } else if (!al_is_null(uk)) {
      return xac_take_uint(a, rest, opts, uk);
    } else if (al_equal(a, "--assemble")) {
      return xac_take_assemble(rest, opts);
    } else if (al_equal(a, "--mod-cache")) {
      return xac_take_mod_cache(rest, opts);
    } else if (al_equal(a, "--setup-git-diff")) {
      return xac_take_git_diff(rest, opts);
    } else if (al_equal(a, "--caps")) {
      return xac_take_caps(rest, opts);
    } else if (al_equal(a, "--acr")) {
      return xac_parse_args_loop(rest, al_put(al_put(opts, "acr", true), "runtime-set", true));
    } else if (al_equal(a, "--runtime")) {
      return xac_take_runtime(rest, opts);
    } else if (xac_starts_with_p(a, "--runtime=")) {
      return xac_set_runtime(al_sub(a, int64_t{10}, al_len(a)), rest, opts);
    } else if (xac_starts_with_p(a, "--fp-contract=")) {
      return xac_set_fp_contract(al_sub(a, int64_t{14}, al_len(a)), rest, opts);
    } else if (al_equal(a, "--diag-format")) {
      return xac_take_diag_format(rest, opts);
    } else if (xac_starts_with_p(a, "--diag-format=")) {
      return xac_set_diag_format(al_sub(a, int64_t{14}, al_len(a)), rest, opts);
    } else if (al_equal(a, "--warn")) {
      return xac_take_warn(rest, opts);
    } else if (xac_starts_with_p(a, "--warn=")) {
      return xac_set_warn(al_sub(a, int64_t{7}, al_len(a)), rest, opts);
    } else if (al_equal(a, "--acr-workers")) {
      return xac_take_acr_workers(rest, opts);
    } else if (xac_starts_with_p(a, "--acr-workers=")) {
      return xac_set_acr_workers(al_sub(a, int64_t{14}, al_len(a)), rest, opts);
    } else if (al_equal(a, "--target")) {
      return xac_take_target(rest, opts);
    } else if (al_equal(a, "--wasm-min-pages")) {
      return xac_take_wasm_pages(a, rest, opts, "wasm-min-pages");
    } else if (al_equal(a, "--wasm-max-pages")) {
      return xac_take_wasm_pages(a, rest, opts, "wasm-max-pages");
    } else if (al_equal(a, "--wasm-stack-size")) {
      return xac_take_wasm_stack(a, rest, opts);
    } else if (al_equal(a, "--a64-lse")) {
      return xac_parse_args_loop(rest, al_put(opts, "a64-lse", "on"));
    } else if (al_equal(a, "--no-a64-lse")) {
      return xac_parse_args_loop(rest, al_put(opts, "a64-lse", "off"));
    } else if (al_equal(a, "--a64-dotprod")) {
      return xac_parse_args_loop(rest, al_put(opts, "a64-dotprod", "on"));
    } else if (al_equal(a, "--no-a64-dotprod")) {
      return xac_parse_args_loop(rest, al_put(opts, "a64-dotprod", "off"));
    } else if (al_equal(a, "--lib-prefix")) {
      return xac_take_lib_prefix(rest, opts);
    } else if (al_equal(a, "--lib-tc")) {
      return xac_take_lib_tc(rest, opts);
    } else if (xac_starts_with_p(a, "--lib-tc=")) {
      return xac_set_lib_tc(al_sub(a, int64_t{9}, al_len(a)), rest, opts);
    } else if (al_equal(a, "--android-api")) {
      return xac_take_android_api(rest, opts);
    } else if (al_equal(a, "--minos")) {
      return xac_take_apple_ver(a, rest, opts, "minos");
    } else if (al_equal(a, "--sdk-version")) {
      return xac_take_apple_ver(a, rest, opts, "sdk-version");
    } else if (al_equal(a, "--link-lib")) {
      return xac_take_link_arg(a, rest, opts, "link-libs-rev");
    } else if (al_equal(a, "--link-dir")) {
      return xac_take_link_arg(a, rest, opts, "link-dirs-rev");
    } else if (al_equal(a, "--debug-prefix-map")) {
      return xac_take_link_arg(a, rest, opts, "debug-prefix-map-rev");
    } else if (al_equal(a, "--quoted-def")) {
      return xac_take_rep_str(a, rest, opts, "quoted-defs-rev");
    } else if (al_equal(a, "--source")) {
      return xac_take_rep_str(a, rest, opts, "sources-rev");
    } else if (al_equal(a, "--gc-size")) {
      return xac_take_gc_size(a, rest, opts);
    } else if (al_equal(a, "--gc-max-heap")) {
      return xac_take_gc_bytes(a, rest, opts, "gc-max-heap");
    } else if (al_equal(a, "--lean-out") || al_equal(a, "--out") || al_equal(a, "--render-out")) {
      const auto prev = al_get(opts, "lean-out-flag");
      const auto flg = al_if(((!al_is_null(prev)) && (!(al_equal(prev, "--out")))), [&]() { return prev; }, [&]() { return a; });
      return xac_take_str(a, rest, al_put(opts, "lean-out-flag", flg), "lean-out");
    } else if (al_equal(a, "--render")) {
      return xac_take_render(rest, opts);
    } else if (al_equal(a, "--fmt-in-place") || al_equal(a, "-i")) {
      return xac_parse_args_loop(rest, al_put(al_put(opts, "fmt", true), "fmt-in-place", true));
    } else if (al_equal(a, "--fmt-check")) {
      return xac_parse_args_loop(rest, al_put(al_put(opts, "fmt", true), "fmt-check", true));
    } else if (al_equal(a, "--shake")) {
      return xac_parse_args_loop(rest, al_put(al_put(opts, "shake", true), "no-shake", nullptr));
    } else if (al_equal(a, "--no-shake")) {
      return xac_parse_args_loop(rest, al_put(al_put(opts, "shake", nullptr), "no-shake", true));
    } else if (al_equal(a, "-O0") || al_equal(a, "--O0")) {
      return xac_parse_args_loop(
        rest,
        al_put(al_put(al_put(al_put(opts, "o0", true), "o2", nullptr), "opt-size", nullptr), "o1-set", nullptr)
      );
    } else if (al_equal(a, "-O1") || al_equal(a, "--O1")) {
      return xac_parse_args_loop(
        rest,
        al_put(al_put(al_put(al_put(opts, "o0", nullptr), "o2", nullptr), "opt-size", nullptr), "o1-set", true)
      );
    } else if (al_equal(a, "-O2") || al_equal(a, "--O2")) {
      return xac_parse_args_loop(
        rest,
        al_put(al_put(al_put(opts, "o0", nullptr), "o2", true), "opt-size", nullptr)
      );
    } else if (al_equal(a, "-Os") || al_equal(a, "--Os")) {
      return xac_parse_args_loop(
        rest,
        al_put(al_put(al_put(opts, "o0", nullptr), "o2", true), "opt-size", true)
      );
    } else if (al_equal(a, "--profile-json")) {
      return xac_parse_args_loop(rest, al_put(al_put(opts, "profile", true), "profile-json", true));
    } else if (al_equal(a, "--")) {
      if (al_list_empty(rest)) {
        return al_cons(true, opts);
      } else {
        return al_cons(nullptr, al_cat("arguments after -- are not supported (they would be silently ignored): ", al_head(rest), " (use --args for function arguments)"));
      }
    } else {
      return al_cons(nullptr, al_cat("unknown argument: ", a));
    }
  }
}

/// Return true when a numeric option string parses to a strictly positive integer.
[[nodiscard]] bool xac_pos_uint_str(AlVal s) {
  if (al_is_null(s)) {
    return false;
  } else {
    const auto v = xac_parse_uint(s);
    return ((!al_is_null(v)) && (v > int64_t{0}));
  }
}

/// Prepend a flag/value pair onto a reversed argv accumulator when val is non-nil.
[[nodiscard]] XacStrList xac_push_opt_kv(XacStrList rev, std::string flag, AlVal val) {
  if (al_is_null(val)) {
    return rev;
  } else {
    return al_cons(val, al_cons(flag, rev));
  }
}

/// Prepend a boolean flag onto a reversed argv accumulator when enabled.
[[nodiscard]] XacStrList xac_push_opt_flag(XacStrList rev, std::string flag, AlVal on) {
  if (al_is_null(on)) {
    return rev;
  } else {
    return al_cons(flag, rev);
  }
}

/// Append execution-time flags (--args, --file-arg, --bench, GC, profiling) to a compiled binary command.
[[nodiscard]] XacStrList xac_append_run_flags(XacStrList base_cmd, XacOpts opts) {
  const auto r0 = al_reverse(base_cmd);
  const auto r1 = xac_push_opt_kv(r0, "--args", al_get(opts, "args"));
  const auto r2 = xac_push_opt_kv(r1, "--file-arg", al_get(opts, "file-arg"));
  const auto r3 = xac_push_opt_kv(r2, "--aln-file-arg", al_get(opts, "aln-file-arg"));
  const auto r4 = xac_push_opt_flag(r3, "--raw", al_get(opts, "raw"));
  const auto r5 = xac_push_opt_flag(r4, "--format-program", al_get(opts, "format-program"));
  const auto bench_s = al_get(opts, "bench");
  const auto r6 = al_if(xac_pos_uint_str(bench_s), [&]() { return xac_push_opt_kv(r5, "--bench", bench_s); }, [&]() { return r5; });
  const auto r7 = xac_push_opt_flag(r6, "--gc-stats", al_get(opts, "gc-stats"));
  const auto gcsz_s = al_get(opts, "gc-size");
  const auto r8 = al_if(xac_pos_uint_str(gcsz_s), [&]() { return xac_push_opt_kv(r7, "--gc-size", gcsz_s); }, [&]() { return r7; });
  const auto r9 = [&]() -> AlVal {
    if (al_truthy(al_get(opts, "profile-json"))) {
      return xac_push_opt_flag(r8, "--profile-json", true);
    } else if (al_truthy(al_get(opts, "profile"))) {
      return xac_push_opt_flag(r8, "--profile", true);
    } else {
      return r8;
    }
  }();
  return al_reverse(r9);
}

/// True when identifier name should be ignored by unused/shadow warnings (_-prefixed or keywords).
// local
[[nodiscard]] bool xac_warn_ignored_p(std::string s) {
  return ((al_len(s) == int64_t{0}) ||
    (al_at_c<0>(s) == int64_t{95}) ||
    al_equal(s, "&rest") ||
    al_equal(s, "->") ||
    al_equal(s, "t") ||
    al_equal(s, "nil"));
}

/// Lowercased symbol string for non-nil symbols, or "" for all other values.
// local
[[nodiscard]] std::string xac_warn_sym_str(AlVal x) {
  if (al_is_sym(x) && (!al_is_null(x))) {
    return al_string_downcase(al_str(x));
  } else {
    return "";
  }
}

/// Lowercased head symbol name of a pair form, or "".
// local
[[nodiscard]] std::string xac_warn_head(AlVal f) {
  if (al_is_pair(f)) {
    return xac_warn_sym_str(al_head(f));
  } else {
    return "";
  }
}

/// Extract lowercased definition name from `foo` or `(foo a !e)`.
// local
[[nodiscard]] std::string xac_warn_def_name(AlVal hdr) {
  if (al_is_sym(hdr) && (!al_is_null(hdr))) {
    return al_string_downcase(al_str(hdr));
  } else if (al_is_pair(hdr)) {
    return xac_warn_sym_str(al_head(hdr));
  } else {
    return "";
  }
}

/// Extract binder symbol name from `x` or `(x T)`.
// local
[[nodiscard]] std::string xac_warn_binder_name(AlVal b) {
  if (al_is_sym(b) && (!al_is_null(b))) {
    return al_string_downcase(al_str(b));
  } else if (al_is_pair(b)) {
    return xac_warn_sym_str(al_head(b));
  } else {
    return "";
  }
}

/// Add parameter names from a parameter list into `env`.
// local
[[nodiscard]] XacStrSet xac_warn_bind_params(AlVal ps, XacStrSet env) {
  if (!al_is_pair(ps)) {
    return env;
  } else {
    const auto nm = xac_warn_binder_name(al_head(ps));
    return xac_warn_bind_params(
      al_tail(ps),
      al_if((al_equal(nm, "") || al_equal(nm, "&rest")), [&]() { return env; }, [&]() { return al_put(env, nm, true); })
    );
  }
}

/// True when every element of `xs` is a `!`-prefixed capability/effect symbol (e.g. `(!io !fs)`).
// local
[[nodiscard]] bool xac_warn_eff_list_loop(AlVal xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return false;
  } else {
    const auto s = xac_warn_sym_str(al_head(xs));
    if ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{33})) {
      return xac_warn_eff_list_loop(al_tail(xs));
    } else {
      return false;
    }
  }
}

/// True when `xs` is a non-empty proper list of `!`-prefixed effect symbols, never a function call like `(!fn x)`.
// local
[[nodiscard]] bool xac_warn_eff_list_p(AlVal xs) {
  if (!al_is_pair(xs)) {
    return false;
  } else {
    return xac_warn_eff_list_loop(xs);
  }
}

/// Skip an optional `-> RetType` before a lambda body: lambdas take no body effect tag, so a leading `!x` or `(!f !x)` is an expression.
// local
[[nodiscard]] AlVal xac_warn_skip_ret(AlVal body) {
  if (al_is_pair(body) &&
    al_equal(xac_warn_sym_str(al_head(body)), "->") &&
    al_is_pair(al_tail(body))) {
    return al_tail(al_tail(body));
  } else {
    return body;
  }
}

/// Skip optional `-> RetType` and optional effect tag (`!io` or `(!io !fs)`) before a function body.
// local
[[nodiscard]] AlVal xac_warn_skip_ret_eff(AlVal body) {
  const auto b1 = [&]() -> AlVal {
    if (al_is_pair(body) &&
      al_equal(xac_warn_sym_str(al_head(body)), "->") &&
      al_is_pair(al_tail(body))) {
      return al_tail(al_tail(body));
    } else {
      return body;
    }
  }();
  const auto h = al_if(al_is_pair(b1), [&]() { return al_head(b1); }, [&]() { return nullptr; });
  const auto hs = xac_warn_sym_str(h);
  const auto is_eff = (((al_len(hs) > int64_t{1}) && (al_at_c<0>(hs) == int64_t{33})) || xac_warn_eff_list_p(h));
  if (al_truthy(is_eff) && al_is_pair(al_tail(b1))) {
    return al_tail(b1);
  } else {
    return b1;
  }
}

/// Push all elements of a list onto worklist `stk`.
// local
[[nodiscard]] std::vector<AlVal> xac_warn_push_list(AlVal xs, std::vector<AlVal> stk) {
  if (!al_is_pair(xs)) {
    return stk;
  } else {
    return xac_warn_push_list(al_tail(xs), al_cons(al_head(xs), stk));
  }
}

/// Push all elements of vector `v` from `i` to `n` onto worklist `stk`.
// local
[[nodiscard]] std::vector<AlVal> xac_warn_push_vec(std::vector<AlVal> v, int64_t i, int64_t n, std::vector<AlVal> stk) {
  if (i >= n) {
    return stk;
  } else {
    return xac_warn_push_vec(v, al_fx_add(i, int64_t{1}), n, al_cons(al_at(v, i), stk));
  }
}

/// Collect every symbol token appearing in `stk` (including quoted/quasiquoted forms) plus `alias/` prefixes.
/// Index of the last `/` byte in `s`, or -1 when absent.
// local
[[nodiscard]] int64_t xac_warn_last_slash(std::string s, int64_t i, int64_t n, int64_t last) {
  if (i >= n) {
    return last;
  } else {
    return xac_warn_last_slash(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      ((al_at(s, i) == int64_t{47}) ? i : last)
    );
  }
}

/// Collect every symbol token appearing in `stk` (including quoted/quasiquoted forms) plus module qualifiers.
// local
[[nodiscard]] XacStrSet xac_warn_collect_syms_stk(std::vector<AlVal> stk, XacStrSet acc) {
  if (al_list_empty(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    const auto rest = al_tail(stk);
    if (al_is_sym(x) && (!al_is_null(x))) {
      const auto s = al_string_downcase(al_str(x));
      const auto sl = xac_warn_last_slash(s, int64_t{0}, al_len(s), int64_t{-1});
      const auto a1 = al_put(acc, s, true);
      const auto a2 = al_if((sl > int64_t{0}), [&]() { return al_put(a1, al_cat("@pfx:", al_sub(s, int64_t{0}, al_fx_add(sl, int64_t{1}))), true); }, [&]() { return a1; });
      return xac_warn_collect_syms_stk(rest, a2);
    } else if (al_is_pair(x)) {
      return xac_warn_collect_syms_stk(al_cons(al_head(x), al_cons(al_tail(x), rest)), acc);
    } else if (al_is_vec(x)) {
      return xac_warn_collect_syms_stk(xac_warn_push_vec(x, int64_t{0}, al_len(x), rest), acc);
    } else {
      return xac_warn_collect_syms_stk(rest, acc);
    }
  }
}

/// Increment counts in `cnts` for every key in `ks`.
// local
[[nodiscard]] XacStrIntMap xac_warn_bump_counts(XacStrList ks, XacStrIntMap cnts) {
  if (al_list_empty(ks)) {
    return cnts;
  } else {
    const auto k = al_head(ks);
    return xac_warn_bump_counts(
      al_tail(ks),
      al_put(cnts, k, al_fx_add(al_map_get_or(cnts, k, int64_t{0}), int64_t{1}))
    );
  }
}

/// Flatten top-level forms (unpacking `(module M ...)` bodies) while collecting `(export ...)` symbols.
// local
[[nodiscard]] std::pair<std::vector<AlVal>, XacStrSet> xac_warn_flatten_top(AlVal forms, std::vector<AlVal> acc, XacStrSet exps) {
  if (!al_is_pair(forms)) {
    return std::pair<std::vector<AlVal>, XacStrSet>{al_reverse(acc), exps};
  } else {
    const auto f = al_head(forms);
    const auto h = xac_warn_head(f);
    if (al_equal(h, "module") && al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f)))) {
      return xac_warn_flatten_top(al_append(al_tail(al_tail(f)), al_tail(forms)), acc, exps);
    } else if (al_equal(h, "export")) {
      return xac_warn_flatten_top(
        al_tail(forms),
        al_cons(f, acc),
        xac_warn_collect_syms_stk(al_tail(f), exps)
      );
    } else {
      return xac_warn_flatten_top(al_tail(forms), al_cons(f, acc), exps);
    }
  }
}

/// Build per-form symbol presence counts across all non-import top-level forms so imports never self-count.
// local
[[nodiscard]] XacStrIntMap xac_warn_count_forms(std::vector<AlVal> forms, XacStrIntMap cnts) {
  if (al_list_empty(forms)) {
    return cnts;
  } else if (al_equal(xac_warn_head(al_head(forms)), "import")) {
    return xac_warn_count_forms(al_tail(forms), cnts);
  } else {
    const auto fset = xac_warn_collect_syms_stk(std::vector<AlVal>{al_head(forms)}, {});
    return xac_warn_count_forms(al_tail(forms), xac_warn_bump_counts(al_map_keys(fset), cnts));
  }
}

/// True when any symbol in `:only` list `xs` appears in at least one non-import top-level form.
// local
[[nodiscard]] bool xac_warn_any_only_used_p(AlVal xs, XacStrIntMap cnts) {
  if (!al_is_pair(xs)) {
    return false;
  } else {
    const auto nm = xac_warn_sym_str(al_head(xs));
    if ((al_len(nm) > int64_t{0}) && (al_map_get_or(cnts, nm, int64_t{0}) > int64_t{0})) {
      return true;
    } else {
      return xac_warn_any_only_used_p(al_tail(xs), cnts);
    }
  }
}

/// Inspect one `(import ...)` form and return a warning tuple `(vec "unused" sym msg "" 'import)` or nil.
// local
[[nodiscard]] AlVal xac_warn_check_import(AlVal f, XacStrIntMap cnts, XacStrSet exps) {
  if (!(al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f))))) {
    return nullptr;
  } else {
    const auto mod_nm = xac_warn_sym_str(al_nth(int64_t{1}, f));
    const auto kw = xac_warn_sym_str(al_nth(int64_t{2}, f));
    const auto arg = al_if(al_is_pair(al_tail(al_tail(al_tail(f)))), [&]() { return al_nth(int64_t{3}, f); }, [&]() { return nullptr; });
    if (al_equal(kw, ":as")) {
      const auto al = xac_warn_sym_str(arg);
      if ((!xac_warn_ignored_p(al)) &&
        (al_map_get_or(cnts, al_cat("@pfx:", al, "/"), int64_t{0}) == int64_t{0}) &&
        (!(al_has(exps, al)))) {
        return std::vector<AlVal>{
          "unused",
          mod_nm,
          al_cat("unused import '", mod_nm, "' (alias '", al, "')"),
          "",
          al_sym("import"),
        };
      } else {
        return nullptr;
      }
    } else if (al_equal(kw, ":only") && al_is_pair(arg)) {
      if ((!(xac_warn_any_only_used_p(arg, cnts))) &&
        (al_map_get_or(cnts, al_cat("@pfx:", mod_nm, "/"), int64_t{0}) == int64_t{0})) {
        return std::vector<AlVal>{
          "unused",
          mod_nm,
          al_cat("unused import '", mod_nm, "'"),
          "",
          al_sym("import"),
        };
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Check top-level private `def-`/`defun-local` definitions and explicit imports for unused items.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_warn_top_unused(std::vector<AlVal> forms, XacStrIntMap cnts, XacStrSet exps, std::vector<std::vector<AlVal>> acc) {
  if (al_list_empty(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    const auto h = xac_warn_head(f);
    if ((al_equal(h, "def-") || al_equal(h, "defun-local")) && al_is_pair(al_tail(f))) {
      const auto nm = xac_warn_def_name(al_nth(int64_t{1}, f));
      if ((!xac_warn_ignored_p(nm)) &&
        (!(al_equal(nm, "main"))) &&
        (!(al_equal(nm, "xa-cli-main"))) &&
        (!(al_has(exps, nm))) &&
        (al_map_get_or(cnts, nm, int64_t{0}) <= int64_t{1})) {
        return xac_warn_top_unused(
          al_tail(forms),
          cnts,
          exps,
          al_cons(std::vector<AlVal>{
            "unused",
            nm,
            al_cat("unused private function '", nm, "'"),
            "",
            al_sym("def"),
          }, acc)
        );
      } else {
        return xac_warn_top_unused(al_tail(forms), cnts, exps, acc);
      }
    } else if (al_equal(h, "import")) {
      const auto w = xac_warn_check_import(f, cnts, exps);
      return xac_warn_top_unused(
        al_tail(forms),
        cnts,
        exps,
        al_if(al_truthy(w), [&]() { return al_cons(w, acc); }, [&]() { return acc; })
      );
    } else {
      return xac_warn_top_unused(al_tail(forms), cnts, exps, acc);
    }
  }
}

/// Collect bare nullary constructor names from `(data TypeName Ctor1 (Ctor2 ...) ...)` clauses into `acc`.
// local
[[nodiscard]] XacStrSet xac_warn_add_data_ctors(AlVal cs, XacStrSet acc) {
  if (!al_is_pair(cs)) {
    return acc;
  } else {
    const auto c = al_head(cs);
    return xac_warn_add_data_ctors(
      al_tail(cs),
      al_if((al_is_sym(c) && (!al_is_null(c))), [&]() { return al_put(acc, al_string_downcase(al_str(c)), true); }, [&]() { return acc; })
    );
  }
}

/// Collect all nullary `(data ...)` constructor names declared in `forms` into a lowercase name set.
// local
[[nodiscard]] XacStrSet xac_warn_collect_ctors(std::vector<AlVal> forms, XacStrSet acc) {
  if (al_list_empty(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto h = xac_warn_head(f);
    if (al_equal(h, "data") && al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f)))) {
      return xac_warn_collect_ctors(
        al_tail(forms),
        xac_warn_add_data_ctors(al_tail(al_tail(f)), acc)
      );
    } else {
      return xac_warn_collect_ctors(al_tail(forms), acc);
    }
  }
}

/// True when symbol `p` in a `match` pattern binds a local variable (not wildcard, bool, keyword, qualified, or nullary ctor).
// local
[[nodiscard]] bool xac_warn_pat_var_p(AlVal p, XacStrSet ctors) {
  if (!(al_is_sym(p) && (!al_is_null(p)))) {
    return false;
  } else {
    const auto raw = al_str(p);
    if (al_len(raw) == int64_t{0}) {
      return false;
    } else {
      const auto c0 = al_at_c<0>(raw);
      const auto low = al_string_downcase(raw);
      return ((!(c0 == int64_t{58})) &&
        (al_string_find(raw, "/", int64_t{0}) < int64_t{0}) &&
        (!(al_has(ctors, low))) &&
        (!(al_equal(low, "_"))) &&
        (!(al_equal(low, "t"))) &&
        (!(al_equal(low, "nil"))) &&
        (!(al_equal(low, "else"))) &&
        (!(al_equal(low, "&rest"))));
    }
  }
}

/// Extract binders and sub-patterns from `(record ...)` field specs, ignoring `:opt` default expressions.
// local
[[nodiscard]] std::pair<std::vector<AlVal>, XacStrSet> xac_warn_bind_rec_fields(AlVal fs, std::vector<AlVal> stk, XacStrSet env) {
  if (!al_is_pair(fs)) {
    return std::pair<std::vector<AlVal>, XacStrSet>{stk, env};
  } else {
    const auto f = al_head(fs);
    if (!al_is_pair(f)) {
      return xac_warn_bind_rec_fields(al_tail(fs), stk, env);
    } else {
      const auto ks = xac_warn_sym_str(al_head(f));
      const auto r = al_tail(f);
      if (al_is_null(r)) {
        const auto e1 = al_if(((al_len(ks) > int64_t{1}) && (al_at_c<0>(ks) == int64_t{58})), [&]() { return al_put(env, al_sub(ks, int64_t{1}, al_len(ks)), true); }, [&]() { return env; });
        return xac_warn_bind_rec_fields(al_tail(fs), stk, e1);
      } else if (al_equal(xac_warn_sym_str(al_head(r)), ":opt") && al_is_pair(al_tail(r))) {
        return xac_warn_bind_rec_fields(al_tail(fs), al_cons(al_nth(int64_t{1}, r), stk), env);
      } else {
        return xac_warn_bind_rec_fields(al_tail(fs), al_cons(al_head(r), stk), env);
      }
    }
  }
}

/// Collect `:opt` default expressions and nested sub-patterns from `(record ...)` field specs.
// local
[[nodiscard]] std::pair<std::vector<AlVal>, std::vector<AlVal>> xac_warn_rec_dflts(AlVal fs, std::vector<AlVal> stk, std::vector<AlVal> acc) {
  if (!al_is_pair(fs)) {
    return std::pair<std::vector<AlVal>, std::vector<AlVal>>{stk, acc};
  } else {
    const auto f = al_head(fs);
    if (al_is_pair(f) && al_is_pair(al_tail(f))) {
      const auto r = al_tail(f);
      if (al_equal(xac_warn_sym_str(al_head(r)), ":opt") && al_is_pair(al_tail(r))) {
        const auto acc1 = al_if(al_is_pair(al_tail(al_tail(r))), [&]() { return al_cons(al_nth(int64_t{2}, r), acc); }, [&]() { return acc; });
        return xac_warn_rec_dflts(al_tail(fs), al_cons(al_nth(int64_t{1}, r), stk), acc1);
      } else {
        return xac_warn_rec_dflts(al_tail(fs), al_cons(al_head(r), stk), acc);
      }
    } else {
      return xac_warn_rec_dflts(al_tail(fs), stk, acc);
    }
  }
}

/// Collect all `:opt` default expressions embedded in `(record ...)` patterns so free-var and shadow walks visit them.
// local
[[nodiscard]] std::vector<AlVal> xac_warn_collect_pat_dflts(std::vector<AlVal> stk, std::vector<AlVal> acc) {
  if (al_list_empty(stk)) {
    return acc;
  } else {
    const auto p = al_head(stk);
    const auto rest = al_tail(stk);
    if (!al_is_pair(p)) {
      return xac_warn_collect_pat_dflts(rest, acc);
    } else {
      const auto h = xac_warn_sym_str(al_head(p));
      if (al_equal(h, "quote") || al_equal(h, "quasiquote")) {
        return xac_warn_collect_pat_dflts(rest, acc);
      } else if (al_equal(h, ":")) {
        return xac_warn_collect_pat_dflts(
          al_if(al_is_pair(al_tail(p)), [&]() { return al_cons(al_nth(int64_t{1}, p), rest); }, [&]() { return rest; }),
          acc
        );
      } else if (al_equal(h, "record")) {
        const auto r = xac_warn_rec_dflts(al_tail(p), rest, acc);
        return xac_warn_collect_pat_dflts(al_head(r), al_tail(r));
      } else {
        return xac_warn_collect_pat_dflts(xac_warn_push_list(al_tail(p), rest), acc);
      }
    }
  }
}

/// Bind pattern variables from a `match` pattern into `env`.
// local
[[nodiscard]] XacStrSet xac_warn_bind_pat_stk(std::vector<AlVal> stk, XacStrSet ctors, XacStrSet env) {
  if (al_list_empty(stk)) {
    return env;
  } else {
    const auto p = al_head(stk);
    const auto rest = al_tail(stk);
    if (xac_warn_pat_var_p(p, ctors)) {
      return xac_warn_bind_pat_stk(rest, ctors, al_put(env, al_string_downcase(al_str(p)), true));
    } else if (al_is_pair(p)) {
      const auto h = xac_warn_sym_str(al_head(p));
      if (al_equal(h, "quote") || al_equal(h, "quasiquote")) {
        return xac_warn_bind_pat_stk(rest, ctors, env);
      } else if (al_equal(h, ":")) {
        return xac_warn_bind_pat_stk(
          al_if(al_is_pair(al_tail(p)), [&]() { return al_cons(al_nth(int64_t{1}, p), rest); }, [&]() { return rest; }),
          ctors,
          env
        );
      } else if (al_equal(h, "record")) {
        const auto r = xac_warn_bind_rec_fields(al_tail(p), rest, env);
        return xac_warn_bind_pat_stk(al_head(r), ctors, al_tail(r));
      } else {
        return xac_warn_bind_pat_stk(xac_warn_push_list(al_tail(p), rest), ctors, env);
      }
    } else {
      return xac_warn_bind_pat_stk(rest, ctors, env);
    }
  }
}

/// True when `target` is bound by any pair in `bnds` (let binding list).
// local
[[nodiscard]] bool xac_warn_bnds_bind_p(AlVal bnds, std::string target) {
  if (!al_is_pair(bnds)) {
    return false;
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) && al_equal(xac_warn_binder_name(al_head(b)), target)) {
      return true;
    } else {
      return xac_warn_bnds_bind_p(al_tail(bnds), target);
    }
  }
}

/// Push binding init expressions of `let` onto `stk` with `qq=0`.
// local
[[nodiscard]] std::vector<AlVal> xac_warn_push_let_inits(AlVal bnds, std::vector<AlVal> stk) {
  if (!al_is_pair(bnds)) {
    return stk;
  } else {
    const auto b = al_head(bnds);
    return xac_warn_push_let_inits(
      al_tail(bnds),
      al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_cons(al_cons(al_nth(int64_t{1}, b), int64_t{0}), stk); }, [&]() { return stk; })
    );
  }
}

/// Push `let*` init expressions (and `body` if `target` is never rebound) onto `stk` until `target` is shadowed.
// local
[[nodiscard]] std::vector<AlVal> xac_warn_push_letstar_free(AlVal bnds, AlVal body, std::string target, std::vector<AlVal> stk) {
  if (!al_is_pair(bnds)) {
    return xac_warn_push_qlist(body, int64_t{0}, stk);
  } else {
    const auto b = al_head(bnds);
    const auto s1 = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_cons(al_cons(al_nth(int64_t{1}, b), int64_t{0}), stk); }, [&]() { return stk; });
    if (al_is_pair(b) && al_equal(xac_warn_binder_name(al_head(b)), target)) {
      return s1;
    } else {
      return xac_warn_push_letstar_free(al_tail(bnds), body, target, s1);
    }
  }
}

/// Push list elements paired with quasiquote depth `qq` onto `stk`.
// local
[[nodiscard]] std::vector<AlVal> xac_warn_push_qlist(AlVal xs, int64_t qq, std::vector<AlVal> stk) {
  if (!al_is_pair(xs)) {
    return stk;
  } else {
    return xac_warn_push_qlist(al_tail(xs), qq, al_cons(al_cons(al_head(xs), qq), stk));
  }
}

/// Push `case` clause body expressions onto `stk`, skipping quoted key datums.
// local
[[nodiscard]] std::vector<AlVal> xac_warn_push_case_free(AlVal cls, std::vector<AlVal> stk) {
  if (!al_is_pair(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    return xac_warn_push_case_free(
      al_tail(cls),
      al_if((al_is_pair(cl) && al_is_pair(al_tail(cl))), [&]() { return xac_warn_push_qlist(al_tail(cl), int64_t{0}, stk); }, [&]() { return stk; })
    );
  }
}

/// Push `match` record-pattern defaults and non-shadowed clause bodies onto `stk`.
// local
[[nodiscard]] std::vector<AlVal> xac_warn_push_match_free(AlVal cls, std::string target, XacStrSet ctors, std::vector<AlVal> stk) {
  if (!al_is_pair(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl)) {
      const auto dflts = xac_warn_collect_pat_dflts(std::vector<AlVal>{al_head(cl)}, {});
      const auto s1 = xac_warn_push_qlist(dflts, int64_t{0}, stk);
      const auto s2 = al_if((!(al_has(xac_warn_bind_pat_stk(std::vector<AlVal>{al_head(cl)}, ctors, {}), target))), [&]() { return xac_warn_push_qlist(al_tail(cl), int64_t{0}, s1); }, [&]() { return s1; });
      return xac_warn_push_match_free(al_tail(cls), target, ctors, s2);
    } else {
      return xac_warn_push_match_free(al_tail(cls), target, ctors, stk);
    }
  }
}

/// Collect all locally defined `defmacro` names in `forms` into a lowercase name set.
// local
[[nodiscard]] XacStrSet xac_warn_collect_local_macros(std::vector<AlVal> forms, XacStrSet acc) {
  if (al_list_empty(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto h = xac_warn_head(f);
    if (al_equal(h, "defmacro") && al_is_pair(al_tail(f))) {
      const auto nm = xac_warn_def_name(al_nth(int64_t{1}, f));
      return xac_warn_collect_local_macros(
        al_tail(forms),
        al_if(al_equal(nm, ""), [&]() { return acc; }, [&]() { return al_put(acc, nm, true); })
      );
    } else {
      return xac_warn_collect_local_macros(al_tail(forms), acc);
    }
  }
}

/// Explicit-stack lexical free-variable check: true when `target` appears free in `stk` (or a local macro call could capture it).
// local
[[nodiscard]] bool xac_warn_free_stk(std::string target, std::pair<XacStrSet, XacStrSet> ctx, std::vector<AlVal> stk) {
  if (al_list_empty(stk)) {
    return false;
  } else {
    const auto it = al_head(stk);
    const auto ex = al_head(it);
    const auto qq = al_tail(it);
    const auto rest = al_tail(stk);
    if (al_is_sym(ex) && (!al_is_null(ex))) {
      if ((qq == int64_t{0}) && al_equal(al_string_downcase(al_str(ex)), target)) {
        return true;
      } else {
        return xac_warn_free_stk(target, ctx, rest);
      }
    } else if (!al_is_pair(ex)) {
      return xac_warn_free_stk(target, ctx, rest);
    } else {
      const auto h = xac_warn_sym_str(al_head(ex));
      const auto args = al_tail(ex);
      if ((qq == int64_t{0}) && al_equal(h, "quote")) {
        return xac_warn_free_stk(target, ctx, rest);
      } else if (al_equal(h, "quasiquote")) {
        return xac_warn_free_stk(
          target,
          ctx,
          xac_warn_push_qlist(args, al_fx_add(qq, int64_t{1}), rest)
        );
      } else if (al_equal(h, "unquote") || al_equal(h, "unquote-splicing")) {
        if (qq > int64_t{0}) {
          return xac_warn_free_stk(
            target,
            ctx,
            xac_warn_push_qlist(args, al_fx_sub(qq, int64_t{1}), rest)
          );
        } else {
          return xac_warn_free_stk(target, ctx, rest);
        }
      } else if (qq > int64_t{0}) {
        return xac_warn_free_stk(
          target,
          ctx,
          al_cons(al_cons(al_head(ex), qq), al_cons(al_cons(al_tail(ex), qq), rest))
        );
      } else if (al_has(al_head(ctx), h)) {
        return true;
      } else if ((al_equal(h, "let") || al_equal(h, "par-let")) && al_is_pair(args)) {
        const auto named = (al_equal(h, "let") &&
          al_is_sym(al_head(args)) &&
          (!al_is_null(al_head(args))) &&
          al_is_pair(al_tail(args)));
        const auto lname = al_if(al_truthy(named), [&]() { return xac_warn_sym_str(al_head(args)); }, [&]() { return ""; });
        const auto bnds = al_if(al_truthy(named), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
        const auto body = al_if(al_truthy(named), [&]() { return al_tail(al_tail(args)); }, [&]() { return al_tail(args); });
        const auto s1 = xac_warn_push_let_inits(bnds, rest);
        const auto s2 = al_if((al_equal(lname, target) || xac_warn_bnds_bind_p(bnds, target)), [&]() { return s1; }, [&]() { return xac_warn_push_qlist(body, int64_t{0}, s1); });
        return xac_warn_free_stk(target, ctx, s2);
      } else if (al_equal(h, "let*") && al_is_pair(args)) {
        return xac_warn_free_stk(
          target,
          ctx,
          xac_warn_push_letstar_free(al_head(args), al_tail(args), target, rest)
        );
      } else if (al_equal(h, "lambda") && al_is_pair(args)) {
        if (al_has(xac_warn_bind_params(al_head(args), {}), target)) {
          return xac_warn_free_stk(target, ctx, rest);
        } else {
          return xac_warn_free_stk(
            target,
            ctx,
            xac_warn_push_qlist(xac_warn_skip_ret(al_tail(args)), int64_t{0}, rest)
          );
        }
      } else if ((al_equal(h, "bind") || al_equal(h, "mv-let")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args))) {
        const auto s1 = al_cons(al_cons(al_nth(int64_t{1}, args), int64_t{0}), rest);
        const auto s2 = al_if(al_has(xac_warn_bind_params(al_head(args), {}), target), [&]() { return s1; }, [&]() { return xac_warn_push_qlist(al_tail(al_tail(args)), int64_t{0}, s1); });
        return xac_warn_free_stk(target, ctx, s2);
      } else if (al_equal(h, "case") && al_is_pair(args)) {
        return xac_warn_free_stk(
          target,
          ctx,
          al_cons(al_cons(al_head(args), int64_t{0}), xac_warn_push_case_free(al_tail(args), rest))
        );
      } else if ((al_equal(h, "match") || al_equal(h, "recv-match-timeout")) && al_is_pair(args)) {
        return xac_warn_free_stk(
          target,
          ctx,
          al_cons(al_cons(al_head(args), int64_t{0}), xac_warn_push_match_free(al_tail(args), target, al_tail(ctx), rest))
        );
      } else if (al_equal(h, "recv-match")) {
        return xac_warn_free_stk(
          target,
          ctx,
          xac_warn_push_match_free(args, target, al_tail(ctx), rest)
        );
      } else {
        return xac_warn_free_stk(target, ctx, xac_warn_push_qlist(ex, int64_t{0}, rest));
      }
    }
  }
}

/// Push `(vec expr env qq lenv)` frames for a list of expressions onto `stk`.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_warn_push_frames(AlVal xs, XacStrSet env, int64_t qq, XacStrSet lenv, std::vector<std::vector<AlVal>> stk) {
  if (!al_is_pair(xs)) {
    return stk;
  } else {
    return xac_warn_push_frames(
      al_tail(xs),
      env,
      qq,
      lenv,
      al_cons(std::vector<AlVal>{al_head(xs), env, qq, lenv}, stk)
    );
  }
}

/// Check all bindings of one `let`/`par-let` form for unused/shadow warnings and return `(vec body-env new-stk new-warns)`.
// local
[[nodiscard]] std::vector<AlVal> xac_warn_check_let(AlVal bnds, AlVal body, XacStrSet env, XacStrSet benv, XacStrSet lenv, XacStrSet blenv, int64_t mask, std::pair<XacStrSet, XacStrSet> ctx, std::string fn, std::string lbl, std::vector<std::vector<AlVal>> stk, std::vector<std::vector<AlVal>> warns) {
  if (!al_is_pair(bnds)) {
    return std::vector<AlVal>{
      benv,
      xac_warn_push_frames(body, benv, int64_t{0}, blenv, stk),
      warns,
    };
  } else {
    const auto b = al_head(bnds);
    if (!(al_is_pair(b) && al_is_pair(al_tail(b)))) {
      return xac_warn_check_let(
        al_tail(bnds),
        body,
        env,
        benv,
        lenv,
        blenv,
        mask,
        ctx,
        fn,
        lbl,
        stk,
        warns
      );
    } else {
      const auto nm = xac_warn_binder_name(al_head(b));
      const auto ign = xac_warn_ignored_p(nm);
      const auto stag = (al_has(lenv, nm) ? al_sym("shadow-local") : al_sym("shadow-param"));
      const auto w1 = [&]() -> AlVal {
        if ((!al_truthy(ign)) && (!((mask & int64_t{2}) == int64_t{0})) && al_has(env, nm)) {
          return al_cons(std::vector<AlVal>{
            "shadow",
            nm,
            al_cat("variable '", nm, "' shadows outer binding"),
            fn,
            stag,
          }, warns);
        } else {
          return warns;
        }
      }();
      const auto w2 = [&]() -> AlVal {
        if ((!al_truthy(ign)) &&
          (!((mask & int64_t{1}) == int64_t{0})) &&
          (!(xac_warn_free_stk(nm, ctx, xac_warn_push_qlist(body, int64_t{0}, {}))))) {
          return al_cons(std::vector<AlVal>{
            "unused",
            nm,
            al_cat("unused variable '", nm, "' in ", lbl),
            fn,
            al_sym("unused"),
          }, w1);
        } else {
          return w1;
        }
      }();
      const auto benv2 = al_if(al_equal(nm, ""), [&]() { return benv; }, [&]() { return al_put(benv, nm, true); });
      const auto blenv2 = al_if(al_equal(nm, ""), [&]() { return blenv; }, [&]() { return al_put(blenv, nm, true); });
      return xac_warn_check_let(
        al_tail(bnds),
        body,
        env,
        benv2,
        lenv,
        blenv2,
        mask,
        ctx,
        fn,
        lbl,
        al_cons(std::vector<AlVal>{al_nth(int64_t{1}, b), env, int64_t{0}, lenv}, stk),
        w2
      );
    }
  }
}

/// Check all bindings of one `let*` form sequentially for unused/shadow warnings and return `(vec new-stk new-warns)`.
// local
[[nodiscard]] std::vector<AlVal> xac_warn_check_letstar(AlVal bnds, AlVal body, XacStrSet env, XacStrSet lenv, int64_t mask, std::pair<XacStrSet, XacStrSet> ctx, std::string fn, std::vector<std::vector<AlVal>> stk, std::vector<std::vector<AlVal>> warns) {
  if (!al_is_pair(bnds)) {
    return std::vector<AlVal>{xac_warn_push_frames(body, env, int64_t{0}, lenv, stk), warns};
  } else {
    const auto b = al_head(bnds);
    if (!(al_is_pair(b) && al_is_pair(al_tail(b)))) {
      return xac_warn_check_letstar(al_tail(bnds), body, env, lenv, mask, ctx, fn, stk, warns);
    } else {
      const auto nm = xac_warn_binder_name(al_head(b));
      const auto ign = xac_warn_ignored_p(nm);
      const auto stag = (al_has(lenv, nm) ? al_sym("shadow-local") : al_sym("shadow-param"));
      const auto w1 = [&]() -> AlVal {
        if ((!al_truthy(ign)) && (!((mask & int64_t{2}) == int64_t{0})) && al_has(env, nm)) {
          return al_cons(std::vector<AlVal>{
            "shadow",
            nm,
            al_cat("variable '", nm, "' shadows outer binding"),
            fn,
            stag,
          }, warns);
        } else {
          return warns;
        }
      }();
      const auto w2 = [&]() -> AlVal {
        if ((!al_truthy(ign)) &&
          (!((mask & int64_t{1}) == int64_t{0})) &&
          (!(xac_warn_free_stk(nm, ctx, xac_warn_push_letstar_free(al_tail(bnds), body, nm, {}))))) {
          return al_cons(std::vector<AlVal>{
            "unused",
            nm,
            al_cat("unused variable '", nm, "' in let*"),
            fn,
            al_sym("unused"),
          }, w1);
        } else {
          return w1;
        }
      }();
      const auto env2 = al_if(al_equal(nm, ""), [&]() { return env; }, [&]() { return al_put(env, nm, true); });
      const auto lenv2 = al_if(al_equal(nm, ""), [&]() { return lenv; }, [&]() { return al_put(lenv, nm, true); });
      return xac_warn_check_letstar(
        al_tail(bnds),
        body,
        env2,
        lenv2,
        mask,
        ctx,
        fn,
        al_cons(std::vector<AlVal>{al_nth(int64_t{1}, b), env, int64_t{0}, lenv}, stk),
        w2
      );
    }
  }
}

/// Push `case` clause body frames onto `stk`, skipping quoted key datums.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_warn_push_case_frames(AlVal cls, XacStrSet env, XacStrSet lenv, std::vector<std::vector<AlVal>> stk) {
  if (!al_is_pair(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    return xac_warn_push_case_frames(
      al_tail(cls),
      env,
      lenv,
      al_if((al_is_pair(cl) && al_is_pair(al_tail(cl))), [&]() { return xac_warn_push_frames(al_tail(cl), env, int64_t{0}, lenv, stk); }, [&]() { return stk; })
    );
  }
}

/// Push `match` record-pattern defaults (in outer `env`/`lenv`) and clause bodies (with pattern vars bound) onto `stk`.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_warn_push_match_frames(AlVal cls, XacStrSet env, XacStrSet lenv, XacStrSet ctors, std::vector<std::vector<AlVal>> stk) {
  if (!al_is_pair(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl)) {
      const auto dflts = xac_warn_collect_pat_dflts(std::vector<AlVal>{al_head(cl)}, {});
      const auto s1 = xac_warn_push_frames(dflts, env, int64_t{0}, lenv, stk);
      const auto env2 = xac_warn_bind_pat_stk(std::vector<AlVal>{al_head(cl)}, ctors, env);
      const auto lenv2 = xac_warn_bind_pat_stk(std::vector<AlVal>{al_head(cl)}, ctors, lenv);
      return xac_warn_push_match_frames(
        al_tail(cls),
        env,
        lenv,
        ctors,
        xac_warn_push_frames(al_tail(cl), env2, int64_t{0}, lenv2, s1)
      );
    } else {
      return xac_warn_push_match_frames(al_tail(cls), env, lenv, ctors, stk);
    }
  }
}

/// Explicit-stack body walker collecting unused/shadow warnings for one function.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_warn_walk_fn(std::vector<std::vector<AlVal>> stk, int64_t mask, std::pair<XacStrSet, XacStrSet> ctx, std::string fn, std::vector<std::vector<AlVal>> warns) {
  if (al_list_empty(stk)) {
    return warns;
  } else {
    const auto fr = al_head(stk);
    const auto ex = al_at_c<0>(fr);
    const auto env = al_at_c<1>(fr);
    const auto qq = al_at_c<2>(fr);
    const auto lenv = al_at_c<3>(fr);
    const auto rest = al_tail(stk);
    if (!al_is_pair(ex)) {
      return xac_warn_walk_fn(rest, mask, ctx, fn, warns);
    } else {
      const auto h = xac_warn_sym_str(al_head(ex));
      const auto args = al_tail(ex);
      if ((qq == int64_t{0}) && al_equal(h, "quote")) {
        return xac_warn_walk_fn(rest, mask, ctx, fn, warns);
      } else if (al_equal(h, "quasiquote")) {
        return xac_warn_walk_fn(
          xac_warn_push_frames(args, env, al_fx_add(qq, int64_t{1}), lenv, rest),
          mask,
          ctx,
          fn,
          warns
        );
      } else if (al_equal(h, "unquote") || al_equal(h, "unquote-splicing")) {
        if (qq > int64_t{0}) {
          return xac_warn_walk_fn(
            xac_warn_push_frames(args, env, al_fx_sub(qq, int64_t{1}), lenv, rest),
            mask,
            ctx,
            fn,
            warns
          );
        } else {
          return xac_warn_walk_fn(rest, mask, ctx, fn, warns);
        }
      } else if (qq > int64_t{0}) {
        return xac_warn_walk_fn(
          al_cons(std::vector<AlVal>{al_head(ex), env, qq, lenv}, al_cons(std::vector<AlVal>{al_tail(ex), env, qq, lenv}, rest)),
          mask,
          ctx,
          fn,
          warns
        );
      } else if ((al_equal(h, "let") || al_equal(h, "par-let")) && al_is_pair(args)) {
        const auto named = (al_equal(h, "let") &&
          al_is_sym(al_head(args)) &&
          (!al_is_null(al_head(args))) &&
          al_is_pair(al_tail(args)));
        const auto lname = al_if(al_truthy(named), [&]() { return xac_warn_sym_str(al_head(args)); }, [&]() { return ""; });
        const auto bnds = al_if(al_truthy(named), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
        const auto body = al_if(al_truthy(named), [&]() { return al_tail(al_tail(args)); }, [&]() { return al_tail(args); });
        const auto benv0 = al_if(al_equal(lname, ""), [&]() { return env; }, [&]() { return al_put(env, lname, true); });
        const auto blenv0 = al_if(al_equal(lname, ""), [&]() { return lenv; }, [&]() { return al_put(lenv, lname, true); });
        const auto r = xac_warn_check_let(bnds, body, env, benv0, lenv, blenv0, mask, ctx, fn, h, rest, warns);
        return xac_warn_walk_fn(al_at_c<1>(r), mask, ctx, fn, al_at_c<2>(r));
      } else if (al_equal(h, "let*") && al_is_pair(args)) {
        const auto r = xac_warn_check_letstar(
          al_head(args),
          al_tail(args),
          env,
          lenv,
          mask,
          ctx,
          fn,
          rest,
          warns
        );
        return xac_warn_walk_fn(al_at_c<0>(r), mask, ctx, fn, al_at_c<1>(r));
      } else if (al_equal(h, "lambda") && al_is_pair(args)) {
        const auto env2 = xac_warn_bind_params(al_head(args), env);
        const auto lenv2 = xac_warn_bind_params(al_head(args), lenv);
        return xac_warn_walk_fn(
          xac_warn_push_frames(xac_warn_skip_ret(al_tail(args)), env2, int64_t{0}, lenv2, rest),
          mask,
          ctx,
          fn,
          warns
        );
      } else if ((al_equal(h, "bind") || al_equal(h, "mv-let")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args))) {
        const auto env2 = xac_warn_bind_params(al_head(args), env);
        const auto lenv2 = xac_warn_bind_params(al_head(args), lenv);
        return xac_warn_walk_fn(
          al_cons(std::vector<AlVal>{al_nth(int64_t{1}, args), env, int64_t{0}, lenv}, xac_warn_push_frames(al_tail(al_tail(args)), env2, int64_t{0}, lenv2, rest)),
          mask,
          ctx,
          fn,
          warns
        );
      } else if (al_equal(h, "case") && al_is_pair(args)) {
        return xac_warn_walk_fn(
          al_cons(std::vector<AlVal>{al_head(args), env, int64_t{0}, lenv}, xac_warn_push_case_frames(al_tail(args), env, lenv, rest)),
          mask,
          ctx,
          fn,
          warns
        );
      } else if ((al_equal(h, "match") || al_equal(h, "recv-match-timeout")) && al_is_pair(args)) {
        return xac_warn_walk_fn(
          al_cons(std::vector<AlVal>{al_head(args), env, int64_t{0}, lenv}, xac_warn_push_match_frames(al_tail(args), env, lenv, al_tail(ctx), rest)),
          mask,
          ctx,
          fn,
          warns
        );
      } else if (al_equal(h, "recv-match")) {
        return xac_warn_walk_fn(
          xac_warn_push_match_frames(args, env, lenv, al_tail(ctx), rest),
          mask,
          ctx,
          fn,
          warns
        );
      } else {
        return xac_warn_walk_fn(
          xac_warn_push_frames(ex, env, int64_t{0}, lenv, rest),
          mask,
          ctx,
          fn,
          warns
        );
      }
    }
  }
}

/// Walk all function definitions (including `(impl ...)` bodies) to collect local unused/shadow warnings.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_warn_walk_defs(std::vector<AlVal> forms, int64_t mask, std::pair<XacStrSet, XacStrSet> ctx, std::vector<std::vector<AlVal>> acc) {
  if (al_list_empty(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    const auto h = xac_warn_head(f);
    if ((al_equal(h, "def") ||
        al_equal(h, "def-") ||
        al_equal(h, "defun") ||
        al_equal(h, "defun-local") ||
        al_equal(h, "defmacro")) &&
      al_is_pair(al_tail(f)) &&
      al_is_pair(al_tail(al_tail(f)))) {
      const auto fn = xac_warn_def_name(al_nth(int64_t{1}, f));
      const auto env0 = xac_warn_bind_params(al_nth(int64_t{2}, f), {});
      const auto body = xac_warn_skip_ret_eff(al_tail(al_tail(al_tail(f))));
      const auto ws = xac_warn_walk_fn(
        xac_warn_push_frames(body, env0, int64_t{0}, {}, {}),
        mask,
        ctx,
        fn,
        acc
      );
      return xac_warn_walk_defs(al_tail(forms), mask, ctx, ws);
    } else if (al_equal(h, "impl") && al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f)))) {
      return xac_warn_walk_defs(al_append(al_tail(al_tail(f)), al_tail(forms)), mask, ctx, acc);
    } else {
      return xac_warn_walk_defs(al_tail(forms), mask, ctx, acc);
    }
  }
}

/// True for ASCII bytes that belong to a bare Lisp symbol token.
// local
[[nodiscard]] bool xac_warn_sym_ch_p(int64_t c) {
  return ((c > int64_t{32}) &&
    (c < int64_t{127}) &&
    (!(c == int64_t{40})) &&
    (!(c == int64_t{41})) &&
    (!(c == int64_t{91})) &&
    (!(c == int64_t{93})) &&
    (!(c == int64_t{34})) &&
    (!(c == int64_t{39})) &&
    (!(c == int64_t{59})) &&
    (!(c == int64_t{44})) &&
    (!(c == int64_t{96})) &&
    (!(c == int64_t{124})));
}

/// Skip a double-quoted string literal starting at `i`, returning `(vec next-i next-ln next-ls)`.
// local
[[nodiscard]] std::vector<AlVal> xac_warn_skip_str(std::string s, int64_t i, int64_t n, int64_t ln, int64_t ls) {
  if (i >= n) {
    return std::vector<AlVal>{i, ln, ls};
  } else if (al_at(s, i) == int64_t{92}) {
    if ((al_fx_add(i, int64_t{1}) < n) && (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{10})) {
      return xac_warn_skip_str(
        s,
        al_fx_add(i, int64_t{2}),
        n,
        al_fx_add(ln, int64_t{1}),
        al_fx_add(i, int64_t{2})
      );
    } else {
      return xac_warn_skip_str(s, al_fx_add(i, int64_t{2}), n, ln, ls);
    }
  } else if (al_at(s, i) == int64_t{34}) {
    return std::vector<AlVal>{al_fx_add(i, int64_t{1}), ln, ls};
  } else if (al_at(s, i) == int64_t{10}) {
    return xac_warn_skip_str(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(ln, int64_t{1}),
      al_fx_add(i, int64_t{1})
    );
  } else {
    return xac_warn_skip_str(s, al_fx_add(i, int64_t{1}), n, ln, ls);
  }
}

/// Scan a `|...|` escaped symbol starting right after the opening `|`, returning `(vec next-i next-ln next-ls content)`.
// local
[[nodiscard]] std::vector<AlVal> xac_warn_read_pipe_sym(std::string s, int64_t i, int64_t n, int64_t ln, int64_t ls, XacStrList acc) {
  if (i >= n) {
    return std::vector<AlVal>{i, ln, ls, al_bytes_concat(al_reverse(acc))};
  } else {
    const auto c = al_at(s, i);
    if ((c == int64_t{92}) && (al_fx_add(i, int64_t{1}) < n)) {
      const auto nc = al_at(s, al_fx_add(i, int64_t{1}));
      const auto nln = al_if((nc == int64_t{10}), [&]() { return al_fx_add(ln, int64_t{1}); }, [&]() { return ln; });
      const auto nls = al_if((nc == int64_t{10}), [&]() { return al_fx_add(i, int64_t{2}); }, [&]() { return ls; });
      return xac_warn_read_pipe_sym(
        s,
        al_fx_add(i, int64_t{2}),
        n,
        nln,
        nls,
        al_cons(al_bytes_byte(nc), acc)
      );
    } else if (c == int64_t{124}) {
      return std::vector<AlVal>{al_fx_add(i, int64_t{1}), ln, ls, al_bytes_concat(al_reverse(acc))};
    } else if (c == int64_t{10}) {
      return xac_warn_read_pipe_sym(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(ln, int64_t{1}),
        al_fx_add(i, int64_t{1}),
        al_cons("\n", acc)
      );
    } else {
      return xac_warn_read_pipe_sym(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        ln,
        ls,
        al_cons(al_bytes_byte(c), acc)
      );
    }
  }
}

/// Advance to the end of a bare symbol token starting at `i`.
// local
[[nodiscard]] int64_t xac_warn_sym_end(std::string s, int64_t i, int64_t n) {
  if ((i < n) && xac_warn_sym_ch_p(al_at(s, i))) {
    return xac_warn_sym_end(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Skip ASCII whitespace and `;` line comments from `i`, returning `(vec next-i next-ln next-ls)`.
// local
[[nodiscard]] std::vector<AlVal> xac_warn_skip_ws(std::string s, int64_t i, int64_t n, int64_t ln, int64_t ls) {
  if (i >= n) {
    return std::vector<AlVal>{i, ln, ls};
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{10}) {
      return xac_warn_skip_ws(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(ln, int64_t{1}),
        al_fx_add(i, int64_t{1})
      );
    } else if (c <= int64_t{32}) {
      return xac_warn_skip_ws(s, al_fx_add(i, int64_t{1}), n, ln, ls);
    } else if (c == int64_t{59}) {
      const auto nl = al_string_find(s, "\n", i);
      if (nl < int64_t{0}) {
        return std::vector<AlVal>{n, ln, ls};
      } else {
        return xac_warn_skip_ws(
          s,
          al_fx_add(nl, int64_t{1}),
          n,
          al_fx_add(ln, int64_t{1}),
          al_fx_add(nl, int64_t{1})
        );
      }
    } else {
      return std::vector<AlVal>{i, ln, ls};
    }
  }
}

/// Read one bare or `|...|` symbol at `i`, returning `(vec low start-i ln col end-i end-ln end-ls)` or nil.
// local
[[nodiscard]] AlVal xac_warn_read_sym(std::string s, int64_t i, int64_t n, int64_t ln, int64_t ls) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{124}) {
      const auto r = xac_warn_read_pipe_sym(s, al_fx_add(i, int64_t{1}), n, ln, ls, {});
      return std::vector<AlVal>{
        al_string_downcase(al_at_c<3>(r)),
        i,
        ln,
        al_fx_add(al_fx_sub(i, ls), int64_t{1}),
        al_at_c<0>(r),
        al_at_c<1>(r),
        al_at_c<2>(r),
      };
    } else if (xac_warn_sym_ch_p(c)) {
      const auto e = xac_warn_sym_end(s, i, n);
      return std::vector<AlVal>{
        al_string_downcase(al_sub(s, i, e)),
        i,
        ln,
        al_fx_add(al_fx_sub(i, ls), int64_t{1}),
        e,
        ln,
        ls,
      };
    } else {
      return nullptr;
    }
  }
}

/// Skip one balanced S-expression starting at `i` (call with `depth=0`), returning `(vec next-i next-ln next-ls)`.
// local
[[nodiscard]] std::vector<AlVal> xac_warn_skip_sexp(std::string s, int64_t i, int64_t n, int64_t ln, int64_t ls, int64_t depth) {
  if (i >= n) {
    return std::vector<AlVal>{i, ln, ls};
  } else {
    const auto c = al_at(s, i);
    if (depth == int64_t{0}) {
      if ((c == int64_t{40}) || (c == int64_t{91})) {
        return xac_warn_skip_sexp(s, al_fx_add(i, int64_t{1}), n, ln, ls, int64_t{1});
      } else if (c == int64_t{34}) {
        return xac_warn_skip_str(s, al_fx_add(i, int64_t{1}), n, ln, ls);
      } else if (c == int64_t{124}) {
        const auto r = xac_warn_read_pipe_sym(s, al_fx_add(i, int64_t{1}), n, ln, ls, {});
        return std::vector<AlVal>{al_at_c<0>(r), al_at_c<1>(r), al_at_c<2>(r)};
      } else if (xac_warn_sym_ch_p(c)) {
        return std::vector<AlVal>{xac_warn_sym_end(s, i, n), ln, ls};
      } else {
        return std::vector<AlVal>{al_fx_add(i, int64_t{1}), ln, ls};
      }
    } else if (c == int64_t{10}) {
      return xac_warn_skip_sexp(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(ln, int64_t{1}),
        al_fx_add(i, int64_t{1}),
        depth
      );
    } else if (c == int64_t{59}) {
      const auto nl = al_string_find(s, "\n", i);
      if (nl < int64_t{0}) {
        return std::vector<AlVal>{n, ln, ls};
      } else {
        return xac_warn_skip_sexp(
          s,
          al_fx_add(nl, int64_t{1}),
          n,
          al_fx_add(ln, int64_t{1}),
          al_fx_add(nl, int64_t{1}),
          depth
        );
      }
    } else if (c == int64_t{34}) {
      const auto r = xac_warn_skip_str(s, al_fx_add(i, int64_t{1}), n, ln, ls);
      return xac_warn_skip_sexp(s, al_at_c<0>(r), n, al_at_c<1>(r), al_at_c<2>(r), depth);
    } else if (c == int64_t{124}) {
      const auto r = xac_warn_read_pipe_sym(s, al_fx_add(i, int64_t{1}), n, ln, ls, {});
      return xac_warn_skip_sexp(s, al_at_c<0>(r), n, al_at_c<1>(r), al_at_c<2>(r), depth);
    } else if ((c == int64_t{40}) || (c == int64_t{91})) {
      return xac_warn_skip_sexp(s, al_fx_add(i, int64_t{1}), n, ln, ls, al_fx_add(depth, int64_t{1}));
    } else if ((c == int64_t{41}) || (c == int64_t{93})) {
      if (depth == int64_t{1}) {
        return std::vector<AlVal>{al_fx_add(i, int64_t{1}), ln, ls};
      } else {
        return xac_warn_skip_sexp(s, al_fx_add(i, int64_t{1}), n, ln, ls, al_fx_sub(depth, int64_t{1}));
      }
    } else {
      return xac_warn_skip_sexp(s, al_fx_add(i, int64_t{1}), n, ln, ls, depth);
    }
  }
}

/// True when `kw` introduces a top-level or impl function/macro definition.
// local
[[nodiscard]] bool xac_warn_def_kw_p(std::string kw) {
  return (al_equal(kw, "def") ||
    al_equal(kw, "def-") ||
    al_equal(kw, "defun") ||
    al_equal(kw, "defun-local") ||
    al_equal(kw, "defmacro"));
}

/// Match `(def <fn> ...)` or `(def (<fn> ...) ...)` at opening `(` offset `i`, returning header loc or body start `(vec i ln ls)`.
// local
[[nodiscard]] AlVal xac_warn_match_def_at(std::string s, std::string fn, bool want_hdr, int64_t i, int64_t n, int64_t ln, int64_t ls) {
  const auto w1 = xac_warn_skip_ws(s, al_fx_add(i, int64_t{1}), n, ln, ls);
  const auto kw = xac_warn_read_sym(s, al_at_c<0>(w1), n, al_at_c<1>(w1), al_at_c<2>(w1));
  if (al_is_null(kw) || (!xac_warn_def_kw_p(al_at_c<0>(kw)))) {
    return nullptr;
  } else {
    const auto w2 = xac_warn_skip_ws(s, al_at_c<4>(kw), n, al_at_c<5>(kw), al_at_c<6>(kw));
    const auto j = al_at_c<0>(w2);
    const auto gen = ((j < n) && (al_at(s, j) == int64_t{40}));
    const auto w3 = al_if(al_truthy(gen), [&]() { return xac_warn_skip_ws(s, al_fx_add(j, int64_t{1}), n, al_at_c<1>(w2), al_at_c<2>(w2)); }, [&]() { return w2; });
    const auto nm = xac_warn_read_sym(s, al_at_c<0>(w3), n, al_at_c<1>(w3), al_at_c<2>(w3));
    if (al_is_null(nm) || (!(al_equal(al_at_c<0>(nm), fn)))) {
      return nullptr;
    } else if (want_hdr) {
      return std::vector<AlVal>{al_at_c<1>(nm), al_at_c<2>(nm), al_at_c<3>(nm)};
    } else {
      const auto after_hdr = al_if(al_truthy(gen), [&]() { return xac_warn_skip_sexp(s, j, n, al_at_c<1>(w2), al_at_c<2>(w2), int64_t{0}); }, [&]() { return std::vector<AlVal>{al_at_c<4>(nm), al_at_c<5>(nm), al_at_c<6>(nm)}; });
      const auto wp = xac_warn_skip_ws(
        s,
        al_at_c<0>(after_hdr),
        n,
        al_at_c<1>(after_hdr),
        al_at_c<2>(after_hdr)
      );
      return xac_warn_skip_sexp(s, al_at_c<0>(wp), n, al_at_c<1>(wp), al_at_c<2>(wp), int64_t{0});
    }
  }
}

/// Scan `s` for `(def* fn ...)` (respecting strings/comments/`|...|`), returning header loc or post-params body start.
// local
[[nodiscard]] AlVal xac_warn_find_def(std::string s, std::string fn, bool want_hdr, int64_t i, int64_t n, int64_t ln, int64_t ls) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{10}) {
      return xac_warn_find_def(
        s,
        fn,
        want_hdr,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(ln, int64_t{1}),
        al_fx_add(i, int64_t{1})
      );
    } else if (c == int64_t{59}) {
      const auto nl = al_string_find(s, "\n", i);
      if (nl < int64_t{0}) {
        return nullptr;
      } else {
        return xac_warn_find_def(
          s,
          fn,
          want_hdr,
          al_fx_add(nl, int64_t{1}),
          n,
          al_fx_add(ln, int64_t{1}),
          al_fx_add(nl, int64_t{1})
        );
      }
    } else if (c == int64_t{34}) {
      const auto r = xac_warn_skip_str(s, al_fx_add(i, int64_t{1}), n, ln, ls);
      return xac_warn_find_def(s, fn, want_hdr, al_at_c<0>(r), n, al_at_c<1>(r), al_at_c<2>(r));
    } else if (c == int64_t{124}) {
      const auto r = xac_warn_read_pipe_sym(s, al_fx_add(i, int64_t{1}), n, ln, ls, {});
      return xac_warn_find_def(s, fn, want_hdr, al_at_c<0>(r), n, al_at_c<1>(r), al_at_c<2>(r));
    } else if (c == int64_t{40}) {
      const auto hit = xac_warn_match_def_at(s, fn, want_hdr, i, n, ln, ls);
      if (al_truthy(hit)) {
        return hit;
      } else {
        return xac_warn_find_def(s, fn, want_hdr, al_fx_add(i, int64_t{1}), n, ln, ls);
      }
    } else {
      return xac_warn_find_def(s, fn, want_hdr, al_fx_add(i, int64_t{1}), n, ln, ls);
    }
  }
}

/// Scan `s` for `(import mod-nm ...)`, returning `(vec start-i ln col)` of `mod-nm` or nil.
// local
[[nodiscard]] AlVal xac_warn_find_import(std::string s, std::string mod_nm, int64_t i, int64_t n, int64_t ln, int64_t ls) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{10}) {
      return xac_warn_find_import(
        s,
        mod_nm,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(ln, int64_t{1}),
        al_fx_add(i, int64_t{1})
      );
    } else if (c == int64_t{59}) {
      const auto nl = al_string_find(s, "\n", i);
      if (nl < int64_t{0}) {
        return nullptr;
      } else {
        return xac_warn_find_import(
          s,
          mod_nm,
          al_fx_add(nl, int64_t{1}),
          n,
          al_fx_add(ln, int64_t{1}),
          al_fx_add(nl, int64_t{1})
        );
      }
    } else if (c == int64_t{34}) {
      const auto r = xac_warn_skip_str(s, al_fx_add(i, int64_t{1}), n, ln, ls);
      return xac_warn_find_import(s, mod_nm, al_at_c<0>(r), n, al_at_c<1>(r), al_at_c<2>(r));
    } else if (c == int64_t{124}) {
      const auto r = xac_warn_read_pipe_sym(s, al_fx_add(i, int64_t{1}), n, ln, ls, {});
      return xac_warn_find_import(s, mod_nm, al_at_c<0>(r), n, al_at_c<1>(r), al_at_c<2>(r));
    } else if (c == int64_t{40}) {
      const auto w1 = xac_warn_skip_ws(s, al_fx_add(i, int64_t{1}), n, ln, ls);
      const auto kw = xac_warn_read_sym(s, al_at_c<0>(w1), n, al_at_c<1>(w1), al_at_c<2>(w1));
      if (al_truthy(kw) && al_equal(al_at_c<0>(kw), "import")) {
        const auto w2 = xac_warn_skip_ws(s, al_at_c<4>(kw), n, al_at_c<5>(kw), al_at_c<6>(kw));
        const auto nm = xac_warn_read_sym(s, al_at_c<0>(w2), n, al_at_c<1>(w2), al_at_c<2>(w2));
        if (al_truthy(nm) && al_equal(al_at_c<0>(nm), mod_nm)) {
          return std::vector<AlVal>{al_at_c<1>(nm), al_at_c<2>(nm), al_at_c<3>(nm)};
        } else {
          return xac_warn_find_import(s, mod_nm, al_fx_add(i, int64_t{1}), n, ln, ls);
        }
      } else {
        return xac_warn_find_import(s, mod_nm, al_fx_add(i, int64_t{1}), n, ln, ls);
      }
    } else {
      return xac_warn_find_import(s, mod_nm, al_fx_add(i, int64_t{1}), n, ln, ls);
    }
  }
}

/// Find `(vec start-i line col end-i end-ln end-ls)` of standalone symbol `sym` (bare or `|...|`) starting at `i`.
// local
[[nodiscard]] AlVal xac_warn_find_tok(std::string s, std::string sym, int64_t i, int64_t n, int64_t ln, int64_t ls, bool need_lp) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{10}) {
      return xac_warn_find_tok(
        s,
        sym,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(ln, int64_t{1}),
        al_fx_add(i, int64_t{1}),
        need_lp
      );
    } else if (c == int64_t{59}) {
      const auto nl = al_string_find(s, "\n", i);
      if (nl < int64_t{0}) {
        return nullptr;
      } else {
        return xac_warn_find_tok(
          s,
          sym,
          al_fx_add(nl, int64_t{1}),
          n,
          al_fx_add(ln, int64_t{1}),
          al_fx_add(nl, int64_t{1}),
          need_lp
        );
      }
    } else if (c == int64_t{34}) {
      const auto r = xac_warn_skip_str(s, al_fx_add(i, int64_t{1}), n, ln, ls);
      return xac_warn_find_tok(s, sym, al_at_c<0>(r), n, al_at_c<1>(r), al_at_c<2>(r), need_lp);
    } else if (c == int64_t{124}) {
      const auto r = xac_warn_read_pipe_sym(s, al_fx_add(i, int64_t{1}), n, ln, ls, {});
      const auto tok = al_string_downcase(al_at_c<3>(r));
      if (al_equal(tok, sym) &&
        ((!need_lp) || ((i > int64_t{0}) && (al_at(s, al_fx_sub(i, int64_t{1})) == int64_t{40})))) {
        return std::vector<AlVal>{
          i,
          ln,
          al_fx_add(al_fx_sub(i, ls), int64_t{1}),
          al_at_c<0>(r),
          al_at_c<1>(r),
          al_at_c<2>(r),
        };
      } else {
        return xac_warn_find_tok(s, sym, al_at_c<0>(r), n, al_at_c<1>(r), al_at_c<2>(r), need_lp);
      }
    } else if (xac_warn_sym_ch_p(c)) {
      const auto e = xac_warn_sym_end(s, i, n);
      const auto tok = al_string_downcase(al_sub(s, i, e));
      if (al_equal(tok, sym) &&
        ((!need_lp) || ((i > int64_t{0}) && (al_at(s, al_fx_sub(i, int64_t{1})) == int64_t{40})))) {
        return std::vector<AlVal>{i, ln, al_fx_add(al_fx_sub(i, ls), int64_t{1}), e, ln, ls};
      } else {
        return xac_warn_find_tok(s, sym, e, n, ln, ls, need_lp);
      }
    } else {
      return xac_warn_find_tok(s, sym, al_fx_add(i, int64_t{1}), n, ln, ls, need_lp);
    }
  }
}

/// Locate `(vec line col)` for a warning `(vec kind sym msg fn tag)` in source text `src`.
// local
[[nodiscard]] std::vector<AlVal> xac_warn_locate(std::string src, std::vector<AlVal> w) {
  const auto n = al_len(src);
  const auto sym = al_at_c<1>(w);
  const auto fn = al_at_c<3>(w);
  const auto tag = al_at_c<4>(w);
  if (al_eq(tag, al_sym("import"))) {
    const auto hit = al_or(
      xac_warn_find_import(src, sym, int64_t{0}, n, int64_t{1}, int64_t{0}),
      [&]() -> AlVal {
        return xac_warn_find_tok(src, sym, int64_t{0}, n, int64_t{1}, int64_t{0}, false);
      }
    );
    if (al_truthy(hit)) {
      return std::vector<AlVal>{al_at_c<1>(hit), al_at_c<2>(hit)};
    } else {
      return std::vector<AlVal>{int64_t{1}, int64_t{1}};
    }
  } else if (al_eq(tag, al_sym("def"))) {
    const auto hit = al_or(
      xac_warn_find_def(src, sym, true, int64_t{0}, n, int64_t{1}, int64_t{0}),
      [&]() -> AlVal {
        return xac_warn_find_tok(src, sym, int64_t{0}, n, int64_t{1}, int64_t{0}, false);
      }
    );
    if (al_truthy(hit)) {
      return std::vector<AlVal>{al_at_c<1>(hit), al_at_c<2>(hit)};
    } else {
      return std::vector<AlVal>{int64_t{1}, int64_t{1}};
    }
  } else {
    const auto bpos = al_if((al_len(fn) > int64_t{0}), [&]() { return xac_warn_find_def(src, fn, false, int64_t{0}, n, int64_t{1}, int64_t{0}); }, [&]() { return nullptr; });
    const auto i0 = al_if(al_truthy(bpos), [&]() { return al_at_c<0>(bpos); }, [&]() { return int64_t{0}; });
    const auto ln0 = al_if(al_truthy(bpos), [&]() { return al_at_c<1>(bpos); }, [&]() { return int64_t{1}; });
    const auto ls0 = al_if(al_truthy(bpos), [&]() { return al_at_c<2>(bpos); }, [&]() { return int64_t{0}; });
    const auto h1 = xac_warn_find_tok(src, sym, i0, n, ln0, ls0, (al_len(fn) > int64_t{0}));
    const auto hit = [&]() -> AlVal {
      if (al_eq(tag, al_sym("shadow-local")) && al_truthy(h1)) {
        return al_or(
          xac_warn_find_tok(src, sym, al_at_c<3>(h1), n, al_at_c<4>(h1), al_at_c<5>(h1), true),
          [&]() -> AlVal {
            return h1;
          }
        );
      } else {
        return al_or(
          h1,
          [&]() -> AlVal {
            return al_or(
              xac_warn_find_tok(src, sym, i0, n, ln0, ls0, false),
              [&]() -> AlVal {
                return xac_warn_find_tok(src, sym, int64_t{0}, n, int64_t{1}, int64_t{0}, false);
              }
            );
          }
        );
      }
    }();
    if (al_truthy(hit)) {
      return std::vector<AlVal>{al_at_c<1>(hit), al_at_c<2>(hit)};
    } else {
      return std::vector<AlVal>{int64_t{1}, int64_t{1}};
    }
  }
}

/// Attach `(line, col)` spans to raw warnings, returning `(vec kind sym msg line col)` entries.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xac_warn_attach_locs(std::string src, std::vector<std::vector<AlVal>> ws, std::vector<std::vector<AlVal>> acc) {
  if (al_list_empty(ws)) {
    return al_reverse(acc);
  } else {
    const auto w = al_head(ws);
    const auto loc = xac_warn_locate(src, w);
    return xac_warn_attach_locs(
      src,
      al_tail(ws),
      al_cons(std::vector<AlVal>{
        al_at_c<0>(w),
        al_at_c<1>(w),
        al_at_c<2>(w),
        al_at_c<0>(loc),
        al_at_c<1>(loc),
      }, acc)
    );
  }
}

/// Analyze entry source `src` under `warn-mask` (bit 0 = unused, bit 1 = shadow, bit 2 = unreachable) and return located warning vectors.
// effects: !try
[[nodiscard]] std::vector<std::vector<AlVal>> xac_warn_analyze_src(std::string src, int64_t mask) {
  if (mask == int64_t{0}) {
    return {};
  } else {
    const auto base_ws = [&]() -> AlVal {
      if ((mask & int64_t{3}) == int64_t{0}) {
        return nullptr;
      } else {
        const auto pr = al_try([=]() -> AlVal {
          return xa_std_parse_lisp(src);
        });
        if (!(al_eq(al_at_c<0>(pr), al_sym("ok")))) {
          return nullptr;
        } else {
          const auto fl = xac_warn_flatten_top(al_at_c<1>(pr), {}, {});
          const auto forms = al_head(fl);
          const auto exps = al_tail(fl);
          const auto macs = xac_warn_collect_local_macros(forms, {});
          const auto ctors = xac_warn_collect_ctors(forms, {});
          const auto top_ws = al_if((!((mask & int64_t{1}) == int64_t{0})), [&]() { return xac_warn_top_unused(forms, xac_warn_count_forms(forms, {}), exps, {}); }, [&]() { return nullptr; });
          const auto fn_ws = xac_warn_walk_defs(forms, mask, std::pair<XacStrSet, XacStrSet>{macs, ctors}, {});
          return xac_warn_attach_locs(src, al_append(top_ws, fn_ws), {});
        }
      }
    }();
    const auto unreach_ws = al_if((!((mask & int64_t{4}) == int64_t{0})), [&]() { return xac_warn_analyze_unreachable(src); }, [&]() { return nullptr; });
    const auto nonex_ws = al_if((!((mask & int64_t{8}) == int64_t{0})), [&]() { return xac_warn_analyze_non_exhaustive(src); }, [&]() { return nullptr; });
    const auto impany_ws = al_if((!((mask & int64_t{16}) == int64_t{0})), [&]() { return xac_warn_analyze_implicit_any(src); }, [&]() { return nullptr; });
    return al_append(base_ws, al_append(unreach_ws, al_append(nonex_ws, impany_ws)));
  }
}

/// Extract 1-based line `target` from `text` for warning caret rendering.
// local
[[nodiscard]] std::string xac_warn_line_at(std::string text, int64_t i, int64_t n, int64_t cur, int64_t target) {
  if (i > n) {
    return "";
  } else {
    const auto nl = al_string_find(text, "\n", i);
    const auto end = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return nl; });
    if (cur == target) {
      const auto e2 = al_if(((end > i) && (al_at(text, al_fx_sub(end, int64_t{1})) == int64_t{13})), [&]() { return al_fx_sub(end, int64_t{1}); }, [&]() { return end; });
      return al_sub(text, i, e2);
    } else if (nl < int64_t{0}) {
      return "";
    } else {
      return xac_warn_line_at(text, al_fx_add(nl, int64_t{1}), n, al_fx_add(cur, int64_t{1}), target);
    }
  }
}

/// Repeat single-character string `ch` `n` times (clamped to 0..256).
// local
[[nodiscard]] std::string xac_warn_rep(std::string ch, int64_t n, XacStrList acc) {
  if (n <= int64_t{0}) {
    return al_bytes_concat(acc);
  } else {
    return xac_warn_rep(
      ch,
      al_fx_sub(((n > int64_t{256}) ? int64_t{256} : n), int64_t{1}),
      al_cons(ch, acc)
    );
  }
}

/// Format located warnings for stderr in rich caret format or plain single-line format.
[[nodiscard]] std::string xac_warn_format_text(std::string file, std::string src, std::vector<std::vector<AlVal>> ws, bool plain, XacStrList acc) {
  if (al_list_empty(ws)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto w = al_head(ws);
    const auto kind = al_at_c<0>(w);
    const auto sym = al_at_c<1>(w);
    const auto msg = al_at_c<2>(w);
    const auto ln = al_at_c<3>(w);
    const auto col = al_at_c<4>(w);
    const auto lstr = al_str(ln);
    const auto cstr = al_str(col);
    const auto txt = [&]() -> AlVal {
      if (plain) {
        return al_cat(file, ":", lstr, ":", cstr, ": warning[", kind, "]: ", msg, "\n");
      } else {
        const auto lt = xac_warn_line_at(src, int64_t{0}, al_len(src), int64_t{1}, ln);
        const auto c0 = al_if((col > int64_t{0}), [&]() { return al_fx_sub(col, int64_t{1}); }, [&]() { return int64_t{0}; });
        const auto c1 = al_if((c0 > al_len(lt)), [&]() { return al_len(lt); }, [&]() { return c0; });
        const auto nl_in_sym = al_string_find(sym, "\n", int64_t{0});
        const auto w0 = al_if((nl_in_sym >= int64_t{0}), [&]() { return al_fx_add(nl_in_sym, int64_t{1}); }, [&]() { return al_len(sym); });
        const auto wlen = al_if((w0 > int64_t{0}), [&]() { return w0; }, [&]() { return int64_t{1}; });
        const auto avail = al_if((al_len(lt) > c1), [&]() { return al_fx_sub(al_len(lt), c1); }, [&]() { return int64_t{1}; });
        const auto w1 = al_if((wlen > avail), [&]() { return avail; }, [&]() { return wlen; });
        const auto w2 = al_if((w1 > int64_t{64}), [&]() { return int64_t{64}; }, [&]() { return w1; });
        return al_cat("warning[", kind, "]: ", msg, "\n", "  --> ", file, ":", lstr, ":", cstr, "\n", "  ", lstr, " | ", lt, "\n", "  ", xac_warn_rep(" ", al_len(lstr), {}), " | ", xac_warn_rep(" ", c1, {}), xac_warn_rep("^", w2, {}), "\n");
      }
    }();
    return xac_warn_format_text(file, src, al_tail(ws), plain, al_cons(txt, acc));
  }
}

/// Serialize located warnings as a JSON array string `[{...},...]`.
[[nodiscard]] std::string xac_warn_json_array(std::string file, std::vector<std::vector<AlVal>> ws, XacStrList acc) {
  if (al_list_empty(ws)) {
    return al_cat("[", al_bytes_concat(al_reverse(acc)), "]");
  } else {
    const auto w = al_head(ws);
    const auto item = al_bytes_concat(al_list(
      (al_list_empty(acc) ? "" : ","),
      "{\"kind\":",
      xac_json_str(al_at_c<0>(w)),
      ",\"message\":",
      xac_json_str(al_at_c<2>(w)),
      ",\"file\":",
      xac_json_str(file),
      ",\"line\":",
      al_str(al_at_c<3>(w)),
      ",\"col\":",
      al_str(al_at_c<4>(w)),
      ",\"symbol\":",
      xac_json_str(al_at_c<1>(w)),
      "}"
    ));
    return xac_warn_json_array(file, al_tail(ws), al_cons(item, acc));
  }
}

