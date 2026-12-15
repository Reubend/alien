// [Alien pure view (cpp) | 178 fns, 0 structs | 0 effectful]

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
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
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
template <typename F, typename A, typename M> inline auto al_map_fold(F&& fn, A acc, const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    for (const auto& kv : m) acc = fn(acc, kv.first, kv.second);
    return acc;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_fold(std::forward<F>(fn), std::move(acc), *mp);
    throw std::runtime_error("Expected map");
  } else { (void)fn; (void)acc; (void)m; throw std::runtime_error("Expected map"); }
}
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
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
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}

[[nodiscard]] AlVal xar_render_cond(auto expr, auto env, auto stbl, auto lang);
[[nodiscard]] AlVal xar_all_static_bool_p(auto xs, auto env);
[[nodiscard]] AlVal xar_wrap_recv(auto s);
[[nodiscard]] AlVal xar_fold_cons_pair(auto ritems, auto tail_str);
[[nodiscard]] AlVal xar_render_quote(auto q, auto lang);
[[nodiscard]] AlVal xar_render_qq(auto q, auto env, auto stbl, auto lang, auto depth);
[[nodiscard]] AlVal xar_render_expr_list(auto xs, auto env, auto stbl, auto lang, auto acc);
[[nodiscard]] AlVal xar_render_infix_raw(auto hn, auto args, auto env, auto stbl, auto lang);
[[nodiscard]] AlVal xar_render_progn_expr(auto exprs, auto env, auto stbl, auto lang);
[[nodiscard]] std::string xar_py_let_expr_tail(auto bnds, auto body, auto env, auto stbl, auto frames);
[[nodiscard]] std::string xar_py_letstar_expr_tail(auto bnds, auto body, auto env, auto stbl, auto frames);
[[nodiscard]] AlVal xar_py_case_key_checks(auto kvar, auto keys, auto env, auto acc);
[[nodiscard]] std::string xar_render_compound_call(auto expr, auto hd, std::string hn, auto args, int64_t n, auto env, auto stbl, std::string lang);
[[nodiscard]] std::string xar_render_if_expr_chain(auto args, auto env, auto stbl, auto lang, auto frames);
[[nodiscard]] AlVal xar_rust_pack_args(auto vals, auto k);
[[nodiscard]] AlVal xar_varfn_call_k(auto hn, auto env, auto stbl, auto lang);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xar_resolve_adt_var(auto raw, auto env, auto stbl);
[[nodiscard]] AlVal xar_adt_ctor_head_p(auto hn, auto env, auto stbl);
[[nodiscard]] AlVal xar_render_expr(auto expr, auto env, auto stbl, auto lang);
[[nodiscard]] AlVal xar_pjtr_m_pat_pair_in(auto scrut, auto c0, auto c1, auto lang);
[[nodiscard]] AlVal xar_pjtr_m_pat_or_in(auto pats, auto scrut, auto env, auto stbl, auto lang, auto acc);
[[nodiscard]] AlVal xar_pjtr_m_pat_list_in(auto pats, auto scrut, auto env, auto stbl, auto lang);
[[nodiscard]] AlVal xar_pjtr_m_pat_vec_in(auto pats, auto idx, auto n, auto scrut, auto env, auto stbl, auto lang, auto acc);
[[nodiscard]] AlVal xar_pjtr_m_pat_struct_in(auto hn, auto fields, auto args, auto scrut, auto env, auto stbl, auto lang);
[[nodiscard]] AlVal xar_pat_collect_list_binds_in(auto pats, auto access, auto env, auto stbl, auto lang, auto acc);
[[nodiscard]] AlVal xar_pat_collect_vec_binds_in(auto pats, auto idx, auto access, auto env, auto stbl, auto lang, auto acc);
[[nodiscard]] AlVal xar_pat_collect_struct_binds_in(auto fields, auto args, auto access, auto env, auto stbl, auto lang, auto acc);
[[nodiscard]] AlVal xar_pats_bind_vars_in(auto ps, auto env, auto stbl, auto acc);
[[nodiscard]] AlVal xar_pats_has_or_binds_in_p(auto ps, auto env, auto stbl);
[[nodiscard]] AlVal xar_pat_expand_ors_in(auto pat, auto env, auto stbl);
[[nodiscard]] AlVal xar_pats_any_adt_in_p(auto ps, auto env, auto stbl);
[[nodiscard]] AlVal xar_match_adt_in_p(auto clauses, auto env, auto stbl);
[[nodiscard]] AlVal xar_py_match_expr_loop(auto mv, auto clauses, auto env, auto stbl, auto is_adt);
[[nodiscard]] AlVal xar_py_recv_match_expr(auto args, auto env, auto stbl);
[[nodiscard]] AlVal xar_py_wrap_pat_binds(auto bnds, auto body, auto env, auto stbl);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_py_pat_binds_prep(auto bnds, auto env, auto acc_ps, auto acc_as);
[[nodiscard]] AlVal xar_py_pats_can_match_in_p(auto ps, auto env, auto stbl, auto is_last);
[[nodiscard]] AlVal xar_py_pats_can_match_or_in_p(auto ps, auto env, auto stbl, auto is_last);
[[nodiscard]] AlVal xar_py_pats_no_quote_p(auto ps);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xar_py_compile_pat_list_in(auto pats, auto env, auto stbl, auto guards, auto stars, auto gid, auto shared, auto acc);
[[nodiscard]] AlVal xar_rust_and_parts(auto parts);
[[nodiscard]] AlVal xar_rust_keep_nontrivial(auto xs, auto acc);
[[nodiscard]] std::string xar_fmt_if_hdr(std::string pad, std::string kw, std::string cstr, std::string lang);
[[nodiscard]] AlVal xar_render_if_match_clauses(auto scrut, auto clauses, auto mode, auto lvl, auto env, auto stbl, auto lang, auto first, auto is_adt, auto acc);
[[nodiscard]] AlVal xar_rust_pats_ok_in_p(auto ps, auto env, auto stbl, auto is_last);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_rust_compile_struct_pat(auto sname, auto fields, auto args, auto env, auto stbl, auto shared, auto kw);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_rust_compile_pat_list_in(auto pats, auto env, auto stbl, auto shared, auto acc);

/// Return true when `x` equals any of the given string literals (evaluating `x` once).
// macro
[[nodiscard]] AlVal xar_pjtr_m_str_in(auto x, const std::vector<AlVal>& strs) {
  const auto go = [=](auto self, auto v, auto xs, auto acc) -> AlVal {
    if (al_is_null(xs)) {
      return al_reverse(acc);
    } else {
      return self(self, v, al_tail(xs), al_cons(al_quasiquote(sexp(al_sym("equal"), al_unquote(v), al_unquote(al_head(xs)))), acc));
    }
  };
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(sexp(al_sym("x#"), al_unquote(x))),
    sexp(
      al_sym("or"),
      al_unquote_splice(go(go, al_quasiquote(al_sym("x#")), strs, nullptr))
    )
  ));
}

/// Dispatch string `x` against `((s1 s2 ...) body...)`, `(s body...)`, or `(else body...)` clauses.
// macro
[[nodiscard]] AlVal xar_pjtr_m_str_case(auto x, const std::vector<AlVal>& clauses) {
  const auto mk_test = [=](auto self, auto v, auto ks, auto acc) -> AlVal {
    if (al_is_null(ks)) {
      const auto rs = al_reverse(acc);
      if (al_is_null(al_tail(rs))) {
        return al_head(rs);
      } else {
        return al_quasiquote(sexp(al_sym("or"), al_unquote_splice(rs)));
      }
    } else {
      return self(self, v, al_tail(ks), al_cons(al_quasiquote(sexp(al_sym("equal"), al_unquote(v), al_unquote(al_head(ks)))), acc));
    }
  };
  const auto go = [=](auto self, auto v, auto cls, auto acc) -> AlVal {
    if (al_is_null(cls)) {
      return al_reverse(acc);
    } else {
      const auto cl = al_head(cls);
      const auto k = al_head(cl);
      const auto body = al_tail(cl);
      const auto tst = [&]() -> AlVal {
        if (al_eq(k, al_sym("else"))) {
          return true;
        } else if (al_is_pair(k)) {
          return mk_test(mk_test, v, k, nullptr);
        } else {
          return al_quasiquote(sexp(al_sym("equal"), al_unquote(v), al_unquote(k)));
        }
      }();
      return self(self, v, al_tail(cls), al_cons(al_quasiquote(sexp(al_unquote(tst), al_unquote_splice(body))), acc));
    }
  };
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(sexp(al_sym("x#"), al_unquote(x))),
    sexp(
      al_sym("cond"),
      al_unquote_splice(go(go, al_quasiquote(al_sym("x#")), clauses, nullptr))
    )
  ));
}

/// Concatenate prelude snippets for each `(key code-expr)` whose `key` is present in `used`.
// macro
[[nodiscard]] AlVal xar_pjtr_m_prelude(auto used, const std::vector<AlVal>& pairs) {
  const auto go = [=](auto self, auto u, auto ps, auto acc) -> AlVal {
    if (al_is_null(ps)) {
      return al_reverse(acc);
    } else {
      const auto p = al_head(ps);
      return self(self, u, al_tail(ps), al_cons(al_quasiquote(sexp(
        al_sym("if"),
        sexp(al_sym("has"), al_unquote(u), al_unquote(al_head(p))),
        al_unquote(al_head(al_tail(p))),
        ""
      )), acc));
    }
  };
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(sexp(al_sym("u#"), al_unquote(used))),
    sexp(
      al_sym("cat"),
      al_unquote_splice(go(go, al_quasiquote(al_sym("u#")), pairs, nullptr))
    )
  ));
}

/// Render Alien `nil` as `null` in JS/TS and `None` in Python/Rust.
[[nodiscard]] AlVal xar_lit_nil(auto lang) {
  if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
    return "null";
  } else {
    return "None";
  }
}

/// Render Alien `t` as `True` in Python and `true` in JS/TS/Rust.
[[nodiscard]] AlVal xar_lit_true(auto lang) {
  if (al_equal(lang, "py")) {
    return "True";
  } else {
    return "true";
  }
}

/// Render boolean false as `False` in Python and `false` in JS/TS/Rust.
[[nodiscard]] AlVal xar_lit_false(auto lang) {
  if (al_equal(lang, "py")) {
    return "False";
  } else {
    return "false";
  }
}

/// Integer literal: exact in every target.  In JS/TS every Alien integer is a BigInt (`123n`) so arithmetic
/// never silently loses precision; in Rust a literal beyond i64 is an `i128` literal and one beyond i128 is a
/// `compile_error!`, so a too-wide literal never compiles to a wrong value.
[[nodiscard]] AlVal xar_render_int_lit(auto q, auto lang) {
  if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
    return al_cat(al_str(q), "n");
  } else if (al_equal(lang, "rust")) {
    if ((q > al_big_int("170141183460469231731687303715884105727")) ||
      (q < al_big_int("-170141183460469231731687303715884105728"))) {
      return al_cat("compile_error!(\"Alien integer literal ", al_str(q), " exceeds the Rust view's i128 range\")");
    } else if ((q > int64_t{9223372036854775807LL}) || (q < int64_t{-9223372036854775807LL-1})) {
      return al_cat(al_str(q), "i128");
    } else {
      return al_str(q);
    }
  } else {
    return al_str(q);
  }
}

/// Identify Alien primitive heads guaranteed to yield booleans (`t`/`nil`) so `and`/`or` rendering can emit native boolean operators safely.
[[nodiscard]] AlVal xar_bool_head_p(auto hn) {
  return xar_pjtr_m_str_in(
    hn,
    "<",
    "<=",
    ">",
    ">=",
    "=",
    "fx<",
    "fx<=",
    "fx>",
    "fx>=",
    "fx=",
    "f64<",
    "f64>",
    "f64<=",
    "f64>=",
    "f64=",
    "f64p",
    "f64-vecp",
    "f32-vecp",
    "eq",
    "equal",
    "null",
    "not",
    "numberp",
    "pairp",
    "symbolp",
    "stringp",
    "vecp",
    "mapp",
    "map-has",
    "has",
    "i64-vecp",
    "i32-vecp",
    "u8-vecp"
  );
}

/// True when EXPR statically yields t/nil only (so host truthiness is faithful).
[[nodiscard]] AlVal xar_static_bool_p(auto expr, auto env) {
  if (al_eq(expr, true)) {
    return al_is_null(al_get(xar_env_rmap(env), "t"));
  } else if (!al_is_pair(expr)) {
    return nullptr;
  } else if (!al_is_sym(al_head(expr))) {
    return nullptr;
  } else {
    const auto hn = al_str(al_head(expr));
    if (!(al_is_null(al_get(xar_env_rmap(env), hn)))) {
      return nullptr;
    } else if (al_truthy(xar_str_eq2(hn, "and", "or"))) {
      return al_and(
        xar_proper_list_p(al_tail(expr)),
        [&]() -> AlVal {
          return xar_all_static_bool_p(al_tail(expr), env);
        }
      );
    } else {
      return xar_bool_head_p(hn);
    }
  }
}

/// Wrap a rendered expression in `al_truthy(...)` to enforce Alien truthiness (only `nil` is false;
/// `0`, `""`, `[]` are truthy). Rust takes it by reference so the operand stays usable afterwards.
[[nodiscard]] AlVal xar_truthy_call(auto s, auto lang) {
  if (al_equal(lang, "rust")) {
    return al_cat("al_truthy(&(", s, "))");
  } else {
    return al_cat("al_truthy(", s, ")");
  }
}

/// Negate a rendered boolean condition using Python `not` or JS/TS/Rust `!`.
[[nodiscard]] AlVal xar_not_str(auto s, auto lang) {
  if (al_equal(lang, "py")) {
    return al_cat("(not ", s, ")");
  } else {
    return al_cat("(!", xar_wrap_recv(s), ")");
  }
}

/// Map logical `and`/`or` to `and`/`or` in Python and `&&`/`||` in JS/TS/Rust.
[[nodiscard]] AlVal xar_cond_op(auto hn, auto lang) {
  if (al_equal(hn, "and")) {
    if (al_equal(lang, "py")) {
      return "and";
    } else {
      return "&&";
    }
  } else if (al_equal(lang, "py")) {
    return "or";
  } else {
    return "||";
  }
}

/// Render a list of operand expressions as host boolean conditions for short-circuit `and`/`or`.
[[nodiscard]] AlVal xar_render_cond_list(auto xs, auto env, auto stbl, auto lang, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xar_render_cond_list(
      al_tail(xs),
      env,
      stbl,
      lang,
      al_cons(xar_render_cond(al_head(xs), env, stbl, lang), acc)
    );
  }
}

/// Return true when `hn` is a numeric/fixnum/f64 comparison operator.
[[nodiscard]] AlVal xar_cmp_head_p(auto hn) {
  return xar_pjtr_m_str_in(
    hn,
    "=",
    "fx=",
    "f64=",
    "<",
    "fx<",
    "f64<",
    "<=",
    "fx<=",
    "f64<=",
    ">",
    "fx>",
    "f64>",
    ">=",
    "fx>=",
    "f64>="
  );
}

/// Wrap a native boolean expression in `al_bool(...)` for Python/JS/TS so Alien predicates yield `True`/`None` or `true`/`null`.
[[nodiscard]] AlVal xar_wrap_al_bool(auto s, auto lang) {
  if (al_equal(lang, "py") || al_truthy(xar_str_eq2(lang, "js", "ts"))) {
    return al_cat("al_bool(", s, ")");
  } else {
    return s;
  }
}

/// Return true when `(hn ...)` with arity `n` renders directly as a host boolean expression.
[[nodiscard]] AlVal xar_raw_bool_call_p(auto hn, auto n) {
  return al_or(
    al_and(xar_str_eq2(hn, "not", "null"), [&]() -> AlVal { return (n == int64_t{1}); }),
    [&]() -> AlVal {
      return al_or(
        al_and(xar_str_eq2(hn, "map-has", "has"), [&]() -> AlVal { return (n == int64_t{2}); }),
        [&]() -> AlVal {
          return al_or(
            al_and(
              xar_pjtr_m_str_in(hn, "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp"),
              [&]() -> AlVal {
                return (n == int64_t{1});
              }
            ),
            [&]() -> AlVal {
              return al_and(xar_cmp_head_p(hn), [&]() -> AlVal { return (n >= int64_t{2}); });
            }
          );
        }
      );
    }
  );
}

[[nodiscard]] AlVal xar_py_num_eq_chain(auto vals, auto acc) {
  if (al_is_null(vals) || al_is_null(al_tail(vals))) {
    if (al_is_null(acc)) {
      return "True";
    } else if (al_is_null(al_tail(acc))) {
      return al_head(acc);
    } else {
      return al_cat("(", al_string_join(al_reverse(acc), " and "), ")");
    }
  } else {
    return xar_py_num_eq_chain(
      al_tail(vals),
      al_cons(al_cat("al_num_eq(", al_head(vals), ", ", al_head(al_tail(vals)), ")"), acc)
    );
  }
}

/// Render host-boolean primitive calls without al_bool(...) wrapper (returns nil if not such a call).
/// Used directly in condition position (xar-render-cond) and wrapped with al_bool(...) in value position
/// for py/js/ts so predicates return True/None (py) or true/null (js/ts) instead of False/false.
[[nodiscard]] AlVal xar_render_raw_bool_call(auto hn, auto args, auto n, auto env, auto stbl, auto lang) {
  if (al_equal(hn, "not") && (n == int64_t{1})) {
    return xar_not_str(xar_render_cond(al_head(args), env, stbl, lang), lang);
  } else if (al_equal(hn, "null") && (n == int64_t{1})) {
    const auto a0 = xar_render_expr(al_head(args), env, stbl, lang);
    if (al_equal(lang, "py")) {
      return al_cat("(", a0, " is None)");
    } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
      return al_cat("(", a0, " === null)");
    } else {
      return al_cat(xar_wrap_recv(a0), ".is_none()");
    }
  } else if (al_truthy(xar_str_eq2(hn, "map-has", "has")) && (n == int64_t{2})) {
    const auto m = xar_render_expr(al_head(args), env, stbl, lang);
    const auto k = xar_render_expr(al_head(al_tail(args)), env, stbl, lang);
    if (al_equal(lang, "py")) {
      return al_cat("(", k, " in ", m, ")");
    } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
      return al_cat(xar_wrap_recv(m), ".has(", k, ")");
    } else {
      return al_cat(xar_wrap_recv(m), ".contains_key(", k, ")");
    }
  } else if ((al_equal(hn, "i64-vecp") ||
      al_equal(hn, "f64-vecp") ||
      al_equal(hn, "f32-vecp") ||
      al_equal(hn, "i32-vecp") ||
      al_equal(hn, "u8-vecp")) &&
    (n == int64_t{1})) {
    const auto v = xar_render_expr(al_head(args), env, stbl, lang);
    const auto js_ctor = [&]() -> AlVal {
      if (al_equal(hn, "f64-vecp")) {
        return "Float64Array";
      } else if (al_equal(hn, "f32-vecp")) {
        return "Float32Array";
      } else if (al_equal(hn, "i32-vecp")) {
        return "Int32Array";
      } else if (al_equal(hn, "u8-vecp")) {
        return "Uint8Array";
      } else {
        return nullptr;
      }
    }();
    if (al_equal(lang, "py")) {
      return al_cat("isinstance(", v, ", list)");
    } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
      if (al_is_null(js_ctor)) {
        return al_cat("Array.isArray(", v, ")");
      } else {
        return al_cat("(", v, " instanceof ", js_ctor, ")");
      }
    } else {
      return al_cat(xar_sanitize_ident(hn, "rust", xar_env_kw(env)), "(", v, ")");
    }
  } else if ((al_equal(hn, "=") || al_equal(hn, "fx=") || al_equal(hn, "f64=")) &&
    (n >= int64_t{2}) &&
    al_equal(lang, "py")) {
    return xar_py_num_eq_chain(xar_render_expr_list(args, env, stbl, lang, nullptr), nullptr);
  } else if (al_truthy(xar_cmp_head_p(hn)) && (n >= int64_t{2})) {
    return xar_render_infix_raw(hn, args, env, stbl, lang);
  } else {
    return nullptr;
  }
}

/// Render EXPR as a host-language boolean condition with Alien truthiness.
[[nodiscard]] AlVal xar_render_cond(auto expr, auto env, auto stbl, auto lang) {
  const auto hn = al_if((al_is_pair(expr) && al_is_sym(al_head(expr))), [&]() { return al_str(al_head(expr)); }, [&]() { return ""; });
  const auto local = (!(al_is_null(al_get(xar_env_rmap(env), hn))));
  const auto args = al_if(al_is_pair(expr), [&]() { return al_tail(expr); }, [&]() { return nullptr; });
  const auto n = xar_proper_list_len(args);
  if (al_truthy(xar_t18_predicate_p(expr))) {
    return xar_t18_expr(expr, env, stbl, lang);
  } else if ((!al_truthy(local)) && al_equal(hn, "not") && (n == int64_t{1})) {
    return xar_not_str(xar_render_cond(al_head(args), env, stbl, lang), lang);
  } else if ((!al_truthy(local)) && al_truthy(xar_str_eq2(hn, "and", "or")) && (n >= int64_t{2})) {
    return xar_fmt_bin_chain(
      xar_render_cond_list(args, env, stbl, lang, nullptr),
      xar_cond_op(hn, lang),
      xar_lang_unit(lang),
      int64_t{96}
    );
  } else {
    const auto rb = al_if(((!al_truthy(local)) && al_is_pair(expr) && al_is_sym(al_head(expr))), [&]() { return xar_render_raw_bool_call(hn, args, n, env, stbl, lang); }, [&]() { return nullptr; });
    if (!al_is_null(rb)) {
      return rb;
    } else {
      const auto s = xar_render_expr(expr, env, stbl, lang);
      if (al_truthy(xar_static_bool_p(expr, env))) {
        return s;
      } else {
        return xar_truthy_call(s, lang);
      }
    }
  }
}

/// Return true for side-effect-free atomic expressions safe to duplicate in a conditional `or`
/// expression.
[[nodiscard]] AlVal xar_atom_expr_p(auto e) {
  return (al_is_sym(e) ||
    al_is_int(e) ||
    al_is_f64(e) ||
    al_is_str(e) ||
    al_is_null(e) ||
    al_eq(e, true));
}

/// Check whether every operand of an `and`/`or` chain statically produces only `t`/`nil`.
[[nodiscard]] AlVal xar_all_static_bool_p(auto xs, auto env) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_truthy(xar_static_bool_p(al_head(xs), env))) {
    return xar_all_static_bool_p(al_tail(xs), env);
  } else {
    return nullptr;
  }
}

/// Format a single-branch conditional expression inline when short, or across indented lines when long or multi-line.
[[nodiscard]] std::string xar_fmt_cond_expr(std::string fc, std::string thn, std::string els, std::string lang) {
  const auto u = xar_lang_unit(lang);
  const auto inline_ = xar_lang_case(
    lang,
    al_cat("(", thn, " if ", fc, " else ", els, ")"),
    al_cat("(", fc, " ? ", thn, " : ", els, ")"),
    al_cat("(if ", fc, " { ", thn, " } else { ", els, " })")
  );
  if ((al_len(inline_) <= int64_t{96}) &&
    (al_string_find(inline_, "\n", int64_t{0}) < int64_t{0})) {
    return inline_;
  } else {
    return xar_lang_case(
      lang,
      al_cat("(\n", u, xar_indent_cont(thn, u), "\n", u, "if ", xar_indent_cont(fc, u), "\n", u, "else ", xar_indent_cont(els, u), "\n)"),
      al_cat("(\n", u, xar_indent_cont(fc, u), "\n", u, u, "? ", xar_indent_cont(thn, al_cat(u, u)), "\n", u, u, ": ", xar_indent_cont(els, al_cat(u, u)), "\n)"),
      al_cat("if ", xar_indent_cont(fc, u), " {\n", u, xar_indent_cont(thn, u), "\n} else {\n", u, xar_indent_cont(els, u), "\n}")
    );
  }
}

/// Find the index right after the last non-static-bool operand in an `and`/`or` list (O(N), tail-recursive).
// local
[[nodiscard]] int64_t xar_andor_bool_tail_start(auto xs, auto env, int64_t idx, int64_t last_nb) {
  if (!al_is_pair(xs)) {
    return al_fx_add(last_nb, int64_t{1});
  } else {
    const auto nxt = (al_truthy(xar_static_bool_p(al_head(xs), env)) ? last_nb : idx);
    return xar_andor_bool_tail_start(al_tail(xs), env, al_fx_add(idx, int64_t{1}), nxt);
  }
}

/// Tail-recursively collect `and`/`or` wrapper frames left-to-right and assemble them in O(N).
// local
[[nodiscard]] std::string xar_render_andor_collect(auto hn, auto args, auto env, auto stbl, auto lang, int64_t idx, int64_t bt_start, auto frames) {
  const auto first = al_head(args);
  const auto rest = al_tail(args);
  if (!al_is_pair(rest)) {
    return xar_andor_chain(frames, xar_render_expr(first, env, stbl, lang), lang);
  } else {
    const auto first_bool = xar_static_bool_p(first, env);
    const auto fr = [&]() -> AlVal {
      if (idx >= bt_start) {
        return std::vector<AlVal>{
          al_sym("bool"),
          xar_render_expr(first, env, stbl, lang),
          xar_cond_op(hn, lang),
        };
      } else if (al_truthy(first_bool) && al_equal(hn, "and")) {
        return std::vector<AlVal>{
          al_sym("and"),
          xar_render_cond(first, env, stbl, lang),
          xar_lit_nil(lang),
        };
      } else if (al_truthy(first_bool) && al_equal(hn, "or")) {
        return std::vector<AlVal>{
          al_sym("or-cond"),
          xar_render_cond(first, env, stbl, lang),
          xar_lit_true(lang),
        };
      } else if (al_equal(hn, "and")) {
        return std::vector<AlVal>{
          al_sym("and"),
          xar_truthy_call(xar_render_expr(first, env, stbl, lang), lang),
          xar_lit_nil(lang),
        };
      } else if (al_truthy(xar_atom_expr_p(first))) {
        const auto fs = xar_render_expr(first, env, stbl, lang);
        return std::vector<AlVal>{al_sym("or-cond"), xar_truthy_call(fs, lang), fs};
      } else {
        return std::vector<AlVal>{
          al_sym("or-fn"),
          xar_render_expr(first, env, stbl, lang),
          xar_lang_case(lang, "lambda: ", "() => ", "|| "),
        };
      }
    }();
    return xar_render_andor_collect(
      hn,
      rest,
      env,
      stbl,
      lang,
      al_fx_add(idx, int64_t{1}),
      bt_start,
      al_cons(fr, frames)
    );
  }
}

/// Render Alien `and`/`or` forms preserving short-circuiting and value-returning semantics for 0, 1, and multi-argument calls.
[[nodiscard]] AlVal xar_render_andor(auto hn, auto args, auto env, auto stbl, auto lang) {
  const auto fargs = xar_flatten_andor_args(hn, args, env);
  if (!al_is_pair(fargs)) {
    if (al_equal(hn, "and")) {
      return xar_lit_true(lang);
    } else {
      return xar_lit_nil(lang);
    }
  } else if (!al_is_pair(al_tail(fargs))) {
    return xar_render_expr(al_head(fargs), env, stbl, lang);
  } else {
    return xar_render_andor_collect(
      hn,
      fargs,
      env,
      stbl,
      lang,
      int64_t{0},
      xar_andor_bool_tail_start(fargs, env, int64_t{0}, int64_t{-1}),
      nullptr
    );
  }
}

/// Wrap a rendered integer expression to the 61-bit fixnum range.
[[nodiscard]] AlVal xar_fx_wrap(auto s) {
  return al_cat("al_wrap(", s, ")");
}

/// Identify fixnum arithmetic/shift ops (`fx+`, `fx-`, `fx*`, `fx/`, `fxshl`) whose result must wrap
/// to signed 61-bit range.
[[nodiscard]] AlVal xar_fx_wrap_op_p(auto hn) {
  return xar_pjtr_m_str_in(hn, "fx+", "fx-", "fx*", "fx/", "fxshl");
}

/// Master list of `al_*` semantics helpers and `sym` whose calls trigger conditional prelude emission
/// and identifier reservation.
[[nodiscard]] AlVal xar_helper_names() {
  return al_list(
    "al_truthy",
    "al_bool",
    "al_num_eq",
    "al_or",
    "al_eq",
    "al_equal",
    "al_at",
    "al_vec_ref",
    "al_map_get_or",
    "al_map_fold",
    "al_vec_get_or",
    "al_list_head_or",
    "al_f64_fma",
    "al_f32_fma",
    "al_f64_floor",
    "al_f64_ceil",
    "al_f64_trunc",
    "al_f16_widen",
    "al_f16_narrow",
    "al_soft_fma",
    "al_round_f32",
    "al_div",
    "al_mod",
    "al_wrap",
    "al_len",
    "al_sub",
    "al_bytes",
    "al_int",
    "al_idx",
    "al_str",
    "sym",
    "raise_err"
  );
}

/// Scan rendered output for `<helper>(` occurrences to emit only the prelude helpers actually
/// referenced.
[[nodiscard]] AlVal xar_helpers_used_loop(auto hs, auto body, auto acc) {
  if (al_is_null(hs)) {
    return al_reverse(acc);
  } else {
    return xar_helpers_used_loop(
      al_tail(hs),
      body,
      al_if(al_truthy(xar_str_contains_p(body, al_cat(al_head(hs), "("))), [&]() { return al_cons(al_head(hs), acc); }, [&]() { return acc; })
    );
  }
}

/// Emit Python implementations of the referenced `al_*` and `sym` helpers preserving Alien truthiness,
/// byte strings, and 61-bit wrap.
[[nodiscard]] AlVal xar_prelude_py(auto used) {
  return xar_pjtr_m_prelude(
    used,
    "sym"(al_cat("class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)\n", "    __slots__ = (\"name\",)\n", "    def __init__(self, name): self.name = name\n", "    def __repr__(self): return self.name\n", "_al_syms = {}\n", "def sym(s): return _al_syms.setdefault(s, _AlSym(s))\n")),
    "raise_err"("class AlienError(RuntimeError): pass\ndef raise_err(message): raise AlienError(message)\n"),
    "al_truthy"("def al_truthy(x): return x is not None and x is not False  # only nil is false (0, \"\", [] are true)\n"),
    "al_bool"("def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)\n"),
    "al_num_eq"("def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)\n"),
    "al_or"("def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand\n"),
    "al_eq"(al_cat("def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None\n", "    if a is b: return True\n", "    if (a is None or a is False) and (b is None or b is False): return True\n", "    return True if (type(a) is int and type(b) is int and a == b) else None\n")),
    "al_equal"(al_cat("def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None\n", "    if (a is None or a is False) and (b is None or b is False): return True\n", "    if type(a) is not type(b): return None\n", "    if type(a) is float: return True if a == b else None\n", "    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None\n", "    if isinstance(a, dict):\n", "        if len(a) != len(b): return None\n", "        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}\n", "        for k, v in a.items():\n", "            hit = bm.get((type(k), k))\n", "            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None\n", "        return True\n", "    if hasattr(a, \"__dataclass_fields__\"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None\n", "    return True if (a is b or a == b) else None\n")),
    "al_div"(al_cat("def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error\n", "    if type(a) is int and type(b) is int: return a // b\n", "    if type(a) is float and type(b) is float:\n", "        if b == 0.0:\n", "            if a == 0.0 or a != a: return float(\"nan\")\n", "            return float(\"-inf\") if ((a < 0.0) != (str(b) == \"-0.0\")) else float(\"inf\")\n", "        return a / b\n", "    raise TypeError(\"Cannot mix integer and float operands\")\n")),
    "al_int"(al_cat("def al_int(x):  # int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; \"12abc\" -> 12, \"abc\" -> 0)\n", "    if type(x) is int: return x\n", "    if type(x) is float:\n", "        if x != x or x == float(\"inf\") or x == float(\"-inf\"): raise ValueError(\"int of a non-finite float\")\n", "        return int(x)\n", "    if type(x) is str:\n", "        i, n = 0, len(x)\n", "        while i < n and x[i] in \" \\t\\n\\r\": i += 1\n", "        j = i + 1 if i < n and x[i] in \"+-\" else i\n", "        k = j\n", "        while k < n and \"0\" <= x[k] <= \"9\": k += 1\n", "        return int(x[i:k]) if k > j else 0\n", "    raise TypeError(\"int: unsupported operand\")\n")),
    "al_at"(al_cat("def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)\n", "    if v is None: return None\n", "    return v.encode(\"utf-8\", \"surrogateescape\")[i] if isinstance(v, str) else v[i]\n")),
    "al_len"(al_cat("def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count\n", "    return 0 if v is None else (len(v.encode(\"utf-8\", \"surrogateescape\")) if isinstance(v, str) else len(v))\n")),
    "al_sub"(al_cat("def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes\n", "    if not isinstance(s, str): return s[i:j]\n", "    return s.encode(\"utf-8\", \"surrogateescape\")[i:j].decode(\"utf-8\", \"surrogateescape\")\n")),
    "al_vec_ref"("def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error\n"),
    "al_map_get_or"(al_cat("def al_map_get_or(m, k, d):  # preserves nil values when key is present\n", "    if not isinstance(m, dict): raise TypeError(\"map-get-or: expected map\")\n", "    return m[k] if k in m else d\n")),
    "al_map_fold"(al_cat("def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry\n", "    if not callable(fn): raise TypeError(\"map-fold: expected function\")\n", "    if not isinstance(m, dict): raise TypeError(\"map-fold: expected map\")\n", "    acc = init\n", "    for k, v in m.items(): acc = fn(acc, k, v)\n", "    return acc\n")),
    "al_vec_get_or"(al_cat("def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default\n", "    if not isinstance(v, list): raise TypeError(\"vec-get-or: expected vec\")\n", "    if type(i) is not int: raise TypeError(\"index must be an integer\")\n", "    k = i + len(v) if i < 0 else i\n", "    return v[k] if 0 <= k < len(v) else d\n")),
    "al_list_head_or"(al_cat("def al_list_head_or(xs, d):  # head of list or default when empty\n", "    if xs is None: return d\n", "    if not isinstance(xs, (list, tuple)): raise TypeError(\"list-head-or: expected list\")\n", "    return d if len(xs) == 0 else xs[0]\n")),
    "al_wrap"("def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits\n")
  );
}

/// Emit JS or TypeScript implementations of the referenced `al_*` and `sym` helpers (BigInt
/// arithmetic, UTF-8 byte strings, structural `equal`).
[[nodiscard]] AlVal xar_prelude_js(auto used, auto ts) {
  const auto a = (al_truthy(ts) ? ": any" : "");
  const auto r = (al_truthy(ts) ? ": any" : "");
  return al_cat(al_if(al_has(used, "sym"), [&]() { return al_cat("const sym = (s", (al_truthy(ts) ? ": string" : ""), ")", (al_truthy(ts) ? ": symbol" : ""), " => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name\n"); }, [&]() { return ""; }), al_if(al_has(used, "al_str"), [&]() { return al_cat("const al_str = (x", a, ")", (al_truthy(ts) ? ": string" : ""), " => (typeof x === \"symbol\" ? (Symbol.keyFor(x) ?\? x.description ?\? \"\") : (x === null ? \"nil\" : (x === true ? \"t\" : (x === false ? \"nil\" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n\n"); }, [&]() { return ""; }), al_if(al_has(used, "al_truthy"), [&]() { return al_cat("const al_truthy = (x", a, ") => x !== null && x !== undefined && x !== false; // only nil is false (0, \"\", [] are true)\n"); }, [&]() { return ""; }), al_if(al_has(used, "al_bool"), [&]() { return al_cat("const al_bool = (x", a, ")", r, " => (x ? true : null); // Alien predicates return true or null (nil)\n"); }, [&]() { return ""; }), al_if(al_has(used, "al_or"), [&]() { return al_cat("const al_or = (a", a, ", b", a, ") => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand\n"); }, [&]() { return ""; }), al_if(al_has(used, "al_eq"), [&]() { return al_cat("const al_eq = (a", a, ", b", a, ")", r, " => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)\n"); }, [&]() { return ""; }), al_if(al_has(used, "al_equal"), [&]() { return al_cat("function al_equal(a", a, ", b", a, ")", r, " { // equal: structural (NaN != NaN even in shared containers); returns true or null\n", "  if (a === null || typeof a !== \"object\") return a === b ? true : null;\n", "  if (b === null || typeof b !== \"object\") return null;\n", "  if (Array.isArray(a) !== Array.isArray(b)) return null;\n", "  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;\n", "  if (a.constructor !== b.constructor) return null;\n", "  const ka = Object.keys(a), kb = Object.keys(b);\n", "  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;\n", "}\n"); }, [&]() { return ""; }), al_if((al_has(used, "al_at") || al_has(used, "al_len") || al_has(used, "al_sub")), [&]() { return al_cat("function al_bytes(s", a, ")", r, " { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF\n", "  const out", (al_truthy(ts) ? ": number[]" : ""), " = [];\n", "  for (const ch of s) {\n", "    const c = ch.codePointAt(0)", (al_truthy(ts) ? "!" : ""), ";\n", "    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);\n", "    else for (const b of new TextEncoder().encode(ch)) out.push(b);\n", "  }\n", "  return Uint8Array.from(out);\n", "}\n"); }, [&]() { return ""; }), [&]() -> AlVal {
    if (al_has(used, "al_idx") ||
      al_has(used, "al_at") ||
      al_has(used, "al_sub") ||
      al_has(used, "al_vec_ref") ||
      al_has(used, "al_vec_get_or")) {
      return al_cat("function al_idx(i", a, ")", (al_truthy(ts) ? ": number" : ""), " { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien\n", "  if (typeof i !== \"bigint\") throw new TypeError(\"index must be an integer\");\n", "  return Number(i);\n", "}\n");
    } else {
      return "";
    }
  }(), al_if(al_has(used, "al_at"), [&]() { return al_cat("function al_at(v", a, ", i", a, ")", r, " { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)\n", "  if (v === null) return null;\n", "  const b = typeof v === \"string\" ? al_bytes(v) : v; // strings are byte strings (UTF-8)\n", "  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);\n", "  if (k < 0 || k >= b.length) throw new Error(\"Index out of bounds\");\n", "  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt\n", "}\n"); }, [&]() { return ""; }), al_if(al_has(used, "al_len"), [&]() { return al_cat("function al_len(v", a, ")", r, " { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)\n", "  if (v === null) return 0n;\n", "  return BigInt(typeof v === \"string\" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));\n", "}\n"); }, [&]() { return ""; }), al_if(al_has(used, "al_sub"), [&]() { return al_cat("function al_sub(s", a, ", i", a, ", j", a, ")", r, " { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)\n", "  if (typeof s !== \"string\") return s.slice(al_idx(i), al_idx(j));\n", "  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));\n", "}\n"); }, [&]() { return ""; }), al_if(al_has(used, "al_vec_ref"), [&]() { return al_cat("function al_vec_ref(v", a, ", i", a, ")", r, " { // negative i counts from the end; out of range is an error\n", "  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);\n", "  if (k < 0 || k >= v.length) throw new Error(\"Index out of bounds\");\n", "  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt\n", "}\n"); }, [&]() { return ""; }), al_if(al_has(used, "al_map_get_or"), [&]() { return al_cat("function al_map_get_or(m", a, ", k", a, ", d", a, ")", r, " { // preserves nil values when key is present\n", "  if (!(m instanceof Map)) throw new TypeError(\"map-get-or: expected map\");\n", "  return m.has(k) ? m.get(k) : d;\n", "}\n"); }, [&]() { return ""; }), al_if(al_has(used, "al_map_fold"), [&]() { return al_cat("function al_map_fold(fn", a, ", init", a, ", m", a, ")", r, " { // unordered fold calling fn(acc, k, v) for each entry\n", "  if (typeof fn !== \"function\") throw new TypeError(\"map-fold: expected function\");\n", "  if (!(m instanceof Map)) throw new TypeError(\"map-fold: expected map\");\n", "  let acc = init;\n", "  for (const [k, v] of m.entries()) acc = fn(acc, k, v);\n", "  return acc;\n", "}\n"); }, [&]() { return ""; }), al_if(al_has(used, "al_vec_get_or"), [&]() { return al_cat("function al_vec_get_or(v", a, ", i", a, ", d", a, ")", r, " { // negative i counts from the end; out of range returns default\n", "  if (!Array.isArray(v)) throw new TypeError(\"vec-get-or: expected vec\");\n", "  const idx = al_idx(i);\n", "  const k = idx < 0 ? v.length + idx : idx;\n", "  return (k >= 0 && k < v.length) ? v[k] : d;\n", "}\n"); }, [&]() { return ""; }), al_if(al_has(used, "al_list_head_or"), [&]() { return al_cat("function al_list_head_or(xs", a, ", d", a, ")", r, " { // head of list or default\n", "  if (xs === null || xs === undefined) return d;\n", "  if (!Array.isArray(xs)) throw new TypeError(\"list-head-or: expected list\");\n", "  return xs.length === 0 ? d : xs[0];\n", "}\n"); }, [&]() { return ""; }), al_if(al_has(used, "al_int"), [&]() { return al_cat("function al_int(x", a, ")", r, " { // int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; \"12abc\" -> 12, \"abc\" -> 0)\n", "  if (typeof x === \"bigint\") return x;\n", "  if (typeof x === \"number\") { if (!Number.isFinite(x)) throw new RangeError(\"int of a non-finite float\"); return BigInt(Math.trunc(x)); }\n", "  if (typeof x === \"string\") { const m = /^[ \\t\\n\\r]*([+-]?[0-9]+)/.exec(x); return m ? BigInt(m[1]) : 0n; }\n", "  throw new TypeError(\"int: unsupported operand\");\n", "}\n"); }, [&]() { return ""; }), al_if(al_has(used, "al_div"), [&]() { return al_cat("function al_div(a", a, ", b", a, ")", r, " { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error\n", "  if (typeof a === \"bigint\" && typeof b === \"bigint\") {\n", "    if (b === 0n) throw new Error(\"division by zero\");\n", "    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;\n", "  }\n", "  if (typeof a === \"number\" && typeof b === \"number\") return a / b;\n", "  throw new TypeError(\"Cannot mix integer and float operands\");\n", "}\n"); }, [&]() { return ""; }), al_if(al_has(used, "al_mod"), [&]() { return al_cat("function al_mod(a", a, ", b", a, ")", r, " { // integer floored modulo: result has the sign of b\n", "  if (typeof a !== \"bigint\" || typeof b !== \"bigint\") throw new TypeError(\"mod expects integer operands\");\n", "  if (b === 0n) throw new Error(\"division by zero\");\n", "  const m = a % b;\n", "  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;\n", "}\n"); }, [&]() { return ""; }), al_if(al_has(used, "al_wrap"), [&]() { return al_cat("const al_wrap = (x", a, ")", r, " => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)\n"); }, [&]() { return ""; }));
}

/// Emit Rust semantics comments, the `AlienTruthy` truthiness rule behind `al_truthy`/`al_or`, and the
/// `al_div`/`al_mod`/`al_wrap` helpers for any `al_*` calls present in the view.
[[nodiscard]] AlVal xar_prelude_rust(auto used) {
  return al_cat([&]() -> AlVal {
    if (al_has(used, "al_truthy") ||
      al_has(used, "al_or") ||
      al_has(used, "al_eq") ||
      al_has(used, "al_equal") ||
      al_has(used, "al_at") ||
      al_has(used, "al_vec_ref") ||
      al_has(used, "al_map_get_or") ||
      al_has(used, "al_map_fold") ||
      al_has(used, "al_vec_get_or") ||
      al_has(used, "al_list_head_or")) {
      return al_cat("// al_truthy(v): false only for nil (0, \"\", empty vec are true); al_or(a, f): first non-nil\n", "// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end\n", "// al_vec_ref(v, i): negative i counts from the end, out of range is an error\n", "// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default\n");
    } else {
      return "";
    }
  }(), al_if(al_has(used, "al_truthy"), [&]() { return al_cat("pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value\n", "impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }\n", "impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None\n", "impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien\n", "impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }\n", "impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }\n", "macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }\n", "alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);\n", "fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }\n"); }, [&]() { return ""; }), al_if(al_has(used, "al_or"), [&]() { return "fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand\n"; }, [&]() { return ""; }), al_if(al_has(used, "al_vec_ref"), [&]() { return "fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }\n"; }, [&]() { return ""; }), al_if(al_has(used, "al_div"), [&]() { return "fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored\n"; }, [&]() { return ""; }), al_if(al_has(used, "al_mod"), [&]() { return "fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored\n"; }, [&]() { return ""; }), al_if(al_has(used, "al_wrap"), [&]() { return "fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits\n"; }, [&]() { return ""; }));
}

/// Definitions for exactly the al_* helpers that BODY calls (empty when none).
/// Remove a specific helper name from a used-helper list (used to omit `sym` from Rust preludes).
[[nodiscard]] AlVal xar_drop_name(auto xs, auto n) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(al_head(xs), n)) {
    return xar_drop_name(al_tail(xs), n);
  } else {
    return al_cons(al_head(xs), xar_drop_name(al_tail(xs), n));
  }
}

/// Emit the minimal prelude block defining every `al_*`/`sym` helper called in the rendered body,
/// including transitive dependencies.
[[nodiscard]] AlVal xar_render_prelude(auto body, auto lang) {
  const auto names0 = xar_helpers_used_loop(xar_helper_names(), body, nullptr);
  const auto names1 = al_if((al_equal(lang, "py") && al_truthy(xar_str_contains_p(body, "_AlSym"))), [&]() { return al_cons("sym", names0); }, [&]() { return names0; });
  const auto names = al_if(al_equal(lang, "rust"), [&]() { return xar_drop_name(names1, "sym"); }, [&]() { return names1; });
  const auto t15_pre = xar_t15_pjtr_prelude(body, lang);
  const auto t21_pre = xar_t21_pjtr_prelude(body, lang);
  if (al_is_null(names)) {
    return al_cat(t15_pre, t21_pre);
  } else {
    const auto nset = xar_list_to_set(names);
    const auto used0 = al_if(al_has(nset, "al_or"), [&]() { return al_put(nset, "al_truthy", true); }, [&]() { return nset; });
    const auto used = [&]() -> AlVal {
      if (al_has(used0, "al_at") ||
        al_has(used0, "al_sub") ||
        al_has(used0, "al_vec_ref") ||
        al_has(used0, "al_vec_get_or")) {
        return al_put(used0, "al_idx", true);
      } else {
        return used0;
      }
    }();
    const auto cmt = (al_equal(lang, "py") ? "# " : "// ");
    const auto code = [&]() -> AlVal {
      if (al_equal(lang, "py")) {
        return xar_prelude_py(used);
      } else if (al_equal(lang, "js")) {
        return xar_prelude_js(used, nullptr);
      } else if (al_equal(lang, "ts")) {
        return xar_prelude_js(used, true);
      } else {
        return xar_prelude_rust(used);
      }
    }();
    return al_cat(t15_pre, t21_pre, cmt, "Alien semantics helpers used below\n", code, xar_pjtr_fpx_prelude(used, lang));
  }
}

/// Parenthesize negative literals or unbracketed compound expressions before attaching method/indexing
/// suffixes.
[[nodiscard]] AlVal xar_wrap_recv(auto s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return "()";
  } else {
    const auto c0 = al_at_c<0>(s);
    if ((c0 == int64_t{45}) ||
      (al_truthy(xar_str_contains_p(s, " ")) &&
        (!(al_truthy(xar_balanced_wrap_p(s, int64_t{40}, int64_t{41})))) &&
        (!(al_truthy(xar_balanced_wrap_p(s, int64_t{91}, int64_t{93})))))) {
      return al_cat("(", s, ")");
    } else {
      return s;
    }
  }
}

/// Host literal for an f64: finite values print as their shortest round-trip text; +-inf (an overflowing literal such
/// as 1e999) and NaN have no bare-text form in any target language.
[[nodiscard]] AlVal xar_f64_lit(auto x, auto lang) {
  const auto t0 = al_str(x);
  if (!(x == x)) {
    return xar_lang_case(lang, "float('nan')", "NaN", "f64::NAN");
  } else if (al_equal(t0, "inf")) {
    return xar_lang_case(lang, "float('inf')", "Infinity", "f64::INFINITY");
  } else if (al_equal(t0, "-inf")) {
    return xar_lang_case(lang, "(-float('inf'))", "(-Infinity)", "f64::NEG_INFINITY");
  } else {
    return t0;
  }
}

/// Render an integer or f64 literal using BigInt `n` suffixes in JS/TS and finite/NaN/Inf host syntax
/// for floats.
[[nodiscard]] AlVal xar_num_lit(auto x, auto lang) {
  if (al_is_f64(x)) {
    return xar_f64_lit(x, lang);
  } else if (al_equal(lang, "js") || al_equal(lang, "ts")) {
    return xar_render_int_lit(x, lang);
  } else {
    return al_str(x);
  }
}

/// Return true only for finite `f64` values (excluding NaN, `inf`, and `-inf`) that are valid in
/// native match/case patterns.
[[nodiscard]] AlVal xar_finite_f64_p(auto x) {
  return al_and(
    al_is_f64(x),
    [&]() -> AlVal {
      return al_and(
        (x == x),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto s = al_str(x);
            return ((!(al_equal(s, "inf"))) && (!(al_equal(s, "-inf"))));
          }();
        }
      );
    }
  );
}

/// Render a quoted proper list as a host list/vec literal, or fold an improper dotted tail into nested
/// `cons(...)` calls.
[[nodiscard]] AlVal xar_render_quote_list(auto xs, auto lang, auto acc) {
  if (al_is_null(xs)) {
    const auto items = al_reverse(acc);
    return xar_fmt_delim(
      (al_equal(lang, "rust") ? "vec![" : "["),
      "]",
      items,
      xar_lang_unit(lang),
      nullptr,
      int64_t{100}
    );
  } else if (al_is_pair(xs) &&
    (!(al_is_sym(al_head(xs)) && al_eq(al_head(xs), al_sym("__xa_vec_lit"))))) {
    return xar_render_quote_list(
      al_tail(xs),
      lang,
      al_cons(xar_render_quote(al_head(xs), lang), acc)
    );
  } else {
    const auto rhead = xar_render_quote(xs, lang);
    const auto rrev = acc;
    return xar_fold_cons_pair(rrev, rhead);
  }
}

/// Fold reversed leading elements of a dotted pair onto a rendered tail string via nested `cons(head,
/// tail)`.
[[nodiscard]] AlVal xar_fold_cons_pair(auto ritems, auto tail_str) {
  if (al_is_null(ritems)) {
    return tail_str;
  } else {
    return xar_fold_cons_pair(
      al_tail(ritems),
      al_cat("cons(", al_head(ritems), ", ", tail_str, ")")
    );
  }
}

/// Render a scalar quoted Alien datum into Py/JS/TS/Rust syntax.
// local
[[nodiscard]] std::string xar_render_quote_atom(auto q, auto lang) {
  if (al_is_null(q)) {
    return xar_lit_nil(lang);
  } else if (al_eq(q, true)) {
    return xar_lit_true(lang);
  } else if (al_is_int(q)) {
    return xar_render_int_lit(q, lang);
  } else if (al_is_f64(q)) {
    return xar_f64_lit(q, lang);
  } else if (al_is_str(q)) {
    return xar_escape_str(q);
  } else if (al_is_sym(q)) {
    return al_cat("sym(", xar_escape_str(al_str(q)), ")");
  } else {
    return xar_escape_str(al_format_sexp(q));
  }
}

/// Render any quoted Alien datum (nil, bool, int, float, string, interned `sym(...)`, vector, list, or
/// dotted pair) into host syntax iteratively without stack overflow or O(D^3) indentation blowup.
[[nodiscard]] AlVal xar_render_quote(auto q, auto lang) {
  const auto opn = (al_equal(lang, "rust") ? "vec![" : "[");
  const auto u = xar_lang_unit(lang);
  const auto cfg = std::vector<AlVal>{
    opn,
    "]",
    opn,
    "]",
    al_cat(opn, "]"),
    al_sym("cons"),
    "cons(",
    ", ",
    ")",
  };
  return xar_render_quote_iter(
    q,
    [=](auto a) -> AlVal {
      return xar_render_quote_atom(a, lang);
    },
    [=](auto items, [[maybe_unused]] auto _is_vec) -> AlVal {
      return xar_fmt_delim(opn, "]", items, u, nullptr, int64_t{100});
    },
    cfg
  );
}

/// Render a quasiquoted list into host list/vec syntax, expanding top-level splices as `*expr`/`...expr`
/// in Py/JS/TS or `unquote_splicing(expr)` in Rust and improper tails via `cons(...)`.
[[nodiscard]] AlVal xar_render_qq_list(auto xs, auto env, auto stbl, auto lang, auto depth, auto proper, auto acc) {
  if (al_is_null(xs)) {
    const auto inner = al_string_join(al_reverse(acc), ", ");
    if (al_equal(lang, "rust")) {
      return al_cat("vec![", inner, "]");
    } else {
      return al_cat("[", inner, "]");
    }
  } else if (al_is_pair(xs) &&
    (!(al_is_sym(al_head(xs)) && al_eq(al_head(xs), al_sym("__xa_vec_lit"))))) {
    const auto it = al_head(xs);
    const auto el = [&]() -> AlVal {
      if ((depth == int64_t{1}) &&
        al_truthy(proper) &&
        al_is_pair(it) &&
        al_is_sym(al_head(it)) &&
        al_eq(al_head(it), al_sym("unquote-splicing")) &&
        al_is_pair(al_tail(it))) {
        const auto es = xar_render_expr(al_head(al_tail(it)), env, stbl, lang);
        if (al_equal(lang, "py")) {
          return al_cat("*", xar_wrap_recv(es));
        } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
          return al_cat("...", xar_wrap_recv(es));
        } else {
          return al_cat("unquote_splicing(", es, ")");
        }
      } else {
        return xar_render_qq(it, env, stbl, lang, depth);
      }
    }();
    return xar_render_qq_list(al_tail(xs), env, stbl, lang, depth, proper, al_cons(el, acc));
  } else {
    return xar_fold_cons_pair(acc, xar_render_qq(xs, env, stbl, lang, depth));
  }
}

/// Render a quasiquoted template while tracking nesting depth so `unquote`/`unquote-splicing` evaluate
/// only at depth 1 and quoted data never gets misparsed as host code.
[[nodiscard]] AlVal xar_render_qq(auto q, auto env, auto stbl, auto lang, auto depth) {
  if (al_is_null(q) ||
    al_eq(q, true) ||
    al_is_int(q) ||
    al_is_f64(q) ||
    al_is_str(q) ||
    al_is_sym(q)) {
    return xar_render_quote(q, lang);
  } else if (al_is_vec(q)) {
    return xar_render_qq_list(xar_vec_to_list(q), env, stbl, lang, depth, true, nullptr);
  } else if (al_is_pair(q)) {
    if (al_is_sym(al_head(q)) && al_eq(al_head(q), al_sym("unquote")) && al_is_pair(al_tail(q))) {
      if (depth == int64_t{1}) {
        return xar_render_expr(al_head(al_tail(q)), env, stbl, lang);
      } else {
        const auto inner = xar_render_qq(al_head(al_tail(q)), env, stbl, lang, al_fx_sub(depth, int64_t{1}));
        if (al_equal(lang, "rust")) {
          return al_cat("vec![sym(\"unquote\"), ", inner, "]");
        } else {
          return al_cat("[sym(\"unquote\"), ", inner, "]");
        }
      }
    } else if (al_is_sym(al_head(q)) &&
      al_eq(al_head(q), al_sym("unquote-splicing")) &&
      al_is_pair(al_tail(q))) {
      if (depth == int64_t{1}) {
        return al_cat("unquote_splicing(", xar_render_expr(al_head(al_tail(q)), env, stbl, lang), ")");
      } else {
        const auto inner = xar_render_qq(al_head(al_tail(q)), env, stbl, lang, al_fx_sub(depth, int64_t{1}));
        if (al_equal(lang, "rust")) {
          return al_cat("vec![sym(\"unquote-splicing\"), ", inner, "]");
        } else {
          return al_cat("[sym(\"unquote-splicing\"), ", inner, "]");
        }
      }
    } else if (al_is_sym(al_head(q)) && al_eq(al_head(q), al_sym("quasiquote")) && al_is_pair(al_tail(q))) {
      const auto inner = xar_render_qq(al_head(al_tail(q)), env, stbl, lang, al_fx_add(depth, int64_t{1}));
      if (al_equal(lang, "rust")) {
        return al_cat("vec![sym(\"quasiquote\"), ", inner, "]");
      } else {
        return al_cat("[sym(\"quasiquote\"), ", inner, "]");
      }
    } else if (al_is_sym(al_head(q)) && al_eq(al_head(q), al_sym("__xa_vec_lit"))) {
      return xar_render_qq_list(
        al_tail(q),
        env,
        stbl,
        lang,
        depth,
        xar_proper_list_p(al_tail(q)),
        nullptr
      );
    } else {
      return xar_render_qq_list(q, env, stbl, lang, depth, xar_proper_list_p(q), nullptr);
    }
  } else {
    return xar_escape_str(al_format_sexp(q));
  }
}

/// Render a list of argument expressions into host syntax strings in evaluation order.
[[nodiscard]] AlVal xar_render_expr_list(auto xs, auto env, auto stbl, auto lang, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(xs)) {
    return xar_render_expr_list(
      al_tail(xs),
      env,
      stbl,
      lang,
      al_cons(xar_render_expr(al_head(xs), env, stbl, lang), acc)
    );
  } else {
    return al_reverse(al_cons(xar_render_expr(xs, env, stbl, lang), acc));
  }
}

/// Map arithmetic, bitwise, comparison, and boolean builtins to their target-language infix operator
/// token.
[[nodiscard]] AlVal xar_infix_op(auto hn, auto lang) {
  return xar_pjtr_m_str_case(
    hn,
    ("+"("fx+", "f64+"))("+"),
    ("-"("fx-", "f64-"))("-"),
    ("*"("fx*", "f64*"))("*"),
    "/"("fx/")((al_equal(lang, "py") ? "//" : "/")),
    "f64/"("/"),
    "mod"("fxmod")("%"),
    "fxand"("&"),
    "fxor"("|"),
    "fxxor"("^"),
    "fxshl"("<<"),
    "fxshr"(">>"),
    ("<"("fx<", "f64<"))("<"),
    ("<="("fx<=", "f64<="))("<="),
    (">"("fx>", "f64>"))(">"),
    (">="("fx>=", "f64>="))(">="),
    ("="("fx=", "f64=", "eq", "equal"))((al_truthy(xar_str_eq2(lang, "js", "ts")) ? "===" : "==")),
    "and"((al_equal(lang, "py") ? "and" : "&&")),
    "or"((al_equal(lang, "py") ? "or" : "||")),
    else_(nullptr)
  );
}

/// Render an infix operator expression and apply 61-bit `al_wrap` when the head is a wrapping fixnum
/// op.
[[nodiscard]] AlVal xar_render_infix(auto hn, auto args, auto env, auto stbl, auto lang) {
  const auto s = xar_render_infix_raw(hn, args, env, stbl, lang);
  if (al_truthy(xar_fx_wrap_op_p(hn)) && (xar_proper_list_len(args) >= int64_t{1})) {
    return xar_fx_wrap(s);
  } else {
    return s;
  }
}

/// Left-fold a floored helper call: (/ a b c) -> al_div(al_div(a, b), c)
[[nodiscard]] AlVal xar_render_helper_fold(auto fn, auto vals, auto acc) {
  if (al_is_null(vals)) {
    return acc;
  } else {
    return xar_render_helper_fold(
      fn,
      al_tail(vals),
      al_cat(fn, "(", acc, ", ", al_head(vals), ")")
    );
  }
}

/// Expand a 3+ operand comparison into pairwise `&&` conjunctions for JS/TS/Rust (Rust forbids chained `<`; JS/TS mis-evaluate them).
// local
[[nodiscard]] std::string xar_render_cmp_chain(std::string op, auto vals, auto acc) {
  if (al_is_null(vals) || al_is_null(al_tail(vals))) {
    return al_cat("(", al_string_join(al_reverse(acc), " && "), ")");
  } else {
    return xar_render_cmp_chain(
      op,
      al_tail(vals),
      al_cons(al_cat("(", al_head(vals), " ", op, " ", al_head(al_tail(vals)), ")"), acc)
    );
  }
}

/// Render 0-ary identity, unary negation/pass-through, or n-ary parenthesized infix chains for
/// operator builtins.
[[nodiscard]] AlVal xar_render_infix_raw(auto hn, auto args, auto env, auto stbl, auto lang) {
  const auto op = xar_infix_op(hn, lang);
  const auto n = xar_proper_list_len(args);
  if (n == int64_t{0}) {
    return xar_pjtr_m_str_case(
      hn,
      "+"("fx+")(xar_render_int_lit(int64_t{0}, lang)),
      "f64+"("0.0"),
      "*"("fx*")(xar_render_int_lit(int64_t{1}, lang)),
      "f64*"("1.0"),
      "and"(xar_lit_true(lang)),
      "or"(xar_lit_nil(lang)),
      else_(al_cat(xar_sanitize_ident(hn, lang, xar_env_kw(env)), "()"))
    );
  } else if (n == int64_t{1}) {
    const auto a0 = xar_render_expr(al_head(args), env, stbl, lang);
    if (al_truthy(xar_pjtr_m_str_in(hn, "-", "fx-", "f64-"))) {
      return al_cat("(-", xar_wrap_recv(a0), ")");
    } else if (al_truthy(xar_pjtr_m_str_in(hn, "+", "fx+", "f64+", "*", "fx*", "f64*", "and", "or"))) {
      return a0;
    } else {
      return al_cat(xar_sanitize_ident(hn, lang, xar_env_kw(env)), "(", a0, ")");
    }
  } else if (al_truthy(xar_str_eq2(hn, "fxshl", "fxshr")) && (n == int64_t{2})) {
    const auto a0 = xar_render_expr(al_head(args), env, stbl, lang);
    const auto a1_ast = al_head(al_tail(args));
    const auto a1 = xar_render_expr(a1_ast, env, stbl, lang);
    const auto rhs = al_if((al_is_int(a1_ast) && (a1_ast >= int64_t{0}) && (a1_ast <= int64_t{63})), [&]() { return a1; }, [&]() { return al_cat("(", a1, " & ", xar_render_int_lit(int64_t{63}, lang), ")"); });
    return al_cat("(", a0, " ", op, " ", rhs, ")");
  } else if (al_truthy(xar_cmp_head_p(hn)) && (n >= int64_t{3}) && (!(al_equal(lang, "py")))) {
    return xar_render_cmp_chain(op, xar_render_expr_list(args, env, stbl, lang, nullptr), nullptr);
  } else {
    return al_cat("(", al_string_join(xar_render_expr_list(args, env, stbl, lang, nullptr), al_cat(" ", op, " ")), ")");
  }
}

/// Tail-recursively lower a value-position `(cond ...)` into O(N)-assembled host ternary/if-expressions.
// local
[[nodiscard]] std::string xar_render_cond_expr_tail(auto clauses, auto env, auto stbl, auto lang, XarStrlist rev_pfxs, XarStrlist sfxs) {
  if (!al_is_pair(clauses)) {
    return al_bytes_concat(xar_chain_rev_append(rev_pfxs, al_cons(xar_lit_nil(lang), sfxs)));
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return xar_render_cond_expr_tail(rem, env, stbl, lang, rev_pfxs, sfxs);
    } else {
      const auto test = al_head(cl);
      const auto body = al_tail(cl);
      const auto bexpr = [&]() -> AlVal {
        if (al_is_null(body)) {
          return xar_render_expr(test, env, stbl, lang);
        } else if (al_is_null(al_tail(body))) {
          return xar_render_expr(al_head(body), env, stbl, lang);
        } else {
          return xar_render_progn_expr(body, env, stbl, lang);
        }
      }();
      if ((al_eq(test, true) && al_is_null(al_get(xar_env_rmap(env), "t"))) ||
        (al_is_pair(test) &&
          al_eq(al_head(test), al_sym("quote")) &&
          al_eq(al_head(al_tail(test)), true))) {
        return al_bytes_concat(xar_chain_rev_append(rev_pfxs, al_cons(bexpr, sfxs)));
      } else {
        const auto tc = xar_render_cond(test, env, stbl, lang);
        const auto pfx = xar_lang_case(
          lang,
          al_cat("(", bexpr, " if ", tc, " else "),
          al_cat("(", tc, " ? ", bexpr, " : "),
          al_cat("(if ", tc, " { ", bexpr, " } else { ")
        );
        const auto sfx = xar_lang_case(lang, ")", ")", " })");
        return xar_render_cond_expr_tail(
          rem,
          env,
          stbl,
          lang,
          al_cons(pfx, rev_pfxs),
          al_cons(sfx, sfxs)
        );
      }
    }
  }
}

/// Lower a value-position `(cond ...)` into nested host ternary/if-expressions with Alien truthiness.
[[nodiscard]] AlVal xar_render_cond_expr_loop(auto clauses, auto env, auto stbl, auto lang) {
  return xar_render_cond_expr_tail(clauses, env, stbl, lang, nullptr, nullptr);
}

/// Lower a value-position `(progn ...)` into a Python tuple-slice `(...)[-1]`, JS IIFE, or Rust block
/// expression.
[[nodiscard]] AlVal xar_render_progn_expr(auto exprs, auto env, auto stbl, auto lang) {
  if (al_is_null(exprs)) {
    return xar_lit_nil(lang);
  } else if (al_is_null(al_tail(exprs))) {
    return xar_render_expr(al_head(exprs), env, stbl, lang);
  } else {
    return xar_lang_case(
      lang,
      [&]() -> AlVal {
        const auto vals = xar_render_expr_list(exprs, env, stbl, lang, nullptr);
        return al_cat("(", al_string_join(vals, ", "), ")[-1]");
      }(),
      [&]() -> AlVal {
        const auto bstr = xar_render_stmts(exprs, "ret", int64_t{1}, env, stbl, lang, nullptr);
        return al_cat("(() => {\n", bstr, "})()");
      }(),
      [&]() -> AlVal {
        const auto bstr = xar_render_stmts(exprs, "ret", int64_t{1}, env, stbl, lang, nullptr);
        return al_cat("{\n", bstr, "}");
      }()
    );
  }
}

/// Allocate unique Python lambda parameter names for `mv-let`/`bind` targets so duplicate binders stay
/// valid Python.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_py_bind_unique(auto syms, auto env, auto lang, auto acc) {
  if (al_is_null(syms)) {
    return std::make_tuple(al_reverse(acc), env);
  } else {
    const auto [sym, _ht, _ty] = xar_split_let_lhs(al_head(syms));
    const auto [nm, env2] = xar_env_alloc_wild(sym, env, lang, true);
    return xar_py_bind_unique(al_tail(syms), env2, lang, al_cons(nm, acc));
  }
}

/// Evaluate `let` RHS expressions against the outer scope while allocating fresh Python lambda
/// parameters for parallel binding.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_py_let_expr_prep(auto bnds, auto outer_env, auto env, auto stbl, auto acc_ps, auto acc_as) {
  if (al_is_null(bnds)) {
    return std::make_tuple(al_reverse(acc_ps), al_reverse(acc_as), env);
  } else {
    const auto b = al_head(bnds);
    const auto lhs = al_if(al_is_pair(b), [&]() { return al_head(b); }, [&]() { return b; });
    const auto rhs = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_head(al_tail(b)); }, [&]() { return nullptr; });
    const auto rstr = xar_render_expr(rhs, outer_env, stbl, "py");
    const auto [sym, _ht, _ty] = xar_split_let_lhs(lhs);
    const auto [nm, env2] = xar_env_alloc_wild(sym, env, "py", true);
    return xar_py_let_expr_prep(
      al_tail(bnds),
      outer_env,
      env2,
      stbl,
      al_cons(nm, acc_ps),
      al_cons(rstr, acc_as)
    );
  }
}

/// Format an immediately invoked Python lambda inline when short, or across indented lines when long.
[[nodiscard]] std::string xar_py_fmt_iife_lambda(std::string ps_s, std::string body_s, std::string arg_s) {
  const auto inline_ = al_cat("(lambda ", ps_s, ": ", body_s, ")(", arg_s, ")");
  if ((al_len(inline_) <= int64_t{96}) &&
    (al_string_find(inline_, "\n", int64_t{0}) < int64_t{0})) {
    return inline_;
  } else {
    return al_cat("(\n    lambda ", ps_s, ":\n        ", xar_indent_cont(body_s, "        "), "\n)(", xar_indent_cont(arg_s, "    "), ")");
  }
}

/// Tail-recursively peel nested single-form Python expression `(let ...)`/`(let* ...)` chains into O(N) IIFE frames.
// local
[[nodiscard]] std::string xar_py_let_chain_body(auto body, auto env, auto stbl, auto frames) {
  if (al_is_pair(body) &&
    al_is_null(al_tail(body)) &&
    al_is_pair(al_head(body)) &&
    al_is_sym(al_head(al_head(body))) &&
    al_is_pair(al_tail(al_head(body))) &&
    al_is_null(al_get(xar_env_rmap(env), al_str(al_head(al_head(body)))))) {
    const auto e = al_head(body);
    const auto hn = al_str(al_head(e));
    const auto args = al_tail(e);
    const auto bnds = al_head(args);
    const auto ebody = al_if(al_is_null(al_tail(args)), [&]() { return al_list(nullptr); }, [&]() { return al_tail(args); });
    if (al_equal(hn, "let")) {
      return xar_py_let_expr_tail(bnds, ebody, env, stbl, frames);
    } else if (al_equal(hn, "let*")) {
      return xar_py_letstar_expr_tail(bnds, ebody, env, stbl, frames);
    } else {
      return xar_py_iife_chain(frames, xar_render_progn_expr(body, env, stbl, "py"));
    }
  } else {
    return xar_py_iife_chain(frames, xar_render_progn_expr(body, env, stbl, "py"));
  }
}

/// Tail-recursively lower Python expression `(let ...)` onto accumulated IIFE frames.
// local
[[nodiscard]] std::string xar_py_let_expr_tail(auto bnds, auto body, auto env, auto stbl, auto frames) {
  if ((!al_truthy(xar_proper_list_p(bnds))) || al_is_null(bnds)) {
    return xar_py_let_chain_body(body, env, stbl, frames);
  } else {
    const auto [ps, as, env2] = xar_py_let_expr_prep(bnds, env, env, stbl, nullptr, nullptr);
    return xar_py_let_chain_body(
      body,
      env2,
      stbl,
      al_cons(std::vector<AlVal>{al_string_join(ps, ", "), al_string_join(as, ", ")}, frames)
    );
  }
}

/// Lower expression-position `(let ...)` in Python to an immediately invoked lambda preserving
/// parallel binding semantics.
[[nodiscard]] AlVal xar_py_let_expr(auto bnds, auto body, auto env, auto stbl) {
  return xar_py_let_expr_tail(bnds, body, env, stbl, nullptr);
}

/// Tail-recursively lower Python expression `(let* ...)` bindings onto accumulated IIFE frames.
// local
[[nodiscard]] std::string xar_py_letstar_expr_tail(auto bnds, auto body, auto env, auto stbl, auto frames) {
  if (al_is_null(bnds) || (!al_is_pair(bnds))) {
    return xar_py_let_chain_body(body, env, stbl, frames);
  } else {
    const auto b = al_head(bnds);
    const auto lhs = al_if(al_is_pair(b), [&]() { return al_head(b); }, [&]() { return b; });
    const auto rhs = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_head(al_tail(b)); }, [&]() { return nullptr; });
    const auto rstr = xar_render_expr(rhs, env, stbl, "py");
    const auto [sym, _ht, _ty] = xar_split_let_lhs(lhs);
    const auto [nm, env2] = xar_env_alloc_wild(sym, env, "py", true);
    return xar_py_letstar_expr_tail(
      al_tail(bnds),
      body,
      env2,
      stbl,
      al_cons(std::vector<AlVal>{nm, rstr}, frames)
    );
  }
}

/// Lower expression-position `(let* ...)` in Python to nested immediately invoked lambdas preserving
/// sequential scoping.
[[nodiscard]] AlVal xar_py_letstar_expr(auto bnds, auto body, auto env, auto stbl) {
  return xar_py_letstar_expr_tail(bnds, body, env, stbl, nullptr);
}

/// Lower expression-position `(mv-let ...)`/`(bind ...)` in Python via direct call for 1-var or starred tuple unpacking for multi-var.
[[nodiscard]] AlVal xar_py_mvlet_expr(auto vars, auto prod, auto body, auto env, auto stbl) {
  const auto pstr = xar_render_expr(prod, env, stbl, "py");
  if (al_is_null(vars) || (!al_truthy(xar_proper_list_p(vars)))) {
    return al_cat("(", pstr, ", ", xar_render_progn_expr(body, env, stbl, "py"), ")[-1]");
  } else {
    const auto [ps, env2] = xar_py_bind_unique(vars, env, "py", nullptr);
    const auto bstr = xar_render_progn_expr(body, env2, stbl, "py");
    if (al_is_null(al_tail(ps))) {
      return xar_py_fmt_iife_lambda(al_head(ps), bstr, pstr);
    } else {
      return xar_py_fmt_iife_lambda(al_string_join(ps, ", "), bstr, al_cat("*(", pstr, ")"));
    }
  }
}

/// The default clause of `case` is keyed `else` or `t` (`otherwise` is an ordinary key in Alien).
[[nodiscard]] AlVal xar_case_default_p(auto kpat) {
  return (al_eq(kpat, al_sym("else")) || al_eq(kpat, true));
}

/// A clause key of nil is an empty key list: it never matches (Alien `case`). Reject improper key
/// lists cleanly instead of crashing downstream iterators.
[[nodiscard]] AlVal xar_case_keys(auto kpat) {
  if (al_is_null(kpat)) {
    return nullptr;
  } else if (al_is_pair(kpat)) {
    if (al_truthy(xar_proper_list_p(kpat))) {
      return kpat;
    } else {
      throw std::runtime_error(al_str("case clause key list must be a proper list"));
    }
  } else {
    return al_list(kpat);
  }
}

/// Build a Python `or`-chain comparing a `case` key temporary against all keys in a clause (or `False`
/// for an empty key list).
[[nodiscard]] AlVal xar_py_case_key_cond(auto kvar, auto keys, auto env) {
  if (!al_is_pair(keys)) {
    return "False";
  } else {
    const auto checks = xar_py_case_key_checks(kvar, keys, env, nullptr);
    return al_string_join(checks, " or ");
  }
}

/// Build individual `kvar == <quoted-key>` equality checks for a Python expression-mode `case` clause.
[[nodiscard]] AlVal xar_py_case_key_checks(auto kvar, auto keys, auto env, auto acc) {
  if (!al_is_pair(keys)) {
    return al_reverse(acc);
  } else {
    const auto kstr = xar_render_quote(al_head(keys), "py");
    return xar_py_case_key_checks(
      kvar,
      al_tail(keys),
      env,
      al_cons(al_cat("al_equal(", kvar, ", ", kstr, ")"), acc)
    );
  }
}

/// Tail-recursively lower expression-position `(case ...)` in Python into O(N)-assembled ternary chains.
// local
[[nodiscard]] std::string xar_py_case_expr_tail(auto kvar, auto clauses, auto env, auto stbl, XarStrlist rev_pfxs, XarStrlist sfxs) {
  if (!al_is_pair(clauses)) {
    return al_bytes_concat(xar_chain_rev_append(rev_pfxs, al_cons("None", sfxs)));
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return xar_py_case_expr_tail(kvar, rem, env, stbl, rev_pfxs, sfxs);
    } else {
      const auto kpat = al_head(cl);
      const auto body = al_tail(cl);
      const auto bstr = xar_render_progn_expr(body, env, stbl, "py");
      if (al_truthy(xar_case_default_p(kpat))) {
        return al_bytes_concat(xar_chain_rev_append(rev_pfxs, al_cons(bstr, sfxs)));
      } else {
        const auto keys = xar_case_keys(kpat);
        const auto cond_s = xar_py_case_key_cond(kvar, keys, env);
        return xar_py_case_expr_tail(
          kvar,
          rem,
          env,
          stbl,
          al_cons(al_cat("(", bstr, " if ", cond_s, " else "), rev_pfxs),
          al_cons(")", sfxs)
        );
      }
    }
  }
}

/// Lower expression-position `(case ...)` in Python to nested ternary expressions respecting
/// `else`/`t` defaults.
[[nodiscard]] AlVal xar_py_case_expr_loop(auto kvar, auto clauses, auto env, auto stbl) {
  return xar_py_case_expr_tail(kvar, clauses, env, stbl, nullptr, nullptr);
}

/// Format untyped lambda parameters with target-native variadic prefixes (`*xs` in Py, `...xs` in JS/TS).
[[nodiscard]] AlVal xar_fmt_untyped_params(auto ps, auto has_rest, auto lang, auto acc) {
  if (al_is_null(ps)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto nm = al_head(ps);
    const auto is_last = al_is_null(al_tail(ps));
    const auto entry = [&]() -> AlVal {
      if (al_truthy(has_rest) && al_truthy(is_last) && al_equal(lang, "py")) {
        return al_cat("*", nm);
      } else if (al_truthy(has_rest) && al_truthy(is_last) && al_truthy(xar_str_eq2(lang, "js", "ts"))) {
        return al_cat("...", nm);
      } else {
        return nm;
      }
    }();
    return xar_fmt_untyped_params(al_tail(ps), has_rest, lang, al_cons(entry, acc));
  }
}

/// Format TypeScript typed lambda parameters, defaulting untyped parameters to `any` and handling trailing `&rest`.
[[nodiscard]] AlVal xar_fmt_ts_lambda_params(auto pnames, auto ptypes, auto has_rest, auto acc) {
  if (al_is_null(pnames)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto nm = al_head(pnames);
    const auto ty = al_head(ptypes);
    const auto et = al_if(al_is_null(ty), [&]() { return "any"; }, [&]() { return ty; });
    const auto is_rest = al_and(has_rest, [&]() -> AlVal { return al_is_null(al_tail(pnames)); });
    const auto entry = [&]() -> AlVal {
      if (al_truthy(is_rest)) {
        const auto arr = [&]() -> AlVal {
          if (al_truthy(xar_str_contains_p(et, "=>")) ||
            al_truthy(xar_str_contains_p(et, " | ")) ||
            ((al_len(et) >= int64_t{9}) && al_equal(al_sub(et, int64_t{0}, int64_t{9}), "readonly "))) {
            return al_cat("readonly (", et, ")[]");
          } else {
            return al_cat("readonly ", et, "[]");
          }
        }();
        return al_cat("...", nm, ": ", arr);
      } else {
        return al_cat(nm, ": ", et);
      }
    }();
    return xar_fmt_ts_lambda_params(
      al_tail(pnames),
      al_tail(ptypes),
      has_rest,
      al_cons(entry, acc)
    );
  }
}

/// Format Rust closure parameters with optional `: Type` annotations, leaving untyped parameters inferred.
[[nodiscard]] AlVal xar_fmt_rust_lambda_params(auto pnames, auto ptypes, auto has_rest, auto acc) {
  if (al_is_null(pnames)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto nm = al_head(pnames);
    const auto ty = al_head(ptypes);
    const auto is_rest = al_and(has_rest, [&]() -> AlVal { return al_is_null(al_tail(pnames)); });
    const auto entry = [&]() -> AlVal {
      if (al_is_null(ty)) {
        return nm;
      } else if (al_truthy(is_rest)) {
        return al_cat(nm, ": Vec<", ty, ">");
      } else {
        return al_cat(nm, ": ", ty);
      }
    }();
    return xar_fmt_rust_lambda_params(
      al_tail(pnames),
      al_tail(ptypes),
      has_rest,
      al_cons(entry, acc)
    );
  }
}

/// Render an anonymous `(lambda ((x T) y) [-> RetType] body...)` as a Python lambda, JS/TS arrow function, or Rust closure.
[[nodiscard]] AlVal xar_render_lambda_expr(auto params, auto rest, auto env, auto stbl, auto lang) {
  const auto [has_ret, raw_ret, body] = xar_split_defun_body(rest);
  const auto stbl_p = xar_stbl_rust_dyn(stbl, lang);
  const auto [ps, ptys, has_rest, env2] = xar_bind_typed_params_loop(params, env, stbl_p, lang, nullptr, nullptr);
  const auto [ret_ty_expr, _hrp, _rpred] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
    if (al_truthy(has_ret)) {
      return xar_split_ret_refinement_tp(
        raw_ret,
        stbl_p,
        xar_eff_tpset(nullptr, stbl_p),
        xar_env_to_mod_ctx(env)
      );
    } else {
      return std::make_tuple(nullptr, nullptr, nullptr);
    }
  }();
  if (al_equal(lang, "py")) {
    const auto pstr = xar_fmt_untyped_params(ps, has_rest, lang, nullptr);
    const auto bstr = xar_render_progn_expr(body, env2, stbl, lang);
    return al_cat("(lambda ", pstr, ": ", bstr, ")");
  } else if (al_equal(lang, "js")) {
    const auto pstr = xar_fmt_untyped_params(ps, has_rest, lang, nullptr);
    const auto b1 = al_if(al_is_null(body), [&]() { return al_list(nullptr); }, [&]() { return body; });
    const auto bstr = xar_render_stmts(b1, "ret", int64_t{1}, env2, stbl, lang, nullptr);
    return al_cat("((", pstr, ") => {\n", bstr, "})");
  } else if (al_equal(lang, "ts")) {
    const auto typed = al_or(has_ret, [&]() -> AlVal { return xar_any_bounds_p(ptys); });
    const auto pstr = al_if(al_truthy(typed), [&]() { return xar_fmt_ts_lambda_params(ps, ptys, has_rest, nullptr); }, [&]() { return xar_fmt_untyped_params(ps, has_rest, lang, nullptr); });
    const auto rstr = al_if(al_truthy(has_ret), [&]() { return al_cat(": ", xar_render_type_in(ret_ty_expr, "ts", xar_env_kw(env), env2, stbl)); }, [&]() { return ""; });
    const auto b1 = al_if(al_is_null(body), [&]() { return al_list(nullptr); }, [&]() { return body; });
    const auto bstr = xar_render_stmts(
      b1,
      "ret",
      int64_t{1},
      env2,
      xar_t15_pjtr_lambda_tys(stbl, params, "ts"),
      lang,
      nullptr
    );
    return al_cat("((", pstr, ")", rstr, " => {\n", bstr, "})");
  } else {
    const auto typed = al_or(has_ret, [&]() -> AlVal { return xar_any_bounds_p(ptys); });
    const auto pstr = al_if(al_truthy(typed), [&]() { return xar_fmt_rust_lambda_params(ps, ptys, has_rest, nullptr); }, [&]() { return xar_fmt_untyped_params(ps, has_rest, lang, nullptr); });
    const auto rstr = al_if(al_truthy(has_ret), [&]() { return al_cat(" -> ", xar_render_type_in(ret_ty_expr, "rust", xar_env_kw(env), env2, stbl_p)); }, [&]() { return ""; });
    const auto stbl_b = xar_stbl_lambda_tys(stbl, params, "rust");
    const auto b1 = al_if(al_is_null(body), [&]() { return al_list(nullptr); }, [&]() { return body; });
    const auto bstr = xar_render_stmts(b1, "ret", int64_t{1}, env2, stbl_b, lang, nullptr);
    return al_cat("(|", pstr, "|", rstr, " {\n", bstr, "})");
  }
}

/// Lower compound special forms (`let`, `let*`, `mv-let`, `case`, `match`, `recv-match`, `progn`,
/// `cond`, `lambda`, `error`, `catch-return`) in expression position.
[[nodiscard]] AlVal xar_render_compound_expr(auto expr, auto env, auto stbl, auto lang) {
  const auto hd = al_head(expr);
  const auto args = al_tail(expr);
  const auto hn = al_str(hd);
  if (al_truthy(xar_pjtr_m_str_in(
      hn,
      "let",
      "par-let",
      "let*",
      "mv-let",
      "bind",
      "case",
      "match",
      "recv-match"
    )) ||
    al_truthy(xar_monadic_form_p(expr))) {
    const auto bad_arity = al_and(
      (!al_truthy(xar_monadic_form_p(expr))),
      [&]() -> AlVal {
        return (al_truthy(xar_str_eq2(hn, "mv-let", "bind")) ? (!(al_is_pair(args) && al_is_pair(al_tail(args)))) : (!al_is_pair(args)));
      }
    );
    if (al_truthy(bad_arity)) {
      return xar_lit_nil(lang);
    } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
      const auto bstr = xar_render_stmts(al_list(expr), "ret", int64_t{1}, env, stbl, lang, nullptr);
      return al_cat("(() => {\n", bstr, "})()");
    } else if (al_equal(lang, "rust")) {
      const auto bstr = xar_render_stmts(al_list(expr), "ret", int64_t{1}, env, stbl, lang, nullptr);
      return al_cat("{\n", bstr, "}");
    } else if (al_truthy(xar_monadic_form_p(expr))) {
      return xar_py_monadic_expr(expr, env, stbl);
    } else if (al_truthy(xar_str_eq2(hn, "let", "par-let"))) {
      return xar_py_let_expr(al_head(args), al_tail(args), env, stbl);
    } else if (al_equal(hn, "let*")) {
      return xar_py_letstar_expr(al_head(args), al_tail(args), env, stbl);
    } else if (al_truthy(xar_str_eq2(hn, "mv-let", "bind"))) {
      return xar_py_mvlet_expr(
        al_head(args),
        al_head(al_tail(args)),
        al_tail(al_tail(args)),
        env,
        stbl
      );
    } else if (al_equal(hn, "case")) {
      const auto [kv, env2] = xar_env_alloc(al_sym("__xar_k"), env, "py", true);
      const auto kstr = xar_render_expr(al_head(args), env, stbl, "py");
      const auto body_s = xar_py_case_expr_loop(kv, al_tail(args), env2, stbl);
      return al_cat("(lambda ", kv, ": ", body_s, ")(", kstr, ")");
    } else if (al_equal(hn, "match")) {
      const auto is_adt = xar_match_adt_in_p(al_tail(args), env, stbl);
      const auto [mv, env2] = xar_env_alloc(al_sym("__xar_m"), env, "py", true);
      const auto mstr = xar_render_expr(al_head(args), env, stbl, "py");
      const auto body_s = xar_py_match_expr_loop(mv, al_tail(args), env2, stbl, is_adt);
      return al_cat("(lambda ", mv, ": ", body_s, ")(", mstr, ")");
    } else {
      return xar_py_recv_match_expr(args, env, stbl);
    }
  } else if (al_truthy(xar_str_eq2(hn, "progn", "with-arena"))) {
    return xar_render_progn_expr(args, env, stbl, lang);
  } else if (al_equal(hn, "cond")) {
    return xar_render_cond_expr_loop(args, env, stbl, lang);
  } else if (al_equal(hn, "lambda")) {
    if (al_is_pair(args)) {
      return xar_render_lambda_expr(al_head(args), al_tail(args), env, stbl, lang);
    } else {
      return xar_render_lambda_expr(nullptr, nullptr, env, stbl, lang);
    }
  } else if (al_equal(hn, "error")) {
    const auto vals = xar_render_expr_list(args, env, stbl, lang, nullptr);
    const auto arg_s = al_if(al_is_null(vals), [&]() { return "\"error\""; }, [&]() { return al_string_join(vals, ", "); });
    if (al_equal(lang, "py")) {
      return al_cat("raise_err(", arg_s, ")");
    } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
      return al_cat("(() => { throw new Error(", arg_s, "); })()");
    } else {
      return al_cat("panic!(\"{}\", ", al_list_head_or(vals, "\"error\""), ")");
    }
  } else if (al_equal(hn, "catch-return")) {
    if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
      const auto bstr = xar_render_stmts(al_list(expr), "ret", int64_t{1}, env, stbl, lang, nullptr);
      return al_cat("(() => {\n", bstr, "})()");
    } else {
      const auto bstr = xar_render_progn_expr(args, env, stbl, lang);
      if (al_equal(lang, "py")) {
        return al_cat("catch_return(lambda: ", bstr, ")");
      } else {
        return al_cat("catch_return(|| ", bstr, ")");
      }
    }
  } else if (al_equal(hn, "return-val")) {
    const auto vstr = al_if(al_is_null(args), [&]() { return xar_lit_nil(lang); }, [&]() { return xar_render_expr(al_head(args), env, stbl, lang); });
    return al_cat("return_val(", vstr, ")");
  } else {
    return xar_lit_nil(lang);
  }
}

/// Group flat `(map k1 v1 k2 v2 ...)` arguments into Python `k: v`, JS `[k, v]`, or Rust `(k, v)` map
/// literal entries.
[[nodiscard]] XarStrlist xar_render_map_pairs(XarStrlist vals, std::string lang, XarStrlist acc) {
  if (al_is_null(vals)) {
    return al_reverse(acc);
  } else {
    const auto k = al_head(vals);
    const auto v = al_list_head_or(al_tail(vals), xar_lit_nil(lang));
    const auto rem = al_if(al_is_pair(al_tail(vals)), [&]() { return al_tail(al_tail(vals)); }, [&]() { return nullptr; });
    const auto pair_s = xar_lang_case(
      lang,
      al_cat(k, ": ", v),
      al_cat("[", k, ", ", v, "]"),
      al_cat("(", k, ", ", v, ")")
    );
    return xar_render_map_pairs(rem, lang, al_cons(pair_s, acc));
  }
}

/// Render a `(map ...)` constructor as a Python dict, JS/TS `new Map(...)`, or Rust
/// `HashMap::from(...)`.
[[nodiscard]] AlVal xar_render_map_expr(auto args, auto env, auto stbl, auto lang) {
  if (al_is_null(args)) {
    return xar_lang_case(lang, "{}", "new Map()", "HashMap::new()");
  } else {
    const auto vals = xar_render_expr_list(args, env, stbl, lang, nullptr);
    const auto pairs = xar_render_map_pairs(vals, al_narrow<std::string>(lang), nullptr);
    const auto u = xar_lang_unit(lang);
    return xar_lang_case(
      lang,
      xar_fmt_delim("{", "}", pairs, u, nullptr, int64_t{96}),
      xar_fmt_delim(
        (al_equal(lang, "ts") ? "new Map<any, any>([" : "new Map(["),
        "])",
        pairs,
        u,
        nullptr,
        int64_t{96}
      ),
      xar_fmt_delim("HashMap::from([", "])", pairs, u, nullptr, int64_t{96})
    );
  }
}

/// Wrap recursive ADT constructor arguments in `Box::new(...)` for Rust enum variants that
/// self-reference.
[[nodiscard]] AlVal xar_wrap_rust_box_args(auto vals, auto self_flags, auto acc) {
  if (al_is_null(vals)) {
    return al_reverse(acc);
  } else {
    const auto v = al_head(vals);
    const auto is_self = al_and(al_is_pair(self_flags), [&]() -> AlVal { return al_head(self_flags); });
    const auto nv = al_if(al_truthy(is_self), [&]() { return al_cat("Box::new(", v, ")"); }, [&]() { return v; });
    const auto rem_flags = al_if(al_is_pair(self_flags), [&]() { return al_tail(self_flags); }, [&]() { return nullptr; });
    return xar_wrap_rust_box_args(al_tail(vals), rem_flags, al_cons(nv, acc));
  }
}

/// Identify core special forms whose heads must never be intercepted as shadowed local calls.
[[nodiscard]] AlVal xar_special_head_p(auto hn) {
  return (al_equal(hn, "quote") ||
    al_equal(hn, "quasiquote") ||
    al_equal(hn, "__xa_vec_lit") ||
    al_equal(hn, "if") ||
    al_equal(hn, "and") ||
    al_equal(hn, "or") ||
    al_equal(hn, "let") ||
    al_equal(hn, "par-let") ||
    al_equal(hn, "let*") ||
    al_equal(hn, "cond") ||
    al_equal(hn, "case") ||
    al_equal(hn, "match") ||
    al_equal(hn, "lambda") ||
    al_equal(hn, "progn") ||
    al_equal(hn, "setq") ||
    al_equal(hn, "while") ||
    al_equal(hn, "with-arena") ||
    al_equal(hn, "mv-let") ||
    al_equal(hn, "bind") ||
    al_equal(hn, "recv-match") ||
    al_equal(hn, "future") ||
    al_equal(hn, "->>"));
}

/// Reject special forms and declarations as `->>` pipeline steps, matching the compiler's thread-last
/// expansion rules.
[[nodiscard]] AlVal xar_thread_bad_head_p(auto hn) {
  return al_or(
    al_equal(hn, "quote"),
    [&]() -> AlVal {
      return al_or(
        al_equal(hn, "__xa_vec_lit"),
        [&]() -> AlVal {
          return al_or(
            al_equal(hn, "if"),
            [&]() -> AlVal {
              return al_or(
                al_equal(hn, "cond"),
                [&]() -> AlVal {
                  return al_or(
                    al_equal(hn, "case"),
                    [&]() -> AlVal {
                      return al_or(
                        al_equal(hn, "match"),
                        [&]() -> AlVal {
                          return al_or(
                            al_equal(hn, "recv-match"),
                            [&]() -> AlVal {
                              return al_or(
                                al_equal(hn, "let"),
                                [&]() -> AlVal {
                                  return al_or(
                                    al_equal(hn, "let*"),
                                    [&]() -> AlVal {
                                      return al_or(
                                        al_equal(hn, "par-let"),
                                        [&]() -> AlVal {
                                          return al_or(
                                            al_equal(hn, "mv-let"),
                                            [&]() -> AlVal {
                                              return al_or(
                                                al_equal(hn, "bind"),
                                                [&]() -> AlVal {
                                                  return al_or(
                                                    al_equal(hn, "lambda"),
                                                    [&]() -> AlVal {
                                                      return al_or(
                                                        al_equal(hn, "progn"),
                                                        [&]() -> AlVal {
                                                          return al_or(
                                                            al_equal(hn, "and"),
                                                            [&]() -> AlVal {
                                                              return al_or(
                                                                al_equal(hn, "or"),
                                                                [&]() -> AlVal {
                                                                  return al_or(
                                                                    al_equal(hn, "def"),
                                                                    [&]() -> AlVal {
                                                                      return al_or(
                                                                        al_equal(hn, "defun"),
                                                                        [&]() -> AlVal {
                                                                          return al_or(
                                                                            al_equal(hn, "def-"),
                                                                            [&]() -> AlVal {
                                                                              return al_or(
                                                                                al_equal(hn, "defun-local"),
                                                                                [&]() -> AlVal {
                                                                                  return al_or(
                                                                                    al_equal(hn, "struct"),
                                                                                    [&]() -> AlVal {
                                                                                      return al_or(
                                                                                        al_equal(hn, "defstruct"),
                                                                                        [&]() -> AlVal {
                                                                                          return al_or(
                                                                                            al_equal(hn, "data"),
                                                                                            [&]() -> AlVal {
                                                                                              return al_or(
                                                                                                al_equal(hn, "newtype"),
                                                                                                [&]() -> AlVal {
                                                                                                  return al_or(
                                                                                                    al_equal(hn, "module"),
                                                                                                    [&]() -> AlVal {
                                                                                                      return al_or(
                                                                                                        al_equal(hn, "import"),
                                                                                                        [&]() -> AlVal {
                                                                                                          return al_or(
                                                                                                            al_equal(hn, "export"),
                                                                                                            [&]() -> AlVal {
                                                                                                              return al_or(
                                                                                                                al_equal(hn, "setq"),
                                                                                                                [&]() -> AlVal {
                                                                                                                  return al_or(
                                                                                                                    al_equal(hn, "defvar"),
                                                                                                                    [&]() -> AlVal {
                                                                                                                      return al_or(
                                                                                                                        al_equal(hn, "while"),
                                                                                                                        [&]() -> AlVal {
                                                                                                                          return al_or(
                                                                                                                            al_equal(hn, "with-arena"),
                                                                                                                            [&]() -> AlVal {
                                                                                                                              return al_or(
                                                                                                                                al_equal(hn, "catch-return"),
                                                                                                                                [&]() -> AlVal {
                                                                                                                                  return al_or(
                                                                                                                                    al_equal(hn, "return-val"),
                                                                                                                                    [&]() -> AlVal {
                                                                                                                                      return al_or(
                                                                                                                                        al_equal(hn, "values"),
                                                                                                                                        [&]() -> AlVal {
                                                                                                                                          return al_or(
                                                                                                                                            al_equal(hn, "future"),
                                                                                                                                            [&]() -> AlVal {
                                                                                                                                              return al_or(
                                                                                                                                                al_equal(hn, "map"),
                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                  return al_or(
                                                                                                                                                    al_equal(hn, "->>"),
                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                      return al_or(
                                                                                                                                                        al_equal(hn, "quasiquote"),
                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                          return al_or(
                                                                                                                                                            al_equal(hn, "unquote"),
                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                              return al_or(
                                                                                                                                                                al_equal(hn, "unquote-splicing"),
                                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                                  return al_or(
                                                                                                                                                                    al_equal(hn, "defmacro"),
                                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                                      return al_or(al_equal(hn, "pack-dyn"), [&]() -> AlVal { return xar_t18_binding_p(al_sym(hn)); });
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

/// Validate that a `->>` step is a callable symbol or proper call list whose head is not a disallowed
/// special form.
[[nodiscard]] AlVal xar_thread_step_ok_p(auto st) {
  if (al_is_sym(st)) {
    return ((!al_is_null(st)) &&
      (!(al_eq(st, true))) &&
      (!al_truthy(xar_thread_bad_head_p(al_string_downcase(al_str(st))))));
  } else if (al_is_pair(st) && al_truthy(xar_proper_list_p(st))) {
    const auto shd = al_head(st);
    return (al_is_pair(shd) ||
      (al_is_sym(shd) &&
        (!al_is_null(shd)) &&
        (!(al_eq(shd, true))) &&
        (!al_truthy(xar_thread_bad_head_p(al_string_downcase(al_str(shd)))))));
  } else {
    return nullptr;
  }
}

/// Collect all symbols occurring in a `->>` form so synthetic `__th_N` temporaries never capture user
/// variables.
[[nodiscard]] AlVal xar_thread_used_loop(auto stk, auto used) {
  if (al_is_null(stk)) {
    return used;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(e)) {
      return xar_thread_used_loop(rem, al_put(used, al_string_downcase(al_str(e)), true));
    } else if (al_is_pair(e)) {
      return xar_thread_used_loop(al_cons(al_head(e), al_cons(al_tail(e), rem)), used);
    } else {
      return xar_thread_used_loop(rem, used);
    }
  }
}

/// Generate a hygienic `__th_N` temporary symbol unused by both the `->>` AST and the current scope
/// rename map.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_thread_fresh(auto n, auto used, auto env) {
  const auto nm = al_cat("__th_", al_str(n));
  if (al_has(used, nm) || ((!al_is_null(env)) && (!(al_is_null(al_get(xar_env_rmap(env), nm)))))) {
    return xar_thread_fresh(al_fx_add(n, int64_t{1}), used, env);
  } else {
    return std::make_tuple(al_sym(nm), al_fx_add(n, int64_t{1}), al_put(used, nm, true));
  }
}

/// Append the threaded temporary as the last argument of one `->>` step, raising on invalid step
/// syntax.
[[nodiscard]] AlVal xar_thread_apply_step(auto st, auto tsym) {
  if (!al_truthy(xar_thread_step_ok_p(st))) {
    throw std::runtime_error(al_str(al_cat("Invalid ->> step: ", al_format_sexp(st))));
  } else if (al_is_sym(st)) {
    return al_list(st, tsym);
  } else {
    return al_append(st, al_list(tsym));
  }
}

/// Desugar `->>` steps into a sequential `let*` chain of hygienic `__th_N` bindings matching the
/// compiler.
[[nodiscard]] AlVal xar_desugar_thread_steps(auto steps, auto prev, auto n, auto used, auto env, auto acc) {
  const auto applied = xar_thread_apply_step(al_head(steps), prev);
  if (al_is_null(al_tail(steps))) {
    return al_list(al_sym("let*"), al_reverse(acc), applied);
  } else {
    const auto [nsym, n1, u1] = xar_thread_fresh(n, used, env);
    return xar_desugar_thread_steps(
      al_tail(steps),
      nsym,
      n1,
      u1,
      env,
      al_cons(al_list(nsym, applied), acc)
    );
  }
}

/// Expand a thread-last `(->> init step ...)` pipeline into an equivalent `let*` form before
/// rendering.
[[nodiscard]] AlVal xar_desugar_thread(auto args, auto env) {
  if (al_is_null(args) || (!al_truthy(xar_proper_list_p(args)))) {
    throw std::runtime_error(al_str("Syntax error: ->> requires at least 1 argument"));
  } else if (al_is_null(al_tail(args))) {
    return al_head(args);
  } else {
    const auto used = xar_thread_used_loop(al_list(args), AlMap{});
    const auto [tsym, n1, u1] = xar_thread_fresh(int64_t{1}, used, env);
    return xar_desugar_thread_steps(
      al_tail(args),
      tsym,
      n1,
      u1,
      env,
      al_list(al_list(tsym, al_head(args)))
    );
  }
}

/// Wrap non-float-literal rendered operands in `float(...)` so Python `f64/` always takes the
/// IEEE-754 float division path inside `al_div` even on integer operands.
[[nodiscard]] AlVal xar_py_float_vals(auto args, auto vals, auto acc) {
  if (al_is_null(args) || al_is_null(vals)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(args);
    const auto v = al_head(vals);
    return xar_py_float_vals(
      al_tail(args),
      al_tail(vals),
      al_cons(al_if(al_is_f64(a), [&]() { return v; }, [&]() { return al_cat("float(", v, ")"); }), acc)
    );
  }
}

/// Render `fn(arg1, arg2, ...)` from an Alien argument list.
// local
[[nodiscard]] std::string xar_pjtr_m_call_list(std::string fn, auto args, auto env, auto stbl, auto lang) {
  return al_cat(fn, "(", al_string_join(xar_render_expr_list(args, env, stbl, lang, nullptr), ", "), ")");
}

/// Render typed arrays, indexing, maps and scalar conversions for the shared targets.
// local
[[nodiscard]] std::string xar_render_primitive_call(auto expr, auto hd, std::string hn, auto args, int64_t n, auto env, auto stbl, std::string lang) {
  if (al_truthy(xar_pjtr_m_str_in(
      hn,
      "vec-ref",
      "at",
      "i64-vec-ref",
      "f64-vec-ref",
      "f32-vec-ref",
      "i32-vec-ref",
      "u8-vec-ref"
    )) &&
    (n == int64_t{2})) {
    const auto v0 = xar_render_expr(al_head(args), env, stbl, lang);
    const auto i = xar_render_expr(al_head(al_tail(args)), env, stbl, lang);
    const auto lit_ok = al_and(
      al_is_int(al_head(al_tail(args))),
      [&]() -> AlVal {
        return al_and(
          (al_head(al_tail(args)) >= int64_t{0}),
          [&]() -> AlVal {
            return xar_str_eq2(lang, "py", "rust");
          }
        );
      }
    );
    if (al_equal(hn, "at")) {
      return al_cat("al_at(", v0, ", ", i, ")");
    } else if (al_truthy(lit_ok)) {
      return al_cat(xar_wrap_recv(v0), "[", i, "]");
    } else {
      return al_cat("al_vec_ref(", v0, ", ", i, ")");
    }
  } else if (al_truthy(xar_pjtr_m_str_in(
      hn,
      "vec-make",
      "i64-vec-make",
      "f64-vec-make",
      "f32-vec-make",
      "i32-vec-make",
      "u8-vec-make"
    )) &&
    (n == int64_t{2})) {
    const auto cnt = xar_render_expr(al_head(args), env, stbl, lang);
    const auto fill = xar_render_expr(al_head(al_tail(args)), env, stbl, lang);
    const auto js_ctor = xar_pjtr_m_str_case(
      hn,
      "f64-vec-make"("Float64Array"),
      "f32-vec-make"("Float32Array"),
      "i32-vec-make"("Int32Array"),
      "u8-vec-make"("Uint8Array"),
      else_(nullptr)
    );
    return xar_lang_case(
      lang,
      al_cat("([", al_if(al_equal(hn, "f64-vec-make"), [&]() { return al_cat("float(", fill, ")"); }, [&]() { return fill; }), "] * ", xar_wrap_recv(cnt), ")"),
      al_if(al_is_null(js_ctor), [&]() { return al_cat("new Array(al_idx(", cnt, ")).fill(", fill, ")"); }, [&]() { return al_cat("new ", js_ctor, "(al_idx(", cnt, ")).fill(", al_if(al_truthy(xar_pjtr_m_str_in(hn, "u8-vec-make", "i32-vec-make", "f64-vec-make")), [&]() { return al_cat("Number(", fill, ")"); }, [&]() { return fill; }), ")"); }),
      al_cat("vec![", al_if(al_equal(hn, "f64-vec-make"), [&]() { return al_cat("(", fill, ") as f64"); }, [&]() { return fill; }), "; (", cnt, ") as usize]")
    );
  } else if (al_truthy(xar_pjtr_m_str_in(
      hn,
      "i64-vec-from-list",
      "f64-vec-from-list",
      "f32-vec-from-list",
      "i32-vec-from-list",
      "u8-vec-from-list"
    )) &&
    (n == int64_t{1})) {
    const auto xs = xar_render_expr(al_head(args), env, stbl, lang);
    const auto js_ctor = xar_pjtr_m_str_case(
      hn,
      "f64-vec-from-list"("Float64Array"),
      "f32-vec-from-list"("Float32Array"),
      "i32-vec-from-list"("Int32Array"),
      "u8-vec-from-list"("Uint8Array"),
      else_(nullptr)
    );
    return xar_lang_case(
      lang,
      al_if(al_equal(hn, "f64-vec-from-list"), [&]() { return al_cat("[float(_x) for _x in ", xs, "]"); }, [&]() { return al_cat("list(", xs, ")"); }),
      [&]() -> AlVal {
        if (al_is_null(js_ctor)) {
          return al_cat("[...", xs, "]");
        } else if (al_truthy(xar_pjtr_m_str_in(hn, "f64-vec-from-list", "u8-vec-from-list", "i32-vec-from-list"))) {
          return al_cat(js_ctor, ".from(", xs, ", Number)");
        } else {
          return al_cat("new ", js_ctor, "(", xs, ")");
        }
      }(),
      al_cat(xar_wrap_recv(xs), ".clone()")
    );
  } else if (al_truthy(xar_pjtr_m_str_in(
      hn,
      "i64-vec-sum",
      "f64-vec-sum",
      "f32-vec-sum",
      "i32-vec-sum",
      "u8-vec-sum"
    )) &&
    (n == int64_t{1})) {
    const auto v = xar_render_expr(al_head(args), env, stbl, lang);
    return xar_lang_case(
      lang,
      al_cat("sum(", v, ")"),
      [&]() -> AlVal {
        if (al_equal(hn, "i64-vec-sum")) {
          return al_cat(xar_wrap_recv(v), ".reduce((a, b) => a + b, 0n)");
        } else if (al_truthy(xar_str_eq2(hn, "i32-vec-sum", "u8-vec-sum"))) {
          return al_cat(xar_wrap_recv(v), ".reduce((a, b) => a + BigInt(b), 0n)");
        } else {
          return al_cat(xar_wrap_recv(v), ".reduce((a, b) => a + b, 0)");
        }
      }(),
      [&]() -> AlVal {
        if (al_equal(hn, "i64-vec-sum")) {
          return al_cat(xar_wrap_recv(v), ".iter().copied().sum::<i64>()");
        } else if (al_equal(hn, "f64-vec-sum")) {
          return al_cat(xar_wrap_recv(v), ".iter().copied().sum::<f64>()");
        } else if (al_equal(hn, "f32-vec-sum")) {
          return al_cat(xar_wrap_recv(v), ".iter().copied().sum::<f32>()");
        } else {
          return al_cat(xar_wrap_recv(v), ".iter().map(|&x| x as i64).sum::<i64>()");
        }
      }()
    );
  } else if (al_truthy(xar_str_eq2(hn, "map-get", "get")) && (n == int64_t{2})) {
    return xar_t15_pjtr_render_get(args, env, stbl, lang);
  } else if (al_truthy(xar_str_eq2(hn, "map-get-or", "get-or")) && (n == int64_t{3})) {
    return xar_pjtr_m_call_list("al_map_get_or", args, env, stbl, lang);
  } else if (al_equal(hn, "map-fold") && (n == int64_t{3})) {
    return xar_pjtr_m_call_list("al_map_fold", args, env, stbl, lang);
  } else if (al_truthy(xar_str_eq2(hn, "vec-get-or", "pvec-get-or")) && (n == int64_t{3})) {
    return xar_pjtr_m_call_list("al_vec_get_or", args, env, stbl, lang);
  } else if (al_equal(hn, "list-head-or") && (n == int64_t{2})) {
    return xar_pjtr_m_call_list("al_list_head_or", args, env, stbl, lang);
  } else if (al_truthy(xar_str_eq2(hn, "map-put", "put")) && (n == int64_t{3})) {
    return xar_pjtr_m_call_list(xar_env_lookup_str("map-put", env, lang), args, env, stbl, lang);
  } else if (al_truthy(xar_str_eq2(hn, "map-del", "del")) && (n == int64_t{2})) {
    return xar_pjtr_m_call_list(xar_env_lookup_str("map-del", env, lang), args, env, stbl, lang);
  } else if (al_truthy(xar_pjtr_m_str_in(hn, "slice", "substring", "sub")) && (n == int64_t{3})) {
    const auto s = xar_wrap_recv(xar_render_expr(al_head(args), env, stbl, lang));
    const auto i = xar_render_expr(al_head(al_tail(args)), env, stbl, lang);
    const auto j = xar_render_expr(al_head(al_tail(al_tail(args))), env, stbl, lang);
    if (al_equal(lang, "rust")) {
      return al_cat("(&", s, "[", i, "..", j, "] /* approximate: byte-string sub, panics off a UTF-8 boundary */)");
    } else {
      return al_cat("al_sub(", s, ", ", i, ", ", j, ")");
    }
  } else if (al_truthy(xar_str_eq2(hn, "char-code-at", "byte")) && (n == int64_t{2})) {
    return al_cat("al_at(", xar_render_expr(al_head(args), env, stbl, lang), ", ", xar_render_expr(al_head(al_tail(args)), env, stbl, lang), ")");
  } else if (al_truthy(xar_pjtr_m_str_in(
      hn,
      "string-length",
      "vec-len",
      "map-len",
      "length",
      "slice-len",
      "i64-vec-len",
      "f64-vec-len",
      "f32-vec-len",
      "i32-vec-len",
      "u8-vec-len",
      "len"
    )) &&
    (n == int64_t{1})) {
    const auto x = xar_render_expr(al_head(args), env, stbl, lang);
    if (al_equal(lang, "rust")) {
      return al_cat(xar_wrap_recv(x), ".len()");
    } else {
      return al_cat("al_len(", x, ")");
    }
  } else if (al_truthy(xar_str_eq2(hn, "string-append", "cat"))) {
    const auto vals = xar_render_expr_list(args, env, stbl, lang, nullptr);
    if (al_equal(lang, "rust")) {
      return al_cat("concat(", al_string_join(vals, ", "), ")");
    } else if (al_is_null(vals)) {
      return "\"\"";
    } else if (al_is_null(al_tail(vals))) {
      return al_head(vals);
    } else {
      return al_cat("(", al_string_join(vals, " + "), ")");
    }
  } else if (al_equal(hn, "str") && (n == int64_t{1})) {
    const auto x = xar_render_expr(al_head(args), env, stbl, lang);
    return xar_lang_case(
      lang,
      al_cat("str(", x, ")"),
      al_cat("al_str(", x, ")"),
      al_cat(xar_wrap_recv(x), ".to_string()")
    );
  } else if (al_truthy(xar_str_eq2(hn, "string-to-symbol", "sym")) && (n == int64_t{1})) {
    return al_cat(xar_env_lookup_str("string-to-symbol", env, lang), "(", xar_render_expr(al_head(args), env, stbl, lang), ")");
  } else if (al_equal(hn, "int") && (n == int64_t{1})) {
    const auto x = xar_render_expr(al_head(args), env, stbl, lang);
    if (al_equal(lang, "rust")) {
      return al_cat("(", xar_wrap_recv(x), " as i64)");
    } else {
      return al_cat("al_int(", x, ")");
    }
  } else {
    return xar_render_compound_call(expr, hd, hn, args, n, env, stbl, lang);
  }
}

/// Render compound and constructor calls before falling back to the scoped function.
// local
[[nodiscard]] std::string xar_render_compound_call(auto expr, auto hd, std::string hn, auto args, int64_t n, auto env, auto stbl, std::string lang) {
  if (al_truthy(xar_str_eq2(hn, "car", "cdr")) && (n == int64_t{1})) {
    return xar_t15_pjtr_render_carcdr(hn, al_head(args), env, stbl, lang);
  } else if (al_equal(hn, "cadr") && (n == int64_t{1})) {
    return al_cat("head(tail(", xar_render_expr(al_head(args), env, stbl, lang), "))");
  } else if (al_equal(hn, "cddr") && (n == int64_t{1})) {
    return al_cat("tail(tail(", xar_render_expr(al_head(args), env, stbl, lang), "))");
  } else if (al_equal(hn, "list") && (n == int64_t{0})) {
    return xar_lit_nil(lang);
  } else if (al_truthy(xar_str_eq2(hn, "list", "vec"))) {
    return xar_fmt_delim(
      (al_equal(lang, "rust") ? "vec![" : "["),
      "]",
      xar_render_expr_list(args, env, stbl, lang, nullptr),
      xar_lang_unit(lang),
      nullptr,
      int64_t{100}
    );
  } else if (al_equal(hn, "make-map") && (n == int64_t{0})) {
    return xar_lang_case(lang, "{}", "new Map()", "Map::new()");
  } else if (al_equal(hn, "map")) {
    return xar_render_map_expr(args, env, stbl, lang);
  } else if (al_equal(hn, "funcall") && (n >= int64_t{1})) {
    const auto f = xar_wrap_recv(xar_render_expr(al_head(args), env, stbl, lang));
    const auto vals0 = xar_render_expr_list(al_tail(args), env, stbl, lang, nullptr);
    const auto rest_vals = al_if(al_equal(lang, "rust"), [&]() { return xar_rust_pack_args(vals0, xar_lamvar_call_k(al_head(args), stbl)); }, [&]() { return vals0; });
    return al_cat(f, "(", al_string_join(rest_vals, ", "), ")");
  } else if (al_equal(hn, "apply") && (n == int64_t{2})) {
    const auto f = xar_wrap_recv(xar_render_expr(al_head(args), env, stbl, lang));
    const auto a = xar_render_expr(al_head(al_tail(args)), env, stbl, lang);
    return xar_lang_case(
      lang,
      al_cat(f, "(*", xar_wrap_recv(a), ")"),
      al_cat(f, "(...", xar_wrap_recv(a), ")"),
      al_cat("apply(", f, ", ", a, ")")
    );
  } else if (al_equal(hn, "values")) {
    const auto vals = xar_render_expr_list(args, env, stbl, lang, nullptr);
    if (xar_proper_list_len(vals) == int64_t{1}) {
      return al_head(vals);
    } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
      return al_cat("[", al_string_join(vals, ", "), "]");
    } else {
      return al_cat("(", al_string_join(vals, ", "), ")");
    }
  } else if (al_truthy(xar_pjtr_m_str_in(
      hn,
      "let",
      "par-let",
      "let*",
      "mv-let",
      "bind",
      "progn",
      "with-arena",
      "cond",
      "case",
      "match",
      "recv-match",
      "lambda",
      "error",
      "catch-return",
      "return-val"
    )) ||
    al_truthy(xar_monadic_form_p(expr))) {
    return xar_render_compound_expr(expr, env, stbl, lang);
  } else if (al_truthy(xar_pjtr_m_str_in(
    hn,
    "mmap-file",
    "f64-vec-axpy",
    "f64-vec-set",
    "f32-vec-set",
    "f32-vec-dot",
    "f32-vec-add",
    "f32-vec-scale",
    "i32-vec-set",
    "i32-vec-add",
    "i32-vec-dot",
    "u8-vec-set",
    "u8-vec-find",
    "xa-jit-sandbox-stats",
    "xa-jit-sandbox-isolated",
    "unix-listen",
    "unix-accept",
    "unix-connect",
    "unix-read-line",
    "unix-write",
    "unix-close"
  ))) {
    return xar_pjtr_m_call_list(xar_env_lookup_str(hn, env, lang), args, env, stbl, lang);
  } else if (al_truthy(xar_t21a_call_p(hn, env, stbl))) {
    return xar_t21a_pjtr_call(hn, args, env, stbl, lang);
  } else if (al_truthy(xar_adt_ctor_head_p(hn, env, stbl))) {
    const auto [adt_key, base_key, vmem, tmod] = xar_resolve_adt_var(hn, env, stbl);
    const auto kw = xar_env_kw(env);
    const auto vname = xar_lookup_pascal_in(hn, env, stbl, kw, lang);
    const auto enum_raw = al_get(stbl, adt_key);
    const auto enum_key = al_if(al_is_null(tmod), [&]() { return enum_raw; }, [&]() { return al_cat(tmod, "/", enum_raw); });
    const auto ctor = al_if(al_equal(lang, "rust"), [&]() { return al_cat(xar_lookup_pascal_in(enum_key, env, stbl, kw, lang), "::", vname); }, [&]() { return vname; });
    const auto vals0 = xar_render_expr_list(args, env, stbl, lang, nullptr);
    const auto vals = al_if(al_equal(lang, "rust"), [&]() { return xar_wrap_rust_box_args(vals0, al_get(stbl, al_cat("__adt_self_", base_key)), nullptr); }, [&]() { return vals0; });
    if (al_equal(lang, "rust") && al_is_null(vals)) {
      return ctor;
    } else {
      return xar_fmt_delim(al_cat(ctor, "("), ")", vals, xar_lang_unit(lang), nullptr, int64_t{100});
    }
  } else {
    const auto raw_hd = al_str(hd);
    const auto btv = al_if(al_equal(lang, "rust"), [&]() { return xar_rust_call_bound_tv_in(raw_hd, args, env, stbl); }, [&]() { return nullptr; });
    const auto fn = al_if((!al_is_null(btv)), [&]() { return al_cat(btv, "::", xar_sanitize_ident(xar_key_base(raw_hd), "rust", xar_env_kw(env))); }, [&]() { return xar_env_lookup_in_opt(raw_hd, env, stbl, lang, nullptr); });
    const auto vals0 = xar_render_expr_list(args, env, stbl, lang, nullptr);
    const auto vals1 = [&]() -> AlVal {
      if (al_equal(lang, "rust")) {
        const auto vp = xar_rust_pack_args(vals0, xar_varfn_call_k(raw_hd, env, stbl, lang));
        const auto bslots = xar_t21_rust_bor_slots(raw_hd, env, stbl);
        if (al_is_null(bslots)) {
          return vp;
        } else {
          return xar_t21_rust_bor_call_args(args, vp, bslots, stbl, nullptr);
        }
      } else {
        return vals0;
      }
    }();
    const auto vals = [&]() -> AlVal {
      if (!al_is_null(btv)) {
        return xar_t18b_rust_bound_args(
          raw_hd,
          xar_rust_clone_bound_args_typed(args, vals1, stbl, nullptr),
          env,
          stbl
        );
      } else if (al_equal(lang, "rust") &&
        (!al_is_null(stbl)) &&
        al_is_null(al_get(xar_env_rmap(env), raw_hd)) &&
        ((al_has(stbl, "__has_traits") &&
            al_truthy([&]() -> AlVal {
              const auto [tl, mlow] = xar_method_trait_in(raw_hd, env, stbl);
              return al_and(
                (!al_is_null(tl)),
                [&]() -> AlVal {
                  return xar_trait_owns_method_p(tl, mlow, stbl);
                }
              );
            }())) ||
          al_truthy(xar_t15_pjtr_rust_where_fn_p(raw_hd, env, stbl)))) {
        return xar_rust_coerce_trait_str_args(args, vals1, stbl, nullptr);
      } else {
        return vals1;
      }
    }();
    return xar_fmt_delim(al_cat(fn, "("), ")", vals, xar_lang_unit(lang), nullptr, int64_t{100});
  }
}

/// Resolve local call shadowing, syntax and operators before dispatching other shared-backend calls.
[[nodiscard]] AlVal xar_render_builtin_expr(auto expr, auto env, auto stbl, auto lang) {
  const auto hd = al_head(expr);
  const auto args = al_tail(expr);
  const auto hn = al_str(hd);
  const auto n = xar_proper_list_len(args);
  if (al_equal(hn, "__xar_t15_call")) {
    return xar_t15_pjtr_call(args, env, stbl, lang);
  } else if (al_equal(lang, "rust") && al_equal(hn, "__xar_t15_clone")) {
    return al_cat(xar_render_expr(al_head(args), env, stbl, lang), ".clone()");
  } else if (al_equal(hn, "__xar_t15_generic")) {
    return xar_t15_pjtr_generic(args, env, stbl, lang);
  } else if (al_equal(hn, "__xar_t18b_dyn_pack")) {
    return xar_t18b_pjtr_dyn_pack(args, env, stbl, lang);
  } else if (al_equal(hn, "__xar_t18b_dyn_call")) {
    return xar_t18b_pjtr_dyn_call(args, env, stbl, lang);
  } else if (al_equal(hn, "__xar_t21_vecop")) {
    return xar_t21_render_pjtr(args, env, stbl, lang);
  } else if ((!al_truthy(xar_special_head_p(hn))) && (!(al_is_null(al_get(xar_env_rmap(env), hn))))) {
    const auto vals0 = xar_render_expr_list(args, env, stbl, lang, nullptr);
    const auto vals1 = [&]() -> AlVal {
      if (al_equal(lang, "rust")) {
        const auto vp = xar_rust_pack_args(vals0, xar_varfn_call_k(hn, env, stbl, lang));
        const auto bslots = xar_t21_rust_bor_slots(hn, env, stbl);
        if (al_is_null(bslots)) {
          return vp;
        } else {
          return xar_t21_rust_bor_call_args(args, vp, bslots, stbl, nullptr);
        }
      } else {
        return vals0;
      }
    }();
    const auto vals = al_if((al_equal(lang, "rust") && al_truthy(xar_t15_pjtr_rust_where_fn_p(hn, env, stbl))), [&]() { return xar_rust_coerce_trait_str_args(args, vals1, stbl, nullptr); }, [&]() { return vals1; });
    const auto fn = xar_env_lookup_in_opt(hn, env, stbl, lang, nullptr);
    return al_cat(fn, "(", al_string_join(vals, ", "), ")");
  } else if (al_truthy(xar_fpx_builtin_p(hn))) {
    return xar_pjtr_m_call_list(xar_fpx_helper(hn, n, lang), args, env, stbl, lang);
  } else if (al_equal(hn, "quote")) {
    if (al_is_pair(args)) {
      return xar_render_quote(al_head(args), lang);
    } else {
      return xar_lit_nil(lang);
    }
  } else if (al_equal(hn, "quasiquote")) {
    if (al_is_pair(args)) {
      return xar_render_qq(al_head(args), env, stbl, lang, int64_t{1});
    } else {
      return xar_lit_nil(lang);
    }
  } else if (al_equal(hn, "unquote") && (n == int64_t{1})) {
    return al_cat("unquote(", xar_render_expr(al_head(args), env, stbl, lang), ")");
  } else if (al_equal(hn, "unquote-splicing") && (n == int64_t{1})) {
    return al_cat("unquote_splicing(", xar_render_expr(al_head(args), env, stbl, lang), ")");
  } else if (al_equal(hn, "->>")) {
    return xar_render_expr(xar_desugar_thread(args, env), env, stbl, lang);
  } else if (al_equal(hn, "__xa_vec_lit")) {
    const auto [cnt, inner] = xar_peel_singleton_vec(expr, int64_t{0});
    if (cnt >= int64_t{2}) {
      return xar_repeat_wrap(
        (al_equal(lang, "rust") ? "vec![" : "["),
        "]",
        cnt,
        xar_render_expr(inner, env, stbl, lang)
      );
    } else {
      const auto inner_s = al_string_join(xar_render_expr_list(args, env, stbl, lang, nullptr), ", ");
      if (al_equal(lang, "rust")) {
        return al_cat("vec![", inner_s, "]");
      } else {
        return al_cat("[", inner_s, "]");
      }
    }
  } else if (al_equal(hn, "cons") && (n == int64_t{2}) && al_is_null(al_get(xar_env_rmap(env), "cons"))) {
    const auto [cnt, hs, tail] = xar_peel_cons_chain(expr, env, nullptr, int64_t{0});
    if (cnt >= int64_t{16}) {
      return xar_wrap_cons_chain(
        "cons(",
        ", ",
        ")",
        xar_render_expr_list(hs, env, stbl, lang, nullptr),
        xar_render_expr(tail, env, stbl, lang)
      );
    } else {
      return xar_render_primitive_call(
        expr,
        hd,
        hn,
        args,
        n,
        env,
        stbl,
        al_narrow<std::string>(lang)
      );
    }
  } else if (al_truthy(xar_str_eq2(hn, "and", "or"))) {
    return xar_render_andor(hn, args, env, stbl, lang);
  } else if (al_equal(hn, "eq") && (n == int64_t{2})) {
    return xar_pjtr_m_call_list("al_eq", args, env, stbl, lang);
  } else if (al_equal(hn, "equal") &&
    (n == int64_t{2}) &&
    (al_equal(lang, "py") || al_truthy(xar_str_eq2(lang, "js", "ts")))) {
    return xar_pjtr_m_call_list("al_equal", args, env, stbl, lang);
  } else if (al_equal(hn, "f64/") && al_equal(lang, "py") && (n >= int64_t{2})) {
    const auto vals = xar_py_float_vals(args, xar_render_expr_list(args, env, stbl, lang, nullptr), nullptr);
    return xar_render_helper_fold("al_div", al_tail(vals), al_head(vals));
  } else if (al_equal(hn, "/") && (n >= int64_t{2})) {
    const auto vals = xar_render_expr_list(args, env, stbl, lang, nullptr);
    return xar_render_helper_fold("al_div", al_tail(vals), al_head(vals));
  } else if (al_equal(hn, "fx/") && (n >= int64_t{2}) && (!(al_equal(lang, "py")))) {
    const auto vals = xar_render_expr_list(args, env, stbl, lang, nullptr);
    return xar_fx_wrap(xar_render_helper_fold("al_div", al_tail(vals), al_head(vals)));
  } else if (al_truthy(xar_str_eq2(hn, "mod", "fxmod")) &&
    (n >= int64_t{2}) &&
    (!(al_equal(lang, "py")))) {
    const auto vals = xar_render_expr_list(args, env, stbl, lang, nullptr);
    return xar_render_helper_fold("al_mod", al_tail(vals), al_head(vals));
  } else if (al_truthy(xar_raw_bool_call_p(hn, n))) {
    return xar_wrap_al_bool(xar_render_raw_bool_call(hn, args, n, env, stbl, lang), lang);
  } else if (al_truthy(xar_infix_op(hn, lang))) {
    return xar_render_infix(hn, args, env, stbl, lang);
  } else if (al_equal(hn, "if") && (n >= int64_t{2})) {
    return xar_render_if_expr_chain(args, env, stbl, lang, nullptr);
  } else {
    return xar_render_primitive_call(
      expr,
      hd,
      hn,
      args,
      n,
      env,
      stbl,
      al_narrow<std::string>(lang)
    );
  }
}

/// Tail-recursively peel an expression-position `if`-`else` chain into O(N)-assembled conditional frames.
// local
[[nodiscard]] std::string xar_render_if_expr_chain(auto args, auto env, auto stbl, auto lang, auto frames) {
  const auto fc = xar_render_cond(al_head(args), env, stbl, lang);
  const auto thn = xar_render_expr(al_head(al_tail(args)), env, stbl, lang);
  const auto has_els = al_is_pair(al_tail(al_tail(args)));
  const auto els_e = al_if(al_truthy(has_els), [&]() { return al_head(al_tail(al_tail(args))); }, [&]() { return nullptr; });
  const auto frames1 = al_cons(std::vector<AlVal>{al_sym("or-cond"), fc, thn}, frames);
  if (al_truthy(has_els) &&
    al_is_pair(els_e) &&
    al_is_sym(al_head(els_e)) &&
    al_equal(al_str(al_head(els_e)), "if") &&
    al_is_null(al_get(xar_env_rmap(env), "if")) &&
    (xar_proper_list_len(al_tail(els_e)) >= int64_t{2})) {
    return xar_render_if_expr_chain(al_tail(els_e), env, stbl, lang, frames1);
  } else {
    return xar_andor_chain(
      frames1,
      al_if(al_truthy(has_els), [&]() { return xar_render_expr(els_e, env, stbl, lang); }, [&]() { return xar_lit_nil(lang); }),
      lang
    );
  }
}

/// Resolve a call head to the fixed leading parameter count of a variadic `&rest` function in scope
/// (qualified, module-local, unqualified import, or top level), or -1 when the callee is not variadic.
[[nodiscard]] AlVal xar_varfn_fixed_k(auto hn, auto env, auto stbl) {
  if (al_is_null(stbl) || (!al_is_str(hn))) {
    return int64_t{-1};
  } else {
    const auto n = al_len(hn);
    const auto sl = al_if((al_equal(hn, "/") || al_equal(hn, "fx/") || al_equal(hn, "f64/")), [&]() { return int64_t{-1}; }, [&]() { return xar_last_slash_loop(hn, int64_t{0}, n, int64_t{-1}); });
    if ((sl > int64_t{0}) && (al_fx_add(sl, int64_t{1}) < n)) {
      const auto pfx = al_string_downcase(al_sub(hn, int64_t{0}, sl));
      const auto meml = al_string_downcase(al_sub(hn, al_fx_add(sl, int64_t{1}), n));
      const auto al = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_aliases(env); });
      const auto tm = al_if(al_is_null(al), [&]() { return pfx; }, [&]() { return al_map_get_or(al, pfx, pfx); });
      const auto hit = al_get(stbl, al_cat("__varfn_", tm, "/", meml));
      if (al_is_null(hit)) {
        return int64_t{-1};
      } else {
        return hit;
      }
    } else {
      const auto low = al_string_downcase(hn);
      const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_curmod(env); });
      const auto hit_cm = al_if(al_is_null(cm), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__varfn_", cm, "/", low)); });
      if (!al_is_null(hit_cm)) {
        return hit_cm;
      } else {
        const auto uq = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_unqual(env); });
        const auto tm = al_if(al_is_null(uq), [&]() { return nullptr; }, [&]() { return al_get(uq, low); });
        const auto hit_uq = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__varfn_", tm, "/", low)); });
        const auto hit = al_if(al_is_null(hit_uq), [&]() { return al_get(stbl, al_cat("__varfn_", low)); }, [&]() { return hit_uq; });
        if (al_is_null(hit)) {
          return int64_t{-1};
        } else {
          return hit;
        }
      }
    }
  }
}

/// Split rendered Rust call arguments into `k` fixed leading arguments plus one `vec![...]` tail, so a
/// call to a variadic `&rest` function matches the `xs: Vec<T>` parameter Rust renders for it.
[[nodiscard]] AlVal xar_rust_pack_args_loop(auto vals, auto k, auto acc) {
  if (k <= int64_t{0}) {
    return al_reverse(al_cons(al_cat("vec![", al_string_join(vals, ", "), "]"), acc));
  } else {
    return xar_rust_pack_args_loop(
      al_tail(vals),
      al_fx_sub(k, int64_t{1}),
      al_cons(al_head(vals), acc)
    );
  }
}

/// Pack a Rust call's variadic tail, leaving the arguments untouched for fixed-arity callees and for
/// calls that supply fewer arguments than the callee's fixed parameters.
[[nodiscard]] AlVal xar_rust_pack_args(auto vals, auto k) {
  if ((k < int64_t{0}) || (xar_proper_list_len(vals) < k)) {
    return vals;
  } else {
    return xar_rust_pack_args_loop(vals, k, nullptr);
  }
}

/// Fixed parameter count of a variadic callee for a Rust call site, or -1 when the target is not a
/// variadic function or when a lexical binding shadows it (a shadowing binder renders under a
/// deduplicated name, so an unchanged spelling proves the call still reaches the global function).
[[nodiscard]] AlVal xar_varfn_call_k(auto hn, auto env, auto stbl, [[maybe_unused]] auto lang) {
  const auto k = xar_varfn_fixed_k(hn, env, stbl);
  if ((k < int64_t{0}) ||
    ((!al_is_null(env)) &&
      al_truthy([&]() -> AlVal {
        const auto u = xar_env_used(env);
        return ((!al_is_null(u)) && al_has(u, al_cat("__xar_loc_", hn)));
      }()))) {
    return int64_t{-1};
  } else {
    return k;
  }
}

/// Resolve a bare variant symbol against the enclosing module, unqualified imports, and top-level ADT
/// entries, returning nil keys when the symbol names no variant.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xar_resolve_adt_var_bare(auto raw, auto env, auto stbl) {
  const auto low = al_string_downcase(raw);
  const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_curmod(env); });
  if ((!al_is_null(cm)) && al_has(stbl, al_cat("__adt_", cm, "/", low))) {
    const auto bk = al_cat(cm, "/", low);
    return std::make_tuple(al_cat("__adt_", bk), bk, raw, cm);
  } else {
    const auto uq = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_unqual(env); });
    const auto tm = al_if(al_is_null(uq), [&]() { return nullptr; }, [&]() { return al_get(uq, low); });
    if ((!al_is_null(tm)) && al_has(stbl, al_cat("__adt_", tm, "/", low))) {
      const auto bk = al_cat(tm, "/", low);
      return std::make_tuple(al_cat("__adt_", bk), bk, raw, tm);
    } else {
      const auto ak = al_cat("__adt_", low);
      if (al_has(stbl, ak)) {
        return std::make_tuple(ak, low, raw, nullptr);
      } else {
        return std::make_tuple(nullptr, nullptr, raw, nullptr);
      }
    }
  }
}

/// Decide whether a slash-bearing variant symbol is a real `module/variant` reference, so a top-level
/// variant whose own name contains a slash (`|V/a|`) is never split at that slash.
[[nodiscard]] AlVal xar_adt_var_qual_p(auto raw, auto tm, auto meml, auto stbl) {
  if (al_truthy(xar_mod_has_type_p(tm, meml, stbl))) {
    return true;
  } else {
    return (!(al_truthy(xar_top_type_p(raw, stbl))));
  }
}

/// Resolve a variant constructor symbol across qualified, module-local, imported, and top-level ADT
/// entries in the symbol table.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xar_resolve_adt_var(auto raw, auto env, auto stbl) {
  if (al_is_null(stbl) || al_has(stbl, "__no_adt") || (!al_is_str(raw))) {
    return std::make_tuple(nullptr, nullptr, raw, nullptr);
  } else {
    const auto n = al_len(raw);
    const auto sl = al_if((al_equal(raw, "/") || al_equal(raw, "fx/") || al_equal(raw, "f64/")), [&]() { return int64_t{-1}; }, [&]() { return xar_last_slash_loop(raw, int64_t{0}, n, int64_t{-1}); });
    if ((sl > int64_t{0}) && (al_fx_add(sl, int64_t{1}) < n)) {
      const auto pfx = al_string_downcase(al_sub(raw, int64_t{0}, sl));
      const auto mem = al_sub(raw, al_fx_add(sl, int64_t{1}), n);
      const auto meml = al_string_downcase(mem);
      const auto al = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_aliases(env); });
      const auto tm = al_if(al_is_null(al), [&]() { return pfx; }, [&]() { return al_map_get_or(al, pfx, pfx); });
      const auto bk = al_cat(tm, "/", meml);
      const auto ak = al_cat("__adt_", bk);
      if (al_has(stbl, ak) && al_truthy(xar_adt_var_qual_p(raw, tm, meml, stbl))) {
        return std::make_tuple(ak, bk, mem, tm);
      } else {
        return xar_resolve_adt_var_bare(raw, env, stbl);
      }
    } else {
      return xar_resolve_adt_var_bare(raw, env, stbl);
    }
  }
}

/// Test whether a call head resolves to a declared ADT variant constructor.
[[nodiscard]] AlVal xar_adt_ctor_head_p(auto hn, auto env, auto stbl) {
  const auto [ak, _bk, _m, _tm] = xar_resolve_adt_var(hn, env, stbl);
  return (!al_is_null(ak));
}

/// Test whether a bare symbol resolves to a 0-field (unit) ADT variant in the active module scope.
[[nodiscard]] AlVal xar_adt_zero_field_in_p(auto pat, auto env, auto stbl) {
  if (al_is_sym(pat) && (!al_is_null(stbl))) {
    const auto [ak, bk, _m, _tm] = xar_resolve_adt_var(al_str(pat), env, stbl);
    return ((!al_is_null(ak)) && al_is_null(al_get(stbl, bk)));
  } else {
    return nullptr;
  }
}

/// Resolve a struct or ADT variant name to its canonical symbol-table key across module aliases,
/// current module, and imports.
[[nodiscard]] AlVal xar_stbl_resolve_key(auto hn, auto env, auto stbl) {
  if (al_is_null(stbl)) {
    return nullptr;
  } else {
    const auto n = al_len(hn);
    const auto sl = al_if((al_equal(hn, "/") || al_equal(hn, "fx/") || al_equal(hn, "f64/")), [&]() { return int64_t{-1}; }, [&]() { return xar_last_slash_loop(hn, int64_t{0}, n, int64_t{-1}); });
    if ((sl > int64_t{0}) && (al_fx_add(sl, int64_t{1}) < n)) {
      const auto pfx = al_string_downcase(al_sub(hn, int64_t{0}, sl));
      const auto meml = al_string_downcase(al_sub(hn, al_fx_add(sl, int64_t{1}), n));
      const auto al = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_aliases(env); });
      const auto tm = al_if(al_is_null(al), [&]() { return pfx; }, [&]() { return al_map_get_or(al, pfx, pfx); });
      const auto qk = al_cat(tm, "/", meml);
      if (al_has(stbl, qk)) {
        return qk;
      } else {
        return nullptr;
      }
    } else {
      const auto low = al_string_downcase(hn);
      const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_curmod(env); });
      if ((!al_is_null(cm)) && al_has(stbl, al_cat(cm, "/", low))) {
        return al_cat(cm, "/", low);
      } else {
        const auto uq = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_unqual(env); });
        const auto tm = al_if(al_is_null(uq), [&]() { return nullptr; }, [&]() { return al_get(uq, low); });
        if ((!al_is_null(tm)) && al_has(stbl, al_cat(tm, "/", low))) {
          return al_cat(tm, "/", low);
        } else if (al_has(stbl, hn)) {
          return hn;
        } else if (al_has(stbl, low)) {
          return low;
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Return true if a struct or variant name is registered in the symbol table within the current scope.
[[nodiscard]] AlVal xar_stbl_has_in_p(auto hn, auto env, auto stbl) {
  return (!(al_is_null(xar_stbl_resolve_key(hn, env, stbl))));
}

/// Fetch the ordered field-name list for a resolved struct or ADT variant from the symbol table.
[[nodiscard]] AlVal xar_stbl_get_fields_in(auto hn, auto env, auto stbl) {
  const auto k = xar_stbl_resolve_key(hn, env, stbl);
  if (al_is_null(k)) {
    return nullptr;
  } else {
    return al_get(stbl, k);
  }
}

/// Fetch the ordered raw field-type list (`nil` entries for untyped fields) for a resolved struct or ADT variant.
[[nodiscard]] AlVal xar_stbl_get_field_tys_in(auto hn, auto env, auto stbl) {
  const auto k = xar_stbl_resolve_key(hn, env, stbl);
  if (al_is_null(k)) {
    return nullptr;
  } else {
    return al_get(stbl, al_cat("__ftys_", al_string_downcase(k)));
  }
}

/// Top-level expression renderer handling literals, symbols, zero-field ADT constructors, vectors,
/// builtin forms, and indirect calls.
[[nodiscard]] AlVal xar_render_expr(auto expr, auto env, auto stbl, auto lang) {
  if (al_truthy(xar_t18_marker_p(expr))) {
    return xar_t18_expr(expr, env, stbl, lang);
  } else if (al_is_null(expr)) {
    return xar_lit_nil(lang);
  } else if (al_eq(expr, true) && al_is_null(al_get(xar_env_rmap(env), "t"))) {
    return xar_lit_true(lang);
  } else if (al_is_int(expr)) {
    return xar_render_int_lit(expr, lang);
  } else if (al_is_f64(expr)) {
    return xar_f64_lit(expr, lang);
  } else if (al_is_str(expr)) {
    return xar_escape_str(expr);
  } else if (al_is_sym(expr)) {
    if (al_is_null(al_get(xar_env_rmap(env), al_str(expr))) &&
      al_truthy(xar_adt_zero_field_in_p(expr, env, stbl))) {
      const auto [ak, _bk, _m, tmod] = xar_resolve_adt_var(al_str(expr), env, stbl);
      const auto kw = xar_env_kw(env);
      const auto vname = xar_lookup_pascal_in(al_str(expr), env, stbl, kw, lang);
      if (al_equal(lang, "rust")) {
        const auto enum_raw = al_get(stbl, ak);
        const auto enum_key = al_if(al_is_null(tmod), [&]() { return enum_raw; }, [&]() { return al_cat(tmod, "/", enum_raw); });
        return al_cat(xar_lookup_pascal_in(enum_key, env, stbl, kw, lang), "::", vname);
      } else {
        return al_cat(vname, "()");
      }
    } else {
      return xar_env_lookup_in(al_str(expr), env, stbl, lang);
    }
  } else if (al_is_vec(expr)) {
    const auto [cnt, inner] = xar_peel_singleton_vec(expr, int64_t{0});
    if (cnt >= int64_t{2}) {
      return xar_repeat_wrap(
        (al_equal(lang, "rust") ? "vec![" : "["),
        "]",
        cnt,
        xar_render_expr(inner, env, stbl, lang)
      );
    } else {
      const auto vals = xar_render_expr_list(xar_vec_to_list(expr), env, stbl, lang, nullptr);
      return xar_fmt_delim(
        (al_equal(lang, "rust") ? "vec![" : "["),
        "]",
        vals,
        xar_lang_unit(lang),
        nullptr,
        int64_t{100}
      );
    }
  } else if (al_is_pair(expr)) {
    const auto hd = al_head(expr);
    if (al_is_sym(hd)) {
      return xar_render_builtin_expr(expr, env, stbl, lang);
    } else {
      const auto fn = xar_wrap_recv(xar_render_expr(hd, env, stbl, lang));
      const auto vals = xar_render_expr_list(al_tail(expr), env, stbl, lang, nullptr);
      return xar_fmt_delim(al_cat(fn, "("), ")", vals, xar_lang_unit(lang), nullptr, int64_t{100});
    }
  } else {
    return xar_lit_nil(lang);
  }
}

/// Expression-mode helper for (match ...) in Python
/// Compile an Alien match pattern into an inline Python boolean test expression for expression-mode
/// `(match ...)`.
/// Compile an Alien match pattern into a host boolean condition expression for Py, JS/TS, or Rust.
// local
[[nodiscard]] AlVal xar_pjtr_m_pat_cond_in(auto pat, auto scrut, auto env, auto stbl, auto lang) {
  const auto is_py = al_equal(lang, "py");
  const auto is_rs = al_equal(lang, "rust");
  const auto t_lit = (al_truthy(is_py) ? "True" : "true");
  const auto f_lit = (al_truthy(is_py) ? "False" : "false");
  const auto eq_op = ((al_truthy(is_py) || al_truthy(is_rs)) ? " == " : " === ");
  const auto nil_chk = [&]() -> AlVal {
    if (al_truthy(is_py)) {
      return al_cat("(", scrut, " is None)");
    } else if (al_truthy(is_rs)) {
      return al_cat(xar_wrap_recv(scrut), ".is_none()");
    } else {
      return al_cat("(", scrut, " === null)");
    }
  }();
  const auto true_chk = [&]() -> AlVal {
    if (al_truthy(is_py)) {
      return al_cat("(", scrut, " is True)");
    } else if (al_truthy(is_rs)) {
      return al_cat("(", scrut, " == true)");
    } else {
      return al_cat("(", scrut, " === true)");
    }
  }();
  if (al_is_null(pat)) {
    return nil_chk;
  } else if (al_eq(pat, true)) {
    return true_chk;
  } else if (al_is_int(pat) || al_is_f64(pat)) {
    if (al_truthy(is_py)) {
      return al_cat("al_equal(", scrut, ", ", xar_num_lit(pat, "py"), ")");
    } else {
      return al_cat("(", scrut, eq_op, xar_num_lit(pat, lang), ")");
    }
  } else if (al_is_str(pat)) {
    return al_cat("(", scrut, eq_op, xar_escape_str(pat), ")");
  } else if (al_is_sym(pat)) {
    const auto nm = al_str(pat);
    if (al_equal(nm, "nil")) {
      return nil_chk;
    } else if (al_equal(nm, "t")) {
      return true_chk;
    } else if (al_truthy(xar_adt_zero_field_in_p(pat, env, stbl))) {
      return xar_pjtr_m_pat_struct_in(nm, nullptr, nullptr, scrut, env, stbl, lang);
    } else {
      return t_lit;
    }
  } else if (!al_is_pair(pat)) {
    return t_lit;
  } else if (al_is_sym(al_head(pat)) && al_eq(al_head(pat), al_sym("quote"))) {
    const auto qv = al_head(al_tail(pat));
    if (al_truthy(is_py)) {
      return al_cat("al_equal(", scrut, ", ", xar_render_quote(qv, "py"), ")");
    } else if ((!al_truthy(is_rs)) && (al_is_pair(qv) || al_is_vec(qv))) {
      return al_cat("(al_equal(", scrut, ", ", xar_render_quote(qv, lang), ") === true)");
    } else {
      return al_cat("(", scrut, eq_op, xar_render_quote(qv, lang), ")");
    }
  } else if (al_is_sym(al_head(pat)) && al_eq(al_head(pat), al_sym("__xa_vec_lit"))) {
    if (al_truthy(is_py)) {
      return al_cat("al_equal(", scrut, ", ", xar_render_quote(pat, "py"), ")");
    } else if (al_truthy(is_rs)) {
      return al_cat("(", scrut, " == ", xar_render_quote(pat, "rust"), ")");
    } else {
      return al_cat("(al_equal(", scrut, ", ", xar_render_quote(pat, lang), ") === true)");
    }
  } else if (al_is_sym(al_head(pat))) {
    const auto hn = al_str(al_head(pat));
    const auto args = al_tail(pat);
    if (al_equal(hn, "or")) {
      return xar_pjtr_m_pat_or_in(args, scrut, env, stbl, lang, nullptr);
    } else if (al_equal(hn, "cons")) {
      if (xar_proper_list_len(args) == int64_t{2}) {
        return xar_pjtr_m_pat_pair_in(
          scrut,
          xar_pjtr_m_pat_cond_in(al_head(args), al_cat("head(", scrut, ")"), env, stbl, lang),
          xar_pjtr_m_pat_cond_in(
            al_head(al_tail(args)),
            al_cat("tail(", scrut, ")"),
            env,
            stbl,
            lang
          ),
          lang
        );
      } else {
        return f_lit;
      }
    } else if (al_equal(hn, "list")) {
      return xar_pjtr_m_pat_list_in(args, scrut, env, stbl, lang);
    } else if (al_equal(hn, "vec")) {
      return xar_pjtr_m_pat_vec_in(
        args,
        int64_t{0},
        xar_proper_list_len(args),
        scrut,
        env,
        stbl,
        lang,
        nullptr
      );
    } else if (al_truthy(xar_stbl_has_in_p(hn, env, stbl))) {
      return xar_pjtr_m_pat_struct_in(
        hn,
        xar_stbl_get_fields_in(hn, env, stbl),
        args,
        scrut,
        env,
        stbl,
        lang
      );
    } else {
      return f_lit;
    }
  } else {
    return f_lit;
  }
}

/// Combine `is_pair`/`isPair` with head and tail sub-conditions for Py, JS/TS, or Rust.
// local
[[nodiscard]] AlVal xar_pjtr_m_pat_pair_in(auto scrut, auto c0, auto c1, auto lang) {
  return xar_lang_case(
    lang,
    al_cat("(is_pair(", scrut, ") and ", c0, " and ", c1, ")"),
    al_cat("(isPair(", scrut, ") && ", c0, " && ", c1, ")"),
    xar_rust_and_parts(xar_rust_keep_nontrivial(al_list(al_cat("is_pair(", scrut, ")"), c0, c1), nullptr))
  );
}

/// Combine sub-pattern tests of an `(or ...)` pattern into a host disjunction.
// local
[[nodiscard]] AlVal xar_pjtr_m_pat_or_in(auto pats, auto scrut, auto env, auto stbl, auto lang, auto acc) {
  if (!al_is_pair(pats)) {
    if (al_is_null(acc)) {
      if (al_equal(lang, "py")) {
        return "False";
      } else {
        return "false";
      }
    } else {
      return al_cat("(", al_string_join(al_reverse(acc), (al_equal(lang, "py") ? " or " : " || ")), ")");
    }
  } else {
    return xar_pjtr_m_pat_or_in(
      al_tail(pats),
      scrut,
      env,
      stbl,
      lang,
      al_cons(xar_pjtr_m_pat_cond_in(al_head(pats), scrut, env, stbl, lang), acc)
    );
  }
}

/// Compile a `(list ...)` pattern into nested pair checks terminated by nil check.
// local
[[nodiscard]] AlVal xar_pjtr_m_pat_list_in(auto pats, auto scrut, auto env, auto stbl, auto lang) {
  if (!al_is_pair(pats)) {
    return xar_lang_case(
      lang,
      al_cat("(", scrut, " is None)"),
      al_cat("(", scrut, " === null)"),
      al_cat(xar_wrap_recv(scrut), ".is_none()")
    );
  } else {
    return xar_pjtr_m_pat_pair_in(
      scrut,
      xar_pjtr_m_pat_cond_in(al_head(pats), al_cat("head(", scrut, ")"), env, stbl, lang),
      xar_pjtr_m_pat_list_in(al_tail(pats), al_cat("tail(", scrut, ")"), env, stbl, lang),
      lang
    );
  }
}

/// Compile a `(vec ...)` pattern into a host vector/array type + length + per-index conjunction.
// local
[[nodiscard]] AlVal xar_pjtr_m_pat_vec_in(auto pats, auto idx, auto n, auto scrut, auto env, auto stbl, auto lang, auto acc) {
  if (!al_is_pair(pats)) {
    const auto hdr = xar_lang_case(
      lang,
      al_cat("isinstance(", scrut, ", list) and len(", scrut, ") == ", al_str(n)),
      al_cat("Array.isArray(", scrut, ") && ", scrut, ".length === ", al_str(n)),
      al_cat("is_vec(", scrut, ") && ", xar_wrap_recv(scrut), ".len() == ", al_str(n))
    );
    const auto rev = al_reverse(acc);
    const auto subs = al_if(al_equal(lang, "rust"), [&]() { return xar_rust_keep_nontrivial(rev, nullptr); }, [&]() { return rev; });
    const auto sep = (al_equal(lang, "py") ? " and " : " && ");
    return al_cat("(", al_string_join(al_cons(hdr, subs), sep), ")");
  } else {
    return xar_pjtr_m_pat_vec_in(
      al_tail(pats),
      al_fx_add(idx, int64_t{1}),
      n,
      scrut,
      env,
      stbl,
      lang,
      al_cons(xar_pjtr_m_pat_cond_in(
        al_head(pats),
        al_cat(scrut, "[", al_str(idx), "]"),
        env,
        stbl,
        lang
      ), acc)
    );
  }
}

/// Build field-access sub-conditions for every non-trivial field pattern of a struct or ADT match.
// local
[[nodiscard]] AlVal xar_pjtr_m_pat_struct_fields_in(auto fields, auto args, auto scrut, auto env, auto stbl, auto lang, auto acc) {
  if ((!al_is_pair(fields)) || (!al_is_pair(args))) {
    return al_reverse(acc);
  } else {
    const auto f = xar_sanitize_ident(al_str(al_head(fields)), lang, xar_stbl_kw(stbl, lang));
    const auto sub = xar_pjtr_m_pat_cond_in(al_head(args), al_cat(scrut, ".", f), env, stbl, lang);
    const auto t_lit = (al_equal(lang, "py") ? "True" : "true");
    return xar_pjtr_m_pat_struct_fields_in(
      al_tail(fields),
      al_tail(args),
      scrut,
      env,
      stbl,
      lang,
      al_if(al_equal(sub, t_lit), [&]() { return acc; }, [&]() { return al_cons(sub, acc); })
    );
  }
}

/// Compile a struct or ADT variant test with all non-trivial field sub-conditions.
[[nodiscard]] AlVal xar_pjtr_m_pat_struct_in(auto hn, auto fields, auto args, auto scrut, auto env, auto stbl, auto lang) {
  const auto kw = xar_stbl_kw(stbl, lang);
  const auto hdr = xar_lang_case(
    lang,
    al_cat("isinstance(", scrut, ", ", xar_lookup_pascal_in(hn, env, stbl, kw, "py"), ")"),
    [&]() -> AlVal {
      const auto [adt_key, _bk, vmem, tmod] = xar_resolve_adt_var(hn, env, stbl);
      if (!al_is_null(adt_key)) {
        const auto tlow = al_get(stbl, adt_key);
        const auto dkey = al_if(al_is_null(tmod), [&]() { return tlow; }, [&]() { return al_cat(tmod, "/", tlow); });
        const auto dt = al_get(stbl, al_cat("__adt_dtag_", dkey));
        const auto dtag = al_if(al_is_null(dt), [&]() { return "tag"; }, [&]() { return dt; });
        const auto tag_s = [&]() -> AlVal {
          if (al_equal(lang, "ts")) {
            const auto qlow = al_if(al_is_null(tmod), [&]() { return al_string_downcase(vmem); }, [&]() { return al_cat(tmod, "/", al_string_downcase(vmem)); });
            const auto hit = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__pascal_", qlow)); });
            const auto base = al_if(al_is_null(hit), [&]() { return xar_pascal_loop(vmem, int64_t{0}, al_len(vmem), true, nullptr); }, [&]() { return hit; });
            return xar_fix_ident_head(base, kw);
          } else {
            return xar_lookup_pascal_in(hn, env, stbl, kw, lang);
          }
        }();
        return al_cat("(", scrut, " !== null && typeof ", scrut, " === \"object\" && ", scrut, ".", dtag, " === ", xar_escape_str(tag_s), ")");
      } else {
        return al_cat("isStruct(", scrut, ", ", xar_escape_str(xar_lookup_pascal_in(hn, env, stbl, kw, lang)), ")");
      }
    }(),
    [&]() -> AlVal {
      const auto [adt_key, _bk, _m, tmod] = xar_resolve_adt_var(hn, env, stbl);
      if (!al_is_null(adt_key)) {
        const auto enum_raw = al_get(stbl, adt_key);
        const auto enum_key = al_if(al_is_null(tmod), [&]() { return enum_raw; }, [&]() { return al_cat(tmod, "/", enum_raw); });
        const auto vname = xar_lookup_pascal_in(hn, env, stbl, kw, "rust");
        const auto ename = xar_lookup_pascal_in(enum_key, env, stbl, kw, "rust");
        if (al_is_null(fields)) {
          return al_cat("matches!(", scrut, ", ", ename, "::", vname, ")");
        } else {
          return al_cat("matches!(", scrut, ", ", ename, "::", vname, "(..))");
        }
      } else {
        return al_cat("is_struct(", scrut, ", ", xar_escape_str(xar_lookup_pascal_in(hn, env, stbl, kw, "rust")), ")");
      }
    }()
  );
  const auto subs = xar_pjtr_m_pat_struct_fields_in(fields, args, scrut, env, stbl, lang, nullptr);
  const auto sep = (al_equal(lang, "py") ? " and " : " && ");
  if (al_is_null(subs)) {
    return hdr;
  } else {
    return al_cat("(", al_string_join(al_cons(hdr, subs), sep), ")");
  }
}

/// Compile an Alien match pattern into a Python boolean condition expression.
[[nodiscard]] AlVal xar_pat_expr_cond_in(auto pat, auto scrut, auto env, auto stbl) {
  return xar_pjtr_m_pat_cond_in(pat, scrut, env, stbl, "py");
}

/// Extract `(var-sym . access-expr)` bindings from a pattern for expression-mode `match` or `if`-chain
/// lowering.
[[nodiscard]] AlVal xar_pat_collect_binds_in(auto pat, auto access, auto env, auto stbl, auto lang, auto acc) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_f64(pat) || al_is_str(pat)) {
    return acc;
  } else if (al_is_sym(pat)) {
    const auto nm = al_str(pat);
    if (al_equal(nm, "_") ||
      al_equal(nm, "nil") ||
      al_equal(nm, "t") ||
      al_truthy(xar_adt_zero_field_in_p(pat, env, stbl))) {
      return acc;
    } else {
      return al_cons(al_cons(pat, access), acc);
    }
  } else if (!al_is_pair(pat)) {
    return acc;
  } else if (al_is_sym(al_head(pat)) &&
    (al_eq(al_head(pat), al_sym("quote")) ||
      al_eq(al_head(pat), al_sym("__xa_vec_lit")) ||
      al_eq(al_head(pat), al_sym("or")))) {
    return acc;
  } else if (al_is_sym(al_head(pat))) {
    const auto hn = al_str(al_head(pat));
    const auto args = al_tail(pat);
    if (al_equal(hn, "cons") && (xar_proper_list_len(args) == int64_t{2})) {
      const auto hacc = al_cat("head(", access, ")");
      const auto tacc = al_cat("tail(", access, ")");
      return xar_pat_collect_binds_in(
        al_head(al_tail(args)),
        tacc,
        env,
        stbl,
        lang,
        xar_pat_collect_binds_in(al_head(args), hacc, env, stbl, lang, acc)
      );
    } else if (al_equal(hn, "list")) {
      return xar_pat_collect_list_binds_in(args, access, env, stbl, lang, acc);
    } else if (al_equal(hn, "vec")) {
      return xar_pat_collect_vec_binds_in(args, int64_t{0}, access, env, stbl, lang, acc);
    } else if (al_truthy(xar_stbl_has_in_p(hn, env, stbl))) {
      return xar_pat_collect_struct_binds_in(
        xar_stbl_get_fields_in(hn, env, stbl),
        args,
        access,
        env,
        stbl,
        lang,
        acc
      );
    } else {
      return acc;
    }
  } else {
    return acc;
  }
}

/// Recursively collect variable bindings from each element of a `(list ...)` pattern via `head`/`tail`
/// chains.
[[nodiscard]] AlVal xar_pat_collect_list_binds_in(auto pats, auto access, auto env, auto stbl, auto lang, auto acc) {
  if (!al_is_pair(pats)) {
    return acc;
  } else {
    return xar_pat_collect_list_binds_in(
      al_tail(pats),
      al_cat("tail(", access, ")"),
      env,
      stbl,
      lang,
      xar_pat_collect_binds_in(
        al_head(pats),
        al_cat("head(", access, ")"),
        env,
        stbl,
        lang,
        acc
      )
    );
  }
}

/// Recursively collect variable bindings from each indexed slot of a `(vec ...)` pattern.
[[nodiscard]] AlVal xar_pat_collect_vec_binds_in(auto pats, auto idx, auto access, auto env, auto stbl, auto lang, auto acc) {
  if (!al_is_pair(pats)) {
    return acc;
  } else {
    return xar_pat_collect_vec_binds_in(
      al_tail(pats),
      al_fx_add(idx, int64_t{1}),
      access,
      env,
      stbl,
      lang,
      xar_pat_collect_binds_in(
        al_head(pats),
        al_cat(access, "[", al_str(idx), "]"),
        env,
        stbl,
        lang,
        acc
      )
    );
  }
}

/// Recursively collect variable bindings from each named field of a struct/variant pattern.
[[nodiscard]] AlVal xar_pat_collect_struct_binds_in(auto fields, auto args, auto access, auto env, auto stbl, auto lang, auto acc) {
  if ((!al_is_pair(fields)) || (!al_is_pair(args))) {
    return acc;
  } else {
    const auto f = xar_sanitize_ident(al_str(al_head(fields)), lang, xar_stbl_kw(stbl, lang));
    const auto facc = al_cat(access, ".", f);
    return xar_pat_collect_struct_binds_in(
      al_tail(fields),
      al_tail(args),
      access,
      env,
      stbl,
      lang,
      xar_pat_collect_binds_in(al_head(args), facc, env, stbl, lang, acc)
    );
  }
}

/// Pattern variable set helpers (for `or`-pattern shared bindings & expansion)
[[nodiscard]] AlVal xar_pat_bind_vars_in(auto pat, auto env, auto stbl, auto acc) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_f64(pat) || al_is_str(pat)) {
    return acc;
  } else if (al_is_sym(pat)) {
    const auto nm = al_str(pat);
    if (al_equal(nm, "_") ||
      al_equal(nm, "nil") ||
      al_equal(nm, "t") ||
      al_truthy(xar_adt_zero_field_in_p(pat, env, stbl))) {
      return acc;
    } else {
      return al_put(acc, nm, true);
    }
  } else if (!al_is_pair(pat)) {
    return acc;
  } else if (al_is_sym(al_head(pat)) &&
    (al_eq(al_head(pat), al_sym("quote")) || al_eq(al_head(pat), al_sym("__xa_vec_lit")))) {
    return acc;
  } else if (al_is_sym(al_head(pat))) {
    return xar_pats_bind_vars_in(al_tail(pat), env, stbl, acc);
  } else {
    return acc;
  }
}

[[nodiscard]] AlVal xar_pats_bind_vars_in(auto ps, auto env, auto stbl, auto acc) {
  if (!al_is_pair(ps)) {
    return acc;
  } else {
    return xar_pats_bind_vars_in(
      al_tail(ps),
      env,
      stbl,
      xar_pat_bind_vars_in(al_head(ps), env, stbl, acc)
    );
  }
}

[[nodiscard]] AlVal xar_map_same_keys_loop(auto ks, auto b) {
  if (al_is_null(ks)) {
    return true;
  } else if (!(al_has(b, al_head(ks)))) {
    return nullptr;
  } else {
    return xar_map_same_keys_loop(al_tail(ks), b);
  }
}

[[nodiscard]] AlVal xar_map_same_keys_p(auto a, auto b) {
  return al_and(
    (al_len(a) == al_len(b)),
    [&]() -> AlVal {
      return xar_map_same_keys_loop(al_map_keys(a), b);
    }
  );
}

[[nodiscard]] AlVal xar_or_same_vars_loop(auto ps, auto v0, auto env, auto stbl) {
  if (!al_is_pair(ps)) {
    return al_is_null(ps);
  } else if (!(al_truthy(xar_map_same_keys_p(v0, xar_pat_bind_vars_in(al_head(ps), env, stbl, AlMap{}))))) {
    return nullptr;
  } else {
    return xar_or_same_vars_loop(al_tail(ps), v0, env, stbl);
  }
}

[[nodiscard]] AlVal xar_or_same_vars_in_p(auto ps, auto env, auto stbl) {
  if (!al_is_pair(ps)) {
    return nullptr;
  } else {
    const auto v0 = xar_pat_bind_vars_in(al_head(ps), env, stbl, AlMap{});
    return xar_or_same_vars_loop(al_tail(ps), v0, env, stbl);
  }
}

[[nodiscard]] AlVal xar_shared_add_vars(auto ks, auto rmap, auto shared) {
  if (al_is_null(ks)) {
    return shared;
  } else {
    const auto k = al_head(ks);
    const auto v = al_get(rmap, k);
    return xar_shared_add_vars(
      al_tail(ks),
      rmap,
      al_if(al_is_null(v), [&]() { return shared; }, [&]() { return al_put(shared, k, v); })
    );
  }
}

[[nodiscard]] AlVal xar_pat_has_or_binds_in_p(auto pat, auto env, auto stbl) {
  if ((!al_is_pair(pat)) || (!al_is_sym(al_head(pat)))) {
    return nullptr;
  } else if (al_eq(al_head(pat), al_sym("quote")) || al_eq(al_head(pat), al_sym("__xa_vec_lit"))) {
    return nullptr;
  } else if (al_equal(al_str(al_head(pat)), "or")) {
    return (al_len(xar_pats_bind_vars_in(al_tail(pat), env, stbl, AlMap{})) > int64_t{0});
  } else {
    return xar_pats_has_or_binds_in_p(al_tail(pat), env, stbl);
  }
}

[[nodiscard]] AlVal xar_pats_has_or_binds_in_p(auto ps, auto env, auto stbl) {
  if (!al_is_pair(ps)) {
    return nullptr;
  } else if (al_truthy(xar_pat_has_or_binds_in_p(al_head(ps), env, stbl))) {
    return true;
  } else {
    return xar_pats_has_or_binds_in_p(al_tail(ps), env, stbl);
  }
}

[[nodiscard]] AlVal xar_pat_cart_prepend_one(auto h, auto tails, auto acc) {
  if (al_is_null(tails)) {
    return al_reverse(acc);
  } else {
    return xar_pat_cart_prepend_one(h, al_tail(tails), al_cons(al_cons(h, al_head(tails)), acc));
  }
}

[[nodiscard]] AlVal xar_pat_cart_prepend(auto heads, auto tails, auto acc) {
  if (al_is_null(heads)) {
    return acc;
  } else {
    return xar_pat_cart_prepend(
      al_tail(heads),
      tails,
      xar_append_fast(acc, xar_pat_cart_prepend_one(al_head(heads), tails, nullptr))
    );
  }
}

[[nodiscard]] AlVal xar_pat_expand_args(auto args, auto env, auto stbl) {
  if (!al_is_pair(args)) {
    return al_list(nullptr);
  } else {
    const auto h_alts = xar_pat_expand_ors_in(al_head(args), env, stbl);
    const auto t_alts = xar_pat_expand_args(al_tail(args), env, stbl);
    return xar_pat_cart_prepend(h_alts, t_alts, nullptr);
  }
}

[[nodiscard]] AlVal xar_pat_wrap_head(auto hd, auto combos, auto acc) {
  if (al_is_null(combos)) {
    return al_reverse(acc);
  } else {
    return xar_pat_wrap_head(hd, al_tail(combos), al_cons(al_cons(hd, al_head(combos)), acc));
  }
}

[[nodiscard]] AlVal xar_pat_expand_or_list(auto ps, auto env, auto stbl, auto acc) {
  if (!al_is_pair(ps)) {
    return acc;
  } else {
    return xar_pat_expand_or_list(
      al_tail(ps),
      env,
      stbl,
      xar_append_fast(acc, xar_pat_expand_ors_in(al_head(ps), env, stbl))
    );
  }
}

[[nodiscard]] AlVal xar_pat_expand_ors_in(auto pat, auto env, auto stbl) {
  if (!(al_truthy(xar_pat_has_or_binds_in_p(pat, env, stbl)))) {
    return al_list(pat);
  } else if (al_equal(al_str(al_head(pat)), "or")) {
    return xar_pat_expand_or_list(al_tail(pat), env, stbl, nullptr);
  } else {
    return xar_pat_wrap_head(al_head(pat), xar_pat_expand_args(al_tail(pat), env, stbl), nullptr);
  }
}

[[nodiscard]] AlVal xar_or_plain_clauses(auto alts, auto body, auto rem) {
  if (al_is_null(alts)) {
    return rem;
  } else {
    return al_cons(al_cons(al_head(alts), body), xar_or_plain_clauses(al_tail(alts), body, rem));
  }
}

[[nodiscard]] AlVal xar_negate_cond_list(auto conds, auto lang, auto acc) {
  if (al_is_null(conds)) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(conds);
    const auto nc = al_if(al_equal(lang, "py"), [&]() { return al_cat("(not ", c, ")"); }, [&]() { return al_cat("(!", xar_wrap_recv(c), ")"); });
    return xar_negate_cond_list(al_tail(conds), lang, al_cons(nc, acc));
  }
}

[[nodiscard]] AlVal xar_prepend_prev_negs(auto prev_conds, auto cond_s, auto lang) {
  if (al_is_null(prev_conds)) {
    return cond_s;
  } else {
    const auto negs = xar_negate_cond_list(al_reverse(prev_conds), lang, nullptr);
    const auto sep = (al_equal(lang, "py") ? " and " : " && ");
    return al_cat("(", al_string_join(xar_append_fast(negs, al_list(cond_s)), sep), ")");
  }
}

/// Split a `match` clause into `(values pattern has-guard guard-expr body-forms)`, handling optional
/// `:when` guards.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xar_split_match_clause(auto cl) {
  if (al_is_pair(cl) &&
    al_is_pair(al_tail(cl)) &&
    al_is_pair(al_tail(al_tail(cl))) &&
    al_is_sym(al_head(al_tail(cl))) &&
    al_equal(al_string_downcase(al_str(al_head(al_tail(cl)))), ":when") &&
    al_is_pair(al_tail(al_tail(al_tail(cl))))) {
    return std::make_tuple(al_head(cl), true, al_head(al_tail(al_tail(cl))), al_tail(al_tail(al_tail(cl))));
  } else {
    return std::make_tuple(al_if(al_is_pair(cl), [&]() { return al_head(cl); }, [&]() { return al_sym("_"); }), nullptr, nullptr, al_if(al_is_pair(cl), [&]() { return al_tail(cl); }, [&]() { return al_list(nullptr); }));
  }
}

/// Separate a `recv-match` clause list into pattern clauses plus an optional `(:after timeout ...)`
/// fallback.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xar_split_recv_clauses(auto clauses, auto acc_p) {
  if (!al_is_pair(clauses)) {
    return std::make_tuple(al_reverse(acc_p), nullptr, nullptr, nullptr);
  } else {
    const auto cl = al_head(clauses);
    if (al_is_pair(cl) &&
      al_is_pair(al_head(cl)) &&
      al_is_sym(al_head(al_head(cl))) &&
      al_equal(al_string_downcase(al_str(al_head(al_head(cl)))), ":after")) {
      const auto a0 = al_head(cl);
      const auto to_e = al_if(al_is_pair(al_tail(a0)), [&]() { return al_head(al_tail(a0)); }, [&]() { return int64_t{0}; });
      const auto abody = al_if(al_is_null(al_tail(cl)), [&]() { return al_list(nullptr); }, [&]() { return al_tail(cl); });
      return std::make_tuple(al_reverse(acc_p), true, to_e, abody);
    } else {
      return xar_split_recv_clauses(al_tail(clauses), al_cons(cl, acc_p));
    }
  }
}

[[nodiscard]] AlVal xar_pat_is_adt_in_p(auto pat, auto env, auto stbl) {
  if (al_is_pair(pat) && al_is_sym(al_head(pat)) && al_equal(al_str(al_head(pat)), "or")) {
    return xar_pats_any_adt_in_p(al_tail(pat), env, stbl);
  } else if (al_is_pair(pat) &&
    al_is_sym(al_head(pat)) &&
    al_truthy(xar_adt_ctor_head_p(al_str(al_head(pat)), env, stbl))) {
    return true;
  } else if (al_is_sym(pat) &&
    al_truthy([&]() -> AlVal {
      const auto sn = al_string_downcase(al_str(pat));
      return al_and(
        (!(al_equal(sn, "_"))),
        [&]() -> AlVal {
          return al_and(
            (!(al_equal(sn, "else"))),
            [&]() -> AlVal {
              return al_and(
                (!(al_equal(sn, "t"))),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_equal(sn, "nil"))),
                    [&]() -> AlVal {
                      return xar_adt_ctor_head_p(al_str(pat), env, stbl);
                    }
                  );
                }
              );
            }
          );
        }
      );
    }())) {
    return true;
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xar_pats_any_adt_in_p(auto ps, auto env, auto stbl) {
  if (!al_is_pair(ps)) {
    return nullptr;
  } else if (al_truthy(xar_pat_is_adt_in_p(al_head(ps), env, stbl))) {
    return true;
  } else {
    return xar_pats_any_adt_in_p(al_tail(ps), env, stbl);
  }
}

/// Detect whether any clause in a `match` discriminates on an ADT variant (so bare `t` acts as a
/// wildcard fallback rather than boolean true).
[[nodiscard]] AlVal xar_match_adt_in_p(auto clauses, auto env, auto stbl) {
  if ((!al_is_pair(clauses)) || al_is_null(stbl)) {
    return nullptr;
  } else {
    const auto cl = al_head(clauses);
    if (!al_is_pair(cl)) {
      return xar_match_adt_in_p(al_tail(clauses), env, stbl);
    } else if (al_truthy(xar_pat_is_adt_in_p(al_head(cl), env, stbl))) {
      return true;
    } else {
      return xar_match_adt_in_p(al_tail(clauses), env, stbl);
    }
  }
}

[[nodiscard]] AlVal xar_py_wrap_pat_guard(auto bnds, auto guard, auto env, auto stbl) {
  if (al_is_null(bnds)) {
    return xar_render_cond(guard, env, stbl, "py");
  } else {
    const auto [ps, as, env2] = xar_py_pat_binds_prep(bnds, env, nullptr, nullptr);
    const auto gstr = xar_render_cond(guard, env2, stbl, "py");
    return al_cat("(lambda ", al_string_join(ps, ", "), ": ", gstr, ")(", al_string_join(as, ", "), ")");
  }
}

[[nodiscard]] AlVal xar_py_match_expr_or_alts(auto mv, auto alts, auto guard, auto body, auto rem, auto env, auto stbl, auto is_adt, auto prev_conds) {
  if (al_is_null(alts)) {
    return xar_py_match_expr_loop(mv, rem, env, stbl, is_adt);
  } else {
    const auto pat = al_head(alts);
    const auto is_wild = al_or(
      al_eq(pat, al_sym("_")),
      [&]() -> AlVal {
        return al_and(is_adt, [&]() -> AlVal { return al_eq(pat, true); });
      }
    );
    const auto cond_s = al_if(al_truthy(is_wild), [&]() { return "True"; }, [&]() { return xar_pat_expr_cond_in(pat, mv, env, stbl); });
    const auto bnds = al_if(al_truthy(is_wild), [&]() { return nullptr; }, [&]() { return al_reverse(xar_pat_collect_binds_in(pat, mv, env, stbl, "py", nullptr)); });
    const auto b_expr = xar_py_wrap_pat_binds(bnds, body, env, stbl);
    const auto g_expr = xar_py_wrap_pat_guard(bnds, guard, env, stbl);
    const auto c1 = al_if(al_equal(cond_s, "True"), [&]() { return g_expr; }, [&]() { return al_cat("(", cond_s, " and ", g_expr, ")"); });
    const auto full_cond = xar_prepend_prev_negs(prev_conds, c1, "py");
    return al_cat("(", b_expr, " if ", full_cond, " else ", xar_py_match_expr_or_alts(
      mv,
      al_tail(alts),
      guard,
      body,
      rem,
      env,
      stbl,
      is_adt,
      al_cons(cond_s, prev_conds)
    ), ")");
  }
}

/// Tail-recursively lower expression-position `(match ...)` in Python into O(N)-assembled conditional frames.
// local
[[nodiscard]] std::string xar_py_match_expr_tail(auto mv, auto clauses, auto env, auto stbl, auto is_adt, auto frames) {
  if (!al_is_pair(clauses)) {
    return xar_andor_chain(frames, "None", "py");
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return xar_py_match_expr_tail(mv, rem, env, stbl, is_adt, frames);
    } else {
      const auto [pat, has_g, guard, raw_body] = xar_split_match_clause(cl);
      const auto body = al_if(al_is_null(raw_body), [&]() { return al_list(nullptr); }, [&]() { return raw_body; });
      if (al_truthy(xar_pat_has_or_binds_in_p(pat, env, stbl))) {
        const auto alts = xar_pat_expand_ors_in(pat, env, stbl);
        if (al_truthy(has_g)) {
          return xar_andor_chain(
            frames,
            xar_py_match_expr_or_alts(mv, alts, guard, body, rem, env, stbl, is_adt, nullptr),
            "py"
          );
        } else {
          return xar_py_match_expr_tail(
            mv,
            xar_or_plain_clauses(alts, body, rem),
            env,
            stbl,
            is_adt,
            frames
          );
        }
      } else {
        const auto is_wild = al_or(
          al_eq(pat, al_sym("_")),
          [&]() -> AlVal {
            return al_and(is_adt, [&]() -> AlVal { return al_eq(pat, true); });
          }
        );
        const auto cond_s = al_if(al_truthy(is_wild), [&]() { return "True"; }, [&]() { return xar_pat_expr_cond_in(pat, mv, env, stbl); });
        const auto bnds = al_if(al_truthy(is_wild), [&]() { return nullptr; }, [&]() { return al_reverse(xar_pat_collect_binds_in(pat, mv, env, stbl, "py", nullptr)); });
        const auto b_expr = xar_py_wrap_pat_binds(bnds, body, env, stbl);
        const auto g_expr = al_if(al_truthy(has_g), [&]() { return xar_py_wrap_pat_guard(bnds, guard, env, stbl); }, [&]() { return nullptr; });
        const auto full_cond = [&]() -> AlVal {
          if (!al_truthy(has_g)) {
            return cond_s;
          } else if (al_equal(cond_s, "True")) {
            return g_expr;
          } else {
            return al_cat("(", cond_s, " and ", g_expr, ")");
          }
        }();
        if ((!al_truthy(has_g)) && al_equal(cond_s, "True")) {
          return xar_andor_chain(frames, b_expr, "py");
        } else {
          return xar_py_match_expr_tail(
            mv,
            rem,
            env,
            stbl,
            is_adt,
            al_cons(std::vector<AlVal>{al_sym("or-cond"), full_cond, b_expr}, frames)
          );
        }
      }
    }
  }
}

/// Lower expression-position `(match ...)` in Python into nested ternary expressions with optional
/// `:when` guards and pattern bindings.
[[nodiscard]] AlVal xar_py_match_expr_loop(auto mv, auto clauses, auto env, auto stbl, auto is_adt) {
  return xar_py_match_expr_tail(mv, clauses, env, stbl, is_adt, nullptr);
}

/// Lower expression-position `(recv-match ...)` in Python using `recv()` or `recv_timeout(...)` with
/// an `:after` timeout branch.
[[nodiscard]] AlVal xar_py_recv_match_expr(auto args, auto env, auto stbl) {
  const auto [pcls, has_after, to_e, abody] = xar_split_recv_clauses(args, nullptr);
  const auto is_adt = xar_match_adt_in_p(pcls, env, stbl);
  if (!al_truthy(has_after)) {
    const auto [mv, env2] = xar_env_alloc(al_sym("__xar_m"), env, "py", true);
    const auto body_s = xar_py_match_expr_loop(mv, pcls, env2, stbl, is_adt);
    return xar_py_fmt_iife_lambda(mv, body_s, "recv()");
  } else {
    const auto [msgv, env1] = xar_env_alloc(al_sym("__xar_msg"), env, "py", true);
    const auto [mv, env2] = xar_env_alloc(al_sym("__xar_m"), env1, "py", true);
    const auto tstr = xar_render_expr(to_e, env, stbl, "py");
    const auto a_expr = xar_render_progn_expr(abody, env1, stbl, "py");
    const auto m_expr = al_if(al_is_null(pcls), [&]() { return "None"; }, [&]() { return xar_py_match_expr_loop(mv, pcls, env2, stbl, is_adt); });
    const auto val_expr = al_if(al_is_null(pcls), [&]() { return "None"; }, [&]() { return xar_py_fmt_iife_lambda(mv, m_expr, al_cat(msgv, "[1]")); });
    const auto cond_body = xar_fmt_cond_expr(al_cat("(", msgv, " is None)"), a_expr, val_expr, "py");
    return xar_py_fmt_iife_lambda(msgv, cond_body, al_cat("recv_timeout(", tstr, ")"));
  }
}

/// Wrap a Python expression-mode match body or guard in an immediately invoked lambda binding
/// extracted pattern variables.
[[nodiscard]] AlVal xar_py_wrap_pat_binds(auto bnds, auto body, auto env, auto stbl) {
  if (al_is_null(bnds)) {
    return xar_render_progn_expr(body, env, stbl, "py");
  } else {
    const auto [ps, as, env2] = xar_py_pat_binds_prep(bnds, env, nullptr, nullptr);
    const auto bstr = xar_render_progn_expr(body, env2, stbl, "py");
    return al_cat("(lambda ", al_string_join(ps, ", "), ": ", bstr, ")(", al_string_join(as, ", "), ")");
  }
}

/// Allocate fresh Python parameter names for extracted `(sym . access-expr)` pattern bindings.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_py_pat_binds_prep(auto bnds, auto env, auto acc_ps, auto acc_as) {
  if (al_is_null(bnds)) {
    return std::make_tuple(al_reverse(acc_ps), al_reverse(acc_as), env);
  } else {
    const auto sym = al_head(al_head(bnds));
    const auto aexpr = al_tail(al_head(bnds));
    const auto [nm, env2] = xar_env_alloc(sym, env, "py", true);
    return xar_py_pat_binds_prep(al_tail(bnds), env2, al_cons(nm, acc_ps), al_cons(aexpr, acc_as));
  }
}

/// Python 3.10+ native `match` statement pattern compiler
/// Test whether a pattern symbol is a variable binder rather than `_`, `nil`, `t`, or a 0-field ADT variant (a
/// top-level `else` head was already normalized to `_`).
[[nodiscard]] AlVal xar_py_pat_is_var_in_p(auto pat, auto env, auto stbl) {
  return al_and(
    al_is_sym(pat),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto nm = al_str(pat);
        return ((!(al_equal(nm, "_"))) &&
          (!(al_equal(nm, "nil"))) &&
          (!(al_equal(nm, "t"))) &&
          (!(al_truthy(xar_adt_zero_field_in_p(pat, env, stbl)))));
      }();
    }
  );
}

/// Flatten nested (cons p1 (cons p2 ... tail)) for Python PEP 634 sequence patterns.
/// Returns (values heads-list tail-pat ok-p). Valid PEP 634 tails: nil, 'nil, (list ...), _, else, or bare var.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_py_cons_flatten(auto pat, auto env, auto stbl, auto acc) {
  if (al_is_pair(pat) &&
    al_is_sym(al_head(pat)) &&
    al_equal(al_str(al_head(pat)), "cons") &&
    (xar_proper_list_len(al_tail(pat)) == int64_t{2})) {
    return xar_py_cons_flatten(
      al_head(al_tail(al_tail(pat))),
      env,
      stbl,
      al_cons(al_head(al_tail(pat)), acc)
    );
  } else if (al_is_null(pat) ||
    (al_is_sym(pat) && al_equal(al_str(pat), "nil")) ||
    (al_is_pair(pat) &&
      al_is_sym(al_head(pat)) &&
      al_eq(al_head(pat), al_sym("quote")) &&
      al_is_null(al_head(al_tail(pat))))) {
    return std::make_tuple(al_reverse(acc), nullptr, true);
  } else if (al_is_pair(pat) &&
    al_is_sym(al_head(pat)) &&
    al_equal(al_str(al_head(pat)), "list") &&
    al_truthy(xar_proper_list_p(al_tail(pat)))) {
    return std::make_tuple(xar_append_fast(al_reverse(acc), al_tail(pat)), nullptr, true);
  } else if (al_is_sym(pat) && al_equal(al_str(pat), "_")) {
    return std::make_tuple(al_reverse(acc), al_sym("_"), true);
  } else if (al_truthy(xar_py_pat_is_var_in_p(pat, env, stbl))) {
    return std::make_tuple(al_reverse(acc), pat, true);
  } else {
    return std::make_tuple(nullptr, nullptr, nullptr);
  }
}

/// Python PEP 634 `case 0:` / `case 1:` / `case 1.0:` uses `==`, conflating bool/int/float.
/// Reject bare and quoted numeric literals here so Python falls back to the `al_equal` if-chain!
/// Check whether a pattern can be compiled directly to a Python 3.10+ `match`/`case` pattern without
/// losing semantics or PEP 634 irrefutability rules (`_` and `else` are only valid when `is-last`).
[[nodiscard]] AlVal xar_py_pat_can_match_in_p(auto pat, auto env, auto stbl, auto is_last) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_str(pat)) {
    return true;
  } else if (al_is_int(pat) || al_is_f64(pat)) {
    return nullptr;
  } else if (al_is_sym(pat)) {
    const auto nm = al_str(pat);
    return al_or(
      al_equal(nm, "nil"),
      [&]() -> AlVal {
        return al_or(
          al_equal(nm, "t"),
          [&]() -> AlVal {
            return al_or(xar_adt_zero_field_in_p(pat, env, stbl), [&]() -> AlVal { return is_last; });
          }
        );
      }
    );
  } else if (!al_is_pair(pat)) {
    return nullptr;
  } else if (al_is_sym(al_head(pat)) && al_eq(al_head(pat), al_sym("quote"))) {
    return (al_is_sym(al_head(al_tail(pat))) ||
      al_is_null(al_head(al_tail(pat))) ||
      al_eq(al_head(al_tail(pat)), true) ||
      al_is_str(al_head(al_tail(pat))));
  } else if (al_is_sym(al_head(pat)) && al_eq(al_head(pat), al_sym("__xa_vec_lit"))) {
    return nullptr;
  } else if (al_is_sym(al_head(pat))) {
    const auto hn = al_str(al_head(pat));
    const auto args = al_tail(pat);
    if (al_equal(hn, "or")) {
      return al_and(
        xar_or_same_vars_in_p(args, env, stbl),
        [&]() -> AlVal {
          return al_and(
            xar_py_pats_no_quote_p(args),
            [&]() -> AlVal {
              return xar_py_pats_can_match_or_in_p(args, env, stbl, is_last);
            }
          );
        }
      );
    } else if (al_equal(hn, "cons")) {
      if (xar_proper_list_len(args) == int64_t{2}) {
        const auto [heads, _tail, ok_f] = xar_py_cons_flatten(pat, env, stbl, nullptr);
        return al_and(ok_f, [&]() -> AlVal { return xar_py_pats_can_match_in_p(heads, env, stbl, true); });
      } else {
        return nullptr;
      }
    } else if (al_truthy(xar_str_eq2(hn, "list", "vec"))) {
      return xar_py_pats_can_match_in_p(args, env, stbl, true);
    } else if (al_truthy(xar_stbl_has_in_p(hn, env, stbl))) {
      return al_and(
        (xar_proper_list_len(args) == xar_proper_list_len(xar_stbl_get_fields_in(hn, env, stbl))),
        [&]() -> AlVal {
          return xar_py_pats_can_match_in_p(args, env, stbl, true);
        }
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Verify that every sub-pattern in a list is eligible for Python native `match`/`case` compilation.
[[nodiscard]] AlVal xar_py_pats_can_match_in_p(auto ps, auto env, auto stbl, auto is_last) {
  if (al_is_null(ps)) {
    return true;
  } else if (!al_is_pair(ps)) {
    return nullptr;
  } else if (al_truthy(xar_py_pat_can_match_in_p(al_head(ps), env, stbl, is_last))) {
    return xar_py_pats_can_match_in_p(al_tail(ps), env, stbl, is_last);
  } else {
    return nullptr;
  }
}

/// Verify `or` sub-patterns under PEP 634: irrefutable patterns are only allowed in the final alternative
/// when the `or` itself is in final/guarded position.
[[nodiscard]] AlVal xar_py_pats_can_match_or_in_p(auto ps, auto env, auto stbl, auto is_last) {
  if (al_is_null(ps)) {
    return true;
  } else if (!al_is_pair(ps)) {
    return nullptr;
  } else if (al_is_null(al_tail(ps))) {
    return xar_py_pat_can_match_in_p(al_head(ps), env, stbl, is_last);
  } else if (al_truthy(xar_py_pat_can_match_in_p(al_head(ps), env, stbl, nullptr))) {
    return xar_py_pats_can_match_or_in_p(al_tail(ps), env, stbl, is_last);
  } else {
    return nullptr;
  }
}

/// Reject quoted symbols inside Python `or` patterns since they require guard temporaries unsupported
/// across `|` alternatives.
[[nodiscard]] AlVal xar_py_pats_no_quote_p(auto ps) {
  if (!al_is_pair(ps)) {
    return al_is_null(ps);
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      al_eq(al_head(p), al_sym("quote")) &&
      al_is_pair(al_tail(p)) &&
      al_is_sym(al_head(al_tail(p)))) {
      return nullptr;
    } else if (al_is_pair(p)) {
      return al_and(
        xar_py_pats_no_quote_p(p),
        [&]() -> AlVal {
          return xar_py_pats_no_quote_p(al_tail(ps));
        }
      );
    } else {
      return xar_py_pats_no_quote_p(al_tail(ps));
    }
  }
}

/// Check every clause of a `(match ...)` for Python native `match`/`case` eligibility, rejecting
/// non-final unguarded wildcards (including ADT `t` catch-alls).
[[nodiscard]] AlVal xar_py_match_all_ok_loop(auto clauses, auto env, auto stbl, auto is_adt) {
  if (al_is_null(clauses)) {
    return true;
  } else if (!al_is_pair(clauses)) {
    return nullptr;
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return nullptr;
    } else {
      const auto [pat, has_g, _g, _b] = xar_split_match_clause(cl);
      const auto allow_wild = al_or(al_is_null(rem), [&]() -> AlVal { return has_g; });
      if (al_truthy(is_adt) && al_eq(pat, true) && (!al_truthy(allow_wild))) {
        return nullptr;
      } else if (al_truthy(xar_py_pat_can_match_in_p(pat, env, stbl, allow_wild))) {
        return xar_py_match_all_ok_loop(rem, env, stbl, is_adt);
      } else {
        return nullptr;
      }
    }
  }
}

/// Determine whether an entire `(match ...)` can use Python 3.10+ native `match`/`case`, falling back
/// to `if`/`elif` otherwise.
[[nodiscard]] AlVal xar_py_match_all_ok_in_p(auto clauses, auto env, auto stbl) {
  return xar_py_match_all_ok_loop(clauses, env, stbl, xar_match_adt_in_p(clauses, env, stbl));
}

/// Allocate an unused `_xa_mN` temporary identifier for guarding quoted-symbol patterns in Python
/// `match`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_py_fresh_temp(auto gid, auto env) {
  const auto used = xar_env_used(env);
  const auto cand = al_cat("_xa_m", al_str(gid));
  if (al_has(used, cand)) {
    return xar_py_fresh_temp(al_fx_add(gid, int64_t{1}), env);
  } else {
    const auto nenv = std::vector<AlVal>{
      xar_env_rmap(env),
      al_put(used, cand, true),
      xar_env_kw(env),
      xar_env_curmod(env),
      xar_env_aliases(env),
      xar_env_unqual(env),
    };
    return std::make_tuple(cand, nenv, al_fx_add(gid, int64_t{1}));
  }
}

[[nodiscard]] AlVal xar_str_list_has_p(auto xs, auto s) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(al_head(xs), s)) {
    return true;
  } else {
    return xar_str_list_has_p(al_tail(xs), s);
  }
}

[[nodiscard]] AlVal xar_py_star_norm_lines(auto svs, auto lvl, auto acc) {
  if (al_is_null(svs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto v = al_head(svs);
    return xar_py_star_norm_lines(
      al_tail(svs),
      lvl,
      al_cons(al_cat(xar_indent(lvl), v, " = ", v, " or None\n"), acc)
    );
  }
}

[[nodiscard]] AlVal xar_py_star_guard_args(auto svs, auto acc) {
  if (al_is_null(svs)) {
    return al_reverse(acc);
  } else {
    return xar_py_star_guard_args(
      al_tail(svs),
      al_cons(al_cat("(", al_head(svs), " or None)"), acc)
    );
  }
}

/// Compile Python `match` pattern -> (values pat-str guards-rev star-vars-rev env gid)
/// `shared` maps bound symbol names from earlier `or` alternatives to their already-allocated rendered names.
/// `stars` collects capture variable names bound via `*rest` so empty `[]` is normalized to `None` (Alien `nil`).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xar_py_compile_pat_in(auto pat, auto env, auto stbl, auto guards, auto stars, auto gid, auto shared) {
  if (al_is_null(pat)) {
    return std::make_tuple("None", guards, stars, env, gid);
  } else if (al_eq(pat, true)) {
    return std::make_tuple("True", guards, stars, env, gid);
  } else if (al_is_int(pat) || al_is_f64(pat)) {
    return std::make_tuple(xar_num_lit(pat, "py"), guards, stars, env, gid);
  } else if (al_is_str(pat)) {
    return std::make_tuple(xar_escape_str(pat), guards, stars, env, gid);
  } else if (al_is_sym(pat)) {
    const auto nm = al_str(pat);
    if (al_equal(nm, "_")) {
      return std::make_tuple("_", guards, stars, env, gid);
    } else if (al_equal(nm, "nil")) {
      return std::make_tuple("None", guards, stars, env, gid);
    } else if (al_equal(nm, "t")) {
      return std::make_tuple("True", guards, stars, env, gid);
    } else if (al_truthy(xar_adt_zero_field_in_p(pat, env, stbl))) {
      return std::make_tuple(al_cat(xar_lookup_pascal_in(nm, env, stbl, xar_stbl_kw(stbl, "py"), "py"), "()"), guards, stars, env, gid);
    } else if ((!al_is_null(shared)) && al_has(shared, nm)) {
      return std::make_tuple(al_get(shared, nm), guards, stars, env, gid);
    } else {
      const auto [vn, env2] = xar_env_alloc(pat, env, "py", true);
      return std::make_tuple(vn, guards, stars, env2, gid);
    }
  } else if (al_is_pair(pat) && al_is_sym(al_head(pat)) && al_eq(al_head(pat), al_sym("quote"))) {
    const auto qv = al_head(al_tail(pat));
    if (al_is_null(qv)) {
      return std::make_tuple("None", guards, stars, env, gid);
    } else if (al_eq(qv, true)) {
      return std::make_tuple("True", guards, stars, env, gid);
    } else if (al_is_int(qv) || al_is_f64(qv)) {
      return std::make_tuple(xar_num_lit(qv, "py"), guards, stars, env, gid);
    } else if (al_is_str(qv)) {
      return std::make_tuple(xar_escape_str(qv), guards, stars, env, gid);
    } else {
      const auto [gv, env2, gid2] = xar_py_fresh_temp(gid, env);
      const auto gcond = al_cat(gv, " == ", xar_render_quote(qv, "py"));
      return std::make_tuple(gv, al_cons(gcond, guards), stars, env2, gid2);
    }
  } else if (al_is_pair(pat) && al_is_sym(al_head(pat))) {
    const auto hn = al_str(al_head(pat));
    const auto args = al_tail(pat);
    if (al_equal(hn, "or")) {
      if (al_is_null(args)) {
        return std::make_tuple("_", guards, stars, env, gid);
      } else {
        const auto [p0, g1, s1, env1, gid1] = xar_py_compile_pat_in(al_head(args), env, stbl, guards, stars, gid, shared);
        const auto v0 = xar_pat_bind_vars_in(al_head(args), env, stbl, AlMap{});
        const auto or_sh = xar_shared_add_vars(
          al_map_keys(v0),
          xar_env_rmap(env1),
          al_if(al_is_null(shared), [&]() { return AlMap{}; }, [&]() { return shared; })
        );
        const auto [ps, g2, s2, env2, gid2] = xar_py_compile_pat_list_in(al_tail(args), env1, stbl, g1, s1, gid1, or_sh, al_list(p0));
        return std::make_tuple(al_string_join(ps, " | "), g2, s2, env2, gid2);
      }
    } else if (al_equal(hn, "cons")) {
      const auto [heads, tail_pat, _ok] = xar_py_cons_flatten(pat, env, stbl, nullptr);
      const auto [ps, g1, s1, env1, gid1] = xar_py_compile_pat_list_in(heads, env, stbl, guards, stars, gid, shared, nullptr);
      if (al_is_null(tail_pat)) {
        return std::make_tuple(al_cat("[", al_string_join(ps, ", "), "]"), g1, s1, env1, gid1);
      } else {
        const auto [tstr, g2, s2, env2, gid2] = xar_py_compile_pat_in(tail_pat, env1, stbl, g1, s1, gid1, shared);
        const auto is_w = al_equal(tstr, "_");
        const auto rest_p = al_if(al_truthy(is_w), [&]() { return "*_"; }, [&]() { return al_cat("*", tstr); });
        const auto s3 = al_if((al_truthy(is_w) || al_truthy(xar_str_list_has_p(s2, tstr))), [&]() { return s2; }, [&]() { return al_cons(tstr, s2); });
        return std::make_tuple(al_cat("[", al_string_join(xar_append_fast(ps, al_list(rest_p)), ", "), "]"), g2, s3, env2, gid2);
      }
    } else if (al_equal(hn, "list")) {
      if (al_is_null(args)) {
        return std::make_tuple("None", guards, stars, env, gid);
      } else {
        const auto [ps, g2, s2, env2, gid2] = xar_py_compile_pat_list_in(args, env, stbl, guards, stars, gid, shared, nullptr);
        return std::make_tuple(al_cat("[", al_string_join(ps, ", "), "]"), g2, s2, env2, gid2);
      }
    } else if (al_equal(hn, "vec")) {
      const auto [ps, g2, s2, env2, gid2] = xar_py_compile_pat_list_in(args, env, stbl, guards, stars, gid, shared, nullptr);
      return std::make_tuple(al_cat("[", al_string_join(ps, ", "), "]"), g2, s2, env2, gid2);
    } else {
      const auto sname = xar_lookup_pascal_in(hn, env, stbl, xar_stbl_kw(stbl, "py"), "py");
      const auto [ps, g2, s2, env2, gid2] = xar_py_compile_pat_list_in(args, env, stbl, guards, stars, gid, shared, nullptr);
      return std::make_tuple(al_cat(sname, "(", al_string_join(ps, ", "), ")"), g2, s2, env2, gid2);
    }
  } else {
    return std::make_tuple("_", guards, stars, env, gid);
  }
}

/// Compile a list of sub-patterns for Python native `match`, threading guard expressions, lexical env,
/// and temp IDs.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xar_py_compile_pat_list_in(auto pats, auto env, auto stbl, auto guards, auto stars, auto gid, auto shared, auto acc) {
  if (!al_is_pair(pats)) {
    return std::make_tuple(al_reverse(acc), guards, stars, env, gid);
  } else {
    const auto [ps, g2, s2, env2, gid2] = xar_py_compile_pat_in(al_head(pats), env, stbl, guards, stars, gid, shared);
    return xar_py_compile_pat_list_in(
      al_tail(pats),
      env2,
      stbl,
      g2,
      s2,
      gid2,
      shared,
      al_cons(ps, acc)
    );
  }
}

[[nodiscard]] AlVal xar_py_compile_pat(auto pat, auto env, auto stbl, auto guards, auto gid) {
  return xar_py_compile_pat_in(pat, env, stbl, guards, nullptr, gid, nullptr);
}

/// Emit Python 3.10+ `case <pat> [if <guards>]:` blocks for every clause of a native `match`
/// statement.
[[nodiscard]] AlVal xar_render_py_match_clauses(auto clauses, auto mode, auto lvl, auto env, auto stbl, auto is_adt, auto acc) {
  if (!al_is_pair(clauses)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return xar_render_py_match_clauses(rem, mode, lvl, env, stbl, is_adt, acc);
    } else {
      const auto [pat, has_g, guard, raw_body] = xar_split_match_clause(cl);
      const auto is_wild = al_or(
        al_eq(pat, al_sym("_")),
        [&]() -> AlVal {
          return al_and(is_adt, [&]() -> AlVal { return al_eq(pat, true); });
        }
      );
      const auto [pstr, guards0, stars0, env2, _gid] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> {
        if (al_truthy(is_wild)) {
          return std::make_tuple("_", nullptr, nullptr, env, int64_t{0});
        } else {
          return xar_py_compile_pat(pat, env, stbl, nullptr, int64_t{0});
        }
      }();
      const auto svs = al_reverse(stars0);
      const auto g0 = al_if(al_truthy(has_g), [&]() { return xar_render_cond(guard, env2, stbl, "py"); }, [&]() { return nullptr; });
      const auto g1 = al_if((al_truthy(has_g) && (!al_is_null(svs))), [&]() { return al_cat("(lambda ", al_string_join(svs, ", "), ": ", g0, ")(", al_string_join(xar_py_star_guard_args(svs, nullptr), ", "), ")"); }, [&]() { return g0; });
      const auto guards = al_if(al_truthy(has_g), [&]() { return al_cons(g1, guards0); }, [&]() { return guards0; });
      const auto pad = xar_indent(lvl);
      const auto graw = [&]() -> AlVal {
        if (al_is_null(guards)) {
          return "";
        } else {
          const auto gs = al_reverse(guards);
          if (al_is_null(al_tail(gs))) {
            return al_head(gs);
          } else {
            return xar_fmt_bin_chain(gs, "and", "    ", int64_t{96});
          }
        }
      }();
      const auto gstr = al_if(al_is_null(guards), [&]() { return ""; }, [&]() { return al_cat(" if ", xar_indent_cont(xar_wrap_py_cond(graw), pad)); });
      const auto hdr = al_cat(pad, "case ", pstr, gstr, ":\n");
      const auto norm_s = xar_py_star_norm_lines(svs, al_fx_add(lvl, int64_t{1}), nullptr);
      const auto b1 = al_if(al_is_null(raw_body), [&]() { return al_list(nullptr); }, [&]() { return raw_body; });
      const auto bstr = al_cat(norm_s, xar_render_stmts(b1, mode, al_fx_add(lvl, int64_t{1}), env2, stbl, "py", nullptr));
      return xar_render_py_match_clauses(
        rem,
        mode,
        lvl,
        env,
        stbl,
        is_adt,
        al_cons(bstr, al_cons(hdr, acc))
      );
    }
  }
}

/// JS/TS/Py-fallback `match` via clean if/else if/else chain
/// Join non-empty Rust boolean conjunction parts with ` && ` (or `"true"` when empty).
[[nodiscard]] AlVal xar_rust_and_parts(auto parts) {
  if (al_is_null(parts)) {
    return "true";
  } else if (al_is_null(al_tail(parts))) {
    return al_head(parts);
  } else {
    return al_cat("(", al_string_join(parts, " && "), ")");
  }
}

/// Filter out trivial `"true"` conditions from a Rust conjunction list.
[[nodiscard]] AlVal xar_rust_keep_nontrivial(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xar_rust_keep_nontrivial(
      al_tail(xs),
      al_if(al_equal(al_head(xs), "true"), [&]() { return acc; }, [&]() { return al_cons(al_head(xs), acc); })
    );
  }
}

/// Emit local variable binding statements (`nm = expr` / `const nm = expr` / `let nm = expr`) for a
/// matched branch's extracted fields.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_emit_pat_binds(auto bnds, auto lvl, auto env, auto lang, auto acc) {
  if (al_is_null(bnds)) {
    return std::make_tuple(env, al_bytes_concat(al_reverse(acc)));
  } else {
    const auto sym = al_head(al_head(bnds));
    const auto aexpr = al_tail(al_head(bnds));
    const auto pad = xar_lang_indent(lang, lvl);
    const auto [nm, env2] = xar_env_alloc(sym, env, lang, true);
    const auto line = [&]() -> AlVal {
      if (al_equal(lang, "py")) {
        return al_cat(pad, nm, " = ", aexpr, "\n");
      } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
        return al_cat(pad, "const ", nm, " = ", aexpr, ";\n");
      } else {
        return al_cat(pad, "let ", nm, " = ", aexpr, ";\n");
      }
    }();
    return xar_emit_pat_binds(al_tail(bnds), lvl, env2, lang, al_cons(line, acc));
  }
}

/// Pair bound guard parameter names with their scrutinee access expressions for inline guard
/// evaluation.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_collect_guard_bind_parts(auto bnds, auto env2, auto lang, auto acc_p, auto acc_a) {
  if (al_is_null(bnds)) {
    return std::make_tuple(al_reverse(acc_p), al_reverse(acc_a));
  } else {
    const auto b = al_head(bnds);
    const auto nm = xar_env_lookup(al_head(b), env2, lang);
    const auto ax = al_tail(b);
    return xar_collect_guard_bind_parts(
      al_tail(bnds),
      env2,
      lang,
      al_cons(nm, acc_p),
      al_cons(ax, acc_a)
    );
  }
}

/// Render a `:when` guard expression, wrapping it in an immediately invoked lambda/closure when the
/// guard references pattern binders.
[[nodiscard]] AlVal xar_render_guard_with_binds(auto guard, auto bnds, auto env2, auto stbl, auto lang) {
  const auto gstr = xar_render_cond(guard, env2, stbl, lang);
  if (al_is_null(bnds)) {
    return gstr;
  } else {
    const auto [pnames, accs] = xar_collect_guard_bind_parts(bnds, env2, lang, nullptr, nullptr);
    if (al_equal(lang, "py")) {
      return al_cat("(lambda ", al_string_join(pnames, ", "), ": ", gstr, ")(", al_string_join(accs, ", "), ")");
    } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
      return al_cat("((", al_string_join(pnames, ", "), ") => ", gstr, ")(", al_string_join(accs, ", "), ")");
    } else {
      return al_cat("(|", al_string_join(pnames, ", "), "| ", gstr, ")(", al_string_join(accs, ", "), ")");
    }
  }
}

/// Compile an `if`-chain pattern condition for any target language (returning true literal on wildcards).
[[nodiscard]] AlVal xar_if_pat_cond(auto pat, auto scrut, auto env, auto stbl, auto lang, auto is_wild) {
  if (al_truthy(is_wild)) {
    if (al_equal(lang, "py")) {
      return "True";
    } else {
      return "true";
    }
  } else {
    return xar_pjtr_m_pat_cond_in(pat, scrut, env, stbl, lang);
  }
}

[[nodiscard]] AlVal xar_render_if_match_or_guarded(auto scrut, auto alts, auto guard, auto body, auto rem, auto mode, auto lvl, auto env, auto stbl, auto lang, auto first, auto is_adt, auto prev_conds, auto acc) {
  if (al_is_null(alts)) {
    return xar_render_if_match_clauses(scrut, rem, mode, lvl, env, stbl, lang, first, is_adt, acc);
  } else {
    const auto pat = al_head(alts);
    const auto is_wild = al_or(
      al_eq(pat, al_sym("_")),
      [&]() -> AlVal {
        return al_and(is_adt, [&]() -> AlVal { return al_eq(pat, true); });
      }
    );
    const auto cond_base = xar_if_pat_cond(pat, scrut, env, stbl, lang, is_wild);
    const auto base_true = xar_str_eq2(cond_base, "True", "true");
    const auto pad = xar_lang_indent(lang, lvl);
    const auto bnds = al_if(al_truthy(is_wild), [&]() { return nullptr; }, [&]() { return al_reverse(xar_pat_collect_binds_in(pat, scrut, env, stbl, lang, nullptr)); });
    const auto [env2, bnd_s] = xar_emit_pat_binds(bnds, al_fx_add(lvl, int64_t{1}), env, lang, nullptr);
    const auto stbl2 = al_if(al_truthy(is_wild), [&]() { return xar_stbl_clear_match_scrut(stbl); }, [&]() { return xar_stbl_pat_tys(stbl, pat, env, lang); });
    const auto gstr = xar_render_guard_with_binds(guard, bnds, env2, stbl2, lang);
    const auto c1 = [&]() -> AlVal {
      if (al_truthy(base_true)) {
        return gstr;
      } else if (al_equal(lang, "py")) {
        return al_cat(cond_base, " and ", gstr);
      } else {
        return al_cat(cond_base, " && ", gstr);
      }
    }();
    const auto cond_s = xar_prepend_prev_negs(prev_conds, c1, lang);
    const auto bstr = xar_render_stmts(body, mode, al_fx_add(lvl, int64_t{1}), env2, stbl2, lang, nullptr);
    const auto hdr = xar_fmt_if_hdr(
      pad,
      [&]() -> AlVal {
        if (al_truthy(first)) {
          return "if";
        } else if (al_equal(lang, "py")) {
          return "elif";
        } else {
          return "} else if";
        }
      }(),
      cond_s,
      al_narrow<std::string>(lang)
    );
    return xar_render_if_match_or_guarded(
      scrut,
      al_tail(alts),
      guard,
      body,
      rem,
      mode,
      lvl,
      env,
      stbl,
      lang,
      nullptr,
      is_adt,
      al_cons(cond_base, prev_conds),
      al_cons(bstr, al_cons(bnd_s, al_cons(hdr, acc)))
    );
  }
}

/// Format a JS/TS/Python/Rust `if` or `else if` header line, indenting multi-line conditions cleanly.
[[nodiscard]] std::string xar_fmt_if_hdr(std::string pad, std::string kw, std::string cstr, std::string lang) {
  if (al_equal(lang, "py")) {
    const auto wc = xar_indent_cont(xar_wrap_py_cond(cstr), pad);
    return al_cat(pad, kw, " ", wc, ":\n");
  } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
    return al_cat(pad, kw, " (", xar_indent_cont(cstr, pad), ") {\n");
  } else {
    return al_cat(pad, kw, " ", xar_indent_cont(cstr, pad), " {\n");
  }
}

/// Emit sequential return-mode `if` blocks for JS/TS `match` clauses so `:when` guards use bound
/// local `const` declarations instead of giant inline arrow-function IIFEs.
[[nodiscard]] AlVal xar_render_js_ret_match_clauses(auto scrut, auto clauses, auto lvl, auto env, auto stbl, auto lang, auto is_adt, auto acc) {
  if (!al_is_pair(clauses)) {
    return al_bytes_concat(al_reverse(al_cons(al_cat(xar_lang_indent(lang, lvl), "return null;\n"), acc)));
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return xar_render_js_ret_match_clauses(scrut, rem, lvl, env, stbl, lang, is_adt, acc);
    } else {
      const auto [pat, has_g, guard, raw_body] = xar_split_match_clause(cl);
      const auto body = al_if(al_is_null(raw_body), [&]() { return al_list(nullptr); }, [&]() { return raw_body; });
      if (al_truthy(xar_pat_has_or_binds_in_p(pat, env, stbl))) {
        const auto alts = xar_pat_expand_ors_in(pat, env, stbl);
        if (al_truthy(has_g)) {
          return xar_render_if_match_or_guarded(
            scrut,
            alts,
            guard,
            body,
            rem,
            "ret",
            lvl,
            env,
            stbl,
            lang,
            true,
            is_adt,
            nullptr,
            acc
          );
        } else {
          return xar_render_js_ret_match_clauses(
            scrut,
            xar_or_plain_clauses(alts, body, rem),
            lvl,
            env,
            stbl,
            lang,
            is_adt,
            acc
          );
        }
      } else {
        const auto is_wild = al_or(
          al_eq(pat, al_sym("_")),
          [&]() -> AlVal {
            return al_and(is_adt, [&]() -> AlVal { return al_eq(pat, true); });
          }
        );
        const auto cond_base = xar_if_pat_cond(pat, scrut, env, stbl, lang, is_wild);
        const auto base_true = al_equal(cond_base, "true");
        const auto is_else = al_and((!al_truthy(has_g)), [&]() -> AlVal { return base_true; });
        const auto pad = xar_lang_indent(lang, lvl);
        const auto pad1 = xar_lang_indent(lang, al_fx_add(lvl, int64_t{1}));
        const auto bnds = al_if(al_truthy(is_wild), [&]() { return nullptr; }, [&]() { return al_reverse(xar_pat_collect_binds_in(pat, scrut, env, stbl, lang, nullptr)); });
        if (al_truthy(is_else)) {
          const auto [env2, bs0] = xar_emit_pat_binds(bnds, lvl, env, lang, nullptr);
          const auto b0 = xar_render_stmts(body, "ret", lvl, env2, stbl, lang, nullptr);
          return al_bytes_concat(al_reverse(al_cons(b0, al_cons(bs0, acc))));
        } else if (al_truthy(base_true) && al_truthy(has_g)) {
          if (al_is_null(bnds)) {
            const auto gstr = xar_render_cond(guard, env, stbl, lang);
            const auto hdr = xar_fmt_if_hdr(pad, "if", gstr, al_narrow<std::string>(lang));
            const auto bstr = xar_render_stmts(body, "ret", al_fx_add(lvl, int64_t{1}), env, stbl, lang, nullptr);
            const auto blk = al_cat(hdr, bstr, pad, "}\n");
            return xar_render_js_ret_match_clauses(
              scrut,
              rem,
              lvl,
              env,
              stbl,
              lang,
              is_adt,
              al_cons(blk, acc)
            );
          } else {
            const auto [env2, bnd_s] = xar_emit_pat_binds(bnds, al_fx_add(lvl, int64_t{1}), env, lang, nullptr);
            const auto gstr = xar_render_cond(guard, env2, stbl, lang);
            const auto ghdr = xar_fmt_if_hdr(pad1, "if", gstr, al_narrow<std::string>(lang));
            const auto bstr = xar_render_stmts(body, "ret", al_fx_add(lvl, int64_t{2}), env2, stbl, lang, nullptr);
            const auto blk = al_cat(pad, "{\n", bnd_s, ghdr, bstr, pad1, "}\n", pad, "}\n");
            return xar_render_js_ret_match_clauses(
              scrut,
              rem,
              lvl,
              env,
              stbl,
              lang,
              is_adt,
              al_cons(blk, acc)
            );
          }
        } else {
          const auto [env2, bnd_s] = xar_emit_pat_binds(bnds, al_fx_add(lvl, int64_t{1}), env, lang, nullptr);
          const auto hdr = xar_fmt_if_hdr(pad, "if", cond_base, al_narrow<std::string>(lang));
          const auto inner = [&]() -> AlVal {
            if (al_truthy(has_g)) {
              const auto gstr = xar_render_cond(guard, env2, stbl, lang);
              const auto ghdr = xar_fmt_if_hdr(pad1, "if", gstr, al_narrow<std::string>(lang));
              const auto bstr = xar_render_stmts(body, "ret", al_fx_add(lvl, int64_t{2}), env2, stbl, lang, nullptr);
              return al_cat(bnd_s, ghdr, bstr, pad1, "}\n");
            } else {
              return al_cat(bnd_s, xar_render_stmts(body, "ret", al_fx_add(lvl, int64_t{1}), env2, stbl, lang, nullptr));
            }
          }();
          const auto blk = al_cat(hdr, inner, pad, "}\n");
          return xar_render_js_ret_match_clauses(
            scrut,
            rem,
            lvl,
            env,
            stbl,
            lang,
            is_adt,
            al_cons(blk, acc)
          );
        }
      }
    }
  }
}

/// Lower a `match` into an `if`/`elif`/`else` (or `if`/`else if`/`else`) statement chain across Python
/// fallback, JS/TS, and Rust fallback.
[[nodiscard]] AlVal xar_render_if_match_clauses(auto scrut, auto clauses, auto mode, auto lvl, auto env, auto stbl, auto lang, auto first, auto is_adt, auto acc) {
  if (al_truthy(first) &&
    al_is_null(acc) &&
    al_truthy(xar_str_eq2(lang, "js", "ts")) &&
    al_equal(mode, "ret")) {
    return xar_render_js_ret_match_clauses(scrut, clauses, lvl, env, stbl, lang, is_adt, nullptr);
  } else if (!al_is_pair(clauses)) {
    if (!(al_equal(mode, "void"))) {
      const auto pad = xar_lang_indent(lang, lvl);
      const auto ret_nil = [&]() -> AlVal {
        if (al_equal(lang, "py")) {
          if (al_truthy(first)) {
            return xar_emit_ret_str("None", mode, lvl, lang);
          } else {
            return al_cat(pad, "else:\n", xar_emit_ret_str("None", mode, al_fx_add(lvl, int64_t{1}), lang));
          }
        } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
          if (al_truthy(first)) {
            return al_cat(pad, "return null;\n");
          } else {
            return al_cat(pad, "} else {\n", xar_lang_indent(lang, al_fx_add(lvl, int64_t{1})), "return null;\n", pad, "}\n");
          }
        } else {
          if (al_truthy(first)) {
            return al_cat(pad, "None\n");
          } else {
            return al_cat(pad, "} else {\n", xar_lang_indent(lang, al_fx_add(lvl, int64_t{1})), "None\n", pad, "}\n");
          }
        }
      }();
      return al_bytes_concat(al_reverse(al_cons(ret_nil, acc)));
    } else {
      const auto cls = al_if(((!al_truthy(first)) && (!(al_equal(lang, "py")))), [&]() { return al_cons(al_cat(xar_lang_indent(lang, lvl), "}\n"), acc); }, [&]() { return acc; });
      return al_bytes_concat(al_reverse(cls));
    }
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return xar_render_if_match_clauses(scrut, rem, mode, lvl, env, stbl, lang, first, is_adt, acc);
    } else {
      const auto [pat, has_g, guard, raw_body] = xar_split_match_clause(cl);
      const auto body = al_if(al_is_null(raw_body), [&]() { return al_list(nullptr); }, [&]() { return raw_body; });
      if (al_truthy(xar_pat_has_or_binds_in_p(pat, env, stbl))) {
        const auto alts = xar_pat_expand_ors_in(pat, env, stbl);
        if (al_truthy(has_g)) {
          return xar_render_if_match_or_guarded(
            scrut,
            alts,
            guard,
            body,
            rem,
            mode,
            lvl,
            env,
            stbl,
            lang,
            first,
            is_adt,
            nullptr,
            acc
          );
        } else {
          return xar_render_if_match_clauses(
            scrut,
            xar_or_plain_clauses(alts, body, rem),
            mode,
            lvl,
            env,
            stbl,
            lang,
            first,
            is_adt,
            acc
          );
        }
      } else {
        const auto is_wild = al_or(
          al_eq(pat, al_sym("_")),
          [&]() -> AlVal {
            return al_and(is_adt, [&]() -> AlVal { return al_eq(pat, true); });
          }
        );
        const auto cond_base = xar_if_pat_cond(pat, scrut, env, stbl, lang, is_wild);
        const auto base_true = xar_str_eq2(cond_base, "True", "true");
        const auto is_else = al_and((!al_truthy(has_g)), [&]() -> AlVal { return base_true; });
        const auto pad = xar_lang_indent(lang, lvl);
        const auto bnds = al_if(al_truthy(is_wild), [&]() { return nullptr; }, [&]() { return al_reverse(xar_pat_collect_binds_in(pat, scrut, env, stbl, lang, nullptr)); });
        const auto [env2, bnd_s] = xar_emit_pat_binds(bnds, al_fx_add(lvl, int64_t{1}), env, lang, nullptr);
        const auto stbl2 = al_if(al_truthy(is_wild), [&]() { return xar_stbl_clear_match_scrut(stbl); }, [&]() { return xar_stbl_pat_tys(stbl, pat, env, lang); });
        const auto gstr = al_if(al_truthy(has_g), [&]() { return xar_render_guard_with_binds(guard, bnds, env2, stbl2, lang); }, [&]() { return nullptr; });
        const auto cond_s = [&]() -> AlVal {
          if (!al_truthy(has_g)) {
            return cond_base;
          } else if (al_truthy(base_true)) {
            return gstr;
          } else if (al_equal(lang, "py")) {
            return xar_fmt_bin_chain(al_list(cond_base, gstr), "and", "    ", int64_t{96});
          } else {
            return xar_fmt_bin_chain(al_list(cond_base, gstr), "&&", xar_lang_unit(lang), int64_t{96});
          }
        }();
        const auto bstr = xar_render_stmts(body, mode, al_fx_add(lvl, int64_t{1}), env2, stbl2, lang, nullptr);
        if (al_equal(lang, "py")) {
          const auto hdr = [&]() -> AlVal {
            if (al_truthy(first) && al_truthy(is_else)) {
              return nullptr;
            } else if (al_truthy(first)) {
              return xar_fmt_if_hdr(pad, "if", cond_s, "py");
            } else if (al_truthy(is_else)) {
              return al_cat(pad, "else:\n");
            } else {
              return xar_fmt_if_hdr(pad, "elif", cond_s, "py");
            }
          }();
          if (al_is_null(hdr)) {
            const auto b0 = xar_render_stmts(body, mode, lvl, env2, stbl2, lang, nullptr);
            const auto [_e, bs0] = xar_emit_pat_binds(bnds, lvl, env, lang, nullptr);
            return al_bytes_concat(al_reverse(al_cons(b0, al_cons(bs0, acc))));
          } else if (al_truthy(is_else)) {
            return al_bytes_concat(al_reverse(al_cons(bstr, al_cons(bnd_s, al_cons(hdr, acc)))));
          } else {
            return xar_render_if_match_clauses(
              scrut,
              rem,
              mode,
              lvl,
              env,
              stbl,
              lang,
              nullptr,
              is_adt,
              al_cons(bstr, al_cons(bnd_s, al_cons(hdr, acc)))
            );
          }
        } else if (al_truthy(first) && al_truthy(is_else)) {
          const auto [_e, bs0] = xar_emit_pat_binds(bnds, lvl, env, lang, nullptr);
          const auto b0 = xar_render_stmts(body, mode, lvl, env2, stbl2, lang, nullptr);
          return al_bytes_concat(al_reverse(al_cons(b0, al_cons(bs0, acc))));
        } else {
          const auto hdr = [&]() -> AlVal {
            if (al_truthy(first)) {
              return xar_fmt_if_hdr(pad, "if", cond_s, al_narrow<std::string>(lang));
            } else if (al_truthy(is_else)) {
              return al_cat(pad, "} else {\n");
            } else {
              return xar_fmt_if_hdr(pad, "} else if", cond_s, al_narrow<std::string>(lang));
            }
          }();
          if (al_truthy(is_else)) {
            const auto endb = al_cat(pad, "}\n");
            return al_bytes_concat(al_reverse(al_cons(endb, al_cons(bstr, al_cons(bnd_s, al_cons(hdr, acc))))));
          } else {
            return xar_render_if_match_clauses(
              scrut,
              rem,
              mode,
              lvl,
              env,
              stbl,
              lang,
              nullptr,
              is_adt,
              al_cons(bstr, al_cons(bnd_s, al_cons(hdr, acc)))
            );
          }
        }
      }
    }
  }
}

/// Rust native `match` pattern check & compiler
/// Check whether a pattern can be lowered to a native Rust `match` arm (literals, wildcards, `or`,
/// structs/ADT variants).
[[nodiscard]] AlVal xar_rust_pat_ok_in_p(auto pat, auto env, auto stbl, auto is_last) {
  if (al_is_null(pat) ||
    al_eq(pat, true) ||
    al_is_int(pat) ||
    al_truthy(xar_finite_f64_p(pat)) ||
    al_is_str(pat)) {
    return true;
  } else if (al_is_sym(pat)) {
    const auto nm = al_str(pat);
    return al_or(
      al_equal(nm, "_"),
      [&]() -> AlVal {
        return al_or(
          al_equal(nm, "nil"),
          [&]() -> AlVal {
            return al_or(
              al_equal(nm, "t"),
              [&]() -> AlVal {
                return al_or(xar_adt_zero_field_in_p(pat, env, stbl), [&]() -> AlVal { return is_last; });
              }
            );
          }
        );
      }
    );
  } else if (!al_is_pair(pat)) {
    return nullptr;
  } else if (al_is_sym(al_head(pat)) &&
    (al_eq(al_head(pat), al_sym("quote")) || al_eq(al_head(pat), al_sym("__xa_vec_lit")))) {
    return nullptr;
  } else if (al_is_sym(al_head(pat))) {
    const auto hn = al_str(al_head(pat));
    const auto args = al_tail(pat);
    if (al_equal(hn, "or")) {
      return al_and(
        xar_or_same_vars_in_p(args, env, stbl),
        [&]() -> AlVal {
          return xar_rust_pats_ok_in_p(args, env, stbl, is_last);
        }
      );
    } else if (al_truthy(xar_stbl_has_in_p(hn, env, stbl))) {
      return al_and(
        (xar_proper_list_len(args) == xar_proper_list_len(xar_stbl_get_fields_in(hn, env, stbl))),
        [&]() -> AlVal {
          return xar_rust_pats_ok_in_p(args, env, stbl, true);
        }
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Verify that every sub-pattern in a list is eligible for native Rust `match` compilation.
[[nodiscard]] AlVal xar_rust_pats_ok_in_p(auto ps, auto env, auto stbl, auto is_last) {
  if (al_is_null(ps)) {
    return true;
  } else if (!al_is_pair(ps)) {
    return nullptr;
  } else if (al_truthy(xar_rust_pat_ok_in_p(al_head(ps), env, stbl, is_last))) {
    return xar_rust_pats_ok_in_p(al_tail(ps), env, stbl, is_last);
  } else {
    return nullptr;
  }
}

/// Determine whether all clauses of a `match` can use native Rust `match` syntax rather than an
/// `if`/`else if` fallback.
[[nodiscard]] AlVal xar_rust_match_all_ok_in_p(auto clauses, auto env, auto stbl) {
  if (al_is_null(clauses)) {
    return true;
  } else if (!al_is_pair(clauses)) {
    return nullptr;
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return nullptr;
    } else {
      const auto [pat, has_g, _g, _b] = xar_split_match_clause(cl);
      if (al_truthy(xar_rust_pat_ok_in_p(
        pat,
        env,
        stbl,
        al_or(al_is_null(rem), [&]() -> AlVal { return has_g; })
      ))) {
        return xar_rust_match_all_ok_in_p(rem, env, stbl);
      } else {
        return nullptr;
      }
    }
  }
}

/// Compile a pattern into native Rust `match` pattern syntax, qualifying ADT variants with
/// `Enum::Variant`.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_rust_compile_pat_in(auto pat, auto env, auto stbl, auto shared) {
  if (al_is_null(pat)) {
    return std::make_tuple("None", env);
  } else if (al_eq(pat, true)) {
    return std::make_tuple("true", env);
  } else if (al_is_int(pat) || al_is_f64(pat)) {
    return std::make_tuple(xar_num_lit(pat, "rust"), env);
  } else if (al_is_str(pat)) {
    return std::make_tuple(xar_escape_str(pat), env);
  } else if (al_is_sym(pat)) {
    const auto nm = al_str(pat);
    if (al_equal(nm, "_")) {
      return std::make_tuple("_", env);
    } else if (al_equal(nm, "nil")) {
      return std::make_tuple("None", env);
    } else if (al_equal(nm, "t")) {
      return std::make_tuple("true", env);
    } else if (al_truthy(xar_adt_zero_field_in_p(pat, env, stbl))) {
      const auto [ak, _bk, _m, tmod] = xar_resolve_adt_var(nm, env, stbl);
      const auto kw = xar_stbl_kw(stbl, "rust");
      const auto sname = xar_lookup_pascal_in(nm, env, stbl, kw, "rust");
      const auto enum_raw = al_get(stbl, ak);
      const auto enum_key = al_if(al_is_null(tmod), [&]() { return enum_raw; }, [&]() { return al_cat(tmod, "/", enum_raw); });
      return std::make_tuple(al_cat(xar_lookup_pascal_in(enum_key, env, stbl, kw, "rust"), "::", sname), env);
    } else if ((!al_is_null(shared)) && al_has(shared, nm)) {
      return std::make_tuple(al_get(shared, nm), env);
    } else {
      const auto [vn, env2] = xar_env_alloc(pat, env, "rust", true);
      return std::make_tuple(vn, env2);
    }
  } else if (al_is_pair(pat) && al_is_sym(al_head(pat))) {
    const auto hn = al_str(al_head(pat));
    const auto args = al_tail(pat);
    if (al_equal(hn, "or")) {
      if (al_is_null(args)) {
        return std::make_tuple("_", env);
      } else {
        const auto [p0, env1] = xar_rust_compile_pat_in(al_head(args), env, stbl, shared);
        const auto v0 = xar_pat_bind_vars_in(al_head(args), env, stbl, AlMap{});
        const auto or_sh = xar_shared_add_vars(
          al_map_keys(v0),
          xar_env_rmap(env1),
          al_if(al_is_null(shared), [&]() { return AlMap{}; }, [&]() { return shared; })
        );
        const auto [ps, env2] = xar_rust_compile_pat_list_in(al_tail(args), env1, stbl, or_sh, al_list(p0));
        return std::make_tuple(al_string_join(ps, " | "), env2);
      }
    } else {
      const auto [ak, _bk, _m, tmod] = xar_resolve_adt_var(hn, env, stbl);
      const auto kw = xar_stbl_kw(stbl, "rust");
      const auto sname = xar_lookup_pascal_in(hn, env, stbl, kw, "rust");
      const auto ctor = [&]() -> AlVal {
        if (!al_is_null(ak)) {
          const auto enum_raw = al_get(stbl, ak);
          const auto enum_key = al_if(al_is_null(tmod), [&]() { return enum_raw; }, [&]() { return al_cat(tmod, "/", enum_raw); });
          return al_cat(xar_lookup_pascal_in(enum_key, env, stbl, kw, "rust"), "::", sname);
        } else {
          return sname;
        }
      }();
      if (al_is_null(ak) && al_truthy(xar_stbl_has_in_p(hn, env, stbl))) {
        return xar_rust_compile_struct_pat(
          sname,
          xar_stbl_get_fields_in(hn, env, stbl),
          args,
          env,
          stbl,
          shared,
          kw
        );
      } else {
        const auto [ps, env2] = xar_rust_compile_pat_list_in(args, env, stbl, shared, nullptr);
        if ((!al_is_null(ak)) && al_is_null(ps)) {
          return std::make_tuple(ctor, env2);
        } else {
          return std::make_tuple(al_cat(ctor, "(", al_string_join(ps, ", "), ")"), env2);
        }
      }
    }
  } else {
    return std::make_tuple("_", env);
  }
}

/// Compile the `field: subpattern` items of a Rust braced struct pattern, threading lexical variable
/// allocations across sub-patterns.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_rust_struct_pat_items(auto fields, auto args, auto env, auto stbl, auto shared, auto kw, auto acc) {
  if ((!al_is_pair(fields)) || (!al_is_pair(args))) {
    return std::make_tuple(al_reverse(acc), env);
  } else {
    const auto [ps, env2] = xar_rust_compile_pat_in(al_head(args), env, stbl, shared);
    const auto fnm = xar_sanitize_ident(al_str(al_head(fields)), "rust", kw);
    const auto item = al_if(al_equal(fnm, ps), [&]() { return fnm; }, [&]() { return al_cat(fnm, ": ", ps); });
    return xar_rust_struct_pat_items(
      al_tail(fields),
      al_tail(args),
      env2,
      stbl,
      shared,
      kw,
      al_cons(item, acc)
    );
  }
}

/// Render a declared struct as a Rust braced `Name { field: pat, .. }` pattern, since rendered Alien
/// structs are named-field structs and never tuple structs.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_rust_compile_struct_pat(auto sname, auto fields, auto args, auto env, auto stbl, auto shared, auto kw) {
  const auto [items, env2] = xar_rust_struct_pat_items(fields, args, env, stbl, shared, kw, nullptr);
  const auto partial = (xar_proper_list_len(args) < xar_proper_list_len(fields));
  const auto all = al_if(al_truthy(partial), [&]() { return al_append(items, al_list("..")); }, [&]() { return items; });
  if (al_is_null(all)) {
    return std::make_tuple(al_cat(sname, " {}"), env2);
  } else {
    return std::make_tuple(al_cat(sname, " { ", al_string_join(all, ", "), " }"), env2);
  }
}

/// Compile a list of sub-patterns for Rust `match`, threading lexical variable allocations.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_rust_compile_pat_list_in(auto pats, auto env, auto stbl, auto shared, auto acc) {
  if (!al_is_pair(pats)) {
    return std::make_tuple(al_reverse(acc), env);
  } else {
    const auto [ps, env2] = xar_rust_compile_pat_in(al_head(pats), env, stbl, shared);
    return xar_rust_compile_pat_list_in(al_tail(pats), env2, stbl, shared, al_cons(ps, acc));
  }
}

[[nodiscard]] AlVal xar_rust_compile_pat(auto pat, auto env, auto stbl) {
  return xar_rust_compile_pat_in(pat, env, stbl, nullptr);
}

/// Emit Rust `match` arms with optional `if` guards and an exhaustive `_ => ...` fallback when the
/// last arm is guarded.
[[nodiscard]] AlVal xar_render_rust_match_clauses(auto clauses, auto mode, auto lvl, auto env, auto stbl, auto is_adt, auto last_guarded, auto acc) {
  if (!al_is_pair(clauses)) {
    const auto acc2 = al_if(al_truthy(last_guarded), [&]() { return al_cons(al_cat(xar_indent(lvl), "_ => ", (al_equal(mode, "void") ? "{}\n" : "None\n")), acc); }, [&]() { return acc; });
    return al_bytes_concat(al_reverse(acc2));
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return xar_render_rust_match_clauses(rem, mode, lvl, env, stbl, is_adt, last_guarded, acc);
    } else {
      const auto [pat, has_g, guard, raw_body] = xar_split_match_clause(cl);
      const auto is_wild = al_or(
        al_eq(pat, al_sym("_")),
        [&]() -> AlVal {
          return al_and(is_adt, [&]() -> AlVal { return al_eq(pat, true); });
        }
      );
      const auto [pstr, env2] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_truthy(is_wild)) {
          return std::make_tuple("_", env);
        } else {
          return xar_rust_compile_pat(pat, env, stbl);
        }
      }();
      const auto stbl2 = al_if(al_truthy(is_wild), [&]() { return xar_stbl_clear_match_scrut(stbl); }, [&]() { return xar_stbl_pat_tys(stbl, pat, env, "rust"); });
      const auto pad = xar_indent(lvl);
      const auto gpart = al_if(al_truthy(has_g), [&]() { return al_cat(" if ", xar_render_cond(guard, env2, stbl2, "rust")); }, [&]() { return ""; });
      const auto hdr = al_cat(pad, pstr, gpart, " => {\n");
      const auto b1 = al_if(al_is_null(raw_body), [&]() { return al_list(nullptr); }, [&]() { return raw_body; });
      const auto bstr = xar_render_stmts(b1, mode, al_fx_add(lvl, int64_t{1}), env2, stbl2, "rust", nullptr);
      const auto endb = al_cat(pad, "}\n");
      return xar_render_rust_match_clauses(
        rem,
        mode,
        lvl,
        env,
        stbl,
        is_adt,
        has_g,
        al_cons(endb, al_cons(bstr, al_cons(hdr, acc)))
      );
    }
  }
}

