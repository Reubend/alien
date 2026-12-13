// [Alien pure view (cpp) | 140 fns, 0 structs | 0 effectful]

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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xan_type_has_tparam_p(auto ty, auto tps);
[[nodiscard]] AlVal xan_kind_has_tparam_p(auto k);
[[nodiscard]] AlVal xan_mark_poly_ret_kind(auto raw_rt, auto inst_k, auto tps);
[[nodiscard]] AlVal xan_vc_eval_vec_lit_typed(auto st, auto els, auto exp_k);
[[nodiscard]] AlVal xan_vc_narrow_nonnull_ests(auto cond_e, auto polarity, auto ests);
[[nodiscard]] AlVal xan_vc_eval_or(auto args, auto env, auto st, auto genv, auto exp_k);
[[nodiscard]] AlVal xan_vc_eval_and(auto args, auto env, auto st, auto genv, auto exp_k);
[[nodiscard]] AlVal xan_vc_eval(auto expr, auto env, auto st, auto genv, auto exp_k);
[[nodiscard]] AlVal xan_vc_eval_app(auto hd, auto args, auto alen, auto expr, auto env, auto st, auto genv, auto exp_k);
[[nodiscard]] AlVal xan_vc_eval_app_b(auto hd, auto args, auto alen, auto expr, auto env, auto st, auto genv, auto exp_k);
[[nodiscard]] AlVal xan_vc_sts_to_brs(auto sts, auto vid, auto k, auto acc);
[[nodiscard]] AlVal xan_vc_eval_on_sts(auto expr, auto env, auto sts, auto genv, auto exp_k, auto acc);
[[nodiscard]] AlVal xan_vc_eval_cond_clauses(auto cls, auto ests, auto genv, auto exp_k, auto acc);
[[nodiscard]] AlVal xan_case_validate_clauses(auto cls, auto seen_def, auto seen_keys);
[[nodiscard]] AlVal xan_case_add_keys(auto ks, auto seen);
[[nodiscard]] AlVal xan_vc_case_match_key_list(auto ks, auto sv, auto sk, auto rem_sts, auto macc);
[[nodiscard]] AlVal xan_vc_case_one_key(auto k, auto sv, auto sk, auto sts, auto macc, auto facc);
[[nodiscard]] AlVal xan_vc_case_split_sts(auto keys, auto sv, auto sk, auto sts, auto macc, auto facc);
[[nodiscard]] AlVal xan_vc_eval_case_brs(auto cls, auto sbrs, auto env, auto genv, auto exp_k, auto acc);
[[nodiscard]] AlVal xan_vc_eval_match_brs(auto cls, auto sbrs, auto env, auto genv, auto exp_k, auto acc);
[[nodiscard]] AlVal xan_field_type_guarded_p(auto ty0, auto tps);
[[nodiscard]] AlVal xan_vc_eval_adt_ctor(auto cname, auto brs, auto genv, auto exp_k, auto acc);
[[nodiscard]] AlVal xan_vc_eval_struct_op(auto sinfo, auto brs, auto genv, auto exp_k, auto acc);
[[nodiscard]] AlVal xan_vc_eval_struct_with(auto sinfo, auto brs, auto genv, auto exp_k, auto acc, auto aids, auto aks, auto st, auto sn, auto tps, auto fspecs, auto is_raw, auto int_lo, auto int_hi);
[[nodiscard]] AlVal xan_vc_build_updated_fields(auto sn, auto fspecs, auto tp_bind, auto sid, auto fidx, auto vid, auto cur, auto st, auto genv, auto acc);
[[nodiscard]] AlVal xan_vc_contract_guard_check(auto aks, auto pkinds, auto gs, auto fname);
[[nodiscard]] AlVal xan_vc_eval_fn_call(auto fname, auto brs, auto genv, auto exp_k, auto acc);
[[nodiscard]] AlVal xan_vc_alloc_params_g(auto pnames, auto pkinds, auto pguards, auto idx, auto st, auto env, auto pids, auto adt_ps, auto bound_i64_p);
[[nodiscard]] AlVal xan_vc_check_values_ret_ranges(auto aids, auto aks, auto rks, auto guarded_ret_p, auto st, auto nm);
[[nodiscard]] AlVal xan_has_adt_kind_p(auto ks);
[[nodiscard]] AlVal xan_vc_verify_defun_on_req_sts(auto d, auto sig, auto req_ests, auto g0, auto g_ct, auto decs, auto ens, auto ret_k, auto vc_acc, auto cert_acc);
[[nodiscard]] AlVal xan_untyped_int_const_expr_p(auto e);
[[nodiscard]] AlVal xan_untyped_safety_expr(auto expr, auto bvars, auto env, auto tsigs, auto vmap, auto sopmap, auto fnmap, auto ctx);
[[nodiscard]] AlVal xan_untyped_safety_ops(auto hd, auto args, auto alen, auto expr, auto bvars, auto env, auto tsigs, auto vmap, auto sopmap, auto fnmap, auto ctx);
[[nodiscard]] AlVal xan_untyped_safety_cond(auto cls, auto bvars, auto env, auto tsigs, auto vmap, auto sopmap, auto fnmap, auto ctx);
[[nodiscard]] AlVal xan_untyped_safety_case(auto cls, auto bvars, auto env, auto tsigs, auto vmap, auto sopmap, auto fnmap, auto ctx);
[[nodiscard]] AlVal xan_untyped_safety_match(auto cls, auto bvars, auto env, auto tsigs, auto vmap, auto sopmap, auto fnmap, auto ctx);
[[nodiscard]] AlVal xan_repeat_kind(auto n, auto k, auto acc);
[[nodiscard]] AlVal xan_bind_fn_tparams(auto tps, auto m);
[[nodiscard]] AlVal xan_typed_param_kinds_in(auto ptypes, auto smap, auto dmap, auto tp_bind, auto acc);
[[nodiscard]] AlVal xan_mnorm_cont(auto res, auto kstk);

/// Evaluate all expressions in a (decreases ...) tuple into non-negative integer measure term IDs.
[[nodiscard]] AlVal xan_vc_eval_measures(auto decs, auto env, auto st, auto genv, auto acc) {
  if (al_is_null(decs)) {
    return al_cons(true, al_cons(al_reverse(acc), st));
  } else {
    return xan_let_ok(
      (r(xan_vc_eval_measure_expr(al_head(decs), env, st, genv)))(),
      xan_vc_eval_measures(al_tail(decs), env, al_tail(r), genv, al_cons(al_head(r), acc))
    );
  }
}

/// Build lexicographic strict decrease negated states:
/// Must prove: all cur_j >= 0, all arg_j >= 0, AND (arg_0 < cur_0 \/ (arg_0 = cur_0 /\ arg_1 < cur_1) \/ ...)
[[nodiscard]] AlVal xan_vc_prove_all_nonneg(auto ids, auto st, auto desc) {
  if (al_is_null(ids)) {
    return al_cons(true, st);
  } else {
    return xan_let_ok(
      (r(xan_vc_prove_le(st, xan_lin_var_c(al_head(ids), int64_t{-1}), al_cat(desc, " >= 0"))))(),
      xan_vc_prove_all_nonneg(al_tail(ids), r, desc)
    );
  }
}

/// V-06: the compiled `decreases` check traps unless every int measure is >= 0 on entry, so prove that under the
/// requires for recursive and non-recursive functions alike (list/vector lengths and ADT sizes are never negative).
[[nodiscard]] AlVal xan_vc_prove_entry_measures(auto decs, auto env, auto st, auto genv, auto nm) {
  if (al_is_null(decs)) {
    return al_cons(true, st);
  } else {
    return xan_let_ok(
      (er(xan_vc_eval(al_head(decs), env, st, genv, nullptr)))(),
      [&]() -> AlVal {
        if (!(xan_proper_list_len(er) == int64_t{1})) {
          return al_cons(nullptr, "decreases measure must be deterministic (single branch)");
        } else {
          const auto b = al_head(er);
          const auto id = al_at_c<0>(b);
          const auto k = al_at_c<1>(b);
          const auto s1 = al_at_c<2>(b);
          if (al_truthy(xan_int_k_p(k))) {
            return xan_let_ok(
              (s2(
                xan_vc_prove_le(
                  s1,
                  xan_lin_var_c(id, int64_t{-1}),
                  al_cat("decreases measure >= 0 on entry to ", al_str(nm))
                )
              ))(),
              xan_vc_prove_entry_measures(al_tail(decs), env, s2, genv, nm)
            );
          } else {
            return xan_vc_prove_entry_measures(al_tail(decs), env, s1, genv, nm);
          }
        }
      }()
    );
  }
}

/// Preserve updated VC and certificate counters from a sub-proof without leaking temporary path hypotheses.
[[nodiscard]] AlVal xan_st_with_counts(auto st, auto n_vc, auto n_cert) {
  return std::vector<AlVal>{
    al_at_c<0>(st),
    al_at_c<1>(st),
    al_at_c<2>(st),
    al_at_c<3>(st),
    al_at_c<4>(st),
    al_at_c<5>(st),
    n_vc,
    n_cert,
    xan_st_evs(st),
    xan_st_mode(st),
  };
}

/// Lex decrease check: cur-ids and arg-ids (non-empty same length).
/// To prove (a0 < c0 \/ (a0 = c0 /\ rest)):
/// Refute (a0 > c0) AND refute (a0 = c0 /\ ~rest), NEVER leaking temporary a0 = c0 into returned state!
[[nodiscard]] AlVal xan_vc_prove_lex_dec(auto cur_ids, auto arg_ids, auto st) {
  if (al_is_null(cur_ids)) {
    return al_cons(nullptr, "Verification failed: decreases measure did not strictly decrease");
  } else {
    const auto c0 = al_head(cur_ids);
    const auto a0 = al_head(arg_ids);
    return xan_let_ok(
      (st1(xan_vc_prove_le(st, xan_lin_diff(a0, c0), "decreases measure <= previous")))(),
      [&]() -> AlVal {
        const auto st_eq = xan_st_add_eq_int(st1, xan_lin_diff(a0, c0));
        if (al_is_null(al_tail(cur_ids))) {
          const auto dr = xan_st_check_dead(st_eq);
          if (al_eq(al_head(dr), al_sym("dead"))) {
            return al_cons(true, xan_st_bump_vc(st1, int64_t{1}, int64_t{1}));
          } else if (al_eq(al_head(dr), al_sym("kernel-err"))) {
            return al_cons(nullptr, al_tail(dr));
          } else {
            return al_cons(nullptr, "Verification failed: decreases measure not strictly smaller");
          }
        } else {
          return xan_let_ok(
            (r2(xan_vc_prove_lex_dec(al_tail(cur_ids), al_tail(arg_ids), st_eq)))(),
            al_cons(true, xan_st_with_counts(st1, al_at_c<6>(r2), al_at_c<7>(r2)))
          );
        }
      }()
    );
  }
}

/// Collect entry and recursive-call sizeof term IDs for all ADT parameters in fixed parameter order.
[[nodiscard]] AlVal xan_vc_collect_adt_sizes(auto adt_ps, auto arg_ids, auto st, auto c_acc, auto a_acc) {
  if (al_is_null(adt_ps)) {
    return std::vector<AlVal>{al_reverse(c_acc), al_reverse(a_acc), st};
  } else {
    const auto p = al_head(adt_ps);
    const auto pidx = al_head(p);
    const auto pvid = al_tail(p);
    const auto avid = al_nth(pidx, arg_ids);
    const auto sr1 = xan_st_sizeof(st, pvid);
    const auto sr2 = xan_st_sizeof(al_tail(sr1), avid);
    return xan_vc_collect_adt_sizes(
      al_tail(adt_ps),
      arg_ids,
      al_tail(sr2),
      al_cons(al_head(sr1), c_acc),
      al_cons(al_head(sr2), a_acc)
    );
  }
}

/// Structural ADT termination: FIXED global lexicographic order over (sizeof(adt_0), ..., sizeof(adt_{k-1})).
/// Every sizeof(t) >= 1 >= 0, so lex order over Nat^k is strictly well-founded across all call sites!
[[nodiscard]] AlVal xan_vc_prove_adt_dec(auto adt_ps, auto arg_ids, auto st) {
  if (al_is_null(adt_ps)) {
    return al_cons(nullptr, "Verification failed: recursive call requires (decreases ...) or ADT structural param");
  } else {
    const auto sv = xan_vc_collect_adt_sizes(adt_ps, arg_ids, st, nullptr, nullptr);
    const auto cids = al_at_c<0>(sv);
    const auto aids = al_at_c<1>(sv);
    const auto st1 = al_at_c<2>(sv);
    return xan_vc_prove_lex_dec(cids, aids, st1);
  }
}

/// Return true if any type expression in a list mentions a symbol from tps.
[[nodiscard]] AlVal xan_type_list_has_tparam_p(auto xs, auto tps) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy(xan_type_has_tparam_p(al_head(xs), tps))) {
    return true;
  } else {
    return xan_type_list_has_tparam_p(al_tail(xs), tps);
  }
}

/// Return true if a type expression mentions any function type parameter from tps (recursively).
[[nodiscard]] AlVal xan_type_has_tparam_p(auto ty, auto tps) {
  if (al_is_null(tps)) {
    return nullptr;
  } else if (al_is_sym(ty)) {
    return (!(al_is_null(al_member(ty, tps))));
  } else if (al_is_pair(ty) && al_truthy(xan_proper_list_p(ty)) && al_is_sym(al_head(ty))) {
    const auto hd = al_head(ty);
    const auto s = al_string_downcase(al_str(al_head(ty)));
    if (al_eq(hd, al_sym("__xan_nom")) || al_equal(s, "struct")) {
      return nullptr;
    } else if (al_equal(s, "fn") &&
      ((xan_proper_list_len(ty) == int64_t{3}) || (xan_proper_list_len(ty) == int64_t{4})) &&
      al_truthy(xan_proper_list_p(al_head(al_tail(ty))))) {
      return al_or(
        xan_type_list_has_tparam_p(al_head(al_tail(ty)), tps),
        [&]() -> AlVal {
          return xan_type_has_tparam_p(al_nth(int64_t{2}, ty), tps);
        }
      );
    } else {
      return xan_type_list_has_tparam_p(al_tail(ty), tps);
    }
  } else {
    return nullptr;
  }
}

/// Apply per-slot utd wrapping to a polymorphic (values ...) return kind for slots mentioning tps.
[[nodiscard]] AlVal xan_mark_poly_ret_list(auto raw_tys, auto inst_ks, auto tps, auto acc) {
  if (al_is_null(raw_tys) || al_is_null(inst_ks)) {
    return al_reverse(acc);
  } else {
    return xan_mark_poly_ret_list(
      al_tail(raw_tys),
      al_tail(inst_ks),
      tps,
      al_cons(xan_mark_poly_ret_kind(al_head(raw_tys), al_head(inst_ks), tps), acc)
    );
  }
}

/// Return true if any semantic kind in a list contains an abstract (tparam . sym) kind.
[[nodiscard]] AlVal xan_kind_list_has_tparam_p(auto ks) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_truthy(xan_kind_has_tparam_p(al_head(ks)))) {
    return true;
  } else {
    return xan_kind_list_has_tparam_p(al_tail(ks));
  }
}

/// Return true if a semantic kind contains an abstract (tparam . sym) kind.
[[nodiscard]] AlVal xan_kind_has_tparam_p(auto k) {
  if (!al_is_pair(k)) {
    return nullptr;
  } else if (al_eq(al_head(k), al_sym("tparam"))) {
    return true;
  } else if (al_eq(al_head(k), al_sym("utd")) ||
    al_eq(al_head(k), al_sym("list")) ||
    al_eq(al_head(k), al_sym("vec")) ||
    al_eq(al_head(k), al_sym("pvec")) ||
    al_eq(al_head(k), al_sym("opt")) ||
    al_eq(al_head(k), al_sym("pid"))) {
    return xan_kind_has_tparam_p(al_tail(k));
  } else if (al_eq(al_head(k), al_sym("tuple")) ||
    al_eq(al_head(k), al_sym("values")) ||
    al_eq(al_head(k), al_sym("union"))) {
    return xan_kind_list_has_tparam_p(al_tail(k));
  } else if (al_eq(al_head(k), al_sym("map")) || al_eq(al_head(k), al_sym("pair"))) {
    return al_or(
      xan_kind_has_tparam_p(al_head(al_tail(k))),
      [&]() -> AlVal {
        return xan_kind_has_tparam_p(al_tail(al_tail(k)));
      }
    );
  } else if (al_eq(al_head(k), al_sym("fn"))) {
    return al_or(
      xan_kind_list_has_tparam_p(al_head(al_tail(k))),
      [&]() -> AlVal {
        return xan_kind_has_tparam_p(al_tail(al_tail(k)));
      }
    );
  } else if (al_eq(al_head(k), al_sym("fn-eff"))) {
    return al_or(
      xan_kind_list_has_tparam_p(al_head(al_tail(al_tail(k)))),
      [&]() -> AlVal {
        return xan_kind_has_tparam_p(al_tail(al_tail(al_tail(k))));
      }
    );
  } else if (al_eq(al_head(k), al_sym("struct")) || al_eq(al_head(k), al_sym("data"))) {
    return xan_kind_list_has_tparam_p(al_tail(al_tail(k)));
  } else {
    return nullptr;
  }
}

/// Mark instantiated return kinds (and individual (values ...) slots) mentioning unguarded type parameters as utd (C6).
[[nodiscard]] AlVal xan_mark_poly_ret_kind(auto raw_rt, auto inst_k, auto tps) {
  if (al_is_null(tps)) {
    return inst_k;
  } else if (al_truthy(xan_values_kind_p(inst_k)) &&
    al_is_pair(raw_rt) &&
    al_is_sym(al_head(raw_rt)) &&
    al_equal(al_string_downcase(al_str(al_head(raw_rt))), "values")) {
    return al_cons(al_sym("values"), xan_mark_poly_ret_list(al_tail(raw_rt), al_tail(inst_k), tps, nullptr));
  } else if (al_truthy(xan_type_has_tparam_p(raw_rt, tps)) &&
    (!al_truthy(xan_kind_has_tparam_p(inst_k)))) {
    return xan_utd_kind(inst_k);
  } else {
    return inst_k;
  }
}

/// Bind callee params to argument ids/kinds: a guarded scalar/non-bool/non-opt/non-tuple param (gs flag) binds an
/// unvalidated argument with the formal kind; polymorphic, bool, (? T), and tuple params keep their actual kind.
[[nodiscard]] AlVal xan_vc_bind_call_env(auto pnames, auto aids, auto aks, auto pks, auto gs, auto env) {
  if (al_is_null(pnames)) {
    return env;
  } else {
    const auto ak = al_head(aks);
    const auto pk = al_head(pks);
    const auto bk = [&]() -> AlVal {
      if (al_truthy(xan_utd_p(ak)) &&
        al_truthy(al_head(gs)) &&
        (!al_is_null(pk)) &&
        (!al_truthy(xan_bool_or_opt_bool_p(pk))) &&
        (!al_truthy(xan_opt_kind_p(pk))) &&
        (!al_truthy(xan_union_kind_p(pk))) &&
        (!al_truthy(xan_tuple_kind_p(pk)))) {
        return pk;
      } else {
        return ak;
      }
    }();
    return xan_vc_bind_call_env(
      al_tail(pnames),
      al_tail(aids),
      al_tail(aks),
      al_tail(pks),
      al_tail(gs),
      al_put(env, al_head(pnames), al_cons(al_head(aids), bk))
    );
  }
}

/// Per-parameter validation flags of a signature (xan-vc-bind-call-env, xan-vc-guard-int-args): a parameter mentioning a
/// function type parameter is never trusted as its formal kind, since its guard checks only the outer shape.
[[nodiscard]] AlVal xan_sig_param_guards(auto sig) {
  const auto tps = al_at_c<8>(sig);
  const auto ptys = al_at_c<9>(sig);
  if (al_is_null(tps)) {
    return xan_repeat_kind(xan_proper_list_len(al_at_c<0>(sig)), true, nullptr);
  } else {
    return xan_list_map(
      [=](auto pt) -> AlVal {
        return (!(al_truthy(xan_type_has_tparam_p(pt, tps))));
      },
      ptys
    );
  }
}

/// Per-parameter runtime-guard flags of a signature for xan-vc-contract-guard-check: the compiler emits an entry guard for
/// every parameter whose declared type has a checked code (xan-field-type-guarded-p mirrors xa-norm-type-in), so a
/// polymorphic `(list a)`, `(vec a)`, `(G a)`, `(tuple a i64)`, `(map k v)`, `(pair a b)` or `(fn (a) b)` parameter is
/// guarded too; only a bare type parameter, `any`, `bool` and their `(? T)` forms are not.
[[nodiscard]] AlVal xan_sig_param_guarded_p(auto sig) {
  const auto tps = al_at_c<8>(sig);
  const auto ptys = al_at_c<9>(sig);
  if (al_is_null(tps)) {
    return xan_repeat_kind(xan_proper_list_len(al_at_c<0>(sig)), true, nullptr);
  } else {
    return xan_list_map(
      [=](auto pt) -> AlVal {
        return xan_field_type_guarded_p(pt, tps);
      },
      ptys
    );
  }
}

/// Does a signature's return type mention any function type parameter (unguarded polymorphic return, C6)?
[[nodiscard]] AlVal xan_sig_ret_bare_tparam_p(auto sig) {
  return xan_type_has_tparam_p(al_at_c<10>(sig), al_at_c<8>(sig));
}

/// Trap-event kind of a runtime return/field guard check: fix61 for i64, else the guarded kind's printed form.
[[nodiscard]] AlVal xan_ev_guard_kind(auto k) {
  if (al_eq(k, al_sym("int"))) {
    return al_sym("fix");
  } else if (al_eq(k, al_sym("exint"))) {
    return al_sym("int");
  } else {
    return al_cons(al_sym("ret"), al_format_sexp(k));
  }
}

/// Apply an inlined callee's runtime return guard to its result branches: an unvalidated result of a guarded concrete
/// non-values/non-bool/non-opt/non-tuple kind is validated by the return guard (a trap event); unguarded, values, bool,
/// (? T) and tuple results, and every result inside a contract (mode 'off, where no guard runs), stay utd.
[[nodiscard]] AlVal xan_vc_guard_ret_brs(auto brs, auto ret_k, auto guarded, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(brs);
    const auto k = al_at_c<1>(b);
    const auto eff_ret = xan_unwrap_single_val(ret_k);
    if (al_truthy(guarded) &&
      (!al_truthy(xan_values_kind_p(ret_k))) &&
      al_truthy(xan_utd_p(k)) &&
      (!(al_eq(xan_st_mode(al_at_c<2>(b)), al_sym("off")))) &&
      (!al_truthy(xan_bool_or_opt_bool_p(eff_ret))) &&
      (!al_truthy(xan_opt_kind_p(eff_ret))) &&
      (!al_truthy(xan_union_kind_p(eff_ret))) &&
      (!al_truthy(xan_tuple_kind_p(eff_ret))) &&
      al_truthy(xan_kind_compat_p(al_tail(k), eff_ret))) {
      return xan_let_ok(
        (se(xan_st_event(al_at_c<2>(b), xan_ev_guard_kind(eff_ret), al_list(al_at_c<0>(b)))))(),
        xan_vc_guard_ret_brs(
          al_tail(brs),
          ret_k,
          guarded,
          al_cons(std::vector<AlVal>{
            al_at_c<0>(b),
            eff_ret,
            al_if(al_eq(eff_ret, al_sym("int")), [&]() { return xan_st_assume_range(se, al_at_c<0>(b), xan_fx_min(), xan_fx_max()); }, [&]() { return se; }),
          }, acc)
        )
      );
    } else {
      return xan_vc_guard_ret_brs(al_tail(brs), ret_k, guarded, al_cons(b, acc));
    }
  }
}

/// Verify call argument count and kind compatibility against a function or constructor signature; the callee's
/// or constructor's runtime guard re-validates an unvalidated (utd) argument's top-level shape.
[[nodiscard]] AlVal xan_vc_check_arg_kinds(auto aks, auto pkinds, auto fn_nm) {
  if (al_is_null(aks) && al_is_null(pkinds)) {
    return al_cons(true, nullptr);
  } else if (al_is_null(aks) || al_is_null(pkinds)) {
    return xan_err_cat("Arity mismatch in call to ", al_str(fn_nm));
  } else if (!(al_truthy(xan_kind_guard_compat_p(al_head(aks), al_head(pkinds), true)))) {
    return al_cons(nullptr, al_cat("Type mismatch in call to ", al_str(fn_nm), ": expected ", al_str(al_head(pkinds)), ", got ", al_str(al_head(aks))));
  } else {
    return xan_vc_check_arg_kinds(al_tail(aks), al_tail(pkinds), fn_nm);
  }
}

/// Constant vector literals #(...) / (__xa_vec_lit ...) have kind 'vec and exact length n.
/// Elements can be heterogeneous quoted datums, so do NOT assert element types.
[[nodiscard]] AlVal xan_vc_eval_vec_lit(auto st, auto n) {
  const auto ar = xan_st_alloc_fresh(st, std::vector<AlVal>{al_sym("var"), "__vec_lit", al_sym("vec")});
  return al_cons(true, al_list(
    std::vector<AlVal>{
      al_head(ar),
      al_sym("vec"),
      xan_st_assume_vlen(al_tail(ar), al_head(ar), n),
    }
  ));
}

/// Evaluate one quoted datum inside a vector literal against an expected tuple slot kind.
[[nodiscard]] AlVal xan_vc_eval_vec_lit_datum(auto el, auto ek, auto st) {
  if (al_is_int(el)) {
    const auto cr = xan_st_int_const(st, el);
    const auto id = al_head(cr);
    const auto s1 = al_tail(cr);
    if (!(al_truthy(xan_kind_compat_p(al_sym("int"), ek)))) {
      return al_cons(nullptr, al_cat("Tuple literal element type mismatch: expected ", al_str(ek), ", got int"));
    } else {
      return xan_let_ok(
        (s2(
          [&]() -> AlVal {
            if (al_eq(ek, al_sym("int")) || al_truthy(xan_kind_opt_or_union_has_int_p(ek))) {
              return xan_vc_prove_range(
                s1,
                id,
                xan_fx_min(),
                xan_fx_max(),
                "tuple literal i64 element fix61"
              );
            } else {
              return al_cons(true, s1);
            }
          }()
        ))(),
        al_cons(true, al_cons(id, s2))
      );
    }
  } else if (al_is_str(el)) {
    if (!(al_truthy(xan_kind_compat_p(al_sym("str"), ek)))) {
      return al_cons(nullptr, al_cat("Tuple literal element type mismatch: expected ", al_str(ek), ", got str"));
    } else {
      const auto ar = xan_st_lit(st, el, al_sym("str"));
      const auto lr = xan_st_vlen(al_tail(ar), al_head(ar));
      const auto s2 = xan_st_add_eq_int(
        al_tail(lr),
        xan_lin_add(xan_lin_var(al_head(lr)), xan_lin_const((int64_t{0} - al_len(el))))
      );
      return al_cons(true, al_cons(al_head(ar), s2));
    }
  } else if (al_eq(el, true)) {
    if (!(al_truthy(xan_kind_compat_p(al_sym("bool"), ek)))) {
      return al_cons(nullptr, al_cat("Tuple literal element type mismatch: expected ", al_str(ek), ", got bool"));
    } else {
      return al_cons(true, al_cons(xan_st_true_id(), st));
    }
  } else if (al_is_null(el)) {
    if (al_truthy(xan_list_kind_p(ek))) {
      const auto ar = xan_st_lit(st, nullptr, ek);
      const auto lr = xan_st_vlen(al_tail(ar), al_head(ar));
      const auto s2 = xan_st_add_eq_int(al_tail(lr), xan_lin_var(al_head(lr)));
      return al_cons(true, al_cons(al_head(ar), s2));
    } else if (al_truthy(xan_opt_kind_p(ek))) {
      const auto ar = xan_st_lit(st, nullptr, ek);
      return al_cons(true, al_cons(al_head(ar), al_tail(ar)));
    } else if (al_eq(ek, al_sym("bool"))) {
      return al_cons(true, al_cons(xan_st_false_id(), st));
    } else {
      return al_cons(nullptr, al_cat("Tuple literal element type mismatch: expected ", al_str(ek), ", got nil"));
    }
  } else if (al_is_sym(el)) {
    if (!(al_truthy(xan_kind_compat_p(al_sym("sym"), ek)))) {
      return al_cons(nullptr, al_cat("Tuple literal element type mismatch: expected ", al_str(ek), ", got sym"));
    } else {
      const auto ar = xan_st_lit(st, el, al_sym("sym"));
      return al_cons(true, al_cons(al_head(ar), al_tail(ar)));
    }
  } else if (al_is_vec(el)) {
    return xan_let_ok(
      (brs(xan_vc_eval_vec_lit_typed(st, xan_vec_to_list(el), ek)))(),
      [&]() -> AlVal {
        const auto b = al_head(brs);
        if (!(al_truthy(xan_kind_compat_p(al_at_c<1>(b), ek)))) {
          return al_cons(nullptr, al_cat("Tuple literal nested vector mismatch: expected ", al_str(ek), ", got ", al_str(al_at_c<1>(b))));
        } else {
          return al_cons(true, al_cons(al_at_c<0>(b), al_at_c<2>(b)));
        }
      }()
    );
  } else {
    return al_cons(nullptr, "Unsupported datum in tuple vector literal");
  }
}

/// Check all quoted elements of a vector literal against expected tuple element kinds.
[[nodiscard]] AlVal xan_vc_eval_tuple_lit_elems(auto els, auto eks, auto st, auto acc) {
  if (al_is_null(els) && al_is_null(eks)) {
    return al_cons(true, al_cons(al_reverse(acc), st));
  } else if (al_is_null(els) || al_is_null(eks)) {
    return al_cons(nullptr, "Tuple literal arity mismatch");
  } else {
    return xan_let_ok(
      (r(xan_vc_eval_vec_lit_datum(al_head(els), al_head(eks), st)))(),
      xan_vc_eval_tuple_lit_elems(
        al_tail(els),
        al_tail(eks),
        al_tail(r),
        al_cons(al_head(r), acc)
      )
    );
  }
}

/// Evaluate a vector literal against an optional expected tuple kind, verifying arity and per-slot types.
[[nodiscard]] AlVal xan_vc_eval_vec_lit_typed(auto st, auto els, auto exp_k) {
  const auto tup_k = [&]() -> AlVal {
    if (al_truthy(xan_tuple_kind_p(exp_k))) {
      return exp_k;
    } else if (al_truthy(xan_opt_kind_p(exp_k)) && al_truthy(xan_tuple_kind_p(al_tail(exp_k)))) {
      return al_tail(exp_k);
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(tup_k)) {
    return xan_vc_eval_vec_lit(st, xan_proper_list_len(els));
  } else {
    const auto eks = al_tail(tup_k);
    const auto m = xan_proper_list_len(eks);
    const auto n = xan_proper_list_len(els);
    if (!(n == m)) {
      return al_cons(nullptr, al_cat("Tuple literal arity mismatch: expected ", al_str(m), ", got ", al_str(n)));
    } else {
      return xan_let_ok(
        (er(xan_vc_eval_tuple_lit_elems(els, eks, st, nullptr)))(),
        [&]() -> AlVal {
          const auto ids = al_head(er);
          const auto s1 = al_tail(er);
          const auto ar = xan_st_app(s1, "tuple", al_sym("tuple"), ids, tup_k);
          const auto tid = al_head(ar);
          const auto s2 = xan_st_assume_tuple_len(al_tail(ar), tid, tup_k);
          return al_cons(true, al_list(std::vector<AlVal>{tid, tup_k, s2}));
        }()
      );
    }
  }
}

/// Verify every element kind in a (vec ...) construction fits an expected homogeneous element kind and fix61 bounds.
[[nodiscard]] AlVal xan_vc_check_vec_homog_elems(auto aids, auto aks, auto ek, auto st) {
  if (al_is_null(aids)) {
    return al_cons(true, st);
  } else {
    const auto aid = al_head(aids);
    const auto ak = al_head(aks);
    if (!(al_truthy(xan_kind_guard_compat_p(ak, ek, true)))) {
      return al_cons(nullptr, al_cat("vec element type mismatch: expected ", al_str(ek), ", got ", al_str(ak)));
    } else {
      return xan_let_ok(
        (s1(
          [&]() -> AlVal {
            if (al_eq(ak, al_sym("int")) &&
              (al_eq(ek, al_sym("int")) || al_truthy(xan_kind_opt_or_union_has_int_p(ek)))) {
              return xan_vc_prove_range(st, aid, xan_fx_min(), xan_fx_max(), "vec i64 element fix61");
            } else {
              return al_cons(true, st);
            }
          }()
        ))(),
        xan_vc_check_vec_homog_elems(al_tail(aids), al_tail(aks), ek, s1)
      );
    }
  }
}

/// Check whether any kind in a list is unvalidated (utd) or invalid for an inferred tuple slot.
[[nodiscard]] AlVal xan_vc_infer_tuple_kinds(auto aks, auto has_utd, auto acc) {
  if (al_is_null(aks)) {
    return al_cons(true, al_cons(al_reverse(acc), has_utd));
  } else {
    const auto ak = al_head(aks);
    if (al_truthy(xan_kind_has_any_p(ak)) || al_truthy(xan_values_kind_p(ak))) {
      return al_cons(nullptr, "vec element has unmodeled/multi-value kind");
    } else {
      return xan_vc_infer_tuple_kinds(
        al_tail(aks),
        al_or(has_utd, [&]() -> AlVal { return xan_utd_p(ak); }),
        al_cons(xan_strip_utd(ak), acc)
      );
    }
  }
}

/// Prove fix61 bounds on every validated int slot of a constructed tuple.
[[nodiscard]] AlVal xan_vc_prove_tuple_slot_ranges(auto aids, auto aks, auto eks, auto st) {
  if (al_is_null(aids)) {
    return al_cons(true, st);
  } else {
    const auto aid = al_head(aids);
    const auto ak = al_head(aks);
    const auto ek = al_head(eks);
    return xan_let_ok(
      (s1(
        [&]() -> AlVal {
          if (al_eq(ak, al_sym("int")) &&
            (al_eq(ek, al_sym("int")) || al_truthy(xan_kind_opt_or_union_has_int_p(ek)))) {
            return xan_vc_prove_range(st, aid, xan_fx_min(), xan_fx_max(), "tuple i64 element fix61");
          } else {
            return al_cons(true, st);
          }
        }()
      ))(),
      xan_vc_prove_tuple_slot_ranges(al_tail(aids), al_tail(aks), al_tail(eks), s1)
    );
  }
}

/// Return true if any semantic kind in a list is unvalidated (utd).
[[nodiscard]] AlVal xan_any_utd_p(auto ks) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_truthy(xan_utd_p(al_head(ks)))) {
    return true;
  } else {
    return xan_any_utd_p(al_tail(ks));
  }
}

/// Build symbolic tuple or vector terms across all branches of a (vec e1 ... eN) call.
[[nodiscard]] AlVal xan_vc_eval_vec_ctor_brs(auto brs, auto mode, auto target_k, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(brs);
    const auto aids = al_at_c<0>(b);
    const auto aks = al_at_c<1>(b);
    const auto st = al_at_c<2>(b);
    const auto n = xan_proper_list_len(aids);
    if (al_eq(mode, al_sym("tuple"))) {
      const auto eks = al_tail(target_k);
      return xan_let_ok(
        (_tc(xan_vc_check_arg_kinds(aks, eks, al_sym("tuple"))))(s1(xan_vc_prove_tuple_slot_ranges(aids, aks, eks, st))),
        [&]() -> AlVal {
          const auto ar = xan_st_app(
            xan_t12_add_utd_facts(s1, aids, aks),
            "tuple",
            al_sym("tuple"),
            aids,
            target_k
          );
          const auto tid = al_head(ar);
          const auto s2 = xan_st_assume_tuple_len(al_tail(ar), tid, target_k);
          const auto rk = al_if(al_truthy(xan_any_utd_p(aks)), [&]() { return xan_utd_kind(target_k); }, [&]() { return target_k; });
          return xan_vc_eval_vec_ctor_brs(
            al_tail(brs),
            mode,
            target_k,
            al_cons(std::vector<AlVal>{tid, rk, s2}, acc)
          );
        }()
      );
    } else if (al_eq(mode, al_sym("pvec-typed"))) {
      const auto ek = al_tail(target_k);
      return xan_let_ok(
        (s1(xan_vc_check_vec_homog_elems(aids, aks, ek, st)))(),
        [&]() -> AlVal {
          const auto ar = xan_st_app(xan_t12_add_utd_facts(s1, aids, aks), "vec", al_sym("vec"), aids, target_k);
          return xan_vc_eval_vec_ctor_brs(
            al_tail(brs),
            mode,
            target_k,
            al_cons(std::vector<AlVal>{
              al_head(ar),
              target_k,
              xan_st_assume_vlen(al_tail(ar), al_head(ar), n),
            }, acc)
          );
        }()
      );
    } else if (al_eq(mode, al_sym("raw-vec"))) {
      const auto ar = xan_st_alloc_fresh(st, std::vector<AlVal>{al_sym("var"), "__vec", al_sym("vec")});
      return xan_vc_eval_vec_ctor_brs(
        al_tail(brs),
        mode,
        target_k,
        al_cons(std::vector<AlVal>{
          al_head(ar),
          al_sym("vec"),
          xan_st_assume_vlen(al_tail(ar), al_head(ar), n),
        }, acc)
      );
    } else {
      return xan_let_ok(
        (ir(xan_vc_infer_tuple_kinds(aks, nullptr, nullptr)))(),
        [&]() -> AlVal {
          const auto eks = al_head(ir);
          const auto has_utd = al_tail(ir);
          const auto tup_k = al_cons(al_sym("tuple"), eks);
          return xan_let_ok(
            (s1(xan_vc_prove_tuple_slot_ranges(aids, aks, eks, st)))(),
            [&]() -> AlVal {
              const auto ar = xan_st_app(xan_t12_add_utd_facts(s1, aids, aks), "tuple", al_sym("tuple"), aids, tup_k);
              const auto tid = al_head(ar);
              const auto s2 = xan_st_assume_tuple_len(al_tail(ar), tid, tup_k);
              const auto rk = al_if(al_truthy(has_utd), [&]() { return xan_utd_kind(tup_k); }, [&]() { return tup_k; });
              return xan_vc_eval_vec_ctor_brs(
                al_tail(brs),
                mode,
                target_k,
                al_cons(std::vector<AlVal>{tid, rk, s2}, acc)
              );
            }()
          );
        }()
      );
    }
  }
}

/// Symbolically evaluate (vec e1 ... eN), validating tuple arity/slots when expected or inferring a tuple/vec kind.
[[nodiscard]] AlVal xan_vc_eval_vec_ctor(auto args, auto env, auto st, auto genv, auto exp_k) {
  const auto alen = xan_proper_list_len(args);
  const auto inner_ek = al_if(al_truthy(xan_opt_kind_p(exp_k)), [&]() { return al_tail(exp_k); }, [&]() { return exp_k; });
  if (al_truthy(xan_tuple_kind_p(inner_ek))) {
    const auto m = xan_proper_list_len(al_tail(inner_ek));
    if (!(alen == m)) {
      return al_cons(nullptr, al_cat("Tuple arity mismatch: expected ", al_str(m), " elements, got ", al_str(alen)));
    } else {
      return xan_let_ok(
        (ar(xan_vc_eval_args_typed(args, al_tail(inner_ek), env, st, genv)))(),
        xan_vc_eval_vec_ctor_brs(ar, al_sym("tuple"), inner_ek, nullptr)
      );
    }
  } else if (al_is_pair(inner_ek) && al_eq(al_head(inner_ek), al_sym("vec"))) {
    if (al_truthy(xan_t18_ref_container_kind_p(inner_ek))) {
      return xan_t18_eval_vec_ctor_ref(args, env, st, genv, inner_ek);
    } else {
      return xan_let_ok(
        (ar(
          xan_vc_eval_args_typed(
            args,
            xan_repeat_kind(alen, al_tail(inner_ek), nullptr),
            env,
            st,
            genv
          )
        ))(),
        xan_vc_eval_vec_ctor_brs(ar, al_sym("pvec-typed"), inner_ek, nullptr)
      );
    }
  } else if (al_eq(inner_ek, al_sym("vec")) || (alen == int64_t{0})) {
    return xan_let_ok(
      (ar(xan_vc_eval_args(args, env, st, genv)))(),
      xan_vc_eval_vec_ctor_brs(ar, al_sym("raw-vec"), al_sym("vec"), nullptr)
    );
  } else {
    return xan_let_ok(
      (ar(xan_vc_eval_args(args, env, st, genv)))(),
      xan_vc_eval_vec_ctor_brs(ar, al_sym("infer"), nullptr, nullptr)
    );
  }
}

/// Peel any synthetic narrowing wrapper (opt-unwrap / union-narrow) to obtain the underlying symbolic root term ID.
[[nodiscard]] AlVal xan_vc_narrow_root_vid(auto vid, auto terms) {
  if (!(al_has(terms, vid))) {
    return vid;
  } else {
    const auto d = al_get(terms, vid);
    if (al_eq(al_at_c<0>(d), al_sym("app")) &&
      (al_eq(al_at_c<1>(d), al_sym("opt-unwrap")) ||
        (al_is_pair(al_at_c<1>(d)) && al_eq(al_head(al_at_c<1>(d)), al_sym("union-narrow")))) &&
      al_is_pair(al_at_c<2>(d))) {
      return al_head(al_at_c<2>(d));
    } else {
      return vid;
    }
  }
}

/// Narrow a union or nullable (? T) variable binding under predicate op with branch polarity across (env . state) pairs.
[[nodiscard]] AlVal xan_vc_narrow_var_pred_in_ests(auto sym, auto op, auto polarity, auto ests, auto acc) {
  if (al_is_null(ests)) {
    return al_reverse(acc);
  } else {
    const auto es = al_head(ests);
    const auto env1 = al_head(es);
    const auto st1 = al_tail(es);
    if (!(al_has(env1, sym))) {
      return xan_vc_narrow_var_pred_in_ests(sym, op, polarity, al_tail(ests), al_cons(es, acc));
    } else {
      const auto bk = al_get(env1, sym);
      const auto vid = al_head(bk);
      const auto k = al_tail(bk);
      const auto was_utd = xan_utd_p(k);
      const auto base_k = xan_strip_utd(k);
      if (!(al_truthy(xan_opt_kind_p(base_k)) || al_truthy(xan_union_kind_p(base_k)))) {
        return xan_vc_narrow_var_pred_in_ests(sym, op, polarity, al_tail(ests), al_cons(es, acc));
      } else {
        const auto new_k = xan_narrow_kind_by_pred(op, polarity, base_k);
        if (al_is_null(new_k) || al_equal(new_k, base_k)) {
          return xan_vc_narrow_var_pred_in_ests(sym, op, polarity, al_tail(ests), al_cons(es, acc));
        } else {
          const auto eff_utd = al_or(was_utd, [&]() -> AlVal { return xan_bool_or_opt_bool_p(new_k); });
          const auto nk = al_if(al_truthy(eff_utd), [&]() { return xan_utd_kind(new_k); }, [&]() { return new_k; });
          const auto root_vid = xan_vc_narrow_root_vid(vid, al_at_c<1>(st1));
          const auto uid_pair = [&]() -> AlVal {
            if (al_eq(new_k, al_sym("null"))) {
              return al_cons(vid, st1);
            } else {
              return xan_st_app(
                st1,
                al_cat("union-narrow:", al_str(new_k)),
                al_cons(al_sym("union-narrow"), new_k),
                al_list(root_vid),
                new_k
              );
            }
          }();
          const auto uid = al_head(uid_pair);
          const auto s2 = al_tail(uid_pair);
          const auto s3 = [&]() -> AlVal {
            if ((!al_truthy(eff_utd)) && al_eq(new_k, al_sym("int"))) {
              return xan_st_assume_range(s2, uid, xan_fx_min(), xan_fx_max());
            } else if ((!al_truthy(eff_utd)) && al_truthy(xan_tuple_kind_p(new_k))) {
              return xan_st_assume_tuple_len(s2, uid, new_k);
            } else if ((!al_truthy(eff_utd)) &&
              al_truthy(xan_list_kind_p(new_k)) &&
              ((al_eq(op, al_sym("pairp")) && al_truthy(polarity)) ||
                (al_eq(op, al_sym("null")) && (!al_truthy(polarity))))) {
              const auto lr = xan_st_vlen(s2, uid);
              return xan_st_add_le(
                al_tail(lr),
                xan_lin_add(xan_lin_var_c(al_head(lr), int64_t{-1}), xan_lin_const(int64_t{1}))
              );
            } else if ((!al_truthy(eff_utd)) &&
              al_truthy(xan_list_kind_p(new_k)) &&
              al_eq(op, al_sym("null")) &&
              al_truthy(polarity)) {
              const auto lr = xan_st_vlen(s2, uid);
              return xan_st_add_eq_int(al_tail(lr), xan_lin_var(al_head(lr)));
            } else {
              return s2;
            }
          }();
          return xan_vc_narrow_var_pred_in_ests(
            sym,
            op,
            polarity,
            al_tail(ests),
            al_cons(al_cons(al_put(env1, sym, al_cons(uid, nk)), s3), acc)
          );
        }
      }
    }
  }
}

/// Narrow one `(env . state)` pair under `(fixnump x)`. In the TRUE branch an `int`, `num` or
/// untyped receiver becomes the bounded `i64` kind, carrying the tagged-fixnum range and (when the
/// receiver was already an exact integer) an equality with the value it narrows. The FALSE branch is
/// returned untouched: `(not (fixnump x))` proves nothing about a value that need not be an integer.
[[nodiscard]] AlVal xan_vc_narrow_fixnum_in_ests(auto sym, auto polarity, auto ests, auto acc) {
  if (al_is_null(ests)) {
    return al_reverse(acc);
  } else {
    const auto es = al_head(ests);
    const auto env1 = al_head(es);
    const auto st1 = al_tail(es);
    if ((!al_truthy(polarity)) || (!(al_has(env1, sym)))) {
      return xan_vc_narrow_fixnum_in_ests(sym, polarity, al_tail(ests), al_cons(es, acc));
    } else {
      const auto bk = al_get(env1, sym);
      const auto vid = al_head(bk);
      const auto k = al_tail(bk);
      const auto new_k = xan_fixnump_true_kind(k);
      if (al_is_null(new_k)) {
        return xan_vc_narrow_fixnum_in_ests(sym, polarity, al_tail(ests), al_cons(es, acc));
      } else {
        const auto root_vid = xan_vc_narrow_root_vid(vid, al_at_c<1>(st1));
        const auto ur = xan_st_app(
          st1,
          "fixnum-narrow",
          al_cons(al_sym("fixnum-narrow"), new_k),
          al_list(root_vid),
          new_k
        );
        const auto uid = al_head(ur);
        const auto s2 = xan_st_assume_range(al_tail(ur), uid, xan_fx_min(), xan_fx_max());
        const auto s3 = al_if(al_truthy(xan_fixnump_int_src_p(k)), [&]() { return xan_st_add_eq_int(s2, xan_lin_add(xan_lin_var(uid), xan_lin_var_c(vid, int64_t{-1}))); }, [&]() { return s2; });
        return xan_vc_narrow_fixnum_in_ests(
          sym,
          polarity,
          al_tail(ests),
          al_cons(al_cons(al_put(env1, sym, al_cons(uid, new_k)), s3), acc)
        );
      }
    }
  }
}

/// Fold flow-sensitive narrowing over conjuncts of (and c1 c2 ...).
[[nodiscard]] AlVal xan_vc_narrow_nonnull_and(auto cs, auto ests) {
  if (al_is_null(cs)) {
    return ests;
  } else {
    return xan_vc_narrow_nonnull_and(
      al_tail(cs),
      xan_vc_narrow_nonnull_ests(al_head(cs), true, ests)
    );
  }
}

/// Fold flow-sensitive narrowing over falsy disjuncts of (or c1 c2 ...).
[[nodiscard]] AlVal xan_vc_narrow_nonnull_or_false(auto cs, auto ests) {
  if (al_is_null(cs)) {
    return ests;
  } else {
    return xan_vc_narrow_nonnull_or_false(
      al_tail(cs),
      xan_vc_narrow_nonnull_ests(al_head(cs), nullptr, ests)
    );
  }
}

/// Narrow union (or ...) and nullable (? T) variables in (env . state) pairs under discriminating predicates and boolean connectives.
[[nodiscard]] AlVal xan_vc_narrow_nonnull_ests(auto cond_e, auto polarity, auto ests) {
  if (al_is_null(ests) ||
    (!al_is_pair(cond_e)) ||
    (!al_truthy(xan_proper_list_p(cond_e))) ||
    (!al_is_sym(al_head(cond_e)))) {
    return ests;
  } else {
    const auto hd = al_head(cond_e);
    const auto args = al_tail(cond_e);
    const auto n = xan_proper_list_len(args);
    const auto env0 = al_head(al_head(ests));
    if (al_eq(hd, al_sym("not")) && (n == int64_t{1}) && (!(al_has(env0, al_sym("not"))))) {
      return xan_vc_narrow_nonnull_ests(al_head(args), (!al_truthy(polarity)), ests);
    } else if (al_eq(hd, al_sym("and")) && al_truthy(polarity) && (!(al_has(env0, al_sym("and"))))) {
      return xan_vc_narrow_nonnull_and(args, ests);
    } else if (al_eq(hd, al_sym("or")) && (!al_truthy(polarity)) && (!(al_has(env0, al_sym("or"))))) {
      return xan_vc_narrow_nonnull_or_false(args, ests);
    } else if (al_truthy(xan_narrow_pred_op_p(hd)) &&
      (n == int64_t{1}) &&
      al_is_sym(al_head(args)) &&
      (!(al_has(env0, hd)))) {
      if (al_eq(hd, al_sym("fixnump"))) {
        return xan_vc_narrow_fixnum_in_ests(al_head(args), polarity, ests, nullptr);
      } else {
        return xan_vc_narrow_var_pred_in_ests(al_head(args), hd, polarity, ests, nullptr);
      }
    } else if ((al_eq(hd, al_sym("eq")) || al_eq(hd, al_sym("equal"))) &&
      (n == int64_t{2}) &&
      (!(al_has(env0, hd)))) {
      return xan_t12_narrow_sym_eq_ests(
        al_head(args),
        al_head(al_tail(args)),
        polarity,
        ests,
        nullptr
      );
    } else {
      return ests;
    }
  }
}

/// Return true if any kind in a list is a multi-value (values ...) kind (nested values are forbidden).
[[nodiscard]] AlVal xan_vc_has_values_kind_p(auto ks) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_truthy(xan_values_kind_p(al_head(ks)))) {
    return true;
  } else {
    return xan_vc_has_values_kind_p(al_tail(ks));
  }
}

/// Ensure every branch produced by a 1-arg (values e) wrapper is a single value (never forwarding multi-value (values ...)).
[[nodiscard]] AlVal xan_vc_check_single_value_brs(auto brs) {
  if (al_is_null(brs)) {
    return al_cons(true, nullptr);
  } else if (al_truthy(xan_values_kind_p(al_at_c<1>(al_head(brs))))) {
    return al_cons(nullptr, "Nested multi-value (values ...) cannot be wrapped inside 1-arg (values ...)");
  } else {
    return xan_vc_check_single_value_brs(al_tail(brs));
  }
}

/// Pack evaluated multi-arg (values e1 ... eN) branches into symbolic (app 'values aids (values k1 ... kN)) terms.
[[nodiscard]] AlVal xan_vc_eval_values_brs(auto brs, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(brs);
    const auto aids = al_at_c<0>(b);
    const auto aks = al_at_c<1>(b);
    const auto st = al_at_c<2>(b);
    if (al_truthy(xan_vc_has_values_kind_p(aks))) {
      return al_cons(nullptr, "Nested (values ...) is not allowed inside (values ...)");
    } else {
      const auto vk = al_cons(al_sym("values"), aks);
      const auto ar = xan_st_app(st, "values", al_sym("values"), aids, vk);
      return xan_vc_eval_values_brs(
        al_tail(brs),
        al_cons(std::vector<AlVal>{al_head(ar), vk, al_tail(ar)}, acc)
      );
    }
  }
}

/// Resolve typed bind/mv-let binder specs into expected kinds (nil for bare binders), rejecting unique '!' and future.
[[nodiscard]] AlVal xan_vc_resolve_bind_specs(auto pspecs, auto genv, auto ctx, auto acc) {
  if (al_is_null(pspecs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto sp = al_head(pspecs);
    if (!al_truthy(al_at_c<1>(sp))) {
      return xan_vc_resolve_bind_specs(al_tail(pspecs), genv, ctx, al_cons(nullptr, acc));
    } else {
      return xan_let_ok(
        (rk(
          xan_vc_resolve_local_kind(
            al_at_c<2>(sp),
            genv,
            nullptr,
            al_cat(ctx, " binder '", al_str(al_at_c<0>(sp)), "'")
          )
        ))(),
        al_if(al_truthy(xan_type_is_unique_p(al_head(rk))), [&]() { return al_cons(nullptr, al_cat("Unique '!' type is forbidden in ", ctx, " binder '", al_str(al_at_c<0>(sp)), "'")); }, [&]() { return xan_vc_resolve_bind_specs(al_tail(pspecs), genv, ctx, al_cons(al_tail(rk), acc)); })
      );
    }
  }
}

/// Return true if every entry in a binder-kind list carries an explicit resolved kind.
[[nodiscard]] AlVal xan_vc_all_nonnull_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_null(al_head(xs))) {
    return nullptr;
  } else {
    return xan_vc_all_nonnull_p(al_tail(xs));
  }
}

/// Project opaque multi-value return slots into deterministic (val-slot i) symbolic terms, preserving utd/bool/opt-bool.
/// Inside a contract (mode 'off) the producing call never runs, so no slot inherits the callee's verified fix61/tuple
/// facts: each slot is an unvalidated term (an actual bind of the same call in a body hash-conses to that term and adds
/// its facts there).
[[nodiscard]] AlVal xan_vc_project_val_slots(auto vid, auto slot_ks, auto idx, auto st, auto ids_acc, auto ks_acc) {
  if (al_is_null(slot_ks)) {
    return std::vector<AlVal>{al_reverse(ids_acc), al_reverse(ks_acc), st};
  } else {
    const auto sk = al_head(slot_ks);
    const auto base_sk = xan_strip_utd(sk);
    const auto in_contract = al_eq(xan_st_mode(st), al_sym("off"));
    const auto bk = [&]() -> AlVal {
      if (al_truthy(xan_utd_p(sk))) {
        return sk;
      } else if (al_truthy(in_contract)) {
        return xan_utd_kind(base_sk);
      } else if (al_truthy(xan_bool_or_opt_bool_p(sk))) {
        return xan_utd_kind(sk);
      } else {
        return sk;
      }
    }();
    const auto ar = xan_st_app(
      st,
      al_cat("val-slot:", al_str(idx)),
      al_cons(al_sym("val-slot"), idx),
      al_list(vid),
      base_sk
    );
    const auto sid = al_head(ar);
    const auto s1 = al_tail(ar);
    const auto s2 = [&]() -> AlVal {
      if (al_truthy(in_contract)) {
        return s1;
      } else if (al_eq(bk, al_sym("int"))) {
        return xan_st_assume_range(s1, sid, xan_fx_min(), xan_fx_max());
      } else if (al_truthy(xan_tuple_kind_p(bk))) {
        return xan_st_assume_tuple_len(s1, sid, bk);
      } else {
        return s1;
      }
    }();
    return xan_vc_project_val_slots(
      vid,
      al_tail(slot_ks),
      al_fx_add(idx, int64_t{1}),
      s2,
      al_cons(sid, ids_acc),
      al_cons(bk, ks_acc)
    );
  }
}

/// Bind extracted multi-value slot terms into env while checking explicit binder type annotations and fix61 bounds.
[[nodiscard]] AlVal xan_vc_bind_one_slot_list(auto names, auto bks, auto slot_ids, auto slot_ks, auto env, auto st, auto ctx) {
  if (al_is_null(names) && al_is_null(slot_ids)) {
    return al_cons(true, al_cons(env, st));
  } else if (al_is_null(names) || al_is_null(slot_ids)) {
    return al_cons(nullptr, al_cat("Arity mismatch in ", ctx));
  } else {
    const auto nm = al_head(names);
    const auto bk = al_head(bks);
    const auto sid = al_head(slot_ids);
    const auto sk = al_head(slot_ks);
    if (al_is_null(bk)) {
      return xan_vc_bind_one_slot_list(
        al_tail(names),
        al_tail(bks),
        al_tail(slot_ids),
        al_tail(slot_ks),
        al_put(env, nm, al_cons(sid, sk)),
        st,
        ctx
      );
    } else if (!(al_truthy(xan_kind_guard_compat_p(sk, bk, true)))) {
      return al_cons(nullptr, al_cat("Type mismatch in ", ctx, " for binder '", al_str(nm), "': expected ", al_str(bk), ", got ", al_str(sk)));
    } else {
      return xan_let_ok(
        (s1(
          [&]() -> AlVal {
            if (al_eq(sk, al_sym("int")) &&
              (al_eq(bk, al_sym("int")) || al_truthy(xan_kind_opt_or_union_has_int_p(bk)))) {
              return xan_vc_prove_range(
                st,
                sid,
                xan_fx_min(),
                xan_fx_max(),
                al_cat(ctx, " i64 binder fix61")
              );
            } else {
              return al_cons(true, st);
            }
          }()
        ))(),
        [&]() -> AlVal {
          const auto bound_k = [&]() -> AlVal {
            if (al_eq(bk, al_sym("exint")) || al_eq(bk, al_sym("num"))) {
              if (al_truthy(xan_utd_p(sk))) {
                return al_cons(al_sym("utd"), bk);
              } else {
                return bk;
              }
            } else if (al_truthy(xan_utd_p(sk))) {
              return sk;
            } else if (al_truthy(xan_opt_kind_p(bk)) || al_truthy(xan_union_kind_p(bk))) {
              return bk;
            } else if (al_eq(bk, al_sym("bool"))) {
              if (al_eq(sk, al_sym("null"))) {
                return al_sym("bool");
              } else {
                return sk;
              }
            } else {
              return sk;
            }
          }();
          return xan_vc_bind_one_slot_list(
            al_tail(names),
            al_tail(bks),
            al_tail(slot_ids),
            al_tail(slot_ks),
            al_put(env, nm, al_cons(sid, bound_k)),
            s1,
            ctx
          );
        }()
      );
    }
  }
}

/// Convert direct (values ...) producer arg branches into bound (env . state) pairs for bind/mv-let.
[[nodiscard]] AlVal xan_vc_bind_from_arg_brs(auto names, auto bks, auto abrs, auto env, auto ctx, auto acc) {
  if (al_is_null(abrs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(abrs);
    return xan_let_ok(
      (es(
        xan_vc_bind_one_slot_list(
          names,
          bks,
          al_at_c<0>(b),
          al_at_c<1>(b),
          env,
          al_at_c<2>(b),
          ctx
        )
      ))(),
      xan_vc_bind_from_arg_brs(names, bks, al_tail(abrs), env, ctx, al_cons(es, acc))
    );
  }
}

/// Convert general producer evaluation branches into bound (env . state) pairs for bind/mv-let.
[[nodiscard]] AlVal xan_vc_bind_from_prod_brs(auto names, auto bks, auto pbrs, auto env, auto ctx, auto acc) {
  if (al_is_null(pbrs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(pbrs);
    const auto pid = al_at_c<0>(b);
    const auto pk = al_at_c<1>(b);
    const auto st = al_at_c<2>(b);
    const auto pd = al_get(al_at_c<1>(st), pid);
    const auto pv = [&]() -> AlVal {
      if (al_eq(al_at_c<0>(pd), al_sym("app")) &&
        al_eq(al_at_c<1>(pd), al_sym("values")) &&
        al_truthy(xan_values_kind_p(pk))) {
        return std::vector<AlVal>{al_at_c<2>(pd), al_tail(pk), st};
      } else if (al_truthy(xan_values_kind_p(pk))) {
        return xan_vc_project_val_slots(pid, al_tail(pk), int64_t{0}, st, nullptr, nullptr);
      } else {
        return std::vector<AlVal>{al_list(pid), al_list(pk), st};
      }
    }();
    return xan_let_ok(
      (es(
        xan_vc_bind_one_slot_list(
          names,
          bks,
          al_at_c<0>(pv),
          al_at_c<1>(pv),
          env,
          al_at_c<2>(pv),
          ctx
        )
      ))(),
      xan_vc_bind_from_prod_brs(names, bks, al_tail(pbrs), env, ctx, al_cons(es, acc))
    );
  }
}

/// Symbolically evaluate (bind specs prod body...) and (mv-let specs prod body...) with full (values ...) propagation.
[[nodiscard]] AlVal xan_vc_eval_bind(auto hd, auto args, auto env, auto st, auto genv, auto exp_k) {
  if (xan_proper_list_len(args) < int64_t{3}) {
    return xan_err_cat("Malformed ", al_str(hd));
  } else {
    const auto ctx = al_str(hd);
    const auto raw_specs = al_nth(int64_t{0}, args);
    const auto prod = al_nth(int64_t{1}, args);
    const auto body = al_tail(al_tail(args));
    return xan_let_ok(
      (bv(xan_parse_bind_specs(raw_specs, ctx)))(bks(xan_vc_resolve_bind_specs(al_at_c<1>(bv), genv, ctx, nullptr))),
      [&]() -> AlVal {
        const auto names = al_at_c<0>(bv);
        const auto nb = xan_proper_list_len(names);
        if (al_is_pair(prod) &&
          al_truthy(xan_proper_list_p(prod)) &&
          al_eq(al_head(prod), al_sym("values"))) {
          if (!(xan_proper_list_len(al_tail(prod)) == nb)) {
            return al_cons(nullptr, al_cat("Arity mismatch in ", ctx, ": expected ", al_str(nb), " value(s), got ", al_str(xan_proper_list_len(al_tail(prod)))));
          } else {
            return xan_let_ok(
              (abrs(xan_vc_eval_args_typed(al_tail(prod), bks, env, st, genv)))(ests(xan_vc_bind_from_arg_brs(names, bks, abrs, env, ctx, nullptr))),
              xan_vc_eval_over_ests(body, ests, genv, exp_k, nullptr)
            );
          }
        } else {
          const auto prod_ek = [&]() -> AlVal {
            if (al_truthy(xan_vc_all_nonnull_p(bks))) {
              if (nb == int64_t{1}) {
                return al_head(bks);
              } else {
                return al_cons(al_sym("values"), bks);
              }
            } else {
              return nullptr;
            }
          }();
          return xan_let_ok(
            (pbrs(xan_vc_eval(prod, env, st, genv, prod_ek)))(ests(xan_vc_bind_from_prod_brs(names, bks, pbrs, env, ctx, nullptr))),
            xan_vc_eval_over_ests(body, ests, genv, exp_k, nullptr)
          );
        }
      }()
    );
  }
}

/// Resolve mixed bare/typed lambda parameter specs against optional expected fn parameter kinds, rejecting unique '!'.
/// Returns `(cons t (cons fn-pkinds env-pkinds))`: unannotated params emit zero AOT entry guard, so `env-pkinds` binds them as unvalidated (`utd`).
[[nodiscard]] AlVal xan_vc_resolve_lambda_params(auto pspecs, auto exp_pks, auto genv, auto fn_acc, auto env_acc) {
  if (al_is_null(pspecs)) {
    return al_cons(true, al_cons(al_reverse(fn_acc), al_reverse(env_acc)));
  } else {
    const auto sp = al_head(pspecs);
    const auto epk = al_if(al_is_pair(exp_pks), [&]() { return al_head(exp_pks); }, [&]() { return nullptr; });
    const auto next_epks = al_if(al_is_pair(exp_pks), [&]() { return al_tail(exp_pks); }, [&]() { return nullptr; });
    if (al_truthy(al_at_c<1>(sp))) {
      return xan_let_ok(
        (rk(
          xan_vc_resolve_local_kind(
            al_at_c<2>(sp),
            genv,
            nullptr,
            al_cat("lambda parameter '", al_str(al_at_c<0>(sp)), "'")
          )
        ))(),
        [&]() -> AlVal {
          if (al_truthy(xan_type_is_unique_p(al_head(rk)))) {
            return al_cons(nullptr, al_cat("Unique '!' type is forbidden in lambda parameter '", al_str(al_at_c<0>(sp)), "'"));
          } else {
            return xan_vc_resolve_lambda_params(
              al_tail(pspecs),
              next_epks,
              genv,
              al_cons(al_tail(rk), fn_acc),
              al_cons(al_tail(rk), env_acc)
            );
          }
        }()
      );
    } else {
      const auto fk = al_if(al_is_null(epk), [&]() { return al_sym("any"); }, [&]() { return epk; });
      const auto ek = al_if(al_is_null(epk), [&]() { return al_sym("any"); }, [&]() { return xan_utd_kind(epk); });
      return xan_vc_resolve_lambda_params(
        al_tail(pspecs),
        next_epks,
        genv,
        al_cons(fk, fn_acc),
        al_cons(ek, env_acc)
      );
    }
  }
}

/// Return per-parameter runtime-guard booleans for lambda specs (t only for explicitly annotated ((x T)) params).
[[nodiscard]] AlVal xan_vc_lambda_param_guards(auto pspecs, auto acc) {
  if (al_is_null(pspecs)) {
    return al_reverse(acc);
  } else {
    return xan_vc_lambda_param_guards(
      al_tail(pspecs),
      al_cons((!al_is_null(al_at_c<1>(al_head(pspecs)))), acc)
    );
  }
}

/// Validate one exit branch against an expected return kind (handling 1-arg/multi-arg values, (? i64), utd, and fix61).
/// `guarded-ret-p` is true only when AOT emits a runtime return guard (`def` non-`values` return or `lambda` with explicit
/// `-> RetType`); without it an unvalidated (utd) result is rejected instead of being promoted.
/// True when `body` is a synthesized erased bool-newtype identity helper `((__xan_nt_bool_id x))`.
// local
[[nodiscard]] bool xan_vc_bool_nt_id_body_p(auto body) {
  return (al_is_pair(body) &&
    al_is_null(al_tail(body)) &&
    al_is_pair(al_head(body)) &&
    al_eq(al_head(al_head(body)), al_sym("__xan_nt_bool_id")));
}

/// Check return-value compatibility, runtime return-guard trap events, and fix61 bounds against `ret-k`.
[[nodiscard]] AlVal xan_vc_check_ret_value_ex(auto rid, auto rk, auto ret_k, auto guarded_ret_p, auto allow_bool_id, auto st, auto nm) {
  const auto eff_ret = xan_unwrap_single_val(ret_k);
  const auto eff_rk = xan_unwrap_single_val(rk);
  if (al_is_null(guarded_ret_p) &&
    (al_truthy(xan_utd_p(eff_rk)) ||
      (al_truthy(xan_values_kind_p(eff_rk)) && al_truthy(xan_any_utd_p(al_tail(eff_rk)))))) {
    return al_cons(nullptr, al_cat("Unvalidated value cannot be returned across unguarded return in ", nm, ": ", al_str(rk)));
  } else if (!(al_truthy(xan_kind_guard_compat_p(
    eff_rk,
    eff_ret,
    al_and(allow_bool_id, [&]() -> AlVal { return xan_bool_or_opt_bool_p(eff_ret); })
  )))) {
    return al_cons(nullptr, al_cat("Return type mismatch in ", nm, ": expected ", al_str(ret_k), ", got ", al_str(rk)));
  } else if (al_truthy(xan_values_kind_p(eff_ret)) && al_truthy(xan_values_kind_p(eff_rk))) {
    const auto rd = al_get(al_at_c<1>(st), rid);
    if (al_eq(al_at_c<0>(rd), al_sym("app")) && al_eq(al_at_c<1>(rd), al_sym("values"))) {
      return xan_vc_check_values_ret_ranges(
        al_at_c<2>(rd),
        al_tail(eff_rk),
        al_tail(eff_ret),
        guarded_ret_p,
        st,
        nm
      );
    } else if (al_is_null(guarded_ret_p) && al_truthy(xan_any_utd_p(al_tail(eff_rk)))) {
      return al_cons(nullptr, al_cat("Unvalidated value cannot be returned in unguarded (values ...) in ", nm));
    } else if (al_truthy(guarded_ret_p)) {
      const auto pv = xan_vc_project_val_slots(rid, al_tail(eff_rk), int64_t{0}, st, nullptr, nullptr);
      return xan_vc_check_values_ret_ranges(
        al_at_c<0>(pv),
        al_at_c<1>(pv),
        al_tail(eff_ret),
        guarded_ret_p,
        al_at_c<2>(pv),
        nm
      );
    } else {
      return al_cons(true, st);
    }
  } else if (al_truthy(xan_kind_opt_or_union_has_int_p(eff_ret))) {
    if (al_eq(eff_rk, al_sym("int"))) {
      return xan_vc_prove_range(
        st,
        rid,
        xan_fx_min(),
        xan_fx_max(),
        al_cat("return ", al_str(eff_ret), " fix61 in ", nm)
      );
    } else if (al_truthy(xan_utd_p(eff_rk))) {
      return al_cons(nullptr, al_cat("Unvalidated value cannot be returned as ", al_str(eff_ret), " in ", nm));
    } else {
      return al_cons(true, st);
    }
  } else if (al_is_null(guarded_ret_p) &&
    al_truthy(xan_utd_p(eff_rk)) &&
    (!al_truthy(xan_bool_or_opt_bool_p(eff_ret)))) {
    return al_cons(nullptr, al_cat("Unvalidated value cannot be returned without runtime return guard in ", nm));
  } else if (!(al_eq(eff_ret, al_sym("int")))) {
    if (al_truthy(guarded_ret_p) &&
      al_truthy(xan_utd_p(eff_rk)) &&
      (!al_truthy(xan_bool_or_opt_bool_p(eff_ret)))) {
      return xan_st_event(st, xan_ev_guard_kind(eff_ret), al_list(rid));
    } else {
      return al_cons(true, st);
    }
  } else if (al_truthy(xan_utd_p(eff_rk))) {
    if (al_truthy(guarded_ret_p)) {
      return xan_let_ok(
        (se(xan_st_event(st, al_sym("fix"), al_list(rid))))(),
        al_cons(true, xan_st_assume_range(se, rid, xan_fx_min(), xan_fx_max()))
      );
    } else {
      return al_cons(nullptr, al_cat("Unvalidated value cannot be returned across unguarded i64 return in ", nm));
    }
  } else {
    return xan_vc_prove_range(
      st,
      rid,
      xan_fx_min(),
      xan_fx_max(),
      al_cat("return i64 fix61 in ", nm)
    );
  }
}

/// Wrapper preserving the 6-argument `xan-vc-check-ret-value` signature with `allow-bool-id = nil`.
[[nodiscard]] AlVal xan_vc_check_ret_value(auto rid, auto rk, auto ret_k, auto guarded_ret_p, auto st, auto nm) {
  return xan_vc_check_ret_value_ex(rid, rk, ret_k, guarded_ret_p, nullptr, st, nm);
}

/// Verify all exit branches of a lambda body against an explicit or inferred return kind, utd soundness, and fix61 bounds.
[[nodiscard]] AlVal xan_vc_check_lambda_brs(auto brs, auto ret_k, auto has_ret, auto inf_k, auto vc_acc, auto cert_acc) {
  if (al_is_null(brs)) {
    if (al_is_null(inf_k)) {
      return al_cons(nullptr, "Lambda body produced no reachable branches");
    } else {
      return al_cons(true, std::vector<AlVal>{inf_k, vc_acc, cert_acc});
    }
  } else {
    const auto b = al_head(brs);
    const auto rid = al_at_c<0>(b);
    const auto rk = al_at_c<1>(b);
    const auto st = al_at_c<2>(b);
    if (!al_is_null(ret_k)) {
      return xan_let_ok(
        (st_r(xan_vc_check_ret_value(rid, rk, ret_k, has_ret, st, "lambda")))(),
        xan_vc_check_lambda_brs(
          al_tail(brs),
          ret_k,
          has_ret,
          ret_k,
          al_fx_add(vc_acc, al_at_c<6>(st_r)),
          al_fx_add(cert_acc, al_at_c<7>(st_r))
        )
      );
    } else {
      const auto eff_rk = xan_unwrap_single_val(rk);
      if (al_truthy(xan_utd_p(eff_rk)) ||
        (al_truthy(xan_values_kind_p(eff_rk)) && al_truthy(xan_any_utd_p(al_tail(eff_rk))))) {
        return al_cons(nullptr, al_cat("Unvalidated value cannot be returned from unannotated lambda: ", al_str(rk)));
      } else {
        const auto next_k = [&]() -> AlVal {
          if (al_is_null(inf_k)) {
            return eff_rk;
          } else if (al_truthy(xan_kind_compat_p(eff_rk, inf_k))) {
            return inf_k;
          } else if (al_truthy(xan_kind_compat_p(inf_k, eff_rk))) {
            return eff_rk;
          } else {
            return nullptr;
          }
        }();
        if (al_is_null(next_k) || al_truthy(xan_kind_has_any_p(next_k))) {
          return al_cons(nullptr, al_cat("Lambda branches have incompatible or unmodeled return types: ", al_str(inf_k), " vs ", al_str(rk)));
        } else {
          return xan_let_ok(
            (st_r(xan_vc_check_ret_value(rid, eff_rk, next_k, nullptr, st, "lambda")))(),
            xan_vc_check_lambda_brs(
              al_tail(brs),
              nullptr,
              nullptr,
              next_k,
              al_fx_add(vc_acc, al_at_c<6>(st_r)),
              al_fx_add(cert_acc, al_at_c<7>(st_r))
            )
          );
        }
      }
    }
  }
}

/// Symbolically verify (lambda params [-> RetType] body...) and return a pure fn-typed term without leaking inner hyps.
[[nodiscard]] AlVal xan_vc_eval_lambda(auto expr, auto env, auto st, auto genv, auto exp_k) {
  return xan_let_ok(
    (lv(xan_split_lambda(expr, "verified function")))(),
    [&]() -> AlVal {
      if (al_truthy(al_at_c<6>(lv))) {
        return al_cons(nullptr, "Verification error: variadic &rest lambda is not modeled in verified pure code (fails closed)");
      } else {
        const auto pnames = al_at_c<0>(lv);
        const auto pspecs = al_at_c<1>(lv);
        const auto has_ret = al_at_c<3>(lv);
        const auto raw_ret = al_at_c<4>(lv);
        const auto body = al_at_c<5>(lv);
        const auto np = xan_proper_list_len(pnames);
        const auto pguards = xan_vc_lambda_param_guards(pspecs, nullptr);
        const auto inner_ek = al_if(al_truthy(xan_opt_kind_p(exp_k)), [&]() { return al_tail(exp_k); }, [&]() { return exp_k; });
        const auto ek_body = [&]() -> AlVal {
          if (al_is_pair(inner_ek) && al_eq(al_head(inner_ek), al_sym("fn"))) {
            return al_tail(inner_ek);
          } else if (al_is_pair(inner_ek) && al_eq(al_head(inner_ek), al_sym("fn-eff"))) {
            return al_tail(al_tail(inner_ek));
          } else {
            return nullptr;
          }
        }();
        const auto exp_pks = al_if((al_is_pair(ek_body) && (xan_proper_list_len(al_head(ek_body)) == np)), [&]() { return al_head(ek_body); }, [&]() { return nullptr; });
        const auto exp_rk = al_if(al_is_pair(ek_body), [&]() { return al_tail(ek_body); }, [&]() { return nullptr; });
        return xan_let_ok(
          (pk_pair(xan_vc_resolve_lambda_params(pspecs, exp_pks, genv, nullptr, nullptr)))(ret_k(
            [&]() -> AlVal {
              if (al_truthy(has_ret)) {
                return xan_let_ok(
                  (rk(xan_vc_resolve_local_kind(raw_ret, genv, true, "lambda return type")))(),
                  al_if(al_truthy(xan_type_is_unique_p(al_head(rk))), [&]() { return al_cons(nullptr, al_cat("Unique '!' type is forbidden in lambda return type: ", al_str(al_head(rk)))); }, [&]() { return al_cons(true, al_tail(rk)); })
                );
              } else {
                return al_cons(true, exp_rk);
              }
            }()
          )),
          [&]() -> AlVal {
            const auto pkinds = al_head(pk_pair);
            const auto env_pkinds = al_tail(pk_pair);
            const auto base_vc = al_at_c<6>(st);
            const auto base_cert = al_at_c<7>(st);
            const auto st_in = xan_st_with_evs(xan_st_with_counts(st, int64_t{0}, int64_t{0}), nullptr, nullptr);
            const auto pv = xan_vc_alloc_params_g(
              pnames,
              env_pkinds,
              pguards,
              int64_t{0},
              st_in,
              env,
              nullptr,
              nullptr,
              true
            );
            const auto st1 = al_at_c<0>(pv);
            const auto lam_env = al_at_c<1>(pv);
            const auto g_lam = xan_ge_for_lambda(genv);
            return xan_let_ok(
              (brs(xan_vc_eval_progn(body, lam_env, st1, g_lam, ret_k)))(chk(xan_vc_check_lambda_brs(brs, ret_k, has_ret, nullptr, int64_t{0}, int64_t{0}))),
              [&]() -> AlVal {
                const auto final_rk = al_at_c<0>(chk);
                const auto fn_k = al_cons(al_sym("fn"), al_cons(pkinds, final_rk));
                const auto st_cnt = xan_st_with_counts(
                  st,
                  al_fx_add(base_vc, al_at_c<1>(chk)),
                  al_fx_add(base_cert, al_at_c<2>(chk))
                );
                const auto lam_desc = std::vector<AlVal>{pnames, pkinds, pguards, has_ret, final_rk, body, env};
                const auto ar = xan_st_alloc_fresh(
                  st_cnt,
                  std::vector<AlVal>{al_sym("var"), "__lambda", xan_t12_term_kind_view(fn_k), lam_desc}
                );
                return al_cons(true, al_list(std::vector<AlVal>{al_head(ar), fn_k, al_tail(ar)}));
              }()
            );
          }()
        );
      }
    }()
  );
}

/// Partition symbolic `or` operand branches into truthy short-circuit results and falsy continuation states.
[[nodiscard]] AlVal xan_vc_eval_or_split_brs(auto brs, auto tbr_acc, auto fst_acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_cons(al_reverse(tbr_acc), al_reverse(fst_acc)));
  } else {
    const auto b = al_head(brs);
    const auto vid = al_at_c<0>(b);
    const auto k = al_at_c<1>(b);
    const auto s1 = al_at_c<2>(b);
    if (!al_truthy(xan_boolish_kind_p(k))) {
      return xan_err_cat("Expected bool operand in value-position 'or', got ", al_str(k));
    } else {
      return xan_let_ok(
        (t_pr(xan_vc_prune_states(al_list(xan_st_add_tne(s1, vid, xan_st_false_id())), nullptr)))(f_pr(xan_vc_prune_states(al_list(xan_st_add_teq(s1, vid, xan_st_false_id())), nullptr))),
        [&]() -> AlVal {
          const auto tbrs = xan_vc_sts_to_brs(t_pr, vid, k, nullptr);
          return xan_vc_eval_or_split_brs(
            al_tail(brs),
            xan_rev_append(tbrs, tbr_acc),
            xan_rev_append(f_pr, fst_acc)
          );
        }()
      );
    }
  }
}

/// Evaluate remaining value-position `or` operands across every narrowed falsy (env . state) pair.
[[nodiscard]] AlVal xan_vc_eval_or_on_ests(auto args, auto ests, auto genv, auto exp_k, auto acc) {
  if (al_is_null(ests)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto es = al_head(ests);
    return xan_let_ok(
      (r(xan_vc_eval_or(args, al_head(es), al_tail(es), genv, exp_k)))(),
      xan_vc_eval_or_on_ests(args, al_tail(ests), genv, exp_k, xan_rev_append(r, acc))
    );
  }
}

/// Symbolically evaluate short-circuiting value-position `(or ...)` without duplicating operand effects or capturing temps.
[[nodiscard]] AlVal xan_vc_eval_or(auto args, auto env, auto st, auto genv, auto exp_k) {
  if (al_is_null(args)) {
    return al_cons(true, al_list(std::vector<AlVal>{xan_st_false_id(), al_sym("bool"), st}));
  } else if (al_is_null(al_tail(args))) {
    return xan_vc_eval(al_head(args), env, st, genv, exp_k);
  } else {
    return xan_let_ok(
      (er(xan_vc_eval(al_head(args), env, st, genv, nullptr)))(sp(xan_vc_eval_or_split_brs(er, nullptr, nullptr)), fbrs(
        xan_vc_eval_or_on_ests(
          al_tail(args),
          xan_vc_narrow_nonnull_ests(
            al_head(args),
            nullptr,
            xan_vc_tag_env(env, al_tail(sp), nullptr)
          ),
          genv,
          exp_k,
          nullptr
        )
      )),
      al_cons(true, xan_append_fast(al_head(sp), fbrs))
    );
  }
}

/// Evaluate remaining value-position `and` operands across every narrowed truthy (env . state) pair.
[[nodiscard]] AlVal xan_vc_eval_and_on_ests(auto args, auto ests, auto genv, auto exp_k, auto acc) {
  if (al_is_null(ests)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto es = al_head(ests);
    return xan_let_ok(
      (r(xan_vc_eval_and(args, al_head(es), al_tail(es), genv, exp_k)))(),
      xan_vc_eval_and_on_ests(args, al_tail(ests), genv, exp_k, xan_rev_append(r, acc))
    );
  }
}

/// Symbolically evaluate short-circuiting value-position `(and ...)` returning the final operand or false on short-circuit.
[[nodiscard]] AlVal xan_vc_eval_and(auto args, auto env, auto st, auto genv, auto exp_k) {
  if (al_is_null(args)) {
    return al_cons(true, al_list(std::vector<AlVal>{xan_st_true_id(), al_sym("bool"), st}));
  } else if (al_is_null(al_tail(args))) {
    return xan_vc_eval(al_head(args), env, st, genv, exp_k);
  } else {
    return xan_let_ok(
      (cr(xan_vc_eval_cond(al_head(args), env, st, genv)))(tbrs(
        xan_vc_eval_and_on_ests(
          al_tail(args),
          xan_vc_narrow_nonnull_ests(
            al_head(args),
            true,
            xan_vc_tag_env(env, al_head(cr), nullptr)
          ),
          genv,
          exp_k,
          nullptr
        )
      ), fbrs(xan_vc_eval_on_sts(nullptr, env, al_tail(cr), genv, exp_k, nullptr))),
      al_cons(true, xan_append_fast(tbrs, fbrs))
    );
  }
}

/// Main Symbolic Expression Evaluator -> (cons t (list (vec val-id kind st))) | (cons nil err)
[[nodiscard]] AlVal xan_vc_eval(auto expr, auto env, auto st, auto genv, auto exp_k) {
  if (al_is_int(expr)) {
    const auto cr = xan_st_int_const(st, expr);
    return al_cons(true, al_list(std::vector<AlVal>{al_head(cr), al_sym("int"), al_tail(cr)}));
  } else if (al_eq(expr, true)) {
    return al_cons(true, al_list(std::vector<AlVal>{xan_st_true_id(), al_sym("bool"), st}));
  } else if (al_is_null(expr)) {
    if ((!al_is_null(exp_k)) && al_truthy(xan_list_kind_p(exp_k))) {
      const auto ar = xan_st_lit(st, nullptr, exp_k);
      const auto lr = xan_st_vlen(al_tail(ar), al_head(ar));
      const auto s2 = xan_st_add_eq_int(al_tail(lr), xan_lin_var(al_head(lr)));
      return al_cons(true, al_list(std::vector<AlVal>{al_head(ar), exp_k, s2}));
    } else if ((!al_is_null(exp_k)) && al_truthy(xan_opt_kind_p(exp_k))) {
      const auto ar = xan_st_lit(st, nullptr, exp_k);
      return al_cons(true, al_list(std::vector<AlVal>{al_head(ar), exp_k, al_tail(ar)}));
    } else if (al_eq(exp_k, al_sym("bool"))) {
      return al_cons(true, al_list(std::vector<AlVal>{xan_st_false_id(), al_sym("bool"), st}));
    } else {
      return al_cons(true, al_list(std::vector<AlVal>{xan_st_false_id(), al_sym("null"), st}));
    }
  } else if (al_is_str(expr)) {
    const auto ar = xan_st_lit(st, expr, al_sym("str"));
    const auto lr = xan_st_vlen(al_tail(ar), al_head(ar));
    const auto s2 = xan_st_add_eq_int(
      al_tail(lr),
      xan_lin_add(xan_lin_var(al_head(lr)), xan_lin_const((int64_t{0} - al_len(expr))))
    );
    return al_cons(true, al_list(std::vector<AlVal>{al_head(ar), al_sym("str"), s2}));
  } else if (al_is_vec(expr)) {
    if (al_is_pair(exp_k) &&
      al_eq(al_head(exp_k), al_sym("vec")) &&
      al_truthy(xan_t18_ref_container_kind_p(exp_k))) {
      return xan_t18_eval_vec_lit_ref(st, xan_vec_to_list(expr), exp_k, genv);
    } else {
      return xan_vc_eval_vec_lit_typed(st, xan_vec_to_list(expr), exp_k);
    }
  } else if (al_is_sym(expr)) {
    if (al_has(env, expr)) {
      const auto bk = al_get(env, expr);
      return al_cons(true, al_list(std::vector<AlVal>{al_head(bk), al_tail(bk), st}));
    } else if (al_has(xan_ge_vmap(genv), expr) && al_is_null(al_at_c<2>(al_get(xan_ge_vmap(genv), expr)))) {
      return al_cons(nullptr, al_cat("Nullary ADT constructor '", al_str(expr), "' must be called as (", al_str(expr), ") in expression position"));
    } else {
      return xan_err_cat("Unbound variable in verified function: ", al_str(expr));
    }
  } else if (al_is_pair(expr) && al_truthy(xan_proper_list_p(expr)) && al_is_sym(al_head(expr))) {
    return xan_vc_eval_app(
      al_head(expr),
      al_tail(expr),
      xan_proper_list_len(al_tail(expr)),
      expr,
      env,
      st,
      genv,
      exp_k
    );
  } else {
    return al_cons(nullptr, "Unsupported expression in verified function");
  }
}

/// Symbolically evaluate a two-way `(if c then [else])`, narrowing each arm and inferring a shared kind when exp-k is nil.
[[nodiscard]] AlVal xan_vc_eval_if(auto args, auto alen, auto env, auto st, auto genv, auto exp_k) {
  const auto cond_e = al_nth(int64_t{0}, args);
  const auto t_e = al_nth(int64_t{1}, args);
  const auto e_e = al_if((alen == int64_t{3}), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; });
  return xan_let_ok(
    (cr(xan_vc_eval_cond(cond_e, env, st, genv)))(),
    [&]() -> AlVal {
      const auto t_ests = xan_vc_narrow_nonnull_ests(cond_e, true, xan_vc_tag_env(env, al_head(cr), nullptr));
      const auto f_ests = xan_vc_narrow_nonnull_ests(cond_e, nullptr, xan_vc_tag_env(env, al_tail(cr), nullptr));
      const auto tr0 = xan_vc_eval_over_ests(al_list(t_e), t_ests, genv, exp_k, nullptr);
      if (al_truthy(al_head(tr0))) {
        const auto tk = [&]() -> AlVal {
          if (al_is_null(exp_k) &&
            al_is_pair(al_tail(tr0)) &&
            (!(al_eq(al_at_c<1>(al_head(al_tail(tr0))), al_sym("empty-list"))))) {
            return xan_strip_utd(al_at_c<1>(al_head(al_tail(tr0))));
          } else {
            return exp_k;
          }
        }();
        const auto er0 = xan_vc_eval_over_ests(al_list(e_e), f_ests, genv, tk, nullptr);
        const auto er1 = al_if((al_is_null(al_head(er0)) && al_is_null(exp_k) && (!al_is_null(tk))), [&]() { return xan_vc_eval_over_ests(al_list(e_e), f_ests, genv, nullptr, nullptr); }, [&]() { return er0; });
        if (al_truthy(al_head(er1))) {
          return al_cons(true, xan_append_fast(al_tail(tr0), al_tail(er1)));
        } else {
          return er1;
        }
      } else if (!al_is_null(exp_k)) {
        return tr0;
      } else {
        return xan_let_ok(
          (er0(xan_vc_eval_over_ests(al_list(e_e), f_ests, genv, nullptr, nullptr)))(),
          [&]() -> AlVal {
            const auto ek = al_if((al_is_pair(er0) && (!(al_eq(al_at_c<1>(al_head(er0)), al_sym("empty-list"))))), [&]() { return xan_strip_utd(al_at_c<1>(al_head(er0))); }, [&]() { return nullptr; });
            if (al_is_null(ek)) {
              return tr0;
            } else {
              return xan_let_ok(
                (tr1(xan_vc_eval_over_ests(al_list(t_e), t_ests, genv, ek, nullptr)))(),
                al_cons(true, xan_append_fast(tr1, er0))
              );
            }
          }()
        );
      }
    }()
  );
}

/// Evaluate an application whose head is a symbol: literals, and/or, conditions, arithmetic and control flow.
[[nodiscard]] AlVal xan_vc_eval_app(auto hd, auto args, auto alen, auto expr, auto env, auto st, auto genv, auto exp_k) {
  if (al_has(env, hd)) {
    return al_cons(nullptr, al_cat("Hygiene violation: cannot call local variable '", al_str(hd), "'"));
  } else if (al_eq(hd, al_sym("__xan_float"))) {
    return al_cons(nullptr, "Unsupported float literal syntax in Alien");
  } else if (al_eq(hd, al_sym("__xan_nt_bool_id")) && (alen == int64_t{1})) {
    return xan_vc_eval(al_head(args), env, st, genv, exp_k);
  } else if ((al_eq(hd, al_sym("vec-set")) || al_eq(hd, al_sym("pvec-set")) || al_eq(hd, al_sym("put"))) &&
    (alen >= int64_t{1}) &&
    al_truthy(xan_t12_struct_valued_p(al_head(args), env, xan_ge_smap(genv), xan_ge_dmap(genv)))) {
    return al_cons(nullptr, al_cat("Raw positional write (", al_str(hd), ") on a declared struct/ADT value is rejected: ", "it could install a field violating that type's declared invariant"));
  } else if (al_eq(hd, al_sym("quote")) && (alen == int64_t{1})) {
    const auto qv = al_head(args);
    if (al_is_sym(qv)) {
      const auto ar = xan_st_lit(st, qv, al_sym("sym"));
      return al_cons(true, al_list(std::vector<AlVal>{al_head(ar), xan_t12_sym_lit_kind(qv), al_tail(ar)}));
    } else if (al_is_null(qv)) {
      const auto lk = al_if(((!al_is_null(exp_k)) && al_truthy(xan_list_kind_p(exp_k))), [&]() { return exp_k; }, [&]() { return al_sym("empty-list"); });
      const auto ar = xan_st_lit(st, nullptr, lk);
      const auto lr = xan_st_vlen(al_tail(ar), al_head(ar));
      const auto s2 = xan_st_add_eq_int(al_tail(lr), xan_lin_var(al_head(lr)));
      return al_cons(true, al_list(std::vector<AlVal>{al_head(ar), lk, s2}));
    } else {
      return al_cons(nullptr, "Unsupported quoted literal in verified contract");
    }
  } else if (al_eq(hd, al_sym("__xa_vec_lit"))) {
    if (al_is_pair(exp_k) &&
      al_eq(al_head(exp_k), al_sym("vec")) &&
      al_truthy(xan_t18_ref_container_kind_p(exp_k))) {
      return xan_t18_eval_vec_lit_ref(st, args, exp_k, genv);
    } else {
      return xan_vc_eval_vec_lit_typed(st, args, exp_k);
    }
  } else if (al_eq(hd, al_sym("and"))) {
    return xan_vc_eval_and(args, env, st, genv, exp_k);
  } else if (al_eq(hd, al_sym("or"))) {
    return xan_vc_eval_or(args, env, st, genv, exp_k);
  } else if (al_eq(hd, al_sym("<")) ||
    al_eq(hd, al_sym("<=")) ||
    al_eq(hd, al_sym(">")) ||
    al_eq(hd, al_sym(">=")) ||
    al_eq(hd, al_sym("=")) ||
    al_eq(hd, al_sym("fx<")) ||
    al_eq(hd, al_sym("fx<=")) ||
    al_eq(hd, al_sym("fx>")) ||
    al_eq(hd, al_sym("fx>=")) ||
    al_eq(hd, al_sym("fx=")) ||
    al_eq(hd, al_sym("equal")) ||
    al_eq(hd, al_sym("eq")) ||
    al_eq(hd, al_sym("not")) ||
    al_eq(hd, al_sym("null")) ||
    al_eq(hd, al_sym("pairp")) ||
    al_eq(hd, al_sym("fixnump")) ||
    al_truthy(xan_type_pred_op_p(hd))) {
    return xan_let_ok(
      (cr(xan_vc_eval_cond(expr, env, st, genv)))(),
      [&]() -> AlVal {
        const auto tbrs = xan_vc_sts_to_brs(al_head(cr), xan_st_true_id(), al_sym("bool"), nullptr);
        const auto fbrs = xan_vc_sts_to_brs(al_tail(cr), xan_st_false_id(), al_sym("bool"), nullptr);
        return al_cons(true, xan_append_fast(tbrs, fbrs));
      }()
    );
  } else if (al_eq(hd, al_sym("-")) && (alen == int64_t{1})) {
    return xan_vc_eval(al_list(al_sym("-"), int64_t{0}, al_head(args)), env, st, genv, exp_k);
  } else if ((al_eq(hd, al_sym("+")) || al_eq(hd, al_sym("*")) || al_eq(hd, al_sym("-"))) &&
    (alen >= int64_t{2})) {
    if (alen == int64_t{2}) {
      return xan_let_ok(
        (ar(xan_vc_eval_args(args, env, st, genv)))(),
        xan_vc_eval_arith_op(hd, nullptr, ar, nullptr)
      );
    } else {
      return xan_vc_eval(
        al_cons(hd, al_cons(al_list(hd, al_nth(int64_t{0}, args), al_nth(int64_t{1}, args)), al_tail(al_tail(args)))),
        env,
        st,
        genv,
        exp_k
      );
    }
  } else if ((al_eq(hd, al_sym("/")) || al_eq(hd, al_sym("mod"))) && (alen == int64_t{2})) {
    return xan_let_ok(
      (ar(xan_vc_eval_args(args, env, st, genv)))(),
      xan_vc_eval_arith_op(hd, nullptr, ar, nullptr)
    );
  } else if ((al_eq(hd, al_sym("fx+")) ||
      al_eq(hd, al_sym("fx-")) ||
      al_eq(hd, al_sym("fx*")) ||
      al_eq(hd, al_sym("fx/")) ||
      al_eq(hd, al_sym("fxmod")) ||
      al_eq(hd, al_sym("fxshl"))) &&
    (alen == int64_t{2})) {
    return xan_let_ok(
      (ar(xan_vc_eval_args(args, env, st, genv)))(),
      xan_vc_eval_arith_op(hd, true, ar, nullptr)
    );
  } else if (al_eq(hd, al_sym("if")) && ((alen == int64_t{2}) || (alen == int64_t{3}))) {
    return xan_vc_eval_if(args, alen, env, st, genv, exp_k);
  } else if (al_eq(hd, al_sym("cond"))) {
    return xan_vc_eval_cond_clauses(args, al_list(al_cons(env, st)), genv, exp_k, nullptr);
  } else if (al_eq(hd, al_sym("case")) && (alen >= int64_t{2})) {
    return xan_let_ok(
      (ccr(xan_case_validate_clauses(al_tail(args), nullptr, nullptr)))(sr(xan_vc_eval(al_head(args), env, st, genv, nullptr))),
      xan_vc_eval_case_brs(al_tail(args), sr, env, genv, exp_k, nullptr)
    );
  } else if (al_eq(hd, al_sym("match")) && (alen >= int64_t{2})) {
    return xan_let_ok(
      (sr(xan_vc_eval(al_head(args), env, st, genv, nullptr)))(),
      xan_vc_eval_match_brs(al_tail(args), sr, env, genv, exp_k, nullptr)
    );
  } else {
    return xan_vc_eval_app_b(hd, args, alen, expr, env, st, genv, exp_k);
  }
}

/// Map membership is an opaque boolean over already-validated map and key terms. It never reads a value slot.
// local
[[nodiscard]] XanRespair xan_vc_map_membership(AlVal brs, std::vector<AlVal> acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto br = al_head(brs);
    const auto ids = al_at_c<0>(br);
    const auto ks = al_at_c<1>(br);
    const auto mk = al_head(ks);
    const auto kk = al_head(al_tail(ks));
    if (al_is_pair(mk) &&
      al_eq(al_head(mk), al_sym("map")) &&
      al_is_pair(al_tail(mk)) &&
      (al_eq(kk, al_sym("str")) || al_eq(kk, al_sym("sym")) || al_eq(kk, al_sym("int"))) &&
      al_equal(kk, al_head(al_tail(mk)))) {
      const auto ar = xan_st_app(al_at_c<2>(br), "map-has", al_sym("map-has"), ids, al_sym("bool"));
      return xan_vc_map_membership(
        al_tail(brs),
        al_cons(std::vector<AlVal>{al_head(ar), al_sym("bool"), al_tail(ar)}, acc)
      );
    } else {
      return al_cons(nullptr, "map-has requires a typed map and a validated scalar key");
    }
  }
}

/// Evaluate bindings, values, lambdas, constructors, vector/stdlib ops and user calls, rejecting unmodeled ops.
[[nodiscard]] AlVal xan_vc_eval_app_b(auto hd, auto args, auto alen, auto expr, auto env, auto st, auto genv, auto exp_k) {
  if (al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let")) || al_eq(hd, al_sym("let*"))) {
    if (alen < int64_t{2}) {
      return xan_err_cat("Malformed ", al_str(hd));
    } else {
      return xan_let_ok(
        (br(
          xan_vc_eval_let_binds(
            al_head(args),
            env,
            al_list(al_cons(env, st)),
            al_eq(hd, al_sym("let*")),
            genv
          )
        ))(),
        xan_vc_eval_over_ests(al_tail(args), br, genv, exp_k, nullptr)
      );
    }
  } else if (al_eq(hd, al_sym("bind")) || al_eq(hd, al_sym("mv-let"))) {
    return xan_vc_eval_bind(hd, args, env, st, genv, exp_k);
  } else if (al_eq(hd, al_sym("values"))) {
    if (alen == int64_t{0}) {
      return al_cons(nullptr, "Malformed (values): requires at least 1 argument");
    } else if (alen == int64_t{1}) {
      const auto ek1 = al_if((al_truthy(xan_values_kind_p(exp_k)) && (xan_proper_list_len(al_tail(exp_k)) == int64_t{1})), [&]() { return al_head(al_tail(exp_k)); }, [&]() { return exp_k; });
      return xan_let_ok(
        (er(xan_vc_eval(al_head(args), env, st, genv, ek1)))(_sv(xan_vc_check_single_value_brs(er))),
        al_cons(true, er)
      );
    } else {
      const auto slot_eks = al_if((al_truthy(xan_values_kind_p(exp_k)) && (xan_proper_list_len(al_tail(exp_k)) == alen)), [&]() { return al_tail(exp_k); }, [&]() { return nullptr; });
      return xan_let_ok(
        (ar(xan_vc_eval_args_typed(args, slot_eks, env, st, genv)))(),
        xan_vc_eval_values_brs(ar, nullptr)
      );
    }
  } else if (al_eq(hd, al_sym("lambda"))) {
    return xan_vc_eval_lambda(expr, env, st, genv, exp_k);
  } else if (al_eq(hd, al_sym("progn")) || al_eq(hd, al_sym("with-arena"))) {
    return xan_vc_eval_progn(args, env, st, genv, exp_k);
  } else if (al_eq(hd, al_sym("cons")) && (alen == int64_t{2})) {
    const auto is_pair = (al_is_pair(exp_k) && al_eq(al_head(exp_k), al_sym("pair")));
    const auto head_ek = [&]() -> AlVal {
      if (al_truthy(is_pair)) {
        return al_head(al_tail(exp_k));
      } else if (al_is_pair(exp_k) && al_eq(al_head(exp_k), al_sym("list"))) {
        if (al_truthy(xan_t12_ref_k_p(al_tail(exp_k)))) {
          return xan_t12_ref_k_base(al_tail(exp_k));
        } else {
          return al_tail(exp_k);
        }
      } else {
        return nullptr;
      }
    }();
    const auto tail_ek = [&]() -> AlVal {
      if (al_truthy(is_pair)) {
        return al_tail(al_tail(exp_k));
      } else if ((!al_is_null(exp_k)) && al_truthy(xan_list_kind_p(exp_k))) {
        return exp_k;
      } else {
        return al_sym("empty-list");
      }
    }();
    return xan_let_ok(
      (ar(xan_vc_eval_args_typed(args, al_list(head_ek, tail_ek), env, st, genv)))(),
      xan_t18_eval_cons_brs(ar, exp_k, genv, nullptr)
    );
  } else if (al_eq(hd, al_sym("list"))) {
    if (al_is_null(args)) {
      return xan_vc_eval(
        nullptr,
        env,
        st,
        genv,
        al_if(((!al_is_null(exp_k)) && al_truthy(xan_list_kind_p(exp_k))), [&]() { return exp_k; }, [&]() { return al_sym("empty-list"); })
      );
    } else {
      return xan_vc_eval(
        al_list(al_sym("cons"), al_head(args), al_cons(al_sym("list"), al_tail(args))),
        env,
        st,
        genv,
        exp_k
      );
    }
  } else if (al_eq(hd, al_sym("vec"))) {
    return xan_vc_eval_vec_ctor(args, env, st, genv, exp_k);
  } else if (al_eq(hd, al_sym("i64-vec-len")) ||
    al_eq(hd, al_sym("i32-vec-len")) ||
    al_eq(hd, al_sym("u8-vec-len")) ||
    al_eq(hd, al_sym("f32-vec-len")) ||
    al_eq(hd, al_sym("i64-vec-make")) ||
    al_eq(hd, al_sym("i32-vec-make")) ||
    al_eq(hd, al_sym("u8-vec-make")) ||
    al_eq(hd, al_sym("f32-vec-make")) ||
    al_eq(hd, al_sym("i64-vec-ref")) ||
    al_eq(hd, al_sym("i32-vec-ref")) ||
    al_eq(hd, al_sym("u8-vec-ref")) ||
    al_eq(hd, al_sym("f32-vec-ref")) ||
    al_eq(hd, al_sym("i64-vec-set")) ||
    al_eq(hd, al_sym("i32-vec-set")) ||
    al_eq(hd, al_sym("u8-vec-set")) ||
    al_eq(hd, al_sym("f32-vec-set")) ||
    al_eq(hd, al_sym("i32-vec-add")) ||
    al_eq(hd, al_sym("f32-vec-add")) ||
    al_eq(hd, al_sym("i32-vec-dot")) ||
    al_eq(hd, al_sym("f32-vec-scale")) ||
    al_eq(hd, al_sym("u8-vec-find")) ||
    al_eq(hd, al_sym("i64-vec-sum")) ||
    al_eq(hd, al_sym("i32-vec-sum")) ||
    al_eq(hd, al_sym("u8-vec-sum")) ||
    al_eq(hd, al_sym("vec-len")) ||
    al_eq(hd, al_sym("len")) ||
    al_eq(hd, al_sym("length"))) {
    return xan_let_ok(
      (ar(xan_vc_eval_args(args, env, st, genv)))(),
      xan_vc_eval_vec_op(hd, ar, nullptr)
    );
  } else if (al_truthy(xan_t21c_vecx_op_p(hd))) {
    return xan_t21c_eval_vecx(hd, args, alen, env, st, genv, exp_k);
  } else if (al_eq(hd, al_sym("vec-ref")) ||
    al_eq(hd, al_sym("at")) ||
    al_eq(hd, al_sym("vec-make")) ||
    al_eq(hd, al_sym("vec-set")) ||
    al_eq(hd, al_sym("car")) ||
    al_eq(hd, al_sym("cdr")) ||
    al_eq(hd, al_sym("nth")) ||
    al_eq(hd, al_sym("pvec-empty")) ||
    al_eq(hd, al_sym("pvec-len")) ||
    al_eq(hd, al_sym("pvec-ref")) ||
    al_eq(hd, al_sym("pvec-set")) ||
    al_eq(hd, al_sym("pvec-push")) ||
    al_eq(hd, al_sym("make-map")) ||
    al_eq(hd, al_sym("map")) ||
    al_eq(hd, al_sym("has")) ||
    al_eq(hd, al_sym("map-has")) ||
    al_eq(hd, al_sym("get")) ||
    al_eq(hd, al_sym("map-get")) ||
    al_eq(hd, al_sym("put")) ||
    al_eq(hd, al_sym("map-put")) ||
    al_eq(hd, al_sym("del")) ||
    al_eq(hd, al_sym("map-del"))) {
    return xan_t18_eval_op(hd, args, alen, env, st, genv, exp_k);
  } else if ((al_eq(hd, al_sym("has")) || al_eq(hd, al_sym("map-has"))) && (alen == int64_t{2})) {
    return xan_let_ok((ar(xan_vc_eval_args(args, env, st, genv)))(), xan_vc_map_membership(ar, {}));
  } else if (al_eq(hd, al_sym("map-get-or")) ||
    al_eq(hd, al_sym("get-or")) ||
    al_eq(hd, al_sym("vec-get-or")) ||
    al_eq(hd, al_sym("pvec-get-or"))) {
    return xan_let_ok(
      (ar(xan_vc_eval_args_typed(args, al_list(nullptr, nullptr, exp_k), env, st, genv)))(),
      xan_t18_eval_get_or_ref(hd, ar, genv, nullptr)
    );
  } else if (al_eq(hd, al_sym("list-head-or"))) {
    return xan_let_ok(
      (ar(xan_vc_eval_args_typed(args, al_list(al_sym("empty-list"), exp_k), env, st, genv)))(),
      xan_t18_eval_get_or_ref(hd, ar, genv, nullptr)
    );
  } else if (al_eq(hd, al_sym("try-parse-lisp"))) {
    return xan_let_ok(
      (ar(xan_vc_eval_args(args, env, st, genv)))(),
      xan_vc_eval_safe_stdlib(hd, ar, nullptr)
    );
  } else if (al_has(xan_ge_vmap(genv), hd)) {
    const auto eks = xan_vc_expected_adt_arg_ks(hd, genv, exp_k);
    return xan_let_ok(
      (ar(xan_vc_eval_args_typed(args, eks, env, st, genv)))(),
      xan_vc_eval_adt_ctor(hd, ar, genv, exp_k, nullptr)
    );
  } else if (al_has(xan_ge_sopmap(genv), hd)) {
    const auto sinfo = al_get(xan_ge_sopmap(genv), hd);
    const auto eks = xan_vc_expected_struct_arg_ks(sinfo, genv, exp_k);
    return xan_let_ok(
      (ar(xan_vc_eval_args_typed(args, eks, env, st, genv)))(),
      xan_vc_eval_struct_op(sinfo, ar, genv, exp_k, nullptr)
    );
  } else if (al_has(xan_ge_tsigs(genv), hd)) {
    const auto sig = al_get(xan_ge_tsigs(genv), hd);
    const auto pkinds = al_if(al_is_null(al_at_c<8>(sig)), [&]() { return al_at_c<1>(sig); }, [&]() { return nullptr; });
    return xan_let_ok(
      (ar(xan_vc_eval_args_typed(args, pkinds, env, st, genv)))(),
      xan_vc_eval_fn_call(hd, ar, genv, exp_k, nullptr)
    );
  } else if ((alen == int64_t{1}) &&
    (!(al_is_null(xan_t21a_nom_pred_target(hd, xan_ge_smap(genv), xan_ge_dmap(genv)))))) {
    return xan_t21a_eval_nom_pred(
      xan_t21a_nom_pred_target(hd, xan_ge_smap(genv), xan_ge_dmap(genv)),
      hd,
      args,
      env,
      st,
      genv
    );
  } else {
    return al_cons(nullptr, al_cat("Unsupported or unmodeled op in verified contract/body: (", al_str(hd), " ...)"));
  }
}

/// Wrap each path state in a list with a shared symbolic result term ID and kind.
[[nodiscard]] AlVal xan_vc_sts_to_brs(auto sts, auto vid, auto k, auto acc) {
  if (al_is_null(sts)) {
    return al_reverse(acc);
  } else {
    return xan_vc_sts_to_brs(
      al_tail(sts),
      vid,
      k,
      al_cons(std::vector<AlVal>{vid, k, al_head(sts)}, acc)
    );
  }
}

/// Symbolically evaluate an expression on every state in a list while enforcing the 128-branch cap.
[[nodiscard]] AlVal xan_vc_eval_on_sts(auto expr, auto env, auto sts, auto genv, auto exp_k, auto acc) {
  if (al_is_null(sts)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xan_let_ok(
      (r(xan_vc_eval(expr, env, al_head(sts), genv, exp_k)))(),
      [&]() -> AlVal {
        const auto nacc = xan_rev_append(r, acc);
        if (xan_proper_list_len(nacc) > int64_t{128}) {
          return al_cons(nullptr, "Verification failed: branch limit (128) exceeded");
        } else {
          return xan_vc_eval_on_sts(expr, env, al_tail(sts), genv, exp_k, nacc);
        }
      }()
    );
  }
}

/// Evaluate a cond test predicate across (env . state) pairs, returning narrowed true and false (env . state) lists.
[[nodiscard]] AlVal xan_vc_cond_map_ests(auto pred, auto ests, auto genv, auto tacc, auto facc) {
  if (al_is_null(ests)) {
    return al_cons(true, al_cons(al_reverse(tacc), al_reverse(facc)));
  } else {
    const auto es = al_head(ests);
    const auto env1 = al_head(es);
    const auto st1 = al_tail(es);
    return xan_let_ok(
      (r(xan_vc_eval_cond(pred, env1, st1, genv)))(),
      xan_vc_cond_map_ests(
        pred,
        al_tail(ests),
        genv,
        xan_rev_append(
          xan_vc_narrow_nonnull_ests(pred, true, xan_vc_tag_env(env1, al_head(r), nullptr)),
          tacc
        ),
        xan_rev_append(
          xan_vc_narrow_nonnull_ests(pred, nullptr, xan_vc_tag_env(env1, al_tail(r), nullptr)),
          facc
        )
      )
    );
  }
}

/// Convert fallthrough (env . state) pairs of a cond expression into nil/false return branches.
[[nodiscard]] AlVal xan_vc_ests_to_false_brs(auto ests, auto acc) {
  if (al_is_null(ests)) {
    return al_reverse(acc);
  } else {
    return xan_vc_ests_to_false_brs(
      al_tail(ests),
      al_cons(std::vector<AlVal>{xan_st_false_id(), al_sym("bool"), al_tail(al_head(ests))}, acc)
    );
  }
}

/// Symbolically evaluate cond clauses sequentially with nullable narrowing, returning false/nil on fallthrough.
[[nodiscard]] AlVal xan_vc_eval_cond_clauses(auto cls, auto ests, auto genv, auto exp_k, auto acc) {
  if (al_is_null(ests)) {
    return al_cons(true, al_reverse(acc));
  } else if (al_is_null(cls)) {
    if ((!al_is_null(exp_k)) &&
      (al_truthy(xan_list_kind_p(exp_k)) || al_truthy(xan_opt_kind_p(exp_k)))) {
      return xan_let_ok(
        (fr(xan_vc_eval_over_ests(al_list(nullptr), ests, genv, exp_k, nullptr)))(),
        al_cons(true, xan_rev_append(acc, fr))
      );
    } else {
      return al_cons(true, xan_rev_append(acc, xan_vc_ests_to_false_brs(ests, nullptr)));
    }
  } else {
    const auto cl = al_head(cls);
    const auto test = al_head(cl);
    const auto body = al_tail(cl);
    return xan_let_ok(
      (cr(xan_vc_cond_map_ests(test, ests, genv, nullptr, nullptr)))(),
      [&]() -> AlVal {
        const auto tests = al_head(cr);
        const auto fests = al_tail(cr);
        return xan_let_ok(
          (tr(xan_vc_eval_over_ests(body, tests, genv, exp_k, nullptr)))(),
          xan_vc_eval_cond_clauses(al_tail(cls), fests, genv, exp_k, xan_rev_append(tr, acc))
        );
      }()
    );
  }
}

/// Validate case clause structure and reject duplicate default (t/else) branches or improper datum lists.
[[nodiscard]] AlVal xan_case_validate_clauses(auto cls, auto seen_def, auto seen_keys) {
  if (al_is_null(cls)) {
    return al_cons(true, nullptr);
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) &&
      al_truthy(xan_proper_list_p(cl)) &&
      (xan_proper_list_len(cl) >= int64_t{2}))) {
      return al_cons(nullptr, "Malformed case clause");
    } else {
      const auto keys = al_head(cl);
      if (al_eq(keys, al_sym("else")) || al_eq(keys, true)) {
        if (al_truthy(seen_def)) {
          return al_cons(nullptr, "Duplicate else clause in case");
        } else {
          return xan_case_validate_clauses(al_tail(cls), true, seen_keys);
        }
      } else if (al_is_pair(keys) && (!al_truthy(xan_proper_list_p(keys)))) {
        return al_cons(nullptr, "Malformed case datum list");
      } else {
        return xan_let_ok(
          (sk2(
            xan_case_add_keys(
              [&]() -> AlVal {
                if (al_is_pair(keys)) {
                  return keys;
                } else if (al_is_null(keys)) {
                  return nullptr;
                } else {
                  return al_list(keys);
                }
              }(),
              seen_keys
            )
          ))(),
          xan_case_validate_clauses(al_tail(cls), seen_def, sk2)
        );
      }
    }
  }
}

/// Type-prefixed tag of a case datum (compiler parity with xa-chk-case-key-tag: distinct types never collide).
[[nodiscard]] AlVal xan_case_key_tag(auto k) {
  if (al_is_null(k)) {
    return "o:nil";
  } else if (al_is_sym(k)) {
    return al_cat("y:", al_string_downcase(al_str(k)));
  } else if (al_is_int(k)) {
    return al_cat("n:", al_str(k));
  } else if (al_is_str(k)) {
    return al_cat("s:", k);
  } else {
    return al_cat("o:", al_format_sexp(k));
  }
}

/// Add a clause's datums to the seen tags, failing like the compiler on any key repeated across or within arms.
[[nodiscard]] AlVal xan_case_add_keys(auto ks, auto seen) {
  if (!al_is_pair(ks)) {
    return al_cons(true, seen);
  } else {
    const auto tag = xan_case_key_tag(al_head(ks));
    if (al_truthy(al_member(tag, seen))) {
      return al_cons(nullptr, al_cat("Duplicate case key ", al_if(al_is_null(al_head(ks)), [&]() { return "nil"; }, [&]() { return al_str(al_head(ks)); })));
    } else {
      return xan_case_add_keys(al_tail(ks), al_cons(tag, seen));
    }
  }
}

/// Split a state across a case clause's default marker, single datum, or datum list.
[[nodiscard]] AlVal xan_vc_case_match_keys(auto keys, auto sv, auto sk, auto st) {
  if (al_eq(keys, al_sym("else")) || al_eq(keys, true)) {
    return al_cons(true, al_cons(al_list(st), nullptr));
  } else if (al_is_null(keys)) {
    return al_cons(true, al_cons(nullptr, al_list(st)));
  } else if (al_is_pair(keys) && al_truthy(xan_proper_list_p(keys))) {
    return xan_vc_case_match_key_list(keys, sv, sk, al_list(st), nullptr);
  } else {
    return xan_vc_case_match_key_list(al_list(keys), sv, sk, al_list(st), nullptr);
  }
}

/// Match a case clause's list of literal datums sequentially, accumulating matched and unmatched states.
[[nodiscard]] AlVal xan_vc_case_match_key_list(auto ks, auto sv, auto sk, auto rem_sts, auto macc) {
  if (al_is_null(ks) || al_is_null(rem_sts)) {
    return al_cons(true, al_cons(al_reverse(macc), rem_sts));
  } else {
    const auto k = al_head(ks);
    return xan_let_ok(
      (r(xan_vc_case_one_key(k, sv, sk, rem_sts, nullptr, nullptr)))(),
      xan_vc_case_match_key_list(
        al_tail(ks),
        sv,
        sk,
        al_tail(r),
        xan_rev_append(al_head(r), macc)
      )
    );
  }
}

/// Split states on equality/disequality against one integer, symbol, or string case datum.
[[nodiscard]] AlVal xan_vc_case_one_key(auto k, auto sv, auto sk, auto sts, auto macc, auto facc) {
  if (al_is_null(sts)) {
    return xan_let_ok(
      (mp(xan_vc_prune_states(al_reverse(macc), nullptr)))(fp(xan_vc_prune_states(al_reverse(facc), nullptr))),
      al_cons(true, al_cons(mp, fp))
    );
  } else {
    const auto st = al_head(sts);
    if (al_is_int(k) && al_truthy(xan_int_k_p(sk))) {
      return xan_vc_case_one_key(
        k,
        sv,
        sk,
        al_tail(sts),
        al_cons(xan_st_add_eq_int(st, xan_lin_add(xan_lin_var(sv), xan_lin_const((int64_t{0} - k)))), macc),
        al_cons(xan_st_add_le(
          st,
          xan_lin_add(xan_lin_var_c(sv, int64_t{-1}), xan_lin_const((k + int64_t{1})))
        ), al_cons(xan_st_add_le(
          st,
          xan_lin_add(xan_lin_var(sv), xan_lin_const((int64_t{1} + (int64_t{0} - k))))
        ), facc))
      );
    } else if (al_is_sym(k) && al_eq(xan_t12_sym_view(xan_strip_utd(sk)), al_sym("sym"))) {
      const auto lr = xan_st_lit(st, k, al_sym("sym"));
      return xan_vc_case_one_key(
        k,
        sv,
        sk,
        al_tail(sts),
        al_cons(xan_st_add_teq(al_tail(lr), sv, al_head(lr)), macc),
        al_cons(xan_st_add_tne(al_tail(lr), sv, al_head(lr)), facc)
      );
    } else if (al_is_str(k) && al_eq(sk, al_sym("str"))) {
      const auto lr = xan_st_lit(st, k, al_sym("str"));
      return xan_vc_case_one_key(
        k,
        sv,
        sk,
        al_tail(sts),
        al_cons(xan_st_add_teq(al_tail(lr), sv, al_head(lr)), macc),
        al_cons(xan_st_add_tne(al_tail(lr), sv, al_head(lr)), facc)
      );
    } else {
      return al_cons(nullptr, "Unsupported case key type in verified function");
    }
  }
}

/// Symbolically evaluate case clauses across surviving scrutinee states, returning nil on fallthrough.
[[nodiscard]] AlVal xan_vc_eval_case_clauses(auto cls, auto sv, auto sk, auto env, auto sts, auto genv, auto exp_k, auto acc) {
  if (al_is_null(sts)) {
    return al_cons(true, al_reverse(acc));
  } else if (al_is_null(cls)) {
    if ((!al_is_null(exp_k)) && al_truthy(xan_list_kind_p(exp_k))) {
      return xan_let_ok(
        (fr(xan_vc_eval_on_sts(nullptr, env, sts, genv, exp_k, nullptr)))(),
        al_cons(true, xan_rev_append(acc, fr))
      );
    } else {
      return al_cons(true, xan_rev_append(acc, xan_vc_sts_to_brs(sts, xan_st_false_id(), al_sym("bool"), nullptr)));
    }
  } else {
    const auto cl = al_head(cls);
    const auto keys = al_head(cl);
    const auto body = al_tail(cl);
    return xan_let_ok(
      (mr(xan_vc_case_split_sts(keys, sv, sk, sts, nullptr, nullptr)))(br(
        xan_vc_eval_over_ests(
          body,
          xan_vc_tag_env(env, al_head(mr), nullptr),
          genv,
          exp_k,
          nullptr
        )
      )),
      xan_vc_eval_case_clauses(
        al_tail(cls),
        sv,
        sk,
        env,
        al_tail(mr),
        genv,
        exp_k,
        xan_rev_append(br, acc)
      )
    );
  }
}

/// Partition a list of scrutinee states into those matching a case clause's keys and those falling through.
[[nodiscard]] AlVal xan_vc_case_split_sts(auto keys, auto sv, auto sk, auto sts, auto macc, auto facc) {
  if (al_is_null(sts)) {
    return al_cons(true, al_cons(al_reverse(macc), al_reverse(facc)));
  } else {
    return xan_let_ok(
      (r(xan_vc_case_match_keys(keys, sv, sk, al_head(sts))))(),
      xan_vc_case_split_sts(
        keys,
        sv,
        sk,
        al_tail(sts),
        xan_rev_append(al_head(r), macc),
        xan_rev_append(al_tail(r), facc)
      )
    );
  }
}

/// Dispatch symbolic case evaluation across every branch returned by evaluating the scrutinee.
/// The Wave-T12 arm audit (closed-union membership and exhaustiveness) belongs to the scrutinee's DECLARED
/// type, so it runs only at inline depth 0, on the function's own specification. Inside an inlined callee the
/// scrutinee kind is narrowed by the call site (a literal `(idem 'get)` argument makes it the singleton
/// `'get`), under which every arm for another member would read as unreachable; each callee is audited on its
/// own spec pass instead, so nothing is lost by skipping it here.
[[nodiscard]] AlVal xan_vc_eval_case_brs(auto cls, auto sbrs, auto env, auto genv, auto exp_k, auto acc) {
  if (al_is_null(sbrs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(sbrs);
    if (al_truthy(xan_values_kind_p(al_at_c<1>(b)))) {
      return al_cons(nullptr, "Multi-value (values ...) cannot be used as case scrutinee");
    } else {
      return xan_let_ok(
        (_ex(al_if((xan_ge_idepth(genv) == int64_t{0}), [&]() { return xan_t12_case_symset_check(cls, al_at_c<1>(b)); }, [&]() { return al_cons(true, nullptr); })))(r(
          xan_vc_eval_case_clauses(
            cls,
            al_at_c<0>(b),
            al_at_c<1>(b),
            env,
            al_list(al_at_c<2>(b)),
            genv,
            exp_k,
            nullptr
          )
        )),
        xan_vc_eval_case_brs(cls, al_tail(sbrs), env, genv, exp_k, xan_rev_append(r, acc))
      );
    }
  }
}

/// Dispatch symbolic match evaluation across every branch returned by evaluating the scrutinee.
[[nodiscard]] AlVal xan_vc_eval_match_brs(auto cls, auto sbrs, auto env, auto genv, auto exp_k, auto acc) {
  if (al_is_null(sbrs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(sbrs);
    if (al_truthy(xan_values_kind_p(al_at_c<1>(b)))) {
      return al_cons(nullptr, "Multi-value (values ...) cannot be used as match scrutinee");
    } else {
      return xan_let_ok(
        (r(
          xan_vc_eval_match_clauses(
            cls,
            al_at_c<0>(b),
            al_at_c<1>(b),
            env,
            al_list(al_at_c<2>(b)),
            AlMap{},
            genv,
            exp_k,
            nullptr
          )
        ))(),
        xan_vc_eval_match_brs(cls, al_tail(sbrs), env, genv, exp_k, xan_rev_append(r, acc))
      );
    }
  }
}

/// Symbolically evaluate (cons h t), supporting typed `(pair A B)` construction as well as proper lists with vlen(cons) = vlen(t) + 1.
[[nodiscard]] AlVal xan_vc_eval_cons_brs(auto brs, auto exp_k, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(brs);
    const auto hid = al_nth(int64_t{0}, al_at_c<0>(b));
    const auto tid = al_nth(int64_t{1}, al_at_c<0>(b));
    const auto hk = al_nth(int64_t{0}, al_at_c<1>(b));
    const auto tk = al_nth(int64_t{1}, al_at_c<1>(b));
    const auto st = al_at_c<2>(b);
    if (al_is_pair(exp_k) && al_eq(al_head(exp_k), al_sym("pair"))) {
      const auto ak = al_head(al_tail(exp_k));
      const auto bk = al_tail(al_tail(exp_k));
      if (!(al_truthy(xan_kind_compat_p(xan_strip_utd(hk), ak)))) {
        return al_cons(nullptr, al_cat("cons pair car type mismatch: expected ", al_str(ak), ", got ", al_str(hk)));
      } else if (!(al_truthy(xan_kind_compat_p(xan_strip_utd(tk), bk)))) {
        return al_cons(nullptr, al_cat("cons pair cdr type mismatch: expected ", al_str(bk), ", got ", al_str(tk)));
      } else {
        return xan_let_ok(
          (s0(
            [&]() -> AlVal {
              if (al_eq(hk, al_sym("int")) &&
                (al_eq(ak, al_sym("int")) || al_truthy(xan_kind_opt_or_union_has_int_p(ak)))) {
                return xan_vc_prove_range(st, hid, xan_fx_min(), xan_fx_max(), "cons pair car i64 fix61");
              } else {
                return al_cons(true, st);
              }
            }()
          ))(s1(
            [&]() -> AlVal {
              if (al_eq(tk, al_sym("int")) &&
                (al_eq(bk, al_sym("int")) || al_truthy(xan_kind_opt_or_union_has_int_p(bk)))) {
                return xan_vc_prove_range(s0, tid, xan_fx_min(), xan_fx_max(), "cons pair cdr i64 fix61");
              } else {
                return al_cons(true, s0);
              }
            }()
          )),
          [&]() -> AlVal {
            const auto ar = xan_st_app(s1, "cons", al_sym("cons"), al_list(hid, tid), exp_k);
            return xan_vc_eval_cons_brs(
              al_tail(brs),
              exp_k,
              al_cons(std::vector<AlVal>{al_head(ar), exp_k, al_tail(ar)}, acc)
            );
          }()
        );
      }
    } else if (!al_truthy(xan_list_kind_p(tk))) {
      return xan_err_cat("cons tail must be a list in verified function, got ", al_str(tk));
    } else if (al_is_pair(tk) &&
      al_eq(al_head(tk), al_sym("list")) &&
      (!(al_truthy(xan_kind_compat_p(xan_strip_utd(hk), al_tail(tk)))))) {
      return al_cons(nullptr, al_cat("cons element type mismatch: expected ", al_str(al_tail(tk)), ", got ", al_str(hk)));
    } else {
      const auto lk = [&]() -> AlVal {
        if (al_eq(tk, al_sym("empty-list"))) {
          return al_cons(al_sym("list"), xan_strip_utd(hk));
        } else if (al_eq(tk, al_sym("list"))) {
          return al_sym("list");
        } else {
          return tk;
        }
      }();
      return xan_let_ok(
        (s0(
          [&]() -> AlVal {
            if (al_is_pair(lk) &&
              al_eq(al_head(lk), al_sym("list")) &&
              (al_eq(al_tail(lk), al_sym("int")) ||
                al_truthy(xan_kind_opt_or_union_has_int_p(al_tail(lk)))) &&
              al_eq(hk, al_sym("int"))) {
              return xan_vc_prove_range(st, hid, xan_fx_min(), xan_fx_max(), "cons i64 element fix61");
            } else {
              return al_cons(true, st);
            }
          }()
        ))(),
        [&]() -> AlVal {
          const auto ar = xan_st_app(s0, "cons", al_sym("cons"), al_list(hid, tid), lk);
          const auto cid = al_head(ar);
          const auto l1 = xan_st_vlen(al_tail(ar), tid);
          const auto l2 = xan_st_vlen(al_tail(l1), cid);
          const auto s3 = xan_st_add_eq_int(
            al_tail(l2),
            xan_lin_sub(
              xan_lin_var(al_head(l2)),
              xan_lin_add(xan_lin_var(al_head(l1)), xan_lin_const(int64_t{1}))
            )
          );
          return xan_vc_eval_cons_brs(al_tail(brs), exp_k, al_cons(std::vector<AlVal>{cid, lk, s3}, acc));
        }()
      );
    }
  }
}

/// Does the compiler emit a runtime check for a declared struct/ADT field type (on the generated accessor's return, the
/// constructor's parameter and the updater's new value)? Mirrors `xa-norm-type-in`: only a type parameter of the
/// declaration, `any`/`val`, `bool` and their `(? T)` forms erase to an unchecked code; every other field type is checked,
/// in generic declarations too (a concrete `i64`, `str`, `(list a)`, `(? i64)` or `(tuple ...)` field of `(G a)`).
[[nodiscard]] AlVal xan_field_type_guarded_p(auto ty0, auto tps) {
  const auto ty = xan_t12_fty_base(ty0);
  if (al_is_sym(ty)) {
    const auto s = al_string_downcase(al_str(ty));
    return (!((!(al_is_null(al_member(ty, tps)))) ||
      al_equal(s, "any") ||
      al_equal(s, "val") ||
      al_equal(s, "t") ||
      al_equal(s, "nil") ||
      al_equal(s, "bool") ||
      al_equal(s, "boolean")));
  } else if (al_is_pair(ty) &&
    al_truthy(xan_proper_list_p(ty)) &&
    al_is_sym(al_head(ty)) &&
    (xan_proper_list_len(ty) == int64_t{2}) &&
    al_equal(al_string_downcase(al_str(al_head(ty))), "?")) {
    return xan_field_type_guarded_p(al_head(al_tail(ty)), tps);
  } else {
    return true;
  }
}

/// Per-field runtime-guard flags (`xan-field-type-guarded-p`) of a struct's or ADT variant's `(name . type)` field specs,
/// used for constructor/updater range assumptions, contract fail-closed checks and accessor trap events.
[[nodiscard]] AlVal xan_field_guards(auto fspecs, auto tps, auto acc) {
  if (al_is_null(fspecs)) {
    return al_reverse(acc);
  } else {
    return xan_field_guards(
      al_tail(fspecs),
      tps,
      al_cons(xan_field_type_guarded_p(al_tail(al_head(fspecs)), tps), acc)
    );
  }
}

/// ADT constructor call (C a1 ... ak)
[[nodiscard]] AlVal xan_vc_eval_adt_ctor(auto cname, auto brs, auto genv, auto exp_k, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(brs);
    const auto aids = al_at_c<0>(b);
    const auto aks = al_at_c<1>(b);
    const auto st = al_at_c<2>(b);
    const auto vrec = al_get(xan_ge_vmap(genv), cname);
    const auto dname = al_at_c<0>(vrec);
    const auto fspecs = al_at_c<2>(vrec);
    const auto drec = al_get(xan_ge_dmap(genv), dname);
    const auto tps = al_at_c<0>(drec);
    if (al_truthy(xan_type_mentions_future_p(dname, xan_ge_smap(genv), xan_ge_dmap(genv), AlMap{}))) {
      return al_cons(nullptr, al_cat("Verification error: ADT '", al_str(dname), "' contains future/(future T) and fails closed in pure verification"));
    } else if (!(xan_proper_list_len(aids) == xan_proper_list_len(fspecs))) {
      return xan_err_cat("Arity mismatch in ADT constructor ", al_str(cname));
    } else {
      const auto tp_set = xan_mod_bind_syms(tps, AlMap{});
      const auto init_bind = [&]() -> AlVal {
        if (al_is_pair(exp_k) &&
          al_eq(al_head(exp_k), al_sym("data")) &&
          al_eq(al_head(al_tail(exp_k)), dname)) {
          return xan_bind_tparams(tps, al_tail(al_tail(exp_k)), AlMap{});
        } else {
          return AlMap{};
        }
      }();
      const auto ftys = xan_extract_field_types(fspecs, nullptr);
      const auto ur = xan_unify_list(ftys, aks, tp_set, init_bind);
      if (al_is_null(al_head(ur))) {
        return xan_err_cat("Type mismatch in ADT constructor ", al_str(cname));
      } else {
        const auto tr = xan_resolve_tp_args(tps, al_tail(ur), nullptr);
        if (al_is_null(al_head(tr))) {
          return xan_err_cat("Cannot infer type parameters for ADT constructor ", al_str(cname));
        } else {
          const auto targs = al_tail(tr);
          const auto tp_bind = xan_bind_tparams(tps, targs, AlMap{});
          const auto fkr = xan_vc_field_kinds(fspecs, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind, nullptr);
          if (al_is_null(al_head(fkr)) ||
            al_is_null(al_head(xan_vc_check_arg_kinds(aks, al_tail(fkr), cname)))) {
            return xan_err_cat("Field type mismatch in ADT constructor ", al_str(cname));
          } else {
            const auto rk = al_cons(al_sym("data"), al_cons(dname, targs));
            const auto gs = xan_field_guards(fspecs, tps, nullptr);
            const auto ar = xan_st_app(st, al_cat("ctor:", al_str(cname)), al_cons(al_sym("ctor"), cname), aids, rk);
            const auto cid = al_head(ar);
            return xan_let_ok(
              (_ul(
                xan_t14_utd_inv_args(
                  aks,
                  aids,
                  st,
                  al_tail(fkr),
                  xan_ge_smap(genv),
                  xan_ge_dmap(genv),
                  al_cat("constructor ", al_str(cname))
                )
              ))(cchk(al_if(al_eq(xan_st_mode(st), al_sym("off")), [&]() { return xan_vc_contract_guard_check(aks, al_tail(fkr), gs, cname); }, [&]() { return al_cons(true, nullptr); })), se(al_if(al_truthy(xan_any_utd_p(aks)), [&]() { return xan_st_event(al_tail(ar), al_sym("ctor"), al_list(cid)); }, [&]() { return al_cons(true, al_tail(ar)); })), brng(
                xan_vc_guard_int_args(
                  aids,
                  aks,
                  al_tail(fkr),
                  gs,
                  xan_fx_min(),
                  xan_fx_max(),
                  xan_t12_add_utd_facts(xan_st_add_int_facts(se, aids, aks), aids, aks),
                  al_cat("ADT ", al_str(cname), " i64 field fix61")
                )
              ), finv(xan_t12_prove_field_invs_in(fspecs, tp_bind, aids, aks, brng, genv, al_str(cname)))),
              [&]() -> AlVal {
                const auto sr = xan_st_sizeof(finv, cid);
                const auto s2 = xan_vc_add_adt_sizeof_eq(
                  al_head(sr),
                  aids,
                  xan_list_map(
                    [=](auto k) -> AlVal {
                      return xan_strip_utd(k);
                    },
                    aks
                  ),
                  al_tail(sr)
                );
                return xan_vc_eval_adt_ctor(
                  cname,
                  al_tail(brs),
                  genv,
                  exp_k,
                  al_cons(std::vector<AlVal>{cid, rk, s2}, acc)
                );
              }()
            );
          }
        }
      }
    }
  }
}

/// Struct ops: make-S, S-f, S-with-f
/// Populate the struct-op lookup map with accessor ('get) and updater ('with) descriptors for a struct's fields.
[[nodiscard]] AlVal xan_build_sopmap_fields(auto sn, auto sstr, auto srec, auto fields, auto idx, auto m) {
  if (al_is_null(fields)) {
    return m;
  } else {
    const auto f = al_head(fields);
    const auto fstr = al_string_downcase(al_str(al_head(f)));
    const auto m1 = al_put(m, al_sym(al_cat(sstr, "-", fstr)), std::vector<AlVal>{al_sym("get"), sn, srec, idx, al_tail(f)});
    const auto m2 = al_put(m1, al_sym(al_cat(sstr, "-with-", fstr)), std::vector<AlVal>{al_sym("with"), sn, srec, idx, al_tail(f)});
    return xan_build_sopmap_fields(sn, sstr, srec, al_tail(fields), al_fx_add(idx, int64_t{1}), m2);
  }
}

/// Map every symbol alias in a list to a shared descriptor value.
[[nodiscard]] AlVal xan_put_sym_list(auto syms, auto val, auto m) {
  if (al_is_null(syms)) {
    return m;
  } else {
    return xan_put_sym_list(al_tail(syms), val, al_put(m, al_head(syms), val));
  }
}

/// Build the complete struct-op lookup table mapping make-S, S-f, and S-with-f to their descriptors.
[[nodiscard]] AlVal xan_build_sopmap(auto snames, auto smap, auto m) {
  if (al_is_null(snames)) {
    return m;
  } else {
    const auto sn = al_head(snames);
    const auto sstr = al_string_downcase(al_str(sn));
    const auto srec = al_get(smap, sn);
    [[maybe_unused]] const auto _x_th_1 = m;
    [[maybe_unused]] const auto _x_th_2 = xan_put_sym_list(
      xan_struct_make_syms(sn),
      std::vector<AlVal>{al_sym("make"), sn, srec},
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xan_build_sopmap_fields(sn, sstr, srec, al_at_c<1>(srec), int64_t{0}, _x_th_2);
    return xan_build_sopmap(al_tail(snames), smap, _x_th_3);
  }
}

/// Return true if every field of a struct has integer kind 'int.
[[nodiscard]] AlVal xan_struct_fields_all_int_p(auto fspecs, auto smap, auto dmap) {
  if (al_is_null(fspecs)) {
    return true;
  } else if (al_eq(xan_type_kind(al_tail(al_head(fspecs)), smap, dmap, nullptr), al_sym("int"))) {
    return xan_struct_fields_all_int_p(al_tail(fspecs), smap, dmap);
  } else {
    return nullptr;
  }
}

/// Detect monomorphic 1..6-field all-i64 structs that the compiler stores as raw 64-bit integers instead of fix61.
[[nodiscard]] AlVal xan_struct_is_raw_i64_p(auto srec, auto smap, auto dmap) {
  const auto tps = al_at_c<0>(srec);
  const auto fspecs = al_at_c<1>(srec);
  const auto nf = xan_proper_list_len(fspecs);
  return al_and(
    al_is_null(tps),
    [&]() -> AlVal {
      return al_and(
        (nf >= int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            (nf <= int64_t{6}),
            [&]() -> AlVal {
              return xan_struct_fields_all_int_p(fspecs, smap, dmap);
            }
          );
        }
      );
    }
  );
}

/// Symbolically evaluate make-S, S-f, and S-with-f (lowering updaters to make-S), checking field types and int bounds.
[[nodiscard]] AlVal xan_vc_eval_struct_op(auto sinfo, auto brs, auto genv, auto exp_k, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(brs);
    const auto aids = al_at_c<0>(b);
    const auto aks = al_at_c<1>(b);
    const auto st = al_at_c<2>(b);
    const auto kind = al_at_c<0>(sinfo);
    const auto sn = al_at_c<1>(sinfo);
    const auto srec = al_at_c<2>(sinfo);
    const auto tps = al_at_c<0>(srec);
    const auto fspecs = al_at_c<1>(srec);
    const auto is_raw = al_and(
      (!(al_string_eq_at(al_string_downcase(al_str(sn)), int64_t{0}, xan_t15_rec_pfx()))),
      [&]() -> AlVal {
        return xan_struct_is_raw_i64_p(srec, xan_ge_smap(genv), xan_ge_dmap(genv));
      }
    );
    const auto int_lo = al_if(al_truthy(is_raw), [&]() { return xan_i64_raw_min(); }, [&]() { return xan_fx_min(); });
    const auto int_hi = al_if(al_truthy(is_raw), [&]() { return xan_i64_raw_max(); }, [&]() { return xan_fx_max(); });
    if (al_truthy(xan_type_mentions_future_p(sn, xan_ge_smap(genv), xan_ge_dmap(genv), AlMap{}))) {
      return al_cons(nullptr, al_cat("Verification error: struct '", al_str(sn), "' contains future/(future T) and fails closed in pure verification"));
    } else if (al_eq(kind, al_sym("make"))) {
      if (!(xan_proper_list_len(aids) == xan_proper_list_len(fspecs))) {
        return xan_err_cat("Arity mismatch in make-", al_str(sn));
      } else {
        const auto tp_set = xan_mod_bind_syms(tps, AlMap{});
        const auto init_bind = [&]() -> AlVal {
          if (al_is_pair(exp_k) &&
            al_eq(al_head(exp_k), al_sym("struct")) &&
            al_eq(al_head(al_tail(exp_k)), sn)) {
            return xan_bind_tparams(tps, al_tail(al_tail(exp_k)), AlMap{});
          } else {
            return AlMap{};
          }
        }();
        const auto ftys = xan_extract_field_types(fspecs, nullptr);
        const auto ur = xan_unify_list(ftys, aks, tp_set, init_bind);
        if (al_is_null(al_head(ur))) {
          return xan_err_cat("Type mismatch in make-", al_str(sn));
        } else {
          const auto tr = xan_resolve_tp_args(tps, al_tail(ur), nullptr);
          if (al_is_null(al_head(tr))) {
            return xan_err_cat("Cannot infer type params for make-", al_str(sn));
          } else {
            const auto targs = al_tail(tr);
            const auto tp_bind = xan_bind_tparams(tps, targs, AlMap{});
            const auto fkr = xan_vc_field_kinds(fspecs, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind, nullptr);
            if (al_is_null(al_head(fkr)) ||
              al_is_null(al_head(xan_vc_check_arg_kinds(aks, al_tail(fkr), sn)))) {
              return xan_err_cat("Field type mismatch in make-", al_str(sn));
            } else {
              const auto rk = al_cons(al_sym("struct"), al_cons(sn, targs));
              const auto gs = xan_field_guards(fspecs, tps, nullptr);
              const auto ar = xan_st_app(st, al_cat("smake:", al_str(sn)), al_cons(al_sym("smake"), sn), aids, rk);
              return xan_let_ok(
                (_ul(
                  xan_t14_utd_inv_args(
                    aks,
                    aids,
                    st,
                    al_tail(fkr),
                    xan_ge_smap(genv),
                    xan_ge_dmap(genv),
                    al_cat("make-", al_str(sn))
                  )
                ))(cchk(al_if(al_eq(xan_st_mode(st), al_sym("off")), [&]() { return xan_vc_contract_guard_check(aks, al_tail(fkr), gs, al_cat("make-", al_str(sn))); }, [&]() { return al_cons(true, nullptr); })), se(al_if(al_truthy(xan_any_utd_p(aks)), [&]() { return xan_st_event(al_tail(ar), al_sym("make"), al_list(al_head(ar))); }, [&]() { return al_cons(true, al_tail(ar)); })), brng(
                  xan_vc_guard_int_args(
                    aids,
                    aks,
                    al_tail(fkr),
                    gs,
                    int_lo,
                    int_hi,
                    xan_st_add_int_facts(se, aids, aks),
                    al_cat("make-", al_str(sn), (al_truthy(is_raw) ? " i64 raw64" : " i64 fix61"))
                  )
                ), finv(xan_t12_prove_field_invs(fspecs, aids, aks, brng, genv, al_cat("make-", al_str(sn))))),
                xan_vc_eval_struct_op(
                  sinfo,
                  al_tail(brs),
                  genv,
                  exp_k,
                  al_cons(std::vector<AlVal>{al_head(ar), rk, finv}, acc)
                )
              );
            }
          }
        }
      }
    } else if (al_eq(kind, al_sym("get"))) {
      if (!(xan_proper_list_len(aids) == int64_t{1})) {
        return xan_err_cat("Struct accessor expects 1 arg for ", al_str(sn));
      } else {
        const auto sk = xan_strip_utd(al_nth(int64_t{0}, aks));
        const auto sid = al_nth(int64_t{0}, aids);
        const auto fidx = al_at_c<3>(sinfo);
        const auto fty = al_at_c<4>(sinfo);
        if (!(al_is_pair(sk) && al_eq(al_head(sk), al_sym("struct")) && al_eq(al_head(al_tail(sk)), sn))) {
          return xan_err_cat("Struct accessor type mismatch for ", al_str(sn));
        } else {
          const auto tp_bind = xan_bind_tparams(tps, al_tail(al_tail(sk)), AlMap{});
          const auto fk = xan_type_kind(fty, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind);
          if (al_is_null(fk)) {
            return al_cons(nullptr, "Could not resolve struct field type");
          } else {
            const auto in_contract = al_eq(xan_st_mode(st), al_sym("off"));
            const auto checked = (al_is_null(tps) &&
              (!al_truthy(xan_bool_or_opt_bool_p(fk))) &&
              (!al_truthy(xan_opt_kind_p(fk))) &&
              (!al_truthy(xan_union_kind_p(fk))) &&
              (!al_truthy(xan_tuple_kind_p(fk))) &&
              (!(al_truthy(xan_utd_p(al_nth(int64_t{0}, aks))) &&
                al_truthy(xan_t12_kind_has_inv_p(fk, xan_ge_smap(genv), xan_ge_dmap(genv))))));
            const auto field_guarded = xan_field_type_guarded_p(fty, tps);
            const auto rk = al_if((al_truthy(checked) && (!al_truthy(in_contract))), [&]() { return fk; }, [&]() { return xan_utd_kind(fk); });
            const auto ar = xan_st_app(
              st,
              al_cat("sget:", al_str(sn), ":", al_str(fidx)),
              al_cons(al_sym("sget"), al_cons(sn, fidx)),
              al_list(sid),
              fk
            );
            const auto gid = al_head(ar);
            const auto s1 = al_tail(ar);
            const auto may_trap = al_or(
              xan_utd_p(al_nth(int64_t{0}, aks)),
              [&]() -> AlVal {
                return al_and(field_guarded, [&]() -> AlVal { return (!al_truthy(is_raw)); });
              }
            );
            return xan_let_ok(
              (s1e(
                [&]() -> AlVal {
                  if (al_truthy(may_trap)) {
                    return xan_st_event(
                      s1,
                      al_cons(al_sym("acc"), al_cat(al_str(sn), ":", al_str(fidx))),
                      al_list(sid)
                    );
                  } else {
                    return al_cons(true, s1);
                  }
                }()
              ))(),
              [&]() -> AlVal {
                const auto s1b = al_if((al_truthy(checked) && al_eq(fk, al_sym("int")) && (!al_truthy(in_contract))), [&]() { return xan_st_assume_range(s1e, gid, int_lo, int_hi); }, [&]() { return s1e; });
                const auto sd = al_get(al_at_c<1>(s1b), sid);
                const auto s2 = [&]() -> AlVal {
                  if (al_eq(al_at_c<0>(sd), al_sym("app")) &&
                    al_is_pair(al_at_c<1>(sd)) &&
                    al_eq(al_head(al_at_c<1>(sd)), al_sym("smake")) &&
                    al_eq(al_tail(al_at_c<1>(sd)), sn)) {
                    return xan_t18_link_opt_smake(s1b, gid, al_nth(fidx, al_at_c<2>(sd)), fk);
                  } else {
                    return s1b;
                  }
                }();
                return xan_let_ok(
                  (asts(
                    xan_t12_accessor_sts(
                      al_if(al_truthy(xan_utd_p(al_nth(int64_t{0}, aks))), [&]() { return nullptr; }, [&]() { return fty; }),
                      gid,
                      rk,
                      s2,
                      genv
                    )
                  ))(),
                  xan_vc_eval_struct_op(
                    sinfo,
                    al_tail(brs),
                    genv,
                    exp_k,
                    xan_rev_append(xan_vc_sts_to_brs(asts, gid, rk, nullptr), acc)
                  )
                );
              }()
            );
          }
        }
      }
    } else if (al_eq(kind, al_sym("with"))) {
      return xan_vc_eval_struct_with(
        sinfo,
        brs,
        genv,
        exp_k,
        acc,
        aids,
        aks,
        st,
        sn,
        tps,
        fspecs,
        is_raw,
        int_lo,
        int_hi
      );
    } else {
      return al_cons(nullptr, "Unknown struct op");
    }
  }
}

/// Symbolically evaluates one `S-with-f` updater branch for `xan-vc-eval-struct-op`, lowering it to `make-S` over the
/// projected fields so every accessor keeps working.
[[nodiscard]] AlVal xan_vc_eval_struct_with(auto sinfo, auto brs, auto genv, auto exp_k, auto acc, auto aids, auto aks, auto st, auto sn, auto tps, auto fspecs, auto is_raw, auto int_lo, auto int_hi) {
  if (!(xan_proper_list_len(aids) == int64_t{2})) {
    return xan_err_cat("Struct updater expects 2 args for ", al_str(sn));
  } else {
    const auto sk = xan_strip_utd(al_nth(int64_t{0}, aks));
    const auto sid = al_nth(int64_t{0}, aids);
    const auto vid = al_nth(int64_t{1}, aids);
    const auto vk = al_nth(int64_t{1}, aks);
    const auto fidx = al_at_c<3>(sinfo);
    const auto fty = al_at_c<4>(sinfo);
    if (!(al_is_pair(sk) && al_eq(al_head(sk), al_sym("struct")) && al_eq(al_head(al_tail(sk)), sn))) {
      return xan_err_cat("Struct updater type mismatch for ", al_str(sn));
    } else {
      const auto tp_bind = xan_bind_tparams(tps, al_tail(al_tail(sk)), AlMap{});
      const auto fk = xan_type_kind(fty, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind);
      const auto fg = xan_field_type_guarded_p(fty, tps);
      if (al_is_null(fk) || (!(al_truthy(xan_kind_guard_compat_p(vk, fk, true))))) {
        return xan_err_cat("Struct updater value type mismatch for ", al_str(sn));
      } else {
        return xan_let_ok(
          (_ul(
            xan_t14_utd_inv_args(
              al_list(vk),
              al_list(vid),
              st,
              al_list(fk),
              xan_ge_smap(genv),
              xan_ge_dmap(genv),
              al_cat(al_str(sn), "-with")
            )
          ))(cchk(
            [&]() -> AlVal {
              if (al_eq(xan_st_mode(st), al_sym("off"))) {
                return xan_vc_contract_guard_check(
                  al_list(al_nth(int64_t{0}, aks), vk),
                  al_list(sk, fk),
                  al_list(true, fg),
                  al_cat(al_string_downcase(al_str(sn)), "-with-", al_str(al_head(al_nth(fidx, fspecs))))
                );
              } else {
                return al_cons(true, nullptr);
              }
            }()
          ), se(
            [&]() -> AlVal {
              if (al_truthy(xan_utd_p(al_nth(int64_t{0}, aks))) || al_truthy(xan_utd_p(vk))) {
                return xan_st_event(
                  st,
                  al_cons(al_sym("with"), al_cat(al_str(sn), ":", al_str(fidx))),
                  al_list(sid, vid)
                );
              } else {
                return al_cons(true, st);
              }
            }()
          ), brng(
            xan_vc_guard_int_args(
              al_list(vid),
              al_list(vk),
              al_list(fk),
              al_list(fg),
              int_lo,
              int_hi,
              se,
              al_cat(al_str(sn), "-with i64", (al_truthy(is_raw) ? " raw64" : " fix61"))
            )
          ), finv(
            xan_t12_prove_field_invs(
              al_list(al_nth(fidx, fspecs)),
              al_list(vid),
              al_list(vk),
              brng,
              genv,
              al_cat(al_string_downcase(al_str(sn)), "-with-", al_str(al_head(al_nth(fidx, fspecs))))
            )
          ), fr(
            xan_vc_build_updated_fields(
              sn,
              fspecs,
              tp_bind,
              sid,
              fidx,
              vid,
              int64_t{0},
              finv,
              genv,
              nullptr
            )
          )),
          [&]() -> AlVal {
            const auto fids = al_head(fr);
            const auto s1 = al_tail(fr);
            const auto rk2 = al_if(al_truthy(xan_utd_p(al_nth(int64_t{0}, aks))), [&]() { return xan_utd_kind(sk); }, [&]() { return sk; });
            const auto ar = xan_st_app(s1, al_cat("smake:", al_str(sn)), al_cons(al_sym("smake"), sn), fids, sk);
            return xan_vc_eval_struct_op(
              sinfo,
              al_tail(brs),
              genv,
              exp_k,
              al_cons(std::vector<AlVal>{al_head(ar), rk2, al_tail(ar)}, acc)
            );
          }()
        );
      }
    }
  }
}

/// Build the field-ID vector for S-with-f(s, v) by projecting unchanged fields via sget and substituting v at fidx.
[[nodiscard]] AlVal xan_vc_build_updated_fields(auto sn, auto fspecs, auto tp_bind, auto sid, auto fidx, auto vid, auto cur, auto st, auto genv, auto acc) {
  if (al_is_null(fspecs)) {
    return al_cons(true, al_cons(al_reverse(acc), st));
  } else if (cur == fidx) {
    return xan_vc_build_updated_fields(
      sn,
      al_tail(fspecs),
      tp_bind,
      sid,
      fidx,
      vid,
      al_fx_add(cur, int64_t{1}),
      st,
      genv,
      al_cons(vid, acc)
    );
  } else {
    const auto fk = xan_type_kind(al_tail(al_head(fspecs)), xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind);
    if (al_is_null(fk)) {
      return al_cons(nullptr, "Could not resolve struct field type");
    } else {
      const auto ar = xan_st_app(
        st,
        al_cat("sget:", al_str(sn), ":", al_str(cur)),
        al_cons(al_sym("sget"), al_cons(sn, cur)),
        al_list(sid),
        fk
      );
      return xan_vc_build_updated_fields(
        sn,
        al_tail(fspecs),
        tp_bind,
        sid,
        fidx,
        vid,
        al_fx_add(cur, int64_t{1}),
        al_tail(ar),
        genv,
        al_cons(al_head(ar), acc)
      );
    }
  }
}

/// Instantiate a monomorphic or polymorphic function signature against call-site argument and expected return kinds.
[[nodiscard]] AlVal xan_vc_inst_fn_sig(auto sig, auto aks, auto exp_k, auto smap, auto dmap, auto fname) {
  const auto fn_tps = al_at_c<8>(sig);
  if (al_is_null(fn_tps)) {
    return al_cons(true, std::vector<AlVal>{al_at_c<1>(sig), al_at_c<2>(sig), nullptr});
  } else {
    const auto ptypes = al_at_c<9>(sig);
    const auto ret_ty = al_at_c<10>(sig);
    const auto tp_set = xan_mod_bind_syms(fn_tps, AlMap{});
    const auto ur0 = xan_unify_list(ptypes, aks, tp_set, AlMap{});
    if (al_is_null(al_head(ur0))) {
      return xan_err_cat("Type mismatch in polymorphic call to ", al_str(fname));
    } else {
      const auto ur1 = al_if((!al_is_null(exp_k)), [&]() { return xan_unify_one(ret_ty, exp_k, tp_set, al_tail(ur0)); }, [&]() { return ur0; });
      if (al_is_null(al_head(ur1))) {
        return xan_err_cat("Return type mismatch in polymorphic call to ", al_str(fname));
      } else {
        const auto tr = xan_resolve_tp_args(
          fn_tps,
          xan_t12_bind_length_tps(ptypes, ret_ty, fn_tps, al_tail(ur1)),
          nullptr
        );
        if (al_is_null(al_head(tr))) {
          return xan_err_cat("Cannot infer type parameters in call to ", al_str(fname));
        } else if (al_truthy(xan_t12_kinds_have_ref_p(al_tail(tr)))) {
          return xan_err_cat(
            "Cannot instantiate polymorphic function with refined type argument: ",
            al_str(fname)
          );
        } else {
          const auto tp_bind = xan_bind_tparams(fn_tps, al_tail(tr), AlMap{});
          const auto pkr = xan_typed_param_kinds_in(ptypes, smap, dmap, tp_bind, nullptr);
          const auto rk = xan_type_kind(ret_ty, smap, dmap, tp_bind);
          if (al_is_null(al_head(pkr)) || al_is_null(rk)) {
            return xan_err_cat("Could not instantiate polymorphic signature of ", al_str(fname));
          } else {
            return al_cons(true, std::vector<AlVal>{al_tail(pkr), rk, tp_bind});
          }
        }
      }
    }
  }
}

/// Contracts never run, so a call inside a requires/ensures/decreases/law predicate must not lean on its parameter guards:
/// an unvalidated argument for a runtime-guarded (non-bool, non-any) parameter fails closed instead of being assumed.
[[nodiscard]] AlVal xan_vc_contract_guard_check(auto aks, auto pkinds, auto gs, auto fname) {
  if (al_is_null(aks) || al_is_null(pkinds) || al_is_null(gs)) {
    return al_cons(true, nullptr);
  } else if (al_truthy(al_head(gs)) &&
    al_truthy(xan_utd_p(al_head(aks))) &&
    (!(al_eq(al_head(pkinds), al_sym("any")))) &&
    (!al_truthy(xan_bool_or_opt_bool_p(al_head(pkinds))))) {
    return al_cons(nullptr, al_cat("Contract calls ", al_str(fname), " with an unvalidated argument for a runtime-guarded parameter; ", "contracts never run that guard, so the call is unmodeled (validate the value first)"));
  } else {
    return xan_vc_contract_guard_check(al_tail(aks), al_tail(pkinds), al_tail(gs), fname);
  }
}

/// User Function Call Evaluator (Preconditions, Termination, IH / Non-Rec Inlining)
[[nodiscard]] AlVal xan_vc_eval_fn_call(auto fname, auto brs, auto genv, auto exp_k, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(brs);
    const auto aids = al_at_c<0>(b);
    const auto aks = al_at_c<1>(b);
    const auto st0 = al_at_c<2>(b);
    const auto sig = al_get(xan_ge_tsigs(genv), fname);
    const auto pnames = al_at_c<0>(sig);
    const auto formal_ret_k = al_at_c<2>(sig);
    const auto reqs = al_at_c<3>(sig);
    const auto ens = al_at_c<4>(sig);
    const auto decs = al_at_c<5>(sig);
    const auto is_rec = al_at_c<6>(sig);
    return xan_let_ok(
      (inst(xan_vc_inst_fn_sig(sig, aks, exp_k, xan_ge_smap(genv), xan_ge_dmap(genv), fname)))(),
      [&]() -> AlVal {
        const auto pkinds = al_at_c<0>(inst);
        const auto raw_ret_k = al_at_c<1>(inst);
        const auto ret_k = xan_unwrap_single_val(raw_ret_k);
        const auto inst_tp_bind = al_at_c<2>(inst);
        const auto g_call = [&]() -> AlVal {
          if (al_has(xan_ge_fnmap(genv), fname)) {
            const auto dc = al_get(xan_ge_fnmap(genv), fname);
            const auto otctx = xan_ge_tctx(genv);
            const auto ntctx = std::vector<AlVal>{
              al_at_c<0>(otctx),
              al_at_c<1>(otctx),
              inst_tp_bind,
              xan_mod_bind_syms(al_at_c<10>(dc), AlMap{}),
              xan_mod_bind_syms(al_at_c<11>(dc), AlMap{}),
            };
            return xan_ge_with_inline(genv, xan_ge_idepth(genv), ntctx);
          } else {
            return xan_ge_with_scope(genv, xan_ge_idepth(genv), inst_tp_bind);
          }
        }();
        const auto gs = xan_sig_param_guards(sig);
        const auto ret_guarded = ((!al_truthy(xan_sig_ret_bare_tparam_p(sig))) &&
          (!al_truthy(xan_values_kind_p(formal_ret_k))));
        const auto res_k = xan_unwrap_single_val(xan_mark_poly_ret_kind(al_at_c<10>(sig), raw_ret_k, al_at_c<8>(sig)));
        const auto in_contract = al_eq(xan_st_mode(st0), al_sym("off"));
        const auto bool_nt_id = (al_has(xan_ge_fnmap(genv), fname) &&
          xan_vc_bool_nt_id_body_p(al_at_c<9>(al_get(xan_ge_fnmap(genv), fname))));
        const auto out_k = [&]() -> AlVal {
          if ((al_truthy(in_contract) && (!al_truthy(xan_values_kind_p(res_k)))) ||
            (al_truthy(bool_nt_id) && (!al_truthy(xan_values_kind_p(res_k))))) {
            return xan_utd_kind(res_k);
          } else {
            return res_k;
          }
        }();
        return xan_let_ok(
          (c_ar(xan_t18_check_container_args(aids, aks, pkinds, st0, g_call, fname, nullptr)))(),
          [&]() -> AlVal {
            const auto st0_2 = al_head(c_ar);
            const auto aks_2 = al_tail(c_ar);
            return xan_let_ok(
              (tchk(xan_vc_check_arg_kinds(aks_2, pkinds, fname)))(_ul(
                xan_t14_utd_inv_args(
                  aks_2,
                  aids,
                  st0_2,
                  pkinds,
                  xan_ge_smap(genv),
                  xan_ge_dmap(genv),
                  al_cat("call to ", al_str(fname))
                )
              ), cchk(al_if(al_truthy(in_contract), [&]() { return xan_vc_contract_guard_check(aks_2, pkinds, xan_sig_param_guarded_p(sig), fname); }, [&]() { return al_cons(true, nullptr); })), st_a0(
                xan_vc_guard_int_args(
                  aids,
                  aks_2,
                  pkinds,
                  gs,
                  xan_fx_min(),
                  xan_fx_max(),
                  st0_2,
                  al_cat("call to ", al_str(fname), " i64 arg fix61")
                )
              ), st_a(al_if(al_is_null(inst_tp_bind), [&]() { return al_cons(true, st_a0); }, [&]() { return xan_t12_prove_symset_args(aids, aks_2, pkinds, st_a0, g_call, fname); }))),
              [&]() -> AlVal {
                const auto cenv = xan_vc_bind_call_env(pnames, aids, aks_2, pkinds, gs, AlMap{});
                return xan_let_ok(
                  (st1r(
                    xan_vc_prove_preds_on_st(
                      reqs,
                      cenv,
                      xan_st_ev_off(st_a),
                      g_call,
                      al_cat("requires of ", al_str(fname))
                    )
                  ))(),
                  [&]() -> AlVal {
                    const auto st1 = xan_st_ev_restore(st1r, st_a);
                    if (al_eq(fname, xan_ge_cur_fn(genv))) {
                      return xan_let_ok(
                        (s3r(
                          [&]() -> AlVal {
                            if (!al_is_null(xan_ge_cur_decs(genv))) {
                              return xan_let_ok(
                                (mr(xan_vc_eval_measures(decs, cenv, xan_st_ev_off(st1), g_call, nullptr)))(),
                                [&]() -> AlVal {
                                  const auto arg_decs = al_head(mr);
                                  const auto s2 = al_tail(mr);
                                  return xan_let_ok(
                                    (nn1(xan_vc_prove_all_nonneg(xan_ge_cur_decs(genv), s2, "decreases current")))(nn2(xan_vc_prove_all_nonneg(arg_decs, nn1, "decreases recursive"))),
                                    xan_vc_prove_lex_dec(xan_ge_cur_decs(genv), arg_decs, nn2)
                                  );
                                }()
                              );
                            } else {
                              return xan_vc_prove_adt_dec(xan_ge_cur_adts(genv), aids, st1);
                            }
                          }()
                        ))(),
                        [&]() -> AlVal {
                          const auto s3 = xan_st_ev_restore(s3r, st1);
                          const auto ar = xan_st_app(s3, al_cat("fn:", al_str(fname)), al_cons(al_sym("fn"), fname), aids, ret_k);
                          const auto rid = al_head(ar);
                          return xan_let_ok(
                            (s4e(xan_st_event(al_tail(ar), al_cons(al_sym("call"), al_str(fname)), aids)))(),
                            [&]() -> AlVal {
                              const auto s4 = [&]() -> AlVal {
                                if (al_truthy(in_contract)) {
                                  return s4e;
                                } else if (al_eq(xan_unwrap_single_val(formal_ret_k), al_sym("int"))) {
                                  return xan_st_assume_range(s4e, rid, xan_fx_min(), xan_fx_max());
                                } else if (al_truthy(ret_guarded) && al_truthy(xan_tuple_kind_p(res_k))) {
                                  return xan_st_assume_tuple_len(s4e, rid, res_k);
                                } else {
                                  return s4e;
                                }
                              }();
                              const auto ih_env = al_put(cenv, al_sym("result"), al_cons(rid, res_k));
                              return xan_let_ok(
                                (ihr(
                                  xan_vc_assume_preds(
                                    al_if(al_truthy(in_contract), [&]() { return nullptr; }, [&]() { return ens; }),
                                    ih_env,
                                    al_list(xan_st_ev_off(s4)),
                                    g_call
                                  )
                                ))(),
                                xan_vc_eval_fn_call(
                                  fname,
                                  al_tail(brs),
                                  genv,
                                  exp_k,
                                  xan_rev_append(
                                    xan_vc_sts_to_brs(xan_st_ev_restore_list(ihr, s4, nullptr), rid, out_k, nullptr),
                                    acc
                                  )
                                )
                              );
                            }()
                          );
                        }()
                      );
                    } else if ((!al_truthy(is_rec)) &&
                      (xan_ge_idepth(genv) < int64_t{4}) &&
                      al_has(xan_ge_fnmap(genv), fname)) {
                      const auto d = al_get(xan_ge_fnmap(genv), fname);
                      const auto genv_in = xan_ge_with_inline(
                        g_call,
                        al_fx_add(xan_ge_idepth(genv), int64_t{1}),
                        xan_ge_tctx(g_call)
                      );
                      return xan_let_ok(
                        (ir(xan_vc_eval_progn(al_at_c<9>(d), cenv, st1, genv_in, ret_k)))(gr(xan_vc_guard_ret_brs(ir, ret_k, ret_guarded, nullptr))),
                        xan_vc_eval_fn_call(fname, al_tail(brs), genv, exp_k, xan_rev_append(gr, acc))
                      );
                    } else {
                      const auto ar = xan_st_app(st1, al_cat("fn:", al_str(fname)), al_cons(al_sym("fn"), fname), aids, ret_k);
                      const auto rid = al_head(ar);
                      return xan_let_ok(
                        (s2e(xan_st_event(al_tail(ar), al_cons(al_sym("call"), al_str(fname)), aids)))(),
                        [&]() -> AlVal {
                          const auto s2 = [&]() -> AlVal {
                            if (al_truthy(in_contract)) {
                              return s2e;
                            } else if (al_eq(xan_unwrap_single_val(formal_ret_k), al_sym("int"))) {
                              return xan_st_assume_range(s2e, rid, xan_fx_min(), xan_fx_max());
                            } else if (al_truthy(ret_guarded) && al_truthy(xan_tuple_kind_p(res_k))) {
                              return xan_st_assume_tuple_len(s2e, rid, res_k);
                            } else {
                              return s2e;
                            }
                          }();
                          const auto e_env = al_put(cenv, al_sym("result"), al_cons(rid, res_k));
                          return xan_let_ok(
                            (er(
                              xan_vc_assume_preds(
                                al_if(al_truthy(in_contract), [&]() { return nullptr; }, [&]() { return ens; }),
                                e_env,
                                al_list(xan_st_ev_off(s2)),
                                g_call
                              )
                            ))(),
                            xan_vc_eval_fn_call(
                              fname,
                              al_tail(brs),
                              genv,
                              exp_k,
                              xan_rev_append(
                                xan_vc_sts_to_brs(xan_st_ev_restore_list(er, s2, nullptr), rid, out_k, nullptr),
                                acc
                              )
                            )
                          );
                        }()
                      );
                    }
                  }()
                );
              }()
            );
          }()
        );
      }()
    );
  }
}

/// Allocate fresh symbolic variables for a function's or lambda's parameters with per-param runtime-guard flags;
/// unguarded (bare lambda) and bool/(? bool) parameters are bound as unvalidated (utd) without fix61/tuple assumptions.
[[nodiscard]] AlVal xan_vc_alloc_params_g(auto pnames, auto pkinds, auto pguards, auto idx, auto st, auto env, auto pids, auto adt_ps, auto bound_i64_p) {
  if (al_is_null(pnames)) {
    return std::vector<AlVal>{st, env, al_reverse(pids), al_reverse(adt_ps)};
  } else {
    const auto pn = al_head(pnames);
    const auto pk = al_head(pkinds);
    const auto pg = al_if(al_is_pair(pguards), [&]() { return al_head(pguards); }, [&]() { return true; });
    const auto next_pgs = al_if(al_is_pair(pguards), [&]() { return al_tail(pguards); }, [&]() { return nullptr; });
    const auto ar = xan_st_alloc_fresh(
      st,
      std::vector<AlVal>{al_sym("var"), al_str(pn), xan_t12_term_kind_view(xan_strip_utd(pk))}
    );
    const auto vid = al_head(ar);
    const auto s1 = [&]() -> AlVal {
      if (al_truthy(pg) && al_truthy(bound_i64_p) && al_eq(pk, al_sym("int"))) {
        return xan_st_assume_range(al_tail(ar), vid, xan_fx_min(), xan_fx_max());
      } else if (al_truthy(pg) && al_truthy(xan_tuple_kind_p(pk))) {
        return xan_st_assume_tuple_len(al_tail(ar), vid, pk);
      } else {
        return al_tail(ar);
      }
    }();
    const auto bk = [&]() -> AlVal {
      if (!al_truthy(pg)) {
        return xan_utd_kind(pk);
      } else if (al_truthy(xan_bool_or_opt_bool_p(pk)) || al_truthy(xan_kind_has_any_p(pk))) {
        return xan_utd_kind(pk);
      } else {
        return pk;
      }
    }();
    const auto nadt = al_if((al_truthy(pg) && al_is_pair(pk) && al_eq(al_head(pk), al_sym("data"))), [&]() { return al_cons(al_cons(idx, vid), adt_ps); }, [&]() { return adt_ps; });
    return xan_vc_alloc_params_g(
      al_tail(pnames),
      al_tail(pkinds),
      next_pgs,
      al_fx_add(idx, int64_t{1}),
      s1,
      al_put(env, pn, al_cons(vid, bk)),
      al_cons(vid, pids),
      nadt,
      bound_i64_p
    );
  }
}

/// Allocate fresh symbolic variables for a function's parameters, assuming fix61 bounds on i64 and exact vlen on tuples;
/// `bool` and `(? bool)` parameters are never canonicalized at entry, so they are bound as unvalidated (V-04/H2).
[[nodiscard]] AlVal xan_vc_alloc_params(auto pnames, auto pkinds, auto idx, auto st, auto env, auto pids, auto adt_ps, auto bound_i64_p) {
  return xan_vc_alloc_params_g(pnames, pkinds, nullptr, idx, st, env, pids, adt_ps, bound_i64_p);
}

/// Discharge return compatibility and fix61 bounds across all slots of a multi-value (values T1 ... TN) return.
/// Only guarded lambda `-> (values ...)` may promote `(utd . int)` via its runtime slot guard (a logged or justified 'fix
/// trap event; any other checked slot's guard on an unvalidated value is a trap event too); unguarded
/// `def -> (values ...)` rejects unvalidated slots.
[[nodiscard]] AlVal xan_vc_check_values_ret_ranges(auto aids, auto aks, auto rks, auto guarded_ret_p, auto st, auto nm) {
  if (al_is_null(aids) && al_is_null(rks)) {
    return al_cons(true, st);
  } else if (al_is_null(aids) || al_is_null(rks)) {
    return al_cons(nullptr, al_cat("Return values arity mismatch in ", nm));
  } else {
    const auto aid = al_head(aids);
    const auto ak = al_head(aks);
    const auto rk = al_head(rks);
    if (!(al_truthy(xan_kind_guard_compat_p(ak, rk, nullptr)))) {
      return al_cons(nullptr, al_cat("Return values slot type mismatch in ", nm, ": expected ", al_str(rk), ", got ", al_str(ak)));
    } else if (al_truthy(xan_kind_opt_or_union_has_int_p(rk)) && al_truthy(xan_utd_p(ak))) {
      return al_cons(nullptr, al_cat("Unvalidated value cannot be returned as ", al_str(rk), " in ", nm));
    } else if (al_is_null(guarded_ret_p) && al_truthy(xan_utd_p(ak))) {
      return al_cons(nullptr, al_cat("Unvalidated value cannot be returned in unguarded (values ...) slot in ", nm));
    } else {
      return xan_let_ok(
        (s1(
          [&]() -> AlVal {
            if (al_truthy(guarded_ret_p) && al_eq(rk, al_sym("int")) && al_truthy(xan_utd_p(ak))) {
              return xan_let_ok(
                (se(xan_st_event(st, al_sym("fix"), al_list(aid))))(),
                al_cons(true, xan_st_assume_range(se, aid, xan_fx_min(), xan_fx_max()))
              );
            } else if (al_truthy(guarded_ret_p) &&
              al_truthy(xan_utd_p(ak)) &&
              (!(al_eq(rk, al_sym("any")))) &&
              (!al_truthy(xan_bool_or_opt_bool_p(rk)))) {
              return xan_st_event(st, xan_ev_guard_kind(rk), al_list(aid));
            } else if (al_eq(ak, al_sym("int")) &&
              (al_eq(rk, al_sym("int")) || al_truthy(xan_kind_opt_or_union_has_int_p(rk)))) {
              return xan_vc_prove_range(
                st,
                aid,
                xan_fx_min(),
                xan_fx_max(),
                al_cat("return values i64 fix61 in ", nm)
              );
            } else {
              return al_cons(true, st);
            }
          }()
        ))(),
        xan_vc_check_values_ret_ranges(
          al_tail(aids),
          al_tail(aks),
          al_tail(rks),
          guarded_ret_p,
          s1,
          nm
        )
      );
    }
  }
}

/// Check return type, fix61 return bounds and ensures on every exit branch; rejects ensures on multi-value returns.
[[nodiscard]] AlVal xan_vc_check_ensures_on_brs(auto brs, auto ret_k, auto ens, auto base_env, auto genv, auto nm, auto allow_bool_id, auto vc_acc, auto cert_acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_cons(vc_acc, cert_acc));
  } else {
    const auto b = al_head(brs);
    const auto rid = al_at_c<0>(b);
    const auto rk = al_at_c<1>(b);
    const auto st = al_at_c<2>(b);
    const auto eff_ret = xan_unwrap_single_val(ret_k);
    const auto guarded_ret_p = (!al_truthy(xan_values_kind_p(ret_k)));
    return xan_let_ok(
      (c_rr(xan_t18_check_container_ret(rid, rk, ret_k, st, genv, al_str(nm))))(st_r(
        xan_vc_check_ret_value_ex(
          rid,
          al_tail(c_rr),
          ret_k,
          guarded_ret_p,
          allow_bool_id,
          al_head(c_rr),
          al_str(nm)
        )
      )),
      [&]() -> AlVal {
        if (al_is_null(ens)) {
          return xan_vc_check_ensures_on_brs(
            al_tail(brs),
            ret_k,
            ens,
            base_env,
            genv,
            nm,
            allow_bool_id,
            al_fx_add(vc_acc, al_at_c<6>(st_r)),
            al_fx_add(cert_acc, al_at_c<7>(st_r))
          );
        } else if (al_truthy(xan_multi_values_kind_p(eff_ret))) {
          return al_cons(nullptr, al_cat("Verification error in ", al_str(nm), ": ensures is not supported on multi-value (values ...) return"));
        } else {
          const auto res_env_k = [&]() -> AlVal {
            if (al_truthy(xan_opt_kind_p(eff_ret)) &&
              (al_eq(rk, al_sym("null")) || al_truthy(xan_nonnull_validated_kind_p(rk)))) {
              return rk;
            } else if (al_truthy(xan_union_kind_p(eff_ret)) && (!al_truthy(xan_utd_p(rk)))) {
              return rk;
            } else {
              return eff_ret;
            }
          }();
          const auto eenv = al_put(base_env, al_sym("result"), al_cons(rid, res_env_k));
          return xan_let_ok(
            (sf(
              xan_vc_prove_preds_on_st(
                ens,
                eenv,
                xan_st_ev_off(st_r),
                genv,
                al_cat("ensures in ", al_str(nm))
              )
            ))(),
            xan_vc_check_ensures_on_brs(
              al_tail(brs),
              ret_k,
              ens,
              base_env,
              genv,
              nm,
              allow_bool_id,
              al_fx_add(vc_acc, al_at_c<6>(sf)),
              al_fx_add(cert_acc, al_at_c<7>(sf))
            )
          );
        }
      }()
    );
  }
}

/// Progressively assume requires predicates across (env . state) pairs while narrowing non-null (? T) vars.
[[nodiscard]] AlVal xan_vc_assume_preds_ests(auto preds, auto ests, auto genv) {
  if (al_is_null(preds)) {
    return al_cons(true, ests);
  } else {
    return xan_let_ok(
      (r(xan_vc_cond_map_ests(al_head(preds), ests, genv, nullptr, nullptr)))(),
      xan_vc_assume_preds_ests(al_tail(preds), al_head(r), genv)
    );
  }
}

/// Evaluate a function's own `requires` clauses as a contract (mode 'off: no guard is assumed and no trap event is
/// logged, since compiled code never runs them), then reset every resulting (env . state) pair to an empty trap-event log
/// in normal mode, so the body (or each --equiv-orig pass) starts from the facts alone and never from a requires event.
[[nodiscard]] AlVal xan_vc_assume_requires_ests(auto reqs, auto env0, auto st, auto genv) {
  return xan_let_ok(
    (ests(xan_vc_assume_preds_ests(reqs, al_list(al_cons(env0, xan_st_ev_off(st))), genv)))(),
    al_cons(true, xan_st_ev_reset_ests(ests, nullptr))
  );
}

/// Verify a single typed defun -> (cons t (vec has-spec vc-cnt cert-cnt)) | (cons nil err)
[[nodiscard]] AlVal xan_vc_verify_typed_defun(auto d, auto sig, auto smap, auto dmap, auto vmap, auto fnmap, auto tsigs, auto cg, auto sopmap, auto tmap, auto norm_amap) {
  const auto nm = al_at_c<0>(d);
  const auto pnames = al_at_c<0>(sig);
  const auto pkinds = al_at_c<1>(sig);
  const auto ret_k = al_at_c<2>(sig);
  const auto reqs = al_at_c<3>(sig);
  const auto ens = al_at_c<4>(sig);
  const auto decs = al_at_c<5>(sig);
  const auto is_rec = al_at_c<6>(sig);
  const auto in_mut = al_at_c<7>(sig);
  const auto fn_tps = al_at_c<10>(d);
  const auto fn_eps = al_at_c<11>(d);
  const auto bnd = xan_mod_bind_syms(pnames, AlMap{});
  const auto ebnd = al_put(bnd, al_sym("result"), true);
  const auto c_calls = xan_collect_calls_list(
    reqs,
    fnmap,
    bnd,
    xan_collect_calls_list(
      ens,
      fnmap,
      ebnd,
      xan_collect_calls_list(decs, fnmap, bnd, nullptr)
    )
  );
  if (al_truthy(is_rec) && al_truthy(in_mut)) {
    return al_cons(nullptr, al_cat("Verification error in ", al_str(nm), ": mutually recursive typed function is not supported"));
  } else if (al_truthy(is_rec) && al_is_null(decs) && (!al_truthy(xan_has_adt_kind_p(pkinds)))) {
    return al_cons(nullptr, al_cat("Verification error in ", al_str(nm), ": recursive typed function requires (decreases ...) or ADT structural param"));
  } else if (al_truthy(al_member(nm, c_calls))) {
    return al_cons(nullptr, al_cat("Verification error in ", al_str(nm), ": function cannot call itself (or mutual cycle) inside requires/ensures/decreases"));
  } else {
    const auto st0 = xan_st_init();
    const auto pv = xan_vc_alloc_params(pnames, pkinds, int64_t{0}, st0, AlMap{}, nullptr, nullptr, true);
    const auto st1 = al_at_c<0>(pv);
    const auto env0 = al_at_c<1>(pv);
    const auto pids = al_at_c<2>(pv);
    const auto adt_ps = al_at_c<3>(pv);
    const auto tp_bind = al_if(al_is_null(fn_tps), [&]() { return nullptr; }, [&]() { return xan_bind_fn_tparams(fn_tps, AlMap{}); });
    const auto tctx = std::vector<AlVal>{
      tmap,
      norm_amap,
      tp_bind,
      xan_mod_bind_syms(fn_tps, AlMap{}),
      xan_mod_bind_syms(fn_eps, AlMap{}),
    };
    const auto g_ct = std::vector<AlVal>{
      smap,
      dmap,
      vmap,
      fnmap,
      tsigs,
      cg,
      nullptr,
      pids,
      nullptr,
      adt_ps,
      int64_t{0},
      sopmap,
      tctx,
    };
    const auto g0 = std::vector<AlVal>{
      smap,
      dmap,
      vmap,
      fnmap,
      tsigs,
      cg,
      nm,
      pids,
      nullptr,
      adt_ps,
      int64_t{0},
      sopmap,
      tctx,
    };
    return xan_let_ok(
      (req_ests(xan_vc_assume_requires_ests(reqs, env0, st1, g_ct)))(),
      [&]() -> AlVal {
        if (al_is_null(req_ests)) {
          return al_cons(nullptr, al_cat("Verification error in ", al_str(nm), ": requires precondition is unsatisfiable (vacuous contract rejected)"));
        } else {
          return xan_vc_verify_defun_on_req_sts(
            d,
            sig,
            req_ests,
            g0,
            g_ct,
            decs,
            ens,
            ret_k,
            int64_t{0},
            int64_t{0}
          );
        }
      }()
    );
  }
}

/// Return true if any parameter kind in a list is an ADT ('data) eligible for structural recursion.
[[nodiscard]] AlVal xan_has_adt_kind_p(auto ks) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_is_pair(al_head(ks)) && al_eq(al_head(al_head(ks)), al_sym("data"))) {
    return true;
  } else {
    return xan_has_adt_kind_p(al_tail(ks));
  }
}

/// Evaluate entry decreases measures, symbolically run a defun body, and prove ensures over each requires branch.
[[nodiscard]] AlVal xan_vc_verify_defun_on_req_sts(auto d, auto sig, auto req_ests, auto g0, auto g_ct, auto decs, auto ens, auto ret_k, auto vc_acc, auto cert_acc) {
  if (al_is_null(req_ests)) {
    return al_cons(true, std::vector<AlVal>{
      ((!al_is_null(al_at_c<3>(sig))) || (!al_is_null(ens)) || (!al_is_null(decs))),
      vc_acc,
      cert_acc,
    });
  } else {
    const auto nm = al_at_c<0>(d);
    const auto es = al_head(req_ests);
    const auto env0 = al_head(es);
    const auto st = al_tail(es);
    return xan_let_ok(
      (mr(al_if((!al_is_null(decs)), [&]() { return xan_vc_eval_measures(decs, env0, xan_st_ev_off(st), g_ct, nullptr); }, [&]() { return al_cons(true, al_cons(nullptr, st)); })))(st_m0(al_if(al_is_null(decs), [&]() { return al_cons(true, al_tail(mr)); }, [&]() { return xan_vc_prove_entry_measures(decs, env0, al_tail(mr), g_ct, nm); })), st_m(al_cons(true, xan_st_ev_restore(st_m0, st)))),
      [&]() -> AlVal {
        const auto cur_decs = al_head(mr);
        const auto g1 = std::vector<AlVal>{
          al_at_c<0>(g0),
          al_at_c<1>(g0),
          al_at_c<2>(g0),
          al_at_c<3>(g0),
          al_at_c<4>(g0),
          al_at_c<5>(g0),
          al_at_c<6>(g0),
          al_at_c<7>(g0),
          cur_decs,
          al_at_c<9>(g0),
          int64_t{0},
          al_at_c<11>(g0),
          al_at_c<12>(g0),
        };
        return xan_let_ok(
          (br(xan_vc_eval_progn(al_at_c<9>(d), env0, st_m, g1, ret_k)))(er(
            xan_vc_check_ensures_on_brs(
              br,
              ret_k,
              ens,
              env0,
              g_ct,
              nm,
              xan_vc_bool_nt_id_body_p(al_at_c<9>(d)),
              int64_t{0},
              int64_t{0}
            )
          )),
          xan_vc_verify_defun_on_req_sts(
            d,
            sig,
            al_tail(req_ests),
            g0,
            g_ct,
            decs,
            ens,
            ret_k,
            al_fx_add(vc_acc, al_head(er)),
            al_fx_add(cert_acc, al_tail(er))
          )
        );
      }()
    );
  }
}

/// Safety check for untyped pure functions (strict fail-closed whitelist: rejects trapping ops,
/// unproved arithmetic/vec/fx ops, bare nullary ADTs, non-values bind, non-exhaustive match,
/// recursion, and calls to typed/contracted functions)
/// Remove shadowed variable names from the untyped safety checker's constant-vector environment.
[[nodiscard]] AlVal xan_del_syms(auto syms, auto env) {
  if (al_is_null(syms)) {
    return env;
  } else {
    return xan_del_syms(al_tail(syms), al_del(env, al_head(syms)));
  }
}

/// Recognize a constant (f64 <number>) literal form in the untyped safety checker.
[[nodiscard]] AlVal xan_untyped_f64_lit_p(auto e) {
  return al_and(
    al_is_pair(e),
    [&]() -> AlVal {
      return al_and(
        xan_proper_list_p(e),
        [&]() -> AlVal {
          return (al_eq(al_head(e), al_sym("f64")) &&
            (xan_proper_list_len(al_tail(e)) == int64_t{1}) &&
            al_is_int(al_head(al_tail(e))));
        }
      );
    }
  );
}

/// Verify a compile-time constant vector element satisfies its typed-vector domain in untyped code.
[[nodiscard]] AlVal xan_untyped_elem_const_ok_p(auto vt, auto e) {
  if (al_eq(vt, al_sym("u8vec"))) {
    return (al_is_int(e) && (e >= int64_t{0}) && (e <= int64_t{255}));
  } else if (al_eq(vt, al_sym("i32vec"))) {
    return (al_is_int(e) && (e >= xan_i32_min()) && (e <= xan_i32_max()));
  } else if (al_eq(vt, al_sym("i64vec"))) {
    return (al_is_int(e) && (e >= xan_i64_raw_min()) && (e <= xan_i64_raw_max()));
  } else if (al_eq(vt, al_sym("f32vec")) || al_eq(vt, al_sym("f64vec"))) {
    return al_or(al_is_int(e), [&]() -> AlVal { return xan_untyped_f64_lit_p(e); });
  } else {
    return nullptr;
  }
}

/// Verify every constant element in a literal list fits its target typed-vector domain.
[[nodiscard]] AlVal xan_untyped_elem_list_ok_p(auto vt, auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_truthy(xan_untyped_elem_const_ok_p(vt, al_head(xs)))) {
    return xan_untyped_elem_list_ok_p(vt, al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Return true if a literal is an integer within signed 61-bit fixnum bounds.
[[nodiscard]] AlVal xan_untyped_is_fx_lit(auto x) {
  return (al_is_int(x) && (x >= xan_fx_min()) && (x <= xan_fx_max()));
}

/// Check that every argument in a list is a provably safe integer-constant expression.
[[nodiscard]] AlVal xan_untyped_int_const_list_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_truthy(xan_untyped_int_const_expr_p(al_head(xs)))) {
    return xan_untyped_int_const_list_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Check that an untyped arithmetic expression consists solely of integer constants with non-zero divisors.
[[nodiscard]] AlVal xan_untyped_int_const_expr_p(auto e) {
  if (al_is_int(e)) {
    return true;
  } else if (al_is_pair(e) && al_truthy(xan_proper_list_p(e)) && al_is_sym(al_head(e))) {
    const auto hd = al_head(e);
    const auto args = al_tail(e);
    const auto alen = xan_proper_list_len(al_tail(e));
    if ((al_eq(hd, al_sym("+")) || al_eq(hd, al_sym("*"))) && (alen >= int64_t{2})) {
      return xan_untyped_int_const_list_p(args);
    } else if (al_eq(hd, al_sym("-")) && ((alen == int64_t{1}) || (alen == int64_t{2}))) {
      return xan_untyped_int_const_list_p(args);
    } else if ((al_eq(hd, al_sym("/")) || al_eq(hd, al_sym("mod"))) &&
      (alen == int64_t{2}) &&
      al_is_int(al_nth(int64_t{1}, args)) &&
      (!(al_nth(int64_t{1}, args) == int64_t{0}))) {
      return xan_untyped_int_const_expr_p(al_nth(int64_t{0}, args));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Verify that a fixnum operation in untyped code operates on constant fixnums with no overflow or div-by-zero.
[[nodiscard]] AlVal xan_untyped_fx_const_ok_p(auto op, auto args) {
  if (!(xan_proper_list_len(args) == int64_t{2})) {
    return nullptr;
  } else {
    const auto a = al_nth(int64_t{0}, args);
    const auto b = al_nth(int64_t{1}, args);
    if (!(al_truthy(xan_untyped_is_fx_lit(a)) && al_truthy(xan_untyped_is_fx_lit(b)))) {
      return nullptr;
    } else if (al_eq(op, al_sym("fx+"))) {
      return xan_untyped_is_fx_lit((a + b));
    } else if (al_eq(op, al_sym("fx-"))) {
      return xan_untyped_is_fx_lit((a - b));
    } else if (al_eq(op, al_sym("fx*"))) {
      return xan_untyped_is_fx_lit((a * b));
    } else if (al_eq(op, al_sym("fx/"))) {
      return al_and((!(b == int64_t{0})), [&]() -> AlVal { return xan_untyped_is_fx_lit(al_div(a, b)); });
    } else if (al_eq(op, al_sym("fxmod"))) {
      return al_and((!(b == int64_t{0})), [&]() -> AlVal { return xan_untyped_is_fx_lit(al_mod(a, b)); });
    } else if (al_eq(op, al_sym("fx<")) ||
      al_eq(op, al_sym("fx<=")) ||
      al_eq(op, al_sym("fx>")) ||
      al_eq(op, al_sym("fx>=")) ||
      al_eq(op, al_sym("fx=")) ||
      al_eq(op, al_sym("fxand")) ||
      al_eq(op, al_sym("fxor")) ||
      al_eq(op, al_sym("fxxor"))) {
      return true;
    } else if (al_eq(op, al_sym("fxshl"))) {
      return al_and(
        (b >= int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            (b <= int64_t{60}),
            [&]() -> AlVal {
              return xan_untyped_is_fx_lit((a * xan_pow2_loop(b, int64_t{1})));
            }
          );
        }
      );
    } else if (al_eq(op, al_sym("fxshr"))) {
      return ((b >= int64_t{0}) && (b <= int64_t{60}));
    } else {
      return nullptr;
    }
  }
}

/// Recognize any i64-vec-*, i32-vec-*, u8-vec-*, f32-vec-*, or f64-vec-* operator name.
[[nodiscard]] AlVal xan_is_typed_vec_op_p(auto hd) {
  const auto s = al_string_downcase(al_str(hd));
  return al_or(
    xan_str_starts_with_p(s, "i64-vec-"),
    [&]() -> AlVal {
      return al_or(
        xan_str_starts_with_p(s, "i32-vec-"),
        [&]() -> AlVal {
          return al_or(
            xan_str_starts_with_p(s, "u8-vec-"),
            [&]() -> AlVal {
              return al_or(
                xan_str_starts_with_p(s, "f32-vec-"),
                [&]() -> AlVal {
                  return xan_str_starts_with_p(s, "f64-vec-");
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Returns (cons vec-kind len) or nil
[[nodiscard]] AlVal xan_untyped_const_vec_info(auto expr, std::unordered_map<AlSym, AlVal> env) {
  if (al_is_sym(expr)) {
    return al_map_get_or(env, expr, nullptr);
  } else if (al_is_pair(expr) && al_truthy(xan_proper_list_p(expr)) && al_is_sym(al_head(expr))) {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if ((al_eq(hd, al_sym("i64-vec-make")) ||
        al_eq(hd, al_sym("i32-vec-make")) ||
        al_eq(hd, al_sym("u8-vec-make")) ||
        al_eq(hd, al_sym("f32-vec-make")) ||
        al_eq(hd, al_sym("f64-vec-make"))) &&
      (xan_proper_list_len(args) == int64_t{2})) {
      const auto vt = [&]() -> AlVal {
        const auto xar_case_k = hd;
        if (al_equal(xar_case_k, al_sym("i64-vec-make"))) {
          return al_sym("i64vec");
        } else if (al_equal(xar_case_k, al_sym("i32-vec-make"))) {
          return al_sym("i32vec");
        } else if (al_equal(xar_case_k, al_sym("u8-vec-make"))) {
          return al_sym("u8vec");
        } else if (al_equal(xar_case_k, al_sym("f32-vec-make"))) {
          return al_sym("f32vec");
        } else {
          return al_sym("f64vec");
        }
      }();
      const auto n = al_nth(int64_t{0}, args);
      const auto v = al_nth(int64_t{1}, args);
      if (al_is_int(n) &&
        (n >= int64_t{0}) &&
        (n <= xan_vc_vec_cap_for(vt)) &&
        al_truthy(xan_untyped_elem_const_ok_p(vt, v))) {
        return al_cons(vt, n);
      } else {
        return nullptr;
      }
    } else if ((al_eq(hd, al_sym("i64-vec-set")) ||
        al_eq(hd, al_sym("i32-vec-set")) ||
        al_eq(hd, al_sym("u8-vec-set")) ||
        al_eq(hd, al_sym("f32-vec-set")) ||
        al_eq(hd, al_sym("f64-vec-set"))) &&
      (xan_proper_list_len(args) == int64_t{3})) {
      const auto want = [&]() -> AlVal {
        const auto xar_case_k = hd;
        if (al_equal(xar_case_k, al_sym("i64-vec-set"))) {
          return al_sym("i64vec");
        } else if (al_equal(xar_case_k, al_sym("i32-vec-set"))) {
          return al_sym("i32vec");
        } else if (al_equal(xar_case_k, al_sym("u8-vec-set"))) {
          return al_sym("u8vec");
        } else if (al_equal(xar_case_k, al_sym("f32-vec-set"))) {
          return al_sym("f32vec");
        } else {
          return al_sym("f64vec");
        }
      }();
      const auto vi = xan_untyped_const_vec_info(al_head(args), env);
      if ((!al_is_null(vi)) && al_eq(al_head(vi), want)) {
        return vi;
      } else {
        return nullptr;
      }
    } else if ((al_eq(hd, al_sym("i64-vec-from-list")) ||
        al_eq(hd, al_sym("i32-vec-from-list")) ||
        al_eq(hd, al_sym("u8-vec-from-list")) ||
        al_eq(hd, al_sym("f32-vec-from-list")) ||
        al_eq(hd, al_sym("f64-vec-from-list"))) &&
      (xan_proper_list_len(args) == int64_t{1})) {
      const auto vt = [&]() -> AlVal {
        const auto xar_case_k = hd;
        if (al_equal(xar_case_k, al_sym("i64-vec-from-list"))) {
          return al_sym("i64vec");
        } else if (al_equal(xar_case_k, al_sym("i32-vec-from-list"))) {
          return al_sym("i32vec");
        } else if (al_equal(xar_case_k, al_sym("u8-vec-from-list"))) {
          return al_sym("u8vec");
        } else if (al_equal(xar_case_k, al_sym("f32-vec-from-list"))) {
          return al_sym("f32vec");
        } else {
          return al_sym("f64vec");
        }
      }();
      const auto a = al_head(args);
      const auto els = [&]() -> AlVal {
        if (al_is_pair(a) &&
          al_eq(al_head(a), al_sym("quote")) &&
          al_truthy(xan_proper_list_p(al_head(al_tail(a))))) {
          return al_head(al_tail(a));
        } else if (al_is_pair(a) &&
          al_eq(al_head(a), al_sym("list")) &&
          al_truthy(xan_proper_list_p(al_tail(a)))) {
          return al_tail(a);
        } else {
          return al_sym("bad");
        }
      }();
      if ((!(al_eq(els, al_sym("bad")))) &&
        (xan_proper_list_len(els) <= xan_vc_vec_cap_for(vt)) &&
        al_truthy(xan_untyped_elem_list_ok_p(vt, els))) {
        return al_cons(vt, xan_proper_list_len(els));
      } else {
        return nullptr;
      }
    } else if ((al_eq(hd, al_sym("i32-vec-add")) ||
        al_eq(hd, al_sym("f32-vec-add")) ||
        al_eq(hd, al_sym("f64-vec-add"))) &&
      (xan_proper_list_len(args) == int64_t{2})) {
      const auto want = [&]() -> AlVal {
        const auto xar_case_k = hd;
        if (al_equal(xar_case_k, al_sym("i32-vec-add"))) {
          return al_sym("i32vec");
        } else if (al_equal(xar_case_k, al_sym("f32-vec-add"))) {
          return al_sym("f32vec");
        } else {
          return al_sym("f64vec");
        }
      }();
      const auto v1 = xan_untyped_const_vec_info(al_nth(int64_t{0}, args), env);
      const auto v2 = xan_untyped_const_vec_info(al_nth(int64_t{1}, args), env);
      if ((!al_is_null(v1)) &&
        (!al_is_null(v2)) &&
        al_eq(al_head(v1), want) &&
        al_eq(al_head(v2), want) &&
        (al_tail(v1) == al_tail(v2))) {
        return v1;
      } else {
        return nullptr;
      }
    } else if ((al_eq(hd, al_sym("f32-vec-scale")) || al_eq(hd, al_sym("f64-vec-scale"))) &&
      (xan_proper_list_len(args) == int64_t{2})) {
      const auto want = (al_eq(hd, al_sym("f32-vec-scale")) ? al_sym("f32vec") : al_sym("f64vec"));
      const auto vi = xan_untyped_const_vec_info(al_nth(int64_t{0}, args), env);
      const auto k = al_nth(int64_t{1}, args);
      if ((!al_is_null(vi)) && al_eq(al_head(vi), want) && al_truthy(xan_untyped_f64_lit_p(k))) {
        return vi;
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

/// Require untyped match expressions to include at least one unguarded irrefutable catch-all clause.
[[nodiscard]] AlVal xan_untyped_match_has_catchall_p(auto cls, auto vmap) {
  if (al_is_null(cls)) {
    return nullptr;
  } else {
    const auto sr = xan_split_match_clause(al_head(cls));
    if (al_truthy(al_at_c<0>(sr)) &&
      (!al_truthy(al_at_c<2>(sr))) &&
      al_truthy(xan_pat_irrefutable_p(al_at_c<1>(sr), vmap))) {
      return true;
    } else {
      return xan_untyped_match_has_catchall_p(al_tail(cls), vmap);
    }
  }
}

/// Run the fail-closed untyped safety whitelist across a sequence of expressions.
[[nodiscard]] AlVal xan_untyped_safety_list(auto xs, auto bvars, auto env, auto tsigs, auto vmap, auto sopmap, auto fnmap, auto ctx) {
  if (al_is_null(xs)) {
    return al_cons(true, nullptr);
  } else {
    return xan_let_ok(
      (r(xan_untyped_safety_expr(al_head(xs), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)))(),
      xan_untyped_safety_list(al_tail(xs), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
    );
  }
}

/// Audit untyped let/let*/par-let bindings while tracking statically known constant-vector lengths.
[[nodiscard]] AlVal xan_untyped_safety_binds(auto bs, auto bvars, auto out_bvars, auto env, auto out_env, auto seq_p, auto tsigs, auto vmap, auto sopmap, auto fnmap, auto ctx) {
  if (al_is_null(bs)) {
    return al_cons(true, al_cons(out_bvars, out_env));
  } else {
    const auto b = al_head(bs);
    const auto lp = xan_let_lhs_parts(al_head(b));
    const auto nm = al_head(lp);
    const auto ty = al_tail(lp);
    const auto rhs = al_head(al_tail(b));
    const auto cur_bv = al_if(al_truthy(seq_p), [&]() { return out_bvars; }, [&]() { return bvars; });
    const auto cur_env = al_if(al_truthy(seq_p), [&]() { return out_env; }, [&]() { return env; });
    return xan_let_ok(
      (r(xan_untyped_safety_expr(rhs, cur_bv, cur_env, tsigs, vmap, sopmap, fnmap, ctx)))(),
      [&]() -> AlVal {
        const auto vi = xan_untyped_const_vec_info(rhs, cur_env);
        const auto want = al_if(al_truthy(ty), [&]() { return xan_type_kind(ty, nullptr, nullptr, nullptr); }, [&]() { return nullptr; });
        const auto got = [&]() -> AlVal {
          if (!al_is_null(vi)) {
            return al_head(vi);
          } else if (al_is_str(rhs)) {
            return al_sym("str");
          } else if (al_is_null(rhs) || al_eq(rhs, true)) {
            return al_sym("bool");
          } else if (al_truthy(xan_untyped_int_const_expr_p(rhs))) {
            return al_sym("int");
          } else {
            return nullptr;
          }
        }();
        const auto nbv = al_put(out_bvars, nm, true);
        const auto nenv = al_if((!al_is_null(vi)), [&]() { return al_put(out_env, nm, vi); }, [&]() { return al_del(out_env, nm); });
        if (al_truthy(ty) &&
          (!(al_eq(want, al_sym("any")) ||
            (al_truthy(want) && al_truthy(got) && al_truthy(xan_kind_compat_p(got, want)))))) {
          return al_cons(nullptr, al_cat("Cannot verify typed let binding ", al_str(nm), " in untyped ", ctx));
        } else {
          return xan_untyped_safety_binds(
            al_tail(bs),
            bvars,
            nbv,
            env,
            nenv,
            seq_p,
            tsigs,
            vmap,
            sopmap,
            fnmap,
            ctx
          );
        }
      }()
    );
  }
}

/// Fail an untyped-function safety audit with a "Safety error in untyped <ctx>: <msg>" Result.
// local
[[nodiscard]] AlVal xan_us_fail(auto ctx, auto msg) {
  return al_cons(nullptr, al_cat("Safety error in untyped ", ctx, ": ", msg));
}

/// Strict fail-closed safety checker for untyped pure functions, rejecting trapping ops, recursion, and typed-callee calls.
[[nodiscard]] AlVal xan_untyped_safety_expr(auto expr, auto bvars, auto env, auto tsigs, auto vmap, auto sopmap, auto fnmap, auto ctx) {
  if (al_is_int(expr) ||
    al_is_str(expr) ||
    al_is_null(expr) ||
    al_eq(expr, true) ||
    al_is_vec(expr)) {
    return al_cons(true, nullptr);
  } else if (al_is_sym(expr)) {
    if (al_has(bvars, expr)) {
      return al_cons(true, nullptr);
    } else if (al_has(vmap, expr)) {
      return xan_us_fail(
        ctx,
        al_cat("nullary/ADT constructor '", al_str(expr), "' cannot be used bare in expression position")
      );
    } else {
      return xan_us_fail(ctx, al_cat("unbound or unverified symbol '", al_str(expr), "'"));
    }
  } else if (!al_is_pair(expr)) {
    return xan_us_fail(ctx, "unsupported literal value");
  } else if (!al_truthy(xan_proper_list_p(expr))) {
    return xan_us_fail(ctx, "improper list expression");
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    const auto alen = xan_proper_list_len(args);
    if (al_eq(hd, al_sym("quote")) || al_eq(hd, al_sym("__xa_vec_lit"))) {
      return al_cons(true, nullptr);
    } else if (al_eq(hd, al_sym("__xan_float"))) {
      return xan_us_fail(ctx, "unsupported float literal syntax in Alien");
    } else if (al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let")) || al_eq(hd, al_sym("let*"))) {
      return xan_let_ok(
        (br(
          xan_untyped_safety_binds(
            al_head(args),
            bvars,
            bvars,
            env,
            env,
            al_eq(hd, al_sym("let*")),
            tsigs,
            vmap,
            sopmap,
            fnmap,
            ctx
          )
        ))(),
        xan_untyped_safety_list(
          al_tail(args),
          al_head(br),
          al_tail(br),
          tsigs,
          vmap,
          sopmap,
          fnmap,
          ctx
        )
      );
    } else if (al_eq(hd, al_sym("bind")) || al_eq(hd, al_sym("mv-let"))) {
      const auto raw_vars = al_head(args);
      const auto prod = al_head(al_tail(args));
      const auto body = al_tail(al_tail(args));
      return xan_let_ok(
        (bv(xan_parse_bind_specs(raw_vars, al_cat(al_str(hd), " in ", ctx))))(),
        [&]() -> AlVal {
          if (al_truthy(al_at_c<2>(bv))) {
            return xan_us_fail(
              ctx,
              al_cat("typed ", al_str(hd), " binders require type annotations on enclosing function")
            );
          } else if (!(al_is_pair(prod) &&
            al_eq(al_head(prod), al_sym("values")) &&
            al_truthy(xan_proper_list_p(prod)) &&
            (xan_proper_list_len(al_at_c<0>(bv)) == xan_proper_list_len(al_tail(prod))))) {
            return xan_us_fail(
              ctx,
              al_cat(al_str(hd), " requires (values ...) producer with matching arity")
            );
          } else {
            return xan_let_ok(
              (pr(xan_untyped_safety_list(al_tail(prod), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)))(),
              xan_untyped_safety_list(
                body,
                xan_mod_bind_syms(al_at_c<0>(bv), bvars),
                xan_del_syms(al_at_c<0>(bv), env),
                tsigs,
                vmap,
                sopmap,
                fnmap,
                ctx
              )
            );
          }
        }()
      );
    } else if (al_eq(hd, al_sym("if")) && ((alen == int64_t{2}) || (alen == int64_t{3}))) {
      return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else if ((al_eq(hd, al_sym("progn")) || al_eq(hd, al_sym("with-arena"))) && (alen >= int64_t{1})) {
      return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else if (al_eq(hd, al_sym("and")) || al_eq(hd, al_sym("or"))) {
      return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else if (al_eq(hd, al_sym("not")) && (alen == int64_t{1})) {
      return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else if (al_eq(hd, al_sym("cond"))) {
      return xan_untyped_safety_cond(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else if (al_eq(hd, al_sym("case")) && (alen >= int64_t{2})) {
      return xan_let_ok(
        (ccr(xan_case_validate_clauses(al_tail(args), nullptr, nullptr)))(sr(xan_untyped_safety_expr(al_head(args), bvars, env, tsigs, vmap, sopmap, fnmap, ctx))),
        xan_untyped_safety_case(al_tail(args), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
      );
    } else if (al_eq(hd, al_sym("match")) && (alen >= int64_t{2})) {
      if (!(al_truthy(xan_untyped_match_has_catchall_p(al_tail(args), vmap)))) {
        return xan_us_fail(ctx, "match requires an unconditional wildcard/variable catch-all clause");
      } else {
        return xan_let_ok(
          (sr(xan_untyped_safety_expr(al_head(args), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)))(),
          xan_untyped_safety_match(al_tail(args), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        );
      }
    } else if (al_has(tsigs, hd)) {
      const auto sig = al_get(tsigs, hd);
      if (al_is_null(al_at_c<0>(sig)) &&
        al_is_null(al_at_c<3>(sig)) &&
        al_is_null(al_at_c<8>(sig)) &&
        (alen == int64_t{0})) {
        return al_cons(true, nullptr);
      } else {
        return xan_us_fail(
          ctx,
          al_cat("cannot call typed/contracted function '", al_str(hd), "' from untyped function (add type annotations to caller)")
        );
      }
    } else if ((al_eq(hd, al_sym("null")) ||
        al_eq(hd, al_sym("pairp")) ||
        al_eq(hd, al_sym("numberp")) ||
        al_eq(hd, al_sym("fixnump")) ||
        al_eq(hd, al_sym("stringp")) ||
        al_eq(hd, al_sym("symbolp")) ||
        al_eq(hd, al_sym("vecp")) ||
        al_eq(hd, al_sym("pvecp")) ||
        al_eq(hd, al_sym("mapp")) ||
        al_eq(hd, al_sym("pidp")) ||
        al_eq(hd, al_sym("f64p")) ||
        al_eq(hd, al_sym("slicep")) ||
        al_eq(hd, al_sym("strbufp")) ||
        al_eq(hd, al_sym("ext-bytes-p")) ||
        al_eq(hd, al_sym("mut-bytes-p")) ||
        al_eq(hd, al_sym("functionp")) ||
        al_eq(hd, al_sym("i64-vecp")) ||
        al_eq(hd, al_sym("f64-vecp")) ||
        al_eq(hd, al_sym("f32-vecp")) ||
        al_eq(hd, al_sym("i32-vecp")) ||
        al_eq(hd, al_sym("u8-vecp")) ||
        al_eq(hd, al_sym("str"))) &&
      (alen == int64_t{1})) {
      return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else if ((al_eq(hd, al_sym("equal")) || al_eq(hd, al_sym("cons"))) && (alen == int64_t{2})) {
      return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else if (al_eq(hd, al_sym("list")) || al_eq(hd, al_sym("vec"))) {
      return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else if (al_eq(hd, al_sym("map")) && (al_mod(alen, int64_t{2}) == int64_t{0})) {
      return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else if ((al_eq(hd, al_sym("make-map")) || al_eq(hd, al_sym("pvec-empty"))) && (alen == int64_t{0})) {
      return al_cons(true, nullptr);
    } else if (al_eq(hd, al_sym("f64")) && (alen == int64_t{1}) && al_is_int(al_head(args))) {
      return al_cons(true, nullptr);
    } else if (al_eq(hd, al_sym("fx+")) ||
      al_eq(hd, al_sym("fx-")) ||
      al_eq(hd, al_sym("fx*")) ||
      al_eq(hd, al_sym("fx/")) ||
      al_eq(hd, al_sym("fxmod")) ||
      al_eq(hd, al_sym("fx<")) ||
      al_eq(hd, al_sym("fx<=")) ||
      al_eq(hd, al_sym("fx>")) ||
      al_eq(hd, al_sym("fx>=")) ||
      al_eq(hd, al_sym("fx=")) ||
      al_eq(hd, al_sym("fxand")) ||
      al_eq(hd, al_sym("fxor")) ||
      al_eq(hd, al_sym("fxxor")) ||
      al_eq(hd, al_sym("fxshl")) ||
      al_eq(hd, al_sym("fxshr"))) {
      if (al_truthy(xan_untyped_fx_const_ok_p(hd, args))) {
        return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
      } else {
        return xan_us_fail(ctx, al_cat("unprovable fixnum bounds/overflow in (", al_str(hd), " ...)"));
      }
    } else if (al_eq(hd, al_sym("+")) ||
      al_eq(hd, al_sym("-")) ||
      al_eq(hd, al_sym("*")) ||
      al_eq(hd, al_sym("/")) ||
      al_eq(hd, al_sym("mod"))) {
      if (al_truthy(xan_untyped_int_const_expr_p(expr))) {
        return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
      } else {
        return xan_us_fail(
          ctx,
          al_cat("unprovable integer operands/divisor in (", al_str(hd), " ...)")
        );
      }
    } else if (al_eq(hd, al_sym("<")) ||
      al_eq(hd, al_sym("<=")) ||
      al_eq(hd, al_sym(">")) ||
      al_eq(hd, al_sym(">=")) ||
      al_eq(hd, al_sym("="))) {
      if ((alen == int64_t{2}) && al_truthy(xan_untyped_int_const_list_p(args))) {
        return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
      } else {
        return xan_us_fail(ctx, al_cat("unprovable integer comparison in (", al_str(hd), " ...)"));
      }
    } else if (al_eq(hd, al_sym("eq")) && (alen == int64_t{2})) {
      const auto a = al_nth(int64_t{0}, args);
      const auto b = al_nth(int64_t{1}, args);
      if ((al_is_pair(a) && al_eq(al_head(a), al_sym("quote")) && al_is_sym(al_head(al_tail(a)))) ||
        (al_is_pair(b) && al_eq(al_head(b), al_sym("quote")) && al_is_sym(al_head(al_tail(b)))) ||
        al_is_null(a) ||
        al_is_null(b) ||
        al_eq(a, true) ||
        al_eq(b, true) ||
        al_truthy(xan_untyped_is_fx_lit(a)) ||
        al_truthy(xan_untyped_is_fx_lit(b))) {
        return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
      } else {
        return xan_us_fail(ctx, "eq on potentially heap/bigint values");
      }
    } else {
      return xan_untyped_safety_ops(
        hd,
        args,
        alen,
        expr,
        bvars,
        env,
        tsigs,
        vmap,
        sopmap,
        fnmap,
        ctx
      );
    }
  }
}

/// Untyped safety audit of typed vector ops (constant caps, kinds and bounds) and arity-checked untyped user calls,
/// failing closed on every other unverified or potentially trapping op.
[[nodiscard]] AlVal xan_untyped_safety_ops(auto hd, auto args, auto alen, auto expr, auto bvars, auto env, auto tsigs, auto vmap, auto sopmap, auto fnmap, auto ctx) {
  if (al_eq(hd, al_sym("i64-vec-make")) ||
    al_eq(hd, al_sym("i32-vec-make")) ||
    al_eq(hd, al_sym("u8-vec-make")) ||
    al_eq(hd, al_sym("f32-vec-make")) ||
    al_eq(hd, al_sym("f64-vec-make"))) {
    const auto vt = [&]() -> AlVal {
      const auto xar_case_k = hd;
      if (al_equal(xar_case_k, al_sym("i64-vec-make"))) {
        return al_sym("i64vec");
      } else if (al_equal(xar_case_k, al_sym("i32-vec-make"))) {
        return al_sym("i32vec");
      } else if (al_equal(xar_case_k, al_sym("u8-vec-make"))) {
        return al_sym("u8vec");
      } else if (al_equal(xar_case_k, al_sym("f32-vec-make"))) {
        return al_sym("f32vec");
      } else {
        return al_sym("f64vec");
      }
    }();
    if ((alen == int64_t{2}) &&
      al_is_int(al_nth(int64_t{0}, args)) &&
      (al_nth(int64_t{0}, args) >= int64_t{0}) &&
      (al_nth(int64_t{0}, args) <= xan_vc_vec_cap_for(vt)) &&
      al_truthy(xan_untyped_elem_const_ok_p(vt, al_nth(int64_t{1}, args)))) {
      return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else {
      return xan_us_fail(ctx, al_cat("unprovable cap/element domain in ", al_str(hd)));
    }
  } else if (al_eq(hd, al_sym("i64-vec-from-list")) ||
    al_eq(hd, al_sym("i32-vec-from-list")) ||
    al_eq(hd, al_sym("u8-vec-from-list")) ||
    al_eq(hd, al_sym("f32-vec-from-list")) ||
    al_eq(hd, al_sym("f64-vec-from-list"))) {
    if (!(al_is_null(xan_untyped_const_vec_info(expr, al_narrow<std::unordered_map<AlSym, AlVal>>(env))))) {
      return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else {
      return xan_us_fail(ctx, al_cat("unprovable literal list/domain in ", al_str(hd)));
    }
  } else if (al_eq(hd, al_sym("i64-vec-len")) ||
    al_eq(hd, al_sym("i32-vec-len")) ||
    al_eq(hd, al_sym("u8-vec-len")) ||
    al_eq(hd, al_sym("f32-vec-len")) ||
    al_eq(hd, al_sym("f64-vec-len")) ||
    al_eq(hd, al_sym("i64-vec-sum")) ||
    al_eq(hd, al_sym("i32-vec-sum")) ||
    al_eq(hd, al_sym("u8-vec-sum")) ||
    al_eq(hd, al_sym("f32-vec-sum")) ||
    al_eq(hd, al_sym("f64-vec-sum"))) {
    const auto want = [&]() -> AlVal {
      const auto xar_case_k = hd;
      if (al_equal(xar_case_k, al_sym("i64-vec-len")) || al_equal(xar_case_k, al_sym("i64-vec-sum"))) {
        return al_sym("i64vec");
      } else if (al_equal(xar_case_k, al_sym("i32-vec-len")) || al_equal(xar_case_k, al_sym("i32-vec-sum"))) {
        return al_sym("i32vec");
      } else if (al_equal(xar_case_k, al_sym("u8-vec-len")) || al_equal(xar_case_k, al_sym("u8-vec-sum"))) {
        return al_sym("u8vec");
      } else if (al_equal(xar_case_k, al_sym("f32-vec-len")) || al_equal(xar_case_k, al_sym("f32-vec-sum"))) {
        return al_sym("f32vec");
      } else {
        return al_sym("f64vec");
      }
    }();
    const auto vi = [&]() -> AlVal {
      if (alen == int64_t{1}) {
        return xan_untyped_const_vec_info(
          al_nth(int64_t{0}, args),
          al_narrow<std::unordered_map<AlSym, AlVal>>(env)
        );
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(vi)) && al_eq(al_head(vi), want)) {
      return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else {
      return xan_us_fail(ctx, al_cat("unprovable vector type in ", al_str(hd)));
    }
  } else if (al_eq(hd, al_sym("i64-vec-ref")) ||
    al_eq(hd, al_sym("i32-vec-ref")) ||
    al_eq(hd, al_sym("u8-vec-ref")) ||
    al_eq(hd, al_sym("f32-vec-ref")) ||
    al_eq(hd, al_sym("f64-vec-ref"))) {
    const auto want = [&]() -> AlVal {
      const auto xar_case_k = hd;
      if (al_equal(xar_case_k, al_sym("i64-vec-ref"))) {
        return al_sym("i64vec");
      } else if (al_equal(xar_case_k, al_sym("i32-vec-ref"))) {
        return al_sym("i32vec");
      } else if (al_equal(xar_case_k, al_sym("u8-vec-ref"))) {
        return al_sym("u8vec");
      } else if (al_equal(xar_case_k, al_sym("f32-vec-ref"))) {
        return al_sym("f32vec");
      } else {
        return al_sym("f64vec");
      }
    }();
    const auto vi = [&]() -> AlVal {
      if (alen == int64_t{2}) {
        return xan_untyped_const_vec_info(
          al_nth(int64_t{0}, args),
          al_narrow<std::unordered_map<AlSym, AlVal>>(env)
        );
      } else {
        return nullptr;
      }
    }();
    const auto idx = al_if((alen == int64_t{2}), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
    if ((!al_is_null(vi)) &&
      al_eq(al_head(vi), want) &&
      al_is_int(idx) &&
      (idx >= int64_t{0}) &&
      (idx < al_tail(vi))) {
      return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else {
      return xan_us_fail(ctx, al_cat("unprovable kind/bounds in ", al_str(hd)));
    }
  } else if (al_eq(hd, al_sym("i64-vec-set")) ||
    al_eq(hd, al_sym("i32-vec-set")) ||
    al_eq(hd, al_sym("u8-vec-set")) ||
    al_eq(hd, al_sym("f32-vec-set")) ||
    al_eq(hd, al_sym("f64-vec-set"))) {
    const auto want = [&]() -> AlVal {
      const auto xar_case_k = hd;
      if (al_equal(xar_case_k, al_sym("i64-vec-set"))) {
        return al_sym("i64vec");
      } else if (al_equal(xar_case_k, al_sym("i32-vec-set"))) {
        return al_sym("i32vec");
      } else if (al_equal(xar_case_k, al_sym("u8-vec-set"))) {
        return al_sym("u8vec");
      } else if (al_equal(xar_case_k, al_sym("f32-vec-set"))) {
        return al_sym("f32vec");
      } else {
        return al_sym("f64vec");
      }
    }();
    const auto vi = [&]() -> AlVal {
      if (alen == int64_t{3}) {
        return xan_untyped_const_vec_info(
          al_nth(int64_t{0}, args),
          al_narrow<std::unordered_map<AlSym, AlVal>>(env)
        );
      } else {
        return nullptr;
      }
    }();
    const auto idx = al_if((alen == int64_t{3}), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
    const auto val = al_if((alen == int64_t{3}), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; });
    if ((!al_is_null(vi)) &&
      al_eq(al_head(vi), want) &&
      al_is_int(idx) &&
      (idx >= int64_t{0}) &&
      (idx < al_tail(vi)) &&
      al_truthy(xan_untyped_elem_const_ok_p(want, val))) {
      return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else {
      return xan_us_fail(ctx, al_cat("unprovable kind/bounds/domain in ", al_str(hd)));
    }
  } else if (al_eq(hd, al_sym("i32-vec-add")) ||
    al_eq(hd, al_sym("f32-vec-add")) ||
    al_eq(hd, al_sym("f64-vec-add")) ||
    al_eq(hd, al_sym("i32-vec-dot")) ||
    al_eq(hd, al_sym("f32-vec-dot")) ||
    al_eq(hd, al_sym("f64-vec-dot"))) {
    const auto want = [&]() -> AlVal {
      const auto xar_case_k = hd;
      if (al_equal(xar_case_k, al_sym("i32-vec-add")) || al_equal(xar_case_k, al_sym("i32-vec-dot"))) {
        return al_sym("i32vec");
      } else if (al_equal(xar_case_k, al_sym("f32-vec-add")) || al_equal(xar_case_k, al_sym("f32-vec-dot"))) {
        return al_sym("f32vec");
      } else {
        return al_sym("f64vec");
      }
    }();
    const auto v1 = [&]() -> AlVal {
      if (alen == int64_t{2}) {
        return xan_untyped_const_vec_info(
          al_nth(int64_t{0}, args),
          al_narrow<std::unordered_map<AlSym, AlVal>>(env)
        );
      } else {
        return nullptr;
      }
    }();
    const auto v2 = [&]() -> AlVal {
      if (alen == int64_t{2}) {
        return xan_untyped_const_vec_info(
          al_nth(int64_t{1}, args),
          al_narrow<std::unordered_map<AlSym, AlVal>>(env)
        );
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(v1)) &&
      (!al_is_null(v2)) &&
      al_eq(al_head(v1), want) &&
      al_eq(al_head(v2), want) &&
      (al_tail(v1) == al_tail(v2))) {
      return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else {
      return xan_us_fail(ctx, al_cat("unprovable kind/equal lengths in ", al_str(hd)));
    }
  } else if (al_eq(hd, al_sym("f32-vec-scale")) || al_eq(hd, al_sym("f64-vec-scale"))) {
    const auto want = (al_eq(hd, al_sym("f32-vec-scale")) ? al_sym("f32vec") : al_sym("f64vec"));
    const auto vi = [&]() -> AlVal {
      if (alen == int64_t{2}) {
        return xan_untyped_const_vec_info(
          al_nth(int64_t{0}, args),
          al_narrow<std::unordered_map<AlSym, AlVal>>(env)
        );
      } else {
        return nullptr;
      }
    }();
    const auto k = al_if((alen == int64_t{2}), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
    if ((!al_is_null(vi)) && al_eq(al_head(vi), want) && al_truthy(xan_untyped_f64_lit_p(k))) {
      return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else {
      return xan_us_fail(ctx, al_cat("unprovable kind/float scalar in ", al_str(hd)));
    }
  } else if (al_eq(hd, al_sym("u8-vec-find"))) {
    const auto vi = [&]() -> AlVal {
      if (alen == int64_t{3}) {
        return xan_untyped_const_vec_info(
          al_nth(int64_t{0}, args),
          al_narrow<std::unordered_map<AlSym, AlVal>>(env)
        );
      } else {
        return nullptr;
      }
    }();
    const auto b = al_if((alen == int64_t{3}), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
    const auto s = al_if((alen == int64_t{3}), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; });
    if ((!al_is_null(vi)) &&
      al_eq(al_head(vi), al_sym("u8vec")) &&
      al_is_int(b) &&
      (b >= int64_t{0}) &&
      (b <= int64_t{255}) &&
      al_is_int(s) &&
      (s >= int64_t{0}) &&
      (s <= al_tail(vi))) {
      return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    } else {
      return xan_us_fail(ctx, "unprovable kind/bounds in u8-vec-find");
    }
  } else if (al_truthy(xan_is_typed_vec_op_p(hd))) {
    return xan_us_fail(ctx, al_cat("unverified typed vector op ", al_str(hd)));
  } else if (al_has(fnmap, hd) &&
    (!(al_has(tsigs, hd))) &&
    (!(al_has(sopmap, hd))) &&
    (!(al_has(vmap, hd)))) {
    const auto fd = al_get(fnmap, hd);
    const auto want_n = xan_proper_list_len(al_at_c<1>(fd));
    if (al_truthy(al_at_c<12>(fd))) {
      return xan_us_fail(ctx, al_cat("cannot call variadic &rest function ", al_str(hd)));
    } else if (!(alen == want_n)) {
      return xan_us_fail(ctx, al_cat("arity mismatch calling ", al_str(hd)));
    } else {
      return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx);
    }
  } else {
    return xan_us_fail(
      ctx,
      al_cat("unverified or potentially trapping op (", al_str(hd), " ...) requires type annotations")
    );
  }
}

/// Audit all cond clauses under the untyped safety whitelist.
[[nodiscard]] AlVal xan_untyped_safety_cond(auto cls, auto bvars, auto env, auto tsigs, auto vmap, auto sopmap, auto fnmap, auto ctx) {
  if (al_is_null(cls)) {
    return al_cons(true, nullptr);
  } else {
    return xan_let_ok(
      (r(xan_untyped_safety_list(al_head(cls), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)))(),
      xan_untyped_safety_cond(al_tail(cls), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
    );
  }
}

/// Audit all case branch bodies under the untyped safety whitelist.
[[nodiscard]] AlVal xan_untyped_safety_case(auto cls, auto bvars, auto env, auto tsigs, auto vmap, auto sopmap, auto fnmap, auto ctx) {
  if (al_is_null(cls)) {
    return al_cons(true, nullptr);
  } else {
    return xan_let_ok(
      (r(
        xan_untyped_safety_list(
          al_tail(al_head(cls)),
          bvars,
          env,
          tsigs,
          vmap,
          sopmap,
          fnmap,
          ctx
        )
      ))(),
      xan_untyped_safety_case(al_tail(cls), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
    );
  }
}

/// Audit match :when guards and bodies under the untyped safety whitelist while tracking shadowed pattern variables.
[[nodiscard]] AlVal xan_untyped_safety_match(auto cls, auto bvars, auto env, auto tsigs, auto vmap, auto sopmap, auto fnmap, auto ctx) {
  if (al_is_null(cls)) {
    return al_cons(true, nullptr);
  } else {
    const auto sr = xan_split_match_clause(al_head(cls));
    const auto pvars = xan_pat_var_list(al_at_c<1>(sr), vmap, nullptr);
    const auto bv1 = xan_mod_bind_syms(pvars, bvars);
    const auto env1 = xan_del_syms(pvars, env);
    return xan_let_ok(
      (gr(al_if(al_truthy(al_at_c<2>(sr)), [&]() { return xan_untyped_safety_expr(al_at_c<3>(sr), bv1, env1, tsigs, vmap, sopmap, fnmap, ctx); }, [&]() { return al_cons(true, nullptr); })))(br(xan_untyped_safety_list(al_at_c<4>(sr), bv1, env1, tsigs, vmap, sopmap, fnmap, ctx))),
      xan_untyped_safety_match(al_tail(cls), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
    );
  }
}

/// Verify a law / bidi-law / verify-theorem
[[nodiscard]] AlVal xan_vc_verify_law(auto law_form, auto smap, auto dmap, auto vmap, auto fnmap, auto tsigs, auto cg, auto sopmap, auto tmap, auto norm_amap) {
  const auto lnm = al_nth(int64_t{1}, law_form);
  const auto lvars = al_nth(int64_t{2}, law_form);
  const auto lhs = al_nth(int64_t{3}, law_form);
  const auto rhs = al_nth(int64_t{4}, law_form);
  if (al_truthy(xan_k_check_poly_law(lvars, lhs, rhs))) {
    return al_cons(true, al_cons(int64_t{1}, int64_t{1}));
  } else {
    const auto pkinds = xan_repeat_kind(xan_proper_list_len(lvars), al_sym("int"), nullptr);
    const auto st0 = xan_st_init();
    const auto pv = xan_vc_alloc_params(lvars, pkinds, int64_t{0}, st0, AlMap{}, nullptr, nullptr, nullptr);
    const auto st1 = al_at_c<0>(pv);
    const auto env0 = al_at_c<1>(pv);
    const auto tctx = std::vector<AlVal>{tmap, norm_amap, nullptr, AlMap{}, AlMap{}};
    const auto g0 = std::vector<AlVal>{
      smap,
      dmap,
      vmap,
      fnmap,
      tsigs,
      cg,
      nullptr,
      al_at_c<2>(pv),
      nullptr,
      nullptr,
      int64_t{0},
      sopmap,
      tctx,
    };
    return xan_let_ok(
      (sf(
        xan_vc_prove_pred(
          al_list(al_sym("equal"), lhs, rhs),
          env0,
          xan_st_ev_off(st1),
          g0,
          al_cat("law ", al_str(lnm))
        )
      ))(),
      al_cons(true, al_cons(al_at_c<6>(sf), al_at_c<7>(sf)))
    );
  }
}

/// Build a list repeating a single semantic kind n times (for universally quantified law variables).
[[nodiscard]] AlVal xan_repeat_kind(auto n, auto k, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xan_repeat_kind(al_fx_sub(n, int64_t{1}), k, al_cons(k, acc));
  }
}

/// Return true if any element in a parameter-type list carries an explicit type annotation.
[[nodiscard]] AlVal xan_has_any_nonnull_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (!al_is_null(al_head(xs))) {
    return true;
  } else {
    return xan_has_any_nonnull_p(al_tail(xs));
  }
}

/// Bind a function's explicit type parameters to distinct opaque (tparam . sym) kinds for parametric verification.
[[nodiscard]] AlVal xan_bind_fn_tparams(auto tps, auto m) {
  if (al_is_null(tps)) {
    return m;
  } else {
    return xan_bind_fn_tparams(
      al_tail(tps),
      al_put(m, al_head(tps), al_cons(al_sym("tparam"), al_head(tps)))
    );
  }
}

/// Resolve every parameter type annotation in a typed signature under a type-parameter binding map.
[[nodiscard]] AlVal xan_typed_param_kinds_in(auto ptypes, auto smap, auto dmap, auto tp_bind, auto acc) {
  if (al_is_null(ptypes)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto k = xan_type_kind(al_head(ptypes), smap, dmap, tp_bind);
    if (al_is_null(k)) {
      return al_cons(nullptr, nullptr);
    } else {
      return xan_typed_param_kinds_in(al_tail(ptypes), smap, dmap, tp_bind, al_cons(k, acc));
    }
  }
}

/// Build typed signatures table for all fully-typed pure defuns (reject partially-typed signatures and pure future types!)
/// Build a typed signature vector for a defun; when allow-eff-p is true, also builds signatures for typed !e functions.
[[nodiscard]] AlVal xan_try_build_tsig_core(auto d, auto smap, auto dmap, auto recursion, auto allow_eff_p) {
  const auto nm = al_at_c<0>(d);
  const auto pnames = al_at_c<1>(d);
  const auto ptypes = al_at_c<2>(d);
  const auto ret_ty = al_at_c<3>(d);
  const auto cap_mode = al_at_c<4>(d);
  const auto reqs = al_at_c<6>(d);
  const auto ens = al_at_c<7>(d);
  const auto decs = al_at_c<8>(d);
  const auto fn_tps = al_at_c<10>(d);
  const auto fn_eps = al_at_c<11>(d);
  const auto has_c = ((!al_is_null(reqs)) || (!al_is_null(ens)) || (!al_is_null(decs)));
  const auto has_t = al_or(
    (!al_is_null(ret_ty)),
    [&]() -> AlVal {
      return al_or(
        xan_has_any_nonnull_p(ptypes),
        [&]() -> AlVal {
          return ((!al_is_null(fn_tps)) || (!al_is_null(fn_eps)));
        }
      );
    }
  );
  if (((!al_truthy(allow_eff_p)) && al_eq(cap_mode, al_sym("effect"))) ||
    (!(al_truthy(has_c) || al_truthy(has_t)))) {
    return al_cons(true, nullptr);
  } else if (al_truthy(al_at_c<12>(d))) {
    return al_cons(nullptr, al_cat("Verification error in ", al_str(nm), ": variadic &rest function is not modeled in pure verification (fails closed)"));
  } else if (((!al_is_null(ret_ty)) &&
      al_truthy(xan_type_mentions_future_p(ret_ty, smap, dmap, AlMap{}))) ||
    al_truthy(xan_type_list_mentions_future_p(ptypes, smap, dmap, AlMap{}))) {
    return al_cons(nullptr, al_cat("Verification error in ", al_str(nm), ": future / (future T) is impure concurrency and fails closed in pure verification"));
  } else {
    const auto tp_bind = al_if(al_is_null(fn_tps), [&]() { return nullptr; }, [&]() { return xan_bind_fn_tparams(fn_tps, AlMap{}); });
    const auto ret_k = al_if(al_is_null(ret_ty), [&]() { return nullptr; }, [&]() { return xan_type_kind(ret_ty, smap, dmap, tp_bind); });
    const auto pkr = xan_typed_param_kinds_in(ptypes, smap, dmap, tp_bind, nullptr);
    if (al_is_null(ret_k) || al_is_null(al_head(pkr))) {
      return al_cons(nullptr, al_cat("Verification error in ", al_str(nm), ": cannot verify contract or partially-typed/unmodeled signature"));
    } else {
      const auto kind = al_get(recursion, nm);
      return al_cons(true, std::vector<AlVal>{
        pnames,
        al_tail(pkr),
        ret_k,
        reqs,
        ens,
        decs,
        (al_eq(kind, al_sym("self")) || al_eq(kind, al_sym("mutual"))),
        al_eq(kind, al_sym("mutual")),
        fn_tps,
        ptypes,
        ret_ty,
      });
    }
  }
}

/// Build a typed signature vector for a pure defun, skipping effectful and untyped functions.
[[nodiscard]] AlVal xan_try_build_tsig(auto d, auto smap, auto dmap, auto recursion) {
  return xan_try_build_tsig_core(d, smap, dmap, recursion, nullptr);
}

/// Build the verified typed-signature table for all fully-typed pure defuns, rejecting partially-typed signatures.
[[nodiscard]] AlVal xan_build_tsigs(auto defuns, auto smap, auto dmap, auto recursion, auto tsigs) {
  if (al_is_null(defuns)) {
    return al_cons(true, tsigs);
  } else {
    const auto d = al_head(defuns);
    return xan_let_ok(
      (r(xan_try_build_tsig(d, smap, dmap, recursion)))(),
      [&]() -> AlVal {
        const auto tsigs1 = al_if(al_is_null(r), [&]() { return tsigs; }, [&]() { return al_put(tsigs, al_at_c<0>(d), r); });
        return xan_build_tsigs(al_tail(defuns), smap, dmap, recursion, tsigs1);
      }()
    );
  }
}

/// Audit all pure defuns for purity, caps, hygiene, typed bind/lambda, and match exhaustiveness (and validate typed bind/lambda in effectful bodies).
[[nodiscard]] AlVal xan_audit_all_defuns(auto defuns, auto allowed, auto effects, auto dmap, auto smap, auto vmap, auto tmap, auto norm_amap) {
  if (al_is_null(defuns)) {
    return al_cons(true, nullptr);
  } else {
    const auto d = al_head(defuns);
    const auto nm = al_at_c<0>(d);
    const auto cap_mode = al_at_c<4>(d);
    const auto name = al_str(nm);
    const auto tctx = std::vector<AlVal>{
      tmap,
      norm_amap,
      xan_mod_bind_syms(al_at_c<10>(d), AlMap{}),
      xan_mod_bind_syms(al_at_c<11>(d), AlMap{}),
    };
    if (al_eq(cap_mode, al_sym("effect"))) {
      return xan_let_ok(
        (_er(
          xan_audit_eff_expr_list(
            al_at_c<9>(d),
            xan_mod_bind_syms(al_at_c<1>(d), AlMap{}),
            tctx,
            name
          )
        ))(),
        xan_audit_all_defuns(
          al_tail(defuns),
          allowed,
          effects,
          dmap,
          smap,
          vmap,
          tmap,
          norm_amap
        )
      );
    } else if (al_truthy(al_at_c<12>(d))) {
      return al_cons(nullptr, al_cat("Verification error in ", name, ": variadic &rest function is not modeled in pure verification (fails closed)"));
    } else {
      const auto bnd = xan_mod_bind_syms(al_at_c<1>(d), AlMap{});
      const auto reqs = al_at_c<6>(d);
      const auto ens = al_at_c<7>(d);
      const auto decs = al_at_c<8>(d);
      const auto empty = al_cons(true, nullptr);
      return xan_let_ok(
        (r1(
          [&]() -> AlVal {
            if (al_is_null(reqs)) {
              return empty;
            } else {
              return xan_audit_expr_list(
                reqs,
                bnd,
                al_cat("requires of ", name),
                allowed,
                effects,
                dmap,
                smap,
                vmap,
                tctx
              );
            }
          }()
        ))(r2(
          [&]() -> AlVal {
            if (al_is_null(ens)) {
              return empty;
            } else {
              return xan_audit_expr_list(
                ens,
                al_put(bnd, al_sym("result"), true),
                al_cat("ensures of ", name),
                allowed,
                effects,
                dmap,
                smap,
                vmap,
                tctx
              );
            }
          }()
        ), r3(
          [&]() -> AlVal {
            if (al_is_null(decs)) {
              return empty;
            } else {
              return xan_audit_expr_list(
                decs,
                bnd,
                al_cat("decreases of ", name),
                allowed,
                effects,
                dmap,
                smap,
                vmap,
                tctx
              );
            }
          }()
        ), r4(xan_audit_expr_list(al_at_c<9>(d), bnd, name, allowed, effects, dmap, smap, vmap, tctx))),
        xan_audit_all_defuns(
          al_tail(defuns),
          allowed,
          effects,
          dmap,
          smap,
          vmap,
          tmap,
          norm_amap
        )
      );
    }
  }
}

/// Audit all top-level law/bidi-law/verify-theorem forms for duplicate names, purity, and hygiene.
[[nodiscard]] AlVal xan_audit_all_laws(auto laws, auto allowed, auto effects, auto dmap, auto smap, auto vmap, auto seen, auto tmap, auto norm_amap) {
  if (al_is_null(laws)) {
    return al_cons(true, nullptr);
  } else {
    const auto f = al_head(laws);
    const auto name = al_nth(int64_t{1}, f);
    const auto lnm = al_str(name);
    const auto bnd = xan_mod_bind_syms(al_nth(int64_t{2}, f), AlMap{});
    const auto tctx = std::vector<AlVal>{tmap, norm_amap, AlMap{}, AlMap{}};
    if (al_has(seen, name)) {
      return al_cons(nullptr, al_cat("Duplicate law name '", lnm, "'"));
    } else {
      return xan_let_ok(
        (r1(
          xan_audit_expr(
            al_nth(int64_t{3}, f),
            bnd,
            al_cat("law ", lnm),
            allowed,
            effects,
            dmap,
            smap,
            vmap,
            tctx
          )
        ))(r2(
          xan_audit_expr(
            al_nth(int64_t{4}, f),
            bnd,
            al_cat("law ", lnm),
            allowed,
            effects,
            dmap,
            smap,
            vmap,
            tctx
          )
        )),
        xan_audit_all_laws(
          al_tail(laws),
          allowed,
          effects,
          dmap,
          smap,
          vmap,
          al_put(seen, name, true),
          tmap,
          norm_amap
        )
      );
    }
  }
}

/// Verify every pure defun (full certifying VC verification for typed defuns; fail-closed whitelist for untyped).
[[nodiscard]] AlVal xan_verify_all_defuns(auto defuns, auto smap, auto dmap, auto vmap, auto fnmap, auto tsigs, auto cg, auto sopmap, auto recursion, auto tmap, auto norm_amap, auto specs, auto vcs, auto certs) {
  if (al_is_null(defuns)) {
    return al_cons(true, std::vector<AlVal>{specs, vcs, certs});
  } else {
    const auto d = al_head(defuns);
    const auto nm = al_at_c<0>(d);
    const auto cap_mode = al_at_c<4>(d);
    if (al_eq(cap_mode, al_sym("effect"))) {
      return xan_verify_all_defuns(
        al_tail(defuns),
        smap,
        dmap,
        vmap,
        fnmap,
        tsigs,
        cg,
        sopmap,
        recursion,
        tmap,
        norm_amap,
        specs,
        vcs,
        certs
      );
    } else if (al_has(tsigs, nm)) {
      return xan_let_ok(
        (res(
          xan_vc_verify_typed_defun(
            d,
            al_get(tsigs, nm),
            smap,
            dmap,
            vmap,
            fnmap,
            tsigs,
            cg,
            sopmap,
            tmap,
            norm_amap
          )
        ))(),
        xan_verify_all_defuns(
          al_tail(defuns),
          smap,
          dmap,
          vmap,
          fnmap,
          tsigs,
          cg,
          sopmap,
          recursion,
          tmap,
          norm_amap,
          al_if(al_truthy(al_at_c<0>(res)), [&]() { return al_fx_add(specs, int64_t{1}); }, [&]() { return specs; }),
          al_fx_add(vcs, al_at_c<1>(res)),
          al_fx_add(certs, al_at_c<2>(res))
        )
      );
    } else {
      const auto known = al_get(recursion, nm);
      const auto outgoing = al_if(al_is_null(known), [&]() { return al_get(cg, nm); }, [&]() { return nullptr; });
      const auto direct_self = al_member(nm, outgoing);
      const auto next = al_if((al_is_null(outgoing) || al_truthy(direct_self)), [&]() { return recursion; }, [&]() { return xan_cg_scan_root(nm, outgoing, cg, recursion); });
      const auto kind = al_if(al_is_null(known), [&]() { return al_get(next, nm); }, [&]() { return known; });
      if (al_truthy(direct_self) || al_eq(kind, al_sym("self")) || al_eq(kind, al_sym("mutual"))) {
        return al_cons(nullptr, al_cat("Verification error in ", al_str(nm), ": recursive untyped pure function is not supported (add type annotations and decreases/ADT measure)"));
      } else {
        const auto bvars = xan_mod_bind_syms(al_at_c<1>(d), AlMap{});
        return xan_let_ok(
          (sr(
            xan_untyped_safety_list(
              al_at_c<9>(d),
              bvars,
              AlMap{},
              tsigs,
              vmap,
              sopmap,
              fnmap,
              al_str(nm)
            )
          ))(),
          xan_verify_all_defuns(
            al_tail(defuns),
            smap,
            dmap,
            vmap,
            fnmap,
            tsigs,
            cg,
            sopmap,
            next,
            tmap,
            norm_amap,
            specs,
            vcs,
            certs
          )
        );
      }
    }
  }
}

/// Verify every law, bidi-law, and verify-theorem via kernel polynomial equality or certifying LIA/CC VCs.
[[nodiscard]] AlVal xan_verify_all_laws(auto laws, auto smap, auto dmap, auto vmap, auto fnmap, auto tsigs, auto cg, auto sopmap, auto tmap, auto norm_amap, auto lcnt, auto vcs, auto certs) {
  if (al_is_null(laws)) {
    return al_cons(true, std::vector<AlVal>{lcnt, vcs, certs});
  } else {
    return xan_let_ok(
      (vr(
        xan_vc_verify_law(
          al_head(laws),
          smap,
          dmap,
          vmap,
          fnmap,
          tsigs,
          cg,
          sopmap,
          tmap,
          norm_amap
        )
      ))(),
      xan_verify_all_laws(
        al_tail(laws),
        smap,
        dmap,
        vmap,
        fnmap,
        tsigs,
        cg,
        sopmap,
        tmap,
        norm_amap,
        al_fx_add(lcnt, int64_t{1}),
        al_fx_add(vcs, al_head(vr)),
        al_fx_add(certs, al_tail(vr))
      )
    );
  }
}

/// Normalize one struct/defstruct form's parenthesized field list `(struct S ((f T) ...))` (as emitted by the
/// `newtype` macro) into the flat `(struct S (f T) ...)` shape, mirroring the compiler's field-list reader.
[[nodiscard]] AlVal xan_norm_struct_form(auto f) {
  if (al_is_pair(f) &&
    (al_eq(al_head(f), al_sym("struct")) || al_eq(al_head(f), al_sym("defstruct"))) &&
    al_is_pair(al_tail(f)) &&
    al_is_pair(al_tail(al_tail(f))) &&
    al_is_null(al_tail(al_tail(al_tail(f))))) {
    const auto f0 = al_head(al_tail(al_tail(f)));
    if (al_is_pair(f0) && al_truthy(xan_proper_list_p(f0)) && al_is_pair(al_head(f0))) {
      return al_cons(al_head(f), al_cons(al_head(al_tail(f)), f0));
    } else {
      return f;
    }
  } else {
    return f;
  }
}

/// Apply xan-norm-struct-form to every top-level form and to every form directly inside a module body.
[[nodiscard]] AlVal xan_norm_struct_forms(auto forms, auto acc) {
  if (!al_is_pair(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    return xan_norm_struct_forms(
      al_tail(forms),
      al_cons([&]() -> AlVal {
        if (al_is_pair(f) &&
          al_eq(al_head(f), al_sym("module")) &&
          al_is_pair(al_tail(f)) &&
          al_truthy(xan_proper_list_p(f))) {
          return al_cons(al_sym("module"), al_cons(al_head(al_tail(f)), xan_norm_struct_forms(al_tail(al_tail(f)), nullptr)));
        } else {
          return xan_norm_struct_form(f);
        }
      }(), acc)
    );
  }
}

/// Compiler match semantics: a bare top-level `else` clause head is the non-binding catch-all, so it is rewritten to
/// `_` once up front and every later pattern pass treats any remaining `else` as an ordinary binder.
[[nodiscard]] AlVal xan_mnorm_clauses(auto cls, auto racc) {
  if (al_is_null(cls)) {
    return al_cons(true, al_reverse(racc));
  } else if (!al_is_pair(cls)) {
    return al_cons(true, xan_rev_append(racc, cls));
  } else if (al_is_pair(al_head(cls)) &&
    al_is_sym(al_head(al_head(cls))) &&
    (!al_is_null(al_head(al_head(cls)))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(cls)))), "else")) {
    return xan_mnorm_clauses(
      al_tail(cls),
      al_cons(al_cons(al_sym("_"), al_tail(al_head(cls))), racc)
    );
  } else {
    return xan_mnorm_clauses(al_tail(cls), al_cons(al_head(cls), racc));
  }
}

/// Normalizes the clause heads of one `match`/`recv-match` form.
[[nodiscard]] AlVal xan_mnorm_match_form(auto e) {
  if (al_eq(al_head(e), al_sym("recv-match"))) {
    return xan_let_ok(
      (ncls(xan_mnorm_clauses(al_tail(e), nullptr)))(),
      al_cons(true, al_cons(al_head(e), ncls))
    );
  } else if (al_is_pair(al_tail(e))) {
    return xan_let_ok(
      (ncls(xan_mnorm_clauses(al_tail(al_tail(e)), nullptr)))(),
      al_cons(true, al_cons(al_head(e), al_cons(al_head(al_tail(e)), ncls)))
    );
  } else {
    return al_cons(true, e);
  }
}

/// Explicit-stack rewriter applying `xan-mnorm-match-form` to every `match`/`recv-match` in an expression tree;
/// quoted data is left untouched. Returns `(t . expr)`.
[[nodiscard]] AlVal xan_mnorm_eval(auto e, auto kstk) {
  if ((!al_is_pair(e)) ||
    (!al_truthy(xan_proper_list_p(e))) ||
    al_eq(al_head(e), al_sym("quote")) ||
    al_eq(al_head(e), al_sym("__xa_vec_lit")) ||
    al_eq(al_head(e), al_sym("__xan_float")) ||
    al_eq(al_head(e), al_sym("quasiquote"))) {
    return xan_mnorm_cont(al_cons(true, e), kstk);
  } else {
    const auto r = al_if((al_eq(al_head(e), al_sym("match")) || al_eq(al_head(e), al_sym("recv-match"))), [&]() { return xan_mnorm_match_form(e); }, [&]() { return al_cons(true, e); });
    if (al_is_null(al_head(r))) {
      return r;
    } else {
      return xan_mnorm_eval(
        al_head(al_tail(r)),
        al_cons(std::vector<AlVal>{nullptr, al_tail(al_tail(r))}, kstk)
      );
    }
  }
}

/// Continuation step of `xan-mnorm-eval` rebuilding normalized lists bottom-up.
[[nodiscard]] AlVal xan_mnorm_cont(auto res, auto kstk) {
  if (al_is_null(al_head(res))) {
    return res;
  } else if (al_is_null(kstk)) {
    return res;
  } else {
    const auto fr = al_head(kstk);
    const auto done = al_cons(al_tail(res), al_at_c<0>(fr));
    const auto todo = al_at_c<1>(fr);
    if (al_is_null(todo)) {
      return xan_mnorm_cont(al_cons(true, al_reverse(done)), al_tail(kstk));
    } else {
      return xan_mnorm_eval(
        al_head(todo),
        al_cons(std::vector<AlVal>{done, al_tail(todo)}, al_tail(kstk))
      );
    }
  }
}

/// Most files have no match syntax; skip the rebuilding traversal unless a match head may be present.
// local
[[nodiscard]] bool xan_mnorm_needed_p(auto e, std::vector<AlVal> pending) {
  if (al_is_pair(e)) {
    const auto hd = al_head(e);
    return (al_eq(hd, al_sym("match")) ||
      al_eq(hd, al_sym("recv-match")) ||
      xan_mnorm_needed_p(hd, al_cons(al_tail(e), pending)));
  } else if (al_list_empty(pending)) {
    return false;
  } else {
    return xan_mnorm_needed_p(al_head(pending), al_tail(pending));
  }
}

