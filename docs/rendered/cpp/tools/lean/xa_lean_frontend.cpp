// [Alien pure view (cpp) | 203 fns, 0 structs | 7 effectful]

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
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
inline AlVal al_unquote_splice(AlVal x) { return x; }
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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline AlVal al_parse_lisp(const std::string&) { return {}; }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline AlVal al_print_err(const AlVal&) { return nullptr; }
inline int64_t al_sys_time_ns() { return 0; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }

// Alien `int` is an exact integer; this C++20 view spells it as 64-bit AlInt: int arithmetic is checked and
// throws std::overflow_error past the int64_t range, as does evaluating an integer literal beyond it.
using AlInt = int64_t;

/// Type aliases for common Alien-to-Lean extractor container, result, and predicate shapes.
using XalStrList = std::vector<std::string>;

using XalSymList = std::vector<AlSym>;

using XalStrMap = std::unordered_map<std::string, std::string>;

using XalStrSet = std::unordered_map<std::string, bool>;

using XalSymSet = std::unordered_map<AlSym, bool>;

using XalSymUSet = std::unordered_map<AlSym, bool>;

using XalSymIntUMap = std::unordered_map<AlSym, int64_t>;

using XalSymAnyUMap = std::unordered_map<AlSym, AlVal>;

using XalSymListUMap = std::unordered_map<AlSym, std::vector<AlSym>>;

using XalStrPair = std::pair<std::string, std::string>;

using XalResPair = std::pair<bool, AlVal>;

template <typename A = AlVal>
using XalRes = std::pair<bool, A>;

template <typename A = AlVal>
using XalPred = std::function<bool(A)>;

[[nodiscard]] AlVal xal_opt_types_aval_guard_supported_p(auto tys);
[[nodiscard]] AlVal xal_pure_add_pat_vars(auto pat, auto bnd, auto vmap);
[[nodiscard]] AlVal xal_key_size(auto expr, auto bnd, auto budget);
[[nodiscard]] AlVal xal_check_pure_call_forms(auto hd, auto expr, auto bnd, auto rem, auto ctx, auto allowed, auto effects, auto vmap, auto tmap, auto epset);
[[nodiscard]] AlVal xal_check_pure_regular_call(auto hd, auto expr, auto bnd, auto rem, auto ctx, auto allowed, auto effects, auto vmap, auto tmap, auto epset);
[[nodiscard]] AlVal xal_check_expr_pure_loop(auto stk, auto ctx, auto allowed, auto effects, auto vmap, auto tmap, auto epset);
[[nodiscard]] AlVal xal_unbang_type_str(auto sym);
[[nodiscard]] AlVal xal_known_type_sym_p(auto sym);
[[nodiscard]] XalStrList xal_data_ctor_names(int64_t n, int64_t i, XalStrList acc);
[[nodiscard]] std::string xal_data_ctor_lets(XalStrList names, XalStrList es);
[[nodiscard]] AlVal xal_arrow_sym_p(auto x);
[[nodiscard]] AlVal xal_type_pure_ok_p(auto ty);
[[nodiscard]] AlVal xal_opt_types_pure_ok_p(auto tys);
[[nodiscard]] AlVal xal_type_expr_p_with_eff(auto expr, auto tmap, auto epset, auto allow_bang, auto in_arg);
[[nodiscard]] AlVal xal_rest_list_type_p(auto ty, auto tmap, auto epset);
[[nodiscard]] int64_t xal_last_slash_loop(std::string s, int64_t i, int64_t last);
[[nodiscard]] AlVal xal_tmap_with_tparams(auto tmap, auto tps);
[[nodiscard]] AlVal xal_check_opt_types_valid_eff_p(auto tys, auto tmap, auto epset, auto allow_bang, auto in_arg);
[[nodiscard]] AlVal xal_ta_subst_eff(auto eff, auto subst);
[[nodiscard]] AlVal xal_canon_prim_type_expr(auto ty);

/// Hygienic Result short-circuiting binders for (cons t val) / (cons nil err)
// macro
[[nodiscard]] AlVal xal_let_ok(auto bnds, const std::vector<AlVal>& body) {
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
          sexp(al_sym("xal-let-ok"), al_unquote(al_tail(bnds)), al_unquote_splice(body))
        )
      )
    ));
  }
}

/// Short-circuiting Result binder that maps the first error through err-fn before aborting.
// macro
[[nodiscard]] AlVal xal_let_ok_or(auto err_fn, auto bnds, const std::vector<AlVal>& body) {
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
        sexp(al_unquote(err_fn), sexp(al_sym("cdr"), al_sym("res#"))),
        sexp(
          al_sym("let"),
          sexp(sexp(al_unquote(al_head(b)), sexp(al_sym("cdr"), al_sym("res#")))),
          sexp(
            al_sym("xal-let-ok-or"),
            al_unquote(err_fn),
            al_unquote(al_tail(bnds)),
            al_unquote_splice(body)
          )
        )
      )
    ));
  }
}

/// Short-circuiting Result binder that collapses any error pair into nil for optional parsers.
// macro
[[nodiscard]] AlVal xal_let_ok_nil(auto bnds, const std::vector<AlVal>& body) {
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
        nullptr,
        sexp(
          al_sym("let"),
          sexp(sexp(al_unquote(al_head(b)), sexp(al_sym("cdr"), al_sym("res#")))),
          sexp(al_sym("xal-let-ok-nil"), al_unquote(al_tail(bnds)), al_unquote_splice(body))
        )
      )
    ));
  }
}

/// Discovered pure macros (via alien-fmt --discover-macros)
/// Checks whether an AST/IR node pair starts with the given tag symbol.
// macro
[[nodiscard]] AlVal xaln_tag_p(auto node, auto tag) {
  return al_quasiquote(sexp(al_sym("eq"), sexp(al_sym("car"), al_unquote(node)), al_unquote(tag)));
}

/// Emits a typed Lean binary-operator application when both operands match expected scalar types.
// macro
[[nodiscard]] AlVal xaln_emit_binop(auto e0, auto e1, auto t0, auto t1, auto ret_ty, auto pfx) {
  return al_quasiquote(sexp(
    al_sym("let*"),
    sexp(sexp(al_sym("v0#"), al_unquote(e0)), sexp(al_sym("v1#"), al_unquote(e1))),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("not"), sexp(al_sym("null"), al_sym("v0#"))),
        sexp(al_sym("not"), sexp(al_sym("null"), al_sym("v1#"))),
        sexp(al_sym("xaln-tag-p"), al_sym("v0#"), al_unquote(t0)),
        sexp(al_sym("xaln-tag-p"), al_sym("v1#"), al_unquote(t1))
      ),
      sexp(
        al_sym("cons"),
        al_unquote(ret_ty),
        sexp(
          al_sym("cat"),
          al_unquote(pfx),
          sexp(al_sym("cdr"), al_sym("v0#")),
          " ",
          sexp(al_sym("cdr"), al_sym("v1#")),
          ")"
        )
      ),
      nullptr
    )
  ));
}

/// Discards an error message and returns the empty failure sentinel (nil . nil).
[[nodiscard]] std::pair<bool, AlVal> xal_fail_cons([[maybe_unused]] auto _msg) {
  return std::pair<bool, AlVal>{nullptr, nullptr};
}

/// Packs an extraction failure message into a 3-slot result vector for callers expecting a triple.
[[nodiscard]] std::vector<AlVal> xal_fail_vec3(std::string msg) {
  return std::vector<AlVal>{nullptr, msg, nullptr};
}

/// Writes a string to stdout, stripping a trailing newline because Alien's print appends one.
// effects: !io
[[nodiscard]] AlVal xal_write_stdout(std::string s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return nullptr;
  } else if (al_at(s, int64_t{-1}) == int64_t{10}) {
    return al_print(al_sub(s, int64_t{0}, al_fx_sub(n, int64_t{1})));
  } else {
    return al_print(s);
  }
}

/// Writes diagnostics to stderr when /dev/stderr exists, falling back to stdout otherwise.
// effects: (!io !fs)
[[nodiscard]] AlVal xal_write_stderr(std::string s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return nullptr;
  } else if (!al_is_null(al_sys_stat("/dev/stderr"))) {
    if (al_at(s, int64_t{-1}) == int64_t{10}) {
      return al_print_err(al_sub(s, int64_t{0}, al_fx_sub(n, int64_t{1})));
    } else {
      return al_print_err(s);
    }
  } else {
    return xal_write_stdout(s);
  }
}

/// Prints a prefixed alien-lean error diagnostic to stderr and returns the specified exit status.
// effects: (!io !fs)
[[nodiscard]] int64_t xal_err_code(std::string msg, int64_t code) {
  (void)(xal_write_stderr(al_cat("alien-lean: error: ", msg, "\n")));
  return code;
}

/// Prints a prefixed alien-lean error diagnostic to stderr and returns exit code 1.
// effects: (!io !fs)
[[nodiscard]] int64_t xal_err(std::string msg) {
  return xal_err_code(msg, int64_t{1});
}

/// Returns the smaller of two fixnums.
[[nodiscard]] int64_t xal_min2(int64_t a, int64_t b) {
  if (a < b) {
    return a;
  } else {
    return b;
  }
}

/// Tail-recursively prepends a reversed list onto a tail list without stack growth.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xal_rev_append(std::vector<A> rxs, std::vector<A> tail) {
  if (al_list_empty(rxs)) {
    return tail;
  } else {
    return xal_rev_append(al_tail(rxs), al_cons(al_head(rxs), tail));
  }
}

/// Concatenates two lists in linear time using tail-recursive reversal.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xal_append_fast(std::vector<A> xs, std::vector<A> ys) {
  return xal_rev_append(al_reverse(xs), ys);
}

/// Tail-recursively checks that every element of a list satisfies a predicate function.
template <typename A = AlVal>
[[nodiscard]] bool xal_list_all_p(XalPred<A> pred, std::vector<A> xs) {
  if (al_list_empty(xs)) {
    return true;
  } else if (al_truthy(pred(al_head(xs)))) {
    return xal_list_all_p(pred, al_tail(xs));
  } else {
    return false;
  }
}

/// Tail-recursively maps a function over a list into a reversed accumulator.
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] std::vector<B> xal_list_map_rev(std::type_identity_t<std::function<B(A)>> f, std::vector<A> xs, std::vector<B> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else {
    return xal_list_map_rev(f, al_tail(xs), al_cons(f(al_head(xs)), acc));
  }
}

/// Maps a pure function over a list in linear time preserving element order.
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] std::vector<B> xal_list_map(std::type_identity_t<std::function<B(A)>> f, std::vector<A> xs) {
  return xal_list_map_rev(f, xs, {});
}

/// Tail-recursively counts elements of a proper list, returning -1 if an improper tail is encountered.
[[nodiscard]] int64_t xal_proper_list_len_loop(AlVal xs, int64_t acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (al_is_pair(xs)) {
    return xal_proper_list_len_loop(al_tail(xs), al_fx_add(acc, int64_t{1}));
  } else {
    return int64_t{-1};
  }
}

/// Returns the length of a proper list, or -1 for dotted/non-list values.
[[nodiscard]] int64_t xal_proper_list_len(AlVal xs) {
  return xal_proper_list_len_loop(xs, int64_t{0});
}

/// Tests whether a value is a nil-terminated proper list.
[[nodiscard]] bool xal_proper_list_p(AlVal xs) {
  return (xal_proper_list_len(xs) >= int64_t{0});
}

/// Validates that a value is a proper list whose elements are all symbols (e.g. law binder lists).
[[nodiscard]] bool xal_all_symbols_p(AlVal xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && al_is_sym(al_head(xs))) {
    return xal_all_symbols_p(al_tail(xs));
  } else {
    return false;
  }
}

/// Checks the 5-element syntactic shape of law/bidi-law/verify-theorem forms before purity checking.
[[nodiscard]] AlVal xal_law_form_valid_p(auto f) {
  return ((xal_proper_list_len(f) == int64_t{5}) &&
    al_is_sym(al_head(al_tail(f))) &&
    (!al_is_null(al_head(al_tail(f)))) &&
    (!(al_eq(al_head(al_tail(f)), true))) &&
    xal_all_symbols_p(al_nth(int64_t{2}, f)));
}

/// Builds a uniform error result for syntactically invalid law or verify-theorem declarations.
[[nodiscard]] AlVal xal_malformed_law(auto f) {
  return al_cons(nullptr, al_cat("Malformed ", al_str(al_head(f)), ": expected (name (vars...) lhs rhs)"));
}

/// Computes non-negative elapsed milliseconds since a monotonic nanosecond timestamp.
// effects: !io
[[nodiscard]] AlVal xal_ms_since(auto t0) {
  const auto dt = (al_sys_time_ns() - t0);
  if (dt < int64_t{0}) {
    return int64_t{0};
  } else {
    return al_div(dt, int64_t{1000000});
  }
}

/// Formats a nanosecond duration as rounded milliseconds with one decimal digit for CLI timing logs.
[[nodiscard]] AlVal xal_format_ms(auto dt_ns) {
  const auto safe_dt = al_if((dt_ns < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return dt_ns; });
  const auto tenths = al_div((safe_dt + int64_t{50000}), int64_t{100000});
  const auto whole = al_div(tenths, int64_t{10});
  const auto frac = al_mod(tenths, int64_t{10});
  return al_cat(al_str(whole), ".", al_str(frac));
}

/// Checks via guarded sys-stat that a path exists and is a regular file (S_IFREG), failing closed on EACCES/ELOOP/FIFO.
// effects: (!fs-ro !try)
[[nodiscard]] bool xal_regular_file_p(std::string path) {
  const auto sr = al_try([=]() -> AlVal {
    return al_sys_stat(path);
  });
  const auto st = al_if((al_is_vec(sr) && al_eq(al_at_c<0>(sr), al_sym("ok"))), [&]() { return al_at_c<1>(sr); }, [&]() { return nullptr; });
  return ((!al_is_null(st)) && ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768}));
}

/// Checks via guarded sys-stat that a path is a regular file (S_IFREG) with any POSIX execute permission bit (0o111) set.
// effects: (!fs-ro !try)
[[nodiscard]] bool xal_executable_p(std::string path) {
  const auto sr = al_try([=]() -> AlVal {
    return al_sys_stat(path);
  });
  const auto st = al_if((al_is_vec(sr) && al_eq(al_at_c<0>(sr), al_sym("ok"))), [&]() { return al_at_c<1>(sr); }, [&]() { return nullptr; });
  return ((!al_is_null(st)) &&
    ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768}) &&
    (!((al_nth(int64_t{2}, st) & int64_t{73}) == int64_t{0})));
}

/// Scans backwards to strip trailing ASCII space, tab, CR, and LF bytes from a string.
[[nodiscard]] std::string xal_trim_ws_right(std::string s, int64_t i) {
  if (i <= int64_t{0}) {
    return "";
  } else {
    const auto c = al_at(s, al_fx_sub(i, int64_t{1}));
    if ((c == int64_t{32}) || (c == int64_t{10}) || (c == int64_t{13}) || (c == int64_t{9})) {
      return xal_trim_ws_right(s, al_fx_sub(i, int64_t{1}));
    } else {
      return al_sub(s, int64_t{0}, i);
    }
  }
}

/// Trims trailing ASCII whitespace from a string.
[[nodiscard]] std::string xal_trim_right(std::string s) {
  return xal_trim_ws_right(s, al_len(s));
}

/// Tail-recursively counts newline bytes in a string using fast byte-search scans.
[[nodiscard]] int64_t xal_count_lines_loop(std::string s, int64_t i, int64_t n, int64_t acc) {
  const auto hit = al_bytes_find_byte(s, i, int64_t{10});
  if (hit < int64_t{0}) {
    return acc;
  } else {
    return xal_count_lines_loop(s, al_fx_add(hit, int64_t{1}), n, al_fx_add(acc, int64_t{1}));
  }
}

/// Counts display lines in emitted Lean source, counting a non-newline-terminated final line.
[[nodiscard]] int64_t xal_count_lines(std::string s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return int64_t{0};
  } else {
    const auto nls = xal_count_lines_loop(s, int64_t{0}, n, int64_t{0});
    if (al_at(s, al_fx_sub(n, int64_t{1})) == int64_t{10}) {
      return nls;
    } else {
      return al_fx_add(nls, int64_t{1});
    }
  }
}

/// Reports whether a string contains a literal byte substring.
[[nodiscard]] bool xal_str_contains_p(std::string hay, std::string needle) {
  return (al_string_find(hay, needle, int64_t{0}) >= int64_t{0});
}

/// Reports whether a string starts with a given literal byte prefix.
[[nodiscard]] bool xal_str_starts_with_p(std::string s, std::string pfx) {
  return al_string_eq_at(s, int64_t{0}, pfx);
}

/// Joins Lean source fragments in one allocation without building an interleaved list.
[[nodiscard]] std::string xal_join(XalStrList items, std::string sep) {
  return al_string_join(items, sep);
}

/// Walks a vector backwards to construct its element list in original order.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xal_vec_to_list_loop(std::vector<A> v, int64_t i, std::vector<A> acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    return xal_vec_to_list_loop(v, al_fx_sub(i, int64_t{1}), al_cons(al_at(v, i), acc));
  }
}

/// Converts a vector into a proper list for uniform AST traversal.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xal_vec_to_list(std::vector<A> v) {
  return xal_vec_to_list_loop(v, al_fx_sub(al_len(v), int64_t{1}), {});
}

/// Source reader.  The extractor MUST read a program exactly as the compiler does, so it uses the builtin `parse-lisp`
/// (the compiler's own reader: `|...|` escaped symbols, string escapes, `#(..)`, quote/quasiquote chains, dotted tails,
/// ASCII case folding of symbols) instead of a private re-implementation; a re-implementation drifted (it did not know
/// `|"|`, so `(quote |"|)` read as two atoms and a one-argument `eq` was extracted).  Guarded parsing uses pure `try-parse-lisp`.
/// f64 values have no faithful Lean model (a Lean Float is not the runtime's IEEE double under every operation and the
/// printed form is only opaque), so a float literal anywhere in a program -- code or quoted data -- is rejected here
/// rather than modelled as exact.  (`|1.5|` is a symbol, not a float literal, and is accepted.)
/// Checks that every byte in a string slice is an ASCII decimal digit.
[[nodiscard]] bool xal_all_digits(std::string s, int64_t idx, int64_t n) {
  if (idx >= n) {
    return true;
  } else {
    const auto cc = al_at(s, idx);
    if ((cc < int64_t{48}) || (cc > int64_t{57})) {
      return false;
    } else {
      return xal_all_digits(s, al_fx_add(idx, int64_t{1}), n);
    }
  }
}

/// Recognizes signed or unsigned base-10 integer spellings to distinguish exact ints from floats.
[[nodiscard]] bool xal_is_int_str(std::string s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return false;
  } else {
    const auto c0 = al_at_c<0>(s);
    if ((c0 == int64_t{45}) && (n > int64_t{1})) {
      return xal_all_digits(s, int64_t{1}, n);
    } else {
      return xal_all_digits(s, int64_t{0}, n);
    }
  }
}

/// Iteratively walks parsed S-expressions and vectors to detect any unmodelled f64 literal.
[[nodiscard]] bool xal_has_f64_p(std::vector<AlVal> stk) {
  if (al_list_empty(stk)) {
    return false;
  } else {
    const auto x = al_head(stk);
    const auto rest = al_tail(stk);
    if (al_is_f64(x)) {
      return true;
    } else if (al_is_pair(x)) {
      return xal_has_f64_p(al_cons(al_head(x), al_cons(al_tail(x), rest)));
    } else if (al_is_vec(x)) {
      return xal_has_f64_p(xal_rev_append(al_reverse(xal_vec_to_list(x)), rest));
    } else {
      return xal_has_f64_p(rest);
    }
  }
}

/// Tests whether a byte is a UTF-8 continuation byte (0x80..0xBF).
[[nodiscard]] bool xal_utf8_cont_p(int64_t b) {
  return ((b >= int64_t{128}) && (b <= int64_t{191}));
}

/// Lean reads its source as UTF-8 and silently turns every invalid byte sequence into U+FFFD, so a literal is
/// modelled faithfully only when bytes [i, n) are strict RFC 3629 UTF-8 (no overlongs, surrogates or > U+10FFFF).
[[nodiscard]] bool xal_utf8_valid_p(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto b0 = al_at(s, i);
    if (b0 < int64_t{128}) {
      return xal_utf8_valid_p(s, al_fx_add(i, int64_t{1}), n);
    } else if ((b0 >= int64_t{194}) && (b0 <= int64_t{223})) {
      if ((al_fx_add(i, int64_t{1}) < n) && xal_utf8_cont_p(al_at(s, al_fx_add(i, int64_t{1})))) {
        return xal_utf8_valid_p(s, al_fx_add(i, int64_t{2}), n);
      } else {
        return false;
      }
    } else if ((b0 >= int64_t{224}) && (b0 <= int64_t{239})) {
      if ((al_fx_add(i, int64_t{2}) < n) &&
        al_truthy([&]() -> AlVal {
          const auto b1 = al_at(s, al_fx_add(i, int64_t{1}));
          if (b0 == int64_t{224}) {
            return ((b1 >= int64_t{160}) && (b1 <= int64_t{191}));
          } else if (b0 == int64_t{237}) {
            return ((b1 >= int64_t{128}) && (b1 <= int64_t{159}));
          } else {
            return xal_utf8_cont_p(b1);
          }
        }()) &&
        xal_utf8_cont_p(al_at(s, al_fx_add(i, int64_t{2})))) {
        return xal_utf8_valid_p(s, al_fx_add(i, int64_t{3}), n);
      } else {
        return false;
      }
    } else if ((b0 >= int64_t{240}) && (b0 <= int64_t{244})) {
      if ((al_fx_add(i, int64_t{3}) < n) &&
        al_truthy([&]() -> AlVal {
          const auto b1 = al_at(s, al_fx_add(i, int64_t{1}));
          if (b0 == int64_t{240}) {
            return ((b1 >= int64_t{144}) && (b1 <= int64_t{191}));
          } else if (b0 == int64_t{244}) {
            return ((b1 >= int64_t{128}) && (b1 <= int64_t{143}));
          } else {
            return xal_utf8_cont_p(b1);
          }
        }()) &&
        xal_utf8_cont_p(al_at(s, al_fx_add(i, int64_t{2}))) &&
        xal_utf8_cont_p(al_at(s, al_fx_add(i, int64_t{3})))) {
        return xal_utf8_valid_p(s, al_fx_add(i, int64_t{4}), n);
      } else {
        return false;
      }
    } else {
      return false;
    }
  }
}

/// Iteratively walks parsed S-expressions and vectors for any string or symbol name whose bytes are not valid UTF-8
/// (a runtime byte string that no Lean `String` can represent); returns t when one is found.
[[nodiscard]] bool xal_has_non_utf8_p(std::vector<AlVal> stk) {
  if (al_list_empty(stk)) {
    return false;
  } else {
    const auto x = al_head(stk);
    const auto rest = al_tail(stk);
    if (al_is_str(x)) {
      if (xal_utf8_valid_p(x, int64_t{0}, al_len(x))) {
        return xal_has_non_utf8_p(rest);
      } else {
        return true;
      }
    } else if (al_is_sym(x)) {
      const auto nm = al_str(x);
      if (xal_utf8_valid_p(nm, int64_t{0}, al_len(nm))) {
        return xal_has_non_utf8_p(rest);
      } else {
        return true;
      }
    } else if (al_is_pair(x)) {
      return xal_has_non_utf8_p(al_cons(al_head(x), al_cons(al_tail(x), rest)));
    } else if (al_is_vec(x)) {
      return xal_has_non_utf8_p(xal_rev_append(al_reverse(xal_vec_to_list(x)), rest));
    } else {
      return xal_has_non_utf8_p(rest);
    }
  }
}

/// Fail-closed message for a string or symbol whose bytes Lean would read back as a different (U+FFFD) value.
[[nodiscard]] std::string xal_non_utf8_msg() {
  return "string literal or symbol name is not valid UTF-8 (Lean would decode it as a different string; extraction fails closed)";
}

/// Parses Alien source via the compiler's own parse-lisp reader and fails closed on any f64 or non-UTF-8 literal.
[[nodiscard]] XalResPair xal_parse_lisp(std::string src) {
  const auto forms = al_parse_lisp(src);
  if (xal_has_f64_p(std::vector<AlVal>{forms})) {
    return XalResPair{nullptr, "float literal is not modelled by the Lean extractor (f64 values are unmodelled; extraction fails closed)"};
  } else if (xal_has_non_utf8_p(std::vector<AlVal>{forms})) {
    return XalResPair{nullptr, xal_non_utf8_msg()};
  } else {
    return XalResPair{true, forms};
  }
}

/// Parses Alien source with pure `try-parse-lisp`, returning `(t . forms)` or `(nil . msg)` without `!try`.
[[nodiscard]] XalResPair xal_parse_lisp_guarded(std::string src) {
  const auto r = al_try_parse_lisp(src);
  if (!(al_eq(al_at_c<0>(r), al_sym("ok")))) {
    return XalResPair{nullptr, al_cat("parse error: ", al_str(al_at_c<1>(r)))};
  } else if (xal_has_f64_p(std::vector<AlVal>{al_at_c<1>(r)})) {
    return XalResPair{nullptr, "float literal is not modelled by the Lean extractor (f64 values are unmodelled; extraction fails closed)"};
  } else if (xal_has_non_utf8_p(std::vector<AlVal>{al_at_c<1>(r)})) {
    return XalResPair{nullptr, xal_non_utf8_msg()};
  } else {
    return XalResPair{true, al_at_c<1>(r)};
  }
}

/// Pushes right-hand-side expressions of let-style bindings onto a traversal worklist.
[[nodiscard]] AlVal xal_push_bind_vals(auto binds, auto stk) {
  if (al_is_null(binds)) {
    return stk;
  } else {
    const auto b = al_head(binds);
    if (al_is_pair(b) && al_is_pair(al_tail(b))) {
      return xal_push_bind_vals(al_tail(binds), al_cons(al_head(al_tail(b)), stk));
    } else {
      return xal_push_bind_vals(al_tail(binds), stk);
    }
  }
}

/// Pushes all test and body expressions from cond clauses onto a traversal worklist.
[[nodiscard]] AlVal xal_push_cond_clauses(auto clauses, auto stk) {
  if (al_is_null(clauses)) {
    return stk;
  } else {
    const auto cl = al_head(clauses);
    if (al_is_pair(cl)) {
      return xal_push_cond_clauses(al_tail(clauses), xal_rev_append(cl, stk));
    } else {
      return xal_push_cond_clauses(al_tail(clauses), stk);
    }
  }
}

/// Recognizes the case-insensitive :when guard keyword inside match clauses.
[[nodiscard]] AlVal xal_when_kw_p(auto x) {
  return (al_is_sym(x) && al_equal(al_string_downcase(al_str(x)), ":when"));
}

/// Returns (vec ok pat has-guard guard body-list)
[[nodiscard]] AlVal xal_split_match_clause(auto cl) {
  if ((!al_is_pair(cl)) || (!xal_proper_list_p(cl))) {
    return std::vector<AlVal>{nullptr, nullptr, nullptr, nullptr, nullptr};
  } else {
    const auto pat = al_head(cl);
    const auto rest = al_tail(cl);
    if (al_is_pair(rest) && al_truthy(xal_when_kw_p(al_head(rest)))) {
      if (al_is_pair(al_tail(rest)) && al_is_pair(al_tail(al_tail(rest)))) {
        return std::vector<AlVal>{true, pat, true, al_nth(int64_t{1}, rest), al_tail(al_tail(rest))};
      } else {
        return std::vector<AlVal>{nullptr, nullptr, nullptr, nullptr, nullptr};
      }
    } else {
      return std::vector<AlVal>{true, pat, nullptr, true, rest};
    }
  }
}

/// Pushes body expressions of case clauses (skipping datum key lists) onto a traversal worklist.
[[nodiscard]] AlVal xal_push_case_clauses(auto clauses, auto stk) {
  if (al_is_null(clauses)) {
    return stk;
  } else {
    const auto cl = al_head(clauses);
    if (al_is_pair(cl) && al_is_pair(al_tail(cl))) {
      return xal_push_case_clauses(al_tail(clauses), xal_rev_append(al_tail(cl), stk));
    } else {
      return xal_push_case_clauses(al_tail(clauses), stk);
    }
  }
}

/// Validates match clause structure and pushes each arm's optional :when guard and body onto the stack.
[[nodiscard]] AlVal xal_push_match_clauses(auto clauses, auto stk) {
  if (al_is_null(clauses)) {
    return al_cons(true, stk);
  } else {
    const auto sr = xal_split_match_clause(al_head(clauses));
    if (al_is_null(al_at_c<0>(sr))) {
      return al_cons(nullptr, nullptr);
    } else {
      const auto hasg = al_at_c<2>(sr);
      const auto guard = al_at_c<3>(sr);
      const auto body = al_at_c<4>(sr);
      [[maybe_unused]] const auto _x_th_1 = al_if(al_truthy(hasg), [&]() { return al_cons(guard, stk); }, [&]() { return stk; });
      [[maybe_unused]] const auto _x_th_2 = xal_rev_append(body, _x_th_1);
      return xal_push_match_clauses(al_tail(clauses), _x_th_2);
    }
  }
}

/// Identifies stateful, I/O, actor, FFI, JIT, or unmodelled float-vector primitives forbidden in pure code.
[[nodiscard]] AlVal xal_impure_op_p(auto sym) {
  if (!al_is_sym(sym)) {
    return nullptr;
  } else {
    const auto raw = al_string_downcase(al_str(sym));
    const auto s = al_if(((al_len(raw) > int64_t{7}) && al_equal(al_sub(raw, int64_t{0}, int64_t{7}), "__xa_b_")), [&]() { return al_sub(raw, int64_t{7}, al_len(raw)); }, [&]() { return raw; });
    return (al_equal(s, "defvar") ||
      al_equal(s, "setq") ||
      al_equal(s, "while") ||
      al_equal(s, "print") ||
      al_equal(s, "print-err") ||
      al_equal(s, "write-stdout") ||
      al_equal(s, "read-file") ||
      al_equal(s, "write-file") ||
      al_equal(s, "append-file") ||
      al_equal(s, "bytes-write-file") ||
      al_equal(s, "bytes-patch-u32") ||
      al_equal(s, "read-line") ||
      al_equal(s, "mmap-file") ||
      al_equal(s, "cli-args") ||
      al_equal(s, "spawn") ||
      al_equal(s, "pmap") ||
      al_equal(s, "pmap-vec") ||
      al_equal(s, "pfold") ||
      al_equal(s, "future") ||
      al_equal(s, "force") ||
      al_equal(s, "futurep") ||
      al_equal(s, "self") ||
      al_equal(s, "send") ||
      al_equal(s, "recv") ||
      al_equal(s, "recv-timeout") ||
      al_equal(s, "monitor") ||
      al_equal(s, "make-pid") ||
      al_equal(s, "xa-write-elf-raw") ||
      al_equal(s, "xa-try") ||
      al_equal(s, "error") ||
      al_equal(s, "return-val") ||
      al_equal(s, "catch-return") ||
      al_equal(s, "apply") ||
      al_equal(s, "funcall") ||
      al_equal(s, "map-fold") ||
      al_equal(s, "sys-argv") ||
      al_equal(s, "sys-stat") ||
      al_equal(s, "sys-lstat") ||
      al_equal(s, "sys-readlink") ||
      al_equal(s, "sys-getcwd") ||
      al_equal(s, "sys-mkdir") ||
      al_equal(s, "sys-rename") ||
      al_equal(s, "sys-unlink") ||
      al_equal(s, "sys-time-ns") ||
      al_equal(s, "sys-wall-seconds") ||
      al_equal(s, "sys-readdir") ||
      al_equal(s, "sys-exec") ||
      al_equal(s, "proc-spawn") ||
      al_equal(s, "proc-write") ||
      al_equal(s, "proc-read-line") ||
      al_equal(s, "proc-wait") ||
      al_equal(s, "unix-listen") ||
      al_equal(s, "unix-accept") ||
      al_equal(s, "unix-connect") ||
      al_equal(s, "unix-read-line") ||
      al_equal(s, "unix-read-line-bounded") ||
      al_equal(s, "unix-write") ||
      al_equal(s, "unix-write-bounded") ||
      al_equal(s, "unix-close") ||
      al_equal(s, "node-listen") ||
      al_equal(s, "node-connect") ||
      al_equal(s, "xa-jit-call") ||
      al_equal(s, "xa-jit-sandbox") ||
      al_equal(s, "xa-jit-sandbox-stats") ||
      al_equal(s, "xa-jit-sandbox-isolated") ||
      al_equal(s, "f64-vec-make") ||
      al_equal(s, "f64-vec-from-list") ||
      al_equal(s, "f64-vec-len") ||
      al_equal(s, "f64-vec-ref") ||
      al_equal(s, "f64-vec-set") ||
      al_equal(s, "f64-vec-add") ||
      al_equal(s, "f64-vec-mul") ||
      al_equal(s, "f64-vec-scale") ||
      al_equal(s, "f64-vec-axpy") ||
      al_equal(s, "f64-vec-dot") ||
      al_equal(s, "f64-vec-sum") ||
      al_equal(s, "f32-vec-dot") ||
      al_equal(s, "f32-vec-sum") ||
      al_equal(s, "ffi-ptr-add") ||
      al_equal(s, "ffi-read-bytes") ||
      al_equal(s, "ffi-write-bytes") ||
      al_equal(s, "ffi-read-str") ||
      al_equal(s, "ffi-read-cstr") ||
      al_equal(s, "ffi-read-i64") ||
      al_equal(s, "ffi-read-i64-fx") ||
      al_equal(s, "ffi-write-i64") ||
      al_equal(s, "ffi-read-i32") ||
      al_equal(s, "ffi-read-u32") ||
      al_equal(s, "ffi-write-i32") ||
      al_equal(s, "ffi-read-f64") ||
      al_equal(s, "ffi-write-f64") ||
      al_equal(s, "ffi-read-f32") ||
      al_equal(s, "ffi-write-f32") ||
      al_equal(s, "ffi-read-u32-be") ||
      al_equal(s, "ffi-write-u32-be") ||
      al_equal(s, "ffi-read-u64-be") ||
      al_equal(s, "ffi-write-u64-be") ||
      al_equal(s, "ffi-read-u8") ||
      al_equal(s, "ffi-write-u8") ||
      al_equal(s, "ffi-memcpy") ||
      al_equal(s, "ffi-memset") ||
      al_equal(s, "ffi-find-json-special") ||
      al_equal(s, "ffi-skip-json-ws") ||
      al_equal(s, "ffi-span-eq") ||
      al_equal(s, "ffi-memeq") ||
      al_equal(s, "ffi-copy-at") ||
      al_equal(s, "ffi-scan-copy-json-str") ||
      al_equal(s, "ffi-parse-i64-to") ||
      al_equal(s, "ffi-parse-f64-to") ||
      al_equal(s, "ffi-read-leb128-to") ||
      al_equal(s, "ffi-read-zigzag-to") ||
      al_equal(s, "ffi-read-zigzag-array") ||
      al_equal(s, "ffi-write-i64-dec") ||
      al_equal(s, "ffi-write-leb128") ||
      al_equal(s, "ffi-write-zigzag") ||
      al_equal(s, "ffi-write-zigzag-from") ||
      al_equal(s, "ffi-write-zigzag-array") ||
      al_equal(s, "ffi-read-f64-vec") ||
      al_equal(s, "ffi-read-f64-vec-into!") ||
      al_equal(s, "ffi-write-f64-vec") ||
      al_equal(s, "ffi-read-i64-vec") ||
      al_equal(s, "ffi-write-i64-vec") ||
      al_equal(s, "ffi-alloc-buf") ||
      al_equal(s, "ffi-free-buf") ||
      al_equal(s, "ffi-state-get") ||
      al_equal(s, "ffi-state-set") ||
      al_equal(s, "ffi-secret-alloc") ||
      al_equal(s, "ffi-zeroize!") ||
      al_equal(s, "sys-fd-read-ptr") ||
      al_equal(s, "sys-fd-read-exact-ptr") ||
      al_equal(s, "sys-fd-write-ptr") ||
      al_equal(s, "sys-fd-read-bytes") ||
      al_equal(s, "sys-fd-write-bytes"));
  }
}

/// Recognizes pure core special forms accepted by the Lean extractor.
[[nodiscard]] AlVal xal_pure_special_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("quote"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("if"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("let"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("par-let"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("let*"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("mv-let"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("bind"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("lambda"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("values"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("progn"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("with-arena"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("and"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("or"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("cond"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("case"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("match"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Builtin argument-count ranges, mirrored from the compiler (xa-builtin-info / xa-builtin-arity-range in
/// src/xa_comp_mac.aln): (min . max), max -1 = unbounded; nil = not checked here (+ * list append vec cat
/// string-append and map accept any count).
[[nodiscard]] AlVal xal_builtin_arity_range(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("/")) || al_equal(xar_case_k, al_sym("mod")) || al_equal(xar_case_k, al_sym("fx+")) || al_equal(xar_case_k, al_sym("fx*")) || al_equal(xar_case_k, al_sym("fx/")) || al_equal(xar_case_k, al_sym("fxmod")) || al_equal(xar_case_k, al_sym("fxand")) || al_equal(xar_case_k, al_sym("fxor")) || al_equal(xar_case_k, al_sym("fxxor")) || al_equal(xar_case_k, al_sym("fxshl")) || al_equal(xar_case_k, al_sym("fxshr")) || al_equal(xar_case_k, al_sym("fxmulhi")) || al_equal(xar_case_k, al_sym("<")) || al_equal(xar_case_k, al_sym(">")) || al_equal(xar_case_k, al_sym("<=")) || al_equal(xar_case_k, al_sym(">=")) || al_equal(xar_case_k, al_sym("=")) || al_equal(xar_case_k, al_sym("fx<")) || al_equal(xar_case_k, al_sym("fx>")) || al_equal(xar_case_k, al_sym("fx<=")) || al_equal(xar_case_k, al_sym("fx>=")) || al_equal(xar_case_k, al_sym("fx=")) || al_equal(xar_case_k, al_sym("eq")) || al_equal(xar_case_k, al_sym("equal")) || al_equal(xar_case_k, al_sym("cons")) || al_equal(xar_case_k, al_sym("nth")) || al_equal(xar_case_k, al_sym("assoc")) || al_equal(xar_case_k, al_sym("member")) || al_equal(xar_case_k, al_sym("vec-ref")) || al_equal(xar_case_k, al_sym("vec-append")) || al_equal(xar_case_k, al_sym("vec-push")) || al_equal(xar_case_k, al_sym("vec-take")) || al_equal(xar_case_k, al_sym("vec-drop")) || al_equal(xar_case_k, al_sym("i64-vec-make")) || al_equal(xar_case_k, al_sym("i64-vec-ref")) || al_equal(xar_case_k, al_sym("f32-vec-make")) || al_equal(xar_case_k, al_sym("f32-vec-ref")) || al_equal(xar_case_k, al_sym("f32-vec-add")) || al_equal(xar_case_k, al_sym("f32-vec-scale")) || al_equal(xar_case_k, al_sym("i32-vec-make")) || al_equal(xar_case_k, al_sym("i32-vec-ref")) || al_equal(xar_case_k, al_sym("i32-vec-add")) || al_equal(xar_case_k, al_sym("i32-vec-dot")) || al_equal(xar_case_k, al_sym("u8-vec-make")) || al_equal(xar_case_k, al_sym("u8-vec-ref")) || al_equal(xar_case_k, al_sym("map-get")) || al_equal(xar_case_k, al_sym("map-has")) || al_equal(xar_case_k, al_sym("map-del")) || al_equal(xar_case_k, al_sym("get")) || al_equal(xar_case_k, al_sym("has")) || al_equal(xar_case_k, al_sym("del")) || al_equal(xar_case_k, al_sym("char-code-at")) || al_equal(xar_case_k, al_sym("byte")) || al_equal(xar_case_k, al_sym("at")) || al_equal(xar_case_k, al_sym("list-head-or"))) {
    return al_cons(int64_t{2}, int64_t{2});
  } else if (al_equal(xar_case_k, al_sym("car")) || al_equal(xar_case_k, al_sym("cdr")) || al_equal(xar_case_k, al_sym("cadr")) || al_equal(xar_case_k, al_sym("cddr")) || al_equal(xar_case_k, al_sym("caar")) || al_equal(xar_case_k, al_sym("cdar")) || al_equal(xar_case_k, al_sym("reverse")) || al_equal(xar_case_k, al_sym("length")) || al_equal(xar_case_k, al_sym("null")) || al_equal(xar_case_k, al_sym("not")) || al_equal(xar_case_k, al_sym("pairp")) || al_equal(xar_case_k, al_sym("numberp")) || al_equal(xar_case_k, al_sym("fixnump")) || al_equal(xar_case_k, al_sym("symbolp")) || al_equal(xar_case_k, al_sym("stringp")) || al_equal(xar_case_k, al_sym("vecp")) || al_equal(xar_case_k, al_sym("mapp")) || al_equal(xar_case_k, al_sym("pidp")) || al_equal(xar_case_k, al_sym("i64-vecp")) || al_equal(xar_case_k, al_sym("f64-vecp")) || al_equal(xar_case_k, al_sym("f32-vecp")) || al_equal(xar_case_k, al_sym("i32-vecp")) || al_equal(xar_case_k, al_sym("u8-vecp")) || al_equal(xar_case_k, al_sym("vec-len")) || al_equal(xar_case_k, al_sym("vec-tail")) || al_equal(xar_case_k, al_sym("i64-vec-from-list")) || al_equal(xar_case_k, al_sym("i64-vec-len")) || al_equal(xar_case_k, al_sym("i64-vec-sum")) || al_equal(xar_case_k, al_sym("i64-popcnt")) || al_equal(xar_case_k, al_sym("i64-ctz")) || al_equal(xar_case_k, al_sym("i64-clz")) || al_equal(xar_case_k, al_sym("f32-vec-from-list")) || al_equal(xar_case_k, al_sym("f32-vec-len")) || al_equal(xar_case_k, al_sym("i32-vec-from-list")) || al_equal(xar_case_k, al_sym("i32-vec-len")) || al_equal(xar_case_k, al_sym("i32-vec-sum")) || al_equal(xar_case_k, al_sym("u8-vec-from-list")) || al_equal(xar_case_k, al_sym("u8-vec-len")) || al_equal(xar_case_k, al_sym("u8-vec-sum")) || al_equal(xar_case_k, al_sym("map-len")) || al_equal(xar_case_k, al_sym("string-length")) || al_equal(xar_case_k, al_sym("symbol-to-string")) || al_equal(xar_case_k, al_sym("string-to-symbol")) || al_equal(xar_case_k, al_sym("sym")) || al_equal(xar_case_k, al_sym("number-to-string")) || al_equal(xar_case_k, al_sym("str")) || al_equal(xar_case_k, al_sym("string-to-number")) || al_equal(xar_case_k, al_sym("int")) || al_equal(xar_case_k, al_sym("len"))) {
    return al_cons(int64_t{1}, int64_t{1});
  } else if (al_equal(xar_case_k, al_sym("vec-set")) || al_equal(xar_case_k, al_sym("vec-sub")) || al_equal(xar_case_k, al_sym("i64-vec-set")) || al_equal(xar_case_k, al_sym("f32-vec-set")) || al_equal(xar_case_k, al_sym("i32-vec-set")) || al_equal(xar_case_k, al_sym("u8-vec-set")) || al_equal(xar_case_k, al_sym("u8-vec-find")) || al_equal(xar_case_k, al_sym("map-put")) || al_equal(xar_case_k, al_sym("put")) || al_equal(xar_case_k, al_sym("substring")) || al_equal(xar_case_k, al_sym("sub")) || al_equal(xar_case_k, al_sym("map-get-or")) || al_equal(xar_case_k, al_sym("get-or")) || al_equal(xar_case_k, al_sym("vec-get-or"))) {
    return al_cons(int64_t{3}, int64_t{3});
  } else if (al_equal(xar_case_k, al_sym("make-map"))) {
    return al_cons(int64_t{0}, int64_t{0});
  } else if (al_equal(xar_case_k, al_sym("-"))) {
    return al_cons(int64_t{1}, int64_t{-1});
  } else if (al_equal(xar_case_k, al_sym("fx-"))) {
    return al_cons(int64_t{1}, int64_t{2});
  } else {
    return xal_bytes_builtin_arity(op);
  }
}

/// Formats a compiler-compatible arity mismatch diagnostic from a builtin's (min . max) range.
[[nodiscard]] std::string xal_arity_error_text(std::string name, std::pair<int64_t, int64_t> rng, int64_t argc) {
  return al_cat("Arity mismatch: ", name, " expects ", [&]() -> AlVal {
    if (al_head(rng) == al_tail(rng)) {
      return al_cat(al_str(al_head(rng)), ((al_head(rng) == int64_t{1}) ? " argument" : " arguments"));
    } else if (al_tail(rng) < int64_t{0}) {
      return al_cat("at least ", al_str(al_head(rng)), ((al_head(rng) == int64_t{1}) ? " argument" : " arguments"));
    } else {
      return al_cat(al_str(al_head(rng)), " to ", al_str(al_tail(rng)), " arguments");
    }
  }(), ", got ", al_str(argc));
}

/// nil when the call is fine (or not a checked builtin), else the compiler's error text
[[nodiscard]] AlVal xal_builtin_arity_problem(auto hd, auto args) {
  const auto rng = xal_builtin_arity_range(hd);
  if (al_is_null(rng)) {
    return nullptr;
  } else {
    const auto n = xal_proper_list_len(args);
    if ((n >= al_head(rng)) && ((al_tail(rng) < int64_t{0}) || (n <= al_tail(rng)))) {
      return nullptr;
    } else {
      return xal_arity_error_text(al_str(hd), rng, n);
    }
  }
}

/// Reserve native byte and word primitives without admitting them to the Lean model: the float loads and appends,
/// ASCII case maps, range hashes, back-references, the boxed vec-make fill and the IEEE-754 bit casts have no AVal
/// definition yet (the integer word loads and appends are modelled byte-exactly in xa_lean_prelude_bytes.aln).
// local
[[nodiscard]] bool xal_unmodeled_bytes_p(AlSym op) {
  return (al_eq(op, al_sym("bytes-find-non-ascii")) ||
    al_eq(op, al_sym("u8-vec-copy-str")) ||
    al_eq(op, al_sym("strbuf-push-backref!")) ||
    al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("u8-vec-copy-str-2d")) || al_equal(xar_case_k, al_sym("u8-vec-blit-2d")) || al_equal(xar_case_k, al_sym("bytes-find-html-special")) || al_equal(xar_case_k, al_sym("bytes-f64-at")) || al_equal(xar_case_k, al_sym("bytes-f32-at")) || al_equal(xar_case_k, al_sym("bytes-f64be-at")) || al_equal(xar_case_k, al_sym("bytes-ascii-upcase")) || al_equal(xar_case_k, al_sym("bytes-ascii-downcase")) || al_equal(xar_case_k, al_sym("bytes-xxh32")) || al_equal(xar_case_k, al_sym("bytes-xxh64")) || al_equal(xar_case_k, al_sym("bytes-xxh64-low")) || al_equal(xar_case_k, al_sym("strbuf-push-f64!")) || al_equal(xar_case_k, al_sym("strbuf-push-f32!")) || al_equal(xar_case_k, al_sym("vec-make")) || al_equal(xar_case_k, al_sym("f64->bits")) || al_equal(xar_case_k, al_sym("bits->f64")) || al_equal(xar_case_k, al_sym("f64-fma")) || al_equal(xar_case_k, al_sym("f32-fma")) || al_equal(xar_case_k, al_sym("f64-floor")) || al_equal(xar_case_k, al_sym("f64-ceil")) || al_equal(xar_case_k, al_sym("f64-trunc")) || al_equal(xar_case_k, al_sym("f16-bits->f32")) || al_equal(xar_case_k, al_sym("f32->f16-bits")) || al_equal(xar_case_k, al_sym("i64-popcnt")) || al_equal(xar_case_k, al_sym("i64-ctz")) || al_equal(xar_case_k, al_sym("i64-clz"))) {
        return true;
      } else {
        return nullptr;
      }
    }()));
}

/// Whitelists every pure Alien builtin that has a faithful definition in the Lean AVal prelude.
[[nodiscard]] AlVal xal_pure_builtin_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("+"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("-"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("*"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("/"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("mod"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx+"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx-"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx*"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx/"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxmod"))) {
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
  } else if (al_equal(xar_case_k, al_sym("fxmulhi"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("<"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym(">"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("<="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym(">="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx<"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx>"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx<="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx>="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("eq"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("equal"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("cons"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("car"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("cdr"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("cadr"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("cddr"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("caar"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("cdar"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("list"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("append"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("reverse"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("length"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("nth"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("assoc"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("member"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("list-head-or"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("null"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("not"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("pairp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("numberp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fixnump"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("symbolp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("stringp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("mapp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("pidp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i64-vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f64-vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-ref"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-set"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-len"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-get-or"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-append"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-push"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-sub"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-take"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-drop"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-tail"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i64-vec-make"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i64-vec-from-list"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i64-vec-len"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i64-vec-ref"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i64-vec-set"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i64-vec-sum"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-make"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-from-list"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-len"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-ref"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-set"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-add"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-scale"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-make"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-from-list"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-len"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-ref"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-set"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-add"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-dot"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-sum"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-make"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-from-list"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-len"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-ref"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-set"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-find"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-sum"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("make-map"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("map"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("map-get"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("map-get-or"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("map-put"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("map-has"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("map-del"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("map-len"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("get"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("get-or"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("put"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("has"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("del"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("string-length"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("string-append"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("cat"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("substring"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("sub"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("char-code-at"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("byte"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("symbol-to-string"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("string-to-symbol"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("sym"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("number-to-string"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("str"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("string-to-number"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("int"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("len"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("at"))) {
    return true;
  } else {
    return xal_bytes_builtin_p(op);
  }
}

/// Recognizes the variadic `&rest` parameter delimiter symbol (case-insensitively).
[[nodiscard]] AlVal xal_rest_sym_p(auto x) {
  return (al_is_sym(x) &&
    (!al_is_null(x)) &&
    (!(al_eq(x, true))) &&
    al_equal(al_string_downcase(al_str(x)), "&rest"));
}

/// Parses a let/bind/lambda target into `(vec sym has-ty ty)` (or nil on nil/t/&rest rebinding or bad shape).
[[nodiscard]] AlVal xal_let_lhs_parts(auto lhs) {
  if (al_is_sym(lhs) &&
    (!al_is_null(lhs)) &&
    (!(al_eq(lhs, true))) &&
    (!al_truthy(xal_rest_sym_p(lhs)))) {
    return std::vector<AlVal>{lhs, nullptr, nullptr};
  } else if (al_is_pair(lhs) &&
    (xal_proper_list_len(lhs) == int64_t{2}) &&
    al_is_sym(al_head(lhs)) &&
    (!al_is_null(al_head(lhs))) &&
    (!(al_truthy(xaln_tag_p(lhs, true)))) &&
    (!al_truthy(xal_rest_sym_p(al_head(lhs))))) {
    return std::vector<AlVal>{al_head(lhs), true, al_head(al_tail(lhs))};
  } else {
    return nullptr;
  }
}

/// Extracts the bound variable symbol from a possibly type-annotated let binding target.
[[nodiscard]] AlVal xal_let_lhs_sym(auto lhs) {
  const auto lp = xal_let_lhs_parts(lhs);
  if (al_is_null(lp)) {
    return nullptr;
  } else {
    return al_at_c<0>(lp);
  }
}

/// Rejects duplicate binding names (case-insensitively) within parallel let/par-let headers.
[[nodiscard]] AlVal xal_let_binds_no_dup_p(auto binds, auto seen) {
  if (al_is_null(binds)) {
    return true;
  } else {
    const auto b = al_head(binds);
    const auto vs = al_if((al_is_pair(b) && (xal_proper_list_len(b) == int64_t{2})), [&]() { return xal_let_lhs_sym(al_head(b)); }, [&]() { return nullptr; });
    if (al_is_null(vs)) {
      return nullptr;
    } else {
      const auto key = al_string_downcase(al_str(vs));
      if (al_has(seen, key)) {
        return nullptr;
      } else {
        return xal_let_binds_no_dup_p(al_tail(binds), al_put(seen, key, true));
      }
    }
  }
}

/// Checks whether an Alien type expression has a faithful `AVal` runtime type guard (failing closed on unmodeled types).
[[nodiscard]] AlVal xal_aval_guard_supported_p(auto ty) {
  if (al_is_null(ty)) {
    return true;
  } else if (al_is_sym(ty)) {
    const auto s = xal_unbang_type_str(ty);
    return (!(al_equal(s, "fn") ||
      al_equal(s, "function") ||
      al_equal(s, "slice") ||
      al_equal(s, "future")));
  } else if (al_is_pair(ty) && xal_proper_list_p(ty) && al_is_sym(al_head(ty))) {
    const auto s = xal_unbang_type_str(al_head(ty));
    const auto args = al_tail(ty);
    if (al_equal(s, "fn") ||
      al_equal(s, "function") ||
      al_equal(s, "values") ||
      al_equal(s, "future")) {
      return nullptr;
    } else if (al_equal(s, "?")) {
      return al_and(
        al_is_pair(args),
        [&]() -> AlVal {
          return xal_aval_guard_supported_p(al_head(args));
        }
      );
    } else if (al_equal(s, "pid")) {
      return al_and(
        al_is_pair(args),
        [&]() -> AlVal {
          return al_and(
            al_is_null(al_tail(args)),
            [&]() -> AlVal {
              return xal_aval_guard_supported_p(al_head(args));
            }
          );
        }
      );
    } else if (al_equal(s, "or")) {
      return al_and(
        (xal_proper_list_len(args) >= int64_t{2}),
        [&]() -> AlVal {
          return xal_opt_types_aval_guard_supported_p(args);
        }
      );
    } else if (al_equal(s, "tuple")) {
      return true;
    } else if (al_equal(s, "struct")) {
      return al_and(
        al_is_pair(args),
        [&]() -> AlVal {
          return xal_aval_guard_supported_p(al_head(args));
        }
      );
    } else {
      return true;
    }
  } else {
    return nullptr;
  }
}

/// Checks `AVal` runtime type-guard coverage across a list of optional type expressions.
[[nodiscard]] AlVal xal_opt_types_aval_guard_supported_p(auto tys) {
  if (al_is_null(tys)) {
    return true;
  } else if (al_is_null(al_head(tys)) || al_truthy(xal_aval_guard_supported_p(al_head(tys)))) {
    return xal_opt_types_aval_guard_supported_p(al_tail(tys));
  } else {
    return nullptr;
  }
}

/// Validates the shape, type annotations (including effect vars), and purity of all bindings in a let/let*/par-let form.
[[nodiscard]] AlVal xal_valid_let_binds_eff_p(auto binds, auto tmap, auto epset) {
  if (al_is_null(binds)) {
    return true;
  } else if (!al_is_pair(binds)) {
    return nullptr;
  } else {
    const auto b = al_head(binds);
    if (al_is_pair(b) && (xal_proper_list_len(b) == int64_t{2})) {
      const auto lp = xal_let_lhs_parts(al_head(b));
      if ((!al_is_null(lp)) &&
        (al_is_null(al_at_c<1>(lp)) ||
          (al_truthy(xal_type_expr_p_with_eff(al_at_c<2>(lp), tmap, epset, true, true)) &&
            al_truthy(xal_type_pure_ok_p(al_at_c<2>(lp))) &&
            (!al_truthy(xal_t21c_type_has_lin_p(al_at_c<2>(lp))))))) {
        return xal_valid_let_binds_eff_p(al_tail(binds), tmap, epset);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Validates the shape and optional type annotations of all bindings in a let/let*/par-let form.
[[nodiscard]] AlVal xal_valid_let_binds_p(auto binds, auto tmap) {
  return xal_valid_let_binds_eff_p(binds, tmap, nullptr);
}

/// Extracts bound variable symbols in order from a bind/mv-let binder list supporting bare sym and typed (sym T).
[[nodiscard]] AlVal xal_mv_binder_syms(auto bnds, auto acc) {
  if (al_is_null(bnds)) {
    return al_reverse(acc);
  } else {
    const auto vs = xal_let_lhs_sym(al_head(bnds));
    return xal_mv_binder_syms(
      al_tail(bnds),
      al_if(al_is_null(vs), [&]() { return acc; }, [&]() { return al_cons(vs, acc); })
    );
  }
}

/// Validates every binder in a bind/mv-let header, rejecting duplicates, `!` unique types, and invalid/nil annotations.
[[nodiscard]] AlVal xal_valid_mv_binders_p(auto bnds, auto tmap, auto epset, auto seen) {
  if (al_is_null(bnds)) {
    return true;
  } else if (!al_is_pair(bnds)) {
    return nullptr;
  } else {
    const auto lp = xal_let_lhs_parts(al_head(bnds));
    if (al_is_null(lp)) {
      return nullptr;
    } else {
      const auto key = al_string_downcase(al_str(al_at_c<0>(lp)));
      if ((!(al_has(seen, key))) &&
        (al_is_null(al_at_c<1>(lp)) ||
          (al_truthy(xal_type_expr_p_with_eff(al_at_c<2>(lp), tmap, epset, nullptr, true)) &&
            al_truthy(xal_type_pure_ok_p(al_at_c<2>(lp))) &&
            (!al_truthy(xal_t21c_type_has_lin_p(al_at_c<2>(lp))))))) {
        return xal_valid_mv_binders_p(al_tail(bnds), tmap, epset, al_put(seen, key, true));
      } else {
        return nullptr;
      }
    }
  }
}

/// Parses a lambda parameter list of bare or typed (sym T) binders plus optional trailing `&rest` param, rejecting duplicates and invalid types.
[[nodiscard]] AlVal xal_parse_lambda_params_loop(auto ps, auto seen, auto names, auto types) {
  if (al_is_null(ps)) {
    return al_cons(true, std::vector<AlVal>{al_reverse(names), al_reverse(types), nullptr, nullptr, nullptr});
  } else if (!al_is_pair(ps)) {
    return al_cons(nullptr, nullptr);
  } else if (al_truthy(xal_rest_sym_p(al_head(ps)))) {
    if (al_is_pair(al_tail(ps)) && al_is_null(al_tail(al_tail(ps)))) {
      const auto lp = xal_let_lhs_parts(al_head(al_tail(ps)));
      if (al_is_null(lp) ||
        (al_truthy(al_at_c<1>(lp)) &&
          (al_is_null(al_at_c<2>(lp)) ||
            al_eq(al_at_c<2>(lp), true) ||
            al_eq(al_at_c<2>(lp), al_sym("_"))))) {
        return al_cons(nullptr, nullptr);
      } else {
        const auto key = al_string_downcase(al_str(al_at_c<0>(lp)));
        if (al_has(seen, key)) {
          return al_cons(nullptr, nullptr);
        } else {
          return al_cons(true, std::vector<AlVal>{
            al_reverse(names),
            al_reverse(types),
            true,
            al_at_c<0>(lp),
            al_if(al_truthy(al_at_c<1>(lp)), [&]() { return al_at_c<2>(lp); }, [&]() { return nullptr; }),
          });
        }
      }
    } else {
      return al_cons(nullptr, nullptr);
    }
  } else {
    const auto lp = xal_let_lhs_parts(al_head(ps));
    if (al_is_null(lp) ||
      (al_truthy(al_at_c<1>(lp)) &&
        (al_is_null(al_at_c<2>(lp)) ||
          al_eq(al_at_c<2>(lp), true) ||
          al_eq(al_at_c<2>(lp), al_sym("_"))))) {
      return al_cons(nullptr, nullptr);
    } else {
      const auto key = al_string_downcase(al_str(al_at_c<0>(lp)));
      if (al_has(seen, key)) {
        return al_cons(nullptr, nullptr);
      } else {
        return xal_parse_lambda_params_loop(
          al_tail(ps),
          al_put(seen, key, true),
          al_cons(al_at_c<0>(lp), names),
          al_cons(al_if(al_truthy(al_at_c<1>(lp)), [&]() { return al_at_c<2>(lp); }, [&]() { return nullptr; }), types)
        );
      }
    }
  }
}

/// Parses `(lambda ((x T1) y [&rest (xs (list T))]) [-> RetType] body...)` into an 8-slot vector or nil on bad syntax.
[[nodiscard]] AlVal xal_parse_lambda_form(auto expr) {
  if (al_is_pair(expr) &&
    xal_proper_list_p(expr) &&
    al_eq(al_head(expr), al_sym("lambda")) &&
    (xal_proper_list_len(expr) >= int64_t{3}) &&
    xal_proper_list_p(al_head(al_tail(expr)))) {
    const auto pr = xal_parse_lambda_params_loop(al_head(al_tail(expr)), AlMap{}, nullptr, nullptr);
    if (al_is_null(al_head(pr))) {
      return nullptr;
    } else {
      const auto pi = al_tail(pr);
      const auto params = al_at_c<0>(pi);
      const auto ptypes = al_at_c<1>(pi);
      const auto has_rest = al_at_c<2>(pi);
      const auto rname = al_at_c<3>(pi);
      const auto rty = al_at_c<4>(pi);
      const auto rest = al_tail(al_tail(expr));
      if (al_is_pair(rest) && al_truthy(xal_arrow_sym_p(al_head(rest)))) {
        if (al_is_pair(al_tail(rest)) && al_is_pair(al_tail(al_tail(rest)))) {
          return std::vector<AlVal>{
            params,
            ptypes,
            true,
            al_head(al_tail(rest)),
            al_tail(al_tail(rest)),
            has_rest,
            rname,
            rty,
          };
        } else {
          return nullptr;
        }
      } else if (al_is_pair(rest)) {
        return std::vector<AlVal>{params, ptypes, nullptr, nullptr, rest, has_rest, rname, rty};
      } else {
        return nullptr;
      }
    }
  } else {
    return nullptr;
  }
}

/// Ensures every clause in a cond form is a non-empty proper list.
[[nodiscard]] AlVal xal_valid_clauses_p(auto clauses) {
  if (al_is_null(clauses)) {
    return true;
  } else if (!al_is_pair(clauses)) {
    return nullptr;
  } else {
    const auto cl = al_head(clauses);
    if (al_is_pair(cl) && xal_proper_list_p(cl)) {
      return xal_valid_clauses_p(al_tail(clauses));
    } else {
      return nullptr;
    }
  }
}

/// Records a bindable symbol in the lexical-scope map while ignoring nil and t constants.
[[nodiscard]] XalSymSet xal_pure_add_sym(AlVal s, XalSymSet bnd) {
  if (al_is_sym(s) && (!al_is_null(s)) && (!(al_eq(s, true)))) {
    return al_put(bnd, s, true);
  } else {
    return bnd;
  }
}

/// Inserts a list of parameter or binder symbols into the purity checker's lexical environment.
[[nodiscard]] XalSymSet xal_pure_add_syms(std::vector<AlVal> syms, XalSymSet bnd) {
  if (al_list_empty(syms)) {
    return bnd;
  } else {
    return xal_pure_add_syms(al_tail(syms), xal_pure_add_sym(al_head(syms), bnd));
  }
}

/// Extends the lexical environment with pattern variables from a list of match sub-patterns.
[[nodiscard]] AlVal xal_pure_add_pat_vars_list(auto pats, auto bnd, auto vmap) {
  if (al_is_null(pats)) {
    return bnd;
  } else {
    return xal_pure_add_pat_vars_list(
      al_tail(pats),
      xal_pure_add_pat_vars(al_head(pats), bnd, vmap),
      vmap
    );
  }
}

/// Adds variables bound by a match pattern (excluding wildcards, quotes, and nullary data ctors) to scope; patterns
/// are pre-normalized by `xal-mnorm-pat`, so any `else` left in a pattern is an ordinary binder.
[[nodiscard]] AlVal xal_pure_add_pat_vars(auto pat, auto bnd, auto vmap) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_str(pat)) {
    return bnd;
  } else if (al_is_sym(pat)) {
    if (al_eq(pat, al_sym("_")) ||
      ((!al_is_null(vmap)) && al_has(vmap, pat) && al_is_null(al_at_c<2>(al_get(vmap, pat))))) {
      return bnd;
    } else {
      return al_put(bnd, pat, true);
    }
  } else if (al_is_pair(pat) && xal_proper_list_p(pat) && al_is_sym(al_head(pat))) {
    if (al_truthy(xaln_tag_p(pat, al_sym("quote"))) || al_eq(al_head(pat), al_sym("__xa_vec_lit"))) {
      return bnd;
    } else {
      return xal_pure_add_pat_vars_list(al_tail(pat), bnd, vmap);
    }
  } else {
    return bnd;
  }
}

/// Pushes a list of expressions paired with a shared lexical environment onto the purity worklist.
[[nodiscard]] AlVal xal_pure_push(auto exprs, auto bnd, auto stk) {
  if (al_is_null(exprs)) {
    return stk;
  } else {
    return xal_pure_push(al_tail(exprs), bnd, al_cons(al_cons(al_head(exprs), bnd), stk));
  }
}

/// The native comparator first checks object identity and raises on deep trees.
/// A bounded query with only exact scalar leaves is independent of either case.
/// Store a size bound in lexical bindings. Ordinary bindings carry the symbol t.
/// Sums bounded structural sizes across compound key constructor arguments, aborting if budget runs out.
[[nodiscard]] AlVal xal_key_parts_size(auto args, auto bnd, auto budget) {
  if (al_is_null(args)) {
    return int64_t{0};
  } else if ((budget <= int64_t{0}) || (!al_is_pair(args))) {
    return nullptr;
  } else {
    const auto n = xal_key_size(al_head(args), bnd, budget);
    if (al_is_null(n)) {
      return nullptr;
    } else {
      const auto rest = xal_key_parts_size(al_tail(args), bnd, al_fx_sub(budget, n));
      if (al_is_null(rest)) {
        return nullptr;
      } else {
        return al_fx_add(n, rest);
      }
    }
  }
}

/// Bounds the structural size of a map/member/assoc key expression to guarantee identity-independent equality.
[[nodiscard]] AlVal xal_key_size(auto expr, auto bnd, auto budget) {
  if (budget <= int64_t{0}) {
    return nullptr;
  } else if (al_is_null(expr) || al_eq(expr, true) || al_is_str(expr)) {
    return int64_t{1};
  } else if (al_is_int(expr)) {
    if (xal_is_int_str(al_str(expr))) {
      return int64_t{1};
    } else {
      return nullptr;
    }
  } else if (al_is_sym(expr)) {
    const auto n = al_get(bnd, expr);
    if (al_is_int(n) && (n <= budget)) {
      return n;
    } else {
      return nullptr;
    }
  } else if (!al_is_pair(expr)) {
    return nullptr;
  } else if (al_truthy(xaln_tag_p(expr, al_sym("quote"))) &&
    (xal_proper_list_len(expr) == int64_t{2}) &&
    (al_is_sym(al_head(al_tail(expr))) ||
      al_is_str(al_head(al_tail(expr))) ||
      al_is_null(al_head(al_tail(expr))))) {
    return int64_t{1};
  } else if ((!(al_has(bnd, al_head(expr)))) &&
    al_truthy(al_member(al_head(expr), sexp(al_sym("map"), al_sym("vec"), al_sym("list"), al_sym("cons"))))) {
    const auto n = xal_key_parts_size(al_tail(expr), bnd, al_fx_sub(budget, int64_t{1}));
    if (al_is_null(n)) {
      return nullptr;
    } else {
      return al_fx_add(n, int64_t{1});
    }
  } else {
    return nullptr;
  }
}

/// Verifies that every key position in a (map k v ...) literal satisfies the bounded scalar-leaf key check.
[[nodiscard]] AlVal xal_map_literal_keys_ok(auto args, auto bnd) {
  if (al_is_null(args)) {
    return true;
  } else {
    return al_and(
      al_is_pair(args),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(al_tail(args)),
          [&]() -> AlVal {
            return al_and(
              xal_key_size(al_head(args), bnd, int64_t{64}),
              [&]() -> AlVal {
                return xal_map_literal_keys_ok(al_tail(al_tail(args)), bnd);
              }
            );
          }
        );
      }
    );
  }
}

/// Enforces bounded, identity-independent keys on map, member, and assoc calls so Lean and runtime agree.
[[nodiscard]] AlVal xal_verified_keys_p(auto expr, auto bnd) {
  const auto hd = al_head(expr);
  if (al_eq(hd, al_sym("map"))) {
    return xal_map_literal_keys_ok(al_tail(expr), bnd);
  } else if (al_truthy(al_member(hd, sexp(
    al_sym("get"),
    al_sym("map-get"),
    al_sym("get-or"),
    al_sym("map-get-or"),
    al_sym("put"),
    al_sym("map-put"),
    al_sym("has"),
    al_sym("map-has"),
    al_sym("del"),
    al_sym("map-del")
  )))) {
    return al_and(
      al_is_pair(al_tail(al_tail(expr))),
      [&]() -> AlVal {
        return xal_key_size(al_nth(int64_t{2}, expr), bnd, int64_t{64});
      }
    );
  } else if (al_truthy(al_member(hd, sexp(al_sym("member"), al_sym("assoc"))))) {
    return al_and(
      al_is_pair(al_tail(expr)),
      [&]() -> AlVal {
        return xal_key_size(al_head(al_tail(expr)), bnd, int64_t{64});
      }
    );
  } else {
    return true;
  }
}

/// Refines a lexical variable's key size to 1 in the then-branch of (symbolp x) or (stringp x) guards.
[[nodiscard]] AlVal xal_key_refine_then(auto test, auto bnd) {
  if (al_is_pair(test) &&
    (xal_proper_list_len(test) == int64_t{2}) &&
    al_truthy(al_member(al_head(test), sexp(al_sym("symbolp"), al_sym("stringp")))) &&
    (!(al_has(bnd, al_head(test)))) &&
    al_is_sym(al_head(al_tail(test))) &&
    al_has(bnd, al_head(al_tail(test)))) {
    return al_put(bnd, al_head(al_tail(test)), int64_t{1});
  } else {
    return bnd;
  }
}

/// Queues let/let* initializer expressions and propagates bounded key sizes into the body scope.
[[nodiscard]] AlVal xal_pure_push_let_loop(auto binds, auto eval_bnd, auto body_bnd, auto seq_p, auto rvals) {
  if (al_is_null(binds)) {
    return al_cons(rvals, body_bnd);
  } else {
    const auto b = al_head(binds);
    const auto vsym = xal_let_lhs_sym(al_head(b));
    const auto rvals1 = al_cons(al_cons(al_head(al_tail(b)), eval_bnd), rvals);
    const auto size = xal_key_size(al_head(al_tail(b)), eval_bnd, int64_t{64});
    const auto body_bnd1 = al_if((al_is_sym(vsym) && (!al_is_null(vsym)) && (!(al_eq(vsym, true)))), [&]() { return al_put(body_bnd, vsym, al_or(size, [&]() -> AlVal { return true; })); }, [&]() { return body_bnd; });
    return xal_pure_push_let_loop(
      al_tail(binds),
      al_if(al_truthy(seq_p), [&]() { return body_bnd1; }, [&]() { return eval_bnd; }),
      body_bnd1,
      seq_p,
      rvals1
    );
  }
}

/// Schedules let/let*/par-let initializers and body forms in evaluation order for the purity verifier.
[[nodiscard]] AlVal xal_pure_push_let(auto binds, auto body, auto bnd, auto seq_p, auto rem) {
  const auto lr = xal_pure_push_let_loop(binds, bnd, bnd, seq_p, nullptr);
  const auto rvals = al_head(lr);
  const auto body_bnd = al_tail(lr);
  const auto stk1 = xal_pure_push(al_reverse(body), body_bnd, rem);
  return xal_rev_append(rvals, stk1);
}

/// Pushes reversed cond clauses onto the purity stack so clauses are checked left-to-right.
[[nodiscard]] AlVal xal_pure_push_cond_clauses_rev(auto rclauses, auto bnd, auto stk) {
  if (al_is_null(rclauses)) {
    return stk;
  } else {
    const auto cl = al_head(rclauses);
    return xal_pure_push_cond_clauses_rev(
      al_tail(rclauses),
      bnd,
      al_if(al_is_pair(cl), [&]() { return xal_pure_push(al_reverse(cl), bnd, stk); }, [&]() { return stk; })
    );
  }
}

/// Pushes reversed case clause bodies onto the purity stack without treating key datums as expressions.
[[nodiscard]] AlVal xal_pure_push_case_clauses_rev(auto rclauses, auto bnd, auto stk) {
  if (al_is_null(rclauses)) {
    return stk;
  } else {
    const auto cl = al_head(rclauses);
    return xal_pure_push_case_clauses_rev(
      al_tail(rclauses),
      bnd,
      al_if((al_is_pair(cl) && al_is_pair(al_tail(cl))), [&]() { return xal_pure_push(al_reverse(al_tail(cl)), bnd, stk); }, [&]() { return stk; })
    );
  }
}

/// Validates reversed match arms and queues each arm's :when guard and body under its pattern bindings.
[[nodiscard]] AlVal xal_pure_push_match_clauses_rev(auto rclauses, auto bnd, auto vmap, auto stk) {
  if (al_is_null(rclauses)) {
    return al_cons(true, stk);
  } else {
    const auto sr = xal_split_match_clause(al_head(rclauses));
    if (al_is_null(al_at_c<0>(sr))) {
      return al_cons(nullptr, nullptr);
    } else {
      const auto arm_bnd = xal_pure_add_pat_vars(al_at_c<1>(sr), bnd, vmap);
      const auto stk1 = xal_pure_push(al_reverse(al_at_c<4>(sr)), arm_bnd, stk);
      const auto stk2 = al_if(al_truthy(al_at_c<2>(sr)), [&]() { return al_cons(al_cons(al_at_c<3>(sr), arm_bnd), stk1); }, [&]() { return stk1; });
      return xal_pure_push_match_clauses_rev(al_tail(rclauses), bnd, vmap, stk2);
    }
  }
}

/// Check lambda applications and special call heads before inspecting the argument worklist.
// local
[[nodiscard]] AlVal xal_check_pure_call_head(auto hd, auto expr, auto bnd, auto rem, auto ctx, auto allowed, auto effects, auto vmap, auto tmap, auto epset) {
  if (al_is_pair(hd) && al_eq(al_head(hd), al_sym("lambda"))) {
    const auto li = xal_parse_lambda_form(hd);
    if (al_is_null(li)) {
      return al_cons(nullptr, al_cat("purity violation in ", ctx, ": malformed or invalid lambda application"));
    } else if (al_truthy(al_at_c<5>(li))) {
      if ((!al_is_null(al_at_c<7>(li))) &&
        (!(al_truthy(xal_rest_list_type_p(al_at_c<7>(li), tmap, epset))))) {
        return al_cons(nullptr, al_cat("Type error: invalid &rest parameter type in lambda in ", ctx));
      } else {
        return al_cons(nullptr, al_cat("Lean verify error: variadic &rest parameter in lambda in ", ctx, " is unsupported in pure Lean extraction"));
      }
    } else if (xal_proper_list_p(al_tail(expr)) &&
      (xal_proper_list_len(al_tail(expr)) == xal_proper_list_len(al_at_c<0>(li))) &&
      al_truthy(xal_check_opt_types_valid_eff_p(al_at_c<1>(li), tmap, epset, nullptr, true)) &&
      al_truthy(xal_opt_types_pure_ok_p(al_at_c<1>(li))) &&
      al_truthy(xal_opt_types_aval_guard_supported_p(al_at_c<1>(li))) &&
      (al_is_null(al_at_c<2>(li)) ||
        (al_truthy(xal_type_expr_p_with_eff(al_at_c<3>(li), tmap, epset, nullptr, true)) &&
          al_truthy(xal_type_pure_ok_p(al_at_c<3>(li))) &&
          al_truthy(xal_aval_guard_supported_p(al_at_c<3>(li)))))) {
      const auto body_bnd = xal_pure_add_syms(al_at_c<0>(li), al_narrow<XalSymSet>(bnd));
      const auto stk1 = xal_pure_push(al_reverse(al_at_c<4>(li)), body_bnd, rem);
      const auto stk2 = xal_pure_push(al_reverse(al_tail(expr)), bnd, stk1);
      return xal_check_expr_pure_loop(stk2, ctx, allowed, effects, vmap, tmap, epset);
    } else {
      return al_cons(nullptr, al_cat("purity violation in ", ctx, ": malformed or invalid lambda application"));
    }
  } else if (!al_is_sym(hd)) {
    return al_cons(nullptr, al_cat("purity violation in ", ctx, ": non-symbol call head"));
  } else if (al_eq(hd, al_sym("quote")) || al_eq(hd, al_sym("__xa_vec_lit"))) {
    return xal_check_expr_pure_loop(rem, ctx, allowed, effects, vmap, tmap, epset);
  } else if (al_truthy(xal_impure_op_p(hd))) {
    return al_cons(nullptr, al_cat("purity violation in ", ctx, ": forbidden impure form (", al_str(hd), " ...)"));
  } else if (al_eq(hd, al_sym("lambda"))) {
    const auto li = xal_parse_lambda_form(expr);
    if (al_is_null(li)) {
      return al_cons(nullptr, al_cat("purity violation in ", ctx, ": malformed or invalid lambda form"));
    } else if (al_truthy(al_at_c<5>(li))) {
      if ((!al_is_null(al_at_c<7>(li))) &&
        (!(al_truthy(xal_rest_list_type_p(al_at_c<7>(li), tmap, epset))))) {
        return al_cons(nullptr, al_cat("Type error: invalid &rest parameter type in lambda in ", ctx));
      } else {
        return al_cons(nullptr, al_cat("Lean verify error: variadic &rest parameter in lambda in ", ctx, " is unsupported in pure Lean extraction"));
      }
    } else if (al_truthy(xal_check_opt_types_valid_eff_p(al_at_c<1>(li), tmap, epset, nullptr, true)) &&
      al_truthy(xal_opt_types_pure_ok_p(al_at_c<1>(li))) &&
      al_truthy(xal_opt_types_aval_guard_supported_p(al_at_c<1>(li))) &&
      (al_is_null(al_at_c<2>(li)) ||
        (al_truthy(xal_type_expr_p_with_eff(al_at_c<3>(li), tmap, epset, nullptr, true)) &&
          al_truthy(xal_type_pure_ok_p(al_at_c<3>(li))) &&
          al_truthy(xal_aval_guard_supported_p(al_at_c<3>(li)))))) {
      const auto body_bnd = xal_pure_add_syms(al_at_c<0>(li), al_narrow<XalSymSet>(bnd));
      const auto stk1 = xal_pure_push(al_reverse(al_at_c<4>(li)), body_bnd, rem);
      return xal_check_expr_pure_loop(stk1, ctx, allowed, effects, vmap, tmap, epset);
    } else {
      return al_cons(nullptr, al_cat("purity violation in ", ctx, ": malformed or invalid lambda form"));
    }
  } else {
    return xal_check_pure_call_forms(hd, expr, bnd, rem, ctx, allowed, effects, vmap, tmap, epset);
  }
}

/// Validate structured forms and extend the worklist with their scoped subexpressions.
// local
[[nodiscard]] AlVal xal_check_pure_call_forms(auto hd, auto expr, auto bnd, auto rem, auto ctx, auto allowed, auto effects, auto vmap, auto tmap, auto epset) {
  if (al_eq(hd, al_sym("if")) && (xal_proper_list_len(expr) == int64_t{4})) {
    const auto test = al_head(al_tail(expr));
    return xal_check_expr_pure_loop(
      al_cons(al_cons(test, bnd), al_cons(al_cons(al_nth(int64_t{2}, expr), xal_key_refine_then(test, bnd)), al_cons(al_cons(al_nth(int64_t{3}, expr), bnd), rem))),
      ctx,
      allowed,
      effects,
      vmap,
      tmap,
      epset
    );
  } else if (al_eq(hd, al_sym("map")) &&
    (al_has(bnd, al_sym("make-map")) ||
      al_has(bnd, al_sym("map-put")) ||
      ((!al_is_null(effects)) && al_has(effects, al_sym("make-map"))) ||
      ((!al_is_null(effects)) && al_has(effects, al_sym("map-put"))))) {
    return al_cons(nullptr, al_cat("Lean verify error: shadowed map constructor in ", ctx));
  } else if (!(al_truthy(xal_verified_keys_p(expr, bnd)))) {
    return al_cons(nullptr, al_cat("Lean verify error: unbounded or identity-sensitive key in ", ctx, " (", al_str(hd), ")"));
  } else if (al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let")) || al_eq(hd, al_sym("let*"))) {
    if (xal_proper_list_p(expr) &&
      (xal_proper_list_len(expr) >= int64_t{3}) &&
      al_truthy(xal_valid_let_binds_eff_p(al_head(al_tail(expr)), tmap, epset)) &&
      (al_eq(hd, al_sym("let*")) ||
        al_truthy(xal_let_binds_no_dup_p(al_head(al_tail(expr)), AlMap{})))) {
      return xal_check_expr_pure_loop(
        xal_pure_push_let(
          al_head(al_tail(expr)),
          al_tail(al_tail(expr)),
          bnd,
          al_eq(hd, al_sym("let*")),
          rem
        ),
        ctx,
        allowed,
        effects,
        vmap,
        tmap,
        epset
      );
    } else {
      return al_cons(nullptr, al_cat("purity violation in ", ctx, ": malformed or duplicate ", al_str(hd), " bindings"));
    }
  } else if (al_eq(hd, al_sym("mv-let")) || al_eq(hd, al_sym("bind"))) {
    if (xal_proper_list_p(expr) &&
      (xal_proper_list_len(expr) >= int64_t{4}) &&
      xal_proper_list_p(al_head(al_tail(expr))) &&
      al_truthy(xal_valid_mv_binders_p(al_head(al_tail(expr)), tmap, epset, AlMap{}))) {
      const auto prod = al_nth(int64_t{2}, expr);
      const auto body_bnd = xal_pure_add_syms(
        xal_mv_binder_syms(al_head(al_tail(expr)), nullptr),
        al_narrow<XalSymSet>(bnd)
      );
      const auto stk1 = xal_pure_push(al_reverse(al_tail(al_tail(al_tail(expr)))), body_bnd, rem);
      const auto stk2 = [&]() -> AlVal {
        if (al_is_pair(prod) &&
          al_truthy(xaln_tag_p(prod, al_sym("values"))) &&
          xal_proper_list_p(prod)) {
          return xal_pure_push(al_reverse(al_tail(prod)), bnd, stk1);
        } else {
          return al_cons(al_cons(prod, bnd), stk1);
        }
      }();
      return xal_check_expr_pure_loop(stk2, ctx, allowed, effects, vmap, tmap, epset);
    } else {
      return al_cons(nullptr, al_cat("purity violation in ", ctx, ": malformed ", al_str(hd), " form"));
    }
  } else if (al_eq(hd, al_sym("values")) && (!(xal_proper_list_len(al_tail(expr)) == int64_t{1}))) {
    return al_cons(nullptr, al_cat("unsupported in verified model in ", ctx, ": (values ...) with ", al_str(xal_proper_list_len(al_tail(expr))), " value(s) is only modelled as the direct producer of bind/mv-let (the runtime returns only the first value in every other context)"));
  } else if (al_eq(hd, al_sym("cond"))) {
    if (xal_proper_list_p(expr) && al_truthy(xal_valid_clauses_p(al_tail(expr)))) {
      return xal_check_expr_pure_loop(
        xal_pure_push_cond_clauses_rev(al_reverse(al_tail(expr)), bnd, rem),
        ctx,
        allowed,
        effects,
        vmap,
        tmap,
        epset
      );
    } else {
      return al_cons(nullptr, al_cat("purity violation in ", ctx, ": malformed cond clauses"));
    }
  } else if (al_eq(hd, al_sym("case")) &&
    xal_proper_list_p(expr) &&
    al_truthy(xal_case_bare_vec_key_p(al_tail(expr)))) {
    return al_cons(nullptr, al_cat("Lean verify error: bare vector case key in ", ctx, " (the compiler reads #(a ...) as the key list (__xa_vec_lit a ...), so it matches each element", " and the symbol __xa_vec_lit, never the vector; write ((#(a ...)) ...) to match the vector)"));
  } else if (al_eq(hd, al_sym("case"))) {
    if (xal_proper_list_p(expr) &&
      (xal_proper_list_len(expr) >= int64_t{2}) &&
      al_truthy(xal_valid_case_clauses_p(al_tail(al_tail(expr)), nullptr))) {
      const auto scrut = al_head(al_tail(expr));
      const auto stk1 = xal_pure_push_case_clauses_rev(al_reverse(al_tail(al_tail(expr))), bnd, rem);
      return xal_check_expr_pure_loop(
        al_cons(al_cons(scrut, bnd), stk1),
        ctx,
        allowed,
        effects,
        vmap,
        tmap,
        epset
      );
    } else {
      return al_cons(nullptr, al_cat("purity violation in ", ctx, ": malformed case form"));
    }
  } else if (al_eq(hd, al_sym("match"))) {
    if (xal_proper_list_p(expr) &&
      (xal_proper_list_len(expr) >= int64_t{2}) &&
      xal_proper_list_p(al_tail(al_tail(expr)))) {
      const auto scrut = al_head(al_tail(expr));
      const auto mr = xal_pure_push_match_clauses_rev(al_reverse(al_tail(al_tail(expr))), bnd, vmap, rem);
      if (al_is_null(al_head(mr))) {
        return al_cons(nullptr, al_cat("purity violation in ", ctx, ": malformed match clause (check :when guard and body)"));
      } else {
        return xal_check_expr_pure_loop(
          al_cons(al_cons(scrut, bnd), al_tail(mr)),
          ctx,
          allowed,
          effects,
          vmap,
          tmap,
          epset
        );
      }
    } else {
      return al_cons(nullptr, al_cat("purity violation in ", ctx, ": malformed match form"));
    }
  } else {
    return xal_check_pure_regular_call(
      hd,
      expr,
      bnd,
      rem,
      ctx,
      allowed,
      effects,
      vmap,
      tmap,
      epset
    );
  }
}

/// Reject unmodelled or effectful calls and enqueue arguments of recognized calls.
// local
[[nodiscard]] AlVal xal_check_pure_regular_call(auto hd, auto expr, auto bnd, auto rem, auto ctx, auto allowed, auto effects, auto vmap, auto tmap, auto epset) {
  if ((!al_is_null(effects)) && al_has(effects, hd)) {
    return al_cons(nullptr, al_cat("purity violation in ", ctx, ": pure code cannot call effectful function ", al_str(hd), " (", al_get(effects, hd), ")"));
  } else if (xal_unmodeled_bytes_p(al_narrow<AlSym>(hd)) && (!(al_has(bnd, hd)))) {
    return al_cons(nullptr, al_cat("No Lean model for native primitive ", al_str(hd), " in ", ctx));
  } else if (al_eq(hd, al_sym("ffi-callback")) && (!(al_has(bnd, hd)))) {
    return al_cons(nullptr, al_cat("purity violation in ", ctx, ": ffi-callback is an opaque !ffi effect (static C callback address) with no Lean 4 model; annotate the function !ffi"));
  } else if (xal_proper_list_p(al_tail(expr)) &&
    al_truthy(xal_pure_builtin_p(hd)) &&
    (!(al_has(bnd, hd))) &&
    (!((!al_is_null(allowed)) && al_has(allowed, hd))) &&
    al_truthy(xal_builtin_arity_problem(hd, al_tail(expr)))) {
    return al_cons(nullptr, xal_builtin_arity_problem(hd, al_tail(expr)));
  } else if (al_truthy(xal_pure_special_p(hd)) ||
    al_truthy(xal_pure_builtin_p(hd)) ||
    al_truthy(xal_t18_contract_head_p(hd)) ||
    al_truthy(xal_t18a_expr_head_p(hd)) ||
    ((!al_is_null(allowed)) && al_has(allowed, hd))) {
    if (xal_proper_list_p(al_tail(expr))) {
      return xal_check_expr_pure_loop(
        xal_pure_push(al_reverse(al_tail(expr)), bnd, rem),
        ctx,
        allowed,
        effects,
        vmap,
        tmap,
        epset
      );
    } else {
      return al_cons(nullptr, al_cat("purity violation in ", ctx, ": improper call form (", al_str(hd), " ...)"));
    }
  } else {
    return al_cons(nullptr, al_cat("purity violation in ", ctx, ": disallowed or unmodeled op (", al_str(hd), " ...)"));
  }
}

/// Tail-recursive static purity, arity, key-safety, and model-coverage verifier over an expression worklist.
[[nodiscard]] AlVal xal_check_expr_pure_loop(auto stk, auto ctx, auto allowed, auto effects, auto vmap, auto tmap, auto epset) {
  if (al_is_null(stk)) {
    return al_cons(true, nullptr);
  } else {
    const auto item = al_head(stk);
    const auto expr = al_head(item);
    const auto bnd = al_tail(item);
    const auto rem = al_tail(stk);
    if (al_is_vec(expr)) {
      return xal_check_expr_pure_loop(rem, ctx, allowed, effects, vmap, tmap, epset);
    } else if (!al_is_pair(expr)) {
      if ((!al_is_sym(expr)) || al_is_null(expr) || al_eq(expr, true) || al_has(bnd, expr)) {
        return xal_check_expr_pure_loop(rem, ctx, allowed, effects, vmap, tmap, epset);
      } else if ((!al_is_null(vmap)) && al_has(vmap, expr) && al_is_null(al_at_c<2>(al_get(vmap, expr)))) {
        return al_cons(nullptr, al_cat("Lean verify error: bare nullary constructor ", al_str(expr), " is a function value at runtime (write (", al_str(expr), ") to construct it)"));
      } else if (al_truthy(xal_impure_op_p(expr)) || ((!al_is_null(effects)) && al_has(effects, expr))) {
        return al_cons(nullptr, al_cat("Lean verify error: effectful op/function cannot be used as value: ", al_str(expr)));
      } else if (al_truthy(xal_pure_special_p(expr))) {
        return al_cons(nullptr, al_cat("Lean verify error: special form cannot be used as value: ", al_str(expr)));
      } else if (xal_unmodeled_bytes_p(expr)) {
        return al_cons(nullptr, al_cat("No Lean model for native primitive ", al_str(expr), " in ", ctx));
      } else if ((((!al_is_null(allowed)) && al_has(allowed, expr)) || al_truthy(xal_pure_builtin_p(expr))) &&
        (!((!al_is_null(vmap)) && al_has(vmap, expr) && al_is_null(al_at_c<2>(al_get(vmap, expr)))))) {
        return al_cons(nullptr, al_cat("Lean verify error: first-class function value is unsupported: ", al_str(expr)));
      } else if (al_truthy(xal_known_type_sym_p(expr))) {
        return al_cons(nullptr, al_cat("Lean verify error: unbound variable ", al_str(expr), " in ", ctx, " (a type name used as a value, e.g. a return type written after the parameter list; the compiler rejects it with Unbound variable)"));
      } else {
        return xal_check_expr_pure_loop(rem, ctx, allowed, effects, vmap, tmap, epset);
      }
    } else {
      const auto hd = al_head(expr);
      return xal_check_pure_call_head(hd, expr, bnd, rem, ctx, allowed, effects, vmap, tmap, epset);
    }
  }
}

/// Lists collection type names that permit Alien's linear-ownership '!' prefix (e.g. !map, !vec).
[[nodiscard]] AlVal xal_bang_base_p(auto s) {
  return (al_equal(s, "vec") ||
    al_equal(s, "map") ||
    al_equal(s, "i64-vec") ||
    al_equal(s, "f64-vec") ||
    al_equal(s, "f32-vec") ||
    al_equal(s, "i32-vec") ||
    al_equal(s, "u8-vec") ||
    al_equal(s, "strbuf"));
}

/// Recognizes packed numeric vector base type names supporting length-indexed `(T N)` syntax.
// local
[[nodiscard]] bool xal_packed_vec_base_p(std::string s) {
  return (al_equal(s, "i64-vec") ||
    al_equal(s, "i32-vec") ||
    al_equal(s, "u8-vec") ||
    al_equal(s, "f64-vec") ||
    al_equal(s, "f32-vec"));
}

/// Validates a length-indexed vector bound: exact non-negative integer literal <= 1048576.
// local
[[nodiscard]] bool xal_vec_len_lit_p(auto n) {
  return (al_is_int(n) &&
    (!al_is_f64(n)) &&
    xal_is_int_str(al_str(n)) &&
    (n >= int64_t{0}) &&
    (n <= int64_t{1048576}));
}

/// Returns the exact length literal of a length-indexed packed numeric vector type, or nil otherwise.
// local
[[nodiscard]] AlVal xal_packed_vec_type_len(auto ty) {
  if (al_is_pair(ty) &&
    xal_proper_list_p(ty) &&
    (xal_proper_list_len(ty) == int64_t{2}) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))) &&
    (!(al_eq(al_head(ty), true))) &&
    xal_packed_vec_base_p(xal_unbang_type_str(al_head(ty))) &&
    xal_vec_len_lit_p(al_head(al_tail(ty)))) {
    return al_head(al_tail(ty));
  } else {
    return nullptr;
  }
}

/// Returns the exact length literal of any length-indexed vector type (`(vec T N)` or packed), or nil otherwise.
// local
[[nodiscard]] AlVal xal_vec_type_len(auto ty) {
  if (al_is_pair(ty) &&
    xal_proper_list_p(ty) &&
    (xal_proper_list_len(ty) == int64_t{3}) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))) &&
    (!(al_eq(al_head(ty), true))) &&
    al_equal(xal_unbang_type_str(al_head(ty)), "vec") &&
    xal_vec_len_lit_p(al_nth(int64_t{2}, ty))) {
    return al_nth(int64_t{2}, ty);
  } else {
    return xal_packed_vec_type_len(ty);
  }
}

/// Lowercases a type name and strips a valid leading linear-ownership '!' sigil.
[[nodiscard]] AlVal xal_unbang_type_str(auto sym) {
  const auto s = al_string_downcase(al_if(al_is_sym(sym), [&]() { return al_str(sym); }, [&]() { return sym; }));
  if ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{33})) {
    const auto base = al_sub(s, int64_t{1}, al_len(s));
    if (al_truthy(xal_bang_base_p(base))) {
      return base;
    } else {
      return s;
    }
  } else {
    return s;
  }
}

/// Recognizes built-in Alien type keywords (scalars, vectors, maps, lists, pairs, pids, futures).
[[nodiscard]] AlVal xal_known_type_sym_p(auto sym) {
  if (!al_is_sym(sym)) {
    return nullptr;
  } else {
    const auto s = xal_unbang_type_str(sym);
    return al_or(
      al_equal(s, "i64"),
      [&]() -> AlVal {
        return al_or(
          al_equal(s, "int"),
          [&]() -> AlVal {
            return al_or(
              al_equal(s, "integer"),
              [&]() -> AlVal {
                return al_or(
                  al_equal(s, "fixnum"),
                  [&]() -> AlVal {
                    return al_or(
                      al_equal(s, "num"),
                      [&]() -> AlVal {
                        return al_or(
                          al_equal(s, "number"),
                          [&]() -> AlVal {
                            return al_or(
                              al_equal(s, "f64"),
                              [&]() -> AlVal {
                                return al_or(
                                  al_equal(s, "float"),
                                  [&]() -> AlVal {
                                    return al_or(
                                      al_equal(s, "bool"),
                                      [&]() -> AlVal {
                                        return al_or(
                                          al_equal(s, "boolean"),
                                          [&]() -> AlVal {
                                            return al_or(
                                              al_equal(s, "str"),
                                              [&]() -> AlVal {
                                                return al_or(
                                                  al_equal(s, "string"),
                                                  [&]() -> AlVal {
                                                    return al_or(
                                                      al_equal(s, "sym"),
                                                      [&]() -> AlVal {
                                                        return al_or(
                                                          al_equal(s, "symbol"),
                                                          [&]() -> AlVal {
                                                            return al_or(
                                                              al_equal(s, "slice"),
                                                              [&]() -> AlVal {
                                                                return al_or(
                                                                  al_equal(s, "f64-vec"),
                                                                  [&]() -> AlVal {
                                                                    return al_or(
                                                                      al_equal(s, "i64-vec"),
                                                                      [&]() -> AlVal {
                                                                        return al_or(
                                                                          al_equal(s, "f32-vec"),
                                                                          [&]() -> AlVal {
                                                                            return al_or(
                                                                              al_equal(s, "i32-vec"),
                                                                              [&]() -> AlVal {
                                                                                return al_or(
                                                                                  al_equal(s, "u8-vec"),
                                                                                  [&]() -> AlVal {
                                                                                    return al_or(
                                                                                      al_equal(s, "vec"),
                                                                                      [&]() -> AlVal {
                                                                                        return al_or(
                                                                                          al_equal(s, "vector"),
                                                                                          [&]() -> AlVal {
                                                                                            return al_or(
                                                                                              al_equal(s, "pvec"),
                                                                                              [&]() -> AlVal {
                                                                                                return al_or(
                                                                                                  al_equal(s, "map"),
                                                                                                  [&]() -> AlVal {
                                                                                                    return al_or(
                                                                                                      al_equal(s, "pid"),
                                                                                                      [&]() -> AlVal {
                                                                                                        return al_or(
                                                                                                          al_equal(s, "any"),
                                                                                                          [&]() -> AlVal {
                                                                                                            return al_or(
                                                                                                              al_equal(s, "val"),
                                                                                                              [&]() -> AlVal {
                                                                                                                return al_or(
                                                                                                                  al_equal(s, "strbuf"),
                                                                                                                  [&]() -> AlVal {
                                                                                                                    return al_or(
                                                                                                                      al_equal(s, "list"),
                                                                                                                      [&]() -> AlVal {
                                                                                                                        return al_or(
                                                                                                                          al_equal(s, "pair"),
                                                                                                                          [&]() -> AlVal {
                                                                                                                            return al_or(
                                                                                                                              al_equal(s, "fn"),
                                                                                                                              [&]() -> AlVal {
                                                                                                                                return al_or(
                                                                                                                                  al_equal(s, "function"),
                                                                                                                                  [&]() -> AlVal {
                                                                                                                                    return al_or(al_equal(s, "future"), [&]() -> AlVal { return xal_t15_rec_sym_ok_p(s); });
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

/// Typed runtime guards of the AVal model (see the SOUNDNESS POLICY): AOT enforces runtime parameter, return,
/// and struct/data constructor field guards across i64 (61-bit fixnum, 64-bit for raw all-i64 structs), nullable
/// `(? T)`, length-only `(tuple ...)`, `pvec`, primitives, structs, and ADTs.
/// Tests whether a type annotation denotes a 61-bit fixnum-checked integer (Wave-T11: `i64`/`fixnum` only, never
/// the exact arbitrary-precision `int`, which carries no fix61 range).
[[nodiscard]] AlVal xal_i64_type_p(auto ty) {
  if (al_is_null(ty) || (!al_is_sym(ty))) {
    return nullptr;
  } else {
    const auto s = xal_unbang_type_str(ty);
    return (al_equal(s, "i64") || al_equal(s, "fixnum"));
  }
}

/// Tests whether a type annotation denotes the exact arbitrary-precision integer type `int` (alias `integer`).
[[nodiscard]] AlVal xal_int_exact_type_p(auto ty) {
  if (al_is_null(ty) || (!al_is_sym(ty))) {
    return nullptr;
  } else {
    const auto s = xal_unbang_type_str(ty);
    return (al_equal(s, "int") || al_equal(s, "integer"));
  }
}

/// Tests whether a type annotation denotes the numeric union `num` (alias `number`), which widens i64, int and f64.
[[nodiscard]] AlVal xal_num_type_p(auto ty) {
  if (al_is_null(ty) || (!al_is_sym(ty))) {
    return nullptr;
  } else {
    const auto s = xal_unbang_type_str(ty);
    return (al_equal(s, "num") || al_equal(s, "number"));
  }
}

/// Tests whether a type annotation denotes an IEEE-754 float (f64 or float).
[[nodiscard]] AlVal xal_f64_type_p(auto ty) {
  if (al_is_null(ty) || (!al_is_sym(ty))) {
    return nullptr;
  } else {
    const auto s = xal_unbang_type_str(ty);
    return (al_equal(s, "f64") || al_equal(s, "float"));
  }
}

/// Detects all-i64 field type lists used for raw-i64 struct detection.
[[nodiscard]] bool xal_all_i64_types_p(std::vector<AlVal> ftypes) {
  return xal_list_all_p(
    [=](auto ty) -> AlVal {
      return xal_i64_type_p(ty);
    },
    ftypes
  );
}

/// Detects whether a struct declaration qualifies for AOT's unboxed raw-i64 layout (non-generic, 1..6 i64 fields).
[[nodiscard]] AlVal xal_struct_raw_i64_p(auto srec) {
  const auto ftypes = al_at_c<2>(srec);
  const auto has_t = al_at_c<3>(srec);
  const auto tparams = al_at_c<4>(srec);
  const auto eparams = al_if((al_len(srec) >= int64_t{6}), [&]() { return al_at_c<5>(srec); }, [&]() { return nullptr; });
  return al_and(
    has_t,
    [&]() -> AlVal {
      return (al_is_null(tparams) &&
        al_is_null(eparams) &&
        al_is_pair(ftypes) &&
        (xal_proper_list_len(ftypes) <= int64_t{6}) &&
        xal_all_i64_types_p(ftypes));
    }
  );
}

/// Detects whether a struct declaration qualifies for AOT's unboxed raw-f64 layout (non-generic, 1..6 f64 fields).
[[nodiscard]] AlVal xal_struct_raw_f64_p(auto srec) {
  const auto ftypes = al_at_c<2>(srec);
  const auto has_t = al_at_c<3>(srec);
  const auto tparams = al_at_c<4>(srec);
  const auto eparams = al_if((al_len(srec) >= int64_t{6}), [&]() { return al_at_c<5>(srec); }, [&]() { return nullptr; });
  return al_and(
    has_t,
    [&]() -> AlVal {
      return (al_is_null(tparams) &&
        al_is_null(eparams) &&
        al_is_pair(ftypes) &&
        (xal_proper_list_len(ftypes) <= int64_t{6}) &&
        xal_list_all_p(
          [=](auto ty) -> AlVal {
            return xal_f64_type_p(ty);
          },
          ftypes
        ));
    }
  );
}

/// Emits the Lean `AVal -> Bool` runtime type-guard predicate matching AOT's subtag check for struct `sn` (152/120/104).
[[nodiscard]] AlVal xal_struct_guard_pred(auto sn, auto srec) {
  if (al_truthy(xal_t21a_nt_srec_p(srec))) {
    return xal_t21a_nt_guard_pred(srec);
  } else {
    const auto tag = xal_lean_str(al_cat("__struct_", al_str(sn)));
    const auto nf = al_str(xal_proper_list_len(al_at_c<1>(srec)));
    if (al_truthy(xal_struct_raw_i64_p(srec))) {
      return al_cat("(aIsRawStruct 0 ", tag, " ", nf, ")");
    } else if (al_truthy(xal_struct_raw_f64_p(srec))) {
      return al_cat("(aIsRawStruct 1 ", tag, " ", nf, ")");
    } else {
      return al_cat("(aIsBoxedStruct ", tag, " ", nf, ")");
    }
  }
}

/// Strips one or more leading `(? ...)` nullable wrappers, returning `(cons is-opt inner-type)`.
[[nodiscard]] AlVal xal_unwrap_opt_type(auto ty, auto is_opt) {
  if (al_is_pair(ty) &&
    xal_proper_list_p(ty) &&
    al_is_sym(al_head(ty)) &&
    al_equal(xal_unbang_type_str(al_head(ty)), "?") &&
    al_is_pair(al_tail(ty)) &&
    al_is_null(al_tail(al_tail(ty)))) {
    return xal_unwrap_opt_type(al_head(al_tail(ty)), true);
  } else {
    return al_cons(is_opt, ty);
  }
}

/// Unwraps `(struct Name)` to `Name` only when `Name` is a declared struct or ADT in `tenv`.
[[nodiscard]] AlVal xal_unwrap_struct_type(auto ty, auto tenv) {
  if (al_is_pair(ty) &&
    xal_proper_list_p(ty) &&
    al_is_sym(al_head(ty)) &&
    al_equal(xal_unbang_type_str(al_head(ty)), "struct") &&
    al_is_pair(al_tail(ty)) &&
    al_is_null(al_tail(al_tail(ty))) &&
    al_is_sym(al_head(al_tail(ty))) &&
    al_truthy([&]() -> AlVal {
      const auto nm = al_head(al_tail(ty));
      const auto smap = xal_tenv_smap(tenv);
      const auto dmap = xal_tenv_dmap(tenv);
      return (((!al_is_null(smap)) && al_has(smap, nm)) || ((!al_is_null(dmap)) && al_has(dmap, nm)));
    }())) {
    return al_head(al_tail(ty));
  } else {
    return ty;
  }
}

/// Wraps an emitted AVal function body with AOT-faithful parameter and return runtime type guards.
[[nodiscard]] AlVal xal_fn_i64_guard(auto d, auto bstr, auto tenv) {
  const auto pnames = xal_list_map(
    [=](auto p) -> AlVal {
      return xal_lean_var(p);
    },
    al_at_c<1>(d)
  );
  const auto rbody = xal_aval_wrap_ret_guard_def(al_at_c<4>(d), bstr, tenv);
  return xal_aval_wrap_params_guards(pnames, al_at_c<3>(d), rbody, tenv, nullptr);
}

/// Wraps a constructor or struct body expression with AOT-faithful runtime field type guards.
[[nodiscard]] AlVal xal_field_conds(auto ftypes, auto names, auto body, auto tenv, auto allow_big) {
  return xal_aval_wrap_params_guards(names, ftypes, body, tenv, allow_big);
}

/// data-constructor application: bind the already-emitted arguments so the guard and the value share one evaluation.
[[nodiscard]] std::string xal_data_ctor_wrap(std::string tag, std::vector<AlVal> ftypes, XalStrList es, auto tenv) {
  const auto names = xal_data_ctor_names(xal_proper_list_len(es), int64_t{1}, {});
  const auto elems = al_cons(al_cat("AVal.err ", xal_lean_str(tag)), names);
  const auto vecs = al_cat("(AVal.vec [", xal_join(elems, ", "), "])");
  const auto inner = xal_field_conds(ftypes, names, vecs, tenv, nullptr);
  return al_cat("(", xal_data_ctor_lets(names, es), inner, ")");
}

/// Generates temporary Lean let-binder names (__xg1, __xg2, ...) to evaluate constructor args once.
[[nodiscard]] XalStrList xal_data_ctor_names(int64_t n, int64_t i, XalStrList acc) {
  if (i > n) {
    return al_reverse(acc);
  } else {
    return xal_data_ctor_names(
      n,
      al_fx_add(i, int64_t{1}),
      al_cons(al_cat("__xg", al_str(i)), acc)
    );
  }
}

/// Formats chained Lean `let __xgN := expr;` bindings preceding a guarded data constructor vector.
[[nodiscard]] std::string xal_data_ctor_lets(XalStrList names, XalStrList es) {
  if (al_list_empty(names)) {
    return "";
  } else {
    return al_cat("let ", al_head(names), " := ", al_head(es), "; ", xal_data_ctor_lets(al_tail(names), al_tail(es)));
  }
}

/// Tail-recursively parses bare, typed (x ty), refined (x ty pred), and optional trailing `&rest` parameter declarations.
[[nodiscard]] AlVal xal_parse_param_list_loop(auto ps, auto allow_rest, auto names, auto types, auto has_t, auto preqs) {
  if (al_is_null(ps)) {
    return al_cons(true, std::vector<AlVal>{
      al_reverse(names),
      al_reverse(types),
      has_t,
      al_reverse(preqs),
      nullptr,
      nullptr,
      nullptr,
    });
  } else if (!al_is_pair(ps)) {
    return al_cons(nullptr, nullptr);
  } else {
    const auto p = al_head(ps);
    if (al_truthy(xal_rest_sym_p(p))) {
      if (al_truthy(allow_rest) && al_is_pair(al_tail(ps)) && al_is_null(al_tail(al_tail(ps)))) {
        const auto rp = al_head(al_tail(ps));
        if (al_is_sym(rp) &&
          (!al_is_null(rp)) &&
          (!(al_eq(rp, true))) &&
          (!al_truthy(xal_rest_sym_p(rp)))) {
          return al_cons(true, std::vector<AlVal>{
            al_reverse(names),
            al_reverse(types),
            has_t,
            al_reverse(preqs),
            true,
            rp,
            nullptr,
          });
        } else if (al_is_pair(rp) &&
          xal_proper_list_p(rp) &&
          (xal_proper_list_len(rp) == int64_t{2}) &&
          al_is_sym(al_head(rp)) &&
          (!al_is_null(al_head(rp))) &&
          (!(al_eq(al_head(rp), true))) &&
          (!al_truthy(xal_rest_sym_p(al_head(rp)))) &&
          (!al_is_null(al_head(al_tail(rp)))) &&
          (!(al_eq(al_head(al_tail(rp)), true))) &&
          (!(al_eq(al_head(al_tail(rp)), al_sym("_"))))) {
          return al_cons(true, std::vector<AlVal>{
            al_reverse(names),
            al_reverse(types),
            true,
            al_reverse(preqs),
            true,
            al_head(rp),
            al_head(al_tail(rp)),
          });
        } else {
          return al_cons(nullptr, nullptr);
        }
      } else {
        return al_cons(nullptr, nullptr);
      }
    } else if (al_is_sym(p)) {
      return xal_parse_param_list_loop(
        al_tail(ps),
        allow_rest,
        al_cons(p, names),
        al_cons(nullptr, types),
        has_t,
        preqs
      );
    } else if (al_is_pair(p) &&
      (xal_proper_list_len(p) == int64_t{2}) &&
      al_is_sym(al_head(p)) &&
      (!al_is_null(al_head(p))) &&
      (!al_truthy(xal_rest_sym_p(al_head(p))))) {
      return xal_parse_param_list_loop(
        al_tail(ps),
        allow_rest,
        al_cons(al_head(p), names),
        al_cons(al_head(al_tail(p)), types),
        true,
        preqs
      );
    } else if (al_is_pair(p) &&
      (xal_proper_list_len(p) == int64_t{3}) &&
      al_is_sym(al_head(p)) &&
      (!al_is_null(al_head(p))) &&
      (!al_truthy(xal_rest_sym_p(al_head(p))))) {
      return xal_parse_param_list_loop(
        al_tail(ps),
        allow_rest,
        al_cons(al_head(p), names),
        al_cons(al_head(al_tail(p)), types),
        true,
        al_cons(al_nth(int64_t{2}, p), preqs)
      );
    } else {
      return al_cons(nullptr, nullptr);
    }
  }
}

/// Parses a parameter list with explicit control over whether a trailing `&rest` parameter is permitted.
[[nodiscard]] AlVal xal_parse_param_list_with(auto ps, auto allow_rest) {
  return xal_parse_param_list_loop(ps, allow_rest, nullptr, nullptr, nullptr, nullptr);
}

/// Parses a struct/variant field list (disallowing `&rest`) into names, type annotations, typed-flag, and preconditions.
[[nodiscard]] AlVal xal_parse_param_list(auto ps) {
  return xal_parse_param_list_with(ps, nullptr);
}

/// Recognizes the `->` return-type delimiter symbol in function headers.
[[nodiscard]] AlVal xal_arrow_sym_p(auto x) {
  return (al_is_sym(x) && al_equal(al_str(x), "->"));
}

/// Checks whether a form is a symbol starting with `!`, identifying capability annotations.
[[nodiscard]] AlVal xal_sym_bang_p(auto x) {
  return al_and(
    al_is_sym(x),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto s = al_str(x);
        return ((al_len(s) > int64_t{0}) && (al_at_c<0>(s) == int64_t{33}));
      }();
    }
  );
}

/// Validates a normalized capability name against Alien's supported effect capabilities.
[[nodiscard]] AlVal xal_cap_name_valid_p(auto low) {
  return (al_equal(low, "io") ||
    al_equal(low, "fs-ro") ||
    al_equal(low, "fs-rw") ||
    al_equal(low, "fs") ||
    al_equal(low, "net") ||
    al_equal(low, "exec") ||
    al_equal(low, "actors") ||
    al_equal(low, "jit") ||
    al_equal(low, "try") ||
    al_equal(low, "dyn") ||
    al_equal(low, "ffi"));
}

/// Tests whether a symbol is a valid effect variable (`!e` where `e` is not a builtin cap, `pure`, or unique base).
[[nodiscard]] AlVal xal_eff_var_sym_p(auto sym) {
  if (!al_is_sym(sym)) {
    return nullptr;
  } else {
    const auto raw = al_str(sym);
    if ((al_len(raw) < int64_t{2}) || (!(al_at_c<0>(raw) == int64_t{33}))) {
      return nullptr;
    } else {
      const auto low = al_string_downcase(al_sub(raw, int64_t{1}, al_len(raw)));
      return ((xal_last_slash_loop(low, int64_t{0}, int64_t{-1}) < int64_t{0}) &&
        (!(al_equal(low, "pure"))) &&
        (!al_truthy(xal_cap_name_valid_p(low))) &&
        (!al_truthy(xal_bang_base_p(low))));
    }
  }
}

/// Tests whether an effect specifier contains any concrete impure capability (`!io`, `!fs`, ..., `!dyn`).
[[nodiscard]] AlVal xal_eff_has_concrete_cap_p(auto eff) {
  if (al_is_null(eff)) {
    return nullptr;
  } else if (al_is_sym(eff)) {
    const auto raw = al_str(eff);
    return al_and(
      (al_len(raw) >= int64_t{2}),
      [&]() -> AlVal {
        return al_and(
          (al_at_c<0>(raw) == int64_t{33}),
          [&]() -> AlVal {
            return xal_cap_name_valid_p(al_string_downcase(al_sub(raw, int64_t{1}, al_len(raw))));
          }
        );
      }
    );
  } else if (al_is_pair(eff)) {
    return al_or(
      xal_eff_has_concrete_cap_p(al_head(eff)),
      [&]() -> AlVal {
        return xal_eff_has_concrete_cap_p(al_tail(eff));
      }
    );
  } else {
    return nullptr;
  }
}

/// Detects whether a type expression mentions `future` or `(future T)` anywhere (impure concurrency).
[[nodiscard]] AlVal xal_type_has_future_p(auto ty) {
  if (al_is_null(ty)) {
    return nullptr;
  } else if (al_is_sym(ty)) {
    return al_equal(xal_unbang_type_str(ty), "future");
  } else if (al_is_pair(ty)) {
    return al_or(
      xal_type_has_future_p(al_head(ty)),
      [&]() -> AlVal {
        return xal_type_has_future_p(al_tail(ty));
      }
    );
  } else {
    return nullptr;
  }
}

/// Detects whether a type expression contains any 3-arg `(fn (...) R eff)` with a concrete impure capability.
[[nodiscard]] AlVal xal_type_has_impure_fn_p(auto ty) {
  if (al_is_null(ty) || (!al_is_pair(ty))) {
    return nullptr;
  } else if (xal_proper_list_p(ty) &&
    al_is_sym(al_head(ty)) &&
    al_truthy([&]() -> AlVal {
      const auto s = xal_unbang_type_str(al_head(ty));
      return (al_equal(s, "fn") || al_equal(s, "function"));
    }()) &&
    (xal_proper_list_len(al_tail(ty)) == int64_t{3})) {
    return al_or(
      xal_eff_has_concrete_cap_p(al_nth(int64_t{3}, ty)),
      [&]() -> AlVal {
        return al_or(
          xal_type_has_impure_fn_p(al_nth(int64_t{1}, ty)),
          [&]() -> AlVal {
            return xal_type_has_impure_fn_p(al_nth(int64_t{2}, ty));
          }
        );
      }
    );
  } else {
    return al_or(
      xal_type_has_impure_fn_p(al_head(ty)),
      [&]() -> AlVal {
        return xal_type_has_impure_fn_p(al_tail(ty));
      }
    );
  }
}

/// Checks that a type expression is admissible in pure Lean extraction (no `future`, concrete impure `fn` caps, or impure effect instantiations).
[[nodiscard]] AlVal xal_type_pure_ok_p(auto ty) {
  return ((!al_truthy(xal_type_has_future_p(ty))) &&
    (!al_truthy(xal_type_has_impure_fn_p(ty))) &&
    (!al_truthy(xal_eff_has_concrete_cap_p(ty))));
}

/// Verifies pure-type admissibility across a list of optional type expressions (nil entries are untyped).
[[nodiscard]] AlVal xal_opt_types_pure_ok_p(auto tys) {
  if (al_is_null(tys)) {
    return true;
  } else if (al_is_null(al_head(tys)) || al_truthy(xal_type_pure_ok_p(al_head(tys)))) {
    return xal_opt_types_pure_ok_p(al_tail(tys));
  } else {
    return nullptr;
  }
}

/// Verifies pure-type admissibility across all variant field types of a `data` declaration.
[[nodiscard]] AlVal xal_variants_types_pure_ok_p(auto vs) {
  if (al_is_null(vs)) {
    return true;
  } else if (al_truthy(xal_opt_types_pure_ok_p(al_at_c<2>(al_head(vs))))) {
    return xal_variants_types_pure_ok_p(al_tail(vs));
  } else {
    return nullptr;
  }
}

/// Validates each capability or effect variable inside a parenthesized `(fn (...) R (!c1 !e))` effect list.
[[nodiscard]] AlVal xal_fn_eff_list_valid_p(auto xs, auto epset, auto allow_any_eff) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return nullptr;
  } else {
    const auto el = al_head(xs);
    if (!al_is_sym(el)) {
      return nullptr;
    } else {
      const auto raw = al_str(el);
      if ((al_len(raw) < int64_t{2}) || (!(al_at_c<0>(raw) == int64_t{33}))) {
        return nullptr;
      } else {
        const auto low = al_string_downcase(al_sub(raw, int64_t{1}, al_len(raw)));
        if (al_truthy(xal_cap_name_valid_p(low)) ||
          (al_truthy(xal_eff_var_sym_p(el)) &&
            (al_truthy(allow_any_eff) ||
              ((!al_is_null(epset)) && al_has(epset, al_string_downcase(raw)))))) {
          return xal_fn_eff_list_valid_p(al_tail(xs), epset, allow_any_eff);
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Validates the 3rd effect argument of `(fn (A ...) R eff)`: `()`, `!pure`, `!cap`, declared `!e`, or `(!c1 !e)`.
[[nodiscard]] AlVal xal_fn_eff_spec_valid_with_p(auto eff, auto epset, auto allow_any_eff) {
  if (al_is_null(eff)) {
    return true;
  } else if (al_is_sym(eff)) {
    const auto raw = al_str(eff);
    if ((al_len(raw) < int64_t{2}) || (!(al_at_c<0>(raw) == int64_t{33}))) {
      return nullptr;
    } else {
      const auto low = al_string_downcase(al_sub(raw, int64_t{1}, al_len(raw)));
      return al_or(
        al_equal(low, "pure"),
        [&]() -> AlVal {
          return al_or(
            xal_cap_name_valid_p(low),
            [&]() -> AlVal {
              return al_and(
                xal_eff_var_sym_p(eff),
                [&]() -> AlVal {
                  return al_or(
                    allow_any_eff,
                    [&]() -> AlVal {
                      return ((!al_is_null(epset)) && al_has(epset, al_string_downcase(raw)));
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  } else if (al_is_pair(eff) && xal_proper_list_p(eff)) {
    return xal_fn_eff_list_valid_p(eff, epset, allow_any_eff);
  } else {
    return nullptr;
  }
}

/// Validates a `(fn (...) R eff)` effect argument against the function's declared effect-variable set.
[[nodiscard]] AlVal xal_fn_eff_spec_valid_p(auto eff, auto epset) {
  return xal_fn_eff_spec_valid_with_p(eff, epset, nullptr);
}

/// Checks syntactic validity of a `(fn (...) R eff)` effect argument before per-definition effect-scope binding.
[[nodiscard]] AlVal xal_fn_eff_spec_shape_p(auto eff) {
  return xal_fn_eff_spec_valid_with_p(eff, nullptr, true);
}

/// Tests whether a header token is a single `!cap` symbol or a `(!cap1 !cap2 ...)` capability list.
[[nodiscard]] AlVal xal_cap_form_p(auto c0) {
  return al_or(
    xal_sym_bang_p(c0),
    [&]() -> AlVal {
      return al_and(al_is_pair(c0), [&]() -> AlVal { return xal_sym_bang_p(al_head(c0)); });
    }
  );
}

/// Parses one `!cap` or declared `!e` annotation on a `def` header, rejecting `!pure` and undeclared effect vars.
[[nodiscard]] AlVal xal_parse_one_cap_with(auto sym, auto epset) {
  if (!al_is_sym(sym)) {
    return al_cons(nullptr, al_cat("Unknown capability annotation: ", al_str(sym)));
  } else {
    const auto raw = al_str(sym);
    if ((al_len(raw) < int64_t{2}) || (!(al_at_c<0>(raw) == int64_t{33}))) {
      return al_cons(nullptr, al_cat("Unknown capability annotation: ", raw));
    } else {
      const auto low = al_string_downcase(al_sub(raw, int64_t{1}, al_len(raw)));
      const auto full_low = al_string_downcase(raw);
      if (al_equal(low, "pure")) {
        return al_cons(nullptr, "Capability error: functions are pure by default; !pure is removed");
      } else if (al_truthy(xal_cap_name_valid_p(low))) {
        return al_cons(true, al_cons(al_sym("concrete"), low));
      } else if (al_truthy(xal_eff_var_sym_p(sym)) && (!al_is_null(epset)) && al_has(epset, full_low)) {
        return al_cons(true, al_cons(al_sym("evar"), full_low));
      } else if (al_truthy(xal_eff_var_sym_p(sym))) {
        return al_cons(nullptr, al_cat("Capability error: undeclared effect variable ", raw));
      } else {
        return al_cons(nullptr, al_cat("Unknown capability annotation: ", raw));
      }
    }
  }
}

/// Parses and validates one `!cap` annotation without declared effect variables.
[[nodiscard]] AlVal xal_parse_one_cap(auto sym) {
  return xal_parse_one_cap_with(sym, nullptr);
}

/// Validates every capability or effect variable in a parenthesized cap list, marking `'effect` if any concrete cap appears.
[[nodiscard]] AlVal xal_parse_cap_list_loop_with(auto xs, auto epset, auto hasother, auto has_concrete, auto acc) {
  if (al_is_null(xs)) {
    if (al_is_null(hasother)) {
      return al_cons(nullptr, "Unknown capability annotation: empty capability list");
    } else {
      return al_cons(true, std::vector<AlVal>{
        (al_truthy(has_concrete) ? al_sym("effect") : al_sym("pure")),
        nullptr,
        al_bytes_concat(al_reverse(al_cons(")", acc))),
      });
    }
  } else if (!al_is_pair(xs)) {
    return al_cons(nullptr, "Unknown capability annotation: invalid capability list");
  } else {
    return xal_let_ok(
      (pr(xal_parse_one_cap_with(al_head(xs), epset)))(),
      [&]() -> AlVal {
        const auto sep = (al_is_null(al_tail(acc)) ? "" : " ");
        const auto nacc = al_cons(al_str(al_head(xs)), al_cons(sep, acc));
        const auto nc = al_or(has_concrete, [&]() -> AlVal { return al_eq(al_head(pr), al_sym("concrete")); });
        return xal_parse_cap_list_loop_with(al_tail(xs), epset, true, nc, nacc);
      }()
    );
  }
}

/// Parses a `def` capability spec with declared effect variables, returning `(vec cap-mode cap-err cap-spec)`.
[[nodiscard]] AlVal xal_parse_fn_cap_spec_with(auto c0, auto epset) {
  if (al_is_sym(c0)) {
    const auto pr = xal_parse_one_cap_with(c0, epset);
    if (al_is_null(al_head(pr))) {
      return std::vector<AlVal>{al_sym("effect"), al_tail(pr), al_str(c0)};
    } else {
      return std::vector<AlVal>{
        (al_eq(al_head(al_tail(pr)), al_sym("concrete")) ? al_sym("effect") : al_sym("pure")),
        nullptr,
        al_str(c0),
      };
    }
  } else if (al_is_pair(c0) && xal_proper_list_p(c0)) {
    const auto res = xal_parse_cap_list_loop_with(c0, epset, nullptr, nullptr, al_list("("));
    if (al_is_null(al_head(res))) {
      return std::vector<AlVal>{al_sym("effect"), al_tail(res), ""};
    } else {
      return al_tail(res);
    }
  } else {
    return std::vector<AlVal>{
      al_sym("effect"),
      "Unknown capability annotation: invalid capability spec",
      "",
    };
  }
}

/// Returns `(vec cap-mode cap-err cap-spec)` for a `def` capability spec with no effect variables in scope.
[[nodiscard]] AlVal xal_parse_fn_cap_spec(auto c0) {
  return xal_parse_fn_cap_spec_with(c0, nullptr);
}

/// Validates that every element of a type-argument list is a well-formed Alien type expression under `epset`.
[[nodiscard]] AlVal xal_type_expr_list_eff_p(auto xs, auto tmap, auto epset, auto allow_bang) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) &&
    al_truthy(xal_type_expr_p_with_eff(al_head(xs), tmap, epset, allow_bang, true))) {
    return xal_type_expr_list_eff_p(al_tail(xs), tmap, epset, allow_bang);
  } else {
    return nullptr;
  }
}

/// Validates that every element of a type-argument list is a well-formed Alien type expression.
[[nodiscard]] AlVal xal_type_expr_list_p(auto xs, auto tmap, auto allow_bang) {
  return xal_type_expr_list_eff_p(xs, tmap, nullptr, allow_bang);
}

/// Validates union `(or T1 T2 ...)` members: forbids `!unique`, rejects all-nil unions, allows `nil` beside non-nil types.
[[nodiscard]] AlVal xal_or_member_list_eff_p(auto xs, auto tmap, auto epset, auto has_non_nil, auto in_arg) {
  if (al_is_null(xs)) {
    return has_non_nil;
  } else if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_is_null(al_head(xs))) {
    return xal_or_member_list_eff_p(al_tail(xs), tmap, epset, has_non_nil, in_arg);
  } else if (!al_is_null(xal_t12_symlit_name(al_head(xs)))) {
    return al_and(
      al_is_null(in_arg),
      [&]() -> AlVal {
        return xal_or_member_list_eff_p(al_tail(xs), tmap, epset, true, in_arg);
      }
    );
  } else if (al_truthy(xal_type_expr_p_with_eff(al_head(xs), tmap, epset, nullptr, true))) {
    return xal_or_member_list_eff_p(al_tail(xs), tmap, epset, true, in_arg);
  } else {
    return nullptr;
  }
}

/// Converts a header's ordered parameter list into a `tmap` entry (`0` for arity-0, else `'type`/`'eff` kind list).
// local
[[nodiscard]] AlVal xal_tmap_entry_from_params_loop(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xal_tmap_entry_from_params_loop(
      al_tail(ps),
      al_cons((al_truthy(xal_eff_var_sym_p(al_head(ps))) ? al_sym("eff") : al_sym("type")), acc)
    );
  }
}

/// Encodes a type declaration's header parameter list as `0` or an ordered `'type`/`'eff` kind list.
// local
[[nodiscard]] AlVal xal_tmap_entry_from_params(auto all_params) {
  if (al_is_null(all_params)) {
    return int64_t{0};
  } else {
    return xal_tmap_entry_from_params_loop(all_params, nullptr);
  }
}

/// Tests whether a `tmap` entry denotes an arity-0 type or bound type parameter.
// local
[[nodiscard]] AlVal xal_tmap_entry_is_zero_p(auto ent) {
  return (al_is_int(ent) && (ent == int64_t{0}));
}

/// Returns the total parameter arity of a `tmap` entry (`0` for arity-0, list length for generic, `-1` if absent).
// local
[[nodiscard]] AlVal xal_tmap_entry_arity(auto ent) {
  if (al_is_int(ent)) {
    return ent;
  } else if (al_is_pair(ent)) {
    return xal_proper_list_len(ent);
  } else {
    return int64_t{-1};
  }
}

/// Validates positional type and effect arguments against a generic declaration's `'type`/`'eff` kind list.
// local
[[nodiscard]] AlVal xal_check_type_app_args_eff_p(auto args, auto kinds, auto tmap, auto epset) {
  if (al_is_null(args) && al_is_null(kinds)) {
    return true;
  } else if (al_is_null(args) || al_is_null(kinds) || (!al_is_pair(args)) || (!al_is_pair(kinds))) {
    return nullptr;
  } else if (al_eq(al_head(kinds), al_sym("eff"))) {
    if (al_truthy(xal_fn_eff_spec_valid_p(al_head(args), epset))) {
      return xal_check_type_app_args_eff_p(al_tail(args), al_tail(kinds), tmap, epset);
    } else {
      return nullptr;
    }
  } else if (al_truthy(xal_type_expr_p_with_eff(al_head(args), tmap, epset, nullptr, true))) {
    return xal_check_type_app_args_eff_p(al_tail(args), al_tail(kinds), tmap, epset);
  } else {
    return nullptr;
  }
}

/// Filters only value-type arguments from a use-site argument list matching a declaration's ordered header params.
// local
[[nodiscard]] AlVal xal_filter_type_args(auto targs, auto all_params, auto acc) {
  if (al_is_null(targs) || al_is_null(all_params)) {
    return al_reverse(acc);
  } else if (al_truthy(xal_eff_var_sym_p(al_head(all_params)))) {
    return xal_filter_type_args(al_tail(targs), al_tail(all_params), acc);
  } else {
    return xal_filter_type_args(al_tail(targs), al_tail(all_params), al_cons(al_head(targs), acc));
  }
}

/// Verifies that no effect-position argument in a generic type application contains a concrete impure capability.
// local
[[nodiscard]] AlVal xal_eff_args_pure_p(auto targs, auto all_params) {
  if (al_is_null(targs) || al_is_null(all_params)) {
    return true;
  } else if (al_truthy(xal_eff_var_sym_p(al_head(all_params)))) {
    if (al_truthy(xal_eff_has_concrete_cap_p(al_head(targs)))) {
      return nullptr;
    } else {
      return xal_eff_args_pure_p(al_tail(targs), al_tail(all_params));
    }
  } else {
    return xal_eff_args_pure_p(al_tail(targs), al_tail(all_params));
  }
}

/// Recognizes valid built-in, nullable, union, parameterized pid, length-indexed vec, tuple, future, effect-annotated fn, and user Alien type expressions.
[[nodiscard]] AlVal xal_type_expr_p_with_eff(auto expr, auto tmap, auto epset, auto allow_bang, auto in_arg) {
  if (al_truthy(xal_t14_ref_type_p(expr))) {
    return xal_type_expr_p_with_eff(al_head(al_tail(expr)), tmap, epset, nullptr, nullptr);
  } else if (al_truthy(xal_t18_ctr_type_p(expr))) {
    return true;
  } else if (al_is_null(expr)) {
    return al_is_null(in_arg);
  } else if (al_is_sym(expr)) {
    if (al_eq(expr, true) || al_eq(expr, al_sym("_"))) {
      return al_is_null(in_arg);
    } else if (al_truthy(xal_sym_bang_p(expr))) {
      return al_and(allow_bang, [&]() -> AlVal { return xal_known_type_sym_p(expr); });
    } else {
      return al_or(
        xal_known_type_sym_p(expr),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(tmap)),
            [&]() -> AlVal {
              return al_and(
                al_has(tmap, expr),
                [&]() -> AlVal {
                  return xal_tmap_entry_is_zero_p(al_get(tmap, expr));
                }
              );
            }
          );
        }
      );
    }
  } else if (al_is_pair(expr) &&
    xal_proper_list_p(expr) &&
    al_is_sym(al_head(expr)) &&
    (!al_is_null(al_head(expr))) &&
    (!(al_truthy(xaln_tag_p(expr, true))))) {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    const auto has_bang = xal_sym_bang_p(hd);
    const auto s = xal_unbang_type_str(hd);
    const auto n = xal_proper_list_len(args);
    if (al_eq(hd, al_sym("quote"))) {
      return (al_is_null(in_arg) && (!al_is_null(xal_t12_symlit_name(expr))));
    } else if (al_truthy(has_bang)) {
      return al_and(
        allow_bang,
        [&]() -> AlVal {
          return [&]() -> AlVal {
            if (al_equal(s, "vec")) {
              if (n == int64_t{1}) {
                return xal_type_expr_p_with_eff(al_head(args), tmap, epset, nullptr, true);
              } else if (n == int64_t{2}) {
                return al_and(
                  xal_type_expr_p_with_eff(al_head(args), tmap, epset, nullptr, true),
                  [&]() -> AlVal {
                    return xal_t12_vlen_slot_ok_p(al_head(al_tail(args)), tmap);
                  }
                );
              } else {
                return nullptr;
              }
            } else if (xal_packed_vec_base_p(s)) {
              return al_and(
                (n == int64_t{1}),
                [&]() -> AlVal {
                  return xal_t12_vlen_slot_ok_p(al_head(args), tmap);
                }
              );
            } else if (al_equal(s, "map")) {
              return al_and(
                (n == int64_t{2}),
                [&]() -> AlVal {
                  return xal_type_expr_list_eff_p(args, tmap, epset, nullptr);
                }
              );
            } else {
              return nullptr;
            }
          }();
        }
      );
    } else if (al_equal(s, "vec")) {
      if (n == int64_t{1}) {
        return xal_type_expr_p_with_eff(al_head(args), tmap, epset, nullptr, true);
      } else if (n == int64_t{2}) {
        return al_and(
          xal_type_expr_p_with_eff(al_head(args), tmap, epset, nullptr, true),
          [&]() -> AlVal {
            return xal_t12_vlen_slot_ok_p(al_head(al_tail(args)), tmap);
          }
        );
      } else {
        return nullptr;
      }
    } else if (xal_packed_vec_base_p(s)) {
      return al_and(
        (n == int64_t{1}),
        [&]() -> AlVal {
          return xal_t12_vlen_slot_ok_p(al_head(args), tmap);
        }
      );
    } else if (al_equal(s, "list") ||
      al_equal(s, "pvec") ||
      al_equal(s, "?") ||
      al_equal(s, "future") ||
      al_equal(s, "pid")) {
      return al_and(
        (n == int64_t{1}),
        [&]() -> AlVal {
          return xal_type_expr_p_with_eff(al_head(args), tmap, epset, nullptr, true);
        }
      );
    } else if (al_equal(s, "or")) {
      return al_and(
        (n >= int64_t{2}),
        [&]() -> AlVal {
          return xal_or_member_list_eff_p(args, tmap, epset, nullptr, in_arg);
        }
      );
    } else if (al_equal(s, "map") || al_equal(s, "pair")) {
      return al_and(
        (n == int64_t{2}),
        [&]() -> AlVal {
          return xal_type_expr_list_eff_p(args, tmap, epset, nullptr);
        }
      );
    } else if (al_equal(s, "tuple")) {
      return al_and(
        (n >= int64_t{1}),
        [&]() -> AlVal {
          return xal_type_expr_list_eff_p(args, tmap, epset, nullptr);
        }
      );
    } else if (al_equal(s, "values")) {
      return al_and(
        al_is_null(in_arg),
        [&]() -> AlVal {
          return al_and(
            (n >= int64_t{1}),
            [&]() -> AlVal {
              return xal_type_expr_list_eff_p(args, tmap, epset, nullptr);
            }
          );
        }
      );
    } else if (al_equal(s, "struct")) {
      return al_and(
        (n == int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            al_is_sym(al_head(args)),
            [&]() -> AlVal {
              return al_and(
                (!al_is_null(al_head(args))),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_eq(al_head(args), true))),
                    [&]() -> AlVal {
                      return al_and(
                        (!al_truthy(xal_known_type_sym_p(al_head(args)))),
                        [&]() -> AlVal {
                          return al_and(
                            (!al_is_null(tmap)),
                            [&]() -> AlVal {
                              return al_and(
                                al_has(tmap, al_head(args)),
                                [&]() -> AlVal {
                                  return xal_tmap_entry_is_zero_p(al_get(tmap, al_head(args)));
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
    } else if (al_equal(s, "fn") || al_equal(s, "function")) {
      return al_and(
        ((n == int64_t{2}) || (n == int64_t{3})),
        [&]() -> AlVal {
          return al_and(
            xal_proper_list_p(al_head(args)),
            [&]() -> AlVal {
              return al_and(
                xal_type_expr_list_eff_p(al_head(args), tmap, epset, nullptr),
                [&]() -> AlVal {
                  return al_and(
                    xal_type_expr_p_with_eff(al_head(al_tail(args)), tmap, epset, nullptr, true),
                    [&]() -> AlVal {
                      return al_or(
                        (n == int64_t{2}),
                        [&]() -> AlVal {
                          return xal_fn_eff_spec_valid_p(al_nth(int64_t{2}, args), epset);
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
      const auto ent = al_if(al_is_null(tmap), [&]() { return nullptr; }, [&]() { return al_get(tmap, hd); });
      return al_and(
        al_is_pair(ent),
        [&]() -> AlVal {
          return al_and(
            (n == xal_proper_list_len(ent)),
            [&]() -> AlVal {
              return xal_check_type_app_args_eff_p(args, ent, tmap, epset);
            }
          );
        }
      );
    }
  } else {
    return nullptr;
  }
}

/// Validates that a `&rest` parameter's expanded type annotation is `list` or `(list T)` with a valid non-unique element type.
[[nodiscard]] AlVal xal_rest_list_type_p(auto ty, auto tmap, auto epset) {
  if (al_is_sym(ty) &&
    (!al_is_null(ty)) &&
    (!(al_eq(ty, true))) &&
    (!al_truthy(xal_sym_bang_p(ty)))) {
    return al_equal(al_string_downcase(al_str(ty)), "list");
  } else if (al_is_pair(ty) &&
    xal_proper_list_p(ty) &&
    (xal_proper_list_len(ty) == int64_t{2}) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))) &&
    (!al_truthy(xal_sym_bang_p(al_head(ty)))) &&
    al_equal(al_string_downcase(al_str(al_head(ty))), "list")) {
    return xal_type_expr_p_with_eff(al_head(al_tail(ty)), tmap, epset, nullptr, true);
  } else {
    return nullptr;
  }
}

/// Recognizes valid Alien type expressions without declared effect variables in scope.
[[nodiscard]] AlVal xal_type_expr_p_with(auto expr, auto tmap, auto allow_bang, auto in_arg) {
  return xal_type_expr_p_with_eff(expr, tmap, nullptr, allow_bang, in_arg);
}

/// Recognizes valid top-level Alien type expressions (allowing top-level `!` uniqueness annotations).
[[nodiscard]] AlVal xal_type_expr_p(auto expr, auto tmap) {
  return xal_type_expr_p_with(expr, tmap, true, nullptr);
}

/// Alias delegating type-expression recognition during signature parsing.
[[nodiscard]] AlVal xal_type_expr_head_p(auto expr, auto tmap) {
  return xal_type_expr_p(expr, tmap);
}

/// Tail-recursive worklist mirror of the compiler's xa-ret-mentions-result-loop: does an unquoted `result` occur
/// anywhere in a return-refinement candidate, call heads included (V-03: the compiler splits on any mention)?
[[nodiscard]] AlVal xal_ret_mentions_result_loop(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto expr = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(expr)) {
      if (al_equal(al_string_downcase(al_str(expr)), "result")) {
        return true;
      } else {
        return xal_ret_mentions_result_loop(rem);
      }
    } else if (al_is_pair(expr)) {
      const auto hd = al_head(expr);
      if (al_is_sym(hd) &&
        (al_equal(al_string_downcase(al_str(hd)), "quote") || al_equal(al_str(hd), "__xa_vec_lit"))) {
        return xal_ret_mentions_result_loop(rem);
      } else {
        return xal_ret_mentions_result_loop(al_cons(hd, al_cons(al_tail(expr), rem)));
      }
    } else {
      return xal_ret_mentions_result_loop(rem);
    }
  }
}

/// Detects whether a candidate return refinement mentions `result` (skipping quoted datums).
[[nodiscard]] AlVal xal_ret_mentions_result_p(auto expr) {
  return xal_ret_mentions_result_loop(al_list(expr));
}

/// Checks whether a 2-element return spec's second item starts with a known refinement predicate head.
[[nodiscard]] AlVal xal_ret_pred_head_p(auto p0) {
  return al_and(
    al_is_pair(p0),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(p0)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto s = al_string_downcase(al_str(al_head(p0)));
            return (al_equal(s, "=") ||
              al_equal(s, "<") ||
              al_equal(s, ">") ||
              al_equal(s, "<=") ||
              al_equal(s, ">=") ||
              al_equal(s, "fx=") ||
              al_equal(s, "fx<") ||
              al_equal(s, "fx>") ||
              al_equal(s, "fx<=") ||
              al_equal(s, "fx>=") ||
              al_equal(s, "f64=") ||
              al_equal(s, "f64<") ||
              al_equal(s, "f64>") ||
              al_equal(s, "f64<=") ||
              al_equal(s, "f64>=") ||
              al_equal(s, "and") ||
              al_equal(s, "or") ||
              al_equal(s, "not") ||
              al_equal(s, "eq") ||
              al_equal(s, "equal") ||
              al_equal(s, "null") ||
              al_equal(s, "pairp") ||
              al_equal(s, "vecp") ||
              al_equal(s, "pvecp") ||
              al_equal(s, "mapp") ||
              al_equal(s, "pidp") ||
              al_equal(s, "numberp") ||
              al_equal(s, "stringp") ||
              al_equal(s, "symbolp"));
          }();
        }
      );
    }
  );
}

/// Checks whether a list of type-parameter symbols contains a given lowercased name (e.g. `"result"`).
[[nodiscard]] AlVal xal_tparams_has_name_p(auto tps, auto name) {
  if (al_is_null(tps)) {
    return nullptr;
  } else if (al_equal(al_string_downcase(al_str(al_head(tps))), name)) {
    return true;
  } else {
    return xal_tparams_has_name_p(al_tail(tps), name);
  }
}

/// Splits a return type `(ty pred)` into base type and postcondition exactly like the compiler's return splitter
/// (xa-split-ret-refinement-tp), so a refinement the compiler checks at runtime is never read as a type (V-03).
[[nodiscard]] AlVal xal_split_ret_refinement_in(auto rawret, auto tmap, auto epset, auto res_is_tp) {
  if (al_is_pair(rawret) && (xal_proper_list_len(rawret) == int64_t{2})) {
    const auto t0 = al_head(rawret);
    const auto p0 = al_nth(int64_t{1}, rawret);
    const auto mres = al_and((!al_truthy(res_is_tp)), [&]() -> AlVal { return xal_ret_mentions_result_p(p0); });
    if (!al_is_pair(p0)) {
      return al_cons(rawret, nullptr);
    } else if (!al_is_sym(t0)) {
      return al_cons(t0, p0);
    } else {
      const auto ts = al_string_downcase(al_str(t0));
      const auto ent = al_if((al_is_null(tmap) || (!(al_has(tmap, t0)))), [&]() { return nullptr; }, [&]() { return al_get(tmap, t0); });
      const auto nt = xal_tmap_entry_arity(ent);
      if (al_equal(ts, "values") ||
        al_equal(ts, "fn") ||
        al_equal(ts, "function") ||
        al_equal(ts, "struct") ||
        al_equal(ts, "?") ||
        al_equal(ts, "tuple") ||
        al_equal(ts, "or")) {
        return al_cons(rawret, nullptr);
      } else if (nt > int64_t{0}) {
        if ((nt == int64_t{1}) &&
          (!al_truthy(mres)) &&
          al_is_pair(ent) &&
          al_truthy(al_if(al_eq(al_head(ent), al_sym("eff")), [&]() { return xal_fn_eff_spec_valid_p(p0, epset); }, [&]() { return xal_type_expr_p_with_eff(p0, tmap, epset, nullptr, true); }))) {
          return al_cons(rawret, nullptr);
        } else if (al_truthy(mres)) {
          return al_cons(t0, p0);
        } else {
          return al_cons(rawret, nullptr);
        }
      } else if (al_equal(ts, "list") ||
        al_equal(ts, "vec") ||
        al_equal(ts, "pvec") ||
        al_equal(ts, "!vec") ||
        al_equal(ts, "future") ||
        al_equal(ts, "pid")) {
        if ((!al_truthy(mres)) &&
          al_is_sym(al_head(p0)) &&
          al_equal(al_string_downcase(al_str(al_head(p0))), "or") &&
          al_truthy(xal_type_expr_p_with_eff(p0, tmap, epset, nullptr, true))) {
          return al_cons(rawret, nullptr);
        } else if (al_truthy(mres) || al_truthy(xal_ret_pred_head_p(p0))) {
          return al_cons(t0, p0);
        } else {
          return al_cons(rawret, nullptr);
        }
      } else if (xal_packed_vec_base_p(xal_unbang_type_str(t0))) {
        if (al_truthy(mres) || al_truthy(xal_ret_pred_head_p(p0))) {
          return al_cons(t0, p0);
        } else {
          return al_cons(rawret, nullptr);
        }
      } else {
        return al_cons(t0, p0);
      }
    }
  } else {
    return al_cons(rawret, nullptr);
  }
}

/// Splits a return type `(ty pred)` when `result` is not shadowed by a generic type parameter.
[[nodiscard]] AlVal xal_split_ret_refinement_with(auto rawret, auto tmap) {
  return xal_split_ret_refinement_in(rawret, tmap, nullptr, nullptr);
}

/// Strips leading `(requires ...)`, `(ensures ...)`, and `(decreases ...)` clauses from a function body.
[[nodiscard]] AlVal xal_split_contracts_loop(auto forms, auto reqs_rev, auto ens_rev, auto decs_rev) {
  if (al_is_pair(forms) &&
    al_is_pair(al_tail(forms)) &&
    al_is_pair(al_head(forms)) &&
    al_is_sym(al_head(al_head(forms)))) {
    const auto hd = al_string_downcase(al_str(al_head(al_head(forms))));
    const auto tail = al_tail(al_head(forms));
    if (al_equal(hd, "requires") && xal_proper_list_p(tail)) {
      return xal_split_contracts_loop(
        al_tail(forms),
        xal_rev_append(tail, reqs_rev),
        ens_rev,
        decs_rev
      );
    } else if (al_equal(hd, "ensures") && xal_proper_list_p(tail)) {
      return xal_split_contracts_loop(
        al_tail(forms),
        reqs_rev,
        xal_rev_append(tail, ens_rev),
        decs_rev
      );
    } else if (al_equal(hd, "decreases") && xal_proper_list_p(tail)) {
      return xal_split_contracts_loop(
        al_tail(forms),
        reqs_rev,
        ens_rev,
        xal_rev_append(tail, decs_rev)
      );
    } else {
      return std::vector<AlVal>{
        al_reverse(reqs_rev),
        al_reverse(ens_rev),
        al_reverse(decs_rev),
        forms,
      };
    }
  } else {
    return std::vector<AlVal>{
      al_reverse(reqs_rev),
      al_reverse(ens_rev),
      al_reverse(decs_rev),
      forms,
    };
  }
}

/// Recognizes reserved type/declaration names forbidden as generic type parameters or type alias names.
[[nodiscard]] AlVal xal_reserved_type_name_p(auto sym) {
  if (!al_is_sym(sym)) {
    return nullptr;
  } else {
    const auto s = xal_unbang_type_str(sym);
    return al_or(
      xal_known_type_sym_p(sym),
      [&]() -> AlVal {
        return (al_equal(s, "?") ||
          al_equal(s, "tuple") ||
          al_equal(s, "future") ||
          al_equal(s, "or") ||
          al_equal(s, "&rest") ||
          al_equal(s, "values") ||
          al_equal(s, "struct") ||
          al_equal(s, "data") ||
          al_equal(s, "type") ||
          al_equal(s, "module") ||
          al_equal(s, "import"));
      }
    );
  }
}

/// Reserved names a DECLARATION may not take. The Wave-T11 numeric names `num` and `number` are not among
/// them: an explicit user `(struct Num ...)`, `(data Num ...)`, `(type Num i64)` or `(trait (Num a) ...)`
/// shadows the builtin cleanly, exactly as the compiler, `alien-eval`, `alien-verify` and
/// `lib/semver.aln` expect. Generic type PARAMETER positions keep using `xal-reserved-type-name-p`
/// and so keep rejecting both names outright.
[[nodiscard]] AlVal xal_decl_reserved_type_name_p(auto sym) {
  return al_and(
    xal_reserved_type_name_p(sym),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto s = xal_unbang_type_str(sym);
        return (!(al_equal(s, "num") || al_equal(s, "number")));
      }();
    }
  );
}

/// Validates a generic type parameter symbol, rejecting constants, wildcards, capabilities, slashes, and builtin types.
[[nodiscard]] AlVal xal_tparam_sym_valid_p(auto tp) {
  return al_and(
    al_is_sym(tp),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(tp)),
        [&]() -> AlVal {
          return al_and(
            (!(al_eq(tp, true))),
            [&]() -> AlVal {
              return al_and(
                (!(al_eq(tp, al_sym("_")))),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto s = al_string_downcase(al_str(tp));
                    return ((al_len(s) > int64_t{0}) &&
                      (!(al_at_c<0>(s) == int64_t{33})) &&
                      (xal_last_slash_loop(s, int64_t{0}, int64_t{-1}) < int64_t{0}) &&
                      (!al_truthy(xal_reserved_type_name_p(tp))));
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

/// Validates a list of generic type parameters, returning `(t . tps)` or `(nil . "Type error: ...")`.
[[nodiscard]] AlVal xal_parse_tparams_checked(auto tps, auto nstr, auto seen, auto acc) {
  if (al_is_null(tps)) {
    return al_cons(true, al_reverse(acc));
  } else if (!al_is_pair(tps)) {
    return al_cons(nullptr, al_cat("Type error: malformed type parameter list in ", nstr));
  } else {
    const auto tp = al_head(tps);
    if (!al_truthy(xal_tparam_sym_valid_p(tp))) {
      return al_cons(nullptr, al_cat("Type error: invalid type parameter ", al_str(tp), " in ", nstr));
    } else {
      const auto low = al_string_downcase(al_str(tp));
      if (al_has(seen, low)) {
        return al_cons(nullptr, al_cat("Type error: duplicate type parameter ", low, " in ", nstr));
      } else {
        return xal_parse_tparams_checked(al_tail(tps), nstr, al_put(seen, low, true), al_cons(tp, acc));
      }
    }
  }
}

/// Validates a generic function header parameter list, partitioning value type params from `!e` effect params.
[[nodiscard]] AlVal xal_parse_defun_tparams_checked(auto tps, auto nstr, auto seen_tp, auto seen_ep, auto tacc, auto eacc) {
  if (al_is_null(tps)) {
    return al_cons(true, al_cons(al_reverse(tacc), al_reverse(eacc)));
  } else if (!al_is_pair(tps)) {
    return al_cons(nullptr, al_cat("Type error: malformed type parameter list in ", nstr));
  } else {
    const auto tp = al_head(tps);
    if (al_truthy(xal_tparam_sym_valid_p(tp))) {
      const auto low = al_string_downcase(al_str(tp));
      if (al_has(seen_tp, low)) {
        return al_cons(nullptr, al_cat("Type error: duplicate type parameter ", low, " in ", nstr));
      } else {
        return xal_parse_defun_tparams_checked(
          al_tail(tps),
          nstr,
          al_put(seen_tp, low, true),
          seen_ep,
          al_cons(tp, tacc),
          eacc
        );
      }
    } else if (al_truthy(xal_eff_var_sym_p(tp))) {
      const auto low = al_string_downcase(al_str(tp));
      if (al_has(seen_ep, low)) {
        return al_cons(nullptr, al_cat("Type error: duplicate effect parameter ", low, " in ", nstr));
      } else {
        return xal_parse_defun_tparams_checked(
          al_tail(tps),
          nstr,
          seen_tp,
          al_put(seen_ep, low, true),
          tacc,
          al_cons(tp, eacc)
        );
      }
    } else {
      return al_cons(nullptr, al_cat("Type error: invalid type parameter ", al_str(tp), " in ", nstr));
    }
  }
}

/// Parses a plain `name` or generic `(name a !e ...)` function header into `(t . (vec name tparams eparams))` or `(nil . "Type error: ...")`.
[[nodiscard]] AlVal xal_parse_defun_header_checked(auto hdr) {
  if (al_is_sym(hdr) && (!al_is_null(hdr)) && (!(al_eq(hdr, true)))) {
    return al_cons(true, std::vector<AlVal>{hdr, nullptr, nullptr});
  } else if (al_is_pair(hdr)) {
    if (!xal_proper_list_p(hdr)) {
      return al_cons(nullptr, al_cat("Type error: malformed function header ", al_format_sexp(hdr)));
    } else {
      const auto fn = al_head(hdr);
      if ((!al_is_sym(fn)) || al_is_null(fn) || al_eq(fn, true)) {
        return al_cons(nullptr, al_cat("Type error: invalid function name in header ", al_format_sexp(hdr)));
      } else if (al_is_null(al_tail(hdr))) {
        return al_cons(nullptr, al_cat("Type error: generic function ", al_str(fn), " expects at least 1 type parameter"));
      } else {
        return xal_let_ok(
          (te(
            xal_parse_defun_tparams_checked(
              al_tail(hdr),
              al_str(fn),
              AlMap{},
              AlMap{},
              nullptr,
              nullptr
            )
          ))(),
          al_cons(true, std::vector<AlVal>{fn, al_head(te), al_tail(te)})
        );
      }
    }
  } else {
    return al_cons(nullptr, al_cat("Type error: invalid function name ", al_format_sexp(hdr)));
  }
}

/// Parses a plain `Alias` or generic `(Alias tp1 !e ...)` type alias header, returning `(t . (vec name all-params tparams eparams))`.
[[nodiscard]] AlVal xal_parse_type_alias_header_checked(auto hdr) {
  if (al_is_sym(hdr) &&
    (!al_is_null(hdr)) &&
    (!(al_eq(hdr, true))) &&
    (!(al_eq(hdr, al_sym("_"))))) {
    const auto s = al_string_downcase(al_str(hdr));
    if ((al_len(s) == int64_t{0}) ||
      (al_at_c<0>(s) == int64_t{33}) ||
      al_truthy(xal_decl_reserved_type_name_p(hdr))) {
      return al_cons(nullptr, al_cat("Type error: invalid type alias name ", al_str(hdr)));
    } else {
      return al_cons(true, std::vector<AlVal>{hdr, nullptr, nullptr, nullptr});
    }
  } else if (al_is_pair(hdr)) {
    if (!xal_proper_list_p(hdr)) {
      return al_cons(nullptr, al_cat("Type error: malformed type alias header ", al_format_sexp(hdr)));
    } else {
      const auto nm = al_head(hdr);
      if ((!al_is_sym(nm)) ||
        al_is_null(nm) ||
        al_eq(nm, true) ||
        al_eq(nm, al_sym("_")) ||
        al_truthy([&]() -> AlVal {
          const auto s = al_string_downcase(al_str(nm));
          return al_or(
            (al_len(s) == int64_t{0}),
            [&]() -> AlVal {
              return al_or(
                (al_at_c<0>(s) == int64_t{33}),
                [&]() -> AlVal {
                  return xal_decl_reserved_type_name_p(nm);
                }
              );
            }
          );
        }())) {
        return al_cons(nullptr, al_cat("Type error: invalid type alias name ", al_format_sexp(nm)));
      } else if (al_is_null(al_tail(hdr))) {
        return al_cons(nullptr, al_cat("Type error: generic type alias ", al_str(nm), " expects at least 1 type parameter"));
      } else {
        return xal_let_ok(
          (te(
            xal_parse_defun_tparams_checked(
              al_tail(hdr),
              al_str(nm),
              AlMap{},
              AlMap{},
              nullptr,
              nullptr
            )
          ))(),
          al_cons(true, std::vector<AlVal>{nm, al_tail(hdr), al_head(te), al_tail(te)})
        );
      }
    }
  } else {
    return al_cons(nullptr, al_cat("Type error: invalid type alias header ", al_format_sexp(hdr)));
  }
}

/// Returns nil or (vec nm params body ptypes ret-ty has-t reqs ens decs cap-mode cap-err cap-spec tparams eparams has-rest rest-name rest-ty)
[[nodiscard]] AlVal xal_parse_defun_form_with(auto f, auto tmap) {
  if (al_is_pair(f) &&
    (al_truthy(xaln_tag_p(f, al_sym("defun"))) ||
      al_truthy(xaln_tag_p(f, al_sym("defun-local"))) ||
      al_truthy(xaln_tag_p(f, al_sym("def"))) ||
      al_truthy(xaln_tag_p(f, al_sym("def-")))) &&
    (xal_proper_list_len(f) >= int64_t{4})) {
    return xal_let_ok_nil(
      hdr(xal_parse_defun_header_checked(al_head(al_tail(f))))(info(xal_parse_param_list_with(al_nth(int64_t{2}, f), true))),
      [&]() -> AlVal {
        const auto fnm = al_at_c<0>(hdr);
        const auto tparams = al_at_c<1>(hdr);
        const auto eparams = al_at_c<2>(hdr);
        const auto epset = al_if(al_is_null(eparams), [&]() { return nullptr; }, [&]() { return xal_mod_str_list_to_map(eparams, AlMap{}); });
        const auto tmap2 = [&]() -> AlVal {
          if (al_is_null(tparams)) {
            return tmap;
          } else {
            return xal_tmap_with_tparams(
              al_if(al_is_null(tmap), [&]() { return AlMap{}; }, [&]() { return tmap; }),
              tparams
            );
          }
        }();
        const auto params = al_at_c<0>(info);
        const auto ptypes = al_at_c<1>(info);
        const auto has_pt = al_at_c<2>(info);
        const auto preqs = al_at_c<3>(info);
        const auto has_rest = al_at_c<4>(info);
        const auto rest_name = al_at_c<5>(info);
        const auto rest_ty = al_at_c<6>(info);
        const auto after = al_tail(al_tail(al_tail(f)));
        if (al_is_pair(after) && al_truthy(xal_arrow_sym_p(al_head(after)))) {
          if (xal_proper_list_len(after) >= int64_t{3}) {
            const auto rr = xal_split_ret_refinement_in(
              al_head(al_tail(after)),
              tmap2,
              epset,
              xal_tparams_has_name_p(tparams, "result")
            );
            const auto ret_ty = al_head(rr);
            const auto ret_pred = al_tail(rr);
            const auto rest1 = al_tail(al_tail(after));
            const auto hascap = al_and(al_is_pair(rest1), [&]() -> AlVal { return xal_cap_form_p(al_head(rest1)); });
            if (al_truthy(hascap) && al_is_null(al_tail(rest1))) {
              return nullptr;
            } else {
              const auto cvec = al_if(al_truthy(hascap), [&]() { return xal_parse_fn_cap_spec_with(al_head(rest1), epset); }, [&]() { return std::vector<AlVal>{al_sym("pure"), nullptr, ""}; });
              const auto bforms = al_if(al_truthy(hascap), [&]() { return al_tail(rest1); }, [&]() { return rest1; });
              const auto cinfo = xal_split_contracts_loop(bforms, nullptr, nullptr, nullptr);
              const auto reqs = xal_append_fast(preqs, al_at_c<0>(cinfo));
              const auto ens = al_if(al_is_null(ret_pred), [&]() { return al_at_c<1>(cinfo); }, [&]() { return al_cons(ret_pred, al_at_c<1>(cinfo)); });
              return std::vector<AlVal>{
                fnm,
                params,
                al_at_c<3>(cinfo),
                ptypes,
                ret_ty,
                true,
                reqs,
                ens,
                al_at_c<2>(cinfo),
                al_at_c<0>(cvec),
                al_at_c<1>(cvec),
                al_at_c<2>(cvec),
                tparams,
                eparams,
                has_rest,
                rest_name,
                rest_ty,
              };
            }
          } else {
            return nullptr;
          }
        } else {
          const auto hascap = al_and(al_is_pair(after), [&]() -> AlVal { return xal_cap_form_p(al_head(after)); });
          if (al_truthy(hascap) && al_is_null(al_tail(after))) {
            return nullptr;
          } else {
            const auto cvec = al_if(al_truthy(hascap), [&]() { return xal_parse_fn_cap_spec_with(al_head(after), epset); }, [&]() { return std::vector<AlVal>{al_sym("pure"), nullptr, ""}; });
            const auto bforms = al_if(al_truthy(hascap), [&]() { return al_tail(after); }, [&]() { return after; });
            const auto cinfo = xal_split_contracts_loop(bforms, nullptr, nullptr, nullptr);
            const auto reqs = xal_append_fast(preqs, al_at_c<0>(cinfo));
            return std::vector<AlVal>{
              fnm,
              params,
              al_at_c<3>(cinfo),
              ptypes,
              nullptr,
              has_pt,
              reqs,
              al_at_c<1>(cinfo),
              al_at_c<2>(cinfo),
              al_at_c<0>(cvec),
              al_at_c<1>(cvec),
              al_at_c<2>(cvec),
              tparams,
              eparams,
              has_rest,
              rest_name,
              rest_ty,
            };
          }
        }
      }()
    );
  } else {
    return nullptr;
  }
}

/// Parses a def/defun form without a user-defined type map (builtin types only).
[[nodiscard]] AlVal xal_parse_defun_form(auto f) {
  return xal_parse_defun_form_with(f, nullptr);
}

/// Ensures all generic type parameters on a struct/data declaration are valid and pairwise distinct.
[[nodiscard]] AlVal xal_check_tparams_loop(auto tps, auto seen) {
  if (al_is_null(tps)) {
    return true;
  } else {
    const auto tp = al_head(tps);
    if (al_truthy(xal_tparam_sym_valid_p(tp))) {
      const auto low = al_string_downcase(al_str(tp));
      if (!(al_has(seen, low))) {
        return xal_check_tparams_loop(al_tail(tps), al_put(seen, low, true));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Validates a struct or data declaration name, rejecting nil, t, `_`, empty symbols, `!`-prefixed names, and reserved type names.
[[nodiscard]] AlVal xal_type_decl_name_valid_p(auto nm) {
  return al_and(
    al_is_sym(nm),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(nm)),
        [&]() -> AlVal {
          return al_and(
            (!(al_eq(nm, true))),
            [&]() -> AlVal {
              return al_and(
                (!(al_eq(nm, al_sym("_")))),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto s = al_string_downcase(al_str(nm));
                    return ((al_len(s) > int64_t{0}) &&
                      (!(al_at_c<0>(s) == int64_t{33})) &&
                      (!al_truthy(xal_decl_reserved_type_name_p(nm))));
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

/// Parses a struct or data header (`Name` or `(Name T1 !e ...)`) into `(vec name all-params tparams eparams)` or nil.
[[nodiscard]] AlVal xal_parse_type_header(auto hdr) {
  if (al_truthy(xal_type_decl_name_valid_p(hdr))) {
    return std::vector<AlVal>{hdr, nullptr, nullptr, nullptr};
  } else if (al_is_pair(hdr) &&
    xal_proper_list_p(hdr) &&
    (xal_proper_list_len(hdr) >= int64_t{2}) &&
    al_truthy(xal_type_decl_name_valid_p(al_head(hdr)))) {
    const auto te = xal_parse_defun_tparams_checked(
      al_tail(hdr),
      al_str(al_head(hdr)),
      AlMap{},
      AlMap{},
      nullptr,
      nullptr
    );
    if (al_truthy(al_head(te))) {
      return std::vector<AlVal>{
        al_head(hdr),
        al_tail(hdr),
        al_head(al_tail(te)),
        al_tail(al_tail(te)),
      };
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Pre-scans top-level struct/data forms to map each user type name to its generic param-kind entry.
[[nodiscard]] XalSymAnyUMap xal_collect_type_names_loop(std::vector<AlVal> forms, XalSymAnyUMap tmap) {
  if (al_list_empty(forms)) {
    return tmap;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      (al_truthy(xaln_tag_p(f, al_sym("defstruct"))) ||
        al_truthy(xaln_tag_p(f, al_sym("struct"))) ||
        al_truthy(xaln_tag_p(f, al_sym("data")))) &&
      (xal_proper_list_len(f) >= int64_t{2})) {
      const auto hdr = xal_parse_type_header(al_head(al_tail(f)));
      if (!al_is_null(hdr)) {
        return xal_collect_type_names_loop(
          al_tail(forms),
          al_put(tmap, al_at_c<0>(hdr), xal_tmap_entry_from_params(al_at_c<1>(hdr)))
        );
      } else {
        return xal_collect_type_names_loop(al_tail(forms), tmap);
      }
    } else {
      return xal_collect_type_names_loop(al_tail(forms), tmap);
    }
  }
}

/// Normalizes both parenthesized `((x i64) (y i64))` and flat `(x i64) (y i64)` defstruct field lists.
[[nodiscard]] AlVal xal_defstruct_raw_fields_with(auto r2, auto tmap, auto tparams) {
  if (al_is_null(r2)) {
    return nullptr;
  } else if (al_is_null(al_tail(r2)) && (al_is_null(al_head(r2)) || al_is_pair(al_head(r2)))) {
    const auto f0 = al_head(r2);
    if (al_is_null(f0)) {
      return nullptr;
    } else if (al_is_sym(al_head(f0)) &&
      al_is_pair(al_tail(f0)) &&
      al_is_null(al_tail(al_tail(f0))) &&
      (al_truthy(xal_known_type_sym_p(al_head(al_tail(f0)))) ||
        al_truthy(xal_sym_bang_p(al_head(al_tail(f0)))) ||
        al_truthy(xal_reserved_type_name_p(al_head(al_tail(f0)))) ||
        al_is_pair(al_head(al_tail(f0))) ||
        (al_is_sym(al_head(al_tail(f0))) &&
          (xal_last_slash_loop(al_str(al_head(al_tail(f0))), int64_t{0}, int64_t{-1}) >= int64_t{0})) ||
        ((!al_is_null(tparams)) && (!(al_is_null(al_member(al_head(al_tail(f0)), tparams))))) ||
        ((!al_is_null(tmap)) && al_has(tmap, al_head(al_tail(f0)))))) {
      return al_list(f0);
    } else {
      return f0;
    }
  } else {
    return r2;
  }
}

/// Returns nil or (vec sname fields ftypes has-t tparams eparams all-params)
[[nodiscard]] AlVal xal_parse_defstruct_form_with(auto f, auto tmap) {
  if (al_is_pair(f) &&
    (al_truthy(xaln_tag_p(f, al_sym("defstruct"))) ||
      al_truthy(xaln_tag_p(f, al_sym("struct")))) &&
    (xal_proper_list_len(f) >= int64_t{2})) {
    const auto hdr = xal_parse_type_header(al_head(al_tail(f)));
    if (al_is_null(hdr)) {
      return nullptr;
    } else {
      const auto sn = al_at_c<0>(hdr);
      const auto all_params = al_at_c<1>(hdr);
      const auto tparams = al_at_c<2>(hdr);
      const auto eparams = al_at_c<3>(hdr);
      const auto r2 = al_tail(al_tail(f));
      const auto raw = xal_defstruct_raw_fields_with(r2, tmap, tparams);
      const auto nt_sr = xal_t21a_parse_nt_struct(sn, raw, tparams, eparams, all_params);
      if (!al_is_null(nt_sr)) {
        return nt_sr;
      } else {
        const auto pres = xal_parse_param_list(raw);
        if (al_is_null(al_head(pres)) || (!al_is_null(al_at_c<3>(al_tail(pres))))) {
          return nullptr;
        } else {
          const auto info = al_tail(pres);
          const auto has_t = al_or(al_at_c<2>(info), [&]() -> AlVal { return (!al_is_null(all_params)); });
          return std::vector<AlVal>{
            sn,
            al_at_c<0>(info),
            al_at_c<1>(info),
            has_t,
            tparams,
            eparams,
            all_params,
          };
        }
      }
    }
  } else {
    return nullptr;
  }
}

/// Parses a defstruct/struct declaration without an external user-type map.
[[nodiscard]] AlVal xal_parse_defstruct_form(auto f) {
  return xal_parse_defstruct_form_with(f, nullptr);
}

/// Returns nil or (vec vname fields ftypes)
[[nodiscard]] AlVal xal_parse_data_variant(auto v) {
  if (al_is_sym(v) && (!(al_eq(v, true)))) {
    return std::vector<AlVal>{v, nullptr, nullptr};
  } else if (al_is_pair(v) && xal_proper_list_p(v) && al_is_sym(al_head(v))) {
    const auto pres = xal_parse_param_list(al_tail(v));
    if (al_is_null(al_head(pres)) || (!al_is_null(al_at_c<3>(al_tail(pres))))) {
      return nullptr;
    } else {
      const auto info = al_tail(pres);
      return std::vector<AlVal>{al_head(v), al_at_c<0>(info), al_at_c<1>(info)};
    }
  } else {
    return nullptr;
  }
}

/// Parses all variant clauses of a `data` ADT declaration into variant descriptor vectors.
[[nodiscard]] AlVal xal_parse_data_variants_loop(auto vs, auto acc) {
  if (al_is_null(vs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto vr = xal_parse_data_variant(al_head(vs));
    if (al_is_null(vr)) {
      return al_cons(nullptr, nullptr);
    } else {
      return xal_parse_data_variants_loop(al_tail(vs), al_cons(vr, acc));
    }
  }
}

/// Returns nil or (vec tname variants tparams eparams all-params) where each variant is (vec vname fields ftypes)
[[nodiscard]] AlVal xal_parse_data_form(auto f) {
  if (al_is_pair(f) &&
    al_truthy(xaln_tag_p(f, al_sym("data"))) &&
    (xal_proper_list_len(f) >= int64_t{2})) {
    const auto hdr = xal_parse_type_header(al_head(al_tail(f)));
    if (al_is_null(hdr)) {
      return nullptr;
    } else {
      return xal_let_ok_nil(
        (vres(xal_parse_data_variants_loop(al_tail(al_tail(f)), nullptr)))(),
        std::vector<AlVal>{
          al_at_c<0>(hdr),
          vres,
          al_at_c<2>(hdr),
          al_at_c<3>(hdr),
          al_at_c<1>(hdr),
        }
      );
    }
  } else {
    return nullptr;
  }
}

/// Finds the index of the final `/` byte in a module-qualified identifier string.
[[nodiscard]] int64_t xal_last_slash_loop(std::string s, int64_t i, int64_t last) {
  if (i >= al_len(s)) {
    return last;
  } else {
    return xal_last_slash_loop(
      s,
      al_fx_add(i, int64_t{1}),
      ((al_at(s, i) == int64_t{47}) ? i : last)
    );
  }
}

/// Splits 'mod/name -> (cons "mod/" "name"), 'name -> (cons "" "name")
[[nodiscard]] XalStrPair xal_mod_split_prefix(AlVal sym) {
  const auto s = al_str(sym);
  const auto sl = xal_last_slash_loop(s, int64_t{0}, int64_t{-1});
  if (sl < int64_t{0}) {
    return XalStrPair{"", s};
  } else {
    return XalStrPair{al_sub(s, int64_t{0}, al_fx_add(sl, int64_t{1})), al_sub(s, al_fx_add(sl, int64_t{1}), al_len(s))};
  }
}

/// Interns a freshly sliced copy of a string as a permanent symbol safe across arena lifetimes.
[[nodiscard]] AlSym xal_sym_perm(std::string s) {
  return al_sym(al_sub(s, int64_t{0}, al_len(s)));
}

/// Synthesizes the module-preserving constructor symbol `mod/make-Name` for a struct.
[[nodiscard]] AlVal xal_struct_op_sym_make(auto sn) {
  const auto sp = xal_mod_split_prefix(sn);
  return xal_sym_perm(al_cat(al_head(sp), "make-", al_tail(sp)));
}

/// Synthesizes the module-preserving predicate symbol `mod/Name-p` for a struct.
[[nodiscard]] AlVal xal_struct_op_sym_pred(auto sn) {
  const auto sp = xal_mod_split_prefix(sn);
  return xal_sym_perm(al_cat(al_head(sp), al_tail(sp), "-p"));
}

/// Synthesizes the module-preserving field accessor symbol `mod/Name-field` for a struct.
[[nodiscard]] AlVal xal_struct_op_sym_get(auto sn, auto fn) {
  const auto sp = xal_mod_split_prefix(sn);
  return xal_sym_perm(al_cat(al_head(sp), al_tail(sp), "-", al_str(fn)));
}

/// Synthesizes the module-preserving functional updater symbol `mod/Name-with-field` for a struct.
[[nodiscard]] AlVal xal_struct_op_sym_set(auto sn, auto fn) {
  const auto sp = xal_mod_split_prefix(sn);
  return xal_sym_perm(al_cat(al_head(sp), al_tail(sp), "-with-", al_str(fn)));
}

/// Registers all generated field getter and `-with-` setter symbols of a struct as allowed pure ops.
[[nodiscard]] AlVal xal_allow_struct_fields(auto sn, auto fields, auto allowed) {
  if (al_is_null(fields)) {
    return allowed;
  } else {
    const auto fn = al_head(fields);
    const auto m1 = al_put(allowed, xal_struct_op_sym_get(sn, fn), true);
    const auto m2 = al_put(m1, xal_struct_op_sym_set(sn, fn), true);
    return xal_allow_struct_fields(sn, al_tail(fields), m2);
  }
}

/// Registers all constructor symbols of a `data` declaration as allowed pure ops.
[[nodiscard]] AlVal xal_allow_data_variants(auto vs, auto allowed) {
  if (al_is_null(vs)) {
    return allowed;
  } else {
    return xal_allow_data_variants(al_tail(vs), al_put(allowed, al_at_c<0>(al_head(vs)), true));
  }
}

/// Partitions top-level declarations into pure callable symbols (functions/structs/variants) and effectful fns.
[[nodiscard]] AlVal xal_collect_allowed_ops_loop(auto forms, auto tmap, auto allowed, auto effects, auto parsed) {
  if (al_is_null(forms)) {
    return std::vector<AlVal>{allowed, effects, al_reverse(parsed)};
  } else {
    const auto f = al_head(forms);
    const auto drec = xal_parse_defun_form_with(f, tmap);
    const auto srec = al_if(al_is_null(drec), [&]() { return xal_parse_defstruct_form_with(f, tmap); }, [&]() { return nullptr; });
    const auto darec = al_if((al_is_null(drec) && al_is_null(srec)), [&]() { return xal_parse_data_form(f); }, [&]() { return nullptr; });
    if (!al_is_null(drec)) {
      const auto pitem = std::vector<AlVal>{al_sym("defun"), f, drec};
      if (al_eq(al_at_c<9>(drec), al_sym("effect"))) {
        return xal_collect_allowed_ops_loop(
          al_tail(forms),
          tmap,
          allowed,
          al_put(effects, al_at_c<0>(drec), al_at_c<11>(drec)),
          al_cons(pitem, parsed)
        );
      } else {
        return xal_collect_allowed_ops_loop(
          al_tail(forms),
          tmap,
          al_put(allowed, al_at_c<0>(drec), true),
          effects,
          al_cons(pitem, parsed)
        );
      }
    } else if (!al_is_null(srec)) {
      const auto sn = al_at_c<0>(srec);
      const auto m1 = al_put(allowed, xal_struct_op_sym_make(sn), true);
      const auto m2 = al_put(m1, xal_struct_op_sym_pred(sn), true);
      const auto m3 = xal_allow_struct_fields(sn, al_at_c<1>(srec), m2);
      return xal_collect_allowed_ops_loop(
        al_tail(forms),
        tmap,
        m3,
        effects,
        al_cons(std::vector<AlVal>{al_sym("struct"), f, srec}, parsed)
      );
    } else if (!al_is_null(darec)) {
      return xal_collect_allowed_ops_loop(
        al_tail(forms),
        tmap,
        xal_allow_data_variants(al_at_c<1>(darec), allowed),
        effects,
        al_cons(std::vector<AlVal>{al_sym("data"), f, darec}, parsed)
      );
    } else if (al_is_pair(f) &&
      al_truthy(xaln_tag_p(f, al_sym("extern-c"))) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(al_tail(f)))) {
      return xal_collect_allowed_ops_loop(
        al_tail(forms),
        tmap,
        allowed,
        al_put(effects, al_head(al_tail(f)), "!ffi"),
        al_cons(std::vector<AlVal>{al_sym("other"), f, nullptr}, parsed)
      );
    } else {
      return xal_collect_allowed_ops_loop(
        al_tail(forms),
        tmap,
        allowed,
        effects,
        al_cons(std::vector<AlVal>{al_sym("other"), f, nullptr}, parsed)
      );
    }
  }
}

/// Populate the ADT variant-constructor map from already-parsed `'data` entries so purity checks recognize constructors without re-parsing.
[[nodiscard]] XalSymAnyUMap xal_collect_vmap_from_parsed(std::vector<AlVal> parsed, XalSymAnyUMap acc) {
  if (al_list_empty(parsed)) {
    return acc;
  } else {
    const auto it = al_head(parsed);
    if (al_eq(al_at_c<0>(it), al_sym("data"))) {
      const auto darec = al_at_c<2>(it);
      return xal_collect_vmap_from_parsed(
        al_tail(parsed),
        xal_reg_variants_loop(al_at_c<0>(darec), al_at_c<1>(darec), al_at_c<2>(darec), acc)
      );
    } else {
      return xal_collect_vmap_from_parsed(al_tail(parsed), acc);
    }
  }
}

/// Extends a type-arity map with generic type parameter symbols bound at arity 0.
[[nodiscard]] AlVal xal_tmap_with_tparams(auto tmap, auto tps) {
  if (al_is_null(tps)) {
    return tmap;
  } else {
    return xal_tmap_with_tparams(al_put(tmap, al_head(tps), int64_t{0}), al_tail(tps));
  }
}

/// Validates a list of optional type expressions under declared effect vars with explicit `!` and `in-arg` control.
[[nodiscard]] AlVal xal_check_opt_types_valid_eff_p(auto tys, auto tmap, auto epset, auto allow_bang, auto in_arg) {
  if (al_is_null(tys)) {
    return true;
  } else if (al_is_null(al_head(tys)) ||
    al_truthy(xal_type_expr_p_with_eff(al_head(tys), tmap, epset, allow_bang, in_arg))) {
    return xal_check_opt_types_valid_eff_p(al_tail(tys), tmap, epset, allow_bang, in_arg);
  } else {
    return nullptr;
  }
}

/// Validates a list of optional type expressions with explicit control over top-level `!` uniqueness annotations.
[[nodiscard]] AlVal xal_check_opt_types_valid_with_p(auto tys, auto tmap, auto allow_bang) {
  return xal_check_opt_types_valid_eff_p(tys, tmap, nullptr, allow_bang, nullptr);
}

/// Validates a list of optional type expressions (nil entries are untyped and accepted; top-level `!` allowed).
[[nodiscard]] AlVal xal_check_opt_types_valid_p(auto tys, auto tmap) {
  return xal_check_opt_types_valid_with_p(tys, tmap, true);
}

/// Validates all field type annotations across every variant of a parsed data declaration under declared effect vars (rejecting `!` fields).
[[nodiscard]] AlVal xal_check_variants_types_valid_eff_p(auto vs, auto tmap, auto epset) {
  if (al_is_null(vs)) {
    return true;
  } else if (al_truthy(xal_check_opt_types_valid_eff_p(al_at_c<2>(al_head(vs)), tmap, epset, nullptr, nullptr))) {
    return xal_check_variants_types_valid_eff_p(al_tail(vs), tmap, epset);
  } else {
    return nullptr;
  }
}

/// Validates all field type annotations across every variant of a parsed data declaration (rejecting `!` fields).
[[nodiscard]] AlVal xal_check_variants_types_valid_p(auto vs, auto tmap) {
  return xal_check_variants_types_valid_eff_p(vs, tmap, nullptr);
}

/// Collects all type parameters declared by generic structs and data types into tmap for defun signature validation.
[[nodiscard]] AlVal xal_collect_all_tparams_tmap(auto parsed, auto tmap) {
  if (al_is_null(parsed)) {
    return tmap;
  } else {
    const auto it = al_head(parsed);
    const auto tag = al_at_c<0>(it);
    if (al_eq(tag, al_sym("struct"))) {
      return xal_collect_all_tparams_tmap(
        al_tail(parsed),
        xal_tmap_with_tparams(tmap, al_at_c<4>(al_at_c<2>(it)))
      );
    } else if (al_eq(tag, al_sym("data"))) {
      return xal_collect_all_tparams_tmap(
        al_tail(parsed),
        xal_tmap_with_tparams(tmap, al_at_c<2>(al_at_c<2>(it)))
      );
    } else {
      return xal_collect_all_tparams_tmap(al_tail(parsed), tmap);
    }
  }
}

/// Builds an identity substitution map `{tp -> tp, "!e" -> !e}` so active generic type and effect parameters shadow globals.
[[nodiscard]] AlVal xal_ta_id_subst(auto tps, auto acc) {
  if (al_is_null(tps)) {
    return acc;
  } else {
    const auto p = al_head(tps);
    if (al_truthy(xal_eff_var_sym_p(p))) {
      return xal_ta_id_subst(al_tail(tps), al_put(acc, al_string_downcase(al_str(p)), p));
    } else {
      return xal_ta_id_subst(al_tail(tps), al_put(acc, p, p));
    }
  }
}

/// Zips alias type and effect parameters with expanded argument values into a substitution map.
[[nodiscard]] AlVal xal_ta_bind_subst(auto tps, auto args, auto acc) {
  if (al_is_null(tps) || al_is_null(args)) {
    return acc;
  } else {
    const auto p = al_head(tps);
    if (al_truthy(xal_eff_var_sym_p(p))) {
      return xal_ta_bind_subst(
        al_tail(tps),
        al_tail(args),
        al_put(acc, al_string_downcase(al_str(p)), al_head(args))
      );
    } else {
      return xal_ta_bind_subst(al_tail(tps), al_tail(args), al_put(acc, p, al_head(args)));
    }
  }
}

/// Substitutes effect variables across elements of a parenthesized effect list, flattening nested lists and dropping pure identities.
// local
[[nodiscard]] AlVal xal_ta_subst_eff_list(auto xs, auto subst, auto acc) {
  if (al_is_null(xs)) {
    if (al_is_null(acc)) {
      return nullptr;
    } else {
      return al_reverse(acc);
    }
  } else {
    const auto sv = xal_ta_subst_eff(al_head(xs), subst);
    if (al_is_null(sv) || (al_is_sym(sv) && al_equal(al_string_downcase(al_str(sv)), "!pure"))) {
      return xal_ta_subst_eff_list(al_tail(xs), subst, acc);
    } else if (al_is_pair(sv) && xal_proper_list_p(sv)) {
      return xal_ta_subst_eff_list(al_tail(xs), subst, xal_rev_append(al_reverse(sv), acc));
    } else {
      return xal_ta_subst_eff_list(al_tail(xs), subst, al_cons(sv, acc));
    }
  }
}

/// Substitutes bound effect variables inside an effect specifier (`()`, `!pure`, `!cap`, `!e`, or `(!c1 !e ...)`).
// local
[[nodiscard]] AlVal xal_ta_subst_eff(auto eff, auto subst) {
  if (al_is_null(eff)) {
    return nullptr;
  } else if (al_is_sym(eff)) {
    const auto low = al_string_downcase(al_str(eff));
    if ((!al_is_null(subst)) && al_has(subst, low)) {
      return al_get(subst, low);
    } else {
      return eff;
    }
  } else if (al_is_pair(eff) && xal_proper_list_p(eff)) {
    return xal_ta_subst_eff_list(eff, subst, nullptr);
  } else {
    return eff;
  }
}

/// Charges the node count of a substituted type tree against the expansion budget, returning -1 on exhaustion.
[[nodiscard]] AlVal xal_ta_charge_size(auto stk, auto budget) {
  if (budget < int64_t{0}) {
    return int64_t{-1};
  } else if (al_is_null(stk)) {
    return budget;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_pair(x)) {
      return xal_ta_charge_size(
        al_cons(al_head(x), al_cons(al_tail(x), rem)),
        al_fx_sub(budget, int64_t{1})
      );
    } else {
      return xal_ta_charge_size(rem, al_fx_sub(budget, int64_t{1}));
    }
  }
}

/// Expands positional type and effect arguments according to a declaration's `'type`/`'eff` kind list under a shared budget.
// local
[[nodiscard]] AlVal xal_ta_expand_app_args_budget(auto args, auto kinds, auto taenv, auto subst, auto active, auto depth, auto budget, auto acc) {
  if (al_is_null(args) || al_is_null(kinds)) {
    return al_cons(true, al_cons(al_reverse(acc), budget));
  } else if (al_eq(al_head(kinds), al_sym("eff"))) {
    const auto raw = al_head(args);
    if (!al_truthy(xal_fn_eff_spec_shape_p(raw))) {
      return al_cons(nullptr, al_cat("Type error: invalid effect argument ", al_format_sexp(raw)));
    } else {
      const auto se = xal_ta_subst_eff(raw, subst);
      const auto b2 = xal_ta_charge_size(al_list(se), budget);
      if (b2 < int64_t{0}) {
        return al_cons(nullptr, "Type error: type alias expansion limit exceeded");
      } else {
        return xal_ta_expand_app_args_budget(
          al_tail(args),
          al_tail(kinds),
          taenv,
          subst,
          active,
          depth,
          b2,
          al_cons(se, acc)
        );
      }
    }
  } else {
    return xal_let_ok(
      (er(xal_ta_expand_type_budget(al_head(args), taenv, subst, active, depth, budget)))(),
      xal_ta_expand_app_args_budget(
        al_tail(args),
        al_tail(kinds),
        taenv,
        subst,
        active,
        depth,
        al_tail(er),
        al_cons(al_head(er), acc)
      )
    );
  }
}

/// Expands type aliases across a list of type expressions while threading the remaining expansion budget.
[[nodiscard]] AlVal xal_ta_expand_type_list_budget(auto xs, auto amap, auto subst, auto active, auto depth, auto budget, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(true, al_cons(al_reverse(acc), budget));
  } else {
    return xal_let_ok(
      (er(xal_ta_expand_type_budget(al_head(xs), amap, subst, active, depth, budget)))(),
      xal_ta_expand_type_list_budget(
        al_tail(xs),
        amap,
        subst,
        active,
        depth,
        al_tail(er),
        al_cons(al_head(er), acc)
      )
    );
  }
}

/// Wraps a type in `(? ...)` while collapsing idempotent `(? (? T))` to `(? T)`.
[[nodiscard]] AlVal xal_ta_make_opt(auto inner) {
  if (al_is_pair(inner) &&
    xal_proper_list_p(inner) &&
    al_is_sym(al_head(inner)) &&
    al_equal(al_string_downcase(al_str(al_head(inner))), "?") &&
    (xal_proper_list_len(al_tail(inner)) == int64_t{1})) {
    return inner;
  } else {
    return al_list(al_sym("?"), inner);
  }
}

/// Canonicalizes built-in primitive type synonym symbols (int/fixnum -> i64, string -> str, etc.) for union deduplication.
[[nodiscard]] AlVal xal_canon_prim_sym(auto s) {
  const auto low = al_string_downcase(al_str(s));
  if (al_equal(low, "i64") || al_equal(low, "fixnum")) {
    return al_sym("i64");
  } else if (al_equal(low, "int") || al_equal(low, "integer")) {
    return al_sym("int");
  } else if (al_equal(low, "num") || al_equal(low, "number")) {
    return al_sym("num");
  } else if (al_equal(low, "f64") || al_equal(low, "float")) {
    return al_sym("f64");
  } else if (al_equal(low, "bool") || al_equal(low, "boolean")) {
    return al_sym("bool");
  } else if (al_equal(low, "str") || al_equal(low, "string")) {
    return al_sym("str");
  } else if (al_equal(low, "sym") || al_equal(low, "symbol")) {
    return al_sym("sym");
  } else if (al_equal(low, "vec") || al_equal(low, "vector")) {
    return al_sym("vec");
  } else if (al_equal(low, "fn") || al_equal(low, "function")) {
    return al_sym("fn");
  } else if (al_equal(low, "any") || al_equal(low, "val")) {
    return al_sym("any");
  } else if (al_equal(low, "list")) {
    return al_sym("list");
  } else if (al_equal(low, "pair")) {
    return al_sym("pair");
  } else if (al_equal(low, "map")) {
    return al_sym("map");
  } else if (al_equal(low, "pvec")) {
    return al_sym("pvec");
  } else if (al_equal(low, "pid")) {
    return al_sym("pid");
  } else if (al_equal(low, "tuple")) {
    return al_sym("tuple");
  } else if (al_equal(low, "or")) {
    return al_sym("or");
  } else if (al_equal(low, "?")) {
    return al_sym("?");
  } else if (al_equal(low, "i64-vec")) {
    return al_sym("i64-vec");
  } else if (al_equal(low, "f64-vec")) {
    return al_sym("f64-vec");
  } else if (al_equal(low, "f32-vec")) {
    return al_sym("f32-vec");
  } else if (al_equal(low, "i32-vec")) {
    return al_sym("i32-vec");
  } else if (al_equal(low, "u8-vec")) {
    return al_sym("u8-vec");
  } else {
    return s;
  }
}

/// Recursively canonicalizes built-in primitive type synonyms across a list of type expressions.
[[nodiscard]] AlVal xal_canon_prim_type_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xal_canon_prim_type_list(
      al_tail(xs),
      al_cons(xal_canon_prim_type_expr(al_head(xs)), acc)
    );
  }
}

/// Recursively canonicalizes primitive type synonyms inside a type expression for union member deduplication.
[[nodiscard]] AlVal xal_canon_prim_type_expr(auto ty) {
  if (al_is_null(ty) || al_eq(ty, true)) {
    return ty;
  } else if (al_is_sym(ty)) {
    return xal_canon_prim_sym(ty);
  } else if (al_is_pair(ty) &&
    xal_proper_list_p(ty) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty)))) {
    const auto hd = al_head(ty);
    const auto hs = al_string_downcase(al_str(hd));
    const auto n = xal_proper_list_len(ty);
    if (al_equal(hs, "struct")) {
      return ty;
    } else if ((al_equal(hs, "fn") || al_equal(hs, "function")) &&
      ((n == int64_t{3}) || (n == int64_t{4})) &&
      xal_proper_list_p(al_head(al_tail(ty)))) {
      const auto ps = xal_canon_prim_type_list(al_head(al_tail(ty)), nullptr);
      const auto rt = xal_canon_prim_type_expr(al_nth(int64_t{2}, ty));
      if (n == int64_t{4}) {
        return al_list(al_sym("fn"), ps, rt, al_nth(int64_t{3}, ty));
      } else {
        return al_list(al_sym("fn"), ps, rt);
      }
    } else {
      return al_cons(xal_canon_prim_sym(hd), xal_canon_prim_type_list(al_tail(ty), nullptr));
    }
  } else {
    return ty;
  }
}

/// Checks structural membership of a canonicalized type expression in a list.
[[nodiscard]] AlVal xal_type_member_p(auto ty, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(ty, al_head(xs))) {
    return true;
  } else {
    return xal_type_member_p(ty, al_tail(xs));
  }
}

/// Detects top-level `!unique` type forms (bare `!vec` or compound `(!vec T)` / `(!map K V)`) forbidden in unions.
[[nodiscard]] AlVal xal_type_is_unique_p(auto ty) {
  if (al_is_sym(ty)) {
    return al_and(
      (!al_is_null(ty)),
      [&]() -> AlVal {
        return al_and((!(al_eq(ty, true))), [&]() -> AlVal { return xal_sym_bang_p(ty); });
      }
    );
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty)) && (!al_is_null(al_head(ty)))) {
    return xal_sym_bang_p(al_head(ty));
  } else {
    return nullptr;
  }
}

/// Flattens nested `(or ...)` and `(? T)`, rejects `!unique`/`t`/`_`/`(values ...)`, canonicalizes synonyms, and deduplicates members.
[[nodiscard]] AlVal xal_ta_flatten_or(auto xs, auto non_nil_rev, auto has_nil) {
  if (al_is_null(xs)) {
    return al_cons(true, al_cons(has_nil, al_reverse(non_nil_rev)));
  } else {
    const auto m = al_head(xs);
    if (al_is_null(m)) {
      return xal_ta_flatten_or(al_tail(xs), non_nil_rev, true);
    } else if (al_eq(m, true) || al_eq(m, al_sym("_"))) {
      return al_cons(nullptr, al_cat("Type error: invalid member ", al_str(m), " in union type or"));
    } else if (al_truthy(xal_type_is_unique_p(m))) {
      return al_cons(nullptr, al_cat("Type error: unique '!' type is not allowed inside (or ...) union: ", al_format_sexp(m)));
    } else if (al_is_pair(m) &&
      xal_proper_list_p(m) &&
      al_is_sym(al_head(m)) &&
      (!al_is_null(al_head(m))) &&
      (!al_truthy(xal_sym_bang_p(al_head(m)))) &&
      al_equal(al_string_downcase(al_str(al_head(m))), "values")) {
      return al_cons(nullptr, "Type error: (values ...) is not allowed inside (or ...) union");
    } else if (al_is_pair(m) &&
      xal_proper_list_p(m) &&
      al_is_sym(al_head(m)) &&
      (!al_is_null(al_head(m))) &&
      (!al_truthy(xal_sym_bang_p(al_head(m)))) &&
      al_equal(al_string_downcase(al_str(al_head(m))), "or")) {
      return xal_ta_flatten_or(xal_append_fast(al_tail(m), al_tail(xs)), non_nil_rev, has_nil);
    } else if (al_is_pair(m) &&
      xal_proper_list_p(m) &&
      (xal_proper_list_len(m) == int64_t{2}) &&
      al_is_sym(al_head(m)) &&
      (!al_is_null(al_head(m))) &&
      (!al_truthy(xal_sym_bang_p(al_head(m)))) &&
      al_equal(al_string_downcase(al_str(al_head(m))), "?")) {
      return xal_ta_flatten_or(al_cons(al_head(al_tail(m)), al_tail(xs)), non_nil_rev, true);
    } else {
      const auto cm = xal_canon_prim_type_expr(m);
      if (al_truthy(xal_type_member_p(cm, non_nil_rev))) {
        return xal_ta_flatten_or(al_tail(xs), non_nil_rev, has_nil);
      } else {
        return xal_ta_flatten_or(al_tail(xs), al_cons(cm, non_nil_rev), has_nil);
      }
    }
  }
}

