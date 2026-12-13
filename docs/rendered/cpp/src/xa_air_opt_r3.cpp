// [Alien pure view (cpp) | 305 fns, 0 structs | 0 effectful]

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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_air_r3u_term_ok(auto ops, auto hname, int64_t pos, auto iv, auto iv_bits, auto fw_m);
[[nodiscard]] AlVal xa_air_r3u_co_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto off_m, auto off_sar_m);
[[nodiscard]] AlVal xa_air_r3u_rw_tops(auto ops, auto hname, int64_t pos, int64_t b, auto ext_m, auto fw_m, auto acc);
[[nodiscard]] AlVal xa_air_r3sd_uinsts(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto idom, auto um);
[[nodiscard]] AlVal xa_air_r3_ptw_blk_tc_p(std::vector<AlVal> blks, int64_t b, int64_t nb, auto twin_nm);
[[nodiscard]] int64_t xa_air_fn_params_len(auto fn);
[[nodiscard]] AlVal xa_air_opt_r2_post_mod_loop(auto fns, auto acc);
[[nodiscard]] AlVal xa_air_opt_r3_sink_dom_fn(auto fn);
[[nodiscard]] AlVal xa_air_r3ul_match_clamp(auto ks, auto gt_m, auto lt_m);
[[nodiscard]] AlVal xa_air_opt_r3_split_dom_ule_fn(auto fn);
[[nodiscard]] AlVal xa_air_r3lp_hdr_push(auto ks, int64_t p, std::vector<AlVal> blks, auto pc, auto def_m, auto vt, auto nn_m, auto l1, auto wl);
[[nodiscard]] AlVal xa_air_r3lp_eq_cis(std::vector<AlVal> iv, int64_t i, int64_t n, auto lp_m, auto eqm, auto chg);
[[nodiscard]] AlVal xa_air_r3lp_len_fact(auto fs);
[[nodiscard]] AlVal xa_air_r3lp_init_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto acc);
[[nodiscard]] AlVal xa_air_r3lp_prop_cis(std::vector<AlVal> iv, int64_t i, int64_t n, auto lp_m, auto lmap, auto chg);
[[nodiscard]] AlVal xa_air_r3lp_rw_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto lmap, auto acc, auto chg);
[[nodiscard]] AlVal xa_air_r3lp_scan_c_fns(auto fns, auto cs_m, auto bad_m);
[[nodiscard]] AlVal xa_air_r3lp_eds_in_eqm_p(auto eds, auto eqm);
[[nodiscard]] AlVal xa_air_opt_r3_prop_len_ret_fns_data(auto fns, auto mod_data);
[[nodiscard]] AlVal xa_air_r3lp_map_fns(auto fns, auto lp_m, auto acc, auto chg);
[[nodiscard]] AlVal xa_air_r3ds_kill_k(auto ks, auto lm, auto base, auto idx, int64_t off, auto acc);
[[nodiscard]] AlVal xa_air_r3ds_pure_op_p(auto op);
[[nodiscard]] AlVal xa_air_r3ds_collect_blk(std::vector<AlVal> iv, int64_t i, int64_t n, auto lm, auto sx_m, auto tr_m);
[[nodiscard]] AlVal xa_air_opt_r3_dead_storex_fn(auto fn);
[[nodiscard]] AlVal xa_air_r3ic_build_kids(int64_t b, int64_t nb, auto idom, auto acc);
[[nodiscard]] AlVal xa_air_opt_r3_fold_i32_cmp_fn(auto fn);
[[nodiscard]] AlVal xa_air_r3pf_check_targs(auto tas, auto top, auto self_p, auto mnm, std::vector<AlVal> iv, int64_t pidx, auto bnm, int64_t off, auto vt, int64_t hits, int64_t miss);
[[nodiscard]] AlVal xa_air_opt_r3_pred_st_fwd_fn(auto fn);
[[nodiscard]] AlVal xa_air_r3ds3_op_mul8_p(auto op, auto def_m, auto vt, int64_t fuel);
[[nodiscard]] AlVal xa_air_opt_r3_dom_sar3_fn(auto fn);
[[nodiscard]] AlVal xa_air_opt_r3_wrap_cse_fn(auto fn);
[[nodiscard]] AlVal xa_air_opt_r3_fix_i32_param_fn(auto fn);
[[nodiscard]] AlVal xa_air_opt_r3_ipa_i32_pwf_fns_data(auto fns, auto mod_data);
[[nodiscard]] AlVal xa_air_r3wg_scan_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto base, auto lk, auto def_m, auto len_m, int64_t cnt, int64_t kmin, int64_t kmax);
[[nodiscard]] AlVal xa_air_opt_r3_win_guard_fn(auto fn);
[[nodiscard]] AlVal xa_air_r3us_b54_p(auto v, auto def_m, auto vt);
[[nodiscard]] AlVal xa_air_r3us_sw_ps(auto ps, int64_t j, auto bname, std::vector<AlVal> blocks, int64_t nb, auto sw_m, auto dom_w, auto idom);
[[nodiscard]] AlVal xa_air_r3us_eds_maxw(auto eds, auto pn, auto sw_m, auto dom_w, auto idom, int64_t nb, int64_t mw, auto got);
[[nodiscard]] AlVal xa_air_r3us_sw_is(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto sw_m, auto dom_w, auto idom, int64_t nb, auto def_m, auto len_m, auto vt);
[[nodiscard]] AlVal xa_air_r3us_shl3_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto want, auto rev, auto m);
[[nodiscard]] AlVal xa_air_r3us_hvb_blks(std::vector<AlVal> blocks, int64_t h, int64_t nb, auto preds_m, auto hm, auto idom, auto rn, auto it, auto prep_m, auto sub_m, auto drop_m, auto chg);
[[nodiscard]] AlVal xa_air_r3us_hvb_ps(auto ps, int64_t h, auto body, std::vector<AlVal> blocks, int64_t nb, auto idom, auto prep_m, auto sub_m, auto drop_m, auto chg);
[[nodiscard]] AlVal xa_air_r3us_hvb_find(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t h, auto body, auto pn, auto idom, auto acc, auto in_b);
[[nodiscard]] AlVal xa_air_r3us_hvb_is(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto pn, auto acc);
[[nodiscard]] AlVal xa_air_r3us_hvb_pick(auto ds, int64_t h, auto best);
[[nodiscard]] AlVal xa_air_r3us_hvb_subs(auto ds, auto kn, auto sub_m);
[[nodiscard]] AlVal xa_air_r3us_hvb_apply(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto prep_m, auto sub_m, auto drop_m, auto acc);
[[nodiscard]] AlVal xa_air_r3us_hvb_flt(std::vector<AlVal> iv, int64_t i, int64_t n, auto sub_m, auto drop_m, auto acc);
[[nodiscard]] AlVal xa_air_r3ss_ei_scan(auto fn, std::vector<AlVal> blocks, int64_t b, int64_t nb, auto idom, auto it, auto frefs, auto vt);
[[nodiscard]] AlVal xa_air_r3ss_ei_part(auto ps, int64_t j, int64_t b, auto bn, std::vector<AlVal> blocks, int64_t nb, auto idom, auto frefs, auto vt, auto dm, auto sm, auto kept);
[[nodiscard]] AlVal xa_air_r3ss_ei_same(auto eds, auto pn, auto cur);
[[nodiscard]] AlVal xa_air_r3ss_drop_edges(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto bn, auto dm, auto acc);
[[nodiscard]] AlVal xa_air_r3ss_drop_ops(auto ops, auto bn, auto dm, auto acc);
[[nodiscard]] AlVal xa_air_r3ss_flt(auto xs, int64_t j, auto m, auto neg, auto acc);
[[nodiscard]] AlVal xa_air_r3ss_cu_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto p_idx, auto in_t, auto in_f, auto lt, auto lf);
[[nodiscard]] AlVal xa_air_r3ss_cu_ops(auto ops, auto p_idx, auto in_t, auto in_f, auto lt, auto lf);
[[nodiscard]] AlVal xa_air_r3ss_rm_lh(auto at, auto acc);
[[nodiscard]] AlVal xa_air_r3mb_pure_body_p(auto bids, std::vector<AlVal> blocks);
[[nodiscard]] AlVal xa_air_r3mb_pure_iv_p(std::vector<AlVal> iv, int64_t i, int64_t n);
[[nodiscard]] AlVal xa_air_r3mb_da_add(auto cop, auto cas, auto on_t, auto len_m, auto km);
[[nodiscard]] AlVal xa_air_r3mb_da_fold_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto km, auto def_m, auto acc, auto chg);
[[nodiscard]] AlVal xa_air_r3mb_da_hdrs(auto hdrs, std::vector<AlVal> blocks, int64_t nb, auto preds_m, auto hm, auto bi, auto idom, auto pc, auto rn, auto def_m, auto len_m, auto edits, auto chg);
[[nodiscard]] AlVal xa_air_r3mb_cmp_blk(int64_t b, auto hps, std::vector<AlVal> blocks, auto bi, auto body, auto def_m);
[[nodiscard]] AlVal xa_air_r3mb_scan_is(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto sp, auto idx, auto lv, auto idom, int64_t nb, auto def_m, auto acc);
[[nodiscard]] AlVal xa_air_r3mb_fold_is(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto sp, auto idom, int64_t nb, auto def_m, auto acc);
[[nodiscard]] AlVal xa_air_r3mb_all_slots(auto ps, int64_t j, auto m);
[[nodiscard]] int64_t xa_air_r3ml_scan_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto mode, int64_t acc);
[[nodiscard]] int64_t xa_air_r3ml_scan_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto mode, int64_t acc);
[[nodiscard]] AlVal xa_air_opt_r3_ml_loop_fn(auto fn);
[[nodiscard]] AlVal xa_air_opt_r3_drop_dup_bce_fn(auto fn);

// local
[[nodiscard]] AlVal xa_air_r3u_const_fix(auto op, auto def_m, auto vt) {
  if (!(al_eq(xa_air_v_op_tag(op), al_sym("var")))) {
    return nullptr;
  } else {
    const auto vn = xa_air_v_op_arg1(op);
    const auto ins = al_get(def_m, vn);
    if ((!al_is_null(ins)) &&
      al_equal(al_str(xa_air_inst_op(ins)), "h.const") &&
      al_is_pair(xa_air_inst_args(ins)) &&
      al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(ins))), al_sym("imm-i"))) {
      const auto k = xa_air_v_op_arg1(al_head(xa_air_inst_args(ins)));
      if (al_truthy(xa_air_s3_fixnum_p(k)) &&
        (k >= int64_t{-1000000000}) &&
        (k <= int64_t{1000000000})) {
        return k;
      } else {
        return nullptr;
      }
    } else {
      const auto fs = xa_air_v_val_facts(vn, vt);
      const auto rg = al_if(al_truthy(xa_air_opt_tags_has_p(fs, "fix")), [&]() { return xa_air_opt_bw_range_fact(fs); }, [&]() { return nullptr; });
      if ((!al_is_null(rg)) &&
        al_truthy(xa_air_s3_fixnum_p(al_head(rg))) &&
        al_equal(al_head(rg), al_tail(rg)) &&
        (al_head(rg) >= int64_t{-1000000000}) &&
        (al_head(rg) <= int64_t{1000000000})) {
        return al_head(rg);
      } else {
        return nullptr;
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3u_part_edges(auto eds, int64_t hbid, auto idom, int64_t nb, auto def_m, auto vt, auto exts, auto backs) {
  if (al_is_null(eds)) {
    if (al_is_null(exts) || al_is_null(backs)) {
      return nullptr;
    } else {
      return al_cons(exts, backs);
    }
  } else {
    const auto e = al_head(eds);
    const auto pb = al_head(e);
    const auto op = al_tail(e);
    if (al_truthy(xa_air_r1_dom_p(hbid, pb, idom, nb))) {
      return xa_air_r3u_part_edges(al_tail(eds), hbid, idom, nb, def_m, vt, exts, al_cons(e, backs));
    } else {
      const auto k = xa_air_r3u_const_fix(op, def_m, vt);
      if (al_is_null(k)) {
        return nullptr;
      } else {
        return xa_air_r3u_part_edges(
          al_tail(eds),
          hbid,
          idom,
          nb,
          def_m,
          vt,
          al_cons(al_cons(pb, k), exts),
          backs
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3u_match_backs(auto backs, auto iv_bits, auto def_m, auto ucnt_m, auto fw_m, auto add_m) {
  if (al_is_null(backs)) {
    return al_cons(fw_m, add_m);
  } else {
    const auto op = al_tail(al_head(backs));
    if (!(al_eq(xa_air_v_op_tag(op), al_sym("var")))) {
      return nullptr;
    } else {
      const auto bv = xa_air_v_op_arg1(op);
      const auto fi = al_get(def_m, bv);
      const auto fas = [&]() -> AlVal {
        if ((!al_is_null(fi)) &&
          al_equal(al_str(xa_air_inst_op(fi)), "l.fix.word") &&
          al_is_null(xa_air_inst_facts(fi))) {
          return xa_air_inst_args(fi);
        } else {
          return nullptr;
        }
      }();
      const auto av = [&]() -> AlVal {
        if (al_is_pair(fas) &&
          al_is_null(al_tail(fas)) &&
          al_eq(xa_air_v_op_tag(al_head(fas)), al_sym("var"))) {
          return xa_air_v_op_arg1(al_head(fas));
        } else {
          return nullptr;
        }
      }();
      const auto ai = al_if(((!al_is_null(av)) && al_equal(al_get(ucnt_m, av), int64_t{1})), [&]() { return al_get(def_m, av); }, [&]() { return nullptr; });
      const auto aas = [&]() -> AlVal {
        if ((!al_is_null(ai)) &&
          al_equal(al_str(xa_air_inst_op(ai)), "l.add") &&
          al_is_null(xa_air_inst_facts(ai)) &&
          al_truthy(xa_air_r2jt_attrs_ok_p(xa_air_inst_attrs(ai)))) {
          return xa_air_inst_args(ai);
        } else {
          return nullptr;
        }
      }();
      const auto st8 = [&]() -> AlVal {
        if ((xa_list_len(aas) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, aas)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, aas)), iv_bits) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, aas)), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, aas))))) {
          return xa_air_v_op_arg1(al_nth(int64_t{1}, aas));
        } else {
          return int64_t{-1};
        }
      }();
      const auto stp = al_if(((st8 > int64_t{0}) && (st8 <= int64_t{8192}) && ((st8 & int64_t{7}) == int64_t{0})), [&]() { return al_shr(st8, int64_t{3}); }, [&]() { return int64_t{-1}; });
      if (stp <= int64_t{0}) {
        return nullptr;
      } else {
        return xa_air_r3u_match_backs(
          al_tail(backs),
          iv_bits,
          def_m,
          ucnt_m,
          al_put(fw_m, bv, av),
          al_put(add_m, av, stp)
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3u_hdr_bound_ok(auto hblk, auto iv_bits, [[maybe_unused]] int64_t hbid, auto blocks, auto blkidx, [[maybe_unused]] auto idom, [[maybe_unused]] int64_t nb) {
  const auto tm = xa_air_blk_term(hblk);
  const auto is = xa_air_blk_insts(hblk);
  if (al_is_null(tm) ||
    (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
    (al_len(is) < int64_t{2})) {
    return nullptr;
  } else {
    const auto tas = xa_air_term_args(tm);
    const auto ci = al_vec_ref(is, al_fx_sub(al_len(is), int64_t{1}));
    const auto cop = al_str(xa_air_inst_op(ci));
    const auto cas = xa_air_inst_args(ci);
    const auto cds = xa_air_inst_dsts(ci);
    const auto ok = al_and(
      (al_equal(cop, "l.gt") || al_equal(cop, "l.ge")),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(cds),
          [&]() -> AlVal {
            return al_and(
              al_is_null(al_tail(cds)),
              [&]() -> AlVal {
                return al_and(
                  (xa_list_len(cas) == int64_t{2}),
                  [&]() -> AlVal {
                    return al_and(
                      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")),
                      [&]() -> AlVal {
                        return al_and(
                          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, cas)), iv_bits),
                          [&]() -> AlVal {
                            return al_and(
                              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i")),
                              [&]() -> AlVal {
                                return al_and(
                                  xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, cas))),
                                  [&]() -> AlVal {
                                    return ((xa_air_v_op_arg1(al_nth(int64_t{1}, cas)) >= int64_t{0}) &&
                                      (xa_air_v_op_arg1(al_nth(int64_t{1}, cas)) <= int64_t{8000000000LL}) &&
                                      ((xa_air_v_op_arg1(al_nth(int64_t{1}, cas)) & int64_t{7}) == int64_t{0}) &&
                                      (xa_list_len(tas) >= int64_t{3}) &&
                                      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
                                      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, tas)), xa_air_v_dst_name(al_head(cds))) &&
                                      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")));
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
    const auto ebid = al_if(al_truthy(ok), [&]() { return al_get(blkidx, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas)))); }, [&]() { return nullptr; });
    const auto etm = al_if(al_is_null(ebid), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(al_vec_ref(blocks, ebid)); });
    return ((!al_is_null(etm)) && al_equal(al_str(xa_air_term_op(etm)), "ret"));
  }
}

// local
[[nodiscard]] AlVal xa_air_r3u_chk_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto iv, auto iv_bits, auto fw_m, auto add_m, auto ucnt_m, auto sar_m, auto off_m, auto cmp_m) {
  if (i >= n) {
    return al_list(sar_m, off_m, cmp_m);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto one = (al_is_pair(ds) && al_is_null(al_tail(ds)));
    const auto dn = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return ""; });
    const auto use_iv = (!(al_truthy(xa_air_r2u_no_esc_ops(as, al_put(AlMap{}, iv, true)))));
    const auto use_vb = (!(al_truthy(xa_air_r2u_no_esc_ops(as, al_put(AlMap{}, iv_bits, true)))));
    const auto use_fw = (!(al_truthy(xa_air_r2u_no_esc_ops(as, fw_m))));
    if (al_truthy(use_fw)) {
      return nullptr;
    } else if (al_truthy(use_iv)) {
      if (al_truthy(one) && al_equal(op, "l.val.bits") && al_equal(dn, iv_bits)) {
        return xa_air_r3u_chk_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          iv,
          iv_bits,
          fw_m,
          add_m,
          ucnt_m,
          sar_m,
          off_m,
          cmp_m
        );
      } else {
        return nullptr;
      }
    } else if (!al_truthy(use_vb)) {
      return xa_air_r3u_chk_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        iv,
        iv_bits,
        fw_m,
        add_m,
        ucnt_m,
        sar_m,
        off_m,
        cmp_m
      );
    } else if (al_has(add_m, dn)) {
      return xa_air_r3u_chk_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        iv,
        iv_bits,
        fw_m,
        add_m,
        ucnt_m,
        sar_m,
        off_m,
        cmp_m
      );
    } else if (al_truthy(one) &&
      al_equal(op, "l.sar") &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), iv_bits) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3})) {
      return xa_air_r3u_chk_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        iv,
        iv_bits,
        fw_m,
        add_m,
        ucnt_m,
        al_put(sar_m, dn, true),
        off_m,
        cmp_m
      );
    } else if (al_truthy(one) &&
      (al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      al_equal(al_get(ucnt_m, dn), int64_t{1}) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), iv_bits) &&
      ((al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
          (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{-8000000000LL}) &&
          (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{8000000000LL}) &&
          ((xa_air_v_op_arg1(al_nth(int64_t{1}, as)) & int64_t{7}) == int64_t{0})) ||
        (al_equal(op, "l.add") &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), iv_bits)))) {
      const auto kind = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")), [&]() { return al_sym("dbl"); }, [&]() { return al_cons(op, al_div(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{8})); });
      return xa_air_r3u_chk_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        iv,
        iv_bits,
        fw_m,
        add_m,
        ucnt_m,
        sar_m,
        al_put(off_m, dn, kind),
        cmp_m
      );
    } else if (al_truthy(one) &&
      (al_equal(op, "l.gt") ||
        al_equal(op, "l.ge") ||
        al_equal(op, "l.lt") ||
        al_equal(op, "l.le") ||
        al_equal(op, "l.eq") ||
        al_equal(op, "l.ne")) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_truthy(xa_air_r2jt_attrs_ok_p(xa_air_inst_attrs(ins))) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), iv_bits) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{-8000000000LL}) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{8000000000LL}) &&
      ((xa_air_v_op_arg1(al_nth(int64_t{1}, as)) & int64_t{7}) == int64_t{0})) {
      return xa_air_r3u_chk_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        iv,
        iv_bits,
        fw_m,
        add_m,
        ucnt_m,
        sar_m,
        off_m,
        al_put(cmp_m, dn, al_cons(op, al_div(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{8})))
      );
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3u_chk_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto hname, int64_t pos, auto iv, auto iv_bits, auto fw_m, auto add_m, auto ucnt_m, auto sar_m, auto off_m, auto cmp_m) {
  if (b >= nb) {
    return al_list(sar_m, off_m, cmp_m);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv0 = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto r = xa_air_r3u_chk_insts(
      iv0,
      int64_t{0},
      al_len(iv0),
      iv,
      iv_bits,
      fw_m,
      add_m,
      ucnt_m,
      sar_m,
      off_m,
      cmp_m
    );
    const auto tm_ok = al_and(
      (!al_is_null(r)),
      [&]() -> AlVal {
        return al_or(
          al_is_null(tm),
          [&]() -> AlVal {
            return xa_air_r3u_term_ok(xa_air_term_args(tm), hname, pos, iv, iv_bits, fw_m);
          }
        );
      }
    );
    if (!al_truthy(tm_ok)) {
      return nullptr;
    } else {
      return xa_air_r3u_chk_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        hname,
        pos,
        iv,
        iv_bits,
        fw_m,
        add_m,
        ucnt_m,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r)
      );
    }
  }
}

/// Verify every argument at index != `skip-pos` on a `blk-ref` to `hname` never references `iv`, `iv-bits`, or `fw-m`.
// local
[[nodiscard]] AlVal xa_air_r3u_bref_other_ok(auto as, int64_t i, int64_t skip_pos, auto iv, auto iv_bits, auto fw_m) {
  if (al_is_null(as)) {
    return true;
  } else if (i == skip_pos) {
    return xa_air_r3u_bref_other_ok(
      al_tail(as),
      al_fx_add(i, int64_t{1}),
      skip_pos,
      iv,
      iv_bits,
      fw_m
    );
  } else {
    const auto a = al_head(as);
    if (al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
      al_truthy([&]() -> AlVal {
        const auto v = xa_air_v_op_arg1(a);
        return (al_equal(v, iv) || al_equal(v, iv_bits) || al_has(fw_m, v));
      }())) {
      return nullptr;
    } else {
      return xa_air_r3u_bref_other_ok(
        al_tail(as),
        al_fx_add(i, int64_t{1}),
        skip_pos,
        iv,
        iv_bits,
        fw_m
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3u_term_ok(auto ops, auto hname, int64_t pos, auto iv, auto iv_bits, auto fw_m) {
  if (al_is_null(ops)) {
    return true;
  } else {
    const auto o = al_head(ops);
    const auto tg = xa_air_v_op_tag(o);
    if (al_eq(tg, al_sym("var"))) {
      const auto v = xa_air_v_op_arg1(o);
      if (al_equal(v, iv) || al_equal(v, iv_bits) || al_has(fw_m, v)) {
        return nullptr;
      } else {
        return xa_air_r3u_term_ok(al_tail(ops), hname, pos, iv, iv_bits, fw_m);
      }
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      if (al_equal(al_str(xa_air_v_op_arg1(o)), hname)) {
        if (al_truthy(xa_air_r3u_bref_other_ok(al_nth(int64_t{2}, o), int64_t{0}, pos, iv, iv_bits, fw_m))) {
          return xa_air_r3u_term_ok(al_tail(ops), hname, pos, iv, iv_bits, fw_m);
        } else {
          return nullptr;
        }
      } else if (al_truthy(xa_air_r2u_no_esc_ops(
          al_nth(int64_t{2}, o),
          al_put(al_put(AlMap{}, iv, true), iv_bits, true)
        )) &&
        al_truthy(xa_air_r2u_no_esc_ops(al_nth(int64_t{2}, o), fw_m))) {
        return xa_air_r3u_term_ok(al_tail(ops), hname, pos, iv, iv_bits, fw_m);
      } else {
        return nullptr;
      }
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r3u_term_ok(
        al_cons(al_nth(int64_t{2}, o), al_tail(ops)),
        hname,
        pos,
        iv,
        iv_bits,
        fw_m
      );
    } else {
      return xa_air_r3u_term_ok(al_tail(ops), hname, pos, iv, iv_bits, fw_m);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3u_chk_offs(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto off_m, auto off_sar_m) {
  if (b >= nb) {
    return off_sar_m;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv0 = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto tm_ok = al_or(
      al_is_null(tm),
      [&]() -> AlVal {
        return xa_air_r2u_no_esc_ops(xa_air_term_args(tm), off_m);
      }
    );
    if (!al_truthy(tm_ok)) {
      return nullptr;
    } else {
      const auto r = xa_air_r3u_co_insts(iv0, int64_t{0}, al_len(iv0), off_m, off_sar_m);
      if (al_is_null(r)) {
        return nullptr;
      } else {
        return xa_air_r3u_chk_offs(blocks, al_fx_add(b, int64_t{1}), nb, off_m, r);
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3u_co_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto off_m, auto off_sar_m) {
  if (i >= n) {
    return off_sar_m;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto uses_o = (!(al_truthy(xa_air_r2u_no_esc_ops(as, off_m))));
    if (!al_truthy(uses_o)) {
      return xa_air_r3u_co_insts(insts, al_fx_add(i, int64_t{1}), n, off_m, off_sar_m);
    } else if (al_equal(op, "l.sar") &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_has(off_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3})) {
      return xa_air_r3u_co_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        off_m,
        al_put(off_sar_m, xa_air_v_dst_name(al_head(ds)), xa_air_v_op_arg1(al_nth(int64_t{0}, as)))
      );
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3u_rw_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto iv_bits, auto iv_u, auto fw_m, auto add_m, auto sar_m, auto off_m, auto off_sar_m, auto cmp_m, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto one = (al_is_pair(ds) && al_is_null(al_tail(ds)));
    const auto dn = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return ""; });
    if (al_equal(dn, iv_bits) || al_has(fw_m, dn) || al_has(sar_m, dn) || al_has(off_sar_m, dn)) {
      return xa_air_r3u_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        iv_bits,
        iv_u,
        fw_m,
        add_m,
        sar_m,
        off_m,
        off_sar_m,
        cmp_m,
        acc
      );
    } else if (al_has(add_m, dn)) {
      const auto ni = xa_air_mk_inst(
        ds,
        "l.add",
        al_list(al_list(al_sym("var"), iv_u), al_list(al_sym("imm-i"), al_get(add_m, dn))),
        nullptr,
        xa_air_inst_src(ins),
        nullptr
      );
      return xa_air_r3u_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        iv_bits,
        iv_u,
        fw_m,
        add_m,
        sar_m,
        off_m,
        off_sar_m,
        cmp_m,
        al_cons(ni, acc)
      );
    } else if (al_has(off_m, dn)) {
      const auto k = al_get(off_m, dn);
      const auto ni = [&]() -> AlVal {
        if (al_eq(k, al_sym("dbl"))) {
          return xa_air_mk_inst(
            ds,
            "l.add",
            al_list(al_list(al_sym("var"), iv_u), al_list(al_sym("var"), iv_u)),
            nullptr,
            xa_air_inst_src(ins),
            nullptr
          );
        } else {
          return xa_air_mk_inst(
            ds,
            al_head(k),
            al_list(al_list(al_sym("var"), iv_u), al_list(al_sym("imm-i"), al_tail(k))),
            nullptr,
            xa_air_inst_src(ins),
            nullptr
          );
        }
      }();
      return xa_air_r3u_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        iv_bits,
        iv_u,
        fw_m,
        add_m,
        sar_m,
        off_m,
        off_sar_m,
        cmp_m,
        al_cons(ni, acc)
      );
    } else if (al_has(cmp_m, dn)) {
      const auto c = al_get(cmp_m, dn);
      const auto ni = xa_air_mk_inst(
        ds,
        al_head(c),
        al_list(al_list(al_sym("var"), iv_u), al_list(al_sym("imm-i"), al_tail(c))),
        nullptr,
        xa_air_inst_src(ins),
        nullptr
      );
      return xa_air_r3u_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        iv_bits,
        iv_u,
        fw_m,
        add_m,
        sar_m,
        off_m,
        off_sar_m,
        cmp_m,
        al_cons(ni, acc)
      );
    } else {
      return xa_air_r3u_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        iv_bits,
        iv_u,
        fw_m,
        add_m,
        sar_m,
        off_m,
        off_sar_m,
        cmp_m,
        al_cons(ins, acc)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3u_rw_term(auto tm, auto hname, int64_t pos, int64_t b, auto ext_m, auto fw_m) {
  if (al_is_null(tm)) {
    return tm;
  } else {
    return xa_air_mk_term(
      xa_air_term_op(tm),
      xa_air_r3u_rw_tops(xa_air_term_args(tm), hname, pos, b, ext_m, fw_m, nullptr),
      xa_air_term_src(tm),
      xa_air_term_attrs(tm)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3u_rw_bref(auto o, auto hname, int64_t pos, int64_t b, auto ext_m, auto fw_m) {
  if (al_eq(xa_air_v_op_tag(o), al_sym("blk-ref")) &&
    al_equal(al_str(xa_air_v_op_arg1(o)), hname)) {
    const auto as = al_nth(int64_t{2}, o);
    const auto a = al_nth(pos, as);
    const auto na = [&]() -> AlVal {
      if (al_has(ext_m, b)) {
        return al_list(al_sym("imm-i"), al_get(ext_m, b));
      } else if (al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_has(fw_m, xa_air_v_op_arg1(a))) {
        return al_list(al_sym("var"), al_get(fw_m, xa_air_v_op_arg1(a)));
      } else {
        return a;
      }
    }();
    return al_list(
      al_sym("blk-ref"),
      xa_air_v_op_arg1(o),
      xa_air_uiv_set_nth(as, pos, na, nullptr)
    );
  } else {
    return o;
  }
}

// local
[[nodiscard]] AlVal xa_air_r3u_rw_tops(auto ops, auto hname, int64_t pos, int64_t b, auto ext_m, auto fw_m, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto o = al_head(ops);
    const auto tg = xa_air_v_op_tag(o);
    const auto no = [&]() -> AlVal {
      if (al_eq(tg, al_sym("blk-ref"))) {
        return xa_air_r3u_rw_bref(o, hname, pos, b, ext_m, fw_m);
      } else if (al_eq(tg, al_sym("sw-arm"))) {
        return al_list(
          al_sym("sw-arm"),
          al_nth(int64_t{1}, o),
          xa_air_r3u_rw_bref(al_nth(int64_t{2}, o), hname, pos, b, ext_m, fw_m)
        );
      } else {
        return o;
      }
    }();
    return xa_air_r3u_rw_tops(al_tail(ops), hname, pos, b, ext_m, fw_m, al_cons(no, acc));
  }
}

// local
[[nodiscard]] AlVal xa_air_r3u_build_sm(auto ks, auto iv_u, auto off_sar_m, auto sm) {
  if (al_is_null(ks)) {
    return sm;
  } else {
    return xa_air_r3u_build_sm(
      al_tail(ks),
      iv_u,
      off_sar_m,
      al_put(sm, al_head(ks), al_list(
        al_sym("var"),
        al_if(al_is_null(off_sar_m), [&]() { return iv_u; }, [&]() { return al_get(off_sar_m, al_head(ks)); })
      ))
    );
  }
}

/// Returns nil if the same predecessor block `pb` carries two conflicting external init constants.
// local
[[nodiscard]] AlVal xa_air_r3u_put_pairs(auto ps, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    const auto pb = al_head(al_head(ps));
    const auto kv = al_tail(al_head(ps));
    if (al_has(m, pb) && (!(al_equal(al_get(m, pb), kv)))) {
      return nullptr;
    } else {
      return xa_air_r3u_put_pairs(al_tail(ps), al_put(m, pb, kv));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3u_rw_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t hbid, auto hname, int64_t pos, auto iv_bits, auto iv_u, auto ext_m, auto fw_m, auto add_m, auto sar_m, auto off_m, auto off_sar_m, auto cmp_m, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto nps = al_if((b == hbid), [&]() { return xa_air_uiv_set_nth(xa_air_blk_params(blk), pos, al_list(iv_u, "i64", nullptr), nullptr); }, [&]() { return xa_air_blk_params(blk); });
    const auto nis = xa_air_r3u_rw_insts(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      iv_bits,
      iv_u,
      fw_m,
      add_m,
      sar_m,
      off_m,
      off_sar_m,
      cmp_m,
      nullptr
    );
    const auto ntm = xa_air_r3u_rw_term(xa_air_blk_term(blk), hname, pos, b, ext_m, fw_m);
    return xa_air_r3u_rw_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      hbid,
      hname,
      pos,
      iv_bits,
      iv_u,
      ext_m,
      fw_m,
      add_m,
      sar_m,
      off_m,
      off_sar_m,
      cmp_m,
      al_cons(xa_air_mk_blk(b, xa_air_blk_name(blk), nps, nis, ntm, xa_air_blk_attrs(blk)), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3u_try_param(auto fn, std::vector<AlVal> blocks, int64_t hbid, int64_t pos, auto idom, auto blkidx, auto vt, auto def_m, auto ucnt_m) {
  const auto nb = al_len(blocks);
  const auto hblk = al_vec_ref(blocks, hbid);
  const auto hname = al_str(xa_air_blk_name(hblk));
  const auto p = al_nth(pos, xa_air_blk_params(hblk));
  const auto iv = xa_air_v_param_name(p);
  const auto iv_fs = xa_air_v_param_facts(p);
  if (!(al_equal(al_str(xa_air_v_param_type(p)), "val") &&
    al_truthy(xa_air_v_has_fact_p(iv_fs, "fix")))) {
    return nullptr;
  } else {
    const auto iv_bits = xa_air_uiv_find_vbits(
      xa_air_blk_insts(hblk),
      int64_t{0},
      al_len(xa_air_blk_insts(hblk)),
      iv
    );
    if (al_is_null(iv_bits) ||
      (!(al_truthy(xa_air_r3u_hdr_bound_ok(hblk, iv_bits, hbid, blocks, blkidx, idom, nb))))) {
      return nullptr;
    } else {
      const auto eds = xa_air_uiv_in_edges(blocks, int64_t{0}, nb, hname, pos, nullptr);
      const auto pe = al_if((xa_list_len(eds) >= int64_t{2}), [&]() { return xa_air_r3u_part_edges(eds, hbid, idom, nb, def_m, vt, nullptr, nullptr); }, [&]() { return nullptr; });
      if (al_is_null(pe)) {
        return nullptr;
      } else {
        const auto ext_m0 = xa_air_r3u_put_pairs(al_head(pe), AlMap{});
        const auto bm = al_if(al_is_null(ext_m0), [&]() { return nullptr; }, [&]() { return xa_air_r3u_match_backs(al_tail(pe), iv_bits, def_m, ucnt_m, AlMap{}, AlMap{}); });
        if (al_is_null(bm)) {
          return nullptr;
        } else {
          const auto fw_m = al_head(bm);
          const auto add_m = al_tail(bm);
          const auto cr = xa_air_r3u_chk_blks(
            blocks,
            int64_t{0},
            nb,
            hname,
            pos,
            iv,
            iv_bits,
            fw_m,
            add_m,
            ucnt_m,
            AlMap{},
            AlMap{},
            AlMap{}
          );
          if (al_is_null(cr)) {
            return nullptr;
          } else {
            const auto sar_m = al_nth(int64_t{0}, cr);
            const auto off_m = al_nth(int64_t{1}, cr);
            const auto cmp_m = al_nth(int64_t{2}, cr);
            const auto off_sar_m = al_if((al_len(off_m) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_r3u_chk_offs(blocks, int64_t{0}, nb, off_m, AlMap{}); });
            if (al_is_null(off_sar_m) ||
              (!(al_len(off_sar_m) == al_len(off_m))) ||
              ((al_len(sar_m) == int64_t{0}) && (al_len(off_m) == int64_t{0}))) {
              return nullptr;
            } else {
              const auto kill_m = xa_air_r2m_merge_map(
                al_map_keys(off_m),
                off_m,
                xa_air_r2m_merge_map(
                  al_map_keys(add_m),
                  add_m,
                  xa_air_r2m_merge_map(
                    al_map_keys(off_sar_m),
                    off_sar_m,
                    xa_air_r2m_merge_map(
                      al_map_keys(sar_m),
                      sar_m,
                      xa_air_r2m_merge_map(
                        al_map_keys(fw_m),
                        fw_m,
                        al_put(al_put(AlMap{}, iv, true), iv_bits, true)
                      )
                    )
                  )
                )
              );
              if (!(al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, kill_m)))) {
                return nullptr;
              } else {
                const auto iv_u = xa_air_opt_loop_fresh_blk(al_cat("_r3u_", iv), "", hbid, vt, AlMap{});
                const auto ext_m = ext_m0;
                const auto b1 = xa_air_r3u_rw_blks(
                  blocks,
                  int64_t{0},
                  nb,
                  hbid,
                  hname,
                  pos,
                  iv_bits,
                  iv_u,
                  ext_m,
                  fw_m,
                  add_m,
                  sar_m,
                  off_m,
                  off_sar_m,
                  cmp_m,
                  nullptr
                );
                const auto sm0 = xa_air_r3u_build_sm(al_map_keys(sar_m), iv_u, nullptr, AlMap{});
                const auto sm = xa_air_r3u_build_sm(al_map_keys(off_sar_m), iv_u, off_sar_m, sm0);
                const auto b2 = al_if((al_len(sm) == int64_t{0}), [&]() { return b1; }, [&]() { return xa_air_opt_apply_subst_blks(b1, int64_t{0}, nb, sm, nullptr); });
                return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, b2));
              }
            }
          }
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3u_scan_ps(auto fn, std::vector<AlVal> blocks, int64_t hbid, int64_t p, int64_t np, auto idom, auto blkidx, auto vt, auto def_m, auto ucnt_m) {
  if (p >= np) {
    return nullptr;
  } else {
    const auto r = xa_air_r3u_try_param(fn, blocks, hbid, p, idom, blkidx, vt, def_m, ucnt_m);
    if (!al_is_null(r)) {
      return r;
    } else {
      return xa_air_r3u_scan_ps(
        fn,
        blocks,
        hbid,
        al_fx_add(p, int64_t{1}),
        np,
        idom,
        blkidx,
        vt,
        def_m,
        ucnt_m
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3u_scan_blks(auto fn, std::vector<AlVal> blocks, int64_t b, int64_t nb, auto idom, auto blkidx, auto vt, auto inst_tgts, auto def_m, auto ucnt_m) {
  if (b >= nb) {
    return fn;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto at = xa_air_blk_attrs(blk);
    if (al_truthy(xa_air_v_has_attr_p(at, "loop-header")) &&
      (!(al_truthy(xa_air_v_has_attr_p(at, "handler")))) &&
      (!(al_has(inst_tgts, al_str(xa_air_blk_name(blk)))))) {
      const auto r = xa_air_r3u_scan_ps(
        fn,
        blocks,
        b,
        int64_t{0},
        xa_list_len(xa_air_blk_params(blk)),
        idom,
        blkidx,
        vt,
        def_m,
        ucnt_m
      );
      if (!al_is_null(r)) {
        return r;
      } else {
        return xa_air_r3u_scan_blks(
          fn,
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          idom,
          blkidx,
          vt,
          inst_tgts,
          def_m,
          ucnt_m
        );
      }
    } else {
      return xa_air_r3u_scan_blks(
        fn,
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        idom,
        blkidx,
        vt,
        inst_tgts,
        def_m,
        ucnt_m
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3u_rounds(auto fn, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    if (nb < int64_t{3}) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto idom = al_nth(int64_t{2}, xa_air_opt_blks_pri(blocks, bi));
      const auto it = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
      const auto sc = xa_air_r1_scan_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{});
      const auto ur = xa_air_r1_ucnt_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{});
      const auto fn1 = xa_air_r3u_scan_blks(
        fn,
        blocks,
        int64_t{1},
        nb,
        idom,
        bi,
        vt,
        it,
        al_nth(int64_t{0}, sc),
        al_head(ur)
      );
      if (al_eq(fn1, fn)) {
        return fn;
      } else {
        return xa_air_r3u_rounds(fn1, al_fx_sub(rem, int64_t{1}));
      }
    }
  }
}

/// Public R3-W1A entry: post-splice multi-backedge constant-bounded tagged-IV unboxer.
[[nodiscard]] AlVal xa_air_opt_r3_unbox_cbound_iv_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    return xa_air_r3u_rounds(fn, int64_t{4});
  }
}

/// Nearest Common Dominator (NCA) of blocks `a` and `b` in dominator tree `idom`.
// local
[[nodiscard]] AlVal xa_air_r3sd_dom_anc(int64_t x, auto idom, auto m, int64_t fuel) {
  if ((x < int64_t{0}) || (fuel <= int64_t{0})) {
    return m;
  } else {
    const auto p = al_get(idom, x);
    if (al_is_null(p) || (p == x)) {
      return al_put(m, x, true);
    } else {
      return xa_air_r3sd_dom_anc(p, idom, al_put(m, x, true), al_fx_sub(fuel, int64_t{1}));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3sd_climb(int64_t y, auto idom, auto am, int64_t fuel) {
  if ((y < int64_t{0}) || (fuel <= int64_t{0})) {
    return int64_t{-1};
  } else if (al_has(am, y)) {
    return y;
  } else {
    const auto p = al_get(idom, y);
    if (al_is_null(p) || (p == y)) {
      return int64_t{-1};
    } else {
      return xa_air_r3sd_climb(p, idom, am, al_fx_sub(fuel, int64_t{1}));
    }
  }
}

// local
[[nodiscard]] int64_t xa_air_r3sd_nca(int64_t a, int64_t b, auto idom) {
  if (a == b) {
    return a;
  } else if ((a < int64_t{0}) || (b < int64_t{0})) {
    return int64_t{-1};
  } else {
    return xa_air_r3sd_climb(
      b,
      idom,
      xa_air_r3sd_dom_anc(a, idom, AlMap{}, int64_t{64}),
      int64_t{64}
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3sd_mark_ops(auto ops, int64_t b, auto idom, auto um) {
  if (al_is_null(ops)) {
    return um;
  } else {
    const auto o = al_head(ops);
    const auto tg = xa_air_v_op_tag(o);
    if (al_eq(tg, al_sym("var"))) {
      const auto v = xa_air_v_op_arg1(o);
      const auto cur = al_get(um, v);
      const auto nv = [&]() -> AlVal {
        if (al_is_null(cur)) {
          return b;
        } else if (cur == b) {
          return b;
        } else {
          return xa_air_r3sd_nca(cur, b, idom);
        }
      }();
      return xa_air_r3sd_mark_ops(al_tail(ops), b, idom, al_put(um, v, nv));
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_r3sd_mark_ops(xa_append_fast(al_nth(int64_t{2}, o), al_tail(ops)), b, idom, um);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r3sd_mark_ops(al_cons(al_nth(int64_t{2}, o), al_tail(ops)), b, idom, um);
    } else {
      return xa_air_r3sd_mark_ops(al_tail(ops), b, idom, um);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3sd_ublks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto idom, auto um) {
  if (b >= nb) {
    return um;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto u1 = xa_air_r3sd_uinsts(iv, int64_t{0}, al_len(iv), b, idom, um);
    const auto u2 = al_if(al_is_null(tm), [&]() { return u1; }, [&]() { return xa_air_r3sd_mark_ops(xa_air_term_args(tm), b, idom, u1); });
    return xa_air_r3sd_ublks(blocks, al_fx_add(b, int64_t{1}), nb, idom, u2);
  }
}

/// Mark every SSA var referenced in a pinned op's operands or `imm-fact` payload as un-sinkable (`-1`).
// local
[[nodiscard]] AlVal xa_air_r3sd_pin_fact(auto stk, auto um) {
  if (al_is_null(stk)) {
    return um;
  } else {
    const auto x = al_head(stk);
    const auto tl = al_tail(stk);
    if (al_is_pair(x)) {
      return xa_air_r3sd_pin_fact(al_cons(al_head(x), al_cons(al_tail(x), tl)), um);
    } else if (al_is_str(x)) {
      return xa_air_r3sd_pin_fact(tl, al_put(um, x, int64_t{-1}));
    } else if (al_is_sym(x)) {
      return xa_air_r3sd_pin_fact(tl, al_put(um, al_str(x), int64_t{-1}));
    } else {
      return xa_air_r3sd_pin_fact(tl, um);
    }
  }
}

/// Mark all operands of a pinned instruction (`h.refine`) as un-sinkable (`-1`) so defs never sink past it.
// local
[[nodiscard]] AlVal xa_air_r3sd_pin_ops(auto ops, auto um) {
  if (al_is_null(ops)) {
    return um;
  } else {
    const auto o = al_head(ops);
    const auto tg = xa_air_v_op_tag(o);
    if (al_eq(tg, al_sym("var"))) {
      return xa_air_r3sd_pin_ops(al_tail(ops), al_put(um, xa_air_v_op_arg1(o), int64_t{-1}));
    } else if (al_eq(tg, al_sym("imm-fact"))) {
      return xa_air_r3sd_pin_ops(
        al_tail(ops),
        xa_air_r3sd_pin_fact(al_list(xa_air_v_op_arg1(o)), um)
      );
    } else {
      return xa_air_r3sd_pin_ops(al_tail(ops), um);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3sd_uinsts(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto idom, auto um) {
  if (i >= n) {
    return um;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto info = xa_air_op_info(op);
    const auto pinned = (al_equal(op, "h.refine") ||
      ((!al_is_null(info)) && (!((al_nth(int64_t{5}, info) & int64_t{4}) == int64_t{0}))));
    const auto u1 = al_if(al_truthy(pinned), [&]() { return xa_air_r3sd_pin_ops(xa_air_inst_args(ins), um); }, [&]() { return xa_air_r3sd_mark_ops(xa_air_inst_args(ins), b, idom, um); });
    return xa_air_r3sd_uinsts(iv, al_fx_add(i, int64_t{1}), n, b, idom, u1);
  }
}

// local
[[nodiscard]] AlVal xa_air_r3sd_path_ok(int64_t cur, int64_t src, auto blocks, auto idom, auto inst_tgts, int64_t fuel) {
  if (cur == src) {
    return true;
  } else if ((cur <= int64_t{0}) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, cur);
    const auto at = xa_air_blk_attrs(blk);
    if (al_truthy(xa_air_v_has_attr_p(at, "loop-header")) ||
      al_truthy(xa_air_v_has_attr_p(at, "handler")) ||
      al_has(inst_tgts, al_str(xa_air_blk_name(blk)))) {
      return nullptr;
    } else {
      const auto p = al_get(idom, cur);
      if (al_is_null(p) || (p == cur)) {
        return nullptr;
      } else {
        return xa_air_r3sd_path_ok(p, src, blocks, idom, inst_tgts, al_fx_sub(fuel, int64_t{1}));
      }
    }
  }
}

/// True when operand list `ops` references any variable present in map `m`.
[[nodiscard]] AlVal xa_air_r3sd_ops_in_p(auto ops, auto m) {
  if (al_is_null(ops)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("var")) &&
    al_has(m, xa_air_v_op_arg1(al_head(ops)))) {
    return true;
  } else {
    return xa_air_r3sd_ops_in_p(al_tail(ops), m);
  }
}

/// Mark any block parameter of type `ptr` into `m`.
// local
[[nodiscard]] AlVal xa_air_r3sd_raw_ps(auto ps, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    const auto p = al_head(ps);
    return xa_air_r3sd_raw_ps(
      al_tail(ps),
      al_if(al_equal(al_str(xa_air_v_param_type(p)), "ptr"), [&]() { return al_put(m, xa_air_v_param_name(p), true); }, [&]() { return m; })
    );
  }
}

/// Mark dsts of `iv[i..n)` that are `ptr`, `l.val.bits` of a non-fixnum `val`, or `i64` derived from `m`.
// local
[[nodiscard]] AlVal xa_air_r3sd_raw_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto vt, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto one = (al_is_pair(ds) && al_is_null(al_tail(ds)));
    const auto dn = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto dty = al_if(al_truthy(one), [&]() { return al_str(xa_air_v_dst_type(al_head(ds))); }, [&]() { return ""; });
    const auto bad = al_and(
      one,
      [&]() -> AlVal {
        return al_or(
          al_equal(dty, "ptr"),
          [&]() -> AlVal {
            return al_or(
              (al_equal(op, "l.val.bits") &&
                (!(al_is_pair(as) &&
                  al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
                  al_truthy(xa_air_opt_licm_tag_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_head(as)), vt), "fix"))))),
              [&]() -> AlVal {
                return al_and(al_equal(dty, "i64"), [&]() -> AlVal { return xa_air_r3sd_ops_in_p(as, m); });
              }
            );
          }
        );
      }
    );
    return xa_air_r3sd_raw_is(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      vt,
      al_if(al_truthy(bad), [&]() { return al_put(m, dn, true); }, [&]() { return m; })
    );
  }
}

/// Collect variables holding raw heap pointers or non-fixnum `l.val.bits` (never sink their consumers across safepoints).
[[nodiscard]] AlVal xa_air_r3sd_raw_blks(auto rpo, std::vector<AlVal> blocks, auto vt, auto m) {
  if (al_is_null(rpo)) {
    return m;
  } else {
    const auto blk = al_vec_ref(blocks, al_head(rpo));
    const auto m1 = xa_air_r3sd_raw_ps(xa_air_blk_params(blk), m);
    const auto iv = xa_air_blk_insts(blk);
    return xa_air_r3sd_raw_blks(
      al_tail(rpo),
      blocks,
      vt,
      xa_air_r3sd_raw_is(iv, int64_t{0}, al_len(iv), vt, m1)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3sd_scan_blk(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t src, auto blocks, auto idom, auto inst_tgts, auto um, auto frefs, auto raw_m, auto kept, auto moved_m) {
  if (i >= n) {
    return al_cons(xa_air_list_to_vec(al_reverse(kept)), moved_m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto one = (al_is_pair(ds) && al_is_null(al_tail(ds)));
    const auto dn = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return ""; });
    const auto dty = al_if(al_truthy(one), [&]() { return al_str(xa_air_v_dst_type(al_head(ds))); }, [&]() { return ""; });
    const auto tgt = al_if(al_truthy(one), [&]() { return al_get(um, dn); }, [&]() { return nullptr; });
    const auto ok = al_and(
      one,
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(tgt)),
          [&]() -> AlVal {
            return al_and(
              (tgt >= int64_t{0}),
              [&]() -> AlVal {
                return al_and(
                  (!(tgt == src)),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_r2ss_pure_sink_p(op, dty),
                      [&]() -> AlVal {
                        return al_and(
                          al_is_null(xa_air_inst_facts(ins)),
                          [&]() -> AlVal {
                            return al_and(
                              al_is_null(xa_air_inst_attrs(ins)),
                              [&]() -> AlVal {
                                return al_and(
                                  (!(al_has(frefs, dn))),
                                  [&]() -> AlVal {
                                    return al_and(
                                      (!(al_truthy(xa_air_r1_blk_pinned_uses_p(blocks, tgt, dn)))),
                                      [&]() -> AlVal {
                                        return al_and(
                                          (!(al_truthy(xa_air_r3sd_ops_in_p(xa_air_inst_args(ins), raw_m)))),
                                          [&]() -> AlVal {
                                            return xa_air_r3sd_path_ok(tgt, src, blocks, idom, inst_tgts, int64_t{16});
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
      return xa_air_r3sd_scan_blk(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        src,
        blocks,
        idom,
        inst_tgts,
        um,
        frefs,
        raw_m,
        kept,
        al_put(moved_m, tgt, al_cons(ins, al_get(moved_m, tgt)))
      );
    } else {
      return xa_air_r3sd_scan_blk(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        src,
        blocks,
        idom,
        inst_tgts,
        um,
        frefs,
        raw_m,
        al_cons(ins, kept),
        moved_m
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3sd_pass(auto rpo, std::vector<AlVal> blocks, auto idom, auto inst_tgts, auto um, auto frefs, auto raw_m, auto strip_m, auto moved_m, auto chg) {
  if (al_is_null(rpo)) {
    return al_list(strip_m, moved_m, chg);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto at = xa_air_blk_attrs(blk);
    if (al_truthy(xa_air_v_has_attr_p(at, "handler")) ||
      al_has(inst_tgts, al_str(xa_air_blk_name(blk)))) {
      return xa_air_r3sd_pass(
        al_tail(rpo),
        blocks,
        idom,
        inst_tgts,
        um,
        frefs,
        raw_m,
        strip_m,
        moved_m,
        chg
      );
    } else {
      const auto iv = xa_air_blk_insts(blk);
      const auto r = xa_air_r3sd_scan_blk(
        iv,
        int64_t{0},
        al_len(iv),
        b,
        blocks,
        idom,
        inst_tgts,
        um,
        frefs,
        raw_m,
        nullptr,
        moved_m
      );
      const auto bchg = (!(al_len(al_head(r)) == al_len(iv)));
      return xa_air_r3sd_pass(
        al_tail(rpo),
        blocks,
        idom,
        inst_tgts,
        um,
        frefs,
        raw_m,
        al_if(al_truthy(bchg), [&]() { return al_put(strip_m, b, al_head(r)); }, [&]() { return strip_m; }),
        al_tail(r),
        al_or(chg, [&]() -> AlVal { return bchg; })
      );
    }
  }
}

/// True when no block in `blocks[b..nb)` contains an arena/catch region op (prevents sinking across `h.arena.exit`).
// local
[[nodiscard]] AlVal xa_air_r3sd_no_reg_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return true;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blocks, b));
    if (al_truthy(xa_air_r2rl_no_reg_p(iv, int64_t{0}, al_len(iv)))) {
      return xa_air_r3sd_no_reg_blks(blocks, al_fx_add(b, int64_t{1}), nb);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3sd_rebuild(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto strip_m, auto moved_m, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv0 = al_if(al_has(strip_m, b), [&]() { return al_get(strip_m, b); }, [&]() { return xa_air_blk_insts(blk); });
    const auto mv = al_get(moved_m, b);
    const auto iv1 = al_if(al_is_null(mv), [&]() { return iv0; }, [&]() { return xa_air_r1_prepend_vec(al_reverse(mv), iv0, int64_t{0}, al_len(iv0), nullptr); });
    const auto nbk = [&]() -> AlVal {
      if ((!(al_has(strip_m, b))) && al_is_null(mv)) {
        return blk;
      } else {
        return xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          iv1,
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        );
      }
    }();
    return xa_air_r3sd_rebuild(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      strip_m,
      moved_m,
      al_cons(nbk, acc)
    );
  }
}

/// Public R3-W1B entry (3 rounds in RPO order so chains `a -> b -> c` sink in exact topological dominance order!).
// local
[[nodiscard]] AlVal xa_air_r3sd_rounds(auto fn, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    if (nb < int64_t{3}) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto pri = xa_air_opt_blks_pri(blocks, bi);
      const auto rpo = al_nth(int64_t{1}, pri);
      const auto idom = al_nth(int64_t{2}, pri);
      if (!(xa_list_len(rpo) == nb)) {
        return fn;
      } else {
        const auto it = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
        const auto um = xa_air_r3sd_ublks(blocks, int64_t{0}, nb, idom, AlMap{});
        const auto frefs = xa_air_uiv_fact_refs(
          fn,
          blocks,
          int64_t{0},
          nb,
          xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), AlMap{})
        );
        const auto raw_m = xa_air_r3sd_raw_blks(rpo, blocks, xa_air_fn_valtbl(fn), AlMap{});
        const auto pr = xa_air_r3sd_pass(rpo, blocks, idom, it, um, frefs, raw_m, AlMap{}, AlMap{}, nullptr);
        if (!(al_truthy(al_nth(int64_t{2}, pr)))) {
          return fn;
        } else {
          return xa_air_r3sd_rounds(
            xa_air_opt_rebuild_fn(
              fn,
              xa_air_r3sd_rebuild(
                blocks,
                int64_t{0},
                nb,
                al_nth(int64_t{0}, pr),
                al_nth(int64_t{1}, pr),
                nullptr
              )
            ),
            al_fx_sub(rem, int64_t{1})
          );
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ol_tiny_latch_p(auto blk, auto blocks, auto blkidx) {
  const auto tm = xa_air_blk_term(blk);
  const auto at = xa_air_blk_attrs(blk);
  return al_and(
    al_is_null(xa_air_blk_params(blk)),
    [&]() -> AlVal {
      return al_and(
        (al_len(xa_air_blk_insts(blk)) <= int64_t{2}),
        [&]() -> AlVal {
          return al_and(
            (!(al_truthy(xa_air_v_has_attr_p(at, "handler")))),
            [&]() -> AlVal {
              return al_and(
                (!(al_truthy(xa_air_v_has_attr_p(at, "loop-header")))),
                [&]() -> AlVal {
                  return al_and(
                    (!al_is_null(tm)),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(al_str(xa_air_term_op(tm)), "jump"),
                        [&]() -> AlVal {
                          return [&]() -> AlVal {
                            const auto as = xa_air_term_args(tm);
                            const auto tid = al_if((al_is_pair(as) && al_eq(xa_air_v_op_tag(al_head(as)), al_sym("blk-ref"))), [&]() { return al_get(blkidx, al_str(xa_air_v_op_arg1(al_head(as)))); }, [&]() { return nullptr; });
                            return al_and(
                              (!al_is_null(tid)),
                              [&]() -> AlVal {
                                return xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "loop-header");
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

// local
[[nodiscard]] AlVal xa_air_r3ol_find(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto pred_cnt) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    if (al_is_null(tm) || (!(al_equal(al_str(xa_air_term_op(tm)), "br")))) {
      return xa_air_r3ol_find(blocks, al_fx_add(b, int64_t{1}), nb, blkidx, pred_cnt);
    } else {
      const auto tas = xa_air_term_args(tm);
      const auto tid = [&]() -> AlVal {
        if ((xa_list_len(tas) >= int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref"))) {
          return al_get(blkidx, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))));
        } else {
          return nullptr;
        }
      }();
      const auto fid = [&]() -> AlVal {
        if ((xa_list_len(tas) >= int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref"))) {
          return al_get(blkidx, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))));
        } else {
          return nullptr;
        }
      }();
      if ((!al_is_null(tid)) &&
        (!al_is_null(fid)) &&
        (!(fid == al_fx_add(b, int64_t{1}))) &&
        (fid > int64_t{0}) &&
        al_equal(al_get(pred_cnt, fid), int64_t{1}) &&
        al_truthy(xa_air_r3ol_tiny_latch_p(al_vec_ref(blocks, fid), blocks, blkidx)) &&
        (!(al_truthy(xa_air_r3ol_tiny_latch_p(al_vec_ref(blocks, tid), blocks, blkidx))))) {
        return al_cons(b, fid);
      } else {
        return xa_air_r3ol_find(blocks, al_fx_add(b, int64_t{1}), nb, blkidx, pred_cnt);
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ol_reorder(std::vector<AlVal> blocks, int64_t i, int64_t nb, int64_t after, int64_t mv, auto acc) {
  if (i >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else if (i == mv) {
    return xa_air_r3ol_reorder(blocks, al_fx_add(i, int64_t{1}), nb, after, mv, acc);
  } else if (i == after) {
    return xa_air_r3ol_reorder(
      blocks,
      al_fx_add(i, int64_t{1}),
      nb,
      after,
      mv,
      al_cons(al_vec_ref(blocks, mv), al_cons(al_vec_ref(blocks, i), acc))
    );
  } else {
    return xa_air_r3ol_reorder(
      blocks,
      al_fx_add(i, int64_t{1}),
      nb,
      after,
      mv,
      al_cons(al_vec_ref(blocks, i), acc)
    );
  }
}

[[nodiscard]] AlVal xa_air_opt_r3_order_latch_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    if (nb < int64_t{4}) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto pc = xa_air_opt_l_dp_pred_counts(blocks, int64_t{0}, nb, bi, AlMap{});
      const auto hit = xa_air_r3ol_find(blocks, int64_t{1}, nb, bi, pc);
      if (al_is_null(hit)) {
        return fn;
      } else {
        return xa_air_opt_rebuild_fn(
          fn,
          xa_air_r3ol_reorder(blocks, int64_t{0}, nb, al_head(hit), al_tail(hit), nullptr)
        );
      }
    }
  }
}

/// Collect compiler-generated PTW fast twins `<base>__pwf` in `fns`: a function `nm` is verified as a compiler-generated
/// PTW twin ONLY when either (a) it carries `(ipa-owner base)` or (b) the same module `fns` defines the matching wrapper
/// `base` whose entry block 0 is the compiler-reserved `ptw_sb` stub tailcalling `nm`. User functions named `*__pwf`
/// never have a matching `ptw_sb` wrapper, so name collisions are impossible.
// local
[[nodiscard]] AlVal xa_air_r3_ptw_sb_targets(std::vector<AlVal> blks, auto twin_nm) {
  if (al_len(blks) < int64_t{1}) {
    return nullptr;
  } else {
    const auto b0 = al_at_c<0>(blks);
    const auto tm = xa_air_blk_term(b0);
    return al_and(
      al_equal(al_str(xa_air_blk_name(b0)), "ptw_sb"),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(tm)),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto top = al_str(xa_air_term_op(tm));
              const auto tas = xa_air_term_args(tm);
              return al_or(
                ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
                  al_is_pair(tas) &&
                  al_eq(xa_air_v_op_tag(al_head(tas)), al_sym("imm-sym")) &&
                  al_equal(al_str(xa_air_v_op_arg1(al_head(tas))), twin_nm)),
                [&]() -> AlVal {
                  return xa_air_r3_ptw_blk_tc_p(blks, int64_t{1}, al_len(blks), twin_nm);
                }
              );
            }();
          }
        );
      }
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3_ptw_blk_tc_p(std::vector<AlVal> blks, int64_t b, int64_t nb, auto twin_nm) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blks, b));
    const auto ok = ((!al_is_null(tm)) &&
      (al_equal(al_str(xa_air_term_op(tm)), "tailcall") ||
        al_equal(al_str(xa_air_term_op(tm)), "tailcall.u")) &&
      al_is_pair(xa_air_term_args(tm)) &&
      al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(tm))), al_sym("imm-sym")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_head(xa_air_term_args(tm)))), twin_nm));
    if (al_truthy(ok)) {
      return true;
    } else {
      return xa_air_r3_ptw_blk_tc_p(blks, al_fx_add(b, int64_t{1}), nb, twin_nm);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3_ptw_wrap_map(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    const auto blks = xa_air_fn_blocks(fn);
    return xa_air_r3_ptw_wrap_map(
      al_tail(fns),
      [&]() -> AlVal {
        if ((al_len(blks) >= int64_t{1}) &&
          al_equal(al_str(xa_air_blk_name(al_at_c<0>(blks))), "ptw_sb")) {
          return al_put(acc, xa_air_fn_name(fn), blks);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Collect compiler-generated PTW fast twins `<base>__pwf` in `fns`: a function `nm` is admitted ONLY when:
/// 1) it carries verifier-backed module-private visibility (`mod-local` or `closed-world`, non-`entry`, non-`ffi-export`), AND
/// 2) the same module `fns` defines the matching `ptw_sb` wrapper `<base>` tailcalling `nm`.
/// Because `xa-air-ptw-twin-attrs` stamps `mod-local` on every compiler-generated twin (never externally exported),
/// no externally linkable XAO/`--lib` function can spoof visibility even with a crafted `ptw_sb` block.
// local
[[nodiscard]] AlVal xa_air_r3_ptw_twins_loop(auto fns, auto wm, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    const auto at = xa_air_fn_attrs(fn);
    const auto n = al_len(nm);
    const auto vis_ok = al_and(
      al_or(
        xa_air_v_has_attr_p(at, "mod-local"),
        [&]() -> AlVal {
          return xa_air_v_has_attr_p(at, "closed-world");
        }
      ),
      [&]() -> AlVal {
        return ((!(al_truthy(xa_air_v_has_attr_p(at, "entry")))) &&
          (!(al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))));
      }
    );
    const auto ok = al_and(
      vis_ok,
      [&]() -> AlVal {
        return al_and(
          (n > int64_t{5}),
          [&]() -> AlVal {
            return al_and(
              al_string_eq_at(nm, al_fx_sub(n, int64_t{5}), "__pwf"),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto wblks = al_get(wm, al_sub(nm, int64_t{0}, al_fx_sub(n, int64_t{5})));
                  return al_and((!al_is_null(wblks)), [&]() -> AlVal { return xa_air_r3_ptw_sb_targets(wblks, nm); });
                }();
              }
            );
          }
        );
      }
    );
    return xa_air_r3_ptw_twins_loop(
      al_tail(fns),
      wm,
      al_if(al_truthy(ok), [&]() { return al_put(acc, nm, true); }, [&]() { return acc; })
    );
  }
}

[[nodiscard]] AlVal xa_air_r3_ptw_twins_map(auto fns) {
  return xa_air_r3_ptw_twins_loop(fns, xa_air_r3_ptw_wrap_map(fns, AlMap{}), AlMap{});
}

[[nodiscard]] AlVal xa_air_r3ip_pwf_name_p(auto nm) {
  const auto n = al_len(nm);
  return ((n >= int64_t{5}) && al_string_eq_at(nm, al_fx_sub(n, int64_t{5}), "__pwf"));
}

// local
[[nodiscard]] AlVal xa_air_r3ip_insts_ok(std::vector<AlVal> iv, int64_t i, int64_t n, std::string top) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto info = xa_air_op_info(op);
    const auto as = xa_air_inst_args(ins);
    if ((al_equal(op, "call.rt") &&
        (i == al_fx_sub(n, int64_t{1})) &&
        al_equal(top, "unreachable") &&
        al_is_null(xa_air_inst_dsts(ins)) &&
        (xa_list_len(as) == int64_t{1}) &&
        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
        al_truthy([&]() -> AlVal {
          const auto sn = al_str(xa_air_v_op_arg1(al_head(as)));
          return (al_equal(sn, "rt_err_i32_rng") ||
            al_equal(sn, "rt_err_u8_rng") ||
            al_equal(sn, "rt_prim_oob") ||
            al_equal(sn, "rt_div_zero"));
        }())) ||
      ((!al_is_null(info)) &&
        (!al_truthy(xa_air_v_any_call_op_p(op))) &&
        (!(al_equal(op, "l.alloc"))) &&
        (!(al_equal(op, "h.alloc"))) &&
        ((al_nth(int64_t{4}, info) & int64_t{156}) == int64_t{0}))) {
      return xa_air_r3ip_insts_ok(iv, al_fx_add(i, int64_t{1}), n, top);
    } else {
      return nullptr;
    }
  }
}

[[nodiscard]] int64_t xa_air_r3ip_blks_ok(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto vt, auto blkidx, int64_t ni) {
  if (b >= nb) {
    return ni;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto k = al_len(iv);
    const auto ni1 = al_fx_add(ni, k);
    const auto at = xa_air_blk_attrs(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto tm_ok = al_and(
      (!al_is_null(tm)),
      [&]() -> AlVal {
        return al_and(
          al_is_null(xa_air_term_attrs(tm)),
          [&]() -> AlVal {
            return al_and(
              xa_air_opt_h_inline_term_refs_valid_p(tas, blkidx),
              [&]() -> AlVal {
                return al_or(
                  al_equal(top, "jump"),
                  [&]() -> AlVal {
                    return al_or(
                      al_equal(top, "br"),
                      [&]() -> AlVal {
                        return al_or(
                          al_equal(top, "unreachable"),
                          [&]() -> AlVal {
                            return al_or(
                              xa_air_opt_nonuser_trap_p(top, tas),
                              [&]() -> AlVal {
                                return al_and(
                                  al_equal(top, "ret"),
                                  [&]() -> AlVal {
                                    return al_and(
                                      (xa_list_len(tas) == int64_t{1}),
                                      [&]() -> AlVal {
                                        return xa_air_opt_licm_var_p(al_head(tas));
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
    if ((ni1 <= int64_t{480}) &&
      al_truthy(tm_ok) &&
      (!(al_truthy(xa_air_v_has_attr_p(at, "handler")))) &&
      al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_blk_params(blk), vt)) &&
      al_truthy(xa_air_opt_ll_params_ok_p(xa_air_blk_params(blk))) &&
      al_truthy(xa_air_r3ip_insts_ok(iv, int64_t{0}, k, top))) {
      return xa_air_r3ip_blks_ok(blocks, al_fx_add(b, int64_t{1}), nb, vt, blkidx, ni1);
    } else {
      return int64_t{-1};
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ip_cands(auto fns, auto ptw_m, auto bad_m, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    const auto at = xa_air_fn_attrs(fn);
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    const auto ok0 = al_and(
      al_has(ptw_m, nm),
      [&]() -> AlVal {
        return al_and(
          (!(al_has(bad_m, nm))),
          [&]() -> AlVal {
            return al_and(
              xa_air_opt_licm_tag_p(at, "loop-opt"),
              [&]() -> AlVal {
                return ((!(al_truthy(xa_air_v_has_attr_p(at, "opt-size")))) &&
                  (!(al_truthy(xa_air_v_has_attr_p(at, "wproof-body")))) &&
                  (!(al_truthy(xa_air_v_has_attr_p(at, "acr-preempt")))) &&
                  (!(al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))) &&
                  (!al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(fn))) &&
                  (xa_list_len(xa_air_fn_rets(fn)) == int64_t{1}) &&
                  (nb >= int64_t{1}) &&
                  (nb <= int64_t{24}) &&
                  (xa_list_len(xa_air_blk_params(al_at_c<0>(blocks))) == xa_air_fn_params_len(fn)));
              }
            );
          }
        );
      }
    );
    const auto ni = [&]() -> AlVal {
      if (al_truthy(ok0)) {
        return xa_air_r3ip_blks_ok(
          blocks,
          int64_t{0},
          nb,
          xa_air_fn_valtbl(fn),
          xa_air_fn_blkidx(fn),
          int64_t{0}
        );
      } else {
        return int64_t{-1};
      }
    }();
    return xa_air_r3ip_cands(
      al_tail(fns),
      ptw_m,
      bad_m,
      al_if((ni >= int64_t{0}), [&]() { return al_put(acc, nm, al_cons(fn, ni)); }, [&]() { return acc; })
    );
  }
}

// local
[[nodiscard]] int64_t xa_air_fn_params_len(auto fn) {
  return xa_list_len(xa_air_fn_params(fn));
}

// local
[[nodiscard]] AlVal xa_air_r3ip_map(auto fns, auto ptw_m, auto cands, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    const auto at = xa_air_fn_attrs(fn);
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nfn = [&]() -> AlVal {
      if (al_has(ptw_m, nm) &&
        al_truthy(xa_air_opt_licm_tag_p(at, "loop-opt")) &&
        (!(al_truthy(xa_air_v_has_attr_p(at, "wproof-body")))) &&
        (!(al_truthy(xa_air_v_has_attr_p(at, "acr-preempt")))) &&
        (!(al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, al_len(blocks)))))) {
        return xa_air_opt_ll_fn_loop(fn, cands, int64_t{8}, int64_t{600});
      } else {
        return fn;
      }
    }();
    return xa_air_r3ip_map(al_tail(fns), ptw_m, cands, al_cons(nfn, acc));
  }
}

// local
[[nodiscard]] AlVal xa_air_r3_unroll_mod(auto fns, auto ptw_m, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fns);
    const auto is_p = al_and(
      xa_air_opt_loop_enabled_p(f),
      [&]() -> AlVal {
        return al_has(ptw_m, xa_air_fn_name(f));
      }
    );
    const auto fj = al_if(al_truthy(is_p), [&]() { return xa_air_r2j_loop(f, int64_t{64}); }, [&]() { return f; });
    const auto f0 = al_if(al_eq(fj, f), [&]() { return f; }, [&]() { return xa_air_opt_l_fn_core(fj); });
    const auto f1 = al_if(al_truthy(is_p), [&]() { return xa_air_r2u_rounds(f0, int64_t{10}); }, [&]() { return f0; });
    const auto f2 = al_if(al_eq(f1, f0), [&]() { return f0; }, [&]() { return xa_air_opt_l_fn_core(xa_air_r2j_loop(f1, int64_t{64})); });
    return xa_air_r3_unroll_mod(al_tail(fns), ptw_m, al_cons(f2, acc));
  }
}

[[nodiscard]] AlVal xa_air_opt_r3_inl_pwf_fns(auto fns) {
  const auto ptw_m = xa_air_r3_ptw_twins_map(fns);
  const auto f0 = al_if((al_len(ptw_m) == int64_t{0}), [&]() { return fns; }, [&]() { return xa_air_r3_unroll_mod(fns, ptw_m, nullptr); });
  const auto bad0 = al_if((al_len(ptw_m) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return al_tail(xa_air_r3lp_scan_c_fns(f0, AlMap{}, AlMap{})); });
  const auto c1 = al_if((al_len(ptw_m) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_r3ip_cands(f0, ptw_m, bad0, AlMap{}); });
  const auto f1 = al_if((al_len(c1) == int64_t{0}), [&]() { return f0; }, [&]() { return xa_air_r3ip_map(f0, ptw_m, c1, nullptr); });
  const auto f1u = al_if(al_eq(f1, f0), [&]() { return f1; }, [&]() { return xa_air_r3_unroll_mod(f1, ptw_m, nullptr); });
  const auto bad1 = al_if(al_eq(f1u, f0), [&]() { return bad0; }, [&]() { return al_tail(xa_air_r3lp_scan_c_fns(f1u, AlMap{}, AlMap{})); });
  const auto c2 = al_if(al_eq(f1u, f0), [&]() { return AlMap{}; }, [&]() { return xa_air_r3ip_cands(f1u, ptw_m, bad1, AlMap{}); });
  const auto f2 = al_if((al_len(c2) == int64_t{0}), [&]() { return f1u; }, [&]() { return xa_air_r3ip_map(f1u, ptw_m, c2, nullptr); });
  if (al_eq(f2, f1u)) {
    return f2;
  } else {
    return xa_air_r3_unroll_mod(f2, ptw_m, nullptr);
  }
}

/// Public R2/R3 post-splice module pass driver (relocated from `xa_air_fmt` to keep it < 3000 LOC).
[[nodiscard]] AlVal xa_air_opt_r2_post_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto f0a = xa_air_opt_r2_rec_tc_peel_fn(fn);
    const auto f0b = xa_air_opt_r2_rec_leaf_fn(f0a);
    const auto f0c = xa_air_opt_r2_split_dom_eq_fn(f0b);
    const auto f0 = xa_air_opt_r3_split_dom_ule_fn(f0c);
    const auto f1 = xa_air_r2u_rounds(f0, int64_t{10});
    const auto f1b0 = al_if(al_eq(f1, f0), [&]() { return f1; }, [&]() { return xa_air_r2j_loop(f1, int64_t{64}); });
    const auto f1b = xa_air_opt_r3_fix_i32_param_fn(f1b0);
    const auto f1s = xa_air_opt_r1_sar3_fn_ex(f1b, true);
    const auto f1c0 = al_if((al_eq(f1b, f0) && al_eq(f1s, f1b)), [&]() { return f1s; }, [&]() { return xa_air_opt_l_fn_core(f1s); });
    const auto f1d = xa_air_opt_r3_dom_sar3_fn(f1c0);
    const auto f1c = xa_air_opt_r3_win_guard_fn(al_if(al_eq(f1b, f0), [&]() { return f1d; }, [&]() { return xa_air_opt_bw_fn(f1d); }));
    const auto f2a = xa_air_opt_r3_drop_dup_bce_fn(xa_air_opt_r3_wrap_cse_fn(xa_air_opt_r3_fold_i32_cmp_fn(xa_air_opt_r2_post_dom_fn(f1c))));
    const auto f2m = xa_air_opt_r3_pred_st_fwd_fn(f2a);
    const auto f2 = xa_air_opt_r16_f64_divsqrt_slp_fn(xa_air_opt_r3_dead_storex_fn(xa_air_opt_r2_memfwd_fn(xa_air_opt_r2_slp2_fn(f2m))));
    const auto f2u = xa_air_opt_r2_unswitch_leaf_fn(f2);
    const auto f2u2 = al_if(al_eq(f2u, f2), [&]() { return f2u; }, [&]() { return xa_air_r2u_rounds(f2u, int64_t{4}); });
    const auto f2j = xa_air_opt_r2_jthread_fn(f2u2);
    const auto f2s = xa_air_opt_r3_sink_dom_fn(f2j);
    const auto f2b = xa_air_opt_r2_sched_sel_fn(f2s);
    const auto f3 = xa_air_opt_r2_const_hoist_fn(f2b);
    const auto f3u0 = xa_air_opt_unbox_tag_iv_fn(f3);
    const auto f3u = xa_air_opt_r3_unbox_cbound_iv_fn(f3u0);
    const auto f4 = xa_air_opt_r2_unroll2_strided_fn(f3u);
    const auto f4s = al_if(al_eq(f4, f3u), [&]() { return f4; }, [&]() { return xa_air_opt_r1_sar3_fn_ex(f4, true); });
    const auto f5 = xa_air_opt_r3_ml_loop_fn(f4s);
    const auto f5b = xa_air_opt_r4_post_fn(f5);
    const auto f6 = xa_air_opt_r3_order_latch_fn(f5b);
    if (al_eq(f6, fn)) {
      return fn;
    } else {
      return xa_air_opt_l_cse_imm64_fn(xa_air_opt_l_hoist_imm64_fn(f6));
    }
  }
}

/// Run R2/R3/R4/R5/R9/R10 post-splice module passes with `mod-data` escape tracking.
[[nodiscard]] AlVal xa_air_opt_r2_post_mod_data(auto fns, auto mod_data) {
  const auto f1 = xa_air_opt_r3_inl_pwf_fns(fns);
  const auto f2 = xa_air_opt_r3_prop_len_ret_fns_data(
    xa_air_opt_r3_ipa_i32_pwf_fns_data(f1, mod_data),
    mod_data
  );
  return xa_air_opt_r4_post_mod_data(xa_air_opt_r2_post_mod_loop(f2, nullptr), mod_data);
}

/// Legacy 1-arg wrapper forwarding `nil` `mod-data`.
[[nodiscard]] AlVal xa_air_opt_r2_post_mod(auto fns) {
  return xa_air_opt_r2_post_mod_data(fns, nullptr);
}

// local
[[nodiscard]] AlVal xa_air_opt_r2_post_mod_loop(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_r2_post_mod_loop(
      al_tail(fns),
      al_cons(xa_air_opt_r2_post_fn(al_head(fns)), acc)
    );
  }
}

[[nodiscard]] AlVal xa_air_opt_r3_sink_dom_fn(auto fn) {
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "ffi-export")) ||
    al_truthy([&]() -> AlVal {
      const auto blks = xa_air_fn_blocks(fn);
      return (!(al_truthy(xa_air_r3sd_no_reg_blks(blks, int64_t{0}, al_len(blks)))));
    }())) {
    return fn;
  } else {
    return xa_air_r3sd_rounds(fn, int64_t{3});
  }
}

/// R3-W5A: Dominating `l.ule x K` Short-Circuit Join Splitting (`and_5 -> els_3` where `0 <= x <= K` is proven!).
/// When `P` ends in `br (l.ule x (i K)) A J` and `A` (1-pred) branches to `J` (`pred-cnt[J] == 2`, `<= 14` non-loop
/// reachable blocks in `J`'s region containing `(l.gt x K)` or `(l.lt x 0)`), clone `J`'s region for `A -> J`
/// folding `(l.gt x K) -> 0` and `(l.lt x 0) -> 0` (100% sound: `x <=u K` implies `0 <= x <= K`!).
// local
[[nodiscard]] AlVal xa_air_r3ul_has_cmp(std::vector<AlVal> iv, int64_t i, int64_t n, auto x, int64_t k) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if ((xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), x) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      ((al_equal(op, "l.gt") && al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), k)) ||
        (al_equal(op, "l.lt") && al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{0})))) {
      return true;
    } else {
      return xa_air_r3ul_has_cmp(iv, al_fx_add(i, int64_t{1}), n, x, k);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ul_fold_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto x, int64_t k, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto hit = (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), x) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      ((al_equal(op, "l.gt") && al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), k)) ||
        (al_equal(op, "l.lt") && al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{0}))));
    const auto nins = [&]() -> AlVal {
      if (al_truthy(hit)) {
        return xa_air_mk_inst(
          ds,
          "l.eq",
          al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{1})),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
      } else {
        return ins;
      }
    }();
    return xa_air_r3ul_fold_is(iv, al_fx_add(i, int64_t{1}), n, x, k, al_cons(nins, acc));
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ul_reach(auto wl, auto blocks, auto bi, int64_t jbid, auto seen, int64_t lim) {
  if (al_is_null(wl)) {
    return seen;
  } else if (lim <= int64_t{0}) {
    return nullptr;
  } else {
    const auto b = al_head(wl);
    if (al_has(seen, b)) {
      return xa_air_r3ul_reach(al_tail(wl), blocks, bi, jbid, seen, lim);
    } else {
      const auto blk = al_vec_ref(blocks, b);
      const auto at = xa_air_blk_attrs(blk);
      if (al_truthy(xa_air_v_has_attr_p(at, "handler")) ||
        al_truthy(xa_air_v_has_attr_p(at, "loop-header"))) {
        if (b == jbid) {
          return nullptr;
        } else {
          return xa_air_r3ul_reach(al_tail(wl), blocks, bi, jbid, seen, lim);
        }
      } else {
        const auto tm = xa_air_blk_term(blk);
        const auto nx = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_r2eq_targs(xa_air_term_args(tm), bi, nullptr); });
        return xa_air_r3ul_reach(
          xa_rev_prepend(nx, al_tail(wl)),
          blocks,
          bi,
          jbid,
          al_put(seen, b, true),
          al_fx_sub(lim, int64_t{1})
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ul_clone(auto bids, auto blocks, auto vren, auto bset_n, auto sfx, auto x, int64_t k, auto acc) {
  if (al_is_null(bids)) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(blocks, al_head(bids));
    const auto bn = al_cat(al_str(xa_air_blk_name(blk)), sfx);
    const auto nps = xa_air_r2u_ren_dsts(xa_air_blk_params(blk), vren, nullptr);
    const auto iv0 = xa_air_r3ul_fold_is(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      x,
      k,
      nullptr
    );
    const auto nis = xa_air_r2u_ren_insts(iv0, int64_t{0}, al_len(iv0), vren, bset_n, "", "", sfx, nullptr);
    const auto tm = xa_air_blk_term(blk);
    const auto ntm = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return nullptr;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(tm),
          xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, bset_n, "", "", sfx, nullptr),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      }
    }();
    return xa_air_r3ul_clone(
      al_tail(bids),
      blocks,
      vren,
      bset_n,
      sfx,
      x,
      k,
      al_cons(xa_air_mk_blk(int64_t{-1}, bn, nps, nis, ntm, xa_air_blk_attrs(blk)), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ul_scan(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto bi, auto pred_cnt, auto def_m) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    if (al_is_null(tm) ||
      (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
      (!al_is_null(xa_air_term_attrs(tm)))) {
      return xa_air_r3ul_scan(blocks, al_fx_add(b, int64_t{1}), nb, bi, pred_cnt, def_m);
    } else {
      const auto tas = xa_air_term_args(tm);
      const auto ci = [&]() -> AlVal {
        if ((xa_list_len(tas) >= int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var"))) {
          return al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, tas)));
        } else {
          return nullptr;
        }
      }();
      const auto cas = al_if(((!al_is_null(ci)) && al_equal(al_str(xa_air_inst_op(ci)), "l.ule")), [&]() { return xa_air_inst_args(ci); }, [&]() { return nullptr; });
      const auto abid = [&]() -> AlVal {
        if ((xa_list_len(cas) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, cas)))) &&
          (xa_air_v_op_arg1(al_nth(int64_t{1}, cas)) >= int64_t{0}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
          al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, tas))) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")) &&
          al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, tas)))) {
          return al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))));
        } else {
          return nullptr;
        }
      }();
      const auto jbid = al_if(al_is_null(abid), [&]() { return nullptr; }, [&]() { return al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas)))); });
      const auto ablk = [&]() -> AlVal {
        if ((!al_is_null(abid)) &&
          (!al_is_null(jbid)) &&
          (!(abid == jbid)) &&
          al_equal(al_get(pred_cnt, abid), int64_t{1}) &&
          al_equal(al_get(pred_cnt, jbid), int64_t{2})) {
          return al_vec_ref(blocks, abid);
        } else {
          return nullptr;
        }
      }();
      const auto atm = al_if(al_is_null(ablk), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(ablk); });
      const auto atas = [&]() -> AlVal {
        if ((!al_is_null(atm)) &&
          al_equal(al_str(xa_air_term_op(atm)), "br") &&
          al_is_null(xa_air_term_attrs(atm))) {
          return xa_air_term_args(atm);
        } else {
          return nullptr;
        }
      }();
      const auto jnm = al_if(al_is_null(jbid), [&]() { return ""; }, [&]() { return al_str(xa_air_blk_name(al_vec_ref(blocks, jbid))); });
      const auto a_to_j = ((xa_list_len(atas) >= int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, atas)), al_sym("blk-ref")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, atas))), jnm) &&
        al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, atas))));
      const auto x = al_if(al_truthy(a_to_j), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{0}, cas)); }, [&]() { return nullptr; });
      const auto k = al_if(al_truthy(a_to_j), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{1}, cas)); }, [&]() { return int64_t{0}; });
      const auto rset = [&]() -> AlVal {
        if (al_truthy(a_to_j) &&
          al_truthy(xa_air_r3ul_has_cmp(
            xa_air_blk_insts(al_vec_ref(blocks, jbid)),
            int64_t{0},
            al_len(xa_air_blk_insts(al_vec_ref(blocks, jbid))),
            x,
            k
          ))) {
          return xa_air_r3ul_reach(al_list(jbid), blocks, bi, jbid, AlMap{}, int64_t{18});
        } else {
          return nullptr;
        }
      }();
      if (!al_is_null(rset)) {
        return al_list(abid, jbid, x, k, rset, al_map_keys(rset));
      } else {
        return xa_air_r3ul_scan(blocks, al_fx_add(b, int64_t{1}), nb, bi, pred_cnt, def_m);
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ul_find_clamp(std::vector<AlVal> iv, int64_t i, int64_t n, auto gt_m, auto lt_m, int64_t nsel, auto b0_dset, auto skip_x) {
  if (i >= n) {
    if (nsel < int64_t{4}) {
      return nullptr;
    } else {
      return xa_air_r3ul_match_clamp(al_map_keys(gt_m), gt_m, lt_m);
    }
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ns1 = al_if(al_equal(op, "l.select"), [&]() { return al_fx_add(nsel, int64_t{1}); }, [&]() { return nsel; });
    const auto two = ((xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")));
    const auto x = al_if(al_truthy(two), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{0}, as)); }, [&]() { return nullptr; });
    const auto k = al_if(al_truthy(two), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{1}, as)); }, [&]() { return int64_t{0}; });
    const auto okx = al_and(
      two,
      [&]() -> AlVal {
        return al_and(
          (!(al_equal(x, skip_x))),
          [&]() -> AlVal {
            return al_and((!(al_has(b0_dset, x))), [&]() -> AlVal { return xa_air_s3_fixnum_p(k); });
          }
        );
      }
    );
    const auto gm1 = al_if((al_truthy(okx) && al_equal(op, "l.gt") && (k > int64_t{0})), [&]() { return al_put(gt_m, x, k); }, [&]() { return gt_m; });
    const auto lm1 = al_if((al_truthy(okx) && al_equal(op, "l.lt") && (k == int64_t{0})), [&]() { return al_put(lt_m, x, true); }, [&]() { return lt_m; });
    return xa_air_r3ul_find_clamp(iv, al_fx_add(i, int64_t{1}), n, gm1, lm1, ns1, b0_dset, skip_x);
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ul_match_clamp(auto ks, auto gt_m, auto lt_m) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_has(lt_m, al_head(ks))) {
    return al_cons(al_head(ks), al_get(gt_m, al_head(ks)));
  } else {
    return xa_air_r3ul_match_clamp(al_tail(ks), gt_m, lt_m);
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ul_add_dsts(auto ds, auto acc) {
  if (al_is_null(ds)) {
    return acc;
  } else {
    return xa_air_r3ul_add_dsts(al_tail(ds), al_put(acc, xa_air_v_param_name(al_head(ds)), true));
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ul_blk_dset(std::vector<AlVal> iv, int64_t i, int64_t n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_r3ul_blk_dset(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_r3ul_add_dsts(xa_air_inst_dsts(al_vec_ref(iv, i)), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ul_guard_scan(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto bi, auto pc, auto skip_x, auto orig_jnm) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto at = xa_air_blk_attrs(blk);
    const auto iv = xa_air_blk_insts(blk);
    const auto ok0 = ((b > int64_t{0}) &&
      al_equal(al_str(xa_air_blk_name(blk)), orig_jnm) &&
      al_is_null(xa_air_blk_params(blk)) &&
      al_equal(al_get(pc, b), int64_t{1}) &&
      (!(al_truthy(xa_air_v_has_attr_p(at, "handler")))) &&
      (!(al_truthy(xa_air_v_has_attr_p(at, "loop-header")))) &&
      (!(al_truthy(xa_air_v_has_attr_p(at, "cold")))) &&
      (al_len(iv) >= int64_t{8}));
    const auto bd = al_if(al_truthy(ok0), [&]() { return xa_air_r3ul_blk_dset(iv, int64_t{0}, al_len(iv), AlMap{}); }, [&]() { return nullptr; });
    const auto cl = [&]() -> AlVal {
      if (al_truthy(ok0)) {
        return xa_air_r3ul_find_clamp(
          iv,
          int64_t{0},
          al_len(iv),
          AlMap{},
          AlMap{},
          int64_t{0},
          bd,
          skip_x
        );
      } else {
        return nullptr;
      }
    }();
    const auto rset = al_if((!al_is_null(cl)), [&]() { return xa_air_r3ul_reach(al_list(b), blocks, bi, b, AlMap{}, int64_t{18}); }, [&]() { return nullptr; });
    if (!al_is_null(rset)) {
      return al_list(b, al_head(cl), al_tail(cl), rset, al_map_keys(rset));
    } else {
      return xa_air_r3ul_guard_scan(blocks, al_fx_add(b, int64_t{1}), nb, bi, pc, skip_x, orig_jnm);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ul_pick_vnm(auto pfx, auto vt, int64_t k) {
  const auto c = al_cat(pfx, al_str(k));
  if (al_has(vt, c)) {
    return xa_air_r3ul_pick_vnm(pfx, vt, al_fx_add(k, int64_t{1}));
  } else {
    return c;
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ul_pick_bnm(auto pfx, auto bi, int64_t k) {
  const auto c = al_cat(pfx, al_str(k));
  if (al_has(bi, c)) {
    return xa_air_r3ul_pick_bnm(pfx, bi, al_fx_add(k, int64_t{1}));
  } else {
    return c;
  }
}

/// On the FALSE branch of `l.ule x K` (`K >= 0`), `x` is NOT in `[0, K]`, so `(l.gt x K)` is equivalent to `(l.ge x 0)`
/// and `(l.select (l.lt x 0) a (l.select (l.gt x K) b c))` becomes `(l.select (l.lt x 0) a b)` (`c` dead!).
// local
[[nodiscard]] AlVal xa_air_r3ul_fold_oob_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto x, int64_t k, auto lt_v, auto gt_v, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dnm = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_param_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto is_gt = ((!al_is_null(dnm)) &&
      al_equal(op, "l.gt") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), x) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), k));
    const auto is_lt = ((!al_is_null(dnm)) &&
      al_equal(op, "l.lt") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), x) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{0}));
    const auto gt1 = al_if(al_truthy(is_gt), [&]() { return dnm; }, [&]() { return gt_v; });
    const auto lt1 = al_if(al_truthy(is_lt), [&]() { return dnm; }, [&]() { return lt_v; });
    const auto nins = [&]() -> AlVal {
      if (al_truthy(is_gt)) {
        return xa_air_mk_inst(
          ds,
          "l.ge",
          al_list(al_list(al_sym("var"), x), al_list(al_sym("imm-i"), int64_t{0})),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
      } else {
        return ins;
      }
    }();
    return xa_air_r3ul_fold_oob_is(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      x,
      k,
      lt1,
      gt1,
      al_cons(nins, acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ul_simp_oob_sel(std::vector<AlVal> iv, int64_t i, int64_t n, auto lt_v, auto gt_v, auto lt_sel, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dnm = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_param_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto is_ls = ((!al_is_null(lt_v)) &&
      (!al_is_null(dnm)) &&
      al_equal(op, "l.select") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), lt_v));
    const auto ls1 = al_if(al_truthy(is_ls), [&]() { return al_put(lt_sel, dnm, al_nth(int64_t{1}, as)); }, [&]() { return lt_sel; });
    const auto is_gs = ((!al_is_null(gt_v)) &&
      al_equal(op, "l.select") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), gt_v) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var")) &&
      al_has(ls1, xa_air_v_op_arg1(al_nth(int64_t{2}, as))));
    const auto nins = [&]() -> AlVal {
      if (al_truthy(is_gs)) {
        return xa_air_mk_inst(
          ds,
          "l.select",
          al_list(
            al_nth(int64_t{0}, as),
            al_nth(int64_t{1}, as),
            al_get(ls1, xa_air_v_op_arg1(al_nth(int64_t{2}, as)))
          ),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
      } else {
        return ins;
      }
    }();
    return xa_air_r3ul_simp_oob_sel(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      lt_v,
      gt_v,
      ls1,
      al_cons(nins, acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ul_find_v(std::vector<AlVal> iv, int64_t i, int64_t n, auto op_s, auto x, int64_t k) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    if (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_equal(op, op_s) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), x) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), k)) {
      return xa_air_v_param_name(al_head(ds));
    } else {
      return xa_air_r3ul_find_v(iv, al_fx_add(i, int64_t{1}), n, op_s, x, k);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ul_oob_blk(auto blk, auto x, int64_t k) {
  const auto iv = xa_air_blk_insts(blk);
  const auto n = al_len(iv);
  const auto lt_v = xa_air_r3ul_find_v(iv, int64_t{0}, n, "l.lt", x, int64_t{0});
  const auto gt_v = xa_air_r3ul_find_v(iv, int64_t{0}, n, "l.gt", x, k);
  if (al_is_null(lt_v) || al_is_null(gt_v)) {
    return blk;
  } else {
    const auto iv1 = xa_air_r3ul_fold_oob_is(iv, int64_t{0}, n, x, k, nullptr, nullptr, nullptr);
    const auto iv2 = xa_air_r3ul_simp_oob_sel(iv1, int64_t{0}, al_len(iv1), lt_v, gt_v, AlMap{}, nullptr);
    return xa_air_mk_blk(
      xa_air_blk_id(blk),
      xa_air_blk_name(blk),
      xa_air_blk_params(blk),
      iv2,
      xa_air_blk_term(blk),
      xa_air_blk_attrs(blk)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ul_guard_fn(auto fn, auto skip_x, int64_t skip_k, auto orig_jnm) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto at = xa_air_fn_attrs(fn);
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    al_truthy(xa_air_v_has_attr_p(at, "opt-size")) ||
    al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) ||
    (nb < int64_t{4}) ||
    (nb > int64_t{64}) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb))) {
    return fn;
  } else {
    const auto bi = xa_air_fn_blkidx(fn);
    const auto vt = xa_air_fn_valtbl(fn);
    const auto pc = xa_air_opt_l_dp_pred_counts(blocks, int64_t{0}, nb, bi, AlMap{});
    const auto it = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
    const auto hit = xa_air_r3ul_guard_scan(blocks, int64_t{0}, nb, bi, pc, skip_x, orig_jnm);
    if (al_is_null(hit)) {
      return fn;
    } else {
      const auto jbid = al_nth(int64_t{0}, hit);
      const auto x = al_nth(int64_t{1}, hit);
      const auto k = al_nth(int64_t{2}, hit);
      const auto rset = al_nth(int64_t{3}, hit);
      const auto rbids = al_nth(int64_t{4}, hit);
      const auto db = xa_air_r2eq_dset(rbids, blocks, AlMap{}, AlMap{});
      if ((!(al_truthy(xa_air_r2eq_no_tgts_p(al_map_keys(al_tail(db)), it)))) ||
        (!(al_truthy(xa_air_r2u_no_esc(blocks, int64_t{0}, nb, rset, al_head(db))))) ||
        (!(al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, al_put(al_head(db), x, true)))))) {
        return fn;
      } else {
        const auto sfx = xa_air_r2_pick_sfx(
          "_ug",
          al_map_keys(al_head(db)),
          al_map_keys(al_tail(db)),
          vt,
          bi,
          int64_t{1}
        );
        const auto cnm = xa_air_r3ul_pick_vnm("_ugc", vt, int64_t{1});
        const auto onm = xa_air_r3ul_pick_bnm(
          al_cat(al_str(xa_air_blk_name(al_vec_ref(blocks, jbid))), "_uo"),
          bi,
          int64_t{1}
        );
        const auto vren = xa_air_r2u_build_vren(al_map_keys(al_head(db)), sfx, AlMap{});
        const auto jblk0 = xa_air_r3ul_oob_blk(al_vec_ref(blocks, jbid), skip_x, skip_k);
        const auto blks0 = xa_air_r2_apply_edits(blocks, int64_t{0}, nb, al_put(AlMap{}, jbid, jblk0), nullptr);
        const auto clones = xa_air_r3ul_clone(rbids, blks0, vren, al_tail(db), sfx, x, k, nullptr);
        const auto jnm = al_str(xa_air_blk_name(jblk0));
        const auto in_nm = al_cat(jnm, sfx);
        const auto gblk = xa_air_mk_blk(
          jbid,
          jnm,
          nullptr,
          xa_air_list_to_vec(
            al_list(
              xa_air_mk_inst(
                al_list(al_list(cnm, "b1")),
                "l.ule",
                al_list(al_list(al_sym("var"), x), al_list(al_sym("imm-i"), k)),
                nullptr,
                nullptr,
                nullptr
              )
            )
          ),
          xa_air_mk_term(
            "br",
            al_list(
              al_list(al_sym("var"), cnm),
              al_list(al_sym("blk-ref"), in_nm, nullptr),
              al_list(al_sym("blk-ref"), onm, nullptr)
            ),
            nullptr,
            nullptr
          ),
          xa_air_blk_attrs(jblk0)
        );
        const auto oblk = xa_air_mk_blk(
          int64_t{-1},
          onm,
          nullptr,
          xa_air_blk_insts(jblk0),
          xa_air_blk_term(jblk0),
          al_cons("cold", xa_air_blk_attrs(jblk0))
        );
        const auto blks1 = xa_air_r2_apply_edits(blks0, int64_t{0}, nb, al_put(AlMap{}, jbid, gblk), nullptr);
        return xa_air_opt_l_fn_core(
          xa_air_opt_rebuild_fn(
            fn,
            xa_air_opt_l_append_blks(blks1, int64_t{0}, nb, al_cons(oblk, clones), nullptr)
          )
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ul_map_oob(auto blks, auto jcnm, auto x, int64_t k, auto acc) {
  if (al_is_null(blks)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(blks);
    return xa_air_r3ul_map_oob(
      al_tail(blks),
      jcnm,
      x,
      k,
      al_cons(al_if(al_equal(al_str(xa_air_blk_name(b)), jcnm), [&]() { return xa_air_r3ul_oob_blk(b, x, k); }, [&]() { return b; }), acc)
    );
  }
}

[[nodiscard]] AlVal xa_air_opt_r3_split_dom_ule_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto at = xa_air_fn_attrs(fn);
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    al_truthy(xa_air_v_has_attr_p(at, "opt-size")) ||
    al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) ||
    (nb < int64_t{5}) ||
    (nb > int64_t{48}) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb))) {
    return fn;
  } else {
    const auto bi = xa_air_fn_blkidx(fn);
    const auto vt = xa_air_fn_valtbl(fn);
    const auto pc = xa_air_opt_l_dp_pred_counts(blocks, int64_t{0}, nb, bi, AlMap{});
    const auto def_m = al_nth(int64_t{0}, xa_air_r1_scan_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
    const auto it = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
    const auto hit = xa_air_r3ul_scan(blocks, int64_t{0}, nb, bi, pc, def_m);
    if (al_is_null(hit)) {
      return fn;
    } else {
      const auto abid = al_nth(int64_t{0}, hit);
      const auto jbid = al_nth(int64_t{1}, hit);
      const auto x = al_nth(int64_t{2}, hit);
      const auto k = al_nth(int64_t{3}, hit);
      const auto rset = al_nth(int64_t{4}, hit);
      const auto rbids = al_nth(int64_t{5}, hit);
      const auto db = xa_air_r2eq_dset(rbids, blocks, AlMap{}, AlMap{});
      if ((!(al_truthy(xa_air_r2eq_no_tgts_p(al_map_keys(al_tail(db)), it)))) ||
        (!(al_truthy(xa_air_r2u_no_esc(blocks, int64_t{0}, nb, rset, al_head(db))))) ||
        (!(al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, al_put(al_head(db), x, true)))))) {
        return fn;
      } else {
        const auto sfx = xa_air_r2_pick_sfx(
          "_ul",
          al_map_keys(al_head(db)),
          al_map_keys(al_tail(db)),
          vt,
          bi,
          int64_t{1}
        );
        const auto vren = xa_air_r2u_build_vren(al_map_keys(al_head(db)), sfx, AlMap{});
        const auto ablk = al_vec_ref(blocks, abid);
        const auto atm = xa_air_blk_term(ablk);
        const auto atas = xa_air_term_args(atm);
        const auto aci = al_if(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, atas)), al_sym("var")), [&]() { return al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, atas))); }, [&]() { return nullptr; });
        const auto acas = al_if(((!al_is_null(aci)) && al_equal(al_str(xa_air_inst_op(aci)), "l.ule")), [&]() { return xa_air_inst_args(aci); }, [&]() { return nullptr; });
        const auto has_y = al_and(
          (xa_list_len(acas) == int64_t{2}),
          [&]() -> AlVal {
            return al_and(
              al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, acas)), al_sym("var")),
              [&]() -> AlVal {
                return al_and(
                  al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, acas)), al_sym("imm-i")),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, acas))),
                      [&]() -> AlVal {
                        return (xa_air_v_op_arg1(al_nth(int64_t{1}, acas)) >= int64_t{0});
                      }
                    );
                  }
                );
              }
            );
          }
        );
        const auto clones0 = xa_air_r3ul_clone(rbids, blocks, vren, al_tail(db), sfx, x, k, nullptr);
        const auto jcnm = al_cat(al_str(xa_air_blk_name(al_vec_ref(blocks, jbid))), sfx);
        const auto clones = [&]() -> AlVal {
          if (al_truthy(has_y)) {
            return xa_air_r3ul_map_oob(
              clones0,
              jcnm,
              xa_air_v_op_arg1(al_nth(int64_t{0}, acas)),
              xa_air_v_op_arg1(al_nth(int64_t{1}, acas)),
              nullptr
            );
          } else {
            return clones0;
          }
        }();
        const auto jref = al_nth(int64_t{2}, atas);
        const auto nablk = xa_air_mk_blk(
          abid,
          xa_air_blk_name(ablk),
          xa_air_blk_params(ablk),
          xa_air_blk_insts(ablk),
          xa_air_mk_term(
            "br",
            al_list(
              al_nth(int64_t{0}, atas),
              al_nth(int64_t{1}, atas),
              al_list(
                al_sym("blk-ref"),
                al_cat(al_str(xa_air_v_op_arg1(jref)), sfx),
                al_nth(int64_t{2}, jref)
              )
            ),
            xa_air_term_src(atm),
            nullptr
          ),
          xa_air_blk_attrs(ablk)
        );
        const auto blks1 = xa_air_r2_apply_edits(blocks, int64_t{0}, nb, al_put(AlMap{}, abid, nablk), nullptr);
        return xa_air_r3ul_guard_fn(
          xa_air_opt_l_fn_core(
            xa_air_opt_rebuild_fn(
              fn,
              xa_air_opt_l_append_blks(blks1, int64_t{0}, nb, clones, nullptr)
            )
          ),
          x,
          k,
          al_str(xa_air_blk_name(al_vec_ref(blocks, jbid)))
        );
      }
    }
  }
}

/// Collect block params that only ever receive `p0nm` (directly or across loop-header phis).
// local
[[nodiscard]] AlVal xa_air_r3lp_rec_args(auto ps, auto as, auto pm) {
  if (al_is_null(ps) || al_is_null(as)) {
    return pm;
  } else {
    const auto pn = xa_air_v_param_name(al_head(ps));
    const auto a = al_head(as);
    const auto v = al_if(al_eq(xa_air_v_op_tag(a), al_sym("var")), [&]() { return xa_air_v_op_arg1(a); }, [&]() { return nullptr; });
    const auto cur = al_get(pm, pn);
    return xa_air_r3lp_rec_args(
      al_tail(ps),
      al_tail(as),
      al_put(pm, pn, [&]() -> AlVal {
        if (al_is_null(v)) {
          return al_sym("bad");
        } else if (al_eq(cur, al_sym("bad"))) {
          return al_sym("bad");
        } else {
          return al_cons(v, cur);
        }
      }())
    );
  }
}

/// Scan terminator block-ref arguments for non-entry, non-handler, non-inst-target blocks into `pm`.
// local
[[nodiscard]] AlVal xa_air_r3lp_scan_targs(auto tas, auto bi, auto blks, auto it, auto pm) {
  if (al_is_null(tas)) {
    return pm;
  } else {
    const auto op = al_head(tas);
    const auto tg = xa_air_v_op_tag(op);
    if (al_eq(tg, al_sym("blk-ref"))) {
      const auto bnm = al_str(xa_air_v_op_arg1(op));
      const auto bid = al_get(bi, bnm);
      const auto blk = al_if(((!al_is_null(bid)) && (bid > int64_t{0}) && (!(al_has(it, bnm)))), [&]() { return al_vec_ref(blks, bid); }, [&]() { return nullptr; });
      const auto ok = ((!al_is_null(blk)) &&
        (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))));
      return xa_air_r3lp_scan_targs(
        al_tail(tas),
        bi,
        blks,
        it,
        al_if(al_truthy(ok), [&]() { return xa_air_r3lp_rec_args(xa_air_blk_params(blk), al_nth(int64_t{2}, op), pm); }, [&]() { return pm; })
      );
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r3lp_scan_targs(al_cons(al_nth(int64_t{2}, op), al_tail(tas)), bi, blks, it, pm);
    } else {
      return xa_air_r3lp_scan_targs(al_tail(tas), bi, blks, it, pm);
    }
  }
}

/// Accumulate incoming terminator arguments per non-entry block param using precomputed `it` inst-target set.
// local
[[nodiscard]] AlVal xa_air_r3lp_scan_blks_it(std::vector<AlVal> blks, int64_t b, int64_t nb, auto bi, auto it, auto pm) {
  if (b >= nb) {
    return pm;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blks, b));
    return xa_air_r3lp_scan_blks_it(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      bi,
      it,
      al_if(al_is_null(tm), [&]() { return pm; }, [&]() { return xa_air_r3lp_scan_targs(xa_air_term_args(tm), bi, blks, it, pm); })
    );
  }
}

/// Collect incoming terminator args for non-entry, non-handler, non-inst-target block params across `blks`.
// local
[[nodiscard]] AlVal xa_air_r3lp_scan_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto bi, auto pm) {
  return xa_air_r3lp_scan_blks_it(
    blks,
    b,
    nb,
    bi,
    xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{}),
    pm
  );
}

// local
[[nodiscard]] AlVal xa_air_r3lp_in_eq_p(auto vs, auto eqm, auto pn) {
  if (al_is_null(vs)) {
    return true;
  } else if (al_equal(al_head(vs), pn) || al_has(eqm, al_head(vs))) {
    return xa_air_r3lp_in_eq_p(al_tail(vs), eqm, pn);
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_eq_step(auto ks, auto pm, auto eqm, auto chg) {
  if (al_is_null(ks)) {
    return al_cons(eqm, chg);
  } else {
    const auto k = al_head(ks);
    const auto vs = al_get(pm, k);
    if (al_has(eqm, k) ||
      al_eq(vs, al_sym("bad")) ||
      al_is_null(vs) ||
      (!(al_truthy(xa_air_r3lp_in_eq_p(vs, eqm, k))))) {
      return xa_air_r3lp_eq_step(al_tail(ks), pm, eqm, chg);
    } else {
      return xa_air_r3lp_eq_step(al_tail(ks), pm, al_put(eqm, k, true), true);
    }
  }
}

/// Injective length-prefixed pair key `(base, idx)`: collision-free for all SSA identifier strings.
// local
[[nodiscard]] AlVal xa_air_r3lp_pair_key(auto a, auto b) {
  return al_cat(al_str(al_len(a)), ":", a, ":", b);
}

/// Resolve the canonical vector base whose length is represented by `len-op`:
/// `(l.load (type i64) base (i 3))` where `base` has `(kind *-vec)` -> `base`; or nil.
// local
[[nodiscard]] AlVal xa_air_r3lp_len_base(auto len_op, auto def_m, auto vt) {
  if (!(al_eq(xa_air_v_op_tag(len_op), al_sym("var")))) {
    return nullptr;
  } else {
    const auto ins = al_get(def_m, xa_air_v_op_arg1(len_op));
    if (al_is_null(ins)) {
      return nullptr;
    } else {
      const auto iop = al_str(xa_air_inst_op(ins));
      const auto as = xa_air_inst_args(ins);
      if (al_equal(iop, "l.load") &&
        (xa_list_len(as) == int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
        al_truthy(xa_air_dp_vec_kind_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), vt))) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), int64_t{3})) {
        return xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      } else {
        return nullptr;
      }
    }
  }
}

/// True when `base` has `(len-is L)` (`L > 0`) and constant `k` satisfies `0 <= k < L`.
// local
[[nodiscard]] AlVal xa_air_r3lp_const_in_base_p(auto base, int64_t k, auto vt) {
  const auto lf = xa_air_r3lp_len_fact(xa_air_v_val_facts(base, vt));
  return al_and(
    al_is_pair(lf),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(lf)),
        [&]() -> AlVal {
          return al_and(
            xa_air_s3_fixnum_p(al_head(al_tail(lf))),
            [&]() -> AlVal {
              return ((k >= int64_t{0}) && (k < al_head(al_tail(lf))));
            }
          );
        }
      );
    }
  );
}

/// True when `(base, idx-op)` is proven strictly in-bounds of `base`'s own element payload `[0, len(base))`!
// local
[[nodiscard]] AlVal xa_air_r3lp_idx_safe_p(auto base, auto idx_op, auto vt, auto nn_m) {
  const auto tg = xa_air_v_op_tag(idx_op);
  if (al_eq(tg, al_sym("imm-i"))) {
    const auto k = xa_air_v_op_arg1(idx_op);
    return al_and(
      xa_air_s3_fixnum_p(k),
      [&]() -> AlVal {
        return xa_air_r3lp_const_in_base_p(base, k, vt);
      }
    );
  } else if (al_eq(tg, al_sym("var"))) {
    const auto v = xa_air_v_op_arg1(idx_op);
    const auto rg = xa_air_opt_bw_range_fact(xa_air_v_val_facts(v, vt));
    const auto lf = xa_air_r3lp_len_fact(xa_air_v_val_facts(base, vt));
    return al_or(
      al_has(nn_m, xa_air_r3lp_pair_key(base, al_cat("v:", v))),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(rg)),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(lf),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(al_tail(lf)),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_s3_fixnum_p(al_head(rg)),
                      [&]() -> AlVal {
                        return al_and(
                          xa_air_s3_fixnum_p(al_tail(rg)),
                          [&]() -> AlVal {
                            return al_and(
                              xa_air_s3_fixnum_p(al_head(al_tail(lf))),
                              [&]() -> AlVal {
                                return ((al_head(rg) >= int64_t{0}) && (al_tail(rg) < al_head(al_tail(lf))));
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
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_kind_is_p(auto fs, auto k) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_str(al_head(al_head(fs))), "kind") &&
    al_is_pair(al_tail(al_head(fs))) &&
    al_equal(al_str(al_head(al_tail(al_head(fs)))), k)) {
    return true;
  } else {
    return xa_air_r3lp_kind_is_p(al_tail(fs), k);
  }
}

// local
[[nodiscard]] int64_t xa_air_r3lp_elem_sz(auto fs, auto ty_s) {
  if (al_equal(ty_s, "i32") && al_truthy(xa_air_r3lp_kind_is_p(fs, "i32-vec"))) {
    return int64_t{4};
  } else if (al_equal(ty_s, "i64") && al_truthy(xa_air_r3lp_kind_is_p(fs, "i64-vec"))) {
    return int64_t{8};
  } else if (al_equal(ty_s, "f64") && al_truthy(xa_air_r3lp_kind_is_p(fs, "f64-vec"))) {
    return int64_t{8};
  } else if (al_equal(ty_s, "i8") && al_truthy(xa_air_r3lp_kind_is_p(fs, "u8-vec"))) {
    return int64_t{1};
  } else if (al_equal(ty_s, "val") && al_truthy(xa_air_r3lp_kind_is_p(fs, "vec"))) {
    return int64_t{8};
  } else {
    return int64_t{-1};
  }
}

/// Optional inductive `l1` map (`var -> (len-is L)`) proven solely via entry facts + header-safe `lp-m` ret0 calls + phis.
/// By strong induction on execution step `t`, verifying every store in `fn` lies strictly in `[11, 11+L*esz)` under `l1`
/// proves zero headers are ever mutated, establishing `len(v) == L` for all `v in l1` at every step `t`!
// local
[[nodiscard]] AlVal xa_air_r3lp_hdr_safe_op_p(auto op, auto as, auto vt, auto nn_m, auto l1, auto m8) {
  if (al_truthy(xa_air_r3ds_pure_op_p(op)) ||
    al_equal(op, "l.fadd") ||
    al_equal(op, "l.fsub") ||
    al_equal(op, "l.fmul") ||
    al_equal(op, "l.fdiv") ||
    al_equal(op, "l.fsqrt") ||
    al_equal(op, "l.ffloor") ||
    al_equal(op, "l.fceil") ||
    al_equal(op, "l.ftrunc") ||
    al_equal(op, "l.bitcast") ||
    al_equal(op, "l.tag") ||
    al_equal(op, "l.sdiv") ||
    al_equal(op, "l.srem") ||
    al_equal(op, "l.udiv") ||
    al_equal(op, "l.urem") ||
    al_equal(op, "l.umulh") ||
    al_equal(op, "l.shr") ||
    al_equal(op, "l.lshr") ||
    al_equal(op, "l.fneg") ||
    al_equal(op, "l.fabs") ||
    al_equal(op, "l.i2f") ||
    al_equal(op, "l.f2i") ||
    al_equal(op, "l.feq") ||
    al_equal(op, "l.flt") ||
    al_equal(op, "l.fle") ||
    al_equal(op, "l.fgt") ||
    al_equal(op, "l.fge") ||
    al_equal(op, "v.load") ||
    al_equal(op, "v.add") ||
    al_equal(op, "v.sub") ||
    al_equal(op, "v.mul") ||
    al_equal(op, "v.div") ||
    al_equal(op, "v.sqrt") ||
    al_equal(op, "v.broadcast") ||
    al_equal(op, "v.pack") ||
    al_equal(op, "v.packh") ||
    al_equal(op, "v.extract")) {
    return true;
  } else if (al_equal(op, "l.store") &&
    (xa_list_len(as) >= int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{2}, as))))) {
    const auto base = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
    const auto fs = xa_air_v_val_facts(base, vt);
    const auto esz = xa_air_r3lp_elem_sz(fs, al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))));
    const auto d = xa_air_v_op_arg1(al_nth(int64_t{2}, as));
    return al_and(
      (esz > int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          (d >= int64_t{11}),
          [&]() -> AlVal {
            return al_and(
              (al_fx_sub(d, int64_t{11}) == al_fx_mul(al_div(al_fx_sub(d, int64_t{11}), esz), esz)),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto k = al_div(al_fx_sub(d, int64_t{11}), esz);
                  return al_or(
                    xa_air_r3lp_const_in_base_p(base, k, vt),
                    [&]() -> AlVal {
                      return al_or(
                        xa_air_r6_r3lp_l1_in_base_p(base, k, l1),
                        [&]() -> AlVal {
                          return al_or(
                            al_has(nn_m, xa_air_r3lp_pair_key(base, al_cat("i:", al_str(k)))),
                            [&]() -> AlVal {
                              return [&]() -> AlVal {
                                const auto ml = al_get(nn_m, al_cat("ml:", base));
                                return ((!al_is_null(ml)) && (k < ml));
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
      }
    );
  } else if (al_equal(op, "l.storex") &&
    (xa_list_len(as) >= int64_t{5}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, as)), al_sym("imm-i")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, as)), al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{4}, as))))) {
    const auto base = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
    const auto fs = xa_air_v_val_facts(base, vt);
    const auto esz = xa_air_r3lp_elem_sz(fs, al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))));
    const auto disp = xa_air_v_op_arg1(al_nth(int64_t{4}, as));
    return al_and(
      (esz > int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{3}, as)), esz),
          [&]() -> AlVal {
            return al_and(
              (disp >= int64_t{11}),
              [&]() -> AlVal {
                return al_and(
                  (al_fx_sub(disp, int64_t{11}) == al_fx_mul(al_div(al_fx_sub(disp, int64_t{11}), esz), esz)),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      const auto c = al_div(al_fx_sub(disp, int64_t{11}), esz);
                      if (c == int64_t{0}) {
                        return xa_air_r3lp_idx_safe_p(base, al_nth(int64_t{2}, as), vt, nn_m);
                      } else {
                        return xa_air_r6_r3lp_storex_off_ok(base, al_nth(int64_t{2}, as), c, fs, nn_m, l1, m8);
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
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_insts_len_safe_p(std::vector<AlVal> iv, int64_t i, int64_t n, auto lp_m, auto vt, auto nn_m, auto l1, auto m8) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (al_equal(op, "call") || al_equal(op, "call.u")) {
      if ((xa_list_len(as) >= int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
        al_has(lp_m, al_str(xa_air_v_op_arg1(al_head(as))))) {
        return xa_air_r3lp_insts_len_safe_p(iv, al_fx_add(i, int64_t{1}), n, lp_m, vt, nn_m, l1, m8);
      } else {
        return nullptr;
      }
    } else if (al_equal(op, "call.rt") &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
      al_truthy(xa_be_x64_noreturn_rt_p(al_str(xa_air_v_op_arg1(al_head(as)))))) {
      return xa_air_r3lp_insts_len_safe_p(iv, al_fx_add(i, int64_t{1}), n, lp_m, vt, nn_m, l1, m8);
    } else if (al_truthy(xa_air_r3lp_hdr_safe_op_p(op, as, vt, nn_m, l1, m8))) {
      return xa_air_r3lp_insts_len_safe_p(iv, al_fx_add(i, int64_t{1}), n, lp_m, vt, nn_m, l1, m8);
    } else {
      return nullptr;
    }
  }
}

/// Extract list of `(base . idx-key)` facts from `(l.ult idx len_base)`:
// local
[[nodiscard]] AlVal xa_air_r3lp_br_ult_pair(auto c_op, auto def_m, auto vt) {
  if (!(al_eq(xa_air_v_op_tag(c_op), al_sym("var")))) {
    return nullptr;
  } else {
    const auto ci = al_get(def_m, xa_air_v_op_arg1(c_op));
    const auto cas = al_if(((!al_is_null(ci)) && al_equal(al_str(xa_air_inst_op(ci)), "l.ult")), [&]() { return xa_air_inst_args(ci); }, [&]() { return nullptr; });
    const auto base = al_if((xa_list_len(cas) == int64_t{2}), [&]() { return xa_air_r3lp_len_base(al_nth(int64_t{1}, cas), def_m, vt); }, [&]() { return nullptr; });
    if (al_is_null(base)) {
      return nullptr;
    } else {
      const auto a0 = al_nth(int64_t{0}, cas);
      if (al_eq(xa_air_v_op_tag(a0), al_sym("var"))) {
        return al_cons(base, al_cat("v:", xa_air_v_op_arg1(a0)));
      } else if (al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0))) &&
        (xa_air_v_op_arg1(a0) >= int64_t{0})) {
        return al_cons(base, al_cat("i:", al_str(xa_air_v_op_arg1(a0))));
      } else {
        return nullptr;
      }
    }
  }
}

/// `xa-air-r3lp-nn-edge` and `xa-air-r3lp-nn-add-ps` live in `src/xa_air_opt_r5.aln` (keeps `r3.aln` <= 3,000 LOC).
// local
[[nodiscard]] AlVal xa_air_r3lp_hdr_dfs(auto wl, std::vector<AlVal> blks, int64_t nb, auto kids, auto idom, auto pc, auto def_m, auto lp_m, auto vt, auto l1, auto m8) {
  if (al_is_null(wl)) {
    return true;
  } else {
    const auto e = al_head(wl);
    const auto b = al_head(e);
    const auto nn0 = al_tail(e);
    const auto blk = al_vec_ref(blks, b);
    const auto nn1 = [&]() -> AlVal {
      if (b > int64_t{0}) {
        return xa_air_r3lp_nn_add_ps(
          xa_air_blk_params(blk),
          int64_t{0},
          blks,
          nb,
          al_str(xa_air_blk_name(blk)),
          idom,
          pc,
          def_m,
          vt,
          nn0,
          l1
        );
      } else {
        return nn0;
      }
    }();
    const auto iv = xa_air_blk_insts(blk);
    if (!(al_truthy(xa_air_r3lp_insts_len_safe_p(iv, int64_t{0}, al_len(iv), lp_m, vt, nn1, l1, m8)))) {
      return nullptr;
    } else {
      return xa_air_r3lp_hdr_dfs(
        xa_air_r3lp_hdr_push(al_get(kids, b), b, blks, pc, def_m, vt, nn1, l1, al_tail(wl)),
        blks,
        nb,
        kids,
        idom,
        pc,
        def_m,
        lp_m,
        vt,
        l1,
        m8
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_hdr_push(auto ks, int64_t p, std::vector<AlVal> blks, auto pc, auto def_m, auto vt, auto nn_m, auto l1, auto wl) {
  if (al_is_null(ks)) {
    return wl;
  } else {
    const auto k = al_head(ks);
    const auto nn1 = xa_air_r3lp_nn_edge(p, k, blks, pc, def_m, vt, nn_m, l1);
    return xa_air_r3lp_hdr_push(
      al_tail(ks),
      p,
      blks,
      pc,
      def_m,
      vt,
      nn_m,
      l1,
      al_cons(al_cons(k, nn1), wl)
    );
  }
}

[[nodiscard]] AlVal xa_air_r3lp_fn_hdr_safe_p_ex(auto fn, std::vector<AlVal> blks, int64_t nb, auto lp_m, auto l1) {
  const auto bi = xa_air_fn_blkidx(fn);
  const auto vt = xa_air_fn_valtbl(fn);
  const auto pri = xa_air_opt_blks_pri(blks, bi);
  const auto rpo = al_nth(int64_t{1}, pri);
  const auto idom = al_nth(int64_t{2}, pri);
  if (!(xa_list_len(rpo) == nb)) {
    return nullptr;
  } else {
    const auto pc = xa_air_opt_l_dp_pred_counts(blks, int64_t{0}, nb, bi, AlMap{});
    const auto kids = xa_air_r3ic_build_kids(int64_t{1}, nb, idom, AlMap{});
    const auto def_m = al_nth(int64_t{0}, xa_air_r1_scan_blks(blks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
    const auto m8_m = xa_air_r6_r3lp_collect_m8(blks, nb, def_m, vt);
    return xa_air_r3lp_hdr_dfs(
      al_list(al_cons(int64_t{0}, AlMap{})),
      blks,
      nb,
      kids,
      idom,
      pc,
      def_m,
      lp_m,
      vt,
      l1,
      m8_m
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_fn_hdr_safe_p(auto fn, std::vector<AlVal> blks, int64_t nb, auto lp_m) {
  return xa_air_r3lp_fn_hdr_safe_p_ex(fn, blks, nb, lp_m, nullptr);
}

/// Seed `eqm` with `p0nm` + dsts of direct calls to `lp-m` functions whose arg 0 is in `eqm`, plus phis of `eqm`.
// local
[[nodiscard]] AlVal xa_air_r3lp_eq_calls(std::vector<AlVal> blks, int64_t b, int64_t nb, auto lp_m, auto eqm, auto chg) {
  if (b >= nb) {
    return al_cons(eqm, chg);
  } else {
    const auto r = xa_air_r3lp_eq_cis(
      xa_air_blk_insts(al_vec_ref(blks, b)),
      int64_t{0},
      al_len(xa_air_blk_insts(al_vec_ref(blks, b))),
      lp_m,
      eqm,
      chg
    );
    return xa_air_r3lp_eq_calls(blks, al_fx_add(b, int64_t{1}), nb, lp_m, al_head(r), al_tail(r));
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_eq_cis(std::vector<AlVal> iv, int64_t i, int64_t n, auto lp_m, auto eqm, auto chg) {
  if (i >= n) {
    return al_cons(eqm, chg);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dnm = [&]() -> AlVal {
      if ((al_equal(op, "call") || al_equal(op, "call.u")) &&
        al_is_pair(ds) &&
        al_is_null(al_tail(ds)) &&
        (xa_list_len(as) >= int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
        al_has(lp_m, al_str(xa_air_v_op_arg1(al_head(as)))) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
        al_has(eqm, xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) {
        return xa_air_v_param_name(al_head(ds));
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(dnm) || al_has(eqm, dnm)) {
      return xa_air_r3lp_eq_cis(iv, al_fx_add(i, int64_t{1}), n, lp_m, eqm, chg);
    } else {
      return xa_air_r3lp_eq_cis(iv, al_fx_add(i, int64_t{1}), n, lp_m, al_put(eqm, dnm, true), true);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_eq_fix(auto blks, int64_t nb, auto lp_m, auto ks, auto pm, auto eqm, int64_t rem) {
  if (rem <= int64_t{0}) {
    return eqm;
  } else {
    const auto r1 = xa_air_r3lp_eq_calls(
      al_narrow<std::vector<AlVal>>(blks),
      int64_t{0},
      nb,
      lp_m,
      eqm,
      nullptr
    );
    const auto r2 = xa_air_r3lp_eq_step(ks, pm, al_head(r1), al_tail(r1));
    if (al_truthy(al_tail(r2))) {
      return xa_air_r3lp_eq_fix(blks, nb, lp_m, ks, pm, al_head(r2), al_fx_sub(rem, int64_t{1}));
    } else {
      return al_head(r2);
    }
  }
}

/// True when every `ret` returns a value in `eqm` and every `tailcall` targets `self-nm` or a callee in `lp-m` with arg 0 in `eqm`.
// local
[[nodiscard]] AlVal xa_air_r3lp_blks_ret0_p(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto self_nm, auto lp_m, auto eqm) {
  if (b >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    if (al_equal(top, "ret")) {
      const auto as = xa_air_term_args(tm);
      if (al_is_pair(as) &&
        al_is_null(al_tail(as)) &&
        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
        al_has(eqm, xa_air_v_op_arg1(al_head(as)))) {
        return xa_air_r3lp_blks_ret0_p(blocks, al_fx_add(b, int64_t{1}), nb, self_nm, lp_m, eqm);
      } else {
        return nullptr;
      }
    } else if (al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) {
      const auto as = xa_air_term_args(tm);
      if ((xa_list_len(as) >= int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
        al_truthy([&]() -> AlVal {
          const auto cnm = al_str(xa_air_v_op_arg1(al_head(as)));
          return (al_equal(cnm, self_nm) || al_has(lp_m, cnm));
        }()) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
        al_has(eqm, xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) {
        return xa_air_r3lp_blks_ret0_p(blocks, al_fx_add(b, int64_t{1}), nb, self_nm, lp_m, eqm);
      } else {
        return nullptr;
      }
    } else if (al_equal(top, "tailcall.ind") || al_equal(top, "tailcall.rt")) {
      return nullptr;
    } else {
      return xa_air_r3lp_blks_ret0_p(blocks, al_fx_add(b, int64_t{1}), nb, self_nm, lp_m, eqm);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_collect_step(auto fns, auto ptw_m, auto bad_m, auto lp_m, auto chg) {
  if (al_is_null(fns)) {
    return al_cons(lp_m, chg);
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    const auto at = xa_air_fn_attrs(fn);
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    const auto ps0 = al_if((nb >= int64_t{1}), [&]() { return xa_air_blk_params(al_at_c<0>(blks)); }, [&]() { return nullptr; });
    const auto p0nm = al_if(al_is_pair(ps0), [&]() { return xa_air_v_param_name(al_head(ps0)); }, [&]() { return nullptr; });
    const auto vis_ok = al_and(
      (!(al_has(bad_m, nm))),
      [&]() -> AlVal {
        return al_and(
          (!(al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))),
          [&]() -> AlVal {
            return al_or(
              al_has(ptw_m, nm),
              [&]() -> AlVal {
                return al_or(
                  xa_air_v_has_attr_p(at, "mod-local"),
                  [&]() -> AlVal {
                    return xa_air_v_has_attr_p(at, "closed-world");
                  }
                );
              }
            );
          }
        );
      }
    );
    const auto ok0 = al_and(
      vis_ok,
      [&]() -> AlVal {
        return al_and(
          (!(al_has(lp_m, nm))),
          [&]() -> AlVal {
            return al_and(
              (xa_list_len(xa_air_fn_rets(fn)) == int64_t{1}),
              [&]() -> AlVal {
                return al_and(
                  (!al_is_null(p0nm)),
                  [&]() -> AlVal {
                    return xa_air_r3lp_fn_hdr_safe_p(fn, blks, nb, lp_m);
                  }
                );
              }
            );
          }
        );
      }
    );
    const auto pm = al_if(al_truthy(ok0), [&]() { return xa_air_r3lp_scan_blks(blks, int64_t{0}, nb, xa_air_fn_blkidx(fn), AlMap{}); }, [&]() { return nullptr; });
    const auto eqm = [&]() -> AlVal {
      if (al_truthy(ok0)) {
        return xa_air_r3lp_eq_fix(
          blks,
          nb,
          lp_m,
          al_map_keys(pm),
          pm,
          al_put(AlMap{}, p0nm, true),
          int64_t{8}
        );
      } else {
        return nullptr;
      }
    }();
    const auto p0_eds = [&]() -> AlVal {
      if (al_truthy(ok0)) {
        return xa_air_uiv_in_edges(
          blks,
          int64_t{0},
          nb,
          al_str(xa_air_blk_name(al_at_c<0>(blks))),
          int64_t{0},
          nullptr
        );
      } else {
        return nullptr;
      }
    }();
    const auto b0_ok = al_or(al_is_null(p0_eds), [&]() -> AlVal { return xa_air_r3lp_eds_in_eqm_p(p0_eds, eqm); });
    const auto ok = al_and(
      ok0,
      [&]() -> AlVal {
        return al_and(
          b0_ok,
          [&]() -> AlVal {
            return xa_air_r3lp_blks_ret0_p(blks, int64_t{0}, nb, nm, lp_m, eqm);
          }
        );
      }
    );
    return xa_air_r3lp_collect_step(
      al_tail(fns),
      ptw_m,
      bad_m,
      al_if(al_truthy(ok), [&]() { return al_put(lp_m, nm, true); }, [&]() { return lp_m; }),
      al_or(chg, [&]() -> AlVal { return ok; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_collect(auto fns, auto ptw_m, auto bad_m, auto lp_m, int64_t rem) {
  if (rem <= int64_t{0}) {
    return lp_m;
  } else {
    const auto r = xa_air_r3lp_collect_step(fns, ptw_m, bad_m, lp_m, nullptr);
    if (al_truthy(al_tail(r))) {
      return xa_air_r3lp_collect(fns, ptw_m, bad_m, al_head(r), al_fx_sub(rem, int64_t{1}));
    } else {
      return al_head(r);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_len_fact(auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_is_pair(al_head(fs)) && al_equal(al_str(al_head(al_head(fs))), "len-is")) {
    return al_head(fs);
  } else {
    return xa_air_r3lp_len_fact(al_tail(fs));
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_add_facts(auto vs, auto fs) {
  if (al_is_null(vs)) {
    return fs;
  } else {
    const auto v = al_head(vs);
    const auto vfs = xa_air_v_param_facts(v);
    const auto lf = al_if(al_truthy(xa_air_dp_vec_kind_p(vfs)), [&]() { return xa_air_r3lp_len_fact(vfs); }, [&]() { return nullptr; });
    return xa_air_r3lp_add_facts(
      al_tail(vs),
      al_if(al_is_null(lf), [&]() { return fs; }, [&]() { return al_put(fs, xa_air_v_param_name(v), lf); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_init_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto a1 = xa_air_r3lp_add_facts(xa_air_blk_params(blk), acc);
    return xa_air_r3lp_init_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_r3lp_init_is(
        xa_air_blk_insts(blk),
        int64_t{0},
        al_len(xa_air_blk_insts(blk)),
        a1
      )
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_init_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto ifs = xa_air_inst_facts(ins);
    const auto lf = al_if(al_truthy(xa_air_dp_vec_kind_p(ifs)), [&]() { return xa_air_r3lp_len_fact(ifs); }, [&]() { return nullptr; });
    return xa_air_r3lp_init_is(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      al_if((al_is_pair(ds) && al_is_null(al_tail(ds)) && (!al_is_null(lf))), [&]() { return al_put(acc, xa_air_v_param_name(al_head(ds)), lf); }, [&]() { return acc; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_edge_len(auto vs, auto lmap, auto pn, auto cur) {
  if (al_is_null(vs)) {
    return cur;
  } else if (al_equal(al_head(vs), pn)) {
    return xa_air_r3lp_edge_len(al_tail(vs), lmap, pn, cur);
  } else {
    const auto lf = al_get(lmap, al_head(vs));
    if (al_is_null(lf)) {
      return nullptr;
    } else if (al_is_null(cur)) {
      return xa_air_r3lp_edge_len(al_tail(vs), lmap, pn, lf);
    } else if (al_equal(cur, lf)) {
      return xa_air_r3lp_edge_len(al_tail(vs), lmap, pn, cur);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_prop_calls(std::vector<AlVal> blks, int64_t b, int64_t nb, auto lp_m, auto lmap, auto chg) {
  if (b >= nb) {
    return al_cons(lmap, chg);
  } else {
    const auto r = xa_air_r3lp_prop_cis(
      xa_air_blk_insts(al_vec_ref(blks, b)),
      int64_t{0},
      al_len(xa_air_blk_insts(al_vec_ref(blks, b))),
      lp_m,
      lmap,
      chg
    );
    return xa_air_r3lp_prop_calls(blks, al_fx_add(b, int64_t{1}), nb, lp_m, al_head(r), al_tail(r));
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_prop_cis(std::vector<AlVal> iv, int64_t i, int64_t n, auto lp_m, auto lmap, auto chg) {
  if (i >= n) {
    return al_cons(lmap, chg);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dnm = [&]() -> AlVal {
      if ((al_equal(op, "call") || al_equal(op, "call.u")) &&
        al_is_pair(ds) &&
        al_is_null(al_tail(ds)) &&
        (xa_list_len(as) >= int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
        al_has(lp_m, al_str(xa_air_v_op_arg1(al_head(as)))) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
        return xa_air_v_param_name(al_head(ds));
      } else {
        return nullptr;
      }
    }();
    const auto lf = al_if(((!al_is_null(dnm)) && (!(al_has(lmap, dnm)))), [&]() { return al_get(lmap, xa_air_v_op_arg1(al_nth(int64_t{1}, as))); }, [&]() { return nullptr; });
    if (al_is_null(lf)) {
      return xa_air_r3lp_prop_cis(iv, al_fx_add(i, int64_t{1}), n, lp_m, lmap, chg);
    } else {
      return xa_air_r3lp_prop_cis(iv, al_fx_add(i, int64_t{1}), n, lp_m, al_put(lmap, dnm, lf), true);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_prop_ps(auto ks, auto pm, auto lmap, auto chg) {
  if (al_is_null(ks)) {
    return al_cons(lmap, chg);
  } else {
    const auto k = al_head(ks);
    const auto vs = al_get(pm, k);
    if (al_has(lmap, k) || al_eq(vs, al_sym("bad")) || al_is_null(vs)) {
      return xa_air_r3lp_prop_ps(al_tail(ks), pm, lmap, chg);
    } else {
      const auto lf = xa_air_r3lp_edge_len(vs, lmap, k, nullptr);
      if (al_is_null(lf)) {
        return xa_air_r3lp_prop_ps(al_tail(ks), pm, lmap, chg);
      } else {
        return xa_air_r3lp_prop_ps(al_tail(ks), pm, al_put(lmap, k, lf), true);
      }
    }
  }
}

/// Mark every parameter in `ps` as `'bad` in `pm` so intraprocedural CFG-edge propagation never stamps them.
// local
[[nodiscard]] AlVal xa_air_r3lp_mark_ps_bad(auto ps, auto pm) {
  if (al_is_null(ps)) {
    return pm;
  } else {
    return xa_air_r3lp_mark_ps_bad(
      al_tail(ps),
      al_put(pm, xa_air_v_param_name(al_head(ps)), al_sym("bad"))
    );
  }
}

/// Exclude block-0 entry parameters (which receive caller arguments) and `handler` parameters from phi fact inference.
// local
[[nodiscard]] AlVal xa_air_r3lp_mask_unsafe_pm(std::vector<AlVal> blks, int64_t b, int64_t nb, auto pm) {
  if (b >= nb) {
    return pm;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto pm1 = al_if(((b == int64_t{0}) || al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))), [&]() { return xa_air_r3lp_mark_ps_bad(xa_air_blk_params(blk), pm); }, [&]() { return pm; });
    return xa_air_r3lp_mask_unsafe_pm(blks, al_fx_add(b, int64_t{1}), nb, pm1);
  }
}

/// Bounded fixpoint loop propagating `(len-is K)` / `(kind K)` across `lp-m` call sites and non-entry CFG phis.
// local
[[nodiscard]] AlVal xa_air_r3lp_fix_loop(auto blks, int64_t nb, auto lp_m, auto pm, auto ks, auto lmap, int64_t rem) {
  if (rem <= int64_t{0}) {
    return lmap;
  } else {
    const auto r1 = xa_air_r3lp_prop_calls(
      al_narrow<std::vector<AlVal>>(blks),
      int64_t{0},
      nb,
      lp_m,
      lmap,
      nullptr
    );
    const auto r2 = xa_air_r3lp_prop_ps(ks, pm, al_head(r1), al_tail(r1));
    if (al_truthy(al_tail(r2))) {
      return xa_air_r3lp_fix_loop(blks, nb, lp_m, pm, ks, al_head(r2), al_fx_sub(rem, int64_t{1}));
    } else {
      return al_head(r2);
    }
  }
}

/// Run bounded intraprocedural fact fixpoint after masking entry and handler parameters in `pm`.
// local
[[nodiscard]] AlVal xa_air_r3lp_fix(auto blks, int64_t nb, auto lp_m, auto pm, auto ks, auto lmap, int64_t rem) {
  return xa_air_r3lp_fix_loop(
    blks,
    nb,
    lp_m,
    xa_air_r3lp_mask_unsafe_pm(al_narrow<std::vector<AlVal>>(blks), int64_t{0}, nb, pm),
    ks,
    lmap,
    rem
  );
}

// local
[[nodiscard]] AlVal xa_air_r3lp_rw_ps(auto ps, auto lmap, auto acc, auto chg) {
  if (al_is_null(ps)) {
    return al_cons(al_reverse(acc), chg);
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto lf = al_get(lmap, pn);
    if (al_is_null(lf) || (!al_is_null(xa_air_r3lp_len_fact(xa_air_v_param_facts(p))))) {
      return xa_air_r3lp_rw_ps(al_tail(ps), lmap, al_cons(p, acc), chg);
    } else {
      return xa_air_r3lp_rw_ps(
        al_tail(ps),
        lmap,
        al_cons(al_list(pn, xa_air_v_param_type(p), al_cons(lf, xa_air_v_param_facts(p))), acc),
        true
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_rw_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto lmap, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }), chg);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto is_ll = (al_equal(op, "l.load") &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      (xa_list_len(as) == int64_t{3}) &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), int64_t{3}));
    const auto llf = al_if(al_truthy(is_ll), [&]() { return al_get(lmap, xa_air_v_op_arg1(al_nth(int64_t{1}, as))); }, [&]() { return nullptr; });
    const auto llk = [&]() -> AlVal {
      if (al_is_pair(llf) &&
        al_is_pair(al_tail(llf)) &&
        al_truthy(xa_air_s3_fixnum_p(al_head(al_tail(llf))))) {
        return al_head(al_tail(llf));
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(llk)) {
      return xa_air_r3lp_rw_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        lmap,
        al_cons(xa_air_mk_inst(
          ds,
          "l.add",
          al_list(al_list(al_sym("imm-i"), llk), al_list(al_sym("imm-i"), int64_t{0})),
          nullptr,
          xa_air_inst_src(ins),
          nullptr
        ), acc),
        true
      );
    } else {
      const auto dnm = [&]() -> AlVal {
        if (al_is_pair(ds) &&
          al_is_null(al_tail(ds)) &&
          al_is_null(xa_air_r3lp_len_fact(xa_air_inst_facts(ins)))) {
          return xa_air_v_param_name(al_head(ds));
        } else {
          return nullptr;
        }
      }();
      const auto lf = al_if(al_is_null(dnm), [&]() { return nullptr; }, [&]() { return al_get(lmap, dnm); });
      if (al_is_null(lf)) {
        return xa_air_r3lp_rw_is(iv, al_fx_add(i, int64_t{1}), n, lmap, al_cons(ins, acc), chg);
      } else {
        return xa_air_r3lp_rw_is(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          lmap,
          al_cons(xa_air_mk_inst(
            ds,
            xa_air_inst_op(ins),
            as,
            al_cons(lf, xa_air_inst_facts(ins)),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
          ), acc),
          true
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_rw_fn(auto fn, auto lp_m) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    const auto l0 = xa_air_r3lp_init_blks(blks, int64_t{0}, nb, AlMap{});
    if ((al_len(l0) == int64_t{0}) ||
      (!(al_truthy(xa_air_r3lp_fn_hdr_safe_p(fn, blks, nb, lp_m))))) {
      return fn;
    } else {
      const auto pm = xa_air_r3lp_scan_blks(blks, int64_t{0}, nb, xa_air_fn_blkidx(fn), AlMap{});
      const auto l1 = xa_air_r3lp_fix(blks, nb, lp_m, pm, al_map_keys(pm), l0, int64_t{8});
      const auto r = xa_air_r3lp_rw_blks(blks, int64_t{0}, nb, l1, nullptr, nullptr);
      if (al_truthy(al_tail(r))) {
        return xa_air_opt_l_fn_post_ro(
          xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, al_head(r))),
          nullptr
        );
      } else {
        return fn;
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_rw_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto lmap, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(xa_air_list_to_vec(al_reverse(acc)), chg);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto rp = al_if((b == int64_t{0}), [&]() { return al_cons(xa_air_blk_params(blk), nullptr); }, [&]() { return xa_air_r3lp_rw_ps(xa_air_blk_params(blk), lmap, nullptr, nullptr); });
    const auto ri = xa_air_r3lp_rw_is(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      lmap,
      nullptr,
      nullptr
    );
    const auto c1 = al_or(al_tail(rp), [&]() -> AlVal { return al_tail(ri); });
    const auto nbk = [&]() -> AlVal {
      if (al_truthy(c1)) {
        return xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          al_if(al_truthy(al_tail(rp)), [&]() { return al_head(rp); }, [&]() { return xa_air_blk_params(blk); }),
          al_head(ri),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        );
      } else {
        return blk;
      }
    }();
    return xa_air_r3lp_rw_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      lmap,
      al_cons(nbk, acc),
      al_or(chg, [&]() -> AlVal { return c1; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_mark_syms(auto ops, auto bad_m) {
  if (al_is_null(ops)) {
    return bad_m;
  } else {
    const auto o = al_head(ops);
    const auto tg = xa_air_v_op_tag(o);
    if (al_eq(tg, al_sym("imm-sym"))) {
      return xa_air_r3lp_mark_syms(al_tail(ops), al_put(bad_m, al_str(xa_air_v_op_arg1(o)), true));
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_r3lp_mark_syms(xa_append_fast(al_nth(int64_t{2}, o), al_tail(ops)), bad_m);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r3lp_mark_syms(al_cons(al_nth(int64_t{2}, o), al_tail(ops)), bad_m);
    } else {
      return xa_air_r3lp_mark_syms(al_tail(ops), bad_m);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_call_len_add(auto cnm, auto as, auto self_nm, auto p0nm, auto vt, auto cs_m) {
  if (al_is_null(as) || (!(al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var"))))) {
    return al_put(cs_m, cnm, al_sym("bad"));
  } else {
    const auto anm = xa_air_v_op_arg1(al_head(as));
    if (al_equal(cnm, self_nm) && al_equal(anm, p0nm)) {
      return cs_m;
    } else {
      const auto lf = xa_air_r3lp_len_fact(xa_air_v_val_facts(anm, vt));
      const auto cur = al_get(cs_m, cnm);
      if (al_is_null(lf)) {
        return al_put(cs_m, cnm, al_sym("bad"));
      } else if (al_eq(cur, al_sym("bad"))) {
        return cs_m;
      } else if (al_is_null(cur)) {
        return al_put(cs_m, cnm, lf);
      } else if (al_equal(cur, lf)) {
        return cs_m;
      } else {
        return al_put(cs_m, cnm, al_sym("bad"));
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_scan_c_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto self_nm, auto p0nm, auto vt, auto cs_m, auto bad_m) {
  if (i >= n) {
    return al_cons(cs_m, bad_m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto is_c = ((al_equal(op, "call") || al_equal(op, "call.u")) &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")));
    const auto cs1 = [&]() -> AlVal {
      if (al_truthy(is_c)) {
        return xa_air_r3lp_call_len_add(
          al_str(xa_air_v_op_arg1(al_head(as))),
          al_tail(as),
          self_nm,
          p0nm,
          vt,
          cs_m
        );
      } else {
        return cs_m;
      }
    }();
    const auto bm1 = xa_air_r3lp_mark_syms(
      al_if(al_truthy(is_c), [&]() { return al_tail(as); }, [&]() { return as; }),
      bad_m
    );
    return xa_air_r3lp_scan_c_is(iv, al_fx_add(i, int64_t{1}), n, self_nm, p0nm, vt, cs1, bm1);
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_scan_c_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto self_nm, auto p0nm, auto vt, auto cs_m, auto bad_m) {
  if (b >= nb) {
    return al_cons(cs_m, bad_m);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto r = xa_air_r3lp_scan_c_is(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      self_nm,
      p0nm,
      vt,
      cs_m,
      bad_m
    );
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto is_tc = ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
      al_is_pair(tas) &&
      al_eq(xa_air_v_op_tag(al_head(tas)), al_sym("imm-sym")));
    const auto cs1 = [&]() -> AlVal {
      if (al_truthy(is_tc)) {
        return xa_air_r3lp_call_len_add(
          al_str(xa_air_v_op_arg1(al_head(tas))),
          al_tail(tas),
          self_nm,
          p0nm,
          vt,
          al_head(r)
        );
      } else {
        return al_head(r);
      }
    }();
    const auto bm1 = xa_air_r3lp_mark_syms(
      al_if(al_truthy(is_tc), [&]() { return al_tail(tas); }, [&]() { return tas; }),
      al_tail(r)
    );
    return xa_air_r3lp_scan_c_blks(blks, al_fx_add(b, int64_t{1}), nb, self_nm, p0nm, vt, cs1, bm1);
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_scan_c_fns(auto fns, auto cs_m, auto bad_m) {
  if (al_is_null(fns)) {
    return al_cons(cs_m, bad_m);
  } else {
    const auto fn = al_head(fns);
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    const auto ps0 = al_if((nb >= int64_t{1}), [&]() { return xa_air_blk_params(al_at_c<0>(blks)); }, [&]() { return nullptr; });
    const auto p0nm = al_if(al_is_pair(ps0), [&]() { return xa_air_v_param_name(al_head(ps0)); }, [&]() { return ""; });
    const auto r = xa_air_r3lp_scan_c_blks(
      blks,
      int64_t{0},
      nb,
      xa_air_fn_name(fn),
      p0nm,
      xa_air_fn_valtbl(fn),
      cs_m,
      bad_m
    );
    return xa_air_r3lp_scan_c_fns(al_tail(fns), al_head(r), al_tail(r));
  }
}

/// Verify every internal back-edge targeting `b0` passes a value proven equivalent in length to `p0nm` (in `eqm`).
// local
[[nodiscard]] AlVal xa_air_r3lp_b0_in_ok_p(auto fn, std::vector<AlVal> blks, int64_t nb, auto bi, auto b0nm, auto p0nm, auto lp_m) {
  const auto eds = xa_air_uiv_in_edges(blks, int64_t{0}, nb, b0nm, int64_t{0}, nullptr);
  if (al_is_null(eds)) {
    return true;
  } else if (!(al_truthy(xa_air_r3lp_fn_hdr_safe_p(fn, blks, nb, lp_m)))) {
    return nullptr;
  } else {
    const auto pm = xa_air_r3lp_scan_blks(blks, int64_t{0}, nb, bi, AlMap{});
    const auto eqm = xa_air_r3lp_eq_fix(
      blks,
      nb,
      lp_m,
      al_map_keys(pm),
      pm,
      al_put(AlMap{}, p0nm, true),
      int64_t{8}
    );
    return xa_air_r3lp_eds_in_eqm_p(eds, eqm);
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_eds_in_eqm_p(auto eds, auto eqm) {
  if (al_is_null(eds)) {
    return true;
  } else {
    const auto o = al_tail(al_head(eds));
    if (al_eq(xa_air_v_op_tag(o), al_sym("var")) && al_has(eqm, xa_air_v_op_arg1(o))) {
      return xa_air_r3lp_eds_in_eqm_p(al_tail(eds), eqm);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_add_p0_fns(auto fns, auto ptw_m, auto cs_m, auto bad_m, auto lp_m, auto acc, auto chg) {
  if (al_is_null(fns)) {
    return al_cons(al_if(al_truthy(chg), [&]() { return al_reverse(acc); }, [&]() { return nullptr; }), chg);
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    const auto at = xa_air_fn_attrs(fn);
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blks);
    const auto lf = al_get(cs_m, nm);
    const auto ps0 = al_if((nb >= int64_t{1}), [&]() { return xa_air_blk_params(al_at_c<0>(blks)); }, [&]() { return nullptr; });
    const auto ok = al_and(
      (!al_is_null(lf)),
      [&]() -> AlVal {
        return al_and(
          (!(al_eq(lf, al_sym("bad")))),
          [&]() -> AlVal {
            return al_and(
              (!(al_has(bad_m, nm))),
              [&]() -> AlVal {
                return al_and(
                  al_or(
                    al_has(ptw_m, nm),
                    [&]() -> AlVal {
                      return al_or(
                        xa_air_v_has_attr_p(at, "mod-local"),
                        [&]() -> AlVal {
                          return xa_air_v_has_attr_p(at, "closed-world");
                        }
                      );
                    }
                  ),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_opt_loop_enabled_p(fn),
                      [&]() -> AlVal {
                        return al_and(
                          al_is_pair(ps0),
                          [&]() -> AlVal {
                            return al_and(
                              (!(al_truthy(xa_air_v_has_attr_p(at, "entry")))),
                              [&]() -> AlVal {
                                return al_and(
                                  (!(al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))),
                                  [&]() -> AlVal {
                                    return al_and(
                                      (!(al_truthy(xa_air_v_has_attr_p(at, "wproof-body")))),
                                      [&]() -> AlVal {
                                        return al_and(
                                          xa_air_dp_vec_kind_p(xa_air_v_param_facts(al_head(ps0))),
                                          [&]() -> AlVal {
                                            return al_and(
                                              al_is_null(xa_air_r3lp_len_fact(xa_air_v_param_facts(al_head(ps0)))),
                                              [&]() -> AlVal {
                                                return xa_air_r3lp_b0_in_ok_p(
                                                  fn,
                                                  blks,
                                                  nb,
                                                  xa_air_fn_blkidx(fn),
                                                  al_str(xa_air_blk_name(al_at_c<0>(blks))),
                                                  xa_air_v_param_name(al_head(ps0)),
                                                  lp_m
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
    if (!al_truthy(ok)) {
      return xa_air_r3lp_add_p0_fns(al_tail(fns), ptw_m, cs_m, bad_m, lp_m, al_cons(fn, acc), chg);
    } else {
      const auto b0 = al_at_c<0>(blks);
      const auto p0 = al_head(ps0);
      const auto np0 = al_list(
        xa_air_v_param_name(p0),
        xa_air_v_param_type(p0),
        al_cons(lf, xa_air_v_param_facts(p0))
      );
      const auto nps0 = al_cons(np0, al_tail(ps0));
      const auto nb0 = xa_air_mk_blk(
        int64_t{0},
        xa_air_blk_name(b0),
        nps0,
        xa_air_blk_insts(b0),
        xa_air_blk_term(b0),
        xa_air_blk_attrs(b0)
      );
      const auto nblks = xa_air_r2_apply_edits(blks, int64_t{0}, nb, al_put(AlMap{}, int64_t{0}, nb0), nullptr);
      const auto fn1 = xa_air_mk_fn(
        nm,
        nps0,
        xa_air_fn_rets(fn),
        xa_air_fn_effects(fn),
        xa_air_fn_caps(fn),
        nblks,
        xa_air_fn_valtbl(fn),
        xa_air_fn_valord(fn),
        xa_air_fn_blkidx(fn),
        at
      );
      const auto nfn = xa_air_opt_l_fn_post_ro(xa_air_opt_rebuild_fn(fn1, nblks), nullptr);
      return xa_air_r3lp_add_p0_fns(al_tail(fns), ptw_m, cs_m, bad_m, lp_m, al_cons(nfn, acc), true);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3lp_rounds(auto fns, auto ptw_m, auto lp_m, auto dref, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fns;
  } else {
    const auto sc = xa_air_r3lp_scan_c_fns(fns, AlMap{}, dref);
    const auto r1 = xa_air_r3lp_add_p0_fns(fns, ptw_m, al_head(sc), al_tail(sc), lp_m, nullptr, nullptr);
    const auto f1 = al_if(al_truthy(al_tail(r1)), [&]() { return al_head(r1); }, [&]() { return fns; });
    const auto r2 = al_if((al_len(lp_m) == int64_t{0}), [&]() { return al_cons(f1, nullptr); }, [&]() { return xa_air_r3lp_map_fns(f1, lp_m, nullptr, nullptr); });
    if ((!al_truthy(al_tail(r1))) && (!al_truthy(al_tail(r2)))) {
      return f1;
    } else {
      return xa_air_r3lp_rounds(
        al_if(al_truthy(al_tail(r2)), [&]() { return al_head(r2); }, [&]() { return f1; }),
        ptw_m,
        lp_m,
        dref,
        al_fx_sub(rem, int64_t{1})
      );
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r3_prop_len_ret_fns_data(auto fns, auto mod_data) {
  const auto dref = al_if(al_is_null(mod_data), [&]() { return AlMap{}; }, [&]() { return xa_air_ipa2_scan_data(mod_data, AlMap{}); });
  const auto ptw_m = xa_air_r3_ptw_twins_map(fns);
  const auto bad0 = al_tail(xa_air_r3lp_scan_c_fns(fns, AlMap{}, dref));
  return xa_air_r3lp_rounds(
    fns,
    ptw_m,
    xa_air_r3lp_collect(fns, ptw_m, bad0, AlMap{}, int64_t{6}),
    dref,
    int64_t{6}
  );
}

[[nodiscard]] AlVal xa_air_opt_r3_prop_len_ret_fns(auto fns) {
  return xa_air_opt_r3_prop_len_ret_fns_data(fns, nullptr);
}

// local
[[nodiscard]] AlVal xa_air_r3lp_map_fns(auto fns, auto lp_m, auto acc, auto chg) {
  if (al_is_null(fns)) {
    return al_cons(al_if(al_truthy(chg), [&]() { return al_reverse(acc); }, [&]() { return nullptr; }), chg);
  } else {
    const auto f0 = al_head(fns);
    const auto f1 = xa_air_r3lp_rw_fn(f0, lp_m);
    return xa_air_r3lp_map_fns(
      al_tail(fns),
      lp_m,
      al_cons(f1, acc),
      al_or(chg, [&]() -> AlVal { return (!(al_eq(f1, f0))); })
    );
  }
}

/// R3-W5C: Intra-block & dominating redundant `l.storex` elimination: when `(l.storex (type i32) base idx 4 off v)`
/// stores back the exact `i32` value already loaded from `(base, idx, 4, off)` with zero intervening aliasing writes,
/// drop the no-op store (e.g. `Bounce` `x`-only bounce storing unchanged `yv` back to `b[idx+3]`).
/// Uses injective length-prefixed keys `(len(base):base:len(idx):idx:off)` and stores `(list base idx off dnm)`.
// local
[[nodiscard]] AlVal xa_air_r3ds_key(auto base, auto idx, int64_t off) {
  return al_cat(al_str(al_len(base)), ":", base, ":", al_str(al_len(idx)), ":", idx, ":", al_str(off));
}

/// Retain ONLY entries with the EXACT same SSA `base` AND EXACT same SSA `idx` AND disjoint offset (`|e.off - off| >= 4`);
/// ALL entries with any different SSA base, any different SSA index, or overlapping offset are conservatively dropped!
// local
[[nodiscard]] AlVal xa_air_r3ds_kill_base(auto lm, auto base, auto idx, int64_t off, auto same_idx_p) {
  if (!al_truthy(same_idx_p)) {
    return AlMap{};
  } else {
    return xa_air_r3ds_kill_k(al_map_keys(lm), lm, base, idx, off, AlMap{});
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ds_kill_k(auto ks, auto lm, auto base, auto idx, int64_t off, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto e = al_get(lm, k);
    const auto keep = (al_equal(al_nth(int64_t{0}, e), base) &&
      al_equal(al_nth(int64_t{1}, e), idx) &&
      ((al_fx_sub(al_nth(int64_t{2}, e), off) >= int64_t{4}) ||
        (al_fx_sub(off, al_nth(int64_t{2}, e)) >= int64_t{4})));
    return xa_air_r3ds_kill_k(
      al_tail(ks),
      lm,
      base,
      idx,
      off,
      al_if(al_truthy(keep), [&]() { return al_put(acc, k, e); }, [&]() { return acc; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ds_pure_op_p(auto op) {
  return (al_equal(op, "l.load") ||
    al_equal(op, "l.loadx") ||
    al_equal(op, "l.val.bits") ||
    al_equal(op, "l.fix.word") ||
    al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.mul") ||
    al_equal(op, "l.sar") ||
    al_equal(op, "l.shl") ||
    al_equal(op, "l.sext") ||
    al_equal(op, "l.zext") ||
    al_equal(op, "l.trunc") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.eq") ||
    al_equal(op, "l.ne") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge") ||
    al_equal(op, "l.ult") ||
    al_equal(op, "l.ule") ||
    al_equal(op, "l.ugt") ||
    al_equal(op, "l.uge") ||
    al_equal(op, "l.select") ||
    al_equal(op, "h.const"));
}

// local
[[nodiscard]] AlVal xa_air_r3ds_scan_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto lm, auto sx_m, auto tr_m, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }), chg);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dnm = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_param_name(al_head(ds)); }, [&]() { return nullptr; });
    if (al_equal(op, "l.loadx") &&
      (!al_is_null(dnm)) &&
      (xa_list_len(as) == int64_t{5}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i32") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{3}, as)), int64_t{4}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{4}, as))))) {
      const auto b = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto idx = xa_air_v_op_arg1(al_nth(int64_t{2}, as));
      const auto off = xa_air_v_op_arg1(al_nth(int64_t{4}, as));
      const auto k = xa_air_r3ds_key(b, idx, off);
      return xa_air_r3ds_scan_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(lm, k, al_list(b, idx, off, dnm)),
        sx_m,
        tr_m,
        al_cons(ins, acc),
        chg
      );
    } else if (al_equal(op, "l.sext") &&
      (!al_is_null(dnm)) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
      return xa_air_r3ds_scan_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        lm,
        al_put(sx_m, dnm, xa_air_v_op_arg1(al_nth(int64_t{1}, as))),
        tr_m,
        al_cons(ins, acc),
        chg
      );
    } else if (al_equal(op, "l.trunc") &&
      (!al_is_null(dnm)) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i32") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
      const auto src = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto orig = al_get(sx_m, src);
      return xa_air_r3ds_scan_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        lm,
        sx_m,
        al_if(al_is_null(orig), [&]() { return tr_m; }, [&]() { return al_put(tr_m, dnm, orig); }),
        al_cons(ins, acc),
        chg
      );
    } else if (al_equal(op, "l.storex") &&
      (xa_list_len(as) == int64_t{6}) &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i32") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{3}, as)), int64_t{4}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{4}, as)))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{5}, as)), al_sym("var"))) {
      const auto b = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto idx = xa_air_v_op_arg1(al_nth(int64_t{2}, as));
      const auto off = xa_air_v_op_arg1(al_nth(int64_t{4}, as));
      const auto v = xa_air_v_op_arg1(al_nth(int64_t{5}, as));
      const auto orig = [&]() -> AlVal {
        const auto t0 = al_get(tr_m, v);
        if (al_is_null(t0)) {
          return v;
        } else {
          return t0;
        }
      }();
      const auto e = al_get(lm, xa_air_r3ds_key(b, idx, off));
      if ((!al_is_null(e)) && al_equal(al_nth(int64_t{3}, e), orig)) {
        return xa_air_r3ds_scan_is(iv, al_fx_add(i, int64_t{1}), n, lm, sx_m, tr_m, acc, true);
      } else {
        return xa_air_r3ds_scan_is(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          xa_air_r3ds_kill_base(lm, b, idx, off, true),
          sx_m,
          tr_m,
          al_cons(ins, acc),
          chg
        );
      }
    } else if (al_truthy(xa_air_r3ds_pure_op_p(op))) {
      return xa_air_r3ds_scan_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        lm,
        sx_m,
        tr_m,
        al_cons(ins, acc),
        chg
      );
    } else {
      return xa_air_r3ds_scan_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        AlMap{},
        sx_m,
        tr_m,
        al_cons(ins, acc),
        chg
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ds_dom_chain(int64_t b, auto idom, auto pred_cnt, int64_t rem, auto acc) {
  const auto p = al_get(idom, b);
  if ((rem <= int64_t{0}) || al_is_null(p) || (p < int64_t{0}) || (p == b)) {
    return acc;
  } else {
    const auto a1 = al_cons(p, acc);
    if (al_equal(al_get(pred_cnt, p), int64_t{1})) {
      return xa_air_r3ds_dom_chain(p, idom, pred_cnt, al_fx_sub(rem, int64_t{1}), a1);
    } else {
      return a1;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ds_dom_fold(auto ps, std::vector<AlVal> blks, auto lm, auto sx_m, auto tr_m) {
  if (al_is_null(ps)) {
    return al_list(lm, sx_m, tr_m);
  } else {
    const auto piv = xa_air_blk_insts(al_vec_ref(blks, al_head(ps)));
    const auto st = xa_air_r3ds_collect_blk(piv, int64_t{0}, al_len(piv), lm, sx_m, tr_m);
    return xa_air_r3ds_dom_fold(
      al_tail(ps),
      blks,
      al_nth(int64_t{0}, st),
      al_nth(int64_t{1}, st),
      al_nth(int64_t{2}, st)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ds_dom_in(std::vector<AlVal> blks, int64_t b, auto idom, auto pred_cnt) {
  return xa_air_r3ds_dom_fold(
    xa_air_r3ds_dom_chain(b, idom, pred_cnt, int64_t{4}, nullptr),
    blks,
    AlMap{},
    AlMap{},
    AlMap{}
  );
}

// local
[[nodiscard]] AlVal xa_air_r3ds_collect_blk(std::vector<AlVal> iv, int64_t i, int64_t n, auto lm, auto sx_m, auto tr_m) {
  if (i >= n) {
    return al_list(lm, sx_m, tr_m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dnm = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_param_name(al_head(ds)); }, [&]() { return nullptr; });
    if (al_equal(op, "l.loadx") &&
      (!al_is_null(dnm)) &&
      (xa_list_len(as) == int64_t{5}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i32") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{3}, as)), int64_t{4}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{4}, as))))) {
      const auto b = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto idx = xa_air_v_op_arg1(al_nth(int64_t{2}, as));
      const auto off = xa_air_v_op_arg1(al_nth(int64_t{4}, as));
      const auto k = xa_air_r3ds_key(b, idx, off);
      return xa_air_r3ds_collect_blk(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(lm, k, al_list(b, idx, off, dnm)),
        sx_m,
        tr_m
      );
    } else if (al_equal(op, "l.sext") &&
      (!al_is_null(dnm)) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
      return xa_air_r3ds_collect_blk(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        lm,
        al_put(sx_m, dnm, xa_air_v_op_arg1(al_nth(int64_t{1}, as))),
        tr_m
      );
    } else if (al_truthy(xa_air_r3ds_pure_op_p(op))) {
      return xa_air_r3ds_collect_blk(iv, al_fx_add(i, int64_t{1}), n, lm, sx_m, tr_m);
    } else {
      return xa_air_r3ds_collect_blk(iv, al_fx_add(i, int64_t{1}), n, AlMap{}, sx_m, tr_m);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ds_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, auto idom, auto pred_cnt, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blks; }), chg);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto st = al_if(((b > int64_t{0}) && al_equal(al_get(pred_cnt, b), int64_t{1})), [&]() { return xa_air_r3ds_dom_in(blks, b, idom, pred_cnt); }, [&]() { return al_list(AlMap{}, AlMap{}, AlMap{}); });
    const auto r = xa_air_r3ds_scan_is(
      iv,
      int64_t{0},
      al_len(iv),
      al_nth(int64_t{0}, st),
      al_nth(int64_t{1}, st),
      al_nth(int64_t{2}, st),
      nullptr,
      nullptr
    );
    const auto nbk = [&]() -> AlVal {
      if (al_truthy(al_tail(r))) {
        return xa_air_mk_blk(
          b,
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
    return xa_air_r3ds_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      idom,
      pred_cnt,
      al_cons(nbk, acc),
      al_or(chg, [&]() -> AlVal { return al_tail(r); })
    );
  }
}

[[nodiscard]] AlVal xa_air_opt_r3_dead_storex_fn(auto fn) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    (nb < int64_t{2}) ||
    (nb > int64_t{128}) ||
    al_truthy(xa_air_opt_has_handler_p(blks, int64_t{0}, nb))) {
    return fn;
  } else {
    const auto bi = xa_air_fn_blkidx(fn);
    const auto pc = xa_air_opt_l_dp_pred_counts(blks, int64_t{0}, nb, bi, AlMap{});
    const auto idom = al_nth(int64_t{2}, xa_air_opt_blks_pri(blks, bi));
    const auto r = xa_air_r3ds_blks(blks, int64_t{0}, nb, idom, pc, nullptr, nullptr);
    if (al_truthy(al_tail(r))) {
      return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, al_head(r)));
    } else {
      return fn;
    }
  }
}

/// R3-W5D: Dominator-tree exact `i32`-range closure (`[-2^31, 2^31-1]`): folds `l.ge x -2^31`, `l.le x 2^31-1`,
/// `l.lt x -2^31`, `l.gt x 2^31-1` for sign-extended `i32`/`i16`/`i8`, zero-extended `i16`/`i8`/`b1`, `l.sar`,
/// bitwise `l.and`/`l.or`/`l.xor` of `i32` operands, and `l.select` of `i32` operands (eliminates ~180 overflow checks in Richards!).
// local
[[nodiscard]] AlVal xa_air_r3ic_op_ok_p(auto op, auto i32m) {
  const auto t0 = xa_air_v_op_tag(op);
  if (al_eq(t0, al_sym("var"))) {
    return al_has(i32m, xa_air_v_op_arg1(op));
  } else if (al_eq(t0, al_sym("imm-i"))) {
    const auto k = xa_air_v_op_arg1(op);
    return al_and(
      xa_air_s3_fixnum_p(k),
      [&]() -> AlVal {
        return ((k >= int64_t{-2147483648}) && (k <= int64_t{2147483647}));
      }
    );
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ic_dst_ok_p(auto op, auto as, auto vt, auto i32m) {
  if (al_equal(op, "l.sext") &&
    (xa_list_len(as) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
    const auto st = al_str(xa_air_v_val_type(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), vt));
    return (al_equal(st, "i32") || al_equal(st, "i16") || al_equal(st, "i8"));
  } else if (al_equal(op, "l.zext") &&
    (xa_list_len(as) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
    const auto st = al_str(xa_air_v_val_type(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), vt));
    return (al_equal(st, "i16") || al_equal(st, "i8") || al_equal(st, "b1"));
  } else if (al_equal(op, "l.sar") &&
    (xa_list_len(as) == int64_t{2}) &&
    al_truthy(xa_air_r3ic_op_ok_p(al_nth(int64_t{0}, as), i32m)) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
    (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{0}) &&
    (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{63})) {
    return true;
  } else if ((al_equal(op, "l.or") || al_equal(op, "l.and") || al_equal(op, "l.xor")) &&
    (xa_list_len(as) == int64_t{2})) {
    return al_and(
      xa_air_r3ic_op_ok_p(al_nth(int64_t{0}, as), i32m),
      [&]() -> AlVal {
        return xa_air_r3ic_op_ok_p(al_nth(int64_t{1}, as), i32m);
      }
    );
  } else if (al_equal(op, "l.select") && (xa_list_len(as) == int64_t{3})) {
    return al_and(
      xa_air_r3ic_op_ok_p(al_nth(int64_t{1}, as), i32m),
      [&]() -> AlVal {
        return xa_air_r3ic_op_ok_p(al_nth(int64_t{2}, as), i32m);
      }
    );
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ic_fold_cmp(auto op, auto as, auto i32m) {
  if ((xa_list_len(as) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
    al_has(i32m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as))))) {
    const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
    if (al_equal(op, "l.ge") && (k <= int64_t{-2147483648})) {
      return int64_t{1};
    } else if (al_equal(op, "l.le") && (k >= int64_t{2147483647})) {
      return int64_t{1};
    } else if (al_equal(op, "l.lt") && (k <= int64_t{-2147483648})) {
      return int64_t{0};
    } else if (al_equal(op, "l.gt") && (k >= int64_t{2147483647})) {
      return int64_t{0};
    } else {
      return int64_t{-1};
    }
  } else {
    return int64_t{-1};
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ic_insts(std::vector<AlVal> iv, int64_t i, int64_t n, auto i32m, auto vt, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }),
      chg,
      i32m
    );
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dnm = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_param_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto i32m1 = al_if(((!al_is_null(dnm)) && al_truthy(xa_air_r3ic_dst_ok_p(op, as, vt, i32m))), [&]() { return al_put(i32m, dnm, true); }, [&]() { return i32m; });
    const auto fv = al_if((al_is_pair(ds) && al_is_null(al_tail(ds)) && al_is_null(xa_air_inst_facts(ins))), [&]() { return xa_air_r3ic_fold_cmp(op, as, i32m1); }, [&]() { return int64_t{-1}; });
    if (fv >= int64_t{0}) {
      const auto ni = xa_air_mk_inst(
        ds,
        "l.eq",
        al_list(
          al_list(al_sym("imm-i"), int64_t{0}),
          al_list(al_sym("imm-i"), ((fv == int64_t{1}) ? int64_t{0} : int64_t{1}))
        ),
        nullptr,
        xa_air_inst_src(ins),
        nullptr
      );
      return xa_air_r3ic_insts(iv, al_fx_add(i, int64_t{1}), n, i32m1, vt, al_cons(ni, acc), true);
    } else {
      return xa_air_r3ic_insts(iv, al_fx_add(i, int64_t{1}), n, i32m1, vt, al_cons(ins, acc), chg);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ic_build_kids(int64_t b, int64_t nb, auto idom, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto p = al_get(idom, b);
    return xa_air_r3ic_build_kids(
      al_fx_add(b, int64_t{1}),
      nb,
      idom,
      al_if(((!al_is_null(p)) && (!(p == b))), [&]() { return al_put(acc, p, al_cons(b, al_get(acc, p))); }, [&]() { return acc; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ic_push(auto ks, auto i32m, auto wl) {
  if (al_is_null(ks)) {
    return wl;
  } else {
    return xa_air_r3ic_push(al_tail(ks), i32m, al_cons(al_cons(al_head(ks), i32m), wl));
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ic_dfs(auto wl, std::vector<AlVal> blks, auto kids, auto vt, auto edits, auto chg) {
  if (al_is_null(wl)) {
    return al_cons(edits, chg);
  } else {
    const auto e = al_head(wl);
    const auto b = al_head(e);
    const auto i32m0 = al_tail(e);
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto r = xa_air_r3ic_insts(iv, int64_t{0}, al_len(iv), i32m0, vt, nullptr, nullptr);
    const auto chg1 = al_or(chg, [&]() -> AlVal { return al_nth(int64_t{1}, r); });
    const auto ed1 = [&]() -> AlVal {
      if (al_truthy(al_nth(int64_t{1}, r))) {
        return al_put(edits, b, xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_nth(int64_t{0}, r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        ));
      } else {
        return edits;
      }
    }();
    return xa_air_r3ic_dfs(
      xa_air_r3ic_push(al_get(kids, b), al_nth(int64_t{2}, r), al_tail(wl)),
      blks,
      kids,
      vt,
      ed1,
      chg1
    );
  }
}

[[nodiscard]] AlVal xa_air_opt_r3_fold_i32_cmp_fn(auto fn) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  const auto at = xa_air_fn_attrs(fn);
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) ||
    (nb < int64_t{2})) {
    return fn;
  } else {
    const auto bi = xa_air_fn_blkidx(fn);
    const auto vt = xa_air_fn_valtbl(fn);
    const auto pri = xa_air_opt_blks_pri(blks, bi);
    const auto rpo = al_nth(int64_t{1}, pri);
    const auto idom = al_nth(int64_t{2}, pri);
    if (!(xa_list_len(rpo) == nb)) {
      return fn;
    } else {
      const auto kids = xa_air_r3ic_build_kids(int64_t{1}, nb, idom, AlMap{});
      const auto r = xa_air_r3ic_dfs(al_list(al_cons(int64_t{0}, AlMap{})), blks, kids, vt, AlMap{}, nullptr);
      if (!al_truthy(al_tail(r))) {
        return fn;
      } else {
        return xa_air_opt_l_fn_core(
          xa_air_opt_rebuild_fn(
            fn,
            xa_air_r2_apply_edits(blks, int64_t{0}, nb, al_head(r), nullptr)
          )
        );
      }
    }
  }
}

/// R3-W5E: Predecessor-Store -> Merge-Block-Load Phi Forwarding (partial `jump` fallback, up to 4 rounds).
/// When merge block `M` (`pred-cnt >= 2`, non-loop-header, non-handler, non-inst-tgt) starts with
/// `(= (d i32) (l.load (type i32) base (i off)))`, every predecessor `P` ending in `(l.store (type i32) base_P (i off) v_P)`
/// (zero intervening memory writes) passes `v_P` directly as a new `i32` block param on `M`; any remaining unconditional
/// `jump` predecessor `Q` materializes the exact same `l.load` right before `(jump M ...)` (0 speculative loads!).
// local
[[nodiscard]] AlVal xa_air_r3pf_param_idx(auto ps, auto nm, int64_t idx) {
  if (al_is_null(ps)) {
    return int64_t{-1};
  } else if (al_equal(xa_air_v_param_name(al_head(ps)), nm)) {
    return idx;
  } else {
    return xa_air_r3pf_param_idx(al_tail(ps), nm, al_fx_add(idx, int64_t{1}));
  }
}

// local
[[nodiscard]] AlVal xa_air_r3pf_find_st(std::vector<AlVal> iv, int64_t i, auto bnm, int64_t off) {
  if (i < int64_t{0}) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (al_equal(op, "l.store") &&
      (xa_list_len(as) == int64_t{4}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i32") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), bnm) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), off)) {
      return al_nth(int64_t{3}, as);
    } else if (al_truthy(xa_air_r3ds_pure_op_p(op))) {
      return xa_air_r3pf_find_st(iv, al_fx_sub(i, int64_t{1}), bnm, off);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3pf_edge_base(auto as, int64_t pidx, auto bnm) {
  if (pidx >= int64_t{0}) {
    if ((pidx < xa_list_len(as)) && al_eq(xa_air_v_op_tag(al_nth(pidx, as)), al_sym("var"))) {
      return xa_air_v_op_arg1(al_nth(pidx, as));
    } else {
      return nullptr;
    }
  } else {
    return bnm;
  }
}

// local
[[nodiscard]] AlVal xa_air_r3pf_edge_val(std::vector<AlVal> blk, auto as, int64_t pidx, auto bnm, int64_t off, auto vt) {
  const auto eb = xa_air_r3pf_edge_base(as, pidx, bnm);
  const auto v = al_if(al_is_null(eb), [&]() { return nullptr; }, [&]() { return xa_air_r3pf_find_st(blk, al_fx_sub(al_len(blk), int64_t{1}), eb, off); });
  if ((!al_is_null(v)) &&
    ((al_eq(xa_air_v_op_tag(v), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(v))) &&
        (xa_air_v_op_arg1(v) >= int64_t{-2147483648}) &&
        (xa_air_v_op_arg1(v) <= int64_t{2147483647})) ||
      al_equal(al_str(xa_air_v_op_type(v, vt)), "i32"))) {
    return v;
  } else {
    return nullptr;
  }
}

/// Returns `(cons hits misses)` or `nil` if any predecessor targeting `mnm` cannot safely supply the value.
// local
[[nodiscard]] AlVal xa_air_r3pf_check_preds(std::vector<AlVal> blks, int64_t b, int64_t nb, int64_t mbid, auto mnm, int64_t pidx, auto bnm, int64_t off, auto vt, int64_t hits, int64_t miss) {
  if (b >= nb) {
    if ((hits >= int64_t{2}) && (hits >= miss)) {
      return al_cons(hits, miss);
    } else {
      return nullptr;
    }
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto tm = xa_air_blk_term(blk);
    if (al_is_null(tm)) {
      return xa_air_r3pf_check_preds(
        blks,
        al_fx_add(b, int64_t{1}),
        nb,
        mbid,
        mnm,
        pidx,
        bnm,
        off,
        vt,
        hits,
        miss
      );
    } else {
      const auto r = xa_air_r3pf_check_targs(
        xa_air_term_args(tm),
        al_str(xa_air_term_op(tm)),
        (b == mbid),
        mnm,
        xa_air_blk_insts(blk),
        pidx,
        bnm,
        off,
        vt,
        hits,
        miss
      );
      if (al_is_null(r)) {
        return nullptr;
      } else {
        return xa_air_r3pf_check_preds(
          blks,
          al_fx_add(b, int64_t{1}),
          nb,
          mbid,
          mnm,
          pidx,
          bnm,
          off,
          vt,
          al_head(r),
          al_tail(r)
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3pf_check_targs(auto tas, auto top, auto self_p, auto mnm, std::vector<AlVal> iv, int64_t pidx, auto bnm, int64_t off, auto vt, int64_t hits, int64_t miss) {
  if (al_is_null(tas)) {
    return al_cons(hits, miss);
  } else {
    const auto o = al_head(tas);
    const auto tg = xa_air_v_op_tag(o);
    if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(o)), mnm)) {
      if (al_truthy(self_p)) {
        return nullptr;
      } else {
        const auto v = xa_air_r3pf_edge_val(iv, al_nth(int64_t{2}, o), pidx, bnm, off, vt);
        if (!al_is_null(v)) {
          return xa_air_r3pf_check_targs(
            al_tail(tas),
            top,
            self_p,
            mnm,
            iv,
            pidx,
            bnm,
            off,
            vt,
            al_fx_add(hits, int64_t{1}),
            miss
          );
        } else if (al_equal(top, "jump") &&
          (!(al_is_null(xa_air_r3pf_edge_base(al_nth(int64_t{2}, o), pidx, bnm))))) {
          return xa_air_r3pf_check_targs(
            al_tail(tas),
            top,
            self_p,
            mnm,
            iv,
            pidx,
            bnm,
            off,
            vt,
            hits,
            al_fx_add(miss, int64_t{1})
          );
        } else {
          return nullptr;
        }
      }
    } else if (al_eq(tg, al_sym("sw-arm")) &&
      al_truthy([&]() -> AlVal {
        const auto br = al_nth(int64_t{2}, o);
        return (al_eq(xa_air_v_op_tag(br), al_sym("blk-ref")) &&
          al_equal(al_str(xa_air_v_op_arg1(br)), mnm));
      }())) {
      return nullptr;
    } else {
      return xa_air_r3pf_check_targs(
        al_tail(tas),
        top,
        self_p,
        mnm,
        iv,
        pidx,
        bnm,
        off,
        vt,
        hits,
        miss
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3pf_scan(std::vector<AlVal> blks, int64_t b, int64_t nb, auto pc, auto it, auto vt) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto at = xa_air_blk_attrs(blk);
    const auto iv = xa_air_blk_insts(blk);
    const auto mnm = al_str(xa_air_blk_name(blk));
    const auto ok0 = ((b > int64_t{0}) &&
      ([&]() -> AlVal {
        const auto c = al_get(pc, b);
        if (al_is_null(c)) {
          return int64_t{0};
        } else {
          return c;
        }
      }() >= int64_t{2}) &&
      (!(al_has(it, mnm))) &&
      (!(al_truthy(xa_air_v_has_attr_p(at, "loop-header")))) &&
      (!(al_truthy(xa_air_v_has_attr_p(at, "handler")))) &&
      (al_len(iv) >= int64_t{1}));
    if (!al_truthy(ok0)) {
      return xa_air_r3pf_scan(blks, al_fx_add(b, int64_t{1}), nb, pc, it, vt);
    } else {
      const auto ins0 = al_at_c<0>(iv);
      const auto op = al_str(xa_air_inst_op(ins0));
      const auto as = xa_air_inst_args(ins0);
      const auto ds = xa_air_inst_dsts(ins0);
      const auto ok1 = al_and(
        al_equal(op, "l.load"),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(ds),
            [&]() -> AlVal {
              return al_and(
                al_is_null(al_tail(ds)),
                [&]() -> AlVal {
                  return al_and(
                    (xa_list_len(as) == int64_t{3}),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_null(xa_air_inst_attrs(ins0)),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_null(xa_air_inst_facts(ins0)),
                            [&]() -> AlVal {
                              return al_and(
                                al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i32"),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")),
                                            [&]() -> AlVal {
                                              return xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{2}, as)));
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
      if (!al_truthy(ok1)) {
        return xa_air_r3pf_scan(blks, al_fx_add(b, int64_t{1}), nb, pc, it, vt);
      } else {
        const auto bnm = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
        const auto off = xa_air_v_op_arg1(al_nth(int64_t{2}, as));
        const auto pidx = xa_air_r3pf_param_idx(xa_air_blk_params(blk), bnm, int64_t{0});
        if (!(al_is_null(xa_air_r3pf_check_preds(
          blks,
          int64_t{0},
          nb,
          b,
          mnm,
          pidx,
          bnm,
          off,
          vt,
          int64_t{0},
          int64_t{0}
        )))) {
          return al_list(b, mnm, pidx, bnm, off, al_head(ds), xa_air_inst_src(ins0));
        } else {
          return xa_air_r3pf_scan(blks, al_fx_add(b, int64_t{1}), nb, pc, it, vt);
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3pf_rw_targs(auto tas, auto mnm, std::vector<AlVal> iv, int64_t pidx, auto bnm, int64_t off, auto vt, auto lsrc, int64_t b, auto acc, auto chg, auto extra) {
  if (al_is_null(tas)) {
    return al_list(al_reverse(acc), chg, extra);
  } else {
    const auto o = al_head(tas);
    if (al_eq(xa_air_v_op_tag(o), al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(o)), mnm)) {
      const auto v = xa_air_r3pf_edge_val(iv, al_nth(int64_t{2}, o), pidx, bnm, off, vt);
      if (!al_is_null(v)) {
        return xa_air_r3pf_rw_targs(
          al_tail(tas),
          mnm,
          iv,
          pidx,
          bnm,
          off,
          vt,
          lsrc,
          b,
          al_cons(al_list(
            al_sym("blk-ref"),
            xa_air_v_op_arg1(o),
            xa_append_fast(al_nth(int64_t{2}, o), al_list(v))
          ), acc),
          true,
          extra
        );
      } else {
        const auto eb = xa_air_r3pf_edge_base(al_nth(int64_t{2}, o), pidx, bnm);
        const auto ldn = xa_air_r3ul_pick_vnm(al_cat("_pf", al_str(b), "_"), vt, int64_t{1});
        const auto ldi = xa_air_mk_inst(
          al_list(al_list(ldn, "i32")),
          "l.load",
          al_list(
            al_list(al_sym("imm-type"), "i32"),
            al_list(al_sym("var"), eb),
            al_list(al_sym("imm-i"), off)
          ),
          nullptr,
          lsrc,
          nullptr
        );
        return xa_air_r3pf_rw_targs(
          al_tail(tas),
          mnm,
          iv,
          pidx,
          bnm,
          off,
          vt,
          lsrc,
          b,
          al_cons(al_list(
            al_sym("blk-ref"),
            xa_air_v_op_arg1(o),
            xa_append_fast(al_nth(int64_t{2}, o), al_list(al_list(al_sym("var"), ldn)))
          ), acc),
          true,
          al_cons(ldi, extra)
        );
      }
    } else {
      return xa_air_r3pf_rw_targs(
        al_tail(tas),
        mnm,
        iv,
        pidx,
        bnm,
        off,
        vt,
        lsrc,
        b,
        al_cons(o, acc),
        chg,
        extra
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3pf_apply_blks(std::vector<AlVal> blks, int64_t b, int64_t nb, int64_t mbid, auto mnm, int64_t pidx, auto bnm, int64_t off, auto ndst, auto lsrc, auto vt, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto rt = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return al_list(nullptr, nullptr, nullptr);
      } else {
        return xa_air_r3pf_rw_targs(
          xa_air_term_args(tm),
          mnm,
          iv,
          pidx,
          bnm,
          off,
          vt,
          lsrc,
          b,
          nullptr,
          nullptr,
          nullptr
        );
      }
    }();
    const auto ntm = [&]() -> AlVal {
      if (al_truthy(al_nth(int64_t{1}, rt))) {
        return xa_air_mk_term(
          xa_air_term_op(tm),
          al_nth(int64_t{0}, rt),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      } else {
        return tm;
      }
    }();
    const auto niv = [&]() -> AlVal {
      if (al_is_null(al_nth(int64_t{2}, rt))) {
        return iv;
      } else {
        return xa_air_opt_licm_vec_append(
          iv,
          int64_t{0},
          al_len(iv),
          al_reverse(al_nth(int64_t{2}, rt)),
          nullptr
        );
      }
    }();
    const auto nbk = [&]() -> AlVal {
      if (b == mbid) {
        return xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_append_fast(xa_air_blk_params(blk), al_list(ndst)),
          xa_air_r1_vec_slice(iv, int64_t{1}, al_len(iv), nullptr),
          ntm,
          xa_air_blk_attrs(blk)
        );
      } else if (al_truthy(al_nth(int64_t{1}, rt))) {
        return xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          niv,
          ntm,
          xa_air_blk_attrs(blk)
        );
      } else {
        return blk;
      }
    }();
    return xa_air_r3pf_apply_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      mbid,
      mnm,
      pidx,
      bnm,
      off,
      ndst,
      lsrc,
      vt,
      al_cons(nbk, acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3pf_rounds(auto fn, int64_t rem) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  const auto at = xa_air_fn_attrs(fn);
  if ((rem <= int64_t{0}) ||
    (!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) ||
    (nb < int64_t{3}) ||
    al_truthy(xa_air_opt_has_handler_p(blks, int64_t{0}, nb))) {
    return fn;
  } else {
    const auto bi = xa_air_fn_blkidx(fn);
    const auto vt = xa_air_fn_valtbl(fn);
    const auto rpo = al_nth(int64_t{1}, xa_air_opt_blks_pri(blks, bi));
    if (!(xa_list_len(rpo) == nb)) {
      return fn;
    } else {
      const auto pc = xa_air_opt_l_dp_pred_counts(blks, int64_t{0}, nb, bi, AlMap{});
      const auto it = xa_air_dbp_inst_tgts_blks(blks, int64_t{0}, nb, AlMap{});
      const auto h = xa_air_r3pf_scan(blks, int64_t{0}, nb, pc, it, vt);
      if (al_is_null(h)) {
        return fn;
      } else {
        const auto nblks = xa_air_r3pf_apply_blks(
          blks,
          int64_t{0},
          nb,
          al_nth(int64_t{0}, h),
          al_nth(int64_t{1}, h),
          al_nth(int64_t{2}, h),
          al_nth(int64_t{3}, h),
          al_nth(int64_t{4}, h),
          al_nth(int64_t{5}, h),
          al_nth(int64_t{6}, h),
          vt,
          nullptr
        );
        const auto fn1 = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, nblks));
        return xa_air_r3pf_rounds(fn1, al_fx_sub(rem, int64_t{1}));
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r3_pred_st_fwd_fn(auto fn) {
  return xa_air_r3pf_rounds(fn, int64_t{12});
}

/// R3-W6A: Dominated-`l.ult` Exact `sar 3` Distribution (`DeltaBlue` 98% of runtime!).
/// When `s = (l.sar x (i 3))` is guarded by a dominating `(br (l.ult s len) T F)` (where `len` is a vector header length
/// `< 2^56` or non-negative `imm-i < 2^56`) and `x` is provably divisible by 8 (`x & 7 == 0`), then on every block
/// dominated by `T`, `0 <= x < 2^59`, so `(l.sar (l.add x (i 8*K)) (i 3))` (`|K| <= 128`) cannot overflow 64-bit signed
/// and equals `(l.add s (i K))` bit-for-bit, immediately unlocking `bw-fn` and `r3-win-guard` across all struct fields!
// local
[[nodiscard]] AlVal xa_air_r3ds3_mul8_p(auto v, auto def_m, auto vt, int64_t fuel) {
  if (fuel <= int64_t{0}) {
    return nullptr;
  } else {
    const auto ins = al_get(def_m, v);
    if (al_is_null(ins)) {
      return nullptr;
    } else {
      const auto op = al_str(xa_air_inst_op(ins));
      const auto as = xa_air_inst_args(ins);
      if (al_equal(op, "l.val.bits") &&
        (xa_list_len(as) == int64_t{1}) &&
        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var"))) {
        return xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_head(as)), vt), "fix");
      } else if (al_equal(op, "l.shl") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
        (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{3})) {
        return true;
      } else if ((al_equal(op, "l.add") || al_equal(op, "l.sub")) && (xa_list_len(as) == int64_t{2})) {
        return al_and(
          xa_air_r3ds3_op_mul8_p(al_nth(int64_t{0}, as), def_m, vt, al_fx_sub(fuel, int64_t{1})),
          [&]() -> AlVal {
            return xa_air_r3ds3_op_mul8_p(al_nth(int64_t{1}, as), def_m, vt, al_fx_sub(fuel, int64_t{1}));
          }
        );
      } else {
        return nullptr;
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ds3_op_mul8_p(auto op, auto def_m, auto vt, int64_t fuel) {
  const auto t0 = xa_air_v_op_tag(op);
  if (al_eq(t0, al_sym("var"))) {
    return xa_air_r3ds3_mul8_p(xa_air_v_op_arg1(op), def_m, vt, fuel);
  } else if (al_eq(t0, al_sym("imm-i"))) {
    return al_and(
      xa_air_s3_fixnum_p(xa_air_v_op_arg1(op)),
      [&]() -> AlVal {
        return ((xa_air_v_op_arg1(op) & int64_t{7}) == int64_t{0});
      }
    );
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ds3_len_ok_p(auto op, auto def_m, auto vt) {
  const auto t0 = xa_air_v_op_tag(op);
  if (al_eq(t0, al_sym("imm-i"))) {
    return al_and(
      xa_air_s3_fixnum_p(xa_air_v_op_arg1(op)),
      [&]() -> AlVal {
        return ((xa_air_v_op_arg1(op) >= int64_t{0}) &&
          (xa_air_v_op_arg1(op) < int64_t{72057594037927936LL}));
      }
    );
  } else if (al_eq(t0, al_sym("var"))) {
    const auto ins = al_get(def_m, xa_air_v_op_arg1(op));
    if (al_is_null(ins)) {
      return nullptr;
    } else {
      const auto iop = al_str(xa_air_inst_op(ins));
      const auto as = xa_air_inst_args(ins);
      return al_and(
        al_equal(iop, "l.load"),
        [&]() -> AlVal {
          return al_and(
            (xa_list_len(as) == int64_t{3}),
            [&]() -> AlVal {
              return al_and(
                al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64"),
                    [&]() -> AlVal {
                      return al_and(
                        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")),
                        [&]() -> AlVal {
                          return al_and(
                            xa_air_dp_vec_kind_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), vt)),
                            [&]() -> AlVal {
                              return (al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
                                al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), int64_t{3}));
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
  } else {
    return nullptr;
  }
}

/// True when `wbid` is a single-pred wrap-check block `(br (l.ult (l.add s len) len) k _)` proving `-len <= s < 0` on `wbid -> k`.
// local
[[nodiscard]] AlVal xa_air_r3ds3_wrap_ok_p(int64_t wbid, auto knm, auto s, auto len_op, std::vector<AlVal> blks, auto def_m, auto pc) {
  if (!(al_equal(al_get(pc, wbid), int64_t{1}))) {
    return nullptr;
  } else {
    const auto wblk = al_vec_ref(blks, wbid);
    const auto tm = xa_air_blk_term(wblk);
    if (al_is_null(tm) || (!(al_equal(al_str(xa_air_term_op(tm)), "br")))) {
      return nullptr;
    } else {
      const auto tas = xa_air_term_args(tm);
      const auto is_t = ((xa_list_len(tas) >= int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))), knm) &&
        ((!(al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")))) ||
          (!(al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))), knm)))));
      const auto ci = al_if((al_truthy(is_t) && al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var"))), [&]() { return al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, tas))); }, [&]() { return nullptr; });
      const auto cas = al_if(((!al_is_null(ci)) && al_equal(al_str(xa_air_inst_op(ci)), "l.ult")), [&]() { return xa_air_inst_args(ci); }, [&]() { return nullptr; });
      const auto ai = [&]() -> AlVal {
        if ((xa_list_len(cas) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")) &&
          al_equal(al_nth(int64_t{1}, cas), len_op)) {
          return al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, cas)));
        } else {
          return nullptr;
        }
      }();
      const auto aas = al_if(((!al_is_null(ai)) && al_equal(al_str(xa_air_inst_op(ai)), "l.add")), [&]() { return xa_air_inst_args(ai); }, [&]() { return nullptr; });
      return ((xa_list_len(aas) == int64_t{2}) &&
        ((al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, aas)), al_sym("var")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, aas)), s) &&
            al_equal(al_nth(int64_t{1}, aas), len_op)) ||
          (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, aas)), al_sym("var")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, aas)), s) &&
            al_equal(al_nth(int64_t{0}, aas), len_op))));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ds3_edge_add(int64_t p, int64_t k, std::vector<AlVal> blks, auto bi, auto pc, auto def_m, auto vt, auto x2s) {
  const auto pblk = al_vec_ref(blks, p);
  const auto tm = xa_air_blk_term(pblk);
  const auto knm = al_str(xa_air_blk_name(al_vec_ref(blks, k)));
  const auto kpc = al_get(pc, k);
  if (al_is_null(tm) ||
    (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
    (!(al_equal(kpc, int64_t{1}) || al_equal(kpc, int64_t{2})))) {
    return x2s;
  } else {
    const auto tas = xa_air_term_args(tm);
    const auto is_t = ((xa_list_len(tas) >= int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))), knm) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")) &&
      (!(al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))), knm))));
    const auto ci = al_if((al_truthy(is_t) && al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var"))), [&]() { return al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, tas))); }, [&]() { return nullptr; });
    const auto cas = al_if(((!al_is_null(ci)) && al_equal(al_str(xa_air_inst_op(ci)), "l.ult")), [&]() { return xa_air_inst_args(ci); }, [&]() { return nullptr; });
    const auto s = [&]() -> AlVal {
      if ((xa_list_len(cas) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")) &&
        al_truthy(xa_air_r3ds3_len_ok_p(al_nth(int64_t{1}, cas), def_m, vt))) {
        return xa_air_v_op_arg1(al_nth(int64_t{0}, cas));
      } else {
        return nullptr;
      }
    }();
    const auto fbid = al_if(((!al_is_null(s)) && al_equal(kpc, int64_t{2})), [&]() { return al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas)))); }, [&]() { return nullptr; });
    const auto edge_ok = al_and(
      (!al_is_null(s)),
      [&]() -> AlVal {
        return al_or(
          al_equal(kpc, int64_t{1}),
          [&]() -> AlVal {
            return al_and(
              (!al_is_null(fbid)),
              [&]() -> AlVal {
                return xa_air_r3ds3_wrap_ok_p(fbid, knm, s, al_nth(int64_t{1}, cas), blks, def_m, pc);
              }
            );
          }
        );
      }
    );
    const auto si = al_if(al_truthy(edge_ok), [&]() { return al_get(def_m, s); }, [&]() { return nullptr; });
    const auto sas = al_if(((!al_is_null(si)) && al_equal(al_str(xa_air_inst_op(si)), "l.sar")), [&]() { return xa_air_inst_args(si); }, [&]() { return nullptr; });
    const auto x = [&]() -> AlVal {
      if ((xa_list_len(sas) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, sas)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, sas)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, sas)), int64_t{3}) &&
        al_truthy(xa_air_r3ds3_mul8_p(xa_air_v_op_arg1(al_nth(int64_t{0}, sas)), def_m, vt, int64_t{5}))) {
        return xa_air_v_op_arg1(al_nth(int64_t{0}, sas));
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(x)) {
      return x2s;
    } else {
      return al_put(x2s, x, s);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ds3_rw_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto x2s, auto def_m, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return iv; }), chg);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto ai = [&]() -> AlVal {
      if (al_equal(op, "l.sar") &&
        al_is_pair(ds) &&
        al_is_null(al_tail(ds)) &&
        al_is_null(xa_air_inst_facts(ins)) &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3})) {
        return al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
      } else {
        return nullptr;
      }
    }();
    const auto aas = [&]() -> AlVal {
      if ((!al_is_null(ai)) &&
        al_equal(al_str(xa_air_inst_op(ai)), "l.add") &&
        (xa_list_len(xa_air_inst_args(ai)) == int64_t{2})) {
        return xa_air_inst_args(ai);
      } else {
        return nullptr;
      }
    }();
    const auto hit = [&]() -> AlVal {
      if (al_is_null(aas)) {
        return nullptr;
      } else if (al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, aas)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, aas)), al_sym("imm-i")) &&
        al_has(x2s, xa_air_v_op_arg1(al_nth(int64_t{0}, aas))) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, aas)))) &&
        ((xa_air_v_op_arg1(al_nth(int64_t{1}, aas)) & int64_t{7}) == int64_t{0}) &&
        (xa_air_v_op_arg1(al_nth(int64_t{1}, aas)) >= int64_t{-1024}) &&
        (xa_air_v_op_arg1(al_nth(int64_t{1}, aas)) <= int64_t{1024})) {
        return al_cons(al_get(x2s, xa_air_v_op_arg1(al_nth(int64_t{0}, aas))), al_div(xa_air_v_op_arg1(al_nth(int64_t{1}, aas)), int64_t{8}));
      } else if (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, aas)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, aas)), al_sym("imm-i")) &&
        al_has(x2s, xa_air_v_op_arg1(al_nth(int64_t{1}, aas))) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{0}, aas)))) &&
        ((xa_air_v_op_arg1(al_nth(int64_t{0}, aas)) & int64_t{7}) == int64_t{0}) &&
        (xa_air_v_op_arg1(al_nth(int64_t{0}, aas)) >= int64_t{-1024}) &&
        (xa_air_v_op_arg1(al_nth(int64_t{0}, aas)) <= int64_t{1024})) {
        return al_cons(al_get(x2s, xa_air_v_op_arg1(al_nth(int64_t{1}, aas))), al_div(xa_air_v_op_arg1(al_nth(int64_t{0}, aas)), int64_t{8}));
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(hit)) {
      return xa_air_r3ds3_rw_is(iv, al_fx_add(i, int64_t{1}), n, x2s, def_m, al_cons(ins, acc), chg);
    } else {
      return xa_air_r3ds3_rw_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        x2s,
        def_m,
        al_cons(xa_air_mk_inst(
          ds,
          "l.add",
          al_list(al_list(al_sym("var"), al_head(hit)), al_list(al_sym("imm-i"), al_tail(hit))),
          nullptr,
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        ), acc),
        true
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ds3_push(auto ks, int64_t p, std::vector<AlVal> blks, auto bi, auto pc, auto def_m, auto vt, auto x2s, auto wl) {
  if (al_is_null(ks)) {
    return wl;
  } else {
    const auto k = al_head(ks);
    const auto m1 = xa_air_r3ds3_edge_add(p, k, blks, bi, pc, def_m, vt, x2s);
    return xa_air_r3ds3_push(
      al_tail(ks),
      p,
      blks,
      bi,
      pc,
      def_m,
      vt,
      x2s,
      al_cons(al_cons(k, m1), wl)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ds3_dfs(auto wl, std::vector<AlVal> blks, auto kids, auto bi, auto pc, auto def_m, auto vt, auto edits, auto chg) {
  if (al_is_null(wl)) {
    return al_cons(edits, chg);
  } else {
    const auto e = al_head(wl);
    const auto b = al_head(e);
    const auto x2s = al_tail(e);
    const auto blk = al_vec_ref(blks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto r = al_if((al_len(x2s) == int64_t{0}), [&]() { return al_cons(iv, nullptr); }, [&]() { return xa_air_r3ds3_rw_is(iv, int64_t{0}, al_len(iv), x2s, def_m, nullptr, nullptr); });
    const auto ed1 = [&]() -> AlVal {
      if (al_truthy(al_tail(r))) {
        return al_put(edits, b, xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_head(r),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        ));
      } else {
        return edits;
      }
    }();
    return xa_air_r3ds3_dfs(
      xa_air_r3ds3_push(al_get(kids, b), b, blks, bi, pc, def_m, vt, x2s, al_tail(wl)),
      blks,
      kids,
      bi,
      pc,
      def_m,
      vt,
      ed1,
      al_or(chg, [&]() -> AlVal { return al_tail(r); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ds3_no_calls_is(std::vector<AlVal> iv, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto op = al_str(xa_air_inst_op(al_vec_ref(iv, i)));
    if (al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.ind")) {
      return nullptr;
    } else {
      return xa_air_r3ds3_no_calls_is(iv, al_fx_add(i, int64_t{1}), n);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ds3_no_calls_blks(std::vector<AlVal> blks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return true;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, b));
    if (al_truthy(xa_air_r3ds3_no_calls_is(iv, int64_t{0}, al_len(iv)))) {
      return xa_air_r3ds3_no_calls_blks(blks, al_fx_add(b, int64_t{1}), nb);
    } else {
      return nullptr;
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r3_dom_sar3_fn(auto fn) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  const auto at = xa_air_fn_attrs(fn);
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) ||
    (nb < int64_t{3}) ||
    (!(al_truthy(xa_air_r3ds3_no_calls_blks(blks, int64_t{0}, nb))))) {
    return fn;
  } else {
    const auto bi = xa_air_fn_blkidx(fn);
    const auto vt = xa_air_fn_valtbl(fn);
    const auto pri = xa_air_opt_blks_pri(blks, bi);
    const auto rpo = al_nth(int64_t{1}, pri);
    const auto idom = al_nth(int64_t{2}, pri);
    if (!(xa_list_len(rpo) == nb)) {
      return fn;
    } else {
      const auto pc = xa_air_opt_l_dp_pred_counts(blks, int64_t{0}, nb, bi, AlMap{});
      const auto kids = xa_air_r3ic_build_kids(int64_t{1}, nb, idom, AlMap{});
      const auto def_m = al_nth(int64_t{0}, xa_air_r1_scan_blks(blks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
      const auto r = xa_air_r3ds3_dfs(
        al_list(al_cons(int64_t{0}, AlMap{})),
        blks,
        kids,
        bi,
        pc,
        def_m,
        vt,
        AlMap{},
        nullptr
      );
      if (!al_truthy(al_tail(r))) {
        return fn;
      } else {
        return xa_air_opt_l_fn_core(
          xa_air_opt_rebuild_fn(
            fn,
            xa_air_r2_apply_edits(blks, int64_t{0}, nb, al_head(r), nullptr)
          )
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3wc_lim_key(auto lim, auto len_m) {
  if (al_eq(xa_air_v_op_tag(lim), al_sym("var")) && al_has(len_m, xa_air_v_op_arg1(lim))) {
    return al_cat("v:", xa_air_v_op_arg1(lim));
  } else if (al_eq(xa_air_v_op_tag(lim), al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(lim))) &&
    (xa_air_v_op_arg1(lim) > int64_t{0}) &&
    (xa_air_v_op_arg1(lim) < int64_t{72057594037927936LL})) {
    return al_cat("i:", al_str(xa_air_v_op_arg1(lim)));
  } else {
    return nullptr;
  }
}

/// Match wrap-diamond starting at block `b`: returns `(list key jid jnm p0 wid)` or nil.
// local
[[nodiscard]] AlVal xa_air_r3wc_match(int64_t b, auto blocks, auto blkidx, auto pred_cnt, auto def_m, auto len_m, auto inst_tgts) {
  const auto blk = al_vec_ref(blocks, b);
  const auto tm = xa_air_blk_term(blk);
  if (al_is_null(tm) ||
    (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
    (!al_is_null(xa_air_term_attrs(tm)))) {
    return nullptr;
  } else {
    const auto tas = xa_air_term_args(tm);
    if ((xa_list_len(tas) < int64_t{3}) ||
      (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")))) ||
      (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")))) ||
      (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")))) ||
      (!(al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, tas)))))) {
      return nullptr;
    } else {
      const auto ci = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, tas)));
      const auto cas = al_if(((!al_is_null(ci)) && al_equal(al_str(xa_air_inst_op(ci)), "l.ult")), [&]() { return xa_air_inst_args(ci); }, [&]() { return nullptr; });
      const auto jnm = al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas)));
      const auto wnm = al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas)));
      const auto jid = al_get(blkidx, jnm);
      const auto wid = al_get(blkidx, wnm);
      const auto jas = al_nth(int64_t{2}, al_nth(int64_t{1}, tas));
      if (al_is_null(jid) ||
        al_is_null(wid) ||
        (jid == b) ||
        (wid == b) ||
        (jid == wid) ||
        (!(xa_list_len(cas) == int64_t{2})) ||
        (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")))) ||
        (!al_is_pair(jas)) ||
        al_is_pair(al_tail(jas)) ||
        (!(al_equal(al_head(jas), al_nth(int64_t{0}, cas)))) ||
        (!(al_equal(al_get(pred_cnt, wid), int64_t{1}))) ||
        al_has(inst_tgts, wnm) ||
        al_has(inst_tgts, jnm)) {
        return nullptr;
      } else {
        const auto idx = xa_air_v_op_arg1(al_nth(int64_t{0}, cas));
        const auto lim = al_nth(int64_t{1}, cas);
        const auto lk = xa_air_r3wc_lim_key(lim, len_m);
        const auto wblk = al_vec_ref(blocks, wid);
        const auto wis = xa_air_blk_insts(wblk);
        const auto wtm = xa_air_blk_term(wblk);
        const auto jblk = al_vec_ref(blocks, jid);
        const auto jps = xa_air_blk_params(jblk);
        const auto jat = xa_air_blk_attrs(jblk);
        const auto wat = xa_air_blk_attrs(wblk);
        if (al_is_null(lk) ||
          (jid == int64_t{0}) ||
          al_truthy(xa_air_v_has_attr_p(wat, "handler")) ||
          al_truthy(xa_air_v_has_attr_p(wat, "loop-header")) ||
          al_truthy(xa_air_v_has_attr_p(jat, "handler")) ||
          al_truthy(xa_air_v_has_attr_p(jat, "loop-header")) ||
          (!al_is_null(xa_air_blk_params(wblk))) ||
          (!(al_len(wis) == int64_t{2})) ||
          al_is_null(wtm) ||
          (!(al_equal(al_str(xa_air_term_op(wtm)), "br"))) ||
          (!al_is_null(xa_air_term_attrs(wtm))) ||
          (!al_is_pair(jps)) ||
          al_is_pair(al_tail(jps)) ||
          (!(al_equal(al_str(xa_air_v_param_type(al_head(jps))), "i64")))) {
          return nullptr;
        } else {
          const auto wi0 = al_at_c<0>(wis);
          const auto wi1 = al_at_c<1>(wis);
          const auto wa0 = xa_air_inst_args(wi0);
          const auto wa1 = xa_air_inst_args(wi1);
          const auto wd0 = xa_air_inst_dsts(wi0);
          const auto wd1 = xa_air_inst_dsts(wi1);
          const auto wtas = xa_air_term_args(wtm);
          const auto w_ok = al_and(
            al_equal(al_str(xa_air_inst_op(wi0)), "l.add"),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(wd0),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(al_tail(wd0)),
                    [&]() -> AlVal {
                      return al_and(
                        (xa_list_len(wa0) == int64_t{2}),
                        [&]() -> AlVal {
                          return al_and(
                            ((al_equal(al_nth(int64_t{0}, wa0), al_nth(int64_t{0}, cas)) &&
                                al_equal(al_nth(int64_t{1}, wa0), lim)) ||
                              (al_equal(al_nth(int64_t{1}, wa0), al_nth(int64_t{0}, cas)) &&
                                al_equal(al_nth(int64_t{0}, wa0), lim))),
                            [&]() -> AlVal {
                              return al_and(
                                al_equal(al_str(xa_air_inst_op(wi1)), "l.ult"),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_is_pair(wd1),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_is_null(al_tail(wd1)),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (xa_list_len(wa1) == int64_t{2}),
                                            [&]() -> AlVal {
                                              return al_and(
                                                al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, wa1)), al_sym("var")),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, wa1)), xa_air_v_dst_name(al_head(wd0))),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        al_equal(al_nth(int64_t{1}, wa1), lim),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            (xa_list_len(wtas) >= int64_t{3}),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, wtas)), al_sym("var")),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, wtas)), xa_air_v_dst_name(al_head(wd1))),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, wtas)), al_sym("blk-ref")),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, wtas))), jnm),
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                al_is_pair(al_nth(int64_t{2}, al_nth(int64_t{1}, wtas))),
                                                                                [&]() -> AlVal {
                                                                                  return al_and(
                                                                                    al_is_null(al_tail(al_nth(int64_t{2}, al_nth(int64_t{1}, wtas)))),
                                                                                    [&]() -> AlVal {
                                                                                      return al_and(
                                                                                        al_eq(xa_air_v_op_tag(al_head(al_nth(int64_t{2}, al_nth(int64_t{1}, wtas)))), al_sym("var")),
                                                                                        [&]() -> AlVal {
                                                                                          return al_and(
                                                                                            al_equal(xa_air_v_op_arg1(al_head(al_nth(int64_t{2}, al_nth(int64_t{1}, wtas)))), xa_air_v_dst_name(al_head(wd0))),
                                                                                            [&]() -> AlVal {
                                                                                              return al_and(
                                                                                                al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, wtas)), al_sym("blk-ref")),
                                                                                                [&]() -> AlVal {
                                                                                                  return [&]() -> AlVal {
                                                                                                    const auto tbid = al_get(blkidx, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, wtas))));
                                                                                                    return al_and(
                                                                                                      (!al_is_null(tbid)),
                                                                                                      [&]() -> AlVal {
                                                                                                        return xa_air_r2rl_cold_trap_p(al_vec_ref(blocks, tbid));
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
          if (al_truthy(w_ok)) {
            return al_list(xa_air_r3lp_pair_key(idx, lk), jid, jnm, xa_air_v_param_name(al_head(jps)), wid);
          } else {
            return nullptr;
          }
        }
      }
    }
  }
}

/// RPO dominator walk recording `key -> p0` at `J` and rewriting any dominated duplicate wrap diamond `B2` to `(jump (J2 p0))`!
// local
[[nodiscard]] AlVal xa_air_r3wc_walk(auto rpo, auto blocks, auto blkidx, auto idom, auto pred_cnt, auto def_m, auto len_m, auto inst_tgts, auto j_in_m, auto ex_m, auto edits, auto chg) {
  if (al_is_null(rpo)) {
    return al_cons(edits, chg);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto is_h = al_or(
      xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"),
      [&]() -> AlVal {
        return al_has(inst_tgts, al_str(xa_air_blk_name(blk)));
      }
    );
    const auto pid = al_if(((b == int64_t{0}) || al_truthy(is_h)), [&]() { return nullptr; }, [&]() { return al_get(idom, b); });
    const auto wm0 = [&]() -> AlVal {
      if (al_is_null(pid)) {
        return AlMap{};
      } else {
        const auto s = al_get(ex_m, pid);
        if (al_is_null(s)) {
          return AlMap{};
        } else {
          return s;
        }
      }
    }();
    const auto jadd = al_get(j_in_m, b);
    const auto wm = al_if(al_is_null(jadd), [&]() { return wm0; }, [&]() { return al_put(wm0, al_head(jadd), al_tail(jadd)); });
    const auto m = al_if(al_truthy(is_h), [&]() { return nullptr; }, [&]() { return xa_air_r3wc_match(b, blocks, blkidx, pred_cnt, def_m, len_m, inst_tgts); });
    if (al_is_null(m)) {
      return xa_air_r3wc_walk(
        al_tail(rpo),
        blocks,
        blkidx,
        idom,
        pred_cnt,
        def_m,
        len_m,
        inst_tgts,
        j_in_m,
        al_put(ex_m, b, wm),
        edits,
        chg
      );
    } else if (al_has(wm, al_nth(int64_t{0}, m))) {
      const auto p0 = al_get(wm, al_nth(int64_t{0}, m));
      const auto jnm = al_nth(int64_t{2}, m);
      const auto tm = xa_air_blk_term(blk);
      const auto nbk = xa_air_mk_blk(
        b,
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_blk_insts(blk),
        xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), jnm, al_list(al_list(al_sym("var"), p0)))),
          xa_air_term_src(tm),
          nullptr
        ),
        xa_air_blk_attrs(blk)
      );
      return xa_air_r3wc_walk(
        al_tail(rpo),
        blocks,
        blkidx,
        idom,
        pred_cnt,
        def_m,
        len_m,
        inst_tgts,
        j_in_m,
        al_put(ex_m, b, wm),
        al_put(edits, b, nbk),
        true
      );
    } else {
      const auto j1 = al_if(al_equal(al_get(pred_cnt, al_nth(int64_t{1}, m)), int64_t{2}), [&]() { return al_put(j_in_m, al_nth(int64_t{1}, m), al_cons(al_nth(int64_t{0}, m), al_nth(int64_t{3}, m))); }, [&]() { return j_in_m; });
      return xa_air_r3wc_walk(
        al_tail(rpo),
        blocks,
        blkidx,
        idom,
        pred_cnt,
        def_m,
        len_m,
        inst_tgts,
        j1,
        al_put(ex_m, b, wm),
        edits,
        chg
      );
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r3_wrap_cse_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    if (nb < int64_t{5}) {
      return fn;
    } else {
      const auto bi = xa_air_fn_blkidx(fn);
      const auto vt = xa_air_fn_valtbl(fn);
      const auto pri = xa_air_opt_blks_pri(blocks, bi);
      if (!(xa_list_len(al_nth(int64_t{1}, pri)) == nb)) {
        return fn;
      } else {
        const auto len_m = xa_air_bp_objlen_def_blk(blocks, int64_t{0}, nb, vt, AlMap{});
        const auto def_m = al_nth(int64_t{0}, xa_air_r1_scan_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
        const auto pc = xa_air_opt_l_dp_pred_counts(blocks, int64_t{0}, nb, bi, AlMap{});
        const auto it = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
        const auto wr = xa_air_r3wc_walk(
          al_nth(int64_t{1}, pri),
          blocks,
          bi,
          al_nth(int64_t{2}, pri),
          pc,
          def_m,
          len_m,
          it,
          AlMap{},
          AlMap{},
          AlMap{},
          nullptr
        );
        if (!al_truthy(al_tail(wr))) {
          return fn;
        } else {
          return xa_air_opt_l_fn_core(
            xa_air_opt_rebuild_fn(
              fn,
              xa_air_r2_apply_edits(blocks, int64_t{0}, nb, al_head(wr), nullptr)
            )
          );
        }
      }
    }
  }
}

/// SLP load-pairing helpers (relocated from `xa_air_lower_h2l` to keep it < 3000 LOC).
[[nodiscard]] int64_t xa_air_r2v_f64_lim_scan(auto fs, int64_t ln, auto has_k) {
  if (al_is_null(fs)) {
    if (al_truthy(has_k) && (ln > int64_t{0})) {
      return al_fx_add(int64_t{11}, al_fx_mul(int64_t{8}, ln));
    } else {
      return int64_t{-1};
    }
  } else {
    const auto f = al_head(fs);
    if (al_is_pair(f) &&
      al_equal(al_str(al_head(f)), "len-is") &&
      al_is_pair(al_tail(f)) &&
      al_is_int(al_head(al_tail(f))) &&
      al_truthy(xa_air_s3_fixnum_p(al_head(al_tail(f))))) {
      return xa_air_r2v_f64_lim_scan(al_tail(fs), al_head(al_tail(f)), has_k);
    } else if (al_is_pair(f) &&
      al_equal(al_str(al_head(f)), "kind") &&
      al_is_pair(al_tail(f)) &&
      al_equal(al_str(al_head(al_tail(f))), "f64-vec")) {
      return xa_air_r2v_f64_lim_scan(al_tail(fs), ln, true);
    } else {
      return xa_air_r2v_f64_lim_scan(al_tail(fs), ln, has_k);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2v_no_store_p(std::vector<AlVal> insts, int64_t i, int64_t end, auto base, int64_t blim) {
  if (i >= end) {
    return true;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ok = al_or(
      xa_air_r2v_ro_pure_p(op),
      [&]() -> AlVal {
        return al_and(
          (blim > int64_t{0}),
          [&]() -> AlVal {
            return al_and(
              al_equal(op, "l.load"),
              [&]() -> AlVal {
                return al_and(
                  (xa_list_len(as) == int64_t{3}),
                  [&]() -> AlVal {
                    return al_and(
                      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")),
                      [&]() -> AlVal {
                        return al_and(
                          al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "f64"),
                          [&]() -> AlVal {
                            return al_and(
                              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")),
                              [&]() -> AlVal {
                                return al_and(
                                  al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), base),
                                  [&]() -> AlVal {
                                    return al_and(
                                      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")),
                                      [&]() -> AlVal {
                                        return al_and(
                                          xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{2}, as))),
                                          [&]() -> AlVal {
                                            return ((xa_air_v_op_arg1(al_nth(int64_t{2}, as)) >= int64_t{11}) &&
                                              (al_fx_add(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), int64_t{8}) <= blim));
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
      return xa_air_r2v_no_store_p(insts, al_fx_add(i, int64_t{1}), end, base, blim);
    } else {
      return nullptr;
    }
  }
}

[[nodiscard]] AlVal xa_air_r2v_build_ld_maps(auto ks, auto want_ld, auto pos_m, auto insts, auto vt, auto p0_m, auto p1_m) {
  if (al_is_null(ks)) {
    return al_cons(p0_m, p1_m);
  } else {
    const auto pr = al_get(want_ld, al_head(ks));
    const auto p0 = al_head(pr);
    const auto p1 = al_tail(pr);
    const auto i0 = al_get(pos_m, p0);
    const auto i1 = al_get(pos_m, p1);
    const auto a0 = al_if(al_is_null(i0), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(al_vec_ref(insts, i0)); });
    const auto base = al_if(al_is_null(a0), [&]() { return ""; }, [&]() { return xa_air_v_op_arg1(al_nth(int64_t{1}, a0)); });
    const auto d0 = al_if(al_is_null(a0), [&]() { return int64_t{-1}; }, [&]() { return xa_air_v_op_arg1(al_nth(int64_t{2}, a0)); });
    const auto blim0 = al_if(al_is_null(a0), [&]() { return int64_t{-1}; }, [&]() { return xa_air_r2v_f64_lim_scan(xa_air_v_val_facts(base, vt), int64_t{-1}, nullptr); });
    const auto blim = al_if(((blim0 > int64_t{0}) && (d0 >= int64_t{11}) && (al_fx_add(d0, int64_t{16}) <= blim0)), [&]() { return blim0; }, [&]() { return int64_t{-1}; });
    const auto ok = al_and(
      (!al_is_null(i0)),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(i1)),
          [&]() -> AlVal {
            return al_and(
              (i0 < i1),
              [&]() -> AlVal {
                return al_and(
                  (!(al_has(p0_m, p0))),
                  [&]() -> AlVal {
                    return al_and(
                      (!(al_has(p1_m, p0))),
                      [&]() -> AlVal {
                        return al_and(
                          (!(al_has(p0_m, p1))),
                          [&]() -> AlVal {
                            return al_and(
                              (!(al_has(p1_m, p1))),
                              [&]() -> AlVal {
                                return xa_air_r2v_no_store_p(
                                  al_narrow<std::vector<AlVal>>(insts),
                                  al_fx_add(i0, int64_t{1}),
                                  i1,
                                  base,
                                  blim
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
    return xa_air_r2v_build_ld_maps(
      al_tail(ks),
      want_ld,
      pos_m,
      insts,
      vt,
      al_if(al_truthy(ok), [&]() { return al_put(p0_m, p0, p1); }, [&]() { return p0_m; }),
      al_if(al_truthy(ok), [&]() { return al_put(p1_m, p1, true); }, [&]() { return p1_m; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3i32_op_ok_p(auto op, auto pnm, auto def_m, auto vt) {
  if (!(al_eq(xa_air_v_op_tag(op), al_sym("var")))) {
    return nullptr;
  } else if (al_equal(xa_air_v_op_arg1(op), pnm)) {
    return true;
  } else {
    const auto vn = xa_air_v_op_arg1(op);
    const auto fs = xa_air_v_val_facts(vn, vt);
    const auto rg = al_if(al_truthy(xa_air_opt_tags_has_p(fs, "fix")), [&]() { return xa_air_opt_bw_range_fact(fs); }, [&]() { return nullptr; });
    if ((!al_is_null(rg)) &&
      al_truthy(xa_air_s3_fixnum_p(al_head(rg))) &&
      al_truthy(xa_air_s3_fixnum_p(al_tail(rg))) &&
      (al_head(rg) >= int64_t{-2147483648}) &&
      (al_tail(rg) <= int64_t{2147483647})) {
      return true;
    } else {
      const auto ins = al_get(def_m, vn);
      if (al_is_null(ins)) {
        return nullptr;
      } else {
        const auto iop = al_str(xa_air_inst_op(ins));
        const auto ias = xa_air_inst_args(ins);
        if (al_equal(iop, "h.const") &&
          al_is_pair(ias) &&
          al_eq(xa_air_v_op_tag(al_head(ias)), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_head(ias)))) &&
          (xa_air_v_op_arg1(al_head(ias)) >= int64_t{-2147483648}) &&
          (xa_air_v_op_arg1(al_head(ias)) <= int64_t{2147483647})) {
          return true;
        } else if (al_equal(iop, "l.fix.word") &&
          al_is_pair(ias) &&
          al_eq(xa_air_v_op_tag(al_head(ias)), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_head(ias)))) &&
          ((xa_air_v_op_arg1(al_head(ias)) & int64_t{7}) == int64_t{0}) &&
          (al_div(xa_air_v_op_arg1(al_head(ias)), int64_t{8}) >= int64_t{-2147483648}) &&
          (al_div(xa_air_v_op_arg1(al_head(ias)), int64_t{8}) <= int64_t{2147483647})) {
          return true;
        } else if (al_equal(iop, "l.fix.word") &&
          al_is_pair(ias) &&
          al_eq(xa_air_v_op_tag(al_head(ias)), al_sym("var"))) {
          const auto sins = al_get(def_m, xa_air_v_op_arg1(al_head(ias)));
          const auto sas = al_if(((!al_is_null(sins)) && al_equal(al_str(xa_air_inst_op(sins)), "l.shl")), [&]() { return xa_air_inst_args(sins); }, [&]() { return nullptr; });
          const auto xins = [&]() -> AlVal {
            if ((xa_list_len(sas) == int64_t{2}) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, sas)), al_sym("var")) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, sas)), al_sym("imm-i")) &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, sas)), int64_t{3})) {
              return al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, sas)));
            } else {
              return nullptr;
            }
          }();
          return al_and(
            (!al_is_null(xins)),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_str(xa_air_inst_op(xins)), "l.sext"),
                [&]() -> AlVal {
                  return al_and(
                    (xa_list_len(xa_air_inst_args(xins)) == int64_t{2}),
                    [&]() -> AlVal {
                      return al_and(
                        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(xins))), al_sym("var")),
                        [&]() -> AlVal {
                          return [&]() -> AlVal {
                            const auto st = al_str(xa_air_v_val_type(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(xins))), vt));
                            return (al_equal(st, "i32") || al_equal(st, "i16") || al_equal(st, "i8"));
                          }();
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        } else {
          return nullptr;
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3i32_all_eds_ok(auto eds, auto pnm, auto def_m, auto vt) {
  if (al_is_null(eds)) {
    return true;
  } else if (al_truthy(xa_air_r3i32_op_ok_p(al_tail(al_head(eds)), pnm, def_m, vt))) {
    return xa_air_r3i32_all_eds_ok(al_tail(eds), pnm, def_m, vt);
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r3i32_rw_params(auto ps, int64_t pos, auto hname, std::vector<AlVal> blocks, auto def_m, auto vt, auto acc, auto chg) {
  if (al_is_null(ps)) {
    return al_cons(al_reverse(acc), chg);
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto pt = al_str(xa_air_v_param_type(p));
    const auto fs = xa_air_v_param_facts(p);
    const auto need = al_and(
      al_equal(pt, "val"),
      [&]() -> AlVal {
        return al_and(
          xa_air_v_has_fact_p(fs, "fix"),
          [&]() -> AlVal {
            return al_is_null(xa_air_opt_bw_range_fact(fs));
          }
        );
      }
    );
    const auto eds = al_if(al_truthy(need), [&]() { return xa_air_uiv_in_edges(blocks, int64_t{0}, al_len(blocks), hname, pos, nullptr); }, [&]() { return nullptr; });
    const auto ok = al_and(
      need,
      [&]() -> AlVal {
        return al_and(
          al_is_pair(eds),
          [&]() -> AlVal {
            return xa_air_r3i32_all_eds_ok(eds, pn, def_m, vt);
          }
        );
      }
    );
    const auto np = [&]() -> AlVal {
      if (al_truthy(ok)) {
        return al_list(
          pn,
          xa_air_v_param_type(p),
          al_cons(al_list("range", int64_t{-2147483648}, int64_t{2147483647}), fs)
        );
      } else {
        return p;
      }
    }();
    return xa_air_r3i32_rw_params(
      al_tail(ps),
      al_fx_add(pos, int64_t{1}),
      hname,
      blocks,
      def_m,
      vt,
      al_cons(np, acc),
      al_or(chg, [&]() -> AlVal { return ok; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3i32_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto inst_tgts, auto def_m, auto vt, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(xa_air_list_to_vec(al_reverse(acc)), chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto at = xa_air_blk_attrs(blk);
    const auto bn = al_str(xa_air_blk_name(blk));
    if ((b > int64_t{0}) &&
      al_truthy(xa_air_v_has_attr_p(at, "loop-header")) &&
      (!(al_truthy(xa_air_v_has_attr_p(at, "handler")))) &&
      (!(al_has(inst_tgts, bn))) &&
      al_is_pair(xa_air_blk_params(blk))) {
      const auto pr = xa_air_r3i32_rw_params(
        xa_air_blk_params(blk),
        int64_t{0},
        bn,
        blocks,
        def_m,
        vt,
        nullptr,
        nullptr
      );
      const auto nbk = [&]() -> AlVal {
        if (al_truthy(al_tail(pr))) {
          return xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            al_head(pr),
            xa_air_blk_insts(blk),
            xa_air_blk_term(blk),
            at
          );
        } else {
          return blk;
        }
      }();
      return xa_air_r3i32_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        inst_tgts,
        def_m,
        vt,
        al_cons(nbk, acc),
        al_or(chg, [&]() -> AlVal { return al_tail(pr); })
      );
    } else {
      return xa_air_r3i32_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        inst_tgts,
        def_m,
        vt,
        al_cons(blk, acc),
        chg
      );
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r3_fix_i32_param_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    if (nb < int64_t{2}) {
      return fn;
    } else {
      const auto vt = xa_air_fn_valtbl(fn);
      const auto it = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
      const auto def_m = al_nth(int64_t{0}, xa_air_r1_scan_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
      const auto r = xa_air_r3i32_blks(blocks, int64_t{0}, nb, it, def_m, vt, nullptr, nullptr);
      if (al_truthy(al_tail(r))) {
        return xa_air_opt_rebuild_fn(fn, al_head(r));
      } else {
        return fn;
      }
    }
  }
}

/// Relocated from `xa_comp_rec_ty` to keep it < 3000 LOC.
[[nodiscard]] AlVal xa_air_r1_shl_imm_add_p(auto op, auto as, auto ctx) {
  return al_and(
    (al_equal(op, "l.add") || al_equal(op, "l.sub")),
    [&]() -> AlVal {
      return al_and(
        (xa_list_len(as) == int64_t{2}),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto a0 = al_nth(int64_t{0}, as);
            const auto a1 = al_nth(int64_t{1}, as);
            const auto swp = (al_equal(op, "l.add") &&
              al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
              al_eq(xa_air_v_op_tag(a1), al_sym("var")));
            const auto vo = al_if(al_truthy(swp), [&]() { return a1; }, [&]() { return a0; });
            const auto io = al_if(al_truthy(swp), [&]() { return a0; }, [&]() { return a1; });
            return al_and(
              al_eq(xa_air_v_op_tag(vo), al_sym("var")),
              [&]() -> AlVal {
                return al_and(
                  al_eq(xa_air_v_op_tag(io), al_sym("imm-i")),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_s3_fixnum_p(xa_air_v_op_arg1(io)),
                      [&]() -> AlVal {
                        return al_and(
                          ((xa_air_v_op_arg1(io) & int64_t{7}) == int64_t{0}),
                          [&]() -> AlVal {
                            return [&]() -> AlVal {
                              const auto di = al_get(al_at_c<0>(ctx), xa_air_v_op_arg1(vo));
                              return al_and(
                                (!al_is_null(di)),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_equal(al_str(xa_air_inst_op(di)), "l.shl"),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (xa_list_len(xa_air_inst_args(di)) == int64_t{2}),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(di))), al_sym("var")),
                                            [&]() -> AlVal {
                                              return al_and(
                                                al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(di))), al_sym("imm-i")),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(di)))),
                                                    [&]() -> AlVal {
                                                      return [&]() -> AlVal {
                                                        const auto s = xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(di)));
                                                        const auto wx = xa_air_r1_op_sw(al_nth(int64_t{0}, xa_air_inst_args(di)), al_at_c<1>(ctx));
                                                        return ((s >= int64_t{3}) && (s <= int64_t{12}) && (al_fx_add(wx, s) <= int64_t{62}));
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
                            }();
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

/// Recursively mark any `imm-sym` (including inside `blk-ref` args and `sw-arm` targets) as address-taken.
// local
[[nodiscard]] AlVal xa_air_r3ip32_collect_ops(auto ops, [[maybe_unused]] auto fnm, auto bad_m) {
  return xa_air_r3lp_mark_syms(ops, bad_m);
}

// local
[[nodiscard]] AlVal xa_air_r3ip32_scan_insts(std::vector<AlVal> iv, int64_t i, int64_t n, auto def_m, auto vt, auto calls_m, auto bad_m) {
  if (i >= n) {
    return al_cons(calls_m, bad_m);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if ((al_equal(op, "call") || al_equal(op, "call.u")) &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym"))) {
      const auto cnm = al_str(xa_air_v_op_arg1(al_head(as)));
      const auto b1 = xa_air_r3ip32_collect_ops(al_tail(as), cnm, bad_m);
      const auto c1 = al_put(calls_m, cnm, al_cons(al_list(al_tail(as), def_m, vt), al_get(calls_m, cnm)));
      return xa_air_r3ip32_scan_insts(iv, al_fx_add(i, int64_t{1}), n, def_m, vt, c1, b1);
    } else {
      return xa_air_r3ip32_scan_insts(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        def_m,
        vt,
        calls_m,
        xa_air_r3ip32_collect_ops(as, "", bad_m)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ip32_scan_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto def_m, auto vt, auto calls_m, auto bad_m) {
  if (b >= nb) {
    return al_cons(calls_m, bad_m);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto r1 = xa_air_r3ip32_scan_insts(iv, int64_t{0}, al_len(iv), def_m, vt, calls_m, bad_m);
    const auto cm1 = al_head(r1);
    const auto bm1 = al_tail(r1);
    if (al_is_null(tm)) {
      return xa_air_r3ip32_scan_blks(blocks, al_fx_add(b, int64_t{1}), nb, def_m, vt, cm1, bm1);
    } else {
      const auto top = al_str(xa_air_term_op(tm));
      const auto tas = xa_air_term_args(tm);
      if ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
        al_is_pair(tas) &&
        al_eq(xa_air_v_op_tag(al_head(tas)), al_sym("imm-sym"))) {
        const auto cnm = al_str(xa_air_v_op_arg1(al_head(tas)));
        const auto bm2 = xa_air_r3ip32_collect_ops(al_tail(tas), cnm, bm1);
        const auto cm2 = al_put(cm1, cnm, al_cons(al_list(al_tail(tas), def_m, vt), al_get(cm1, cnm)));
        return xa_air_r3ip32_scan_blks(blocks, al_fx_add(b, int64_t{1}), nb, def_m, vt, cm2, bm2);
      } else {
        return xa_air_r3ip32_scan_blks(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          def_m,
          vt,
          cm1,
          xa_air_r3ip32_collect_ops(tas, "", bm1)
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ip32_scan_fns(auto fns, auto dead_m, auto calls_m, auto bad_m) {
  if (al_is_null(fns)) {
    return al_cons(calls_m, bad_m);
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    if (al_has(dead_m, nm)) {
      return xa_air_r3ip32_scan_fns(al_tail(fns), dead_m, calls_m, bad_m);
    } else {
      const auto blocks = xa_air_fn_blocks(fn);
      const auto nb = al_len(blocks);
      const auto def_m = al_nth(int64_t{0}, xa_air_r1_scan_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
      const auto r = xa_air_r3ip32_scan_blks(
        blocks,
        int64_t{0},
        nb,
        def_m,
        xa_air_fn_valtbl(fn),
        calls_m,
        bad_m
      );
      return xa_air_r3ip32_scan_fns(al_tail(fns), dead_m, al_head(r), al_tail(r));
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ip32_sites_ok(auto sites, int64_t pos, int64_t np) {
  if (al_is_null(sites)) {
    return true;
  } else {
    const auto s = al_head(sites);
    const auto cargs = al_nth(int64_t{0}, s);
    if ((xa_list_len(cargs) == np) &&
      al_truthy(xa_air_r3i32_op_ok_p(
        al_nth(pos, cargs),
        "",
        al_nth(int64_t{1}, s),
        al_nth(int64_t{2}, s)
      ))) {
      return xa_air_r3ip32_sites_ok(al_tail(sites), pos, np);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ip32_rw_ps(auto ps, int64_t pos, int64_t np, auto b0name, std::vector<AlVal> blocks, auto sites, auto def_m, auto vt, auto acc, auto chg) {
  if (al_is_null(ps)) {
    return al_cons(al_reverse(acc), chg);
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto pt = al_str(xa_air_v_param_type(p));
    const auto fs = xa_air_v_param_facts(p);
    const auto need = al_and(
      al_equal(pt, "val"),
      [&]() -> AlVal {
        return al_and(
          xa_air_v_has_fact_p(fs, "fix"),
          [&]() -> AlVal {
            return al_is_null(xa_air_opt_bw_range_fact(fs));
          }
        );
      }
    );
    const auto eds = al_if(al_truthy(need), [&]() { return xa_air_uiv_in_edges(blocks, int64_t{0}, al_len(blocks), b0name, pos, nullptr); }, [&]() { return nullptr; });
    const auto ok = al_and(
      need,
      [&]() -> AlVal {
        return al_and(
          xa_air_r3ip32_sites_ok(sites, pos, np),
          [&]() -> AlVal {
            return al_or(
              al_is_null(eds),
              [&]() -> AlVal {
                return xa_air_r3i32_all_eds_ok(eds, pn, def_m, vt);
              }
            );
          }
        );
      }
    );
    const auto np1 = [&]() -> AlVal {
      if (al_truthy(ok)) {
        return al_list(
          pn,
          xa_air_v_param_type(p),
          al_cons(al_list("range", int64_t{-2147483648}, int64_t{2147483647}), fs)
        );
      } else {
        return p;
      }
    }();
    return xa_air_r3ip32_rw_ps(
      al_tail(ps),
      al_fx_add(pos, int64_t{1}),
      np,
      b0name,
      blocks,
      sites,
      def_m,
      vt,
      al_cons(np1, acc),
      al_or(chg, [&]() -> AlVal { return ok; })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ip32_apply_fns(auto fns, auto ptw_m, auto calls_m, auto bad_m, auto acc, auto chg) {
  if (al_is_null(fns)) {
    return al_cons(al_reverse(acc), chg);
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    const auto at = xa_air_fn_attrs(fn);
    const auto sites = al_get(calls_m, nm);
    const auto ok0 = al_and(
      al_has(ptw_m, nm),
      [&]() -> AlVal {
        return al_and(
          xa_air_opt_loop_enabled_p(fn),
          [&]() -> AlVal {
            return (al_is_pair(sites) &&
              (!(al_has(bad_m, nm))) &&
              (!(al_truthy(xa_air_v_has_attr_p(at, "entry")))) &&
              (!(al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))) &&
              (!(al_truthy(xa_air_v_has_attr_p(at, "wproof-body")))));
          }
        );
      }
    );
    const auto nfn = [&]() -> AlVal {
      if (!al_truthy(ok0)) {
        return fn;
      } else {
        const auto blocks = xa_air_fn_blocks(fn);
        const auto nb = al_len(blocks);
        if (nb < int64_t{1}) {
          return fn;
        } else {
          const auto b0 = al_at_c<0>(blocks);
          const auto fps = xa_air_fn_params(fn);
          const auto bps = xa_air_blk_params(b0);
          if (!(xa_list_len(fps) == xa_list_len(bps))) {
            return fn;
          } else {
            const auto def_m = al_nth(int64_t{0}, xa_air_r1_scan_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
            const auto pr = xa_air_r3ip32_rw_ps(
              bps,
              int64_t{0},
              xa_list_len(bps),
              al_str(xa_air_blk_name(b0)),
              blocks,
              sites,
              def_m,
              xa_air_fn_valtbl(fn),
              nullptr,
              nullptr
            );
            if (!al_truthy(al_tail(pr))) {
              return fn;
            } else {
              const auto nb0 = xa_air_mk_blk(
                int64_t{0},
                xa_air_blk_name(b0),
                al_head(pr),
                xa_air_blk_insts(b0),
                xa_air_blk_term(b0),
                xa_air_blk_attrs(b0)
              );
              const auto nblks = xa_air_r2_apply_edits(blocks, int64_t{0}, nb, al_put(AlMap{}, int64_t{0}, nb0), nullptr);
              const auto fn1 = xa_air_mk_fn(
                nm,
                al_head(pr),
                xa_air_fn_rets(fn),
                xa_air_fn_effects(fn),
                xa_air_fn_caps(fn),
                nblks,
                xa_air_fn_valtbl(fn),
                xa_air_fn_valord(fn),
                xa_air_fn_blkidx(fn),
                xa_air_fn_attrs(fn)
              );
              return xa_air_opt_rebuild_fn(fn1, nblks);
            }
          }
        }
      }
    }();
    return xa_air_r3ip32_apply_fns(
      al_tail(fns),
      ptw_m,
      calls_m,
      bad_m,
      al_cons(nfn, acc),
      al_or(chg, [&]() -> AlVal { return (!(al_eq(nfn, fn))); })
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3ip32_rounds(auto fns, auto ptw_m, auto dead_m, int64_t rem) {
  if ((rem <= int64_t{0}) || (al_len(ptw_m) == int64_t{0})) {
    return fns;
  } else {
    const auto sr = xa_air_r3ip32_scan_fns(fns, dead_m, AlMap{}, AlMap{});
    if (al_len(al_head(sr)) == int64_t{0}) {
      return fns;
    } else {
      const auto r = xa_air_r3ip32_apply_fns(fns, ptw_m, al_head(sr), al_tail(sr), nullptr, nullptr);
      if (!al_truthy(al_tail(r))) {
        return fns;
      } else {
        return xa_air_r3ip32_rounds(al_head(r), ptw_m, dead_m, al_fx_sub(rem, int64_t{1}));
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r3_ipa_i32_pwf_fns_data(auto fns, auto mod_data) {
  const auto ptw_m = xa_air_r3_ptw_twins_map(fns);
  const auto dead_m = xa_air_r7m_dead_ptw_map_data(fns, ptw_m, mod_data);
  return xa_air_r3ip32_rounds(fns, ptw_m, dead_m, int64_t{4});
}

[[nodiscard]] AlVal xa_air_opt_r3_ipa_i32_pwf_fns(auto fns) {
  return xa_air_opt_r3_ipa_i32_pwf_fns_data(fns, nullptr);
}

/// R3-W4D: Struct-in-Array Bounds-Check Window Fast-Path Guarding (`(base+k_min) <u (L-span)` ==> `(base+k) <u L` in Z/2^64Z).
// local
[[nodiscard]] AlVal xa_air_r3wg_base_off(auto v, auto def_m) {
  const auto ins = al_get(def_m, v);
  if ((!al_is_null(ins)) && al_equal(al_str(xa_air_inst_op(ins)), "l.add")) {
    const auto as = xa_air_inst_args(ins);
    if ((xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{0}) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{64})) {
      return al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
    } else if ((xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{0}, as)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{0}, as)) >= int64_t{0}) &&
      (xa_air_v_op_arg1(al_nth(int64_t{0}, as)) <= int64_t{64})) {
      return al_cons(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
    } else {
      return al_cons(v, int64_t{0});
    }
  } else {
    return al_cons(v, int64_t{0});
  }
}

/// Scan all `l.ult` sites in `blocks[b..nb)` belonging to `dset` matching `(base, lk)`; returns `(list cnt kmin kmax)`.
// local
[[nodiscard]] AlVal xa_air_r3wg_scan_dom(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto dset, auto base, auto lk, auto def_m, auto len_m, int64_t cnt, int64_t kmin, int64_t kmax) {
  if (b >= nb) {
    return al_list(cnt, kmin, kmax);
  } else if ((!(al_has(dset, b))) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "cold"))) {
    return xa_air_r3wg_scan_dom(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      dset,
      base,
      lk,
      def_m,
      len_m,
      cnt,
      kmin,
      kmax
    );
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto r = xa_air_r3wg_scan_is(iv, int64_t{0}, al_len(iv), base, lk, def_m, len_m, cnt, kmin, kmax);
    return xa_air_r3wg_scan_dom(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      dset,
      base,
      lk,
      def_m,
      len_m,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3wg_scan_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto base, auto lk, auto def_m, auto len_m, int64_t cnt, int64_t kmin, int64_t kmax) {
  if (i >= n) {
    return al_list(cnt, kmin, kmax);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto as = xa_air_inst_args(ins);
    const auto hit = (al_equal(al_str(xa_air_inst_op(ins)), "l.ult") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_r3wc_lim_key(al_nth(int64_t{1}, as), len_m), lk));
    const auto bo = al_if(al_truthy(hit), [&]() { return xa_air_r3wg_base_off(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), def_m); }, [&]() { return nullptr; });
    if (al_truthy(hit) && al_equal(al_head(bo), base)) {
      const auto k = al_tail(bo);
      return xa_air_r3wg_scan_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        base,
        lk,
        def_m,
        len_m,
        al_fx_add(cnt, int64_t{1}),
        al_if(((cnt == int64_t{0}) || (k < kmin)), [&]() { return k; }, [&]() { return kmin; }),
        al_if(((cnt == int64_t{0}) || (k > kmax)), [&]() { return k; }, [&]() { return kmax; })
      );
    } else {
      return xa_air_r3wg_scan_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        base,
        lk,
        def_m,
        len_m,
        cnt,
        kmin,
        kmax
      );
    }
  }
}

/// Collect `dset` (all blocks dominated by `b0`) and verify no handler/inst-tgts inside `dset` and <= 900 blocks.
/// Inner `loop-header`s strictly dominated by `b0` have all their back-edges inside `dset` and rename cleanly in `bset-n`.
// local
[[nodiscard]] AlVal xa_air_r3wg_dom_set(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t b0, auto idom, auto inst_tgts, auto acc, int64_t n) {
  if (n > int64_t{1500}) {
    return nullptr;
  } else if (b >= nb) {
    return al_cons(acc, n);
  } else if (!(al_truthy(xa_air_r1_dom_p(b0, b, idom, nb)))) {
    return xa_air_r3wg_dom_set(blocks, al_fx_add(b, int64_t{1}), nb, b0, idom, inst_tgts, acc, n);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto at = xa_air_blk_attrs(blk);
    if (al_truthy(xa_air_v_has_attr_p(at, "handler")) ||
      al_has(inst_tgts, al_str(xa_air_blk_name(blk)))) {
      return nullptr;
    } else {
      return xa_air_r3wg_dom_set(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        b0,
        idom,
        inst_tgts,
        al_put(acc, b, true),
        al_fx_add(n, int64_t{1})
      );
    }
  }
}

/// Collect all SSA defs & block names in `bids`, excluding `b0`'s prefix `0..split-idx-1` and `b0`'s params.
// local
[[nodiscard]] AlVal xa_air_r3wg_dset(auto bids, int64_t b0, int64_t sp, auto blocks, auto dset, auto bset_n) {
  if (al_is_null(bids)) {
    return al_cons(dset, bset_n);
  } else {
    const auto b = al_head(bids);
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto d1 = [&]() -> AlVal {
      if (b == b0) {
        return xa_air_opt_loop_dset_insts(iv, sp, al_len(iv), dset);
      } else {
        return xa_air_opt_loop_dset(
          xa_air_blk_params(blk),
          xa_air_opt_loop_dset_insts(iv, int64_t{0}, al_len(iv), dset)
        );
      }
    }();
    return xa_air_r3wg_dset(
      al_tail(bids),
      b0,
      sp,
      blocks,
      d1,
      al_put(bset_n, al_str(xa_air_blk_name(blk)), true)
    );
  }
}

/// Find first `l.ult` in `b0` on `(base, lim)` where `base` & `lim` are defined strictly before `idx` (or in strict dominator of `b0`).
// local
[[nodiscard]] AlVal xa_air_r3wg_b0_ult(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b0, auto dpos_m, auto idom, int64_t nb, auto def_m, auto len_m) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto as = xa_air_inst_args(ins);
    const auto ok = (al_equal(al_str(xa_air_inst_op(ins)), "l.ult") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")));
    const auto lk = al_if(al_truthy(ok), [&]() { return xa_air_r3wc_lim_key(al_nth(int64_t{1}, as), len_m); }, [&]() { return nullptr; });
    if (al_is_null(lk)) {
      return xa_air_r3wg_b0_ult(iv, al_fx_add(i, int64_t{1}), n, b0, dpos_m, idom, nb, def_m, len_m);
    } else {
      const auto bo = xa_air_r3wg_base_off(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), def_m);
      const auto base = al_head(bo);
      const auto lim = al_nth(int64_t{1}, as);
      const auto bp = al_get(dpos_m, base);
      const auto b_avail = al_or(
        al_is_null(bp),
        [&]() -> AlVal {
          return al_or(
            ((al_head(bp) == b0) && (al_tail(bp) < i)),
            [&]() -> AlVal {
              return al_and(
                (!(al_head(bp) == b0)),
                [&]() -> AlVal {
                  return xa_air_r1_dom_p(al_head(bp), b0, idom, nb);
                }
              );
            }
          );
        }
      );
      const auto lp = al_if(al_eq(xa_air_v_op_tag(lim), al_sym("var")), [&]() { return al_get(dpos_m, xa_air_v_op_arg1(lim)); }, [&]() { return nullptr; });
      const auto l_avail = al_or(
        (!(al_eq(xa_air_v_op_tag(lim), al_sym("var")))),
        [&]() -> AlVal {
          return al_or(
            al_is_null(lp),
            [&]() -> AlVal {
              return al_or(
                ((al_head(lp) == b0) && (al_tail(lp) < i)),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_head(lp) == b0)),
                    [&]() -> AlVal {
                      return xa_air_r1_dom_p(al_head(lp), b0, idom, nb);
                    }
                  );
                }
              );
            }
          );
        }
      );
      if (al_truthy(b_avail) && al_truthy(l_avail)) {
        const auto b_dom = al_or(
          al_is_null(bp),
          [&]() -> AlVal {
            return al_and(
              (!(al_head(bp) == b0)),
              [&]() -> AlVal {
                return xa_air_r1_dom_p(al_head(bp), b0, idom, nb);
              }
            );
          }
        );
        const auto l_dom = al_or(
          (!(al_eq(xa_air_v_op_tag(lim), al_sym("var")))),
          [&]() -> AlVal {
            return al_or(
              al_is_null(lp),
              [&]() -> AlVal {
                return al_and(
                  (!(al_head(lp) == b0)),
                  [&]() -> AlVal {
                    return xa_air_r1_dom_p(al_head(lp), b0, idom, nb);
                  }
                );
              }
            );
          }
        );
        const auto pfx = xa_air_opt_licm_sink_pfx(iv, int64_t{0}, n);
        return al_list(
          al_if((al_truthy(b_dom) && al_truthy(l_dom)), [&]() { return pfx; }, [&]() { return i; }),
          base,
          lim,
          lk
        );
      } else {
        return xa_air_r3wg_b0_ult(iv, al_fx_add(i, int64_t{1}), n, b0, dpos_m, idom, nb, def_m, len_m);
      }
    }
  }
}

/// Find best candidate `(list b0 sp base lim lk kmin kmax dset cnt)` in RPO order (`cnt >= 3`, or `cnt >= 2` for const `L` / `span <= 8`).
// local
[[nodiscard]] AlVal xa_air_r3wg_pick(auto rpo, auto fn, auto blocks, auto idom, auto inst_tgts, auto dpos_m, auto def_m, auto len_m, auto best) {
  if (al_is_null(rpo)) {
    return best;
  } else {
    const auto b0 = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b0);
    const auto at = xa_air_blk_attrs(blk);
    const auto nb = al_len(blocks);
    if ((b0 == int64_t{0}) ||
      al_truthy(xa_air_v_has_attr_p(at, "loop-header")) ||
      al_truthy(xa_air_v_has_attr_p(at, "handler")) ||
      al_truthy(xa_air_v_has_attr_p(at, "cold")) ||
      al_truthy(xa_air_v_has_attr_p(at, "r3wg-done")) ||
      al_has(inst_tgts, al_str(xa_air_blk_name(blk)))) {
      return xa_air_r3wg_pick(al_tail(rpo), fn, blocks, idom, inst_tgts, dpos_m, def_m, len_m, best);
    } else {
      const auto iv = xa_air_blk_insts(blk);
      const auto u = xa_air_r3wg_b0_ult(iv, int64_t{0}, al_len(iv), b0, dpos_m, idom, nb, def_m, len_m);
      if (al_is_null(u)) {
        return xa_air_r3wg_pick(al_tail(rpo), fn, blocks, idom, inst_tgts, dpos_m, def_m, len_m, best);
      } else {
        const auto sp = al_nth(int64_t{0}, u);
        const auto base = al_nth(int64_t{1}, u);
        const auto lim = al_nth(int64_t{2}, u);
        const auto lk = al_nth(int64_t{3}, u);
        const auto dsr = xa_air_r3wg_dom_set(
          al_narrow<std::vector<AlVal>>(blocks),
          int64_t{0},
          nb,
          b0,
          idom,
          inst_tgts,
          AlMap{},
          int64_t{0}
        );
        const auto sc = [&]() -> AlVal {
          if (al_is_null(dsr)) {
            return nullptr;
          } else {
            return xa_air_r3wg_scan_dom(
              al_narrow<std::vector<AlVal>>(blocks),
              int64_t{0},
              nb,
              al_head(dsr),
              base,
              lk,
              def_m,
              len_m,
              int64_t{0},
              int64_t{0},
              int64_t{0}
            );
          }
        }();
        const auto cnt = al_if(al_is_null(sc), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{0}, sc); });
        const auto kmin = al_if(al_is_null(sc), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{1}, sc); });
        const auto kmax = al_if(al_is_null(sc), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{2}, sc); });
        const auto span = al_fx_sub(kmax, kmin);
        const auto lim_ok = ((!(al_eq(xa_air_v_op_tag(lim), al_sym("imm-i")))) || (xa_air_v_op_arg1(lim) > span));
        const auto min_cnt = [&]() -> AlVal {
          if ((!al_is_null(dsr)) && (al_tail(dsr) > int64_t{400})) {
            return int64_t{8};
          } else if ((!al_is_null(dsr)) && (al_tail(dsr) > int64_t{120})) {
            return int64_t{4};
          } else {
            return int64_t{3};
          }
        }();
        const auto db = al_if((al_truthy(lim_ok) && (cnt >= min_cnt) && (span <= int64_t{32})), [&]() { return xa_air_r3wg_dset(al_map_keys(al_head(dsr)), b0, sp, blocks, AlMap{}, AlMap{}); }, [&]() { return nullptr; });
        const auto ok = al_and(
          (!al_is_null(db)),
          [&]() -> AlVal {
            return al_and(
              xa_air_r2u_no_esc(blocks, int64_t{0}, nb, al_head(dsr), al_head(db)),
              [&]() -> AlVal {
                return xa_air_r2u_facts_clean_p(fn, blocks, al_head(db));
              }
            );
          }
        );
        const auto nbest = al_if((al_truthy(ok) && (al_is_null(best) || (cnt > al_nth(int64_t{8}, best)))), [&]() { return al_list(b0, sp, base, lim, lk, kmin, kmax, al_head(dsr), cnt, al_head(db), al_tail(db)); }, [&]() { return best; });
        return xa_air_r3wg_pick(al_tail(rpo), fn, blocks, idom, inst_tgts, dpos_m, def_m, len_m, nbest);
      }
    }
  }
}

/// Rewrite instructions in a cloned fast block: fold any `(l.ult (base + k) L)` with `kmin <= k <= kmax` to `(l.eq 0 0)`!
// local
[[nodiscard]] AlVal xa_air_r3wg_fold_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto base, auto lk, int64_t kmin, int64_t kmax, auto def_m, auto len_m, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto hit = (al_equal(al_str(xa_air_inst_op(ins)), "l.ult") &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_r3wc_lim_key(al_nth(int64_t{1}, as), len_m), lk));
    const auto bo = al_if(al_truthy(hit), [&]() { return xa_air_r3wg_base_off(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), def_m); }, [&]() { return nullptr; });
    const auto fold = al_and(
      hit,
      [&]() -> AlVal {
        return (al_equal(al_head(bo), base) && (al_tail(bo) >= kmin) && (al_tail(bo) <= kmax));
      }
    );
    const auto nins = [&]() -> AlVal {
      if (al_truthy(fold)) {
        return xa_air_mk_inst(
          ds,
          "l.eq",
          al_list(al_list(al_sym("imm-i"), int64_t{0}), al_list(al_sym("imm-i"), int64_t{0})),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
      } else {
        return ins;
      }
    }();
    return xa_air_r3wg_fold_is(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      base,
      lk,
      kmin,
      kmax,
      def_m,
      len_m,
      al_cons(nins, acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3wg_clone_blks(auto bids, int64_t b0, int64_t sp, auto blocks, auto vren, auto bset_n, auto sfx, auto base, auto lk, int64_t kmin, int64_t kmax, auto def_m, auto len_m, auto acc) {
  if (al_is_null(bids)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(bids);
    const auto blk = al_vec_ref(blocks, b);
    const auto iv0 = xa_air_blk_insts(blk);
    const auto iv1 = al_if((b == b0), [&]() { return xa_air_r1_vec_slice(iv0, sp, al_len(iv0), nullptr); }, [&]() { return iv0; });
    const auto iv2 = xa_air_r3wg_fold_is(
      iv1,
      int64_t{0},
      al_len(iv1),
      base,
      lk,
      kmin,
      kmax,
      def_m,
      len_m,
      nullptr
    );
    const auto nis = xa_air_r2u_ren_insts(iv2, int64_t{0}, al_len(iv2), vren, bset_n, "", "", sfx, nullptr);
    const auto nps = al_if((b == b0), [&]() { return nullptr; }, [&]() { return xa_air_r2u_ren_dsts(xa_air_blk_params(blk), vren, nullptr); });
    const auto tm = xa_air_blk_term(blk);
    const auto ntm = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return nullptr;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(tm),
          xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, bset_n, "", "", sfx, nullptr),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      }
    }();
    const auto nat = al_if((b == b0), [&]() { return al_cons("r3wg-done", xa_air_blk_attrs(blk)); }, [&]() { return xa_air_blk_attrs(blk); });
    return xa_air_r3wg_clone_blks(
      al_tail(bids),
      b0,
      sp,
      blocks,
      vren,
      bset_n,
      sfx,
      base,
      lk,
      kmin,
      kmax,
      def_m,
      len_m,
      al_cons(xa_air_mk_blk(
        int64_t{-1},
        al_cat(al_str(xa_air_blk_name(blk)), sfx),
        nps,
        nis,
        ntm,
        nat
      ), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3wg_mark_cold(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t b0, int64_t hb, auto h_is, auto dset, auto nb0, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto nblk = [&]() -> AlVal {
      if (b == b0) {
        return nb0;
      } else if (b == hb) {
        const auto iv = xa_air_blk_insts(blk);
        return xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          xa_air_opt_licm_vec_append(iv, int64_t{0}, al_len(iv), h_is, nullptr),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        );
      } else if (al_has(dset, b)) {
        const auto at = xa_air_blk_attrs(blk);
        return xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          xa_air_blk_insts(blk),
          xa_air_blk_term(blk),
          al_if(al_truthy(xa_air_v_has_attr_p(at, "cold")), [&]() { return at; }, [&]() { return al_cons("cold", at); })
        );
      } else {
        return blk;
      }
    }();
    return xa_air_r3wg_mark_cold(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      b0,
      hb,
      h_is,
      dset,
      nb0,
      al_cons(nblk, acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r3wg_once(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto at = xa_air_fn_attrs(fn);
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    al_truthy(xa_air_v_has_attr_p(at, "opt-size")) ||
    al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) ||
    (nb < int64_t{6}) ||
    (nb > int64_t{2400}) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb))) {
    return fn;
  } else {
    const auto bi = xa_air_fn_blkidx(fn);
    const auto vt = xa_air_fn_valtbl(fn);
    const auto pri = xa_air_opt_blks_pri(blocks, bi);
    const auto rpo = al_nth(int64_t{1}, pri);
    const auto idom = al_nth(int64_t{2}, pri);
    if (!(xa_list_len(rpo) == nb)) {
      return fn;
    } else {
      const auto it = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
      const auto sc = xa_air_r1_scan_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{});
      const auto len_m = xa_air_bp_objlen_def_blk(blocks, int64_t{0}, nb, vt, AlMap{});
      const auto hit = xa_air_r3wg_pick(
        rpo,
        fn,
        blocks,
        idom,
        it,
        al_nth(int64_t{1}, sc),
        al_nth(int64_t{0}, sc),
        len_m,
        nullptr
      );
      if (al_is_null(hit)) {
        return fn;
      } else {
        const auto b0 = al_nth(int64_t{0}, hit);
        const auto sp = al_nth(int64_t{1}, hit);
        const auto base = al_nth(int64_t{2}, hit);
        const auto lim = al_nth(int64_t{3}, hit);
        const auto lk = al_nth(int64_t{4}, hit);
        const auto kmin = al_nth(int64_t{5}, hit);
        const auto kmax = al_nth(int64_t{6}, hit);
        const auto dset = al_nth(int64_t{7}, hit);
        const auto defset = al_nth(int64_t{9}, hit);
        const auto bset_n = al_nth(int64_t{10}, hit);
        const auto span = al_fx_sub(kmax, kmin);
        const auto blk0 = al_vec_ref(blocks, b0);
        const auto b0nm = al_str(xa_air_blk_name(blk0));
        const auto iv0 = xa_air_blk_insts(blk0);
        const auto snm = xa_air_opt_loop_fresh_blk(al_cat(b0nm, "_wgs"), "", b0, bi, AlMap{});
        const auto anm = xa_air_opt_loop_fresh_blk("_wg_a", "", b0, vt, AlMap{});
        const auto gnm = xa_air_opt_loop_fresh_blk("_wg_g", "", b0, vt, al_put(AlMap{}, anm, true));
        const auto dnm = xa_air_opt_loop_fresh_blk(
          "_wg_d",
          "",
          b0,
          vt,
          al_put(al_put(AlMap{}, anm, true), gnm, true)
        );
        const auto lnm = xa_air_opt_loop_fresh_blk(
          "_wg_l",
          "",
          b0,
          vt,
          al_put(al_put(al_put(AlMap{}, anm, true), gnm, true), dnm, true)
        );
        const auto cnm = xa_air_opt_loop_fresh_blk(
          "_wg_c",
          "",
          b0,
          vt,
          al_put(al_put(al_put(al_put(AlMap{}, anm, true), gnm, true), dnm, true), lnm, true)
        );
        const auto vt1 = al_put(al_put(al_put(al_put(al_put(vt, anm, true), gnm, true), dnm, true), lnm, true), cnm, true);
        const auto bi1 = al_put(bi, snm, true);
        const auto sfx = xa_air_r2_pick_sfx(
          "_wgf",
          al_map_keys(defset),
          al_map_keys(bset_n),
          vt1,
          bi1,
          int64_t{0}
        );
        const auto vren = xa_air_r2u_build_vren(al_map_keys(defset), sfx, AlMap{});
        const auto fnm = al_cat(b0nm, sfx);
        const auto a_op = al_if((kmin == int64_t{0}), [&]() { return al_list(al_sym("var"), base); }, [&]() { return al_list(al_sym("var"), anm); });
        const auto a_is = [&]() -> AlVal {
          if (kmin == int64_t{0}) {
            return nullptr;
          } else {
            return al_list(
              xa_air_mk_inst(
                al_list(al_list(anm, "i64")),
                "l.add",
                al_list(al_list(al_sym("var"), base), al_list(al_sym("imm-i"), kmin)),
                nullptr,
                nullptr,
                nullptr
              )
            );
          }
        }();
        const auto is_imm = al_eq(xa_air_v_op_tag(lim), al_sym("imm-i"));
        const auto l_op = [&]() -> AlVal {
          if (al_truthy(is_imm)) {
            return al_list(
              al_sym("imm-i"),
              al_if((xa_air_v_op_arg1(lim) >= span), [&]() { return al_fx_sub(xa_air_v_op_arg1(lim), span); }, [&]() { return int64_t{0}; })
            );
          } else if (span == int64_t{0}) {
            return lim;
          } else {
            return al_list(al_sym("var"), lnm);
          }
        }();
        const auto l_is = [&]() -> AlVal {
          if (al_truthy(is_imm) || (span == int64_t{0})) {
            return nullptr;
          } else {
            return al_list(
              xa_air_mk_inst(
                al_list(al_list(gnm, "b1")),
                "l.uge",
                al_list(lim, al_list(al_sym("imm-i"), span)),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                al_list(al_list(dnm, "i64")),
                "l.sub",
                al_list(lim, al_list(al_sym("imm-i"), span)),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                al_list(al_list(lnm, "i64")),
                "l.select",
                al_list(
                  al_list(al_sym("var"), gnm),
                  al_list(al_sym("var"), dnm),
                  al_list(al_sym("imm-i"), int64_t{0})
                ),
                nullptr,
                nullptr,
                nullptr
              )
            );
          }
        }();
        const auto lp = al_if(((!al_list_empty(l_is)) && al_eq(xa_air_v_op_tag(lim), al_sym("var"))), [&]() { return al_get(al_nth(int64_t{1}, sc), xa_air_v_op_arg1(lim)); }, [&]() { return nullptr; });
        const auto hb = [&]() -> AlVal {
          if ((!al_is_null(lp)) &&
            (!(al_head(lp) == b0)) &&
            (!(al_has(dset, al_head(lp)))) &&
            al_truthy(xa_air_r1_dom_p(al_head(lp), b0, idom, nb))) {
            return al_head(lp);
          } else {
            return int64_t{-1};
          }
        }();
        const auto b0_lis = al_if((hb >= int64_t{0}), [&]() { return nullptr; }, [&]() { return l_is; });
        const auto c_is = al_list(
          xa_air_mk_inst(
            al_list(al_list(cnm, "b1")),
            "l.ult",
            al_list(a_op, l_op),
            nullptr,
            nullptr,
            nullptr
          )
        );
        const auto pre_is = al_reverse(xa_air_opt_gvn_prefix(iv0, int64_t{0}, sp, nullptr));
        const auto nb0 = xa_air_mk_blk(
          b0,
          xa_air_blk_name(blk0),
          xa_air_blk_params(blk0),
          xa_air_list_to_vec(xa_append_fast(pre_is, xa_append_fast(a_is, xa_append_fast(b0_lis, c_is)))),
          xa_air_mk_term(
            "br",
            al_list(
              al_list(al_sym("var"), cnm),
              al_list(al_sym("blk-ref"), fnm, nullptr),
              al_list(al_sym("blk-ref"), snm, nullptr)
            ),
            nullptr,
            nullptr
          ),
          al_cons("r3wg-done", xa_air_blk_attrs(blk0))
        );
        const auto sblk = xa_air_mk_blk(
          int64_t{-1},
          snm,
          nullptr,
          xa_air_r1_vec_slice(iv0, sp, al_len(iv0), nullptr),
          xa_air_blk_term(blk0),
          al_cons("cold", al_cons("r3wg-done", xa_air_blk_attrs(blk0)))
        );
        const auto fblks = xa_air_r3wg_clone_blks(
          al_map_keys(dset),
          b0,
          sp,
          blocks,
          vren,
          bset_n,
          sfx,
          base,
          lk,
          kmin,
          kmax,
          al_nth(int64_t{0}, sc),
          len_m,
          nullptr
        );
        const auto blks1 = xa_air_r3wg_mark_cold(blocks, int64_t{0}, nb, b0, hb, l_is, dset, nb0, nullptr);
        const auto blks2 = xa_air_opt_l_append_blks(blks1, int64_t{0}, nb, al_cons(sblk, fblks), nullptr);
        return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, blks2));
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r3wg_rounds(auto fn, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto f1 = xa_air_r3wg_once(fn);
    if (al_eq(f1, fn)) {
      return fn;
    } else {
      return xa_air_r3wg_rounds(f1, al_fx_sub(rem, int64_t{1}));
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r3_win_guard_fn(auto fn) {
  return xa_air_r3wg_rounds(fn, int64_t{8});
}

/// Multi-latch fixnum unbox, state-split, monotone-IV/arena BCE, and len-sub hoist.
/// Collect `var -> (dom-bid ...)` where dominating `l.ult`/`l.ule` on `len-m` proves `|var| < 2^56`.
// local
[[nodiscard]] AlVal xa_air_r3us_domw(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto bi, auto pc, auto def_m, auto len_m, auto dm) {
  if (b >= nb) {
    return dm;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blocks, b));
    const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto okb = ((!al_is_null(tm)) &&
      al_equal(al_str(xa_air_term_op(tm)), "br") &&
      (xa_list_len(tas) >= int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")));
    const auto ci = al_if(al_truthy(okb), [&]() { return al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, tas))); }, [&]() { return nullptr; });
    const auto cop = al_if(al_is_null(ci), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ci)); });
    const auto cas = al_if((al_equal(cop, "l.ult") || al_equal(cop, "l.ule")), [&]() { return xa_air_inst_args(ci); }, [&]() { return nullptr; });
    const auto ok = ((xa_list_len(cas) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("var")) &&
      al_has(len_m, xa_air_v_op_arg1(al_nth(int64_t{1}, cas))));
    const auto tid = al_if(al_truthy(ok), [&]() { return al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas)))); }, [&]() { return nullptr; });
    const auto xv = al_if(al_truthy(ok), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{0}, cas)); }, [&]() { return ""; });
    const auto tpc = al_if(al_is_null(tid), [&]() { return int64_t{0}; }, [&]() { return al_get(pc, tid); });
    const auto hit = al_and(
      ok,
      [&]() -> AlVal {
        return ((!al_is_null(tid)) &&
          (al_equal(tpc, int64_t{1}) ||
            (al_equal(cop, "l.ult") &&
              al_equal(tpc, int64_t{2}) &&
              (!(al_is_null(xa_air_r3wc_match(b, blocks, bi, pc, def_m, len_m, AlMap{})))))));
      }
    );
    return xa_air_r3us_domw(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      bi,
      pc,
      def_m,
      len_m,
      al_if(al_truthy(hit), [&]() { return al_put(dm, xv, al_cons(tid, al_get(dm, xv))); }, [&]() { return dm; })
    );
  }
}

/// Propagate `dom-w` backward from `l.add/l.sub x (imm-i c)` (`|c| <= 1024`) and `(l.sar (l.add/l.sub b0_fix (l.shl x 3)) 3)` (only when `sw0[x] <= 61`).
// local
[[nodiscard]] AlVal xa_air_r3us_domw_add(auto ks, auto dm0, auto def_m, auto shl_m, auto sw0, auto vt, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto ins = al_get(def_m, k);
    const auto op = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ins)); });
    const auto as = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
    const auto x0 = [&]() -> AlVal {
      if ((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
        (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{-1024}) &&
        (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{1024})) {
        return xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      } else if (al_equal(op, "l.sar") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{3})) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var"))) {
        const auto ai = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
        const auto aop = al_if(al_is_null(ai), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ai)); });
        const auto aas = al_if(al_is_null(ai), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ai); });
        if (!((al_equal(aop, "l.add") || al_equal(aop, "l.sub")) &&
          (xa_list_len(aas) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, aas)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, aas)), al_sym("var")))) {
          return nullptr;
        } else {
          const auto v0 = xa_air_v_op_arg1(al_nth(int64_t{0}, aas));
          const auto v1 = xa_air_v_op_arg1(al_nth(int64_t{1}, aas));
          const auto s0 = al_get(shl_m, v0);
          const auto s1 = al_get(shl_m, v1);
          const auto cand = [&]() -> AlVal {
            if ((!al_is_null(s1)) && al_truthy(xa_air_r3us_b54_p(v0, def_m, vt))) {
              return s1;
            } else if ((!al_is_null(s0)) && al_truthy(xa_air_r3us_b54_p(v1, def_m, vt))) {
              return s0;
            } else {
              return nullptr;
            }
          }();
          const auto cw = al_if(al_is_null(cand), [&]() { return nullptr; }, [&]() { return al_get(sw0, cand); });
          if ((!al_is_null(cw)) && (cw <= int64_t{61})) {
            return cand;
          } else {
            return nullptr;
          }
        }
      } else {
        return nullptr;
      }
    }();
    return xa_air_r3us_domw_add(
      al_tail(ks),
      dm0,
      def_m,
      shl_m,
      sw0,
      vt,
      al_if((!al_is_null(x0)), [&]() { return al_put(acc, x0, xa_append_fast(al_get(dm0, k), al_get(acc, x0))); }, [&]() { return acc; })
    );
  }
}

/// True when `v` is `(l.val.bits p)` for a fixnum `p` with range in `[-2^54, 2^54 - 1]`.
// local
[[nodiscard]] AlVal xa_air_r3us_b54_p(auto v, auto def_m, auto vt) {
  const auto ins = al_get(def_m, v);
  const auto as = al_if(((!al_is_null(ins)) && al_equal(al_str(xa_air_inst_op(ins)), "l.val.bits")), [&]() { return xa_air_inst_args(ins); }, [&]() { return nullptr; });
  return al_and(
    (xa_list_len(as) == int64_t{1}),
    [&]() -> AlVal {
      return al_and(
        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto fs = xa_air_v_val_facts(xa_air_v_op_arg1(al_head(as)), vt);
            const auto rg = al_if(al_truthy(xa_air_v_has_fact_p(fs, "fix")), [&]() { return xa_air_opt_bw_range_fact(fs); }, [&]() { return nullptr; });
            return (al_is_pair(rg) &&
              (al_head(rg) >= int64_t{-18014398509481984LL}) &&
              (al_tail(rg) <= int64_t{18014398509481983LL}));
          }();
        }
      );
    }
  );
}

/// True if any block id in `bs` dominates `b`.
// local
[[nodiscard]] AlVal xa_air_r3us_any_dom_p(auto bs, int64_t b, auto idom, int64_t nb) {
  if (al_is_null(bs)) {
    return nullptr;
  } else if (al_truthy(xa_air_r1_dom_p(al_head(bs), b, idom, nb))) {
    return true;
  } else {
    return xa_air_r3us_any_dom_p(al_tail(bs), b, idom, nb);
  }
}

/// Signed bit-width of operand `op` at block `b` (`<= 58` means `|op| < 2^57`).
// local
[[nodiscard]] int64_t xa_air_r3us_sw_at(auto op, int64_t b, auto sw_m, auto dom_w, auto idom, int64_t nb) {
  const auto tg = xa_air_v_op_tag(op);
  if (al_eq(tg, al_sym("imm-i"))) {
    const auto k = xa_air_v_op_arg1(op);
    if (!(al_is_int(k) && (!al_is_f64(k)))) {
      return int64_t{64};
    } else if ((k >= int64_t{-2147483648}) && (k <= int64_t{2147483647})) {
      return int64_t{32};
    } else if ((k >= int64_t{-72057594037927936LL}) && (k <= int64_t{72057594037927935LL})) {
      return int64_t{57};
    } else if ((k >= int64_t{-576460752303423488LL}) && (k <= int64_t{576460752303423487LL})) {
      return int64_t{61};
    } else {
      return int64_t{64};
    }
  } else if (al_eq(tg, al_sym("var"))) {
    const auto vn = xa_air_v_op_arg1(op);
    const auto w0 = al_get(sw_m, vn);
    const auto w1 = al_if(al_is_null(w0), [&]() { return int64_t{64}; }, [&]() { return w0; });
    if ((w1 > int64_t{57}) && al_truthy(xa_air_r3us_any_dom_p(al_get(dom_w, vn), b, idom, nb))) {
      return int64_t{57};
    } else {
      return w1;
    }
  } else {
    return int64_t{64};
  }
}

/// Signed bit-width of instruction `ins` at block `b`.
// local
[[nodiscard]] int64_t xa_air_r3us_inst_sw(auto ins, int64_t b, auto sw_m, auto dom_w, auto idom, int64_t nb, auto def_m, auto len_m, auto vt) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto as = xa_air_inst_args(ins);
  const auto ds = xa_air_inst_dsts(ins);
  if (al_is_pair(ds) && al_has(len_m, xa_air_v_dst_name(al_head(ds)))) {
    return int64_t{57};
  } else if (al_equal(op, "l.sext") &&
    (xa_list_len(as) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
    const auto st = al_str(xa_air_v_val_type(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), vt));
    if (al_equal(st, "i32") || al_equal(st, "i16") || al_equal(st, "i8")) {
      return int64_t{32};
    } else {
      return int64_t{64};
    }
  } else if (al_equal(op, "l.zext") &&
    (xa_list_len(as) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
    const auto st = al_str(xa_air_v_val_type(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), vt));
    if (al_equal(st, "i16") || al_equal(st, "i8")) {
      return int64_t{17};
    } else {
      return int64_t{64};
    }
  } else if (al_equal(op, "l.sar") &&
    (xa_list_len(as) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
    const auto s = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
    if (al_equal(s, int64_t{3}) && al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var"))) {
      const auto vi = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
      const auto vop = al_if(al_is_null(vi), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(vi)); });
      const auto vas = al_if(al_is_null(vi), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(vi); });
      if (al_equal(vop, "l.val.bits") &&
        al_is_pair(vas) &&
        al_eq(xa_air_v_op_tag(al_head(vas)), al_sym("var"))) {
        const auto rg = xa_air_opt_bw_range_fact(xa_air_v_val_facts(xa_air_v_op_arg1(al_head(vas)), vt));
        if (al_is_pair(rg) &&
          (al_head(rg) >= int64_t{-18014398509481984LL}) &&
          (al_tail(rg) <= int64_t{18014398509481983LL})) {
          return int64_t{55};
        } else {
          return int64_t{61};
        }
      } else if ((al_equal(vop, "l.add") || al_equal(vop, "l.sub")) &&
        (xa_list_len(vas) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, vas)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, vas)), al_sym("imm-i"))) {
        const auto si = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, vas)));
        const auto sas = al_if(((!al_is_null(si)) && al_equal(al_str(xa_air_inst_op(si)), "l.shl")), [&]() { return xa_air_inst_args(si); }, [&]() { return nullptr; });
        const auto c8 = xa_air_v_op_arg1(al_nth(int64_t{1}, vas));
        if ((xa_list_len(sas) == int64_t{2}) &&
          al_equal(al_nth(int64_t{1}, sas), sexp(al_sym("imm-i"), int64_t{3})) &&
          al_truthy(xa_air_s3_fixnum_p(c8)) &&
          (c8 >= int64_t{-8192}) &&
          (c8 <= int64_t{8192}) &&
          (xa_air_r3us_sw_at(al_nth(int64_t{0}, sas), b, sw_m, dom_w, idom, nb) <= int64_t{57})) {
          return int64_t{58};
        } else {
          return int64_t{61};
        }
      } else {
        return int64_t{61};
      }
    } else if (al_truthy(xa_air_s3_fixnum_p(s)) && (s >= int64_t{3}) && (s <= int64_t{60})) {
      return al_fx_sub(int64_t{64}, s);
    } else if (al_truthy(xa_air_s3_fixnum_p(s)) && (s >= int64_t{1}) && (s <= int64_t{2})) {
      const auto w0 = xa_air_r3us_sw_at(al_nth(int64_t{0}, as), b, sw_m, dom_w, idom, nb);
      if (w0 <= s) {
        return int64_t{1};
      } else {
        return al_fx_sub(w0, s);
      }
    } else {
      return int64_t{64};
    }
  } else if (al_equal(op, "l.and") &&
    (xa_list_len(as) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
    const auto m = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
    if (al_is_int(m) && (!al_is_f64(m)) && (m >= int64_t{0}) && (m <= int64_t{2147483647})) {
      return int64_t{32};
    } else if (al_is_int(m) &&
      (!al_is_f64(m)) &&
      (m >= int64_t{0}) &&
      (m <= int64_t{1152921504606846975LL})) {
      return int64_t{61};
    } else if (al_equal(m, int64_t{-8})) {
      return xa_air_r3us_sw_at(al_nth(int64_t{0}, as), b, sw_m, dom_w, idom, nb);
    } else {
      return int64_t{64};
    }
  } else if ((al_equal(op, "l.xor") || al_equal(op, "l.or")) && (xa_list_len(as) == int64_t{2})) {
    const auto w0 = xa_air_r3us_sw_at(al_nth(int64_t{0}, as), b, sw_m, dom_w, idom, nb);
    const auto w1 = xa_air_r3us_sw_at(al_nth(int64_t{1}, as), b, sw_m, dom_w, idom, nb);
    if (w0 > w1) {
      return w0;
    } else {
      return w1;
    }
  } else if ((al_equal(op, "l.add") || al_equal(op, "l.sub")) && (xa_list_len(as) == int64_t{2})) {
    const auto w0 = xa_air_r3us_sw_at(al_nth(int64_t{0}, as), b, sw_m, dom_w, idom, nb);
    const auto w1 = xa_air_r3us_sw_at(al_nth(int64_t{1}, as), b, sw_m, dom_w, idom, nb);
    const auto wm = al_if((w0 > w1), [&]() { return w0; }, [&]() { return w1; });
    if (wm >= int64_t{63}) {
      return int64_t{64};
    } else {
      return al_fx_add(wm, int64_t{1});
    }
  } else if (al_equal(op, "l.shl") &&
    (xa_list_len(as) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
    (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{0}) &&
    (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{60})) {
    const auto w = al_fx_add(xa_air_r3us_sw_at(al_nth(int64_t{0}, as), b, sw_m, dom_w, idom, nb), xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
    if (w > int64_t{64}) {
      return int64_t{64};
    } else {
      return w;
    }
  } else {
    return int64_t{64};
  }
}

/// Propagate signed bit-widths across all block params and instructions.
// local
[[nodiscard]] AlVal xa_air_r3us_sw_pass(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto sw_m, auto dom_w, auto idom, auto def_m, auto len_m, auto vt) {
  if (b >= nb) {
    return sw_m;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto s1 = [&]() -> AlVal {
      if (b == int64_t{0}) {
        return sw_m;
      } else {
        return xa_air_r3us_sw_ps(
          xa_air_blk_params(blk),
          int64_t{0},
          al_str(xa_air_blk_name(blk)),
          blocks,
          nb,
          sw_m,
          dom_w,
          idom
        );
      }
    }();
    return xa_air_r3us_sw_pass(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_r3us_sw_is(iv, int64_t{0}, al_len(iv), b, s1, dom_w, idom, nb, def_m, len_m, vt),
      dom_w,
      idom,
      def_m,
      len_m,
      vt
    );
  }
}

/// Update `sw-m` for `i64` block params of `bname`.
// local
[[nodiscard]] AlVal xa_air_r3us_sw_ps(auto ps, int64_t j, auto bname, std::vector<AlVal> blocks, int64_t nb, auto sw_m, auto dom_w, auto idom) {
  if (al_is_null(ps)) {
    return sw_m;
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto w = [&]() -> AlVal {
      if (al_equal(al_str(xa_air_v_param_type(p)), "i64")) {
        return xa_air_r3us_eds_maxw(
          xa_air_uiv2_edges(blocks, int64_t{0}, nb, bname, j, nullptr),
          pn,
          sw_m,
          dom_w,
          idom,
          nb,
          int64_t{1},
          nullptr
        );
      } else {
        return int64_t{64};
      }
    }();
    return xa_air_r3us_sw_ps(
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      bname,
      blocks,
      nb,
      al_if((w < int64_t{64}), [&]() { return al_put(sw_m, pn, w); }, [&]() { return sw_m; }),
      dom_w,
      idom
    );
  }
}

/// Max signed width across non-self incoming edges to `pn`.
// local
[[nodiscard]] AlVal xa_air_r3us_eds_maxw(auto eds, auto pn, auto sw_m, auto dom_w, auto idom, int64_t nb, int64_t mw, auto got) {
  if (al_is_null(eds)) {
    if (al_truthy(got)) {
      return mw;
    } else {
      return int64_t{64};
    }
  } else if (al_eq(xa_air_v_op_tag(al_tail(al_head(eds))), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_tail(al_head(eds))), pn)) {
    return xa_air_r3us_eds_maxw(al_tail(eds), pn, sw_m, dom_w, idom, nb, mw, got);
  } else {
    const auto w = xa_air_r3us_sw_at(al_tail(al_head(eds)), al_head(al_head(eds)), sw_m, dom_w, idom, nb);
    return xa_air_r3us_eds_maxw(
      al_tail(eds),
      pn,
      sw_m,
      dom_w,
      idom,
      nb,
      al_if((w > mw), [&]() { return w; }, [&]() { return mw; }),
      true
    );
  }
}

/// Update `sw-m` for `i64` instructions in block `b`.
// local
[[nodiscard]] AlVal xa_air_r3us_sw_is(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto sw_m, auto dom_w, auto idom, int64_t nb, auto def_m, auto len_m, auto vt) {
  if (i >= n) {
    return sw_m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto w = [&]() -> AlVal {
      if (al_is_pair(ds) &&
        al_is_null(al_tail(ds)) &&
        al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "i64")) {
        return xa_air_r3us_inst_sw(ins, b, sw_m, dom_w, idom, nb, def_m, len_m, vt);
      } else {
        return int64_t{64};
      }
    }();
    return xa_air_r3us_sw_is(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      al_if((w < int64_t{64}), [&]() { return al_put(sw_m, xa_air_v_dst_name(al_head(ds)), w); }, [&]() { return sw_m; }),
      dom_w,
      idom,
      nb,
      def_m,
      len_m,
      vt
    );
  }
}

/// Collect `d -> x` for every `(= d (l.shl (var x) (i 3)))` across `blocks`.
// local
[[nodiscard]] AlVal xa_air_r3us_shl3(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    return xa_air_r3us_shl3(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_r3us_shl3_is(
        xa_air_blk_insts(al_vec_ref(blocks, b)),
        int64_t{0},
        al_len(xa_air_blk_insts(al_vec_ref(blocks, b))),
        "l.shl",
        nullptr,
        m
      )
    );
  }
}

/// Scan `iv[i..n)` for `(want (var x) (i 3))` (`rev` maps `x -> d`, else `d -> x`).
// local
[[nodiscard]] AlVal xa_air_r3us_shl3_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto want, auto rev, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto ok = (al_equal(al_str(xa_air_inst_op(ins)), want) &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{3})));
    return xa_air_r3us_shl3_is(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      want,
      rev,
      [&]() -> AlVal {
        if (al_truthy(ok)) {
          if (al_truthy(rev)) {
            return al_put(m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)), xa_air_v_dst_name(al_head(ds)));
          } else {
            return al_put(m, xa_air_v_dst_name(al_head(ds)), xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
          }
        } else {
          return m;
        }
      }()
    );
  }
}

/// Seed entry-invariant `(l.sar v (i 3))` right after `v` in non-loop block 0 (reusing only an immediately adjacent `l.sar`).
// local
[[nodiscard]] AlVal xa_air_r3us_b0_seed(std::vector<AlVal> iv, int64_t i, int64_t n, auto def_m, auto vt, int64_t tid, auto shl_m, auto sw_m, auto acc) {
  if (i >= n) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), shl_m, sw_m, tid);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    const auto one = (al_is_pair(ds) && al_is_null(al_tail(ds)));
    const auto dn = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return ""; });
    const auto w = [&]() -> AlVal {
      if (!al_truthy(one)) {
        return int64_t{64};
      } else if (al_equal(op, "l.and") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
        const auto m = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
        if (al_is_int(m) &&
          (!al_is_f64(m)) &&
          (m >= int64_t{0}) &&
          (m <= int64_t{2147483640}) &&
          (al_mod(m, int64_t{8}) == int64_t{0})) {
          return int64_t{29};
        } else if (al_equal(m, int64_t{-8}) && al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var"))) {
          const auto ai = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
          const auto aas = al_if(((!al_is_null(ai)) && al_equal(al_str(xa_air_inst_op(ai)), "l.sar")), [&]() { return xa_air_inst_args(ai); }, [&]() { return nullptr; });
          const auto s = [&]() -> AlVal {
            if ((xa_list_len(aas) == int64_t{2}) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, aas)), al_sym("imm-i"))) {
              return xa_air_v_op_arg1(al_nth(int64_t{1}, aas));
            } else {
              return int64_t{0};
            }
          }();
          if (al_truthy(xa_air_s3_fixnum_p(s)) && (s >= int64_t{10}) && (s <= int64_t{56})) {
            return al_fx_sub(int64_t{61}, s);
          } else {
            return int64_t{64};
          }
        } else {
          return int64_t{64};
        }
      } else if (al_equal(op, "l.val.bits") &&
        (xa_list_len(as) == int64_t{1}) &&
        al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
        al_truthy(xa_air_r3us_b54_p(dn, def_m, vt))) {
        return int64_t{55};
      } else {
        return int64_t{64};
      }
    }();
    const auto nx = al_if(((w <= int64_t{55}) && (al_fx_add(i, int64_t{1}) < n)), [&]() { return al_vec_ref(iv, al_fx_add(i, int64_t{1})); }, [&]() { return nullptr; });
    const auto nx_ds = al_if(al_is_null(nx), [&]() { return nullptr; }, [&]() { return xa_air_inst_dsts(nx); });
    const auto adj = [&]() -> AlVal {
      if ((!al_is_null(nx)) &&
        al_equal(al_str(xa_air_inst_op(nx)), "l.sar") &&
        al_is_pair(nx_ds) &&
        al_is_null(al_tail(nx_ds)) &&
        al_equal(xa_air_inst_args(nx), al_list(al_list(al_sym("var"), dn), sexp(al_sym("imm-i"), int64_t{3})))) {
        return xa_air_v_dst_name(al_head(nx_ds));
      } else {
        return nullptr;
      }
    }();
    if (w > int64_t{55}) {
      return xa_air_r3us_b0_seed(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        def_m,
        vt,
        tid,
        shl_m,
        sw_m,
        al_cons(ins, acc)
      );
    } else if (!al_is_null(adj)) {
      return xa_air_r3us_b0_seed(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        def_m,
        vt,
        tid,
        al_put(shl_m, dn, adj),
        al_put(sw_m, adj, w),
        al_cons(ins, acc)
      );
    } else {
      const auto fv = xa_air_opt_fresh_var("_us0_", tid, vt);
      const auto un = al_head(fv);
      return xa_air_r3us_b0_seed(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        def_m,
        al_put(vt, un, true),
        al_tail(fv),
        al_put(shl_m, dn, un),
        al_put(sw_m, un, w),
        al_cons(xa_air_mk_inst(
          al_list(al_list(un, "i64")),
          "l.sar",
          al_list(al_list(al_sym("var"), dn), sexp(al_sym("imm-i"), int64_t{3})),
          nullptr,
          xa_air_inst_src(ins),
          nullptr
        ), al_cons(ins, acc))
      );
    }
  }
}

/// Unwrap `shl3`-tagged operand `op` to `(untagged-op . is-shl3-var)` when signed width at `b` is `<= maxw`.
// local
[[nodiscard]] AlVal xa_air_r3us_unwrap(auto op, int64_t b, int64_t maxw, auto shl3_m, auto sw_m, auto dom_w, auto idom, int64_t nb) {
  const auto tg = xa_air_v_op_tag(op);
  if (al_eq(tg, al_sym("var"))) {
    const auto x = al_get(shl3_m, xa_air_v_op_arg1(op));
    if ((!al_is_null(x)) &&
      (xa_air_r3us_sw_at(al_list(al_sym("var"), x), b, sw_m, dom_w, idom, nb) <= maxw)) {
      return al_cons(al_list(al_sym("var"), x), true);
    } else {
      return nullptr;
    }
  } else if (al_eq(tg, al_sym("imm-i"))) {
    const auto k8 = xa_air_v_op_arg1(op);
    if (al_is_int(k8) &&
      (!al_is_f64(k8)) &&
      (al_mod(k8, int64_t{8}) == int64_t{0}) &&
      (k8 >= int64_t{-4611686018427387904LL}) &&
      (k8 <= int64_t{4611686018427387903LL})) {
      const auto k = al_div(k8, int64_t{8});
      if ((maxw >= int64_t{61}) ||
        ((k >= int64_t{-72057594037927936LL}) && (k <= int64_t{72057594037927935LL}))) {
        return al_cons(al_list(al_sym("imm-i"), k), nullptr);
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

/// Rewrite `shl3`-wrapped `l.sar 3`, singleton `(range k k)` unbox, `l.and`, and compares (never emitting new `l.shl 3`).
// local
[[nodiscard]] AlVal xa_air_r3us_rw_is(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto shl3_m, auto def_m, auto sw_m, auto dom_w, auto idom, int64_t nb, auto vt, int64_t tid, auto sm, auto acc, auto chg) {
  if (i >= n) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), sm, tid, chg);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto one = (al_is_pair(ds) && al_is_null(al_tail(ds)) && al_is_null(xa_air_inst_facts(ins)));
    const auto dn = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return ""; });
    const auto src = xa_air_inst_src(ins);
    if (al_truthy(one) &&
      al_equal(op, "l.sar") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{3})) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var"))) {
      const auto v = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto ux = xa_air_r3us_unwrap(
        al_nth(int64_t{0}, as),
        b,
        int64_t{61},
        shl3_m,
        sw_m,
        dom_w,
        idom,
        nb
      );
      if ((!al_is_null(ux)) &&
        al_truthy(al_tail(ux)) &&
        (!(al_equal(xa_air_v_op_arg1(al_head(ux)), dn)))) {
        return xa_air_r3us_rw_is(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          shl3_m,
          def_m,
          sw_m,
          dom_w,
          idom,
          nb,
          vt,
          tid,
          al_put(sm, dn, al_head(ux)),
          acc,
          true
        );
      } else {
        const auto di = al_get(def_m, v);
        const auto dop = al_if(al_is_null(di), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(di)); });
        const auto das = al_if(al_is_null(di), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(di); });
        if (al_equal(dop, "l.val.bits") &&
          al_is_pair(das) &&
          al_eq(xa_air_v_op_tag(al_head(das)), al_sym("var")) &&
          al_truthy([&]() -> AlVal {
            const auto fs = xa_air_v_val_facts(xa_air_v_op_arg1(al_head(das)), vt);
            const auto rg = al_if(al_truthy(xa_air_v_has_fact_p(fs, "fix")), [&]() { return xa_air_opt_bw_range_fact(fs); }, [&]() { return nullptr; });
            return al_and(
              al_is_pair(rg),
              [&]() -> AlVal {
                return al_and(
                  al_equal(al_head(rg), al_tail(rg)),
                  [&]() -> AlVal {
                    return xa_air_s3_fixnum_p(al_head(rg));
                  }
                );
              }
            );
          }())) {
          return xa_air_r3us_rw_is(
            iv,
            al_fx_add(i, int64_t{1}),
            n,
            b,
            shl3_m,
            def_m,
            sw_m,
            dom_w,
            idom,
            nb,
            vt,
            tid,
            al_put(sm, dn, al_list(
              al_sym("imm-i"),
              al_head(xa_air_opt_bw_range_fact(xa_air_v_val_facts(xa_air_v_op_arg1(al_head(das)), vt)))
            )),
            acc,
            true
          );
        } else if (al_equal(dop, "l.and") &&
          (xa_list_len(das) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, das)), al_sym("var")) &&
          al_has(shl3_m, xa_air_v_op_arg1(al_nth(int64_t{0}, das))) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, das)), al_sym("imm-i")) &&
          al_truthy([&]() -> AlVal {
            const auto m = xa_air_v_op_arg1(al_nth(int64_t{1}, das));
            return (al_is_int(m) &&
              (!al_is_f64(m)) &&
              (m >= int64_t{0}) &&
              (m <= int64_t{1152921504606846975LL}) &&
              (al_mod(m, int64_t{8}) == int64_t{0}));
          }())) {
          return xa_air_r3us_rw_is(
            iv,
            al_fx_add(i, int64_t{1}),
            n,
            b,
            shl3_m,
            def_m,
            sw_m,
            dom_w,
            idom,
            nb,
            vt,
            tid,
            sm,
            al_cons(xa_air_mk_inst(
              ds,
              "l.and",
              al_list(
                al_list(al_sym("var"), al_get(shl3_m, xa_air_v_op_arg1(al_nth(int64_t{0}, das)))),
                al_list(al_sym("imm-i"), al_div(xa_air_v_op_arg1(al_nth(int64_t{1}, das)), int64_t{8}))
              ),
              nullptr,
              src,
              nullptr
            ), acc),
            true
          );
        } else if ((al_equal(dop, "l.add") || al_equal(dop, "l.sub")) && (xa_list_len(das) == int64_t{2})) {
          const auto u0 = xa_air_r3us_unwrap(
            al_nth(int64_t{0}, das),
            b,
            int64_t{58},
            shl3_m,
            sw_m,
            dom_w,
            idom,
            nb
          );
          const auto u1 = xa_air_r3us_unwrap(
            al_nth(int64_t{1}, das),
            b,
            int64_t{58},
            shl3_m,
            sw_m,
            dom_w,
            idom,
            nb
          );
          if ((!al_is_null(u0)) &&
            (!al_is_null(u1)) &&
            (al_truthy(al_tail(u0)) || al_truthy(al_tail(u1)))) {
            return xa_air_r3us_rw_is(
              iv,
              al_fx_add(i, int64_t{1}),
              n,
              b,
              shl3_m,
              def_m,
              sw_m,
              dom_w,
              idom,
              nb,
              vt,
              tid,
              sm,
              al_cons(xa_air_mk_inst(ds, dop, al_list(al_head(u0), al_head(u1)), nullptr, src, nullptr), acc),
              true
            );
          } else {
            return xa_air_r3us_rw_is(
              iv,
              al_fx_add(i, int64_t{1}),
              n,
              b,
              shl3_m,
              def_m,
              sw_m,
              dom_w,
              idom,
              nb,
              vt,
              tid,
              sm,
              al_cons(ins, acc),
              chg
            );
          }
        } else {
          return xa_air_r3us_rw_is(
            iv,
            al_fx_add(i, int64_t{1}),
            n,
            b,
            shl3_m,
            def_m,
            sw_m,
            dom_w,
            idom,
            nb,
            vt,
            tid,
            sm,
            al_cons(ins, acc),
            chg
          );
        }
      }
    } else if (al_truthy(one) &&
      (al_equal(op, "l.eq") ||
        al_equal(op, "l.ne") ||
        al_equal(op, "l.lt") ||
        al_equal(op, "l.le") ||
        al_equal(op, "l.gt") ||
        al_equal(op, "l.ge")) &&
      (xa_list_len(as) == int64_t{2})) {
      const auto u0 = xa_air_r3us_unwrap(
        al_nth(int64_t{0}, as),
        b,
        int64_t{61},
        shl3_m,
        sw_m,
        dom_w,
        idom,
        nb
      );
      const auto u1 = xa_air_r3us_unwrap(
        al_nth(int64_t{1}, as),
        b,
        int64_t{61},
        shl3_m,
        sw_m,
        dom_w,
        idom,
        nb
      );
      if ((!al_is_null(u0)) &&
        (!al_is_null(u1)) &&
        (al_truthy(al_tail(u0)) || al_truthy(al_tail(u1)))) {
        return xa_air_r3us_rw_is(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          shl3_m,
          def_m,
          sw_m,
          dom_w,
          idom,
          nb,
          vt,
          tid,
          sm,
          al_cons(xa_air_mk_inst(ds, op, al_list(al_head(u0), al_head(u1)), nullptr, src, nullptr), acc),
          true
        );
      } else {
        const auto di = al_if(((!al_is_null(u1)) && al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var"))), [&]() { return al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))); }, [&]() { return nullptr; });
        const auto dop = al_if(al_is_null(di), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(di)); });
        const auto das = al_if(al_is_null(di), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(di); });
        const auto a0u = [&]() -> AlVal {
          if ((al_equal(dop, "l.add") || al_equal(dop, "l.sub")) && (xa_list_len(das) == int64_t{2})) {
            return xa_air_r3us_unwrap(
              al_nth(int64_t{0}, das),
              b,
              int64_t{58},
              shl3_m,
              sw_m,
              dom_w,
              idom,
              nb
            );
          } else {
            return nullptr;
          }
        }();
        const auto a1u = [&]() -> AlVal {
          if (!al_is_null(a0u)) {
            return xa_air_r3us_unwrap(
              al_nth(int64_t{1}, das),
              b,
              int64_t{58},
              shl3_m,
              sw_m,
              dom_w,
              idom,
              nb
            );
          } else {
            return nullptr;
          }
        }();
        if ((!al_is_null(a0u)) &&
          (!al_is_null(a1u)) &&
          (al_truthy(al_tail(a0u)) || al_truthy(al_tail(a1u)))) {
          const auto f1 = xa_air_opt_fresh_var("_us_", tid, vt);
          const auto tn = al_head(f1);
          return xa_air_r3us_rw_is(
            iv,
            al_fx_add(i, int64_t{1}),
            n,
            b,
            shl3_m,
            def_m,
            sw_m,
            dom_w,
            idom,
            nb,
            al_put(vt, tn, true),
            al_tail(f1),
            sm,
            al_cons(xa_air_mk_inst(
              ds,
              op,
              al_list(al_list(al_sym("var"), tn), al_head(u1)),
              nullptr,
              src,
              nullptr
            ), al_cons(xa_air_mk_inst(
              al_list(al_list(tn, "i64")),
              dop,
              al_list(al_head(a0u), al_head(a1u)),
              nullptr,
              src,
              nullptr
            ), acc)),
            true
          );
        } else {
          return xa_air_r3us_rw_is(
            iv,
            al_fx_add(i, int64_t{1}),
            n,
            b,
            shl3_m,
            def_m,
            sw_m,
            dom_w,
            idom,
            nb,
            vt,
            tid,
            sm,
            al_cons(ins, acc),
            chg
          );
        }
      }
    } else {
      return xa_air_r3us_rw_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        shl3_m,
        def_m,
        sw_m,
        dom_w,
        idom,
        nb,
        vt,
        tid,
        sm,
        al_cons(ins, acc),
        chg
      );
    }
  }
}

/// Apply `xa-air-r3us-rw-is` across all blocks of `fn`.
// local
[[nodiscard]] AlVal xa_air_r3us_rw_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto shl3_m, auto def_m, auto sw_m, auto dom_w, auto idom, auto vt, int64_t tid, auto sm, auto acc, auto chg) {
  if (b >= nb) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), sm, chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto r = xa_air_r3us_rw_is(
      iv,
      int64_t{0},
      al_len(iv),
      b,
      shl3_m,
      def_m,
      sw_m,
      dom_w,
      idom,
      nb,
      vt,
      tid,
      sm,
      nullptr,
      nullptr
    );
    return xa_air_r3us_rw_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      shl3_m,
      def_m,
      sw_m,
      dom_w,
      idom,
      vt,
      al_nth(int64_t{2}, r),
      al_nth(int64_t{1}, r),
      al_cons([&]() -> AlVal {
        if (al_truthy(al_nth(int64_t{3}, r))) {
          return xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            al_nth(int64_t{0}, r),
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
          );
        } else {
          return blk;
        }
      }(), acc),
      al_or(chg, [&]() -> AlVal { return al_nth(int64_t{3}, r); })
    );
  }
}

/// Run `rem` rounds of 61-bit signed-width-aware `shl3` unwrapping.
// local
[[nodiscard]] AlVal xa_air_r3us_rounds(auto fn, int64_t rem) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto vt = xa_air_fn_valtbl(fn);
  if ((rem <= int64_t{0}) || (nb < int64_t{2})) {
    return fn;
  } else {
    const auto bi = xa_air_fn_blkidx(fn);
    const auto idom = al_nth(int64_t{2}, xa_air_opt_blks_pri(blocks, bi));
    const auto pc = xa_air_opt_l_dp_pred_counts(blocks, int64_t{0}, nb, bi, AlMap{});
    const auto def_m = al_nth(int64_t{0}, xa_air_r1_scan_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
    const auto len_m = xa_air_bp_objlen_def_blk(blocks, int64_t{0}, nb, vt, AlMap{});
    const auto shl_0 = xa_air_r3us_shl3(blocks, int64_t{0}, nb, AlMap{});
    const auto dm0 = xa_air_r3us_domw(blocks, int64_t{0}, nb, bi, pc, def_m, len_m, AlMap{});
    const auto sw0 = xa_air_r3us_sw_pass(
      blocks,
      int64_t{0},
      nb,
      xa_air_r3us_sw_pass(blocks, int64_t{0}, nb, AlMap{}, dm0, idom, def_m, len_m, vt),
      dm0,
      idom,
      def_m,
      len_m,
      vt
    );
    const auto dm1 = xa_air_r3us_domw_add(al_map_keys(dm0), dm0, def_m, shl_0, sw0, vt, dm0);
    const auto sw1 = xa_air_r3us_sw_pass(blocks, int64_t{0}, nb, AlMap{}, dm1, idom, def_m, len_m, vt);
    const auto sw3 = xa_air_r3us_sw_pass(
      blocks,
      int64_t{0},
      nb,
      xa_air_r3us_sw_pass(blocks, int64_t{0}, nb, sw1, dm1, idom, def_m, len_m, vt),
      dm1,
      idom,
      def_m,
      len_m,
      vt
    );
    const auto b0 = al_at_c<0>(blocks);
    const auto b0iv = xa_air_blk_insts(b0);
    const auto b0sr = [&]() -> AlVal {
      if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b0), "loop-header"))) {
        return al_list(b0iv, shl_0, sw3, int64_t{0});
      } else {
        return xa_air_r3us_b0_seed(
          b0iv,
          int64_t{0},
          al_len(b0iv),
          def_m,
          vt,
          int64_t{0},
          shl_0,
          sw3,
          nullptr
        );
      }
    }();
    const auto blocks0 = [&]() -> AlVal {
      if (al_len(al_nth(int64_t{0}, b0sr)) == al_len(b0iv)) {
        return blocks;
      } else {
        return xa_air_r2_apply_edits(
          blocks,
          int64_t{0},
          nb,
          al_put(AlMap{}, int64_t{0}, xa_air_mk_blk(
            int64_t{0},
            xa_air_blk_name(b0),
            xa_air_blk_params(b0),
            al_nth(int64_t{0}, b0sr),
            xa_air_blk_term(b0),
            xa_air_blk_attrs(b0)
          )),
          nullptr
        );
      }
    }();
    const auto r = xa_air_r3us_rw_blks(
      blocks0,
      int64_t{0},
      nb,
      al_nth(int64_t{1}, b0sr),
      def_m,
      al_nth(int64_t{2}, b0sr),
      dm1,
      idom,
      vt,
      al_nth(int64_t{3}, b0sr),
      AlMap{},
      nullptr,
      nullptr
    );
    if (!(al_truthy(al_nth(int64_t{2}, r)))) {
      return fn;
    } else {
      const auto b1 = al_nth(int64_t{0}, r);
      const auto sm = al_nth(int64_t{1}, r);
      const auto f1 = xa_air_opt_l_cfg_dce(
        xa_air_opt_rebuild_fn(
          fn,
          al_if((al_len(sm) == int64_t{0}), [&]() { return b1; }, [&]() { return xa_air_opt_apply_subst_blks(b1, int64_t{0}, nb, sm, nullptr); })
        )
      );
      if (al_truthy(xa_air_opt_loop_fn_ok_p(f1))) {
        return xa_air_r3us_rounds(f1, al_fx_sub(rem, int64_t{1}));
      } else {
        return fn;
      }
    }
  }
}

/// Hoist/CSE `(l.val.bits p)` strictly inside pure loop bodies `body` (never across exit calls or safepoints).
// local
[[nodiscard]] AlVal xa_air_r3us_hoist_vb_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto bi = xa_air_fn_blkidx(fn);
  if ((nb < int64_t{3}) || al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb))) {
    return fn;
  } else {
    const auto pri = xa_air_opt_blks_pri(blocks, bi);
    const auto preds_m = al_nth(int64_t{0}, pri);
    const auto rpo = al_nth(int64_t{1}, pri);
    const auto idom = al_nth(int64_t{2}, pri);
    if ((!(xa_list_len(rpo) == nb)) || al_truthy(xa_air_opt_rpo_has_hcase_p(rpo, blocks))) {
      return fn;
    } else {
      const auto hm = xa_air_opt_licm_backedges(rpo, blocks, bi, idom, AlMap{});
      const auto rn = xa_air_opt_build_rpo_num(rpo, int64_t{0}, AlMap{});
      const auto it = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
      const auto r = xa_air_r3us_hvb_blks(
        blocks,
        int64_t{0},
        nb,
        preds_m,
        hm,
        idom,
        rn,
        it,
        AlMap{},
        AlMap{},
        AlMap{},
        nullptr
      );
      if (!(al_truthy(al_nth(int64_t{3}, r)))) {
        return fn;
      } else {
        const auto nfn = xa_air_opt_rebuild_fn(
          fn,
          xa_air_opt_apply_subst_blks(
            xa_air_r3us_hvb_apply(
              blocks,
              int64_t{0},
              nb,
              al_nth(int64_t{0}, r),
              al_nth(int64_t{1}, r),
              al_nth(int64_t{2}, r),
              nullptr
            ),
            int64_t{0},
            nb,
            al_nth(int64_t{1}, r),
            nullptr
          )
        );
        if (al_truthy(xa_air_opt_loop_fn_ok_p(nfn))) {
          return nfn;
        } else {
          return fn;
        }
      }
    }
  }
}

/// Scan pure `loop-header` blocks and collect safepoint-free hoisted/CSE'd `(l.val.bits p)` defs.
// local
[[nodiscard]] AlVal xa_air_r3us_hvb_blks(std::vector<AlVal> blocks, int64_t h, int64_t nb, auto preds_m, auto hm, auto idom, auto rn, auto it, auto prep_m, auto sub_m, auto drop_m, auto chg) {
  if (h >= nb) {
    return al_list(prep_m, sub_m, drop_m, chg);
  } else {
    const auto blk = al_vec_ref(blocks, h);
    const auto at = xa_air_blk_attrs(blk);
    const auto backs = al_get(hm, h);
    const auto body = [&]() -> AlVal {
      if ((h > int64_t{0}) &&
        al_is_pair(backs) &&
        al_truthy(xa_air_v_has_attr_p(at, "loop-header")) &&
        (!(al_truthy(xa_air_v_has_attr_p(at, "handler")))) &&
        (!(al_has(it, al_str(xa_air_blk_name(blk))))) &&
        al_is_pair(xa_air_blk_params(blk))) {
        return xa_air_opt_licm_body_wl(backs, al_put(AlMap{}, h, true), preds_m, rn);
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(body) || (!(al_truthy(xa_air_r3mb_pure_body_p(al_map_keys(body), blocks))))) {
      return xa_air_r3us_hvb_blks(
        blocks,
        al_fx_add(h, int64_t{1}),
        nb,
        preds_m,
        hm,
        idom,
        rn,
        it,
        prep_m,
        sub_m,
        drop_m,
        chg
      );
    } else {
      const auto r = xa_air_r3us_hvb_ps(
        xa_air_blk_params(blk),
        h,
        body,
        blocks,
        nb,
        idom,
        prep_m,
        sub_m,
        drop_m,
        chg
      );
      return xa_air_r3us_hvb_blks(
        blocks,
        al_fx_add(h, int64_t{1}),
        nb,
        preds_m,
        hm,
        idom,
        rn,
        it,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r)
      );
    }
  }
}

/// Collect hoist/CSE entries for each `val (fix)` param of pure header `h` (requires `>= 1` occurrence in `body`).
// local
[[nodiscard]] AlVal xa_air_r3us_hvb_ps(auto ps, int64_t h, auto body, std::vector<AlVal> blocks, int64_t nb, auto idom, auto prep_m, auto sub_m, auto drop_m, auto chg) {
  if (al_is_null(ps)) {
    return al_list(prep_m, sub_m, drop_m, chg);
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto ok = al_and(
      al_equal(al_str(xa_air_v_param_type(p)), "val"),
      [&]() -> AlVal {
        return xa_air_v_has_fact_p(xa_air_v_param_facts(p), "fix");
      }
    );
    const auto dr = al_if(al_truthy(ok), [&]() { return xa_air_r3us_hvb_find(blocks, int64_t{0}, nb, h, body, pn, idom, nullptr, nullptr); }, [&]() { return nullptr; });
    const auto ds = al_if(al_is_null(dr), [&]() { return nullptr; }, [&]() { return al_head(dr); });
    if (al_is_null(ds) ||
      (!al_truthy(al_tail(dr))) ||
      (al_is_null(al_tail(ds)) && (al_head(al_head(ds)) == h))) {
      return xa_air_r3us_hvb_ps(al_tail(ps), h, body, blocks, nb, idom, prep_m, sub_m, drop_m, chg);
    } else {
      const auto hn = xa_air_r3us_hvb_pick(ds, h, al_head(ds));
      const auto kn = al_head(al_tail(hn));
      const auto hoist = (!(al_head(hn) == h));
      return xa_air_r3us_hvb_ps(
        al_tail(ps),
        h,
        body,
        blocks,
        nb,
        idom,
        al_if(al_truthy(hoist), [&]() { return al_put(prep_m, h, al_cons(al_tail(al_tail(hn)), al_get(prep_m, h))); }, [&]() { return prep_m; }),
        xa_air_r3us_hvb_subs(ds, kn, sub_m),
        al_if(al_truthy(hoist), [&]() { return al_put(drop_m, kn, true); }, [&]() { return drop_m; }),
        true
      );
    }
  }
}

/// Find `(l.val.bits pn)` defs strictly inside pure loop `body` blocks dominated by `h`, returning `(defs . any-in-body)`.
// local
[[nodiscard]] AlVal xa_air_r3us_hvb_find(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t h, auto body, auto pn, auto idom, auto acc, auto in_b) {
  if (b >= nb) {
    return al_cons(acc, in_b);
  } else {
    const auto ok = al_and(al_has(body, b), [&]() -> AlVal { return xa_air_r1_dom_p(h, b, idom, nb); });
    const auto a1 = [&]() -> AlVal {
      if (al_truthy(ok)) {
        return xa_air_r3us_hvb_is(
          xa_air_blk_insts(al_vec_ref(blocks, b)),
          int64_t{0},
          al_len(xa_air_blk_insts(al_vec_ref(blocks, b))),
          b,
          pn,
          acc
        );
      } else {
        return acc;
      }
    }();
    return xa_air_r3us_hvb_find(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      h,
      body,
      pn,
      idom,
      a1,
      al_or(in_b, [&]() -> AlVal { return (!(al_eq(a1, acc))); })
    );
  }
}

/// Scan instructions for metadata-free `(l.val.bits pn)`.
// local
[[nodiscard]] AlVal xa_air_r3us_hvb_is(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto pn, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto hit = (al_equal(al_str(xa_air_inst_op(ins)), "l.val.bits") &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      al_equal(xa_air_inst_args(ins), al_list(al_list(al_sym("var"), pn))));
    return xa_air_r3us_hvb_is(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      pn,
      al_if(al_truthy(hit), [&]() { return al_cons(al_cons(b, al_cons(xa_air_v_dst_name(al_head(ds)), ins)), acc); }, [&]() { return acc; })
    );
  }
}

/// Pick `h`'s earliest `(l.val.bits p)` def if present (last match in `ds` since `hvb-is` prepends), else `best`.
// local
[[nodiscard]] AlVal xa_air_r3us_hvb_pick(auto ds, int64_t h, auto best) {
  if (al_is_null(ds)) {
    return best;
  } else if (al_head(al_head(ds)) == h) {
    return xa_air_r3us_hvb_pick(al_tail(ds), h, al_head(ds));
  } else {
    return xa_air_r3us_hvb_pick(al_tail(ds), h, best);
  }
}

/// Map redundant `(l.val.bits p)` dsts in `ds` to `kn`.
// local
[[nodiscard]] AlVal xa_air_r3us_hvb_subs(auto ds, auto kn, auto sub_m) {
  if (al_is_null(ds)) {
    return sub_m;
  } else {
    const auto dn = al_head(al_tail(al_head(ds)));
    return xa_air_r3us_hvb_subs(
      al_tail(ds),
      kn,
      al_if(al_equal(dn, kn), [&]() { return sub_m; }, [&]() { return al_put(sub_m, dn, al_list(al_sym("var"), kn)); })
    );
  }
}

/// Apply hoisted/CSE'd `(l.val.bits p)` edits across `blocks`.
// local
[[nodiscard]] AlVal xa_air_r3us_hvb_apply(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto prep_m, auto sub_m, auto drop_m, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto pr = al_get(prep_m, b);
    const auto kept = xa_air_r3us_hvb_flt(iv, int64_t{0}, al_len(iv), sub_m, drop_m, nullptr);
    return xa_air_r3us_hvb_apply(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      prep_m,
      sub_m,
      drop_m,
      al_cons(xa_air_mk_blk(
        b,
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_list_to_vec(al_if(al_is_null(pr), [&]() { return kept; }, [&]() { return xa_append_fast(al_reverse(pr), kept); })),
        xa_air_blk_term(blk),
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Filter out hoisted or CSE'd `(l.val.bits p)` instructions.
// local
[[nodiscard]] AlVal xa_air_r3us_hvb_flt(std::vector<AlVal> iv, int64_t i, int64_t n, auto sub_m, auto drop_m, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dn = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return ""; });
    return xa_air_r3us_hvb_flt(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      sub_m,
      drop_m,
      al_if((al_has(sub_m, dn) || al_has(drop_m, dn)), [&]() { return acc; }, [&]() { return al_cons(ins, acc); })
    );
  }
}

/// Public Pass 1 entry: safepoint-free `l.val.bits` hoist, multi-latch `uiv2` (skipping `call.rt` rebox `uiv2xv_`), and `shl3` unwrap.
[[nodiscard]] AlVal xa_air_opt_r3_ml_unbox_iv_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto f1 = xa_air_r3us_hoist_vb_fn(fn);
    const auto f2a = al_head(xa_air_opt_uiv2_fn_ex(f1));
    const auto f2 = [&]() -> AlVal {
      if (al_eq(f2a, f1) ||
        (xa_air_r3ml_scan_blks(
          xa_air_fn_blocks(f2a),
          int64_t{0},
          al_len(xa_air_fn_blocks(f2a)),
          al_sym("uivx"),
          int64_t{0}
        ) > int64_t{0})) {
        return f1;
      } else {
        return f2a;
      }
    }();
    return xa_air_r3us_rounds(
      al_if(al_eq(f2, f1), [&]() { return f1; }, [&]() { return xa_air_opt_l_fn_core(f2); }),
      int64_t{3}
    );
  }
}

/// Shared cold-marker + preheader replacement for `r3ss-peel-entry` and `r3mb-ver`.
// local
[[nodiscard]] AlVal xa_air_r3ml_mark_cold(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t h, auto flag, int64_t pre, auto npre, auto dset, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto at = xa_air_blk_attrs(blk);
    const auto cat1 = al_if(al_truthy(xa_air_v_has_attr_p(at, "cold")), [&]() { return at; }, [&]() { return al_cons("cold", at); });
    const auto nbk = [&]() -> AlVal {
      if (b == pre) {
        return npre;
      } else if (b == h) {
        return xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          xa_air_blk_insts(blk),
          xa_air_blk_term(blk),
          al_cons(flag, cat1)
        );
      } else if (al_has(dset, b)) {
        return xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          xa_air_blk_insts(blk),
          xa_air_blk_term(blk),
          cat1
        );
      } else {
        return blk;
      }
    }();
    return xa_air_r3ml_mark_cold(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      h,
      flag,
      pre,
      npre,
      dset,
      al_cons(nbk, acc)
    );
  }
}

/// Shared `dset` cloner for `r3ss-peel-entry` (`sp = nil`) and `r3mb-ver` (folds strictly inside `body`).
// local
[[nodiscard]] AlVal xa_air_r3ml_clone(auto bids, int64_t h, auto flag, std::vector<AlVal> blocks, auto vren, auto bset_n, auto sfx, auto sp, auto body, auto idom, int64_t nb, auto def_m, auto acc) {
  if (al_is_null(bids)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(bids);
    const auto blk = al_vec_ref(blocks, b);
    const auto iv0 = xa_air_blk_insts(blk);
    const auto iv1 = al_if(((!al_is_null(sp)) && al_has(body, b)), [&]() { return xa_air_r3mb_fold_is(iv0, int64_t{0}, al_len(iv0), b, sp, idom, nb, def_m, nullptr); }, [&]() { return iv0; });
    const auto nis = xa_air_r2u_ren_insts(iv1, int64_t{0}, al_len(iv1), vren, bset_n, "", "", sfx, nullptr);
    const auto nps = xa_air_r2u_ren_dsts(xa_air_blk_params(blk), vren, nullptr);
    const auto tm = xa_air_blk_term(blk);
    const auto ntm = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return nullptr;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(tm),
          xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, bset_n, "", "", sfx, nullptr),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      }
    }();
    const auto nat = al_if((b == h), [&]() { return al_cons(flag, xa_air_blk_attrs(blk)); }, [&]() { return xa_air_blk_attrs(blk); });
    return xa_air_r3ml_clone(
      al_tail(bids),
      h,
      flag,
      blocks,
      vren,
      bset_n,
      sfx,
      sp,
      body,
      idom,
      nb,
      def_m,
      al_cons(xa_air_mk_blk(
        int64_t{-1},
        al_cat(al_str(xa_air_blk_name(blk)), sfx),
        nps,
        nis,
        ntm,
        nat
      ), acc)
    );
  }
}

/// Drop block params whose non-self incoming edges all carry the same dominating operand.
// local
[[nodiscard]] AlVal xa_air_r3ss_elim_inv(auto fn, int64_t rem) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto bi = xa_air_fn_blkidx(fn);
  const auto vt = xa_air_fn_valtbl(fn);
  if ((rem <= int64_t{0}) || (nb < int64_t{3})) {
    return fn;
  } else {
    const auto idom = al_nth(int64_t{2}, xa_air_opt_blks_pri(blocks, bi));
    const auto it = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
    const auto frefs = xa_air_uiv_fact_refs(
      fn,
      blocks,
      int64_t{0},
      nb,
      xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), AlMap{})
    );
    const auto f1 = xa_air_r3ss_ei_scan(fn, blocks, int64_t{1}, nb, idom, it, frefs, vt);
    if (al_eq(f1, fn)) {
      return fn;
    } else {
      return xa_air_r3ss_elim_inv(f1, al_fx_sub(rem, int64_t{1}));
    }
  }
}

/// Scan blocks `b..nb-1` for invariant block params and substitute them out.
// local
[[nodiscard]] AlVal xa_air_r3ss_ei_scan(auto fn, std::vector<AlVal> blocks, int64_t b, int64_t nb, auto idom, auto it, auto frefs, auto vt) {
  if (b >= nb) {
    return fn;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto bn = al_str(xa_air_blk_name(blk));
    const auto ps = xa_air_blk_params(blk);
    const auto at = xa_air_blk_attrs(blk);
    if (al_is_null(ps) || al_truthy(xa_air_v_has_attr_p(at, "handler")) || al_has(it, bn)) {
      return xa_air_r3ss_ei_scan(fn, blocks, al_fx_add(b, int64_t{1}), nb, idom, it, frefs, vt);
    } else {
      const auto r = xa_air_r3ss_ei_part(
        ps,
        int64_t{0},
        b,
        bn,
        blocks,
        nb,
        idom,
        frefs,
        vt,
        AlMap{},
        AlMap{},
        nullptr
      );
      if (al_len(al_nth(int64_t{0}, r)) == int64_t{0}) {
        return xa_air_r3ss_ei_scan(fn, blocks, al_fx_add(b, int64_t{1}), nb, idom, it, frefs, vt);
      } else {
        const auto nbk = xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          al_nth(int64_t{2}, r),
          xa_air_blk_insts(blk),
          xa_air_blk_term(blk),
          at
        );
        const auto b1 = xa_air_r3ss_drop_edges(
          xa_air_r2_apply_edits(blocks, int64_t{0}, nb, al_put(AlMap{}, b, nbk), nullptr),
          int64_t{0},
          nb,
          bn,
          al_nth(int64_t{0}, r),
          nullptr
        );
        const auto nfn = xa_air_opt_l_cfg_dce(
          xa_air_opt_rebuild_fn(
            fn,
            xa_air_opt_apply_subst_blks(b1, int64_t{0}, nb, al_nth(int64_t{1}, r), nullptr)
          )
        );
        if (al_truthy(xa_air_opt_loop_fn_ok_p(nfn))) {
          return nfn;
        } else {
          return xa_air_r3ss_ei_scan(fn, blocks, al_fx_add(b, int64_t{1}), nb, idom, it, frefs, vt);
        }
      }
    }
  }
}

/// Partition `ps` into `(list drop-idx-m sub-m kept-ps)`.
// local
[[nodiscard]] AlVal xa_air_r3ss_ei_part(auto ps, int64_t j, int64_t b, auto bn, std::vector<AlVal> blocks, int64_t nb, auto idom, auto frefs, auto vt, auto dm, auto sm, auto kept) {
  if (al_is_null(ps)) {
    return al_list(dm, sm, al_reverse(kept));
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto v = [&]() -> AlVal {
      if (al_has(frefs, pn)) {
        return nullptr;
      } else {
        return xa_air_r3ss_ei_same(
          xa_air_uiv2_edges(blocks, int64_t{0}, nb, bn, j, nullptr),
          pn,
          nullptr
        );
      }
    }();
    const auto ok = al_and(
      (!al_is_null(v)),
      [&]() -> AlVal {
        return al_or(
          al_eq(xa_air_v_op_tag(v), al_sym("imm-i")),
          [&]() -> AlVal {
            return al_and(
              al_eq(xa_air_v_op_tag(v), al_sym("var")),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto db = al_nth(int64_t{3}, xa_air_v_val_entry(xa_air_v_op_arg1(v), vt));
                  return al_and(
                    (!al_is_null(db)),
                    [&]() -> AlVal {
                      return al_or(
                        (db < int64_t{0}),
                        [&]() -> AlVal {
                          return al_and((!(db == b)), [&]() -> AlVal { return xa_air_r1_dom_p(db, b, idom, nb); });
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
    return xa_air_r3ss_ei_part(
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      b,
      bn,
      blocks,
      nb,
      idom,
      frefs,
      vt,
      al_if(al_truthy(ok), [&]() { return al_put(dm, j, true); }, [&]() { return dm; }),
      al_if(al_truthy(ok), [&]() { return al_put(sm, pn, v); }, [&]() { return sm; }),
      al_if(al_truthy(ok), [&]() { return kept; }, [&]() { return al_cons(p, kept); })
    );
  }
}

/// Return the single non-self operand shared by all edges in `eds`, or nil.
// local
[[nodiscard]] AlVal xa_air_r3ss_ei_same(auto eds, auto pn, auto cur) {
  if (al_is_null(eds)) {
    return cur;
  } else {
    const auto a = al_tail(al_head(eds));
    if (al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_equal(xa_air_v_op_arg1(a), pn)) {
      return xa_air_r3ss_ei_same(al_tail(eds), pn, cur);
    } else if (al_is_null(cur) || al_equal(a, cur)) {
      return xa_air_r3ss_ei_same(al_tail(eds), pn, a);
    } else {
      return nullptr;
    }
  }
}

/// Drop arg indices in `dm` from every `blk-ref` to `bn`.
// local
[[nodiscard]] AlVal xa_air_r3ss_drop_edges(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto bn, auto dm, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto ntm = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return nullptr;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(tm),
          xa_air_r3ss_drop_ops(xa_air_term_args(tm), bn, dm, nullptr),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      }
    }();
    return xa_air_r3ss_drop_edges(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      bn,
      dm,
      al_cons(xa_air_mk_blk(
        b,
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_blk_insts(blk),
        ntm,
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Rewrite `blk-ref`/`sw-arm` args targeting `bn` by dropping indices in `dm`.
// local
[[nodiscard]] AlVal xa_air_r3ss_drop_ops(auto ops, auto bn, auto dm, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto o = al_head(ops);
    const auto tg = xa_air_v_op_tag(o);
    const auto no = [&]() -> AlVal {
      if (al_eq(tg, al_sym("blk-ref")) && al_equal(al_str(xa_air_v_op_arg1(o)), bn)) {
        return al_list(
          al_sym("blk-ref"),
          xa_air_v_op_arg1(o),
          xa_air_r3ss_flt(al_nth(int64_t{2}, o), int64_t{0}, dm, true, nullptr)
        );
      } else if (al_eq(tg, al_sym("sw-arm")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, o))), bn)) {
        return al_list(
          al_sym("sw-arm"),
          al_nth(int64_t{1}, o),
          al_list(
            al_sym("blk-ref"),
            xa_air_v_op_arg1(al_nth(int64_t{2}, o)),
            xa_air_r3ss_flt(
              al_nth(int64_t{2}, al_nth(int64_t{2}, o)),
              int64_t{0},
              dm,
              true,
              nullptr
            )
          )
        );
      } else {
        return o;
      }
    }();
    return xa_air_r3ss_drop_ops(al_tail(ops), bn, dm, al_cons(no, acc));
  }
}

/// Keep elements of `xs` where `(has m j)` matches `(not neg)`.
// local
[[nodiscard]] AlVal xa_air_r3ss_flt(auto xs, int64_t j, auto m, auto neg, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_air_r3ss_flt(
      al_tail(xs),
      al_fx_add(j, int64_t{1}),
      m,
      neg,
      al_if(al_truthy((al_truthy(neg) ? (!(al_has(m, j))) : al_has(m, j))), [&]() { return al_cons(al_head(xs), acc); }, [&]() { return acc; })
    );
  }
}

/// Map `H`'s param names to indices (nil if any param is referenced in a fact).
// local
[[nodiscard]] AlVal xa_air_r3ss_pidx(auto ps, int64_t j, auto frefs, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    const auto pn = xa_air_v_param_name(al_head(ps));
    if (al_has(frefs, pn)) {
      return nullptr;
    } else {
      return xa_air_r3ss_pidx(al_tail(ps), al_fx_add(j, int64_t{1}), frefs, al_put(m, pn, j));
    }
  }
}

/// Verify every use of `p-idx` keys outside `h` lies in `dom_t` or `dom_f`, returning `(lt-m . lf-m)` or nil.
// local
[[nodiscard]] AlVal xa_air_r3ss_chk_uses(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t h, auto p_idx, auto dt, auto df, auto lt, auto lf) {
  if (b >= nb) {
    return al_cons(lt, lf);
  } else if (b == h) {
    return xa_air_r3ss_chk_uses(blocks, al_fx_add(b, int64_t{1}), nb, h, p_idx, dt, df, lt, lf);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto r1 = xa_air_r3ss_cu_is(
      iv,
      int64_t{0},
      al_len(iv),
      p_idx,
      al_has(dt, b),
      al_has(df, b),
      lt,
      lf
    );
    const auto r2 = [&]() -> AlVal {
      if (al_is_null(r1) || al_is_null(tm)) {
        return r1;
      } else {
        return xa_air_r3ss_cu_ops(
          xa_air_term_args(tm),
          p_idx,
          al_has(dt, b),
          al_has(df, b),
          al_head(r1),
          al_tail(r1)
        );
      }
    }();
    if (al_is_null(r2)) {
      return nullptr;
    } else {
      return xa_air_r3ss_chk_uses(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        h,
        p_idx,
        dt,
        df,
        al_head(r2),
        al_tail(r2)
      );
    }
  }
}

/// Check instruction args in one block for `xa-air-r3ss-chk-uses`.
// local
[[nodiscard]] AlVal xa_air_r3ss_cu_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto p_idx, auto in_t, auto in_f, auto lt, auto lf) {
  if (i >= n) {
    return al_cons(lt, lf);
  } else {
    const auto r = xa_air_r3ss_cu_ops(xa_air_inst_args(al_vec_ref(iv, i)), p_idx, in_t, in_f, lt, lf);
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xa_air_r3ss_cu_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        p_idx,
        in_t,
        in_f,
        al_head(r),
        al_tail(r)
      );
    }
  }
}

/// Record `lt`/`lf` liveness of `p-idx` keys across operand list `ops`.
// local
[[nodiscard]] AlVal xa_air_r3ss_cu_ops(auto ops, auto p_idx, auto in_t, auto in_f, auto lt, auto lf) {
  if (al_is_null(ops)) {
    return al_cons(lt, lf);
  } else {
    const auto o = al_head(ops);
    const auto tg = xa_air_v_op_tag(o);
    if (al_eq(tg, al_sym("var"))) {
      const auto idx = al_get(p_idx, xa_air_v_op_arg1(o));
      if (al_is_null(idx) || (idx < int64_t{0})) {
        if ((!al_is_null(idx)) && (!al_truthy(in_t)) && (!al_truthy(in_f))) {
          return nullptr;
        } else {
          return xa_air_r3ss_cu_ops(al_tail(ops), p_idx, in_t, in_f, lt, lf);
        }
      } else if ((!al_truthy(in_t)) && (!al_truthy(in_f))) {
        return nullptr;
      } else {
        return xa_air_r3ss_cu_ops(
          al_tail(ops),
          p_idx,
          in_t,
          in_f,
          al_if(al_truthy(in_t), [&]() { return al_put(lt, idx, true); }, [&]() { return lt; }),
          al_if(al_truthy(in_f), [&]() { return al_put(lf, idx, true); }, [&]() { return lf; })
        );
      }
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_r3ss_cu_ops(
        xa_append_fast(al_nth(int64_t{2}, o), al_tail(ops)),
        p_idx,
        in_t,
        in_f,
        lt,
        lf
      );
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r3ss_cu_ops(
        al_cons(al_nth(int64_t{2}, o), al_tail(ops)),
        p_idx,
        in_t,
        in_f,
        lt,
        lf
      );
    } else {
      return xa_air_r3ss_cu_ops(al_tail(ops), p_idx, in_t, in_f, lt, lf);
    }
  }
}

/// Build renamed params + subst-map for one split arm (`lm`).
// local
[[nodiscard]] AlVal xa_air_r3ss_mk_arm_ps(auto hps, int64_t j, auto lm, auto sfx, auto vt, auto ps, auto sm) {
  if (al_is_null(hps)) {
    return al_cons(al_reverse(ps), sm);
  } else if (!(al_has(lm, j))) {
    return xa_air_r3ss_mk_arm_ps(al_tail(hps), al_fx_add(j, int64_t{1}), lm, sfx, vt, ps, sm);
  } else {
    const auto p = al_head(hps);
    const auto pn = xa_air_v_param_name(p);
    const auto nn = xa_air_opt_loop_fresh_blk(al_cat(pn, sfx), "", j, vt, AlMap{});
    return xa_air_r3ss_mk_arm_ps(
      al_tail(hps),
      al_fx_add(j, int64_t{1}),
      lm,
      sfx,
      al_put(vt, nn, true),
      al_cons(al_list(nn, xa_air_v_param_type(p), xa_air_v_param_facts(p)), ps),
      al_put(sm, pn, al_list(al_sym("var"), nn))
    );
  }
}

/// Static arm `'t`, `'f`, or `'u` for edge from `pb` passing `arg` to dispatch `(cmp pd k)`.
// local
[[nodiscard]] AlVal xa_air_r3ss_edge_dir(auto arg, int64_t pb, auto cmp, auto pd, auto k, auto dt, auto df, auto def_m, auto sw_m, auto dm, auto idom, int64_t nb) {
  if (al_eq(xa_air_v_op_tag(arg), al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(arg)))) {
    const auto v = xa_air_v_op_arg1(arg);
    if (al_truthy([&]() -> AlVal {
      if (al_equal(cmp, "l.eq")) {
        return (v == k);
      } else if (al_equal(cmp, "l.ne")) {
        return (!(v == k));
      } else if (al_equal(cmp, "l.lt")) {
        return (v < k);
      } else if (al_equal(cmp, "l.le")) {
        return (v <= k);
      } else if (al_equal(cmp, "l.gt")) {
        return (v > k);
      } else if (al_equal(cmp, "l.ge")) {
        return (v >= k);
      } else {
        return nullptr;
      }
    }())) {
      return true;
    } else {
      return al_sym("f");
    }
  } else if (al_eq(xa_air_v_op_tag(arg), al_sym("var")) && al_equal(xa_air_v_op_arg1(arg), pd)) {
    if (al_has(dt, pb)) {
      return true;
    } else if (al_has(df, pb)) {
      return al_sym("f");
    } else {
      return al_sym("u");
    }
  } else if (al_eq(xa_air_v_op_tag(arg), al_sym("var")) &&
    (xa_air_r3us_sw_at(al_list(al_sym("var"), pd), pb, sw_m, dm, idom, nb) <= int64_t{61})) {
    const auto ins = al_get(def_m, xa_air_v_op_arg1(arg));
    const auto iop = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ins)); });
    const auto as = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
    const auto d = [&]() -> AlVal {
      if ((al_equal(iop, "l.add") || al_equal(iop, "l.sub")) &&
        (xa_list_len(as) == int64_t{2}) &&
        al_equal(al_nth(int64_t{0}, as), al_list(al_sym("var"), pd)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
        (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{-16}) &&
        (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{16})) {
        if (al_equal(iop, "l.sub")) {
          return al_fx_sub(int64_t{0}, xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
        } else {
          return xa_air_v_op_arg1(al_nth(int64_t{1}, as));
        }
      } else {
        return int64_t{0};
      }
    }();
    if ((d > int64_t{0}) && al_has(dt, pb) && (al_equal(cmp, "l.gt") || al_equal(cmp, "l.ge"))) {
      return true;
    } else if ((d > int64_t{0}) && al_has(df, pb) && (al_equal(cmp, "l.lt") || al_equal(cmp, "l.le"))) {
      return al_sym("f");
    } else if ((d < int64_t{0}) && al_has(dt, pb) && (al_equal(cmp, "l.lt") || al_equal(cmp, "l.le"))) {
      return true;
    } else if ((d < int64_t{0}) && al_has(df, pb) && (al_equal(cmp, "l.gt") || al_equal(cmp, "l.ge"))) {
      return al_sym("f");
    } else {
      return al_sym("u");
    }
  } else {
    return al_sym("u");
  }
}

/// Redirect one `blk-ref` targeting `H` in block `pb`, returning `(list new-op ht-ed hf-ed)`.
// local
[[nodiscard]] AlVal xa_air_r3ss_rw_one(auto o, int64_t pb, auto st, auto ht_ed, auto hf_ed) {
  if (al_eq(xa_air_v_op_tag(o), al_sym("blk-ref")) &&
    al_equal(al_str(xa_air_v_op_arg1(o)), al_at_c<1>(st))) {
    const auto as = al_nth(int64_t{2}, o);
    const auto dir = xa_air_r3ss_edge_dir(
      al_nth(al_at_c<6>(st), as),
      pb,
      al_at_c<7>(st),
      al_at_c<8>(st),
      al_at_c<9>(st),
      al_at_c<10>(st),
      al_at_c<11>(st),
      al_at_c<18>(st),
      al_at_c<19>(st),
      al_at_c<20>(st),
      al_at_c<21>(st),
      al_at_c<22>(st)
    );
    if (al_eq(dir, true)) {
      return al_list(
        al_list(
          al_sym("blk-ref"),
          al_at_c<3>(st),
          xa_air_r3ss_flt(as, int64_t{0}, al_at_c<12>(st), nullptr, nullptr)
        ),
        true,
        hf_ed
      );
    } else if (al_eq(dir, al_sym("f"))) {
      return al_list(
        al_list(
          al_sym("blk-ref"),
          al_at_c<5>(st),
          xa_air_r3ss_flt(as, int64_t{0}, al_at_c<13>(st), nullptr, nullptr)
        ),
        ht_ed,
        true
      );
    } else {
      return al_list(o, ht_ed, hf_ed);
    }
  } else {
    return al_list(o, ht_ed, hf_ed);
  }
}

/// Redirect `blk-ref` edges to `H` in block `pb`, returning `(list ops ht-ed hf-ed)`.
// local
[[nodiscard]] AlVal xa_air_r3ss_rw_ops(auto ops, int64_t pb, auto st, auto ht_ed, auto hf_ed, auto acc) {
  if (al_is_null(ops)) {
    return al_list(al_reverse(acc), ht_ed, hf_ed);
  } else {
    const auto o = al_head(ops);
    const auto r = [&]() -> AlVal {
      if (al_eq(xa_air_v_op_tag(o), al_sym("sw-arm"))) {
        const auto r1 = xa_air_r3ss_rw_one(al_nth(int64_t{2}, o), pb, st, ht_ed, hf_ed);
        return al_list(
          al_list(al_sym("sw-arm"), al_nth(int64_t{1}, o), al_nth(int64_t{0}, r1)),
          al_nth(int64_t{1}, r1),
          al_nth(int64_t{2}, r1)
        );
      } else {
        return xa_air_r3ss_rw_one(o, pb, st, ht_ed, hf_ed);
      }
    }();
    return xa_air_r3ss_rw_ops(
      al_tail(ops),
      pb,
      st,
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_cons(al_nth(int64_t{0}, r), acc)
    );
  }
}

/// True when prefix insts `iv[i..end)` are pure metadata-free scalar ops not in `frefs`/`skip`.
// local
[[nodiscard]] AlVal xa_air_r3ss_pfx_ok(std::vector<AlVal> iv, int64_t i, int64_t end, auto frefs, auto skip) {
  if (i >= end) {
    return true;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    if (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      (!(al_has(frefs, xa_air_v_dst_name(al_head(ds))))) &&
      (!(al_equal(xa_air_v_dst_name(al_head(ds)), skip))) &&
      (al_equal(op, "l.shl") ||
        al_equal(op, "l.sar") ||
        al_equal(op, "l.and") ||
        al_equal(op, "l.or") ||
        al_equal(op, "l.xor") ||
        al_equal(op, "l.add") ||
        al_equal(op, "l.sub") ||
        al_equal(op, "l.val.bits"))) {
      return xa_air_r3ss_pfx_ok(iv, al_fx_add(i, int64_t{1}), end, frefs, skip);
    } else {
      return nullptr;
    }
  }
}

/// Clone prefix insts `iv[i..end)` with fresh dsts for one split arm, updating `sm`.
// local
[[nodiscard]] AlVal xa_air_r3ss_clone_pfx(std::vector<AlVal> iv, int64_t i, int64_t end, auto sfx, auto vt, auto sm, auto acc) {
  if (i >= end) {
    return al_cons(al_reverse(acc), sm);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto d0 = al_head(xa_air_inst_dsts(ins));
    const auto dn = xa_air_v_dst_name(d0);
    const auto ndn = xa_air_opt_loop_fresh_blk(al_cat(dn, sfx), "", i, vt, AlMap{});
    return xa_air_r3ss_clone_pfx(
      iv,
      al_fx_add(i, int64_t{1}),
      end,
      sfx,
      al_put(vt, ndn, true),
      al_put(sm, dn, al_list(al_sym("var"), ndn)),
      al_cons(xa_air_mk_inst(
        al_list(al_list(ndn, xa_air_v_dst_type(d0))),
        xa_air_inst_op(ins),
        xa_air_opt_subst_ops(xa_air_inst_args(ins), sm, nullptr),
        nullptr,
        xa_air_inst_src(ins),
        nullptr
      ), acc)
    );
  }
}

/// Add prefix dsts (`-1`) into `p-idx` or mark prefix-referenced header params live in `m`.
// local
[[nodiscard]] AlVal xa_air_r3ss_pfx_scan(std::vector<AlVal> iv, int64_t i, int64_t end, auto p_idx, auto mode, auto m) {
  if (i >= end) {
    return m;
  } else {
    return xa_air_r3ss_pfx_scan(
      iv,
      al_fx_add(i, int64_t{1}),
      end,
      p_idx,
      mode,
      al_if(al_eq(mode, al_sym("idx")), [&]() { return al_put(m, xa_air_v_dst_name(al_head(xa_air_inst_dsts(al_vec_ref(iv, i)))), int64_t{-1}); }, [&]() { return al_head(xa_air_r3ss_cu_ops(xa_air_inst_args(al_vec_ref(iv, i)), p_idx, true, nullptr, m, m)); })
    );
  }
}

/// Rewrite all blocks for one dispatch state-split of header `h`.
// local
[[nodiscard]] AlVal xa_air_r3ss_rw_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto st, auto ht_ed, auto hf_ed, auto acc) {
  if (b >= nb) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), ht_ed, hf_ed);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv0 = xa_air_blk_insts(blk);
    const auto tm0 = xa_air_blk_term(blk);
    const auto h = al_at_c<0>(st);
    const auto bt = al_at_c<2>(st);
    const auto bf = al_at_c<4>(st);
    const auto lsm = [&]() -> AlVal {
      if (al_has(al_at_c<10>(st), b)) {
        return al_at_c<16>(st);
      } else if (al_has(al_at_c<11>(st), b)) {
        return al_at_c<17>(st);
      } else {
        return nullptr;
      }
    }();
    const auto iv0b = [&]() -> AlVal {
      if (b == h) {
        return xa_air_list_to_vec(al_list(al_vec_ref(iv0, al_fx_sub(al_len(iv0), int64_t{1}))));
      } else if ((b == bt) && al_is_pair(al_at_c<23>(st))) {
        return xa_air_list_to_vec(
          xa_append_fast(
            al_at_c<23>(st),
            al_reverse(xa_air_opt_gvn_prefix(iv0, int64_t{0}, al_len(iv0), nullptr))
          )
        );
      } else if ((b == bf) && al_is_pair(al_at_c<24>(st))) {
        return xa_air_list_to_vec(
          xa_append_fast(
            al_at_c<24>(st),
            al_reverse(xa_air_opt_gvn_prefix(iv0, int64_t{0}, al_len(iv0), nullptr))
          )
        );
      } else {
        return iv0;
      }
    }();
    const auto iv1 = al_if(al_is_null(lsm), [&]() { return iv0b; }, [&]() { return xa_air_opt_subst_insts_if_changed(iv0b, int64_t{0}, al_len(iv0b), lsm); });
    const auto tm1 = al_if((al_is_null(tm0) || al_is_null(lsm)), [&]() { return tm0; }, [&]() { return xa_air_opt_subst_term(tm0, lsm); });
    const auto tr = [&]() -> AlVal {
      if (b == h) {
        const auto hvs = xa_air_opt_loop_param_vars(xa_air_blk_params(blk), nullptr);
        return al_list(
          xa_air_mk_term(
            "br",
            al_list(
              al_head(xa_air_term_args(tm0)),
              al_list(
                al_sym("blk-ref"),
                al_at_c<3>(st),
                xa_air_r3ss_flt(hvs, int64_t{0}, al_at_c<12>(st), nullptr, nullptr)
              ),
              al_list(
                al_sym("blk-ref"),
                al_at_c<5>(st),
                xa_air_r3ss_flt(hvs, int64_t{0}, al_at_c<13>(st), nullptr, nullptr)
              )
            ),
            xa_air_term_src(tm0),
            xa_air_term_attrs(tm0)
          ),
          ht_ed,
          hf_ed
        );
      } else if (al_is_null(tm1)) {
        return al_list(nullptr, ht_ed, hf_ed);
      } else {
        const auto rr = xa_air_r3ss_rw_ops(xa_air_term_args(tm1), b, st, ht_ed, hf_ed, nullptr);
        return al_list(
          xa_air_mk_term(
            xa_air_term_op(tm1),
            al_nth(int64_t{0}, rr),
            xa_air_term_src(tm1),
            xa_air_term_attrs(tm1)
          ),
          al_nth(int64_t{1}, rr),
          al_nth(int64_t{2}, rr)
        );
      }
    }();
    const auto nps = [&]() -> AlVal {
      if (b == bt) {
        return al_at_c<14>(st);
      } else if (b == bf) {
        return al_at_c<15>(st);
      } else {
        return xa_air_blk_params(blk);
      }
    }();
    const auto at0 = xa_air_blk_attrs(blk);
    const auto nat = al_if((((b == bt) || (b == bf)) && (!(al_truthy(xa_air_v_has_attr_p(at0, "loop-header"))))), [&]() { return al_cons("loop-header", at0); }, [&]() { return at0; });
    return xa_air_r3ss_rw_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      st,
      al_nth(int64_t{1}, tr),
      al_nth(int64_t{2}, tr),
      al_cons(xa_air_mk_blk(b, xa_air_blk_name(blk), nps, iv1, al_nth(int64_t{0}, tr), nat), acc)
    );
  }
}

/// Strip `"loop-header"` from split arms that received zero redirected edges.
// local
[[nodiscard]] AlVal xa_air_r3ss_fix_lh(std::vector<AlVal> blocks, int64_t bt, auto ht_ed, int64_t bf, auto hf_ed) {
  const auto e0 = [&]() -> AlVal {
    if (al_truthy(ht_ed)) {
      return AlMap{};
    } else {
      const auto bk = al_vec_ref(blocks, bt);
      return al_put(AlMap{}, bt, xa_air_mk_blk(
        bt,
        xa_air_blk_name(bk),
        xa_air_blk_params(bk),
        xa_air_blk_insts(bk),
        xa_air_blk_term(bk),
        xa_air_r3ss_rm_lh(xa_air_blk_attrs(bk), nullptr)
      ));
    }
  }();
  const auto e1 = [&]() -> AlVal {
    if (al_truthy(hf_ed)) {
      return e0;
    } else {
      const auto bk = al_vec_ref(blocks, bf);
      return al_put(e0, bf, xa_air_mk_blk(
        bf,
        xa_air_blk_name(bk),
        xa_air_blk_params(bk),
        xa_air_blk_insts(bk),
        xa_air_blk_term(bk),
        xa_air_r3ss_rm_lh(xa_air_blk_attrs(bk), nullptr)
      ));
    }
  }();
  if (al_len(e1) == int64_t{0}) {
    return blocks;
  } else {
    return xa_air_r2_apply_edits(blocks, int64_t{0}, al_len(blocks), e1, nullptr);
  }
}

/// Remove `"loop-header"` from an attribute list.
// local
[[nodiscard]] AlVal xa_air_r3ss_rm_lh(auto at, auto acc) {
  if (al_is_null(at)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(at), "loop-header")) {
    return xa_air_r3ss_rm_lh(al_tail(at), acc);
  } else {
    return xa_air_r3ss_rm_lh(al_tail(at), al_cons(al_head(at), acc));
  }
}

/// Count back-edges in `eds` passing constant `(i k)`.
// local
[[nodiscard]] int64_t xa_air_r3ss_cnt_eq_t(auto eds, auto body, auto k, int64_t nt) {
  if (al_is_null(eds)) {
    return nt;
  } else {
    const auto e = al_head(eds);
    return xa_air_r3ss_cnt_eq_t(
      al_tail(eds),
      body,
      k,
      [&]() -> AlVal {
        if (al_has(body, al_head(e)) &&
          al_eq(xa_air_v_op_tag(al_tail(e)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_tail(e)), k)) {
          return al_fx_add(nt, int64_t{1});
        } else {
          return nt;
        }
      }()
    );
  }
}

/// Preheader dispatch specialization for unknown-entry `pre -> H` when `>= 2` back-edges pass `(i k)`.
// local
[[nodiscard]] AlVal xa_air_r3ss_peel_entry(auto fn, std::vector<AlVal> blocks, int64_t nb, int64_t h, auto hnm, int64_t dp, auto k, auto preds_m, auto hm, auto bi, auto idom, auto rn, auto it, auto vt) {
  const auto hb = al_vec_ref(blocks, h);
  const auto hat = xa_air_blk_attrs(hb);
  const auto fat = xa_air_fn_attrs(fn);
  const auto body = xa_air_opt_licm_body_wl(al_get(hm, h), al_put(AlMap{}, h, true), preds_m, rn);
  const auto outs = xa_air_opt_licm_outside_preds(al_get(preds_m, h), body, nullptr);
  const auto pre = [&]() -> AlVal {
    if (al_is_pair(outs) &&
      al_is_null(al_tail(outs)) &&
      (!(al_head(outs) == h)) &&
      (!(al_truthy(xa_air_v_has_attr_p(hat, "r3ss-peeled")))) &&
      (!(al_truthy(xa_air_v_has_attr_p(hat, "cold")))) &&
      (!(al_truthy(xa_air_v_has_attr_p(fat, "opt-size")))) &&
      (!(al_truthy(xa_air_v_has_attr_p(fat, "wproof-body")))) &&
      (nb <= int64_t{800})) {
      return al_head(outs);
    } else {
      return int64_t{-1};
    }
  }();
  const auto pre_ea = al_if((pre >= int64_t{0}), [&]() { return xa_air_opt_loop_edge_args(al_vec_ref(blocks, pre), hnm); }, [&]() { return al_sym("no"); });
  const auto need = ((pre >= int64_t{0}) &&
    al_is_pair(pre_ea) &&
    (!(al_is_null(al_nth(dp, pre_ea)))) &&
    (!(al_eq(xa_air_v_op_tag(al_nth(dp, pre_ea)), al_sym("imm-i")))) &&
    (xa_air_r3ss_cnt_eq_t(
      xa_air_uiv2_edges(blocks, int64_t{0}, nb, hnm, dp, nullptr),
      body,
      k,
      int64_t{0}
    ) >= int64_t{2}));
  const auto dsr = al_if(al_truthy(need), [&]() { return xa_air_r3wg_dom_set(blocks, int64_t{0}, nb, h, idom, it, AlMap{}, int64_t{0}); }, [&]() { return nullptr; });
  const auto dset = al_if(((!al_is_null(dsr)) && (al_tail(dsr) <= int64_t{500})), [&]() { return al_head(dsr); }, [&]() { return nullptr; });
  const auto dks = al_if(al_is_null(dset), [&]() { return nullptr; }, [&]() { return al_map_keys(dset); });
  const auto db = al_if(al_is_null(dset), [&]() { return nullptr; }, [&]() { return xa_air_r3wg_dset(dks, int64_t{-1}, int64_t{0}, blocks, AlMap{}, AlMap{}); });
  const auto ok = al_and(
    (!al_is_null(db)),
    [&]() -> AlVal {
      return al_and(
        xa_air_r2u_no_esc(blocks, int64_t{0}, nb, dset, al_head(db)),
        [&]() -> AlVal {
          return xa_air_r2u_facts_clean_p(fn, blocks, al_head(db));
        }
      );
    }
  );
  if (!al_truthy(ok)) {
    return nullptr;
  } else {
    const auto sfx = xa_air_r2_pick_sfx(
      "_sp",
      al_map_keys(al_head(db)),
      al_map_keys(al_tail(db)),
      vt,
      bi,
      int64_t{0}
    );
    const auto vren = xa_air_r2u_build_vren(al_map_keys(al_head(db)), sfx, AlMap{});
    const auto dp_nm = xa_air_opt_loop_fresh_blk(al_cat(hnm, "_spd"), "", h, bi, AlMap{});
    const auto dps = al_head(xa_air_r3ss_mk_arm_ps(
      xa_air_blk_params(hb),
      int64_t{0},
      xa_air_r3mb_all_slots(xa_air_blk_params(hb), int64_t{0}, AlMap{}),
      "_sdp",
      vt,
      nullptr,
      AlMap{}
    ));
    const auto dpvs = xa_air_opt_loop_param_vars(dps, nullptr);
    const auto cnm = al_head(xa_air_opt_fresh_var("_spc_", int64_t{0}, vt));
    const auto dblk = xa_air_mk_blk(
      int64_t{-1},
      dp_nm,
      dps,
      xa_air_list_to_vec(
        al_list(
          xa_air_mk_inst(
            al_list(al_list(cnm, "b1")),
            "l.eq",
            al_list(al_nth(dp, dpvs), al_list(al_sym("imm-i"), k)),
            nullptr,
            nullptr,
            nullptr
          )
        )
      ),
      xa_air_mk_term(
        "br",
        al_list(
          al_list(al_sym("var"), cnm),
          al_list(
            al_sym("blk-ref"),
            al_cat(hnm, sfx),
            xa_air_uiv_set_nth(dpvs, dp, al_list(al_sym("imm-i"), k), nullptr)
          ),
          al_list(al_sym("blk-ref"), hnm, dpvs)
        ),
        nullptr,
        nullptr
      ),
      nullptr
    );
    const auto fblks = xa_air_r3ml_clone(
      dks,
      h,
      "r3ss-peeled",
      blocks,
      vren,
      al_tail(db),
      sfx,
      nullptr,
      nullptr,
      nullptr,
      nb,
      nullptr,
      nullptr
    );
    const auto npre = xa_air_opt_loop_retarget(
      al_vec_ref(blocks, pre),
      al_put(AlMap{}, hnm, dp_nm),
      nullptr,
      nullptr
    );
    const auto f1 = xa_air_opt_l_fn_core(
      xa_air_opt_rebuild_fn(
        fn,
        xa_air_opt_l_append_blks(
          xa_air_r3ml_mark_cold(
            blocks,
            int64_t{0},
            nb,
            h,
            "r3ss-peeled",
            pre,
            npre,
            dset,
            nullptr
          ),
          int64_t{0},
          nb,
          al_cons(dblk, fblks),
          nullptr
        )
      )
    );
    if (al_truthy(xa_air_opt_loop_fn_ok_p(f1))) {
      return f1;
    } else {
      return nullptr;
    }
  }
}

/// Try state-splitting the first eligible dispatch loop-header in `hdrs`.
// local
[[nodiscard]] AlVal xa_air_r3ss_scan(auto hdrs, auto fn, std::vector<AlVal> blocks, int64_t nb, auto preds_m, auto hm, auto bi, auto idom, auto pc, auto rn, auto it, auto frefs, auto def_m, auto ucnt_m, auto sw_m, auto dm, auto vt) {
  if (al_is_null(hdrs)) {
    return nullptr;
  } else {
    const auto h = al_head(hdrs);
    const auto hb = al_vec_ref(blocks, h);
    const auto hat = xa_air_blk_attrs(hb);
    const auto hnm = al_str(xa_air_blk_name(hb));
    const auto his = xa_air_blk_insts(hb);
    const auto ni = al_len(his);
    const auto htm = xa_air_blk_term(hb);
    const auto hps = xa_air_blk_params(hb);
    const auto ok0 = al_and(
      (h > int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          xa_air_v_has_attr_p(hat, "loop-header"),
          [&]() -> AlVal {
            return ((!(al_truthy(xa_air_v_has_attr_p(hat, "lv-bce-fh")))) &&
              (!(al_truthy(xa_air_v_has_attr_p(hat, "handler")))) &&
              (!(al_truthy(xa_air_v_has_attr_p(hat, "cold")))) &&
              (!(al_has(it, hnm))) &&
              (ni >= int64_t{1}) &&
              (ni <= int64_t{5}) &&
              al_is_pair(hps) &&
              (!al_is_null(htm)) &&
              al_equal(al_str(xa_air_term_op(htm)), "br") &&
              al_is_null(xa_air_term_attrs(htm)));
          }
        );
      }
    );
    if (!al_truthy(ok0)) {
      return xa_air_r3ss_scan(
        al_tail(hdrs),
        fn,
        blocks,
        nb,
        preds_m,
        hm,
        bi,
        idom,
        pc,
        rn,
        it,
        frefs,
        def_m,
        ucnt_m,
        sw_m,
        dm,
        vt
      );
    } else {
      const auto ci = al_vec_ref(his, al_fx_sub(ni, int64_t{1}));
      const auto cmp = al_str(xa_air_inst_op(ci));
      const auto cas = xa_air_inst_args(ci);
      const auto cds = xa_air_inst_dsts(ci);
      const auto tas = xa_air_term_args(htm);
      const auto p_idx0 = xa_air_r3ss_pidx(hps, int64_t{0}, frefs, AlMap{});
      const auto ok1 = al_and(
        (!al_is_null(p_idx0)),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(cds),
            [&]() -> AlVal {
              return al_and(
                al_is_null(al_tail(cds)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_get(ucnt_m, xa_air_v_dst_name(al_head(cds))), int64_t{1}),
                    [&]() -> AlVal {
                      return al_and(
                        (al_equal(cmp, "l.eq") ||
                          al_equal(cmp, "l.ne") ||
                          al_equal(cmp, "l.lt") ||
                          al_equal(cmp, "l.le") ||
                          al_equal(cmp, "l.gt") ||
                          al_equal(cmp, "l.ge")),
                        [&]() -> AlVal {
                          return al_and(
                            (xa_list_len(cas) == int64_t{2}),
                            [&]() -> AlVal {
                              return al_and(
                                al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_has(p_idx0, xa_air_v_op_arg1(al_nth(int64_t{0}, cas))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i")),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, cas))),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xa_air_r3ss_pfx_ok(
                                                  his,
                                                  int64_t{0},
                                                  al_fx_sub(ni, int64_t{1}),
                                                  frefs,
                                                  xa_air_v_op_arg1(al_nth(int64_t{0}, cas))
                                                ),
                                                [&]() -> AlVal {
                                                  return ((xa_list_len(tas) == int64_t{3}) &&
                                                    al_equal(al_nth(int64_t{0}, tas), al_list(al_sym("var"), xa_air_v_dst_name(al_head(cds)))) &&
                                                    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
                                                    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, tas))) &&
                                                    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")) &&
                                                    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, tas))));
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
      const auto btnm = al_if(al_truthy(ok1), [&]() { return al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))); }, [&]() { return ""; });
      const auto bfnm = al_if(al_truthy(ok1), [&]() { return al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))); }, [&]() { return ""; });
      const auto bt = al_if(al_truthy(ok1), [&]() { return al_get(bi, btnm); }, [&]() { return nullptr; });
      const auto bf = al_if(al_truthy(ok1), [&]() { return al_get(bi, bfnm); }, [&]() { return nullptr; });
      const auto ok2 = al_and(
        ok1,
        [&]() -> AlVal {
          return ((!al_is_null(bt)) &&
            (!al_is_null(bf)) &&
            (!(bt == h)) &&
            (!(bf == h)) &&
            (!(bt == bf)) &&
            al_equal(al_get(pc, bt), int64_t{1}) &&
            al_equal(al_get(pc, bf), int64_t{1}) &&
            al_is_null(xa_air_blk_params(al_vec_ref(blocks, bt))) &&
            al_is_null(xa_air_blk_params(al_vec_ref(blocks, bf))) &&
            (!(al_has(it, btnm))) &&
            (!(al_has(it, bfnm))) &&
            (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, bt)), "handler")))) &&
            (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, bf)), "handler")))) &&
            (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, bt)), "loop-header")))) &&
            (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, bf)), "loop-header")))));
        }
      );
      const auto dt = al_if(al_truthy(ok2), [&]() { return al_head(xa_air_r3wg_dom_set(blocks, int64_t{0}, nb, bt, idom, it, AlMap{}, int64_t{0})); }, [&]() { return nullptr; });
      const auto df = al_if(al_truthy(ok2), [&]() { return al_head(xa_air_r3wg_dom_set(blocks, int64_t{0}, nb, bf, idom, it, AlMap{}, int64_t{0})); }, [&]() { return nullptr; });
      const auto cu = [&]() -> AlVal {
        if ((!al_is_null(dt)) && (!al_is_null(df))) {
          return xa_air_r3ss_chk_uses(
            blocks,
            int64_t{0},
            nb,
            h,
            xa_air_r3ss_pfx_scan(
              his,
              int64_t{0},
              al_fx_sub(ni, int64_t{1}),
              p_idx0,
              al_sym("idx"),
              p_idx0
            ),
            dt,
            df,
            AlMap{},
            AlMap{}
          );
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(cu)) {
        return xa_air_r3ss_scan(
          al_tail(hdrs),
          fn,
          blocks,
          nb,
          preds_m,
          hm,
          bi,
          idom,
          pc,
          rn,
          it,
          frefs,
          def_m,
          ucnt_m,
          sw_m,
          dm,
          vt
        );
      } else {
        const auto pd = xa_air_v_op_arg1(al_nth(int64_t{0}, cas));
        const auto dp = al_get(p_idx0, pd);
        const auto kv = xa_air_v_op_arg1(al_nth(int64_t{1}, cas));
        const auto peeled = [&]() -> AlVal {
          if (al_equal(cmp, "l.eq")) {
            return xa_air_r3ss_peel_entry(
              fn,
              blocks,
              nb,
              h,
              hnm,
              dp,
              kv,
              preds_m,
              hm,
              bi,
              idom,
              rn,
              it,
              vt
            );
          } else {
            return nullptr;
          }
        }();
        if (!al_is_null(peeled)) {
          return peeled;
        } else {
          const auto lt = xa_air_r3ss_pfx_scan(
            his,
            int64_t{0},
            al_fx_sub(ni, int64_t{1}),
            p_idx0,
            al_sym("live"),
            al_head(cu)
          );
          const auto lf = xa_air_r3ss_pfx_scan(
            his,
            int64_t{0},
            al_fx_sub(ni, int64_t{1}),
            p_idx0,
            al_sym("live"),
            al_tail(cu)
          );
          const auto tp = xa_air_r3ss_mk_arm_ps(hps, int64_t{0}, lt, "_st", vt, nullptr, AlMap{});
          const auto fp = xa_air_r3ss_mk_arm_ps(hps, int64_t{0}, lf, "_sf", vt, nullptr, AlMap{});
          const auto pt = xa_air_r3ss_clone_pfx(
            his,
            int64_t{0},
            al_fx_sub(ni, int64_t{1}),
            "_pst",
            vt,
            al_tail(tp),
            nullptr
          );
          const auto pf = xa_air_r3ss_clone_pfx(
            his,
            int64_t{0},
            al_fx_sub(ni, int64_t{1}),
            "_psf",
            vt,
            al_tail(fp),
            nullptr
          );
          const auto rw = xa_air_r3ss_rw_blks(
            blocks,
            int64_t{0},
            nb,
            std::vector<AlVal>{
              h,
              hnm,
              bt,
              btnm,
              bf,
              bfnm,
              dp,
              cmp,
              pd,
              kv,
              dt,
              df,
              lt,
              lf,
              al_head(tp),
              al_head(fp),
              al_tail(pt),
              al_tail(pf),
              def_m,
              sw_m,
              dm,
              idom,
              nb,
              al_head(pt),
              al_head(pf),
            },
            nullptr,
            nullptr,
            nullptr
          );
          if ((!(al_truthy(al_nth(int64_t{1}, rw)))) && (!(al_truthy(al_nth(int64_t{2}, rw))))) {
            return xa_air_r3ss_scan(
              al_tail(hdrs),
              fn,
              blocks,
              nb,
              preds_m,
              hm,
              bi,
              idom,
              pc,
              rn,
              it,
              frefs,
              def_m,
              ucnt_m,
              sw_m,
              dm,
              vt
            );
          } else {
            const auto f1 = xa_air_opt_l_cfg_dce(
              xa_air_opt_rebuild_fn(
                fn,
                xa_air_r3ss_fix_lh(
                  al_nth(int64_t{0}, rw),
                  bt,
                  al_nth(int64_t{1}, rw),
                  bf,
                  al_nth(int64_t{2}, rw)
                )
              )
            );
            if (al_truthy(xa_air_opt_loop_fn_ok_p(f1))) {
              return f1;
            } else {
              return xa_air_r3ss_scan(
                al_tail(hdrs),
                fn,
                blocks,
                nb,
                preds_m,
                hm,
                bi,
                idom,
                pc,
                rn,
                it,
                frefs,
                def_m,
                ucnt_m,
                sw_m,
                dm,
                vt
              );
            }
          }
        }
      }
    }
  }
}

/// Run `rem` rounds of state-machine loop-header splitting + invariant param elimination.
// local
[[nodiscard]] AlVal xa_air_r3ss_rounds(auto fn, int64_t rem) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  if ((rem <= int64_t{0}) ||
    (nb < int64_t{4}) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb))) {
    return fn;
  } else {
    const auto bi = xa_air_fn_blkidx(fn);
    const auto vt = xa_air_fn_valtbl(fn);
    const auto pri = xa_air_opt_blks_pri(blocks, bi);
    const auto preds_m = al_nth(int64_t{0}, pri);
    const auto rpo = al_nth(int64_t{1}, pri);
    const auto idom = al_nth(int64_t{2}, pri);
    if ((!(xa_list_len(rpo) == nb)) || al_truthy(xa_air_opt_rpo_has_hcase_p(rpo, blocks))) {
      return fn;
    } else {
      const auto hm = xa_air_opt_licm_backedges(rpo, blocks, bi, idom, AlMap{});
      const auto hdrs = xa_air_opt_licm_headers(rpo, hm, nullptr);
      const auto pc = xa_air_opt_l_dp_pred_counts(blocks, int64_t{0}, nb, bi, AlMap{});
      const auto rn = xa_air_opt_build_rpo_num(rpo, int64_t{0}, AlMap{});
      const auto it = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
      const auto frefs = xa_air_uiv_fact_refs(
        fn,
        blocks,
        int64_t{0},
        nb,
        xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), AlMap{})
      );
      const auto def_m = al_nth(int64_t{0}, xa_air_r1_scan_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
      const auto ucnt_m = al_head(xa_air_r1_ucnt_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{}));
      const auto len_m = xa_air_bp_objlen_def_blk(blocks, int64_t{0}, nb, vt, AlMap{});
      const auto dm = xa_air_r3us_domw(blocks, int64_t{0}, nb, bi, pc, def_m, len_m, AlMap{});
      const auto sw2 = xa_air_r3us_sw_pass(
        blocks,
        int64_t{0},
        nb,
        xa_air_r3us_sw_pass(blocks, int64_t{0}, nb, AlMap{}, dm, idom, def_m, len_m, vt),
        dm,
        idom,
        def_m,
        len_m,
        vt
      );
      const auto hit = xa_air_r3ss_scan(
        hdrs,
        fn,
        blocks,
        nb,
        preds_m,
        hm,
        bi,
        idom,
        pc,
        rn,
        it,
        frefs,
        def_m,
        ucnt_m,
        sw2,
        dm,
        vt
      );
      if (al_is_null(hit)) {
        return fn;
      } else {
        return xa_air_r3ss_rounds(xa_air_r3ss_elim_inv(hit, int64_t{4}), al_fx_sub(rem, int64_t{1}));
      }
    }
  }
}

/// Public Pass 2 entry: state-machine loop-header dispatch splitting.
[[nodiscard]] AlVal xa_air_opt_r3_state_split_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    return xa_air_r3ss_rounds(xa_air_r3ss_elim_inv(fn, int64_t{4}), int64_t{4});
  }
}

/// True when every block in `bids` has zero calls, allocs, resizes, or `< 11`-offset stores.
// local
[[nodiscard]] AlVal xa_air_r3mb_pure_body_p(auto bids, std::vector<AlVal> blocks) {
  if (al_is_null(bids)) {
    return true;
  } else if (al_truthy(xa_air_r3mb_pure_iv_p(
    xa_air_blk_insts(al_vec_ref(blocks, al_head(bids))),
    int64_t{0},
    al_len(xa_air_blk_insts(al_vec_ref(blocks, al_head(bids))))
  ))) {
    return xa_air_r3mb_pure_body_p(al_tail(bids), blocks);
  } else {
    return nullptr;
  }
}

/// True when `iv[i..n)` contains no call, alloc, safepoint, barrier, volatile/atomic op, or `< 11`-offset store.
// local
[[nodiscard]] AlVal xa_air_r3mb_pure_iv_p(std::vector<AlVal> iv, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto info = xa_air_op_info(op);
    const auto rem = al_if((al_is_pair(as) && al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-type"))), [&]() { return al_tail(as); }, [&]() { return as; });
    const auto bad = al_or(
      al_is_null(info),
      [&]() -> AlVal {
        return al_or(
          xa_air_v_any_call_op_p(op),
          [&]() -> AlVal {
            return ((!((al_nth(int64_t{5}, info) & int64_t{481}) == int64_t{0})) ||
              (!((al_nth(int64_t{4}, info) & int64_t{156}) == int64_t{0})) ||
              al_equal(op, "l.memcpy") ||
              al_equal(op, "l.memset") ||
              al_equal(op, "l.tc.store") ||
              al_equal(op, "l.store.wb") ||
              ((al_equal(op, "l.store") || al_equal(op, "v.store")) &&
                ((xa_list_len(rem) < int64_t{2}) ||
                  (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, rem)), al_sym("imm-i")))) ||
                  (!(al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, rem)))))) ||
                  (xa_air_v_op_arg1(al_nth(int64_t{1}, rem)) < int64_t{11}))) ||
              (al_equal(op, "l.storex") &&
                ((xa_list_len(rem) < int64_t{5}) ||
                  (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, rem)), al_sym("imm-i")))) ||
                  (!(al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{3}, rem)))))) ||
                  (xa_air_v_op_arg1(al_nth(int64_t{3}, rem)) < int64_t{11}))));
          }
        );
      }
    );
    if (al_truthy(bad)) {
      return nullptr;
    } else {
      return xa_air_r3mb_pure_iv_p(iv, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Mode 3A: collect dominating `L >= kmin` facts for `len-m` vars.
// local
[[nodiscard]] AlVal xa_air_r3mb_da_scan(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t h, auto bi, auto idom, auto pc, auto def_m, auto len_m, auto km) {
  if (b >= nb) {
    return km;
  } else {
    const auto tm = xa_air_blk_term(al_vec_ref(blocks, b));
    const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto okb = ((!al_is_null(tm)) &&
      al_equal(al_str(xa_air_term_op(tm)), "br") &&
      (xa_list_len(tas) >= int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref")));
    const auto ci = al_if(al_truthy(okb), [&]() { return al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, tas))); }, [&]() { return nullptr; });
    const auto cop = al_if(al_is_null(ci), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ci)); });
    const auto cas = al_if(al_is_null(ci), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ci); });
    const auto tid = al_if(al_truthy(okb), [&]() { return al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas)))); }, [&]() { return nullptr; });
    const auto fid = al_if(al_truthy(okb), [&]() { return al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas)))); }, [&]() { return nullptr; });
    const auto k1 = [&]() -> AlVal {
      if ((!al_is_null(tid)) &&
        al_equal(al_get(pc, tid), int64_t{1}) &&
        al_truthy(xa_air_r1_dom_p(tid, h, idom, nb))) {
        return xa_air_r3mb_da_add(cop, cas, true, len_m, km);
      } else {
        return km;
      }
    }();
    const auto k2 = [&]() -> AlVal {
      if ((!al_is_null(fid)) &&
        al_equal(al_get(pc, fid), int64_t{1}) &&
        al_truthy(xa_air_r1_dom_p(fid, h, idom, nb))) {
        return xa_air_r3mb_da_add(cop, cas, nullptr, len_m, k1);
      } else {
        return k1;
      }
    }();
    return xa_air_r3mb_da_scan(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      h,
      bi,
      idom,
      pc,
      def_m,
      len_m,
      k2
    );
  }
}

/// Record a dominating `L >= lo` bound from one comparison edge.
// local
[[nodiscard]] AlVal xa_air_r3mb_da_add(auto cop, auto cas, auto on_t, auto len_m, auto km) {
  if (!((xa_list_len(cas) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")) &&
    al_has(len_m, xa_air_v_op_arg1(al_nth(int64_t{0}, cas))) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i")) &&
    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, cas)))))) {
    return km;
  } else {
    const auto lv = xa_air_v_op_arg1(al_nth(int64_t{0}, cas));
    const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, cas));
    const auto old = al_get(km, lv);
    const auto lo = [&]() -> AlVal {
      if (al_truthy(on_t) && (al_equal(cop, "l.gt") || al_equal(cop, "l.ugt")) && (k >= int64_t{0})) {
        return al_fx_add(k, int64_t{1});
      } else if (al_truthy(on_t) && (al_equal(cop, "l.ge") || al_equal(cop, "l.uge")) && (k >= int64_t{1})) {
        return k;
      } else if ((!al_truthy(on_t)) &&
        (al_equal(cop, "l.lt") || al_equal(cop, "l.ult")) &&
        (k >= int64_t{1})) {
        return k;
      } else if ((!al_truthy(on_t)) &&
        (al_equal(cop, "l.le") || al_equal(cop, "l.ule")) &&
        (k >= int64_t{0})) {
        return al_fx_add(k, int64_t{1});
      } else {
        return int64_t{0};
      }
    }();
    if ((lo > int64_t{0}) && (al_is_null(old) || (lo > old))) {
      return al_put(km, lv, lo);
    } else {
      return km;
    }
  }
}

/// Fold proven constant/masked `l.ult` checks across pure loop blocks (Mode 3A).
// local
[[nodiscard]] AlVal xa_air_r3mb_da_blks(auto bids, std::vector<AlVal> blocks, auto km, auto def_m, auto edits, auto chg) {
  if (al_is_null(bids)) {
    return al_cons(edits, chg);
  } else {
    const auto b = al_head(bids);
    const auto blk = al_if(al_has(edits, b), [&]() { return al_get(edits, b); }, [&]() { return al_vec_ref(blocks, b); });
    const auto r = xa_air_r3mb_da_fold_is(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      km,
      def_m,
      nullptr,
      nullptr
    );
    return xa_air_r3mb_da_blks(
      al_tail(bids),
      blocks,
      km,
      def_m,
      [&]() -> AlVal {
        if (al_truthy(al_tail(r))) {
          return al_put(edits, b, xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            al_head(r),
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
          ));
        } else {
          return edits;
        }
      }(),
      al_or(chg, [&]() -> AlVal { return al_tail(r); })
    );
  }
}

/// Fold `(l.ult C L)`, `(l.ult (l.and _ M) L)`, `(l.ult (l.sar (l.and _ M8) 3) L)`, and `(l.ult (l.add (l.and _ M) O) L)`.
// local
[[nodiscard]] AlVal xa_air_r3mb_da_fold_is(std::vector<AlVal> iv, int64_t i, int64_t n, auto km, auto def_m, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(xa_air_list_to_vec(al_reverse(acc)), chg);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto lo = [&]() -> AlVal {
      if (al_equal(al_str(xa_air_inst_op(ins)), "l.ult") &&
        al_is_pair(ds) &&
        al_is_null(al_tail(ds)) &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
        return al_get(km, xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
      } else {
        return nullptr;
      }
    }();
    const auto hit = [&]() -> AlVal {
      if (al_is_null(lo)) {
        return nullptr;
      } else {
        const auto a0 = al_nth(int64_t{0}, as);
        if (al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0)))) {
          return ((xa_air_v_op_arg1(a0) >= int64_t{0}) && (xa_air_v_op_arg1(a0) < lo));
        } else if (al_eq(xa_air_v_op_tag(a0), al_sym("var"))) {
          const auto di = al_get(def_m, xa_air_v_op_arg1(a0));
          const auto dop = al_if(al_is_null(di), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(di)); });
          const auto das = al_if(al_is_null(di), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(di); });
          if (al_equal(dop, "l.and") &&
            (xa_list_len(das) == int64_t{2}) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, das)), al_sym("imm-i")) &&
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, das))))) {
            return ((xa_air_v_op_arg1(al_nth(int64_t{1}, das)) >= int64_t{0}) &&
              (xa_air_v_op_arg1(al_nth(int64_t{1}, das)) < lo));
          } else if (al_equal(dop, "l.sar") &&
            (xa_list_len(das) == int64_t{2}) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, das)), al_sym("var")) &&
            al_equal(al_nth(int64_t{1}, das), sexp(al_sym("imm-i"), int64_t{3}))) {
            const auto ai = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, das)));
            const auto aas = al_if(((!al_is_null(ai)) && al_equal(al_str(xa_air_inst_op(ai)), "l.and")), [&]() { return xa_air_inst_args(ai); }, [&]() { return nullptr; });
            return al_and(
              (xa_list_len(aas) == int64_t{2}),
              [&]() -> AlVal {
                return al_and(
                  al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, aas)), al_sym("imm-i")),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, aas))),
                      [&]() -> AlVal {
                        return ((xa_air_v_op_arg1(al_nth(int64_t{1}, aas)) >= int64_t{0}) &&
                          (al_shr(xa_air_v_op_arg1(al_nth(int64_t{1}, aas)), int64_t{3}) < lo));
                      }
                    );
                  }
                );
              }
            );
          } else if (al_equal(dop, "l.add") &&
            (xa_list_len(das) == int64_t{2}) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, das)), al_sym("var")) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, das)), al_sym("imm-i")) &&
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, das)))) &&
            (xa_air_v_op_arg1(al_nth(int64_t{1}, das)) >= int64_t{0}) &&
            (xa_air_v_op_arg1(al_nth(int64_t{1}, das)) <= int64_t{1024})) {
            const auto ai = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, das)));
            const auto aas = al_if(((!al_is_null(ai)) && al_equal(al_str(xa_air_inst_op(ai)), "l.and")), [&]() { return xa_air_inst_args(ai); }, [&]() { return nullptr; });
            return al_and(
              (xa_list_len(aas) == int64_t{2}),
              [&]() -> AlVal {
                return al_and(
                  al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, aas)), al_sym("imm-i")),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, aas))),
                      [&]() -> AlVal {
                        return [&]() -> AlVal {
                          const auto m = xa_air_v_op_arg1(al_nth(int64_t{1}, aas));
                          const auto o = xa_air_v_op_arg1(al_nth(int64_t{1}, das));
                          return ((m >= int64_t{0}) && (m < lo) && (o < al_fx_sub(lo, m)));
                        }();
                      }
                    );
                  }
                );
              }
            );
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      }
    }();
    return xa_air_r3mb_da_fold_is(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      km,
      def_m,
      al_cons([&]() -> AlVal {
        if (al_truthy(hit)) {
          return xa_air_mk_inst(
            ds,
            "l.eq",
            sexp(sexp(al_sym("imm-i"), int64_t{0}), sexp(al_sym("imm-i"), int64_t{0})),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
          );
        } else {
          return ins;
        }
      }(), acc),
      al_or(chg, [&]() -> AlVal { return hit; })
    );
  }
}

/// Mode 3A driver: zero-cloning dominating-fact arena BCE across pure loops.
// local
[[nodiscard]] AlVal xa_air_r3mb_dom_arena(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto bi = xa_air_fn_blkidx(fn);
  const auto vt = xa_air_fn_valtbl(fn);
  if ((nb < int64_t{3}) || al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb))) {
    return fn;
  } else {
    const auto pri = xa_air_opt_blks_pri(blocks, bi);
    const auto preds_m = al_nth(int64_t{0}, pri);
    const auto rpo = al_nth(int64_t{1}, pri);
    const auto idom = al_nth(int64_t{2}, pri);
    if ((!(xa_list_len(rpo) == nb)) || al_truthy(xa_air_opt_rpo_has_hcase_p(rpo, blocks))) {
      return fn;
    } else {
      const auto hm = xa_air_opt_licm_backedges(rpo, blocks, bi, idom, AlMap{});
      const auto hdrs = xa_air_opt_licm_headers(rpo, hm, nullptr);
      const auto pc = xa_air_opt_l_dp_pred_counts(blocks, int64_t{0}, nb, bi, AlMap{});
      const auto rn = xa_air_opt_build_rpo_num(rpo, int64_t{0}, AlMap{});
      const auto def_m = al_nth(int64_t{0}, xa_air_r1_scan_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
      const auto len_m = xa_air_bp_objlen_def_blk(blocks, int64_t{0}, nb, vt, AlMap{});
      const auto r = xa_air_r3mb_da_hdrs(
        hdrs,
        blocks,
        nb,
        preds_m,
        hm,
        bi,
        idom,
        pc,
        rn,
        def_m,
        len_m,
        AlMap{},
        nullptr
      );
      if (!al_truthy(al_tail(r))) {
        return fn;
      } else {
        const auto f1 = xa_air_opt_l_fn_core(
          xa_air_opt_rebuild_fn(
            fn,
            xa_air_r2_apply_edits(blocks, int64_t{0}, nb, al_head(r), nullptr)
          )
        );
        if (al_truthy(xa_air_opt_loop_fn_ok_p(f1))) {
          return f1;
        } else {
          return fn;
        }
      }
    }
  }
}

/// Walk loop headers for Mode 3A dominating-arena BCE.
// local
[[nodiscard]] AlVal xa_air_r3mb_da_hdrs(auto hdrs, std::vector<AlVal> blocks, int64_t nb, auto preds_m, auto hm, auto bi, auto idom, auto pc, auto rn, auto def_m, auto len_m, auto edits, auto chg) {
  if (al_is_null(hdrs)) {
    return al_cons(edits, chg);
  } else {
    const auto h = al_head(hdrs);
    const auto km = xa_air_r3mb_da_scan(blocks, int64_t{0}, nb, h, bi, idom, pc, def_m, len_m, AlMap{});
    const auto bks = al_if((al_len(km) == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_map_keys(xa_air_opt_licm_body_wl(al_get(hm, h), al_put(AlMap{}, h, true), preds_m, rn)); });
    if (al_list_empty(bks) || (!(al_truthy(xa_air_r3mb_pure_body_p(bks, blocks))))) {
      return xa_air_r3mb_da_hdrs(
        al_tail(hdrs),
        blocks,
        nb,
        preds_m,
        hm,
        bi,
        idom,
        pc,
        rn,
        def_m,
        len_m,
        edits,
        chg
      );
    } else {
      const auto r = xa_air_r3mb_da_blks(bks, blocks, km, def_m, edits, chg);
      return xa_air_r3mb_da_hdrs(
        al_tail(hdrs),
        blocks,
        nb,
        preds_m,
        hm,
        bi,
        idom,
        pc,
        rn,
        def_m,
        len_m,
        al_head(r),
        al_tail(r)
      );
    }
  }
}

/// Constant step `k` (`-2..2`) if `op` is `p`, `p +/- k`, or `(l.sar (l.add/sub (l.shl p 3) 8*k) 3)`, else `99`.
// local
[[nodiscard]] int64_t xa_air_r3mb_step(auto op, auto p, auto def_m) {
  if (!(al_eq(xa_air_v_op_tag(op), al_sym("var")))) {
    return int64_t{99};
  } else if (al_equal(xa_air_v_op_arg1(op), p)) {
    return int64_t{0};
  } else {
    const auto ins = al_get(def_m, xa_air_v_op_arg1(op));
    const auto iop = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ins)); });
    const auto as = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
    if ((al_equal(iop, "l.add") || al_equal(iop, "l.sub")) &&
      (xa_list_len(as) == int64_t{2}) &&
      al_equal(al_nth(int64_t{0}, as), al_list(al_sym("var"), p)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) >= int64_t{-2}) &&
      (xa_air_v_op_arg1(al_nth(int64_t{1}, as)) <= int64_t{2})) {
      if (al_equal(iop, "l.sub")) {
        return al_fx_sub(int64_t{0}, xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
      } else {
        return xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      }
    } else if (al_equal(iop, "l.sar") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{3})) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var"))) {
      const auto ai = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
      const auto aop = al_if(al_is_null(ai), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ai)); });
      const auto aas = al_if(al_is_null(ai), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ai); });
      if ((al_equal(aop, "l.add") || al_equal(aop, "l.sub")) &&
        (xa_list_len(aas) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, aas)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, aas)), al_sym("imm-i")) &&
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, aas)))) &&
        ((xa_air_v_op_arg1(al_nth(int64_t{1}, aas)) & int64_t{7}) == int64_t{0}) &&
        (xa_air_v_op_arg1(al_nth(int64_t{1}, aas)) >= int64_t{-16}) &&
        (xa_air_v_op_arg1(al_nth(int64_t{1}, aas)) <= int64_t{16}) &&
        al_truthy([&]() -> AlVal {
          const auto si = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, aas)));
          return ((!al_is_null(si)) &&
            al_equal(al_str(xa_air_inst_op(si)), "l.shl") &&
            al_equal(xa_air_inst_args(si), al_list(al_list(al_sym("var"), p), sexp(al_sym("imm-i"), int64_t{3}))));
        }())) {
        const auto k = al_shr(xa_air_v_op_arg1(al_nth(int64_t{1}, aas)), int64_t{3});
        if (al_equal(aop, "l.sub")) {
          return al_fx_sub(int64_t{0}, k);
        } else {
          return k;
        }
      } else {
        return int64_t{99};
      }
    } else {
      return int64_t{99};
    }
  }
}

/// Match header `h` guard on `i64` param `idx` (`'up` or `'down`), accepting `nz-d` (`idx == 0`) strictly on `'up` for `idx`.
// local
[[nodiscard]] AlVal xa_air_r3mb_hdr_guard(int64_t h, std::vector<AlVal> blocks, auto bi, auto body, auto def_m) {
  const auto hb = al_vec_ref(blocks, h);
  const auto his = xa_air_blk_insts(hb);
  const auto tm = xa_air_blk_term(hb);
  const auto hps = xa_air_blk_params(hb);
  if (al_is_null(tm) ||
    (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
    al_is_null(hps) ||
    (al_len(his) == int64_t{0})) {
    return nullptr;
  } else {
    const auto tas = xa_air_term_args(tm);
    const auto c0 = [&]() -> AlVal {
      if ((xa_list_len(tas) >= int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var"))) {
        return xa_air_v_op_arg1(al_nth(int64_t{0}, tas));
      } else {
        return "";
      }
    }();
    const auto ci = al_get(def_m, c0);
    const auto cop = al_if(al_is_null(ci), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ci)); });
    const auto cas = al_if(al_is_null(ci), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ci); });
    const auto f0 = [&]() -> AlVal {
      if ((xa_list_len(tas) >= int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref"))) {
        return al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))));
      } else {
        return nullptr;
      }
    }();
    if (al_equal(cop, "l.eq") &&
      (xa_list_len(cas) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")) &&
      al_equal(al_nth(int64_t{1}, cas), sexp(al_sym("imm-i"), int64_t{0})) &&
      (!al_is_null(f0)) &&
      (!(f0 == h)) &&
      al_is_null(xa_air_blk_params(al_vec_ref(blocks, f0)))) {
      const auto g = xa_air_r3mb_cmp_blk(f0, hps, blocks, bi, body, def_m);
      if (al_is_null(g) ||
        (!(al_eq(al_head(g), al_sym("up")))) ||
        (!(al_equal(al_nth(int64_t{0}, cas), al_list(al_sym("var"), al_nth(int64_t{1}, g)))))) {
        return nullptr;
      } else {
        return xa_append_fast(g, al_list(c0));
      }
    } else {
      const auto g = xa_air_r3mb_cmp_blk(h, hps, blocks, bi, body, def_m);
      if (al_is_null(g)) {
        return nullptr;
      } else {
        return xa_append_fast(g, al_list(nullptr));
      }
    }
  }
}

/// Index of `i64` param `pn` in `ps`, or `-1`.
// local
[[nodiscard]] int64_t xa_air_r3mb_ppos(auto ps, auto pn, int64_t j) {
  if (al_is_null(ps)) {
    return int64_t{-1};
  } else if (al_equal(xa_air_v_param_name(al_head(ps)), pn) &&
    al_equal(al_str(xa_air_v_param_type(al_head(ps))), "i64")) {
    return j;
  } else {
    return xa_air_r3mb_ppos(al_tail(ps), pn, al_fx_add(j, int64_t{1}));
  }
}

/// Match `'up` (`idx [+1] < lim`) or `'down` (`idx >= lo`) loop exit compare in block `b` using `body` membership.
// local
[[nodiscard]] AlVal xa_air_r3mb_cmp_blk(int64_t b, auto hps, std::vector<AlVal> blocks, auto bi, auto body, auto def_m) {
  const auto tm = xa_air_blk_term(al_vec_ref(blocks, b));
  const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
  if (al_is_null(tm) ||
    (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
    (xa_list_len(tas) < int64_t{3}) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var")))) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref")))) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas)), al_sym("blk-ref"))))) {
    return nullptr;
  } else {
    const auto ci = al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, tas)));
    const auto cop = al_if(al_is_null(ci), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(ci)); });
    const auto cas = al_if(al_is_null(ci), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ci); });
    const auto tid = al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))));
    const auto fid = al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))));
    if (al_is_null(tid) || al_is_null(fid) || (!(xa_list_len(cas) == int64_t{2}))) {
      return nullptr;
    } else {
      const auto a0 = al_nth(int64_t{0}, cas);
      const auto a1 = al_nth(int64_t{1}, cas);
      const auto t_in = al_has(body, tid);
      const auto f_in = al_has(body, fid);
      const auto iv0 = [&]() -> AlVal {
        if (!(al_eq(xa_air_v_op_tag(a0), al_sym("var")))) {
          return nullptr;
        } else if (xa_air_r3mb_ppos(hps, xa_air_v_op_arg1(a0), int64_t{0}) >= int64_t{0}) {
          return al_cons(xa_air_v_op_arg1(a0), int64_t{0});
        } else {
          const auto ai = al_get(def_m, xa_air_v_op_arg1(a0));
          const auto aas = al_if(((!al_is_null(ai)) && al_equal(al_str(xa_air_inst_op(ai)), "l.add")), [&]() { return xa_air_inst_args(ai); }, [&]() { return nullptr; });
          if ((xa_list_len(aas) == int64_t{2}) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, aas)), al_sym("var")) &&
            al_equal(al_nth(int64_t{1}, aas), sexp(al_sym("imm-i"), int64_t{1})) &&
            (xa_air_r3mb_ppos(hps, xa_air_v_op_arg1(al_nth(int64_t{0}, aas)), int64_t{0}) >= int64_t{0})) {
            return al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, aas)), int64_t{1});
          } else {
            return nullptr;
          }
        }
      }();
      if (al_is_null(iv0)) {
        return nullptr;
      } else {
        const auto idx = al_head(iv0);
        const auto off = al_tail(iv0);
        const auto ip = xa_air_r3mb_ppos(hps, idx, int64_t{0});
        const auto lp = al_if(al_eq(xa_air_v_op_tag(a1), al_sym("var")), [&]() { return xa_air_r3mb_ppos(hps, xa_air_v_op_arg1(a1), int64_t{0}); }, [&]() { return int64_t{-1}; });
        const auto lo_ok = al_or(
          al_eq(xa_air_v_op_tag(a1), al_sym("var")),
          [&]() -> AlVal {
            return al_and(
              al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")),
              [&]() -> AlVal {
                return al_and(
                  xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1)),
                  [&]() -> AlVal {
                    return (xa_air_v_op_arg1(a1) >= int64_t{0});
                  }
                );
              }
            );
          }
        );
        if (al_equal(cop, "l.ge") &&
          (off == int64_t{0}) &&
          al_truthy(f_in) &&
          ((lp >= int64_t{0}) || al_eq(xa_air_v_op_tag(a1), al_sym("var")))) {
          return al_list(al_sym("up"), idx, ip, a1, lp, int64_t{0}, fid);
        } else if (al_equal(cop, "l.lt") &&
          al_truthy(t_in) &&
          ((lp >= int64_t{0}) || al_eq(xa_air_v_op_tag(a1), al_sym("var")))) {
          return al_list(al_sym("up"), idx, ip, a1, lp, off, tid);
        } else if (al_equal(cop, "l.lt") && (off == int64_t{0}) && al_truthy(f_in) && al_truthy(lo_ok)) {
          return al_list(al_sym("down"), idx, ip, a1, lp, int64_t{0}, fid);
        } else if (al_equal(cop, "l.ge") && (off == int64_t{0}) && al_truthy(t_in) && al_truthy(lo_ok)) {
          return al_list(al_sym("down"), idx, ip, a1, lp, int64_t{0}, tid);
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Verify every back-edge advances `idx` (and optional `lim`) monotonically inside `tbid` (never both `ks > 0` and `ls < 0`).
// local
[[nodiscard]] AlVal xa_air_r3mb_all_backs(auto backs, int64_t h, auto hnm, auto dir, auto idx, int64_t ip, auto lim, int64_t lp, int64_t tbid, std::vector<AlVal> blocks, auto idom, int64_t nb, auto def_m, int64_t s, int64_t ld) {
  if (al_is_null(backs)) {
    if (s == int64_t{0}) {
      return nullptr;
    } else {
      return al_cons(s, ld);
    }
  } else {
    const auto pb = al_head(backs);
    const auto ea = xa_air_opt_loop_edge_args(al_vec_ref(blocks, pb), hnm);
    if (!al_is_pair(ea)) {
      return nullptr;
    } else {
      const auto ks = xa_air_r3mb_step(al_nth(ip, ea), idx, def_m);
      const auto ls = al_if((lp >= int64_t{0}), [&]() { return xa_air_r3mb_step(al_nth(lp, ea), xa_air_v_op_arg1(lim), def_m); }, [&]() { return int64_t{0}; });
      const auto in_t = xa_air_r1_dom_p(tbid, pb, idom, nb);
      const auto ok = [&]() -> AlVal {
        if (al_eq(dir, al_sym("up"))) {
          return al_and(
            al_or(
              (ks == int64_t{0}),
              [&]() -> AlVal {
                return al_and(in_t, [&]() -> AlVal { return ((ks == int64_t{1}) || (ks == int64_t{2})); });
              }
            ),
            [&]() -> AlVal {
              return al_and(
                al_or(
                  (ls == int64_t{0}),
                  [&]() -> AlVal {
                    return al_and(in_t, [&]() -> AlVal { return (ls == int64_t{-2}); });
                  }
                ),
                [&]() -> AlVal {
                  return ((!((ks > int64_t{0}) && (ls < int64_t{0}))) &&
                    ((ks == int64_t{0}) || (s == int64_t{0}) || (ks == s)));
                }
              );
            }
          );
        } else if (al_eq(dir, al_sym("down"))) {
          return al_and(
            al_or(
              (ks == int64_t{0}),
              [&]() -> AlVal {
                return al_and(in_t, [&]() -> AlVal { return (ks == int64_t{-1}); });
              }
            ),
            [&]() -> AlVal {
              return (ls == int64_t{0});
            }
          );
        } else {
          return nullptr;
        }
      }();
      if (!al_truthy(ok)) {
        return nullptr;
      } else {
        return xa_air_r3mb_all_backs(
          al_tail(backs),
          h,
          hnm,
          dir,
          idx,
          ip,
          lim,
          lp,
          tbid,
          blocks,
          idom,
          nb,
          def_m,
          al_if((ks == int64_t{0}), [&]() { return s; }, [&]() { return ks; }),
          al_if((ls == int64_t{0}), [&]() { return ld; }, [&]() { return ls; })
        );
      }
    }
  }
}

/// True when `a0` of `(l.ult a0 L)` inside `tbid` is guaranteed `<u L` by Mode-3B spec `sp` (`lim - 2` requires `s == 2` or `off == 1`).
// local
[[nodiscard]] AlVal xa_air_r3mb_ult_hit_p(auto a0, int64_t b, auto sp, auto idom, int64_t nb, auto def_m) {
  if (!(al_truthy(xa_air_r1_dom_p(al_at_c<6>(sp), b, idom, nb)))) {
    return nullptr;
  } else {
    const auto dir = al_at_c<0>(sp);
    const auto idx = al_at_c<1>(sp);
    const auto lim = al_at_c<2>(sp);
    const auto s = al_at_c<3>(sp);
    const auto ld = al_at_c<4>(sp);
    const auto base = al_at_c<7>(sp);
    if (al_eq(dir, al_sym("up"))) {
      const auto ki = xa_air_r3mb_step(a0, idx, def_m);
      const auto kl = al_if(al_eq(xa_air_v_op_tag(lim), al_sym("var")), [&]() { return xa_air_r3mb_step(a0, xa_air_v_op_arg1(lim), def_m); }, [&]() { return int64_t{99}; });
      return ((ki == int64_t{0}) ||
        ((s == int64_t{2}) && (ki == int64_t{1})) ||
        ((ld == int64_t{-2}) &&
          ((kl == int64_t{-1}) ||
            ((kl == int64_t{-2}) && ((s == int64_t{2}) || (al_at_c<5>(sp) == int64_t{1}))))));
    } else if (al_eq(dir, al_sym("down"))) {
      if (al_is_null(base)) {
        return (xa_air_r3mb_step(a0, idx, def_m) == int64_t{0});
      } else {
        return al_and(
          al_eq(xa_air_v_op_tag(a0), al_sym("var")),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto di = al_get(def_m, xa_air_v_op_arg1(a0));
              const auto as = al_if(((!al_is_null(di)) && al_equal(al_str(xa_air_inst_op(di)), "l.add")), [&]() { return xa_air_inst_args(di); }, [&]() { return nullptr; });
              return ((xa_list_len(as) == int64_t{2}) &&
                ((al_equal(al_nth(int64_t{0}, as), al_list(al_sym("var"), base)) &&
                    al_equal(al_nth(int64_t{1}, as), al_list(al_sym("var"), idx))) ||
                  (al_equal(al_nth(int64_t{1}, as), al_list(al_sym("var"), base)) &&
                    al_equal(al_nth(int64_t{0}, as), al_list(al_sym("var"), idx)))));
            }();
          }
        );
      }
    } else {
      return nullptr;
    }
  }
}

/// Count foldable `l.ult` sites in `bids` (or locate optional `'down` invariant `base` when `sp` is nil).
// local
[[nodiscard]] AlVal xa_air_r3mb_scan_hits(auto bids, std::vector<AlVal> blocks, auto sp, auto idx, auto lv, auto idom, int64_t nb, auto def_m, auto acc) {
  if (al_is_null(bids)) {
    return acc;
  } else {
    const auto b = al_head(bids);
    const auto iv = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto r = xa_air_r3mb_scan_is(iv, int64_t{0}, al_len(iv), b, sp, idx, lv, idom, nb, def_m, acc);
    if (al_is_null(sp) && (!al_is_null(r))) {
      return r;
    } else {
      return xa_air_r3mb_scan_hits(al_tail(bids), blocks, sp, idx, lv, idom, nb, def_m, r);
    }
  }
}

/// Instruction scan helper for `xa-air-r3mb-scan-hits`.
// local
[[nodiscard]] AlVal xa_air_r3mb_scan_is(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto sp, auto idx, auto lv, auto idom, int64_t nb, auto def_m, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto as = xa_air_inst_args(ins);
    const auto ok = (al_equal(al_str(xa_air_inst_op(ins)), "l.ult") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_equal(al_nth(int64_t{1}, as), al_list(
        al_sym("var"),
        al_if(al_is_null(sp), [&]() { return lv; }, [&]() { return al_at_c<8>(sp); })
      )));
    if (!al_is_null(sp)) {
      return xa_air_r3mb_scan_is(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        sp,
        idx,
        lv,
        idom,
        nb,
        def_m,
        [&]() -> AlVal {
          if (al_truthy(ok) &&
            al_truthy(xa_air_r3mb_ult_hit_p(al_nth(int64_t{0}, as), b, sp, idom, nb, def_m))) {
            return al_fx_add(acc, int64_t{1});
          } else {
            return acc;
          }
        }()
      );
    } else {
      const auto di = al_if((al_truthy(ok) && al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var"))), [&]() { return al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as))); }, [&]() { return nullptr; });
      const auto das = al_if(((!al_is_null(di)) && al_equal(al_str(xa_air_inst_op(di)), "l.add")), [&]() { return xa_air_inst_args(di); }, [&]() { return nullptr; });
      const auto b0 = [&]() -> AlVal {
        if ((xa_list_len(das) == int64_t{2}) &&
          al_equal(al_nth(int64_t{1}, das), al_list(al_sym("var"), idx)) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, das)), al_sym("var"))) {
          return xa_air_v_op_arg1(al_nth(int64_t{0}, das));
        } else if ((xa_list_len(das) == int64_t{2}) &&
          al_equal(al_nth(int64_t{0}, das), al_list(al_sym("var"), idx)) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, das)), al_sym("var"))) {
          return xa_air_v_op_arg1(al_nth(int64_t{1}, das));
        } else {
          return nullptr;
        }
      }();
      if (!al_is_null(b0)) {
        return b0;
      } else {
        return xa_air_r3mb_scan_is(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          b,
          sp,
          idx,
          lv,
          idom,
          nb,
          def_m,
          acc
        );
      }
    }
  }
}

/// Pick first dominating `len-m` var `L` with `>= 1` foldable `l.ult` site in `bks`.
// local
[[nodiscard]] AlVal xa_air_r3mb_pick_len(auto lks, auto bks, int64_t h, std::vector<AlVal> blocks, auto dir, auto idx, auto lim, int64_t s, int64_t ld, int64_t off, int64_t tbid, auto nz_d, auto idom, int64_t nb, auto def_m, auto len_m, auto vt) {
  if (al_is_null(lks)) {
    return nullptr;
  } else {
    const auto lv = al_head(lks);
    const auto lb = al_get(len_m, lv);
    if (al_is_null(lb) || (lb == h) || (!(al_truthy(xa_air_r1_dom_p(lb, h, idom, nb))))) {
      return xa_air_r3mb_pick_len(
        al_tail(lks),
        bks,
        h,
        blocks,
        dir,
        idx,
        lim,
        s,
        ld,
        off,
        tbid,
        nz_d,
        idom,
        nb,
        def_m,
        len_m,
        vt
      );
    } else {
      const auto sp0 = std::vector<AlVal>{dir, idx, lim, s, ld, off, tbid, nullptr, lv, nz_d};
      if (xa_air_r3mb_scan_hits(bks, blocks, sp0, idx, lv, idom, nb, def_m, int64_t{0}) > int64_t{0}) {
        return sp0;
      } else {
        const auto bs = al_if(al_eq(dir, al_sym("down")), [&]() { return xa_air_r3mb_scan_hits(bks, blocks, nullptr, idx, lv, idom, nb, def_m, nullptr); }, [&]() { return nullptr; });
        const auto bdb = al_if(al_is_null(bs), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{3}, xa_air_v_val_entry(bs, vt)); });
        const auto sp1 = [&]() -> AlVal {
          if ((!al_is_null(bs)) &&
            (!al_is_null(bdb)) &&
            ((bdb < int64_t{0}) || ((!(bdb == h)) && al_truthy(xa_air_r1_dom_p(bdb, h, idom, nb))))) {
            return std::vector<AlVal>{dir, idx, lim, s, ld, off, tbid, bs, lv, nz_d};
          } else {
            return nullptr;
          }
        }();
        if ((!al_is_null(sp1)) &&
          (xa_air_r3mb_scan_hits(bks, blocks, sp1, idx, lv, idom, nb, def_m, int64_t{0}) > int64_t{0})) {
          return sp1;
        } else {
          return xa_air_r3mb_pick_len(
            al_tail(lks),
            bks,
            h,
            blocks,
            dir,
            idx,
            lim,
            s,
            ld,
            off,
            tbid,
            nz_d,
            idom,
            nb,
            def_m,
            len_m,
            vt
          );
        }
      }
    }
  }
}

/// Fold proven `l.ult`, `nz-d`, and nowrap `shl3`-step `l.sar 3` on `idx` (and `'up` `lim`) inside cloned fast `body` blocks.
// local
[[nodiscard]] AlVal xa_air_r3mb_fold_is(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto sp, auto idom, int64_t nb, auto def_m, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    const auto one = (al_is_pair(ds) && al_is_null(al_tail(ds)));
    const auto dn = al_if(al_truthy(one), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return ""; });
    const auto nz_d = al_at_c<9>(sp);
    const auto idx = al_at_c<1>(sp);
    const auto is_s3 = al_and(
      one,
      [&]() -> AlVal {
        return (al_equal(op, "l.sar") &&
          (xa_list_len(as) == int64_t{2}) &&
          al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{3})) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")));
      }
    );
    const auto ki = al_if(al_truthy(is_s3), [&]() { return xa_air_r3mb_step(al_list(al_sym("var"), dn), idx, def_m); }, [&]() { return int64_t{99}; });
    const auto kl = [&]() -> AlVal {
      if (al_eq(al_at_c<0>(sp), al_sym("up")) &&
        al_truthy(is_s3) &&
        (ki == int64_t{99}) &&
        al_eq(xa_air_v_op_tag(al_at_c<2>(sp)), al_sym("var"))) {
        return xa_air_r3mb_step(al_list(al_sym("var"), dn), xa_air_v_op_arg1(al_at_c<2>(sp)), def_m);
      } else {
        return int64_t{99};
      }
    }();
    const auto ni = [&]() -> AlVal {
      if ((!al_is_null(nz_d)) && al_equal(dn, nz_d)) {
        return xa_air_mk_inst(
          ds,
          "l.eq",
          sexp(sexp(al_sym("imm-i"), int64_t{0}), sexp(al_sym("imm-i"), int64_t{1})),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
      } else if (al_truthy(one) &&
        al_equal(op, "l.ult") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_equal(al_nth(int64_t{1}, as), al_list(al_sym("var"), al_at_c<8>(sp))) &&
        al_truthy(xa_air_r3mb_ult_hit_p(al_nth(int64_t{0}, as), b, sp, idom, nb, def_m))) {
        return xa_air_mk_inst(
          ds,
          "l.eq",
          sexp(sexp(al_sym("imm-i"), int64_t{0}), sexp(al_sym("imm-i"), int64_t{0})),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
      } else if ((ki >= int64_t{-2}) && (ki <= int64_t{2}) && (!(ki == int64_t{0}))) {
        return xa_air_mk_inst(
          ds,
          "l.add",
          al_list(al_list(al_sym("var"), idx), al_list(al_sym("imm-i"), ki)),
          nullptr,
          xa_air_inst_src(ins),
          nullptr
        );
      } else if ((kl >= int64_t{-2}) && (kl <= int64_t{2}) && (!(kl == int64_t{0}))) {
        return xa_air_mk_inst(
          ds,
          "l.add",
          al_list(al_at_c<2>(sp), al_list(al_sym("imm-i"), kl)),
          nullptr,
          xa_air_inst_src(ins),
          nullptr
        );
      } else {
        return ins;
      }
    }();
    return xa_air_r3mb_fold_is(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      sp,
      idom,
      nb,
      def_m,
      al_cons(ni, acc)
    );
  }
}

/// Chain dispatch guard clauses (`(insts . b1-var)`) into `br` blocks targeting `fast-ref` or `slow-ref`.
// local
[[nodiscard]] AlVal xa_air_r3mb_chain(auto cls, int64_t k, auto dp_nm, auto dps, auto slow_ref, auto fast_ref, auto acc) {
  const auto cl = al_head(cls);
  const auto nm = al_if((k == int64_t{0}), [&]() { return dp_nm; }, [&]() { return al_cat(dp_nm, "_d", al_str(k)); });
  const auto tref = [&]() -> AlVal {
    if (al_is_null(al_tail(cls))) {
      return fast_ref;
    } else {
      return al_list(
        al_sym("blk-ref"),
        al_cat(dp_nm, "_d", al_str(al_fx_add(k, int64_t{1}))),
        nullptr
      );
    }
  }();
  const auto blk = xa_air_mk_blk(
    int64_t{-1},
    nm,
    al_if((k == int64_t{0}), [&]() { return dps; }, [&]() { return nullptr; }),
    xa_air_list_to_vec(al_head(cl)),
    xa_air_mk_term(
      "br",
      al_list(al_list(al_sym("var"), al_tail(cl)), tref, slow_ref),
      nullptr,
      nullptr
    ),
    nullptr
  );
  if (al_is_null(al_tail(cls))) {
    return al_reverse(al_cons(blk, acc));
  } else {
    return xa_air_r3mb_chain(
      al_tail(cls),
      al_fx_add(k, int64_t{1}),
      dp_nm,
      dps,
      slow_ref,
      fast_ref,
      al_cons(blk, acc)
    );
  }
}

/// Build Mode-3B preheader dispatch blocks checking all overflow-free entry bounds.
// local
[[nodiscard]] AlVal xa_air_r3mb_disp(auto dp_nm, auto hnm, auto fnm, auto hps, int64_t ip, int64_t lp, auto sp, auto vt) {
  const auto dps = al_head(xa_air_r3ss_mk_arm_ps(
    hps,
    int64_t{0},
    xa_air_r3mb_all_slots(hps, int64_t{0}, AlMap{}),
    "_mbd",
    vt,
    nullptr,
    AlMap{}
  ));
  const auto dpvs = xa_air_opt_loop_param_vars(dps, nullptr);
  const auto io = al_nth(ip, dpvs);
  const auto lo = al_if((lp >= int64_t{0}), [&]() { return al_nth(lp, dpvs); }, [&]() { return al_at_c<2>(sp); });
  const auto lv = al_list(al_sym("var"), al_at_c<8>(sp));
  const auto f0 = xa_air_opt_fresh_var("_mbc_", int64_t{0}, vt);
  const auto f1 = xa_air_opt_fresh_var("_mbc_", al_tail(f0), vt);
  const auto f2 = xa_air_opt_fresh_var("_mbc_", al_tail(f1), vt);
  const auto f3 = xa_air_opt_fresh_var("_mbc_", al_tail(f2), vt);
  const auto f4 = xa_air_opt_fresh_var("_mbc_", al_tail(f3), vt);
  const auto f5 = xa_air_opt_fresh_var("_mbc_", al_tail(f4), vt);
  const auto c0 = al_head(f0);
  const auto c1 = al_head(f1);
  const auto c2 = al_head(f2);
  const auto c3 = al_head(f3);
  const auto c4 = al_head(f4);
  const auto c5 = al_head(f5);
  const auto cls = [&]() -> AlVal {
    if (al_eq(al_at_c<0>(sp), al_sym("up"))) {
      const auto cl0 = al_list(
        al_cons(al_list(
          xa_air_mk_inst(
            al_list(al_list(c0, "b1")),
            "l.ge",
            al_list(
              io,
              al_list(al_sym("imm-i"), (al_is_null(al_at_c<9>(sp)) ? int64_t{0} : int64_t{1}))
            ),
            nullptr,
            nullptr,
            nullptr
          )
        ), c0),
        al_cons(al_list(
          xa_air_mk_inst(
            al_list(al_list(c1, "b1")),
            "l.ule",
            al_list(io, lo),
            nullptr,
            nullptr,
            nullptr
          )
        ), c1),
        al_cons(al_list(
          xa_air_mk_inst(
            al_list(al_list(c2, "b1")),
            "l.ule",
            al_list(lo, lv),
            nullptr,
            nullptr,
            nullptr
          )
        ), c2)
      );
      if ((al_at_c<3>(sp) == int64_t{2}) && (al_at_c<5>(sp) == int64_t{0})) {
        return xa_append_fast(
          cl0,
          al_list(
            al_cons(al_list(
              xa_air_mk_inst(
                al_list(al_list(c3, "i64")),
                "l.xor",
                al_list(io, lo),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                al_list(al_list(c4, "i64")),
                "l.and",
                al_list(al_list(al_sym("var"), c3), sexp(al_sym("imm-i"), int64_t{1})),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                al_list(al_list(c5, "b1")),
                "l.eq",
                al_list(al_list(al_sym("var"), c4), sexp(al_sym("imm-i"), int64_t{0})),
                nullptr,
                nullptr,
                nullptr
              )
            ), c5)
          )
        );
      } else {
        return cl0;
      }
    } else {
      const auto bs = al_at_c<7>(sp);
      const auto cl0 = [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(lo), al_sym("imm-i"))) {
          return nullptr;
        } else {
          return al_list(
            al_cons(al_list(
              xa_air_mk_inst(
                al_list(al_list(c0, "b1")),
                "l.ge",
                al_list(lo, sexp(al_sym("imm-i"), int64_t{0})),
                nullptr,
                nullptr,
                nullptr
              )
            ), c0)
          );
        }
      }();
      if (al_is_null(bs)) {
        return xa_append_fast(
          cl0,
          al_list(
            al_cons(al_list(
              xa_air_mk_inst(
                al_list(al_list(c1, "b1")),
                "l.ult",
                al_list(io, lv),
                nullptr,
                nullptr,
                nullptr
              )
            ), c1)
          )
        );
      } else {
        return xa_append_fast(
          cl0,
          al_list(
            al_cons(al_list(
              xa_air_mk_inst(
                al_list(al_list(c1, "b1")),
                "l.ge",
                al_list(io, sexp(al_sym("imm-i"), int64_t{0})),
                nullptr,
                nullptr,
                nullptr
              )
            ), c1),
            al_cons(al_list(
              xa_air_mk_inst(
                al_list(al_list(c2, "b1")),
                "l.ult",
                al_list(al_list(al_sym("var"), bs), lv),
                nullptr,
                nullptr,
                nullptr
              )
            ), c2),
            al_cons(al_list(
              xa_air_mk_inst(
                al_list(al_list(c3, "i64")),
                "l.add",
                al_list(al_list(al_sym("var"), bs), io),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                al_list(al_list(c4, "b1")),
                "l.ult",
                al_list(al_list(al_sym("var"), c3), lv),
                nullptr,
                nullptr,
                nullptr
              )
            ), c4)
          )
        );
      }
    }
  }();
  return xa_air_r3mb_chain(
    cls,
    int64_t{0},
    dp_nm,
    dps,
    al_list(al_sym("blk-ref"), hnm, dpvs),
    al_list(al_sym("blk-ref"), fnm, dpvs),
    nullptr
  );
}

/// Build a full index map `0..len(ps)-1 -> t`.
// local
[[nodiscard]] AlVal xa_air_r3mb_all_slots(auto ps, int64_t j, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    return xa_air_r3mb_all_slots(al_tail(ps), al_fx_add(j, int64_t{1}), al_put(m, j, true));
  }
}

/// Try Mode-3B preheader-versioned multi-latch BCE on the first eligible loop header in `hdrs` (`ml-only` prioritizes outer/multi-latch).
// local
[[nodiscard]] AlVal xa_air_r3mb_ver_hdrs(auto hdrs, auto fn, std::vector<AlVal> blocks, int64_t nb, auto preds_m, auto hm, auto bi, auto idom, auto pc, auto rn, auto it, auto def_m, auto len_m, auto lks, auto vt, auto ml_only) {
  if (al_is_null(hdrs)) {
    return nullptr;
  } else {
    const auto h = al_head(hdrs);
    const auto hb = al_vec_ref(blocks, h);
    const auto hnm = al_str(xa_air_blk_name(hb));
    const auto hat = xa_air_blk_attrs(hb);
    const auto backs = al_get(hm, h);
    const auto body = xa_air_opt_licm_body_wl(backs, al_put(AlMap{}, h, true), preds_m, rn);
    const auto bks = al_map_keys(body);
    const auto outs = xa_air_opt_licm_outside_preds(al_get(preds_m, h), body, nullptr);
    const auto pre = [&]() -> AlVal {
      if ((h > int64_t{0}) &&
        ((!al_truthy(ml_only)) || al_is_pair(al_tail(backs))) &&
        al_is_pair(outs) &&
        al_is_null(al_tail(outs)) &&
        (!(al_head(outs) == h)) &&
        al_truthy(xa_air_v_has_attr_p(hat, "loop-header")) &&
        (!(al_truthy(xa_air_v_has_attr_p(hat, "r3mlb-done")))) &&
        (!(al_truthy(xa_air_v_has_attr_p(hat, "cold")))) &&
        (!(al_truthy(xa_air_v_has_attr_p(hat, "handler")))) &&
        (!(al_has(it, hnm))) &&
        al_truthy(xa_air_r3mb_pure_body_p(bks, blocks))) {
        return al_head(outs);
      } else {
        return int64_t{-1};
      }
    }();
    const auto gd = al_if((pre >= int64_t{0}), [&]() { return xa_air_r3mb_hdr_guard(h, blocks, bi, body, def_m); }, [&]() { return nullptr; });
    const auto br = [&]() -> AlVal {
      if (al_is_null(gd)) {
        return nullptr;
      } else {
        return xa_air_r3mb_all_backs(
          backs,
          h,
          hnm,
          al_nth(int64_t{0}, gd),
          al_nth(int64_t{1}, gd),
          al_nth(int64_t{2}, gd),
          al_nth(int64_t{3}, gd),
          al_nth(int64_t{4}, gd),
          al_nth(int64_t{6}, gd),
          blocks,
          idom,
          nb,
          def_m,
          int64_t{0},
          int64_t{0}
        );
      }
    }();
    const auto lim_ok = al_and(
      (!al_is_null(br)),
      [&]() -> AlVal {
        return al_or(
          (al_nth(int64_t{4}, gd) >= int64_t{0}),
          [&]() -> AlVal {
            return al_or(
              al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, gd)), al_sym("imm-i")),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto ldb = al_nth(int64_t{3}, xa_air_v_val_entry(xa_air_v_op_arg1(al_nth(int64_t{3}, gd)), vt));
                  return al_and(
                    (!al_is_null(ldb)),
                    [&]() -> AlVal {
                      return al_or(
                        (ldb < int64_t{0}),
                        [&]() -> AlVal {
                          return al_and((!(ldb == h)), [&]() -> AlVal { return xa_air_r1_dom_p(ldb, h, idom, nb); });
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
    const auto sp = [&]() -> AlVal {
      if (al_truthy(lim_ok)) {
        return xa_air_r3mb_pick_len(
          lks,
          bks,
          h,
          blocks,
          al_nth(int64_t{0}, gd),
          al_nth(int64_t{1}, gd),
          al_nth(int64_t{3}, gd),
          al_head(br),
          al_tail(br),
          al_nth(int64_t{5}, gd),
          al_nth(int64_t{6}, gd),
          al_nth(int64_t{7}, gd),
          idom,
          nb,
          def_m,
          len_m,
          vt
        );
      } else {
        return nullptr;
      }
    }();
    const auto dsr = al_if(al_is_null(sp), [&]() { return nullptr; }, [&]() { return xa_air_r3wg_dom_set(blocks, int64_t{0}, nb, h, idom, it, AlMap{}, int64_t{0}); });
    const auto dset = al_if(((!al_is_null(dsr)) && (al_tail(dsr) <= int64_t{900})), [&]() { return al_head(dsr); }, [&]() { return nullptr; });
    const auto dks = al_if(al_is_null(dset), [&]() { return nullptr; }, [&]() { return al_map_keys(dset); });
    const auto db = al_if(al_is_null(dset), [&]() { return nullptr; }, [&]() { return xa_air_r3wg_dset(dks, int64_t{-1}, int64_t{0}, blocks, AlMap{}, AlMap{}); });
    const auto ok = al_and(
      (!al_is_null(db)),
      [&]() -> AlVal {
        return al_and(
          xa_air_r2u_no_esc(blocks, int64_t{0}, nb, dset, al_head(db)),
          [&]() -> AlVal {
            return xa_air_r2u_facts_clean_p(fn, blocks, al_head(db));
          }
        );
      }
    );
    if (!al_truthy(ok)) {
      return xa_air_r3mb_ver_hdrs(
        al_tail(hdrs),
        fn,
        blocks,
        nb,
        preds_m,
        hm,
        bi,
        idom,
        pc,
        rn,
        it,
        def_m,
        len_m,
        lks,
        vt,
        ml_only
      );
    } else {
      const auto sfx = xa_air_r2_pick_sfx(
        "_mlf",
        al_map_keys(al_head(db)),
        al_map_keys(al_tail(db)),
        vt,
        bi,
        int64_t{0}
      );
      const auto vren = xa_air_r2u_build_vren(al_map_keys(al_head(db)), sfx, AlMap{});
      const auto dp_nm = xa_air_opt_loop_fresh_blk(al_cat(hnm, "_mld"), "", h, bi, AlMap{});
      const auto dblks = xa_air_r3mb_disp(
        dp_nm,
        hnm,
        al_cat(hnm, sfx),
        xa_air_blk_params(hb),
        al_nth(int64_t{2}, gd),
        al_nth(int64_t{4}, gd),
        sp,
        vt
      );
      const auto fblks = xa_air_r3ml_clone(
        dks,
        h,
        "r3mlb-done",
        blocks,
        vren,
        al_tail(db),
        sfx,
        sp,
        body,
        idom,
        nb,
        def_m,
        nullptr
      );
      const auto npre = xa_air_opt_loop_retarget(
        al_vec_ref(blocks, pre),
        al_put(AlMap{}, hnm, dp_nm),
        nullptr,
        nullptr
      );
      const auto f1 = xa_air_opt_l_fn_core(
        xa_air_opt_rebuild_fn(
          fn,
          xa_air_opt_l_append_blks(
            xa_air_r3ml_mark_cold(blocks, int64_t{0}, nb, h, "r3mlb-done", pre, npre, dset, nullptr),
            int64_t{0},
            nb,
            xa_append_fast(dblks, fblks),
            nullptr
          )
        )
      );
      if (al_truthy(xa_air_opt_loop_fn_ok_p(f1))) {
        return f1;
      } else {
        return xa_air_r3mb_ver_hdrs(
          al_tail(hdrs),
          fn,
          blocks,
          nb,
          preds_m,
          hm,
          bi,
          idom,
          pc,
          rn,
          it,
          def_m,
          len_m,
          lks,
          vt,
          ml_only
        );
      }
    }
  }
}

/// Run `rem` rounds of Mode-3B preheader-versioned multi-latch BCE (multi-latch headers before inner single-latch).
// local
[[nodiscard]] AlVal xa_air_r3mb_ver_rounds(auto fn, int64_t rem) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto at = xa_air_fn_attrs(fn);
  if ((rem <= int64_t{0}) ||
    (nb < int64_t{4}) ||
    (nb > int64_t{1600}) ||
    al_truthy(xa_air_v_has_attr_p(at, "opt-size")) ||
    al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb))) {
    return fn;
  } else {
    const auto bi = xa_air_fn_blkidx(fn);
    const auto vt = xa_air_fn_valtbl(fn);
    const auto pri = xa_air_opt_blks_pri(blocks, bi);
    const auto preds_m = al_nth(int64_t{0}, pri);
    const auto rpo = al_nth(int64_t{1}, pri);
    const auto idom = al_nth(int64_t{2}, pri);
    if ((!(xa_list_len(rpo) == nb)) || al_truthy(xa_air_opt_rpo_has_hcase_p(rpo, blocks))) {
      return fn;
    } else {
      const auto hm = xa_air_opt_licm_backedges(rpo, blocks, bi, idom, AlMap{});
      const auto hdrs = xa_air_opt_licm_headers(rpo, hm, nullptr);
      const auto pc = xa_air_opt_l_dp_pred_counts(blocks, int64_t{0}, nb, bi, AlMap{});
      const auto rn = xa_air_opt_build_rpo_num(rpo, int64_t{0}, AlMap{});
      const auto it = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
      const auto def_m = al_nth(int64_t{0}, xa_air_r1_scan_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
      const auto len_m = xa_air_bp_objlen_def_blk(blocks, int64_t{0}, nb, vt, AlMap{});
      const auto lks = al_map_keys(len_m);
      const auto hit = [&]() -> AlVal {
        const auto h0 = xa_air_r3mb_ver_hdrs(
          hdrs,
          fn,
          blocks,
          nb,
          preds_m,
          hm,
          bi,
          idom,
          pc,
          rn,
          it,
          def_m,
          len_m,
          lks,
          vt,
          true
        );
        if (!al_is_null(h0)) {
          return h0;
        } else {
          return xa_air_r3mb_ver_hdrs(
            hdrs,
            fn,
            blocks,
            nb,
            preds_m,
            hm,
            bi,
            idom,
            pc,
            rn,
            it,
            def_m,
            len_m,
            lks,
            vt,
            nullptr
          );
        }
      }();
      if (al_is_null(hit)) {
        return fn;
      } else {
        return xa_air_r3mb_ver_rounds(hit, al_fx_sub(rem, int64_t{1}));
      }
    }
  }
}

/// Public Pass 3 entry: dominating-arena BCE (Mode 3A) + multi-latch monotone-IV BCE (Mode 3B).
[[nodiscard]] AlVal xa_air_opt_r3_ml_bce_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    return xa_air_r3mb_ver_rounds(xa_air_r3mb_dom_arena(fn), int64_t{6});
  }
}

/// Pass 4: scan instructions for invariant `(l.uge L k); (l.sub L k); (l.select g d 0)` triples to hoist/CSE.
// local
[[nodiscard]] AlVal xa_air_r3hl_scan(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t b, auto len_m, auto idom, int64_t nb, auto ucnt_m, auto seen, auto hm, auto sm, auto acc, auto chg) {
  if (i >= n) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), seen, hm, sm, chg);
  } else {
    const auto i0 = al_vec_ref(iv, i);
    const auto as0 = xa_air_inst_args(i0);
    const auto ds0 = xa_air_inst_dsts(i0);
    const auto ok0 = al_and(
      (al_fx_add(i, int64_t{3}) <= n),
      [&]() -> AlVal {
        return al_and(
          al_equal(al_str(xa_air_inst_op(i0)), "l.uge"),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(ds0),
              [&]() -> AlVal {
                return al_and(
                  al_is_null(al_tail(ds0)),
                  [&]() -> AlVal {
                    return al_and(
                      (xa_list_len(as0) == int64_t{2}),
                      [&]() -> AlVal {
                        return al_and(
                          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as0)), al_sym("var")),
                          [&]() -> AlVal {
                            return al_and(
                              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as0)), al_sym("imm-i")),
                              [&]() -> AlVal {
                                return al_and(
                                  xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, as0))),
                                  [&]() -> AlVal {
                                    return [&]() -> AlVal {
                                      const auto lb = al_get(len_m, xa_air_v_op_arg1(al_nth(int64_t{0}, as0)));
                                      return al_and(
                                        (!al_is_null(lb)),
                                        [&]() -> AlVal {
                                          return al_and((!(lb == b)), [&]() -> AlVal { return xa_air_r1_dom_p(lb, b, idom, nb); });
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
    const auto i1 = al_if(al_truthy(ok0), [&]() { return al_vec_ref(iv, al_fx_add(i, int64_t{1})); }, [&]() { return nullptr; });
    const auto i2 = al_if(al_truthy(ok0), [&]() { return al_vec_ref(iv, al_fx_add(i, int64_t{2})); }, [&]() { return nullptr; });
    const auto gn = al_if(al_truthy(ok0), [&]() { return xa_air_v_dst_name(al_head(ds0)); }, [&]() { return ""; });
    const auto dn = al_if((al_truthy(ok0) && al_is_pair(xa_air_inst_dsts(i1))), [&]() { return xa_air_v_dst_name(al_head(xa_air_inst_dsts(i1))); }, [&]() { return ""; });
    const auto ok = al_and(
      ok0,
      [&]() -> AlVal {
        return (al_equal(al_str(xa_air_inst_op(i1)), "l.sub") &&
          al_equal(xa_air_inst_args(i1), as0) &&
          al_equal(al_str(xa_air_inst_op(i2)), "l.select") &&
          al_is_pair(xa_air_inst_dsts(i2)) &&
          al_equal(xa_air_inst_args(i2), al_list(
            al_list(al_sym("var"), gn),
            al_list(al_sym("var"), dn),
            sexp(al_sym("imm-i"), int64_t{0})
          )) &&
          al_equal(al_get(ucnt_m, gn), int64_t{1}) &&
          al_equal(al_get(ucnt_m, dn), int64_t{1}));
      }
    );
    if (!al_truthy(ok)) {
      return xa_air_r3hl_scan(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        b,
        len_m,
        idom,
        nb,
        ucnt_m,
        seen,
        hm,
        sm,
        al_cons(i0, acc),
        chg
      );
    } else {
      const auto lv = xa_air_v_op_arg1(al_nth(int64_t{0}, as0));
      const auto lb = al_get(len_m, lv);
      const auto key = al_cat(lv, ":", al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, as0))));
      const auto ln = xa_air_v_dst_name(al_head(xa_air_inst_dsts(i2)));
      const auto ex = al_get(seen, key);
      if (!al_is_null(ex)) {
        return xa_air_r3hl_scan(
          iv,
          al_fx_add(i, int64_t{3}),
          n,
          b,
          len_m,
          idom,
          nb,
          ucnt_m,
          seen,
          hm,
          al_put(sm, ln, al_list(al_sym("var"), ex)),
          acc,
          true
        );
      } else {
        return xa_air_r3hl_scan(
          iv,
          al_fx_add(i, int64_t{3}),
          n,
          b,
          len_m,
          idom,
          nb,
          ucnt_m,
          al_put(seen, key, ln),
          al_put(hm, lb, al_cons(i2, al_cons(i1, al_cons(i0, al_get(hm, lb))))),
          sm,
          acc,
          true
        );
      }
    }
  }
}

/// Scan all blocks for `xa-air-opt-r3-hoist-len-sub-fn`.
// local
[[nodiscard]] AlVal xa_air_r3hl_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto len_m, auto idom, auto ucnt_m, auto seen, auto hm, auto sm, auto acc, auto chg) {
  if (b >= nb) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), hm, sm, chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto r = xa_air_r3hl_scan(
      iv,
      int64_t{0},
      al_len(iv),
      b,
      len_m,
      idom,
      nb,
      ucnt_m,
      seen,
      hm,
      sm,
      nullptr,
      nullptr
    );
    return xa_air_r3hl_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      len_m,
      idom,
      ucnt_m,
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r),
      al_cons([&]() -> AlVal {
        if (al_truthy(al_nth(int64_t{4}, r))) {
          return xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            al_nth(int64_t{0}, r),
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
          );
        } else {
          return blk;
        }
      }(), acc),
      al_or(chg, [&]() -> AlVal { return al_nth(int64_t{4}, r); })
    );
  }
}

/// Append hoisted `(l.uge; l.sub; l.select)` triples into their dominating defining blocks.
// local
[[nodiscard]] AlVal xa_air_r3hl_ins(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto hm, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto hi = al_get(hm, b);
    const auto iv = xa_air_blk_insts(blk);
    return xa_air_r3hl_ins(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      hm,
      al_cons([&]() -> AlVal {
        if (al_is_null(hi)) {
          return blk;
        } else {
          return xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_opt_licm_vec_append(iv, int64_t{0}, al_len(iv), al_reverse(hi), nullptr),
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
          );
        }
      }(), acc)
    );
  }
}

/// Public Pass 4 entry: hoist & CSE loop-invariant clamped `L - k` window-guard triples.
[[nodiscard]] AlVal xa_air_opt_r3_hoist_len_sub_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto vt = xa_air_fn_valtbl(fn);
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    (nb < int64_t{3}) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb))) {
    return fn;
  } else {
    const auto idom = al_nth(int64_t{2}, xa_air_opt_blks_pri(blocks, xa_air_fn_blkidx(fn)));
    const auto len_m = xa_air_bp_objlen_def_blk(blocks, int64_t{0}, nb, vt, AlMap{});
    const auto r = [&]() -> AlVal {
      if (al_len(len_m) == int64_t{0}) {
        return al_list(blocks, AlMap{}, AlMap{}, nullptr);
      } else {
        return xa_air_r3hl_blks(
          blocks,
          int64_t{0},
          nb,
          len_m,
          idom,
          al_head(xa_air_r1_ucnt_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{})),
          AlMap{},
          AlMap{},
          AlMap{},
          nullptr,
          nullptr
        );
      }
    }();
    if (!(al_truthy(al_nth(int64_t{3}, r)))) {
      return fn;
    } else {
      const auto nfn = xa_air_opt_rebuild_fn(
        fn,
        xa_air_opt_apply_subst_blks(
          xa_air_r3hl_ins(al_nth(int64_t{0}, r), int64_t{0}, nb, al_nth(int64_t{1}, r), nullptr),
          int64_t{0},
          nb,
          al_nth(int64_t{2}, r),
          nullptr
        )
      );
      if (al_truthy(xa_air_opt_loop_fn_ok_p(nfn))) {
        return nfn;
      } else {
        return fn;
      }
    }
  }
}

/// True when operand list `as` references any `uiv2xv_` reboxed exit var.
// local
[[nodiscard]] AlVal xa_air_r3ml_ops_uivx_p(auto as) {
  if (al_is_null(as)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
    al_truthy([&]() -> AlVal {
      const auto s = xa_air_v_op_arg1(al_head(as));
      return ((al_len(s) >= int64_t{7}) && al_equal(al_sub(s, int64_t{0}, int64_t{7}), "uiv2xv_"));
    }())) {
    return true;
  } else {
    return xa_air_r3ml_ops_uivx_p(al_tail(as));
  }
}

/// Scan `blocks` for pre-PTW `rt_fbip_*` (`'fbip`), `call.rt` `uiv2xv_` (`'uivx`), hot `(l.shl _ (i 3))` (`'shl3`), or hot `l.ult` (`'ult`).
// local
[[nodiscard]] int64_t xa_air_r3ml_scan_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto mode, int64_t acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto at = xa_air_blk_attrs(blk);
    const auto iv = xa_air_blk_insts(blk);
    const auto hot = (al_eq(mode, al_sym("shl3")) || al_eq(mode, al_sym("ult")));
    const auto n1 = [&]() -> AlVal {
      if (al_truthy(hot) &&
        (al_truthy(xa_air_v_has_attr_p(at, "cold")) ||
          al_truthy(xa_air_v_has_attr_p(at, "pwf-cold")))) {
        return acc;
      } else {
        return xa_air_r3ml_scan_iv(iv, int64_t{0}, al_len(iv), mode, acc);
      }
    }();
    if ((!al_truthy(hot)) && (n1 > int64_t{0})) {
      return int64_t{1};
    } else {
      return xa_air_r3ml_scan_blks(blocks, al_fx_add(b, int64_t{1}), nb, mode, n1);
    }
  }
}

/// Instruction scan helper for `xa-air-r3ml-scan-blks`.
// local
[[nodiscard]] int64_t xa_air_r3ml_scan_iv(std::vector<AlVal> iv, int64_t i, int64_t n, auto mode, int64_t acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto hit = [&]() -> AlVal {
      if (al_eq(mode, al_sym("fbip"))) {
        return al_and(
          al_equal(op, "call.rt"),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(as),
              [&]() -> AlVal {
                return al_and(
                  al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      const auto s = al_str(xa_air_v_op_arg1(al_head(as)));
                      return ((al_len(s) >= int64_t{8}) && al_equal(al_sub(s, int64_t{0}, int64_t{8}), "rt_fbip_"));
                    }();
                  }
                );
              }
            );
          }
        );
      } else if (al_eq(mode, al_sym("uivx"))) {
        return al_and(
          al_equal(op, "call.rt"),
          [&]() -> AlVal {
            return al_and(al_is_pair(as), [&]() -> AlVal { return xa_air_r3ml_ops_uivx_p(al_tail(as)); });
          }
        );
      } else if (al_eq(mode, al_sym("ult"))) {
        return al_equal(op, "l.ult");
      } else {
        return (al_equal(op, "l.shl") &&
          (xa_list_len(as) == int64_t{2}) &&
          al_equal(al_nth(int64_t{1}, as), sexp(al_sym("imm-i"), int64_t{3})));
      }
    }();
    return xa_air_r3ml_scan_iv(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      mode,
      al_if(al_truthy(hit), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// True when `hs` contains a pure (call/alloc/safepoint-free) multi-latch loop header (`>= 2` back-edges).
// local
[[nodiscard]] AlVal xa_air_r3ml_any_ml_p(auto hs, auto hm, auto preds_m, auto rn, std::vector<AlVal> blocks) {
  if (al_is_null(hs)) {
    return nullptr;
  } else {
    const auto h = al_head(hs);
    const auto backs = al_get(hm, h);
    const auto ok = al_and(
      al_is_pair(al_tail(backs)),
      [&]() -> AlVal {
        return xa_air_r3mb_pure_body_p(
          al_map_keys(xa_air_opt_licm_body_wl(backs, al_put(AlMap{}, h, true), preds_m, rn)),
          blocks
        );
      }
    );
    if (al_truthy(ok)) {
      return true;
    } else {
      return xa_air_r3ml_any_ml_p(al_tail(hs), hm, preds_m, rn, blocks);
    }
  }
}

/// True when `fn` contains a pure multi-latch loop header (avoids perturbing single-latch AVX2 and call-containing loops).
// local
[[nodiscard]] AlVal xa_air_r3ml_has_ml_p(auto fn, std::vector<AlVal> blocks, int64_t nb) {
  const auto bi = xa_air_fn_blkidx(fn);
  const auto pri = xa_air_opt_blks_pri(blocks, bi);
  const auto rpo = al_nth(int64_t{1}, pri);
  if (!(xa_list_len(rpo) == nb)) {
    return nullptr;
  } else {
    const auto hm = xa_air_opt_licm_backedges(rpo, blocks, bi, al_nth(int64_t{2}, pri), AlMap{});
    return xa_air_r3ml_any_ml_p(
      al_map_keys(hm),
      hm,
      al_nth(int64_t{0}, pri),
      xa_air_opt_build_rpo_num(rpo, int64_t{0}, AlMap{}),
      blocks
    );
  }
}

/// Public combined multi-latch loop driver called from `xa-air-opt-loop-fn` (`m4b` + all targets) and `xa-air-opt-r2-post-fn`.
[[nodiscard]] AlVal xa_air_opt_r3_ml_loop_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    (nb < int64_t{3}) ||
    (xa_air_r3ml_scan_blks(blocks, int64_t{0}, nb, al_sym("fbip"), int64_t{0}) > int64_t{0})) {
    return fn;
  } else if (!(al_truthy(xa_air_r3ml_has_ml_p(fn, blocks, nb)))) {
    const auto f1 = xa_air_opt_r3_hoist_len_sub_fn(xa_air_r3mb_dom_arena(fn));
    if (al_eq(f1, fn)) {
      return fn;
    } else {
      return xa_air_opt_l_fn_core(f1);
    }
  } else {
    const auto f0 = xa_air_opt_r3_ml_unbox_iv_fn(fn);
    const auto f1 = al_if(al_eq(f0, fn), [&]() { return fn; }, [&]() { return xa_air_opt_r3_sink_dom_fn(f0); });
    const auto f2 = xa_air_opt_r3_state_split_fn(f1);
    const auto f2b = al_if(al_eq(f2, f1), [&]() { return f2; }, [&]() { return xa_air_opt_r3_sink_dom_fn(xa_air_r3us_rounds(xa_air_opt_l_fn_core(f2), int64_t{3})); });
    const auto f3 = xa_air_opt_r3_ml_bce_fn(f2b);
    const auto f3b = al_if(al_eq(f3, f2b), [&]() { return f3; }, [&]() { return xa_air_r3us_rounds(f3, int64_t{3}); });
    const auto f4 = xa_air_opt_r3_hoist_len_sub_fn(f3b);
    if (al_eq(f4, fn)) {
      return fn;
    } else {
      const auto did_bce = (!(al_eq(f3, f2b)));
      const auto did_big = al_or(did_bce, [&]() -> AlVal { return ((!(al_eq(f2, f1))) || (!(al_eq(f4, f3b)))); });
      const auto f5 = al_if((!al_truthy(did_big)), [&]() { return f4; }, [&]() { return xa_air_opt_r3_dead_storex_fn(xa_air_opt_r2_memfwd_fn(xa_air_opt_r3_wrap_cse_fn(xa_air_opt_r3_fold_i32_cmp_fn(xa_air_opt_r3_dom_sar3_fn(f4))))); });
      const auto out = xa_air_opt_r3_sink_dom_fn(xa_air_opt_r1_sar3_fn_ex(xa_air_r2j_loop(xa_air_opt_l_fn_core(f5), int64_t{64}), true));
      const auto ob = xa_air_fn_blocks(out);
      const auto onb = al_len(ob);
      if (al_truthy(did_bce) ||
        (xa_air_r3ml_scan_blks(ob, int64_t{0}, onb, al_sym("ult"), int64_t{0}) < xa_air_r3ml_scan_blks(blocks, int64_t{0}, nb, al_sym("ult"), int64_t{0})) ||
        (xa_air_r3ml_scan_blks(ob, int64_t{0}, onb, al_sym("shl3"), int64_t{0}) <= xa_air_r3ml_scan_blks(blocks, int64_t{0}, nb, al_sym("shl3"), int64_t{0}))) {
        return out;
      } else {
        return fn;
      }
    }
  }
}

/// Checks `iv[i..n)` for redundant-BCE collapse: `'slow` requires read-only pure non-trapping non-`l.ult` non-SIMD ops; `'fast` forbids `v.*` ops.
// local
[[nodiscard]] bool xa_air_r3db_iv_ok_p(std::vector<AlVal> iv, int64_t i, int64_t n, auto mode) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    if ((al_len(op) >= int64_t{2}) && al_equal(al_sub(op, int64_t{0}, int64_t{2}), "v.")) {
      return false;
    } else if (al_eq(mode, al_sym("fast"))) {
      return xa_air_r3db_iv_ok_p(iv, al_fx_add(i, int64_t{1}), n, mode);
    } else {
      const auto info = xa_air_op_info(op);
      if (al_is_null(info) ||
        al_truthy(xa_air_v_any_call_op_p(op)) ||
        al_equal(op, "l.ult") ||
        (!((al_nth(int64_t{4}, info) & int64_t{510}) == int64_t{0})) ||
        (!((al_nth(int64_t{5}, info) & int64_t{2031}) == int64_t{0}))) {
        return false;
      } else {
        return xa_air_r3db_iv_ok_p(iv, al_fx_add(i, int64_t{1}), n, mode);
      }
    }
  }
}

/// Pushes target block indices from terminator operand list `as` onto `wl`.
// local
[[nodiscard]] AlVal xa_air_r3db_targs(auto as, auto bi, auto wl) {
  if (al_is_null(as)) {
    return wl;
  } else if (al_is_pair(al_head(as)) && al_eq(al_head(al_head(as)), al_sym("blk-ref"))) {
    const auto ti = al_get(bi, al_nth(int64_t{1}, al_head(as)));
    return xa_air_r3db_targs(
      al_tail(as),
      bi,
      al_if(al_is_null(ti), [&]() { return wl; }, [&]() { return al_cons(ti, wl); })
    );
  } else if (al_is_pair(al_head(as)) && al_eq(al_head(al_head(as)), al_sym("sw-arm"))) {
    return xa_air_r3db_targs(al_cons(al_nth(int64_t{2}, al_head(as)), al_tail(as)), bi, wl);
  } else {
    return xa_air_r3db_targs(al_tail(as), bi, wl);
  }
}

/// Verifies every block reachable from `wl` satisfies `mode` (`'slow` forbids traps/calls/side-effects/`l.ult`/SIMD; `'fast` forbids SIMD).
// local
[[nodiscard]] bool xa_air_r3db_reach_ok_p(auto wl, auto seen, std::vector<AlVal> blocks, auto bi, auto mode) {
  if (al_is_null(wl)) {
    return true;
  } else if (al_has(seen, al_head(wl))) {
    return xa_air_r3db_reach_ok_p(al_tail(wl), seen, blocks, bi, mode);
  } else {
    const auto b = al_head(wl);
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    if (!(xa_air_r3db_iv_ok_p(iv, int64_t{0}, al_len(iv), mode))) {
      return false;
    } else if (al_equal(top, "jump") || al_equal(top, "br") || al_equal(top, "switch")) {
      return xa_air_r3db_reach_ok_p(
        xa_air_r3db_targs(xa_air_term_args(tm), bi, al_tail(wl)),
        al_put(seen, b, true),
        blocks,
        bi,
        mode
      );
    } else if (al_equal(top, "ret") ||
      al_equal(top, "tailcall") ||
      al_equal(top, "tailcall.u") ||
      (al_eq(mode, al_sym("fast")) && (al_equal(top, "trap") || al_equal(top, "unreachable")))) {
      return xa_air_r3db_reach_ok_p(al_tail(wl), al_put(seen, b, true), blocks, bi, mode);
    } else {
      return false;
    }
  }
}

/// Collapses redundant BCE-versioning dispatches whose slow fallback loop is already trap-free and `l.ult`-free.
// local
[[nodiscard]] AlVal xa_air_r3db_scan(std::vector<AlVal> blocks, int64_t d, int64_t nb, auto bi, auto acc, auto chg) {
  if (d >= nb) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blocks; }), chg);
  } else {
    const auto blk = al_vec_ref(blocks, d);
    const auto tm = xa_air_blk_term(blk);
    const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto r1 = [&]() -> AlVal {
      if ((!al_is_null(tm)) &&
        al_equal(al_str(xa_air_term_op(tm)), "br") &&
        (xa_list_len(tas) == int64_t{3}) &&
        al_is_null(xa_air_term_attrs(tm))) {
        return al_nth(int64_t{1}, tas);
      } else {
        return nullptr;
      }
    }();
    const auto r2 = al_if(al_is_null(r1), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, tas); });
    const auto si = al_if((al_is_pair(r1) && al_eq(al_head(r1), al_sym("blk-ref"))), [&]() { return al_get(bi, al_nth(int64_t{1}, r1)); }, [&]() { return nullptr; });
    const auto ti = [&]() -> AlVal {
      if (al_is_pair(r2) &&
        al_eq(al_head(r2), al_sym("blk-ref")) &&
        al_is_null(al_nth(int64_t{2}, r2))) {
        return al_get(bi, al_nth(int64_t{1}, r2));
      } else {
        return nullptr;
      }
    }();
    const auto tb = al_if(((!al_is_null(si)) && (!al_is_null(ti)) && (!(ti == d)) && (!(si == d)) && (!(ti == si))), [&]() { return al_vec_ref(blocks, ti); }, [&]() { return nullptr; });
    const auto ttm = [&]() -> AlVal {
      if ((!al_is_null(tb)) &&
        al_is_null(xa_air_blk_params(tb)) &&
        (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(tb), "lv-wdisp")))) &&
        xa_air_r3db_iv_ok_p(
          xa_air_blk_insts(tb),
          int64_t{0},
          al_len(xa_air_blk_insts(tb)),
          al_sym("slow")
        )) {
        return xa_air_blk_term(tb);
      } else {
        return nullptr;
      }
    }();
    const auto ttas = [&]() -> AlVal {
      if ((!al_is_null(ttm)) &&
        al_equal(al_str(xa_air_term_op(ttm)), "br") &&
        (xa_list_len(xa_air_term_args(ttm)) == int64_t{3}) &&
        al_is_null(xa_air_term_attrs(ttm))) {
        return xa_air_term_args(ttm);
      } else {
        return nullptr;
      }
    }();
    const auto fr = al_if(al_is_null(ttas), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, ttas); });
    const auto sr2 = al_if(al_is_null(ttas), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, ttas); });
    const auto fi = [&]() -> AlVal {
      if (al_is_pair(fr) &&
        al_eq(al_head(fr), al_sym("blk-ref")) &&
        al_is_pair(sr2) &&
        al_eq(al_head(sr2), al_sym("blk-ref")) &&
        al_equal(al_nth(int64_t{1}, sr2), al_nth(int64_t{1}, r1)) &&
        al_equal(al_nth(int64_t{2}, sr2), al_nth(int64_t{2}, r1)) &&
        al_equal(al_nth(int64_t{2}, fr), al_nth(int64_t{2}, r1))) {
        return al_get(bi, al_nth(int64_t{1}, fr));
      } else {
        return nullptr;
      }
    }();
    const auto fb = al_if(((!al_is_null(fi)) && (!(fi == si)) && (!(fi == ti)) && (!(fi == d))), [&]() { return al_vec_ref(blocks, fi); }, [&]() { return nullptr; });
    const auto hit = al_and(
      (!al_is_null(fb)),
      [&]() -> AlVal {
        return al_and(
          xa_air_v_has_attr_p(xa_air_blk_attrs(fb), "lv-bce-fh"),
          [&]() -> AlVal {
            return ((!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(fb), "lv-wfh")))) &&
              xa_air_r3db_reach_ok_p(al_list(si), AlMap{}, blocks, bi, al_sym("slow")) &&
              xa_air_r3db_reach_ok_p(al_list(fi), AlMap{}, blocks, bi, al_sym("fast")));
          }
        );
      }
    );
    const auto nbk = [&]() -> AlVal {
      if (al_truthy(hit)) {
        return xa_air_mk_blk(
          d,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          xa_air_blk_insts(blk),
          xa_air_mk_term("jump", al_list(r1), xa_air_term_src(tm), nullptr),
          xa_air_blk_attrs(blk)
        );
      } else {
        return blk;
      }
    }();
    return xa_air_r3db_scan(
      blocks,
      al_fx_add(d, int64_t{1}),
      nb,
      bi,
      al_cons(nbk, acc),
      al_or(chg, [&]() -> AlVal { return hit; })
    );
  }
}

/// Public entry: drop duplicate BCE-free loop clones left behind when post-IPA dominator propagation clears the fallback loop.
[[nodiscard]] AlVal xa_air_opt_r3_drop_dup_bce_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    (nb < int64_t{4}) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb))) {
    return fn;
  } else {
    const auto r = xa_air_r3db_scan(blocks, int64_t{0}, nb, xa_air_fn_blkidx(fn), nullptr, nullptr);
    if (!al_truthy(al_tail(r))) {
      return fn;
    } else {
      const auto out = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, al_head(r)));
      if (al_truthy(xa_air_opt_loop_fn_ok_p(out))) {
        return out;
      } else {
        return fn;
      }
    }
  }
}

