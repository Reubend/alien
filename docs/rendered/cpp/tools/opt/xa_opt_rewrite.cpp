// [Alien pure view (cpp) | 158 fns, 0 structs | 0 effectful]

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
inline void al_assert(bool ok, const char* kind) { if (!ok) throw std::runtime_error(kind); }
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
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }

[[nodiscard]] AlVal xao_push_path_items(auto xs, auto path, auto stk);
[[nodiscard]] bool xao_some_key_grew_p(auto ks, auto mc, auto me);
[[nodiscard]] AlVal xao_egraph_optimize_single_k(auto expr, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto k);
[[nodiscard]] AlVal xao_optimize_expr_rec_d(auto expr, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto has_setq, auto epset, int64_t depth);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xao_optimize_expr_rec_k_d(auto expr, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto has_setq, auto epset, auto root_k, int64_t depth);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xao_opt_rec_let(auto hd, auto expr, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto has_setq, auto epset, int64_t depth);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xao_opt_rec_letstar(auto expr, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto has_setq, auto epset, int64_t depth);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xao_opt_rec_lambda(auto expr, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto has_setq, auto epset, int64_t depth);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xao_opt_rec_app(auto hd, auto expr, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto has_setq, auto epset, auto root_k, int64_t depth);
[[nodiscard]] bool xao_known_field_type_p(auto x);
[[nodiscard]] std::vector<std::string> xao_tparam_names_loop(std::vector<AlVal> tps, std::vector<std::string> acc);
[[nodiscard]] bool xao_list_all_pairs_p(std::vector<AlVal> xs);
[[nodiscard]] std::vector<AlVal> xao_field_types_loop(std::vector<AlVal> fs, std::vector<AlVal> acc);
[[nodiscard]] AlVal xao_taint_module_aliases(std::vector<AlVal> body, auto aliases);
[[nodiscard]] XaoSymAnyMap xao_taints_merge(std::vector<AlVal> ks, XaoSymAnyMap src, XaoSymAnyMap dst);
[[nodiscard]] XaoUniqShadowSet xao_shadow_prefix_all(std::vector<AlVal> ks, auto sub, std::string mpfx, XaoUniqShadowSet acc);
[[nodiscard]] XaoShadowSet xao_append_syms_to_map(std::vector<AlVal> xs, XaoShadowSet acc);
[[nodiscard]] XaoModExports xao_collect_mod_exports(std::vector<AlVal> forms, XaoModExports acc);
[[nodiscard]] XaoShadowSet xao_apply_imports_in_body(std::vector<AlVal> body, XaoModExports mod_exps, XaoShadowSet shadow);
[[nodiscard]] AlVal xao_opt_program_loop_ex_a(std::vector<AlVal> forms, auto laws, int64_t max_iters, int64_t node_cap, auto impure_fns, XaoShadowSet top_shadow, XaoModExports mod_exps, bool require_lean_cert, XaoSymSet bmap, bool allow_par, auto aliases);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xao_optimize_program_cert_with_shadow_ex_tl(std::vector<AlVal> forms, auto laws, int64_t max_iters, int64_t node_cap, bool require_lean_cert, XaoShadowSet top_shadow, XaoModExports mod_exps, auto mod_tdecls, bool litget);

/// Drop laws referencing any lexically shadowed symbol before proof verification.
[[nodiscard]] AlVal xao_filter_unshadowed_laws_loop(auto laws, auto shadow, auto acc) {
  if (al_is_null(laws)) {
    return al_reverse(acc);
  } else {
    const auto law = al_head(laws);
    if (al_truthy(xao_pat_uses_shadow_p(xao_law_lhs(law), shadow)) ||
      al_truthy(xao_pat_uses_shadow_p(xao_law_rhs(law), shadow))) {
      return xao_filter_unshadowed_laws_loop(al_tail(laws), shadow, acc);
    } else {
      return xao_filter_unshadowed_laws_loop(al_tail(laws), shadow, al_cons(law, acc));
    }
  }
}

/// Filter the law list to only unshadowed laws, short-circuiting when the shadow map is empty.
[[nodiscard]] AlVal xao_filter_unshadowed_laws(auto laws, auto shadow) {
  if (al_is_null(shadow) || (al_len(shadow) == int64_t{0})) {
    return laws;
  } else {
    return xao_filter_unshadowed_laws_loop(laws, shadow, nullptr);
  }
}

/// Iterative pre-scan checking whether an expression calls any unshadowed law-indexed or constant-foldable operator so irrelevant expressions bypass e-graph building.
[[nodiscard]] AlVal xao_expr_has_relevant_op_loop(auto stk, auto rel_ops, auto shadow) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto cur = al_head(stk);
    const auto rem = al_tail(stk);
    if ((!al_is_pair(cur)) ||
      (!al_is_sym(al_head(cur))) ||
      (!al_truthy(xao_proper_list_p(cur))) ||
      al_truthy(xao_special_opaque_head_p(al_head(cur))) ||
      al_has(shadow, al_head(cur))) {
      return xao_expr_has_relevant_op_loop(rem, rel_ops, shadow);
    } else if (al_has(rel_ops, al_head(cur))) {
      return true;
    } else {
      return xao_expr_has_relevant_op_loop(xao_rev_append(al_tail(cur), rem), rel_ops, shadow);
    }
  }
}

/// Root-to-lambda operator paths in pre-order (quoted data skipped), one reversed head list per literal lambda.
[[nodiscard]] AlVal xao_lambda_paths_loop(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto it = al_head(stk);
    const auto e = al_head(it);
    const auto path = al_tail(it);
    const auto rem = al_tail(stk);
    if ((!al_is_pair(e)) || al_truthy(xao_fl_form_p(e))) {
      return xao_lambda_paths_loop(rem, acc);
    } else if (al_eq(al_head(e), al_sym("quote")) || al_eq(al_head(e), al_sym("quasiquote"))) {
      return xao_lambda_paths_loop(rem, acc);
    } else {
      const auto p2 = al_cons(al_if(al_is_sym(al_head(e)), [&]() { return al_head(e); }, [&]() { return al_sym("xao-call"); }), path);
      return xao_lambda_paths_loop(
        xao_push_path_items(e, p2, rem),
        al_if(al_eq(al_head(e), al_sym("lambda")), [&]() { return al_cons(path, acc); }, [&]() { return acc; })
      );
    }
  }
}

/// Push every element of a (possibly dotted) list with the same parent path onto the lambda-path worklist.
[[nodiscard]] AlVal xao_push_path_items(auto xs, auto path, auto stk) {
  if (al_is_pair(xs)) {
    return xao_push_path_items(al_tail(xs), path, al_cons(al_cons(al_head(xs), path), stk));
  } else if (al_is_null(xs)) {
    return stk;
  } else {
    return al_cons(al_cons(xs, path), stk);
  }
}

/// A rewrite must not move, duplicate, drop or create a literal `(lambda ...)`: the compiler checks literal lambdas
/// statically in call heads, typed bindings and fn-typed arguments (and xa-try exempts them), so that can change compilation.
[[nodiscard]] bool xao_lambda_moved_p(auto expr, auto cand) {
  return (!(al_equal(xao_lambda_paths_loop(al_list(al_cons(expr, nullptr)), nullptr), xao_lambda_paths_loop(al_list(al_cons(cand, nullptr)), nullptr))));
}

/// Heads whose slot 0 the compiler reads as a constructor tag: a quoted '__pvec / '__struct_* symbol or an ADT tag
/// number there makes the call a pvec, struct or data value statically.
[[nodiscard]] bool xao_vec_like_head_p(auto h) {
  return (al_eq(h, al_sym("vec")) ||
    al_eq(h, al_sym("__xa_raw_f64_struct")) ||
    al_eq(h, al_sym("__xa_raw_i64_struct")));
}

/// Literal that may act as a constructor tag (number, string, float or quoted form); variables and calls never do.
[[nodiscard]] bool xao_tag_lit_p(auto x) {
  if (al_is_pair(x)) {
    return (al_eq(al_head(x), al_sym("quote")) || al_truthy(xao_fl_form_p(x)));
  } else {
    return (!al_is_sym(x));
  }
}

/// Printed keys of the literal slot-0 tags of every vec-like call (quoted data skipped), one per call.
[[nodiscard]] AlVal xao_vec_tags_loop(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if ((!al_is_pair(e)) || al_truthy(xao_fl_form_p(e))) {
      return xao_vec_tags_loop(rem, acc);
    } else if (al_eq(al_head(e), al_sym("quote")) || al_eq(al_head(e), al_sym("quasiquote"))) {
      return xao_vec_tags_loop(rem, acc);
    } else {
      return xao_vec_tags_loop(
        xao_push_vec_or_pair(e, rem),
        [&]() -> AlVal {
          if (xao_vec_like_head_p(al_head(e)) &&
            al_is_pair(al_tail(e)) &&
            xao_tag_lit_p(al_head(al_tail(e)))) {
            return al_cons(al_format_sexp(al_head(al_tail(e))), acc);
          } else {
            return acc;
          }
        }()
      );
    }
  }
}

/// Count how many times each key occurs in a list of strings.
[[nodiscard]] AlVal xao_count_keys(auto ks, std::unordered_map<std::string, int64_t> m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    return xao_count_keys(
      al_tail(ks),
      al_put(m, al_head(ks), al_fx_add(al_map_get_or(m, al_head(ks), int64_t{0}), int64_t{1}))
    );
  }
}

/// True when a rewrite puts a literal into the tag slot of more vec-like calls than before (F1: a folded '__pvec,
/// '__struct_* or ADT number would retype a plain (vec ...) and can break compilation).
[[nodiscard]] bool xao_vec_tag_created_p(auto expr, auto cand) {
  const auto kc = xao_vec_tags_loop(al_list(cand), nullptr);
  return ((!al_is_null(kc)) &&
    al_truthy([&]() -> AlVal {
      const auto me = xao_count_keys(xao_vec_tags_loop(al_list(expr), nullptr), {});
      const auto mc = xao_count_keys(kc, {});
      return xao_some_key_grew_p(al_map_keys(mc), mc, me);
    }()));
}

/// True when some key has a larger count in `mc` than in `me`.
[[nodiscard]] bool xao_some_key_grew_p(auto ks, auto mc, auto me) {
  if (al_is_null(ks)) {
    return false;
  } else if (al_get(mc, al_head(ks)) > al_map_get_or(me, al_head(ks), int64_t{0})) {
    return true;
  } else {
    return xao_some_key_grew_p(al_tail(ks), mc, me);
  }
}

/// Keep a vec-like call's original slot-0 argument when its separate optimization produced a new literal (F1).
[[nodiscard]] AlVal xao_keep_vec_tag(auto hd, auto args, auto oargs) {
  if (xao_vec_like_head_p(hd) &&
    al_is_pair(args) &&
    al_is_pair(oargs) &&
    xao_tag_lit_p(al_head(oargs)) &&
    (!(al_equal(al_head(oargs), al_head(args))))) {
    return al_cons(al_head(args), al_tail(oargs));
  } else {
    return oargs;
  }
}

/// Return the cheapest possible root member directly: only a leaf or zero-argument shift can cost 10.
/// The smallest node ID still wins ties, exactly as in extraction. All other candidates need relaxation.
// local
[[nodiscard]] int64_t xao_cost10_member(XaoIntList nids, XaoRawTable raw, XaoIntSet red, int64_t best) {
  if (al_is_null(nids)) {
    return best;
  } else {
    const auto nid = al_head(nids);
    if (((best >= int64_t{0}) && (nid >= best)) || al_has(red, nid)) {
      return xao_cost10_member(al_tail(nids), raw, red, best);
    } else {
      const auto enode = xao_nd_enode(al_get(raw, nid));
      return xao_cost10_member(
        al_tail(nids),
        raw,
        red,
        [&]() -> AlVal {
          if (al_eq(al_head(enode), al_sym("leaf")) ||
            (al_is_null(al_head(al_tail(al_tail(enode)))) &&
              (al_eq(al_head(al_tail(enode)), al_sym("fxshl")) ||
                al_eq(al_head(al_tail(enode)), al_sym("fxshr"))))) {
            return nid;
          } else {
            return best;
          }
        }()
      );
    }
  }
}

/// Resolve the known lower bound without a whole-graph table; otherwise use normal cycle-safe extraction.
// local
[[nodiscard]] std::tuple<int64_t, std::vector<AlVal>> xao_extract_root(int64_t root_nid, std::vector<AlVal> eg, auto impure_fns, XaoShadowSet shadow) {
  const auto cid = xao_find(root_nid, xao_eg_uf(eg));
  const auto best = xao_cost10_member(
    al_narrow<XaoIntList>(al_get(xao_eg_classes(eg), cid)),
    xao_eg_raw(eg),
    xao_eg_reduced(eg),
    int64_t{-1}
  );
  if (best >= int64_t{0}) {
    return std::make_tuple(best, eg);
  } else {
    return xao_extract_best(cid, xao_compute_costs(eg), eg, AlMap{}, impure_fns, shadow);
  }
}

/// Run proof-carrying e-graph saturation on a single expression (with opaque subforms already optimized)
/// Returns (values opt-expr steps verified-p changed-p)
[[nodiscard]] AlVal xao_egraph_optimize_single(auto expr, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars) {
  return xao_egraph_optimize_single_k(
    expr,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    shadow,
    int_vars,
    nullptr
  );
}

/// E-graph optimization under root class `k` and effect/alias context `tctx`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xao_egraph_optimize_single_k_ctx(auto expr, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto k, auto tctx) {
  if ((max_iters <= int64_t{0}) ||
    (node_cap <= int64_t{0}) ||
    (!al_is_pair(expr)) ||
    (!al_is_sym(al_head(expr))) ||
    (!al_truthy(xao_proper_list_p(expr))) ||
    al_truthy(xao_special_opaque_head_p(al_head(expr))) ||
    al_has(shadow, al_head(expr))) {
    return std::make_tuple(expr, nullptr, true, nullptr);
  } else {
    const auto law_idx = xao_ensure_law_index(laws);
    const auto lit_rules = al_at_c<2>(law_idx);
    const auto rel_ops = al_at_c<3>(law_idx);
    if (al_is_null(lit_rules) &&
      (!(al_truthy(xao_expr_has_relevant_op_loop(al_list(expr), rel_ops, shadow))))) {
      return std::make_tuple(expr, nullptr, true, nullptr);
    } else {
      const auto ares = [&]() -> AlVal {
        // with-arena
        const auto [root_nid, eg1] = xao_add_expr(expr, xao_eg_empty(), impure_fns, shadow);
        const auto [_iters, eg2] = xao_sat_loop_ctx(
          eg1,
          root_nid,
          law_idx,
          int64_t{0},
          max_iters,
          node_cap,
          impure_fns,
          shadow,
          int_vars,
          al_if(al_is_null(k), [&]() { return nullptr; }, [&]() { return al_cons(root_nid, k); }),
          tctx
        );
        if (al_is_null(xao_eg_pedges(eg2))) {
          return nullptr;
        } else {
          const auto [best_nid, eg3] = xao_extract_root(root_nid, eg2, impure_fns, al_narrow<XaoShadowSet>(shadow));
          const auto nd = al_get(xao_eg_raw(eg3), best_nid);
          if (al_is_null(nd)) {
            return nullptr;
          } else {
            const auto cand = xao_nd_expr(nd);
            if (al_equal(cand, expr) ||
              xao_lambda_moved_p(expr, cand) ||
              xao_vec_tag_created_p(expr, cand)) {
              return nullptr;
            } else {
              const auto steps = xao_explain(root_nid, best_nid, eg3);
              const auto ok = [&]() -> AlVal {
                if (al_is_null(steps)) {
                  return al_equal(expr, cand);
                } else {
                  return xao_verify_chain_loop_k_ctx(
                    expr,
                    cand,
                    steps,
                    al_at_c<4>(law_idx),
                    impure_fns,
                    shadow,
                    int_vars,
                    k,
                    tctx
                  );
                }
              }();
              if (al_truthy(ok)) {
                return std::vector<AlVal>{cand, steps};
              } else {
                return int64_t{0};
              }
            }
          }
        }
      }();
      if (al_is_null(ares)) {
        return std::make_tuple(expr, nullptr, true, nullptr);
      } else if (al_is_vec(ares)) {
        return std::make_tuple(al_at_c<0>(ares), al_at_c<1>(ares), true, true);
      } else {
        return std::make_tuple(expr, nullptr, nullptr, nullptr);
      }
    }
  }
}

/// E-graph optimization where k (nil or the declared return class) marks expr as a def body root for the root exception.
[[nodiscard]] AlVal xao_egraph_optimize_single_k(auto expr, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto k) {
  return xao_egraph_optimize_single_k_ctx(
    expr,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    shadow,
    int_vars,
    k,
    nullptr
  );
}

/// Recursive bottom-up optimizer preserving quote, let/let* bindings, lambda params,
/// mv-let vars, case keys, setq target, etc., while tracking lexical shadowing, types & proof certs.
/// Extract non-nil per-binding proof certificates from a list of let/let* binding cert records.
[[nodiscard]] AlVal xao_bcerts_pcerts(auto bcerts, auto acc) {
  if (al_is_null(bcerts)) {
    return al_reverse(acc);
  } else {
    const auto bc = al_head(bcerts);
    if ((!al_is_null(bc)) && (!al_is_null(al_at_c<3>(bc)))) {
      return xao_bcerts_pcerts(al_tail(bcerts), al_cons(al_at_c<3>(bc), acc));
    } else {
      return xao_bcerts_pcerts(al_tail(bcerts), acc);
    }
  }
}

/// Remove any variables mutated by `setq` inside `expr` from the known-integer-variable map (preserving `'non-int` guards).
[[nodiscard]] AlVal xao_drop_setq_iv(auto expr, auto has_setq, auto iv) {
  if (al_is_null(has_setq) || (al_len(iv) == int64_t{0})) {
    return iv;
  } else {
    return xao_intvars_del_mut_syms(xao_collect_setq_vars(expr, nullptr), iv);
  }
}

/// Remove variables mutated by `setq` across a list of expressions from the known-integer-variable map (preserving `'non-int` guards).
[[nodiscard]] AlVal xao_drop_setq_iv_list(auto exprs, auto has_setq, auto iv) {
  if (al_is_null(has_setq) || (al_len(iv) == int64_t{0})) {
    return iv;
  } else {
    return xao_intvars_del_mut_syms(xao_collect_setq_vars_list(exprs, nullptr), iv);
  }
}

/// Depth-bounded sequence optimizer invalidating type facts after any setq.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xao_opt_expr_list_d(auto exprs, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto has_setq, auto epset, int64_t depth, auto acc, auto certs, auto all_ok, auto any_chg) {
  if (al_is_null(exprs)) {
    return std::make_tuple(al_reverse(acc), all_ok, any_chg, al_reverse(certs));
  } else {
    const auto [oe, steps, ok, chg, pcert] = xao_optimize_expr_rec_d(
      al_head(exprs),
      laws,
      max_iters,
      node_cap,
      impure_fns,
      shadow,
      int_vars,
      has_setq,
      epset,
      depth
    );
    const auto iv1 = xao_drop_setq_iv(al_head(exprs), has_setq, int_vars);
    return xao_opt_expr_list_d(
      al_tail(exprs),
      laws,
      max_iters,
      node_cap,
      impure_fns,
      shadow,
      iv1,
      has_setq,
      epset,
      depth,
      al_cons(oe, acc),
      al_cons(pcert, certs),
      al_and(all_ok, [&]() -> AlVal { return ok; }),
      al_or(any_chg, [&]() -> AlVal { return chg; })
    );
  }
}

/// Optimize a sequence of expressions in order while invalidating type facts after any setq.
[[nodiscard]] AlVal xao_opt_expr_list(auto exprs, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto has_setq, auto epset, auto acc, auto certs, auto all_ok, auto any_chg) {
  return xao_opt_expr_list_d(
    exprs,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    shadow,
    int_vars,
    has_setq,
    epset,
    int64_t{0},
    acc,
    certs,
    all_ok,
    any_chg
  );
}

/// Optimize parallel let/par-let binding RHS expressions and collect per-binding proof certs.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xao_opt_bindings(auto binds, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto has_setq, auto epset, int64_t depth, auto acc, auto bcerts, auto all_ok, auto any_chg) {
  if (al_is_null(binds)) {
    return std::make_tuple(al_reverse(acc), all_ok, any_chg, al_reverse(bcerts));
  } else {
    const auto b = al_head(binds);
    if (al_is_pair(b) && al_truthy(xao_list_len_eq_fast(b, int64_t{2}))) {
      const auto [ov, steps, ok, chg, pcert] = xao_optimize_expr_rec_d(
        al_head(al_tail(b)),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        has_setq,
        epset,
        depth
      );
      const auto iv1 = xao_drop_setq_iv(al_head(al_tail(b)), has_setq, int_vars);
      const auto bc = std::vector<AlVal>{xao_bind_var_sym(b), al_head(al_tail(b)), ov, pcert, al_head(b)};
      return xao_opt_bindings(
        al_tail(binds),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        iv1,
        has_setq,
        epset,
        depth,
        al_cons(al_list(al_head(b), ov), acc),
        al_cons(bc, bcerts),
        al_and(all_ok, [&]() -> AlVal { return ok; }),
        al_or(any_chg, [&]() -> AlVal { return chg; })
      );
    } else {
      return xao_opt_bindings(
        al_tail(binds),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        has_setq,
        epset,
        depth,
        al_cons(b, acc),
        al_cons(nullptr, bcerts),
        all_ok,
        any_chg
      );
    }
  }
}

/// Optimize sequential let* binding RHSes while incrementally updating lexical shadow and type maps.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xao_opt_letstar_bindings(auto binds, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto has_setq, auto epset, auto muts, int64_t depth, auto acc, auto bcerts, auto all_ok, auto any_chg) {
  if (al_is_null(binds)) {
    return std::make_tuple(al_reverse(acc), shadow, int_vars, std::vector<AlVal>{all_ok, any_chg, al_reverse(bcerts)});
  } else {
    const auto b = al_head(binds);
    if (al_is_pair(b) && al_truthy(xao_list_len_eq_fast(b, int64_t{2}))) {
      const auto [ov, steps, ok, chg, pcert] = xao_optimize_expr_rec_d(
        al_head(al_tail(b)),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        has_setq,
        epset,
        depth
      );
      const auto nb = al_list(al_head(b), ov);
      const auto vs = xao_bind_var_sym(nb);
      const auto sh1 = al_if(al_is_null(vs), [&]() { return shadow; }, [&]() { return al_put(shadow, vs, true); });
      const auto iv0 = xao_drop_setq_iv(al_head(al_tail(b)), has_setq, int_vars);
      const auto iv1 = al_if(al_is_null(muts), [&]() { return xao_bind_update_intvars_ctx(nb, shadow, iv0, epset); }, [&]() { return xao_intvars_del_mut_syms(muts, xao_bind_update_intvars_ctx(nb, shadow, iv0, epset)); });
      const auto bc = std::vector<AlVal>{vs, al_head(al_tail(b)), ov, pcert, al_head(b)};
      return xao_opt_letstar_bindings(
        al_tail(binds),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        sh1,
        iv1,
        has_setq,
        epset,
        muts,
        depth,
        al_cons(nb, acc),
        al_cons(bc, bcerts),
        al_and(all_ok, [&]() -> AlVal { return ok; }),
        al_or(any_chg, [&]() -> AlVal { return chg; })
      );
    } else {
      return xao_opt_letstar_bindings(
        al_tail(binds),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        has_setq,
        epset,
        muts,
        depth,
        al_cons(b, acc),
        al_cons(nullptr, bcerts),
        all_ok,
        any_chg
      );
    }
  }
}

/// Symbols the compiler reads as a cond catch-all test (t, else, otherwise when not bound): a rewritten test must
/// never become one, since an unbound `else` is an error as an expression but a catch-all as a test.
[[nodiscard]] bool xao_cond_marker_p(auto x) {
  return (al_is_sym(x) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_string_downcase(al_str(x));
      return (al_equal(s, "t") || al_equal(s, "else") || al_equal(s, "otherwise"));
    }()));
}

/// The match/recv-match guard marker (`:when`, compared case-insensitively like the compiler).
[[nodiscard]] bool xao_when_kw_p(auto x) {
  return (al_is_sym(x) && al_equal(al_string_downcase(al_str(x)), ":when"));
}

/// Guardless clause body after optimization: a first form rewritten into the `:when` marker would be re-read as a
/// guard, so the original first form (never `:when` in a valid guardless clause) is put back.
[[nodiscard]] AlVal xao_guardless_body_fix(auto body, auto obody) {
  if (al_is_pair(obody) && xao_when_kw_p(al_head(obody)) && (!xao_when_kw_p(al_head(body)))) {
    return al_cons(al_head(body), al_tail(obody));
  } else {
    return obody;
  }
}

/// Optimize cond clause tests and bodies while preserving else/t markers and tracking setq mutations.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xao_opt_cond_clauses(auto clauses, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto has_setq, auto epset, int64_t depth, auto acc, auto certs, auto all_ok, auto any_chg) {
  if (al_is_null(clauses)) {
    return std::make_tuple(al_reverse(acc), all_ok, any_chg, std::vector<AlVal>{al_sym("opaque"), certs});
  } else {
    const auto cl = al_head(clauses);
    if (al_is_pair(cl) && al_truthy(xao_proper_list_p(cl))) {
      const auto iv1 = xao_drop_setq_iv_list(cl, has_setq, int_vars);
      if (al_is_pair(al_tail(cl)) &&
        (al_eq(al_head(cl), al_sym("else")) || al_eq(al_head(cl), true))) {
        const auto [obody, ok, chg, bcerts] = xao_opt_expr_list_d(
          al_tail(cl),
          laws,
          max_iters,
          node_cap,
          impure_fns,
          shadow,
          int_vars,
          has_setq,
          epset,
          depth,
          nullptr,
          nullptr,
          true,
          nullptr
        );
        return xao_opt_cond_clauses(
          al_tail(clauses),
          laws,
          max_iters,
          node_cap,
          impure_fns,
          shadow,
          iv1,
          has_setq,
          epset,
          depth,
          al_cons(al_cons(al_head(cl), obody), acc),
          xao_append_fast(bcerts, certs),
          al_and(all_ok, [&]() -> AlVal { return ok; }),
          al_or(any_chg, [&]() -> AlVal { return chg; })
        );
      } else {
        const auto [ocl0, ok, chg0, ccerts] = xao_opt_expr_list_d(
          cl,
          laws,
          max_iters,
          node_cap,
          impure_fns,
          shadow,
          int_vars,
          has_setq,
          epset,
          depth,
          nullptr,
          nullptr,
          true,
          nullptr
        );
        const auto ocl = al_if(((!(al_equal(al_head(ocl0), al_head(cl)))) && xao_cond_marker_p(al_head(ocl0))), [&]() { return al_cons(al_head(cl), al_tail(ocl0)); }, [&]() { return ocl0; });
        const auto chg = al_and(chg0, [&]() -> AlVal { return (al_eq(ocl, ocl0) || (!(al_equal(ocl, cl)))); });
        const auto ccerts1 = al_if(al_eq(ocl, ocl0), [&]() { return ccerts; }, [&]() { return al_cons(nullptr, al_tail(ccerts)); });
        return xao_opt_cond_clauses(
          al_tail(clauses),
          laws,
          max_iters,
          node_cap,
          impure_fns,
          shadow,
          iv1,
          has_setq,
          epset,
          depth,
          al_cons(ocl, acc),
          xao_append_fast(ccerts1, certs),
          al_and(all_ok, [&]() -> AlVal { return ok; }),
          al_or(any_chg, [&]() -> AlVal { return chg; })
        );
      }
    } else {
      return xao_opt_cond_clauses(
        al_tail(clauses),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        has_setq,
        epset,
        depth,
        al_cons(cl, acc),
        certs,
        all_ok,
        any_chg
      );
    }
  }
}

/// Optimize case branch bodies while keeping literal dispatch keys untouched.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xao_opt_case_clauses(auto clauses, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto has_setq, auto epset, int64_t depth, auto acc, auto certs, auto all_ok, auto any_chg) {
  if (al_is_null(clauses)) {
    return std::make_tuple(al_reverse(acc), all_ok, any_chg, std::vector<AlVal>{al_sym("opaque"), certs});
  } else {
    const auto cl = al_head(clauses);
    if (al_is_pair(cl) && al_truthy(xao_proper_list_p(cl)) && al_is_pair(al_tail(cl))) {
      const auto [obody, ok, chg, bcerts] = xao_opt_expr_list_d(
        al_tail(cl),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        has_setq,
        epset,
        depth,
        nullptr,
        nullptr,
        true,
        nullptr
      );
      return xao_opt_case_clauses(
        al_tail(clauses),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        has_setq,
        epset,
        depth,
        al_cons(al_cons(al_head(cl), obody), acc),
        xao_append_fast(bcerts, certs),
        al_and(all_ok, [&]() -> AlVal { return ok; }),
        al_or(any_chg, [&]() -> AlVal { return chg; })
      );
    } else {
      return xao_opt_case_clauses(
        al_tail(clauses),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        has_setq,
        epset,
        depth,
        al_cons(cl, acc),
        certs,
        all_ok,
        any_chg
      );
    }
  }
}

/// Optimize a pattern clause without leaking pattern bindings or guard mutations into adjacent clauses; `scrut` and
/// `scrut-k` supply the scrutinee expression and kind used to taint pattern binders against declared ADT/struct fields.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xao_opt_pattern_clause(auto cl, auto scrut, auto laws, int64_t max_iters, int64_t node_cap, auto impure_fns, auto shadow, auto int_vars, bool has_setq, auto epset, auto scrut_k, int64_t depth) {
  const auto [pat, has_g, guard, body, wkw] = xao_split_match_clause(cl);
  const auto [opat, ok0, chg_p, pcerts] = xao_t18_opt_pat_d(
    pat,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    shadow,
    int_vars,
    has_setq,
    epset,
    depth
  );
  const auto iv_d = xao_drop_setq_iv_list(xao_t18_collect_pat_dflts(pat, nullptr), has_setq, int_vars);
  const auto pvars = xao_collect_match_pat_vars(pat, nullptr);
  const auto csh = xao_shadow_add_syms(pvars, shadow);
  const auto civ = xao_match_clause_iv(pat, scrut, scrut_k, shadow, iv_d, epset);
  if (al_truthy(has_g)) {
    const auto [og, _gs, ok1, chg1, gpc] = xao_optimize_expr_rec_d(
      guard,
      laws,
      max_iters,
      node_cap,
      impure_fns,
      csh,
      civ,
      has_setq,
      epset,
      depth
    );
    const auto civ1 = xao_drop_setq_iv(guard, has_setq, civ);
    const auto [obody, ok2, chg2, bcerts] = xao_opt_expr_list_d(
      body,
      laws,
      max_iters,
      node_cap,
      impure_fns,
      csh,
      civ1,
      has_setq,
      epset,
      depth,
      nullptr,
      nullptr,
      true,
      nullptr
    );
    return std::make_tuple(al_cons(opat, al_cons(wkw, al_cons(og, obody))), al_and(ok0, [&]() -> AlVal { return al_and(ok1, [&]() -> AlVal { return ok2; }); }), al_or(chg_p, [&]() -> AlVal { return al_or(chg1, [&]() -> AlVal { return chg2; }); }), xao_append_fast(pcerts, al_cons(gpc, bcerts)));
  } else {
    const auto [obody0, ok, chg0, bcerts] = xao_opt_expr_list_d(
      body,
      laws,
      max_iters,
      node_cap,
      impure_fns,
      csh,
      civ,
      has_setq,
      epset,
      depth,
      nullptr,
      nullptr,
      true,
      nullptr
    );
    const auto obody = xao_guardless_body_fix(body, obody0);
    const auto chg_b = al_and(
      chg0,
      [&]() -> AlVal {
        return (al_eq(obody, obody0) || (!(al_equal(obody, body))));
      }
    );
    const auto bcerts1 = al_if(al_eq(obody, obody0), [&]() { return bcerts; }, [&]() { return al_cons(nullptr, al_tail(bcerts)); });
    return std::make_tuple(al_cons(opat, obody), al_and(ok0, [&]() -> AlVal { return ok; }), al_or(chg_p, [&]() -> AlVal { return chg_b; }), xao_append_fast(pcerts, bcerts1));
  }
}

/// Optimize a receive timeout before its body so assignments in the timeout invalidate body type facts.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xao_opt_timeout_clause(auto cl, auto laws, int64_t max_iters, int64_t node_cap, auto impure_fns, auto shadow, auto int_vars, bool has_setq, auto epset, int64_t depth) {
  const auto a0 = al_head(cl);
  if (al_is_pair(al_tail(a0))) {
    const auto [oto, _ts, ok1, chg1, tpc] = xao_optimize_expr_rec_d(
      al_head(al_tail(a0)),
      laws,
      max_iters,
      node_cap,
      impure_fns,
      shadow,
      int_vars,
      has_setq,
      epset,
      depth
    );
    const auto iv1 = xao_drop_setq_iv(al_head(al_tail(a0)), has_setq, int_vars);
    const auto [obody, ok2, chg2, bcerts] = xao_opt_expr_list_d(
      al_tail(cl),
      laws,
      max_iters,
      node_cap,
      impure_fns,
      shadow,
      iv1,
      has_setq,
      epset,
      depth,
      nullptr,
      nullptr,
      true,
      nullptr
    );
    return std::make_tuple(al_cons(al_cons(al_head(a0), al_cons(oto, al_tail(al_tail(a0)))), obody), al_and(ok1, [&]() -> AlVal { return ok2; }), al_or(chg1, [&]() -> AlVal { return chg2; }), al_cons(tpc, bcerts));
  } else {
    const auto [obody, ok, chg, bcerts] = xao_opt_expr_list_d(
      al_tail(cl),
      laws,
      max_iters,
      node_cap,
      impure_fns,
      shadow,
      int_vars,
      has_setq,
      epset,
      depth,
      nullptr,
      nullptr,
      true,
      nullptr
    );
    return std::make_tuple(al_cons(a0, obody), ok, chg, bcerts);
  }
}

/// Traverse match and receive clauses in source order, keeping opaque certificate order and malformed clauses intact.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xao_opt_pattern_clauses(auto clauses, auto scrut, auto laws, int64_t max_iters, int64_t node_cap, auto impure_fns, auto shadow, auto int_vars, bool has_setq, auto epset, bool recv, auto scrut_k, int64_t depth, auto acc, auto certs, bool all_ok, bool any_chg) {
  if (al_is_null(clauses)) {
    return std::make_tuple(al_reverse(acc), all_ok, any_chg, std::vector<AlVal>{al_sym("opaque"), certs});
  } else {
    const auto cl = al_head(clauses);
    const auto [out, ok, chg, local_certs] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal> {
      if (!(al_is_pair(cl) && al_truthy(xao_proper_list_p(cl)))) {
        return std::make_tuple(cl, true, nullptr, nullptr);
      } else if (recv &&
        al_is_pair(al_head(cl)) &&
        al_is_sym(al_head(al_head(cl))) &&
        al_equal(al_string_downcase(al_str(al_head(al_head(cl)))), ":after")) {
        return xao_opt_timeout_clause(
          cl,
          laws,
          max_iters,
          node_cap,
          impure_fns,
          shadow,
          int_vars,
          has_setq,
          epset,
          depth
        );
      } else if (al_is_pair(al_tail(cl))) {
        return xao_opt_pattern_clause(
          cl,
          scrut,
          laws,
          max_iters,
          node_cap,
          impure_fns,
          shadow,
          int_vars,
          has_setq,
          epset,
          scrut_k,
          depth
        );
      } else {
        return std::make_tuple(cl, true, nullptr, nullptr);
      }
    }();
    return xao_opt_pattern_clauses(
      al_tail(clauses),
      scrut,
      laws,
      max_iters,
      node_cap,
      impure_fns,
      shadow,
      int_vars,
      has_setq,
      epset,
      recv,
      scrut_k,
      depth,
      al_cons(out, acc),
      xao_append_fast(local_certs, certs),
      (all_ok && al_truthy(ok)),
      (any_chg || al_truthy(chg))
    );
  }
}

/// Match patterns inherit the caller's scrutinee expression and classification.
[[nodiscard]] AlVal xao_opt_match_clauses(auto clauses, auto scrut, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto has_setq, auto epset, auto scrut_k, int64_t depth, auto acc, auto certs, auto all_ok, auto any_chg) {
  return xao_opt_pattern_clauses(
    clauses,
    scrut,
    laws,
    al_narrow<int64_t>(max_iters),
    al_narrow<int64_t>(node_cap),
    impure_fns,
    shadow,
    int_vars,
    al_truthy(has_setq),
    epset,
    false,
    scrut_k,
    depth,
    acc,
    certs,
    al_truthy(all_ok),
    al_truthy(any_chg)
  );
}

/// Actor messages may be any value including BigInts, and only receive allows an `:after` timeout clause.
[[nodiscard]] AlVal xao_opt_recv_clauses(auto clauses, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto has_setq, auto epset, int64_t depth, auto acc, auto certs, auto all_ok, auto any_chg) {
  return xao_opt_pattern_clauses(
    clauses,
    nullptr,
    laws,
    al_narrow<int64_t>(max_iters),
    al_narrow<int64_t>(node_cap),
    impure_fns,
    shadow,
    int_vars,
    al_truthy(has_setq),
    epset,
    true,
    al_sym("num"),
    depth,
    acc,
    certs,
    al_truthy(all_ok),
    al_truthy(any_chg)
  );
}

/// Single-pass classification of a regular call's subexpressions:
///   0 = no special/shadowed descendant AND no relevant law/const-fold op (skip completely!)
///   1 = no special/shadowed descendant, HAS relevant op (run e-graph directly)
///   2 = HAS special/shadowed descendant (optimize children bottom-up first)
[[nodiscard]] AlVal xao_classify_expr_loop(auto stk, auto rel_ops, auto shadow, auto has_rel) {
  if (al_is_null(stk)) {
    if (al_truthy(has_rel)) {
      return int64_t{1};
    } else {
      return int64_t{0};
    }
  } else {
    const auto cur = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(cur)) {
      return xao_classify_expr_loop(rem, rel_ops, shadow, has_rel);
    } else {
      const auto hd = al_head(cur);
      if (!al_is_sym(hd)) {
        return int64_t{2};
      } else if (al_eq(hd, al_sym("quote"))) {
        return xao_classify_expr_loop(rem, rel_ops, shadow, has_rel);
      } else if (al_truthy(xao_special_opaque_head_p(hd)) || al_has(shadow, hd)) {
        return int64_t{2};
      } else if (al_truthy(xao_proper_list_p(al_tail(cur)))) {
        return xao_classify_expr_loop(
          xao_rev_append(al_tail(cur), rem),
          rel_ops,
          shadow,
          al_or(has_rel, [&]() -> AlVal { return al_has(rel_ops, hd); })
        );
      } else {
        return int64_t{2};
      }
    }
  }
}

/// Depth-bounded bottom-up AST optimizer without root return-class exception.
[[nodiscard]] AlVal xao_optimize_expr_rec_d(auto expr, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto has_setq, auto epset, int64_t depth) {
  return xao_optimize_expr_rec_k_d(
    expr,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    shadow,
    int_vars,
    has_setq,
    epset,
    nullptr,
    depth
  );
}

/// Bottom-up AST optimizer preserving special forms, lexical shadowing, setq invalidation, effect scope, and proof certs.
[[nodiscard]] AlVal xao_optimize_expr_rec(auto expr, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto has_setq, auto epset) {
  return xao_optimize_expr_rec_k_d(
    expr,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    shadow,
    int_vars,
    has_setq,
    epset,
    nullptr,
    int64_t{0}
  );
}

/// xao-optimize-expr-rec where root-k (nil or a declared return class) applies the root exception to expr itself only;
/// every nested call goes through xao-optimize-expr-rec-d, so no subexpression can narrow.
[[nodiscard]] AlVal xao_optimize_expr_rec_k(auto expr, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto has_setq, auto epset, auto root_k) {
  return xao_optimize_expr_rec_k_d(
    expr,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    shadow,
    int_vars,
    has_setq,
    epset,
    root_k,
    int64_t{0}
  );
}

/// Depth-bounded implementation of xao-optimize-expr-rec-k (leaves expressions past depth 256 verbatim without stack overflow).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xao_optimize_expr_rec_k_d(auto expr, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto has_setq, auto epset, auto root_k, int64_t depth) {
  if ((depth >= int64_t{256}) || (!al_is_pair(expr)) || (!al_truthy(xao_proper_list_p(expr)))) {
    return std::make_tuple(expr, nullptr, true, nullptr, nullptr);
  } else {
    const auto hd = al_head(expr);
    const auto nd = al_fx_add(depth, int64_t{1});
    if (!al_is_sym(hd)) {
      const auto iv1 = xao_drop_setq_iv(hd, has_setq, int_vars);
      const auto [oargs, ok2, chg2, acerts] = xao_opt_expr_list_d(
        al_tail(expr),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        iv1,
        has_setq,
        epset,
        nd,
        nullptr,
        nullptr,
        true,
        nullptr
      );
      return std::make_tuple(al_if(al_truthy(chg2), [&]() { return al_cons(hd, oargs); }, [&]() { return expr; }), nullptr, ok2, chg2, al_if(al_truthy(chg2), [&]() { return std::vector<AlVal>{al_sym("opaque"), al_cons(nullptr, acerts)}; }, [&]() { return nullptr; }));
    } else if (al_eq(hd, al_sym("quote")) ||
      al_eq(hd, al_sym("quasiquote")) ||
      al_eq(hd, al_sym("unquote")) ||
      al_eq(hd, al_sym("unquote-splicing"))) {
      return std::make_tuple(expr, nullptr, true, nullptr, nullptr);
    } else if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let"))) &&
      (xao_proper_list_len(expr) >= int64_t{3})) {
      return xao_opt_rec_let(
        hd,
        expr,
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        has_setq,
        epset,
        nd
      );
    } else if (al_eq(hd, al_sym("pack-dyn"))) {
      return xao_t18b_opt_pack_d(
        expr,
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        has_setq,
        epset,
        nd
      );
    } else if (al_eq(hd, al_sym("par-let"))) {
      return std::make_tuple(expr, nullptr, true, nullptr, nullptr);
    } else if (al_eq(hd, al_sym("future")) && al_truthy(xao_list_len_eq_fast(expr, int64_t{2}))) {
      const auto [obody, _fsteps, ok, chg, fpc] = xao_optimize_expr_rec_d(
        al_head(al_tail(expr)),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        has_setq,
        epset,
        nd
      );
      return std::make_tuple(al_if(al_truthy(chg), [&]() { return al_list(al_sym("future"), obody); }, [&]() { return expr; }), nullptr, ok, chg, al_if(al_truthy(chg), [&]() { return std::vector<AlVal>{al_sym("opaque"), al_list(fpc)}; }, [&]() { return nullptr; }));
    } else if (al_eq(hd, al_sym("future"))) {
      return std::make_tuple(expr, nullptr, true, nullptr, nullptr);
    } else if (al_eq(hd, al_sym("->>"))) {
      return std::make_tuple(expr, nullptr, true, nullptr, nullptr);
    } else if (al_eq(hd, al_sym("let*")) && (xao_proper_list_len(expr) >= int64_t{3})) {
      return xao_opt_rec_letstar(
        expr,
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        has_setq,
        epset,
        nd
      );
    } else if (al_eq(hd, al_sym("lambda"))) {
      return xao_opt_rec_lambda(
        expr,
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        has_setq,
        epset,
        nd
      );
    } else if (al_eq(hd, al_sym("mv-let")) || al_eq(hd, al_sym("bind"))) {
      if (!((xao_proper_list_len(expr) >= int64_t{4}) &&
        al_truthy(xao_proper_list_p(al_head(al_tail(expr)))) &&
        al_truthy(xao_valid_typed_binders_with_p(al_head(al_tail(expr)), epset)))) {
        return std::make_tuple(expr, nullptr, true, nullptr, nullptr);
      } else {
        const auto [orhs, rsteps, ok1, chg1, rpc] = xao_optimize_expr_rec_d(
          al_nth(int64_t{2}, expr),
          laws,
          max_iters,
          node_cap,
          impure_fns,
          shadow,
          int_vars,
          has_setq,
          epset,
          nd
        );
        const auto bsh = xao_shadow_add_params(al_head(al_tail(expr)), shadow);
        const auto iv0 = xao_drop_setq_iv(al_nth(int64_t{2}, expr), has_setq, int_vars);
        const auto biv = xao_bind_update_mv_intvars(
          al_head(al_tail(expr)),
          al_nth(int64_t{2}, expr),
          shadow,
          int_vars,
          iv0,
          epset
        );
        const auto [obody, ok2, chg2, bcerts] = xao_opt_expr_list_d(
          al_tail(al_tail(al_tail(expr))),
          laws,
          max_iters,
          node_cap,
          impure_fns,
          bsh,
          biv,
          has_setq,
          epset,
          nd,
          nullptr,
          nullptr,
          true,
          nullptr
        );
        const auto anyc = al_or(chg1, [&]() -> AlVal { return chg2; });
        return std::make_tuple(al_if(al_truthy(anyc), [&]() { return al_cons(hd, al_cons(al_head(al_tail(expr)), al_cons(orhs, obody))); }, [&]() { return expr; }), nullptr, al_and(ok1, [&]() -> AlVal { return ok2; }), anyc, al_if(al_truthy(anyc), [&]() { return std::vector<AlVal>{al_sym("opaque"), al_cons(rpc, bcerts)}; }, [&]() { return nullptr; }));
      }
    } else if (al_eq(hd, al_sym("cond"))) {
      const auto [ocl, ok, chg, cpc] = xao_opt_cond_clauses(
        al_tail(expr),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        has_setq,
        epset,
        nd,
        nullptr,
        nullptr,
        true,
        nullptr
      );
      return std::make_tuple(al_if(al_truthy(chg), [&]() { return al_cons(al_sym("cond"), ocl); }, [&]() { return expr; }), nullptr, ok, chg, al_if(al_truthy(chg), [&]() { return cpc; }, [&]() { return nullptr; }));
    } else if (al_eq(hd, al_sym("case")) && (xao_proper_list_len(expr) >= int64_t{2})) {
      const auto [oscrut, ssteps, ok1, chg1, spc] = xao_optimize_expr_rec_d(
        al_head(al_tail(expr)),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        has_setq,
        epset,
        nd
      );
      const auto civ = xao_drop_setq_iv(al_head(al_tail(expr)), has_setq, int_vars);
      const auto [ocl, ok2, chg2, cpc] = xao_opt_case_clauses(
        al_tail(al_tail(expr)),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        civ,
        has_setq,
        epset,
        nd,
        nullptr,
        nullptr,
        true,
        nullptr
      );
      const auto anyc = al_or(chg1, [&]() -> AlVal { return chg2; });
      return std::make_tuple(al_if(al_truthy(anyc), [&]() { return al_cons(al_sym("case"), al_cons(oscrut, ocl)); }, [&]() { return expr; }), nullptr, al_and(ok1, [&]() -> AlVal { return ok2; }), anyc, al_if(al_truthy(anyc), [&]() { return std::vector<AlVal>{al_sym("opaque"), al_list(spc, cpc)}; }, [&]() { return nullptr; }));
    } else if (al_eq(hd, al_sym("match")) && (xao_proper_list_len(expr) >= int64_t{2})) {
      const auto [oscrut, ssteps, ok1, chg1, spc] = xao_optimize_expr_rec_d(
        al_head(al_tail(expr)),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        has_setq,
        epset,
        nd
      );
      const auto scrut_k = xao_scrutinee_pvar_kind_ctx(
        al_head(al_tail(expr)),
        xao_expr_may_be_non_int_ctx_p(al_head(al_tail(expr)), shadow, int_vars, epset),
        shadow,
        int_vars,
        epset
      );
      const auto iv0 = xao_drop_setq_iv(al_head(al_tail(expr)), has_setq, int_vars);
      const auto [ocl, ok2, chg2, cpc] = xao_opt_match_clauses(
        al_tail(al_tail(expr)),
        al_head(al_tail(expr)),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        iv0,
        has_setq,
        epset,
        scrut_k,
        nd,
        nullptr,
        nullptr,
        true,
        nullptr
      );
      const auto anyc = al_or(chg1, [&]() -> AlVal { return chg2; });
      return std::make_tuple(al_if(al_truthy(anyc), [&]() { return al_cons(al_sym("match"), al_cons(oscrut, ocl)); }, [&]() { return expr; }), nullptr, al_and(ok1, [&]() -> AlVal { return ok2; }), anyc, al_if(al_truthy(anyc), [&]() { return std::vector<AlVal>{al_sym("opaque"), al_list(spc, cpc)}; }, [&]() { return nullptr; }));
    } else if (al_eq(hd, al_sym("recv-match")) && (xao_proper_list_len(expr) >= int64_t{1})) {
      const auto [ocl, ok, chg, cpc] = xao_opt_recv_clauses(
        al_tail(expr),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        has_setq,
        epset,
        nd,
        nullptr,
        nullptr,
        true,
        nullptr
      );
      return std::make_tuple(al_if(al_truthy(chg), [&]() { return al_cons(al_sym("recv-match"), ocl); }, [&]() { return expr; }), nullptr, ok, chg, al_if(al_truthy(chg), [&]() { return cpc; }, [&]() { return nullptr; }));
    } else if (al_eq(hd, al_sym("if-some")) || al_eq(hd, al_sym("when-some"))) {
      return xao_t18_opt_some(
        hd,
        expr,
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        has_setq,
        epset,
        nd
      );
    } else if (al_eq(hd, al_sym("if-match")) || al_eq(hd, al_sym("when-match"))) {
      return xao_t18_opt_ifmatch(
        hd,
        expr,
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        has_setq,
        epset,
        nd
      );
    } else if (al_eq(hd, al_sym("module")) || al_eq(hd, al_sym("import"))) {
      return std::make_tuple(expr, nullptr, true, nullptr, nullptr);
    } else if (al_eq(hd, al_sym("while"))) {
      const auto iv_w = xao_drop_setq_iv_list(al_tail(expr), has_setq, int_vars);
      const auto [oargs, ok, chg, certs] = xao_opt_expr_list_d(
        al_tail(expr),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        iv_w,
        has_setq,
        epset,
        nd,
        nullptr,
        nullptr,
        true,
        nullptr
      );
      return std::make_tuple(al_if(al_truthy(chg), [&]() { return al_cons(al_sym("while"), oargs); }, [&]() { return expr; }), nullptr, ok, chg, al_if(al_truthy(chg), [&]() { return std::vector<AlVal>{al_sym("opaque"), certs}; }, [&]() { return nullptr; }));
    } else if (al_eq(hd, al_sym("progn")) ||
      al_eq(hd, al_sym("with-arena")) ||
      al_eq(hd, al_sym("catch-return")) ||
      al_eq(hd, al_sym("return-val"))) {
      const auto [oargs, ok, chg, certs] = xao_opt_expr_list_d(
        al_tail(expr),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        has_setq,
        epset,
        nd,
        nullptr,
        nullptr,
        true,
        nullptr
      );
      return std::make_tuple(al_if(al_truthy(chg), [&]() { return al_cons(hd, oargs); }, [&]() { return expr; }), nullptr, ok, chg, al_if(al_truthy(chg), [&]() { return std::vector<AlVal>{al_sym("opaque"), certs}; }, [&]() { return nullptr; }));
    } else if (al_eq(hd, al_sym("setq")) && al_truthy(xao_list_len_eq_fast(expr, int64_t{3}))) {
      const auto [ov, vsteps, ok, chg, vpc] = xao_optimize_expr_rec_d(
        al_nth(int64_t{2}, expr),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        has_setq,
        epset,
        nd
      );
      return std::make_tuple(al_if(al_truthy(chg), [&]() { return al_list(al_sym("setq"), al_head(al_tail(expr)), ov); }, [&]() { return expr; }), nullptr, ok, chg, al_if(al_truthy(chg), [&]() { return std::vector<AlVal>{al_sym("opaque"), al_list(vpc)}; }, [&]() { return nullptr; }));
    } else if (al_eq(hd, al_sym("defvar"))) {
      return std::make_tuple(expr, nullptr, true, nullptr, nullptr);
    } else if (al_has(shadow, hd)) {
      const auto [oargs0, ok, chg0, certs0] = xao_opt_expr_list_d(
        al_tail(expr),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        has_setq,
        epset,
        nd,
        nullptr,
        nullptr,
        true,
        nullptr
      );
      const auto oargs = xao_keep_vec_tag(hd, al_tail(expr), oargs0);
      const auto chg = al_and(chg0, [&]() -> AlVal { return (!(al_equal(oargs, al_tail(expr)))); });
      const auto certs = al_if(al_eq(oargs, oargs0), [&]() { return certs0; }, [&]() { return al_cons(nullptr, al_tail(certs0)); });
      return std::make_tuple(al_if(al_truthy(chg), [&]() { return al_cons(hd, oargs); }, [&]() { return expr; }), nullptr, ok, chg, al_if(al_truthy(chg), [&]() { return std::vector<AlVal>{al_sym("opaque"), certs}; }, [&]() { return nullptr; }));
    } else {
      return xao_opt_rec_app(
        hd,
        expr,
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        has_setq,
        epset,
        root_k,
        nd
      );
    }
  }
}

/// xao-optimize-expr-rec-k-d arm for let/par-let: optimizes the bindings and then the body under the parallel
/// binding envs, returning (values expr steps ok changed cert) with a let cert when the shape allows it.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xao_opt_rec_let(auto hd, auto expr, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto has_setq, auto epset, int64_t depth) {
  if (!(al_truthy(xao_proper_list_p(al_head(al_tail(expr)))) &&
    al_truthy(xao_valid_let_binds_with_p(al_head(al_tail(expr)), nullptr, epset)))) {
    return std::make_tuple(expr, nullptr, true, nullptr, nullptr);
  } else {
    const auto muts = [&]() -> AlVal {
      if (al_truthy(has_setq)) {
        return xao_collect_setq_vars_list(
          al_tail(al_tail(expr)),
          xao_binds_rhs_setq_syms(al_head(al_tail(expr)), nullptr)
        );
      } else {
        return nullptr;
      }
    }();
    const auto iv0 = al_if(al_is_null(muts), [&]() { return int_vars; }, [&]() { return xao_intvars_del_mut_syms(muts, int_vars); });
    const auto [obinds, ok1, chg1, bcerts] = xao_opt_bindings(
      al_head(al_tail(expr)),
      laws,
      max_iters,
      node_cap,
      impure_fns,
      shadow,
      iv0,
      has_setq,
      epset,
      depth,
      nullptr,
      nullptr,
      true,
      nullptr
    );
    const auto [bsh, biv0] = xao_let_update_envs_ctx(obinds, shadow, iv0, shadow, iv0, epset);
    const auto biv = al_if(al_is_null(muts), [&]() { return biv0; }, [&]() { return xao_intvars_del_mut_syms(muts, biv0); });
    const auto [obody, ok2, chg2, body_certs] = xao_opt_expr_list_d(
      al_tail(al_tail(expr)),
      laws,
      max_iters,
      node_cap,
      impure_fns,
      bsh,
      biv,
      has_setq,
      epset,
      depth,
      nullptr,
      nullptr,
      true,
      nullptr
    );
    const auto anyc = al_or(chg1, [&]() -> AlVal { return chg2; });
    const auto pc = [&]() -> AlVal {
      if (!al_truthy(anyc)) {
        return nullptr;
      } else if (al_eq(hd, al_sym("let")) &&
        al_truthy(xao_list_len_eq_fast(obody, int64_t{1})) &&
        al_truthy(xao_valid_let_binds_with_p(al_head(al_tail(expr)), nullptr, epset))) {
        return std::vector<AlVal>{al_sym("let"), bcerts, al_head(body_certs)};
      } else {
        return std::vector<AlVal>{
          al_sym("opaque"),
          xao_append_fast(xao_bcerts_pcerts(bcerts, nullptr), body_certs),
        };
      }
    }();
    return std::make_tuple(al_if(al_truthy(anyc), [&]() { return al_cons(hd, al_cons(obinds, obody)); }, [&]() { return expr; }), nullptr, al_and(ok1, [&]() -> AlVal { return ok2; }), anyc, pc);
  }
}

/// xao-optimize-expr-rec-k-d arm for let*: optimizes the bindings sequentially and the body under the final
/// envs, returning (values expr steps ok changed cert) with a let* cert when the shape allows it.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xao_opt_rec_letstar(auto expr, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto has_setq, auto epset, int64_t depth) {
  if (!(al_truthy(xao_proper_list_p(al_head(al_tail(expr)))) &&
    al_truthy(xao_valid_let_binds_with_p(al_head(al_tail(expr)), nullptr, epset)))) {
    return std::make_tuple(expr, nullptr, true, nullptr, nullptr);
  } else {
    const auto muts = [&]() -> AlVal {
      if (al_truthy(has_setq)) {
        return xao_collect_setq_vars_list(
          al_tail(al_tail(expr)),
          xao_binds_rhs_setq_syms(al_head(al_tail(expr)), nullptr)
        );
      } else {
        return nullptr;
      }
    }();
    const auto iv0 = al_if(al_is_null(muts), [&]() { return int_vars; }, [&]() { return xao_intvars_del_mut_syms(muts, int_vars); });
    const auto [obinds, bsh, biv, binfo] = xao_opt_letstar_bindings(
      al_head(al_tail(expr)),
      laws,
      max_iters,
      node_cap,
      impure_fns,
      shadow,
      iv0,
      has_setq,
      epset,
      muts,
      depth,
      nullptr,
      nullptr,
      true,
      nullptr
    );
    const auto ok1 = al_at_c<0>(binfo);
    const auto chg1 = al_at_c<1>(binfo);
    const auto bcerts = al_at_c<2>(binfo);
    const auto [obody, ok2, chg2, body_certs] = xao_opt_expr_list_d(
      al_tail(al_tail(expr)),
      laws,
      max_iters,
      node_cap,
      impure_fns,
      bsh,
      biv,
      has_setq,
      epset,
      depth,
      nullptr,
      nullptr,
      true,
      nullptr
    );
    const auto anyc = al_or(chg1, [&]() -> AlVal { return chg2; });
    const auto pc = [&]() -> AlVal {
      if (!al_truthy(anyc)) {
        return nullptr;
      } else if (al_truthy(xao_list_len_eq_fast(obody, int64_t{1})) &&
        al_truthy(xao_valid_let_binds_with_p(al_head(al_tail(expr)), nullptr, epset))) {
        return std::vector<AlVal>{al_sym("let*"), bcerts, al_head(body_certs)};
      } else {
        return std::vector<AlVal>{
          al_sym("opaque"),
          xao_append_fast(xao_bcerts_pcerts(bcerts, nullptr), body_certs),
        };
      }
    }();
    return std::make_tuple(al_if(al_truthy(anyc), [&]() { return al_cons(al_sym("let*"), al_cons(obinds, obody)); }, [&]() { return expr; }), nullptr, al_and(ok1, [&]() -> AlVal { return ok2; }), anyc, pc);
  }
}

/// xao-optimize-expr-rec-k-d arm for lambda: optimizes the body under the param-shadowed envs and never lets a
/// rewritten first body form be re-read as a -> return annotation.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xao_opt_rec_lambda(auto expr, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto has_setq, auto epset, int64_t depth) {
  const auto [lok, params, rpre, body] = xao_split_lambda_parts_with(expr, epset);
  if (al_is_null(lok)) {
    return std::make_tuple(expr, nullptr, true, nullptr, nullptr);
  } else {
    const auto psh = xao_shadow_add_params(params, shadow);
    const auto piv0 = xao_intvars_update_binder_params_al(params, int_vars, xao_tctx_caller_aliases(epset));
    const auto piv = xao_drop_setq_iv_list(body, has_setq, piv0);
    const auto [obody0, ok, chg0, certs0] = xao_opt_expr_list_d(
      body,
      laws,
      max_iters,
      node_cap,
      impure_fns,
      psh,
      piv,
      has_setq,
      epset,
      depth,
      nullptr,
      nullptr,
      true,
      nullptr
    );
    const auto hijack = al_and(
      chg0,
      [&]() -> AlVal {
        return (al_is_null(rpre) &&
          al_is_pair(obody0) &&
          al_is_sym(al_head(obody0)) &&
          al_equal(al_string_downcase(al_str(al_head(obody0))), "->") &&
          (!(al_is_sym(al_head(body)) && al_equal(al_string_downcase(al_str(al_head(body))), "->"))));
      }
    );
    const auto obody = al_if(al_truthy(hijack), [&]() { return al_cons(al_head(body), al_tail(obody0)); }, [&]() { return obody0; });
    const auto chg = al_and(
      chg0,
      [&]() -> AlVal {
        return ((!al_truthy(hijack)) || (!(al_equal(obody, body))));
      }
    );
    const auto certs = [&]() -> AlVal {
      if (al_truthy(hijack)) {
        if (al_truthy(chg)) {
          return al_cons(nullptr, al_tail(certs0));
        } else {
          return nullptr;
        }
      } else {
        return certs0;
      }
    }();
    return std::make_tuple(al_if(al_truthy(chg), [&]() { return al_cons(al_sym("lambda"), al_cons(params, xao_append_fast(rpre, obody))); }, [&]() { return expr; }), nullptr, ok, chg, al_if(al_truthy(chg), [&]() { return std::vector<AlVal>{al_sym("opaque"), certs}; }, [&]() { return nullptr; }));
  }
}

/// True when list `xs` has strictly more than `lim` elements without computing its full length.
// local
[[nodiscard]] bool xao_list_len_gt_p(auto xs, int64_t lim) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (lim <= int64_t{0}) {
    return true;
  } else {
    return xao_list_len_gt_p(al_tail(xs), al_fx_sub(lim, int64_t{1}));
  }
}

/// True when any directed rule in `drs` has a root pattern matching `arity` arguments.
// local
[[nodiscard]] bool xao_dr_list_arity_p(std::vector<std::vector<AlVal>> drs, int64_t arity) {
  if (al_list_empty(drs)) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto pat = al_at_c<2>(al_head(drs));
    return al_and(
      al_is_pair(pat),
      [&]() -> AlVal {
        return al_and(
          al_eq(al_head(pat), al_sym("papp")),
          [&]() -> AlVal {
            return xao_list_len_eq(al_nth(int64_t{2}, pat), arity);
          }
        );
      }
    );
  }())) {
    return true;
  } else {
    return xao_dr_list_arity_p(al_tail(drs), arity);
  }
}

/// True when a call `(hd a1 ... aN)` can match any directed rule or root constant-fold pass at its own head.
// local
[[nodiscard]] bool xao_root_can_match_p(auto hd, int64_t arity, auto law_idx, auto root_k) {
  return (((arity == int64_t{2}) &&
      (al_truthy(xao_const_fold_op_p(hd)) ||
        (al_eq(root_k, al_sym("i64")) &&
          (al_eq(hd, al_sym("+")) || al_eq(hd, al_sym("-")) || al_eq(hd, al_sym("*")))))) ||
    xao_dr_list_arity_p(
      al_narrow<std::vector<std::vector<AlVal>>>(al_map_get_or(al_at_c<1>(law_idx), hd, nullptr)),
      arity
    ));
}

/// xao-optimize-expr-rec-k-d arm for a regular call: classifies special descendants and relevant law ops, then
/// optimizes args and runs the e-graph on the rebuilt call (root-k applies to this root only).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xao_opt_rec_app(auto hd, auto expr, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto has_setq, auto epset, auto root_k, int64_t depth) {
  const auto law_idx = xao_ensure_law_index(laws);
  const auto lit_rules = al_at_c<2>(law_idx);
  const auto rel_ops = al_at_c<3>(law_idx);
  const auto cls = xao_classify_expr_loop(al_tail(expr), rel_ops, shadow, al_has(rel_ops, hd));
  const auto wide_split = ((cls == int64_t{1}) &&
    al_is_null(lit_rules) &&
    xao_list_len_gt_p(al_tail(expr), int64_t{8}) &&
    (!(xao_root_can_match_p(hd, xao_proper_list_len(al_tail(expr)), law_idx, root_k))));
  if ((cls == int64_t{0}) && al_is_null(lit_rules)) {
    return std::make_tuple(expr, nullptr, true, nullptr, nullptr);
  } else if ((cls == int64_t{2}) || al_truthy(wide_split)) {
    const auto [oargs0, ok1, chg10, arg_certs0] = xao_opt_expr_list_d(
      al_tail(expr),
      laws,
      max_iters,
      node_cap,
      impure_fns,
      shadow,
      int_vars,
      has_setq,
      epset,
      depth,
      nullptr,
      nullptr,
      true,
      nullptr
    );
    const auto oargs = xao_keep_vec_tag(hd, al_tail(expr), oargs0);
    const auto chg1 = al_and(chg10, [&]() -> AlVal { return (!(al_equal(oargs, al_tail(expr)))); });
    const auto arg_certs = al_if(al_eq(oargs, oargs0), [&]() { return arg_certs0; }, [&]() { return al_cons(nullptr, al_tail(arg_certs0)); });
    const auto rebuilt = al_if(al_truthy(chg1), [&]() { return al_cons(hd, oargs); }, [&]() { return expr; });
    const auto iv_outer = xao_drop_setq_iv_list(oargs, has_setq, int_vars);
    if (al_truthy(wide_split)) {
      return std::make_tuple(rebuilt, nullptr, ok1, chg1, al_if(al_truthy(chg1), [&]() { return std::vector<AlVal>{al_sym("app"), hd, al_tail(expr), oargs, arg_certs, nullptr}; }, [&]() { return nullptr; }));
    } else {
      const auto [opt2, steps2, ok2, chg2] = xao_egraph_optimize_single_k_ctx(
        rebuilt,
        law_idx,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        iv_outer,
        root_k,
        epset
      );
      const auto anyc = al_or(chg1, [&]() -> AlVal { return chg2; });
      return std::make_tuple(opt2, steps2, al_and(ok1, [&]() -> AlVal { return ok2; }), anyc, al_if(al_truthy(anyc), [&]() { return std::vector<AlVal>{al_sym("app"), hd, al_tail(expr), oargs, arg_certs, steps2}; }, [&]() { return nullptr; }));
    }
  } else {
    const auto [opt1, steps1, ok1, chg1] = xao_egraph_optimize_single_k_ctx(
      expr,
      law_idx,
      max_iters,
      node_cap,
      impure_fns,
      shadow,
      int_vars,
      root_k,
      epset
    );
    return std::make_tuple(opt1, steps1, ok1, chg1, al_if(al_truthy(chg1), [&]() { return std::vector<AlVal>{al_sym("steps"), steps1}; }, [&]() { return nullptr; }));
  }
}

/// Public single-expression entry returning (values opt-expr steps verified-p)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xao_optimize_expr(auto expr, auto laws, auto max_iters, auto node_cap) {
  const auto law_idx = xao_ensure_law_index(laws);
  const auto has_setq = (!(al_is_null(xao_collect_setq_vars(expr, nullptr))));
  const auto [opt, steps, ok, chg, _pc] = xao_optimize_expr_rec(
    expr,
    law_idx,
    max_iters,
    node_cap,
    nullptr,
    AlMap{},
    AlMap{},
    has_setq,
    nullptr
  );
  return std::make_tuple(opt, steps, ok);
}

/// Insert both a symbol and its lowercased form into a linear top-level shadow map.
[[nodiscard]] XaoUniqShadowSet xao_put_sym_both(XaoUniqShadowSet acc, auto s) {
  if (!al_is_sym(s)) {
    return acc;
  } else {
    const auto st = al_str(s);
    const auto low = al_string_downcase(st);
    return al_put(al_put(acc, s, true), al_sym(low), true);
  }
}

/// Insert a struct/ADT type name as a type-only shadow entry: it shadows the builtin op but names no runtime value,
/// so an existing value binding `t` (a def, defvar or variant of the same name) is never downgraded to `'type`.
[[nodiscard]] XaoUniqShadowSet xao_put_sym_type(XaoUniqShadowSet acc, auto s) {
  if (!al_is_sym(s)) {
    return acc;
  } else {
    const auto low = al_sym(al_string_downcase(al_str(s)));
    const auto sv = al_map_get_or(acc, s, nullptr);
    const XaoUniqShadowSet m1 = al_if(al_eq(sv, true), [&]() { return acc; }, [&]() { return al_put(acc, s, al_sym("type")); });
    const auto lv = al_map_get_or(m1, low, nullptr);
    if (al_eq(lv, true)) {
      return m1;
    } else {
      return al_put(m1, low, al_sym("type"));
    }
  }
}

/// Add auto-generated struct accessor (S-field) and updater (S-with-field) names to the top-level shadow map.
[[nodiscard]] XaoUniqShadowSet xao_shadow_struct_fields(std::string sn, std::vector<AlVal> fields, XaoUniqShadowSet acc) {
  if (al_list_empty(fields)) {
    return acc;
  } else {
    const auto fld = al_head(fields);
    const auto fsym = al_if(al_is_pair(fld), [&]() { return al_head(fld); }, [&]() { return fld; });
    if (!al_is_sym(fsym)) {
      return xao_shadow_struct_fields(sn, al_tail(fields), acc);
    } else {
      const auto fstr = al_str(fsym);
      const XaoUniqShadowSet m1 = xao_put_sym_both(acc, al_sym(al_cat(sn, "-", fstr)));
      const XaoUniqShadowSet m2 = xao_put_sym_both(m1, al_sym(al_cat(sn, "-with-", fstr)));
      return xao_shadow_struct_fields(sn, al_tail(fields), m2);
    }
  }
}

/// A one-field struct body `(S (a b))` is ambiguous when `b` is a bare symbol that names no recognized field type
/// and no type parameter: it reads either as one typed field `a : b` or as two untyped fields `a` and `b`. Returns
/// the second reading's extra field specs, whose generated names may not exist at runtime, or nil when the parse is
/// unambiguous.
// local
[[nodiscard]] AlVal xao_struct_ambiguous_extra(auto r2, XaoStrSet tpset) {
  if (al_is_pair(r2) &&
    al_is_null(al_tail(r2)) &&
    al_is_pair(al_head(r2)) &&
    (!al_is_pair(al_head(al_head(r2))))) {
    const auto f0 = al_head(r2);
    if (al_truthy(xao_list_len_eq(f0, int64_t{2})) &&
      al_truthy(xao_non_nil_sym_p(al_head(al_tail(f0)))) &&
      (!xao_known_field_type_p(al_head(al_tail(f0)))) &&
      (!(al_has(tpset, al_string_downcase(al_str(al_head(al_tail(f0)))))))) {
      return al_tail(f0);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Register the accessor and updater names of an AMBIGUOUS struct field reading as shadow-only (`'type`) entries:
/// they still block a same-named builtin rewrite, but they never assert that the name is a defined total value, so
/// a reference to one is not treated as non-trapping and cannot be dropped by an `if-same` style rewrite.
// local
[[nodiscard]] XaoUniqShadowSet xao_shadow_struct_fields_uncertain(std::string sn, std::vector<AlVal> fields, XaoUniqShadowSet acc) {
  if (al_list_empty(fields)) {
    return acc;
  } else {
    const auto fld = al_head(fields);
    const auto fsym = al_if(al_is_pair(fld), [&]() { return al_head(fld); }, [&]() { return fld; });
    if (!al_is_sym(fsym)) {
      return xao_shadow_struct_fields_uncertain(sn, al_tail(fields), acc);
    } else {
      const auto fstr = al_str(fsym);
      const XaoUniqShadowSet m1 = xao_put_sym_type(acc, al_sym(al_cat(sn, "-", fstr)));
      const XaoUniqShadowSet m2 = xao_put_sym_type(m1, al_sym(al_cat(sn, "-with-", fstr)));
      return xao_shadow_struct_fields_uncertain(sn, al_tail(fields), m2);
    }
  }
}

/// Add auto-generated ADT variant field accessor (V-field) names to the top-level shadow map.
[[nodiscard]] XaoUniqShadowSet xao_shadow_data_var_fields(std::string vn, std::vector<AlVal> fields, XaoUniqShadowSet acc) {
  if (al_list_empty(fields)) {
    return acc;
  } else {
    const auto fld = al_head(fields);
    const auto fsym = al_if(al_is_pair(fld), [&]() { return al_head(fld); }, [&]() { return fld; });
    if (!al_is_sym(fsym)) {
      return xao_shadow_data_var_fields(vn, al_tail(fields), acc);
    } else {
      return xao_shadow_data_var_fields(
        vn,
        al_tail(fields),
        xao_put_sym_both(acc, al_sym(al_cat(vn, "-", al_str(fsym))))
      );
    }
  }
}

/// Add ADT variant constructors, predicates (V-p), and field accessors to the top-level shadow map.
[[nodiscard]] XaoUniqShadowSet xao_shadow_data_variants(std::vector<AlVal> vs, XaoUniqShadowSet acc) {
  if (al_list_empty(vs)) {
    return acc;
  } else {
    const auto v = al_head(vs);
    if (al_is_sym(v)) {
      const auto vstr = al_str(v);
      const XaoUniqShadowSet m1 = xao_put_sym_both(acc, v);
      const XaoUniqShadowSet m2 = xao_put_sym_both(m1, al_sym(al_cat(vstr, "-p")));
      return xao_shadow_data_variants(al_tail(vs), m2);
    } else if (al_is_pair(v) && al_is_sym(al_head(v))) {
      const auto vstr = al_str(al_head(v));
      const XaoUniqShadowSet m1 = xao_put_sym_both(acc, al_head(v));
      const XaoUniqShadowSet m2 = xao_put_sym_both(m1, al_sym(al_cat(vstr, "-p")));
      const XaoUniqShadowSet m3 = al_if(al_truthy(xao_proper_list_p(al_tail(v))), [&]() { return xao_shadow_data_var_fields(vstr, al_tail(v), m2); }, [&]() { return m2; });
      return xao_shadow_data_variants(al_tail(vs), m3);
    } else {
      return xao_shadow_data_variants(al_tail(vs), acc);
    }
  }
}

/// Recognize built-in field type annotations to disambiguate single-field vs parenthesized struct definitions.
[[nodiscard]] bool xao_known_field_type_p(auto x) {
  return (al_truthy(xao_int_type_p(x)) ||
    al_truthy(xao_list_type_p(x)) ||
    al_truthy(xao_sym_bang_p(x)) ||
    (al_is_sym(x) &&
      al_truthy([&]() -> AlVal {
        const auto s = al_string_downcase(al_str(x));
        return (al_equal(s, "f64") ||
          al_equal(s, "float") ||
          al_equal(s, "bool") ||
          al_equal(s, "boolean") ||
          al_equal(s, "num") ||
          al_equal(s, "number") ||
          al_equal(s, "str") ||
          al_equal(s, "string") ||
          al_equal(s, "sym") ||
          al_equal(s, "symbol") ||
          al_equal(s, "any") ||
          al_equal(s, "val") ||
          al_equal(s, "map") ||
          al_equal(s, "vec") ||
          al_equal(s, "vector") ||
          al_equal(s, "pvec") ||
          al_equal(s, "i64-vec") ||
          al_equal(s, "f64-vec") ||
          al_equal(s, "f32-vec") ||
          al_equal(s, "i32-vec") ||
          al_equal(s, "u8-vec") ||
          al_equal(s, "pid") ||
          al_equal(s, "slice") ||
          al_equal(s, "pair") ||
          al_equal(s, "future") ||
          al_equal(s, "fn") ||
          al_equal(s, "function"));
      }())) ||
    (al_is_pair(x) &&
      (!al_truthy(xao_fl_form_p(x))) &&
      al_truthy(xao_proper_list_p(x)) &&
      al_is_sym(al_head(x)) &&
      (!al_is_null(al_head(x)))));
}

/// Collect generic struct and function type parameter names into a lowercase set for field-list disambiguation and
/// typing; a constrained `(tyvar TraitName)` binder registers its tyvar, so it types exactly like a plain type param.
[[nodiscard]] XaoUniqStrSet xao_tparams_set(std::vector<AlVal> tps, XaoUniqStrSet acc) {
  if (al_list_empty(tps)) {
    return acc;
  } else if (al_is_sym(al_head(tps))) {
    return xao_tparams_set(
      al_tail(tps),
      al_put(acc, al_string_downcase(al_str(al_head(tps))), true)
    );
  } else if (al_is_pair(al_head(tps)) && al_truthy(xao_non_nil_sym_p(al_head(al_head(tps))))) {
    return xao_tparams_set(
      al_tail(tps),
      al_put(acc, al_string_downcase(al_str(al_head(al_head(tps)))), true)
    );
  } else {
    return xao_tparams_set(al_tail(tps), acc);
  }
}

/// Collect function effect parameter names (!e) into a lowercase string set for cap and fn-effect validation.
[[nodiscard]] XaoUniqStrSet xao_eparams_set(std::vector<AlVal> eps, XaoUniqStrSet acc) {
  return xao_tparams_set(eps, acc);
}

/// Extract the field specification list from either flat or parenthesized struct/defstruct syntax.
[[nodiscard]] AlVal xao_extract_struct_fields_with(auto r2, XaoStrSet tpset) {
  if (al_is_null(r2)) {
    return nullptr;
  } else if (al_is_null(al_tail(r2)) && al_is_pair(al_head(r2))) {
    const auto f0 = al_head(r2);
    if (al_is_pair(al_head(f0))) {
      return f0;
    } else if (al_truthy(xao_list_len_eq(f0, int64_t{2})) &&
      (xao_known_field_type_p(al_head(al_tail(f0))) ||
        (al_is_sym(al_head(al_tail(f0))) &&
          al_has(tpset, al_string_downcase(al_str(al_head(al_tail(f0)))))))) {
      return r2;
    } else {
      return f0;
    }
  } else {
    return r2;
  }
}

/// Extract struct field specifications with an empty generic type-parameter set.
[[nodiscard]] AlVal xao_extract_struct_fields(auto r2) {
  return xao_extract_struct_fields_with(r2, AlMap{});
}

/// Recognize the Traits v2 `:super` header option keyword, whose following element lists supertraits rather than a
/// method spec, so neither contributes a dispatchable method name.
[[nodiscard]] bool xao_trait_super_kw_p(auto x) {
  return (al_truthy(xao_non_nil_sym_p(x)) && al_equal(al_string_downcase(al_str(x)), ":super"));
}

/// Fail-closed taint kind a declared type in a result position (a return type or a field type) forces on every call
/// site that reads it: `'ret-exact-int` for `int`/`integer` and `'ret-num` for `num`/`number`, else nil. A refined
/// type such as `(int (> result 0))` is classified by its base.
[[nodiscard]] AlVal xao_decl_result_taint_kind(auto ty) {
  const auto base = al_if((al_is_pair(ty) && al_truthy(xao_proper_list_p(ty)) && al_is_pair(al_tail(ty))), [&]() { return al_head(ty); }, [&]() { return ty; });
  if (al_truthy(xao_exact_int_type_p(base))) {
    return al_sym("ret-exact-int");
  } else if (al_truthy(xao_num_type_p(base))) {
    return al_sym("ret-num");
  } else {
    return nullptr;
  }
}

/// Alias-aware result taint: a declared `(type ...)` alias of `int` or `num`, plain, refined or generic, taints the
/// result exactly like the builtin spelling, so a call or field read through an alias can never reach a fixnum-only
/// or trusted custom rewrite as an untyped value.
[[nodiscard]] AlVal xao_decl_result_taint_kind_al(auto ty, auto aliases) {
  const auto k = xao_decl_result_taint_kind(ty);
  if (!al_is_null(k)) {
    return k;
  } else {
    const auto rk = xao_declared_type_kind_al(ty, aliases);
    if (al_eq(rk, al_sym("exact-int"))) {
      return al_sym("ret-exact-int");
    } else if (al_eq(rk, al_sym("num"))) {
      return al_sym("ret-num");
    } else {
      return nullptr;
    }
  }
}

/// Record a taint kind under both the exact and the lowercased spelling of a name, matching how shadow entries are
/// keyed, so a call site spelled either way is covered.
// local
[[nodiscard]] XaoSymAnyMap xao_taints_put_sym(XaoSymAnyMap acc, auto s, auto k) {
  if ((!al_is_sym(s)) || al_is_null(k)) {
    return acc;
  } else {
    return al_put(al_put(acc, s, k), al_sym(al_string_downcase(al_str(s))), k);
  }
}

/// Declared return type of a def form's tail, or nil: `->` is always the first prefix element (xao-prefix-ret-type).
// local
[[nodiscard]] AlVal xao_defun_decl_ret_type(auto f) {
  const auto rest = al_tail(al_tail(al_tail(f)));
  if (al_is_pair(rest) &&
    al_is_sym(al_head(rest)) &&
    (!al_is_null(al_head(rest))) &&
    al_equal(al_string_downcase(al_str(al_head(rest))), "->") &&
    al_is_pair(al_tail(rest))) {
    return al_head(al_tail(rest));
  } else {
    return nullptr;
  }
}

/// Lowercased names of a type header's type parameters.
// local
[[nodiscard]] std::vector<std::string> xao_hdr_tparam_names(auto hdr) {
  return xao_tparam_names_loop(xao_type_hdr_tparams(hdr), {});
}

/// Lowercases each type parameter name, reading a constrained `(tyvar Trait)` binder as its tyvar.
// local
[[nodiscard]] std::vector<std::string> xao_tparam_names_loop(std::vector<AlVal> tps, std::vector<std::string> acc) {
  if (!al_is_pair(tps)) {
    return acc;
  } else {
    const auto tp = al_if(al_is_pair(al_head(tps)), [&]() { return al_head(al_head(tps)); }, [&]() { return al_head(tps); });
    return xao_tparam_names_loop(
      al_tail(tps),
      al_if(al_is_sym(tp), [&]() { return al_cons(al_string_downcase(al_str(tp)), acc); }, [&]() { return acc; })
    );
  }
}

/// Result taint of one field read: an exact `int` for a raw all-`i64` struct slot, a fail-closed `num` for a field
/// typed by a declaration type parameter (its instantiation is unknown at the call site), else the declared type's.
// local
[[nodiscard]] AlVal xao_field_read_taint(auto fty, std::vector<std::string> tps, bool raw, auto aliases) {
  if (raw) {
    return al_sym("ret-exact-int");
  } else if (al_is_sym(fty) &&
    (!al_is_null(fty)) &&
    (!(al_is_null(al_member(al_string_downcase(al_str(fty)), tps))))) {
    return al_sym("ret-num");
  } else {
    return xao_decl_result_taint_kind_al(fty, aliases);
  }
}

/// Record the `int`/`num` taint of every generated field accessor `<prefix>-<field>` of a struct or ADT variant.
/// The `<prefix>-with-<field>` updater returns the aggregate, not the field, so it is never tainted.
// local
[[nodiscard]] XaoSymAnyMap xao_taints_fields(std::string pfx, std::vector<AlVal> fields, XaoSymAnyMap acc, auto aliases, std::vector<std::string> tps, bool raw) {
  if (al_list_empty(fields)) {
    return acc;
  } else {
    const auto fld = al_head(fields);
    if (!(al_is_pair(fld) && al_is_sym(al_head(fld)) && al_is_pair(al_tail(fld)))) {
      return xao_taints_fields(pfx, al_tail(fields), acc, aliases, tps, raw);
    } else {
      return xao_taints_fields(
        pfx,
        al_tail(fields),
        xao_taints_put_sym(
          acc,
          al_sym(al_cat(pfx, "-", al_str(al_head(fld)))),
          xao_field_read_taint(al_head(al_tail(fld)), tps, raw, aliases)
        ),
        aliases,
        tps,
        raw
      );
    }
  }
}

/// Record the field taints of every variant of an ADT declaration.
// local
[[nodiscard]] XaoSymAnyMap xao_taints_data_variants(std::vector<AlVal> vs, XaoSymAnyMap acc, auto aliases, std::vector<std::string> tps) {
  if (al_list_empty(vs)) {
    return acc;
  } else {
    const auto v = al_head(vs);
    if (al_is_pair(v) && al_is_sym(al_head(v)) && al_truthy(xao_proper_list_p(al_tail(v)))) {
      return xao_taints_data_variants(
        al_tail(vs),
        xao_taints_fields(al_str(al_head(v)), al_tail(v), acc, aliases, tps, false),
        aliases,
        tps
      );
    } else {
      return xao_taints_data_variants(al_tail(vs), acc, aliases, tps);
    }
  }
}

/// True for a struct the compiler stores with raw 64-bit `i64` slots (monomorphic, 1..6 fields, all `i64`).
// local
[[nodiscard]] bool xao_raw_i64_struct_fields_p(std::vector<std::string> tps, std::vector<AlVal> fields, auto aliases) {
  return (al_list_empty(tps) &&
    al_truthy(xao_proper_list_p(fields)) &&
    xao_list_all_pairs_p(fields) &&
    al_truthy(xao_raw_i64_ftys_p(xao_field_types_loop(fields, {}), aliases)));
}

/// True when every element is a `(name type)` field spec.
// local
[[nodiscard]] bool xao_list_all_pairs_p(std::vector<AlVal> xs) {
  if (al_list_empty(xs)) {
    return true;
  } else if (al_is_pair(al_head(xs)) && al_is_pair(al_tail(al_head(xs)))) {
    return xao_list_all_pairs_p(al_tail(xs));
  } else {
    return false;
  }
}

/// Declared types of a `(name type)` field-spec list, in order.
// local
[[nodiscard]] std::vector<AlVal> xao_field_types_loop(std::vector<AlVal> fs, std::vector<AlVal> acc) {
  if (al_list_empty(fs)) {
    return al_reverse(acc);
  } else {
    return xao_field_types_loop(al_tail(fs), al_cons(al_head(al_tail(al_head(fs))), acc));
  }
}

/// Record the return taint of one trait member: a Traits v2 `(def m ... -> R ...)` default or declaration, or a
/// bodyless Wave-T9C spec `(m (params) -> R ...)`.
// local
[[nodiscard]] XaoSymAnyMap xao_taints_trait_member(auto m, XaoSymAnyMap acc, auto aliases) {
  if (!(al_is_pair(m) && al_truthy(xao_proper_list_p(m)) && al_is_pair(al_tail(m)))) {
    return acc;
  } else if (al_truthy(xao_defun_head_p(al_head(m)))) {
    if (xao_proper_list_len(m) >= int64_t{4}) {
      return xao_taints_put_sym(
        acc,
        xao_fn_hdr_name(al_head(al_tail(m))),
        xao_decl_result_taint_kind_al(xao_defun_decl_ret_type(m), aliases)
      );
    } else {
      return acc;
    }
  } else if (al_truthy(xao_non_nil_sym_p(al_head(m)))) {
    const auto rest = al_tail(al_tail(m));
    if (al_is_pair(rest) &&
      al_is_sym(al_head(rest)) &&
      (!al_is_null(al_head(rest))) &&
      al_equal(al_string_downcase(al_str(al_head(rest))), "->") &&
      al_is_pair(al_tail(rest))) {
      return xao_taints_put_sym(
        acc,
        al_head(m),
        xao_decl_result_taint_kind_al(al_head(al_tail(rest)), aliases)
      );
    } else {
      return acc;
    }
  } else {
    return acc;
  }
}

/// Record the return taints of every member of a trait or impl block.
// local
[[nodiscard]] XaoSymAnyMap xao_taints_members(std::vector<AlVal> ms, XaoSymAnyMap acc, auto aliases) {
  if (al_list_empty(ms)) {
    return acc;
  } else {
    return xao_taints_members(
      al_tail(ms),
      xao_taints_trait_member(al_head(ms), acc, aliases),
      aliases
    );
  }
}

/// Add the module-qualified `m/name` spelling of every name a module body declares as tainted.
// local
[[nodiscard]] XaoSymAnyMap xao_taints_prefix_all(std::vector<AlVal> ks, XaoSymAnyMap sub, std::string mpfx, XaoSymAnyMap acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto s = al_head(ks);
    return xao_taints_prefix_all(
      al_tail(ks),
      sub,
      mpfx,
      xao_taints_put_sym(
        acc,
        al_sym(al_cat(mpfx, "/", al_string_downcase(al_str(s)))),
        al_get(sub, s)
      )
    );
  }
}

/// Index every declared `int`/`num` result position a call site can read: def, impl and trait method return types
/// and struct/ADT field accessors, module-qualified names included. The optimizer keeps no type for a call result,
/// so without this index an `int` field or an `int`-returning callee would reach a fixnum-only or trusted custom
/// rewrite as an untyped value; with it, every such operand fails closed exactly like an `int` parameter.
[[nodiscard]] XaoSymAnyMap xao_collect_taint_decls_al(std::vector<AlVal> forms, XaoSymAnyMap acc, auto aliases) {
  if (al_list_empty(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (!(al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_is_pair(al_tail(f)) &&
      al_truthy(xao_proper_list_p(f)))) {
      return xao_collect_taint_decls_al(al_tail(forms), acc, aliases);
    } else {
      const auto hd = al_head(f);
      if (al_truthy(xao_defun_head_p(hd)) &&
        (xao_proper_list_len(f) >= int64_t{4}) &&
        al_truthy(xao_fn_hdr_valid_p(al_head(al_tail(f))))) {
        return xao_collect_taint_decls_al(
          al_tail(forms),
          xao_taints_put_sym(
            acc,
            xao_fn_hdr_name(al_head(al_tail(f))),
            xao_decl_result_taint_kind_al(xao_defun_decl_ret_type(f), aliases)
          ),
          aliases
        );
      } else if (al_eq(hd, al_sym("struct")) || al_eq(hd, al_sym("defstruct"))) {
        const auto sn_sym = xao_type_hdr_name(al_head(al_tail(f)));
        if (al_is_null(sn_sym)) {
          return xao_collect_taint_decls_al(al_tail(forms), acc, aliases);
        } else {
          const auto tpset = xao_tparams_set(xao_type_hdr_tparams(al_head(al_tail(f))), AlMap{});
          const auto tps = xao_hdr_tparam_names(al_head(al_tail(f)));
          const auto fields = xao_extract_struct_fields_with(al_tail(al_tail(f)), tpset);
          const auto raw = xao_raw_i64_struct_fields_p(tps, fields, aliases);
          const auto acc1 = [&]() -> AlVal {
            if (al_is_null(xao_struct_ambiguous_extra(al_tail(al_tail(f)), tpset))) {
              return acc;
            } else {
              return xao_taints_fields(
                al_str(sn_sym),
                al_tail(al_tail(f)),
                acc,
                aliases,
                tps,
                al_truthy(raw)
              );
            }
          }();
          return xao_collect_taint_decls_al(
            al_tail(forms),
            xao_taints_fields(al_str(sn_sym), fields, acc1, aliases, tps, al_truthy(raw)),
            aliases
          );
        }
      } else if (al_eq(hd, al_sym("newtype"))) {
        return xao_collect_taint_decls_al(
          al_tail(forms),
          xao_t21a_taint_newtype(f, acc, aliases),
          aliases
        );
      } else if (al_eq(hd, al_sym("data"))) {
        if (al_truthy(xao_proper_list_p(al_tail(al_tail(f))))) {
          return xao_collect_taint_decls_al(
            al_tail(forms),
            xao_taints_data_variants(
              al_tail(al_tail(f)),
              acc,
              aliases,
              xao_hdr_tparam_names(al_head(al_tail(f)))
            ),
            aliases
          );
        } else {
          return xao_collect_taint_decls_al(al_tail(forms), acc, aliases);
        }
      } else if (al_eq(hd, al_sym("module")) && al_is_sym(al_head(al_tail(f)))) {
        const auto mpfx = al_string_downcase(al_str(al_head(al_tail(f))));
        const auto mal = xao_taint_module_aliases(al_tail(al_tail(f)), aliases);
        const auto sub = xao_collect_taint_decls_al(al_tail(al_tail(f)), AlMap{}, mal);
        return xao_collect_taint_decls_al(
          al_tail(forms),
          xao_taints_prefix_all(al_map_keys(sub), sub, mpfx, acc),
          aliases
        );
      } else if (al_truthy(xao_opt_trait_form_p(f))) {
        return xao_collect_taint_decls_al(
          al_tail(forms),
          xao_taints_members(al_tail(al_tail(f)), acc, aliases),
          aliases
        );
      } else if (al_truthy(xao_opt_impl_form_p(f))) {
        return xao_collect_taint_decls_al(
          al_tail(forms),
          xao_taints_members(al_tail(al_tail(f)), acc, aliases),
          aliases
        );
      } else if (al_truthy(xao_opt_param_impl_form_p(f))) {
        return xao_collect_taint_decls_al(
          al_tail(forms),
          xao_taints_members(al_tail(al_tail(al_tail(f))), acc, aliases),
          aliases
        );
      } else {
        return xao_collect_taint_decls_al(al_tail(forms), acc, aliases);
      }
    }
  }
}

/// A module body's own `(type ...)` declarations are in scope for its taints, so collect them over the enclosing
/// scope; a malformed declaration set falls back to the enclosing aliases rather than dropping the scope.
// local
[[nodiscard]] AlVal xao_taint_module_aliases(std::vector<AlVal> body, auto aliases) {
  const auto r = xao_collect_type_aliases_loop(
    body,
    al_if(al_is_null(aliases), [&]() { return AlMap{}; }, [&]() { return aliases; })
  );
  if (al_truthy(al_head(r))) {
    return al_tail(r);
  } else {
    return aliases;
  }
}

/// Index declared `int`/`num` result positions with no alias scope.
[[nodiscard]] XaoSymAnyMap xao_collect_taint_decls(std::vector<AlVal> forms, XaoSymAnyMap acc) {
  return xao_collect_taint_decls_al(forms, acc, nullptr);
}

/// Index the declared `int`/`num` result positions of a module body under both their plain and module-qualified
/// spellings, so a call inside the module and a qualified call outside it fail closed alike.
[[nodiscard]] XaoSymAnyMap xao_collect_module_taints_al(std::vector<AlVal> body, std::string mpfx, XaoSymAnyMap acc, auto aliases) {
  const auto sub = xao_collect_taint_decls_al(body, AlMap{}, aliases);
  return xao_taints_prefix_all(
    al_map_keys(sub),
    sub,
    mpfx,
    xao_taints_merge(al_map_keys(sub), sub, acc)
  );
}

/// Index a module body's declared result positions with no alias scope.
[[nodiscard]] XaoSymAnyMap xao_collect_module_taints(std::vector<AlVal> body, std::string mpfx, XaoSymAnyMap acc) {
  return xao_collect_module_taints_al(body, mpfx, acc, nullptr);
}

/// Merge one taint map into another, keeping every entry of both.
[[nodiscard]] XaoSymAnyMap xao_taints_merge(std::vector<AlVal> ks, XaoSymAnyMap src, XaoSymAnyMap dst) {
  if (al_list_empty(ks)) {
    return dst;
  } else {
    return xao_taints_merge(al_tail(ks), src, al_put(dst, al_head(ks), al_get(src, al_head(ks))));
  }
}

/// A trait method name is callable wherever the trait is in scope and dispatches to an impl, so it shadows any
/// same-named builtin for the whole file; bodyless member specs contribute their head symbol, Traits v2 `(def m ...)`
/// default methods contribute the declared method name, and a `:super` option with its supertrait list contributes none.
[[nodiscard]] XaoUniqShadowSet xao_shadow_trait_members(std::vector<AlVal> ms, XaoUniqShadowSet acc) {
  if (al_list_empty(ms)) {
    return acc;
  } else {
    const auto m = al_head(ms);
    if (xao_trait_super_kw_p(m)) {
      return xao_shadow_trait_members(
        al_if(al_is_pair(al_tail(ms)), [&]() { return al_tail(al_tail(ms)); }, [&]() { return nullptr; }),
        acc
      );
    } else if (al_is_pair(m) && al_truthy(xao_defun_head_p(al_head(m))) && al_is_pair(al_tail(m))) {
      const auto mn = xao_fn_hdr_name(al_head(al_tail(m)));
      return xao_shadow_trait_members(
        al_tail(ms),
        al_if(al_truthy(xao_non_nil_sym_p(mn)), [&]() { return xao_put_sym_both(acc, mn); }, [&]() { return acc; })
      );
    } else if (al_is_pair(m) && al_truthy(xao_non_nil_sym_p(al_head(m)))) {
      return xao_shadow_trait_members(al_tail(ms), xao_put_sym_both(acc, al_head(m)));
    } else {
      return xao_shadow_trait_members(al_tail(ms), acc);
    }
  }
}

/// Collect all top-level definitions (defuns, defvars, structs, ADTs, traits, and module-qualified names) that shadow builtins.
[[nodiscard]] XaoUniqShadowSet xao_collect_top_shadow(std::vector<AlVal> forms, XaoUniqShadowSet acc) {
  if (al_list_empty(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f)))) {
      return xao_collect_top_shadow(al_tail(forms), acc);
    } else {
      const auto hd = al_head(f);
      if (al_truthy(xao_defun_head_p(hd)) && al_truthy(xao_fn_hdr_valid_p(al_head(al_tail(f))))) {
        return xao_collect_top_shadow(
          al_tail(forms),
          xao_put_sym_both(acc, xao_fn_hdr_name(al_head(al_tail(f))))
        );
      } else if (al_truthy(xao_defun_head_p(hd)) &&
        al_is_pair(al_head(al_tail(f))) &&
        al_truthy(xao_non_nil_sym_p(al_head(al_head(al_tail(f)))))) {
        return xao_collect_top_shadow(
          al_tail(forms),
          xao_put_sym_both(acc, al_head(al_head(al_tail(f))))
        );
      } else if (al_truthy(xao_defun_head_p(hd)) && al_truthy(xao_non_nil_sym_p(al_head(al_tail(f))))) {
        return xao_collect_top_shadow(al_tail(forms), xao_put_sym_both(acc, al_head(al_tail(f))));
      } else if (al_eq(hd, al_sym("defvar")) && al_is_sym(al_head(al_tail(f)))) {
        return xao_collect_top_shadow(al_tail(forms), xao_put_sym_both(acc, al_head(al_tail(f))));
      } else if (al_eq(hd, al_sym("defstruct")) || al_eq(hd, al_sym("struct"))) {
        const auto sn_sym = xao_type_hdr_name(al_head(al_tail(f)));
        if (al_is_null(sn_sym)) {
          return xao_collect_top_shadow(al_tail(forms), acc);
        } else {
          const auto sn = al_str(sn_sym);
          const auto tpset = xao_tparams_set(xao_type_hdr_tparams(al_head(al_tail(f))), AlMap{});
          const auto fields = xao_extract_struct_fields_with(al_tail(al_tail(f)), tpset);
          const auto extra = xao_struct_ambiguous_extra(al_tail(al_tail(f)), tpset);
          const XaoUniqShadowSet m1 = xao_put_sym_type(acc, sn_sym);
          const XaoUniqShadowSet m2 = xao_put_sym_both(m1, al_sym(al_cat("make-", sn)));
          const XaoUniqShadowSet m3 = xao_put_sym_both(m2, al_sym(al_cat(sn, "-p")));
          const XaoUniqShadowSet m4 = [&]() -> AlVal {
            if (al_is_null(extra)) {
              return xao_shadow_struct_fields(sn, fields, m3);
            } else {
              return xao_shadow_struct_fields_uncertain(
                sn,
                extra,
                xao_shadow_struct_fields(sn, std::vector<AlVal>{al_head(fields)}, m3)
              );
            }
          }();
          return xao_collect_top_shadow(al_tail(forms), m4);
        }
      } else if (al_eq(hd, al_sym("newtype"))) {
        return xao_collect_top_shadow(al_tail(forms), xao_t21a_shadow_newtype(f, acc));
      } else if (al_eq(hd, al_sym("data"))) {
        const auto tn_sym = xao_type_hdr_name(al_head(al_tail(f)));
        if (al_is_null(tn_sym)) {
          return xao_collect_top_shadow(al_tail(forms), acc);
        } else {
          const auto tn = al_str(tn_sym);
          const XaoUniqShadowSet m1 = xao_put_sym_type(acc, tn_sym);
          const XaoUniqShadowSet m2 = xao_put_sym_both(m1, al_sym(al_cat(tn, "-p")));
          const XaoUniqShadowSet m3 = al_if(al_truthy(xao_proper_list_p(al_tail(al_tail(f)))), [&]() { return xao_shadow_data_variants(al_tail(al_tail(f)), m2); }, [&]() { return m2; });
          return xao_collect_top_shadow(al_tail(forms), m3);
        }
      } else if (al_eq(hd, al_sym("module")) && al_is_sym(al_head(al_tail(f)))) {
        const auto mpfx = al_string_downcase(al_str(al_head(al_tail(f))));
        const auto sub = xao_collect_top_shadow(al_tail(al_tail(f)), AlMap{});
        const XaoUniqShadowSet acc1 = xao_shadow_prefix_all(al_map_keys(sub), sub, mpfx, acc);
        return xao_collect_top_shadow(al_tail(forms), acc1);
      } else if (al_truthy(xao_opt_trait_form_p(f))) {
        return xao_collect_top_shadow(
          al_tail(forms),
          xao_shadow_trait_members(
            al_tail(al_tail(f)),
            xao_put_sym_type(xao_t18b_shadow_trait(f, acc), al_head(al_head(al_tail(f))))
          )
        );
      } else if (al_truthy(xao_opt_impl_form_p(f))) {
        return xao_collect_top_shadow(al_tail(forms), xao_collect_top_shadow(al_tail(al_tail(f)), acc));
      } else if (al_truthy(xao_opt_param_impl_form_p(f))) {
        return xao_collect_top_shadow(
          al_tail(forms),
          xao_collect_top_shadow(al_tail(al_tail(al_tail(f))), acc)
        );
      } else {
        return xao_collect_top_shadow(al_tail(forms), acc);
      }
    }
  }
}

/// Add module-qualified (mod/sym) shadow-only entries for every symbol defined inside a module.
/// Marked `'type` (non-`t`) so unexported/unimported qualified names block builtin rewrites without becoming droppable total values.
[[nodiscard]] XaoUniqShadowSet xao_shadow_prefix_all(std::vector<AlVal> ks, auto sub, std::string mpfx, XaoUniqShadowSet acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto s = al_head(ks);
    const auto q = al_sym(al_cat(mpfx, "/", al_string_downcase(al_str(s))));
    return xao_shadow_prefix_all(al_tail(ks), sub, mpfx, al_put(acc, q, al_sym("type")));
  }
}

/// Insert shadow-only (`'type`) entries from `ks` into `dst` without downgrading existing proven value bindings (`t`).
[[nodiscard]] XaoShadowSet xao_shadow_merge_op_only_loop(std::vector<AlVal> ks, XaoShadowSet dst) {
  if (al_list_empty(ks)) {
    return dst;
  } else {
    const auto k = al_head(ks);
    return xao_shadow_merge_op_only_loop(
      al_tail(ks),
      al_if(al_eq(al_map_get_or(dst, k, nullptr), true), [&]() { return dst; }, [&]() { return al_put(dst, k, al_sym("type")); })
    );
  }
}

/// Merge operator-shadowing entries from `extra` into `base` without claiming imported/external symbols are droppable values.
[[nodiscard]] XaoShadowSet xao_shadow_merge_op_only(XaoShadowSet base, XaoShadowSet extra) {
  return xao_shadow_merge_op_only_loop(al_map_keys(extra), base);
}

/// Insert entries from `src` into `dst`, setting `t` for value bindings and `'type` for shadow-only entries without downgrading existing `t` bindings.
[[nodiscard]] XaoShadowSet xao_shadow_merge_preserve_loop(std::vector<AlVal> ks, XaoShadowSet src, XaoShadowSet dst) {
  if (al_list_empty(ks)) {
    return dst;
  } else {
    const auto k = al_head(ks);
    const auto v = al_get(src, k);
    const auto ndst = [&]() -> AlVal {
      if (al_eq(v, true)) {
        return al_put(dst, k, true);
      } else if (al_eq(al_map_get_or(dst, k, nullptr), true)) {
        return dst;
      } else {
        return al_put(dst, k, al_sym("type"));
      }
    }();
    return xao_shadow_merge_preserve_loop(al_tail(ks), src, ndst);
  }
}

/// Merge shadow entries from `extra` into `base`, preserving existing `t` value bindings while keeping shadow-only `'type` entries non-`t`.
[[nodiscard]] XaoShadowSet xao_shadow_merge_preserve_val(XaoShadowSet base, XaoShadowSet extra) {
  return xao_shadow_merge_preserve_loop(al_map_keys(extra), extra, base);
}

/// Copy all entries from one map into another over an explicit key list.
template <typename K = AlVal, typename V = AlVal>
[[nodiscard]] std::unordered_map<K, V> xao_shadow_merge_loop(std::vector<K> ks, std::unordered_map<K, V> src, std::unordered_map<K, V> dst) {
  if (al_list_empty(ks)) {
    return dst;
  } else {
    return xao_shadow_merge_loop(
      al_tail(ks),
      src,
      al_put(dst, al_head(ks), al_get(src, al_head(ks)))
    );
  }
}

/// Merge two maps without mutating either input (entries in `b` override `a`).
template <typename K = AlVal, typename V = AlVal>
[[nodiscard]] std::unordered_map<K, V> xao_shadow_merge(std::unordered_map<K, V> a, std::unordered_map<K, V> b) {
  return xao_shadow_merge_loop(al_map_keys(b), b, a);
}

/// Check whether a rewritten defun can emit a complete Lean 4 soundness theorem with step-replay verification under `piv`/`law-map`/`tctx`.
// local
[[nodiscard]] AlVal xao_defun_certifiable_p_ctx(auto params, auto allow_big, auto orig_body, auto opt_body, auto body_certs, auto chg, auto ok, auto psh, auto piv, auto law_map, auto bmap, auto tctx) {
  if (al_is_null(chg) ||
    al_is_null(ok) ||
    (!(al_truthy(xao_list_len_eq(orig_body, int64_t{1})))) ||
    (!(al_truthy(xao_list_len_eq(opt_body, int64_t{1})))) ||
    (!(al_truthy(xao_list_len_eq(body_certs, int64_t{1}))))) {
    return nullptr;
  } else {
    const auto [pok, _binders, vmap, _pmap] = xao_build_param_cert_envs(params, allow_big, AlMap{}, nullptr, AlMap{}, AlMap{});
    if (al_is_null(pok)) {
      return nullptr;
    } else {
      const auto e_orig = al_head(orig_body);
      const auto e_opt = al_head(opt_body);
      const auto pc = al_head(body_certs);
      return al_and(
        (!(al_equal(e_orig, e_opt))),
        [&]() -> AlVal {
          return xao_cert_pcert_ok_p_ctx(e_orig, e_opt, pc, vmap, psh, piv, law_map, bmap, tctx);
        }
      );
    }
  }
}

/// Check whether a rewritten defun can emit a complete Lean 4 soundness theorem
[[nodiscard]] AlVal xao_defun_certifiable_p(auto params, auto allow_big, auto orig_body, auto opt_body, auto body_certs, auto chg, auto ok, auto psh, auto bmap) {
  return xao_defun_certifiable_p_ctx(
    params,
    allow_big,
    orig_body,
    opt_body,
    body_certs,
    chg,
    ok,
    psh,
    nullptr,
    nullptr,
    bmap,
    nullptr
  );
}

/// Gather explicitly exported symbol names from (export ...) forms inside a module body.
[[nodiscard]] std::pair<bool, XaoShadowSet> xao_collect_mod_body_exps(std::vector<AlVal> body, XaoShadowSet exps, bool has_exp) {
  if (al_list_empty(body)) {
    return std::pair<bool, XaoShadowSet>{has_exp, exps};
  } else {
    const auto f = al_head(body);
    if (al_is_pair(f) && al_eq(al_head(f), al_sym("export")) && al_truthy(xao_proper_list_p(f))) {
      return xao_collect_mod_body_exps(al_tail(body), xao_append_syms_to_map(al_tail(f), exps), true);
    } else {
      return xao_collect_mod_body_exps(al_tail(body), exps, has_exp);
    }
  }
}

/// Shared-map variant inserting both a symbol and its lowercased spelling into a shadow/export map.
[[nodiscard]] XaoShadowSet xao_put_sym_both_shared(XaoShadowSet acc, auto s) {
  if (!al_is_sym(s)) {
    return acc;
  } else {
    const auto st = al_str(s);
    const auto low = al_string_downcase(st);
    return al_put(al_put(acc, s, true), al_sym(low), true);
  }
}

/// Insert a list of symbol names (both exact and lowercased) into a shared shadow/export map.
[[nodiscard]] XaoShadowSet xao_append_syms_to_map(std::vector<AlVal> xs, XaoShadowSet acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else if (al_is_sym(al_head(xs))) {
    return xao_append_syms_to_map(al_tail(xs), xao_put_sym_both_shared(acc, al_head(xs)));
  } else {
    return xao_append_syms_to_map(al_tail(xs), acc);
  }
}

/// Re-kind one explicit export/import name against the defining module's own shadow map, returning `t` only for
/// genuine defined value bindings and `'type` (shadow-only) for types or missing names.
[[nodiscard]] AlVal xao_export_kind(auto s, auto own) {
  if (al_eq(al_map_get_or(own, s, nullptr), true) ||
    al_eq(al_map_get_or(own, al_sym(al_string_downcase(al_str(s))), nullptr), true)) {
    return true;
  } else {
    return al_sym("type");
  }
}

/// Carry each key of an explicit (export ...) map over at the kind the module body actually defines it with.
[[nodiscard]] XaoUniqShadowSet xao_rekind_exports_loop(std::vector<AlVal> ks, auto own, XaoUniqShadowSet acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return xao_rekind_exports_loop(al_tail(ks), own, al_put(acc, k, xao_export_kind(k, own)));
  }
}

/// Project an explicit module export map onto the module body's definition kinds: an exported struct/ADT type name
/// names no runtime value, so importers must not treat it as a bound value.
[[nodiscard]] XaoShadowSet xao_rekind_exports(auto exps, auto own) {
  return xao_rekind_exports_loop(al_map_keys(exps), own, AlMap{});
}

/// Insert an (import ... :only (...)) name list into a shadow map, marking a symbol as a bound value (`t`) only
/// when the module explicitly exports it as a value; otherwise adding a shadow-only `'type` entry.
[[nodiscard]] XaoShadowSet xao_append_only_syms(std::vector<AlVal> xs, auto emap, XaoShadowSet acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else if (al_is_sym(al_head(xs))) {
    const auto s = al_head(xs);
    const auto low = al_sym(al_string_downcase(al_str(s)));
    const auto is_val = ((!al_is_null(emap)) && al_eq(xao_export_kind(s, emap), true));
    const auto a1 = [&]() -> AlVal {
      if (al_truthy(is_val)) {
        return al_put(acc, s, true);
      } else if (al_eq(al_map_get_or(acc, s, nullptr), true)) {
        return acc;
      } else {
        return al_put(acc, s, al_sym("type"));
      }
    }();
    const auto a2 = [&]() -> AlVal {
      if (al_truthy(is_val)) {
        return al_put(a1, low, true);
      } else if (al_eq(al_map_get_or(a1, low, nullptr), true)) {
        return a1;
      } else {
        return al_put(a1, low, al_sym("type"));
      }
    }();
    return xao_append_only_syms(al_tail(xs), emap, a2);
  } else {
    return xao_append_only_syms(al_tail(xs), emap, acc);
  }
}

/// Collect per-module exported symbol sets while keeping exportless modules shadow-only (`'type`).
[[nodiscard]] XaoModExports xao_collect_mod_exports_with_imps(std::vector<AlVal> forms, XaoModExports acc) {
  if (al_list_empty(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_eq(al_head(f), al_sym("module")) &&
      (xao_proper_list_len(f) >= int64_t{2}) &&
      al_is_sym(al_head(al_tail(f)))) {
      const auto mname = al_string_downcase(al_str(al_head(al_tail(f))));
      const auto er = xao_collect_mod_body_exps(al_tail(al_tail(f)), AlMap{}, false);
      const auto emap = [&]() -> AlVal {
        if (al_truthy(al_head(er))) {
          return xao_rekind_exports(al_tail(er), xao_collect_top_shadow(al_tail(al_tail(f)), AlMap{}));
        } else {
          return xao_shadow_merge_op_only(
            AlMap{},
            xao_apply_imports_in_body(
              al_tail(al_tail(f)),
              acc,
              xao_collect_top_shadow(al_tail(al_tail(f)), AlMap{})
            )
          );
        }
      }();
      return xao_collect_mod_exports_with_imps(al_tail(forms), al_put(acc, mname, emap));
    } else {
      return xao_collect_mod_exports_with_imps(al_tail(forms), acc);
    }
  }
}

/// Return true if `forms` contains a top-level `(module <mname> ...)` matching `mname` case-insensitively.
[[nodiscard]] bool xao_has_top_module_p(std::vector<AlVal> forms, std::string mname) {
  if (al_list_empty(forms)) {
    return false;
  } else if (al_is_pair(al_head(forms)) &&
    al_eq(al_head(al_head(forms)), al_sym("module")) &&
    (xao_proper_list_len(al_head(forms)) >= int64_t{2}) &&
    al_is_sym(al_head(al_tail(al_head(forms)))) &&
    al_equal(al_string_downcase(al_str(al_head(al_tail(al_head(forms))))), mname)) {
    return true;
  } else {
    return xao_has_top_module_p(al_tail(forms), mname);
  }
}

/// Merge exported symbol tables from an externally imported module file (wrapped or bare) into `mod-exps`.
[[nodiscard]] XaoModExports xao_collect_ext_mod_exports(std::vector<AlVal> ext_forms, std::string mname, XaoModExports mod_exps) {
  const auto me0 = xao_collect_mod_exports(ext_forms, mod_exps);
  const auto me1 = xao_collect_mod_exports_with_imps(ext_forms, me0);
  if (xao_has_top_module_p(ext_forms, mname)) {
    return me1;
  } else {
    const auto er = xao_collect_mod_body_exps(ext_forms, AlMap{}, false);
    const auto emap = [&]() -> AlVal {
      if (al_truthy(al_head(er))) {
        return xao_rekind_exports(al_tail(er), xao_collect_top_shadow(ext_forms, AlMap{}));
      } else {
        return xao_shadow_merge_op_only(
          AlMap{},
          xao_apply_imports_in_body(ext_forms, me1, xao_collect_top_shadow(ext_forms, AlMap{}))
        );
      }
    }();
    return al_put(me1, mname, emap);
  }
}

/// Map each in-file module name to its exported symbol table (keeping exportless modules shadow-only `'type`).
[[nodiscard]] XaoModExports xao_collect_mod_exports(std::vector<AlVal> forms, XaoModExports acc) {
  if (al_list_empty(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_eq(al_head(f), al_sym("module")) &&
      (xao_proper_list_len(f) >= int64_t{2}) &&
      al_is_sym(al_head(al_tail(f)))) {
      const auto mname = al_string_downcase(al_str(al_head(al_tail(f))));
      const auto er = xao_collect_mod_body_exps(al_tail(al_tail(f)), AlMap{}, false);
      const auto own = xao_collect_top_shadow(al_tail(al_tail(f)), AlMap{});
      const auto emap = al_if(al_truthy(al_head(er)), [&]() { return xao_rekind_exports(al_tail(er), own); }, [&]() { return xao_shadow_merge_op_only(AlMap{}, own); });
      return xao_collect_mod_exports(al_tail(forms), al_put(acc, mname, emap));
    } else {
      return xao_collect_mod_exports(al_tail(forms), acc);
    }
  }
}

/// Check whether a byte is a valid leading character of a module or alias segment (ASCII letter or underscore).
[[nodiscard]] bool xao_mod_seg_start_p(int64_t c) {
  return (((c >= int64_t{65}) && (c <= int64_t{90})) ||
    ((c >= int64_t{97}) && (c <= int64_t{122})) ||
    (c == int64_t{95}));
}

/// Check whether a byte is valid inside a module or alias segment (alphanumeric, underscore, or hyphen).
[[nodiscard]] bool xao_mod_seg_char_p(int64_t c) {
  return (xao_mod_seg_start_p(c) || ((c >= int64_t{48}) && (c <= int64_t{57})) || (c == int64_t{45}));
}

/// Tail-recursively validate remaining bytes of a single module alias segment.
[[nodiscard]] bool xao_valid_mod_seg_loop(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if (xao_mod_seg_char_p(al_at(s, i))) {
    return xao_valid_mod_seg_loop(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return false;
  }
}

/// Validate a single module alias segment (1..64 bytes, leading letter/underscore, rest alphanumeric/_/-).
[[nodiscard]] bool xao_valid_mod_seg_p(std::string s) {
  const auto n = al_len(s);
  return ((n >= int64_t{1}) &&
    (n <= int64_t{64}) &&
    xao_mod_seg_start_p(al_at_c<0>(s)) &&
    xao_valid_mod_seg_loop(s, int64_t{1}, n));
}

/// Tail-recursively validate 1..8 dot-separated module segments with safe identifier characters.
[[nodiscard]] bool xao_valid_mod_name_loop(std::string s, int64_t i, int64_t n, int64_t seg_len, int64_t seg_cnt) {
  if (i >= n) {
    return ((seg_len > int64_t{0}) && (seg_cnt <= int64_t{8}));
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{46}) {
      if ((seg_len == int64_t{0}) || (seg_cnt >= int64_t{8})) {
        return false;
      } else {
        return xao_valid_mod_name_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          int64_t{0},
          al_fx_add(seg_cnt, int64_t{1})
        );
      }
    } else if (seg_len == int64_t{0}) {
      if (xao_mod_seg_start_p(c)) {
        return xao_valid_mod_name_loop(s, al_fx_add(i, int64_t{1}), n, int64_t{1}, seg_cnt);
      } else {
        return false;
      }
    } else if (xao_mod_seg_char_p(c)) {
      return xao_valid_mod_name_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(seg_len, int64_t{1}),
        seg_cnt
      );
    } else {
      return false;
    }
  }
}

/// Enforce Alien module name syntax (1..64 bytes, 1..8 dotted identifier segments), blocking path traversal.
[[nodiscard]] bool xao_valid_mod_name_p(std::string s) {
  const auto n = al_len(s);
  return ((n >= int64_t{1}) &&
    (n <= int64_t{64}) &&
    xao_valid_mod_name_loop(s, int64_t{0}, n, int64_t{0}, int64_t{1}));
}

/// Tail-recursively split a validated dotted module name on '.' into relative path segments.
[[nodiscard]] XaoStrList xao_split_mod_segs_loop(std::string s, int64_t i, int64_t n, int64_t start, XaoStrList acc) {
  if (i >= n) {
    return al_reverse(al_cons(al_sub(s, start, n), acc));
  } else if (al_at(s, i) == int64_t{46}) {
    return xao_split_mod_segs_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(i, int64_t{1}),
      al_cons(al_sub(s, start, i), acc)
    );
  } else {
    return xao_split_mod_segs_loop(s, al_fx_add(i, int64_t{1}), n, start, acc);
  }
}

/// Map a validated dotted module name like "sub.evil" to its relative file path "sub/evil.aln".
[[nodiscard]] std::string xao_mod_name_to_relpath(std::string name) {
  return al_cat(xao_join(
    xao_split_mod_segs_loop(name, int64_t{0}, al_len(name), int64_t{0}, nullptr),
    "/"
  ), ".aln");
}

/// Return true if every element of an :only symbol list is a symbol without a '/' separator.
[[nodiscard]] bool xao_all_syms_no_slash_p(std::vector<AlVal> xs) {
  if (al_list_empty(xs)) {
    return true;
  } else if (al_is_sym(al_head(xs)) && (!al_truthy(xao_str_has_slash(al_str(al_head(xs)))))) {
    return xao_all_syms_no_slash_p(al_tail(xs));
  } else {
    return false;
  }
}

/// Strictly parse Alien (import mod [:as alias] [:only (...)]) options, returning #(ok-p alias has-only only-list).
[[nodiscard]] std::vector<AlVal> xao_parse_import_opts_strict(std::vector<AlVal> opts, auto alias, bool has_only, std::vector<AlVal> only_list) {
  if (al_list_empty(opts)) {
    return std::vector<AlVal>{true, alias, has_only, only_list};
  } else {
    const auto k = al_head(opts);
    if (!al_is_sym(k)) {
      return std::vector<AlVal>{nullptr, nullptr, nullptr, nullptr};
    } else {
      const auto ks = al_string_downcase(al_str(k));
      if (al_equal(ks, ":as")) {
        if ((!al_is_null(alias)) ||
          (!al_is_pair(al_tail(opts))) ||
          (!al_is_sym(al_head(al_tail(opts))))) {
          return std::vector<AlVal>{nullptr, nullptr, nullptr, nullptr};
        } else {
          const auto al = al_string_downcase(al_str(al_head(al_tail(opts))));
          if (xao_valid_mod_seg_p(al)) {
            return xao_parse_import_opts_strict(al_tail(al_tail(opts)), al, has_only, only_list);
          } else {
            return std::vector<AlVal>{nullptr, nullptr, nullptr, nullptr};
          }
        }
      } else if (al_equal(ks, ":only")) {
        if (has_only ||
          (!al_is_pair(al_tail(opts))) ||
          (!al_truthy(xao_proper_list_p(al_head(al_tail(opts))))) ||
          (!xao_all_syms_no_slash_p(al_head(al_tail(opts))))) {
          return std::vector<AlVal>{nullptr, nullptr, nullptr, nullptr};
        } else {
          return xao_parse_import_opts_strict(
            al_tail(al_tail(opts)),
            alias,
            true,
            al_head(al_tail(opts))
          );
        }
      } else {
        return std::vector<AlVal>{nullptr, nullptr, nullptr, nullptr};
      }
    }
  }
}

/// Extend the lexical shadow map with any unqualified names brought into scope by an (import ...) form.
[[nodiscard]] XaoShadowSet xao_apply_import_shadow(auto imp_form, XaoModExports mod_exps, XaoShadowSet shadow) {
  if (!(al_is_pair(imp_form) &&
    al_eq(al_head(imp_form), al_sym("import")) &&
    al_is_pair(al_tail(imp_form)) &&
    al_is_sym(al_head(al_tail(imp_form))))) {
    return shadow;
  } else {
    const auto mname = al_string_downcase(al_str(al_head(al_tail(imp_form))));
    const auto opts = al_if(al_truthy(xao_proper_list_p(al_tail(al_tail(imp_form)))), [&]() { return xao_parse_import_opts_strict(al_tail(al_tail(imp_form)), nullptr, false, {}); }, [&]() { return std::vector<AlVal>{nullptr, nullptr, nullptr, nullptr}; });
    const auto opts_ok = al_at_c<0>(opts);
    const auto alias = al_at_c<1>(opts);
    const auto has_only = al_at_c<2>(opts);
    const auto only_list = al_at_c<3>(opts);
    if (al_is_null(opts_ok)) {
      return shadow;
    } else if (!al_is_null(alias)) {
      return shadow;
    } else if (al_truthy(has_only)) {
      return xao_append_only_syms(only_list, al_get(mod_exps, mname), shadow);
    } else {
      const auto emap = al_get(mod_exps, mname);
      if (al_is_null(emap)) {
        return shadow;
      } else {
        return xao_shadow_merge_preserve_val(shadow, emap);
      }
    }
  }
}

/// Apply all (import ...) forms inside a module body to build its effective shadow map.
[[nodiscard]] XaoShadowSet xao_apply_imports_in_body(std::vector<AlVal> body, XaoModExports mod_exps, XaoShadowSet shadow) {
  if (al_list_empty(body)) {
    return shadow;
  } else {
    const auto f = al_head(body);
    if (al_is_pair(f) && al_eq(al_head(f), al_sym("import"))) {
      return xao_apply_imports_in_body(
        al_tail(body),
        mod_exps,
        xao_apply_import_shadow(f, mod_exps, shadow)
      );
    } else {
      return xao_apply_imports_in_body(al_tail(body), mod_exps, shadow);
    }
  }
}

/// True when some used step names a law that is not a built-in (user-supplied, unchecked).
/// Verified counts carry custom-law defuns as 1000000 each; decoded in xao-optimize-program-cert-ex.
[[nodiscard]] bool xao_any_custom_name_p(XaoStrList names, XaoSymSet bmap) {
  if (al_is_null(names)) {
    return false;
  } else if (!(al_has(bmap, al_sym(al_head(names))))) {
    return true;
  } else {
    return xao_any_custom_name_p(al_tail(names), bmap);
  }
}

/// Return true if any proof certificate in a function's body used a non-built-in custom law.
[[nodiscard]] bool xao_certs_use_custom_p(std::vector<AlVal> certs, XaoSymSet bmap) {
  const auto [lnames, _snames] = xao_pcert_list_collect_rules(certs, nullptr, nullptr);
  return xao_any_custom_name_p(lnames, bmap);
}

/// Filter a shadow map to ONLY symbols that Lean cert validation/proof emission can ever consult
/// (the 34 ops in xao-cert-op-info plus list/let/let*/t/__xa_nil_sym and any builtin/law ops).
/// Avoids copying O(N_defuns) top-shadow entries inside every cert record across pmap-vec workers!
[[nodiscard]] std::vector<AlVal> xao_cert_shadow_keys() {
  return sexp(
    al_sym("+"),
    al_sym("-"),
    al_sym("*"),
    al_sym("fx+"),
    al_sym("fx-"),
    al_sym("fx*"),
    al_sym("fxand"),
    al_sym("fxor"),
    al_sym("fxxor"),
    al_sym("fxshl"),
    al_sym("fxshr"),
    al_sym("fx<"),
    al_sym("fx>"),
    al_sym("fx<="),
    al_sym("fx>="),
    al_sym("fx="),
    al_sym("<"),
    al_sym(">"),
    al_sym("<="),
    al_sym(">="),
    al_sym("="),
    al_sym("equal"),
    al_sym("not"),
    al_sym("null"),
    al_sym("pairp"),
    al_sym("numberp"),
    al_sym("car"),
    al_sym("cdr"),
    al_sym("reverse"),
    al_sym("cons"),
    al_sym("append"),
    al_sym("and"),
    al_sym("or"),
    al_sym("if"),
    al_sym("list"),
    al_sym("let"),
    al_sym("let*"),
    true,
    al_sym("__xa_nil_sym"),
    al_sym("/"),
    al_sym("mod"),
    al_sym("eq"),
    al_sym("stringp"),
    al_sym("symbolp"),
    al_sym("vecp"),
    al_sym("mapp"),
    al_sym("pidp"),
    al_sym("f64p"),
    al_sym("f32-vecp"),
    al_sym("f64-vecp"),
    al_sym("i32-vecp"),
    al_sym("u8-vecp"),
    al_sym("len"),
    al_sym("length"),
    al_sym("string-length"),
    al_sym("vec-len"),
    al_sym("map-len"),
    al_sym("char-code"),
    al_sym("vec"),
    al_sym("quote"),
    al_sym("lambda"),
    al_sym("progn")
  );
}

/// Retain only keys from `ks` that appear in shadow map `sh` when building a minimal certificate shadow map,
/// carrying each key's kind (`t` value binding vs `'type`) across unchanged.
[[nodiscard]] XaoUniqShadowSet xao_narrow_cert_shadow_loop(std::vector<AlVal> ks, XaoShadowSet sh, XaoUniqShadowSet acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    if (al_has(sh, k)) {
      return xao_narrow_cert_shadow_loop(al_tail(ks), sh, al_put(acc, k, al_map_get_or(sh, k, true)));
    } else {
      return xao_narrow_cert_shadow_loop(al_tail(ks), sh, acc);
    }
  }
}

/// Project a scope's shadow map onto the fixed set of certificate-relevant operator names so Lean proof certificates stay compact.
[[nodiscard]] XaoShadowSet xao_narrow_cert_shadow(auto sh) {
  if (al_is_null(sh) || (al_len(sh) == int64_t{0})) {
    return AlMap{};
  } else {
    return xao_narrow_cert_shadow_loop(
      xao_cert_shadow_keys(),
      al_narrow<XaoShadowSet>(sh),
      AlMap{}
    );
  }
}

/// Check whether an already-split return base type names a user-defined struct, ADT, or type parameter.
// local
[[nodiscard]] bool xao_user_struct_base_with_p(auto base, [[maybe_unused]] auto _tpset) {
  if (al_is_null(base) || al_truthy(xao_fl_form_p(base))) {
    return false;
  } else if (al_truthy(xao_sym_bang_p(base))) {
    return false;
  } else if (al_is_sym(base)) {
    return (!al_truthy(xao_builtin_type_name_p(al_string_downcase(al_str(base)))));
  } else if (al_is_pair(base) && al_is_sym(al_head(base))) {
    const auto hs = al_string_downcase(al_str(al_head(base)));
    return (al_equal(hs, "struct") || (!al_truthy(xao_builtin_type_ctor_p(hs))));
  } else {
    return false;
  }
}

/// Check whether an already-split return base type names a user-defined struct, ADT, or type parameter.
[[nodiscard]] bool xao_user_struct_base_p(auto base) {
  return xao_user_struct_base_with_p(base, nullptr);
}

/// Pure per-defun optimizer with `(type ...)` alias map `aliases`, returning (values opt-form dcnt rcnt vcnt crecs-list).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xao_opt_one_defun_form_a(auto f, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto top_shadow, auto require_lean_cert, auto bmap, auto aliases) {
  const auto kw = al_nth(int64_t{0}, f);
  const auto fhdr = al_nth(int64_t{1}, f);
  const auto fname = xao_fn_hdr_name(fhdr);
  const auto tpset = xao_tparams_set(xao_fn_hdr_tparams(fhdr), AlMap{});
  const auto epset = xao_eparams_set(xao_fn_hdr_eparams(fhdr), AlMap{});
  const auto tctx = xao_make_tctx_full_ctors(epset, xao_env_al(aliases), tpset, xao_env_ctors(aliases));
  const auto params = al_nth(int64_t{2}, f);
  const auto rest = al_tail(al_tail(al_tail(f)));
  const auto [pok, _fps, _rp] = xao_parse_params_with(params, true, true, tpset, tctx);
  if (al_is_null(pok)) {
    return std::make_tuple(f, int64_t{1}, int64_t{0}, int64_t{0}, nullptr);
  } else {
    const auto [prefix, body] = xao_split_def_parts_with(rest, epset);
    const auto rawret = xao_prefix_ret_type(prefix);
    const auto rbase = al_if(al_is_null(rawret), [&]() { return nullptr; }, [&]() { return al_head(xao_split_ret_refinement_with_ctx(rawret, tpset, tctx, top_shadow)); });
    const auto rok = al_and(
      al_or(
        al_is_null(rawret),
        [&]() -> AlVal {
          return al_and(
            (!(al_truthy(xao_inline_refine_type_p(rawret, tpset, tctx)))),
            [&]() -> AlVal {
              return xao_type_expr_p_with_eff(rbase, tpset, tctx, true);
            }
          );
        }
      ),
      [&]() -> AlVal {
        return (!(al_truthy(xao_def_length_clash_p(params, rawret, tpset, xao_env_al(aliases)))));
      }
    );
    if (al_is_null(rok)) {
      return std::make_tuple(f, int64_t{1}, int64_t{0}, int64_t{0}, nullptr);
    } else {
      const auto allow_big = xao_user_struct_base_with_p(rbase, tpset);
      const auto [psh, piv0] = xao_split_param_info_al(
        params,
        top_shadow,
        xao_env_taints(aliases),
        allow_big,
        xao_aliases_without_tpset(xao_env_al(aliases), tpset)
      );
      const auto setq_vars = xao_collect_setq_vars_list(body, nullptr);
      const auto has_setq = (!al_is_null(setq_vars));
      const auto piv = al_if(al_truthy(has_setq), [&]() { return xao_intvars_del_mut_syms(setq_vars, piv0); }, [&]() { return piv0; });
      const auto lg = al_if(((!al_truthy(has_setq)) && al_truthy(xao_t15_litget_on_p(require_lean_cert, bmap))), [&]() { return xao_t15_litget_body(body, psh, piv, impure_fns); }, [&]() { return al_cons(body, int64_t{0}); });
      const auto lg_chg = al_and(
        (al_tail(lg) > int64_t{0}),
        [&]() -> AlVal {
          return xao_litget_verify_list(body, al_head(lg), psh, piv, impure_fns);
        }
      );
      const auto body1 = al_if(al_truthy(lg_chg), [&]() { return al_head(lg); }, [&]() { return body; });
      const auto [obody00, ok, chg00, body_certs0] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal> {
        const auto root_k = xao_def_root_class(fhdr, prefix, body1);
        if (al_is_null(root_k)) {
          return xao_opt_expr_list(
            body1,
            laws,
            max_iters,
            node_cap,
            impure_fns,
            psh,
            piv,
            has_setq,
            tctx,
            nullptr,
            nullptr,
            true,
            nullptr
          );
        } else {
          return xao_opt_root_body(
            al_head(body1),
            laws,
            max_iters,
            node_cap,
            impure_fns,
            psh,
            piv,
            has_setq,
            tctx,
            root_k
          );
        }
      }();
      const auto chg0 = al_or(chg00, [&]() -> AlVal { return lg_chg; });
      const auto obody0 = al_if(al_truthy(chg00), [&]() { return obody00; }, [&]() { return body1; });
      const auto obody = al_if(al_truthy(chg0), [&]() { return xao_def_body_keep_header(prefix, body, obody0); }, [&]() { return obody0; });
      const auto chg = al_and(
        chg0,
        [&]() -> AlVal {
          return (al_eq(obody, obody0) || (!(al_equal(obody, body))));
        }
      );
      const auto body_certs = [&]() -> AlVal {
        if (al_eq(obody, obody0)) {
          return body_certs0;
        } else if (al_eq(obody, body)) {
          return nullptr;
        } else {
          return al_cons(nullptr, al_tail(body_certs0));
        }
      }();
      const auto cert_psh = al_if((al_truthy(require_lean_cert) && al_truthy(chg)), [&]() { return xao_narrow_cert_shadow(psh); }, [&]() { return nullptr; });
      const auto law_map = al_if((al_truthy(require_lean_cert) && al_truthy(chg)), [&]() { return al_at_c<4>(xao_ensure_law_index(laws)); }, [&]() { return nullptr; });
      const auto revert_p = al_and(
        require_lean_cert,
        [&]() -> AlVal {
          return al_and(
            chg,
            [&]() -> AlVal {
              return (!(al_truthy(xao_defun_certifiable_p_ctx(
                params,
                allow_big,
                body,
                obody,
                body_certs,
                chg,
                ok,
                cert_psh,
                piv,
                law_map,
                bmap,
                tctx
              ))));
            }
          );
        }
      );
      const auto use_obody = al_if(al_truthy(revert_p), [&]() { return body; }, [&]() { return obody; });
      const auto use_certs = al_if(al_truthy(revert_p), [&]() { return nullptr; }, [&]() { return body_certs; });
      const auto use_chg = al_if(al_truthy(revert_p), [&]() { return nullptr; }, [&]() { return chg; });
      const auto use_ok = al_if(al_truthy(revert_p), [&]() { return true; }, [&]() { return ok; });
      const auto nf = al_if((al_truthy(revert_p) || al_is_null(chg)), [&]() { return f; }, [&]() { return al_cons(kw, al_cons(fhdr, al_cons(params, xao_append_fast(prefix, use_obody)))); });
      const auto nrcnt = (al_truthy(use_chg) ? int64_t{1} : int64_t{0});
      const auto custom_p = al_and(
        use_chg,
        [&]() -> AlVal {
          return al_and(
            use_ok,
            [&]() -> AlVal {
              return xao_certs_use_custom_p(body_certs, al_narrow<XaoSymSet>(bmap));
            }
          );
        }
      );
      const auto nvcnt = [&]() -> AlVal {
        if (!(al_truthy(use_chg) && al_truthy(use_ok))) {
          return int64_t{0};
        } else if (al_truthy(custom_p)) {
          return int64_t{1000000};
        } else {
          return int64_t{1};
        }
      }();
      const auto crecs = [&]() -> AlVal {
        if (al_truthy(require_lean_cert) && al_truthy(use_chg) && al_truthy(use_ok)) {
          return al_list(
            std::vector<AlVal>{
              fname,
              params,
              allow_big,
              body,
              use_obody,
              use_certs,
              use_chg,
              use_ok,
              cert_psh,
              piv,
              tctx,
            }
          );
        } else {
          return nullptr;
        }
      }();
      return std::make_tuple(nf, int64_t{1}, nrcnt, nvcnt, crecs);
    }
  }
}

/// Pure per-defun optimizer without pre-collected aliases.
[[nodiscard]] AlVal xao_opt_one_defun_form(auto f, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto top_shadow, auto require_lean_cert, auto bmap) {
  return xao_opt_one_defun_form_a(
    f,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    top_shadow,
    require_lean_cert,
    bmap,
    nullptr
  );
}

/// Optimize the `def` members of an `(impl (Trait Type) ...)` block with the per-defun optimizer, keeping every
/// non-def member verbatim, and accumulate defun/rewrite/verified counts and Lean certificate records in source order.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xao_opt_impl_members_loop(auto ms, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto top_shadow, auto require_lean_cert, auto bmap, auto aliases, auto acc, auto crecs, auto dcnt, auto rcnt, auto vcnt) {
  if (al_is_null(ms)) {
    return std::make_tuple(al_reverse(acc), std::vector<AlVal>{dcnt, rcnt, vcnt}, al_reverse(crecs));
  } else {
    const auto m = al_head(ms);
    if (al_truthy(xao_opt_defun_form_p(m))) {
      const auto [nm, dd, dr, dv, mcrecs] = xao_opt_one_defun_form_a(
        m,
        laws,
        max_iters,
        node_cap,
        impure_fns,
        top_shadow,
        require_lean_cert,
        bmap,
        aliases
      );
      return xao_opt_impl_members_loop(
        al_tail(ms),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        top_shadow,
        require_lean_cert,
        bmap,
        aliases,
        al_cons(nm, acc),
        al_if(al_is_null(mcrecs), [&]() { return crecs; }, [&]() { return xao_rev_append(mcrecs, crecs); }),
        al_fx_add(dcnt, dd),
        al_fx_add(rcnt, dr),
        al_fx_add(vcnt, dv)
      );
    } else {
      return xao_opt_impl_members_loop(
        al_tail(ms),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        top_shadow,
        require_lean_cert,
        bmap,
        aliases,
        al_cons(m, acc),
        crecs,
        dcnt,
        rcnt,
        vcnt
      );
    }
  }
}

/// Pure per-form optimizer with alias map `aliases`, returning (values opt-form dcnt rcnt vcnt crecs-list).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xao_opt_one_top_form_a(auto f, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto top_shadow, auto mod_exps, auto require_lean_cert, auto bmap, auto allow_par, auto aliases) {
  if (al_truthy(xao_opt_module_form_p(f))) {
    const auto mar = xao_collect_and_validate_aliases_with(
      al_tail(al_tail(f)),
      xao_env_al(aliases),
      xao_env_mt(aliases)
    );
    if (al_is_null(al_at_c<0>(mar))) {
      return std::make_tuple(f, xao_count_defuns(al_tail(al_tail(f)), int64_t{0}), int64_t{0}, int64_t{0}, nullptr);
    } else {
      const auto mod_shadow = xao_shadow_merge(top_shadow, xao_collect_top_shadow(al_tail(al_tail(f)), AlMap{}));
      const auto [mobody, mcnts, mcrecs] = xao_opt_program_loop_ex_a(
        al_tail(al_tail(f)),
        laws,
        al_narrow<int64_t>(max_iters),
        al_narrow<int64_t>(node_cap),
        impure_fns,
        mod_shadow,
        al_narrow<XaoModExports>(mod_exps),
        al_truthy(require_lean_cert),
        al_narrow<XaoSymSet>(bmap),
        al_truthy(allow_par),
        xao_pack_tdecls(
          al_at_c<1>(mar),
          al_at_c<2>(mar),
          xao_collect_module_taints_al(
            al_tail(al_tail(f)),
            al_string_downcase(al_str(al_head(al_tail(f)))),
            xao_env_taints(aliases),
            al_at_c<1>(mar)
          )
        )
      );
      return std::make_tuple(al_cons(al_sym("module"), al_cons(al_head(al_tail(f)), mobody)), al_at_c<0>(mcnts), al_at_c<1>(mcnts), al_at_c<2>(mcnts), mcrecs);
    }
  } else if (al_truthy(xao_t18b_preserve_impl_p(f, top_shadow))) {
    return std::make_tuple(f, xao_count_defuns(xao_impl_member_forms(f), int64_t{0}), int64_t{0}, int64_t{0}, nullptr);
  } else if (al_truthy(xao_opt_impl_form_p(f))) {
    const auto impl_shadow = xao_shadow_merge(top_shadow, xao_collect_top_shadow(al_tail(al_tail(f)), AlMap{}));
    const auto [ibody, icnts, icrecs] = xao_opt_impl_members_loop(
      al_tail(al_tail(f)),
      laws,
      max_iters,
      node_cap,
      impure_fns,
      impl_shadow,
      require_lean_cert,
      bmap,
      aliases,
      nullptr,
      nullptr,
      int64_t{0},
      int64_t{0},
      int64_t{0}
    );
    return std::make_tuple(al_cons(al_sym("impl"), al_cons(al_head(al_tail(f)), ibody)), al_at_c<0>(icnts), al_at_c<1>(icnts), al_at_c<2>(icnts), icrecs);
  } else if (al_truthy(xao_opt_param_impl_form_p(f))) {
    const auto pms = al_tail(al_tail(al_tail(f)));
    const auto pimpl_shadow = xao_shadow_merge(top_shadow, xao_collect_top_shadow(pms, AlMap{}));
    const auto [pbody, pcnts, pcrecs] = xao_opt_impl_members_loop(
      pms,
      laws,
      max_iters,
      node_cap,
      impure_fns,
      pimpl_shadow,
      require_lean_cert,
      bmap,
      aliases,
      nullptr,
      nullptr,
      int64_t{0},
      int64_t{0},
      int64_t{0}
    );
    return std::make_tuple(al_cons(al_sym("impl"), al_cons(al_head(al_tail(f)), al_cons(al_nth(int64_t{2}, f), pbody))), al_at_c<0>(pcnts), al_at_c<1>(pcnts), al_at_c<2>(pcnts), pcrecs);
  } else if (al_truthy(xao_opt_defun_form_p(f))) {
    return xao_opt_one_defun_form_a(
      f,
      laws,
      max_iters,
      node_cap,
      impure_fns,
      top_shadow,
      require_lean_cert,
      bmap,
      aliases
    );
  } else {
    return std::make_tuple(f, int64_t{0}, int64_t{0}, int64_t{0}, nullptr);
  }
}

/// Pure per-form optimizer returning (values opt-form dcnt rcnt vcnt crecs-list)
[[nodiscard]] AlVal xao_opt_one_top_form(auto f, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto top_shadow, auto mod_exps, auto require_lean_cert, auto bmap, auto allow_par) {
  return xao_opt_one_top_form_a(
    f,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    top_shadow,
    mod_exps,
    require_lean_cert,
    bmap,
    allow_par,
    nullptr
  );
}

/// Packed single-form task wrapper returning (vec opt-form dcnt rcnt vcnt crecs-list)
[[nodiscard]] AlVal xao_opt_one_form_task(auto f, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto top_shadow, auto require_lean_cert, auto bmap) {
  const auto [nf, dd, dr, dv, fcrecs] = xao_opt_one_top_form_a(
    f,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    top_shadow,
    AlMap{},
    require_lean_cert,
    bmap,
    nullptr,
    nullptr
  );
  return std::vector<AlVal>{nf, dd, dr, dv, fcrecs};
}

/// Sequential program loop with alias map `aliases`, returning (values opt-forms (vec dcnt rcnt vcnt) cert-recs).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xao_opt_program_seq_loop_m_a(auto forms, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto top_shadow, auto mod_exps, auto require_lean_cert, auto bmap, auto allow_par, auto aliases, auto acc, auto crecs, auto dcnt, auto rcnt, auto vcnt) {
  if (al_is_null(forms)) {
    return std::make_tuple(al_reverse(acc), std::vector<AlVal>{dcnt, rcnt, vcnt}, al_reverse(crecs));
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_eq(al_head(f), al_sym("import"))) {
      const auto nshadow = xao_apply_import_shadow(
        f,
        al_narrow<XaoModExports>(mod_exps),
        al_narrow<XaoShadowSet>(top_shadow)
      );
      return xao_opt_program_seq_loop_m_a(
        al_tail(forms),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        nshadow,
        mod_exps,
        require_lean_cert,
        bmap,
        allow_par,
        aliases,
        al_cons(f, acc),
        crecs,
        dcnt,
        rcnt,
        vcnt
      );
    } else {
      const auto [nf, dd, dr, dv, fcrecs] = xao_opt_one_top_form_a(
        f,
        laws,
        max_iters,
        node_cap,
        impure_fns,
        top_shadow,
        mod_exps,
        require_lean_cert,
        bmap,
        allow_par,
        aliases
      );
      return xao_opt_program_seq_loop_m_a(
        al_tail(forms),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        top_shadow,
        mod_exps,
        require_lean_cert,
        bmap,
        allow_par,
        aliases,
        al_cons(nf, acc),
        al_if(al_is_null(fcrecs), [&]() { return crecs; }, [&]() { return xao_rev_append(fcrecs, crecs); }),
        al_fx_add(dcnt, dd),
        al_fx_add(rcnt, dr),
        al_fx_add(vcnt, dv)
      );
    }
  }
}

/// Sequential program loop returning (values opt-forms (vec dcnt rcnt vcnt) cert-recs)
[[nodiscard]] AlVal xao_opt_program_seq_loop_m(auto forms, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto top_shadow, auto mod_exps, auto require_lean_cert, auto bmap, auto allow_par, auto acc, auto crecs, auto dcnt, auto rcnt, auto vcnt) {
  return xao_opt_program_seq_loop_m_a(
    forms,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    top_shadow,
    mod_exps,
    require_lean_cert,
    bmap,
    allow_par,
    nullptr,
    acc,
    crecs,
    dcnt,
    rcnt,
    vcnt
  );
}

/// Sequential whole-program optimization driver collecting in-file module exports and type declarations first.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xao_opt_program_seq_loop(auto forms, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto top_shadow, auto require_lean_cert, auto bmap, auto allow_par, auto acc, auto crecs, auto dcnt, auto rcnt, auto vcnt) {
  const auto ar = xao_collect_and_validate_aliases_with(forms, AlMap{}, AlMap{});
  if (al_is_null(al_at_c<0>(ar))) {
    return std::make_tuple(forms, std::vector<AlVal>{xao_count_defuns(forms, int64_t{0}), int64_t{0}, int64_t{0}}, nullptr);
  } else {
    return xao_opt_program_seq_loop_m_a(
      forms,
      xao_ensure_law_index(laws),
      max_iters,
      node_cap,
      impure_fns,
      top_shadow,
      xao_collect_mod_exports(al_narrow<std::vector<AlVal>>(forms), AlMap{}),
      require_lean_cert,
      bmap,
      allow_par,
      xao_pack_tdecls(
        al_at_c<1>(ar),
        al_at_c<2>(ar),
        xao_collect_taint_decls_al(
          al_narrow<std::vector<AlVal>>(forms),
          AlMap{},
          al_at_c<1>(ar)
        )
      ),
      acc,
      crecs,
      dcnt,
      rcnt,
      vcnt
    );
  }
}

/// Pre-tag each top-level form with its effective shadow map across sequential (import ...) forms
[[nodiscard]] AlVal xao_pair_forms_with_shadow(auto forms, auto shadow, auto mod_exps, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_eq(al_head(f), al_sym("import"))) {
      const auto nshadow = xao_apply_import_shadow(
        f,
        al_narrow<XaoModExports>(mod_exps),
        al_narrow<XaoShadowSet>(shadow)
      );
      return xao_pair_forms_with_shadow(
        al_tail(forms),
        nshadow,
        mod_exps,
        al_cons(al_cons(shadow, f), acc)
      );
    } else {
      return xao_pair_forms_with_shadow(
        al_tail(forms),
        shadow,
        mod_exps,
        al_cons(al_cons(shadow, f), acc)
      );
    }
  }
}

/// Optimize a chunk of shadow-tagged top-level forms sequentially under `aliases` and accumulate counts and proof records.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xao_opt_pforms_seq_loop_a(auto pforms, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto mod_exps, auto require_lean_cert, auto bmap, auto aliases, auto acc, auto crecs, auto dcnt, auto rcnt, auto vcnt) {
  if (al_is_null(pforms)) {
    return std::make_tuple(al_reverse(acc), std::vector<AlVal>{dcnt, rcnt, vcnt}, al_reverse(crecs));
  } else {
    const auto pf = al_head(pforms);
    const auto fshadow = al_head(pf);
    const auto f = al_tail(pf);
    const auto [nf, dd, dr, dv, fcrecs] = xao_opt_one_top_form_a(
      f,
      laws,
      max_iters,
      node_cap,
      impure_fns,
      fshadow,
      mod_exps,
      require_lean_cert,
      bmap,
      nullptr,
      aliases
    );
    return xao_opt_pforms_seq_loop_a(
      al_tail(pforms),
      laws,
      max_iters,
      node_cap,
      impure_fns,
      mod_exps,
      require_lean_cert,
      bmap,
      aliases,
      al_cons(nf, acc),
      al_if(al_is_null(fcrecs), [&]() { return crecs; }, [&]() { return xao_rev_append(fcrecs, crecs); }),
      al_fx_add(dcnt, dd),
      al_fx_add(rcnt, dr),
      al_fx_add(vcnt, dv)
    );
  }
}

/// Worker entrypoint optimizing one AST-weighted chunk of top-level forms under `aliases` for pmap-vec parallel execution.
[[nodiscard]] AlVal xao_opt_program_chunk_a(auto pforms, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto mod_exps, auto require_lean_cert, auto bmap, auto aliases) {
  const auto [oforms, cnts, crecs] = xao_opt_pforms_seq_loop_a(
    pforms,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    mod_exps,
    require_lean_cert,
    bmap,
    aliases,
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    int64_t{0}
  );
  return std::vector<AlVal>{oforms, cnts, crecs};
}

/// Worker entrypoint optimizing one AST-weighted chunk of top-level forms without pre-collected aliases.
[[nodiscard]] AlVal xao_opt_program_chunk(auto pforms, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto mod_exps, auto require_lean_cert, auto bmap) {
  return xao_opt_program_chunk_a(
    pforms,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    mod_exps,
    require_lean_cert,
    bmap,
    nullptr
  );
}

/// AST-weighted 4-chunk deterministic splitter for balanced 4-core pmap-vec dispatch
/// Estimate optimization work weight for a top-level form using its AST size (defuns, modules and impls weighted, others 1).
[[nodiscard]] int64_t xao_form_opt_weight(auto f) {
  if (al_is_pair(f) &&
    (al_truthy(xao_defun_head_p(al_head(f))) ||
      al_eq(al_head(f), al_sym("module")) ||
      al_eq(al_head(f), al_sym("impl")))) {
    return al_fx_add(xao_ast_size(f), int64_t{1});
  } else {
    return int64_t{1};
  }
}

/// Annotate each item with its integer optimization weight using a checked weight function and sum the total weight.
template <typename A = AlVal>
[[nodiscard]] std::tuple<int64_t, std::vector<std::pair<int64_t, A>>> xao_weigh_items_loop(std::vector<A> items, std::type_identity_t<std::function<int64_t(A)>> weight_fn, int64_t tot, std::vector<std::pair<int64_t, A>> acc) {
  if (al_list_empty(items)) {
    return std::make_tuple(tot, al_reverse(acc));
  } else {
    const auto it = al_head(items);
    const auto w = weight_fn(it);
    return xao_weigh_items_loop(
      al_tail(items),
      weight_fn,
      al_fx_add(tot, w),
      al_cons(al_cons(w, it), acc)
    );
  }
}

/// Strip weight prefixes from a list of weighted items.
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] std::vector<B> xao_unwrap_wforms_loop(std::vector<std::pair<A, B>> wforms, std::vector<B> acc) {
  if (al_list_empty(wforms)) {
    return al_reverse(acc);
  } else {
    return xao_unwrap_wforms_loop(al_tail(wforms), al_cons(al_tail(al_head(wforms)), acc));
  }
}

/// Greedily slice a prefix of weighted items closest to a target weight budget.
template <typename A = AlVal>
[[nodiscard]] std::tuple<std::vector<A>, std::vector<std::pair<int64_t, A>>, int64_t> xao_take_weight_chunk(std::vector<std::pair<int64_t, A>> wforms, int64_t target, int64_t cur_w, std::vector<A> acc) {
  if (al_list_empty(wforms)) {
    return std::make_tuple(al_reverse(acc), {}, cur_w);
  } else {
    const auto item = al_head(wforms);
    const auto w = al_head(item);
    const auto f = al_tail(item);
    const auto nw = al_fx_add(cur_w, w);
    if ((!al_list_empty(acc)) &&
      (nw > target) &&
      (al_fx_sub(nw, target) > al_fx_sub(target, cur_w))) {
      return std::make_tuple(al_reverse(acc), wforms, cur_w);
    } else {
      return xao_take_weight_chunk(al_tail(wforms), target, nw, al_cons(f, acc));
    }
  }
}

/// Partition items into 4 weight-balanced deterministic chunks using a checked weight function.
template <typename A = AlVal>
[[nodiscard]] std::vector<std::vector<A>> xao_split_4_chunks_by(std::vector<A> items, std::type_identity_t<std::function<int64_t(A)>> weight_fn) {
  const auto [tot, wforms0] = xao_weigh_items_loop(items, weight_fn, int64_t{0}, {});
  const auto t0 = al_div(tot, int64_t{4});
  const auto [ch0, rem1, w0] = xao_take_weight_chunk(wforms0, t0, int64_t{0}, {});
  const auto remw1 = al_fx_sub(tot, w0);
  const auto t1 = al_div(remw1, int64_t{3});
  const auto [ch1, rem2, w1] = xao_take_weight_chunk(rem1, t1, int64_t{0}, {});
  const auto remw2 = al_fx_sub(remw1, w1);
  const auto t2 = al_div(remw2, int64_t{2});
  const auto [ch2, rem3, _w2] = xao_take_weight_chunk(rem2, t2, int64_t{0}, {});
  const auto ch3 = xao_unwrap_wforms_loop(rem3, {});
  return std::vector<std::vector<A>>{ch0, ch1, ch2, ch3};
}

/// Partition shadow-tagged top-level forms into 4 AST-balanced deterministic chunks for 4-core pmap-vec optimization.
[[nodiscard]] std::vector<AlVal> xao_split_4_chunks(std::vector<std::pair<XaoShadowSet, AlVal>> pforms) {
  const std::vector<AlVal> result = xao_split_4_chunks_by(
  pforms,
  [=](auto pf) -> AlVal {
    return xao_form_opt_weight(al_tail(pf));
  }
);
  al_assert((!al_list_empty(al_list(pair(xao_shadow_set, any)))), "ensures");
  return result;
}

/// Run a checked worker function across a vector of work chunks in parallel via pmap-vec.
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] std::vector<B> xao_pmap_chunks(std::type_identity_t<std::function<B(A)>> worker, std::vector<A> chunks) {
  return al_pmap(worker, chunks);
}

/// Reassemble optimized forms, rewrite/verification counts, and Lean cert records from 4 parallel chunks in exact order.
[[nodiscard]] std::tuple<std::vector<AlVal>, std::vector<AlVal>, std::vector<std::vector<AlVal>>> xao_merge_chunk_results(std::vector<std::vector<AlVal>> res) {
  const auto r0 = al_at_c<0>(res);
  const auto r1 = al_at_c<1>(res);
  const auto r2 = al_at_c<2>(res);
  const auto r3 = al_at_c<3>(res);
  const auto c0 = al_at_c<1>(r0);
  const auto c1 = al_at_c<1>(r1);
  const auto c2 = al_at_c<1>(r2);
  const auto c3 = al_at_c<1>(r3);
  const auto dcnt = al_fx_add(al_fx_add(al_at_c<0>(c0), al_at_c<0>(c1)), al_fx_add(al_at_c<0>(c2), al_at_c<0>(c3)));
  const auto rcnt = al_fx_add(al_fx_add(al_at_c<1>(c0), al_at_c<1>(c1)), al_fx_add(al_at_c<1>(c2), al_at_c<1>(c3)));
  const auto vcnt = al_fx_add(al_fx_add(al_at_c<2>(c0), al_at_c<2>(c1)), al_fx_add(al_at_c<2>(c2), al_at_c<2>(c3)));
  const auto oforms = xao_append_fast(
    al_at_c<0>(r0),
    xao_append_fast(al_at_c<0>(r1), xao_append_fast(al_at_c<0>(r2), al_at_c<0>(r3)))
  );
  const auto crecs = xao_append_fast(
    al_at_c<2>(r0),
    xao_append_fast(al_at_c<2>(r1), xao_append_fast(al_at_c<2>(r2), al_at_c<2>(r3)))
  );
  return std::make_tuple(oforms, std::vector<AlVal>{dcnt, rcnt, vcnt}, crecs);
}

/// Detect whether a program contains any top-level `import` form so parallel chunking knows whether per-form import shadowing must be precomputed.
[[nodiscard]] bool xao_has_top_import_p(std::vector<AlVal> forms) {
  if (al_list_empty(forms)) {
    return false;
  } else if (al_is_pair(al_head(forms)) && al_eq(al_head(al_head(forms)), al_sym("import"))) {
    return true;
  } else {
    return xao_has_top_import_p(al_tail(forms));
  }
}

/// Optimize one chunk of top-level forms sharing a uniform `top-shadow` map and `aliases`.
[[nodiscard]] std::vector<AlVal> xao_opt_forms_chunk_uniform_a(std::vector<AlVal> forms, auto laws, int64_t max_iters, int64_t node_cap, auto impure_fns, XaoShadowSet top_shadow, XaoModExports mod_exps, bool require_lean_cert, XaoSymSet bmap, auto aliases) {
  const auto [oforms, cnts, crecs] = xao_opt_program_seq_loop_m_a(
    forms,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    top_shadow,
    mod_exps,
    require_lean_cert,
    bmap,
    nullptr,
    aliases,
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    int64_t{0}
  );
  return std::vector<AlVal>{oforms, cnts, crecs};
}

/// Optimize one chunk of top-level forms sharing a uniform `top-shadow` map without pre-collected aliases.
[[nodiscard]] std::vector<AlVal> xao_opt_forms_chunk_uniform(std::vector<AlVal> forms, auto laws, int64_t max_iters, int64_t node_cap, auto impure_fns, XaoShadowSet top_shadow, XaoModExports mod_exps, bool require_lean_cert, XaoSymSet bmap) {
  return xao_opt_forms_chunk_uniform_a(
    forms,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    top_shadow,
    mod_exps,
    require_lean_cert,
    bmap,
    nullptr
  );
}

/// Partition plain top-level forms into 4 weight-balanced chunks for parallel optimization via `pmap-vec`.
[[nodiscard]] std::vector<std::vector<AlVal>> xao_split_4_chunks_plain(std::vector<AlVal> forms) {
  return xao_split_4_chunks_by(forms, xao_form_opt_weight);
}

/// Whole-program optimizer with alias map `aliases`, returning (values opt-forms (vec dcnt rcnt vcnt) cert-recs).
[[nodiscard]] AlVal xao_opt_program_loop_ex_a(std::vector<AlVal> forms, auto laws, int64_t max_iters, int64_t node_cap, auto impure_fns, XaoShadowSet top_shadow, XaoModExports mod_exps, bool require_lean_cert, XaoSymSet bmap, bool allow_par, auto aliases) {
  if (al_is_null(allow_par) || (xao_proper_list_len(forms) < int64_t{8})) {
    return xao_opt_program_seq_loop_m_a(
      forms,
      laws,
      max_iters,
      node_cap,
      impure_fns,
      top_shadow,
      mod_exps,
      require_lean_cert,
      bmap,
      allow_par,
      aliases,
      nullptr,
      nullptr,
      int64_t{0},
      int64_t{0},
      int64_t{0}
    );
  } else if (xao_has_top_import_p(forms)) {
    [[maybe_unused]] const auto _x_th_1 = nullptr;
    [[maybe_unused]] const auto _x_th_2 = xao_pair_forms_with_shadow(forms, top_shadow, mod_exps, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xao_split_4_chunks(_x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xao_pmap_chunks(
      [=](auto ch) -> AlVal {
        return xao_opt_program_chunk_a(
          ch,
          laws,
          max_iters,
          node_cap,
          impure_fns,
          mod_exps,
          require_lean_cert,
          bmap,
          aliases
        );
      },
      _x_th_3
    );
    return xao_merge_chunk_results(_x_th_4);
  } else {
    [[maybe_unused]] const auto _x_th_1 = forms;
    [[maybe_unused]] const auto _x_th_2 = xao_split_4_chunks_plain(_x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xao_pmap_chunks(
      [=](auto ch) -> AlVal {
        return xao_opt_forms_chunk_uniform_a(
          al_narrow<std::vector<AlVal>>(ch),
          laws,
          max_iters,
          node_cap,
          impure_fns,
          top_shadow,
          mod_exps,
          require_lean_cert,
          bmap,
          aliases
        );
      },
      _x_th_2
    );
    return xao_merge_chunk_results(_x_th_3);
  }
}

/// Whole-program optimizer without pre-collected aliases, returning (values opt-forms (vec dcnt rcnt vcnt) cert-recs).
[[nodiscard]] AlVal xao_opt_program_loop_ex(std::vector<AlVal> forms, auto laws, int64_t max_iters, int64_t node_cap, auto impure_fns, XaoShadowSet top_shadow, XaoModExports mod_exps, bool require_lean_cert, XaoSymSet bmap, bool allow_par) {
  return xao_opt_program_loop_ex_a(
    forms,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    top_shadow,
    mod_exps,
    require_lean_cert,
    bmap,
    allow_par,
    nullptr
  );
}

/// Top-level program optimization loop with module-export and type-declaration resolution and parallel dispatch enabled.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xao_opt_program_loop(std::vector<AlVal> forms, auto laws, int64_t max_iters, int64_t node_cap, auto impure_fns, XaoShadowSet top_shadow, bool require_lean_cert, XaoSymSet bmap) {
  const auto ar = xao_collect_and_validate_aliases_with(forms, AlMap{}, AlMap{});
  if (al_is_null(al_at_c<0>(ar))) {
    return std::make_tuple(forms, std::vector<AlVal>{xao_count_defuns(forms, int64_t{0}), int64_t{0}, int64_t{0}}, nullptr);
  } else {
    return xao_opt_program_loop_ex_a(
      forms,
      laws,
      max_iters,
      node_cap,
      impure_fns,
      top_shadow,
      xao_collect_mod_exports(forms, AlMap{}),
      require_lean_cert,
      bmap,
      true,
      xao_pack_tdecls(
        al_at_c<1>(ar),
        al_at_c<2>(ar),
        xao_collect_taint_decls_al(forms, AlMap{}, al_at_c<1>(ar))
      )
    );
  }
}

/// Optimize a whole program under an initial `top-shadow`, `mod-exps`, and pre-resolved external `mod-tdecls` table.
/// Wave-T15: `litget` enables the literal-get law (callers pass nil under `--equiv-orig`; it never runs under
/// `require-lean-cert` either way).
// local
[[nodiscard]] AlVal xao_optimize_program_cert_with_shadow_ex_t(std::vector<AlVal> forms, auto laws, int64_t max_iters, int64_t node_cap, bool require_lean_cert, XaoShadowSet top_shadow, XaoModExports mod_exps, auto mod_tdecls) {
  return xao_optimize_program_cert_with_shadow_ex_tl(
    forms,
    laws,
    max_iters,
    node_cap,
    require_lean_cert,
    top_shadow,
    mod_exps,
    mod_tdecls,
    (!require_lean_cert)
  );
}

/// Optimize a whole program under an initial `top-shadow`, `mod-exps`, external `mod-tdecls` and the literal-get switch.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xao_optimize_program_cert_with_shadow_ex_tl(std::vector<AlVal> forms, auto laws, int64_t max_iters, int64_t node_cap, bool require_lean_cert, XaoShadowSet top_shadow, XaoModExports mod_exps, auto mod_tdecls, bool litget) {
  const auto orig_nodes = xao_prog_ast_size(forms);
  const auto ar = xao_collect_and_validate_aliases_with(
    forms,
    AlMap{},
    al_if(al_is_null(mod_tdecls), [&]() { return AlMap{}; }, [&]() { return mod_tdecls; })
  );
  if (al_is_null(al_at_c<0>(ar))) {
    return std::make_tuple(forms, std::vector<AlVal>{
      xao_count_defuns(forms, int64_t{0}),
      int64_t{0},
      int64_t{0},
      orig_nodes,
      orig_nodes,
      int64_t{0},
    }, nullptr);
  } else {
    const auto aliases = xao_pack_tdecls(
      al_at_c<1>(ar),
      al_at_c<2>(ar),
      xao_collect_taint_decls_al(forms, AlMap{}, al_at_c<1>(ar))
    );
    const auto impure_fns = xao_find_impure_defuns_with(forms, aliases);
    const auto law_idx = xao_ensure_law_index(laws);
    const auto bmap0 = xao_builtin_law_names_map();
    const auto bmap = al_if((litget && (!require_lean_cert)), [&]() { return al_put(bmap0, xao_t15_litget_flag(), true); }, [&]() { return bmap0; });
    const auto [oforms, cnts, crecs] = xao_opt_program_loop_ex_a(
      forms,
      law_idx,
      max_iters,
      node_cap,
      impure_fns,
      top_shadow,
      mod_exps,
      require_lean_cert,
      bmap,
      true,
      aliases
    );
    const auto rcnt = al_at_c<1>(cnts);
    const auto opt_nodes = al_if((rcnt == int64_t{0}), [&]() { return orig_nodes; }, [&]() { return xao_prog_ast_size(oforms); });
    return std::make_tuple(oforms, std::vector<AlVal>{
      al_at_c<0>(cnts),
      rcnt,
      al_mod(al_at_c<2>(cnts), int64_t{1000000}),
      orig_nodes,
      opt_nodes,
      al_div(al_at_c<2>(cnts), int64_t{1000000}),
    }, crecs);
  }
}

/// Optimize a whole program under an initial `top-shadow` map and return rewritten forms, node/rewrite statistics, and Lean certificate records.
[[nodiscard]] AlVal xao_optimize_program_cert_with_shadow_ex(std::vector<AlVal> forms, auto laws, int64_t max_iters, int64_t node_cap, bool require_lean_cert, XaoShadowSet top_shadow, XaoModExports mod_exps) {
  return xao_optimize_program_cert_with_shadow_ex_t(
    forms,
    laws,
    max_iters,
    node_cap,
    require_lean_cert,
    top_shadow,
    mod_exps,
    AlMap{}
  );
}

/// Optimize a whole program under a given `top-shadow` map while computing in-file module exports on demand.
[[nodiscard]] AlVal xao_optimize_program_cert_with_shadow(std::vector<AlVal> forms, auto laws, int64_t max_iters, int64_t node_cap, bool require_lean_cert, XaoShadowSet top_shadow) {
  return xao_optimize_program_cert_with_shadow_ex(
    forms,
    laws,
    max_iters,
    node_cap,
    require_lean_cert,
    top_shadow,
    xao_collect_mod_exports(forms, AlMap{})
  );
}

/// Run whole-program optimization with impurity/shadow analysis, decoding verified vs unverified-custom rewrite counts.
[[nodiscard]] AlVal xao_optimize_program_cert_ex(auto forms, auto laws, auto max_iters, auto node_cap, auto require_lean_cert) {
  return xao_optimize_program_cert_with_shadow(
    al_narrow<std::vector<AlVal>>(forms),
    laws,
    al_narrow<int64_t>(max_iters),
    al_narrow<int64_t>(node_cap),
    al_truthy(require_lean_cert),
    xao_collect_top_shadow(al_narrow<std::vector<AlVal>>(forms), AlMap{})
  );
}

/// Optimize a program while enforcing Lean 4 certificateability (reverting uncertifiable rewrites).
[[nodiscard]] AlVal xao_optimize_program_cert(auto forms, auto laws, auto max_iters, auto node_cap) {
  return xao_optimize_program_cert_ex(forms, laws, max_iters, node_cap, true);
}

/// Optimize a program without requiring Lean 4 certificate emission, returning forms and summary counts.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xao_optimize_program(auto forms, auto laws, auto max_iters, auto node_cap) {
  const auto [oforms, sv, _crecs] = xao_optimize_program_cert_ex(forms, laws, max_iters, node_cap, nullptr);
  return std::make_tuple(oforms, al_at_c<0>(sv), al_at_c<1>(sv), al_at_c<2>(sv), al_at_c<3>(sv), al_at_c<4>(sv));
}

