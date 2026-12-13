// [Alien pure view (cpp) | 213 fns, 0 structs | 0 effectful]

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
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_air_opt_lv_u8_sdot_body(auto vb_nm, auto vh_nm, auto hvars, auto evars, auto xv, auto ta, auto tb, auto iv, auto fx, auto taken);
[[nodiscard]] AlVal xa_air_opt_lv_u8_sdot_exit(auto ve_nm, auto lp, auto spec, auto fx, auto taken);
[[nodiscard]] AlVal xa_air_opt_l_fabs_insts_fcmp_p(std::vector<AlVal> insts, int64_t i, int64_t n);
[[nodiscard]] AlVal xa_air_opt_l_fabs_term_brefs(auto args, auto vn, auto blocks, auto blkidx, auto wl);
[[nodiscard]] AlVal xa_air_opt_l_fabs_any_nil_check_for_p(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto rname, auto fvar, auto sb, auto blkidx, auto pred_cnt);
[[nodiscard]] AlVal xa_air_opt_l_fabs_insts_has_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto vn);
[[nodiscard]] AlVal xa_air_opt_l_fabs_sb_brefs(auto args, auto fvar, auto sb, auto blocks, auto blkidx, auto wl);
[[nodiscard]] AlVal xa_air_opt_l_fabs_sb_params(auto bargs, auto params, auto sb, auto pf, auto wl);
[[nodiscard]] AlVal xa_air_opt_l_fabs_match_b(int64_t bid, int64_t tid, auto x, auto z, auto nx, std::vector<AlVal> tins, int64_t tni, auto tjref, auto fref, auto blocks, auto blkidx, auto valtbl, auto pred_cnt);
[[nodiscard]] AlVal xa_air_opt_l_ubnd_used_outside_p(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t skip_b, auto v1, auto v2);
[[nodiscard]] AlVal xa_air_opt_h_mv_pick_fact(auto fl);
[[nodiscard]] AlVal xa_word_l_unroll_scan_lm_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto lm_m);
[[nodiscard]] AlVal xa_word_l_unroll_inc_refs(auto ops, auto blkidx, auto in_cnt);
[[nodiscard]] AlVal xa_word_loop_pair_chain(auto cur, auto blocks, auto blkidx, auto in_cnt, auto hnm, auto acc, auto cm, int64_t fuel);
[[nodiscard]] AlVal xa_word_ziv_insts_ref_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto ban_m);
[[nodiscard]] AlVal xa_air_opt_lv_box_find_st(auto insts, int64_t i, auto pnm);
[[nodiscard]] AlVal xa_air_opt_lv_pfacts_clean_p(auto ps, auto drop_m);
[[nodiscard]] AlVal xa_air_opt_lv_ifacts_clean_p(auto iv, int64_t i, int64_t n, auto drop_m);
[[nodiscard]] AlVal xa_air_opt_lv_flist_clean_p(auto fs, auto drop_m);
[[nodiscard]] AlVal xa_air_opt_lv_f64_lds_i(auto iv, int64_t i, int64_t n, auto bp, auto lm);
[[nodiscard]] AlVal xa_air_opt_lv_unbox_sm(auto ks, auto v, auto m);
[[nodiscard]] AlVal xa_air_opt_lv_unbox_1a_blks(auto blocks, int64_t b, int64_t nb, auto info, auto acc);
[[nodiscard]] AlVal xa_air_opt_lv_1b_sel_i(auto iv, int64_t i, int64_t n, auto rnm, auto fv, auto lset, auto fx, int64_t cnt);
[[nodiscard]] AlVal xa_air_opt_lv_unbox_1b_scan(auto iv, int64_t i, int64_t n, auto lp, auto fx, auto lset);
[[nodiscard]] AlVal xa_air_opt_lv_unbox_1b_blks(auto blocks, int64_t b, int64_t nb, int64_t tbid, auto nln, auto dd, auto pnm, auto acc);
[[nodiscard]] AlVal xa_air_opt_lv_vec_to_list(auto iv, int64_t i, int64_t n, auto acc);

/// Matches an `i8` load index as unit-stride `(cons 'zero nil)` or offset `(cons 'tag off)` / `(cons 'raw off)`.
[[nodiscard]] AlVal xa_air_opt_lv_u8_idx_off(auto idx, auto lp, auto iv, auto fx) {
  const auto pn = al_at_c<1>(iv);
  const auto pval = al_at_c<2>(iv);
  const auto op = xa_air_opt_loop_def_op(idx, fx);
  const auto args = xa_air_opt_loop_def_args(idx, fx);
  if (al_truthy(xa_air_opt_loop_u_p(idx, pn, pval, fx))) {
    return al_cons(al_sym("zero"), nullptr);
  } else if (al_truthy(pval) &&
    al_equal(op, "l.sar") &&
    (xa_list_len(args) == int64_t{2}) &&
    al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, args)), int64_t{3}) &&
    al_equal(xa_air_opt_loop_def_op(al_nth(int64_t{0}, args), fx), "l.add")) {
    const auto aa = xa_air_opt_loop_def_args(al_nth(int64_t{0}, args), fx);
    if (al_truthy(xa_air_opt_loop_x_p(al_nth(int64_t{0}, aa), pn, true, fx)) &&
      al_truthy(xa_air_opt_loop_inv_i64_p(al_nth(int64_t{1}, aa), lp, fx))) {
      return al_cons(al_sym("tag"), al_nth(int64_t{1}, aa));
    } else if (al_truthy(xa_air_opt_loop_x_p(al_nth(int64_t{1}, aa), pn, true, fx)) &&
      al_truthy(xa_air_opt_loop_inv_i64_p(al_nth(int64_t{0}, aa), lp, fx))) {
      return al_cons(al_sym("tag"), al_nth(int64_t{0}, aa));
    } else {
      return nullptr;
    }
  } else if (al_equal(op, "l.add") && (xa_list_len(args) == int64_t{2})) {
    if (al_truthy(xa_air_opt_loop_u_p(al_nth(int64_t{0}, args), pn, pval, fx)) &&
      al_truthy(xa_air_opt_loop_inv_i64_p(al_nth(int64_t{1}, args), lp, fx))) {
      return al_cons(al_sym("raw"), al_nth(int64_t{1}, args));
    } else if (al_truthy(xa_air_opt_loop_u_p(al_nth(int64_t{1}, args), pn, pval, fx)) &&
      al_truthy(xa_air_opt_loop_inv_i64_p(al_nth(int64_t{0}, args), lp, fx))) {
      return al_cons(al_sym("raw"), al_nth(int64_t{0}, args));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Matches `(l.loadx (type i8) base idx 1 11)` from invariant `u8-vec` with unit-stride or offset index.
[[nodiscard]] AlVal xa_air_opt_lv_u8_loadx_off(auto a, auto lp, auto iv, auto fx) {
  const auto ins = al_if(al_truthy(xa_air_opt_licm_var_p(a)), [&]() { return xa_air_opt_loop_def(al_nth(int64_t{1}, a), fx); }, [&]() { return nullptr; });
  const auto args = al_if(((!al_is_null(ins)) && al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.loadx")), [&]() { return xa_air_inst_args(ins); }, [&]() { return nullptr; });
  const auto io = [&]() -> AlVal {
    if ((xa_list_len(args) == int64_t{5}) &&
      al_is_pair(al_nth(int64_t{0}, args)) &&
      al_eq(al_head(al_nth(int64_t{0}, args)), al_sym("imm-type")) &&
      al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, args))), "i8") &&
      al_equal(xa_air_opt_loop_imm(al_nth(int64_t{3}, args)), int64_t{1}) &&
      al_equal(xa_air_opt_loop_imm(al_nth(int64_t{4}, args)), int64_t{11}) &&
      al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{1}, args))) &&
      al_truthy(xa_air_opt_loop_kind_p(
        xa_air_opt_licm_facts_of(al_nth(int64_t{1}, al_nth(int64_t{1}, args)), al_at_c<2>(fx)),
        "u8-vec"
      )) &&
      al_truthy(xa_air_opt_loop_inv_p(al_nth(int64_t{1}, args), lp, fx))) {
      return xa_air_opt_lv_u8_idx_off(al_nth(int64_t{2}, args), lp, iv, fx);
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(io)) {
    return nullptr;
  } else {
    return al_cons(al_nth(int64_t{1}, args), io);
  }
}

/// Matches `(l.zext i64 ld)` (untagged) or `(l.shl (l.zext i64 ld) 3)` (tagged) over `u8-vec`: `(base . off)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_u8_zext_off(auto a, auto tag_p, auto lp, auto iv, auto fx) {
  const auto op = xa_air_opt_loop_def_op(a, fx);
  const auto args = xa_air_opt_loop_def_args(a, fx);
  const auto z = [&]() -> AlVal {
    if (!al_truthy(tag_p)) {
      return a;
    } else if (al_equal(op, "l.shl") &&
      (xa_list_len(args) == int64_t{2}) &&
      al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, args)), int64_t{3})) {
      return al_nth(int64_t{0}, args);
    } else {
      return nullptr;
    }
  }();
  const auto za = al_if(((!al_is_null(z)) && al_equal(xa_air_opt_loop_def_op(z, fx), "l.zext")), [&]() { return xa_air_opt_loop_def_args(z, fx); }, [&]() { return nullptr; });
  if (al_is_pair(za) && (xa_list_len(za) == int64_t{2})) {
    return xa_air_opt_lv_u8_loadx_off(al_nth(int64_t{1}, za), lp, iv, fx);
  } else {
    return nullptr;
  }
}

/// Matches a signed byte `s8` or masked u7 (`b & m`, `0 <= m <= 127`) `u8-vec` operand: `(list kind base off mask)`.
[[nodiscard]] AlVal xa_air_opt_lv_s8_term(auto a, auto tag_p, auto lp, auto iv, auto fx) {
  const auto op = xa_air_opt_loop_def_op(a, fx);
  const auto args = xa_air_opt_loop_def_args(a, fx);
  const auto bias = (al_truthy(tag_p) ? int64_t{1024} : int64_t{128});
  const auto a0 = al_if(al_is_pair(args), [&]() { return al_nth(int64_t{0}, args); }, [&]() { return nullptr; });
  const auto a1 = al_if((xa_list_len(args) >= int64_t{2}), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
  const auto k1 = al_if(al_is_null(a1), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_imm(a1); });
  if ((!al_truthy(tag_p)) && al_equal(op, "l.sar") && al_equal(k1, int64_t{3})) {
    return xa_air_opt_lv_s8_term(a0, true, lp, iv, fx);
  } else if (al_truthy(tag_p) && al_equal(op, "l.shl") && al_equal(k1, int64_t{3})) {
    return xa_air_opt_lv_s8_term(a0, nullptr, lp, iv, fx);
  } else if (al_equal(op, "l.sub") &&
    al_equal(k1, bias) &&
    al_equal(xa_air_opt_loop_def_op(a0, fx), "l.xor")) {
    const auto xa = xa_air_opt_loop_def_args(a0, fx);
    const auto y = [&]() -> AlVal {
      if (al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, xa)), bias)) {
        return al_nth(int64_t{0}, xa);
      } else if (al_equal(xa_air_opt_loop_imm(al_nth(int64_t{0}, xa)), bias)) {
        return al_nth(int64_t{1}, xa);
      } else {
        return nullptr;
      }
    }();
    const auto ld = al_if(al_is_null(y), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_u8_zext_off(y, tag_p, lp, iv, fx); });
    if (al_is_null(ld)) {
      return nullptr;
    } else {
      return al_list(al_sym("s8"), al_head(ld), al_tail(ld), nullptr);
    }
  } else if ((!al_truthy(tag_p)) && al_equal(op, "l.sext") && (xa_list_len(args) == int64_t{2})) {
    const auto ld = xa_air_opt_lv_u8_loadx_off(a1, lp, iv, fx);
    if (al_is_null(ld)) {
      return nullptr;
    } else {
      return al_list(al_sym("s8"), al_head(ld), al_tail(ld), nullptr);
    }
  } else if ((!al_truthy(tag_p)) &&
    al_equal(op, "l.sar") &&
    al_equal(k1, int64_t{56}) &&
    al_equal(xa_air_opt_loop_def_op(a0, fx), "l.shl") &&
    al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, xa_air_opt_loop_def_args(a0, fx))), int64_t{56})) {
    const auto ld = xa_air_opt_lv_u8_zext_off(
      al_nth(int64_t{0}, xa_air_opt_loop_def_args(a0, fx)),
      nullptr,
      lp,
      iv,
      fx
    );
    if (al_is_null(ld)) {
      return nullptr;
    } else {
      return al_list(al_sym("s8"), al_head(ld), al_tail(ld), nullptr);
    }
  } else if (al_equal(op, "l.and") && (xa_list_len(args) == int64_t{2})) {
    const auto k = al_if(al_is_int(k1), [&]() { return k1; }, [&]() { return xa_air_opt_loop_imm(a0); });
    const auto y = al_if(al_is_int(k1), [&]() { return a0; }, [&]() { return a1; });
    const auto m = [&]() -> AlVal {
      if (!al_is_int(k)) {
        return int64_t{-1};
      } else if (al_truthy(tag_p)) {
        if ((k & int64_t{7}) == int64_t{0}) {
          return al_shr(k, int64_t{3});
        } else {
          return int64_t{-1};
        }
      } else {
        return k;
      }
    }();
    const auto ld = al_if(((m >= int64_t{0}) && (m <= int64_t{127})), [&]() { return xa_air_opt_lv_u8_zext_off(y, tag_p, lp, iv, fx); }, [&]() { return nullptr; });
    if (al_is_null(ld)) {
      return nullptr;
    } else {
      return al_list(al_sym("mask"), al_head(ld), al_tail(ld), m);
    }
  } else {
    return nullptr;
  }
}

/// Matches `l.mul` operands `ma` of a Family-4 dot loop as signed-byte / masked-u7 `v.sdot` terms.
[[nodiscard]] AlVal xa_air_opt_lv_match_u8_mul(auto ma, auto k, auto aval, auto lp, auto iv, auto fx) {
  const auto s0 = xa_air_opt_lv_s8_term(al_nth(int64_t{0}, ma), nullptr, lp, iv, fx);
  const auto s1 = al_if(al_is_null(s0), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_s8_term(al_nth(int64_t{1}, ma), aval, lp, iv, fx); });
  const auto t0 = al_if((al_truthy(aval) && (al_is_null(s0) || al_is_null(s1))), [&]() { return xa_air_opt_lv_s8_term(al_nth(int64_t{0}, ma), true, lp, iv, fx); }, [&]() { return nullptr; });
  const auto t1 = al_if(al_is_null(t0), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_s8_term(al_nth(int64_t{1}, ma), nullptr, lp, iv, fx); });
  if ((!al_is_null(s0)) && (!al_is_null(s1))) {
    return std::vector<AlVal>{al_sym("u8sdot"), s0, s1, k, aval};
  } else if ((!al_is_null(t0)) && (!al_is_null(t1))) {
    return std::vector<AlVal>{al_sym("u8sdot"), t0, t1, k, aval};
  } else {
    return nullptr;
  }
}

/// Emits overflow-free sum `(mo + hi)` and `(mo + lo)` bounds checks for an offset-indexed `u8-vec` term.
[[nodiscard]] AlVal xa_air_opt_lv_u8_chk_off(auto mb, auto os, auto pr, auto b0, auto lm1, auto iv, auto lp, auto fx, auto am, auto ms) {
  const auto mo = xa_air_opt_loop_mat(al_tail(os), lp, fx, am, ms, int64_t{0});
  if (al_is_null(mo)) {
    return nullptr;
  } else {
    const auto tag_p = al_eq(al_head(os), al_sym("tag"));
    const auto u0 = [&]() -> AlVal {
      if ((!al_truthy(tag_p)) && al_truthy(al_at_c<2>(iv))) {
        return xa_air_opt_loop_emit(
          al_tail(mo),
          "lv_u0",
          "i64",
          "l.sar",
          al_list(b0, sexp(al_sym("imm-i"), int64_t{3})),
          fx
        );
      } else {
        return al_cons(b0, al_tail(mo));
      }
    }();
    const auto lo_r = xa_air_opt_loop_emit2(
      al_tail(u0),
      "lv_ol",
      "i64",
      "lv_ov0",
      "b1",
      "l.add.ovf",
      al_list(al_head(mo), al_head(u0)),
      fx
    );
    const auto hi_r = xa_air_opt_loop_emit2(
      al_nth(int64_t{2}, lo_r),
      "lv_oh",
      "i64",
      "lv_ov1",
      "b1",
      "l.add.ovf",
      al_list(
        al_head(mo),
        al_if(al_truthy(tag_p), [&]() { return lm1; }, [&]() { return al_at_c<3>(pr); })
      ),
      fx
    );
    const auto z0 = xa_air_opt_loop_emit(
      al_nth(int64_t{2}, hi_r),
      "lv_z0",
      "i64",
      "l.zext",
      al_list(sexp(al_sym("imm-type"), "i64"), al_nth(int64_t{1}, lo_r)),
      fx
    );
    const auto z1 = xa_air_opt_loop_emit(
      al_tail(z0),
      "lv_z1",
      "i64",
      "l.zext",
      al_list(sexp(al_sym("imm-type"), "i64"), al_nth(int64_t{1}, hi_r)),
      fx
    );
    const auto zo = xa_air_opt_loop_emit(
      al_tail(z1),
      "lv_zo",
      "i64",
      "l.or",
      al_list(al_head(z0), al_head(z1)),
      fx
    );
    const auto c_ov = xa_air_opt_loop_emit(
      al_tail(zo),
      "lv_no",
      "b1",
      "l.eq",
      al_list(al_head(zo), sexp(al_sym("imm-i"), int64_t{0})),
      fx
    );
    const auto ilo = [&]() -> AlVal {
      if (al_truthy(tag_p)) {
        return xa_air_opt_loop_emit(
          al_tail(c_ov),
          "lv_il",
          "i64",
          "l.sar",
          al_list(al_nth(int64_t{0}, lo_r), sexp(al_sym("imm-i"), int64_t{3})),
          fx
        );
      } else {
        return al_cons(al_nth(int64_t{0}, lo_r), al_tail(c_ov));
      }
    }();
    const auto ihi = [&]() -> AlVal {
      if (al_truthy(tag_p)) {
        return xa_air_opt_loop_emit(
          al_tail(ilo),
          "lv_ih",
          "i64",
          "l.sar",
          al_list(al_nth(int64_t{0}, hi_r), sexp(al_sym("imm-i"), int64_t{3})),
          fx
        );
      } else {
        return al_cons(al_nth(int64_t{0}, hi_r), al_tail(ilo));
      }
    }();
    const auto c_ge = xa_air_opt_loop_emit(
      al_tail(ihi),
      "lv_ge",
      "b1",
      "l.ge",
      al_list(al_head(ilo), sexp(al_sym("imm-i"), int64_t{0})),
      fx
    );
    const auto c_lt = xa_air_opt_lv_chk_len(mb, int64_t{3}, al_head(ihi), al_tail(c_ge), fx);
    const auto ob = [&]() -> AlVal {
      if (al_truthy(tag_p)) {
        return xa_air_opt_loop_emit(
          al_tail(c_lt),
          "lv_ou",
          "i64",
          "l.sar",
          al_list(al_head(mo), sexp(al_sym("imm-i"), int64_t{3})),
          fx
        );
      } else {
        return al_cons(al_head(mo), al_tail(c_lt));
      }
    }();
    const auto boff = xa_air_opt_loop_emit(
      al_tail(ob),
      "lv_bo",
      "i64",
      "l.add",
      al_list(al_head(ob), sexp(al_sym("imm-i"), int64_t{11})),
      fx
    );
    const auto cs0 = al_list(al_head(c_ov), al_head(c_ge), al_head(c_lt));
    if (al_truthy(tag_p)) {
      const auto al = xa_air_opt_loop_emit(
        al_tail(boff),
        "lv_oa",
        "i64",
        "l.and",
        al_list(al_head(mo), sexp(al_sym("imm-i"), int64_t{7})),
        fx
      );
      const auto c_al = xa_air_opt_loop_emit(
        al_tail(al),
        "lv_oc",
        "b1",
        "l.eq",
        al_list(al_head(al), sexp(al_sym("imm-i"), int64_t{0})),
        fx
      );
      return al_list(al_head(boff), al_cons(al_head(c_al), cs0), al_tail(c_al));
    } else {
      return al_list(al_head(boff), cs0, al_tail(boff));
    }
  }
}

/// Materializes base, preheader bounds/overflow guards, byte offset and optional mask broadcast for one `v.sdot` term.
[[nodiscard]] AlVal xa_air_opt_lv_u8_chk_term(auto term, auto pr, auto b0, auto lm1, auto iv, auto lp, auto fx, auto am, auto ms) {
  const auto mb = xa_air_opt_loop_mat(al_nth(int64_t{1}, term), lp, fx, am, ms, int64_t{0});
  const auto os = al_nth(int64_t{2}, term);
  const auto vbty = al_list(al_sym("vec"), "i8", int64_t{16});
  const auto prep = [&]() -> AlVal {
    if (al_is_null(mb)) {
      return nullptr;
    } else if (al_eq(al_head(os), al_sym("zero"))) {
      const auto cl = xa_air_opt_lv_chk_len(al_head(mb), int64_t{3}, al_at_c<3>(pr), al_tail(mb), fx);
      return al_list(nullptr, al_list(al_head(cl)), al_tail(cl));
    } else {
      return xa_air_opt_lv_u8_chk_off(al_head(mb), os, pr, b0, lm1, iv, lp, fx, am, al_tail(mb));
    }
  }();
  if (al_is_null(prep)) {
    return nullptr;
  } else if (al_eq(al_head(term), al_sym("mask"))) {
    const auto vm = xa_air_opt_loop_emit(
      al_nth(int64_t{2}, prep),
      "lv_vm",
      vbty,
      "v.broadcast",
      al_list(
        al_list(al_sym("imm-type"), vbty),
        al_list(al_sym("imm-i"), al_nth(int64_t{3}, term))
      ),
      fx
    );
    return al_list(
      al_head(mb),
      al_nth(int64_t{0}, prep),
      al_head(vm),
      al_nth(int64_t{1}, prep),
      al_tail(vm)
    );
  } else {
    return al_list(
      al_head(mb),
      al_nth(int64_t{0}, prep),
      nullptr,
      al_nth(int64_t{1}, prep),
      al_nth(int64_t{2}, prep)
    );
  }
}

/// Checks `b0 >= 0`, `(b0 & 7) == 0`, and `tc <= max_tc`, then builds the 16-wide `v.sdot` loop: `(fn . vhdr)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_emit_u8_sdot(auto fn, auto fx, auto lp, auto iv, auto spec) {
  const auto dk = xa_air_opt_loop_disp(lp, fx, AlMap{});
  const auto am = al_at_c<2>(dk);
  const auto pr = xa_air_opt_lv_pre_range(lp, iv, fx, dk, int64_t{16});
  const auto b0 = al_if(al_is_null(pr), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_b0(iv, dk, al_at_c<4>(pr), fx); });
  const auto lm1 = [&]() -> AlVal {
    if (al_is_null(b0)) {
      return nullptr;
    } else {
      return xa_air_opt_loop_emit(
        al_tail(b0),
        "lv_lm",
        "i64",
        "l.sub",
        al_list(al_at_c<2>(pr), sexp(al_sym("imm-i"), int64_t{1})),
        fx
      );
    }
  }();
  const auto tc = [&]() -> AlVal {
    if (al_is_null(lm1)) {
      return nullptr;
    } else {
      return xa_air_opt_loop_emit(
        al_tail(lm1),
        "lv_tc",
        "i64",
        "l.sub",
        al_list(al_at_c<2>(pr), al_head(b0)),
        fx
      );
    }
  }();
  const auto c_tc = [&]() -> AlVal {
    if (al_is_null(tc)) {
      return nullptr;
    } else {
      return xa_air_opt_loop_emit(
        al_tail(tc),
        "lv_cm",
        "b1",
        "l.le",
        al_list(
          al_head(tc),
          al_list(
            al_sym("imm-i"),
            (al_truthy(al_at_c<2>(iv)) ? int64_t{4194176} : int64_t{524272})
          )
        ),
        fx
      );
    }
  }();
  const auto c_al = [&]() -> AlVal {
    if (al_is_null(c_tc)) {
      return nullptr;
    } else if (al_truthy(al_at_c<2>(iv))) {
      const auto ba = xa_air_opt_loop_emit(
        al_tail(c_tc),
        "lv_ba",
        "i64",
        "l.and",
        al_list(al_head(b0), sexp(al_sym("imm-i"), int64_t{7})),
        fx
      );
      return xa_air_opt_loop_emit(
        al_tail(ba),
        "lv_bc",
        "b1",
        "l.eq",
        al_list(al_head(ba), sexp(al_sym("imm-i"), int64_t{0})),
        fx
      );
    } else {
      return al_cons(nullptr, al_tail(c_tc));
    }
  }();
  const auto ta = [&]() -> AlVal {
    if (al_is_null(c_al)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_u8_chk_term(
        al_at_c<1>(spec),
        pr,
        al_head(b0),
        al_head(lm1),
        iv,
        lp,
        fx,
        am,
        al_tail(c_al)
      );
    }
  }();
  const auto tb = [&]() -> AlVal {
    if (al_is_null(ta)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_u8_chk_term(
        al_at_c<2>(spec),
        pr,
        al_head(b0),
        al_head(lm1),
        iv,
        lp,
        fx,
        am,
        al_nth(int64_t{4}, ta)
      );
    }
  }();
  if (al_is_null(tb)) {
    return nullptr;
  } else {
    const auto vty = al_list(al_sym("vec"), "i32", int64_t{4});
    const auto vz = xa_air_opt_loop_emit(
      al_nth(int64_t{4}, tb),
      "lv_vz",
      vty,
      "v.broadcast",
      al_list(al_list(al_sym("imm-type"), vty), sexp(al_sym("imm-i"), int64_t{0})),
      fx
    );
    const auto cs0 = al_append(al_nth(int64_t{3}, ta), al_append(al_nth(int64_t{3}, tb), al_cons(al_head(c_tc), al_at_c<0>(pr))));
    const auto all = xa_air_opt_loop_all(
      al_if(al_is_null(al_head(c_al)), [&]() { return cs0; }, [&]() { return al_cons(al_head(c_al), cs0); }),
      al_tail(vz),
      fx
    );
    const auto tk0 = al_at_c<1>(al_tail(all));
    const auto vb_nm = xa_air_opt_loop_fresh_blk(al_at_c<5>(lp), "_vb", int64_t{0}, al_at_c<1>(fx), tk0);
    const auto ve_nm = xa_air_opt_loop_fresh_blk(
      al_at_c<5>(lp),
      "_ve",
      int64_t{0},
      al_at_c<1>(fx),
      al_put(tk0, vb_nm, true)
    );
    const auto tk1 = al_put(al_put(tk0, vb_nm, true), ve_nm, true);
    const auto va_n = xa_air_opt_licm_fresh("lv_va", "_", int64_t{0}, al_at_c<2>(fx), tk1);
    const auto vh = xa_air_opt_lv_mk_vhdr(
      lp,
      iv,
      fx,
      al_at_c<1>(pr),
      al_list(al_list(va_n, vty)),
      vb_nm,
      ve_nm,
      al_put(tk1, va_n, true)
    );
    const auto vbody = xa_air_opt_lv_u8_sdot_body(
      vb_nm,
      al_nth(int64_t{1}, vh),
      al_nth(int64_t{2}, vh),
      al_nth(int64_t{3}, vh),
      al_nth(int64_t{4}, vh),
      ta,
      tb,
      iv,
      fx,
      al_nth(int64_t{5}, vh)
    );
    const auto dps = xa_air_opt_loop_param_vars(al_at_c<1>(dk), nullptr);
    const auto dterm = xa_air_mk_term(
      "br",
      al_list(
        al_head(all),
        al_list(al_sym("blk-ref"), al_nth(int64_t{1}, vh), al_append(dps, al_list(al_head(vz)))),
        al_list(al_sym("blk-ref"), al_at_c<5>(lp), dps)
      ),
      nullptr,
      nullptr
    );
    return al_cons(xa_air_opt_loop_assemble(
      fn,
      fx,
      lp,
      AlMap{},
      al_list(
        xa_air_opt_loop_disp_blk(dk, al_tail(all), dterm),
        al_nth(int64_t{0}, vh),
        al_head(vbody),
        xa_air_opt_lv_u8_sdot_exit(ve_nm, lp, spec, fx, al_tail(vbody))
      ),
      al_at_c<0>(dk)
    ), al_nth(int64_t{1}, vh));
  }
}

/// Builds the 16-wide `v.sdot` loop body block: returns `(blk . taken)`.
[[nodiscard]] AlVal xa_air_opt_lv_u8_sdot_body(auto vb_nm, auto vh_nm, auto hvars, auto evars, auto xv, auto ta, auto tb, auto iv, auto fx, auto taken) {
  const auto vbty = al_list(al_sym("vec"), "i8", int64_t{16});
  const auto vty = al_list(al_sym("vec"), "i32", int64_t{4});
  const auto ms0 = xa_air_opt_loop_ms(taken);
  const auto u = [&]() -> AlVal {
    if (al_truthy(al_at_c<2>(iv))) {
      return xa_air_opt_loop_emit(
        ms0,
        "lv_vu",
        "i64",
        "l.sar",
        al_list(xv, sexp(al_sym("imm-i"), int64_t{3})),
        fx
      );
    } else {
      return al_cons(xv, ms0);
    }
  }();
  const auto oa = xa_air_opt_loop_emit(
    al_tail(u),
    "lv_oa",
    "i64",
    "l.add",
    al_list(
      al_head(u),
      al_if(al_is_null(al_nth(int64_t{1}, ta)), [&]() { return sexp(al_sym("imm-i"), int64_t{11}); }, [&]() { return al_nth(int64_t{1}, ta); })
    ),
    fx
  );
  const auto ob = [&]() -> AlVal {
    if (al_is_null(al_nth(int64_t{1}, ta)) && al_is_null(al_nth(int64_t{1}, tb))) {
      return oa;
    } else {
      return xa_air_opt_loop_emit(
        al_tail(oa),
        "lv_ob",
        "i64",
        "l.add",
        al_list(
          al_head(u),
          al_if(al_is_null(al_nth(int64_t{1}, tb)), [&]() { return sexp(al_sym("imm-i"), int64_t{11}); }, [&]() { return al_nth(int64_t{1}, tb); })
        ),
        fx
      );
    }
  }();
  const auto la0 = xa_air_opt_loop_emit(
    al_tail(ob),
    "lv_la",
    vbty,
    "v.load",
    al_list(al_list(al_sym("imm-type"), vbty), al_nth(int64_t{0}, ta), al_head(oa)),
    fx
  );
  const auto la = [&]() -> AlVal {
    if (al_is_null(al_nth(int64_t{2}, ta))) {
      return la0;
    } else {
      return xa_air_opt_loop_emit(
        al_tail(la0),
        "lv_ma",
        vbty,
        "v.and",
        al_list(al_head(la0), al_nth(int64_t{2}, ta)),
        fx
      );
    }
  }();
  const auto lb0 = xa_air_opt_loop_emit(
    al_tail(la),
    "lv_lb",
    vbty,
    "v.load",
    al_list(al_list(al_sym("imm-type"), vbty), al_nth(int64_t{0}, tb), al_head(ob)),
    fx
  );
  const auto lb = [&]() -> AlVal {
    if (al_is_null(al_nth(int64_t{2}, tb))) {
      return lb0;
    } else {
      return xa_air_opt_loop_emit(
        al_tail(lb0),
        "lv_mb",
        vbty,
        "v.and",
        al_list(al_head(lb0), al_nth(int64_t{2}, tb)),
        fx
      );
    }
  }();
  const auto va2 = xa_air_opt_loop_emit(
    al_tail(lb),
    "lv_vd",
    vty,
    "v.sdot",
    al_list(al_nth(int64_t{0}, evars), al_head(la), al_head(lb)),
    fx
  );
  const auto in = xa_air_opt_lv_step_iv(xv, iv, int64_t{16}, al_tail(va2), fx);
  const auto blk = xa_air_mk_blk(
    int64_t{-1},
    vb_nm,
    nullptr,
    xa_air_list_to_vec(al_reverse(al_at_c<0>(al_tail(in)))),
    xa_air_opt_loop_jump(
      al_list(
        al_sym("blk-ref"),
        vh_nm,
        al_append(xa_air_opt_lv_set_nth(hvars, al_at_c<0>(iv), al_head(in), int64_t{0}, nullptr), al_list(al_head(va2)))
      )
    ),
    nullptr
  );
  return al_cons(blk, al_at_c<1>(al_tail(in)));
}

/// Builds the `v.sdot` horizontal reduction exit block jumping to the scalar remainder loop.
[[nodiscard]] AlVal xa_air_opt_lv_u8_sdot_exit(auto ve_nm, auto lp, auto spec, auto fx, auto taken) {
  const auto vty = al_list(al_sym("vec"), "i32", int64_t{4});
  const auto hps = xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp)));
  const auto r = xa_air_opt_loop_name_vals(hps, fx, AlMap{}, taken);
  const auto eps0 = xa_air_opt_loop_ren_params(hps, al_head(r), nullptr);
  const auto hvs = xa_air_opt_loop_param_vars(eps0, nullptr);
  const auto va_n = xa_air_opt_licm_fresh("lv_ea", "_", int64_t{0}, al_at_c<2>(fx), al_tail(r));
  const auto sm = xa_air_opt_lv_red4_i32(
    al_list(al_sym("var"), va_n),
    "l.add",
    xa_air_opt_loop_ms(al_put(al_tail(r), va_n, true)),
    fx
  );
  const auto aidx = al_at_c<3>(spec);
  const auto comb = xa_air_opt_lv_add_acc(al_head(sm), al_nth(aidx, hvs), al_at_c<4>(spec), al_tail(sm), fx);
  return xa_air_mk_blk(
    int64_t{-1},
    ve_nm,
    al_append(eps0, al_list(al_list(va_n, vty))),
    xa_air_list_to_vec(al_reverse(al_at_c<0>(al_tail(comb)))),
    xa_air_opt_loop_jump(
      al_list(
        al_sym("blk-ref"),
        al_at_c<5>(lp),
        xa_air_opt_lv_set_nth(hvs, aidx, al_head(comb), int64_t{0}, nullptr)
      )
    ),
    nullptr
  );
}

/// True when `op` with `attrs` is a plain non-safepoint memory store that cannot allocate, move objects, or run GC.
[[nodiscard]] AlVal xa_air_opt_gvn_store_only_p(auto op, auto attrs) {
  return ((!al_truthy(xa_air_opt_gvn_special_attrs_p(attrs))) &&
    (al_equal(op, "l.store") || al_equal(op, "l.storex") || al_equal(op, "v.store")));
}

/// True when GVN key `k` remains valid across a plain non-safepoint store.
// local
[[nodiscard]] AlVal xa_air_opt_gvn_store_keep_p(auto k, auto valtbl) {
  if (!al_truthy(xa_air_opt_gvn_key_mem_p(k))) {
    return true;
  } else if ((al_len(k) > int64_t{17}) && al_string_eq_at(k, int64_t{0}, "l.load:var:6:i64:")) {
    return xa_air_opt_licm_str_kind_p(xa_air_v_val_facts(al_sub(k, int64_t{17}, al_len(k)), valtbl));
  } else if ((al_len(k) > int64_t{17}) && al_string_eq_at(k, int64_t{0}, "l.load:var:3:i64:")) {
    return xa_air_opt_licm_pvec_kind_p(xa_air_v_val_facts(al_sub(k, int64_t{17}, al_len(k)), valtbl));
  } else {
    return nullptr;
  }
}

/// True when every key of `ks` survives a plain store, letting the caller reuse `av` without allocation.
// local
[[nodiscard]] AlVal xa_air_opt_gvn_store_all_p(auto ks, auto valtbl) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_truthy(xa_air_opt_gvn_store_keep_p(al_head(ks), valtbl))) {
    return xa_air_opt_gvn_store_all_p(al_tail(ks), valtbl);
  } else {
    return nullptr;
  }
}

/// Rebuilds a GVN pmap keeping only keys that survive a plain non-safepoint store.
// local
[[nodiscard]] AlVal xa_air_opt_gvn_store_rebuild(auto ks, auto src, auto valtbl, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto keep = xa_air_opt_gvn_store_keep_p(k, valtbl);
    return xa_air_opt_gvn_store_rebuild(
      al_tail(ks),
      src,
      valtbl,
      al_if(al_truthy(keep), [&]() { return xa_air_opt_pmap_put(acc, k, al_get(src, k)); }, [&]() { return acc; })
    );
  }
}

/// Handles a GVN barrier in `xa-air-opt-gvn-insts`.
[[nodiscard]] AlVal xa_air_opt_gvn_on_barrier(auto op, auto attrs, auto av, auto vctx, auto valtbl) {
  if ((!al_is_null(vctx)) && al_truthy(xa_air_opt_gvn_store_only_p(op, attrs))) {
    const auto m = al_at_c<0>(av);
    const auto ks = al_map_keys(m);
    if (al_truthy(xa_air_opt_gvn_store_all_p(ks, valtbl))) {
      return av;
    } else {
      const auto pm = xa_air_opt_gvn_store_rebuild(ks, m, valtbl, xa_air_opt_pmap_empty());
      return std::vector<AlVal>{
        al_at_c<0>(pm),
        al_at_c<1>(pm),
        al_at_c<2>(pm),
        xa_air_opt_gvn_av_safe(av),
      };
    }
  } else {
    return xa_air_opt_gvn_filter_pure(av);
  }
}

/// Extracts `(root-var . delta)` when `ins` is `(= (d i64) (l.add/l.sub (var x) (imm-i k)))` with `x : i64`, flattening `add-m`.
// local
[[nodiscard]] AlVal xa_air_opt_l_idx_add_entry(auto op, auto args, auto add_m, auto valtbl) {
  if (!(al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_null(al_tail(al_tail(args))))) {
    return nullptr;
  } else {
    const auto a0 = al_nth(int64_t{0}, args);
    const auto a1 = al_nth(int64_t{1}, args);
    const auto t0 = xa_air_v_op_tag(a0);
    const auto t1 = xa_air_v_op_tag(a1);
    const auto pair = [&]() -> AlVal {
      if (al_equal(op, "l.add") && al_eq(t0, al_sym("var")) && al_eq(t1, al_sym("imm-i"))) {
        return al_cons(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1));
      } else if (al_equal(op, "l.add") && al_eq(t0, al_sym("imm-i")) && al_eq(t1, al_sym("var"))) {
        return al_cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0));
      } else if (al_equal(op, "l.sub") && al_eq(t0, al_sym("var")) && al_eq(t1, al_sym("imm-i"))) {
        const auto k = xa_air_v_op_arg1(a1);
        if (al_is_int(k) && (!al_is_f64(k)) && al_truthy(xa_air_l_fixnum_fits(k))) {
          return al_cons(xa_air_v_op_arg1(a0), (int64_t{0} - k));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(pair) ||
      (!al_is_int(al_tail(pair))) ||
      al_is_f64(al_tail(pair)) ||
      (!al_truthy(xa_air_l_fixnum_fits(al_tail(pair)))) ||
      (!(al_truthy(xa_air_v_type_is_p(xa_air_v_val_type(al_head(pair), valtbl), "i64"))))) {
      return nullptr;
    } else {
      const auto prev = al_get(add_m, al_head(pair));
      if (al_is_null(prev) || al_eq(al_head(prev), al_sym("shl"))) {
        return pair;
      } else {
        const auto sum = (al_tail(prev) + al_tail(pair));
        if (al_truthy(xa_air_l_fixnum_fits(sum))) {
          return al_cons(al_head(prev), sum);
        } else {
          return pair;
        }
      }
    }
  }
}

/// Returns native scaled-index byte scale `4` (`i32`, `k=2`) or `8` (`i64`/`val`/`ptr`/`f64`, `k=3`) for `(l.shl x k)`, else 0.
// local
[[nodiscard]] int64_t xa_air_opt_l_idx_shl_scale(auto tyop, int64_t k) {
  const auto ts = al_str(xa_air_v_op_arg1(tyop));
  if ((k == int64_t{2}) && al_equal(ts, "i32")) {
    return int64_t{4};
  } else if ((k == int64_t{3}) &&
    (al_equal(ts, "i64") || al_equal(ts, "val") || al_equal(ts, "ptr") || al_equal(ts, "f64"))) {
    return int64_t{8};
  } else {
    return int64_t{0};
  }
}

/// Folds `(l.loadx (type T) base (l.add x k) sc [d])` into `(l.loadx (type T) base x sc (d + k*sc))` when disp is 0..
// local
[[nodiscard]] AlVal xa_air_opt_l_idx_fold_loadx(auto ins, auto args, auto add_m) {
  const auto n = xa_list_len(args);
  if ((n < int64_t{4}) ||
    (n > int64_t{5}) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-type")))) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("var")))) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, args)), al_sym("imm-i"))))) {
    return nullptr;
  } else {
    const auto hit = al_get(add_m, xa_air_v_op_arg1(al_nth(int64_t{2}, args)));
    const auto sc = xa_air_v_op_arg1(al_nth(int64_t{3}, args));
    const auto d = [&]() -> AlVal {
      if (n == int64_t{4}) {
        return int64_t{0};
      } else if (al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, args)), al_sym("imm-i"))) {
        return xa_air_v_op_arg1(al_nth(int64_t{4}, args));
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(hit) ||
      al_is_null(d) ||
      (!al_is_int(sc)) ||
      al_is_f64(sc) ||
      (!al_truthy(xa_air_l_fixnum_fits(sc))) ||
      (!al_is_int(d)) ||
      al_is_f64(d)) {
      return nullptr;
    } else if (al_eq(al_head(hit), al_sym("shl"))) {
      const auto nsc = al_if((sc == int64_t{1}), [&]() { return xa_air_opt_l_idx_shl_scale(al_nth(int64_t{0}, args), al_nth(int64_t{2}, hit)); }, [&]() { return int64_t{0}; });
      if (nsc > int64_t{0}) {
        return xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          "l.loadx",
          [&]() -> AlVal {
            if (n == int64_t{5}) {
              return al_list(
                al_nth(int64_t{0}, args),
                al_nth(int64_t{1}, args),
                al_list(al_sym("var"), al_nth(int64_t{1}, hit)),
                al_list(al_sym("imm-i"), nsc),
                al_nth(int64_t{4}, args)
              );
            } else {
              return al_list(
                al_nth(int64_t{0}, args),
                al_nth(int64_t{1}, args),
                al_list(al_sym("var"), al_nth(int64_t{1}, hit)),
                al_list(al_sym("imm-i"), nsc)
              );
            }
          }(),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
      } else {
        return nullptr;
      }
    } else if (!((sc == int64_t{1}) || (sc == int64_t{2}) || (sc == int64_t{4}) || (sc == int64_t{8}))) {
      return nullptr;
    } else {
      const auto nd = (d + (al_tail(hit) * sc));
      if ((nd >= int64_t{0}) && (nd <= int64_t{4095})) {
        return xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          "l.loadx",
          al_list(
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            al_list(al_sym("var"), al_head(hit)),
            al_nth(int64_t{3}, args),
            al_list(al_sym("imm-i"), nd)
          ),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Folds `(l.storex (type T) base (l.add x k) sc [d] val)` into `(l.storex (type T) base x sc (d + k*sc) val)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_idx_fold_storex(auto ins, auto args, auto add_m) {
  const auto n = xa_list_len(args);
  if ((n < int64_t{5}) ||
    (n > int64_t{6}) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("imm-type")))) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("var")))) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, args)), al_sym("imm-i"))))) {
    return nullptr;
  } else {
    const auto hit = al_get(add_m, xa_air_v_op_arg1(al_nth(int64_t{2}, args)));
    const auto sc = xa_air_v_op_arg1(al_nth(int64_t{3}, args));
    const auto d = [&]() -> AlVal {
      if (n == int64_t{5}) {
        return int64_t{0};
      } else if (al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, args)), al_sym("imm-i"))) {
        return xa_air_v_op_arg1(al_nth(int64_t{4}, args));
      } else {
        return nullptr;
      }
    }();
    const auto vop = al_if((n == int64_t{6}), [&]() { return al_nth(int64_t{5}, args); }, [&]() { return al_nth(int64_t{4}, args); });
    if (al_is_null(hit) ||
      al_eq(al_head(hit), al_sym("shl")) ||
      al_is_null(d) ||
      (!al_is_int(sc)) ||
      al_is_f64(sc) ||
      (!al_truthy(xa_air_l_fixnum_fits(sc))) ||
      (!al_is_int(d)) ||
      al_is_f64(d) ||
      (!((sc == int64_t{1}) || (sc == int64_t{2}) || (sc == int64_t{4}) || (sc == int64_t{8})))) {
      return nullptr;
    } else {
      const auto nd = (d + (al_tail(hit) * sc));
      if ((nd >= int64_t{0}) && (nd <= int64_t{4095})) {
        return xa_air_mk_inst(
          nullptr,
          "l.storex",
          al_list(
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            al_list(al_sym("var"), al_head(hit)),
            al_nth(int64_t{3}, args),
            al_list(al_sym("imm-i"), nd),
            vop
          ),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Rewrites one block's indexed loads and stores without crossing any safepoint barrier.
// local
[[nodiscard]] AlVal xa_air_opt_l_idx_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto add_m, auto sar3_m, auto bsar_m, auto safe_m, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }), chg);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto attrs = xa_air_inst_attrs(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto rw0 = [&]() -> AlVal {
      if (al_len(add_m) == int64_t{0}) {
        return nullptr;
      } else if (al_equal(op, "l.loadx")) {
        return xa_air_opt_l_idx_fold_loadx(ins, args, add_m);
      } else if (al_equal(op, "l.storex")) {
        return xa_air_opt_l_idx_fold_storex(ins, args, add_m);
      } else {
        return nullptr;
      }
    }();
    const auto sr = [&]() -> AlVal {
      if (al_is_null(rw0) &&
        (al_len(sar3_m) > int64_t{0}) &&
        (al_equal(op, "l.loadx") || al_equal(op, "l.storex"))) {
        return xa_air_opt_l_idx_fold_sar3(ins, op, args, sar3_m, bsar_m, safe_m, valtbl);
      } else {
        return al_cons(nullptr, bsar_m);
      }
    }();
    const auto rw = al_if(al_is_null(rw0), [&]() { return al_head(sr); }, [&]() { return rw0; });
    const auto bsar1 = al_tail(sr);
    const auto ins1 = al_if(al_is_null(rw), [&]() { return ins; }, [&]() { return rw; });
    const auto chg1 = al_or(chg, [&]() -> AlVal { return (!al_is_null(rw)); });
    const auto nacc = [&]() -> AlVal {
      if (al_truthy(chg)) {
        return al_cons(ins1, acc);
      } else if (!al_is_null(rw)) {
        return al_cons(ins1, xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr));
      } else {
        return nullptr;
      }
    }();
    const auto is_bar = al_or(
      al_equal(op, "h.arena.exit"),
      [&]() -> AlVal {
        return al_and(
          xa_air_opt_gvn_barrier_p(op, attrs),
          [&]() -> AlVal {
            return (!(al_truthy(xa_air_opt_gvn_store_only_p(op, attrs))));
          }
        );
      }
    );
    const auto nadd = [&]() -> AlVal {
      if (al_truthy(is_bar)) {
        return AlMap{};
      } else if ((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
        al_is_pair(dsts) &&
        al_is_null(al_tail(dsts)) &&
        al_equal(xa_air_v_dst_type(al_head(dsts)), "i64")) {
        const auto e = xa_air_opt_l_idx_add_entry(op, args, add_m, valtbl);
        if (al_is_null(e)) {
          return add_m;
        } else {
          return al_put(add_m, xa_air_v_dst_name(al_head(dsts)), e);
        }
      } else if (al_equal(op, "l.shl") &&
        al_is_null(attrs) &&
        al_is_pair(dsts) &&
        al_is_null(al_tail(dsts)) &&
        al_equal(xa_air_v_dst_type(al_head(dsts)), "i64") &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
        al_truthy(xa_air_v_type_is_p(
          xa_air_v_val_type(xa_air_v_op_arg1(al_nth(int64_t{0}, args)), valtbl),
          "i64"
        )) &&
        al_truthy([&]() -> AlVal {
          const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
          return (al_is_int(k) && (!al_is_f64(k)) && ((k == int64_t{2}) || (k == int64_t{3})));
        }())) {
        return al_put(add_m, xa_air_v_dst_name(al_head(dsts)), al_list(
          al_sym("shl"),
          xa_air_v_op_arg1(al_nth(int64_t{0}, args)),
          xa_air_v_op_arg1(al_nth(int64_t{1}, args))
        ));
      } else {
        return add_m;
      }
    }();
    const auto nsar3 = [&]() -> AlVal {
      if (al_truthy(is_bar)) {
        return AlMap{};
      } else if (al_equal(op, "l.sar") &&
        al_is_pair(dsts) &&
        al_is_null(al_tail(dsts)) &&
        al_equal(xa_air_v_dst_type(al_head(dsts)), "i64")) {
        const auto se = xa_air_opt_l_idx_sar3_entry(args, add_m, valtbl);
        if (al_is_null(se)) {
          return sar3_m;
        } else {
          return al_put(sar3_m, xa_air_v_dst_name(al_head(dsts)), se);
        }
      } else {
        return sar3_m;
      }
    }();
    const auto nsafe = xa_air_opt_l_idx_safe_track(op, args, dsts, safe_m, valtbl);
    const auto nbsar = al_if(al_truthy(is_bar), [&]() { return AlMap{}; }, [&]() { return bsar1; });
    return xa_air_opt_l_idx_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      valtbl,
      nadd,
      nsar3,
      nbsar,
      nsafe,
      nacc,
      chg1
    );
  }
}

/// Applies `xa-air-opt-l-idx-insts` and `xa-air-opt-l-sink-cmp-sel` across blocks `b..nb-1`, returning `(blocks . changed)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_idx_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto valtbl, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blocks; }), chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto r0 = xa_air_opt_l_idx_insts(
      insts,
      int64_t{0},
      al_len(insts),
      valtbl,
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{},
      nullptr,
      nullptr
    );
    const auto r1 = xa_air_opt_l_sink_cmp_sel(
      al_head(r0),
      int64_t{0},
      al_len(al_head(r0)),
      nullptr,
      nullptr
    );
    const auto bchg = al_or(al_tail(r0), [&]() -> AlVal { return al_tail(r1); });
    const auto nblk = [&]() -> AlVal {
      if (al_truthy(bchg)) {
        return xa_air_mk_blk(
          xa_air_blk_id(blk),
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_head(r1),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        );
      } else {
        return blk;
      }
    }();
    return xa_air_opt_l_idx_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      valtbl,
      al_cons(nblk, acc),
      al_or(chg, [&]() -> AlVal { return bchg; })
    );
  }
}

/// Post-loop `-O2` pass folding intra-block `(l.add x k)` offsets directly into `l.loadx`/`l.storex` displacements.
[[nodiscard]] AlVal xa_air_opt_l_idx_disp_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto r = xa_air_opt_l_idx_blks(
      blocks,
      int64_t{0},
      al_len(blocks),
      xa_air_fn_valtbl(fn),
      nullptr,
      nullptr
    );
    if (!al_truthy(al_tail(r))) {
      return fn;
    } else {
      return xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(fn, al_head(r), xa_air_fn_blkidx(fn)));
    }
  }
}

/// True when `insts[i..n)` contains an overflow-checked arithmetic op (`l.add.ovf`, `l.sub.ovf`.
// local
[[nodiscard]] AlVal xa_air_opt_l_has_ovf_p(std::vector<AlVal> insts, int64_t i, int64_t n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)));
    if (al_equal(op, "l.add.ovf") || al_equal(op, "l.sub.ovf") || al_equal(op, "l.mul.ovf")) {
      return true;
    } else {
      return xa_air_opt_l_has_ovf_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Canonical string representation of one scalar operand (`var` or `imm-i`) for intra-block CSE keys, else nil.
// local
[[nodiscard]] AlVal xa_air_opt_l_ovf_op_str(auto opnd) {
  const auto tg = xa_air_v_op_tag(opnd);
  if (al_eq(tg, al_sym("var"))) {
    const auto vn = xa_air_v_op_arg1(opnd);
    return al_cat("v", al_str(al_len(vn)), ":", vn);
  } else if (al_eq(tg, al_sym("imm-i"))) {
    return al_cat("i:", al_str(xa_air_v_op_arg1(opnd)));
  } else if (al_eq(tg, al_sym("imm-type"))) {
    return al_cat("t:", al_str(xa_air_v_op_arg1(opnd)));
  } else {
    return nullptr;
  }
}

/// Lexicographic `a > b` over strings in pure Stage-0 Lisp for canonicalizing commutative CSE keys.
// local
[[nodiscard]] bool xa_air_opt_l_ovf_str_gt_loop(std::string a, std::string b, int64_t i, int64_t na, int64_t nb) {
  if (i >= na) {
    return false;
  } else if (i >= nb) {
    return true;
  } else {
    const auto ca = al_at(a, i);
    const auto cb = al_at(b, i);
    if (ca > cb) {
      return true;
    } else if (ca < cb) {
      return false;
    } else {
      return xa_air_opt_l_ovf_str_gt_loop(a, b, al_fx_add(i, int64_t{1}), na, nb);
    }
  }
}

/// Builds a canonical key for a 1- or 2-arg pure op, ordering commutative operands lexicographically.
// local
[[nodiscard]] AlVal xa_air_opt_l_ovf_key(auto op, auto args, auto comm_p) {
  if (!al_is_pair(args)) {
    return nullptr;
  } else if (al_is_null(al_tail(args))) {
    const auto s0 = xa_air_opt_l_ovf_op_str(al_head(args));
    if (al_is_null(s0)) {
      return nullptr;
    } else {
      return al_cat(op, "|", s0);
    }
  } else if (al_is_null(al_tail(al_tail(args)))) {
    const auto s0 = xa_air_opt_l_ovf_op_str(al_nth(int64_t{0}, args));
    const auto s1 = xa_air_opt_l_ovf_op_str(al_nth(int64_t{1}, args));
    if (al_is_null(s0) || al_is_null(s1)) {
      return nullptr;
    } else if (al_truthy(comm_p) &&
      xa_air_opt_l_ovf_str_gt_loop(s0, s1, int64_t{0}, al_len(s0), al_len(s1))) {
      return al_cat(op, "|", s1, "|", s0);
    } else {
      return al_cat(op, "|", s0, "|", s1);
    }
  } else {
    return nullptr;
  }
}

/// Merges two small variable sets (maps `v -> t`) up to cap 48 for `l.and`/`l.or` idempotence tracking.
// local
[[nodiscard]] AlVal xa_air_opt_l_ovf_set_merge(auto ks, auto m, auto cap) {
  if (al_is_null(ks) || (al_len(m) >= cap)) {
    return m;
  } else {
    return xa_air_opt_l_ovf_set_merge(al_tail(ks), al_put(m, al_head(ks), true), cap);
  }
}

/// Returns the combined operand set of `(op va vb)` for associative/idempotent `l.and` or `l.or`.
// local
[[nodiscard]] AlVal xa_air_opt_l_ovf_chain_set(auto va, auto vb, auto cm) {
  const auto sa = al_get(cm, va);
  const auto sb = al_get(cm, vb);
  const auto m0 = al_put(al_put(al_if(al_is_null(sa), [&]() { return AlMap{}; }, [&]() { return sa; }), va, true), vb, true);
  if (al_is_null(sb)) {
    return m0;
  } else {
    return xa_air_opt_l_ovf_set_merge(al_map_keys(sb), m0, int64_t{48});
  }
}

/// Checks whether `(l.and va vb)` or `(l.or va vb)` is redundant with a same-typed operand already folded into the chain.
// local
[[nodiscard]] AlVal xa_air_opt_l_ovf_idemp(auto a0, auto a1, auto d0ty, auto cm, auto valtbl) {
  if (al_eq(xa_air_v_op_tag(a0), al_sym("var")) && al_eq(xa_air_v_op_tag(a1), al_sym("var"))) {
    const auto va = xa_air_v_op_arg1(a0);
    const auto vb = xa_air_v_op_arg1(a1);
    const auto sa = al_get(cm, va);
    const auto sb = al_get(cm, vb);
    const auto r = [&]() -> AlVal {
      if (al_equal(va, vb)) {
        return a0;
      } else if ((!al_is_null(sa)) && al_has(sa, vb)) {
        return a0;
      } else if ((!al_is_null(sb)) && al_has(sb, va)) {
        return a1;
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(r)) &&
      al_truthy(xa_air_type_eq_p(d0ty, xa_air_v_val_type(xa_air_v_op_arg1(r), valtbl)))) {
      return r;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Classifies pure 1-result ops eligible for intra-block CSE alongside `*.ovf` dispatch deduplication.
// local
[[nodiscard]] AlVal xa_air_opt_l_ovf_pure_comm(auto op) {
  if (al_equal(op, "l.add") ||
    al_equal(op, "l.mul") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.eq") ||
    al_equal(op, "l.ne")) {
    return al_sym("comm");
  } else if (al_equal(op, "l.zext") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge") ||
    al_equal(op, "l.ult") ||
    al_equal(op, "l.ule") ||
    al_equal(op, "l.ugt") ||
    al_equal(op, "l.uge") ||
    al_equal(op, "l.sar") ||
    al_equal(op, "l.shl")) {
    return al_sym("ord");
  } else {
    return nullptr;
  }
}

/// Deduplicates 2-result `*.ovf`, 1-result pure ops, and redundant `l.and`/`l.or` chain ops inside one block.
// local
[[nodiscard]] AlVal xa_air_opt_l_ovf_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto subst, auto ovf_m, auto pure_m, auto and_m, auto or_m, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }),
      subst,
      chg
    );
  } else {
    const auto orig = al_vec_ref(insts, i);
    const auto ins = al_if((al_len(subst) == int64_t{0}), [&]() { return orig; }, [&]() { return xa_air_opt_subst_inst(orig, subst); });
    const auto sub_chg = (!(al_eq(ins, orig)));
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto facts = xa_air_inst_facts(ins);
    const auto attrs = xa_air_inst_attrs(ins);
    const auto nacc_keep = [&]() -> AlVal {
      if (al_truthy(chg)) {
        return al_cons(ins, acc);
      } else if (al_truthy(sub_chg)) {
        return al_cons(ins, xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr));
      } else {
        return nullptr;
      }
    }();
    const auto chg_keep = al_or(chg, [&]() -> AlVal { return sub_chg; });
    if (al_equal(op, "h.arena.exit") ||
      (al_truthy(xa_air_opt_gvn_barrier_p(op, attrs)) &&
        (!(al_truthy(xa_air_opt_gvn_store_only_p(op, attrs)))))) {
      return xa_air_opt_l_ovf_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        subst,
        AlMap{},
        AlMap{},
        AlMap{},
        AlMap{},
        nacc_keep,
        chg_keep
      );
    } else if (al_is_null(attrs) &&
      (al_equal(op, "l.add.ovf") || al_equal(op, "l.sub.ovf") || al_equal(op, "l.mul.ovf")) &&
      al_is_pair(dsts) &&
      al_is_pair(al_tail(dsts)) &&
      al_is_null(al_tail(al_tail(dsts)))) {
      const auto k = xa_air_opt_l_ovf_key(op, args, (!(al_equal(op, "l.sub.ovf"))));
      const auto hit = al_if(al_is_null(k), [&]() { return nullptr; }, [&]() { return al_get(ovf_m, k); });
      const auto d0 = xa_air_v_dst_name(al_nth(int64_t{0}, dsts));
      const auto d1 = xa_air_v_dst_name(al_nth(int64_t{1}, dsts));
      if ((!al_is_null(hit)) && (al_is_null(facts) || al_equal(facts, al_nth(int64_t{2}, hit)))) {
        return xa_air_opt_l_ovf_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          al_put(al_put(subst, d0, al_list(al_sym("var"), al_nth(int64_t{0}, hit))), d1, al_list(al_sym("var"), al_nth(int64_t{1}, hit))),
          ovf_m,
          pure_m,
          and_m,
          or_m,
          al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); }),
          true
        );
      } else {
        return xa_air_opt_l_ovf_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          subst,
          al_if((al_is_null(k) || (!al_is_null(hit))), [&]() { return ovf_m; }, [&]() { return al_put(ovf_m, k, al_list(d0, d1, facts)); }),
          pure_m,
          and_m,
          or_m,
          nacc_keep,
          chg_keep
        );
      }
    } else if (al_is_null(attrs) && al_is_pair(dsts) && al_is_null(al_tail(dsts))) {
      const auto d0 = xa_air_v_dst_name(al_head(dsts));
      const auto d0ty = xa_air_v_dst_type(al_head(dsts));
      const auto is_and = (al_equal(op, "l.and") && al_is_pair(args) && al_is_pair(al_tail(args)));
      const auto is_or = (al_equal(op, "l.or") && al_is_pair(args) && al_is_pair(al_tail(args)));
      const auto idemp = [&]() -> AlVal {
        if (!al_is_null(facts)) {
          return nullptr;
        } else if (al_truthy(is_and)) {
          return xa_air_opt_l_ovf_idemp(
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            d0ty,
            and_m,
            valtbl
          );
        } else if (al_truthy(is_or)) {
          return xa_air_opt_l_ovf_idemp(
            al_nth(int64_t{0}, args),
            al_nth(int64_t{1}, args),
            d0ty,
            or_m,
            valtbl
          );
        } else {
          return nullptr;
        }
      }();
      const auto pk = al_if((!al_is_null(idemp)), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_ovf_pure_comm(op); });
      const auto k0 = al_if(al_is_null(pk), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_ovf_key(op, args, al_eq(pk, al_sym("comm"))); });
      const auto k = al_if(al_is_null(k0), [&]() { return nullptr; }, [&]() { return al_cat(al_str(d0ty), "|", k0); });
      const auto hit = al_if(al_is_null(k), [&]() { return nullptr; }, [&]() { return al_get(pure_m, k); });
      if (!al_is_null(idemp)) {
        return xa_air_opt_l_ovf_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          al_put(subst, d0, idemp),
          ovf_m,
          pure_m,
          and_m,
          or_m,
          al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); }),
          true
        );
      } else if ((!al_is_null(hit)) &&
        al_truthy(xa_air_type_eq_p(d0ty, al_nth(int64_t{1}, hit))) &&
        (al_is_null(facts) || al_equal(facts, al_nth(int64_t{2}, hit)))) {
        return xa_air_opt_l_ovf_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          al_put(subst, d0, al_list(al_sym("var"), al_nth(int64_t{0}, hit))),
          ovf_m,
          pure_m,
          and_m,
          or_m,
          al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); }),
          true
        );
      } else {
        const auto npure = al_if((al_is_null(k) || (!al_is_null(hit))), [&]() { return pure_m; }, [&]() { return al_put(pure_m, k, al_list(d0, d0ty, facts)); });
        const auto vv_same = al_and(
          al_or(is_and, [&]() -> AlVal { return is_or; }),
          [&]() -> AlVal {
            return al_and(
              al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")),
              [&]() -> AlVal {
                return al_and(
                  al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_type_eq_p(
                        d0ty,
                        xa_air_v_val_type(xa_air_v_op_arg1(al_nth(int64_t{0}, args)), valtbl)
                      ),
                      [&]() -> AlVal {
                        return xa_air_type_eq_p(
                          d0ty,
                          xa_air_v_val_type(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), valtbl)
                        );
                      }
                    );
                  }
                );
              }
            );
          }
        );
        const auto nand = [&]() -> AlVal {
          if (al_truthy(is_and) && al_truthy(vv_same)) {
            return al_put(and_m, d0, xa_air_opt_l_ovf_chain_set(
              xa_air_v_op_arg1(al_nth(int64_t{0}, args)),
              xa_air_v_op_arg1(al_nth(int64_t{1}, args)),
              and_m
            ));
          } else {
            return and_m;
          }
        }();
        const auto nor = [&]() -> AlVal {
          if (al_truthy(is_or) && al_truthy(vv_same)) {
            return al_put(or_m, d0, xa_air_opt_l_ovf_chain_set(
              xa_air_v_op_arg1(al_nth(int64_t{0}, args)),
              xa_air_v_op_arg1(al_nth(int64_t{1}, args)),
              or_m
            ));
          } else {
            return or_m;
          }
        }();
        return xa_air_opt_l_ovf_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          subst,
          ovf_m,
          npure,
          nand,
          nor,
          nacc_keep,
          chg_keep
        );
      }
    } else {
      return xa_air_opt_l_ovf_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        subst,
        ovf_m,
        pure_m,
        and_m,
        or_m,
        nacc_keep,
        chg_keep
      );
    }
  }
}

/// Walks blocks `b..nb-1`, running `xa-air-opt-l-ovf-insts` on any block that contains a `*.ovf` instruction.
// local
[[nodiscard]] AlVal xa_air_opt_l_ovf_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto valtbl, auto gsubst, auto acc, auto chg) {
  if (b >= nb) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blocks; }),
      gsubst,
      chg
    );
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = al_len(insts);
    if (!(al_truthy(xa_air_opt_l_has_ovf_p(insts, int64_t{0}, ni)))) {
      return xa_air_opt_l_ovf_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        valtbl,
        gsubst,
        al_cons(blk, acc),
        chg
      );
    } else {
      const auto r = xa_air_opt_l_ovf_insts(
        insts,
        int64_t{0},
        ni,
        valtbl,
        gsubst,
        AlMap{},
        AlMap{},
        AlMap{},
        AlMap{},
        nullptr,
        nullptr
      );
      const auto nsubst = al_nth(int64_t{1}, r);
      const auto term0 = xa_air_blk_term(blk);
      const auto nterm = al_if((al_len(nsubst) == int64_t{0}), [&]() { return term0; }, [&]() { return xa_air_opt_subst_term(term0, nsubst); });
      const auto bchg = al_or(al_nth(int64_t{2}, r), [&]() -> AlVal { return (!(al_eq(nterm, term0))); });
      const auto nblk = [&]() -> AlVal {
        if (al_truthy(bchg)) {
          return xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            al_nth(int64_t{0}, r),
            nterm,
            xa_air_blk_attrs(blk)
          );
        } else {
          return blk;
        }
      }();
      return xa_air_opt_l_ovf_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        valtbl,
        nsubst,
        al_cons(nblk, acc),
        al_or(chg, [&]() -> AlVal { return bchg; })
      );
    }
  }
}

/// Post-loop `-O2` pass deduplicating 2-result `*.ovf` arithmetic and redundant `l.and`/`l.or` chains in dispatch blocks.
[[nodiscard]] AlVal xa_air_opt_l_ovf_cse_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    const auto r = xa_air_opt_l_ovf_blks(
      blocks,
      int64_t{0},
      nb,
      xa_air_fn_valtbl(fn),
      AlMap{},
      nullptr,
      nullptr
    );
    if (!(al_truthy(al_nth(int64_t{2}, r)))) {
      return fn;
    } else {
      const auto b1 = al_nth(int64_t{0}, r);
      const auto gs = al_nth(int64_t{1}, r);
      const auto b2 = al_if((al_len(gs) > int64_t{0}), [&]() { return xa_air_opt_apply_subst_blks(b1, int64_t{0}, nb, gs, nullptr); }, [&]() { return b1; });
      return xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(fn, b2, xa_air_fn_blkidx(fn)));
    }
  }
}

/// True when any block of `blocks[b..nb)` contains an `l.fcmp` instruction (fast gate.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_has_fcmp_p(std::vector<AlVal> blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    if (al_truthy(xa_air_opt_l_fabs_insts_fcmp_p(insts, int64_t{0}, al_len(insts)))) {
      return true;
    } else {
      return xa_air_opt_l_fabs_has_fcmp_p(blocks, al_fx_add(b, int64_t{1}), nb);
    }
  }
}

/// True when `insts[i..n)` contains an `l.fcmp` instruction.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_insts_fcmp_p(std::vector<AlVal> insts, int64_t i, int64_t n) {
  if (i >= n) {
    return nullptr;
  } else if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i))), "l.fcmp")) {
    return true;
  } else {
    return xa_air_opt_l_fabs_insts_fcmp_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// True when `op` is a `var` defined by `(l.bitcast (type f64) (i 0))` (exact IEEE-754 +0.0).
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_zero_p(auto op, auto valtbl, auto blocks) {
  if (!(al_eq(xa_air_v_op_tag(op), al_sym("var")))) {
    return nullptr;
  } else {
    const auto ins = xa_air_opt_l_kgf_def(xa_air_v_op_arg1(op), valtbl, blocks);
    return al_and(
      (!al_is_null(ins)),
      [&]() -> AlVal {
        return al_and(
          al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.bitcast"),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto as = xa_air_inst_args(ins);
              return (al_is_pair(as) &&
                al_is_pair(al_tail(as)) &&
                al_is_null(al_tail(al_tail(as))) &&
                al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
                al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "f64") &&
                al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
                al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{0}));
            }();
          }
        );
      }
    );
  }
}

/// Returns `(x-var z-var)` when `ins` is `(= (c b1) (l.fcmp (sym pred) (var x) (var z)))` with `z == +0.0`.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_match_cmp(auto ins, auto pred, auto valtbl, auto blocks) {
  if (al_is_null(ins) || (!(al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.fcmp")))) {
    return nullptr;
  } else {
    const auto as = xa_air_inst_args(ins);
    if (al_is_pair(as) &&
      al_is_pair(al_tail(as)) &&
      al_is_pair(al_tail(al_tail(as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-sym")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), pred) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_truthy(xa_air_opt_l_fabs_zero_p(al_nth(int64_t{2}, as), valtbl, blocks))) {
      return al_cons(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), xa_air_v_op_arg1(al_nth(int64_t{2}, as)));
    } else {
      return nullptr;
    }
  }
}

/// True when `ins` is `(= (nx f64) (l.fsub (var z) (var x)))`, returning `nx` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_fsub_dst(auto ins, auto x, auto z) {
  if (al_is_null(ins) || (!(al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.fsub")))) {
    return nullptr;
  } else {
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    if (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_is_pair(as) &&
      al_is_pair(al_tail(as)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), z) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), x)) {
      return xa_air_v_dst_name(al_head(ds));
    } else {
      return nullptr;
    }
  }
}

/// True when `ins` is `(= (nv val) (h.const nil))`, returning `nv` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_nil_dst(auto ins) {
  if (al_is_null(ins) || (!(al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "h.const")))) {
    return nullptr;
  } else {
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    if (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-nil"))) {
      return xa_air_v_dst_name(al_head(ds));
    } else {
      return nullptr;
    }
  }
}

/// Returns index where `xs` equals `(var vx)` and `ys` equals `(var vy)` with all other elements equal, else -1.
// local
[[nodiscard]] int64_t xa_air_opt_l_fabs_diff_pos(auto xs, auto ys, auto vx, auto vy, int64_t i, int64_t pos) {
  if (al_is_null(xs) && al_is_null(ys)) {
    return pos;
  } else if (al_is_null(xs) || al_is_null(ys)) {
    return int64_t{-1};
  } else if (al_equal(al_head(xs), al_head(ys))) {
    return xa_air_opt_l_fabs_diff_pos(
      al_tail(xs),
      al_tail(ys),
      vx,
      vy,
      al_fx_add(i, int64_t{1}),
      pos
    );
  } else if ((pos < int64_t{0}) &&
    al_equal(al_head(xs), al_list(al_sym("var"), vx)) &&
    al_equal(al_head(ys), al_list(al_sym("var"), vy))) {
    return xa_air_opt_l_fabs_diff_pos(
      al_tail(xs),
      al_tail(ys),
      vx,
      vy,
      al_fx_add(i, int64_t{1}),
      i
    );
  } else {
    return int64_t{-1};
  }
}

/// Replaces element `pos` of list `xs` with `nv`.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_set_nth(auto xs, int64_t pos, auto nv, int64_t i, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_l_fabs_set_nth(
      al_tail(xs),
      pos,
      nv,
      al_fx_add(i, int64_t{1}),
      al_cons(al_if((i == pos), [&]() { return nv; }, [&]() { return al_head(xs); }), acc)
    );
  }
}

/// True when operand list `ops` references variable `vn` (directly, not inside blk-refs).
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_ops_has_p(auto ops, auto vn) {
  if (al_is_null(ops)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(ops)), vn)) {
    return true;
  } else {
    return xa_air_opt_l_fabs_ops_has_p(al_tail(ops), vn);
  }
}

/// Collects target block parameter names that receive `vn` across `blk-ref` args in `ops`, or `'bad` on non-f64/other use.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_bref_targets(auto bargs, auto params, auto vn, auto acc) {
  if (al_is_null(bargs) || al_is_null(params)) {
    return acc;
  } else if (al_eq(xa_air_v_op_tag(al_head(bargs)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(bargs)), vn)) {
    if (al_equal(xa_air_v_param_type(al_head(params)), "f64")) {
      return xa_air_opt_l_fabs_bref_targets(
        al_tail(bargs),
        al_tail(params),
        vn,
        al_cons(xa_air_v_param_name(al_head(params)), acc)
      );
    } else {
      return al_sym("bad");
    }
  } else {
    return xa_air_opt_l_fabs_bref_targets(al_tail(bargs), al_tail(params), vn, acc);
  }
}

/// Walks `insts[i..n)` checking that every use of `vn` is an `l.fcmp` instruction.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_insts_fcmp_only_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto vn) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    if (al_truthy(xa_air_opt_l_fabs_ops_has_p(xa_air_inst_args(ins), vn)) &&
      (!(al_equal(op, "l.fcmp")))) {
      return nullptr;
    } else {
      return xa_air_opt_l_fabs_insts_fcmp_only_p(insts, al_fx_add(i, int64_t{1}), n, vn);
    }
  }
}

/// Checks terminator uses of `vn` in block `blk`, pushing receiving `f64` block params onto `wl`, or returning `'bad`.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_term_flow(auto term, auto vn, auto blocks, auto blkidx, auto wl) {
  if (al_is_null(term)) {
    return wl;
  } else {
    const auto op = xa_air_opt_licm_opstr(xa_air_term_op(term));
    const auto args = xa_air_term_args(term);
    if (al_equal(op, "jump") || al_equal(op, "br")) {
      return xa_air_opt_l_fabs_term_brefs(args, vn, blocks, blkidx, wl);
    } else if (al_truthy(xa_air_opt_licm_str_in_p(vn, xa_air_opt_licm_term_vars(args, nullptr)))) {
      return al_sym("bad");
    } else {
      return wl;
    }
  }
}

/// Walks `blk-ref` operands of a `jump`/`br` terminator collecting `f64` params receiving `vn`.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_term_brefs(auto args, auto vn, auto blocks, auto blkidx, auto wl) {
  if (al_is_null(args)) {
    return wl;
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("blk-ref"))) {
    const auto tid = al_get(blkidx, xa_air_v_op_arg1(al_head(args)));
    const auto tblk = al_if(al_is_null(tid), [&]() { return nullptr; }, [&]() { return al_vec_ref(blocks, tid); });
    const auto r = [&]() -> AlVal {
      if (al_is_null(tblk)) {
        return al_sym("bad");
      } else {
        return xa_air_opt_l_fabs_bref_targets(
          xa_air_v_op_arg2(al_head(args)),
          xa_air_blk_params(tblk),
          vn,
          wl
        );
      }
    }();
    if (al_eq(r, al_sym("bad"))) {
      return al_sym("bad");
    } else {
      return xa_air_opt_l_fabs_term_brefs(al_tail(args), vn, blocks, blkidx, r);
    }
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(args)), vn)) {
    return al_sym("bad");
  } else {
    return xa_air_opt_l_fabs_term_brefs(al_tail(args), vn, blocks, blkidx, wl);
  }
}

/// Scans all blocks `b..nb-1` checking that `vn` only feeds `l.fcmp` and `f64` block params (returning new `wl` or `'bad`).
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_scan_one(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto vn, auto wl) {
  if (b >= nb) {
    return wl;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    if (!(al_truthy(xa_air_opt_l_fabs_insts_fcmp_only_p(insts, int64_t{0}, al_len(insts), vn)))) {
      return al_sym("bad");
    } else {
      const auto wl1 = xa_air_opt_l_fabs_term_flow(xa_air_blk_term(blk), vn, blocks, blkidx, wl);
      if (al_eq(wl1, al_sym("bad"))) {
        return al_sym("bad");
      } else {
        return xa_air_opt_l_fabs_scan_one(blocks, al_fx_add(b, int64_t{1}), nb, blkidx, vn, wl1);
      }
    }
  }
}

/// True when `vn` (and every `f64` block parameter it flows into) is ONLY ever used by `l.fcmp` (bit-exact for -0.0 & -NaN).
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_fcmp_only_p(auto wl, auto seen, auto blocks, auto blkidx, int64_t fuel) {
  if (al_is_null(wl)) {
    return true;
  } else if (fuel <= int64_t{0}) {
    return nullptr;
  } else if (al_has(seen, al_head(wl))) {
    return xa_air_opt_l_fabs_fcmp_only_p(al_tail(wl), seen, blocks, blkidx, fuel);
  } else {
    const auto r = xa_air_opt_l_fabs_scan_one(
      al_narrow<std::vector<AlVal>>(blocks),
      int64_t{0},
      al_len(blocks),
      blkidx,
      al_head(wl),
      al_tail(wl)
    );
    if (al_eq(r, al_sym("bad"))) {
      return nullptr;
    } else {
      return xa_air_opt_l_fabs_fcmp_only_p(
        r,
        al_put(seen, al_head(wl), true),
        blocks,
        blkidx,
        al_fx_sub(fuel, int64_t{1})
      );
    }
  }
}

/// True when `cvar` in `blk` is an ordered `l.fcmp` (`olt`/`ole`/`ogt`/`oge`/`oeq`) involving `vn` (so NaN is always false).
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_ord_cmp_p(auto blk, auto cvar, auto vn) {
  const auto insts = xa_air_blk_insts(blk);
  const auto ci = xa_air_opt_l_fmm_def(insts, al_fx_sub(al_len(insts), int64_t{1}), cvar);
  if (al_is_null(ci) || (!(al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ci)), "l.fcmp")))) {
    return nullptr;
  } else {
    const auto as = xa_air_inst_args(ci);
    const auto pr = al_if((al_is_pair(as) && al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-sym"))), [&]() { return al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))); }, [&]() { return ""; });
    return ((al_equal(pr, "ogt") ||
        al_equal(pr, "oge") ||
        al_equal(pr, "olt") ||
        al_equal(pr, "ole") ||
        al_equal(pr, "oeq")) &&
      (al_equal(al_nth(int64_t{1}, as), al_list(al_sym("var"), vn)) ||
        al_equal(al_nth(int64_t{2}, as), al_list(al_sym("var"), vn))));
  }
}

/// True when every use of `vn` in blocks `b..nb-1` is `l.fcmp` or on the TRUE arm of an ordered `l.fcmp` of `vn`.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_no_nan_blks_p(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto vn) {
  if (b >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    if (!(al_truthy(xa_air_opt_l_fabs_insts_fcmp_only_p(insts, int64_t{0}, al_len(insts), vn)))) {
      return nullptr;
    } else {
      const auto op = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_term_op(term)); });
      const auto as = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
      const auto ok = [&]() -> AlVal {
        if (al_is_null(term)) {
          return true;
        } else if (al_equal(op, "br") &&
          (xa_list_len(as) == int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("blk-ref")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("blk-ref"))) {
          const auto in_t = xa_air_opt_l_fabs_ops_has_p(xa_air_v_op_arg2(al_nth(int64_t{1}, as)), vn);
          const auto in_f = xa_air_opt_l_fabs_ops_has_p(xa_air_v_op_arg2(al_nth(int64_t{2}, as)), vn);
          return al_and(
            (!al_truthy(in_f)),
            [&]() -> AlVal {
              return al_or(
                (!al_truthy(in_t)),
                [&]() -> AlVal {
                  return xa_air_opt_l_fabs_ord_cmp_p(blk, xa_air_v_op_arg1(al_nth(int64_t{0}, as)), vn);
                }
              );
            }
          );
        } else {
          return (!(al_truthy(xa_air_opt_licm_str_in_p(vn, xa_air_opt_licm_term_vars(as, nullptr)))));
        }
      }();
      if (al_truthy(ok)) {
        return xa_air_opt_l_fabs_no_nan_blks_p(blocks, al_fx_add(b, int64_t{1}), nb, vn);
      } else {
        return nullptr;
      }
    }
  }
}

/// True when `b1` is the exact 3-inst f64-boxing return block storing companion `fvar`.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_box_ret_p(auto b1, auto fvar) {
  const auto ins = xa_air_blk_insts(b1);
  const auto tm = xa_air_blk_term(b1);
  if (!((al_len(ins) == int64_t{3}) &&
    (!al_is_null(tm)) &&
    al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "ret"))) {
    return nullptr;
  } else {
    const auto i0 = al_at_c<0>(ins);
    const auto i1 = al_at_c<1>(ins);
    const auto i2 = al_at_c<2>(ins);
    const auto p0 = xa_air_sroa_dst1(i0);
    const auto r2 = xa_air_sroa_dst1(i2);
    return al_and(
      (!al_is_null(p0)),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(r2)),
          [&]() -> AlVal {
            return al_and(
              al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i0)), "l.alloc"),
              [&]() -> AlVal {
                return al_and(
                  al_equal(xa_air_inst_args(i0), al_list(sexp(al_sym("imm-i"), int64_t{16}), sexp(al_sym("imm-i"), int64_t{4312}))),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i1)), "l.store"),
                      [&]() -> AlVal {
                        return al_and(
                          [&]() -> AlVal {
                            const auto a1 = xa_air_inst_args(i1);
                            return ((xa_list_len(a1) == int64_t{4}) &&
                              al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a1)), al_sym("imm-type")) &&
                              al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, a1))), "f64") &&
                              al_equal(al_nth(int64_t{1}, a1), al_list(al_sym("var"), p0)) &&
                              al_equal(al_nth(int64_t{2}, a1), sexp(al_sym("imm-i"), int64_t{8})) &&
                              al_equal(al_nth(int64_t{3}, a1), al_list(al_sym("var"), fvar)));
                          }(),
                          [&]() -> AlVal {
                            return (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i2)), "l.tag") &&
                              al_equal(xa_air_inst_args(i2), al_list(al_list(al_sym("var"), p0), sexp(al_sym("imm-i"), int64_t{5}))) &&
                              al_equal(xa_air_term_args(tm), al_list(al_list(al_sym("var"), r2))));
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
}

/// True when `blk` is a shadow-box nil-check block.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_nil_check_blk_p(auto blk, auto fvar, auto sb, auto blocks, auto blkidx, auto pred_cnt) {
  const auto insts = xa_air_blk_insts(blk);
  const auto ni = al_len(insts);
  const auto term = xa_air_blk_term(blk);
  if (!((ni == int64_t{2}) &&
    (!al_is_null(term)) &&
    al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br"))) {
    return nullptr;
  } else {
    const auto i0 = al_at_c<0>(insts);
    const auto i1 = al_at_c<1>(insts);
    const auto d0 = xa_air_sroa_dst1(i0);
    const auto d1 = xa_air_sroa_dst1(i1);
    const auto ta = xa_air_term_args(term);
    const auto t1 = [&]() -> AlVal {
      if ((xa_list_len(ta) == int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ta)), al_sym("blk-ref")) &&
        al_is_null(xa_air_v_op_arg2(al_nth(int64_t{1}, ta)))) {
        return al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{1}, ta)));
      } else {
        return nullptr;
      }
    }();
    const auto t2 = [&]() -> AlVal {
      if ((xa_list_len(ta) == int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, ta)), al_sym("blk-ref")) &&
        al_is_null(xa_air_v_op_arg2(al_nth(int64_t{2}, ta)))) {
        return al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{2}, ta)));
      } else {
        return nullptr;
      }
    }();
    return al_and(
      al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i0)), "l.val.bits"),
      [&]() -> AlVal {
        return al_and(
          al_equal(xa_air_inst_args(i0), al_list(al_list(al_sym("var"), sb))),
          [&]() -> AlVal {
            return al_and(
              al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i1)), "l.eq"),
              [&]() -> AlVal {
                return al_and(
                  al_equal(xa_air_inst_args(i1), al_list(al_list(al_sym("var"), d0), sexp(al_sym("imm-i"), int64_t{7}))),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(al_nth(int64_t{0}, ta), al_list(al_sym("var"), d1)),
                      [&]() -> AlVal {
                        return al_and(
                          (!al_is_null(t1)),
                          [&]() -> AlVal {
                            return al_and(
                              (!al_is_null(t2)),
                              [&]() -> AlVal {
                                return al_and(
                                  al_equal(al_get(pred_cnt, t2), int64_t{1}),
                                  [&]() -> AlVal {
                                    return [&]() -> AlVal {
                                      const auto b1 = al_vec_ref(blocks, t1);
                                      const auto b2 = al_vec_ref(blocks, t2);
                                      const auto tm2 = xa_air_blk_term(b2);
                                      return al_and(
                                        (al_len(xa_air_blk_insts(b2)) == int64_t{0}),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (!al_is_null(tm2)),
                                            [&]() -> AlVal {
                                              return al_and(
                                                al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm2)), "ret"),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    al_equal(xa_air_term_args(tm2), al_list(al_list(al_sym("var"), sb))),
                                                    [&]() -> AlVal {
                                                      return xa_air_opt_l_fabs_box_ret_p(b1, fvar);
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
              }
            );
          }
        );
      }
    );
  }
}

/// True when `blk` is a bare `(ret sb)` block entered solely as the non-nil return arm of a verified nil-check block.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_sb_ret_blk_p(auto blk, auto fvar, auto sb, auto blocks, auto blkidx, auto pred_cnt) {
  const auto tm = xa_air_blk_term(blk);
  return al_and(
    (al_len(xa_air_blk_insts(blk)) == int64_t{0}),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(tm)),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "ret"),
            [&]() -> AlVal {
              return al_and(
                al_equal(xa_air_term_args(tm), al_list(al_list(al_sym("var"), sb))),
                [&]() -> AlVal {
                  return xa_air_opt_l_fabs_any_nil_check_for_p(
                    al_narrow<std::vector<AlVal>>(blocks),
                    int64_t{0},
                    al_len(blocks),
                    xa_air_blk_name(blk),
                    fvar,
                    sb,
                    blkidx,
                    pred_cnt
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

/// True when some block.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_any_nil_check_for_p(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto rname, auto fvar, auto sb, auto blkidx, auto pred_cnt) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto ta = al_if(((!al_is_null(tm)) && al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br")), [&]() { return xa_air_term_args(tm); }, [&]() { return nullptr; });
    if ((xa_list_len(ta) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, ta)), al_sym("blk-ref")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, ta)), rname) &&
      al_truthy(xa_air_opt_l_fabs_nil_check_blk_p(blk, fvar, sb, blocks, blkidx, pred_cnt))) {
      return true;
    } else {
      return xa_air_opt_l_fabs_any_nil_check_for_p(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        rname,
        fvar,
        sb,
        blkidx,
        pred_cnt
      );
    }
  }
}

/// Collects paired `(f64-param . val-param)` targets receiving `(fvar . sb)` across `blk-ref`s, or `'bad` on any other use.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_sb_scan(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto pred_cnt, auto fvar, auto sb, auto wl) {
  if (b >= nb) {
    return wl;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = al_len(insts);
    const auto used_i = xa_air_opt_l_fabs_insts_has_p(insts, int64_t{0}, ni, sb);
    if (al_truthy(used_i) &&
      (!(al_truthy(xa_air_opt_l_fabs_nil_check_blk_p(blk, fvar, sb, blocks, blkidx, pred_cnt))))) {
      return al_sym("bad");
    } else if (al_truthy(used_i)) {
      return xa_air_opt_l_fabs_sb_scan(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        pred_cnt,
        fvar,
        sb,
        wl
      );
    } else if (al_truthy(xa_air_opt_l_fabs_sb_ret_blk_p(blk, fvar, sb, blocks, blkidx, pred_cnt))) {
      return xa_air_opt_l_fabs_sb_scan(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        pred_cnt,
        fvar,
        sb,
        wl
      );
    } else {
      const auto term = xa_air_blk_term(blk);
      const auto op = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_term_op(term)); });
      const auto as = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
      if (al_is_null(term) || al_equal(op, "jump") || al_equal(op, "br")) {
        const auto wl1 = xa_air_opt_l_fabs_sb_brefs(as, fvar, sb, blocks, blkidx, wl);
        if (al_eq(wl1, al_sym("bad"))) {
          return al_sym("bad");
        } else {
          return xa_air_opt_l_fabs_sb_scan(
            blocks,
            al_fx_add(b, int64_t{1}),
            nb,
            blkidx,
            pred_cnt,
            fvar,
            sb,
            wl1
          );
        }
      } else if (al_truthy(xa_air_opt_licm_str_in_p(sb, xa_air_opt_licm_term_vars(as, nullptr)))) {
        return al_sym("bad");
      } else {
        return xa_air_opt_l_fabs_sb_scan(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          blkidx,
          pred_cnt,
          fvar,
          sb,
          wl
        );
      }
    }
  }
}

/// True when any instruction.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_insts_has_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto vn) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_l_fabs_ops_has_p(xa_air_inst_args(al_vec_ref(insts, i)), vn))) {
    return true;
  } else {
    return xa_air_opt_l_fabs_insts_has_p(insts, al_fx_add(i, int64_t{1}), n, vn);
  }
}

/// Finds an `f64` block parameter receiving `(var fvar)` on an edge, else nil.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_find_fparam(auto bargs, auto params, auto fvar) {
  if (al_is_null(bargs) || al_is_null(params)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(bargs)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(bargs)), fvar) &&
    al_equal(xa_air_v_param_type(al_head(params)), "f64")) {
    return xa_air_v_param_name(al_head(params));
  } else {
    return xa_air_opt_l_fabs_find_fparam(al_tail(bargs), al_tail(params), fvar);
  }
}

/// Collects paired `(f64 . val)` block params receiving `(fvar . sb)` across `blk-ref` operands.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_sb_brefs(auto args, auto fvar, auto sb, auto blocks, auto blkidx, auto wl) {
  if (al_is_null(args)) {
    return wl;
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("blk-ref"))) {
    const auto tid = al_get(blkidx, xa_air_v_op_arg1(al_head(args)));
    const auto tblk = al_if(al_is_null(tid), [&]() { return nullptr; }, [&]() { return al_vec_ref(blocks, tid); });
    const auto bargs = xa_air_v_op_arg2(al_head(args));
    const auto ps = al_if(al_is_null(tblk), [&]() { return nullptr; }, [&]() { return xa_air_blk_params(tblk); });
    const auto pf = al_if(al_is_null(tblk), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_fabs_find_fparam(bargs, ps, fvar); });
    const auto r = al_if(al_is_null(tblk), [&]() { return al_sym("bad"); }, [&]() { return xa_air_opt_l_fabs_sb_params(bargs, ps, sb, pf, wl); });
    if (al_eq(r, al_sym("bad"))) {
      return al_sym("bad");
    } else {
      return xa_air_opt_l_fabs_sb_brefs(al_tail(args), fvar, sb, blocks, blkidx, r);
    }
  } else if (al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(args)), sb)) {
    return al_sym("bad");
  } else {
    return xa_air_opt_l_fabs_sb_brefs(al_tail(args), fvar, sb, blocks, blkidx, wl);
  }
}

/// Collects paired `(pf . val-param)` entries for every `val` param receiving `sb` in one edge argument list.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_sb_params(auto bargs, auto params, auto sb, auto pf, auto wl) {
  if (al_is_null(bargs) || al_is_null(params)) {
    return wl;
  } else if (al_eq(xa_air_v_op_tag(al_head(bargs)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(bargs)), sb)) {
    if ((!al_is_null(pf)) && al_equal(xa_air_v_param_type(al_head(params)), "val")) {
      return xa_air_opt_l_fabs_sb_params(
        al_tail(bargs),
        al_tail(params),
        sb,
        pf,
        al_cons(al_cons(pf, xa_air_v_param_name(al_head(params))), wl)
      );
    } else {
      return al_sym("bad");
    }
  } else {
    return xa_air_opt_l_fabs_sb_params(al_tail(bargs), al_tail(params), sb, pf, wl);
  }
}

/// True when every `(fvar . sb)` pair is strictly a shadow-box phi only checked against `nil` before boxing `fvar`.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_shadow_nil_p(auto wl, auto seen, auto blocks, auto blkidx, auto pred_cnt, int64_t fuel) {
  if (al_is_null(wl)) {
    return true;
  } else if (fuel <= int64_t{0}) {
    return nullptr;
  } else {
    const auto it = al_head(wl);
    const auto fv = al_head(it);
    const auto sb = al_tail(it);
    const auto sk = al_cat(fv, "|", sb);
    if (al_has(seen, sk)) {
      return xa_air_opt_l_fabs_shadow_nil_p(al_tail(wl), seen, blocks, blkidx, pred_cnt, fuel);
    } else {
      const auto r = xa_air_opt_l_fabs_sb_scan(
        al_narrow<std::vector<AlVal>>(blocks),
        int64_t{0},
        al_len(blocks),
        blkidx,
        pred_cnt,
        fv,
        sb,
        al_tail(wl)
      );
      if (al_eq(r, al_sym("bad"))) {
        return nullptr;
      } else {
        return xa_air_opt_l_fabs_shadow_nil_p(
          r,
          al_put(seen, sk, true),
          blocks,
          blkidx,
          pred_cnt,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    }
  }
}

/// Matches Pattern A (2-arm `x < 0 ? 0 - x : x` with `fcmp`-only uses) or Pattern B.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_match(auto blk, auto blocks, auto blkidx, auto valtbl, auto pred_cnt) {
  const auto term = xa_air_blk_term(blk);
  const auto ta = al_if(((!al_is_null(term)) && al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br")), [&]() { return xa_air_term_args(term); }, [&]() { return nullptr; });
  const auto cvar = [&]() -> AlVal {
    if ((xa_list_len(ta) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ta)), al_sym("blk-ref")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, ta)), al_sym("blk-ref"))) {
      return xa_air_v_op_arg1(al_nth(int64_t{0}, ta));
    } else {
      return nullptr;
    }
  }();
  const auto insts = xa_air_blk_insts(blk);
  const auto ci = al_if(al_is_null(cvar), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_fmm_def(insts, al_fx_sub(al_len(insts), int64_t{1}), cvar); });
  const auto xz = xa_air_opt_l_fabs_match_cmp(ci, "olt", valtbl, blocks);
  const auto tref = al_if(al_is_null(xz), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, ta); });
  const auto fref = al_if(al_is_null(xz), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, ta); });
  const auto tid = al_if(((!al_is_null(tref)) && al_is_null(xa_air_v_op_arg2(tref))), [&]() { return al_get(blkidx, xa_air_v_op_arg1(tref)); }, [&]() { return nullptr; });
  const auto tblk = [&]() -> AlVal {
    if ((!al_is_null(tid)) &&
      (!(tid == xa_air_blk_id(blk))) &&
      al_equal(al_get(pred_cnt, tid), int64_t{1}) &&
      al_is_null(xa_air_blk_params(al_vec_ref(blocks, tid)))) {
      return al_vec_ref(blocks, tid);
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(tblk)) {
    return nullptr;
  } else {
    const auto x = al_head(xz);
    const auto z = al_tail(xz);
    const auto tins = xa_air_blk_insts(tblk);
    const auto tni = al_len(tins);
    const auto ttm = xa_air_blk_term(tblk);
    const auto tjump = ((!al_is_null(ttm)) &&
      al_equal(xa_air_opt_licm_opstr(xa_air_term_op(ttm)), "jump") &&
      al_is_pair(xa_air_term_args(ttm)) &&
      al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(ttm))), al_sym("blk-ref")));
    const auto tjref = al_if(al_truthy(tjump), [&]() { return al_head(xa_air_term_args(ttm)); }, [&]() { return nullptr; });
    const auto nx = al_if((al_truthy(tjump) && (tni >= int64_t{1}) && (tni <= int64_t{2})), [&]() { return xa_air_opt_l_fabs_fsub_dst(al_at_c<0>(tins), x, z); }, [&]() { return nullptr; });
    if (al_is_null(nx)) {
      return nullptr;
    } else if ((tni == int64_t{1}) && al_equal(xa_air_v_op_arg1(tjref), xa_air_v_op_arg1(fref))) {
      const auto pos = xa_air_opt_l_fabs_diff_pos(
        xa_air_v_op_arg2(tjref),
        xa_air_v_op_arg2(fref),
        nx,
        x,
        int64_t{0},
        int64_t{-1}
      );
      const auto jid = al_if((pos >= int64_t{0}), [&]() { return al_get(blkidx, xa_air_v_op_arg1(tjref)); }, [&]() { return nullptr; });
      const auto jp = al_if(al_is_null(jid), [&]() { return nullptr; }, [&]() { return al_nth(pos, xa_air_blk_params(al_vec_ref(blocks, jid))); });
      if ((!al_is_null(jp)) &&
        al_equal(xa_air_v_param_type(jp), "f64") &&
        al_truthy(xa_air_opt_l_fabs_fcmp_only_p(
          al_list(xa_air_v_param_name(jp)),
          AlMap{},
          blocks,
          blkidx,
          int64_t{64}
        ))) {
        return al_list(al_sym("a"), x, xa_air_v_op_arg1(tjref), xa_air_v_op_arg2(fref), pos);
      } else {
        return nullptr;
      }
    } else if (al_is_null(xa_air_v_op_arg2(fref))) {
      return xa_air_opt_l_fabs_match_b(
        xa_air_blk_id(blk),
        tid,
        x,
        z,
        nx,
        tins,
        tni,
        tjref,
        fref,
        blocks,
        blkidx,
        valtbl,
        pred_cnt
      );
    } else {
      return nullptr;
    }
  }
}

/// True when `zblk`'s 1-inst shadow-box value `zb` is either `(h.const nil)` or a proven `+0.0` `(h.const (data ...))`.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_zbox_ok_p(auto zblk, auto zargs) {
  if (!(al_is_pair(zargs) &&
    al_is_pair(al_tail(zargs)) &&
    al_is_null(al_tail(al_tail(zargs))) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, zargs)), al_sym("var")))) {
    return nullptr;
  } else {
    const auto zins = xa_air_blk_insts(zblk);
    const auto zni = al_len(zins);
    const auto zbv = xa_air_v_op_arg1(al_nth(int64_t{1}, zargs));
    if (!(zni == int64_t{1})) {
      return nullptr;
    } else {
      const auto i0 = al_at_c<0>(zins);
      const auto as = xa_air_inst_args(i0);
      return al_and(
        al_equal(xa_air_sroa_dst1(i0), zbv),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i0)), "h.const"),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(as),
                [&]() -> AlVal {
                  return al_or(
                    al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-nil")),
                    [&]() -> AlVal {
                      return al_and(
                        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-data")),
                        [&]() -> AlVal {
                          return xa_air_v_has_attr_p(xa_air_inst_attrs(i0), "f64-zero");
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
}

/// Matches Pattern B (`els_blk` testing `x == 0.0` -> `zero_blk` -> `J`) and checks NaN non-escape + shadow box.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_match_b(int64_t bid, int64_t tid, auto x, auto z, auto nx, std::vector<AlVal> tins, int64_t tni, auto tjref, auto fref, auto blocks, auto blkidx, auto valtbl, auto pred_cnt) {
  const auto fid = al_get(blkidx, xa_air_v_op_arg1(fref));
  const auto fblk = [&]() -> AlVal {
    if ((!al_is_null(fid)) &&
      (!(fid == bid)) &&
      (!(fid == tid)) &&
      al_equal(al_get(pred_cnt, fid), int64_t{1}) &&
      al_is_null(xa_air_blk_params(al_vec_ref(blocks, fid)))) {
      return al_vec_ref(blocks, fid);
    } else {
      return nullptr;
    }
  }();
  const auto fins = al_if(al_is_null(fblk), [&]() { return nullptr; }, [&]() { return xa_air_blk_insts(fblk); });
  const auto fni = (al_is_null(fins) ? int64_t{0} : al_len(fins));
  const auto ftm = al_if(al_is_null(fblk), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(fblk); });
  const auto fta = al_if(((!al_is_null(ftm)) && al_equal(xa_air_opt_licm_opstr(xa_air_term_op(ftm)), "br")), [&]() { return xa_air_term_args(ftm); }, [&]() { return nullptr; });
  const auto eq_xz = [&]() -> AlVal {
    if ((fni >= int64_t{1}) &&
      (fni <= int64_t{2}) &&
      (xa_list_len(fta) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, fta)), al_sym("var"))) {
      return xa_air_opt_l_fabs_match_cmp(al_at_c<0>(fins), "oeq", valtbl, blocks);
    } else {
      return nullptr;
    }
  }();
  const auto c2v = al_if(al_is_null(eq_xz), [&]() { return nullptr; }, [&]() { return xa_air_sroa_dst1(al_at_c<0>(fins)); });
  const auto zref = [&]() -> AlVal {
    if ((!al_is_null(c2v)) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, fta)), c2v) &&
      al_equal(al_head(eq_xz), x) &&
      al_equal(al_tail(eq_xz), z) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, fta)), al_sym("blk-ref")) &&
      al_is_null(xa_air_v_op_arg2(al_nth(int64_t{1}, fta))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, fta)), al_sym("blk-ref"))) {
      return al_nth(int64_t{1}, fta);
    } else {
      return nullptr;
    }
  }();
  const auto jnm = xa_air_v_op_arg1(tjref);
  const auto zid = al_if(((!al_is_null(zref)) && al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, fta)), jnm)), [&]() { return al_get(blkidx, xa_air_v_op_arg1(zref)); }, [&]() { return nullptr; });
  const auto zblk = [&]() -> AlVal {
    if ((!al_is_null(zid)) &&
      (!(zid == bid)) &&
      (!(zid == tid)) &&
      (!(zid == fid)) &&
      al_equal(al_get(pred_cnt, zid), int64_t{1}) &&
      al_is_null(xa_air_blk_params(al_vec_ref(blocks, zid)))) {
      return al_vec_ref(blocks, zid);
    } else {
      return nullptr;
    }
  }();
  const auto ztm = al_if(al_is_null(zblk), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(zblk); });
  const auto zjref = [&]() -> AlVal {
    if ((!al_is_null(ztm)) &&
      al_equal(xa_air_opt_licm_opstr(xa_air_term_op(ztm)), "jump") &&
      al_is_pair(xa_air_term_args(ztm)) &&
      al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(ztm))), al_sym("blk-ref"))) {
      return al_head(xa_air_term_args(ztm));
    } else {
      return nullptr;
    }
  }();
  const auto jid = al_if(((!al_is_null(zjref)) && al_equal(xa_air_v_op_arg1(zjref), jnm)), [&]() { return al_get(blkidx, jnm); }, [&]() { return nullptr; });
  const auto jps = al_if(al_is_null(jid), [&]() { return nullptr; }, [&]() { return xa_air_blk_params(al_vec_ref(blocks, jid)); });
  if (al_is_null(jps)) {
    return nullptr;
  } else if ((tni == int64_t{1}) &&
    (fni == int64_t{1}) &&
    (al_len(xa_air_blk_insts(zblk)) == int64_t{0}) &&
    (xa_list_len(jps) == int64_t{1}) &&
    al_equal(xa_air_v_param_type(al_head(jps)), "f64") &&
    al_equal(xa_air_v_op_arg2(tjref), al_list(al_list(al_sym("var"), nx))) &&
    al_equal(xa_air_v_op_arg2(al_nth(int64_t{2}, fta)), al_list(al_list(al_sym("var"), x))) &&
    al_equal(xa_air_v_op_arg2(zjref), al_list(al_list(al_sym("var"), z))) &&
    al_truthy(xa_air_opt_l_fabs_no_nan_blks_p(
      al_narrow<std::vector<AlVal>>(blocks),
      int64_t{0},
      al_len(blocks),
      xa_air_v_param_name(al_head(jps))
    ))) {
    return al_list(al_sym("b1"), x, jnm, nullptr, int64_t{0});
  } else if ((tni == int64_t{2}) &&
    (fni == int64_t{2}) &&
    (al_len(xa_air_blk_insts(zblk)) == int64_t{1}) &&
    (xa_list_len(jps) == int64_t{2}) &&
    al_equal(xa_air_v_param_type(al_nth(int64_t{0}, jps)), "f64") &&
    al_equal(xa_air_v_param_type(al_nth(int64_t{1}, jps)), "val") &&
    al_truthy([&]() -> AlVal {
      const auto tn = xa_air_opt_l_fabs_nil_dst(al_at_c<1>(tins));
      const auto fn = xa_air_opt_l_fabs_nil_dst(al_at_c<1>(fins));
      return al_and(
        (!al_is_null(tn)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(fn)),
            [&]() -> AlVal {
              return al_and(
                al_equal(xa_air_v_op_arg2(tjref), al_list(al_list(al_sym("var"), nx), al_list(al_sym("var"), tn))),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(xa_air_v_op_arg2(al_nth(int64_t{2}, fta)), al_list(al_list(al_sym("var"), x), al_list(al_sym("var"), fn))),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_pair(xa_air_v_op_arg2(zjref)),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(al_head(xa_air_v_op_arg2(zjref)), al_list(al_sym("var"), z)),
                            [&]() -> AlVal {
                              return xa_air_opt_l_fabs_zbox_ok_p(zblk, xa_air_v_op_arg2(zjref));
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
    }()) &&
    al_truthy(xa_air_opt_l_fabs_no_nan_blks_p(
      al_narrow<std::vector<AlVal>>(blocks),
      int64_t{0},
      al_len(blocks),
      xa_air_v_param_name(al_nth(int64_t{0}, jps))
    )) &&
    al_truthy(xa_air_opt_l_fabs_shadow_nil_p(
      al_list(al_cons(xa_air_v_param_name(al_nth(int64_t{0}, jps)), xa_air_v_param_name(al_nth(int64_t{1}, jps)))),
      AlMap{},
      blocks,
      blkidx,
      pred_cnt,
      int64_t{64}
    ))) {
    return al_list(al_sym("b2"), x, jnm, nullptr, int64_t{0});
  } else {
    return nullptr;
  }
}

/// Emits branchless sign-bit clear (`l.bitcast i64`, `l.and 0x7fffffffffffffff`, `l.bitcast f64`) on block `blk`.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_rewrite(auto blk, auto m, auto valtbl, auto taken) {
  const auto kind = al_nth(int64_t{0}, m);
  const auto x = al_nth(int64_t{1}, m);
  const auto jnm = al_nth(int64_t{2}, m);
  const auto vi = xa_air_opt_licm_fresh("fa_i", "_", int64_t{0}, valtbl, taken);
  const auto t1 = al_put(taken, vi, true);
  const auto va = xa_air_opt_licm_fresh("fa_a", "_", int64_t{0}, valtbl, t1);
  const auto t2 = al_put(t1, va, true);
  const auto vr = xa_air_opt_licm_fresh("fa_r", "_", int64_t{0}, valtbl, t2);
  const auto t3 = al_put(t2, vr, true);
  const auto vn = al_if(al_eq(kind, al_sym("b2")), [&]() { return xa_air_opt_licm_fresh("fa_n", "_", int64_t{0}, valtbl, t3); }, [&]() { return nullptr; });
  const auto t4 = al_if(al_is_null(vn), [&]() { return t3; }, [&]() { return al_put(t3, vn, true); });
  const auto i1 = xa_air_mk_inst(
    al_list(al_list(vi, "i64")),
    "l.bitcast",
    al_list(sexp(al_sym("imm-type"), "i64"), al_list(al_sym("var"), x)),
    nullptr,
    nullptr,
    nullptr
  );
  const auto i2 = xa_air_mk_inst(
    al_list(al_list(va, "i64")),
    "l.and",
    al_list(
      al_list(al_sym("var"), vi),
      sexp(al_sym("imm-i"), int64_t{9223372036854775807LL})
    ),
    nullptr,
    nullptr,
    nullptr
  );
  const auto i3 = xa_air_mk_inst(
    al_list(al_list(vr, "f64")),
    "l.bitcast",
    al_list(sexp(al_sym("imm-type"), "f64"), al_list(al_sym("var"), va)),
    nullptr,
    nullptr,
    nullptr
  );
  const auto added = [&]() -> AlVal {
    if (al_is_null(vn)) {
      return al_list(i1, i2, i3);
    } else {
      return al_list(
        i1,
        i2,
        i3,
        xa_air_mk_inst(
          al_list(al_list(vn, "val")),
          "h.const",
          al_list(sexp(al_sym("imm-nil"))),
          nullptr,
          nullptr,
          nullptr
        )
      );
    }
  }();
  const auto jargs = [&]() -> AlVal {
    if (al_eq(kind, al_sym("a"))) {
      return xa_air_opt_l_fabs_set_nth(
        al_nth(int64_t{3}, m),
        al_nth(int64_t{4}, m),
        al_list(al_sym("var"), vr),
        int64_t{0},
        nullptr
      );
    } else if (al_eq(kind, al_sym("b1"))) {
      return al_list(al_list(al_sym("var"), vr));
    } else {
      return al_list(al_list(al_sym("var"), vr), al_list(al_sym("var"), vn));
    }
  }();
  const auto insts = xa_air_blk_insts(blk);
  const auto nblk = xa_air_mk_blk(
    xa_air_blk_id(blk),
    xa_air_blk_name(blk),
    xa_air_blk_params(blk),
    xa_air_opt_licm_vec_append(insts, int64_t{0}, al_len(insts), added, nullptr),
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), jnm, jargs)),
      nullptr,
      nullptr
    ),
    xa_air_blk_attrs(blk)
  );
  return al_cons(nblk, t4);
}

/// Scans blocks `b..nb-1` rewriting every verified branchless `f64-abs` diamond.
// local
[[nodiscard]] AlVal xa_air_opt_l_fabs_scan(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto valtbl, auto pred_cnt, auto taken, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blocks; }), chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto m = xa_air_opt_l_fabs_match(blk, blocks, blkidx, valtbl, pred_cnt);
    if (al_is_null(m)) {
      return xa_air_opt_l_fabs_scan(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        valtbl,
        pred_cnt,
        taken,
        al_cons(blk, acc),
        chg
      );
    } else {
      const auto rw = xa_air_opt_l_fabs_rewrite(blk, m, valtbl, taken);
      return xa_air_opt_l_fabs_scan(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        valtbl,
        pred_cnt,
        al_tail(rw),
        al_cons(al_head(rw), acc),
        true
      );
    }
  }
}

/// Counts incoming CFG edges per block id across.
// local
// !unique: pm: !map, -> !map
[[nodiscard]] AlMap xa_air_opt_l_fabs_count_preds(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, AlMap pm) {
  if (b >= nb) {
    return pm;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blocks, b));
    return xa_air_opt_l_fabs_count_preds(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      al_if(al_is_null(tm), [&]() { return pm; }, [&]() { return xa_air_opt_l_dp_count_ops(xa_air_term_args(tm), blkidx, pm); })
    );
  }
}

/// `-O2` branchless `f64-abs` lowering.
[[nodiscard]] AlVal xa_air_opt_l_fabs_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  if ((nb < int64_t{3}) ||
    (!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb)) ||
    al_truthy(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(int64_t{0}, nb, nullptr), blocks)) ||
    (!(al_truthy(xa_air_opt_l_fabs_has_fcmp_p(blocks, int64_t{0}, nb))))) {
    return fn;
  } else {
    const auto blkidx = xa_air_fn_blkidx(fn);
    const auto valtbl = xa_air_fn_valtbl(fn);
    const auto pc = xa_air_opt_l_fabs_count_preds(blocks, int64_t{0}, nb, blkidx, {});
    const auto r = xa_air_opt_l_fabs_scan(
      blocks,
      int64_t{0},
      nb,
      blkidx,
      valtbl,
      pc,
      AlMap{},
      nullptr,
      nullptr
    );
    if (!al_truthy(al_tail(r))) {
      return fn;
    } else {
      return xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn(fn, al_head(r))));
    }
  }
}

/// Matches a 2-instruction upper-bound check block.
// local
[[nodiscard]] AlVal xa_air_opt_l_ubnd_match_b2(auto blk) {
  const auto insts = xa_air_blk_insts(blk);
  const auto tm = xa_air_blk_term(blk);
  if (!(al_is_null(xa_air_blk_params(blk)) &&
    (al_len(insts) == int64_t{2}) &&
    (!al_is_null(tm)) &&
    al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br"))) {
    return nullptr;
  } else {
    const auto i0 = al_at_c<0>(insts);
    const auto i1 = al_at_c<1>(insts);
    const auto ik = xa_air_sroa_dst1(i0);
    const auto c2 = xa_air_sroa_dst1(i1);
    const auto a0 = xa_air_inst_args(i0);
    const auto a1 = xa_air_inst_args(i1);
    const auto ta = xa_air_term_args(tm);
    if (!((!al_is_null(ik)) &&
      (!al_is_null(c2)) &&
      al_is_null(xa_air_inst_attrs(i0)) &&
      al_is_null(xa_air_inst_attrs(i1)) &&
      al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i0)), "l.add") &&
      al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i1)), "l.ult") &&
      (xa_list_len(a0) == int64_t{2}) &&
      (xa_list_len(a1) == int64_t{2}) &&
      (xa_list_len(ta) == int64_t{3}) &&
      al_equal(al_nth(int64_t{0}, ta), al_list(al_sym("var"), c2)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ta)), al_sym("blk-ref")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, ta)), al_sym("blk-ref")) &&
      al_equal(al_nth(int64_t{0}, a1), al_list(al_sym("var"), ik)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1)), al_sym("var")))) {
      return nullptr;
    } else {
      const auto p0 = al_nth(int64_t{0}, a0);
      const auto p1 = al_nth(int64_t{1}, a0);
      const auto ivk = [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(p0), al_sym("var")) && al_eq(xa_air_v_op_tag(p1), al_sym("imm-i"))) {
          return al_cons(xa_air_v_op_arg1(p0), xa_air_v_op_arg1(p1));
        } else if (al_eq(xa_air_v_op_tag(p0), al_sym("imm-i")) && al_eq(xa_air_v_op_tag(p1), al_sym("var"))) {
          return al_cons(xa_air_v_op_arg1(p1), xa_air_v_op_arg1(p0));
        } else {
          return nullptr;
        }
      }();
      if ((!al_is_null(ivk)) &&
        al_is_int(al_tail(ivk)) &&
        (!al_is_f64(al_tail(ivk))) &&
        al_truthy(xa_air_l_fixnum_fits(al_tail(ivk))) &&
        (al_tail(ivk) >= int64_t{1}) &&
        (al_tail(ivk) <= int64_t{64})) {
        return al_list(
          al_head(ivk),
          al_tail(ivk),
          xa_air_v_op_arg1(al_nth(int64_t{1}, a1)),
          ik,
          c2,
          al_nth(int64_t{1}, ta),
          al_nth(int64_t{2}, ta)
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Fast scan: true when any block.
// local
[[nodiscard]] AlVal xa_air_opt_l_ubnd_has_cand_p(std::vector<AlVal> blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return nullptr;
  } else if (!(al_is_null(xa_air_opt_l_ubnd_match_b2(al_vec_ref(blocks, b))))) {
    return true;
  } else {
    return xa_air_opt_l_ubnd_has_cand_p(blocks, al_fx_add(b, int64_t{1}), nb);
  }
}

/// Runs the KB abstract walk on `fn` and returns its `av-m` map (`var -> (src s m lo hi)`).
// local
[[nodiscard]] AlVal xa_air_opt_l_run_kb_av(auto blocks, auto blkidx, auto valtbl) {
  const auto rr = xa_air_opt_blks_rpo_opt(blocks, blkidx, nullptr);
  const auto rpo = al_head(rr);
  const auto rn = al_tail(rr);
  const auto back_m = xa_air_opt_kb_back(rpo, blocks, rn, blkidx, AlMap{});
  const auto wr = xa_air_opt_kb_walk(
    rpo,
    blocks,
    blkidx,
    rn,
    valtbl,
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
    back_m,
    AlMap{},
    nullptr
  );
  return al_head(wr);
}

/// Returns a proven non-negative upper bound `<= max-hi` from KB abstract value `(src s m lo hi)`, using.
// local
[[nodiscard]] AlVal xa_air_opt_l_kb_nonneg_hi(auto av, auto max_hi) {
  if (al_is_null(av)) {
    return nullptr;
  } else {
    const auto m = al_nth(int64_t{2}, av);
    const auto lo0 = al_nth(int64_t{3}, av);
    const auto hi0 = al_nth(int64_t{4}, av);
    const auto m_ok = (al_is_int(m) && (!al_is_f64(m)) && (m >= int64_t{0}));
    const auto lo_ok = (al_is_int(lo0) && (!al_is_f64(lo0)));
    const auto hi_ok = (al_is_int(hi0) && (!al_is_f64(hi0)));
    const auto lo = [&]() -> AlVal {
      if (al_truthy(lo_ok) && (lo0 >= int64_t{0})) {
        return lo0;
      } else if (al_truthy(m_ok)) {
        return int64_t{0};
      } else {
        return nullptr;
      }
    }();
    const auto hi = [&]() -> AlVal {
      if (al_truthy(hi_ok) && al_truthy(m_ok)) {
        if (hi0 < m) {
          return hi0;
        } else {
          return m;
        }
      } else if (al_truthy(hi_ok)) {
        return hi0;
      } else if (al_truthy(m_ok)) {
        return m;
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(lo)) &&
      (!al_is_null(hi)) &&
      (lo >= int64_t{0}) &&
      (hi >= lo) &&
      (hi <= max_hi)) {
      return hi;
    } else {
      return nullptr;
    }
  }
}

/// Scans blocks `b..nb-1` fusing redundant `br (l.ult idx slen) B2 Trap` + `B2: br (l.ult (idx+K) slen) B_load Trap`.
// local
[[nodiscard]] AlVal xa_air_opt_l_ubnd_scan(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto valtbl, auto pred_cnt, auto av_m, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blocks; }), chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto ta = al_if(((!al_is_null(tm)) && al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br")), [&]() { return xa_air_term_args(tm); }, [&]() { return nullptr; });
    const auto b2id = [&]() -> AlVal {
      if ((xa_list_len(ta) == int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ta)), al_sym("blk-ref")) &&
        al_is_null(xa_air_v_op_arg2(al_nth(int64_t{1}, ta))) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, ta)), al_sym("blk-ref"))) {
        return al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{1}, ta)));
      } else {
        return nullptr;
      }
    }();
    const auto b2 = al_if(((!al_is_null(b2id)) && (!(b2id == b)) && al_equal(al_get(pred_cnt, b2id), int64_t{1})), [&]() { return al_vec_ref(blocks, b2id); }, [&]() { return nullptr; });
    const auto m2 = al_if(al_is_null(b2), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_ubnd_match_b2(b2); });
    const auto insts = xa_air_blk_insts(blk);
    const auto c1i = al_if(al_is_null(m2), [&]() { return nullptr; }, [&]() { return xa_air_opt_l_fmm_def_inst(xa_air_v_op_arg1(al_nth(int64_t{0}, ta)), blocks, valtbl); });
    const auto ok = ((!al_is_null(m2)) &&
      (!al_is_null(c1i)) &&
      al_is_null(xa_air_inst_attrs(c1i)) &&
      al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(c1i)), "l.ult") &&
      al_equal(xa_air_inst_args(c1i), al_list(
        al_list(al_sym("var"), al_nth(int64_t{0}, m2)),
        al_list(al_sym("var"), al_nth(int64_t{2}, m2))
      )) &&
      al_equal(al_nth(int64_t{6}, m2), al_nth(int64_t{2}, ta)) &&
      (!(al_is_null(xa_air_opt_l_kb_nonneg_hi(
        al_get(av_m, al_nth(int64_t{0}, m2)),
        int64_t{4611686018427387903LL}
      )))) &&
      (!(al_truthy(xa_air_opt_l_ubnd_used_outside_p(
        blocks,
        int64_t{0},
        nb,
        b2id,
        al_nth(int64_t{3}, m2),
        al_nth(int64_t{4}, m2)
      )))));
    if (!al_truthy(ok)) {
      return xa_air_opt_l_ubnd_scan(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        valtbl,
        pred_cnt,
        av_m,
        al_cons(blk, acc),
        chg
      );
    } else {
      const auto b2i = xa_air_blk_insts(b2);
      const auto nblk = xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_opt_licm_vec_append(
          insts,
          int64_t{0},
          al_len(insts),
          al_list(al_at_c<0>(b2i), al_at_c<1>(b2i)),
          nullptr
        ),
        xa_air_blk_term(b2),
        xa_air_blk_attrs(blk)
      );
      return xa_air_opt_l_ubnd_scan(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        valtbl,
        pred_cnt,
        av_m,
        al_cons(nblk, acc),
        true
      );
    }
  }
}

/// True when either `v1` or `v2` (defined in block `skip-b`) is referenced in any other block.
// local
[[nodiscard]] AlVal xa_air_opt_l_ubnd_used_outside_p(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t skip_b, auto v1, auto v2) {
  if (b >= nb) {
    return nullptr;
  } else if (b == skip_b) {
    return xa_air_opt_l_ubnd_used_outside_p(blocks, al_fx_add(b, int64_t{1}), nb, skip_b, v1, v2);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = al_len(insts);
    const auto tm = xa_air_blk_term(blk);
    const auto tvs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_opt_licm_term_vars(xa_air_term_args(tm), nullptr); });
    if (al_truthy(xa_air_opt_l_fabs_insts_has_p(insts, int64_t{0}, ni, v1)) ||
      al_truthy(xa_air_opt_l_fabs_insts_has_p(insts, int64_t{0}, ni, v2)) ||
      al_truthy(xa_air_opt_licm_str_in_p(v1, tvs)) ||
      al_truthy(xa_air_opt_licm_str_in_p(v2, tvs))) {
      return true;
    } else {
      return xa_air_opt_l_ubnd_used_outside_p(blocks, al_fx_add(b, int64_t{1}), nb, skip_b, v1, v2);
    }
  }
}

/// `-O2` KnownBits double-bounds-check fusion.
[[nodiscard]] AlVal xa_air_opt_l_ubnd_fuse_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  if ((nb < int64_t{3}) ||
    (nb > int64_t{1500}) ||
    (!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb)) ||
    al_truthy(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(int64_t{0}, nb, nullptr), blocks)) ||
    (!(al_truthy(xa_air_opt_l_ubnd_has_cand_p(blocks, int64_t{0}, nb))))) {
    return fn;
  } else {
    const auto blkidx = xa_air_fn_blkidx(fn);
    const auto valtbl = xa_air_fn_valtbl(fn);
    const auto av_m = xa_air_opt_l_run_kb_av(blocks, blkidx, valtbl);
    const auto pc = xa_air_opt_l_fabs_count_preds(blocks, int64_t{0}, nb, blkidx, {});
    const auto r = xa_air_opt_l_ubnd_scan(
      blocks,
      int64_t{0},
      nb,
      blkidx,
      valtbl,
      pc,
      av_m,
      nullptr,
      nullptr
    );
    if (!al_truthy(al_tail(r))) {
      return fn;
    } else {
      return xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn(fn, al_head(r))));
    }
  }
}

/// True when variable `v` is loop-invariant for header `h`.
// local
[[nodiscard]] AlVal xa_air_opt_l_lut_inv_var_p(auto v, int64_t h, auto body, auto largs, auto fx) {
  const auto db = xa_air_opt_loop_dblk(v, fx);
  if (al_is_null(db)) {
    return nullptr;
  } else if (!(al_has(body, db))) {
    return true;
  } else if (db == h) {
    const auto pi = xa_air_opt_bw_pidx(xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), h)), v, int64_t{0});
    return al_and(
      (!al_is_null(pi)),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(largs),
          [&]() -> AlVal {
            return xa_air_opt_licm_all_pass_p(largs, pi, v);
          }
        );
      }
    );
  } else {
    return nullptr;
  }
}

/// Matches `len-op` as a direct `l.load` of an immutable string (`'str6`) or packed-vector (`'pvec3`) length word.
// local
[[nodiscard]] AlVal xa_air_opt_l_lut_load_spec(auto len_op, int64_t h, auto body, auto largs, auto fx) {
  if (!(al_eq(xa_air_v_op_tag(len_op), al_sym("var")))) {
    return nullptr;
  } else {
    const auto valtbl = al_at_c<2>(fx);
    const auto ins = xa_air_opt_loop_def(xa_air_v_op_arg1(len_op), fx);
    const auto op = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_inst_op(ins)); });
    const auto as = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
    if (al_equal(op, "l.load") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i"))) {
      const auto v = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto off = xa_air_v_op_arg1(al_nth(int64_t{2}, as));
      const auto fs = xa_air_v_val_facts(v, valtbl);
      if (!(al_truthy(xa_air_opt_l_lut_inv_var_p(v, h, body, largs, fx)))) {
        return nullptr;
      } else if (al_equal(off, int64_t{6}) && al_truthy(xa_air_opt_licm_str_kind_p(fs))) {
        return al_cons(v, al_sym("str6"));
      } else if (al_equal(off, int64_t{3}) && al_truthy(xa_air_opt_licm_pvec_kind_p(fs))) {
        return al_cons(v, al_sym("pvec3"));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Matches `len-op` as an immutable length word of a loop-invariant string (`'str6`), packed vec (`'pvec3`).
// local
[[nodiscard]] AlVal xa_air_opt_l_lut_len_spec(auto len_op, int64_t h, auto body, auto largs, auto fx) {
  const auto direct = xa_air_opt_l_lut_load_spec(len_op, h, body, largs, fx);
  if (!al_is_null(direct)) {
    return direct;
  } else if (!(al_eq(xa_air_v_op_tag(len_op), al_sym("var")))) {
    return nullptr;
  } else {
    const auto ins = xa_air_opt_loop_def(xa_air_v_op_arg1(len_op), fx);
    const auto op = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_inst_op(ins)); });
    const auto as = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
    if (al_equal(op, "l.shl") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{3}))) {
      const auto sub = xa_air_opt_l_lut_load_spec(al_nth(int64_t{0}, as), h, body, largs, fx);
      if ((!al_is_null(sub)) && al_eq(al_tail(sub), al_sym("pvec3"))) {
        return al_cons(al_head(sub), al_sym("pvec3s"));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Computes KnownBits upper bound `hi >= 0` for index operand `idx-op` (including `(l.add X K)` over KB-bounded `X`).
// local
[[nodiscard]] AlVal xa_air_opt_l_lut_idx_hi(auto idx_op, auto av_m, auto fx, int64_t max_hi) {
  if (!(al_eq(xa_air_v_op_tag(idx_op), al_sym("var")))) {
    return nullptr;
  } else {
    const auto vn = xa_air_v_op_arg1(idx_op);
    const auto h0 = xa_air_opt_l_kb_nonneg_hi(al_get(av_m, vn), max_hi);
    if (!al_is_null(h0)) {
      return h0;
    } else {
      const auto ins = xa_air_opt_loop_def(vn, fx);
      const auto op = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_inst_op(ins)); });
      const auto as = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
      if (al_equal(op, "l.add") && (xa_list_len(as) == int64_t{2})) {
        const auto p0 = al_nth(int64_t{0}, as);
        const auto p1 = al_nth(int64_t{1}, as);
        const auto vk = [&]() -> AlVal {
          if (al_eq(xa_air_v_op_tag(p0), al_sym("var")) && al_eq(xa_air_v_op_tag(p1), al_sym("imm-i"))) {
            return al_cons(xa_air_v_op_arg1(p0), xa_air_v_op_arg1(p1));
          } else if (al_eq(xa_air_v_op_tag(p0), al_sym("imm-i")) && al_eq(xa_air_v_op_tag(p1), al_sym("var"))) {
            return al_cons(xa_air_v_op_arg1(p1), xa_air_v_op_arg1(p0));
          } else {
            return nullptr;
          }
        }();
        const auto hx = [&]() -> AlVal {
          if ((!al_is_null(vk)) &&
            al_is_int(al_tail(vk)) &&
            (!al_is_f64(al_tail(vk))) &&
            al_truthy(xa_air_l_fixnum_fits(al_tail(vk))) &&
            (al_tail(vk) >= int64_t{0}) &&
            (al_tail(vk) <= int64_t{65536})) {
            return xa_air_opt_l_kb_nonneg_hi(al_get(av_m, al_head(vk)), max_hi);
          } else {
            return nullptr;
          }
        }();
        if ((!al_is_null(hx)) && ((hx + al_tail(vk)) <= max_hi)) {
          return (hx + al_tail(vk));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Collects KnownBits-bounded LUT bounds-check blocks in `bids` grouped by `container|form -> (v form umax bids)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_lut_collect(auto bids, int64_t h, auto body, auto largs, auto fx, auto av_m, auto grp) {
  if (al_is_null(bids)) {
    return grp;
  } else {
    const auto b = al_head(bids);
    const auto blk = al_vec_ref(al_at_c<0>(fx), b);
    const auto tm = xa_air_blk_term(blk);
    const auto ta = al_if(((!al_is_null(tm)) && al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br")), [&]() { return xa_air_term_args(tm); }, [&]() { return nullptr; });
    const auto ci = [&]() -> AlVal {
      if ((xa_list_len(ta) == int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ta)), al_sym("blk-ref")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, ta)), al_sym("blk-ref")) &&
        (!(al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, ta)), xa_air_v_op_arg1(al_nth(int64_t{2}, ta)))))) {
        return xa_air_opt_loop_def(xa_air_v_op_arg1(al_nth(int64_t{0}, ta)), fx);
      } else {
        return nullptr;
      }
    }();
    const auto cas = [&]() -> AlVal {
      if ((!al_is_null(ci)) &&
        al_is_null(xa_air_inst_attrs(ci)) &&
        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ci)), "l.ult")) {
        return xa_air_inst_args(ci);
      } else {
        return nullptr;
      }
    }();
    const auto ls = al_if((xa_list_len(cas) == int64_t{2}), [&]() { return xa_air_opt_l_lut_len_spec(al_nth(int64_t{1}, cas), h, body, largs, fx); }, [&]() { return nullptr; });
    const auto hi = [&]() -> AlVal {
      if (al_is_null(ls)) {
        return nullptr;
      } else {
        return xa_air_opt_l_lut_idx_hi(
          al_nth(int64_t{0}, cas),
          av_m,
          fx,
          (al_eq(al_tail(ls), al_sym("pvec3s")) ? int64_t{8388608} : int64_t{1048576})
        );
      }
    }();
    if (al_is_null(hi)) {
      return xa_air_opt_l_lut_collect(al_tail(bids), h, body, largs, fx, av_m, grp);
    } else {
      const auto gk = al_cat(al_head(ls), "|", al_str(al_tail(ls)));
      const auto old = al_get(grp, gk);
      const auto ne = [&]() -> AlVal {
        if (al_is_null(old)) {
          return al_list(al_head(ls), al_tail(ls), hi, al_list(b));
        } else {
          return al_list(
            al_head(ls),
            al_tail(ls),
            al_if((hi > al_nth(int64_t{2}, old)), [&]() { return hi; }, [&]() { return al_nth(int64_t{2}, old); }),
            al_cons(b, al_nth(int64_t{3}, old))
          );
        }
      }();
      return xa_air_opt_l_lut_collect(al_tail(bids), h, body, largs, fx, av_m, al_put(grp, gk, ne));
    }
  }
}

/// Versions one natural loop header `h` for KnownBits-bounded LUT bounds checks, returning `new-fn` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_l_lut_try_hdr(auto h, auto fn, auto fx, auto av_m) {
  const auto blocks = al_at_c<0>(fx);
  const auto preds_m = al_at_c<3>(fx);
  const auto latches = al_get(al_at_c<6>(fx), h);
  const auto body = xa_air_opt_licm_body_wl(latches, al_put(AlMap{}, h, true), preds_m, al_at_c<7>(fx));
  const auto bids = xa_air_opt_licm_body_order(al_at_c<4>(fx), body, nullptr);
  const auto outs = xa_air_opt_licm_outside_preds(al_get(preds_m, h), body, nullptr);
  const auto hname = xa_air_blk_name(al_vec_ref(blocks, h));
  const auto pre = al_if((al_is_pair(outs) && al_is_null(al_tail(outs))), [&]() { return al_head(outs); }, [&]() { return nullptr; });
  if (al_is_null(pre) ||
    (xa_list_len(bids) > int64_t{160}) ||
    (al_string_find(hname, "_lut", int64_t{0}) >= int64_t{0})) {
    return nullptr;
  } else {
    const auto lp = std::vector<AlVal>{h, body, bids, al_head(latches), pre, hname, nullptr, nullptr};
    const auto rg = xa_air_opt_loop_region(lp, fx);
    const auto defs = xa_air_opt_loop_defs(al_tail(rg), blocks, AlMap{});
    const auto out_us = al_map_keys(xa_air_opt_loop_out_uses(blocks, int64_t{0}, al_len(blocks), al_head(rg), defs, AlMap{}));
    if (!al_list_empty(out_us)) {
      return nullptr;
    } else {
      const auto largs = xa_air_opt_licm_edge_args(latches, blocks, hname, nullptr);
      const auto grp = xa_air_opt_l_lut_collect(bids, al_narrow<int64_t>(h), body, largs, fx, av_m, AlMap{});
      const auto gs = xa_air_opt_l_lut_pick_groups(al_map_keys(grp), grp, nullptr, int64_t{0}, int64_t{0});
      if (al_is_null(gs)) {
        return nullptr;
      } else {
        const auto ck_bids = xa_air_opt_l_lut_all_bids(gs, nullptr);
        const auto dk = xa_air_opt_loop_disp(lp, fx, AlMap{});
        const auto am = al_at_c<2>(dk);
        const auto ms0 = xa_air_opt_loop_ms(al_at_c<3>(dk));
        const auto ok = xa_air_opt_l_lut_emit_conds(gs, am, ms0, nullptr, fx);
        const auto cl = xa_air_opt_loop_clone(
          xa_air_opt_loop_cur_blks(al_tail(rg), AlMap{}, blocks, nullptr),
          fx,
          "_lut",
          al_at_c<1>(al_tail(ok))
        );
        const auto bmap = al_at_c<1>(cl);
        const auto cblks = xa_air_opt_loop_force(al_at_c<0>(cl), ck_bids, blocks, bmap, int64_t{1});
        const auto fh = al_get(bmap, hname);
        const auto dps = xa_air_opt_loop_param_vars(al_at_c<1>(dk), nullptr);
        const auto dterm = xa_air_mk_term(
          "br",
          al_list(
            al_head(ok),
            al_list(al_sym("blk-ref"), fh, dps),
            al_list(al_sym("blk-ref"), hname, dps)
          ),
          nullptr,
          nullptr
        );
        const auto dblk = xa_air_opt_loop_disp_blk(dk, al_tail(ok), dterm);
        const auto nfn = xa_air_opt_loop_assemble(fn, fx, lp, AlMap{}, al_cons(dblk, cblks), al_at_c<0>(dk));
        if (al_truthy(xa_air_opt_loop_fn_ok_p(nfn))) {
          return nfn;
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Walks loop headers trying LUT versioning; canonicalizes an entry header (block 0) on demand.
// local
[[nodiscard]] AlVal xa_air_opt_l_lut_loop_hdrs(auto hdrs, auto fn, auto fx, auto av_m) {
  if (al_is_null(hdrs)) {
    return nullptr;
  } else {
    const auto h = al_head(hdrs);
    if (h == int64_t{0}) {
      const auto fn1 = xa_air_opt_loop_canon_entry(fn, fx);
      const auto fx1 = xa_air_opt_loop_fcx(fn1);
      if (al_is_null(fx1)) {
        return nullptr;
      } else {
        const auto av1 = xa_air_opt_l_run_kb_av(al_at_c<0>(fx1), al_at_c<1>(fx1), al_at_c<2>(fx1));
        const auto r = xa_air_opt_l_lut_try_hdr(int64_t{1}, fn1, fx1, av1);
        if (!al_is_null(r)) {
          return r;
        } else {
          return xa_air_opt_l_lut_loop_hdrs(al_tail(hdrs), fn, fx, av_m);
        }
      }
    } else {
      const auto r = xa_air_opt_l_lut_try_hdr(h, fn, fx, av_m);
      if (!al_is_null(r)) {
        return r;
      } else {
        return xa_air_opt_l_lut_loop_hdrs(al_tail(hdrs), fn, fx, av_m);
      }
    }
  }
}

/// `-O2` KnownBits-bounded LUT loop versioning.
[[nodiscard]] AlVal xa_air_opt_l_lut_bce_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto blkidx = xa_air_fn_blkidx(fn);
  if ((nb < int64_t{3}) ||
    (nb > int64_t{250}) ||
    al_is_null(blkidx) ||
    (!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    (!(al_truthy(xa_air_opt_licm_has_retreat_p(blocks, int64_t{0}, nb, blkidx)))) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb)) ||
    al_truthy(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(int64_t{0}, nb, nullptr), blocks)) ||
    (!(al_truthy(xa_air_opt_bw_has_checks_p(blocks, int64_t{0}, int64_t{3}))))) {
    return fn;
  } else {
    const auto fx = xa_air_opt_loop_fcx(fn);
    if (al_is_null(fx)) {
      return fn;
    } else {
      const auto av_m = xa_air_opt_l_run_kb_av(al_at_c<0>(fx), al_at_c<1>(fx), al_at_c<2>(fx));
      const auto hdrs = xa_air_opt_licm_headers(al_at_c<4>(fx), al_at_c<6>(fx), nullptr);
      const auto r = xa_air_opt_l_lut_loop_hdrs(hdrs, fn, fx, av_m);
      if (al_is_null(r)) {
        return fn;
      } else {
        return xa_air_opt_l_fn_core(r);
      }
    }
  }
}

/// Pre-loop `-O2` AIR-L passes (branchless `f64-abs`, KB double-bounds-check fusion, KB LUT loop versioning).
[[nodiscard]] AlVal xa_air_opt_l_o2_pre(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    return xa_air_opt_l_lut_bce_fn(xa_air_opt_l_ubnd_fuse_fn(xa_air_opt_l_fabs_fn(fn)));
  }
}

/// Post-loop `-O2` AIR-L passes (shift-through-bitwise factoring, 2-result `*.ovf` CSE, `l.loadx`/`l.storex` disp fold).
[[nodiscard]] AlVal xa_air_opt_l_o2_post(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    return xa_air_opt_l_demanded_mask_fn(xa_air_opt_l_idx_disp_fn(xa_air_opt_l_ovf_cse_fn(xa_air_opt_l_shl_factor_fn(xa_air_opt_l_norm_idx_fn(fn)))));
  }
}

/// Extracts a single verified scalar/container fact ("fix" or (kind K)) from a `ret` operand, else nil.
// local
[[nodiscard]] AlVal xa_air_opt_h_mv_op_fact(auto opnd, auto valtbl) {
  const auto tag = xa_air_v_op_tag(opnd);
  if (al_eq(tag, al_sym("imm-i"))) {
    const auto v = xa_air_v_op_arg1(opnd);
    if (al_is_int(v) && (!al_is_f64(v)) && al_truthy(xa_air_l_fixnum_fits(v))) {
      return "fix";
    } else {
      return nullptr;
    }
  } else if (al_eq(tag, al_sym("imm-sym")) || al_eq(tag, al_sym("imm-t"))) {
    return al_list("kind", "symbol");
  } else if (al_eq(tag, al_sym("var"))) {
    return xa_air_opt_h_mv_pick_fact(xa_air_v_val_facts(xa_air_v_op_arg1(opnd), valtbl));
  } else {
    return nullptr;
  }
}

/// Picks "fix" or a concrete container `(kind K)` from a verified AIR fact list, else nil.
// local
[[nodiscard]] AlVal xa_air_opt_h_mv_pick_fact(auto fl) {
  if (al_is_null(fl)) {
    return nullptr;
  } else if (al_equal(al_head(fl), "fix")) {
    return "fix";
  } else if (al_is_pair(al_head(fl)) &&
    al_equal(al_head(al_head(fl)), "kind") &&
    al_is_pair(al_tail(al_head(fl))) &&
    al_truthy(xa_air_opt_licm_str_in_p(
      al_nth(int64_t{1}, al_head(fl)),
      al_list(
        "string",
        "map",
        "vec",
        "f64-vec",
        "i64-vec",
        "i32-vec",
        "f32-vec",
        "u8-vec",
        "strbuf",
        "pair",
        "symbol"
      )
    ))) {
    return al_head(fl);
  } else {
    return xa_air_opt_h_mv_pick_fact(al_tail(fl));
  }
}

/// Lattice meet of two slot facts ('top = seed, nil = unknown, else exact fact match).
// local
[[nodiscard]] AlVal xa_air_opt_h_mv_meet1(auto a, auto b) {
  if (al_eq(a, al_sym("top"))) {
    return b;
  } else if (al_eq(b, al_sym("top"))) {
    return a;
  } else if (al_is_null(a) || al_is_null(b)) {
    return nullptr;
  } else if (al_equal(a, b)) {
    return a;
  } else {
    return nullptr;
  }
}

/// Elementwise meet of two equal-length slot fact lists.
// local
[[nodiscard]] AlVal xa_air_opt_h_mv_meet(auto xs, auto ys, auto acc) {
  if (al_is_null(xs) || al_is_null(ys)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_h_mv_meet(
      al_tail(xs),
      al_tail(ys),
      al_cons(xa_air_opt_h_mv_meet1(al_head(xs), al_head(ys)), acc)
    );
  }
}

/// Extracts per-slot facts for a `ret` operand list of length `nrets`.
// local
[[nodiscard]] AlVal xa_air_opt_h_mv_ret_args(auto args, auto valtbl, int64_t i, int64_t nrets, auto acc) {
  if (i >= nrets) {
    return al_reverse(acc);
  } else {
    const auto a = al_if((i < xa_list_len(args)), [&]() { return al_nth(i, args); }, [&]() { return nullptr; });
    return xa_air_opt_h_mv_ret_args(
      args,
      valtbl,
      al_fx_add(i, int64_t{1}),
      nrets,
      al_cons(al_if(al_is_null(a), [&]() { return nullptr; }, [&]() { return xa_air_opt_h_mv_op_fact(a, valtbl); }), acc)
    );
  }
}

/// Per-slot facts for one returning terminator (`ret` or direct `tailcall`/`tailcall.u`), else nil.
// local
[[nodiscard]] AlVal xa_air_opt_h_mv_term_facts(auto term, auto valtbl, auto fm, int64_t nrets) {
  const auto op = al_str(xa_air_term_op(term));
  const auto args = xa_air_term_args(term);
  if (al_equal(op, "ret")) {
    return xa_air_opt_h_mv_ret_args(args, valtbl, int64_t{0}, nrets, nullptr);
  } else if (al_equal(op, "tailcall") || al_equal(op, "tailcall.u")) {
    const auto cn = al_if((al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))), [&]() { return al_str(xa_air_v_op_arg1(al_head(args))); }, [&]() { return nullptr; });
    const auto entry = al_if(al_is_null(cn), [&]() { return nullptr; }, [&]() { return al_get(fm, cn); });
    if ((!al_is_null(entry)) && (xa_list_len(entry) == nrets)) {
      return entry;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Visits blocks `b..nb-1` of one function meeting per-slot facts across returning exits (`trap` never returns).
// local
[[nodiscard]] AlVal xa_air_opt_h_mv_visit_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto valtbl, auto fm, int64_t nrets, auto acc) {
  if (b >= nb) {
    if (al_is_null(acc)) {
      return xa_air_opt_h_mkbs(nrets, nullptr, nullptr);
    } else {
      return acc;
    }
  } else {
    const auto term = xa_air_blk_term(al_vec_ref(blocks, b));
    const auto op = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return al_str(xa_air_term_op(term)); });
    if (al_is_null(op) ||
      al_equal(op, "jump") ||
      al_equal(op, "br") ||
      al_equal(op, "switch") ||
      al_equal(op, "trap")) {
      return xa_air_opt_h_mv_visit_blks(blocks, al_fx_add(b, int64_t{1}), nb, valtbl, fm, nrets, acc);
    } else if (al_equal(op, "ret") || al_equal(op, "tailcall") || al_equal(op, "tailcall.u")) {
      const auto this_ = xa_air_opt_h_mv_term_facts(term, valtbl, fm, nrets);
      const auto this2 = al_if(al_is_null(this_), [&]() { return xa_air_opt_h_mkbs(nrets, nullptr, nullptr); }, [&]() { return this_; });
      const auto nacc = al_if(al_is_null(acc), [&]() { return this2; }, [&]() { return xa_air_opt_h_mv_meet(acc, this2, nullptr); });
      return xa_air_opt_h_mv_visit_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        valtbl,
        fm,
        nrets,
        nacc
      );
    } else {
      return xa_air_opt_h_mkbs(nrets, nullptr, nullptr);
    }
  }
}

/// Seeds GFP map with `'top` per slot for every local multi-value function lacking `dynamic-ret`.
// local
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_air_opt_h_mv_init(auto funcs, AlMap acc) {
  if (al_is_null(funcs)) {
    return acc;
  } else {
    const auto fn = al_head(funcs);
    const auto nrets = xa_list_len(xa_air_fn_rets(fn));
    return xa_air_opt_h_mv_init(
      al_tail(funcs),
      [&]() -> AlVal {
        if ((nrets >= int64_t{2}) &&
          (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "dynamic-ret"))))) {
          return al_put(acc, xa_air_fn_name(fn), xa_air_opt_h_mkbs(nrets, al_sym("top"), nullptr));
        } else {
          return acc;
        }
      }()
    );
  }
}

/// One GFP iteration over multi-value functions `funcs`.
// local
// !unique: acc: !map
[[nodiscard]] AlVal xa_air_opt_h_mv_iter(auto funcs, AlMap acc, auto chg, auto prev) {
  if (al_is_null(funcs)) {
    return al_cons(acc, chg);
  } else {
    const auto fn = al_head(funcs);
    const auto name = xa_air_fn_name(fn);
    const auto nrets = xa_list_len(xa_air_fn_rets(fn));
    if (!(al_has(prev, name))) {
      return xa_air_opt_h_mv_iter(al_tail(funcs), acc, chg, prev);
    } else {
      const auto blks = xa_air_fn_blocks(fn);
      const auto bs = xa_air_opt_h_mv_visit_blks(
        blks,
        int64_t{0},
        al_len(blks),
        xa_air_fn_valtbl(fn),
        prev,
        nrets,
        nullptr
      );
      return xa_air_opt_h_mv_iter(
        al_tail(funcs),
        al_put(acc, name, bs),
        al_or(chg, [&]() -> AlVal { return (!(al_equal(al_get(prev, name), bs))); }),
        prev
      );
    }
  }
}

/// Replaces any unconverged `'top` slot with nil and reports whether any slot holds a concrete fact.
// local
[[nodiscard]] AlVal xa_air_opt_h_mv_clean_slots(auto xs, auto acc, auto any) {
  if (al_is_null(xs)) {
    if (al_truthy(any)) {
      return al_reverse(acc);
    } else {
      return nullptr;
    }
  } else {
    const auto v = al_if(al_eq(al_head(xs), al_sym("top")), [&]() { return nullptr; }, [&]() { return al_head(xs); });
    return xa_air_opt_h_mv_clean_slots(
      al_tail(xs),
      al_cons(v, acc),
      al_or(any, [&]() -> AlVal { return (!al_is_null(v)); })
    );
  }
}

/// Filters converged GFP map `m` to entries with at least one proven slot fact.
// local
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_air_opt_h_mv_prune(auto ks, auto m, AlMap acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto cs = xa_air_opt_h_mv_clean_slots(al_get(m, al_head(ks)), nullptr, nullptr);
    return xa_air_opt_h_mv_prune(
      al_tail(ks),
      m,
      al_if(al_is_null(cs), [&]() { return acc; }, [&]() { return al_put(acc, al_head(ks), cs); })
    );
  }
}

/// Bounded GFP (<=8 sweeps) computing verified per-slot return facts for local multi-value functions.
// local
[[nodiscard]] AlVal xa_air_opt_h_mv_fp(auto funcs, auto prev, int64_t iter) {
  if (iter >= int64_t{8}) {
    return nullptr;
  } else {
    const auto r = xa_air_opt_h_mv_iter(funcs, {}, nullptr, prev);
    if (!al_truthy(al_tail(r))) {
      const auto p = xa_air_opt_h_mv_prune(al_map_keys(al_head(r)), al_head(r), {});
      if (al_len(p) > int64_t{0}) {
        return p;
      } else {
        return nullptr;
      }
    } else {
      return xa_air_opt_h_mv_fp(funcs, al_head(r), al_fx_add(iter, int64_t{1}));
    }
  }
}

/// Attaches `-O2` multi-value return-slot facts onto `literals` under key `'mv-fix-m` when `loop-opt` fns exist.
[[nodiscard]] AlVal xa_air_opt_h_mv_attach_literals(auto literals, auto funcs) {
  if (!al_truthy(xa_air_opt_par_any_loop_opt_p(funcs))) {
    return literals;
  } else {
    const auto init = xa_air_opt_h_mv_init(funcs, {});
    if (al_len(init) == int64_t{0}) {
      return literals;
    } else {
      const auto mv_m = xa_air_opt_h_mv_fp(funcs, init, int64_t{0});
      if (al_is_null(mv_m)) {
        return literals;
      } else {
        return al_put(al_if(al_is_null(literals), [&]() { return AlMap{}; }, [&]() { return literals; }), al_sym("mv-fix-m"), mv_m);
      }
    }
  }
}

/// True when `insts[i..n)` contains a direct multi-value `call` targeting a callee in `mv-m`.
// local
[[nodiscard]] AlVal xa_air_opt_h_mv_insts_has_call_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto mv_m) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_inst_op(ins);
    const auto opstr = al_if(al_is_str(op), [&]() { return op; }, [&]() { return al_str(op); });
    const auto dsts = xa_air_inst_dsts(ins);
    const auto args = xa_air_inst_args(ins);
    if (al_equal(opstr, "call") &&
      al_is_pair(dsts) &&
      al_is_pair(al_tail(dsts)) &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
      (!(al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "ret-guard")))) &&
      al_has(mv_m, al_str(xa_air_v_op_arg1(al_head(args))))) {
      return true;
    } else {
      return xa_air_opt_h_mv_insts_has_call_p(insts, al_fx_add(i, int64_t{1}), n, mv_m);
    }
  }
}

/// True when any block in `blocks[b..nb)` calls a multi-value callee in `mv-m`.
// local
[[nodiscard]] AlVal xa_air_opt_h_mv_blks_has_call_p(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto mv_m) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    if (al_truthy(xa_air_opt_h_mv_insts_has_call_p(insts, int64_t{0}, al_len(insts), mv_m))) {
      return true;
    } else {
      return xa_air_opt_h_mv_blks_has_call_p(blocks, al_fx_add(b, int64_t{1}), nb, mv_m);
    }
  }
}

/// Applies multi-value return-slot fact narrowing to every `loop-opt` caller in `funcs` with a call into `mv-m`.
// local
[[nodiscard]] AlVal xa_air_opt_h_mv_stamp_loop(auto funcs, auto orig, auto mv_m, auto acc, auto chg) {
  if (al_is_null(funcs)) {
    if (al_truthy(chg)) {
      return al_reverse(acc);
    } else {
      return orig;
    }
  } else {
    const auto fn = al_head(funcs);
    const auto blks = xa_air_fn_blocks(fn);
    const auto hit = al_and(
      xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt"),
      [&]() -> AlVal {
        return al_and(
          (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "h-final")))),
          [&]() -> AlVal {
            return xa_air_opt_h_mv_blks_has_call_p(blks, int64_t{0}, al_len(blks), mv_m);
          }
        );
      }
    );
    if (!al_truthy(hit)) {
      return xa_air_opt_h_mv_stamp_loop(al_tail(funcs), orig, mv_m, al_cons(fn, acc), chg);
    } else {
      const auto pt = xa_air_opt_h_passthru_core(blks);
      const auto fr = xa_air_opt_h_facts_with_rpo_mv(al_head(pt), xa_air_fn_blkidx(fn), mv_m);
      const auto fchg = al_or(al_tail(pt), [&]() -> AlVal { return al_nth(int64_t{1}, fr); });
      const auto nfn = al_if(al_truthy(fchg), [&]() { return xa_air_opt_rebuild_fn(fn, al_nth(int64_t{0}, fr)); }, [&]() { return fn; });
      return xa_air_opt_h_mv_stamp_loop(
        al_tail(funcs),
        orig,
        mv_m,
        al_cons(nfn, acc),
        al_or(chg, [&]() -> AlVal { return fchg; })
      );
    }
  }
}

/// Runs intra-function AIR-H fact narrowing on multi-value candidate callees in `init` so `h.fx.*` results.
// local
[[nodiscard]] AlVal xa_air_opt_h_mv_prefact_loop(auto funcs, auto orig, auto init, auto acc, auto chg) {
  if (al_is_null(funcs)) {
    if (al_truthy(chg)) {
      return al_reverse(acc);
    } else {
      return orig;
    }
  } else {
    const auto fn = al_head(funcs);
    const auto hit = al_and(
      al_has(init, xa_air_fn_name(fn)),
      [&]() -> AlVal {
        return al_and(
          xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt"),
          [&]() -> AlVal {
            return (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "h-final"))));
          }
        );
      }
    );
    if (!al_truthy(hit)) {
      return xa_air_opt_h_mv_prefact_loop(al_tail(funcs), orig, init, al_cons(fn, acc), chg);
    } else {
      const auto pt = xa_air_opt_h_passthru_core(xa_air_fn_blocks(fn));
      const auto fr = xa_air_opt_h_facts_with_rpo_mv(al_head(pt), xa_air_fn_blkidx(fn), nullptr);
      const auto fchg = al_or(al_tail(pt), [&]() -> AlVal { return al_nth(int64_t{1}, fr); });
      const auto nfn = al_if(al_truthy(fchg), [&]() { return xa_air_opt_rebuild_fn(fn, al_nth(int64_t{0}, fr)); }, [&]() { return fn; });
      return xa_air_opt_h_mv_prefact_loop(
        al_tail(funcs),
        orig,
        init,
        al_cons(nfn, acc),
        al_or(chg, [&]() -> AlVal { return fchg; })
      );
    }
  }
}

/// Module-level `-O2` multi-value return-slot fact propagation for native pipelines.
[[nodiscard]] AlVal xa_air_opt_h_mv_stamp_fns(auto funcs) {
  if (!al_truthy(xa_air_opt_par_any_loop_opt_p(funcs))) {
    return funcs;
  } else {
    const auto init = xa_air_opt_h_mv_init(funcs, {});
    if (al_len(init) == int64_t{0}) {
      return funcs;
    } else {
      const auto funcs1 = xa_air_opt_h_mv_prefact_loop(funcs, funcs, init, nullptr, nullptr);
      const auto mv_m = xa_air_opt_h_mv_fp(funcs1, init, int64_t{0});
      if (al_is_null(mv_m)) {
        return funcs1;
      } else {
        return xa_air_opt_h_mv_stamp_loop(funcs1, funcs1, mv_m, nullptr, nullptr);
      }
    }
  }
}

/// Extracts the module multi-value return-slot fact map for `fn` when `fn` carries `loop-opt`, else nil.
[[nodiscard]] AlVal xa_air_opt_h_mv_map_of(auto fn, auto literals) {
  if ((!al_is_null(literals)) &&
    al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt"))) {
    return al_get(literals, al_sym("mv-fix-m"));
  } else {
    return nullptr;
  }
}

/// Seeds `fm` with verified per-slot facts for `val` destinations of a direct multi-value `call`.
[[nodiscard]] AlVal xa_air_opt_h_mv_seed_loop(auto dsts, auto fs, auto fm) {
  if (al_is_null(dsts) || al_is_null(fs)) {
    return fm;
  } else {
    const auto d = al_head(dsts);
    const auto f = al_head(fs);
    const auto nfm = al_if(((!al_is_null(f)) && al_equal(xa_air_v_dst_type(d), "val")), [&]() { return xa_air_opt_fmap_add(fm, xa_air_v_dst_name(d), f); }, [&]() { return fm; });
    return xa_air_opt_h_mv_seed_loop(al_tail(dsts), al_tail(fs), nfm);
  }
}

/// Enriches `fm` with verified return-slot facts when `opstr` is a direct multi-value `call` in `mv-m`.
[[nodiscard]] AlVal xa_air_opt_h_mv_seed_fm(auto opstr, auto dsts, auto args, auto attrs, auto mv_m, auto fm) {
  if ((!al_is_null(mv_m)) &&
    al_equal(opstr, "call") &&
    al_is_pair(dsts) &&
    al_is_pair(al_tail(dsts)) &&
    al_is_pair(args) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
    (!(al_truthy(xa_air_v_has_attr_p(attrs, "ret-guard"))))) {
    const auto fs = al_get(mv_m, al_str(xa_air_v_op_arg1(al_head(args))));
    if (al_is_pair(fs) && (xa_list_len(fs) == xa_list_len(dsts))) {
      return xa_air_opt_h_mv_seed_loop(dsts, fs, fm);
    } else {
      return fm;
    }
  } else {
    return fm;
  }
}

/// Rewrite `(l.sar (l.add x (i 8*k)) (i 3))` -> `(l.add idx0 (i k))` inside one block when `x` is proven.
// local
[[nodiscard]] AlVal xa_word_l_fold_sar_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto xnm, int64_t max_c, auto idx0, auto add_m, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }),
      idx0,
      add_m,
      chg
    );
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto dsts = xa_air_inst_dsts(ins);
    const auto args = xa_air_inst_args(ins);
    const auto dn = [&]() -> AlVal {
      if (al_is_pair(dsts) &&
        al_is_null(al_tail(dsts)) &&
        al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "i64")) {
        return xa_air_v_dst_name(al_head(dsts));
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(dn)) &&
      al_equal(op, "l.sar") &&
      (xa_list_len(args) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
      al_equal(al_nth(int64_t{1}, args), sexp(al_sym("imm-i"), int64_t{3}))) {
      const auto sn = xa_air_v_op_arg1(al_nth(int64_t{0}, args));
      if (al_equal(sn, xnm)) {
        return xa_word_l_fold_sar_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          xnm,
          max_c,
          al_if(al_is_null(idx0), [&]() { return dn; }, [&]() { return idx0; }),
          add_m,
          al_cons(ins, acc),
          chg
        );
      } else if ((!al_is_null(idx0)) && al_has(add_m, sn)) {
        const auto nins = xa_air_mk_inst(
          dsts,
          "l.add",
          al_list(
            al_list(al_sym("var"), idx0),
            al_list(al_sym("imm-i"), al_div(al_get(add_m, sn), int64_t{8}))
          ),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
        return xa_word_l_fold_sar_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          xnm,
          max_c,
          idx0,
          add_m,
          al_cons(nins, acc),
          true
        );
      } else {
        return xa_word_l_fold_sar_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          xnm,
          max_c,
          idx0,
          add_m,
          al_cons(ins, acc),
          chg
        );
      }
    } else if ((!al_is_null(dn)) &&
      al_equal(op, "l.add") &&
      (xa_list_len(args) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, args)), xnm) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i"))) {
      const auto c = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
      if (al_is_int(c) &&
        (!al_is_f64(c)) &&
        (c > int64_t{0}) &&
        (c <= max_c) &&
        (al_mod(c, int64_t{8}) == int64_t{0})) {
        return xa_word_l_fold_sar_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          xnm,
          max_c,
          idx0,
          al_put(add_m, dn, c),
          al_cons(ins, acc),
          chg
        );
      } else {
        return xa_word_l_fold_sar_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          xnm,
          max_c,
          idx0,
          add_m,
          al_cons(ins, acc),
          chg
        );
      }
    } else {
      return xa_word_l_fold_sar_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        xnm,
        max_c,
        idx0,
        add_m,
        al_cons(ins, acc),
        chg
      );
    }
  }
}

/// Unroll factor of a canonical call/store/trap-free loop.
[[nodiscard]] AlVal xa_word_loop_unroll_factor(auto bids, auto blocks, int64_t n, auto sum, auto lp, auto fx) {
  const auto nb = xa_list_len(bids);
  if ((nb > int64_t{4}) ||
    al_truthy(al_nth(int64_t{0}, sum)) ||
    al_truthy(al_nth(int64_t{1}, sum)) ||
    al_truthy(al_nth(int64_t{2}, sum))) {
    return int64_t{0};
  } else if (!(al_truthy(xa_air_opt_loop_no_cold_p(bids, blocks)))) {
    return int64_t{0};
  } else if (!(al_truthy(xa_air_opt_loop_closed_p(bids, al_at_c<0>(lp), al_at_c<1>(lp), blocks, al_at_c<1>(fx))))) {
    return int64_t{0};
  } else if ((n <= int64_t{10}) || ((nb <= int64_t{2}) && (n <= int64_t{12}))) {
    return int64_t{4};
  } else if ((n <= int64_t{16}) || ((nb <= int64_t{2}) && (n <= int64_t{36}))) {
    return int64_t{2};
  } else {
    return int64_t{0};
  }
}

/// Walk single-predecessor unrolled chain starting at `b`, folding `(l.sar (l.add x 8*m) 3)` for `0 < 8*m <= max-c`.
// local
[[nodiscard]] AlVal xa_word_l_unroll_sar_chain(auto b, auto blocks, auto blkidx, auto in_cnt, auto xnm, int64_t max_c, auto idx0, auto add_m, auto bm, auto chg) {
  const auto blk = al_vec_ref(blocks, b);
  const auto insts = xa_air_blk_insts(blk);
  const auto r = xa_word_l_fold_sar_insts(
    insts,
    int64_t{0},
    al_len(insts),
    xnm,
    max_c,
    idx0,
    add_m,
    nullptr,
    nullptr
  );
  const auto nbm = [&]() -> AlVal {
    if (al_truthy(al_nth(int64_t{3}, r))) {
      return al_put(bm, b, xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        al_nth(int64_t{0}, r),
        xa_air_blk_term(blk),
        xa_air_blk_attrs(blk)
      ));
    } else {
      return bm;
    }
  }();
  const auto term = xa_air_blk_term(blk);
  const auto nxt = [&]() -> AlVal {
    if ((!al_is_null(term)) &&
      al_equal(al_str(xa_air_term_op(term)), "jump") &&
      al_is_pair(xa_air_term_args(term)) &&
      al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(term))), al_sym("blk-ref"))) {
      return al_get(blkidx, xa_air_v_op_arg1(al_head(xa_air_term_args(term))));
    } else {
      return nullptr;
    }
  }();
  if (al_is_int(nxt) &&
    (!(nxt == b)) &&
    al_equal(al_get(in_cnt, nxt), int64_t{1}) &&
    (!(al_has(nbm, nxt)))) {
    return xa_word_l_unroll_sar_chain(
      nxt,
      blocks,
      blkidx,
      in_cnt,
      xnm,
      max_c,
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      nbm,
      al_or(chg, [&]() -> AlVal { return al_nth(int64_t{3}, r); })
    );
  } else {
    return al_cons(nbm, al_or(chg, [&]() -> AlVal { return al_nth(int64_t{3}, r); }));
  }
}

/// Scan `blocks` for unroll-guard `lv_lm = l.sub lim k` definitions (`var -> (lim k)`) and block in-degrees.
// local
[[nodiscard]] AlVal xa_word_l_unroll_scan_lm(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto lm_m, auto in_cnt) {
  if (b >= nb) {
    return al_cons(lm_m, in_cnt);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto lm1 = xa_word_l_unroll_scan_lm_insts(insts, int64_t{0}, al_len(insts), lm_m);
    const auto term = xa_air_blk_term(blk);
    const auto ic1 = al_if(al_is_null(term), [&]() { return in_cnt; }, [&]() { return xa_word_l_unroll_inc_refs(xa_air_term_args(term), blkidx, in_cnt); });
    return xa_word_l_unroll_scan_lm(blocks, al_fx_add(b, int64_t{1}), nb, blkidx, lm1, ic1);
  }
}

/// Collect `lv_lm = l.sub lim k` instructions (positive 8-aligned `k`) inside one block.
// local
[[nodiscard]] AlVal xa_word_l_unroll_scan_lm_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto lm_m) {
  if (i >= n) {
    return lm_m;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto dsts = xa_air_inst_dsts(ins);
    const auto args = xa_air_inst_args(ins);
    if (al_equal(op, "l.sub") &&
      al_is_pair(dsts) &&
      al_is_null(al_tail(dsts)) &&
      (xa_list_len(args) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
      al_truthy([&]() -> AlVal {
        const auto c = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
        return (al_is_int(c) &&
          (!al_is_f64(c)) &&
          (c > int64_t{0}) &&
          (al_mod(c, int64_t{8}) == int64_t{0}));
      }())) {
      return xa_word_l_unroll_scan_lm_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(lm_m, xa_air_v_dst_name(al_head(dsts)), al_list(al_nth(int64_t{0}, args), xa_air_v_op_arg1(al_nth(int64_t{1}, args))))
      );
    } else {
      return xa_word_l_unroll_scan_lm_insts(insts, al_fx_add(i, int64_t{1}), n, lm_m);
    }
  }
}

/// Increment target block in-degree counts across a terminator's operand list (including `sw-arm` nested `blk-ref`s).
// local
[[nodiscard]] AlVal xa_word_l_unroll_inc_refs(auto ops, auto blkidx, auto in_cnt) {
  if (al_is_null(ops)) {
    return in_cnt;
  } else {
    const auto a = al_head(ops);
    if (al_is_pair(a) && al_eq(al_head(a), al_sym("blk-ref"))) {
      const auto id = al_get(blkidx, al_nth(int64_t{1}, a));
      if (al_is_int(id)) {
        return xa_word_l_unroll_inc_refs(
          al_tail(ops),
          blkidx,
          al_put(in_cnt, id, al_fx_add(al_if(al_has(in_cnt, id), [&]() { return al_get(in_cnt, id); }, [&]() { return int64_t{0}; }), int64_t{1}))
        );
      } else {
        return xa_word_l_unroll_inc_refs(al_tail(ops), blkidx, in_cnt);
      }
    } else if (al_is_pair(a) &&
      al_eq(al_head(a), al_sym("sw-arm")) &&
      al_is_pair(al_tail(a)) &&
      al_is_pair(al_tail(al_tail(a)))) {
      return xa_word_l_unroll_inc_refs(al_cons(al_nth(int64_t{2}, a), al_tail(ops)), blkidx, in_cnt);
    } else {
      return xa_word_l_unroll_inc_refs(al_tail(ops), blkidx, in_cnt);
    }
  }
}

/// True when `cur` (the true target of `br (l.lt lv_lm lim)`) exclusively dominates `tgt` via single-pred `jump`.
// local
[[nodiscard]] AlVal xa_word_l_unroll_guard_reaches_p(auto cur, auto tgt, auto tbid, auto blocks, auto blkidx, auto in_cnt, int64_t fuel) {
  if (cur == tgt) {
    const auto inc = al_get(in_cnt, tgt);
    return (al_equal(inc, int64_t{1}) ||
      (al_equal(inc, int64_t{2}) &&
        al_is_int(tbid) &&
        (!(tbid == tgt)) &&
        (!(al_is_null(xa_word_loop_pair_chain(
          tbid,
          blocks,
          blkidx,
          in_cnt,
          xa_air_blk_name(al_vec_ref(blocks, tgt)),
          nullptr,
          AlMap{},
          int64_t{8}
        ))))));
  } else if ((fuel <= int64_t{0}) || (!(al_equal(al_get(in_cnt, cur), int64_t{1})))) {
    return nullptr;
  } else {
    const auto bt = xa_air_blk_term(al_vec_ref(blocks, cur));
    const auto bref = [&]() -> AlVal {
      if ((!al_is_null(bt)) &&
        al_equal(al_str(xa_air_term_op(bt)), "jump") &&
        al_is_pair(xa_air_term_args(bt)) &&
        al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(bt))), al_sym("blk-ref"))) {
        return al_head(xa_air_term_args(bt));
      } else {
        return nullptr;
      }
    }();
    const auto nxt = al_if(al_is_null(bref), [&]() { return nullptr; }, [&]() { return al_get(blkidx, xa_air_v_op_arg1(bref)); });
    if (al_is_int(nxt) && (!(nxt == cur))) {
      return xa_word_l_unroll_guard_reaches_p(
        nxt,
        tgt,
        tbid,
        blocks,
        blkidx,
        in_cnt,
        al_fx_sub(fuel, int64_t{1})
      );
    } else {
      return nullptr;
    }
  }
}

/// Find the instruction defining single destination `vn` inside.
// local
[[nodiscard]] AlVal xa_word_l_find_def(std::vector<AlVal> insts, int64_t i, int64_t n, auto vn) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    if (al_is_pair(ds) && al_is_null(al_tail(ds)) && al_equal(xa_air_v_dst_name(al_head(ds)), vn)) {
      return ins;
    } else {
      return xa_word_l_find_def(insts, al_fx_add(i, int64_t{1}), n, vn);
    }
  }
}

/// Fold `(l.sar (l.add x 8*m) 3)` along every unrolled body guarded by `br (l.lt x lv_lm) T ...` with non-underflowing `lv_lm`.
// local
[[nodiscard]] AlVal xa_word_l_unroll_sar_loop(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto lm_m, auto ok_lm, auto in_cnt, auto bm, auto chg) {
  if (b >= nb) {
    return al_cons(bm, chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = al_len(insts);
    const auto term = xa_air_blk_term(blk);
    if ((ni > int64_t{0}) &&
      (!al_is_null(term)) &&
      al_equal(al_str(xa_air_term_op(term)), "br") &&
      (xa_list_len(xa_air_term_args(term)) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_term_args(term))), al_sym("var"))) {
      const auto targs = xa_air_term_args(term);
      const auto last = xa_word_l_find_def(insts, int64_t{0}, ni, xa_air_v_op_arg1(al_nth(int64_t{0}, targs)));
      const auto lop = al_if(al_is_null(last), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(last)); });
      const auto largs = al_if(al_is_null(last), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(last); });
      const auto tref = al_nth(int64_t{1}, targs);
      const auto tbid = al_if(al_eq(xa_air_v_op_tag(tref), al_sym("blk-ref")), [&]() { return al_get(blkidx, xa_air_v_op_arg1(tref)); }, [&]() { return nullptr; });
      const auto ok_tbid = [&]() -> AlVal {
        if (al_equal(lop, "l.lt") &&
          (xa_list_len(largs) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, largs)), al_sym("var"))) {
          return al_get(ok_lm, xa_air_v_op_arg1(al_nth(int64_t{1}, largs)));
        } else {
          return nullptr;
        }
      }();
      if (al_is_int(ok_tbid) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, largs)), al_sym("var")) &&
        al_is_int(tbid) &&
        al_equal(al_get(in_cnt, tbid), int64_t{1}) &&
        al_truthy(xa_word_l_unroll_guard_reaches_p(ok_tbid, b, tbid, blocks, blkidx, in_cnt, int64_t{8}))) {
        const auto k = al_nth(int64_t{1}, al_get(lm_m, xa_air_v_op_arg1(al_nth(int64_t{1}, largs))));
        const auto cr = xa_word_l_unroll_sar_chain(
          tbid,
          blocks,
          blkidx,
          in_cnt,
          xa_air_v_op_arg1(al_nth(int64_t{0}, largs)),
          k,
          nullptr,
          AlMap{},
          bm,
          chg
        );
        return xa_word_l_unroll_sar_loop(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          blkidx,
          lm_m,
          ok_lm,
          in_cnt,
          al_head(cr),
          al_tail(cr)
        );
      } else {
        return xa_word_l_unroll_sar_loop(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          blkidx,
          lm_m,
          ok_lm,
          in_cnt,
          bm,
          chg
        );
      }
    } else {
      return xa_word_l_unroll_sar_loop(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        lm_m,
        ok_lm,
        in_cnt,
        bm,
        chg
      );
    }
  }
}

/// Collect `lv_lm -> true_target_bid` for `lv_lm` variables guarded by `br (l.lt lv_lm lim) T F`.
// local
[[nodiscard]] AlVal xa_word_l_unroll_ok_lm(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto lm_m, auto ok_m) {
  if (b >= nb) {
    return ok_m;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = al_len(insts);
    const auto term = xa_air_blk_term(blk);
    if ((ni > int64_t{0}) &&
      (!al_is_null(term)) &&
      al_equal(al_str(xa_air_term_op(term)), "br") &&
      (xa_list_len(xa_air_term_args(term)) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_term_args(term))), al_sym("var"))) {
      const auto targs = xa_air_term_args(term);
      const auto last = xa_word_l_find_def(insts, int64_t{0}, ni, xa_air_v_op_arg1(al_nth(int64_t{0}, targs)));
      const auto largs = al_if(al_is_null(last), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(last); });
      const auto tref = al_nth(int64_t{1}, targs);
      const auto tbid = al_if(al_eq(xa_air_v_op_tag(tref), al_sym("blk-ref")), [&]() { return al_get(blkidx, xa_air_v_op_arg1(tref)); }, [&]() { return nullptr; });
      if (al_is_int(tbid) &&
        (!al_is_null(last)) &&
        al_equal(al_str(xa_air_inst_op(last)), "l.lt") &&
        (xa_list_len(largs) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, largs)), al_sym("var")) &&
        al_truthy([&]() -> AlVal {
          const auto ent = al_get(lm_m, xa_air_v_op_arg1(al_nth(int64_t{0}, largs)));
          return ((!al_is_null(ent)) && al_equal(al_nth(int64_t{0}, ent), al_nth(int64_t{1}, largs)));
        }())) {
        return xa_word_l_unroll_ok_lm(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          blkidx,
          lm_m,
          al_put(ok_m, xa_air_v_op_arg1(al_nth(int64_t{0}, largs)), tbid)
        );
      } else {
        return xa_word_l_unroll_ok_lm(blocks, al_fx_add(b, int64_t{1}), nb, blkidx, lm_m, ok_m);
      }
    } else {
      return xa_word_l_unroll_ok_lm(blocks, al_fx_add(b, int64_t{1}), nb, blkidx, lm_m, ok_m);
    }
  }
}

/// Fold unroll-guarded `(l.sar (l.add x 8*m) 3)` chains across `fn`, returning the rebuilt function or `fn`.
// local
[[nodiscard]] AlVal xa_word_l_unroll_sar_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto blkidx = xa_air_fn_blkidx(fn);
  const auto sc = xa_word_l_unroll_scan_lm(
    blocks,
    int64_t{0},
    nb,
    blkidx,
    AlMap{},
    al_put(AlMap{}, int64_t{0}, int64_t{1})
  );
  const auto lm_m = al_head(sc);
  if (al_len(lm_m) == int64_t{0}) {
    return fn;
  } else {
    const auto ok_lm = xa_word_l_unroll_ok_lm(blocks, int64_t{0}, nb, blkidx, lm_m, AlMap{});
    if (al_len(ok_lm) == int64_t{0}) {
      return fn;
    } else {
      const auto r = xa_word_l_unroll_sar_loop(
        blocks,
        int64_t{0},
        nb,
        blkidx,
        lm_m,
        ok_lm,
        al_tail(sc),
        AlMap{},
        nullptr
      );
      if (al_truthy(al_tail(r))) {
        return xa_air_opt_rebuild_fn(
          fn,
          xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, al_head(r), nullptr)
        );
      } else {
        return fn;
      }
    }
  }
}

/// Scan one block's instructions for `l.val.bits`, `l.add lim c` + `l.gt lc lim` guard facts, and conjunction propagation.
// local
[[nodiscard]] AlVal xa_word_l_bce_scan_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto vb_m, auto add_m, auto gt_m) {
  if (i >= n) {
    return al_list(vb_m, add_m, gt_m);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto dsts = xa_air_inst_dsts(ins);
    const auto args = xa_air_inst_args(ins);
    const auto dn = al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    if (al_is_null(dn)) {
      return xa_word_l_bce_scan_insts(insts, al_fx_add(i, int64_t{1}), n, vb_m, add_m, gt_m);
    } else if (al_equal(op, "l.val.bits") &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
      return xa_word_l_bce_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(vb_m, dn, xa_air_v_op_arg1(al_head(args))),
        add_m,
        gt_m
      );
    } else if (al_equal(op, "l.add") &&
      (xa_list_len(args) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i"))) {
      const auto c = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
      if (al_is_int(c) &&
        (!al_is_f64(c)) &&
        (c > int64_t{0}) &&
        (al_mod(c, int64_t{8}) == int64_t{0})) {
        return xa_word_l_bce_scan_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          vb_m,
          al_put(add_m, dn, al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, args)), c)),
          gt_m
        );
      } else {
        return xa_word_l_bce_scan_insts(insts, al_fx_add(i, int64_t{1}), n, vb_m, add_m, gt_m);
      }
    } else if (al_equal(op, "l.gt") &&
      (xa_list_len(args) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var"))) {
      const auto ad = al_get(add_m, xa_air_v_op_arg1(al_nth(int64_t{0}, args)));
      if (al_is_pair(ad) && al_equal(al_head(ad), xa_air_v_op_arg1(al_nth(int64_t{1}, args)))) {
        return xa_word_l_bce_scan_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          vb_m,
          add_m,
          al_put(gt_m, dn, ad)
        );
      } else {
        return xa_word_l_bce_scan_insts(insts, al_fx_add(i, int64_t{1}), n, vb_m, add_m, gt_m);
      }
    } else if (al_equal(op, "l.and") && (xa_list_len(args) == int64_t{2})) {
      const auto g0 = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")), [&]() { return al_get(gt_m, xa_air_v_op_arg1(al_nth(int64_t{0}, args))); }, [&]() { return nullptr; });
      const auto g1 = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")), [&]() { return al_get(gt_m, xa_air_v_op_arg1(al_nth(int64_t{1}, args))); }, [&]() { return nullptr; });
      return xa_word_l_bce_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        vb_m,
        add_m,
        [&]() -> AlVal {
          if (!al_is_null(g0)) {
            return al_put(gt_m, dn, g0);
          } else if (!al_is_null(g1)) {
            return al_put(gt_m, dn, g1);
          } else {
            return gt_m;
          }
        }()
      );
    } else if ((al_equal(op, "l.zext") &&
        (xa_list_len(args) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var"))) ||
      (al_equal(op, "l.ne") &&
        (xa_list_len(args) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, args)), al_sym("var")) &&
        al_equal(al_nth(int64_t{1}, args), sexp(al_sym("imm-i"), int64_t{0})))) {
      const auto sv = xa_air_v_op_arg1(al_if(al_equal(op, "l.zext"), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_nth(int64_t{0}, args); }));
      const auto g0 = al_get(gt_m, sv);
      return xa_word_l_bce_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        vb_m,
        add_m,
        al_if(al_is_null(g0), [&]() { return gt_m; }, [&]() { return al_put(gt_m, dn, g0); })
      );
    } else {
      return xa_word_l_bce_scan_insts(insts, al_fx_add(i, int64_t{1}), n, vb_m, add_m, gt_m);
    }
  }
}

/// Scan all blocks for `vb-m`, `gt-m`, and block in-degrees.
// local
[[nodiscard]] AlVal xa_word_l_bce_scan_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto vb_m, auto add_m, auto gt_m, auto in_cnt) {
  if (b >= nb) {
    return al_list(vb_m, gt_m, in_cnt);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto r = xa_word_l_bce_scan_insts(insts, int64_t{0}, al_len(insts), vb_m, add_m, gt_m);
    const auto term = xa_air_blk_term(blk);
    const auto ic1 = al_if(al_is_null(term), [&]() { return in_cnt; }, [&]() { return xa_word_l_unroll_inc_refs(xa_air_term_args(term), blkidx, in_cnt); });
    return xa_word_l_bce_scan_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      blkidx,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      ic1
    );
  }
}

/// Find 0-based parameter index of `pname` in `params`, or -1.
// local
[[nodiscard]] AlVal xa_word_l_bce_param_idx(auto params, auto pname, int64_t k) {
  if (al_is_null(params)) {
    return int64_t{-1};
  } else if (al_equal(xa_air_v_param_name(al_head(params)), pname)) {
    return k;
  } else {
    return xa_word_l_bce_param_idx(al_tail(params), pname, al_fx_add(k, int64_t{1}));
  }
}

/// True when `lim2` matches `lim-v` directly, via the same `fix` `val`, or via a loop-invariant header parameter.
// local
[[nodiscard]] AlVal xa_word_l_bce_lim_eq_p(auto lim2, auto lim_v, auto vb_m, auto hblk, auto d_args, auto b_args, auto valtbl, auto blocks) {
  if (al_equal(lim2, lim_v)) {
    return true;
  } else if (al_has(vb_m, lim2) && al_has(vb_m, lim_v)) {
    const auto s1 = al_get(vb_m, lim_v);
    const auto s2 = al_get(vb_m, lim2);
    if (al_equal(s1, s2) &&
      al_truthy(xa_air_opt_l_val_has_fix_p(al_list(al_sym("var"), s2), valtbl, blocks))) {
      return true;
    } else {
      const auto k = xa_word_l_bce_param_idx(xa_air_blk_params(hblk), s2, int64_t{0});
      return al_and(
        (k >= int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            (k < xa_list_len(d_args)),
            [&]() -> AlVal {
              return al_and(
                (k < xa_list_len(b_args)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_nth(k, d_args), al_list(al_sym("var"), s1)),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(al_nth(k, b_args), al_list(al_sym("var"), s2)),
                        [&]() -> AlVal {
                          return xa_air_opt_l_val_has_fix_p(al_list(al_sym("var"), s1), valtbl, blocks);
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
  } else {
    return nullptr;
  }
}

/// Check whether header `hblk` branches on `x < lim` (`l.ge` false-edge or `l.lt` true-edge), returning.
// local
[[nodiscard]] AlVal xa_word_l_bce_hdr_match(auto hblk, auto blkidx) {
  const auto insts = xa_air_blk_insts(hblk);
  const auto ni = al_len(insts);
  const auto term = xa_air_blk_term(hblk);
  if ((ni <= int64_t{0}) ||
    al_is_null(term) ||
    (!(al_equal(al_str(xa_air_term_op(term)), "br"))) ||
    (!(xa_list_len(xa_air_term_args(term)) == int64_t{3}))) {
    return nullptr;
  } else {
    const auto last = al_vec_ref(insts, al_fx_sub(ni, int64_t{1}));
    const auto lop = al_str(xa_air_inst_op(last));
    const auto largs = xa_air_inst_args(last);
    const auto ldsts = xa_air_inst_dsts(last);
    const auto targs = xa_air_term_args(term);
    if (!((al_equal(lop, "l.ge") || al_equal(lop, "l.lt")) &&
      al_is_pair(ldsts) &&
      (xa_list_len(largs) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, targs)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, targs)), xa_air_v_dst_name(al_head(ldsts))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, largs)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, largs)), al_sym("var")))) {
      return nullptr;
    } else {
      const auto bref = al_if(al_equal(lop, "l.ge"), [&]() { return al_nth(int64_t{2}, targs); }, [&]() { return al_nth(int64_t{1}, targs); });
      const auto bid = al_if(al_eq(xa_air_v_op_tag(bref), al_sym("blk-ref")), [&]() { return al_get(blkidx, xa_air_v_op_arg1(bref)); }, [&]() { return nullptr; });
      if (al_is_int(bid)) {
        return al_list(
          xa_air_v_op_arg1(al_nth(int64_t{0}, largs)),
          bid,
          xa_air_v_op_arg1(al_nth(int64_t{1}, largs))
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Fold `(l.sar (l.add x 8*k) 3)` in merged BCE fast loops whose dispatch verified `lim + c > lim`.
// local
[[nodiscard]] AlVal xa_word_l_bce_sar_loop(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto valtbl, auto vb_m, auto gt_m, auto in_cnt, auto bm, auto chg) {
  if (b >= nb) {
    return al_cons(bm, chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    if ((!al_is_null(term)) &&
      al_equal(al_str(xa_air_term_op(term)), "br") &&
      (xa_list_len(targs) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, targs)), al_sym("var")) &&
      al_has(gt_m, xa_air_v_op_arg1(al_nth(int64_t{0}, targs))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, targs)), al_sym("blk-ref")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, targs)), al_sym("blk-ref"))) {
      const auto gc = al_get(gt_m, xa_air_v_op_arg1(al_nth(int64_t{0}, targs)));
      const auto hnm = xa_air_v_op_arg1(al_nth(int64_t{1}, targs));
      const auto hid = al_get(blkidx, hnm);
      const auto hblk = [&]() -> AlVal {
        if (al_is_int(hid) &&
          (!(hid == b)) &&
          (!(al_equal(hnm, xa_air_v_op_arg1(al_nth(int64_t{2}, targs))))) &&
          al_equal(al_get(in_cnt, hid), int64_t{2})) {
          return al_vec_ref(blocks, hid);
        } else {
          return nullptr;
        }
      }();
      const auto hm = al_if(al_is_null(hblk), [&]() { return nullptr; }, [&]() { return xa_word_l_bce_hdr_match(hblk, blkidx); });
      const auto bid = al_if(al_is_pair(hm), [&]() { return al_nth(int64_t{1}, hm); }, [&]() { return nullptr; });
      const auto bblk = [&]() -> AlVal {
        if (al_is_int(bid) &&
          (!(bid == b)) &&
          (!(bid == hid)) &&
          al_equal(al_get(in_cnt, bid), int64_t{1})) {
          return al_vec_ref(blocks, bid);
        } else {
          return nullptr;
        }
      }();
      const auto bt = al_if(al_is_null(bblk), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(bblk); });
      const auto bref = [&]() -> AlVal {
        if ((!al_is_null(bt)) &&
          al_equal(al_str(xa_air_term_op(bt)), "jump") &&
          al_is_pair(xa_air_term_args(bt)) &&
          al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(bt))), al_sym("blk-ref")) &&
          al_equal(xa_air_v_op_arg1(al_head(xa_air_term_args(bt))), hnm)) {
          return al_head(xa_air_term_args(bt));
        } else {
          return nullptr;
        }
      }();
      const auto lim_ok = al_and(
        (!al_is_null(bref)),
        [&]() -> AlVal {
          return xa_word_l_bce_lim_eq_p(
            al_nth(int64_t{2}, hm),
            al_head(gc),
            vb_m,
            hblk,
            xa_air_v_op_arg2(al_nth(int64_t{1}, targs)),
            xa_air_v_op_arg2(bref),
            valtbl,
            blocks
          );
        }
      );
      if (!al_truthy(lim_ok)) {
        return xa_word_l_bce_sar_loop(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          blkidx,
          valtbl,
          vb_m,
          gt_m,
          in_cnt,
          bm,
          chg
        );
      } else {
        const auto bi = xa_air_blk_insts(bblk);
        const auto r = xa_word_l_fold_sar_insts(
          bi,
          int64_t{0},
          al_len(bi),
          al_nth(int64_t{0}, hm),
          al_tail(gc),
          nullptr,
          AlMap{},
          nullptr,
          nullptr
        );
        if (al_truthy(al_nth(int64_t{3}, r))) {
          return xa_word_l_bce_sar_loop(
            blocks,
            al_fx_add(b, int64_t{1}),
            nb,
            blkidx,
            valtbl,
            vb_m,
            gt_m,
            in_cnt,
            al_put(bm, bid, xa_air_mk_blk(
              xa_air_blk_id(bblk),
              xa_air_blk_name(bblk),
              xa_air_blk_params(bblk),
              al_nth(int64_t{0}, r),
              bt,
              xa_air_blk_attrs(bblk)
            )),
            true
          );
        } else {
          return xa_word_l_bce_sar_loop(
            blocks,
            al_fx_add(b, int64_t{1}),
            nb,
            blkidx,
            valtbl,
            vb_m,
            gt_m,
            in_cnt,
            bm,
            chg
          );
        }
      }
    } else {
      return xa_word_l_bce_sar_loop(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        valtbl,
        vb_m,
        gt_m,
        in_cnt,
        bm,
        chg
      );
    }
  }
}

/// Post-BCE sar-offset fold: runs after `fn-core` merges BCE clone blocks so all `l.val.bits i` are deduplicated.
[[nodiscard]] AlVal xa_word_l_bce_sar_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto blkidx = xa_air_fn_blkidx(fn);
  const auto sc = xa_word_l_bce_scan_blks(
    blocks,
    int64_t{0},
    nb,
    blkidx,
    AlMap{},
    AlMap{},
    AlMap{},
    al_put(AlMap{}, int64_t{0}, int64_t{1})
  );
  if (al_len(al_nth(int64_t{1}, sc)) == int64_t{0}) {
    return fn;
  } else {
    const auto r = xa_word_l_bce_sar_loop(
      blocks,
      int64_t{0},
      nb,
      blkidx,
      xa_air_fn_valtbl(fn),
      al_nth(int64_t{0}, sc),
      al_nth(int64_t{1}, sc),
      al_nth(int64_t{2}, sc),
      AlMap{},
      nullptr
    );
    if (al_truthy(al_tail(r))) {
      return xa_air_opt_rebuild_fn(
        fn,
        xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, al_head(r), nullptr)
      );
    } else {
      return fn;
    }
  }
}

/// Post-loop-pass cleanup.
// local
[[nodiscard]] AlVal xa_word_loop_post_iter(auto fn, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto f1 = xa_air_opt_l_fn_core(fn);
    const auto f2 = xa_word_l_unroll_sar_fn(f1);
    if (al_eq(f1, fn) && al_eq(f2, f1)) {
      return f2;
    } else {
      return xa_word_loop_post_iter(f2, al_fx_sub(rem, int64_t{1}));
    }
  }
}

/// Strip `(range ...)` facts from non-entry unrolled copy block parameters (`j >= 1`) so single-pred CFG.
// local
[[nodiscard]] AlVal xa_word_loop_strip_range_facts(auto fs, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(fs)) && al_equal(al_str(al_head(al_head(fs))), "range")) {
    return xa_word_loop_strip_range_facts(al_tail(fs), acc);
  } else {
    return xa_word_loop_strip_range_facts(al_tail(fs), al_cons(al_head(fs), acc));
  }
}

/// Apply `xa-word-loop-strip-range-facts` across every parameter in list `ps`.
[[nodiscard]] AlVal xa_word_loop_strip_range_params(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto fs = xa_air_v_param_facts(p);
    const auto nfs = al_if(al_is_null(fs), [&]() { return nullptr; }, [&]() { return xa_word_loop_strip_range_facts(fs, nullptr); });
    const auto np = al_if(al_is_null(nfs), [&]() { return al_list(xa_air_v_param_name(p), xa_air_v_param_type(p)); }, [&]() { return al_list(xa_air_v_param_name(p), xa_air_v_param_type(p), nfs); });
    return xa_word_loop_strip_range_params(al_tail(ps), al_cons(np, acc));
  }
}

/// Count occurrences of `(var vn)` across.
// local
[[nodiscard]] AlVal xa_word_loop_count_var_uses(std::vector<AlVal> insts, int64_t i, int64_t n, auto vn, int64_t cnt, int64_t last) {
  if (i >= n) {
    return al_cons(cnt, last);
  } else if (al_truthy(xa_word_l_ops_has_var_p(xa_air_inst_args(al_vec_ref(insts, i)), vn))) {
    return xa_word_loop_count_var_uses(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      vn,
      al_fx_add(cnt, int64_t{1}),
      i
    );
  } else {
    return xa_word_loop_count_var_uses(insts, al_fx_add(i, int64_t{1}), n, vn, cnt, last);
  }
}

/// Substitute `(var old-vn)` -> `(var new-vn)` in operand list `ops`.
// local
[[nodiscard]] AlVal xa_word_loop_subst_one(auto ops, auto old_vn, auto new_vn, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(ops);
    return xa_word_loop_subst_one(
      al_tail(ops),
      old_vn,
      new_vn,
      al_cons(al_if((al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_equal(xa_air_v_op_arg1(a), old_vn)), [&]() { return al_list(al_sym("var"), new_vn); }, [&]() { return a; }), acc)
    );
  }
}

/// Rebuild `insts[i..n)` inserting `(=)` immediately before index `k` and replacing `old-vn` at `k`.
// local
[[nodiscard]] AlVal xa_word_loop_insert_remat(std::vector<AlVal> insts, int64_t i, int64_t n, int64_t k, auto p, auto old_vn, auto rn, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(insts, i);
    if (i == k) {
      const auto ri = xa_air_mk_inst(
        al_list(al_list(rn, "i64")),
        "l.val.bits",
        al_list(al_list(al_sym("var"), p)),
        nullptr,
        nullptr,
        nullptr
      );
      const auto ni = xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        xa_air_inst_op(ins),
        xa_word_loop_subst_one(xa_air_inst_args(ins), old_vn, rn, nullptr),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      return xa_word_loop_insert_remat(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        k,
        p,
        old_vn,
        rn,
        al_cons(ni, al_cons(ri, acc))
      );
    } else {
      return xa_word_loop_insert_remat(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        k,
        p,
        old_vn,
        rn,
        al_cons(ins, acc)
      );
    }
  }
}

/// Follow a single-predecessor unconditional-jump chain from `cur` back to header `hnm` (up to `fuel` hops).
// local
[[nodiscard]] AlVal xa_word_loop_remat_chain(auto cur, auto blocks, auto blkidx, auto in_cnt, auto hnm, auto lx, int64_t tot, int64_t fuel) {
  if ((fuel <= int64_t{0}) || (!(al_equal(al_get(in_cnt, cur), int64_t{1})))) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, cur);
    const auto bi = xa_air_blk_insts(blk);
    const auto bni = al_len(bi);
    const auto ntot = al_fx_add(tot, bni);
    const auto bt = xa_air_blk_term(blk);
    const auto bref = [&]() -> AlVal {
      if ((!al_is_null(bt)) &&
        al_equal(al_str(xa_air_term_op(bt)), "jump") &&
        al_is_pair(xa_air_term_args(bt)) &&
        al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(bt))), al_sym("blk-ref"))) {
        return al_head(xa_air_term_args(bt));
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(bref)) {
      return nullptr;
    } else {
      const auto tnm = xa_air_v_op_arg1(bref);
      const auto u = xa_word_loop_count_var_uses(bi, int64_t{0}, bni, lx, int64_t{0}, int64_t{-1});
      const auto in_term = xa_word_l_ops_has_var_p(xa_air_v_op_arg2(bref), lx);
      if (al_truthy(in_term)) {
        return nullptr;
      } else if (al_equal(tnm, hnm)) {
        if ((ntot >= int64_t{10}) && (al_head(u) == int64_t{1})) {
          return al_list(cur, al_tail(u), ntot);
        } else {
          return nullptr;
        }
      } else if (al_head(u) > int64_t{0}) {
        return nullptr;
      } else {
        const auto nxt = al_get(blkidx, tnm);
        if (al_is_int(nxt) && (!(nxt == cur))) {
          return xa_word_loop_remat_chain(
            nxt,
            blocks,
            blkidx,
            in_cnt,
            hnm,
            lx,
            ntot,
            al_fx_sub(fuel, int64_t{1})
          );
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Rematerialize header `(l.val.bits fix_param)` at the bottom IV increment of long call-free unrolled loop chains.
// local
[[nodiscard]] AlVal xa_word_loop_remat_iv_loop(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto valtbl, auto in_cnt, auto bm, auto chg) {
  if (b >= nb) {
    return al_cons(bm, chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = al_len(insts);
    const auto term = xa_air_blk_term(blk);
    if ((ni >= int64_t{2}) &&
      (!al_is_null(term)) &&
      al_equal(al_str(xa_air_term_op(term)), "br") &&
      (xa_list_len(xa_air_term_args(term)) == int64_t{3})) {
      const auto i0 = al_at_c<0>(insts);
      const auto op0 = al_str(xa_air_inst_op(i0));
      const auto d0s = xa_air_inst_dsts(i0);
      const auto a0s = xa_air_inst_args(i0);
      const auto tref = al_nth(int64_t{1}, xa_air_term_args(term));
      const auto tbid = al_if(al_eq(xa_air_v_op_tag(tref), al_sym("blk-ref")), [&]() { return al_get(blkidx, xa_air_v_op_arg1(tref)); }, [&]() { return nullptr; });
      if (al_is_int(tbid) &&
        (!(tbid == b)) &&
        al_equal(op0, "l.val.bits") &&
        al_is_pair(d0s) &&
        al_is_null(al_tail(d0s)) &&
        al_is_pair(a0s) &&
        al_eq(xa_air_v_op_tag(al_head(a0s)), al_sym("var")) &&
        al_truthy(xa_air_opt_l_val_has_fix_p(al_head(a0s), valtbl, blocks))) {
        const auto lx = xa_air_v_dst_name(al_head(d0s));
        const auto pv = xa_air_v_op_arg1(al_head(a0s));
        const auto ch = xa_word_loop_remat_chain(
          tbid,
          blocks,
          blkidx,
          in_cnt,
          xa_air_blk_name(blk),
          lx,
          int64_t{0},
          int64_t{8}
        );
        if ((!al_is_null(ch)) && (!(al_has(bm, al_nth(int64_t{0}, ch))))) {
          const auto lbid = al_nth(int64_t{0}, ch);
          const auto lblk = al_vec_ref(blocks, lbid);
          const auto bi = xa_air_blk_insts(lblk);
          const auto rn = xa_air_opt_licm_fresh(lx, "_rm", int64_t{0}, valtbl, AlMap{});
          const auto nbi = xa_word_loop_insert_remat(
            bi,
            int64_t{0},
            al_len(bi),
            al_nth(int64_t{1}, ch),
            pv,
            lx,
            rn,
            nullptr
          );
          return xa_word_loop_remat_iv_loop(
            blocks,
            al_fx_add(b, int64_t{1}),
            nb,
            blkidx,
            valtbl,
            in_cnt,
            al_put(bm, lbid, xa_air_mk_blk(
              xa_air_blk_id(lblk),
              xa_air_blk_name(lblk),
              xa_air_blk_params(lblk),
              nbi,
              xa_air_blk_term(lblk),
              xa_air_blk_attrs(lblk)
            )),
            true
          );
        } else {
          return xa_word_loop_remat_iv_loop(
            blocks,
            al_fx_add(b, int64_t{1}),
            nb,
            blkidx,
            valtbl,
            in_cnt,
            bm,
            chg
          );
        }
      } else {
        return xa_word_loop_remat_iv_loop(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          blkidx,
          valtbl,
          in_cnt,
          bm,
          chg
        );
      }
    } else {
      return xa_word_loop_remat_iv_loop(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        valtbl,
        in_cnt,
        bm,
        chg
      );
    }
  }
}

/// Function-level driver rematerializing header `(l.val.bits fix_param)` at unrolled loop latches.
// local
[[nodiscard]] AlVal xa_word_loop_remat_iv_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto blkidx = xa_air_fn_blkidx(fn);
  const auto sc = xa_word_l_unroll_scan_lm(
    blocks,
    int64_t{0},
    nb,
    blkidx,
    AlMap{},
    al_put(AlMap{}, int64_t{0}, int64_t{1})
  );
  const auto r = xa_word_loop_remat_iv_loop(
    blocks,
    int64_t{0},
    nb,
    blkidx,
    xa_air_fn_valtbl(fn),
    al_tail(sc),
    AlMap{},
    nullptr
  );
  if (al_truthy(al_tail(r))) {
    return xa_air_opt_rebuild_fn(
      fn,
      xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, al_head(r), nullptr)
    );
  } else {
    return fn;
  }
}

/// Collect distinct non-imm32 `imm-i` constants across.
// local
[[nodiscard]] AlVal xa_word_loop_imm64_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto cm) {
  if (i >= n) {
    return cm;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto args = xa_air_inst_args(ins);
    const auto cm1 = [&]() -> AlVal {
      if (al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
        al_truthy([&]() -> AlVal {
          const auto c = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
          return (al_is_int(c) && (!al_is_f64(c)) && (!al_truthy(xa_air_opt_kb_imm32_p(c))));
        }())) {
        return al_put(cm, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, args))), true);
      } else {
        return cm;
      }
    }();
    return xa_word_loop_imm64_insts(insts, al_fx_add(i, int64_t{1}), n, cm1);
  }
}

/// Collect single-predecessor unrolled chain block IDs starting at `cur` ending at backedge to `hnm`, plus distinct imm64s.
// local
[[nodiscard]] AlVal xa_word_loop_pair_chain(auto cur, auto blocks, auto blkidx, auto in_cnt, auto hnm, auto acc, auto cm, int64_t fuel) {
  if ((fuel <= int64_t{0}) || (!(al_equal(al_get(in_cnt, cur), int64_t{1})))) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, cur);
    const auto bi = xa_air_blk_insts(blk);
    const auto cm1 = xa_word_loop_imm64_insts(bi, int64_t{0}, al_len(bi), cm);
    const auto acc1 = al_cons(cur, acc);
    const auto bt = xa_air_blk_term(blk);
    const auto bref = [&]() -> AlVal {
      if ((!al_is_null(bt)) &&
        al_equal(al_str(xa_air_term_op(bt)), "jump") &&
        al_is_pair(xa_air_term_args(bt)) &&
        al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(bt))), al_sym("blk-ref"))) {
        return al_head(xa_air_term_args(bt));
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(bref)) {
      return nullptr;
    } else {
      const auto tnm = xa_air_v_op_arg1(bref);
      if (al_equal(tnm, hnm)) {
        return al_cons(al_reverse(acc1), cm1);
      } else {
        const auto nxt = al_get(blkidx, tnm);
        if (al_is_int(nxt) && (!(nxt == cur))) {
          return xa_word_loop_pair_chain(
            nxt,
            blocks,
            blkidx,
            in_cnt,
            hnm,
            acc1,
            cm1,
            al_fx_sub(fuel, int64_t{1})
          );
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Pair consecutive 64-bit constant stride additions `a1 = a0 + K; a2 = a1 + K` into `a2 = a0 + 2*K` across.
// local
[[nodiscard]] AlVal xa_word_loop_pair_add_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto ak_m, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }),
      ak_m,
      chg
    );
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    if (al_equal(op, "l.add") &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "i64") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
      const auto dn = xa_air_v_dst_name(al_head(ds));
      const auto sn = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      if ((!al_is_int(k)) || al_is_f64(k) || al_truthy(xa_air_opt_kb_imm32_p(k))) {
        return xa_word_loop_pair_add_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          ak_m,
          al_cons(ins, acc),
          chg
        );
      } else {
        const auto prev = al_get(ak_m, sn);
        if (al_is_pair(prev) && (al_tail(prev) == k)) {
          const auto s0 = (k + k);
          const auto k2 = [&]() -> AlVal {
            if (s0 < int64_t{-9223372036854775807LL-1}) {
              return (s0 + al_big_int("18446744073709551616"));
            } else if (s0 > int64_t{9223372036854775807LL}) {
              return (s0 - al_big_int("18446744073709551616"));
            } else {
              return s0;
            }
          }();
          const auto nins = xa_air_mk_inst(
            ds,
            "l.add",
            al_list(al_list(al_sym("var"), al_head(prev)), al_list(al_sym("imm-i"), k2)),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
          );
          return xa_word_loop_pair_add_insts(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            ak_m,
            al_cons(nins, acc),
            true
          );
        } else {
          return xa_word_loop_pair_add_insts(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            al_put(ak_m, dn, al_cons(sn, k)),
            al_cons(ins, acc),
            chg
          );
        }
      }
    } else {
      return xa_word_loop_pair_add_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        ak_m,
        al_cons(ins, acc),
        chg
      );
    }
  }
}

/// Walk chain blocks `bids`, applying 2-step `add K` pairing across consecutive unrolled copies.
// local
[[nodiscard]] AlVal xa_word_loop_pair_add_blks(auto bids, auto blocks, auto ak_m, auto bm, auto chg) {
  if (al_is_null(bids)) {
    return al_cons(bm, chg);
  } else {
    const auto bid = al_head(bids);
    const auto blk = al_vec_ref(blocks, bid);
    const auto bi = xa_air_blk_insts(blk);
    const auto r = xa_word_loop_pair_add_insts(bi, int64_t{0}, al_len(bi), ak_m, nullptr, nullptr);
    const auto nbm = [&]() -> AlVal {
      if (al_truthy(al_nth(int64_t{2}, r))) {
        return al_put(bm, bid, xa_air_mk_blk(
          xa_air_blk_id(blk),
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_nth(int64_t{0}, r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        ));
      } else {
        return bm;
      }
    }();
    return xa_word_loop_pair_add_blks(
      al_tail(bids),
      blocks,
      al_nth(int64_t{1}, r),
      nbm,
      al_or(chg, [&]() -> AlVal { return al_nth(int64_t{2}, r); })
    );
  }
}

/// Apply 2-step `add K` pairing across unrolled loop chains that hold <= 2 distinct non-imm32 constants (no register spill).
// local
[[nodiscard]] AlVal xa_word_loop_pair_add_loop(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto in_cnt, auto bm, auto chg) {
  if (b >= nb) {
    return al_cons(bm, chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    if ((!al_is_null(term)) &&
      al_equal(al_str(xa_air_term_op(term)), "br") &&
      (xa_list_len(xa_air_term_args(term)) == int64_t{3})) {
      const auto tref = al_nth(int64_t{1}, xa_air_term_args(term));
      const auto tbid = al_if(al_eq(xa_air_v_op_tag(tref), al_sym("blk-ref")), [&]() { return al_get(blkidx, xa_air_v_op_arg1(tref)); }, [&]() { return nullptr; });
      const auto ch = [&]() -> AlVal {
        if (al_is_int(tbid) && (!(tbid == b))) {
          return xa_word_loop_pair_chain(
            tbid,
            blocks,
            blkidx,
            in_cnt,
            xa_air_blk_name(blk),
            nullptr,
            AlMap{},
            int64_t{8}
          );
        } else {
          return nullptr;
        }
      }();
      if (al_is_pair(ch) &&
        (xa_list_len(al_head(ch)) >= int64_t{2}) &&
        (al_len(al_tail(ch)) <= int64_t{2})) {
        const auto pr = xa_word_loop_pair_add_blks(al_head(ch), blocks, AlMap{}, bm, chg);
        return xa_word_loop_pair_add_loop(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          blkidx,
          in_cnt,
          al_head(pr),
          al_tail(pr)
        );
      } else {
        return xa_word_loop_pair_add_loop(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          blkidx,
          in_cnt,
          bm,
          chg
        );
      }
    } else {
      return xa_word_loop_pair_add_loop(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        in_cnt,
        bm,
        chg
      );
    }
  }
}

/// Function-level driver pairing consecutive 64-bit constant stride additions across unrolled loop chains.
// local
[[nodiscard]] AlVal xa_word_loop_pair_add_k_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto blkidx = xa_air_fn_blkidx(fn);
  const auto sc = xa_word_l_unroll_scan_lm(
    blocks,
    int64_t{0},
    nb,
    blkidx,
    AlMap{},
    al_put(AlMap{}, int64_t{0}, int64_t{1})
  );
  const auto r = xa_word_loop_pair_add_loop(
    blocks,
    int64_t{0},
    nb,
    blkidx,
    al_tail(sc),
    AlMap{},
    nullptr
  );
  if (al_truthy(al_tail(r))) {
    return xa_air_opt_rebuild_fn(
      fn,
      xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, al_head(r), nullptr)
    );
  } else {
    return fn;
  }
}

/// Collect constant tagged fixnum definitions (`l.fix.word (i c0)` or `h.const (i k)`) into map `vname -> raw_bits`.
// local
[[nodiscard]] AlVal xa_word_ziv_fix_consts_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto m1 = [&]() -> AlVal {
      if (al_equal(op, "l.fix.word") &&
        al_is_pair(ds) &&
        al_is_null(al_tail(ds)) &&
        al_is_pair(as) &&
        al_is_null(al_tail(as)) &&
        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-i"))) {
        const auto c = xa_air_v_op_arg1(al_head(as));
        if (al_is_int(c) &&
          (!al_is_f64(c)) &&
          (c >= int64_t{0}) &&
          (c <= int64_t{1152921504606846968LL}) &&
          ((c & int64_t{7}) == int64_t{0})) {
          return al_put(m, xa_air_v_dst_name(al_head(ds)), c);
        } else {
          return m;
        }
      } else if (al_equal(op, "h.const") &&
        al_is_pair(ds) &&
        al_is_null(al_tail(ds)) &&
        al_is_pair(as) &&
        al_is_null(al_tail(as)) &&
        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-i"))) {
        const auto k = xa_air_v_op_arg1(al_head(as));
        if (al_is_int(k) &&
          (!al_is_f64(k)) &&
          (k >= int64_t{0}) &&
          (k <= int64_t{144115188075855871LL})) {
          return al_put(m, xa_air_v_dst_name(al_head(ds)), al_fx_mul(k, int64_t{8}));
        } else {
          return m;
        }
      } else {
        return m;
      }
    }();
    return xa_word_ziv_fix_consts_insts(insts, al_fx_add(i, int64_t{1}), n, m1);
  }
}

/// Collect constant non-negative fixnum definitions across all blocks `b..nb-1`.
// local
[[nodiscard]] AlVal xa_word_ziv_fix_consts(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto bi = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_word_ziv_fix_consts(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_word_ziv_fix_consts_insts(bi, int64_t{0}, al_len(bi), m)
    );
  }
}

/// True when any operand in `ops` (including `blk-ref` and `sw-arm` argument lists) references a var in `ban-m`.
// local
[[nodiscard]] AlVal xa_word_ziv_ops_ref_p(auto ops, auto ban_m) {
  if (al_is_null(ops)) {
    return nullptr;
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("var")) && al_has(ban_m, xa_air_v_op_arg1(op))) {
      return true;
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_word_ziv_ops_ref_p(xa_append_fast(xa_air_v_op_arg2(op), al_tail(ops)), ban_m);
    } else if (al_eq(tg, al_sym("sw-arm")) && al_is_pair(al_tail(op)) && al_is_pair(al_tail(al_tail(op)))) {
      return xa_word_ziv_ops_ref_p(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), ban_m);
    } else {
      return xa_word_ziv_ops_ref_p(al_tail(ops), ban_m);
    }
  }
}

/// True when any block in `blocks` outside `skip-m` mentions any var in `ban-m`.
// local
[[nodiscard]] AlVal xa_word_ziv_other_ref_p(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto skip_m, auto ban_m) {
  if (b >= nb) {
    return nullptr;
  } else if (al_has(skip_m, b)) {
    return xa_word_ziv_other_ref_p(blocks, al_fx_add(b, int64_t{1}), nb, skip_m, ban_m);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto bi = xa_air_blk_insts(blk);
    const auto ni = al_len(bi);
    const auto bt = xa_air_blk_term(blk);
    if (al_truthy(xa_word_ziv_insts_ref_p(bi, int64_t{0}, ni, ban_m)) ||
      ((!al_is_null(bt)) && al_truthy(xa_word_ziv_ops_ref_p(xa_air_term_args(bt), ban_m)))) {
      return true;
    } else {
      return xa_word_ziv_other_ref_p(blocks, al_fx_add(b, int64_t{1}), nb, skip_m, ban_m);
    }
  }
}

/// True when any instruction.
// local
[[nodiscard]] AlVal xa_word_ziv_insts_ref_p(std::vector<AlVal> insts, int64_t i, int64_t n, auto ban_m) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_word_ziv_ops_ref_p(xa_air_inst_args(al_vec_ref(insts, i)), ban_m))) {
    return true;
  } else {
    return xa_word_ziv_insts_ref_p(insts, al_fx_add(i, int64_t{1}), n, ban_m);
  }
}

/// Locate and extract the pure IV increment sequence `(val.bits i_p)? + (l.add ib step) + (l.fix.word ib_next)`.
// local
[[nodiscard]] AlVal xa_word_ziv_split_latch(std::vector<AlVal> insts, int64_t i, int64_t n, auto ip, auto ib, auto inext, auto rem_v, auto add_v, auto step, auto seen_fix, auto oth, auto ivs) {
  if (i >= n) {
    if (al_truthy(seen_fix) &&
      al_is_int(step) &&
      (step > int64_t{0}) &&
      (!al_is_null(add_v)) &&
      al_is_pair(ivs)) {
      const auto ban = al_put(al_put(al_put(al_put(al_if(al_is_null(rem_v), [&]() { return AlMap{}; }, [&]() { return al_put(AlMap{}, rem_v, true); }), ip, true), ib, true), add_v, true), inext, true);
      const auto ov = xa_air_list_to_vec(al_reverse(oth));
      if (al_truthy(xa_word_ziv_insts_ref_p(ov, int64_t{0}, al_len(ov), ban))) {
        return nullptr;
      } else {
        return al_list(ov, al_reverse(ivs), step, ban);
      }
    } else {
      return nullptr;
    }
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto dn = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    if (al_equal(op, "l.val.bits") &&
      (!al_is_null(dn)) &&
      al_is_null(rem_v) &&
      al_is_pair(as) &&
      al_is_null(al_tail(as)) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_head(as)), ip)) {
      return xa_word_ziv_split_latch(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        ip,
        ib,
        inext,
        dn,
        add_v,
        step,
        seen_fix,
        oth,
        al_cons(ins, ivs)
      );
    } else if (al_equal(op, "l.add") &&
      (!al_is_null(dn)) &&
      al_is_null(add_v) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      (al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), ib) ||
        ((!al_is_null(rem_v)) && al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), rem_v))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
      const auto st = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      if (al_is_int(st) &&
        (!al_is_f64(st)) &&
        (st >= int64_t{8}) &&
        (st <= int64_t{1048576}) &&
        ((st & int64_t{7}) == int64_t{0})) {
        return xa_word_ziv_split_latch(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          ip,
          ib,
          inext,
          rem_v,
          dn,
          st,
          seen_fix,
          oth,
          al_cons(ins, ivs)
        );
      } else {
        return nullptr;
      }
    } else if ((!al_truthy(seen_fix)) &&
      al_equal(op, "l.fix.word") &&
      al_equal(dn, inext) &&
      (!al_is_null(add_v)) &&
      al_is_pair(as) &&
      al_is_null(al_tail(as)) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_head(as)), add_v) &&
      al_truthy(xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(ins), "tag0"))) {
      return xa_word_ziv_split_latch(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        ip,
        ib,
        inext,
        rem_v,
        add_v,
        step,
        true,
        oth,
        al_cons(ins, ivs)
      );
    } else {
      return xa_word_ziv_split_latch(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        ip,
        ib,
        inext,
        rem_v,
        add_v,
        step,
        seen_fix,
        al_cons(ins, oth),
        ivs
      );
    }
  }
}

/// Find the index of parameter `nm` in `params`, or -1.
// local
[[nodiscard]] AlVal xa_word_ziv_param_idx(auto params, auto nm, int64_t idx) {
  if (al_is_null(params)) {
    return int64_t{-1};
  } else if (al_equal(xa_air_v_param_name(al_head(params)), nm)) {
    return idx;
  } else {
    return xa_word_ziv_param_idx(al_tail(params), nm, al_fx_add(idx, int64_t{1}));
  }
}

/// Replace element `idx` in list `xs` with `val`.
// local
[[nodiscard]] AlVal xa_word_ziv_list_set(auto xs, int64_t idx, auto val, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (idx == int64_t{0}) {
    return xa_rev_prepend(acc, al_cons(val, al_tail(xs)));
  } else {
    return xa_word_ziv_list_set(
      al_tail(xs),
      al_fx_sub(idx, int64_t{1}),
      val,
      al_cons(al_head(xs), acc)
    );
  }
}

/// Replace every `(var old)` in `ops` with `(var new)`.
// local
[[nodiscard]] AlVal xa_word_ziv_subst_ops(auto ops, auto old, auto new_, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto o = al_head(ops);
    return xa_word_ziv_subst_ops(
      al_tail(ops),
      old,
      new_,
      al_cons(al_if((al_eq(xa_air_v_op_tag(o), al_sym("var")) && al_equal(xa_air_v_op_arg1(o), old)), [&]() { return al_list(al_sym("var"), new_); }, [&]() { return o; }), acc)
    );
  }
}

/// Retain only the `"fix"` fact from fact list `fs` (dropping stale `(range ...)`, `"nonzero"`, etc.).
// local
[[nodiscard]] AlVal xa_word_ziv_keep_fix_facts(auto fs, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else if ((!al_is_pair(al_head(fs))) && al_equal(al_str(al_head(fs)), "fix")) {
    return xa_word_ziv_keep_fix_facts(al_tail(fs), al_cons(al_head(fs), acc));
  } else {
    return xa_word_ziv_keep_fix_facts(al_tail(fs), acc);
  }
}

/// Replace parameter `pidx` facts with `"fix"`-only facts, leaving all other parameters unchanged.
// local
[[nodiscard]] AlVal xa_word_ziv_strip_param_range(auto params, int64_t pidx, auto acc) {
  if (al_is_null(params)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(params);
    const auto np = [&]() -> AlVal {
      if (pidx == int64_t{0}) {
        const auto nfs = xa_word_ziv_keep_fix_facts(xa_air_v_param_facts(p), nullptr);
        if (al_is_null(nfs)) {
          return al_list(xa_air_v_param_name(p), xa_air_v_param_type(p));
        } else {
          return al_list(xa_air_v_param_name(p), xa_air_v_param_type(p), nfs);
        }
      } else {
        return p;
      }
    }();
    return xa_word_ziv_strip_param_range(
      al_tail(params),
      al_fx_sub(pidx, int64_t{1}),
      al_cons(np, acc)
    );
  }
}

/// Clear stale value facts on shifted IV instructions in `xs`.
// local
[[nodiscard]] AlVal xa_word_ziv_strip_insts_facts(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    return xa_word_ziv_strip_insts_facts(
      al_tail(xs),
      al_cons(xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        xa_air_inst_op(ins),
        xa_air_inst_args(ins),
        nullptr,
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      ), acc)
    );
  }
}

/// Find the unique non-latch preheader block `pbid` jumping directly to `hnm` (returns `pbid` or -1).
// local
[[nodiscard]] AlVal xa_word_ziv_find_pre(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto hnm, auto lbid, auto found) {
  if (b >= nb) {
    return found;
  } else if (b == lbid) {
    return xa_word_ziv_find_pre(blocks, al_fx_add(b, int64_t{1}), nb, hnm, lbid, found);
  } else {
    const auto bt = xa_air_blk_term(al_vec_ref(blocks, b));
    const auto hit = ((!al_is_null(bt)) &&
      al_equal(al_str(xa_air_term_op(bt)), "jump") &&
      al_is_pair(xa_air_term_args(bt)) &&
      al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(bt))), al_sym("blk-ref")) &&
      al_equal(xa_air_v_op_arg1(al_head(xa_air_term_args(bt))), hnm));
    if (al_truthy(hit)) {
      if (found >= int64_t{0}) {
        return int64_t{-1};
      } else {
        return xa_word_ziv_find_pre(blocks, al_fx_add(b, int64_t{1}), nb, hnm, lbid, b);
      }
    } else {
      return xa_word_ziv_find_pre(blocks, al_fx_add(b, int64_t{1}), nb, hnm, lbid, found);
    }
  }
}

/// Last element of a non-empty list.
// local
[[nodiscard]] AlVal xa_word_ziv_last(auto xs) {
  if (al_is_null(al_tail(xs))) {
    return al_head(xs);
  } else {
    return xa_word_ziv_last(al_tail(xs));
  }
}

/// Convert vector slice.
// local
[[nodiscard]] AlVal xa_word_ziv_v2l(std::vector<AlVal> v, int64_t i, int64_t n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_word_ziv_v2l(v, al_fx_add(i, int64_t{1}), n, al_cons(al_vec_ref(v, i), acc));
  }
}

/// Build the transformed preheader, header, latch, and optional exit trampoline for a matched zero-IV loop.
// local
[[nodiscard]] AlVal xa_word_loop_zero_iv_build([[maybe_unused]] auto blocks, auto nb, auto hbid, auto pbid, auto lbid, auto hblk, auto pblk, auto lblk, auto ip, auto pidx, auto c0, auto lim, auto d1, auto i0, auto i1, auto ta, auto tref, auto fref, auto pargs, auto sp, auto valtbl, auto blkidx, auto bm, auto extra, auto used) {
  const auto sfx = al_cat("_", al_str(hbid));
  const auto hnm = xa_air_blk_name(hblk);
  const auto ht = xa_air_blk_term(hblk);
  const auto pt = xa_air_blk_term(pblk);
  const auto lt = xa_air_blk_term(lblk);
  const auto vn = xa_air_opt_licm_fresh("_ziv_v", sfx, int64_t{0}, valtbl, used);
  const auto u1 = al_put(used, vn, true);
  const auto v_ins = xa_air_mk_inst(
    al_list(al_list(vn, "val")),
    "l.fix.word",
    al_list(al_list(al_sym("imm-i"), al_fx_sub(c0, lim))),
    nullptr,
    nullptr,
    al_list(al_list("tag0", true))
  );
  const auto pi = xa_air_blk_insts(pblk);
  const auto npi = xa_air_list_to_vec(xa_append_fast(xa_word_ziv_v2l(pi, int64_t{0}, al_len(pi), nullptr), al_list(v_ins)));
  const auto npt = xa_air_mk_term(
    "jump",
    al_list(
      al_list(
        al_sym("blk-ref"),
        hnm,
        xa_word_ziv_list_set(
          pargs,
          al_narrow<int64_t>(pidx),
          al_list(al_sym("var"), vn),
          nullptr
        )
      )
    ),
    xa_air_term_src(pt),
    xa_air_term_attrs(pt)
  );
  const auto npblk = xa_air_mk_blk(
    xa_air_blk_id(pblk),
    xa_air_blk_name(pblk),
    xa_air_blk_params(pblk),
    npi,
    npt,
    xa_air_blk_attrs(pblk)
  );
  const auto ib = xa_air_v_dst_name(al_head(xa_air_inst_dsts(i0)));
  const auto ni0 = xa_air_mk_inst(
    xa_air_inst_dsts(i0),
    xa_air_inst_op(i0),
    xa_air_inst_args(i0),
    nullptr,
    xa_air_inst_src(i0),
    xa_air_inst_attrs(i0)
  );
  const auto nhi = std::vector<AlVal>{
    ni0,
    xa_air_mk_inst(
      d1,
      "l.lt",
      al_list(al_list(al_sym("var"), ib), al_list(al_sym("imm-i"), int64_t{0})),
      nullptr,
      xa_air_inst_src(i1),
      xa_air_inst_attrs(i1)
    ),
  };
  const auto fargs = xa_air_v_op_arg2(fref);
  const auto need_ex = xa_word_ziv_ops_ref_p(fargs, al_put(AlMap{}, ip, true));
  const auto ex_nm = al_if(al_truthy(need_ex), [&]() { return xa_air_opt_licm_fresh("_ziv_ex", sfx, int64_t{0}, blkidx, u1); }, [&]() { return ""; });
  const auto u2 = al_if(al_truthy(need_ex), [&]() { return al_put(u1, ex_nm, true); }, [&]() { return u1; });
  const auto xb = al_if(al_truthy(need_ex), [&]() { return xa_air_opt_licm_fresh("_ziv_xb", sfx, int64_t{0}, valtbl, u2); }, [&]() { return ""; });
  const auto u3 = al_if(al_truthy(need_ex), [&]() { return al_put(u2, xb, true); }, [&]() { return u2; });
  const auto xr = al_if(al_truthy(need_ex), [&]() { return xa_air_opt_licm_fresh("_ziv_xr", sfx, int64_t{0}, valtbl, u3); }, [&]() { return ""; });
  const auto u4 = al_if(al_truthy(need_ex), [&]() { return al_put(u3, xr, true); }, [&]() { return u3; });
  const auto xv = al_if(al_truthy(need_ex), [&]() { return xa_air_opt_licm_fresh("_ziv_xv", sfx, int64_t{0}, valtbl, u4); }, [&]() { return ""; });
  const auto u5 = al_if(al_truthy(need_ex), [&]() { return al_put(u4, xv, true); }, [&]() { return u4; });
  const auto ex_blk = [&]() -> AlVal {
    if (al_truthy(need_ex)) {
      const auto ei0 = xa_air_mk_inst(
        al_list(al_list(xb, "i64")),
        "l.val.bits",
        al_list(al_list(al_sym("var"), ip)),
        nullptr,
        nullptr,
        nullptr
      );
      const auto ei1 = xa_air_mk_inst(
        al_list(al_list(xr, "i64")),
        "l.add",
        al_list(al_list(al_sym("var"), xb), al_list(al_sym("imm-i"), lim)),
        nullptr,
        nullptr,
        nullptr
      );
      const auto ei2 = xa_air_mk_inst(
        al_list(al_list(xv, "val")),
        "l.fix.word",
        al_list(al_list(al_sym("var"), xr)),
        nullptr,
        nullptr,
        al_list(al_list("tag0", true))
      );
      const auto et = xa_air_mk_term(
        "jump",
        al_list(
          al_list(
            al_sym("blk-ref"),
            xa_air_v_op_arg1(fref),
            xa_word_ziv_subst_ops(fargs, ip, xv, nullptr)
          )
        ),
        nullptr,
        nullptr
      );
      return xa_air_mk_blk(
        al_fx_add(nb, xa_list_len(extra)),
        ex_nm,
        nullptr,
        std::vector<AlVal>{ei0, ei1, ei2},
        et,
        al_list("cold")
      );
    } else {
      return nullptr;
    }
  }();
  const auto nht = [&]() -> AlVal {
    if (al_truthy(need_ex)) {
      return xa_air_mk_term(
        "br",
        al_list(al_nth(int64_t{0}, ta), tref, al_list(al_sym("blk-ref"), ex_nm, nullptr)),
        xa_air_term_src(ht),
        xa_air_term_attrs(ht)
      );
    } else {
      return ht;
    }
  }();
  const auto nhblk = xa_air_mk_blk(
    xa_air_blk_id(hblk),
    hnm,
    xa_word_ziv_strip_param_range(
      xa_air_blk_params(hblk),
      al_narrow<int64_t>(pidx),
      nullptr
    ),
    nhi,
    nht,
    xa_air_blk_attrs(hblk)
  );
  const auto ov = al_nth(int64_t{0}, sp);
  const auto nli = xa_air_list_to_vec(
    xa_append_fast(
      xa_word_ziv_v2l(ov, int64_t{0}, al_len(ov), nullptr),
      xa_word_ziv_strip_insts_facts(al_nth(int64_t{1}, sp), nullptr)
    )
  );
  const auto nlblk = xa_air_mk_blk(
    xa_air_blk_id(lblk),
    xa_air_blk_name(lblk),
    xa_air_blk_params(lblk),
    nli,
    lt,
    xa_air_blk_attrs(lblk)
  );
  const auto bm1 = al_put(al_put(al_put(bm, pbid, npblk), hbid, nhblk), lbid, nlblk);
  return al_list(
    bm1,
    al_if(al_is_null(ex_blk), [&]() { return extra; }, [&]() { return al_cons(ex_blk, extra); }),
    u5
  );
}

/// Shift pure trip-counter loop IVs.
// local
[[nodiscard]] AlVal xa_word_loop_zero_iv_try(std::vector<AlVal> blocks, int64_t nb, int64_t hbid, auto blkidx, auto valtbl, auto in_cnt, auto fconsts, auto bm, auto extra, auto used) {
  const auto hblk = al_vec_ref(blocks, hbid);
  const auto hnm = xa_air_blk_name(hblk);
  const auto hi = xa_air_blk_insts(hblk);
  const auto ht = xa_air_blk_term(hblk);
  if (!((hbid > int64_t{0}) &&
    al_equal(al_get(in_cnt, hbid), int64_t{2}) &&
    (al_len(hi) == int64_t{2}) &&
    (!al_is_null(ht)) &&
    al_equal(al_str(xa_air_term_op(ht)), "br") &&
    (xa_list_len(xa_air_term_args(ht)) == int64_t{3}))) {
    return nullptr;
  } else {
    const auto i0 = al_at_c<0>(hi);
    const auto i1 = al_at_c<1>(hi);
    const auto d0 = xa_air_inst_dsts(i0);
    const auto a0 = xa_air_inst_args(i0);
    const auto d1 = xa_air_inst_dsts(i1);
    const auto a1 = xa_air_inst_args(i1);
    const auto ta = xa_air_term_args(ht);
    const auto tref = al_nth(int64_t{1}, ta);
    const auto fref = al_nth(int64_t{2}, ta);
    if (!(al_equal(al_str(xa_air_inst_op(i0)), "l.val.bits") &&
      al_is_pair(d0) &&
      al_is_null(al_tail(d0)) &&
      al_is_pair(a0) &&
      al_is_null(al_tail(a0)) &&
      al_eq(xa_air_v_op_tag(al_head(a0)), al_sym("var")) &&
      al_equal(al_str(xa_air_inst_op(i1)), "l.lt") &&
      al_is_pair(d1) &&
      al_is_null(al_tail(d1)) &&
      (xa_list_len(a1) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a1)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a1)), xa_air_v_dst_name(al_head(d0))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1)), al_sym("imm-i")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ta)), xa_air_v_dst_name(al_head(d1))) &&
      al_eq(xa_air_v_op_tag(tref), al_sym("blk-ref")) &&
      al_is_null(xa_air_v_op_arg2(tref)) &&
      al_eq(xa_air_v_op_tag(fref), al_sym("blk-ref")))) {
      return nullptr;
    } else {
      const auto ip = xa_air_v_op_arg1(al_head(a0));
      const auto ib = xa_air_v_dst_name(al_head(d0));
      const auto lim = xa_air_v_op_arg1(al_nth(int64_t{1}, a1));
      const auto pidx = xa_word_ziv_param_idx(xa_air_blk_params(hblk), ip, int64_t{0});
      const auto tbid = al_get(blkidx, xa_air_v_op_arg1(tref));
      if (!(al_is_int(lim) &&
        (!al_is_f64(lim)) &&
        (lim >= int64_t{8}) &&
        (lim <= int64_t{1152921504606846968LL}) &&
        ((lim & int64_t{7}) == int64_t{0}) &&
        (pidx >= int64_t{0}) &&
        al_equal(al_str(xa_air_v_param_type(al_nth(pidx, xa_air_blk_params(hblk)))), "val") &&
        al_is_int(tbid) &&
        (!(tbid == hbid)))) {
        return nullptr;
      } else {
        const auto ch = xa_word_loop_pair_chain(tbid, blocks, blkidx, in_cnt, hnm, nullptr, AlMap{}, int64_t{8});
        if (al_is_null(ch) || al_is_null(al_head(ch))) {
          return nullptr;
        } else {
          const auto cids = al_head(ch);
          const auto lbid = xa_word_ziv_last(cids);
          const auto pbid = xa_word_ziv_find_pre(blocks, int64_t{0}, nb, hnm, lbid, int64_t{-1});
          if ((pbid < int64_t{0}) || al_has(bm, pbid) || al_has(bm, hbid) || al_has(bm, lbid)) {
            return nullptr;
          } else {
            const auto pblk = al_vec_ref(blocks, pbid);
            const auto pt = xa_air_blk_term(pblk);
            const auto pargs = xa_air_v_op_arg2(al_head(xa_air_term_args(pt)));
            const auto init_op = al_nth(pidx, pargs);
            const auto c0 = al_if(al_eq(xa_air_v_op_tag(init_op), al_sym("var")), [&]() { return al_get(fconsts, xa_air_v_op_arg1(init_op)); }, [&]() { return nullptr; });
            const auto lblk = al_vec_ref(blocks, lbid);
            const auto lt = xa_air_blk_term(lblk);
            const auto largs = xa_air_v_op_arg2(al_head(xa_air_term_args(lt)));
            const auto next_op = al_nth(pidx, largs);
            if (!(al_is_int(c0) && al_eq(xa_air_v_op_tag(next_op), al_sym("var")))) {
              return nullptr;
            } else {
              const auto inext = xa_air_v_op_arg1(next_op);
              const auto sp = xa_word_ziv_split_latch(
                xa_air_blk_insts(lblk),
                int64_t{0},
                al_len(xa_air_blk_insts(lblk)),
                ip,
                ib,
                inext,
                nullptr,
                nullptr,
                int64_t{0},
                nullptr,
                nullptr,
                nullptr
              );
              const auto skip_m = al_put(al_put(AlMap{}, hbid, true), lbid, true);
              if (al_is_null(sp) ||
                al_truthy(xa_word_ziv_other_ref_p(blocks, int64_t{0}, nb, skip_m, al_nth(int64_t{3}, sp))) ||
                al_truthy(xa_word_ziv_ops_ref_p(xa_air_v_op_arg2(fref), al_put(AlMap{}, ib, true))) ||
                al_truthy(xa_word_ziv_ops_ref_p(
                  xa_word_ziv_list_set(largs, pidx, al_list(al_sym("imm-i"), int64_t{0}), nullptr),
                  al_nth(int64_t{3}, sp)
                ))) {
                return nullptr;
              } else {
                return xa_word_loop_zero_iv_build(
                  blocks,
                  nb,
                  hbid,
                  pbid,
                  lbid,
                  hblk,
                  pblk,
                  lblk,
                  ip,
                  pidx,
                  c0,
                  lim,
                  d1,
                  i0,
                  i1,
                  ta,
                  tref,
                  fref,
                  pargs,
                  sp,
                  valtbl,
                  blkidx,
                  bm,
                  extra,
                  used
                );
              }
            }
          }
        }
      }
    }
  }
}

/// Scan blocks `b..nb-1`, shifting eligible pure counted-loop IVs to zero-based `rem = i - L`.
// local
[[nodiscard]] AlVal xa_word_loop_zero_iv_scan(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto valtbl, auto in_cnt, auto fconsts, auto bm, auto extra, auto used) {
  if (b >= nb) {
    return al_cons(bm, extra);
  } else {
    const auto r = xa_word_loop_zero_iv_try(
      blocks,
      nb,
      b,
      blkidx,
      valtbl,
      in_cnt,
      fconsts,
      bm,
      extra,
      used
    );
    if (al_is_null(r)) {
      return xa_word_loop_zero_iv_scan(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        valtbl,
        in_cnt,
        fconsts,
        bm,
        extra,
        used
      );
    } else {
      return xa_word_loop_zero_iv_scan(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        valtbl,
        in_cnt,
        fconsts,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r)
      );
    }
  }
}

/// Function-level driver applying zero-based trip-counter IV shifting across `fn`.
// local
[[nodiscard]] AlVal xa_word_loop_zero_iv_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto blkidx = xa_air_fn_blkidx(fn);
  const auto valtbl = xa_air_fn_valtbl(fn);
  const auto sc = xa_word_l_unroll_scan_lm(
    blocks,
    int64_t{0},
    nb,
    blkidx,
    AlMap{},
    al_put(AlMap{}, int64_t{0}, int64_t{1})
  );
  const auto fc = xa_word_ziv_fix_consts(blocks, int64_t{0}, nb, AlMap{});
  const auto r = xa_word_loop_zero_iv_scan(
    blocks,
    int64_t{0},
    nb,
    blkidx,
    valtbl,
    al_tail(sc),
    fc,
    AlMap{},
    nullptr,
    AlMap{}
  );
  if (al_len(al_head(r)) == int64_t{0}) {
    return fn;
  } else {
    const auto bl0 = xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, al_head(r), nullptr);
    const auto bl1 = [&]() -> AlVal {
      if (al_is_null(al_tail(r))) {
        return bl0;
      } else {
        return xa_air_list_to_vec(
          xa_append_fast(
            xa_word_ziv_v2l(bl0, int64_t{0}, al_len(bl0), nullptr),
            al_reverse(al_tail(r))
          )
        );
      }
    }();
    return xa_air_opt_rebuild_fn(fn, bl1);
  }
}

/// Public post-loop-pass cleanup driver called at the end of `xa-air-opt-loop-fn`, verified by `xa-air-opt-loop-fn-ok-p`.
[[nodiscard]] AlVal xa_word_loop_post_opt(auto fn) {
  const auto out = xa_word_loop_zero_iv_fn(xa_word_loop_remat_iv_fn(xa_air_opt_licm_fn(xa_word_loop_pair_add_k_fn(xa_word_loop_post_iter(fn, int64_t{4})))));
  if (al_truthy(xa_air_opt_loop_fn_ok_p(out))) {
    return out;
  } else {
    return fn;
  }
}

/// Helper for `xa-word-loop-post-selftest`: parse one single-function AIR-L module, run `fn-op`, and return printed IR.
// local
[[nodiscard]] AlVal xa_word_loop_st_run(auto src, auto use_bce) {
  const auto pr = xa_air_parse_str(src);
  if (!al_truthy(al_head(pr))) {
    return "";
  } else {
    const auto fn0 = al_head(xa_air_mod_funcs(al_tail(pr)));
    const auto out = al_if(al_truthy(use_bce), [&]() { return xa_word_l_bce_sar_fn(fn0); }, [&]() { return xa_word_loop_post_opt(fn0); });
    return xa_air_print_fn(out);
  }
}

/// Soundness self-test for zero-IV, unroll/BCE sar folding (`in-cnt[0] = 1`, `seen-fix`, `largs` ban) and `mv-exact`.
[[nodiscard]] AlVal xa_word_loop_post_selftest() {
  const auto z1 = xa_word_loop_st_run(
    "(air-module m (func f ((i val (fix)) (m i64)) -> (i64) (attrs (effects div) loop-opt)\n                  (block entry ((i val (fix)) (m i64)) (= (ib i64) (l.val.bits i)) (= (c b1) (l.lt ib (i 80))) (br c latch done))\n                  (block latch () (= (ib2 i64) (l.add ib (i 8))) (= (inext val) (l.fix.word ib2) (attr tag0 t))\n                    (= (m2 i64) (l.add m (i 1))) (jump entry inext m2))\n                  (block done () (= (c2 b1) (l.eq m (i 0))) (br c2 pre retblk))\n                  (block pre () (= (z val) (h.const (i 0)) (facts fix)) (jump entry z (i 1)))\n                  (block retblk () (ret m))))",
    nullptr
  );
  const auto z2 = xa_word_loop_st_run(
    "(air-module m (func f () -> (i64) (attrs (effects div) loop-opt)\n                  (block entry () (= (z val) (h.const (i 0)) (facts fix)) (jump hdr z (i 0)))\n                  (block hdr ((ip val (fix)) (k i64)) (= (ib i64) (l.val.bits ip)) (= (c b1) (l.lt ib (i 80))) (br c latch done))\n                  (block latch () (= (ib2 i64) (l.add ib (i 8))) (= (inext val) (l.fix.word ib2) (attr tag0 t)) (jump hdr inext ib2))\n                  (block done () (ret k))))",
    nullptr
  );
  const auto z3 = xa_word_loop_st_run(
    "(air-module m (func f () -> (i64) (attrs (effects div) loop-opt)\n                  (block entry () (= (z val) (h.const (i 0)) (facts fix)) (= (c1 val) (h.const (i 10)) (facts fix)) (jump hdr z (i 0)))\n                  (block hdr ((ip val (fix)) (k i64)) (= (ib i64) (l.val.bits ip)) (= (c b1) (l.lt ib (i 80))) (br c latch done))\n                  (block latch () (= (ib2 i64) (l.add ib (i 8))) (jump hdr c1 ib2))\n                  (block done () (ret k))))",
    nullptr
  );
  const auto zp = xa_word_loop_st_run(
    "(air-module m (func f () -> (i64) (attrs (effects div) loop-opt)\n                  (block entry () (= (z val) (h.const (i 0)) (facts fix)) (jump hdr z (i 1)))\n                  (block hdr ((ip val (fix)) (acc i64)) (= (ib i64) (l.val.bits ip)) (= (c b1) (l.lt ib (i 80))) (br c latch done))\n                  (block latch () (= (ib2 i64) (l.add ib (i 8))) (= (inext val) (l.fix.word ib2) (attr tag0 t))\n                    (= (acc2 i64) (l.add acc (i 13))) (jump hdr inext acc2))\n                  (block done () (ret acc))))",
    nullptr
  );
  const auto u1 = xa_word_loop_st_run(
    "(air-module m (func f ((lim i64) (x i64)) -> (i64) (attrs (effects div) loop-opt)\n                  (block entry ((lim i64) (x i64)) (= (lv i64) (l.sub lim (i 16))) (= (c b1) (l.lt x lv)) (br c body done))\n                  (block body () (= (i0 i64) (l.sar x (i 3))) (= (x16 i64) (l.add x (i 16))) (= (i1 i64) (l.sar x16 (i 3)))\n                    (= (d i64) (l.sub i1 i0)) (= (g b1) (l.lt lv lim)) (br g (entry lim d) (done2 d)))\n                  (block done () (ret (i 0))) (block done2 ((r i64)) (ret r))))",
    nullptr
  );
  const auto b1 = xa_word_loop_st_run(
    "(air-module m (func f ((lim i64) (x i64)) -> (i64) (attrs (effects div) loop-opt)\n                  (block entry ((lim i64) (x i64)) (= (c b1) (l.lt x lim)) (br c body done))\n                  (block body () (= (i0 i64) (l.sar x (i 3))) (= (x16 i64) (l.add x (i 16))) (= (i1 i64) (l.sar x16 (i 3)))\n                    (= (d i64) (l.sub i1 i0)) (jump entry lim d))\n                  (block done () (= (lc i64) (l.add lim (i 16))) (= (g b1) (l.gt lc lim)) (br g (entry lim x) retblk))\n                  (block retblk () (ret x))))",
    true
  );
  const auto mp = xa_air_parse_str("(air-module m\n                  (func g ((x val)) -> (val val) (attrs noinline (effects div))\n                    (block entry ((x val)) (= (c val) (h.const (i 1))) (ret x c)))\n                  (func mid ((x val)) -> (val val) (attrs (effects div))\n                    (block entry ((x val)) (= (k b1) (h.null? x)) (br k fast slow))\n                    (block fast () (= (c val) (h.const (i 2))) (ret x c))\n                    (block slow () (tailcall (sym g) x)))\n                  (func top ((x val)) -> (val) (attrs (effects div))\n                    (block entry ((x val)) (= ((a val) (b val)) (call (sym mid) x) (attr mv-exact t)) (ret b))))");
  const auto mo = al_if(al_truthy(al_head(mp)), [&]() { return xa_air_opt_h_mod(al_tail(mp)); }, [&]() { return al_cons(nullptr, nullptr); });
  const auto mt = al_if(al_truthy(al_head(mo)), [&]() { return xa_air_print_fn(al_nth(int64_t{2}, xa_air_mod_funcs(al_tail(mo)))); }, [&]() { return ""; });
  return ((al_string_find(z1, "(l.lt ib (i 80))", int64_t{0}) >= int64_t{0}) &&
    (al_string_find(z2, "(l.lt ib (i 80))", int64_t{0}) >= int64_t{0}) &&
    (al_string_find(z3, "(l.lt ib (i 80))", int64_t{0}) >= int64_t{0}) &&
    (al_string_find(zp, "(l.lt ib (i 0))", int64_t{0}) >= int64_t{0}) &&
    (al_string_find(u1, "(l.sar x16 (i 3))", int64_t{0}) >= int64_t{0}) &&
    (al_string_find(b1, "(l.sar x16 (i 3))", int64_t{0}) >= int64_t{0}) &&
    (al_string_find(mt, "(call (sym g)", int64_t{0}) >= int64_t{0}) &&
    (al_string_find(mt, "(attr mv-exact t)", int64_t{0}) >= int64_t{0}));
}

/// True when a static `f64` data payload represents exact IEEE-754 `+0.0` (never `-0.0` or non-zero).
// local
[[nodiscard]] AlVal xa_air_opt_h_f64_pos_zero_p(auto payload) {
  if (al_is_f64(payload)) {
    return ((payload == 0.0) && al_equal(al_str(payload), "0.0"));
  } else if (al_is_str(payload)) {
    return (al_equal(payload, "0.0") || al_equal(payload, "0") || al_equal(payload, "+0.0"));
  } else {
    return nullptr;
  }
}

/// Records extra static-data metadata (`literal-vecs` and exact `+0.0` `f64-zeros`) into `data-kinds`.
// local
[[nodiscard]] AlVal xa_air_opt_h_dk_extra(auto next, auto acc, auto name, auto kind, auto payload) {
  if (al_equal(kind, "vec") && al_is_vec(payload)) {
    const auto old = al_get(acc, al_sym("literal-vecs"));
    return al_put(next, al_sym("literal-vecs"), al_put(al_if(al_is_null(old), [&]() { return AlMap{}; }, [&]() { return old; }), name, payload));
  } else if (al_equal(kind, "f64") && al_truthy(xa_air_opt_h_f64_pos_zero_p(payload))) {
    const auto old = al_get(acc, al_sym("f64-zeros"));
    return al_put(next, al_sym("f64-zeros"), al_put(al_if(al_is_null(old), [&]() { return AlMap{}; }, [&]() { return old; }), name, true));
  } else {
    return next;
  }
}

/// Indexes static data kinds for cloning, boxed literal payloads, `+0.0` labels, and symbol escapes (`'data-esc`).
[[nodiscard]] AlVal xa_air_opt_h_inline_build_data_kinds(auto data_list, auto acc) {
  if (al_is_null(data_list)) {
    return acc;
  } else {
    const auto d = al_head(data_list);
    const auto name = al_str(al_nth(int64_t{0}, d));
    const auto kind = al_str(al_nth(int64_t{1}, d));
    const auto payload = al_nth(int64_t{2}, d);
    const auto acc0 = al_if(al_is_null(al_get(acc, al_sym("data-esc"))), [&]() { return al_put(acc, al_sym("data-esc"), xa_air_ipa2_scan_data(data_list, AlMap{})); }, [&]() { return acc; });
    const auto next = al_put(acc0, name, kind);
    return xa_air_opt_h_inline_build_data_kinds(
      al_tail(data_list),
      xa_air_opt_h_dk_extra(next, acc0, name, kind, payload)
    );
  }
}

/// Stamps `(attr f64-zero t)` onto `(h.const (data lbl))` instructions whose label is in `f0m`.
// local
[[nodiscard]] AlVal xa_air_opt_h_stamp_f0_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto f0m, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }), chg);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_inst_op(ins);
    const auto opstr = al_if(al_is_str(op), [&]() { return op; }, [&]() { return al_str(op); });
    const auto args = xa_air_inst_args(ins);
    const auto attrs = xa_air_inst_attrs(ins);
    const auto hit = (al_equal(opstr, "h.const") &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-data")) &&
      al_has(f0m, al_str(xa_air_v_op_arg1(al_head(args)))) &&
      (!(al_truthy(xa_air_v_has_attr_p(attrs, "f64-zero")))));
    const auto ins1 = [&]() -> AlVal {
      if (al_truthy(hit)) {
        return xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          op,
          args,
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          al_cons(al_list("f64-zero", true), attrs)
        );
      } else {
        return ins;
      }
    }();
    const auto nacc = [&]() -> AlVal {
      if (al_truthy(chg)) {
        return al_cons(ins1, acc);
      } else if (al_truthy(hit)) {
        return al_cons(ins1, xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr));
      } else {
        return nullptr;
      }
    }();
    return xa_air_opt_h_stamp_f0_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      f0m,
      nacc,
      al_or(chg, [&]() -> AlVal { return hit; })
    );
  }
}

/// Applies `xa-air-opt-h-stamp-f0-insts` across blocks `b..nb-1`, returning `(blocks . changed)`.
// local
[[nodiscard]] AlVal xa_air_opt_h_stamp_f0_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto f0m, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blocks; }), chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto r = xa_air_opt_h_stamp_f0_insts(insts, int64_t{0}, al_len(insts), f0m, nullptr, nullptr);
    const auto nblk = [&]() -> AlVal {
      if (al_truthy(al_tail(r))) {
        return xa_air_mk_blk(
          xa_air_blk_id(blk),
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_head(r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        );
      } else {
        return blk;
      }
    }();
    return xa_air_opt_h_stamp_f0_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      f0m,
      al_cons(nblk, acc),
      al_or(chg, [&]() -> AlVal { return al_tail(r); })
    );
  }
}

/// Stamps verified `+0.0` data attributes on `loop-opt` functions for branchless `fabs` shadow-box soundness.
// local
[[nodiscard]] AlVal xa_air_opt_h_stamp_f0_fns(auto funcs, auto orig, auto f0m, auto acc, auto chg) {
  if (al_is_null(funcs)) {
    if (al_truthy(chg)) {
      return al_reverse(acc);
    } else {
      return orig;
    }
  } else {
    const auto fn = al_head(funcs);
    const auto ok = al_and(
      xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt"),
      [&]() -> AlVal {
        return (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "h-final"))));
      }
    );
    const auto r = [&]() -> AlVal {
      if (al_truthy(ok)) {
        return xa_air_opt_h_stamp_f0_blks(
          xa_air_fn_blocks(fn),
          int64_t{0},
          al_len(xa_air_fn_blocks(fn)),
          f0m,
          nullptr,
          nullptr
        );
      } else {
        return nullptr;
      }
    }();
    const auto fchg = al_and((!al_is_null(r)), [&]() -> AlVal { return al_tail(r); });
    const auto nfn = al_if(al_truthy(fchg), [&]() { return xa_air_opt_rebuild_fn_bi(fn, al_head(r), xa_air_fn_blkidx(fn)); }, [&]() { return fn; });
    return xa_air_opt_h_stamp_f0_fns(
      al_tail(funcs),
      orig,
      f0m,
      al_cons(nfn, acc),
      al_or(chg, [&]() -> AlVal { return fchg; })
    );
  }
}

/// Runs `-O2` multi-value return-slot fact stamping and exact `+0.0` `f64` data tagging with zero `-O1` allocation.
[[nodiscard]] AlVal xa_air_opt_h_mv_stamp_fns_dk(auto funcs, auto data_kinds) {
  if (!al_truthy(xa_air_opt_par_any_loop_opt_p(funcs))) {
    return funcs;
  } else {
    const auto f1 = xa_air_opt_h_mv_stamp_fns(funcs);
    const auto f0m = al_if(al_is_map(data_kinds), [&]() { return al_get(data_kinds, al_sym("f64-zeros")); }, [&]() { return nullptr; });
    if (al_is_null(f0m) || (al_len(f0m) == int64_t{0})) {
      return f1;
    } else {
      return xa_air_opt_h_stamp_f0_fns(f1, f1, f0m, nullptr, nullptr);
    }
  }
}

/// ---------------------------------------------------------------------------- Bit-Exact `(l.sar x (i 3))`.
[[nodiscard]] int64_t xa_air_s3_inst_uw(auto op, auto as, auto uw_m, auto valtbl) {
  if (al_equal(op, "l.ctz") || al_equal(op, "l.clz") || al_equal(op, "l.popcnt")) {
    return int64_t{7};
  } else if (al_equal(op, "l.zext") &&
    al_is_pair(as) &&
    al_is_pair(al_tail(as)) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
    const auto st = xa_air_v_val_type(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), valtbl);
    if (al_truthy(xa_air_v_type_is_p(st, "i8"))) {
      return int64_t{8};
    } else if (al_truthy(xa_air_v_type_is_p(st, "i16"))) {
      return int64_t{16};
    } else if (al_truthy(xa_air_v_type_is_p(st, "i32"))) {
      return int64_t{32};
    } else {
      return int64_t{64};
    }
  } else if (al_equal(op, "l.shr") &&
    al_is_pair(as) &&
    al_is_pair(al_tail(as)) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
    const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
    if (al_truthy(xa_air_s3_fixnum_p(k)) && (k >= int64_t{1}) && (k <= int64_t{63})) {
      return al_fx_sub(int64_t{64}, k);
    } else {
      return int64_t{64};
    }
  } else if (al_equal(op, "l.and") &&
    al_is_pair(as) &&
    al_is_pair(al_tail(as)) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
    const auto m = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
    if ((!al_is_int(m)) || al_is_f64(m) || (m < int64_t{0})) {
      return int64_t{64};
    } else if (m <= int64_t{255}) {
      return int64_t{8};
    } else if (m <= int64_t{65535}) {
      return int64_t{16};
    } else if (m <= int64_t{4294967295LL}) {
      return int64_t{32};
    } else if (m <= int64_t{1152921504606846975LL}) {
      return int64_t{60};
    } else {
      return int64_t{64};
    }
  } else if ((al_equal(op, "l.or") || al_equal(op, "l.xor")) &&
    al_is_pair(as) &&
    al_is_pair(al_tail(as)) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
    const auto u0 = al_get(uw_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
    const auto u1 = al_get(uw_m, xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
    const auto w0 = al_if(((!al_is_null(u0)) && (u0 >= int64_t{0}) && (u0 <= int64_t{64})), [&]() { return u0; }, [&]() { return int64_t{64}; });
    const auto w1 = al_if(((!al_is_null(u1)) && (u1 >= int64_t{0}) && (u1 <= int64_t{64})), [&]() { return u1; }, [&]() { return int64_t{64}; });
    if (w0 > w1) {
      return w0;
    } else {
      return w1;
    }
  } else if (al_equal(op, "l.shl") &&
    al_is_pair(as) &&
    al_is_pair(al_tail(as)) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
    const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
    const auto u0 = al_get(uw_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
    const auto w0 = al_if(((!al_is_null(u0)) && (u0 >= int64_t{0}) && (u0 <= int64_t{64})), [&]() { return u0; }, [&]() { return int64_t{64}; });
    if (al_truthy(xa_air_s3_fixnum_p(k)) &&
      (k >= int64_t{0}) &&
      (k <= int64_t{63}) &&
      (al_fx_add(w0, k) < int64_t{64})) {
      return al_fx_add(w0, k);
    } else {
      return int64_t{64};
    }
  } else {
    return int64_t{64};
  }
}

/// True when `(l.sar (l.shl v (i 3)) (i 3)) === v` for all values of `v` (signed or unsigned <= 60 bits).
[[nodiscard]] AlVal xa_air_s3_fits60_p(auto v, auto def_m, auto uw_m, auto valtbl) {
  const auto u = al_get(uw_m, v);
  return al_or(
    ((!al_is_null(u)) && (u >= int64_t{0}) && (u <= int64_t{60})),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto ins = al_get(def_m, v);
        if (al_is_null(ins)) {
          return nullptr;
        } else {
          const auto op = al_str(xa_air_inst_op(ins));
          const auto as = xa_air_inst_args(ins);
          return al_or(
            al_and(
              al_equal(op, "l.sext"),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(as),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_pair(al_tail(as)),
                      [&]() -> AlVal {
                        return al_and(
                          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")),
                          [&]() -> AlVal {
                            return [&]() -> AlVal {
                              const auto st = xa_air_v_val_type(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), valtbl);
                              return al_or(
                                xa_air_v_type_is_p(st, "i32"),
                                [&]() -> AlVal {
                                  return al_or(
                                    xa_air_v_type_is_p(st, "i16"),
                                    [&]() -> AlVal {
                                      return xa_air_v_type_is_p(st, "i8");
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
            ),
            [&]() -> AlVal {
              return al_and(
                al_equal(op, "l.sar"),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(as),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_pair(al_tail(as)),
                        [&]() -> AlVal {
                          return al_and(
                            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")),
                            [&]() -> AlVal {
                              return [&]() -> AlVal {
                                const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
                                return al_and(
                                  xa_air_s3_fixnum_p(k),
                                  [&]() -> AlVal {
                                    return ((k >= int64_t{3}) && (k <= int64_t{63}));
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
        }
      }();
    }
  );
}

/// Rewrite `(l.sar v (i 3))` in one block using intra-block `def-m`/`uw-m`.
[[nodiscard]] AlVal xa_air_s3_try_rw(auto v, auto def_m, auto uw_m, auto valtbl) {
  const auto ins = al_get(def_m, v);
  if (al_is_null(ins)) {
    return nullptr;
  } else {
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (al_equal(op, "l.shl") &&
      al_is_pair(as) &&
      al_is_pair(al_tail(as)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
      const auto x = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto ux = al_get(uw_m, x);
      const auto wx = al_if(((!al_is_null(ux)) && (ux >= int64_t{0}) && (ux <= int64_t{64})), [&]() { return ux; }, [&]() { return int64_t{64}; });
      if (al_equal(k, int64_t{3}) && al_truthy(xa_air_s3_fits60_p(x, def_m, uw_m, valtbl))) {
        return al_list(al_sym("copy"), x);
      } else if (al_truthy(xa_air_s3_fixnum_p(k)) &&
        (k > int64_t{3}) &&
        (k <= int64_t{60}) &&
        (al_fx_add(wx, k) <= int64_t{63})) {
        return al_list(al_sym("shl"), x, al_fx_sub(k, int64_t{3}));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_s3_rw_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto def_m, auto uw_m, auto valtbl, auto pfx, auto sub_m, auto taken, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }),
      chg,
      taken,
      sub_m
    );
  } else {
    const auto orig = al_vec_ref(insts, i);
    const auto ins = [&]() -> AlVal {
      if (al_len(sub_m) == int64_t{0}) {
        return orig;
      } else {
        return xa_air_mk_inst(
          xa_air_inst_dsts(orig),
          xa_air_inst_op(orig),
          xa_air_opt_subst_ops(xa_air_inst_args(orig), sub_m, nullptr),
          xa_air_inst_facts(orig),
          xa_air_inst_src(orig),
          xa_air_inst_attrs(orig)
        );
      }
    }();
    const auto sub_c = al_or(chg, [&]() -> AlVal { return (!(al_eq(orig, ins))); });
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto one = (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "i64"));
    const auto d0 = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto is_sar3 = al_and(
      one,
      [&]() -> AlVal {
        return (al_equal(op, "l.sar") &&
          al_is_pair(as) &&
          al_is_pair(al_tail(as)) &&
          al_is_null(al_tail(al_tail(as))) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3}));
      }
    );
    const auto r0 = al_if(al_truthy(is_sar3), [&]() { return xa_air_s3_try_op(al_nth(int64_t{0}, as), def_m, uw_m, valtbl, int64_t{2}); }, [&]() { return nullptr; });
    const auto base_acc = al_if(al_truthy(chg), [&]() { return acc; }, [&]() { return xa_air_opt_gvn_prefix(insts, int64_t{0}, i, nullptr); });
    const auto cr = [&]() -> AlVal {
      if (!al_is_null(r0)) {
        return nullptr;
      } else {
        return xa_air_s3_try_cmp(
          ins,
          op,
          ds,
          as,
          def_m,
          uw_m,
          valtbl,
          al_cat(pfx, al_str(i)),
          taken,
          base_acc
        );
      }
    }();
    if ((!al_is_null(r0)) && al_eq(al_head(r0), al_sym("copy"))) {
      const auto xn = al_nth(int64_t{1}, r0);
      const auto nins = xa_air_mk_inst(
        ds,
        "l.add",
        al_list(al_list(al_sym("var"), xn), al_list(al_sym("imm-i"), int64_t{0})),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      const auto ux = al_get(uw_m, xn);
      return xa_air_s3_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(def_m, d0, nins),
        al_if(al_is_null(ux), [&]() { return uw_m; }, [&]() { return al_put(uw_m, d0, ux); }),
        valtbl,
        pfx,
        al_put(sub_m, d0, al_list(al_sym("var"), xn)),
        taken,
        al_cons(nins, base_acc),
        true
      );
    } else if ((!al_is_null(r0)) && al_eq(al_head(r0), al_sym("shl"))) {
      const auto nins = xa_air_mk_inst(
        ds,
        "l.shl",
        al_list(
          al_list(al_sym("var"), al_nth(int64_t{1}, r0)),
          al_list(al_sym("imm-i"), al_nth(int64_t{2}, r0))
        ),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      const auto nw = xa_air_s3_inst_uw("l.shl", xa_air_inst_args(nins), uw_m, valtbl);
      return xa_air_s3_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(def_m, d0, nins),
        al_if((nw < int64_t{64}), [&]() { return al_put(uw_m, d0, nw); }, [&]() { return uw_m; }),
        valtbl,
        pfx,
        sub_m,
        taken,
        al_cons(nins, base_acc),
        true
      );
    } else if ((!al_is_null(r0)) && al_eq(al_head(r0), al_sym("bw"))) {
      const auto ipfx = al_cat(pfx, al_str(i));
      const auto ea = xa_air_s3_emit_r(al_nth(int64_t{2}, r0), al_cat(ipfx, "a"), valtbl, taken, base_acc);
      const auto eb = xa_air_s3_emit_r(
        al_nth(int64_t{3}, r0),
        al_cat(ipfx, "b"),
        valtbl,
        al_nth(int64_t{2}, ea),
        al_nth(int64_t{1}, ea)
      );
      const auto nins = xa_air_mk_inst(
        ds,
        al_nth(int64_t{1}, r0),
        al_list(al_nth(int64_t{0}, ea), al_nth(int64_t{0}, eb)),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      return xa_air_s3_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(def_m, d0, nins),
        uw_m,
        valtbl,
        pfx,
        sub_m,
        al_nth(int64_t{2}, eb),
        al_cons(nins, al_nth(int64_t{1}, eb)),
        true
      );
    } else if (!al_is_null(cr)) {
      return xa_air_s3_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        def_m,
        uw_m,
        valtbl,
        pfx,
        sub_m,
        al_nth(int64_t{1}, cr),
        al_nth(int64_t{0}, cr),
        true
      );
    } else {
      return xa_air_s3_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        def_m,
        uw_m,
        valtbl,
        pfx,
        sub_m,
        taken,
        [&]() -> AlVal {
          if (al_truthy(chg)) {
            return al_cons(ins, acc);
          } else if (al_truthy(sub_c)) {
            return al_cons(ins, base_acc);
          } else {
            return nullptr;
          }
        }(),
        sub_c
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_s3_rw_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto def_m, auto uw_m, auto valtbl, auto taken, auto sub_m, auto acc, auto chg) {
  if (b >= nb) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blocks; }),
      chg,
      sub_m
    );
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto r = xa_air_s3_rw_insts(
      insts,
      int64_t{0},
      al_len(insts),
      def_m,
      uw_m,
      valtbl,
      al_cat("_s3_", al_str(b), "_"),
      sub_m,
      taken,
      nullptr,
      nullptr
    );
    const auto tm0 = xa_air_blk_term(blk);
    const auto sm1 = al_nth(int64_t{3}, r);
    const auto tm1 = [&]() -> AlVal {
      if (al_is_null(tm0) || (al_len(sm1) == int64_t{0})) {
        return tm0;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(tm0),
          xa_air_opt_subst_ops(xa_air_term_args(tm0), sm1, nullptr),
          xa_air_term_src(tm0),
          xa_air_term_attrs(tm0)
        );
      }
    }();
    const auto bchg = al_or(al_nth(int64_t{1}, r), [&]() -> AlVal { return (!(al_eq(tm0, tm1))); });
    const auto nblk = [&]() -> AlVal {
      if (al_truthy(bchg)) {
        return xa_air_mk_blk(
          xa_air_blk_id(blk),
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_nth(int64_t{0}, r),
          tm1,
          xa_air_blk_attrs(blk)
        );
      } else {
        return blk;
      }
    }();
    return xa_air_s3_rw_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      def_m,
      uw_m,
      valtbl,
      al_nth(int64_t{2}, r),
      sm1,
      al_cons(nblk, acc),
      al_or(chg, [&]() -> AlVal { return bchg; })
    );
  }
}

/// Public entry: Bit-exact cross-block `(l.sar x 3)` / `l.cmp (l.shl x 3)` cancel + BCE pair merge + raw IV unbox.
[[nodiscard]] AlVal xa_air_opt_sar3_cancel_fn(auto fn0) {
  const auto fn = xa_air_opt_unbox_sar_fn(xa_air_opt_bce_pair_fn(fn0));
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    const auto vt = xa_air_fn_valtbl(fn);
    const auto def_m = xa_air_s3_collect_defs(blocks, int64_t{0}, nb, AlMap{});
    const auto uw_m = xa_air_s3_prop_uw(blocks, int64_t{3}, AlMap{}, vt);
    const auto r = xa_air_s3_rw_blks(
      blocks,
      int64_t{0},
      nb,
      def_m,
      uw_m,
      vt,
      AlMap{},
      AlMap{},
      nullptr,
      nullptr
    );
    if (!(al_truthy(al_nth(int64_t{1}, r)))) {
      return fn;
    } else {
      const auto blks1 = al_nth(int64_t{0}, r);
      const auto sm = al_nth(int64_t{2}, r);
      const auto blks2 = al_if((al_len(sm) == int64_t{0}), [&]() { return blks1; }, [&]() { return xa_air_opt_apply_subst_blks(blks1, int64_t{0}, nb, sm, nullptr); });
      return xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(fn, blks2, xa_air_fn_blkidx(fn)));
    }
  }
}

/// Match an `i32` min/max `l.select` node (`tag-p = nil`, untagged `i64`), returning `('mm vop A B)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_mmt_i32_sel(auto b, int64_t d, auto lp, auto iv, auto fx) {
  const auto sa = al_if(((d > int64_t{0}) && al_equal(xa_air_opt_loop_def_op(b, fx), "l.select")), [&]() { return xa_air_opt_loop_def_args(b, fx); }, [&]() { return nullptr; });
  const auto cm = al_if((xa_list_len(sa) == int64_t{3}), [&]() { return xa_air_opt_lv_mmt_cmp(al_nth(int64_t{0}, sa), fx); }, [&]() { return nullptr; });
  const auto c0 = al_if(al_is_null(cm), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, cm); });
  const auto c1 = al_if(al_is_null(cm), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, cm); });
  const auto ta = al_if(al_is_null(cm), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, sa); });
  const auto fa = al_if(al_is_null(cm), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, sa); });
  const auto ct = [&]() -> AlVal {
    if (al_is_null(cm)) {
      return nullptr;
    } else if (al_truthy(xa_air_opt_lv_mmt_sel_same_p(ta, c0, lp, fx))) {
      return c0;
    } else if (al_truthy(xa_air_opt_lv_mmt_sel_same_p(ta, c1, lp, fx))) {
      return c1;
    } else {
      return nullptr;
    }
  }();
  const auto cf = [&]() -> AlVal {
    if (al_is_null(ct)) {
      return nullptr;
    } else if (al_truthy(xa_air_opt_lv_mmt_sel_same_p(fa, c0, lp, fx))) {
      return c0;
    } else if (al_truthy(xa_air_opt_lv_mmt_sel_same_p(fa, c1, lp, fx))) {
      return c1;
    } else {
      return nullptr;
    }
  }();
  const auto dir = al_if((al_is_null(cf) || al_equal(ct, cf)), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_mm_dir(al_nth(int64_t{0}, cm), c0, c1, ct, cf, true); });
  const auto na = al_if(al_is_null(dir), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_mmt_i32(ta, al_fx_sub(d, int64_t{1}), nullptr, lp, iv, fx); });
  const auto nb = al_if(al_is_null(na), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_mmt_i32(fa, al_fx_sub(d, int64_t{1}), nullptr, lp, iv, fx); });
  if (al_is_null(nb)) {
    return nullptr;
  } else {
    return al_list(al_sym("mm"), al_head(dir), na, nb);
  }
}

/// `('mm vop A B)` of an `i32` diamond dm (children resolved by xa-air-opt-lv-mmt-i32 at depth d - 1), or nil.
[[nodiscard]] AlVal xa_air_opt_lv_mmt_i32_dm(auto dm, int64_t d, auto lp, auto iv, auto fx) {
  const auto ct = xa_air_opt_lv_mmt_corr(
    al_nth(int64_t{3}, dm),
    al_nth(int64_t{1}, dm),
    al_nth(int64_t{2}, dm),
    fx
  );
  const auto cf = xa_air_opt_lv_mmt_corr(
    al_nth(int64_t{4}, dm),
    al_nth(int64_t{1}, dm),
    al_nth(int64_t{2}, dm),
    fx
  );
  const auto dir = [&]() -> AlVal {
    if (al_is_null(ct) || al_is_null(cf) || al_equal(ct, cf)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_mm_dir(
        al_nth(int64_t{0}, dm),
        al_nth(int64_t{1}, dm),
        al_nth(int64_t{2}, dm),
        ct,
        cf,
        true
      );
    }
  }();
  const auto na = al_if(al_is_null(dir), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_mmt_i32(ct, al_fx_sub(d, int64_t{1}), true, lp, iv, fx); });
  const auto nb = al_if(al_is_null(na), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_mmt_i32(cf, al_fx_sub(d, int64_t{1}), true, lp, iv, fx); });
  if (al_is_null(nb)) {
    return nullptr;
  } else {
    return al_list(al_sym("mm"), al_head(dir), na, nb);
  }
}

/// True when `bid` is a 3-inst `f64` rebox block of `anm` jumping to `jnm` with the fresh box, or returning it if `jnm` nil.
// local
[[nodiscard]] AlVal xa_air_opt_lv_mv_box_blk_p(auto bid, auto anm, auto jnm, auto blocks) {
  const auto blk = al_if(al_is_int(bid), [&]() { return al_vec_ref(blocks, bid); }, [&]() { return nullptr; });
  const auto ins = al_if(al_is_null(blk), [&]() { return nullptr; }, [&]() { return xa_air_blk_insts(blk); });
  const auto term = al_if(al_is_null(blk), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(blk); });
  const auto p = al_if(((!al_is_null(ins)) && (al_len(ins) == int64_t{3})), [&]() { return al_list(al_sym("var"), al_nth(int64_t{0}, al_head(xa_air_inst_dsts(al_at_c<0>(ins))))); }, [&]() { return nullptr; });
  const auto sa = al_if(al_list_empty(p), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(al_at_c<1>(ins)); });
  const auto bx = al_if(al_list_empty(p), [&]() { return nullptr; }, [&]() { return al_list(al_sym("var"), al_nth(int64_t{0}, al_head(xa_air_inst_dsts(al_at_c<2>(ins))))); });
  const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_term_op(term)); });
  const auto tas = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  return al_and(
    (!al_list_empty(p)),
    [&]() -> AlVal {
      return al_and(
        al_is_null(xa_air_blk_params(blk)),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_at_c<0>(ins))), "l.alloc"),
            [&]() -> AlVal {
              return al_and(
                al_equal(xa_air_inst_args(al_at_c<0>(ins)), al_list(al_list(al_sym("imm-i"), int64_t{16}), al_list(al_sym("imm-i"), int64_t{4312}))),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_at_c<1>(ins))), "l.store"),
                    [&]() -> AlVal {
                      return al_and(
                        (xa_list_len(sa) == int64_t{4}),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_pair(al_nth(int64_t{0}, sa)),
                            [&]() -> AlVal {
                              return al_and(
                                al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, sa))), "f64"),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_equal(al_nth(int64_t{1}, sa), p),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_equal(xa_air_opt_loop_imm(al_nth(int64_t{2}, sa)), int64_t{8}),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_equal(al_nth(int64_t{3}, sa), al_list(al_sym("var"), anm)),
                                            [&]() -> AlVal {
                                              return al_and(
                                                al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_at_c<2>(ins))), "l.tag"),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    al_equal(xa_air_inst_args(al_at_c<2>(ins)), al_list(p, al_list(al_sym("imm-i"), int64_t{5}))),
                                                    [&]() -> AlVal {
                                                      return [&]() -> AlVal {
                                                        if (al_is_null(jnm)) {
                                                          return (al_equal(top, "ret") && al_equal(tas, al_list(bx)));
                                                        } else {
                                                          return al_and(
                                                            al_equal(top, "jump"),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                (xa_list_len(tas) == int64_t{1}),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xa_air_opt_loop_ref_p(al_head(tas)),
                                                                    [&]() -> AlVal {
                                                                      return (al_equal(al_nth(int64_t{1}, al_head(tas)), jnm) &&
                                                                        al_equal(al_nth(int64_t{2}, al_head(tas)), al_list(bx)));
                                                                    }
                                                                  );
                                                                }
                                                              );
                                                            }
                                                          );
                                                        }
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

/// Walk a `raw-mv` exit chain from block `bid` collecting `(c-name . u-name)` pairs into `acc` (depth <= 6); else nil.
// local
[[nodiscard]] AlVal xa_air_opt_lv_mv_exit_walk(auto bid, auto blocks, auto blkidx, auto hps, int64_t d, auto acc) {
  const auto blk = al_if((al_is_int(bid) && (d <= int64_t{6})), [&]() { return al_vec_ref(blocks, bid); }, [&]() { return nullptr; });
  const auto ins = al_if(al_is_null(blk), [&]() { return nullptr; }, [&]() { return xa_air_blk_insts(blk); });
  const auto term = al_if(al_is_null(blk), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(blk); });
  const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_term_op(term)); });
  const auto ta = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  if (al_is_null(blk)) {
    return nullptr;
  } else if ((al_len(ins) == int64_t{0}) && al_equal(top, "ret")) {
    return acc;
  } else if ((al_len(ins) == int64_t{2}) &&
    al_equal(top, "br") &&
    (xa_list_len(ta) == int64_t{3}) &&
    al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_at_c<0>(ins))), "l.val.bits") &&
    al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_at_c<1>(ins))), "l.eq") &&
    al_truthy(xa_air_opt_licm_var_p(al_head(xa_air_inst_args(al_at_c<0>(ins))))) &&
    al_equal(xa_air_inst_args(al_at_c<1>(ins)), al_list(
      al_list(al_sym("var"), al_nth(int64_t{0}, al_head(xa_air_inst_dsts(al_at_c<0>(ins))))),
      al_list(al_sym("imm-i"), int64_t{7})
    )) &&
    al_equal(al_nth(int64_t{0}, ta), al_list(al_sym("var"), al_nth(int64_t{0}, al_head(xa_air_inst_dsts(al_at_c<1>(ins)))))) &&
    al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{1}, ta))) &&
    al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{2}, ta))) &&
    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta)))) {
    const auto cnm = al_nth(int64_t{1}, al_head(xa_air_inst_args(al_at_c<0>(ins))));
    const auto bbid = al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{1}, ta)));
    const auto jnm = al_nth(int64_t{1}, al_nth(int64_t{2}, ta));
    const auto jbid = al_get(blkidx, jnm);
    const auto jargs = al_nth(int64_t{2}, al_nth(int64_t{2}, ta));
    const auto bblk = al_if(al_is_int(bbid), [&]() { return al_vec_ref(blocks, bbid); }, [&]() { return nullptr; });
    const auto bins = al_if(al_is_null(bblk), [&]() { return nullptr; }, [&]() { return xa_air_blk_insts(bblk); });
    const auto uop = al_if(((!al_is_null(bins)) && (al_len(bins) == int64_t{3})), [&]() { return al_nth(int64_t{3}, xa_air_inst_args(al_at_c<1>(bins))); }, [&]() { return nullptr; });
    const auto unm = al_if(al_truthy(xa_air_opt_licm_var_p(uop)), [&]() { return al_nth(int64_t{1}, uop); }, [&]() { return nullptr; });
    if (al_is_null(unm) || (!al_is_int(jbid))) {
      return nullptr;
    } else if (al_equal(jargs, al_list(al_list(al_sym("var"), cnm))) &&
      (xa_list_len(xa_air_blk_params(al_vec_ref(blocks, jbid))) == int64_t{1}) &&
      al_truthy(xa_air_opt_lv_mv_box_blk_p(bbid, unm, jnm, blocks))) {
      return xa_air_opt_lv_mv_exit_walk(
        jbid,
        blocks,
        blkidx,
        hps,
        al_fx_add(d, int64_t{1}),
        al_cons(al_cons(cnm, unm), acc)
      );
    } else if (al_is_null(jargs) &&
      al_truthy(xa_air_opt_lv_ret_blk_p(jbid, al_list(al_sym("var"), cnm), blocks)) &&
      al_truthy(xa_air_opt_lv_mv_box_blk_p(bbid, unm, nullptr, blocks))) {
      return al_cons(al_cons(cnm, unm), acc);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Count operand occurrences of `cv` across blocks OUTSIDE `body` set.
// local
[[nodiscard]] AlVal xa_air_opt_lv_out_uses(auto blocks, int64_t b, int64_t nb, auto body, auto cv, int64_t acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    return xa_air_opt_lv_out_uses(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      body,
      cv,
      [&]() -> AlVal {
        if (al_has(body, b)) {
          return acc;
        } else {
          return xa_air_opt_lv_term_uses(
            al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); }),
            cv,
            xa_air_opt_lv_inst_uses(insts, int64_t{0}, al_len(insts), cv, acc)
          );
        }
      }()
    );
  }
}

/// Validate `(cnm . unm)` pairs from exit walk against header params and preheader entry: map `cidx -> uidx`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_mv_cache_val(auto prs, auto hps, auto lp, auto iv, auto fx, auto m) {
  if (al_is_null(prs)) {
    return m;
  } else {
    const auto cnm = al_head(al_head(prs));
    const auto unm = al_tail(al_head(prs));
    const auto cidx = xa_air_opt_loop_param_idx(hps, cnm, int64_t{0});
    const auto uidx = xa_air_opt_loop_param_idx(hps, unm, int64_t{0});
    const auto blocks = al_at_c<0>(fx);
    const auto nb = al_len(blocks);
    const auto pc = al_if((cidx >= int64_t{0}), [&]() { return al_nth(cidx, al_at_c<7>(lp)); }, [&]() { return nullptr; });
    const auto pu = al_if((uidx >= int64_t{0}), [&]() { return al_nth(uidx, al_at_c<7>(lp)); }, [&]() { return nullptr; });
    const auto la = al_if(al_is_null(pu), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_def_args(pu, fx); });
    const auto pre_ok = al_or(
      (al_equal(xa_air_opt_loop_def_op(pc, fx), "h.const") &&
        al_equal(xa_air_opt_loop_def_args(pc, fx), al_list(al_list(al_sym("imm-nil"))))),
      [&]() -> AlVal {
        return al_and(
          xa_air_opt_licm_var_p(pc),
          [&]() -> AlVal {
            return (al_equal(xa_air_opt_loop_def_op(pu, fx), "l.load") &&
              (xa_list_len(la) == int64_t{3}) &&
              al_is_pair(al_nth(int64_t{0}, la)) &&
              al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, la))), "f64") &&
              al_equal(al_nth(int64_t{1}, la), pc) &&
              al_equal(xa_air_opt_loop_imm(al_nth(int64_t{2}, la)), int64_t{3}));
          }
        );
      }
    );
    const auto iv_idx = al_if(al_is_null(iv), [&]() { return int64_t{-1}; }, [&]() { return al_at_c<0>(iv); });
    const auto out_u = [&]() -> AlVal {
      if ((cidx >= int64_t{0}) &&
        (uidx >= int64_t{0}) &&
        (!(cidx == iv_idx)) &&
        (!(uidx == iv_idx)) &&
        al_equal(al_nth(int64_t{1}, al_nth(cidx, hps)), "val") &&
        al_equal(al_nth(int64_t{1}, al_nth(uidx, hps)), "f64") &&
        al_truthy(pre_ok)) {
        return xa_air_opt_lv_out_uses(
          blocks,
          int64_t{0},
          nb,
          al_at_c<1>(lp),
          al_list(al_sym("var"), cnm),
          int64_t{0}
        );
      } else {
        return int64_t{-1};
      }
    }();
    return xa_air_opt_lv_mv_cache_val(
      al_tail(prs),
      hps,
      lp,
      iv,
      fx,
      al_if((out_u == int64_t{2}), [&]() { return al_put(m, cidx, uidx); }, [&]() { return m; })
    );
  }
}

/// Extract the exit `blk-ref` of header `H` (from `iv` if given, else the `br` arm outside `lp`'s body set).
// local
[[nodiscard]] AlVal xa_air_opt_lv_mv_eref(auto lp, auto iv, auto fx) {
  if (!al_is_null(iv)) {
    return al_at_c<7>(iv);
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp)));
    const auto ta = al_if(((!al_is_null(tm)) && al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br")), [&]() { return xa_air_term_args(tm); }, [&]() { return nullptr; });
    const auto r1 = al_if((xa_list_len(ta) == int64_t{3}), [&]() { return al_nth(int64_t{1}, ta); }, [&]() { return nullptr; });
    const auto r2 = al_if((xa_list_len(ta) == int64_t{3}), [&]() { return al_nth(int64_t{2}, ta); }, [&]() { return nullptr; });
    const auto b1 = al_if(al_truthy(xa_air_opt_loop_ref_p(r1)), [&]() { return al_get(al_at_c<1>(fx), al_nth(int64_t{1}, r1)); }, [&]() { return nullptr; });
    const auto b2 = al_if(al_truthy(xa_air_opt_loop_ref_p(r2)), [&]() { return al_get(al_at_c<1>(fx), al_nth(int64_t{1}, r2)); }, [&]() { return nullptr; });
    if (al_is_int(b1) && (!(al_has(al_at_c<1>(lp), b1)))) {
      return r1;
    } else if (al_is_int(b2) && (!(al_has(al_at_c<1>(lp), b2)))) {
      return r2;
    } else {
      return nullptr;
    }
  }
}

/// Proven lazy-rebox `f64` cache map `cidx -> uidx` of loop `lp` (supports 1..6 `(values f64 ...)` exit chains).
[[nodiscard]] AlVal xa_air_opt_lv_mv_cache_map(auto lp, auto iv, auto fx) {
  const auto eref = xa_air_opt_lv_mv_eref(lp, iv, fx);
  const auto eb = al_if(((!al_is_null(eref)) && al_is_null(al_nth(int64_t{2}, eref))), [&]() { return al_get(al_at_c<1>(fx), al_nth(int64_t{1}, eref)); }, [&]() { return nullptr; });
  const auto hps = xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp)));
  const auto eblk = al_if(al_is_int(eb), [&]() { return al_vec_ref(al_at_c<0>(fx), eb); }, [&]() { return nullptr; });
  const auto prs = al_if(((!al_is_null(eblk)) && al_is_null(xa_air_blk_params(eblk))), [&]() { return xa_air_opt_lv_mv_exit_walk(eb, al_at_c<0>(fx), al_at_c<1>(fx), hps, int64_t{0}, nullptr); }, [&]() { return nullptr; });
  return xa_air_opt_lv_mv_cache_val(prs, hps, lp, iv, fx, AlMap{});
}

/// True when every attr in `ats` is an `alloc-batch-*` hint safe to strip when a batch member is deleted.
// local
[[nodiscard]] AlVal xa_air_opt_lv_alloc_attrs_ok_p(auto ats) {
  if (al_is_null(ats)) {
    return true;
  } else if (al_is_pair(al_head(ats)) &&
    al_truthy([&]() -> AlVal {
      const auto k = al_str(al_head(al_head(ats)));
      return (al_equal(k, "alloc-batch-total") || al_equal(k, "alloc-batch-member"));
    }())) {
    return xa_air_opt_lv_alloc_attrs_ok_p(al_tail(ats));
  } else {
    return nullptr;
  }
}

/// Strip `alloc-batch-*` attrs from `ats` so surviving `l.alloc`s in the block keep standalone heap-limit checks.
// local
[[nodiscard]] AlVal xa_air_opt_lv_strip_batch(auto ats, auto acc) {
  if (al_is_null(ats)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(ats)) &&
    al_truthy([&]() -> AlVal {
      const auto k = al_str(al_head(al_head(ats)));
      return (al_equal(k, "alloc-batch-total") || al_equal(k, "alloc-batch-member"));
    }())) {
    return xa_air_opt_lv_strip_batch(al_tail(ats), acc);
  } else {
    return xa_air_opt_lv_strip_batch(al_tail(ats), al_cons(al_head(ats), acc));
  }
}

/// Match a fresh 16-byte `f64` box `(alloc 16 4312; store f64 +8 fv; tag 5)` defining `rnm`: `(list pnm fv bid)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_lv_box_triple(auto rnm, auto lp, auto fx) {
  const auto blocks = al_at_c<0>(fx);
  const auto nb = al_len(blocks);
  const auto tins = xa_air_opt_loop_def(rnm, fx);
  const auto ta = al_if(((!al_is_null(tins)) && al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(tins)), "l.tag")), [&]() { return xa_air_inst_args(tins); }, [&]() { return nullptr; });
  const auto pnm = [&]() -> AlVal {
    if ((xa_list_len(ta) == int64_t{2}) &&
      al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{0}, ta))) &&
      al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, ta)), int64_t{5})) {
      return al_nth(int64_t{1}, al_nth(int64_t{0}, ta));
    } else {
      return nullptr;
    }
  }();
  const auto ains = al_if(al_is_null(pnm), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_def(pnm, fx); });
  const auto asite = al_if(al_is_null(pnm), [&]() { return nullptr; }, [&]() { return xa_air_opt_licm_site(pnm, al_at_c<2>(fx), blocks); });
  const auto tsite = al_if(al_is_null(pnm), [&]() { return nullptr; }, [&]() { return xa_air_opt_licm_site(rnm, al_at_c<2>(fx), blocks); });
  if (!((!al_is_null(ains)) &&
    al_is_pair(asite) &&
    al_is_pair(tsite) &&
    (al_nth(int64_t{0}, asite) == al_nth(int64_t{0}, tsite)) &&
    al_has(al_at_c<1>(lp), al_nth(int64_t{0}, asite)) &&
    al_truthy(xa_air_opt_lv_alloc_attrs_ok_p(xa_air_inst_attrs(ains))) &&
    al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ains)), "l.alloc") &&
    al_equal(xa_air_inst_args(ains), al_list(al_list(al_sym("imm-i"), int64_t{16}), al_list(al_sym("imm-i"), int64_t{4312}))) &&
    (xa_air_opt_lv_var_uses(blocks, int64_t{0}, nb, al_list(al_sym("var"), pnm), int64_t{0}) == int64_t{2}))) {
    return nullptr;
  } else {
    const auto fv = xa_air_opt_lv_box_find_st(
      xa_air_blk_insts(al_vec_ref(blocks, al_nth(int64_t{0}, asite))),
      int64_t{0},
      pnm
    );
    if (al_is_null(fv)) {
      return nullptr;
    } else {
      return al_list(pnm, fv, al_nth(int64_t{0}, asite));
    }
  }
}

/// Find `(l.store (type f64) (var pnm) (i 8) fv)` in `insts[i..)` returning `fv` (var of type `f64`), else nil.
// local
[[nodiscard]] AlVal xa_air_opt_lv_box_find_st(auto insts, int64_t i, auto pnm) {
  if (i >= al_len(insts)) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto sa = xa_air_inst_args(ins);
    if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.store") &&
      (xa_list_len(sa) == int64_t{4}) &&
      al_is_pair(al_nth(int64_t{0}, sa)) &&
      al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, sa))), "f64") &&
      al_equal(al_nth(int64_t{1}, sa), al_list(al_sym("var"), pnm)) &&
      al_equal(xa_air_opt_loop_imm(al_nth(int64_t{2}, sa)), int64_t{8}) &&
      al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{3}, sa)))) {
      return al_nth(int64_t{3}, sa);
    } else {
      return xa_air_opt_lv_box_find_st(insts, al_fx_add(i, int64_t{1}), pnm);
    }
  }
}

/// True when no instruction or block param in `blocks[b..nb)` holds a fact naming any var in `drop-m`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_facts_clean_p(auto blocks, int64_t b, int64_t nb, auto drop_m) {
  if (b >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    return al_and(
      xa_air_opt_lv_pfacts_clean_p(xa_air_blk_params(blk), drop_m),
      [&]() -> AlVal {
        return al_and(
          xa_air_opt_lv_ifacts_clean_p(iv, int64_t{0}, al_len(iv), drop_m),
          [&]() -> AlVal {
            return xa_air_opt_lv_facts_clean_p(blocks, al_fx_add(b, int64_t{1}), nb, drop_m);
          }
        );
      }
    );
  }
}

/// True when no param fact in `ps` references a var in `drop-m`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_pfacts_clean_p(auto ps, auto drop_m) {
  if (al_is_null(ps)) {
    return true;
  } else {
    return al_and(
      xa_air_opt_lv_flist_clean_p(xa_air_v_param_facts(al_head(ps)), drop_m),
      [&]() -> AlVal {
        return xa_air_opt_lv_pfacts_clean_p(al_tail(ps), drop_m);
      }
    );
  }
}

/// True when no instruction fact in `iv[i..n)` references a var in `drop-m`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_ifacts_clean_p(auto iv, int64_t i, int64_t n, auto drop_m) {
  if (i >= n) {
    return true;
  } else {
    return al_and(
      xa_air_opt_lv_flist_clean_p(xa_air_inst_facts(al_vec_ref(iv, i)), drop_m),
      [&]() -> AlVal {
        return xa_air_opt_lv_ifacts_clean_p(iv, al_fx_add(i, int64_t{1}), n, drop_m);
      }
    );
  }
}

/// True when no compound fact in `fs` (e.g. `(len-of v)`) names a var in `drop-m`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_flist_clean_p(auto fs, auto drop_m) {
  if (al_is_null(fs)) {
    return true;
  } else if (al_is_pair(al_head(fs)) &&
    al_is_pair(al_tail(al_head(fs))) &&
    al_is_str(al_nth(int64_t{1}, al_head(fs))) &&
    al_has(drop_m, al_nth(int64_t{1}, al_head(fs)))) {
    return nullptr;
  } else {
    return xa_air_opt_lv_flist_clean_p(al_tail(fs), drop_m);
  }
}

/// Collect all `(l.load (type f64) (var bp) (i 3))` dst names in `blocks[b..nb)` into `lm`; nil if any has facts/attrs.
// local
[[nodiscard]] AlVal xa_air_opt_lv_f64_lds(auto blocks, int64_t b, int64_t nb, auto bp, auto lm) {
  if (b >= nb) {
    return lm;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto r = xa_air_opt_lv_f64_lds_i(iv, int64_t{0}, al_len(iv), bp, lm);
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_f64_lds(blocks, al_fx_add(b, int64_t{1}), nb, bp, r);
    }
  }
}

/// Scan `iv[i..n)` for `(l.load (type f64) (var bp) (i 3))` instructions, adding dst names to `lm`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_f64_lds_i(auto iv, int64_t i, int64_t n, auto bp, auto lm) {
  if (i >= n) {
    return lm;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.load") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_is_pair(al_nth(int64_t{0}, as)) &&
      al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, as))), "f64") &&
      al_equal(al_nth(int64_t{1}, as), al_list(al_sym("var"), bp)) &&
      al_equal(xa_air_opt_loop_imm(al_nth(int64_t{2}, as)), int64_t{3}) &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds))) {
      if ((!al_is_null(xa_air_inst_facts(ins))) || (!al_is_null(xa_air_inst_attrs(ins)))) {
        return nullptr;
      } else {
        return xa_air_opt_lv_f64_lds_i(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          bp,
          al_put(lm, al_nth(int64_t{0}, al_head(ds)), true)
        );
      }
    } else {
      return xa_air_opt_lv_f64_lds_i(iv, al_fx_add(i, int64_t{1}), n, bp, lm);
    }
  }
}

/// Drop instructions whose dst is in `dd` or which are `(l.store ... (var pnm) ...)` from `iv[i..n)`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_unbox_drop_i(auto iv, int64_t i, int64_t n, auto dd, auto pnm, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto iop = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto drop_p = ((al_is_pair(ds) && al_has(dd, al_nth(int64_t{0}, al_head(ds)))) ||
      ((!al_is_null(pnm)) &&
        al_equal(iop, "l.store") &&
        (xa_list_len(as) == int64_t{4}) &&
        al_equal(al_nth(int64_t{1}, as), al_list(al_sym("var"), pnm))));
    const auto ins2 = [&]() -> AlVal {
      if ((!al_truthy(drop_p)) && al_equal(iop, "l.alloc") && al_is_pair(xa_air_inst_attrs(ins))) {
        return xa_air_mk_inst(
          ds,
          xa_air_inst_op(ins),
          as,
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_opt_lv_strip_batch(xa_air_inst_attrs(ins), nullptr)
        );
      } else {
        return ins;
      }
    }();
    return xa_air_opt_lv_unbox_drop_i(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      dd,
      pnm,
      al_if(al_truthy(drop_p), [&]() { return acc; }, [&]() { return al_cons(ins2, acc); })
    );
  }
}

/// Rewrite terminator args `as`, replacing arg `k` of any `blk-ref` targeting `hnm` with `nv`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_unbox_rw_ta(auto as, auto hnm, int64_t k, auto nv, auto acc) {
  if (al_is_null(as)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(as);
    return xa_air_opt_lv_unbox_rw_ta(
      al_tail(as),
      hnm,
      k,
      nv,
      al_cons([&]() -> AlVal {
        if (al_truthy(xa_air_opt_loop_ref_p(a)) && al_equal(al_nth(int64_t{1}, a), hnm)) {
          return al_list(
            al_sym("blk-ref"),
            hnm,
            xa_air_opt_lv_set_nth(al_nth(int64_t{2}, a), k, nv, int64_t{0}, nullptr)
          );
        } else {
          return a;
        }
      }(), acc)
    );
  }
}

/// Replace operand `oldv` with `newv` in a flat operand list `as`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_unbox_rw_ret(auto as, auto oldv, auto newv, auto acc) {
  if (al_is_null(as)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_lv_unbox_rw_ret(
      al_tail(as),
      oldv,
      newv,
      al_cons(al_if(al_equal(al_head(as), oldv), [&]() { return newv; }, [&]() { return al_head(as); }), acc)
    );
  }
}

/// Find single external `ret` block id returning `(var bp)` once: returns `bid` or `-1` (none) or `-2` (multiple).
// local
[[nodiscard]] AlVal xa_air_opt_lv_unbox_find_ret(auto blocks, int64_t b, int64_t nb, auto body, auto bp, int64_t found) {
  if (b >= nb) {
    return found;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto cnt = [&]() -> AlVal {
      if ((!(al_has(body, b))) &&
        (!al_is_null(tm)) &&
        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "ret")) {
        return xa_air_opt_lv_flat_uses(xa_air_term_args(tm), al_list(al_sym("var"), bp), int64_t{0});
      } else {
        return int64_t{0};
      }
    }();
    if (cnt == int64_t{0}) {
      return xa_air_opt_lv_unbox_find_ret(blocks, al_fx_add(b, int64_t{1}), nb, body, bp, found);
    } else if ((cnt == int64_t{1}) && (found < int64_t{0})) {
      return xa_air_opt_lv_unbox_find_ret(blocks, al_fx_add(b, int64_t{1}), nb, body, bp, b);
    } else {
      return int64_t{-2};
    }
  }
}

/// Rewrite one block for Pattern 1A boxed-`f64` unboxing (`info = #(hb pb lb rb k hnm bp bpu inu rbp rbx pa fv dd pnm)`).
// local
[[nodiscard]] AlVal xa_air_opt_lv_unbox_1a_blk(auto blk, int64_t b, auto info) {
  const auto hb = al_at_c<0>(info);
  const auto pb = al_at_c<1>(info);
  const auto lb = al_at_c<2>(info);
  const auto rb = al_at_c<3>(info);
  const auto k = al_at_c<4>(info);
  const auto hnm = al_at_c<5>(info);
  const auto bp = al_at_c<6>(info);
  const auto bpu = al_at_c<7>(info);
  const auto inu = al_at_c<8>(info);
  const auto rbp = al_at_c<9>(info);
  const auto rbx = al_at_c<10>(info);
  const auto ps = [&]() -> AlVal {
    if (b == hb) {
      return xa_air_opt_lv_set_nth(
        xa_air_blk_params(blk),
        k,
        al_list(bpu, "f64", nullptr),
        int64_t{0},
        nullptr
      );
    } else {
      return xa_air_blk_params(blk);
    }
  }();
  const auto iv0 = xa_air_opt_lv_unbox_drop_i(
    xa_air_blk_insts(blk),
    int64_t{0},
    al_len(xa_air_blk_insts(blk)),
    al_at_c<13>(info),
    al_at_c<14>(info),
    nullptr
  );
  const auto iv = [&]() -> AlVal {
    if (b == pb) {
      return xa_air_opt_licm_vec_append(
        iv0,
        int64_t{0},
        al_len(iv0),
        al_list(
          xa_air_mk_inst(
            al_list(al_list(inu, "f64")),
            "l.load",
            al_list(
              al_list(al_sym("imm-type"), "f64"),
              al_at_c<11>(info),
              al_list(al_sym("imm-i"), int64_t{3})
            ),
            nullptr,
            nullptr,
            nullptr
          )
        ),
        nullptr
      );
    } else if ((rb >= int64_t{0}) && (b == rb)) {
      return xa_air_opt_licm_vec_append(
        iv0,
        int64_t{0},
        al_len(iv0),
        al_list(
          xa_air_mk_inst(
            al_list(al_list(rbp, "ptr")),
            "l.alloc",
            al_list(al_list(al_sym("imm-i"), int64_t{16}), al_list(al_sym("imm-i"), int64_t{4312})),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            nullptr,
            "l.store",
            al_list(
              al_list(al_sym("imm-type"), "f64"),
              al_list(al_sym("var"), rbp),
              al_list(al_sym("imm-i"), int64_t{8}),
              al_list(al_sym("var"), bpu)
            ),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            al_list(al_list(rbx, "val")),
            "l.tag",
            al_list(al_list(al_sym("var"), rbp), al_list(al_sym("imm-i"), int64_t{5})),
            nullptr,
            nullptr,
            nullptr
          )
        ),
        nullptr
      );
    } else {
      return iv0;
    }
  }();
  const auto tm0 = xa_air_blk_term(blk);
  const auto ta = al_if(al_is_null(tm0), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm0); });
  const auto tm = [&]() -> AlVal {
    if ((b == pb) && (!al_is_null(tm0))) {
      return xa_air_mk_term(
        xa_air_term_op(tm0),
        xa_air_opt_lv_unbox_rw_ta(ta, hnm, k, al_list(al_sym("var"), inu), nullptr),
        xa_air_term_src(tm0),
        xa_air_term_attrs(tm0)
      );
    } else if ((b == lb) && al_is_pair(ta) && al_truthy(xa_air_opt_loop_ref_p(al_head(ta)))) {
      return xa_air_opt_loop_jump(
        al_list(
          al_sym("blk-ref"),
          hnm,
          xa_air_opt_lv_set_nth(
            al_nth(int64_t{2}, al_head(ta)),
            k,
            al_at_c<12>(info),
            int64_t{0},
            nullptr
          )
        )
      );
    } else if ((rb >= int64_t{0}) && (b == rb) && (!al_is_null(tm0))) {
      return xa_air_mk_term(
        "ret",
        xa_air_opt_lv_unbox_rw_ret(
          ta,
          al_list(al_sym("var"), bp),
          al_list(al_sym("var"), rbx),
          nullptr
        ),
        xa_air_term_src(tm0),
        xa_air_term_attrs(tm0)
      );
    } else {
      return tm0;
    }
  }();
  return xa_air_mk_blk(b, xa_air_blk_name(blk), ps, iv, tm, xa_air_blk_attrs(blk));
}

/// Try Pattern 1A unboxing on header param `k` of canonical loop `lp` (`jump` or `br` preheader; optional exit `ret` rebox).
// local
[[nodiscard]] AlVal xa_air_opt_lv_unbox_1a_param(auto fn, auto fx, auto lp, auto hps, int64_t k) {
  if (al_is_null(hps)) {
    return nullptr;
  } else {
    const auto p = al_head(hps);
    const auto bp = al_nth(int64_t{0}, p);
    const auto pre = al_at_c<4>(lp);
    const auto blocks = al_at_c<0>(fx);
    const auto nb = al_len(blocks);
    const auto pblk = al_if(al_is_int(pre), [&]() { return al_vec_ref(blocks, pre); }, [&]() { return nullptr; });
    const auto ptm = al_if(al_is_null(pblk), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(pblk); });
    const auto ptop = al_if(al_is_null(ptm), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_term_op(ptm)); });
    const auto pre_arg = al_nth(k, al_at_c<7>(lp));
    const auto lat_arg = al_nth(k, al_at_c<6>(lp));
    const auto rnm = al_if(al_truthy(xa_air_opt_licm_var_p(lat_arg)), [&]() { return al_nth(int64_t{1}, lat_arg); }, [&]() { return nullptr; });
    const auto ok0 = al_and(
      al_equal(al_nth(int64_t{1}, p), "val"),
      [&]() -> AlVal {
        return al_and(
          (al_equal(ptop, "jump") || al_equal(ptop, "br")),
          [&]() -> AlVal {
            return al_and(
              xa_air_opt_licm_var_p(pre_arg),
              [&]() -> AlVal {
                return al_and(
                  (!al_is_null(rnm)),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_opt_loop_kind_p(
                        xa_air_opt_licm_facts_of(al_nth(int64_t{1}, pre_arg), al_at_c<2>(fx)),
                        "f64"
                      ),
                      [&]() -> AlVal {
                        return (xa_air_opt_lv_var_uses(blocks, int64_t{0}, nb, al_list(al_sym("var"), rnm), int64_t{0}) == int64_t{1});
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
    const auto bt = al_if(al_truthy(ok0), [&]() { return xa_air_opt_lv_box_triple(rnm, lp, fx); }, [&]() { return nullptr; });
    const auto lds = al_if(al_is_null(bt), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_f64_lds(blocks, int64_t{0}, nb, bp, AlMap{}); });
    const auto rb = al_if(al_is_null(lds), [&]() { return int64_t{-2}; }, [&]() { return xa_air_opt_lv_unbox_find_ret(blocks, int64_t{0}, nb, al_at_c<1>(lp), bp, int64_t{-1}); });
    const auto rb_ok = al_or(
      (rb < int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, al_at_c<0>(lp))), "lv-bce-fh"),
          [&]() -> AlVal {
            return xa_air_opt_lv_closed_or_trap_p(
              al_at_c<2>(lp),
              al_at_c<0>(lp),
              al_at_c<1>(lp),
              blocks,
              al_at_c<1>(fx)
            );
          }
        );
      }
    );
    const auto ok = al_and(
      (!al_is_null(lds)),
      [&]() -> AlVal {
        return al_and(
          (al_len(lds) > int64_t{0}),
          [&]() -> AlVal {
            return al_and(
              (!(rb == int64_t{-2})),
              [&]() -> AlVal {
                return al_and(
                  rb_ok,
                  [&]() -> AlVal {
                    return al_and(
                      (al_fx_add(al_len(lds), ((rb >= int64_t{0}) ? int64_t{1} : int64_t{0})) == xa_air_opt_lv_var_uses(blocks, int64_t{0}, nb, al_list(al_sym("var"), bp), int64_t{0})),
                      [&]() -> AlVal {
                        return al_and(
                          al_equal(xa_air_opt_licm_type_of(al_nth(int64_t{1}, al_nth(int64_t{1}, bt)), al_at_c<2>(fx)), "f64"),
                          [&]() -> AlVal {
                            return xa_air_opt_lv_facts_clean_p(
                              blocks,
                              int64_t{0},
                              nb,
                              al_put(al_put(al_put(AlMap{}, bp, true), rnm, true), al_nth(int64_t{0}, bt), true)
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
    if (!al_truthy(ok)) {
      return xa_air_opt_lv_unbox_1a_param(fn, fx, lp, al_tail(hps), al_fx_add(k, int64_t{1}));
    } else {
      const auto vt = al_at_c<2>(fx);
      const auto bpu = xa_air_opt_licm_fresh("lv_uf", "_", k, vt, AlMap{});
      const auto t1 = al_put(AlMap{}, bpu, true);
      const auto inu = xa_air_opt_licm_fresh("lv_ui", "_", k, vt, t1);
      const auto t2 = al_put(t1, inu, true);
      const auto rbp = xa_air_opt_licm_fresh("lv_up", "_", k, vt, t2);
      const auto rbx = xa_air_opt_licm_fresh("lv_ub", "_", k, vt, al_put(t2, rbp, true));
      const auto dd = al_put(al_put(lds, al_nth(int64_t{0}, bt), true), rnm, true);
      const auto sm = xa_air_opt_lv_unbox_sm(al_map_keys(lds), al_list(al_sym("var"), bpu), AlMap{});
      const auto info = std::vector<AlVal>{
        al_at_c<0>(lp),
        pre,
        al_at_c<3>(lp),
        rb,
        k,
        al_at_c<5>(lp),
        bp,
        bpu,
        inu,
        rbp,
        rbx,
        pre_arg,
        al_nth(int64_t{1}, bt),
        dd,
        al_nth(int64_t{0}, bt),
      };
      const auto blks1 = xa_air_opt_lv_unbox_1a_blks(blocks, int64_t{0}, nb, info, nullptr);
      const auto blks2 = xa_air_opt_apply_subst_blks(blks1, int64_t{0}, nb, sm, nullptr);
      const auto nfn = xa_air_opt_rebuild_fn(fn, blks2);
      if (al_truthy(xa_air_opt_loop_fn_ok_p(nfn))) {
        return nfn;
      } else {
        return nullptr;
      }
    }
  }
}

/// Build substitution map mapping every key in `ks` to `v`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_unbox_sm(auto ks, auto v, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    return xa_air_opt_lv_unbox_sm(al_tail(ks), v, al_put(m, al_head(ks), v));
  }
}

/// Map `xa-air-opt-lv-unbox-1a-blk` over `blocks[b..nb)`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_unbox_1a_blks(auto blocks, int64_t b, int64_t nb, auto info, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_air_opt_lv_unbox_1a_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      info,
      al_cons(xa_air_opt_lv_unbox_1a_blk(al_vec_ref(blocks, b), b, info), acc)
    );
  }
}

/// Count `(l.select c rnm cnm)` uses of `rnm = box(fv)` matching `unm`'s update in `lset`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_1b_sel_cnt(auto blocks, int64_t b, int64_t nb, auto rnm, auto fv, auto lset, auto fx, int64_t cnt) {
  if (b >= nb) {
    return cnt;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto c1 = xa_air_opt_lv_1b_sel_i(iv, int64_t{0}, al_len(iv), rnm, fv, lset, fx, cnt);
    return xa_air_opt_lv_1b_sel_cnt(blocks, al_fx_add(b, int64_t{1}), nb, rnm, fv, lset, fx, c1);
  }
}

/// Scan `iv[i..n)` for `l.select` instructions whose dst is in `lset` and whose condition/value match `unm`'s latch arg.
// local
[[nodiscard]] AlVal xa_air_opt_lv_1b_sel_i(auto iv, int64_t i, int64_t n, auto rnm, auto fv, auto lset, auto fx, int64_t cnt) {
  if (i >= n) {
    return cnt;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto dn = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return al_nth(int64_t{0}, al_head(ds)); }, [&]() { return nullptr; });
    const auto ent = [&]() -> AlVal {
      if ((!al_is_null(dn)) &&
        al_has(lset, dn) &&
        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.select") &&
        (xa_list_len(as) == int64_t{3})) {
        return al_get(lset, dn);
      } else {
        return nullptr;
      }
    }();
    const auto rt = (al_is_pair(ent) &&
      al_equal(al_nth(int64_t{1}, as), al_list(al_sym("var"), rnm)) &&
      al_equal(al_nth(int64_t{2}, as), al_list(al_sym("var"), al_nth(int64_t{0}, ent))));
    const auto rf = (al_is_pair(ent) &&
      al_equal(al_nth(int64_t{2}, as), al_list(al_sym("var"), rnm)) &&
      al_equal(al_nth(int64_t{1}, as), al_list(al_sym("var"), al_nth(int64_t{0}, ent))));
    const auto hit = al_and(
      al_or(rt, [&]() -> AlVal { return rf; }),
      [&]() -> AlVal {
        return xa_air_opt_lv_cache_sel_match_p(
          al_nth(int64_t{0}, as),
          rt,
          fv,
          al_nth(int64_t{1}, ent),
          al_nth(int64_t{2}, ent),
          fx
        );
      }
    );
    return xa_air_opt_lv_1b_sel_i(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      rnm,
      fv,
      lset,
      fx,
      al_if(al_truthy(hit), [&]() { return al_fx_add(cnt, int64_t{1}); }, [&]() { return cnt; })
    );
  }
}

/// Build map `lnm -> (cnm unm ula)` of single-use cache latch vars whose cache param `cnm` has only 3 total uses.
// local
[[nodiscard]] AlVal xa_air_opt_lv_1b_sets(auto cks, auto cm, auto hps, auto lp, auto blocks, auto nb, auto lset) {
  if (al_is_null(cks)) {
    return lset;
  } else {
    const auto ci = al_head(cks);
    const auto cnm = al_nth(int64_t{0}, al_nth(ci, hps));
    const auto ui = al_get(cm, ci);
    const auto la = al_nth(ci, al_at_c<6>(lp));
    const auto lnm = al_if(al_truthy(xa_air_opt_licm_var_p(la)), [&]() { return al_nth(int64_t{1}, la); }, [&]() { return nullptr; });
    const auto l1 = [&]() -> AlVal {
      if ((!al_is_null(lnm)) &&
        (xa_air_opt_lv_var_uses(blocks, int64_t{0}, nb, la, int64_t{0}) == int64_t{1}) &&
        (xa_air_opt_lv_var_uses(blocks, int64_t{0}, nb, al_list(al_sym("var"), cnm), int64_t{0}) == int64_t{3})) {
        return al_put(lset, lnm, al_list(cnm, al_nth(int64_t{0}, al_nth(ui, hps)), al_nth(ui, al_at_c<6>(lp))));
      } else {
        return lset;
      }
    }();
    return xa_air_opt_lv_1b_sets(al_tail(cks), cm, hps, lp, blocks, nb, l1);
  }
}

/// Try Pattern 1B lazy-cache `l.alloc` elimination on body blocks `bids` of loop `lp`: returns rewritten `fn` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_lv_unbox_1b_bids(auto bids, auto fn, auto fx, auto lp, auto lset) {
  if (al_is_null(bids)) {
    return nullptr;
  } else {
    const auto bid = al_head(bids);
    const auto blk = al_vec_ref(al_at_c<0>(fx), bid);
    const auto hit = xa_air_opt_lv_unbox_1b_scan(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      lp,
      fx,
      lset
    );
    if (al_is_null(hit)) {
      return xa_air_opt_lv_unbox_1b_bids(al_tail(bids), fn, fx, lp, lset);
    } else {
      const auto pnm = al_nth(int64_t{0}, hit);
      const auto rnm = al_nth(int64_t{1}, hit);
      const auto blocks = al_at_c<0>(fx);
      const auto nb = al_len(blocks);
      const auto nln = xa_air_opt_licm_fresh("lv_cn", "_", int64_t{0}, al_at_c<2>(fx), AlMap{});
      const auto dd = al_put(al_put(AlMap{}, pnm, true), rnm, true);
      const auto blks1 = xa_air_opt_lv_unbox_1b_blks(blocks, int64_t{0}, nb, bid, nln, dd, pnm, nullptr);
      const auto blks2 = xa_air_opt_apply_subst_blks(
        blks1,
        int64_t{0},
        nb,
        al_put(AlMap{}, rnm, al_list(al_sym("var"), nln)),
        nullptr
      );
      const auto nfn = xa_air_opt_rebuild_fn(fn, blks2);
      if (al_truthy(xa_air_opt_loop_fn_ok_p(nfn))) {
        return nfn;
      } else {
        return nullptr;
      }
    }
  }
}

/// Find a fresh `f64` box `rnm` in `iv[i..n)` used only in a matching cache-update `l.select`: `(list pnm rnm)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_lv_unbox_1b_scan(auto iv, int64_t i, int64_t n, auto lp, auto fx, auto lset) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto rnm = [&]() -> AlVal {
      if (al_is_pair(ds) &&
        al_is_null(al_tail(ds)) &&
        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.tag")) {
        return al_nth(int64_t{0}, al_head(ds));
      } else {
        return nullptr;
      }
    }();
    const auto bt = al_if(al_is_null(rnm), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_box_triple(rnm, lp, fx); });
    const auto blocks = al_at_c<0>(fx);
    const auto nb = al_len(blocks);
    const auto tu = al_if(al_is_null(bt), [&]() { return int64_t{0}; }, [&]() { return xa_air_opt_lv_var_uses(blocks, int64_t{0}, nb, al_list(al_sym("var"), rnm), int64_t{0}); });
    const auto su = [&]() -> AlVal {
      if (tu == int64_t{1}) {
        return xa_air_opt_lv_1b_sel_cnt(
          blocks,
          int64_t{0},
          nb,
          rnm,
          al_nth(int64_t{1}, bt),
          lset,
          fx,
          int64_t{0}
        );
      } else {
        return int64_t{-1};
      }
    }();
    if ((tu == int64_t{1}) &&
      (tu == su) &&
      al_truthy(xa_air_opt_lv_facts_clean_p(
        blocks,
        int64_t{0},
        nb,
        al_put(al_put(AlMap{}, al_nth(int64_t{0}, bt), true), rnm, true)
      ))) {
      return al_list(al_nth(int64_t{0}, bt), rnm);
    } else {
      return xa_air_opt_lv_unbox_1b_scan(iv, al_fx_add(i, int64_t{1}), n, lp, fx, lset);
    }
  }
}

/// Drop dead box triple and prepend `(= (nln val) (h.const nil))` into block `tbid` across `blocks[b..nb)`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_unbox_1b_blks(auto blocks, int64_t b, int64_t nb, int64_t tbid, auto nln, auto dd, auto pnm, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv0 = xa_air_opt_lv_unbox_drop_i(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      dd,
      pnm,
      nullptr
    );
    const auto iv = [&]() -> AlVal {
      if (b == tbid) {
        return xa_air_list_to_vec(
          al_cons(xa_air_mk_inst(
            al_list(al_list(nln, "val")),
            "h.const",
            al_list(al_list(al_sym("imm-nil"))),
            nullptr,
            nullptr,
            nullptr
          ), xa_air_opt_lv_vec_to_list(iv0, int64_t{0}, al_len(iv0), nullptr))
        );
      } else {
        return iv0;
      }
    }();
    return xa_air_opt_lv_unbox_1b_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      tbid,
      nln,
      dd,
      pnm,
      al_cons(xa_air_mk_blk(
        b,
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        iv,
        xa_air_blk_term(blk),
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Convert instruction vector `iv[i..n)` to a list.
// local
[[nodiscard]] AlVal xa_air_opt_lv_vec_to_list(auto iv, int64_t i, int64_t n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_lv_vec_to_list(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_vec_ref(iv, i), acc)
    );
  }
}

/// Try Pattern 1A or 1B unboxing across loop headers `hdrs`: returns rewritten `fn` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_lv_unbox_hdrs(auto hdrs, auto fn, auto fx) {
  if (al_is_null(hdrs)) {
    return nullptr;
  } else {
    const auto lp = xa_air_opt_loop_rec(al_head(hdrs), fx);
    const auto iv = al_if(al_is_null(lp), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_iv(lp, fx); });
    const auto hps = al_if(al_is_null(lp), [&]() { return nullptr; }, [&]() { return xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp))); });
    const auto r1 = al_if(al_is_null(lp), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_unbox_1a_param(fn, fx, lp, hps, int64_t{0}); });
    if (!al_is_null(r1)) {
      return r1;
    } else {
      const auto cm = al_if(al_is_null(lp), [&]() { return AlMap{}; }, [&]() { return xa_air_opt_lv_mv_cache_map(lp, iv, fx); });
      const auto lset = [&]() -> AlVal {
        if (al_len(cm) == int64_t{0}) {
          return nullptr;
        } else {
          return xa_air_opt_lv_1b_sets(
            al_map_keys(cm),
            cm,
            hps,
            lp,
            al_at_c<0>(fx),
            al_len(al_at_c<0>(fx)),
            AlMap{}
          );
        }
      }();
      const auto r2 = al_if((al_is_null(lset) || (al_len(lset) == int64_t{0})), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_unbox_1b_bids(al_at_c<2>(lp), fn, fx, lp, lset); });
      if (!al_is_null(r2)) {
        return r2;
      } else {
        return xa_air_opt_lv_unbox_hdrs(al_tail(hdrs), fn, fx);
      }
    }
  }
}

/// Unbox loop-carried boxed-`f64` accumulators (Pattern 1A) and `raw-mv` lazy-cache boxes (Pattern 1B), up to `rem` rounds.
[[nodiscard]] AlVal xa_air_opt_lv_unbox_f64_fn(auto fn, int64_t rem) {
  const auto fx = al_if(((rem <= int64_t{0}) || (al_len(xa_air_fn_blocks(fn)) > int64_t{400})), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_fcx(fn); });
  if (al_is_null(fx)) {
    return fn;
  } else {
    const auto nfn = xa_air_opt_lv_unbox_hdrs(
      xa_air_opt_licm_headers(al_at_c<4>(fx), al_at_c<6>(fx), nullptr),
      fn,
      fx
    );
    if (al_is_null(nfn)) {
      return fn;
    } else {
      return xa_air_opt_lv_unbox_f64_fn(nfn, al_fx_sub(rem, int64_t{1}));
    }
  }
}

/// Sum invariant offset list `invs` via `l.add.ovf`: returns `(list mo ovfs ms)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_fr_sum_invs(auto invs, auto lp, auto fx, auto am, auto ms, auto cur, auto ovfs) {
  if (al_is_null(invs)) {
    return al_list(cur, ovfs, ms);
  } else {
    const auto m = xa_air_opt_loop_mat(al_head(invs), lp, fx, am, ms, int64_t{0});
    if (al_is_null(m)) {
      return nullptr;
    } else if (al_is_null(cur)) {
      return xa_air_opt_lv_fr_sum_invs(al_tail(invs), lp, fx, am, al_tail(m), al_head(m), ovfs);
    } else {
      const auto ad = xa_air_opt_loop_emit2(
        al_tail(m),
        "lv_mo",
        "i64",
        "lv_mv",
        "b1",
        "l.add.ovf",
        al_list(cur, al_head(m)),
        fx
      );
      return xa_air_opt_lv_fr_sum_invs(
        al_tail(invs),
        lp,
        fx,
        am,
        al_nth(int64_t{2}, ad),
        al_nth(int64_t{0}, ad),
        al_cons(al_nth(int64_t{1}, ad), ovfs)
      );
    }
  }
}

/// Emit bounds/overflow guards for each load `(base . invs)` in `lds`: `(list conds lmap ms)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_fr_chk_lds(auto lds, auto x0, auto hlim, auto iv, auto lp, auto fx, auto am, auto conds, auto lmap, auto ms) {
  if (al_is_null(lds)) {
    return al_list(conds, lmap, ms);
  } else {
    const auto lk = al_head(lds);
    const auto mb = xa_air_opt_loop_mat(al_head(lk), lp, fx, am, ms, int64_t{0});
    const auto pval = al_at_c<2>(iv);
    if (al_is_null(mb)) {
      return nullptr;
    } else {
      const auto ln = xa_air_opt_loop_emit(
        al_tail(mb),
        "lv_ln",
        "i64",
        "l.load",
        al_list(
          al_list(al_sym("imm-type"), "i64"),
          al_head(mb),
          al_list(al_sym("imm-i"), int64_t{3})
        ),
        fx
      );
      const auto lm = [&]() -> AlVal {
        if (al_truthy(pval)) {
          return xa_air_opt_loop_emit(
            al_tail(ln),
            "lv_l8",
            "i64",
            "l.shl",
            al_list(al_head(ln), al_list(al_sym("imm-i"), int64_t{3})),
            fx
          );
        } else {
          return ln;
        }
      }();
      if (al_is_null(al_tail(lk))) {
        const auto c0 = xa_air_opt_loop_emit(
          al_tail(lm),
          "lv_g0",
          "b1",
          "l.ge",
          al_list(x0, al_list(al_sym("imm-i"), int64_t{0})),
          fx
        );
        const auto c1 = xa_air_opt_loop_emit(al_tail(c0), "lv_lt", "b1", "l.lt", al_list(hlim, al_head(lm)), fx);
        return xa_air_opt_lv_fr_chk_lds(
          al_tail(lds),
          x0,
          hlim,
          iv,
          lp,
          fx,
          am,
          al_cons(al_head(c1), al_cons(al_head(c0), conds)),
          al_put(lmap, al_str(lk), al_cons(al_head(mb), nullptr)),
          al_tail(c1)
        );
      } else {
        const auto sm = xa_air_opt_lv_fr_sum_invs(al_tail(lk), lp, fx, am, al_tail(lm), nullptr, nullptr);
        if (al_is_null(sm)) {
          return nullptr;
        } else {
          const auto mo = al_nth(int64_t{0}, sm);
          const auto lo = xa_air_opt_loop_emit2(
            al_nth(int64_t{2}, sm),
            "lv_lo",
            "i64",
            "lv_o0",
            "b1",
            "l.add.ovf",
            al_list(mo, x0),
            fx
          );
          const auto hi = xa_air_opt_loop_emit2(
            al_nth(int64_t{2}, lo),
            "lv_hi",
            "i64",
            "lv_o1",
            "b1",
            "l.add.ovf",
            al_list(mo, hlim),
            fx
          );
          const auto ovfs = al_cons(al_nth(int64_t{1}, hi), al_cons(al_nth(int64_t{1}, lo), al_nth(int64_t{1}, sm)));
          const auto nf = xa_air_opt_lv_u_noflags(ovfs, al_nth(int64_t{2}, hi), fx, conds);
          const auto c0 = xa_air_opt_loop_emit(
            al_tail(nf),
            "lv_g0",
            "b1",
            "l.ge",
            al_list(al_nth(int64_t{0}, lo), al_list(al_sym("imm-i"), int64_t{0})),
            fx
          );
          const auto c1 = xa_air_opt_loop_emit(
            al_tail(c0),
            "lv_lt",
            "b1",
            "l.lt",
            al_list(al_nth(int64_t{0}, hi), al_head(lm)),
            fx
          );
          const auto al = [&]() -> AlVal {
            if (al_truthy(pval)) {
              const auto an = xa_air_opt_loop_emit(
                al_tail(c1),
                "lv_an",
                "i64",
                "l.and",
                al_list(al_nth(int64_t{0}, lo), al_list(al_sym("imm-i"), int64_t{7})),
                fx
              );
              const auto az = xa_air_opt_loop_emit(
                al_tail(an),
                "lv_az",
                "b1",
                "l.eq",
                al_list(al_head(an), al_list(al_sym("imm-i"), int64_t{0})),
                fx
              );
              return al_cons(al_cons(al_head(az), al_cons(al_head(c1), al_cons(al_head(c0), al_head(nf)))), al_tail(az));
            } else {
              return al_cons(al_cons(al_head(c1), al_cons(al_head(c0), al_head(nf))), al_tail(c1));
            }
          }();
          const auto mob = [&]() -> AlVal {
            if (al_truthy(pval)) {
              return al_cons(mo, al_tail(al));
            } else {
              return xa_air_opt_loop_emit(
                al_tail(al),
                "lv_mb",
                "i64",
                "l.shl",
                al_list(mo, al_list(al_sym("imm-i"), int64_t{3})),
                fx
              );
            }
          }();
          return xa_air_opt_lv_fr_chk_lds(
            al_tail(lds),
            x0,
            hlim,
            iv,
            lp,
            fx,
            am,
            al_head(al),
            al_put(lmap, al_str(lk), al_cons(al_head(mb), al_head(mob))),
            al_tail(mob)
          );
        }
      }
    }
  }
}

/// Materialize & broadcast invariant `f64` scalar leaves `scs` into `smap` at `(vec f64 2)`: `(smap . ms)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_fr_bcast(auto scs, auto vty, auto lp, auto fx, auto am, auto smap, auto ms) {
  if (al_is_null(scs)) {
    return al_cons(smap, ms);
  } else {
    const auto sc = al_head(scs);
    const auto m = [&]() -> AlVal {
      if (al_equal(xa_air_opt_loop_def_op(sc, fx), "l.bitcast") &&
        (xa_list_len(xa_air_opt_loop_def_args(sc, fx)) == int64_t{2}) &&
        al_is_int(xa_air_opt_loop_imm(al_nth(int64_t{1}, xa_air_opt_loop_def_args(sc, fx))))) {
        return xa_air_opt_loop_emit(
          ms,
          "lv_kf",
          "f64",
          "l.bitcast",
          xa_air_opt_loop_def_args(sc, fx),
          fx
        );
      } else {
        return xa_air_opt_loop_mat(sc, lp, fx, am, ms, int64_t{0});
      }
    }();
    if (al_is_null(m)) {
      return nullptr;
    } else {
      const auto vb = xa_air_opt_loop_emit(
        al_tail(m),
        "lv_vs",
        vty,
        "v.broadcast",
        al_list(al_list(al_sym("imm-type"), vty), al_head(m)),
        fx
      );
      return xa_air_opt_lv_fr_bcast(
        al_tail(scs),
        vty,
        lp,
        fx,
        am,
        al_put(smap, al_str(sc), al_head(vb)),
        al_tail(vb)
      );
    }
  }
}

/// Finds the unique non-IV header parameter index modified on the latch edge of `lp`, or -1.
// local
[[nodiscard]] int64_t xa_air_opt_lv_beq_sel_aidx(auto hps, int64_t j, int64_t iv_idx, auto largs, int64_t found) {
  if (al_is_null(hps)) {
    return found;
  } else if ((j == iv_idx) ||
    al_equal(al_head(largs), al_list(al_sym("var"), al_nth(int64_t{0}, al_head(hps))))) {
    return xa_air_opt_lv_beq_sel_aidx(
      al_tail(hps),
      al_fx_add(j, int64_t{1}),
      iv_idx,
      al_tail(largs),
      found
    );
  } else if (found >= int64_t{0}) {
    return int64_t{-1};
  } else {
    return xa_air_opt_lv_beq_sel_aidx(
      al_tail(hps),
      al_fx_add(j, int64_t{1}),
      iv_idx,
      al_tail(largs),
      j
    );
  }
}

/// Recognizes a 2-block if-converted (`l.select`) byte-equal-count loop: returns `#(src tgt tagged-cmp off loff acc-idx acc-val)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_match_beq_sel(auto lp, auto iv, auto fx, auto tblk, auto tterm) {
  const auto hps = xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp)));
  const auto aidx = [&]() -> AlVal {
    if ((!al_is_null(tblk)) &&
      al_truthy(xa_air_opt_lv_pure_blk_p(tblk)) &&
      (!al_is_null(tterm)) &&
      al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tterm)), "jump") &&
      al_equal(xa_air_opt_lv_mem_counts(
        xa_air_blk_insts(tblk),
        int64_t{0},
        al_len(xa_air_blk_insts(tblk)),
        int64_t{0},
        int64_t{0}
      ), al_cons(int64_t{1}, int64_t{0}))) {
      return xa_air_opt_lv_beq_sel_aidx(hps, int64_t{0}, al_at_c<0>(iv), al_at_c<6>(lp), int64_t{-1});
    } else {
      return int64_t{-1};
    }
  }();
  if (aidx < int64_t{0}) {
    return nullptr;
  } else {
    const auto hp = al_nth(aidx, hps);
    const auto anm = al_nth(int64_t{0}, hp);
    const auto aty = al_nth(int64_t{1}, hp);
    const auto aval = al_equal(aty, "val");
    const auto la = al_nth(aidx, al_at_c<6>(lp));
    const auto sa = al_if(al_equal(xa_air_opt_loop_def_op(la, fx), "l.select"), [&]() { return xa_air_opt_loop_def_args(la, fx); }, [&]() { return nullptr; });
    const auto cop = al_if((al_is_pair(sa) && (xa_list_len(sa) == int64_t{3})), [&]() { return xa_air_opt_loop_def_op(al_nth(int64_t{0}, sa), fx); }, [&]() { return ""; });
    const auto inc = [&]() -> AlVal {
      if (al_equal(cop, "l.eq") && al_equal(al_nth(int64_t{2}, sa), al_list(al_sym("var"), anm))) {
        return al_nth(int64_t{1}, sa);
      } else if (al_equal(cop, "l.ne") && al_equal(al_nth(int64_t{1}, sa), al_list(al_sym("var"), anm))) {
        return al_nth(int64_t{2}, sa);
      } else {
        return nullptr;
      }
    }();
    const auto eqa = al_if(al_is_null(inc), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_def_args(al_nth(int64_t{0}, sa), fx); });
    const auto ok2 = (al_is_pair(eqa) && (xa_list_len(eqa) == int64_t{2}));
    const auto b0 = al_if(al_truthy(ok2), [&]() { return xa_air_opt_lv_byte_op(al_nth(int64_t{0}, eqa), "u8-vec", int64_t{11}, lp, iv, fx); }, [&]() { return nullptr; });
    const auto b1 = al_if((al_truthy(ok2) && al_is_null(b0)), [&]() { return xa_air_opt_lv_byte_op(al_nth(int64_t{0}, eqa), "string", int64_t{14}, lp, iv, fx); }, [&]() { return nullptr; });
    const auto b2 = al_if((al_truthy(ok2) && al_is_null(b0) && al_is_null(b1)), [&]() { return xa_air_opt_lv_byte_op(al_nth(int64_t{1}, eqa), "u8-vec", int64_t{11}, lp, iv, fx); }, [&]() { return nullptr; });
    const auto b3 = al_if((al_truthy(ok2) && al_is_null(b0) && al_is_null(b1) && al_is_null(b2)), [&]() { return xa_air_opt_lv_byte_op(al_nth(int64_t{1}, eqa), "string", int64_t{14}, lp, iv, fx); }, [&]() { return nullptr; });
    const auto bt = [&]() -> AlVal {
      if (!al_is_null(b0)) {
        return b0;
      } else if (!al_is_null(b1)) {
        return b1;
      } else if (!al_is_null(b2)) {
        return b2;
      } else {
        return b3;
      }
    }();
    const auto str_p = ((!al_is_null(b1)) || (!al_is_null(b3)));
    const auto tgt = al_if(((!al_is_null(b0)) || (!al_is_null(b1))), [&]() { return al_nth(int64_t{1}, eqa); }, [&]() { return al_nth(int64_t{0}, eqa); });
    if ((!al_is_null(bt)) &&
      al_truthy(xa_air_opt_loop_inv_i64_p(tgt, lp, fx)) &&
      (al_equal(aty, "i64") ||
        (al_truthy(aval) && al_truthy(xa_air_opt_loop_fix_param_p(anm, lp, fx)))) &&
      al_equal(xa_air_opt_loop_plain_step(inc, anm, aval, fx), (al_truthy(aval) ? int64_t{8} : int64_t{1}))) {
      return std::vector<AlVal>{
        al_head(bt),
        tgt,
        al_tail(bt),
        (al_truthy(str_p) ? int64_t{14} : int64_t{11}),
        (al_truthy(str_p) ? int64_t{6} : int64_t{3}),
        aidx,
        aval,
      };
    } else {
      return nullptr;
    }
  }
}

