// [Alien pure view (cpp) | 91 fns, 0 structs | 0 effectful]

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
inline std::vector<int32_t> al_i32_vec_make(int64_t n, int64_t v) { return std::vector<int32_t>(static_cast<std::size_t>(n > 0 ? n : 0), static_cast<int32_t>(v)); }
inline std::vector<int64_t> al_i64_vec_make(int64_t n, int64_t v) { return std::vector<int64_t>(static_cast<std::size_t>(n > 0 ? n : 0), v); }
inline std::vector<double> al_f64_vec_make(int64_t n, double v) { return std::vector<double>(static_cast<std::size_t>(n > 0 ? n : 0), v); }
inline std::vector<float> al_f32_vec_make(int64_t n, double v) { return std::vector<float>(static_cast<std::size_t>(n > 0 ? n : 0), static_cast<float>(v)); }
inline std::vector<uint8_t> al_u8_vec_make(int64_t n, int64_t v) { return std::vector<uint8_t>(static_cast<std::size_t>(n > 0 ? n : 0), static_cast<uint8_t>(v)); }
inline std::vector<AlVal> al_vec_make(int64_t n, AlVal v) { return std::vector<AlVal>(static_cast<std::size_t>(n > 0 ? n : 0), std::move(v)); }
template <typename C, typename I, typename V> inline C al_vec_set(C c, const I& idx, const V& v) {
  if constexpr (requires { c.size(); c[std::size_t{0}]; typename C::value_type; }) {
    using E = typename C::value_type;
    const int64_t k = al_int(idx);
    if (k >= 0 && k < static_cast<int64_t>(c.size())) {
      if constexpr (std::is_integral_v<E> && !std::is_same_v<E, bool>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_int(v));
      else if constexpr (std::is_floating_point_v<E>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_f64(v));
      else c[static_cast<std::size_t>(k)] = static_cast<E>(v);
    }
  } else { (void)idx; (void)v; }
  return c;
}
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
}
template <typename K, typename C> inline AlVal al_assoc(const K&, const C&) { return nullptr; }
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
inline AlVal al_parse_lisp(const std::string&) { return {}; }

[[nodiscard]] AlVal xae_t21_parse_work(auto x, auto expr, bool signed_);
[[nodiscard]] bool xae_t21_chk_rec_field_loop(auto stk);
[[nodiscard]] AlVal xae_t21_roles_len_loop(auto stk, auto rem);
[[nodiscard]] bool xae_t21_pts_has_lin_p(auto pts);

/// Classifies a value into one of the six vector families (excluding raw structs and nan-maps), or nil.
// local
[[nodiscard]] std::optional<AlSym> xae_t21_vecx_fam(auto v) {
  if (al_truthy(xae_plain_vec_p(v))) {
    return al_sym("vec");
  } else if (al_is_vec(v)) {
    return al_sym("i64");
  } else if (al_is_vec(v)) {
    return al_sym("f64");
  } else if (al_is_vec(v)) {
    return al_sym("f32");
  } else if (al_is_vec(v)) {
    return al_sym("i32");
  } else if (al_is_vec(v)) {
    return al_sym("u8");
  } else {
    return std::nullopt;
  }
}

/// Returns the element count of a classified vector value.
// local
[[nodiscard]] int64_t xae_t21_vecx_len(AlSym fam, auto v) {
  const auto xar_case_k = fam;
  if (al_equal(xar_case_k, al_sym("vec"))) {
    return al_len(v);
  } else if (al_equal(xar_case_k, al_sym("i64"))) {
    return al_len(v);
  } else if (al_equal(xar_case_k, al_sym("f64"))) {
    return al_len(v);
  } else if (al_equal(xar_case_k, al_sym("f32"))) {
    return al_len(v);
  } else if (al_equal(xar_case_k, al_sym("i32"))) {
    return al_len(v);
  } else {
    return al_len(v);
  }
}

/// Returns the runtime maximum element count enforced for a vector family.
// local
[[nodiscard]] int64_t xae_t21_vecx_max(AlSym fam) {
  const auto xar_case_k = fam;
  if (al_equal(xar_case_k, al_sym("vec")) || al_equal(xar_case_k, al_sym("i64")) || al_equal(xar_case_k, al_sym("f64"))) {
    return int64_t{33554432};
  } else if (al_equal(xar_case_k, al_sym("f32")) || al_equal(xar_case_k, al_sym("i32"))) {
    return int64_t{134217724};
  } else {
    return int64_t{268435456};
  }
}

/// Tail-recursively copies `cnt` boxed vector slots from `src[s-off..]` into unique `dst[d-off..]`.
// local
// !unique: dst: !vec, -> !vec
[[nodiscard]] std::vector<AlVal> xae_t21_copy_vec(std::vector<AlVal> dst, std::vector<AlVal> src, int64_t s_off, int64_t d_off, int64_t cnt) {
  if (cnt <= int64_t{0}) {
    return dst;
  } else {
    return xae_t21_copy_vec(
      al_vec_set(dst, d_off, al_vec_ref(src, s_off)),
      src,
      al_fx_add(s_off, int64_t{1}),
      al_fx_add(d_off, int64_t{1}),
      al_fx_sub(cnt, int64_t{1})
    );
  }
}

/// Tail-recursively copies `cnt` i64-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
// local
// !unique: dst: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xae_t21_copy_i64(std::vector<int64_t> dst, std::vector<int64_t> src, int64_t s_off, int64_t d_off, int64_t cnt) {
  if (cnt <= int64_t{0}) {
    return dst;
  } else {
    return xae_t21_copy_i64(
      al_vec_set(dst, d_off, al_vec_ref(src, s_off)),
      src,
      al_fx_add(s_off, int64_t{1}),
      al_fx_add(d_off, int64_t{1}),
      al_fx_sub(cnt, int64_t{1})
    );
  }
}

/// Tail-recursively copies `cnt` f64-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
// local
// !unique: dst: !f64-vec, -> !f64-vec
[[nodiscard]] std::vector<double> xae_t21_copy_f64(std::vector<double> dst, std::vector<double> src, int64_t s_off, int64_t d_off, int64_t cnt) {
  if (cnt <= int64_t{0}) {
    return dst;
  } else {
    return xae_t21_copy_f64(
      al_vec_set(dst, d_off, al_vec_ref(src, s_off)),
      src,
      al_fx_add(s_off, int64_t{1}),
      al_fx_add(d_off, int64_t{1}),
      al_fx_sub(cnt, int64_t{1})
    );
  }
}

/// Tail-recursively copies `cnt` f32-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
// local
// !unique: dst: !f32-vec, -> !f32-vec
[[nodiscard]] std::vector<float> xae_t21_copy_f32(std::vector<float> dst, std::vector<float> src, int64_t s_off, int64_t d_off, int64_t cnt) {
  if (cnt <= int64_t{0}) {
    return dst;
  } else {
    return xae_t21_copy_f32(
      al_vec_set(dst, d_off, al_vec_ref(src, s_off)),
      src,
      al_fx_add(s_off, int64_t{1}),
      al_fx_add(d_off, int64_t{1}),
      al_fx_sub(cnt, int64_t{1})
    );
  }
}

/// Tail-recursively copies `cnt` i32-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
// local
// !unique: dst: !i32-vec, -> !i32-vec
[[nodiscard]] std::vector<int32_t> xae_t21_copy_i32(std::vector<int32_t> dst, std::vector<int32_t> src, int64_t s_off, int64_t d_off, int64_t cnt) {
  if (cnt <= int64_t{0}) {
    return dst;
  } else {
    return xae_t21_copy_i32(
      al_vec_set(dst, d_off, al_vec_ref(src, s_off)),
      src,
      al_fx_add(s_off, int64_t{1}),
      al_fx_add(d_off, int64_t{1}),
      al_fx_sub(cnt, int64_t{1})
    );
  }
}

/// Tail-recursively copies `cnt` u8-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
// local
// !unique: dst: !u8-vec, -> !u8-vec
[[nodiscard]] std::vector<uint8_t> xae_t21_copy_u8(std::vector<uint8_t> dst, std::vector<uint8_t> src, int64_t s_off, int64_t d_off, int64_t cnt) {
  if (cnt <= int64_t{0}) {
    return dst;
  } else {
    return xae_t21_copy_u8(
      al_vec_set(dst, d_off, al_vec_ref(src, s_off)),
      src,
      al_fx_add(s_off, int64_t{1}),
      al_fx_add(d_off, int64_t{1}),
      al_fx_sub(cnt, int64_t{1})
    );
  }
}

/// Allocates a fresh vector of `fam` containing `a[0..na)` followed by `b[0..nb)`.
// local
[[nodiscard]] AlVal xae_t21_append_fam(AlSym fam, auto a, auto b, int64_t na, int64_t nb) {
  const auto tot = al_fx_add(na, nb);
  const auto xar_case_k = fam;
  if (al_equal(xar_case_k, al_sym("vec"))) {
    return xae_t21_copy_vec(
      xae_t21_copy_vec(
        al_vec_make(tot, nullptr),
        al_narrow<std::vector<AlVal>>(a),
        int64_t{0},
        int64_t{0},
        na
      ),
      al_narrow<std::vector<AlVal>>(b),
      int64_t{0},
      na,
      nb
    );
  } else if (al_equal(xar_case_k, al_sym("i64"))) {
    return xae_t21_copy_i64(
      xae_t21_copy_i64(
        al_i64_vec_make(tot, int64_t{0}),
        al_narrow<std::vector<int64_t>>(a),
        int64_t{0},
        int64_t{0},
        na
      ),
      al_narrow<std::vector<int64_t>>(b),
      int64_t{0},
      na,
      nb
    );
  } else if (al_equal(xar_case_k, al_sym("f64"))) {
    return xae_t21_copy_f64(
      xae_t21_copy_f64(
        al_f64_vec_make(tot, 0.0),
        al_narrow<std::vector<double>>(a),
        int64_t{0},
        int64_t{0},
        na
      ),
      al_narrow<std::vector<double>>(b),
      int64_t{0},
      na,
      nb
    );
  } else if (al_equal(xar_case_k, al_sym("f32"))) {
    return xae_t21_copy_f32(
      xae_t21_copy_f32(
        al_f32_vec_make(tot, 0.0),
        al_narrow<std::vector<float>>(a),
        int64_t{0},
        int64_t{0},
        na
      ),
      al_narrow<std::vector<float>>(b),
      int64_t{0},
      na,
      nb
    );
  } else if (al_equal(xar_case_k, al_sym("i32"))) {
    return xae_t21_copy_i32(
      xae_t21_copy_i32(
        al_i32_vec_make(tot, int64_t{0}),
        al_narrow<std::vector<int32_t>>(a),
        int64_t{0},
        int64_t{0},
        na
      ),
      al_narrow<std::vector<int32_t>>(b),
      int64_t{0},
      na,
      nb
    );
  } else {
    return xae_t21_copy_u8(
      xae_t21_copy_u8(
        al_u8_vec_make(tot, int64_t{0}),
        al_narrow<std::vector<uint8_t>>(a),
        int64_t{0},
        int64_t{0},
        na
      ),
      al_narrow<std::vector<uint8_t>>(b),
      int64_t{0},
      na,
      nb
    );
  }
}

/// Allocates a fresh vector of `fam` containing `v[0..n)` followed by validated element `x`.
// local
[[nodiscard]] AlVal xae_t21_push_fam(AlSym fam, auto v, int64_t n, auto x) {
  const auto tot = al_fx_add(n, int64_t{1});
  const auto xar_case_k = fam;
  if (al_equal(xar_case_k, al_sym("vec"))) {
    return al_vec_set(xae_t21_copy_vec(
      al_vec_make(tot, nullptr),
      al_narrow<std::vector<AlVal>>(v),
      int64_t{0},
      int64_t{0},
      n
    ), n, x);
  } else if (al_equal(xar_case_k, al_sym("i64"))) {
    return al_vec_set(xae_t21_copy_i64(
      al_i64_vec_make(tot, int64_t{0}),
      al_narrow<std::vector<int64_t>>(v),
      int64_t{0},
      int64_t{0},
      n
    ), n, x);
  } else if (al_equal(xar_case_k, al_sym("f64"))) {
    return al_vec_set(xae_t21_copy_f64(
      al_f64_vec_make(tot, 0.0),
      al_narrow<std::vector<double>>(v),
      int64_t{0},
      int64_t{0},
      n
    ), n, x);
  } else if (al_equal(xar_case_k, al_sym("f32"))) {
    return al_vec_set(xae_t21_copy_f32(
      al_f32_vec_make(tot, 0.0),
      al_narrow<std::vector<float>>(v),
      int64_t{0},
      int64_t{0},
      n
    ), n, x);
  } else if (al_equal(xar_case_k, al_sym("i32"))) {
    return al_vec_set(xae_t21_copy_i32(
      al_i32_vec_make(tot, int64_t{0}),
      al_narrow<std::vector<int32_t>>(v),
      int64_t{0},
      int64_t{0},
      n
    ), n, x);
  } else {
    return al_vec_set(xae_t21_copy_u8(
      al_u8_vec_make(tot, int64_t{0}),
      al_narrow<std::vector<uint8_t>>(v),
      int64_t{0},
      int64_t{0},
      n
    ), n, x);
  }
}

/// Allocates a fresh vector of `fam` containing `v[lo..lo+cnt)`.
// local
[[nodiscard]] AlVal xae_t21_sub_fam(AlSym fam, auto v, int64_t lo, int64_t cnt) {
  const auto xar_case_k = fam;
  if (al_equal(xar_case_k, al_sym("vec"))) {
    return xae_t21_copy_vec(
      al_vec_make(cnt, nullptr),
      al_narrow<std::vector<AlVal>>(v),
      lo,
      int64_t{0},
      cnt
    );
  } else if (al_equal(xar_case_k, al_sym("i64"))) {
    return xae_t21_copy_i64(
      al_i64_vec_make(cnt, int64_t{0}),
      al_narrow<std::vector<int64_t>>(v),
      lo,
      int64_t{0},
      cnt
    );
  } else if (al_equal(xar_case_k, al_sym("f64"))) {
    return xae_t21_copy_f64(
      al_f64_vec_make(cnt, 0.0),
      al_narrow<std::vector<double>>(v),
      lo,
      int64_t{0},
      cnt
    );
  } else if (al_equal(xar_case_k, al_sym("f32"))) {
    return xae_t21_copy_f32(
      al_f32_vec_make(cnt, 0.0),
      al_narrow<std::vector<float>>(v),
      lo,
      int64_t{0},
      cnt
    );
  } else if (al_equal(xar_case_k, al_sym("i32"))) {
    return xae_t21_copy_i32(
      al_i32_vec_make(cnt, int64_t{0}),
      al_narrow<std::vector<int32_t>>(v),
      lo,
      int64_t{0},
      cnt
    );
  } else {
    return xae_t21_copy_u8(
      al_u8_vec_make(cnt, int64_t{0}),
      al_narrow<std::vector<uint8_t>>(v),
      lo,
      int64_t{0},
      cnt
    );
  }
}

/// Validates an element for `vec-push` with exact compiled `<k>-set` error wording and signed 64-bit i64 lanes.
// local
[[nodiscard]] AlVal xae_t21_chk_elem(AlSym fam, auto x) {
  const auto xar_case_k = fam;
  if (al_equal(xar_case_k, al_sym("vec"))) {
    return x;
  } else if (al_equal(xar_case_k, al_sym("i64"))) {
    if (al_truthy(xae_fix64p(x))) {
      return x;
    } else {
      return xae_raise("Expected integer");
    }
  } else if (al_equal(xar_case_k, al_sym("f64"))) {
    if (al_is_f64(x) || al_is_int(x)) {
      return x;
    } else {
      return xae_raise(al_cat("expected an f64 value, got ", xae_type_name(x)));
    }
  } else if (al_equal(xar_case_k, al_sym("f32"))) {
    if (al_is_f64(x) || al_is_int(x)) {
      return x;
    } else {
      return xae_raise("Expected integer");
    }
  } else if (al_equal(xar_case_k, al_sym("i32"))) {
    if ((!al_is_int(x)) || al_is_f64(x)) {
      return xae_raise("Expected integer");
    } else if ((x < int64_t{-2147483648}) || (x > int64_t{2147483647})) {
      return xae_raise("i32 element out of range (expected -2147483648..2147483647)");
    } else {
      return x;
    }
  } else {
    if ((!al_is_int(x)) || al_is_f64(x)) {
      return xae_raise("Expected integer");
    } else if ((x < int64_t{0}) || (x > int64_t{255})) {
      return xae_raise("u8 element out of range (expected 0..255)");
    } else {
      return x;
    }
  }
}

/// Requires a 61-bit fixnum index for slicing forms, raising Runtime type error (precedence level 2) otherwise.
// local
[[nodiscard]] int64_t xae_t21_req_fx(auto v) {
  if (al_is_int(v) && (!al_is_f64(v)) && al_truthy(xae_fix61p(v))) {
    return al_narrow<int64_t>(v);
  } else {
    return xae_raise("Runtime type error");
  }
}

/// Builtin handler for `vec-append`: checks arg0 kind, arg1 matching family, and family size cap before copying.
// local
[[nodiscard]] AlVal xae_b_vec_append(auto args) {
  (void)(xae_arity2(args, "vec-append"));
  const auto a = al_head(args);
  const auto b = al_head(al_tail(args));
  const auto fa = xae_t21_vecx_fam(a);
  if (al_is_null(fa)) {
    return xae_raise("Runtime type error");
  } else {
    const auto fb = xae_t21_vecx_fam(b);
    if (!(al_eq(fa, fb))) {
      return xae_raise("Runtime type error");
    } else {
      const auto na = xae_t21_vecx_len((*fa), a);
      const auto nb = xae_t21_vecx_len((*fa), b);
      if ((na + nb) > xae_t21_vecx_max((*fa))) {
        return xae_raise("Index out of bounds");
      } else {
        return xae_t21_append_fam((*fa), a, b, na, nb);
      }
    }
  }
}

/// Builtin handler for `vec-push`: checks arg0 kind, element conversion, and family size cap before copying.
// local
[[nodiscard]] AlVal xae_b_vec_push(auto args) {
  (void)(xae_arity2(args, "vec-push"));
  const auto v = al_head(args);
  const auto fam = xae_t21_vecx_fam(v);
  if (al_is_null(fam)) {
    return xae_raise("Runtime type error");
  } else {
    const auto x = xae_t21_chk_elem((*fam), al_head(al_tail(args)));
    const auto n = xae_t21_vecx_len((*fam), v);
    if ((n + int64_t{1}) > xae_t21_vecx_max((*fam))) {
      return xae_raise("Index out of bounds");
    } else {
      return xae_t21_push_fam((*fam), v, n, x);
    }
  }
}

/// Builtin handler for `vec-sub`: checks arg0 kind, fixnum lo/hi, and 0 <= lo <= hi <= len before copying.
// local
[[nodiscard]] AlVal xae_b_vec_sub(auto args) {
  (void)(xae_arity3(args, "vec-sub"));
  const auto v = al_head(args);
  const auto fam = xae_t21_vecx_fam(v);
  if (al_is_null(fam)) {
    return xae_raise("Runtime type error");
  } else {
    const auto lo = xae_t21_req_fx(al_head(al_tail(args)));
    const auto hi = xae_t21_req_fx(al_nth(int64_t{2}, args));
    const auto n = xae_t21_vecx_len((*fam), v);
    if ((lo < int64_t{0}) || (hi < lo) || (hi > n)) {
      return xae_raise("Index out of bounds");
    } else {
      return xae_t21_sub_fam((*fam), v, lo, al_fx_sub(hi, lo));
    }
  }
}

/// Builtin handler for `vec-take` and `vec-drop`: checks arg0 kind, fixnum k, and 0 <= k <= len before slicing.
// local
[[nodiscard]] AlVal xae_b_vec_take_drop(bool is_take, std::string bname, auto args) {
  (void)(xae_arity2(args, bname));
  const auto v = al_head(args);
  const auto fam = xae_t21_vecx_fam(v);
  if (al_is_null(fam)) {
    return xae_raise("Runtime type error");
  } else {
    const auto k = xae_t21_req_fx(al_head(al_tail(args)));
    const auto n = xae_t21_vecx_len((*fam), v);
    if ((k < int64_t{0}) || (k > n)) {
      return xae_raise("Index out of bounds");
    } else {
      return xae_t21_sub_fam(
        (*fam),
        v,
        al_if(is_take, [&]() { return int64_t{0}; }, [&]() { return k; }),
        al_if(is_take, [&]() { return k; }, [&]() { return al_fx_sub(n, k); })
      );
    }
  }
}

/// Builtin handler for `vec-tail`: checks arg0 kind and 1 <= len before returning slice [1, len).
// local
[[nodiscard]] AlVal xae_b_vec_tail(auto args) {
  const auto v = xae_arity1(args, "vec-tail");
  const auto fam = xae_t21_vecx_fam(v);
  if (al_is_null(fam)) {
    return xae_raise("Runtime type error");
  } else {
    const auto n = xae_t21_vecx_len((*fam), v);
    if (n < int64_t{1}) {
      return xae_raise("Index out of bounds");
    } else {
      return xae_t21_sub_fam((*fam), v, int64_t{1}, al_fx_sub(n, int64_t{1}));
    }
  }
}

/// Registers the six Wave-T21 Pillar C vector builtins in the global evaluator binding map.
[[nodiscard]] XaeSymMap xae_t21_reg_builtins(XaeSymMap m) {
  return xae_reg_builtins(
    m,
    sexp(
      al_sym("vec-append"),
      al_sym("vec-push"),
      al_sym("vec-sub"),
      al_sym("vec-take"),
      al_sym("vec-drop"),
      al_sym("vec-tail")
    )
  );
}

/// Dispatches the six Wave-T21 Pillar C vector builtins from `xae-dispatch-pure-tail`.
[[nodiscard]] AlVal xae_t21_dispatch(auto bname, auto arg_vals, [[maybe_unused]] auto genv) {
  const auto xar_case_k = bname;
  if (al_equal(xar_case_k, al_sym("vec-append"))) {
    return xae_b_vec_append(arg_vals);
  } else if (al_equal(xar_case_k, al_sym("vec-push"))) {
    return xae_b_vec_push(arg_vals);
  } else if (al_equal(xar_case_k, al_sym("vec-sub"))) {
    return xae_b_vec_sub(arg_vals);
  } else if (al_equal(xar_case_k, al_sym("vec-take"))) {
    return xae_b_vec_take_drop(true, "vec-take", arg_vals);
  } else if (al_equal(xar_case_k, al_sym("vec-drop"))) {
    return xae_b_vec_take_drop(false, "vec-drop", arg_vals);
  } else {
    return xae_b_vec_tail(arg_vals);
  }
}

/// Recognizes a canonical compound linear length slot `("lin" c0 ((v1 . c1) ...))`.
[[nodiscard]] bool xae_t21_vlin_p(auto x) {
  return (al_is_pair(x) && al_equal(al_head(x), "lin"));
}

/// Recognizes a reader/normalizer float literal (`4.0` or `(quote 4.0)` after `xae-norm-f64-lits`).
[[nodiscard]] bool xae_t21_f64_lit_p(auto x) {
  return (al_is_f64(x) ||
    (al_is_pair(x) &&
      al_eq(al_head(x), al_sym("quote")) &&
      al_is_pair(al_tail(x)) &&
      al_is_null(al_tail(al_tail(x))) &&
      al_is_f64(al_head(al_tail(x)))));
}

/// Tests whether `x` is an integer literal (fixnum or BigInt, not float).
// local
[[nodiscard]] bool xae_t21_int_lit_p(auto x) {
  return (al_is_int(x) && (!al_is_f64(x)));
}

/// Checks whether integer `x` lies within the signed bound `[-lim, lim]`.
// local
[[nodiscard]] bool xae_t21_in_bound_p(auto x, int64_t lim) {
  return (xae_t21_int_lit_p(x) && (x >= (int64_t{0} - lim)) && (x <= lim));
}

/// Compares two strings lexicographically by byte value, returning -1, 0, or 1.
// local
[[nodiscard]] int64_t xae_t21_str_cmp_loop(std::string a, std::string b, int64_t i, int64_t na, int64_t nb) {
  if ((i >= na) && (i >= nb)) {
    return int64_t{0};
  } else if (i >= na) {
    return int64_t{-1};
  } else if (i >= nb) {
    return int64_t{1};
  } else {
    const auto ca = al_at(a, i);
    const auto cb = al_at(b, i);
    if (ca < cb) {
      return int64_t{-1};
    } else if (ca > cb) {
      return int64_t{1};
    } else {
      return xae_t21_str_cmp_loop(a, b, al_fx_add(i, int64_t{1}), na, nb);
    }
  }
}

/// Lexicographic string comparator for sorting canonical linear length variables by lowercase name.
// local
[[nodiscard]] int64_t xae_t21_str_cmp(std::string a, std::string b) {
  return xae_t21_str_cmp_loop(a, b, int64_t{0}, al_len(a), al_len(b));
}

/// Expands a canonical slot (integer, variable string, or `("lin" c ts)`) into `(c ts)`.
// local
[[nodiscard]] AlVal xae_t21_parts(auto x) {
  if (xae_t21_vlin_p(x)) {
    return al_tail(x);
  } else if (xae_t21_int_lit_p(x)) {
    return al_list(x, nullptr);
  } else if (al_is_str(x)) {
    return al_list(int64_t{0}, al_list(al_cons(x, int64_t{1})));
  } else {
    return nullptr;
  }
}

/// Inserts signed term `(v . c)` into sorted alist `ts`, merging equal keys and dropping zero terms.
// local
[[nodiscard]] AlVal xae_t21_insert(std::string v, int64_t c, auto ts, auto acc) {
  if (c == int64_t{0}) {
    return al_cons(true, al_append(al_reverse(acc), ts));
  } else if (al_is_null(ts)) {
    return al_cons(true, al_reverse(al_cons(al_cons(v, c), acc)));
  } else {
    const auto e = al_head(ts);
    const auto cmp = xae_t21_str_cmp(v, al_head(e));
    if (cmp < int64_t{0}) {
      return al_cons(true, al_append(al_reverse(al_cons(al_cons(v, c), acc)), ts));
    } else if (cmp > int64_t{0}) {
      return xae_t21_insert(v, c, al_tail(ts), al_cons(e, acc));
    } else {
      const auto n = (c + al_tail(e));
      if (!(xae_t21_in_bound_p(n, int64_t{1073741824}))) {
        return nullptr;
      } else if (n == int64_t{0}) {
        return al_cons(true, al_append(al_reverse(acc), al_tail(ts)));
      } else {
        return al_cons(true, al_append(al_reverse(al_cons(al_cons(v, n), acc)), al_tail(ts)));
      }
    }
  }
}

/// Merges all `(v . c)` terms in `xs` into sorted alist `ts`, returning nil on intermediate overflow.
// local
[[nodiscard]] AlVal xae_t21_insert_all(auto xs, auto ts) {
  if (al_is_null(xs)) {
    return al_cons(true, ts);
  } else {
    const auto it = al_head(xs);
    const auto c = al_tail(it);
    const auto r = al_if(xae_t21_in_bound_p(c, int64_t{1073741824}), [&]() { return xae_t21_insert(al_head(it), c, ts, nullptr); }, [&]() { return nullptr; });
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xae_t21_insert_all(al_tail(xs), al_tail(r));
    }
  }
}

/// Checks that every term coefficient in `ts` stays within `[-lim, lim]`.
// local
[[nodiscard]] bool xae_t21_coeffs_in_bound_p(auto ts, int64_t lim) {
  if (al_is_null(ts)) {
    return true;
  } else if (xae_t21_in_bound_p(al_tail(al_head(ts)), lim)) {
    return xae_t21_coeffs_in_bound_p(al_tail(ts), lim);
  } else {
    return false;
  }
}

/// Collapses a canonical `(c ts)` pair to an integer or atomic variable string when possible.
// local
[[nodiscard]] AlVal xae_t21_collapse(auto c, auto ts) {
  if (al_is_null(ts)) {
    return c;
  } else if ((c == int64_t{0}) && al_is_null(al_tail(ts)) && (al_tail(al_head(ts)) == int64_t{1})) {
    return al_head(al_head(ts));
  } else {
    return al_list("lin", c, ts);
  }
}

/// Scales every coefficient in work term list `ts` by `k` under the 2^30 intermediate limit.
// local
[[nodiscard]] AlVal xae_t21_scale_terms(auto ts, auto k, auto acc) {
  if (al_is_null(ts)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto n = (k * al_tail(al_head(ts)));
    if (xae_t21_in_bound_p(n, int64_t{1073741824})) {
      return xae_t21_scale_terms(
        al_tail(ts),
        k,
        al_if((n == int64_t{0}), [&]() { return acc; }, [&]() { return al_cons(al_cons(al_head(al_head(ts)), n), acc); })
      );
    } else {
      return nullptr;
    }
  }
}

/// Adds two bounded work forms `(c ts)` under the 2^30 intermediate limit and 16-term cap.
// local
[[nodiscard]] AlVal xae_t21_work_add(auto a, auto b) {
  if (al_truthy(a) && al_truthy(b)) {
    const auto c = (al_head(a) + al_head(b));
    const auto r = xae_t21_insert_all(al_head(al_tail(b)), al_head(al_tail(a)));
    if (al_truthy(r) &&
      xae_t21_in_bound_p(c, int64_t{1073741824}) &&
      (xae_proper_list_len_loop(al_tail(r), int64_t{0}) <= int64_t{16})) {
      return al_list(c, al_tail(r));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Scales a bounded work form `(c ts)` by `k` under the 2^30 intermediate limit.
// local
[[nodiscard]] AlVal xae_t21_work_scale(auto a, auto k) {
  if (al_truthy(a) && xae_t21_in_bound_p(k, int64_t{1073741824})) {
    const auto c = (al_head(a) * k);
    const auto r = xae_t21_scale_terms(al_head(al_tail(a)), k, nullptr);
    if (al_truthy(r) && xae_t21_in_bound_p(c, int64_t{1073741824})) {
      return al_list(c, al_tail(r));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Finalizes a work form into a canonical slot only when constant and coefficients lie within [-1048576, 1048576].
// local
[[nodiscard]] AlVal xae_t21_work_slot(auto w) {
  if (al_truthy(w) &&
    xae_t21_in_bound_p(al_head(w), int64_t{1048576}) &&
    xae_t21_coeffs_in_bound_p(al_head(al_tail(w)), int64_t{1048576})) {
    return xae_t21_collapse(al_head(w), al_head(al_tail(w)));
  } else {
    return nullptr;
  }
}

/// Raises C7 when a declared length expression exceeds parse, variable, or canonicalization budgets.
// local
[[nodiscard]] AlVal xae_t21_budget_error(auto expr) {
  return xae_raise(al_cat("Type error: length ", xae_format_sexp(expr), " exceeds the length budget"));
}

/// Raises C1 when a declared length literal or folded constant is negative.
// local
[[nodiscard]] AlVal xae_t21_negative_error(auto n) {
  return xae_raise(al_cat("Type error: length ", al_str(n), " is negative"));
}

/// Pushes operand nodes onto the bounded parser scan worklist with incremented depth.
// local
[[nodiscard]] AlVal xae_t21_push_nodes(auto xs, int64_t depth, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xae_t21_push_nodes(al_tail(xs), depth, al_cons(al_cons(al_head(xs), depth), acc));
  }
}

/// Scans a length expression for the 32-node, depth-8, and 8-distinct-variable budgets, collecting all source names.
// local
[[nodiscard]] AlVal xae_t21_scan(auto pending, int64_t count, auto names, auto expr, bool signed_) {
  if (al_is_null(pending)) {
    const auto ks = al_map_keys(names);
    if (xae_proper_list_len_loop(ks, int64_t{0}) > int64_t{8}) {
      return xae_t21_budget_error(expr);
    } else {
      return ks;
    }
  } else if ((count >= int64_t{32}) || (al_tail(al_head(pending)) > int64_t{8})) {
    return xae_t21_budget_error(expr);
  } else {
    const auto node = al_head(al_head(pending));
    const auto depth = al_tail(al_head(pending));
    const auto rem = al_tail(pending);
    const auto nm = al_if(al_truthy(xae_t12_len_sym_p(node)), [&]() { return al_string_downcase(al_str(node)); }, [&]() { return nullptr; });
    if (xae_t21_f64_lit_p(node)) {
      return xae_t21_budget_error(expr);
    } else if (al_is_pair(node) && al_truthy(xae_case_proper_p(node))) {
      return xae_t21_scan(
        xae_t21_push_nodes(al_tail(node), al_fx_add(depth, int64_t{1}), rem),
        al_fx_add(count, int64_t{1}),
        names,
        expr,
        signed_
      );
    } else if (xae_t21_int_lit_p(node) && (!signed_) && (node < int64_t{0})) {
      return xae_t21_negative_error(node);
    } else {
      return xae_t21_scan(
        rem,
        al_fx_add(count, int64_t{1}),
        al_if(al_is_null(nm), [&]() { return names; }, [&]() { return al_put(names, nm, true); }),
        expr,
        signed_
      );
    }
  }
}

/// Reduces a variadic `+` sum of length subexpressions into a bounded work form.
// local
[[nodiscard]] AlVal xae_t21_parse_sum(auto xs, auto w, auto expr, bool signed_) {
  if (al_is_null(xs) || al_is_null(w)) {
    return w;
  } else {
    return xae_t21_parse_sum(
      al_tail(xs),
      xae_t21_work_add(w, xae_t21_parse_work(al_head(xs), expr, signed_)),
      expr,
      signed_
    );
  }
}

/// Normalizes one compound length operator (`+`, `-`, `*`), raising exact C2/C7/C8 diagnostics on invalid forms.
// local
[[nodiscard]] AlVal xae_t21_parse_op(auto x, auto expr, bool signed_) {
  const auto op = al_if((al_is_sym(al_head(x)) && (!al_is_null(al_head(x)))), [&]() { return al_string_downcase(al_str(al_head(x))); }, [&]() { return xae_format_sexp(al_head(x)); });
  const auto xs = al_tail(x);
  const auto n = xae_proper_list_len_loop(xs, int64_t{0});
  if (al_equal(op, "+")) {
    if ((n >= int64_t{2}) && (n <= int64_t{8})) {
      return xae_t21_parse_sum(xs, al_list(int64_t{0}, nullptr), expr, signed_);
    } else {
      return xae_t21_budget_error(expr);
    }
  } else if (al_equal(op, "-")) {
    if (n == int64_t{2}) {
      return xae_t21_work_add(
        xae_t21_parse_work(al_head(xs), expr, signed_),
        xae_t21_work_scale(xae_t21_parse_work(al_head(al_tail(xs)), expr, signed_), int64_t{-1})
      );
    } else {
      return xae_t21_budget_error(expr);
    }
  } else if (al_equal(op, "*")) {
    if (!(n == int64_t{2})) {
      return xae_t21_budget_error(expr);
    } else if (xae_t21_in_bound_p(al_head(xs), int64_t{1048576})) {
      return xae_t21_work_scale(xae_t21_parse_work(al_head(al_tail(xs)), expr, signed_), al_head(xs));
    } else if (xae_t21_in_bound_p(al_head(al_tail(xs)), int64_t{1048576})) {
      return xae_t21_work_scale(xae_t21_parse_work(al_head(xs), expr, signed_), al_head(al_tail(xs)));
    } else if (xae_t21_int_lit_p(al_head(xs)) || xae_t21_int_lit_p(al_head(al_tail(xs)))) {
      return xae_t21_budget_error(expr);
    } else {
      return xae_raise(al_cat("Type error: nonlinear length ", xae_format_sexp(x), ": a length may multiply a variable only by a non-negative integer literal"));
    }
  } else {
    return xae_raise(al_cat("Type error: ", op, " is not a length operator; lengths use +, - and * by an integer literal"));
  }
}

/// Parses a length subexpression into a bounded work form `(c ts)`.
// local
[[nodiscard]] AlVal xae_t21_parse_work(auto x, auto expr, bool signed_) {
  const auto nm = al_if(al_truthy(xae_t12_len_sym_p(x)), [&]() { return al_string_downcase(al_str(x)); }, [&]() { return nullptr; });
  if (xae_t21_f64_lit_p(x)) {
    return xae_t21_budget_error(expr);
  } else if (xae_t21_in_bound_p(x, int64_t{1048576})) {
    return al_list(x, nullptr);
  } else if (xae_t21_int_lit_p(x)) {
    return xae_t21_budget_error(expr);
  } else if (!al_is_null(nm)) {
    return al_list(int64_t{0}, al_list(al_cons(nm, int64_t{1})));
  } else if (al_is_pair(x) && al_truthy(xae_case_proper_p(x))) {
    return xae_t21_parse_op(x, expr, signed_);
  } else {
    return xae_raise(al_cat("Type error: ", xae_format_sexp(x), " is not a length operator; lengths use +, - and * by an integer literal"));
  }
}

/// Parses and canonicalizes a length expression, returning `(slot source-names)` or raising exact C1/C2/C7/C8.
[[nodiscard]] AlVal xae_t21_parse_data(auto expr, bool signed_) {
  const auto names = xae_t21_scan(al_list(al_cons(expr, int64_t{1})), int64_t{0}, AlMap{}, expr, signed_);
  const auto slot = xae_t21_work_slot(xae_t21_parse_work(expr, expr, signed_));
  if (al_is_null(slot)) {
    return xae_t21_budget_error(expr);
  } else if ((!signed_) && xae_t21_int_lit_p(slot) && (slot < int64_t{0})) {
    return xae_t21_negative_error(slot);
  } else {
    return al_list(slot, names);
  }
}

/// Non-raising shape check recognizing compound linear length expressions (`+`, `-`, `*`) for type disambiguation.
[[nodiscard]] bool xae_t21_len_shape_p(auto x) {
  return (al_is_pair(x) &&
    al_truthy(xae_case_proper_p(x)) &&
    al_is_sym(al_head(x)) &&
    (!al_is_null(al_head(x))) &&
    al_truthy([&]() -> AlVal {
      const auto op = al_string_downcase(al_str(al_head(x)));
      return (al_equal(op, "+") || al_equal(op, "-") || al_equal(op, "*"));
    }()));
}

/// Chunks sums with more than eight terms into deterministic right-associated seven-term groups.
// local
[[nodiscard]] AlVal xae_t21_sum_tail(auto xs, int64_t n) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if ((n == int64_t{0}) && al_is_pair(al_tail(xs))) {
    return al_list(al_cons(al_sym("+"), xae_t21_sum_tail(xs, int64_t{7})));
  } else {
    return al_cons(al_head(xs), xae_t21_sum_tail(al_tail(xs), al_fx_sub(n, int64_t{1})));
  }
}

/// Formats a list of summands into an atomic expression or a bounded `+` S-expression.
// local
[[nodiscard]] AlVal xae_t21_sum_tree(auto xs) {
  if (al_is_null(xs)) {
    return int64_t{0};
  } else if (al_is_null(al_tail(xs))) {
    return al_head(xs);
  } else if (xae_proper_list_len_loop(xs, int64_t{0}) <= int64_t{8}) {
    return al_cons(al_sym("+"), xs);
  } else {
    return al_cons(al_sym("+"), xae_t21_sum_tail(xs, int64_t{7}));
  }
}

/// Collects printed terms matching `sign` (0: all signed, 1: positive, -1: negated negative).
// local
[[nodiscard]] AlVal xae_t21_print_terms(auto ts, int64_t sign, auto acc) {
  if (al_is_null(ts)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(ts);
    const auto c = al_tail(it);
    const auto v = al_sym(al_head(it));
    const auto k = al_if((sign == int64_t{-1}), [&]() { return (int64_t{0} - c); }, [&]() { return c; });
    return xae_t21_print_terms(
      al_tail(ts),
      sign,
      al_if(((sign == int64_t{0}) || (k > int64_t{0})), [&]() { return al_cons(al_if((k == int64_t{1}), [&]() { return v; }, [&]() { return al_list(al_sym("*"), k, v); }), acc); }, [&]() { return acc; })
    );
  }
}

/// Formats a canonical length slot into grammar-valid user-facing text without negative literals.
[[nodiscard]] std::string xae_t21_fmt_user(auto x) {
  const auto w = xae_t21_parts(x);
  const auto c = al_head(w);
  const auto ts = al_head(al_tail(w));
  const auto ps = xae_t21_print_terms(
    ts,
    int64_t{1},
    al_if((c > int64_t{0}), [&]() { return al_list(c); }, [&]() { return nullptr; })
  );
  const auto ns = xae_t21_print_terms(
    ts,
    int64_t{-1},
    al_if((c < int64_t{0}), [&]() { return al_list((int64_t{0} - c)); }, [&]() { return nullptr; })
  );
  return xae_format_sexp(al_if(al_is_null(ns), [&]() { return xae_t21_sum_tree(ps); }, [&]() { return al_list(al_sym("-"), xae_t21_sum_tree(ps), xae_t21_sum_tree(ns)); }));
}

/// Encodes a compound canonical slot using the uppercase `#L:` prefix unreachable by lowercased variable names.
[[nodiscard]] std::string xae_t21_desc_suffix(auto lin) {
  const auto c = al_head(al_tail(lin));
  const auto ts = al_nth(int64_t{2}, lin);
  const auto xs = xae_t21_print_terms(
    ts,
    int64_t{0},
    al_if((c == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_list(c); })
  );
  return al_cat("#L:", xae_format_sexp(xae_t21_sum_tree(xs)));
}

/// Parses a `#L:...` descriptor suffix back into its canonical compound length slot, or nil.
[[nodiscard]] AlVal xae_t21_desc_parse(std::string suf) {
  if ((al_len(suf) >= int64_t{3}) && al_string_eq_at(suf, int64_t{0}, "#L:")) {
    return al_head(xae_t21_parse_data(al_head(al_parse_lisp(al_sub(suf, int64_t{3}, al_len(suf)))), true));
  } else {
    return nullptr;
  }
}

/// Normalizes a compound length argument of `(vec T L)` or `(<fam> L)` into its runtime descriptor.
[[nodiscard]] std::string xae_t21_norm_vec_len(std::string kind, auto expr) {
  const auto slot = al_head(xae_t21_parse_data(expr, false));
  if (xae_t21_vlin_p(slot)) {
    return al_cat(xae_t12_len_pfx(kind), xae_t21_desc_suffix(slot));
  } else if (al_is_str(slot)) {
    return xae_t12_lenvar_pt(kind, al_sym(slot));
  } else {
    return al_cat(xae_t12_len_pfx(kind), al_str(slot));
  }
}

/// Validates that every source variable in a compound length (including cancelled ones) is declared in `tpset`.
// local
[[nodiscard]] AlVal xae_t21_chk_names(auto ns, auto tpset, auto texpr) {
  if (al_is_null(ns)) {
    return true;
  } else if (al_truthy(xae_lr_tp_p(tpset, al_head(ns)))) {
    return xae_t21_chk_names(al_tail(ns), tpset, texpr);
  } else {
    return xae_raise(al_cat("Type error: undeclared length variable ", al_head(ns), " in ", xae_format_sexp(texpr)));
  }
}

/// Validates variable scoping for an atomic or compound length slot against the enclosing header's `tpset`.
[[nodiscard]] AlVal xae_t21_chk_len_scope(auto x, auto tpset, auto texpr) {
  if (al_is_pair(x)) {
    return xae_t21_chk_names(al_head(al_tail(xae_t21_parse_data(x, false))), tpset, texpr);
  } else {
    return xae_t12_chk_lenvar_scope(x, tpset, texpr);
  }
}

/// Extracts the base vector family head from a length-indexed descriptor prefix, or nil.
// local
[[nodiscard]] std::optional<std::string> xae_t21_pfx_kind(std::string pt) {
  if (al_truthy(xae_str_pfx_p(pt, "vecn:"))) {
    return "vec";
  } else if (al_truthy(xae_str_pfx_p(pt, "f64vn:"))) {
    return "f64-vec";
  } else if (al_truthy(xae_str_pfx_p(pt, "i64vn:"))) {
    return "i64-vec";
  } else if (al_truthy(xae_str_pfx_p(pt, "f32vn:"))) {
    return "f32-vec";
  } else if (al_truthy(xae_str_pfx_p(pt, "i32vn:"))) {
    return "i32-vec";
  } else if (al_truthy(xae_str_pfx_p(pt, "u8vn:"))) {
    return "u8-vec";
  } else {
    return std::nullopt;
  }
}

/// Extracts the suffix after the first colon in a length-indexed vector descriptor.
// local
[[nodiscard]] std::string xae_t21_pt_suffix(std::string pt) {
  const auto ci = al_string_find(pt, ":", int64_t{0});
  if (ci >= int64_t{0}) {
    return al_sub(pt, al_fx_add(ci, int64_t{1}), al_len(pt));
  } else {
    return "";
  }
}

/// Recognizes a non-optional compound-length vector descriptor (`vecn:#L:...`, `f64vn:#L:...`, etc.).
[[nodiscard]] bool xae_t21_vlin_pt_p(auto pt) {
  return (al_is_str(pt) &&
    (!al_is_null(xae_t21_pfx_kind(al_narrow<std::string>(pt)))) &&
    al_truthy([&]() -> AlVal {
      const auto suf = xae_t21_pt_suffix(al_narrow<std::string>(pt));
      return ((al_len(suf) >= int64_t{3}) && al_string_eq_at(suf, int64_t{0}, "#L:"));
    }()));
}

/// Returns the vector family head of a plain or optional compound-length descriptor, or nil.
[[nodiscard]] std::optional<std::string> xae_t21_vlin_pt_kind(auto pt) {
  if (!al_is_str(pt)) {
    return std::nullopt;
  } else {
    const auto inner = al_if(al_truthy(xae_str_pfx_p(pt, "opt:")), [&]() { return al_sub(pt, int64_t{4}, al_len(pt)); }, [&]() { return pt; });
    if (xae_t21_vlin_pt_p(inner)) {
      return xae_t21_pfx_kind(inner);
    } else {
      return std::nullopt;
    }
  }
}

/// Recovers the canonical compound length slot from a plain or optional descriptor, or nil.
[[nodiscard]] AlVal xae_t21_vlin_pt_lin(auto pt) {
  if (!al_is_str(pt)) {
    return nullptr;
  } else {
    const auto inner = al_if(al_truthy(xae_str_pfx_p(pt, "opt:")), [&]() { return al_sub(pt, int64_t{4}, al_len(pt)); }, [&]() { return pt; });
    if (xae_t21_vlin_pt_p(inner)) {
      return xae_t21_desc_parse(xae_t21_pt_suffix(inner));
    } else {
      return nullptr;
    }
  }
}

/// Checks the runtime vector family kind for a compound-length descriptor.
[[nodiscard]] bool xae_t21_vlin_kind_ok_p(std::string pt, auto v) {
  const auto k = xae_t21_pfx_kind(pt);
  if (al_equal(k, "vec")) {
    return al_truthy(xae_plain_vec_p(v));
  } else if (al_equal(k, "f64-vec")) {
    return al_is_vec(v);
  } else if (al_equal(k, "i64-vec")) {
    return al_is_vec(v);
  } else if (al_equal(k, "f32-vec")) {
    return al_is_vec(v);
  } else if (al_equal(k, "i32-vec")) {
    return al_is_vec(v);
  } else if (al_equal(k, "u8-vec")) {
    return al_is_vec(v);
  } else {
    return false;
  }
}

/// Formats a compound-length descriptor into readable user-facing type text for diagnostics.
[[nodiscard]] std::string xae_t21_vlin_pt_name(std::string pt) {
  const auto k = xae_t21_pfx_kind(pt);
  const auto lin = xae_t21_desc_parse(xae_t21_pt_suffix(pt));
  const auto ls = xae_t21_fmt_user(lin);
  if (al_is_null(k)) {
    return pt;
  } else if (al_equal(k, "vec")) {
    return al_cat("(vec _ ", ls, ")");
  } else {
    return al_cat("(", k, " ", ls, ")");
  }
}

/// Rejects any compound length expression nested inside a record field type with exact C9 wording.
[[nodiscard]] bool xae_t21_chk_rec_field_no_lin(auto ft) {
  return xae_t21_chk_rec_field_loop(al_list(ft));
}

/// Iterative worklist enforcing atomic-only vector lengths inside record fields.
// local
[[nodiscard]] bool xae_t21_chk_rec_field_loop(auto stk) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if ((!al_is_pair(x)) || al_truthy(xae_t12_quote_type_p(x))) {
      return xae_t21_chk_rec_field_loop(rem);
    } else if (al_is_sym(al_head(x)) && (!al_is_null(al_head(x))) && al_truthy(xae_case_proper_p(x))) {
      const auto hs = xae_unbang_type_str(al_head(x));
      const auto args = al_tail(x);
      const auto n = xae_proper_list_len_loop(args, int64_t{0});
      if (al_equal(hs, "vec") && (n == int64_t{2}) && al_is_pair(al_head(al_tail(args)))) {
        return al_truthy(xae_raise(al_cat("Type error: record field length ", xae_format_sexp(al_head(al_tail(args))), " must be a length variable or a literal")));
      } else if (al_truthy(xae_typed_vec_head_p(hs)) && (n == int64_t{1}) && al_is_pair(al_head(args))) {
        return al_truthy(xae_raise(al_cat("Type error: record field length ", xae_format_sexp(al_head(args)), " must be a length variable or a literal")));
      } else {
        return xae_t21_chk_rec_field_loop(al_append(args, rem));
      }
    } else {
      return xae_t21_chk_rec_field_loop(al_cons(al_head(x), al_cons(al_tail(x), rem)));
    }
  }
}

/// Converts an atomic `xlen:<hd>:<var>` descriptor back into a printable type sexp for `"rec:..."` encoding.
[[nodiscard]] AlVal xae_t21_lenvar_to_sexp(std::string pt) {
  const auto hd = xae_t12_lenvar_head(pt);
  const auto vs = al_sym(xae_t12_lenvar_var(pt));
  if (al_equal(hd, "vec")) {
    return al_list(al_sym("vec"), al_sym("any"), vs);
  } else {
    return al_list(al_sym(hd), vs);
  }
}

/// Non-raising walk pushing every plausible length variable in compound `l` onto the role-check worklist.
[[nodiscard]] AlVal xae_t21_roles_push_len(auto l, auto rem) {
  return xae_t21_roles_len_loop(al_list(l), rem);
}

/// Iterative leaf collector for compound length role checks in `xa_eval_t12s.aln`.
// local
[[nodiscard]] AlVal xae_t21_roles_len_loop(auto stk, auto rem) {
  if (al_is_null(stk)) {
    return rem;
  } else {
    const auto x = al_head(stk);
    const auto r = al_tail(stk);
    if (al_is_pair(x) && al_truthy(xae_case_proper_p(x))) {
      return xae_t21_roles_len_loop(al_append(al_tail(x), r), rem);
    } else if (al_truthy(xae_t12_len_sym_p(x))) {
      return xae_t21_roles_len_loop(r, al_cons(al_cons(x, true), rem));
    } else {
      return xae_t21_roles_len_loop(r, rem);
    }
  }
}

/// Recognizes expressions that could denote a Wave-T21 length expression for `xae-t12s-packed-sty` `<k>-make`.
[[nodiscard]] bool xae_t21_maybe_len_expr_p(auto x) {
  if (al_is_sym(x) && (!al_is_null(x))) {
    return true;
  } else if (al_is_pair(x) && al_is_sym(al_head(x)) && (!al_is_null(al_head(x)))) {
    const auto h = al_string_downcase(al_str(al_head(x)));
    return (al_equal(h, "+") ||
      al_equal(h, "-") ||
      al_equal(h, "*") ||
      al_equal(h, "len") ||
      al_equal(h, "vec-len") ||
      al_equal(h, "f64-vec-len") ||
      al_equal(h, "i64-vec-len") ||
      al_equal(h, "f32-vec-len") ||
      al_equal(h, "i32-vec-len") ||
      al_equal(h, "u8-vec-len"));
  } else {
    return false;
  }
}

/// True when every coefficient and the constant of a canonical linear slot are non-negative.
// local
[[nodiscard]] bool xae_t21_terms_nonneg_p(auto ts) {
  if (al_is_null(ts)) {
    return true;
  } else if (al_tail(al_head(ts)) > int64_t{0}) {
    return xae_t21_terms_nonneg_p(al_tail(ts));
  } else {
    return false;
  }
}

/// Tests syntactic non-negativity (`c0 >= 0` and every `ci > 0`) of a canonical compound length slot.
[[nodiscard]] bool xae_t21_nonneg_syn_p(auto lin) {
  const auto w = xae_t21_parts(lin);
  return ((!al_is_null(w)) &&
    (al_head(w) >= int64_t{0}) &&
    xae_t21_terms_nonneg_p(al_head(al_tail(w))));
}

/// True when any parameter descriptor or the return descriptor carries a compound linear length.
[[nodiscard]] bool xae_t21_sig_has_lin_p(auto pts, auto rt) {
  return ((!al_is_null(xae_t21_vlin_pt_lin(rt))) || xae_t21_pts_has_lin_p(pts));
}

/// Checks whether any descriptor in parameter list `pts` carries a compound linear length.
// local
[[nodiscard]] bool xae_t21_pts_has_lin_p(auto pts) {
  return (al_is_pair(pts) &&
    ((!al_is_null(xae_t21_vlin_pt_lin(al_head(pts)))) || xae_t21_pts_has_lin_p(al_tail(pts))));
}

/// Extracts direct required atomic length-variable field occurrences from a non-nullable `"rec:..."` descriptor.
// local
[[nodiscard]] AlVal xae_t21_rec_field_occs(int64_t idx, auto fields, auto acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fields);
    const auto ksym = al_sym(al_at_c<0>(f));
    const auto optp = al_at_c<1>(f);
    const auto ft = al_at_c<2>(f);
    const auto vn = [&]() -> AlVal {
      if (al_truthy(optp)) {
        return nullptr;
      } else if (al_is_pair(ft) &&
        al_is_sym(al_head(ft)) &&
        (!al_is_null(al_head(ft))) &&
        al_truthy(xae_case_proper_p(ft))) {
        const auto hs = al_string_downcase(al_str(al_head(ft)));
        const auto as = al_tail(ft);
        const auto n = xae_proper_list_len_loop(as, int64_t{0});
        if (al_equal(hs, "vec") &&
          (n == int64_t{2}) &&
          al_truthy(xae_t12_len_sym_p(al_head(al_tail(as))))) {
          return al_string_downcase(al_str(al_head(al_tail(as))));
        } else if (al_truthy(xae_typed_vec_head_p(hs)) &&
          (n == int64_t{1}) &&
          al_truthy(xae_t12_len_sym_p(al_head(as)))) {
          return al_string_downcase(al_str(al_head(as)));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }();
    return xae_t21_rec_field_occs(
      idx,
      al_tail(fields),
      al_if(al_is_null(vn), [&]() { return acc; }, [&]() { return al_cons(std::vector<AlVal>{idx, ksym, vn, nullptr}, acc); })
    );
  }
}

/// Extracts length occurrences `#(param-idx field-ksym slot optp)` for one normalized parameter descriptor.
// local
[[nodiscard]] AlVal xae_t21_pt_occs(int64_t idx, auto pt) {
  if (!al_is_str(pt)) {
    return nullptr;
  } else {
    const auto optp = xae_str_pfx_p(pt, "opt:");
    const auto inn = al_if(al_truthy(optp), [&]() { return al_sub(pt, int64_t{4}, al_len(pt)); }, [&]() { return pt; });
    const auto lin = xae_t21_vlin_pt_lin(pt);
    if (!al_is_null(lin)) {
      return al_list(std::vector<AlVal>{idx, nullptr, lin, optp});
    } else if (al_truthy(xae_t12_lenvar_pt_p(inn))) {
      return al_list(std::vector<AlVal>{idx, nullptr, xae_t12_lenvar_var(inn), optp});
    } else if ((!al_truthy(optp)) && al_truthy(xae_str_pfx_p(pt, "rec:"))) {
      const auto parsed = al_parse_lisp(al_sub(pt, int64_t{4}, al_len(pt)));
      if (al_is_pair(parsed) && al_truthy(xae_t15_record_form_p(al_head(parsed)))) {
        return xae_t21_rec_field_occs(idx, al_at_c<1>(xae_t15_parse_record(al_head(parsed))), nullptr);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Collects all parameter length occurrences in source order across `pts`.
// local
[[nodiscard]] AlVal xae_t21_collect_occs(auto pts, int64_t idx, auto acc) {
  if (al_is_null(pts)) {
    return acc;
  } else {
    return xae_t21_collect_occs(
      al_tail(pts),
      al_fx_add(idx, int64_t{1}),
      al_append(acc, xae_t21_pt_occs(idx, al_head(pts)))
    );
  }
}

/// True when variable name `v` appears in any occurrence in `occs` (atomic or compound).
// local
[[nodiscard]] bool xae_t21_mentioned_p(std::string v, auto occs) {
  if (al_is_null(occs)) {
    return false;
  } else {
    const auto slot = al_at_c<2>(al_head(occs));
    return ((al_is_str(slot) && al_equal(v, slot)) ||
      (xae_t21_vlin_p(slot) && (!(al_is_null(al_assoc(v, al_nth(int64_t{2}, slot)))))) ||
      xae_t21_mentioned_p(v, al_tail(occs)));
  }
}

/// Pass 1 of anchor discovery: records the leftmost non-nullable atomic anchor for each variable.
// local
[[nodiscard]] AlVal xae_t21_anchor_atoms(auto occs, auto amap) {
  if (al_is_null(occs)) {
    return amap;
  } else {
    const auto o = al_head(occs);
    const auto slot = al_at_c<2>(o);
    const auto optp = al_at_c<3>(o);
    return xae_t21_anchor_atoms(
      al_tail(occs),
      al_if((al_is_str(slot) && (!al_truthy(optp)) && (!(al_has(amap, slot)))), [&]() { return al_put(amap, slot, std::vector<AlVal>{al_sym("atom"), al_at_c<0>(o), al_at_c<1>(o)}); }, [&]() { return amap; })
    );
  }
}

/// Pass 2 of anchor discovery: installs self-anchors `c0 + k*v` (k >= 1, sole occurrence, non-nullable).
// local
[[nodiscard]] AlVal xae_t21_anchor_selves(auto occs, auto before, auto amap) {
  if (al_is_null(occs)) {
    return amap;
  } else {
    const auto o = al_head(occs);
    const auto slot = al_at_c<2>(o);
    const auto optp = al_at_c<3>(o);
    const auto ts = al_if(xae_t21_vlin_p(slot), [&]() { return al_nth(int64_t{2}, slot); }, [&]() { return nullptr; });
    const auto others = al_append(before, al_tail(occs));
    const auto amap1 = [&]() -> AlVal {
      if ((!al_truthy(optp)) &&
        al_is_pair(ts) &&
        al_is_null(al_tail(ts)) &&
        (al_tail(al_head(ts)) > int64_t{0}) &&
        (!(al_has(amap, al_head(al_head(ts))))) &&
        (!(xae_t21_mentioned_p(al_head(al_head(ts)), others)))) {
        return al_put(amap, al_head(al_head(ts)), std::vector<AlVal>{
          al_sym("self"),
          al_at_c<0>(o),
          al_head(al_tail(slot)),
          al_tail(al_head(ts)),
        });
      } else {
        return amap;
      }
    }();
    return xae_t21_anchor_selves(al_tail(occs), al_cons(o, before), amap1);
  }
}

/// Builds the anchor map `var -> #(atom idx ksym) | #(self idx c0 k)` for a signature's occurrences.
// local
[[nodiscard]] AlVal xae_t21_anchor_map(auto occs) {
  return xae_t21_anchor_selves(occs, nullptr, xae_t21_anchor_atoms(occs, AlMap{}));
}

/// Verifies every variable in compound slot `lin` has an anchor in `amap`, raising exact C3 otherwise.
// local
[[nodiscard]] bool xae_t21_chk_terms_anchored(auto ts, auto lin, auto amap) {
  if (al_is_null(ts)) {
    return true;
  } else {
    const auto v = al_head(al_head(ts));
    if (al_has(amap, v)) {
      return xae_t21_chk_terms_anchored(al_tail(ts), lin, amap);
    } else {
      return al_truthy(xae_raise(al_cat("Type error: length parameter ", v, " in ", xae_t21_fmt_user(lin), " has no guaranteed-present anchor; give some non-nullable parameter the length ", v)));
    }
  }
}

/// Verifies anchoring for every compound parameter occurrence in `occs`.
// local
[[nodiscard]] bool xae_t21_chk_occs_anchored(auto occs, auto amap) {
  if (al_is_null(occs)) {
    return true;
  } else {
    const auto slot = al_at_c<2>(al_head(occs));
    if (xae_t21_vlin_p(slot)) {
      (void)(xae_t21_chk_terms_anchored(al_nth(int64_t{2}, slot), slot, amap));
    } else {
      (void)(true);
    }
    return xae_t21_chk_occs_anchored(al_tail(occs), amap);
  }
}

/// Validates at definition time that every compound length variable in `pts` or `rt` has a guaranteed anchor (C3).
[[nodiscard]] bool xae_t21_chk_sig_anchors(auto pts, auto rt) {
  if (!(xae_t21_sig_has_lin_p(pts, rt))) {
    return true;
  } else {
    const auto occs = xae_t21_collect_occs(pts, int64_t{0}, nullptr);
    const auto amap = xae_t21_anchor_map(occs);
    const auto rlin = xae_t21_vlin_pt_lin(rt);
    (void)(xae_t21_chk_occs_anchored(occs, amap));
    if (!al_is_null(rlin)) {
      return xae_t21_chk_terms_anchored(al_nth(int64_t{2}, rlin), rlin, amap);
    } else {
      return true;
    }
  }
}

/// Evaluates Phase 2 anchors (`atom` reads and `self` prerequisite checks) into exact integer bindings.
// local
[[nodiscard]] AlVal xae_t21_eval_anchors_loop(auto ks, auto amap, auto vals, auto vmap) {
  if (al_is_null(ks)) {
    return vmap;
  } else {
    const auto v = al_head(ks);
    const auto ent = al_get(amap, v);
    const auto tag = al_at_c<0>(ent);
    const auto idx = al_at_c<1>(ent);
    if (al_eq(tag, al_sym("atom"))) {
      const auto ksym = al_at_c<2>(ent);
      const auto raw = al_nth(idx, vals);
      const auto tgt = al_if(al_is_null(ksym), [&]() { return raw; }, [&]() { return al_get(raw, ksym); });
      const auto l = xae_t12_val_len(tgt);
      if (l < int64_t{0}) {
        return xae_raise("Runtime type error");
      } else {
        return xae_t21_eval_anchors_loop(al_tail(ks), amap, vals, al_put(vmap, v, l));
      }
    } else {
      const auto c0 = al_at_c<2>(ent);
      const auto k = al_at_c<3>(ent);
      const auto l = xae_t12_val_len(al_nth(idx, vals));
      if ((l < int64_t{0}) ||
        (l < c0) ||
        ((k > int64_t{1}) && (!(al_mod((l - c0), k) == int64_t{0})))) {
        return xae_raise("Runtime type error");
      } else {
        return xae_t21_eval_anchors_loop(al_tail(ks), amap, vals, al_put(vmap, v, al_div((l - c0), k)));
      }
    }
  }
}

/// Evaluates a canonical compound length `lin` against exact integer anchor bindings `vmap` without wrapping.
// local
[[nodiscard]] AlVal xae_t21_eval_lin_terms(auto ts, auto vmap, auto acc) {
  if (al_is_null(ts)) {
    return acc;
  } else {
    const auto it = al_head(ts);
    const auto av = al_get(vmap, al_head(it));
    return xae_t21_eval_lin_terms(al_tail(ts), vmap, (acc + (al_tail(it) * av)));
  }
}

/// Evaluates `c0 + sum(ci * vmap[vi])` using arbitrary-precision integer arithmetic.
// local
[[nodiscard]] AlVal xae_t21_eval_lin(auto lin, auto vmap) {
  return xae_t21_eval_lin_terms(al_nth(int64_t{2}, lin), vmap, al_head(al_tail(lin)));
}

/// True when compound occurrence `(idx, lin)` is the self-anchor of its sole variable in `amap`.
// local
[[nodiscard]] bool xae_t21_is_self_occ_p(int64_t idx, auto lin, auto amap) {
  const auto ts = al_nth(int64_t{2}, lin);
  if (al_is_pair(ts) && al_is_null(al_tail(ts))) {
    const auto ent = al_get(amap, al_head(al_head(ts)));
    return ((!al_is_null(ent)) && al_eq(al_at_c<0>(ent), al_sym("self")) && (al_at_c<1>(ent) == idx));
  } else {
    return false;
  }
}

/// Phase 3a: verifies every atomic length occurrence agrees with its anchor or earlier nullable peer.
// local
[[nodiscard]] AlVal xae_t21_chk_atomic_occs(auto occs, auto vals, auto vmap, auto seen) {
  if (al_is_null(occs)) {
    return true;
  } else {
    const auto o = al_head(occs);
    const auto slot = al_at_c<2>(o);
    if (!al_is_str(slot)) {
      return xae_t21_chk_atomic_occs(al_tail(occs), vals, vmap, seen);
    } else {
      const auto idx = al_at_c<0>(o);
      const auto ksym = al_at_c<1>(o);
      const auto optp = al_at_c<3>(o);
      const auto raw = al_nth(idx, vals);
      if (al_truthy(optp) && al_is_null(raw)) {
        return xae_t21_chk_atomic_occs(al_tail(occs), vals, vmap, seen);
      } else {
        const auto tgt = al_if(al_is_null(ksym), [&]() { return raw; }, [&]() { return al_get(raw, ksym); });
        const auto l = xae_t12_val_len(tgt);
        if (al_has(vmap, slot)) {
          if (l == al_get(vmap, slot)) {
            return xae_t21_chk_atomic_occs(al_tail(occs), vals, vmap, seen);
          } else {
            return xae_raise("Runtime type error");
          }
        } else if (al_has(seen, slot)) {
          if (l == al_get(seen, slot)) {
            return xae_t21_chk_atomic_occs(al_tail(occs), vals, vmap, seen);
          } else {
            return xae_raise("Runtime type error");
          }
        } else {
          return xae_t21_chk_atomic_occs(al_tail(occs), vals, vmap, al_put(seen, slot, l));
        }
      }
    }
  }
}

/// Phase 3b: verifies non-negativity for every compound parameter (even when nullable nil) and equality when present.
// local
[[nodiscard]] AlVal xae_t21_chk_lin_occs(auto occs, auto vals, auto amap, auto vmap) {
  if (al_is_null(occs)) {
    return true;
  } else {
    const auto o = al_head(occs);
    const auto slot = al_at_c<2>(o);
    if ((!xae_t21_vlin_p(slot)) || xae_t21_is_self_occ_p(al_at_c<0>(o), slot, amap)) {
      return xae_t21_chk_lin_occs(al_tail(occs), vals, amap, vmap);
    } else {
      const auto raw = al_nth(al_at_c<0>(o), vals);
      const auto optp = al_at_c<3>(o);
      const auto exp_ = xae_t21_eval_lin(slot, vmap);
      if ((!xae_t21_nonneg_syn_p(slot)) && (exp_ < int64_t{0})) {
        return xae_raise("Runtime type error");
      } else if (al_truthy(optp) && al_is_null(raw)) {
        return xae_t21_chk_lin_occs(al_tail(occs), vals, amap, vmap);
      } else if (!(xae_t12_val_len(raw) == exp_)) {
        return xae_raise("Runtime type error");
      } else {
        return xae_t21_chk_lin_occs(al_tail(occs), vals, amap, vmap);
      }
    }
  }
}

/// Runs Phase 2 and Phase 3 entry length guards (after Phase 1 kinds/presence), including return nonneg before body.
[[nodiscard]] AlVal xae_t21_check_entry_guards(auto pts, auto rt, auto vals, std::string cname) {
  if (!(xae_t21_sig_has_lin_p(pts, rt))) {
    return xae_t12_check_lenvars(pts, vals, cname);
  } else {
    const auto occs = xae_t21_collect_occs(pts, int64_t{0}, nullptr);
    const auto amap = xae_t21_anchor_map(occs);
    const auto vmap = xae_t21_eval_anchors_loop(al_map_keys(amap), amap, vals, AlMap{});
    const auto rlin = xae_t21_vlin_pt_lin(rt);
    (void)(xae_t21_chk_atomic_occs(occs, vals, vmap, AlMap{}));
    (void)(xae_t21_chk_lin_occs(occs, vals, amap, vmap));
    if ((!al_is_null(rlin)) &&
      (!xae_t21_nonneg_syn_p(rlin)) &&
      (xae_t21_eval_lin(rlin, vmap) < int64_t{0})) {
      return xae_raise("Runtime type error");
    } else {
      return true;
    }
  }
}

/// Recognizes a resolved Wave-T21 runtime return-length guard descriptor `#(xae-vlin-ret kind expected optp)`.
[[nodiscard]] bool xae_t21_ret_pt_p(auto pt) {
  return (al_is_vec(pt) &&
    (al_len(pt) == int64_t{4}) &&
    al_eq(al_at_c<0>(pt), al_sym("xae-vlin-ret")));
}

/// Checks a returned value against a resolved `#(xae-vlin-ret kind expected optp)` exact-length descriptor.
[[nodiscard]] bool xae_t21_ret_ok_p(std::vector<AlVal> pt, auto v) {
  const auto kind = al_at_c<1>(pt);
  const auto exp_ = al_at_c<2>(pt);
  const auto optp = al_at_c<3>(pt);
  if (al_truthy(optp) && al_is_null(v)) {
    return true;
  } else {
    const auto k_ok = [&]() -> AlVal {
      if (al_equal(kind, "vec")) {
        return xae_plain_vec_p(v);
      } else if (al_equal(kind, "f64-vec")) {
        return al_is_vec(v);
      } else if (al_equal(kind, "i64-vec")) {
        return al_is_vec(v);
      } else if (al_equal(kind, "f32-vec")) {
        return al_is_vec(v);
      } else if (al_equal(kind, "i32-vec")) {
        return al_is_vec(v);
      } else if (al_equal(kind, "u8-vec")) {
        return al_is_vec(v);
      } else {
        return nullptr;
      }
    }();
    return (al_truthy(k_ok) && (xae_t12_val_len(v) == exp_));
  }
}

/// Resolves a compound or self/record-anchored atomic return length against entry arguments before body runs.
[[nodiscard]] AlVal xae_t21_rt_lenvar(auto rt, auto pts, auto vals) {
  if (!(xae_t21_sig_has_lin_p(pts, rt))) {
    return xae_t12_rt_lenvar(rt, pts, vals);
  } else {
    const auto occs = xae_t21_collect_occs(pts, int64_t{0}, nullptr);
    const auto amap = xae_t21_anchor_map(occs);
    const auto vmap = xae_t21_eval_anchors_loop(al_map_keys(amap), amap, vals, AlMap{});
    const auto rlin = xae_t21_vlin_pt_lin(rt);
    if (!al_is_null(rlin)) {
      return std::vector<AlVal>{
        al_sym("xae-vlin-ret"),
        xae_t21_vlin_pt_kind(rt),
        xae_t21_eval_lin(rlin, vmap),
        xae_str_pfx_p(rt, "opt:"),
      };
    } else if (al_is_str(rt) &&
      al_truthy([&]() -> AlVal {
        const auto inn = al_if(al_truthy(xae_str_pfx_p(rt, "opt:")), [&]() { return al_sub(rt, int64_t{4}, al_len(rt)); }, [&]() { return rt; });
        return xae_t12_lenvar_pt_p(inn);
      }())) {
      const auto optp = xae_str_pfx_p(rt, "opt:");
      const auto inn = al_if(al_truthy(optp), [&]() { return al_sub(rt, int64_t{4}, al_len(rt)); }, [&]() { return rt; });
      const auto hd = xae_t12_lenvar_head(inn);
      const auto v = xae_t12_lenvar_var(inn);
      if (al_has(vmap, v)) {
        return std::vector<AlVal>{al_sym("xae-vlin-ret"), hd, al_get(vmap, v), optp};
      } else {
        return xae_t12_rt_lenvar(rt, pts, vals);
      }
    } else {
      return rt;
    }
  }
}

